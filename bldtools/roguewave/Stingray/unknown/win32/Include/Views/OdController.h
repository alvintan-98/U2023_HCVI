/////////////////////////////////////////////////////////////////////////////
//@doc CODController
//@module OdController.h | Declaration of the <c CODController>
// class.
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
#ifndef __ODCONTROLLER_H__
#define __ODCONTROLLER_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

//@enum State of the controller.
enum OD_STATE
{
	OD_SELECT_READY,		//@emem Ready to select.
	OD_SELECT_START,		//@emem Start a rectangle selection.
	OD_SELECTING,			//@emem Selecting with a rectangle.
	OD_ROTATE_READY,		//@emem Ready to rotate.
	OD_ROTATE_START,		//@emem Start a rotation operation.
	OD_ROTATING,			//@emem In the process of rotating.
	OD_MOVE_START,			//@emem Start a move operation.
	OD_MOVING,				//@emem In the process of moving.
	OD_SCALE_START,			//@emem Start a scale operation.
	OD_SCALING,				//@emem In the process of scaling.
	OD_RECT_READY,			//@emem Ready to create a rectangle.
	OD_RECT_START,			//@emem Start the creation of a rectangle.
	OD_RECT_DRAW,			//@emem In the process of creating a rectangle.
	OD_LINE_READY,			//@emem Ready to create a line.
	OD_LINE_START,			//@emem Start the creation of a line.
	OD_LINE_DRAW,			//@emem In the process of creating a line.
	OD_POLYLINE_READY,		//@emem Ready to create a polyline.
	OD_POLYLINE_START,		//@emem Start the creation of a link.
	OD_POLYLINE_DRAW,		//@emem In the process of creating a link.
	OD_POLYGON_READY,		//@emem Ready to create a polygon.
	OD_POLYGON_START,		//@emem Start the creation of a polygon.
	OD_POLYGON_DRAW,		//@emem In the process of creating a polygon.
	OD_POLYCURVE_READY,		//@emem Ready to create a polycurve.
	OD_POLYCURVE_START,		//@emem Start the creation of a polycurve.
	OD_POLYCURVE_DRAW,		//@emem In the process of creating a polycurve.
	OD_CLOSEDCURVE_READY,	//@emem Ready to create a closed curve.
	OD_CLOSEDCURVE_START,	//@emem Start the creation of a closed curve.
	OD_CLOSEDCURVE_DRAW,	//@emem In the process of creating a closed curve.
	OD_ELLIPSE_READY,		//@emem Ready to create an ellipse.
	OD_ELLIPSE_START,		//@emem Start the creation of an ellipse.
	OD_ELLIPSE_DRAW,		//@emem In the process of creating an ellipse.
	OD_TEXT_READY,			//@emem Ready to insert text.
	OD_IMAGE_READY,			//@emem Ready to insert an image.
	OD_PORT_READY,			//@emem Ready to insert a port.
	OD_SYMBOL_INSERT,		//@emem Ready to insert a symbol.
	OD_SYMBOL_READY,		//@emem Ready to insert a symbol.
	OD_SYMBOL_START,		//@emem Start drawing a symbol.
	OD_SYMBOL_DRAW,			//@emem In the process of drawing a symbol.
	OD_MOVE_VERTEX_START,	//@emem Start moving a vertex.
	OD_MOVING_VERTEX,		//@emem In the process of moving a vertex.
	OD_LINK_READY,			//@emem Ready to create a link.
	OD_LINK_START,			//@emem Start the creation of a link.
	OD_LINK_DRAW,			//@emem In the process of drawing a link.
	OD_ZOOM_READY,			//@emem Ready to zoom in or out.
	OD_ZOOM_START,			//@emem Start the rectangle for zoom-to-rect.
	OD_ZOOM_RECT,			//@emem In the process of drawing the rectangle for zoom-to-rect.
	OD_PAN_READY,			//@emem Ready to pan the diagram.
	OD_PAN_START,			//@emem Start panning the diagram.
	OD_PANNING,				//@emem In the process of panning the diagram.
	OD_MOVE_PORT_START,		//@emem Start moving a port.
	OD_MOVING_PORT			//@emem In the process of moving a port.
};

/////////////////////////////////////////////////////////////////////////////
// CODController
//
//@class The controller handles user interaction and keeps track of UI
// state information. Messages are forwarded to the controller from the
// viewport. The controller inherits message map processing from CWnd,
// but it does not actually have its own window handle. Instead, the
// controller is plugged into the window that contains the viewport so
// that it can process messages for the viewport.
//
// The controller changes state and updates the viewport as it receives
// events. When a user interaction task is complete, the controller
// typically generates a command object and passes it to the model. A
// set of virtual Execute methods take care of command creation and
// execution.
//
// The controller keeps track of the currently selected set of components.
// Many of the tasks that are performed by the controller act upon the
// current selection. The <mf CODController::OnSelectionChange> is
// called whenever the current selection changes.
//
// The controller contains a <c CODDropTarget> object that is used to
// implement OLE drag and drop. The <mf CODController::CreateDropTarget>
// method creates the drop target object and registers the viewport
// with it.
//
//@base public | MvcController
//
class CODController : public sfl::MvcController
{
//@access Constructor/Destructor
public:
	//@cmember
	/* Constructor. */
	CODController(CODViewport* pViewport = NULL);
	//@cmember
	/* Destructor. */
	virtual ~CODController();

	//@cmember
	/* Create the controller on the specified visual component. */
	virtual BOOL Create(CWnd* pWnd, sfl::MvcVisualComponent* pComp);

//@access General Attributes
protected:
	//@cmember
	/* The current state of the controller. */
	int m_state;
	//@cmember
	/* TRUE if in edit vertices mode. */
	BOOL m_bEditVertices;
	//@cmember
	/* The viewport associated with this controller. */
	CODViewport* m_pViewport;

//@access Mode Attributes
protected:

public:
	//@cmember
	/* Gets the current state of the controller */
	int GetState() const;
	//@cmember
	/* Sets the current state of the controller */
	void SetState(const int nState);

	//@cmember
	/* Gets the model being controlled. */
	CODModel* GetCanvasModel() const;
	//@cmember
	/* Gets the viewport on the model. */
	CODViewport* GetCanvasVp() const;
	//@cmember
	/* Sets the viewport on the model. */
	void SetCanvasVp(CODViewport* pVp);

	//@cmember
	/* Gets the viewport on the model. */
	CODViewport* GetVp() const;
	//@cmember
	/* Sets the viewport on the model. */
	void SetVp(CODViewport* pVp);

//@access General Operations
public:
	//@cmember
	/* Causes an operation to have an equal offest in the
	   horizontal and vertical directions. */
	virtual void EqualOffset(LPPOINT lpDev);
	//@cmember
	/* Causes lines to form 90 degree angles. */
	virtual void Manhattan(LPPOINT lpReference, LPPOINT lpTarget);
	//@cmember
	/* Aligns a component with the grid. */
	virtual void AlignWithGrid(CODComponent* pComp, OD_CONTROL_POINT nAlignPoint = OD_TOP_LEFT);
	//@cmember
	/* Adjusts component so it falls within diagram boundaries. */
	virtual void SetWithinBoundaries(CODComponent* pComp);
	//@cmember
	/* Sets the current viewport defaults to a component. */
	virtual void SetComponentDefaults(CODComponent* pComp);
	//@cmember
	/* Cancels common actions. */
	virtual void CancelAction(UINT nFlags, CPoint ptDev);
	//@cmember
	/* Set to TRUE if the component should be initialized using default
	   properties contained in the viewport. */
	void UseComponentDefaults(BOOL bUseCompDefaults=TRUE);
	//@cmember
	/* TRUE indicates the component is being initialized using default
	   properties contained in the viewport. */
	BOOL IsUsingComponentDefaults() const;
	//@cmember
	/* Add Customized Pages to the property sheet */
	virtual void AddCustomPages(CPropertySheet* pSheet);
protected:
	//@cmember
	/* TRUE indicates components should be intialized using properties
	   contained in the viewport. */
	BOOL m_bUseCompDefaults;

//@access Viewport coordinate conversions
public:
	//@cmember
	/* Converts points from device coordinates to logical 
	   coordinates using the viewport's device context. */
	void VpDPtoLP(LPPOINT lpPoints, int nCount = 1);
	//@cmember
	/* Converts points from device coordinates to logical 
	   coordinates using the viewport's device context. */
	void VpDPtoLP(CODPointArray* pPointArray);
	//@cmember
	/* Converts points from logical coordinates to device 
	   coordinates using the viewport's device context. */
	void VpLPtoDP(LPPOINT lpPoints, int nCount = 1);
	//@cmember
	/* Converts points from logical coordinates to device 
	   coordinates using the viewport's device context. */
	void VpLPtoDP(CODPointArray* pPointArray);

//@access Context Menus
protected:
	//@cmember
	/* A pointer to a menu from which the context menu can be */
	// retrieved.
	CMenu* m_pContextMenu;

public:
	//@cmember
	/* Creates and initializes the pop up context menu. */
	virtual CMenu* CreateContextMenu();

