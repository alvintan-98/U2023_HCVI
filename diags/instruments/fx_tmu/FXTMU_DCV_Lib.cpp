
//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2015-2015 by LTX-Credence, Milpitas, California.                    //
//                                                                                  //
//    Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                                                                                  //
//    LTX-Credence reserves all rights, title and interest with respect to copying, //
//    modification or the distribution of such software programs and associated     //
//    documentation.                                                                //
//                                                                                  //
//////////////////////////////////////////////////////////////////////////////////////
//
// Module: FXTMU_DCV_Lib.cpp
// Description:
//             code for OnLibraryLoad and OnLibraryUnload.
//
//////////////////////////////////////////////////////////////////////////////////////

// List selected Envision header files first:  they do not respect the various
// Unison namespace names.

#include "check/fxtmu_check_wrappers.h"
#include "check/VcoPreCal.h"
#include "cal/fxtmu_cal_wrappers.h"
#include "verify/fxtmu_vrf_wrappers.h"

// OnLibraryLoad is intended for registering task classes.
// Each diagnostic library must have an OnLibraryLoad function which is called from the Dispatcher,
// when the library is opened.
extern "C" bool OnLibraryLoad(TaskFactory<LTXC::DCVAPI::DcvTaskBase>& taskFactory)
{
	// ======================================
	// Checker tasks 
	// ======================================   
	taskFactory.Register<FxtmuCheckSetup>             ("FxtmuCheckSetup"            );
	taskFactory.Register<VcoPreCal>                   ("VcoPreCal"                  );
	taskFactory.Register<Fxtmu_period_chk>            ("Fxtmu_period_chk"           );
	taskFactory.Register<Tmbdfx_Eeprom_Chk>           ("Tmbdfx_Eeprom_Chk"          );
	taskFactory.Register<TmbdfxBoardIdChk>            ("TmbdfxBoardIdChk"           );
	taskFactory.Register<TmbdfxTemperatureChk>        ("TmbdfxTemperatureChk"       );
	taskFactory.Register<TmbdfxRegisterChk>           ("TmbdfxRegisterChk"          );
	taskFactory.Register<TmuImpedanceTestChk>         ("TmuImpedanceTestChk"        );
	taskFactory.Register<TmbdfxScopeStartMuxChk>      ("TmbdfxScopeStartMuxChk"     );
	taskFactory.Register<TmbdfxScopeStopMuxChk>       ("TmbdfxScopeStopMuxChk"      );
	taskFactory.Register<TmbdfxScopeTriggerMuxChk>    ("TmbdfxScopeTriggerMuxChk"   );
	taskFactory.Register<TmbdfxScopeSyncBusChk>       ("TmbdfxScopeSyncBusChk"      );
	taskFactory.Register<TmbdfxScopePecStartMuxChk>   ("TmbdfxScopePecStartMuxChk"  );
	taskFactory.Register<TmbdfxScopePecStopMuxChk>    ("TmbdfxScopePecStopMuxChk"   );
	taskFactory.Register<TmbdfxScopePecTriggerMuxChk> ("TmbdfxScopePecTriggerMuxChk");
	taskFactory.Register<FxtmuCheckCleanup>           ("FxtmuCheckCleanup"          );
	taskFactory.Register<TmbdfxRefClkFreqChk>         ("TmbdfxRefClkFreqChk"        );
	taskFactory.Register<TmbdOpenCircuitTestChk>      ("TmbdOpenCircuitTestChk"     );
	taskFactory.Register<TmbdfxDataBusChk>            ("TmbdfxDataBusChk"           );
	taskFactory.Register<TmuPulseWidthTestChk>        ("TmuPulseWidthTestChk"       );
	taskFactory.Register<FxtmuIDchk>                  ("FxtmuIDchk"                 );
	taskFactory.Register<FxtmuPulseWidthChk>          ("FxtmuPulseWidthChk"         );
	taskFactory.Register<FxtmuDelaySshotChk>          ("FxtmuDelaySshotChk"         );
	taskFactory.Register<FxtmuMultiTMUChk>            ("FxtmuMultiTMUChk"           );
	taskFactory.Register<FxtmuFrequencyChk>           ("FxtmuFrequencyChk"          );
	taskFactory.Register<FxtmuDutyCycleChk>           ("FxtmuDutyCycleChk"          );
	taskFactory.Register<TmbdProtectionClampChk>      ("TmbdProtectionClampChk"     );
	taskFactory.Register<TmbdRiseFallTimeChk>         ("TmbdRiseFallTimeChk"        );
	taskFactory.Register<TmpHysteresisChk>         	  ("TmpHysteresisChk"           );
	taskFactory.Register<TmbdBurstReadChk>            ("TmbdBurstReadChk"           );
	taskFactory.Register<TmbdStreamingDataChk>        ("TmbdStreamingDataChk"       );
	taskFactory.Register<TmpAutoRetrigChk>            ("TmpAutoRetrigChk"           );
	taskFactory.Register<TmpEventSkipChk>             ("TmpEventSkipChk"            );
	taskFactory.Register<Tmbdfx_SyncBusChk>           ("Tmbdfx_SyncBusChk"          );
	taskFactory.Register<TmbdGlobalClkChk>            ("TmbdGlobalClkChk"           );
	taskFactory.Register<TmbdScopeControlChk>         ("TmbdScopeControlChk"        );
	taskFactory.Register<TmbdConnectivityChk>         ("TmbdConnectivityChk"        );
	taskFactory.Register<TmbdTrigConnectivityChk>     ("TmbdTrigConnectivityChk"    );
	taskFactory.Register<TmbdFrequencyChk>            ("TmbdFrequencyChk"           );
	taskFactory.Register<TmbdPeriodChk>               ("TmbdPeriodChk"              );
	taskFactory.Register<TmbdDutyCycleChk>            ("TmbdDutyCycleChk"           );
	taskFactory.Register<FxtmbdDutIOChk>         	  ("FxtmbdDutIOChk"             );
	// ======================================
	// Calibration tasks
	// ======================================
	taskFactory.Register<FxtmuCalSetup>               ("FxtmuCalSetup"              );
	taskFactory.Register<FxtmuTimingCal>              ("FxtmuTimingCal"             );
	taskFactory.Register<FxtmuDCCal>                  ("FxtmuDCCal"                 );
	taskFactory.Register<FxtmuCalCleanup>             ("FxtmuCalCleanup"            );
	// ======================================
	// Verify tasks
	// ======================================
	taskFactory.Register<FxtmuVrfSetup>               ("FxtmuVrfSetup"              );
	taskFactory.Register<FxtmuTimingVrf>              ("FxtmuTimingVrf"             );
	taskFactory.Register<FxtmuDCVrf>                  ("FxtmuDCVrf"                 );
	taskFactory.Register<FxtmuVrfCleanup>             ("FxtmuVrfCleanup"            );

	return true;
}

// OnLibraryUnload is optional.
extern "C" bool OnLibraryUnload()
{
  evm_BaseMidData::squeeze(); // SPR169847 - lower MidTable index to an empty index
  return true;
}

