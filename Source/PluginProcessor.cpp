#include "PluginProcessor.h"
#include "PluginEditor.h"
VelvetAudioProcessor::VelvetAudioProcessor()
    : AudioProcessor(BusesProperties().withInput("Input",juce::AudioChannelSet::stereo()).withOutput("Output",juce::AudioChannelSet::stereo())),
      apvts(*this,nullptr,"Parameters",createParameterLayout()) {}
VelvetAudioProcessor::~VelvetAudioProcessor() {}
juce::AudioProcessorValueTreeState::ParameterLayout VelvetAudioProcessor::createParameterLayout() {
    juce::AudioProcessorValueTreeState::ParameterLayout layout;
    layout.add(std::make_unique<juce::AudioParameterFloat>("INPUT_GAIN","Input Gain",juce::NormalisableRange<float>(-24.0f,24.0f,0.01f),0.0f));
    layout.add(std::make_unique<juce::AudioParameterFloat>("OUTPUT_GAIN","Output Gain",juce::NormalisableRange<float>(-24.0f,24.0f,0.01f),0.0f));
    layout.add(std::make_unique<juce::AudioParameterFloat>("GAIN_GAIN_DB_BSHX","Gain Gain",juce::NormalisableRange<float>(-24.0f,24.0f,0.01f),0.0f));
    layout.add(std::make_unique<juce::AudioParameterFloat>("BITCRUSHER_BITS_QBXK","Bit Crush Bits",juce::NormalisableRange<float>(2.0f,16.0f,0.01f),8.0f));
    layout.add(std::make_unique<juce::AudioParameterFloat>("BITCRUSHER_RATEDIV_QBXK","Bit Crush Rate Div",juce::NormalisableRange<float>(1.0f,32.0f,0.01f),4.0f));
    layout.add(std::make_unique<juce::AudioParameterFloat>("BITCRUSHER_MIX_QBXK","Bit Crush Mix",juce::NormalisableRange<float>(0.0f,100.0f,0.01f),80.0f));
    layout.add(std::make_unique<juce::AudioParameterFloat>("STEREOWIDTH_WIDTH_GNEO","Width Width",juce::NormalisableRange<float>(0.0f,200.0f,0.01f),120.0f));
    layout.add(std::make_unique<juce::AudioParameterFloat>("SATURATION_DRIVE_U0L5","Saturation Drive",juce::NormalisableRange<float>(0.0f,100.0f,0.01f),40.0f));
    layout.add(std::make_unique<juce::AudioParameterFloat>("SATURATION_TONE_U0L5","Saturation Tone",juce::NormalisableRange<float>(200.0f,8000.0f,1.0f,0.5f),2000.0f));
    layout.add(std::make_unique<juce::AudioParameterFloat>("SATURATION_MIX_U0L5","Saturation Mix",juce::NormalisableRange<float>(0.0f,100.0f,0.01f),60.0f));
    layout.add(std::make_unique<juce::AudioParameterFloat>("SUPERMASSIVE_MIX_09JJ","Supermassive Mix",juce::NormalisableRange<float>(0.0f,100.0f,0.01f),50.0f));
    layout.add(std::make_unique<juce::AudioParameterFloat>("SUPERMASSIVE_WIDTH_09JJ","Supermassive Width",juce::NormalisableRange<float>(0.0f,100.0f,0.01f),70.0f));
    layout.add(std::make_unique<juce::AudioParameterFloat>("SUPERMASSIVE_PREDELAY_09JJ","Supermassive Pre-Delay",juce::NormalisableRange<float>(0.0f,100.0f,0.01f),20.0f));
    layout.add(std::make_unique<juce::AudioParameterFloat>("SUPERMASSIVE_WARP_09JJ","Supermassive Warp",juce::NormalisableRange<float>(0.0f,100.0f,0.01f),50.0f));
    layout.add(std::make_unique<juce::AudioParameterFloat>("SUPERMASSIVE_FEEDBACK_09JJ","Supermassive Feedback",juce::NormalisableRange<float>(0.0f,95.0f,0.01f),50.0f));
    layout.add(std::make_unique<juce::AudioParameterFloat>("SUPERMASSIVE_DENSITY_09JJ","Supermassive Density",juce::NormalisableRange<float>(0.0f,100.0f,0.01f),60.0f));
    layout.add(std::make_unique<juce::AudioParameterFloat>("SUPERMASSIVE_MODRATE_09JJ","Supermassive Mod Rate",juce::NormalisableRange<float>(0.1f,5.0f,1.0f,0.5f),0.5f));
    layout.add(std::make_unique<juce::AudioParameterFloat>("SUPERMASSIVE_MODDEPTH_09JJ","Supermassive Mod Depth",juce::NormalisableRange<float>(0.0f,100.0f,0.01f),30.0f));
    layout.add(std::make_unique<juce::AudioParameterFloat>("SUPERMASSIVE_EQHIGH_09JJ","Supermassive EQ High",juce::NormalisableRange<float>(-12.0f,12.0f,0.01f),0.0f));
    layout.add(std::make_unique<juce::AudioParameterFloat>("SUPERMASSIVE_EQLOW_09JJ","Supermassive EQ Low",juce::NormalisableRange<float>(-12.0f,12.0f,0.01f),0.0f));
    layout.add(std::make_unique<juce::AudioParameterFloat>("EQ_LOW_YQVU","EQ Low",juce::NormalisableRange<float>(-15.0f,15.0f,0.01f),0.0f));
    layout.add(std::make_unique<juce::AudioParameterFloat>("EQ_MID_FREQ_YQVU","EQ Mid Freq",juce::NormalisableRange<float>(200.0f,8000.0f,1.0f,0.5f),1000.0f));
    layout.add(std::make_unique<juce::AudioParameterFloat>("EQ_MID_GAIN_YQVU","EQ Mid Gain",juce::NormalisableRange<float>(-15.0f,15.0f,0.01f),0.0f));
    layout.add(std::make_unique<juce::AudioParameterFloat>("EQ_HIGH_YQVU","EQ High",juce::NormalisableRange<float>(-15.0f,15.0f,0.01f),0.0f));
    layout.add(std::make_unique<juce::AudioParameterFloat>("BASSBOOSTER_FREQ_UYEM","Bass Boost Freq",juce::NormalisableRange<float>(40.0f,400.0f,1.0f,0.5f),120.0f));
    layout.add(std::make_unique<juce::AudioParameterFloat>("BASSBOOSTER_GAIN_UYEM","Bass Boost Gain",juce::NormalisableRange<float>(0.0f,18.0f,0.01f),6.0f));
    layout.add(std::make_unique<juce::AudioParameterFloat>("BASSBOOSTER_DRIVE_UYEM","Bass Boost Drive",juce::NormalisableRange<float>(0.0f,100.0f,0.01f),20.0f));
    return layout;
}
void VelvetAudioProcessor::prepareToPlay(double sampleRate, int samplesPerBlock) {
    currentSampleRate = sampleRate;
    juce::dsp::ProcessSpec spec;
    spec.sampleRate=(uint32_t)sampleRate; spec.maximumBlockSize=(uint32_t)samplesPerBlock; spec.numChannels=(uint32_t)getTotalNumOutputChannels();
    inputGainDsp.prepare(spec); inputGainDsp.setGainDecibels(0.0f);
    outputGainDsp.prepare(spec); outputGainDsp.setGainDecibels(0.0f);
    gain_BSHX.prepare(spec); gain_BSHX.setGainDecibels(0.0f);
    // bitcrusher_QBXK no prepare
    // stereowidth_GNEO no prepare
    *satTone_U0L5.state=*juce::dsp::IIR::Coefficients<float>::makeHighShelf(spec.sampleRate,3000.0,0.707,1.0); satTone_U0L5.prepare(spec); satMix_U0L5.prepare(spec); satMix_U0L5.setWetMixProportion(0.6f);
    smPreDelay_09JJ.prepare(spec); smPreDelay_09JJ.setMaximumDelayInSamples((int)(spec.sampleRate*0.15)); smPreDelay_09JJ.setDelay((float)(20.0f/1000.0*spec.sampleRate));
    smMod_09JJ.prepare(spec); smMod_09JJ.setRate(0.5f); smMod_09JJ.setDepth(0.3f); smMod_09JJ.setCentreDelay(7.0f); smMod_09JJ.setMix(1.0f);
    { juce::dsp::Reverb::Parameters rp; rp.roomSize=0.5f; rp.damping=0.5f; rp.wetLevel=1.0f; rp.dryLevel=0.0f; rp.freezeMode=0.0f; smReverb_09JJ.setParameters(rp); smReverb_09JJ.prepare(spec); }
    smDens_09JJ.prepare(spec); smDens_09JJ.setRate(0.3f); smDens_09JJ.setDepth(0.3f); smDens_09JJ.setCentreDelay(7.0f); smDens_09JJ.setMix(1.0f);
    *smEqH_09JJ.state=*juce::dsp::IIR::Coefficients<float>::makeHighShelf(spec.sampleRate,8000.0,0.707,juce::Decibels::decibelsToGain(0.0f)); smEqH_09JJ.prepare(spec);
    *smEqL_09JJ.state=*juce::dsp::IIR::Coefficients<float>::makeLowShelf(spec.sampleRate,200.0,0.707,juce::Decibels::decibelsToGain(0.0f)); smEqL_09JJ.prepare(spec);
    smWet_09JJ.prepare(spec); smWet_09JJ.setWetMixProportion(0.5f);
    *eqLo_YQVU.state=*juce::dsp::IIR::Coefficients<float>::makeLowShelf(spec.sampleRate,200.0,0.707,juce::Decibels::decibelsToGain(0.0f)); eqLo_YQVU.prepare(spec);
    *eqMid_YQVU.state=*juce::dsp::IIR::Coefficients<float>::makePeakFilter(spec.sampleRate,1000.0f,1.0f,juce::Decibels::decibelsToGain(0.0f)); eqMid_YQVU.prepare(spec);
    *eqHi_YQVU.state=*juce::dsp::IIR::Coefficients<float>::makeHighShelf(spec.sampleRate,8000.0,0.707,juce::Decibels::decibelsToGain(0.0f)); eqHi_YQVU.prepare(spec);
    *bbShelf_UYEM.state=*juce::dsp::IIR::Coefficients<float>::makeLowShelf(spec.sampleRate,120.0f,0.707,juce::Decibels::decibelsToGain(6.0f)); bbShelf_UYEM.prepare(spec);
}
void VelvetAudioProcessor::releaseResources() {}
bool VelvetAudioProcessor::isBusesLayoutSupported(const BusesLayout& l) const {
    return l.getMainOutputChannelSet()==juce::AudioChannelSet::stereo()&&l.getMainInputChannelSet()==juce::AudioChannelSet::stereo();
}
void VelvetAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&) {
    juce::ScopedNoDenormals noDenormals;
    juce::dsp::AudioBlock<float> block(buffer);
    juce::dsp::ProcessContextReplacing<float> context(block);
    inputGainDsp.setGainDecibels(*apvts.getRawParameterValue("INPUT_GAIN")); inputGainDsp.process(context);
    gain_BSHX.setGainDecibels(*apvts.getRawParameterValue("GAIN_GAIN_DB_BSHX")); gain_BSHX.process(context);
    { float bcBits=juce::jmax(1.0f,(float)*apvts.getRawParameterValue("BITCRUSHER_BITS_QBXK")); float bcLvl=std::pow(2.0f,bcBits)-1.0f; if(bcLvl<1.0f)bcLvl=1.0f; for(int ch=0;ch<buffer.getNumChannels();++ch){auto*d=buffer.getWritePointer(ch);for(int i=0;i<buffer.getNumSamples();++i){d[i]=std::round(d[i]*bcLvl)/bcLvl;}} }
    { float swW=*apvts.getRawParameterValue("STEREOWIDTH_WIDTH_GNEO")/100.0f; if(block.getNumChannels()>=2){for(int i=0;i<(int)block.getNumSamples();++i){float swL=block.getSample(0,i),swR=block.getSample(1,i),swMid=(swL+swR)*.5f,swSide=(swL-swR)*.5f*swW;block.setSample(0,i,swMid+swSide);block.setSample(1,i,swMid-swSide);}} }
    { float stDrv=*apvts.getRawParameterValue("SATURATION_DRIVE_U0L5")/100.0f*4.0f+1.0f; float stMix=*apvts.getRawParameterValue("SATURATION_MIX_U0L5")/100.0f; float stTG=juce::Decibels::decibelsToGain((*apvts.getRawParameterValue("SATURATION_TONE_U0L5")-50.0f)/5.0f); *satTone_U0L5.state=*juce::dsp::IIR::Coefficients<float>::makeHighShelf(currentSampleRate,3000.0,0.707,stTG); satTone_U0L5.process(context); satMix_U0L5.pushDrySamples(block); for(int ch=0;ch<buffer.getNumChannels();++ch){auto*d=buffer.getWritePointer(ch);for(int i=0;i<buffer.getNumSamples();++i){d[i]=std::tanh(d[i]*stDrv)/stDrv;}} satMix_U0L5.setWetMixProportion(stMix); satMix_U0L5.mixWetSamples(block); }
    { smWet_09JJ.pushDrySamples(block); smPreDelay_09JJ.setDelay(juce::jmax(0.0f,(float)(*apvts.getRawParameterValue("SUPERMASSIVE_PREDELAY_09JJ")*currentSampleRate/1000.0))); smPreDelay_09JJ.process(context); smMod_09JJ.setRate(*apvts.getRawParameterValue("SUPERMASSIVE_MODRATE_09JJ")); smMod_09JJ.setDepth(*apvts.getRawParameterValue("SUPERMASSIVE_MODDEPTH_09JJ")/100.0f); smMod_09JJ.process(context); { juce::dsp::Reverb::Parameters rp; rp.roomSize=*apvts.getRawParameterValue("SUPERMASSIVE_FEEDBACK_09JJ")/100.0f; rp.damping=1.0f-(*apvts.getRawParameterValue("SUPERMASSIVE_WARP_09JJ")/100.0f); rp.wetLevel=1.0f; rp.dryLevel=0.0f; rp.freezeMode=0.0f; smReverb_09JJ.setParameters(rp); } smReverb_09JJ.process(context); smDens_09JJ.setMix(*apvts.getRawParameterValue("SUPERMASSIVE_DENSITY_09JJ")/100.0f); smDens_09JJ.process(context); *smEqH_09JJ.state=*juce::dsp::IIR::Coefficients<float>::makeHighShelf(currentSampleRate,8000.0f,0.707f,juce::Decibels::decibelsToGain((float)*apvts.getRawParameterValue("SUPERMASSIVE_EQHIGH_09JJ"))); smEqH_09JJ.process(context); *smEqL_09JJ.state=*juce::dsp::IIR::Coefficients<float>::makeLowShelf(currentSampleRate,200.0f,0.707f,juce::Decibels::decibelsToGain((float)*apvts.getRawParameterValue("SUPERMASSIVE_EQLOW_09JJ"))); smEqL_09JJ.process(context); float smW=*apvts.getRawParameterValue("SUPERMASSIVE_WIDTH_09JJ")/100.0f; if(block.getNumChannels()>=2){for(int i=0;i<(int)block.getNumSamples();++i){float smL=block.getSample(0,i),smR=block.getSample(1,i),smMid=(smL+smR)*.5f,smSide=(smL-smR)*.5f*smW;block.setSample(0,i,smMid+smSide);block.setSample(1,i,smMid-smSide);}} smWet_09JJ.setWetMixProportion(*apvts.getRawParameterValue("SUPERMASSIVE_MIX_09JJ")/100.0f); smWet_09JJ.mixWetSamples(block); }
    *eqLo_YQVU.state=*juce::dsp::IIR::Coefficients<float>::makeLowShelf(currentSampleRate,200.0,0.707,juce::Decibels::decibelsToGain((float)*apvts.getRawParameterValue("EQ_LOW_YQVU"))); *eqMid_YQVU.state=*juce::dsp::IIR::Coefficients<float>::makePeakFilter(currentSampleRate,(float)*apvts.getRawParameterValue("EQ_MID_FREQ_YQVU"),1.0f,juce::Decibels::decibelsToGain((float)*apvts.getRawParameterValue("EQ_MID_GAIN_YQVU"))); *eqHi_YQVU.state=*juce::dsp::IIR::Coefficients<float>::makeHighShelf(currentSampleRate,8000.0,0.707,juce::Decibels::decibelsToGain((float)*apvts.getRawParameterValue("EQ_HIGH_YQVU"))); eqLo_YQVU.process(context); eqMid_YQVU.process(context); eqHi_YQVU.process(context);
    { *bbShelf_UYEM.state=*juce::dsp::IIR::Coefficients<float>::makeLowShelf(currentSampleRate,juce::jmax(20.0f,(float)*apvts.getRawParameterValue("BASSBOOSTER_FREQ_UYEM")),0.707f,juce::Decibels::decibelsToGain((float)*apvts.getRawParameterValue("BASSBOOSTER_GAIN_UYEM"))); bbShelf_UYEM.process(context); float bbDrv=*apvts.getRawParameterValue("BASSBOOSTER_DRIVE_UYEM")/100.0f*3.0f; if(bbDrv>0.01f){float bbS=1.0f+bbDrv; for(int ch=0;ch<buffer.getNumChannels();++ch){auto*d=buffer.getWritePointer(ch);for(int i=0;i<buffer.getNumSamples();++i){d[i]=std::tanh(d[i]*bbS)/bbS;}}} }
    outputGainDsp.setGainDecibels(*apvts.getRawParameterValue("OUTPUT_GAIN")); outputGainDsp.process(context);
}
void VelvetAudioProcessor::getStateInformation(juce::MemoryBlock& d) {
    auto s=apvts.copyState(); std::unique_ptr<juce::XmlElement> xml(s.createXml()); copyXmlToBinary(*xml,d);
}
void VelvetAudioProcessor::setStateInformation(const void* d,int sz) {
    std::unique_ptr<juce::XmlElement> xml(getXmlFromBinary(d,sz));
    if(xml&&xml->hasTagName(apvts.state.getType())) apvts.replaceState(juce::ValueTree::fromXml(*xml));
}
juce::AudioProcessorEditor* VelvetAudioProcessor::createEditor() { return new VelvetAudioProcessorEditor(*this); }
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new VelvetAudioProcessor(); }