	//@cmember
	/* Adds control verbs to the context menu */
	virtual void AddVerbsToMenu(HMENU hmenu, CODComponent* pSelection);


//@access Hit Testing
protected:
	//@cmember
	/* The original point clicked in device coordinates. */
	CPoint m_ptOrigDev;
	//@cmember
	/* The original point clicked in logical coordinates. */
	CPoint m_ptOrigLog;
	//@cmember
	/* The last point sent to the OnMouseMove handler. */
	CPoint m_ptLastMouseMove;
	//@cmember
	/* A pointer to the component hit by a mouse click. */
	CODComponent* m_pCompHit;

protected:
	//@cmember
	/* Checks if the mouse has rolled over a part of a component. */
	virtual void Rollover(UINT nFlags, CPoint ptDev);
	//@cmember
	/* Checks if the mouse has rolled over a handle of a component. */
	virtual BOOL RolloverHandles(UINT nFlags, CPoint ptLog);
	//@cmember
	/* Checks if the mouse has rolled over an edge of component. */
	virtual BOOL RolloverEdges(UINT nFlags, CPoint ptLog);
	//@cmember
	/* Checks if the mouse has rolled over a component. */
	virtual BOOL RolloverComponents(UINT nFlags, CPoint ptLog);
	//@cmember
	/* Checks if a part of a component has been clicked. */
	virtual void Hit(UINT nFlags, CPoint ptDev, int nButton = VK_LBUTTON);
	//@cmember
	/* Checks if a handle of a component has been clicked. */
	virtual BOOL HitHandle(UINT nFlags, CPoint ptLog, int nButton = VK_LBUTTON);
	//@cmember
	/* Checks if an edge of a component has been clicked. */
	virtual BOOL HitEdge(UINT nFlags, CPoint ptLog, int nButton = VK_LBUTTON);
	//@cmember
	/* Checks if a component has been clicked. */
	virtual BOOL HitComponent(UINT nFlags, CPoint ptLog, int nButton = VK_LBUTTON);
	//@cmember
	/* Checks if component has been double-clicked. */
	virtual void DblHit(UINT nFlags, CPoint ptDev, int nButton = VK_LBUTTON);

//@access Selection
protected:
	//@cmember
	/* The currently selected components. */
	CODComponentSet m_setSelection;
	//@cmember
	/* Non-zero if the selection needs to be reset. */
	BOOL m_bResetSelection;
	//@cmember
	/* Non-zero if a no-stretch scaling operation is being performed. */
	BOOL m_bNoStretchScaling;
	//@cmember
	/* Finds the components which allow rotation in a set. */
	void GetRotateComponents(const CODComponentSet& setComponents, CODComponentSet& setRotate);
	//@cmember
	/* Finds the components which allow moves in a set. */
	void GetMoveComponents(const CODComponentSet& setComponents, CODComponentSet& setMove);
	//@cmember
	/* Finds the components which allow scaling in a set. */
	void GetScaleComponents(const CODComponentSet& setComponents, CODComponentSet& setScale);

public:
	//@cmember
	/* Returns a pointer to the set of selected components. */
	CODComponentSet* GetSelection();
	//@cmember
	/* Clear selection list. */
	void ClearSelection();
	//@cmember
	/* Gets the anchor component in the selection. */
	CODComponent* GetAnchor();
	//@cmember
	/* Called whenever the selection changes. */
	virtual void OnSelectionChange(CODComponentSet* pChangedSet);
	//@cmember
	/* Used to update the set of selected components when
	   the given command is executed. */
	virtual void OnSelectionDo(CODCommand* pCmd);
	//@cmember
	/* Used to update the set of selected components when 
	   the given command is reversed. */
	virtual void OnSelectionUndo(CODCommand* pCmd);
	//@cmember
	/* Used to select all components in the diagram.
     This method can be called from a menu message handler.
	   It is not part of the default edit menu. */
	void SelectAll();
	//@cmember
	/* Removes the given components from the selection set. */
	int Deselect(CODComponentSet* pCompSet);

//@access Cursors
protected:
	//@cmember
	/* The current cursor being used. */
	HCURSOR m_hCursor;

public:
	//@cmember
	/* Sets a cursor from the resources as current. */
	void SetCustomCursor(UINT nCursor = 0);
	//@cmember
	/* Sets one of the standard Windows cursors as current. */
	void SetStandardCursor(LPCTSTR lpszCursor);

//@access Movement
protected:
	//@cmember
	/* The last horizontal movement offset of the component. */
	int m_nLastMoveX;
	//@cmember
	/* The last vertical movement offset of the component. */
	int m_nLastMoveY;

protected:
	//@cmember
	/* Called when components begin to move. */
	virtual void StartMoving(UINT nFlags, CPoint ptDev);
	//@cmember
	/* Called while the components are moving. */
	virtual void Moving(UINT nFlags, CPoint ptDev);
	//@cmember
	/* Called when the components stop moving. */
	virtual void EndMoving(UINT nFlags, CPoint ptDev);

//@access OLE Drag and Drop
protected:
	//@cmember
	/* The clipboard format of the diagram. */
	CLIPFORMAT NEAR m_cfCanvas;
	//@cmember
	/* The drop target used for OLE drag and drop. */
	CODDropTarget* m_pDropTarget;
	//@cmember
	/* Indicates if text is supported for clipboard operations. */
	BOOL m_bClipboardText;
	//@cmember
	/* Indicates if enhanced metafile format is supported for clipboard operations. */
	BOOL m_bClipboardEnhMetafile;

public:
	//@cmember
	/* Returns the clipboard format used in this controller. */
	CLIPFORMAT GetClipFormat() const;
	//@cmember
	/* Indicates if text is supported for clipboard operations. */
	BOOL ClipboardTextEnabled() const;
	//@cmember
	/* Sets a flag that indicates if text is accepted from the clipboard. */
	void EnableClipboardText(const BOOL bFlag);
	//@cmember
	/* Indicates if enhanced metafile format is supported for clipboard operations. */
	BOOL ClipboardEnhMetafileEnabled() const;
	//@cmember
	/* Determines if enhanced metafile format is supported for clipboard operations. */
	void EnableClipboardEnhMetafiles(const BOOL bFlag);
	//@cmember
	/* Returns TRUE if the OLE libraries have been initialized. */
	virtual BOOL IsOleInitialized();
	//@cmember
	/* Copies a set of components to the clipboard. */
	virtual void CopyToClipboard(CODComponentSet* pCompSet);
	//@cmember
	/* Copies a set of component from the clipboard. */
	virtual void CopyFromClipboard(CODComponentSet* pCompSet);
	//@cmember
	/* Retrieve a set of components and their dependents from an archive. */
	void LoadComponents(CArchive& ar, CODComponentSet& setPrimary, CODComponentSet& setDependents);
	//@cmember
	/* Store a set of components and their dependents to an archive. */
	void StoreComponents(CArchive& ar, const CODComponentSet& setComponents);
	//@cmember
	/* Performs the OLE version of drag and drop. */
	virtual void DoOleDragAndDrop();
	//@cmember
	/* Creates a drop target. */
	virtual void CreateDropTarget();
	//@cmember
	/* Creates a drop source. */
	virtual CODDropSource* CreateDropSource();

//@access Rotation
protected:
	//@cmember
	/* The original angle the component was at, in tenths of a degree. */
	int m_nOrigAngle;
	//@cmember
	/* The last angle the component was at, in tenths of a degree. */
	int m_nLastAngle;
	//@cmember
	/* Center point of a component in logical coordinates. */
	CPoint m_ptCenterLog;

protected:
	//@cmember
	/* Called when components begin to rotate. */
	virtual void StartRotating(UINT nFlags, CPoint ptDev);
	//@cmember
	/* Called while components are rotating. */
	virtual void Rotating(UINT nFlags, CPoint ptDev);
	//@cmember
	/* Called when the components stop rotating. */
	virtual void EndRotating(UINT nFlags, CPoint ptDev);

//@access Scaling
protected:
	//@cmember
	/* The index of the control handle hit. */
	int m_nHandleHit;
	//@cmember
	/* The height of the component being scaled. */
	int m_nOrigWidth;
	//@cmember
	/* The width of the component being scaled. */
	int m_nOrigHeight;
	//@cmember
	/* The last horizontal scaling factor. */
	float m_fLastScaleX;
	//@cmember
	/* The last vertical scaling factor. */
	float m_fLastScaleY;
	//@cmember
	/* Index of the handle being manipulated. */
	int m_nHandleIndex;
	//@cmember
	/* The last control point used for the origin of an operation */
	OD_CONTROL_POINT m_nLastCenter;

protected:
	//@cmember
	/* Called when components being scaling. */
	virtual void StartScaling(UINT nFlags, CPoint ptDev);
	//@cmember
	/* Called while the components are scaling. */
	virtual void Scaling(UINT nFlags, CPoint ptDev);
	//@cmember
	/* Called when the components finish scaling. */
	virtual void EndScaling(UINT nFlags, CPoint ptDev);

//@access Vertex editing
public:
	//@cmember
	/* Returns TRUE if in edit vertex mode. */
	virtual BOOL IsEditingVertices();
	//@cmember
	/* Returns TRUE if the vertices of the component can be edited. */
	virtual BOOL CanEditVertices(CODComponent* pComp);
	//@cmember
	/* Returns TRUE if the vertices of the component can always be edited. */
	virtual BOOL CanAlwaysEditVertices(CODComponent* pComp);
	//@cmember
	/* Returns TRUE if a vertex editing operation is currently allowed on the component. */
	virtual BOOL IsVertexEditAllowed(CODComponent* pComp);

protected:
	//@cmember
	/* Called when a vertex of a component begins to move. */
	virtual void StartMovingVertex(UINT nFlags, CPoint ptDev);
	//@cmember
	/* Called while a vertex of a component is moving. */
	virtual void MovingVertex(UINT nFlags, CPoint ptDev);
	//@cmember
	/* Called when a vertex of a component stop moving. */
	virtual void EndMovingVertex(UINT nFlags, CPoint ptDev);

