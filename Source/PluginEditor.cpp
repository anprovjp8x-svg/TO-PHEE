#include "PluginEditor.h"

namespace
{
    struct Group { const char* title; int count; const char* toggleId; };
    const Group kGroups[] = {
        { "CLEAN",      3, "cleanOn"  },
        { "DYNAMICS",   5, "compOn"   },
        { "DE-ESS",     3, "deessOn"  },
        { "SATURATION", 2, "satOn"    },
        { "COLOR EQ",   4, "colorOn"  },
        { "SPACE",      6, "spaceOn"  },
        { "OUTPUT",     2, nullptr    }
    };
    constexpr int numGroups = 7;
    constexpr int cellW = 72, pad = 14, gap = 10, panelH = 196;
}

VocalMixAudioProcessorEditor::VocalMixAudioProcessorEditor (VocalMixAudioProcessor& p)
    : AudioProcessorEditor (&p), proc (p)
{
    setLookAndFeel (&lnf);

    for (size_t i = 0; i < kPresets.size(); ++i)
        presetBox.addItem (kPresets[i].name, (int) i + 1);
    addAndMakeVisible (presetBox);
    presetAtt = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment> (proc.apvts, "preset", presetBox);

    prevBtn.onClick = [this]
    {
        const int n = (int) kPresets.size();
        presetBox.setSelectedItemIndex ((presetBox.getSelectedItemIndex() + n - 1) % n, juce::sendNotificationAsync);
    };
    nextBtn.onClick = [this]
    {
        const int n = (int) kPresets.size();
        presetBox.setSelectedItemIndex ((presetBox.getSelectedItemIndex() + 1) % n, juce::sendNotificationAsync);
    };
    addAndMakeVisible (prevBtn);
    addAndMakeVisible (nextBtn);

    addAndMakeVisible (bypassBtn);
    bypassAtt = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment> (proc.apvts, "bypass", bypassBtn);

    // Thu tu phai khop voi kGroups
    addKnob ("hpf",   "CLEANUP", " Hz");
    addKnob ("mudF",  "MUD FREQ", " Hz");
    addKnob ("mud",   "MUD CUT", " dB");

    addKnob ("thr",    "THRESH", " dB");
    addKnob ("ratio",  "RATIO", ":1");
    addKnob ("atk",    "ATTACK", " ms");
    addKnob ("rel",    "RELEASE", " ms");
    addKnob ("makeup", "MAKEUP", " dB");

    addKnob ("deessF",   "FREQ", " Hz");
    addKnob ("deess",    "AMOUNT", "");
    addKnob ("deessThr", "THRESH", " dB");

    addKnob ("drive",  "DRIVE", "");
    addKnob ("satMix", "MIX", "");

    addKnob ("presF", "PRES FREQ", " Hz");
    addKnob ("pres",  "PRESENCE", " dB");
    addKnob ("airF",  "AIR FREQ", " Hz");
    addKnob ("air",   "AIR", " dB");

    addKnob ("dTime", "DLY TIME", " ms");
    addKnob ("dFb",   "DLY FB", "");
    addKnob ("dMix",  "DLY MIX", "");
    addKnob ("rSize", "RVB SIZE", "");
    addKnob ("rDamp", "RVB DAMP", "");
    addKnob ("rMix",  "RVB MIX", "");

    addKnob ("out",  "OUTPUT", " dB");
    addKnob ("ceil", "CEILING", " dB");

    for (auto& g : kGroups)
    {
        if (g.toggleId == nullptr) continue;
        auto t = std::make_unique<juce::ToggleButton> ("ON");
        addAndMakeVisible (*t);
        toggleAtts.push_back (std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment> (proc.apvts, g.toggleId, *t));
        toggles.push_back (std::move (t));
    }

    setSize (1190, 560);
    startTimerHz (30);
}

VocalMixAudioProcessorEditor::~VocalMixAudioProcessorEditor()
{
    stopTimer();
    setLookAndFeel (nullptr);
}

void VocalMixAudioProcessorEditor::addKnob (const juce::String& id, const juce::String& name, const juce::String& suffix)
{
    auto k = std::make_unique<Knob>();
    k->s.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    k->s.setRotaryParameters (juce::MathConstants<float>::pi * 1.2f, juce::MathConstants<float>::pi * 2.8f, true);
    k->s.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 68, 18);
    k->s.setTextValueSuffix (suffix);
    k->l.setText (name, juce::dontSendNotification);
    k->l.setJustificationType (juce::Justification::centred);
    k->l.setFont (juce::Font (juce::FontOptions (11.f, juce::Font::bold)));
    addAndMakeVisible (k->s);
    addAndMakeVisible (k->l);
    k->a = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (proc.apvts, id, k->s);
    knobs.push_back (std::move (k));
}

