

 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TITypeLists.hxx                
        VERSION NO.     : 1.74
        FILE CREATED    : 11/29/12 14:31:30
        PREVIOUS DELTA  : 11/02/12 12:01:30
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TITypeLists.hxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TITypeLists.hxx                  ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  dvo   1.1     05/14/01    First releae of TITypeLists          ***/
/***                            enVision program with value 1        ***/
/***  dvo   1.2     05/16/01    Add ActiveController in right spot   ***/
/***  dvo   1.3     05/16/01    Offset lists where ordinal starts    ***/
/***                            with 1 by putting in Dummy strings   ***/
/***  dvo   1.4     06/01/01    Add COBRA head CardType              ***/
/***  dvo   1.5     10/21/01    Change Yokogawa to HS2000            ***/
/***  dvo   1.6     02/11/02    Add CANTIBUMP and STDSOFT card types ***/
/***  dvo   1.7     03/06/02    Add UMC fab FS_UMC                   ***/
/***  dvo   1.8     04/01/02    Fix header doc file name             ***/
/***  dvo   1.9     04/28/02    Add MP4 TestArea                     ***/
/***  dvo   1.10    04/28/02    Add several missing TestAreas        ***/
/***  wbb   1.11    07/29/02    Add FORMFACTOR                       ***/
/***  hho   1.12    01/03/03    Add the following fabsites: SUBCON,  ***/
/***                            FS_FFAB, FS_SFAB, FS_SMIC            ***/
/***  dvo   1.13    02/27/03    Add PopUpMenu support                ***/
/***  dvo   1.14    04/22/03    Eliminate "Area" from remainder of   ***/
/***                            TestArea text values                 ***/
/***  dvo   1.15    12/14/03    Change YokogawaHS2000 to HS2040      ***/
/***  dvo   1.16    02/09/04    Update to new rev TestArea list      ***/
/***  dvo   1.17    02/14/04    Update TestArea to include all new   ***/
/***                            and old values                       ***/
/***  dvo   1.18    03/10/04    Update ProbeCard list                ***/
/***  dvo   1.19    03/17/04    Update TIFabSite and TITestSite lists***/
/***  dvo   1.20    04/06/04    Change NoTest to UnknownTestArea     ***/
/***  wbb   1.21    04/07/04    Add YokogawaHS2040/DeltaEdge         ***/
/***  dvo   1.22    04/09/04    Add TWLotControlEventTypes           ***/
/***  wbb   1.23    04/26/04    Add TWLotControlScreenType           ***/
/***  wbb   1.24    05/02/04    Put back '_' for Yokogawa            ***/
/***                            TWLotControlScreenTypeList to        ***/
/***                            TIScreenTypeList                     ***/
/***  dvo   1.25    05/09/04    Change LOTRESCREEN to RESCREEN       ***/
/***  dvo   1.26    05/14/04    Add OTHER_SCREEN to TIScreenType list***/
/***  dvo   1.27    05/16/04    Add missing commas in TIScreenType   ***/
/***                            and TWLotControlEventType lists      ***/
/***  dvo   1.28    06/08/04    Change LOTABORT to ABORT             ***/
/***  wbb   1.29    08/08/04    Add Multitest9308/9918 handlers      ***/
/***  dvo   1.30    09/12/04    Add DFAB subcon fabs to list         ***/
/***  dvo   1.31    10/12/04    Add new PopUpMenu events for future  ***/
/***  dvo   1.32    11/12/04    Correct TICardTypes and add CHISELTIP***/
/***  dvo   1.33    01/02/05    Add new "_HT" probe card types       ***/
/***  dvo   1.34    01/02/05    Add FS_SMIC8A to TIFabSite list      ***/
/***  dvo   1.35    02/07/05    Add FS_TSMC12 to TIFabSite list      ***/
/***  dvo   1.36    02/27/05    Correct start index of TIScreenType  ***/
/***                            list to integer value 1              ***/
/***  dvo   1.37    03/29/05    Add additional event names for popup ***/
/***                            menu                                 ***/
/***  dvo   1.38    07/07/05    Update OEE event codes with new Popup***/
/***                            values                               ***/
/***  dvo   1.39    08/10/05    Add missing HANDLER_TRANSFER event   ***/
/***  dvo   1.40    09/19/05    Add EvaluationHandler to handler list***/
/***  dvo   1.41    04/26/06    Make event 102 HANDLER_INITIALIZE    ***/
/***  dvo   1.42    04/27/06    Change 102 to T2T_CHECK_BEGIN; Change***/
/***                            HANDLER_INITIALIZE to 103            ***/
/***  dvo   1.43    04/29/06    Corret spelling of MEMBRANE          ***/
/***  dvo   1.44    05/04/06    Add new standard FABSites, CardTypes ***/
/***  dvo   1.45    06/30/06    Add HANDLER_LOADING_UNITS and        ***/
/***                            HANDLER_SORTING_UNITS                ***/
/***  dvo   1.46    08/30/06    Add FS_CSM2 and FS_CSM7              ***/
/***  dvo   1.47    10/04/06    Add OEE events GONE_TO_RETEST_FULL,  ***/
/***                            WAFER_ID_READ_FAIL, and PMI_FAIL     ***/
/***  dvo   1.48    10/04/06    Add OEE events HANDLER_AUTO_RESCREEN,***/
/***                            POPUP_MANAGER_START, DATACHECK_EVENT ***/
/***  dvo   1.49    10/04/06    Add TIOEEHandlerTypeStrList          ***/
/***  dvo   1.50    10/23/06    Add RESCREEN_ALL and FORCE_LC to the ***/
/***                            TIScreenType list                    ***/
/***  dvo   1.51    04/19/07    Add new OEE Events                   ***/
/***  dvo   1.52    10/18/07    Add NO_OUTPUT_MEDIA, TEMPERATURE_    ***/
/***                            STABILIZATION, HANDLER_ALARM_EVENT   ***/
/***                            to Event list                        ***/
/***  dvo   1.53    01/12/08    Add OEE events WAITING_ON_TEST_ENG   ***/
/***                            and WAITING_ON_PRODUCT_ENG           ***/
/***  dvo   1.54    03/26/08    Add LH4, Matrix, LT935, LT9730, and  ***/
/***                            55V8 handler types                   ***/
/***  dvo   1.55    03/27/08    Correct TIOEEHandlerTypeStrList      ***/
/***  dvo   1.56    05/29/08    Add ProgramCheckoutArea TestArea     ***/
/***  dvo   1.57    07/28/08    Change ADVLH4_RS to ADLH4_RS         ***/
/***  dvo   1.58    09/08/08    Change spare event 106 to            ***/
/***                            PROGRAM_END_IDLE_TIME                ***/
/***  dvo   1.59    09/19/08    Add TestSite codes for CLARK (PR/AT) ***/
/***  dvo   1.60    03/02/09    Remove TIOEEPopUpEventTypeStrList;Add***/
/***                            OEE event LOT_LOGPOINT_CHANGE (165)  ***/
/***  dvo   1.61    09/06/09    Add TIFabSiteType FS_SAMSUNG1        ***/
/***  dvo   1.62    09/08/09    Add TICardType POGO                  ***/
/***  dvo   1.63    04/26/10    Add additional TICardTypes           ***/
/***  dvo   1.64    07/16/10    Add more additional TICardTypes, FABs***/
/***  dvo   1.65    07/31/10    Remove TICardType list               ***/
/***  ags   1.66    08/06/10    Add SO3000                           ***/
/***  dvo   1.67    12/06/10    Add PostBurnIn_6                     ***/
/***  dvo   1.68    12/07/10    Add FT6                              ***/
/***  ags   1.69    02/17/10    Add LT9900                           ***/
/***  dvo   1.70    04/07/11    Add FS_RFAB, FS_AIZU, TS_AIZU,       ***/
/***                            TS_SMICAT2, TS_RFAB                  ***/
/***  ags   1.71    04/22/11    Add Tesec 4380                       ***/
/***  phb   1.72    06/27/11    Add Rasco SO2000 and Tesec 4170      ***/
/***  phb   1.73    07/25/11    Add Atrium 55V16, Yokogawa LT935 and ***/
/***                            Pentamaster PM60 handler types       ***/
/***  dvo   1.74    10/29/12    Add all current TS Test Sites and FS ***/
/***                            FAB Sites                            ***/
/***                                                                 ***/
/***********************************************************************/


