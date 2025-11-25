//
// Copyright (C) Trillium A Division of LTX 2003
//               ALL RIGHTS RESERVED
//
// Author: Brian D.Paulson
// Module: PatternDebug_Stage3.cxx
// Created: Feb 10, 2003
// Description:
//


#include <cinttypes> //32_to_64_porting
#include <PatternDebug.hxx>
#include "include/PatternGroup.hxx"
#include "include/TriggerRefId.hxx"
typedef Vx6_WidManager WID_TYPE;
#include <contextStack.hxx>
#include <UTL_GenBurstExec.h>
#include <sstream>

using namespace std;
extern const char *ev_GetSegmentLookupErrorString (const EV_SegErrorData &ErrorData);
#define WFC_NUM_MARKERS			4  	// DT1, DT2, DT3 and DT4 

namespace {

    std::map<UTL_StateType,UTL_StateType> invertMap;
    class stuffInvertMap
    {
    public:
        stuffInvertMap() {
            invertMap[UTL_DR_H]          = UTL_DR_L;
            invertMap[UTL_DR_H_IF1]      = UTL_DR_L_IF0;
            invertMap[UTL_DR_H_IFON]     = UTL_DR_L_IFON;
            invertMap[UTL_DR_H_IFON_IF1] = UTL_DR_L_IFON_IF0;
            invertMap[UTL_DR_L]          = UTL_DR_H;
            invertMap[UTL_DR_L_IF0]      = UTL_DR_H_IF1;
            invertMap[UTL_DR_L_IFON]     = UTL_DR_H_IFON;
            invertMap[UTL_DR_L_IFON_IF0] = UTL_DR_H_IFON_IF1;
            invertMap[UTL_DR_D]          = UTL_DR_DNOT;
            invertMap[UTL_DR_D_IFON]     = UTL_DR_DNOT_IFON;
            invertMap[UTL_DR_DNOT]       = UTL_DR_D;
            invertMap[UTL_DR_DNOT_IFON]  = UTL_DR_DNOT_IFON;
            invertMap[UTL_DR_SET_H]      = UTL_DR_SET_L;
            invertMap[UTL_DR_SET_H_IF1]  = UTL_DR_SET_L_IF0;
            invertMap[UTL_DR_SET_L]      = UTL_DR_SET_H;
            invertMap[UTL_DR_SET_L_IF0]  = UTL_DR_SET_H_IF1;
            invertMap[UTL_DR_SET_D]      = UTL_DR_SET_DNOT;
            invertMap[UTL_DR_SET_DNOT]   = UTL_DR_SET_D;
        }
    };
    stuffInvertMap stuffit;
};

//================================================================================================
// TEMP code to try without doing a build, remove before checkin
//================================================================================================




/* ***************************************************************************** */
#define EVD_TIMESETDATA_SIZE (sizeof (EVw_TimesetData)/sizeof (int32))


EVD_Timeset2dArray::
EVD_Timeset2dArray () : Data (BASE_SHMINFO,-1, 16, 0, EVD_TIMESETDATA_SIZE, 0)
{
}


EVD_Timeset2dArray::
~EVD_Timeset2dArray ()
{
}

EVD_Timeset2dArray &EVD_Timeset2dArray::
operator = (const EVD_Timeset2dArray &other)
{
    Data = other.Data;
    return *this;
}

void EVD_Timeset2dArray::
Config (int num_pins, int num_timesets)
{
    if (num_timesets > 0) {
	Data.PreSize (num_pins, num_timesets * EVD_TIMESETDATA_SIZE);
    }
}

void EVD_Timeset2dArray::
Config (int num_pins)
{
    if (num_pins > 0) {
	(void) Data[num_pins];
    }
}

//EVw_TimesetData *EVD_Timeset2dArray::
//GetTimeset (int pin, int ts) const
//{
//    int num_timesets = GetNumTimesets (pin);
//    if (ts < num_timesets) {
//	EVw_TimesetData *data = GetData (pin);
//	return &data[ts];
//    }
//    return NULL;
//}

EVw_TimesetData *EVD_Timeset2dArray::
GetData (int pin) const
{
    if (ValidPin (pin)) {
	return (EVw_TimesetData *) Data[pin].GetArray ();
    }
    return NULL;
}

boolean EVD_Timeset2dArray::
ValidPin (int pin) const
{
    if (pin <= Data.LargestDefined ()) {
	return TRUE;
    }
    return FALSE;
}


void EVD_Timeset2dArray::
Zap ()
{
  int largest_pin = Data.LargestDefined () +1;
  for (int pindex = 0; pindex < largest_pin; pindex++) {
    if (Data.IsNull(pindex) == FALSE) {
      IntArray& timing_data = Data[pindex];
      Data.Zap ();
    }
  }
}


/* ***************************************************************************** */


EVD_SimTimingInfo::
EVD_SimTimingInfo():
  BaseSharedObject(),
  Pins(BASE_SHARED_SHMINFO, -1, 1, 0),
  UniqueGCells(BASE_SHARED_SHMINFO, -1, 1, 0, 1, 0),
  GCellLookup(BASE_SHARED_SHMINFO, -1, 1, 0, 1, 0),
  TimingPerGCell(),
  Flag(EVD_SIMFlagNone),
  Start(-1),
  Stop(-1),
  LargestPin(-1)
{
}


EVD_SimTimingInfo::
~EVD_SimTimingInfo()
  
{
}

  //--------------------------------------------------------------------
  // Clears the Pins, UniqueGCells list and TimingPerGCell data. This is
  // called when the display is scrolled to an area beyond the bufferd
  // region.
  //--------------------------------------------------------------------
void EVD_SimTimingInfo::
Zap ()
  
{

  // Not sure if this is required or not
  if (CheckAnyFlag (EVD_SIMFlagBlockExec)) return;

  Pins.Zap();
  
  // just clear the contents back to the defaults, leave the memory allocated
  int num_pins = UniqueGCells.LargestDefined() +1;
  int pin_index = 0;
  for (pin_index = 0; pin_index < num_pins; pin_index++) {
    if (UniqueGCells.IsNull(pin_index) == FALSE) {
      IntArray& unique_cellids = UniqueGCells[pin_index];
      unique_cellids.Zap();
    }
  }
  for (pin_index = 0; pin_index < num_pins; pin_index++) {
    if (GCellLookup.IsNull(pin_index) == FALSE) {
      IntArray& gcell_lookup = GCellLookup[pin_index];
      gcell_lookup.Zap();
    }
  }

  TimingPerGCell.Zap();
  Flag = EVD_SIMFlagNone;
}



void EVD_SimTimingInfo::
PreSizePins(int largest_pin)
  
{
  UniqueGCells.PreSize(largest_pin);
  GCellLookup.PreSize(largest_pin);
  TimingPerGCell.Config(largest_pin);
}

  //--------------------------------------------------------------------
  // add pins for a segment to the list and resize the UniqueGCells
  // and TimingPerGcell objets
  //--------------------------------------------------------------------
void EVD_SimTimingInfo::
AddPins(int num_pins, const EV_Pgid* pins)
  
{
  int numobj_pins = Pins.LargestDefined()+1;
  Pins.PreSize(numobj_pins + num_pins);
  int* pin_list = Pins.GetArray();
  for (int pindex = 0; pindex < num_pins; pindex++) {
    if (Pins.FindValue(pins[pindex]) == -1)
	pin_list[numobj_pins++] = pins[pindex];
  }
}


  //--------------------------------------------------------------------
  // Returns list of pins (pgids) contained in the oject.  Also
  // returned is the number of pins in the list.
  //--------------------------------------------------------------------
int* EVD_SimTimingInfo::
GetPinList(int& num_pins)
  
{
  num_pins = Pins.LargestDefined() +1;
  return Pins.GetArray();
}

//EVD_SimTimingInfoFlag EVD_SimTimingInfo::
//GetFlag () const
//{
//    return Flag;
//}

boolean EVD_SimTimingInfo::
CheckFlag (EVD_SimTimingInfoFlag flag) const
{
    return (boolean)((Flag & flag) == flag);
}

boolean EVD_SimTimingInfo::
CheckAnyFlag (EVD_SimTimingInfoFlag flag) const
{
    return (boolean)(Flag & flag);
}

void EVD_SimTimingInfo::
SetFlag (EVD_SimTimingInfoFlag flag)
{
    Flag = (EVD_SimTimingInfoFlag)(Flag | flag);
}

void EVD_SimTimingInfo::
ClearFlag (EVD_SimTimingInfoFlag flag)
{
  Flag = (EVD_SimTimingInfoFlag) (Flag & ~flag);
}



void EVD_SimTimingInfo::
TimingInfoConfig(int pin, int num_timesets)
  
{
  TimingPerGCell.Config(pin, num_timesets);
}

EVw_TimesetData* EVD_SimTimingInfo::
GetTimesetData(int pin)
  
{
  return TimingPerGCell.GetData(pin);
}





//================================================================================================
//================================================================================================
//
// EVO_PatternDebug class 
//
EVO_PatternDebug::
EVO_PatternDebug( void ) : BaseSymbol( EV_PATTERN_DEBUG ),
    StatusOffs(0),
    Exec(),
    Display(),
    HaltFlag(FALSE),
    FailRec(),
    Command(EVD_MaxCommand),
    SetupObjs(BASE_SHMINFO),
    WFData (),
    Flags(this),
    HWPatternData(),
    ID(EV_CURTP->AllocateObjectId(*this)),
    lowSpeedPins(BASE_SHARED_SHMINFO, -1),
    lowSpeedSettings(BASE_SHARED_SHMINFO, EVD_LS_NO_LOW_SPEED),
    muxPartner(BASE_SHARED_SHMINFO, -1),
    diffPartner(BASE_SHARED_SHMINFO, -1),
    muxIsPrimary(BASE_SHARED_SHMINFO, 0),
    diffIsPrimary(BASE_SHARED_SHMINFO, 0)
{
    memset(StatusBuff, char(0), sizeof(StatusBuff));
}

EVO_PatternDebug::
EVO_PatternDebug( const EVO_PatternDebug &other ) : BaseSymbol( EV_PATTERN_DEBUG ),
    StatusOffs(0),
    SetupObjs(BASE_SHMINFO),
    Exec(),
    Display(),
    HaltFlag(FALSE),
    FailRec(),
    Command(EVD_MaxCommand),
    WFData (),
    Flags(this),
    HWPatternData(),
    ID(EV_CURTP->AllocateObjectId(*this)),
    lowSpeedPins(BASE_SHARED_SHMINFO, -1),
    lowSpeedSettings(BASE_SHARED_SHMINFO, EVD_LS_NO_LOW_SPEED),
    muxPartner(BASE_SHARED_SHMINFO, -1),
    diffPartner(BASE_SHARED_SHMINFO, -1),
    muxIsPrimary(BASE_SHARED_SHMINFO, 0),
    diffIsPrimary(BASE_SHARED_SHMINFO, 0)

{
    memset(StatusBuff, char(0), sizeof(StatusBuff));
    *this = other;
}

EVO_PatternDebug::
EVO_PatternDebug( const char* the_name ) : BaseSymbol( the_name, EV_PATTERN_DEBUG ),
    StatusOffs(0),
    SetupObjs(BASE_SHMINFO),
    Exec(),
    Display(),
    HaltFlag(FALSE),
    FailRec(),
    Command(EVD_MaxCommand),
    WFData (),
    Flags(this),
    HWPatternData(),
    ID(EV_CURTP->AllocateObjectId(*this)),
    lowSpeedPins(BASE_SHARED_SHMINFO, -1),
    lowSpeedSettings(BASE_SHARED_SHMINFO, EVD_LS_NO_LOW_SPEED),
    muxPartner(BASE_SHARED_SHMINFO, -1),
    diffPartner(BASE_SHARED_SHMINFO, -1),
    muxIsPrimary(BASE_SHARED_SHMINFO, 0),
    diffIsPrimary(BASE_SHARED_SHMINFO, 0)

{
    memset(StatusBuff, char(0), sizeof(StatusBuff));
}

EVO_PatternDebug::
~EVO_PatternDebug()
{
    Zap();
    if (HWPatternData.dref())
	delete HWPatternData.dref();
}

EVO_PatternDebug &EVO_PatternDebug::
operator = ( const EVO_PatternDebug &other )
{
    /* no need to copy WFData since it's only a cache */
    Zap();
    const EVD_ExecStatus *oexec = other.GetExecStatus();
    if (oexec != NULL) {
	EVD_ExecStatus *exec = GetExecStatus();
	*exec = *oexec;
    }
    int nsetups = other.NumSetups();
    if (nsetups > 0) {
	SetupObjs.PreSize(nsetups - 1);
	for (int ii = 0; ii < nsetups; ii++) {
	    const EVD_SMSetupDef *setup = other.GetSetup(ii);
	    if (setup != NULL) {
		EVD_SMSetupDef *xsetup = AllocSetup(setup->GetName());
		if (xsetup != NULL)
		    *xsetup = *setup;
	    }
	}
    }
    return *this;
}
 
//
// Clear out the data
//
void EVO_PatternDebug::
Zap()
{
    int num_setups = NumSetups();
    if (num_setups > 0) {
	for (int ii = 0; ii < num_setups; ii++) {
	    EVD_SMSetupDef *setup = GetSetup(ii);
	    if (setup != NULL)
		delete setup;
	    
	}
    }
    SetupObjs.Zap();
    StatusOffs = 0;
    Halt(false); // reset halt flag
    Command = EVD_MaxCommand;
    EVD_ExecStatus *exec = Exec.dref();
    if (exec != NULL)
	exec->Zap();
    WFData.Zap ();
    lowSpeedPins.Zap();
    lowSpeedSettings.Zap();
} 

//
// Clear out the data
//
void EVO_PatternDebug::
ZapWFData()
{
    WFData.Zap ();
} 

double EVO_PatternDebug::
TicksToTime(int64 val) const
{
    return EV_CURTP->Stage3()->TicksToTime(val);
}

int64 EVO_PatternDebug::
TimeToTicks(double val) const
{
    return EV_CURTP->Stage3()->TimeToTicks(val);
}


//------------------------------------------------------------------------------
// PURPOSE: If the_obj is being removed/overlay, need to modifythe member data
void EVO_PatternDebug::
SetAncChange__vtl( BaseStatusObj*    the_obj,
		   const EVO_Status& the_status,
		   EVO_StatusData*   the_data  )
{
   if(( the_status.IsChangeBitSet( EVO_Status::DeletedSubObj )) ||
      ( the_status.IsChangeBitSet( EVO_Status::ChangedSubObj )))
   {
      // When doing a destruct (not overlay), the_obj is the
      // object being deleted.  However, for overlay, the_obj
      // is a_NullSymbol replacing old object.
      const BaseSymbol* oldobj = ( const BaseSymbol* )the_obj;
      //const BaseSymbol* newobj = NULL;
      if( the_data && ( the_data->GetType() == EVO_StatusData::SubObjChange ))
      {
         EVO_SubObjChangeData* data = ( EVO_SubObjChangeData* )the_data;
         oldobj = data->GetOldSymbol();
         //newobj = data->GetNewSymbol();
      }

      boolean found = FALSE;
      ev_type atype = ( oldobj ? oldobj->GetType() : EV_NOTHING );
      if( atype == EV_NULL_SYMBOL )
         atype = (( EVO_NullSymbol* )oldobj )->GetOldType();
      // Here, implement your member data changes

   } // if overlay or remove
} // EVO_PatternDebug::SetAncChange__vtl */

//------------------------------------------------------------------------------
void EVO_PatternDebug::
DebugDump__vtl( FILE*        the_file,
		unsigned int the_indent,
		const char*  ) const
{
   fprintf( the_file, "%sDebugDump of %s, %s:\n",
            EV_NS( Indent( the_indent )),
            EV_NS( ev_GetTypeStr( GetType() )),
            EV_NS( GetName() ));

   BaseSymbol::DebugDump__vtl( the_file, the_indent + 1 );

   // Implement debug dump of every member data here
   int ii = 0;
   int nsetups = NumSetups();
   for (ii = 0; ii < nsetups; ii++) {
	const EVD_SMSetupDef *setup = GetSetup(ii);
	if (setup != NULL) {
	    EVD_SetupDef temp_setup;
	    temp_setup.Init(*setup);
	    temp_setup.SetName (setup -> GetName ());
	    temp_setup.DebugDump(FALSE, the_file, the_indent);
	}
   }
   const EVD_ExecStatus *exec = GetExecStatus();
   if (exec != NULL)
	exec->DebugDump(the_file, the_indent);

   Flags.DebugDump (the_file, the_indent + 4);

   fprintf( the_file, "%sEnd of DebugDump of %s, %s\n",
            EV_NS( Indent( the_indent )),
            EV_NS( ev_GetTypeStr( GetType() )),
            EV_NS( GetName() ));
} // EVO_PatternDebug::DebugDump__vtl */

#if defined(PHASE_EV_LIB)
/* GhostExec.hxx required for EV_Command () */
#include <GhostExec.hxx>
#endif

boolean EVO_PatternDebug::
ExecuteCommand(EVD_Command comm)

{

    boolean ret = FALSE;
    if ((this != NULL) && (comm < EVD_MaxCommand)) {
#if defined(PHASE_EV_LIB)
	extern int ev_i_am_object_mgr;
	if (ev_i_am_object_mgr == 0) {
	    Command = comm;
	    ret = EV_Command (EXEC_OBJECT, this);
	}
#endif
    }
    return ret;
}

#if defined(PHASE_EXEC_LIB)
#endif

// hnalband: SPR161761 - ExecPrep__vtl and Execute__vtl functions were in "#if defined ..." macros. 
// After modifications only part of Execute__vtl function's body is under "#if defined ..." macros.
boolean EVO_PatternDebug::
ExecPrep__vtl ()
{
    return TRUE;
}

boolean EVO_PatternDebug::
Execute__vtl ()
{
    boolean ret = TRUE;

#if defined(PHASE_EXEC_LIB)
    StackContext stkCtx(this);                          // Push BaseSymbol ptr onto stack

    Halt(false); // reset halt flag
    boolean cadence_bkpt = FALSE;
    if (EV_CURTP->GetCadenceExecNestLevel() > 1)
	cadence_bkpt = TRUE;
    
    if ((EV_CURTP->GetExecNestLevel() > 1) || (cadence_bkpt == TRUE)) {	/* Only allow execution at breakpoint */
    	switch(Command) {
	case EVD_ExecPattern:
	    ret = ProcessExec();
	    break;
	case EVD_CollectFails:
	    ret = ProcessLastExec();
	    break;
	case EVD_ObjectUpdate:
	    ret = ProcessUpdate();
	    break;
	case EVD_HWWaveforms:
	    ret = ProcessHWWaveforms();
	    break;
	case EVD_ApplyFlags:
	    Flags.ApplyPatternFlags();
	    ret = true;
	    break;

	case EVD_SimTimingData:
	    ProcessSimTiming();
      ret = true;
	    break;
	case EVD_QueryFlag:
	    {
                Flags.ReadPatternFlagState();
		char buff[80];
		sprintf(buff, "Read pattern flags from hardware.");
		int mnum = PutMessageStr(buff);
		Notify(-1, EVD_FlagReadStatus, 0, mnum);
                ret = true;
	    }
	    break;
	default:
	    break;
	}
    }
#endif /* #if defined(PHASE_EXEC_LIB) */
    return ret;
}

#if defined(PHASE_EXEC_LIB)
boolean EVO_PatternDebug::
ProcessExec()
{
    EVD_ExecStatus *exec = GetExecStatus();
    if (exec != NULL)
	return exec->ProcessExec();
    return FALSE;
}

boolean EVO_PatternDebug::
ProcessLastExec()
{
    EVD_ExecStatus *exec = GetExecStatus();
    if (exec != NULL)
	return exec->ProcessLastExec();
    return FALSE;
}

boolean EVO_PatternDebug::
ProcessUpdate()
{
    EVD_ExecStatus *exec = GetExecStatus();
    if (exec != NULL)
	return exec->ProcessUpdate();
    return FALSE;
}

int pd_exec_num = 0;

boolean EVO_PatternDebug::
ProcessHWWaveforms()
{
    boolean ret = FALSE;
    EVD_ExecStatus *exec = GetExecStatus();
    if (exec != NULL) {
	ret = exec->ProcessHWWaveforms();
    }
    return ret;
}

void EVO_PatternDebug::
ProcessSimTiming()
{
  EVD_SimTimingInfo& sim_timing_info = GetSimTimingData();
  // get the timing info per gcell
  int num_pins = 0;
  int* pin_list = sim_timing_info.GetPinList(num_pins);
  std::set<int> alreadyProcessedDiffDrivePins;

  for (int pin_index = 0; pin_index < num_pins; pin_index++) {
      int pin_pgid = pin_list[pin_index];

      std::set<int>::iterator itr(alreadyProcessedDiffDrivePins.find(pin_pgid));
      if(itr != alreadyProcessedDiffDrivePins.end())
          continue;

      EVD_LowSpeedSettings low_speed_settings = GetLowSpeedDriveCompareSettings (pin_pgid);
      if(low_speed_settings & EVD_LS_DR_DIFF) {

          // Differential drive pins need to be processed as a pair.
          EV_Pgid pin_EV_Pgid(pin_pgid);
          bool isPrimary = true;
          int other_pgid = GetDiffPartnerPgid (pin_pgid, isPrimary);

          int evn_pgid = isPrimary ? pin_pgid : other_pgid;
          int odd_pgid = isPrimary ? other_pgid : pin_pgid;
          if (evn_pgid < 0 || odd_pgid < 0)
              continue;
          IntArray& UniqueGcells_evn_pgid = sim_timing_info.GetUniqueGCells(evn_pgid);
          IntArray& UniqueGcells_odd_pgid = sim_timing_info.GetUniqueGCells(odd_pgid);
      
          // get the list of unique gcells for even pgid
          int num_gcells_evn_pgid = UniqueGcells_evn_pgid.LargestDefined()+1;

          if (num_gcells_evn_pgid <= 0) {
              alreadyProcessedDiffDrivePins.insert(evn_pgid);
              alreadyProcessedDiffDrivePins.insert(odd_pgid);
              continue;
          }

          UniqueGcells_odd_pgid.PreSize(num_gcells_evn_pgid);
          for(int i = 0; i < num_gcells_evn_pgid; ++i)
              UniqueGcells_odd_pgid[i] = UniqueGcells_evn_pgid[i]; // copy evn to odd

          int* gcellids_evn_pgid = UniqueGcells_evn_pgid.GetArray();
          int* gcellids_odd_pgid = UniqueGcells_odd_pgid.GetArray();

          // presize the SimTimingData for the correct number of elements.
          sim_timing_info.TimingInfoConfig(evn_pgid, num_gcells_evn_pgid);
          sim_timing_info.TimingInfoConfig(odd_pgid, num_gcells_evn_pgid);
      
          // determine the list of gcells that need to be updated. Some of the Cells
          // in the UniqueGcells list may already have timing data. The dirty flags on
          // on the GCellLookup array.  Loop through the unique gcellds, check for dirty
          // add the dirty ones to the List of cells to get timing data from.

          IntArray& sm_gcell_lookups_evn_pgid = sim_timing_info.GetGCellLookup(evn_pgid);
          IntArray& sm_gcell_lookups_odd_pgid = sim_timing_info.GetGCellLookup(odd_pgid);

          int num_gcell_lookups_evn_pgid = sm_gcell_lookups_evn_pgid.LargestDefined() +1;

          sm_gcell_lookups_odd_pgid.PreSize(num_gcell_lookups_evn_pgid);
          for(int i = 0; i < num_gcell_lookups_evn_pgid; ++i)
              sm_gcell_lookups_odd_pgid[i] = sm_gcell_lookups_evn_pgid[i]; // copy evn to odd
          
          int* gcell_lookups_evn_pgid = sm_gcell_lookups_evn_pgid.GetArray();
          int* gcell_lookups_odd_pgid = sm_gcell_lookups_odd_pgid.GetArray();

          VIntArray VMUniqueGCells_evn_pgid (EVP_ID_Invalid, 16, num_gcells_evn_pgid);
          VIntArray VMUniqueGCells_odd_pgid (EVP_ID_Invalid, 16, num_gcells_evn_pgid);

          int* unique_gcells_evn_pgid = VMUniqueGCells_evn_pgid.GetArray();
          int* unique_gcells_odd_pgid = VMUniqueGCells_odd_pgid.GetArray();

          int num_gcellids_evn_pgid = 0;
          int gindex = 0;
          for (gindex = 0; gindex < num_gcells_evn_pgid; gindex++) {
              int gcell = EVP_GCellID(gcellids_evn_pgid[gindex]).GetIdIndex ();
              if (gcell < num_gcell_lookups_evn_pgid) {
                  if (gcell_lookups_evn_pgid[gcell] & 0x80000000) {
                      // need to get timing for this gcell, add it do the list of gcells to get and
                      // clear the dirty bit.
                      unique_gcells_evn_pgid[num_gcellids_evn_pgid++] = gcellids_evn_pgid[gindex]; 
                      gcell_lookups_evn_pgid[gcell] &= ~0x80000000;
                  }
              }
          }

          int num_gcellids_odd_pgid = 0;
          for (gindex = 0; gindex < num_gcells_evn_pgid; gindex++) {
              int gcell = EVP_GCellID(gcellids_odd_pgid[gindex]).GetIdIndex ();
              if (gcell < num_gcell_lookups_evn_pgid) {
                  if (gcell_lookups_odd_pgid[gcell] & 0x80000000) {
                      // need to get timing for this gcell, add it do the list of gcells to get and
                      // clear the dirty bit.
                      unique_gcells_odd_pgid[num_gcellids_odd_pgid++] = gcellids_odd_pgid[gindex]; 
                      gcell_lookups_odd_pgid[gcell] &= ~0x80000000;
                  }
              }
          }

          EVw_TimesetArray Timesets_evn_pgid;

	      EVO_PatSetup *pat_setup = EV_CURTP->GetActivePatSetup();
          bool valid_timing_evn_pgid = pat_setup ? pat_setup->GetTimingInfoPerGCell (evn_pgid, VMUniqueGCells_evn_pgid, Timesets_evn_pgid) : false;

          // Copy the timing information from Timesets to the sim_timing_info object
          EVw_TimesetData* timing_data_evn_pgid  = (EVw_TimesetData*)sim_timing_info.GetTimesetData(evn_pgid);
          EVw_TimesetData* timing_data_odd_pgid  = (EVw_TimesetData*)sim_timing_info.GetTimesetData(odd_pgid);

          EVw_TimesetData* vm_timset_data_evn_pgid = Timesets_evn_pgid.GetData();
          
          if (timing_data_evn_pgid != NULL && vm_timset_data_evn_pgid != NULL && timing_data_odd_pgid != NULL) {
              for (gindex = 0; gindex < num_gcellids_evn_pgid; gindex++) {
                  int gcell = EVP_GCellID(unique_gcells_evn_pgid[gindex]).GetIdIndex ();
                  int orig_unique_cell_index = gcell_lookups_evn_pgid[gcell];
                  timing_data_evn_pgid[orig_unique_cell_index] = vm_timset_data_evn_pgid[gindex];
                  timing_data_odd_pgid[orig_unique_cell_index] = vm_timset_data_evn_pgid[gindex]; // copy evn to odd
                  
                  for (int mk = 0; mk < WFC_NUM_MARKERS; mk++) {
                      UTL_StateType state = timing_data_odd_pgid[orig_unique_cell_index].TSDrive[mk].State;
                      if(EVD_DriveStream::IsDriveEvent (state)) {
                          std::map<UTL_StateType,UTL_StateType>::iterator itr(invertMap.find(state));
                          if(itr != invertMap.end()) {
                              timing_data_odd_pgid[orig_unique_cell_index].TSDrive[mk].State = itr->second; // invert the evn state
                          }
                      }
                  }
              }
          }
          alreadyProcessedDiffDrivePins.insert(evn_pgid); // mark both pgids as done
          alreadyProcessedDiffDrivePins.insert(odd_pgid);
          continue;
      }

      IntArray& UniqueGcells = sim_timing_info.GetUniqueGCells(pin_pgid);
      
      // get the list of unique gcells
      int num_gcells = UniqueGcells.LargestDefined()+1;
      if (num_gcells <= 0) continue;

      int* gcellids = UniqueGcells.GetArray();

      // presize the SimTimingData for the correct number of elements.
      sim_timing_info.TimingInfoConfig(pin_pgid, num_gcells);
      
      // determine the list of gcells that need to be updated. Some of the Cells
      // in the UniqueGcells list may already have timing data. The dirty flags on
      // on the GCellLookup array.  Loop through the unique gcellds, check for dirty
      // add the dirty ones to the List of cells to get timing data from.

      IntArray& sm_gcell_lookups = sim_timing_info.GetGCellLookup(pin_pgid);
      int* gcell_lookups = sm_gcell_lookups.GetArray();
      int num_gcell_lookups = sm_gcell_lookups.LargestDefined() +1;

      VIntArray VMUniqueGCells (EVP_ID_Invalid, 16, num_gcells);
      int* unique_gcells = VMUniqueGCells.GetArray();
      int num_gcellids = 0;
      int gindex = 0;
      for (gindex = 0; gindex < num_gcells; gindex++) {
	int gcell = EVP_GCellID(gcellids[gindex]).GetIdIndex ();
	if (gcell < num_gcell_lookups) {
	  if (gcell_lookups[gcell] & 0x80000000) {
	    // need to get timing for this gcell, add it do the list of gcells to get and
	    // clear the dirty bit.
	    unique_gcells[num_gcellids++] = gcellids[gindex]; 
	    gcell_lookups[gcell] &= ~0x80000000;
	  }
	}
      }


      EVw_TimesetArray Timesets;
      EVO_PatSetup *pat_setup = EV_CURTP->GetActivePatSetup();
      if (pat_setup != NULL) {
	    boolean valid_timing = pat_setup->GetTimingInfoPerGCell (pin_pgid, VMUniqueGCells, Timesets);
      }

      // copy the timing infomration from Timesets to the sim_timing_info object
      EVw_TimesetData* timing_data  = (EVw_TimesetData*)sim_timing_info.GetTimesetData(pin_pgid);
      EVw_TimesetData* vm_timset_data = Timesets.GetData();
      const UNO_AliasMap *aliasMap = pat_setup->GetAliasMap(pin_pgid);
 

      if (aliasMap != NULL && timing_data != NULL && vm_timset_data != NULL) {
	for (gindex = 0; gindex < num_gcellids; gindex++) {
	    EVP_GCellID  gcell = EVP_GCellID(unique_gcells[gindex]);
	    char alias = gcell.GetAlias(pin_pgid);
	    int gcellv = gcell.GetIdIndex ();
	    if (aliasMap->GetAliasDirection(alias) == UNAM_DIR_OUTPUT || aliasMap->GetAliasDirection(alias) == UNAM_DIR_MASK) {
		vm_timset_data[gindex].TSDrive[0].State = UTL_DR_OFF;
		vm_timset_data[gindex].TSDrive[0].Time = 0;
	    }
	  
	  int orig_unique_cell_index = gcell_lookups[gcellv];
	  timing_data[orig_unique_cell_index] = vm_timset_data[gindex];
	}
      }
  }

  sim_timing_info.ClearFlag (EVD_SIMFlagWaiting);
  sim_timing_info.SetFlag (EVD_SIMFlagDone);
  sim_timing_info.ClearFlag (EVD_SIMFlagCollecting);
  
  char buff[40];
  sprintf(buff, "Reading timing data...");
  int16 mnum = PutMessageStr(buff);
  Notify(-1, EVD_ExecPatStatus, 0, mnum);  // Tell pattern debug tool that execution has completed
}


