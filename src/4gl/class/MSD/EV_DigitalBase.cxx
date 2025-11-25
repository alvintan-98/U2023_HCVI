////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2004
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Jim Panopulos (panop)
// Module:      EV_DigitalBase.cxx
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

#include <TestProg.hxx>

#if defined(PHASE_EXEC_LIB)
#include <UTLProgramSection.h>
#endif

// CONSTANT DECLARATION ********************************************************

// ControllerTypeNames must stay in sync with ev_dig_controller_t in EV_DigitalBase.hxx
const char *EV_DigitalBase::DigControllerTypeNames[] = {
    "ev_Dig_None",
    "ev_Dig_VLSI",
    "ev_Dig_MSD",
    "ev_Dig_PatSetup",
    "ev_Dig_Max"
};

// CLASS DECLARATION ***********************************************************

//------------------------------------------------------------------------------

EV_DigitalBase::
EV_DigitalBase (ev_type type)
    : BaseSymbol (type),
      DigitalId (EV_CURTP -> AllocateDigitalId(*this)),
      ProgramSectionId (0)
{
    switch (type) {
    case EV_MSD_OBJ:
	ControllerType = ev_Dig_MSD;
	break;
    case EV_PAT_SEQ:
	ControllerType = ev_Dig_VLSI;
	break;
    case EV_PAT_SETUP:
	ControllerType = ev_Dig_PatSetup;
	break;
    default:
	ControllerType = ev_Dig_None;
	break;
    };
	
} // EV_DigitalBase::EV_DigitalBase */

//------------------------------------------------------------------------------

EV_DigitalBase::
EV_DigitalBase (const char* name, ev_type type)
    : BaseSymbol (name, type),
      DigitalId (EV_CURTP -> AllocateDigitalId(*this)),
      ProgramSectionId (0)
{
    switch (type) {
    case EV_MSD_OBJ:
	ControllerType = ev_Dig_MSD;
	break;
    case EV_PAT_SEQ:
	ControllerType = ev_Dig_VLSI;
	break;
    case EV_PAT_SETUP:
	ControllerType = ev_Dig_PatSetup;
	break;
    default:
	ControllerType = ev_Dig_None;
	break;
    };
	
} // EV_DigitalBase::EV_DigitalBase */

//------------------------------------------------------------------------------

EV_DigitalBase::
EV_DigitalBase (const EV_DigitalBase &other)
    : BaseSymbol (other),
      DigitalId (EV_CURTP -> AllocateDigitalId(*this)),
      ProgramSectionId (0)
{
    ControllerType = other.ControllerType;
 
} // EV_DigitalBase::EV_DigitalBase */

//------------------------------------------------------------------------------

const char * EV_DigitalBase::
GetDigControllerTypeName (bool internal_name) const
{
    if (internal_name == TRUE) {
	return DigControllerTypeNames[ControllerType];
    }
    else {
        // This interface is used by the Cadence BIF "digital_use_model". Care should be taken
	// to ensure that the appropriate digital use model name is returned, and any changes
        // here should also trigger updates in the BIF help file and user documentation.
	switch (ControllerType) {
	    case ev_Dig_VLSI:
		return "VLSI";
	    case ev_Dig_MSD:
		return "MSD";
	    case ev_Dig_PatSetup:
		return "MSDI";
            default:
		return NULL;
	}
    }
    return NULL;
} // EV_DigitalBase::GetControllerTypeName */

//------------------------------------------------------------------------------

ev_dig_controller_t  EV_DigitalBase::
GetDigControllerType () const
{
    return ControllerType;
} // EV_DigitalBase::GetControllerType */

//------------------------------------------------------------------------------

EV_DigitalBase::
~EV_DigitalBase ()
{
    EV_CURTP -> DeallocateDigitalId(DigitalId);
    ProgramSectionId = 0;
} // EV_DigitalBase::~EV_DigitalBase */

//------------------------------------------------------------------------------

void EV_DigitalBase::
Enter__vtl (ev_digital_base_change_enum /* ChangeBits */)
{
} // EV_DigitalBase::Enter__vtl */

//------------------------------------------------------------------------------

