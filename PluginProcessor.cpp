#include "PluginProcessor.h"
#include "PluginEditor.h"

EchoProcessor::EchoProcessor()
    : AudioProcessor (BusesProperties()
                        .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                        .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "PARAMETERS", createLayout())
{
}

juce::AudioProcessorValueTreeState::ParameterLayout EchoProcessor::createLayout()
{
    using Float = juce::AudioParameterFloat;
    using Range = juce::NormalisableRange<float>;

    juce::AudioProcessorValueTreeState::ParameterLayout layout;

    layout.add (std::make_unique<Float> (juce::ParameterID { "time", 1 }, "Time",
                                         Range (1.0f, 2000.0f, 0.1f, 0.4f), 375.0f,
                                         juce::AudioParameterFloatAttributes().withLabel ("ms")));

    layout.add (std::make_unique<Float> (juce::ParameterID { "feedback", 1 }, "Feedback",
                                         Range (0.0f, 95.0f, 0.1f), 35.0f,
                                         juce::AudioParameterFloatAttributes().withLabel ("%")));

    layout.add (std::make_unique<Float> (juce::ParameterID { "mix", 1 }, "Mix",
                                         Range (0.0f, 100.0f, 0.1f), 30.0f,
                                         juce::AudioParameterFloatAttributes().withLabel ("%")));

    layout.add (std::make_unique<Float> (juce::ParameterID { "tone", 1 }, "Tone",
                                         Range (300.0f, 18000.0f, 0.1f, 0.3f), 6500.0f,
                                         juce::AudioParameterFloatAttributes().withLabel ("Hz")));

    layout.add (std::make_unique<Float> (juce::ParameterID { "drive", 1 }, "Drive",
                                         Range (0.0f, 100.0f, 0.1f), 15.0f,
                                         juce::AudioParameterFloatAttributes().withLabel ("%")));

    return layout;
}

bool EchoProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    const auto& in  = layouts.getMainInputChannelSet();
    const auto& out = layouts.getMainOutputChannelSet();

    if (out != juce::AudioChannelSet::mono() && out != juce::AudioChannelSet::stereo())
        return false;

    return in == out;
}

void EchoProcessor::prepareToPlay (double sr, int samplesPerBlock)
{
    sampleRate = sr;

    juce::dsp::ProcessSpec spec { sr, (juce::uint32) samplesPerBlock, 2 };

    delay.setMaximumDelayInSamples ((int) (sr * 2.0) + 16);  // hasta 2 s
    delay.prepare (spec);
    delay.reset();

    for (auto& f : toneFilters)
        f.reset();

    const float startDelay = apvts.getRawParameterValue ("time")->load() * (float) sr / 1000.0f;
    smoothedDelay.reset (sr, 0.05);
    smoothedDelay.setCurrentAndTargetValue (startDelay);
}

void EchoProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;

    const int numChannels = juce::jmin (buffer.getNumChannels(), 2);
    const int numSamples  = buffer.getNumSamples();

    const float timeMs   = apvts.getRawParameterValue ("time")->load();
    const float feedback = apvts.getRawParameterValue ("feedback")->load() / 100.0f;
    const float mix      = apvts.getRawParameterValue ("mix")->load() / 100.0f;
    const float drive    = apvts.getRawParameterValue ("drive")->load() / 100.0f;
    const float tone     = apvts.getRawParameterValue ("tone")->load();

    const auto coeffs = juce::IIRCoefficients::makeLowPass (sampleRate, tone);
    for (auto& f : toneFilters)
        f.setCoefficients (coeffs);

    smoothedDelay.setTargetValue (timeMs * (float) sampleRate / 1000.0f);

    for (int i = 0; i < numSamples; ++i)
    {
        const float delaySamples = smoothedDelay.getNextValue();

        for (int ch = 0; ch < numChannels; ++ch)
        {
            float* data = buffer.getWritePointer (ch);
            const float in = data[i];

            const float wet = delay.popSample (ch, delaySamples);

            // Lo que vuelve al bucle: filtrado de tono y saturación suave.
            float fbSig = toneFilters[(size_t) ch].processSingleSampleRaw (wet);
            fbSig = (1.0f - drive) * fbSig + drive * std::tanh (fbSig * 3.0f);

            delay.pushSample (ch, in + fbSig * feedback);

            data[i] = in * (1.0f - mix) + wet * mix;
        }
    }
}

juce::AudioProcessorEditor* EchoProcessor::createEditor()
{
    return new EchoEditor (*this);
}

void EchoProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    std::unique_ptr<juce::XmlElement> xml (state.createXml());
    juce::copyXmlToBinary (*xml, destData);
}

void EchoProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xml (juce::getXmlFromBinary (data, sizeInBytes));

    if (xml != nullptr && xml->hasTagName (apvts.state.getType()))
        apvts.replaceState (juce::ValueTree::fromXml (*xml));
}

// Punto de entrada que JUCE usa para crear el plugin en VST3 y AU.
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new EchoProcessor();
}
