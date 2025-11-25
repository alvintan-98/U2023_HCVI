/*
 *  Copyright © Northwoods Software Corporation, 1995-2002. All Rights
 *  Reserved.
 *
 *  Restricted Rights: Use, duplication, or disclosure by the U.S.
 *  Government is subject to restrictions as set forth in subparagraph
 *  (c) (1) (ii) of DFARS 252.227-7013, or in FAR 52.227-19, or in FAR
 *  52.227-14 Alt. III, as applicable.
 *
 *  This software is proprietary to and embodies the confidential
 *  technology of Northwoods Software Corporation. Possession, use, or
 *  copying of this software and media is authorized only pursuant to a
 *  valid written license from Northwoods or an authorized sublicensor.
 */

// goview.h : interface of the CGoView class

#ifndef _GOVIEW_H_
#define _GOVIEW_H_

#include "godll.h" 
#include "go.h" 
#include "godoc.h"
#include "goobject.h"
#include "golink.h"
#include "goselect.h"

// Forward Delarations

class CGoTextEdit;
class CGoRectangle;
class CGoPort;

//------------------------------------------------------------------------------

// the control ID for the text edit
#define IDC_TEXTEDIT 999

//:a scrollable window to view the objects
//<p>The View really has 3 sets of functions.
//<UL>
//<LI>Screen updating
//<LI>Input handling (like ON_WM_LBUTTONDOWN)
//<LI>Utility functions
//</UL>
//<P>



class CLASS_DECL_GODLL CGoView : public CScrollView
{
    DECLARE_DYNCREATE(CGoView)
    
friend class CGoHandle;     // give access to OnUpdate
friend class CGoObject;     // give access to OnUpdate
friend class CGoText;       // give access to {Clear|Restore}SelectionHandles


protected: // create from serialization only
    CGoView();
    //:Constructor
    virtual ~CGoView();
    //:Destructor

/* Attributes */

public:
    CGoDocument* GetDocument();
    //:returns the document associated with the View.

    virtual void OnPrepareDC(CDC* pDC, CPrintInfo* pInfo = NULL);
    //:call to initialize the DC (device context)
    virtual void PopToTop(); 
    //:brings view to top
    virtual void SetCursorToDefault();
    //:virtual hook to override cursor being set back to CURSOR_ARROW.

protected:
    CSize   GetLPof100Pixels() {return m_sizePixelLP;}
    //:the Logical Coordinates of 100 pixels (i.e. 1in on 100DPI display) use of this function not recommended.

    /* the following protected items should probably be private, but aren't */
protected:
    CGoSelection* m_pSelection;     //:selected Objects
    CPoint      m_pointMouseDown;   //:point where mouse button went down
    CGoObject*  m_pCurrentObject;   //:Current Object
    int m_handlesHit;           //:enumerated constants ("int" because we can't extend enum's in derived classes...)
    BOOL        m_bInitialized;     //:OnInitialUpdate has been called

    CPoint      m_pointMouseMove;   //:pt where mouse button last moved
    CSize       m_offsetMove;       //:offset from mouse down point to object's top left.

    CGoLink*    m_pTempLink;        //:temporary Link for Link creation drawing
    CGoPort*    m_pTempPortMM;      //:temporary Port for Link creation drawing-mouse move
    CGoPort*    m_pTempPortMD;      //:temporary Port for Link creation drawing-mouse down
    CGoPort*    m_pLastSnapToPort;  //:Port that Link "snapped" to on last mouse move 
    CRect       m_rectXOR;          //:temporary rect for XOR drawing

    
    enum PointerMode {PointerModeNone, 
                      PointerModeSelection, 
                      PointerModeResize, 
                      PointerModeMove,
                      PointerModeClone,
                      PointerModeCreateLink,
                      PointerModeCreateLinkFrom, 
                      PointerModeDragBoxSelection, 
                      PointerModeObjectSpecific,
                      PointerModeButton,
					  PointerModeBirdsEye
                      }; 
    PointerMode     m_pointermode;  //:current mode the user is in


    /* printing attributes */
    int         m_nPagesWide;       //:print support - pages wide   
    int         m_nPagesHigh;       //:print support - pages high
    int         m_nWidthLoMM;       //:print support - pages
    int         m_nHeightLoMM;       //:print support - pages
    BOOL        m_bPrintPreview;       //:print support - doing print preview

    /* drag -n- drop attributes */

