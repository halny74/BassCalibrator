#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"

class BassCalibratorAudioProcessorEditor : public juce::AudioProcessorEditor, private juce::Timer
{
public:
    explicit BassCalibratorAudioProcessorEditor (BassCalibratorAudioProcessor&);
    void paint (juce::Graphics&) override;
    void resized() override;

private:
    void timerCallback() override;
    BassCalibratorAudioProcessor& proc;
    juce::TextButton measureButton { "START" }, refButton { "Zapisz jako wzorzec" };
};
