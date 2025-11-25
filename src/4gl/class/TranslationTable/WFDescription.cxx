/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1992. All rights reserved.

	Module: WFDescription.cxx

	Created: Mark Deome 2-14-92

	Purpose: Source for classes defined in TranslationTable.hxx and
		 WFDescription.hxx.

 ***************************************************************************/
#include <memory.h>
#include <string.h>
#include "EV_Attr.hxx"
#include "TestProg.hxx"
#include "PrimitiveArrays.hxx"
#include "FlatArray.hxx"
#include "array_typedefs.hxx"
#include "HSIO_MemoryManager.hxx"
#include "VirtualSegmentAllocator.hxx"

#define EVW_MAX_REALLOC_STEP	8

enum EVT_IOStateControl {
    EVT_DriveOn,
    EVT_DriveOff,
    EVT_DriveUnknown,
    EVT_NoIOChange
};

enum EVT_DataStateControl {
    EVT_ChangeToData,
    EVT_ChangeToDataNot,
    EVT_ChangeToLow,
    EVT_ChangeToHigh,
    EVT_ChangeToFloat,
    EVT_ChangeToValid,
    EVT_OpenToData,
    EVT_OpenToDataNot,
    EVT_OpenToLow,
    EVT_OpenToHigh,
    EVT_OpenToFloat,
    EVT_OpenToFloatNot,
    EVT_OpenToValid,
    EVT_CloseWindow,
    EVT_NoDataChange
};

/* ***************************************************************************** */

static UTL_StateType EVW_TI_states[] = {
    UTL_FIRST_STATE,
    UTL_DR_H,
    UTL_DR_H,			       /* UTL_DR_H_IF1 */
    UTL_DR_H,			       /* UTL_DR_H_IFON */
    UTL_DR_H,			       /* UTL_DR_H_IFON_IF1 */
    UTL_DR_L,
    UTL_DR_L,			       /* UTL_DR_L_IF0 */
    UTL_DR_L,			       /* UTL_DR_L_IFON */
    UTL_DR_L,			       /* UTL_DR_L_IFON_IF0 */
    UTL_DR_D,
    UTL_DR_D,			       /* UTL_DR_D_IFON */
    UTL_DR_DNOT,
    UTL_DR_DNOT,		       /* UTL_DR_DNOT_IFON */
    UTL_DR_OFF,
    UTL_DR_P,
    UTL_DR_H,			       /* UTL_DR_SET_H */
    UTL_DR_H,			       /* UTL_DR_SET_H_IF1 */
    UTL_DR_L,			       /* UTL_DR_SET_L */
    UTL_DR_L,			       /* UTL_DR_SET_L_IF0 */
    UTL_DR_D,			       /* UTL_DR_SET_D */
    UTL_DR_DNOT,		       /* UTL_DR_SET_DNOT */
    UTL_CP_D,
    UTL_CP_H,			       /* UTL_CP_H_IF1 */
    UTL_CP_L,			       /* UTL_CP_L_IF0 */
    UTL_CP_F,
    UTL_CP_OPEN_D,
    UTL_CP_CLOSE_D,
    UTL_CP_OPEN_F,
    UTL_CP_CLOSE_D,		       /* UTL_CP_CLOSE_F */
    UTL_CP_OPEN_F,		       /* UTL_CP_OPEN_FNOT */
    UTL_CP_CLOSE_D,		       /* UTL_CP_CLOSE_FNOT */
    UTL_XCARE,
    UTL_NO_STATE,
    UTL_CP_H,
    UTL_CP_L,
    UTL_CP_OPEN_H,
    UTL_CP_CLOSE_D,		       /* UTL_CP_CLOSE_H */
    UTL_CP_OPEN_L,
    UTL_CP_CLOSE_D,		       /* UTL_CP_CLOSE_L */
    UTL_ECP_OPEN_L,
    UTL_ECP_OPEN_D,
    UTL_ECP_OPEN_H,
    UTL_ECP_CLOSE,
    UTL_CP_CONT_H,
    UTL_CP_CONT_L,
    UTL_CP_CONT_F,
    UTL_CP_CONT_FNOT,

    UTL_CP_D2,
    UTL_CP_D3,
    UTL_CP_OPEN_D2,
    UTL_CP_D_HOLD,
    UTL_CP_L_HOLD,
    UTL_CP_H_HOLD,
    UTL_DR_V,

    UTL_CP_DNOT,
    UTL_CP_F,			       /* UTL_CP_FNOT */
    
    UTL_DR_D3_NOT,                     /* drive for pattern data 3 (invert) */
    UTL_CP_D2_NOT,                     /* compare for pattern data 2 (invert) */
    UTL_CP_D3_NOT,                     /* compare for pattern data 3 (invert) */
    UTL_SPARE_STATE_59,                /* a temp unknown state place holder, so 59 is defined */

    UTL_RESP_XCARE,

    UTL_DR_D2,                         /* drive pattern data 2 */
    UTL_DR_D2_NOT,                     /* drive pattern data 2 (invert) */
    UTL_DR_D3,                         /* drive pattern data 3 */

    UTL_LAST_STATE,
    UTL_LAST_STATE,
    UTL_LAST_STATE,
    UTL_LAST_STATE
};

