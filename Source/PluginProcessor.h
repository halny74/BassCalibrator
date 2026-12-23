#pragma once
#include <JuceHeader.h>
#include <array>
#include <atomic>
#include "Loudness.h"

class BassCalibratorAudioProcessor : public juce::AudioProcessor
{
public:
    static constexpr int maxBlocks = 3000; // 5 minut po 100 ms

    BassCalibratorAudioProcessor();

    void prepareToPlay (double sampleRate, int) override;
    void releaseResources() override {}
    bool isBusesLayoutSupported (const BusesLayout&) const override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }
    const juce::String getName() const override { return JucePlugin_Name; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    double getTailLengthSeconds() const override { return 0.0; }
    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram (int) override {}
    const juce::String getProgramName (int) override { return {}; }
    void changeProgramName (int, const juce::String&) override {}
    void getStateInformation (juce::MemoryBlock&) override;
    void setStateInformation (const void*, int) override;

    void toggleMeasure();
    void restartMeasure() { count = 0; resetRequest = true; measuring = true; }
    double measureSeconds() const { return count.load() * 0.1; }
    bool isMeasuring() const { return measuring.load(); }
    double measuredLufs() const { return gated (lufsBlocks.data(), count.load(), -0.691, -10.0); }
    double measuredRms() const  { return gated (rmsBlocks.data(), count.load(), 0.0, -10.0); }

    std::atomic<float> liveLufs { -120.0f }, liveRms { -120.0f }, recentLufs { -120.0f }; // recent = ostatnie 3 s
    std::atomic<float> refLufs { -120.0f }, refRms { -120.0f }; // -120 = brak wzorca

private:
    std::array<float, maxBlocks> lufsBlocks {}, rmsBlocks {};
    std::array<double, 4> liveK {}, liveR {};
    std::array<float, 30> recent {};
    int recentIndex = 0;
    std::atomic<int> count { 0 };
    std::atomic<bool> measuring { false }, resetRequest { false };
    KFilter filter[2];
    double sumK = 0, sumR = 0;
    int blockSize = 4800, filled = 0, liveIndex = 0;
};