void VocalMixAudioProcessorEditor::resized()
{
    auto area = getLocalBounds().reduced (20, 16);
    auto header = area.removeFromTop (80);
    area.removeFromTop (8);
    auto row1 = area.removeFromTop (panelH);
    area.removeFromTop (8);
    auto row2 = area.removeFromTop (panelH);
    area.removeFromTop (8);
    footer = area.removeFromTop (30);

    const int cy = header.getCentreY() - 16;
    bypassBtn.setBounds (header.removeFromRight (100).withY (cy).withHeight (32));
    header.removeFromRight (10);
    nextBtn.setBounds (header.removeFromRight (34).withY (cy).withHeight (32));
    header.removeFromRight (8);
    presetBox.setBounds (header.removeFromRight (240).withY (cy).withHeight (32));
    header.removeFromRight (8);
    prevBtn.setBounds (header.removeFromRight (34).withY (cy).withHeight (32));

    panelRects.clear();
    size_t ki = 0, ti = 0;
    int gi = 0;

    auto layoutRow = [&] (juce::Rectangle<int> row, int first, int last)
    {
        int total = gap * (last - first);
        for (int i = first; i <= last; ++i) total += kGroups[i].count * cellW + 2 * pad;
        int x = row.getX() + (row.getWidth() - total) / 2;
        for (int i = first; i <= last; ++i, ++gi)
        {
            const auto& g = kGroups[i];
            juce::Rectangle<int> r (x, row.getY(), g.count * cellW + 2 * pad, row.getHeight());
            panelRects.push_back (r);
            if (g.toggleId != nullptr && ti < toggles.size())
                toggles[ti++]->setBounds (r.getRight() - pad - 40, r.getY() + 10, 40, 20);
            for (int k = 0; k < g.count && ki < knobs.size(); ++k, ++ki)
            {
                const int cx = r.getX() + pad + k * cellW;
                knobs[ki]->l.setBounds (cx, r.getY() + 38, cellW, 16);
                knobs[ki]->s.setBounds (cx, r.getY() + 54, cellW, 136);
            }
            x += r.getWidth() + gap;
        }
    };
    layoutRow (row1, 0, 2);
    layoutRow (row2, 3, 6);
}

void VocalMixAudioProcessorEditor::paint (juce::Graphics& g)
{
    g.setGradientFill (juce::ColourGradient (juce::Colour (0xff2b0b26), 0.f, 0.f,
                                             juce::Colour (0xff5a1647), (float) getWidth(), (float) getHeight(), false));
    g.fillAll();
    g.setColour (juce::Colour (0x22ff5fb0));
    g.fillEllipse ((float) getWidth() - 320.f, -170.f, 460.f, 460.f);
    g.setColour (juce::Colour (0x14ffc2e0));
    g.fillEllipse (-140.f, (float) getHeight() - 200.f, 380.f, 380.f);

    g.setColour (juce::Colours::white);
    g.setFont (juce::Font (juce::FontOptions (34.f, juce::Font::bold)));
    g.drawText ("VOCAL", 28, 24, 140, 40, juce::Justification::centredLeft);
    g.setColour (juce::Colour (0xffff4fa3));
    g.drawText ("MIX", 150, 24, 100, 40, juce::Justification::centredLeft);
    g.setColour (juce::Colour (0xffffc2e0));
    g.setFont (juce::Font (juce::FontOptions (13.f)));
    g.drawText ("one-plugin vocal chain", 30, 60, 320, 20, juce::Justification::centredLeft);

    for (size_t i = 0; i < panelRects.size(); ++i)
    {
        auto r = panelRects[i].toFloat();
        g.setColour (juce::Colour (0x1affffff));
        g.fillRoundedRectangle (r, 18.f);
        g.setColour (juce::Colour (0x44ffb0da));
        g.drawRoundedRectangle (r.reduced (0.5f), 18.f, 1.f);
        g.setColour (juce::Colour (0xffff9acb));
        g.setFont (juce::Font (juce::FontOptions (12.f, juce::Font::bold)));
        g.drawText (kGroups[i].title, panelRects[i].withHeight (40).withTrimmedLeft (pad),
                    juce::Justification::centredLeft);
    }

    auto f = footer.toFloat();
    g.setColour (juce::Colour (0xffffc2e0));
    g.setFont (juce::Font (juce::FontOptions (12.f, juce::Font::bold)));
    g.drawText ("OUT", footer.withWidth (36), juce::Justification::centredLeft);
    auto bar = f.withTrimmedLeft (40).withSizeKeepingCentre (f.getWidth() - 40, 8.f);
    g.setColour (juce::Colour (0x33ffffff));
    g.fillRoundedRectangle (bar, 4.f);
    const float db = juce::Decibels::gainToDecibels (level, -60.f);
    const float frac = juce::jlimit (0.f, 1.f, juce::jmap (db, -60.f, 0.f, 0.f, 1.f));
    g.setGradientFill (juce::ColourGradient (juce::Colour (0xffff3d9a), bar.getX(), 0.f,
                                             juce::Colour (0xffffc2e0), bar.getRight(), 0.f, false));
    g.fillRoundedRectangle (bar.withWidth (bar.getWidth() * frac), 4.f);
}

void VocalMixAudioProcessorEditor::timerCallback()
{
    level = juce::jmax (proc.outLevel.load(), level * 0.88f);
    repaint (footer);
}
