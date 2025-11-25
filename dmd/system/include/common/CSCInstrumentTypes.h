#ifndef  _CSC_INSTRUMENT_TYPES_H_

#include <string>

#include <climits>

namespace csc {

const unsigned int KMAXSYSTEMSITES = 1024;
const unsigned int KMAX_HARDBIN = 16;
const unsigned int KMAX_SOFTBIN = 128;
const unsigned int KMAX_MODULE = 6;
const unsigned int KMAX_CHASSIS = 5; 
const unsigned int KMAX_SLOT = 32;
const unsigned int KMAX_CAPTURE_DEPTH = 63;
const unsigned int NUMINSTRUMENTS = KMAX_MODULE * KMAX_SLOT;
unsigned long const NIL_CHANNELID = UINT_MAX; // 32_to_64_porting

// This one is for DPS manager to allocate a fixed memory size to
// store the ADC raw data from each DPS type of instrument
// For now, DPS16 only has 16 physical DPS elements, in the future if
// any new DPS instrument being added, need to revisit this one
const unsigned int KMAX_PHYSICAL_DPSELEMENT = 16;

//vector bit assignment for different instruments
const unsigned long DPIN96VectorBits = 1;   //  in 1bpp mode
//sequencer bit assignement
const unsigned long DPIN96SequencerBits = 64;   //  sequencer fields are saved in 2 words

enum teInstrumentType {
	keInstrumentType_Unknown = 0,
	keInstrumentType_First = 1,
	keInstrumentType_DPS16 =  2,
	keInstrumentType_DPin96 = 3,
	keInstrumentType_THMB = 4,
	keInstrumentType_BPM = 5,
	keInstrumentType_VIS16 = 6,
	keInstrumentType_DIBU = 7,
	keInstrumentType_MULTI_WAVE = 8,
	keInstrumentType_HDVI = 9,
	// DMD NEW BOARD tag
	// Add your new instrument const here, AND don't forget to
	// update the definition of keInstrumentType_Last.
	keInstrumentType_Last = keInstrumentType_HDVI,
	keInstrumentType_NumberOfInstruments,
	keInstrumentType_empty,
	keInstrumentType_Invalid = -1
};

inline bool isDigitalInstrument(teInstrumentType type)  {
    return type == keInstrumentType_DPin96;
}

extern  const char* getInstrumentName(teInstrumentType type);

// Online / Offline :: Only real modes in UOP3.0
// In offline mode register simulator is always available.
//  If verilog sim connection is used, it is done at the 
//  config - TesterBus::RegisterBus level transparent to the system SW.
//  At this level, the simulator is available for a board basis.
// Simulation / offline selection seems to be primiarily a diag mode.
enum teOnlineMode  { 
	keOffline,
	keOnline,
	keSimulation,
	keUnknown
};

enum keTG_Edge {
	keTG_Edge_First = 0,
	keTG_Edge_T0 = keTG_Edge_First,
	keTG_Edge_T1,
	keTG_Edge_T2,
	keTG_Edge_T3,
	keTG_Edge_Last = keTG_Edge_T3,
	keTG_Edge_NumOf_TG_Edge
};

enum eDCLevels{
	FirstLevel,
	VIH = FirstLevel,
	VIL,
	VIHH,
	VOH,
	LastLevel,
	VOL = LastLevel,
	VClampHi,
	VClampLo, // above are the double values. it used for init.
	IOL,
	IOH,
	LoadVRef0,
	LoadVRef1,
	DriveVRange,
	CompareVRange,
	ClampVRange,
	ForceMode,
	DriveMode,
	EnableDriver,
	EnableComparator,
	EnableVClamp,
	DCLevels_Unknown
};
} // namespace csc

#define	_CSC_INSTRUMENT_TYPES_H_
#endif // _CSC_INSTRUMENT_TYPES_H_
