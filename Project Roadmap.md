# BeatLab: Project Roadmap
## Polyverse + PulseWarp Integration

**Project Name:** BeatLab  
**Status:** PHASE 1 - DREAM (Initial Setup)  
**Created:** January 26, 2025  
**Last Updated:** January 26, 2025  

---

## 🎯 Project Vision

BeatLab is a unified VST3/AU plugin combining **metric modulation pattern generation** (Polyverse) with **real-time rhythm time-warping** (PulseWarp) to create sophisticated, humanized drum patterns with intentional metric displacement.

**Core Concept:**  
1. Generate rhythm patterns using metric modulation (orbit/nucleus model)
2. Apply real-time timing modulation via warping, swing, and jitter
3. Output refined, groovy MIDI with visual feedback

---

## 🏗️ Architecture Overview

```
┌─────────────────────────────────────────────────────────┐
│                  BeatLab Audio Processor                │
│            (PolyverseWarp Combined Plugin)              │
└─────────────────────────────────────────────────────────┘
                          │
                          ▼
        ┌─────────────────────────────────────┐
        │   METRIC MODULATION LAYER           │
        │  (Polyverse - Orbit/Nucleus Model)  │
        │                                     │
        │  • Pattern Library (Time Sig aware) │
        │  • Orbit Selection & Visualization  │
        │  • Hit Count Control (K/S/H)        │
        │  • Rotation Offset & Hit Shifting   │
        │  • Modulation Modes (C/F/H)         │
        │  • BPM & Time Signature Control     │
        └─────────────────────────────────────┘
                          │
                 Base MIDI Pattern Output
                          │
                          ▼
        ┌─────────────────────────────────────┐
        │   RHYTHM WARPING LAYER              │
        │  (PulseWarp - Timing Modulation)    │
        │                                     │
        │  • Warp Amount (0-100%)             │
        │  • Dilla Swing / Micro-Jitter       │
        │  • Velocity Influence               │
        │  • Warp Duration (Smoothing)        │
        │  • Phase Lock & Clock Sync          │
        │  • Master/Slave Mode Support        │
        └─────────────────────────────────────┘
                          │
                 Warped, Humanized MIDI Output
                          │
                          ▼
        ┌─────────────────────────────────────┐
        │      MIDI OUTPUT to DAW              │
        │  (Ready for drum instruments)        │
        └─────────────────────────────────────┘
```

---

## 📋 PHASE 1: DREAM - Project Foundation

**Objective:** Define project structure, create STRUCTURE.json, establish architecture foundation.

### Task 1.1: Create Project Structure
- [ ] Copy Polyverse as base project
- [ ] Create BeatLab.jucer file (JUCE project config)
- [ ] Set up CMakeLists.txt for build system
- [ ] Create Source/ directory with core files:
  - `PluginProcessor.h/.cpp` (main audio processor)
  - `PluginEditor.h/.cpp` (UI editor)
  - `MetricModulationEngine.h` (Polyverse orbit/nucleus logic)
  - `MetricModulationTechniques.h` (pattern library research)
  - `RhythmEngine.h` (PulseWarp warping logic)
  - `PulseScope.h/.cpp` (visualization component)

### Task 1.2: Create STRUCTURE.json
**File:** `/BeatLab/STRUCTURE.json`

Define all parameters, ranges, and defaults:

