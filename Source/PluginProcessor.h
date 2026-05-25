#pragma once
#include <JuceHeader.h>
class VelvetAudioProcessor : public juce::AudioProcessor {
public:
    VelvetAudioProcessor();
    ~VelvetAudioProcessor() override;
    void prepareToPlay(double, int) override;
    void releaseResources() override;
    bool isBusesLayoutSupported(const BusesLayout&) const override;
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }
    const juce::String getName() const override { return "Velvet"; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    double getTailLengthSeconds() const override { return 2.0; }
    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram(int) override {}
    const juce::String getProgramName(int) override { return {}; }
    void changeProgramName(int, const juce::String&) override {}
    void getStateInformation(juce::MemoryBlock&) override;
    void setStateInformation(const void*, int) override;
    juce::AudioProcessorValueTreeState apvts;
private:
    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();
    double currentSampleRate = 44100.0;
    juce::dsp::Gain<float> gain_BSHX;
    // bitcrusher_QBXK inline
    // stereowidth_GNEO inline
    juce::dsp::ProcessorDuplicator<juce::dsp::IIR::Filter<float>,juce::dsp::IIR::Coefficients<float>> satTone_U0L5;
    juce::dsp::DryWetMixer<float> satMix_U0L5;
    juce::dsp::DelayLine<float,juce::dsp::DelayLineInterpolationTypes::Lagrange3rd> smPreDelay_09JJ { 96000 };
    juce::dsp::Chorus<float> smMod_09JJ,smDens_09JJ;
    juce::dsp::Reverb smReverb_09JJ;
    juce::dsp::ProcessorDuplicator<juce::dsp::IIR::Filter<float>,juce::dsp::IIR::Coefficients<float>> smEqH_09JJ,smEqL_09JJ;
    juce::dsp::DryWetMixer<float> smWet_09JJ;
    juce::dsp::ProcessorDuplicator<juce::dsp::IIR::Filter<float>,juce::dsp::IIR::Coefficients<float>> eqLo_YQVU,eqMid_YQVU,eqHi_YQVU;
    juce::dsp::ProcessorDuplicator<juce::dsp::IIR::Filter<float>,juce::dsp::IIR::Coefficients<float>> bbShelf_UYEM;
    juce::dsp::Gain<float> inputGainDsp, outputGainDsp;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(VelvetAudioProcessor)
};
