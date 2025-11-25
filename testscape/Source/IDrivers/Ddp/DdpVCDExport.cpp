/*
 * Copyright (c) 2002 StepTech Inc.
 * All Rights Reserved
 */
#include "DdpDIDriver.h"
//#include "DdpLIDriver.h"
#include "DdpVCDExport.h"
#include "DdpPinList.h"
#include "DdpDsqList.h"
#include "InitTester.h"

#ifdef WIN32
#include "OemRegistry.h"
#endif

//-----------------------------------------------------------------------------
// Support for export of DDP HRAM contents as waveform.
// 
//-----------------------------------------------------------------------------

/*-----------------------------------------------------------------------
	Questions and missing features (08/13)
	1. Multiplexed pin support missing
	2. C0 connected pin support missing (NOT TESTED)
	3. What is T0 / C0 pulse length
	4. Delay edges outside 1 clock cycle boundaries are not supported

-------------------------------------------------------------------------*/


static const char	VCD_DEFAULT_FILE_NAME[] = "ddp_waveform";
static const char	VCD_FILE_EXT[] = ".svcd";
static const char	LAYOUT_FILE_EXT[] = ".sav";
// VCDExportSession constructor relies on layout file extension
// being not longer than vcd file extension

//static const char			g_cycleVarCode[] = "C";
static const char			g_cycleVarName[] = "Cycle";
//static const char			g_vectorVarCode[] = "V";
static const char			g_vectorVarName[] = "Vector";
//static const char			g_vectorLabelVarCode[] = "L";
static const char			g_vectorLabelVarName[] = "Label";
//static const char			g_c0VarCode[] = "C0";
static const char			g_c0VarName[] = "C0_clock";
//static const char			g_t0VarCode[] = "T0";
static const char			g_t0VarName[] = "T0_clock";
//static const char			g_tsetVarCode[] = "T";
static const char			g_tsetVarName[] = "Timing_set";
static const char			g_siteVarName[] = "Site_";

//static ULONG			g_siteMask;

#define PIN_TAG_PIN_MASK	0x000000FF
#define PIN_TAG_PIN_SHIFT	0
#define PIN_TAG_BRD_MASK	0x0000FF00
#define PIN_TAG_BRD_SHIFT	8
#define PIN_TAG_SITE_MASK	0x00FF0000
#define PIN_TAG_SITE_SHIFT	16

typedef enum {
	EVENT_DRV_START = 0,
	EVENT_DRV_END,
	EVENT_HIZ_START,
	EVENT_HIZ_END,
	EVENT_CMP_START,
	EVENT_CMP_END,
	EVENT_INITIALIZE,
	EVENT_C0_RISE,
	EVENT_C0_FALL,
	EVENT_T0_RISE,
	EVENT_T0_FALL,
	EVENT_FLUSH
} VCDEventType;

const VCDEventType FIRST_PIN_EVENT = EVENT_DRV_START;
const VCDEventType LAST_PIN_EVENT = EVENT_CMP_END;

typedef enum {
	VCD_DRIVE_0,
	VCD_DRIVE_1,
	VCD_DRIVE_HIZ,
	VCD_DRIVE_UNKNOWN
} VCDDrvState;

typedef enum {
	VCD_CMP_L,
	VCD_CMP_H,
	VCD_CMP_V,
	VCD_CMP_M,
	VCD_CMP_T,
	VCD_CMP_UNKNOWN
} VCDCmpState;

typedef enum {
	VCD_OK = 0,
	VCD_BURST_IN_PROGRESS,
	VCD_HRAM_CAPTURE_FAILS,
	VCD_HRAM_EMPTY,
	VCD_HRAM_DATA_ERROR,
	VCD_PATTERN_NOT_LOADED
} VCD_EXPORT_STATUS;

const unsigned int VCD_ALL_PINS = 0xFFFFFFFF;
const unsigned int VCD_NO_PINS = 0xFFFFFFFE;

const unsigned short VCD_0 = 0;
const unsigned short VCD_1 = 1;
const unsigned short VCD_L = 2;
const unsigned short VCD_H = 3;
const unsigned short VCD_T = 4;
const unsigned short VCD_M = 5;
const unsigned short VCD_V = 6;
//fails:
const unsigned short VCD_F0 = 8;
const unsigned short VCD_F1 = 9;
const unsigned short VCD_FL = 10;
const unsigned short VCD_FH = 11;
const unsigned short VCD_FT = 12;
const unsigned short VCD_FM = 13;
const unsigned short VCD_FV = 14;

const unsigned short VCD_HIZ = 15;
const unsigned short VCD_UNKNOWN = 0xFFFF;


class e_invalid_chan_map: std::exception {

};

class e_invalid_pattern_data: std::exception {

};

class VCDEventData {
public:
	VCDEventData (VCDEventType  eventType, double eventTime, 
		unsigned int pinValue, VCDPinData    *pinData = NULL): 
	m_eventType(eventType), m_eventTime(eventTime), m_eventTickNo(0), 
		m_pinTag(pinValue), m_pinData(pinData), m_nextEvent(NULL) {};
	VCDEventType  m_eventType;
	double	      m_eventTime;
	unsigned int m_eventTickNo;
	unsigned int m_pinTag;
	VCDPinData    *m_pinData;
	VCDEventData  *m_nextEvent;
};


