#include "PluginProcessor.h"
#include "PluginEditor.h"
#ifndef M_PI
#  define M_PI (3.14159265358979323846)
#endif
#ifndef M_PI_2
#  define M_PI_2 (1.57079632679489661923)
#endif

//==============================================================================
PluginProcessor::PluginProcessor():AudioProcessor (
                    BusesProperties()
                     #if ! JucePlugin_IsMidiEffect
                      #if ! JucePlugin_IsSynth
                       .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                      #endif
                       .withOutput ("Output", juce::AudioChannelSet::stereo(), true)
                     #endif
){
    for (int x = 0; x < bezier_total; x++) bezier[x] = 0.0;
    //Control Smoothing
    bezier[bezierThresh] = bezier[bezierThresh_A] = bezier[bezierThresh_B] = bezier[bezierThresh_C] = 2.0;
    bezier[bezierHighF] = bezier[bezierHighF_A] = bezier[bezierHighF_B] = bezier[bezierHighF_C] = 0.75;
    bezier[bezierHighQ] = bezier[bezierHighQ_A] = bezier[bezierHighQ_B] = bezier[bezierHighQ_C] = 0.25;
    bezier[bezierMidF] = bezier[bezierMidF_A] = bezier[bezierMidF_B] = bezier[bezierMidF_C] = 0.025;
    bezier[bezierMidQ] = bezier[bezierMidQ_A] = bezier[bezierMidQ_B] = bezier[bezierMidQ_C] = 0.25;
    bezier[bezierLowF] = bezier[bezierLowF_A] = bezier[bezierLowF_B] = bezier[bezierLowF_C] = 0.00005;
    bezier[bezierLowQ] = bezier[bezierLowQ_A] = bezier[bezierLowQ_B] = bezier[bezierLowQ_C] = 0.25;
    bezier[bezierMbpPad] = bezier[bezierMbpPad_A] = bezier[bezierMbpPad_B] = bezier[bezierMbpPad_C] = 1.0;
    //Parameters that might be trouble if starting up at 0.0
    
    rbSampleL = rbSampleR = 0.0;
    
    for (int x = 0; x < bez_total; x++) bezComp[x] = 0.0;
    //Dynamics4
    
    for(int x = 0; x < mbp_total; x++) mbp[x] = 0.0;
    
    for (int x = 0; x < bip_total; x++) bip[x] = 0.0;
    bip_delta = 0.0;
    
    fpdL = 1.0; while (fpdL < 16386) fpdL = (uint32_t)(rand()*UINT32_MAX);
    fpdR = 1.0; while (fpdR < 16386) fpdR = (uint32_t)(rand()*UINT32_MAX);
    //this is reset: values being initialized only once. Startup values, whatever they are.

    // (internal ID, how it's shown in DAW generic view, {min, max}, default)
    addParameter(params[KNOBMDE] = new juce::AudioParameterFloat("channelbuss", "Channel | Buss", {0.0f, 1.0f}, 0.0f)); params[KNOBMDE]->addListener(this);
    addParameter(params[KNOBSMO] = new juce::AudioParameterFloat("smooth", "Smooth", {0.0f, 1.0f}, 0.5f));         params[KNOBSMO]->addListener(this);
    addParameter(params[KNOBHIP] = new juce::AudioParameterFloat("highpass", "Highpass", {0.0f, 1.0f}, 0.0f));     params[KNOBHIP]->addListener(this);
    addParameter(params[KNOBMOR] = new juce::AudioParameterFloat("drive", "Drive", {0.0f, 1.0f}, 0.1f));           params[KNOBMOR]->addListener(this);
    addParameter(params[KNOBRAT] = new juce::AudioParameterFloat("comp", "Comp", {0.0f, 1.0f}, 0.0f));             params[KNOBRAT]->addListener(this);
    addParameter(params[KNOBATK] = new juce::AudioParameterFloat("attack", "Attack", {0.0f, 1.0f}, 0.384f));       params[KNOBATK]->addListener(this);
    addParameter(params[KNOBRLS] = new juce::AudioParameterFloat("release", "Release", {0.0f, 1.0f}, 0.618f));     params[KNOBRLS]->addListener(this);
    addParameter(params[KNOBHIG] = new juce::AudioParameterFloat("high", "High", {0.0f, 1.0f}, 0.0f));             params[KNOBHIG]->addListener(this);
    addParameter(params[KNOBHIF] = new juce::AudioParameterFloat("highf", "HighF", {0.0f, 1.0f}, 0.5f));           params[KNOBHIF]->addListener(this);
    addParameter(params[KNOBHIQ] = new juce::AudioParameterFloat("highq", "HighQ", {0.0f, 1.0f}, 1.0f));           params[KNOBHIQ]->addListener(this);
    addParameter(params[KNOBHMG] = new juce::AudioParameterFloat("mid", "Mid", {0.0f, 1.0f}, 0.0f));               params[KNOBHMG]->addListener(this);
    addParameter(params[KNOBHMF] = new juce::AudioParameterFloat("midf", "MidF", {0.0f, 1.0f}, 0.5f));             params[KNOBHMF]->addListener(this);
    addParameter(params[KNOBHMQ] = new juce::AudioParameterFloat("midq", "MidQ", {0.0f, 1.0f}, 1.0f));             params[KNOBHMQ]->addListener(this);
    addParameter(params[KNOBLSG] = new juce::AudioParameterFloat("low", "Low", {0.0f, 1.0f}, 0.0f));               params[KNOBLSG]->addListener(this);
    addParameter(params[KNOBLSF] = new juce::AudioParameterFloat("lowf", "LowF", {0.0f, 1.0f}, 0.5f));             params[KNOBLSF]->addListener(this);
    addParameter(params[KNOBLSQ] = new juce::AudioParameterFloat("lowq", "LowQ", {0.0f, 1.0f}, 1.0f));             params[KNOBLSQ]->addListener(this);
    addParameter(params[KNOBPAN] = new juce::AudioParameterFloat("pan", "Pan", {0.0f, 1.0f}, 0.5f));               params[KNOBPAN]->addListener(this);
    addParameter(params[KNOBFAD] = new juce::AudioParameterFloat("fader", "Fader", {0.0f, 1.0f}, 1.0f));           params[KNOBFAD]->addListener(this);
}

PluginProcessor::~PluginProcessor() {}
void PluginProcessor::parameterValueChanged(int parameterIndex, float newValue) {}
void PluginProcessor::parameterGestureChanged(int parameterIndex, bool starting) {}
const juce::String PluginProcessor::getName() const {return JucePlugin_Name;}
bool PluginProcessor::acceptsMidi() const
{
   #if JucePlugin_WantsMidiInput
    return true;
   #else
    return false;
   #endif
}
bool PluginProcessor::supportsDoublePrecisionProcessing() const
{
   #if JucePlugin_SupportsDoublePrecisionProcessing
    return true;
   #else
    return true;
    //note: I don't know whether that config option is set, so I'm hardcoding it
    //knowing I have enabled such support: keeping the boilerplate stuff tho
    //in case I can sort out where it's enabled as a flag
   #endif
}
bool PluginProcessor::producesMidi() const
{
   #if JucePlugin_ProducesMidiOutput
    return true;
   #else
    return false;
   #endif
}
bool PluginProcessor::isMidiEffect() const
{
   #if JucePlugin_IsMidiEffect
    return true;
   #else
    return false;
   #endif
}
double PluginProcessor::getTailLengthSeconds() const {return 0.0;}
int PluginProcessor::getNumPrograms() {return 1;}
int PluginProcessor::getCurrentProgram() {return 0;}
void PluginProcessor::setCurrentProgram (int index) {juce::ignoreUnused (index);}
const juce::String PluginProcessor::getProgramName (int index)
{
    juce::ignoreUnused (index);
    // Steinberg's VST3 validator fails plugins whose single default program has no name
    return "Default";
}
void PluginProcessor::changeProgramName (int index, const juce::String& newName) {juce::ignoreUnused (index, newName);}

//==============================================================================
void PluginProcessor::prepareToPlay (double sampleRate, int samplesPerBlock) {juce::ignoreUnused (sampleRate, samplesPerBlock);}
void PluginProcessor::releaseResources() {}
bool PluginProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
  #if JucePlugin_IsMidiEffect
    juce::ignoreUnused (layouts);
    return true;
  #else
    // This is the place where you check if the layout is supported.
    // In this metering code we only support stereo.
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;

    // This checks if the input layout matches the output layout
   #if ! JucePlugin_IsSynth
    if (layouts.getMainOutputChannelSet() != layouts.getMainInputChannelSet())
        return false;
   #endif

    return true;
  #endif
}

//==============================================================================

bool PluginProcessor::hasEditor() const
{
    return true; // (change this to false if you choose to not supply an editor)
}

juce::AudioProcessorEditor* PluginProcessor::createEditor()
{
    return new PluginEditor (*this);
}

//==============================================================================
void PluginProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    // You should use this method to store your parameters in the memory block.
    // You could do that either as raw data, or use the XML or ValueTree classes
    // as intermediaries to make it easy to save and load complex data.
    std::unique_ptr<juce::XmlElement> xml(new juce::XmlElement("consoler"));
    xml->setAttribute("streamingVersion", (int)8524);

    for (unsigned long i = 0; i < n_params; ++i)
    {
        juce::String nm = juce::String("awcr_") + std::to_string(i);
        float val = 0.0f; if (i < n_params) val = *(params[i]);
        xml->setAttribute(nm, val);
    }
    if (pluginWidth < 8 || pluginWidth > 16386) pluginWidth = 560;
    xml->setAttribute(juce::String("awcr_width"), pluginWidth);
    if (pluginHeight < 8 || pluginHeight > 16386) pluginHeight = 350;
    xml->setAttribute(juce::String("awcr_height"), pluginHeight);
    copyXmlToBinary(*xml, destData);
}

void PluginProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    // You should use this method to restore your parameters from this memory block,
    // whose contents will have been created by the getStateInformation() call.
    std::unique_ptr<juce::XmlElement> xmlState(getXmlFromBinary(data, sizeInBytes));

    if (xmlState.get() != nullptr)
    {
        if (xmlState->hasTagName("consoler"))
        {
            for (unsigned long i = 0; i < n_params; ++i)
            {
                juce::String nm = juce::String("awcr_") + std::to_string(i);
                auto f = xmlState->getDoubleAttribute(nm);
                params[i]->setValueNotifyingHost((float)f);
            }
            auto w = xmlState->getIntAttribute(juce::String("awcr_width"));
            if (w < 8 || w > 16386) w = 560;
            auto h = xmlState->getIntAttribute(juce::String("awcr_height"));
            if (h < 8 || h > 16386) h = 350;
            updatePluginSize(w, h);
        }
        updateHostDisplay();
    }
    //These functions are adapted (simplified) from baconpaul's airwin2rack and all thanks to getting
    //it working shall go there, though sudara or anyone could've spotted that I hadn't done these.
    //baconpaul pointed me to the working versions in airwin2rack, that I needed to see.
}