static struct {
    UTL_StateType compareEvent;
    UTL_StateType captureEvent;
    boolean       validCapture;
} EVT_CompareToCaptureDataState[] = {

/*	Enum index(compare)	Capture State         	Valid Capture?*/
/*  	---------------------	--------------------- 	---------------*/
    { UTL_FIRST_STATE,		UTL_FIRST_STATE,      	FALSE},
    { UTL_DR_H,			UTL_DR_H,             	FALSE},
    { UTL_DR_H_IF1,		UTL_NO_STATE,	      	FALSE},
    { UTL_DR_H_IFON,		UTL_DR_H_IFON,	      	FALSE},
    { UTL_DR_H_IFON_IF1,	UTL_NO_STATE,	      	FALSE},
    { UTL_DR_L,			UTL_DR_L,	      	FALSE},
    { UTL_DR_L_IF0,		UTL_DR_L, 		FALSE},
    { UTL_DR_L_IFON,		UTL_DR_L_IFON, 		FALSE},
    { UTL_DR_L_IFON_IF0,	UTL_DR_L_IFON, 		FALSE},
    { UTL_DR_D,			UTL_DR_L, 		FALSE},
    { UTL_DR_D_IFON,		UTL_DR_L_IFON, 		FALSE},
    { UTL_DR_DNOT,		UTL_DR_H, 		FALSE},
    { UTL_DR_DNOT_IFON,		UTL_DR_H_IFON, 		FALSE},
    { UTL_DR_OFF,		UTL_DR_OFF, 		FALSE},
    { UTL_DR_P,			UTL_DR_P,		FALSE},
    { UTL_DR_SET_H,		UTL_DR_SET_H,		FALSE},
    { UTL_DR_SET_H_IF1,		UTL_NO_STATE,		FALSE},
    { UTL_DR_SET_L,		UTL_DR_SET_L,		FALSE},
    { UTL_DR_SET_L_IF0,		UTL_DR_SET_L,		FALSE},
    { UTL_DR_SET_D,		UTL_DR_SET_L,		FALSE},
    { UTL_DR_SET_DNOT,		UTL_DR_SET_H,		FALSE},
    { UTL_CP_D,			UTL_CP_L,		FALSE},
    { UTL_CP_H_IF1,		UTL_NO_STATE,		FALSE},
    { UTL_CP_L_IF0,		UTL_CP_L,		FALSE},
    { UTL_CP_F,			UTL_CP_F, 		FALSE},
    { UTL_CP_OPEN_D,		UTL_CP_OPEN_L, 		FALSE},
    { UTL_CP_CLOSE_D,		UTL_CP_CLOSE_L,		FALSE},
    { UTL_CP_OPEN_F,		UTL_CP_OPEN_F, 		FALSE},
    { UTL_CP_CLOSE_F,		UTL_CP_CLOSE_F,		FALSE},
    { UTL_CP_OPEN_FNOT,		UTL_CP_OPEN_FNOT, 	FALSE},
    { UTL_CP_CLOSE_FNOT,	UTL_CP_CLOSE_FNOT,	FALSE},
    { UTL_XCARE,		UTL_XCARE,		FALSE},
    { UTL_NO_STATE,		UTL_NO_STATE,		FALSE},
    { UTL_CP_H,			UTL_CP_H, 		TRUE},
    { UTL_CP_L,			UTL_CP_L, 		TRUE},
    { UTL_CP_OPEN_H,		UTL_CP_OPEN_H, 		TRUE},
    { UTL_CP_CLOSE_H,		UTL_CP_CLOSE_H,		FALSE},
    { UTL_CP_OPEN_L,		UTL_CP_OPEN_L, 		TRUE},
    { UTL_CP_CLOSE_L,		UTL_CP_CLOSE_L,		FALSE},
    { UTL_ECP_OPEN_L,		UTL_ECP_OPEN_L,		FALSE},
    { UTL_ECP_OPEN_D,		UTL_ECP_OPEN_L,		FALSE},
    { UTL_ECP_OPEN_H,		UTL_ECP_OPEN_H,		FALSE},
    { UTL_ECP_CLOSE,		UTL_ECP_CLOSE,		FALSE},
    { UTL_CP_CONT_H,		UTL_CP_CONT_H,		FALSE},
    { UTL_CP_CONT_L,		UTL_CP_CONT_L,		FALSE},
    { UTL_CP_CONT_F,		UTL_CP_CONT_F,		FALSE},
    { UTL_CP_CONT_FNOT,		UTL_CP_CONT_FNOT,	FALSE},

    { UTL_CP_D2,		UTL_CP_D2,		FALSE},
    { UTL_CP_D3,		UTL_CP_D3,		FALSE},
    { UTL_CP_OPEN_D2,		UTL_CP_OPEN_D2,		FALSE},
    { UTL_CP_D_HOLD,		UTL_CP_L,		FALSE},
    { UTL_CP_L_HOLD,		UTL_CP_L_HOLD, 		TRUE},
    { UTL_CP_H_HOLD,		UTL_CP_H_HOLD, 		TRUE},
    { UTL_DR_V,			UTL_DR_V,		FALSE},

    { UTL_CP_DNOT,		UTL_CP_H,		FALSE},
    { UTL_CP_FNOT,		UTL_CP_FNOT, 		TRUE},

    { UTL_DR_D3_NOT,            UTL_DR_D3_NOT, 		FALSE},
    { UTL_CP_D2_NOT,            UTL_CP_D2_NOT, 		TRUE},
    { UTL_CP_D3_NOT,            UTL_CP_D3_NOT, 		TRUE},
    { UTL_SPARE_STATE_59,       UTL_SPARE_STATE_59, 	FALSE},

    { UTL_RESP_XCARE,		UTL_RESP_XCARE,		FALSE},

    { UTL_DR_D2,		UTL_DR_D2, 		FALSE},
    { UTL_DR_D2_NOT,		UTL_DR_D2_NOT, 		FALSE},
    { UTL_DR_D3,		UTL_DR_D3, 		FALSE},
    
    { UTL_LAST_STATE,		UTL_LAST_STATE,		FALSE},
    { UTL_LAST_STATE,		UTL_LAST_STATE,		FALSE},
    { UTL_LAST_STATE,		UTL_LAST_STATE,		FALSE}
};
/* ***************************************************************************** */

