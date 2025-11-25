/////////////////////////////////////////////////////////////////////////////
//@doc CODViewport
//@module OdViewport.h | Interface of the <c CODViewport> class.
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
// <nl>Created: 11/97
// 
/////////////////////////////////////////////////////////////////////////////
#pragma once

#ifndef __ODVIEWPORT_H__
#define __ODVIEWPORT_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

class CODController;
class CODWndComponent;

/////////////////////////////////////////////////////////////////////////////
// CODViewport
//
//@class The viewport renders the model to an area of a window. The viewport
// takes care of preparing a device context for rendering in the
// <mf CODViewport::OnPrepareDC> method. The <mf CODViewport::Draw> method
// performs the rendering to a device context. The viewport contains various
// other helper methods that draw different aspects of the view, such as the
// grid, selection handles, page boundaries, and background.
//
// The viewport contains mapping mode and extent ratio information that allow
// it uses to prepare the device context. The mapping mode and extents are
// used to map logical coordinates to device coordinates. The viewport also
// contains a <c CODRuler> object that uses the coordinate mapping
// information to provide methods for converting to and from real-world
// measurements and logical units.
//
//@base public | MvcViewport
//
class CODViewport : public sfl::MvcViewport
{
//@access Constructors & Destructor
public:
	//@cmember
	/* Constructor. */
	CODViewport();
	//@cmember
	/* Destructor. */
	virtual ~CODViewport();

//@access Attributes
protected:
	//@cmember
	/* Angle snap. */
	BOOL m_bAngleSnap;
	//@cmember
	/* Snap to grid. */
	BOOL m_bSnapToGrid;
	//@cmember
	/* Grid is visible. */
	BOOL m_bGridVisible;
	//@cmember
	/* Horizontal grid spacing. */
	CODMeasure m_gridSpacingX;
	//@cmember
	/* Vertical grid spacing. */
	CODMeasure m_gridSpacingY;
	//@cmember
	/* Grid color. */
	COLORREF m_crGridColor;
	//@cmember
	/* Current viewport rubber-band selection mode. */
	OD_SELECTION_MODE m_selectionMode;
	//@cmember
	/* Indicates if page boundaries are visible. */
	BOOL m_bPagesVisible;

	//@cmember
	/* Padding to go around lines for selection. */
	int m_nPadding;
	//@cmember
	/* Size of the control and vertex handles. */
	CSize m_sizeHandles;

	//@cmember
	/* Minimum zoom percentage */
	int m_nZoomMin;
	//@cmember
	/* Maximum zoom percentage */
	int m_nZoomMax;
	//@cmember
	/* Percentage to zoom in or out. */
	int m_nZoomIncrement;

	//@cmember
	/* Default property set */
	CODPropertySet m_setDefProperties;

	//@cmember
	/* Paste insertion point. */
	CPoint m_ptPasteInsPoint;

	//@cmember
	/* Page dimensions in logical units. */
	CSize m_szPageDimensions;

	//@cmember
	/* Pointer to ruler object for this viewport. */
	CODRuler* m_pRuler;

	//@cmember
	/* Enum representing desired direction of positive Y-Axis */
	sfl::YAxisDirection m_YAxisDirection;

// Operations
public:

	/////////////////////////////////////////////////////////////////////////
	//@access Initialization

	//@cmember
	/* Initializes the viewport. */
	virtual void OnInitialUpdate();

	//@cmember
	/* Creates the controller that works with this viewport. */
	virtual BOOL CreateController();

	/////////////////////////////////////////////////////////////////////////
	//@access Attribute Access

	//@cmember
	/* Creates the window component as a child of the viewport's owner window. */
	virtual BOOL CreateChildWnd(CODWndComponent* pWndComp);
	//@cmember
	/* Destroys the window of a windowed component */
	virtual BOOL DestroyChildWnd(CODWndComponent* pWndComp);

