// *****************************************************************************
// hsio_jitter.cpp
// This is the physical driver jitter syntax of the HSIO.
// *****************************************************************************

#include <HsioCtrl.h>
#include "hsio_jitter.h"

const double MAX_AMPLITUDE (1.0);         // 100%
const double MIN_AMPLITUDE (0.0);
const double DEFAULT_AMPLITUDE (0.0);
const double MAX_FREQUENCY (50000000.0);  // 50MHz
const double MIN_FREQUENCY (0.0);
const double DEFAULT_FREQUENCY (0.0);

static UTL_PROPERTY_MANAGER* propMgr;


//-------------------------------------------------------------------------------
HSIO_PR_JITTER_AMPLITUDE::HSIO_PR_JITTER_AMPLITUDE(int maxResourcesPerModule) :
    UTL_PROPERTY_FLOAT_PM1D (UTL_SERDES_PR_JITTER_AMPLITUDE,
                             (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY |
                                                         UTL_PROPERTY_WITHOUT_GLOBAL_SS |
                                                         UTL_PROPERTY_WITHOUT_LOCAL_SS),
                              maxResourcesPerModule,
                             DEFAULT_AMPLITUDE)
{
    m_MaxSdPerSystem = HSIOSupport::GetHardwareConstraint("HSIO_MAX_SD_PER_SYSTEM");
}

bool HSIO_PR_JITTER_AMPLITUDE::Validate (const utl_IPinML& pins, const FloatM1D& Amplitude) const
{
    // Set up an array of integers for each SD in the whole system, 2 SD's per instrument.
    //   Each integer will contain the amplitude setting for the SD.  Only one value can be
    //   defined per SD.
    std::vector<int> amp_setting_per_sd;
    amp_setting_per_sd.assign(m_MaxSdPerSystem, -1);

    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_0, 0, "Enter HSIO_PR_JITTER_AMPLITUDE::Validate ()");
    CHsioCtrl *hsioCtrl = CHsioCtrl::GetInstance();
    utl_IPinMLIter pinIter;
    utl_IRFloatM1DIter ampIter (Amplitude, pinIter);
    for (pinIter = pins.Begin(); !pinIter.End(); pinIter++) {
        int hsio_normalized_resource = (*pinIter).GetInstance();
        int hsio_sd_index = hsio_normalized_resource / HSIO_NUM_RESOURCES_PER_SD;
        if ( *ampIter < MIN_AMPLITUDE ) {
            EV_String errorStr;
            errorStr.sprintf ("Error detected in validating the Jitter Amplitude setting '%g' for pin '%s'.  Amplitude must not be less than '%g'", *ampIter, (const char *)((*pinIter).GetPinName()), MIN_AMPLITUDE);
            UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString ());
            return (false);
        }
        int ampValue = (int)(*ampIter * 100.0);
        if ( amp_setting_per_sd[hsio_sd_index] == -1 ) {
            // First time for this SD
            amp_setting_per_sd[hsio_sd_index] = ampValue;
            continue;
        }
        if ( ampValue != amp_setting_per_sd[hsio_sd_index] ) {
            // Trying to set the value to a different setting for this SD.
            EV_String errorStr;
            errorStr.sprintf ("Error detected in validating the Jitter Amplitude setting '%d\%' for pin '%s'.  Only one setting is allowed for this group of 4 Lanes.", ampValue, (const char *)((*pinIter).GetPinName()));
            UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString ());
            return (false);
        }
    }

    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_PR_JITTER_AMPLITUDE::Validate ()");
    return (true);
}

void HSIO_PR_JITTER_AMPLITUDE::GetConstraints (double& min, double& max) const
{
    min = MIN_AMPLITUDE;
    max = MAX_AMPLITUDE;
}
void HSIO_PR_JITTER_AMPLITUDE::GetConstraints (int hwtype, double& min, double& max) const
{
    min = MIN_AMPLITUDE;
    max = MAX_AMPLITUDE;
}

