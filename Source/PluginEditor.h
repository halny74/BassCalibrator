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
    void sendVolume (int value);
    void startMatch();
    void stopMatch (const juce::String& message);
    void matchStep();

    juce::ComboBox midiBox, channelBox;
    juce::Slider volume;
    juce::TextButton matchButton { "DOPASUJ" };
    juce::Array<juce::MidiDeviceInfo> devices;
    std::unique_ptr<juce::MidiOutput> midi;
    juce::String status { "Wybierz wyjscie MIDI" };
    bool matching = false;
    double startedAt = 0, previousLufs = 0, dbPerStep = 0.3;
    int previousValue = -1, iteration = 0;
    juce::TextButton measureButton { "START" }, refButton { "Zapisz jako wzorzec" };
};
