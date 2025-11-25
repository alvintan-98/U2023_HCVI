//******************************************************************************
//
//  Module : HsioCommunicationCkWrapper.cxx
//  Purpose: Source file for HsioCommunicationCkWrapper
//
// 20110720 armkhach Created
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include <iostream>
#include <memory>

#include "HSIO_LBFuncTest.hxx"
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
#include "diags/x_series/hsio/hsioVerify/test_methods/hsioRegistry_vrf.hxx"
#include "HSIO_DrvRcvImpTest.hxx"
#include "HSIO_DcLBConnectTest.hxx"
#include "HSIO_RlyLeakTest.hxx"
#include "HSIO_LodiTempVer.hxx"

#include "UDSDiagSupport.h"  //For UDS Diag Support Lib

using namespace std;
namespace 
{
    bool    DataLogRaw                   = false;
    bool    HsioForceAcq_Tgl_K28_5Enable = false;
    bool    HsioForceAcq_PRBS7Enable     = false;
    
    void LoadDataLogRawParam()
    {
        if (!DiagSupportLib::GetCharParameter("DataLogRaw", DataLogRaw))
        {
            DataLogRaw = false;
        }
    }

    void LoadForceAcquireParams()
    {
        LoadDataLogRawParam();
        
        if (!DiagSupportLib::GetCharParameter("HsioForceAcq_Tgl_K28_5Enable", HsioForceAcq_Tgl_K28_5Enable))
        {
            HsioForceAcq_Tgl_K28_5Enable = false;
        }
        
        if (!DiagSupportLib::GetCharParameter("HsioForceAcq_PRBS7Enable", HsioForceAcq_PRBS7Enable))
        {
            HsioForceAcq_Tgl_K28_5Enable = false;
        }
    }
}

// ==========================================
// Begin code moved over from TM
// ==========================================

CCV_STATE HSIO_FunctionalLB_Test(int intPgid)
{

    const char *c_taskName;
    if (!DiagSupportLib::GetTaskParameter("DCV_TASK_NAME", c_taskName, "_NO_TASK_")){
        cout << "DiagSupportLib::GetTaskParameter() for DCV_TASK_NAME could not be found" << endl ;
        return CCV_NOT_RUN;  
    }

    from_dcv_controller dcvData ;
    dcvData.type = DcvCheckType; 
    dcvData.registry = localHsioRegistry_vrf ;
    dcvData.title = c_taskName; 
    EV_Pgid pg = EV_Pgid(intPgid);
    dcvData.PinG = & pg ;

    string taskName(c_taskName);

    typedef unique_ptr<DcvTask> dcv_ptr_type;
    dcv_ptr_type dcv_ptr;

    if (taskName == "hsiox_vrf: DC LoopBack Connection")
    {
        LoadDataLogRawParam();
        dcv_ptr = dcv_ptr_type(new HSIO_DcLBConnectTest(&dcvData, pg, true)); // true = the system is cal'ed
    }
    else if (taskName == "hsiox_vrf: Driver Receiver Impedance")
    {
        LoadDataLogRawParam();
        dcv_ptr = dcv_ptr_type(new HSIO_DrvRcvImpTest(&dcvData, pg, DataLogRaw));
    }
    else if (taskName == "hsiox_vrf: Relay Leakage")
    {
        LoadDataLogRawParam();
        dcv_ptr = dcv_ptr_type(new HSIO_RlyLeakTest (&dcvData, pg, DataLogRaw));
    }
    else if (taskName == "hsiox_vrf:ForceAcquire")
    {
        LoadForceAcquireParams();
        dcv_ptr = dcv_ptr_type(new HSIO_LBFuncTest(&dcvData, pg, DataLogRaw, HSIO_LBFuncTest::_HsioForceAcquireChkEnable_, HsioForceAcq_Tgl_K28_5Enable, HsioForceAcq_PRBS7Enable));
    }
    else if (taskName == "hsiox_vrf:LodiHeatSink")
    {
         dcv_ptr = dcv_ptr_type(new  HsioLodiTempVerTest(dcvData));
    }
    else 
    {
        cout << taskName << " is not found" << endl;
        return CCV_NOT_RUN;
    }

    //Run task
    return DcvTask::convertStatus(dcv_ptr->runDcvTask());
}