class VCDRecord {
private:
	char m_data[16];
	char* m_ddata; // dynamically allocated for string values of unknown length
public:
	VCDRecord (unsigned int tickNo, const char* data);
	VCDRecord (unsigned int tickNo, const VCDDrvState value, const char *varCode);
	VCDRecord (unsigned int tickNo, const VCDCmpState value, const char *varCode);
	VCDRecord (unsigned int tickNo, const unsigned short value, const char *varCode);
	VCDRecord (unsigned int tickNo, const unsigned int value, const char *varCode);
	VCDRecord (unsigned int tickNo, const char *value, const char *varCode);
	VCDRecord (unsigned int tickNo, const char *vLabel, const int offset, const char *varCode);

	~VCDRecord();

	unsigned int m_tickNo;
	VCDRecord* m_nextRec;
};


typedef struct {
	double m_edges[LAST_PIN_EVENT+1];

	double m_t0Period;
	int	m_t0Divisor;
	double m_c0Period;
} VCDTSetData;

const double MAX_VALID_EDGE = 1.0;
const double MIN_VALID_EDGE = 1.0e-12;

class VCDPinData {
public:
    unsigned int m_pinTag;
	int	m_pinIndex;
	bool m_isMuxed;
	unsigned int m_muxedTag;

	// Must be called from VCDChanMapData only, pinList must contain pins from
	// chanMap, calls ReadTSets to read TSetData.
	VCDPinData(VCDPatternData* patternData, short site, short brdNum, short pinNum, int pinIndex);
	void AssignVarName(int pinIndex, const char *pinName = NULL);

//	void WriteValueChange(ostream& out);
	void LinkMuxedPins(VCDPatternData *patternData);
	void SetInitialValues(unsigned short hramValue);
	int Site() {return (m_pinTag & PIN_TAG_SITE_MASK) >> PIN_TAG_SITE_SHIFT;}

	~VCDPinData ();
private:
	VCDExportSession* m_session;
	VCDPatternData* m_patternData;

	char *m_drvVarName;
	char m_drvVarCode[10];
	string m_path;


	DDP_FORMAT m_format;
	DDP_CLOCK_SET m_clockSource;

	bool m_isStatic;
        unsigned short m_staticValue;

	VCDPinData *m_muxedPinData;

	unsigned short m_lastValue;
	unsigned short m_currentValue;

	unsigned short m_currentHRAMValue;
	unsigned short m_nextHRAMValue;

    VCDDrvState m_lastDrvState;
	VCDCmpState m_lastCmpState;

    VCDDrvState m_currentDrvState;
	VCDCmpState m_currentCmpState;

	bool m_isDriverOn;

	VCDTSetData *m_tsetDataList;

	bool EventAllowed(VCDEventType eventType);
    bool IsOddPin() { return m_pinTag & 0x1;}
	void CheckForStatic(DPCPinControl *dpcPin);
	void ValidateEdges(unsigned int n);

};

class VCDChanMapData {
public:
	VCDPinData*       *m_vcdPinData;

	VCDChanMapData(VCDPatternData *patternData, const ChannelMap* chanMap);

	void WriteValueChange(ostream& out);
	void LinkMuxedPins(VCDPatternData *patternData);
	VCDPinData* FindPinData(ULONG pinTag);
	unsigned short GetPinHRAMValue(unsigned int cycle, int pinIndex, int site);

	void SetInitialValues();

	~VCDChanMapData();
private:
	const ChannelMap  *m_channelMap;
	unsigned short    *m_hramPinData;
	int				  m_count;
	int				  m_oneSiteCount;
	string m_path;

	VCDExportSession* m_session;
	VCDPatternData* m_patternData;
};

class VCDPatternData {
private:
	VCDExportSession* m_session;

	VCD_EXPORT_STATUS	m_status;
// 	
	Pattern				*m_pattern;
	VCDChanMapData*		*m_chanMapData;
	DDP_HRAM_RECORD		*m_hramSeqData;

	double				*m_t0Values;
	double				*m_c0Values;
	unsigned short		*m_t0Divisors;
	unsigned short		*m_c0Divisors;

	VCDDrvState			m_lastT0Value;
	VCDDrvState			m_lastC0Value;
	int					m_lastTSet;
	unsigned int		m_lastCycle;
	unsigned int		m_lastVector;

	const VectorBlock *m_lastVectorBlock;
	const ExtMicroCodeList *m_lastExtMicroCodeList;

	VCDDrvState			m_currentT0Value;
	VCDDrvState			m_currentC0Value;
	int					m_currentTSet;
	unsigned int		m_currentCycle;
    unsigned int		m_currentCycleNo; // can be different from m_currentCycle for "last block" mode
	int					m_nextHRAMRecordNo;
	int					m_HRAMRecordNo;
        int       m_repeatCount;
	unsigned int		m_currentVector;
	char				*m_currentVectorLabel;
	int					m_currentVectorOffset;

	double				m_currentTime;

	char				m_cycleVarCode[10];
	char				m_vectorVarCode[10];
	char				m_vectorLabelVarCode[10];
	char				m_c0VarCode[10];
	char				m_t0VarCode[10];
	char				m_tsetVarCode[10];
	char				m_statusVarCode[10];
	char				m_statusVarName[64];
	string m_path;

	int					m_count;


	void WriteValueChange(ostream& out);
	void SetInitialValues();

	BOOL GetValidHRAMSettings();
	double VCDGetC0DriveTime(void){ return m_MCPeriod;}
	double VCDGetT0DriveTime(void){ return m_MCPeriod;}
public:
	int					m_hcount;
	int					m_lastHRAMRec; // record where pattern execution was stopped
	int					m_hstart;
	BOOL				m_hrollover;
	int					m_tsetCount;
    DDP_HRAM_DATA_MODE  m_dataMode;
	

	double				m_MCPeriod;
	double				m_c0DriveTime;
	double				m_t0DriveTime;

	DsqSys*				m_dsq;