bool EVO_PatternDebug::
GetStartStopFromReference (const UTLDigitalSlice& slice, int &startCount, double& startTime, int &stopCount, double &refTime) const
{
    double cycleStartTime;
    startTime = EV_CURTP->Stage3()->TicksToTime(WFData.GetStart());
    // refTime is the absolute time from the begining of the pattern when multiple iteratations are requred to 
    // get response data for one duration. The start cycle for this set of samples is either the start of this
    // start cycle or the cycle at reftime.
    int64 startTimeTicks = (refTime == 0) ? WFData.GetStart() : EV_CURTP->Stage3()->TimeToTicks (refTime);
    startCount = GetExecStatus()->GetCycle(slice, startTimeTicks, cycleStartTime);
    refTime = cycleStartTime;

    int64 stopTime = WFData.GetStop();
    // GetCycle returns the start of the cycle in which stopTime falls. We want the end of that cycle so add the dataRatio.
    // That gives us the end cycle. Number of cycles is stop cycle - start cycle + some guardband;
    stopCount =  GetExecStatus()->GetCycle(slice, stopTime, cycleStartTime) + slice.GetDataRatio() - startCount + 10;
    return true;
}

////
//// get the starting cycle of the displayed debug data set
int EVO_PatternDebug::
GetStartCycle (const UTLDigitalSlice& slice) const
{
    double cycleStartTime;
    int64 startTime = WFData.GetStart();
    int startCycle = GetExecStatus()->GetCycle(slice, startTime, cycleStartTime);
    return startCycle;
}

//
// get the cycle count of the displayed debug data set
int EVO_PatternDebug::
GetStopCount (const UTLDigitalSlice& slice) const 
{
    double cycleStartTime;
    int64 stopTime = WFData.GetStop();
    int startCycle = GetStartCycle(slice);
    int stopCycle = GetExecStatus()->GetCycle(slice, stopTime, cycleStartTime);
    return (stopCycle - startCycle + 1);
}

double EVO_PatternDebug::
GetResolution () const
{
    return WFData.GetResolutionValue();
}

#endif			/* #if defined(PHASE_EXEC_LIB) */

/* ***************************************************************************** */
/* EVD_ExecStatus */

#if defined(PHASE_EXEC_LIB)

//
// Call the PatDebugFail model interface and reorganize the results into the form that pattern debug expects
bool PatDebugCollectFails(const EV_Pgid& pgid, EVD_FailData *fail_rec, EVD_ExecStatus *exec_rec, volatile boolean *abort_flag)
{
    if (fail_rec == NULL || exec_rec == NULL)
        return (false);

    unsigned nfails = 0;

    int exec_limit            = exec_rec->ReadyExecution(nfails);
    unsigned int ignore_count = exec_rec->GetIgnoreCount();
    unsigned int stop_count   = exec_rec->GetStopCount(); // FIXME need to add run-time DIGITAL driver statement override feature
    int pattern_row           = exec_rec->GetPatternRow(); // FIXME need to add run-time DIGITAL driver statement override feature

    fail_rec->Reset();
    EVO_PatSetup *pat_setup = EV_CURTP->GetActivePatSetup();
    if (!pat_setup)
        return (false);
    const char *thread_name = pat_setup->GetActiveBurstExec();
    if (!thread_name)
        return (false);

    EV_Cpgid cpgid = pat_setup->GetCpgid();
    EVP_PatternGroup *pgptr = cpgid.GetPatternGroup();
    fail_rec->SetContext(pat_setup);

    EV_VSegData SData;
    fail_rec->IncrementExecs();
    exec_rec->IncrementExecs(FALSE);
    UTL_PDFailsStruct FS;

    const vector<UTLDigitalSlice>& slices = pat_setup->GetDigitalSliceArray();
    vector<UTLDigitalSlice>::const_iterator slice_it;
    for(slice_it = slices.begin(); slice_it != slices.end(); slice_it++) {
	UTLDigitalSlice digSlice = *slice_it;
	EV_Pgid slicePins = pat_setup->GetPinsForSlice(digSlice);

	int npins = 0;
	int *pins = slicePins.GetPinList(npins);

	if (UTL_PatDebugFails((int)slicePins, EV_CURTP->GetDisplayableSite(), thread_name, exec_limit, false, 1, nfails, FS, ignore_count))
	    {
		int numSlice = FS.FailSlice.size();
		for (int slice = 0; slice < numSlice; slice++)
		    {
                        // fail data returned is based on the test counter, which is different from the cycle count because
                        // the test counter can be inhibited (usually for match loops and other non-deterministic constructs).
                        // so build a vector mapping the test counter to the cycle start time for the first cycle with that
                        // test count.
                        EV_VSegVectorMap VectorMap;
                        if (!pat_setup->GetSegmentVectorMap(FS.FailSlice[slice], 0, -1, VectorMap))
                            continue;
                        int numCycles = VectorMap.NumCycles;
                        int64 *cycleTimes = VectorMap.GetCycleTimeArray();
                        // inhibited counts are the number of cycles with the test counter inhibited. So the test
                        // counter for each cycle is the cycle count - the inhibited count
                        int *inhibitedCounts = VectorMap.GetInhibitedCountArray();
                        int numTestCounts = numCycles - inhibitedCounts[numCycles-1];
                        vector<int64> testCountTimes(numTestCounts, -1);
                        int lastTestCount = -1;
                        for (int cycleCount = 0; cycleCount < numCycles; cycleCount++)
                        {
                            int testCount = cycleCount - inhibitedCounts[cycleCount];
                            if (testCount != lastTestCount)
                            {
                                testCountTimes[testCount] = cycleTimes[cycleCount];
                                lastTestCount = testCount;
                            }
                        }
			int offs = 0;
			for (int ii = 0; ii < FS.FailLen[slice]; ii++)
			    {
                                try
                                {
                                    int failTestCount = FS.FailCycles[slice][ii];
                                    int64 failCycleStartTicks = testCountTimes[failTestCount-1]; // test count times is 0 based, failTestCount is 1-based
                                    for (int pw = 0; pw < FS.WordSize[slice]; pw++)
                                        {
                                            if (FS.Data[slice][offs] != 0)
                                                {
                                                    for (int pi = 0; pi < 32; pi++)
                                                        {
                                                            if (FS.Data[slice][offs] & (0x80000000 >> pi))
                                                                {
                                                                    int pindex = pw * 32 + pi;
                                                                    if (pindex < npins)
                                                                        {
                                                                            fail_rec->AddFail(failCycleStartTicks, pins[pindex]);
                                                                        }
                                                                }
                                                        }
                                                }
                                            offs++;
                                        }
                                }
                                catch (std::exception &e)
                                {
                                    //EVO_PatternDebug *parent = Parent.dref();
                                    //// error, can happen if the fail driver returned a test count that wasn't in the
                                    //// pattern simulation.
                                    //std::ostringstream errMsg << __PRETTY_FUNCTION__ << " internal error " << e.what();
                                    //mnum = parent->PutMessageStr(errMsg.str().c_str());
                                    //parent->Notify(-1, EVD_StatusMessage, 0, mnum);
                                    return false;
                                }
			    }
		    }
	    }
    }

    return true;
}

boolean EVD_ExecStatus::
ProcessExec()
{
    bool status = TRUE;
    int retStatus = 0;
    EVO_PatternDebug *parent = Parent.dref();
    if (parent != NULL) {
	int16 mnum = -1;
        EV_Pgid pgpins; // pattern group pins
	if (parent->ObjectUpdateNeeded())
	    status = ProcessUpdate();
	if (status == TRUE) {

	    char buff[512];
	    sprintf(buff, "Starting Pattern Execution...");
	    mnum = parent->PutMessageStr(buff);
	    parent->Notify(-1, EVD_StatusMessage, 0, mnum);
	    
	    EVD_FailData *fails = parent->GetFailData();
	    EVD_ExecStatus *exec = parent->GetExecStatus();
	    volatile boolean *abort = parent->GetHaltFlag();
	    if (EV_CURTP->GetActivePatSetup()) {
		EVO_PatSetup* pat_setup = EV_CURTP->GetActivePatSetup();
		EVD_HW_PatternData *pdata = parent->GetHWPatternData();
		if (pdata) pdata->Zap();  // remove the old data if it exists
		pgpins = pat_setup->GetPatSetupPatternPgid();
		PatDebugCollectFails(pat_setup->GetPatSetupPgid(), fails, exec, abort);
	    }
	    else  {
		sprintf(buff, "PatternDebug log data is unavailable.");
		mnum = parent->PutMessageStr(buff);
		parent->Notify(-1, EVD_StatusMessage, 0, mnum);
		return TRUE;
	    }
	    parent->CollectLowSpeedSettings(pgpins); // get low speed settings (pin modes)
	    parent->ReadPatternFlagState(); // pattern flags may have been changed by executing pattern
	    sprintf(buff, "Completed %d executions resulting in %d failing cycles.", fails->NumExecutions(), 
		    fails->NumFailCycles());
	    /* Before notification of the tools, all results must be placed! */	
	    mnum = parent->PutMessageStr(buff);
	}
	else
	    retStatus = -1;

	parent->Notify(-1, EVD_ExecPatStatus, retStatus, mnum);  // Tell pattern debug tool that execution has completed
	Parent->Notify(-1, EVD_FlagReadStatus, retStatus, mnum); // Trigger display of updated pattern flags
	return status;
    }
    return FALSE;
}

void UpdateContextSensitiveValues(EVD_ExecStatus *execStatus)
{
    if(execStatus != NULL) {
        static unsigned int lastBurstID = -1;
        UTL_BurstManager *burstManager = UTL_BurstManager::instance();
        if(burstManager != NULL) {
            UTL_PSBurstRTV &psBurstRTV = burstManager -> GetRTVCache(); 
            unsigned int ignore_count = psBurstRTV.GetIgnoreCount();
            std::stringstream ignore_count_ss;
            ignore_count_ss << ignore_count;
            execStatus -> SetIgnoreCount(ignore_count_ss.str().c_str());

            unsigned int stop_count = psBurstRTV.GetStopCount();
            std::stringstream stop_count_ss;
            stop_count_ss << stop_count;
            execStatus -> SetStopCount(stop_count_ss.str().c_str());

            std::stringstream pattern_row_ss;
            UTL_PSBurstManager *psBurstManager(burstManager -> GetActivePatSetup());
            if(psBurstManager != NULL) {
                UTL_PatternBurstExec *patternBurstExec(psBurstManager->GetActiveExec());
                if(patternBurstExec != NULL) {
                    if(patternBurstExec->GetExecType() == UTL_PatternBurstExec::BurstType) {
                        int pattern_row = psBurstRTV.GetPatternRow();
                        if(pattern_row >= 0)
                            pattern_row_ss << pattern_row;
                    }
                }
            }
            execStatus -> SetPatternRow(pattern_row_ss.str().c_str());
        }
    }
}

boolean EVD_ExecStatus::
ProcessLastExec()
{
    UTLDigitalSlice digSlice; // PAR MPT TBD
    EVO_PatternDebug *parent = Parent.dref();
    EVD_SimTimingInfo& sim_timing = parent->GetSimTimingData();
    sim_timing.ClearFlag(EVD_SIMFlagBlockExec);
    sim_timing.Zap();  // force sim timing data to be reloaded

    if (parent != NULL) {
        EV_Pgid pgpins; // pattern group pins
	char buff[512];
	// check that object is not dirty or there could be invalid jmp references.
	// added to fix situation where an edit was made in patternTool at a breakpoint
	// and patternDebug was brought up before being executed (SPR118969)
	if (parent->ObjectUpdateNeeded()) {
	    sprintf(buff, "Object dirty and needs to be reexecuted before tool can come up");
	    parent->SendStatusMessage(buff);
	    return FALSE;
	}
	sprintf(buff, "Starting collection of last failures...");
    	int16 mnum = parent->PutMessageStr(buff);
    	parent->Notify(-1, EVD_StatusMessage, 0, mnum);

	EVD_FailData *fails = parent->GetFailData();
	EVD_ExecStatus *exec = parent->GetExecStatus();
	volatile boolean *abort = parent->GetHaltFlag();
	int num_cycles = 0;
	int start_cycle = 0;
	EVO_PatSetup* pat_setup = EV_CURTP->GetActivePatSetup();
        if (pat_setup != NULL) {
	    if (pat_setup->TimingResolverHasErrors() == false) {
		const char *exec_str = pat_setup->GetActiveBurstExec();
		bool valid_exec = false;
		if (exec_str != NULL) {
		    // check to see if the burst contains non-deterministic patterns.
		    EV_VSegData VSegData;
                    const vector<UTLDigitalSlice>& slices = pat_setup->GetDigitalSliceArray();
                    vector<UTLDigitalSlice>::const_iterator slice_it;
                    for(slice_it = slices.begin(); slice_it != slices.end() && valid_exec == false; slice_it++) {
                        UTLDigitalSlice digSlice = *slice_it;

                        if (pat_setup->GetLastCycleInfo (digSlice, VSegData))
                            valid_exec = true;
                    }
		}
		if (valid_exec) {
		    pgpins = pat_setup->GetPatSetupPatternPgid();
		    UpdateContextSensitiveValues(exec);
		    PatDebugCollectFails(pgpins, fails, exec, abort);

		    // Get the pgid for first pattern in the burst, this is used to get the pattern pins display order.
		    // it is used GenPinList in the tool.
		    UTLBurstExecSupport exec(UTLBurstExecSupport::GetActiveBurstId());
		    const UTLBurstLoaderSupport burstLoader = exec.GetLoader();
		    UTL_BurstLoader *ldr = UTL_BurstLoader::GetLoaderByThreadID(burstLoader.GetID());
		    //EV_Pgid burstPgid = EV_Pgid::NIL;
		    if (ldr != NULL) {
			EVO_TIPattern *pat = (EVO_TIPattern *)ldr->GetFirstPattern();
			parent->SetFirstPat(pat);
		    }
		}
		else
		    fails->Reset();
	    }
	    else {
		sprintf(buff, "Timing Resolver has Errors.");
		mnum = parent->PutMessageStr(buff);
		parent->Notify(-1, EVD_StatusMessage, 0, mnum);
		return FALSE;
	    }
	}


        if (pat_setup == NULL) {
            sprintf(buff, "PatternDebug log data is unavailable.");
            mnum = parent->PutMessageStr(buff);
            parent->Notify(-1, EVD_StatusMessage, 0, mnum);
            return FALSE;
        }

        parent->CollectLowSpeedSettings(pgpins); // get low speed settings (pin modes)
	parent->ReadPatternFlagState(); // pattern flags may have been changed by executing pattern
	if (start_cycle > 0 && num_cycles > 0 && fails->NumFailCycles() == 0) {
	    sprintf(buff, "Collected 0 fails from the last execution for cycles %d to %d.", start_cycle, start_cycle+num_cycles);
	}
	else
	    sprintf(buff, "Collected %d failing cycles from last execution.", fails->NumFailCycles());
	/* Before notification of the tools, all results must be placed! */
    	mnum = parent->PutMessageStr(buff);
    	parent->Notify(-1, EVD_ColFailsStatus, 0, mnum);
	Parent->Notify(-1, EVD_FlagReadStatus, 0, mnum); // Trigger display of updated pattern flags
	return TRUE;
    }
    return FALSE;
}

boolean EVD_ExecStatus::
ProcessUpdate()
{
    EVO_PatternDebug *parent = Parent.dref();
    if (parent != NULL) {
	char buff[512];
	sprintf(buff, "Starting Object Update...");
    	int16 mnum = parent->PutMessageStr(buff);
    	parent->Notify(-1, EVD_StatusMessage, 0, mnum);
	boolean stat = TRUE;
	
	EVO_PatSetup* pat_setup = EV_CURTP->GetActivePatSetup();
	if (pat_setup != NULL) {
	    //	    if (dmsd_thread->ObjectDirty()) {
	    {
	    const char *tname = pat_setup->GetActiveBurstExec();
	    if (tname != NULL)
		sprintf (buff, "Updating PatRow %s...", EV_NS(tname));
	    else {
		int tindex = pat_setup->GetActivePatRow();
		sprintf (buff, "Updating PatSetup %s[%d]...", EV_NS(pat_setup->GetName()), tindex);
	    }
	    mnum = parent->PutMessageStr(buff);
	    parent->Notify(-1, EVD_StatusMessage, 0, mnum);
	    }
	}
	if (stat) {				/* update timing */
	    EVO_FlowNode *fn = EV_CURTP->GetActiveEVOFlowNode();
	    BaseSymbol *symbol = fn ? fn->GetExecuteObj() : NULL;
	    if (symbol && EVT_OBJ_IS_TEST(symbol)) {
		EVO_Test *test = (EVO_Test *) symbol;
		if (test && test->NeedReadyEntryObjects()) {
		    sprintf(buff, "Updating timing...");
		    EVO_Flow::UpdatePWT(); // Bring the PWT system up to date
		    test->ReadyEntryObjects();
		    if (pat_setup->TimingResolverHasErrors() == false) {
			mnum = parent->PutMessageStr(buff);
			parent->Notify(-1, EVD_StatusMessage, 0, mnum);
		    }
		    else {
			sprintf(buff, "Timing Resolver has Errors.");
			mnum = parent->PutMessageStr(buff);
			parent->Notify(-1, EVD_StatusMessage, 0, mnum);
			return FALSE;
		    }
		}
	    }
	}
	parent->ReadPatternFlagState(); // pattern flags may have been changed by executing pattern
			/* Before notification of the tools, all results must be placed! */
	sprintf(buff, "Object Update %s!", stat ? "Passed" : "Failed");
    	mnum = parent->PutMessageStr(buff);
    	parent->Notify(-1, EVD_ObjUpdateStatus, 0, mnum);
	Parent->Notify(-1, EVD_FlagReadStatus, 0, mnum); // Trigger display of updated pattern flags
	return stat;
    }
    return FALSE;
}





//
// This function is used by the model support to convert the start/stop
// times into cycle counts. It needs to adjust the results forward/backward
// to the nearest even frame boundary.
int EVD_ExecStatus::
GetCycle(const UTLDigitalSlice &slice, int64 time, double &startTime) const
{
    double ref_time = EV_CURTP->Stage3()->TicksToTime (time);
    EVO_PatSetup *pat_setup = EV_CURTP->GetActivePatSetup();
    if (pat_setup != NULL) {
	EV_VSegData data;
        int dataRatio = slice.GetDataRatio();
        int num_data = pat_setup->GetSegmentInfo (slice, ref_time, data);
        // roll cycle back to the last vector start
        int64 period = data.GetWFTPeriod();
        int64 startTic = (period != 0) ? (data.StartTic - (data.StartTic % period)) : data.StartTic;
        startTime = EV_CURTP->Stage3()->TicksToTime (startTic);
        int cycle = ((data.GetCount () - 1 ) / dataRatio) * dataRatio + 1;
        return cycle;
    }
    return 0;
}



// all_pins Allocate and Deallocated are caller responsiblity.
void EVD_ExecStatus::
GetPgid(EV_Pgid *pin_list, int num_pins, EV_Pgid &all_pins)
{
    for ( int i = 0; i < num_pins; i++) {
        EV_Pgid pinId = pin_list[i];
        all_pins += pinId;
    }
}

boolean EVD_ExecStatus::
SetupCaptureUnison(EVD_HWWaveformData &wfdata, EVD_HWWaveformStruct *waveform_struct, int num_segments, int &total_num_pins)
{
    boolean status = true;
    for (int seg = 0; seg < num_segments; seg++) {
        waveform_struct[seg].SegDataPtr = NULL;
        waveform_struct[seg].NumSlices = 1;
        waveform_struct[seg].Valid = TRUE;
        EVD_WFSegmentData *seg_data = wfdata.GetSegData (seg);
        if (seg_data != NULL) {
            total_num_pins += seg_data->GetNumPins ();
            waveform_struct[seg].SegDataPtr = seg_data;
        }
	else
	  status = false;
    }

    return status;
}



int EVD_ExecStatus::
BuildPinListUnison (EVD_HWWaveformStruct *waveform_struct,
		    int num_segments,
		    int *pin_list,
		    EVW_WFCStreamType *pin_type_list,
		    int* pin_seg_list,
		    int *res_pin_list,
		    int *res_channel_list,
		    int &num_res_pins,
		    int *scope_pin_list,
		    int *scope_channel_list,
		    int &num_scope_pins,
		    int *levels_index_list)
{
    int num_pins = 0;
    if ( !waveform_struct || !pin_list || !pin_type_list ) {
        return 0;
    }


    int site = EV_CURTP->GetDisplayableSite ();

    for (int seg = 0; seg < num_segments; seg++) {
        if (waveform_struct[seg].Valid) {
            int seg_num_pins = waveform_struct[seg].SegDataPtr->GetNumPins ();
            const int32 *seg_pin_list = waveform_struct[seg].SegDataPtr->GetPins ();
            const int32 *seg_pgid_list = waveform_struct[seg].SegDataPtr->GetPgids ();
            const int32 *seg_levels_list = waveform_struct[seg].SegDataPtr->GetLevelsIndex ();
            if ((seg_pin_list != NULL) && (seg_num_pins > 0)) {
                for (int pp = 0; pp < seg_num_pins; pp++) {
                    if (seg_levels_list[pp] == -1) {
		        pin_seg_list[num_pins] = seg;
                        pin_type_list[num_pins] = EVW_WFCResponse;
			res_channel_list[num_res_pins] = seg_pin_list[pp];
                        pin_list[num_pins] = res_pin_list[num_res_pins] = seg_pgid_list[pp];
                        levels_index_list[num_pins] = -1;
                        num_res_pins++;
                    }
                    else {
		        pin_seg_list[num_pins] = seg;
                        pin_type_list[num_pins] = EVW_WFCAnalogWaveform;
			scope_channel_list[num_scope_pins] = seg_pin_list[pp];
                        pin_list[num_pins] = scope_pin_list[num_scope_pins] = seg_pgid_list[pp];
                        levels_index_list[num_pins] = seg_levels_list[pp];
                        num_scope_pins++;
                    }
                    num_pins++;
                }
            }
        }
    }
    return num_pins;
}


boolean EVO_PatternDebug::
CollectLowSpeedSettings(EV_Pgid pgid)
{
    lowSpeedPins.Zap();
    lowSpeedSettings.Zap();

    if (!pgid.Valid())
         return FALSE;
    //
    // Get low speed settings for each pin
    int numPins = pgid.NumPins();
    for (int pinIndex = 0; pinIndex < numPins; pinIndex++)
    {
        int pin = pgid.GetPin(pinIndex);
        unsigned32 low_speed_flags = EVD_LS_NO_LOW_SPEED;
        UTL_DRV_MODE drv_mode;
        UTL_CMP_MODE cmp_mode;
        UTL_DIFF_MODE diff_mode;
        UTL_MUX_MODE mux_mode;

        UTL_GetPinModes(pin, EV_CURTP->GetDisplayableSite (), drv_mode, cmp_mode, diff_mode, mux_mode);
        switch (drv_mode)
        {
        case UTL_DRV_MODE_HIGH: low_speed_flags |= EVD_LS_D_HIGH; break;
        case UTL_DRV_MODE_LOW: low_speed_flags |= EVD_LS_D_LOW; break;
        case UTL_DRV_MODE_OFF: low_speed_flags |= EVD_LS_D_OFF; break;
        }
        switch (cmp_mode)
        {
        case UTL_CMP_MODE_MASK: low_speed_flags |= EVD_LS_CMP_MASK; break;
        case UTL_CMP_MODE_ACTIVE: low_speed_flags |= EVD_LS_C_FLOAT; break;
        case UTL_CMP_MODE_FLOAT: low_speed_flags |= EVD_LS_C_ACTIVE; break;
        }
        switch (diff_mode)
        {
        case UTL_DIFF_INPUT: low_speed_flags |= EVD_LS_DR_DIFF; break;
        case UTL_DIFF_OUTPUT: low_speed_flags |= EVD_LS_CMP_DIFF; break;
        case UTL_DIFF_BIDIRECT: low_speed_flags |= (EVD_LS_DR_DIFF | EVD_LS_CMP_DIFF); break;
        }
        switch (mux_mode)
        {
        case UTL_MUX_INPUT: low_speed_flags |= EVD_LS_DR_MUX; break;
        case UTL_MUX_OUTPUT: low_speed_flags |= EVD_LS_CMP_MUX; break;
        case UTL_MUX_BIDIRECT: low_speed_flags |= (EVD_LS_DR_MUX | EVD_LS_CMP_MUX); break;
        }
        if (mux_mode != UTL_MUX_NONE)
        {
            bool isPrimary = false;
            muxPartner[pinIndex] = EVW_WFCapture::GetMuxPartnerPgid(pin, isPrimary);
            muxIsPrimary[pinIndex] = isPrimary ? 1 : 0;
        }
        if (diff_mode != UTL_DIFF_NONE)
        {
            bool isPrimary = false;
            diffPartner[pinIndex] = EVW_WFCapture::GetDiffPartnerPgid(pin, isPrimary);
            diffIsPrimary[pinIndex] = isPrimary ? 1 : 0;
        }
        lowSpeedPins[pinIndex] = pin;
        lowSpeedSettings[pinIndex] = low_speed_flags;
    }
    return TRUE;
}


boolean EVD_ExecStatus::
ProcessHWWaveformsUnison()
{
    EVO_PatternDebug *parent = Parent.dref();
    if (parent != NULL) {
        EVD_HWWaveformData &wfdata = parent->GetWFData ();
        wfdata.SetFlag (EVD_HWDFlagCollecting);
        int total_num_pins = 0;
        int num_segments = wfdata.GetNumSegments ();
        EVD_HWWaveformStruct *waveform_struct = new EVD_HWWaveformStruct[num_segments];
        char buff[512];
        sprintf(buff, "Collecting Streams from Hardware: Initializing");
        parent->SendStatusMessage(buff);
        if (SetupCaptureUnison (wfdata, waveform_struct, num_segments, total_num_pins) == TRUE) {
            sprintf(buff, "Collecting Streams from Hardware: Initialization OK");
            parent->SendStatusMessage(buff);


	    VIntArray good_pins_seg (-1, 1, total_num_pins);
	    int32 *pin_seg_list = good_pins_seg.GetArray ();

            VIntArray good_pins (-1, 1, total_num_pins);
            VIntArray res_pins (-1, 1, total_num_pins);
            VIntArray res_channels (-1, 1, total_num_pins);

            VIntArray scope_pins (-1, 1, total_num_pins);
            VIntArray scope_channels (-1, 1, total_num_pins);
            VIntArray good_pins_types ((int)EVW_WFCNullType, 1, total_num_pins);
            int32 *pin_list = good_pins.GetArray ();
            int32 *res_pin_list = res_pins.GetArray ();
            int32 *res_channel_list = res_channels.GetArray ();
            int32 *scope_pin_list = scope_pins.GetArray ();
            int32 *scope_channel_list = scope_channels.GetArray ();
            // pin -> level index map.
            VIntArray good_levels_index (-1, 1, total_num_pins);
            int *levels_index_list = good_levels_index.GetArray ();
            EVW_WFCStreamType *pin_type_list = (EVW_WFCStreamType *)good_pins_types.GetArray ();
            // save
            EVW_WFDataLog *dlog = wfdata.GetDLogNew ();
            int num_res_pins = 0, num_scope_pins = 0;
            int num_pins = BuildPinListUnison (waveform_struct, num_segments, pin_list, pin_type_list, pin_seg_list, 
					       res_pin_list, res_channel_list, num_res_pins, 
					       scope_pin_list, scope_channel_list, num_scope_pins, levels_index_list);
            dlog->AddStreams (num_pins, (EV_Pgid *)pin_list, pin_type_list, NULL, NULL, TRUE);

	    EV_Pgid all_pgid = EV_CURTP->ev_GetCachedPgid();
	    EV_Pgid res_pgid = EV_CURTP->ev_GetCachedPgid();
	    //EV_Pgid spope_pgid = EV_CURTP->ev_GetCachedPgid();

            GetPgid((EV_Pgid *)pin_list, num_pins, all_pgid);

            EVW_WFCapture::ClearResponseWaveforms();

            unsigned int objectId = parent->GetID();
            UTL_WFCaptureSave(all_pgid, objectId);
            // response
            if ((res_pin_list != 0) && (dlog != NULL)) {
                sprintf(buff, "Collecting Response Streams from Hardware: %d Pins to Collect", num_res_pins);
                parent->SendStatusMessage(buff);
                GetPgid((EV_Pgid *)res_pin_list, num_res_pins, res_pgid);
                UTL_WFCaptureExecResponse(res_pgid, objectId);
//                UTL_PatDebugWFCaptureExecResponse(res_pgid, objectId, num_segments, num_pins, pin_seg_list, res_channel_list);
                sprintf(buff, "Collecting Response Streams from Hardware: DONE");
                parent->SendStatusMessage(buff);
		parent->SendWaveFormCompletionStatus(0);
            }

            EVW_WFCapture::ClearResponseWaveforms();

#if 0
            // Scope 
            good_pins.Zap();
            good_pins_seg.Zap();
            good_pins_types.Zap();
            pin_list = good_pins.GetArray ();
            pin_seg_list = good_pins_seg.GetArray ();
            pin_type_list = (EVW_WFCStreamType *)good_pins_types.GetArray ();
            VIntArray good_levels_index (-1, 1, total_num_pins);
            int *levels_index_list = good_levels_index.GetArray ();
            int num_scope_pins = BuildPinList (EVD_WFSegFlagScope, waveform_struct, num_segments, pin_list,
                        pin_seg_list, pin_type_list, levels_index_list);
            if (num_scope_pins > 0) {
                sprintf(buff, "Collecting Scope Streams from Hardware: %d Pins to Collect", num_scope_pins);
                parent->SendStatusMessage(buff);
                CollectScopeWaveformsUnison (EVD_HWWaveformData &wfdata, int *pin_list, EVW_WFCStreamType *pin_type_list, int *levels_index_list, int num_scope_pins)
                // UTL_PatDebugWFScopeExec();
                sprintf(buff, "Collecting Scope Streams from Hardware: DONE");
                parent->SendStatusMessage(buff);
		parent->SendWaveFormCompletionStatus(0);
            }
            else if (num_response_pins == 0) {
	      // no scope pins and no response pins, something is wrong 
                wfdata.SetFlag (EVD_HWDFlagError);
            }
#endif
            // restore
            UTL_WFCaptureRestore(objectId);
        }
        else {
            sprintf(buff, "Collecting Streams from Hardware: Initialization FAILED");
            parent->SendStatusMessage(buff);
            wfdata.SetFlag (EVD_HWDFlagError);
        }
        if (waveform_struct != NULL)
            delete [] waveform_struct;
        wfdata.ClearFlag (EVD_HWDFlagWaiting);
        wfdata.SetFlag (EVD_HWDFlagDone);
        wfdata.ClearFlag (EVD_HWDFlagCollecting);
        return TRUE;
    }
    return FALSE;
}
boolean EVD_ExecStatus::
ProcessHWWaveforms()
{
    if (EV_CURTP->getSessionType() == EVX_UNISON_SESSION_TYPE) {
        return (ProcessHWWaveformsUnison());
    }
    return FALSE;
}

