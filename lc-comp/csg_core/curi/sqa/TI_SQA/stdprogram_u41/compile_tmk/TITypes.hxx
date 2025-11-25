

 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TITypes.hxx                
        VERSION NO.     : 1.88
        FILE CREATED    : 11/29/12 14:31:30
        PREVIOUS DELTA  : 11/02/12 12:01:30
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TITypes.hxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TITypes.hxx                      ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***        1.1     05/14/01    First releae of TITypes;             ***/
/***                05/14/01    Move inline enum type functions to   ***/
/***                            TITypes.hxx                          ***/
/***  dvo   1.2     05/16/01    Start types that are imported into   ***/
/***                            enVision program with value 1        ***/
/***  dvo   1.3     05/16/01    Add ActiveController in right spot   ***/
/***  dvo   1.4     06/01/01    Add COBRA head CardType              ***/
/***  dvo   1.5     06/01/01    Add last_TICardType back in          ***/
/***  dvo   1.6     10/21/01    Change Yokogawa to HS2000            ***/
/***  dvo   1.7     02/11/02    Add CANTIBUMP and STDSOFT card types ***/
/***  dvo   1.8     02/11/02    Change COBRAHEAD to COBRA            ***/
/***  dvo   1.9     03/06/02    Add UMC fab FS_UMC                   ***/
/***  dvo   1.10    04/01/02    Fix header doc file name             ***/
/***  dvo   1.11    04/28/02    Add MP4 TestArea                     ***/
/***  dvo   1.12    04/28/02    Add several missing TestAreas        ***/
/***  wbb   1.13    07/29/02    Add FORMFACTOR                       ***/
/***  hho   1.14    01/03/03    Add the following fabsites: SUBCON,  ***/
/***                            FS_FFAB, FS_SFAB, FS_SMIC            ***/
/***  dvo   1.15    08/25/03    Remove Area from PreLaser/PostLaser  ***/
/***  dvo   1.16    12/14/03    Change YokogawaHS2000 to HS2040      ***/
/***  dvo   1.17    02/09/04    Update to new rev TestArea list      ***/
/***  dvo   1.18    02/14/04    Update TestArea to include all new   ***/
/***                            and old values                       ***/
/***  msh   1.19    02/17/04    Add muliptle-inclusion guard.        ***/
/***  dvo   1.20    03/10/04    Update ProbeCard list                ***/
/***  dvo   1.21    03/17/04    Update TIFabSite and TITestSite lists***/
/***  dvo   1.22    04/06/04    Change NoTest to UnknownTestArea     ***/
/***  wbb   1.23    04/07/04    add DeltaEdge and YokogawaHS2040     ***/
/***  dvo   1.24    04/09/04    Add TWLotControlEventTypes; Add new  ***/
/***                            routine PositionInList to get an ord ***/
/***                            value from the equivalent string     ***/
/***  wbb   1.25    04/26/04    Add TWLotControlScreenType           ***/
/***  wbb   1.26    05/02/04    Change TWLotControlScreenType to     ***/
/***                            TIScreenType. Put back '_' for Yoko  ***/
/***  wbb   1.27    05/02/04    Adjust last_TIScreenType             ***/
/***  dvo   1.28    05/09/04    Change LOTRESCREEN to RESCREEN       ***/
/***  dvo   1.29    05/14/04    Add OTHER_SCREEN to TIScreenType list***/
/***  dvo   1.30    06/08/04    Change LOTABORT to ABORT             ***/
/***  wbb   1.31    08/08/04    Add Multitest9308/9918               ***/
/***  dvo   1.32    09/12/04    Add DFAB subcon fabs to list         ***/
/***  dvo   1.33    10/12/04    Add new PopUpMenu events for future  ***/
/***  dvo   1.34    11/12/04    Add EnumStrListLen                   ***/
/***  dvo   1.35    11/12/04    Correct TICardTypes and add CHISELTIP***/
/***  dvo   1.36    12/14/04    Correct return val of EnumStrListLen ***/
/***  dvo   1.37    01/02/05    Add new "_HT" probe card types       ***/
/***  dvo   1.38    01/02/05    Add FS_SMIC8A to TIFabSite list      ***/
/***  dvo   1.39    02/07/05    Add FS_TSMC12 to TIFabSite list      ***/
/***  dvo   1.40    02/27/05    Correct start index of TIScreenType  ***/
/***                            list to integer value 1              ***/
/***  dvo   1.41    03/29/05    Add additional event names for popup ***/
/***                            menu                                 ***/
/***  dvo   1.42    07/07/05    Update OEE event codes with new Popup***/
/***                            values                               ***/
/***  dvo   1.43    08/10/05    Add missing HANDLER_TRANSFER event   ***/
/***  dvo   1.44    09/19/05    Add EvaluationHandler to handler list***/
/***  dvo   1.45    01/27/05    Add FS_SMIC12E, FS_TSMC14            ***/
/***  dvo   1.46    01/27/06    Add FS_TSMC7                         ***/
/***  dvo   1.47    04/26/06    Make event 102 HANDLER_INITIALIZE    ***/
/***  dvo   1.48    04/27/06    Change 102 to T2T_CHECK_BEGIN; Change***/
/***                            HANDLER_INITIALIZE to 103            ***/
/***  dvo   1.49    04/29/06    Correct spelling of MEMBRANE         ***/
/***  dvo   1.50    05/04/06    Add new standard FABSites, CardTypes ***/
/***  dvo   1.51    06/30/06    Add HANDLER_LOADING_UNITS and        ***/
/***                            HANDLER_SORTING_UNITS                ***/
/***  dvo   1.52    08/30/06    Add FS_CSM2 and FS_CSM7              ***/
/***  dvo   1.53    10/04/06    Add OEE events GONE_TO_RETEST_FULL,  ***/
/***                            WAFER_ID_READ_FAIL, and PMI_FAIL     ***/
/***  dvo   1.54    10/04/06    Add OEE events HANDLER_AUTO_RESCREEN,***/
/***                            POPUP_MANAGER_START, DATACHECK_EVENT ***/
/***  dvo   1.55    10/23/06    Add RESCREEN_ALL and FORCE_LC to the ***/
/***                            TIScreenType list                    ***/
/***  dvo   1.56    04/19/07    Add new OEE Events                   ***/
/***  dvo   1.57    10/18/07    Add NO_OUTPUT_MEDIA, TEMPERATURE_    ***/
/***                            STABILIZATION, HANDLER_ALARM_EVENT   ***/
/***                            to Event list                        ***/
/***  dvo   1.58    01/12/08    Add OEE events WAITING_ON_TEST_ENG   ***/
/***                            and WAITING_ON_PRODUCT_ENG           ***/
/***  dvo   1.59    03/26/08    Add LH4, Matrix, LT935, LT9730, and  ***/
/***                            55V8 handler types                   ***/
/***  dvo   1.60    03/26/08    Add missing last_TIHandlerType       ***/
/***  dvo   1.61    05/29/08    Add ProgramCheckoutArea TestArea     ***/
/***  dvo   1.62    09/08/08    Change spare event 106 to            ***/
/***                            PROGRAM_END_IDLE_TIME                ***/
/***  dvo   1.63    09/19/08    Add TestSite codes for CLARK (PR/AT) ***/
/***  dvo   1.64    01/10/09    Add MaxSiteByHandler list            ***/
/***  dvo   1.65    02/17/09    Add placeholder in MaxSiteByHandler  ***/
/***                            for 0th value, since no handler is 0 ***/
/***  dvo   1.66    03/02/09    Add OEE event LOT_LOGPOINT_CHANGE    ***/
/***  hho   1.67    09/03/09    Add TIFabSiteType FS_SAMSUNG1        ***/
/***  dvo   1.68    09/08/09    Add TICardType POGO                  ***/
/***  dvo   1.69    02/28/10    Changes to support new HandlerDriver ***/
/***                            classes                              ***/
/***  dvo   1.70    03/22/10    Change SPCRules into records with    ***/
/***                            more information                     ***/
/***  dvo   1.71    04/06/10    Add missing TestSPC rules; Increase  ***/
/***                            MAXHANDLERBIN to support GTR/GTS     ***/
/***  dvo   1.72    04/26/10    Add additional TICardTypes           ***/
/***  dvo   1.73    07/16/10    Add more additional TICardTypes, FABs***/
/***  dvo   1.74    07/28/10    Add hooks to skip Rule 10            ***/
/***  dvo   1.75    07/31/10    Remove TICardType list               ***/
/***  ags   1.76    08/06/10    Add SO3000                           ***/
/***  dvo   1.77    12/06/10    Add PostBurnIn_6                     ***/
/***  dvo   1.78    12/07/10    Add FT6                              ***/
/***  ags   1.79    02/17/11    Add LT9900                           ***/
/***  dvo   1.80    04/07/11    Add FS_RFAB, FS_AIZU, TS_AIZU,       ***/
/***                            TS_SMICAT2, TS_RFAB                  ***/
/***  ags   1.81    04/22/11    Add Tesec 4380                       ***/
/***  dvo   1.82    06/23/11    Change TestSPC Rule 22A from SPC to  ***/
/***                            Cal; Add TestSPC Rules 22D, 22E, 22F,***/
/***                            22G, 23E, 23F, 37A, 37B, 38          ***/
/***  phb   1.83    06/27/11    Add Rasco SO2000 and Tesec 4170      ***/
/***  phb   1.83    07/12/11    Change #sites for Tesec 4170 to 16   ***/
/***  phb   1.84    07/25/11    Add Atrium 55V16, Yokogawa LT935 and ***/
/***                            Pentamaster PM60 handler types       ***/
/***  dvo   1.85    07/06/12    Add case insensitive versions of     ***/
/***                            IsInList and PositionInList          ***/
/***  dvo   1.86    07/20/12    Unison integration                   ***/
/***  dvo   1.87    10/29/12    Add all current TS Test Sites and FS ***/
/***                            FAB Sites                            ***/
/***                                                                 ***/
/***********************************************************************/