void HSIO_PR_JITTER_AMPLITUDE::Write (const utl_IPinML& pins, const FloatM1D& Amplitude)
{
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_0, 0, "Enter HSIO_PR_JITTER_AMPLITUDE::Write ()");
    CHsioCtrl *hsioCtrl = CHsioCtrl::GetInstance();
    utl_IPinMLIter pinIter;
    utl_IRFloatM1DIter ampIter (Amplitude, pinIter);
    int resource = NO_MORE_RESOURCES;
    for (pinIter = pins.Begin(NO_SITES); !pinIter.End(); pinIter++) {
        int pinIndex = (*pinIter).GetPinIndex();
        int ampValue = (int)(*ampIter * 100.0);
        // Iterate thru the test channels
        HsioIterator SDIter (pins, HsioIterator::hsio_resource_grp_16_tx, pinIndex);
        while ((resource = SDIter.Next()) != NO_MORE_RESOURCES) {
            int sd_idx = HSIOSupport::ConvertResourceToSdIndex (resource);
            // set jitter amplitude
            hsioCtrl -> JitterState.SetHSIOJitterAmplitude (sd_idx, ampValue);
            // mark cache dirty, this will force a jitter table reload at next sequence execution
            hsioCtrl -> JitterState.SetHSIOJitterLoaded(sd_idx, false);
        } // while ((resource = SDIter.Next()) != NO_MORE_RESOURCES)
    } // for (pinIter = pins.Begin(NO_SITES); !pinIter.End(); pinIter++)
    // Set the property cache.
    utl_IPinMLIter pinItr2;
    utl_IRFloatM1DIter ampIter2 (Amplitude, pinItr2);
    for (pinItr2 = pins.Begin(); !pinItr2.End(); ++pinItr2) {
        int const inst ((*pinItr2).GetInstance());
        if (inst & 2) continue;   // skip receiver pins if any
        SetCache (inst,     *ampIter2);
        SetCache (inst ^ 1, *ampIter2);   // update differential pair
    } // for (pinItr2 = pins.Begin(); !pinItr2.End(); ++pinItr2)
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_PR_JITTER_AMPLITUDE::Write ()");
} // HSIO_PR_JITTER_AMPLITUDE::Write()

void HSIO_PR_JITTER_AMPLITUDE::GetConstraints (const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const
{
    utl_IPinMLIter piter;
    utl_IRWFloatM1DIter mniter (min, piter);
    utl_IRWFloatM1DIter mxiter (max, piter);
    for (piter = pins.Begin(); !piter.End(); piter++) {
        *mniter = MIN_AMPLITUDE;
        *mxiter = MAX_AMPLITUDE;
    } // for (piter = pins.Begin(); !piter.End(); piter++)
} // HSIO_PR_JITTER_AMPLITUDE::GetConstraints()

//-------------------------------------------------------------------------------
//-------------------------------------------------------------------------------
HSIO_PR_JITTER_FREQUENCY::HSIO_PR_JITTER_FREQUENCY(int maxResourcesPerModule) :
    UTL_PROPERTY_FLOAT_PM1D (UTL_SERDES_PR_JITTER_FREQUENCY,
                             (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY |
                                                         UTL_PROPERTY_WITHOUT_GLOBAL_SS |
                                                         UTL_PROPERTY_WITHOUT_LOCAL_SS),
                            maxResourcesPerModule, DEFAULT_FREQUENCY)

{
    m_MaxSdPerSystem = HSIOSupport::GetHardwareConstraint("HSIO_MAX_SD_PER_SYSTEM");
}

bool HSIO_PR_JITTER_FREQUENCY::Validate (const utl_IPinML& pins, const FloatM1D& Frequency) const
{
    // Set up an array of integers for each SD in the whole system, 2 SD's per instrument.
    //   Each integer will contain the amplitude setting for the SD.  Only one value can be
    //   defined per SD.
    std::vector<double> freq_setting_per_sd;
    freq_setting_per_sd.assign(m_MaxSdPerSystem, 0);

    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_0, 0, "Enter HSIO_PR_JITTER_FREQUENCY::Validate ()");
    CHsioCtrl *hsioCtrl = CHsioCtrl::GetInstance();
    utl_IPinMLIter pinIter;
    utl_IRFloatM1DIter freqIter (Frequency, pinIter);
    for (pinIter = pins.Begin(); !pinIter.End(); pinIter++) {
        int hsio_normalized_resource = (*pinIter).GetInstance();
        int hsio_sd_index = hsio_normalized_resource / HSIO_NUM_RESOURCES_PER_SD;
        double freqValue = (double)(*freqIter);
        if ( freqValue < MIN_FREQUENCY ) {
            EV_String errorStr;
            errorStr.sprintf ("Error detected in validating the Jitter Frequency setting '%g' for pin '%s'.  Frequency must not be less than '%g'", freqValue, (const char *)((*pinIter).GetPinName()), MIN_FREQUENCY);
            UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString ());
            return (false);
        }
        if ( freq_setting_per_sd[hsio_sd_index] == 0 ) {
            // First time for this SD
            freq_setting_per_sd[hsio_sd_index] = freqValue;
            continue;
        }
        if ( freqValue != freq_setting_per_sd[hsio_sd_index] ) {
            // Trying to set the value to a different setting for this SD.
            EV_String errorStr;
            errorStr.sprintf ("Error detected in validating the Jitter Frequency setting '%g' for pin '%s'.  Only one setting is allowed for this group of 4 Lanes.", freqValue, (const char *)((*pinIter).GetPinName()));
            UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString ());
            return (false);
        }
    }

    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_PR_JITTER_FREQUENCY::Validate ()");
    return (true);
}