	// This constructor reads pinmaps from the PatternLabel,
	// creates array of VCDChamMapData objects, which, in turn
	// read and create VCDPinData objects for each pin.
	VCDPatternData(DsqSys* dsq, VCDExportSession* session);

    
	STISTATUS WriteVCDFile(ostream& out);

	const Pattern* GetPattern() const {return m_pattern;} 
	bool FindMultiplexPair(unsigned int pinValue, VCDPinData*& pinMapData, /*int &pinIndex, */unsigned int &muxedValue) const;
	void LinkMuxedPins();

	VCDExportSession* GetSession() const {return m_session;}
	BOOL IsSlotValid(short slot);
	VCD_EXPORT_STATUS	Status() {return m_status;}

	~VCDPatternData();

};


/*
STISTATUS DdpVCDPrintToStream(ostream& out_stream, ostream* sav_stream)
{
	STISTATUS returnCode = STISTATUS_OK;
	Pattern *pattern;
	PatternFile *curPatternFile = (PatternFile*)dsqInstance->pList.CurPatternFile();

	if(!curPatternFile || !(pattern = curPatternFile->GetPattern())) {
		errorCode = DDP_ERROR_PATTERN_NOT_LOADED;
		if (m_ErrorHandler) m_ErrorHandler ( errorCode, "DdpVCDReadTimingSets", "");
		return STISTATUS_ERROR;
	}
	
	int src;
	double freq;
	GetShadowMasterClock(dsqInstance->BaseBoard()->GetSlotNum(), &src, &freq);
	MCPeriod = 1 / freq;
//	MCPeriod = GetMClockPeriod() * 1e-9;
	c0DriveTime = VCDGetC0DriveTime(); 
	t0DriveTime = VCDGetT0DriveTime(); 
	VCDSetTimeScale();

	try {
		VCDPatternData patternData(pattern);
		returnCode = patternData.WriteVCDFile(out_stream);
		if (returnCode == STISTATUS_OK && sav_stream)
			returnCode = patternData.WriteSavFile(*sav_stream);
	}
	catch (bad_alloc) {
		errorCode = DDP_ERROR_DUMP_MEMORY_ALLOCATION_FAILED;
		if (m_ErrorHandler) m_ErrorHandler ( errorCode, "DdpVCDPrintToStream", "");
		returnCode = STISTATUS_ERROR;
	}
	catch (...) {
		errorCode = DDP_ERROR;
		if (m_ErrorHandler) m_ErrorHandler ( errorCode, "DdpVCDPrintToStream", "");
		returnCode = STISTATUS_ERROR;
	}
	return returnCode;
}
*/




//// VCDPinData
VCDPinData::VCDPinData(VCDPatternData* patternData, short site, short brdNum, short pinNum, int pinIndex)
: m_path(""), m_drvVarName(NULL)
{
	m_patternData = patternData;
	m_session = patternData->GetSession();

	DPCPinControl *dpcPin;

	m_session->GetNextPinVarCode(m_drvVarCode);
//	sprintf(m_drvVarCode, "D%d", pinCounter);

	m_isMuxed = false;
	m_muxedTag = 0xFFFFFFFF;
	m_muxedPinData = NULL;
    m_pinTag = (site<<PIN_TAG_SITE_SHIFT) + (brdNum<<PIN_TAG_BRD_SHIFT) + (pinNum<<PIN_TAG_PIN_SHIFT);
	m_pinIndex = pinIndex;

	dpcPin = dpcInstance[brdNum]->Dpin(pinNum-1);

	CheckForStatic(dpcPin);

	m_format = dpcPin->GetShadowFormat();
	m_clockSource = dpcPin->GetShadowClock();

	m_tsetDataList = new VCDTSetData [m_patternData->m_tsetCount];
	for (int n = 0; n < m_patternData->m_tsetCount; n++) {
		dpcPin->GetShadowTimingValues(n,DDP_DRIVE, &m_tsetDataList[n].m_edges[EVENT_DRV_START],&m_tsetDataList[n].m_edges[EVENT_DRV_END]);
		dpcPin->GetShadowTimingValues(n,DDP_HIZ, &m_tsetDataList[n].m_edges[EVENT_HIZ_START], &m_tsetDataList[n].m_edges[EVENT_HIZ_END]);
		dpcPin->GetShadowTimingValues(n,DDP_COMPARE, &m_tsetDataList[n].m_edges[EVENT_CMP_START], &m_tsetDataList[n].m_edges[EVENT_CMP_END]);		
		ValidateEdges(n);

		m_tsetDataList[n].m_c0Period = m_patternData->m_MCPeriod * (m_patternData->m_dsq->Control()->GetShadowC0Divisor(n) + 1);
		m_tsetDataList[n].m_t0Divisor = m_patternData->m_dsq->Control()->GetShadowT0Divisor(n) + 1;			m_tsetDataList[n].m_t0Period = m_tsetDataList[n].m_c0Period * m_tsetDataList[n].m_t0Divisor;

	}
}

VCDPinData::~VCDPinData ()
{
	if (m_drvVarName) 
		delete m_drvVarName;
	if (m_tsetDataList)
	    delete m_tsetDataList;
}

