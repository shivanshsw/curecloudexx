/**
 * CureCloud Backend - Healthcare Data Management System
 * 
 * This is a simple C++ web server using Crow framework that manages patient records
 * and medical file uploads using AWS RDS PostgreSQL and AWS S3.
 * 
 * IMPORTANT: Replace the placeholder credentials below with your actual AWS credentials
 * before running this application.
 */

#include <crow.h>
#include <pqxx/pqxx>
#include <aws/core/Aws.h>
#include <aws/s3/S3Client.h>
#include <aws/s3/model/PutObjectRequest.h>
#include <aws/core/auth/AWSCredentialsProvider.h>
#include <aws/core/utils/UUID.h>
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <ctime>
#include <iomanip>
#include <map>

// =============================================================================
// CONFIGURATION SECTION - REPLACE THESE WITH YOUR ACTUAL AWS CREDENTIALS
// =============================================================================

// Database connection string for AWS RDS PostgreSQL
std::string db_connection_string = "host=YOUR_RDS_ENDPOINT dbname=YOUR_DB_NAME user=YOUR_USERNAME password=YOUR_PASSWORD";

// AWS credentials and configuration
const Aws::String aws_access_key_id = "YOUR_AWS_ACCESS_KEY_ID";
const Aws::String aws_secret_access_key = "YOUR_AWS_SECRET_KEY";
const Aws::String s3_bucket_name = "YOUR_S3_BUCKET_NAME";
const Aws::String aws_region = "us-east-1";

// Server configuration
const int SERVER_PORT = 18080;

// =============================================================================
// HELPER FUNCTIONS
// =============================================================================

/**
 * Initialize the database table if it doesn't exist
 */
void initializeDatabase() {
    try {
        pqxx::connection conn(db_connection_string);
        pqxx::work txn(conn);
        
        // Create patients table if it doesn't exist
        txn.exec(R"(
            CREATE TABLE IF NOT EXISTS patients (
                id SERIAL PRIMARY KEY,
                name VARCHAR(255) NOT NULL,
                dob DATE NOT NULL,
                condition VARCHAR(255) NOT NULL,
                image_url VARCHAR(500),
                created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP
            )
        )");
        
        txn.commit();
        std::cout << "Database initialized successfully!" << std::endl;
    } catch (const std::exception& e) {
        std::cerr << "Database initialization error: " << e.what() << std::endl;
        exit(1);
    }
}

/**
 * Upload file to AWS S3 and return the public URL
 */
std::string uploadToS3(const std::string& fileContent, const std::string& fileName) {
    try {
        // Initialize AWS SDK
        Aws::SDKOptions options;
        Aws::InitAPI(options);
        
        // Create credentials provider
        auto credentials = Aws::MakeShared<Aws::Auth::SimpleAWSCredentialsProvider>(
            "SimpleAWSCredentialsProvider",
            aws_access_key_id,
            aws_secret_access_key
        );
        
        // Configure S3 client
        Aws::Client::ClientConfiguration clientConfig;
        clientConfig.region = aws_region;
        
        Aws::S3::S3Client s3_client(credentials, clientConfig);
        
        // Generate unique filename
        Aws::Utils::UUID uuid = Aws::Utils::UUID::RandomUUID();
        std::string uniqueFileName = "patient-images/" + uuid.ToString() + "_" + fileName;
        
        // Create put object request
        Aws::S3::Model::PutObjectRequest putObjectRequest;
        putObjectRequest.SetBucket(s3_bucket_name);
        putObjectRequest.SetKey(uniqueFileName);
        
        // Set the file content
        auto requestStream = Aws::MakeShared<Aws::StringStream>("PutObjectInputStream");
        *requestStream << fileContent;
        putObjectRequest.SetBody(requestStream);
        
        // Set content type
        putObjectRequest.SetContentType("application/octet-stream");
        
        // Upload to S3
        auto putObjectOutcome = s3_client.PutObject(putObjectRequest);
        
        if (putObjectOutcome.IsSuccess()) {
            std::string s3_url = "https://" + s3_bucket_name + ".s3." + aws_region + ".amazonaws.com/" + uniqueFileName;
            std::cout << "File uploaded successfully: " << s3_url << std::endl;
            
            Aws::ShutdownAPI(options);
            return s3_url;
        } else {
            std::cerr << "S3 upload failed: " << putObjectOutcome.GetError().GetMessage() << std::endl;
            Aws::ShutdownAPI(options);
            return "";
        }
    } catch (const std::exception& e) {
        std::cerr << "S3 upload error: " << e.what() << std::endl;
        return "";
    }
}

