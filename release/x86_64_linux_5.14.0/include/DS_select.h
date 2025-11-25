/*******************************************************************************************************


	Copyright (C) Trillium A Division of LTX 1992. All rights reserved.

	DS_select.h 

	Maintenance Information:
		The entire enVision software system must be recompiled
		whenever their are changes (additions or deletions
		especially) are made to this file or any of the include files
                that are used by this file. This file is included in 
                select_statements.h and enum_names.c only ( at the time of this writing)

	Created: Todd Kemmerling, March 2, 1992
    
        Catagories included below:
        -----------------------

	        SELECT statements that reference Delta Series testers only.


	History:
          2-2-92   TRK  Creation. This file and the sub-files are used to generate
                        the information contained in statement_id.h and the SELECT
                        section of enum_names.c. The reason for breaking this out
                        in this fashion is two fold. First a change of some sort
                        was required for the port to Delta-Series, the second is
                        to eliminate some maintainence. In the past to add a SELECT
                        to enum_names.c you had two edit statement_id.h also, now
                        you only edit this file or one of the sub-files and the
                        changes are reflected in both enum_names.c and statement_id.h
         3-15-93   vas  Added entries for FSU (PPMU) RTLSs and RTTSs
	  7-6-93   vas  Added call back and handler routine names for PPMU RTLSs/RTTSs



********************************************************************************************************/

#ifndef SELECT
#define SELECT(a,b,c,d,e,f)
#endif

	/* 								Callback		TPA-RPC */
	/* Name				Enumeration			for rtls_log		handler */
    
    /* run-time language support (rtls)           */
    /* ------------------------------------------ */
SELECT( "current_ppmu",			CURRENT_PPMU, 		TRUE,	evC_current_ppmu,      	NULL, NULL	)
SELECT( "get_current_ppmu",		GET_CURRENT_PPMU, 	TRUE,	evC_get_current_ppmu,	NULL, NULL	)
SELECT( "measure_voltage_ppmu",		MEASURE_VOLTAGE_PPMU, 	TRUE,	evC_measure_voltage_ppmu,	NULL, NULL	)
SELECT( "test_voltage_ppmu",		TEST_VOLTAGE_PPMU, 	TRUE,	evC_test_voltage_ppmu,	NULL, NULL	)

    /* run-time tester support (rtts)             */
    /* ------------------------------------------ */
SELECT( "tr_current_ppmu",		TR_CURRENT_PPMU, 		FALSE,	NULL,		hndlr_i_ppmu, NULL )
SELECT( "tr_get_current_ppmu",		TR_GET_CURRENT_PPMU, 		FALSE,	NULL,		hndlr_get_i_ppmu, NULL )
SELECT( "ev_measure_voltage_ppmu",	EV_MEASURE_VOLTAGE_PPMU,	FALSE,	NULL,		hndlr_measv_ppmu, NULL )
SELECT( "ev_test_voltage_ppmu",		EV_TEST_VOLTAGE_PPMU, 		FALSE,	NULL,		hndlr_testv_ppmu, NULL )


	/* 								Callback		TPA-RPC */
	/* Name				Enumeration			for rtls_log		handler */