void VCDPinData::CheckForStatic(DPCPinControl *dpcPin)
{
	if (dpcPin->GetShadowPinControl(DDP_DRIVER_OFF)) {
		m_isStatic = true;

		m_lastValue = VCD_UNKNOWN; // last value will be ignored
		m_currentValue = VCD_HIZ;  // will replace the last value at t=0ns and will be written to file
		m_staticValue = VCD_HIZ;

		m_lastDrvState = VCD_DRIVE_UNKNOWN;
		m_currentDrvState = VCD_DRIVE_HIZ;

		m_lastCmpState = VCD_CMP_UNKNOWN;
		m_currentCmpState = VCD_CMP_UNKNOWN;
	}
	else {
		if (dpcPin->GetShadowPinControl(DDP_DATA_LOW)) {
			m_isStatic = true;

			m_lastValue = VCD_UNKNOWN; // last value will be ignored
			m_currentValue = VCD_0;  // will replace the last value at t=0ns and will be written to file
			m_staticValue = VCD_0;

			m_lastDrvState = VCD_DRIVE_UNKNOWN;
			m_currentDrvState = VCD_DRIVE_0;

			m_lastCmpState = VCD_CMP_UNKNOWN;
			m_currentCmpState = VCD_CMP_UNKNOWN;
		}
		else {
		if (dpcPin->GetShadowPinControl(DDP_DATA_HIGH)) {
			m_isStatic = true;

			m_lastValue = VCD_UNKNOWN; // last value will be ignored
			m_currentValue = VCD_1;  // will replace the last value at t=0ns and will be written to file
			m_staticValue = VCD_1;

			m_lastDrvState = VCD_DRIVE_UNKNOWN;
			m_currentDrvState = VCD_DRIVE_1;

			m_lastCmpState = VCD_CMP_UNKNOWN;
			m_currentCmpState = VCD_CMP_UNKNOWN;
		}
		else {
			m_isStatic = false;
			m_staticValue = VCD_UNKNOWN;

			// driver and comparator state variables will be initialized 
			// in SetInitialValues(), called from ProcessEven() on VCD_INITIALIZE event
		}
		}
	}
}

void VCDPinData::ValidateEdges(unsigned int n)
{
	for (VCDEventType eventType = FIRST_PIN_EVENT; eventType <= LAST_PIN_EVENT; eventType = VCDEventType(eventType + 1)) {
		if (m_tsetDataList[n].m_edges[eventType] < MIN_VALID_EDGE)
			m_tsetDataList[n].m_edges[eventType] = MIN_VALID_EDGE;
		
		if (m_tsetDataList[n].m_edges[eventType] > MAX_VALID_EDGE)
			m_tsetDataList[n].m_edges[eventType] = MAX_VALID_EDGE;
	}
}

void VCDPinData::LinkMuxedPins(VCDPatternData *patternData)
{
	short brdNum = (short)(m_pinTag&PIN_TAG_BRD_MASK)>>PIN_TAG_BRD_SHIFT;
	short pin_no = (short)(m_pinTag&PIN_TAG_PIN_MASK)>>PIN_TAG_PIN_SHIFT;
	DPCPinControl *dpcPin = dpcInstance[brdNum]->Dpin(pin_no-1);

//  multiplexed pins should be paired after all objects are created...
	if (dpcPin->GetShadowMultiplexStatus()) {
		m_isMuxed = true;
		if (!patternData->FindMultiplexPair(m_pinTag, m_muxedPinData, m_muxedTag)) {
		    char buff[50];
		    errorCode = DDP_ERROR_CHANNEL_NUMBER;
		    sprintf(buff, "brd %lu chan %lu no mux pair", (m_pinTag & PIN_TAG_BRD_MASK)>>PIN_TAG_BRD_SHIFT, (m_pinTag & PIN_TAG_PIN_MASK)>>PIN_TAG_PIN_SHIFT);
		    if (m_ErrorHandler) m_ErrorHandler ( errorCode, "VCDPatternData::FindMultiplexPair", buff );
		    throw std::exception();
		}
	}
}

void VCDPinData::AssignVarName(int pinIndex, const char *pinName)
{
	if (m_drvVarName)
		delete m_drvVarName;

	if (pinName && *pinName) {
		m_drvVarName = new char[strlen(pinName)+1];
		strcpy(m_drvVarName, pinName);
	}
	else {
		m_drvVarName = new char[5];
		sprintf(m_drvVarName, "%d", pinIndex);
	};
}


void VCDPinData::SetInitialValues(unsigned short hramValue)
{
	m_nextHRAMValue = hramValue; // will overwrite m_currentHRAMValue on the first T0 tick

	if (m_isStatic) {
		// Initialization should have been done in CheckForStatic() 
		// which is called from constructor. Do nothing here
		return ;
	}
	else {
	    if (m_isMuxed && !IsOddPin()) {
		        m_lastValue = VCD_UNKNOWN; // so that we can output a message that pin is multiplexed
			m_currentValue = VCD_M;
			m_lastCmpState = VCD_CMP_M;
			m_currentCmpState = VCD_CMP_M;
		}
		else {
			m_lastValue = VCD_UNKNOWN;
			m_currentValue = VCD_UNKNOWN;
			m_lastCmpState = VCD_CMP_UNKNOWN;
			m_currentCmpState = VCD_CMP_UNKNOWN;
		}

		m_lastDrvState = VCD_DRIVE_UNKNOWN;
		m_currentDrvState = VCD_DRIVE_UNKNOWN;
		m_isDriverOn = true;
	}

}