#if !defined(_TITYPES_HXX_)
#define _TITYPES_HXX_

#include <string.h>

////////////////////////////////////////////////////////////////////////////////
// These enums correspond to their associated string lists. Any changes to the
// enums must be reflected in the string lists.
////////////////////////////////////////////////////////////////////////////////

enum TILot
{
    UnknownLot = 1, 
    ProductionLot, QALot, EngineeringLot, DiagnosticLot,
    last_TILot,
    FirstTILotType     = ProductionLot,
    LastTILotType      = last_TILot-1
};

enum TIFabSiteType
{
    HFAB = 1,
    DLOG, LMOS, MIHO5, MIHO6, HATO, KTI, ANAMSC, DFAB, KFAB, DM6FAB, MIHO8, SCRZFAB,
    HIJI, SUBCON, FS_FFAB, FS_SFAB, FS_SSI, FS_XFAB, FS_TUCSON, DM4FAB, DM5FAB, DMOS4, DMOS5, 
    FS_SMIC, FS_SMIC8A, FS_SMIC12E, 
    FS_ASMC, FS_ATC, FS_JAZZ, FS_SONY, FS_CSM7, 
    FS_UMCI, FS_UMC, FS_UMC8J, FS_UMC8E, FS_UMC12A, FS_UMC8AB,
    TSMC, FS_TSMCWF2B, FS_TSMC3, FS_TSMC4, FS_TSMC6, FS_TSMC7, 
    FS_TSMC9, FS_TSMC10, FS_TSMC11, FS_TSMC12, FS_TSMC14, FS_SMICCD, FS_STMSGP, FS_CSM2, FS_SMICTJ,
    FS_STMICRO, FS_ELPIDA, FS_HYNIX, FS_DISOL, FS_MIKRO, FS_SAMSUNG1, FS_TRIQUINT, FS_INFIN, FS_RFAB,
    FS_CHENGDU, FS_GFF1, FS_GFAB6, FS_GFAB8, FS_MAINEFAB, FS_SMICF8, FS_TOWER, FS_TSMC1, FS_TSMC2, 
    FS_TSMC8A, FS_VANGUARD, FS_XFAB_GER, FS_XFAB_MLA,
    last_TIFabSiteType,

