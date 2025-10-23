# 🏥 CureCloud - Healthcare Data Management System

A Cloud and Big Data Approach to Healthcare Data Management

## 📋 Project Overview

CureCloud is a comprehensive healthcare data management system designed to demonstrate modern cloud computing and big data technologies in healthcare. The project aims to create a secure, scalable platform for managing patient records, medical files, and healthcare analytics.

### 🎯 Project Goals

Our project follows a structured 5-month development plan:

- **Month 1**: Foundational understanding of healthcare data management (HDM)
- **Months 2-3**: Cloud computing implementation in healthcare
- **Months 3-4**: Big data analytics and processing
- **Month 5**: Prototype development and case studies

## 🏗️ Architecture

```
┌─────────────────┐    ┌─────────────────┐    ┌─────────────────┐
│   Frontend      │    │    Backend      │    │   Cloud        │
│   (Web UI)      │◄──►│   (C++ API)     │◄──►│   Services      │
│                 │    │                 │    │                 │
│ • HTML5         │    │ • Crow Framework│    │ • AWS S3        │
│ • CSS3          │    │ • PostgreSQL   │    │ • AWS RDS       │
│ • JavaScript    │    │ • AWS SDK      │    │ • HIPAA Ready   │
│ • Chart.js      │    │ • REST API     │    │                 │
└─────────────────┘    └─────────────────┘    └─────────────────┘
```

## 🛠️ Technology Stack

