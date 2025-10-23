# 🏥 CureCloud Complete Setup Guide

This guide will walk you through setting up the complete CureCloud healthcare data management system with research analytics features.

## 📋 Table of Contents

1. [Prerequisites](#prerequisites)
2. [AWS Services Setup](#aws-services-setup)
3. [Backend Configuration](#backend-configuration)
4. [Building and Running](#building-and-running)
5. [Frontend Setup](#frontend-setup)
6. [Testing the System](#testing-the-system)
7. [Research Analytics Setup](#research-analytics-setup)
8. [Troubleshooting](#troubleshooting)

---

## 🔧 Prerequisites

### Required Software

**Operating System**: Windows, macOS, or Linux

**Development Tools**:
- **C++ Compiler**: GCC 7+ or Clang 6+ or Visual Studio 2019+
- **CMake**: Version 3.10 or higher
- **Git**: For version control
- **Web Browser**: Chrome, Firefox, Safari, or Edge

### Required Libraries

**C++ Libraries**:
- Crow Framework (C++ web framework)
- libpqxx (PostgreSQL C++ interface)
- AWS SDK for C++
- PostgreSQL Development Libraries

**Installation Commands**:

**Ubuntu/Debian**:
```bash
sudo apt update
sudo apt install build-essential cmake libpqxx-dev postgresql-client git
# Install Crow and AWS SDK using vcpkg or from source
```

**macOS (with Homebrew)**:
```bash
brew install cmake libpqxx postgresql git
# Install Crow and AWS SDK using vcpkg or from source
```

**Windows**:
- Install Visual Studio Build Tools
- Use vcpkg package manager for C++ libraries
- Install Git for Windows

### AWS Account Requirements

- **AWS Account**: Free tier eligible
- **Services Needed**: S3, RDS, IAM
- **Permissions**: Ability to create resources

---

## ☁️ AWS Services Setup

### Step 1: Create S3 Bucket for File Storage

1. **Go to AWS S3 Console**
   - Navigate to [AWS S3 Console](https://console.aws.amazon.com/s3/)

2. **Create Bucket**
   - Click **"Create bucket"**
   - **Bucket name**: `curecloud-patient-images-yourname` (must be globally unique)
   - **Region**: Choose `us-east-1` (or your preferred region)
   - **Leave other settings as default**

3. **Note Down Bucket Name**
   - You'll need this for backend configuration

### Step 2: Create RDS PostgreSQL Database

1. **Go to AWS RDS Console**
   - Navigate to [AWS RDS Console](https://console.aws.amazon.com/rds/)

2. **Create Database**
   - Click **"Create database"**
   - **Engine type**: PostgreSQL
   - **Template**: Free tier
   - **DB instance identifier**: `curecloud-db`
   - **Master username**: `admin` (or your choice)
   - **Master password**: Create a strong password (save this!)

3. **Configure Connectivity**
   - **Public access**: Yes (for this learning project)
   - **VPC security group**: Create new
   - **Database port**: 5432 (default)

4. **Wait for Creation**
   - Database creation takes 5-10 minutes
   - Note the **Endpoint** URL (looks like: `curecloud-db.xxxxxxxxx.us-east-1.rds.amazonaws.com`)

### Step 3: Configure Database Security

1. **Go to AWS EC2 Console**
   - Navigate to [AWS EC2 Console](https://console.aws.amazon.com/ec2/)

2. **Configure Security Group**
   - Click **"Security Groups"** in left sidebar
   - Find the security group created for your RDS instance
   - Click **"Edit inbound rules"**
   - Add rule:
     - **Type**: PostgreSQL
     - **Port**: 5432
     - **Source**: My IP (or 0.0.0.0/0 for testing - not recommended for production)

### Step 4: Create IAM User for API Access

1. **Go to AWS IAM Console**
   - Navigate to [AWS IAM Console](https://console.aws.amazon.com/iam/)

2. **Create User**
   - Click **"Users"** → **"Create user"**
   - **User name**: `curecloud-user`
   - **Access type**: Programmatic access

3. **Attach Policies**
   - **Attach policies directly**
   - Search and select: `AmazonS3FullAccess`
   - Search and select: `AmazonRDSFullAccess`
   - (For production, use more restrictive policies)

4. **Create Access Key**
   - Click **"Create access key"**
   - **Use case**: Command Line Interface (CLI)
   - **Save the Access Key ID and Secret Access Key immediately!**

---

## ⚙️ Backend Configuration

### Step 1: Update Configuration in main.cpp

**File**: `backend/main.cpp`

**Find this section** (around lines 30-36):
```cpp
// Database connection string for AWS RDS PostgreSQL
std::string db_connection_string = "host=YOUR_RDS_ENDPOINT dbname=YOUR_DB_NAME user=YOUR_USERNAME password=YOUR_PASSWORD";

// AWS credentials and configuration
const Aws::String aws_access_key_id = "YOUR_AWS_ACCESS_KEY_ID";
const Aws::String aws_secret_access_key = "YOUR_AWS_SECRET_KEY";
const Aws::String s3_bucket_name = "YOUR_S3_BUCKET_NAME";
const Aws::String aws_region = "us-east-1";
```

**Replace with your actual values**:
```cpp
// Example configuration (replace with your actual values)
std::string db_connection_string = "host=curecloud-db.xyz123.us-east-1.rds.amazonaws.com dbname=postgres user=admin password=MySecurePassword123";

const Aws::String aws_access_key_id = "AKIAIOSFODNN7EXAMPLE";
const Aws::String aws_secret_access_key = "wJalrXUtnFEMI/K7MDENG/bPxRfiCYEXAMPLEKEY";
const Aws::String s3_bucket_name = "curecloud-patient-images-yourname";
const Aws::String aws_region = "us-east-1";
```

### Step 2: Verify Configuration

**Checklist**:
- ✅ RDS endpoint URL (from RDS console)
- ✅ Database name (usually `postgres`)
- ✅ Database username (from RDS setup)
- ✅ Database password (from RDS setup)
- ✅ AWS Access Key ID (from IAM)
- ✅ AWS Secret Access Key (from IAM)
- ✅ S3 bucket name (from S3 console)
- ✅ AWS region (match your resources)

---

## 🔨 Building and Running

### Step 1: Navigate to Backend Directory

```bash
cd backend
```

### Step 2: Create Build Directory

```bash
mkdir build
cd build
```

### Step 3: Configure with CMake

```bash
cmake ..
```

**If you get library errors**, try specifying library paths:
```bash
# For vcpkg users
cmake .. -DCMAKE_TOOLCHAIN_FILE=[path to vcpkg]/scripts/buildsystems/vcpkg.cmake

# For custom installations
cmake .. -DCMAKE_PREFIX_PATH=/path/to/your/libraries
```

### Step 4: Build the Application

**Linux/macOS**:
```bash
make
```

**Windows (Visual Studio)**:
```bash
cmake --build . --config Release
```

### Step 5: Run the Backend Server

```bash
# Linux/macOS
./CureCloudBackend

# Windows
CureCloudBackend.exe
```

**Expected Output**:
```
Starting CureCloud Backend Server...
Database initialized successfully!
Server starting on port 18080
```

### Step 6: Test Backend Health

**Open new terminal and test**:
```bash
curl http://localhost:18080/health
```

**Expected Response**:
```json
{"status":"healthy"}
```

---

## 🌐 Frontend Setup

### Step 1: Navigate to Frontend Directory

```bash
cd frontend
```

### Step 2: Verify Files

**Ensure these files exist**:
```
frontend/
├── index.html          # Main patient management page
├── research.html       # Research analytics page
├── script.js          # Main page JavaScript
├── research.js        # Research page JavaScript
├── style.css          # Main page styles
└── research.css       # Research page styles
```

### Step 3: Open Frontend

**Method 1: Direct File Opening**
- Navigate to `frontend` folder
- Right-click `index.html`
- Select "Open with" → Your preferred browser

**Method 2: Simple HTTP Server (Recommended)**
```bash
# Python 3
python -m http.server 8000

# Python 2
python -m SimpleHTTPServer 8000

# Node.js (if you have it)
npx http-server -p 8000
```

Then open: `http://localhost:8000`

---

## 🧪 Testing the System

### Step 1: Test Patient Management

1. **Open Frontend**: Navigate to `index.html`
2. **Add Test Patient**:
   - Name: `John Doe`
   - Date of Birth: `1990-01-01`
   - Condition: `Diabetes`
   - Click "Add Patient"

3. **Verify Patient Added**:
   - Check "Patient Records" section
   - Patient should appear in the list

### Step 2: Test File Upload

1. **Add Another Patient** with a file upload
2. **Check S3 Bucket**: Verify file appears in your S3 bucket
3. **Verify Link**: Click "View Medical File" to test S3 URL

### Step 3: Test Research Analytics

1. **Navigate to Research**: Click "🔬 Research Analytics"
2. **Verify Charts Load**: All 4 charts should display
3. **Test Export**: Click "📊 Export Data" to download CSV
4. **Add More Patients**: Add 2-3 more patients with different conditions
5. **Refresh Analytics**: Verify charts update with new data

### Step 4: Test API Endpoints

**Test all endpoints**:
```bash
# Health check
curl http://localhost:18080/health

# Get all patients
curl http://localhost:18080/api/patients

# Get research analytics
curl http://localhost:18080/api/research/analytics

# Export research data
curl http://localhost:18080/api/research/export
```

---

## 🔬 Research Analytics Setup

### Features Available

**Research Dashboard** (`research.html`):
- **Condition Distribution**: Bar chart showing disease prevalence
- **Age Group Analysis**: Pie chart of patient demographics
- **Registration Trends**: Line chart of new patients over time
- **Summary Statistics**: Key metrics overview

**Data Export**:
- **CSV Download**: Anonymized patient data
- **Research Format**: Patient_ID, Age_Group, Condition, Registration_Date

### Using Research Features

1. **Access Research Page**: Click "🔬 Research Analytics" from main page
2. **View Analytics**: Charts automatically load with current data
3. **Filter Data**: Use date range and condition filters
4. **Export Data**: Download anonymized CSV for research
5. **Real-time Updates**: Charts update when you add new patients

---

## 🚨 Troubleshooting

### Common Issues and Solutions

#### 1. Database Connection Errors

**Error**: `Database initialization error: connection failed`

**Solutions**:
- ✅ Verify RDS endpoint URL is correct
- ✅ Check security group allows connections on port 5432
- ✅ Ensure database username and password are correct
- ✅ Verify database is in "Available" status in RDS console
- ✅ Test connection manually:
  ```bash
  psql "host=YOUR_RDS_ENDPOINT dbname=postgres user=YOUR_USERNAME password=YOUR_PASSWORD" -c "SELECT 1;"
  ```

#### 2. S3 Upload Errors

**Error**: `S3 upload failed`

**Solutions**:
- ✅ Verify AWS access keys are correct
- ✅ Check S3 bucket name matches exactly
- ✅ Ensure IAM user has S3 permissions
- ✅ Verify AWS region matches your resources
- ✅ Test S3 access manually with AWS CLI

#### 3. Build Errors

**Error**: `Could not find Crow` or similar library errors

**Solutions**:
- ✅ Install missing libraries using package manager
- ✅ Use vcpkg for Windows: `vcpkg install crow pqxx aws-cpp-sdk-core aws-cpp-sdk-s3`
- ✅ Check CMake can find libraries
- ✅ Verify library installation paths
- ✅ Try specifying CMAKE_PREFIX_PATH

#### 4. Frontend Not Loading Data

**Error**: Patient list shows "Failed to load patient data"

**Solutions**:
- ✅ Ensure backend server is running on port 18080
- ✅ Check browser console for CORS errors
- ✅ Verify API_BASE_URL in script.js matches backend URL
- ✅ Test backend endpoints directly with curl
- ✅ Check firewall/antivirus blocking localhost connections

#### 5. Research Analytics Not Working

**Error**: Charts not loading or showing empty data

**Solutions**:
- ✅ Check browser console for JavaScript errors
- ✅ Verify `/api/research/analytics` endpoint works
- ✅ Ensure you have patient data in database
- ✅ Check Chart.js CDN is loading
- ✅ Test with different browser

#### 6. Port Already in Use

**Error**: `Address already in use`

**Solutions**:
```bash
# Linux/macOS - Kill process on port 18080
sudo lsof -ti:18080 | xargs kill -9

# Windows - Find and kill process
netstat -ano | findstr :18080
taskkill /PID <PID_NUMBER> /F

# Or change port in main.cpp and update script.js
```

### Debug Steps

1. **Check Backend Logs**:
   ```bash
   # Run backend and check console output
   ./CureCloudBackend
   ```

2. **Test Database Connection**:
   ```bash
   psql "host=YOUR_RDS_ENDPOINT dbname=postgres user=YOUR_USERNAME password=YOUR_PASSWORD"
   ```

3. **Test AWS Credentials**:
   ```bash
   aws s3 ls s3://YOUR_BUCKET_NAME
   ```

4. **Browser Developer Tools**:
   - Open F12 Developer Tools
   - Check Console tab for JavaScript errors
   - Check Network tab for failed API calls

5. **Verify All Services**:
   - RDS instance is "Available"
   - S3 bucket exists and is accessible
   - IAM user has correct permissions

---

## 📊 Project Structure

```
cure-cloud-2/
├── backend/
│   ├── CMakeLists.txt          # Build configuration
│   ├── main.cpp               # C++ backend server with research APIs
│   └── build/                 # Build artifacts
│       └── CureCloudBackend    # Compiled executable
├── frontend/
│   ├── index.html             # Main patient management page
│   ├── research.html          # Research analytics dashboard
│   ├── script.js              # Main page JavaScript
│   ├── research.js            # Research page JavaScript
│   ├── style.css              # Main page styles
│   └── research.css           # Research page styles
├── README.md                  # Project overview
├── RESEARCH_SETUP.md          # Research features guide
└── SETUP.md                   # This complete setup guide
```

---

## 🎯 Success Criteria

**Your CureCloud system is working correctly when**:

- ✅ Backend server starts without errors
- ✅ Database connection is successful
- ✅ Frontend loads and displays patient management interface
- ✅ You can add patients through the web interface
- ✅ Patient data appears in the database
- ✅ File uploads work and appear in S3
- ✅ Research analytics page loads with charts
- ✅ CSV export downloads anonymized data
- ✅ All API endpoints respond correctly

---

## 🚀 Next Steps

Once your system is running:

1. **Add Test Data**: Create 10-20 patients with various conditions
2. **Explore Research Features**: Use the analytics dashboard
3. **Export Data**: Download CSV files for analysis
4. **Customize**: Modify charts, add new conditions, etc.
5. **Scale**: Consider adding more patients or features

---

## 📞 Getting Help

If you encounter issues not covered here:

1. **Check this troubleshooting guide**
2. **Review the main README.md**
3. **Check RESEARCH_SETUP.md for research-specific issues**
4. **Verify all prerequisites are installed**
5. **Test each component individually**

---

**🎉 Congratulations!**

You now have a complete healthcare data management system with research analytics capabilities running on AWS cloud infrastructure!

**Happy Coding! 🚀**
