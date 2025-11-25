////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX CORPORATION 2001
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Jonathan H Jones (jhj)
// Module:      ProgramValidate.hxx
// Created:     Dec 20, 2002
//
// Description: Class for the Program Validate dialog, used in multiple tools.
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              12/20/02       Initial implementation by jhj
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/src/4gl/primitives/ProgramValidate.cxx
//
////////////////////////////////////////////////////////////////////////////////

#if !defined(PROGRAM_VALIDATE_HXX)
#define PROGRAM_VALIDATE_HXX

// IMPORT -- STANDARD LIBRARIES ************************************************

#include <X11/Intrinsic.h>
#include <Xm/Xm.h>

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <Test.hxx>

// CONSTANT DECLARATION ********************************************************

// CLASS DECLARATION ***********************************************************

class ProgramValidate
{
  public:

    ProgramValidate (Widget parent);
    ~ProgramValidate();

    void Manage();
    void AllowExecute (boolean allow = TRUE);
    void SetContext (BaseSymbol *validate_obj);
    void ClearContext() { SetContext(NULL); }

  private:

    static void Callback (Widget, ProgramValidate*, XmAnyCallbackStruct*);
    void Execute();

    Widget validateDialog;

    Widget timingButton;
    Widget levelsButton;
    Widget expressionButton;
    Widget pintypeButton;
    Widget levelsdupButton;
    Widget wavedupButton;

    Widget headerOnButton;
    Widget headerErrorButton;

    Widget adapterBoardButton; // 109553 09-19-2006 MEM
    Widget errorAbortButton;

    BaseSymbol *validateObj;
    ProgramValidateTransport *transObj;
};

// FUNCTION & PROCEUDRE DECLARATION ********************************************

// INLINE DEFINITIONS **********************************************************

//------------------------------------------------------------------------------

#endif // PROGRAM_VALIDATE_HXX