```json
{
  "plugin_name": "BeatLab",
  "plugin_id": "BLab",
  "version": "1.0.0",
  "format": "VST3/AU",
  
  "parameters": {
    "metric_modulation": {
      "time_signature_numerator": {
        "type": "choice",
        "values": [2, 3, 4, 5, 6, 7, 9, 12],
        "default": 4,
        "description": "Time signature beats per bar"
      },
      "time_signature_denominator": {
        "type": "choice",
        "values": [4, 8, 16],
        "default": 4,
        "description": "Time signature beat unit"
      },
      "bpm": {
        "type": "float",
        "min": 30.0,
        "max": 300.0,
        "default": 120.0,
        "description": "Tempo in beats per minute"
      },
      "kick_hits": {
        "type": "int",
        "min": 1,
        "max": 16,
        "default": 4,
        "description": "Number of kick drum hits per bar"
      },
      "snare_hits": {
        "type": "int",
        "min": 1,
        "max": 16,
        "default": 2,
        "description": "Number of snare hits per bar"
      },
      "hat_hits": {
        "type": "int",
        "min": 1,
        "max": 16,
        "default": 8,
        "description": "Number of hi-hat hits per bar"
      },
      "kick_rotation": {
        "type": "float",
        "min": 0.0,
        "max": 1.0,
        "default": 0.0,
        "skew": "linear",
        "description": "Rotation offset for kick pattern (0-1 bar)"
      },
      "snare_rotation": {
        "type": "float",
        "min": 0.0,
        "max": 1.0,
        "default": 0.0,
        "skew": "linear",
        "description": "Rotation offset for snare pattern (0-1 bar)"
      },
      "hat_rotation": {
        "type": "float",
        "min": 0.0,
        "max": 1.0,
        "default": 0.0,
        "skew": "linear",
        "description": "Rotation offset for hi-hat pattern (0-1 bar)"
      },
      "modulation_mode": {
        "type": "choice",
        "values": ["Classic", "Fractal", "Hybrid"],
        "default": "Classic",
        "description": "Modulation algorithm selection"
      },
      "orbital_selection": {
        "type": "int",
        "min": 0,
        "max": 150,
        "default": 0,
        "description": "Selected orbital for metric modulation"
      },
      "morph_progress": {
        "type": "float",
        "min": 0.0,
        "max": 1.0,
        "default": 1.0,
        "description": "Completion of current modulation morph"
      },
      "morph_duration_bars": {
        "type": "float",
        "min": 0.0,
        "max": 16.0,
        "default": 0.0,
        "description": "Duration of morph transition in bars (0=instant)"
      }
    },
    
    "rhythm_warping": {
      "warp_enabled": {
        "type": "bool",
        "default": true,
        "description": "Enable/disable rhythm warping layer"
      },
      "warp_amount": {
        "type": "float",
        "min": 0.0,
        "max": 1.0,
        "default": 0.5,
        "skew": "linear",
        "description": "Intensity of rhythm warping (0=none, 1=heavy)"
      },
      "swing": {
        "type": "float",
        "min": 0.0,
        "max": 1.0,
        "default": 0.0,
        "skew": "linear",
        "description": "Dilla swing / micro-groove amount"
      },
      "velocity_influence": {
        "type": "float",
        "min": 0.0,
        "max": 1.0,
        "default": 0.0,
        "skew": "linear",
        "description": "How much incoming velocity affects warp timing"
      },
      "warp_duration_ms": {
        "type": "float",
        "min": 1.0,
        "max": 200.0,
        "default": 50.0,
        "skew": "log",
        "description": "Smoothing duration for warp transitions (milliseconds)"
      },
      "phase_lock": {
        "type": "bool",
        "default": false,
        "description": "Lock warping to bar boundaries for phase coherence"
      },
      "clock_mode": {
        "type": "choice",
        "values": ["Slave", "Master"],
        "default": "Slave",
        "description": "Sync to DAW (Slave) or generate own clock (Master)"
      },
      "clock_rate": {
        "type": "float",
        "min": 0.5,
        "max": 2.0,
        "default": 1.0,
        "skew": "linear",
        "description": "Clock multiplier for master mode"
      }
    },
    
    "global": {
      "master_mute": {
        "type": "bool",
        "default": false,
        "description": "Mute MIDI output"
      },
      "gui_animation_speed": {
        "type": "float",
        "min": 0.0,
        "max": 1.0,
        "default": 0.8,
        "description": "UI animation speed factor"
      }
    }
  }
}
```

### Task 1.3: Project Documentation
- [ ] Create PHASE_1_PROTOCOL.md (this roadmap)
- [ ] Create DEVELOPMENT_NOTES.md (session logs)
- [ ] Create BUILD_INSTRUCTIONS.md (compilation guide)

---

## 📝 PHASE 2: PLAN - Research & Design

**Objective:** Research JUCE 8 best practices, design signal flow architecture, define DSP math.

### Task 2.1: Research & Documentation
- [ ] Consult Context7 for JUCE 8 AudioProcessorValueTreeState best practices
- [ ] Research real-time MIDI buffer management patterns
- [ ] Document RhythmEngine MIDI timing offset algorithm
- [ ] Create MIDI_FLOW_DESIGN.md (signal routing)

### Task 2.2: Architecture Design
- [ ] Define PluginProcessor class hierarchy
- [ ] Design parameter communication (APVTS)
- [ ] Plan MIDI buffer management flow
- [ ] Design UI component layout (mockup)

### Task 2.3: Create Implementation Checklist
- [ ] List all header dependencies
- [ ] Define function signatures for warp integration
- [ ] Create test cases for MIDI processing

---

## 🛠️ PHASE 3: BUILD - Implementation

**Objective:** Write production-ready C++ code following CAA protocol constraints.

### Task 3.1: Core Processor Implementation
- [ ] Implement `BeatLabAudioProcessor` class
- [ ] Integrate MetricModulationEngine
- [ ] Integrate RhythmEngine (PulseWarp)
- [ ] Implement MIDI buffer warping logic
- [ ] Implement parameter state management (APVTS)

