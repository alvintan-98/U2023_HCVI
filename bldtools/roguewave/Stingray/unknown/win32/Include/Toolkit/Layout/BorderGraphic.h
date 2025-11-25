/////////////////////////////////////////////////////////////////////////////
// BorderGraphic.h : Declaration of node border drawing classes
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
// Description:  Declaration of node border drawing classes
//

#ifndef __SECLAYOUTNODE_BORDER_GRAPHIC_H___
#define __SECLAYOUTNODE_BORDER_GRAPHIC_H___

// Header Includes
#include "toolkit\Layout\Border.h"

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

// Constants

// Macros

// Types

// Forward Declarations

/////////////////////////////////////////////////////////////////////////////
// ISECBorderWrapper

//
// Interface providing rudimentary wrapper manipulation
//

class ISECBorderWrapper {
public:
	virtual ~ISECBorderWrapper() {}

	virtual void ShowWrapper(BOOL bShow=TRUE,BOOL bRealizeChange=TRUE)=0;
	virtual BOOL GetWrapperVisible()=0;
};

/////////////////////////////////////////////////////////////////////////////
// SECLayoutNodeBorderSpace

//
//	SECLayoutNode
//		|
//		SECLayoutNodeDCBase
//			|
//			SECLNBorder_T<SECLayoutNodeDCBase>  ISECBorderWrapper
//						|					  |
//						SECLayoutNodeBorderSpace
//

//
// Core logic to draw empty borderspace around a child node.
//

class SECLayoutNodeBorderSpace : public SECLNBorder_T<SECLayoutNodeDCBase>,
								 public ISECBorderWrapper
{
public:
	SECLayoutNodeBorderSpace();
	virtual ~SECLayoutNodeBorderSpace();

	// Current border node orientation. More useful for the derived class.
	enum BorderOrientation { top, bottom, left, right, none };

	void SetDefBorderSize(UINT nLeft,UINT nTop,UINT nRight,UINT nBottom);
	void GetDefBorderSize(UINT& nLeft,UINT& nTop,UINT& nRight,UINT& nBottom);

	// Implementation of ISECBorderWrapper
	virtual void ShowWrapper(BOOL bShow=TRUE,BOOL bRealizeChange=TRUE);
	virtual BOOL GetWrapperVisible() { return m_bShowWrapper; }

	//---------------------------------------------------------------------//
	// 							 Overrides								   //
	//---------------------------------------------------------------------//
protected:
	virtual CRect OnRecalcLayout(const CRect& rectDesired,BOOL bChildNegotiate,
								 BOOL bStrictRecalc);
	virtual void OnDrawNode(HDC hDC,const CRect& rectDraw);

	//---------------------------------------------------------------------//
	// 							 Overridables							   //
	//---------------------------------------------------------------------//

	virtual void UpdateBorderSizes(UINT nLeft,UINT nTop,UINT nRight,UINT nBottom);
	virtual void OnDrawBorderRegion(HDC hDC,const CRect& rectDraw,CRect& rectOld,
									BorderOrientation orientation);
	virtual void OnInvalidateOldBorderRect(const CRect& rectNew,CRect& rectOld);
	virtual void OnInvalidateRect(const CRect& rcErase);

	//---------------------------------------------------------------------//
	// 						Protected Implementation					   //
	//---------------------------------------------------------------------//
protected:
	// Member Functions
	void UpdateBorderSizes();
	virtual void CalcBorderRects(const CRect& rectNode,BOOL bHorzOrientation,
									CRect& rectLeft,CRect& rectRight,
									CRect& rectTop,CRect& rectBottom);
	BOOL RectContained(const CRect& rcParent,const CRect& rcChild);

	// Member Variables
	BOOL m_bHorizontal,m_bShowWrapper;
	UINT m_nDefBorderThickLeft,m_nDefBorderThickTop,
		 m_nDefBorderThickRight,m_nDefBorderThickBottom;
	CRect m_rectDrawLeft,m_rectDrawTop,m_rectDrawBottom,m_rectDrawRight;
	CRect m_rectDrawLeftOld,m_rectDrawRightOld,m_rectDrawTopOld,m_rectDrawBottomOld;
};

/////////////////////////////////////////////////////////////////////////////
// SECLNBorderClientEdge

