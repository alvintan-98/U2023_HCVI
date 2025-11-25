////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2004
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Jim Panopulos (panop)
// Module:      EVO_Msd.hxx
// Created:     11 29, 2004
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              11/29/04       Initial implementation by panop
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/src/4gl/class/MSD/EVO_Msd.cxx
//
////////////////////////////////////////////////////////////////////////////////

#if !defined(EVO_MSD_HXX)
#define EVO_MSD_HXX


#include <EV_DigitalBase.hxx>
#include <Pgid.hxx>
#include <StoredState.hxx>
#include <EVm_Context.hxx>

#if !defined(MSD_MAX_TSET_COUNT)
#define MSD_MAX_TSET_COUNT 64
#endif
#if !defined(MSD_MAX_WSET_COUNT)
#define MSD_MAX_WSET_COUNT 128
#endif
#ifndef MASTER_CELL_LIST_HXX
#include <MasterCellList.hxx>
#endif

// CONSTANT DECLARATION ********************************************************

enum evS_msd_status_t {
    EVM_Virgin = 		0x0,
    EVM_SegmentOutofDate = 	0x1,

    EVM_AllDirty = 		(EVM_SegmentOutofDate)
};


// CLASS DECLARATION ***********************************************************

class EVO_MSD : public EV_DigitalBase
{
public:
    EVO_MSD ();
    EVO_MSD (const char* name);
    EVO_MSD (const EVO_MSD &other);
    ~EVO_MSD (void);


    void RegisterVSegmentId ();		// used to set VSegmentId for this object.
    int GetMSDId () const;	       	// returns DigitalId for this object.
    EV_Mcl &GetMcl () const { return ((EVO_MSD *) this) -> MasterCellList; };

    //#if defined(PHASE_EXEC_LIB) || defined(PHASE_TM) || defined(PHASE_EXEC_TOOLS)
#if defined(PHASE_EXEC_LIB)
    boolean Execute ();
#endif
    int GetNumSegments () const;                 /* returns NumSegments */
    
    // Digital Object Segement Stuff
    void SetupSegmentConfig ();			/* configs the board and vsegids, and conveys it to the TPA */

protected:
    virtual void NoFunction ();  // So EV_DigitalBase remains abstract
#if defined(PHASE_EXEC_LIB) || defined(PHASE_TM) || defined(PHASE_EXEC_TOOLS)
    virtual void Enter__vtl (ev_digital_base_change_enum ChangeBits);
    virtual void Exit__vtl (ev_digital_base_change_enum ChangeBits);
#endif
    virtual EVO_MSD *GetMSD__vtl ();
    virtual boolean ParseAndLoad__vtl( void );
    virtual boolean SetDigitalContext__vtl (); 			/* Sets Segment Context in the TPA. */
    virtual void    SetAncChange__vtl( BaseStatusObj*    obj,
				       const EVO_Status& status,
				       EVO_StatusData*   data );
    virtual void    DebugDump__vtl( FILE*        fout     = stderr,
				    unsigned int indent   = 0,
				    const char*  selector = NULL ) const;

    // Digital Object Status Stuff
    void SetStatus (evS_msd_status_t stat);

#if defined(PHASE_EXEC_LIB)
    virtual boolean Execute__vtl ();
#endif
    
private:
    EV_Pgid 		Pgid;
    evS_msd_status_t 	ObjStatus;
    int 		VSegmentId;			/* The VSegmentId of this object */
    EV_Mcl		MasterCellList;

    ev_MSD_SSId TimingSSId;
    ev_MSD_SSId LowSpeedModeSSId;
        
    int32 StartMarkerWS;
    int32 EndMarkerWS;
    int32 StartPeriodWS;
    int32 EndPeriodWS;
    int32 SyncBusChannels[MAX_SYNC_BUS_RESOURCES];
    int32 NumSyncBusChannels;              

	friend class EVm_Context; // needs to call SaveDigitalStates when context becomes disabled
    void SaveDigitalStates();                   // Saves/Restores the digital state in the
    void RestoreDigitalStates();                // current context.
    void ClearStoredStates();                   // Frees all stored states allocated in MSD Object 
    
    boolean SavingDigitalStatesDisabled();	// Returns true if user disabled saving of digital
    						// hardware state after MSD node exits
    
    void ClearResourceUsage();                  // Clears the MSD Context resource container
    void SwitchMsdShadow();

    boolean MsdClocksInitialized;

    // To Remove Warning: EVO_MSD::SetStatus hides the 
    //function BaseSymbol::SetStatus(const EVO_SymStatus&).
    void SetStatus(const EVO_SymStatus &) { EV_ASSERT0(FALSE ,"Method not defined"); }
    //To remove Warning: EVO_MSD::ResetStatus hides the 
    //function BaseSymbol::ResetStatus(const EVO_SymStatus&).
    void ResetStatus(const EVO_SymStatus &) { EV_ASSERT0(FALSE ,"Method not defined"); }
    void CreateLocalExprs ();
}; // EVO_MSD */

// FUNCTION & PROCEUDRE DECLARATION ********************************************

// INLINE DEFINITIONS **********************************************************
inline int EVO_MSD::GetNumSegments () const		{ return 1; }
inline int EVO_MSD::GetMSDId () const 			{ return GetDigitalId(); }

//------------------------------------------------------------------------------

#endif // EVO_MSD_HXX
