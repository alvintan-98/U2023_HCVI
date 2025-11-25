/////////////////////////////////////////////////////////////////////////////
//@doc CODLinkCommand
//@module OdLinkCmd.h | Declaration of the <c CODLinkCommand> object.
// 
// Objective Views<tm>
// <nl>Copyright (C) 1999, 2002 Rogue Wave Software Inc.               
// 
// This source code is only intended as a supplement to the Objective 
// Views User's Guide and related electronic documentation provided with 
// the library. See these sources for detailed information regarding the 
// Objective Views product.
// 
// Author: Jeff Boenig
// <nl>Created: 03/98
// 
/////////////////////////////////////////////////////////////////////////////
#pragma once
#ifndef __ODLINKCMD_H__
#define __ODLINKCMD_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

/////////////////////////////////////////////////////////////////////////////
// CODLinkCommand

//@class Inserts a link component into a model.
//@base public | CODCommand
class CODLinkCommand : public CODCommand
{
	MVC_DECLARE_COMMAND()

public:
	//@cmember
	/* Constructor. */
	CODLinkCommand(CODModel* pModel);
	//@cmember
	/* Destructor. */
	virtual ~CODLinkCommand();

// Operations
public:
	//@cmember
	/* Inserts a link connecting two components. */
	virtual BOOL Execute();

	//@cmember
	/* Creates a command which performs the inverse of this command. */
	virtual sfl::MvcCommand* Inverse() const;

	//@cmember
	/* Make a copy of this link command */
	virtual sfl::MvcCommand* Dup() const;

	//@cmember
	/* Returns a list of components that are affected by this command. */
	virtual void GetUpdateSet(CODComponentSet& setUpdate) const;

	//@cmember
	/* Print information on the insert command for logging purposes. */
	virtual void Sprint(CString& strCmd);

	//@cmember
	/* Set the source port for the link connection. */
	void SetSourcePort(CODPortComponent* pSourcePort);
	//@cmember
	/* Set the target port for the link connection. */
	void SetTargetPort(CODPortComponent* pTargetPort);

	//@cmember
	/* Set points that make up the line. */
	void SetPoints(const CODPointArray& pointArray);
	//@cmember
	/* Set points that make up the line. */
	void SetPoints(const LPPOINT lpPoints, int nCount);

	//@cmember
	/* Sets the representation of the source endpoint. */
	void SetSourceEndpoint(CODEndpoint* pEndpoint);
	//@cmember
	/* Sets the representation of the target endpoint. */
	void SetTargetEndpoint(CODEndpoint* pEndpoint);

	//@cmember
	/* Create the link component to insert into the model. */
	virtual CODLinkComponent* CreateLink();

// Implementation
protected:
	//@cmember
	/* Points that make up the line of the link. */
	LPPOINT m_lpPoints;
	//@cmember
	/* Number of points in the link. */
	int m_nPointCount;
	//@cmember
	/* Port that tail of link will connect to. */
	CODPortComponent* m_pSourcePort;
	//@cmember
	/* Port that head of link will connect to. */
	CODPortComponent* m_pTargetPort;
	//@cmember
	/* Representation of the source endpoint. */
	CODEndpoint* m_pSourceEndpoint;
	//@cmember
	/* Representation of the target endpoint. */
	CODEndpoint* m_pTargetEndpoint;
};

/////////////////////////////////////////////////////////////////////////////

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODLINKCMD_H__

/////////////////////////////////////////////////////////////////////////////
