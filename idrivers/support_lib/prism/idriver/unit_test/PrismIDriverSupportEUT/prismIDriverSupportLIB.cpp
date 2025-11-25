/*************************************************************************\
* (c) Copyright 2018-2018, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/
// This unit test tests all the functionality of the PRISM idriver support functions.
// Each TEST() should leave the instrument in its default state to avoid interaction between tests.

#include <iomanip>
#include "support_lib/prism/idriver/prismSupport.h"
#include "support_lib/prism/idriver/prismGdtSupport.h"
#include "support_lib/prism/prismUnitTestDebug.h"
#include "XDB/Phoenix/derived/registers/PHX_PRISM.h"

#define PRISM_INDEXER 1
#define PRISM_WAVEFORM_TYPE 1
#define PRISM_GDT_SWITCH_SETUP 1
#define PRISM_GDT_CHANNEL_CONNECT_STATE 1
#define PRISM_DUMP_CHANNEL_RESOURCES 1

namespace {
    int getHardwareTypeForPin(const PinML& Pins)
    {
        utl_IPinML iPins = UTL_GetInternalPinML(Pins);
        utl_IPinMLIter piter = iPins.Begin();
        const utl_PinSRec &sRec = *piter;
        return sRec.GetHardwareType();
    }
}

using namespace LTXC;
using namespace PHX_PRISM;

#ifdef PRISM_INDEXER
TEST(PRISMIndexerTest)
{
    PrintTestName();

    PinML awgPinsChan1("awgChan1");
    PinML awgPinsChan2("awgChan2");
    PinML awgPinsChan3("awgChan3");
    PinML awgPinsChan4("awgChan4");
    PinML awgPinsChan5("awgChan5");
    PinML awgPinsChan6("awgChan6");
    PinML awgPinsChan7("awgChan7");
    PinML awgPinsChan8("awgChan8");
    utl_IPinML awgChan1 = UTL_GetInternalPinML(awgPinsChan1);
    utl_IPinML awgChan2 = UTL_GetInternalPinML(awgPinsChan2);
    utl_IPinML awgChan3 = UTL_GetInternalPinML(awgPinsChan3);
    utl_IPinML awgChan4 = UTL_GetInternalPinML(awgPinsChan4);
    utl_IPinML awgChan5 = UTL_GetInternalPinML(awgPinsChan5);
    utl_IPinML awgChan6 = UTL_GetInternalPinML(awgPinsChan6);
    utl_IPinML awgChan7 = UTL_GetInternalPinML(awgPinsChan7);
    utl_IPinML awgChan8 = UTL_GetInternalPinML(awgPinsChan8);

    PinML digPinsChan1("digChan1");
    PinML digPinsChan2("digChan2");
    PinML digPinsChan3("digChan3");
    PinML digPinsChan4("digChan4");
    PinML digPinsChan5("digChan5");
    PinML digPinsChan6("digChan6");
    PinML digPinsChan7("digChan7");
    PinML digPinsChan8("digChan8");
    utl_IPinML digChan1 = UTL_GetInternalPinML(digPinsChan1);
    utl_IPinML digChan2 = UTL_GetInternalPinML(digPinsChan2);
    utl_IPinML digChan3 = UTL_GetInternalPinML(digPinsChan3);
    utl_IPinML digChan4 = UTL_GetInternalPinML(digPinsChan4);
    utl_IPinML digChan5 = UTL_GetInternalPinML(digPinsChan5);
    utl_IPinML digChan6 = UTL_GetInternalPinML(digPinsChan6);
    utl_IPinML digChan7 = UTL_GetInternalPinML(digPinsChan7);
    utl_IPinML digChan8 = UTL_GetInternalPinML(digPinsChan8);

    Core::Resource PRISMrsrc("PHX_PRISM");
    PRISMIndexer *indexerChannel = new PRISMIndexer(PRISMrsrc.getInstrTypeInfo());

    if (indexerChannel != NULL) {
        int hwTypeAwg = getHardwareTypeForPin(PinM("awg1ap"));
        int hwTypeDig = getHardwareTypeForPin(PinM("dig1ap"));
        int hwTypeAwgAlt = getHardwareTypeForPin(PinM("awg1altp"));
        int hwTypeDigAlt = getHardwareTypeForPin(PinM("dig1altp"));
        int hwTypeAwgVcm = getHardwareTypeForPin(PinM("awg1vcm1"));
        int hwTypeDigVcm = getHardwareTypeForPin(PinM("dig1vcm1"));
        int hwTypeAwgVcmAlt = getHardwareTypeForPin(PinM("awg1vcm_alt"));
        int hwTypeDigVcmAlt = getHardwareTypeForPin(PinM("dig1vcm_alt"));

        indexerChannel->RegisterHwTypes(hwTypeAwg, hwTypeDig, hwTypeAwgAlt, hwTypeDigAlt, hwTypeAwgVcm, hwTypeDigVcm, hwTypeAwgVcmAlt, hwTypeDigVcmAlt);

        // AWG channels (First slot: 0-7, Second slot: 16-23, Third slot: 32-39)
        subTestHeader("Checking AWG channel instances");

        for (utl_IPinMLIter ipin = awgChan1.Begin(); !ipin.End(); ++ipin) {
            const utl_PinSRec& pin = *ipin;
            int instance = indexerChannel->GetPinInstance(pin);
            if (pin.GetSite() == 1)
                VERBOSE_CHECK (checkEqual(awgPinsChan1, 0, instance));
            else
                VERBOSE_CHECK (checkEqual(awgPinsChan1, 32, instance));
        }
        for (utl_IPinMLIter ipin = awgChan2.Begin(); !ipin.End(); ++ipin) {
            const utl_PinSRec& pin = *ipin;
            int instance = indexerChannel->GetPinInstance(pin);
            if (pin.GetSite() == 1)
                VERBOSE_CHECK (checkEqual(awgPinsChan2, 1, instance));
            else
                VERBOSE_CHECK (checkEqual(awgPinsChan2, 33, instance));
        }
        for (utl_IPinMLIter ipin = awgChan3.Begin(); !ipin.End(); ++ipin) {
            const utl_PinSRec& pin = *ipin;
            int instance = indexerChannel->GetPinInstance(pin);
            if (pin.GetSite() == 1)
                VERBOSE_CHECK (checkEqual(awgPinsChan3, 2, instance));
            else
                VERBOSE_CHECK (checkEqual(awgPinsChan3, 34, instance));
        }
        for (utl_IPinMLIter ipin = awgChan4.Begin(); !ipin.End(); ++ipin) {
            const utl_PinSRec& pin = *ipin;
            int instance = indexerChannel->GetPinInstance(pin);
            if (pin.GetSite() == 1)
                VERBOSE_CHECK (checkEqual(awgPinsChan4, 3, instance));
            else
                VERBOSE_CHECK (checkEqual(awgPinsChan4, 35, instance));
        }
        for (utl_IPinMLIter ipin = awgChan5.Begin(); !ipin.End(); ++ipin) {
            const utl_PinSRec& pin = *ipin;
            int instance = indexerChannel->GetPinInstance(pin);
            if (pin.GetSite() == 1)
                VERBOSE_CHECK (checkEqual(awgPinsChan5, 4, instance));
            else
                VERBOSE_CHECK (checkEqual(awgPinsChan5, 36, instance));
        }
        for (utl_IPinMLIter ipin = awgChan6.Begin(); !ipin.End(); ++ipin) {
            const utl_PinSRec& pin = *ipin;
            int instance = indexerChannel->GetPinInstance(pin);
            if (pin.GetSite() == 1)
                VERBOSE_CHECK (checkEqual(awgPinsChan6, 5, instance));
            else
                VERBOSE_CHECK (checkEqual(awgPinsChan6, 37, instance));
        }
        for (utl_IPinMLIter ipin = awgChan7.Begin(); !ipin.End(); ++ipin) {
            const utl_PinSRec& pin = *ipin;
            int instance = indexerChannel->GetPinInstance(pin);
            if (pin.GetSite() == 1)
                VERBOSE_CHECK (checkEqual(awgPinsChan7, 6, instance));
            else
                VERBOSE_CHECK (checkEqual(awgPinsChan7, 38, instance));
        }
        for (utl_IPinMLIter ipin = awgChan8.Begin(); !ipin.End(); ++ipin) {
            const utl_PinSRec& pin = *ipin;
            int instance = indexerChannel->GetPinInstance(pin);
            if (pin.GetSite() == 1)
                VERBOSE_CHECK (checkEqual(awgPinsChan8, 7, instance));
            else
                VERBOSE_CHECK (checkEqual(awgPinsChan8, 39, instance));
        }

        // DIG channels (First slot: 8-15, Second slot: 24-31, Third slot: 40-47)
        subTestHeader("Checking DIG channel instances");

        for (utl_IPinMLIter ipin = digChan1.Begin(); !ipin.End(); ++ipin) {
            const utl_PinSRec& pin = *ipin;
            int instance = indexerChannel->GetPinInstance(pin);
            if (pin.GetSite() == 1)
                VERBOSE_CHECK (checkEqual(digPinsChan1, 8, instance));
            else
                VERBOSE_CHECK (checkEqual(digPinsChan1, 40, instance));
        }
        for (utl_IPinMLIter ipin = digChan2.Begin(); !ipin.End(); ++ipin) {
            const utl_PinSRec& pin = *ipin;
            int instance = indexerChannel->GetPinInstance(pin);
            if (pin.GetSite() == 1)
                VERBOSE_CHECK (checkEqual(digPinsChan2, 9, instance));
            else
                VERBOSE_CHECK (checkEqual(digPinsChan2, 41, instance));
        }
        for (utl_IPinMLIter ipin = digChan3.Begin(); !ipin.End(); ++ipin) {
            const utl_PinSRec& pin = *ipin;
            int instance = indexerChannel->GetPinInstance(pin);
            if (pin.GetSite() == 1)
                VERBOSE_CHECK (checkEqual(digPinsChan3, 10, instance));
            else
                VERBOSE_CHECK (checkEqual(digPinsChan3, 42, instance));
        }
        for (utl_IPinMLIter ipin = digChan4.Begin(); !ipin.End(); ++ipin) {
            const utl_PinSRec& pin = *ipin;
            int instance = indexerChannel->GetPinInstance(pin);
            if (pin.GetSite() == 1)
                VERBOSE_CHECK (checkEqual(digPinsChan4, 11, instance));
            else
                VERBOSE_CHECK (checkEqual(digPinsChan4, 43, instance));
        }
        for (utl_IPinMLIter ipin = digChan5.Begin(); !ipin.End(); ++ipin) {
            const utl_PinSRec& pin = *ipin;
            int instance = indexerChannel->GetPinInstance(pin);
            if (pin.GetSite() == 1)
                VERBOSE_CHECK (checkEqual(digPinsChan5, 12, instance));
            else
                VERBOSE_CHECK (checkEqual(digPinsChan5, 44, instance));
        }
        for (utl_IPinMLIter ipin = digChan6.Begin(); !ipin.End(); ++ipin) {
            const utl_PinSRec& pin = *ipin;
            int instance = indexerChannel->GetPinInstance(pin);
            if (pin.GetSite() == 1)
                VERBOSE_CHECK (checkEqual(digPinsChan6, 13, instance));
            else
                VERBOSE_CHECK (checkEqual(digPinsChan6, 45, instance));
        }
        for (utl_IPinMLIter ipin = digChan7.Begin(); !ipin.End(); ++ipin) {
            const utl_PinSRec& pin = *ipin;
            int instance = indexerChannel->GetPinInstance(pin);
            if (pin.GetSite() == 1)
                VERBOSE_CHECK (checkEqual(digPinsChan7, 14, instance));
            else
                VERBOSE_CHECK (checkEqual(digPinsChan7, 46, instance));
        }
        for (utl_IPinMLIter ipin = digChan8.Begin(); !ipin.End(); ++ipin) {
            const utl_PinSRec& pin = *ipin;
            int instance = indexerChannel->GetPinInstance(pin);
            if (pin.GetSite() == 1)
                VERBOSE_CHECK (checkEqual(digPinsChan8, 15, instance));
            else
                VERBOSE_CHECK (checkEqual(digPinsChan8, 47, instance));
        }
        // Remove the dynamically allocated indexer to avoid valgrind leakage error
        delete indexerChannel; indexerChannel = NULL;
    }
}
#endif //PRISM_INDEXER


#ifdef PRISM_WAVEFORM_TYPE
TEST(PRISMWaveformType)
{
    PrintTestName();

    VERBOSE_CHECK (DSP_WAVEFORM_REAL == PrismSupport::UTL2DSPWaveformType(UTL_WAVEFORM_TYPE_ARBITRARY));
    VERBOSE_CHECK (DSP_WAVEFORM_SINEWAVE == PrismSupport::UTL2DSPWaveformType(UTL_WAVEFORM_TYPE_SINE));
    VERBOSE_CHECK (DSP_WAVEFORM_NULL_SINEWAVE == PrismSupport::UTL2DSPWaveformType(UTL_WAVEFORM_TYPE_NULL_SINE));
    VERBOSE_CHECK (DSP_WAVEFORM_RAMP == PrismSupport::UTL2DSPWaveformType(UTL_WAVEFORM_TYPE_RAMP));
    VERBOSE_CHECK (DSP_WAVEFORM_TRIANGLE == PrismSupport::UTL2DSPWaveformType(UTL_WAVEFORM_TYPE_TRIANGLE));
    VERBOSE_CHECK (DSP_WAVEFORM_REAL == PrismSupport::UTL2DSPWaveformType(UTL_WAVEFORM_TYPE_SERDES_SEND));
    VERBOSE_CHECK (DSP_WAVEFORM_REAL == PrismSupport::UTL2DSPWaveformType(UTL_WAVEFORM_TYPE_SERDES_CAPTURE));
    VERBOSE_CHECK (DSP_WAVEFORM_REAL == PrismSupport::UTL2DSPWaveformType(UTL_WAVEFORM_TYPE_SERDES_DATASET));
    VERBOSE_CHECK (DSP_WAVEFORM_REAL == PrismSupport::UTL2DSPWaveformType(UTL_WAVEFORM_TYPE_DIGITAL_SEND));
    VERBOSE_CHECK (DSP_WAVEFORM_REAL == PrismSupport::UTL2DSPWaveformType(UTL_WAVEFORM_TYPE_DIGITAL_CAPTURE));
}
#endif //PRISM_WAVEFORM_TYPE


#ifdef PRISM_GDT_SWITCH_SETUP
TEST(PRISMGdtSwitchSetup)
{
    PrintTestName();

    //   SWITCH         |   0   |  1   |  2     <-- Enums
    // -----------------|-------|------|-----
    // dspOrLoopback_P  |  DSP  |  LB  |
    // dspOrAlt_P       |  DSP  |  ALT |
    // dutResource_P    |   A   | OPEN |  B
    // dspOrLoopback_N  |  DSP  |  LB  |
    // dspOrAlt_N       |  DSP  |  ALT |
    // dutResource_N    |   A   | OPEN |  B
    // dspOrAlt_VCM     |  DSP  | OPEN | ALT
    // dutResource_VCM  |  VCM1 | VCM2 |

    struct PinsStruct {
        PinM ap;
        PinM an;
        PinM bp;
        PinM bn;
        PinM altp;
        PinM altn;
        PinM vcm1;
        PinM vcm2;
        PinM vcmalt;
        PinM awgap;
        PinM awgbp;

        PinsStruct(const PinM &ap, const PinM &an, const PinM &bp, const PinM &bn, const PinM &altp, const PinM &altn, const PinM &vcm1, const PinM &vcm2, const PinM &vcmalt, const PinM &awgap, const PinM &awgbp) :
            ap(ap), an(an), bp(bp), bn(bn), altp(altp), altn(altn), vcm1(vcm1), vcm2(vcm2), vcmalt(vcmalt), awgap(awgap), awgbp(awgbp)
        { /* Intentionally left blank */ }
    };

    PinsStruct awg1pins("awg1ap", "awg1an", "awg1bp", "awg1bn", "awg1altp", "awg1altn", "awg1vcm1", "awg1vcm2", "awg1vcm_alt", "awg1ap", "awg1bp");
    PinsStruct awg2pins("awg2ap", "awg2an", "awg2bp", "awg2bn", "awg2altp", "awg2altn", "awg2vcm1", "awg2vcm2", "awg2vcm_alt", "awg2ap", "awg2bp");
    PinsStruct awg3pins("awg3ap", "awg3an", "awg3bp", "awg3bn", "awg3altp", "awg3altn", "awg3vcm1", "awg3vcm2", "awg3vcm_alt", "awg3ap", "awg3bp");
    PinsStruct awg4pins("awg4ap", "awg4an", "awg4bp", "awg4bn", "awg4altp", "awg4altn", "awg4vcm1", "awg4vcm2", "awg4vcm_alt", "awg4ap", "awg4bp");
    PinsStruct awg5pins("awg5ap", "awg5an", "awg5bp", "awg5bn", "awg5altp", "awg5altn", "awg5vcm1", "awg5vcm2", "awg5vcm_alt", "awg5ap", "awg5bp");
    PinsStruct awg6pins("awg6ap", "awg6an", "awg6bp", "awg6bn", "awg6altp", "awg6altn", "awg6vcm1", "awg6vcm2", "awg6vcm_alt", "awg6ap", "awg6bp");
    PinsStruct awg7pins("awg7ap", "awg7an", "awg7bp", "awg7bn", "awg7altp", "awg7altn", "awg7vcm1", "awg7vcm2", "awg7vcm_alt", "awg7ap", "awg7bp");
    PinsStruct awg8pins("awg8ap", "awg8an", "awg8bp", "awg8bn", "awg8altp", "awg8altn", "awg8vcm1", "awg8vcm2", "awg8vcm_alt", "awg8ap", "awg8bp");
    PinsStruct dig1pins("dig1ap", "dig1an", "dig1bp", "dig1bn", "dig1altp", "dig1altn", "dig1vcm1", "dig1vcm2", "dig1vcm_alt", "awg1ap", "awg1bp");
    PinsStruct dig2pins("dig2ap", "dig2an", "dig2bp", "dig2bn", "dig2altp", "dig2altn", "dig2vcm1", "dig2vcm2", "dig2vcm_alt", "awg2ap", "awg2bp");
    PinsStruct dig3pins("dig3ap", "dig3an", "dig3bp", "dig3bn", "dig3altp", "dig3altn", "dig3vcm1", "dig3vcm2", "dig3vcm_alt", "awg3ap", "awg3bp");
    PinsStruct dig4pins("dig4ap", "dig4an", "dig4bp", "dig4bn", "dig4altp", "dig4altn", "dig4vcm1", "dig4vcm2", "dig4vcm_alt", "awg4ap", "awg4bp");
    PinsStruct dig5pins("dig5ap", "dig5an", "dig5bp", "dig5bn", "dig5altp", "dig5altn", "dig5vcm1", "dig5vcm2", "dig5vcm_alt", "awg5ap", "awg5bp");
    PinsStruct dig6pins("dig6ap", "dig6an", "dig6bp", "dig6bn", "dig6altp", "dig6altn", "dig6vcm1", "dig6vcm2", "dig6vcm_alt", "awg6ap", "awg6bp");
    PinsStruct dig7pins("dig7ap", "dig7an", "dig7bp", "dig7bn", "dig7altp", "dig7altn", "dig7vcm1", "dig7vcm2", "dig7vcm_alt", "awg7ap", "awg7bp");
    PinsStruct dig8pins("dig8ap", "dig8an", "dig8bp", "dig8bn", "dig8altp", "dig8altn", "dig8vcm1", "dig8vcm2", "dig8vcm_alt", "awg8ap", "awg8bp");

    std::vector<PinsStruct> allChannelPins = {awg1pins, awg2pins, awg3pins, awg4pins, awg5pins, awg6pins, awg7pins, awg8pins, dig1pins, dig2pins, dig3pins, dig4pins, dig5pins, dig6pins, dig7pins, dig8pins};
    PrismGdtSupport *gdtSupport = PrismGdtSupport::getInstance();
    bool simMode(true);

    for (unsigned ii(0); ii < allChannelPins.size(); ++ii) {
        PinsStruct chPins = allChannelPins[ii];
        utl_IPinML internalPins = UTL_GetInternalPinML(chPins.ap);
        utl_IPinMLIter iter = internalPins.Begin();
        const utl_PinSRec &pinSRec = *iter;
        StringS chConState;

        simMode = true;

        // Connect BP to ALTP, AN to ALTN, VCM1 to VCM_ALT
        VERBOSE(MATRIX.Connect(chPins.bp+chPins.an, chPins.altp+chPins.altn, false));
        VERBOSE(DSP.SetOffsetMode(chPins.ap, DSP_OFFSET_GROUND));
        VERBOSE(MATRIX.Connect(chPins.vcm1, chPins.vcmalt, false));
        SwitchSetup switches = gdtSupport->GetConnectionSwitchSetup(pinSRec, simMode);
        VERBOSE_CHECK(checkEqual(chPins.ap, 0, switches.dspOrLoopback_P)); // dsp
        VERBOSE_CHECK(checkEqual(chPins.ap, 1, switches.dspOrAlt_P));      // alt
        VERBOSE_CHECK(checkEqual(chPins.ap, 2, switches.dutResource_P));   // B
        VERBOSE_CHECK(checkEqual(chPins.ap, 0, switches.dspOrLoopback_N)); // dsp
        VERBOSE_CHECK(checkEqual(chPins.ap, 1, switches.dspOrAlt_N));      // alt
        VERBOSE_CHECK(checkEqual(chPins.ap, 0, switches.dutResource_N));   // A
        VERBOSE_CHECK(checkEqual(chPins.ap, 2, switches.dspOrAlt_VCM));    // alt
        VERBOSE_CHECK(checkEqual(chPins.ap, 0, switches.dutResource_VCM)); // vcm1
        chConState = gdtSupport->GetChannelConnectionState(pinSRec, simMode);
        VERBOSE_CHECK(checkEqual("Alternate Single-Ended BP,AN", chConState)); // Alt SE BP,AN

        // Disconnect P-side, see that the N-side and VCM are unchanged
        VERBOSE(MATRIX.Disconnect(chPins.altp));
        switches = gdtSupport->GetConnectionSwitchSetup(pinSRec, simMode);
        VERBOSE_CHECK(checkEqual(chPins.ap, 0, switches.dspOrLoopback_P)); // dsp
        VERBOSE_CHECK(checkEqual(chPins.ap, 0, switches.dspOrAlt_P));      // dsp
        VERBOSE_CHECK(checkEqual(chPins.ap, 1, switches.dutResource_P));   // open
        VERBOSE_CHECK(checkEqual(chPins.ap, 0, switches.dspOrLoopback_N)); // dsp
        VERBOSE_CHECK(checkEqual(chPins.ap, 1, switches.dspOrAlt_N));      // alt
        VERBOSE_CHECK(checkEqual(chPins.ap, 0, switches.dutResource_N));   // A
        VERBOSE_CHECK(checkEqual(chPins.ap, 2, switches.dspOrAlt_VCM));    // alt
        VERBOSE_CHECK(checkEqual(chPins.ap, 0, switches.dutResource_VCM)); // vcm1
        chConState = gdtSupport->GetChannelConnectionState(pinSRec, simMode);
        VERBOSE_CHECK(checkEqual("Alternate Single-Ended AN", chConState)); // Alt SE AN

        // Connect VCM2 and see that only the VCM DUT switch has changed
        VERBOSE(MATRIX.Connect(chPins.vcm2));
        switches = gdtSupport->GetConnectionSwitchSetup(pinSRec, simMode);
        VERBOSE_CHECK(checkEqual(chPins.ap, 0, switches.dspOrLoopback_P)); // dsp
        VERBOSE_CHECK(checkEqual(chPins.ap, 0, switches.dspOrAlt_P));      // dsp
        VERBOSE_CHECK(checkEqual(chPins.ap, 1, switches.dutResource_P));   // open
        VERBOSE_CHECK(checkEqual(chPins.ap, 0, switches.dspOrLoopback_N)); // dsp
        VERBOSE_CHECK(checkEqual(chPins.ap, 1, switches.dspOrAlt_N));      // alt
        VERBOSE_CHECK(checkEqual(chPins.ap, 0, switches.dutResource_N));   // A
        VERBOSE_CHECK(checkEqual(chPins.ap, 2, switches.dspOrAlt_VCM));    // alt
        VERBOSE_CHECK(checkEqual(chPins.ap, 1, switches.dutResource_VCM)); // vcm2
        chConState = gdtSupport->GetChannelConnectionState(pinSRec, simMode);
        VERBOSE_CHECK(checkEqual("Alternate Single-Ended AN", chConState)); // Alt SE AN

        // Set offset mode to DUT, see the VCM switch change from ALT to DUT
        VERBOSE(DSP.SetOffsetMode(chPins.ap, DSP_OFFSET_DUT));
        switches = gdtSupport->GetConnectionSwitchSetup(pinSRec, simMode);
        VERBOSE_CHECK(checkEqual(chPins.ap, 0, switches.dspOrLoopback_P)); // dsp
        VERBOSE_CHECK(checkEqual(chPins.ap, 0, switches.dspOrAlt_P));      // dsp
        VERBOSE_CHECK(checkEqual(chPins.ap, 1, switches.dutResource_P));   // open
        VERBOSE_CHECK(checkEqual(chPins.ap, 0, switches.dspOrLoopback_N)); // dsp
        VERBOSE_CHECK(checkEqual(chPins.ap, 1, switches.dspOrAlt_N));      // alt
        VERBOSE_CHECK(checkEqual(chPins.ap, 0, switches.dutResource_N));   // A
        VERBOSE_CHECK(checkEqual(chPins.ap, 0, switches.dspOrAlt_VCM));    // dsp
        VERBOSE_CHECK(checkEqual(chPins.ap, 1, switches.dutResource_VCM)); // vcm2
        chConState = gdtSupport->GetChannelConnectionState(pinSRec, simMode);
        VERBOSE_CHECK(checkEqual("Alternate Single-Ended AN", chConState)); // Alt SE AN

        // Connect the P-side back to an ALT connection (N and VCM are unchanged)
        VERBOSE(MATRIX.Connect(chPins.ap, chPins.altp, false));
        switches = gdtSupport->GetConnectionSwitchSetup(pinSRec, simMode);
        VERBOSE_CHECK(checkEqual(chPins.ap, 0, switches.dspOrLoopback_P)); // dsp
        VERBOSE_CHECK(checkEqual(chPins.ap, 1, switches.dspOrAlt_P));      // alt
        VERBOSE_CHECK(checkEqual(chPins.ap, 0, switches.dutResource_P));   // A
        VERBOSE_CHECK(checkEqual(chPins.ap, 0, switches.dspOrLoopback_N)); // dsp
        VERBOSE_CHECK(checkEqual(chPins.ap, 1, switches.dspOrAlt_N));      // alt
        VERBOSE_CHECK(checkEqual(chPins.ap, 0, switches.dutResource_N));   // A
        VERBOSE_CHECK(checkEqual(chPins.ap, 0, switches.dspOrAlt_VCM));    // dsp
        VERBOSE_CHECK(checkEqual(chPins.ap, 1, switches.dutResource_VCM)); // vcm2
        chConState = gdtSupport->GetChannelConnectionState(pinSRec, simMode);
        VERBOSE_CHECK(checkEqual("Alternate Single-Ended AP,AN", chConState)); // Alt SE AP,AN

        // Connect DSP and see that the whole channel has changed to DSP mode
        VERBOSE(DSP.Connect(chPins.ap, DSP_TO_DUT, DSP_MODE_SE));
        switches = gdtSupport->GetConnectionSwitchSetup(pinSRec, simMode);
        VERBOSE_CHECK(checkEqual(chPins.ap, 0, switches.dspOrLoopback_P)); // dsp
        VERBOSE_CHECK(checkEqual(chPins.ap, 0, switches.dspOrAlt_P));      // dsp
        VERBOSE_CHECK(checkEqual(chPins.ap, 0, switches.dutResource_P));   // A
        VERBOSE_CHECK(checkEqual(chPins.ap, 0, switches.dspOrLoopback_N)); // dsp
        VERBOSE_CHECK(checkEqual(chPins.ap, 0, switches.dspOrAlt_N));      // dsp
        VERBOSE_CHECK(checkEqual(chPins.ap, 1, switches.dutResource_N));   // open
        VERBOSE_CHECK(checkEqual(chPins.ap, 0, switches.dspOrAlt_VCM));    // dsp
        VERBOSE_CHECK(checkEqual(chPins.ap, 1, switches.dutResource_VCM)); // vcm2
        chConState = gdtSupport->GetChannelConnectionState(pinSRec, simMode);
        VERBOSE_CHECK(checkEqual("DSP Single-Ended AP", chConState)); // DSP SE AP

        // Connect DSP in differential mode
        VERBOSE(DSP.Connect(chPins.bn, DSP_TO_DUT, DSP_MODE_DIFF));
        switches = gdtSupport->GetConnectionSwitchSetup(pinSRec, simMode);
        VERBOSE_CHECK(checkEqual(chPins.ap, 0, switches.dspOrLoopback_P)); // dsp
        VERBOSE_CHECK(checkEqual(chPins.ap, 0, switches.dspOrAlt_P));      // dsp
        VERBOSE_CHECK(checkEqual(chPins.ap, 2, switches.dutResource_P));   // B
        VERBOSE_CHECK(checkEqual(chPins.ap, 0, switches.dspOrLoopback_N)); // dsp
        VERBOSE_CHECK(checkEqual(chPins.ap, 0, switches.dspOrAlt_N));      // dsp
        VERBOSE_CHECK(checkEqual(chPins.ap, 2, switches.dutResource_N));   // B
        VERBOSE_CHECK(checkEqual(chPins.ap, 0, switches.dspOrAlt_VCM));    // dsp
        VERBOSE_CHECK(checkEqual(chPins.ap, 1, switches.dutResource_VCM)); // vcm2
        chConState = gdtSupport->GetChannelConnectionState(pinSRec, simMode);
        VERBOSE_CHECK(checkEqual("DSP Differential B", chConState)); // DSP DIFF B

        // Connect DSP in loopback single-ended mode
        VERBOSE(DSP.Connect(chPins.awgap, DSP_LOOPBACK, DSP_MODE_SE));
        VERBOSE(DSP.Connect(chPins.ap, DSP_LOOPBACK, DSP_MODE_SE));
        switches = gdtSupport->GetConnectionSwitchSetup(pinSRec, simMode);
        VERBOSE_CHECK(checkEqual(chPins.ap, 1, switches.dspOrLoopback_P)); // lb
        VERBOSE_CHECK(checkEqual(chPins.ap, 0, switches.dspOrAlt_P));      // dsp
        VERBOSE_CHECK(checkEqual(chPins.ap, 1, switches.dutResource_P));   // open
        VERBOSE_CHECK(checkEqual(chPins.ap, 0, switches.dspOrLoopback_N)); // dsp
        VERBOSE_CHECK(checkEqual(chPins.ap, 0, switches.dspOrAlt_N));      // dsp
        VERBOSE_CHECK(checkEqual(chPins.ap, 1, switches.dutResource_N));   // open
        VERBOSE_CHECK(checkEqual(chPins.ap, 0, switches.dspOrAlt_VCM));    // dsp
        VERBOSE_CHECK(checkEqual(chPins.ap, 1, switches.dutResource_VCM)); // vcm2
        chConState = gdtSupport->GetChannelConnectionState(pinSRec, simMode);
        VERBOSE_CHECK(checkEqual("Loopback Single-Ended P", chConState)); // LB SE P

        // Connect DSP in loopback differential mode
        VERBOSE(DSP.Disconnect(chPins.ap, DSP_LOOPBACK)); // for dig pins, need to disconnect first
        VERBOSE(DSP.Connect(chPins.awgbp, DSP_LOOPBACK, DSP_MODE_DIFF));
        VERBOSE(DSP.Connect(chPins.bp, DSP_LOOPBACK, DSP_MODE_DIFF));
        switches = gdtSupport->GetConnectionSwitchSetup(pinSRec, simMode);
        VERBOSE_CHECK(checkEqual(chPins.ap, 1, switches.dspOrLoopback_P)); // lb
        VERBOSE_CHECK(checkEqual(chPins.ap, 0, switches.dspOrAlt_P));      // dsp
        VERBOSE_CHECK(checkEqual(chPins.ap, 1, switches.dutResource_P));   // open
        VERBOSE_CHECK(checkEqual(chPins.ap, 1, switches.dspOrLoopback_N)); // lb
        VERBOSE_CHECK(checkEqual(chPins.ap, 0, switches.dspOrAlt_N));      // dsp
        VERBOSE_CHECK(checkEqual(chPins.ap, 1, switches.dutResource_N));   // open
        VERBOSE_CHECK(checkEqual(chPins.ap, 0, switches.dspOrAlt_VCM));    // dsp
        VERBOSE_CHECK(checkEqual(chPins.ap, 1, switches.dutResource_VCM)); // vcm2
        chConState = gdtSupport->GetChannelConnectionState(pinSRec, simMode);
        VERBOSE_CHECK(checkEqual("Loopback Differential", chConState)); // LB DIFF

        // Disconnect DSP Loopback and set offset mode to internal
        VERBOSE(DSP.Disconnect(chPins.bp, DSP_LOOPBACK));
        VERBOSE(DSP.SetOffsetMode(chPins.bp, DSP_OFFSET_INTERNAL));
        switches = gdtSupport->GetConnectionSwitchSetup(pinSRec, simMode);
        VERBOSE_CHECK(checkEqual(chPins.ap, 0, switches.dspOrLoopback_P)); // dsp
        VERBOSE_CHECK(checkEqual(chPins.ap, 0, switches.dspOrAlt_P));      // dsp
        VERBOSE_CHECK(checkEqual(chPins.ap, 1, switches.dutResource_P));   // open
        VERBOSE_CHECK(checkEqual(chPins.ap, 0, switches.dspOrLoopback_N)); // dsp
        VERBOSE_CHECK(checkEqual(chPins.ap, 0, switches.dspOrAlt_N));      // dsp
        VERBOSE_CHECK(checkEqual(chPins.ap, 1, switches.dutResource_N));   // open
        VERBOSE_CHECK(checkEqual(chPins.ap, 1, switches.dspOrAlt_VCM));    // open
        VERBOSE_CHECK(checkEqual(chPins.ap, 1, switches.dutResource_VCM)); // vcm2
        chConState = gdtSupport->GetChannelConnectionState(pinSRec, simMode);
        VERBOSE_CHECK(checkEqual("Disconnect", chConState)); // no connect

        // ---------------------------------------------------------------------------------------------
        // Now manipulate the switches through DBG_DUT_CONNECT_1 and verify the switch setup still works

        simMode = false;
        using namespace LTXC::PHX_PRISM::SEG1::PRISM; // for DBG_DUT_CONNECT_1 register
        Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::Register &reg(hwc.getRegister());
        reg.setResource(pinSRec.GetTesterBusResourceItem());

        // Loopback or DSP switch - P side
        reg.write(DBG_DUT_CONNECT_1, (DBG_DUT_CONNECT_1_LOOP_P_WE | DBG_DUT_CONNECT_1_LOOP_P));
        switches = gdtSupport->GetConnectionSwitchSetup(pinSRec, simMode);
        VERBOSE_CHECK(checkEqual(chPins.ap, 1, switches.dspOrLoopback_P)); // loopback
        reg.write(DBG_DUT_CONNECT_1, (DBG_DUT_CONNECT_1_LOOP_P_WE | ((0x0 << DBG_DUT_CONNECT_1_LOOP_P_OFFSET) & DBG_DUT_CONNECT_1_LOOP_P)));
        switches = gdtSupport->GetConnectionSwitchSetup(pinSRec, simMode);
        VERBOSE_CHECK(checkEqual(chPins.ap, 0, switches.dspOrLoopback_P)); // dsp

        // Loopback or DSP switch - N side
        reg.write(DBG_DUT_CONNECT_1, (DBG_DUT_CONNECT_1_LOOP_N_WE | DBG_DUT_CONNECT_1_LOOP_N));
        switches = gdtSupport->GetConnectionSwitchSetup(pinSRec, simMode);
        VERBOSE_CHECK(checkEqual(chPins.ap, 1, switches.dspOrLoopback_N)); // loopback
        reg.write(DBG_DUT_CONNECT_1, (DBG_DUT_CONNECT_1_LOOP_N_WE | ((0x0 << DBG_DUT_CONNECT_1_LOOP_N_OFFSET) & DBG_DUT_CONNECT_1_LOOP_N)));
        switches = gdtSupport->GetConnectionSwitchSetup(pinSRec, simMode);
        VERBOSE_CHECK(checkEqual(chPins.ap, 0, switches.dspOrLoopback_N)); // dsp

        // DSP or ALT switch - P side
        reg.write(DBG_DUT_CONNECT_1, (DBG_DUT_CONNECT_1_DUT_ALT_P_WE | DBG_DUT_CONNECT_1_DUT_ALT_P));
        switches = gdtSupport->GetConnectionSwitchSetup(pinSRec, simMode);
        VERBOSE_CHECK(checkEqual(chPins.ap, 1, switches.dspOrAlt_P)); // alt
        reg.write(DBG_DUT_CONNECT_1, (DBG_DUT_CONNECT_1_DUT_ALT_P_WE | ((0x0 << DBG_DUT_CONNECT_1_DUT_ALT_P_OFFSET) & DBG_DUT_CONNECT_1_DUT_ALT_P)));
        switches = gdtSupport->GetConnectionSwitchSetup(pinSRec, simMode);
        VERBOSE_CHECK(checkEqual(chPins.ap, 0, switches.dspOrAlt_P)); // dsp

        // DSP or ALT switch - N side
        reg.write(DBG_DUT_CONNECT_1, (DBG_DUT_CONNECT_1_DUT_ALT_N_WE | DBG_DUT_CONNECT_1_DUT_ALT_N));
        switches = gdtSupport->GetConnectionSwitchSetup(pinSRec, simMode);
        VERBOSE_CHECK(checkEqual(chPins.ap, 1, switches.dspOrAlt_N)); // alt
        reg.write(DBG_DUT_CONNECT_1, (DBG_DUT_CONNECT_1_DUT_ALT_N_WE | ((0x0 << DBG_DUT_CONNECT_1_DUT_ALT_N_OFFSET) & DBG_DUT_CONNECT_1_DUT_ALT_N)));
        switches = gdtSupport->GetConnectionSwitchSetup(pinSRec, simMode);
        VERBOSE_CHECK(checkEqual(chPins.ap, 0, switches.dspOrAlt_N)); // dsp

        // DUT resource (A or B) switch - P side
        reg.write(DBG_DUT_CONNECT_1, (DBG_DUT_CONNECT_1_DUT_AP_WE | DBG_DUT_CONNECT_1_DUT_AP));
        switches = gdtSupport->GetConnectionSwitchSetup(pinSRec, simMode);
        VERBOSE_CHECK(checkEqual(chPins.ap, 0, switches.dutResource_P)); // A
        reg.write(DBG_DUT_CONNECT_1, (DBG_DUT_CONNECT_1_DUT_AP_WE | ((0x0 << DBG_DUT_CONNECT_1_DUT_AP_OFFSET) & DBG_DUT_CONNECT_1_DUT_AP)));
        reg.write(DBG_DUT_CONNECT_1, (DBG_DUT_CONNECT_1_DUT_BP_WE | DBG_DUT_CONNECT_1_DUT_BP));
        switches = gdtSupport->GetConnectionSwitchSetup(pinSRec, simMode);
        VERBOSE_CHECK(checkEqual(chPins.ap, 2, switches.dutResource_P)); // B
        reg.write(DBG_DUT_CONNECT_1, (DBG_DUT_CONNECT_1_DUT_BP_WE | ((0x0 << DBG_DUT_CONNECT_1_DUT_BP_OFFSET) & DBG_DUT_CONNECT_1_DUT_BP)));
        switches = gdtSupport->GetConnectionSwitchSetup(pinSRec, simMode);
        VERBOSE_CHECK(checkEqual(chPins.ap, 1, switches.dutResource_P)); // Open

        // DUT resource (A or B) switch - N side
        reg.write(DBG_DUT_CONNECT_1, (DBG_DUT_CONNECT_1_DUT_AN_WE | DBG_DUT_CONNECT_1_DUT_AN));
        switches = gdtSupport->GetConnectionSwitchSetup(pinSRec, simMode);
        VERBOSE_CHECK(checkEqual(chPins.ap, 0, switches.dutResource_N)); // A
        reg.write(DBG_DUT_CONNECT_1, (DBG_DUT_CONNECT_1_DUT_AN_WE | ((0x0 << DBG_DUT_CONNECT_1_DUT_AN_OFFSET) & DBG_DUT_CONNECT_1_DUT_AN)));
        reg.write(DBG_DUT_CONNECT_1, (DBG_DUT_CONNECT_1_DUT_BN_WE | DBG_DUT_CONNECT_1_DUT_BN));
        switches = gdtSupport->GetConnectionSwitchSetup(pinSRec, simMode);
        VERBOSE_CHECK(checkEqual(chPins.ap, 2, switches.dutResource_N)); // B
        reg.write(DBG_DUT_CONNECT_1, (DBG_DUT_CONNECT_1_DUT_BN_WE | ((0x0 << DBG_DUT_CONNECT_1_DUT_BN_OFFSET) & DBG_DUT_CONNECT_1_DUT_BN)));
        switches = gdtSupport->GetConnectionSwitchSetup(pinSRec, simMode);
        VERBOSE_CHECK(checkEqual(chPins.ap, 1, switches.dutResource_N)); // Open

        // DSP or ALT switch - VCM
        reg.write(DBG_DUT_CONNECT_1, (DBG_DUT_CONNECT_1_DUT_VCM_ALT_WE | DBG_DUT_CONNECT_1_DUT_VCM_ALT));
        reg.write(DBG_DUT_CONNECT_1, (DBG_DUT_CONNECT_1_MB_VCM_WE | ((0x0 << DBG_DUT_CONNECT_1_MB_VCM_OFFSET) & DBG_DUT_CONNECT_1_MB_VCM)));
        switches = gdtSupport->GetConnectionSwitchSetup(pinSRec, simMode);
        VERBOSE_CHECK(checkEqual(chPins.ap, 2, switches.dspOrAlt_VCM)); // alt
        reg.write(DBG_DUT_CONNECT_1, (DBG_DUT_CONNECT_1_DUT_VCM_ALT_WE | ((0x0 << DBG_DUT_CONNECT_1_DUT_VCM_ALT_OFFSET) & DBG_DUT_CONNECT_1_DUT_VCM_ALT)));
        reg.write(DBG_DUT_CONNECT_1, (DBG_DUT_CONNECT_1_MB_VCM_WE | DBG_DUT_CONNECT_1_MB_VCM));
        switches = gdtSupport->GetConnectionSwitchSetup(pinSRec, simMode);
        VERBOSE_CHECK(checkEqual(chPins.ap, 0, switches.dspOrAlt_VCM)); // dsp
        reg.write(DBG_DUT_CONNECT_1, (DBG_DUT_CONNECT_1_MB_VCM_WE | ((0x0 << DBG_DUT_CONNECT_1_MB_VCM_OFFSET) & DBG_DUT_CONNECT_1_MB_VCM)));
        switches = gdtSupport->GetConnectionSwitchSetup(pinSRec, simMode);
        VERBOSE_CHECK(checkEqual(chPins.ap, 1, switches.dspOrAlt_VCM)); // open

        // DUT resource (VCM1/VCM2) switch
        reg.write(DBG_DUT_CONNECT_1, (DBG_DUT_CONNECT_1_DUT_VCM_1_WE | ((0x0 << DBG_DUT_CONNECT_1_DUT_VCM_1_OFFSET) & DBG_DUT_CONNECT_1_DUT_VCM_1)));
        reg.write(DBG_DUT_CONNECT_1, (DBG_DUT_CONNECT_1_DUT_VCM_2_WE | DBG_DUT_CONNECT_1_DUT_VCM_2));
        switches = gdtSupport->GetConnectionSwitchSetup(pinSRec, simMode);
        VERBOSE_CHECK(checkEqual(chPins.ap, 1, switches.dutResource_VCM)); // vcm2
        reg.write(DBG_DUT_CONNECT_1, (DBG_DUT_CONNECT_1_DUT_VCM_2_WE | ((0x0 << DBG_DUT_CONNECT_1_DUT_VCM_2_OFFSET) & DBG_DUT_CONNECT_1_DUT_VCM_2)));
        reg.write(DBG_DUT_CONNECT_1, (DBG_DUT_CONNECT_1_DUT_VCM_1_WE | DBG_DUT_CONNECT_1_DUT_VCM_1));
        switches = gdtSupport->GetConnectionSwitchSetup(pinSRec, simMode);
        VERBOSE_CHECK(checkEqual(chPins.ap, 0, switches.dutResource_VCM)); // vcm1
    }
}
#endif //PRISM_GDT_SWITCH_SETUP

