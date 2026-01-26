// BeatLab PluginProcessor.cpp - Polyverse + PulseWarp Integration
#include "PluginProcessor.h"
#include "PluginEditor.h"
#include "RhythmEngine.h"

// ============================================================================
// CONSTRUCTOR & DESTRUCTOR
// ============================================================================

BeatLabAudioProcessor::BeatLabAudioProcessor()
    : AudioProcessor(BusesProperties().withOutput("Output", juce::AudioChannelSet::stereo(), true))
{
    // Initialize POLYVERSE LAYER (Metric Modulation)
    nucleus.timeSig = TimeSignature(4, 4);
    nucleus.bpm = 120.0f;
    
    // Kick element
    nucleus.kick.type = RhythmicElement::KICK;
    nucleus.kick.hitsPerBar = 4;
    nucleus.kick.phase = 0.0f;
    nucleus.kick.glow.store(0.0f);
    nucleus.kick.envelope = 0.0f;
    nucleus.kick.frequency = 60.0f;
    nucleus.kick.isGhostable = true;
    nucleus.kick.updateHitPositions();
    
    // Snare element (backbeat on 2 & 4)
    nucleus.snare.type = RhythmicElement::SNARE;
    nucleus.snare.hitsPerBar = 2;
    nucleus.snare.phase = 0.0f;
    nucleus.snare.glow.store(0.0f);
    nucleus.snare.envelope = 0.0f;
    nucleus.snare.frequency = 200.0f;
    nucleus.snare.isGhostable = true;
    nucleus.snare.rotationOffset = 0.25f;  // Backbeat: snare on 2 & 4
    nucleus.snare.updateHitPositions();
    
    // Hat element
    nucleus.hat.type = RhythmicElement::HAT;
    nucleus.hat.hitsPerBar = 8;
    nucleus.hat.phase = 0.0f;
    nucleus.hat.glow.store(0.0f);
    nucleus.hat.envelope = 0.0f;
    nucleus.hat.frequency = 8000.0f;
    nucleus.hat.isGhostable = false;
    nucleus.hat.updateHitPositions();
    
    nucleus.updateGridResolutions();
    
    // Copy nucleus to current and target grooves
    currentGroove = nucleus;
    targetGroove = nucleus;
    
    // Initialize PULSEWARD LAYER (Rhythm Warping)
    warpEngine = std::make_unique<RhythmEngine>();
    
    // Calculate initial orbital field
    recalculateOrbitals();
}

BeatLabAudioProcessor::~BeatLabAudioProcessor() {}

// ============================================================================
// GEOMETRIC MORPHING: Curve application function
// ============================================================================

float BeatLabAudioProcessor::applyCurve(float linearProgress, MorphCurve curve) {
    linearProgress = std::clamp(linearProgress, 0.0f, 1.0f);
    
    switch (curve) {
        case MorphCurve::LINEAR:
            return linearProgress;
            
        case MorphCurve::EXPONENTIAL:
            return linearProgress * linearProgress;
            
        case MorphCurve::LOGARITHMIC:
            return std::sqrt(linearProgress);
            
        case MorphCurve::S_CURVE:
            // Smoothstep: y = 3x² - 2x³ (smooth both ends)
            return linearProgress * linearProgress * (3.0f - 2.0f * linearProgress);
    }
    
    return linearProgress;
}

// ============================================================================
// PUBLIC INTERFACE - POLYVERSE LAYER
// ============================================================================

void BeatLabAudioProcessor::triggerMetricModulation(int orbitalIndex) {
    if (orbitalIndex < 0 || orbitalIndex >= (int)orbitals.size()) return;
    
    const auto& modulation = orbitals[orbitalIndex];
    
    // Set up target groove
    targetGroove.timeSig = modulation.newTimeSig;
    targetGroove.bpm = modulation.newBPM;
    targetGroove.kick.hitsPerBar = modulation.newKickHits;
    targetGroove.snare.hitsPerBar = modulation.newSnareHits;
    targetGroove.hat.hitsPerBar = modulation.newHatHits;
    
    targetGroove.kick.rotationOffset = modulation.kickRotation;
    targetGroove.snare.rotationOffset = modulation.snareRotation;
    targetGroove.hat.rotationOffset = modulation.hatRotation;
    
    targetGroove.kick.updateHitPositions();
    targetGroove.snare.updateHitPositions();
    targetGroove.hat.updateHitPositions();
    
    targetGroove.updateGridResolutions();
    
    // Update nucleus immediately for UI
    nucleus.timeSig = modulation.newTimeSig;
    nucleus.bpm = modulation.newBPM;
    nucleus.kick.hitsPerBar = modulation.newKickHits;
    nucleus.snare.hitsPerBar = modulation.newSnareHits;
    nucleus.hat.hitsPerBar = modulation.newHatHits;
    
    nucleus.kick.rotationOffset = modulation.kickRotation;
    nucleus.snare.rotationOffset = modulation.snareRotation;
    nucleus.hat.rotationOffset = modulation.hatRotation;
    
    nucleus.kick.updateHitPositions();
    nucleus.snare.updateHitPositions();
    nucleus.hat.updateHitPositions();
    nucleus.updateGridResolutions();
    
    // Start morphing
    if (morphDuration > 0.0f) {
        isMorphing = true;
        morphProgress.store(0.0f);
    } else {
        currentGroove = targetGroove;
        morphProgress.store(1.0f);
    }
    
    recalculateOrbitals();
}