	//@cmember
	/* Creates the window components as children of the viewport's owner window for the 
	   all windowed components in a brunch from the given component */
	virtual BOOL CreateChildrenWnds(CODComponent* pComp);
	//@cmember
	/* Destroys the window components for the 
	   all windowed components in a brunch from the given component */
	virtual BOOL DestroyChildrenWnds(CODComponent* pComp);

	/////////////////////////////////////////////////////////////////////////
	//@access Attribute Access

	//@cmember
	/* Returns the pointer to the model this viewport is observing. */
	CODModel* GetCanvasModel();
	//@cmember
	/* Returns the controller that handles user interaction for this viewport. */
	CODController* GetCanvasCtlr();

	//@cmember
	/* Returns the pointer to the model this viewport is observing. */
	CODModel* GetModel();
	//@cmember
	/* Returns the controller that handles user interaction for this viewport. */
	CODController* GetCtlr();

	//@cmember
	/* Return a pointer to the ruler. */
	CODRuler* GetRuler();

	//@cmember
	/* Returns TRUE if angle snap is on. */
	BOOL GetAngleSnap() const;
	//@cmember
	/* Sets angle snap on or off. */
	void SetAngleSnap(BOOL bAngleSnap);

	/////////////////////////////////////////////////////////////////////////
	//@access Size and position

	//@cmember
	/* Centers the viewport on a set of components. */
	void CenterOnComponents(CODComponentSet* pCompSet);
	//@cmember
	/* Changes the viewport size to match the size of the model. */
	virtual BOOL SizeToModel();
	//@cmember
	/* Determines if a diagram page is blank */
	virtual BOOL PageIsBlank(int nPageIndex);
	//@cmember
	/* Returns bounding rectangle in MM_HIMETRIC units. */
	virtual CRect GetHiMetricBounds() const;
	//@cmember
	/* Determines the aspect ratio of the viewport. */
	virtual CSize GetAspectRatio();

	/////////////////////////////////////////////////////////////////////////
	//@access Grid Management

	//@cmember
	/* Returns TRUE if the grid is visible. */
	BOOL GetGridVisible() const;
	//@cmember
	/* Sets whether the grid is visible. */
	void SetGridVisible(BOOL bGridVisible);

	//@cmember
	/* Returns TRUE if snap to grid is on. */
	BOOL GetSnapToGrid() const;
	//@cmember
	/* Set snap to grid on or off. */
	void SetSnapToGrid(BOOL bSnapToGrid);

	//@cmember
	/* Gets the horizontal grid spacing. */
	void GetHorizontalGridSpacing(float& fGridSpacingX) const;
	//@cmember
	/* Gets the horizontal grid spacing. */
	const CODMeasure& GetHorizontalGridSpacing() const;
	//@cmember
	/* Sets the horizontal grid spacing. */
	void SetHorizontalGridSpacing(float fGridSpacingX);
	//@cmember
	/* Sets the horizontal grid spacing. */
	void SetHorizontalGridSpacing(const CODMeasure& gridSpacingX);

	//@cmember
	/* Gets the vertical grid spacing. */
	void GetVerticalGridSpacing(float& fGridSpacingY) const;
	//@cmember
	/* Gets the vertical grid spacing. */
	const CODMeasure& GetVerticalGridSpacing() const;
	//@cmember
	/* Sets the vertical grid spacing. */
	void SetVerticalGridSpacing(float fGridSpacingY);
	//@cmember
	/* Sets the vertical grid spacing. */
	void SetVerticalGridSpacing(const CODMeasure& gridSpacingY);

	//@cmember
	/* Return minimum logical grid spacing value. */
	virtual CODMeasure GetMinGridSpacing() const;
	//@cmember
	/* Return maximum logical grid spacing value. */
	virtual CODMeasure GetMaxGridSpacing() const;
	//@cmember
	/* Return the minimum grid spacing in pixels. */
	virtual CSize GetMinGridPelSpacing() const;
	//@cmember
	/* Return the minimum grid spacing in pixels. */
	virtual CSize GetMaxGridPelSpacing() const;

	//@cmember
	/* Gets the color of the grid. */
	COLORREF GetGridColor();
	//@cmember
	/* Sets the color of the grid. */
	void SetGridColor(COLORREF crGridColor);