	//@cmember
	/* Called when a port begins to move. */
	virtual void StartMovingPort(UINT nFlags, CPoint ptDev);
	//@cmember
	/* Called while a port is moving. */
	virtual void MovingPort(UINT nFlags, CPoint ptDev);
	//@cmember
	/* Called when a port stops moving. */
	virtual void EndMovingPort(UINT nFlags, CPoint ptDev);
	//@cmember
	/* Called to cancel the moving of a port. */
	virtual void CancelMovingPort(UINT nFlags, CPoint ptDev);

	//@cmember
	/* Pointer to port that is moving. */
	CODPortComponent* m_pMovingPort;
	//@cmember
	/* Pointer to connection that affected by moving port. */
	CODConnection* m_pMovingConnection;

//@access Text editing
protected:
	//@cmember
	/* Pointer to text component being edited. */
	CODTextComponent* m_pTextEdit;

protected:
	//@cmember
	/* Begin editing the text component at the given point. */
	virtual BOOL StartTextEdit(UINT nFlags, CPoint ptDev);
	//@cmember
	/* Finish text component editing. */
	virtual void EndTextEdit(UINT nFlags, CPoint ptDev);
	//@cmember
	/* Synchronize active text component. */
	virtual void UpdateTextEdit();

//@access Line creation
protected:
	//@cmember
	/* Tracks a line on the screen. */
	void TrackLine(CPoint ptTrackDev);
	//@cmember
	/* Called when the user is ready to draw a line. */
	virtual void LineReady(UINT nFlags, CPoint ptDev);
	//@cmember
	/* Called when the line starts to be drawn. */
	virtual void StartLine(UINT nFlags, CPoint ptDev);
	//@cmember
	/* Called while the line is being drawn. */
	virtual void DrawingLine(UINT nFlags, CPoint ptDev);
	//@cmember
	/* Called when the line has beem completed. */
	virtual void EndLine(UINT nFlags, CPoint ptDev);
	//@cmember
	/* Called to cancel the drawing of the line. */
	virtual void CancelLine(UINT nFlags, CPoint ptDev);

//@access Polyline creation
protected:
	//@cmember
	/* Tracks a multi-segmented line. */
	void TrackPolyline(CPoint ptTrackDev);
	//@cmember
	/* Called when the user is ready to draw a multi-segmented line. */
	virtual void PolylineReady(UINT nFlags, CPoint ptDev);
	//@cmember
	/* Called when the polyline is started. */
	virtual void StartPolyline(UINT nFlags, CPoint ptDev);
	//@cmember
	/* Called when a new segment is added to the line. */
	virtual void GrowPolyline(UINT nFlags, CPoint ptDev);
	//@cmember
	/* Called while the multi-segmented line is being drawn. */
	virtual void DrawingPolyline(UINT nFlags, CPoint ptDev);
	//@cmember
	/* Called when the multi-segmented line is complete. */
	virtual void EndPolyline(UINT nFlags, CPoint ptDev);
	//@cmember
	/* Called to cancel the drawing of the multi-segmented line. */
	virtual void CancelPolyline(UINT nFlags, CPoint ptDev);

//@access Polygon creation
protected:
	//@cmember
	/* Tracks a polygon. */
	void TrackPolygon(CPoint ptTrackDev);
	//@cmember
	/* Called when the user is ready to draw a polygon. */
	virtual void PolygonReady(UINT nFlags, CPoint ptDev);
	//@cmember
	/* Called when a polygon is started. */
	virtual void StartPolygon(UINT nFlags, CPoint ptDev);
	//@cmember
	/* Called when a segment is added to the polygon. */
	virtual void GrowPolygon(UINT nFlags, CPoint ptDev);
	//@cmember
	/* Called as the polygon is being drawn. */
	virtual void DrawingPolygon(UINT nFlags, CPoint ptDev);
	//@cmember
	/* Called when the polygon is complete. */
	virtual void EndPolygon(UINT nFlags, CPoint ptDev);
	//@cmember
	/* Called to cancel the drawing of the polygon. */
	virtual void CancelPolygon(UINT nFlags, CPoint ptDev);

//@access Curve creation
protected:
	//@cmember
	/* Tracks the creation of a polycurve shape on the screen. */
	void TrackPolyCurve(CPoint ptTrackDev);
	//@cmember
	/* Called when the user is ready to start drawing an polycurve. */
	virtual void PolyCurveReady(UINT nFlags, CPoint ptDev);
	//@cmember
	/* Called when the curve starts to be drawn. */
	virtual void StartPolyCurve(UINT nFlags, CPoint ptDev);
	//@cmember
	/* Called when a new segment is added to the current spline. */
	virtual void GrowPolyCurve(UINT nFlags, CPoint ptDev);
	//@cmember
	/* Called while the curve is being drawn. */
	virtual void DrawingPolyCurve(UINT nFlags, CPoint ptDev);
	//@cmember
	/* Called when the curve is complete. */
	virtual void EndPolyCurve(UINT nFlags, CPoint ptDev);
	//@cmember
	/* Called to cancel the drawing of the curve. */
	virtual void CancelPolyCurve(UINT nFlags, CPoint ptDev);

//@access Closed Curve creation
protected:
	//@cmember
	/* Tracks the creation of a curve shape on the screen. */
	void TrackClosedCurve(CPoint ptTrackDev);
	//@cmember
	/* Called when the user is ready to start drawing an curve. */
	virtual void ClosedCurveReady(UINT nFlags, CPoint ptDev);
	//@cmember
	/* Called when the curve starts to be drawn. */
	virtual void StartClosedCurve(UINT nFlags, CPoint ptDev);
	//@cmember
	/* Called when a new segment is added to the current spline. */
	virtual void GrowClosedCurve(UINT nFlags, CPoint ptDev);
	//@cmember
	/* Called while the curve is being drawn. */
	virtual void DrawingClosedCurve(UINT nFlags, CPoint ptDev);
	//@cmember
	/* Called when the curve is complete. */
	virtual void EndClosedCurve(UINT nFlags, CPoint ptDev);
	//@cmember
	/* Called to cancel the drawing of the curve. */
	virtual void CancelClosedCurve(UINT nFlags, CPoint ptDev);

//@access Rectangle creation
protected:
	//@cmember
	/* Tracks a rectangle on the screen. */
	void TrackRect(CPoint ptTrackDev);
	//@cmember
	/* Called when the user is ready to start drawing a rectangle. */
	virtual void RectReady(UINT nFlags, CPoint ptDev);
	//@cmember
	/* Called when the rectangle starts to be drawn. */
	virtual void StartRect(UINT nFlags, CPoint ptDev);
	//@cmember
	/* Called while the rectangle is being drawn. */
	virtual void DrawingRect(UINT nFlags, CPoint ptDev);
	//@cmember
	/* Called when the rectangle is complete. */
	virtual void EndRect(UINT nFlags, CPoint ptDev);
	//@cmember
	/* Called to cancel the drawing of the rectangle. */
	virtual void CancelRect(UINT nFlags, CPoint ptDev);

//@access Ellipse creation
protected:
	//@cmember
	/* Tracks an ellipse shape on the screen. */
	void TrackEllipse(CPoint ptTrackDev);
	//@cmember
	/* Called when the user is ready to start drawing an ellipse. */
	virtual void EllipseReady(UINT nFlags, CPoint ptDev);
	//@cmember
	/* Called when the ellipse starts to be drawn. */
	virtual void StartEllipse(UINT nFlags, CPoint ptDev);
	//@cmember
	/* Called while the ellipse is being drawn. */
	virtual void DrawingEllipse(UINT nFlags, CPoint ptDev);
	//@cmember
	/* Called when the ellipse is complete. */
	virtual void EndEllipse(UINT nFlags, CPoint ptDev);
	//@cmember
	/* Called by the framework to create an ellipse component. */
	virtual CODComponent* CreateEllipse(const CRect& rcCreate);
	//@cmember
	/* Called to cancel the drawing of the ellipse. */
	virtual void CancelEllipse(UINT nFlags, CPoint ptDev);

//@access Image insertion
protected:
	//@cmember
	/* Called when the user is ready to insert an image. */
	virtual void InsertImage(UINT nFlags, CPoint ptDev);
	//@cmember
	/* Called to cancel the image insertion. */
	virtual void CancelImage(UINT nFlags, CPoint ptDev);

//@access Text creation
protected:
	//@cmember
	/* Called when the user is ready to insert text. */
	virtual void InsertText(UINT nFlags, CPoint ptDev);
	//@cmember
	/* Called to cancel the text insertion. */
	virtual void CancelText(UINT nFlags, CPoint ptDev);

//@access Port creation
protected:
	//@cmember
	/* Called when the user is ready to insert a port. */
	virtual void InsertPort(UINT nFlags, CPoint ptDev);
	//@cmember
	/* Called to cancel the port insertion. */
	virtual void CancelPort(UINT nFlags, CPoint ptDev);

//@access Symbol insertion
protected:
	//@cmember
	/* The component being inserted into the diagram. */
	CODComponent* m_pInsert;
	//@cmember
	/* A list of gathered points, in logical coordinates. */
	CODPointArray m_arPointsLog;

protected:
	//@cmember
	/* Called when the user is ready to insert a symbol. */
	virtual void OnInsertSymbol(CODComponent* pSymbolInsert);
	//@cmember
	/* Called when the user is ready to draw a symbol. */
	virtual void OnDrawSymbol(CODComponent* pSymbolInsert);
	//@cmember
	/* Called when a left mouse button down event is received to begin
	   drawing the tracking rectangle for a new symbol. */
	virtual void SymbolReady(UINT nFlags, CPoint ptDev);
	//@cmember
	/* Called when the user begins to draw the new symbol. */
	virtual void StartSymbol(UINT nFlags, CPoint ptDev);
	//@cmember
	/* Called when the user is in the process of drawing the new symbol. */
	virtual void DrawingSymbol(UINT nFlags, CPoint ptDev);
	//@cmember
	/* Called when the user finishes drawing the new symbol. */
	virtual void EndSymbol(UINT nFlags, CPoint ptDev);
	//@cmember
	/* Called to insert a symbol. */
	virtual void InsertSymbol(UINT nFlags, CPoint ptDev);
	//@cmember
	/* Called to cancel the symbol insertion. */
	virtual void CancelSymbol(UINT nFlags, CPoint ptDev);

//@access Tracking
protected:
	//@cmember
	/* Tracking point, in device coordinates. */
	CPoint m_ptTrackDev;
	//@cmember
	/* The components which are being tracked. */
	CODComponentSetTracker m_compSetTracker;
	//@cmember
	/* The set of components begin tracked. */
	CODComponentSet m_setTracking;
	//@cmember
	/* The set of editable components to which tracking changes will be applied. */
	CODComponentSet m_setCmdTracking;
	//@cmember
	/* The set of components which are dependant on the components being tracked. */
	CODComponentSet m_setTrackingDep;

public:
	//@cmember
	/* Sets mouse capture, handling associated MVC implementation details. */
	virtual void SetCapture();
	//@cmember
	/* Releases mouse capture, handling associated MVC implementation details. */
	virtual void ReleaseCapture();
	//@cmember
	/* Begins tracking the manipluation of components. */
	virtual void BeginTracking(const CODComponentSet& setTracking);
	//@cmember
	/* Erases tracking in viewport. */
	virtual void EraseTracking();
	//@cmember
	/* Draws tracking in viewport. */
	virtual void DrawTracking();
	//@cmember
	/* Ends the tracking of components. */
	virtual void EndTracking();

//@access Linking
protected:
	//@cmember
	/* The source port of a link operation. */
	CODPortComponent* m_pSourcePort;
	//@cmember
	/* The target port of a link operation. */
	CODPortComponent* m_pTargetPort;
	//@cmember
	/* Size of slop value in device units for port hit testing. */
	int m_nPortHitTestSlop;

protected:
	//@cmember
	/* Called when the user is ready to insert a link. */
	virtual void OnInsertLink(CODLinkComponent* pLinkInsert);
	//@cmember
	/* Called when the user is ready to create a link. */
	virtual void LinkReady(UINT nFlags, CPoint ptDev);
	//@cmember
	/* Called when a segment is added to the link. */
	virtual void GrowLink(UINT nFlags, CPoint ptDev);
	//@cmember
	/* Called while the link is being drawn. */
	virtual void DrawingLink(UINT nFlags, CPoint ptDev);
	//@cmember
	/* Called when the link is complete. */
	virtual void EndLink(UINT nFlags, CPoint ptDev);
	//@cmember
	/* Called to cancel the link. */
	virtual void CancelLink(UINT nFlags, CPoint ptDev);
	//@cmember
	/* Sets the slop value for port hit testing. */
	void SetPortHitTestSlop(const int nPortHitTestSlop);

//@access Zooming
protected:
	//@cmember
	/* Zooms in on the diagram. */
	virtual void ZoomIn(UINT nFlags, CPoint ptDev);
	//@cmember
	/* Zooms out from the diagram. */
	virtual void ZoomOut(UINT nFlags, CPoint ptDev);
	//@cmember
	/* Called when the controller is ready to start a zoom operation. */
	virtual void ZoomReady(UINT nFlags, CPoint ptDev);
	//@cmember
	/* Called when the controller starts tracking a zoom rectangle. */
	virtual void StartZoomRect(UINT nFlags, CPoint ptDev);
	//@cmember
	/* Called while the zoom rectangle is being drawn. */
	virtual void ZoomRect(UINT nFlags, CPoint ptDev);
	//@cmember
	/* Called when the zoom rectangle is complete. */
	virtual void EndZoomRect(UINT nFlags, CPoint ptDev);

//@access Panning
protected:
	//@cmember
	/* Called when the controller is ready to start panning. */
	virtual void PanReady(UINT nFlags, CPoint ptDev);
	//@cmember
	/* Called as the controller is panning the viewport. */
	virtual void Panning(UINT nFlags, CPoint ptDev);
	//@cmember
	/* Called when panning is complete. */
	virtual void EndPanning(UINT nFlags, CPoint ptDev);

protected:
	//@cmember
	/* Called when the selection rectangle is started. */
	virtual void StartSelecting(UINT nFlags, CPoint ptDev);
	//@cmember
	/* Called while the selection rectangle is being drawn. */
	virtual void Selecting(UINT nFlags, CPoint ptDev);
	//@cmember
	/* Called when the selection rectangle has been completed. */
	virtual void EndSelecting(UINT nFlags, CPoint ptDev);

//@access Drag Scrolling
protected:
	//@cmember
	/* Margin for drag scrolling in device units. */
	int m_nDragScrollMargin;
	//@cmember
	/* Number of logical to units to scroll when drag scrolling. */
	int m_nDragScrollIncrement;
	//@cmember
	/* Event ID for drag scroll timer. */
	SEC_UINT m_nDragScrollTimerID;
	//@cmember
	/* Time-out value for drag scroll timer. */
	UINT m_nDragScrollTimerElapse;

public:
	//@cmember
	/* Enables or disables drag scrolling and initializes drag scroll parameters. */
	void SetDragScrolling(const int nMargin, const int nIncrement = 10,
	                      const UINT nTimerElapse = 100, const UINT nTimerID = 1001);
	//@cmember
	/* Sets the timer for drag scrolling. */
	BOOL StartDragScroll();
	//@cmember
	/* Kills the timer for drag scrolling. */
	BOOL StopDragScroll();
	//@cmember
	/* Determine if the given point falls within the drag scroll margin. */
	BOOL DragScrollHitTest(const CPoint& ptDrag);
	//@cmember
	/* Scrolls the viewport if the point is within the drag scroll margin. */
	virtual BOOL DoDragScroll(const CPoint& ptDrag, CSize& szScroll);
	//@cmember
	/* Called by the framework when the drag scroll timer fires. */
	virtual void OnDragScroll();

//@access Grouping
protected:
	//@cmember
	/* Factory method for creating component for group operation. */
	virtual CODComponent* CreateGroupComponent(const CODComponentSet& setGroup);

//@access Input focus
protected:
	CODComponent* m_pFocusComp;

public:
	//@cmember
	/* Change input focus to next component in tab order. */
	virtual CODComponent* SetFocusNext();
	//@cmember
	/* Change input focus to previous component in tab order. */
	virtual CODComponent* SetFocusPrev();

//@access File Export
protected:
	//@cmember
	/* Prompts the user for a filename and format to export diagram into. */
	virtual BOOL FileExportPrompt(CString& strFileName,
	                              DWORD* pFilterIdx = NULL,
	                              UINT nTitleID = IDS_OD_EXPORT_TITLE,
	                              UINT nFilterID = IDS_OD_EXPORT_FILTER);