    BOOL        m_bDirtyDropView;   //:drag/drop state   
    BOOL        m_bFirstMouseMove;  //:true on first call to MouseMove
    CGoView*    m_pViewDirty;       //:drag/drop state
    CGoRectangle*   m_pDragObject;  //:deag/drop state
    CPoint      m_PtDirty;          //:drag/drop state
    UINT        m_nLButtonDownFlags;   //:button down flags


private:
    CObList m_oblistObjects;        // view objects
    float   m_fdevPixelsPerUnit_x ; // Number of device pixels in a centimeter 
    float   m_fdevPixelsPerUnit_y ;  
    int m_logPixelsPerUnit ;      // Number of logical pixels per centimeter    
    int m_iScale ;                // Scale factor as a percent

    /* Button State  */
    
    BOOL        m_bInsideButton;    

    /* text editing hooks */

    CGoTextEdit*    m_pEditText;
    BOOL        m_bAbortInputAction;

    /* Timer support */
	UINT		m_nTimerEventId;
	UINT		m_nTimerId;
	CGoObject*	m_pTimerObj;

    /* bird's eye zoom Support
	  save old scale and position */
protected:
    CRect		m_rectPreBirdsEye;
	CRect		m_rectBirdsEye;
    CPoint      m_ptPreBirdsEyeScrollPos;
	int			m_nScalePreBirdsEye;
	CGoRectangle*   m_pBirdsEyeGoRect;
	HCURSOR		m_hMagnifyCursor;
	BOOL		m_bXorRectBirdsEye;

    /* Graphics performance knobs */
private:
    DWORD       m_nGdiBatchLimit;

    CGoHandle*  m_pHandleRight;
    CGoHandle*  m_pHandleBottom;
    CGoRectangle* m_pGrayRight;
    CGoRectangle* m_pGrayBottom;

    int         m_nClearHandleCount; 
    
    /* size of a pixel */

    CSize       m_sizePixelLP;
    
    /* Operations */

public:

    POSITION AddObjectAtHead(CGoObject* pObject);
    //:add object to view
    //!param:pObject - pointer to an object
    //Used within GO++ as a way to add selection handles, but not recommended for general use.
    POSITION AddObjectAtTail(CGoObject* pObject);
    //:add object to view
    //!param:pObject - pointer to an object
    //Used within GO++ as a way to add selection handles, but not recommended for general use.

    POSITION GetFirstObjectPos() const;
    //:Internal Use - iterate the view-specific objects
    CGoObject* GetNextObject(POSITION& pos) const;
    //:Internal Use - iterate the view-specific objects

    void RemoveObject(CGoObject* pObject);
    //:Internal Use - remove a view-specific object
      
    CGoObject* PickInView(CClientDC* pDC, CPoint ptToCheckLP, BOOL bSelectableOnly);
    //:Internal Use - hit test with view-specific objects


	BOOL GoSetTimer(UINT nElapse, CGoObject* pObject);
    //:Set a timer for a specific object
    //!param:nElapse - 
    //!param:pObject -
    // Current implementation only allows one active timer per view

    BOOL GoCancelTimer(CGoObject* pObject);
    //:Cancel a timer for a specific object
	BOOL DoTimer();
    //:(NOT SUPPORTED) 

/* Overridables */

protected:
    virtual void OnDraw(CDC* pDC);  
    //:overridden to draw this view 
    virtual void DoDrawBackgroundDecoration(CDC* pDC);  
    //:Override this function to draw something in the background
    //Can be used to draw a grid (see CGoGridView) or a background bitmap. 
    virtual void DoDrawDocumentObjects(CGoDocument* pDocument, CRect rectClip, CDC* pDrawDC);
    //:Internal method: draws the objects in the document
    virtual void DoDrawViewObjects(CRect rectClip, CDC* pDrawDC);
    //:Internal method: draws the objects in the view
    virtual void OnInitialUpdate();
    //:called when it is time to initialize the view
    //If you override this method, you must call CGoView::OnInitialUpdate.    OnInitialUpdate calls 
    //SetScrollSizes and sets m_bInitialized to TRUE.

    virtual void OnUpdate(CView* pSender, LPARAM lHint = 0L, CObject* pHint = NULL);
    //:something has changed and needs to be updated in the view
    //OnUpdate and OnDraw work as a pair to keep the screen updated. OnUpdate is called 
    //each time an object is modified to make sure that the rectangle around the object 
    //is Invalidated so that Windows will call back at OnDraw later to really update the screen.
    //<p>GO++ extends the definition of the CView::OnUpdate method by defining a number of lHints 
    //(see the enum UpdateAllFlags in go.h).  You can override OnUpdate in your view class by starting 
    //your hints at GO_Update_Last.

