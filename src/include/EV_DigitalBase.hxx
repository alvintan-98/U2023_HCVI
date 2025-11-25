#if !defined(EV_DIGITALBASE_HXX)
#define EV_DIGITALBASE_HXX

////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2004
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Jim Panopulos (panop)
// Module:      EV_DigitalBase.hxx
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
// Source: /vobs/src/4gl/class/Sequence/EV_DigitalBase.cxx
//
////////////////////////////////////////////////////////////////////////////////

// ev_dig_controller_t must stay in sync with DigControllerTypeNames 
// defined in EV_DigitalBase.cxx
enum ev_dig_controller_t {
    ev_Dig_None = 0,
    ev_Dig_VLSI,
    ev_Dig_MSD,
    ev_Dig_PatSetup,
    ev_Dig_Max
};



enum evPS_CellStatus {		// Note: This enum is bit-field enum
    EV_PS_CELL_VIRGIN          = 0x00,
    EV_PS_CELL_USER_DEFINED    = 0x01,	// Not having BIT_0 set means its default value
    EV_PS_CELL_NONHOMOGENEOUS  = 0x02,	// Not having BIT_1 set means its not homogeneous
    EV_PS_CELL_NONEDITABLE     = 0x04,	// Not having BIT_2 set means its non-editable
    EV_PS_CELL_ERROR           = 0x08,	// having BIT_3 set means it has error status
    EV_PS_CELL_MATCH           = 0x10,  // having BIT-4 set means it has match string
    EV_PS_CELL_HOMOGENEOUS_EDITABLE = EV_PS_CELL_VIRGIN
};

#if !TPA

#include <symtab.hxx>

enum ev_digital_base_change_enum {
    EVDB_None		= 0x00000000,
    EVDB_ContextChange	= 0x00000001,
    EVDB_SaveContext	= 0x00000002,
    EVDB_Prev_was_VLSI	= 0x00010000,
    EVDB_Prev_was_MSD	= 0x00020000,
    EVDB_New_is_VLSI	= 0x00100000,
    EVDB_New_is_MSD	= 0x00200000
};

enum EVm_PinDirection {
    EVm_VIRGIN_PIN     = 0x00000000,
    EVm_INPUT_PIN      = 0x00000001,
    EVm_OUTPUT_PIN     = 0x00000002,
    EVm_BIDIR_PIN      = 0x00000004
};

enum evLicenseState {
    evLicensePass     = 0x0,  // license validation passes
    evLicenseAdvisory = 0x1,  // advisory condition - user does not have to acknowledge the error & testing will still be allowed
    evLicenseWarning  = 0x2,  // warning condition - user must acknoledge the error & testing will still be allowed
    evLicenseError    = 0x4   // error condition - hard fail, testing will not be allowed
};

#ifndef WFFID_HXX
#include <WFFid.hxx>
#endif // ifndef  WFFID_HXX

class EV_WFFid;	// forward declaration

class EV_PinSettings
{
  private:
    EV_WFFid             DriveFormatId;
    EV_WFFid             CompareFormatId;
    EVm_PinDirection     PinDirection;

  public:
    EV_PinSettings () : DriveFormatId (EV_INVALID_WFFID), CompareFormatId (EV_INVALID_WFFID), PinDirection (EVm_VIRGIN_PIN) { }
    ~EV_PinSettings () { }

    void               Init() { DriveFormatId = EV_INVALID_WFFID; CompareFormatId = EV_INVALID_WFFID; PinDirection = EVm_VIRGIN_PIN; }

    void               SetDriveFormatId (EV_WFFid id)     { DriveFormatId = id; }
    EV_WFFid           GetDriveFormatId () const          { return DriveFormatId; }

    void               SetCompareFormatId (EV_WFFid id)   { CompareFormatId = id; }
    EV_WFFid           GetCompareFormatId () const        { return CompareFormatId; }

    void               AddPinDirection (EVm_PinDirection dir) { PinDirection = EVm_PinDirection (PinDirection | dir); }
    EVm_PinDirection   GetPinDirection () const               { return PinDirection; }
};


class EVO_MSD;	// forward declaration

// CLASS DECLARATION ***********************************************************

class EV_DigitalBase : public BaseSymbol
{
public:
    EV_DigitalBase (ev_type type);
    EV_DigitalBase (const char* name, ev_type type);
    EV_DigitalBase (const EV_DigitalBase &other);
    ~EV_DigitalBase( void );
   
    ev_dig_controller_t GetDigControllerType () const;
    int GetDigitalId () const;
    void SetProgramSectionId (int id);
    int GetProgramSectionId () const;
    EVO_MSD *GetMSD ();		// returns NULL if this is not a MSD.
    EVO_PatSetup *GetPatSetup (); // returns NULL if this is not a PatSetup.
    void ClearPatterns ();
    void EvaluatePatterns ();
    void AllocatePatterns ();
    void EvaluatePatternExecs ();
    void LoadPatterns ();
    boolean SetDigitalContext ();
    evLicenseState ValidateLicense ();
    const char * GetDigControllerTypeName (bool internal_name = false) const;
    void Enter (ev_digital_base_change_enum ChangeBits);
    void Exit (ev_digital_base_change_enum ChangeBits);
    void GetMuxPins(const EV_Pgid& ref_pins, UTL_MuxModeType& mux_mode, EV_Pgid& userFlatPgid);

protected:
    virtual void NoFunction () = 0;  // So this class will remain abstract.
    virtual void Enter__vtl (ev_digital_base_change_enum ChangeBits);
    virtual void Exit__vtl (ev_digital_base_change_enum ChangeBits);
    virtual EVO_MSD *GetMSD__vtl ();
    virtual EVO_PatSetup *GetPatSetup__vtl ();
    virtual void ClearPatterns__vtl ();
    virtual void EvaluatePatterns__vtl ();
    virtual void AllocatePatterns__vtl ();
    virtual void EvaluatePatternExecs__vtl ();
    virtual void LoadPatterns__vtl ();
    virtual void UpdateTriggerRefs__vtl ();
    virtual boolean SetDigitalContext__vtl ();
    virtual evLicenseState ValidateLicense__vtl ();
    virtual void    DebugDump__vtl( FILE*        fout     = stderr,
				    unsigned int indent   = 0,
				    const char*  selector = NULL ) const;
    virtual void CheckAndLoadPatterns__vtl (int label_plid);
    virtual void GetMuxPins__vtl(const EV_Pgid& ref_pins, UTL_MuxModeType& mux_mode, EV_Pgid& userFlatPgid);

private:
    static const char *DigControllerTypeNames[]; // used to get string from controller type.
    ev_dig_controller_t ControllerType;
    int	DigitalId;
    int	ProgramSectionId;    // integer representing the program section id for the digital setup
}; // EV_DigitalBase */

// FUNCTION & PROCEUDRE DECLARATION ********************************************

// INLINE DEFINITIONS **********************************************************

//------------------------------------------------------------------------------

#endif // !TPA

#endif // EV_DIGITALBASE_HXX