    FirstTIFabSite     = HFAB,
    LastTIFabSite      = last_TIFabSiteType-1
};

enum GTMode
{
    GTRMode = 1,
    GTVRMode= 2,
    GTSMode = 3
};
    

const bool Rule10NO = false;
const bool Rule10YES = true;

const int     TI_MAX_SITES = 16;
const int     MAX_SITE_PLUSONE          = TI_MAX_SITES + 1;
const int     HANDLERSTRSIZE = 1024;   // bytes
const int     AMBIENT_TEMP = 25;
const int     MAXHARDBIN = 99;
const int     BINSIZE = MAXHARDBIN+1;
const int     MAXHANDLERBIN = 104;                // MAX HANDLER BINS; Some handlers to go 102; UNTESTED GTR/GTVR/GTS to 103, UNEXPECTED GTR/GTVR/GTS to 104
const int     HANDLERBINSIZE = MAXHANDLERBIN+1;   // HANDLER BIN ARRAY SIZE
const int     HANDLERINSERTWAIT = 700000;   //us
const int     HANDLERBADMSGWAIT = 500000;   // us
const int     HANDLERMAXRETRIES = 5;
const int     SOCKETSETTLINGDLY = 100000;   // us

enum TIHandlerType
{
	SymTek7936 = 1,
	SymTekKP,
	HandTest,
	DeltaFlexRS232,
	EG2001RS232,
	MultiTestRS232,
	SymTekKPRS232,
	DeltaRFSRS232,
	TSKAPM90,
	EG4080,
	Delta1688RS232,
	KuwanoRS232,
        DeltaCastleRS232,
        DeltaSummitRS232,
        DeltaEdgeRS232,
        Yokogawa_HS2040_RS232,
        Advantest_LH4_RS232,
        DeltaMatrixRS232,
        MultiTest9308_RS232,
        MultiTest9918_RS232,
        Yokogawa_LT935_RS232, 
        Yokogawa_LT9730_RS232,
        Yokogawa_LT9900_RS232,
        Aetrium_55V8_RS232, 
	Yokogawa_LT833_RS232,
        TSKActiveController, 
        EG2001ActiveController,
        EG4080ActiveController,
        EGMSP,
        IPSTIJ,
        Rasco_SO3000_RS232,
        Tesec_4380_RS232,
        Rasco_SO2000_RS232,
        Tesec_4170_RS232,
        Pentamaster_PM60_RS232,
        Aetrium_55V16_RS232,
        EvaluationHandler, 

        last_TIHandlerType
};

