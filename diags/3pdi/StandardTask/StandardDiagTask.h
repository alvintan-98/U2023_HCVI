#pragma once

/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.


// Standard Diagnostic task for 3rd party diag development.
// This is part of the infrastructure code for 3rd party diag support.  The
// source code is not delivered as part of the 3rd party package.
//
// This is a UDStask derived class, that is, a native Unison diag task.
// It is the task that is invoked by SMC+ when a diag task is run.  It is
// responsible for setting up characterization parameters, and calling the
// appropriate diag code at the Unison physical driver level, via the 3rd
// party diag dispatcher.
// 
// 2012-04-20  B. White      Created
//

#include <DCVBase.h>


class StandardDiagTask : public DCVBase
{
public:
    // initialize Task data, in particular, characterization parameters.
    void InitParams();

    void TaskSetup();               // Hardware setup
    void DCVTaskExecute();

    // Restore hardware to a 'safe' setting.  TaskCleanup is called after
    // normal task execution, and also after a reset / exception condition.
    void TaskCleanup(bool is_reset);

    // Called by the infrastructure whenever char params have been updated in
    // the GUI.
    void UpdateCharParams();

private:
    // These member data refer to the shared library containing the actual
    // diagnostic code, and the class name for the selected diag task.  This
    // is the library and class to be instantiated and invoked by the
    // dispatcher in the physical layer.
    UTL::StringS   m_legacyClassName;
    UTL::StringS   m_legacyLibraryName;
};

