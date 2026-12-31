#pragma once

#include <JuceHeader.h>
#include "SharedThemeStore.h"
#include "CrusherSequencer.h"
#include "CrusherEnvelope.h"
#include "SequencerTrigger.h"
#include "HumpDSP/Distortion.h"
#include "HumpDSP/Filter.h"
#include "CrusherFilterModes.h"
#include "HumpDSP/Compressor.h"
#include "HumpDSP/ParamRamp.h"
#include "CrusherAmpSim.h"
#include "CrusherAsym.h"
#include "CrusherBumpy.h"
#include "CrusherComb.h"
#include "CrusherCrackle.h"
#include "CrusherCodec.h"
#include "CrusherVocal.h"
#include "CrusherCascade.h"
#include "CrusherSampler.h"
#include "CrusherNoise.h"
#include "CrusherDiodeClip.h"
#include "CrusherFresh.h"
#include "CrusherFuzz.h"
#include "CrusherHardClip.h"
#include "CrusherHump.h"
#include "CrusherLightning.h"
#include "CrusherLoFi.h"
#include "CrusherPixelated.h"
#include "CrusherRazor.h"
#include "CrusherRectify.h"
#include "CrusherSamurai.h"
#include "CrusherSaturation.h"
#include "CrusherSoftClip.h"
#include "CrusherStressed.h"
#include "CrusherTube.h"
#include "CrusherGraphicEQ.h"
#include <array>
#include <atomic>
#include <cstdint>
#include <optional>

