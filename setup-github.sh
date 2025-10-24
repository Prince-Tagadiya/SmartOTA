#!/bin/bash

# SmartOTA GitHub Repository Setup Script
# This script helps set up the GitHub repository for SmartOTA

echo "🚀 Setting up SmartOTA GitHub Repository"
echo "========================================"

# Check if git is installed
if ! command -v git &> /dev/null; then
    echo "❌ Git is not installed. Please install Git first."
    exit 1
fi

# Initialize git repository if not already initialized
if [ ! -d ".git" ]; then
    echo "📁 Initializing Git repository..."
    git init
fi

# Add all files
echo "📝 Adding files to Git..."
git add .

# Create initial commit
echo "💾 Creating initial commit..."
git commit -m "Initial release: SmartOTA v1.0.0

- Professional ESP8266 OTA library
- WiFi setup portal with custom credentials
- Web dashboard with responsive design
- Wireless serial monitor
- WiFi network scanner
- LED status indicators
- Factory reset functionality
- Password management system
- Multiple example implementations
- Comprehensive documentation

Developed by Prince Tagadiya"

# Set up remote repository
echo "🔗 Setting up remote repository..."
git remote add origin https://github.com/princetagadiya11/SmartOTA.git

# Create main branch
echo "🌿 Creating main branch..."
git branch -M main

echo "✅ Repository setup complete!"
echo ""
echo "📋 Next steps:"
echo "1. Push to GitHub: git push -u origin main"
echo "2. Create releases on GitHub"
echo "3. Submit to Arduino Library Manager"
echo ""
echo "🔗 Repository URL: https://github.com/princetagadiya11/SmartOTA"
echo "📧 Contact: princetagadiya11@gmail.com"
