////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2004
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Jim Panopulos (panop)
// Module:      EVO_Msd.cxx
// Created:     11 29, 2004
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              11/29/04       Initial implementation by panop
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <EVO_Msd.hxx>
#include <TestProg_TRIL.hxx>

#if defined (PHASE_EXEC_LIB)
#include <RunTimeData.hxx>

#endif  // defined PHASE_EXEC_LIB

// CONSTANT DECLARATION ********************************************************

// CLASS DECLARATION ***********************************************************

EVO_MSD::
EVO_MSD ()
   : EV_DigitalBase (EV_MSD_OBJ),
     ObjStatus (EVM_AllDirty),
     VSegmentId (EVr_PT_INVALID_VSEGID),
     MasterCellList (),
     TimingSSId (EV_MSD_SS_ID_INVALID),
     LowSpeedModeSSId(EV_MSD_SS_ID_INVALID),
     StartMarkerWS(MSD_MAX_WSET_COUNT),
     EndMarkerWS(0),
     StartPeriodWS(MSD_MAX_TSET_COUNT),
     EndPeriodWS(0),
     NumSyncBusChannels(0),
     MsdClocksInitialized(FALSE)
{
    CreateLocalExprs ();
    Pgid.Allocate();
} // EVO_MSD::EVO_MSD */

//------------------------------------------------------------------------------

EVO_MSD::
EVO_MSD (const char* name)
   : EV_DigitalBase (name, EV_MSD_OBJ),
     ObjStatus (EVM_AllDirty),
     VSegmentId (EVr_PT_INVALID_VSEGID),
     MasterCellList (),
     TimingSSId (EV_MSD_SS_ID_INVALID),
     LowSpeedModeSSId(EV_MSD_SS_ID_INVALID),
     StartMarkerWS(MSD_MAX_WSET_COUNT),
     EndMarkerWS(0),
     StartPeriodWS(MSD_MAX_TSET_COUNT),
     EndPeriodWS(0),
     NumSyncBusChannels(0),
     MsdClocksInitialized(FALSE)
{
    CreateLocalExprs ();
    Pgid.Allocate();
} // EVO_MSD::EVO_MSD */

//------------------------------------------------------------------------------

EVO_MSD::
EVO_MSD (const EVO_MSD &other)
   : EV_DigitalBase (other),
     ObjStatus (EVM_AllDirty),
     VSegmentId(other.VSegmentId),
     MasterCellList (),
     TimingSSId (EV_MSD_SS_ID_INVALID),
     LowSpeedModeSSId(EV_MSD_SS_ID_INVALID),
     StartMarkerWS(MSD_MAX_WSET_COUNT),
     EndMarkerWS(0),
     StartPeriodWS(MSD_MAX_TSET_COUNT),
     EndPeriodWS(0),
     NumSyncBusChannels(0),
     MsdClocksInitialized(FALSE)
{
    CreateLocalExprs ();
    Pgid.Allocate();
} // EVO_MSD::EVO_MSD */

//------------------------------------------------------------------------------

EVO_MSD::
~EVO_MSD ()
{
  ClearStoredStates();
  ev_PG_Deallocate (Pgid);
} // EVO_MSD::~EVO_MSD */

//------------------------------------------------------------------------------

void EVO_MSD::
NoFunction ()
{
} // EVO_MSD::NoFunction */

//------------------------------------------------------------------------------

#if defined(PHASE_EXEC_LIB) || defined(PHASE_TM) || defined(PHASE_EXEC_TOOLS)

void EVO_MSD::
Enter__vtl (ev_digital_base_change_enum ChangeBits)
{
  // Restore the saved digital states on context change
  // If saving of digital context was disabled by the test program
  // assume it was changed and restore.
  if((ChangeBits & EVDB_ContextChange) || SavingDigitalStatesDisabled())
    {
      RestoreDigitalStates();
      SwitchMsdShadow();

	  // Clear the resource usage from the current context object
	  ClearResourceUsage();
    }
} // EVO_MSD::Enter__vtl */

//------------------------------------------------------------------------------

void EVO_MSD::
Exit__vtl (ev_digital_base_change_enum ChangeBits)
{    
  if (ChangeBits & EVDB_SaveContext)
    {
      // Save digital states if a change was reported by the drivers since the 
      // last save/restore. This also deallocates any existing stored states
      // if the states have changed (according to the context object).
      SaveDigitalStates();
    }

} // EVO_MSD::Exit__vtl */

#endif	// of #if defined(PHASE_EXEC_LIB) || defined(PHASE_TM) || defined(PHASE_EXEC_TOOLS)

//------------------------------------------------------------------------------

EVO_MSD *EVO_MSD::
GetMSD__vtl ()
{
    return this;
} // EVO_MSD::GetMSD__vtl */

/* ***************************************************************************** */
// PURPOSE: If obj is being removed/overlay, need to modify the member data

void EVO_MSD::
SetAncChange__vtl(BaseStatusObj*    obj,
		  const EVO_Status& status,
		  EVO_StatusData*   data)
{
    if ((status.IsChangeBitSet (EVO_Status::DeletedSubObj)) ||
       (status.IsChangeBitSet (EVO_Status::ChangedSubObj)))
	{
	    // When doing a destruct (not overlay), obj is the
	    // object being deleted.  However, for overlay, obj
	    // is a_NullSymbol replacing old object.
	    const BaseSymbol* oldobj = (const BaseSymbol*)obj;
	    //const BaseSymbol* newobj = NULL;
	    if (data && (data->GetType() == EVO_StatusData::SubObjChange))
		{
		    EVO_SubObjChangeData* new_data = (EVO_SubObjChangeData*)data;
		    oldobj = new_data->GetOldSymbol();
		    //newobj = new_data->GetNewSymbol();
		}

	    boolean found = FALSE;
	    ev_type atype = (oldobj ? oldobj->GetType() : EV_NOTHING);
	    if( atype == EV_NULL_SYMBOL )
		atype = ((EVO_NullSymbol* )oldobj)->GetOldType();
	    // Here, implement your member data changes

	} // if overlay or remove
} // EVO_MSD::SetAncChange__vtl */

//------------------------------------------------------------------------------

void EVO_MSD::
DebugDump__vtl ( FILE*        fout,
			      unsigned int indent,
			      const char*  ) const
{
    EV_DigitalBase::DebugDump__vtl (fout, indent);
    fprintf (fout, "%sEVO_MSD::DebugDump__vtl()\n", EV_NS(Indent (indent)));
    fprintf (fout, "%sPgid = %d, VSegmentId = %d\n", EV_NS(Indent (indent+1)), (int)Pgid, VSegmentId);

    fprintf (fout, "%sExit EVO_MSD::DebugDump__vtl()\n", EV_NS(Indent (indent)));
    
} // EVO_MSD::DebugDump__vtl */

//------------------------------------------------------------------------------

void EVO_MSD::
SetStatus (evS_msd_status_t stat)
{
    ObjStatus = (evS_msd_status_t) (ObjStatus | stat);
}

//------------------------------------------------------------------------------

void EVO_MSD::
RegisterVSegmentId ()
{
    if (VSegmentId != EVr_PT_SINGLE_SEGMENT_VSEGID) {
	SetStatus (EVM_SegmentOutofDate);	// Mark the segment dirty flag for its re-evaluation
	VSegmentId = EVr_PT_SINGLE_SEGMENT_VSEGID;
    }
}