class CrusherAudioProcessor final : public juce::AudioProcessor, private juce::Timer
{
public:
    // Global message-thread theme, independent of host/preset state.
    templateTheme::Palette& componentPalette() noexcept { return sharedTheme().palette; }
    juce::File& componentThemeFile() noexcept { return sharedTheme().association; }
    const juce::File& componentThemeSettings() const noexcept { return sharedTheme().settings; }
    void componentThemeChanged() { sharedTheme().changed(); }
    void flushComponentTheme() { sharedTheme().flush(); }
    void serviceComponentTheme(bool forcePoll=false) { sharedTheme().service(forcePoll); }
    std::uint64_t componentThemeRevision() const noexcept { return sharedTheme().revision(); }
    CrusherAudioProcessor();
    ~CrusherAudioProcessor() override;
    using juce::AudioProcessor::processBlockBypassed;
    void processBlockBypassed(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    using juce::AudioProcessor::processBlock;
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    bool isBusesLayoutSupported(const BusesLayout&) const override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }
    const juce::String getName() const override { return JucePlugin_Name; }
    bool acceptsMidi() const override { return true; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    juce::AudioProcessorParameter* getBypassParameter() const override
    {
        return parameters.getParameter("bypass");
    }
    double getTailLengthSeconds() const override { return 0.0; }
    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram(int) override {}
    const juce::String getProgramName(int) override { return {}; }
    void changeProgramName(int, const juce::String&) override {}
    void getStateInformation(juce::MemoryBlock&) override;
    void setStateInformation(const void*, int) override;

    // MIDI learn is independent of preset state. All mapping edits and host
    // notifications run on the message thread; audio only captures CC bytes.
    bool isMidiLearnTarget(const juce::String& id) const;
    void nudgeSequencerPattern(bool gates, int displacement, int bank = 0);
    static juce::Array<juce::File> listUserSequences();
    int getSelectedWaveform(int bank = 0) const { const juce::ScopedLock lock(midiStateLock); return selectedWaveforms[static_cast<size_t>(bank)]; }
    juce::File getSelectedUserSequence(int bank = 0) const { const juce::ScopedLock lock(midiStateLock); return selectedUserSequences[static_cast<size_t>(bank)]; }
    void selectWaveform(int index, bool force = false, int bank = 0);
    bool selectUserSequence(const juce::File&, bool force = false, int bank = 0);
    int getEditorZoomPercent() const noexcept { return editorZoomPercent.load(); }
    void setEditorZoomPercent(int percent) noexcept { editorZoomPercent.store(juce::jlimit(75, 300, percent)); }
    void armMidiLearn(const juce::String& id);
    void cancelMidiLearn();
    void clearMidiLearn(const juce::String& id);
    int getMidiLearnCC(const juce::String& id) const;
    juce::String getArmedMidiLearn() const
    {
        const juce::ScopedLock lock(midiStateLock);
        return midiArmedId;
    }
    // Constructed before APVTS; display callbacks use the rate of this instance.
    std::atomic<double> displaySampleRate { 44100.0 };
    juce::AudioProcessorValueTreeState parameters;
    juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();
    static juce::File getDataDirectory();
    static juce::File getSettingsDirectory();
    static juce::File getPresetsDirectory();
    static juce::File getSequencesDirectory();
    juce::Result savePresetToFile(const juce::File&);
    juce::Result loadPresetFromFile(const juce::File&);
    juce::File getCurrentPresetFile() const;
    std::optional<float> getSavedParameterValue(
        const juce::String& parameterId) const;
    struct SequencerDisplaySteps { int sequence; int gate; };
    SequencerDisplaySteps getSequencerDisplaySteps(int bank) const noexcept
    {
        const auto snapshot = sequencerDisplaySteps.load(std::memory_order_relaxed);
        return { static_cast<int>((snapshot >> (6 * bank)) & 63u) - 1,
                 static_cast<int>((snapshot >> 18) & 63u) - 1 };
    }
    int assignedSequencerBank(int targetChoice) const noexcept;
    dca::targetOwnership::DropPlan planSequencerTargetDrop(int targetChoice, int bank) const noexcept;
    bool commitSequencerTargetDrop(int targetChoice, int bank, dca::targetOwnership::Location expectedOwner);
    void randomiseSequencerTargets(int bank);
    void removeSequencerTarget(int bank, int slot);
    juce::Colour sequencerColour(int bank) const noexcept
    { return templateTheme::colour(sharedTheme().palette, templateTheme::sequencerRole(bank)); }
    std::optional<float> getSequencerAnimatedNormalised(
        const juce::String& parameterId) const noexcept;
    int getEditorLowerPanelState() const noexcept { return editorLowerPanelState.load(std::memory_order_relaxed); }
    void setEditorLowerPanelState(int state) noexcept
    {
        editorLowerPanelState.store(state >= 0 && state < 4 * crusher::sequencer::bankCount ? state : -1, std::memory_order_relaxed);
    }
    bool addEnvelopeTarget(int choice);
    void removeEnvelopeTarget(int slot);
    bool isEnvelopeTargetAssigned(int choice) const noexcept { return isEnvelopeChoiceAssigned(choice); }
    juce::Colour envelopeColour() const noexcept { return templateTheme::colour(sharedTheme().palette, templateTheme::envelopeTrace); }
    std::array<std::uint32_t, crusher::envelope::historySize> envelopeDisplay() const noexcept;
    bool isEnvelopeEffective() const noexcept
    {
        const auto stamp=lastProcessBlockMs.load(std::memory_order_relaxed);
        return !lastCallbackWasBypassed.load(std::memory_order_relaxed) && effectiveEnvelopeEnabled.load(std::memory_order_relaxed) && stamp!=0
            && juce::Time::getMillisecondCounter()-stamp<=250u;
    }
    bool isEnvelopeExternalSelected() const noexcept
    {
        const auto stamp = lastProcessBlockMs.load(std::memory_order_relaxed);
        if (stamp == 0 || juce::Time::getMillisecondCounter() - stamp > 250u
            || lastCallbackWasBypassed.load(std::memory_order_relaxed))
            return load(envControls[7]) >= 0.5f;
        return envExternalSelected.load(std::memory_order_relaxed);
    }
    bool isEnvelopeExternalAvailable() const noexcept { return envExternalAvailable.load(std::memory_order_relaxed); }
    bool assignEnvelopeTarget(const juce::String& parameterId);
    bool clearEnvelopeTarget(const juce::String& parameterId);
    void clearAllEnvelopeTargets();
    bool isEnvelopeTargetAssigned(const juce::String& parameterId) const noexcept;
    int getEnvelopeAssignmentCount() const noexcept;
    static constexpr int getEnvelopeTargetLimit() noexcept { return envelopeSlotCount; }
    float getEnvelopeMeter() const noexcept
    { return envelopeMeter.load(std::memory_order_relaxed); }

private:
    std::atomic<int> editorLowerPanelState { -1 };
    static templateTheme::SharedThemeStore& sharedTheme();
    static constexpr int midiCCCount = 120; // Channel-mode CCs 120–127 are reserved.
    std::array<std::atomic<std::uint64_t>, midiCCCount> midiIncoming {};
    // First captured position for a restored mapping, even if several CCs
    // arrive before the first timer update. Published before midiIncoming.
    static_assert(std::atomic<int>::is_always_lock_free, "MIDI capture must be lock-free");
    std::array<std::atomic<int>, midiCCCount> midiFirstValue {};
    std::array<std::uint64_t, midiCCCount> midiConsumed {};

    // Mapping state is per processor instance, never shared on disk. Host state
    // callbacks can run outside the message thread; capture never takes this lock.
    mutable juce::CriticalSection midiStateLock;
    std::array<juce::String, midiCCCount> midiMapping {};
    // The audio producer acknowledges a restore before publishing fresh CCs.
    // Old pending events must not reach newly restored assignments.
    std::atomic<unsigned int> midiCaptureGeneration { 0 };
    std::atomic<unsigned int> midiCaptureAcknowledged { 0 };
    static_assert(std::atomic<unsigned int>::is_always_lock_free, "MIDI capture must be lock-free");
    std::atomic<std::uint64_t> midiLatest { 0 };
    std::atomic<bool> midiCaptureEnabled { false };
    std::uint64_t midiSerial = 0; // Audio thread only.
    std::uint64_t midiArmAfter = 0;
    std::uint64_t midiLastDrained = 0;
    juce::String midiArmedId;
    void captureMidiCC(const juce::MidiBuffer&) noexcept;
    void timerCallback() override;
    void updateMidiCapture();
    void writeMidiMappingsToState(juce::ValueTree&) const;
    void restoreMidiMappingsFromState(juce::ValueTree&);
    void notifyMidiMappingChanged();
    std::atomic<int> editorZoomPercent { 100 };
    void ensureFactoryInitPreset();
    void loadDefaultInterfacePreferences();
    void stripInstanceProperties(juce::ValueTree&);
    void dispatchMidiValue(const juce::String&, int);
    std::array<int, crusher::sequencer::bankCount> selectedWaveforms { 4, 4, 4 };
    std::array<juce::File, crusher::sequencer::bankCount> selectedUserSequences;
    static constexpr int stateSchemaVersion = 5;
    static constexpr int channelCount = 2;
    static constexpr int distortionTypeCount = 25;
    static constexpr int envelopeSlotCount = 16;
    static constexpr int humpDistortionType = 17;

    using LinearSmoother = juce::SmoothedValue<
        float, juce::ValueSmoothingTypes::Linear>;

    struct ParameterPointers
    {
        std::atomic<float>* distortionType = nullptr;
        std::atomic<float>* distortionEnabled = nullptr;
        std::atomic<float>* ampCabinet = nullptr;
        std::atomic<float>* distMode = nullptr;
        std::atomic<float>* distOutput = nullptr;
        std::atomic<float>* ampSoftClip = nullptr;
        std::atomic<float>* ampTopBoost = nullptr;
        std::atomic<float>* ampBias = nullptr;
        std::atomic<float>* bumpyRipple = nullptr;
        std::atomic<float>* bumpyRate = nullptr;
        std::atomic<float>* bumpyContour = nullptr;
        std::atomic<float>* bumpyBias = nullptr;
        std::atomic<float>* bumpyTone = nullptr;
        std::atomic<float>* combTime = nullptr;
        std::atomic<float>* combFeedback = nullptr;
        std::atomic<float>* combDamp = nullptr;
        std::atomic<float>* combSpread = nullptr;
        std::atomic<float>* combTone = nullptr;
        std::atomic<float>* crackleDensity = nullptr;
        std::atomic<float>* crackleBurst = nullptr;
        std::atomic<float>* crackleDecay = nullptr;
        std::atomic<float>* crackleGrit = nullptr;
        std::atomic<float>* crackleTone = nullptr;
        std::atomic<float>* diodeInputHP = nullptr;
        std::atomic<float>* diodeEnvelope = nullptr;
        std::atomic<float>* diodeShape = nullptr;
        std::atomic<float>* diodeOutputHP = nullptr;
        std::atomic<float>* diodeOutputLP = nullptr;
        std::atomic<float>* codecMode = nullptr;
        std::atomic<float>* codecRate = nullptr;
        std::atomic<float>* codecBits = nullptr;
        std::atomic<float>* codecDamage = nullptr;
        std::atomic<float>* codecTone = nullptr;
        std::atomic<float>* vocalCharacter = nullptr;
        std::atomic<float>* vocalBody = nullptr;
        std::atomic<float>* vocalPresence = nullptr;
        std::atomic<float>* vocalBite = nullptr;
        std::atomic<float>* vocalSmooth = nullptr;
        std::atomic<float>* cascadeStages = nullptr;
        std::atomic<float>* cascadeVariation = nullptr;
        std::atomic<float>* cascadeEmphasis = nullptr;
        std::atomic<float>* cascadeBias = nullptr;
        std::atomic<float>* cascadePunch = nullptr;
        std::atomic<float>* samplerModel = nullptr;
        std::atomic<float>* samplerRate = nullptr;
        std::atomic<float>* samplerBits = nullptr;
        std::atomic<float>* samplerColour = nullptr;
        std::atomic<float>* samplerPunch = nullptr;
        std::atomic<float>* noiseAttack = nullptr;
        std::atomic<float>* noiseRelease = nullptr;
        std::atomic<float>* noiseDynamics = nullptr;
        std::atomic<float>* noiseTone = nullptr;
        std::atomic<float>* noiseWidth = nullptr;
        std::atomic<float>* loFiRate = nullptr;
        std::atomic<float>* loFiBits = nullptr;
        std::atomic<float>* loFiClip = nullptr;
        std::atomic<float>* loFiRectify = nullptr;
        std::atomic<float>* loFiNoise = nullptr;
        std::atomic<float>* loFiPreAA = nullptr;
        std::atomic<float>* loFiPostAA = nullptr;
        std::atomic<float>* lightningSpark = nullptr;
        std::atomic<float>* lightningReact = nullptr;
        std::atomic<float>* lightningClip = nullptr;
        std::atomic<float>* lightningEdge = nullptr;
        std::atomic<float>* lightningTone = nullptr;
        std::atomic<float>* pixelatedRate = nullptr;
        std::atomic<float>* pixelatedBits = nullptr;
        std::atomic<float>* pixelatedDither = nullptr;
        std::atomic<float>* pixelatedJitter = nullptr;
        std::atomic<float>* pixelatedTone = nullptr;
        std::atomic<float>* rectifyWave = nullptr;
        std::atomic<float>* rectifyBias = nullptr;
        std::atomic<float>* rectifyCurve = nullptr;
        std::atomic<float>* rectifyFold = nullptr;
        std::atomic<float>* rectifyTone = nullptr;
        std::atomic<float>* softClipThreshold = nullptr;
        std::atomic<float>* softClipKnee = nullptr;
        std::atomic<float>* softClipBias = nullptr;
        std::atomic<float>* softClipBody = nullptr;
        std::atomic<float>* softClipTone = nullptr;
        std::atomic<float>* tubeBias = nullptr;
        std::atomic<float>* tubeHeat = nullptr;
        std::atomic<float>* tubeSag = nullptr;
        std::atomic<float>* tubeBody = nullptr;
        std::atomic<float>* tubeTone = nullptr;
        std::atomic<float>* stressedPress = nullptr;
        std::atomic<float>* stressedFold = nullptr;
        std::atomic<float>* stressedTension = nullptr;
        std::atomic<float>* stressedBias = nullptr;
        std::atomic<float>* stressedTone = nullptr;
        std::atomic<float>* saturationCurve = nullptr;
        std::atomic<float>* saturationBias = nullptr;
        std::atomic<float>* saturationWarm = nullptr;
        std::atomic<float>* saturationBody = nullptr;
        std::atomic<float>* saturationTone = nullptr;
        std::atomic<float>* samuraiEdge = nullptr;
        std::atomic<float>* samuraiGate = nullptr;
        std::atomic<float>* samuraiBlade = nullptr;
        std::atomic<float>* samuraiRing = nullptr;
        std::atomic<float>* samuraiTone = nullptr;
        std::atomic<float>* razorEdge = nullptr;
        std::atomic<float>* razorFreq = nullptr;
        std::atomic<float>* razorRing = nullptr;
        std::atomic<float>* razorBite = nullptr;
        std::atomic<float>* razorTone = nullptr;
        std::atomic<float>* freshFrequency = nullptr;
        std::atomic<float>* freshExcite = nullptr;
        std::atomic<float>* freshAir = nullptr;
        std::atomic<float>* freshSaturation = nullptr;
        std::atomic<float>* freshTone = nullptr;
        std::atomic<float>* fuzzGate = nullptr;
        std::atomic<float>* fuzzBias = nullptr;
        std::atomic<float>* fuzzClip = nullptr;
        std::atomic<float>* fuzzBody = nullptr;
        std::atomic<float>* fuzzTone = nullptr;
        std::atomic<float>* hardClipThreshold = nullptr;
        std::atomic<float>* hardClipBias = nullptr;
        std::atomic<float>* hardClipKnee = nullptr;
        std::atomic<float>* hardClipFold = nullptr;
        std::atomic<float>* hardClipTone = nullptr;
        std::atomic<float>* asymBias = nullptr;
        std::atomic<float>* asymSkew = nullptr;
        std::atomic<float>* asymShape = nullptr;
        std::atomic<float>* asymTone = nullptr;
        std::atomic<float>* eqEnabled = nullptr;
        std::atomic<float>* eqMode = nullptr;
        std::array<std::atomic<float>*, crusher::eq::bandCount> eqFrequency {};
        std::array<std::atomic<float>*, crusher::eq::bandCount> eqGain {};
        std::array<std::atomic<float>*, crusher::eq::bandCount> eqQ {};
        std::array<std::atomic<float>*, crusher::eq::bandCount> eqShape {};
        std::atomic<float>* mech = nullptr;
        std::atomic<float>* tube = nullptr;
        std::atomic<float>* humpBody = nullptr;
        std::atomic<float>* humpBias = nullptr;
        std::atomic<float>* humpFold = nullptr;
        std::atomic<float>* humpTone = nullptr;
        std::atomic<float>* filterEnabled = nullptr;
        std::atomic<float>* filterCutoff = nullptr;
        std::atomic<float>* filterResonance = nullptr;
        std::atomic<float>* filterShape = nullptr;
        std::atomic<float>* envEnabled = nullptr;
        std::atomic<float>* envSensitivity = nullptr;
        std::atomic<float>* envAttack = nullptr;
        std::atomic<float>* envRelease = nullptr;
        std::atomic<float>* envDepth = nullptr;
        std::array<std::atomic<float>*, envelopeSlotCount> envTargets {};
        std::atomic<float>* compEnabled = nullptr;
        std::atomic<float>* compAmount = nullptr;
        std::atomic<float>* compPhat = nullptr;
        std::atomic<float>* drive = nullptr;
        std::atomic<float>* mix = nullptr;
        std::atomic<float>* output = nullptr;
        std::atomic<float>* bypass = nullptr;
        std::atomic<float>* sequencerEnabled = nullptr;
        std::atomic<float>* sequencerHostSync = nullptr;
        std::atomic<float>* sequencerRate = nullptr;
        std::atomic<float>* sequencerStart = nullptr;
        std::atomic<float>* sequencerEnd = nullptr;
        std::atomic<float>* sequencerDirection = nullptr;
        std::atomic<float>* sequencerDirectionMode = nullptr;
        std::atomic<float>* sequencerBipolar = nullptr;
        std::atomic<float>* sequencerUnipolarNegative = nullptr;
        std::atomic<float>* sequencerAttack = nullptr;
        std::atomic<float>* sequencerRelease = nullptr;
        std::atomic<float>* sequencerPeak = nullptr;
        std::atomic<float>* sequencerMove = nullptr;
        std::atomic<float>* sequencerGateShortLength = nullptr;
        std::atomic<float>* sequencerGateLongLength = nullptr;
        std::atomic<float>* sequencerGateAttack = nullptr;
        std::atomic<float>* sequencerGateRelease = nullptr;
        std::atomic<float>* sequencerGateMode = nullptr;
        std::array<std::atomic<float>*, crusher::sequencer::stepCount>
            sequencerSteps {};
        std::array<std::atomic<float>*, crusher::sequencer::stepCount>
            sequencerGateSteps {};
        std::array<std::atomic<float>*, crusher::sequencer::targetSlotCount>
            sequencerTargets {};
        std::array<std::atomic<float>*, crusher::sequencer::targetSlotCount>
            sequencerTargetEnabled {};
        std::array<std::atomic<float>*, crusher::sequencer::targetSlotCount>
            sequencerTargetDepth {};
        std::array<std::atomic<float>*, crusher::sequencer::targetSlotCount> sequencerTargetPhase {};
    } raw;
    std::array<ParameterPointers, crusher::sequencer::bankCount - 1> extraBanks {};
    std::atomic<float>* masterSequencerEnabled = nullptr;
    const ParameterPointers& bankPointers(int bank) const noexcept
    { return bank == 0 ? raw : extraBanks[static_cast<size_t>(bank - 1)]; }

    void bindParameterPointers();
    crusher::sequencer::TargetLayout sequencerTargetLayout() const noexcept;
    static bool validateSequencerTargetState(const juce::ValueTree&);
    void setSequencerTargetValue(const juce::String& id, float value);

    void setSavedParameterState(const juce::ValueTree&);
    static float load(const std::atomic<float>*) noexcept;
    bool isSequencerTargetAssigned(int targetChoice) const noexcept;
    bool isEnvelopeChoiceAssigned(int targetChoice) const noexcept;
    float applySequencerFrames(int targetChoice, float baseValue,
        const std::array<crusher::sequencer::ModulationFrame, crusher::sequencer::bankCount>& frames, bool includeEnvelope = true, bool includeSequencer = true) const noexcept;

    float processDistortionType(float sample, float amount, int channel,
                                int distortionType) noexcept;
    float processRectifyDrive(float sample, float amount, int channel) noexcept;
    float processCrackleDrive(float sample, float amount, int channel) noexcept;
    float processLightningDrive(float sample, float amount, int channel) noexcept;
    float processAmpDrive(float sample, float amount, int channel) noexcept;
    float processBumpyDrive(float sample, float amount, int channel) noexcept;
    float processAsymmetricalDrive(float sample, float amount,
                                   int channel) noexcept;
    float processRazorDrive(float sample, float amount, int channel) noexcept;
    float processPixelatedDrive(float sample, float amount,
                                int channel) noexcept;
    float processCombDrive(float sample, float amount, int channel) noexcept;
    float processStressedDrive(float sample, float amount,
                               int channel) noexcept;
    float processSamuraiDrive(float sample, float amount, int channel) noexcept;
    float processFreshDrive(float sample, float amount, int channel) noexcept;
    float processHardClipDrive(float sample, float amount, int channel) noexcept;
    float processFuzzDrive(float sample, float amount, int channel) noexcept;
    void resetDistortionState() noexcept;
    static float nextNoiseSample(uint32_t& state) noexcept;
    static float sanitiseSample(float sample, float limit) noexcept;

    std::array<dca::sequencerTrigger::Clock, crusher::sequencer::bankCount> bankClocks {};
    dca::sequencerTrigger::MidiPhraseTracker midiPhrases;
    dca::sequencerTrigger::EnvelopeEdges envTriggerEdges;
    // Four six-bit fields (three banks and Gate); zero denotes no active step.
    std::atomic<std::uint32_t> sequencerDisplaySteps { 0 };
    std::array<crusher::sequencer::ModulationFrame, crusher::sequencer::bankCount> previousFrames {};
    crusher::sequencer::GateRouteEnvelopes sequencerGateEnvelopes;
    std::array<juce::RangedAudioParameter*, crusher::sequencer::targets.size()>
        sequencerTargetParameters {};
    std::array<int, crusher::sequencer::targets.size()> sequencerSelectorChoiceCounts {};
    mutable std::array<std::atomic<float>, crusher::sequencer::targets.size()>
        sequencerAnimatedNormalised {};

    double currentSampleRate = 44100.0;
    std::atomic<std::uint32_t> lastProcessBlockMs { 0 };
    std::atomic<bool> lastCallbackWasBypassed { false };
    crusher::envelope::Detector envDetector;
    std::array<std::atomic<float>*, 8> envControls {};
    std::array<std::atomic<float>*, crusher::envelope::slotCount> envDepths {}, envEnabledSlots {};
    std::array<float, crusher::sequencer::targets.size()+1> envAmounts {};
    std::array<std::atomic<std::uint32_t>, crusher::envelope::historySize> envHistory {};
    std::atomic<unsigned> envHistoryWrite { 0 };
    std::atomic<bool> envExternalAvailable { false }, envExternalSelected { false };
    unsigned envHistoryCounter = 0;
    float envBlockLevel = 0.0f, envDetectedPeak = 0.0f;
    // Audio-thread-only cache; invalidated on processing reset/sample rate change.
    std::array<float, 5> envCoefficientSettings { -1000, -1, -1, -1, -1 };
    float envGain = 1, envAttackCoefficient = 0, envReleaseCoefficient = 0;
    float envHPCoefficient = 0, envLPCoefficient = 0;
    bool envLastExternal = false, envWasActive = false;
    void resetEnvelopeState() noexcept;

    std::atomic<bool> effectiveEnvelopeEnabled { false };
    std::atomic<float> envelopeMeter { 0.0f };
    // The original Hump Crusher DSP units, retained as independent stages.
    crusher::amp::AmpSim ampSimulator;
    crusher::bumpy::Processor bumpyProcessor;
    LinearSmoother bumpyRippleValue;
    LinearSmoother bumpyRateValue;
    LinearSmoother bumpyContourValue;
    LinearSmoother bumpyBiasValue;
    LinearSmoother bumpyToneValue;
    crusher::rectify::Processor rectifyProcessor;
    LinearSmoother rectifyWaveValue;
    LinearSmoother rectifyBiasValue;
    LinearSmoother rectifyCurveValue;
    LinearSmoother rectifyFoldValue;
    LinearSmoother rectifyToneValue;
    crusher::softclip::Processor softClipProcessor;
    LinearSmoother softClipThresholdValue;
    LinearSmoother softClipKneeValue;
    LinearSmoother softClipBiasValue;
    LinearSmoother softClipBodyValue;
    LinearSmoother softClipToneValue;
    crusher::tube::Processor tubeProcessor;
    LinearSmoother tubeBiasValue;
    LinearSmoother tubeHeatValue;
    LinearSmoother tubeSagValue;
    LinearSmoother tubeBodyValue;
    LinearSmoother tubeToneValue;
    crusher::stressed::Processor stressedProcessor;
    LinearSmoother stressedPressValue;
    LinearSmoother stressedFoldValue;
    LinearSmoother stressedTensionValue;
    LinearSmoother stressedBiasValue;
    LinearSmoother stressedToneValue;
    crusher::saturation::Processor saturationProcessor;
    LinearSmoother saturationCurveValue;
    LinearSmoother saturationBiasValue;
    LinearSmoother saturationWarmValue;
    LinearSmoother saturationBodyValue;
    LinearSmoother saturationToneValue;
    crusher::samurai::Processor samuraiProcessor;
    LinearSmoother samuraiEdgeValue;
    LinearSmoother samuraiGateValue;
    LinearSmoother samuraiBladeValue;
    LinearSmoother samuraiRingValue;
    LinearSmoother samuraiToneValue;
    crusher::razor::Processor razorProcessor;
    LinearSmoother razorEdgeValue;
    LinearSmoother razorFreqValue;
    LinearSmoother razorRingValue;
    LinearSmoother razorBiteValue;
    LinearSmoother razorToneValue;
    crusher::pixelated::Processor pixelatedProcessor;
    LinearSmoother pixelatedRateValue;
    LinearSmoother pixelatedBitsValue;
    LinearSmoother pixelatedDitherValue;
    LinearSmoother pixelatedJitterValue;
    LinearSmoother pixelatedToneValue;
    crusher::codec::Processor codecProcessor;
    LinearSmoother codecModeValue;
    LinearSmoother codecRateValue;
    LinearSmoother codecBitsValue;
    LinearSmoother codecDamageValue;
    LinearSmoother codecToneValue;
    crusher::vocal::Processor vocalProcessor;
    LinearSmoother vocalCharacterValue;
    LinearSmoother vocalBodyValue;
    LinearSmoother vocalPresenceValue;
    LinearSmoother vocalBiteValue;
    LinearSmoother vocalSmoothValue;
    crusher::cascade::Processor cascadeProcessor;
    LinearSmoother cascadeStagesValue;
    LinearSmoother cascadeVariationValue;
    LinearSmoother cascadeEmphasisValue;
    LinearSmoother cascadeBiasValue;
    LinearSmoother cascadePunchValue;
    crusher::sampler::Processor samplerProcessor;
    LinearSmoother samplerModelValue;
    LinearSmoother samplerRateValue;
    LinearSmoother samplerBitsValue;
    LinearSmoother samplerColourValue;
    LinearSmoother samplerPunchValue;
    crusher::noise::Processor noiseProcessor;
    LinearSmoother noiseAttackValue;
    LinearSmoother noiseReleaseValue;
    LinearSmoother noiseDynamicsValue;
    LinearSmoother noiseToneValue;
    LinearSmoother noiseWidthValue;
    crusher::lofi::Processor loFiProcessor;
    LinearSmoother loFiRateValue;
    LinearSmoother loFiBitsValue;
    LinearSmoother loFiClipValue;
    LinearSmoother loFiRectifyValue;
    LinearSmoother loFiNoiseValue;
    LinearSmoother loFiPreAAValue;
    LinearSmoother loFiPostAAValue;
    crusher::lightning::Processor lightningProcessor;
    LinearSmoother lightningSparkValue;
    LinearSmoother lightningReactValue;
    LinearSmoother lightningClipValue;
    LinearSmoother lightningEdgeValue;
    LinearSmoother lightningToneValue;
    crusher::crackle::Processor crackleProcessor;
    crusher::diodeclip::Processor diodeProcessor;
    LinearSmoother diodeInputHPValue;
    LinearSmoother diodeEnvelopeValue;
    LinearSmoother diodeShapeValue;
    LinearSmoother diodeOutputHPValue;
    LinearSmoother diodeOutputLPValue;
    LinearSmoother crackleDensityValue;
    LinearSmoother crackleBurstValue;
    LinearSmoother crackleDecayValue;
    LinearSmoother crackleGritValue;
    LinearSmoother crackleToneValue;
    crusher::fresh::Processor freshProcessor;
    LinearSmoother freshFrequencyValue;
    LinearSmoother freshExciteValue;
    LinearSmoother freshAirValue;
    LinearSmoother freshSaturationValue;
    LinearSmoother freshToneValue;
    crusher::fuzz::Processor fuzzProcessor;
    LinearSmoother fuzzGateValue;
    LinearSmoother fuzzBiasValue;
    LinearSmoother fuzzClipValue;
    LinearSmoother fuzzBodyValue;
    LinearSmoother fuzzToneValue;
    crusher::hardclip::Processor hardClipProcessor;
    LinearSmoother hardClipThresholdValue;
    LinearSmoother hardClipBiasValue;
    LinearSmoother hardClipKneeValue;
    LinearSmoother hardClipFoldValue;
    LinearSmoother hardClipToneValue;
    crusher::comb::Processor combProcessor;
    LinearSmoother combTimeValue;
    LinearSmoother combFeedbackValue;
    LinearSmoother combDampValue;
    LinearSmoother combSpreadValue;
    LinearSmoother combToneValue;
    crusher::asym::Processor asymProcessor;
    LinearSmoother asymBiasValue;
    LinearSmoother asymSkewValue;
    LinearSmoother asymShapeValue;
    LinearSmoother asymToneValue;
    crusher::eq::GraphicEQ graphicEQ;
    LinearSmoother graphicEQEnabledValue;
    crusher::humpmodel::Processor humpProcessor;
    LinearSmoother humpBodyValue;
    LinearSmoother humpBiasValue;
    LinearSmoother humpFoldValue;
    LinearSmoother humpToneValue;
    hump::Filter humpFilter;
    crusher::filtermodes::Processor alternativeFilter;
    int previousFilterShape = 0;
    hump::Compressor humpCompressor;
    hump::ParamRamp mechRamp;
    hump::ParamRamp tubeRamp;
    hump::ParamRamp filterCutoffRamp { 1.0f };
    hump::ParamRamp filterResonanceRamp;
    hump::ParamRamp compAmountRamp;
    int currentDistortionType = 0;
    int previousDistortionType = 0;
    LinearSmoother distortionEnabledValue;
    LinearSmoother driveValue;
    LinearSmoother mixValue;
    LinearSmoother distOutputGainValue;
    LinearSmoother outputGainValue;
    LinearSmoother bypassValue;
    LinearSmoother distortionTypeCrossfade;

    std::array<float, channelCount> ampLowpassState {};
    std::array<float, channelCount> ampPreviousInput {};
    std::array<float, channelCount> ampPreviousOutput {};
    float ampDcCoefficient = 0.0f;
    float ampToneCoefficient = 0.0f;

    mutable juce::CriticalSection savedParameterStateLock;
    juce::ValueTree savedParameterState;
    juce::ValueTree factoryParameterState; // Immutable after construction.
    juce::Result completeCompatibleState(juce::ValueTree&, bool hostState);
    std::atomic<bool> pendingProcessingReset { false };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(CrusherAudioProcessor)
};
