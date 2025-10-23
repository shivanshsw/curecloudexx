/**
 * CureCloud Research Analytics JavaScript
 * Handles research data visualization and analysis
 */

// Configuration
const API_BASE_URL = 'http://localhost:18080/api';

// Global variables
let conditionChart = null;
let ageGroupChart = null;
let trendChart = null;
let currentFilters = {};

// =============================================================================
// UTILITY FUNCTIONS
// =============================================================================

/**
 * Show status message to user
 */
function showStatus(message, type = 'info') {
    const statusElement = document.getElementById('statusMessage');
    statusElement.textContent = message;
    statusElement.className = `status-message ${type}`;
    statusElement.style.display = 'block';
    
    setTimeout(() => {
        statusElement.style.display = 'none';
    }, 5000);
}

/**
 * Show/hide loading overlay
 */
function toggleLoading(show) {
    const loadingOverlay = document.getElementById('loadingOverlay');
    loadingOverlay.style.display = show ? 'flex' : 'none';
}

/**
 * Calculate age from date of birth
 */
function calculateAge(dob) {
    const today = new Date();
    const birthDate = new Date(dob);
    let age = today.getFullYear() - birthDate.getFullYear();
    const monthDiff = today.getMonth() - birthDate.getMonth();
    
    if (monthDiff < 0 || (monthDiff === 0 && today.getDate() < birthDate.getDate())) {
        age--;
    }
    
    return age;
}

/**
 * Get age group category
 */
function getAgeGroup(age) {
    if (age < 18) return '0-17';
    if (age < 30) return '18-29';
    if (age < 45) return '30-44';
    if (age < 60) return '45-59';
    return '60+';
}

// =============================================================================
// API FUNCTIONS
// =============================================================================

/**
 * Fetch research analytics data
 */
async function fetchResearchData() {
    try {
        const response = await fetch(`${API_BASE_URL}/research/analytics`);
        
        if (!response.ok) {
            throw new Error(`HTTP error! status: ${response.status}`);
        }
        
        const data = await response.json();
        return data;
    } catch (error) {
        console.error('Error fetching research data:', error);
        showStatus('Failed to load research data. Please check if the backend server is running.', 'error');
        return null;
    }
}

/**
 * Export research data as CSV
 */
async function exportResearchData() {
    try {
        toggleLoading(true);
        showStatus('Preparing data export...', 'info');
        
        const response = await fetch(`${API_BASE_URL}/research/export`);
        
        if (!response.ok) {
            throw new Error(`HTTP error! status: ${response.status}`);
        }
        
        const csvData = await response.text();
        
        // Create and download file
        const blob = new Blob([csvData], { type: 'text/csv' });
        const url = window.URL.createObjectURL(blob);
        const a = document.createElement('a');
        a.href = url;
        a.download = `curecloud-research-data-${new Date().toISOString().split('T')[0]}.csv`;
        document.body.appendChild(a);
        a.click();
        document.body.removeChild(a);
        window.URL.revokeObjectURL(url);
        
        showStatus('Data exported successfully!', 'success');
        
    } catch (error) {
        console.error('Error exporting data:', error);
        showStatus('Failed to export data.', 'error');
    } finally {
        toggleLoading(false);
    }
}

// =============================================================================
// CHART FUNCTIONS
// =============================================================================

/**
 * Create condition distribution chart
 */
function createConditionChart(data) {
    const ctx = document.getElementById('conditionChart').getContext('2d');
    
    // Destroy existing chart
    if (conditionChart) {
        conditionChart.destroy();
    }
    
    const conditions = Object.keys(data.conditions);
    const counts = Object.values(data.conditions);
    
    conditionChart = new Chart(ctx, {
        type: 'bar',
        data: {
            labels: conditions,
            datasets: [{
                label: 'Number of Patients',
                data: counts,
                backgroundColor: [
                    '#667eea', '#764ba2', '#f093fb', '#f5576c',
                    '#4facfe', '#00f2fe', '#43e97b', '#38f9d7'
                ],
                borderWidth: 2,
                borderRadius: 8
            }]
        },
        options: {
            responsive: true,
            maintainAspectRatio: false,
            plugins: {
                title: {
                    display: true,
                    text: 'Distribution of Medical Conditions',
                    font: { size: 14, weight: 'bold' }
                }
            },
            scales: {
                y: {
                    beginAtZero: true,
                    ticks: { stepSize: 1 }
                }
            }
        }
    });
}

/**
 * Create age group analysis chart
 */
