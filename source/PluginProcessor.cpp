#include "PluginProcessor.h"
#include "InterfaceStateLogic.h"
#include "PresetStateCompatibility.h"
#include "CrusherParameterDisplay.h"
#include "PluginEditor.h"
#include <cmath>
#include <charconv>
#include <algorithm>
#include <cstdint>
#include <array>
#include <utility>

#if JUCE_WINDOWS
 #include <windows.h>
#else
 #include <filesystem>
#endif

namespace
{
namespace ParameterIds
{
constexpr auto distortionType = "distortionType";
constexpr auto distortionEnabled = "distortionEnabled";
constexpr auto drive = "drive";
constexpr auto ampCabinet = "ampCabinet";
constexpr auto distMode = "distMode";
constexpr auto distOutput = "distOutput";
constexpr auto ampSoftClip = "ampSoftClip";
constexpr auto ampTopBoost = "ampTopBoost";
constexpr auto ampBias = "ampBias";
constexpr auto bumpyRipple = "bumpyRipple";
constexpr auto bumpyRate = "bumpyRate";
constexpr auto bumpyContour = "bumpyContour";
constexpr auto bumpyBias = "bumpyBias";
constexpr auto bumpyTone = "bumpyTone";
constexpr auto combTime = "combTime";
constexpr auto combFeedback = "combFeedback";
constexpr auto combDamp = "combDamp";
constexpr auto combSpread = "combSpread";
constexpr auto combTone = "combTone";
constexpr auto crackleDensity = "crackleDensity";
constexpr auto crackleBurst = "crackleBurst";
constexpr auto crackleDecay = "crackleDecay";
constexpr auto crackleGrit = "crackleGrit";
constexpr auto crackleTone = "crackleTone";
constexpr auto diodeInputHP = "diodeInputHP";
constexpr auto diodeEnvelope = "diodeEnvelope";
constexpr auto diodeShape = "diodeShape";
constexpr auto diodeOutputHP = "diodeOutputHP";
constexpr auto diodeOutputLP = "diodeOutputLP";
constexpr auto codecMode = "codecMode";
constexpr auto codecRate = "codecRate";
constexpr auto codecBits = "codecBits";
constexpr auto codecDamage = "codecDamage";
constexpr auto codecTone = "codecTone";
constexpr auto vocalCharacter = "vocalCharacter";
constexpr auto vocalBody = "vocalBody";
constexpr auto vocalPresence = "vocalPresence";
constexpr auto vocalBite = "vocalBite";
constexpr auto vocalSmooth = "vocalSmooth";
constexpr auto cascadeStages = "cascadeStages";
constexpr auto cascadeVariation = "cascadeVariation";
constexpr auto cascadeEmphasis = "cascadeEmphasis";
constexpr auto cascadeBias = "cascadeBias";
constexpr auto cascadePunch = "cascadePunch";
constexpr auto samplerModel = "samplerModel";
constexpr auto samplerRate = "samplerRate";
constexpr auto samplerBits = "samplerBits";
constexpr auto samplerColour = "samplerColour";
constexpr auto samplerPunch = "samplerPunch";
constexpr auto noiseAttack = "noiseAttack";
constexpr auto noiseRelease = "noiseRelease";
constexpr auto noiseDynamics = "noiseDynamics";
constexpr auto noiseTone = "noiseTone";
constexpr auto noiseWidth = "noiseWidth";
constexpr auto loFiRate = "loFiRate";
constexpr auto loFiBits = "loFiBits";
constexpr auto loFiClip = "loFiClip";
constexpr auto loFiRectify = "loFiRectify";
constexpr auto loFiNoise = "loFiNoise";
constexpr auto loFiPreAA = "loFiPreAA";
constexpr auto loFiPostAA = "loFiPostAA";
constexpr auto lightningSpark = "lightningSpark";
constexpr auto lightningReact = "lightningReact";
constexpr auto lightningClip = "lightningClip";
constexpr auto lightningEdge = "lightningEdge";
constexpr auto lightningTone = "lightningTone";
constexpr auto pixelatedRate = "pixelatedRate";
constexpr auto pixelatedBits = "pixelatedBits";
constexpr auto pixelatedDither = "pixelatedDither";
constexpr auto pixelatedJitter = "pixelatedJitter";
constexpr auto pixelatedTone = "pixelatedTone";
constexpr auto rectifyWave = "rectifyWave";
constexpr auto rectifyBias = "rectifyBias";
constexpr auto rectifyCurve = "rectifyCurve";
constexpr auto rectifyFold = "rectifyFold";
constexpr auto rectifyTone = "rectifyTone";
constexpr auto softClipThreshold = "softClipThreshold";
constexpr auto softClipKnee = "softClipKnee";
constexpr auto softClipBias = "softClipBias";
constexpr auto softClipBody = "softClipBody";
constexpr auto softClipTone = "softClipTone";
constexpr auto tubeBias = "tubeBias";
constexpr auto tubeHeat = "tubeHeat";
constexpr auto tubeSag = "tubeSag";
constexpr auto tubeBody = "tubeBody";
constexpr auto tubeTone = "tubeTone";
constexpr auto stressedPress = "stressedPress";
constexpr auto stressedFold = "stressedFold";
constexpr auto stressedTension = "stressedTension";
constexpr auto stressedBias = "stressedBias";
constexpr auto stressedTone = "stressedTone";
constexpr auto saturationCurve = "saturationCurve";
constexpr auto saturationBias = "saturationBias";
constexpr auto saturationWarm = "saturationWarm";
constexpr auto saturationBody = "saturationBody";
constexpr auto saturationTone = "saturationTone";
constexpr auto samuraiEdge = "samuraiEdge";
constexpr auto samuraiGate = "samuraiGate";
constexpr auto samuraiBlade = "samuraiBlade";
constexpr auto samuraiRing = "samuraiRing";
constexpr auto samuraiTone = "samuraiTone";
constexpr auto razorEdge = "razorEdge";
constexpr auto razorFreq = "razorFreq";
constexpr auto razorRing = "razorRing";
constexpr auto razorBite = "razorBite";
constexpr auto razorTone = "razorTone";
constexpr auto freshFrequency = "freshFrequency";
constexpr auto freshExcite = "freshExcite";
constexpr auto freshAir = "freshAir";
constexpr auto freshSaturation = "freshSaturation";
constexpr auto freshTone = "freshTone";
constexpr auto fuzzGate = "fuzzGate";
constexpr auto fuzzBias = "fuzzBias";
constexpr auto fuzzClip = "fuzzClip";
constexpr auto fuzzBody = "fuzzBody";
constexpr auto fuzzTone = "fuzzTone";
constexpr auto hardClipThreshold = "hardClipThreshold";
constexpr auto hardClipBias = "hardClipBias";
constexpr auto hardClipKnee = "hardClipKnee";
constexpr auto hardClipFold = "hardClipFold";
constexpr auto hardClipTone = "hardClipTone";
constexpr auto asymBias = "asymBias";
constexpr auto asymSkew = "asymSkew";
constexpr auto asymShape = "asymShape";
constexpr auto asymTone = "asymTone";
constexpr auto eqEnabled = "eqEnabled";
constexpr auto eqMode = "eqMode";

constexpr auto mech = "mech";
constexpr auto tube = "tube";
constexpr auto humpBody = "humpBody";
constexpr auto humpBias = "humpBias";
constexpr auto humpFold = "humpFold";
constexpr auto humpTone = "humpTone";
constexpr auto filterEnabled = "filterEnabled";
constexpr auto filterCutoff = "filterCutoff";
constexpr auto filterResonance = "filterResonance";
constexpr auto filterShape = "filterShape";
constexpr auto envEnabled = "envEnabled";
constexpr auto envSensitivity = "envSensitivity";
constexpr auto envAttack = "envAttack";
constexpr auto envRelease = "envRelease";
constexpr auto envDepth = "envDepth";
constexpr auto compEnabled = "compEnabled";
constexpr auto compAmount = "compAmount";
constexpr auto compPhat = "compPhat";
constexpr auto mix = "mix";
constexpr auto output = "output";
constexpr auto bypass = "bypass";
}

juce::String eqParameterId(int index, const char* field)
{
    return "eq" + juce::String(index + 1) + field;
}

constexpr float smoothingSeconds = 0.020f;
constexpr float maximumDriveGain = 16.0f;
bool isSequencerNudge(const juce::String& id)
{
    return crusher::sequencer::baseId(id) == "sequencerStepNudge" || id == "sequencerGateNudge";
}

float onePoleCoefficient(float cutoffHz, double sampleRate) noexcept
{
    const auto safeRate = juce::jmax(1.0, sampleRate);
    const auto safeCutoff = juce::jlimit(
        1.0f, static_cast<float>(safeRate * 0.45), cutoffHz);
    return std::exp(-juce::MathConstants<float>::twoPi * safeCutoff
                    / static_cast<float>(safeRate));
}
}

