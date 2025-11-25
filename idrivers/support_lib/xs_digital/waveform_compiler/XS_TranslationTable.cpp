#include "XS_WFCompiler.h"

using namespace XS;

static const char *XS_TypeName = "XS";

static const char *GetEdgeTypeName(MSD_EdgeType etype)
{
    switch(etype) {
	case MSD_ET_DriveData:		return "DriveData";
	case MSD_ET_DriveReturn:	return "DriveReturn";
	case MSD_ET_DrivePrecede: 	return "DrivePrecede";
	case MSD_ET_DriveData2:		return "DriveData2";
	case MSD_ET_DriveIOStart:	return "DriveIOStart";
	case MSD_ET_DriveIOReturn:	return "DriveIOReturn";
	case MSD_ET_CompareIOStart:	return "CompareIOStart";
	case MSD_ET_CompareIOReturn:	return "CompareIOReturn";
	case MSD_ET_CompareData:	return "CompareData";
	case MSD_ET_CompareClose:	return "CompareClose";
	case MSD_ET_Unknown:
	default:
	    return "Unknown";
    }
}

WaveformData::
WaveformData() : UTL_BaseWaveformData(), EdgeTypes(), NData(0)
{
}

WaveformData::
WaveformData(const WaveformData &ot) : UTL_BaseWaveformData(ot), EdgeTypes(ot.EdgeTypes), NData(ot.NData)
{
}

WaveformData::
~WaveformData()
{
}

bool WaveformData::
SetEvents(const UTL_StateType *Arr, const MSD_EdgeType *Evt, int num_events, int ndata, int lsmodes, IOModes iomode)
{
    EdgeTypes.clear();
    NData = 0;
    UTL_BaseWaveformData::AddEvents(Arr, num_events);
    int nevents = NumEvents();
    if (nevents >= 0) {
	NData = ndata;
	LSModes = lsmodes;
	IOMode = iomode;
	if (Evt != NULL) {
	    EdgeTypes.resize(nevents + 1, MSD_ET_Unknown);
	    for (int ii = 0; ii < nevents; ii++)
		EdgeTypes[ii + 1] = Evt[ii];
	}
	return true;
    }
    return false;
}


int WaveformData::
GetLSModes() const
{
    return LSModes;
}


MSD_EdgeType WaveformData::
GetEdgeType(int num) const
{
    if ((num > 0) && (num < EdgeTypes.size()))
	return EdgeTypes[num];
    return MSD_ET_Unknown;
}

static std::string xs_FormatEventString(const char *events)
{
    std::string ret;
    if (events != NULL) {
	int len = strlen(events);
    	char buff[4096];
        if (len > 0) {
            sprintf(buff, "%s", UTL_StateName(UTL_StateType(UTL_StateType(events[0]))));
            for (int ii = 1; ii < len; ii++) {
                strcat(buff, ", ");
                strcat(buff, UTL_StateName(UTL_StateType(events[ii])));
            }
        }
	ret = buff;
    }
    return ret;
}

void WaveformData::
DebugDump(FILE *fp, int indent) const
{
    char in_buff[128];
    memset(in_buff, ' ', sizeof(in_buff));
    in_buff[indent * 4] = '\0';
    int nevents = NumEvents();
    fprintf(fp, "%sXS Waveform: %d Events, NumData %d, IOMode %d, LSModes 0x%08X\n", in_buff, nevents, NData, IOMode, LSModes);
    in_buff[indent * 4] = ' ';
    in_buff[(indent + 1) * 4] = '\0';
        if (nevents > 0) {
        fprintf(fp, "%sEvents: %s\n", in_buff, xs_FormatEventString(GetEventString() + 1).c_str());
        fprintf(fp, "%sETypes: ", in_buff);
        for (int ii = 1; ii <= nevents; ii++)
            fprintf(fp, "%18s  ", GetEdgeTypeName(GetEdgeType(ii)));
        }
        else
            fprintf(fp, "%sEvents:\n%sETypes:", in_buff, in_buff);
    fprintf(fp, "\n");
}

// ***************************************************************************** 

struct xs_et_st_type {
    int edge_type;
    UTL_StateType state_type;
};

