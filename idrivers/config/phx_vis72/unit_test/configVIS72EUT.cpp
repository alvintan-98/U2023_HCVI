/*************************************************************************\
* (c) Copyright 2012-2014, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
*                                                                         *
* Vis72 VI Physical driver Unit test (Main entry)                         *
* 2013-11-28 ADo                                                          *
\*************************************************************************/

//-----------------------------------------------------------------------------
// vis72_viEUT.cpp
//-----------------------------------------------------------------------------

#include "dev/unit_test/UTL_UnitTestEutMacros.h"
#include "dev/UTLDriver.h"
#include "testerbus/manager/TesterBusIf.h"

//-----------------------------------------------------------------------------
// PreSetup
//-----------------------------------------------------------------------------
bool PreSetup(void)
{
    // temporary (EUT is to be run in sim only)
    using_sim = LTXC::Core::TesterBusIf().isSimMode(); // sim or real tester

    return true;
}

bool PostSetup(void)
{
    if (SetActiveAdapterboard("my_lb")) 
        return true;
    return false;
}

LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP("configVIS72LIB.utso", "configVIS72EUT.uno", PreSetup, PostSetup);
