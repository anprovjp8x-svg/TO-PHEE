#include "PluginProcessor.h"
#include "PluginEditor.h"

using APVTS = juce::AudioProcessorValueTreeState;

APVTS::ParameterLayout VocalMixAudioProcessor::createLayout()
{
    using F = juce::AudioParameterFloat;
    using R = juce::NormalisableRange<float>;
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> p;

    auto addF = [&] (const char* id, const char* name, float lo, float hi, float step, float def, float skew = 1.f)
    { p.push_back (std::make_unique<F> (juce::ParameterID { id, 1 }, name, R (lo, hi, step, skew), def)); };
    auto addB = [&] (const char* id, const char* name, bool def)
    { p.push_back (std::make_unique<juce::AudioParameterBool> (juce::ParameterID { id, 1 }, name, def)); };

    juce::StringArray names;
    for (auto& d : kPresets) names.add (d.name);
    p.push_back (std::make_unique<juce::AudioParameterChoice> (juce::ParameterID { "preset", 1 }, "Preset", names, 0));
    addB ("bypass", "Bypass", false);

    addB ("cleanOn", "Clean On", true);
    addF ("hpf",   "Cleanup",   20.f, 300.f, 1.f, 80.f, 0.4f);
    addF ("mudF",  "Mud Freq",  100.f, 800.f, 1.f, 300.f, 0.5f);
    addF ("mud",   "Mud Cut",   -8.f, 0.f, 0.1f, -3.f);

    addB ("compOn", "Comp On", true);
    addF ("thr",    "Threshold", -40.f, 0.f, 0.1f, -19.f);
    addF ("ratio",  "Ratio",     1.f, 10.f, 0.1f, 4.f);
    addF ("atk",    "Attack",    1.f, 100.f, 0.1f, 10.f, 0.5f);
    addF ("rel",    "Release",   20.f, 500.f, 1.f, 120.f, 0.5f);
    addF ("makeup", "Makeup",    0.f, 12.f, 0.1f, 2.4f);

    addB ("deessOn", "De-ess On", true);
    addF ("deessF",   "De-ess Freq", 4000.f, 10000.f, 10.f, 6500.f);
    addF ("deess",    "De-ess Amount", 0.f, 1.f, 0.01f, 0.4f);
    addF ("deessThr", "De-ess Thresh", -40.f, -10.f, 0.1f, -28.f);

    addB ("satOn", "Sat On", true);
    addF ("drive",  "Drive", 0.f, 1.f, 0.01f, 0.3f);
    addF ("satMix", "Sat Mix", 0.f, 1.f, 0.01f, 0.3f);

    addB ("colorOn", "Color On", true);
    addF ("presF", "Presence Freq", 1000.f, 8000.f, 10.f, 3500.f, 0.5f);
    addF ("pres",  "Presence", -6.f, 6.f, 0.1f, 2.f);
    addF ("airF",  "Air Freq", 6000.f, 16000.f, 10.f, 10000.f);
    addF ("air",   "Air", -6.f, 6.f, 0.1f, 1.5f);

    addB ("spaceOn", "Space On", true);
    addF ("dTime", "Delay Time", 50.f, 800.f, 1.f, 280.f);
    addF ("dFb",   "Delay Feedback", 0.f, 0.8f, 0.01f, 0.3f);
    addF ("dMix",  "Delay Mix", 0.f, 0.5f, 0.01f, 0.06f);
    addF ("rSize", "Reverb Size", 0.f, 1.f, 0.01f, 0.5f);
    addF ("rDamp", "Reverb Damp", 0.f, 1.f, 0.01f, 0.6f);
    addF ("rMix",  "Reverb Mix", 0.f, 0.5f, 0.01f, 0.06f);

    addF ("out",  "Output", -12.f, 12.f, 0.1f, 0.f);
    addF ("ceil", "Ceiling", -6.f, -0.1f, 0.1f, -1.f);
    return { p.begin(), p.end() };
}

VocalMixAudioProcessor::VocalMixAudioProcessor()
    : AudioProcessor (BusesProperties()
          .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
          .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "STATE", createLayout())
{
    apvts.addParameterListener ("preset", this);
}

VocalMixAudioProcessor::~VocalMixAudioProcessor()
{
    apvts.removeParameterListener ("preset", this);
    cancelPendingUpdate();
}

void VocalMixAudioProcessor::parameterChanged (const juce::String& id, float)
{
    if (id == "preset" && ! restoring) triggerAsyncUpdate();
}

void VocalMixAudioProcessor::handleAsyncUpdate()
{
    applyPreset ((int) *apvts.getRawParameterValue ("preset"));
}

