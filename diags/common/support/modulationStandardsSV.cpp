#include "DiagCommonSupport.h"
// modulationStandard {MLIB_CT2,MLIB_DECT,MLIB_PACS,MLIB_PHS,MLIB_GSM,MLIB_EDGE,MLIB_USDC,MLIB_PDC,MLIB_PACSUB,MLIB_DCS1800,MLIB_IS95,MLIB_IS95_PA} modulationStandard;
// ofdmModulationStandard {MLIB_WLAN80211A_TEST,MLIB_WLAN80211A_6MBps,MLIB_WLAN80211A_9MBps,MLIB_WLAN80211A_12MBps,MLIB_WLAN80211A_18MBps,MLIB_WLAN80211A_24MBps,MLIB_WLAN80211A_36MBps,MLIB_WLAN80211A_48MBps,MLIB_WLAN80211A_54MBps,MLIB_WLAN80211B} ofdmModulationStandard;

void createModulationArbData(modulationStandard modulationStandard, IntS arraySize, IntS overSamplingFactor, bool xsinx ,FloatS1D &outArrayI, FloatS1D &outArrayQ)
{
	int numPoints = arraySize, osf = overSamplingFactor;
	double lArray[numPoints];
	double lArray2[numPoints];
	createModulationArbData(modulationStandard, numPoints, osf, xsinx ,lArray, lArray2);
	dArray2svFloatS1D (lArray,outArrayI);
	dArray2svFloatS1D (lArray2,outArrayQ);

}
void createOfdmModulationArbData(ofdmModulationStandard ofdmModulationStandard, IntS arraySize, IntS overSamplingFactor, bool xsinx ,FloatS1D &outArrayI, FloatS1D &outArrayQ)
{
	int numPoints = arraySize, osf = overSamplingFactor;
	double lArray[numPoints];
	double lArray2[numPoints];
	createOfdmModulationArbData(ofdmModulationStandard, numPoints, osf, xsinx ,lArray, lArray2);
	dArray2svFloatS1D (lArray,outArrayI);
	dArray2svFloatS1D (lArray2,outArrayQ);

}