//double EVD_ExecStatus::
//GetCommonMaxScanTime(EVD_HWWaveformData &wfdata, int num_segments) const
//{
//    double common_max_scan_time = TR_NO_FLOAT;
//    int total_num_pins = 0;
//    for (int seg = 0; seg < num_segments; seg++) {
//        EVD_WFSegmentData *seg_data = wfdata.GetSegData (seg);
//        if (seg_data != NULL) {
//            const int *seg_pins = seg_data->GetPins();
//            int num_pins = seg_data->GetNumPins();
//            if (seg_pins && num_pins > 0) {
//                for (int pin_index = 0; pin_index < num_pins; pin_index++) {
//                    double max_scan_time = GetMaxScanTime(seg_pins[pin_index]);
//                    if (max_scan_time < common_max_scan_time) {
//                        common_max_scan_time = max_scan_time;
//                    }
//                }
//            }
//        }
//    }
//    return ((common_max_scan_time == TR_NO_FLOAT) ? EVw_MAX_SCAN_TIME : common_max_scan_time);
//}
//
// Get the maximum time span which can be captured in a single pass of capture.
// This is limited by the log depth and resolution time between log positions
//double EVD_ExecStatus::
//GetMaxScanTime(int testerChan) const
//{
//    bool hdmode = false;                         // whether or not we are in 32-channel mode
//    double log_resolution = EVw_MAX_RESOLUTION;  // Standard capture log resolution
//    if (testerChan != -1) {
//        evTestChAttr *TChAttrPtr = EV_CURTP -> GetTesterChannelAttr (testerChan);
//        if (TChAttrPtr != NULL)
//            hdmode = TChAttrPtr -> IsAttrFlagSet (evAttr_MD32CH);
//    }
//    int log_depth = EVw_MAX_TRANSITIONS;        // This is the standard log depth
//    if (hdmode) {
//        log_depth /= 2;                         // in 32-channel mode, there is only half of the log depth
//    }
//    return (log_depth * log_resolution);
//}



#endif			/* #if defined(PHASE_EXEC_LIB) */



EVD_HW_PatternData* EVO_PatternDebug::
GetHWPatternData()
{
    EVD_HW_PatternData* hw_pdata = NULL;
    if (EV_CURTP->GetActivePatSetup () != NULL) {  
	hw_pdata = HWPatternData.dref();
	if (hw_pdata == NULL) {
	    hw_pdata = new(BASE_SHMINFO) EVD_HW_PatternData();
	    HWPatternData = *hw_pdata;
	}
    }
    return hw_pdata; 
}


/***************************************************************************/
/* EVD_FlagStatus class
*/
const char *EVD_PatternFlagColumnTypesString[] = {
        "Flag Name",    // EVD_PDFlagNameColumn
        "State",        // EVD_PDFlagStateColumn
        "On",           // EVD_PDFLagOnColumn
        "Off",          // EVD_PDFLagOffColumn
        "No Change"     // EVD_PDFLagNoChangeColumn
};

const char *EVD_PatternFlagStateString[] = {
   "ON",        // EVD_PDFLagOnState
   "OFF",       // EVD_PDFLagOffState
   "NO CHANGE"  // EVD_PDFLagNoChangeState
};

const char *EVD_PatternFlagEXString[] = { // length of this needs to match numPatternFlagRows
   "COLUMN NAME", // 
   "F1",          // EVD_PDFlag1
   "F2",          // EVD_PDFlag2
   "F3",          // EVD_PDFlag3
   "CPU FLAG"    // EVD_PDContinueFlag //AA. //"CONT FLAG"    // EVD_PDContinueFlag
};

// Returns the number of flags rows (incl. the header) in the UI. 
// Row index 0 is for the header, rows 1 through n are data rows
//int EVD_FlagStatus::
//GetNumPatternFlagRows () const
//{
//    return numPatternFlagRows;
//}

// Returns cell content for the given row and column. Row index 0 
// will return the header strings. The Method will return Null for columns 
// EVD_PDFLagOnColumn, EVD_PDFLagOffColumn, and EVD_PDFLagNoChangeColumn when row index >= 1
const char *EVD_FlagStatus::
GetPatternFlagCellString (int row, EVD_PatternFlagColumnTypes type) const
{
    const char *returnString = NULL;
    if (row >= 0 && row < numPatternFlagRows)
    {
        if (row == 0 && type >= 0 && type <= EVD_PDFLagNoChangeColumn) // first row, return column header
        {
            returnString = EVD_PatternFlagColumnTypesString[type];
        }
        else if (type == EVD_PDFlagNameColumn) // first column, return row name
        {
            returnString = EVD_PatternFlagEXString[row];
        }
        else if (type == EVD_PDFlagStateColumn) // return ON if flag is true, OFF if flag is false
        {
            bool flagState = false;
            returnString = (hardwareFlagState[row] == EVD_PDFLagOnState)  ? 
	       EVD_PatternFlagStateString[EVD_PDFLagOnState] : EVD_PatternFlagStateString[EVD_PDFLagOffState];
        }
    }
    return returnString;
}

// Sets the pattern flag state for the given column to TRUE (there is no reset method). 
// Row index starts at 1 for data rows. This method returns TRUE for valid addressing, FALSE otherwise.
boolean EVD_FlagStatus::
SetPatternFlag (int row, EVD_PatternFlagColumnTypes type)
{
    bool rval = true;

    if (row < 0 || row > numPatternFlagRows)      // check for illegal row
        rval = false;

    else if (GetPatternFlagCellType (row, type)!= EVD_PDCellUserDefined) // only settable if it's a user defined field
        rval = false;

    else switch (type)
    {
        case EVD_PDFLagOnColumn:       userFlagSettings[row] = EVD_PDFLagOnState; break;
        case EVD_PDFLagOffColumn:      userFlagSettings[row] = EVD_PDFLagOffState; break;
        case EVD_PDFLagNoChangeColumn: userFlagSettings[row] = EVD_PDFLagNoChangeState; break;
        default: rval = false;
    }
    return rval;
}

// Returns a boolean value for the given row and column
boolean EVD_FlagStatus::
GetPatternFlag (int row, EVD_PatternFlagColumnTypes type) const
{
    bool rval = true;
    if (row <= 0 || row > numPatternFlagRows)
    {
        rval = false; // this should be error
    }
    else
    {
        switch (type) {
        case EVD_PDFlagStateColumn:    rval = (hardwareFlagState[row] == EVD_PDFLagOnState); break;
        case EVD_PDFLagOnColumn:       rval = (userFlagSettings[row] == EVD_PDFLagOnState); break;
        case EVD_PDFLagOffColumn:      rval = (userFlagSettings[row] == EVD_PDFLagOffState); break;
        case EVD_PDFLagNoChangeColumn: rval = (userFlagSettings[row] == EVD_PDFLagNoChangeState); break;
        default: rval = false; // this should be error
        }
    }
    return rval;
}

// Returns the cell type for the given row / column. 
EVD_PatternFlagCellType  EVD_FlagStatus::
GetPatternFlagCellType (int row, EVD_PatternFlagColumnTypes type) const
{
    EVD_PatternFlagCellType rval = EVD_PDCellTypeUnknown;

    if (row < 0 || row > numPatternFlagRows)
        rval = EVD_PDCellTypeUnknown;

    // first row is column headings, first column is row names, second column is read-only state
    else if (row == 0 || type == EVD_PDFlagNameColumn || type == EVD_PDFlagStateColumn)
        rval = EVD_PDCellLabel;

    // continue flag cannot be set to true, hence this field is not selectable
    else if (row == EVD_PDContinueFlag && type == EVD_PDFLagOnColumn)
        rval = EVD_PDCellNonEditable;

    // all of the other cells can be changed by the user
    else
        rval = EVD_PDCellUserDefined;

    return rval;
}

// API for applying the user values to the hardware
void EVD_FlagStatus::
ApplyPatternFlags () const
{
#if defined(PHASE_EV_LIB) // this can only be called from the tools
    Parent->ExecuteCommand(EVD_ApplyFlags);
#endif
#if defined(PHASE_EXEC_LIB) // this can only be called on the evtc
    // figure out if we are in hardware multisite (NOT SUPPORTED AT PRESENT)
    UTLBurstExecSupport activeExec(UTLBurstExecSupport::GetActiveBurstId());
    bool hwms = ((activeExec.Valid()) && (activeExec.GetBurstStatus() & UTL_PB_HAS_PER_SITE_EXECUTE)) ? true : false;
    //
    // set/reset the pattern flags (F1, F2, F3)
    for (int row = EVD_PDFlag1; row <= EVD_PDFlag3; ++row) {
        UTL::DIGITAL_FLAG flag = UTL::DIGITAL_FLAG_F1;
        switch (row) {
            case EVD_PDFlag1:        flag = UTL::DIGITAL_FLAG_F1;  break;
            case EVD_PDFlag2:        flag = UTL::DIGITAL_FLAG_F2;  break;
            case EVD_PDFlag3:        flag = UTL::DIGITAL_FLAG_F3;  break;
            case EVD_PDContinueFlag: flag = UTL::DIGITAL_FLAG_CPU; break;
            default: /* Should not come here */ break;
        }
        if ((userFlagSettings[row] == EVD_PDFLagOnState) || (userFlagSettings[row] == EVD_PDFLagOffState)) {
            UTL::BoolM value((userFlagSettings[row] == EVD_PDFLagOnState) ? true : false);
            UTL_PatDebugDigitalSetFlag(flag, value);
        }
    }
    //
    // set the continuous / cpu flag, you can only set it off
    if (userFlagSettings[EVD_PDContinueFlag] == EVD_PDFLagOffState) {
        UTL::DIGITAL_FLAG flag = UTL::DIGITAL_FLAG_CPU;
        UTL::BoolM value(false);
        UTL_PatDebugDigitalSetFlag(flag, value);
    }
    char buff[80];
    sprintf(buff, "Wrote pattern flags to hardware.");
    int mnum = Parent->PutMessageStr(buff);
    Parent->Notify(-1, EVD_FlagApplyStatus, true, mnum); // tell patterndebug tool that flags have been applied
#endif
}

// read the state of the requested pattern flag from the hardware
bool EVD_FlagStatus::
ReadPatternFlagState () 
{
    bool rval = true;
    // PHASE_EV_LIB means the function was called from the tool. We need to send a command
    // to the evtc to actually read the data from the hardware.
#if defined (PHASE_EV_LIB)
    Parent->ExecuteCommand(EVD_QueryFlag);
#endif
#if defined (PHASE_EXEC_LIB)
    // This function is being executed on the evtc. Go ahead and read the data.
    // figure out if we are in hardware multisite (NOT SUPPORTED AT PRESENT)
    UTLBurstExecSupport activeExec(UTLBurstExecSupport::GetActiveBurstId());
    bool hwms = ((activeExec.Valid()) && (activeExec.GetBurstStatus() & UTL_PB_HAS_PER_SITE_EXECUTE)) ? true : false;
    //
    // get the pattern flags
    for (int row = EVD_PDFlag1; row <= EVD_PDContinueFlag; ++row) {
        UTL::DIGITAL_FLAG flag = UTL::DIGITAL_FLAG_F1;
        switch (row) {
            case EVD_PDFlag1:        flag = UTL::DIGITAL_FLAG_F1;  break;
            case EVD_PDFlag2:        flag = UTL::DIGITAL_FLAG_F2;  break;
            case EVD_PDFlag3:        flag = UTL::DIGITAL_FLAG_F3;  break;
            case EVD_PDContinueFlag: flag = UTL::DIGITAL_FLAG_CPU; break;
            default: /* Should not come here */ break;
        }
	UTL::BoolM value(false), simValue(false);
	UTL_PatDebugDigitalReadFlag (flag, value, simValue);
	hardwareFlagState[row] = (value == true) ? EVD_PDFLagOnState : EVD_PDFLagOffState;
    }
#endif
    return rval;
}

void EVD_FlagStatus::
DebugDump( FILE* the_file, unsigned int the_indent) const
{
    const int field_width = 12;
    int indent = the_indent;
    fprintf(the_file, "\n%*sDebugDump of EVD_FlagStatus:\n", indent, "");
    indent += 4;
    for (int row = 0; row < numPatternFlagRows; row++)
    {
        fprintf(the_file, "%*s", indent, "");
        for (int col = 0; col < numPatternFlagCols; col++)
        {
	   char buf[80];
            const char* string = GetPatternFlagCellString (row , (EVD_PatternFlagColumnTypes)col);
            if (string == NULL)
                string = GetPatternFlag (row, (EVD_PatternFlagColumnTypes)col) ? "TRUE" : "FALSE";
	    EVD_PatternFlagCellType cellType = GetPatternFlagCellType(row,(EVD_PatternFlagColumnTypes)col); 
	    char typeChar = ' ';
	    switch (cellType) {
	       case EVD_PDCellLabel: typeChar = '"'; break;
	       case EVD_PDCellUserDefined: typeChar = '+'; break;
	       case EVD_PDCellNonEditable: typeChar = '-'; break;    
	    }
	    sprintf (buf, "%c%s%c", typeChar, EV_NS(string), typeChar);

            fprintf(the_file, "%*s", field_width, EV_NS(buf));
        }  
        fprintf(the_file, "\n");
    }
    indent -= 4;
    fprintf(the_file, "\n%*sEnd DebugDump of EVD_FlagStatus\n", indent, "");
}

/* ***************************************************************************** */
//
// The EVD_PatDebugDataSet class manages the data retrieval for the Pattern Debug Tool.
// The class maintains an array pointers to EVD_SegVMap objects that are used to
// hold the data for each segment.
//
EVD_PatDebugDataSet::
EVD_PatDebugDataSet( void ) :
    m_patsetup (NULL),
    m_debugobject (NULL),
    m_start (-1),
    m_end (-1),
    ForceReload(false),
    NumDigitalSlices(0),
    Slice(BASE_SHMINFO,-1, 0),
    SegInfoArray(BASE_SHMINFO,0, 1),
    SegVMapArray(BASE_SHMINFO,0, 1),
    PgidSegLookup(BASE_SHMINFO,-1,10),
    SetupCache ()
{
}

EVD_PatDebugDataSet::
EVD_PatDebugDataSet( const EVD_PatDebugDataSet &other ) :
    m_patsetup (other.m_patsetup),
    m_debugobject (other.m_debugobject),
    m_start (other.m_start),
    m_end (other.m_end),
    NumDigitalSlices(other.NumDigitalSlices),
    SegInfoArray(other.SegInfoArray),
    SegVMapArray(other.SegVMapArray),
    Slice(other.Slice),
    PgidSegLookup(other.PgidSegLookup),
    SetupCache (other.SetupCache)
{
}

EVD_PatDebugDataSet::
~EVD_PatDebugDataSet()
{
    Zap();
}

EVD_PatDebugDataSet &EVD_PatDebugDataSet::
operator = ( const EVD_PatDebugDataSet &other )
{
    if (this==&other) return *this;
    Zap();
    m_patsetup = other.m_patsetup;
    m_debugobject = other.m_debugobject;
    m_start = other.m_start;
    m_end = other.m_end;
    NumDigitalSlices = other.NumDigitalSlices;
    Slice = other.Slice;
    SegInfoArray = other.SegInfoArray;
    SegVMapArray = other.SegVMapArray;
    PgidSegLookup = other.PgidSegLookup;
    SetupCache = other.SetupCache;
    return *this;
}
 
//
// Clear out the data
//
void EVD_PatDebugDataSet::
Zap()
{
    if (NumDigitalSlices) {
	EVD_SegInfo** seg_info = (EVD_SegInfo**) SegInfoArray.GetArray();
	EVD_SegVMap** seg_vmap = (EVD_SegVMap**) SegVMapArray.GetArray();
	for (int ii = 0; ii < NumDigitalSlices; ii++) {
	    if (seg_vmap[ii])
		delete seg_vmap[ii];
	    if (seg_info[ii])
		delete seg_info[ii];
	}
    }
    m_start = -1;
    m_end = -1;
    NumDigitalSlices = 0;
    Slice.Zap();
    SegVMapArray.Zap();
    SegInfoArray.Zap();
    PgidSegLookup.Zap();
    SetupCache.Zap();
} 

//
// Attach the current active thread. Returns 0 if the thread was successfully
// attached.
//
int EVD_PatDebugDataSet::
AttachActiveThread()
{
    int status = EVPD_ErrMissingThread;
    m_patsetup = EV_CURTP->GetActivePatSetup();
    if (m_patsetup) {
	status = EVPD_NoError;
    }
    return status;
}

//
// Attach the object to the active thread, retrieve the number of segments and
// initialize the data for these segments.  Initialization includes allocation of
// memory for the segment, retrieving a list of pins for each segment and a default
// pin display list. Also initialize a lookup array for mapping pgid to the segment.
// Returns 1 if successful.
//
int EVD_PatDebugDataSet::
InitializeContext()
{
    int status = EVPD_NoError;

    // first clear out any existing data
    Zap();
    if (TR_DEBUG (TR_APG_SELECT, BIT_17, 0)) {
        tr_error_handler (ERR_YES_NO, EV_OBJLOAD, TR, "ERROR_1_STR", 0, __FILE__, __LINE__,
    						"Attach debugger to patternDebugTool");
    }

    // update ignoreCount and stopCount from execStatus 
    UTL_BurstManager *burstManager = UTL_BurstManager::instance();
    if(burstManager != NULL) {
        UTL_PSBurstRTV &psBurstRTV = burstManager -> GetRTVCache(); 
       	EVD_ExecStatus* exec = (m_debugobject) ? m_debugobject->GetExecStatus() : NULL;
        if (exec) {
            unsigned int ignore_count = exec->GetIgnoreCount();
            unsigned int stop_count   = exec->GetStopCount();
            // update ignoreCount and stopCount in RTV cache for EV_LIB
            psBurstRTV.SetExecFields(ignore_count, stop_count, -1);
        }
    }


    // Attach the active thread
    status = AttachActiveThread();
    // check that object is not dirty or there could be invalid jmp references.
    // added to fix situation where and edit was made in patternTool at a breakpoint
    // and patternDebug was brought up before being executed (SPR118969)
    if (m_debugobject && m_debugobject->ObjectUpdateNeeded()) {
	char buff[512];
	sprintf(buff, "Object dirty and needs to be reexecuted before tool can come up");
	m_debugobject->SendStatusMessage(buff);
	status = EVPD_ErrMissingThread;
    }
    if (status)
	return status;


    // Retrieve the number of segments in this thread
    const vector<UTLDigitalSlice> &slices = m_patsetup->GetDigitalSliceArray();
    NumDigitalSlices = slices.size();

    if (NumDigitalSlices == 0)
	return EVPD_ErrNoSegments;

    // allocate space for the segment array;
    SegVMapArray.PreSize(NumDigitalSlices);
    EVD_SegVMap** seg_vmap = (EVD_SegVMap**)SegVMapArray.GetArray();
    SegInfoArray.PreSize(NumDigitalSlices);
    EVD_SegInfo** slice_info = (EVD_SegInfo**)SegInfoArray.GetArray();
    Slice.PreSize(NumDigitalSlices);

    for (int sliceIndex = 0; sliceIndex < NumDigitalSlices; sliceIndex++) {
        SetDigitalSlice (sliceIndex, slices[sliceIndex]);

	seg_vmap[sliceIndex] =  new EVD_SegVMap(slices[sliceIndex], m_patsetup, m_debugobject);
	slice_info[sliceIndex] = new EVD_SegInfo(this);

	// retrieve the bounds for the segment. return values are not used, but this
        // initializes the segvmap structure
	int32 max_cycle;
	int64 max_time;
	int local_status = GetSegBounds (sliceIndex, max_cycle, max_time);

	const char* segname = GetDomainName(sliceIndex);
	slice_info[sliceIndex]->SetSegName(segname, seg_vmap[sliceIndex]);
        //
	// get the list of pins for this slice and copy it into the seg_vmap
	if (local_status == 0)
	    local_status = seg_vmap[sliceIndex]->GeneratePinList();

	// initialize a display pin array with a signal header
	if (local_status == 0)
	    local_status = seg_vmap[sliceIndex]->LoadInitialDisplayPinList();

	// generate segment lookup for pin list
	if (local_status == 0) {
	    int num_pins;
	    const EV_Pgid* plist = GetPinList(sliceIndex, num_pins);
	    for (int ii = 0; ii < num_pins; ii++) {
		EV_Pgid pin = plist[ii];
		if (PgidSegLookup[pin] != -1 || pin.IsGroup())
		    local_status = EVPD_ErrPgidReusedOrGroup; // pgid already assigned or is a group
		else
		    PgidSegLookup[pin] = sliceIndex;
	    }
	}
	if (local_status && status == 0)
	    status = local_status;
    }

    return status;
}

void EVD_PatDebugDataSet::
Config (const EVD_SetupDef &setup)
{
    SetupCache.SetResolution (setup.GetResolution ());
    SetupCache.SetVoltageStep (setup.GetVoltageStep ());
    SetupCache.InitLevelsTable (setup.GetGlobalLevelsTable ());
    int num_cols = setup.NumColumns (FALSE); /* get the whole list (non-filtered) */
    const EVD_SetupColumn_t *cols = setup.GetColumns (FALSE); /* get the whole list (non-filtered) */
    if ((cols != NULL) && (num_cols > 0)) {
	for (int ii = 0; ii < num_cols; ii++) {
	    if (cols[ii].Type == EVD_ShowPins) {
		EVD_SegVMap *segvmap = GetSegVMapPtr (cols[ii].Seg);
		if (segvmap != NULL) {
		    segvmap->Config (setup, ii);
		}
	    }
	}
    }
}

void EVD_PatDebugDataSet::
SetDebugObject (EVO_PatternDebug *debug)
{
    m_debugobject = debug;
}

EVO_PatternDebug *EVD_PatDebugDataSet::
GetDebugObject ()
{
    return m_debugobject;
}

// retrieve the number of segments in the current thread
int EVD_PatDebugDataSet::
GetNumSlice ()
{
    return Slice.LargestDefined() + 1;
}

const char * EVD_PatDebugDataSet::
GetDomainName (int sliceIndex) const
{
    return ""; // PAR MPT TBD
}

UTLDigitalSlice EVD_PatDebugDataSet::
GetDigitalSlice(int sliceIndex)
{
    if (sliceIndex >= 0 && (sliceIndex < Slice.LargestDefined()+1))
    {
        int sliceValue = Slice[sliceIndex];
        return UTLDigitalSlice(sliceValue >> 16, sliceValue & 0xffff);
    }
    return UTLDigitalSlice(-1, 0);
}

uint32_t EVD_PatDebugDataSet::
GetDigitalSliceAsInt(int sliceIndex)
{
    return ((uint32_t)Slice[sliceIndex]);
}

void EVD_PatDebugDataSet::
SetDigitalSlice (int sliceIndex, const UTLDigitalSlice &slice)
{
    Slice[sliceIndex] = (slice.GetDomainId() << 16) | (slice.GetDataRatio() & 0xffff);
}

//----------------------------------------------------------------------------
// Check for any segment lookup error conditions. These will prevent the 
// pattern debug object from being executed. Errors include indefinite
// loops, jsri usage, etc. This calls the GetStartStop method on the 
// segment lookup object to verify the pattern data.
//----------------------------------------------------------------------------
int  EVD_PatDebugDataSet::
CheckSegmentLookup()
{
  int status = EVPD_NoError;

  if (m_patsetup == NULL)
    status = EVPD_ErrMissingThread;

  if (status == 0) {
    EVD_SegVMap** seg_vmap = (EVD_SegVMap**)SegVMapArray.GetArray();
    
    for (int iseg = 0; iseg < NumDigitalSlices; iseg++) {
      int local_status = seg_vmap[iseg]->CheckSegmentLookup();
      if (local_status > 0 && local_status != EVPD_ErrStartOutOfTimeRange)
	status = local_status;
    }
  }


  return status;
}


//
// Retrieve a basic vector/cycle map for all segments given a start/stop time.
// The range is increased to provide a larger data set for window access. If
// the start/stop is within the larger set, the window is simply set, otherwise
// a new large data set will be retrieved.
//
int EVD_PatDebugDataSet::
GetPatternData (int64 frame_start, int64 frame_end)
{
    int status = EVPD_NoError;
    int iseg;

    if (m_patsetup == NULL)
	status = EVPD_ErrMissingThread;

    if (status == 0 && (frame_start > frame_end))
	status = EVPD_ErrEndBeforeStart;

    EVD_SegVMap** seg_vmap = (EVD_SegVMap**)SegVMapArray.GetArray();

    // check if the required data is already available
    if (status == 0 && (frame_start < m_start || frame_end > m_end || IsForceReload())) {
        if (m_debugobject != NULL) {
	    m_debugobject->ZapWFData ();
	    //	    m_debugobject->ZapSimTimingData();
	}
	int factor = 3;
	// Need to add code to calculate larger range to retrieve
	int64 range = frame_end - frame_start;
	// calculate the amount of time on each side of the range
	int64 extra = range*factor;

	// now calculate limits for retrieval
	int64 full_start = (frame_start < extra) ? 0 : frame_start - extra;
	int64 full_end = frame_end + extra;

	if (full_start > full_end)
	    full_start = full_end;

	// retrieve map for pattern data for each segment
	for (iseg = 0; iseg < NumDigitalSlices; iseg++) {
            int32 max_cycle = -1;
            int64 max_time = -1;
            int local_status = seg_vmap[iseg]->GetSegBounds(max_cycle, max_time, IsForceReload());
            // -1 because otherwise it runs foul of checks vs. the end of the segment
            if (local_status == 0 && full_start >= max_time)
                continue;
            full_end = min(full_end, (max_time - 1)); 

	    EVD_SegInfo* seg_info = GetSegInfoPtr(iseg);
	    if (seg_vmap[iseg] == NULL || seg_info == NULL) continue;
	    seg_info->Zap();
	    local_status = seg_vmap[iseg]->GetPatternData(full_start, full_end);
	    if (local_status == 0)
		local_status = seg_vmap[iseg]->LoadVectorMap(GetSegInfoPtr(iseg));
	    if (local_status > 0 && local_status != EVPD_ErrStartOutOfTimeRange)
		status = local_status;
	}

	ResetForceReload();
	if (status == 0) {
	    m_start = full_start;
	    m_end = full_end;
	}
    }
    // use the frame range to determine index range for each segment
    if (status == 0) {
	for (iseg = 0; iseg < NumDigitalSlices; iseg++) {
	    if (seg_vmap[iseg] == NULL) continue;
	    seg_vmap[iseg]->LoadViewWindow(GetSegInfoPtr(iseg), frame_start, frame_end);
	}
    }

    return status;
}

EVD_SegInfo* EVD_PatDebugDataSet::
GetSegInfoPtr (int SegId)
{
    if (!ValidSlice(SegId))
	return (EVD_SegInfo*) NULL;

    return (EVD_SegInfo*)SegInfoArray[SegId];
}

EVD_SegVMap* EVD_PatDebugDataSet::
GetSegVMapPtr (int SegId)
{
    if (!ValidSlice(SegId))
	return (EVD_SegVMap*) NULL;

    return (EVD_SegVMap*)SegVMapArray[SegId];
}

//
// Retrieve the number of cycles of data retrieved in the EVD_SegVMap class.
//
int EVD_PatDebugDataSet::
GetNumCycles (int SegId)
{
    if (!ValidSlice(SegId))
	return EVPD_InvalidSegId;

    EVD_SegVMap* seg_vmap = GetSegVMapPtr(SegId);
    if (seg_vmap == NULL)
	return 0;
    return seg_vmap->GetNumCycles();
}

//
// Retrieve the maximum number of cycles and total time for the segment.
//
int EVD_PatDebugDataSet::
GetSegBounds (int sliceIndex, int32 &max_cycle, int64 &max_time)
{
    max_cycle = 0;
    max_time = 0;
    if (!ValidSlice(sliceIndex))
        return EVPD_InvalidSegId;

    EVD_SegVMap* seg_vmap = GetSegVMapPtr(sliceIndex);
    if (seg_vmap == NULL)
	return EVPD_ErrNoSegments;
    return seg_vmap->GetSegBounds(max_cycle, max_time);
}