static xs_et_st_type DR_E2S[] = {
{	DR_Off,		UTL_DR_OFF },
{	DR_On,		UTL_DR_P },
{	DR_NoAction,		UTL_NO_STATE },
{	DR_Low,		UTL_DR_SET_L },
{	DR_High,		UTL_DR_SET_H },
{	DR_Data,		UTL_DR_SET_D },
{	DR_DataNot,		UTL_DR_SET_DNOT },
{	DR_Data2,		UTL_DR_D2 },
{	DR_Data2Not,		UTL_DR_D2_NOT },
{	DR_Data3,		UTL_DR_D3 },
{	DR_Data3Not,		UTL_DR_D3_NOT },
{	DR_OnLow,		UTL_DR_L },
{	DR_OnHigh,		UTL_DR_H },
{	DR_OnData,		UTL_DR_D },
{	DR_OnDataNot,	UTL_DR_DNOT },
};

static xs_et_st_type CP_E2S[] = {
{	CP_Off,		UTL_DR_OFF },
{	CP_On,		UTL_DR_P },
{	CP_NoAction,		UTL_NO_STATE },
{	CP_CELow,		UTL_CP_L },
{	CP_CEHigh,		UTL_CP_H },
{	CP_CEData,		UTL_CP_D },
{	CP_CEDataNot,	UTL_CP_DNOT },
{	CP_CEData2,		UTL_CP_D2 },
{	CP_CEData2Not,	UTL_CP_D2_NOT },
{	CP_CEData3,		UTL_CP_D3 },
{	CP_CEData3Not,	UTL_CP_D3_NOT },
{	CP_CEFloat,		UTL_CP_F },
{	CP_CEValid,		UTL_CP_FNOT },
{	CP_CWLow,		UTL_CP_OPEN_L },
{	CP_CWHigh,		UTL_CP_OPEN_H },
{	CP_CWData,		UTL_CP_OPEN_D },
{	CP_CWData2,		UTL_CP_OPEN_D2 },
{	CP_CWFloat,		UTL_CP_OPEN_F },
{	CP_CWValid,		UTL_CP_OPEN_FNOT },
{	CP_CWClose,		UTL_CP_CLOSE_D },
};

static int CountData(const UTL_StateType *events, int nevents)
{
    int ret = 0;
    if (events != NULL) {
	for (int ii = 0; ii < nevents; ii++) {
	    int dnum = UTL_DataNum(events[ii]);
	    if (dnum > 0) {
		if ((ret != dnum) && (ret != (dnum - 1)))
		    return -1;				// illegal order of data bits
		ret = dnum;
	    }
	}
    }
    return ret;
}

static bool ProcessEventTypes(bool is_drive, const UTL_StateType *events, int nevents, std::vector<MSD_EdgeType> &edgets)
{
    edgets.clear();
    edgets.resize(nevents, MSD_ET_Unknown);
    int ref = -2;
    for (int ii = 0; ii < nevents; ii++) {
	if (UTL_HasIO(events[ii])) {
	    if (events[ii] == UTL_DR_OFF)
	    	edgets[ii] = (is_drive) ? MSD_ET_DriveIOReturn : MSD_ET_CompareIOStart;
	    else
	    	edgets[ii] = (is_drive) ? MSD_ET_DriveIOStart : MSD_ET_CompareIOReturn;
 	}
	else if (is_drive) {
	    if (UTL_HasDrive(events[ii])) {
		int data_num = UTL_DataNum(events[ii]);
		if ((UTL_IsComplement(events[ii]) == false)) {
                    if (data_num > 0) {
		        edgets[ii] = (data_num == 2) ? MSD_ET_DriveData2 : MSD_ET_DriveData;
		        if (ref < 0)
			    ref = ii;
                    }
                    else if (ref < 0) {
                        edgets[ii] = MSD_ET_DriveData; 
			ref = ii;
                    }
                    else
                        edgets[ii] = MSD_ET_DriveReturn; 
		}
		else 
		    edgets[ii] = (ref < 0) ? MSD_ET_DrivePrecede : MSD_ET_DriveReturn;
	    }
	}
	else if (UTL_IsWindowEvent(events[ii])) {			// is compare window
	    if (events[ii] == UTL_CP_CLOSE_D) {
		if (ref != (ii - 1))
		    return false;		// invalid compare window ordering
		edgets[ii] = MSD_ET_CompareClose;
		ref = -2;			// so we can check that all opens have a close
	    }
	    else {
		if (ref >= 0)
		    return false;		// invalid compare window ordering
		ref = ii;
		edgets[ii] = MSD_ET_CompareData;
	    }
	}
	else if (UTL_HasCompare(events[ii])) {
	    if (ref >= 0)
		return false;			// invalid compare window ordering
	    edgets[ii] = MSD_ET_CompareData;
	}
    }
    return ((is_drive == false) && (ref >= 0)) ? false : true;
}