/*
static void VCDWriteDrvState(VCDDrvState value, const char *varCode, ostream& out)
{
    switch (value) {
	case VCD_DRIVE_1:
		out<<"1"<<varCode<<endl;
		break;
	case VCD_DRIVE_0:
		out<<"0"<<varCode<<endl;
		break;
	case VCD_DRIVE_HIZ:
		out<<"z"<<varCode<<endl;
		break;
	default:
		out<<"x"<<varCode<<endl;
	}
}

static void VCDWriteCmpState(VCDCmpState value, const char *varCode, ostream& out)
{
	switch (value) {
	case VCD_CMP_L:
		out<<"sL "<<varCode<<endl;
		break;
	case VCD_CMP_H:
		out<<"sH "<<varCode<<endl;
		break;
	case VCD_CMP_V:
		out<<"sV "<<varCode<<endl;
		break;
	case VCD_CMP_M:
		out<<"sM "<<varCode<<endl;
		break;
	case VCD_CMP_T:
		out<<"sT "<<varCode<<endl;
		break;
	default:
		out<<"sX "<<varCode<<endl;
	}
}

static void VCDWriteIntValue(const unsigned int value, const char *varCode, ostream& out)
{
	sprintf(g_buff, "s%d %s\n", value, varCode);
    out << g_buff;
}
*/
/*
static void VCDWriteVectorLabel(const char *vLabel, const int offset, const char *varCode, ostream& out)
{
    if (offset)
		out << "s" << vLabel << ":" << offset << " " << varCode << endl;
	else
		out << "s" << vLabel << " " << varCode << endl;
}
*/
//// VCDChanMapData
VCDChanMapData::VCDChanMapData(VCDPatternData *patternData, const ChannelMap* chanMap)
	: m_vcdPinData(NULL), m_hramPinData(NULL), m_path(""), m_channelMap(chanMap),
	  m_patternData(patternData)
{
	m_session = patternData->GetSession();

	VPinList chanList = VPinList ( chanMap->Name() );
	if ( !chanList )  {
		errorCode = DDP_ERROR_CHANNEL_MAP_NAME;
		if (m_ErrorHandler) m_ErrorHandler ( errorCode, "VCDChanMapData", chanMap->Name() );
		throw e_invalid_chan_map();
	}

    short currentSite = chanList.site;
	m_count = 0;
	m_oneSiteCount = 0;
	if (chanList) {
	    do {
			if (chanList.site != currentSite) {
			    m_oneSiteCount = 0;
			    currentSite = chanList.site;
			}
			m_oneSiteCount++;

			if (m_session->IsSelectedForExport(chanList.site) && patternData->IsSlotValid(chanList.slot)) {
				m_count++;
			}
	    } while(++chanList);
	}

	if (m_count) {
	    m_vcdPinData = new VCDPinData* [m_count];

	    chanList.Reset();
	    int i = 0;
	    int pinIndex = 0;
	    do {
		if (chanList.site != currentSite) {
		    pinIndex = 0;
		    currentSite = chanList.site;
		}
		
		if (m_session->IsSelectedForExport(chanList.site) && patternData->IsSlotValid(chanList.slot)) {
			m_vcdPinData[i] = new VCDPinData(patternData, chanList.site, chanList.slot, chanList.chan, pinIndex);
			m_vcdPinData[i]->AssignVarName(m_oneSiteCount - pinIndex - 1);
			i++;
			pinIndex++;
		}
	    } while(++chanList);

	    m_count = i;
	    if (1 == m_oneSiteCount) {
		for (i = 0; i < m_count; i++)
		    m_vcdPinData[i]->AssignVarName(0, chanMap->Name());
	    }
	    // in DPC HRAM each channel need 4 bits to store, so 5 channels need 20 bits => 2 unsigned short
	    // also, data is returned for all enabled sites, even if not needed.
	    int size = ((m_oneSiteCount - 1)/4 + 1)*VPinMap::MaxSite(); 

	    m_hramPinData = new unsigned short [size * patternData->m_hcount];
	    DdpHRAMReadPinData( chanMap->Name(), m_hramPinData, patternData->m_hstart, patternData->m_hcount );
	}
}

VCDChanMapData::~VCDChanMapData()
{
        if (m_hramPinData)
            delete m_hramPinData;

	if (m_vcdPinData) {
	    for (int i=0; i<m_count; i++) {
		delete m_vcdPinData[i];
	    }

	    delete m_vcdPinData;
	}
}

void VCDChanMapData::SetInitialValues()
{
	unsigned short hramValue;

	for (int i = 0; i < m_count; i++) {
		hramValue = GetPinHRAMValue(0, m_vcdPinData[i]->m_pinIndex, m_vcdPinData[i]->Site());
		m_vcdPinData[i]->SetInitialValues(hramValue);	
	}
}


unsigned short VCDChanMapData::GetPinHRAMValue(unsigned int recordNo, int pinIndex, int site)
{
	// HRAM data has 4 bis per pin, hence 4 pins per array element
	// each HRAM cycle starts at its own element. For chan map {16..3} 
	// the order of data for pins would
	// [13 14 15 16] [9 10 11 12] [5 6 7 8] [x x 3 4]

	unsigned short result;

	int siteOffset = ((m_oneSiteCount+3)>>2) * m_patternData->m_hcount * (site-1);
	int cycleAddr = ((m_oneSiteCount+3)>>2)*recordNo; // start address for cycle chunk
	int wordOffset = (m_oneSiteCount-pinIndex-1)>>2; // pinIndex is zero-based
	int shift = ((m_oneSiteCount-pinIndex-1) & 0x3) << 2;
	unsigned short mask = 0xf << shift;

	result = (m_hramPinData[siteOffset+cycleAddr+wordOffset] & mask) >> shift;

	return result;
}


/*
void VCDChanMapData::WriteValueChange(ostream& out)
{
    for (int i=0; i<m_count; i++)
		m_vcdPinData[i]->WriteValueChange(out);
}
*/
void VCDChanMapData::LinkMuxedPins(VCDPatternData *patternData)
{
    for (int i=0; i<m_count; i++)
		m_vcdPinData[i]->LinkMuxedPins(patternData);
}

VCDPinData* VCDChanMapData::FindPinData(ULONG pinTag)
{
    for (int i=0; i<m_count; i++)
		if (m_vcdPinData[i]->m_pinTag == pinTag)
			return m_vcdPinData[i];
	return NULL;
}