/* MUST MATCH order of TIHandlerType enum list above */
const int MaxSitesByHandler[last_TIHandlerType+1]= { 0,                  //Placeholder for 0th position
                                                     1,                  //SymTek7936
                                                     1,                  //SymTekKP
                                                    16,                  //HandTest
                                                     4,                  //DeltaFlexRS232
                                                     4,                  //EG2001RS232
                                                     1,                  //MultiTestRS232
                                                     1,                  //SymTekKPRS232
                                                     4,                  //DeltaRFSRS232
                                                    16,                  //TSKAPM90
                                                    16,                  //EG4080
                                                     1,                  //Delta1688RS232
                                                     1,                  //KuwanoRS232
                                                    16,                  //DeltaCastleRS232,
                                                     1,                  //DeltaSummitRS232,
                                                    16,                  //DeltaEdgeRS232,
                                                     4,                  //Yokogawa_HS2040_RS232,
                                                    16,                  //Advantest_LH4_RS232,
                                                    16,                  //DeltaMatrixRS232,
                                                     4,                  //MultiTest9308_RS232,
                                                     8,                  //MultiTest9918_RS232,
                                                     2,                  //Yokogawa_LT935_RS232, 
                                                     4,                  //Yokogawa_LT9730_RS232,
                                                     8,                  //Yokogawa_LT9900_RS232,
                                                     8,                  //Aetrium_55V8_RS232, 
                                                     1,                  //Yokogawa_LT833_RS232,
                                                    16,                  //TSKActiveController, 
                                                    16,                  //EG2001ActiveController,
                                                    16,                  //EG4080ActiveController,
                                                     1,                  //EGMSP,
                                                     1,                  //IPSTIJ,
                                                    16,                  //Rasco_SO3000_RS232,
                                                    31,                  //Tesec_4380_RS232,
                                                    16,                  //Rasco_SO2000_RS232,
                                                    16,                  //Tesec_4170_RS232,
                                                     2,                  //Pentamaster_PM60_RS232,
                                                     8,                  //Aetrium_55V16_RS232, 
                                                     8,                  //EvaluationHandler, 

                                                     1                   //last_TIHandlerType
                                                  };


enum TITestSiteType
{

    TS_TIPI = 1, 
    TS_HFAB, TS_EBT, TS_HIJI, TS_MIHO, TS_TITL,
    TS_HTF, TS_TIF, TS_ANAM, TS_HATO, TS_KTI, TS_DFAB, TS_KFAB,
    TS_FFAB, TS_KITS, TS_SCRZ, TS_TID, TS_CLAB, TS_TIM, TS_TIMX,
    TS_TIS, TS_SUBCON, TS_ARDENTEC, TS_FL, TS_DTF, TS_ADTFT, 
    TS_SFAB, TS_SMIC, TS_AMKOR, TS_ADTSGP, TS_IFX, TS_TSMC10, 
    TS_TSMC12, TS_TSMC14, TS_TWMCWF2B, TS_TSMC3, TS_TSMC4, TS_TSMC6, 
    TS_TSMC9, TS_TSMC11, TS_UMC12A, TS_UMC, TS_UCC8E, TS_UMC8J, 
    TS_UMCI, TS_CSM7, TS_CSM2, TS_SMIC12E, TS_SMICCD, TS_SMICTJ, TS_ALLEGRO, 
    TS_CLARKPR, TS_CLARKAT, TS_SAMSUNG1, TS_RFAB, TS_AIZU, TS_SMICAT2,
    TS_TUCSON, TS_FCLAB, 
    last_TITestSite // end marker
};

enum TITestAreaType
{
        UnknownTestArea = 1, 
        MULTIPROBE, 
        MP1, MP2, MP3, MP4,MP5,MP6,
        FT, FT1, FT2, FT3,
        PreBurnIn, PreBurnIn_1, PreBurnIn_2,
        PostBurnIn, PostBurnIn_1, PostBurnin_2, 
        PreProgrammability, PostProgrammability, 
        QA, QA_1, QA_2, 
        Engineering, Qual, Characterization, PreLaser, PostLaser,

        MP7,MP8,MP9,MP10, 
        FT4, FT5, FT6, 
        PostBurnIn_3, PostBurnIn_4, PostBurnIn_5, PostBurnIn_6,
        QA_3, QA_4, QA_5,
        QA100Percent_1,QA100Percent_2, 
        PostBurnin_1_PDA, PostBurnin_2_PDA, PostBurnin_3_PDA, PostBurnin_4_PDA, PostBurnin_5_PDA, PostBurnin_6_PDA, 
        PostBake_1, PostBake_2, PostBake_1_PDA, PostBake_2_PDA, 

        ProgramCheckout,

	last_TITestArea // end marker

};

enum TIScreenType { UNKNOWNSCREEN = 1, 
                    FIRST_PASS, 
                    RESCREEN_SPC_FAIL, 
                    RESCREEN_AFTER_LOT_CLOSE, 
                    RETEST_REJECTS, 
                    REJECT_CONFIRMATION, 
                    RESCREEN_ALL,
                    FORCE_LC,
                    OTHER_SCREEN, 
                    last_TIScreenType };