////////////////////////////////////////////////////////////////////////////////
// These string lists correspond to their associated enums. Any changes to the
// enums must be reflected here.
////////////////////////////////////////////////////////////////////////////////


const char* TILotTypeStrList[] =
{       "DummyLot",
	"UnknownLot", "ProductionLot", "QALot", "EngineeringLot", "DiagnosticLot",
	"" // end marker
};

const char* TIFabSiteTypeStrList[] =
{       "DummyFAB",
        "HFAB",
        "DLOG", "LMOS", "MIHO5", "MIHO6", "HATO", "KTI", "ANAMSC", "DFAB", "KFAB", "DM6FAB", "MIHO8", "SCRZFAB",
        "HIJI", "SUBCON", "FS_FFAB", "FS_SFAB", "FS_SSI", "FS_XFAB", "FS_TUCSON", "DM4FAB", "DM5FAB", "DMOS4", "DMOS5", 
        "FS_SMIC", "FS_SMIC8A", "FS_SMIC12E", 
        "FS_ASMC", "FS_ATC", "FS_JAZZ", "FS_SONY", "FS_CSM7", 
        "FS_UMCI", "FS_UMC", "FS_UMC8J", "FS_UMC8E", "FS_UMC12A", "FS_UMC8AB",
        "TSMC", "FS_TSMCWF2B", "FS_TSMC3", "FS_TSMC4", "FS_TSMC6", "FS_TSMC7", 
        "FS_TSMC9", "FS_TSMC10", "FS_TSMC11", "FS_TSMC12", "FS_TSMC14", "FS_SMICCD", "FS_STMSGP", "FS_CSM2", "FS_SMICTJ",
        "FS_STMICRO", "FS_ELPIDA", "FS_HYNIX", "FS_DISOL", "FS_MIKRO", "FS_SAMSUNG1", "FS_TRIQUINT", "FS_INFIN", "FS_RFAB",
        "FS_CHENGDU", "FS_GFF1", "FS_GFAB6", "FS_GFAB8", "FS_MAINEFAB", "FS_SMICF8", "FS_TOWER", "FS_TSMC1", "FS_TSMC2",
        "FS_TSMC8A", "FS_VANGUARD", "FS_XFAB_GER", "FS_XFAB_MLA",
	"" // end marker
};