/**
 * Convert patient data to JSON string
 */
std::string patientToJson(int id, const std::string& name, const std::string& dob, 
                         const std::string& condition, const std::string& imageUrl) {
    std::ostringstream json;
    json << "{"
         << "\"id\":" << id << ","
         << "\"name\":\"" << name << "\","
         << "\"dob\":\"" << dob << "\","
         << "\"condition\":\"" << condition << "\","
         << "\"image_url\":\"" << (imageUrl.empty() ? "" : imageUrl) << "\""
         << "}";
    return json.str();
}

// =============================================================================
// API ENDPOINTS
// =============================================================================

/**
 * GET /api/patients - Fetch all patient records
 */
crow::response getPatients() {
    try {
        pqxx::connection conn(db_connection_string);
        pqxx::work txn(conn);
        
        auto result = txn.exec("SELECT id, name, dob, condition, image_url FROM patients ORDER BY created_at DESC");
        
        std::ostringstream json;
        json << "[";
        bool first = true;
        
        for (auto row : result) {
            if (!first) json << ",";
            json << patientToJson(
                row[0].as<int>(),
                row[1].as<std::string>(),
                row[2].as<std::string>(),
                row[3].as<std::string>(),
                row[4].is_null() ? "" : row[4].as<std::string>()
            );
            first = false;
        }
        
        json << "]";
        txn.commit();
        
        auto response = crow::response(200, json.str());
        response.add_header("Content-Type", "application/json");
        response.add_header("Access-Control-Allow-Origin", "*");
        return response;
        
    } catch (const std::exception& e) {
        std::cerr << "Error fetching patients: " << e.what() << std::endl;
        auto response = crow::response(500, "{\"error\":\"Database error\"}");
        response.add_header("Content-Type", "application/json");
        return response;
    }
}

/**
 * POST /api/patients - Create a new patient record
 */
crow::response createPatient(const crow::request& req) {
    try {
        // Parse JSON from request body
        auto body = crow::json::load(req.body);
        
        if (!body || !body.has("name") || !body.has("dob") || !body.has("condition")) {
            auto response = crow::response(400, "{\"error\":\"Missing required fields\"}");
            response.add_header("Content-Type", "application/json");
            return response;
        }
        
        std::string name = body["name"].s();
        std::string dob = body["dob"].s();
        std::string condition = body["condition"].s();
        
        // Insert into database
        pqxx::connection conn(db_connection_string);
        pqxx::work txn(conn);
        
        auto result = txn.exec_prepared(
            "INSERT INTO patients (name, dob, condition) VALUES ($1, $2, $3) RETURNING id",
            name, dob, condition
        );
        
        int patientId = result[0][0].as<int>();
        txn.commit();
        
        // Return the created patient data
        std::string patientJson = patientToJson(patientId, name, dob, condition, "");
        
        auto response = crow::response(201, patientJson);
        response.add_header("Content-Type", "application/json");
        response.add_header("Access-Control-Allow-Origin", "*");
        return response;
        
    } catch (const std::exception& e) {
        std::cerr << "Error creating patient: " << e.what() << std::endl;
        auto response = crow::response(500, "{\"error\":\"Database error\"}");
        response.add_header("Content-Type", "application/json");
        return response;
    }
}

/**
 * POST /api/patients/<id>/upload - Upload a file for a patient
 */