enum TIOEEEventType
{
     DummyEvent00,                   /*  0 */
     PROGRAM_LOAD,                   /*  1 */
     PROGRAM_LOAD_COMP,              /*  2 */
     PROGRAM_END,                    /*  3 */
     OPERATOR_MENU,                  /*  4 */
     OPERATOR_MENU_END,              /*  5 */
     ENGINEERING_MENU,               /*  6 */
     ENGINEERING_MENU_END,           /*  7 */
     HANDLER_TIMEOUT,                /*  8 */
     HANDLER_RESTART,                /*  9 */
     DIAGS_START,                    /* 10 */
     DIAGS_END,                      /* 11 */
     HANDLER_TEST_BEGIN,             /* 12 */
     HANDLER_TEST_END,               /* 13 */
     MINI_DIAGS_BEGIN,               /* 14 */
     MINI_DIAGS_END,                 /* 15 */
     OPERATOR_INPUT_BEGIN,           /* 16 */
     OPERATOR_INPUT_END,             /* 17 */
     TESTING_BEGIN,                  /* 18 */
     TESTING_END,                    /* 19 */
     SPC_MIDLOT_BEGIN,               /* 20 */
     SPC_MIDLOT_END,                 /* 21 */
     SPC_ENDLOT_BEGIN,               /* 22 */
     SPC_ENDLOT_END,                 /* 23 */
     SPC_ROUTINES_BEGIN,             /* 24 */
     SPC_ROUTINES_END,               /* 25 */
     RANDMMENU_BEGIN,                /* 26 */
     RANDMMENU_END,                  /* 27 */
     PROD_CHANGE_BEGIN,              /* 28 */
     PROD_CHANGE_END,                /* 29 */
     PROD_NEW_LOT_BEGIN,             /* 30 */
     PROD_NEW_LOT_END,               /* 31 */
     SPC_RULES_STOP_BEGIN,           /* 32 */
     SPC_RULES_STOP_END,             /* 33 */
     ERROR_TRAP_BEGIN,               /* 34 */
     ERROR_TRAP_END,                 /* 35 */
     UNCONFIGURE_TESTHEAD_BEGIN,     /* 36 */
     UNCONFIGURE_TESTHEAD_END,       /* 37 */
     PROGRAM_CRASH_BEGIN,            /* 38 */
     PROGRAM_CRASH_END,              /* 39 */
     TEST_IN_PROGRESS_BEGIN,         /* 40 */
     TEST_IN_PROGRESS_END,           /* 41 */
     HANDLER_INDEX_BEGIN,            /* 42 */
     HANDLER_INDEX_END,              /* 43 */
     HANDLER_UNKNOWN_EVENT,          /* 44 */
     HANDLER_SOAK_EVENT,             /* 45 */
     HANDLER_OUTPUT_FULL_EVENT,      /* 46 */
     HANDLER_INPUT_EMPTY_EVENT,      /* 47 */
     HANDLER_DIAGNOSTICS_EVENT,      /* 48 */
     HANDLER_INPUT_OFF_EVENT,        /* 49 */
     HANDLER_SORT_OFF_EVENT,         /* 50 */
     HANDLER_GUARDBAND_EVENT,        /* 51 */
     HANDLER_JAM_EVENT,              /* 52 */
     HANDLER_STOPPED_EVENT,          /* 53 */
     HANDLER_EMPTY_EVENT,            /* 54 */
     HANDLER_DOOR_OPEN_EVENT,        /* 55 */
     HANDLER_OK_EVENT,               /* 56 */
     NO_MATERIAL_EVENT,              /* 57 */
     TESTER_DOWN_EVENT,              /* 58 */
     DEVICE_SETUP_EVENT,             /* 59 */
     CHANGE_CONSUMABLES_EVENT,       /* 60 */
     NO_OPERATOR_EVENT,              /* 61 */
     SCHEDULED_HANDLER_PM_EVENT,     /* 62 */
     POWER_DOWN_EVENT,               /* 63 */
     UNKNOWN_EVENT,                  /* 64 */
     HANDLER_COMM_BEGIN,             /* 65 */
     HANDLER_COMM_END,               /* 66 */
     REINSERT_IN_PROGRESS_BEGIN,     /* 67 */
     REINSERT_IN_PROGRESS_END,       /* 68 */
     HANDLER_REINSERT_BEGIN,         /* 69 */
     HANDLER_REINSERT_END,           /* 70 */
     POP_UP_MENU_BEGIN,              /* 71 */
     POP_UP_MENU_END,                /* 72 */
     OPEN_SEGMENT_BEGIN,             /* 73 */
     OPEN_SEGMENT_END,               /* 74 */
     CLOSE_SEGMENT_BEGIN,            /* 75 */
     CLOSE_SEGMENT_END,              /* 76 */
     GOLDEN_UNIT_BEGIN,              /* 77 */
     GOLDEN_UNIT_END,                /* 78 */
     DATA_LOG_BEGIN,                 /* 79 */
     DATA_LOG_END,                   /* 80 */
     USER_INIT_BEGIN,                /* 81 */
     USER_INIT_END,                  /* 82 */
     AUTOCAL_BEGIN,                  /* 83 */
     AUTOCAL_END,                    /* 84 */
     DIB_DIAGNOSTIC_BEGIN,           /* 85 */
     DIB_DIAGNOSTIC_END,             /* 86 */

