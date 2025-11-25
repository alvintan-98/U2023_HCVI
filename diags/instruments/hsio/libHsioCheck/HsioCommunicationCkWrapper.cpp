//******************************************************************************
//
//  Module : HsioCommunicationCkWrapper.cxx
//  Purpose: Source file for HsioCommunicationCkWrapper
//
// 20110712 armkhach Created
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include <iostream>
#include <memory>

#include "HSIO_ClockModuleTest.hxx"
#include "HSIO_LapisToLodiTest.hxx"
#include "include/etic/EVe_TestPins.hxx"
#include "include/etic/EVe_VoltagePs.hxx"
#include "include/etic/EVe_WriteFloat.hxx"
#include "include/gpib.hxx"
#include "include/etic/EVe_VXControl.hxx"
#include "include/hp34401a.hxx"
#include "include/etic/EVe_WriteInt.hxx"
#include "include/etic/EVe_VoltageAdc.hxx"
#include "include/etic/EVe_VoltageCalibrator.hxx"
#include "include/etic/EVe_VoltagePmu.hxx"
#include "include/hp3458a.hxx"
#include "include/etic/BaseEtic.hxx"
#include "include/etic/EVe_TestPinType.hxx"
#include "HSIO_LVDSBUSTest.hxx"
#include "HSIO_OOBTest.hxx"
#include "HSIO_TRIGTest.hxx"
#include "HSIO_JitterTest.hxx"

#include "hsioRegistry_ck.hxx"
#include "UDSDiagSupport.h"  //For UDS Diag Support Lib

using namespace std;
namespace 
{
    bool     DataLogRaw      = false;
    bool     LVDS_CompareEn  = true;
    bool     LVDS_DriveEn    = true;
    bool     DebugFreqEn     = false;
    double   FreqStart       = 100e+6;
    double   FreqStop        = 4000e+6;
    double   FreqStep        = 1e+6;

    template<typename T>
    void LoadParameter(T &paramValue, const char * ParamName, T default_value)
    {
        if (!DiagSupportLib::GetCharParameter(ParamName, paramValue))
        {
            paramValue = default_value;
        }
#ifdef DEBUG_PARAM
            cout<< ParamName << "=" << paramValue << endl;
#endif
    }
    
    void LoadParams()
    {
        LoadParameter(DataLogRaw, "DataLogRaw", false);
        LoadParameter(LVDS_CompareEn, "LVDS_CompareEn", true);
        LoadParameter(LVDS_DriveEn, "LVDS_DriveEn", true);
        LoadParameter(DebugFreqEn, "DebugFreqEn", false);
        LoadParameter(FreqStart, "FreqStart", 100e+6);
        LoadParameter(FreqStop, "FreqStop", 4000e+6);
        LoadParameter(FreqStep, "FreqStep", 1e+6);
    }

}

// ==========================================
// Begin code moved over from TM
// ==========================================

CCV_STATE HSIO_Communication_Test(int intPgid)
{
    const char *c_taskName;
    if (!DiagSupportLib::GetTaskParameter("DCV_TASK_NAME", c_taskName, "_NO_TASK_")){
        cout << "DiagSupportLib::GetTaskParameter() for DCV_TASK_NAME could not be found" << endl ;
        return CCV_NOT_RUN;  
    }

    from_dcv_controller dcvData ;
    dcvData.type = DcvCheckType; 
    dcvData.registry = localHsioRegistry_ck ;
    dcvData.title = c_taskName; 
    EV_Pgid pg = EV_Pgid(intPgid);
    dcvData.PinG = & pg ;

    string taskName(c_taskName);

    typedef unique_ptr<DcvTask> dcv_ptr_type;
    dcv_ptr_type dcv_ptr;

    if (taskName == "hsiox_ck:ClockModule")
    {
        LoadParams();
        dcv_ptr = dcv_ptr_type(new HSIO_ClockModuleTest(&dcvData, pg, FreqStart, FreqStop, FreqStep,  DebugFreqEn, DataLogRaw));
    }
    else if (taskName == "hsiox_ck:LVDSBus")
    {
        LoadParams();
        LvdsSetups LvdsParamDbg(LVDS_DriveEn, LVDS_CompareEn, FreqStart, FreqStop, FreqStep, DebugFreqEn);
        dcv_ptr = dcv_ptr_type(new HSIO_LVDSBUSTest(&dcvData, pg, DataLogRaw, LvdsParamDbg));
    }
    else if (taskName == "hsiox_ck:LapisToLodi")
    {
        dcv_ptr = dcv_ptr_type(new HSIO_LapisToLodiTest (&dcvData, pg));
    }
    else if (taskName == "hsiox_ck:OOB")
    {
        dcv_ptr = dcv_ptr_type(new HSIO_OOBTest (&dcvData, pg));
    }
    else if (taskName == "hsiox_ck:Trigger Launch")
    {
         dcv_ptr = dcv_ptr_type(new HSIO_TRIGTest (&dcvData, pg));
    }
    else if (taskName == "hsiox_ck:Jitter")
    {
        dcv_ptr = dcv_ptr_type(new HSIO_JitterTest (&dcvData, pg));
    }
    else 
    {
        cout << taskName << " is not found" << endl;
        return CCV_NOT_RUN;
    }

    //Run task
    return DcvTask::convertStatus(dcv_ptr->runDcvTask());
}