	//@cmember
	/* Saves contents of the viewport to a Windows bitmap. */
	virtual BOOL SaveDib(LPCTSTR lpszFileName);

	//@cmember
	/* Saves the contents of the viewport to an enhanced metafile. */
	virtual BOOL SaveMetafile(LPCTSTR lpszFileName);

//@access Command Creation
public:
	//@cmember
	/* Creates and executes an insert command for a single component. */
	virtual CODInsertCommand* ExecuteInsertCommand(CODComponent* pComp,
	                                               const BOOL bAllowDuplicates = TRUE);
	//@cmember
	/* Creates and executes an insert command for a set of components. */
	virtual CODInsertCommand* ExecuteInsertCommand(CODComponentSet* pCompSet,
	                                               const BOOL bAllowDuplicates = TRUE);
	//@cmember
	/* Creates and executes a delete command. */
	virtual CODDeleteCommand* ExecuteDeleteCommand(CODComponentSet* pCompSet);
	//@cmember
	/* Creates and executes a group command. */
	virtual CODGroupCommand* ExecuteGroupCommand(CODComponentSet* pCompSet);
	//@cmember
	/* Creates and executes an ungroup command. */
	virtual CODUngroupCommand* ExecuteUngroupCommand(CODComponentSet* pCompSet);
	//@cmember
	/* Creates and executes a link command. */
	virtual CODLinkCommand* ExecuteLinkCommand(const CODPointArray& pointArray,
	                                           CODPortComponent* pSourcePort,
	                                           CODPortComponent* pTargetPort,
	                                           CODEndpoint* pSourceEndpoint = NULL,
	                                           CODEndpoint* pTargetEndpoint = NULL);
	//@cmember
	/* Creates and executes a link command. */
	virtual CODLinkCommand* ExecuteLinkCommand(CODLinkComponent* pLinkComp,
	                                           const CODPointArray& pointArray,
	                                           CODPortComponent* pSourcePort,
	                                           CODPortComponent* pTargetPort);
	//@cmember
	/* Creates and executes a link command. */
	virtual CODLinkCommand* ExecuteLinkCommand(CODLinkComponent* pLinkComp,
	                                           CODPortComponent* pSourcePort,
	                                           CODPortComponent* pTargetPort);
	//@cmember
	/* Creates and executes an order command. */
	virtual CODOrderCommand* ExecuteOrderCommand(CODComponentSet* pCompSet, OD_ORDER nOrderType);
	//@cmember
	/* Creates and executes a move command. */
	virtual CODMoveCommand* ExecuteMoveCommand(CODComponentSet* pCompSet, int nOffsetX, int nOffsetY);
	//@cmember
	/* Creates and executes a rotate command. */
	virtual CODRotateCommand* ExecuteRotateCommand(CODComponentSet* pCompSet, int nAngle);
	//@cmember
	/* Creates and executes a scale command. */
	virtual CODScaleCommand* ExecuteScaleCommand(CODComponentSet* pCompSet,
	                                             float fScaleX,
	                                             float fScaleY,
	                                             OD_CONTROL_POINT nControlPoint);
	//@cmember
	/* Creates and executes an insert vertex command. */
	virtual CODInsertVertexCommand* ExecuteInsertVertexCommand(CODComponent* pComp,
	                                                           int nVertexIndex,
	                                                           CPoint ptVertex);
	//@cmember
	/* Creates and executes a delete vertex command. */
	virtual CODDeleteVertexCommand* ExecuteDeleteVertexCommand(CODComponent* pComp, int nVertexIndex);
	//@cmember
	/* Creates and executes a move vertex command. */
	virtual CODMoveVertexCommand* ExecuteMoveVertexCommand(CODComponent* pComp,
	                                                       int nVertexIndex,
	                                                       int nOffsetX, int nOffsetY);
	//@cmember
	/* Creates and executes a move port command. */
	virtual CODMovePortCommand* ExecuteMovePortCommand(CODPortComponent* pPort,
	                                                   int nOffsetX, int nOffsetY,
	                                                   CODPortComponent* pPortConnect = NULL);
	//@cmember
	/* Creates and executes a text command. */
	virtual CODTextCommand* ExecuteTextCommand(CODComponentSet* pCompSet, const LPCTSTR lpszText);
	//@cmember
	/* Creates and executes an align command. */
	virtual CODAlignCommand* ExecuteAlignCommand(CODComponentSet* pCompSet, OD_ALIGNMENT nAlignment);
	//@cmember
	/* Creates and executes a spacing command to evenly space components across the canvas. */
	virtual CODSpacingCommand* ExecuteSpaceAcrossCommand(CODComponentSet* pCompSet);
	//@cmember
	/* Creates and executes a spacing command to evenly space components down the canvas. */
	virtual CODSpacingCommand* ExecuteSpaceDownCommand(CODComponentSet* pCompSet);
	//@cmember
	/* Creates and executes a size command to set the width of the components. */
	virtual CODSizeCommand* ExecuteSetWidthCommand(CODComponentSet* pCompSet, const int nWidth);
	//@cmember
	/* Creates and executes a size command to set the height of the components. */
	virtual CODSizeCommand* ExecuteSetHeightCommand(CODComponentSet* pCompSet, const int nHeight);
	//@cmember
	/* Creates and executes a size command to set the size of the components. */
	virtual CODSizeCommand* ExecuteSetSizeCommand(CODComponentSet* pCompSet, const CSize& szBounds);


///////////////////////////////////////////////////////////////////////////

//@access Generated message map functions
protected:
	//{{AFX_MSG(CODController)
	//@cmember
	/* Called to move the components currently selected to the clipboard. */
	afx_msg void OnEditCut();
	//@cmember
	/* Called to copy the components currently selected to the clipboard. */
	afx_msg void OnEditCopy();
	//@cmember
	/* Called to paste the components currently on the clipboard to the diagram. */
	afx_msg void OnEditPaste();
	//@cmember
	/* Updates a user interface object associated with pasting. */
	afx_msg void OnUpdateEditPaste(CCmdUI* pCmdUI);
	//@cmember
	/* Called to undo the last action. */
	afx_msg void OnEditUndo();
	//@cmember
	/* Updates a user interface object associated with undo. */
	afx_msg void OnUpdateEditUndo(CCmdUI* pCmdUI);
	//@cmember
	/* Called to redo the last action undone. */
	afx_msg void OnEditRedo();
	//@cmember
	/* Updates a user interface object associated with redo. */
	afx_msg void OnUpdateEditRedo(CCmdUI* pCmdUI);
	//@cmember
	/* Called to delete the components currently selected. */
	afx_msg void OnEditClear();
	//@cmember
	/* Called to invoke a verb from the context menu. */
	afx_msg void OnVerb( UINT nID );
	//@cmember
	/* Called when a nonsystem key is pressed. */
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	//@cmember
	/* Called when a nonsystem key is released. */
	afx_msg void OnKeyUp(UINT nChar, UINT nRepCnt, UINT nFlags);
	//@cmember
	/* Called when the left mouse button is pressed. */
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	//@cmember
	/* Called when the left mouse button is released. */
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	//@cmember
	/* Called when the left mouse button is double-clicked. */
	afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);
	//@cmember
	/* Called when the right mouse button is pressed. */
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	//@cmember
	/* Called when the right mouse button is released. */
	afx_msg void OnRButtonUp(UINT nFlags, CPoint point);
	//@cmember
	/* Called when the mouse cursor is moved. */
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	//@cmember
	/* Called to set the current cursor. */
	afx_msg BOOL OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message);
	//@cmember
	/* Called when the user wants to view a list of components currently in the diagram. */
	afx_msg void OnViewComponents();
	//@cmember
	/* Toggles the visibility of the background grid. */
	afx_msg void OnViewGrid();
	//@cmember
	/* Updates a user interface object associated with grid visibility. */
	afx_msg void OnUpdateViewGrid(CCmdUI* pCmdUI);
	//@cmember
	/* Toggles the visibility of the page bounds. */
	afx_msg void OnViewPageBounds();
	//@cmember
	/* Updates a user interface object associated with page bounds visibility. */
	afx_msg void OnUpdateViewPageBounds(CCmdUI* pCmdUI);
	//@cmember
	/* Toggles the snap to grid setting. */
	afx_msg void OnSnapToGrid();
	//@cmember
	/* Updates a user interface object associated with snap to grid. */
	afx_msg void OnUpdateSnapToGrid(CCmdUI* pCmdUI);
	//@cmember
	/* Toggles the angle snap setting. */
	afx_msg void OnAngleSnap();
	//@cmember
	/* Updates a user interface object associated with angle snap. */
	afx_msg void OnUpdateAngleSnap(CCmdUI* pCmdUI);
	//@cmember
	/* Called when the user wants to view or edit the page settings. */
	afx_msg void OnPageSetup();
	//@cmember
	/* Called when the user wishes to view or edit the properties 
	   associated with the components in the current selection. */
	afx_msg void OnProperties();
	//@cmember
	/* Called when the user wants to view or edit the grid properties.  */
	afx_msg void OnGridProperties();
	//@cmember
	/* Called when the user wants to view or edit the default properites 
	   for all new components. */
	afx_msg void OnDefaultProperties();
	//@cmember
	/* Called to group the currently selected components into one 
	   composite component. */
	afx_msg void OnGroup();
	//@cmember
	/* Called to split up the currently selected components into their
	   individual subcomponents, if possible. */
	afx_msg void OnUngroup();
	//@cmember
	/* Updates a user interface object associated with ungrouping. */
	afx_msg void OnUpdateUngroup(CCmdUI* pCmdUI);
	//@cmember
	/* Called when the controller is put into selection mode. */
	afx_msg void OnDrawSelect();
	//@cmember
	/* Updates a user interface object associated with selection. */
	afx_msg void OnUpdateDrawSelect(CCmdUI* pCmdUI);
	//@cmember
	/* Called when the controller is put into rotation mode. */
	afx_msg void OnRotate();
	//@cmember
	/* Updates a user interface object associated with rotation. */
	afx_msg void OnUpdateRotate(CCmdUI* pCmdUI);
	//@cmember
	/* Called to rotate the currently selected components 90 degrees counter clockwise. */
	afx_msg void OnRotateLeft();
	//@cmember
	/* Called to rotate the currently selected components 90 degrees clockwise. */
	afx_msg void OnRotateRight();
	//@cmember
	/* Called to start the creation process of a new rectangle component. */
	afx_msg void OnDrawRect();
	//@cmember
	/* Updates a user interface object associated with drawing a rectangle. */
	afx_msg void OnUpdateDrawRect(CCmdUI* pCmdUI);
	//@cmember
	/* Called to start the creation process of a new polycurve component. */
	afx_msg void OnDrawPolyCurve();
	//@cmember
	/* Updates a user interface object associated with drawing a polycurve. */
	afx_msg void OnUpdateDrawPolyCurve(CCmdUI* pCmdUI);
	//@cmember
	/* Called to start the creation process of a new closed curve component. */
	afx_msg void OnDrawClosedCurve();
	//@cmember
	/* Updates a user interface object associated with drawing a closed curve. */
	afx_msg void OnUpdateDrawClosedCurve(CCmdUI* pCmdUI);
	//@cmember
	/* Called to start the creation process of a new ellipse component. */
	afx_msg void OnDrawEllipse();
	//@cmember
	/* Updates a user interface object associated with drawing an ellipse. */
	afx_msg void OnUpdateDrawEllipse(CCmdUI* pCmdUI);
	//@cmember
	/* Called to start the creation process of a new line component. */
	afx_msg void OnDrawLine();
	//@cmember
	/* Updates a user interface object associated with drawing a line. */
	afx_msg void OnUpdateDrawLine(CCmdUI* pCmdUI);
	//@cmember
	/* Called to start the creation process of a new polyline component. */
	afx_msg void OnDrawPolyline();
	//@cmember
	/* Updates a user interface object associated with drawing a polyline. */
	afx_msg void OnUpdateDrawPolyline(CCmdUI* pCmdUI);
	//@cmember
	/* Called to start the creation process of a new polygon component. */
	afx_msg void OnDrawPolygon();
	//@cmember
	/* Updates a user interface object associated with drawing a polygon. */
	afx_msg void OnUpdateDrawPolygon(CCmdUI* pCmdUI);
	//@cmember
	/* Called to start the creation process of a new text component. */
	afx_msg void OnDrawText();
	//@cmember
	/* Updates a user interface object associated with creating a text component. */
	afx_msg void OnUpdateDrawText(CCmdUI* pCmdUI);
	//@cmember
	/* Called to start the creation process of a new image component. */
	afx_msg void OnDrawImage();
	//@cmember
	/* Updates the user interface object associated with creating an image component. */
	afx_msg void OnUpdateDrawImage(CCmdUI* pCmdUI);
	//@cmember
	/* Called to start the creation process of a new port component. */
	afx_msg void OnDrawPort();
	//@cmember
	/* Updates a user interface object associated with creating a port component. */
	afx_msg void OnUpdateDrawPort(CCmdUI* pCmdUI);
	//@cmember
	/* Called to start the creation process of a new link component. */
	afx_msg void OnLinkSymbols();
	//@cmember
	/* Updates a user interface object associated with creating a link. */
	afx_msg void OnUpdateLinkSymbols(CCmdUI* pCmdUI);
	//@cmember
	/* Called to flip the currently selected components about the y axis. */
	afx_msg void OnFlipHorizontal();
	//@cmember
	/* Called to flip the currently selected components about the x axis. */
	afx_msg void OnFlipVertical();
	//@cmember
	/* Called to move the currently selected components up slightly. */
	afx_msg void OnNudgeUp();
	//@cmember
	/* Called to move the currently selected components down slightly. */
	afx_msg void OnNudgeDown();
	//@cmember
	/* Called to move the currently selected components to the left slightly. */
	afx_msg void OnNudgeLeft();
	//@cmember
	/* Called to move the currently selected components to the right slightly. */
	afx_msg void OnNudgeRight();
	//@cmember
	/* Set focus to next component in tab order. */
	afx_msg void OnSetFocusNext();
	//@cmember
	/* Set focus to previous component in tab order. */
	afx_msg void OnSetFocusPrev();
	/* Called to align the tops of the currently selected components. */
	afx_msg void OnAlignTop();
	//@cmember
	/* Called to align the vertical centers of the currently selected components. */
	afx_msg void OnAlignMiddle();
	//@cmember
	/* Called to align the bottoms of the currently selected components. */
	afx_msg void OnAlignBottom();
	//@cmember
	/* Called to align the left sides of the currently selected components. */
	afx_msg void OnAlignLeft();
	//@cmember
	/* Called to align the horizontal centers of the currently selected components. */
	afx_msg void OnAlignCenter();
	//@cmember
	/* Called to align the right sides of the currently selected components. */
	afx_msg void OnAlignRight();
	//@cmember
	/* Called to space components evenly across the canvas. */
	afx_msg void OnSpaceAcross();
	//@cmember
	/* Called to space components evenly down the canvas. */
	afx_msg void OnSpaceDown();
	//@cmember
	/* Called to make selected components the same width. */
	afx_msg void OnSameWidth();
	//@cmember
	/* Called to make selected components the same height. */
	afx_msg void OnSameHeight();
	//@cmember
	/* Called to make selected components the same size. */
	afx_msg void OnSameSize();
	//@cmember
	/* Called to move the currently selected components to the front. */
	afx_msg void OnFront();
	//@cmember
	/* Called to move the currently selected components to the back. */
	afx_msg void OnBack();
	//@cmember
	/* Called to move the currently selected components forward one. */
	afx_msg void OnForward();
	//@cmember
	/* Called to move the currently selected components backward one. */
	afx_msg void OnBackward();
	//@cmember
	/* Called to turn edit vertices mode on or off. */
	afx_msg void OnEditVertices();
	//@cmember
	/* Updates a user interface object associated with setting the
	   edit vertices mode. */
	afx_msg void OnUpdateEditVertices(CCmdUI* pCmdUI);
	//@cmember
	/* Updates a user interface object that depends on
	   at least one component being selected. */
	afx_msg void OnUpdateSelected(CCmdUI* pCmdUI);
	//@cmember
	/* Updates a user interface object that depends on 
	   more than one component being selected. */
	afx_msg void OnUpdateMultipleSelected(CCmdUI* pCmdUI);
	//@cmember
	/* Updates the user interface object associated with edit components and depends on 
	   at least one movable component being selected. */
	afx_msg void OnUpdateMoveSelected(CCmdUI* pCmdUI);
	//@cmember
	/* Updates the user interface object associated with edit components and depends on 
	   at least two components (one moveable) being selected. */
	afx_msg void OnUpdateMoveMultipleSelected(CCmdUI* pCmdUI);
	//@cmember
	/* Updates the user interface object associated with edit components and depends on
	   at least one rotatable component being selected. */
	afx_msg void OnUpdateRotateSelected(CCmdUI* pCmdUI);
	//@cmember
	/* Updates the user interface object associated with edit components and depends on 
	   at least one scalable component being selected. */
	afx_msg void OnUpdateScaleSelected(CCmdUI* pCmdUI);
	//@cmember
	/* Updates the user interface object associated with edit components and depends on
	   at least one component with editable properties being selected. */
	afx_msg void OnUpdatePropEditSelected(CCmdUI* pCmdUI);
	//@cmember
	/* Updates the user interface object associated with edit components and depends on 
	   one or more components being selected. */
	afx_msg void OnUpdateEditSelected(CCmdUI* pCmdUI);
	//@cmember
	/* Updates the user interface object associated with edit components and depends on 
	   more than one component being selected. */
	afx_msg void OnUpdateEditMultipleSelected(CCmdUI* pCmdUI);
	//@cmember
	/* Opens a dialog for changing the canvas size and units of measure. */
	afx_msg void OnMeasurements();
	//@cmember
	/* Called when the user indicates they want to begin a zoom operation. */
	afx_msg void OnZoom();
	//@cmember
	/* Updates a user interface object associated with zooming. */
	afx_msg void OnUpdateZoom(CCmdUI* pCmdUI);
	//@cmember
	/* Sets the diagram back to its original zoom factor of 100%. */
	afx_msg void OnZoomNormal();
	//@cmember
	/* Updates a user interface object associated with zooming to normal size. */
	afx_msg void OnUpdateZoomNormal(CCmdUI* pCmdUI);
	//@cmember
	/* Zooms to a custom percentage. */
	afx_msg void OnZoomCustom();
	//@cmember
	/* Updates a user interface object associated with custom zoom. */
	afx_msg void OnUpdateZoomCustom(CCmdUI* pCmdUI);
	//@cmember
	/* Zooms so all of the components in the model are shown in the viewport. */
	afx_msg void OnZoomFit();
	//@cmember
	/* Updates a user interface object associated with zoom to fit. */
	afx_msg void OnUpdateZoomFit(CCmdUI* pCmdUI);
	//@cmember
	/* Zooms so all of the currently selected components are show in the viewport. */
	afx_msg void OnZoomSelection();
	//@cmember
	/* Zooms so the diagram is 50% of its original size. */
	afx_msg void OnZoom50Pct();
	//@cmember
	/* Updates a user interface object associated with 50% zoom. */
	afx_msg void OnUpdateZoom50Pct(CCmdUI* pCmdUI);
	//@cmember
	/* Zooms so the diagram is 75% of its original size. */
	afx_msg void OnZoom75Pct();
	//@cmember
	/* Updates a user interface object associated with 75% zoom. */
	afx_msg void OnUpdateZoom75Pct(CCmdUI* pCmdUI);
	//@cmember
	/* Zooms so the diagram is 100% of its original size. */
	afx_msg void OnZoom100Pct();
	//@cmember
	/* Updates a user interface object associated with 100% zoom. */
	afx_msg void OnUpdateZoom100Pct(CCmdUI* pCmdUI);
	//@cmember
	/* Zooms so the diagram is 200% of its original size. */
	afx_msg void OnZoom200Pct();
	//@cmember
	/* Updates a user interface object associated with 200% zoom. */
	afx_msg void OnUpdateZoom200Pct(CCmdUI* pCmdUI);
	//@cmember
	/* Called when the user indicates they want to begin a panning operation. */
	afx_msg void OnPan();
	//@cmember
	/* Updates a user interface object associated with panning. */
	afx_msg void OnUpdatePan(CCmdUI* pCmdUI);
	//@cmember
	/* Called as the user is typing new characters for a text component. */
	afx_msg void OnChangeTextEdit();
	//@cmember
	/* Called when the user presses the enter key in the text component (edit-mode). */
	afx_msg void OnReturnNotifyTextEdit(NMHDR* pNMHDR, LRESULT* pResult);
	//@cmember
	/* Toggles debug drawing mode. */
	afx_msg void OnDebugDraw();
	//@cmember
	/* Pops up a context menu in response to the menu key. */
	afx_msg void OnContextMenu(CWnd* pWnd, CPoint point);
	//@cmember
	/* Exports the viewport to a selected file format. */
	afx_msg void OnFileExport();
	//@cmember
	/* Called when a control needs a brush for painting itself. */
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	//@cmember
	/* Called when a timer event is fired. */
	afx_msg void OnTimer(SEC_UINT nIDEvent);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

