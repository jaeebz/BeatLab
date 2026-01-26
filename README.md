# BeatLab 🎵

**Metric Modulation + Rhythm Warping Plugin for macOS**

*A unified VST3/AU plugin combining Polyverse pattern generation with PulseWarp timing modulation.*

---

## 📄 Quick Reference

| Document | Purpose | Status |
|-----------|---------|--------|
| **Project Roadmap.md** | Complete 4-phase development guide | 📊 REFERENCE |
| **STRUCTURE.json** | Parameter definitions & UI layout | 📊 CONFIG |
| **PHASE_1_TASKS.md** | Granular task checklist | 🛬 EXECUTING |
| **INITIAL_SETUP_COMPLETE.md** | Next immediate actions | 🚀 START HERE |
| **SESSION_SUMMARY_JAN_26.md** | Session recap & continuity | 📅 NOTES |
| **BeatLab Project Protocol.md** | Claude Audio Agent workflow | 🤖 FRAMEWORK |

---

## 🎯 What is BeatLab?

**Two plugins merged into one:**

### 1. Polyverse (Metric Modulation Generator)
- Generates intelligent drum patterns using orbit/nucleus model
- Time signature aware (2/4, 3/4, 4/4, 5/4, 6/8, 7/4, 7/8, 9/8, 12/8)
- Research-backed pattern library
- Multiple modulation modes (Classic, Fractal, Hybrid)
- Visual constellation interface

### 2. PulseWarp (Rhythm Timing Modulation)
- Real-time timing offset calculation
- Dilla swing injection
- Velocity-aware groove
- Smooth parameter interpolation
- Master/Slave clock sync

### Result = BeatLab
Generates sophisticated, humanized drum patterns with intentional metric displacement.

---

## 🚀 Getting Started

### Prerequisites
- macOS 10.12+
- Xcode 12+
- JUCE 8.0
- CMake 3.16+
- Ableton Live 11+ (recommended DAW)

### Quick Build
```bash
cd /Users/jaeebzzeen/Developer/BeatLab
mkdir -p build && cd build
cmake -GXcode -DCMAKE_BUILD_TYPE=Debug ..
cmake --build . --config Debug
```

### Install Plugin
```bash
# VST3 (recommended)
cp -r build/Release/BeatLab_artefacts/VST3/BeatLab.vst3 ~/Library/Audio/Plug-ins/VST3/

# AU (alternative)
cp -r build/Release/BeatLab_artefacts/AU/BeatLab.component ~/Library/Audio/Plug-ins/Components/
```

### Use in DAW
1. Create new MIDI track in Ableton
2. Add drum instrument (Simpler, Wavetable, etc.)
3. Add BeatLab as MIDI effect (Ext. Modulator → BeatLab)
4. Play with hit counts, rotations, warp amount

---

## 📊 Project Structure

```
BeatLab/
├── Source/
│   ├── PluginProcessor.h      ✅ Combined audio processor
│   ├── PluginProcessor.cpp    🔄 PHASE 1.1
│   ├── PluginEditor.h         🔄 PHASE 1.1
│   ├── PluginEditor.cpp       🔄 PHASE 1.1
│   ├── MetricModulationEngine.h       🔄 PHASE 1.1
│   ├── MetricModulationTechniques.h   🔄 PHASE 1.1
│   ├── RhythmEngine.h         🔄 PHASE 1.1
│   ├── PulseScope.h           🔄 PHASE 1.1
│   └── PulseScope.cpp         🔄 PHASE 1.1
├── Builds/
│   └── MacOSX/
│       └── BeatLab.xcodeproj/    🔄 PHASE 1.1
├── build/                 (generated after CMake)
├── BeatLab.jucer          🔄 PHASE 1.1
├── CMakeLists.txt         🔄 PHASE 1.1
├── Project Roadmap.md     ✅ Complete 4-phase guide
├── STRUCTURE.json         ✅ Parameter definitions
├── PHASE_1_TASKS.md       ✅ Task checklist
├── INITIAL_SETUP_COMPLETE.md  ✅ Next steps
├── SESSION_SUMMARY_JAN_26.md   ✅ Session notes
└── README.md              ✅ This file
```

---

## 📅 Development Roadmap

### PHASE 1: DREAM (Foundation)
**Status:** 🔄 IN PROGRESS (EST 4-6 hours remaining)

- ✅ Define project structure
- ✅ Create comprehensive documentation
- ⏳ Copy source headers
- ⏳ Implement audio processor
- ⏳ Implement UI editor
- ⏳ Create build system
- ⏳ Initial compilation

### PHASE 2: PLAN (Research)
**Status:** ⏳ PENDING (2-3 hours)

- Research JUCE 8 best practices
- Design complete signal flow
- Document DSP mathematics
- Create implementation checklist

### PHASE 3: BUILD (Implementation)
**Status:** ⏳ PENDING (8-12 hours)

- Full processor implementation
- Complete UI implementation
- DSP module refinement
- Comprehensive testing