//// VCDPatternData
VCDPatternData::VCDPatternData(DsqSys* dsq, VCDExportSession* session)
: m_path("")
{
	m_chanMapData = NULL;
	m_hramSeqData = NULL;
	m_t0Values = NULL;
	m_c0Values = NULL;
	m_t0Divisors = NULL;
	m_c0Divisors = NULL;
	m_lastVectorBlock = NULL;
	m_lastExtMicroCodeList = NULL;
	m_currentVectorLabel = NULL;
	m_currentVectorOffset = 0;
	m_c0DriveTime = 0.0; 
	m_t0DriveTime = 0.0; 
	m_MCPeriod = 99.0;

	m_tsetCount = 0;
	m_count = 0;

	m_dsq = dsq;
	m_session = session;
	dsqInstance = dsq; // for DDP utility calls, such as GetHRAMSetup, etc.

	int dsqSlotNum = m_dsq->BaseBoard()->GetSlotNum();
	sprintf(m_cycleVarCode, "C%d", dsqSlotNum / OEM_TESTHEAD_SLOTS);
	sprintf(m_vectorVarCode, "V%d", dsqSlotNum / OEM_TESTHEAD_SLOTS);
	sprintf(m_vectorLabelVarCode, "L%d", dsqSlotNum / OEM_TESTHEAD_SLOTS);
	sprintf(m_c0VarCode, "c%d", dsqSlotNum / OEM_TESTHEAD_SLOTS);
	sprintf(m_t0VarCode, "t%d", dsqSlotNum / OEM_TESTHEAD_SLOTS);
	sprintf(m_tsetVarCode, "T%d", dsqSlotNum / OEM_TESTHEAD_SLOTS);
	sprintf(m_statusVarCode, "S%d", dsqSlotNum / OEM_TESTHEAD_SLOTS);
	sprintf(m_statusVarName, "Cage_%d_status", dsqSlotNum / OEM_TESTHEAD_SLOTS);

	dsqInstance = m_dsq; // for DDP utility calls, such as GetHRAMSetup, etc.
	if (DdpBurstInProgress(NULL)) {
		m_status = VCD_BURST_IN_PROGRESS;
		return ;
	}

	if (!GetValidHRAMSettings()) {
	  // m_status is set by GetValidHRAMSettings
		return ;
	}

	PatternFile *curPatternFile = (PatternFile*)m_dsq->pList.CurPatternFile();

	if(!curPatternFile || !(m_pattern = curPatternFile->GetPattern())) {
		errorCode = DDP_ERROR_PATTERN_NOT_LOADED;
		if (m_ErrorHandler) m_ErrorHandler ( errorCode, "DdpVCDReadTimingSets", "");
		m_status = VCD_PATTERN_NOT_LOADED;
		return ;
	}
	
	int src;
	double freq;
	GetShadowMasterClock(dsqSlotNum, &src, &freq);
	m_MCPeriod = 1 / freq;

	m_c0DriveTime = VCDGetC0DriveTime(); 
	m_t0DriveTime = VCDGetT0DriveTime(); 

	m_tsetCount = m_pattern->NumTimingSets();
	m_count = m_pattern->NumPatternLabelChannelMaps();

	const ChannelMapList *chanMapList = m_pattern->GetPatternLabelChannelMapList();

	m_chanMapData = new VCDChanMapData* [m_count];

	int invalid_count = 0;
	for (int i=0; i < m_count; i++) {
	    try {
			m_chanMapData[i-invalid_count] = new VCDChanMapData(this, chanMapList->GetAtChannelMap(i));
	    }
	    catch (e_invalid_chan_map const&) {
			invalid_count++;
	    }
	}
	m_count -= invalid_count;

	LinkMuxedPins();
	m_hramSeqData = new DDP_HRAM_RECORD [m_hcount];

	dsqInstance = m_dsq; // for DDP utility calls, such as GetHRAMSetup, etc.
	if (DdpHRAMReadSeqData( m_hramSeqData, m_hstart, m_hcount ) != m_hcount) {
		delete []m_hramSeqData;
		m_hramSeqData = NULL;
		m_status = VCD_HRAM_DATA_ERROR;
		return ;
	}

	m_t0Values = new double [m_tsetCount];
	m_c0Values = new double [m_tsetCount];
	m_t0Divisors = new unsigned short [m_tsetCount];
	m_c0Divisors = new unsigned short [m_tsetCount];

	for (int n = 0; n < m_tsetCount; n++) {
		m_t0Divisors[n] = m_dsq->Control()->GetShadowT0Divisor(n) + 1;
		m_c0Divisors[n] = m_dsq->Control()->GetShadowC0Divisor(n) + 1;
		m_c0Values[n] = m_MCPeriod * m_c0Divisors[n];
		m_t0Values[n] = m_c0Values[n] * m_t0Divisors[n];
	}

	SetInitialValues();
	m_status = VCD_OK;
}

BOOL VCDPatternData::IsSlotValid(short slot)
{
	//TO DO: should return TRUE if dsq for slot is slave and m_dsq is master
	return DsqList::IsInCage(slot, m_dsq);
}


VCDPatternData::~VCDPatternData()
{
        if (m_chanMapData) {
	    for (int i=0; i<m_count; i++) {
		delete m_chanMapData[i];
	    }
	    delete m_chanMapData;
	}

	if (m_hramSeqData)
	    delete m_hramSeqData;

	if (m_t0Values)
	    delete m_t0Values;
	if (m_c0Values)
	    delete m_c0Values;
	if (m_t0Divisors)
	    delete m_t0Divisors;
	if (m_c0Divisors)
	    delete m_c0Divisors;
}