static struct {
    UTL_StateType state;
    UTL_StateType ti_state;
    UTL_StateType IOStates[EVT_NoIOChange];
    EVT_IOStateControl io_control;
    EVT_DataStateControl data_control;
    int dummy2;
} EVT_UiConversion[] = {
/*Enum index		TI_State	UI_StateON	    UIStateOFF,		UIStateUnknown,		IOChange    */
/*----------------	---------------	---------------	    ------------- 	--------------		----------  */
{ UTL_FIRST_STATE,	UTL_FIRST_STATE,{ UTL_FIRST_STATE,  UTL_FIRST_STATE, 	UTL_FIRST_STATE }, 	EVT_NoIOChange, EVT_NoDataChange },
{ UTL_DR_H, 		UTL_DR_H, 	{ UTL_DR_H, 	    UTL_DR_SET_H,    	UTL_DR_H_IFON }, 	EVT_DriveOn,	EVT_ChangeToHigh },
{ UTL_DR_H_IF1, 	UTL_DR_H_IF1, 	{ UTL_DR_H_IF1,     UTL_DR_SET_H_IF1, 	UTL_DR_H_IFON_IF1 }, 	EVT_DriveOn,	EVT_ChangeToHigh },
{ UTL_DR_H_IFON, 	UTL_DR_H, 	{ UTL_DR_H, 	    UTL_DR_SET_H,    	UTL_DR_H_IFON }, 	EVT_NoIOChange,	EVT_ChangeToHigh },
{ UTL_DR_H_IFON_IF1, 	UTL_DR_H_IF1, 	{ UTL_DR_H_IF1,     UTL_DR_SET_H_IF1, 	UTL_DR_H_IFON_IF1 }, 	EVT_NoIOChange,	EVT_ChangeToHigh },
{ UTL_DR_L, 		UTL_DR_L, 	{ UTL_DR_L, 	    UTL_DR_SET_L,    	UTL_DR_L_IFON }, 	EVT_DriveOn,	EVT_ChangeToLow },
{ UTL_DR_L_IF0, 	UTL_DR_L_IF0, 	{ UTL_DR_L_IF0,     UTL_DR_SET_L_IF0, 	UTL_DR_L_IFON_IF0 }, 	EVT_DriveOn,	EVT_ChangeToLow },
{ UTL_DR_L_IFON, 	UTL_DR_L, 	{ UTL_DR_L, 	    UTL_DR_SET_L,    	UTL_DR_L_IFON }, 	EVT_NoIOChange,	EVT_ChangeToLow },
{ UTL_DR_L_IFON_IF0, 	UTL_DR_L_IF0, 	{ UTL_DR_L_IF0,     UTL_DR_SET_L_IF0,	UTL_DR_L_IFON_IF0 }, 	EVT_NoIOChange,	EVT_ChangeToLow },
{ UTL_DR_D, 		UTL_DR_D, 	{ UTL_DR_D, 	    UTL_DR_SET_D,    	UTL_DR_D_IFON }, 	EVT_DriveOn,	EVT_ChangeToData },
{ UTL_DR_D_IFON, 	UTL_DR_D, 	{ UTL_DR_D, 	    UTL_DR_SET_D,    	UTL_DR_D_IFON }, 	EVT_NoIOChange,	EVT_ChangeToData },
{ UTL_DR_DNOT, 		UTL_DR_DNOT, 	{ UTL_DR_DNOT, 	    UTL_DR_SET_DNOT,    UTL_DR_DNOT_IFON }, 	EVT_DriveOn,	EVT_ChangeToDataNot },
{ UTL_DR_DNOT_IFON,	UTL_DR_DNOT,	{ UTL_DR_DNOT,	    UTL_DR_SET_DNOT,    UTL_DR_DNOT_IFON }, 	EVT_NoIOChange,	EVT_ChangeToDataNot },
{ UTL_DR_OFF,		UTL_DR_OFF,	{ UTL_DR_OFF,	    UTL_DR_OFF,	        UTL_DR_OFF }, 		EVT_DriveOff,	EVT_NoDataChange },
{ UTL_DR_P,		UTL_DR_P,	{ UTL_DR_P,	    UTL_DR_P,	        UTL_DR_P }, 		EVT_DriveOn,	EVT_NoDataChange },
{ UTL_DR_SET_H,		UTL_DR_H,	{ UTL_DR_H,	    UTL_DR_SET_H,   	UTL_DR_H_IFON }, 	EVT_NoIOChange,	EVT_ChangeToHigh },
{ UTL_DR_SET_H_IF1,	UTL_DR_H_IF1,	{ UTL_DR_H_IF1,	    UTL_DR_SET_H_IF1,   UTL_DR_H_IFON_IF1 }, 	EVT_NoIOChange,	EVT_ChangeToHigh },
{ UTL_DR_SET_L,		UTL_DR_L,	{ UTL_DR_L,	    UTL_DR_SET_L,   	UTL_DR_L_IFON }, 	EVT_NoIOChange,	EVT_ChangeToLow },
{ UTL_DR_SET_L_IF0,	UTL_DR_L_IF0,	{ UTL_DR_L_IF0,	    UTL_DR_SET_L_IF0,   UTL_DR_L_IFON_IF0 }, 	EVT_NoIOChange,	EVT_ChangeToLow },
{ UTL_DR_SET_D,		UTL_DR_D,	{ UTL_DR_D,	    UTL_DR_SET_D,   	UTL_DR_D_IFON }, 	EVT_NoIOChange,	EVT_ChangeToData },
{ UTL_DR_SET_DNOT,	UTL_DR_DNOT, 	{ UTL_DR_DNOT, 	    UTL_DR_SET_DNOT,    UTL_DR_DNOT_IFON }, 	EVT_NoIOChange,	EVT_ChangeToDataNot },

/*Enum index		TI_State	UI_StateON	    UIStateOFF,		UIStateUnknown,		IOChange    */
/*----------------	---------------	---------------	  ------------- 	--------------		----------  */
{ UTL_CP_D, 		UTL_CP_D, 	{ UTL_CP_D, 	    UTL_CP_D,		UTL_CP_D },		EVT_NoIOChange,	EVT_ChangeToData },
{ UTL_CP_H_IF1, 	UTL_CP_H_IF1, 	{ UTL_CP_H_IF1,     UTL_CP_H_IF1,	UTL_CP_H_IF1 },		EVT_NoIOChange,	EVT_ChangeToHigh },
{ UTL_CP_L_IF0, 	UTL_CP_L_IF0, 	{ UTL_CP_L_IF0,     UTL_CP_L_IF0,	UTL_CP_L_IF0 },		EVT_NoIOChange,	EVT_ChangeToLow },
{ UTL_CP_F, 		UTL_CP_F, 	{ UTL_CP_F, 	    UTL_CP_F,		UTL_CP_F },		EVT_NoIOChange,	EVT_ChangeToFloat },
{ UTL_CP_OPEN_D, 	UTL_CP_OPEN_D, 	{ UTL_CP_OPEN_D,    UTL_CP_OPEN_D,	UTL_CP_OPEN_D },	EVT_NoIOChange,	EVT_OpenToData },
{ UTL_CP_CLOSE_D, 	UTL_CP_CLOSE_D, { UTL_CP_CLOSE_D,   UTL_CP_CLOSE_D,	UTL_CP_CLOSE_D },	EVT_NoIOChange,	EVT_CloseWindow },
{ UTL_CP_OPEN_F, 	UTL_CP_OPEN_F, 	{ UTL_CP_OPEN_F,    UTL_CP_OPEN_F,	UTL_CP_OPEN_F },	EVT_NoIOChange,	EVT_OpenToFloat },
{ UTL_CP_CLOSE_F, 	UTL_CP_CLOSE_F, { UTL_CP_CLOSE_F,   UTL_CP_CLOSE_F,	UTL_CP_CLOSE_F },	EVT_NoIOChange,	EVT_CloseWindow },
{ UTL_CP_OPEN_FNOT, 	UTL_CP_OPEN_FNOT, { UTL_CP_OPEN_FNOT, UTL_CP_OPEN_FNOT,	UTL_CP_OPEN_FNOT },	EVT_NoIOChange,	EVT_OpenToFloatNot },
{ UTL_CP_CLOSE_FNOT, 	UTL_CP_CLOSE_FNOT, { UTL_CP_CLOSE_FNOT, UTL_CP_CLOSE_FNOT, UTL_CP_CLOSE_FNOT },	EVT_NoIOChange,	EVT_CloseWindow },
{ UTL_XCARE, 		UTL_XCARE, 	{ UTL_XCARE, 	    UTL_XCARE,		UTL_XCARE },		EVT_NoIOChange,	EVT_NoDataChange },
{ UTL_NO_STATE, 	UTL_NO_STATE, 	{ UTL_NO_STATE,     UTL_NO_STATE,	UTL_NO_STATE },		EVT_NoIOChange,	EVT_NoDataChange },
/*Enum index		TI_State	UI_StateON	     UIStateOFF,	UIStateUnknown,		IOChange    */
/*--------------	---------------	-----------------    ------------- 	--------------		----------  */
{ UTL_CP_H, 		UTL_CP_H, 	{ UTL_CP_H, 	    UTL_CP_H,		UTL_CP_H },		EVT_NoIOChange,	EVT_ChangeToHigh },
{ UTL_CP_L, 		UTL_CP_L, 	{ UTL_CP_L, 	    UTL_CP_L,		UTL_CP_L },		EVT_NoIOChange,	EVT_ChangeToLow },
{ UTL_CP_OPEN_H,	UTL_CP_OPEN_H, 	{ UTL_CP_OPEN_H,    UTL_CP_OPEN_H,	UTL_CP_OPEN_H },	EVT_NoIOChange,	EVT_OpenToHigh },
{ UTL_CP_CLOSE_H, 	UTL_CP_CLOSE_H, { UTL_CP_CLOSE_H,   UTL_CP_CLOSE_H,	UTL_CP_CLOSE_H },	EVT_NoIOChange,	EVT_CloseWindow },
{ UTL_CP_OPEN_L, 	UTL_CP_OPEN_L,	{ UTL_CP_OPEN_L,    UTL_CP_OPEN_L,	UTL_CP_OPEN_L },	EVT_NoIOChange,	EVT_OpenToLow },
{ UTL_CP_CLOSE_L, 	UTL_CP_CLOSE_L, { UTL_CP_CLOSE_L,   UTL_CP_CLOSE_L,	UTL_CP_CLOSE_L },	EVT_NoIOChange,	EVT_CloseWindow },
{ UTL_ECP_OPEN_L, 	UTL_ECP_OPEN_L, { UTL_ECP_OPEN_L,   UTL_ECP_OPEN_L,	UTL_ECP_OPEN_L },	EVT_NoIOChange,	EVT_OpenToLow },
{ UTL_ECP_OPEN_D, 	UTL_ECP_OPEN_D, { UTL_ECP_OPEN_D,   UTL_ECP_OPEN_D,	UTL_ECP_OPEN_D },	EVT_NoIOChange,	EVT_OpenToData },
{ UTL_ECP_OPEN_H, 	UTL_ECP_OPEN_H, { UTL_ECP_OPEN_H,   UTL_ECP_OPEN_H,	UTL_ECP_OPEN_H },	EVT_NoIOChange,	EVT_OpenToHigh },
{ UTL_ECP_CLOSE, 	UTL_ECP_CLOSE,  { UTL_ECP_CLOSE,    UTL_ECP_CLOSE,	UTL_ECP_CLOSE },	EVT_NoIOChange,	EVT_CloseWindow },
{ UTL_CP_CONT_H, 	UTL_CP_CONT_H, 	{ UTL_CP_CONT_H,    UTL_CP_CONT_H,	UTL_CP_CONT_H },	EVT_NoIOChange,	EVT_NoDataChange },
{ UTL_CP_CONT_L, 	UTL_CP_CONT_L, 	{ UTL_CP_CONT_L,    UTL_CP_CONT_L,	UTL_CP_CONT_L },	EVT_NoIOChange,	EVT_NoDataChange },
{ UTL_CP_CONT_F, 	UTL_CP_CONT_F, 	{ UTL_CP_CONT_F,    UTL_CP_CONT_F,	UTL_CP_CONT_F },	EVT_NoIOChange,	EVT_NoDataChange },
{ UTL_CP_CONT_FNOT,	UTL_CP_CONT_FNOT, { UTL_CP_CONT_FNOT, UTL_CP_CONT_FNOT,	UTL_CP_CONT_FNOT },	EVT_NoIOChange,	EVT_NoDataChange },

{ UTL_CP_D2, 		UTL_CP_D2, 	{ UTL_CP_D2,        UTL_CP_D2,	        UTL_CP_D2 },		EVT_NoIOChange,	EVT_ChangeToData },
{ UTL_CP_D3, 		UTL_CP_D3, 	{ UTL_CP_D3,        UTL_CP_D3,	        UTL_CP_D3 },		EVT_NoIOChange,	EVT_ChangeToData },
{ UTL_CP_OPEN_D2, 	UTL_CP_OPEN_D2, { UTL_CP_OPEN_D2,   UTL_CP_OPEN_D2,	UTL_CP_OPEN_D2 },	EVT_NoIOChange,	EVT_ChangeToData },
{ UTL_CP_D_HOLD, 	UTL_CP_D_HOLD, 	{ UTL_CP_D_HOLD,     UTL_CP_D_HOLD,	UTL_CP_D_HOLD },	EVT_NoIOChange,	EVT_ChangeToData },
{ UTL_CP_L_HOLD, 	UTL_CP_L_HOLD, 	{ UTL_CP_L_HOLD,     UTL_CP_L_HOLD,	UTL_CP_L_HOLD },	EVT_NoIOChange,	EVT_ChangeToLow },
{ UTL_CP_H_HOLD, 	UTL_CP_H_HOLD, 	{ UTL_CP_H_HOLD,     UTL_CP_H_HOLD,	UTL_CP_H_HOLD },	EVT_NoIOChange,	EVT_ChangeToHigh },
{ UTL_DR_V,		UTL_DR_V,	{ UTL_DR_V,	    UTL_DR_V,	        UTL_DR_V }, 		EVT_DriveOn,	EVT_NoDataChange },

{ UTL_CP_DNOT, 		UTL_CP_DNOT, 	{ UTL_CP_DNOT, 	    UTL_CP_DNOT,	UTL_CP_DNOT },		EVT_NoIOChange,	EVT_ChangeToDataNot },
{ UTL_CP_FNOT, 		UTL_CP_FNOT, 	{ UTL_CP_FNOT, 	    UTL_CP_FNOT,	UTL_CP_FNOT },		EVT_NoIOChange, EVT_ChangeToValid },

{ UTL_DR_D3_NOT,        UTL_DR_D3_NOT,  { UTL_DR_D3_NOT,    UTL_DR_D3_NOT,      UTL_DR_D3_NOT },        EVT_NoIOChange, EVT_ChangeToData },
{ UTL_CP_D2_NOT,        UTL_CP_D2_NOT,  { UTL_CP_D2_NOT,    UTL_CP_D2_NOT,      UTL_CP_D2_NOT },        EVT_NoIOChange, EVT_NoDataChange },
{ UTL_CP_D3_NOT,        UTL_CP_D3_NOT,  { UTL_CP_D3_NOT,    UTL_CP_D3_NOT,      UTL_CP_D3_NOT },        EVT_NoIOChange, EVT_NoDataChange },
{ UTL_SPARE_STATE_59,   UTL_SPARE_STATE_59, { UTL_SPARE_STATE_59, UTL_SPARE_STATE_59, UTL_SPARE_STATE_59 }, EVT_NoIOChange, EVT_NoDataChange },
{ UTL_RESP_XCARE,       UTL_RESP_XCARE, { UTL_RESP_XCARE,   UTL_RESP_XCARE,     UTL_RESP_XCARE },       EVT_NoIOChange,	EVT_NoDataChange },

{ UTL_DR_D2, 	        UTL_DR_D2,      { UTL_DR_D2,        UTL_DR_D2,	        UTL_DR_D2 },	        EVT_NoIOChange,	EVT_ChangeToData },
{ UTL_DR_D2_NOT, 	UTL_DR_D2_NOT,  { UTL_DR_D2_NOT,    UTL_DR_D2_NOT,	UTL_DR_D2_NOT },	EVT_NoIOChange,	EVT_ChangeToData },
{ UTL_DR_D3,            UTL_DR_D3,      { UTL_DR_D3,        UTL_DR_D3,	        UTL_DR_D3 },	        EVT_NoIOChange,	EVT_ChangeToData },
        
{ UTL_LAST_STATE, 	UTL_LAST_STATE, { UTL_LAST_STATE,   UTL_LAST_STATE,	UTL_LAST_STATE },	EVT_NoIOChange,	EVT_NoDataChange },
{ UTL_LAST_STATE, 	UTL_LAST_STATE, { UTL_LAST_STATE,   UTL_LAST_STATE,	UTL_LAST_STATE },	EVT_NoIOChange,	EVT_NoDataChange },
{ UTL_LAST_STATE, 	UTL_LAST_STATE, { UTL_LAST_STATE,   UTL_LAST_STATE,	UTL_LAST_STATE },	EVT_NoIOChange,	EVT_NoDataChange },
{ UTL_LAST_STATE, 	UTL_LAST_STATE, { UTL_LAST_STATE,   UTL_LAST_STATE,	UTL_LAST_STATE },	EVT_NoIOChange,	EVT_NoDataChange }
};