     CONTACTOR_CLEANING,             /* 87 */   /* Additional HandlerTimeout Event code */
     NEEDLE_CLEANING,                /* 88 */   /* Additional HandlerTimeout Event code - PROBE ONLY */
     CREATE_STEP_MAP,                /* 89 */   /* Additional HandlerTimeout Event code - PROBE ONLY */
     ALIGN_WAFER,                    /* 90 */   /* Additional HandlerTimeout Event code - PROBE ONLY */
     WAFER_ID_READ,                  /* 91 */   /* Additional HandlerTimeout Event code - PROBE ONLY */
     WAFER_UNLOAD,                   /* 92 */   /* Additional HandlerTimeout Event code - PROBE ONLY */
     SPC_CHECK_BEGIN,                /* 93 */   /* Additional HandlerTimeout Event code - PROBE ONLY */
     SITE_TO_SITE_CHECK,             /* 94 */   /* Additional HandlerTimeout Event code - PROBE ONLY */
     TESTER_TO_TESTER_CHECK,         /* 95 */   /* Additional HandlerTimeout Event code - PROBE ONLY */
     FIRST_DIE_PROCESSING,           /* 96 */   /* Additional HandlerTimeout Event code - PROBE ONLY */
     LAST_WAFER_OF_LOT_COMPLETE,     /* 97 */   /* Additional HandlerTimeout Event code - PROBE ONLY */
     MAX_TOUCHDOWN,                  /* 98 */   /* Additional HandlerTimeout Event code - PROBE ONLY */
     TUBE_REMOVED,                   /* 99 */   /* Additional HandlerTimeout Event code - PROBE ONLY */
     SERVER_NETWORK_DOWN,            /* 100 */  /* Additional HandlerTimeout Event code */
     PROCESS_ENGINEERING_WORK,       /* 101 */  /* Additional HandlerTimeout Event code */
     T2T_CHECK_BEGIN,                /* 102 */  /* Additional HandlerTimeout Event code */
     HANDLER_INITIALIZE,             /* 103 */  /* Additional HandlerTimeout Event code */
     HANDLER_AUTO_RESCREEN,          /* 104 */  /* Additional HandlerTimeout Event code */
     POPUP_MANAGER_STARTUP,          /* 105 */  /* Additional HandlerTimeout Event code */
     PROGRAM_END_IDLE_TIME,          /* 106 */  /* Additional HandlerTimeout Event code */
     DATACHECK_EVENT,                /* 107 */  /* Additional HandlerTimeout Event code */
     DEVICE_PROGRAM_WORK,            /* 108 */  /* Additional HandlerTimeout Event code */
     TESTER_ENGINEERING_WORK,        /* 109 */  /* Additional HandlerTimeout Event code */
     TESTER_SCHEDULED_PM,            /* 110 */  /* Additional PopUpMenu Event code */
     TESTER_UNSCHEDULED_PM,          /* 111 */  /* Additional PopUpMenu Event code */
     TESTER_HW_UPGRADE,              /* 112 */  /* Additional PopUpMenu Event code */
     TESTER_SW_UPGRADE,              /* 113 */  /* Additional PopUpMenu Event code */
     TESTER_HANGUP,                  /* 114 */  /* Additional PopUpMenu Event code */
     TESTER_OFFLINE,                 /* 115 */  /* Additional PopUpMenu Event code */
     LOT_CONTROL_START,              /* 116 */  /* Additional PopUpMenu Event code */
     SMS_LOGIN_START,                /* 117 */  /* Additional PopUpMenu Event code */
     SMS_LOGIN_STOP,                 /* 118 */  /* Additional PopUpMenu Event code */
     PROBER_SETUP_START,             /* 119 */  /* Additional PopUpMenu Event code */
     PROBER_SETUP_END,               /* 120 */  /* Additional PopUpMenu Event code */
     DUT_WONT_PASS_CONT,             /* 121 */  /* Additional PopUpMenu Event code */
     DUT_WONT_PASS_PARA,             /* 122 */  /* Additional PopUpMenu Event code */
     DUT_WONT_PASS_FUNC,             /* 123 */  /* Additional PopUpMenu Event code */
     CONTACTOR_REPAIR,               /* 124 */  /* Additional PopUpMenu Event code */
     CHANGE_CLEANING_MEDIA,          /* 125 */  /* Additional PopUpMenu Event code */
     CHANGE_CHUCK_OR_NEST,           /* 126 */  /* Additional PopUpMenu Event code */
     CHANGE_LOADBOARD,               /* 127 */  /* Additional PopUpMenu Event code */
     CHANGE_LN2,                     /* 128 */  /* Additional PopUpMenu Event code */
     HANDLER_UNSCHEDULED_PM,         /* 129 */  /* Additional PopUpMenu Event code */
     HANDLER_SETUP,                  /* 130 */  /* Additional PopUpMenu Event code */
     HANDLER_HW_UPGRADE,             /* 131 */  /* Additional PopUpMenu Event code */
     HANDLER_SW_UPGRADE,             /* 132 */  /* Additional PopUpMenu Event code */
     HANDLER_HANGUP,                 /* 133 */  /* Additional PopUpMenu Event code */
     HANDLER_OFFLINE,                /* 134 */  /* Additional PopUpMenu Event code */
     NO_LOADBOARD,                   /* 135 */  /* Additional PopUpMenu Event code */
     LOADBOARD_REPAIR,               /* 136 */  /* Additional PopUpMenu Event code */
     WAITING_ON_SUPPORT,             /* 137 */  /* Additional PopUpMenu Event code */
     HANDLER_DOCKING_PROBLEM,        /* 138 */  /* Additional PopUpMenu Event code */
     HANDLER_TRANSFER,               /* 139 */  /* Additional PopUpMenu Event code */
     TESTER_SHUTDOWN,                /* 140 */  /* Additional PopUpMenu Event code */
     HANDLER_SHUTDOWN,               /* 141 */  /* Additional PopUpMenu Event code */
     HANDLER_ENGINEERING_WORK,       /* 142 */  /* Additional PopUpMenu Event code */
     WAFER_START,                    /* 143 */  /* Additional PopUpMenu Event code */
     WAFER_END,                      /* 144 */  /* Additional PopUpMenu Event code */
     WAFER_LOAD_COMPLETE,            /* 145 */  /* Additional PopUpMenu Event code */
     WAFER_TESTING_COMPLETE,         /* 146 */  /* Additional PopUpMenu Event code */
     PMI_START,                      /* 147 */  /* Additional PopUpMenu Event code */
     PROBER_RESTART,                 /* 148 */  /* Additional PopUpMenu Event code */
     AUTOZ_BEGIN,                    /* 149 */  /* Additional PopUpMenu Event code */
     AUTOZ_END,                      /* 150 */  /* Additional PopUpMenu Event code */
     POPUP_MENU_BYPASS,              /* 151 */  /* Additional PopUpMenu Event code */
     DATA_MERGE_START,               /* 152 */
     DATA_TRANSFER_START,            /* 153 */
     DATA_MERGE_TRANSFER_END,        /* 154 */
     HANDLER_LOADING_UNITS,          /* 155 */
     HANDLER_SORTING_UNITS,          /* 156 */
     PMI_FAIL,                       /* 157 */
     WAFER_ID_READ_FAIL,             /* 158 */
     GONE_TO_RETEST_FULL_EVENT,      /* 159 */
     NO_OUTPUT_MEDIA,                /* 160 */
     TEMPERATURE_STABILIZATION,      /* 161 */
     HANDLER_ALARM_EVENT,            /* 162 */
     WAITING_ON_TEST_ENG,            /* 163 */
     WAITING_ON_PRODUCT_ENG,         /* 164 */
     LOT_LOGPOINT_CHANGE,            /* 165 */



