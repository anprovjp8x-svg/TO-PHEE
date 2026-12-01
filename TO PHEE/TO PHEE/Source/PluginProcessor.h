#pragma once
#include <JuceHeader.h>
#include <array>

struct PresetData { const char* name; float hpf, mud, comp, deess, warm, pres, air, space, out; };

inline const std::array<PresetData, 37> kPresets {{
    { "Rap Nam",          80.f, -3.f, 0.60f, 0.40f, 0.30f,  2.f,  1.5f, 0.20f,  0.f },
    { "Rap Sang / Nu",   110.f, -2.f, 0.50f, 0.65f, 0.25f,  0.5f, 1.0f, 0.30f,  0.f },
    { "R&B / Ballad",     80.f, -2.f, 0.40f, 0.35f, 0.35f,  1.f,  2.0f, 0.50f,  0.f },
    { "Trap",            100.f, -2.f, 0.75f, 0.55f, 0.30f,  2.f,  2.0f, 0.35f,  0.f },
    { "Boom Bap Lo-fi",   70.f, -2.f, 0.60f, 0.20f, 0.60f,  1.f, -2.0f, 0.20f,  0.f },
    { "Ad-libs / Backing",200.f,-1.f, 0.80f, 0.45f, 0.30f, -2.f, -1.0f, 0.60f, -3.f },
    { "Neutral",          20.f,  0.f, 0.00f, 0.00f, 0.00f,  0.f,  0.0f, 0.00f,  0.f },
    { "Biggie - Warm Deep", 70.f, -2.0f, 0.55f, 0.30f, 0.50f, 1.0f, -1.0f, 0.15f, 0.0f },
    { "Lil Wayne - Gritty Rasp", 90.f, -2.0f, 0.75f, 0.35f, 0.55f, 2.5f, 0.0f, 0.25f, 0.0f },
    { "Drake - Smooth Modern", 90.f, -2.5f, 0.60f, 0.50f, 0.25f, 1.5f, 2.0f, 0.30f, 0.0f },
    { "Snoop - Silky Laid-back", 80.f, -2.0f, 0.45f, 0.40f, 0.35f, 1.0f, 1.5f, 0.30f, 0.0f },
    { "Nicki - Bright Punchy", 110.f, -2.0f, 0.70f, 0.60f, 0.25f, 2.0f, 2.5f, 0.25f, 0.0f },
    { "Kanye - Raw Saturated", 90.f, -2.0f, 0.60f, 0.35f, 0.50f, 2.0f, 0.5f, 0.20f, 0.0f },
    { "Andre 3000 - Natural Airy", 80.f, -2.0f, 0.35f, 0.35f, 0.30f, 1.0f, 2.0f, 0.35f, 0.0f },
    { "Rakim - Calm Dry", 85.f, -2.0f, 0.50f, 0.30f, 0.30f, 1.5f, 0.0f, 0.10f, 0.0f },
    { "50 Cent - Close Murmur", 90.f, -3.0f, 0.70f, 0.30f, 0.35f, 0.5f, -0.5f, 0.15f, 0.0f },
    { "J. Cole - Warm Honest", 80.f, -2.0f, 0.50f, 0.40f, 0.30f, 1.0f, 1.0f, 0.20f, 0.0f },
    { "Ice Cube - Aggressive Dry", 90.f, -2.5f, 0.70f, 0.30f, 0.50f, 2.5f, 0.0f, 0.10f, 0.0f },
    { "Travis - Dark Wide", 110.f, -3.0f, 0.80f, 0.50f, 0.50f, 0.0f, 1.0f, 0.65f, -1.0f },
    { "Future - Dense Dark", 110.f, -3.0f, 0.85f, 0.50f, 0.60f, -0.5f, 0.5f, 0.45f, -1.0f },
    { "Young Thug - Bright Wide", 110.f, -2.0f, 0.60f, 0.60f, 0.35f, 2.0f, 3.0f, 0.40f, 0.0f },
    { "Tyler - Lo-fi Crunch", 100.f, -2.0f, 0.65f, 0.25f, 0.70f, 1.5f, -2.0f, 0.20f, 0.0f },
    { "ASAP Rocky - Hazy Moody", 100.f, -3.0f, 0.70f, 0.40f, 0.40f, 0.0f, 0.5f, 0.55f, 0.0f },
    { "Carti - Thin Bright Loud", 150.f, -2.0f, 0.85f, 0.60f, 0.50f, 2.5f, 3.0f, 0.45f, -1.0f },
    { "21 Savage - Deadpan Dry", 100.f, -3.0f, 0.75f, 0.35f, 0.40f, 0.5f, -1.0f, 0.10f, 0.0f },
    { "Pusha T - Crisp Sharp", 100.f, -2.5f, 0.75f, 0.50f, 0.35f, 3.0f, 1.0f, 0.10f, 0.0f },
    { "DMX - Raw Growl", 80.f, -2.5f, 0.80f, 0.20f, 0.65f, 2.5f, -1.0f, 0.10f, 0.0f },
    { "Ghostface - Raw Dusty", 90.f, -2.0f, 0.65f, 0.20f, 0.60f, 2.0f, -1.5f, 0.15f, 0.0f },
    { "Missy - Bright Playful", 110.f, -2.0f, 0.70f, 0.50f, 0.30f, 2.0f, 2.5f, 0.30f, 0.0f },
    { "Lil Baby - Clean Polished", 100.f, -2.5f, 0.70f, 0.55f, 0.30f, 1.5f, 1.5f, 0.30f, 0.0f },
    { "Chief Keef - Dark Crunchy", 110.f, -3.0f, 0.85f, 0.30f, 0.75f, 1.0f, -2.0f, 0.25f, -1.0f },
    { "Rick Ross - Big Deep", 70.f, -2.0f, 0.60f, 0.30f, 0.45f, 0.5f, 1.0f, 0.35f, 0.0f },
    { "Drill - Cold and Dry", 120.f, -3.0f, 0.80f, 0.40f, 0.35f, 1.5f, -0.5f, 0.15f, 0.0f },
    { "Melodic - Wide Dream", 100.f, -2.0f, 0.55f, 0.45f, 0.30f, 0.5f, 2.5f, 0.70f, -1.0f },
    { "Old School - Dusty", 90.f, -2.0f, 0.55f, 0.25f, 0.55f, 1.0f, -2.0f, 0.15f, 0.0f },
    { "Radio - Bright Pop-Rap", 100.f, -2.0f, 0.65f, 0.55f, 0.30f, 2.0f, 3.0f, 0.30f, 0.0f },
    { "Intimate - Whisper", 90.f, -2.0f, 0.50f, 0.60f, 0.20f, 0.0f, 2.5f, 0.25f, 0.0f }
}};