#if defined(PHASE_EXEC_LIB) || defined(PHASE_TM) || defined(PHASE_EXEC_TOOLS)
void EV_DigitalBase::
Enter (ev_digital_base_change_enum ChangeBits)
{
	SetVPtr ();
	Enter__vtl (ChangeBits);
} // EV_DigitalBase::Enter */
#else // of #if defined(PHASE_EXEC_LIB) || defined(PHASE_TM) || defined(PHASE_EXEC_TOOLS)
void EV_DigitalBase::
Enter (ev_digital_base_change_enum /*ChangeBits*/)
{} // EV_DigitalBase::Enter */
#endif	// of #if defined(PHASE_EXEC_LIB) || defined(PHASE_TM) || defined(PHASE_EXEC_TOOLS)

//------------------------------------------------------------------------------

void EV_DigitalBase::
Exit__vtl (ev_digital_base_change_enum /* ChangeBits */)
{
} // EV_DigitalBase::Exit__vtl */

//------------------------------------------------------------------------------

#if defined(PHASE_EXEC_LIB) || defined(PHASE_TM) || defined(PHASE_EXEC_TOOLS)
void EV_DigitalBase::
Exit (ev_digital_base_change_enum ChangeBits)
{
	SetVPtr ();
	Exit__vtl (ChangeBits);
} // EV_DigitalBase::Exit */
#else	// of #if defined(PHASE_EXEC_LIB) || defined(PHASE_TM) || defined(PHASE_EXEC_TOOLS)
void EV_DigitalBase::
Exit (ev_digital_base_change_enum /*ChangeBits*/)
{
} // EV_DigitalBase::Exit */
#endif	// of #if defined(PHASE_EXEC_LIB) || defined(PHASE_TM) || defined(PHASE_EXEC_TOOLS)


//------------------------------------------------------------------------------

EVO_MSD * EV_DigitalBase::
GetMSD__vtl ()
{
    // if here then this is not a MSD object
    return NULL;
} // EV_DigitalBase::GetMSD__vtl */

//------------------------------------------------------------------------------

EVO_MSD * EV_DigitalBase::
GetMSD ()
{
	SetVPtr ();
	return GetMSD__vtl ();
} // EV_DigitalBase::GetMSD */

//------------------------------------------------------------------------------

EVO_PatSetup * EV_DigitalBase::
GetPatSetup__vtl ()
{
    // if here then this is not a PatSetup object
    return NULL;
} // EV_DigitalBase::GetPatSetup__vtl */

//------------------------------------------------------------------------------

EVO_PatSetup * EV_DigitalBase::
GetPatSetup ()
{
	SetVPtr ();
	return GetPatSetup__vtl ();
} // EV_DigitalBase::GetPatSetup */

//------------------------------------------------------------------------------

void EV_DigitalBase::
ClearPatterns__vtl ()
{
    // Intentionally kept blank
} // EV_DigitalBase::ClearPatterns__vtl */

//------------------------------------------------------------------------------

void EV_DigitalBase::
ClearPatterns ()
{
	SetVPtr ();
	ClearPatterns__vtl ();
} // EV_DigitalBase::ClearPatterns */

//------------------------------------------------------------------------------

void EV_DigitalBase::
EvaluatePatterns__vtl ()
{
    // Intentionally kept blank
} // EV_DigitalBase::EvaluatePatterns__vtl */

//------------------------------------------------------------------------------

void EV_DigitalBase::
EvaluatePatterns ()
{
	SetVPtr ();
	EvaluatePatterns__vtl ();
} // EV_DigitalBase::EvaluatePatterns */

//------------------------------------------------------------------------------

void EV_DigitalBase::
AllocatePatterns__vtl ()
{
    // Intentionally kept blank
} // EV_DigitalBase::AllocatePatterns__vtl */

//------------------------------------------------------------------------------

void EV_DigitalBase::
AllocatePatterns ()
{
	SetVPtr ();
	AllocatePatterns__vtl ();
} // EV_DigitalBase::AllocatePatterns */

//------------------------------------------------------------------------------

void EV_DigitalBase::
EvaluatePatternExecs__vtl ()
{
    // Intentionally kept blank
} // EV_DigitalBase::EvaluatePatternExecs__vtl */