	//@cmember
	/* Finds the closest grid point to the point passed in. */
	CPoint FindClosestGridPoint(CPoint point);

	/////////////////////////////////////////////////////////////////////////
	//@access Component Selection

	//@cmember
	/* Gets the current viewport rubber-band selection mode. */
	OD_SELECTION_MODE GetSelectionMode() const;
	//@cmember
	/* Sets the current viewport rubber-band selection mode. */
	void SetSelectionMode(OD_SELECTION_MODE selectionMode);

	//@cmember
	/* Creates a polygon that represents a control handle. */
	virtual void CreateHandlePolygon(CPoint ptHandle, LPPOINT lpPolygon);
	//@cmember
	/* Creates a rectangle that represents a control handle. */
	virtual CRect CreateHandleRect(CPoint ptHandle);
	//@cmember
	/* Draw the control handles for a list of components. */
	virtual void DrawHandles(CDC* pDC, CODComponentSet* pCompSet,
	                         CODComponent* pAnchor, const CRect &rcUpdate);
	//@cmember
	/* Called when the set of selected components changes. */
	virtual void UpdateSelection(CODComponentSet* pCompSet);

	//@cmember
	/* Gets paste insertion point (point at which components
	   are inserted when paste command issued.*/
	CPoint GetPasteInsertionPoint() const;
	//@cmember
	/* Sets paste insertion point (point at which components 
	   are inserted when paste command issued. */
	void SetPasteInsertionPoint(CPoint ptPasteInsPoint);

	/////////////////////////////////////////////////////////////////////////
	//@access Default Properties

	//@cmember
	/* Gets pointer to viewport's set of default properties. */
	CODPropertySet* GetDefProperties();

	//@cmember
	/* Sets viewport's default properties. */
	void SetDefProperties(CODPropertySet* pDefProperties);

	//@cmember
	/* Initializes a component with the viewport's default set of properties. */
	void InitCompProperties(CODComponent* pComp);

	//@cmember
	/* Initializes a set of components with the viewport's 
	   default set of properties. */
	void InitCompProperties(CODComponentSet* pCompSet);

	/////////////////////////////////////////////////////////////////////////
	//@access Unit Conversion

	//@cmember
	/* Converts points to logical units. */
	int PointsToLog(const int nPoints, BOOL bVertical = TRUE);
	//@cmember
	/* Converts logical units to points. */
	int LogToPoints(const int nLog, BOOL bVertical = TRUE);

	//@cmember
	/* Converts pixels to inches. */
	float PointsToInches(int nPoints, BOOL bWidth);
	//@cmember
	/* Converts inches to pixels. */
	int InchesToPoints(float fInches, BOOL bWidth);

	/////////////////////////////////////////////////////////////////////////
	//@access Rendering

	//@cmember
	/* Readies the device context for subsequent rendering 
	   or logical to device coordinate mapping. */
	virtual void PrepareDC(CDC* pDC, const BOOL bEnableZooming = TRUE);

	//@cmember
	/* Convert any real-world measurements, such as points, 
	   to logical units using the given device context.*/
	virtual void CalculateLogicalUnits(CDC* pDC);

	//@cmember
	/* Draw the viewport to a device context. */
	virtual void Draw(CDC* pDC);
	//@cmember
	/* Draw a rectangular area of the viewport to a device context. */
	virtual void DrawRect(CDC* pDC, const CRect& rcUpdate);
	//@cmember
	/* Draws a set of components onto a given device context. */
	virtual void DrawComponents(CDC* pDC, CODComponentSet* pCompSet = NULL);
	//@cmember
	/* Draws the grid. */
	virtual void DrawGrid(CDC* pDC, const CRect &rcUpdate);
	//@cmember
	/* Draws the X and Y axes. */
	virtual void DrawAxes(CDC* pDC, const CRect &rcUpdate);	
	//@cmember
	/* Draws the background component. */
	virtual void DrawBkgndComponent(CDC* pDC, const CRect &rcUpdate);
	//@cmember
	/* Draw page boundaries */
	virtual void DrawPageBounds(CDC* pDC, const CRect &rcUpdate);
	//@cmember
	/* Erase the background with the background color. */
	virtual void EraseBkgnd(CDC* pDC, const CRect& rcUpdate);
	//@cmember
	/* Erase the background with the background color. */
	void EraseBkgnd(CDC* pDC);
	//@cmember
	/* Get the color used to fill the area outside of the diagram */
	virtual COLORREF GetOutOfBoundsColor() const;
	//@cmember
	/* Draw the viewport to a metafile device context. */
	virtual void DrawMetafile(CDC* pDC);
	//@cmember
	/* Creates a metafile DC and draws the set of components into it. */
	virtual CMetaFileDC* CreateMetafile(CODComponentSet& setComponents);