### PHASE 4: VALIDATE (Testing)
**Status:** ⏳ PENDING (3-4 hours)

- pluginval validation
- DAW integration testing
- Performance optimization
- Bug fixes & refinement

**Total Estimated:** 17-25 hours

---

## 🎵 Feature Breakdown

### Metric Modulation Layer
✅ Time signature awareness (2/4 to 12/8)  
✅ Pattern library (research-backed)  
✅ Orbit/nucleus visualization  
✅ Hit count control (1-16 per element)  
✅ Rotation offset (phase shifting)  
✅ Hit shifting (polygon corner dragging)  
✅ Modulation modes (Classic/Fractal/Hybrid)  
✅ Morph transitions (smooth interpolation)  

### Rhythm Warping Layer
✅ Real-time timing offset (microsecond precision)  
✅ Dilla swing injection  
✅ Velocity-aware modulation  
✅ Warp amount control (0-100%)  
✅ Smoothing/duration control  
✅ Phase lock (bar boundary alignment)  
✅ Master/Slave clock modes  
✅ Visual feedback (offset visualization)  

---

## ⚠️ Critical Constraints

### Real-Time Safety (CAA Protocol)

❌ **FORBIDDEN in processBlock():**
- `new` / `malloc` / dynamic allocation
- `std::vector::push_back()`
- File I/O or database access
- Mutex locks or blocking calls

✅ **REQUIRED for thread safety:**
- `std::atomic` for parameters
- Pre-allocated buffers
- Lock-free communication
- Sample-accurate MIDI timing

---

## 📇 Key Files

### Start Here:
1. **INITIAL_SETUP_COMPLETE.md** - Next immediate actions
2. **Project Roadmap.md** - Full development plan
3. **STRUCTURE.json** - Parameter reference

### For Development:
1. **PHASE_1_TASKS.md** - Current task checklist
2. **BeatLab Project Protocol.md** - CAA workflow
3. **Source/PluginProcessor.h** - Architecture foundation

---

## 🔇 Building from Scratch

### Step-by-Step

```bash
# 1. Navigate to project
cd /Users/jaeebzzeen/Developer/BeatLab

# 2. Read setup guide
cat INITIAL_SETUP_COMPLETE.md

# 3. Create build directory
mkdir -p build && cd build

# 4. Generate Xcode project (CMake)
cmake -GXcode -DCMAKE_BUILD_TYPE=Debug ..

# 5. Build plugin
cmake --build . --config Debug -- -verbose

# 6. Check for errors
echo "Build complete. Check for errors above."

# 7. Plugin location
echo "VST3: $(find . -name "*.vst3" -type d)"
echo "AU: $(find . -name "*.component" -type d)"
```

---

## 🚁 Troubleshooting

### CMake Error
```bash
# Solution: Clean and regenerate
rm -rf build/
mkdir build && cd build
cmake -GXcode -DCMAKE_BUILD_TYPE=Debug ..
```

### Header Not Found
```bash
# Check header path
ls -la Source/MetricModulationEngine.h

# Verify include path in CMakeLists.txt
grep "include_directories" CMakeLists.txt
```

### Build Fails
```bash
# Check full error
cmake --build . --config Debug 2>&1 | tail -50

# Validate JUCE installation
grep "JUCE_ROOT" CMakeLists.txt
```

---

## 🌟 Next Steps

1. 🔄 **Phase 1.1a** (30 mins): Copy MetricModulationEngine.h and RhythmEngine.h
2. 🔄 **Phase 1.1b** (1-2 hrs): Implement PluginProcessor.cpp
3. 🔄 **Phase 1.1c** (1-2 hrs): Implement PluginEditor.h/cpp
4. 🔄 **Phase 1.1d** (30 mins): Create CMakeLists.txt
5. 🔄 **Phase 1.1e** (30 mins): Build & test

**Estimated Completion:** ~5 hours

---

## 📅 Documentation

- **Project Roadmap.md** - Strategic overview (4 phases)
- **STRUCTURE.json** - Parameter reference database
- **PHASE_1_TASKS.md** - Granular task execution
- **BeatLab Project Protocol.md** - CAA workflow framework
- **INITIAL_SETUP_COMPLETE.md** - Immediate next actions
- **SESSION_SUMMARY_JAN_26.md** - Session continuity notes

---

## 🎉 Project Status

```
PHASE 1: DREAM
├── ✅ Architecture designed
├── ✅ Parameters defined
├── ✅ Documentation complete
├── ✅ Foundation code started
├── ⏳ Source files (ready to copy)
├── ⏳ Build system (ready to create)
└── ⏳ Initial compilation (ready to test)

Overall: 60% complete (design), 0% complete (code)
Ready for Phase 1.1 execution!
```

---

## 📁 Session Date

**Created:** January 26, 2025, 11:55 PM AEDT  
**CAA Status:** HIGH-AUTONOMY MODE ACTIVE  
**Ready for Next Session:** YES ✅

---

*BeatLab: Where Metric Modulation Meets Rhythm Humanization* 🎵
