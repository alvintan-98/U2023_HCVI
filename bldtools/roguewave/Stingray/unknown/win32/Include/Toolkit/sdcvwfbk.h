// 
// Stingray Software Extension Classes
// Copyright © 1999, 2002 Rogue Wave Software Inc.  
// All Rights Reserved
// 
// This source code is only intended as a supplement to the
// Stingray Extension Class product.
// See the SEC help files for detailed information
// regarding using SEC classes.
// 
//  Author:       Daniel Jebaraj
//  Description:  Declarations for ISECVwDockFeedBack and SECVwDockFeedBackOleImp
//  Created:      April 1999
//

#ifdef WIN32

#ifndef __S_DC_VW_FBK_H__
#define __S_DC_VW_FBK_H__

//
// SEC Extension DLL
// Initialize declaration context
//

#ifdef _SECDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA    SEC_DATAEXT
#endif //_SECDLL


// ISECVwDockFeedBack

//@doc ISECVwDockFeedBack 
//@struct Interface for feedback when view docking takes place
//@comm Implement this interface in your derived view to recieve docking feedback
struct ISECVwDockFeedBack
{
	/* Called before docking takes place*/
	virtual void PreDock(CFrameWnd* pFrameOld, CFrameWnd* pFrameNew) = 0; // @field Called before docking takes place
	
	/* Called after docking takes place*/
	virtual void PostDock(CFrameWnd* pFrameNew) = 0; // @field Called after docking takes place
	
	/* Called prior to undocking view*/
	virtual void PreUnDock(CFrameWnd* pFrameOld, CFrameWnd* pFrameNew) = 0; // @field Called prior to undocking view
	
	/* Called after undocking view*/
	virtual void PostUnDock(CFrameWnd* pFrameNew) = 0;  // @field Called after undocking view
};


//@doc SECVwDockFeedBackOleImp 
//@class Interface for feedback when view docking takes place
//@BASE public | ISECVwDockFeedBack
//@comm SECVwDockFeedBackOleImp handles docking feedback to facilitate better
// support for OLE containment when docking views is used. Derive your view
// from this class if you use docking views and have OLE containment support.
class SECVwDockFeedBackOleImp : public ISECVwDockFeedBack
{
public:
	SECVwDockFeedBackOleImp();

	//@cmember
	/* Called before docking takes place*/
	void PreDock(CFrameWnd* pFrameOld, CFrameWnd* pFrameNew);
	
	//@cmember
	/* Called after docking takes place*/
	void PostDock(CFrameWnd* pFrameNew);
	
	//@cmember
	/* Called prior to undocking view*/
	void PreUnDock(CFrameWnd* pFrameOld, CFrameWnd* pFrameNew);
	
	//@cmember
	/* Called after undocking view*/
	void PostUnDock(CFrameWnd* pFrameNew);

protected:
	COleClientItem* m_pUIActiveCItem;

	virtual void PreDockUnDockHelper(CFrameWnd* pFrameOld, CFrameWnd* pFrameNew);
	virtual void PostDockUnDockHelper(CFrameWnd* pFrameNew);

};


//
// SEC Extension DLL
// Reset declaration context
//
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __S_DC_VW_FBK_H__

#endif // WIN32
