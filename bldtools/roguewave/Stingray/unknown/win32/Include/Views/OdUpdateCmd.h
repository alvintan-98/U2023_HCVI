/////////////////////////////////////////////////////////////////////////////
//@doc CODUpdateCommand
//@module OdUpdateCmd.h | Interface of the <c CODUpdateCommand> class.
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
// <nl>Created: 01/98
// 
/////////////////////////////////////////////////////////////////////////////

#ifndef __ODUPDATECMD_H__
#define __ODUPDATECMD_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

/////////////////////////////////////////////////////////////////////////////

//@enum OD_UPDATE_FLAGS | The type of update performed by a <c CODUpdateCommand>.
enum OD_UPDATE_FLAGS
{
	OD_UPDATE_ALL,				//@emem Update all of the currently visible components in the model.
	OD_UPDATE_CURRENT_POS,		//@emem Update the list components in their current positions.
	OD_UPDATE_OLD_AND_NEW_POS,	//@emem Update the list of components in both their old and new positions.
	OD_UPDATE_DIAGRAM_SIZE,		//@emem Updates the diagram after a size operation was performed.
	OD_UPDATE_PAGE_SETTINGS,	//@emem Updates the diagram after the page settings have been altered.
	OD_UPDATE_DIAGRAM_INIT		//@emem Perform the diagram's initial update.
};

/////////////////////////////////////////////////////////////////////////////
// CODUpdateCommand
//
//@class Notification command for a set of components.
//
//@base public | CODCommand
//
class CODUpdateCommand : public CODCommand
{
	MVC_DECLARE_COMMAND()

// Construction/Destruction
public:
	//@cmember
	/* Constructor. */
	CODUpdateCommand(CODModel* pModel);
	//@cmember
	/* Destructor. */
	virtual ~CODUpdateCommand();

// Operations
public:
	//@cmember
	/* Make a copy of this command. */
	virtual sfl::MvcCommand* Dup() const;

	//@cmember
	/* Get an informational string providing command information for logging purposes. */
	virtual void Sprint(CString& strCmd);
};

/////////////////////////////////////////////////////////////////////////////

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODUPDATECMD_H__

/////////////////////////////////////////////////////////////////////////////