class VocalMixAudioProcessor : public juce::AudioProcessor,
                               private juce::AudioProcessorValueTreeState::Listener,
                               private juce::AsyncUpdater
{
public:
    VocalMixAudioProcessor();
    ~VocalMixAudioProcessor() override;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override {}
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return "Vocal Mix"; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 2.0; }

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram (int) override {}
    const juce::String getProgramName (int) override { return {}; }
    void changeProgramName (int, const juce::String&) override {}

    void getStateInformation (juce::MemoryBlock&) override;
    void setStateInformation (const void*, int) override;

    juce::AudioProcessorValueTreeState apvts;
    std::atomic<float> outLevel { 0.f };

private:
    static juce::AudioProcessorValueTreeState::ParameterLayout createLayout();
    void parameterChanged (const juce::String& id, float) override;
    void handleAsyncUpdate() override;
    void applyPreset (int index);

    using Filter = juce::dsp::IIR::Filter<float>;
    using Coeffs = juce::dsp::IIR::Coefficients<float>;
    using Duplicator = juce::dsp::ProcessorDuplicator<Filter, Coeffs>;

    Duplicator hpf, mud, presence, air;
    juce::dsp::Compressor<float> comp;
    juce::dsp::Limiter<float> limiter;
    juce::dsp::DelayLine<float, juce::dsp::DelayLineInterpolationTypes::Linear> delay;
    juce::Reverb reverb;
    Filter deHP[2];
    float deEnv = 0.f, deGain = 1.f;
    double sr = 44100.0;
    float lastHpf = -999.f, lastMudF = -999.f, lastMud = -999.f, lastPresF = -999.f, lastPres = -999.f,
          lastAirF = -999.f, lastAir = -999.f, lastDeF = -999.f, lastDTime = -999.f, lastCeil = -999.f;
    std::atomic<bool> restoring { false };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (VocalMixAudioProcessor)
};