static void AddTTWaveform(bool is_drive, UTL_WaveformLib &lib, int *events, int nevents, std::map<int, UTL_StateType> &LU, int lsmodes, IOModes iomode)
{
    UTL_StateType states[20];
    for (int ii = 0; ii < nevents; ii++) {
	states[ii] = LU[events[ii]];
    }
    int num_data = CountData(states, nevents);
    if (num_data >= 0) {
	std::vector<MSD_EdgeType> edgets;
	if (ProcessEventTypes(is_drive, states, nevents, edgets)) {
    	    WaveformData *wf = new WaveformData();
    	    wf -> SetEvents(states, (edgets.size() > 0) ? &(edgets.at(0)) : NULL, nevents, num_data, lsmodes, iomode);
    	    lib.AddWaveform(*wf);
	}
    }
}

static UTL_WaveformLib *GenHWDrive(int hwtype, const char *user_name)
{
	// HW Drive has 4 low speed modes, Doff, Don, Drlow, Drhigh but only Don needs TranslationTable entries
	// Don has 4 markers, each with 15 event types:
	// 	NoAction, Off, On, Low, High, Data, DataNot, Data2, Data2Not, Data3, Data3Not, OnLow, OnHigh, OnData, OnDataNot
    UTL_WaveformLib *lib = new UTL_WaveformLib(UTL_DriveWFType);

    std::map<int, UTL_StateType> dr_map;
    for (int ii = 0; ii < sizeof(DR_E2S)/sizeof(DR_E2S[0]); ii++)
	dr_map[DR_E2S[ii].edge_type] = DR_E2S[ii].state_type;

    int lsmodes = 1 << LS_Pat4;
					// Do waveforms for IONone and IOOutput
    int events[4];
    AddTTWaveform(true, *lib, events, 0, dr_map, lsmodes, IO_None);		// default no action waveform
    for (int mk0 = DR_NumIO; mk0 < DR_NumEdgeTypes; mk0++) {
	events[0] = mk0;
	AddTTWaveform(true, *lib, events, 1, dr_map, lsmodes, IO_None);
	if (mk0 != DR_NoAction) {
	    for (int mk1 = DR_Low; mk1 < DR_Combined; mk1++) {
		events[1] = mk1;
		AddTTWaveform(true, *lib, events, 2, dr_map, lsmodes, IO_None);
	    	for (int mk2 = DR_Low; mk2 < DR_Combined; mk2++) {
		    events[2] = mk2;
		    AddTTWaveform(true, *lib, events, 3, dr_map, lsmodes, IO_None);
	    	    for (int mk3 = DR_Low; mk3 < DR_Combined; mk3++) {
		    	events[3] = mk3;
		    	AddTTWaveform(true, *lib, events, 4, dr_map, lsmodes, IO_None);
		    }
		}
	    }
	}
    }
					// Do waveforms for IOBidirect
    events[0] = DR_On;
    for (int mk1 = DR_Low; mk1 < DR_NumEdgeTypes; mk1++) {
	events[1] = mk1;
	AddTTWaveform(true, *lib, events, 2, dr_map, lsmodes, IO_Bidirect);
	if (mk1 != DR_NoAction) {
	    for (int mk2 = DR_Low; mk2 < DR_Combined; mk2++) {
		events[2] = mk2;
		AddTTWaveform(true, *lib, events, 3, dr_map, lsmodes, IO_Bidirect);
	    	for (int mk3 = DR_Low; mk3 < DR_Combined; mk3++) {
		    events[3] = mk3;
		    AddTTWaveform(true, *lib, events, 4, dr_map, lsmodes, IO_Bidirect);
		}
	    }
	}
    }
					// Do waveforms for IOInput
    events[0] = DR_On;
    events[1] = DR_Off;
    AddTTWaveform(true, *lib, events, 2, dr_map, lsmodes, IO_Input);
    for (int mk1 = DR_Low; mk1 < DR_NumEdgeTypes; mk1++) {
	events[1] = mk1;
	events[2] = DR_Off;
	AddTTWaveform(true, *lib, events, 3, dr_map, lsmodes, IO_Input);
	for (int mk2 = DR_Low; mk2 < DR_Combined; mk2++) {
	    events[2] = mk2;
	    events[3] = DR_Low;
	    AddTTWaveform(true, *lib, events, 4, dr_map, lsmodes, IO_Input);
	}
    }
    lib -> SubmitToUnison(hwtype, user_name);
    return lib;
}

