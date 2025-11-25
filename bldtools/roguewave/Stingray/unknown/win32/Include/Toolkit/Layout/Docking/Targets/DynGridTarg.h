/////////////////////////////////////////////////////////////////////////////
// DynGridTarg.h : Declaration of dynamic grid docking target classes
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
// Description:  Declaration of dynamic grid docking target classes
//

#ifndef __SECLAYOUT_DOCK_DYNGRID_TARG_H__
#define __SECLAYOUT_DOCK_DYNGRID_TARG_H__

// Header Includes
#include "toolkit\Layout\DynGrid2d.h"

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

// Forward Declarations
class SECDefDockTargetBase;

/////////////////////////////////////////////////////////////////////////////
// SECDynGridLineTarget

//
// SECLayoutNode		ISECOffNodeHitTest	
//		|					|	
//	SECLNDynamicGridLine	|		ISECDockTarget
//			|				|		|
//		SECLNDynamicGrid2d	|	SECDefDockTargetBast
//				|			|	|
//				SECDynGridLineTarget
//

class SECDynGridLineTarget : 	public SECLNDynamicGrid2d, 
								public SECDefDockTargetBase,
								public ISECOffNodeHitTest
{
public:	
	SECDynGridLineTarget();
	virtual ~SECDynGridLineTarget() {}
	
	// Get/Set the new line threshold values
	void SetNewLineThreshold(float fPctLineWithin,UINT nThresholdOutside);
	void GetNewLineThreshold(float &fPctLineWithin,UINT &nThresholdOutside);

	// Implementation of ISECOffNodeHitTest
	virtual BOOL AcceptOffNodeHit(const CPoint& ptNodeTest);

	// SECLayoutNode overrides	
	virtual int AddLayoutNode(SECLayoutNode* pNodeToAdd,
							SECDynGridInsertConstraints& InsertConstraint);
	virtual int RemoveLayoutNode(SECLayoutNode* pNodeToRemove);	

	void SetFrameDockSite(SECFrameDockingFeatureBase::DockSite site) { m_dockSite=site; }
	virtual BOOL CalcChildDockConstraints(SECLayoutNode* pChild,
								SECDockInsertionConstraints& cnstr);

	// static members
	static void SetUsePreferredValues(BOOL bUse);
	static void SetPreferredDockHeight(DWORD dwHeight);
	static void SetPreferredDockWidth(DWORD dwWidth);

	static BOOL GetUsePreferredValues();
	static DWORD GetPreferredDockHeight();
	static DWORD GetPreferredDockWidth();


protected:
	// SECDefDockTargetBast overrides
	virtual BOOL InsertDockingNode(SECLayoutNode* pNodeInsert,
									const CPoint& ptNodeInsert,
									const CPoint& ptScreenInsert,
									BOOL bTrueDock,
									SECLNDockingMgr* pDockMgr,
									const SECDockInProgressInfo& DockingInfo);
	virtual BOOL RestoreStateFromBeforePrediction(SECLayoutNode* pNode);

	// Implementation Functions	
	virtual BOOL QueryInsertNewLine(const CPoint& ptNodeInsert,
									SECDynGridInsertConstraints& Constraints);
	virtual BOOL TestPointWithinThreshold(SECLayoutNode* pNodeTest,
									const CPoint& ptNodeTest,
									SECDynGridInsertConstraints& Constraints,
									BOOL bPointWithinNode);
	
	// Implementation Variables
	UINT m_nNewLineThresholdOutside;
	float m_fPctNewLineThresholdWithin;
	SECLayoutNode* m_pLastInsertionChild;
	BOOL m_bRestoreNonStretchModeOnFirstAdd;
	int m_nRestoreNonStretchSize;
	SECFrameDockingFeatureBase::DockSite m_dockSite;
	stingray::foundation::SECRect m_rcBeforePrediction;

	static BOOL m_bUsePrefValues;
	static DWORD m_dwPrefHeight;
	static DWORD m_dwPrefWidth;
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


#endif //__SECLAYOUT_DOCK_DYNGRID_TARG_H__