// Specialization of SECLayoutNodeBorderSpace designed to draw a small 3d
// border client edge around a particular contained node

class SECLNBorderClientEdge : public SECLayoutNodeBorderSpace,
							  public SECParentOfNegotiableChildNode {
public:
	SECLNBorderClientEdge();
	virtual ~SECLNBorderClientEdge();
	void SetBorderEdgesToDraw(BOOL bDrawLeft,BOOL bDrawTop,BOOL bDrawRight,BOOL bDrawBottom);
	void SetBorderEdgesToDraw(BOOL bDrawLeftRight,BOOL bDrawTopBottom);
	void GetBorderEdgesToDraw(BOOL& bDrawLeft,BOOL& bDrawTop,BOOL& bDrawRight,BOOL& bDrawBottom);
	
protected:
	// SECLayoutNodeBorderSpace Overrides
	virtual CRect OnRecalcLayout(const CRect& rectDesired,BOOL bChildNegotiate,
								 BOOL bStrictRecalc);
	virtual void UpdateBorderSizes(UINT nLeft,UINT nTop,UINT nRight,UINT nBottom);
	virtual void OnDrawBorderRegion(HDC hDC,const CRect& rectDraw,CRect& rectOld,
									BorderOrientation orientation);
	virtual void OnInvalidateRect(const CRect& rcErase);

	// New Overridables
	virtual void OnDrawExteriorPadding(HDC hDC,const CRect& rectDraw,
									BOOL bHorz,BorderOrientation orientation);
	virtual void OnDrawClientEdge(HDC hDC,const CRect& rectDraw,
									BOOL bHorz,BorderOrientation orientation,
									CPen* pPenOutside,CPen* pPenInside);
	virtual void OnDrawInteriorPadding(HDC hDC,const CRect& rectDraw,
									BOOL bHorz,BorderOrientation orientation);

	// Implementation variables
	BOOL m_bDrawLeft,m_bDrawTop,m_bDrawRight,m_bDrawBottom;
	UINT m_nExteriorPad,m_nEdgeSize,m_nInteriorPad;
	CPen m_penHilite,m_penShadow;

	// Implementation Member Functions
	virtual BOOL IsValidOrientation(BorderOrientation orientation,BOOL& bHorz);
	virtual CRect CalcDrawingRect(const CRect& rectBorderTotal,
									UINT nStartPad,UINT nStopPad,
									BorderOrientation orientation);
};

/////////////////////////////////////////////////////////////////////////////
// SECLayoutNodeGripper

//
//	SECLayoutNode
//		|
//		SECLayoutNodeDCBase
//			|
//			SECLNBorder_T<SECLayoutNodeDCBase>
//				|		
//				SECLayoutNodeBorderSpace
//					|
//					SECLayoutNodeGripper
//


//
// SECLayoutNodeGripper class (see also SECLayoutNode base class)
// This derivation of SECLayoutNode provides the implementation
// for DC drawing in the layout node tree.
//

// 
// Extension of SECLayoutNodeBorderSpace that also draws 
// a 3 dimensional dragging gripper.
//

//@doc SECLayoutNodeGripper 
//@class Internal Class. Refer only to the exported static functions below.
class SECLayoutNodeGripper : public SECLayoutNodeBorderSpace					 
{
	//---------------------------------------------------------------------//
	// 						   Public Interface							   //
	//---------------------------------------------------------------------//
public:

	// Initialization/Destruction
	SECLayoutNodeGripper();
	virtual ~SECLayoutNodeGripper();

	// Attributes

	//	...Publicly accessible member variables...

	// Accessors
	//	...Get and Set functions...	
	void SetGripperOrientation(BorderOrientation orientation);
	BorderOrientation GetGripperOrientation() { return m_GripperOrientation; }
	void SetGripperThickness(UINT nThickness);
	UINT GetGripperThickness() { return m_nGripperThickness; }

	// Default single gripper setting

	//@cmember
	/* Enable "Rebar-Style" single gripper look */
	static void SetSingleGripperDefault(BOOL bEnable=TRUE);

	//@cmember
	/* Get current "Rebar-Style" single gripper setting */
	static BOOL GetSingleGripperDefault();

