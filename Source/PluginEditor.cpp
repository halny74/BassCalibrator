#include "PluginEditor.h"

static juce::String fmt (double v) { return v <= -70.0 ? juce::String ("--.-") : juce::String (v, 1); }

BassCalibratorAudioProcessorEditor::BassCalibratorAudioProcessorEditor (BassCalibratorAudioProcessor& p)
    : AudioProcessorEditor (&p), proc (p)
{
    addAndMakeVisible (measureButton);
    addAndMakeVisible (refButton);
    measureButton.onClick = [this] { proc.toggleMeasure(); };
    refButton.onClick = [this]
    {
        const double l = proc.measuredLufs();
        if (l > -70.0) { proc.refLufs = (float) l; proc.refRms = (float) proc.measuredRms(); }
    };
    setSize (420, 280);
    startTimerHz (15);
}

void BassCalibratorAudioProcessorEditor::timerCallback()
{
    measureButton.setButtonText (proc.isMeasuring() ? "STOP" : "START");
    repaint();
}

void BassCalibratorAudioProcessorEditor::paint (juce::Graphics& g)
{
    g.fillAll (juce::Colour (0xff1a1d24));
    const double l = proc.measuredLufs(), r = proc.measuredRms();
    const double refL = proc.refLufs.load(), refR = proc.refRms.load();
    const bool valid = l > -70.0 && refL > -70.0;
    const double d = l - refL;

    g.setColour (! valid ? juce::Colours::grey
                 : std::abs (d) <= 1.0 ? juce::Colours::limegreen
                 : std::abs (d) <= 3.0 ? juce::Colours::orange : juce::Colours::red);
    g.setFont (juce::FontOptions (46.0f));
    g.drawText (valid ? (d >= 0 ? "+" : "") + juce::String (d, 1) + " LU" : juce::String ("--.- LU"),
                0, 10, getWidth(), 60, juce::Justification::centred);

    g.setColour (juce::Colours::white);
    g.setFont (juce::FontOptions (15.0f));
    auto line = [&] (const juce::String& s, int y) { g.drawText (s, 0, y, getWidth(), 24, juce::Justification::centred); };
    line ("Pomiar:   " + fmt (l) + " LUFS   |   " + fmt (r) + " dBFS RMS", 85);
    line ("Wzorzec:   " + fmt (refL) + " LUFS   |   " + fmt (refR) + " dBFS RMS", 112);
    line ("Roznica RMS: " + (r > -70.0 && refR > -70.0 ? juce::String (r - refR, 1) + " dB" : juce::String ("--.-")), 139);
    line ("Na zywo:   " + fmt (proc.liveLufs.load()) + " LUFS   |   " + fmt (proc.liveRms.load()) + " dBFS RMS", 175);
}

void BassCalibratorAudioProcessorEditor::resized()
{
    auto row = getLocalBounds().reduced (20).removeFromBottom (40);
    measureButton.setBounds (row.removeFromLeft (row.getWidth() / 2 - 6));
    row.removeFromLeft (12);
    refButton.setBounds (row);
}
