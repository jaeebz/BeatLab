// BeatLab PluginProcessor.h - Polyverse + PulseWarp Integration
#pragma once

#include <JuceHeader.h>
#include "MetricModulationEngine.h"
#include <vector>
#include <atomic>
#include <memory>

// Forward declaration
class RhythmEngine;

// GEOMETRIC MORPHING: Curve types for smooth transitions
enum class MorphCurve {
    LINEAR,       // Straight interpolation (y = x)
    EXPONENTIAL,  // Accelerating change (y = x²)
    LOGARITHMIC,  // Decelerating change (y = √x)
    S_CURVE       // Smooth ease-in/ease-out (y = 3x² - 2x³) - BEST for music!
};

class BeatLabAudioProcessor : public juce::AudioProcessor
{
public:
    BeatLabAudioProcessor();
    ~BeatLabAudioProcessor() override;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return "BeatLab"; }
    bool acceptsMidi() const override { return true; }
    bool producesMidi() const override { return true; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 0.0; }
    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram (int index) override {}
    const juce::String getProgramName (int index) override { return "Default"; }
    void changeProgramName (int index, const juce::String& newName) override {}
    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    // ========================================================================
    // POLYVERSE PUBLIC INTERFACE (Metric Modulation Layer)
    // ========================================================================
    
    void triggerMetricModulation(int orbitalIndex);
    void setNucleusKickHits(int hits);
    void setNucleusSnareHits(int hits);
    void setNucleusHatHits(int hits);
    void setNucleusBPM(float bpm);
    void setNucleusTimeSignature(int beatsPerBar, int beatUnit);
    void recalculateOrbitals();
    void recalculateNucleus();

    // ========================================================================
    // BEATLAB PUBLIC INTERFACE (Warp Controls)
    // ========================================================================
    
    void updateWarpParameters();
    void warpMIDIBuffer(juce::MidiBuffer& midiMessages);
    float getLastNoteOffset() const;

    // ========================================================================
    // PUBLIC DATA - Access from editor
    // ========================================================================
    
    // Metric Modulation Layer (Polyverse)
    NucleusGroove nucleus;
    std::vector<MetricModulation> orbitals;
    
    std::atomic<bool> isMuted { false };
    std::atomic<float> swingAmount { 0.5f };
    std::atomic<float> ghostProbability { 0.2f };
    std::atomic<int> focusedLayer { 1 };  // 0=kick, 1=snare, 2=hat
    std::atomic<float> visualTime { 0.0f };
    
    std::atomic<int> currentBeat { 1 };
    std::atomic<int> beatsPerBar { 4 };
    
    std::atomic<float> morphProgress { 1.0f };
    float morphDuration = 0.0f;
    MorphCurve morphCurve = MorphCurve::S_CURVE;
    ModulationMode currentMode = ModulationMode::CLASSIC;
    
    // Rhythm Warping Layer (PulseWarp)
    std::atomic<float> warpAmount { 0.5f };
    std::atomic<bool> warpEnabled { true };
    std::atomic<float> warpDuration { 0.05f };
    std::atomic<float> swing { 0.0f };
    std::atomic<float> velocityInfluence { 0.0f };
    std::atomic<bool> phaseLock { false };
    std::atomic<int> clockMode { 0 };  // 0=Slave, 1=Master
    std::atomic<float> clockRate { 1.0f };
    std::atomic<float> lastNoteOffset { 0.0f };
    
    double currentSampleRate = 44100.0;
    juce::Random rng;

private:
    // Metric Modulation Layer
    NucleusGroove targetGroove;
    NucleusGroove currentGroove;
    bool isMorphing = false;
    float applyCurve(float linearProgress, MorphCurve curve);
    void processElement(RhythmicElement& element,
                       RhythmicElement& targetElement,
                       int midiNote,
                       juce::MidiBuffer& midiMessages,
                       int sampleIndex,
                       float& synthOutput,
                       float barInc);
    
    // Rhythm Warping Layer
    std::unique_ptr<RhythmEngine> warpEngine;
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (BeatLabAudioProcessor)
};