/* ***************************************************************************** */

inline EVT_IOStateControl EVt_GetIOState (UTL_StateType state)
{
    return EVT_UiConversion[state & (~UTL_CONTINUE)].io_control;
}

/* ***************************************************************************** */

inline EVT_DataStateControl EVt_GetDataState (UTL_StateType state)
{
    return EVT_UiConversion[state & (~UTL_CONTINUE)].data_control;
}

/* ***************************************************************************** */

inline UTL_StateType EVt_GetTIState (UTL_StateType state)
{
    return UTL_StateType (EVT_UiConversion[state & (~UTL_CONTINUE)].ti_state | (state & UTL_CONTINUE));
}


/* ***************************************************************************** */

EV_WFDescriptor::
EV_WFDescriptor () : number_of_transitions (0), TrLevel (0), NumSCEdges (0)
{
}


// ***************************************************************************** 

int EV_WFDescriptor::
GenUserDriveWaveform(int which, const char *in, char *out, int out_len)
{
    if ((in != NULL) && (out != NULL) && (which < EVT_TIEntryBiggestSize)) {
	int len = strlen(in);
	if ((len >= 1) && (len <= out_len)) {		// expect callers buffer is as big as the waveform and expect they have more events than just the entry state
	    int ret = 1;
	    out[0] = TranslationTable::EVt_GetEnterType(which, TranslationTable::Drive);		// first entry is TS entry
	    EVT_IOStateControl io_state = EVt_GetIOState(UTL_StateType (out[0]));
	    EVT_DataStateControl data_state = EVt_GetDataState(UTL_StateType  (out[0]));
	    bool CheckEntryState = true;		// reject redundant states until we're past the first transition
	    for (int ii = 1; ii < len; ii++) {
	    	EVT_DataStateControl new_data = EVt_GetDataState(UTL_StateType  (in[ii]));
		EVT_IOStateControl new_io = EVt_GetIOState(UTL_StateType (in[ii]));
		if ((io_state == EVT_NoIOChange) && (new_io == EVT_NoIOChange))
		    return 0;				// Invalid waveform
                /* For the NT accept redundant states after the first transition */
		if (((new_io != io_state) && (new_io != EVT_NoIOChange)) || (!CheckEntryState)) {
		    if ((new_io != io_state) || (io_state == EVT_DriveOn))
		    	out[ret++] = char (EVt_GetTIState(UTL_StateType(in[ii])));			// This should filter out non-events
		    if (new_io != EVT_NoIOChange)
			io_state = new_io;
		    CheckEntryState = false;		// we're past the entry state
		}
		else {
		    if (new_io != EVT_NoIOChange)
			io_state = new_io;
		    if (io_state == EVT_DriveOn) {
			// no io change on first transition, so look at the data
                        if ((new_data != data_state) && (new_data != EVT_NoDataChange)) {
		    	    out[ret++] = char (EVt_GetTIState (UTL_StateType (in[ii])));
			    CheckEntryState = false;	// we're past the entry state
			}
		    }
		    else if ((io_state == EVT_DriveOff) && (new_data != EVT_NoDataChange) && UTL_HasDrive(UTL_StateType(in[ii])))
			return 0;				// Hidden drive edge, invalid waveform
		}
		if (new_data != EVT_NoDataChange)
		    data_state = new_data;
	    }
	    out[ret] = '\0';
	    return ret;
	}
    }
    return 0;
}

