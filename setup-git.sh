#!/bin/bash

# BeatLab Git Setup Script
# Automated initial Git configuration and first commit
# Run once: chmod +x setup-git.sh && ./setup-git.sh

set -e  # Exit on error

echo "🚀 Starting BeatLab Git Repository Setup..."
echo ""

# Check if already a git repo
if [ -d .git ]; then
    echo "⚠️  Git repository already exists!"
    echo "Skipping initialization."
    echo ""
else
    echo "🔄 Initializing Git repository..."
    git init
    echo "✅ Git repository initialized!"
    echo ""
fi

# Configure user (optional - will use global if not set)
echo "📍 Configuring Git user..."
echo "Would you like to set local Git user? (y/n)"
read -r configure_user

if [ "$configure_user" = "y" ] || [ "$configure_user" = "Y" ]; then
    echo "Enter your name:"
    read -r user_name
    echo "Enter your email:"
    read -r user_email
    
    git config user.name "$user_name"
    git config user.email "$user_email"
    echo "✅ Git user configured: $user_name <$user_email>"
    echo ""
else
    echo "✔️ Using global Git configuration"
    echo ""
fi

# Check for .gitignore
if [ -f .gitignore ]; then
    echo "✅ .gitignore found and ready!"
else
    echo "⚠️ .gitignore not found - please create it first"
    exit 1
fi

echo ""
echo "📋 Staging all files..."
git add .
echo "✅ Files staged!"

echo ""
echo "📝 Creating initial commit..."
git commit -m "Initial commit: BeatLab audio plugin foundation

- Phase 1.0: Complete project design and documentation
- Phase 1.1a: Copy MetricModulationEngine and RhythmEngine headers
- Phase 1.1b: Implement PluginProcessor (audio engine)
- Ready for Phase 1.1c: PluginEditor GUI implementation
- Full documentation and project structure in place
- Git workflow configured for version control"

echo "✅ Initial commit created!"
echo ""

# Show commit info
echo "🐍 Recent commits:"
git log --oneline -3
echo ""

# Ask about remote
echo "🌐 Would you like to add a remote repository? (y/n)"
read -r add_remote

if [ "$add_remote" = "y" ] || [ "$add_remote" = "Y" ]; then
    echo "Enter remote URL (e.g., https://github.com/username/BeatLab.git):"
    read -r remote_url
    
    git remote add origin "$remote_url"
    git branch -M main
    echo "✅ Remote added: $remote_url"
    echo ""
    echo "🚀 Ready to push! Run:"
    echo "   git push -u origin main"
    echo ""
else
    echo "✔️ Skipped remote setup. You can add it later with:"
    echo "   git remote add origin <url>"
    echo "   git push -u origin main"
    echo ""
fi

echo "🎉 BeatLab Git setup complete!"
echo "📚 Reference: GIT_WORKFLOW.md for detailed commands"
echo ""
echo "🔄 Next steps:"
echo "  1. Make changes to source files"
echo "  2. Run: git add ."
echo "  3. Run: git commit -m \"Your message\""
echo "  4. (Optional) Run: git push"
echo ""