### Backend Technologies
- **Language**: C++17
- **Web Framework**: [Crow](https://github.com/CrowCpp/Crow) - Modern C++ micro web framework
- **Database**: PostgreSQL with libpqxx C++ interface
- **Cloud Services**: AWS SDK for C++
- **Build System**: CMake 3.10+
- **Libraries**:
  - `aws-cpp-sdk-core` - AWS Core SDK
  - `aws-cpp-sdk-s3` - AWS S3 integration
  - `pqxx` - PostgreSQL C++ interface
  - `pthread` - Multi-threading support
  - `ssl/crypto` - Secure communications

### Frontend Technologies
- **Markup**: HTML5
- **Styling**: CSS3 with modern features (Grid, Flexbox, Gradients)
- **Scripting**: Vanilla JavaScript (ES6+)
- **Visualization**: Chart.js for data analytics
- **Design**: Responsive design with mobile-first approach

### Cloud Infrastructure
- **Storage**: AWS S3 for medical file storage
- **Database**: AWS RDS PostgreSQL for patient records
- **Security**: AWS IAM for access management
- **Region**: Configurable (default: us-east-1)

### Development Tools
- **Version Control**: Git
- **Build**: CMake with cross-platform support
- **Package Management**: vcpkg (recommended for C++ libraries)

## 📁 Project Structure

```
cure-cloud-2/
├── backend/
│   ├── CMakeLists.txt          # Build configuration
│   ├── main.cpp               # C++ backend server
│   └── build/                 # Build artifacts
│       └── CureCloudNoDeps.exe
├── frontend/
│   ├── index.html             # Main web interface
│   ├── script.js              # Frontend JavaScript
│   └── style.css              # Styling and UI
└── README.md                  # Project documentation
```

## ✅ Current Features (Implemented)

### Core Functionality
- **Patient Management**: Create, view, and manage patient records
- **Medical File Upload**: Support for images, PDFs, and documents
- **Real-time Dashboard**: Live patient statistics and analytics
- **Data Visualization**: Interactive charts showing patient distribution by condition
- **RESTful API**: Clean API endpoints for data operations

### Technical Features
- **Cloud Storage**: Automatic file upload to AWS S3
- **Database Integration**: PostgreSQL for structured data storage
- **Responsive UI**: Mobile-friendly interface
- **Error Handling**: Comprehensive error management
- **CORS Support**: Cross-origin resource sharing enabled

### API Endpoints
- `GET /api/patients` - Fetch all patients
- `POST /api/patients` - Create new patient
- `POST /api/patients/<id>/upload` - Upload file for patient
- `GET /health` - Health check endpoint

## 🚧 Planned Features (Future Development)

### Phase 1: HIPAA Compliance & Security
- [ ] **Environment Variables**: Move credentials out of source code
- [ ] **Data Encryption**: Encrypt data in transit and at rest
- [ ] **User Authentication**: Implement secure login system
- [ ] **Audit Logging**: Track all data access and modifications
- [ ] **HTTPS Support**: Secure communications
- [ ] **Data Backup**: Automated backup and recovery

### Phase 2: Big Data Analytics
- [ ] **Apache Spark Integration**: Large-scale data processing
- [ ] **Data Lake Architecture**: Structured data lake for research
- [ ] **Predictive Analytics**: Hospital bed occupancy prediction
- [ ] **Machine Learning Models**: Health outcome predictions
- [ ] **Population Health**: Community health insights

### Phase 3: Advanced Features
- [ ] **Wearable Device Integration**: Fitness tracker data import
- [ ] **Real-time Monitoring**: Continuous health tracking
- [ ] **Personalized Recommendations**: AI-driven health suggestions
- [ ] **Research Dashboard**: Tools for medical researchers
- [ ] **Data Export**: Anonymized dataset export for research

### Phase 4: Scalability & Performance
- [ ] **Microservices Architecture**: Service decomposition
- [ ] **Load Balancing**: Handle multiple concurrent users
- [ ] **Caching**: Redis for improved performance
- [ ] **Monitoring**: Application performance monitoring
- [ ] **Auto-scaling**: Dynamic resource allocation

## 🚀 Getting Started

### Prerequisites
- C++ Compiler (GCC 7+ or Clang 6+)
- CMake 3.10+
- AWS Account with S3 and RDS access
- PostgreSQL development libraries

### Installation

1. **Clone the repository**
   ```bash
   git clone <repository-url>
   cd cure-cloud-2
   ```

2. **Install dependencies**
   ```bash
   # Ubuntu/Debian
   sudo apt update
   sudo apt install build-essential cmake libpqxx-dev postgresql-client
   
   # macOS (with Homebrew)
   brew install cmake libpqxx postgresql
   ```

3. **Configure AWS services**
   - Create S3 bucket for file storage
   - Set up RDS PostgreSQL database
   - Configure IAM user with appropriate permissions

4. **Update configuration**
```cpp
   // Edit backend/main.cpp
std::string db_connection_string = "host=YOUR_RDS_ENDPOINT dbname=YOUR_DB_NAME user=YOUR_USERNAME password=YOUR_PASSWORD";
const Aws::String aws_access_key_id = "YOUR_AWS_ACCESS_KEY_ID";
const Aws::String aws_secret_access_key = "YOUR_AWS_SECRET_KEY";
const Aws::String s3_bucket_name = "YOUR_S3_BUCKET_NAME";
```

5. **Build and run**
```bash
cd backend
   mkdir build && cd build
cmake ..
   make
./CureCloudBackend
```

6. **Access the application**
   - Backend: `http://localhost:18080`
   - Frontend: Open `frontend/index.html` in your browser

## 🔒 Security Considerations

### Current Security Status
- ⚠️ **Credentials in source code** - Needs immediate attention
- ⚠️ **No encryption** - Data transmitted in plain text
- ⚠️ **No authentication** - Open access to all endpoints
- ⚠️ **No audit logging** - No tracking of data access

### Planned Security Improvements
- 🔐 **Environment-based configuration**
- 🔐 **End-to-end encryption**
- 🔐 **Role-based access control**
- 🔐 **Comprehensive audit trails**
- 🔐 **HIPAA compliance framework**

## 📊 Performance Metrics

### Current Capabilities
- **Concurrent Users**: ~10-50 (limited by single-threaded design)
- **File Upload Size**: Up to 5GB (AWS S3 limit)
- **Database Records**: Thousands of patients
- **Response Time**: <200ms for typical operations

### Scalability Targets
- **Concurrent Users**: 1000+
- **Data Volume**: Petabytes (with data lake)
- **Processing Speed**: Real-time analytics
- **Availability**: 99.9% uptime

## 🤝 Contributing

We welcome contributions! Please see our contribution guidelines:

1. Fork the repository
2. Create a feature branch
3. Make your changes
4. Add tests if applicable
5. Submit a pull request

## 📄 License

This project is licensed under the MIT License - see the LICENSE file for details.

## 📞 Support

For questions, issues, or contributions:
- Create an issue in the repository
- Contact the development team
- Check the troubleshooting section in the documentation

## 🎓 Educational Value

This project serves as an excellent learning resource for:
- **Cloud Computing**: AWS services integration
- **Big Data**: Scalable data processing concepts
- **Healthcare IT**: Medical data management
- **Modern C++**: Advanced C++ features and frameworks
- **Web Development**: Full-stack application development
- **DevOps**: Build systems and deployment

---

**Note**: This is a learning project and should not be used in production environments without proper security hardening and compliance measures.

---

*Built with ❤️ for healthcare innovation*