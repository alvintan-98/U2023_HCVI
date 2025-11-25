// modulationStandard {MLIB_CT2,MLIB_DECT,MLIB_PACS,MLIB_PHS,MLIB_GSM,MLIB_EDGE,MLIB_USDC,MLIB_PDC,MLIB_PACSUB,MLIB_DCS1800,MLIB_IS95,MLIB_IS95_PA} modulationStandard;
// ofdmModulationStandard {MLIB_WLAN80211A_TEST,MLIB_WLAN80211A_6MBps,MLIB_WLAN80211A_9MBps,MLIB_WLAN80211A_12MBps,MLIB_WLAN80211A_18MBps,MLIB_WLAN80211A_24MBps,MLIB_WLAN80211A_36MBps,MLIB_WLAN80211A_48MBps,MLIB_WLAN80211A_54MBps,MLIB_WLAN80211B} ofdmModulationStandard;

#ifndef MODULATION_STANDARDS_SV_H
#define MODULATION_STANDARDS_SV_H

#include "BasicVars.h"
#include "IterVars.h"
#include "mathConstants.h"

void createModulationArbData(modulationStandard modulationStandard, UTL::IntS arraySize, UTL::IntS overSamplingFactor, bool xsinx ,UTL::FloatS1D &outArrayI, UTL::FloatS1D &outArrayQ);
void createOfdmModulationArbData(ofdmModulationStandard modulationStandard, UTL::IntS arraySize, UTL::IntS overSamplingFactor, bool xsinx ,UTL::FloatS1D &outArrayI, UTL::FloatS1D &outArrayQ);
#endif