    virtual CGoObject* DoPickInDocument(CClientDC* pDC, CPoint ptToCheckLP, BOOL bSelectableOnly);
    //:Shorthand for calling Document's PickInDocument

    /* Activation */
    virtual void OnActivateView(BOOL bActivate, CView* pActivateView,
                    CView* pDeactiveView);
    //:hook to activate/deactivate selection
    virtual void OnClickOnBackground(CPoint point);
    //:overridable hook to get click on background event
    //!param:point - the x,y location of the click

/* Implementation */

public:
    void InitializeView() {OnInitialUpdate();}
    //:public version of OnInitialUpdate.  
    //Use when constructing view for use in a dialog box.

    CGoSelection* GetSelection()  const;
    //:get the selection object for this view
    //CGoView class works in conjunction with the CGoSelection class to maintain a 
    //separate selection for each View. 
    
    virtual BOOL DropObjectAllowed(CGoView* pSourceView, CGoObject* pSourceObject, CPoint
		pPoint) {return TRUE;}
    //:override to effect whether drop is allow
    virtual BOOL DropObject(CGoView* pSourceView, CGoObject* pSourceObject, CPoint pPoint, UINT nFlags);
    //:default drop handler
    virtual BOOL DropObjectAnimateDraw(CGoView* pSourceView, CGoObject* pSourceObject, CPoint pPoint);
    //:called during a drag to animate the action
    virtual BOOL DropObjectAnimateClear(CGoView* pSourceView, CGoObject* pSourceObject, CPoint pPoint);
    //:called during a drag to animate the action

    virtual void DoDragSelection(CClientDC* pDC, CPoint pointDP, CPoint point, int nEvent);
    //:called during a drag
    //!param:pDC - device context to use for drawing to the view.
    virtual void DoDropSelection(CClientDC* pDC, CPoint pointDP, CPoint point, int nEvent);
    //:called to drop after a drag
    //!param:pDC - device context to use for drawing to the view.
    
    virtual void DropFail();
    //:called from DoDropSelection when target isn't a GO++ View

    virtual void ClearSelection();
    //:clears the current selection
    void ScrollToPoint(CPoint pointLP);
    //:scroll the view to the point location indicated
    //!param:pointLP - position to scroll to, is logical units
    virtual void ScrollToObject(CGoObject* pObject);
    //:Make the object visible if it isn't by scrolling the window to it
    //!param:pObject - the object to scroll to
    
    virtual void CloseView();
    //:does a SendMessage(WM_CLOSE)

    virtual void SetScale(int percent, float clientRectFactor = 0.8) ;
    //:Sets the scale as a percentage, where 100% is normal scale
    //!param:percent - 50% is 2:1 ratio
    void SetScaleToFit(int nMinScale = 6);
    //:Sets scale so that it fits all the objects in document
    //!param:nMinScale - don't scale below this size
    void SetScaleToShowWholeDoc();
    //:Sets the scale to show the entire document space
    int GetScale() {return m_iScale;}  
    //:returns the current scale
    BOOL IsPrintPreview() {return m_bPrintPreview;}
    //:returns whether the view is in print preview mode

	void DoBirdsEyeView(BOOL bScaleToFit=TRUE);
    //:fancy zoom/navigate GUI.
    //See Demo1 for a sample of use
	void EndBirdsEyeView(BOOL bReset=FALSE);
    //:fancy zoom/navigate GUI.
    //See Demo1 for a sample of use
    virtual void EndBirdsEyeViewHook();
    //:fancy zoom/navigate GUI.
    //See Demo1 for a sample of use
    void EndBirdsEyeZoomOn(CRect* rectZoom);   
    //:fancy zoom/navigate GUI.
    //See Demo1 for a sample of use
    void EndBirdsEyeCenterOn(CPoint ptZoom);
    //:fancy zoom/navigate GUI.
    //See Demo1 for a sample of use
    void ZoomToRect(CRect* rectZoom);
    //:Zoom to Rectangle
    void ZoomToSelection();
    //:Zoom to fit selected objects