void PluginProcessor::updateTrackProperties(const TrackProperties& properties)
{
    trackProperties = properties;
    // call the version in the editor to update there
    if (auto* editor = dynamic_cast<PluginEditor*> (getActiveEditor()))
        editor->updateTrackProperties();
}

void PluginProcessor::updatePluginSize(int w, int h)
{
    pluginWidth = w;
    pluginHeight = h;
    // call the version in the editor to update there
    if (auto* editor = dynamic_cast<PluginEditor*> (getActiveEditor()))
        editor->updatePluginSize();
}


//==============================================================================
// This creates new instances of the plugin..
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new PluginProcessor();
}


void PluginProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    juce::ignoreUnused (midiMessages);
    juce::ScopedNoDenormals noDenormals;
    auto totalNumInputChannels  = getTotalNumInputChannels();
    auto totalNumOutputChannels = getTotalNumOutputChannels();
    // In case we have more outputs than inputs, this code clears any output
    // channels that didn't contain input data, (because these aren't
    // guaranteed to be empty - they may contain garbage).
    // This is here to avoid people getting screaming feedback
    // when they first compile a plugin, but obviously you don't need to keep
    // this code if your algorithm always overwrites all the output channels.
    
    for (auto i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear (i, 0, buffer.getNumSamples());
    
    if (!(getBus(false, 0)->isEnabled() && getBus(true, 0)->isEnabled())) return;
    auto mainOutput = getBusBuffer(buffer, false, 0); //if we have audio busses at all,
    auto mainInput = getBusBuffer(buffer, true, 0); //they're now mainOutput and mainInput.
    
    UIToAudioMessage uim;
    while (uiToAudio.pop(uim)) {
        switch (uim.what) {
        case UIToAudioMessage::NEW_VALUE: params[uim.which]->setValueNotifyingHost(params[uim.which]->convertTo0to1(uim.newValue)); break;
        case UIToAudioMessage::BEGIN_EDIT: params[uim.which]->beginChangeGesture(); break;
        case UIToAudioMessage::END_EDIT: params[uim.which]->endChangeGesture(); break;
        }
    } //Handle inbound messages from the UI thread
    
    double highestSample = 0.0;
    for (int i = 0; i < buffer.getNumSamples(); ++i) {
        auto prescanL = mainInput.getReadPointer(0, i); //in isBussesLayoutSupported, we have already
        auto prescanR = mainInput.getReadPointer(1, i); //specified that we can only be stereo and never mono
        if (highestSample < fabs(*prescanL)) highestSample = fabs(*prescanL);
        if (highestSample < fabs(*prescanR)) highestSample = fabs(*prescanR);
    } //this is the prescan for Dynamics4
 
    double overallscale = 1.0;
    overallscale /= 48000.0;
    overallscale *= getSampleRate();
    bool oversample = (overallscale < 1.2);
    double bezierRez = fmax(pow((1.0-params[KNOBSMO]->get())*0.25,3.0)/overallscale,0.00001);
    int stepped = 999999; if (bezierRez > 0.000001) stepped = (int)(1.0/bezierRez); bezierRez = 0.99999999/stepped;
    const double bezierTrim = 1.0-(bezierRez*((double)stepped/(stepped+1.0)));
    //manages the overall Bezier control smoothing system plugin-wide
    
    double bezRez = fmax(pow((1.0-params[KNOBATK]->get())*0.4,4.0)/overallscale,0.0001);
    bezRez /= (2.0/pow(overallscale,0.5-((overallscale-1.0)*0.0375)));
    stepped = 999999; if (bezRez > 0.000001) stepped = (int)(1.0/bezRez);
    bezRez = 0.99999999 / stepped;
    const double bezTrim = 1.0-(bezRez*((double)stepped/(stepped+1.0)));
    double sloRez = fmax(pow((1.0-params[KNOBRLS]->get())*0.4,4.0)/overallscale,0.00001);
    sloRez /= (2.0/pow(overallscale,0.5-((overallscale-1.0)*0.0375)));
    double pluginMode = params[KNOBMDE]->get();
    //Dynamics4 stepped elements
    
    for (int i = 0; i < buffer.getNumSamples(); ++i)
    {
        auto outL = mainOutput.getWritePointer(0, i);
        auto outR = mainOutput.getWritePointer(1, i);
        auto inL = mainInput.getReadPointer(0, i); //in isBussesLayoutSupported, we have already
        auto inR = mainInput.getReadPointer(1, i); //specified that we can only be stereo and never mono
        double inputSampleL = *inL;
        double inputSampleR = *inR;
        if (fabs(inputSampleL)<1.18e-23) inputSampleL = fpdL * 1.18e-17;
        if (fabs(inputSampleR)<1.18e-23) inputSampleR = fpdR * 1.18e-17;
        
        if (pluginMode > 0.5) {
            double dryL = inputSampleL;
            if (inputSampleL > 1.0) inputSampleL = 1.0;
            else if (inputSampleL > 0.0) inputSampleL = -expm1((log1p(-inputSampleL) * 0.6180339887498949));
            if (inputSampleL < -1.0) inputSampleL = -1.0;
            else if (inputSampleL < 0.0) inputSampleL = expm1((log1p(inputSampleL) * 0.6180339887498949));
            bip[bip_dvLA] = dryL - inputSampleL; // these are derivatives: raw clip is position
            bip[bip_dvLB] = bip[bip_pvLA]-bip[bip_dvLA]; bip[bip_pvLA] = bip[bip_dvLA];//velocity
            bip[bip_dvLC] = bip[bip_pvLB]-bip[bip_dvLB]; bip[bip_pvLB] = bip[bip_dvLB];//acceleration
            bip[bip_dvLD] = bip[bip_pvLC]-bip[bip_dvLC]; bip[bip_pvLC] = bip[bip_dvLC];//jerk
            bip_dvE = bip[bip_pvLD]-bip[bip_dvLD]; bip[bip_pvLD] = bip[bip_dvLD];//snap
            inputSampleL *= (1.0+(fabs(bip[bip_dvLC])*0.0618)+(fabs(bip[bip_dvLD])*-0.05982)+(fabs(bip_dvE)*0.0206));
            
            double dryR = inputSampleR;
            if (inputSampleR > 1.0) inputSampleR = 1.0;
            else if (inputSampleR > 0.0) inputSampleR = -expm1((log1p(-inputSampleR) * 0.6180339887498949));
            if (inputSampleR < -1.0) inputSampleR = -1.0;
            else if (inputSampleR < 0.0) inputSampleR = expm1((log1p(inputSampleR) * 0.6180339887498949));
            bip[bip_dvRA] = dryR - inputSampleR; // these are derivatives: raw clip is position
            bip[bip_dvRB] = bip[bip_pvRA]-bip[bip_dvRA]; bip[bip_pvRA] = bip[bip_dvRA];//velocity
            bip[bip_dvRC] = bip[bip_pvRB]-bip[bip_dvRB]; bip[bip_pvRB] = bip[bip_dvRB];//acceleration
            bip[bip_dvRD] = bip[bip_pvRC]-bip[bip_dvRC]; bip[bip_pvRC] = bip[bip_dvRC];//jerk
            bip_dvE = bip[bip_pvRD]-bip[bip_dvRD]; bip[bip_pvRD] = bip[bip_dvRD];//snap
            inputSampleR *= (1.0+(fabs(bip[bip_dvRC])*0.0618)+(fabs(bip[bip_dvRD])*-0.05982)+(fabs(bip_dvE)*0.0206));
            
            if (pluginMode < 1.0f) {
                inputSampleL = (dryL*(1.0-((pluginMode-0.5)*2.0))) + (inputSampleL*((pluginMode-0.5)*2.0));
                inputSampleR = (dryR*(1.0-((pluginMode-0.5)*2.0))) + (inputSampleR*((pluginMode-0.5)*2.0));
            }
        } //engage pluginMode, buss
        
        //begin Bezier control smoothing engine
        bezier[bezier_cycle] += bezierRez;
        if (bezier[bezier_cycle] > bezierTrim) {bezier[bezier_cycle] = 0.0;
            bezier[bezierRetroB_C] =  bezier[bezierRetroB_B];  bezier[bezierRetroB_B] =  bezier[bezierRetroB_A];
            bezier[bezierHigh_C] =  bezier[bezierHigh_B];  bezier[bezierHigh_B] =  bezier[bezierHigh_A];
            bezier[bezierHmid_C] =  bezier[bezierHmid_B];  bezier[bezierHmid_B] =  bezier[bezierHmid_A];
            bezier[bezierLow_C] =  bezier[bezierLow_B];  bezier[bezierLow_B] =  bezier[bezierLow_A];
            bezier[bezierMbpPad_C] =  bezier[bezierMbpPad_B];  bezier[bezierMbpPad_B] =  bezier[bezierMbpPad_A];
            bezier[bezierHighF_C] =  bezier[bezierHighF_B];  bezier[bezierHighF_B] =  bezier[bezierHighF_A];
            bezier[bezierMidF_C] =  bezier[bezierMidF_B];  bezier[bezierMidF_B] =  bezier[bezierMidF_A];
            bezier[bezierLowF_C] =  bezier[bezierLowF_B];  bezier[bezierLowF_B] =  bezier[bezierLowF_A];
            bezier[bezierHighQ_C] =  bezier[bezierHighQ_B];  bezier[bezierHighQ_B] =  bezier[bezierHighQ_A];
            bezier[bezierMidQ_C] =  bezier[bezierMidQ_B];  bezier[bezierMidQ_B] =  bezier[bezierMidQ_A];
            bezier[bezierLowQ_C] =  bezier[bezierLowQ_B];  bezier[bezierLowQ_B] =  bezier[bezierLowQ_A];
            bezier[bezierThresh_C]= bezier[bezierThresh_B];bezier[bezierThresh_B]= bezier[bezierThresh_A];
            bezier[bezierRatio_C] = bezier[bezierRatio_B]; bezier[bezierRatio_B] = bezier[bezierRatio_A];
            bezier[bezierMore_C] =  bezier[bezierMore_B];  bezier[bezierMore_B] =  bezier[bezierMore_A];
            bezier[bezierGainL_C] = bezier[bezierGainL_B]; bezier[bezierGainL_B] = bezier[bezierGainL_A];
            bezier[bezierGainR_C] = bezier[bezierGainR_B]; bezier[bezierGainR_B] = bezier[bezierGainR_A];
            //one of these bucket brigade lines for every smoothed control
            //begin smoothed control calculations
            
            bezier[bezierRetroB_A] = pow(params[KNOBHIP]->get()*0.5,2.0)/overallscale;
            //RetroBass
            bezier[bezierHigh_A] = params[KNOBHIG]->get();
            bezier[bezierHighF_A] = (pow(params[KNOBHIF]->get()+0.618,2.0))/overallscale;
            bezier[bezierHighQ_A] = 0.51-(params[KNOBHIQ]->get()*((bezier[bezierHigh_A]*0.125)+0.875)*0.5);
            if (bezier[bezierHigh_A] > 0.0) bezier[bezierHigh_A] = sqrt((pow(bezier[bezierHigh_A],3.0)/bezier[bezierHighF_A])/bezier[bezierHighQ_A]);
            if (oversample) bezier[bezierHighF_A] *= 0.5;
            bezier[bezierHmid_A] = params[KNOBHMG]->get();
            bezier[bezierMidF_A] = ((pow(params[KNOBHMF]->get()+0.1,3.0))*0.07)/overallscale;
            bezier[bezierMidQ_A] = 0.251-(params[KNOBHMQ]->get()*((bezier[bezierHmid_A]*0.125)+0.875)*0.25);
            if (bezier[bezierHmid_A] > 0.0) bezier[bezierHmid_A] = sqrt((pow(bezier[bezierHmid_A],3.0)/bezier[bezierMidF_A])/bezier[bezierMidQ_A]);
            bezier[bezierLow_A] = params[KNOBLSG]->get();
            bezier[bezierLowF_A] = (pow(params[KNOBLSF]->get()+0.25,4.0)*0.00015)/overallscale;
            bezier[bezierLowQ_A] = 0.1251-(params[KNOBLSQ]->get()*((bezier[bezierLow_A]*0.125)+0.875)*0.125);
            if (bezier[bezierLow_A] > 0.0) bezier[bezierLow_A] = sqrt((pow(bezier[bezierLow_A],3.0)/bezier[bezierLowF_A])/bezier[bezierLowQ_A]);
            bezier[bezierMbpPad_A] = 1.0/fmin(1.0+bezier[bezierHigh_A]+bezier[bezierHmid_A]+bezier[bezierLow_A],1.0);
            //MidBump EQs
            bezier[bezierThresh_A] = pow(params[KNOBRAT]->get()+0.6180339887498949,2.0)*1.6180339887498949;
            bezier[bezierRatio_A] = pow(1.0-params[KNOBRAT]->get(),1.6180339887498949);
            //Dynamics3
            bezier[bezierMore_A] = params[KNOBMOR]->get()*10.0;
            //TapeHack
            double gain = pow(params[KNOBFAD]->get(),2.0)*1.414213562373094; //Pan will pad this
            bezier[bezierGainL_A] = gain*sin(M_PI_2-(params[KNOBPAN]->get()*M_PI_2));
            bezier[bezierGainR_A] = gain*sin(params[KNOBPAN]->get()*M_PI_2);
            //Fader and Pan
            //end expensive control calculations
        }
        const double lerp = bezier[bezier_cycle]; //with this many controls we'll make temp variables
        const double La = (1.0-lerp)*(1.0-lerp); const double Lb = 2.0*(1.0-lerp)*lerp; const double Lc = lerp*lerp;
        //if newest update does not equal current state, THEN run bezier smoothing
        if (bezier[bezierRetroB] != bezier[bezierRetroB_A]) bezier[bezierRetroB] = (bezier[bezierRetroB_B] + (bezier[bezierRetroB_C]*La) + (bezier[bezierRetroB_B]*Lb) + (bezier[bezierRetroB_A]*Lc))*0.5;
        if (bezier[bezierHigh] != bezier[bezierHigh_A]) bezier[bezierHigh] = (bezier[bezierHigh_B] + (bezier[bezierHigh_C]*La) + (bezier[bezierHigh_B]*Lb) + (bezier[bezierHigh_A]*Lc))*0.5;
        if (bezier[bezierHmid] != bezier[bezierHmid_A]) bezier[bezierHmid] = (bezier[bezierHmid_B] + (bezier[bezierHmid_C]*La) + (bezier[bezierHmid_B]*Lb) + (bezier[bezierHmid_A]*Lc))*0.5;
        if (bezier[bezierLow] != bezier[bezierLow_A]) bezier[bezierLow] = (bezier[bezierLow_B] + (bezier[bezierLow_C]*La) + (bezier[bezierLow_B]*Lb) + (bezier[bezierLow_A]*Lc))*0.5;
        if (bezier[bezierMbpPad] != bezier[bezierMbpPad_A]) bezier[bezierMbpPad] = (bezier[bezierMbpPad_B] + (bezier[bezierMbpPad_C]*La) + (bezier[bezierMbpPad_B]*Lb) + (bezier[bezierMbpPad_A]*Lc))*0.5;
        if (bezier[bezierHighF] != bezier[bezierHighF_A]) bezier[bezierHighF] = (bezier[bezierHighF_B] + (bezier[bezierHighF_C]*La) + (bezier[bezierHighF_B]*Lb) + (bezier[bezierHighF_A]*Lc))*0.5;
        if (bezier[bezierMidF] != bezier[bezierMidF_A]) bezier[bezierMidF] = (bezier[bezierMidF_B] + (bezier[bezierMidF_C]*La) + (bezier[bezierMidF_B]*Lb) + (bezier[bezierMidF_A]*Lc))*0.5;
        if (bezier[bezierLowF] != bezier[bezierLowF_A]) bezier[bezierLowF] = (bezier[bezierLowF_B] + (bezier[bezierLowF_C]*La) + (bezier[bezierLowF_B]*Lb) + (bezier[bezierLowF_A]*Lc))*0.5;
        if (bezier[bezierHighQ] != bezier[bezierHighQ_A]) bezier[bezierHighQ] = (bezier[bezierHighQ_B] + (bezier[bezierHighQ_C]*La) + (bezier[bezierHighQ_B]*Lb) + (bezier[bezierHighQ_A]*Lc))*0.5;
        if (bezier[bezierMidQ] != bezier[bezierMidQ_A]) bezier[bezierMidQ] = (bezier[bezierMidQ_B] + (bezier[bezierMidQ_C]*La) + (bezier[bezierMidQ_B]*Lb) + (bezier[bezierMidQ_A]*Lc))*0.5;
        if (bezier[bezierLowQ] != bezier[bezierLowQ_A]) bezier[bezierLowQ] = (bezier[bezierLowQ_B] + (bezier[bezierLowQ_C]*La) + (bezier[bezierLowQ_B]*Lb) + (bezier[bezierLowQ_A]*Lc))*0.5;
        if (bezier[bezierThresh] != bezier[bezierThresh_A]) bezier[bezierThresh] = (bezier[bezierThresh_B] + (bezier[bezierThresh_C]*La) + (bezier[bezierThresh_B]*Lb) + (bezier[bezierThresh_A]*Lc))*0.5;
        if (bezier[bezierRatio] != bezier[bezierRatio_A]) bezier[bezierRatio] = (bezier[bezierRatio_B] + (bezier[bezierRatio_C]*La) + (bezier[bezierRatio_B]*Lb) + (bezier[bezierRatio_A]*Lc))*0.5;
        if (bezier[bezierMore] != bezier[bezierMore_A]) bezier[bezierMore] = (bezier[bezierMore_B] + (bezier[bezierMore_C]*La) + (bezier[bezierMore_B]*Lb) + (bezier[bezierMore_A]*Lc))*0.5;
        if (bezier[bezierGainL] != bezier[bezierGainL_A]) bezier[bezierGainL] = (bezier[bezierGainL_B] + (bezier[bezierGainL_C]*La) + (bezier[bezierGainL_B]*Lb) + (bezier[bezierGainL_A]*Lc))*0.5;
        if (bezier[bezierGainR] != bezier[bezierGainR_A]) bezier[bezierGainR] = (bezier[bezierGainR_B] + (bezier[bezierGainR_C]*La) + (bezier[bezierGainR_B]*Lb) + (bezier[bezierGainR_A]*Lc))*0.5;
        //end Bezier control smoothing engine
        
        //begin RetroBass
        rbSampleL = (rbSampleL * (1.0-bezier[bezierRetroB]))+(inputSampleL*bezier[bezierRetroB]);
        if (fabs(rbSampleL)>1.18e-37) {
            bip_delta = inputSampleL; //delta can be just local and re-used
            inputSampleL *= rbSampleL*0.96;
            inputSampleL = ((inputSampleL*inputSampleL) * -0.166666666666666)*(inputSampleL*inputSampleL) + inputSampleL;
            inputSampleL /= rbSampleL*0.96;
            bip[bip_drbLA] = bip_delta - inputSampleL; // these are derivatives: raw clip is position
            bip[bip_drbLB] = bip[bip_prbLA]-bip[bip_drbLA]; bip[bip_prbLA] = bip[bip_drbLA];//velocity
            bip[bip_drbLC] = bip[bip_prbLB]-bip[bip_drbLB]; bip[bip_prbLB] = bip[bip_drbLB];//acceleration
            bip[bip_drbLD] = bip[bip_prbLC]-bip[bip_drbLC]; bip[bip_prbLC] = bip[bip_drbLC];//jerk
            bip_dvE = bip[bip_prbLD]-bip[bip_drbLD]; bip[bip_prbLD] = bip[bip_drbLD];//snap
            inputSampleL *= (1.0+(fabs(bip[bip_drbLC])*0.0618)+(fabs(bip[bip_drbLD])*-0.05982)+(fabs(bip_dvE)*0.0206));
        }
        inputSampleL -= rbSampleL*0.92;
        rbSampleR = (rbSampleR * (1.0-bezier[bezierRetroB]))+(inputSampleR*bezier[bezierRetroB]);
        if (fabs(rbSampleR)>1.18e-37) {
            bip_delta = inputSampleR; //delta can be just local and re-used
            inputSampleR *= rbSampleR*0.96;
            inputSampleR = ((inputSampleR*inputSampleR) * -0.166666666666666)*(inputSampleR*inputSampleR) + inputSampleR;
            inputSampleR /= rbSampleR*0.96;
            bip[bip_drbRA] = bip_delta - inputSampleR; // these are derivatives: raw clip is position
            bip[bip_drbRB] = bip[bip_prbRA]-bip[bip_drbRA]; bip[bip_prbRA] = bip[bip_drbRA];//velocity
            bip[bip_drbRC] = bip[bip_prbRB]-bip[bip_drbRB]; bip[bip_prbRB] = bip[bip_drbRB];//acceleration
            bip[bip_drbRD] = bip[bip_prbRC]-bip[bip_drbRC]; bip[bip_prbRC] = bip[bip_drbRC];//jerk
            bip_dvE = bip[bip_prbRD]-bip[bip_drbRD]; bip[bip_prbRD] = bip[bip_drbRD];//snap
            inputSampleR *= (1.0+(fabs(bip[bip_drbRC])*0.0618)+(fabs(bip[bip_drbRD])*-0.05982)+(fabs(bip_dvE)*0.0206));
        }
        inputSampleR -= rbSampleR*0.92;
        //end RetroBass
        
        //begin Trim
        if (bezier[bezierMore] != 1.0) {inputSampleL *= bezier[bezierMore]; inputSampleR *= bezier[bezierMore];}
        //end Trim
        
        //begin Dynamics4
        double dryCompL = inputSampleL;
        double dryCompR = inputSampleR;
        inputSampleL *= (bezComp[bez_comp]/bezier[bezierThresh]);
        inputSampleR *= (bezComp[bez_comp]/bezier[bezierThresh]);
        double ctrl = fmin(highestSample*bezier[bezierMore],sqrt(bezier[bezierThresh])*bezComp[bez_comp]*0.6180339887498949);
        bezComp[bez_min] = fmax(bezComp[bez_min]-sloRez,ctrl);
        bezComp[bez_Ctrl] += (bezComp[bez_min] * bezRez);
        bezComp[bez_cycle] += bezRez;
        if (bezComp[bez_cycle] > bezTrim) {bezComp[bez_cycle] = 0.0;
            bezComp[bez_C] = bezComp[bez_B]; bezComp[bez_B] = bezComp[bez_A];
            bezComp[bez_A] = bezComp[bez_Ctrl]; bezComp[bez_Ctrl] = 0.0;}
        double X = bezComp[bez_cycle];
        bezComp[bez_comp] = bezComp[bez_B]+(bezComp[bez_C]*(1.0-X)*(1.0-X))+(bezComp[bez_B]*2.0*(1.0-X)*X)+(bezComp[bez_A]*X*X);
        bezComp[bez_comp] = ((1.0-(fmin(bezComp[bez_comp],0.9999))));
        inputSampleL = inputSampleL*(1.0-bezier[bezierRatio])*bezComp[bez_comp]*bezier[bezierThresh];
        inputSampleL += dryCompL*bezier[bezierRatio]*(1.0-(bezComp[bez_comp]*(1.0-bezier[bezierRatio])));
        inputSampleR = inputSampleR*(1.0-bezier[bezierRatio])*bezComp[bez_comp]*bezier[bezierThresh];
        inputSampleR += dryCompR*bezier[bezierRatio]*(1.0-(bezComp[bez_comp]*(1.0-bezier[bezierRatio])));
        //end Dynamics4
        
        //begin TapeHack
        inputSampleL *= bezier[bezierMore];
        bip_delta = inputSampleL; //delta can be just local and re-used
        inputSampleL = fmax(fmin(inputSampleL,2.305929007734908),-2.305929007734908);
        double addtwo = inputSampleL * inputSampleL;
        double empower = inputSampleL * addtwo; // inputSample to the third power
        inputSampleL -= (empower / 6.0);
        empower *= addtwo; // to the fifth power
        inputSampleL += (empower / 69.0);
        empower *= addtwo; //seventh
        inputSampleL -= (empower / 2530.08);
        empower *= addtwo; //ninth
        inputSampleL += (empower / 224985.6);
        empower *= addtwo; //eleventh
        inputSampleL -= (empower / 9979200.0f);
        //this is a degenerate form of a Taylor Series to approximate sin()
        bip[bip_dvAA] = bip_delta - inputSampleL; // these are derivatives: raw clip is position
        bip[bip_dvAB] = bip[bip_pvAA]-bip[bip_dvAA]; bip[bip_pvAA] = bip[bip_dvAA];//velocity
        bip[bip_dvAC] = bip[bip_pvAB]-bip[bip_dvAB]; bip[bip_pvAB] = bip[bip_dvAB];//acceleration
        bip[bip_dvAD] = bip[bip_pvAC]-bip[bip_dvAC]; bip[bip_pvAC] = bip[bip_dvAC];//jerk
        bip_dvE = bip[bip_pvAD]-bip[bip_dvAD]; bip[bip_pvAD] = bip[bip_dvAD];//snap
        inputSampleL *= (1.0+(fabs(bip[bip_dvAC])*0.0618)+(fabs(bip[bip_dvAD])*-0.05982)+(fabs(bip_dvE)*0.0206));
        
        inputSampleR *= bezier[bezierMore];
        bip_delta = inputSampleR; //delta can be just local and re-used
        inputSampleR = fmax(fmin(inputSampleR,2.305929007734908),-2.305929007734908);
        addtwo = inputSampleR * inputSampleR;
        empower = inputSampleR * addtwo; // inputSample to the third power
        inputSampleR -= (empower / 6.0);
        empower *= addtwo; // to the fifth power
        inputSampleR += (empower / 69.0);
        empower *= addtwo; //seventh
        inputSampleR -= (empower / 2530.08);
        empower *= addtwo; //ninth
        inputSampleR += (empower / 224985.6);
        empower *= addtwo; //eleventh
        inputSampleR -= (empower / 9979200.0f);
        //this is a degenerate form of a Taylor Series to approximate sin()
        bip[bip_dvBA] = bip_delta - inputSampleR; // these are derivatives: raw clip is position
        bip[bip_dvBB] = bip[bip_pvBA]-bip[bip_dvBA]; bip[bip_pvBA] = bip[bip_dvBA];//velocity
        bip[bip_dvBC] = bip[bip_pvBB]-bip[bip_dvBB]; bip[bip_pvBB] = bip[bip_dvBB];//acceleration
        bip[bip_dvBD] = bip[bip_pvBC]-bip[bip_dvBC]; bip[bip_pvBC] = bip[bip_dvBC];//jerk
        bip_dvE = bip[bip_pvBD]-bip[bip_dvBD]; bip[bip_pvBD] = bip[bip_dvBD];//snap
        inputSampleR *= (1.0+(fabs(bip[bip_dvBC])*0.0618)+(fabs(bip[bip_dvBD])*-0.05982)+(fabs(bip_dvE)*0.0206));
        //end TapeHack
        
        //begin MidBump
        double mbpSample = inputSampleL; //we need a clean reference
        inputSampleL *= bezier[bezierMbpPad];
        if (oversample) {
            mbp[mbp_highNL] = bezier[bezierHighF]*mbp[mbp_highOL] + mbp[mbp_highNL];
            mbp[mbp_highOL] = bezier[bezierHighF]*(bezier[bezierHighQ]*(mbp[mbp_highLastL]+mbpSample)*0.5)-mbp[mbp_highNL]-(bezier[bezierHighQ]*mbp[mbp_highOL]) + mbp[mbp_highOL];
            mbp[mbp_highAL] = 0.5*mbp[mbp_highAL] + mbp[mbp_highOL];
            mbp[mbp_highBL] = 0.5*mbp[mbp_highBL] + mbp[mbp_highAL];
            mbp[mbp_highCL] = 0.5*mbp[mbp_highCL] + mbp[mbp_highBL];
            mbp[mbp_highLastL] = mbpSample;
        }
        mbp[mbp_highNL] = bezier[bezierHighF]*mbp[mbp_highOL] + mbp[mbp_highNL];
        mbp[mbp_highOL] = bezier[bezierHighF]*(bezier[bezierHighQ]*mbpSample)-mbp[mbp_highNL]-(bezier[bezierHighQ]*mbp[mbp_highOL]) + mbp[mbp_highOL];
        mbp[mbp_highAL] = 0.5*mbp[mbp_highAL] + mbp[mbp_highOL];
        mbp[mbp_highBL] = 0.5*mbp[mbp_highBL] + mbp[mbp_highAL];
        mbp[mbp_highCL] = 0.5*mbp[mbp_highCL] + mbp[mbp_highBL];
        inputSampleL = mbp[mbp_highCL]*bezier[bezierHigh] + inputSampleL;
        mbp[mbp_midNL] = bezier[bezierMidF]*mbp[mbp_midOL] + mbp[mbp_midNL]; //mid peak
        mbp[mbp_midOL] = bezier[bezierMidF]*(bezier[bezierMidQ]*mbpSample)-mbp[mbp_midNL]-(bezier[bezierMidQ]*mbp[mbp_midOL]) + mbp[mbp_midOL];
        mbp[mbp_midAL] = 0.5*mbp[mbp_midAL] + mbp[mbp_midOL];
        mbp[mbp_midBL] = 0.5*mbp[mbp_midBL] + mbp[mbp_midAL];
        mbp[mbp_midCL] = 0.5*mbp[mbp_midCL] + mbp[mbp_midBL];
        mbp[mbp_midDL] = 0.5*mbp[mbp_midDL] + mbp[mbp_midCL];
        inputSampleL = mbp[mbp_midDL]*bezier[bezierHmid] + inputSampleL;
        mbp[mbp_lowNL] = bezier[bezierLowF]*mbp[mbp_lowOL] + mbp[mbp_lowNL]; //low peak
        mbp[mbp_lowOL] = bezier[bezierLowF]*(bezier[bezierLowQ]*mbpSample)-mbp[mbp_lowNL]-(bezier[bezierLowQ]*mbp[mbp_lowOL]) + mbp[mbp_lowOL];
        mbp[mbp_lowAL] = 0.5*mbp[mbp_lowAL] + mbp[mbp_lowOL];
        mbp[mbp_lowBL] = 0.5*mbp[mbp_lowBL] + mbp[mbp_lowAL];
        mbp[mbp_lowCL] = 0.5*mbp[mbp_lowCL] + mbp[mbp_lowBL];
        mbp[mbp_lowDL] = 0.5*mbp[mbp_lowDL] + mbp[mbp_lowCL];
        mbp[mbp_lowEL] = 0.5*mbp[mbp_lowEL] + mbp[mbp_lowDL];
        inputSampleL = mbp[mbp_lowEL]*bezier[bezierLow] + inputSampleL;
        
        mbpSample = inputSampleR; //we need a clean reference
        inputSampleR *= bezier[bezierMbpPad];
        if (oversample) {
            mbp[mbp_highNR] = bezier[bezierHighF]*mbp[mbp_highOR] + mbp[mbp_highNR];
            mbp[mbp_highOR] = bezier[bezierHighF]*(bezier[bezierHighQ]*(mbp[mbp_highLastR]+mbpSample)*0.5)-mbp[mbp_highNR]-(bezier[bezierHighQ]*mbp[mbp_highOR]) + mbp[mbp_highOR];
            mbp[mbp_highAR] = 0.5*mbp[mbp_highAR] + mbp[mbp_highOR];
            mbp[mbp_highBR] = 0.5*mbp[mbp_highBR] + mbp[mbp_highAR];
            mbp[mbp_highCR] = 0.5*mbp[mbp_highCR] + mbp[mbp_highBR];
            mbp[mbp_highLastR] = mbpSample;
        }
        mbp[mbp_highNR] = bezier[bezierHighF]*mbp[mbp_highOR] + mbp[mbp_highNR];
        mbp[mbp_highOR] = bezier[bezierHighF]*(bezier[bezierHighQ]*mbpSample)-mbp[mbp_highNR]-(bezier[bezierHighQ]*mbp[mbp_highOR]) + mbp[mbp_highOR];
        mbp[mbp_highAR] = 0.5*mbp[mbp_highAR] + mbp[mbp_highOR];
        mbp[mbp_highBR] = 0.5*mbp[mbp_highBR] + mbp[mbp_highAR];
        mbp[mbp_highCR] = 0.5*mbp[mbp_highCR] + mbp[mbp_highBR];
        inputSampleR = mbp[mbp_highCR]*bezier[bezierHigh] + inputSampleR;
        mbp[mbp_midNR] = bezier[bezierMidF]*mbp[mbp_midOR] + mbp[mbp_midNR]; //mid peak
        mbp[mbp_midOR] = bezier[bezierMidF]*(bezier[bezierMidQ]*mbpSample)-mbp[mbp_midNR]-(bezier[bezierMidQ]*mbp[mbp_midOR]) + mbp[mbp_midOR];
        mbp[mbp_midAR] = 0.5*mbp[mbp_midAR] + mbp[mbp_midOR];
        mbp[mbp_midBR] = 0.5*mbp[mbp_midBR] + mbp[mbp_midAR];
        mbp[mbp_midCR] = 0.5*mbp[mbp_midCR] + mbp[mbp_midBR];
        mbp[mbp_midDR] = 0.5*mbp[mbp_midDR] + mbp[mbp_midCR];
        inputSampleR = mbp[mbp_midDR]*bezier[bezierHmid] + inputSampleR;
        mbp[mbp_lowNR] = bezier[bezierLowF]*mbp[mbp_lowOR] + mbp[mbp_lowNR]; //low peak
        mbp[mbp_lowOR] = bezier[bezierLowF]*(bezier[bezierLowQ]*mbpSample)-mbp[mbp_lowNR]-(bezier[bezierLowQ]*mbp[mbp_lowOR]) + mbp[mbp_lowOR];
        mbp[mbp_lowAR] = 0.5*mbp[mbp_lowAR] + mbp[mbp_lowOR];
        mbp[mbp_lowBR] = 0.5*mbp[mbp_lowBR] + mbp[mbp_lowAR];
        mbp[mbp_lowCR] = 0.5*mbp[mbp_lowCR] + mbp[mbp_lowBR];
        mbp[mbp_lowDR] = 0.5*mbp[mbp_lowDR] + mbp[mbp_lowCR];
        mbp[mbp_lowER] = 0.5*mbp[mbp_lowER] + mbp[mbp_lowDR];
        inputSampleR = mbp[mbp_lowER]*bezier[bezierLow] + inputSampleR;
        //end MidBump
        
        inputSampleL *= bezier[bezierGainL];
        inputSampleR *= bezier[bezierGainR];
        //applies pan section, and smoothed fader gain
        
        if (pluginMode <= 0.5) {
            double dryL = inputSampleL;
            if (inputSampleL > 1.0) inputSampleL = 1.0;
            else if (inputSampleL > 0.0) inputSampleL = -expm1((log1p(-inputSampleL) * 1.618033988749895));
            if (inputSampleL < -1.0) inputSampleL = -1.0;
            else if (inputSampleL < 0.0) inputSampleL = expm1((log1p(inputSampleL) * 1.618033988749895));
            bip[bip_dvLA] = dryL - inputSampleL; // these are derivatives: raw clip is position
            bip[bip_dvLB] = bip[bip_pvLA]-bip[bip_dvLA]; bip[bip_pvLA] = bip[bip_dvLA];//velocity
            bip[bip_dvLC] = bip[bip_pvLB]-bip[bip_dvLB]; bip[bip_pvLB] = bip[bip_dvLB];//acceleration
            bip[bip_dvLD] = bip[bip_pvLC]-bip[bip_dvLC]; bip[bip_pvLC] = bip[bip_dvLC];//jerk
            bip_dvE = bip[bip_pvLD]-bip[bip_dvLD]; bip[bip_pvLD] = bip[bip_dvLD];//snap
            inputSampleL *= (1.0+(fabs(bip[bip_dvLC])*0.0618)+(fabs(bip[bip_dvLD])*-0.05982)+(fabs(bip_dvE)*0.0206));
            
            double dryR = inputSampleR;
            if (inputSampleR > 1.0) inputSampleR = 1.0;
            else if (inputSampleR > 0.0) inputSampleR = -expm1((log1p(-inputSampleR) * 1.618033988749895));
            if (inputSampleR < -1.0) inputSampleR = -1.0;
            else if (inputSampleR < 0.0) inputSampleR = expm1((log1p(inputSampleR) * 1.618033988749895));
            bip[bip_dvRA] = dryR - inputSampleR; // these are derivatives: raw clip is position
            bip[bip_dvRB] = bip[bip_pvRA]-bip[bip_dvRA]; bip[bip_pvRA] = bip[bip_dvRA];//velocity
            bip[bip_dvRC] = bip[bip_pvRB]-bip[bip_dvRB]; bip[bip_pvRB] = bip[bip_dvRB];//acceleration
            bip[bip_dvRD] = bip[bip_pvRC]-bip[bip_dvRC]; bip[bip_pvRC] = bip[bip_dvRC];//jerk
            bip_dvE = bip[bip_pvRD]-bip[bip_dvRD]; bip[bip_pvRD] = bip[bip_dvRD];//snap
            inputSampleR *= (1.0+(fabs(bip[bip_dvRC])*0.0618)+(fabs(bip[bip_dvRD])*-0.05982)+(fabs(bip_dvE)*0.0206));
            
            if (pluginMode > 0.0f) {
                inputSampleL = (inputSampleL*(1.0-(pluginMode*2.0)))+(dryL*(pluginMode*2.0));
                inputSampleR = (inputSampleR*(1.0-(pluginMode*2.0)))+(dryR*(pluginMode*2.0));
            }
        } //engage pluginMode, channel version

        
        //begin 32 bit stereo floating point dither
        int expon; frexpf((float)inputSampleL, &expon);
        fpdL ^= fpdL << 13; fpdL ^= fpdL >> 17; fpdL ^= fpdL << 5;
        inputSampleL += ((double(fpdL)-uint32_t(0x7fffffff)) * 3.553e-44l * pow(2,expon+62));
        frexpf((float)inputSampleR, &expon);
        fpdR ^= fpdR << 13; fpdR ^= fpdR >> 17; fpdR ^= fpdR << 5;
        inputSampleR += ((double(fpdR)-uint32_t(0x7fffffff)) * 3.553e-44l * pow(2,expon+62));
        //end 32 bit stereo floating point dither
        
        *outL = (float)inputSampleL;
        *outR = (float)inputSampleR;
    }
}

