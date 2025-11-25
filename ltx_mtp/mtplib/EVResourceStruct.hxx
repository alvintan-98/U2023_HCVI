////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2006
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      EVResource_Struct.hxx
// Created:     Dec 04, 2006
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              12/04/06  rst  Initial implementation by rajanee
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/ltx_mtp/mtplib/EVResource_Struct.cxx
//
////////////////////////////////////////////////////////////////////////////////

#if !defined(EVRESOURCE_STRUCT_HXX)
#define EVRESOURCE_STRUCT_HXX

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <mtplib/mtp_boolean.h>

// CONSTANT DECLARATION ********************************************************

#define EV_NO_RESOURCE		-83  // THIS IS COMPLETELY ARBITRARY!!!!!
#define EV_RESOURCE_NOT_FOUND	-84  // THIS IS COMPLETELY ARBITRARY!!!!! (Not to be used as Register entry)

// CLASS DECLARATION ***********************************************************

// Take the declaration from EVResource.hxx because I need for cex command.
typedef struct  {
    const char *Label;
    const char *Unit;
    boolean Available;
    int Register;
} EVResource_struct;

// FUNCTION & PROCEUDRE DECLARATION ********************************************

// INLINE DEFINITIONS **********************************************************

//------------------------------------------------------------------------------

#endif // EVRESOURCE_STRUCT_HXX
