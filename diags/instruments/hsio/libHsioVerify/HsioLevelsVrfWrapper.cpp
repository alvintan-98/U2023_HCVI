//******************************************************************************
//
//  Module : HsioLevelsCkWrapper.cxx
//  Purpose: Source file for HsioLevelsCkWrapper
//
// 20110709 armkhach Created
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include <iostream>

#include "hsioRegistry_vrf.hxx"
#include "UDSDiagSupport.h"  //For UDS Diag Support Lib
#include "HsioLevelsFactory.hxx"
#include "HsioLevelInteraction.hxx"

using namespace std;

// ==========================================
// Begin code moved over from TM
// ==========================================

CCV_STATE HSIO_Levels_Test(int intPgid)
{
    evc_Pgid testPins = evc_Pgid(intPgid);

    const char *taskClassName;
    if (!DiagSupportLib::GetTaskParameter("HSIO_TASK_CLASS_NAME", taskClassName, "_NO_TASK_CLASS")){
        cout << "DiagSupportLib::GetTaskParameter() for HSIO_TASK_CLASS_NAME could not be found" << endl ;
        return CCV_NOT_RUN;  
    }

    HsioLevelCalSaver saver;

    HsioLevelsBase::TaskSet
        tset(localHsioRegistry_vrf, testPins, DcvVerifyType, false, saver);

    hsiolevels::HsioLevelsFactory LevelsFactory;
    //This HsioLevelInteraction class was used only by Verify test
    //other level classes was registered in LevelsFactory constructor.
    LevelsFactory.reg<HsioLevelInteraction>("HsioLevelInteraction");
    
    hsiolevels::HsioLevelsFactory::base_ptr dcv_ptr;

    try
    {
        //Create instance of task
        //taskClassNames was registered in LevelsFactory constructor
        dcv_ptr = LevelsFactory.Create(taskClassName, tset);
    }
    catch(std::invalid_argument &ex)
    {
        //taskClassNames didn't found
        cout << ex.what() << endl ;
        return CCV_NOT_RUN;
    }

    //Run task
    return DcvTask::convertStatus(dcv_ptr->runDcvTask());
}
