/////////////////////////////////////////////////////////////////////////////
// DockInfo.h : Declaration of docking utility information classes
//
// Stingray Software Extension Classes
// Copyright © 1999, 2002 Rogue Wave Software Inc.  
// All rights reserved.
//
// This source code is only intended as a supplement to
// the Objective Toolkit Class Reference and related
// electronic documentation provided with the library.
// See these sources for detailed information regarding
// the Objective Toolkit product.
//
// Author:       Mark Isham
// Description:  Declaration of docking utility information classes
//

//
// SECLNDockingMgr
// 

#ifndef __SEC_DOCKING_INFO_H__
#define __SEC_DOCKING_INFO_H__

// Header Includes
#include "Toolkit\Layout\DynGrid.h"
#include "Toolkit\Layout\Docking\Frame\FrameDockBase.h"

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

class ISECBorderTargetParent;

/////////////////////////////////////////////////////////////////////////////
// SECDockInProgressInfo

// An object of this type is used to encapsulate common data used during
// the lifetime of 1 specific docking event.

class SECDockInProgressInfo 
{
public:
	SECDockInProgressInfo();
	virtual ~SECDockInProgressInfo();

	virtual void Reset();

	// Offset from the docking initiator origin for prediction insertion drawing
	CSize m_szOriginPredictOffset;

	// Original node rectangle (in screen coordinates) at the start of the drag
	CRect m_rcScreenNodeBeforeDrag;
	BOOL m_bNodeHorzBeforeDrag;
	
	// Suggested docking rect, optionally configured
	void SetDockingRect(const CRect& rcScreenDock);
	void ClearDockingRect();
	BOOL GetDockingRect(CRect& rcScreenDock) const;
	
protected:	
	BOOL m_bUseDockingRect;
	CRect m_rcScreenDocking;	
};

/////////////////////////////////////////////////////////////////////////////
// SECDockInsertionContraints

// An object of this type is used to facilitate easy insertion of a new
// dockable node into a 2d dynamic gridline docking target option.

//@doc SECCurrencyEdit
//@mfunc SECFrameDockingFeatureBase::DockSite  | SECCurrencyEdit | HasSel | Returns nonzero if the control
// currently has selected text.
//@xref <c SECCurrencyEdit>

//@doc SECDockInsertionConstraints
//@mfunc SECFrameDockingFeatureBase::DockSite | SECDockInsertionConstraints | GetDockSite | 
// Gets the docksite used for next insertion.
//@xref <c SECDockInsertionConstraints> 
//@xref <mf SECFrameDockingFeatureBase::SetDockSite> <mf SECFrameDockingFeature::DockNode>

//@doc SECDockInsertionConstraints 
//@class Advanced docking insertion constraint parameters
//@comm An object of this type can be used to facilitate advanced
// docking insertions with relative ease. In addition, this object
// can be reused for subsequent DockNode operations for multiple
// dock operations with like configurations.
//@BASE public | SECDynGridInsertConstraints
//@xref <c SECFrameDockingFeature>
//@xref <c SECFrameDockingFeatureBase>
//@xref <mf SECFrameDockingFeature::DockNode>
//@xref <mf SECFrameDockingFeatureBase::DockNode>
//@xref <c SECDynGridInsertConstraints>
class SECDockInsertionConstraints : public SECDynGridInsertConstraints {
public:
	SECDockInsertionConstraints();

	//@access Operations

	//@cmember
	/* Copy insertion constraints from a different insertion constraint object. */
	virtual void CopyFromEx(const SECDockInsertionConstraints& Src);

	//@cmember
	/* Reset constraints to acceptable defaults. */
	virtual void Reset();

	//@access Accessors
	//@cmember
	/* Preset the dock site id used for next insertion. */
	void SetDockSite(DWORD dwDockSite);

	//@cmember
	/* Preset the dock site used for next insertion */
	inline void SetDockSite(SECFrameDockingFeatureBase::DockSite site) { m_DockSite=site; }

	//@cmember
	/* Get the dock site configured for next insertion */
	inline SECFrameDockingFeatureBase::DockSite GetDockSite() const { return m_DockSite; }
	
protected:
	SECFrameDockingFeatureBase::DockSite m_DockSite;
};

/////////////////////////////////////////////////////////////////////////////
// SECDockingNodeConstraints

// Administrated by the docking manager, a SECDockingNodeConstraints object 
// contains information unique to 1 specific dockable node and will survive 
// throughout the lifetime of that dockable node. 1 docking node constraint
// object is mapped to each dockable node that participates in the
// docking framework.

class SECDockingNodeConstraints 
{
public:
	SECDockingNodeConstraints();
	virtual ~SECDockingNodeConstraints();
	virtual void LoadFromInsertCnstr(const SECDockInsertionConstraints& InsertConstraints);

	BOOL m_bSizableWhenDocked;

	// Floating MRU rectangle	
	void SetMRUFloatRect(const CRect& rcScreenMRU);
	void ClearMRUFloatRect();
	BOOL GetMRUFloatRect(CRect& rcScreenMRU);

	// Floating Caption Behavior
	BOOL m_bHideOnClose;	// defaults to TRUE
	BOOL m_bCloseEnabled;	// defaults to TRUE

	// Docked MRU constraints
	void SetMRUDockCnstr(const SECDockInsertionConstraints& DockCnstr);
	void SetMRUDockCnstr(SECLayoutNode* pNode);
	void ClearMRUDockCnstr();
	BOOL GetMRUDockCnstr(SECDockInsertionConstraints& DockCnstr);

	// Border Client awareness (optional)
	ISECBorderTargetParent* GetBorderTargetParent() { return m_pBorderTargetParent; }
	void SetBorderTargetParent(ISECBorderTargetParent* pBTP) { m_pBorderTargetParent=pBTP; }
	
protected:	
	BOOL m_bFloatMRUEnabled,m_bDockMRUEnabled;
	CRect m_rcScreenFloatMRU;
	SECDockInsertionConstraints m_DockCnstrMRU;
	ISECBorderTargetParent* m_pBorderTargetParent;
};

/////////////////////////////////////////////////////////////////////////////

//
// SEC Extension DLL
// Reset declaration context
//

#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR


#endif //__SEC_DOCKING_INFO_H__