//------------------------------------------------------------------------------

void EV_DigitalBase::
EvaluatePatternExecs ()
{
	SetVPtr ();
	EvaluatePatternExecs__vtl ();
} // EV_DigitalBase::EvaluatePatternExecs */

//------------------------------------------------------------------------------

void EV_DigitalBase::
LoadPatterns__vtl ()
{
    // Intentionally kept blank
} // EV_DigitalBase::LoadPatterns__vtl */

//------------------------------------------------------------------------------

void EV_DigitalBase::
LoadPatterns ()
{
	SetVPtr ();
	LoadPatterns__vtl ();
} // EV_DigitalBase::LoadPatterns */

//------------------------------------------------------------------------------

void EV_DigitalBase::
UpdateTriggerRefs__vtl ()
{
    // Intentionally kept blank
} // EV_DigitalBase::UpdateTriggerRefs__vtl */


//------------------------------------------------------------------------------

boolean EV_DigitalBase::
SetDigitalContext__vtl ()
{
    return false;    // Can not update the digital context
}

//------------------------------------------------------------------------------

boolean EV_DigitalBase::
SetDigitalContext ()
{
    boolean status = false;
	SetVPtr ();
	status = SetDigitalContext__vtl ();
    return status;
}

//------------------------------------------------------------------------------

evLicenseState EV_DigitalBase::
ValidateLicense__vtl ()
{
    return evLicensePass;
}

//------------------------------------------------------------------------------

evLicenseState EV_DigitalBase::
ValidateLicense ()
{
    evLicenseState licenseState = evLicensePass;
	SetVPtr ();
	licenseState = ValidateLicense__vtl ();
    return licenseState;
}

//------------------------------------------------------------------------------

int EV_DigitalBase::
GetDigitalId () const
{
    return DigitalId;
}

//------------------------------------------------------------------------------

void EV_DigitalBase::
SetProgramSectionId (int id)
{
    // Sets the Digital Program Section Id
    ProgramSectionId = id;
}

//------------------------------------------------------------------------------

int EV_DigitalBase::
GetProgramSectionId () const
{
    // Gets the Digital Program Section Id
    return (ProgramSectionId);
}

//------------------------------------------------------------------------------

void EV_DigitalBase::
DebugDump__vtl ( FILE*        fout,
			      unsigned int indent,
			      const char*  ) const
{
    BaseSymbol::DebugDump__vtl (fout, indent);
    fprintf (fout, "%sEV_DigitalBase::DebugDump__vtl()\n", EV_NS(Indent (indent)));
    fprintf (fout, "%sDigitalControllerType=%s, DigitalId=%d\n", EV_NS(Indent (indent+1)), EV_NS(GetDigControllerTypeName (TRUE)), DigitalId);
    fprintf (fout, "%sProgramSectionId = %d\n", EV_NS(Indent (indent+1)), ProgramSectionId);
#if defined(PHASE_EXEC_LIB)
    UTLProgramSection DigitalPS (ProgramSectionId);
    DigitalPS.Print ();
#endif
    fprintf (fout, "%sExit EV_DigitalBase::DebugDump__vtl()\n", EV_NS(Indent (indent)));
} // EV_DigitalBase::DebugDump__vtl */

// ---------------------------------------------------------------------------

void EV_DigitalBase::
CheckAndLoadPatterns__vtl (int /* label_plid */)
{
    // Intentionally kept blank
} // EV_DigitalBase::CheckAndLoadPatterns__vtl ()

void EV_DigitalBase::
GetMuxPins(const EV_Pgid& ref_pins, UTL_MuxModeType& mux_mode, EV_Pgid& userFlatPgid)
{
    SetVPtr();
    GetMuxPins__vtl(ref_pins, mux_mode, userFlatPgid);
}  // EV_DigitalBase::GetMuxPins ()

void EV_DigitalBase::
GetMuxPins__vtl(const EV_Pgid& /* refpins*/, UTL_MuxModeType& /*mux_mode*/, EV_Pgid& /*userFlatPgid*/ )
{
   // Intentionally kept blank
} // EV_DigitalBase::GetMuxPins__vtl()

   
//==============================================================================
