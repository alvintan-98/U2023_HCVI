/*************************************************************************
* (c) Copyright 2002-2014, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include <stdlib.h>
#include <Profiler/Region_Timer.hxx>
#include <PatternDebug.hxx>
#include <set>
#include <iostream>
#include <sstream>
#include <algorithm>
#include <stdexcept>

using namespace std;

extern boolean EVW_IsDriveEvent (UTL_StateType state);          // located in Vx6_WFCompilerLTS.cxx
extern boolean EVW_IsCompareEvent (UTL_StateType state);        // located in Vx6_WFCompilerLTS.cxx
extern const char *ev_GetSegmentLookupErrorString (const EV_SegErrorData &ErrorData);

//
// This class invokes UTL_PatDebugFails and holds the error data
CapFailData::CapFailData(int pgid_arg, int site, const char *thread, unsigned nfails, unsigned start) : validData(false), input_pgid(pgid_arg), pgid(pgid_arg)
{
    // this function seems to return false when there are no errors, so I cannot error check it.
    // or maybe it returns false in simulation mode? Need to resolve this.
    validData = WFCPatDebugFails((int)pgid, site, thread, nfails, info, start);

    // copy info struct into local data structures
    slices.assign(info.FailSlice.begin(), info.FailSlice.end());
    int numSlice = slices.size();
    failCyclesPerSlice.clear();
    for (int sliceIdx = 0; sliceIdx < numSlice; sliceIdx++)
    {
        int numFails = info.CycleCount[sliceIdx];
        unsigned* failCycles = info.FailCycles[sliceIdx];
        failCyclesPerSlice.push_back (set<unsigned>(failCycles, failCycles+numFails));
    }
    if (TR_DEBUG_PROD (WF_CAPTURE, BIT_5, FALSE))
        DebugDump(stdout, 0);
}

CapFailData::
~CapFailData()
{
    if (input_pgid != (int)pgid) {
        ev_PG_Deallocate((int)pgid);
    }
    pgid = -1;
    input_pgid = -1;
}

void CapFailData::
DebugDump (FILE *file, int indent) const
{
    EVO_PatSetup *patsetup = EV_CURTP->GetActivePatSetup();
    int numSlice = slices.size();
    fprintf (file, "%snumSlice=%d\n",  BaseSharedObject::Indent(indent), numSlice);
    for (int si = 0; si < numSlice; si++)
    {
        EV_Pgid slicePins = patsetup->GetPinsForSlice (slices[si], pgid);
        fprintf (file, "%sSlice%d(%d,%d)\n", BaseSharedObject::Indent(indent), si, slices[si].GetDomainId(), slices[si].GetDataRatio());
        int failCycleCount = failCyclesPerSlice[si].size();
        fprintf (file, "%sfailCycleCount=%d cycles={", BaseSharedObject::Indent(indent), failCycleCount);
        for (set<unsigned>::iterator itr = failCyclesPerSlice[si].begin(); itr != failCyclesPerSlice[si].end(); itr++)
            fprintf (file, "%d, ", *itr);
        fprintf (file, "}\n");

        // Failing cycles per pin.
        int size, *pinlist = EV_Pgid(slicePins).GetPinList(size); // get the pinlist
        for (int pinIdx = 0; pinIdx < size; pinIdx++)
        {
            int bit = pinIdx % 32;                              // the index of our pin into a 32-bit word
            int word = pinIdx / 32;
            fprintf (file, "%sFailing cycles for %s: {", BaseSharedObject::Indent(indent), EV_Pgid(pinlist[pinIdx]).GetName());
            for (int fail_idx = 0; fail_idx < info.CycleCount[si]; fail_idx++)
            {
                int failCycle = info.FailCycles[si][fail_idx];
                int wordOffset = (fail_idx*info.WordSize[si]) + word;
                if (info.Data[si][wordOffset] & (0x80000000 >> bit))
                        fprintf (file, "%d, ", failCycle);
            }
            fprintf (file, "}\n");
        }
    }
}

int CapFailData::
GetFailIdx (int cycle) const
{
    int rval = -1;
    if (Valid())
    {
	for (int si = 0; si < info.Data.size(); si++)						// HELP! - need MTD support
            for (int fail_idx = 0; ((fail_idx < info.CycleCount[si]) && (info.FailCycles[si][fail_idx] <= cycle)); fail_idx++)
                if (info.FailCycles[si][fail_idx] == cycle)
                rval = fail_idx;
    }
    return rval;
}

bool CapFailData::
IsFailingCycle (int cycle, int inhibitCount, int pgid_arg) const
{
    int FailIdx = GetFailIdx(cycle - inhibitCount);
    if (FailIdx == -1)   // no fails in this cycle, return false
        return false;

    if (pgid_arg != -1)
    {
	//
	// they specified a pin, lets see if it failed
	int pinIdx, size, *pinlist = pgid.GetPinList(size); // get the pinlist
	for (pinIdx = 0; pinIdx < size; pinIdx++)           // find our pin's offset in the pinlist
	    if (pinlist[pinIdx] == pgid_arg)
		break;
	if (pinIdx == size)                                 // oops, didn't find it
	    return false;
	int bit = pinIdx % 32;                              // the index of our pin into a 32-bit word
	int word = pinIdx / 32;
	return(info.Data[0][(FailIdx*info.WordSize[0]) + word] & (0x80000000 >> bit));		// HELP! need MTD support
    }
    else
    {
	for (int dataIdx = (FailIdx*info.WordSize[0]); dataIdx < ((FailIdx+1)*info.WordSize[0]); dataIdx++)	// HELP! need MTD support
	    if (info.Data[0][dataIdx])
		return true;
    }
    return false; // error
}

const char * UTL_DRV_MODE_NAMES[] = {  "UTL_DRV_MODE_PATTERN", "UTL_DRV_MODE_HIGH", "UTL_DRV_MODE_LOW",    "UTL_DRV_MODE_OFF", "UTL_DRV_MODE_ON"};
const char * UTL_CMP_MODE_NAMES[] = {  "UTL_CMP_MODE_PATTERN", "UTL_CMP_MODE_MASK", "UTL_CMP_MODE_ACTIVE", "UTL_CMP_MODE_FLOAT"};
const char * UTL_DIFF_MODE_NAMES[] = { "UTL_DIFF_NONE",        "UTL_DIFF_INPUT",    "UTL_DIFF_OUTPUT",     "UTL_DIFF_BIDIRECT"};
const char * UTL_MUX_MODE_NAMES[] = {  "UTL_MUX_NONE",         "UTL_MUX_INPUT",     "UTL_MUX_OUTPUT",      "UTL_MUX_BIDIRECT", "UTL_MUX_QUAD"};

//
// Get the pin modes from the driver
CapPinModes::CapPinModes (int pgid_arg, int site_arg): pgid(pgid_arg), site(site_arg), 
pinModeMap((int)UTL_LAST_STATE, UTL_FIRST_STATE), 
invertMap((int)UTL_LAST_STATE, UTL_FIRST_STATE), 
drv_mode(UTL_DRV_MODE_PATTERN), cmp_mode(UTL_CMP_MODE_PATTERN), 
diff_mode(UTL_DIFF_NONE), mux_mode(UTL_MUX_NONE)
{
    if (WFCGetPinModes(pgid, site, drv_mode, cmp_mode, diff_mode, mux_mode))
    {
        switch (drv_mode)
        {
        case UTL_DRV_MODE_LOW:
            pinModeMap[UTL_XCARE] = UTL_DR_L;
            pinModeMap[UTL_DR_H] = UTL_DR_L;
            pinModeMap[UTL_DR_SET_H] = UTL_DR_L;
            pinModeMap[UTL_DR_SET_H_IF1] = UTL_DR_L;
            pinModeMap[UTL_DR_OFF] = UTL_DR_L;
            pinModeMap[UTL_DR_P] = UTL_DR_L;
            pinModeMap[UTL_DR_H_IF1] = UTL_DR_L;
            pinModeMap[UTL_DR_H_IFON] = UTL_DR_L;
            pinModeMap[UTL_DR_H_IFON_IF1] = UTL_DR_L;
            break;
        case UTL_DRV_MODE_HIGH:
            pinModeMap[UTL_XCARE] = UTL_DR_H;
            pinModeMap[UTL_DR_L] = UTL_DR_H;
            pinModeMap[UTL_DR_SET_L] = UTL_DR_H;
            pinModeMap[UTL_DR_SET_L_IF0] = UTL_DR_H;
            pinModeMap[UTL_DR_OFF] = UTL_DR_H;
            pinModeMap[UTL_DR_P] = UTL_DR_H;
            pinModeMap[UTL_DR_L_IF0] = UTL_DR_H;
            pinModeMap[UTL_DR_L_IFON] = UTL_DR_H;
            pinModeMap[UTL_DR_L_IFON_IF0] = UTL_DR_H;
            break;
        case UTL_DRV_MODE_OFF:
            pinModeMap[UTL_XCARE] = UTL_DR_OFF;
            pinModeMap[UTL_DR_L] = UTL_DR_OFF;
            pinModeMap[UTL_DR_H] = UTL_DR_OFF;
            pinModeMap[UTL_DR_P] = UTL_DR_OFF;
            pinModeMap[UTL_DR_H_IF1] = UTL_DR_OFF;
            pinModeMap[UTL_DR_H_IFON] = UTL_DR_OFF;
            pinModeMap[UTL_DR_H_IFON_IF1] = UTL_DR_OFF;
            pinModeMap[UTL_DR_L_IF0] = UTL_DR_OFF;
            pinModeMap[UTL_DR_L_IFON] = UTL_DR_OFF;
            pinModeMap[UTL_DR_L_IFON_IF0] = UTL_DR_OFF;
            break;
        case UTL_DRV_MODE_ON:
            pinModeMap[UTL_XCARE] = UTL_DR_P;
            pinModeMap[UTL_DR_L] = UTL_DR_L;
            pinModeMap[UTL_DR_H] = UTL_DR_H;
            pinModeMap[UTL_DR_OFF] = UTL_DR_P;
            pinModeMap[UTL_DR_P] = UTL_DR_P;
            pinModeMap[UTL_DR_H_IF1] = UTL_DR_H;
            pinModeMap[UTL_DR_H_IFON] = UTL_DR_H;
            pinModeMap[UTL_DR_H_IFON_IF1] = UTL_DR_H;
            pinModeMap[UTL_DR_L_IF0] = UTL_DR_L;
            pinModeMap[UTL_DR_L_IFON] = UTL_DR_L;
            pinModeMap[UTL_DR_L_IFON_IF0] = UTL_DR_L;
            break;
        }
        switch (cmp_mode)
        {
        case UTL_CMP_MODE_MASK:
            pinModeMap[UTL_CP_H]          = UTL_NO_STATE;
            pinModeMap[UTL_CP_OPEN_H]     = UTL_NO_STATE;
            pinModeMap[UTL_CP_CONT_H]     = UTL_NO_STATE;
            pinModeMap[UTL_CP_CLOSE_H]    = UTL_NO_STATE;
            pinModeMap[UTL_CP_L]          = UTL_NO_STATE;
            pinModeMap[UTL_CP_OPEN_L]     = UTL_NO_STATE;
            pinModeMap[UTL_CP_CONT_L]     = UTL_NO_STATE;
            pinModeMap[UTL_CP_CLOSE_L]    = UTL_NO_STATE;
            pinModeMap[UTL_CP_FNOT]       = UTL_NO_STATE;
            pinModeMap[UTL_CP_OPEN_FNOT]  = UTL_NO_STATE;
            pinModeMap[UTL_CP_CONT_FNOT]  = UTL_NO_STATE;
            pinModeMap[UTL_CP_CLOSE_FNOT] = UTL_NO_STATE;
            pinModeMap[UTL_CP_F]       = UTL_NO_STATE;
            pinModeMap[UTL_CP_OPEN_F]  = UTL_NO_STATE;
            pinModeMap[UTL_CP_CONT_F]  = UTL_NO_STATE;
            pinModeMap[UTL_CP_CLOSE_F] = UTL_NO_STATE;
            break;
        case UTL_CMP_MODE_ACTIVE:
            pinModeMap[UTL_CP_F]          = UTL_NO_STATE;
            pinModeMap[UTL_CP_OPEN_F]     = UTL_NO_STATE;
            pinModeMap[UTL_CP_CONT_F]     = UTL_NO_STATE;
            pinModeMap[UTL_CP_CLOSE_F]    = UTL_NO_STATE;
            break;
        case UTL_CMP_MODE_FLOAT:
            pinModeMap[UTL_CP_H]          = UTL_NO_STATE;
            pinModeMap[UTL_CP_OPEN_H]     = UTL_NO_STATE;
            pinModeMap[UTL_CP_CONT_H]     = UTL_NO_STATE;
            pinModeMap[UTL_CP_CLOSE_H]    = UTL_NO_STATE;
            pinModeMap[UTL_CP_L]          = UTL_NO_STATE;
            pinModeMap[UTL_CP_OPEN_L]     = UTL_NO_STATE;
            pinModeMap[UTL_CP_CONT_L]     = UTL_NO_STATE;
            pinModeMap[UTL_CP_CLOSE_L]    = UTL_NO_STATE;
            pinModeMap[UTL_CP_FNOT]       = UTL_NO_STATE;
            pinModeMap[UTL_CP_OPEN_FNOT]  = UTL_NO_STATE;
            pinModeMap[UTL_CP_CONT_FNOT]  = UTL_NO_STATE;
            pinModeMap[UTL_CP_CLOSE_FNOT] = UTL_NO_STATE;
            break;
        }
    }
    //
    // map to invert high and low states
    invertMap[UTL_DR_H] = UTL_DR_L;
    invertMap[UTL_DR_H_IF1] = UTL_DR_L_IF0;
    invertMap[UTL_DR_H_IFON] = UTL_DR_L_IFON;
    invertMap[UTL_DR_H_IFON_IF1] = UTL_DR_L_IFON_IF0;
    invertMap[UTL_DR_L] = UTL_DR_H;
    invertMap[UTL_DR_L_IF0] = UTL_DR_H_IF1;
    invertMap[UTL_DR_L_IFON] = UTL_DR_H_IFON;
    invertMap[UTL_DR_L_IFON_IF0] = UTL_DR_H_IFON_IF1;
    invertMap[UTL_DR_D] = UTL_DR_DNOT;
    invertMap[UTL_DR_D_IFON] = UTL_DR_DNOT_IFON;
    invertMap[UTL_DR_DNOT] = UTL_DR_D;
    invertMap[UTL_DR_DNOT_IFON] = UTL_DR_DNOT_IFON;
    invertMap[UTL_DR_SET_H] = UTL_DR_SET_L;
    invertMap[UTL_DR_SET_H_IF1] = UTL_DR_SET_L_IF0;
    invertMap[UTL_DR_SET_L] = UTL_DR_SET_H;
    invertMap[UTL_DR_SET_L_IF0] = UTL_DR_SET_H_IF1;
    invertMap[UTL_DR_SET_D] = UTL_DR_SET_DNOT;
    invertMap[UTL_DR_SET_DNOT] = UTL_DR_SET_D;

    if (TR_DEBUG_PROD (WF_CAPTURE, BIT_6, FALSE))
        DebugDump (stdout, 0);
}

void CapPinModes::
DebugDump (FILE *file, int indent) const
{
    fprintf (file, "%sPin Modes for %s: ", BaseSharedObject::Indent(indent), EV_Pgid(pgid).GetName());
        fprintf (file, "{drv_mode=%s cmp_mode=%s diff_mode=%s mux_mode=%s}\n", 
                 UTL_DRV_MODE_NAMES[drv_mode], UTL_CMP_MODE_NAMES[cmp_mode], 
                 UTL_DIFF_MODE_NAMES[diff_mode], UTL_MUX_MODE_NAMES[mux_mode]);
}

// Modify the event state based on low speed settings
bool CapPinModes::
modify (CapEvent &event) const
{
    if (pinModeMap[event.State] != UTL_FIRST_STATE)
    {
        event.State = pinModeMap[event.State];
        return true;
    }
    return false;
}

//
// Invert the high/low state of the event. This gets used for differential mode
bool CapPinModes::
invertState (CapEvent &event) const
{
    int state = event.State & 0x3F;
    int flags = event.State & 0xFFC0;
    if (invertMap[state] != UTL_FIRST_STATE)
    {
        event.State = (UTL_StateType)(invertMap[state] | flags);
        return true;
    }
    return false;
}

CapPartnerPins::CapPartnerPins()
    : m_pgid(-1), m_isMuxPrimary(true), m_diffPartner(-1), m_isDiffPrimary(true) {}

CapPartnerPins::CapPartnerPins(int pgid)
    : m_pgid(pgid), m_isMuxPrimary(true), m_diffPartner(-1), m_isDiffPrimary(true) {
    m_muxPartners.push_back(EVW_WFCapture::GetMuxPartnerPgid (pgid, m_isMuxPrimary));
    m_diffPartner = EVW_WFCapture::GetDiffPartnerPgid (pgid, m_isDiffPrimary);
}

int CapPartnerPins::muxPartnerPgid() {
  return (m_muxPartners.empty() ? -1 : m_muxPartners.front());
}

std::vector<int> CapPartnerPins::muxPartnerPgids() { return m_muxPartners; }

bool CapPartnerPins::isMuxPrimary() { return m_isMuxPrimary; }

int CapPartnerPins::diffPartnerPgid() { return m_diffPartner; }

bool CapPartnerPins::isDiffPrimary() { return m_isDiffPrimary; }

PatternSim::
PatternSim(const UTLDigitalSlice& digSlice, EV_Pgid capturePins, EVO_PatSetup *patsetup_arg) : 
  m_digSlice(digSlice),
  PatternDataSim(NULL),
  VectorDataValid(false),
  GCellIds(EVP_ID_Invalid),
  RunningOnHW(false),
  patsetup(patsetup_arg),
  m_capturePins(capturePins)
{
  PatternDataSim = new EVD_VectorData(digSlice, GCellIds, patsetup); // inits members
  PatternDataSim->GeneratePinList(capturePins); // Copies pgid into list of pins
}

void PatternSim::ReadPinModes() {
  int num_full_pins;
  int *pin_list = m_capturePins.GetPinList(num_full_pins);
  for (int pinIdx = 0; pinIdx < num_full_pins; pinIdx++) {
    int pgid = pin_list[pinIdx];
    CapPinModes pgidPinModes(pgid, (int)EV_CURTP->GetDisplayableSite());
    pgidToPinModesMap[pgid] = pgidPinModes;
    if (pgidPinModes.IsCmpDiff() || pgidPinModes.IsCmpMux() ||
        pgidPinModes.IsDrvDiff() || pgidPinModes.IsDrvMux())
      pgidToPartnersMap[pgid] = CapPartnerPins(pgid);
  }
}

PatternSim::~PatternSim() {delete PatternDataSim;}


//
// GetSegmentVectorMap is the interface into the simulation engine that will simulate
// the pattern exection and return the list of vectors that were run.
bool PatternSim::
ReadVectorMap (int64 startTime, int64 stopTime)
{
    bool rval = false;
    VectorDataValid = false;
    if (!patsetup)
        return false; // error
    sequenceName = patsetup -> GetName();
    threadName = patsetup->GetActiveBurstExec();

    // Get the simulation data between the two given times.
    if (PatternDataSim->GetPatternData(startTime, stopTime) == EVPD_NoError)
    {
        rval = true;
        VectorDataValid = true;
    }
    if (!rval)
    {
        ostringstream errMsg;
        EV_SegErrorData   ErrData;      // additional error info for meaningful error messages
        patsetup->GetSegmentErrorData(m_digSlice, ErrData);
        errMsg << "CaptureTool error: " << EV_NS(ev_GetSegmentLookupErrorString (ErrData));
        UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errMsg.str().c_str());
    }
    return rval;
}


//

//
// This function takes a list of gcells and retrieves the timing data for each from EV_TimingResolver.
// This function is just a wrapper around GetTimingInfoPerGCell in the Pattern Setup. I have used STL containers for the
// input and output to make it easier to use.
bool PatternSim::
GetTimingInfoPerGCell (int pgid, set<EVP_GCellID> unique_gcellIds, map< EVP_GCellID, EVw_TimesetData > &TimesetDataMap)
{
    TimesetDataMap.clear();
    bool rval = false;

    //
    // rebuild our unique gcell set into a VIntArray
    int num_gcells = unique_gcellIds.size();
    VIntArray gcells (-1, 1, num_gcells);
    int i = 0;
    for (set<EVP_GCellID>::iterator gcIter = unique_gcellIds.begin(); gcIter != unique_gcellIds.end(); gcIter++, i++)
        gcells[i] = *gcIter;

    const UNO_AliasMap *aliasMap = patsetup->GetAliasMap(pgid);
    if (!aliasMap) return false;

    EVw_TimesetArray timeset_array;
    boolean valid_timing = (patsetup) ? patsetup->GetTimingInfoPerGCell (pgid, gcells, timeset_array) : false;
	
    //
    // Use the timeset_array to populate the map. Getting all the elements the array was presized
    // for. The GetTimesets method only returns upto the number of
    // cells which have data (LargestDefined+1) 
    EVw_TimesetData* cached_timeset_array = timeset_array.GetData();
    if (valid_timing)
    {
        rval = true;
        for (int ii = 0; ii < num_gcells; ii++)
        {
            EVw_TimesetData& data = cached_timeset_array[ii];
	    TimesetDataMap[ gcells[ii] ] = data;
        }
    }
    else
        rval = false;

    return rval;
}



int PatternSim::
GetNumCycles() const
{ 
  return PatternDataSim->GetNumCycles();
}

EV_VSegVectorMap & PatternSim::
GetVectorMap()
{
  return PatternDataSim->GetVectorMap(); 
}

int8 *PatternSim::
GetTotalCycleMap()
{
  return PatternDataSim->GetTotalCycleMap(); 
}

// 
// Use the vector data from the vector map and the timeset data we got from the
// WaveformCompiler to generate an array of events
bool PatternSim::
GetDriveEvents (const vector<EVP_GCellID> &VectorData, 
                const map<EVP_GCellID, EVw_TimesetData> &TimesetDataMap, 
                vector<CapEvent> &drive_events)
{
    bool rval = true;
    drive_events.clear();
    int64 *period = (VectorDataValid) ? (PatternDataSim->GetPeriodDataArray()) : NULL;
    int64 *cycleTime = (VectorDataValid) ? PatternDataSim->GetCycleTimeArray() : NULL;
    int *cycleCount = (VectorDataValid) ? PatternDataSim->GetCycleCountArray() : NULL;
    int *inhibitedCount = (VectorDataValid) ? PatternDataSim->GetInhibitedCountArray() : NULL;
    if (!period || !cycleTime || !cycleCount)
        return false; // error

    CapEvent seed (0, UTL_XCARE, 0, 0); // seed the drive stream with an event to set the initial state
    drive_events.push_back(seed);    //  low speed settings will modify this event appropriately
    //
    // add the events list
    int num_cycles = min(GetNumCycles(), (int)VectorData.size());
    for (int cycle_idx = 0; cycle_idx < num_cycles; cycle_idx++)
    {
        int Cycle = cycleCount[cycle_idx];
        EVP_GCellID gcell = VectorData[cycle_idx];
        map<EVP_GCellID, EVw_TimesetData>::const_iterator data = TimesetDataMap.find(gcell);
        if (cycleTime == NULL || data == TimesetDataMap.end())
        {
             UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, "PatternSim::GetDriveEvents gcell not found");
             rval = false;
             break;
        }
        //
        // Add drive markers to the events list
        for (int ii = 0; ii < EVw_MAX_MARKERS; ii++)
        {
            CapEvent drive = data->second.TSDrive[ii];
            if (EVW_IsDriveEvent(drive.State))
            {
                int64 time = drive.Time + cycleTime[cycle_idx] - cycleTime[0];
                drive_events.push_back (CapEvent(time, drive.State, Cycle, inhibitedCount[cycle_idx]));
            }
        }
        //
        // Add period markers to the drive events list
        int64 time = period[cycle_idx] + cycleTime[cycle_idx] - cycleTime[0];
        drive_events.push_back (CapEvent(time, UTL_PERIOD_MARK, Cycle, inhibitedCount[cycle_idx]));
    } // for (int cycle_idx = 0; cycle_idx < num_cycles; cycle_idx++)
    //
    // If there is no event at time 0, create an initial event to show the unknown init state
    if ((drive_events.size() == 0) || (drive_events.begin()->Time > 0))
        drive_events.push_back (CapEvent (0, UTL_XCARE, cycleCount[0], inhibitedCount[0]));
    return rval;
}

// 
// Use the vector data from the vector map and the timeset data we got from the
// WaveformCompiler to generate an array of events
bool PatternSim::
GetCompareEvents (const vector<EVP_GCellID> &VectorData, 
                  const map<EVP_GCellID, EVw_TimesetData> &TimesetDataMap, 
                  vector<CapEvent> &compare_events)
{
    bool rval = true;
    int64 *cycleTime = (VectorDataValid) ? PatternDataSim->GetCycleTimeArray() : NULL;
    int *cycleCount = (VectorDataValid) ? PatternDataSim->GetCycleCountArray() : NULL;
    int *inhibitedCount = (VectorDataValid) ? PatternDataSim->GetInhibitedCountArray() : NULL;
    int64 *period = (VectorDataValid) ? (PatternDataSim->GetPeriodDataArray()) : NULL;
    const unsigned int *perCycleFlags = (VectorDataValid) ? (PatternDataSim->GetPerCycleFlagsArray()) : NULL;

    if (cycleTime == NULL || cycleCount == NULL || perCycleFlags == NULL)
        return false; // error
    int num_cycles = min(GetNumCycles(), (int)VectorData.size());
    for (int cycle_idx = 0; cycle_idx < num_cycles; cycle_idx++)
    {
        int Cycle = cycleCount[cycle_idx];
        EVP_GCellID gcell = VectorData[cycle_idx];
        map<EVP_GCellID, EVw_TimesetData>::const_iterator data = TimesetDataMap.find(gcell);
        if (cycleTime == NULL || data == TimesetDataMap.end()) 
        {
            UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, "PatternSim::GetCompareEvents gcell not found");
            rval = false;
            break;
        }
        //
        // if fails are inhibited in this cycle, skip rendering the compare events.
        if (perCycleFlags[cycle_idx] & EV_VSegVectorMap::FailsInhibitedCycleFlag)
            continue;
        //
        // Add compare markers to the events list
        for (int ii = 0; ii < EVw_MAX_MARKERS; ii++)
        {
            CapEvent compare = data->second.TSCompare[ii];
            if (EVW_IsCompareEvent(compare.State))
            {
                int64 time = compare.Time + cycleTime[cycle_idx] - cycleTime[0];
                compare_events.push_back (CapEvent(time, compare.State, Cycle, inhibitedCount[cycle_idx]));
            }
        }
    } // for (int cycle_idx = 0; cycle_idx < num_cycles; cycle_idx++)
    return rval;
}

//
// Special handling for events and low speed attributes
bool PatternSim::
ProcessDriveEvents (CapPinModes &pinModes, vector<CapEvent> &drive_events)
{
    UTL_StateType last_event = UTL_XCARE;  // save the last state of the drive, this gets used with period markers
    UTL_StateType last_acevent = UTL_DR_P; // save the last high/low state of the drive, used for drive previous events
    UTL_StateType last_ioevent = UTL_XCARE;// save the last on/off state of the drive

    sort (drive_events.begin(), drive_events.end()); // sort the events queue
    for (vector<CapEvent>::iterator eventIter = drive_events.begin(); eventIter != drive_events.end(); eventIter++)
    {
        pinModes.modify(*eventIter); // modify state based on low speed attributes
        // modify state based on driver i/o
        if (pinModes.GetDriveMode() == UTL_DRV_MODE_PATTERN)
        {
            switch (eventIter->State)
            {
            case UTL_DR_P: last_ioevent = UTL_DR_P; break;
            case UTL_DR_OFF: last_ioevent = UTL_DR_OFF; break;
            case UTL_DR_L:
            case UTL_DR_H:
                if (last_ioevent == UTL_DR_OFF || last_ioevent == UTL_XCARE)
                    eventIter->State = last_ioevent;
            }
        }
        //
        // for drive previous event, change to the last ac state
        if (eventIter->State == UTL_DR_P && last_acevent != UTL_DR_P)
        {
            eventIter->State = last_acevent;
            last_event = eventIter->State; // save this event for use with period markers
        }
        //
        // for period marker, OR the period mark with the last event
        else if (eventIter->State == UTL_PERIOD_MARK)
        {
            eventIter->State = (UTL_StateType)(last_event | UTL_PERIOD_MARK);
        }
        //
        // save the last event's state for use in period markers and previous state replacement
        else
        {
            last_event = eventIter->State; // save this event for use with period markers
            if (eventIter->State == UTL_DR_H || eventIter->State == UTL_DR_L)
                last_acevent = eventIter->State; // save this event for use with drive previous format
        }
    } // for (vector<CapEvent>::iterator eventIter...
    return true;
}

//
// Special handling for events and low speed attributes
bool PatternSim::
ProcessCompareEvents (CapPinModes &pinModes, vector<CapEvent> &compare_events)
{
    sort (compare_events.begin(), compare_events.end()); // sort the events queue
    for (vector<CapEvent>::iterator eventIter = compare_events.begin(); eventIter != compare_events.end(); eventIter++)
    {
        pinModes.modify(*eventIter);
    } // for (vector<CapEvent>::iterator ...
    return true;
}

//
// Add the fail info into the events list
bool PatternSim::
ApplyFailData (int pgid, vector<CapEvent> &compare_events, CapFailData &fails)
{
    bool rval = true;
    int site = EV_CURTP -> GetDisplayableSite ();
    bool isCmpMux(pgidToPinModesMap[pgid].IsCmpMux());
    bool isMuxPrimaryChannel = false;
    int other_pgid(-1);

    if (isCmpMux)
    {
        other_pgid = pgidToPartnersMap[pgid].muxPartnerPgid();
        isMuxPrimaryChannel = pgidToPartnersMap[pgid].isMuxPrimary();
        if (other_pgid == -1) // secondary channel pgid not found on this site
            rval = false;
    }

    bool isWindowStrobe(false);
    int evtCount(0), lastCycle(-1);
    for (vector<CapEvent>::iterator eventIter = compare_events.begin(); eventIter != compare_events.end(); eventIter++)
    {
        int cycle(eventIter->Cycle);
        if (cycle >= 0) { // Add error info
            if(cycle != lastCycle) {
                lastCycle = cycle;
                evtCount = 0;
                isWindowStrobe = UTL_IsWindowEvent(eventIter->State);
            }
            bool useOtherChan(isWindowStrobe ? evtCount > 1 : evtCount > 0);
            bool pass;
            if(rval && (other_pgid >= 0) && isMuxPrimaryChannel && useOtherChan)
                pass = fails.IsFailingCycle(eventIter->Cycle, eventIter->InhibitedCount, other_pgid) ? false : true;
            else
                pass = fails.IsFailingCycle(eventIter->Cycle, eventIter->InhibitedCount, pgid) ? false : true;

            TR_DEBUG6(WF_CAPTURE, BIT_1, FALSE, "PatternSim::ApplyFailData pgid = %d cycle = %d evtCount = %d isWindowStrobe = %d useOtherChan = %d pass = %d", 
                      pgid, cycle, evtCount, isWindowStrobe, useOtherChan, pass);

            eventIter->Pass = pass;
            ++evtCount;
        }
    } // for (vector<CapEvent>::iterator ...
    return rval;
}

bool PatternSim::
GenerateEventsLists (int pgid, vector<CapEvent> &drive_events, vector<CapEvent> &compare_events)
{
    bool rval = true;
    bool isDiffPrimaryChannel = false;
    
    CapPinModes &pinModes = pgidToPinModesMap[pgid]; // get pin modes
    if (pinModes.IsDrvDiff())
    {
        isDiffPrimaryChannel = pgidToPartnersMap[pgid].isDiffPrimary();
        if (!isDiffPrimaryChannel) 
            return true; // for differential secondary channel no need to generate events lists
    }    

    vector<EVP_GCellID> gcellIds; // GCellIDs used per cycle
    set<EVP_GCellID> unique_gcellIds; // list of unique GCellIDs
    if (PatternDataSim->LoadPinData(pgid) != 0) rval = false;

    if (rval) {
    // copy the gcellids in to gcellIds vector and create the unique_gcellIds map
      int pin_index =  PatternDataSim->FindPgid (pgid);
      if (pin_index < 0) rval = false;
      else {
	
	int num_cycles = GCellIds[pin_index].LargestDefined()+1;
	int* gcell_data = GCellIds[pin_index].GetArray ();
	for (int cindex = 0; cindex < num_cycles; cindex++) {
	  EVP_GCellID gcell = EVP_GCellID(gcell_data[cindex]);
	  gcellIds.push_back(gcell);
	  unique_gcellIds.insert(gcell);
	}
      }
    }

    //
    // get the timing data for each gcell
    map<EVP_GCellID, EVw_TimesetData> TimesetDataMap; // timing data per channel, per unique gcell
    if (rval)
        rval &= GetTimingInfoPerGCell (pgid, unique_gcellIds, TimesetDataMap);
    //
    // use the vector data and the timing data to build a stream of events
    if (rval)
    {
        GetDriveEvents (gcellIds, TimesetDataMap, drive_events);
        GetCompareEvents (gcellIds, TimesetDataMap, compare_events);
    }
    return rval;
}

//
// Apply the pin modes (drive mode, compare mode, drive mux, drive differential), and handle
// miscellaneous stuff like drive previous states.
bool PatternSim::
ApplyPinModes (int pgid, vector<CapEvent> &drive_events, vector<CapEvent> &compare_events)
{
    bool rval = true;
    int site = EV_CURTP -> GetDisplayableSite ();
    CapPinModes &pinModes = pgidToPinModesMap[pgid]; // get pin modes

    bool isMuxPrimaryChannel = false;
    bool isDiffPrimaryChannel = false;
    int muxPartnerPgid = -1;
    int diffPartnerPgid = -1;
    if (pinModes.IsDrvMux() || pinModes.IsCmpMux())
    {
        muxPartnerPgid = pgidToPartnersMap[pgid].muxPartnerPgid();
        isMuxPrimaryChannel = pgidToPartnersMap[pgid].isMuxPrimary();
        if (muxPartnerPgid == -1) // secondary channel pgid not found on this site
            return false;
    }
    if (pinModes.IsDrvDiff())
    {
        diffPartnerPgid = pgidToPartnersMap[pgid].diffPartnerPgid();
        isDiffPrimaryChannel = pgidToPartnersMap[pgid].isDiffPrimary();
        if (diffPartnerPgid == -1) // secondary channel pgid not found on this site
            return false;
        // if this is the secondary channel of a differential pair, use the secondary channel
        // pin modes instead.
        if (pinModes.IsDrvDiff() && !isDiffPrimaryChannel)
            pinModes = pgidToPinModesMap[diffPartnerPgid];
    }    
    //
    // drive and compare mux, primary channel
    if ((pinModes.IsDrvMux() || pinModes.IsCmpMux()) && isMuxPrimaryChannel && rval)
    {
        vector<CapEvent> drive_events_secondary, compare_events_secondary;
        rval &= GenerateEventsLists (muxPartnerPgid, drive_events_secondary, compare_events_secondary);
        //
        // insert the secondary channel's events into the primary channel event list
        if (pinModes.IsDrvMux())
            drive_events.insert (drive_events.end(), drive_events_secondary.begin(), drive_events_secondary.end());
        if (pinModes.IsCmpMux())
            compare_events.insert (compare_events.end(), compare_events_secondary.begin(), compare_events_secondary.end());
    } // if ((driveMux || compareMux) && isMuxPrimaryChannel)
    //
    // drive differential secondary channel
    if (pinModes.IsDrvDiff() && !isDiffPrimaryChannel && rval)
    {
        vector<CapEvent> drive_events_primary, compare_events_primary;
        rval &= GenerateEventsLists (diffPartnerPgid, drive_events_primary, compare_events_primary);

        // if the differential partner is in mux mode, we need the events from the differntial partner's mux partner
        if (pgidToPinModesMap[diffPartnerPgid].IsDrvMux() && pgidToPartnersMap[diffPartnerPgid].isMuxPrimary())
        {
             // if we are the secondary of a differential pair, this is the mux partner of our primary
            int diffMuxPartnerPgid = pgidToPartnersMap[diffPartnerPgid].muxPartnerPgid();
            // if the differential partner's mux partner is us (which will be the case on most platforms)
            // just add the events from the primary channel to the passed in events from this channel
            if (diffMuxPartnerPgid == pgid)
                drive_events.insert (drive_events.end(), drive_events_primary.begin(), drive_events_primary.end());
            else // else go get the events for the differential primary's mux secondary
            {
                vector<CapEvent> drive_events_secondary, compare_events_secondary;
                rval &= GenerateEventsLists (diffMuxPartnerPgid, drive_events_secondary, compare_events_secondary);
                drive_events = drive_events_primary;
                drive_events.insert (drive_events.end(), drive_events_secondary.begin(), drive_events_secondary.end());
            }
        }
        else
            drive_events = drive_events_primary;

        // invert the events
        for (vector<CapEvent>::iterator deIter = drive_events.begin(); 
               deIter != drive_events.end(); deIter++)
             pinModes.invertState (*deIter);
    }
    // Apply low speed attributes, handle drive previous, etc.
    rval &= ProcessDriveEvents (pinModes, drive_events);
    rval &= ProcessCompareEvents (pinModes, compare_events);

    if (!rval)
        UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, "PatternSim::ApplyPinModes failed");

    return rval;
}   

//
// Set active pattern sequence and thread in the WFDataLog, this is used by the tool
bool CaptureStreamEngine::
SetActiveThreadPSeq (const char *sequenceName, const char *threadName)
{
    if (LocDL)
    {
        LocDL -> ActivePatSetup (sequenceName);
    //    LocDL -> ActiveThread (threadName);
        return true;
    }
    return false;
}

//
// Generate the header data stream
bool CaptureStreamEngine::
GenerateHeaderStream (EVW_WFStreamHdl local_stream, EV_VSegVectorMap &VectorMap, int8 *total_cycle_map, CapFailData &fails)
{
    bool rval = false;
    int64 *periodTicks = VectorMap.GetPeriodDataArray();
    int64 *cycleStartTime = VectorMap.GetCycleTimeArray();
    PatternLV** patData = VectorMap.GetPatDataArray();
    int *pattAddress = VectorMap.GetVectorOffsetArray();
    int *cycleCount = VectorMap.GetCycleCountArray();
    int *inhibitedCount = VectorMap.GetInhibitedCountArray();
    int* repeatnum = VectorMap.GetRepeatNumArray();
    if (LocDL && local_stream != WF_NULL_STREAM_HDL && periodTicks && cycleStartTime && patData && pattAddress && cycleCount)
    {
        int num_cycles = VectorMap.NumCycles;
        //
        // Initialize the stream
        LocDL -> ProcessStream (local_stream);   // cache the stream handle, events now directed to this stream
        LocDL -> PreSetNumOfEvents (num_cycles);
        //
        // Add the cycles to the stream
        for (int cycle_idx = 0; cycle_idx < num_cycles; cycle_idx++)
        {
            unsigned int Cycle = cycleCount[cycle_idx];
            boolean pass = fails.IsFailingCycle(cycleCount[cycle_idx], inhibitedCount[cycle_idx]) ? false : true;
            int scanBit = 0; 
	    if (total_cycle_map != NULL && (total_cycle_map[cycle_idx] & EVD_CycleScan)== EVD_CycleScan) {   // scan
		//scan cycle 
		scanBit = repeatnum[cycle_idx];
	    }
            float period = WFCTicksToTime(periodTicks[cycle_idx]);
            double time = WFCTicksToTime(cycleStartTime[cycle_idx] - cycleStartTime[0]);
            PatternLV* patLV = patData[cycle_idx];
            const char *patName = (patLV && patLV->GetName()) ? patLV->GetName() : "";

            EVW_WFEventHdl evt_hdl = LocDL -> PostEvent (time, period, Cycle, pass);
            LocDL->SetHeaderCycleActivePattern(evt_hdl, EVW_WF_GENERIC );
            LocDL->SetHeaderCyclePatternLV(evt_hdl, patName, EVW_WF_CPM );
            LocDL->SetHeaderCycleOffset(evt_hdl, pattAddress[cycle_idx], EVW_WF_CPM);
            LocDL->SetHeaderCycleScanBit(evt_hdl, scanBit);
        } // for (int cycle_idx = 0; cycle_idx < num_cycles; cycle_idx++)
        rval = true;
    } // if (local_stream != WF_NULL_STREAM_HDL && periodTicks && cycleStartTime && patData && pattAddress)
    else
        UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, "CaptureStreamEngine::GenerateHeaderStream failed");
    return rval;
}

bool CaptureStreamEngine::
GenerateDriveStream (EVW_WFStreamHdl local_stream, vector<CapEvent> &events)
{
    if (LocDL == NULL)
    {
        UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, "CaptureStreamEngine::GenerateDriveStream failed");
        return false;
    }
    //
    // Initialize the stream
    if (local_stream != WF_NULL_STREAM_HDL)
    {
        LocDL->ProcessStream(local_stream);  // cache the stream handle, events now directed to this stream
        LocDL->PreSetNumOfEvents(events.size());
        //
        // Add the cycles to the stream
        for (vector<CapEvent>::iterator eventsIter = events.begin(); eventsIter != events.end(); eventsIter++)
        {
            LocDL->PostEvent(WFCTicksToTime(eventsIter->Time), eventsIter->State, eventsIter->Pass);
        }
    }
    return true;
}

bool CaptureStreamEngine::
GenerateCompareStream (EVW_WFStreamHdl local_stream, vector<CapEvent> &events)
{
    if (LocDL == NULL)
    {
         UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, "CaptureStreamEngine::GenerateCompareStream failed");
         return false;
    }
    //
    // Initialize the stream
    if (local_stream != WF_NULL_STREAM_HDL)
    {
        LocDL->ProcessStream(local_stream);  // cache the stream handle, events now directed to this stream
        LocDL->PreSetNumOfEvents(events.size());
        //
        // Add the cycles to the stream
        for (vector<CapEvent>::iterator eventsIter = events.begin(); eventsIter != events.end(); eventsIter++)
        {
            LocDL->PostEvent(WFCTicksToTime(eventsIter->Time), eventsIter->State, eventsIter->Pass);
            if (eventsIter->Pass == false)
                LocDL->SetStreamFail();
        }
    }
    return true;
}

boolean EVW_WFCapture::ExecGlobalInfoForSlice (int sliceIdx)
{
    Region_Timer rt( "EVW_WFCapture::ExecGlobalInfoForSlice ()", __FILE__, __LINE__, this );

    TR_DEBUG2 (WF_CAPTURE, BIT_0, FALSE, "Entering EVW_WFCapture::ExecGlobalInfoForSlice() - this = %X %s", this, Id ());

    boolean return_status = TRUE;
    ostringstream labelStr;
    PatternSim *sim = NULL;

    EV_Clocking *clocking = LocPatSetup->GetClockingControl();
    UTLDigitalSlice slice = clocking->GetDigitalSlice(sliceIdx);
    UTLDigitalSlice referenceSlice = clocking->GetDigitalSlice(clocking->GetReferenceSliceIndex());
    EV_Pgid capturePins = GetWFCapturePins(sliceIdx);
    if (!capturePins.Valid() || (capturePins.NumPins() == 0))
        return true; // there are no capture pins for this slice
    
    EV_Cpgid cpgid = LocPatSetup->GetCpgid(); 
    EVP_PatternGroup* pg = cpgid.GetPatternGroup();
    if (!pg) return false; // error, not likely to happen
    //
    // Lookup the domain Id for this index
    int domainId = slice.GetDomainId();
    int dataRatio = slice.GetDataRatio();

    EV_Pgid patternSimPins = AddPartnerPins(capturePins); // we need the sim to have access to pattern data for partner pins
    sim = new PatternSim(slice, patternSimPins, LocPatSetup);
    if (sim == NULL) return false; // error, not likely to happen
    labelStr << LocPatSetup->GetActiveBurstExec();

    if (LocDL == NULL) return false; // error, not likely to happen

    int site = EV_CURTP -> GetDisplayableSite ();

    if (!sim->ReadVectorMap (CacheGlobal.GetStartTicks(), CacheGlobal.GetStopTicks()))
        return false; // error

    int ncycles = sim->GetNumCycles();
    if ( ncycles < 1 ) {
        char errMsg[256];
        sprintf(errMsg, "CaptureTool error: no cycles found");
        UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errMsg);
        return false;
    }

    // capture fail driver's start cycle is in terms of the reference slice
    CapFailData failData(patternSimPins, site, labelStr.str().c_str(), ncycles, CacheGlobal.GetStartCycle(referenceSlice));

    // Read pin modes needs to be delayed until after the pattern burst that happened in the capture fails driver, because
    // that invokes syncToActiveSites. Before that, the pin modes may read back incorrectly if the display site changed.
    sim->ReadPinModes();

    CaptureStreamEngine engine(LocDL); // this object handles stream generation
    engine.SetActiveThreadPSeq (sim->GetSequenceName(), sim->GetThreadName());
    engine.GenerateHeaderStream (CacheGlobal.GetSliceHandle (sliceIdx), sim->GetVectorMap(), sim->GetTotalCycleMap(), failData);

    EVw_WFCStreamTrack StreamTrack; // this ensures that we don't try to create the same stream twice
    int capturePinsSize = 0;
    int* capturePinsList = capturePins.GetPinList(capturePinsSize);
    for (int pinIdx = 0; pinIdx < capturePinsSize; pinIdx++)
    {
        EV_Pgid pin = capturePinsList[pinIdx];
        EVW_WFStreamHdl driveStream = LocDL->GetStream(pin, EVW_WFCDrive);
        EVW_WFStreamHdl compareStream = LocDL->GetStream(pin, EVW_WFCCompare);

        if (driveStream != WF_NULL_STREAM_HDL && compareStream != WF_NULL_STREAM_HDL)
        {
            vector<CapEvent> drive_events, compare_events;
            if (!sim->GenerateEventsLists (pin, drive_events, compare_events)) continue; // error
            if (!sim->ApplyPinModes (pin, drive_events, compare_events)) continue; // error
            if (!sim->ApplyFailData (pin, compare_events, failData)) continue; // error
            if (StreamTrack.Check (pin, EVW_ST_DRIVE)) // make sure we haven't generated this stream already
                if (!engine.GenerateDriveStream (driveStream, drive_events)) continue; // error
            if (StreamTrack.Check (pin, EVW_ST_COMPARE)) // make sure we haven't generated this stream already
                if (!engine.GenerateCompareStream (compareStream, compare_events)) continue; // error
        }
    }
    TR_DEBUG1 (WF_CAPTURE, BIT_0, FALSE, "Exiting EVW_WFCapture::ExecGlobalInfoForSlice() = %d",
                return_status);
    delete sim;
    return(return_status);
}

boolean EVW_WFCapture::
ExecGlobalInfo ()
{
    Region_Timer rt( "EVW_WFCapture::ExecGlobalInfo()", __FILE__, __LINE__, this );
    TR_DEBUG2 (WF_CAPTURE, BIT_0, FALSE, "Entering EVW_WFCapture::ExecGlobalInfo() - this = %X %s", this, Id ());

    boolean return_status = TRUE;
    EV_Clocking *clocking = LocPatSetup->GetClockingControl();
    int numSlices = clocking->GetNumSlices();
    for (int sliceIdx = 0; sliceIdx < numSlices; sliceIdx++)
        return_status &= ExecGlobalInfoForSlice(sliceIdx) ? TRUE : FALSE;

    TR_DEBUG1 (WF_CAPTURE, BIT_0, FALSE, "Exiting EVW_WFCapture::ExecGlobalInfo() = %d",
               return_status);
    return(return_status);
}
