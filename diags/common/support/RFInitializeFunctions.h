#pragma once

#include<UnisonDiag.h>

namespace RFFunctions
{

    //-------------------------------------------------------------------------------------------------
    // Prerequisites:
    //   NONE
    BoolS Initialize( 
                        RFSystemS           rfSysType,      // RF_SYSTEM_DRAGON, RF_SYSTEM_RAVEN, RF_SYSTEM_CARDINAL
                        RFInitializeS       initType,       // RF_INITIALIZE_FULL, RF_INITIALIZE_PARTIAL
                        BoolS               inCalMode,      // True=CalMode, False=VerifyMode
                        RFNominalCalFactorS nomCalFac,      // RF_NOMINAL_CAL_FACTOR_NONE ...
                        FloatS              rfInitDelay,    // Delay after RFInitialize
                        FloatS              dspTimeOut,     // 0.001 sec
                        BoolS               resumeCal,      // True=resume current cal, False=start new cal
                        BoolS               forceFullCal,   // True=FullCal, False=IncrementalCal
                        BoolS               useServiceFFF,  // True=Use the ServiceFFF, False=Use DefaultFFF plus customerFFFs
                        BoolS               useDefaultFFF,  // True=Use the DefaultFFF only, False=Use DefaultFFF plus customerFFFs
                        BoolS               useIncrementalFFF,
                        BoolS               doSerialMeasure,// True=Get one pin at a time from the CalObject, False=multiple pins 
                        BoolS               expandedDatalog,// True=datalog supporting information, False=do not
                        BoolS               dcvTrace,       // True=call trace macros, False= don't call trace macros      
                        BoolS               drvTrace,        // True=setup driver debug tracing, False=turn off drive debug tracing
                        BoolS               useAppsDlog      // True=Use the Apps Datalogger, False= Use DCV Datalogger
                      );

    BoolS Initialize( 
                        RFSystemS           rfSysType,      // RF_SYSTEM_DRAGON, RF_SYSTEM_RAVEN, RF_SYSTEM_CARDINAL
                        RFInitializeS       initType,       // RF_INITIALIZE_FULL, RF_INITIALIZE_PARTIAL
                        BoolS               inCalMode,      // True=CalMode, False=VerifyMode
                        RFNominalCalFactorS nomCalFac,      // RF_NOMINAL_CAL_FACTOR_NONE ...
                        FloatS              rfInitDelay,    // Delay after RFInitialize
                        FloatS              dspTimeOut,     // 0.001 sec
                        BoolS               resumeCal,      // True=resume current cal, False=start new cal
                        BoolS               forceFullCal,   // True=FullCal, False=IncrementalCal
                        BoolS               useServiceFFF,  // True=Use the ServiceFFF, False=Use DefaultFFF plus customerFFFs
                        BoolS               useDefaultFFF,  // True=Use the DefaultFFF only, False=Use DefaultFFF plus customerFFFs
                        BoolS               doSerialMeasure,// True=Get one pin at a time from the CalObject, False=multiple pins 
                        BoolS               expandedDatalog,// True=datalog supporting information, False=do not
                        BoolS               dcvTrace,       // True=call trace macros, False= don't call trace macros      
                        BoolS               drvTrace,        // True=setup driver debug tracing, False=turn off drive debug tracing
                        BoolS               useAppsDlog      // True=Use the Apps Datalogger, False= Use DCV Datalogger
                      );

    // Restored the original U1909 usage signature back for TPRA compatibility with U1909 (U1909-UD20190901)
    BoolS Initialize( 
                        RFSystemS           rfSysType,      // RF_SYSTEM_DRAGON, RF_SYSTEM_RAVEN, RF_SYSTEM_CARDINAL
                        RFInitializeS       initType,       // RF_INITIALIZE_FULL, RF_INITIALIZE_PARTIAL
                        BoolS               inCalMode,      // True=CalMode, False=VerifyMode
                        RFNominalCalFactorS nomCalFac,      // RF_NOMINAL_CAL_FACTOR_NONE ...
                        FloatS              rfInitDelay,    // Delay after RFInitialize
                        FloatS              dspTimeOut,     // 0.001 sec
                        BoolS               resumeCal,      // True=resume current cal, False=start new cal
                        BoolS               forceFullCal,   // True=FullCal, False=IncrementalCal
                        BoolS               useServiceFFF,  // True=Use the ServiceFFF, False=Use DefaultFFF plus customerFFFs
                        BoolS               useDefaultFFF,  // True=Use the DefaultFFF only, False=Use DefaultFFF plus customerFFFs
                        BoolS               doSerialMeasure // True=Get one pin at a time from the CalObject, False=multiple pins        
                      );
} // namespace RFFunctions