    virtual COLORREF GetPrimarySelectionColor();
    //:Returns the color being used for the primary selection
	//By default this is just a virtual hook that returns the application specific value 
	//for PrimarySelectionColor.
    virtual COLORREF GetSecondarySelectionColor();
    //:Returns the color being used for the secondary selection
	//By default this is just a virtual hook that returns the application specific value 
	//for SecondarySelectionColor.

#ifdef _DEBUG
    virtual void AssertValid() const;
    //:Debug support
	virtual void Dump(CDumpContext& dc) const;
    //:Debug support
#endif 

protected:   
    /* Handy helper drawing routines */

    void DrawXorRect(CClientDC* pDC, CRect* pRect);
    //:Internal Utility routine
    void DrawXorBox(CClientDC* pDC, CPoint pt1, CPoint pt2, CRect* pRectAspect=NULL);
    //:Internal Utility routine
    void AutoScroll(CPoint pointDP);
    //:Internal Utility routine
    
    /* Selection Support */

    virtual CGoPort* PickNearestPort(CClientDC* pDC, CPoint pPoint, int nTolerance = -1);
    //:used to snap link to nearest port

    //Ports have gravity when the user is in the process of creating a link from one 
    //port to another. PickNearestPort is used to find the nearest Port. The default 
    //for nTolerance is -1, which tells PickNearestPort to ask for the gravity from 
    //CGoAppMixIn::GetPortGravity . This hook allows an application to have a user-settable 
    //option that controls the distance where the Port's gravity grabs the Link.
    virtual void DoSelectionInBox (CRect* rect);
    //:called to select items at the end of a drag-box selection
    virtual void DoMoveSelection(CClientDC* pDC, CPoint pointDP, CPoint pointLP, int nEvent,
                                    BOOL bAutoScroll = TRUE);
    //:overridable function called by DoMouseMove and DoLButtonUp
    //!param:pDC - device context to use for drawing to the view.

    virtual void MoveSelection(CSize sizeOffset, CPoint pointLP, int nEvent);
    //:called to move selection 
    //It iterates through all of the items in the selection and moves them the appropriate 
    //offset if the object is Draggable.
    virtual void CancelMoveSelection() {}
    //:called when a move is cancelled
    virtual void GeometryUpdatedSelection();
    //:detect the end of a drag or resize without trapping GeometryChange;
    virtual void RestoreSelectionHandles(); 
    //:restore handles after drag
    virtual void ClearSelectionHandles();   
    //:erase handles for drag

    virtual void HandleResizing(CClientDC*, CPoint point, int nEvent);
    //:called to drive the object resizing process
    //!param:pDC - pointer to a DC to draw to
    //!param:point - location of the mouse
    //!param:nEvent - WM_LBUTTONDOWN, WM_LBUTTONUP or WM_MOUSEMOVE
    // Implicit Inputs - m_pCurrentObject and m_handlesHit.

    virtual CGoHandle* SelectedHandleTest(CClientDC* pDC, CPoint point);
    //:Returns a pointer to a CGoHandle if there is a CGoHandle object at pPoint.
    //!param:pDC - device context to use for drawing to the view.
    //!param:point - point to test

    virtual CGoPort* PortTest(CClientDC* pDC, CPoint point);
    //:utility method - returns TRUE if there is a CGoPort at point
    //!param:pDC - device context to use for drawing to the view.

    /* Link Creation hooks */

    void SetValidPorts();
    //:sets valid link status for each port
    // A "Link" has just been started by the user by mousing down on a valid "Source Port".
    // SetValidPorts sets the ValidLink
    // state for each port in the document.  This is done once to avoid lots of
    // calls to ValidLink.  Then, PickNearestPort can simply ask each port if
    // it is a valid port to connect to.
    //<br>m_pTempPortMD is the port the mouse went down on.
    void SetValidPorts2();
    //:sets valid link status for each port
    // A "Link" has just been started by the user by mousing down on a valid "Destination Port". 
    //SetValidPorts2 sets the ValidLink
    // state for each port in the document.  This is done once to avoid lots of
    // calls to ValidLink.  Then, PickNearestPort can simply ask each port if
    // it is a valid port to connect to.
    //<br>m_pTempPortMD is the port the mouse went down on.
    virtual BOOL ValidSourcePort(CGoPort* pFrom) {return TRUE;}  
    //:override by smarter subclass
    //ValidSourcePort is called in DoLButtonDown when a Port is under the mouse pointer. 
    //If an application would like to disallow certain ports from being the "from" end of a link, 
    //overriding this function provides that hook.
    virtual BOOL ValidDestinationPort(CGoPort* pFrom) {return TRUE;}  
    //:override by smarter subclass
    //ValidDestinationPort is called in DoLButtonDown when a Port is under the mouse pointer. 
    //If an application would like to disallow certain ports from being the "to" end of a link, 
    //overriding this function provides that hook.
    virtual BOOL ValidLink(CGoPort* pFrom, CGoPort* pTo) {return TRUE;} 
    //:for override by smarter subclass
    // A "Link" has just been started by the user, the view calls ValidLink
    // for each port in the document, then asks the CGoPort to remember the result
    // by calling SetValidLink(). This is done once to avoid lots of
    // calls to ValidLink during a link creation.  Then, PickNearestPort can 
    //simply ask each port if it is a valid port to connect to.