#ifdef PRISM_GDT_CHANNEL_CONNECT_STATE
TEST(PRISMGdtChannelConnectState)
{
    PrintTestName();
    PinM awg1ap("awg1ap");
    PinM awg2an("awg2an");
    PinM awg3bp("awg3bp");
    PinM awg4bn("awg4bn");
    PinM awg5ap("awg5ap");
    PinM awg6an("awg6an");
    PinM awg7bp("awg7bp");
    PinM awg8bn("awg8bn");
    const PinML pins(awg1ap+awg2an+awg3bp+awg4bn+awg5ap+awg6an+awg7bp+awg8bn);
    utl_IPinML iPins = UTL_GetInternalPinML(pins);
    PrismGdtSupport *gdtSupport = PrismGdtSupport::getInstance();
    StringS chConState;
    using namespace LTXC::PHX_PRISM::SEG1::PRISM; // for DBG_DUT_CONNECT_1 register

    for (utl_IPinMLIter ipin = iPins.Begin(); !ipin.End(); ++ipin) {
        const utl_PinSRec& pinSRec = *ipin;
        Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::Register &reg(hwc.getRegister());
        reg.setResource(pinSRec.GetTesterBusResourceItem());

        // Disconnected (clear all relays except MB_P and MB_N)
        reg.write(DBG_DUT_CONNECT_1, DBG_DUT_CONNECT_1_DUT_VCM_ALT_WE | DBG_DUT_CONNECT_1_MB_VCM_WE | DBG_DUT_CONNECT_1_VCM_DAC_WE | DBG_DUT_CONNECT_1_DUT_VCM_2_WE | DBG_DUT_CONNECT_1_DUT_VCM_1_WE |
                                     DBG_DUT_CONNECT_1_DUT_ALT_N_WE | DBG_DUT_CONNECT_1_LOOP_N_WE | DBG_DUT_CONNECT_1_MB_N_WE | DBG_DUT_CONNECT_1_MB_N | DBG_DUT_CONNECT_1_DUT_BN_WE | DBG_DUT_CONNECT_1_DUT_AN_WE |
                                     DBG_DUT_CONNECT_1_DUT_ALT_P_WE | DBG_DUT_CONNECT_1_LOOP_P_WE | DBG_DUT_CONNECT_1_MB_P_WE | DBG_DUT_CONNECT_1_MB_P | DBG_DUT_CONNECT_1_DUT_BP_WE | DBG_DUT_CONNECT_1_DUT_AP_WE);
        chConState = gdtSupport->GetChannelConnectionState(pinSRec, false);
        VERBOSE_CHECK(checkEqual("Disconnect", chConState));

        // DSP SE AP
        reg.write(DBG_DUT_CONNECT_1, (DBG_DUT_CONNECT_1_MB_P_WE | DBG_DUT_CONNECT_1_MB_P | DBG_DUT_CONNECT_1_MB_N_WE | DBG_DUT_CONNECT_1_MB_N | DBG_DUT_CONNECT_1_DUT_AP_WE | DBG_DUT_CONNECT_1_DUT_AP));
        chConState = gdtSupport->GetChannelConnectionState(pinSRec, false);
        VERBOSE_CHECK(checkEqual("DSP Single-Ended AP", chConState));
        // clear all relays
        reg.write(DBG_DUT_CONNECT_1, DBG_DUT_CONNECT_1_DUT_ALT_N_WE | DBG_DUT_CONNECT_1_LOOP_N_WE | DBG_DUT_CONNECT_1_MB_N_WE | DBG_DUT_CONNECT_1_DUT_BN_WE | DBG_DUT_CONNECT_1_DUT_AN_WE |
                                     DBG_DUT_CONNECT_1_DUT_ALT_P_WE | DBG_DUT_CONNECT_1_LOOP_P_WE | DBG_DUT_CONNECT_1_MB_P_WE | DBG_DUT_CONNECT_1_DUT_BP_WE | DBG_DUT_CONNECT_1_DUT_AP_WE);

        // DSP SE AN
        reg.write(DBG_DUT_CONNECT_1, (DBG_DUT_CONNECT_1_MB_P_WE | DBG_DUT_CONNECT_1_MB_P | DBG_DUT_CONNECT_1_MB_N_WE | DBG_DUT_CONNECT_1_MB_N | DBG_DUT_CONNECT_1_DUT_AN_WE | DBG_DUT_CONNECT_1_DUT_AN));
        chConState = gdtSupport->GetChannelConnectionState(pinSRec, false);
        VERBOSE_CHECK(checkEqual("DSP Single-Ended AN", chConState));
        // clear all relays
        reg.write(DBG_DUT_CONNECT_1, DBG_DUT_CONNECT_1_DUT_ALT_N_WE | DBG_DUT_CONNECT_1_LOOP_N_WE | DBG_DUT_CONNECT_1_MB_N_WE | DBG_DUT_CONNECT_1_DUT_BN_WE | DBG_DUT_CONNECT_1_DUT_AN_WE |
                                     DBG_DUT_CONNECT_1_DUT_ALT_P_WE | DBG_DUT_CONNECT_1_LOOP_P_WE | DBG_DUT_CONNECT_1_MB_P_WE | DBG_DUT_CONNECT_1_DUT_BP_WE | DBG_DUT_CONNECT_1_DUT_AP_WE);

        // DSP SE BP
        reg.write(DBG_DUT_CONNECT_1, (DBG_DUT_CONNECT_1_MB_P_WE | DBG_DUT_CONNECT_1_MB_P | DBG_DUT_CONNECT_1_MB_N_WE | DBG_DUT_CONNECT_1_MB_N | DBG_DUT_CONNECT_1_DUT_BP_WE | DBG_DUT_CONNECT_1_DUT_BP));
        chConState = gdtSupport->GetChannelConnectionState(pinSRec, false);
        VERBOSE_CHECK(checkEqual("DSP Single-Ended BP", chConState));
        // clear all relays
        reg.write(DBG_DUT_CONNECT_1, DBG_DUT_CONNECT_1_DUT_ALT_N_WE | DBG_DUT_CONNECT_1_LOOP_N_WE | DBG_DUT_CONNECT_1_MB_N_WE | DBG_DUT_CONNECT_1_DUT_BN_WE | DBG_DUT_CONNECT_1_DUT_AN_WE |
                                     DBG_DUT_CONNECT_1_DUT_ALT_P_WE | DBG_DUT_CONNECT_1_LOOP_P_WE | DBG_DUT_CONNECT_1_MB_P_WE | DBG_DUT_CONNECT_1_DUT_BP_WE | DBG_DUT_CONNECT_1_DUT_AP_WE);

        // DSP SE BN
        reg.write(DBG_DUT_CONNECT_1, (DBG_DUT_CONNECT_1_MB_P_WE | DBG_DUT_CONNECT_1_MB_P | DBG_DUT_CONNECT_1_MB_N_WE | DBG_DUT_CONNECT_1_MB_N | DBG_DUT_CONNECT_1_DUT_BN_WE | DBG_DUT_CONNECT_1_DUT_BN));
        chConState = gdtSupport->GetChannelConnectionState(pinSRec, false);
        VERBOSE_CHECK(checkEqual("DSP Single-Ended BN", chConState));
        // clear all relays
        reg.write(DBG_DUT_CONNECT_1, DBG_DUT_CONNECT_1_DUT_ALT_N_WE | DBG_DUT_CONNECT_1_LOOP_N_WE | DBG_DUT_CONNECT_1_MB_N_WE | DBG_DUT_CONNECT_1_DUT_BN_WE | DBG_DUT_CONNECT_1_DUT_AN_WE |
                                     DBG_DUT_CONNECT_1_DUT_ALT_P_WE | DBG_DUT_CONNECT_1_LOOP_P_WE | DBG_DUT_CONNECT_1_MB_P_WE | DBG_DUT_CONNECT_1_DUT_BP_WE | DBG_DUT_CONNECT_1_DUT_AP_WE);

        // DSP A DIFF
        reg.write(DBG_DUT_CONNECT_1, (DBG_DUT_CONNECT_1_MB_P_WE | DBG_DUT_CONNECT_1_MB_P | DBG_DUT_CONNECT_1_DUT_AP_WE | DBG_DUT_CONNECT_1_DUT_AP | DBG_DUT_CONNECT_1_MB_N_WE | DBG_DUT_CONNECT_1_MB_N | DBG_DUT_CONNECT_1_DUT_AN_WE | DBG_DUT_CONNECT_1_DUT_AN));
        chConState = gdtSupport->GetChannelConnectionState(pinSRec, false);
        VERBOSE_CHECK(checkEqual("DSP Differential A", chConState));
        // clear all relays
        reg.write(DBG_DUT_CONNECT_1, DBG_DUT_CONNECT_1_DUT_ALT_N_WE | DBG_DUT_CONNECT_1_LOOP_N_WE | DBG_DUT_CONNECT_1_MB_N_WE | DBG_DUT_CONNECT_1_DUT_BN_WE | DBG_DUT_CONNECT_1_DUT_AN_WE |
                                     DBG_DUT_CONNECT_1_DUT_ALT_P_WE | DBG_DUT_CONNECT_1_LOOP_P_WE | DBG_DUT_CONNECT_1_MB_P_WE | DBG_DUT_CONNECT_1_DUT_BP_WE | DBG_DUT_CONNECT_1_DUT_AP_WE);

        // DSP B DIFF
        reg.write(DBG_DUT_CONNECT_1, (DBG_DUT_CONNECT_1_MB_P_WE | DBG_DUT_CONNECT_1_MB_P | DBG_DUT_CONNECT_1_DUT_BP_WE | DBG_DUT_CONNECT_1_DUT_BP | DBG_DUT_CONNECT_1_MB_N_WE | DBG_DUT_CONNECT_1_MB_N | DBG_DUT_CONNECT_1_DUT_BN_WE | DBG_DUT_CONNECT_1_DUT_BN));
        chConState = gdtSupport->GetChannelConnectionState(pinSRec, false);
        VERBOSE_CHECK(checkEqual("DSP Differential B", chConState));
        // clear all relays
        reg.write(DBG_DUT_CONNECT_1, DBG_DUT_CONNECT_1_DUT_ALT_N_WE | DBG_DUT_CONNECT_1_LOOP_N_WE | DBG_DUT_CONNECT_1_MB_N_WE | DBG_DUT_CONNECT_1_DUT_BN_WE | DBG_DUT_CONNECT_1_DUT_AN_WE |
                                     DBG_DUT_CONNECT_1_DUT_ALT_P_WE | DBG_DUT_CONNECT_1_LOOP_P_WE | DBG_DUT_CONNECT_1_MB_P_WE | DBG_DUT_CONNECT_1_DUT_BP_WE | DBG_DUT_CONNECT_1_DUT_AP_WE);

        // LB SE P
        reg.write(DBG_DUT_CONNECT_1, (DBG_DUT_CONNECT_1_MB_P_WE | DBG_DUT_CONNECT_1_MB_P | DBG_DUT_CONNECT_1_MB_N_WE | DBG_DUT_CONNECT_1_MB_N | DBG_DUT_CONNECT_1_LOOP_P_WE | DBG_DUT_CONNECT_1_LOOP_P));
        chConState = gdtSupport->GetChannelConnectionState(pinSRec, false);
        VERBOSE_CHECK(checkEqual("Loopback Single-Ended P", chConState));
        // clear all relays
        reg.write(DBG_DUT_CONNECT_1, DBG_DUT_CONNECT_1_DUT_ALT_N_WE | DBG_DUT_CONNECT_1_LOOP_N_WE | DBG_DUT_CONNECT_1_MB_N_WE | DBG_DUT_CONNECT_1_DUT_BN_WE | DBG_DUT_CONNECT_1_DUT_AN_WE |
                                     DBG_DUT_CONNECT_1_DUT_ALT_P_WE | DBG_DUT_CONNECT_1_LOOP_P_WE | DBG_DUT_CONNECT_1_MB_P_WE | DBG_DUT_CONNECT_1_DUT_BP_WE | DBG_DUT_CONNECT_1_DUT_AP_WE);

        // LB SE N
        reg.write(DBG_DUT_CONNECT_1, (DBG_DUT_CONNECT_1_MB_P_WE | DBG_DUT_CONNECT_1_MB_P | DBG_DUT_CONNECT_1_MB_N_WE | DBG_DUT_CONNECT_1_MB_N | DBG_DUT_CONNECT_1_LOOP_N_WE | DBG_DUT_CONNECT_1_LOOP_N));
        chConState = gdtSupport->GetChannelConnectionState(pinSRec, false);
        VERBOSE_CHECK(checkEqual("Loopback Single-Ended N", chConState));
        // clear all relays
        reg.write(DBG_DUT_CONNECT_1, DBG_DUT_CONNECT_1_DUT_ALT_N_WE | DBG_DUT_CONNECT_1_LOOP_N_WE | DBG_DUT_CONNECT_1_MB_N_WE | DBG_DUT_CONNECT_1_DUT_BN_WE | DBG_DUT_CONNECT_1_DUT_AN_WE |
                                     DBG_DUT_CONNECT_1_DUT_ALT_P_WE | DBG_DUT_CONNECT_1_LOOP_P_WE | DBG_DUT_CONNECT_1_MB_P_WE | DBG_DUT_CONNECT_1_DUT_BP_WE | DBG_DUT_CONNECT_1_DUT_AP_WE);

        // LB DIFF
        reg.write(DBG_DUT_CONNECT_1, (DBG_DUT_CONNECT_1_MB_P_WE | DBG_DUT_CONNECT_1_MB_P | DBG_DUT_CONNECT_1_LOOP_P_WE | DBG_DUT_CONNECT_1_LOOP_P | DBG_DUT_CONNECT_1_MB_N_WE | DBG_DUT_CONNECT_1_MB_N | DBG_DUT_CONNECT_1_LOOP_N_WE | DBG_DUT_CONNECT_1_LOOP_N));
        chConState = gdtSupport->GetChannelConnectionState(pinSRec, false);
        VERBOSE_CHECK(checkEqual("Loopback Differential", chConState));
        // clear all relays
        reg.write(DBG_DUT_CONNECT_1, DBG_DUT_CONNECT_1_DUT_ALT_N_WE | DBG_DUT_CONNECT_1_LOOP_N_WE | DBG_DUT_CONNECT_1_MB_N_WE | DBG_DUT_CONNECT_1_DUT_BN_WE | DBG_DUT_CONNECT_1_DUT_AN_WE |
                                     DBG_DUT_CONNECT_1_DUT_ALT_P_WE | DBG_DUT_CONNECT_1_LOOP_P_WE | DBG_DUT_CONNECT_1_MB_P_WE | DBG_DUT_CONNECT_1_DUT_BP_WE | DBG_DUT_CONNECT_1_DUT_AP_WE);

        // ALT AP
        reg.write(DBG_DUT_CONNECT_1, (DBG_DUT_CONNECT_1_MB_N_WE | DBG_DUT_CONNECT_1_MB_N | DBG_DUT_CONNECT_1_DUT_ALT_P_WE | DBG_DUT_CONNECT_1_DUT_ALT_P | DBG_DUT_CONNECT_1_DUT_AP_WE | DBG_DUT_CONNECT_1_DUT_AP));
        chConState = gdtSupport->GetChannelConnectionState(pinSRec, false);
        VERBOSE_CHECK(checkEqual("Alternate Single-Ended AP", chConState));
        // clear all relays
        reg.write(DBG_DUT_CONNECT_1, DBG_DUT_CONNECT_1_DUT_ALT_N_WE | DBG_DUT_CONNECT_1_LOOP_N_WE | DBG_DUT_CONNECT_1_MB_N_WE | DBG_DUT_CONNECT_1_DUT_BN_WE | DBG_DUT_CONNECT_1_DUT_AN_WE |
                                     DBG_DUT_CONNECT_1_DUT_ALT_P_WE | DBG_DUT_CONNECT_1_LOOP_P_WE | DBG_DUT_CONNECT_1_MB_P_WE | DBG_DUT_CONNECT_1_DUT_BP_WE | DBG_DUT_CONNECT_1_DUT_AP_WE);

        // ALT AN
        reg.write(DBG_DUT_CONNECT_1, (DBG_DUT_CONNECT_1_MB_P_WE | DBG_DUT_CONNECT_1_MB_P | DBG_DUT_CONNECT_1_DUT_ALT_N_WE | DBG_DUT_CONNECT_1_DUT_ALT_N | DBG_DUT_CONNECT_1_DUT_AN_WE | DBG_DUT_CONNECT_1_DUT_AN));
        chConState = gdtSupport->GetChannelConnectionState(pinSRec, false);
        VERBOSE_CHECK(checkEqual("Alternate Single-Ended AN", chConState));
        // clear all relays
        reg.write(DBG_DUT_CONNECT_1, DBG_DUT_CONNECT_1_DUT_ALT_N_WE | DBG_DUT_CONNECT_1_LOOP_N_WE | DBG_DUT_CONNECT_1_MB_N_WE | DBG_DUT_CONNECT_1_DUT_BN_WE | DBG_DUT_CONNECT_1_DUT_AN_WE |
                                     DBG_DUT_CONNECT_1_DUT_ALT_P_WE | DBG_DUT_CONNECT_1_LOOP_P_WE | DBG_DUT_CONNECT_1_MB_P_WE | DBG_DUT_CONNECT_1_DUT_BP_WE | DBG_DUT_CONNECT_1_DUT_AP_WE);

        // ALT BP
        reg.write(DBG_DUT_CONNECT_1, (DBG_DUT_CONNECT_1_MB_N_WE | DBG_DUT_CONNECT_1_MB_N | DBG_DUT_CONNECT_1_DUT_ALT_P_WE | DBG_DUT_CONNECT_1_DUT_ALT_P | DBG_DUT_CONNECT_1_DUT_BP_WE | DBG_DUT_CONNECT_1_DUT_BP));
        chConState = gdtSupport->GetChannelConnectionState(pinSRec, false);
        VERBOSE_CHECK(checkEqual("Alternate Single-Ended BP", chConState));
        // clear all relays
        reg.write(DBG_DUT_CONNECT_1, DBG_DUT_CONNECT_1_DUT_ALT_N_WE | DBG_DUT_CONNECT_1_LOOP_N_WE | DBG_DUT_CONNECT_1_MB_N_WE | DBG_DUT_CONNECT_1_DUT_BN_WE | DBG_DUT_CONNECT_1_DUT_AN_WE |
                                     DBG_DUT_CONNECT_1_DUT_ALT_P_WE | DBG_DUT_CONNECT_1_LOOP_P_WE | DBG_DUT_CONNECT_1_MB_P_WE | DBG_DUT_CONNECT_1_DUT_BP_WE | DBG_DUT_CONNECT_1_DUT_AP_WE);

        // ALT BN
        reg.write(DBG_DUT_CONNECT_1, (DBG_DUT_CONNECT_1_MB_P_WE | DBG_DUT_CONNECT_1_MB_P | DBG_DUT_CONNECT_1_DUT_ALT_N_WE | DBG_DUT_CONNECT_1_DUT_ALT_N | DBG_DUT_CONNECT_1_DUT_BN_WE | DBG_DUT_CONNECT_1_DUT_BN));
        chConState = gdtSupport->GetChannelConnectionState(pinSRec, false);
        VERBOSE_CHECK(checkEqual("Alternate Single-Ended BN", chConState));
        // clear all relays
        reg.write(DBG_DUT_CONNECT_1, DBG_DUT_CONNECT_1_DUT_ALT_N_WE | DBG_DUT_CONNECT_1_LOOP_N_WE | DBG_DUT_CONNECT_1_MB_N_WE | DBG_DUT_CONNECT_1_DUT_BN_WE | DBG_DUT_CONNECT_1_DUT_AN_WE |
                                     DBG_DUT_CONNECT_1_DUT_ALT_P_WE | DBG_DUT_CONNECT_1_LOOP_P_WE | DBG_DUT_CONNECT_1_MB_P_WE | DBG_DUT_CONNECT_1_DUT_BP_WE | DBG_DUT_CONNECT_1_DUT_AP_WE);

        // ALT AP,AN
        reg.write(DBG_DUT_CONNECT_1, (DBG_DUT_CONNECT_1_DUT_ALT_P_WE | DBG_DUT_CONNECT_1_DUT_ALT_P | DBG_DUT_CONNECT_1_DUT_AP_WE | DBG_DUT_CONNECT_1_DUT_AP | DBG_DUT_CONNECT_1_DUT_ALT_N_WE | DBG_DUT_CONNECT_1_DUT_ALT_N | DBG_DUT_CONNECT_1_DUT_AN_WE | DBG_DUT_CONNECT_1_DUT_AN));
        chConState = gdtSupport->GetChannelConnectionState(pinSRec, false);
        VERBOSE_CHECK(checkEqual("Alternate Single-Ended AP,AN", chConState));
        // clear all relays
        reg.write(DBG_DUT_CONNECT_1, DBG_DUT_CONNECT_1_DUT_ALT_N_WE | DBG_DUT_CONNECT_1_LOOP_N_WE | DBG_DUT_CONNECT_1_MB_N_WE | DBG_DUT_CONNECT_1_DUT_BN_WE | DBG_DUT_CONNECT_1_DUT_AN_WE |
                                     DBG_DUT_CONNECT_1_DUT_ALT_P_WE | DBG_DUT_CONNECT_1_LOOP_P_WE | DBG_DUT_CONNECT_1_MB_P_WE | DBG_DUT_CONNECT_1_DUT_BP_WE | DBG_DUT_CONNECT_1_DUT_AP_WE);

        // ALT BP,BN
        reg.write(DBG_DUT_CONNECT_1, (DBG_DUT_CONNECT_1_DUT_ALT_P_WE | DBG_DUT_CONNECT_1_DUT_ALT_P | DBG_DUT_CONNECT_1_DUT_BP_WE | DBG_DUT_CONNECT_1_DUT_BP | DBG_DUT_CONNECT_1_DUT_ALT_N_WE | DBG_DUT_CONNECT_1_DUT_ALT_N | DBG_DUT_CONNECT_1_DUT_BN_WE | DBG_DUT_CONNECT_1_DUT_BN));
        chConState = gdtSupport->GetChannelConnectionState(pinSRec, false);
        VERBOSE_CHECK(checkEqual("Alternate Single-Ended BP,BN", chConState));
        // clear all relays
        reg.write(DBG_DUT_CONNECT_1, DBG_DUT_CONNECT_1_DUT_ALT_N_WE | DBG_DUT_CONNECT_1_LOOP_N_WE | DBG_DUT_CONNECT_1_MB_N_WE | DBG_DUT_CONNECT_1_DUT_BN_WE | DBG_DUT_CONNECT_1_DUT_AN_WE |
                                     DBG_DUT_CONNECT_1_DUT_ALT_P_WE | DBG_DUT_CONNECT_1_LOOP_P_WE | DBG_DUT_CONNECT_1_MB_P_WE | DBG_DUT_CONNECT_1_DUT_BP_WE | DBG_DUT_CONNECT_1_DUT_AP_WE);

        // ALT AP,BN
        reg.write(DBG_DUT_CONNECT_1, (DBG_DUT_CONNECT_1_DUT_ALT_P_WE | DBG_DUT_CONNECT_1_DUT_ALT_P | DBG_DUT_CONNECT_1_DUT_AP_WE | DBG_DUT_CONNECT_1_DUT_AP | DBG_DUT_CONNECT_1_DUT_ALT_N_WE | DBG_DUT_CONNECT_1_DUT_ALT_N | DBG_DUT_CONNECT_1_DUT_BN_WE | DBG_DUT_CONNECT_1_DUT_BN));
        chConState = gdtSupport->GetChannelConnectionState(pinSRec, false);
        VERBOSE_CHECK(checkEqual("Alternate Single-Ended AP,BN", chConState));
        // clear all relays
        reg.write(DBG_DUT_CONNECT_1, DBG_DUT_CONNECT_1_DUT_ALT_N_WE | DBG_DUT_CONNECT_1_LOOP_N_WE | DBG_DUT_CONNECT_1_MB_N_WE | DBG_DUT_CONNECT_1_DUT_BN_WE | DBG_DUT_CONNECT_1_DUT_AN_WE |
                                     DBG_DUT_CONNECT_1_DUT_ALT_P_WE | DBG_DUT_CONNECT_1_LOOP_P_WE | DBG_DUT_CONNECT_1_MB_P_WE | DBG_DUT_CONNECT_1_DUT_BP_WE | DBG_DUT_CONNECT_1_DUT_AP_WE);

        // ALT BP,AN
        reg.write(DBG_DUT_CONNECT_1, (DBG_DUT_CONNECT_1_DUT_ALT_P_WE | DBG_DUT_CONNECT_1_DUT_ALT_P | DBG_DUT_CONNECT_1_DUT_BP_WE | DBG_DUT_CONNECT_1_DUT_BP | DBG_DUT_CONNECT_1_DUT_ALT_N_WE | DBG_DUT_CONNECT_1_DUT_ALT_N | DBG_DUT_CONNECT_1_DUT_AN_WE | DBG_DUT_CONNECT_1_DUT_AN));
        chConState = gdtSupport->GetChannelConnectionState(pinSRec, false);
        VERBOSE_CHECK(checkEqual("Alternate Single-Ended BP,AN", chConState));
        // clear all relays
        reg.write(DBG_DUT_CONNECT_1, DBG_DUT_CONNECT_1_DUT_ALT_N_WE | DBG_DUT_CONNECT_1_LOOP_N_WE | DBG_DUT_CONNECT_1_MB_N_WE | DBG_DUT_CONNECT_1_DUT_BN_WE | DBG_DUT_CONNECT_1_DUT_AN_WE |
                                     DBG_DUT_CONNECT_1_DUT_ALT_P_WE | DBG_DUT_CONNECT_1_LOOP_P_WE | DBG_DUT_CONNECT_1_MB_P_WE | DBG_DUT_CONNECT_1_DUT_BP_WE | DBG_DUT_CONNECT_1_DUT_AP_WE);
    }
}
#endif

#ifdef PRISM_DUMP_CHANNEL_RESOURCES
TEST(PRISMDumpChannelResources)
{
    PrintTestName();

    if (isGcov()) {
        subTestHeader("PrismAdapterboardSupport::DumpChannelResources - Start");
        PrismAdapterboardSupport::getInstance()->DumpChannelResources();
        subTestHeader("PrismAdapterboardSupport::DumpChannelResources - End");
    }
    else {
      std::cout << "Skipping TEST(PRISMDumpChannelResources)... This test is only run for GCOV coverage." << std::endl;
    }
}
#endif