// ***************************************************************************** 

int EV_WFDescriptor::
GenUserCompareWaveform(int which, const char *in, char *out, int out_len)
{
    if ((in != NULL) && (out != NULL) && (which < EVT_TIEntryBiggestSize)) {
	int len = strlen(in);
	if ((len >= 1) && (len <= out_len)) {		// expect callers buffer is as big as the waveform and expect they have more events than just the entry state
	    int ret = 1;
	    out[0] = TranslationTable::EVt_GetEnterType(which, TranslationTable::Drive);		// first entry is TS entry
	    EVT_IOStateControl io_state = EVt_GetIOState(UTL_StateType (out[0]));
	    EVT_DataStateControl data_state = EVt_GetDataState(UTL_StateType(out[0]));
	    bool CheckEntryState = true;		// reject redundant states until we're past the first transition
	    for (int ii = 1; ii < len; ii++) {
	    	EVT_DataStateControl new_data = EVt_GetDataState(UTL_StateType(in[ii]));
		EVT_IOStateControl new_io = EVt_GetIOState(UTL_StateType (in[ii]));
                /* For the NT accept redundant states after the first transition */
		if (CheckEntryState) {
			// need to make sure there is not a redundant event between entry and first event unless it is a No event
		    if ((new_data != data_state) || (new_io != io_state) || ((new_data == EVT_NoDataChange) && (new_io == EVT_NoIOChange))) {
			out[ret++] = in[ii];
			CheckEntryState = false;	// we're past the entry state
		    }
		    else
		    	return 0;				// Invalid waveform
		}
		else 
		    out[ret++] = in[ii];
		if (new_data != EVT_NoDataChange)
		    data_state = new_data;
		if (new_io != EVT_NoIOChange)
		    io_state = new_io;
	    }
            if ((ret == 2) && (out[1] == UTL_NO_STATE))
	        out[1] = '\0';			// remove the NO_STATE so lookup matches the FormatTable
            else 
	        out[ret] = '\0';
	    return ret;
	}
    }
    return 0;
}


