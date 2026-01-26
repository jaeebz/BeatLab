// MetricModulationEngine.h - v2.0: Research-Based Metric Modulation
#pragma once

#include <JuceHeader.h>
#include <vector>
#include <algorithm>  // For std::sort
#include <cmath>
#include <map>
#include "MetricModulationTechniques.h"  // v2.0: Import research library

// ============================================================================
// MODULATION MODE
// ============================================================================
enum class ModulationMode {
    CLASSIC,    // Use musically intelligent pattern library
    FRACTAL,    // Pure mathematical relationships
    HYBRID      // Blend of both (future feature)
};

// ============================================================================
// TIME SIGNATURE REPRESENTATION
// ============================================================================
struct TimeSignature {
    int beatsPerBar;
    int beatUnit;
    
    TimeSignature(int beats = 4, int unit = 4)
        : beatsPerBar(beats), beatUnit(unit) {}
    
    float quartersPerBar() const {
        return beatsPerBar * (4.0f / beatUnit);
    }
    
    juce::String toString() const {
        return juce::String(beatsPerBar) + "/" + juce::String(beatUnit);
    }
    
    // Calculate optimal grid resolution for this time signature
    // Grid should divide the bar into musically meaningful subdivisions
    int getGridResolution() const {
        // Grid resolution = beatsPerBar × subdivisions per beat
        // For most music, 4 subdivisions per beat (16th notes in 4/4)
        // But adjust for beat unit:
        // - 4/4: 4 beats × 4 = 16 grid lines
        // - 3/4: 3 beats × 4 = 12 grid lines
        // - 5/4: 5 beats × 4 = 20 grid lines
        // - 7/4: 7 beats × 4 = 28 grid lines
        // - 6/8: 6 beats × 2 = 12 grid lines (8th note compounds)
        // - 9/8: 9 beats × 2 = 18 grid lines
        // - 12/8: 12 beats × 2 = 24 grid lines
        
        int subdivisionsPerBeat;
        if (beatUnit == 8) {
            // Compound meters (6/8, 9/8, 12/8): 2 subdivisions per 8th
            subdivisionsPerBeat = 2;
        } else {
            // Simple meters (4/4, 3/4, 5/4, 7/4, 2/4): 4 subdivisions per quarter
            subdivisionsPerBeat = 4;
        }
        
        return beatsPerBar * subdivisionsPerBeat;
    }
    
    // For use in map lookups
    bool operator<(const TimeSignature& other) const {
        if (beatsPerBar != other.beatsPerBar) return beatsPerBar < other.beatsPerBar;
        return beatUnit < other.beatUnit;
    }
};

// ============================================================================
// CLASSIC DRUM PATTERN
// ============================================================================
struct ClassicDrumPattern {
    int kickHits;
    int snareHits;
    int hatHits;
    juce::String feel;      // "Standard Rock", "Waltz", "Take Five", etc.
    juce::String notes;     // Description
    
    // ACCENT PATTERNS: Define where kicks/snares land to create the feel
    // These are stored as fractions of the bar (0.0 to 1.0)
    std::vector<float> kickAccents;   // e.g., {0.0, 0.5} for beats 1 & 3
    std::vector<float> snareAccents;  // e.g., {0.25, 0.75} for beats 2 & 4
    
    ClassicDrumPattern(int k = 4, int s = 2, int h = 8,
                      const juce::String& f = "Standard", const juce::String& n = "",
                      std::vector<float> kAccents = {}, std::vector<float> sAccents = {})
        : kickHits(k), snareHits(s), hatHits(h), feel(f), notes(n),
          kickAccents(kAccents), snareAccents(sAccents) {
        // If no accents specified, distribute evenly
        if (kickAccents.empty()) {
            for (int i = 0; i < kickHits; ++i) {
                kickAccents.push_back((float)i / (float)kickHits);
            }
        }
        if (snareAccents.empty()) {
            for (int i = 0; i < snareHits; ++i) {
                snareAccents.push_back((float)i / (float)snareHits);
            }
        }
    }
    
    // Calculate rotation needed to place first hit at target position
    float getKickRotation() const {
        if (kickAccents.empty()) return 0.0f;
        return kickAccents[0];  // Rotate to place first kick at its accent position
    }
    
    float getSnareRotation() const {
        if (snareAccents.empty()) return 0.0f;
        return snareAccents[0];  // Rotate to place first snare at its accent position
    }
};