     last_TIOEEEventType,

     FirstHandlerStopCode = HANDLER_UNKNOWN_EVENT,
     LastHandlerStopCode  = HANDLER_STOPPED_EVENT,

     FirstPopUpCode       = NO_MATERIAL_EVENT,
     LastPopUpCode        = UNKNOWN_EVENT,

     FirstOEEEventCode    = PROGRAM_LOAD,
     LastOEEEventCode     = last_TIOEEEventType-1
};

enum TWLotControlEventType { UNKNOWNLCE, LOTOPEN, RESCREEN, LOTCLOSE, ABORT, PROGRAMEXIT, last_TWLotControlEventType };

enum TISPCRuleTypes
  {
    ProgramVerifyCheck,           // 1A
    ProgramModificationCheck,     // 1B
    EngineeringToolsCheck,        // 1C
    EngineeringMenuCheck,         // 1C
    ProgramUpdateCheck,           // 1D
    TesterHardBinMixing,          // 1E
    TesterLegalHardBins,          // 1F
    HandlerAutomationType,        // 2A
    HandlerVerifyHandlerModes,    // 2B
    HandlerCheckType,             // 2C
    HandlerCategoryBinMixing,     // 2D
    HandlerMinSoftwareRevision,   // 2E
    HandlerCommunicationType,     // 3A
    HandlerValidID,               // 3B
    HandlerTempSetting,           // 4A
    HandlerTempEnabled,           // 4B
    HandlerTempStorageEnabled,    // 4C
    HandlerGuardBandSetting,      // 5
    HandlerSoakTimeSetting,       // 6
    HandlerReprobeSetting,        // 7
    HandlerJamCore,               // 8A
    HandlerJamCoreDoorOpened,     // 8B
    HandlerJamCoreProdMenu,       // 8C
    HandlerJamOutput,             // 9A
    HandlerJamOutputDoorOpened,   // 9B
    HandlerJamOutputProdMenu,     // 9C
    HandlerBinCountMatch,         // 10A
    BinSummaryCheck,              // 10B
    HandlerTotalTestedMatch,      // 11A
    TesterHandlerBinMatch,        // 11B
    UTTEndFirstPassMatch,         // 12A
    UTTvsGOODEndLotMatch,         // 12B
    UTTMatch,                     // 12C
    SiteToSiteTest,               // 13A
    YieldMonitor,                 // 13B **
    LoadTimeBoardCheck,           // 14
    RunTimeBoardCheck,            // 15
    EndLotBoardCheck,             // 16
    LoadTimeMiniDiags,            // 17
    RunTimeMiniDiags,             // 18
    EndLotMiniDiags,              // 19
    HandlerEmptyRetest,           // 20A
    RetestGoodUnits,              // 20B
    RetestCheck,                  // 20C
    HandlerEmptyEndLot,           // 21
    TesterCalOK,                  // 22A **
    DiagCalOK,                    // 22B **
    SystemSoftwareOK,             // 22C **
    TestWareInterfaceOK,          // 22D **
    TestOEEInterfaceOK,           // 22E **
    USPSoftwareOK,                // 22F **
    TesterOSReleaseLevelOK,       // 22G ** (Based on a site-config value)
    HandlerSiteMapCapability,     // 23A
    HandlerSiteMapCheck,          // 23B
    SiteMapOK,                    // 23C
    UnverifiedSiteTested,         // 23D
    VerifiedSiteDisabled,         // 23E 
    AllSitesEnabled,              // 23F ** (Based on a site-config value for now)
    CorrelationLockoutOK,         // 24
    DeviceIDCheck,                // 25 **
    IntegrityTest,                // 26
    GoodHardBinCheck,             // 27 **
    HandlerSortBinCountCheck,     // 28A 
    HandlerSortTotalCountCheck,   // 28B **
    InlineRetestCheck,            // 29 **
    LegalLoadBoardID,             // 30A
    SameLoadBoardDuringLot,       // 30B 
    SameLoadBoardForSVC,          // 30C 
    DifferentSiteBinsCheck,       // 31 **
    MaximumLostUnits,             // 32 
    HandlerSecurityLevelCheck,    // 33 
    AutoZFail,                    // 34 **
    WCSPXYAndBinCheck,            // 35 **
    TestUnitsWithoutOpenLot,      // 36 **
    TesterHostTimeOK,             // 37A **
    TestWareHostTimeOK,           // 37B ** (on Fusion, the tester host is the TestWare host, so redundant)
    TesterConfigMatchRequirement, // 38 **
    LastTestSPCRule
  };