/* ***************************************************************************** */
/*				EV_MarkerOrders					 */
/* ***************************************************************************** */

EV_MarkerWord::
EV_MarkerWord (EV_MarkerMask mk1, EV_MarkerMask mk2, EV_MarkerMask mk3, EV_MarkerMask mk4)
{
    arr[0] = mk1;
    arr[1] = mk2;
    arr[2] = mk3;
    arr[3] = mk4;
}

/* ***************************************************************************** */

static int EVt_MKTrans[] = {
    EVT_NullMarker,		       /* None */
    0,				       /* Dt1 */
    1,				       /* Dt2 */
    0,				       /* Dt1_Dt2 	Return first valid marker */
    2,				       /* Dt3 */
    0,				       /* Dt1_Dt3 */
    1,				       /* Dt2_Dt3 */
    0,				       /* Dt1_Dt2_Dt3 */
    3,				       /* Dt4 */
    0,				       /* Dt1_Dt4 */
    1,				       /* Dt2_Dt4 */
    0,				       /* Dt1_Dt2_Dt4 */
    2,				       /* Dt3_Dt4 */
    0,				       /* Dt1_Dt3_Dt4 */
    1,				       /* Dt2_Dt3_Dt4 */
    0,				       /* Dt1_Dt2_Dt3_Dt4 */
};

