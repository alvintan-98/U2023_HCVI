////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2006
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      EVResourceEVFlow.hxx
// Created:     Dec 06, 2006
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              12/06/06  rst  Initial implementation by rajanee
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /net/khanom1/rajanee/VOBS/EVResourceEVFlow.cxx
//
////////////////////////////////////////////////////////////////////////////////

#if !defined(EVRESOURCEEVFLOW_HXX)
#define EVRESOURCEEVFLOW_HXX

#include "mtplib/EVResourceStruct.hxx"

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

// CONSTANT DECLARATION ********************************************************

static EVResource_struct EVFlow[] =
			// reference by EV_FLOW
{
    {"OnStart",       "", TRUE, EV_NO_RESOURCE},
    {"OnRestart",     "", TRUE, EV_NO_RESOURCE},
    {"OnLoad",        "", TRUE, EV_NO_RESOURCE},
    {"OnUnload",      "", TRUE, EV_NO_RESOURCE},
    {"OnReset",       "", TRUE, EV_NO_RESOURCE},
    {"OnRunTimeError","", TRUE, EV_NO_RESOURCE},
    {"OnHalt",        "", TRUE, EV_NO_RESOURCE},
    {"OnFault",       "", TRUE, EV_NO_RESOURCE},
    {"OnPowerDown",   "", TRUE, EV_NO_RESOURCE},
    {"OnBeginLot",    "", TRUE, EV_NO_RESOURCE},
    {"OnEndLot",      "", TRUE, EV_NO_RESOURCE},
    {"OnDebug",       "", TRUE, EV_NO_RESOURCE},
    {"OnGpibSrq",     "", TRUE, EV_NO_RESOURCE},
    {"OnInitFlow",    "", TRUE, EV_NO_RESOURCE},
    {"OnAfterBin",    "", TRUE, EV_NO_RESOURCE},
    {"OnWaferStart",  "", TRUE, EV_NO_RESOURCE},
    {"OnWaferEnd",    "", TRUE, EV_NO_RESOURCE},
    {"OnBinOverflow", "", TRUE, EV_NO_RESOURCE},
    {"Suspend",       "", TRUE, EV_NO_RESOURCE},
    {"Resume",        "", TRUE, EV_NO_RESOURCE},
    {"UsrCal",        "", TRUE, EV_NO_RESOURCE}, //JWY 09-19-95 UsrCal
    {"OnEndSite",     "", TRUE, EV_NO_RESOURCE},
    {"OnUsr0",        "", TRUE, EV_NO_RESOURCE},
    {"OnUsr1",        "", TRUE, EV_NO_RESOURCE},
    {"OnUsr2",        "", TRUE, EV_NO_RESOURCE},
    {"OnUsr3",        "", TRUE, EV_NO_RESOURCE},
    {"OnUsr4",        "", TRUE, EV_NO_RESOURCE},
    {"OnUsr5",        "", TRUE, EV_NO_RESOURCE},
    {"OnUsr6",        "", TRUE, EV_NO_RESOURCE},
    {"OnUsr7",        "", TRUE, EV_NO_RESOURCE},
    {"OnUsr8",        "", TRUE, EV_NO_RESOURCE},
    {"OnUsr9",        "", TRUE, EV_NO_RESOURCE},
    {"LastEvent",     "", TRUE, EV_NO_RESOURCE}
};

// CLASS DECLARATION ***********************************************************

// FUNCTION & PROCEUDRE DECLARATION ********************************************

// INLINE DEFINITIONS **********************************************************

//------------------------------------------------------------------------------

#endif // EVRESOURCEEVFLOW_HXX