static UTL_WaveformLib *GenHWCompare(int hwtype, const char *user_name)
{
	// HW Compare has 2 low speed modes: Coff and Con but only Con needs TranslationTable entries
	// Con has 4 markers, each with 18 event types:
	//	NoAction, CwClose, CwValid, CwFloat, CwLow, CwHigh, CwData, CwData2, CeFloat, CeLow, CeHigh, CeValid, CeData, CeData2, CeData3, CeDataNot, CeData2Not, CeData3Not
	// HW Compare has 2 low speed I/O modes: Doff and Don
	// Don has 2 markers, each with 3 events: NoAction, Off, On
    UTL_WaveformLib *lib = new UTL_WaveformLib(UTL_CompareWFType);

    std::map<int, UTL_StateType> cp_map;
    for (int ii = 0; ii < sizeof(CP_E2S)/sizeof(CP_E2S[0]); ii++)
	cp_map[CP_E2S[ii].edge_type] = CP_E2S[ii].state_type;
    int lsmodes = 1 << LS_Pat4;
					// Do waveforms for IONone and IOInput
    int events[8];
    events[0] = CP_NoAction;
    AddTTWaveform(false, *lib, events, 1, cp_map, lsmodes, IO_None);
    for (int mk0 = CP_CELow; mk0 < CP_NumEdgeTypes; mk0++) {
	events[0] = mk0;
	AddTTWaveform(false, *lib, events, 1, cp_map, lsmodes, IO_None);
	if (mk0 != CP_NoAction) {
	    for (int mk1 = CP_CELow; mk1 < CP_NumEdgeTypes; mk1++) {
		events[1] = mk1;
		AddTTWaveform(false, *lib, events, 2, cp_map, lsmodes, IO_None);
	    	for (int mk2 = CP_CELow; mk2 < CP_NumEdgeTypes; mk2++) {
		    events[2] = mk2;
		    AddTTWaveform(false, *lib, events, 3, cp_map, lsmodes, IO_None);
	    	    for (int mk3 = CP_CELow; mk3 < CP_NumEdgeTypes; mk3++) {
		    	events[3] = mk3;
		    	AddTTWaveform(false, *lib, events, 4, cp_map, lsmodes, IO_None);
		    }
		}
	    }
	}
    }
					// Do waveforms for IOBidirect
    events[0] = CP_Off;
    AddTTWaveform(false, *lib, events, 1, cp_map, lsmodes, IO_Bidirect);
    for (int mk0 = CP_CELow; mk0 < CP_NumEdgeTypes; mk0++) {
	events[1] = mk0;
	AddTTWaveform(false, *lib, events, 2, cp_map, lsmodes, IO_Bidirect);
	if (mk0 != CP_NoAction) {
	    for (int mk1 = CP_CELow; mk1 < CP_NumEdgeTypes; mk1++) {
		events[2] = mk1;
		AddTTWaveform(false, *lib, events, 3, cp_map, lsmodes, IO_Bidirect);
	    	for (int mk2 = CP_CELow; mk2 < CP_NumEdgeTypes; mk2++) {
		    events[3] = mk2;
		    AddTTWaveform(false, *lib, events, 4, cp_map, lsmodes, IO_Bidirect);
	    	    for (int mk3 = CP_CELow; mk3 < CP_NumEdgeTypes; mk3++) {
		    	events[4] = mk3;
		    	AddTTWaveform(false, *lib, events, 5, cp_map, lsmodes, IO_Bidirect);
		    }
		}
	    }
	}
    }
					// Do waveforms for IOOutput
    events[0] = CP_Off;
    events[1] = CP_On;
    AddTTWaveform(false, *lib, events, 2, cp_map, lsmodes, IO_Output);
    for (int mk0 = CP_CELow; mk0 < CP_NumEdgeTypes; mk0++) {
	events[1] = mk0;
	events[2] = CP_On;
	AddTTWaveform(false, *lib, events, 3, cp_map, lsmodes, IO_Output);
	if (mk0 != CP_NoAction) {
	    for (int mk1 = CP_CELow; mk1 < CP_NumEdgeTypes; mk1++) {
		events[2] = mk1;
		events[3] = CP_On;
		AddTTWaveform(false, *lib, events, 4, cp_map, lsmodes, IO_Output);
	    	for (int mk2 = CP_CELow; mk2 < CP_NumEdgeTypes; mk2++) {
		    events[3] = mk2;
		    events[4] = CP_On;
		    AddTTWaveform(false, *lib, events, 5, cp_map, lsmodes, IO_Output);
	    	    for (int mk3 = CP_CELow; mk3 < CP_NumEdgeTypes; mk3++) {
		    	events[4] = mk3;
		    	events[5] = CP_On;
		    	AddTTWaveform(false, *lib, events, 6, cp_map, lsmodes, IO_Output);
		    }
		}
	    }
	}
    }
    lib -> SubmitToUnison(hwtype, user_name);
    return lib;
}