//
// Retrieve the smallest period in this thread in the segment (-1 if there is an error)
//
int64 EVD_PatDebugDataSet::
GetMinPeriod (int SegId)
{
    if (!ValidSlice(SegId))
        return (int64)EVPD_InvalidSegId;

    EVD_SegVMap* seg_vmap = GetSegVMapPtr(SegId);
    if (seg_vmap == NULL)
	return (int64)0;

    return seg_vmap->GetMinPeriod();
}



//
// Retrieve the total number of pins defined for this segment from the EVD_SegVMap class.
//
int EVD_PatDebugDataSet::
GetNumPins (int SegId)
{
    if (!ValidSlice(SegId))
        return 0;

    EVD_SegVMap* seg_vmap = GetSegVMapPtr(SegId);
    if (seg_vmap == NULL)
	return 0;
    return seg_vmap->GetNumPins();
}

//
// Retrieve the list of pgids defined for this segment from the EVD_SegVMap class.
//
const EV_Pgid* EVD_PatDebugDataSet::
GetPinList (int SegId, int &num_pins)
{
    if (!ValidSlice(SegId))
        return (const EV_Pgid*) NULL;

    EVD_SegVMap* seg_vmap = GetSegVMapPtr(SegId);
    if (seg_vmap == NULL)
        return (const EV_Pgid*) NULL;
    return seg_vmap->GetPinList(num_pins);
}

//
// Retrieve the list of display pgids defined for this segment 
// from the EVD_SegVMap class.
//
const EV_Pgid* EVD_PatDebugDataSet::
GetDisplayPinList (int SegId, int &num_pins)
{
    if (!ValidSlice(SegId))
        return (const EV_Pgid*) NULL;

    EVD_SegVMap* seg_vmap = GetSegVMapPtr(SegId);
    if (seg_vmap == NULL)
        return (const EV_Pgid*) NULL;
    return seg_vmap->GetDisplayPinList(num_pins);
}

void EVD_PatDebugDataSet::
LoadHWWaveformData ()
{
    if (m_debugobject != NULL) {
	EVD_HWWaveformData &wfdata = m_debugobject->GetWFData ();
	if (!wfdata.CheckFlag (EVD_HWDFlagWaiting)) {
	    wfdata.Reset ();
	    wfdata.SetFlag (EVD_HWDFlagWaiting);
	    wfdata.SetFlag (EVD_HWDFlagDoingInit);
	    wfdata.SetStart (m_start);
	    wfdata.SetStop (m_end);
	    wfdata.SetResolution (SetupCache.GetResolution ());
	    wfdata.SetVoltageStep (SetupCache.GetVoltageStep ());
	    wfdata.InitLevelsTable (SetupCache.GetLevelsTable ());
	    int NumSlices = GetNumSlice ();
	    wfdata.InitSegments (NumSlices);
	    for (int sliceIndex = 0; sliceIndex < NumSlices; sliceIndex++) {
		EVD_WFSegmentData *seg_data = wfdata.GetSegData (sliceIndex);
		if (seg_data != NULL) {
		    seg_data->SetDigitalSlice (GetDigitalSlice(sliceIndex));
		}
		EVD_SegVMap* seg_vmap = GetSegVMapPtr (sliceIndex);
		if (seg_vmap != NULL) {
		    seg_vmap->LoadHWWaveformData (wfdata, sliceIndex);
		}
	    }
	    wfdata.SetFlag (EVD_HWDFlagInitDone);
	    wfdata.ClearFlag (EVD_HWDFlagDoingInit);
	    m_debugobject->ExecuteCommand (EVD_HWWaveforms);
	}
    }
}

EVD_SimTimingStatus EVD_PatDebugDataSet::
GetSimTimingInfo (int num_cycles)
{
    EVD_SimTimingStatus status = EVD_SimTimingDataCollected;
    if (m_debugobject != NULL) {
	EVD_SimTimingInfo &sim_timing_data = m_debugobject->GetSimTimingData ();
	if (!sim_timing_data.CheckFlag (EVD_SIMFlagWaiting)) {
	    sim_timing_data.SetFlag (EVD_SIMFlagWaiting);
	    sim_timing_data.SetStart (m_start);
	    sim_timing_data.SetStop (m_end);
	    //	    sim_timing_data.Zap();
	    int NumSlice = GetNumSlice ();

	    for (int sliceIndex = 0; sliceIndex < NumSlice; sliceIndex++) {
		EVD_SegVMap* seg_vmap = GetSegVMapPtr (sliceIndex);
		if (seg_vmap != NULL) {
		    const EV_Pgid* segment_pin_list = NULL;
		    int num_segment_pins = 0;
		    segment_pin_list = seg_vmap->GetPinList(num_segment_pins);
		    sim_timing_data.AddPins(num_segment_pins, segment_pin_list);
		    EVD_SegInfo* seg_info = GetSegInfoPtr(sliceIndex);

		    // load the unique gcells for this segment.
		    EVD_SimTimingStatus tstatus = seg_vmap->LoadSimTimingData(sim_timing_data, seg_info, num_cycles);
		    if (tstatus != EVD_SimTimingDataCollected)
		      status = tstatus;
		}
	    }
	    // Send command to get the sim timing info
	    if (status == EVD_SimTimingWaiting)
	      m_debugobject->ExecuteCommand (EVD_SimTimingData);
	}
    }
    return status;
}

//
// PatternDebugTool callback
int64 EVD_PatDebugDataSet::
SearchForLabel(int domainId, const char* search_string, int64 RefTic, int search_forward, int case_sensitive)
{
    int64 ret_val = -1;
    if (search_string == NULL || search_string[0] == 0)
        return ret_val;

    double ref_time = EV_CURTP->Stage3()->TicksToTime(RefTic);
    double time_found = m_patsetup->FindStringInField(domainId, search_string, ev_FindFieldLabel, ref_time, search_forward, case_sensitive);
    if (time_found >= 0)
	ret_val = EV_CURTP->Stage3()->TimeToTicks(time_found);
    return ret_val;
}

//
// PatternDebugTool callback
int64 EVD_PatDebugDataSet::
SearchForMicroInst(int domainId, const char* search_string, int64 RefTic, int search_forward, int case_sensitive)
{
    int64 ret_val = -1;
    if (search_string == NULL || search_string[0] == 0)
        return ret_val;

    double ref_time = EV_CURTP->Stage3()->TicksToTime(RefTic);
    double time_found = m_patsetup->FindStringInField(domainId, search_string, ev_FindFieldUInst, ref_time, search_forward, case_sensitive);
    if (time_found >= 0)
	ret_val = EV_CURTP->Stage3()->TimeToTicks(time_found);
    return ret_val;
}

// EVD_EventCache

boolean EVD_EventCache::
NextCycle (int64 ref_time, int64 period, EVw_TimesetData timeset, boolean drive, boolean compare,
	const EVD_FailData *fail_data, EVD_LowSpeedSettings low_speed_settings )
{
    RefTime = ref_time;
    Period = period;
    PreSizeDrive (NumDrive + WFC_NUM_MARKERS);
    PreSizeCompare (NumCompare + WFC_NUM_MARKERS);
    boolean cycle_failed = FALSE;
    if (fail_data != NULL) {
	if (fail_data->FailsAtLocation (RefTime, Pgid) > 0) {
	    cycle_failed = TRUE;
	}
    }
    EVD_DriveStruct *drive_array = drive ? GetDriveArray () : NULL;
    EVD_CompareStruct *compare_array = compare ? GetCompareArray () : NULL;
    EVD_LowSpeedSettings low_speed_drive = (EVD_LowSpeedSettings)(low_speed_settings & EVD_LS_DRV_MASK);
    int mk = 0;
    for (mk = 0; mk < WFC_NUM_MARKERS; mk++) {
	UTL_StateType state = timeset.TSDrive[mk].State;
	if ((drive_array != NULL) && EVD_DriveStream::IsDriveEvent (state)) {
	    EVD_DriveEvent event = EVD_DriveStream::GetEvent (state);
	    if (low_speed_drive) {
                event = EVD_DriveStream::AdjustEventForLowSpeed(low_speed_settings, event);
	    }
	    int64 time = timeset.TSDrive[mk].Time;
	    drive_array[NumDrive].Time = RefTime + time;
	    drive_array[NumDrive].Event = event;
	    NumDrive++;
	}
	else if ((compare_array != NULL) && EVD_CompareStream::IsCompareEvent (state)) {
	    EVD_CompareEvent event = EVD_CompareStream::GetEvent (state);
	    if (low_speed_settings & EVD_LS_CMP_MASK)
		event = EVD_CompareStream::AdjustEventForLowSpeed(low_speed_settings, event);
	    int64 time = timeset.TSDrive[mk].Time;
	    compare_array[NumCompare].Time = RefTime + time;
	    compare_array[NumCompare].Event = event;
	    compare_array[NumCompare].Failed = cycle_failed ? 1 : 0; /* need to check fail_flags to see if this event failed */
	    NumCompare++;
	}
    }
    // add drive event for low speed if no other drive event has been added
    if (drive_array != NULL && NumDrive == 0 && low_speed_drive && low_speed_drive != EVD_LS_D_ON) {
	UTL_StateType state = timeset.TSDrive[0].State;
	EVD_DriveEvent event = EVD_DriveStream::GetEvent (state);
	event = EVD_DriveStream::AdjustEventForLowSpeed(low_speed_settings, event);
	// skip EVD_D_PREV since it is automatically added in PostEvent
	if (event != EVD_D_PREV) {
	    drive_array[NumDrive].Time = RefTime;
	    drive_array[NumDrive].Event = event;
	    NumDrive++;
	}
    }
    // VX6 and FX1 systems have separate TSDrive and TSCompare arrays.
    // process the TSCompore arrays.
    for (mk = 0; mk < WFC_NUM_MARKERS; mk++) {
	UTL_StateType state = timeset.TSCompare[mk].State;
	if ((compare_array != NULL) && EVD_CompareStream::IsCompareEvent (state)) {
	    EVD_CompareEvent event = EVD_CompareStream::GetEvent (state);
	    int64 time = timeset.TSCompare[mk].Time;
	    if (low_speed_settings & EVD_LS_CMP_MASK)
		event = EVD_CompareStream::AdjustEventForLowSpeed(low_speed_settings, event);
	    compare_array[NumCompare].Time = RefTime + time;
	    compare_array[NumCompare].Event = event;
	    compare_array[NumCompare].Failed = cycle_failed ? 1 : 0; /* need to check fail_flags to see if this event failed */
	    NumCompare++;
	}
    }
    return cycle_failed;
}

boolean EVD_EventCache::
AddMuxEvents (EV_Pgid pgid, EVw_TimesetData timeset, boolean drive, boolean compare,
	const EVD_FailData *fail_data, EVD_LowSpeedSettings low_speed_settings )
{
    PreSizeDrive (NumDrive + WFC_NUM_MARKERS);
    PreSizeCompare (NumCompare + WFC_NUM_MARKERS);
    boolean cycle_failed = FALSE;
    if (fail_data != NULL) {
	if (fail_data->FailsAtLocation (RefTime, pgid) > 0) {
	    cycle_failed = TRUE;
	}
    }
    EVD_DriveStruct *drive_array = drive ? GetDriveArray () : NULL;
    EVD_CompareStruct *compare_array = compare ? GetCompareArray () : NULL;
    EVD_LowSpeedSettings low_speed_drive = (EVD_LowSpeedSettings)(low_speed_settings & EVD_LS_DRV_MASK);
    int mk;
    for (mk = 0; mk < WFC_NUM_MARKERS; mk++) {
	UTL_StateType state = timeset.TSDrive[mk].State;
	if ((drive_array != NULL) && EVD_DriveStream::IsDriveEvent (state)) {
	    EVD_DriveEvent event = EVD_DriveStream::GetEvent (state);
	    if (low_speed_drive) {
		event = EVD_DriveStream::AdjustEventForLowSpeed(low_speed_settings, event);
	    }
	    int64 time = timeset.TSDrive[mk].Time;
	    drive_array[NumDrive].Time = RefTime + time;
	    drive_array[NumDrive].Event = event;
	    NumDrive++;
	}
	else if ((compare_array != NULL) && EVD_CompareStream::IsCompareEvent (state)) {
	    EVD_CompareEvent event = EVD_CompareStream::GetEvent (state);
	    if (low_speed_settings & EVD_LS_CMP_MASK)
		event = EVD_CompareStream::AdjustEventForLowSpeed(low_speed_settings, event);
	    int64 time = timeset.TSDrive[mk].Time;
	    compare_array[NumCompare].Time = RefTime + time;
	    compare_array[NumCompare].Event = event;
	    compare_array[NumCompare].Failed = cycle_failed ? 1 : 0; /* need to check fail_flags to see if this event failed */
	    NumCompare++;
	}
    }
    // VX6 and FX1 systems have separate TSDrive and TSCompare arrays.
    // process the TSCompore arrays.
    for (mk = 0; mk < WFC_NUM_MARKERS; mk++) {
	UTL_StateType state = timeset.TSCompare[mk].State;
	if ((compare_array != NULL) && EVD_CompareStream::IsCompareEvent (state)) {
	    EVD_CompareEvent event = EVD_CompareStream::GetEvent (state);
	    if (low_speed_settings & EVD_LS_CMP_MASK)
		event = EVD_CompareStream::AdjustEventForLowSpeed(low_speed_settings, event);
	    int64 time = timeset.TSCompare[mk].Time;
	    compare_array[NumCompare].Time = RefTime + time;
	    compare_array[NumCompare].Event = event;
	    compare_array[NumCompare].Failed = cycle_failed ? 1 : 0; /* need to check fail_flags to see if this event failed */
	    NumCompare++;
	}
    }
    return cycle_failed;
}

void EVD_EventCache::
NextCycleError (int64 ref_time, int64 period, boolean drive, boolean compare)
{
    RefTime = ref_time;
    Period = period;
    PreSizeDrive (NumDrive + 1);
    PreSizeCompare (NumCompare + 1);
    EVD_DriveStruct *drive_array = drive ? GetDriveArray () : NULL;
    EVD_CompareStruct *compare_array = compare ? GetCompareArray () : NULL;
    if (drive_array != NULL) {
	drive_array[NumDrive].Time = RefTime;
	drive_array[NumDrive].Event = EVD_D_ERROR;
	NumDrive++;
    }
    else if (compare_array != NULL) {
	compare_array[NumCompare].Time = RefTime;
	compare_array[NumCompare].Event = EVD_C_ERROR;
	compare_array[NumCompare].Failed = 0;
	NumCompare++;
    }
}

// EVD_StreamEngine

EVD_StreamEngine::
EVD_StreamEngine (EVD_SegVMap *parent) : Parent (parent), StreamMap (), GCellId (EVP_ID_Invalid), SSyncMode (0, 256) 
{
}

EVD_StreamEngine::
EVD_StreamEngine (const EVD_StreamEngine &other) : Parent (other.Parent), StreamMap (other.StreamMap), GCellId (other.GCellId),
			SSyncMode (0, 256)
{
}

EVD_StreamEngine::
~EVD_StreamEngine ()
{
}

EVD_StreamEngine &EVD_StreamEngine::
operator= (const EVD_StreamEngine &other)
{
    Parent = other.Parent;
    StreamMap = other.StreamMap;
    GCellId = other.GCellId;
    SSyncMode.Zap ();
    return *this;
}

void EVD_StreamEngine::
Zap ()
{
    /* do not delete or clear Parent */
    /* also, do not zap StreamMap - it is only changed by the user, not by window start/stop */
    StreamMap.ClearStatusFlags ();
    GCellId.Zap ();
    SSyncMode.Zap ();
}

void EVD_StreamEngine::
Config (const EVD_SetupDef &setup, int pin_column)
{
    StreamMap.Zap ();
    SetupStreamPinType ();
    int num_columns = setup.NumColumns (FALSE);
    if ((num_columns > 0) && (pin_column >= 0) && (pin_column < num_columns)) {
	const EVD_SetupColumn_t *columns = setup.GetColumns (FALSE);
	if ((columns != NULL) && (columns[pin_column].Type == EVD_ShowPins)) {
	    const EVD_SetupPinDef *pin_setup = columns[pin_column].PinDef;
	    if (pin_setup != NULL) {
		int num_pins = pin_setup->NumPins (FALSE);
		const EVD_SetupPinrec_t *pin_list = pin_setup->GetPins (FALSE);
		if ((num_pins > 0) && (pin_list != NULL)) {
		    int seg = columns[pin_column].Seg;
		    StreamMap.PreSize (num_pins); /* this is a rough estimate, may not be actual number */
		    for (int ii = 0; ii < num_pins; ii++) {
            EV_Pgid pgid = pin_list[ii].Pgid;
            if (pgid.GetPinType() == NULL_PIN)
                continue;
			int pin_index = FindPgid (pgid);
			if (pin_index >= 0) {
			    /*
			     * Now we have a valid pin. Here is where to lookup the type of pin this is
			     * and if there is any special handling with the streams, such as mux, source sync, etc.
			     */
			    EVD_StreamPinType pin_type = GetStreamPinType (pgid);
			    switch (pin_type) {
				case EVD_NormalPinType:
				    {
					StreamMap.PreSizePin (pin_index, 3);
					EVD_StreamMapEntry *stream_entry_array = StreamMap.GetEntries (pin_index);
					if (stream_entry_array != NULL) {

					    stream_entry_array[0].SetType (EVD_DriveStreamType);
					    stream_entry_array[0].SetPgid (pgid);
					    stream_entry_array[0].SetGroup (EVD_DefaultStreamGroup);
					    stream_entry_array[0].ClearFlag (EVD_SMFlagAll);

					    stream_entry_array[1].SetType (EVD_CompareStreamType);
					    stream_entry_array[1].SetPgid (pgid);
					    stream_entry_array[1].SetGroup (EVD_DefaultStreamGroup);
					    stream_entry_array[1].ClearFlag (EVD_SMFlagAll);

					    if (HardwareValid ()) {
						/* Must use ii for GetPinScopeMode and pin_list because they are based on
						 * the function arg setup.  The ii loop is based on the data in setup.
						 * The index pin_index is based on the new arrays being created in StreamMap.
						 */
						int tch = EVD_SegVMap::GetTCNum(pgid, EV_CURTP->GetDisplayableSite ());
						if (setup.GetPinScopeMode (seg, ii) == EVD_ScopeModeScope) {
						    stream_entry_array[2].SetType (EVD_ScopeStreamType);
						    stream_entry_array[2].SetChannel (tch);
						    stream_entry_array[2].SetPgid (pgid);
						    stream_entry_array[2].SetGroup (EVD_DefaultStreamGroup);
						    stream_entry_array[2].ClearFlag (EVD_SMFlagAll);
						    stream_entry_array[2].SetScopeLevelIndex (pin_list[ii].ScopeLevel);
						}
						else { /* Response */
						    stream_entry_array[2].SetType (EVD_ResponseStreamType);
						    stream_entry_array[2].SetChannel (tch);
						    stream_entry_array[2].SetPgid (pgid);
						    stream_entry_array[2].SetGroup (EVD_DefaultStreamGroup);
						    stream_entry_array[2].ClearFlag (EVD_SMFlagAll);
						}
					    }

					}
				    }
				    break;
				case EVD_MuxAPinType:
				    {
					StreamMap.PreSizePin (pin_index, 3);
					EVD_StreamMapEntry *stream_entry_array = StreamMap.GetEntries (pin_index);
					if (stream_entry_array != NULL) {

                        bool isPrimary;
					    EV_Pgid mux_b = GetMuxPartnerPgid(pgid, isPrimary);
                        if (!mux_b.Valid()) continue;

					    stream_entry_array[0].SetType (EVD_DriveStreamType);
					    stream_entry_array[0].SetPgid (pgid);
					    stream_entry_array[0].SetGroup (EVD_DefaultStreamGroup);
					    stream_entry_array[0].ClearFlag (EVD_SMFlagAll);

					    if (mux_b.Valid ()) {
						stream_entry_array[0].SetFlag (EVD_SMFlagMuxA);
						stream_entry_array[0].SetMuxPin (mux_b);
					    }

					    stream_entry_array[1].SetType (EVD_CompareStreamType);
					    stream_entry_array[1].SetPgid (pgid);
					    stream_entry_array[1].SetGroup (EVD_DefaultStreamGroup);
					    stream_entry_array[1].ClearFlag (EVD_SMFlagAll);

					    if (mux_b.Valid ()) {
						stream_entry_array[1].SetFlag (EVD_SMFlagMuxA);
						stream_entry_array[1].SetMuxPin (mux_b);
					    }

					    if (HardwareValid ()) {
						/* Must use ii for GetPinScopeMode and pin_list because they are based on
						 * the function arg setup.  The ii loop is based on the data in setup.
						 * The index pin_index is based on the new arrays being created in StreamMap.
						 */
                        int site = EV_CURTP->GetDisplayableSite ();
                        int tcnum = EVD_SegVMap::GetTCNum(pgid, site);
						if (setup.GetPinScopeMode (seg, ii) == EVD_ScopeModeScope) {
						    stream_entry_array[2].SetType (EVD_ScopeStreamType);
						    stream_entry_array[2].SetChannel (tcnum);
						    stream_entry_array[2].SetGroup (EVD_DefaultStreamGroup);
						    stream_entry_array[2].ClearFlag (EVD_SMFlagAll);
						    stream_entry_array[2].SetScopeLevelIndex (pin_list[ii].ScopeLevel);
						    stream_entry_array[2].SetPgid (pgid);

						}
						else { /* Response */
						    stream_entry_array[2].SetType (EVD_ResponseStreamType);
						    stream_entry_array[2].SetChannel (tcnum);
						    stream_entry_array[2].SetPgid (pgid);
						    stream_entry_array[2].SetGroup (EVD_DefaultStreamGroup);
						    stream_entry_array[2].ClearFlag (EVD_SMFlagAll);
						}
					    }

					}
				    }
				    break;

				default:
				    break;
			    }
			}
		    }
		}
	    }
	}
    }
    ClearStreamPinType ();
}

void EVD_StreamEngine::
SetupStreamPinType ()
{
    ClearStreamPinType ();
}

void EVD_StreamEngine::
ClearStreamPinType ()
{
    SSyncMode.Zap ();
    PatSetup = NULL;
}

EVD_StreamPinType EVD_StreamEngine::
GetStreamPinType (EV_Pgid pgid)
{
    int pin_index = FindPgid (pgid);

    /* Find the "normal" mode */
    EVD_LowSpeedSettings low_speed = GetLowSpeedDriveCompareSettings (pgid);
    if (low_speed & EVD_LS_DR_MUX)
    {
        bool isPrimary = false;
        EV_Pgid muxPartnerPgid(GetMuxPartnerPgid (pgid, isPrimary));
        if (isPrimary && muxPartnerPgid.Valid())
            return EVD_MuxAPinType; // this is the users pin, need to show A/B pins merged
    }

    return EVD_NormalPinType;
}

const EVD_SegVMap *EVD_StreamEngine:: 
GetParent () const
{
    return Parent;
}

void EVD_StreamEngine:: 
SetParent (EVD_SegVMap *parent)
{
    Parent = parent;
}

int EVD_StreamEngine:: 
FindPgid (EV_Pgid pgid) const
{
    if (Parent != NULL) {
	return Parent->FindPgid (pgid);
    }
    return -1;
}

boolean EVD_StreamEngine::
HardwareValid () const
{
    if ((tr_sp -> execute_mode == EVx_USING_HW) || TR_DEBUG (TR_APG_SELECT, BIT_30, 0)) {
	return TRUE;
    }
    return FALSE;
}

int EVD_StreamEngine::
LoadWaveforms (EV_Pgid pgid, EVD_SegInfo *seg_info, int num_cycles)
{
    int status = EVPD_NoError;
    //int local_status = EVPD_NoError;
    boolean any_error = FALSE;

    if (num_cycles == 0)
	return EVPD_ErrNoCycles;

    if (seg_info == NULL)
	return EVPD_ErrNoSegments;

    EVD_SimTimingStatus sim_timing_status = CollectSimTiming(seg_info, num_cycles);
    if (sim_timing_status == EVD_SimTimingWaiting)
      // need to wait for the timing data before we can display the waveforms.
      return EVPD_NoError; 

    if (sim_timing_status == EVD_SimTimingError)
      return status;

    int this_pin_index = FindPgid (pgid);
    EVD_StreamMapEntry *stream_entry_array = StreamMap.GetEntries (this_pin_index);
    int num_entries = StreamMap.NumEntries (this_pin_index);
    if ((stream_entry_array == NULL) || (num_entries < 0)) {
	return status; /* There are no streams to fill for this pin, return good status. */
    }

    EVD_VWFDataLog &waveforms = seg_info->GetWaveforms ();

    /*
     * add streams to datalog object with info from stream map
     */
    boolean data_to_collect = FALSE;
    for (int ii = 0; ii < num_entries; ii++) {
	if (!stream_entry_array[ii].CheckAnyFlag (EVD_SMFlagNoCollect)) {
	    int waveform_pin_index = seg_info->FindPgid (pgid);
	    EVD_StreamHandle handle = waveforms.AddStream (stream_entry_array[ii].GetType (),
		    waveform_pin_index, stream_entry_array[ii].GetGroup ());
	    if (handle != EVD_NullStreamHandle) {
		stream_entry_array[ii].SetHandle (handle);
	    }
	    data_to_collect = TRUE;
	}
    }

    if (!data_to_collect) {
	return status;
    }


    /* collect all the simulate stream data and load it into the EVD_VWFDataLog object in SegInfo */
    for (int aa = 0; aa < num_entries; aa++) {
	if (!stream_entry_array[aa].CheckAnyFlag (EVD_SMFlagNoCollect) &&
	    !stream_entry_array[aa].CheckAnyFlag (EVD_SMFlagAnyMux)) {
	    EV_Pgid this_pgid = stream_entry_array[aa].GetPgid ();
	    if (this_pgid != EV_Pgid::NIL) {
		    /*local_status =*/ LoadSimWaveforms (this_pgid, seg_info, num_cycles, stream_entry_array, num_entries);
	    }
	}
    }
    /* collect all the mux stream data and merge it into the appropriate streams */
    for (int bb = 0; bb < num_entries; bb++) {
	if (stream_entry_array[bb].CheckAnyFlag (EVD_SMFlagAnyMux) &&
	   !stream_entry_array[bb].CheckAnyFlag (EVD_SMFlagDoneOrError)) {
	    EV_Pgid this_pgid = stream_entry_array[bb].GetPgid ();
	    if (this_pgid != EV_Pgid::NIL) {
		    /*local_status =*/ LoadSimWaveformsMux (this_pgid, seg_info, num_cycles, stream_entry_array, num_entries);
	    }
	}
    }
    if (HardwareValid ()) {
	/*local_status =*/ LoadHWWaveforms (pgid, seg_info);
    }

    return status;
}

//
// Get the pin modes
EVD_LowSpeedSettings EVO_PatternDebug::
GetLowSpeedDriveCompareSettings (int pgid)
{
    int pinIndex = -1;
    if ((pinIndex = lowSpeedPins.FindValue(pgid)) >= 0)
        return (EVD_LowSpeedSettings)lowSpeedSettings[pinIndex];
    else
        return EVD_LS_NO_LOW_SPEED;
}

int EVO_PatternDebug::GetMuxPartnerPgid(int pgid, bool &isPrimary)
{
    int pinIndex = -1;
    if ((pinIndex = lowSpeedPins.FindValue(pgid)) >= 0)
    {
        isPrimary = (muxIsPrimary[pinIndex] == 1);
        return muxPartner[pinIndex];
    }
    return -1;
}

int EVO_PatternDebug::GetDiffPartnerPgid(int pgid, bool &isPrimary)
{
    int pinIndex = -1;
    if ((pinIndex = lowSpeedPins.FindValue(pgid)) >= 0)
    {
        isPrimary = (diffIsPrimary[pinIndex] == 1);
        return diffPartner[pinIndex];
    }
    return -1;
}

EVD_LowSpeedSettings EVD_StreamEngine::
GetLowSpeedDriveCompareSettings (int pgid)
{
    if (Parent && Parent->GetParent())
        return (EVD_LowSpeedSettings)Parent->GetParent()->GetLowSpeedDriveCompareSettings(pgid);
    return EVD_LS_NO_LOW_SPEED;
}

int EVD_StreamEngine::GetMuxPartnerPgid(int pgid, bool &isPrimary)
{
    if (Parent && Parent->GetParent())
        return Parent->GetParent()->GetMuxPartnerPgid(pgid, isPrimary);
    return -1;
}

int EVD_StreamEngine::GetDiffPartnerPgid(int pgid, bool &isPrimary)
{
    if (Parent && Parent->GetParent())
        return Parent->GetParent()->GetDiffPartnerPgid(pgid, isPrimary);
    return -1;
}