	//@cmember
	/* Draws the tracking for components that are being moved. */
	virtual BOOL TrackMovement(CODComponentSetTracker* pSetTracker, int nOffsetX, int nOffsetY);
	//@cmember
	/* Draws the tracking for components that are being rotated. */
	virtual void TrackRotation(CODComponentSetTracker* pSetTracker, int nAngle);
	//@cmember
	/* Draws the tracking for components that are being scaled. */
	virtual void TrackScaling(CODComponentSetTracker* pSetTracker, float fScaleX, float fScaleY,
	                          OD_CONTROL_POINT nControlPoint);
	//@cmember
	/* Draws the tracking for a component whose vertex is being moved. */
	virtual OD_MOVEVERTEX_RC TrackMovingVertex(CODComponentSetTracker* pSetTracker, int nVertexIndex, int nOffsetX, int nOffsetY);
	//@cmember
	/* Draw tracking for a set of components. */
	virtual void DrawTracking(CODComponentSetTracker* pSetTracker);
	//@cmember
	/* Draw tracking for a set of components. */
	virtual void EraseTracking(CODComponentSetTracker* pSetTracker);

	//@cmember
	/* Clip the given rectangle to the virtual size of the viewport. */
	virtual void ClipToVirtualBounds(CRect& rcClip);

	/////////////////////////////////////////////////////////////////////////
	//@access Invalidation

	//@cmember
	/* Redraws the entire viewport. */
	void UpdateAll();
	//@cmember
	/* Draws the given components and invalidates their regions */
	void UpdateComponents(CODComponentSet* pCompSet);
	//@cmember
	/* Draws the given components */
	CRect DrawComponents(CODComponentSet* pCompSet);
	//@cmember
	/* Invalidate the area occupied by the given set of components */
	void InvalidateComponents(CODComponentSet* pCompSet);

	/////////////////////////////////////////////////////////////////////////
	//@access Hit Testing

	//@cmember
	/* Returns a pointer to the topmost component that contains 
	   the point, or NULL if there is no component at the point.*/
	virtual CODComponent* ComponentHitTest(CPoint ptHit);
	//@cmember
	/* Checks if one of the control handles of a selected component
	   hit is at the point.*/
	virtual CODComponent* ControlHandleHitTest(CPoint ptHit, int& nHandleIndex);
	//@cmember
	/* Checks to see if a component's edges have been hit. */
	virtual CODComponent* EdgeHitTest(CPoint ptHit, int& nEdgeIndex);
	//@cmember
	/* Returns a pointer to the topmost port that contains the point, 
	   or NULL if there is no port at the point.*/
	CODPortComponent* PortHitTest(CPoint ptHit, const int nSlop);

	/////////////////////////////////////////////////////////////////////////
	//@access Zooming

	//@cmember
	/* Zoom in on a given rectangle */
	void ZoomIn(const CRect& rcZoom);
	//@cmember
	/* Increase magnification by 25% */
	void ZoomIn(CPoint ptDev);
	//@cmember
	/* Decrease magnification by 25% */
	void ZoomOut(CPoint ptDev);
	void ZoomToComponents(CODComponentSet* pCompSet);
	//@cmember
	/* Get minimum and maximum zoom percentages */
	void GetZoomRange(int& nZoomMin, int& nZoomMax);
	//@cmember
	/* Sets the minimum and maximum zoom percentages */
	void SetZoomRange(int nZoomMin, int nZoomMax);
	//@cmember
	/* Set logical scaling as percent magnification */
	virtual CSize SetMagnification(const int nPctX, const int nPctY);