void BeatLabAudioProcessor::setNucleusKickHits(int hits) {
    nucleus.kick.hitsPerBar = std::clamp(hits, 1, 16);
    nucleus.kick.updateHitPositions();
    currentGroove.kick.hitsPerBar = nucleus.kick.hitsPerBar;
    targetGroove.kick.hitsPerBar = nucleus.kick.hitsPerBar;
    recalculateOrbitals();
}

void BeatLabAudioProcessor::setNucleusSnareHits(int hits) {
    nucleus.snare.hitsPerBar = std::clamp(hits, 1, 16);
    nucleus.snare.updateHitPositions();
    currentGroove.snare.hitsPerBar = nucleus.snare.hitsPerBar;
    targetGroove.snare.hitsPerBar = nucleus.snare.hitsPerBar;
    recalculateOrbitals();
}

void BeatLabAudioProcessor::setNucleusHatHits(int hits) {
    nucleus.hat.hitsPerBar = std::clamp(hits, 1, 32);
    nucleus.hat.updateHitPositions();
    currentGroove.hat.hitsPerBar = nucleus.hat.hitsPerBar;
    targetGroove.hat.hitsPerBar = nucleus.hat.hitsPerBar;
    recalculateOrbitals();
}

void BeatLabAudioProcessor::setNucleusBPM(float bpm) {
    nucleus.bpm = std::clamp(bpm, 30.0f, 300.0f);
    currentGroove.bpm = nucleus.bpm;
    targetGroove.bpm = nucleus.bpm;
    recalculateOrbitals();
}

void BeatLabAudioProcessor::setNucleusTimeSignature(int beatsPerBar, int beatUnit) {
    nucleus.timeSig = TimeSignature(beatsPerBar, beatUnit);
    nucleus.updateGridResolutions();
    currentGroove.timeSig = nucleus.timeSig;
    targetGroove.timeSig = nucleus.timeSig;
    recalculateOrbitals();
}

void BeatLabAudioProcessor::recalculateOrbitals() {
    // Generate orbitals based on current mode
    if (currentMode == ModulationMode::CLASSIC) {
        orbitals = MetricModulationEngine::generateTechniqueBasedOrbitals(nucleus);
    }
    else if (currentMode == ModulationMode::FRACTAL) {
        orbitals = MetricModulationEngine::calculateOrbitalField(nucleus, currentMode, swingAmount.load());
    }
    else {
        // HYBRID: Combine both
        std::vector<MetricModulation> techOrbitals = 
            MetricModulationEngine::generateTechniqueBasedOrbitals(nucleus);
        std::vector<MetricModulation> fractalOrbitals = 
            MetricModulationEngine::calculateOrbitalField(nucleus, ModulationMode::FRACTAL, swingAmount.load());
        
        orbitals = techOrbitals;
        
        for (const auto& fractal : fractalOrbitals) {
            bool isDuplicate = false;
            for (const auto& tech : orbitals) {
                if (tech.newTimeSig.beatsPerBar == fractal.newTimeSig.beatsPerBar &&
                    tech.newTimeSig.beatUnit == fractal.newTimeSig.beatUnit &&
                    std::abs(tech.newBPM - fractal.newBPM) < 5.0f) {
                    isDuplicate = true;
                    break;
                }
            }
            if (!isDuplicate) {
                orbitals.push_back(fractal);
            }
        }
        
        if (orbitals.size() > 40) {
            orbitals.resize(40);
        }
    }
}

