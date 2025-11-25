/////////////////////////////////////////////////////////////////////////////
//@doc CODOrderCommand
//@module OdOrderCmd.h | Declaration of the <c CODOrderCommand> object.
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
#pragma once
#ifndef __ODORDERCMD_H__
#define __ODORDERCMD_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

/////////////////////////////////////////////////////////////////////////////
// CODOrderCommand

//@class Changes the z-order of components in a model. The z-order determines
// the order in which the diagram components are drawn. The components drawn
// first will appear like they are behind the components drawn later.
//@base public | CODIndexedCommand
class CODOrderCommand : public CODIndexedCommand
{
	MVC_DECLARE_COMMAND()

public:
	//@cmember
	/* Constructor. */
	CODOrderCommand(CODModel* pModel);
	//@cmember
	/* Destructor. */
	virtual ~CODOrderCommand();

// Attributes
protected:
	//@cmember
	/* The type of ordering this command is performing. */
	OD_ORDER m_nOrder;

public:
	//@cmember
	/* Gets the order type. */
	OD_ORDER GetOrder() const;
	//@cmember
	/* Sets the order type. */
	void SetOrder(const OD_ORDER nOrder);

// Operations
public:
	//@cmember
	/* Change the order of the components. */
	virtual BOOL Execute();

	//@cmember
	/* Restore the components to their previous places in the z-order. */
	virtual BOOL Unexecute();

	//@cmember
	/* Make a copy of this command. */
	virtual sfl::MvcCommand* Dup() const;

	//@cmember
	/* Print information on this command for logging purposes. */
	virtual void Sprint(CString& strCmd);
};

///////////////////////////////////////////////////////////////////////////
// CODOrderCommand inline methods

//@mfunc Get the type of ordering being performed.
//@rdesc The order type: front, back, forward or backward.
//@xref <t OD_ORDER>
inline OD_ORDER CODOrderCommand::GetOrder() const
{
	return m_nOrder;
}

//@mfunc Set the type of ordering being performed.
//@rdesc void
//@parm The order setting: front, back, forward or backward.
//@xref <t OD_ORDER>
inline void CODOrderCommand::SetOrder(const OD_ORDER nOrder)
{
	m_nOrder = nOrder;
}

/////////////////////////////////////////////////////////////////////////////

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODORDERCMD_H__

/////////////////////////////////////////////////////////////////////////////