	// Single gripper override for a specific object (otherwise default)
	void SetSingleGripper(BOOL bEnable=TRUE) { m_bSingleGripper=bEnable; }
	BOOL GetSingleGripper() { return m_bSingleGripper; }

	// Operations

	// Internal Types
	
	// Cached gripper subcomponent positional awareness
	class SECGripperComponents {
	public:
		SECGripperComponents() 
			{	m_rectGripperOutside=m_rectGripperInside=CRect(0,0,0,0); }

		CRect m_rectGripperOutside,m_rectGripperInside;
	};

	// Internal settings for gripper component calcs
	class SECGripperInternalZones {
	public:
		SECGripperInternalZones() 
			{m_nZone1=m_nZone2=m_nZone3=m_nZone4=m_nZoneA=m_nZoneB=0; }

		UINT m_nZone1,m_nZone2,m_nZone3,m_nZone4;
		UINT m_nZoneA,m_nZoneB;
	};	
	
	// Overrides
	virtual void SetNodeHorizontal(BOOL bHorz=TRUE,BOOL bRecurse=FALSE);

	//---------------------------------------------------------------------//
	// 							 Overrides								   //
	//---------------------------------------------------------------------//
protected:
	virtual CRect OnRecalcLayout(const CRect& rectDesired,BOOL bChildNegotiate,
								 BOOL bStrictRecalc);
	virtual void OnInvalidateRect(const CRect& rcErase);
	virtual void UpdateBorderSizes(UINT nLeft,UINT nTop,UINT nRight,UINT nBottom);

protected:
	// Overridables
	virtual SECGripperInternalZones* CreateGripperZoneInfo() { return new SECGripperInternalZones; }
	virtual SECGripperComponents* CreateGripperComponents() { return new SECGripperComponents; }
	virtual void OnDrawBorderRegion(HDC hDC,const CRect& rectDraw,CRect& rectOld,
									BorderOrientation orientation);
	virtual void OnDrawBorderRegionGripper(HDC hDC,const CRect& rectDraw,
									BorderOrientation orientation,
									SECGripperComponents* pComponents);
	
	//---------------------------------------------------------------------//
	// 						Protected Implementation					   //
	//---------------------------------------------------------------------//
protected:

	// Implementation Member Variables
	BorderOrientation m_GripperOrientation;
	UINT m_nGripperThickness;
	SECGripperComponents* m_pGripperSubComponents;
	BOOL m_bSingleGripper;
	static m_bSingleGripperDefault;
	
	// Implementation Member Functions
	virtual void RecalcGripperComponents(const CRect& rectGripper,
									BorderOrientation orient,
									SECGripperComponents* pComponents);
	virtual void CalcInternalGripperZones(SECGripperInternalZones* pZoneInfo,
									UINT nThicknessPrimary,UINT nThicknessSecondary,
									BorderOrientation orient);
	virtual void CalcInternalGripperZonesSingle(SECGripperInternalZones* pZoneInfo,
									UINT nThicknessPrimary,UINT nThicknessSecondary,
									BorderOrientation orient);
	virtual void CalcGripperComponentsHorz(const CRect& rectGripper,
									SECGripperInternalZones* pZoneInfo,
									SECGripperComponents* pComponents);
	virtual void CalcGripperComponentsVert(const CRect& rectGripper,
									SECGripperInternalZones* pZoneInfo,
									SECGripperComponents* pComponents);

	//---------------------------------------------------------------------//
	// 						  Base Class Overrides						   //
	//---------------------------------------------------------------------//

	//---------------------------------------------------------------------//
	// 						Private Implementation						   //
	//---------------------------------------------------------------------//
private:
};

/////////////////////////////////////////////////////////////////////////////
// SECLayoutNodeGripperEx

// Extension of SECLayoutNodeGripper that supports close/expand buttons

// CWnd
//	|
//	SECWndPlugIn					... (see above)
//		|							|
//		SECWndListener		SECLayoutNodeGripper
//			|					|
//			SECLayoutNodeGripperEx

//
// Extension of SECLayoutNodeGripper that also draws a "close" and
// "expand" owner-draw pushbutton for additional state manipulation.
//
// Note: Window listener class mixed in to provess mouse events to
// these ownerdraw buttons