    virtual CGoLink* NewLink(CGoPort* pFrom, CGoPort* pTo);
    //:called by CGoView in DoLButtonUp to create a new Link.
    //!param: pFrom - the "from" port
    //!param: pTo - the "to" port
    //It is expected that applications keeping track of the graph being created will override this function.
    virtual void NoNewLink(CGoPort* pFrom, CGoPort* pInvalidTo); 
    //:override hook for derived class to know a link creation has ended without a "to" port. 

    /* input handling functions */

    virtual void DoLButtonDown(UINT nFlags, CPoint pointDP, CPoint pointLP, CClientDC* pDC);
    //:overridable hook called from OnLButtonDown handler
    virtual void DoLButtonUp(UINT nFlags, CPoint pointDP, CPoint pointLP, CClientDC* pDC);
    //:overridable hook called from OnLButtonUp handler
    virtual void DoMouseMove(UINT nFlags, CPoint pointDP, CPoint pointLP, CClientDC* pDC);
    //:overridable hook called from OnMouseMove handler
    virtual BOOL DoLButtonDblClk(UINT nFlags, CPoint pointDP, CPoint pointLP, CClientDC* pDC);
    //:overridable hook called from OnLButtonDblClk handler
    
    virtual void DoUncapturedMouseMove(UINT nFlags, CPoint pointDP, CPoint pointLP, CClientDC* pDC);
    //:overridable hook called from DoMouseMove
    virtual void DoSize(UINT nType, int cx, int cy);
    //:overridable hook called from OnSize handler
    virtual BOOL CancelActionInProgress(UINT nFlags, CPoint pointDP);
    //:overridable hook called from OnKeyDown, VK_ESCAPE handles

    /* cleanup functions  */

    void DeleteContents();
    //:deletes all of the objects added to the view.
    // called from the destructor
    
    /* Printing support  */
    virtual BOOL OnPreparePrinting(CPrintInfo* pInfo);
    //:overridable MFC print support
    virtual void OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo);
    //:overridable MFC print support, sets number of pages to print
    virtual void OnPrint(CDC* pDC, CPrintInfo* pInfo);
    //:overridable MFC print support, prints multipage jobs
    virtual void OnEndPrinting(CDC* pDC, CPrintInfo* pInfo);
    //:overridable MFC print support

    /* View Handles (for document resize) */

    void ViewHandles();
    //:unsupported

#ifndef AVOID_OLE
    /* The following routines support drag and drop via OLE 2.0
       These routines are not used by GO itself (which does not implement drag and drop via OLE)
       These routines are currently use by FVP DFD abd Catalog views */
    
    virtual BOOL OnDrop(COleDataObject* pDataObject,
        DROPEFFECT dropEffect, CPoint point);
    //:standard OLE Drag/Drop Support
    virtual DROPEFFECT OnDragEnter(COleDataObject* pDataObject,
        DWORD grfKeyState, CPoint point);
    //:standard OLE Drag/Drop Support
    virtual DROPEFFECT OnDragOver(COleDataObject* pDataObject,
        DWORD grfKeyState, CPoint point);
    //:standard OLE Drag/Drop Support
    virtual BOOL OnScroll(UINT nScrollCode, UINT nPos, BOOL bDoScroll = TRUE);
    //:calls CScrollView::OnScroll
    virtual void OnDragLeave();
    //:standard OLE Drag/Drop Support
    virtual void CancelLocalMove();
    //:standard OLE Drag/Drop Support
    virtual BOOL DoPasteItem(BOOL bLink, COleDataObject* pDataObject,
                            CPoint* pPoint, CPoint* pPointLP, DROPEFFECT de,
                            CLIPFORMAT cfFormat = (CLIPFORMAT)NULL);
    //:standard OLE Drag/Drop Support
    virtual DROPEFFECT SetDropEffect(DWORD grfKeyState);
    //:standard OLE Drag/Drop Support
    virtual void DropSiteAnimate(CPoint point);   
    //:standard OLE Drag/Drop Support
    virtual void DropSiteUnanimate();   
    //:standard OLE Drag/Drop Support
    virtual HGLOBAL SetObjectInfo(CClientDC* pDC = NULL, CPoint* ulc = NULL);
    //:standard OLE Drag/Drop Support
    virtual BOOL GetObjectInfo(COleDataObject* pDataObject, CSize* pSize, CSize* pOffset);
    //:standard OLE Drag/Drop Support

    static CLIPFORMAT GetcfObjectDescriptor() { return m_cfObjectDescriptor; }
    //:standard OLE Drag/Drop Support
    static CLIPFORMAT m_cfObjectDescriptor;
    //:standard OLE Drag/Drop Support