crow::response uploadPatientFile(const crow::request& req, int patientId) {
    try {
        // Parse multipart form data
        auto formData = req.body;
        
        // Simple multipart parsing (for demonstration purposes)
        // In a production system, you'd want to use a proper multipart parser
        size_t filenameStart = formData.find("filename=\"");
        if (filenameStart == std::string::npos) {
            auto response = crow::response(400, "{\"error\":\"No file provided\"}");
            response.add_header("Content-Type", "application/json");
            return response;
        }
        
        filenameStart += 10; // Skip "filename=\""
        size_t filenameEnd = formData.find("\"", filenameStart);
        std::string fileName = formData.substr(filenameStart, filenameEnd - filenameStart);
        
        // Find the file content (simplified parsing)
        size_t contentStart = formData.find("\r\n\r\n");
        if (contentStart == std::string::npos) {
            auto response = crow::response(400, "{\"error\":\"Invalid file format\"}");
            response.add_header("Content-Type", "application/json");
            return response;
        }
        
        contentStart += 4; // Skip "\r\n\r\n"
        size_t contentEnd = formData.rfind("\r\n--");
        std::string fileContent = formData.substr(contentStart, contentEnd - contentStart);
        
        // Upload to S3
        std::string s3Url = uploadToS3(fileContent, fileName);
        
        if (s3Url.empty()) {
            auto response = crow::response(500, "{\"error\":\"File upload failed\"}");
            response.add_header("Content-Type", "application/json");
            return response;
        }
        
        // Update patient record with image URL
        pqxx::connection conn(db_connection_string);
        pqxx::work txn(conn);
        
        txn.exec_prepared("UPDATE patients SET image_url = $1 WHERE id = $2", s3Url, patientId);
        txn.commit();
        
        auto response = crow::response(200, "{\"message\":\"File uploaded successfully\",\"url\":\"" + s3Url + "\"}");
        response.add_header("Content-Type", "application/json");
        response.add_header("Access-Control-Allow-Origin", "*");
        return response;
        
    } catch (const std::exception& e) {
        std::cerr << "Error uploading file: " << e.what() << std::endl;
        auto response = crow::response(500, "{\"error\":\"Upload failed\"}");
        response.add_header("Content-Type", "application/json");
        return response;
    }
}

// =============================================================================
// RESEARCH ANALYTICS FUNCTIONS
// =============================================================================

/**
 * Calculate age from date of birth
 */
int calculateAge(const std::string& dob) {
    // Simple age calculation (for demo purposes)
    // In production, use proper date parsing
    std::tm tm = {};
    std::istringstream ss(dob);
    ss >> std::get_time(&tm, "%Y-%m-%d");
    
    auto now = std::time(nullptr);
    auto birth = std::mktime(&tm);
    auto age = (now - birth) / (365.25 * 24 * 3600);
    return static_cast<int>(age);
}

/**
 * Get age group category
 */
std::string getAgeGroup(int age) {
    if (age < 18) return "0-17";
    if (age < 30) return "18-29";
    if (age < 45) return "30-44";
    if (age < 60) return "45-59";
    return "60+";
}

/**
 * GET /api/research/analytics - Get research analytics data
 */
crow::response getResearchAnalytics() {
    try {
        pqxx::connection conn(db_connection_string);
        pqxx::work txn(conn);
        
        // Get all patients data
        auto result = txn.exec("SELECT name, dob, condition, created_at FROM patients ORDER BY created_at DESC");
        
        // Initialize data structures
        std::map<std::string, int> conditions;
        std::map<std::string, int> ageGroups;
        std::map<std::string, int> trends;
        int totalPatients = 0;
        int totalAge = 0;
        std::string topCondition = "";
        int maxConditionCount = 0;
        int recentPatients = 0;
        
        // Get current date for recent patients calculation
        auto now = std::time(nullptr);
        auto thirtyDaysAgo = now - (30 * 24 * 3600);
        
        for (auto row : result) {
            totalPatients++;
            
            std::string condition = row[2].as<std::string>();
            std::string dob = row[1].as<std::string>();
            std::string createdAt = row[3].as<std::string>();
            
            // Count conditions
            conditions[condition]++;
            if (conditions[condition] > maxConditionCount) {
                maxConditionCount = conditions[condition];
                topCondition = condition;
            }
            
            // Calculate age and age groups
            int age = calculateAge(dob);
            totalAge += age;
            std::string ageGroup = getAgeGroup(age);
            ageGroups[ageGroup]++;
            
            // Count trends by month (simplified)
            std::string month = createdAt.substr(0, 7); // YYYY-MM
            trends[month]++;
            
            // Count recent patients
            std::tm tm = {};
            std::istringstream ss(createdAt);
            ss >> std::get_time(&tm, "%Y-%m-%d %H:%M:%S");
            auto createdTime = std::mktime(&tm);
            if (createdTime > thirtyDaysAgo) {
                recentPatients++;
            }
        }
        
        txn.commit();
        
        // Calculate average age
        double averageAge = totalPatients > 0 ? static_cast<double>(totalAge) / totalPatients : 0.0;
        
        // Build JSON response
        std::ostringstream json;
        json << "{"
             << "\"conditions\":{";
        
        bool first = true;
        for (auto& pair : conditions) {
            if (!first) json << ",";
            json << "\"" << pair.first << "\":" << pair.second;
            first = false;
        }
        
        json << "},\"ageGroups\":{";
        first = true;
        for (auto& pair : ageGroups) {
            if (!first) json << ",";
            json << "\"" << pair.first << "\":" << pair.second;
            first = false;
        }
        
        json << "},\"trends\":{";
        first = true;
        for (auto& pair : trends) {
            if (!first) json << ",";
            json << "\"" << pair.first << "\":" << pair.second;
            first = false;
        }
        
        json << "},\"summary\":{"
             << "\"totalPatients\":" << totalPatients << ","
             << "\"averageAge\":" << averageAge << ","
             << "\"topCondition\":\"" << topCondition << "\","
             << "\"recentPatients\":" << recentPatients
             << "}}";
        
        auto response = crow::response(200, json.str());
        response.add_header("Content-Type", "application/json");
        response.add_header("Access-Control-Allow-Origin", "*");
        return response;
        
    } catch (const std::exception& e) {
        std::cerr << "Error fetching research analytics: " << e.what() << std::endl;
        auto response = crow::response(500, "{\"error\":\"Database error\"}");
        response.add_header("Content-Type", "application/json");
        return response;
    }
}