	/////////////////////////////////////////////////////////////////////////
	//@access Pagination

	//@cmember
	/* Returns TRUE if page boundaries are visible. */
	BOOL GetPagesVisible() const;
	//@cmember
	/* Sets whether page boundaries are visible. */
	void SetPagesVisible(BOOL bPagesVisible);

	//@cmember
	/* Calculate the page dimensions in logical units based on 
	   page settings in the diagram model. */
	virtual void CalcPageDimensions();
	//@cmember
	/* Returns the page dimensions in logical units. */
	void GetPageDimensions(int& nPageWidth, int& nPageLength) const;
	//@cmember
	/* Returns the page dimensions in logical units. */
	CSize GetPageDimensions() const;
	//@cmember
	/* Returns the page count based on the diagram's page info. */
	int GetPageCount();
	//@cmember
	/* Returns the page boundaries given a page number. */
	CRect GetPageBounds(const int nPageNo);
	//@cmember
	/* Returns the page margins. */
	CRect GetPageMargins();

	/////////////////////////////////////////////////////////////////////////
	//@access File export

	//@cmember
	/* Writes contents of viewport to an enhanced metafile. */
	virtual BOOL WriteMetafile(CFile& outFile, LPCTSTR lpszDescription = NULL);
	//@cmember
	/* Draws contents of viewport to an image. */
	virtual BOOL DrawImage(sfl::SECImage* pImage, CDC* pDC = NULL);

	/////////////////////////////////////////////////////////////////////////
	//@access Callbacks

	//@cmember
	/* Called when the model that this viewport observes is changed. */
	virtual void OnUpdate(sfl::IMvcSubject* pSubject, sfl::IMvcMessage* pMsg);
	//@cmember
	/* Called when the mapping mode or extents are modified. */
	virtual void OnUpdateMappingMode();

	//@cmember
	/* Readies the device context for subsequent rendering or logical 
	   to device coordinate mapping. */
	virtual void OnPrepareDC(CDC* pDC);
	//@cmember
	/* Readies the device context for subsequent rendering or logical 
	   to device coordinate mapping. */
	virtual void OnPrepareDC(CDC* pDC, CPrintInfo* pInfo);

	/////////////////////////////////////////////////////////////////////////
	//@access Printing

	//@cmember
	/* Prepares the diagram for printing. */
	virtual BOOL PreparePrinting(CPrintInfo* pInfo);
	//@cmember
	/* Prints the diagram. */
	virtual void Print(CDC* pDC, CPrintInfo* pInfo);
	//@cmember
	/* Cleanup when printing is finished. */
	virtual void EndPrinting(CDC* pDC, CPrintInfo* pInfo);

	/////////////////////////////////////////////////////////////////////////
	//@access Overrides

	//@cmember
	/* Set the total virtual size in logical units */
	virtual void SetVirtualSize(int cx,int cy);
	inline void SetVirtualSize(const CSize& szVirtual)
			{ SetVirtualSize(szVirtual.cx, szVirtual.cy); }
	//@cmember
	/* Get the total virtual size in logical units */
	virtual CSize GetVirtualSize() const;

	//@cmember
	/* Set the total virtual size in logical units */
	virtual void SetVirtualOrigin(int x,int y);
	inline void SetVirtualOrigin(const CPoint& ptVirtualOrg)
			{ SetVirtualOrigin(ptVirtualOrg.x, ptVirtualOrg.y); }
	//@cmember
	/* Get the location of the virtual origin in logical units. */
	virtual CPoint GetVirtualOrigin() const;


	//@cmember
	/* Returns the direction of the positive Y axis */
	virtual sfl::YAxisDirection GetYAxisDirection() const;
	