void HSIO_PR_JITTER_FREQUENCY::GetConstraints (double& min, double& max) const
{
    min = MIN_FREQUENCY;
    max = MAX_FREQUENCY;
}
void HSIO_PR_JITTER_FREQUENCY::GetConstraints (int hwtype, double& min, double& max) const
{
    min = MIN_FREQUENCY;
    max = MAX_FREQUENCY;
}

void HSIO_PR_JITTER_FREQUENCY::Write (const utl_IPinML& pins, const FloatM1D& Frequency)
{
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_0, 0, "Enter HSIO_PR_JITTER_FREQUENCY::Write ()");
    CHsioCtrl *hsioCtrl = CHsioCtrl::GetInstance();
    utl_IPinMLIter pinIter;
    utl_IRFloatM1DIter freqIter (Frequency, pinIter);
    int resource = NO_MORE_RESOURCES;
    for (pinIter = pins.Begin(NO_SITES); !pinIter.End(); pinIter++) {
        int pinIndex = (*pinIter).GetPinIndex();
        double freqValue = *freqIter;
        // Iterate thru the test channels
        HsioIterator SDIter (pins, HsioIterator::hsio_resource_grp_16_tx, pinIndex);
        while ((resource = SDIter.Next()) != NO_MORE_RESOURCES) {
            int sd_idx = HSIOSupport::ConvertResourceToSdIndex (resource);
            // set jitter frequency
            hsioCtrl -> JitterState.SetHSIOJitterFrequency (sd_idx, freqValue);
            // mark cache dirty, this will force a jitter table reload at next sequence execution
            hsioCtrl -> JitterState.SetHSIOJitterLoaded(sd_idx, false);
        } // while ((resource = SDIter.Next()) != NO_MORE_RESOURCES)
    } // for (pinIter = pins.Begin(NO_SITES); !pinIter.End(); pinIter++)
    // Set the property cache.
    utl_IPinMLIter pinItr2;
    utl_IRFloatM1DIter freqIter2 (Frequency, pinItr2);
    for (pinItr2 = pins.Begin(); !pinItr2.End(); ++pinItr2) {
        int const inst ((*pinItr2).GetInstance());
        if (inst & 2) continue;   // skip receiver pins if any
        SetCache (inst,     *freqIter2);
        SetCache (inst ^ 1, *freqIter2); // update differential pair
    } // for (pinItr2 = pins.Begin(); !pinItr2.End(); ++pinItr2)
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_PR_JITTER_FREQUENCY::Write ()");
} // HSIO_PR_JITTER_FREQUENCY::Write ()

void HSIO_PR_JITTER_FREQUENCY::GetConstraints (const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const
{
    utl_IPinMLIter piter;
    utl_IRWFloatM1DIter mniter (min, piter);
    utl_IRWFloatM1DIter mxiter (max, piter);
    for (piter = pins.Begin(); !piter.End(); piter++) {
        *mniter = MIN_FREQUENCY;
        *mxiter = MAX_FREQUENCY;
    } // for (piter = pins.Begin(); !piter.End(); piter++)
} // HSIO_PR_JITTER_FREQUENCY::GetConstraints()

//-------------------------------------------------------------------------------
//-------------------------------------------------------------------------------
HSIO_PR_JITTER_WAVEFORM::HSIO_PR_JITTER_WAVEFORM(int maxResourcesPerModule) :
    UTL_PROPERTY_ENUM_PM1D<SERDES_JITTER_WF_TYPE> (UTL_SERDES_PR_JITTER_WAVEFORM,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY |
                                        UTL_PROPERTY_WITHOUT_GLOBAL_SS |
                                        UTL_PROPERTY_WITHOUT_LOCAL_SS),
             maxResourcesPerModule,
             SERDES_JT_SINE_WAVE)
{
    AddConstraint (SERDES_JT_SINE_WAVE);
    AddConstraint (SERDES_JT_TRIANGLE_WAVE);
    AddConstraint (SERDES_JT_SQUARE_WAVE);

    m_MaxSdPerSystem = HSIOSupport::GetHardwareConstraint("HSIO_MAX_SD_PER_SYSTEM");
}

