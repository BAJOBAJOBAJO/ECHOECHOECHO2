#pragma once

#include "PluginProcessor.h"
#include <juce_gui_extra/juce_gui_extra.h>

// Estilo de los mandos: cuerpo de cerámica naranja/granate con arco crema.
class KnobLookAndFeel : public juce::LookAndFeel_V4
{
public:
    void drawRotarySlider (juce::Graphics& g, int x, int y, int width, int height,
                           float sliderPos, float startAngle, float endAngle,
                           juce::Slider& slider) override;
};

// Un mando con su etiqueta y su enlace con el parámetro del procesador.
struct Knob
{
    Knob (juce::AudioProcessorValueTreeState& apvts, const juce::String& paramId,
          const juce::String& text, juce::LookAndFeel& laf);

    juce::Slider slider;
    juce::Label label;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> attachment;
};

class EchoEditor : public juce::AudioProcessorEditor
{
public:
    explicit EchoEditor (EchoProcessor&);
    ~EchoEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    EchoProcessor& processor;
    KnobLookAndFeel knobLookAndFeel;
    std::vector<std::unique_ptr<Knob>> knobs;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (EchoEditor)
};
