#!/usr/bin/env bash

# Exit immediately if a command exits with a non-zero status
set -e

GREEN='\033[0;32m'
RED='\033[0;31m'
YELLOW='\033[1;33m'
NC='\033[0m' # No Color

echo -e "${YELLOW}Starting GitHub deployment assistant...${NC}"

# 1. Check if git is initialized
if [ ! -d .git ]; then
    echo -e "${YELLOW}Initializing git repository...${NC}"
    git init
    git branch -m main
fi

# 2. Check if GitHub CLI is installed
if ! command -v gh &> /dev/null; then
    echo -e "${RED}Error: GitHub CLI (gh) is not installed on your system.${NC}"
    echo -e "Please install it or push manually. Instructions: https://cli.github.com"
    exit 1
fi

# 3. Check GitHub CLI authentication status
echo -e "Checking GitHub authentication..."
if ! gh auth status &> /dev/null; then
    echo -e "${RED}Error: GitHub CLI is not logged in or token is expired.${NC}"
    echo -e "${YELLOW}Please run the following command in your terminal to authenticate first:${NC}"
    echo -e "  ${GREEN}gh auth login${NC}"
    echo -e "${YELLOW}Once authenticated, run this script again.${NC}"
    exit 1
fi

# 4. Stage and commit files locally
echo -e "Staging files..."
git add .

# Check if there are changes to commit
if git diff-index --quiet HEAD --; then
    echo -e "No changes to commit (already up to date)."
else
    echo -e "Creating initial commit..."
    git commit -m "Initial commit: Multi-MCU Keyboard Firmware & Simulator"
fi

# 5. Check if remote origin already exists
if git remote | grep -q "origin"; then
    echo -e "Remote 'origin' already configured. Pushing to branch 'main'..."
    git push -u origin main
else
    echo -e "Creating new GitHub repository 'dual-mcu-keyboard-firmware'..."
    # Create the remote public repository, add the remote "origin", and push the main branch
    gh repo create dual-mcu-keyboard-firmware --public --source=. --remote=origin --push
fi

echo -e "${GREEN}SUCCESS! Your project has been successfully pushed to GitHub!${NC}"
echo -e "GitHub Repository URL: ${GREEN}$(git remote get-url origin)${NC}"
echo -e ""
echo -e "${YELLOW}To make your interactive simulator dashboard live on the web:${NC}"
echo -e "1. Go to your repository settings page on GitHub."
echo -e "2. Click on 'Pages' in the left-hand menu."
echo -e "3. Under 'Build and deployment', set the Branch source to 'main' and folder to '/dashboard'."
echo -e "4. Click 'Save'. In a minute, your dashboard will be hosted online for free!"