class SECLayoutNodeGripperEx :	public stingray::foundation::SECWndListener,
								public SECLayoutNodeGripper
{
public:
	SECLayoutNodeGripperEx();

	// Override to plugin to the window as well.
	virtual void SetNodeOwnerHWND(HWND hWndOwner);

	void SetExpandVisible(BOOL bEnable=TRUE) { m_bExpandButtonVisible=bEnable; }
	BOOL GetExpandVisible() 	{ return m_bExpandButtonVisible; }
	void SetCloseVisible(BOOL bEnable=TRUE) 	{ m_bCloseButtonVisible=bEnable; }
	BOOL GetCloseVisible()		{ return m_bCloseButtonVisible; }	
	void SetExpandExpandable(BOOL bEnable=TRUE) { m_bExpandButtonDoExpand=bEnable; }
	BOOL GetExpandExpandable()	{ return m_bExpandButtonDoExpand; }
	void SetExpandEnabled(BOOL bEnable=TRUE) 	{ m_bExpandButtonEnabled=bEnable; }
	BOOL GetExpandEnabled() 	{ return m_bExpandButtonEnabled; }
	void SetCloseEnabled(BOOL bEnable=TRUE) 	{ m_bCloseButtonEnabled=bEnable; }
	BOOL GetCloseEnabled() 		{ return m_bCloseButtonEnabled; }

	// Cached gripper subcomponent positional awareness
	class SECGripperComponentsEx : public SECLayoutNodeGripper::SECGripperComponents {
	public:
		SECGripperComponentsEx() : SECGripperComponents()
			{	m_rectCloseButton=m_rectExpandButton=CRect(0,0,0,0); }
		CRect m_rectCloseButton;
		CRect m_rectExpandButton;
	};

	// Internal settings for gripper component calcs
	class SECGripperInternalZonesEx : public SECLayoutNodeGripper::SECGripperInternalZones {	
	public:
		SECGripperInternalZonesEx() : SECGripperInternalZones() 
			{ 	m_nZoneEx1=m_nZoneEx2=m_nZoneEx3=m_nZoneExA=m_nZoneExB=
				m_nZoneExC=m_nZoneExD=m_nZoneExE=0; }
		UINT m_nZoneEx1,m_nZoneEx2,m_nZoneEx3;
		UINT m_nZoneExA,m_nZoneExB,m_nZoneExC,m_nZoneExD,m_nZoneExE;
	};	

	// Overridables
	virtual void OnCloseButtonPushed();
	virtual void OnExpandButtonPushed();

// Generated message map functions
protected:
	//{{AFX_MSG(SECLayoutNodeGripperEx)
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

protected:
	// Overrides to insert Ex types
	virtual SECGripperInternalZones* CreateGripperZoneInfo() { return new SECGripperInternalZonesEx; }
	virtual SECGripperComponents* CreateGripperComponents() { return new SECGripperComponentsEx; }

	virtual void OnDrawBorderRegionGripper(HDC hDC,const CRect& rectDraw,
									BorderOrientation orientation,
									SECGripperComponents* pComponents);
	virtual void CalcInternalGripperZones(SECGripperInternalZones* pZoneInfo,
									UINT nThicknessPrimary,UINT nThicknessSecondary,
									BorderOrientation orient);
	virtual void CalcGripperComponentsHorz(const CRect& rectGripper,
									SECGripperInternalZones* pZoneInfo,
									SECGripperComponents* pComponents);
	virtual void CalcGripperComponentsVert(const CRect& rectGripper,
									SECGripperInternalZones* pZoneInfo,
									SECGripperComponents* pComponents);
	virtual UINT GetGripperExpandState(BorderOrientation orientation);
	virtual UINT GetGripperCloseState(BorderOrientation orientation);
	virtual BOOL GetGripperCloseRect(CRect& rect);
	virtual BOOL GetGripperExpandRect(CRect& rect);

protected:
	BOOL m_bCloseButtonVisible,m_bExpandButtonVisible;
	BOOL m_bCloseButtonEnabled;
	BOOL m_bExpandButtonDoExpand,m_bExpandButtonEnabled;
	BOOL m_bCloseButtonPushGraphic,m_bExpandButtonPushGraphic;

	BOOL m_bPushCloseInProgress,m_bPushExpandInProgress;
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


#endif //__SECLAYOUTNODE_BORDER_GRAPHIC_H___