// ============================================================================
// PATTERN LIBRARY - The Musical Intelligence Database
// ============================================================================
class PatternLibrary {
public:
    static const std::map<TimeSignature, std::vector<ClassicDrumPattern>>& getPatterns() {
        static std::map<TimeSignature, std::vector<ClassicDrumPattern>> patterns;
        
        if (patterns.empty()) {
            // 4/4 - The Foundation  
            patterns[{4,4}] = {
                // Classic backbeat: Kick on 1 & 3, Snare on 2 & 4
                {4, 2, 8, "Standard Rock", "Snare on 2 & 4",
                 {0.0f, 0.5f, 0.25f, 0.75f}, // Kicks on beats 1,3 and "and" of 2,4
                 {0.25f, 0.75f}},            // Snares on beats 2,4
                 
                // Four on the floor: All on the beat
                {4, 4, 16, "Disco", "Four on the floor, driving",
                 {0.0f, 0.25f, 0.5f, 0.75f}, // Kick on every beat
                 {0.25f, 0.5f, 0.75f, 0.0f}}, // Snare also on every beat
                 
                {4, 2, 16, "Busy", "16th note hats",
                 {0.0f, 0.5f, 0.25f, 0.75f},
                 {0.25f, 0.75f}}
            };
            
            // 3/4 - Waltz (emphasize the ONE)
            patterns[{3,4}] = {
                // Waltz: Heavy on 1, light on 2 & 3
                {3, 1, 6, "Waltz", "Snare on 3, classic feel",
                 {0.0f, 0.333f, 0.667f},  // Kick on all 3 beats
                 {0.667f}},                // Snare on beat 3
                 
                {3, 2, 12, "Fast Waltz", "More subdivision",
                 {0.0f, 0.333f, 0.667f},
                 {0.333f, 0.667f}}  // Snare on beats 2 & 3
            };
            
            // 5/4 - Take Five Feel (3+2 grouping)
            patterns[{5,4}] = {
                // 3+2 grouping: Kick emphasizes the grouping
                {3, 2, 10, "Take Five (3+2)", "Dave Brubeck style",
                 {0.0f, 0.6f, 0.4f},      // Kicks on 1, 4 (and of 2), 5 = 3+2 feel
                 {0.4f, 0.8f}},            // Snares on 3 & 5
                 
                // 2+3 grouping (reversed)
                {3, 2, 10, "Reversed (2+3)", "Alternate grouping",
                 {0.0f, 0.4f, 0.6f},      // Kicks on 1, 3, 4 = 2+3 feel  
                 {0.2f, 0.8f}}             // Snares on 2 & 5
            };
            
            // 7/4 - Prog Rock (4+3 or 3+4 grouping)
            patterns[{7,4}] = {
                // 4+3 grouping: Like 4/4 + 3/4
                {4, 3, 14, "Prog Rock (4+3)", "Like 4/4 + 3/4",
                 {0.0f, 0.286f, 0.571f, 0.857f}, // Kicks outline the 4+3
                 {0.143f, 0.571f, 0.857f}},       // Snares on 2, 5, 7
                 
                // 3+4 grouping (reversed)
                {4, 3, 14, "Reversed (3+4)", "Alternate feel",
                 {0.0f, 0.429f, 0.714f, 0.286f},
                 {0.286f, 0.429f, 0.857f}}
            };
            
            // 6/8 - Compound (triplet feel)
            patterns[{6,8}] = {
                // Shuffle: Emphasize beats 1 & 4
                {2, 1, 6, "Shuffle", "Kick on 1 & 4, triplet feel",
                 {0.0f, 0.5f},     // Kicks on beats 1 & 4
                 {0.333f}},         // Snare on beat 3 (middle of triplet grouping)
                 
                {2, 2, 6, "March", "Snare on 2 & 4",
                 {0.0f, 0.5f},
                 {0.167f, 0.667f}}  // Snares on beats 2 & 5
            };
            
            // 9/8 - Slip Jig (3+3+3 grouping)
            patterns[{9,8}] = {
                // 3+3+3 grouping
                {3, 2, 9, "Slip Jig", "3+3+3 grouping, Irish feel",
                 {0.0f, 0.333f, 0.667f},  // Kicks outline the 3 groups
                 {0.333f, 0.667f}},        // Snares on groups 2 & 3
                 
                {3, 3, 9, "Busy", "More snare hits",
                 {0.0f, 0.333f, 0.667f},
                 {0.222f, 0.556f, 0.889f}}
            };
            
            // 12/8 - Slow Blues (triplet subdivision of 4/4)
            patterns[{12,8}] = {
                // Like 4/4 but with triplet subdivision
                {4, 2, 12, "Slow Blues", "Triplet subdivision of 4/4",
                 {0.0f, 0.25f, 0.5f, 0.75f},  // Kicks on 4 beats
                 {0.25f, 0.75f}},              // Snares on beats 2 & 4
                 
                {4, 4, 12, "Shuffle", "Snare on all beats",
                 {0.0f, 0.25f, 0.5f, 0.75f},
                 {0.0f, 0.25f, 0.5f, 0.75f}}
            };
            
            // 7/8 - Fast Odd (Balkan feel)
            patterns[{7,8}] = {
                // 3+2+2 grouping (fast, driving)
                {3, 2, 7, "Balkan (3+2+2)", "Fast, driving",
                 {0.0f, 0.429f, 0.714f},  // Kicks outline 3+2+2
                 {0.286f, 0.714f}},        // Snares on groups 2 & 3
                 
                // 2+2+3 grouping (alternative)
                {3, 2, 7, "Alt (2+2+3)", "Different accent",
                 {0.0f, 0.286f, 0.571f},
                 {0.286f, 0.857f}}
            };
            
            // 5/8 - Quick Five
            patterns[{5,8}] = {
                // 3+2 grouping (fast)
                {2, 1, 5, "Quick Five (3+2)", "Fast asymmetric",
                 {0.0f, 0.6f},    // Kicks on 1 & 4 = 3+2
                 {0.4f}},          // Snare on beat 3
                 
                // 2+3 grouping
                {2, 1, 5, "Alt (2+3)", "Reversed feel",
                 {0.0f, 0.4f},
                 {0.2f}}
            };
            
            // 2/4 - March (simple duple)
            patterns[{2,4}] = {
                {2, 1, 4, "March", "Simple, driving",
                 {0.0f, 0.5f},
                 {0.5f}},
                 
                {2, 1, 8, "Double-time", "Faster subdivision",
                 {0.0f, 0.5f},
                 {0.25f}}
            };
        }
        
        return patterns;
    }
    