///////////////////////////////////////////////////////////////////////////
// CODController inline methods

//@mfunc Sets whether components are to be initialized with default properties
// contained in the viewport.
//@rdesc void
//@parm TRUE indicates components are  to be initialized with default properties
// contained in the viewport.
inline void CODController::UseComponentDefaults(BOOL bUseCompDefaults)
{
	m_bUseCompDefaults = bUseCompDefaults;
}

//@mfunc Gets whether components are being initialized with default properties
// contained in the viewport.
//@rdesc TRUE indicates components are  to be initialized with default properties
// contained in the viewport.
inline BOOL CODController::IsUsingComponentDefaults() const
{
	return m_bUseCompDefaults;
}

//@mfunc Gets the model that this controller is associated with.
//@rdesc A pointer to the model.
inline CODModel* CODController::GetCanvasModel() const
{
	return (CODModel*)m_pModel;
}

//@mfunc Get the viewport that this controller is associated with.
//@rdesc A pointer to the viewport.
inline CODViewport* CODController::GetCanvasVp() const
{
	return m_pViewport;
}

//@mfunc Sets the viewport on the model.
//@rdesc void
//@parm Pointer to the viewport to assign to this controller.
inline void CODController::SetCanvasVp(CODViewport* pVp)
{
	m_pViewport = pVp;
}