static UTL_WaveformLib *GenHDDrive(int hwtype, const char *user_name)
{
	// HD Drive has 6 low speed modes, Doff, D4R0, D3R1, D2R2, Drlow, Drhigh. D4R0, D3R1, D2R2 need Translation Table entries.
	// D4R0 has 4 markers, each with 15 event types:
	// D3R1 has 3 markers, each with 15 event types:
	// D2R2 has 2 markers, each with 15 event types:
	// 	NoAction, Off, On, Low, High, Data, DataNot, Data2, Data2Not, Data3, Data3Not, OnLow, OnHigh, OnData, OnDataNot
    UTL_WaveformLib *lib = new UTL_WaveformLib(UTL_DriveWFType);

    std::map<int, UTL_StateType> dr_map;
    for (int ii = 0; ii < sizeof(DR_E2S)/sizeof(DR_E2S[0]); ii++)
	dr_map[DR_E2S[ii].edge_type] = DR_E2S[ii].state_type;
    int lsmodes4 = 1 << LS_Pat4;						// Valid only in D4R0 mode
    int lsmodes3 = (1 << LS_Pat4) | (1 << LS_Pat3);			// Valid in D4R0 and D3R1 modes
    int lsmodes = (1 << LS_Pat4) | (1 << LS_Pat3) | (1 << LS_Pat2);	// Valid in D4R0, D3R1, and D2R2 modes
					// Do waveforms for IONone and IOOutput
    int events[8];
    AddTTWaveform(true, *lib, events, 0, dr_map, lsmodes, IO_Bidirect);		// default no action waveform
    for (int mk0 = DR_NumIO; mk0 < DR_NumEdgeTypes; mk0++) {
	events[0] = mk0;
	AddTTWaveform(true, *lib, events, 1, dr_map, lsmodes, IO_None);
	if (mk0 != DR_NoAction) {
	    for (int mk1 = DR_Low; mk1 < DR_Combined; mk1++) {
		events[1] = mk1;
		AddTTWaveform(true, *lib, events, 2, dr_map, lsmodes, IO_None);
	    	for (int mk2 = DR_Low; mk2 < DR_Combined; mk2++) {
		    events[2] = mk2;
		    AddTTWaveform(true, *lib, events, 3, dr_map, lsmodes3, IO_None);
	    	    for (int mk3 = DR_Low; mk3 < DR_Combined; mk3++) {
		    	events[3] = mk3;
		    	AddTTWaveform(true, *lib, events, 4, dr_map, lsmodes4, IO_None);
		    }
		}
	    }
	}
    }
					// Do waveforms for IOBidirect
    events[0] = DR_On;
    for (int mk1 = DR_Low; mk1 < DR_NumEdgeTypes; mk1++) {
	events[1] = mk1;
	AddTTWaveform(true, *lib, events, 2, dr_map, lsmodes, IO_Bidirect);
	if (mk1 != DR_NoAction) {
	    for (int mk2 = DR_Low; mk2 < DR_Combined; mk2++) {
		events[2] = mk2;
		AddTTWaveform(true, *lib, events, 3, dr_map, lsmodes, IO_Bidirect);
	    	for (int mk3 = DR_Low; mk3 < DR_Combined; mk3++) {
		    events[3] = mk3;
		    AddTTWaveform(true, *lib, events, 4, dr_map, lsmodes3, IO_Bidirect);
		}
	    }
	}
    }
					// Do waveforms for IOInput
    events[0] = DR_On;
    events[1] = DR_Off;
    AddTTWaveform(true, *lib, events, 2, dr_map, lsmodes, IO_Input);
    for (int mk1 = DR_Low; mk1 < DR_NumEdgeTypes; mk1++) {
	events[1] = mk1;
	events[2] = DR_Off;
	AddTTWaveform(true, *lib, events, 3, dr_map, lsmodes, IO_Input);
	for (int mk2 = DR_Low; mk2 < DR_Combined; mk2++) {
	    events[2] = mk2;
	    events[3] = DR_Low;
	    AddTTWaveform(true, *lib, events, 4, dr_map, lsmodes, IO_Input);
	}
    }
    lib -> SubmitToUnison(hwtype, user_name);
    return lib;
}

