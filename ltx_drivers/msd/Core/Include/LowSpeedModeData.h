#ifndef __LowSpeedModeData_h__
#define __LowSpeedModeData_h__

#include "PatternDll.h"
#include <iostream>
#include <fstream>
using std::istream;
using std::ostream;


typedef enum {
	LC_MODE_NOT_SET = 0,
	LC_MODE_NO_RESET = 1,
	LC_MODE_RESET = 2
} LoopCounterMode;

class PinList;
class MsgList;

class PatternExport LowSpeedModeData
{
 public:
     // default
     LowSpeedModeData();

     // copy
     LowSpeedModeData(const LowSpeedModeData &lsmData);

	 // load from binary
	 LowSpeedModeData(istream *in, MsgList *ml);
	 
	 ~LowSpeedModeData();


     LowSpeedModeData &operator=(const LowSpeedModeData &lsmData);

	 LoopCounterMode GetLoopCounterMode() const {return m_loopCounterMode;}
	 void SetLoopCounterMode(LoopCounterMode lcMode) {m_loopCounterMode = lcMode;}

     const PinList *GetDspSendPins(void) const { return m_dspSendPins;}
     void SetDspSendPins(const PinList* dspSendPins);
	 void AddDspSendPin(unsigned int pinValue);


	 const PinList *GetRegSendPins(void) const { return m_regSendPins;}
     void SetRegSendPins(const PinList* regSendPins);
	 void AddRegSendPin(unsigned int pinValue);

	 // Accumulate low speed settings from different vector blocks
	 // in the pattern, report conflicts to message list
	 void Append(LowSpeedModeData* vbData, MsgList* ml);

	 // Accept relevant updates from pattern settings. These settings can influence
	 // vector block validation
	 void UpdateFromPatternData(LowSpeedModeData* patternData);
	 void Clear();
 private:
	 LoopCounterMode m_loopCounterMode;
     PinList* m_dspSendPins;
     PinList* m_regSendPins;

	 void Init();
};

#endif
