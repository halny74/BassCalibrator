#include "PluginProcessor.h"
#include "PluginEditor.h"

BassCalibratorAudioProcessor::BassCalibratorAudioProcessor()
    : AudioProcessor (BusesProperties()
                      .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                      .withOutput ("Output", juce::AudioChannelSet::stereo(), true)) {}

bool BassCalibratorAudioProcessor::isBusesLayoutSupported (const BusesLayout& l) const
{
    const auto in = l.getMainInputChannelSet();
    return in == l.getMainOutputChannelSet()
        && (in == juce::AudioChannelSet::mono() || in == juce::AudioChannelSet::stereo());
}

void BassCalibratorAudioProcessor::prepareToPlay (double fs, int)
{
    for (auto& f : filter) f.prepare (fs);
    blockSize = juce::roundToInt (fs * 0.1);
    filled = 0; sumK = sumR = 0;
    liveK = {}; liveR = {}; recent = {};
}

void BassCalibratorAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;
    const int channels = juce::jmin (2, buffer.getNumChannels());
    if (channels == 0) return;

    if (resetRequest.exchange (false)) { count = 0; filled = 0; sumK = sumR = 0; }

    for (int i = 0; i < buffer.getNumSamples(); ++i)
    {
        for (int ch = 0; ch < channels; ++ch)
        {
            const double x = buffer.getSample (ch, i);
            const double k = filter[ch].process (x);
            sumK += k * k;
            sumR += x * x / channels;
        }

        if (++filled < blockSize) continue;

        const double k = sumK / blockSize, r = sumR / blockSize;
        liveK[(size_t) liveIndex] = k;
        liveR[(size_t) liveIndex] = r;
        liveIndex = (liveIndex + 1) % 4;
        liveLufs = (float) toDb ((liveK[0] + liveK[1] + liveK[2] + liveK[3]) / 4, -0.691);
        liveRms  = (float) toDb ((liveR[0] + liveR[1] + liveR[2] + liveR[3]) / 4, 0.0);

        recent[(size_t) recentIndex] = (float) k;
        recentIndex = (recentIndex + 1) % 30;
        recentLufs = (float) gated (recent.data(), 30, -0.691, -10.0);

        const int n = count.load();
        if (measuring && n < maxBlocks)
        {
            lufsBlocks[(size_t) n] = (float) k;
            rmsBlocks[(size_t) n] = (float) r;
            count = n + 1;
        }
        filled = 0; sumK = sumR = 0;
    }
}

void BassCalibratorAudioProcessor::toggleMeasure()
{
    if (! measuring) { count = 0; resetRequest = true; }
    measuring = ! measuring.load();
}

void BassCalibratorAudioProcessor::getStateInformation (juce::MemoryBlock& dest)
{
    juce::XmlElement xml ("BassCalibratorState");
    xml.setAttribute ("refLufs", refLufs.load());
    xml.setAttribute ("refRms", refRms.load());
    copyXmlToBinary (xml, dest);
}

void BassCalibratorAudioProcessor::setStateInformation (const void* data, int size)
{
    if (auto xml = getXmlFromBinary (data, size))
    {
        refLufs = (float) xml->getDoubleAttribute ("refLufs", -120.0);
        refRms  = (float) xml->getDoubleAttribute ("refRms", -120.0);
    }
}

juce::AudioProcessorEditor* BassCalibratorAudioProcessor::createEditor()
{
    return new BassCalibratorAudioProcessorEditor (*this);
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new BassCalibratorAudioProcessor(); }