//@mfunc Sets the viewport on the model.
//@rdesc void
//@parm Pointer to the viewport to assign to this controller.
//@comm This function is obsolete. Use <mf CODController::SetCanvasVp>
// instead.
inline void CODController::SetVp(CODViewport* pVp)
{
	m_pViewport = pVp;
}

//@mfunc Get the viewport that this controller is associated with.
//@rdesc A pointer to the viewport.
//@comm This function is obsolete. Use <mf CODController::GetCanvasVp>
// instead.
inline CODViewport* CODController::GetVp() const
{
	return m_pViewport;
}

//@mfunc Gets the current state of the controller.
//@rdesc The current state.
inline int CODController::GetState() const
{
	return m_state;
}

//@mfunc Sets the current state of the controller.
//@rdesc void
//@parm New value for controller state.
inline void CODController::SetState(const int nState)
{
	m_state = nState;
}

//@mfunc Gets the set of currently selected components.
//@rdesc A pointer to the selection set.
inline CODComponentSet* CODController::GetSelection()
{
	return &m_setSelection;
}

//@mfunc Returns the clipboard format for this diagram.
//@rdesc The clipboard format.
inline CLIPFORMAT CODController::GetClipFormat() const
{
	return m_cfCanvas;
}

//@mfunc Indicates if text is supported for clipboard operations.
//@rdesc Boolean flag.
//@comm This function determines if the clipboard format CF_TEXT is
// copied from the clipboard.  The preferred format for clipboard
// data is the custom Objective Views clipboard format. If this
// function returns TRUE, text is also accepted from the clipboard
// during paste or drop operations.  Text is converted into a
// <c CODTextComponent> object.
inline BOOL CODController::ClipboardTextEnabled() const
{
	return m_bClipboardText;
}