/* ***************************************************************************** */

inline boolean evM_GreaterThan (EV_MarkerMask ref, EV_MarkerMask comp) 
{
    return boolean (ref > comp);
}


/* ***************************************************************************** */

inline boolean 
evM_ValidMask (const EV_MarkerWord & mask, int index)
{
    return ((index >= 0) && (index < EVT_MaxNumMarkers) && (mask.arr[index] != EVT_NullMkMask) ? TRUE : FALSE);
}



/* ***************************************************************************** */
/* ***************************************************************************** */

char * EVT_TILookupItem::
GetTransitions() const 
{ 
  return (char *)Transitions.dref(); 
}

// ***************************************************************************** 
// EV_WaveformValidate class

EV_WaveformValidate::
EV_WaveformValidate(WFV_TableType type) : BaseSharedObject(), Lookup(), TableType(type), Index2HWType(BASE_SHMINFO, 0), 
						HWType2Index(BASE_SHMINFO, -1), NumWFs(0), Events(BASE_SHMINFO), 
						ValidFlags(BASE_SHMINFO, 0), HWTypeData(BASE_SHMINFO, -1), UserNames(BASE_SHMINFO),
						HWTypeLinkList(BASE_SHMINFO, -1)
{
}

EV_WaveformValidate::
~EV_WaveformValidate()
{
    NumWFs = 0;
}

int EV_WaveformValidate::
AddWaveform(int hw_index, const char *events, int hwtype_data)
{
    if ((hw_index >= 0) && (hw_index < HWTypeLinkList.GetSize()) && (events != NULL) && (strlen(events) > 0)) {
	EV_ASSERT0(hw_index < 32, "EV_WaveformValidate::AddWaveform - Unable to use more than 32 unique hardware types.");
	int wf_index = -1;
	if (Lookup.Find(events, (TransMajorId &)wf_index) == FALSE) {		// new waveform, allocate space for it and add it to the Lookup
	    wf_index = NumWFs;
	    Events[wf_index].strcpy(events, BASE_SHMINFO);
	    (void)Lookup.Insert(events);
	    NumWFs++;
	}
	if (wf_index >= 0) {
	    if  ((ValidFlags[wf_index] & (1 << hw_index)) == 0) {
		ValidFlags[wf_index] |= (1 << hw_index);
		HWTypeData[wf_index][hw_index] = hwtype_data;
		return wf_index;
	    }
	}
    }
    return -1;
}

void EV_WaveformValidate::
PreSize(int index)
{
    if (index >= 0) {
	(void)Events[index];
	ValidFlags.PreSize(index);
	int width = Index2HWType.GetSize() - 1;
	if (width < 0)
	    width = 0;
	HWTypeData.PreSize(index, width);
	Lookup.PreSize(index);
    }
}

EV_WaveformValidate::WFV_TableType EV_WaveformValidate::
GetWaveformType() const
{
    return TableType;
}

int EV_WaveformValidate::
GetNumHardwareTypes() const
{
    return Index2HWType.GetSize();
}

int EV_WaveformValidate::
GetHardwareType(int hw_index) const
{
    if ((hw_index >= 0) && (hw_index < Index2HWType.GetSize()))
	return Index2HWType[hw_index];
    return -1;
}
 
int EV_WaveformValidate::
GetHardwareIndex(int hwtype, const char *user_name) const
{
    if ((hwtype >= 0) && (hwtype < HWType2Index.GetSize())) {
	int hw_index = HWType2Index[hwtype];
	if ((user_name == NULL) || (strlen(user_name) < 1))
	    return hw_index;
	while(hw_index >= 0) {
	    const char *uname = UserNames[hw_index].GetString();
	    if ((uname != NULL) && (strcmp(uname, user_name) == 0))
		return hw_index;
	    hw_index = HWTypeLinkList[hw_index];
	}
    }
    return -1;
}