int EVD_StreamEngine::LoadSimWaveformsMux(
    EV_Pgid pgid, EVD_SegInfo* seg_info, int num_cycles,
    EVD_StreamMapEntry* stream_entry_array, int num_entries)
{
    int status = EVPD_NoError;
    if ((stream_entry_array == NULL) || (num_entries < 1))
    {
        return status;
    }
    int     drive           = -1;
    int     compare         = -1;
    boolean data_to_collect = FALSE;
    for (int ii = 0; ii < num_entries; ii++)
    {
        if ((stream_entry_array[ii].GetPgid() == pgid) && stream_entry_array[ii].CheckAnyFlag(EVD_SMFlagAnyMux))
        {
            switch (stream_entry_array[ii].GetType())
            {
            case EVD_DriveStreamType:
                drive           = ii;
                data_to_collect = TRUE;
                break;
            case EVD_CompareStreamType:
                compare         = ii;
                data_to_collect = TRUE;
                break;
            default:
                break;
            }
        }
    }

    if (!data_to_collect)
    {
        return status;
    }

    int pgid_list[4];
    int pin_index[4];
    int num_pins_muxed = 0;
    int ip;

    /* Must get the pin index for pgid and the mux pin.  Since drive and compare
   are separate
   * stream_entry_array entries and do not require each other, but must use the
   same mux pin
   * the following rules will be followed.
         Use MuxPin from drive if valid.
         Use MuxPin from compare if valid.
         Error out.
  */
    EV_Pgid pgid_mux;
    if (drive >= 0)
    {
        pgid_mux = stream_entry_array[drive].GetMuxPin();
        if (stream_entry_array[drive].CheckFlag(EVD_SMFlagMuxA))
            num_pins_muxed = 2;
        else if (stream_entry_array[drive].CheckFlag(EVD_SMFlagMux4))
            num_pins_muxed = 4;
    }
    if (!pgid_mux.Valid())
    {
        if (compare >= 0)
        {
            pgid_mux = stream_entry_array[compare].GetMuxPin();
            if (stream_entry_array[compare].CheckFlag(EVD_SMFlagMuxA))
                num_pins_muxed = 2;
        }
    }
    if (!pgid.Valid() || !pgid_mux.Valid())
        num_pins_muxed = 0; // error condition - expect both to be valid

    if (num_pins_muxed == 2)
    {
        pgid_list[0] = pgid;
        pin_index[0] = FindPgid(pgid);
        pgid_list[1] = pgid_mux;
        pin_index[1] = FindPgid(pgid_mux);
        seg_info->LoadPinData(pgid_mux); /* Ensure GCellIds are loaded for pgid_mux. They already are loaded for pgid. */
    }

    // make sure everything is ok before we proceed
    for (ip = 0; ip < num_pins_muxed; ip++)
    {
        EV_Pgid local_pgid = EV_Pgid(pgid_list[ip]);
        if (!local_pgid.Valid() || pin_index[ip] < 0 || seg_info->GetPinInfoPtr(local_pgid) == NULL)
        {
            if (drive >= 0)
                stream_entry_array[drive].SetFlag(EVD_SMFlagError); // mark error
            if (compare >= 0)
                stream_entry_array[compare].SetFlag(EVD_SMFlagError); // mark error
            return EVPD_ErrNoPins;
        }
    }

    EVD_VWFDataLog&     waveforms = seg_info->GetWaveforms();
    const EVD_FailData* fail_data = NULL;

    EVD_PatDebugDataSet* pdds = seg_info->Parent;
    if (pdds == NULL)
        return EVPD_ErrInternalObjErr;
    EVO_PatternDebug* pdo = pdds->GetDebugObject();
    if (pdo == NULL)
        return EVPD_ErrInternalObjErr;
    fail_data                          = pdo->GetFailData();
    EVD_SimTimingInfo& sim_timing_info = pdo->GetSimTimingData();

    VIntArray             LowSpeedSettings(0, 1, num_pins_muxed);
    EVD_LowSpeedSettings* low_speed_settings = (EVD_LowSpeedSettings*)LowSpeedSettings.GetArray();

    vector<vector<int>> gcell_array(2, vector<int>());
    vector<vector<int>> GCellLookup(2, vector<int>());
    vector<int>         NumGCells(num_pins_muxed, 0);

    for (ip = 0; ip < num_pins_muxed; ip++)
    {

        int  local_pgid       = pgid_list[ip];
        int* gcells_per_cycle = GCellId[pin_index[ip]].GetArray();
        gcell_array[ip].insert(gcell_array[ip].end(), gcells_per_cycle, gcells_per_cycle + num_cycles);
        low_speed_settings[ip] = GetLowSpeedDriveCompareSettings(pgid);

        IntArray& gcell_lookup         = sim_timing_info.GetGCellLookup(local_pgid);
        int       num_gcell_entries    = gcell_lookup.LargestDefined() + 1;
        int*      gcell_lookup_entries = gcell_lookup.GetArray();
        GCellLookup[ip].insert(GCellLookup[ip].end(), gcell_lookup_entries, gcell_lookup_entries + num_gcell_entries);
        NumGCells[ip] = num_gcell_entries;
    }

    // max_events = (all possible events for 2 pins) + (period markers + carry)
    // max_events = (all possible events for 2 pins) + (period markers + carry)
    int max_events = (num_cycles * EVw_MAX_MARKERS * 2) + (num_cycles * 2);

    const EVD_HeaderStruct* header_array = seg_info->GetHeaderArray();
    if (header_array != NULL)
    {
        EVD_DriveStruct* drive_events = NULL;
        EVD_BaseStream*  drive_ptr    = NULL;
        if (drive >= 0)
        {
            EVD_StreamHandle handle = stream_entry_array[drive].GetHandle();
            if (handle == EVD_NullStreamHandle)
            {
                int waveform_pin_index = seg_info->FindPgid(stream_entry_array[drive].GetPgid());
                handle                 = waveforms.AddStream(EVD_DriveStreamType, waveform_pin_index,
                                             stream_entry_array[drive].GetGroup());
                stream_entry_array[drive].SetHandle(handle);
            }
            if (handle != EVD_NullStreamHandle)
            {
                drive_ptr = waveforms.GetStreamPtr(handle);
                if (drive_ptr != NULL)
                {
                    drive_ptr->PreSize(max_events);
                    drive_events = drive_ptr->GetDriveArray();
                }
            }
        }

        EVD_CompareStruct* compare_events = NULL;
        EVD_BaseStream*    compare_ptr    = NULL;
        if (compare >= 0)
        {
            EVD_StreamHandle handle = stream_entry_array[compare].GetHandle();
            if (handle == EVD_NullStreamHandle)
            {
                int waveform_pin_index = seg_info->FindPgid(stream_entry_array[compare].GetPgid());
                handle                 = waveforms.AddStream(EVD_CompareStreamType, waveform_pin_index,
                                             stream_entry_array[compare].GetGroup());
                stream_entry_array[compare].SetHandle(handle);
            }
            if (handle != EVD_NullStreamHandle)
            {
                compare_ptr = waveforms.GetStreamPtr(handle);
                if (compare_ptr != NULL)
                {
                    compare_ptr->PreSize(max_events);
                    compare_events = compare_ptr->GetCompareArray();
                }
            }
        }

        int64            time_offset          = header_array[0].Time;
        //int64            last_period          = time_offset;
        int              total_drive_events   = 0;
        int              total_compare_events = 0;
        EVD_DriveEvent   last_drive_event     = EVD_D_NO_ACTION;
        EVw_TimesetData* timeset_data[4];
        for (ip = 0; ip < num_pins_muxed; ip++)
        {
            timeset_data[ip] = sim_timing_info.GetTimesetData(pgid_list[ip]);
        }
        if ((compare_ptr != NULL) || (drive_ptr != NULL))
        {
            EVD_EventCache      event_cache((int)pgid, (int)pgid_mux);
            const unsigned int* perCycleFlagsArray = seg_info->GetPerCycleFlagsArray();
            if (!perCycleFlagsArray)
                return -1;

            for (int cycle_index = 0; cycle_index < num_cycles; cycle_index++)
            {
                boolean cycle_fail;
                for (ip = 0; ip < num_pins_muxed; ip++)
                {
                    EVP_GCellID gcell(gcell_array[ip][cycle_index]);
                    if (ip > GCellLookup.size() || gcell.GetIdIndex() > GCellLookup[ip].size())
                    {
                        continue;
                    }
                    int         ts_index   = gcell.Valid() ? GCellLookup[ip][gcell.GetIdIndex()] : -1;
                    EV_Pgid     local_pgid = EV_Pgid(pgid_list[ip]);
                    if ((ts_index >= 0) && (ts_index < NumGCells[ip]))
                    {
                        EVD_LowSpeedSettings cycle_low_speed_settings = low_speed_settings[ip];
                        if (perCycleFlagsArray[cycle_index] &
                            EV_VSegVectorMap::FailsInhibitedCycleFlag)
                          cycle_low_speed_settings = (EVD_LowSpeedSettings)(
                              cycle_low_speed_settings | EVD_LS_CMP_MASK);

                        if (ip == 0)
                            cycle_fail = event_cache.NextCycle(
                                time_offset, header_array[cycle_index].Period,
                                timeset_data[ip][ts_index], (drive_events != NULL),
                                (compare_events != NULL), fail_data,
                                cycle_low_speed_settings);
                        else
                            cycle_fail |= event_cache.AddMuxEvents(
                                local_pgid, timeset_data[ip][ts_index],
                                (drive_events != NULL), (compare_events != NULL), fail_data,
                                cycle_low_speed_settings);
                    }
                    else if (drive_events != NULL)
                    {
                        /* An error has occurred, let's flag this part of the stream */
                        event_cache.NextCycleError(
                            time_offset, header_array[cycle_index].Period,
                            (drive_events != NULL), (compare_events != NULL));
                    }
                }

                event_cache.PostEvents(drive_events, total_drive_events, TRUE,
                                       compare_events, total_compare_events);
                if (cycle_fail && (compare_events != NULL) && (compare_ptr != NULL))
                {
                    compare_ptr->SetStreamFailed(TRUE);
                }
                time_offset += header_array[cycle_index].Period;
                //last_period = time_offset;
            }
        }
        if (drive_ptr != NULL)
        {
            /* now sort all the events and delete redundent events */
            drive_ptr->SetNumEvents();
            EVD_DriveStream::FilterEvents(drive_events, drive_ptr->GetNumEvents(),
                                          low_speed_settings[0]);
            drive_ptr->SetDone(TRUE);
        }
        if (compare_ptr != NULL)
        {
            compare_ptr->SetNumEvents();
            compare_ptr->SetDone(TRUE);
        }
    }
    if (drive >= 0)
        stream_entry_array[drive].SetFlag(EVD_SMFlagDone); // mark done
    if (compare >= 0)
        stream_entry_array[compare].SetFlag(EVD_SMFlagDone); // mark done
    return status;
}

int EVD_StreamEngine::LoadSimWaveforms(EV_Pgid pgid, EVD_SegInfo* seg_info,
                                       int                 num_cycles,
                                       EVD_StreamMapEntry* stream_entry_array,
                                       int                 num_entries)
{
    int status = EVPD_NoError;
    if ((stream_entry_array == NULL) || (num_entries < 1))
    {
        return status;
    }

    // If differential drive then need to LoadPinData for even channel before odd.
    if (GetLowSpeedDriveCompareSettings(pgid) & EVD_LS_DR_DIFF)
    {
        bool isPrimary  = true;
        int  other_pgid = GetDiffPartnerPgid(pgid, isPrimary);
        if (!isPrimary && other_pgid >= 0)
            seg_info->LoadPinData(other_pgid);
    }

    int     drive           = -1;
    int     compare         = -1;
    boolean data_to_collect = FALSE;
    boolean add_carry       = TRUE; /* Whether or not to add the previous drive event at each period
               mark */
    for (int ii = 0; ii < num_entries; ii++)
    {
        if ((stream_entry_array[ii].GetPgid() == pgid) && (!stream_entry_array[ii].CheckAnyFlag(EVD_SMFlagNoCollect)) && (!stream_entry_array[ii].CheckAnyFlag(EVD_SMFlagAnyMux)))
        {
            switch (stream_entry_array[ii].GetType())
            {
            case EVD_DriveStreamType:
                drive           = ii;
                data_to_collect = TRUE;
                break;
            case EVD_CompareStreamType:
                compare         = ii;
                data_to_collect = TRUE;
                break;
            default:
                break;
            }
        }
    }

    if (!data_to_collect)
    {
        return status;
    }

    EVD_PinInfo* pin_info  = seg_info->GetPinInfoPtr(pgid);
    int          pin_index = FindPgid(pgid);
    if ((pin_info == NULL) || (pgid == EV_Pgid::NIL) || (pin_index < 0))
    {
        if (drive >= 0)
            stream_entry_array[drive].SetFlag(EVD_SMFlagError); // mark error
        if (compare >= 0)
            stream_entry_array[compare].SetFlag(EVD_SMFlagError); // mark error
        return EVPD_ErrNoPins;
    }

    EVD_VWFDataLog&     waveforms = seg_info->GetWaveforms();
    const EVD_FailData* fail_data = NULL;

    EVD_PatDebugDataSet* pdds = seg_info->Parent;
    if (pdds == NULL)
        return EVPD_ErrInternalObjErr;
    EVO_PatternDebug* pdo = pdds->GetDebugObject();
    if (pdo == NULL)
        return EVPD_ErrInternalObjErr;
    fail_data                          = pdo->GetFailData();
    EVD_SimTimingInfo& sim_timing_info = pdo->GetSimTimingData();

    int                     max_events   = (num_cycles * (EVw_MAX_MARKERS + 2)); // all possible events + period markers + drive carry ( = 6 )
    const EVD_HeaderStruct* header_array = seg_info->GetHeaderArray();
    int*                    gcell_array  = GCellId[pin_index].GetArray();

    if ((header_array != NULL) && (gcell_array != NULL))
    {

        // get the timing information from the EVD_SimTimingInfo object
        IntArray& gcell_lookup      = sim_timing_info.GetGCellLookup(pgid);
        int       num_gcell_entries = gcell_lookup.LargestDefined() + 1;
        if (num_gcell_entries == 0)
            return status;

        int*                 gcell_lookup_entries = gcell_lookup.GetArray();
        VIntArray            GCellLookup(gcell_lookup_entries, num_gcell_entries, -1, 16);
        EVD_LowSpeedSettings low_speed_settings = GetLowSpeedDriveCompareSettings(pgid);
        EVD_DriveStruct*     drive_events       = NULL;
        EVD_BaseStream*      drive_ptr          = NULL;
        if (drive >= 0)
        {
            EVD_StreamHandle handle = stream_entry_array[drive].GetHandle();
            if (handle == EVD_NullStreamHandle)
            {
                int waveform_pin_index = seg_info->FindPgid(stream_entry_array[drive].GetPgid());
                handle                 = waveforms.AddStream(EVD_DriveStreamType, waveform_pin_index,
                                             stream_entry_array[drive].GetGroup());
                stream_entry_array[drive].SetHandle(handle);
            }
            if (handle != EVD_NullStreamHandle)
            {
                drive_ptr = waveforms.GetStreamPtr(handle);
                if (drive_ptr != NULL)
                {
                    drive_ptr->PreSize(max_events);
                    drive_events = drive_ptr->GetDriveArray();
                }
            }
        }

        EVD_CompareStruct* compare_events = NULL;
        EVD_BaseStream*    compare_ptr    = NULL;
        if (compare >= 0)
        {
            EVD_StreamHandle handle = stream_entry_array[compare].GetHandle();
            if (handle == EVD_NullStreamHandle)
            {
                int waveform_pin_index = seg_info->FindPgid(stream_entry_array[compare].GetPgid());
                handle                 = waveforms.AddStream(EVD_CompareStreamType, waveform_pin_index,
                                             stream_entry_array[compare].GetGroup());
                stream_entry_array[compare].SetHandle(handle);
            }
            if (handle != EVD_NullStreamHandle)
            {
                compare_ptr = waveforms.GetStreamPtr(handle);
                if (compare_ptr != NULL)
                {
                    compare_ptr->PreSize(max_events);
                    compare_events = compare_ptr->GetCompareArray();
                }
            }
        }

        int64            time_offset          = header_array[0].Time;
        //int64            last_period          = time_offset;
        int              total_drive_events   = 0;
        int              total_compare_events = 0;
        EVD_DriveEvent   last_drive_event     = EVD_D_NO_ACTION;
        EVw_TimesetData* timeset_data         = sim_timing_info.GetTimesetData(pgid);

        if ((timeset_data != NULL) && ((compare_ptr != NULL) || (drive_ptr != NULL)))
        {

            // Update the odd differential drive pin's GCellId array
            if (low_speed_settings & EVD_LS_DR_DIFF)
            {
                bool isPrimary  = true;
                int  other_pgid = GetDiffPartnerPgid(pgid, isPrimary);
                if (!isPrimary && other_pgid >= 0)
                {
                    EV_Pgid evn_pgid(other_pgid);
                    EV_Pgid odd_pgid(pgid);
                    int     pin_index_evn_pgid = FindPgid(evn_pgid);
                    int     pin_index_odd_pgid = FindPgid(odd_pgid);
                    if ((pin_index_evn_pgid >= 0) && (pin_index_odd_pgid >= 0))
                    {
                        int* gcell_array_evn_pgid = GCellId[pin_index_evn_pgid].GetArray();
                        int* gcell_array_odd_pgid = GCellId[pin_index_odd_pgid].GetArray();
                        if ((gcell_array_evn_pgid != NULL) && (gcell_array_odd_pgid != NULL))
                        {
                            for (int cycle_index                  = 0; cycle_index < num_cycles; cycle_index++)
                                gcell_array_odd_pgid[cycle_index] = gcell_array_evn_pgid[cycle_index]; // copy evn to odd
                        }
                    }
                }
            }

            EVD_EventCache      event_cache((int)pgid);
            const unsigned int* perCycleFlagsArray = seg_info->GetPerCycleFlagsArray();
            if (!perCycleFlagsArray)
                return -1;

            for (int cycle_index = 0; cycle_index < num_cycles; cycle_index++)
            {
                EVD_LowSpeedSettings cycle_low_speed_settings = low_speed_settings;
                if (perCycleFlagsArray[cycle_index] &
                    EV_VSegVectorMap::FailsInhibitedCycleFlag)
                  cycle_low_speed_settings = (EVD_LowSpeedSettings)(
                      cycle_low_speed_settings | EVD_LS_CMP_MASK);

                int gcell    = EVP_GCellID(gcell_array[cycle_index]).GetIdIndex();
                int ts_index = GCellLookup[gcell];
                if ((ts_index >= 0) && (ts_index < num_gcell_entries))
                {
                    boolean cycle_fail = event_cache.NextCycle(
                        time_offset, header_array[cycle_index].Period,
                        timeset_data[ts_index], (drive_events != NULL),
                        (compare_events != NULL), fail_data, cycle_low_speed_settings);
                    event_cache.PostEvents(drive_events, total_drive_events, add_carry,
                                           compare_events, total_compare_events);
                    if (cycle_fail && (compare_events != NULL) && (compare_ptr != NULL))
                    {
                        compare_ptr->SetStreamFailed(TRUE);
                    }
                }
                else if (drive_events != NULL)
                {
                    /* An error has occurred, let's flag this part of the stream */
                    event_cache.NextCycleError(
                        time_offset, header_array[cycle_index].Period,
                        (drive_events != NULL), (compare_events != NULL));
                    event_cache.PostEvents(drive_events, total_drive_events, add_carry,
                                           compare_events, total_compare_events);
                }
                time_offset += header_array[cycle_index].Period;
                //last_period = time_offset;
            }
        }
        if (drive_ptr != NULL)
        {
            drive_ptr->SetNumEvents();
            EVD_DriveStream::FilterEvents(drive_events, drive_ptr->GetNumEvents(),
                                          low_speed_settings);
            drive_ptr->SetDone(TRUE);
        }
        if (compare_ptr != NULL)
        {
            compare_ptr->SetNumEvents();
            compare_ptr->SetDone(TRUE);
        }
    }
    if (drive >= 0)
        stream_entry_array[drive].SetFlag(EVD_SMFlagDone); // mark done
    if (compare >= 0)
        stream_entry_array[compare].SetFlag(EVD_SMFlagDone); // mark done
    return status;
}

int EVD_StreamEngine::
LoadHWWaveforms (EV_Pgid pgid, EVD_SegInfo *seg_info)
{
    int status = EVPD_NoError;

    if (seg_info == NULL)
	return EVPD_ErrNoSegments;

    if (CollectDataFromHW (seg_info) == FALSE) {
	return status;
    }

    int this_pin_index = FindPgid (pgid);
    EVD_StreamMapEntry *stream_entry_array = StreamMap.GetEntries (this_pin_index);
    int num_entries = StreamMap.NumEntries (this_pin_index);
    if ((stream_entry_array == NULL) || (num_entries < 0)) {
	return status; /* There are no streams to fill for this pin, return good status. */
    }

    //int local_status = EVPD_NoError;
    EVD_VWFDataLog &waveforms = seg_info->GetWaveforms ();
    EVD_PatDebugDataSet *pdds = seg_info->Parent;
    if (pdds != NULL) {
	EVO_PatternDebug *pdo = pdds->GetDebugObject ();
	if (pdo != NULL) {
	    EVD_HWWaveformData &hwdata = pdo->GetWFData ();
	    EVW_WFDataLog *dlog = hwdata.GetDLog ();
	    /* collect hardware stream data and load it into the EVD_VWFDataLog object in SegInfo */
	    for (int aa = 0; aa < num_entries; aa++) {
		if (!stream_entry_array[aa].CheckAnyFlag (EVD_SMFlagNoCollect)) {
		    int32 channel = stream_entry_array[aa].GetChannel ();
		    if (channel != -1) {
			/*local_status =*/ TranslateHWWaveform (pgid, channel, seg_info, dlog, waveforms, stream_entry_array[aa]);
		    }
		}
		else if (stream_entry_array[aa].CheckFlag (EVD_SMFlagError)) {
		    EVD_StreamHandle handle = stream_entry_array[aa].GetHandle ();
		    if (handle != EVD_NullStreamHandle) {
			EVD_BaseStream *base_stream = waveforms.GetStreamPtr (handle);
			if (base_stream != NULL) {
			    base_stream->SetDone (TRUE);
			}
		    }
		}
	    }
	}
    }
    if (TR_DEBUG (TR_APG_SELECT, BIT_31, 0)) {
	
	waveforms.Save ();
    }
    return status;
}

int EVD_StreamEngine::
TranslateHWWaveform (EV_Pgid pgid, int32 channel, EVD_SegInfo *seg_info, EVW_WFDataLog *dlog, EVD_VWFDataLog &waveforms, EVD_StreamMapEntry &map_entry)
{
    int status = EVPD_NoError;
    if (TR_DEBUG (TR_APG_SELECT, BIT_30, 0)) {
	waveforms.Load ();
	MarkAllStreamsDone ();
	return status;
    }
    if ((seg_info != NULL) && (dlog != NULL)) {
	boolean scope = FALSE;
	EVW_WFStreamHdl stream = WF_NULL_STREAM_HDL;
	if (map_entry.GetType() == EVD_ScopeStreamType) {
	    stream = dlog->GetStream (pgid, EVW_WFCAnalogWaveform);
	    scope = TRUE;
	}
	else if (map_entry.GetType() == EVD_ResponseStreamType) {
	    stream = dlog->GetStream (pgid, EVW_WFCResponse);
	}
	if (stream != WF_NULL_STREAM_HDL) {
	    dlog->ProcessStream(stream);
	    int num_events = 0;
	    EVD_StreamHandle handle = map_entry.GetHandle ();
	    if (handle == EVD_NullStreamHandle) {
		int waveform_pin_index = seg_info->FindPgid (pgid);
		handle = waveforms.AddStream (scope ? EVD_ScopeStreamType : EVD_ResponseStreamType,
			waveform_pin_index, map_entry.GetGroup ());
		map_entry.SetHandle (handle);
	    }
	    EVD_BaseStream *base_stream = waveforms.GetStreamPtr (handle);
	    EVW_WFCEventData *evdata = dlog->GetEvents (num_events);
	    if (base_stream != NULL) {
		if (scope) {
		    /*
		     * The first three entries in the EVW_WFDataLog event array are the
		     * resolution, lowest value and highest value respectively.
		     * The EVD_ScopeStream has fields to store these values.
		     */
		    if ((evdata != NULL) && (num_events > 3)) {
			base_stream->PreSize (num_events - 3);
			EVD_ScopeStruct *scope_data = base_stream->GetScopeArray ();
			base_stream->SetStreamResolution (evdata[0].GetLevel ());
			base_stream->SetStreamLow (evdata[1].GetLevel ());
			base_stream->SetStreamHigh (evdata[2].GetLevel ());
			for (int ii = 3; ii < num_events; ii++) {
			    float level = (float)evdata[ii].GetLevel ();
			    double time = evdata[ii].GetTime ();
			    int64 itime = EV_CURTP->Stage3()->TimeToTicks (time);
			    scope_data[ii].Time = itime;
			    scope_data[ii].Event = level;
			}
		    }
		}
		else {
		    if ((evdata != NULL) && (num_events > 0)) {
			base_stream->PreSize (num_events);
			EVD_ResponseStruct *resp_data = base_stream->GetResponseArray ();
			for (int ii = 0; ii < num_events; ii++) {
			    UTL_StateType state = (UTL_StateType)evdata[ii].GetStateType ();
			    EVD_ResponseEvent event = EVD_ResponseStream::GetEvent (state);
			    if (event != EVD_R_ERROR) {
				double time = evdata[ii].GetTime ();
				int64 itime = EV_CURTP->Stage3()->TimeToTicks (time);
				resp_data[ii].Time = itime;
				resp_data[ii].Event = event;
			    }
			}
		    }
		}
		base_stream->SetNumEvents ();
		if (num_events> 0)
		  base_stream->SetDone (TRUE);
	    }
	}
    }
    return status;
}

boolean EVD_StreamEngine::
CollectDataFromHW (EVD_SegInfo *seg_info)
{
    if (seg_info == NULL)
	return FALSE;

    if (TR_DEBUG (TR_APG_SELECT, BIT_30, 0)) {
	return TRUE;
    }

    EVD_PatDebugDataSet *pdds = seg_info->Parent;
    if (pdds != NULL) {
	EVO_PatternDebug *pdo = pdds->GetDebugObject ();
	if (pdo != NULL) {
	    EVD_HWWaveformData &hwdata = pdo->GetWFData ();
	    if (hwdata.CheckFlag (EVD_HWDFlagError)) {
		/* help - need to clear all Done flags in vwfdatalog */
		return FALSE;
	    }
	    else if (hwdata.CheckAnyFlag (EVD_HWDFlagBlockExec)) {
		/* Either done or executing */
	        // check to see if the data being fetched is different than the current 
                // start/end locations, if it is cancel the current fetch and start a
                // new one to get the data for the current scroll position

	      if (pdds->GetStart() != hwdata.GetStart() || pdds->GetEnd() != hwdata.GetStop())
		{
		  // abort current retrieval of response data and get new response data.
		  int a;
		  EVO_PatternDebug* pd = pdds->GetDebugObject();
		  if (pd != NULL) {
		    if (hwdata.CheckAnyFlag (EVD_HWDFlagDone) == false)
			pd->Halt();
		    hwdata.ClearFlag (EVD_HWDFlagWaiting);
		    hwdata.SetFlag (EVD_HWDFlagDone);
		    hwdata.ClearFlag (EVD_HWDFlagCollecting);
		  }
		}
	      else
		return TRUE;
	    }
	    pdds->LoadHWWaveformData ();
	    return TRUE;
	}
    }
    return FALSE;
}


EVD_SimTimingStatus EVD_StreamEngine::
CollectSimTiming (EVD_SegInfo *seg_info, int num_cycles)
{

    if (TR_DEBUG (TR_APG_SELECT, BIT_30, 0)) {
	return EVD_SimTimingDataCollected;
    }

    EVD_PatDebugDataSet *pdds = seg_info->Parent;
    if (pdds != NULL) {
	EVO_PatternDebug *pdo = pdds->GetDebugObject ();
	if (pdo != NULL) {
	    EVD_SimTimingInfo &sim_timing_data = pdo->GetSimTimingData ();
	    if (sim_timing_data.CheckFlag (EVD_SIMFlagError)) {
		return EVD_SimTimingError;
	    }
	    else if (sim_timing_data.CheckAnyFlag (EVD_SIMFlagBlockExec)) {
		/* Either done or executing */
	        // check to see if the data being fetched is different than the current 
                // start/end locations, if it is cancel the current fetch and start a
                // new one to get the data for the current scroll position

	      if (pdds->GetStart() != sim_timing_data.GetStart() || pdds->GetEnd() != sim_timing_data.GetStop())
		{
		  // abort current retrieval of timing data get new timing data
		  EVO_PatternDebug* pd = pdds->GetDebugObject();
		  if (pd != NULL) {
		    if (sim_timing_data.CheckAnyFlag (EVD_SIMFlagDone) == false)
			pd->Halt();
		    sim_timing_data.ClearFlag (EVD_SIMFlagWaiting);
		    sim_timing_data.SetFlag (EVD_SIMFlagDone);
		    sim_timing_data.ClearFlag (EVD_SIMFlagCollecting);
		  }
		}
	      else {
		if (sim_timing_data.CheckFlag(EVD_SIMFlagWaiting))
		  return EVD_SimTimingWaiting;
		else
		  // data has been collected already just display thedata
		  return EVD_SimTimingDataCollected;
	      }
	    }

	    // the data needs to be collected from the utlrt process
	    EVD_SimTimingStatus status = pdds->GetSimTimingInfo(num_cycles);
	    return status;
	}
    }
    return EVD_SimTimingError;
}

void EVD_StreamEngine::
LoadHWWaveformData (EVD_HWWaveformData &wfdata, int seg_index)
{
    EVD_WFSegmentData *seg_data = wfdata.GetSegData (seg_index);
    if (seg_data != NULL) {
	int num_pins = StreamMap.NumPins ();
	seg_data->PreSize (num_pins); /* this presize is only an educated guess */
	IntArray &pins = seg_data->GetPinsIntArray ();
	IntArray &pgids = seg_data->GetPgidIntArray ();
	IntArray &flags = seg_data->GetFlagsIntArray ();
	IntArray &levels = seg_data->GetLevelsIndexIntArray ();
	int num_added = 0; /* number of pins added to the Pins array in EVD_WFSegmentData */
	for (int pin_index = 0; pin_index < num_pins; pin_index++) {
	    EVD_StreamMapEntry *stream_entry_array = StreamMap.GetEntries (pin_index);
	    int num_entries = StreamMap.NumEntries (pin_index);
	    if ((stream_entry_array != NULL) && (num_entries >= 0)) {
		for (int entry_index = 0; entry_index < num_entries; entry_index++) {
		    EVD_StreamType type = stream_entry_array[entry_index].GetType ();
		    if (type == EVD_ResponseStreamType) {
			int chan = stream_entry_array[entry_index].GetChannel ();
			int pgid = stream_entry_array[entry_index].GetPgid();
			if (chan >=0) {
			    pins[num_added] = chan;
			    pgids[num_added] = pgid;
			    flags[num_added++] = EVD_WFSegFlagResponse;
			}
		    }
		    else if (type == EVD_ScopeStreamType) {
			int chan = stream_entry_array[entry_index].GetChannel ();
			int pgid = stream_entry_array[entry_index].GetPgid();
			if (chan >=0) {
			    pins[num_added] = chan;
			    pgids[num_added] = pgid;
			    flags[num_added] = EVD_WFSegFlagScope;
			    levels[num_added++] = stream_entry_array[entry_index].GetScopeLevelIndex ();
			}
		    }
		}
	    }
	}
    }
}


