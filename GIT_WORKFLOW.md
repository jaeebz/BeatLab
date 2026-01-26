# 🔄 BeatLab Git Workflow Guide

**Created:** Tuesday, January 27, 2026, 9:39 AM AEDT  
**Status:** Ready for initial setup and commits  
**Backend:** Local Git (ready to push to GitHub/GitLab anytime)

---

## 📋 **Initial Setup (Run ONCE - Right Now)**

### Step 1: Navigate to Project Directory
```bash
cd /Users/jaeebzzeen/Developer/BeatLab
```

### Step 2: Initialize Git Repository
```bash
git init
```
✅ This creates `.git/` hidden directory (already have `.gitignore` in place)

### Step 3: Configure Git User (First Time Only)
```bash
git config user.name "Your Name"
git config user.email "your.email@example.com"
```

**Example:**
```bash
git config user.name "Audio Developer"
git config user.email "developer@example.com"
```

### Step 4: Add All Files to Git Staging
```bash
git add .
```
✅ This stages all files EXCEPT those in `.gitignore`

### Step 5: Create Initial Commit
```bash
git commit -m "Initial commit: BeatLab audio plugin foundation

- Phase 1.0: Complete project design and documentation
- Phase 1.1a: Copy MetricModulationEngine and RhythmEngine headers
- Phase 1.1b: Implement PluginProcessor (audio engine)
- Ready for Phase 1.1c: PluginEditor GUI implementation"
```

### Step 6: (Optional) Add Remote Repository

**If using GitHub:**
```bash
git remote add origin https://github.com/yourusername/BeatLab.git
git branch -M main
git push -u origin main
```

**If using GitLab:**
```bash
git remote add origin https://gitlab.com/yourusername/BeatLab.git
git branch -M main
git push -u origin main
```

**If keeping local only (for now):**
```bash
# Skip the above - your repo is ready locally!
# You can add remote anytime later
```

---

## ✅ **Phase Completion Commits**

After EACH phase is complete, I'll provide exact commit commands. Use this template:

### **After Phase 1.1c (Editor Implementation)**
```bash
git add .
git commit -m "Phase 1.1c: Implement PluginEditor GUI layer

- Implemented PluginEditor.h with component declarations
- Implemented PluginEditor.cpp with full GUI layout
- Left panel: Polyverse controls (nucleus groove, orbit visualization)
- Right panel: PulseWarp controls (warp modulation, grid visualization)
- Parameter attachments to all sliders and controls
- Animation loops for orbit and warp visualizations
- Ready for Phase 1.1d: Build system configuration"
```

### **After Phase 1.1d (Build System)**
```bash
git add .
git commit -m "Phase 1.1d: Configure build system (CMake + JUCE)

- Created CMakeLists.txt with JUCE framework integration
- Configured BeatLab.jucer for VST3 and AU plugin exports
- Added build targets for macOS (Xcode + Command-line)
- Verified dependencies and compiler settings
- Ready for Phase 1.1e: Testing and verification"
```

### **After Phase 1.1e (Test & Verify)**
```bash
git add .
git commit -m "Phase 1.1e: Test and verify plugin functionality

- ✅ Plugin compiles to VST3 format
- ✅ Plugin compiles to AU format
- ✅ Loads successfully in Ableton Live
- ✅ MIDI input working end-to-end
- ✅ GUI controls responding to parameter changes
- ✅ Audio processing verified (no clipping/artifacts)
- ✅ Orbit and warp visualizations animating smoothly
- Phase 1 Complete: BeatLab Foundation Established! 🎉"
```

---

## 🔍 **Daily Workflow Commands**

### **Check Current Status**
```bash
git status
```
Shows which files are staged, unstaged, or untracked.

### **View Recent Commits**
```bash
git log --oneline -10
```
Shows last 10 commits with their hashes.

### **View Detailed Changes**
```bash
git diff
```
Shows what changed since last commit (unstaged changes).

### **Stage Specific File**
```bash
git add path/to/file.cpp
```
Stage just one file instead of all with `git add .`

### **Unstage a File**
```bash
git reset HEAD path/to/file.cpp
```
Remove file from staging area without losing changes.

### **Discard Changes to a File**
```bash
git checkout path/to/file.cpp
```
⚠️ **WARNING:** This permanently discards unsaved changes!

### **View Specific Commit**
```bash
git show <commit-hash>
```
Example: `git show a1b2c3d` shows details of that commit.

---

## 🚀 **Branching (Optional - For Future Features)**

### **Create Feature Branch**
```bash
git checkout -b feature/phase-2-gui-enhancements
```

### **Switch Between Branches**
```bash
git checkout main
git checkout feature/phase-2-gui-enhancements
```

### **View All Branches**
```bash
git branch -a
```

### **Merge Branch into Main**
```bash
git checkout main
git merge feature/phase-2-gui-enhancements
```

---

## 🐛 **Rollback & Recovery**

### **Undo Last Commit (Keep Changes)**
```bash
git reset --soft HEAD~1
```
Changes stay in working directory, ready to re-commit.

### **Undo Last Commit (Discard Changes)**
```bash
git reset --hard HEAD~1
```
⚠️ **WARNING:** This permanently discards changes!

### **Revert Specific Commit (Safe)**
```bash
git revert <commit-hash>
```
Creates a NEW commit that undoes the old one (safe for shared repos).

### **View Commit History with Changes**
```bash
git log -p
```
Shows each commit with its full diff.

---

## 🌐 **Pushing to Remote (When Ready)**

### **First Time: Set Up Remote**
```bash
# GitHub
git remote add origin https://github.com/yourusername/BeatLab.git

# GitLab
git remote add origin https://gitlab.com/yourusername/BeatLab.git

# Verify
git remote -v
```

### **Push to Remote**
```bash
git push -u origin main
```
First push sets up tracking. After that:
```bash
git push
```

### **Pull Latest Changes**
```bash
git pull origin main
```

---

## 📊 **Typical Phase Workflow**

```
1. START OF PHASE
   └─ I provide detailed implementation tasks
   
2. DURING DEVELOPMENT
   └─ You edit files (Source/*.cpp, documentation)
   └─ I track progress via project_progress.md
   
3. PHASE COMPLETE
   ├─ I provide exact commit command ✓
   ├─ You run: git add .
   ├─ You run: git commit -m "..."
   └─ I update project_progress.md with commit reference
   
4. CONTINUOUS BACKUP
   ├─ Every phase is a new commit
   ├─ Can rollback to any point
   └─ Safe to experiment!
```

---

## 📝 **Current Status**

- ✅ `.gitignore` configured (JUCE + CMake optimized)
- ✅ `GIT_WORKFLOW.md` created (this file)
- 📋 Ready to initialize repository
- 🎯 Next: Run "Initial Setup" commands above

---

## ⚡ **Quick Reference**

| Command | Purpose |
|---------|----------|
| `git init` | Initialize repository |
| `git add .` | Stage all changes |
| `git commit -m "message"` | Create commit |
| `git status` | Check current status |
| `git log --oneline` | View commit history |
| `git push` | Push to remote |
| `git pull` | Fetch latest changes |
| `git branch` | Manage branches |
| `git diff` | View changes |
| `git reset --hard HEAD~1` | Undo last commit ⚠️ |

---

## 🎯 **Next Steps**

1. ✅ You already have `.gitignore` in place
2. 📋 Run "Initial Setup" commands from this guide
3. 🚀 I'll provide commit commands after each phase
4. 📊 All commits will be referenced in `project_progress.md`

---

*Last Updated: Tuesday, January 27, 2026, 9:39 AM AEDT*  
*Ready for development with full version control! 🎉*
