#pragma once
#include "JuceHeader.h"
#include "PluginProcessor.h"

struct NoteVisualData
{
    float offset;
    float velocity;
};

class RhythmEngine {
public:
    RhythmEngine() :
        sampleRate(44100.0),
        currentMultiplier(1.0),
        targetMultiplier(1.0),
        warpSmoothing(0.02),
        swingAmount(0.0),
        velocityInfluence(0.0f),
        warpAmount(0.0f),
        outerPhase(0.0),
        innerPhase(0.0),
        rng(juce::Time::getHighResolutionTicks()),
        pivot(BeatLabAudioProcessor::SubdivisionPivot::Sixteenths),
        target(BeatLabAudioProcessor::FeelTarget::Mixed),
        virtualPPQAccumulator(0.0),
        lastHostPPQ(0.0)
    {
        lastNoteOffset.store(0.0f);
        clockRatio.setCurrentAndTargetValue(1.0f);
    }

    void prepare(double rate)
    {
        sampleRate = rate;
        clockRatio.reset(rate, 0.1);
    }

    void setTargetRatio(int num, int den) { targetMultiplier = static_cast<double>(num) / den; }
    void setTargetMultiplier(double multiplier) { targetMultiplier = multiplier; }
    void updateSmoothing(double smoothing) { warpSmoothing = smoothing; }
    void setSwing(float swing) { swingAmount = swing; }
    void setVelocityInfluence(float influence) { velocityInfluence = influence; }
    void setWarpAmount(float amount) { warpAmount = amount; }
    void setPivot(BeatLabAudioProcessor::SubdivisionPivot p) { pivot = p; }
    void setTarget(BeatLabAudioProcessor::FeelTarget t) { target = t; }
    void setClockRatio(float ratio) { clockRatio.setTargetValue(ratio); }

    void reset()
    {
        rng.setSeed(juce::Time::getHighResolutionTicks());
        currentMultiplier = targetMultiplier;
        virtualPPQAccumulator = 0.0;
        lastHostPPQ = 0.0;
    }

    // Returns the base PPQ step for a subdivision
    double getStepSize(BeatLabAudioProcessor::SubdivisionPivot p)
    {
        switch (p)
        {
            case BeatLabAudioProcessor::SubdivisionPivot::Sixteenths:  return 0.25;
            case BeatLabAudioProcessor::SubdivisionPivot::Triplets:    return 1.0 / 3.0;
            case BeatLabAudioProcessor::SubdivisionPivot::Quintuplets: return 0.2;
        }
        return 0.25;
    }

    // Returns the grid timing for a target feel
    double getTargetStepSize(BeatLabAudioProcessor::SubdivisionPivot p, BeatLabAudioProcessor::FeelTarget f)
    {
        double base = getStepSize(p);
        switch (f)
        {
            case BeatLabAudioProcessor::FeelTarget::HalfTime:   return base * 2.0;
            case BeatLabAudioProcessor::FeelTarget::DoubleTime: return base * 0.5;
            case BeatLabAudioProcessor::FeelTarget::Mixed:      return base * 1.5; // Dotted feel
        }
        return base;
    }

    double lerp(double a, double b, double t) { return a + t * (b - a); }

    void processMidi(juce::MidiBuffer& midiMessages, juce::AudioPlayHead* playhead, int numSamples, bool isMasterMode) {
        if (playhead == nullptr) return;
        auto position = playhead->getPosition();
        if (!position.hasValue()) return;

        double bpm = position->getBpm().orFallback(120.0);
        double samplesPerBeat = (60.0 / bpm) * sampleRate;
        
        double currentHostPPQ = position->getPpqPosition().orFallback(0.0);
        double deltaPPQ = currentHostPPQ - lastHostPPQ;
        lastHostPPQ = currentHostPPQ;
        
        if (isMasterMode)
            virtualPPQAccumulator += deltaPPQ * clockRatio.getNextValue();
        else
            virtualPPQAccumulator = currentHostPPQ;

        currentMultiplier += (targetMultiplier - currentMultiplier) * warpSmoothing;

        double pivotStep = getStepSize(pivot);
        double targetStep = getTargetStepSize(pivot, target);

        juce::MidiBuffer processedMidi;

        for (const auto metadata : midiMessages) {
            auto msg = metadata.getMessage();
            int sampleOffset = metadata.samplePosition;
            
            // Current PPQ of the note within the block relative to the start of the beat
            double blockStartPPQ = virtualPPQAccumulator;
            double notePpqOffset = sampleOffset / samplesPerBeat;
            double absoluteNotePPQ = blockStartPPQ + notePpqOffset;

            // Find closest grid points
            double pivotGridPoint = std::round(absoluteNotePPQ / pivotStep) * pivotStep;
            double targetGridPoint = std::round(absoluteNotePPQ / targetStep) * targetStep;

            // Morph between grids
            double morphedPPQ = lerp(pivotGridPoint, targetGridPoint, warpAmount);
            
            // Calculate new sample offset
            double newNotePpqOffset = morphedPPQ - blockStartPPQ;
            double warpedOffset = newNotePpqOffset * samplesPerBeat;

            float displacement = 0.0f;

            // Add Dilla Jitter
            if (swingAmount > 0.01f) {
                float velocity = msg.isNoteOn() ? msg.getFloatVelocity() : 0.0f;
                double baseJitter = (rng.nextDouble() - 0.5) * swingAmount * (sampleRate * 0.05);
                displacement = baseJitter * (1.0f + (velocity * velocityInfluence));
                warpedOffset += displacement;
            }

            int finalOffset = juce::jlimit(0, numSamples - 1, (int)warpedOffset);
            processedMidi.addEvent(msg, finalOffset);

            if (msg.isNoteOn())
                lastNoteOffset.store(displacement / (sampleRate * 0.05f)); // Normalized for UI
        }

        midiMessages.swapWith(processedMidi);

        outerPhase = std::fmod(currentHostPPQ, 1.0);
        innerPhase = std::fmod(virtualPPQAccumulator * currentMultiplier, 1.0);
    }

    float getDAWPhase() const { return (float)outerPhase; }
    float getVirtualPhase() const { return (float)innerPhase; }

    std::atomic<float> lastNoteOffset;

private:
    double sampleRate, currentMultiplier, targetMultiplier, warpSmoothing;
    float swingAmount, velocityInfluence, warpAmount;
    double outerPhase, innerPhase;
    juce::Random rng;
    BeatLabAudioProcessor::SubdivisionPivot pivot;
    BeatLabAudioProcessor::FeelTarget target;

    double virtualPPQAccumulator;
    double lastHostPPQ;
    juce::LinearSmoothedValue<float> clockRatio;
};