bool HSIO_PR_JITTER_WAVEFORM::Validate (const utl_IPinML& pins, const SerdesJitterWFTypeM1D& wfType) const
{
    // Set up an array of integers for each SD in the whole system, 2 SD's per instrument.
    //   Each integer will contain the amplitude setting for the SD.  Only one value can be
    //   defined per SD.
    std::vector<int> wave_setting_per_sd;
    wave_setting_per_sd.assign(m_MaxSdPerSystem, -1);

    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_0, 0, "Enter HSIO_PR_JITTER_WAVEFORM::Validate ()");
    CHsioCtrl *hsioCtrl = CHsioCtrl::GetInstance();
    utl_IPinMLIter pinIter;
    utl_IREnumM1DIter wfTypeIter (wfType, pinIter);
    for (pinIter = pins.Begin(); !pinIter.End(); pinIter++) {
        int hsio_normalized_resource = (*pinIter).GetInstance();
        int hsio_sd_index = hsio_normalized_resource / HSIO_NUM_RESOURCES_PER_SD;
        int jitterWfType = (int)(*wfTypeIter);
        if ( wave_setting_per_sd[hsio_sd_index] == -1 ) {
            // First time for this SD
            wave_setting_per_sd[hsio_sd_index] = jitterWfType;
            continue;
        }
        if ( jitterWfType != wave_setting_per_sd[hsio_sd_index] ) {
            // Trying to set the value to a different setting for this SD.
            EV_String errorStr;
            errorStr.sprintf ("Error detected in validating the Jitter Waveform setting '%d' for pin '%s'.  Only one setting is allowed for this group of 4 Lanes.", jitterWfType, (const char *)((*pinIter).GetPinName()));
            UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString ());
            return (false);
        }
    }

    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_PR_JITTER_WAVEFORM::Validate ()");
    return (true);
}

void HSIO_PR_JITTER_WAVEFORM::Write (const utl_IPinML& pins, const SerdesJitterWFTypeM1D& wfType)
{
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_0, 0, "Enter HSIO_PR_JITTER_WAVEFORM::Write ()");
    CHsioCtrl *hsioCtrl = CHsioCtrl::GetInstance();
    utl_IPinMLIter pinIter;
    utl_IREnumM1DIter wfTypeIter (wfType, pinIter);
    int resource = NO_MORE_RESOURCES;
    for (pinIter = pins.Begin(NO_SITES); !pinIter.End(); pinIter++) {
        int pinIndex = (*pinIter).GetPinIndex();
        SERDES_JITTER_WF_TYPE jitterWfType = (SERDES_JITTER_WF_TYPE)(*wfTypeIter);
        // Iterate thru the test channels
        HsioIterator SDIter (pins, HsioIterator::hsio_resource_grp_16_tx, pinIndex);
        while ((resource = SDIter.Next()) != NO_MORE_RESOURCES) {
            int sd_idx = HSIOSupport::ConvertResourceToSdIndex (resource);
            // set jitter injection type (sine, triangle, square)
            hsioCtrl -> JitterState.SetHSIOJitterType(sd_idx, jitterWfType);
            // mark cache dirty, this will force a jitter table reload at next sequence execution
            hsioCtrl -> JitterState.SetHSIOJitterLoaded(sd_idx, false);
        } // while ((resource = SDIter.Next()) != NO_MORE_RESOURCES)
    } // for (pinIter = pins.Begin(NO_SITES); !pinIter.End(); pinIter++)
    // Set the property cache.
    utl_IPinMLIter pinItr;
    utl_IREnumM1DIter wfTypeIter2 (wfType, pinItr);
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        int const inst ((*pinItr).GetInstance());
        if (inst & 2) continue;   // skip receiver pins if any
        SetCache (inst,     *wfTypeIter2);
        SetCache (inst ^ 1, *wfTypeIter2); // update differential pair
    } // for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr)
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_PR_JITTER_WAVEFORM::Write ()");
} // HSIO_PR_JITTER_WAVEFORM::Write

//-------------------------------------------------------------------------------
//-------------------------------------------------------------------------------
void HSIO_DRIVER::InitializeJitter()
{
    propMgr = GetPropertyManager();

    // I.  Structure Proporties

    // II.  Individual Properties.
    RegisterProperty(new HSIO_PR_JITTER_AMPLITUDE(maxResourcesPerModule));
    RegisterProperty(new HSIO_PR_JITTER_WAVEFORM(maxResourcesPerModule));
    RegisterProperty(new HSIO_PR_JITTER_FREQUENCY(maxResourcesPerModule));

}