	//@cmember
	/* Sets the direction of the positive Y Axis*/
	virtual void SetYAxisDirection(sfl::YAxisDirection direction);

	//@cmember
	/* Returns a pointer to the event factory for this viewport. */
	virtual sfl::CEventFactory* GetEventFactory();
};

/////////////////////////////////////////////////////////////////////////////
// CODViewport inline methods

//@mfunc Gets the model this viewport observes
//@rdesc A pointer to the diagram model.
inline CODModel* CODViewport::GetCanvasModel() 
{ 
	return (CODModel*)m_pModel; 
}

//@mfunc Gets the controller that handles user interaction for
// for this viewport.
//@rdesc A pointer to the diagram controller.
inline CODController* CODViewport::GetCanvasCtlr() 
{ 
	return (CODController*)m_pCtlr; 
}

//@mfunc Gets the model this viewport observes
//@rdesc A pointer to the diagram model.
//@comm This function is obsolete. Use <mf CODViewport::GetCanvasModel>
// instead.
inline CODModel* CODViewport::GetModel() 
{ 
	return (CODModel*)m_pModel; 
}

//@mfunc Gets the controller that handles user interaction for
// for this viewport.
//@rdesc A pointer to the diagram controller.
//@comm This function is obsolete. Use <mf CODViewport::GetCanvasCtlr>
// instead.
inline CODController* CODViewport::GetCtlr() 
{ 
	return (CODController*)m_pCtlr; 
}

//@mfunc Return a pointer to the ruler.
//@rdesc Pointer to a ruler object.
inline CODRuler* CODViewport::GetRuler()
{
	return m_pRuler;
}

//@mfunc Checks if the grid is visible.
//@rdesc TRUE if the grid is visible.
inline BOOL CODViewport::GetGridVisible() const 
{ 
	return m_bGridVisible; 
}

//@mfunc Sets whether the grid is visible or not.
//@rdesc void
//@parm TRUE to show the grid, FALSE to hide it.
inline void CODViewport::SetGridVisible(BOOL bGridVisible) 
{ 
	m_bGridVisible = bGridVisible; 
}

//@mfunc Returns TRUE if page boundaries are visible.
//@rdesc TRUE if page boundaries are visible.
inline BOOL CODViewport::GetPagesVisible() const
{
	return m_bPagesVisible;
}

//@mfunc Sets whether page boundaries are visible.
//@rdesc void
//@parm TRUE to show page boundaries, FALSE to hide them.
inline void CODViewport::SetPagesVisible(BOOL bPagesVisible)
{
	m_bPagesVisible = bPagesVisible;
}

//@mfunc Checks if snap to grid is on.
//@rdesc TRUE if snap to grid is on.
inline BOOL CODViewport::GetSnapToGrid() const 
{ 
	return m_bSnapToGrid; 
}

//@mfunc Turns snap to grid on or off.
//@rdesc void
//@parm TRUE to turn snap to grid on, FALSE to turn it off.
inline void CODViewport::SetSnapToGrid(BOOL bSnapToGrid) 
{ 
	m_bSnapToGrid = bSnapToGrid; 
}

//@mfunc Checks whether angle snap is on.
//@rdesc TRUE if angle snap is on.
inline BOOL CODViewport::GetAngleSnap() const 
{ 
	return m_bAngleSnap; 
}

//@mfunc Turns angle snap on or off.
//@rdesc void
//@parm TRUE to turn angle snap on, FALSE to turn it off.
inline void CODViewport::SetAngleSnap(BOOL bAngleSnap) 
{ 
	m_bAngleSnap = bAngleSnap; 
}

//@mfunc Gets the horizontal spacing of the grid.
//@syntax inline void CODViewport::GetHorizontalGridSpacing(float& fGridSpacingX) const
//@syntax inline const CODMeasure& CODViewport::GetHorizontalGridSpacing() const 
//@parm float& | fGridSpacingX | The variable in which to place the grid spacing.
//@rdesc void, or the horizontal spacing of the grid.