// IMPORTANT: any changes to this enum must be reflected in the type list
// TIHandlerType
const char* TIHandlerTypeStrList[] =
{
        "DummyHandlerType",
	"SymTek7936",
	"SymTekKP",
	"HandTest",
	"DeltaFlexRS232",
	"EG2001RS232",
	"MultiTestRS232",
	"SymTekKPRS232",
	"DeltaRFSRS232",
	"TSKAPM90",
	"EG4080",
	"Delta1688RS232",
	"KuwanoRS232",
        "DeltaCastleRS232",
        "DeltaSummitRS232",
        "DeltaEdgeRS232",
        "Yokogawa_HS2040_RS232",
        "Advantest_LH4_RS232",
        "DeltaMatrixRS232",
        "MultiTest9308_RS232",
        "MultiTest9918_RS232",
        "Yokogawa_LT935_RS232", 
        "Yokogawa_LT9730_RS232",
        "Yokogawa_LT9900_RS232",
        "Aetrium_55V8_RS232",
        "Yokogawa_LT833_RS232",
        "TSKActiveController", 
        "EG2001ActiveController",
        "EG4080ActiveController",
        "EGMSP",
        "IPSTIJ",
        "Rasco_SO3000_RS232",
        "Tesec_4380_RS232",
        "Rasco_SO2000_RS232",
        "Tesec_4170_RS232",
        "Pentamaster_PM60_RS232",
        "Aetrium_55V16_RS232",
        "EvaluationHandler",
        "" // end marker
};

