#ifndef _CAL_RX_H_
#define _CAL_RX_H_

TMResultM CalibrateSourceGenNewBox(BoolS reducedFreq, BoolS cellularFreq);
IntS VerifySourceGen();
TMResultM LogInfo(BoolM &runExtendedFreqListOut);
TMResultM LogStartTime();
TMResultM LogStopTime();
TMResultM CalibrateDigitizerIfDc();
TMResultM CalibrateReceiverNewBox(BoolS reducedFreq, BoolS cellularFreq);
TMResultM CalibrateDigitizerBB();

void DebugCalfactors();
void WriteCalToFile();
void LoadCalFromFile();

#endif