inline void CODViewport::GetHorizontalGridSpacing(float& fGridSpacingX) const
{ 
	CODMeasure val(m_pRuler->GetUnitOfMeasure(), m_gridSpacingX);
	fGridSpacingX = (float) val;
}

inline const CODMeasure& CODViewport::GetHorizontalGridSpacing() const 
{ 
	return m_gridSpacingX;
}

//@mfunc Sets the horizontal grid spacing.
//@syntax inline void CODViewport::SetHorizontalGridSpacing(float fGridSpacingX)
//@syntax inline void CODViewport::SetHorizontalGridSpacing(const CODMeasure& gridSpacingX)
//@rdesc void
//@parm float | fGridSpacingX | The new horizontal spacing of the grid.
//@parm const CODMeasure& | gridSpacingX | The new horizontal spacing of the grid as a measure object.

inline void CODViewport::SetHorizontalGridSpacing(float fGridSpacingX) 
{ 
	CODMeasure val(m_pRuler->GetUnitOfMeasure(), fGridSpacingX);
	m_gridSpacingX.Convert(val);
}

inline void CODViewport::SetHorizontalGridSpacing(const CODMeasure& gridSpacingX)
{ 
	m_gridSpacingX = gridSpacingX;
}

//@mfunc Gets the vertical spacing of the grid.
//@syntax inline void CODViewport::GetVerticalGridSpacing(float& fGridSpacingX) const
//@syntax inline const CODMeasure& CODViewport::GetVerticalGridSpacing() const 
//@parm float& | fGridSpacingY | The variable in which to place the grid spacing.
//@rdesc void, or the vertical spacing of the grid.

inline void CODViewport::GetVerticalGridSpacing(float& fGridSpacingY) const 
{ 
	CODMeasure val(m_pRuler->GetUnitOfMeasure(), m_gridSpacingY);
	fGridSpacingY = (float) val;
}

inline const CODMeasure& CODViewport::GetVerticalGridSpacing() const 
{ 
	return m_gridSpacingY;
}

//@mfunc Sets the vertical grid spacing.
//@syntax inline void CODViewport::SetVerticalGridSpacing(float fGridSpacingX)
//@syntax inline void CODViewport::SetVerticalGridSpacing(const CODMeasure& gridSpacingX)
//@rdesc void
//@parm float | fGridSpacingY | The new vertical spacing of the grid.
//@parm const CODMeasure& | gridSpacingY | The new vertical spacing of the grid as a measure object.

inline void CODViewport::SetVerticalGridSpacing(float fGridSpacingY) 
{ 
	CODMeasure val(m_pRuler->GetUnitOfMeasure(), fGridSpacingY);
	m_gridSpacingY.Convert(val);
}

inline void CODViewport::SetVerticalGridSpacing(const CODMeasure& gridSpacingY)
{ 
	m_gridSpacingY = gridSpacingY;
}

//@mfunc Gets the color of the grid.
//@rdesc The grid color.
inline COLORREF CODViewport::GetGridColor() 
{ 
	return m_crGridColor; 
}

//@mfunc Sets the color of the grid.
//@rdesc void
//@parm The new grid color.
inline void CODViewport::SetGridColor(COLORREF crGridColor) 
{ 
	m_crGridColor = crGridColor; 
}

//@mfunc Gets the current viewport rubber-band selection mode.
//@rdesc Current selection mode.
//@xref <t OD_SELECTION_MODE>
inline OD_SELECTION_MODE CODViewport::GetSelectionMode() const
{
	return m_selectionMode;
}

//@mfunc Sets the current viewport rubber-band selection mode.
//@rdesc void
//@parm New current selection mode.
//@xref <t OD_SELECTION_MODE>
inline void CODViewport::SetSelectionMode(OD_SELECTION_MODE selectionMode)
{
	m_selectionMode = selectionMode;
}

//@mfunc Gets the component paste insertion point.
//@rdesc Insertion point.
inline CPoint CODViewport::GetPasteInsertionPoint() const
{
	return m_ptPasteInsPoint;
}