// IMPORTANT: These OEE types must stay synchronized with 
// actual Handler List in TITypes.hxx
const char* TIOEEHandlerTypeStrList[] =
{
        "DummyHandlerType",
	"SYMTEK_7936",
	"SYMTEKKP",
	"HandTest",
	"FLEX_RS",
	"EG2001_RS",
	"MT_RS",
	"SYMTEKKP_RS",
	"RFS_RS",
	"TSKAPM90",
	"EG4080",
	"1688_RS",
	"KUWANO_RS",
	"CASTLE_RS",
	"SUMMIT_RS",
        "EDGE_RS",
	"HS2040_RS",
        "ADLH4_RS",
        "MATRIX_RS",
        "MT9308_RS",
        "MT9918_RS",
        "LT935_RS",
        "LT9730_RS",
        "LT9900_RS",
        "AETV8_RS",
	"LT833_RS",
	"TSK_TW",
	"EG2001_TW",
	"EG4080_TW",
	"EGMSP",
	"IPSTIJ",
	"SO3000_RS",
	"TS4380_RS",
	"SO2000_RS",
	"TS4170_RS",
	"PM60_RS",
	"AETV16_RS",
        "EvaluationHandler",
        "" // end marker
};

const char* TITestSiteTypeStrList[] =
{       "TS_DUMMY",
         "TS_TIPI", 
         "TS_HFAB", "TS_EBT", "TS_HIJI", "TS_MIHO", "TS_TITL",
         "TS_HTF", "TS_TIF", "TS_ANAM", "TS_HATO", "TS_KTI", "TS_DFAB", "TS_KFAB",
         "TS_FFAB", "TS_KITS", "TS_SCRZ", "TS_TID", "TS_CLAB", "TS_TIM", "TS_TIMX",
         "TS_TIS", "TS_SUBCON", "TS_ARDENTEC", "TS_FL", "TS_DTF", "TS_ADTFT", 
         "TS_SFAB", "TS_SMIC", "TS_AMKOR", "TS_ADTSGP", "TS_IFX", "TS_TSMC10", 
         "TS_TSMC12", "TS_TSMC14", "TS_TWMCWF2B", "TS_TSMC3", "TS_TSMC4", "TS_TSMC6", 
         "TS_TSMC9", "TS_TSMC11", "TS_UMC12A", "TS_UMC", "TS_UCC8E", "TS_UMC8J", 
         "TS_UMCI", "TS_CSM7", "TS_CSM2", "TS_SMIC12E", "TS_SMICCD", "TS_SMICTJ", "TS_ALLEGRO", 
         "TS_CLARKPR", "TS_CLARKAT", "TS_SAMSUNG1", "TS_RFAB", "TS_AIZU", "TS_SMICAT2",
         "TS_TUCSON", "TS_FCLAB",
	"" // end marker
};

const char* TITestAreaTypeStrList[] =
{       "DummyTestArea",
	"UnknownTestArea", 
        "MULTIPROBE", 
        "MP1", "MP2", "MP3", "MP4", "MP5", "MP6",
        "FT", "FT1", "FT2", "FT3",
        "PreBurnIn", "PreBurnIn_1", "PreBurnIn_2",
        "PostBurnIn", "PostBurnIn_1", "PostBurnin_2", 
        "PreProgrammability", "PostProgrammability", 
        "QA", "QA_1", "QA_2", 
        "Engineering", "Qual", "Characterization", "PreLaser", "PostLaser",

        "MP7", "MP8", "MP9", "MP10", 
        "FT4", "FT5", "FT6",
        "PostBurnIn_3", "PostBurnIn_4", "PostBurnIn_5","PostBurnIn_6",
        "QA_3", "QA_4", "QA_5",
        "QA100Percent_1", "QA100Percent_2", 
        "PostBurnin_1_PDA", "PostBurnin_2_PDA", "PostBurnin_3_PDA", "PostBurnin_4_PDA", "PostBurnin_5_PDA", "PostBurnin_6_PDA", 
        "PostBake_1", "PostBake_2", "PostBake_1_PDA", "PostBake_2_PDA", 

        "ProgramCheckout",

	"" // end marker
};