/**
 * GET /api/research/export - Export anonymized research data as CSV
 */
crow::response exportResearchData() {
    try {
        pqxx::connection conn(db_connection_string);
        pqxx::work txn(conn);
        
        auto result = txn.exec("SELECT name, dob, condition, created_at FROM patients ORDER BY created_at DESC");
        
        std::ostringstream csv;
        csv << "Patient_ID,Age_Group,Condition,Registration_Date\n";
        
        int patientId = 1;
        for (auto row : result) {
            std::string name = row[0].as<std::string>();
            std::string dob = row[1].as<std::string>();
            std::string condition = row[2].as<std::string>();
            std::string createdAt = row[3].as<std::string>();
            
            // Anonymize data
            int age = calculateAge(dob);
            std::string ageGroup = getAgeGroup(age);
            
            csv << "Patient_" << std::setfill('0') << std::setw(3) << patientId << ","
                << ageGroup << ","
                << condition << ","
                << createdAt.substr(0, 10) << "\n";
            
            patientId++;
        }
        
        txn.commit();
        
        auto response = crow::response(200, csv.str());
        response.add_header("Content-Type", "text/csv");
        response.add_header("Content-Disposition", "attachment; filename=curecloud-research-data.csv");
        response.add_header("Access-Control-Allow-Origin", "*");
        return response;
        
    } catch (const std::exception& e) {
        std::cerr << "Error exporting research data: " << e.what() << std::endl;
        auto response = crow::response(500, "{\"error\":\"Export failed\"}");
        response.add_header("Content-Type", "application/json");
        return response;
    }
}

// =============================================================================
// MAIN FUNCTION
// =============================================================================

int main() {
    std::cout << "Starting CureCloud Backend Server..." << std::endl;
    
    // Initialize database
    initializeDatabase();
    
    // Prepare database statements
    pqxx::connection conn(db_connection_string);
    pqxx::work txn(conn);
    conn.prepare("INSERT INTO patients (name, dob, condition) VALUES ($1, $2, $3) RETURNING id");
    conn.prepare("UPDATE patients SET image_url = $1 WHERE id = $2");
    txn.commit();
    
    // Create Crow app
    crow::SimpleApp app;
    
    // Enable CORS
    CROW_ROUTE(app, "/api/patients")
        .methods("GET"_method)(getPatients);
    
    CROW_ROUTE(app, "/api/patients")
        .methods("POST"_method)(createPatient);
    
    CROW_ROUTE(app, "/api/patients/<int>/upload")
        .methods("POST"_method)(uploadPatientFile);
    
    // Research analytics endpoints
    CROW_ROUTE(app, "/api/research/analytics")
        .methods("GET"_method)(getResearchAnalytics);
    
    CROW_ROUTE(app, "/api/research/export")
        .methods("GET"_method)(exportResearchData);
    
    // Health check endpoint
    CROW_ROUTE(app, "/health")([](){
        return crow::response(200, "{\"status\":\"healthy\"}");
    });
    
    // Start server
    std::cout << "Server starting on port " << SERVER_PORT << std::endl;
    app.port(SERVER_PORT).multithreaded().run();
    
    return 0;
}
