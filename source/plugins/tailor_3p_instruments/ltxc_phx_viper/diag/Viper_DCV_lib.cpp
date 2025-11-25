
/*************************************************************************\
* (c) Copyright 2002-2015, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

/////////////////////////////////////////////////////////////////////////////////////
/// \file     ExampleVIDiagLib.cpp
/// \brief    Example code of OnLibraryLoad and OnLibraryUnload
/// 
/////////////////////////////////////////////////////////////////////////////////////

//#include "Viper_MiscTests.h" // Viper_Cleanup in this file
#include "dev/TaskFactory.h"

#include "ViperChkSetup.h"
#include "ViperChkBoardID.h"
#include "ViperChkRegisters.h"
#include "ViperChkRefClocks.h"
#include "ViperChkConnections.h"
#include "ViperChkCleanup.h"

#include "ViperCalSetup.h"
#include "ViperCalTxDC.h"
#include "ViperCalTx.h"
#include "ViperCalTxPowerSensor.h"
#include "ViperCalRx.h"
#include "ViperCalIF.h"
#include "ViperCalCleanup.h"

#include "ViperVrfSetup.h"
#include "ViperVrfTx.h"
#include "ViperVrfRx.h"
#include "ViperVrfIF.h"
#include "ViperVrfCleanup.h"

using namespace std;


// OnLibraryLoad is intended for registering task classes.
// Each diagnostic library must have an OnLibraryLoad function which is called from the Dispatcher,
// when the library is opened.
extern "C" bool OnLibraryLoad(TaskFactory<LTXC::DCVAPI::DcvTaskBase>& taskFactory)
{
   // ======================================
   // Checker tasks
   // ======================================   
    taskFactory.Register<ViperChkSetup>                     ("ViperChkSetup");     
    taskFactory.Register<ViperChkBoardID>                   ("ViperChkBoardID");  
    taskFactory.Register<ViperChkRegisters>                 ("ViperChkRegisters");     
    taskFactory.Register<ViperChkRefClocks>                 ("ViperChkRefClocks");     
    taskFactory.Register<ViperChkConnections>               ("ViperChkConnections");    
    taskFactory.Register<ViperChkCleanup >                  ("ViperChkCleanup");   

    taskFactory.Register<ViperCalSetup >                    ("ViperCalSetup");
    taskFactory.Register<ViperCalTxDC >                     ("ViperCalTxDC");    
    taskFactory.Register<ViperCalTx >                       ("ViperCalTx"); 
    taskFactory.Register<ViperCalTxPowerSensor >            ("ViperCalTxPowerSensor"); 
    taskFactory.Register<ViperCalRx >                       ("ViperCalRx"); 
    taskFactory.Register<ViperCalIF >                       ("ViperCalIF");   
    taskFactory.Register<ViperCalCleanup >                  ("ViperCalCleanup");   

    taskFactory.Register<ViperVrfSetup >                    ("ViperVrfSetup");   
    taskFactory.Register<ViperVrfTx >                       ("ViperVrfTx");   
    taskFactory.Register<ViperVrfRx >                       ("ViperVrfRx");    
    taskFactory.Register<ViperVrfIF >                       ("ViperVrfIF");  
    taskFactory.Register<ViperVrfCleanup >                  ("ViperVrfCleanup"); 
    
    cout << "---------------------" << endl;
    cout << "Loading Viper Library" << endl;
    cout << "---------------------" << endl;

    return true;
}

// OnLibraryUnload is optional.
extern "C" bool OnLibraryUnload()
{
    return true;
}