const char* TIScreenTypeList[] =
{
        "DUMMYSCREEN",
        "UNKNOWNSCREEN",
        "FIRST_PASS",
        "RESCREEN_SPC_FAIL",
        "RESCREEN_AFTER_LOT_CLOSE",
        "RETEST_REJECTS",
        "REJECT_CONFIRMATION",
        "RESCREEN_ALL",
        "FORCE_LC",
        "OTHER_SCREEN",
        ""
};

const char* TIOEEEventTypeStrList[] =
{
        "DummyEvent00",                     /*  0*/
        "PROGRAM_LOAD",                     /*  1*/
        "PROGRAM_LOAD_COMP",                /*  2*/
        "PROGRAM_END",                      /*  3*/
        "OPERATOR_MENU",                    /*  4*/
        "OPERATOR_MENU_END",                /*  5*/
        "ENGINEERING_MENU",                 /*  6*/
        "ENGINEERING_MENU_END",             /*  7*/
        "HANDLER_TIMEOUT",                  /*  8*/
        "HANDLER_RESTART",                  /*  9*/
        "DIAGS_START",                      /* 10*/
        "DIAGS_END",                        /* 11*/
        "HANDLER_TEST_BEGIN",               /* 12*/
        "HANDLER_TEST_END",                 /* 13*/
        "MINI_DIAGS_BEGIN",                 /* 14*/
        "MINI_DIAGS_END",                   /* 15*/
        "OPERATOR_INPUT_BEGIN",             /* 16*/
        "OPERATOR_INPUT_END",               /* 17*/
        "TESTING_BEGIN",                    /* 18*/
        "TESTING_END",                      /* 19*/
        "SPC_MIDLOT_BEGIN",                 /* 20*/
        "SPC_MIDLOT_END",                   /* 21*/
        "SPC_ENDLOT_BEGIN",                 /* 22*/
        "SPC_ENDLOT_END",                   /* 23*/
        "SPC_ROUTINES_BEGIN",               /* 24*/
        "SPC_ROUTINES_END",                 /* 25*/
        "RANDMMENU_BEGIN",                  /* 26*/
        "RANDMMENU_END",                    /* 27*/
        "PROD_CHANGE_BEGIN",                /* 28*/
        "PROD_CHANGE_END",                  /* 29*/
        "PROD_NEW_LOT_BEGIN",               /* 30*/
        "PROD_NEW_LOT_END",                 /* 31*/
        "SPC_RULES_STOP_BEGIN",             /* 32*/
        "SPC_RULES_STOP_END",               /* 33*/
        "ERROR_TRAP_BEGIN",                 /* 34*/
        "ERROR_TRAP_END",                   /* 35*/
        "UNCONFIGURE_TESTHEAD_BEGIN",       /* 36*/
        "UNCONFIGURE_TESTHEAD_END",         /* 37*/
        "PROGRAM_CRASH_BEGIN",              /* 38*/
        "PROGRAM_CRASH_END",                /* 39*/
        "TEST_IN_PROGRESS_BEGIN",           /* 40*/
        "TEST_IN_PROGRESS_END",             /* 41*/
        "HANDLER_INDEX_BEGIN",              /* 42*/
        "HANDLER_INDEX_END",                /* 43*/
        "HANDLER_UNKNOWN_EVENT",            /* 44*/
        "HANDLER_SOAK_EVENT",               /* 45*/
        "HANDLER_OUTPUT_FULL_EVENT",        /* 46*/
        "HANDLER_INPUT_EMPTY_EVENT",        /* 47*/
        "HANDLER_DIAGNOSTICS_EVENT",        /* 48*/
        "HANDLER_INPUT_OFF_EVENT",          /* 49*/
        "HANDLER_SORT_OFF_EVENT",           /* 50*/
        "HANDLER_GUARDBAND_EVENT",          /* 51*/
        "HANDLER_JAM_EVENT",                /* 52*/
        "HANDLER_STOPPED_EVENT",            /* 53*/
        "HANDLER_EMPTY_EVENT",              /* 54*/
        "HANDLER_DOOR_OPEN_EVENT",          /* 55*/
        "HANDLER_OK_EVENT",                 /* 56*/
        "NO_MATERIAL_EVENT",                /* 57*/
        "TESTER_DOWN_EVENT",                /* 58*/
        "DEVICE_SETUP_EVENT",               /* 59*/
        "CHANGE_CONSUMABLES_EVENT",         /* 60*/
        "NO_OPERATOR_EVENT",                /* 61*/
        "SCHEDULED_HANDLER_PM_EVENT",       /* 62*/
        "POWER_DOWN_EVENT",                 /* 63*/
        "UNKNOWN_EVENT",                    /* 64*/
        "HANDLER_COMM_BEGIN",               /* 65*/
        "HANDLER_COMM_END",                 /* 66*/
        "REINSERT_IN_PROGRESS_BEGIN",       /* 67*/
        "REINSERT_IN_PROGRESS_END",         /* 68*/
        "HANDLER_REINSERT_BEGIN",           /* 69*/
        "HANDLER_REINSERT_END",             /* 70*/
        "POP_UP_MENU_BEGIN",                /* 71*/
        "POP_UP_MENU_END",                  /* 72*/
        "OPEN_SEGMENT_BEGIN",               /* 73*/
        "OPEN_SEGMENT_END",                 /* 74*/
        "CLOSE_SEGMENT_BEGIN",              /* 75*/
        "CLOSE_SEGMENT_END",                /* 76*/
        "GOLDEN_UNIT_BEGIN",                /* 77*/
        "GOLDEN_UNIT_END",                  /* 78*/
        "DATA_LOG_BEGIN",                   /* 79*/
        "DATA_LOG_END",                     /* 80*/
        "USER_INIT_BEGIN",                  /* 81*/
        "USER_INIT_END",                    /* 82*/
        "AUTOCAL_BEGIN",                    /* 83*/
        "AUTOCAL_END",                      /* 84*/
        "DIB_DIAGNOSTIC_BEGIN",             /* 85*/
        "DIB_DIAGNOSTIC_END",               /* 86*/
        "CONTACTOR_CLEANING",               /* 87 */
        "NEEDLE_CLEANING",                  /* 88 */
        "CREATE_STEP_MAP",                  /* 89 */
        "ALIGN_WAFER",                      /* 90 */
        "WAFER_ID_READ",                    /* 91 */
        "WAFER_UNLOAD",                     /* 92 */
        "SPC_CHECK_BEGIN",                  /* 93 */
        "SITE_TO_SITE_CHECK",               /* 94 */
        "TESTER_TO_TESTER_CHECK",           /* 95 */
        "FIRST_DIE_PROCESSING",             /* 96 */
        "LAST_WAFER_OF_LOT_COMPLETE",       /* 97 */
        "MAX_TOUCHDOWN",                    /* 98 */
        "TUBE_REMOVED",                     /* 99 */
        "SERVER_NETWORK_DOWN",              /* 100 */
        "PROCESS_ENGINEERING_WORK",         /* 101 */
        "T2T_CHECK_BEGIN",                  /* 102 */
        "HANDLER_INITIALIZE",               /* 103 */
        "HANDLER_AUTO_RESCREEN",            /* 104 */
        "POPUP_MANAGER_STARTUP",            /* 105 */
        "PROGRAM_END_IDLE_TIME",            /* 106 */
        "DATACHECK_EVENT",                  /* 107 */
        "DEVICE_PROGRAM_WORK",              /* 108 */
        "TESTER_ENGINEERING_WORK",          /* 109 */
        "TESTER_SCHEDULED_PM",              /* 110 */
        "TESTER_UNSCHEDULED_PM",            /* 111 */
        "TESTER_HW_UPGRADE",                /* 112 */
        "TESTER_SW_UPGRADE",                /* 113 */
        "TESTER_HANGUP",                    /* 114 */
        "TESTER_OFFLINE",                   /* 115 */
        "LOT_CONTROL_START",                /* 116 */
        "SMS_LOGIN_START",                  /* 117 */
        "SMS_LOGIN_STOP",                   /* 118 */
        "PROBER_SETUP_START",               /* 119 */
        "PROBER_SETUP_END",                 /* 120 */
        "DUT_WONT_PASS_CONT",               /* 121 */
        "DUT_WONT_PASS_PARA",               /* 122 */
        "DUT_WONT_PASS_FUNC",               /* 123 */
        "CONTACTOR_REPAIR",                 /* 124 */
        "CHANGE_CLEANING_DISK",             /* 125 */
        "CHANGE_CHUCK_OR_NEST",             /* 126 */
        "CHANGE_LOADBOARD",                 /* 127 */
        "CHANGE_LN2",                       /* 128 */
        "HANDLER_UNSCHEDULED_PM",           /* 129 */
        "HANDLER_SETUP",                    /* 130 */
        "HANDLER_HW_UPGRADE",               /* 131 */
        "HANDLER_SW_UPGRADE",               /* 132 */
        "HANDLER_HANGUP",                   /* 133 */
        "HANDLER_OFFLINE",                  /* 134 */
        "HANDLER_DOWN_NO_LDBD",             /* 135 */
        "LOADBOARD_REPAIR",                 /* 136 */
        "WAITING_ON_SUPPORT",               /* 137 */
        "HANDLER_DOCKING_PROBLEM",          /* 138 */
        "HANDLER_TRANSFER",                 /* 139 */
        "TESTER_SHUTDOWN",                  /* 140 */
        "HANDLER_SHUTDOWN",                 /* 141 */
        "HANDLER_ENGINEERING_WORK",         /* 142 */
        "WAFER_START",                      /* 143 */
        "WAFER_END",                        /* 144 */
        "WAFER_LOAD_COMPLETE",              /* 145 */
        "WAFER_TESTING_COMPLETE",           /* 146 */
        "PMI_START",                        /* 147 */
        "PROBER_RESTART",                   /* 148 */
        "AUTOZ_BEGIN",                      /* 149 */
        "AUTOZ_END",                        /* 150 */
        "POPUP_MENU_BYPASS",                /* 151 */
        "DATA_MERGE_START",                 /* 152 */
        "DATA_TRANSFER_START",              /* 153 */
        "DATA_MERGE_TRANSFER_END",          /* 154 */
        "HANDLER_LOADING_UNITS",            /* 155 */
        "HANDLER_SORTING_UNITS",            /* 156 */
        "PMI_FAIL",                         /* 157 */
        "WAFER_ID_READ_FAIL",               /* 158 */
        "GONE_TO_RETEST_FULL_EVENT",        /* 159 */
        "NO_OUTPUT_MEDIA",                  /* 160 */
        "TEMPERATURE_STABILIZATION",        /* 161 */
        "HANDLER_ALARM_EVENT",              /* 162 */
        "WAITING_ON_TEST_ENG",              /* 163 */
        "WAITING_ON_PRODUCT_ENG",           /* 164 */
        "LOT_LOGPOINT_CHANGE",              /* 165 */
        "" // end marker
};

const char* TWLotControlEventTypeList[] =
{
        "UNKNOWNLCE",
        "LOTOPEN",
        "RESCREEN",
        "LOTCLOSE",
        "ABORT",
        "PROGRAMEXIT",
        ""
};

