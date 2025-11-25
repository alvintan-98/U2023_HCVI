//
//*******************************************************************
//
//	DiagCommonValues.h
//
//-------------------------------------------------------------------
//
// Copyright (C) 2006 Credence Systems Corporation
//
//_____________________________________________________________________________
//

#if !defined( __DIAG_COMMON_VALUES_H__ )
#define __DIAG_COMMON_VALUES_H__

#include "dcInterfaceDef.h"

namespace CSC {
    namespace Diag {

	const unsigned int diagTRACE_TERSE    = keDCTRACE_TERSE;

	const unsigned int diagTRACE_MODERATE  = keDCTRACE_MODERATE | diagTRACE_TERSE;

	const unsigned int diagTRACE_EXPANDED  = keDCTRACE_EXPANDED  | diagTRACE_MODERATE;

	const unsigned int diagTRACE_VERBOSE  = keDCTRACE_VERBOSE | diagTRACE_EXPANDED;

	const int DISP_HILIMIT_FLAG = 0x2;
	const int DISP_LOWLIMIT_FLAG = 0x1;
	const int DISP_LIMIT_FLAG = DISP_HILIMIT_FLAG | DISP_LOWLIMIT_FLAG; 

	const double NO_CALIBRATION_ERROR_MULTIPLIER    = 3.5; //what value??

	enum teDatalogLevel {
	    keDatalogNone,
	    keDatalogFail,
	    keDatalogPass,
	    keDatalogAll,
	};

	enum  teDiagResult{ keCalDiagPass,    
			    keCalDiagFail,    
			    keCalDiagAborted,
			    keCalDiagNone,

			    keDiagErrorCode_Last
	};

	enum teUseCalValues {keUseCalNo, keUseCalYes, keUseCalAuto};

	enum  teTraceLevel {MODERATE,EXPANDED,VERBOSE};

	enum  teDisplayLevel {DISPLAY_OFF, DISPLAY_FAILS, DISPLAY_ALL};

	enum  tePause {PAUSE_NONE,PAUSE_ON_FAIL,PAUSE_ON_EVERY};

	enum  teScopeLoop {LOOP_OFF,LOOP_ON_FAIL,LOOP_ON_EVERY};

	enum  teTestDetail {QUICK,
			    eQuick = QUICK,
			    STANDARD,
			    eStandard = STANDARD,
			    EXHAUSTIVE,
			    eDetailed = EXHAUSTIVE};

	enum  teGuardBand { ONEHUNDRED_PERCENT,
			    ONEHUNDRED_TWENTY_PERCENT,
			    ONEHUNDRED_FIFTY_PERCENT };


    } // namespace Diag
} // namespace CSC

#endif // __DIAG_COMMON_VALUES_H__
