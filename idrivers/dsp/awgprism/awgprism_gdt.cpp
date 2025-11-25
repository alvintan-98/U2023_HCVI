/*************************************************************************\
* (c) Copyright 2018-2018, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "awgprism_gdt.h"
#include "awgprism.h"
#include "config/phx_prism/PRISMGlobals.h"
#include "support_lib/prism/config/prismConfigSupport.h" // for getChannelFirstRsrcItem()
#include "support_lib/prism/idriver/prismSupport.h"      // for isPpin, isNpin, and channelSettings
#include "support_lib/prism/idriver/prismGdtSupport.h"   
#include "XDB/Phoenix/derived/registers/PHX_PRISM.h"     // for SRC_TONE_SEQ_CTRL
#include <algorithm>                                     // for std::sort
#include <map>

#define NO_UNITS    NULL
#define WRITEABLE   true
#define READ_ONLY  false
#define PROP_CHECK_OFF 0
#define PROP_CHECK_ON  1

#define WHITE  0
#define BLACK  0
#define BROWN  1
#define YELLOW 2
#define RED    3
#define GREEN  4
#define BLUE   5    

using namespace LTXC;
using namespace LTXC::PHX_PRISM;

namespace
{
    enum DSP_CONNECT_PATH {
        DSP_PRISM_SPECIFIC = DSP_TO_IF,
        DSP_DISCONNECTED
    };

    struct Cell
    {
        Cell()
        {
            mText = "";
            mBackgroundColor = WHITE;
            mForegroundColor = BLACK;
        }
        std::string mText;
        int mBackgroundColor;
        int mForegroundColor;
    };

    struct Table: public std::map<int, std::map<int, std::map<int, Cell> > >
    {};

    // Get the list of pins' names for a given sequence
    StringS getSequencePinsNames(StringS name)
    {
        UTL_CONST_SEQUENCE_MAP_ITERATOR iter;
        UTL_SEQUENCE* sequence = UTL_WAVEFORM_MANAGER::GetDSPInstance()->GetFirstSequence(iter);
        while (sequence) {
            if (sequence->GetName() == name)
                return sequence->GetPins().GetText();
            sequence = UTL_WAVEFORM_MANAGER::GetDSPInstance()->GetNextSequence(iter);
        }
        return "N/A";
    }
} // end namespace


void AWGPRISM_GDT_Instrument::SetEditable(int prop_id, const PinML& pins, const BoolM& state)
{
  SetPropertyEditable(prop_id, state[UTL_SiteInfo::GetFirstActiveSite()]);
}

void AWGPRISM_GDT_Instrument::SetEditable(int prop_id, int pinIdx, int siteNum, bool state)
{
    SetPropertyEditable(prop_id, state);
}

void AWGPRISM_GDT_Instrument::InitializeSpecific()
{
    // Order dependency is important for Initialization of GDT
    // 1. Register properties
    // 2. Load enumerations
    // 3. Register panel(s)

    // Register the Sequence table
    RegisterProperty(GDT_PR_SEQUENCE_TABLE, new UTL_GDT_PROPERTY("sequenceTable", GDT_PROPERTY_TYPE_TABLE, NO_UNITS, !WRITEABLE, "SeqTable"));

    // Register the connect properties
    RegisterProperty(GDT_PR_CHANNEL_CONNECTION, new UTL_GDT_PROPERTY("Channel Connection", GDT_PROPERTY_TYPE_STRING, NO_UNITS, READ_ONLY, "The overall connection state of the current channel", PROP_CHECK_OFF));
    RegisterProperty(GDT_PR_CONNECT_MODE, new UTL_GDT_PROPERTY("Connect Mode", GDT_PROPERTY_TYPE_ENUM, NO_UNITS, WRITEABLE, "Select a connection mode for the selected pin", PROP_CHECK_OFF));
    RegisterProperty(GDT_PR_CONNECT_PATH, new UTL_GDT_PROPERTY("Connect Path", GDT_PROPERTY_TYPE_ENUM, NO_UNITS, WRITEABLE, "Select a connection path for the selected pin", PROP_CHECK_OFF));

    // Register the switch properties
    RegisterProperty(GDT_PR_SWITCH_DUT_LOOPBACK_P, new UTL_GDT_PROPERTY("Switch DUT Loopback P", GDT_PROPERTY_TYPE_UINT, NO_UNITS, READ_ONLY, "Switch that decides between DSP_LOOPBACK or DSP_TO_DUT mode"));
    RegisterProperty(GDT_PR_SWITCH_DUT_ALT_P,      new UTL_GDT_PROPERTY("Switch DUT ALT P",      GDT_PROPERTY_TYPE_UINT, NO_UNITS, READ_ONLY, "Switch that decides if the current channel is in DSP or ALT mode"));
    RegisterProperty(GDT_PR_SWITCH_DUT_P,          new UTL_GDT_PROPERTY("Switch DUT P",          GDT_PROPERTY_TYPE_UINT, NO_UNITS, READ_ONLY, "Switch that decides between AP and BP DUT resource"));
    RegisterProperty(GDT_PR_SWITCH_DUT_LOOPBACK_N, new UTL_GDT_PROPERTY("Switch DUT Loopback N", GDT_PROPERTY_TYPE_UINT, NO_UNITS, READ_ONLY, "Switch that decides between DSP_LOOPBACK or DSP_TO_DUT mode"));
    RegisterProperty(GDT_PR_SWITCH_DUT_ALT_N,      new UTL_GDT_PROPERTY("Switch DUT ALT N",      GDT_PROPERTY_TYPE_UINT, NO_UNITS, READ_ONLY, "Switch that decides if the current channel is in DSP or ALT mode"));
    RegisterProperty(GDT_PR_SWITCH_DUT_N,          new UTL_GDT_PROPERTY("Switch DUT N",          GDT_PROPERTY_TYPE_UINT, NO_UNITS, READ_ONLY, "Switch that decides between AN and BN DUT resource"));
    RegisterProperty(GDT_PR_SWITCH_OFFSET_MODE,    new UTL_GDT_PROPERTY("Switch Offset Mode",    GDT_PROPERTY_TYPE_UINT, NO_UNITS, READ_ONLY, "Switch that decides if Offset Mode is GROUND, DUT, or INTERNAL"));
    RegisterProperty(GDT_PR_SWITCH_OFFSET_ALT,     new UTL_GDT_PROPERTY("Switch Offset ALT",     GDT_PROPERTY_TYPE_UINT, NO_UNITS, READ_ONLY, "Switch that decides if offset is in ALT mode"));
    RegisterProperty(GDT_PR_SWITCH_VCM_DUT,        new UTL_GDT_PROPERTY("Switch VCM DUT",        GDT_PROPERTY_TYPE_UINT, NO_UNITS, READ_ONLY, "Switch that decides between VCM1 and VCM2 DUT resource"));

    // Register the waveform properties
    RegisterProperty(GDT_PR_WAVEFORM_SEQUENCE_NAME,      new UTL_GDT_PROPERTY("Waveform Or Sequence",     GDT_PROPERTY_TYPE_STRING, NO_UNITS, READ_ONLY, "Current waveform or sequence for selected pin",          PROP_CHECK_OFF));
    RegisterProperty(GDT_PR_WAVEFORM_WAVELET,            new UTL_GDT_PROPERTY("Wavelet",                  GDT_PROPERTY_TYPE_STRING, NO_UNITS, READ_ONLY, "Current wavelet of current sequence for selected pin",   PROP_CHECK_OFF));
    RegisterProperty(GDT_PR_WAVEFORM_TYPE,               new UTL_GDT_PROPERTY("Type",                     GDT_PROPERTY_TYPE_STRING, NO_UNITS, READ_ONLY, "Indicates if the current pin is a waveform or sequence", PROP_CHECK_OFF));
    RegisterProperty(GDT_PR_WAVEFORM_WAVELET_COUNT,      new UTL_GDT_PROPERTY("Wavelet Index",            GDT_PROPERTY_TYPE_STRING, NO_UNITS, READ_ONLY, "Index of current wavelet / Total number of wavelets for the current sequence", PROP_CHECK_OFF));
    RegisterProperty(GDT_PR_WAVEFORM_AMPLITUDE,          new UTL_GDT_PROPERTY("Sine Amplitude",           GDT_PROPERTY_TYPE_FLOAT,  "V",      READ_ONLY, "Amplitude of waveform",                                  PROP_CHECK_OFF));
    RegisterProperty(GDT_PR_WAVEFORM_FREQUENCY,          new UTL_GDT_PROPERTY("Sine Frequency",           GDT_PROPERTY_TYPE_FLOAT,  "Hz",     READ_ONLY, "Frequency of waveform",                                  PROP_CHECK_OFF));
    RegisterProperty(GDT_PR_WAVEFORM_PHASE,              new UTL_GDT_PROPERTY("Phase",                    GDT_PROPERTY_TYPE_FLOAT,  NO_UNITS, READ_ONLY, "Phase of waveform",                                      PROP_CHECK_OFF));
    RegisterProperty(GDT_PR_WAVEFORM_OFFSET,             new UTL_GDT_PROPERTY("Sine Differential Offset", GDT_PROPERTY_TYPE_FLOAT,  "V",      READ_ONLY, "Differential Offset of waveform",                        PROP_CHECK_OFF));
    RegisterProperty(GDT_PR_WAVEFORM_RANGE,              new UTL_GDT_PROPERTY("Range",                    GDT_PROPERTY_TYPE_FLOAT,  "V",      READ_ONLY, "Range of waveform",                                      PROP_CHECK_OFF));
    RegisterProperty(GDT_PR_WAVEFORM_RESOLVED_AMPLITUDE, new UTL_GDT_PROPERTY("Resolved Amplitude",       GDT_PROPERTY_TYPE_FLOAT,  "V",      READ_ONLY, "Resolved Amplitude of waveform",                         PROP_CHECK_OFF));
    RegisterProperty(GDT_PR_WAVEFORM_RESOLVED_FREQUENCY, new UTL_GDT_PROPERTY("Resolved Frequency",       GDT_PROPERTY_TYPE_FLOAT,  "Hz",     READ_ONLY, "Resolved Frequency of waveform",                         PROP_CHECK_OFF));
    RegisterProperty(GDT_PR_WAVEFORM_RESOLVED_PHASE,     new UTL_GDT_PROPERTY("Resolved Phase",           GDT_PROPERTY_TYPE_FLOAT,  NO_UNITS, READ_ONLY, "Resolved Phase of waveform",                             PROP_CHECK_OFF));
    
    // Register the trigger properties
    RegisterProperty(GDT_PR_TRIGGER_START_STATE,   new UTL_GDT_PROPERTY("Start Trigger Prism",         GDT_PROPERTY_TYPE_ENUM, NO_UNITS, WRITEABLE, "Connect or disconnect start trigger", PROP_CHECK_ON));
    RegisterProperty(GDT_PR_TRIGGER_NEXT_STATE,    new UTL_GDT_PROPERTY("Next Trigger Prism",          GDT_PROPERTY_TYPE_ENUM, NO_UNITS, WRITEABLE, "Connect or disconnect next trigger",  PROP_CHECK_ON));
    RegisterProperty(GDT_PR_TRIGGER_START_SYNCREF, new UTL_GDT_PROPERTY("Start Trigger SyncRef Prism", GDT_PROPERTY_TYPE_STRING, NO_UNITS, WRITEABLE, "Enter SyncRef string for start trigger", PROP_CHECK_OFF));
    RegisterProperty(GDT_PR_TRIGGER_NEXT_SYNCREF,  new UTL_GDT_PROPERTY("Next Trigger SyncRef Prism",  GDT_PROPERTY_TYPE_STRING, NO_UNITS, WRITEABLE, "Enter SyncRef string for next trigger",  PROP_CHECK_OFF));

    // Load the valid AWGPRISM enumerations for connect mode.
    LoadEnum(GDT_PR_CONNECT_MODE, 0, "DSP_MODE_SE", DSP_MODE_SE);
    LoadEnum(GDT_PR_CONNECT_MODE, 1, "DSP_MODE_DIFF", DSP_MODE_DIFF);

    // Load the valid AWGPRISM enumerations for connect path.
    LoadEnum(GDT_PR_CONNECT_PATH, 0, "DSP_TO_DUT", DSP_TO_DUT);
    LoadEnum(GDT_PR_CONNECT_PATH, 1, "DSP_LOOPBACK", DSP_LOOPBACK);
    LoadEnum(GDT_PR_CONNECT_PATH, 2, "DSP_DISCONNECTED", DSP_DISCONNECTED);

    // Load the valid AWGPRISM enumerations for offset mode.
    LoadEnum(DSP_GDT_PR_OFFSET_MODE, 0, "DSP_OFFSET_GROUND", DSP_OFFSET_GROUND);
    LoadEnum(DSP_GDT_PR_OFFSET_MODE, 1, "DSP_OFFSET_DUT", DSP_OFFSET_DUT);
    LoadEnum(DSP_GDT_PR_OFFSET_MODE, 2, "DSP_OFFSET_INTERNAL", DSP_OFFSET_INTERNAL);

    // Load the valid AWGPRISM enumerations for start trigger.
    LoadEnum(GDT_PR_TRIGGER_START_STATE, 0, "CONNECT_ON", CONNECT_ON);
    LoadEnum(GDT_PR_TRIGGER_START_STATE, 1, "CONNECT_OFF", CONNECT_OFF);

    // Load the valid AWGPRISM enumerations for next trigger.
    LoadEnum(GDT_PR_TRIGGER_NEXT_STATE, 0, "CONNECT_ON", CONNECT_ON);
    LoadEnum(GDT_PR_TRIGGER_NEXT_STATE, 1, "CONNECT_OFF", CONNECT_OFF);

    // Register the GDT panels for the AWGPRISM
    RegisterPanel(UTL_DRIVER_NAME_AWGPRISM, AWGPRISM_GDT_PANEL_MAIN, new UTL_GDT_PANEL("GDT_AWGPRISM_Link1", "awgprism.xml", UTL_DRIVER_NAME_AWGPRISM, GetHardwareType()));
    RegisterPanel(UTL_DRIVER_NAME_AWGPRISM, AWGPRISM_GDT_PANEL_SECONDARY, new UTL_GDT_PANEL("GDT_AWGPRISM_Seq_Link2", "awgprismSeq.xml", "Sequence", GetHardwareType()));
}

//-----------------------------------------------------------------------------
// This method is used to handle situations where user changes to one control affect the values or
// visibility state of other controls.  For example, a mutually exclusive set of relays...closing
// one should force the others open.  Another example could be a drop down list control that's only
// enabled or visible when a relay is closed that corresponds to it's usage.
//-----------------------------------------------------------------------------
void AWGPRISM_GDT_Instrument::CheckProperties(const PinM& Pin)
{
    bool isTriggerConnected = (GetPropertyValueIntS(GDT_PR_TRIGGER_START_STATE, Pin) == (int)CONNECT_ON);
    if (PropertyHasNewValue(GDT_PR_TRIGGER_START_STATE, Pin))
        SetEditable(GDT_PR_TRIGGER_START_SYNCREF, Pin, BoolM(isTriggerConnected));
    isTriggerConnected = (GetPropertyValueIntS(GDT_PR_TRIGGER_NEXT_STATE, Pin) == (int)CONNECT_ON);
    if (PropertyHasNewValue(GDT_PR_TRIGGER_NEXT_STATE, Pin))
        SetEditable(GDT_PR_TRIGGER_NEXT_SYNCREF, Pin, BoolM(isTriggerConnected));
}

void AWGPRISM_GDT_Instrument::GetProperties(const PinML& Pins)
{
    // Base class handles:
    // - Push buttons: Initialize, Start, Stop, Apply DC
    // - Writeable fields: Static DC Output, Offset Mode, Offset, Impedance
    // - Read-only fields: Status
    DSP_GDT_Instrument::GetProperties(Pins);

    GetConnectionProperties(Pins);
    GetWaveformProperties(Pins);
    GetSequenceTable(Pins);
}

void AWGPRISM_GDT_Instrument::GetConnectionProperties(const PinML& Pins)
{
    // Trigger connections
    IntM1D triggerStartState = DSP.GetTriggerConnectState(Pins, DSP_TRIGGER_START);
    IntM1D triggerNextState = DSP.GetTriggerConnectState(Pins, DSP_TRIGGER_NEXT);
    SetPropertyValueIntM1D(GDT_PR_TRIGGER_START_STATE, Pins, triggerStartState);
    SetPropertyValueIntM1D(GDT_PR_TRIGGER_NEXT_STATE, Pins, triggerNextState);
    SetPropertyValueStringM1D(GDT_PR_TRIGGER_START_SYNCREF, Pins, DSP.GetTriggerSyncRef(Pins, DSP_TRIGGER_START));
    SetPropertyValueStringM1D(GDT_PR_TRIGGER_NEXT_SYNCREF, Pins, DSP.GetTriggerSyncRef(Pins, DSP_TRIGGER_NEXT));

    // M1D properties
    DSPOffsetModeM1D offsetMode(DSP.GetOffsetMode(Pins));
    DSPConnectModeM1D connectModeDUT(DSP.GetConnectMode(Pins, DSP_TO_DUT));
    DSPConnectModeM1D connectModeLB(DSP.GetConnectMode(Pins, DSP_LOOPBACK));
    ConnectStateM1D connectStateDUT(DSP.GetConnectState(Pins, DSP_TO_DUT));
    ConnectStateM1D connectStateLB(DSP.GetConnectState(Pins, DSP_LOOPBACK));

    utl_IPinML internalPins = UTL_GetInternalPinML(Pins);
    for (utl_IPinMLIter iter = internalPins.Begin(); !iter.End(); iter++) {
        const utl_PinSRec &pinSRec(*iter);
        int pinIndex = pinSRec.GetPinIndex();
        SITE site = pinSRec.GetSite();

        // Set offset mode switch
        DSPOffsetModeS mode = offsetMode[site][pinIndex];
        if (mode == DSP_OFFSET_GROUND)
            SetPropertyValueUnsignedS(GDT_PR_SWITCH_OFFSET_MODE, pinIndex, site, OFFSET_GND);
        else if (mode == DSP_OFFSET_INTERNAL)
            SetPropertyValueUnsignedS(GDT_PR_SWITCH_OFFSET_MODE, pinIndex, site, OFFSET_INTERNAL);
        else if (mode == DSP_OFFSET_DUT)
            SetPropertyValueUnsignedS(GDT_PR_SWITCH_OFFSET_MODE, pinIndex, site, OFFSET_DUT);
        else
            SetPropertyValueUnsignedS(GDT_PR_SWITCH_OFFSET_MODE, pinIndex, site, OFFSET_OPEN);

        PrismGdtSupport *gdtSupport = PrismGdtSupport::getInstance();
        const SwitchSetup &switches = gdtSupport->GetConnectionSwitchSetup(pinSRec, Core::TesterBus::TesterItf::isSimMode());

        // Set switches based on the connections
        SetPropertyValueUnsignedS(GDT_PR_SWITCH_DUT_LOOPBACK_P, pinIndex, site, switches.dspOrLoopback_P);
        SetPropertyValueUnsignedS(GDT_PR_SWITCH_DUT_LOOPBACK_N, pinIndex, site, switches.dspOrLoopback_N);
        SetPropertyValueUnsignedS(GDT_PR_SWITCH_DUT_ALT_P, pinIndex, site, switches.dspOrAlt_P);
        SetPropertyValueUnsignedS(GDT_PR_SWITCH_DUT_ALT_N, pinIndex, site, switches.dspOrAlt_N);
        SetPropertyValueUnsignedS(GDT_PR_SWITCH_DUT_P, pinIndex, site, switches.dutResource_P);
        SetPropertyValueUnsignedS(GDT_PR_SWITCH_DUT_N, pinIndex, site, switches.dutResource_N);
        SetPropertyValueUnsignedS(GDT_PR_SWITCH_OFFSET_ALT, pinIndex, site, switches.dspOrAlt_VCM);
        SetPropertyValueUnsignedS(GDT_PR_SWITCH_VCM_DUT, pinIndex, site, switches.dutResource_VCM);

        // Update the connect path and mode
        IntS connectPath = (connectStateLB[site][pinIndex] == CONNECT_ON) ? (IntS)DSP_LOOPBACK : ((connectStateDUT[site][pinIndex] == CONNECT_ON) ? (IntS)DSP_TO_DUT : (IntS)DSP_DISCONNECTED);
        DSPConnectModeS connectMode = ((connectPath == DSP_LOOPBACK) ? connectModeLB[site][pinIndex] : connectModeDUT[site][pinIndex]);
        SetPropertyValueIntS(GDT_PR_CONNECT_PATH, pinIndex, site, connectPath);
        SetPropertyValueIntS(GDT_PR_CONNECT_MODE, pinIndex, site, connectMode);

        // Update the overall channel connection state
        const StringS channelConnection = gdtSupport->GetChannelConnectionState(pinSRec, Core::TesterBus::TesterItf::isSimMode());
        SetPropertyValueStringS(GDT_PR_CHANNEL_CONNECTION, pinIndex, site, channelConnection);

        // Set syncref fields editable if trigger connected
        bool startConnected(triggerStartState[site][pinIndex] == CONNECT_ON);
        bool nextConnected(triggerNextState[site][pinIndex] == CONNECT_ON);
        SetEditable(GDT_PR_TRIGGER_START_SYNCREF, pinIndex, site, startConnected);
        SetEditable(GDT_PR_TRIGGER_NEXT_SYNCREF, pinIndex, site, nextConnected);
    }
}

void AWGPRISM_GDT_Instrument::GetWaveformProperties(const PinML& Pins)
{
    PrismWaveformSupport *wfSupport = PrismWaveformSupport::getAwgInstance();
    static UTL_WAVEFORM_MANAGER *wfMgr = UTL_WAVEFORM_MANAGER::GetDSPInstance();
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());

    utl_IPinML internalPins = UTL_GetInternalPinML(Pins);
    internalPins.DisableInvalidPins();
    utl_IPinMLIter piter;
    for (piter = internalPins.Begin(); !piter.End(); piter++) {
        const utl_PinSRec &pinSRec(*piter);
        int pinIndex = pinSRec.GetPinIndex();
        SITE site = pinSRec.GetSite();
        int const resId(PrismConfigSupport::getChannelFirstRsrcItem(pinSRec.GetTesterBusResourceItem()).getRsrcNum());
        const ChannelSetting &setting = wfSupport->getChannelSetting(resId);

        using namespace SEG1::PRISM;
        reg.setResource(pinSRec.GetTesterBusResourceItem());
        unsigned int rangeSel = ((reg.read(SRC_REL) & SRC_REL_RNG_SEL) >> SRC_REL_RNG_SEL_OFFSET);
        const double resolvedRange = (rangeSel == 0x0) ? 0.1 : (rangeSel == 0x1 ? 0.5 : 1.0);

        // Default values to set if there is no prepared waveform or sequence
        FloatM ampl(0.0), freq(0.0), offset(0.0), phase(0.0), range(0.0);
        double amplDDS(0.0), freqDDS(0.0), phaseDDS(0.0);
        StringS wfOrSeqName(""), waveletName(""), sequenceOrWaveform(""), waveletIdxString("");

        wfOrSeqName = setting.waveformOrSequenceName;
        if (setting.isSequence) {
            UTL_SEQUENCE *sequencePtr = wfMgr->FindSequence(wfOrSeqName);
            UTL_DSP_SEQUENCE* sequence = dynamic_cast<UTL_DSP_SEQUENCE*>(sequencePtr);
            if (sequence) {
                sequenceOrWaveform = "Sine Sequence (Real)";
                int numWavelets = DSP.GetWaveletCount(wfOrSeqName);
                unsigned int waveletIdxFromReg = ((reg.read(SRC_TONE_SEQ_CTRL) & SRC_TONE_SEQ_CTRL_STEP_NUM_IN_SEQ) >> SRC_TONE_SEQ_CTRL_STEP_NUM_IN_SEQ_OFFSET);
                int waveletIdx = waveletIdxFromReg - 1;
                UTL_WAVELET *waveletPtr = (waveletIdx >= 0) ? sequence->GetWavelet(waveletIdx) : NULL;
                UTL_WAVEFORM *waveformPtr = (waveletPtr) ? waveletPtr->GetWaveform() : NULL;
                if (waveformPtr) {
                    waveletName = waveformPtr->GetName();
                    waveletIdxString = StringS(std::to_string(waveletIdx + 1).c_str()) + " / ";
                    waveletIdxString += StringS(std::to_string(numWavelets).c_str());
                    ampl = DSP.GetSineAmplitude(waveletName);
                    freq = DSP.GetSineFrequency(waveletName);
                    offset = DSP.GetSineOffset(waveletName);
                    phase = DSP.GetSinePhase(waveletName);
                    amplDDS = setting.ddsSettings[waveletIdx].amplitudeHw;
                    freqDDS = setting.ddsSettings[waveletIdx].tone;
                    phaseDDS = setting.ddsSettings[waveletIdx].phase;
                }
                double maxAmpl(setting.ddsSettings[0].amplitude);
                for (int ii(0); ii < numWavelets; ++ii) {
                    if (setting.ddsSettings[ii].amplitude > maxAmpl)
                        maxAmpl = setting.ddsSettings[ii].amplitude;
                }
                range = (sequence->GetIsRangeSetByUser()) ? sequence->GetRange() : maxAmpl;
            }
            else
                wfOrSeqName = "";
        }
        else { // isWaveform
            UTL_WAVEFORM *waveformPtr = wfMgr->FindWaveform(wfOrSeqName);
            UTL_DSP_WAVEFORM *waveform = dynamic_cast<UTL_DSP_WAVEFORM*>(waveformPtr);
            if (waveform) {
                sequenceOrWaveform = "Sine Waveform (Real)";
                ampl = DSP.GetSineAmplitude(wfOrSeqName);
                freq = DSP.GetSineFrequency(wfOrSeqName);
                offset = DSP.GetSineOffset(wfOrSeqName);
                phase = DSP.GetSinePhase(wfOrSeqName);
                amplDDS = setting.ddsSettings.back().amplitudeHw;
                freqDDS = setting.ddsSettings.back().tone;
                phaseDDS = setting.ddsSettings.back().phase;
                range = (waveform->GetIsRangeSetByUser()) ? waveform->GetRange() : ampl;
            }
            else
                wfOrSeqName = "";
        }
        SetPropertyValueStringS(GDT_PR_WAVEFORM_SEQUENCE_NAME, pinIndex, site, wfOrSeqName);
        SetPropertyValueStringS(GDT_PR_WAVEFORM_WAVELET, pinIndex, site, waveletName);
        SetPropertyValueStringS(GDT_PR_WAVEFORM_TYPE, pinIndex, site, sequenceOrWaveform);
        SetPropertyValueStringS(GDT_PR_WAVEFORM_WAVELET_COUNT, pinIndex, site, waveletIdxString);
        SetPropertyValueFloatS(GDT_PR_WAVEFORM_AMPLITUDE, pinIndex, site, ampl[site]);
        SetPropertyValueFloatS(GDT_PR_WAVEFORM_FREQUENCY, pinIndex, site, freq[site]);
        SetPropertyValueFloatS(GDT_PR_WAVEFORM_PHASE, pinIndex, site, phase[site]);
        SetPropertyValueFloatS(GDT_PR_WAVEFORM_OFFSET, pinIndex, site, offset[site]);
        SetPropertyValueFloatS(GDT_PR_WAVEFORM_RANGE, pinIndex, site, (range != UTL_VOID) ? range[site] : (FloatS)UTL_VOID);
        // Update the hardware resolved values
        SetPropertyValueFloatS(GDT_PR_WAVEFORM_RESOLVED_AMPLITUDE, pinIndex, site, amplDDS);
        SetPropertyValueFloatS(GDT_PR_WAVEFORM_RESOLVED_FREQUENCY, pinIndex, site, freqDDS);
        SetPropertyValueFloatS(GDT_PR_WAVEFORM_RESOLVED_PHASE, pinIndex, site, phaseDDS);
        SetPropertyValueFloatS(DSP_GDT_PR_RESOLVED_RANGE, pinIndex, site, resolvedRange);
    }
}

void AWGPRISM_GDT_Instrument::GetSequenceTable(PinML const &Pins)
{
    if (PropertyExists(GDT_PR_SEQUENCE_TABLE))
    {
        Table table;
        int numPins = Pins.GetNumPins();
        int numColumns = 7;
        SITE firstActiveSite = UTL_SiteInfo::GetFirstActiveSite();

        for (int pinIdx(0); pinIdx < numPins; ++pinIdx) {
            PinM pin = Pins[pinIdx];
            StringS1D seqNames = DSP.GetSequenceNames(pin);
            std::vector<std::string> seqs;
            for (RStringS1DIter it = seqNames.Begin(); !it.End(); ++it) {
                const char *seq = *it;
                seqs.push_back(seq);
            }
            std::sort(seqs.begin(), seqs.end());
            int rowIdx(-1);

            for (auto &seqItr : seqs) {
                StringS seq = seqItr.c_str();
                rowIdx += 1;

                // Header
                for (int columnIdx = 0; columnIdx < numColumns; columnIdx++) {
                    switch (columnIdx) {
                        case 0:
                            table[pinIdx][rowIdx][columnIdx].mBackgroundColor = YELLOW;
                            table[pinIdx][rowIdx][columnIdx].mForegroundColor = BLACK;
                            table[pinIdx][rowIdx][columnIdx].mText = "Sequence Name";
                            break;

                        case 1:
                            table[pinIdx][rowIdx][columnIdx].mBackgroundColor = YELLOW;
                            table[pinIdx][rowIdx][columnIdx].mForegroundColor = BLACK;
                            table[pinIdx][rowIdx][columnIdx].mText = "Sequence Params";
                            break;
                        case 2:
                            table[pinIdx][rowIdx][columnIdx].mBackgroundColor = YELLOW;
                            table[pinIdx][rowIdx][columnIdx].mForegroundColor = BLACK;
                            table[pinIdx][rowIdx][columnIdx].mText = "Pins";
                            break;
                        default:
                            table[pinIdx][rowIdx][columnIdx].mBackgroundColor = YELLOW;
                            table[pinIdx][rowIdx][columnIdx].mForegroundColor = BLACK;
                            table[pinIdx][rowIdx][columnIdx].mText = "";
                            break;
                    }
                } // end column loop

                rowIdx += 1; // next row
                for (int columnIdx = 0; columnIdx < numColumns; columnIdx++) {
                    switch (columnIdx) {
                        case 0:
                            table[pinIdx][rowIdx][columnIdx].mBackgroundColor = WHITE;
                            table[pinIdx][rowIdx][columnIdx].mForegroundColor = BLACK;
                            table[pinIdx][rowIdx][columnIdx].mText = seq;
                            break;
                        case 2:
                            table[pinIdx][rowIdx][columnIdx].mBackgroundColor = WHITE;
                            table[pinIdx][rowIdx][columnIdx].mForegroundColor = BLACK;
                            table[pinIdx][rowIdx][columnIdx].mText = getSequencePinsNames(seq);
                            break;
                        default:
                            table[pinIdx][rowIdx][columnIdx].mBackgroundColor = WHITE;
                            table[pinIdx][rowIdx][columnIdx].mForegroundColor = BLACK;
                            table[pinIdx][rowIdx][columnIdx].mText = "";
                            break;
                    }
                } // end column loop

                rowIdx += 1; // next row
                for (int columnIdx = 0; columnIdx < numColumns; columnIdx++) {
                    switch (columnIdx) {
                        case 1:
                            table[pinIdx][rowIdx][columnIdx].mBackgroundColor = BROWN;
                            table[pinIdx][rowIdx][columnIdx].mForegroundColor = BLACK;
                            table[pinIdx][rowIdx][columnIdx].mText = "Wavelet Params";
                            break;
                        case 2:
                            table[pinIdx][rowIdx][columnIdx].mBackgroundColor = BROWN;
                            table[pinIdx][rowIdx][columnIdx].mForegroundColor = BLACK;
                            table[pinIdx][rowIdx][columnIdx].mText = "Wavelet Name";
                            break;
                        case 3:
                            table[pinIdx][rowIdx][columnIdx].mBackgroundColor = BROWN;
                            table[pinIdx][rowIdx][columnIdx].mForegroundColor = BLACK;
                            table[pinIdx][rowIdx][columnIdx].mText = "Waveform Name";
                            break;
                        case 4:
                            table[pinIdx][rowIdx][columnIdx].mBackgroundColor = BROWN;
                            table[pinIdx][rowIdx][columnIdx].mForegroundColor = BLACK;
                            table[pinIdx][rowIdx][columnIdx].mText = "Frequency (Hz)";
                            break;
                        case 5:
                            table[pinIdx][rowIdx][columnIdx].mBackgroundColor = BROWN;
                            table[pinIdx][rowIdx][columnIdx].mForegroundColor = BLACK;
                            table[pinIdx][rowIdx][columnIdx].mText = "Amplitude (V)";
                            break;
                        case 6:
                            table[pinIdx][rowIdx][columnIdx].mBackgroundColor = BROWN;
                            table[pinIdx][rowIdx][columnIdx].mForegroundColor = BLACK;
                            table[pinIdx][rowIdx][columnIdx].mText = "Phase";
                            break;

                        default:
                            table[pinIdx][rowIdx][columnIdx].mBackgroundColor = BROWN;
                            table[pinIdx][rowIdx][columnIdx].mForegroundColor = BLACK;
                            table[pinIdx][rowIdx][columnIdx].mText = "";
                            break;
                    }
                } // end column loop

                int numWavelets = DSP.GetWaveletCount(seq);
                for (int waveletIdx(0); waveletIdx < numWavelets; ++waveletIdx) {
                    rowIdx += 1;
                    DSPSequenceSetupStruct settings = DSP.GetWaveletSettings(seq, waveletIdx);

                    for (int columnIdx(0); columnIdx < numColumns; ++columnIdx) {
                        switch (columnIdx) {
                            case 2:
                                table[pinIdx][rowIdx][columnIdx].mBackgroundColor = WHITE;
                                table[pinIdx][rowIdx][columnIdx].mForegroundColor = BLACK;
                                table[pinIdx][rowIdx][columnIdx].mText = (std::string)settings.WaveletName[firstActiveSite];
                                break;
                            case 3:
                                table[pinIdx][rowIdx][columnIdx].mBackgroundColor = WHITE;
                                table[pinIdx][rowIdx][columnIdx].mForegroundColor = BLACK;
                                table[pinIdx][rowIdx][columnIdx].mText = (std::string)settings.WaveformName;
                                break;
                            case 4:
                                table[pinIdx][rowIdx][columnIdx].mBackgroundColor = WHITE;
                                table[pinIdx][rowIdx][columnIdx].mForegroundColor = BLACK;
                                table[pinIdx][rowIdx][columnIdx].mText = DSP.GetSineFrequency(settings.WaveformName).GetText();
                                break;
                            case 5:
                                table[pinIdx][rowIdx][columnIdx].mBackgroundColor = WHITE;
                                table[pinIdx][rowIdx][columnIdx].mForegroundColor = BLACK;
                                table[pinIdx][rowIdx][columnIdx].mText = DSP.GetSineAmplitude(settings.WaveformName).GetText();
                                break;
                            case 6:
                                table[pinIdx][rowIdx][columnIdx].mBackgroundColor = WHITE;
                                table[pinIdx][rowIdx][columnIdx].mForegroundColor = BLACK;
                                table[pinIdx][rowIdx][columnIdx].mText = DSP.GetSinePhase(settings.WaveformName).GetText();
                                break;

                            default:
                                table[pinIdx][rowIdx][columnIdx].mBackgroundColor = WHITE;
                                table[pinIdx][rowIdx][columnIdx].mForegroundColor = BLACK;
                                table[pinIdx][rowIdx][columnIdx].mText = "";
                                break;
                        }
                    }
                } // end wavelet loop
            }
        }

        EVD_GDTProperty *propx = get_property("sequenceTable");

        if (propx) {
            for (int pinNo = 0; pinNo < numPins; pinNo++) {
                int numRows = propx->num_property_table_rows(pinNo);
                for (int rowNo = 0; rowNo < numRows; rowNo++) {
                    for (int columnNo = 0; columnNo < numColumns; columnNo++) {
                        propx->change_property_tablestr(pinNo, "", rowNo, columnNo);

                        GdtTableCell* pCell = propx->get_property_data(pinNo)->GetCell(rowNo, columnNo);
                        pCell->SetString("");
                        pCell->SetForeground(WHITE);
                        pCell->SetBackground(BLACK);
                    }
                }
            }

            for (Table::iterator it = table.begin(); it != table.end(); it++) {
                int pinNo = it->first;
                std::map<int, std::map<int, Cell> > & pinTable = it->second;
                //dprintf("%s : \n",( const char* ) pins[pinNo].GetName());
                for (std::map<int, std::map<int, Cell> >::iterator it = pinTable.begin(); it != pinTable.end(); it++)
                {
                    int rowNo = it->first;
                    std::map<int, Cell>& columns = it->second;
                    for (std::map<int, Cell>::iterator it = columns.begin(); it != columns.end(); it++)
                    {
                        int columnNo = it->first;
                        Cell& cell = it->second;
                        propx->change_property_tablestr(pinNo, "", rowNo, columnNo);
                        GdtTableCell* pCell = propx->get_property_data(pinNo)->GetCell(rowNo, columnNo);
                        //dprintf("%18s",cell.mText.c_str());
                        pCell->SetString(cell.mText.c_str());
                        pCell->SetForeground(cell.mForegroundColor);
                        pCell->SetBackground(cell.mBackgroundColor);
                    }
                    //dprintf("\n");
                }
            }
        }
    }
}

// from GDT changes -> apply to driver
void AWGPRISM_GDT_Instrument::ApplyProperties(const PinM& Pin)
{
    DSP_GDT_Instrument::ApplyProperties(Pin);

    IntS connectPath = GetPropertyValueIntS(GDT_PR_CONNECT_PATH, Pin);
    IntS connectMode = GetPropertyValueIntS(GDT_PR_CONNECT_MODE, Pin);
    if (PropertyHasNewValue(GDT_PR_CONNECT_PATH, Pin) || PropertyHasNewValue(GDT_PR_CONNECT_MODE, Pin)) {
        if (connectPath == DSP_DISCONNECTED) {
            DSPConnectPathS oldConnectPath = (DSP.GetConnectState(Pin, DSP_LOOPBACK) == CONNECT_ON) ? DSP_LOOPBACK : DSP_TO_DUT;
            DSP.Disconnect(Pin, oldConnectPath);
        }
        else
            DSP.Connect(Pin, (DSPConnectPathS)connectPath, (DSPConnectModeS)connectMode);
    }

    if (PropertyHasNewValue(GDT_PR_TRIGGER_START_STATE, Pin) || PropertyHasNewValue(GDT_PR_TRIGGER_START_SYNCREF, Pin)) {
        if (GetPropertyValueIntS(GDT_PR_TRIGGER_START_STATE, Pin) == (int)CONNECT_ON)
            DSP.ConnectTrigger(Pin, DSP_TRIGGER_START, GetPropertyValueStringS(GDT_PR_TRIGGER_START_SYNCREF, Pin), DSP_TRIGGER_RISING);
        else
            DSP.DisconnectTrigger(Pin, DSP_TRIGGER_START);
    }
    if (PropertyHasNewValue(GDT_PR_TRIGGER_NEXT_STATE, Pin) || PropertyHasNewValue(GDT_PR_TRIGGER_NEXT_SYNCREF, Pin)) {
        if (GetPropertyValueIntS(GDT_PR_TRIGGER_NEXT_STATE, Pin) == (int)CONNECT_ON)
            DSP.ConnectTrigger(Pin, DSP_TRIGGER_NEXT, GetPropertyValueStringS(GDT_PR_TRIGGER_NEXT_SYNCREF, Pin), DSP_TRIGGER_RISING);
        else
            DSP.DisconnectTrigger(Pin, DSP_TRIGGER_NEXT);
    }
}