CrusherAudioProcessor::CrusherAudioProcessor()
    : AudioProcessor(BusesProperties()
          .withInput("Input", juce::AudioChannelSet::stereo(), true)
          .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      parameters(*this, nullptr, "CrusherParameters", createParameterLayout())
{
    bindParameterPointers();
    for (auto& value : sequencerAnimatedNormalised)
        value.store(-1.0f, std::memory_order_relaxed);
    parameters.state.setProperty("schemaVersion", stateSchemaVersion, nullptr);
    for (int bank = 0; bank < crusher::sequencer::bankCount; ++bank)
        parameters.state.setProperty("waveform" + juce::String(bank + 1),
            static_cast<int>(crusher::sequencer::Waveform::sine), nullptr);
    factoryParameterState = parameters.copyState();
    getSettingsDirectory().createDirectory();
    // Initialise once, before any editor exists; subsequent instances do not
    // reload defaults into the already active theme.
    (void) sharedTheme();
    ensureFactoryInitPreset();
    getSequencesDirectory().createDirectory();
    loadDefaultInterfacePreferences();
    setSavedParameterState(parameters.copyState());
    for (auto& event : midiIncoming) event.store(0, std::memory_order_relaxed);
    for (auto& first : midiFirstValue) first.store(0, std::memory_order_relaxed);
    updateMidiCapture();
}

CrusherAudioProcessor::~CrusherAudioProcessor()
{
    midiCaptureEnabled.store(false, std::memory_order_release);
    stopTimer();
}

templateTheme::SharedThemeStore& CrusherAudioProcessor::sharedTheme()
{
    static templateTheme::SharedThemeStore theme([] {
        auto directory = getSettingsDirectory();
        if (directory.createDirectory().failed() || !directory.hasWriteAccess())
            directory = juce::File::getSpecialLocation(juce::File::userApplicationDataDirectory)
                .getChildFile("Dead Channel Audio").getChildFile(juce::String(JucePlugin_Name) + "_Data")
                .getChildFile("Settings");
        directory.createDirectory();
        return directory;
    }());
    return theme;
}

void CrusherAudioProcessor::writeMidiMappingsToState(juce::ValueTree& state) const
{
    const juce::ScopedLock lock(midiStateLock);
    // Only the DAW state copy receives this child; it never enters APVTS.
    juce::ValueTree mappings { "MidiLearnMappings" };
    for (int cc = 0; cc < midiCCCount; ++cc)
    {
        const auto& id = midiMapping[static_cast<std::size_t>(cc)];
        if (id.isEmpty()) continue;
        juce::ValueTree entry { "Mapping" };
        entry.setProperty("cc", cc, nullptr);
        entry.setProperty("target", id, nullptr);
        mappings.appendChild(entry, nullptr);
    }
    state.appendChild(mappings, nullptr);
}

void CrusherAudioProcessor::restoreMidiMappingsFromState(juce::ValueTree& state)
{
    const juce::ScopedLock lock(midiStateLock);
    const auto mappings = state.getChildWithName("MidiLearnMappings");
    // Replace, never merge. A project saved before this feature has no map.
    midiMapping.fill(juce::String());
    if (mappings.isValid())
    {
        for (int i = 0; i < mappings.getNumChildren(); ++i)
        {
            const auto entry = mappings.getChild(i);
            if (!entry.hasType("Mapping")) continue;
            auto id = entry.getProperty("target").toString();
            // Older Crusher projects used these names for bank 1 actions.
            if (id == "sequencerWaveformAction") id = "sequencerWaveform";
            if (id == "sequencerUserWaveformAction") id = "sequencerUserSequence";
            const auto ccText = entry.getProperty("cc").toString();
            if (id.isEmpty() || !isMidiLearnTarget(id) || ccText.isEmpty()
                || ccText.length() > 3 || !ccText.containsOnly("0123456789")) continue;
            const int cc = ccText.getIntValue();
            if (cc < 0 || cc >= midiCCCount) continue;
            for (auto& mapped : midiMapping) if (mapped == id) mapped.clear();
            midiMapping[static_cast<std::size_t>(cc)] = id;
        }
    }
    // Strip all instance-only children before replacing the parameter tree.
    for (int i = state.getNumChildren(); --i >= 0;)
        if (state.getChild(i).hasType("MidiLearnMappings"))
            state.removeChild(i, nullptr);
    midiArmedId.clear();
    midiArmAfter = 0;
    midiLastDrained = 0;
    midiConsumed.fill(0);
    midiCaptureGeneration.fetch_add(1, std::memory_order_release);
    updateMidiCapture();
}

void CrusherAudioProcessor::notifyMidiMappingChanged()
{
    // Mapping edits are non-parameter project changes, even when the learned
    // control value itself does not change. Let the host mark its state dirty.
    updateHostDisplay(juce::AudioProcessorListener::ChangeDetails().withNonParameterStateChanged(true));
}

int CrusherAudioProcessor::getMidiLearnCC(const juce::String& id) const
{
    const juce::ScopedLock lock(midiStateLock);
    if (id.isEmpty()) return -1;
    for (int cc = 0; cc < midiCCCount; ++cc)
        if (midiMapping[static_cast<std::size_t>(cc)] == id) return cc;
    return -1;
}

void CrusherAudioProcessor::updateMidiCapture()
{
    const bool needed = midiArmedId.isNotEmpty() || std::any_of(midiMapping.begin(), midiMapping.end(),
        [](const juce::String& id) { return id.isNotEmpty(); });
    midiCaptureEnabled.store(needed, std::memory_order_release);
    if (needed) { if (!isTimerRunning()) startTimerHz(60); }
    else stopTimer();
}

void CrusherAudioProcessor::armMidiLearn(const juce::String& id)
{
    const juce::ScopedLock lock(midiStateLock);
    if (!isMidiLearnTarget(id)) return;
    midiArmAfter = midiLatest.load(std::memory_order_acquire) >> 14;
    midiArmedId = id;
    updateMidiCapture();
}

void CrusherAudioProcessor::cancelMidiLearn()
{
    const juce::ScopedLock lock(midiStateLock);
    midiArmedId.clear();
    updateMidiCapture();
}

void CrusherAudioProcessor::clearMidiLearn(const juce::String& id)
{
    bool changed = false;
    {
        const juce::ScopedLock lock(midiStateLock);
        if (midiArmedId == id) midiArmedId.clear();
        const int cc = getMidiLearnCC(id);
        if (cc >= 0)
        {
            midiMapping[static_cast<std::size_t>(cc)].clear();
            changed = true;
        }
        updateMidiCapture();
    }
    if (changed) notifyMidiMappingChanged();
}

void CrusherAudioProcessor::captureMidiCC(const juce::MidiBuffer& midi) noexcept
{
    if (!midiCaptureEnabled.load(std::memory_order_acquire)) return;
    const auto generation = midiCaptureGeneration.load(std::memory_order_acquire);
    if (midiCaptureAcknowledged.load(std::memory_order_relaxed) != generation)
    {
        // Only the producer resets its own mailboxes. Preserve the monotonic
        // serial so arming during a state restore also remains well defined.
        for (auto& event : midiIncoming) event.store(0, std::memory_order_relaxed);
        for (auto& first : midiFirstValue) first.store(0, std::memory_order_relaxed);
        midiLatest.store(0, std::memory_order_relaxed);
        midiCaptureAcknowledged.store(generation, std::memory_order_release);
    }
    for (const auto event : midi)
    {
        if (event.numBytes != 3 || (event.data[0] & 0xf0) != 0xb0) continue;
        const int cc = event.data[1] & 0x7f;
        if (cc >= midiCCCount) continue;
        const int value = event.data[2] & 0x7f;
        const auto index = static_cast<std::size_t>(cc);
        if (midiIncoming[index].load(std::memory_order_relaxed) == 0)
            midiFirstValue[index].store(value, std::memory_order_relaxed);
        const auto packed = (++midiSerial << 14) | (static_cast<std::uint64_t>(cc) << 7)
            | static_cast<std::uint64_t>(value);
        midiIncoming[static_cast<std::size_t>(cc)].store(packed, std::memory_order_release);
        midiLatest.store(packed, std::memory_order_release);
    }
}

void CrusherAudioProcessor::timerCallback()
{
    bool mappingChanged = false;
    {
        const juce::ScopedLock lock(midiStateLock);
        if (midiCaptureAcknowledged.load(std::memory_order_acquire)
            != midiCaptureGeneration.load(std::memory_order_acquire)) return;
        const auto latest = midiLatest.load(std::memory_order_acquire);
        if (latest == midiLastDrained) return;
        midiLastDrained = latest;
        if (midiArmedId.isNotEmpty() && (latest >> 14) > midiArmAfter)
        {
            const auto cc = static_cast<std::size_t>((latest >> 7) & 0x7f);
            if (cc < midiMapping.size())
            {
                for (std::size_t i = 0; i < midiMapping.size(); ++i)
                {
                    if (midiMapping[i] != midiArmedId) continue;
                    midiMapping[i].clear();
                }
                mappingChanged = true;
                midiMapping[cc] = midiArmedId;
                midiArmedId.clear();
                // The learning gesture sets the starting position without moving
                // the pattern. Subsequent messages use their exact signed change.
                if (isSequencerNudge(midiMapping[cc]))
                    midiConsumed[cc] = latest;
                else
                    // Preserve the existing behaviour for absolute controls.
                    dispatchMidiValue(midiMapping[cc], static_cast<int>(latest & 0x7f));
            }
        }
        for (std::size_t cc = 0; cc < midiIncoming.size(); ++cc)
        {
            const auto event = midiIncoming[cc].load(std::memory_order_acquire);
            const auto previous = midiConsumed[cc];
            if (event == previous) continue;
            midiConsumed[cc] = event;
            if (isSequencerNudge(midiMapping[cc]))
            {
                // Absolute differences telescope: intermediate positions can be
                // coalesced without losing any net circular displacement.
                const int before = previous == 0
                    ? midiFirstValue[cc].load(std::memory_order_relaxed)
                    : static_cast<int>(previous & 0x7f);
                const int shift = dca::interfaceState::absoluteNudgeDelta(
                    before, static_cast<int>(event & 0x7f));
                if (shift != 0)
                    nudgeSequencerPattern(midiMapping[cc] == "sequencerGateNudge", shift, crusher::sequencer::bankForId(midiMapping[cc]));
                continue;
            }
            if (midiMapping[cc].isEmpty()) continue;
            dispatchMidiValue(midiMapping[cc], static_cast<int>(event & 0x7f));
        }
    }
    if (mappingChanged) notifyMidiMappingChanged();
}
bool CrusherAudioProcessor::isMidiLearnTarget(const juce::String& id) const
{
    if (crusher::sequencer::isTargetAssignmentId(id)) return false;
    return crusher::sequencer::baseId(id) == "sequencerWaveform" || crusher::sequencer::baseId(id) == "sequencerUserSequence"
        || isSequencerNudge(id) || parameters.getParameter(id) != nullptr;
}

// Called only on the message thread, by either the editor arrows or MIDI.
void CrusherAudioProcessor::nudgeSequencerPattern(bool gates, int displacement, int bank)
{
    constexpr int count = crusher::sequencer::stepCount;
    if (displacement % count == 0) return;
    std::array<juce::RangedAudioParameter*, count> cells {};
    std::array<float, count> values {};
    for (int i = 0; i < count; ++i)
    {
        const auto index = static_cast<std::size_t>(i);
        cells[index] = parameters.getParameter(gates
            ? crusher::sequencer::gateStepParameterId(i)
            : crusher::sequencer::stepParameterId(i, bank));
        if (cells[index] == nullptr) return;
        values[index] = cells[index]->convertFrom0to1(cells[index]->getValue());
    }
    for (int i = 0; i < count; ++i)
    {
        auto* p = cells[static_cast<std::size_t>(i)];
        const auto source = static_cast<std::size_t>(
            dca::interfaceState::nudgeSourceIndex(i, displacement, count));
        p->beginChangeGesture();
        p->setValueNotifyingHost(p->convertTo0to1(values[source]));
        p->endChangeGesture();
    }
}

juce::Array<juce::File> CrusherAudioProcessor::listUserSequences()
{
    juce::Array<juce::File> files;
    getSequencesDirectory().findChildFiles(files, juce::File::findFiles, false, "*.crusherseq");
    std::sort(files.begin(), files.end(), [](const juce::File& a, const juce::File& b)
    { return a.getFileNameWithoutExtension().compareNatural(b.getFileNameWithoutExtension(), true) < 0; });
    return files;
}

void CrusherAudioProcessor::selectWaveform(int index, bool force, int bank)
{
    const juce::ScopedLock lock(midiStateLock);
    if (!juce::isPositiveAndBelow(index, 14) || (!force && selectedWaveforms[static_cast<size_t>(bank)] == index)) return;
    const bool bipolar = parameters.getRawParameterValue(crusher::sequencer::bankId("sequencerBipolar", bank))->load() >= 0.5f;
    const auto values = crusher::sequencer::makeWaveform(static_cast<crusher::sequencer::Waveform>(index), bipolar);
    for (int step = 0; step < crusher::sequencer::stepCount; ++step)
        if (auto* p = parameters.getParameter(crusher::sequencer::stepParameterId(step, bank)))
        {
            p->beginChangeGesture();
            p->setValueNotifyingHost(p->convertTo0to1(values[static_cast<size_t>(step)]));
            p->endChangeGesture();
        }
    selectedWaveforms[static_cast<size_t>(bank)] = index;
    selectedUserSequences[static_cast<size_t>(bank)] = juce::File();
    parameters.state.setProperty("waveform" + juce::String(bank + 1), index, nullptr);
}

bool CrusherAudioProcessor::selectUserSequence(const juce::File& file, bool force, int bank)
{
    const juce::ScopedLock lock(midiStateLock);
    if (!force && file == selectedUserSequences[static_cast<size_t>(bank)]) return true;
    if (!file.existsAsFile() || file.getParentDirectory() != getSequencesDirectory()) return false;
    const auto xml = juce::XmlDocument::parse(file);
    if (xml == nullptr || !xml->hasTagName("CrusherSequence")) return false;
    const auto set = [this](const juce::String& id, double value)
    {
        if (auto* p = parameters.getParameter(id); p != nullptr && std::isfinite(value))
        {
            const auto& range = p->getNormalisableRange();
            p->beginChangeGesture();
            p->setValueNotifyingHost(p->convertTo0to1(juce::jlimit(range.start, range.end, static_cast<float>(value))));
            p->endChangeGesture();
        }
    };
    if (xml->hasAttribute("gateShort")) set("sequencerGateShortLength", xml->getDoubleAttribute("gateShort", 0.5));
    if (xml->hasAttribute("gateLong")) set("sequencerGateLongLength", xml->getDoubleAttribute("gateLong", 0.9));
    if (xml->hasAttribute("gateAttack")) set("sequencerGateAttack", xml->getDoubleAttribute("gateAttack", 2.0));
    if (xml->hasAttribute("gateRelease")) set("sequencerGateRelease", xml->getDoubleAttribute("gateRelease", 2.0));
    for (auto* stepElement : xml->getChildWithTagNameIterator("Step"))
    {
        const int step = stepElement->getIntAttribute("index", -1);
        if (!juce::isPositiveAndBelow(step, crusher::sequencer::stepCount)) continue;
        set(crusher::sequencer::stepParameterId(step, bank), stepElement->getDoubleAttribute("value", 1.0));
        if (stepElement->hasAttribute("gate")) set(crusher::sequencer::gateStepParameterId(step), stepElement->getDoubleAttribute("gate", static_cast<int>(crusher::sequencer::GateStepMode::rest)));
    }
    selectedUserSequences[static_cast<size_t>(bank)] = file;
    selectedWaveforms[static_cast<size_t>(bank)] = -1;
    parameters.state.setProperty("waveform" + juce::String(bank + 1), -1, nullptr);
    return true;
}

void CrusherAudioProcessor::dispatchMidiValue(const juce::String& id, int value)
{
    if (crusher::sequencer::isTargetAssignmentId(id)) return;
    const int bank = crusher::sequencer::bankForId(id);
    const auto base = crusher::sequencer::baseId(id);
    if (base == "sequencerWaveform") { selectWaveform(dca::interfaceState::ccIndex(value, 14), false, bank); return; }
    if (base == "sequencerUserSequence")
    {
        const auto files = listUserSequences();
        if (!files.isEmpty()) selectUserSequence(files[dca::interfaceState::ccIndex(value, files.size())], false, bank);
        else selectedUserSequences[static_cast<size_t>(bank)] = juce::File();
        return;
    }
    if (auto* p = parameters.getParameter(id))
    {
        const auto snapped = p->convertTo0to1(p->convertFrom0to1(static_cast<float>(value) / 127.0f));
        if (p->getValue() != snapped) p->setValueNotifyingHost(snapped);
    }
}

void CrusherAudioProcessor::loadDefaultInterfacePreferences()
{
    juce::StringArray lines;
    lines.addLines(getSettingsDirectory().getChildFile("Settings.ini").loadFileAsString());
    bool gui = false;
    for (auto line : lines)
    {
        line = line.trim();
        if (line.startsWithChar('[')) gui = line.equalsIgnoreCase("[GUI]");
        else if (gui && line.upToFirstOccurrenceOf("=", false, false).trim().equalsIgnoreCase("ScalePercent"))
            setEditorZoomPercent(line.fromFirstOccurrenceOf("=", false, false).trim().getIntValue());
    }
}

void CrusherAudioProcessor::stripInstanceProperties(juce::ValueTree& state)
{
    state.removeProperty("editorZoomPercent", nullptr);
}

juce::File CrusherAudioProcessor::getDataDirectory()
{
#if JUCE_WINDOWS
    std::array<wchar_t, 32768> modulePath {};
    const auto moduleHandle = static_cast<HMODULE>(
        juce::Process::getCurrentModuleInstanceHandle());
    if (moduleHandle != nullptr)
    {
        const auto pathLength = ::GetModuleFileNameW(
            moduleHandle, modulePath.data(),
            static_cast<DWORD>(modulePath.size()));
        if (pathLength > 0 && pathLength < modulePath.size() - 1)
        {
            const juce::File moduleFile(juce::String(modulePath.data()));
            auto folder = moduleFile.getParentDirectory();
            for (int depth = 0; depth < 6; ++depth)
            {
                if (folder.hasFileExtension(".vst3"))
                    return folder.getParentDirectory().getChildFile("Crusher_Data");
                const auto parent = folder.getParentDirectory();
                if (parent == folder)
                    break;
                folder = parent;
            }
            return moduleFile.getParentDirectory().getChildFile("Crusher_Data");
        }
    }
#endif
    return juce::File::getSpecialLocation(juce::File::currentApplicationFile)
        .getParentDirectory().getChildFile("Crusher_Data");
}

juce::File CrusherAudioProcessor::getSettingsDirectory()
{
    return getDataDirectory().getChildFile("Settings");
}

juce::File CrusherAudioProcessor::getPresetsDirectory()
{
    return getDataDirectory().getChildFile("Presets");
}

juce::File CrusherAudioProcessor::getSequencesDirectory()
{
    return getDataDirectory().getChildFile("Sequences");
}

// Called only during construction, while APVTS still contains factory values.
void CrusherAudioProcessor::ensureFactoryInitPreset()
{
    const auto folder = getPresetsDirectory().getChildFile("Default");
    const auto presetFile = folder.getChildFile("INIT.crusherpreset");
    if (presetFile.exists() || folder.createDirectory().failed())
        return;

    const auto state = factoryParameterState.createCopy();
    if (!validateSequencerTargetState(state))
        return;
    const auto xml = state.createXml();
    if (xml == nullptr)
        return;

    // Publish a complete file without replacing a user's existing INIT,
    // even if another instance creates it while this one is writing.
    const juce::TemporaryFile temporaryFile(presetFile);
    if (!temporaryFile.getFile().replaceWithText(xml->toString()))
        return;

#if JUCE_WINDOWS
    // Unlike File::moveFileTo and TemporaryFile::overwriteTargetFileWithTemporary,
    // MoveFileW fails if the destination already exists.
    (void) ::MoveFileW(temporaryFile.getFile().getFullPathName().toWideCharPointer(),
                       presetFile.getFullPathName().toWideCharPointer());
#else
    // On non-Windows systems publish by linking the completed sibling file.
    // The TemporaryFile destructor removes the temporary name.
    std::error_code error;
    std::filesystem::create_hard_link(
        temporaryFile.getFile().getFullPathName().toStdString(),
        presetFile.getFullPathName().toStdString(), error);
#endif
}

juce::Result CrusherAudioProcessor::savePresetToFile(
    const juce::File& presetFile)
{
    if (presetFile == juce::File())
        return juce::Result::fail("No preset file was selected.");

    const auto parent = presetFile.getParentDirectory();
    const auto root = getPresetsDirectory();
    if (parent != root && ! parent.isAChildOf(root))
        return juce::Result::fail(
            "Presets must be saved inside the Crusher Presets folder.");
    if (! parent.isDirectory() && parent.createDirectory().failed())
        return juce::Result::fail("The preset folder could not be created.");

    const juce::ScopedLock lock(midiStateLock);
    auto state = parameters.copyState();
    if (!validateSequencerTargetState(state))
        return juce::Result::fail("Invalid sequencer targets: each parameter may be assigned only once.");
    state.setProperty("schemaVersion", stateSchemaVersion, nullptr);
    state.removeProperty("currentPresetPath", nullptr);
    stripInstanceProperties(state);
    const auto xml = state.createXml();
    if (xml == nullptr)
        return juce::Result::fail("The plugin state could not be encoded.");

    const juce::TemporaryFile temporaryFile(presetFile);
    if (! temporaryFile.getFile().replaceWithText(xml->toString())
        || ! temporaryFile.overwriteTargetFileWithTemporary())
        return juce::Result::fail("The preset could not be written safely.");

    parameters.state.setProperty(
        "currentPresetPath", presetFile.getFullPathName(), nullptr);
    setSavedParameterState(state);
    return juce::Result::ok();
}

juce::Result CrusherAudioProcessor::completeCompatibleState(juce::ValueTree& state, bool hostState)
{
    using namespace crusher::sequencer;
    return dca::presetState::complete(state, factoryParameterState, parameters,
        stateSchemaVersion, bankCount, targetSlotCount, static_cast<int>(Waveform::sine),
        [](int schema)
        {
            if (schema == stateSchemaVersion) return static_cast<int>(targets.size());
            if (schema >= 3 && schema < stateSchemaVersion) return 149;
            return -1;
        },
        isTargetAssignmentId, targetParameterId, juce::Identifier("editorZoomPercent"), hostState);
}

juce::Result CrusherAudioProcessor::loadPresetFromFile(
    const juce::File& presetFile)
{
    if (! presetFile.existsAsFile())
        return juce::Result::fail("The preset file no longer exists.");
    const auto parent = presetFile.getParentDirectory();
    const auto root = getPresetsDirectory();
    if (parent != root && ! parent.isAChildOf(root))
        return juce::Result::fail(
            "Presets must be loaded from the Crusher Presets folder.");

    const auto xml = juce::XmlDocument::parse(presetFile);
    if (xml == nullptr || ! xml->hasTagName("CrusherParameters"))
        return juce::Result::fail("This is not a Crusher preset.");
    auto restored = juce::ValueTree::fromXml(*xml);
    if (const auto completed = completeCompatibleState(restored, false); completed.failed())
        return completed;

    if (!validateSequencerTargetState(restored))
        return juce::Result::fail("Invalid sequencer targets: each parameter may be assigned only once.");

    restored.removeProperty("currentPresetPath", nullptr);
    for (int i = restored.getNumChildren(); --i >= 0;)
        if (restored.getChild(i).hasType("MidiLearnMappings"))
            restored.removeChild(i, nullptr);
    stripInstanceProperties(restored);
    const juce::ScopedLock lock(midiStateLock);
    setSavedParameterState(restored);
    parameters.replaceState(restored);
    for (int bank = 0; bank < crusher::sequencer::bankCount; ++bank)
    {
        selectedWaveforms[static_cast<size_t>(bank)] = juce::jlimit(-1, 13, static_cast<int>(restored.getProperty("waveform" + juce::String(bank + 1), 4)));
        selectedUserSequences[static_cast<size_t>(bank)] = juce::File();
    }
    parameters.state.setProperty(
        "currentPresetPath", presetFile.getFullPathName(), nullptr);
    pendingProcessingReset.store(true, std::memory_order_release);
    return juce::Result::ok();
}

juce::File CrusherAudioProcessor::getCurrentPresetFile() const
{
    const auto path = parameters.state.getProperty(
        "currentPresetPath", juce::String()).toString();
    return path.isEmpty() ? juce::File() : juce::File(path);
}

void CrusherAudioProcessor::setSavedParameterState(const juce::ValueTree& state)
{
    const juce::ScopedLock lock(savedParameterStateLock);
    savedParameterState = state.createCopy();
    savedParameterState.removeProperty("currentPresetPath", nullptr);
}

std::optional<float> CrusherAudioProcessor::getSavedParameterValue(
    const juce::String& parameterId) const
{
    const juce::ScopedLock lock(savedParameterStateLock);
    for (int index = 0; index < savedParameterState.getNumChildren(); ++index)
    {
        const auto child = savedParameterState.getChild(index);
        if (child.getProperty("id").toString() != parameterId)
            continue;
        const float value = child.getProperty("value").toString()
            .getFloatValue();
        return std::isfinite(value) ? std::optional<float>(value)
                                    : std::nullopt;
    }
    return std::nullopt;
}

juce::AudioProcessorValueTreeState::ParameterLayout
CrusherAudioProcessor::createParameterLayout()
{
    using APF = juce::AudioParameterFloat;
    using APB = juce::AudioParameterBool;
    using APC = juce::AudioParameterChoice;
    using API = juce::AudioParameterInt;
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> layout;

    const auto percentageAttributes = juce::AudioParameterFloatAttributes()
        .withLabel("%");
    const auto targetDepthAttributes = juce::AudioParameterFloatAttributes()
        .withStringFromValueFunction([](float value, int)
        {
            return juce::String(juce::roundToInt(value * 100.0f)) + "%";
        })
        .withValueFromStringFunction([](const juce::String& text)
        {
            return text.getFloatValue() * 0.01f;
        });
    const auto targetPhaseAttributes = juce::AudioParameterFloatAttributes()
        .withStringFromValueFunction([](float value, int)
        {
            return juce::String(juce::roundToInt(value * 360.0f)) + juce::String::fromUTF8("\xc2\xb0");
        })
        .withValueFromStringFunction([](const juce::String& text)
        {
            return text.getFloatValue() / 360.0f;
        });
    const auto sequencerDepthOffsetAttributes = juce::AudioParameterFloatAttributes()
        .withStringFromValueFunction([](float value, int)
        {
            const auto percent = value * 100.0f;
            return std::abs(percent) < 0.05f
                ? juce::String("0%")
                : juce::String(percent, 1) + "%";
        })
        .withValueFromStringFunction([](const juce::String& text)
        {
            return text.getFloatValue() * 0.01f;
        });
    // Display-only conversions; saved/automated values retain their 0..100 ranges.
    const auto measuredAttributes = [this](crusher::display::Kind kind)
    {
        return juce::AudioParameterFloatAttributes()
            .withStringFromValueFunction([this, kind](float value, int)
            {
                using crusher::display::Kind;
                const double physical = crusher::display::toPhysical(kind, value,
                    displaySampleRate.load(std::memory_order_relaxed));
                if (kind == Kind::samplerModel)
                    return juce::String(crusher::sampler::modelNames[static_cast<std::size_t>(physical)]);
                if (kind == Kind::codecMode)
                {
                    static constexpr const char* names[] =
                        { "PCM", "mu-law", "A-law", "Predictive", "Spectral" };
                    return juce::String(names[std::clamp(static_cast<int>(physical), 0, 4)]);
                }
                if (crusher::display::isFrequency(kind))
                    return physical >= 1000.0
                        ? juce::String(physical * 0.001, physical >= 10000.0 ? 1 : 2) + " kHz"
                        : juce::String(juce::roundToInt(physical)) + " Hz";
                if (kind == Kind::filterQ)
                    return juce::String("Q ") + juce::String(physical, 2);
                if (kind == Kind::diodeEnv)
                    return juce::String(physical, 1) + " ms";
                if (kind == Kind::noiseAttack || kind == Kind::noiseRelease)
                    return juce::String(physical, physical < 1.0 ? 3 : physical < 10.0 ? 2 : 1) + " ms";
                if (kind == Kind::noiseDynamics || kind == Kind::noiseTone)
                    return physical == 0.0 ? juce::String("0%") : juce::String(physical, 1) + "%";
                if (kind == Kind::loFiBits || kind == Kind::samplerBits)
                    return juce::String(physical, 1) + " bits";
                if (kind == Kind::cascadeStages)
                    return juce::String(static_cast<int>(physical))
                        + (physical == 1.0 ? " stage" : " stages");
                if (kind == Kind::codecBits)
                    return juce::String(static_cast<int>(physical)) + " bits";
                if (kind == Kind::crackleDensity)
                    return juce::String(physical, 2) + "x";
                return juce::String(value, 1) + "%";
            })
            .withValueFromStringFunction([this, kind](const juce::String& text)
            {
                using crusher::display::Kind;
                const auto input = text.trim();
                if (kind == Kind::samplerModel)
                    for (std::size_t i = 0; i < crusher::sampler::modelNames.size(); ++i)
                        if (input.equalsIgnoreCase(crusher::sampler::modelNames[i]))
                            return static_cast<float>(crusher::display::toPercent(kind, static_cast<double>(i), 44100.0));
                if (kind == Kind::codecMode)
                {
                    const juce::StringArray names
                        { "PCM", "mu-law", "A-law", "Predictive", "Spectral" };
                    for (int i = 0; i < names.size(); ++i)
                        if (input.equalsIgnoreCase(names[i]))
                            return static_cast<float>(crusher::display::toPercent(
                                kind, static_cast<double>(i), 44100.0));
                    if (input.equalsIgnoreCase("speech")) return 70.0f;
                }
                double physical = input.getDoubleValue();
                if (crusher::display::isFrequency(kind)
                    && input.containsIgnoreCase("khz"))
                    physical *= 1000.0;
                return static_cast<float>(crusher::display::toPercent(kind,
                    physical, displaySampleRate.load(std::memory_order_relaxed)));
            });
    };
    const auto attributesFor = [&](const char* parameterId)
    {
        const auto kind = crusher::display::kindFor(parameterId);
        return kind == crusher::display::Kind::percent
            ? percentageAttributes : measuredAttributes(kind);
    };
    auto outputRange = juce::NormalisableRange<float>(-24.0f, 12.0f, 0.1f);
    outputRange.setSkewForCentre(0.0f);

    layout.push_back(std::make_unique<APC>(
        juce::ParameterID(ParameterIds::distortionType, 1),
        "Distortion Type",
        juce::StringArray { "Soft Clip", "Saturation", "Tube", "Rectify",
            "Crackle", "Lightning", "Amp", "Bumpy", "Asym", "Razor",
            "Pixelated", "Comb", "Stressed", "Samurai", "Fresh",
            "Hard Clip", "Fuzz", "Hump", "Diode Clip", "Lo-Fi", "Codec", "Vocal", "Cascade", "Sampler", "Noise" }, 6));
    // Shared wet-engine controls: stereo is the original, untouched default.
    layout.push_back(std::make_unique<APC>(
        juce::ParameterID(ParameterIds::distMode, 1), "Distortion Input Mode",
        juce::StringArray { "Stereo", "Mono" }, 0));
    layout.push_back(std::make_unique<APF>(
        juce::ParameterID(ParameterIds::distOutput, 1), "Distortion Output",
        juce::NormalisableRange<float>(-12.0f, 12.0f, 0.1f), 0.0f,
        juce::AudioParameterFloatAttributes().withLabel("dB")));
    // Amp-only cabinet and waveshaper settings.
    layout.push_back(std::make_unique<APC>(
        juce::ParameterID(ParameterIds::ampCabinet, 1), "Amp Cabinet",
        juce::StringArray { "D.I.", "Brit", "1x8", "1x12", "2x10",
            "2x12", "4x10", "4x12", "1x15 Bass", "4x10 Bass",
            "Radio", "1x10 Vintage", "2x15 Bass", "8x10 Bass",
            "4x12 Modern", "1x6 Portable" }, 0));
    for (const auto& item : std::array<std::pair<const char*, const char*>, 3> {{
             { ParameterIds::ampSoftClip, "Amp Soft Clip" },
             { ParameterIds::ampTopBoost, "Amp Top Boost" },
             { ParameterIds::ampBias, "Amp Bias" } }})
        layout.push_back(std::make_unique<APF>(
            juce::ParameterID(item.first, 1), item.second,
            juce::NormalisableRange<float>(0.0f, 100.0f, 0.1f), 0.0f,
            attributesFor(item.first)));

    // Bumpy-only ripple and tonal parameters. 50% is the original character.
    for (const auto& item : std::array<std::pair<const char*, const char*>, 5> {{
             { ParameterIds::bumpyRipple, "Bumpy Ripple" },
             { ParameterIds::bumpyRate, "Bumpy Rate" },
             { ParameterIds::bumpyContour, "Bumpy Contour" },
             { ParameterIds::bumpyBias, "Bumpy Bias" },
             { ParameterIds::bumpyTone, "Bumpy Tone" } }})
        layout.push_back(std::make_unique<APF>(
            juce::ParameterID(item.first, 1), item.second,
            juce::NormalisableRange<float>(0.0f, 100.0f, 0.1f), 50.0f,
            attributesFor(item.first)));

    // Comb-only resonant-delay controls; 50% preserves the existing sound.
    for (const auto& item : std::array<std::pair<const char*, const char*>, 5> {{
             { ParameterIds::combTime, "Comb Time" },
             { ParameterIds::combFeedback, "Comb Feedback" },
             { ParameterIds::combDamp, "Comb Damp" },
             { ParameterIds::combSpread, "Comb Spread" },
             { ParameterIds::combTone, "Comb Tone" } }})
        layout.push_back(std::make_unique<APF>(
            juce::ParameterID(item.first, 1), item.second,
            juce::NormalisableRange<float>(0.0f, 100.0f, 0.1f), 50.0f,
            attributesFor(item.first)));

    // Crackle: neutral positions retain the original stochastic sound.
    for (const auto& item : std::array<std::pair<const char*, const char*>, 5> {{
             { ParameterIds::crackleDensity, "Crackle Density" },
             { ParameterIds::crackleBurst, "Crackle Burst" },
             { ParameterIds::crackleDecay, "Crackle Decay" },
             { ParameterIds::crackleGrit, "Crackle Grit" },
             { ParameterIds::crackleTone, "Crackle Tone" } }})
        layout.push_back(std::make_unique<APF>(
            juce::ParameterID(item.first, 1), item.second,
            juce::NormalisableRange<float>(0.0f, 100.0f, 0.1f), 50.0f,
            attributesFor(item.first)));

    // Original diode-inspired clipper; these are new controls, not AIR DSP.
    for (const auto& item : std::array<std::pair<const char*, const char*>, 5> {{
             { ParameterIds::diodeInputHP, "Diode Input HP" },
             { ParameterIds::diodeEnvelope, "Diode Env Speed" },
             { ParameterIds::diodeShape, "Diode Shape" },
             { ParameterIds::diodeOutputHP, "Diode Output HP" },
             { ParameterIds::diodeOutputLP, "Diode Output LP" } }})
        layout.push_back(std::make_unique<APF>(
            juce::ParameterID(item.first, 1), item.second,
            juce::NormalisableRange<float>(0.0f, 100.0f, 0.1f), 50.0f,
            attributesFor(item.first)));

    // Original Lo-Fi combination processor. No existing distortion DSP is altered.
    for (const auto& item : std::array<std::pair<const char*, const char*>, 7> {{
             { ParameterIds::loFiRate, "Lo-Fi Rate" },
             { ParameterIds::loFiBits, "Lo-Fi Bits" },
             { ParameterIds::loFiClip, "Lo-Fi Clip" },
             { ParameterIds::loFiRectify, "Lo-Fi Rectify" },
             { ParameterIds::loFiNoise, "Lo-Fi Noise" },
             { ParameterIds::loFiPreAA, "Lo-Fi Pre Anti-Alias" },
             { ParameterIds::loFiPostAA, "Lo-Fi Post Anti-Alias" } }})
    {
        const bool midDefault = juce::String(item.first) == ParameterIds::loFiRate
            || juce::String(item.first) == ParameterIds::loFiBits;
        layout.push_back(std::make_unique<APF>(
            juce::ParameterID(item.first, 1), item.second,
            juce::NormalisableRange<float>(0.0f, 100.0f, 0.1f),
            midDefault ? 50.0f : 0.0f, attributesFor(item.first)));
    }

    // Pixelated: neutral 50% preserves original sample hold, quantiser and dither.
    for (const auto& item : std::array<std::pair<const char*, const char*>, 5> {{
             { ParameterIds::pixelatedRate, "Pixelated Rate" },
             { ParameterIds::pixelatedBits, "Pixelated Bits" },
             { ParameterIds::pixelatedDither, "Pixelated Dither" },
             { ParameterIds::pixelatedJitter, "Pixelated Jitter" },
             { ParameterIds::pixelatedTone, "Pixelated Tone" } }})
        layout.push_back(std::make_unique<APF>(
            juce::ParameterID(item.first, 1), item.second,
            juce::NormalisableRange<float>(0.0f, 100.0f, 0.1f), 50.0f,
            attributesFor(item.first)));

    // Rectify: original full-wave shaper stays exact at neutral defaults.
    for (const auto& item : std::array<std::pair<const char*, const char*>, 4> {{
             { ParameterIds::rectifyWave, "Rectify Wave" },
             { ParameterIds::rectifyBias, "Rectify Bias" },
             { ParameterIds::rectifyCurve, "Rectify Curve" },
             { ParameterIds::rectifyTone, "Rectify Tone" } }})
        layout.push_back(std::make_unique<APF>(
            juce::ParameterID(item.first, 1), item.second,
            juce::NormalisableRange<float>(0.0f, 100.0f, 0.1f), 50.0f,
            attributesFor(item.first)));
    layout.push_back(std::make_unique<APF>(
        juce::ParameterID(ParameterIds::rectifyFold, 1), "Rectify Fold",
        juce::NormalisableRange<float>(0.0f, 100.0f, 0.1f), 0.0f,
        percentageAttributes));

    // Soft Clip: the six additions default to the original tanh response.
    for (const auto& item : std::array<std::pair<const char*, const char*>, 5> {{
             { ParameterIds::softClipThreshold, "Soft Clip Threshold" },
             { ParameterIds::softClipKnee, "Soft Clip Knee" },
             { ParameterIds::softClipBias, "Soft Clip Bias" },
             { ParameterIds::softClipBody, "Soft Clip Body" },
             { ParameterIds::softClipTone, "Soft Clip Tone" } }})
        layout.push_back(std::make_unique<APF>(
            juce::ParameterID(item.first, 1), item.second,
            juce::NormalisableRange<float>(0.0f, 100.0f, 0.1f), 50.0f,
            attributesFor(item.first)));

    // Tube-only: neutral positions retain the original standalone Tube shaper.
    for (const auto& item : std::array<std::pair<const char*, const char*>, 5> {{
             { ParameterIds::tubeBias, "Tube Bias" },
             { ParameterIds::tubeHeat, "Tube Heat" },
             { ParameterIds::tubeSag, "Tube Sag" },
             { ParameterIds::tubeBody, "Tube Body" },
             { ParameterIds::tubeTone, "Tube Tone" } }})
        layout.push_back(std::make_unique<APF>(
            juce::ParameterID(item.first, 1), item.second,
            juce::NormalisableRange<float>(0.0f, 100.0f, 0.1f), 50.0f,
            attributesFor(item.first)));

    // Stressed: compression/folding controls are neutral at 50%, OUTPUT 0 dB.
    for (const auto& item : std::array<std::pair<const char*, const char*>, 5> {{
             { ParameterIds::stressedPress, "Stressed Press" },
             { ParameterIds::stressedFold, "Stressed Fold" },
             { ParameterIds::stressedTension, "Stressed Tension" },
             { ParameterIds::stressedBias, "Stressed Bias" },
             { ParameterIds::stressedTone, "Stressed Tone" } }})
        layout.push_back(std::make_unique<APF>(
            juce::ParameterID(item.first, 1), item.second,
            juce::NormalisableRange<float>(0.0f, 100.0f, 0.1f), 50.0f,
            attributesFor(item.first)));

    // Saturation: neutral controls retain the original open arctangent curve.
    for (const auto& item : std::array<std::pair<const char*, const char*>, 5> {{
             { ParameterIds::saturationCurve, "Saturation Curve" },
             { ParameterIds::saturationBias, "Saturation Bias" },
             { ParameterIds::saturationWarm, "Saturation Warm" },
             { ParameterIds::saturationBody, "Saturation Body" },
             { ParameterIds::saturationTone, "Saturation Tone" } }})
        layout.push_back(std::make_unique<APF>(
            juce::ParameterID(item.first, 1), item.second,
            juce::NormalisableRange<float>(0.0f, 100.0f, 0.1f), 50.0f,
            attributesFor(item.first)));

    // Samurai: original blade path remains exact with neutral settings.
    for (const auto& item : std::array<std::pair<const char*, const char*>, 5> {{
             { ParameterIds::samuraiEdge, "Samurai Edge" },
             { ParameterIds::samuraiGate, "Samurai Gate" },
             { ParameterIds::samuraiBlade, "Samurai Blade" },
             { ParameterIds::samuraiRing, "Samurai Ring" },
             { ParameterIds::samuraiTone, "Samurai Tone" } }})
        layout.push_back(std::make_unique<APF>(
            juce::ParameterID(item.first, 1), item.second,
            juce::NormalisableRange<float>(0.0f, 100.0f, 0.1f), 50.0f,
            attributesFor(item.first)));

    // Razor: 50% means the original high-frequency shaper; OUTPUT is unity at 0 dB.
    for (const auto& item : std::array<std::pair<const char*, const char*>, 5> {{
             { ParameterIds::razorEdge, "Razor Edge" },
             { ParameterIds::razorFreq, "Razor Freq" },
             { ParameterIds::razorRing, "Razor Ring" },
             { ParameterIds::razorBite, "Razor Bite" },
             { ParameterIds::razorTone, "Razor Tone" } }})
        layout.push_back(std::make_unique<APF>(
            juce::ParameterID(item.first, 1), item.second,
            juce::NormalisableRange<float>(0.0f, 100.0f, 0.1f), 50.0f,
            attributesFor(item.first)));

    // Lightning: neutral 50% controls preserve its original spark/noise clipper.
    for (const auto& item : std::array<std::pair<const char*, const char*>, 5> {{
             { ParameterIds::lightningSpark, "Lightning Spark" },
             { ParameterIds::lightningReact, "Lightning React" },
             { ParameterIds::lightningClip, "Lightning Clip" },
             { ParameterIds::lightningEdge, "Lightning Edge" },
             { ParameterIds::lightningTone, "Lightning Tone" } }})
        layout.push_back(std::make_unique<APF>(
            juce::ParameterID(item.first, 1), item.second,
            juce::NormalisableRange<float>(0.0f, 100.0f, 0.1f), 50.0f,
            attributesFor(item.first)));

    // Fresh-only exciter and saturation controls. 50% retains the original tone.
    for (const auto& item : std::array<std::pair<const char*, const char*>, 5> {{
             { ParameterIds::freshFrequency, "Fresh Frequency" },
             { ParameterIds::freshExcite, "Fresh Excite" },
             { ParameterIds::freshAir, "Fresh Air" },
             { ParameterIds::freshSaturation, "Fresh Saturation" },
             { ParameterIds::freshTone, "Fresh Tone" } }})
        layout.push_back(std::make_unique<APF>(
            juce::ParameterID(item.first, 1), item.second,
            juce::NormalisableRange<float>(0.0f, 100.0f, 0.1f), 50.0f,
            attributesFor(item.first)));

    // Hard Clip: 50% retains the original threshold, bias, hard knee and tone.
    // FOLD is neutral at zero; OUTPUT is neutral at 0 dB.
    for (const auto& item : std::array<std::pair<const char*, const char*>, 4> {{
             { ParameterIds::hardClipThreshold, "Hard Clip Threshold" },
             { ParameterIds::hardClipBias, "Hard Clip Bias" },
             { ParameterIds::hardClipKnee, "Hard Clip Knee" },
             { ParameterIds::hardClipTone, "Hard Clip Tone" } }})
        layout.push_back(std::make_unique<APF>(
            juce::ParameterID(item.first, 1), item.second,
            juce::NormalisableRange<float>(0.0f, 100.0f, 0.1f), 50.0f,
            attributesFor(item.first)));
    layout.push_back(std::make_unique<APF>(
        juce::ParameterID(ParameterIds::hardClipFold, 1), "Hard Clip Fold",
        juce::NormalisableRange<float>(0.0f, 100.0f, 0.1f), 0.0f,
        percentageAttributes));

    // Fuzz-only gate, asymmetric clipping, pre-emphasis, post-tone and trim.
    // 50% preserves the original high-gain Fuzz; OUTPUT defaults to 0 dB.
    for (const auto& item : std::array<std::pair<const char*, const char*>, 5> {{
             { ParameterIds::fuzzGate, "Fuzz Gate" },
             { ParameterIds::fuzzBias, "Fuzz Bias" },
             { ParameterIds::fuzzClip, "Fuzz Clip" },
             { ParameterIds::fuzzBody, "Fuzz Body" },
             { ParameterIds::fuzzTone, "Fuzz Tone" } }})
        layout.push_back(std::make_unique<APF>(
            juce::ParameterID(item.first, 1), item.second,
            juce::NormalisableRange<float>(0.0f, 100.0f, 0.1f), 50.0f,
            attributesFor(item.first)));

    // Asym-only tonal and waveshaping controls, with neutral defaults.
    for (const auto& item : std::array<std::pair<const char*, const char*>, 2> {{
             { ParameterIds::asymBias, "Asym Bias" },
             { ParameterIds::asymSkew, "Asym Skew" } }})
        layout.push_back(std::make_unique<APF>(
            juce::ParameterID(item.first, 1), item.second,
            juce::NormalisableRange<float>(-100.0f, 100.0f, 0.1f), 0.0f,
            attributesFor(item.first)));
    for (const auto& item : std::array<std::pair<const char*, const char*>, 2> {{
             { ParameterIds::asymShape, "Asym Shape" },
             { ParameterIds::asymTone, "Asym Tone" } }})
        layout.push_back(std::make_unique<APF>(
            juce::ParameterID(item.first, 1), item.second,
            juce::NormalisableRange<float>(0.0f, 100.0f, 0.1f), 50.0f,
            attributesFor(item.first)));

    // Global seven-band EQ, bypassed by default for a neutral init patch.
    layout.push_back(std::make_unique<APB>(
        juce::ParameterID(ParameterIds::eqEnabled, 1), "Graphic EQ On", false));
    layout.push_back(std::make_unique<APC>(
        juce::ParameterID(ParameterIds::eqMode, 1), "Graphic EQ Mode",
        juce::StringArray { "Pre", "Emph", "Post" }, 0));
    for (int band = 0; band < crusher::eq::bandCount; ++band)
    {
        const juce::String label = "EQ Band " + juce::String(band + 1);
        layout.push_back(std::make_unique<APF>(
            juce::ParameterID(eqParameterId(band, "Freq"), 1),
            label + " Frequency",
            juce::NormalisableRange<float>(20.0f, 20000.0f, 0.01f, 0.28f),
            crusher::eq::defaultFrequencies[static_cast<size_t>(band)],
            juce::AudioParameterFloatAttributes().withLabel("Hz")));
        layout.push_back(std::make_unique<APF>(
            juce::ParameterID(eqParameterId(band, "Gain"), 1),
            label + " Gain", juce::NormalisableRange<float>(-18.0f, 18.0f, 0.01f),
            0.0f, juce::AudioParameterFloatAttributes().withLabel("dB")));
        layout.push_back(std::make_unique<APF>(
            juce::ParameterID(eqParameterId(band, "Q"), 1),
            label + " Width", juce::NormalisableRange<float>(0.35f, 8.0f, 0.01f),
            1.0f));
        layout.push_back(std::make_unique<APC>(
            juce::ParameterID(eqParameterId(band, "Shape"), 1),
            label + " Shape",
            juce::StringArray { "Bell", "Low Shelf", "High Shelf", "Notch",
                "Low Cut", "High Cut" }, 0));
    }

    layout.push_back(std::make_unique<APB>(
        juce::ParameterID(ParameterIds::distortionEnabled, 1),
        "Distortion On", true));
    layout.push_back(std::make_unique<APF>(
        juce::ParameterID(ParameterIds::mech, 1), "Mech Drive",
        juce::NormalisableRange<float>(0.0f, 100.0f, 0.1f), 0.0f,
        percentageAttributes));
    layout.push_back(std::make_unique<APF>(
        juce::ParameterID(ParameterIds::tube, 1), "Tube Drive",
        juce::NormalisableRange<float>(0.0f, 100.0f, 0.1f), 0.0f,
        percentageAttributes));
    // Hump-specific extensions: neutral values are exact no-ops around
    // the original Mech -> Filter -> Tube processing path.
    for (const auto& item : std::array<std::pair<const char*, const char*>, 3> {{
             { ParameterIds::humpBody, "Hump Body" },
             { ParameterIds::humpBias, "Hump Bias" },
             { ParameterIds::humpTone, "Hump Tone" } }})
        layout.push_back(std::make_unique<APF>(
            juce::ParameterID(item.first, 1), item.second,
            juce::NormalisableRange<float>(0.0f, 100.0f, 0.1f), 50.0f,
            attributesFor(item.first)));
    layout.push_back(std::make_unique<APF>(
        juce::ParameterID(ParameterIds::humpFold, 1), "Hump Fold",
        juce::NormalisableRange<float>(0.0f, 100.0f, 0.1f), 0.0f,
        percentageAttributes));
    layout.push_back(std::make_unique<APB>(
        juce::ParameterID(ParameterIds::filterEnabled, 1), "Filter On", false));
    layout.push_back(std::make_unique<APF>(
        juce::ParameterID(ParameterIds::filterCutoff, 1), "Filter Cutoff",
        juce::NormalisableRange<float>(0.0f, 100.0f, 0.1f), 100.0f,
        attributesFor(ParameterIds::filterCutoff)));
    layout.push_back(std::make_unique<APF>(
        juce::ParameterID(ParameterIds::filterResonance, 1), "Filter Resonance",
        juce::NormalisableRange<float>(0.0f, 100.0f, 0.1f), 0.0f,
        attributesFor(ParameterIds::filterResonance)));
    layout.push_back(std::make_unique<APC>(
        juce::ParameterID(ParameterIds::filterShape, 1), "Filter Shape",
        juce::StringArray { "Low-pass", "Band-pass", "High-pass" }, 0));
    // The global envelope is off by default, preserving all old sounds.
    layout.push_back(std::make_unique<APB>(
        juce::ParameterID(ParameterIds::envEnabled, 1), "Envelope Enabled", false));
    layout.push_back(std::make_unique<APF>(
        juce::ParameterID(ParameterIds::envSensitivity, 1), "Envelope Sensitivity",
        juce::NormalisableRange<float>(-24.0f, 24.0f, 0.1f), 6.0f,
        juce::AudioParameterFloatAttributes().withLabel("dB")));
    layout.push_back(std::make_unique<APF>(
        juce::ParameterID(ParameterIds::envAttack, 1), "Envelope Attack",
        juce::NormalisableRange<float>(1.0f, 200.0f, 0.1f, 0.4f), 15.0f,
        juce::AudioParameterFloatAttributes().withLabel("ms")));
    layout.push_back(std::make_unique<APF>(
        juce::ParameterID(ParameterIds::envRelease, 1), "Envelope Release",
        juce::NormalisableRange<float>(20.0f, 1500.0f, 0.1f, 0.4f), 250.0f,
        juce::AudioParameterFloatAttributes().withLabel("ms")));
    layout.push_back(std::make_unique<APF>(
        juce::ParameterID(ParameterIds::envDepth, 1), "Envelope Depth",
        juce::NormalisableRange<float>(-100.0f, 100.0f, 0.1f), 65.0f,
        percentageAttributes));
    layout.push_back(std::make_unique<APB>(
        juce::ParameterID(ParameterIds::compEnabled, 1), "Compressor On", false));
    layout.push_back(std::make_unique<APF>(
        juce::ParameterID(ParameterIds::compAmount, 1), "Compressor Amount",
        juce::NormalisableRange<float>(0.0f, 100.0f, 0.1f), 0.0f,
        percentageAttributes));
    layout.push_back(std::make_unique<APB>(
        juce::ParameterID(ParameterIds::compPhat, 1), "Phat Detector", false));
    layout.push_back(std::make_unique<APF>(
        juce::ParameterID(ParameterIds::drive, 1), "Distortion Amount",
        juce::NormalisableRange<float>(0.0f, 100.0f, 0.1f), 0.0f,
        percentageAttributes));
    layout.push_back(std::make_unique<APF>(
        juce::ParameterID(ParameterIds::mix, 1), "Mix",
        juce::NormalisableRange<float>(0.0f, 100.0f, 0.1f), 35.0f,
        juce::AudioParameterFloatAttributes().withLabel("%")
            .withStringFromValueFunction([](float value, int)
            { return juce::String(2.0f * value - 100.0f, 1); })
            .withValueFromStringFunction([](const juce::String& text)
            { return juce::jlimit(0.0f, 100.0f, 50.0f + 0.5f * text.getFloatValue()); })));
    layout.push_back(std::make_unique<APF>(
        juce::ParameterID(ParameterIds::output, 1), "Output", outputRange,
        0.0f, juce::AudioParameterFloatAttributes().withLabel("dB")));
    layout.push_back(std::make_unique<APB>(
        juce::ParameterID(ParameterIds::bypass, 1), "Bypass", false));

    layout.push_back(std::make_unique<APB>(juce::ParameterID("sequencerMasterEnabled", 1), "Sequencer Master Enabled", true));
    const auto defaultSteps = crusher::sequencer::makeWaveform(crusher::sequencer::Waveform::sine, false);
    for (int bank = 0; bank < crusher::sequencer::bankCount; ++bank)
    {
        const auto bankName = "SEQ " + juce::String(bank + 1);
        layout.push_back(std::make_unique<APB>(
            juce::ParameterID(crusher::sequencer::bankId("sequencerEnabled", bank), 1), bankName + " Enabled", bank == 0));
        layout.push_back(std::make_unique<APB>(
            juce::ParameterID(crusher::sequencer::bankId("sequencerHostSync", bank), 1), bankName + " Host Sync", true));
        layout.push_back(std::make_unique<APC>(
            juce::ParameterID(crusher::sequencer::bankId("sequencerRate", bank), 1), bankName + " Rate",
            juce::StringArray { "1/128", "1/64T", "1/64", "1/32T", "1/32",
                "1/16T", "1/16", "1/8T", "1/8", "1/4T", "1/4", "1/2T",
                "1/2", "1/1" }, 6));
        layout.push_back(std::make_unique<API>(
            juce::ParameterID(crusher::sequencer::bankId("sequencerStart", bank), 1), bankName + " Start", 1,
            crusher::sequencer::stepCount - 1, 1));
        layout.push_back(std::make_unique<API>(
            juce::ParameterID(crusher::sequencer::bankId("sequencerEnd", bank), 1), bankName + " End", 2,
            crusher::sequencer::stepCount, crusher::sequencer::stepCount));
        layout.push_back(std::make_unique<APB>(
            juce::ParameterID(crusher::sequencer::bankId("sequencerRangeLink", bank), 1),
            bankName + " Range Link", false));
        layout.push_back(std::make_unique<APC>(
            juce::ParameterID(crusher::sequencer::bankId("sequencerDirection", bank), 1), bankName + " Direction",
            juce::StringArray { "Forward", "Bounce", "Reverse", "Played", "Random", "Once" },
            0));
        layout.push_back(std::make_unique<APB>(
            juce::ParameterID(crusher::sequencer::bankId("sequencerBipolar", bank), 1), bankName + " Bipolar", false));
        layout.push_back(std::make_unique<APB>(
            juce::ParameterID(crusher::sequencer::bankId("sequencerUnipolarNegative", bank), 1),
            bankName + " Unipolar Negative", false));
        layout.push_back(std::make_unique<APF>(
            juce::ParameterID(crusher::sequencer::bankId("sequencerAttack", bank), 1), bankName + " Attack",
            juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.0f,
            targetDepthAttributes));
        layout.push_back(std::make_unique<APF>(
            juce::ParameterID(crusher::sequencer::bankId("sequencerRelease", bank), 1), bankName + " Release",
            juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.0f,
            targetDepthAttributes));
        layout.push_back(std::make_unique<APF>(
            juce::ParameterID(crusher::sequencer::bankId("sequencerPeak", bank), 1), bankName + " Depth",
            juce::NormalisableRange<float>(-1.0f, 1.0f, 0.001f), 0.0f,
            sequencerDepthOffsetAttributes));
        layout.push_back(std::make_unique<APF>(
            juce::ParameterID(crusher::sequencer::bankId("sequencerMove", bank), 1), bankName + " Offset",
            juce::NormalisableRange<float>(-1.0f, 1.0f, 0.001f), 0.0f,
            sequencerDepthOffsetAttributes));
        for (int step = 0; step < crusher::sequencer::stepCount; ++step)
            layout.push_back(std::make_unique<APF>(
                juce::ParameterID(crusher::sequencer::stepParameterId(step, bank), 1),
                bankName + " Step " + juce::String(step + 1),
                juce::NormalisableRange<float>(0.0f, 1.0f, 0.0001f), defaultSteps[static_cast<size_t>(step)]));

        juce::StringArray targetNames { "None" };
        for (const auto& target : crusher::sequencer::targets)
            targetNames.add(target.displayName);
        for (int slot = 0; slot < crusher::sequencer::targetSlotCount; ++slot)
        {
            layout.push_back(std::make_unique<APC>(
                juce::ParameterID(crusher::sequencer::targetParameterId(slot, bank), 1),
                bankName + " Target " + juce::String(slot + 1), targetNames, 0,
                juce::AudioParameterChoiceAttributes().withAutomatable(false)));
            layout.push_back(std::make_unique<APB>(
                juce::ParameterID(
                    crusher::sequencer::targetEnabledParameterId(slot, bank), 1),
                bankName + " Target " + juce::String(slot + 1) + " Enabled", true));
            layout.push_back(std::make_unique<APF>(
                juce::ParameterID(
                    crusher::sequencer::targetDepthParameterId(slot, bank), 1),
                bankName + " Target " + juce::String(slot + 1) + " Depth",
                juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 1.0f,
                targetDepthAttributes));
            layout.push_back(std::make_unique<APF>(
                juce::ParameterID(crusher::sequencer::targetPhaseParameterId(slot, bank), 1),
                bankName + " Target " + juce::String(slot + 1) + " Phase",
                juce::NormalisableRange<float>(0.0f, 1.0f, 1.0f / 360.0f), 0.0f,
                targetPhaseAttributes));
        }

    }

    layout.push_back(std::make_unique<APF>(
        juce::ParameterID("sequencerGateShortLength", 1),
        "Sequencer Gate Short Length",
        juce::NormalisableRange<float>(0.10f, 0.60f, 0.01f), 0.50f,
        targetDepthAttributes));
    layout.push_back(std::make_unique<APF>(
        juce::ParameterID("sequencerGateLongLength", 1),
        "Sequencer Gate Long Length",
        juce::NormalisableRange<float>(0.65f, 0.95f, 0.01f), 0.90f,
        targetDepthAttributes));
    for (int step = 0; step < crusher::sequencer::stepCount; ++step)
        layout.push_back(std::make_unique<APC>(
            juce::ParameterID(crusher::sequencer::gateStepParameterId(step), 1),
            "Sequencer Gate Step " + juce::String(step + 1),
            juce::StringArray { "Off", "Short", "Long", "Rest" },
            static_cast<int>(crusher::sequencer::GateStepMode::rest)));
    layout.push_back(std::make_unique<APC>(
        juce::ParameterID("sequencerGateMode", 1), "Sequencer Gate Mode",
        juce::StringArray { "Input", "Effect", "Output", "Off" }, 0));

    const auto gateTimeAttributes = juce::AudioParameterFloatAttributes()
        .withLabel("ms")
        .withStringFromValueFunction([](float value, int) { return juce::String(value, 1) + " ms"; })
        .withValueFromStringFunction([](const juce::String& text) { return text.getFloatValue(); });
    for (const auto* id : { "sequencerGateAttack", "sequencerGateRelease" })
        layout.push_back(std::make_unique<APF>(juce::ParameterID(id, 1),
            juce::String(id) == "sequencerGateAttack" ? "Gate Attack" : "Gate Release",
            juce::NormalisableRange<float>(1.0f, 100.0f, 0.1f), 2.0f, gateTimeAttributes));

    // Retain the existing ENV destination catalogue independently of the SEQ banks.
    juce::StringArray envelopeTargetNames { "None" };
    for (int i = 1; i <= crusher::sequencer::envelopeTargetCount; ++i)
    {
        const auto target = crusher::sequencer::targetForEnvelopeChoice(i);
        envelopeTargetNames.add(crusher::sequencer::targets[static_cast<size_t>(target - 1)].displayName);
    }
    for (int slot = 0; slot < envelopeSlotCount; ++slot)
        layout.push_back(std::make_unique<APC>(
            juce::ParameterID("envTarget" + juce::String(slot + 1), 1),
            "Envelope Target " + juce::String(slot + 1), envelopeTargetNames, 0));

    // Codec: an original model with five independent, host-automatable controls.
    // The new type is appended to preserve all existing numeric type IDs.
    for (const auto& item : std::array<std::pair<const char*, const char*>, 5> {{
             { ParameterIds::codecMode, "Codec Algorithm" },
             { ParameterIds::codecRate, "Codec Rate" },
             { ParameterIds::codecBits, "Codec Bits" },
             { ParameterIds::codecDamage, "Codec Damage" },
             { ParameterIds::codecTone, "Codec Tone" } }})
    {
        const float initial = juce::String(item.first) == ParameterIds::codecMode ? 90.0f
            : (juce::String(item.first) == ParameterIds::codecRate ? 35.0f : 50.0f);
        layout.push_back(std::make_unique<APF>(
            juce::ParameterID(item.first, 1), item.second,
            juce::NormalisableRange<float>(0.0f, 100.0f, 0.1f), initial,
            attributesFor(item.first)));
    }

    // Vocal is appended after Codec; no earlier saved parameter IDs or model
    // indices change. The separate distortion OUTPUT stays shared.
    for (const auto& item : std::array<std::pair<const char*, const char*>, 5> {{
             { ParameterIds::vocalCharacter, "Vocal Character" },
             { ParameterIds::vocalBody, "Vocal Body" },
             { ParameterIds::vocalPresence, "Vocal Presence" },
             { ParameterIds::vocalBite, "Vocal Bite" },
             { ParameterIds::vocalSmooth, "Vocal Smooth" } }})
        layout.push_back(std::make_unique<APF>(
            juce::ParameterID(item.first, 1), item.second,
            juce::NormalisableRange<float>(0.0f, 100.0f, 0.1f), 50.0f,
            attributesFor(item.first)));

    // Cascade follows Vocal: all earlier model indices and parameter IDs survive.
    for (const auto& item : std::array<std::pair<const char*, const char*>, 5> {{
             { ParameterIds::cascadeStages, "Cascade Stages" },
             { ParameterIds::cascadeVariation, "Cascade Variation" },
             { ParameterIds::cascadeEmphasis, "Cascade Emphasis" },
             { ParameterIds::cascadeBias, "Cascade Bias" },
             { ParameterIds::cascadePunch, "Cascade Punch" } }})
        layout.push_back(std::make_unique<APF>(
            juce::ParameterID(item.first, 1), item.second,
            juce::NormalisableRange<float>(0.0f, 100.0f, 0.1f), 50.0f,
            attributesFor(item.first)));

    // Sampler follows Cascade: all earlier model indices and parameter IDs survive.
    for (const auto& item : std::array<std::pair<const char*, const char*>, 5> {{
             { ParameterIds::samplerModel, "Sampler Model" },
             { ParameterIds::samplerRate, "Sampler Rate" },
             { ParameterIds::samplerBits, "Sampler Bits" },
             { ParameterIds::samplerColour, "Sampler Colour" },
             { ParameterIds::samplerPunch, "Sampler Punch" } }})
        layout.push_back(std::make_unique<APF>(
            juce::ParameterID(item.first, 1), item.second,
            juce::NormalisableRange<float>(0.0f, 100.0f, 0.1f), (item.first == ParameterIds::samplerModel ? 0.0f :
             item.first == ParameterIds::samplerRate ? 35.0f :
             item.first == ParameterIds::samplerBits ? 67.0f : 50.0f),
            attributesFor(item.first)));

    // Noise is appended; every earlier model index and parameter ID survives.
    for (const auto& item : std::array<std::pair<const char*, const char*>, 5> {{
             { ParameterIds::noiseAttack, "Noise Attack" },
             { ParameterIds::noiseRelease, "Noise Release" },
             { ParameterIds::noiseDynamics, "Noise Dynamics" },
             { ParameterIds::noiseTone, "Noise Tone" },
             { ParameterIds::noiseWidth, "Noise Width" } }})
    {
        const float initial = item.first == ParameterIds::noiseAttack ? 40.0f
            : item.first == ParameterIds::noiseRelease ? 45.0f
            : item.first == ParameterIds::noiseWidth ? 75.0f : 50.0f;
        layout.push_back(std::make_unique<APF>(
            juce::ParameterID(item.first, 1), item.second,
            juce::NormalisableRange<float>(0.0f, 100.0f, 0.1f), initial,
            attributesFor(item.first)));
    }

    return { layout.begin(), layout.end() };
}

void CrusherAudioProcessor::bindParameterPointers()
{
    const auto bind = [this](const juce::String& id)
    {
        auto* value = parameters.getRawParameterValue(id);
        jassert(value != nullptr);
        return value;
    };
    raw.distortionType = bind(ParameterIds::distortionType);
    raw.distortionEnabled = bind(ParameterIds::distortionEnabled);
    raw.drive = bind(ParameterIds::drive);
    raw.ampCabinet = bind(ParameterIds::ampCabinet);
    raw.distMode = bind(ParameterIds::distMode);
    raw.distOutput = bind(ParameterIds::distOutput);
    raw.ampSoftClip = bind(ParameterIds::ampSoftClip);
    raw.ampTopBoost = bind(ParameterIds::ampTopBoost);
    raw.ampBias = bind(ParameterIds::ampBias);
    raw.bumpyRipple = bind(ParameterIds::bumpyRipple);
    raw.bumpyRate = bind(ParameterIds::bumpyRate);
    raw.bumpyContour = bind(ParameterIds::bumpyContour);
    raw.bumpyBias = bind(ParameterIds::bumpyBias);
    raw.bumpyTone = bind(ParameterIds::bumpyTone);
    raw.combTime = bind(ParameterIds::combTime);
    raw.combFeedback = bind(ParameterIds::combFeedback);
    raw.combDamp = bind(ParameterIds::combDamp);
    raw.combSpread = bind(ParameterIds::combSpread);
    raw.combTone = bind(ParameterIds::combTone);
    raw.crackleDensity = bind(ParameterIds::crackleDensity);
    raw.crackleBurst = bind(ParameterIds::crackleBurst);
    raw.crackleDecay = bind(ParameterIds::crackleDecay);
    raw.crackleGrit = bind(ParameterIds::crackleGrit);
    raw.crackleTone = bind(ParameterIds::crackleTone);
    raw.diodeInputHP = bind(ParameterIds::diodeInputHP);
    raw.diodeEnvelope = bind(ParameterIds::diodeEnvelope);
    raw.diodeShape = bind(ParameterIds::diodeShape);
    raw.diodeOutputHP = bind(ParameterIds::diodeOutputHP);
    raw.diodeOutputLP = bind(ParameterIds::diodeOutputLP);
    raw.codecMode = bind(ParameterIds::codecMode);
    raw.codecRate = bind(ParameterIds::codecRate);
    raw.codecBits = bind(ParameterIds::codecBits);
    raw.codecDamage = bind(ParameterIds::codecDamage);
    raw.codecTone = bind(ParameterIds::codecTone);
    raw.vocalCharacter = bind(ParameterIds::vocalCharacter);
    raw.vocalBody = bind(ParameterIds::vocalBody);
    raw.vocalPresence = bind(ParameterIds::vocalPresence);
    raw.vocalBite = bind(ParameterIds::vocalBite);
    raw.vocalSmooth = bind(ParameterIds::vocalSmooth);
    raw.cascadeStages = bind(ParameterIds::cascadeStages);
    raw.cascadeVariation = bind(ParameterIds::cascadeVariation);
    raw.cascadeEmphasis = bind(ParameterIds::cascadeEmphasis);
    raw.cascadeBias = bind(ParameterIds::cascadeBias);
    raw.cascadePunch = bind(ParameterIds::cascadePunch);
    raw.samplerModel = bind(ParameterIds::samplerModel);
    raw.samplerRate = bind(ParameterIds::samplerRate);
    raw.samplerBits = bind(ParameterIds::samplerBits);
    raw.samplerColour = bind(ParameterIds::samplerColour);
    raw.samplerPunch = bind(ParameterIds::samplerPunch);
    raw.noiseAttack = bind(ParameterIds::noiseAttack);
    raw.noiseRelease = bind(ParameterIds::noiseRelease);
    raw.noiseDynamics = bind(ParameterIds::noiseDynamics);
    raw.noiseTone = bind(ParameterIds::noiseTone);
    raw.noiseWidth = bind(ParameterIds::noiseWidth);
    raw.loFiRate = bind(ParameterIds::loFiRate);
    raw.loFiBits = bind(ParameterIds::loFiBits);
    raw.loFiClip = bind(ParameterIds::loFiClip);
    raw.loFiRectify = bind(ParameterIds::loFiRectify);
    raw.loFiNoise = bind(ParameterIds::loFiNoise);
    raw.loFiPreAA = bind(ParameterIds::loFiPreAA);
    raw.loFiPostAA = bind(ParameterIds::loFiPostAA);
    raw.lightningSpark = bind(ParameterIds::lightningSpark);
    raw.lightningReact = bind(ParameterIds::lightningReact);
    raw.lightningClip = bind(ParameterIds::lightningClip);
    raw.lightningEdge = bind(ParameterIds::lightningEdge);
    raw.lightningTone = bind(ParameterIds::lightningTone);
    raw.pixelatedRate = bind(ParameterIds::pixelatedRate);
    raw.pixelatedBits = bind(ParameterIds::pixelatedBits);
    raw.pixelatedDither = bind(ParameterIds::pixelatedDither);
    raw.pixelatedJitter = bind(ParameterIds::pixelatedJitter);
    raw.pixelatedTone = bind(ParameterIds::pixelatedTone);
    raw.rectifyWave = bind(ParameterIds::rectifyWave);
    raw.rectifyBias = bind(ParameterIds::rectifyBias);
    raw.rectifyCurve = bind(ParameterIds::rectifyCurve);
    raw.rectifyFold = bind(ParameterIds::rectifyFold);
    raw.rectifyTone = bind(ParameterIds::rectifyTone);
    raw.softClipThreshold = bind(ParameterIds::softClipThreshold);
    raw.softClipKnee = bind(ParameterIds::softClipKnee);
    raw.softClipBias = bind(ParameterIds::softClipBias);
    raw.softClipBody = bind(ParameterIds::softClipBody);
    raw.softClipTone = bind(ParameterIds::softClipTone);
    raw.tubeBias = bind(ParameterIds::tubeBias);
    raw.tubeHeat = bind(ParameterIds::tubeHeat);
    raw.tubeSag = bind(ParameterIds::tubeSag);
    raw.tubeBody = bind(ParameterIds::tubeBody);
    raw.tubeTone = bind(ParameterIds::tubeTone);
    raw.stressedPress = bind(ParameterIds::stressedPress);
    raw.stressedFold = bind(ParameterIds::stressedFold);
    raw.stressedTension = bind(ParameterIds::stressedTension);
    raw.stressedBias = bind(ParameterIds::stressedBias);
    raw.stressedTone = bind(ParameterIds::stressedTone);
    raw.saturationCurve = bind(ParameterIds::saturationCurve);
    raw.saturationBias = bind(ParameterIds::saturationBias);
    raw.saturationWarm = bind(ParameterIds::saturationWarm);
    raw.saturationBody = bind(ParameterIds::saturationBody);
    raw.saturationTone = bind(ParameterIds::saturationTone);
    raw.samuraiEdge = bind(ParameterIds::samuraiEdge);
    raw.samuraiGate = bind(ParameterIds::samuraiGate);
    raw.samuraiBlade = bind(ParameterIds::samuraiBlade);
    raw.samuraiRing = bind(ParameterIds::samuraiRing);
    raw.samuraiTone = bind(ParameterIds::samuraiTone);
    raw.razorEdge = bind(ParameterIds::razorEdge);
    raw.razorFreq = bind(ParameterIds::razorFreq);
    raw.razorRing = bind(ParameterIds::razorRing);
    raw.razorBite = bind(ParameterIds::razorBite);
    raw.razorTone = bind(ParameterIds::razorTone);
    raw.freshFrequency = bind(ParameterIds::freshFrequency);
    raw.freshExcite = bind(ParameterIds::freshExcite);
    raw.freshAir = bind(ParameterIds::freshAir);
    raw.freshSaturation = bind(ParameterIds::freshSaturation);
    raw.freshTone = bind(ParameterIds::freshTone);
    raw.fuzzGate = bind(ParameterIds::fuzzGate);
    raw.fuzzBias = bind(ParameterIds::fuzzBias);
    raw.fuzzClip = bind(ParameterIds::fuzzClip);
    raw.fuzzBody = bind(ParameterIds::fuzzBody);
    raw.fuzzTone = bind(ParameterIds::fuzzTone);
    raw.hardClipThreshold = bind(ParameterIds::hardClipThreshold);
    raw.hardClipBias = bind(ParameterIds::hardClipBias);
    raw.hardClipKnee = bind(ParameterIds::hardClipKnee);
    raw.hardClipFold = bind(ParameterIds::hardClipFold);
    raw.hardClipTone = bind(ParameterIds::hardClipTone);
    raw.asymBias = bind(ParameterIds::asymBias);
    raw.asymSkew = bind(ParameterIds::asymSkew);
    raw.asymShape = bind(ParameterIds::asymShape);
    raw.asymTone = bind(ParameterIds::asymTone);
    raw.eqEnabled = bind(ParameterIds::eqEnabled);
    raw.eqMode = bind(ParameterIds::eqMode);
    for (int band = 0; band < crusher::eq::bandCount; ++band)
    {
        const auto index = static_cast<size_t>(band);
        raw.eqFrequency[index] = bind(eqParameterId(band, "Freq"));
        raw.eqGain[index] = bind(eqParameterId(band, "Gain"));
        raw.eqQ[index] = bind(eqParameterId(band, "Q"));
        raw.eqShape[index] = bind(eqParameterId(band, "Shape"));
    }
    raw.mech = bind(ParameterIds::mech);
    raw.tube = bind(ParameterIds::tube);
    raw.humpBody = bind(ParameterIds::humpBody);
    raw.humpBias = bind(ParameterIds::humpBias);
    raw.humpFold = bind(ParameterIds::humpFold);
    raw.humpTone = bind(ParameterIds::humpTone);
    raw.filterEnabled = bind(ParameterIds::filterEnabled);
    raw.filterCutoff = bind(ParameterIds::filterCutoff);
    raw.filterResonance = bind(ParameterIds::filterResonance);
    raw.filterShape = bind(ParameterIds::filterShape);
    raw.envEnabled = bind(ParameterIds::envEnabled);
    raw.envSensitivity = bind(ParameterIds::envSensitivity);
    raw.envAttack = bind(ParameterIds::envAttack);
    raw.envRelease = bind(ParameterIds::envRelease);
    raw.envDepth = bind(ParameterIds::envDepth);
    for (int slot = 0; slot < envelopeSlotCount; ++slot)
        raw.envTargets[static_cast<size_t>(slot)] = bind(
            "envTarget" + juce::String(slot + 1));
    raw.compEnabled = bind(ParameterIds::compEnabled);
    raw.compAmount = bind(ParameterIds::compAmount);
    raw.compPhat = bind(ParameterIds::compPhat);
    raw.mix = bind(ParameterIds::mix);
    raw.output = bind(ParameterIds::output);
    raw.bypass = bind(ParameterIds::bypass);
    masterSequencerEnabled = bind("sequencerMasterEnabled");
    for (int bank = 0; bank < crusher::sequencer::bankCount; ++bank)
    {
        auto& bankRaw = bank == 0 ? raw : extraBanks[static_cast<size_t>(bank - 1)];
        bankRaw.sequencerEnabled = bind(crusher::sequencer::bankId("sequencerEnabled", bank));
        bankRaw.sequencerHostSync = bind(crusher::sequencer::bankId("sequencerHostSync", bank));
        bankRaw.sequencerRate = bind(crusher::sequencer::bankId("sequencerRate", bank));
        bankRaw.sequencerStart = bind(crusher::sequencer::bankId("sequencerStart", bank));
        bankRaw.sequencerEnd = bind(crusher::sequencer::bankId("sequencerEnd", bank));
        bankRaw.sequencerDirection = bind(crusher::sequencer::bankId("sequencerDirection", bank));
        bankRaw.sequencerBipolar = bind(crusher::sequencer::bankId("sequencerBipolar", bank));
        bankRaw.sequencerUnipolarNegative = bind(crusher::sequencer::bankId("sequencerUnipolarNegative", bank));
        bankRaw.sequencerAttack = bind(crusher::sequencer::bankId("sequencerAttack", bank));
        bankRaw.sequencerRelease = bind(crusher::sequencer::bankId("sequencerRelease", bank));
        bankRaw.sequencerPeak = bind(crusher::sequencer::bankId("sequencerPeak", bank));
        bankRaw.sequencerMove = bind(crusher::sequencer::bankId("sequencerMove", bank));
        for (int step = 0; step < crusher::sequencer::stepCount; ++step)
        {
            const auto index = static_cast<size_t>(step);
            bankRaw.sequencerSteps[index] = bind(
                crusher::sequencer::stepParameterId(step, bank));
        }
        for (int slot = 0; slot < crusher::sequencer::targetSlotCount; ++slot)
        {
            const auto index = static_cast<size_t>(slot);
            bankRaw.sequencerTargets[index] = bind(
                crusher::sequencer::targetParameterId(slot, bank));
            bankRaw.sequencerTargetEnabled[index] = bind(
                crusher::sequencer::targetEnabledParameterId(slot, bank));
            bankRaw.sequencerTargetDepth[index] = bind(
                crusher::sequencer::targetDepthParameterId(slot, bank));
            bankRaw.sequencerTargetPhase[index] = bind(crusher::sequencer::targetPhaseParameterId(slot, bank));
        }
    }
    raw.sequencerGateShortLength = bind("sequencerGateShortLength");
    raw.sequencerGateLongLength = bind("sequencerGateLongLength");
    raw.sequencerGateAttack = bind("sequencerGateAttack");
    raw.sequencerGateRelease = bind("sequencerGateRelease");
    raw.sequencerGateMode = bind("sequencerGateMode");
    for (int step = 0; step < crusher::sequencer::stepCount; ++step)
        raw.sequencerGateSteps[static_cast<size_t>(step)] = bind(crusher::sequencer::gateStepParameterId(step));
    for (size_t target = 0; target < crusher::sequencer::targets.size(); ++target)
    {
        const auto& info = crusher::sequencer::targets[target];
        auto* parameter = parameters.getParameter(info.parameterId);
        sequencerTargetParameters[target] = parameter;
        using Response = crusher::sequencer::TargetResponse;
        const bool mirrored = info.response == Response::mirrored ||
            (info.response == Response::automatic &&
                (dynamic_cast<juce::AudioParameterBool*>(parameter) != nullptr ||
                 dynamic_cast<juce::AudioParameterChoice*>(parameter) != nullptr));
        // Cache the legal number of states once, outside the audio callback.
        // Explicit float-backed radio selectors have a linear integer range.
        if (mirrored && parameter != nullptr)
        {
            if (dynamic_cast<juce::AudioParameterBool*>(parameter) != nullptr)
                sequencerSelectorChoiceCounts[target] = 2;
            else if (dynamic_cast<juce::AudioParameterChoice*>(parameter) != nullptr)
                sequencerSelectorChoiceCounts[target] = parameter->getNumSteps();
            else
            {
                const auto& range = parameter->getNormalisableRange();
                sequencerSelectorChoiceCounts[target] = range.interval > 0.0f
                    ? juce::jmax(1, juce::roundToInt((range.end-range.start)/range.interval)+1) : 0;
            }
        }
    }
}

float CrusherAudioProcessor::load(const std::atomic<float>* value) noexcept
{
    const float loaded = value != nullptr
        ? value->load(std::memory_order_relaxed) : 0.0f;
    return std::isfinite(loaded) ? loaded : 0.0f;
}

crusher::sequencer::TargetLayout CrusherAudioProcessor::sequencerTargetLayout() const noexcept
{
    crusher::sequencer::TargetLayout layout;
    for (int bank = 0; bank < crusher::sequencer::bankCount; ++bank)
    {
        const auto& bankRaw = bankPointers(bank);
        for (size_t slot = 0; slot < bankRaw.sequencerTargets.size(); ++slot)
            layout.choices[static_cast<size_t>(bank)][slot] = juce::roundToInt(load(bankRaw.sequencerTargets[slot]));
    }
    return layout;
}

bool CrusherAudioProcessor::validateSequencerTargetState(const juce::ValueTree& state)
{
    using namespace crusher::sequencer;
    TargetLayout layout;
    for (int bank = 0; bank < bankCount; ++bank)
        for (int slot = 0; slot < targetSlotCount; ++slot)
        {
            const auto id = targetParameterId(slot, bank);
            int matches = 0;
            for (int i = 0; i < state.getNumChildren(); ++i)
            {
                const auto child = state.getChild(i);
                if (child.getProperty("id").toString() != id) continue;
                if (++matches != 1 || !child.hasProperty("value")) return false;
                const auto valueText = child.getProperty("value").toString();
                const auto* begin = valueText.toRawUTF8();
                const auto* end = begin + valueText.getNumBytesAsUTF8();
                double value = 0.0;
                const auto parsed = std::from_chars(begin, end, value);
                if (parsed.ec != std::errc{} || parsed.ptr != end || !std::isfinite(value) || value < 0.0
                    || value > static_cast<double>(targets.size()) || std::floor(value) != value) return false;
                layout.choices[static_cast<size_t>(bank)][static_cast<size_t>(slot)] = static_cast<int>(value);
            }
            if (matches != 1) return false;
        }
    return layout.valid();
}

int CrusherAudioProcessor::assignedSequencerBank(int targetChoice) const noexcept
{
    if (!crusher::sequencer::TargetLayout::validChoice(targetChoice)) return -1;
    // Label colour follows ownership, not enabled state.
    for (int bank = 0; bank < crusher::sequencer::bankCount; ++bank)
        for (auto* choice : bankPointers(bank).sequencerTargets)
            if (juce::roundToInt(load(choice)) == targetChoice) return bank;
    return -1;
}

dca::targetOwnership::DropPlan CrusherAudioProcessor::planSequencerTargetDrop(int choice, int bank) const noexcept
{
    return sequencerTargetLayout().plan(choice, bank);
}

void CrusherAudioProcessor::setSequencerTargetValue(const juce::String& id, float value)
{
    if (auto* parameter = parameters.getParameter(id))
    {
        const auto normalised = parameter->convertTo0to1(value);
        if (parameter->getValue() == normalised) return;
        parameter->beginChangeGesture();
        parameter->setValueNotifyingHost(normalised);
        parameter->endChangeGesture();
    }
}

bool CrusherAudioProcessor::commitSequencerTargetDrop(int choice, int bank, dca::targetOwnership::Location expectedOwner)
{
    using namespace crusher::sequencer;
    using dca::targetOwnership::DropKind;
    {
        const juce::ScopedLock lock(midiStateLock);
        // Recheck ownership and capacity after the asynchronous confirmation.
        const auto plan = sequencerTargetLayout().plan(choice, bank);
        if (!(plan.source == expectedOwner)) return false;
        if (plan.kind == DropKind::unchanged) return true;
        if (plan.kind != DropKind::add && plan.kind != DropKind::move) return false;
        const int slot = plan.destination.slot;
        if (plan.kind == DropKind::move)
        {
            const auto& source = bankPointers(plan.source.bank);
            const auto index = static_cast<size_t>(plan.source.slot);
            const auto depth = load(source.sequencerTargetDepth[index]);
            const auto phase = load(source.sequencerTargetPhase[index]);
            const auto enabled = load(source.sequencerTargetEnabled[index]);
            // Clear source before publishing destination; no duplicate exists during the edit.
            setSequencerTargetValue(targetParameterId(plan.source.slot, plan.source.bank), 0.0f);
            setSequencerTargetValue(targetDepthParameterId(slot, bank), depth);
            setSequencerTargetValue(targetPhaseParameterId(slot, bank), phase);
            setSequencerTargetValue(targetEnabledParameterId(slot, bank), enabled);
        }
        else
        {
            // A newly assigned target starts at full depth; only a Move
            // carries the previous target's customised depth and phase.
            setSequencerTargetValue(targetDepthParameterId(slot, bank), 1.0f);
            setSequencerTargetValue(targetPhaseParameterId(slot, bank), 0.0f);
            setSequencerTargetValue(targetEnabledParameterId(slot, bank), 1.0f);
        }
        setSequencerTargetValue(targetParameterId(slot, bank), static_cast<float>(choice));
    }
    updateHostDisplay(juce::AudioProcessorListener::ChangeDetails().withNonParameterStateChanged(true));
    return true;
}

void CrusherAudioProcessor::removeSequencerTarget(int bank, int slot)
{
    using namespace crusher::sequencer;
    if (!juce::isPositiveAndBelow(bank, bankCount) || !juce::isPositiveAndBelow(slot, targetSlotCount)) return;
    {
        const juce::ScopedLock lock(midiStateLock);
        setSequencerTargetValue(targetParameterId(slot, bank), 0.0f);
    }
    updateHostDisplay(juce::AudioProcessorListener::ChangeDetails().withNonParameterStateChanged(true));
}

void CrusherAudioProcessor::randomiseSequencerTargets(int bank)
{
    using namespace crusher::sequencer;
    if (!juce::isPositiveAndBelow(bank, bankCount)) return;
    {
        const juce::ScopedLock lock(midiStateLock);
        const auto layout = sequencerTargetLayout();
        if (!layout.valid()) return;
        juce::Random random;
        const auto replacement = layout.randomBank(bank, [&random](int count) { return random.nextInt(count); });
        // Clear the whole edited bank before reassigning, so slot permutations cannot duplicate targets.
        for (int slot = 0; slot < targetSlotCount; ++slot)
            setSequencerTargetValue(targetParameterId(slot, bank), 0.0f);
        for (int slot = 0; slot < targetSlotCount; ++slot)
        {
            setSequencerTargetValue(targetEnabledParameterId(slot, bank), random.nextBool() ? 1.0f : 0.0f);
            setSequencerTargetValue(targetDepthParameterId(slot, bank), random.nextFloat());
            setSequencerTargetValue(targetParameterId(slot, bank), static_cast<float>(replacement[static_cast<size_t>(slot)]));
        }
    }
    updateHostDisplay(juce::AudioProcessorListener::ChangeDetails().withNonParameterStateChanged(true));
}

bool CrusherAudioProcessor::isSequencerTargetAssigned(int targetChoice) const noexcept
{ return assignedSequencerBank(targetChoice) >= 0; }
bool CrusherAudioProcessor::isEnvelopeChoiceAssigned(int targetChoice) const noexcept
{
    const int choice = crusher::sequencer::envelopeChoiceForTarget(targetChoice);
    if (choice <= 0) return false;
    for (auto* target : raw.envTargets)
        if (juce::roundToInt(load(target)) == choice)
            return true;
    return false;
}

bool CrusherAudioProcessor::isEnvelopeTargetAssigned(
    const juce::String& parameterId) const noexcept
{
    return isEnvelopeChoiceAssigned(
        crusher::sequencer::targetChoiceForParameter(parameterId));
}

int CrusherAudioProcessor::getEnvelopeAssignmentCount() const noexcept
{
    int count = 0;
    for (auto* target : raw.envTargets)
        if (juce::roundToInt(load(target)) > 0) ++count;
    return count;
}

bool CrusherAudioProcessor::assignEnvelopeTarget(const juce::String& parameterId)
{
    const int targetChoice = crusher::sequencer::targetChoiceForParameter(parameterId);
    const int choice = crusher::sequencer::envelopeChoiceForTarget(targetChoice);
    if (choice <= 0) return false;
    if (isEnvelopeChoiceAssigned(targetChoice)) return true;
    for (int slot = 0; slot < envelopeSlotCount; ++slot)
        if (juce::roundToInt(load(raw.envTargets[static_cast<size_t>(slot)])) == 0)
        {
            auto* parameter = parameters.getParameter("envTarget" + juce::String(slot + 1));
            if (parameter == nullptr) return false;
            parameter->beginChangeGesture();
            parameter->setValueNotifyingHost(parameter->convertTo0to1(
                static_cast<float>(choice)));
            parameter->endChangeGesture();
            if (auto* enabled = parameters.getParameter("envEnabled"))
            {
                enabled->beginChangeGesture();
                enabled->setValueNotifyingHost(enabled->convertTo0to1(1.0f));
                enabled->endChangeGesture();
            }
            return true;
        }
    return false;
}

bool CrusherAudioProcessor::clearEnvelopeTarget(const juce::String& parameterId)
{
    const int choice = crusher::sequencer::envelopeChoiceForTarget(
        crusher::sequencer::targetChoiceForParameter(parameterId));
    if (choice <= 0) return false;
    for (int slot = 0; slot < envelopeSlotCount; ++slot)
        if (juce::roundToInt(load(raw.envTargets[static_cast<size_t>(slot)])) == choice)
        {
            if (auto* target = parameters.getParameter("envTarget" + juce::String(slot + 1)))
            {
                target->beginChangeGesture();
                target->setValueNotifyingHost(target->convertTo0to1(0.0f));
                target->endChangeGesture();
            }
            return true;
        }
    return false;
}

void CrusherAudioProcessor::clearAllEnvelopeTargets()
{
    for (int slot = 0; slot < envelopeSlotCount; ++slot)
        if (auto* target = parameters.getParameter("envTarget" + juce::String(slot + 1)))
        {
            target->beginChangeGesture();
            target->setValueNotifyingHost(target->convertTo0to1(0.0f));
            target->endChangeGesture();
        }
}

float CrusherAudioProcessor::envelopeModulatedValue(
    int targetChoice, float baseValue) const noexcept
{
    if (targetChoice <= 0
        || targetChoice > static_cast<int>(sequencerTargetParameters.size())
        || ! effectiveEnvelopeEnabled.load(std::memory_order_relaxed)
        || ! isEnvelopeChoiceAssigned(targetChoice))
        return baseValue;
    auto* parameter = sequencerTargetParameters[static_cast<size_t>(targetChoice - 1)];
    if (parameter == nullptr) return baseValue;
    const float normal = juce::jlimit(0.0f, 1.0f,
        parameter->convertTo0to1(baseValue));
    const float shift = envelopeFollowerModulation * envelopeFollowerDepth;
    // Store the unmodulated/sequenced value too. Otherwise, when input audio
    // falls silent the graph/knob could freeze at its last ENV peak.
    if (shift == 0.0f)
    {
        sequencerAnimatedNormalised[static_cast<size_t>(targetChoice - 1)].store(
            normal, std::memory_order_relaxed);
        return baseValue;
    }
    const float altered = juce::jlimit(0.0f, 1.0f,
        normal + (shift >= 0.0f ? shift * (1.0f - normal) : shift * normal));
    sequencerAnimatedNormalised[static_cast<size_t>(targetChoice - 1)].store(
        altered, std::memory_order_relaxed);
    return parameter->convertFrom0to1(altered);
}

float CrusherAudioProcessor::applySequencerFrames(int targetChoice, float baseValue,
    const std::array<crusher::sequencer::ModulationFrame, crusher::sequencer::bankCount>& frames) const noexcept
{
    if (targetChoice <= 0 || targetChoice > static_cast<int>(sequencerTargetParameters.size())) return baseValue;
    auto* parameter = sequencerTargetParameters[static_cast<size_t>(targetChoice - 1)];
    if (parameter == nullptr) return baseValue;
    bool assigned = false;
    for (const auto& frame : frames) assigned = assigned || frame[static_cast<size_t>(targetChoice)].assigned;
    auto& animated = sequencerAnimatedNormalised[static_cast<size_t>(targetChoice - 1)];
    if (!assigned) { animated.store(-1.0f, std::memory_order_relaxed); return baseValue; }
    const float base = juce::jlimit(0.0f, 1.0f, parameter->convertTo0to1(baseValue));
    const int selectorChoiceCount = sequencerSelectorChoiceCounts[static_cast<size_t>(targetChoice - 1)];
    // The top-bar LED represents Power, not the inverse host Bypass flag.
    // Sequence the visible Power state just like every other ON/OFF LED,
    // then translate back to the actual Bypass value for DSP and animation.
    const bool invertedPower = targetChoice == crusher::sequencer::bypassTargetChoice;
    const float responseBase = invertedPower ? 1.0f - base : base;
    const float response = crusher::sequencer::combineModulation(responseBase, frames, targetChoice, selectorChoiceCount);
    const float value = invertedPower ? 1.0f - response : response;
    const float actual = parameter->convertFrom0to1(value);
    animated.store(selectorChoiceCount > 0 ? parameter->convertTo0to1(actual) : value, std::memory_order_relaxed);
    return actual;
}
std::optional<float> CrusherAudioProcessor::getSequencerAnimatedNormalised(const juce::String& parameterId) const noexcept
{
    const int choice = crusher::sequencer::targetChoiceForParameter(parameterId);
    if (choice <= 0 || choice > static_cast<int>(sequencerAnimatedNormalised.size())
        || !((load(masterSequencerEnabled) >= 0.5f && isSequencerTargetAssigned(choice))
             || (effectiveEnvelopeEnabled.load(std::memory_order_relaxed) && isEnvelopeChoiceAssigned(choice)))) return std::nullopt;
    const float value = sequencerAnimatedNormalised[static_cast<size_t>(choice - 1)].load(std::memory_order_relaxed);
    if (!std::isfinite(value) || value < 0.0f) return std::nullopt;
    return juce::jlimit(0.0f, 1.0f, value);
}

bool CrusherAudioProcessor::isBusesLayoutSupported(
    const BusesLayout& layouts) const
{
    const auto input = layouts.getMainInputChannelSet();
    const auto output = layouts.getMainOutputChannelSet();
    return input == output
        && (output == juce::AudioChannelSet::mono()
            || output == juce::AudioChannelSet::stereo());
}

void CrusherAudioProcessor::prepareToPlay(double sampleRate, int samplesPerBlock)
{
    juce::ignoreUnused(samplesPerBlock);
    currentSampleRate = juce::jmax(1.0, sampleRate);
    displaySampleRate.store(currentSampleRate, std::memory_order_relaxed);
    rectifyProcessor.prepare(currentSampleRate);
    crackleProcessor.prepare(currentSampleRate);
    diodeProcessor.prepare(currentSampleRate);
    loFiProcessor.prepare(currentSampleRate);
    codecProcessor.prepare(currentSampleRate);
    vocalProcessor.prepare(currentSampleRate);
    cascadeProcessor.prepare(currentSampleRate);
    samplerProcessor.prepare(currentSampleRate);
    noiseProcessor.prepare(currentSampleRate);
    lightningProcessor.prepare(currentSampleRate);
    pixelatedProcessor.prepare(currentSampleRate);
    razorProcessor.prepare(currentSampleRate);
    softClipProcessor.prepare(currentSampleRate);
    tubeProcessor.prepare(currentSampleRate);
    stressedProcessor.prepare(currentSampleRate);
    saturationProcessor.prepare(currentSampleRate);
    samuraiProcessor.prepare(currentSampleRate);
    freshProcessor.prepare(currentSampleRate);
    fuzzProcessor.prepare(currentSampleRate);
    hardClipProcessor.prepare(currentSampleRate);
    humpProcessor.prepare(currentSampleRate);
    ampDcCoefficient = onePoleCoefficient(24.0f, currentSampleRate);
    ampToneCoefficient = onePoleCoefficient(9000.0f, currentSampleRate);
    bumpyProcessor.prepare(currentSampleRate);
    asymProcessor.prepare(currentSampleRate);
    combProcessor.prepare(currentSampleRate);
    resetDistortionState();
    ampSimulator.setSampleRate(currentSampleRate);
    graphicEQ.setSampleRate(currentSampleRate);
    humpFilter.setSampleRate(currentSampleRate);
    alternativeFilter.prepare(currentSampleRate);
    previousFilterShape = 0;
    envelopeFollowerLevel = 0.0f;
    envelopeFollowerModulation = 0.0f;
    envelopeFollowerDepth = 0.0f;
    effectiveEnvelopeEnabled.store(false, std::memory_order_relaxed);
    envelopeMeter.store(0.0f, std::memory_order_relaxed);
    humpCompressor.setSampleRate(currentSampleRate);
    for (auto* ramp : { &mechRamp, &tubeRamp, &filterCutoffRamp,
                        &filterResonanceRamp, &compAmountRamp })
        ramp->setSampleRate(currentSampleRate);
    mechRamp.setTarget(juce::jlimit(0.0f, 1.0f, load(raw.mech) * 0.01f));
    tubeRamp.setTarget(juce::jlimit(0.0f, 1.0f, load(raw.tube) * 0.01f));
    filterCutoffRamp.setTarget(juce::jlimit(0.0f, 1.0f,
        load(raw.filterCutoff) * 0.01f));
    filterResonanceRamp.setTarget(juce::jlimit(0.0f, 1.0f,
        load(raw.filterResonance) * 0.01f));
    compAmountRamp.setTarget(juce::jlimit(0.0f, 1.0f,
        load(raw.compAmount) * 0.01f) * hump::Compressor::kMaxAmount);
    for (auto* ramp : { &mechRamp, &tubeRamp, &filterCutoffRamp,
                        &filterResonanceRamp, &compAmountRamp })
        ramp->snapToTarget();

    const auto resetSmoother = [this](LinearSmoother& smoother, float value)
    {
        smoother.reset(currentSampleRate, smoothingSeconds);
        smoother.setCurrentAndTargetValue(value);
    };
    resetSmoother(distortionEnabledValue,
        load(raw.distortionEnabled) >= 0.5f ? 1.0f : 0.0f);
    resetSmoother(driveValue,
        juce::jlimit(0.0f, 1.0f, load(raw.drive) * 0.01f));
    resetSmoother(bumpyRippleValue, load(raw.bumpyRipple) * 0.01f);
    resetSmoother(bumpyRateValue, load(raw.bumpyRate) * 0.01f);
    resetSmoother(bumpyContourValue, load(raw.bumpyContour) * 0.01f);
    resetSmoother(bumpyBiasValue, load(raw.bumpyBias) * 0.01f);
    resetSmoother(bumpyToneValue, load(raw.bumpyTone) * 0.01f);
    resetSmoother(combTimeValue, load(raw.combTime) * 0.01f);
    resetSmoother(combFeedbackValue, load(raw.combFeedback) * 0.01f);
    resetSmoother(combDampValue, load(raw.combDamp) * 0.01f);
    resetSmoother(combSpreadValue, load(raw.combSpread) * 0.01f);
    resetSmoother(combToneValue, load(raw.combTone) * 0.01f);
    resetSmoother(crackleDensityValue, load(raw.crackleDensity) * 0.01f);
    resetSmoother(crackleBurstValue, load(raw.crackleBurst) * 0.01f);
    resetSmoother(crackleDecayValue, load(raw.crackleDecay) * 0.01f);
    resetSmoother(crackleGritValue, load(raw.crackleGrit) * 0.01f);
    resetSmoother(crackleToneValue, load(raw.crackleTone) * 0.01f);
    resetSmoother(diodeInputHPValue, load(raw.diodeInputHP) * 0.01f);
    resetSmoother(diodeEnvelopeValue, load(raw.diodeEnvelope) * 0.01f);
    resetSmoother(diodeShapeValue, load(raw.diodeShape) * 0.01f);
    resetSmoother(diodeOutputHPValue, load(raw.diodeOutputHP) * 0.01f);
    resetSmoother(diodeOutputLPValue, load(raw.diodeOutputLP) * 0.01f);
    resetSmoother(codecModeValue, load(raw.codecMode) * 0.01f);
    resetSmoother(codecRateValue, load(raw.codecRate) * 0.01f);
    resetSmoother(codecBitsValue, load(raw.codecBits) * 0.01f);
    resetSmoother(codecDamageValue, load(raw.codecDamage) * 0.01f);
    resetSmoother(codecToneValue, load(raw.codecTone) * 0.01f);
    resetSmoother(vocalCharacterValue, load(raw.vocalCharacter) * 0.01f);
    resetSmoother(vocalBodyValue, load(raw.vocalBody) * 0.01f);
    resetSmoother(vocalPresenceValue, load(raw.vocalPresence) * 0.01f);
    resetSmoother(vocalBiteValue, load(raw.vocalBite) * 0.01f);
    resetSmoother(vocalSmoothValue, load(raw.vocalSmooth) * 0.01f);
    resetSmoother(cascadeStagesValue, load(raw.cascadeStages) * 0.01f);
    resetSmoother(cascadeVariationValue, load(raw.cascadeVariation) * 0.01f);
    resetSmoother(cascadeEmphasisValue, load(raw.cascadeEmphasis) * 0.01f);
    resetSmoother(cascadeBiasValue, load(raw.cascadeBias) * 0.01f);
    resetSmoother(cascadePunchValue, load(raw.cascadePunch) * 0.01f);
    resetSmoother(samplerModelValue, load(raw.samplerModel) * 0.01f);
    resetSmoother(samplerRateValue, load(raw.samplerRate) * 0.01f);
    resetSmoother(samplerBitsValue, load(raw.samplerBits) * 0.01f);
    resetSmoother(samplerColourValue, load(raw.samplerColour) * 0.01f);
    resetSmoother(samplerPunchValue, load(raw.samplerPunch) * 0.01f);
    resetSmoother(noiseAttackValue, load(raw.noiseAttack) * 0.01f);
    resetSmoother(noiseReleaseValue, load(raw.noiseRelease) * 0.01f);
    resetSmoother(noiseDynamicsValue, load(raw.noiseDynamics) * 0.01f);
    resetSmoother(noiseToneValue, load(raw.noiseTone) * 0.01f);
    resetSmoother(noiseWidthValue, load(raw.noiseWidth) * 0.01f);
    resetSmoother(loFiRateValue, load(raw.loFiRate) * 0.01f);
    resetSmoother(loFiBitsValue, load(raw.loFiBits) * 0.01f);
    resetSmoother(loFiClipValue, load(raw.loFiClip) * 0.01f);
    resetSmoother(loFiRectifyValue, load(raw.loFiRectify) * 0.01f);
    resetSmoother(loFiNoiseValue, load(raw.loFiNoise) * 0.01f);
    resetSmoother(loFiPreAAValue, load(raw.loFiPreAA) * 0.01f);
    resetSmoother(loFiPostAAValue, load(raw.loFiPostAA) * 0.01f);
    resetSmoother(lightningSparkValue, load(raw.lightningSpark) * 0.01f);
    resetSmoother(lightningReactValue, load(raw.lightningReact) * 0.01f);
    resetSmoother(lightningClipValue, load(raw.lightningClip) * 0.01f);
    resetSmoother(lightningEdgeValue, load(raw.lightningEdge) * 0.01f);
    resetSmoother(lightningToneValue, load(raw.lightningTone) * 0.01f);
    resetSmoother(pixelatedRateValue, load(raw.pixelatedRate) * 0.01f);
    resetSmoother(pixelatedBitsValue, load(raw.pixelatedBits) * 0.01f);
    resetSmoother(pixelatedDitherValue, load(raw.pixelatedDither) * 0.01f);
    resetSmoother(pixelatedJitterValue, load(raw.pixelatedJitter) * 0.01f);
    resetSmoother(pixelatedToneValue, load(raw.pixelatedTone) * 0.01f);
    resetSmoother(rectifyWaveValue, load(raw.rectifyWave) * 0.01f);
    resetSmoother(rectifyBiasValue, load(raw.rectifyBias) * 0.01f);
    resetSmoother(rectifyCurveValue, load(raw.rectifyCurve) * 0.01f);
    resetSmoother(rectifyFoldValue, load(raw.rectifyFold) * 0.01f);
    resetSmoother(rectifyToneValue, load(raw.rectifyTone) * 0.01f);
    resetSmoother(softClipThresholdValue, load(raw.softClipThreshold) * 0.01f);
    resetSmoother(softClipKneeValue, load(raw.softClipKnee) * 0.01f);
    resetSmoother(softClipBiasValue, load(raw.softClipBias) * 0.01f);
    resetSmoother(softClipBodyValue, load(raw.softClipBody) * 0.01f);
    resetSmoother(softClipToneValue, load(raw.softClipTone) * 0.01f);
    resetSmoother(tubeBiasValue, load(raw.tubeBias) * 0.01f);
    resetSmoother(tubeHeatValue, load(raw.tubeHeat) * 0.01f);
    resetSmoother(tubeSagValue, load(raw.tubeSag) * 0.01f);
    resetSmoother(tubeBodyValue, load(raw.tubeBody) * 0.01f);
    resetSmoother(tubeToneValue, load(raw.tubeTone) * 0.01f);
    resetSmoother(stressedPressValue, load(raw.stressedPress) * 0.01f);
    resetSmoother(stressedFoldValue, load(raw.stressedFold) * 0.01f);
    resetSmoother(stressedTensionValue, load(raw.stressedTension) * 0.01f);
    resetSmoother(stressedBiasValue, load(raw.stressedBias) * 0.01f);
    resetSmoother(stressedToneValue, load(raw.stressedTone) * 0.01f);
    resetSmoother(saturationCurveValue, load(raw.saturationCurve) * 0.01f);
    resetSmoother(saturationBiasValue, load(raw.saturationBias) * 0.01f);
    resetSmoother(saturationWarmValue, load(raw.saturationWarm) * 0.01f);
    resetSmoother(saturationBodyValue, load(raw.saturationBody) * 0.01f);
    resetSmoother(saturationToneValue, load(raw.saturationTone) * 0.01f);
    resetSmoother(samuraiEdgeValue, load(raw.samuraiEdge) * 0.01f);
    resetSmoother(samuraiGateValue, load(raw.samuraiGate) * 0.01f);
    resetSmoother(samuraiBladeValue, load(raw.samuraiBlade) * 0.01f);
    resetSmoother(samuraiRingValue, load(raw.samuraiRing) * 0.01f);
    resetSmoother(samuraiToneValue, load(raw.samuraiTone) * 0.01f);
    resetSmoother(razorEdgeValue, load(raw.razorEdge) * 0.01f);
    resetSmoother(razorFreqValue, load(raw.razorFreq) * 0.01f);
    resetSmoother(razorRingValue, load(raw.razorRing) * 0.01f);
    resetSmoother(razorBiteValue, load(raw.razorBite) * 0.01f);
    resetSmoother(razorToneValue, load(raw.razorTone) * 0.01f);
    resetSmoother(freshFrequencyValue, load(raw.freshFrequency) * 0.01f);
    resetSmoother(freshExciteValue, load(raw.freshExcite) * 0.01f);
    resetSmoother(freshAirValue, load(raw.freshAir) * 0.01f);
    resetSmoother(freshSaturationValue, load(raw.freshSaturation) * 0.01f);
    resetSmoother(freshToneValue, load(raw.freshTone) * 0.01f);
    resetSmoother(fuzzGateValue, load(raw.fuzzGate) * 0.01f);
    resetSmoother(fuzzBiasValue, load(raw.fuzzBias) * 0.01f);
    resetSmoother(fuzzClipValue, load(raw.fuzzClip) * 0.01f);
    resetSmoother(fuzzBodyValue, load(raw.fuzzBody) * 0.01f);
    resetSmoother(fuzzToneValue, load(raw.fuzzTone) * 0.01f);
    resetSmoother(hardClipThresholdValue, load(raw.hardClipThreshold) * 0.01f);
    resetSmoother(hardClipBiasValue, load(raw.hardClipBias) * 0.01f);
    resetSmoother(hardClipKneeValue, load(raw.hardClipKnee) * 0.01f);
    resetSmoother(hardClipFoldValue, load(raw.hardClipFold) * 0.01f);
    resetSmoother(hardClipToneValue, load(raw.hardClipTone) * 0.01f);
    resetSmoother(humpBodyValue, load(raw.humpBody) * 0.01f);
    resetSmoother(humpBiasValue, load(raw.humpBias) * 0.01f);
    resetSmoother(humpFoldValue, load(raw.humpFold) * 0.01f);
    resetSmoother(humpToneValue, load(raw.humpTone) * 0.01f);
    resetSmoother(asymBiasValue, load(raw.asymBias) * 0.01f);
    resetSmoother(asymSkewValue, load(raw.asymSkew) * 0.01f);
    resetSmoother(asymShapeValue, load(raw.asymShape) * 0.01f);
    resetSmoother(asymToneValue, load(raw.asymTone) * 0.01f);
    resetSmoother(mixValue,
        juce::jlimit(0.0f, 1.0f, load(raw.mix) * 0.01f));
    resetSmoother(distOutputGainValue,
        juce::Decibels::decibelsToGain(load(raw.distOutput)));
    resetSmoother(outputGainValue,
        juce::Decibels::decibelsToGain(load(raw.output)));
    resetSmoother(bypassValue, load(raw.bypass) >= 0.5f ? 1.0f : 0.0f);
    currentDistortionType = juce::jlimit(
        0, distortionTypeCount - 1,
        static_cast<int>(std::lround(load(raw.distortionType))));
    previousDistortionType = currentDistortionType;
    resetSmoother(distortionTypeCrossfade, 1.0f);
    resetSmoother(graphicEQEnabledValue,
        load(raw.eqEnabled) >= 0.5f ? 1.0f : 0.0f);
    bankClocks = {};
    previousFrames = {};
    sequencerDisplaySteps.store(0, std::memory_order_relaxed);
    sequencerGateEnvelopes.reset();
}

void CrusherAudioProcessor::releaseResources()
{
    resetDistortionState();
    humpFilter.reset();
    alternativeFilter.reset();
    envelopeFollowerLevel = 0.0f;
    envelopeFollowerModulation = 0.0f;
    envelopeFollowerDepth = 0.0f;
    effectiveEnvelopeEnabled.store(false, std::memory_order_relaxed);
    envelopeMeter.store(0.0f, std::memory_order_relaxed);
    humpCompressor.reset();
    ampSimulator.reset();
    asymProcessor.reset();
    combProcessor.reset();
    graphicEQ.reset();
    humpProcessor.reset();
    sequencerDisplaySteps.store(0, std::memory_order_relaxed);
}

float CrusherAudioProcessor::nextNoiseSample(uint32_t& state) noexcept
{
    state ^= state << 13;
    state ^= state >> 17;
    state ^= state << 5;
    return static_cast<float>(static_cast<int32_t>(state))
        / 2147483648.0f;
}

float CrusherAudioProcessor::sanitiseSample(float sample, float limit) noexcept
{
    if (! std::isfinite(sample))
        return 0.0f;
    return juce::jlimit(-limit, limit, sample);
}

void CrusherAudioProcessor::processBlockBypassed(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midi)
{
    captureMidiCC(midi);
    juce::AudioProcessor::processBlockBypassed(buffer, midi);
}

void CrusherAudioProcessor::processBlock(
    juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midi)
{
    captureMidiCC(midi);
    juce::ScopedNoDenormals noDenormals;
    const int sampleCount = buffer.getNumSamples();
    const int hostChannels = buffer.getNumChannels();
    const int activeChannels = juce::jmin(channelCount, hostChannels);
    for (int channel = activeChannels; channel < hostChannels; ++channel)
        buffer.clear(channel, 0, sampleCount);
    if (sampleCount <= 0 || activeChannels <= 0)
        return;
    if (pendingProcessingReset.exchange(false, std::memory_order_acq_rel))
    {
        ampSimulator.reset();
        asymProcessor.reset();
        graphicEQ.reset();
        humpProcessor.reset();
        resetDistortionState();
        humpFilter.reset();
        alternativeFilter.reset();
        envelopeFollowerLevel = 0.0f;
        envelopeFollowerModulation = 0.0f;
        envelopeFollowerDepth = 0.0f;
        effectiveEnvelopeEnabled.store(false, std::memory_order_relaxed);
        humpCompressor.reset();
    }

    using namespace crusher::sequencer;
    const bool masterEnabled = load(masterSequencerEnabled) >= 0.5f;
    const int gateMode = juce::jlimit(
        0, 3, juce::roundToInt(load(raw.sequencerGateMode)));
    const bool gateEnabled = gateMode != 3;
    struct GateClock { bool enabled = false, once = false, running = false; double phase = 0.0, increment = 0.0; int length = 32, first = 0, last = 31; Direction direction = Direction::loop; } gateClock;
    std::array<int, bankCount> displaySteps { -1, -1, -1 };
    // Snapshot all slot choices once per block, including disabled banks/targets.
    // Even if a host writes a structural choice directly, only one owner may modulate.
    const auto targetLayout = masterEnabled ? sequencerTargetLayout() : TargetLayout {};
    const auto owners = targetLayout.owners();
    // Follow the raw incoming audio (pre-distortion), independent of model.
    // Parameters use per-block control-rate modulation as the sequencer does.
    // Disabled or unassigned: no per-sample detector work at all.
    const auto updateEnvelopeFollower = [&](bool enabled)
    {
        effectiveEnvelopeEnabled.store(enabled, std::memory_order_relaxed);
        const bool followerOn = enabled && getEnvelopeAssignmentCount() != 0;
        if (followerOn)
        {
            const float attackMs = juce::jlimit(1.0f, 200.0f, load(raw.envAttack));
            const float releaseMs = juce::jlimit(20.0f, 1500.0f, load(raw.envRelease));
            const float attackCoeff = std::exp(-1000.0f
                / (attackMs * static_cast<float>(currentSampleRate)));
            const float releaseCoeff = std::exp(-1000.0f
                / (releaseMs * static_cast<float>(currentSampleRate)));
            const auto* left = buffer.getReadPointer(0);
            const auto* right = activeChannels > 1 ? buffer.getReadPointer(1) : left;
            for (int i = 0; i < sampleCount; ++i)
            {
                const float magnitude = juce::jmax(std::abs(left[i]), std::abs(right[i]));
                const float level = std::isfinite(magnitude) ? magnitude : 0.0f;
                const float coeff = level > envelopeFollowerLevel ? attackCoeff : releaseCoeff;
                envelopeFollowerLevel = coeff * envelopeFollowerLevel
                    + (1.0f - coeff) * juce::jmin(16.0f, level);
            }
            const float sensitivityGain = juce::Decibels::decibelsToGain(
                juce::jlimit(-24.0f, 24.0f, load(raw.envSensitivity)));
            envelopeFollowerModulation = juce::jlimit(0.0f, 1.0f,
                envelopeFollowerLevel * sensitivityGain);
            envelopeFollowerDepth = juce::jlimit(-1.0f, 1.0f,
                load(raw.envDepth) * 0.01f);
            envelopeMeter.store(envelopeFollowerModulation, std::memory_order_relaxed);
        }
        else
        {
            envelopeFollowerLevel = 0.0f;
            envelopeFollowerModulation = 0.0f;
            envelopeFollowerDepth = 0.0f;
            envelopeMeter.store(0.0f, std::memory_order_relaxed);
        }
    };
    // ENV can modulate sequencer shape/timing. When its own switch is a
    // sequencer target, evaluate that switch from the current frame first;
    // feedback into bank controls uses the preceding block's follower value.
    // The unassigned path retains the original detector ordering.
    const auto envOwner = owners[static_cast<size_t>(envEnabledTargetChoice)];
    const bool envSequenced = envOwner.assigned()
        && load(bankPointers(envOwner.bank).sequencerEnabled) >= 0.5f
        && load(bankPointers(envOwner.bank).sequencerTargetEnabled[static_cast<size_t>(envOwner.slot)]) >= 0.5f;
    if (!envSequenced)
        updateEnvelopeFollower(load(raw.envEnabled) >= 0.5f);

    auto priorFrames = previousFrames;
    for (int bank = 0; bank < bankCount; ++bank)
        if (!masterEnabled || load(bankPointers(bank).sequencerEnabled) < 0.5f) priorFrames[static_cast<size_t>(bank)] = {};
    // Discard a previous-block modulation sample if its target has moved or been removed.
    for (int bank = 0; bank < bankCount; ++bank)
        for (size_t choice = 1; choice < owners.size(); ++choice)
            if (priorFrames[static_cast<size_t>(bank)][choice].assigned && owners[choice].bank != bank)
                priorFrames[static_cast<size_t>(bank)][choice] = {};
    std::array<ModulationFrame, bankCount> frames {};
    for (int bank = 0; bank < bankCount; ++bank)
    {
        const auto& bankRaw = bankPointers(bank);
        auto& clock = bankClocks[static_cast<size_t>(bank)];
        const bool sequenceEnabled = masterEnabled && load(bankRaw.sequencerEnabled) >= 0.5f;
        // Bank 1 supplies the shared Gate clock even with modulation disabled.
        const bool clockEnabled = sequenceEnabled || (bank == 0 && gateEnabled);
        if (!clockEnabled)
        {
            clock.heldNotes = 0; clock.onceRunning = false;
            continue;
        }
        const bool hostSync = load(bankRaw.sequencerHostSync) >= 0.5f;
        const auto direction = static_cast<crusher::sequencer::Direction>(
            juce::jlimit(0, 5, static_cast<int>(std::lround(
                load(bankRaw.sequencerDirection)))));

        juce::Optional<juce::AudioPlayHead::PositionInfo> hostPosition;
        if (clockEnabled && hostSync
            && direction != crusher::sequencer::Direction::played)
            if (auto* playhead = getPlayHead())
                hostPosition = playhead->getPosition();
        double bpm = 120.0;
        if (hostPosition.hasValue())
            if (const auto hostBpm = hostPosition->getBpm())
                if (std::isfinite(*hostBpm) && *hostBpm > 0.0)
                    bpm = juce::jlimit(10.0, 1000.0, *hostBpm);

        const bool onceMode = direction == crusher::sequencer::Direction::once;
        int onceTriggerOffset = 0;
        bool phraseTriggered = false;
        if (! onceMode)
            clock.onceRunning = false;
        if (clockEnabled && onceMode)
        {
            for (const auto metadata : midi)
                if (metadata.getMessage().isNoteOn())
                {
                    phraseTriggered = true;
                    onceTriggerOffset = juce::jlimit(0, sampleCount - 1, metadata.samplePosition);
                }
            if (phraseTriggered)
            {
                clock.onceRunning = true;
            }
        }
        if (clockEnabled && direction == crusher::sequencer::Direction::played)
        {
            for (const auto metadata : midi)
            {
                const auto message = metadata.getMessage();
                if (message.isNoteOn())
                {
                    if (clock.heldNotes == 0)
                        phraseTriggered = true;
                    ++clock.heldNotes;
                }
                else if (message.isNoteOff())
                    clock.heldNotes = juce::jmax(0, clock.heldNotes - 1);
                else if (message.isAllNotesOff() || message.isAllSoundOff())
                    clock.heldNotes = 0;
            }
        }
        else
            clock.heldNotes = 0;

        std::array<float, crusher::sequencer::stepCount> steps {};
        const bool bipolar = sequenceEnabled && load(bankRaw.sequencerBipolar) >= 0.5f;
        const bool unipolarNegative = sequenceEnabled && ! bipolar
            && load(bankRaw.sequencerUnipolarNegative) >= 0.5f;
        const bool sequenceModulating = sequenceEnabled && (! onceMode || clock.onceRunning);
        const auto modulatedPrevious = [this, bank, sequenceModulating, &priorFrames](int target, const std::atomic<float>* parameter)
        {
            const float base = load(parameter);
            const int choice = crusher::sequencer::bankControlChoice(target, bank);
            const float value = sequenceModulating ? applySequencerFrames(choice, base, priorFrames) : base;
            return envelopeModulatedValue(choice, value);
        };
        if (sequenceEnabled)
        {
            float sequenceMinimum = 1.0f;
            float sequenceMaximum = 0.0f;
            for (int step = 0; step < crusher::sequencer::stepCount; ++step)
            {
                const auto index = static_cast<size_t>(step);
                steps[index] = juce::jlimit(
                    0.0f, 1.0f, load(bankRaw.sequencerSteps[index]));
                sequenceMinimum = juce::jmin(sequenceMinimum, steps[index]);
                sequenceMaximum = juce::jmax(sequenceMaximum, steps[index]);
            }
            const float peak = juce::jlimit(-1.0f, 1.0f, modulatedPrevious(
                crusher::sequencer::sequencerDepthTargetChoice, bankRaw.sequencerPeak));
            const float move = juce::jlimit(-1.0f, 1.0f, modulatedPrevious(
                crusher::sequencer::sequencerOffsetTargetChoice, bankRaw.sequencerMove));
            if (std::abs(peak) > 0.000001f || std::abs(move) > 0.000001f)
                for (auto& value : steps)
                    value = crusher::sequencer::applyDepthOffset(
                        value, sequenceMinimum, sequenceMaximum,
                        peak, move, bipolar);
        }

        const int rate = juce::jlimit(
            0, crusher::sequencer::rateChoiceCount - 1,
            static_cast<int>(std::lround(load(bankRaw.sequencerRate))));
        const double beatsPerStep = crusher::sequencer::beatsForRate(rate);
        const double phaseIncrement = bpm / (
            60.0 * beatsPerStep * currentSampleRate);
        if (phraseTriggered)
            clock.freePhase = onceMode ? -static_cast<double>(onceTriggerOffset) * phaseIncrement : 0.0;
        double clockPhaseAtBlockStart = clock.freePhase;
        double sequencePhase = clock.freePhase
            + 0.5 * static_cast<double>(sampleCount) * phaseIncrement;
        if (clockEnabled && hostSync
            && direction != crusher::sequencer::Direction::played && ! onceMode
            && hostPosition.hasValue())
            if (const auto ppq = hostPosition->getPpqPosition())
                if (std::isfinite(*ppq))
                {
                    sequencePhase = *ppq / beatsPerStep;
                    clockPhaseAtBlockStart = sequencePhase;
                }
        if (clockEnabled && (! onceMode || clock.onceRunning))
            clock.freePhase += static_cast<double>(sampleCount) * phaseIncrement;
        if (! onceMode && clock.freePhase > 1048576.0)
            clock.freePhase = std::fmod(
                clock.freePhase,
                static_cast<double>(crusher::sequencer::stepCount * 8));

        const int firstStep = juce::jlimit(
            1, crusher::sequencer::stepCount - 1,
            static_cast<int>(std::lround(modulatedPrevious(
                crusher::sequencer::sequencerStartTargetChoice,
                bankRaw.sequencerStart)))) - 1;
        const int lastStep = juce::jlimit(
            firstStep + 2, crusher::sequencer::stepCount,
            static_cast<int>(std::lround(modulatedPrevious(
                crusher::sequencer::sequencerEndTargetChoice,
                bankRaw.sequencerEnd)))) - 1;
        const float attack = juce::jlimit(0.0f, 1.0f, modulatedPrevious(
            crusher::sequencer::sequencerAttackTargetChoice, bankRaw.sequencerAttack));
        const float release = juce::jlimit(0.0f, 1.0f, modulatedPrevious(
            crusher::sequencer::sequencerReleaseTargetChoice,
            bankRaw.sequencerRelease));
        const int onceLength = lastStep - firstStep + 1;
        const bool onceBlockRunning = onceMode && clock.onceRunning;
        const bool sequenceActive = sequenceEnabled && (! onceMode ||
            (onceBlockRunning && crusher::sequencer::oncePhaseActive(sequencePhase, onceLength)));
        if (onceBlockRunning && clock.freePhase >= onceLength)
            clock.onceRunning = false;
        float canonical = onceMode ? 0.5f : 1.0f;
        if (sequenceActive)
            canonical = crusher::sequencer::evaluate(steps, sequencePhase, firstStep, lastStep, direction, attack, release);
        auto& frame = frames[static_cast<size_t>(bank)];
        if (sequenceActive)
            for (size_t slot = 0; slot < bankRaw.sequencerTargets.size(); ++slot)
            {
                if (load(bankRaw.sequencerTargetEnabled[slot]) < 0.5f) continue;
                const int choice = targetLayout.choices[static_cast<size_t>(bank)][slot];
                if (!TargetLayout::validChoice(choice)) continue;
                if (!(owners[static_cast<size_t>(choice)] == dca::targetOwnership::Location { bank, static_cast<int>(slot) })) continue;
                auto& destination = frame[static_cast<size_t>(choice)];
                if (destination.assigned) continue;
                float value = canonical;
                const float phase = load(bankRaw.sequencerTargetPhase[slot]);
                if (phase > 0.0f && phase < 1.0f)
                    value = crusher::sequencer::evaluate(steps, crusher::sequencer::phaseWithTargetOffset(sequencePhase, onceLength, direction, phase), firstStep, lastStep, direction, attack, release);
                destination = { value, load(bankRaw.sequencerTargetDepth[slot]), true, bipolar, unipolarNegative };
            }
        // Display every bank at the final sample, like Gate, independently of
        // the block-rate modulation evaluation. Each bank retains its own clock.
        const double displayPhase = clockPhaseAtBlockStart
            + static_cast<double>(sampleCount - 1) * phaseIncrement;
        displaySteps[static_cast<size_t>(bank)] = sequenceEnabled && (! onceMode || (onceBlockRunning
            && crusher::sequencer::oncePhaseActive(displayPhase, onceLength)))
            ? firstStep + crusher::sequencer::positionForPhase(displayPhase, onceLength, direction).current
            : -1;
        if (bank == 0)
            gateClock = { gateEnabled, onceMode, onceBlockRunning, clockPhaseAtBlockStart, phaseIncrement, onceLength, firstStep, lastStep, direction };
    }
    previousFrames = frames;
    for (size_t target = 1; target <= sequencerAnimatedNormalised.size(); ++target)
    {
        bool assigned = false;
        for (const auto& frame : frames) assigned = assigned || frame[target].assigned;
        if (!assigned) sequencerAnimatedNormalised[target - 1].store(-1.0f, std::memory_order_relaxed);
    }
    const bool envelopeOn = applySequencerFrames(envEnabledTargetChoice, load(raw.envEnabled), frames) >= 0.5f;
    if (envSequenced)
        updateEnvelopeFollower(envelopeOn);
    const auto sequenced = [this, &frames](int target, const std::atomic<float>* parameter)
    { return envelopeModulatedValue(target, applySequencerFrames(target, load(parameter), frames)); };
    const bool distortionOn = sequenced(distortionEnabledTargetChoice, raw.distortionEnabled) >= 0.5f;
    distortionEnabledValue.setTargetValue(distortionOn ? 1.0f : 0.0f);
    driveValue.setTargetValue(juce::jlimit(
        0.0f, 1.0f, sequenced(crusher::sequencer::driveTargetChoice,
            raw.drive) * 0.01f));
    mixValue.setTargetValue(juce::jlimit(
        0.0f, 1.0f, sequenced(crusher::sequencer::mixTargetChoice,
            raw.mix) * 0.01f));
    distOutputGainValue.setTargetValue(juce::Decibels::decibelsToGain(
        sequenced(crusher::sequencer::distOutputTargetChoice, raw.distOutput)));
    outputGainValue.setTargetValue(juce::Decibels::decibelsToGain(
        sequenced(crusher::sequencer::outputTargetChoice, raw.output)));
    bypassValue.setTargetValue(sequenced(bypassTargetChoice, raw.bypass) >= 0.5f ? 1.0f : 0.0f);
    mechRamp.setTarget(juce::jlimit(0.0f, 1.0f, sequenced(
        crusher::sequencer::mechTargetChoice, raw.mech) * 0.01f));
    tubeRamp.setTarget(juce::jlimit(0.0f, 1.0f, sequenced(
        crusher::sequencer::tubeTargetChoice, raw.tube) * 0.01f));
    filterCutoffRamp.setTarget(juce::jlimit(0.0f, 1.0f, sequenced(
        crusher::sequencer::filterCutoffTargetChoice,
        raw.filterCutoff) * 0.01f));
    filterResonanceRamp.setTarget(juce::jlimit(0.0f, 1.0f, sequenced(
        crusher::sequencer::filterResonanceTargetChoice,
        raw.filterResonance) * 0.01f));
    compAmountRamp.setTarget(juce::jlimit(0.0f, 1.0f, sequenced(
        crusher::sequencer::compAmountTargetChoice,
        raw.compAmount) * 0.01f) * hump::Compressor::kMaxAmount);
    humpCompressor.setPhatMode(load(raw.compPhat) >= 0.5f);
    const bool filterOn = sequenced(filterEnabledTargetChoice, raw.filterEnabled) >= 0.5f;
    const bool compOn = sequenced(compEnabledTargetChoice, raw.compEnabled) >= 0.5f;
    // Dispatch only the selected algorithm; during a short type-change
    // crossfade process the outgoing model too, never all 22 engines.
    const int selectedDistortion = juce::jlimit(
        0, distortionTypeCount - 1,
        static_cast<int>(std::lround(load(raw.distortionType))));
    if (selectedDistortion != currentDistortionType)
    {
        previousDistortionType = currentDistortionType;
        currentDistortionType = selectedDistortion;
        distortionTypeCrossfade.setCurrentAndTargetValue(0.0f);
        distortionTypeCrossfade.reset(currentSampleRate, smoothingSeconds);
        distortionTypeCrossfade.setTargetValue(1.0f);
    }
    const bool transitioningModels = previousDistortionType != currentDistortionType
        && distortionTypeCrossfade.isSmoothing();
    const bool distortionMayRun = distortionOn
        || distortionEnabledValue.isSmoothing();
    const bool ampInUse = distortionMayRun && (currentDistortionType == 6
        || (transitioningModels && previousDistortionType == 6));
    const bool bumpyInUse = distortionMayRun && (currentDistortionType == 7
        || (transitioningModels && previousDistortionType == 7));
    const bool rectifyInUse = distortionMayRun && (currentDistortionType == 3
        || (transitioningModels && previousDistortionType == 3));
    const bool softClipInUse = distortionMayRun && (currentDistortionType == 0
        || (transitioningModels && previousDistortionType == 0));
    const bool tubeInUse = distortionMayRun && (currentDistortionType == 2
        || (transitioningModels && previousDistortionType == 2));
    const bool stressedInUse = distortionMayRun && (currentDistortionType == 12
        || (transitioningModels && previousDistortionType == 12));
    const bool saturationInUse = distortionMayRun && (currentDistortionType == 1
        || (transitioningModels && previousDistortionType == 1));
    const bool samuraiInUse = distortionMayRun && (currentDistortionType == 13
        || (transitioningModels && previousDistortionType == 13));
    const bool razorInUse = distortionMayRun && (currentDistortionType == 9
        || (transitioningModels && previousDistortionType == 9));
    const bool pixelatedInUse = distortionMayRun && (currentDistortionType == 10
        || (transitioningModels && previousDistortionType == 10));
    const bool vocalInUse = distortionMayRun && (currentDistortionType == 21
        || (transitioningModels && previousDistortionType == 21));
    const bool cascadeInUse = distortionMayRun && (currentDistortionType == 22
        || (transitioningModels && previousDistortionType == 22));
    const bool samplerInUse = distortionMayRun && (currentDistortionType == 23
        || (transitioningModels && previousDistortionType == 23));
    const bool noiseInUse = distortionMayRun && (currentDistortionType == 24
        || (transitioningModels && previousDistortionType == 24));
    if (!noiseInUse) noiseProcessor.deactivate();
    const bool codecInUse = distortionMayRun && (currentDistortionType == 20
        || (transitioningModels && previousDistortionType == 20));
    const bool loFiInUse = distortionMayRun && (currentDistortionType == 19
        || (transitioningModels && previousDistortionType == 19));
    const bool lightningInUse = distortionMayRun && (currentDistortionType == 5
        || (transitioningModels && previousDistortionType == 5));
    const bool diodeInUse = distortionMayRun && (currentDistortionType == 18
        || (transitioningModels && previousDistortionType == 18));
    const bool crackleInUse = distortionMayRun && (currentDistortionType == 4
        || (transitioningModels && previousDistortionType == 4));
    const bool freshInUse = distortionMayRun && (currentDistortionType == 14
        || (transitioningModels && previousDistortionType == 14));
    const bool fuzzInUse = distortionMayRun && (currentDistortionType == 16
        || (transitioningModels && previousDistortionType == 16));
    const bool hardClipInUse = distortionMayRun && (currentDistortionType == 15
        || (transitioningModels && previousDistortionType == 15));
    const bool combInUse = distortionMayRun && (currentDistortionType == 11
        || (transitioningModels && previousDistortionType == 11));
    const bool asymInUse = distortionMayRun && (currentDistortionType == 8
        || (transitioningModels && previousDistortionType == 8));
    const bool humpInUse = distortionMayRun
        && (currentDistortionType == humpDistortionType
            || (transitioningModels && previousDistortionType == humpDistortionType));
    if (ampInUse)
    {
        crusher::amp::Controls ampControls;
        ampControls.cabinet = juce::roundToInt(load(raw.ampCabinet));
        ampControls.softClip = juce::jlimit(0.0f, 1.0f, sequenced(
            crusher::sequencer::ampSoftClipTargetChoice, raw.ampSoftClip) * 0.01f);
        ampControls.topBoost = juce::jlimit(0.0f, 1.0f, sequenced(
            crusher::sequencer::ampTopBoostTargetChoice, raw.ampTopBoost) * 0.01f);
        ampControls.bias = juce::jlimit(0.0f, 1.0f, sequenced(
            crusher::sequencer::ampBiasTargetChoice, raw.ampBias) * 0.01f);
        ampSimulator.setControls(ampControls);
    }
    const auto updateDiodeControl = [diodeInUse](LinearSmoother& smoother,
                                                  float target) noexcept
    {
        if (diodeInUse) smoother.setTargetValue(target);
        else smoother.setCurrentAndTargetValue(target);
    };
    updateDiodeControl(diodeInputHPValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::diodeInputHPTargetChoice, raw.diodeInputHP) * 0.01f));
    updateDiodeControl(diodeEnvelopeValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::diodeEnvelopeTargetChoice, raw.diodeEnvelope) * 0.01f));
    updateDiodeControl(diodeShapeValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::diodeShapeTargetChoice, raw.diodeShape) * 0.01f));
    updateDiodeControl(diodeOutputHPValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::diodeOutputHPTargetChoice, raw.diodeOutputHP) * 0.01f));
    updateDiodeControl(diodeOutputLPValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::diodeOutputLPTargetChoice, raw.diodeOutputLP) * 0.01f));

    const auto updateCodecControl = [codecInUse](LinearSmoother& smoother,
                                                 float target) noexcept
    {
        if (codecInUse) smoother.setTargetValue(target);
        else smoother.setCurrentAndTargetValue(target);
    };
    updateCodecControl(codecModeValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::codecModeTargetChoice, raw.codecMode) * 0.01f));
    updateCodecControl(codecRateValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::codecRateTargetChoice, raw.codecRate) * 0.01f));
    updateCodecControl(codecBitsValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::codecBitsTargetChoice, raw.codecBits) * 0.01f));
    updateCodecControl(codecDamageValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::codecDamageTargetChoice, raw.codecDamage) * 0.01f));
    updateCodecControl(codecToneValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::codecToneTargetChoice, raw.codecTone) * 0.01f));

    const auto updateVocalControl = [vocalInUse](LinearSmoother& smoother,
                                                 float target) noexcept
    {
        if (vocalInUse) smoother.setTargetValue(target);
        else smoother.setCurrentAndTargetValue(target);
    };
    updateVocalControl(vocalCharacterValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::vocalCharacterTargetChoice, raw.vocalCharacter) * 0.01f));
    updateVocalControl(vocalBodyValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::vocalBodyTargetChoice, raw.vocalBody) * 0.01f));
    updateVocalControl(vocalPresenceValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::vocalPresenceTargetChoice, raw.vocalPresence) * 0.01f));
    updateVocalControl(vocalBiteValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::vocalBiteTargetChoice, raw.vocalBite) * 0.01f));
    updateVocalControl(vocalSmoothValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::vocalSmoothTargetChoice, raw.vocalSmooth) * 0.01f));

    const auto updateCascadeControl = [cascadeInUse](LinearSmoother& smoother,
                                                     float target)
    {
        if (cascadeInUse) smoother.setTargetValue(target);
        else smoother.setCurrentAndTargetValue(target);
    };
    updateCascadeControl(cascadeStagesValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::cascadeStagesTargetChoice, raw.cascadeStages) * 0.01f));
    updateCascadeControl(cascadeVariationValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::cascadeVariationTargetChoice, raw.cascadeVariation) * 0.01f));
    updateCascadeControl(cascadeEmphasisValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::cascadeEmphasisTargetChoice, raw.cascadeEmphasis) * 0.01f));
    updateCascadeControl(cascadeBiasValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::cascadeBiasTargetChoice, raw.cascadeBias) * 0.01f));
    updateCascadeControl(cascadePunchValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::cascadePunchTargetChoice, raw.cascadePunch) * 0.01f));
    const auto updateSamplerControl = [samplerInUse](LinearSmoother& smoother,
                                                     float target)
    {
        if (samplerInUse) smoother.setTargetValue(target);
        else smoother.setCurrentAndTargetValue(target);
    };
    updateSamplerControl(samplerModelValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::samplerModelTargetChoice, raw.samplerModel) * 0.01f));
    updateSamplerControl(samplerRateValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::samplerRateTargetChoice, raw.samplerRate) * 0.01f));
    updateSamplerControl(samplerBitsValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::samplerBitsTargetChoice, raw.samplerBits) * 0.01f));
    updateSamplerControl(samplerColourValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::samplerColourTargetChoice, raw.samplerColour) * 0.01f));
    updateSamplerControl(samplerPunchValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::samplerPunchTargetChoice, raw.samplerPunch) * 0.01f));

    const auto updateNoiseControl = [noiseInUse](LinearSmoother& smoother, float target)
    {
        if (noiseInUse) smoother.setTargetValue(target);
        else smoother.setCurrentAndTargetValue(target);
    };
    updateNoiseControl(noiseAttackValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::noiseAttackTargetChoice, raw.noiseAttack) * 0.01f));
    updateNoiseControl(noiseReleaseValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::noiseReleaseTargetChoice, raw.noiseRelease) * 0.01f));
    updateNoiseControl(noiseDynamicsValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::noiseDynamicsTargetChoice, raw.noiseDynamics) * 0.01f));
    updateNoiseControl(noiseToneValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::noiseToneTargetChoice, raw.noiseTone) * 0.01f));
    updateNoiseControl(noiseWidthValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::noiseWidthTargetChoice, raw.noiseWidth) * 0.01f));

    const auto updateLoFiControl = [loFiInUse](LinearSmoother& smoother,
                                               float target) noexcept
    {
        if (loFiInUse) smoother.setTargetValue(target);
        else smoother.setCurrentAndTargetValue(target);
    };
    updateLoFiControl(loFiRateValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::loFiRateTargetChoice, raw.loFiRate) * 0.01f));
    updateLoFiControl(loFiBitsValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::loFiBitsTargetChoice, raw.loFiBits) * 0.01f));
    updateLoFiControl(loFiClipValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::loFiClipTargetChoice, raw.loFiClip) * 0.01f));
    updateLoFiControl(loFiRectifyValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::loFiRectifyTargetChoice, raw.loFiRectify) * 0.01f));
    updateLoFiControl(loFiNoiseValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::loFiNoiseTargetChoice, raw.loFiNoise) * 0.01f));
    updateLoFiControl(loFiPreAAValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::loFiPreAATargetChoice, raw.loFiPreAA) * 0.01f));
    updateLoFiControl(loFiPostAAValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::loFiPostAATargetChoice, raw.loFiPostAA) * 0.01f));

    // Do not perform Bumpy DSP or advance its smoothers for inactive models.
    const auto updateBumpyControl = [bumpyInUse](LinearSmoother& smoother,
                                                 float target) noexcept
    {
        if (bumpyInUse)
            smoother.setTargetValue(target);
        else
            smoother.setCurrentAndTargetValue(target);
    };
    updateBumpyControl(bumpyRippleValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::bumpyRippleTargetChoice, raw.bumpyRipple) * 0.01f));
    updateBumpyControl(bumpyRateValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::bumpyRateTargetChoice, raw.bumpyRate) * 0.01f));
    updateBumpyControl(bumpyContourValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::bumpyContourTargetChoice, raw.bumpyContour) * 0.01f));
    updateBumpyControl(bumpyBiasValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::bumpyBiasTargetChoice, raw.bumpyBias) * 0.01f));
    updateBumpyControl(bumpyToneValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::bumpyToneTargetChoice, raw.bumpyTone) * 0.01f));
    // Idle Comb controls snap to the current values without DSP processing.
    const auto updateCombControl = [combInUse](LinearSmoother& smoother,
                                               float target) noexcept
    {
        if (combInUse)
            smoother.setTargetValue(target);
        else
            smoother.setCurrentAndTargetValue(target);
    };
    updateCombControl(combTimeValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::combTimeTargetChoice, raw.combTime) * 0.01f));
    updateCombControl(combFeedbackValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::combFeedbackTargetChoice, raw.combFeedback) * 0.01f));
    updateCombControl(combDampValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::combDampTargetChoice, raw.combDamp) * 0.01f));
    updateCombControl(combSpreadValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::combSpreadTargetChoice, raw.combSpread) * 0.01f));
    updateCombControl(combToneValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::combToneTargetChoice, raw.combTone) * 0.01f));
    // Idle Crackle smoothers snap to target without running Crackle DSP.
    const auto updateCrackleControl = [crackleInUse](LinearSmoother& smoother,
                                                     float target) noexcept
    {
        if (crackleInUse)
            smoother.setTargetValue(target);
        else
            smoother.setCurrentAndTargetValue(target);
    };
    updateCrackleControl(crackleDensityValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::crackleDensityTargetChoice, raw.crackleDensity) * 0.01f));
    updateCrackleControl(crackleBurstValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::crackleBurstTargetChoice, raw.crackleBurst) * 0.01f));
    updateCrackleControl(crackleDecayValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::crackleDecayTargetChoice, raw.crackleDecay) * 0.01f));
    updateCrackleControl(crackleGritValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::crackleGritTargetChoice, raw.crackleGrit) * 0.01f));
    updateCrackleControl(crackleToneValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::crackleToneTargetChoice, raw.crackleTone) * 0.01f));
    // Inactive Pixelated controls snap to their targets, without DSP or
    // per-sample smoother work. An outgoing model still runs during crossfade.
    const auto updatePixelatedControl = [pixelatedInUse](LinearSmoother& smoother,
                                                        float target) noexcept
    {
        if (pixelatedInUse)
            smoother.setTargetValue(target);
        else
            smoother.setCurrentAndTargetValue(target);
    };
    updatePixelatedControl(pixelatedRateValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::pixelatedRateTargetChoice, raw.pixelatedRate) * 0.01f));
    updatePixelatedControl(pixelatedBitsValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::pixelatedBitsTargetChoice, raw.pixelatedBits) * 0.01f));
    updatePixelatedControl(pixelatedDitherValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::pixelatedDitherTargetChoice, raw.pixelatedDither) * 0.01f));
    updatePixelatedControl(pixelatedJitterValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::pixelatedJitterTargetChoice, raw.pixelatedJitter) * 0.01f));
    updatePixelatedControl(pixelatedToneValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::pixelatedToneTargetChoice, raw.pixelatedTone) * 0.01f));

    // Rectify: active or outgoing only, with all six sequencer targets.
    const auto updateRectifyControl = [rectifyInUse](LinearSmoother& smoother,
                                                      float target) noexcept
    {
        if (rectifyInUse)
            smoother.setTargetValue(target);
        else
            smoother.setCurrentAndTargetValue(target);
    };
    updateRectifyControl(rectifyWaveValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::rectifyWaveTargetChoice, raw.rectifyWave) * 0.01f));
    updateRectifyControl(rectifyBiasValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::rectifyBiasTargetChoice, raw.rectifyBias) * 0.01f));
    updateRectifyControl(rectifyCurveValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::rectifyCurveTargetChoice, raw.rectifyCurve) * 0.01f));
    updateRectifyControl(rectifyFoldValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::rectifyFoldTargetChoice, raw.rectifyFold) * 0.01f));
    updateRectifyControl(rectifyToneValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::rectifyToneTargetChoice, raw.rectifyTone) * 0.01f));

    // Soft Clip: inactive controls do not advance per sample.
    const auto updateSoftClipControl = [softClipInUse](LinearSmoother& smoother,
                                                      float target) noexcept
    {
        if (softClipInUse)
            smoother.setTargetValue(target);
        else
            smoother.setCurrentAndTargetValue(target);
    };
    updateSoftClipControl(softClipThresholdValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::softClipThresholdTargetChoice, raw.softClipThreshold) * 0.01f));
    updateSoftClipControl(softClipKneeValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::softClipKneeTargetChoice, raw.softClipKnee) * 0.01f));
    updateSoftClipControl(softClipBiasValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::softClipBiasTargetChoice, raw.softClipBias) * 0.01f));
    updateSoftClipControl(softClipBodyValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::softClipBodyTargetChoice, raw.softClipBody) * 0.01f));
    updateSoftClipControl(softClipToneValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::softClipToneTargetChoice, raw.softClipTone) * 0.01f));

    // Tube: smoothing and DSP only for the active or outgoing Tube type.
    const auto updateTubeControl = [tubeInUse](LinearSmoother& smoother,
                                               float target) noexcept
    {
        if (tubeInUse)
            smoother.setTargetValue(target);
        else
            smoother.setCurrentAndTargetValue(target);
    };
    updateTubeControl(tubeBiasValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::tubeBiasTargetChoice, raw.tubeBias) * 0.01f));
    updateTubeControl(tubeHeatValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::tubeHeatTargetChoice, raw.tubeHeat) * 0.01f));
    updateTubeControl(tubeSagValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::tubeSagTargetChoice, raw.tubeSag) * 0.01f));
    updateTubeControl(tubeBodyValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::tubeBodyTargetChoice, raw.tubeBody) * 0.01f));
    updateTubeControl(tubeToneValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::tubeToneTargetChoice, raw.tubeTone) * 0.01f));

    // Stressed: inactive model controls snap to host values without audio processing.
    const auto updateStressedControl = [stressedInUse](LinearSmoother& smoother,
                                                    float target) noexcept
    {
        if (stressedInUse)
            smoother.setTargetValue(target);
        else
            smoother.setCurrentAndTargetValue(target);
    };
    updateStressedControl(stressedPressValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::stressedPressTargetChoice, raw.stressedPress) * 0.01f));
    updateStressedControl(stressedFoldValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::stressedFoldTargetChoice, raw.stressedFold) * 0.01f));
    updateStressedControl(stressedTensionValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::stressedTensionTargetChoice, raw.stressedTension) * 0.01f));
    updateStressedControl(stressedBiasValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::stressedBiasTargetChoice, raw.stressedBias) * 0.01f));
    updateStressedControl(stressedToneValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::stressedToneTargetChoice, raw.stressedTone) * 0.01f));

    // Saturation: no per-sample smoothing or DSP for inactive models.
    const auto updateSaturationControl = [saturationInUse](LinearSmoother& smoother,
                                                           float target) noexcept
    {
        if (saturationInUse)
            smoother.setTargetValue(target);
        else
            smoother.setCurrentAndTargetValue(target);
    };
    updateSaturationControl(saturationCurveValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::saturationCurveTargetChoice, raw.saturationCurve) * 0.01f));
    updateSaturationControl(saturationBiasValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::saturationBiasTargetChoice, raw.saturationBias) * 0.01f));
    updateSaturationControl(saturationWarmValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::saturationWarmTargetChoice, raw.saturationWarm) * 0.01f));
    updateSaturationControl(saturationBodyValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::saturationBodyTargetChoice, raw.saturationBody) * 0.01f));
    updateSaturationControl(saturationToneValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::saturationToneTargetChoice, raw.saturationTone) * 0.01f));

    // Samurai: smoothers run only for the selected or fading-out model.
    const auto updateSamuraiControl = [samuraiInUse](LinearSmoother& smoother,
                                                     float target) noexcept
    {
        if (samuraiInUse)
            smoother.setTargetValue(target);
        else
            smoother.setCurrentAndTargetValue(target);
    };
    updateSamuraiControl(samuraiEdgeValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::samuraiEdgeTargetChoice, raw.samuraiEdge) * 0.01f));
    updateSamuraiControl(samuraiGateValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::samuraiGateTargetChoice, raw.samuraiGate) * 0.01f));
    updateSamuraiControl(samuraiBladeValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::samuraiBladeTargetChoice, raw.samuraiBlade) * 0.01f));
    updateSamuraiControl(samuraiRingValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::samuraiRingTargetChoice, raw.samuraiRing) * 0.01f));
    updateSamuraiControl(samuraiToneValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::samuraiToneTargetChoice, raw.samuraiTone) * 0.01f));

    // Razor smoothers advance only for the selected or outgoing model.
    const auto updateRazorControl = [razorInUse](LinearSmoother& smoother,
                                                float target) noexcept
    {
        if (razorInUse)
            smoother.setTargetValue(target);
        else
            smoother.setCurrentAndTargetValue(target);
    };
    updateRazorControl(razorEdgeValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::razorEdgeTargetChoice, raw.razorEdge) * 0.01f));
    updateRazorControl(razorFreqValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::razorFreqTargetChoice, raw.razorFreq) * 0.01f));
    updateRazorControl(razorRingValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::razorRingTargetChoice, raw.razorRing) * 0.01f));
    updateRazorControl(razorBiteValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::razorBiteTargetChoice, raw.razorBite) * 0.01f));
    updateRazorControl(razorToneValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::razorToneTargetChoice, raw.razorTone) * 0.01f));

    // No Lightning smoother advancement while another model is selected.
    const auto updateLightningControl = [lightningInUse](LinearSmoother& smoother,
                                                        float target) noexcept
    {
        if (lightningInUse)
            smoother.setTargetValue(target);
        else
            smoother.setCurrentAndTargetValue(target);
    };
    updateLightningControl(lightningSparkValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::lightningSparkTargetChoice, raw.lightningSpark) * 0.01f));
    updateLightningControl(lightningReactValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::lightningReactTargetChoice, raw.lightningReact) * 0.01f));
    updateLightningControl(lightningClipValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::lightningClipTargetChoice, raw.lightningClip) * 0.01f));
    updateLightningControl(lightningEdgeValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::lightningEdgeTargetChoice, raw.lightningEdge) * 0.01f));
    updateLightningControl(lightningToneValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::lightningToneTargetChoice, raw.lightningTone) * 0.01f));
    // Inactive Fresh gets no per-sample DSP or smoother work.
    const auto updateFreshControl = [freshInUse](LinearSmoother& smoother,
                                                 float target) noexcept
    {
        if (freshInUse)
            smoother.setTargetValue(target);
        else
            smoother.setCurrentAndTargetValue(target);
    };
    updateFreshControl(freshFrequencyValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::freshFrequencyTargetChoice, raw.freshFrequency) * 0.01f));
    updateFreshControl(freshExciteValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::freshExciteTargetChoice, raw.freshExcite) * 0.01f));
    updateFreshControl(freshAirValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::freshAirTargetChoice, raw.freshAir) * 0.01f));
    updateFreshControl(freshSaturationValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::freshSaturationTargetChoice, raw.freshSaturation) * 0.01f));
    updateFreshControl(freshToneValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::freshToneTargetChoice, raw.freshTone) * 0.01f));
    // Inactive Fuzz is never processed and its smoothers remain idle.
    const auto updateFuzzControl = [fuzzInUse](LinearSmoother& smoother,
                                               float target) noexcept
    {
        if (fuzzInUse)
            smoother.setTargetValue(target);
        else
            smoother.setCurrentAndTargetValue(target);
    };
    updateFuzzControl(fuzzGateValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::fuzzGateTargetChoice, raw.fuzzGate) * 0.01f));
    updateFuzzControl(fuzzBiasValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::fuzzBiasTargetChoice, raw.fuzzBias) * 0.01f));
    updateFuzzControl(fuzzClipValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::fuzzClipTargetChoice, raw.fuzzClip) * 0.01f));
    updateFuzzControl(fuzzBodyValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::fuzzBodyTargetChoice, raw.fuzzBody) * 0.01f));
    updateFuzzControl(fuzzToneValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::fuzzToneTargetChoice, raw.fuzzTone) * 0.01f));
    // Hump extensions are idle when another distortion model is selected.
    const auto updateHumpControl = [humpInUse](LinearSmoother& smoother,
                                              float target) noexcept
    {
        if (humpInUse)
            smoother.setTargetValue(target);
        else
            smoother.setCurrentAndTargetValue(target);
    };
    updateHumpControl(humpBodyValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::humpBodyTargetChoice, raw.humpBody) * 0.01f));
    updateHumpControl(humpBiasValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::humpBiasTargetChoice, raw.humpBias) * 0.01f));
    updateHumpControl(humpFoldValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::humpFoldTargetChoice, raw.humpFold) * 0.01f));
    updateHumpControl(humpToneValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::humpToneTargetChoice, raw.humpTone) * 0.01f));
    // Inactive Hard Clip smoothers track their targets but do not run per sample.
    const auto updateHardClipControl = [hardClipInUse](LinearSmoother& smoother,
                                                       float target) noexcept
    {
        if (hardClipInUse)
            smoother.setTargetValue(target);
        else
            smoother.setCurrentAndTargetValue(target);
    };
    updateHardClipControl(hardClipThresholdValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::hardClipThresholdTargetChoice, raw.hardClipThreshold) * 0.01f));
    updateHardClipControl(hardClipBiasValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::hardClipBiasTargetChoice, raw.hardClipBias) * 0.01f));
    updateHardClipControl(hardClipKneeValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::hardClipKneeTargetChoice, raw.hardClipKnee) * 0.01f));
    updateHardClipControl(hardClipFoldValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::hardClipFoldTargetChoice, raw.hardClipFold) * 0.01f));
    updateHardClipControl(hardClipToneValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::hardClipToneTargetChoice, raw.hardClipTone) * 0.01f));
    // Idle Asym controls track parameter/modulation updates without
    // running any Asym DSP; on selection their smoothed values are ready.
    const auto updateAsymControl = [asymInUse](LinearSmoother& smoother,
                                               float target) noexcept
    {
        if (asymInUse)
            smoother.setTargetValue(target);
        else
            smoother.setCurrentAndTargetValue(target);
    };
    updateAsymControl(asymBiasValue, juce::jlimit(-1.0f, 1.0f,
        sequenced(crusher::sequencer::asymBiasTargetChoice, raw.asymBias) * 0.01f));
    updateAsymControl(asymSkewValue, juce::jlimit(-1.0f, 1.0f,
        sequenced(crusher::sequencer::asymSkewTargetChoice, raw.asymSkew) * 0.01f));
    updateAsymControl(asymShapeValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::asymShapeTargetChoice, raw.asymShape) * 0.01f));
    updateAsymControl(asymToneValue, juce::jlimit(0.0f, 1.0f,
        sequenced(crusher::sequencer::asymToneTargetChoice, raw.asymTone) * 0.01f));
    graphicEQEnabledValue.setTargetValue(
        sequenced(eqEnabledTargetChoice, raw.eqEnabled) >= 0.5f ? 1.0f : 0.0f);
    const bool monoDistInput = load(raw.distMode) >= 0.5f;
    const int eqMode = juce::jlimit(0, 2, juce::roundToInt(load(raw.eqMode)));
    std::array<crusher::eq::Band, crusher::eq::bandCount> eqBands {};
    for (int band = 0; band < crusher::eq::bandCount; ++band)
    {
        auto& b = eqBands[static_cast<size_t>(band)];
        // The graph positions are real APVTS parameters; sequencer modulation
        // is applied to their DSP values without overwriting saved/host values.
        // Recalculate coefficients only on changes (GraphicEQ::update).
        b.frequency = sequenced(
            crusher::sequencer::eqHorizontalTargetChoice(band),
            raw.eqFrequency[static_cast<size_t>(band)]);
        b.gainDb = sequenced(
            crusher::sequencer::eqVerticalTargetChoice(band),
            raw.eqGain[static_cast<size_t>(band)]);
        b.q = load(raw.eqQ[static_cast<size_t>(band)]);
        b.shape = juce::jlimit(0, 5,
            juce::roundToInt(load(raw.eqShape[static_cast<size_t>(band)])));
    }
    graphicEQ.update(eqBands);


    std::array<crusher::sequencer::GateStepMode,
               crusher::sequencer::stepCount> gateSteps {};
    if (gateEnabled)
        for (int step = 0; step < crusher::sequencer::stepCount; ++step)
            gateSteps[static_cast<size_t>(step)] =
                crusher::sequencer::gateStepModeFromChoice(
                    load(raw.sequencerGateSteps[static_cast<size_t>(step)]));
    const float shortLength = juce::jlimit(0.10f, 0.60f, sequenced(
        crusher::sequencer::sequencerGateShortTargetChoice,
        raw.sequencerGateShortLength));
    const float longLength = juce::jlimit(0.65f, 0.95f, sequenced(
        crusher::sequencer::sequencerGateLongTargetChoice,
        raw.sequencerGateLongLength));
    const bool gateProcessing = gateEnabled || !sequencerGateEnvelopes.open();
    const double gateAttack = gateProcessing ? crusher::sequencer::gateSmoothingCoefficient(
        juce::jlimit(1.0f, 100.0f, sequenced(crusher::sequencer::sequencerGateAttackTargetChoice,
            raw.sequencerGateAttack)), currentSampleRate) : 0.0f;
    const double gateRelease = gateProcessing ? crusher::sequencer::gateSmoothingCoefficient(
        juce::jlimit(1.0f, 100.0f, sequenced(crusher::sequencer::sequencerGateReleaseTargetChoice,
            raw.sequencerGateRelease)), currentSampleRate) : 0.0f;
    int gateActiveStep = -1;

    auto* left = buffer.getWritePointer(0);
    auto* right = activeChannels > 1 ? buffer.getWritePointer(1) : nullptr;

    // Fixed 64-frame chunks avoid heap allocations on the audio thread and
    // preserve Hump Crusher's filter/compressor processing cadence.
    constexpr int chunkCapacity = 64;
    std::array<float, chunkCapacity> wetLeft {}, wetRight {};
    std::array<float, chunkCapacity> dryLeft {}, dryRight {};
    std::array<std::array<float, 3>, chunkCapacity> gateGains {};
    for (int start = 0; start < sampleCount; start += chunkCapacity)
    {
        const int count = juce::jmin(chunkCapacity, sampleCount - start);
        const float mech = mechRamp.advance(count);
        const float tube = tubeRamp.advance(count);
        const float cutoff = filterCutoffRamp.advance(count);
        const float resonance = filterResonanceRamp.advance(count);
        const float compAmount = compAmountRamp.advance(count);
        // Construct Hump waveshapers only for Hump or its outgoing fade.
        const std::optional<hump::distortion::MechShape> mechShape =
            humpInUse && mech > 0.0f
                ? std::optional<hump::distortion::MechShape>(std::in_place, mech)
                : std::nullopt;
        const std::optional<hump::distortion::TubeShape> tubeShape =
            humpInUse && tube > 0.0f
                ? std::optional<hump::distortion::TubeShape>(std::in_place, tube)
                : std::nullopt;

        // Each selected distortion is a single effect. Hump uses the
        // original Mech -> Filter -> Tube route; template types use their
        // own DIST waveshaper -> Filter route. The one filter state is never
        // duplicated or reset by a type change.
        std::array<float, chunkCapacity> humpTubeBlends {};
        std::array<float, chunkCapacity> eqBlends {};
        std::array<float, chunkCapacity> distortionBlends {};
        for (int i = 0; i < count; ++i)
        {
            const int sample = start + i;
            const float dryL = left[sample];
            const float dryR = right != nullptr ? right[sample] : dryL;
            dryLeft[static_cast<size_t>(i)] = dryL;
            dryRight[static_cast<size_t>(i)] = dryR;
            float gateTarget = 1.0f;
            if (gateEnabled)
            {
                gateActiveStep = -1;
                if (gateClock.enabled && (! gateClock.once || (gateClock.running
                    && crusher::sequencer::oncePhaseActive(gateClock.phase
                        + static_cast<double>(sample) * gateClock.increment, gateClock.length))))
                {
                    const auto position = crusher::sequencer::positionForPhase(
                        gateClock.phase
                            + static_cast<double>(sample) * gateClock.increment,
                        gateClock.last - gateClock.first + 1, gateClock.direction);
                    gateActiveStep = gateClock.first + position.current;
                    gateTarget = crusher::sequencer::gateStepTarget(
                        gateSteps[static_cast<size_t>(gateActiveStep)],
                        position.fraction, shortLength, longLength);
                }
            }
            const auto routeGains = gateProcessing
                ? sequencerGateEnvelopes.advance(gateMode, gateTarget, gateAttack, gateRelease)
                : std::array<float, 3> { 1.0f, 1.0f, 1.0f };

            gateGains[static_cast<size_t>(i)] = routeGains;
            const float safeL = std::isfinite(dryL) ? dryL : 0.0f;
            const float safeR = std::isfinite(dryR) ? dryR : 0.0f;
            float inputL = safeL * routeGains[0];
            float inputR = safeR * routeGains[0];
            const float eqBlend = graphicEQEnabledValue.getNextValue();
            eqBlends[static_cast<size_t>(i)] = eqBlend;
            if (eqBlend > 0.0f && eqMode != crusher::eq::post)
            {
                const float shapedL = graphicEQ.processPre(inputL, 0);
                const float shapedR = graphicEQ.processPre(inputR, 1);
                inputL += (shapedL - inputL) * eqBlend;
                inputR += (shapedR - inputR) * eqBlend;
            }

            // Summing is for the distortion input only. The unprocessed wet
            // signal remains stereo if the DIST power LED is off or fading.
            float distortionInputL = inputL;
            float distortionInputR = inputR;
            if (monoDistInput)
            {
                const float summed = 0.5f * (inputL + inputR);
                distortionInputL = summed;
                distortionInputR = summed;
            }
            const float drive = driveValue.getNextValue();
            // Advance once per stereo sample so both channels use the same
            // click-smoothed Asym controls, including during model crossfade.
            if (bumpyInUse)
            {
                crusher::bumpy::Controls bumpyControls;
                bumpyControls.ripple = bumpyRippleValue.getNextValue();
                bumpyControls.rate = bumpyRateValue.getNextValue();
                bumpyControls.contour = bumpyContourValue.getNextValue();
                bumpyControls.bias = bumpyBiasValue.getNextValue();
                bumpyControls.tone = bumpyToneValue.getNextValue();
                bumpyProcessor.setControls(bumpyControls);
            }
            if (crackleInUse)
            {
                crusher::crackle::Controls crackleControls;
                crackleControls.density = crackleDensityValue.getNextValue();
                crackleControls.burst = crackleBurstValue.getNextValue();
                crackleControls.decay = crackleDecayValue.getNextValue();
                crackleControls.grit = crackleGritValue.getNextValue();
                crackleControls.tone = crackleToneValue.getNextValue();
                crackleProcessor.setControls(crackleControls);
            }
            if (diodeInUse)
            {
                crusher::diodeclip::Controls controls;
                controls.inputHP = diodeInputHPValue.getNextValue();
                controls.envelope = diodeEnvelopeValue.getNextValue();
                controls.diode = diodeShapeValue.getNextValue();
                controls.outputHP = diodeOutputHPValue.getNextValue();
                controls.outputLP = diodeOutputLPValue.getNextValue();
                diodeProcessor.setControls(controls);
            }
            if (codecInUse)
            {
                crusher::codec::Controls controls;
                controls.mode = codecModeValue.getNextValue();
                controls.rate = codecRateValue.getNextValue();
                controls.bits = codecBitsValue.getNextValue();
                controls.damage = codecDamageValue.getNextValue();
                controls.tone = codecToneValue.getNextValue();
                codecProcessor.setControls(controls);
            }
            if (vocalInUse)
            {
                crusher::vocal::Controls controls;
                controls.character = vocalCharacterValue.getNextValue();
                controls.body = vocalBodyValue.getNextValue();
                controls.presence = vocalPresenceValue.getNextValue();
                controls.bite = vocalBiteValue.getNextValue();
                controls.smooth = vocalSmoothValue.getNextValue();
                vocalProcessor.setControls(controls);
            }
            if (cascadeInUse)
            {
                crusher::cascade::Controls controls;
                controls.stages = cascadeStagesValue.getNextValue();
                controls.variation = cascadeVariationValue.getNextValue();
                controls.emphasis = cascadeEmphasisValue.getNextValue();
                controls.bias = cascadeBiasValue.getNextValue();
                controls.punch = cascadePunchValue.getNextValue();
                cascadeProcessor.setControls(controls);
            }
            if (samplerInUse)
            {
                crusher::sampler::Controls controls;
                controls.model = samplerModelValue.getNextValue();
                controls.rate = samplerRateValue.getNextValue();
                controls.bits = samplerBitsValue.getNextValue();
                controls.colour = samplerColourValue.getNextValue();
                controls.punch = samplerPunchValue.getNextValue();
                samplerProcessor.setControls(controls);
            }
            if (noiseInUse)
            {
                crusher::noise::Controls controls;
                controls.attack = noiseAttackValue.getNextValue();
                controls.release = noiseReleaseValue.getNextValue();
                controls.dynamics = noiseDynamicsValue.getNextValue();
                controls.tone = noiseToneValue.getNextValue();
                controls.width = noiseWidthValue.getNextValue();
                noiseProcessor.setControls(controls);
            }
            if (loFiInUse)
            {
                crusher::lofi::Controls controls;
                controls.rate = loFiRateValue.getNextValue();
                controls.bits = loFiBitsValue.getNextValue();
                controls.clip = loFiClipValue.getNextValue();
                controls.rectify = loFiRectifyValue.getNextValue();
                controls.noise = loFiNoiseValue.getNextValue();
                controls.preAA = loFiPreAAValue.getNextValue();
                controls.postAA = loFiPostAAValue.getNextValue();
                loFiProcessor.setControls(controls);
            }
            if (pixelatedInUse)
            {
                crusher::pixelated::Controls controls;
                controls.rate = pixelatedRateValue.getNextValue();
                controls.bits = pixelatedBitsValue.getNextValue();
                controls.dither = pixelatedDitherValue.getNextValue();
                controls.jitter = pixelatedJitterValue.getNextValue();
                controls.tone = pixelatedToneValue.getNextValue();
                pixelatedProcessor.setControls(controls);
            }
            if (rectifyInUse)
            {
                crusher::rectify::Controls controls;
                controls.wave = rectifyWaveValue.getNextValue();
                controls.bias = rectifyBiasValue.getNextValue();
                controls.curve = rectifyCurveValue.getNextValue();
                controls.fold = rectifyFoldValue.getNextValue();
                controls.tone = rectifyToneValue.getNextValue();
                rectifyProcessor.setControls(controls);
            }
            if (softClipInUse)
            {
                crusher::softclip::Controls controls;
                controls.threshold = softClipThresholdValue.getNextValue();
                controls.knee = softClipKneeValue.getNextValue();
                controls.bias = softClipBiasValue.getNextValue();
                controls.body = softClipBodyValue.getNextValue();
                controls.tone = softClipToneValue.getNextValue();
                softClipProcessor.setControls(controls);
            }
            if (tubeInUse)
            {
                crusher::tube::Controls controls;
                controls.bias = tubeBiasValue.getNextValue();
                controls.heat = tubeHeatValue.getNextValue();
                controls.sag = tubeSagValue.getNextValue();
                controls.body = tubeBodyValue.getNextValue();
                controls.tone = tubeToneValue.getNextValue();
                tubeProcessor.setControls(controls);
            }
            if (stressedInUse)
            {
                crusher::stressed::Controls controls;
                controls.press = stressedPressValue.getNextValue();
                controls.fold = stressedFoldValue.getNextValue();
                controls.tension = stressedTensionValue.getNextValue();
                controls.bias = stressedBiasValue.getNextValue();
                controls.tone = stressedToneValue.getNextValue();
                stressedProcessor.setControls(controls);
            }
            if (saturationInUse)
            {
                crusher::saturation::Controls controls;
                controls.curve = saturationCurveValue.getNextValue();
                controls.bias = saturationBiasValue.getNextValue();
                controls.warm = saturationWarmValue.getNextValue();
                controls.body = saturationBodyValue.getNextValue();
                controls.tone = saturationToneValue.getNextValue();
                saturationProcessor.setControls(controls);
            }
            if (samuraiInUse)
            {
                crusher::samurai::Controls controls;
                controls.edge = samuraiEdgeValue.getNextValue();
                controls.gate = samuraiGateValue.getNextValue();
                controls.blade = samuraiBladeValue.getNextValue();
                controls.ring = samuraiRingValue.getNextValue();
                controls.tone = samuraiToneValue.getNextValue();
                samuraiProcessor.setControls(controls);
            }
            if (razorInUse)
            {
                crusher::razor::Controls controls;
                controls.edge = razorEdgeValue.getNextValue();
                controls.freq = razorFreqValue.getNextValue();
                controls.ring = razorRingValue.getNextValue();
                controls.bite = razorBiteValue.getNextValue();
                controls.tone = razorToneValue.getNextValue();
                razorProcessor.setControls(controls);
            }
            if (lightningInUse)
            {
                crusher::lightning::Controls controls;
                controls.spark = lightningSparkValue.getNextValue();
                controls.react = lightningReactValue.getNextValue();
                controls.clip = lightningClipValue.getNextValue();
                controls.edge = lightningEdgeValue.getNextValue();
                controls.tone = lightningToneValue.getNextValue();
                lightningProcessor.setControls(controls);
            }
            if (freshInUse)
            {
                crusher::fresh::Controls freshControls;
                freshControls.frequency = freshFrequencyValue.getNextValue();
                freshControls.excite = freshExciteValue.getNextValue();
                freshControls.air = freshAirValue.getNextValue();
                freshControls.saturation = freshSaturationValue.getNextValue();
                freshControls.tone = freshToneValue.getNextValue();
                freshProcessor.setControls(freshControls);
            }
            if (fuzzInUse)
            {
                crusher::fuzz::Controls fuzzControls;
                fuzzControls.gate = fuzzGateValue.getNextValue();
                fuzzControls.bias = fuzzBiasValue.getNextValue();
                fuzzControls.clip = fuzzClipValue.getNextValue();
                fuzzControls.body = fuzzBodyValue.getNextValue();
                fuzzControls.tone = fuzzToneValue.getNextValue();
                fuzzProcessor.setControls(fuzzControls);
            }
            if (hardClipInUse)
            {
                crusher::hardclip::Controls controls;
                controls.threshold = hardClipThresholdValue.getNextValue();
                controls.bias = hardClipBiasValue.getNextValue();
                controls.knee = hardClipKneeValue.getNextValue();
                controls.fold = hardClipFoldValue.getNextValue();
                controls.tone = hardClipToneValue.getNextValue();
                hardClipProcessor.setControls(controls);
            }
            if (combInUse)
            {
                crusher::comb::Controls combControls;
                combControls.time = combTimeValue.getNextValue();
                combControls.feedback = combFeedbackValue.getNextValue();
                combControls.damp = combDampValue.getNextValue();
                combControls.spread = combSpreadValue.getNextValue();
                combControls.tone = combToneValue.getNextValue();
                combProcessor.setControls(combControls);
            }
            if (asymInUse)
            {
                crusher::asym::Controls asymControls;
                asymControls.bias = asymBiasValue.getNextValue();
                asymControls.skew = asymSkewValue.getNextValue();
                asymControls.shape = asymShapeValue.getNextValue();
                asymControls.tone = asymToneValue.getNextValue();
                asymProcessor.setControls(asymControls);
            }
            if (humpInUse)
            {
                crusher::humpmodel::Controls controls;
                controls.body = humpBodyValue.getNextValue();
                controls.bias = humpBiasValue.getNextValue();
                controls.fold = humpFoldValue.getNextValue();
                controls.tone = humpToneValue.getNextValue();
                humpProcessor.setControls(controls);
            }
            const float typeBlend = distortionTypeCrossfade.getNextValue();
            const float distortionOnAmount = distortionEnabledValue.getNextValue();
            distortionBlends[static_cast<size_t>(i)] = distortionOnAmount;
            const bool changingType = previousDistortionType != currentDistortionType
                && typeBlend < 1.0f;
            float shapedL = inputL;
            float shapedR = inputR;
            if (distortionOnAmount > 0.0f)
            {
                const auto preFilterShape = [&](float sampleValue,
                                                 int channel, int type) noexcept
                {
                    if (type == humpDistortionType)
                    {
                        const float humpInput = humpProcessor.processPre(sampleValue, channel);
                        return mechShape ? (*mechShape)(humpInput) : humpInput;
                    }
                    return processDistortionType(sampleValue, drive, channel, type);
                };
                shapedL = preFilterShape(distortionInputL, 0, currentDistortionType);
                shapedR = preFilterShape(distortionInputR, 1, currentDistortionType);
                if (currentDistortionType == 24)
                    noiseProcessor.applyWidth(distortionInputL, distortionInputR, shapedL, shapedR);
                // Keep Amp's original pre-distortion Mono sound, including
                // its single processed channel being copied to both sides.
                if (monoDistInput && currentDistortionType == 6)
                    shapedR = shapedL;
                if (changingType)
                {
                    float oldL = preFilterShape(distortionInputL, 0, previousDistortionType);
                    float oldR = preFilterShape(distortionInputR, 1, previousDistortionType);
                    if (previousDistortionType == 24)
                        noiseProcessor.applyWidth(distortionInputL, distortionInputR, oldL, oldR);
                    if (monoDistInput && previousDistortionType == 6)
                        oldR = oldL;
                    shapedL = oldL + (shapedL - oldL) * typeBlend;
                    shapedR = oldR + (shapedR - oldR) * typeBlend;
                }
            }
            wetLeft[static_cast<size_t>(i)] = inputL
                + (shapedL - inputL) * distortionOnAmount;
            wetRight[static_cast<size_t>(i)] = inputR
                + (shapedR - inputR) * distortionOnAmount;

            // No Hump modulation or tube blend work for non-Hump types.
            if (humpInUse)
            {
                float humpFraction = currentDistortionType == humpDistortionType
                    ? 1.0f : 0.0f;
                if (changingType)
                {
                    const float oldHump = previousDistortionType == humpDistortionType
                        ? 1.0f : 0.0f;
                    humpFraction = oldHump + (humpFraction - oldHump) * typeBlend;
                }
                humpTubeBlends[static_cast<size_t>(i)] =
                    humpFraction * distortionOnAmount;
            }
        }

        // LP remains the original Hump processing, byte-identical at the
        // default shape. BP and HP are opt-in alternatives for every model.
        if (filterOn)
        {
            const int shape = juce::jlimit(0, 2,
                juce::roundToInt(load(raw.filterShape)));
            if (shape != previousFilterShape)
            {
                alternativeFilter.reset();
                if (shape == 0)
                    humpFilter.reset();
                previousFilterShape = shape;
            }
            if (shape == 0)
                humpFilter.process(wetLeft.data(), wetRight.data(),
                                   count, cutoff, resonance);
            else
                alternativeFilter.process(wetLeft.data(), wetRight.data(),
                                          count, cutoff, resonance, shape);
        }

        // Hump Tube follows the filter exactly as in HumpCrusher; no extra
        // template distortion is inserted between those two stages.
        if (humpInUse)
            for (int i = 0; i < count; ++i)
            {
                const float blend = humpTubeBlends[static_cast<size_t>(i)];
                if (blend <= 0.0f)
                    continue;
                auto& l = wetLeft[static_cast<size_t>(i)];
                auto& r = wetRight[static_cast<size_t>(i)];
                const float newL = humpProcessor.processPost(
                    tubeShape ? (*tubeShape)(l) : l, 0);
                const float newR = humpProcessor.processPost(
                    tubeShape ? (*tubeShape)(r) : r, 1);
                l += (newL - l) * blend;
                r += (newR - r) * blend;
            }

        // Shared distortion OUTPUT affects the wet effect path only. At 0 dB,
        // skip multiplication entirely to preserve the original neutral sound.
        for (int i = 0; i < count; ++i)
        {
            const float outputGain = distOutputGainValue.getNextValue();
            const float gain = 1.0f + (outputGain - 1.0f)
                * distortionBlends[static_cast<size_t>(i)];
            if (gain != 1.0f)
            {
                wetLeft[static_cast<size_t>(i)] *= gain;
                wetRight[static_cast<size_t>(i)] *= gain;
            }
        }

        // POST shapes the resulting distortion/filter signal. EMPH uses
        // stable complementary processing: exact inverse for bell/shelves,
        // limited correction for non-invertible notch/cut shapes.
        if (eqMode != crusher::eq::pre)
            for (int i = 0; i < count; ++i)
            {
                const float blend = eqBlends[static_cast<size_t>(i)];
                if (blend <= 0.0f)
                    continue;
                auto& l = wetLeft[static_cast<size_t>(i)];
                auto& r = wetRight[static_cast<size_t>(i)];
                const bool inverse = eqMode == crusher::eq::emphasis;
                const float newL = graphicEQ.processPost(l, 0, inverse);
                const float newR = graphicEQ.processPost(r, 1, inverse);
                l += (newL - l) * blend;
                r += (newR - r) * blend;
            }

        // Original Hump stereo-linked drive/soft-limit compressor.
        if (compOn)
            humpCompressor.process(wetLeft.data(), wetRight.data(),
                                   count, compAmount);

        // Rejoin the original template's sequencer Gate, Mix, Output and
        // smoothed host bypass. All original master behaviour is retained.
        for (int i = 0; i < count; ++i)
        {
            const int sample = start + i;
            const float dryL = dryLeft[static_cast<size_t>(i)];
            const float dryR = dryRight[static_cast<size_t>(i)];
            const auto& gate = gateGains[static_cast<size_t>(i)];
            const float wetL = wetLeft[static_cast<size_t>(i)]
                * gate[1];
            const float wetR = wetRight[static_cast<size_t>(i)]
                * gate[1];
            const float mix = mixValue.getNextValue();
            const float gain = outputGainValue.getNextValue();
            float processedL = gain * (dryL * (1.0f - mix) + wetL * mix);
            float processedR = gain * (dryR * (1.0f - mix) + wetR * mix);
            processedL *= gate[2];
            processedR *= gate[2];
            // The original Hump master clamps the processed output to
            // +/-0.9999. This also catches compressor detector overshoots
            // before they reach the host. The bypassed dry path stays dry.
            processedL = juce::jlimit(-0.9999f, 0.9999f, processedL);
            processedR = juce::jlimit(-0.9999f, 0.9999f, processedR);
            const float bypass = bypassValue.getNextValue();
            left[sample] = sanitiseSample(
                processedL + (dryL - processedL) * bypass, 64.0f);
            if (right != nullptr)
                right[sample] = sanitiseSample(
                    processedR + (dryR - processedR) * bypass, 64.0f);
        }
    }
    // Publish one coherent display snapshot after the final audio sample.
    std::uint32_t displaySnapshot = static_cast<std::uint32_t>(gateActiveStep + 1) << 18;
    for (int bank = 0; bank < bankCount; ++bank)
        displaySnapshot |= static_cast<std::uint32_t>(displaySteps[static_cast<size_t>(bank)] + 1) << (6 * bank);
    sequencerDisplaySteps.store(displaySnapshot, std::memory_order_relaxed);
    if (! distortionTypeCrossfade.isSmoothing())
        previousDistortionType = currentDistortionType;
}

