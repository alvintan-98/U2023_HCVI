/***************************************************************************
        Copyright (C) Trillium A Division of LTX 1992. All rights reserved.

        Module: EV_Attr.cxx

        Created: Scott Slocum - Apr 19, 1993

        Bugs:

        Limitations & Side effects:

        Coding and Maintenance Information:

            05-27-1997 - HFZ - Added "GetPatternTypeName" member function.


 ***************************************************************************/

#include <PatternLV.hxx>
#include <stdlib.h>
#include <strings.h>
#include <string.h>


static const char* EV_PatternTypeName[] = {
    "Invalid", // EV_DPM_PAT
    "Invalid", // EV_CPM_PAT
    "Invalid", // EV_BASE_PAT
    "Kap",     // UTL_KAP_PAT
    "TS",      // EV_TS_PAT
    "Logic",   // UTL_LOGIC_PAT
    "Scan",    // UTL_SCAN_PAT
    "Invalid", // EV_APG_PAT
    "USeq",    // UTL_USEQ_PAT
    "Invalid"  // UTL_END_PATTERN_CONTENT_TYPES
};

// --------------------------------------------------------------------------
// Returns the number of Valid ExecModes based on the tester type of the build
// --------------------------------------------------------------------------
int GetNumExecModes()
{
  return EVP_ExecModeIterator::GetNumExecModes();
}

// --------------------------------------------------------------------------
// Returns TRUE, if its DVM exec mode, else FALSE
// --------------------------------------------------------------------------
boolean IsDVMExecMode (int data_ratio)
{
    boolean status = FALSE;
    if (data_ratio > 2)
	status = TRUE;
    return (status);
}

const char *
EVP_ExecutionModeName (EVP_ExecutionMode mode)
{
  switch (mode) {
  case EVP_ExecuteNormal:
    return "DataRatio 1";
  case EVP_Execute_evX2:
    return "DataRatio 2";
  case EVP_Execute_evX4:
    return "DataRatio 4";
  case EVP_Execute_evX6:
    return "DataRatio 6";
  case EVP_Execute_evX8:
    return "DataRatio 8";
  case EVP_ExecuteSource:
    return "Generic Source";
  default:
    return "Unknown";
    }
}



// --------------------------------------------------------------------------
// Returns the number of user cycles executed for the specified mode.
// --------------------------------------------------------------------------
int GetNumUserCycles (int data_ratio)
{
    return data_ratio;
}

// =========================================================================
// EVP_ExecModeIterator - iterate through the valid exec modes based on the
// tester type. (VX4 has 14 exec_modes, DNT, VX500 have 2 exec modes). This
// class also contains some static methods for processing using MutliState
// ExecModes
// =========================================================================

// --------------------------------------------------------------------------
// Constructor (intialize the iterator)
// --------------------------------------------------------------------------
EVP_ExecModeIterator::
EVP_ExecModeIterator (EVP_ExecutionMode InitMode) :
    init_mode (InitMode == EVP_END_EXECUTE_MODE ? -1 : InitMode),
    mode (InitMode == EVP_END_EXECUTE_MODE ? -1 : InitMode)
{
}

// --------------------------------------------------------------------------
// Destructor
// --------------------------------------------------------------------------
EVP_ExecModeIterator::
~EVP_ExecModeIterator ()
{
}


// --------------------------------------------------------------------------
// Move the iterator to the next ExecMode; Returns FALSE if there are no
// more values in the ExecMode. Returns TRUE if this value is valid.
// --------------------------------------------------------------------------
int EVP_ExecModeIterator::
Next ()
{
    if ((mode + 1) < GetNumExecModes()) {
	mode++;
	return TRUE;
    }
    return FALSE;
}

// --------------------------------------------------------------------------
// Get The ExecutionMode for the current location in the iterator.
// --------------------------------------------------------------------------
EVP_ExecutionMode EVP_ExecModeIterator::
GetExecMode () const
{
    return ((EVP_ExecutionMode) mode);
}


// const char* EVP_TesterTypeName
// LTXun18272 -- Shirley T has move EVP_TesterTypeName into
// $ms/primitives/VirtNamePool.cxx since I need it to check against tester name
// available within the build.  However, this file is compiled under Stage2, I
// need the function to be compiled in Stage 1. Also, I dont see why this
// function cant be move into Stage 1.

//-------------------------------------------
//	EV_PatternType - Default constructor
//-------------------------------------------
EV_PatternType::EV_PatternType()
{
   memset( &fields, 0, sizeof( fields ));
    fields.content = UTL_END_PATTERN_CONTENT_TYPES;
    fields.digital_type = (int)EVP_DigitalId();
    fields.data_ratio = 1;
}


//-------------------------------------------
//	EV_PatternType - constructor
// -------------------------------------------
EV_PatternType::EV_PatternType(UTLPatternContent content,
                               EVP_DigitalId  dig_type,
                               int dataRatio)
{
   memset( &fields, 0, sizeof( fields ));
    fields.content = content;
    fields.digital_type = (int)dig_type;
    fields.data_ratio = dataRatio;
}


//-------------------------------------------
//	EV_PatternType - returns Tester type name
// -------------------------------------------
const char* EV_PatternType::
GetDigitalTypeName() const
{
  EVP_DigitalId digtype(fields.digital_type);
  return digtype.GetName();
}

//--------------------------------------------------------------
// Returns a char* that represents the pattern type, this is used
// for DebugDumps and Error messages.
//--------------------------------------------------------------
const char* EV_PatternType::
GetName() const

{
    static char pat_type_name[80];
    const char* digital_name = GetDigitalTypeName();
    if (GetDataRatio() == EVP_ExecuteSource)
	sprintf(pat_type_name,"%s Pattern", GetPatternTypeName());
    else
	sprintf(pat_type_name,"%s %s Pattern", GetPatternTypeName(), EV_NS(digital_name));

    return pat_type_name;
}

/****************************************************************************/
/*  GetPatternTypeName   : return text for the pattern type                 */
/****************************************************************************/

const char* EV_PatternType::
GetPatternTypeName() const

{
    static char  pat_type_name2[32];

    if (GetPatternContent() < UTL_END_PATTERN_CONTENT_TYPES)
        strcpy (pat_type_name2, EV_PatternTypeName[GetPatternContent()]);
    else
	return "Invalid Pattern Type";
    
    return pat_type_name2;
}





#include <unistd.h>




///*-------------------------------------------
//	EV_PSIndex::SetIndex(int)
//  -------------------------------------------*/
//void EV_PSIndex::
//SetIndex(int newvalue)
//{ 
//  if ((newvalue > 0) && (newvalue <= EV_MAX_PSINDEX)) 
//    id = newvalue; 
//  else 
//    id = EV_PS_NOTUSED; 
//};
//
//EV_PSIndex::
//EV_PSIndex(int value)
//{
//    SetIndex (value);
//}