void VCDPatternData::SetInitialValues()
{
	//TO DO: check for multi dsq changes
	m_lastT0Value = VCD_DRIVE_UNKNOWN;
	m_lastC0Value = VCD_DRIVE_UNKNOWN;
	m_currentTime = 0.0;
	m_currentCycle = 0;
	m_currentCycleNo = m_hramSeqData[0].cycleCount - 1;
	m_HRAMRecordNo = 0;
	m_nextHRAMRecordNo = 0;
	m_repeatCount = -1;
	m_currentVector = 0;
	m_currentVector = m_hramSeqData[0].vecNumber;
	m_currentVectorLabel = m_hramSeqData[0].vecLabel;
	m_currentVectorOffset = m_hramSeqData[0].offset;
	m_lastCycle = 0xFFFFFFFF;
	m_lastVector = 0xFFFFFFFF;
	m_lastTSet = -1;
	
	m_currentT0Value = VCD_DRIVE_UNKNOWN;
	m_currentC0Value = VCD_DRIVE_UNKNOWN;

	for (int i=0; i < m_count; i++) 
		m_chanMapData[i]->SetInitialValues();
}

BOOL VCDPatternData::GetValidHRAMSettings()
{
    DDP_HRAM_STORAGE_MODE storageMode;
    DDP_HRAM_STORE_TYPE   storeType;
	int					 count;
	int					 fcount;

	dsqInstance = m_dsq;
	DdpGetHRAMSetup (&storageMode, &m_dataMode, &storeType, &m_hrollover, &count, &fcount);

	if (storeType != DDP_HRAM_STORE_ALL) {
		errorCode = DDP_ERROR_HRAM_INVALID_MODE;
		if (m_ErrorHandler) 
			m_ErrorHandler ( errorCode, "VCDPatternData::GetValidHRAMSettings", "");
		m_status = VCD_HRAM_CAPTURE_FAILS;
		return FALSE;
	}

	if (m_hrollover) {
		m_hcount = 32*1024;
		if (storageMode == DDP_HRAM_LAST) {
			// make sure we do the very last waveLength cycles
			if (m_hcount > m_session->m_waveLength) {
				m_hstart = -m_session->m_waveLength;
				m_hcount = m_session->m_waveLength;
			}
			else
			    m_hstart = 0;
		}
		else {
			m_hstart = 0;
			if (m_hcount > m_session->m_waveLength)
				m_hcount = m_session->m_waveLength;
		}
		m_lastHRAMRec = m_hcount;
	}
	else {
	        dsqInstance = m_dsq;
		m_hcount = DdpHRAMCounter();
		if (m_hcount > m_session->m_waveLength)
			m_hcount = m_session->m_waveLength;
		m_hstart = 0;
	}

	if (!m_hcount) {
		errorCode = DDP_ERROR_HRAM_INVALID_MODE;
		if (m_ErrorHandler) 
			m_ErrorHandler ( errorCode, "VCDPatternData::GetValidHRAMSettings", "");
		m_status = VCD_HRAM_EMPTY;
		return FALSE;
	}

	return TRUE;
}


bool VCDPatternData::FindMultiplexPair(ULONG pinTag, VCDPinData*& muxedPinData, ULONG &muxedTag) const
{
	short pinNum = (short)pinTag&PIN_TAG_PIN_MASK >> PIN_TAG_PIN_SHIFT;
	short muxedPinNum = (pinNum%2)?pinNum+1:pinNum-1;

	muxedTag = (pinTag&~PIN_TAG_PIN_MASK) | (muxedPinNum<<PIN_TAG_PIN_SHIFT);
	muxedPinData = NULL;

	for (int i=0; i<m_count; i++){
		if (muxedPinData = m_chanMapData[i]->FindPinData(muxedTag))
			return true;
	}

	return false;
}

void VCDPatternData::LinkMuxedPins()
{
	for (int i=0; i<m_count; i++)
		m_chanMapData[i]->LinkMuxedPins(this);
}

//// VCDEventSequence


/*
void VCDExportSession::AddEvents(double endTime)
{
	for (int i = 0; i < m_count; i++)
		m_patternData[i]->AddEvents(endTime, m_eventSequence);
}
*/


VCDExportSession::VCDExportSession(int waveLength, ULONG siteMask, 
								   const char *fileName, BOOL createLayout, const char *layoutFile) :
	m_waveLength(waveLength), m_siteMask(siteMask),
	m_fileName(NULL), m_layoutFile(NULL), m_createLayout(createLayout), m_maxT0Period(0.0),
	m_cagePerSiteMapping(FALSE)
{
	m_errorMessage[0] = '\0';
	for (int i = 0; i < OEM_CAGES; i++)
		m_cageToSite[i] = -1;

	char *fileExtensionPos;
	if (fileName) {
		m_fileName = new char [strlen(fileName)+strlen(VCD_FILE_EXT)+1];
		strcpy(m_fileName, fileName);
		
		// make sure the file has .svcd extension
		fileExtensionPos = strstr(m_fileName, VCD_FILE_EXT);
		if (!fileExtensionPos) 
			strcat(m_fileName, VCD_FILE_EXT);
	}
	else {
		char tempDir[512];
		GetTempDir(tempDir);
		m_fileName = new char [strlen(tempDir)+strlen(VCD_DEFAULT_FILE_NAME)+strlen(VCD_FILE_EXT)+1];
		strcpy(m_fileName, tempDir);
		strcat(m_fileName, VCD_DEFAULT_FILE_NAME);
		strcat(m_fileName, VCD_FILE_EXT);
	}

	if (layoutFile) {
		m_layoutFile = new char [strlen(layoutFile)+1];
		strcpy(m_layoutFile, layoutFile);
	}
	else {
		m_layoutFile = new char [strlen(m_fileName)+1];
		strcpy(m_layoutFile, m_fileName);
		fileExtensionPos = strstr(m_layoutFile, VCD_FILE_EXT);
		strcpy(fileExtensionPos, LAYOUT_FILE_EXT);
	}


	for (int i = 0; i < OEM_CAGES; i++)
		m_patternData[i] = NULL;

	m_currentTickNo = 0;
}


