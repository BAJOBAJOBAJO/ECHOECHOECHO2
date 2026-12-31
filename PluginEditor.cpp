#include "PluginEditor.h"

namespace
{
    constexpr int   editorWidth  = 640;
    constexpr int   editorHeight = 320;
    const juce::Colour cream     { 0xfffff1dc };
    const juce::Colour darkBrown { 0xff3a1409 };
}

//==============================================================================
void KnobLookAndFeel::drawRotarySlider (juce::Graphics& g, int x, int y, int width, int height,
                                        float sliderPos, float startAngle, float endAngle,
                                        juce::Slider&)
{
    auto bounds = juce::Rectangle<float> ((float) x, (float) y, (float) width, (float) height).reduced (6.0f);
    const float diameter = juce::jmin (bounds.getWidth(), bounds.getHeight());
    const auto  centre   = bounds.getCentre();
    const float radius   = diameter * 0.5f;
    const float angle    = startAngle + sliderPos * (endAngle - startAngle);
    const float arcRadius = radius - 3.0f;

    // Pista oscura del arco
    juce::Path track;
    track.addCentredArc (centre.x, centre.y, arcRadius, arcRadius, 0.0f, startAngle, endAngle, true);
    g.setColour (juce::Colour (0x66000000));
    g.strokePath (track, juce::PathStrokeType (4.0f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

    // Arco de valor
    juce::Path value;
    value.addCentredArc (centre.x, centre.y, arcRadius, arcRadius, 0.0f, startAngle, angle, true);
    g.setColour (cream);
    g.strokePath (value, juce::PathStrokeType (4.0f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

    // Cuerpo del mando
    auto body = juce::Rectangle<float> (diameter, diameter).withCentre (centre).reduced (10.0f);
    g.setGradientFill (juce::ColourGradient (juce::Colour (0xffe8914f), body.getX() + body.getWidth() * 0.3f,
                                             body.getY() + body.getHeight() * 0.3f,
                                             darkBrown, body.getRight(), body.getBottom(), true));
    g.fillEllipse (body);
    g.setColour (juce::Colour (0x88000000));
    g.drawEllipse (body, 1.5f);

    // Indicador
    const float inner = radius * 0.25f;
    const float outer = radius * 0.62f;
    const float dx = std::sin (angle);
    const float dy = -std::cos (angle);
    g.setColour (cream);
    g.drawLine (centre.x + dx * inner, centre.y + dy * inner,
                centre.x + dx * outer, centre.y + dy * outer, 2.5f);
}

//==============================================================================
Knob::Knob (juce::AudioProcessorValueTreeState& apvts, const juce::String& paramId,
            const juce::String& text, juce::LookAndFeel& laf)
{
    slider.setLookAndFeel (&laf);
    slider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    slider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 70, 18);
    slider.setColour (juce::Slider::textBoxTextColourId, cream);
    slider.setColour (juce::Slider::textBoxBackgroundColourId, juce::Colours::transparentBlack);
    slider.setColour (juce::Slider::textBoxOutlineColourId, juce::Colours::transparentBlack);

    label.setText (text, juce::dontSendNotification);
    label.setJustificationType (juce::Justification::centred);
    label.setColour (juce::Label::textColourId, cream);
    label.setFont (juce::Font (12.0f, juce::Font::bold));

    attachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (apvts, paramId, slider);
}

//==============================================================================
EchoEditor::EchoEditor (EchoProcessor& p)
    : AudioProcessorEditor (&p), processor (p)
{
    setSize (editorWidth, editorHeight);

    const std::pair<const char*, const char*> specs[] = {
        { "time",     "TIME"     },
        { "feedback", "FEEDBACK" },
        { "mix",      "MIX"      },
        { "tone",     "TONE"     },
        { "drive",    "DRIVE"    }
    };

    for (auto [id, name] : specs)
    {
        auto knob = std::make_unique<Knob> (processor.apvts, id, name, knobLookAndFeel);
        addAndMakeVisible (knob->slider);
        addAndMakeVisible (knob->label);
        knobs.push_back (std::move (knob));
    }
}

EchoEditor::~EchoEditor()
{
    for (auto& k : knobs)
        k->slider.setLookAndFeel (nullptr);
}

void EchoEditor::paint (juce::Graphics& g)
{
    auto bounds = getLocalBounds().toFloat();

    // Degradado base: melocotón arriba a la izquierda, naranja abajo a la derecha
    g.setGradientFill (juce::ColourGradient (juce::Colour (0xfff7b98a), 0.0f, 0.0f,
                                             juce::Colour (0xffe0692f), bounds.getWidth(), bounds.getHeight(), false));
    g.fillAll();

    // Manchas de luz y sombra granate
    g.setGradientFill (juce::ColourGradient (juce::Colour (0x88ffd3a6), 150.0f, 80.0f,
                                             juce::Colour (0x00ffd3a6), 460.0f, 300.0f, true));
    g.fillRect (bounds);

    g.setGradientFill (juce::ColourGradient (juce::Colour (0xaa7a2214), 520.0f, 0.0f,
                                             juce::Colour (0x007a2214), 520.0f, 200.0f, true));
    g.fillRect (bounds);

    // Grano de película
    juce::Random random (7);
    for (int i = 0; i < 7000; ++i)
    {
        g.setColour (random.nextBool() ? juce::Colour (0x18000000) : juce::Colour (0x14ffffff));
        g.fillRect (random.nextFloat() * bounds.getWidth(), random.nextFloat() * bounds.getHeight(), 1.0f, 1.0f);
    }

    // Título
    g.setColour (cream);
    g.setFont (juce::Font (26.0f, juce::Font::bold));
    g.drawText ("EchoEchoEcho", 24, 14, 400, 34, juce::Justification::left);

    g.setFont (juce::Font (11.0f, juce::Font::plain));
    g.setColour (cream.withAlpha (0.8f));
    g.drawText ("DELAY", 26, 44, 200, 16, juce::Justification::left);
}

void EchoEditor::resized()
{
    auto area = getLocalBounds().reduced (20).withTrimmedTop (50);
    const int cellWidth = area.getWidth() / (int) knobs.size();

    for (auto& k : knobs)
    {
        auto cell = area.removeFromLeft (cellWidth).reduced (4);
        k->slider.setBounds (cell.removeFromTop (cell.getHeight() - 22));
        k->label.setBounds (cell);
    }
}
