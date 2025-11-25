/////////////////////////////////////////////////////////////////////////////
//@doc OdCommandIds
//@module OdCommandIds.h | Command IDs.
// 
// Objective Views<tm>
// <nl>Copyright (C) 1999, 2002 Rogue Wave Software Inc.               
// 
// This source code is only intended as a supplement to the Objective 
// Views User's Guide and related electronic documentation provided with 
// the library. See these sources for detailed information regarding the 
// Objective Views product.
// 
// Author: William Loeb
// <nl>Created: 02/98
// 
/////////////////////////////////////////////////////////////////////////////

#ifndef __ODCOMMANDIDS_H__
#define __ODCOMMANDIDS_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

/////////////////////////////////////////////////////////////////////////////
// Command IDs

#define OD_COMMAND_BASE		 0x0000

#define OD_CMD_MOVE          OD_COMMAND_BASE + 1	// CODMoveCommand
#define OD_CMD_ROTATE        OD_COMMAND_BASE + 2	// CODRotateCommand
#define OD_CMD_SCALE         OD_COMMAND_BASE + 3	// CODScaleCommand
#define OD_CMD_INSERT_VERTEX OD_COMMAND_BASE + 4	// CODInsertVertexCommand
#define OD_CMD_DELETE_VERTEX OD_COMMAND_BASE + 5	// CODDeleteVertexCommand
#define OD_CMD_MOVE_VERTEX   OD_COMMAND_BASE + 6	// CODMoveVertexCommand
#define OD_CMD_PROPERTY      OD_COMMAND_BASE + 7	// CODPropertyCommand
#define OD_CMD_FONT          OD_COMMAND_BASE + 8	// CODFontCommand
#define OD_CMD_NAME          OD_COMMAND_BASE + 9	// CODNameCommand
#define OD_CMD_TEXT          OD_COMMAND_BASE + 10	// CODTextCommand
#define OD_CMD_TRANSPARENCY  OD_COMMAND_BASE + 11	// CODTransparencyCommand
#define OD_CMD_LINK          OD_COMMAND_BASE + 12	// CODLinkCommand
#define OD_CMD_UPDATE        OD_COMMAND_BASE + 13	// CODUpdateCommand
#define OD_CMD_INSERT        OD_COMMAND_BASE + 14	// CODInsertCommand
#define OD_CMD_DELETE        OD_COMMAND_BASE + 15	// CODDeleteCommand
#define OD_CMD_GROUP         OD_COMMAND_BASE + 16	// CODGroupCommand
#define OD_CMD_UNGROUP       OD_COMMAND_BASE + 17	// CODUngroupCommand
#define OD_CMD_ORDER         OD_COMMAND_BASE + 18	// CODOrderCommand
#define OD_CMD_MACRO         OD_COMMAND_BASE + 19	// CODMacroCommand
#define OD_CMD_ALIGN         OD_COMMAND_BASE + 20	// CODAlignCommand
#define OD_CMD_MOVE_PORT     OD_COMMAND_BASE + 21	// CODMovePortCommand
#define OD_CMD_SIZE          OD_COMMAND_BASE + 22	// CODSizeCommand
#define OD_CMD_SPACING       OD_COMMAND_BASE + 23	// CODSpacingCommand
#define OD_CMD_SCRIPTLANG    OD_COMMAND_BASE + 24	// CODScriptLangCommand

#define OD_CUSTOM_COMMAND_BASE  0x0400

/////////////////////////////////////////////////////////////////////////////

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODCOMMANDIDS_H__

/////////////////////////////////////////////////////////////////////////////