//@mfunc Sets a flag that indicates if text is accepted from the clipboard.
//@rdesc void
//@parm Boolean flag.
//@comm This function sets a flag that determines if the clipboard format
// CF_TEXT is accepted during paste or drop operations. The preferred
// format for clipboard data is the custom Objective Views clipboard
// format. If this flag is set to TRUE, text is also accepted. Text
// is converted into a <c CODTextComponent> object.
inline void CODController::EnableClipboardText(const BOOL bFlag)
{
	m_bClipboardText = bFlag;
}

//@mfunc Indicates if enhanced metafile format is supported for clipboard operations.
//@rdesc Boolean flag.
//@comm This function determines if the clipboard format CF_ENHMETAFILE is
// supported for clipboard and OLE drag and drop operations. If this flag is
// TRUE, then components are placed on the clipboard in enhanced metafile
// format, in addition to the custom Objective Views clipboard format. This
// flag also allows enhanced metafiles to be dropped onto the canvas from
// other applications.
inline BOOL CODController::ClipboardEnhMetafileEnabled() const
{
	return m_bClipboardEnhMetafile;
}

//@mfunc Determines if enhanced metafile format is supported for clipboard operations.
//@rdesc void
//@parm Boolean flag.
//@comm This function determines if the clipboard format CF_ENHMETAFILE is
// supported for clipboard and OLE drag and drop operations. If this flag is
// TRUE, then components are placed on the clipboard in enhanced metafile
// format, in addition to the custom Objective Views clipboard format. This
// flag also allows enhanced metafiles to be dropped onto the canvas from
// other applications.
inline void CODController::EnableClipboardEnhMetafiles(const BOOL bFlag)
{
	m_bClipboardEnhMetafile = bFlag;
}

//@type CODDiagramController | Defined as <c CODController> for backward
// compatibility with the Objective Views name.
typedef CODController CODDiagramController;

///////////////////////////////////////////////////////////////////////////

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODCONTROLLER_H__

///////////////////////////////////////////////////////////////////////////