protected:
    BOOL        m_bInDrag;          //:OLE - drag in progress
    CPoint      m_dragPoint;        //:OLE - drag point
    CSize       m_dragSize;         //:OLE - drag size
    CSize       m_dragOffset;       //:OLE - drag offset
    DROPEFFECT  m_prevDropEffect;   //:OLE - Drop effect
    DROPEFFECT  m_prevNonNoneDropEffect; //:OLE - drop effect
#endif

private:
    int         m_nNewControlID;  

    /* autoscroll stuff */

    DWORD       m_dwLastTick;
    int         m_nScrollDelay;
protected:
    UINT        m_nTimerID;

public:
    /* text editing hooks  */

    virtual void SetEditControl(CGoTextEdit* pEdit);
    //:Internal method: tells view which text object is being editted
    CGoTextEdit* EditControl() {return m_pEditText;}
    //:returns the object being editted, if one is
    int GetTextControlId() {return IDC_TEXTEDIT;}
    //:ID to use for in-place text edit field
    BOOL IsEditingTextControl() {return (m_pEditText != NULL);}
    //:returns TRUE if in-place edit in progress
    virtual void DoEndEdit();
    //:call this method to end an in-place edit

    /* GoControl Hooks */
    
    virtual int GetNewControlID();
    //:overridable hook to get ID for control
    //autoincrements from base by default
    virtual void SetBaseControlID(int nBase);
    //:set first ID returned by GetNewControlID
    //defaults to 2000

    /* coordinate convenience functions */
    
    void GetClientRectLP(CRect* pRect);
    //:return GetClientRect in logical coordinates
	void GetClientRectLPZero(CRect* pRect);
    //:returns size of client rectangle in logical coordinates
    void GetRectDP(CRect* pRect);
    //:returns the DP of the LP rectangle passed in
    void ClientToDoc(CPoint &pt);
    //:convert device point to logical point
    void DocToClient(CPoint &pt);
    //:convert logical point to device point
    void ClientToDoc(CRect* rect);
    //:convert device CRect to logical CRect
    void DocToClient(CRect* rect);
    //:convert logical CRect to device CRect
    void ClientToDoc(CSize &s);
    //:convert device CSize to logical CSize
    void DocToClient(CSize &s);
    //:convert logical CSize to device CSize

    /* Link creation hook  */

    virtual BOOL StartNewLink(CGoPort* pPort, CPoint pointLP);
    //:called to start new link

protected:

	/* Handle new doc size */

	virtual void NewDocSize();
    //:called when document size changes

/* Message map functions */


protected:
    virtual BOOL OnCmdMsg(UINT nID, int nCode, void* pExtra,
        AFX_CMDHANDLERINFO* pHandlerInfo);

    //{{AFX_MSG(CGoView)
    afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
    afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
    afx_msg void OnMouseMove(UINT nFlags, CPoint point); 
    afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);
    afx_msg void OnSysColorChange();
    afx_msg LRESULT OnDoRefresh(WPARAM wParam, LPARAM lParam);  // user message
    afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnTimer(UINT nIDEvent);
    afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);  
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
    //}}AFX_MSG
    afx_msg void OnEnUpdate();
    DECLARE_MESSAGE_MAP()
};

#ifndef _DEBUG  // debug version in goview.cpp
inline CGoDocument* CGoView::GetDocument()
   { return(CGoDocument*) m_pDocument; }

#endif

/////////////////////////////////////////////////////////////////////////////

#endif // _GOVIEW_H_   