void VocalMixAudioProcessor::applyPreset (int index)
{
    if (index < 0 || index >= (int) kPresets.size()) return;
    const auto& d = kPresets[(size_t) index];
    auto set = [this] (const char* id, float v)
    {
        if (auto* prm = apvts.getParameter (id))
            prm->setValueNotifyingHost (prm->convertTo0to1 (v));
    };
    set ("hpf", d.hpf); set ("mudF", 300.f); set ("mud", d.mud);
    set ("thr", -3.f - d.comp * 27.f); set ("ratio", 1.f + d.comp * 5.f);
    set ("atk", 10.f); set ("rel", 120.f); set ("makeup", d.comp * 4.f);
    set ("deessF", 6500.f); set ("deess", d.deess); set ("deessThr", -28.f);
    set ("drive", d.warm); set ("satMix", d.warm);
    set ("presF", 3500.f); set ("pres", d.pres); set ("airF", 10000.f); set ("air", d.air);
    set ("dTime", 280.f); set ("dFb", 0.3f); set ("dMix", d.space * 0.3f);
    set ("rSize", 0.5f); set ("rDamp", 0.6f); set ("rMix", d.space * 0.3f);
    set ("out", d.out); set ("ceil", -1.f);
}

bool VocalMixAudioProcessor::isBusesLayoutSupported (const BusesLayout& l) const
{
    auto out = l.getMainOutputChannelSet();
    if (out != juce::AudioChannelSet::mono() && out != juce::AudioChannelSet::stereo()) return false;
    return out == l.getMainInputChannelSet();
}

void VocalMixAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    sr = sampleRate;
    juce::dsp::ProcessSpec spec { sampleRate, (juce::uint32) samplesPerBlock,
                                  (juce::uint32) juce::jmax (1, getTotalNumOutputChannels()) };
    hpf.prepare (spec); mud.prepare (spec); presence.prepare (spec); air.prepare (spec);
    comp.prepare (spec);
    limiter.prepare (spec); limiter.setRelease (80.f);
    delay.prepare (spec);
    delay.setMaximumDelayInSamples ((int) sampleRate + 1);
    delay.reset();
    reverb.setSampleRate (sampleRate);
    reverb.reset();
    for (auto& f : deHP) f.reset();
    deEnv = 0.f; deGain = 1.f;
    lastHpf = lastMudF = lastMud = lastPresF = lastPres = lastAirF = lastAir = lastDeF = lastDTime = lastCeil = -999.f;
}

void VocalMixAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;
    const int numCh = juce::jmin (buffer.getNumChannels(), 2);
    const int n = buffer.getNumSamples();
    for (int i = getTotalNumInputChannels(); i < getTotalNumOutputChannels(); ++i)
        buffer.clear (i, 0, n);

    auto get = [this] (const char* id) { return apvts.getRawParameterValue (id)->load(); };

    if (get ("bypass") > 0.5f)
    {
        outLevel = buffer.getMagnitude (0, n);
        return;
    }

    auto chg = [] (float a, float b, float e) { return std::abs (a - b) > e; };

    const float hpfHz = get ("hpf"), mudF = get ("mudF"), mudDb = get ("mud");
    const float presF = get ("presF"), presDb = get ("pres"), airF = get ("airF"), airDb = get ("air");
    const float deF = get ("deessF"), dTime = get ("dTime"), ceilDb = get ("ceil");

    if (chg (hpfHz, lastHpf, 0.5f))
    { *hpf.state = *Coeffs::makeHighPass (sr, hpfHz, 0.7071f); lastHpf = hpfHz; }
    if (chg (mudDb, lastMud, 0.05f) || chg (mudF, lastMudF, 1.f))
    { *mud.state = *Coeffs::makePeakFilter (sr, mudF, 1.0f, juce::Decibels::decibelsToGain (mudDb)); lastMud = mudDb; lastMudF = mudF; }
    if (chg (presDb, lastPres, 0.05f) || chg (presF, lastPresF, 1.f))
    { *presence.state = *Coeffs::makePeakFilter (sr, presF, 1.0f, juce::Decibels::decibelsToGain (presDb)); lastPres = presDb; lastPresF = presF; }
    if (chg (airDb, lastAir, 0.05f) || chg (airF, lastAirF, 1.f))
    { *air.state = *Coeffs::makeHighShelf (sr, airF, 0.7071f, juce::Decibels::decibelsToGain (airDb)); lastAir = airDb; lastAirF = airF; }
    if (chg (deF, lastDeF, 1.f))
    { for (auto& f : deHP) f.coefficients = Coeffs::makeHighPass (sr, deF, 0.7071f); lastDeF = deF; }
    if (chg (dTime, lastDTime, 0.5f))
    { delay.setDelay ((float) (sr * dTime * 0.001)); lastDTime = dTime; }
    if (chg (ceilDb, lastCeil, 0.05f))
    { limiter.setThreshold (ceilDb); lastCeil = ceilDb; }

    juce::dsp::AudioBlock<float> block (buffer);
    juce::dsp::ProcessContextReplacing<float> ctx (block);

    // 1) Cleanup EQ
    if (get ("cleanOn") > 0.5f) { hpf.process (ctx); mud.process (ctx); }

    // 2) Compressor
    if (get ("compOn") > 0.5f)
    {
        comp.setThreshold (get ("thr"));
        comp.setRatio (get ("ratio"));
        comp.setAttack (get ("atk"));
        comp.setRelease (get ("rel"));
        comp.process (ctx);
        buffer.applyGain (juce::Decibels::decibelsToGain (get ("makeup")));
    }

    // 3) De-esser
    const float deessAmt = get ("deess");
    if (get ("deessOn") > 0.5f && deessAmt > 0.001f)
    {
        const float thr = juce::Decibels::decibelsToGain (get ("deessThr"));
        const float rel = std::exp (-1.f / (0.005f * (float) sr));
        for (int s = 0; s < n; ++s)
        {
            float hp[2] { 0.f, 0.f };
            float mx = 0.f;
            for (int ch = 0; ch < numCh; ++ch)
            {
                hp[ch] = deHP[ch].processSample (buffer.getReadPointer (ch)[s]);
                mx = juce::jmax (mx, std::abs (hp[ch]));
            }
            deEnv = mx > deEnv ? mx : deEnv * rel;
            float g = 1.f;
            if (deEnv > thr) g = std::pow (thr / deEnv, 0.6f * deessAmt);
            deGain += (g - deGain) * (g < deGain ? 0.3f : 0.02f);
            for (int ch = 0; ch < numCh; ++ch)
            {
                auto* w = buffer.getWritePointer (ch);
                w[s] = w[s] - (1.f - deGain) * hp[ch];
            }
        }
    }

    // 4) Saturation
    const float satMix = get ("satMix");
    if (get ("satOn") > 0.5f && satMix > 0.001f)
    {
        const float drive = 1.f + get ("drive") * 3.f;
        for (int ch = 0; ch < numCh; ++ch)
        {
            auto* w = buffer.getWritePointer (ch);
            for (int s = 0; s < n; ++s)
            {
                const float wet = std::tanh (drive * w[s]) / drive;
                w[s] = w[s] * (1.f - satMix) + wet * satMix;
            }
        }
    }

    // 5) Colour EQ
    if (get ("colorOn") > 0.5f) { presence.process (ctx); air.process (ctx); }

    // 6) Space
    if (get ("spaceOn") > 0.5f)
    {
        const float dMix = get ("dMix"), fb = get ("dFb"), rMix = get ("rMix");
        if (dMix > 0.001f)
        {
            for (int ch = 0; ch < numCh; ++ch)
            {
                auto* w = buffer.getWritePointer (ch);
                for (int s = 0; s < n; ++s)
                {
                    const float d = delay.popSample (ch);
                    delay.pushSample (ch, w[s] + d * fb);
                    w[s] += d * dMix;
                }
            }
        }
        if (rMix > 0.001f)
        {
            juce::Reverb::Parameters rp;
            rp.roomSize = get ("rSize"); rp.damping = get ("rDamp"); rp.width = 1.f;
            rp.wetLevel = rMix; rp.dryLevel = 1.f; rp.freezeMode = 0.f;
            reverb.setParameters (rp);
            if (numCh >= 2) reverb.processStereo (buffer.getWritePointer (0), buffer.getWritePointer (1), n);
            else            reverb.processMono (buffer.getWritePointer (0), n);
        }
    }

    // 7) Output + limiter
    buffer.applyGain (juce::Decibels::decibelsToGain (get ("out")));
    limiter.process (ctx);

    float peak = 0.f;
    for (int ch = 0; ch < numCh; ++ch) peak = juce::jmax (peak, buffer.getMagnitude (ch, 0, n));
    outLevel = peak;
}

juce::AudioProcessorEditor* VocalMixAudioProcessor::createEditor()
{
    return new VocalMixAudioProcessorEditor (*this);
}

void VocalMixAudioProcessor::getStateInformation (juce::MemoryBlock& dest)
{
    auto state = apvts.copyState();
    std::unique_ptr<juce::XmlElement> xml (state.createXml());
    copyXmlToBinary (*xml, dest);
}

void VocalMixAudioProcessor::setStateInformation (const void* data, int size)
{
    std::unique_ptr<juce::XmlElement> xml (getXmlFromBinary (data, size));
    if (xml != nullptr && xml->hasTagName (apvts.state.getType()))
    {
        restoring = true;
        apvts.replaceState (juce::ValueTree::fromXml (*xml));
        restoring = false;
    }
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new VocalMixAudioProcessor();
}