    static ClassicDrumPattern getPattern(const TimeSignature& sig, int variantIndex = 0) {
        const auto& patterns = getPatterns();
        auto it = patterns.find(sig);
        
        if (it != patterns.end() && !it->second.empty()) {
            int idx = variantIndex % it->second.size();
            return it->second[idx];
        }
        
        // Fallback: create reasonable default
        return {sig.beatsPerBar, std::max(1, sig.beatsPerBar/2), sig.beatsPerBar*2,
                "Default", "Auto-generated pattern"};
    }
};

// ============================================================================
// RHYTHMIC SIGNATURE - Detected pattern characteristics
// ============================================================================
enum class RhythmicSignature {
    STRAIGHT,        // On the beat (no rotation or minimal)
    BACKBEAT,        // Classic 2 & 4 emphasis
    OFFBEAT,         // Between beats
    SYNCOPATED,      // Anticipated or delayed
    POLYRHYTHMIC,    // Creates cross-rhythm
    DISPLACED        // Shifted but regular
};

// ============================================================================
// RHYTHMIC ELEMENT
// ============================================================================
struct RhythmicElement {
    enum ElementType { KICK, SNARE, HAT };
    
    ElementType type;
    int hitsPerBar;
    float phase = 0.0f;
    std::atomic<float> glow { 0.0f };
    float envelope = 0.0f;
    float frequency;
    bool isGhostable;
    
    // GRID SYSTEM: Rotation and positioning
    int gridResolution = 16;  // 16th note grid by default
    float rotationOffset = 0.0f;  // 0.0 to 1.0, represents rotation around the cycle
    
    // INDIVIDUAL HIT POSITIONS: Per-hit control for uneven rhythms
    std::vector<float> hitPositions;  // Each hit's position (0.0 to 1.0 in bar)
    bool useCustomPositions = false;   // If true, use hitPositions instead of even spacing
    
    RhythmicElement(ElementType t, int hits, float freq, bool ghost)
        : type(t), hitsPerBar(hits), frequency(freq), isGhostable(ghost) {
        // Initialize with evenly-spaced positions
        updateHitPositions();
    }
    