void CrusherAudioProcessor::getStateInformation(juce::MemoryBlock& destination)
{
    const juce::ScopedLock lock(midiStateLock);
    auto state = parameters.copyState();
    state.setProperty("schemaVersion", stateSchemaVersion, nullptr);
    state.setProperty("editorZoomPercent", getEditorZoomPercent(), nullptr);
    writeMidiMappingsToState(state);
    if (const auto xml = state.createXml())
        copyXmlToBinary(*xml, destination);
}

void CrusherAudioProcessor::setStateInformation(const void* data, int size)
{
    const auto xml = getXmlFromBinary(data, size);
    if (xml == nullptr || ! xml->hasTagName("CrusherParameters"))
        return;
    auto state = juce::ValueTree::fromXml(*xml);
    if (completeCompatibleState(state, true).failed())
        return;
    if (!validateSequencerTargetState(state)) return;
    const juce::ScopedLock lock(midiStateLock);
    restoreMidiMappingsFromState(state);
    setEditorZoomPercent(static_cast<int>(state.getProperty("editorZoomPercent", getEditorZoomPercent())));
    state.removeProperty("editorZoomPercent", nullptr);
    setSavedParameterState(state);
    parameters.replaceState(state);
    for (int bank = 0; bank < crusher::sequencer::bankCount; ++bank)
    {
        selectedWaveforms[static_cast<size_t>(bank)] = juce::jlimit(-1, 13, static_cast<int>(state.getProperty("waveform" + juce::String(bank + 1), 4)));
        selectedUserSequences[static_cast<size_t>(bank)] = juce::File();
    }
    pendingProcessingReset.store(true, std::memory_order_release);
}

juce::AudioProcessorEditor* CrusherAudioProcessor::createEditor()
{
    return new CrusherAudioProcessorEditor(*this);
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new CrusherAudioProcessor();
}
