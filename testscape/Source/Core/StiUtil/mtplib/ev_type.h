/*******************************************************************************
 *             Copyright 1998, LTX Corporation, Westwood, MA
 *
 * Author: Mike Carney
 * ev_type.h  --  
 *
 * 12-03-98 JT Add EV_EXPR_OBJECT
 * 08/31/06 JT Rename Decision Table to Limit Table
 *******************************************************************************
 */

#ifndef EV_TYPE_H
#define EV_TYPE_H

/*
 *  ev_type is used both as a type for
 *  symbol table purposes, and as a flag
 *  for window notify.
 *
 */

enum  ev_type {
    /*************************************************************************
    Any type between EV_BEGIN_TYPES, and EV_END_TYPES represents an actual
    enVision 4gl type, and is used in symbol table operations. Types outside
    of this range are not, and can be used for other purposes (e.g. for a
    table in the EVResource structure). These should all be negative values
    to emphasize the fact that they are out of range for the enVision 4gl
    types.
*************************************************************************/
    EV_BEGIN_VALUES       = -20,
    EV_ASCII_TYPE_NAMES   = -19,
    EV_PIN_TYPE_REFERENCE = -18,
    EV_RUNTIME         = -17,
    EV_PIN_TYPE_HIGHPWR = -16,
    EV_PIN_TYPE_POWER  = -15,
    EV_PIN_TYPE_NORMAL = -14,
    EV_OPVAR_DIRECT    = -13,
    EV_OPVAR_MODE      = -12,
    EV_UPDATE_ACK      = -11,
    EV_TEST_LOOP_DEPTH = -10,
    EV_TYPE_NAMES      = -9,
    EV_KEYWORD         = -8,
    EV_TOOLS           = -7,
    EV_PIN_TYPE_DIRECT = -6,
    EV_PIN_TYPE_MODE   = -5,
    EV_PIN_TYPE_TYPE   = -4,
    EV_PIN_TYPE_COL    = -3,
    EV_TEST_REGIONS    = -2,
    EV_NOTHING         = -1,
    EV_BEGIN_TYPES     = 0,
    /*************************************************************************
    From here down, the values are used in the symbol table to represent
    object types. DON'T PUT A TYPE IN HERE UNLESS IT IS TO BE USED FOR THAT
    PURPOSE!!!!!!.

    If a new type is put below, update the EV_TYPE_NAMES table in 
    $ms/4gl/class/resource/EVResource.cxx accoringly, and the table of 
    vtbls in $ms/4gl/class/symtab/BaseSymbol_VptrKludge.c
    Add the corresponding call to construct the new object type in
    $ms/4gl/class/symtab/BaseSymbolNew.cxx

    ATTENTION: Whenever you update ev_type, ev_enum.cxx in primitives need   
    to be updated also. A routine EV_Name_ev_action() translates ev_type     
    to char strings.                                                           
*************************************************************************/
    EV_LOADBOARD,			/* Loadboard object */
    EV_PIN_GROUP,			/* PinGroup object */
    EV_LEVELS,				/* Levels object */
    EV_PATTERN_GROUP,		/* PatternGroup */
    EV_SPEC,				/* Spec object */
    EV_FLOW,				/* Flow object */
    EV_PARAM,				/* Param object */
    EV_PIN_TYPE,			/* PinType object */
    EV_TEST_OPTIONS,
    EV_PLOT,				/* EVO_Plot object */
    EV_RESERVED_WORD,			/* EVO_SymbolTable reserved word */
    EV_MID_TEST_METHOD,
    EV_MASK,				/* EVO_Mask object */
    EV_TRIGGER,				/* Trigger object */
    EV_PIN,				/* EVO_Pin object */
    EV_ICON,
    EV_LOG,
    EV_PAT_SEQ,				/* EVO_PSeq object */
    EV_TEST_PROG,			/* TestProg object */
    EV_AXIS,				/* EVO_Axis object */
    EV_WFCAPTURE,			/* EVO_WFCapture object */
    EV_THREAD,				/* EVO_Thread object */
    EV_ZIPPER,				/* evz_ZipperTable object */
    EV_HARDWARE,			/* EVO_Hardware object */
    EV_SEARCH,				/* EVO_Search object */
    EV_MID_USER_FUNC,
    EV_MID_DLOG_FORMAT,
    EV_MID_EXT_INTF,
    EV_NULL_SYMBOL,			/* ev_type for object that is used only as a place holder in the symbol table */
    EV_TI_PATTERN,			/* ev_type for the pattern object (D1/Q1).  */
    EV_PATTERN_LV,			/* pattern load variation */
    EV_WAVEFORM_TABLE,			/* EVO_WFTable object */
    EV_MICRO_FLOW,			/* EVO_MicroFlow object */ 
    EV_SIGNAL_HEADER,		/* EVO_SignalHeader class */
    EV_WFC_TABLE,			/* EVO_WFTable for WFCapture */
    EV_EXTINTF,				/* EVO_ExtIntf object */
    EV_WAFER_DESCRIPTOR,		/* EVO_WaferDescriptor */
    EV_NEW_FLOW,         /* ev_type for the redesign flow object */
    EV_SUBFLOW,          /* ev_type for the subflow object */
    EV_SHARED_SUBFLOW,   /* ev_type for the shared subflow object */
    EV_FLOWNODE,         /* ev_type for the flownode object */
    EV_SHARED_FLOWNODE,  /* ev_type for the shared flownode object */
    EV_BIN,              /* ev_type for the bin object */
    EV_PIN_STATE,			/* EVO_PinState object */
    EV_BIN_MAP,				/* EVO_BinMap object */
    EV_SUSPEND,				/* EVO_Suspend object */
    EV_MARGIN, /* EVO_Margin object */
    EV_EXPR_CONTEXT, /* EVO_ExprContext object */
    EV_CALIBRATION,
    EV_MEMORY_DESCRIPTOR,
    EV_MEMORY_BITMAP,
    EV_CONNECTION_SETUP,
    EV_EXPR_OBJECT,                     /* EVO_ExprObject object JT 12-03-98 */
    EV_EXTERNAL_REF,                    /* EVO_ExternalRef object RT 05-03-00 */
    EV_PATTERN_MAP,  	    	    	/* EVO_PatternMap object */
    EV_ETEST,                           /* EVO_ETest (enhanced test) object, jhj 2-9-01 */
    EV_PATTERN_DEBUG,  /* EVO_PatternDebug, brianp on 4-23-3 */
    EV_MSD_OBJ,		/* EVO_MSD object, panop 0n 11-29-4 */
    EV_GDT, /* class EVO_GDT, added on Mar 30, 2006; val_PMOS_107227 */
    EV_CTEST, /* class EVO_CTest, added on Nov 29, 2005; diana_PMOS_105201 */
    EV_PAT_SETUP,                       /* class EVO_PatSetup, added on Oct 18, 2006; zantman_DMSD_110631 */
    EV_TIMESET, /* class EVO_TimeSet, added on Nov 01, 2006; zantman_DMSD_110965 */
    EV_WAVEFORM_FORMAT, /* class EVO_WaveformFormat, added on Jan 15, 2007; niraj_DMSD_112081 */
    EV_ALIAS_MAP, /* class EVO_AliasMap, added on Feb 02, 2007; tel_PMOS_111603 */
    EV_SYNC_REFERENCE, /* class EVO_SyncReference, added on Oct 04, 2007;  */
    EV_UTEST, /* class UTL_UTest, added on Jun 22, 2007; diana_UTL_114520 */
    EV_MID_TM_FAMILY,       /* class UTL_TMFamily, added Aug 15, 2007; diana_UTL_115408 */
    EV_MID_FUNC_DESCRIPTOR, /* class UTL_FuncDescriptor, added Aug 15, 2007; diana_UTL_115408 */
    EV_MID_DATALOG_METHOD, /* class UTL_DatalogMethod, added Mar 26, 2009; cgavin_UTL_122435 */
    EV_FUNCTION_CALL, /* class UTL_FunctionCall, added on Mar 10, 2008; diana_UTL_119293 */
    EV_APPL_LIB, /* class UTL_ApplicationLibrary, added on Feb 26, 2008; rajanee_UTL_118978 */
    EV_BREAKPOINT, /* class UTL_Breakpoint, added on Jun 30, 2009; jpanopul_UTL_125949 */
    EV_LIMIT_TABLE,			// class UTL_LimitTable
    EV_LIMIT_STRUCT,			// class UTL_LimitStructBaseSymbol
    EV_SERMAP,   			// class UTL_SerMapBaseSymbol
    EV_TESTGROUP,   			// class UNO_TestGroup
    EV_CTESTGROUP,   			// class UNO_CTestGroup
    EV_UWAVEFORM_TABLE,			// class UNO_WaveformTable
    EV_FORMAT_SET,			// class UNO_FormatSet
    EV_IMM_MODE,			// class UTL_ImmediateMode
    EV_SHMOO,			        // class UNO_Shmoo
    EV_DEVICE_SETUP,			// class UNO_DeviceSetup
    EV_UTEST_BLOCK,
    EV_UTEST_RESULTS_PROCESSING,
    EV_END_TYPES,


/*************************************      ATTENTION:        ******************************************
*
*          Whenever you update ev_type, ev_enum.cxx in primitives need   
*          to be updated also. A routine EV_Name_ev_action() translates ev_type     
*          to char strings.  Currently, that function is in 
*          /vobs/src/primitives/ev_enum.cxx                                                         
*
*******************************************************************************************************/

    /* The following enums are used to apply virtual tables to BaseTypedObject derived (not BaseStatusObject ... BaseSymbol) objects. */
    EV_WAVEFORM_CELL,			/* EVW_WFCell object */
    EV_END_VALUES
};


/*
 * Local Variables:
 * c-file-style: "envision"
 * End:
 *
 */
#endif