// to look up the length of a list of enums from TITypeLists.hxx
inline int EnumStrListLen(const char** list)
{
  int index = 0;
  while (strlen(list[index]) > 0) { index++; }
  return index+1; // Length is greater than final index by 1 because first eleiment is index 0
}

// to look up string representation of enum value
inline const char* EnumStr(const char** list, int index, int min_index, int max_index)
{
    if (index >= min_index && index <= max_index) {
        return list[index];
    }
     else return list[1];
}


// check if the specified string is one of the ones in the list
inline bool IsInList(const char* str, const char** list)
{
    if (str && list) {
        int i;
        for (i = 0; list[i] && *list[i] != '\0'; i++)
        {   if (strcmp(str, list[i]) == 0) { return true; }
        }
    }
    return false;
}


// Return the array position of the string, which matches the 
// ordinal value of the equivalent type
inline int PositionInList(const char* str, const char** list)
{
  if (str && list) {
    int i;
    for (i=0; list[i] && *list[i] != '\0'; i++)
    {  if (strcmp(str, list[i]) == 0) { return i; }
    }
  }
  return 0;
}


// check if the specified string is one of the ones in the list - CASE INSENSITIVE
inline bool IsInListCaseInsensitive(const char* str, const char** list)
{
    if (str && list) {
        int i;
        for (i = 0; list[i] && *list[i] != '\0'; i++)
        {   if (strcasecmp(str, list[i]) == 0) { return true; }
        }
    }
    return false;
}


// Return the array position of the string, which matches the 
// ordinal value of the equivalent type
inline int PositionInListCaseInsensitive(const char* str, const char** list)
{
  if (str && list) {
    int i;
    for (i=0; list[i] && *list[i] != '\0'; i++)
    {  if (strcasecmp(str, list[i]) == 0) { return i; }
    }
  }
  return 0;
}

#endif // _TITYPES_HXX_