//@mfunc Sets the component paste insertion point.
//@rdesc void
//@parm Insertion point.
inline void CODViewport::SetPasteInsertionPoint(CPoint ptPasteInsPoint)
{
	m_ptPasteInsPoint = ptPasteInsPoint;
}

//@mfunc Get minimum and maximum zoom percentages
//@rdesc void
//@parm Out parameter returns minimum zoom percentage
//@parm Out parameter returns maximum zoom percentage
inline void CODViewport::GetZoomRange(int& nZoomMin, int& nZoomMax)
{
	nZoomMin = m_nZoomMin;
	nZoomMax = m_nZoomMax;
}

//@mfunc Sets the minimum and maximum zoom percentages
//@rdesc void
//@parm The new minimum zoom percentage
//@parm The new maximum zoom percentage
inline void CODViewport::SetZoomRange(int nZoomMin, int nZoomMax)
{
	m_nZoomMin = nZoomMin;
	m_nZoomMax = nZoomMax;
}

//@mfunc Get the color used to fill the area outside of the diagram
//@rdesc COLORREF
inline COLORREF CODViewport::GetOutOfBoundsColor() const
{
	return RGB(128,128,128);
}

//@mfunc Returns the page dimensions in logical units.
//@syntax inline void CODViewport::GetPageDimensions(int& nPageWidth, int& nPageLength) const
//@syntax inline CSize CODViewport::GetPageDimensions() const
//@rdesc void, or a CSize object containing the width and lenth of the page.
//@parm int& | nPageWidth | Output parameter for page width.
//@parm int& | nPageLength | Output parameter for page length.

inline void CODViewport::GetPageDimensions(int& nPageWidth, int& nPageLength) const
{
	nPageWidth = m_szPageDimensions.cx;
	nPageLength = m_szPageDimensions.cy;
}

inline CSize CODViewport::GetPageDimensions() const
{
	return m_szPageDimensions;
}

inline void CODViewport::OnPrepareDC(CDC* pDC)
{
	PrepareDC(pDC, TRUE);
}

//@mfunc Clip the given rectangle to the virtual size of the viewport.
//@rdesc void
//@parm Rectangle to clip.
//@comm This function clips the given rectangle to the virtual size
// of the viewport. The area outside the clipping rectangle for the
// viewport is typically filled in with a gray background.
inline void CODViewport::ClipToVirtualBounds(CRect& rcClip)
{
	CSize szVirtual = GetVirtualSize();
	CPoint ptVirtualOrg = GetVirtualOrigin();
	rcClip.left = _ODMAX(rcClip.left, ptVirtualOrg.x);
	rcClip.top = _ODMAX(rcClip.top, ptVirtualOrg.y);
	rcClip.right = _ODMIN(rcClip.right, ptVirtualOrg.x + szVirtual.cx);
	rcClip.bottom = _ODMIN(rcClip.bottom, ptVirtualOrg.y + szVirtual.cy);
	rcClip.NormalizeRect();
}

//@type CODBufferedViewport | Subclasses <c CODViewport> and adds support
// for buffered screen updates to the viewport. Uses the MvcBufferedWrapper_T
// template class.
typedef sfl::MvcBufferedWrapper_T<CODViewport> CODBufferedViewport;

//@type CODScrollViewport | This typedef instantiates the MvcScrollWrapper_T
// with CODBufferedViewport as the parameter. It subclasses <c CODBufferedViewport>
// and adds scrolling capabilities using the MVC scroll wrapper class.
typedef sfl::MvcScrollWrapper_T<CODBufferedViewport> CODScrollViewport;

//@type CODDiagramViewportBase | Defined as <t CODViewport> for backward
// compatibility with Objective Views name.
typedef CODViewport CODDiagramViewportBase;

//@type CODDiagramViewport | Defined as <t CODBufferedViewport> for backward
// compatibility with Objective Views name.
typedef CODBufferedViewport CODDiagramViewport;

/////////////////////////////////////////////////////////////////////////////

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODVIEWPORT_H__

/////////////////////////////////////////////////////////////////////////////