int EV_WaveformValidate::
GetNumWaveforms() const
{
    return NumWFs;
}

const char *EV_WaveformValidate::
GetWaveformEvents(int wf_index) const
{
    if ((wf_index >= 0) && (wf_index < NumWFs))
	return Events[wf_index].GetString();
    return NULL;
}

bool EV_WaveformValidate::
ValidWaveform(int wf_index, int hwtype, const char *user_name) const
{
    if ((wf_index >= 0) && (wf_index < NumWFs)) {
    	if (hwtype >= 0) {				// hwtype was specified, qualify return by hwtype
	    int hw_index = GetHardwareIndex(hwtype, user_name);
	    if ((hw_index >= 0) && (ValidFlags[wf_index] & (1 << hw_index)))
		return true;
	    return false;
    	}
	return true;
    }
    return false;
}

const char *EV_WaveformValidate::
GetUserNameString(int wf_index) const
{
    if ((wf_index >= 0) && (wf_index < NumWFs)) {
	int num_user_names = UserNames.LargestDefined() + 1;
	std::string ret;
	int num = 0;
	for (int ii = 0; ii < num_user_names; ii++) {
	    if (ValidFlags[wf_index] & (1 << ii)) {		// user name is valid for this waveform
		const char *uname = UserNames[ii].GetString();
		if ((uname != NULL) && (strlen(uname) > 0)) {
		    if (num > 0)
			ret += ", ";
		    ret += uname;
		    num++;
		}
	    }
	}
	if (num > 0)
	    return EV_Buffer::Submit(ret.c_str());
    }
    return "";
}

int EV_WaveformValidate::
GetHWTypeData(int wf_index, int hw_index) const
{
    if ((wf_index >= 0) && (wf_index < NumWFs)) {
	if ((hw_index >= 0) && (hw_index < HWTypeLinkList.GetSize()))
	    return HWTypeData[wf_index][hw_index];
    }
    return -1;
}


int EV_WaveformValidate::
FindWaveform(const char *events) const
{
    int ret =  0;
    ((EV_WaveformValidate *)this) -> Lookup.Sort();
    if ((events != NULL) && (strlen(events) > 0) && ((EV_WaveformValidate *)this) -> Lookup.Find(events, (TransMajorId &)ret))
	return ret;
    return -1;
}

int EV_WaveformValidate::
FindTail(int hw_index) const
{
    if ((hw_index >= 0) && (hw_index < HWTypeLinkList.GetSize())) {
	int next = HWTypeLinkList[hw_index];
	int hindex = hw_index;
	while(next >= 0) {
	    hindex = next;
	    next = HWTypeLinkList[hindex];
	}
	return hindex;
    }
    return -1;
}

int EV_WaveformValidate::
ReportUserName(int hwtype, const char *user_name)
{
    if ((hwtype >= 0) && (user_name != NULL) && (strlen(user_name) > 0)) {
    	int hw_index = GetHardwareIndex(hwtype, user_name);
	if (hw_index < 0) {
	  				// Add HWType if needed
	    if ((hwtype >= HWType2Index.GetSize()) || (HWType2Index[hwtype] < 0)) {
		hw_index = Index2HWType.GetSize();
		HWTypeLinkList[hw_index] = -1;
		Index2HWType[hw_index] = hwtype;
		HWType2Index[hwtype] = hw_index;
		UserNames[hw_index].strcpy(user_name, BASE_SHMINFO);
		if (NumWFs > 0)
		    HWTypeData.PreSize(NumWFs - 1, hw_index);
		return hw_index;
	    }
	    				// Add user name index
	    int tail = FindTail(HWType2Index[hwtype]);
	    tr_assert (tail >= 0);
	    hw_index = HWTypeLinkList.GetSize();
	    HWTypeLinkList[tail] = hw_index;
	    HWTypeLinkList[hw_index] = -1;
	    UserNames[hw_index].strcpy(user_name, BASE_SHMINFO);
	    Index2HWType[hw_index] = hwtype;
	    if (NumWFs > 0)
		HWTypeData.PreSize(NumWFs - 1, hw_index);
	}
	return hw_index;
    }
    return -1;
}

const char *EV_WaveformValidate::
GetUserName(int hw_index) const
{
    if (hw_index >= 0) {
	if (hw_index < UserNames.GetSize())
	    return UserNames[hw_index].GetString();
	int hw_type = Index2HWType[hw_index];
	if (hw_type >= 0)
	    return UTL_RESOURCE_MANAGER_PORTAL::instance() -> GetHardwareTypeName(hw_type);
    }
    return NULL;
}

void EV_WaveformValidate::
DebugDump (FILE *fout, int indent) const
{
    for (int wf = 0; wf < NumWFs; wf++) {
        const char *events = GetWaveformEvents(wf);
        const char *user_names = GetUserNameString(wf);
        if ((events != NULL) && (user_names != NULL)) {
            int len = strlen(events);
            fprintf(fout, "%sWF %4d: ", EV_NS(BaseSharedObject::Indent(indent)), wf);
            for (int ii = 0; ii < len; ii++)
                if (ii > 0) 
                    fprintf(fout, ", %20s", EV_NS(UTL_StateName(UTL_StateType(events[ii]))));
                else
                    fprintf(fout, "%20s", EV_NS(UTL_StateName(UTL_StateType(events[ii]))));
            fprintf(fout, "\n%sAvailable: %s\n", EV_NS(BaseSharedObject::Indent(indent+1)), EV_NS(user_names));
        }
    }
}