function createAgeGroupChart(data) {
    const ctx = document.getElementById('ageGroupChart').getContext('2d');
    
    if (ageGroupChart) {
        ageGroupChart.destroy();
    }
    
    const ageGroups = Object.keys(data.ageGroups);
    const counts = Object.values(data.ageGroups);
    
    ageGroupChart = new Chart(ctx, {
        type: 'pie',
        data: {
            labels: ageGroups,
            datasets: [{
                data: counts,
                backgroundColor: [
                    '#667eea', '#764ba2', '#f093fb', '#f5576c', '#4facfe'
                ],
                borderWidth: 2
            }]
        },
        options: {
            responsive: true,
            maintainAspectRatio: false,
            plugins: {
                title: {
                    display: true,
                    text: 'Patient Distribution by Age Group',
                    font: { size: 14, weight: 'bold' }
                },
                legend: {
                    position: 'bottom'
                }
            }
        }
    });
}

/**
 * Create trend analysis chart
 */
function createTrendChart(data) {
    const ctx = document.getElementById('trendChart').getContext('2d');
    
    if (trendChart) {
        trendChart.destroy();
    }
    
    const months = Object.keys(data.trends);
    const counts = Object.values(data.trends);
    
    trendChart = new Chart(ctx, {
        type: 'line',
        data: {
            labels: months,
            datasets: [{
                label: 'New Patients',
                data: counts,
                borderColor: '#667eea',
                backgroundColor: 'rgba(102, 126, 234, 0.1)',
                borderWidth: 3,
                fill: true,
                tension: 0.4
            }]
        },
        options: {
            responsive: true,
            maintainAspectRatio: false,
            plugins: {
                title: {
                    display: true,
                    text: 'Patient Registration Trends Over Time',
                    font: { size: 14, weight: 'bold' }
                }
            },
            scales: {
                y: {
                    beginAtZero: true,
                    ticks: { stepSize: 1 }
                }
            }
        }
    });
}

/**
 * Display summary statistics
 */
function displaySummaryStats(data) {
    const summaryElement = document.getElementById('summaryStats');
    
    const totalPatients = data.summary.totalPatients;
    const avgAge = data.summary.averageAge;
    const topCondition = data.summary.topCondition;
    const recentPatients = data.summary.recentPatients;
    
    summaryElement.innerHTML = `
        <div class="stat-item">
            <span class="stat-label">Total Patients:</span>
            <span class="stat-value">${totalPatients}</span>
        </div>
        <div class="stat-item">
            <span class="stat-label">Average Age:</span>
            <span class="stat-value">${avgAge.toFixed(1)} years</span>
        </div>
        <div class="stat-item">
            <span class="stat-label">Most Common Condition:</span>
            <span class="stat-value">${topCondition}</span>
        </div>
        <div class="stat-item">
            <span class="stat-label">New Patients (Last 30 days):</span>
            <span class="stat-value">${recentPatients}</span>
        </div>
    `;
}

// =============================================================================
// FILTER FUNCTIONS
// =============================================================================

/**
 * Populate condition filter dropdown
 */
function populateConditionFilter(conditions) {
    const select = document.getElementById('conditionFilter');
    
    // Clear existing options except "All Conditions"
    select.innerHTML = '<option value="">All Conditions</option>';
    
    // Add condition options
    Object.keys(conditions).forEach(condition => {
        const option = document.createElement('option');
        option.value = condition;
        option.textContent = condition;
        select.appendChild(option);
    });
}

/**
 * Apply filters and refresh data
 */
async function applyFilters() {
    const dateFrom = document.getElementById('dateFrom').value;
    const dateTo = document.getElementById('dateTo').value;
    const condition = document.getElementById('conditionFilter').value;
    
    currentFilters = {
        dateFrom: dateFrom || null,
        dateTo: dateTo || null,
        condition: condition || null
    };
    
    try {
        toggleLoading(true);
        await loadResearchData();
        showStatus('Filters applied successfully!', 'success');
    } catch (error) {
        showStatus('Failed to apply filters.', 'error');
    } finally {
        toggleLoading(false);
    }
}

// =============================================================================
// MAIN FUNCTIONS
// =============================================================================

/**
 * Load and display research data
 */
async function loadResearchData() {
    try {
        const data = await fetchResearchData();
        
        if (!data) {
            return;
        }
        
        // Create charts
        createConditionChart(data);
        createAgeGroupChart(data);
        createTrendChart(data);
        displaySummaryStats(data);
        
        // Populate filters
        populateConditionFilter(data.conditions);
        
    } catch (error) {
        console.error('Error loading research data:', error);
        showStatus('Failed to load research data.', 'error');
    }
}

/**
 * Initialize the research page
 */
async function init() {
    try {
        // Add event listeners
        document.getElementById('applyFilters').addEventListener('click', applyFilters);
        document.getElementById('exportData').addEventListener('click', exportResearchData);
        
        // Load initial data
        await loadResearchData();
        
        console.log('Research analytics initialized successfully!');
        
    } catch (error) {
        console.error('Failed to initialize research analytics:', error);
        showStatus('Failed to initialize research analytics.', 'error');
    }
}

// =============================================================================
// START APPLICATION
// =============================================================================

document.addEventListener('DOMContentLoaded', init);