static UTL_WaveformLib *GenHDCompare(int hwtype, const char *user_name)
{
	// HD Compare has 3 low speed modes: Coff, D3R1, D2R2.	D3R1, D2R2 need TranslationTable entries
	// D3R1 has 1 markers with 7 event types
	//	NoAction, CeFloat, CeLow, CeHigh, CeValid, CeData, CeDataNot
	// D2R2 has 2 markers, each with 15 event types:
	//	NoAction, CwClose, CwValid, CwFloat, CwLow, CwHigh, CwData, CeFloat, CeLow, CeHigh, CeValid, CeData, CeData2, CeDataNot, CeData2Not
	// HD Compare has 2 low speed I/O modes: Doff and Don
	// Don has 2 markers, each with 3 events: NoAction, Off, On
    UTL_WaveformLib *lib = new UTL_WaveformLib(UTL_CompareWFType);

    std::map<int, UTL_StateType> cp_map;
    for (int ii = 0; ii < sizeof(CP_E2S)/sizeof(CP_E2S[0]); ii++)
	cp_map[CP_E2S[ii].edge_type] = CP_E2S[ii].state_type;
    int lsmodes2 = (1 << LS_Pat2);				// Valid in D2R2 mode
    int lsmodes = (1 << LS_Pat3) | (1 << LS_Pat2);	// Valid in D3R1, and D2R2 modes
					// Do waveforms for IONone and IOInput
    int events[8];
    events[0] = CP_NoAction;
    AddTTWaveform(false, *lib, events, 1, cp_map, lsmodes, IO_None);
    for (int mk0 = CP_CELow; mk0 < CP_NumEdgeTypes; mk0++) {
	events[0] = mk0;
	AddTTWaveform(false, *lib, events, 1, cp_map, lsmodes, IO_None);
	if (mk0 != CP_NoAction) {
	    for (int mk1 = CP_CELow; mk1 < CP_NumEdgeTypes; mk1++) {
		events[1] = mk1;
		AddTTWaveform(false, *lib, events, 2, cp_map, lsmodes2, IO_None);
	    }
	}
    }
					// Do waveforms for IOBidirect
    events[0] = CP_Off;
    AddTTWaveform(false, *lib, events, 1, cp_map, lsmodes, IO_Bidirect);
    for (int mk0 = CP_CELow; mk0 < CP_NumEdgeTypes; mk0++) {
	events[1] = mk0;
	AddTTWaveform(false, *lib, events, 2, cp_map, lsmodes, IO_Bidirect);
	if (mk0 != CP_NoAction) {
	    for (int mk1 = CP_CELow; mk1 < CP_NumEdgeTypes; mk1++) {
		events[2] = mk1;
		AddTTWaveform(false, *lib, events, 3, cp_map, lsmodes2, IO_Bidirect);
	    }
	}
    }
					// Do waveforms for IOOutput
    events[0] = CP_Off;
    events[1] = CP_On;
    AddTTWaveform(false, *lib, events, 2, cp_map, lsmodes, IO_Output);
    for (int mk0 = CP_CELow; mk0 < CP_NumEdgeTypes; mk0++) {
	events[1] = mk0;
	events[2] = CP_On;
	AddTTWaveform(false, *lib, events, 3, cp_map, lsmodes, IO_Output);
	if (mk0 != CP_NoAction) {
	    for (int mk1 = CP_CELow; mk1 < CP_NumEdgeTypes; mk1++) {
		events[2] = mk1;
		events[3] = CP_On;
		AddTTWaveform(false, *lib, events, 4, cp_map, lsmodes2, IO_Output);
	    }
	}
    }
    lib -> SubmitToUnison(hwtype, user_name);
    return lib;
}