EVD_SimTimingStatus EVD_StreamEngine::
    LoadSimTimingData(EVD_SimTimingInfo& sim_timing_data, EVD_SegInfo* seg_info, int)
{
    EVD_SegVMap* segvmap = (EVD_SegVMap*)GetParent();
    if (segvmap == NULL)
        return EVD_SimTimingError;

    int num_pins   = 0;
    int max_gcells = -1;

    const EV_Pgid* pin_list     = segvmap->GetPinList(num_pins);
    int            largest_pgid = -1;
    int            pin_index    = 0;
    for (pin_index = 0; pin_index < num_pins; pin_index++)
    {
        if ((int)(pin_list[pin_index]) > largest_pgid)
            largest_pgid = pin_list[pin_index];
    }
    sim_timing_data.PreSizePins(largest_pgid);
    int gcells_to_update = 0;

    for (pin_index = 0; pin_index < num_pins; pin_index++)
    {
        // Get the unique gcell list for all the pin in this segment
        // Check to see if the pin is a mux pin, if it is we need to get both the
        // mux pin and its partner.

        EV_Pgid pgid = pin_list[pin_index];
        int                 this_pin_index     = FindPgid(pin_list[pin_index]);
        EVD_StreamMapEntry* stream_entry_array = StreamMap.GetEntries(this_pin_index);
        int                 num_entries        = StreamMap.NumEntries(this_pin_index);

        int num_pins_to_update = 0;
        int pins_to_update[4];
        int stream_pin_index[4];
        int drive           = 0;
        int compare         = 0;
        //int data_to_collect = FALSE;

        for (int ii = 0; ii < num_entries; ii++)
        {
            if (stream_entry_array[ii].GetPgid() == pgid)
            {
                switch (stream_entry_array[ii].GetType())
                {
                case EVD_DriveStreamType:
                    drive           = ii;
                    //data_to_collect = TRUE;
                    break;
                case EVD_CompareStreamType:
                    compare         = ii;
                    //data_to_collect = TRUE;
                    break;
                default:
                    break;
                }

                EV_Pgid pgid_mux;
                if (stream_entry_array[ii].CheckAnyFlag(EVD_SMFlagAnyMux))
                {
                    if (drive >= 0)
                    {
                        pgid_mux = stream_entry_array[drive].GetMuxPin();
                        if (stream_entry_array[drive].CheckFlag(EVD_SMFlagMuxA))
                            num_pins_to_update = 2;
                    }
                    if (!pgid_mux.Valid())
                    {
                        if (compare >= 0)
                        {
                            pgid_mux = stream_entry_array[compare].GetMuxPin();
                            if (stream_entry_array[compare].CheckFlag(EVD_SMFlagMuxA))
                                num_pins_to_update = 2;
                        }
                    }

                    if (!pgid.Valid() || !pgid_mux.Valid())
                        num_pins_to_update = 0; // error condition - expect both to be valid

                    if (num_pins_to_update == 2)
                    {
                        pins_to_update[0]   = pgid;
                        stream_pin_index[0] = FindPgid(pgid);
                        pins_to_update[1]   = pgid_mux;
                        sim_timing_data.AddPins(1, &pgid_mux);
                        stream_pin_index[1] = FindPgid(pgid_mux);
                        seg_info->LoadPinData(pgid_mux); /* Ensure GCellIds are loaded for pgid_mux. They already are loaded for pgid. */
                    }
                }
                else
                {
                    seg_info->LoadPinData(pin_list[pin_index]);
                    pins_to_update[0]   = pin_list[pin_index];
                    stream_pin_index[0] = FindPgid(pin_list[pin_index]);
                    num_pins_to_update  = 1;
                }
            }
        }

        // make sure everything is ok before we proceed
        for (int ip = 0; ip < num_pins_to_update; ip++)
        {
            EV_Pgid local_pgid = EV_Pgid(pins_to_update[ip]);
            if (!local_pgid.Valid() || stream_pin_index[ip] < 0 || seg_info->GetPinInfoPtr(local_pgid) == NULL)
            {
                if (drive >= 0)
                    stream_entry_array[drive].SetFlag(EVD_SMFlagError); // mark error
                if (compare >= 0)
                    stream_entry_array[compare].SetFlag(EVD_SMFlagError); // mark error
                return EVD_SimTimingError;
            }
        }

        int*    gcell_array[4];
        boolean error_condition = FALSE;
        for (int ip = 0; ip < num_pins_to_update; ip++)
        {
            int pin_pgid    = pins_to_update[ip];
            gcell_array[ip] = GCellId[stream_pin_index[ip]].GetArray();
            // Help, this is not the correct way to handle this condition.
            if (gcell_array[ip] == NULL)
                continue;

            // get the cached UniqueGCellIds
            IntArray& sm_unique_gcells    = sim_timing_data.GetUniqueGCells(pin_pgid);
            int*      unique_gcells       = sm_unique_gcells.GetArray();
            int       num_unique_gcellids = sm_unique_gcells.LargestDefined() + 1;

            // get the cached GCellLookp
            IntArray& sm_gcell_lookups  = sim_timing_data.GetGCellLookup(pin_pgid);
            int       num_gcell_lookups = sm_gcell_lookups.LargestDefined() + 1;
            int*      gcell_lookups     = sm_gcell_lookups.GetArray();

            VIntArray UniqueGCells = (num_unique_gcellids > 0) ? VIntArray(unique_gcells, num_unique_gcellids, EVP_ID_Invalid, 16) : VIntArray(EVP_ID_Invalid, 16, 0);
            VIntArray GCellLookup  = (num_unique_gcellids > 0) ? VIntArray(gcell_lookups, num_gcell_lookups, -1, 16) : VIntArray(-1, 16, 0);

            int num_cycles = segvmap->GetVectorMap().NumCycles;
            int num_gcell  = UniqueGCells.LargestDefined() + 1;
            for (int index = 0; index < num_cycles; index++)
            {
                int gcellid = gcell_array[ip][index];
                int gcell   = EVP_GCellID(gcellid).GetIdIndex();
                if ((gcellid >= 0) && (GCellLookup[gcell] == -1))
                {
                    UniqueGCells[num_gcell] = gcellid;
                    GCellLookup[gcell]      = (0x80000000 | num_gcell); // set dirty flag and index for gcell
                    num_gcell++;
                    gcells_to_update++;
                }
            }
            // we now have the UniqueGCells and GCellLookup information for this pin. Copy
            // this infomration into the EVD_SimTimingInfo object.
            num_unique_gcellids     = UniqueGCells.LargestDefined() + 1;
            int* vm_unique_gcellids = UniqueGCells.GetArray();

            if (num_unique_gcellids > 0)
            {
                sm_unique_gcells.PreSize(num_unique_gcellids);
                int* unique_gcells = sm_unique_gcells.GetArray();

                memcpy(unique_gcells, vm_unique_gcellids, sizeof(int) * num_unique_gcellids);

                num_gcell_lookups     = GCellLookup.LargestDefined() + 1;
                int* vm_gcell_lookups = GCellLookup.GetArray();

                sm_gcell_lookups.PreSize(num_gcell_lookups);
                int* gcell_lookups = sm_gcell_lookups.GetArray();
                memcpy(gcell_lookups, vm_gcell_lookups, sizeof(int) * num_gcell_lookups);

                if (pin_pgid > largest_pgid)
                    largest_pgid = pin_pgid;
            }
        }
    }

    sim_timing_data.SetLargestPin(largest_pgid);

    if (gcells_to_update == 0)
    {
        sim_timing_data.ClearFlag(EVD_SIMFlagWaiting);
        sim_timing_data.SetFlag(EVD_SIMFlagDone);
        sim_timing_data.ClearFlag(EVD_SIMFlagCollecting);
        return EVD_SimTimingDataCollected;
    }
    else
        return EVD_SimTimingWaiting;
}

void EVD_StreamEngine::
MarkAllStreamsDone ()
{
    int num_pins = StreamMap.NumPins ();
    for (int pin = 0; pin < num_pins; pin++) {
	int num_entries = StreamMap.NumEntries (pin);
	EVD_StreamMapEntry *entries = StreamMap.GetEntries (pin);
	if ((entries != NULL) && (num_entries > 0)) {
	    for (int ii = 0; ii < num_entries; ii++) {
		entries[ii].SetFlag (EVD_SMFlagDone);
	    }
	}
    }
}

//=================================================================================================
// EVD_VectorData - VectorData object, contains per cycle gcellids for use in the pattern debug
// tool and the wfcapture tool for the drive and response data.
//=================================================================================================



//-------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------
EVD_VectorData::
EVD_VectorData(const UTLDigitalSlice& digSlice, VInt2dArray& gcellids, EVO_PatSetup* patsetup):
  VectorMap(),
  PinCycleMap(BASE_SHMINFO,0),
  NumBriefPatlv(0),
  BriefPatlv(BASE_SHMINFO,0, 1),
  DatalogMode(FALSE),
  FullPinList (BASE_SHMINFO,-1, 1),
  GCellIds(gcellids),
  HWIndexToCycle(-1, 1),
  m_patsetup(patsetup),
  m_digSlice(digSlice)
{
}

//-------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------
EVD_VectorData::
~EVD_VectorData()
  
{
}

void EVD_VectorData::
Zap()
{
    // do not zap m_thread
    VectorMap.Zap();
    PinCycleMap.Zap();
    NumBriefPatlv = 0;
    BriefPatlv.Zap();
    GCellIds.Zap();
} 



void EVD_VectorData::
UpdateDspCycleMaps(int cycle, VBitArray& dsp_used, PatternLV *patlv, int8 *cycle_map)
{
  int maxdspid = dsp_used.LargestDefined();
    for (int dspid  = 0; dspid < maxdspid + 1; dspid++)
    {
    boolean used = (dsp_used.GetBit(dspid) != 0);
        if (used == TRUE)
        {
      // get the dsp reference and get the pins and type of the reference
      PinReferenceId dsprefid(dspid);
      int ref_index = patlv->GetPinReferenceIndex(dsprefid);
      UTL_ReferenceType reftype = patlv->GetPinReferenceType(ref_index);
            if (reftype == UTL_PAT_REF_DSPSend || reftype == UTL_PAT_REF_RegSend)
            {
	// get the pins for this refrenece and update pin_cycle_map for those pins
	// also update the cycle map to set dsp_send or reg_send bits.
	EV_Pgid refpins = patlv->GetPinReferencePgid(ref_index);
	int num_refpins = 0;

	// mark the cycle
	if (reftype == UTL_PAT_REF_DSPSend) 
	  cycle_map[cycle] |= EVD_CycleDspSend;
	else if (reftype == UTL_PAT_REF_RegSend)
	  cycle_map[cycle] |= EVD_CycleRegSend;
	
	// mark the pin_cyle of the pins that are used by this reference
                int *pin_list = refpins.GetPinList(num_refpins);
                for (int pin_index = 0; pin_index < num_refpins; pin_index++)
                {
	  int pin = pin_list[pin_index];
	  int pin_loc = FindPgid(pin);
                    if (pin_loc >= 0)
                    {
	    if (reftype == UTL_PAT_REF_DSPSend) 
	      PinCycleMap[pin_loc][cycle] |= EVD_PinCycleDspSend; 
	    else if (reftype == UTL_PAT_REF_RegSend) 
	      PinCycleMap[pin_loc][cycle] |= EVD_PinCycleRegSend; 
	  }
	}
      }
    }
  }
}

//-------------------------------------------------------------------------------------
// Determine the data source for the each pin/cycle. Is the data from the simulated
// pattern vector space, scan, dsp, etc.
//-------------------------------------------------------------------------------------
int EVD_VectorData::
GeneratePinCycleMap(PatternLV *patlv, EV_PatternType& pat_type)
{
    if (!patlv) return 0;

    // only generate this map for cpm patterns
    UTLPatternContent pat_content = patlv->GetPatternType().GetPatternContent();
    if (pat_content != UTL_LOGIC_PAT && pat_content != UTL_USEQ_PAT && pat_content != UTL_SCAN_PAT) 
        return (0);

    const MicroInstTable *micro_inst_table = NULL;
    MicroInstParser *micro_inst_parser = NULL;
    if (patlv->MicroInstrTableUsed())
    {
      // contains micro instructions other than rpt or nop
      micro_inst_table = patlv->GetMicroInstTable();
      micro_inst_parser = patlv->GetMicroInstParser();
    }
    boolean dsp_send = (patlv->ContainsDspMicroInstr()) ? TRUE : FALSE; // check for dsp_send
    boolean scan_pattern = FALSE;
    EV_Pgid scan_pins;
    // Check for scan
    if (patlv->IsScanPattern())
    {
      scan_pattern = TRUE;
      scan_pins  = patlv->GetScanPinList();
    }
    // check to see if the work space is open for this pattern, if it is not open
    // create the work space object (the workspace will be empty)
    bool opened_ws = FALSE;
    patlv->GetWSPtr(opened_ws, TRUE);
    int dataRatio = m_digSlice.GetDataRatio();
    WSVectorDataStorage *ws_ptr = patlv->GetDataRatioWSPtr(dataRatio); // get the data ratio session

    // first check if there are any dpm/scan pins in the pattern
    int num_full_pins = FullPinList.LargestDefined() + 1;
    EV_Pgid *full_pin_list = (EV_Pgid *)FullPinList.GetArray();
    //EV_Pgid lvpins = patlv->GetLVPins();
    VIntArray PinCheck(BASE_SHMINFO, 0, 1);
    PinCheck.PreSize(num_full_pins);
    int *pin_check = PinCheck.GetArray();
    int map_pins = 0;
    int16 *pin_lookup_array;
    int num_aliasids;

    // first loop through the pattern cycles to determine the cycle type (check for scan
    // dsp send, regsend, capture, digrf3d. For scan patterns use the scan_offsets, for
    // send patterns use the micro instruction. This loop will also mark the per pin
    // usage (pin_cycle_format) for dsp pins.
    int num_cycles = VectorMap.NumCycles;
    int *vmap_vectoroffset = VectorMap.GetVectorOffsetArray();
    PatternLV **vmap_patdata = VectorMap.GetPatDataArray();
    int* vmap_dataratiocount = VectorMap.GetDataRatioCountArray();

    VIntArray CycleCheck(BASE_SHMINFO, 0, 1);
    CycleCheck.PreSize(num_cycles);
    int *cycle_check = CycleCheck.GetArray();
    int8 *cycle_map = PinCycleMap[num_full_pins].GetArray();

    VectorOffsetArray *vector_offsets = ws_ptr->GetOffsetArray();

    for (int cycle_index = 0; cycle_index < num_cycles; cycle_index++)
    {
        if (vmap_patdata[cycle_index] != patlv || cycle_check[cycle_index])
	    continue;  // only analyze cycles for the current pattern, or we have already analyzed this cycle.
	
	int block_num = ws_ptr->GetLocatorArrayIndex(vmap_vectoroffset[cycle_index] * dataRatio);
	int block_start_offset = -1;
	int num_block_vecs = 0;
	
        int64 *scan_block_offsets = NULL;
	//int scan_block_size = 0;
	int scan_block = FALSE;
	
	
        int *micro_inst_data = NULL;
	if (dsp_send & micro_inst_table != NULL)
	    // To find the vectors which use Dsp, we need to parse the micro-instruction and then find
	    // out the PinReferenceType and pins. first read the block data for micro-instructions from the workspace
	    micro_inst_data =  ws_ptr->GetMicroInstBlockData(block_num, block_start_offset, num_block_vecs);

        if (scan_pattern)
        {
	    // this pattern is a scan pattern and this block contains scan vectors. Get the scan offsets so
	    // we can get the vectors which are scan vectors.
	    VectorOffsetData *vector_block = (*vector_offsets)[block_num].dref();
	    scan_block = vector_block->IsScanBlock();
            if (scan_block)
            {
	        scan_block_offsets = vector_block->GetScanOffsets();

		// UDIG HELP  SCAN
		//scan_block_size = 0;
		block_start_offset = vector_block->get_vo_offset();
		num_block_vecs = vector_block->get_vo_size();
	    }
	}
	// process all the cycles which are in this block of the workspace. Look through all remaining
	// cycles to see if any are in this block, if the cycle is in this block set the cycle information
        // int  cycle_map array.
	int prev_offset = -1;
	int prev_cycle_type = EVD_CycleGenPatData;

        if (micro_inst_data != NULL || scan_block_offsets != NULL)
        {
	    // look for the cycles which use dsp send and mark the cycle_map and PinCycleMaps

            for (int cycle_index_blk = cycle_index; cycle_index_blk < num_cycles; cycle_index_blk++)
            {
                if (vmap_patdata[cycle_index_blk] != patlv)
                    continue;  // different pattern
		int block_offset = vmap_vectoroffset[cycle_index_blk] * dataRatio - block_start_offset;
                if (block_offset >= 0 && block_offset < num_block_vecs)
                {
		    // the cycle were are looking for is in the current block
                    cycle_check[cycle_index_blk] = 1;
		  
		    if (prev_offset == block_offset)
		        // last cycle was at the same offset in the pattern, 
		        cycle_map[cycle_index_blk] = prev_cycle_type;
                    else
                    {
		        // found a cycle that we have not processed yet, figure out if what type of cycle this is.

                        if (scan_block_offsets != NULL)
                        {
			    // check for scan vectors
                            if (scan_block_offsets[block_offset] & WS_VEC_TYPE_SCAN)
                            {
			      
			        int num_scanpins = 0;
                                int *scan_pin_list = scan_pins.GetPinList(num_scanpins);
                                for (int spin_index = 0; spin_index < num_scanpins; spin_index++)
                                {
				    int scan_pin = scan_pin_list[spin_index];
				    PinCycleMap[scan_pin][cycle_index_blk] |= EVD_PinCycleScan; 
				}
				
				cycle_map[cycle_index_blk] |= EVD_CycleScan;
			    }
			}
			
                        if (micro_inst_data != NULL)
                        {
			  
			  // check for DspSend or RegSend cycle
			  micro_instr_id micro_id;
			  micro_id.data = micro_inst_data[block_offset];
			  
                            if (micro_id.id.inst_id < MICRO_ID_LAST || micro_id.id.inst_id == MICRO_ID_SHD)
                            {
                                const char *Str = micro_inst_table->GetMicroInstData(micro_id.id.inst_id);
			      EVi_RefTable *Refs = NULL;
			      int NumLabels = 0;
			      boolean parse_good = micro_inst_parser->Parse(Str, NumLabels, Refs);
                                if (parse_good)
                                {
				  boolean contains_hold = micro_inst_parser->ContainsHold();
				  boolean contains_next = micro_inst_parser->ContainsNext();
				  boolean contains_start = micro_inst_parser->ContainsStart();
				  // get micro instruction information, check to see if this is a DSP cycle.
                                    if (contains_hold || contains_next || contains_start)
                                    {
				      // contains a dsp instruction which we need to get the data for the dsp pins when on
				      // the hardware.  First get the dsp instruction refs so we can figure out what
				      // type of dsp instruction was found and which pins it affects.
				    
				      VBitArray& hold_used = micro_inst_parser->GetHoldUsed();
				      VBitArray& next_used = micro_inst_parser->GetNextUsed();
				      VBitArray& start_used = micro_inst_parser->GetStartUsed();
				      if (contains_hold)
					  UpdateDspCycleMaps(cycle_index_blk, hold_used, patlv, cycle_map);
				      if (contains_next)
					  UpdateDspCycleMaps(cycle_index_blk, next_used, patlv, cycle_map);
				      if (contains_start)
					  UpdateDspCycleMaps(cycle_index_blk, start_used, patlv, cycle_map);
				      prev_cycle_type = cycle_map[cycle_index_blk];
				      
				  } 
			      }
			  }
			}
		    }
		}
	    }
	}
        else
        {
	    // the pattern does not use any micro-instructions besides nop and rpt
	    cycle_map[cycle_index] = EVD_CycleGenPatData;
	}
    }
    
    return (0);
}

//-------------------------------------------------------------------------------------
// Copy the input pin list into the vector data full pin list
//-------------------------------------------------------------------------------------
int EVD_VectorData::
GeneratePinList(EV_Pgid seg_pgid)
{
    int status = EVPD_NoError;
    int num_full_pins;
    int *pin_list = seg_pgid.GetPinList(num_full_pins);
    if (num_full_pins == 0)
      status = EVPD_ErrNoPins;
    else
    {
      FullPinList.Zap();
      FullPinList.PreSize(num_full_pins);
        int *full_pin_list = FullPinList.GetArray();
      for (int ii = 0; ii < num_full_pins; ii++)
	full_pin_list[ii] = pin_list[ii];
    }
    return (status);
}

int EVD_VectorData::
FindPgid (EV_Pgid pgid) const
{
    int num_full_pins = FullPinList.LargestDefined()+1;
    EV_Pgid* full_pin_list = (EV_Pgid*) FullPinList.GetArray();
    if ((full_pin_list != NULL) && (num_full_pins > 0)) {
	for (int ii = 0; ii < num_full_pins; ii++) {
	    if (pgid == full_pin_list[ii]) {
		return ii;
	    }
	}
    }
    return -1;
}

//-------------------------------------------------------------------------------------
// Copy VectorMap contents into the local cycle_map data structure.
//-------------------------------------------------------------------------------------
int EVD_VectorData::
LoadVectorMap(EVD_SegInfo *seg_info)
{
    int status = EVPD_NoError;
    int num_cycles = VectorMap.NumCycles;
    if (num_cycles == 0)
        return (EVPD_ErrNoCycles);

    if (seg_info == NULL)
        return (EVPD_ErrNoSegments);

    // initialize size which also initializes header array
    seg_info->SetNumCycles(num_cycles);
    EVD_HeaderStruct *cycle_map = seg_info->GetHeaderArray();
    PatternLV **brief_patlv = (PatternLV **)BriefPatlv.GetArray();
    int64 *vmap_perioddata = VectorMap.GetPeriodDataArray();
    int64 *vmap_cycletime = VectorMap.GetCycleTimeArray();
    int *vmap_cyclecount = VectorMap.CycleCount.GetArray();
    int *vmap_vectoroffset = VectorMap.GetVectorOffsetArray();
    int *vmap_repeatnum = VectorMap.GetRepeatNumArray();
    PatternLV **vmap_patdata = VectorMap.GetPatDataArray();

    // set vector types and scan bit info
    int num_full_pins = FullPinList.LargestDefined() + 1;
    int8 *total_cycle_map = PinCycleMap[num_full_pins].GetArray();

    int ii;
    for (ii = 0; ii < num_cycles; ii++)
    {
	cycle_map[ii].Period = vmap_perioddata[ii];
	cycle_map[ii].Cycle = vmap_cyclecount[ii];
	cycle_map[ii].Time = vmap_cycletime[ii];
	cycle_map[ii].ScanBit = -1;

        if (total_cycle_map != NULL && (total_cycle_map[ii] & EVD_CycleScan) == EVD_CycleScan)   // scan
        {
	  //scan cycle 
	  cycle_map[ii].ScanBit = vmap_repeatnum[ii];
          cycle_map[ii].EditFlag = 2; // editable since repeat = 1
	}
        else
        {
            if (vmap_repeatnum[ii] > 1)
              cycle_map[ii].EditFlag = 1; // editable but repeat > 1 
            else
              cycle_map[ii].EditFlag = 2; // editable since repeat = 1
        }
    }
    for (ii = 0; ii < NumBriefPatlv; ii++)
    {
        PatternLV *patlv = brief_patlv[ii];
	int16 patindex = seg_info->FindPatName(brief_patlv[ii]->GetName());
	// determine where pattern data should be stored in cycle_map

	// confirm that patindex matches index in BriefPatlv
	if (ii != patindex)
	    status = EVPD_ErrPatternIndexMismatch;

	int offset;
	int evo_line;
	int i2;
        for (i2 = 0; i2 < num_cycles; i2++)
        {
            if (vmap_patdata[i2] == patlv)
            {
		cycle_map[i2].PatNameIds = patindex;
		offset = vmap_vectoroffset[i2];
		cycle_map[i2].PatOffsets = offset;
		patlv->GetEVOLineNumber(offset, evo_line);
		cycle_map[i2].EvoLine = evo_line;
	    }
	}
    }
    if (status)
        Zap();

    return (status);
}  

//=================================================================================================
//=================================================================================================


int GetLookupStatus(EVP_VSegStatus_t vmap_status)
{
  int status = EVPD_NoError;
  if (vmap_status & EVP_BadCpmPattern) { // non-deterministic CPM pattern;
    if (vmap_status & EVP_CpmDpmLookupProblem)
      status = EVPD_ErrCpmDpmLookupProblem;
    else if (vmap_status & EVP_CpmBadExternalJump)
      status = EVPD_ErrCpmBadExternalJump;
    else if (vmap_status & EVP_CpmStackFull)
      status = EVPD_ErrCpmStackFull;
    else if (vmap_status & EVP_CpmIndirectJump)
      status = EVPD_ErrCpmIndirectJump;
    else if (vmap_status & EVP_CpmConditionalJump)
      status = EVPD_ErrCpmConditionalJump;
    else if (vmap_status & EVP_UserReset)
      status = EVPD_ErrUserReset;
    else if (vmap_status & EVP_InfiniteJump)
      status = EVPD_ErrInfiniteJump;
    else if (vmap_status & EVP_InfiniteCondJump)
      status = EVPD_ErrInfiniteCondJump;
  }
  else if (vmap_status & EVP_MissingLookup)
    status = EVPD_ErrMissingLookup;
  else 
    status = EVPD_ErrNoVectorMap;
  return status;
}

//----------------------------------------------------------------------
// retrieve the VectorMap structure and PinCycle data using the start/stop times
//----------------------------------------------------------------------
int EVD_VectorData::
GetPatternData(int64 frame_start, int64 frame_end)

{
    int status = EVPD_NoError;
    // clear out old data
    Zap();
    
    // retrieve vector map
    EVP_VSegStatus_t vmap_status = EVP_NoData;
    if (m_patsetup->GetSegmentVectorMap(m_digSlice, frame_start, frame_end, VectorMap) == 0)
    {
        vmap_status = VectorMap.DataStatus;
        if (vmap_status & EVP_BadCpmPattern) // non-deterministic CPM pattern;
          status = GetLookupStatus(vmap_status);
        else if (vmap_status & EVP_MissingLookup)
            status = EVPD_ErrMissingLookup;
        else
            status = EVPD_ErrNoVectorMap;
        m_patsetup->GetSegmentErrorData(m_digSlice, ErrData);
        return (status);
    }
    int count_per_cycle = 1;

    // store EVD_HW_PatternData indicies into HWIndexToCycle
        // for use in retrieving dsp pin data.
        int num_map_cycles = VectorMap.NumCycles;
        HWIndexToCycle.Zap();
        HWIndexToCycle.PreSize(num_map_cycles);
    
    EVD_HW_PatternData *hw_patdata = GetHWPatternData();
    int num_hw_cycles = (hw_patdata != NULL) ? hw_patdata->NumCycles() : 0;
    if (num_hw_cycles > 0)
    {
            int hw_count = hw_patdata->GetStartCount();
        int *vmap_cyclecount = VectorMap.CycleCount.GetArray();
        if (((hw_count + num_hw_cycles) > vmap_cyclecount[0]) && (vmap_cyclecount[num_map_cycles - 1] < hw_count))
        {
        	// data ranges overlap - continue to store index values in vmap
        	int index = 0;
        	if (vmap_cyclecount[0] > hw_count)
        	    index = vmap_cyclecount[0] - hw_count;
            int *hw_index_to_cycle = HWIndexToCycle.GetArray();
        	int ii;
            for (ii = 0; ii < num_map_cycles; ii++)
            {
        	    if (vmap_cyclecount[ii] < hw_count)
        		continue;
        	    if (index >= num_hw_cycles)
        		break;
        	    hw_index_to_cycle[ii] = index++;
        	}
            }
        }
    
    int num_cycles = VectorMap.NumCycles;
    if (num_cycles == 0)
        return (EVPD_ErrNoCycles);
    
    BriefPatlv.PreSize(1);
    NumBriefPatlv = 0;
    PatternLV **vmap_patdata = VectorMap.GetPatDataArray();
    int *vmap_vectoroffset = VectorMap.GetVectorOffsetArray();
    int *vmap_repeatnum = VectorMap.GetRepeatNumArray();
    int *hw_index_to_cycle = HWIndexToCycle.GetArray();
    
    PatternLV *patlv;
    int kap_address = 0;
    int kap_orig_num_vectors = 0;
    int kap_expand_flag = FALSE;

    VIntArray cycle_complete(BASE_SHMINFO, 0, 1);
    cycle_complete.PreSize(num_cycles);
    
    // find source patterns for main driving pattern
    // PAR TBD - all this loop does atm is fill up the BriefPatlv array.
    // it looks like it used to do something with KAP, but with the never
    // filled in kap values above it does nothing right now.
    int ii;
    //int generic_offset = 0;
    for (ii = 0; ii < num_cycles; ii++)
    {
        if (cycle_complete[ii] == TRUE)
            continue;
        // retrieve and set new array with svm patterns
        patlv = vmap_patdata[ii];
	// 32_to_64_porting
        BriefPatlv[NumBriefPatlv++] = (intptr_t)patlv;
        cycle_complete[ii] = TRUE;
        //
        // Process the rest of the cycles using this patlv
        if (!patlv)
        {
            status = EVPD_ErrNoVectorMap;
            continue;
        }
        UTLPatternContent pat_content = patlv->GetPatternType().GetPatternContent();
        for (int i2 = ii; i2 < num_cycles; i2++)
        {
            if (vmap_patdata[i2] == patlv)
            {
                //generic_offset = vmap_vectoroffset[i2];
                if (pat_content == UTL_KAP_PAT)
                {

        	}
    
        	cycle_complete[i2] = TRUE;
            }
        }
    }
    
    // retrieve pattern type for generating pin/cycle map.
    // all patterns in thread must have the same execution mode.
    if (!vmap_patdata[0]) return -1;
    EV_PatternType pat_type = vmap_patdata[0]->GetPatternType();
    
    PatternLV **brief_patlv = (PatternLV **)BriefPatlv.GetArray();
    
    // fill in pin/cycle map for all generic patterns
    int num_full_pins = FullPinList.LargestDefined() + 1;
    PinCycleMap.PreSize(num_full_pins, num_cycles);
    GCellIds.PreSize(num_full_pins, num_cycles);
    brief_patlv = (PatternLV **)BriefPatlv.GetArray();
    for (ii = 0; ii < NumBriefPatlv; ii++)
        GeneratePinCycleMap(brief_patlv[ii], pat_type);
    
    if (status)
        Zap();
    
    return (status);
}  

  //----------------------------------------------------------------------
  // fills in the per cycle gcellid  list, optionally the alias_data, color_data
  // bkcolor_data,  edit_flags, and levels_data.
  //----------------------------------------------------------------------
