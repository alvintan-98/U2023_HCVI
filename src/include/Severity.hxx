////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      Severity.hxx
// Created:     Apr 29, 2008
//
// Description:
//
// History:
//    Date             Comments
//    ----------  ---  ---------------------------------------------------------
//    2008/04/29       Initial implementation by rajanee
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /net/khanom1/rajanee/Working/TEST_AREA/MethodCompiler/TM/Severity.cxx
//
////////////////////////////////////////////////////////////////////////////////

#if !defined(SEVERITY_HXX)
#define SEVERITY_HXX

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

// CONSTANT DECLARATION ********************************************************

// CLASS DECLARATION ***********************************************************

enum Severity
{
         FIRST_SEVERITY,
         ERR_NO_LOG,            /* do not save on file */
         ERR_ADVISORY,          /* display without ack */
         ERR_EVERROR,             /* wait continue is pushed */
         ERR_CONTINUE,          /* wait continue is pushed */
         ERR_YES_NO,            /* wait yes/no is pushed */
         ERR_SEVERE,             /* wait reset/continue is pushed */
         ERR_XSEVERE,            /* wait reset is pushed */
         ERR_FATAL,             /* wait ack is pushed */
         ERR_SILENT_FATAL,      /* Silently exit the process without showing */
	 ERR_FORCED_FATAL,      /* if used in errorTool, wait ack is pushed */
         ERR_INTERRUPT,         /* tpa interrupt acknowledgement */
         UNKNOWN_SEVERITY,
         LAST_SEVERITY
};

// FUNCTION & PROCEUDRE DECLARATION ********************************************

// INLINE DEFINITIONS **********************************************************

//------------------------------------------------------------------------------

#endif // SEVERITY_HXX