    // Update hitPositions based on current hitsPerBar and rotation
    // SMART: Preserves custom positions when possible, only adds/removes as needed
    void updateHitPositions() {
        int oldHitCount = (int)hitPositions.size();
        int newHitCount = hitsPerBar;
        
        if (useCustomPositions && oldHitCount > 0) {
            // PRESERVE custom positions!
            if (newHitCount > oldHitCount) {
                // Adding hits - add evenly-spaced ones at the end
                for (int i = oldHitCount; i < newHitCount; ++i) {
                    float pos = ((float)i / newHitCount) + rotationOffset;
                    if (pos >= 1.0f) pos -= 1.0f;
                    hitPositions.push_back(pos);
                }
            } else if (newHitCount < oldHitCount) {
                // Removing hits - remove from the end
                hitPositions.resize(newHitCount);
            }
            // Keep sorted
            std::sort(hitPositions.begin(), hitPositions.end());
        } else {
            // No custom positions - regenerate evenly-spaced
            hitPositions.clear();
            for (int i = 0; i < hitsPerBar; ++i) {
                float pos = ((float)i / hitsPerBar) + rotationOffset;
                if (pos >= 1.0f) pos -= 1.0f;
                hitPositions.push_back(pos);
            }
            std::sort(hitPositions.begin(), hitPositions.end());
            useCustomPositions = false;  // Explicitly mark as not custom
        }
    }
    
    // Get the position of a specific hit (accounts for custom positions)
    float getHitPosition(int hitIndex) const {
        if (useCustomPositions && hitIndex >= 0 && hitIndex < (int)hitPositions.size()) {
            return hitPositions[hitIndex];
        }
        // Fallback to even spacing with rotation
        float pos = ((float)hitIndex / hitsPerBar) + rotationOffset;
        if (pos >= 1.0f) pos -= 1.0f;
        return pos;
    }
    
    // Calculate the angular position of a hit (accounting for custom positions)
    float getHitAngle(int hitIndex) const {
        if (hitsPerBar == 0) return 0.0f;
        
        // Get position (0.0 to 1.0) - uses custom positions if available
        float position = getHitPosition(hitIndex);
        
        // Convert to angle in radians (starting at top = 12 o'clock)
        float radians = (position * 2.0f * 3.141592653589793f) - 1.57079632679490f;
        return radians;
    }
};

struct Orbit {
    float x, y;      // Position
    float vx, vy;    // Velocity
    float mass;      // Mass for physics
    
    Orbit(float startX = 0, float startY = 0) : x(startX), y(startY), vx(0), vy(0), mass(1.0f) {}
    
    void update(float forceX, float forceY, float dt) {
        // F = ma, so a = F/m
        float ax = forceX / mass;
        float ay = forceY / mass;
        
        // Simple Euler integration
        vx += ax * dt;
        vy += ay * dt;
        x += vx * dt;
        y += vy * dt;
    }
    
    // Get angle from center
    float getAngle() const {
        return std::atan2(y, x);
    }
    
    // Get distance from center
    float getRadius() const {
        return std::sqrt(x*x + y*y);
    }
};

class MetricModulationEngine {
public:
    MetricModulationEngine();
    ~MetricModulationEngine() = default;
    
    void prepare(double sampleRate, int blockSize);
    void reset();
    
    // Process MIDI and apply metric modulation
    void processMIDI(juce::MidiBuffer& midiMessages, const juce::AudioPlayHead* playhead, int numSamples);
    
    // Configuration
    void setTimeSignature(int beats, int unit);
    void setRotationAmount(float amount);      // 0.0 to 1.0
    void setHitCount(RhythmicElement::ElementType type, int count);
    void setModulationMode(ModulationMode mode);
    void setPhaselock(bool enabled) { phaselock = enabled; }
    void setBPM(float bpm) { currentBPM = bpm; }
    
    // State queries
    float getPhase() const { return phase; }
    float getRotation() const { return currentRotation; }
    RhythmicElement getRhythmicElement(RhythmicElement::ElementType type) const;
    TimeSignature getTimeSignature() const { return timeSignature; }
    
private:
    double sampleRate = 44100.0;
    int blockSize = 512;
    
    // Timing
    TimeSignature timeSignature{4, 4};
    float currentBPM = 120.0f;
    float phase = 0.0f;
    double ppqPosition = 0.0;
    
    // Modulation state
    RhythmicElement kickElement{RhythmicElement::KICK, 4, 60.0f, false};
    RhythmicElement snareElement{RhythmicElement::SNARE, 2, 200.0f, true};
    RhythmicElement hatElement{RhythmicElement::HAT, 8, 8000.0f, true};
    
    float currentRotation = 0.0f;
    float targetRotation = 0.0f;
    ModulationMode mode = ModulationMode::CLASSIC;
    bool phaselock = true;
};
