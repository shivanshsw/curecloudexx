# 🔬 CureCloud Research Analytics Setup Guide

This guide will help you set up and use the new research analytics features in CureCloud.

## 📋 What's New

The research analytics module adds:
- **Research Dashboard**: Visual analytics for medical data
- **Condition Analysis**: Disease distribution charts
- **Age Group Analysis**: Patient demographics
- **Trend Analysis**: Patient registration over time
- **Data Export**: Anonymized CSV downloads for research

## 🚀 Quick Start

### 1. Update Your Backend

**Files Modified:**
- `backend/main.cpp` - Added research analytics functions and API endpoints

**New API Endpoints:**
- `GET /api/research/analytics` - Get analytics data
- `GET /api/research/export` - Export anonymized data as CSV

### 2. Add New Frontend Files

**New Files Created:**
- `frontend/research.html` - Research dashboard page
- `frontend/research.js` - Research page JavaScript
- `frontend/research.css` - Research page styles

**Files Modified:**
- `frontend/index.html` - Added navigation link to research page

### 3. Rebuild and Run

```bash
cd backend
mkdir -p build && cd build
cmake ..
make
./CureCloudBackend
```

### 4. Access Research Features

1. Open `frontend/index.html` in your browser
2. Click "🔬 Research Analytics" in the header
3. View analytics charts and export data

## 🔧 Detailed Setup Instructions

### Backend Setup

#### 1. Verify Dependencies

Make sure you have these libraries installed:

**Ubuntu/Debian:**
```bash
sudo apt update
sudo apt install build-essential cmake libpqxx-dev postgresql-client
```

**macOS (Homebrew):**
```bash
brew install cmake libpqxx postgresql
```

**Windows (vcpkg):**
```bash
vcpkg install crow pqxx aws-cpp-sdk-core aws-cpp-sdk-s3
```

#### 2. Update CMakeLists.txt (if needed)

The existing CMakeLists.txt should work, but if you get compilation errors, ensure it includes:

```cmake
# Required includes
include_directories(${PostgreSQL_INCLUDE_DIRS})
include_directories(${CMAKE_SOURCE_DIR})

# Required libraries
target_link_libraries(CureCloudBackend 
    ${PostgreSQL_LIBRARIES}
    pqxx::pqxx
    aws-cpp-sdk-core
    aws-cpp-sdk-s3
    Crow::Crow
    pthread
    ssl
    crypto
)
```

#### 3. Configure AWS Credentials

**IMPORTANT**: Update your AWS credentials in `backend/main.cpp`:

```cpp
// Replace these with your actual AWS credentials
std::string db_connection_string = "host=YOUR_RDS_ENDPOINT dbname=YOUR_DB_NAME user=YOUR_USERNAME password=YOUR_PASSWORD";
const Aws::String aws_access_key_id = "YOUR_AWS_ACCESS_KEY_ID";
const Aws::String aws_secret_access_key = "YOUR_AWS_SECRET_KEY";
const Aws::String s3_bucket_name = "YOUR_S3_BUCKET_NAME";
```

### Frontend Setup

#### 1. File Structure

Ensure your frontend directory has:
```
frontend/
├── index.html          # Main patient management page
├── research.html       # NEW: Research analytics page
├── script.js           # Main page JavaScript
├── research.js         # NEW: Research page JavaScript
├── style.css           # Main page styles
└── research.css        # NEW: Research page styles
```

#### 2. Browser Requirements

- Modern web browser (Chrome, Firefox, Safari, Edge)
- JavaScript enabled
- Chart.js CDN access (automatically loaded)

### Database Setup

#### 1. Verify Database Schema

The research features use the existing `patients` table. Ensure it has:

```sql
CREATE TABLE IF NOT EXISTS patients (
    id SERIAL PRIMARY KEY,
    name VARCHAR(255) NOT NULL,
    dob DATE NOT NULL,
    condition VARCHAR(255) NOT NULL,
    image_url VARCHAR(500),
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP
);
```

#### 2. Test Database Connection

```bash
# Test PostgreSQL connection
psql "host=YOUR_RDS_ENDPOINT dbname=YOUR_DB_NAME user=YOUR_USERNAME password=YOUR_PASSWORD" -c "SELECT COUNT(*) FROM patients;"
```

## 📊 Using Research Features

### Research Dashboard

1. **Access**: Click "🔬 Research Analytics" from the main page
2. **Charts Available**:
   - **Condition Distribution**: Bar chart showing disease prevalence
   - **Age Group Analysis**: Pie chart of patient demographics
   - **Registration Trends**: Line chart of new patients over time
   - **Summary Statistics**: Key metrics overview

### Data Export