bool WFCompilerManager::
GenTranslationTables(const std::vector<int> &hwtypes)
{
    HardwareTypes.clear();
    int ii = 0;
    for (ii = 0; ii < hwtypes.size(); ii++)
        if (hwtypes[ii] >= 0)
            HardwareTypes.push_back(hwtypes[ii]);
                // Only proceed if there is atleast one valid hardware type
     if ((HardwareTypes.size() > 0) && (GetTranslationTables().size() < NUM_TTTypes)) {
        int OverallHardwareType = HardwareTypes[0];
	GetTranslationTables().resize(NUM_TTTypes);
	TransTableNames.resize(NUM_TTTypes);
     	GetTranslationTables()[HW_Drive] = GenHWDrive(OverallHardwareType, "XS");
	TransTableNames[HW_Drive] = "XS";
	GetTranslationTables()[HW_Compare] = GenHWCompare(OverallHardwareType, "XS"); 
	TransTableNames[HW_Compare] = "XS";
	GetTranslationTables()[HD_Drive] = GenHDDrive(OverallHardwareType, "XS2"); 
	TransTableNames[HD_Drive] = "XS2";
	GetTranslationTables()[HD_Compare] = GenHDCompare(OverallHardwareType, "XS2");
	TransTableNames[HD_Compare] = "XS2";
        return true;
    }
    return false;
}

const UTL_WaveformLib &WFCompilerManager::
GetTranslationTable(TTTypes type)
{
    if ((type < GetTranslationTables().size()) && (GetTranslationTables()[type] != NULL))
	return *GetTranslationTables()[type];
    static UTL_WaveformLib WFLib_NIL;
    return WFLib_NIL;
}

const char *WFCompilerManager::
GetTranslationTableName(TTTypes type)
{
    if ((type >= 0) && (type < TransTableNames.size()))
	return TransTableNames[type].c_str();
    return "";
}

int WFCompilerManager::
GetHardwareType()
{
    return (HardwareTypes.size() > 0) ? HardwareTypes[0] : -1;
}

utl_HWAttr WFCompilerManager::
GetHardwareTypes()
{
    utl_HWAttr ret;
    for (int ii = 0; ii < HardwareTypes.size(); ii++)
        ret += HardwareTypes[ii];
    return ret;
}

void WFCompilerManager::
DumpTranslationTable(TTTypes type, FILE *fp, int indent)
{
    if ((type >= 0) && (type < GetTranslationTables().size()) && (GetTranslationTables()[type] != NULL)) {
	char in_buff[128];
	memset(in_buff, ' ', sizeof(in_buff));
	in_buff[indent * 4] = '\0';
	fprintf(fp, "%s XS TranslationTable for ", in_buff);
	switch(type) {
	    case HW_Drive:
		fprintf(fp, "HW Drive  ");
		break;
	    case HW_Compare:
		fprintf(fp, "HW Compare");
		break;
	    case HD_Drive:
		fprintf(fp, "HD Drive  ");
		break;
	    case HD_Compare:
		fprintf(fp, "HD Compare");
		break;
	    case X4_Drive:
		fprintf(fp, "X4 Drive   ");
		break;
	    case X4_Compare:
		fprintf(fp, "X4 Compare ");
		break;
	    case X8_Drive:
		fprintf(fp, "X8 Drive   ");
		break;
	    case X8_Compare:
		fprintf(fp, "X8 Compare ");
		break;
	    default:
		fprintf(fp, "???        ");
		break;
	}
	const UTL_WaveformLib &lib = *GetTranslationTables()[type];
	int num_unique = lib.GetNumWaveforms();
	fprintf(fp, " has %d unique waveforms\n", num_unique);
	for (int ii = 0; ii < num_unique; ii++) {
	    const UTL_UniqueWaveform &uwf = lib[ii];
	    int num_wf = uwf.GetNumWaveforms();
	    fprintf(fp, "\n%s    Waveform %d has %d waveforms:  %s\n", in_buff, ii, num_wf, xs_FormatEventString(uwf.GetEventString()).c_str());
	    for (int zz = 0; zz < num_wf; zz++) {
		const WaveformData &wf = static_cast<const WaveformData &>(uwf[zz]);
		wf.DebugDump(fp, indent+2);
	    }
	}
    }
}