//==============================================================================

void PluginProcessor::processBlock (juce::AudioBuffer<double>& buffer, juce::MidiBuffer& midiMessages)
{
    juce::ignoreUnused (midiMessages);
    juce::ScopedNoDenormals noDenormals;
    auto totalNumInputChannels  = getTotalNumInputChannels();
    auto totalNumOutputChannels = getTotalNumOutputChannels();
    // In case we have more outputs than inputs, this code clears any output
    // channels that didn't contain input data, (because these aren't
    // guaranteed to be empty - they may contain garbage).
    // This is here to avoid people getting screaming feedback
    // when they first compile a plugin, but obviously you don't need to keep
    // this code if your algorithm always overwrites all the output channels.
    for (auto i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear (i, 0, buffer.getNumSamples());
    if (!(getBus(false, 0)->isEnabled() && getBus(true, 0)->isEnabled())) return;
    auto mainOutput = getBusBuffer(buffer, false, 0); //if we have audio busses at all,
    auto mainInput = getBusBuffer(buffer, true, 0); //they're now mainOutput and mainInput.
    UIToAudioMessage uim;
    while (uiToAudio.pop(uim)) {
        switch (uim.what) {
        case UIToAudioMessage::NEW_VALUE: params[uim.which]->setValueNotifyingHost(params[uim.which]->convertTo0to1(uim.newValue)); break;
        case UIToAudioMessage::BEGIN_EDIT: params[uim.which]->beginChangeGesture(); break;
        case UIToAudioMessage::END_EDIT: params[uim.which]->endChangeGesture(); break;
        }
    } //Handle inbound messages from the UI thread
    
    double highestSample = 0.0;
    for (int i = 0; i < buffer.getNumSamples(); ++i) {
        auto prescanL = mainInput.getReadPointer(0, i); //in isBussesLayoutSupported, we have already
        auto prescanR = mainInput.getReadPointer(1, i); //specified that we can only be stereo and never mono
        if (highestSample < fabs(*prescanL)) highestSample = fabs(*prescanL);
        if (highestSample < fabs(*prescanR)) highestSample = fabs(*prescanR);
    } //this is the prescan for Dynamics4

    double overallscale = 1.0;
    overallscale /= 48000.0;
    overallscale *= getSampleRate();
    bool oversample = (overallscale < 1.2);
    double bezierRez = fmax(pow((1.0-params[KNOBSMO]->get())*0.25,3.0)/overallscale,0.00001);
    int stepped = 999999; if (bezierRez > 0.000001) stepped = (int)(1.0/bezierRez); bezierRez = 0.99999999/stepped;
    const double bezierTrim = 1.0-(bezierRez*((double)stepped/(stepped+1.0)));
    //manages the overall Bezier control smoothing system plugin-wide
    
    double bezRez = fmax(pow((1.0-params[KNOBATK]->get())*0.4,4.0)/overallscale,0.0001);
    bezRez /= (2.0/pow(overallscale,0.5-((overallscale-1.0)*0.0375)));
    stepped = 999999; if (bezRez > 0.000001) stepped = (int)(1.0/bezRez);
    bezRez = 0.99999999 / stepped;
    const double bezTrim = 1.0-(bezRez*((double)stepped/(stepped+1.0)));
    double sloRez = fmax(pow((1.0-params[KNOBRLS]->get())*0.4,4.0)/overallscale,0.00001);
    sloRez /= (2.0/pow(overallscale,0.5-((overallscale-1.0)*0.0375)));
    double pluginMode = params[KNOBMDE]->get();
    //Dynamics4 stepped elements
       
    for (int i = 0; i < buffer.getNumSamples(); ++i)
    {
        auto outL = mainOutput.getWritePointer(0, i);
        auto outR = mainOutput.getWritePointer(1, i);
        auto inL = mainInput.getReadPointer(0, i); //in isBussesLayoutSupported, we have already
        auto inR = mainInput.getReadPointer(1, i); //specified that we can only be stereo and never mono
        double inputSampleL = *inL;
        double inputSampleR = *inR;
        if (fabs(inputSampleL)<1.18e-23) inputSampleL = fpdL * 1.18e-17;
        if (fabs(inputSampleR)<1.18e-23) inputSampleR = fpdR * 1.18e-17;
        
        if (pluginMode > 0.5) {
            double dryL = inputSampleL;
            if (inputSampleL > 1.0) inputSampleL = 1.0;
            else if (inputSampleL > 0.0) inputSampleL = -expm1((log1p(-inputSampleL) * 0.6180339887498949));
            if (inputSampleL < -1.0) inputSampleL = -1.0;
            else if (inputSampleL < 0.0) inputSampleL = expm1((log1p(inputSampleL) * 0.6180339887498949));
            bip[bip_dvLA] = dryL - inputSampleL; // these are derivatives: raw clip is position
            bip[bip_dvLB] = bip[bip_pvLA]-bip[bip_dvLA]; bip[bip_pvLA] = bip[bip_dvLA];//velocity
            bip[bip_dvLC] = bip[bip_pvLB]-bip[bip_dvLB]; bip[bip_pvLB] = bip[bip_dvLB];//acceleration
            bip[bip_dvLD] = bip[bip_pvLC]-bip[bip_dvLC]; bip[bip_pvLC] = bip[bip_dvLC];//jerk
            bip_dvE = bip[bip_pvLD]-bip[bip_dvLD]; bip[bip_pvLD] = bip[bip_dvLD];//snap
            inputSampleL *= (1.0+(fabs(bip[bip_dvLC])*0.0618)+(fabs(bip[bip_dvLD])*-0.05982)+(fabs(bip_dvE)*0.0206));
            
            double dryR = inputSampleR;
            if (inputSampleR > 1.0) inputSampleR = 1.0;
            else if (inputSampleR > 0.0) inputSampleR = -expm1((log1p(-inputSampleR) * 0.6180339887498949));
            if (inputSampleR < -1.0) inputSampleR = -1.0;
            else if (inputSampleR < 0.0) inputSampleR = expm1((log1p(inputSampleR) * 0.6180339887498949));
            bip[bip_dvRA] = dryR - inputSampleR; // these are derivatives: raw clip is position
            bip[bip_dvRB] = bip[bip_pvRA]-bip[bip_dvRA]; bip[bip_pvRA] = bip[bip_dvRA];//velocity
            bip[bip_dvRC] = bip[bip_pvRB]-bip[bip_dvRB]; bip[bip_pvRB] = bip[bip_dvRB];//acceleration
            bip[bip_dvRD] = bip[bip_pvRC]-bip[bip_dvRC]; bip[bip_pvRC] = bip[bip_dvRC];//jerk
            bip_dvE = bip[bip_pvRD]-bip[bip_dvRD]; bip[bip_pvRD] = bip[bip_dvRD];//snap
            inputSampleR *= (1.0+(fabs(bip[bip_dvRC])*0.0618)+(fabs(bip[bip_dvRD])*-0.05982)+(fabs(bip_dvE)*0.0206));
            
            if (pluginMode < 1.0f) {
                inputSampleL = (dryL*(1.0-((pluginMode-0.5)*2.0))) + (inputSampleL*((pluginMode-0.5)*2.0));
                inputSampleR = (dryR*(1.0-((pluginMode-0.5)*2.0))) + (inputSampleR*((pluginMode-0.5)*2.0));
            }
        } //engage pluginMode, buss
        
        //begin Bezier control smoothing engine
        bezier[bezier_cycle] += bezierRez;
        if (bezier[bezier_cycle] > bezierTrim) {bezier[bezier_cycle] = 0.0;
            bezier[bezierRetroB_C] =  bezier[bezierRetroB_B];  bezier[bezierRetroB_B] =  bezier[bezierRetroB_A];
            bezier[bezierHigh_C] =  bezier[bezierHigh_B];  bezier[bezierHigh_B] =  bezier[bezierHigh_A];
            bezier[bezierHmid_C] =  bezier[bezierHmid_B];  bezier[bezierHmid_B] =  bezier[bezierHmid_A];
            bezier[bezierLow_C] =  bezier[bezierLow_B];  bezier[bezierLow_B] =  bezier[bezierLow_A];
            bezier[bezierMbpPad_C] =  bezier[bezierMbpPad_B];  bezier[bezierMbpPad_B] =  bezier[bezierMbpPad_A];
            bezier[bezierHighF_C] =  bezier[bezierHighF_B];  bezier[bezierHighF_B] =  bezier[bezierHighF_A];
            bezier[bezierMidF_C] =  bezier[bezierMidF_B];  bezier[bezierMidF_B] =  bezier[bezierMidF_A];
            bezier[bezierLowF_C] =  bezier[bezierLowF_B];  bezier[bezierLowF_B] =  bezier[bezierLowF_A];
            bezier[bezierHighQ_C] =  bezier[bezierHighQ_B];  bezier[bezierHighQ_B] =  bezier[bezierHighQ_A];
            bezier[bezierMidQ_C] =  bezier[bezierMidQ_B];  bezier[bezierMidQ_B] =  bezier[bezierMidQ_A];
            bezier[bezierLowQ_C] =  bezier[bezierLowQ_B];  bezier[bezierLowQ_B] =  bezier[bezierLowQ_A];
            bezier[bezierThresh_C]= bezier[bezierThresh_B];bezier[bezierThresh_B]= bezier[bezierThresh_A];
            bezier[bezierRatio_C] = bezier[bezierRatio_B]; bezier[bezierRatio_B] = bezier[bezierRatio_A];
            bezier[bezierMore_C] =  bezier[bezierMore_B];  bezier[bezierMore_B] =  bezier[bezierMore_A];
            bezier[bezierGainL_C] = bezier[bezierGainL_B]; bezier[bezierGainL_B] = bezier[bezierGainL_A];
            bezier[bezierGainR_C] = bezier[bezierGainR_B]; bezier[bezierGainR_B] = bezier[bezierGainR_A];
            //one of these bucket brigade lines for every smoothed control
            //begin smoothed control calculations
            
            bezier[bezierRetroB_A] = pow(params[KNOBHIP]->get()*0.5,2.0)/overallscale;
            //RetroBass
            bezier[bezierHigh_A] = params[KNOBHIG]->get();
            bezier[bezierHighF_A] = (pow(params[KNOBHIF]->get()+0.618,2.0))/overallscale;
            bezier[bezierHighQ_A] = 0.51-(params[KNOBHIQ]->get()*((bezier[bezierHigh_A]*0.125)+0.875)*0.5);
            if (bezier[bezierHigh_A] > 0.0) bezier[bezierHigh_A] = sqrt((pow(bezier[bezierHigh_A],3.0)/bezier[bezierHighF_A])/bezier[bezierHighQ_A]);
            if (oversample) bezier[bezierHighF_A] *= 0.5;
            bezier[bezierHmid_A] = params[KNOBHMG]->get();
            bezier[bezierMidF_A] = ((pow(params[KNOBHMF]->get()+0.1,3.0))*0.07)/overallscale;
            bezier[bezierMidQ_A] = 0.251-(params[KNOBHMQ]->get()*((bezier[bezierHmid_A]*0.125)+0.875)*0.25);
            if (bezier[bezierHmid_A] > 0.0) bezier[bezierHmid_A] = sqrt((pow(bezier[bezierHmid_A],3.0)/bezier[bezierMidF_A])/bezier[bezierMidQ_A]);
            bezier[bezierLow_A] = params[KNOBLSG]->get();
            bezier[bezierLowF_A] = (pow(params[KNOBLSF]->get()+0.25,4.0)*0.00015)/overallscale;
            bezier[bezierLowQ_A] = 0.1251-(params[KNOBLSQ]->get()*((bezier[bezierLow_A]*0.125)+0.875)*0.125);
            if (bezier[bezierLow_A] > 0.0) bezier[bezierLow_A] = sqrt((pow(bezier[bezierLow_A],3.0)/bezier[bezierLowF_A])/bezier[bezierLowQ_A]);
            bezier[bezierMbpPad_A] = 1.0/fmin(1.0+bezier[bezierHigh_A]+bezier[bezierHmid_A]+bezier[bezierLow_A],1.0);
            //MidBump EQs
            bezier[bezierThresh_A] = pow(params[KNOBRAT]->get()+0.6180339887498949,2.0)*1.6180339887498949;
            bezier[bezierRatio_A] = pow(1.0-params[KNOBRAT]->get(),1.6180339887498949);
            //Dynamics3
            bezier[bezierMore_A] = params[KNOBMOR]->get()*10.0;
            //TapeHack
            double gain = pow(params[KNOBFAD]->get(),2.0)*1.414213562373094; //Pan will pad this
            bezier[bezierGainL_A] = gain*sin(M_PI_2-(params[KNOBPAN]->get()*M_PI_2));
            bezier[bezierGainR_A] = gain*sin(params[KNOBPAN]->get()*M_PI_2);
            //Fader and Pan
            //end expensive control calculations
        }
        const double lerp = bezier[bezier_cycle]; //with this many controls we'll make temp variables
        const double La = (1.0-lerp)*(1.0-lerp); const double Lb = 2.0*(1.0-lerp)*lerp; const double Lc = lerp*lerp;
        //if newest update does not equal current state, THEN run bezier smoothing
        if (bezier[bezierRetroB] != bezier[bezierRetroB_A]) bezier[bezierRetroB] = (bezier[bezierRetroB_B] + (bezier[bezierRetroB_C]*La) + (bezier[bezierRetroB_B]*Lb) + (bezier[bezierRetroB_A]*Lc))*0.5;
        if (bezier[bezierHigh] != bezier[bezierHigh_A]) bezier[bezierHigh] = (bezier[bezierHigh_B] + (bezier[bezierHigh_C]*La) + (bezier[bezierHigh_B]*Lb) + (bezier[bezierHigh_A]*Lc))*0.5;
        if (bezier[bezierHmid] != bezier[bezierHmid_A]) bezier[bezierHmid] = (bezier[bezierHmid_B] + (bezier[bezierHmid_C]*La) + (bezier[bezierHmid_B]*Lb) + (bezier[bezierHmid_A]*Lc))*0.5;
        if (bezier[bezierLow] != bezier[bezierLow_A]) bezier[bezierLow] = (bezier[bezierLow_B] + (bezier[bezierLow_C]*La) + (bezier[bezierLow_B]*Lb) + (bezier[bezierLow_A]*Lc))*0.5;
        if (bezier[bezierMbpPad] != bezier[bezierMbpPad_A]) bezier[bezierMbpPad] = (bezier[bezierMbpPad_B] + (bezier[bezierMbpPad_C]*La) + (bezier[bezierMbpPad_B]*Lb) + (bezier[bezierMbpPad_A]*Lc))*0.5;
        if (bezier[bezierHighF] != bezier[bezierHighF_A]) bezier[bezierHighF] = (bezier[bezierHighF_B] + (bezier[bezierHighF_C]*La) + (bezier[bezierHighF_B]*Lb) + (bezier[bezierHighF_A]*Lc))*0.5;
        if (bezier[bezierMidF] != bezier[bezierMidF_A]) bezier[bezierMidF] = (bezier[bezierMidF_B] + (bezier[bezierMidF_C]*La) + (bezier[bezierMidF_B]*Lb) + (bezier[bezierMidF_A]*Lc))*0.5;
        if (bezier[bezierLowF] != bezier[bezierLowF_A]) bezier[bezierLowF] = (bezier[bezierLowF_B] + (bezier[bezierLowF_C]*La) + (bezier[bezierLowF_B]*Lb) + (bezier[bezierLowF_A]*Lc))*0.5;
        if (bezier[bezierHighQ] != bezier[bezierHighQ_A]) bezier[bezierHighQ] = (bezier[bezierHighQ_B] + (bezier[bezierHighQ_C]*La) + (bezier[bezierHighQ_B]*Lb) + (bezier[bezierHighQ_A]*Lc))*0.5;
        if (bezier[bezierMidQ] != bezier[bezierMidQ_A]) bezier[bezierMidQ] = (bezier[bezierMidQ_B] + (bezier[bezierMidQ_C]*La) + (bezier[bezierMidQ_B]*Lb) + (bezier[bezierMidQ_A]*Lc))*0.5;
        if (bezier[bezierLowQ] != bezier[bezierLowQ_A]) bezier[bezierLowQ] = (bezier[bezierLowQ_B] + (bezier[bezierLowQ_C]*La) + (bezier[bezierLowQ_B]*Lb) + (bezier[bezierLowQ_A]*Lc))*0.5;
        if (bezier[bezierThresh] != bezier[bezierThresh_A]) bezier[bezierThresh] = (bezier[bezierThresh_B] + (bezier[bezierThresh_C]*La) + (bezier[bezierThresh_B]*Lb) + (bezier[bezierThresh_A]*Lc))*0.5;
        if (bezier[bezierRatio] != bezier[bezierRatio_A]) bezier[bezierRatio] = (bezier[bezierRatio_B] + (bezier[bezierRatio_C]*La) + (bezier[bezierRatio_B]*Lb) + (bezier[bezierRatio_A]*Lc))*0.5;
        if (bezier[bezierMore] != bezier[bezierMore_A]) bezier[bezierMore] = (bezier[bezierMore_B] + (bezier[bezierMore_C]*La) + (bezier[bezierMore_B]*Lb) + (bezier[bezierMore_A]*Lc))*0.5;
        if (bezier[bezierGainL] != bezier[bezierGainL_A]) bezier[bezierGainL] = (bezier[bezierGainL_B] + (bezier[bezierGainL_C]*La) + (bezier[bezierGainL_B]*Lb) + (bezier[bezierGainL_A]*Lc))*0.5;
        if (bezier[bezierGainR] != bezier[bezierGainR_A]) bezier[bezierGainR] = (bezier[bezierGainR_B] + (bezier[bezierGainR_C]*La) + (bezier[bezierGainR_B]*Lb) + (bezier[bezierGainR_A]*Lc))*0.5;
        //end Bezier control smoothing engine
        
        //begin RetroBass
        rbSampleL = (rbSampleL * (1.0-bezier[bezierRetroB]))+(inputSampleL*bezier[bezierRetroB]);
        if (fabs(rbSampleL)>1.18e-37) {
            bip_delta = inputSampleL; //delta can be just local and re-used
            inputSampleL *= rbSampleL*0.96;
            inputSampleL = ((inputSampleL*inputSampleL) * -0.166666666666666)*(inputSampleL*inputSampleL) + inputSampleL;
            inputSampleL /= rbSampleL*0.96;
            bip[bip_drbLA] = bip_delta - inputSampleL; // these are derivatives: raw clip is position
            bip[bip_drbLB] = bip[bip_prbLA]-bip[bip_drbLA]; bip[bip_prbLA] = bip[bip_drbLA];//velocity
            bip[bip_drbLC] = bip[bip_prbLB]-bip[bip_drbLB]; bip[bip_prbLB] = bip[bip_drbLB];//acceleration
            bip[bip_drbLD] = bip[bip_prbLC]-bip[bip_drbLC]; bip[bip_prbLC] = bip[bip_drbLC];//jerk
            bip_dvE = bip[bip_prbLD]-bip[bip_drbLD]; bip[bip_prbLD] = bip[bip_drbLD];//snap
            inputSampleL *= (1.0+(fabs(bip[bip_drbLC])*0.0618)+(fabs(bip[bip_drbLD])*-0.05982)+(fabs(bip_dvE)*0.0206));
        }
        inputSampleL -= rbSampleL*0.92;
        rbSampleR = (rbSampleR * (1.0-bezier[bezierRetroB]))+(inputSampleR*bezier[bezierRetroB]);
        if (fabs(rbSampleR)>1.18e-37) {
            bip_delta = inputSampleR; //delta can be just local and re-used
            inputSampleR *= rbSampleR*0.96;
            inputSampleR = ((inputSampleR*inputSampleR) * -0.166666666666666)*(inputSampleR*inputSampleR) + inputSampleR;
            inputSampleR /= rbSampleR*0.96;
            bip[bip_drbRA] = bip_delta - inputSampleR; // these are derivatives: raw clip is position
            bip[bip_drbRB] = bip[bip_prbRA]-bip[bip_drbRA]; bip[bip_prbRA] = bip[bip_drbRA];//velocity
            bip[bip_drbRC] = bip[bip_prbRB]-bip[bip_drbRB]; bip[bip_prbRB] = bip[bip_drbRB];//acceleration
            bip[bip_drbRD] = bip[bip_prbRC]-bip[bip_drbRC]; bip[bip_prbRC] = bip[bip_drbRC];//jerk
            bip_dvE = bip[bip_prbRD]-bip[bip_drbRD]; bip[bip_prbRD] = bip[bip_drbRD];//snap
            inputSampleR *= (1.0+(fabs(bip[bip_drbRC])*0.0618)+(fabs(bip[bip_drbRD])*-0.05982)+(fabs(bip_dvE)*0.0206));
        }
        inputSampleR -= rbSampleR*0.92;
        //end RetroBass
        
        //begin Trim
        if (bezier[bezierMore] != 1.0) {inputSampleL *= bezier[bezierMore]; inputSampleR *= bezier[bezierMore];}
        //end Trim
        
        //begin Dynamics4
        double dryCompL = inputSampleL;
        double dryCompR = inputSampleR;
        inputSampleL *= (bezComp[bez_comp]/bezier[bezierThresh]);
        inputSampleR *= (bezComp[bez_comp]/bezier[bezierThresh]);
        double ctrl = fmin(highestSample*bezier[bezierMore],sqrt(bezier[bezierThresh])*bezComp[bez_comp]*0.6180339887498949);
        bezComp[bez_min] = fmax(bezComp[bez_min]-sloRez,ctrl);
        bezComp[bez_Ctrl] += (bezComp[bez_min] * bezRez);
        bezComp[bez_cycle] += bezRez;
        if (bezComp[bez_cycle] > bezTrim) {bezComp[bez_cycle] = 0.0;
            bezComp[bez_C] = bezComp[bez_B]; bezComp[bez_B] = bezComp[bez_A];
            bezComp[bez_A] = bezComp[bez_Ctrl]; bezComp[bez_Ctrl] = 0.0;}
        double X = bezComp[bez_cycle];
        bezComp[bez_comp] = bezComp[bez_B]+(bezComp[bez_C]*(1.0-X)*(1.0-X))+(bezComp[bez_B]*2.0*(1.0-X)*X)+(bezComp[bez_A]*X*X);
        bezComp[bez_comp] = ((1.0-(fmin(bezComp[bez_comp],0.9999))));
        inputSampleL = inputSampleL*(1.0-bezier[bezierRatio])*bezComp[bez_comp]*bezier[bezierThresh];
        inputSampleL += dryCompL*bezier[bezierRatio]*(1.0-(bezComp[bez_comp]*(1.0-bezier[bezierRatio])));
        inputSampleR = inputSampleR*(1.0-bezier[bezierRatio])*bezComp[bez_comp]*bezier[bezierThresh];
        inputSampleR += dryCompR*bezier[bezierRatio]*(1.0-(bezComp[bez_comp]*(1.0-bezier[bezierRatio])));
        //end Dynamics4
        
        //begin TapeHack
        inputSampleL *= bezier[bezierMore];
        bip_delta = inputSampleL; //delta can be just local and re-used
        inputSampleL = fmax(fmin(inputSampleL,2.305929007734908),-2.305929007734908);
        double addtwo = inputSampleL * inputSampleL;
        double empower = inputSampleL * addtwo; // inputSample to the third power
        inputSampleL -= (empower / 6.0);
        empower *= addtwo; // to the fifth power
        inputSampleL += (empower / 69.0);
        empower *= addtwo; //seventh
        inputSampleL -= (empower / 2530.08);
        empower *= addtwo; //ninth
        inputSampleL += (empower / 224985.6);
        empower *= addtwo; //eleventh
        inputSampleL -= (empower / 9979200.0f);
        //this is a degenerate form of a Taylor Series to approximate sin()
        bip[bip_dvAA] = bip_delta - inputSampleL; // these are derivatives: raw clip is position
        bip[bip_dvAB] = bip[bip_pvAA]-bip[bip_dvAA]; bip[bip_pvAA] = bip[bip_dvAA];//velocity
        bip[bip_dvAC] = bip[bip_pvAB]-bip[bip_dvAB]; bip[bip_pvAB] = bip[bip_dvAB];//acceleration
        bip[bip_dvAD] = bip[bip_pvAC]-bip[bip_dvAC]; bip[bip_pvAC] = bip[bip_dvAC];//jerk
        bip_dvE = bip[bip_pvAD]-bip[bip_dvAD]; bip[bip_pvAD] = bip[bip_dvAD];//snap
        inputSampleL *= (1.0+(fabs(bip[bip_dvAC])*0.0618)+(fabs(bip[bip_dvAD])*-0.05982)+(fabs(bip_dvE)*0.0206));
        
        inputSampleR *= bezier[bezierMore];
        bip_delta = inputSampleR; //delta can be just local and re-used
        inputSampleR = fmax(fmin(inputSampleR,2.305929007734908),-2.305929007734908);
        addtwo = inputSampleR * inputSampleR;
        empower = inputSampleR * addtwo; // inputSample to the third power
        inputSampleR -= (empower / 6.0);
        empower *= addtwo; // to the fifth power
        inputSampleR += (empower / 69.0);
        empower *= addtwo; //seventh
        inputSampleR -= (empower / 2530.08);
        empower *= addtwo; //ninth
        inputSampleR += (empower / 224985.6);
        empower *= addtwo; //eleventh
        inputSampleR -= (empower / 9979200.0f);
        //this is a degenerate form of a Taylor Series to approximate sin()
        bip[bip_dvBA] = bip_delta - inputSampleR; // these are derivatives: raw clip is position
        bip[bip_dvBB] = bip[bip_pvBA]-bip[bip_dvBA]; bip[bip_pvBA] = bip[bip_dvBA];//velocity
        bip[bip_dvBC] = bip[bip_pvBB]-bip[bip_dvBB]; bip[bip_pvBB] = bip[bip_dvBB];//acceleration
        bip[bip_dvBD] = bip[bip_pvBC]-bip[bip_dvBC]; bip[bip_pvBC] = bip[bip_dvBC];//jerk
        bip_dvE = bip[bip_pvBD]-bip[bip_dvBD]; bip[bip_pvBD] = bip[bip_dvBD];//snap
        inputSampleR *= (1.0+(fabs(bip[bip_dvBC])*0.0618)+(fabs(bip[bip_dvBD])*-0.05982)+(fabs(bip_dvE)*0.0206));
        //end TapeHack
        
        //begin MidBump
        double mbpSample = inputSampleL; //we need a clean reference
        inputSampleL *= bezier[bezierMbpPad];
        if (oversample) {
            mbp[mbp_highNL] = bezier[bezierHighF]*mbp[mbp_highOL] + mbp[mbp_highNL];
            mbp[mbp_highOL] = bezier[bezierHighF]*(bezier[bezierHighQ]*(mbp[mbp_highLastL]+mbpSample)*0.5)-mbp[mbp_highNL]-(bezier[bezierHighQ]*mbp[mbp_highOL]) + mbp[mbp_highOL];
            mbp[mbp_highAL] = 0.5*mbp[mbp_highAL] + mbp[mbp_highOL];
            mbp[mbp_highBL] = 0.5*mbp[mbp_highBL] + mbp[mbp_highAL];
            mbp[mbp_highCL] = 0.5*mbp[mbp_highCL] + mbp[mbp_highBL];
            mbp[mbp_highLastL] = mbpSample;
        }
        mbp[mbp_highNL] = bezier[bezierHighF]*mbp[mbp_highOL] + mbp[mbp_highNL];
        mbp[mbp_highOL] = bezier[bezierHighF]*(bezier[bezierHighQ]*mbpSample)-mbp[mbp_highNL]-(bezier[bezierHighQ]*mbp[mbp_highOL]) + mbp[mbp_highOL];
        mbp[mbp_highAL] = 0.5*mbp[mbp_highAL] + mbp[mbp_highOL];
        mbp[mbp_highBL] = 0.5*mbp[mbp_highBL] + mbp[mbp_highAL];
        mbp[mbp_highCL] = 0.5*mbp[mbp_highCL] + mbp[mbp_highBL];
        inputSampleL = mbp[mbp_highCL]*bezier[bezierHigh] + inputSampleL;
        mbp[mbp_midNL] = bezier[bezierMidF]*mbp[mbp_midOL] + mbp[mbp_midNL]; //mid peak
        mbp[mbp_midOL] = bezier[bezierMidF]*(bezier[bezierMidQ]*mbpSample)-mbp[mbp_midNL]-(bezier[bezierMidQ]*mbp[mbp_midOL]) + mbp[mbp_midOL];
        mbp[mbp_midAL] = 0.5*mbp[mbp_midAL] + mbp[mbp_midOL];
        mbp[mbp_midBL] = 0.5*mbp[mbp_midBL] + mbp[mbp_midAL];
        mbp[mbp_midCL] = 0.5*mbp[mbp_midCL] + mbp[mbp_midBL];
        mbp[mbp_midDL] = 0.5*mbp[mbp_midDL] + mbp[mbp_midCL];
        inputSampleL = mbp[mbp_midDL]*bezier[bezierHmid] + inputSampleL;
        mbp[mbp_lowNL] = bezier[bezierLowF]*mbp[mbp_lowOL] + mbp[mbp_lowNL]; //low peak
        mbp[mbp_lowOL] = bezier[bezierLowF]*(bezier[bezierLowQ]*mbpSample)-mbp[mbp_lowNL]-(bezier[bezierLowQ]*mbp[mbp_lowOL]) + mbp[mbp_lowOL];
        mbp[mbp_lowAL] = 0.5*mbp[mbp_lowAL] + mbp[mbp_lowOL];
        mbp[mbp_lowBL] = 0.5*mbp[mbp_lowBL] + mbp[mbp_lowAL];
        mbp[mbp_lowCL] = 0.5*mbp[mbp_lowCL] + mbp[mbp_lowBL];
        mbp[mbp_lowDL] = 0.5*mbp[mbp_lowDL] + mbp[mbp_lowCL];
        mbp[mbp_lowEL] = 0.5*mbp[mbp_lowEL] + mbp[mbp_lowDL];
        inputSampleL = mbp[mbp_lowEL]*bezier[bezierLow] + inputSampleL;
        
        mbpSample = inputSampleR; //we need a clean reference
        inputSampleR *= bezier[bezierMbpPad];
        if (oversample) {
            mbp[mbp_highNR] = bezier[bezierHighF]*mbp[mbp_highOR] + mbp[mbp_highNR];
            mbp[mbp_highOR] = bezier[bezierHighF]*(bezier[bezierHighQ]*(mbp[mbp_highLastR]+mbpSample)*0.5)-mbp[mbp_highNR]-(bezier[bezierHighQ]*mbp[mbp_highOR]) + mbp[mbp_highOR];
            mbp[mbp_highAR] = 0.5*mbp[mbp_highAR] + mbp[mbp_highOR];
            mbp[mbp_highBR] = 0.5*mbp[mbp_highBR] + mbp[mbp_highAR];
            mbp[mbp_highCR] = 0.5*mbp[mbp_highCR] + mbp[mbp_highBR];
            mbp[mbp_highLastR] = mbpSample;
        }
        mbp[mbp_highNR] = bezier[bezierHighF]*mbp[mbp_highOR] + mbp[mbp_highNR];
        mbp[mbp_highOR] = bezier[bezierHighF]*(bezier[bezierHighQ]*mbpSample)-mbp[mbp_highNR]-(bezier[bezierHighQ]*mbp[mbp_highOR]) + mbp[mbp_highOR];
        mbp[mbp_highAR] = 0.5*mbp[mbp_highAR] + mbp[mbp_highOR];
        mbp[mbp_highBR] = 0.5*mbp[mbp_highBR] + mbp[mbp_highAR];
        mbp[mbp_highCR] = 0.5*mbp[mbp_highCR] + mbp[mbp_highBR];
        inputSampleR = mbp[mbp_highCR]*bezier[bezierHigh] + inputSampleR;
        mbp[mbp_midNR] = bezier[bezierMidF]*mbp[mbp_midOR] + mbp[mbp_midNR]; //mid peak
        mbp[mbp_midOR] = bezier[bezierMidF]*(bezier[bezierMidQ]*mbpSample)-mbp[mbp_midNR]-(bezier[bezierMidQ]*mbp[mbp_midOR]) + mbp[mbp_midOR];
        mbp[mbp_midAR] = 0.5*mbp[mbp_midAR] + mbp[mbp_midOR];
        mbp[mbp_midBR] = 0.5*mbp[mbp_midBR] + mbp[mbp_midAR];
        mbp[mbp_midCR] = 0.5*mbp[mbp_midCR] + mbp[mbp_midBR];
        mbp[mbp_midDR] = 0.5*mbp[mbp_midDR] + mbp[mbp_midCR];
        inputSampleR = mbp[mbp_midDR]*bezier[bezierHmid] + inputSampleR;
        mbp[mbp_lowNR] = bezier[bezierLowF]*mbp[mbp_lowOR] + mbp[mbp_lowNR]; //low peak
        mbp[mbp_lowOR] = bezier[bezierLowF]*(bezier[bezierLowQ]*mbpSample)-mbp[mbp_lowNR]-(bezier[bezierLowQ]*mbp[mbp_lowOR]) + mbp[mbp_lowOR];
        mbp[mbp_lowAR] = 0.5*mbp[mbp_lowAR] + mbp[mbp_lowOR];
        mbp[mbp_lowBR] = 0.5*mbp[mbp_lowBR] + mbp[mbp_lowAR];
        mbp[mbp_lowCR] = 0.5*mbp[mbp_lowCR] + mbp[mbp_lowBR];
        mbp[mbp_lowDR] = 0.5*mbp[mbp_lowDR] + mbp[mbp_lowCR];
        mbp[mbp_lowER] = 0.5*mbp[mbp_lowER] + mbp[mbp_lowDR];
        inputSampleR = mbp[mbp_lowER]*bezier[bezierLow] + inputSampleR;
        //end MidBump
        
        inputSampleL *= bezier[bezierGainL];
        inputSampleR *= bezier[bezierGainR];
        //applies pan section, and smoothed fader gain
        
        if (pluginMode <= 0.5) {
            double dryL = inputSampleL;
            if (inputSampleL > 1.0) inputSampleL = 1.0;
            else if (inputSampleL > 0.0) inputSampleL = -expm1((log1p(-inputSampleL) * 1.618033988749895));
            if (inputSampleL < -1.0) inputSampleL = -1.0;
            else if (inputSampleL < 0.0) inputSampleL = expm1((log1p(inputSampleL) * 1.618033988749895));
            bip[bip_dvLA] = dryL - inputSampleL; // these are derivatives: raw clip is position
            bip[bip_dvLB] = bip[bip_pvLA]-bip[bip_dvLA]; bip[bip_pvLA] = bip[bip_dvLA];//velocity
            bip[bip_dvLC] = bip[bip_pvLB]-bip[bip_dvLB]; bip[bip_pvLB] = bip[bip_dvLB];//acceleration
            bip[bip_dvLD] = bip[bip_pvLC]-bip[bip_dvLC]; bip[bip_pvLC] = bip[bip_dvLC];//jerk
            bip_dvE = bip[bip_pvLD]-bip[bip_dvLD]; bip[bip_pvLD] = bip[bip_dvLD];//snap
            inputSampleL *= (1.0+(fabs(bip[bip_dvLC])*0.0618)+(fabs(bip[bip_dvLD])*-0.05982)+(fabs(bip_dvE)*0.0206));
            
            double dryR = inputSampleR;
            if (inputSampleR > 1.0) inputSampleR = 1.0;
            else if (inputSampleR > 0.0) inputSampleR = -expm1((log1p(-inputSampleR) * 1.618033988749895));
            if (inputSampleR < -1.0) inputSampleR = -1.0;
            else if (inputSampleR < 0.0) inputSampleR = expm1((log1p(inputSampleR) * 1.618033988749895));
            bip[bip_dvRA] = dryR - inputSampleR; // these are derivatives: raw clip is position
            bip[bip_dvRB] = bip[bip_pvRA]-bip[bip_dvRA]; bip[bip_pvRA] = bip[bip_dvRA];//velocity
            bip[bip_dvRC] = bip[bip_pvRB]-bip[bip_dvRB]; bip[bip_pvRB] = bip[bip_dvRB];//acceleration
            bip[bip_dvRD] = bip[bip_pvRC]-bip[bip_dvRC]; bip[bip_pvRC] = bip[bip_dvRC];//jerk
            bip_dvE = bip[bip_pvRD]-bip[bip_dvRD]; bip[bip_pvRD] = bip[bip_dvRD];//snap
            inputSampleR *= (1.0+(fabs(bip[bip_dvRC])*0.0618)+(fabs(bip[bip_dvRD])*-0.05982)+(fabs(bip_dvE)*0.0206));
            
            if (pluginMode > 0.0f) {
                inputSampleL = (inputSampleL*(1.0-(pluginMode*2.0)))+(dryL*(pluginMode*2.0));
                inputSampleR = (inputSampleR*(1.0-(pluginMode*2.0)))+(dryR*(pluginMode*2.0));
            }
        } //engage pluginMode, channel version

        //begin 64 bit stereo floating point dither
        //int expon; frexp((double)inputSampleL, &expon);
        fpdL ^= fpdL << 13; fpdL ^= fpdL >> 17; fpdL ^= fpdL << 5;
        //inputSampleL += ((double(fpdL)-uint32_t(0x7fffffff)) * 3.553e-44l * pow(2,expon+62));
        //frexp((double)inputSampleR, &expon);
        fpdR ^= fpdR << 13; fpdR ^= fpdR >> 17; fpdR ^= fpdR << 5;
        //inputSampleR += ((double(fpdR)-uint32_t(0x7fffffff)) * 3.553e-44l * pow(2,expon+62));
        //end 64 bit stereo floating point dither
        
        *outL = inputSampleL;
        *outR = inputSampleR;
    }
}