1. **Export Process**:
   - Click "📊 Export Data" button
   - CSV file downloads automatically
   - Data is anonymized (names replaced with Patient_001, etc.)

2. **Export Format**:
   ```csv
   Patient_ID,Age_Group,Condition,Registration_Date
   Patient_001,30-44,Diabetes,2024-01-15
   Patient_002,18-29,Hypertension,2024-01-16
   ```

### Filtering Data

1. **Date Range**: Filter by registration date
2. **Condition**: Filter by specific medical condition
3. **Apply**: Click "Apply Filters" to update charts

## 🧪 Testing the Features

### 1. Add Test Data

Add some patients through the main interface to test analytics:

```javascript
// Example test data to add via the form:
// Patient 1: John Doe, 1990-01-01, Diabetes
// Patient 2: Jane Smith, 1985-05-15, Hypertension
// Patient 3: Bob Johnson, 1995-12-10, Asthma
```

### 2. Verify API Endpoints

Test the new endpoints directly:

```bash
# Test analytics endpoint
curl http://localhost:18080/api/research/analytics

# Test export endpoint
curl http://localhost:18080/api/research/export
```

### 3. Check Charts

- Verify all 4 charts display correctly
- Check that data updates when you add new patients
- Test filter functionality
- Test CSV export

## 🔍 Troubleshooting

### Common Issues

#### 1. Charts Not Loading

**Problem**: Research page shows empty charts
**Solution**: 
- Check browser console for JavaScript errors
- Verify backend is running on port 18080
- Test API endpoint: `curl http://localhost:18080/api/research/analytics`

#### 2. Export Not Working

**Problem**: CSV download fails
**Solution**:
- Check browser popup blocker settings
- Verify backend export endpoint works
- Check browser console for errors

#### 3. Backend Compilation Errors

**Problem**: CMake or make fails
**Solution**:
- Install missing dependencies
- Check CMakeLists.txt configuration
- Verify library paths

#### 4. Database Connection Issues

**Problem**: Analytics show no data
**Solution**:
- Verify database credentials in main.cpp
- Check RDS instance is running
- Test database connection manually

### Debug Steps

1. **Check Backend Logs**:
   ```bash
   # Run backend and check console output
   ./CureCloudBackend
   ```

2. **Test API Endpoints**:
   ```bash
   # Health check
   curl http://localhost:18080/health
   
   # Analytics data
   curl http://localhost:18080/api/research/analytics
   ```

3. **Browser Developer Tools**:
   - Open F12 Developer Tools
   - Check Console tab for JavaScript errors
   - Check Network tab for failed API calls

## 📈 Research Use Cases

### Academic Research

1. **Population Health Studies**: Analyze disease distribution patterns
2. **Demographic Analysis**: Study age-related health trends
3. **Temporal Analysis**: Track health patterns over time
4. **Data Export**: Download anonymized datasets for statistical analysis

### Healthcare Analytics

1. **Resource Planning**: Understand patient demographics for staffing
2. **Disease Surveillance**: Monitor condition prevalence
3. **Trend Analysis**: Identify emerging health patterns
4. **Quality Improvement**: Use data for healthcare optimization

## 🔒 Data Privacy & Anonymization

### Anonymization Features

- **Patient Names**: Replaced with "Patient_001", "Patient_002", etc.
- **Age Groups**: Categorized into ranges (0-17, 18-29, etc.)
- **Medical Data**: Preserved for research purposes
- **Timestamps**: Kept for temporal analysis

### Privacy Considerations

- **No Personal Identifiers**: Names are anonymized in exports
- **Aggregated Data**: Charts show summary statistics, not individual records
- **Research Use Only**: Data should be used for legitimate research purposes
- **Compliance**: Consider HIPAA requirements for production use

## 🚀 Next Steps

### Potential Enhancements

1. **Advanced Filtering**: More filter options (age range, multiple conditions)
2. **Statistical Analysis**: Add statistical significance testing
3. **Machine Learning**: Predictive analytics for health outcomes
4. **Real-time Updates**: Live data streaming for real-time research
5. **Collaborative Features**: Multi-user research dashboards

### Integration Opportunities

1. **External Datasets**: Import data from other healthcare systems
2. **API Integration**: Connect with health data APIs
3. **Visualization Libraries**: Add more chart types (heatmaps, scatter plots)
4. **Export Formats**: Support for JSON, XML, and other formats

## 📞 Support

If you encounter issues:

1. Check this troubleshooting guide
2. Review the main README.md for general setup
3. Check browser console for JavaScript errors
4. Verify all dependencies are installed
5. Test API endpoints individually

---

**Happy Researching! 🔬**

The research analytics features are designed to be simple, effective, and appropriate for college-level projects while providing real value for healthcare data analysis.