### Task 3.2: UI Implementation
- [ ] Create `BeatLabAudioProcessorEditor` class
- [ ] Implement Polyverse controls (orbital grid, hit counts, rotation)
- [ ] Implement PulseWarp controls (warp amount, swing, velocity, smoothing)
- [ ] Create visualization (PulseScope or custom)
- [ ] Implement real-time parameter updates

### Task 3.3: DSP Module Implementation
- [ ] Extract and refine RhythmEngine MIDI processing
- [ ] Implement timing offset calculation
- [ ] Implement swing/jitter injection
- [ ] Implement velocity influence logic
- [ ] Implement parameter smoothing (exponential or logarithmic)

### Task 3.4: Build & Compilation
- [ ] Set up CMake build system
- [ ] Compile for macOS (VST3 + AU)
- [ ] Fix any compiler warnings
- [ ] Generate plugin binaries

---

## ✅ PHASE 4: VALIDATE - Testing & Optimization

**Objective:** Ensure audio quality, stability, and real-time performance.

### Task 4.1: Audio Testing
- [ ] Run pluginval validation
- [ ] Test MIDI input/output
- [ ] Test parameter automation
- [ ] Test state save/load

### Task 4.2: DAW Integration
- [ ] Test in Ableton Live (MIDI effect routing)
- [ ] Test AU plugin format
- [ ] Test VST3 plugin format
- [ ] Verify MIDI clock sync (Master/Slave modes)

### Task 4.3: Performance Optimization
- [ ] Profile with Xcode Instruments
- [ ] Measure CPU usage during heavy modulation
- [ ] Optimize real-time constraints
- [ ] Ensure zero-delay MIDI processing

### Task 4.4: Bug Fixes & Refinement
- [ ] Fix any stability issues
- [ ] Refine UI responsiveness
- [ ] Optimize parameter smoothing
- [ ] Add error handling

---

## 🎯 Key Features Breakdown

### Metric Modulation Layer (Polyverse)
✅ Time signature awareness (2/4, 3/4, 4/4, 5/4, 6/8, 7/4, 7/8, 9/8, 12/8)  
✅ Pattern library (research-backed drum feels)  
✅ Orbit/nucleus visualization  
✅ Hit count control (kick, snare, hat)  
✅ Rotation offset (phase shifting)  
✅ Hit shifting (polygon corner dragging)  
✅ Modulation modes (Classic, Fractal, Hybrid)  
✅ Morph transitions (smooth interpolation)  

### Rhythm Warping Layer (PulseWarp)
✅ Real-time timing offset (microsecond precision)  
✅ Dilla swing injection  
✅ Velocity-aware modulation  
✅ Warp amount control (0-100%)  
✅ Smoothing/duration control  
✅ Phase lock (bar boundary alignment)  
✅ Master/Slave clock modes  
✅ Visual feedback (offset visualization)  

---

## 📅 Timeline Estimate

| Phase | Task | Estimated Duration | Status |
|-------|------|-------------------|--------|
| 1 | Dream - Setup | 1-2 hours | IN PROGRESS |
| 2 | Plan - Research | 2-3 hours | PENDING |
| 3 | Build - Implementation | 8-12 hours | PENDING |
| 4 | Validate - Testing | 3-4 hours | PENDING |
| | **TOTAL** | **14-21 hours** | — |

---

## ⚠️ Critical Constraints (CAA Protocol)

**Real-time Safety:**
- ❌ NO `new` / `malloc` / `std::vector::push_back` in `processBlock()`
- ❌ NO blocking calls (file I/O, database) in real-time code
- ✅ Use `std::atomic` for parameter communication
- ✅ Use pre-allocated buffers and memory pools

**Thread Safety:**
- ✅ All parameters via `AudioProcessorValueTreeState` (APVTS)
- ✅ Use `std::atomic` for cross-thread communication
- ✅ No raw pointers to UI components

**Audio Quality:**
- ✅ Sample-accurate MIDI timing
- ✅ Zero-latency parameter updates
- ✅ Smooth parameter interpolation

---

## 🔗 Related Files

- `STRUCTURE.json` - Parameter definitions
- `DEVELOPMENT_NOTES.md` - Session logs
- `BUILD_INSTRUCTIONS.md` - Compilation guide
- `MIDI_FLOW_DESIGN.md` - Signal routing (PHASE 2)

---

## 📝 Session Summary

**Session Date:** January 26, 2025  
**Completed:** Project Roadmap + STRUCTURE.json  
**Next Priority:** Begin PHASE 1 Task 1.1 - Create Project Structure  

---

*Last Updated: January 26, 2025 | CAA (Claude Audio Agent) | HIGH-AUTONOMY MODE*