void BeatLabAudioProcessor::recalculateNucleus() {
    // Sync nucleus changes to processing grooves
    currentGroove.kick.rotationOffset = nucleus.kick.rotationOffset;
    currentGroove.kick.gridResolution = nucleus.kick.gridResolution;
    currentGroove.kick.hitPositions = nucleus.kick.hitPositions;
    currentGroove.kick.useCustomPositions = nucleus.kick.useCustomPositions;
    
    targetGroove.kick.rotationOffset = nucleus.kick.rotationOffset;
    targetGroove.kick.gridResolution = nucleus.kick.gridResolution;
    targetGroove.kick.hitPositions = nucleus.kick.hitPositions;
    targetGroove.kick.useCustomPositions = nucleus.kick.useCustomPositions;
    
    // Same for snare and hat
    currentGroove.snare.rotationOffset = nucleus.snare.rotationOffset;
    currentGroove.snare.gridResolution = nucleus.snare.gridResolution;
    currentGroove.snare.hitPositions = nucleus.snare.hitPositions;
    currentGroove.snare.useCustomPositions = nucleus.snare.useCustomPositions;
    
    targetGroove.snare.rotationOffset = nucleus.snare.rotationOffset;
    targetGroove.snare.gridResolution = nucleus.snare.gridResolution;
    targetGroove.snare.hitPositions = nucleus.snare.hitPositions;
    targetGroove.snare.useCustomPositions = nucleus.snare.useCustomPositions;
    
    currentGroove.hat.rotationOffset = nucleus.hat.rotationOffset;
    currentGroove.hat.gridResolution = nucleus.hat.gridResolution;
    currentGroove.hat.hitPositions = nucleus.hat.hitPositions;
    currentGroove.hat.useCustomPositions = nucleus.hat.useCustomPositions;
    
    targetGroove.hat.rotationOffset = nucleus.hat.rotationOffset;
    targetGroove.hat.gridResolution = nucleus.hat.gridResolution;
    targetGroove.hat.hitPositions = nucleus.hat.hitPositions;
    targetGroove.hat.useCustomPositions = nucleus.hat.useCustomPositions;
}

// ============================================================================
// PUBLIC INTERFACE - PULSEWARD LAYER
// ============================================================================

void BeatLabAudioProcessor::updateWarpParameters() {
    if (!warpEngine) return;
    
    // Update warp engine with current parameters
    warpEngine->setWarpAmount(warpAmount.load());
    warpEngine->setSwing(swing.load());
    warpEngine->setVelocityInfluence(velocityInfluence.load());
    warpEngine->setClockRatio(clockRate.load());
}

void BeatLabAudioProcessor::warpMIDIBuffer(juce::MidiBuffer& midiMessages) {
    if (!warpEngine || !warpEnabled.load()) return;
    
    bool isMasterMode = (clockMode.load() == 1);
    warpEngine->processMidi(midiMessages, getPlayHead(), midiMessages.getLastEventTime(), isMasterMode);
    
    // Store last note offset for UI visualization
    lastNoteOffset.store(warpEngine->lastNoteOffset.load());
}

float BeatLabAudioProcessor::getLastNoteOffset() const {
    return lastNoteOffset.load();
}

// ============================================================================
// JUCE AUDIO PROCESSOR INTERFACE
// ============================================================================

void BeatLabAudioProcessor::prepareToPlay(double sampleRate, int samplesPerBlock) {
    currentSampleRate = sampleRate;
    
    if (warpEngine) {
        warpEngine->prepare(sampleRate);
    }
}

void BeatLabAudioProcessor::releaseResources() {}

void BeatLabAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages) {
    int numSamples = buffer.getNumSamples();
    buffer.clear();
    
    if (isMuted.load()) {
        midiMessages.clear();
        return;
    }
    
    // ========================================================================
    // PHASE 1: POLYVERSE LAYER - Generate MIDI from nucleus
    // ========================================================================
    // This would be the drum pattern generation
    // For now, we'll preserve incoming MIDI and just warp it
    
    // ========================================================================
    // PHASE 2: PULSEWARD LAYER - Warp the MIDI timing
    // ========================================================================
    
    // Update warp parameters from controls
    updateWarpParameters();
    
    // Apply PulseWarp warping to MIDI buffer
    warpMIDIBuffer(midiMessages);
}

juce::AudioProcessorEditor* BeatLabAudioProcessor::createEditor() {
    return new BeatLabAudioProcessorEditor(*this);
}

void BeatLabAudioProcessor::getStateInformation(juce::MemoryBlock& destData) {
    // TODO: Save state
}

void BeatLabAudioProcessor::setStateInformation(const void* data, int sizeInBytes) {
    // TODO: Restore state
}

// ============================================================================
// PLUGIN DESCRIPTOR
// ============================================================================

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() {
    return new BeatLabAudioProcessor();
}
