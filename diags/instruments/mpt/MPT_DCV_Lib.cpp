
//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2012 by LTX-Credence, Milpitas, California.                         //
//                                                                                  //
//    Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                                                                                  //
//    LTX-Credence reserves all rights, title and interest with respect to copying, //
//    modification or the distribution of such software programs and associated     //
//    documentation.                                                                //
//                                                                                  //
//////////////////////////////////////////////////////////////////////////////////////
//
// Module: MPT_DCV_Lib.cpp
// Created: September 12, 2012
// Description:
//             MTP code for OnLibraryLoad and OnLibraryUnload.
//
//////////////////////////////////////////////////////////////////////////////////////

#include "check/MPT_BasicTests.h"
#include "check/MPT_RegisterTest.h"
#include "check/MPT_MemoryTest.h"
#include "check/MPT_RefClockTest.h"
#include "check/MPT_DutIoTest.h"
#include "check/MPT_PpmuCurrentForceMeasure.h"
#include "check/MPT_PhaserCheck.h"
#include "common/MPT_PeFaultCheck.h"
#include "common/MPT_CalfileTask.h"
#include "verify/MPT_PatternSupport.h"
#include "common/MPT_PpmuVoltageForce.h"
#include "common/MPT_PpmuVoltageMeasure.h"
#include "common/MPT_PpmuVoltageClamp.h"
#include "common/MPT_PpmuCurrentForce.h"
#include "common/MPT_PpmuCurrentMeasure.h"
#include "common/MPT_PpmuCurrentClamp.h"
#include "common/MPT_BandGapTemp.h"
#include "common/MPT_DacOverlap.h"
#include "common/MPT_DriverImpedance.h"
#include "cal/MPT_VernierSpanCal.h"
#include "cal/MPT_ClockVernierCal.h"
#include "cal/MPT_BitCellAlign.h"
#include "cal/MPT_ClockDividerCal.h"
#include "cal/MPT_DeskewSetup.h"
#include "cal/MPT_DriveAlign.h"
#include "cal/MPT_CompAlign.h"
#include "verify/MPT_FixtureCal.h"
#include "cal/MPT_PipeStageAlign.h"
#include "cal/MPT_DrivePipeMeas.h"
#include "cal/MPT_CalCleanup.h"
#include "check/MPT_ChkMeasureADC.h"
#include "cal/MPT_CalMeasureADC.h"
#include "verify/MPT_VrfMeasureADC.h"
#include "check/MPT_ChkLevels.h"
#include "verify/MPT_VrfLevels.h"
#include "cal/MPT_CalLevels.h"
#include "check/MPT_ClockTest.h"
#include "verify/MPT_TimingChar.h"
#include "verify/MPT_CompAlignVrf.h"
#include "verify/MPT_DiffCompVrf.h"
#include "verify/MPT_PinVernierVrf.h"
#include "verify/MPT_PinVernFuncVrf.h"
#include "verify/MPT_PinVernExtVrf.h"
#include "verify/MPT_OTA_Vrf.h"
#include "verify/MPT_PhaserChar.h"
#include "verify/MPT_PogoResistance.h"