int EVD_VectorData::
LoadPinData(EV_Pgid pin_id,
            char *alias_data,
            int *color_data,
            int *bkcolor_data,
            int8 *edit_flags,
            int8 *level_data)
{
    enum dash_type
    {
        EVP_DashAlias = 1,
        EVP_DashPeriod = 2
    };
    if (!ValidMap())
        return (1);

    int dataRatio = m_digSlice.GetDataRatio();
    boolean get_only_gcells = (alias_data == NULL && color_data == NULL && bkcolor_data == NULL && edit_flags == NULL && level_data == NULL);
    int num_cycles = VectorMap.NumCycles;
    int *vmap_vectoroffset = VectorMap.GetVectorOffsetArray();
    PatternLV **vmap_patdata = VectorMap.GetPatDataArray();
    int *vmap_repeatnum = VectorMap.GetRepeatNumArray();
    int *vmap_cyclecount = VectorMap.GetCycleCountArray();
    int *vmap_dataratiocount = VectorMap.GetDataRatioCountArray();

    EV_Cpgid cpgid = m_patsetup->GetCpgid();
    EVP_PatternGroup *pgptr = cpgid.GetPatternGroup();
    EV_WFTNameId dash_wftnameid = EV_WFTNameId("-", cpgid);
    int dash_wftrefid = WFTRefID(dash_wftnameid);

    int num_full_pins = FullPinList.LargestDefined() + 1;
    EV_Pgid *full_pin_list = (EV_Pgid *)FullPinList.GetArray();

    int pin_index = 0;
    for (pin_index = 0; pin_index < num_full_pins; pin_index++)
    {
        if (full_pin_list[pin_index] == pin_id)
            break;
    }
    if (pin_index >= num_full_pins)
        return (1);
    int tch = EVD_SegVMap::GetTCNum(pin_id, EV_CURTP->GetDisplayableSite());

    int8 *pin_cycle_map = PinCycleMap[pin_index].GetArray();
    int *gcell_data = GCellIds[pin_index].GetArray();

    int num_hw_log_cycles = 0;
    int hw_log_start_count = 0;
    EVD_HW_PatternData *hw_patdata = GetHWPatternData();
    if (hw_patdata)
    {
        num_hw_log_cycles = hw_patdata->NumCycles();
        hw_log_start_count =  hw_patdata->GetStartCount();
        //int local_cycle_num = cycle_num - hw_patdata->GetStartCount();
    }
    boolean dsp_send = FALSE;

    // Fill in the alias and color data for this pin for all cycles.
    int ii;
    for (ii = 0; ii < num_cycles; ii++)
    {
        if ((get_only_gcells || alias_data[ii]) && gcell_data[ii] != EVP_ID_Invalid)
            continue;  // already found

        if (vmap_patdata[ii] == NULL)
            continue;
        PatternLV *patlv = vmap_patdata[ii];
        dsp_send = FALSE;
        if (patlv->ContainsDspMicroInstr())
            dsp_send = TRUE;

        short *pin_type = patlv->GetPinTypes();

        // check that the pin is part of current pattern
        // if not, mark all cycles as missing data
        EV_Pgid lvpins = patlv->GetLVPins();
        if (lvpins.ElementOf(pin_id) == 0)
            continue;

        // check to see if the work space is open for this pattern, if it is not open
        // create the work space object (the workspace will be empty)
        bool opened_ws = FALSE;
        patlv->GetWSPtr(opened_ws, TRUE); // open the session for all data ratios
        WSVectorDataStorage *ws_ptr = patlv->GetDataRatioWSPtr(dataRatio); // get the data ratio session

        int vec_data_size = -1;
        int start_loc = -1;
        int16 *pin_data = patlv->GetPinVectorBlock(vmap_vectoroffset[ii], pin_id, start_loc, vec_data_size);

        bool is_scan_pin = false;
        EV_Pgid scan_pins = patlv->GetScanPinList();
        if (scan_pins.ElementOf(pin_id))
            is_scan_pin = true;

        int64 *scan_offsets;
        int start_scan_offset  = 0;
        int scanoffset_size = 0;
        int block_num = ws_ptr->GetLocatorArrayIndex(vmap_vectoroffset[ii]);
        if (patlv->IsScanPattern())
        {
            int start_loc;
            scan_offsets = ws_ptr->GetScanOffsetsBlock(block_num, start_loc, scanoffset_size);
            int start_offset = vmap_vectoroffset[ii] - start_loc;
            if (scan_offsets != NULL)
            {
                // add all the scan blocks contained in this block upto the target start vector
                for (int index = 0; index < start_offset; index++)
                {
                    if ((scan_offsets[index] & WS_VEC_TYPE_SCAN) == WS_VEC_TYPE_SCAN)
                    {
                        int scan_def_index = scan_offsets[index] & WS_SCAN_OFFSET_MASK;
                        WSScanDefinition& scanDef = ws_ptr->GetScanDefintion(block_num, scan_def_index);
                        start_scan_offset += (scanDef.ScanChainLength - 1);
                    }
                }
                if ((scan_offsets[start_offset] & WS_VEC_TYPE_SCAN) == WS_VEC_TYPE_SCAN)
                {
                    // we are currently in a scan vector some number of counts, we need to offset the start offset
                    // by that number of counts to get to the correct location for the data we are looking for.
                    start_scan_offset += (vmap_repeatnum[ii] - 1);
                }

            }
        }
        // fill in alias chars for all offsets in this block
        // calculate and store alias characters for each offset value when it is used.
        // these aliases will then be available for repeats or loops.
        int num_cells = pgptr->GetNumCells(pin_id);

        VByteArray CellIdToAliasId(-1, 5, num_cells);
        VIntArray  CellIdToWFTRefId(-1, 5, num_cells);
        VIntArray  CellIdToGCell(0, 5, num_cells);
        VByteArray GCellFlagMap(0, 5, num_cells);
        VByteArray CellIdToAlias(0, 5, num_cells);

        char *cellid_to_aliasid = (char *)CellIdToAliasId.GetArray();
        int *cellid_to_wftrefid =  CellIdToWFTRefId.GetArray();
        int *cellid_to_gcell = CellIdToGCell.GetArray();
        int8 *gcell_flag_map = (int8 *)GCellFlagMap.GetArray();
        char *cellid_to_alias = (char *)CellIdToAlias.GetArray();

        VIntArray ColorMap(0, 5, 0);
        VByteArray LevelMap(0, 5, 0);
        int *color_map = NULL;
        int8 *level_map = NULL;

        if (get_only_gcells == FALSE)
        {
            ColorMap.PreSize(num_cells + 1);
            LevelMap.PreSize(num_cells + 1);
            color_map = ColorMap.GetArray();
            level_map = (int8 *)LevelMap.GetArray();
        }

        int *hw_index_to_cycle = HWIndexToCycle.GetArray();

        int scan_offset = 0;
        int pin_data_offset = 0;
        int post_scan_offset = 0;
        for (int i2 = ii; i2 < num_cycles; i2++)
        {
            if ((get_only_gcells || alias_data[i2]) && gcell_data[i2] != EVP_ID_Invalid)
                continue;  // already found
            if (vmap_patdata[i2] != patlv)
                break;  // different pattern

            if (get_only_gcells == FALSE)
            {
                // pattern does not use another pattern (scan, dpm)
                if (vmap_repeatnum[i2] > 1)
                    edit_flags[i2] = 1; // editable but repeat > 1
                else
                    edit_flags[i2] = 2; // editable since repeat = 1
            }
            if (vmap_vectoroffset[i2] < 0) // invalid vector
            {
                if (get_only_gcells == FALSE)
                    alias_data[i2] = '?';
                continue;
            }

            int vec_offset = (vmap_vectoroffset[i2] - start_loc) * dataRatio + vmap_dataratiocount[i2];
            int scan_cycle = 0;
            EVP_GCellType gcell_type = EVP_GCellType(EVP_NormalId, FALSE, FALSE);

            if (patlv->IsScanPattern())
            {
                post_scan_offset = 0;
                if ((vec_offset >= 0 && vec_offset < scanoffset_size) && scan_offsets != NULL &&
                    ((scan_offsets[vec_offset] & WS_VEC_TYPE_SCAN) == WS_VEC_TYPE_SCAN))
                {
                    int scan_def_index = scan_offsets[vec_offset] & WS_SCAN_OFFSET_MASK;

                    WSScanDefinition& scanDef = ws_ptr->GetScanDefintion(block_num, scan_def_index);
                    if (vmap_repeatnum[i2] < scanDef.ScanChainLength)
                        post_scan_offset  = 1;

                    if (is_scan_pin)
                        gcell_type = EVP_GCellType(EVP_ScanId, FALSE, FALSE);
                }
            }

            pin_data_offset = (vec_offset + start_scan_offset + scan_offset);
            scan_offset += post_scan_offset;


            if (pin_data_offset >= 0 && pin_data_offset < vec_data_size)
            {
                int cellid = pin_data[pin_data_offset];
                if (dsp_send && num_hw_log_cycles > 0 && i2 >= 0)
                {
                    // process dsp/reg send cells, get the cellid data from the HWVectorData object
                    int cycle_index = vmap_cyclecount[i2] - hw_log_start_count;
                    if (cycle_index >= 0 && cycle_index < num_hw_log_cycles && tch >= 0)
                    {
                        // get the data from the HWVectorData object
                        int mask, wsselect;
                        int hw_cycle = hw_index_to_cycle[i2];
                        int newcellid = 0;
                        // tch is -1 for NULL pins, we do not want to get the cellid for hw for NULL pins
                        if (hw_patdata->GetPinData(tch, hw_cycle, newcellid))
                            if (newcellid >= 0)
                            {
                                if ((pin_cycle_map[i2] &  EVD_PinCycleDsp) == 0)
                                    pin_cycle_map[i2] |= EVD_PinCycleDsp;
                                cellid = newcellid;
                            }
                    }
                }

                if (cellid_to_aliasid[cellid] == -1)
                {

                    // check for marker dash
                    cellid_to_alias[cellid] = pgptr->GetAlias(pin_id, cellid);
                    UNAM_SOURCE alias_src = pgptr->GetAliasSrc(pin_id, cellid_to_alias[cellid]);
                    if (alias_src == UNAM_SOURCE_PREV)
                    {
                        gcell_flag_map[cellid] |= EVP_DashAlias;
                        if (i2 == 0 && num_hw_log_cycles > 0)
                        {
                            int cycle_index = vmap_cyclecount[i2] - hw_log_start_count;
                            // tch is -1 for NULL pins, we do not want to get the cellid for hw for NULL pins
                            if (cycle_index >= 0 && cycle_index < num_hw_log_cycles && tch >= 0)
                            {
                                // get the data from the HWVectorData object
                                int mask, wsselect;
                                int hw_cycle = hw_index_to_cycle[i2];
                                int newcellid = 0;
                                if (hw_patdata->GetPinData(tch, hw_cycle, newcellid))
                                    if (newcellid >= 0)
                                        cellid = newcellid;
                            }
                        }
                    }

                    // get the gcellid
                    EVP_GCellID gcell(cellid, cpgid, gcell_type);
                    cellid_to_gcell[cellid] = gcell.GetID();

                    // get the wftfrefid and aliasid
                    int aliasid = 0, lwftrefid = 0, usage = 0;
                    int status = pgptr->GetCellData(pin_id, cellid, aliasid, lwftrefid, usage);
                    if (status == 0)
                    {
                        if (get_only_gcells == FALSE)
                            color_map[cellid] = pgptr->GetColorID(aliasid, pin_id);
                        cellid_to_wftrefid[cellid] = lwftrefid;
                        cellid_to_aliasid[cellid] = aliasid;
                    }

                    if (get_only_gcells == FALSE)
                    {
                        if (pgptr->GetData0Index(aliasid, pin_id) == aliasid)
                            level_map[cellid] = 0;
                        else
                            level_map[cellid] = 1;
                    }

                    if (lwftrefid == dash_wftrefid)
                        gcell_flag_map[cellid] |= EVP_DashPeriod;  // set flag that there is a dash period
                }

                if (get_only_gcells == FALSE)
                {
                    alias_data[i2] = cellid_to_alias[cellid];
                    color_data[i2] = color_map[cellid];
                    level_data[i2] = level_map[cellid];
                }

                if (gcell_flag_map[cellid])
                {
                    // recalculate gcell because of dash period or dash alias
                    int aliasid = cellid_to_aliasid[cellid];
                    int wftrefidv = cellid_to_wftrefid[cellid];
                    int prev_aliasid = aliasid;
                    int prev_wftrefid  = -1;
                    if (i2 > 0)
                    {
                        // not the first cycle, get the gcell from the previous cycle
                        EV_Cpgid prev_cpgid;
                        int prev_cellid = -1;
                        EVP_GCellType prev_gcell_type = EVP_GCellType(EVP_NormalId, FALSE, FALSE);

                        EVP_GCellID prev_gcell = gcell_data[i2 - 1];
                        prev_gcell.GetData(prev_cellid, prev_cpgid, prev_gcell_type);

                        prev_aliasid = cellid_to_aliasid[prev_cellid];
                        prev_wftrefid = cellid_to_wftrefid[prev_cellid];
                    }
                    else if (i2 == 0)
                    {
                        // get the wftrefid of the previous cycle
                        if (num_hw_log_cycles > 0)
                        {
                            int cycle_index = vmap_cyclecount[i2] - hw_log_start_count;
                            if (cycle_index >= 0 && cycle_index < num_hw_log_cycles)
                            {
                                // get the data from the HWVectorData object
                                int hw_cycle = hw_index_to_cycle[i2];
                                int wftnameidv = hw_patdata->GetVectorWFTRefId(hw_cycle);
                                EV_WFTNameId prev_wftnameid(wftnameidv);
                                prev_wftrefid = WFTRefID(prev_wftnameid);
                            }
                        }
                        else
                        {
                            EVP_VectorID vectorid(VectorMap.GetLastDefinedVectorId());
                            EV_WFTNameId prev_wftnameid = vectorid.GetWFTNameId();
                            prev_wftrefid = WFTRefID(prev_wftnameid);
                        }

                        prev_aliasid = cellid_to_aliasid[cellid];
                    }

                    if ((gcell_flag_map[cellid] & EVP_DashAlias) != 0)
                        aliasid = prev_aliasid;
                    if ((gcell_flag_map[cellid] & EVP_DashPeriod) != 0)
                        wftrefidv = prev_wftrefid;

                    WFTRefID wftrefid(wftrefidv);
                    const char *wftname = wftrefid.GetWFTRefName();
                    EV_WFTNameId wftnameid(wftname, cpgid);
                    EVP_GCellID new_gcell(pin_id, aliasid, wftnameid);

                    int new_cellid = -1;
                    EV_Cpgid new_cpgid;
                    EVP_GCellType new_gcell_type = EVP_GCellType(EVP_NormalId, FALSE, FALSE);
                    new_gcell.GetData(new_cellid, new_cpgid, new_gcell_type);

                    // check to see if a new cellid was created if it was we may need to
                    // resize the lists that are indexed by cellid.
                    if (new_cellid > num_cells)
                    {
                        num_cells = new_cellid;

                        // resize the arrays that are index by cellid
                        CellIdToAliasId.PreSize(num_cells);
                        CellIdToWFTRefId.PreSize(num_cells);
                        CellIdToGCell.PreSize(num_cells);
                        GCellFlagMap.PreSize(num_cells);
                        CellIdToAlias.PreSize(num_cells);

                        cellid_to_aliasid = (char *)CellIdToAliasId.GetArray();
                        cellid_to_wftrefid =  CellIdToWFTRefId.GetArray();
                        cellid_to_gcell = CellIdToGCell.GetArray();
                        gcell_flag_map = (int8 *)GCellFlagMap.GetArray();
                        cellid_to_alias = (char *)CellIdToAlias.GetArray();

                        if (get_only_gcells == FALSE)
                        {
                            ColorMap.PreSize(num_cells + 1);
                            LevelMap.PreSize(num_cells + 1);
                            color_map = ColorMap.GetArray();
                            level_map = (int8 *)LevelMap.GetArray();
                        }
                    }

                    cellid_to_wftrefid[new_cellid] = wftrefidv;
                    cellid_to_aliasid[new_cellid] = aliasid;
                    cellid_to_gcell[new_cellid] = new_gcell.GetID();
                    cellid = new_cellid;
                }
                gcell_data[i2] = cellid_to_gcell[cellid];

                if ((pin_cycle_map[i2] & EVD_PinCycleDsp) != 0 && bkcolor_data != NULL)
                {
                    // set the correct color for the dsp alias based on flag
                    if ((pin_cycle_map[i2] & EVD_PinCycleDspSend) != 0)
                        bkcolor_data[i2] = EVD_PatSourceDSPSend;
                    else if ((pin_cycle_map[i2] & EVD_PinCycleRegSend) != 0)
                        bkcolor_data[i2] = EVD_PatSourceRegSend;
                }
            }
        }
       delete[] pin_data;
    }
    return (0);
}  


int8 *EVD_VectorData::
GetTotalCycleMap()
{
    int num_full_pins = FullPinList.LargestDefined()+1;
    if(num_full_pins > 1) {
	return PinCycleMap[num_full_pins].GetArray();
    }
    else {
	return NULL;
    }
}

//=================================================================================================
//=================================================================================================


//
// The EVD_SegVMap class is used as a container for the flattened vector data
// for a segment.  The key to this data is the VectorMap structure which contains
// the key pattern, vector, and period data for a set of cycles defined by a
// start/stop time.  This data is then used to retrieve the other data required to
// support the pattern debug tool.
//
EVD_SegVMap::
EVD_SegVMap() :
    m_patterndebug (NULL),
    m_patsetup (NULL),
    VectorData(NULL),
    DisplayPins (BASE_SHMINFO,-1, 1),
    MaxCycle (0),
    MaxTime (0),
    MinPeriod (-1),
    PinRefIdList (BASE_SHMINFO,-1, 1),
    TrigRefIdList (BASE_SHMINFO,-1, 1),
    StreamEngine (this)
{
}


EVD_SegVMap::
EVD_SegVMap(const UTLDigitalSlice& digSlice, EVO_PatSetup* patsetup, EVO_PatternDebug* patterndebug) :
    m_digSlice(digSlice),
    m_patterndebug (patterndebug),
    m_patsetup (patsetup),
    VectorData(NULL),
    DisplayPins (BASE_SHMINFO,-1, 1),
    MaxCycle(0),
    MaxTime(0),
    MinPeriod (-1),
    PinRefIdList (BASE_SHMINFO,-1, 1),
    TrigRefIdList (BASE_SHMINFO,-1, 1),
    StreamEngine (this)
{
  VectorData = new EVD_VectorData(m_digSlice, StreamEngine.GCellId, patsetup);
}

EVD_SegVMap::
EVD_SegVMap(const EVD_SegVMap &other) :
    m_patterndebug (other.m_patterndebug),
    m_patsetup (other.m_patsetup),
    //VectorData(other.VectorData),
    m_digSlice(other.m_digSlice),
    DisplayPins (other.DisplayPins),
    MaxCycle (other.MaxCycle),
    MaxTime (other.MaxTime),
    MinPeriod (other.MinPeriod),
    PinRefIdList (other.PinRefIdList),
    TrigRefIdList (other.TrigRefIdList),
    StreamEngine (other.StreamEngine)
{
    VectorData = new EVD_VectorData(*other.VectorData);  //spr:161388 - Klocwork (CL.SHALLOW.COPY)
    StreamEngine.SetParent (this);
}

EVD_SegVMap::
~EVD_SegVMap()
{
    if (VectorData) 
	{
		VectorData->Zap();
		delete VectorData;
	}
}

EVD_SegVMap& EVD_SegVMap::
operator = (const EVD_SegVMap &other)
{
    m_patterndebug = other.m_patterndebug;
    m_patsetup = other.m_patsetup;
    m_digSlice = other.m_digSlice;
    DisplayPins = other.DisplayPins;
    MaxCycle = other.MaxCycle;
    MaxTime = other.MaxTime;
    MinPeriod = other.MinPeriod;
    PinRefIdList = other.PinRefIdList;
    TrigRefIdList = other.TrigRefIdList;
    StreamEngine = other.StreamEngine;
    StreamEngine.SetParent (this);
    m_digSlice = other.m_digSlice;
    return *this;
}

//
// Clear the data of this class
//
void EVD_SegVMap::
Zap()
{
    if (VectorData != NULL) VectorData->Zap();
    StreamEngine.Zap();
    PinRefIdList.Zap();
    TrigRefIdList.Zap();
} 

// Get the pin list for the slice and copy it into the vector data struct
int EVD_SegVMap::
GeneratePinList ()
{		
    int status = EVPD_NoError;
    EVO_PatternDebug* pd = GetParent();
    EV_Pgid patPgid;
    if (pd != NULL) {
	EVO_TIPattern* firstPat = pd->GetFirstPat();
	if (firstPat != NULL) {
	    PatternLV* patlv = firstPat->GetGenericPatternLV(m_digSlice.GetDomainId());
	    if (patlv != NULL) {
		EV_HeaderId shid = patlv->GetDefaultHeaderId();
		EVO_SignalHeader* sh = shid.GetHeader();
		if (sh) patPgid = sh->GetSignalPins();
	    }
	}
    }
 
    EV_Pgid seg_pgid;
    // Get the pins from the active pattern setup.
        if (m_patsetup)
	    seg_pgid = m_patsetup->GetPinsForSlice(m_digSlice, patPgid);
				
    if (status == EVPD_NoError)
      status = (VectorData != NULL) ? VectorData->GeneratePinList(seg_pgid) : EVPD_ErrMissingPatternLV;

    return status;
}

//
// Load the display pin list.
int EVD_SegVMap::
LoadInitialDisplayPinList()
{
    int status = EVPD_NoError;

      int num_full_pins = VectorData->GetNumFullPins();
        int *full_pin_list = VectorData->GetFullPinList();
      status = SetDisplayPinList(num_full_pins, full_pin_list);
        return (status);
}

int EVD_SegVMap::
FindPgid (EV_Pgid pgid) const
{
  return (VectorData != NULL) ? VectorData->FindPgid(pgid) :-1;
}


//----------------------------------------------------------------------------
// Check for any segment lookup error conditions. These will prevent the 
// pattern debug object from being executed. Errors include indefinite
// loops, jsri usage, etc. This calls the GetStartStop method on the 
// segment lookup object to verify the pattern data.
//----------------------------------------------------------------------------
int  EVD_SegVMap::
CheckSegmentLookup()
{
  int status = EVPD_NoError;
  if (VectorData != NULL) {
    EVD_HW_PatternData* hwdata = (m_patterndebug != NULL) ? m_patterndebug->GetHWPatternData() : NULL;
    VectorData->SetHWPatternData(hwdata);
    status = VectorData->GetPatternData(0, 0);
  }
  else
    status = EVPD_ErrMissingThread;
  return status;
}
  
// 
// Retrieve the basic vector/cycle mapping data for all segments given
// a start/stop time.  The VectorMap data is retrieved and additional members are set
// in this class to facilitate access to the pattern data.  The PatternLV list is
// converted to represent the SVM variation of the pattern.
// A brief list of PatternLVs is generated which is used for pattern ids.
//
int EVD_SegVMap::
GetPatternData (int64 frame_start, int64 frame_end)
{
  int status = EVPD_NoError;
  Zap();
  if (VectorData != NULL) {
    EVD_HW_PatternData* hwdata = (m_patterndebug != NULL) ? m_patterndebug->GetHWPatternData() : NULL;
    VectorData->SetHWPatternData(hwdata);
    status = VectorData->GetPatternData(frame_start, frame_end);
  }
  else
    status = EVPD_ErrMissingThread;
  return status;
}

// load the basic vectormap data into the EVD_SegInfo storage arrays
int EVD_SegVMap::
LoadVectorMap (EVD_SegInfo *seg_info)
{
  return (VectorData != NULL) ? VectorData->LoadVectorMap(seg_info) : EVPD_ErrMissingThread;
}



// load the basic vectormap data into the EVD_SegInfo storage arrays
int EVD_SegVMap::
LoadWaveforms (EV_Pgid pgid, EVD_SegInfo *seg_info)
{
    int num_cycles = GetVectorMap().NumCycles;
    return StreamEngine.LoadWaveforms (pgid, seg_info, num_cycles);
}

//
// Load view window in SegmentInfo object
//
int EVD_SegVMap::
LoadViewWindow(EVD_SegInfo *seg_info, int64 frame_start, int64 frame_end)
{
    if (GetVectorMap().NumCycles == 0)
	return EVPD_ErrNoCycles;
    if (seg_info == NULL)
	return EVPD_ErrNoSegments;

    int index_start = -1;
    int index_end = -1;
    if (frame_start < MaxTime && frame_start >= 0) {
	index_start = FindTimeIndex(frame_start, 0);
	index_end = FindTimeIndex(frame_end, 1);
	if (index_end < index_start)
	    index_end = index_start;
    }
    return seg_info->SetViewWindow(index_start, index_end);
}

int EVD_SegVMap::
FindTimeIndex(int64 find_time, int end_flag)
{
    int num_cycles = GetVectorMap().NumCycles;
    int64* vmap_cycletime = GetVectorMap().GetCycleTimeArray();
    int64* vmap_perioddata = GetVectorMap().GetPeriodDataArray();

    int min_index = 0;
    int max_index = num_cycles;
    if (find_time >= vmap_cycletime[max_index - 1])
	return (max_index - 1);
    if (find_time <= vmap_cycletime[0])
	return min_index;

    while (1) {
	if (find_time < (vmap_cycletime[min_index] + vmap_perioddata[min_index]))
	    break;
	int check = (max_index + min_index)/2;
	if (find_time >= vmap_cycletime[check])
	    min_index = check;
	else
	    max_index = check;
    };

    if (end_flag && find_time == vmap_cycletime[min_index])
	min_index--;

    return min_index;
}

int EVD_SegVMap::
   GetCycleNumber(int64 cycle_time)
   {
       int num_cycles = 0;

        EV_VSegData Data;
	Data.Init();
	// convert time to double
	double cycle_double = EV_CURTP->Stage3()->TicksToTime(cycle_time);

	boolean ret = m_patsetup -> GetSegmentInfo (m_digSlice, cycle_double, Data);
	if (!ret && (Data.DataStatus & EVP_BadCpmPattern)) // non-deterministic CPM pattern;
	  return 0;

	num_cycles = Data.Count;

    return num_cycles;
}


int64 EVD_SegVMap::
GetCycleTime(int cycle_num)
{
    int64 cycle_time = -1;

        if (cycle_num > MaxCycle)
	    return MaxTime;

        EV_VSegData Data;
	Data.Init();

	boolean ret = m_patsetup -> GetSegmentInfo (m_digSlice, cycle_num, Data);
	if (!ret && (Data.DataStatus & EVP_BadCpmPattern)) // non-deterministic CPM pattern;
	    return -1;
	cycle_time = Data.StartTic;

    return cycle_time;
}

//
// Store label string data into the EVD_SegInfo storage
// Return 0 for successful and non-zero for error
//
int EVD_SegVMap::
LoadLabelData (EVD_SegInfo* seginfo, int* label_array)
{
    int status = 0;

    int num_cycles = GetVectorMap().NumCycles;

    if (!ValidMap() || seginfo->GetTotalNumCycles() != num_cycles)
        return 1;

    int* vmap_vectoroffset = GetVectorMap().GetVectorOffsetArray();
    PatternLV** vmap_patdata = GetVectorMap().GetPatDataArray();

    PatternLV* patlv;
    for (int ii = 0; ii < num_cycles; ii++) {
      patlv = vmap_patdata[ii];
	    
	if (patlv == NULL) continue;
	int num_labels = patlv->GetNumLabels(vmap_vectoroffset[ii]);
	if (num_labels > 0) {
	    const char* label = patlv->GetLabel(vmap_vectoroffset[ii], 0);
	    int label_id = seginfo->FindLabel(label);
	    if (label_id < 0)
		status = 1;
	    else
		label_array[ii] = label_id;
	}
    }
    return status;
}


//
// Load micro instruction string data into the EVD_SegInfo storage
// Return 0 for successful and non-zero for error
//
int EVD_SegVMap::
LoadMicroInstrData (EVD_SegInfo* seginfo, int* micro_array)
{
    int status = 0;

    int num_cycles = GetVectorMap().NumCycles;

    if (seginfo->GetTotalNumCycles() != num_cycles)
        return 1;

    int* vmap_vectoroffset = GetVectorMap().GetVectorOffsetArray();
    PatternLV** vmap_patdata = GetVectorMap().GetPatDataArray();

    PatternLV* patlv;
    for (int ii = 0; ii < num_cycles; ii++) {
        patlv = vmap_patdata[ii];
      
	if (patlv == NULL) continue;
	const char* micro = patlv->GetExceptionedMicroInst(vmap_vectoroffset[ii]);
	if (micro == NULL || micro[0] == '\0') continue;
	int micro_id = seginfo->FindMicroInst(micro);
	if (micro_id < 0)
	    status = 1;
	else
	    micro_array[ii] = micro_id;
    }
    return status;
}


