@echo off

rem git init --initial-branch={name}

// create repository
git init --initial-branch=main
git add .gitignore
git add .git.*.cmd
git commit -m "Repository created"

// initial commit
git add .
git commit -m "Initial commit"