// OnLibraryLoad is intended for registering task classes.
// Each diagnostic library must have an OnLibraryLoad function which is called from the Dispatcher,
// when the library is opened.
extern "C" bool OnLibraryLoad(TaskFactory<LTXC::DCVAPI::DcvTaskBase>& taskFactory)
{
   // ======================================
   // Checker tasks 
   // ======================================   
   taskFactory.Register<MPT_ChipIdTest>         ("MPT_ChipIdTest"        );
   taskFactory.Register<MPT_TemperatureTest>    ("MPT_TemperatureTest"   );
   taskFactory.Register<MPT_PowerMonitorTest>   ("MPT_PowerMonitorTest"  );
   taskFactory.Register<MPT_ClockRegTest>       ("MPT_ClockRegTest"      );
   taskFactory.Register<MPT_XpatSodimmBistTest> ("MPT_XpatSodimmBistTest");
   taskFactory.Register<MPT_MpatSodimmBistTest> ("MPT_MpatSodimmBistTest");   
   taskFactory.Register<MPT_TriggerTest>        ("MPT_TriggerTest"       );
   taskFactory.Register<MPT_AlarmTest>          ("MPT_AlarmTest"         );
   taskFactory.Register<MPT_AlarmCleanup>       ("MPT_AlarmCleanup"      );
   taskFactory.Register<MPT_PeToMpatIoTest>     ("MPT_PeToMpatIoTest"    );
   taskFactory.Register<MPT_PeIoIntLoopTest>    ("MPT_PeIoIntLoopTest"   );
   taskFactory.Register<MPT_PeIoDrToCpLoopTest> ("MPT_PeIoDrToCpLoopTest");   
   taskFactory.Register<MPT_SerdesConnectTest>  ("MPT_SerdesConnectTest" );
   taskFactory.Register<MPT_RegisterTest>       ("MPT_RegisterTest"      );
   taskFactory.Register<MPT_XpatMemoryTest>     ("MPT_XpatMemoryTest"    );
   taskFactory.Register<MPT_MpatMemoryTest>     ("MPT_MpatMemoryTest"    );
   taskFactory.Register<MPT_AuxMemoryTest>      ("MPT_AuxMemoryTest"     );
   taskFactory.Register<MPT_IosMemoryTest>      ("MPT_IosMemoryTest"     );   
   taskFactory.Register<MPT_RefClockTest>       ("MPT_RefClockTest"      );
   taskFactory.Register<MPT_PeFaultCheck>       ("MPT_PeFaultCheck"      );
   taskFactory.Register<MPT_DutIoTest>          ("MPT_DutIoTest"         );
   taskFactory.Register<MPT_CpldToPeTest>       ("MPT_CpldToPeTest"      );
   taskFactory.Register<MPT_PeIntVoltagesTest>  ("MPT_PeIntVoltagesTest" );

   taskFactory.Register<MPT_ChkMeasureADC>      ("MPT_ChkMeasureADC"     );
   taskFactory.Register<MPT_ChkMeasureResistor> ("MPT_ChkMeasureResistor");
   taskFactory.Register<MPT_ChkMeasureVref2>    ("MPT_ChkMeasureVref2"   );

   taskFactory.Register<MPT_PpmuCurrentForceMeasure> ("MPT_PpmuCurrentForceMeasure" );

   taskFactory.Register<MPT_LevelsVIHChk>       ("MPT_LevelsVIHChk"      );
   taskFactory.Register<MPT_LevelsVILChk>       ("MPT_LevelsVILChk"      );
   taskFactory.Register<MPT_LevelsVTTChk>       ("MPT_LevelsVTTChk"      );
   taskFactory.Register<MPT_LevelsANINChk>      ("MPT_LevelsANINChk"     );
   taskFactory.Register<MPT_ComparatorChk>      ("MPT_ComparatorChk"     );
   taskFactory.Register<MPT_BasicTestStartup>   ("MPT_BasicTestStartup"  );
   taskFactory.Register<MPT_BasicTestCleanup>   ("MPT_BasicTestCleanup"  );
   taskFactory.Register<MPT_ClockTest>          ("MPT_ClockTest"  );

   taskFactory.Register<MPT_PhaserCheck>        ("MPT_PhaserCheck");

   // ======================================
   // Cal tasks
   // ======================================   
   taskFactory.Register<MPT_CalMeasureADC>      ("MPT_CalMeasureADC"     );
   taskFactory.Register<MPT_CalMeasureResistor> ("MPT_CalMeasureResistor");

   taskFactory.Register<MPT_LevelsVIHCal>       ("MPT_LevelsVIHCal"	 );
   taskFactory.Register<MPT_LevelsVILCal>       ("MPT_LevelsVILCal"      );
   taskFactory.Register<MPT_LevelsVTTCal>       ("MPT_LevelsVTTCal"      );
   taskFactory.Register<MPT_LevelsANINCal>      ("MPT_LevelsANINCal"     );
   taskFactory.Register<MPT_LevelsCVCal>        ("MPT_LevelsCVCal"       );

   taskFactory.Register<MPT_VernierSpanCal>     ("MPT_VernierSpanCal"    );
   taskFactory.Register<MPT_ClkVernCalCoarse>   ("MPT_ClkVernCalCoarse"  );
   taskFactory.Register<MPT_BitCellAlign>       ("MPT_BitCellAlign"      );
   taskFactory.Register<MPT_ClockDividerCal>    ("MPT_ClockDividerCal"   );
   taskFactory.Register<MPT_ClkVernCalFreq>     ("MPT_ClkVernCalFreq"    );
   taskFactory.Register<MPT_DeskewSetup>        ("MPT_DeskewSetup"       );
   taskFactory.Register<MPT_DriveAlign>         ("MPT_DriveAlign"        );
   taskFactory.Register<MPT_CompAlign>          ("MPT_CompAlign"         );
   taskFactory.Register<MPT_FixtureCal>         ("MPT_FixtureCal"        );
   taskFactory.Register<MPT_PipeStageAlign>     ("MPT_PipeStageAlign"    );
   taskFactory.Register<MPT_DrivePipeMeas>      ("MPT_DrivePipeMeas"     );
   taskFactory.Register<MPT_CalCleanup>         ("MPT_CalCleanup"        );

   // ======================================
   // Verify tasks
   // ======================================   
   taskFactory.Register<MPT_PatNoLB_Setup>      ("MPT_PatNoLB_Setup"     );
   taskFactory.Register<MPT_PatNoLB_Cleanup>    ("MPT_PatNoLB_Cleanup"   );
   taskFactory.Register<MPT_PatNoLB_All0>       ("MPT_PatNoLB_All0"      );
   taskFactory.Register<MPT_PatNoLB_All1>       ("MPT_PatNoLB_All1"      );
   taskFactory.Register<MPT_PatNoLB_Walk0>      ("MPT_PatNoLB_Walk0"     );
   taskFactory.Register<MPT_PatNoLB_Walk1>      ("MPT_PatNoLB_Walk1"     );
   taskFactory.Register<MPT_PatNoLB_Toggle>     ("MPT_PatNoLB_Toggle"    ); 
   taskFactory.Register<MPT_PatNoLB_UserPat>    ("MPT_PatNoLB_UserPat"   );
   taskFactory.Register<MPT_PatNoLB_UserPat2>   ("MPT_PatNoLB_UserPat2"   );
   taskFactory.Register<MPT_PatNoLB_ExecPat>    ("MPT_PatNoLB_ExecPat"   );
   taskFactory.Register<MPT_PatNoLB_UserPat193> ("MPT_PatNoLB_UserPat193");
   taskFactory.Register<MPT_PatNoLB_UserPatTimingBlock>    ("MPT_PatNoLB_UserPatTimingBlock"   );
   taskFactory.Register<MPT_PatNoLB_UserPatVarTiming>      ("MPT_PatNoLB_UserPatVarTiming"     );
   taskFactory.Register<PSM5_MP1_PatternVrf>               ("PSM5_MP1_PatternVrf"   );

   taskFactory.Register<MPT_PatLB_Setup>        ("MPT_PatLB_Setup"       );
   taskFactory.Register<MPT_PatLB_Cleanup>      ("MPT_PatLB_Cleanup"     );
   taskFactory.Register<MPT_PatLB_All0>         ("MPT_PatLB_All0"        );
   taskFactory.Register<MPT_PatLB_All1>         ("MPT_PatLB_All1"        );
   taskFactory.Register<MPT_PatLB_Walk0>        ("MPT_PatLB_Walk0"       );
   taskFactory.Register<MPT_PatLB_Walk1>        ("MPT_PatLB_Walk1"       );
   taskFactory.Register<MPT_PatLB_Walk10Short>  ("MPT_PatLB_Walk10Short" );
   taskFactory.Register<MPT_PatLB_Walk10Long>   ("MPT_PatLB_Walk10Long"  );   
   taskFactory.Register<MPT_PatLB_Toggle>       ("MPT_PatLB_Toggle"      );   

   taskFactory.Register<MPT_FwVrf_Setup>           ("MPT_FwVrf_Setup"          );
   taskFactory.Register<MPT_FwVrf_Cleanup>         ("MPT_FwVrf_Cleanup"        );
   taskFactory.Register<MPT_FwVrf_MinMaxPeriod>    ("MPT_FwVrf_MinMaxPeriod"   );
   taskFactory.Register<MPT_FwVrf_MinMaxRepeat>    ("MPT_FwVrf_MinMaxRepeat"   );
   taskFactory.Register<MPT_FwVrf_MinMaxLoop>      ("MPT_FwVrf_MinMaxLoop"     );  
   taskFactory.Register<MPT_FwVrf_BackToBackLoop>  ("MPT_FwVrf_BackToBackLoop" );
   taskFactory.Register<MPT_FwVrf_BackToBackJump>  ("MPT_FwVrf_BackToBackJump" );
   taskFactory.Register<MPT_FwVrf_SeqSdrDdr>       ("MPT_FwVrf_SeqSdrDdr"      );
   taskFactory.Register<MPT_FwVrf_IosMask>         ("MPT_FwVrf_IosMask"        );
   taskFactory.Register<MPT_FwVrf_HaltFailOpcode>  ("MPT_FwVrf_HaltFailOpcode" );
   taskFactory.Register<MPT_FwVrf_NestedLoops>     ("MPT_FwVrf_NestedLoops"    );
   taskFactory.Register<MPT_FwVrf_MatchLoop>       ("MPT_FwVrf_MatchLoop"      );
   taskFactory.Register<MPT_FwVrf_T0Offset>        ("MPT_FwVrf_T0Offset"       );
   taskFactory.Register<MPT_FwVrf_PinState>        ("MPT_FwVrf_PinState"       );
   taskFactory.Register<MPT_FwVrf_PinMode>         ("MPT_FwVrf_PinMode"        );
   taskFactory.Register<MPT_FwVrf_HaltOpcode>      ("MPT_FwVrf_HaltOpcode"     );
   taskFactory.Register<MPT_FwVrf_HaltOnCount>     ("MPT_FwVrf_HaltOnCount"    );
   taskFactory.Register<MPT_FwVrf_KeepAlive>       ("MPT_FwVrf_KeepAlive"      );   
   taskFactory.Register<MPT_FwVrf_DcmCaptureMap>   ("MPT_FwVrf_DcmCaptureMap"  );
   taskFactory.Register<MPT_FwVrf_MatchLpHaltFail> ("MPT_FwVrf_MatchLpHaltFail");

   taskFactory.Register<MPT_VrfMeasureResistor> ("MPT_VrfMeasureResistor");
   taskFactory.Register<MPT_VrfMeasureADC>      ("MPT_VrfMeasureADC"     );

   taskFactory.Register<MPT_LevelsVIHVrf>       ("MPT_LevelsVIHVrf"      );
   taskFactory.Register<MPT_LevelsVILVrf>       ("MPT_LevelsVILVrf"      );
   taskFactory.Register<MPT_LevelsVTTVrf>       ("MPT_LevelsVTTVrf"      );
   taskFactory.Register<MPT_LevelsANINVrf>      ("MPT_LevelsANINVrf"     );
   taskFactory.Register<MPT_LevelsCVVrf>        ("MPT_LevelsCVVrf"       );
   taskFactory.Register<MPT_DiffCompVrf>        ("MPT_DiffCompVrf"       );

   taskFactory.Register<MPT_PinVernierVrf>      ("MPT_PinVernierVrf"     );
   taskFactory.Register<MPT_PinVernFuncVrf>     ("MPT_PinVernFuncVrf"    );
   taskFactory.Register<MPT_PinVernExtVrf>      ("MPT_PinVernExtVrf"     );
   taskFactory.Register<MPT_OTA_Vrf>            ("MPT_OTA_Vrf"           );

   // ======================================
   // Common tasks
   // ======================================   
   taskFactory.Register<MPT_PpmuVoltageMeasure> ("MPT_PpmuVoltageMeasure"      );
   taskFactory.Register<MPT_PpmuVoltageForce>   ("MPT_PpmuVoltageForce"        );
   taskFactory.Register<MPT_PpmuCurrentMeasure> ("MPT_PpmuCurrentMeasure"      );
   taskFactory.Register<MPT_PpmuCurrentForce>   ("MPT_PpmuCurrentForce"        );
   taskFactory.Register<MPT_PpmuVoltageClamp>   ("MPT_PpmuVoltageClamp"        );
   taskFactory.Register<MPT_PpmuCurrentClamp>   ("MPT_PpmuCurrentClamp"        );
   taskFactory.Register<MPT_CalfileTask>        ("MPT_CalfileTask"             );

   // ======================================

   // ======================================
   // Factory tasks
   // ======================================   
   taskFactory.Register<MPT_BandGapTemp>        ("MPT_BandGapTemp"      );
   taskFactory.Register<MPT_DacOverlap>         ("MPT_DacOverlap"       );
   taskFactory.Register<MPT_DriverImpedance>    ("MPT_DriverImpedance"  );

   //Characterization tasks
   taskFactory.Register<MPT_TimingChar>            ("MPT_TimingChar"           );
   taskFactory.Register<MPT_CompAlignVrf>          ("MPT_CompAlignVrf"         );
   taskFactory.Register<MPT_PhaserChar>            ("MPT_PhaserChar"           );

   taskFactory.Register<MPT_PogoResistance>          ("MPT_PogoResistance"         );
 
   // ======================================
   return true;
}

// OnLibraryUnload is optional.
extern "C" bool OnLibraryUnload()
{
  return true;
}