int EVD_SegVMap::
GetNumTriggers()
{
    int numTrigRefs = TrigRefIdList.LargestDefined () +1;
    int numBriefPatLV = GetNumBriefPatLV();
    for (int idx = 0; idx < numBriefPatLV; idx++)
    {
        PatternLV* patLv = (PatternLV*) GetBriefPatLVList()[idx];
        if (patLv == NULL)
            continue;

        int numLocalTrigRefs = patLv->GetNumTriggerRefs();
        for (int localIndex = 0; localIndex < numLocalTrigRefs; localIndex++) 
        {
            int localTrigRefId = patLv->GetTriggerRefId(localIndex);
            int globalIndex;
            bool found = false;
            for (globalIndex  = 0; globalIndex < numTrigRefs; globalIndex++)
            {
                if (localTrigRefId == TrigRefIdList[globalIndex]) {
                    found = true;
                    break;
                }
             }
            if (!found)
                TrigRefIdList[numTrigRefs++] = localTrigRefId;            
        }
    }
    return numTrigRefs;
}


const char* EVD_SegVMap::
GetTriggerName(int trig_index)
{
    int num_triggers = GetNumTriggers ();
    if (trig_index < 0 || trig_index >= num_triggers || num_triggers == 0)
        return NULL;

    GlobalTriggerRefId trig_id(TrigRefIdList[trig_index]);
    if (trig_id.Valid())
       return trig_id.GetTriggerRefName();
    return NULL;
}


int EVD_SegVMap::
LoadTrigInstrData (EVD_SegInfo* seginfo, const char* trigger_name, int8* trig_array)
{
    int status = 0;

    int num_cycles = GetVectorMap().NumCycles;

    if (!ValidMap() || seginfo->GetTotalNumCycles() != num_cycles)
        return 1;

    int* vmap_vectoroffset = GetVectorMap().GetVectorOffsetArray();
    PatternLV** vmap_patdata = GetVectorMap().GetPatDataArray();

    PatternLV* patlv;
    for (int ii = 0; ii < num_cycles; ii++) {
        patlv = vmap_patdata[ii];

	if (patlv == NULL) continue;
	const char* trig = patlv->GetTriggerInst(vmap_vectoroffset[ii], TriggerRefId(trigger_name));
	if (trig == NULL) {
	        trig = "";
	}

	int trig_len = strlen(trig);
	int8 trig_val = 0;
	if (trig_len == 0)
	    trig_val = 1;
	else if (trig_len == 4 && trig[0] == 'T')
            trig_val = 2;
	else if (trig_len == 6 && trig[0] == 'R')
            trig_val = 3;
	else
	    status = 1;

	trig_array[ii] = trig_val;
    }
    return status;
}


int EVD_SegVMap::
GetNumPinRefs()
{
    int numPinRefs = PinRefIdList.LargestDefined () +1;
    int numBriefPatLV = GetNumBriefPatLV();
    for (int idx = 0; idx < numBriefPatLV; idx++)
    {
        PatternLV* patLv = (PatternLV*) GetBriefPatLVList()[idx];
        if (patLv == NULL)
            continue;

        int numLocalPinRefs = patLv->GetNumPinReferences();
        for (int localIndex = 0; localIndex < numLocalPinRefs; localIndex++) 
        {
            int localPinRefId = patLv->GetPinReferenceId(localIndex);
            int globalIndex;
            bool found = false;
            for (globalIndex  = 0; globalIndex < numPinRefs; globalIndex++)
            {
                if (localPinRefId == PinRefIdList[globalIndex]) {
                    found = true;
                    break;
                }
            }
            if (!found)
                PinRefIdList[numPinRefs++] = localPinRefId;            
        }
    }
    return numPinRefs;
}

const char* EVD_SegVMap::
GetPinRefName(int pinref_index)
{
    int num_pinrefs = GetNumPinRefs ();
    if (pinref_index < 0 || pinref_index >= num_pinrefs || num_pinrefs == 0)
        return NULL;

    PinReferenceId pinref_id(PinRefIdList[pinref_index]);
    if (pinref_id.Valid())
       return pinref_id.GetName();
    return NULL;
}

int EVD_SegVMap::
LoadPinReferenceInstrData (EVD_SegInfo* seginfo, const char* pinref_name, int8* pininstr_array)
{
    int status = 0;

    int num_cycles = GetVectorMap().NumCycles;

    if (!ValidMap() || seginfo->GetTotalNumCycles() != num_cycles)
        return 1;

    int* vmap_vectoroffset = GetVectorMap().GetVectorOffsetArray();
    PatternLV** vmap_patdata = GetVectorMap().GetPatDataArray();

    PinReferenceId pinref_id(pinref_name);
    if (!pinref_id.Valid())
	return 1;

    PatternLV* patlv;
    for (int ii = 0; ii < num_cycles; ii++) {
        patlv = vmap_patdata[ii];

	if (patlv == NULL)
	    continue;
	if (patlv->GetNumPinReferences() <= 0) // No references in this pattern
	    continue;

	const char* pininstr = patlv->GetPinReferenceInst (vmap_vectoroffset[ii], pinref_id);
	if (pininstr == NULL)
	    continue;

	int8 pin_val;
	switch (pininstr[0]) {
	  case 'S':
	      pin_val = 1;
	      break;
	  case 'N':
	      pin_val = 2;
	      break;
	  case 'H':
	      pin_val = 3;
	      break;
	  case 'I':
	      pin_val = 4;
	      break;
	  case 'B':
	      pin_val = 5;
	      break;
	  case 'E':
	      pin_val = 6;
	      break;
	  case 'A':
	      pin_val = 7;
	      break;
	  default:
	      pin_val = 0;
	      break;
	}

	pininstr_array[ii] = pin_val;
    }
    return status;
}

//
// Load waveform reference strings into the EVD_SegInfo storage.
// Return 0 for successful and non-zero for error
//
int EVD_SegVMap::
LoadWFRefData (EVD_SegInfo* seginfo, int* wfref_array)
{
    int status = 0;

    int num_cycles = GetVectorMap().NumCycles;

    if (!ValidMap() || seginfo->GetTotalNumCycles() != num_cycles)
        return 1;

    int* vmap_vectoroffset = GetVectorMap().GetVectorOffsetArray();
    PatternLV** vmap_patdata = GetVectorMap().GetPatDataArray();

    PatternLV* patlv;
    for (int ii = 0; ii < num_cycles; ii++) {
        patlv = vmap_patdata[ii];

	if (patlv == NULL) continue;
	const char* wfref = patlv->GetWaveformRef(vmap_vectoroffset[ii]);
	int wfref_id = seginfo->FindWFRef(wfref);
	if (wfref_id < 0)
	    status = 1;
	else
	    wfref_array[ii] = wfref_id;
    }
    return status;
}


// Load comment strings into the EVD_SegInfo storage
// Return 0 for successful and non-zero for error
//
int EVD_SegVMap::
LoadCommentData (EVD_SegInfo* seginfo, int* comment_array)
{
    int status = 0;

    int num_cycles = GetVectorMap().NumCycles;

    if (!ValidMap() || seginfo->GetTotalNumCycles() != num_cycles)
        return 1;

    int* vmap_vectoroffset = GetVectorMap().GetVectorOffsetArray();
    PatternLV** vmap_patdata = GetVectorMap().GetPatDataArray();

    PatternLV* patlv;
    for (int ii = 0; ii < num_cycles; ii++) {
        patlv = vmap_patdata[ii];

	if (patlv == NULL) continue;
	int num_comments = patlv->GetNumComments(vmap_vectoroffset[ii]);
	EV_VectorCommentType commentType = EV_COMMENT_FOR_DUMMY_VECTOR;
	const char *commentStr;
	for (int i2 = 0; i2 < num_comments; i2++) {
	    commentStr = patlv->GetComment(vmap_vectoroffset[ii], &commentType, i2);
	    if (commentType == EV_COMMENT_AT_VECTOR) {
		int comment_id = seginfo->FindComment(commentStr);
		if (comment_id < 0)
		    status = 1;
		else
		    comment_array[ii] = comment_id;
	    }
	}
    }
    return status;
}

//
// Retrieve the number of cycles of data retrieved in the VectorMap
//
int EVD_SegVMap::
GetNumCycles ()
{
    return GetVectorMap().NumCycles;
}



//
// Load pin data into the EVD_SegInfo storage
//
int EVD_SegVMap::
LoadPinData (EV_Pgid pin_id, char* alias_data, int* color_data, int* bkcolor_data,
	     int8* edit_flags, int8* level_data)
{

  return (VectorData !=NULL) ? VectorData->LoadPinData(pin_id, alias_data, color_data, bkcolor_data, edit_flags, level_data) :1;
}



//
// Retrieve the maximum number of cycles and total time. This data is only
// retrieved again if there is no value;
//
int EVD_SegVMap::
GetSegBounds (int32 &max_cycle, int64 &max_time, int force_reload)
{
    int status = EVPD_NoError;
    if (MaxCycle == 0 || force_reload) {
	MaxCycle = 0;

	    return GetMsdiSegBounds(max_cycle, max_time);
    }
    max_cycle = MaxCycle;
    max_time = MaxTime;
    return status;
}


int EVD_SegVMap::
GetMsdiSegBounds (int32 &max_cycle, int64 &max_time)
{
    int status = EVPD_NoError;
    if (MaxCycle == 0) {
	EV_VSegData Data;
	Data.Init();
	double reftime = 100.0; // pick a large time to get to end of thread
	boolean ret = m_patsetup -> GetSegmentInfo (m_digSlice, reftime, Data);
	if (!ret && (Data.DataStatus & EVP_SegFatalError)) {  // allow EVP_BeyondEndOfData
            status = GetLookupStatus(Data.DataStatus);
	    m_patsetup->GetSegmentErrorData(m_digSlice, ErrData);
	    Data.Init();
	}
	MaxCycle = Data.Count;
	MaxTime = Data.StartTic + Data.PeriodTic;
    }
    max_cycle = MaxCycle;
    max_time = MaxTime;
    return status;
}

//
// Retrieve the minimum period for the segment. Return -1 for error.
// This data is only retrieved again if there is no value.
//
int64 EVD_SegVMap::
GetMinPeriod ()
{

    if (MinPeriod < 0) {
	    return GetMsdiMinPeriod();
    }

    return MinPeriod;
}

int64 EVD_SegVMap::
GetMsdiMinPeriod ()
{
    if (MinPeriod < 0) {
	//if (IsDatalogMode())
	//    return GetMSDMinPeriod ();
	int64 min_per;
	int64 max_per;
        int ret = m_patsetup -> GetSegmentPeriodInfo (m_digSlice, min_per, max_per);
	if (ret == 0)
	    MinPeriod = min_per;
    }
    return MinPeriod;
}


//
// Update the micro instruction data for the specified vector.
//
int EVD_SegVMap::
UpdateMicroInstrData (int pat_id, int offset, const char* micro)
{
    int ret = -1;
    if (!ValidMap() || pat_id < 0)
	return ret;

        if (pat_id >=  GetNumBriefPatLV())
	    return ret;
        PatternLV* patlv = (PatternLV*) GetBriefPatLVList()[pat_id];
	int data_ratio1_offset = offset/m_digSlice.GetDataRatio();	
	ret = patlv->SetMicroInst (data_ratio1_offset, micro);
	if (m_patterndebug) {
	    char buff[] = "Need to reexecute to display valid data after edit.";
	    int16 mnum = m_patterndebug->PutMessageStr(buff);
	    m_patterndebug->Notify(-1, EVD_StatusMessage, 0, mnum);
    }
    return ret;
}

//
// Update the trigger instruction data for the specified vector.
//
int EVD_SegVMap::
UpdateTrigInstrData (int pat_id, int offset, const char* trigger_name, const char* trig_data)
{
    int ret = -1;
    if (!ValidMap() || pat_id < 0)
	return ret;

        if (pat_id >=  GetNumBriefPatLV())
	    return ret;
	PatternLV* patlv = (PatternLV*) GetBriefPatLVList()[pat_id];
	int data_ratio1_offset = offset/m_digSlice.GetDataRatio();
	patlv->InitReferenceParse(data_ratio1_offset);
	ret = patlv->SetTriggerInst (data_ratio1_offset, TriggerRefId(trigger_name), trig_data);
	patlv->ReferenceParseComplete(data_ratio1_offset);

    return ret;
}

//
// Update the trigger instruction data for the specified vector.
//
int EVD_SegVMap::
UpdatePinReferenceInstrData (int pat_id, int offset, const char* pinref_name, const char* pininstr_data)
{
    int ret = -1;
    if (!ValidMap() || pat_id < 0)
	return ret;

        if (pat_id >=  GetNumBriefPatLV())
	    return ret;
	PatternLV* patlv = (PatternLV*) GetBriefPatLVList()[pat_id];
	int data_ratio1_offset = offset/m_digSlice.GetDataRatio();
	patlv->InitReferenceParse(data_ratio1_offset);

	int pinref_id = PinReferenceId::GetId(pinref_name);
	if (pinref_id < 0)
	    return -1;

	int num_pinrefs = patlv->GetNumPinReferences();
	boolean found = FALSE;
	int pinref_index;
	for (pinref_index = 0; pinref_index < num_pinrefs; pinref_index++) {
	    if (patlv->GetPinReferenceId(pinref_index) == pinref_id) {
		found = TRUE;
		break;
	    }
	}
	if (!found)
	    return -1;

	ret = patlv->SetPinReferenceInst (data_ratio1_offset, pinref_index,
                                        ( pininstr_data ? pininstr_data : "" ));
	patlv->ReferenceParseComplete(data_ratio1_offset);

    return ret;
}

//
// Update the comment data for the specified vector.
//
int EVD_SegVMap::
UpdateCommentData (int pat_id, int offset, const char* comment)
{
    int ret = -1;
    if (!ValidMap() || pat_id < 0)
	return ret;

        if (pat_id >=  GetNumBriefPatLV())
	    return ret;
	PatternLV* patlv = (PatternLV*) GetBriefPatLVList()[pat_id];
	int data_ratio1_offset = offset/m_digSlice.GetDataRatio();
	if ((comment != NULL) && (comment[0] != '\0'))
	    ret = patlv->SetComment (data_ratio1_offset, comment);
	else
	    ret = patlv->RemoveComment (offset, 0);

    return ret;
}

//
// Update the label data for the specified vector.
//
int EVD_SegVMap::
UpdateLabelData (int pat_id, int offset, const char* label, const char* old_label)
{
    int ret = -1;
    if (!ValidMap() || pat_id < 0)
	return ret;

        if (pat_id >=  GetNumBriefPatLV())
	    return ret; 
	PatternLV* patlv = (PatternLV*) GetBriefPatLVList()[pat_id];
	ret = 0;
	int data_ratio1_offset = offset/m_digSlice.GetDataRatio();
	if ((label != NULL) && (label[0] != '\0'))
	    ret = patlv->AddLabel (data_ratio1_offset, label);
	else if ((old_label != NULL) && (old_label[0] != '\0'))
	    ret = patlv->RemoveLabel (old_label);

    return ret;
}

//
// Update the waveform reference data for the specified vector.
//
int EVD_SegVMap::
UpdateWFRefData (int pat_id, int offset, const char* wfref)
{
    int ret = -1;
    if (!ValidMap() || pat_id < 0)
	return ret;

        if (pat_id >=  GetNumBriefPatLV())
	    return ret;
	char src_vec[MAX_VECTOR_STR_SIZE];
	int src_index = 0;
	char* src_header = NULL;
	char* src_wave = NULL;
	PatternLV* patlv = (PatternLV*)GetBriefPatLVList()[pat_id];

	int status = patlv->GetVectorData(offset, (char*)&src_vec, sizeof(src_vec),
			    (const char**)&src_wave, (const char**)&src_header);
	ret = patlv->ChangeWaveformRef (offset, (const char*) src_vec, (const char*) wfref, TRUE);

	if (m_patterndebug) {
	    char buff[] = "Need to reexecute to display valid data after edit.";
	    int16 mnum = m_patterndebug->PutMessageStr(buff);
	    m_patterndebug->Notify(-1, EVD_StatusMessage, 0, mnum);
	}

    return ret;
}

//
// Update the the alias character for a pin for the specified vector.
//
int EVD_SegVMap::
UpdatePinData (int pat_id, int offset, int scan_offset, EV_Pgid pin_id, int alias, int cycle)
{
    int ret = -1;
    if (!ValidMap() || pat_id < 0)
	return ret;

    if (pat_id >=  GetNumBriefPatLV())
	return ret;
    PatternLV* patlv = (PatternLV*)GetBriefPatLVList()[pat_id];
    if (patlv == NULL) return ret;

    int src_index = 0;
    char* src_wave = NULL;
    int dum = 0;

    // must open a non-removable workspace for reading/writing
    if (patlv->OpenSession(EV_WS_RANDOM))
	return EVPD_ErrNoWorkspace;

    EV_HeaderId  header_id = patlv->GetSignalHeaderId(offset);
    EVO_SignalHeader* sh = header_id.GetHeader (header_id);
    if (sh == NULL) return -1;

    // This method uses the GetVectorData, GetDataForPin and ChangeVectorData methods which all use
    // the SignalHeader object to parse the vector string. When the vector contains buses these methods
    // need to treat the data as aliases instead of hex characters. To do this the SignalHeader object
    // is temporarily modified to set the bus radix to 1. When the GetVectorData, GetDataForPin and
    // ChangeVectorData methods are done the radix is restored in the SignalHeader.
    sh->ForceBusRadixTo1();

    int maxVector = sh->GetMaxVectorSize();
    string src_vec (maxVector, '\0');

    // Return the string representing the vector, the string will contain no spaces between the
    // pin/bus data and the buses will be returned in terms of aliases.
    int status = patlv->GetVectorData(offset, const_cast<char*>(src_vec.c_str()), maxVector,
				      (const char**)&src_wave, header_id, NULL, FALSE, FALSE, true);

    if (sh->ContainsScanPins()) {
	int max_chain = sh->GetMaxScanChainLength();
	EV_Pgid sh_pgid = sh->GetSignalPins();
	int num_pins;
	EV_Pgid* pin_list = (EV_Pgid*)sh_pgid.GetPinList(num_pins);
	int pin_index;
	for (pin_index = 0; pin_index < num_pins; pin_index++) {
	    if (pin_list[pin_index] == pin_id)
		break;
	}
	if (pin_index >= num_pins)
	    return -1;
	src_index = pin_index*(max_chain+1) + scan_offset;
    }
    else {
	int dataRatio = m_digSlice.GetDataRatio();
	int targetDataRatioIndex = (cycle-1) % dataRatio;
	// find the index in the vector string that represents the specified pin_id.  This is 
	// used so we can modify the data for that pin.
	const char* src_data = patlv->GetDataForPin(pin_id, src_vec.c_str(), src_index, header_id, targetDataRatioIndex);
    }
    if ((src_index >= 0) && (src_index < MAX_VECTOR_STR_SIZE)) {
	// change the alias in the vector string.
	src_vec[src_index] = (char)alias;
    }

    // update the pattern workspace with the changed alias.
    ret = patlv->ChangeVectorData (offset, src_vec.c_str(), dum);

    // restore the Radix for all SignalHeader bus records.
    sh->RestoreBusRadix();

    return ret;
}
/* ***************************************************************************** */

//
// Retrieve the total number of pins defined for this segment.
//
int EVD_SegVMap::
GetNumPins ()
{
  return VectorData->GetNumFullPins();
}

//
// Retrieve the list of pgids defined for this segment.
//
const EV_Pgid* EVD_SegVMap::
GetPinList (int &num_pins)
{
    num_pins = GetNumPins();
    return (const EV_Pgid*) VectorData->GetFullPinList();
}

//
// Retrieve the list of display pgids defined for this segment.
//
const EV_Pgid* EVD_SegVMap::
GetDisplayPinList (int &num_pins)
{
    num_pins = DisplayPins.LargestDefined() + 1;
    return (const EV_Pgid*)DisplayPins.GetArray();
}

//
// Set the list of display pgids defined for this segment.
//
int EVD_SegVMap::
SetDisplayPinList (int num_pins, int* pin_data)
{
    DisplayPins.Zap();
    DisplayPins.PreSize(num_pins);
    int* display_pins = DisplayPins.GetArray();
    for (int ii = 0; ii < num_pins; ii++)
	display_pins[ii] = pin_data[ii];
    return EVPD_NoError;
}

void EVD_SegVMap::
Config (const EVD_SetupDef &setup, int pin_column)
{
    StreamEngine.Config (setup, pin_column);
}

void EVD_SegVMap::
LoadHWWaveformData (EVD_HWWaveformData &wfdata, int seg_index)
{
    StreamEngine.LoadHWWaveformData (wfdata, seg_index);
}

EVD_SimTimingStatus EVD_SegVMap::
LoadSimTimingData (EVD_SimTimingInfo &sim_timing_data, EVD_SegInfo* seg_info, int num_cycles)
{
    return StreamEngine.LoadSimTimingData (sim_timing_data, seg_info, num_cycles);
}

const char* EVD_SegVMap::
GetSupplementalErrorString(evpd_error error_flag)
{
    const char* error_string;
    //    if (ErrData.Pid == 0)
    //	return NULL;

    switch( error_flag )
      {
	case EVPD_ErrMissingLookup : 
	case EVPD_ErrCpmDpmLookupProblem :
	case EVPD_ErrCpmBadExternalJump :
	case EVPD_ErrCpmStackFull :
	case EVPD_ErrCpmIndirectJump :
	case EVPD_ErrCpmConditionalJump :
	case EVPD_ErrUserReset :
	case EVPD_ErrInfiniteJump :
	case EVPD_ErrInfiniteCondJump :
	    error_string = ev_GetSegmentLookupErrorString (ErrData);
	    break;
	default:
	  return NULL;
      }
    return error_string;
}

// get a tester channel number that works with hS cards
int EVD_SegVMap::
GetTCNum (EV_Pgid pgid, int site)
{
    int tch = -1;
    if (pgid.IsPin())
	tch = EV_CURTP->GetPinLog(pgid, site);
    return tch;
}

//
// static methods on EVD_BaseStream to convert ticks to time and time to ticks
//

double EVD_BaseStream::
TicksToTime(int64 val)
{
    return EV_CURTP->Stage3()->TicksToTime(val);
}

/* ***************************************************************************** */

double EVD_FailData::
GetTime(int failn) const
{
    return EV_CURTP->Stage3()->TicksToTime(GetCycle(failn));
}

const int *EVD_FailData::
GetPinUsedFlags() const
{
    EVD_FailData *Ptr = (EVD_FailData *)this;
    Ptr -> FailingPins[0].PreSize(MAX_PINS/32);
    return (const int *)FailingPins[0].GetArray();
}

boolean EVD_FailData::
AddPin(int pin)
{
    if (FailingPins.GetSize() < 2) {
        FailingPins[1].PreSize(0);
        FailingPins[0].PreSize(MAX_PINS/32);
    }
    if (FailingPins[0][pin >> 5] & (1 << (pin & 0x1F)))
        return TRUE;
    FailingPins[0][pin >> 5] |= (1 << (pin & 0x1F));
    FailingPins[1][0]++;
    FailingPins[1][FailingPins[1][0]] = pin;
    return FALSE;
}

static int32 EVD_PinOrderCache[MAX_PINS];

extern "C"
{
static int EVD_FailPinSort (const void *from, const void *to)
{
    EVD_PinFailInfo *f1 = (EVD_PinFailInfo *)from;
    EVD_PinFailInfo *t1 = (EVD_PinFailInfo *)to;
    int fn = EVD_PinOrderCache[f1->Bits.Pin];
    int tn = EVD_PinOrderCache[t1->Bits.Pin];
    if ((fn >= 0) && (tn >= 0))
	return fn - tn;
    if (fn >= 0)
	return -1;
    if (tn >= 0)
	return 1;
    return 0;
}
}

void EVD_FailData::
Sort(const EVD_SetupDef &setup) const
{
    int numrecs = FailingPins.LargestDefined()+1;
    if ((NumFails > 0) && (numrecs > 1)) {
	EVD_FailData *Ptr = (EVD_FailData *)this;
    	memset(EVD_PinOrderCache, char(-1), sizeof(EVD_PinOrderCache));
	int ii = 0;
	int num_cols = setup.NumColumns(FALSE);
	const EVD_SetupColumn_t *Cols = setup.GetColumns(FALSE);
	int cnt = 0;
	for (int col = 0; col < num_cols; col++) {
	    if ((Cols[col].Type == EVD_ShowPins) && (Cols[col].PinDef != NULL)) {
		const EVD_SetupPinDef *PD = Cols[col].PinDef;
		int num_pins = PD->NumPins(FALSE);
		const EVD_SetupPinrec_t *pins = PD->GetPins(FALSE);
		for (ii = 0; ii < num_pins; ii++)
		    if (EVD_PinOrderCache[pins[ii].Pgid] < 0)
			EVD_PinOrderCache[pins[ii].Pgid] = cnt++;
	    }
	}
	for (ii = 2; ii < numrecs; ii++) {
	    EVD_PinFailInfo *arr = (EVD_PinFailInfo *)Ptr->FailingPins[ii].GetArray();
	    if (arr != NULL)
		qsort(&arr[1], arr[0].Word, sizeof(EVD_PinFailInfo), EVD_FailPinSort);
	}
    }
}

/* ***************************************************************************** */

EVD_HW_VectorData::
EVD_HW_VectorData():
    BaseSharedObject(),
    Offset(0),
    CellIds (BASE_SHARED_SHMINFO, -1, 16, 16),
    WFTRefId(-1),
    Period(0.0),
    PatternName()
{
}

EVD_HW_VectorData::
~EVD_HW_VectorData()
{
    if (PatternName.dref())
	PatternName.free();
    
}

void EVD_HW_VectorData::
Zap()
{
    Offset = 0;
    WFTRefId = -1;
    Period = 0;
    CellIds.Zap(); // reset to default value - does not delete memory
    if (PatternName.dref())
	PatternName.free();
    PatternName.SetNull();
}


void EVD_HW_VectorData::
DebugDump(FILE* file, int indent) const
{
  fprintf(file, "%s%10s %3d", EV_NS(Indent(indent)), PatternName.dref() ? (char*) PatternName.dref() : "", Offset);
    int largest_pin = GetLargestPin();
    for (int idx = 0; idx <= largest_pin; idx++) {
      fprintf(file, "%d ", GetPinData(idx));
    }
    fprintf(file, "WFTRefId %2d(%4sS)\n",  WFTRefId, feng(Period,2));
}

/* ***************************************************************************** */

EVD_HW_PatternData::
EVD_HW_PatternData():
    BaseSharedObject(),
    VectorData(BASE_SHARED_SHMINFO, 64, 64),
    StartTic(BASE_SHARED_SHMINFO, 0, 64, 64),
    StartCount(-1)
{
}

EVD_HW_PatternData::
~EVD_HW_PatternData()
{
    int num_cycles = NumCycles();
    int idx = 0;
    for (idx = 0; idx < num_cycles; idx++) {
      EVD_HW_VectorData* vec_data = GetVectorData(idx);
      if (vec_data)
	delete vec_data;
    }
    VectorData.Zap();
    StartTic.Zap();
}

void EVD_HW_PatternData::
Zap()
{
    int num_cycles = NumCycles();
    int idx = 0;
    for (idx = 0; idx < num_cycles; idx++) {
      EVD_HW_VectorData* vec_data = GetVectorData(idx);
      if (vec_data)
	vec_data->Zap();
    }
    VectorData.Zap();
    StartTic.Zap();
    StartCount = -1;
    // Do not zap the OrigVectorData !!
}



EVD_HW_VectorData* EVD_HW_PatternData::
GetVectorData(int cycle)
{
    if (cycle >= 0) {
	if (VectorData[cycle].IsNull()) {
	    // allocate a vector data object.
	    VectorData[cycle] = new (BASE_SHMINFO) EVD_HW_VectorData;
	}
	return VectorData[cycle].dref();
    }
    else
	return NULL;
}

EVD_HW_VectorData* EVD_HW_PatternData::
GetVectorData(int cycle) const
{
    if (cycle >= 0) {
	if (!VectorData[cycle].IsNull()) 
	    return VectorData[cycle].dref();
    }
    return NULL;
}

int EVD_HW_PatternData::
GetVectorWFTRefId(int cycle) const
{
    int wftrefid = 0;
    if (cycle < NumCycles()) {
	EVD_HW_VectorData* vec_data = GetVectorData(cycle);
	if (vec_data != NULL) {
	    wftrefid = vec_data->GetWFTRefId();
	}
    }
    return wftrefid;
}



#if defined (PHASE_EXEC_LIB)
/* ************************************************************
   The following interfaces 
   1. SetVectorData(int cycle, const char *pat_name, int offset,
   		    int wftrefid, float period);
   2. SetPinData(int cycle, int cellid)
   3. GetStartTic(int cycle) const
   
   are used by the driver to fill data and here the arg 'cycle'
   has different meaning than that of other interfaces. In this
   context, 'cycle' refers to the test count whereas everywhere
   else, it is an index into the VectorData array.
   ************************************************************ */

// Interface used by the driver

#endif
/* **************************************************************************************** */


boolean EVD_HW_PatternData::
GetPinData(int tch, int cycle, int& cellid) const
{
    boolean rval = FALSE;
    if (cycle >= 0 && cycle < NumCycles()) {
	EVD_HW_VectorData* vec_data = GetVectorData(cycle);
	if (vec_data != NULL) {
	    cellid = vec_data->GetPinData(tch);
	    rval = TRUE;
	}
    }
    return rval;
}


void EVD_HW_PatternData::
DebugDump(FILE* file, int indent) const
{
    int idx = 0;
    int num_cycles = NumCycles();
    fprintf(file, "\n%sDebugDump of EVD_HW_PatternData:", EV_NS(Indent(indent)));
    indent++;
    fprintf(file, "\n%sStartCount: %d", EV_NS(Indent(indent)), StartCount);
    fprintf(file, "\n%sVectorData: (%d cycles)", EV_NS(Indent(indent)), num_cycles);
    for (idx = 0; idx < num_cycles; idx++) {
	fprintf(file, "\nRVec: %d STic: %" __PRI64_PREFIX "d", idx, StartTic[idx]);//32_to_64_porting
	EVD_HW_VectorData* vec_data = GetVectorData(idx);
	if (vec_data)
	    vec_data->DebugDump(file,indent);
    }
}


#if defined (PHASE_EXEC_LIB)



#endif
