// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: May 10, 2010
// File: RF32DevDemonstration.h
// Description: RF32 DCV source file
// 


#ifndef RF32DEVDEMONSTRATION_H
#define RF32DEVDEMONSTRATION_H

#include "RF32Base.h"
#include "include/user/UnisonRFCommon.h"
#include "rf/rf32/rf32_port_module.h"
#include "include/dev/UTLRFCalObject.h"
#include "include/UDSTask.h"
#include "include/dev/UTLProperty.h"
#include "rf/rf32/rf32_mux_module.h"
#include "rf/rf32/rf32_hardware.h"
#include "rf/rf32/rf32_brick.h"
#include "include/DcvTypedefs.h"
#include "cosmos/cosmlib/managed_object/ManagedObjectContainers.h"
#include "dsp/diag/DSPDiag.h"
#include "include/UnisonDlog.h"
#include "include/dev/UTLCacheUpdate.h"
#include "include/dev/UnisonResourceManager.h"
#include "include/dev/UTLPropertyPM2D.h"
#include "include/UDIAGS_ControlLayer.h"
#include "cosmos/cosmlib/token/NameToken.h"
#include "rf/rf32/rf32_math.h"
#include "include/dev/UTLRFSetupManager.h"
#include "include/dev/UTLPropertyS.h"
#include "include/user/UnisonDriversCommon.h"
#include "include/dev/UTLWaveformManager.h"
#include "include/user/BasicEnumRefVars.h"
#include "system/diag/SYSTEMDiag.h"
#include "rf/diag/RFDiag.h"
#include "include/dev/UTLPropertyM.h"
#include "include/dev/UTLRFDiagSupport.h"
#include "include/dev/UTLDriverCommon.h"
#include "include/user/UnisonDiag.h"
#include "include/dev/UTLPropertyManager.h"
#include "include/user/PinVars.h"
#include "include/user/UnisonInclude.h"
#include "rf/rf32/rf32_common.h"
#include "include/user/IntVars.h"
#include "include/user/BoolVars.h"
#include "include/dev/UTLViDiagSupport.h"
#include "include/dev/UTLRFCommon.h"
#include "include/user/StringVars.h"
#include "cosmos/cosmlib/thread_support/AtomicCounter.h"
#include "include/dev/UTLDriver.h"
#include "include/user/FloatVars.h"
#include "include/target_name.h"
#include "include/dev/UTLPropertyPM1D.h"
#include "include/dev/ThctlBoardCalData.h"
#include "DCVDatalog/genericDlog.h"
#include "include/dev/UTLDCTestSupport.h"
#include "include/dev/UTLCalFactors.h"
#include "include/user/UnisonVars.h"
#include "include/dev/UTLDelayManager.h"
#include "rf/rf32/rf32_module.h"
#include "include/dev/UTLStoredStatesManager.h"
#include "include/Pgid.hxx"
#include "include/dev/UTLDriverManager.h"
#include "include/dev/PinSupport.h"


class RF32DevDemonstration : public RF32Base
{
    virtual void InitParams();               // Used to initialize Task data
    
    virtual void TaskSetup();                // Hardware setup
    
    void DCVTaskExecute();        // Used to execute a Task
    
    void TaskCleanup(bool is_reset); // Cleanup hardware setup
     
    virtual void UpdateCharParams();

    void DemonstrateTaskExecute();   // Demonstration code
};

#endif