VCDExportSession::~VCDExportSession()
{

	if (m_fileName)
		delete m_fileName;

	if (m_layoutFile)
		delete m_layoutFile;

	for (int i = 0; i < OEM_CAGES; i++)
		if (m_patternData[i])
			delete m_patternData[i];
}


void VCDExportSession::GetNextPinVarCode(char* code)
{
	//spr:161388 - Klocwork (ABV.MEMBER)
	snprintf(code, sizeof(code), "D%d", m_pinCounter++);
	//sprintf(code, "D%d", m_pinCounter++);
}


VCDRecord::VCDRecord (unsigned int tickNo, const char* data) : 
	m_tickNo(tickNo), m_nextRec(NULL)
{
	m_ddata = new char[strlen(data) + 1];
	strcpy(m_ddata, data);
	m_data[0] = '\0';
}

VCDRecord::VCDRecord (unsigned int tickNo, const VCDDrvState value, const char *varCode) : 
  m_tickNo(tickNo), m_nextRec(NULL), m_ddata(NULL)
{
    switch (value) {
	case VCD_DRIVE_1:
		sprintf(m_data, "1%s\n", varCode);
		break;
	case VCD_DRIVE_0:
		sprintf(m_data, "0%s\n", varCode);
		break;
	case VCD_DRIVE_HIZ:
		sprintf(m_data, "z%s\n", varCode);
		break;
	default:
		sprintf(m_data, "x%s\n", varCode);
	}

}

VCDRecord::VCDRecord (unsigned int tickNo, const VCDCmpState value, const char *varCode) : 
  m_tickNo(tickNo), m_nextRec(NULL), m_ddata(NULL)
{
	switch (value) {
	case VCD_CMP_L:
		sprintf(m_data, "sL %s\n", varCode);
		break;
	case VCD_CMP_H:
		sprintf(m_data, "sH %s\n", varCode);
		break;
	case VCD_CMP_V:
		sprintf(m_data, "sV %s\n", varCode);
		break;
	case VCD_CMP_M:
		sprintf(m_data, "sM %s\n", varCode);
		break;
	case VCD_CMP_T:
		sprintf(m_data, "sT %s\n", varCode);
		break;
	default:
		sprintf(m_data, "sX %s\n", varCode);
	}

}

VCDRecord::VCDRecord (unsigned int tickNo, const unsigned short value, const char *varCode) : 
  m_tickNo(tickNo), m_nextRec(NULL), m_ddata(NULL)
{
	switch (value) {
	case VCD_0: case VCD_F0:
		sprintf(m_data, "0%s\n", varCode);
		break;
	case VCD_1: case VCD_F1:
		sprintf(m_data, "1%s\n", varCode);
		break;
	case VCD_L:
		sprintf(m_data, "L%s\n", varCode);
		break;
	case VCD_H:
		sprintf(m_data, "H%s\n", varCode);
		break;
	case VCD_T:
		sprintf(m_data, "M%s\n", varCode);
		break;
	case VCD_M: case VCD_FM:
		sprintf(m_data, "D%s\n", varCode);
		break;
	case VCD_V:
		sprintf(m_data, "V%s\n", varCode);
		break;
	//fails:
	
	case VCD_FL:
		sprintf(m_data, "l%s\n", varCode);
		break;
	case VCD_FH:
		sprintf(m_data, "h%s\n", varCode);
		break;
	case VCD_FT:
		sprintf(m_data, "m%s\n", varCode);
		break;
	case VCD_FV:
		sprintf(m_data, "v%s\n", varCode);
		break;
	case VCD_HIZ:
		sprintf(m_data, "Z%s\n", varCode);
		break;
	default:
		sprintf(m_data, "X%s\n", varCode);
	}
}

VCDRecord::VCDRecord (unsigned int tickNo, const unsigned int value, const char *varCode) : 
  m_tickNo(tickNo), m_nextRec(NULL), m_ddata(NULL)
{
	sprintf(m_data, "s%lu %s\n", value, varCode);
}

VCDRecord::VCDRecord (unsigned int tickNo, const char *value, const char *varCode) : 
	m_tickNo(tickNo), m_nextRec(NULL)
{
	m_ddata = new char[strlen(value) + strlen(varCode) + 5];
	sprintf(m_ddata, "s%s %s\n", value, varCode);
	m_data[0] = '\0';
}

VCDRecord::VCDRecord (unsigned int tickNo, const char *vLabel, const int offset, const char *varCode) : 
	m_tickNo(tickNo), m_nextRec(NULL)
{
    if (offset) {
		m_ddata = new char[strlen(vLabel) + strlen(varCode) + 15];
		sprintf(m_ddata, "s%s:%d %s\n", vLabel, offset, varCode);
		m_data[0] = '\0';
	}
	else {
		m_ddata = new char[strlen(vLabel) + strlen(varCode) + 5];
		sprintf(m_ddata, "s%s %s\n", vLabel, varCode);
		m_data[0] = '\0';
	}
}

VCDRecord::~VCDRecord()
{
	if (m_ddata)
		delete m_ddata;
}


