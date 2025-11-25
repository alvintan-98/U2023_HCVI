/////////////////////////////////////////////////////////////////////////////
//@doc CODModel
//@module OdModel.h | Interface of the <c CODModel> class.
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

#ifndef __ODMODEL_H__
#define __ODMODEL_H__


// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL


#include <foundation\Mvc\MFC\MvcPresentationModel.h>

//@topic CODDiagramModel | CODDiagramModel is a preprocessor macro that is
// defined as CODModel. It is included for backward compatibility with the
// Objective Views name. A macro was used instead of a typedef, because
// the MFC serialization macros don't work for typedefs.
#define CODDiagramModel CODModel

/////////////////////////////////////////////////////////////////////////////
// CODModel
//
//@class This class is a container for the components on a canvas. The
// class <c CODViewport> is an observer of the model and is used to
// render the information stored in the model. The model also contains
// information describing the background and page settings.
//
// The model is responsible for maintaining a map of unique component
// identifiers. All component IDs are unique within a given model. The
// <c IODIdGenerator> interface is implemented by the model. Components
// have a method to return a pointer to this interface, which follows
// the chain of parents until it reaches the model.
//
// The model is derived from <c CODComponent> so that canvases can be
// nested just like components. Like all components, models have logical
// bounding rectangles, a logical origin, and properties.
//
// Commands can be executed against the model. The model stores a
// transaction model object that contains undo and redo buffers. The
// <mf CODModel::Do> function is used to execute commands and store
// then in the transaction model. <mf MvcPresentationModel_T::Undo> will
// undo the last command executed.
//
//@base public | MvcPresentationModel_T
//@base public | IODIdGenerator
//@base public | IODGraph
//
class CODModel : public sfl::MvcPresentationModel_T<CODComponent>,
                 public IODIdGenerator,
                 public IODGraph
{
	DECLARE_SERIAL(CODModel)

//@access Constructors & Destructor
public:
	//@cmember
	/* Constructor. */
	CODModel();
	//@cmember
	/* Destructor. */
	virtual ~CODModel();

	//@cmember
	/* Initialize the canvas model. */
	virtual void Initialize();

	typedef sfl::MvcPresentationModel_T<CODComponent> _BaseModel;

//@access Attributes
protected:

	//@cmember
	/* Modified status flag. */
	BOOL m_bIsModified;

	//@cmember
	/* A component displayed behind the canvas. */
	CODComponent* m_pBkgndComponent;

	//@cmember
	/* Non-zero if the background component is to be reference counted. */
	BOOL m_bBkgndCompRefCount;

	//@cmember
	/* Register of instance IDs. */
	CMap<ODComponentId,ODComponentId,CODComponent*,CODComponent*> m_mapID;

	//@cmember
	/* Page settings for this canvas. */
	CODPageSettings m_pageSettings;

	//@cmember
	/* Canvas's internal transaction model. */
	sfl::MvcTransactionModel m_tm;

	//@cmember
	/* True if OLE drag operation is originating from this canvas. */
	BOOL m_bDragSource;

	//@cmember
	/* True if OLE drag operation is terminating at 
	   (dragging objects over) this canvas. */
	BOOL m_bDragTarget;

	//@cmember
	/* The binary space partitioning tree used for hit testing. */
	CODBspTree m_bspTree;

	//@cmember
	/* Array of interfaces to components that receive property change notifications. */
	sfl::CCArray_T<IPropertyNotifySink*,IPropertyNotifySink*> m_propNotifySink;

	//@cmember
	//a flag to indicating if serialization is taking place
	static BOOL m_bIsSerializing;

public:

	//////////////////////
	// component naming
	virtual void GenerateComponentName(LPCTSTR strBase, LPTSTR* pstrResult);

	//@cmember
	/* Return the component ID of the canvas. */
	virtual ODComponentId GetID() const;

	//@cmember
	/* Sets the design mode state of the model */
	virtual BOOL GetDesignMode() const;

	//@cmember
	/* Returns the design mode state of the model */
	virtual void SetDesignMode(BOOL bDesignMode);

	//@cmember
	/* Returns the read-only state of the model */
	virtual BOOL GetReadOnly() const;

	//@cmember
	/* Sets the read-only state of the model */
	virtual void SetReadOnly(BOOL bReadOnly);

	//@cmember
	/* Returns the current can-select state of the model */
	virtual BOOL GetCanSelect() const;

	//@cmember
	/* Sets the current can-select state of the model */
	virtual void SetCanSelect(BOOL bCanSelect);

	//@cmember
	/* Returns the current can-edit-properties state of the model */
	virtual BOOL GetCanEditProps() const;

	//@cmember
	/* Sets the current can-edit-properties state of the model */
	virtual void SetCanEditProps(BOOL bCanEditProps);

	//@cmember
	/* Check for any canvas modifications. */
	virtual BOOL IsModified() const;

	//@cmember
	/* Flag the canvas as modified or unmodified. */
	virtual void SetModifiedFlag(const BOOL bIsModified);

	//@cmember
	/* Returns True if OLE drag operation is originating from this canvas. */
	BOOL IsDragSource() const;
	//@cmember
	/* Indicate if OLE drag operation is originating from this canvas. */
	void SetDragSource(const BOOL bDragSource);

	//@cmember
	/* True if OLE drag operation is terminating at 
	   (dragging objects over) this canvas. */
	BOOL IsDragTarget() const;
	//@cmember
	/* Indicate if OLE drag operation is terminating at 
	   (dragging objects over) this canvas. */
	void SetDragTarget(const BOOL bDragTarget);

	//@cmember
	/* Returns the size of the canvas in logical units. */
	CSize GetCanvasSize() const;
	//@cmember
	/* Sets the size of the canvas in logical units. */
	CSize SetCanvasSize(const CSize& szCanvas);
	//@cmember
	/* Gets the origin of the canvas in logical units. */
	CPoint GetCanvasOrigin() const;
	//@cmember
	/* Sets the origin of the canvas in logical units. */
	CPoint SetCanvasOrigin(const CPoint& ptCanvasOrg);

	//@cmember
	/* Gets the background color of the canvas. */
	COLORREF GetBkgndColor() const;
	//@cmember
	/* Sets the background color of the canvas. */
	void SetBkgndColor(const COLORREF crBkgndColor);

	//@cmember
	/* Gets the background component of the canvas. */
	CODComponent* GetBkgndComponent() const;
	//@cmember
	/* Sets the background component of the canvas. */
	void SetBkgndComponent(CODComponent* pBkgndComponent, BOOL bRefCount=FALSE);

	//@cmember
	/* Return reference to the page settings object */
	CODPageSettings& GetPageSettings();
	//@cmember
	/* Get page setup information */
	void GetPageSetupDlg(PAGESETUPDLG& pageSetupDlg);
	//@cmember
	/* Put page setup information */
	void SetPageSetupDlg(const PAGESETUPDLG& pageSetupDlg);
	//@cmember
	/* Gets the printing information. */
	void GetPrintInfo(CPrintInfo* pInfo);
	//@cmember
	/* Updates the unit of measurement used for page settings. */
	void UpdatePageSettingUnits(const OD_UNIT_OF_MEASURE units);

	//@cmember
	/* Set a flag that indicates if labels can be individually 
	   selected and moved.*/
	void SetLabelSelect(const BOOL bLabelSelect);

	//@cmember
	/* Gets the binary space partitioning tree in which to 
	   store positional information. */
	virtual CODBspTree* GetBspTree();

	static void SetSerialize(BOOL bTrue = TRUE){m_bIsSerializing = bTrue;};
	static BOOL IsSerializing() {return m_bIsSerializing;};

//@access Instance IDs
public:
	//@cmember
	/* Get a pointer to the ID generator interface for this model. */
	virtual IODIdGenerator* GetIdGenerator();
	//@cmember
	/* Creates a unique ID to register for a component. */
	virtual ODComponentId CreateUniqueID();
	//@cmember
	/* Registers the ID as unique to the component within this model. */
	virtual BOOL RegisterID(ODComponentId lID, CODComponent* pComp);
	//@cmember
	/* Unregisters an ID as unique */
	virtual BOOL UnregisterID(ODComponentId lID);
	//@cmember
	/* Unregisters an ID as unique */
	virtual BOOL UnregisterID(CODComponent* pComp);
	//@cmember
	/* Gets a component by ID */
	virtual CODComponent* GetComponent(ODComponentId lID);

//@access Operations
public:
	/////////////////////////////////////////////////////////////////////////
	//@access Transformation and movement methods

	//@cmember
	/* Set the origin of this component relative to the container and in the container's units */
	virtual CPoint SetOrigin(int x, int y);
	//@cmember
	/* Offset the origin of this component by specified deltas */
	virtual CPoint OffsetOrigin(int xOff, int yOff);
	//@cmember
	/* Move the origin of this component by specified deltas */
	virtual CPoint MoveOrigin(int xOff,int yOff);

	//@cmember
	/* Add a child to the end of the collection */
	virtual BOOL AppendChild(CODComponent* pChild);
	//@cmember
	/* Insert a child into the composite at a given position */
	virtual BOOL InsertChild(CODComponent* pChild, const int nIndex);
	//@cmember
	/* Remove a child from the composite */
	virtual BOOL RemoveChild(const int nIndex);
	//@cmember
	/* Remove a child from the composite */
	BOOL RemoveChild(CODComponent* pChild);

	//@cmember
	/* Append a set of child components to the model. */
	virtual BOOL AppendChildren(CODComponentSet* pCompSet);

	//@cmember
	/* Called by the framework when a child is added to this component. */
	virtual void OnAddChild(CODComponent* pChild);
	//@cmember
	/* Called by the framework when a child is removed from this component. */
	virtual void OnRemoveChild(CODComponent* pChild);

	//@cmember
	/* Parent has a chance to initialize properties for new children */
	virtual void InitChildProperties(CODComponent* pChild);

	//@cmember
	/* Test to see if the given component can be moved to 
	   the position specified */
	virtual BOOL IsValidLocation(CPoint& ptLoc, CODComponent* pComp);
	//@cmember
	/* Test to see if the given component can be moved 
	   by the offset specified */
	virtual BOOL IsValidMove(CODComponentSet& setComponents, int nMoveX, int nMoveY);
	//@cmember
	/* Finds a location for the components within the model. */
	virtual BOOL FindValidLocation(CODComponentSet& setComponents, int& nLocX, int &nLocY, LPRECT lprcComps=NULL);
	//@cmember
	/* Finds a valid location to move the components within the model. */
	virtual BOOL FindValidMove(CODComponentSet& setComponents, int& nMoveX, int &nMoveY, LPRECT lprcComps=NULL);
	//@cmember
	/* Finds a valid location for a set of points within the model. */
	virtual BOOL FindValidPoints(LPPOINT lpptStart, LPPOINT lpptPoints, int nCount);

	//@cmember
	/* This method is obsolete and should not be used anymore. Instead, use 
	   the quicker method <mf CODModel::GetComponentsContaining>. */
	virtual int GetComponentsHit(const CPoint& pt, CODComponentSet& setComponents, int nPadding);

	//@cmember
	/* Gets all top level components containing the point passed in. */
	int GetComponentsContaining(CODComponentSet* pCompSet, const CPoint point, const int nPadding);
	//@cmember
	/* Gets all top level components within the rectangle passed in. */
	int GetComponentsWithin(CODComponentSet* pCompSet, const CRect rect);
	//@cmember
	/* Gets all top level components intersecting with the rectangle passed in. */
	int GetComponentsIntersecting(CODComponentSet* pCompSet, const CRect rect);

	//@cmember
	/* Get component with focus. */
	CODComponent* GetComponentFromFocus(HWND hWndFocus);
	//@cmember
	/* Gets the next component in the tab order after the given tab index. */
	CODComponent* GetNextTabStop(const int nTabIndex);
	//@cmember
	/* Gets the previous component in the tab order before the given tab index. */
	CODComponent* GetPrevTabStop(const int nTabIndex);

	//@cmember
	/* Move components by an offset */
	virtual void MoveComponents(CODComponentSet* pCompSet, int nMoveX, int nMoveY);
	//@cmember
	/* Rotate components in place */
	virtual void RotateComponents(CODComponentSet* pCompSet, int nAngle, CSize sizeAspectRatio = odg_sizeDefaultAspectRatio);
	//@cmember
	/* Scale components in relation to a control point */
	virtual void ScaleComponents(CODComponentSet* pCompSet, float fScaleX, float fScaleY, OD_CONTROL_POINT nControlPoint);

	//@cmember
	/* Align the sides of a set of components. */
	virtual void AlignComponents(CODComponentSet* pCompSet, OD_ALIGNMENT nAlignment);
	//@cmember
	/* Change the order of the components on the canvas. */
	virtual void OrderComponents(CODComponentSet* pCompSet, OD_ORDER nOrderType);

	//@cmember
	/* Space the components evenly down the canvas. */
	virtual void SpaceComponentsDown(CODComponentSet* pCompSet, const int nVertSpacing);
	//@cmember
	/* Space the components evenly down the canvas. */
	virtual void SpaceComponentsDown(CODComponentSet* pCompSet);
	//@cmember
	/* Space the components evenly across the canvas. */
	virtual void SpaceComponentsAcross(CODComponentSet* pCompSet, const int nHorzSpacing);
	//@cmember
	/* Space the components evenly across the canvas. */
	virtual void SpaceComponentsAcross(CODComponentSet* pCompSet);

	//@cmember
	/* Set the width of a set of components. */
	virtual void SetComponentWidth(CODComponentSet* pCompSet, const int nWidth, OD_CONTROL_POINT nControlPoint);
	//@cmember
	/* Set the height of a set of components. */
	virtual void SetComponentHeight(CODComponentSet* pCompSet, const int nHeight, OD_CONTROL_POINT nControlPoint);
	//@cmember
	/* Set the size of a set of components. */
	virtual void SetComponentSize(CODComponentSet* pCompSet, const CSize& szBounds, OD_CONTROL_POINT nControlPoint);

	//@cmember
	/* Group a set of components together in one composite component. */
	virtual void GroupComponents(CODComponentSet* pCompSet, CODComponent* pGroup, int nIndex = -1);
	//@cmember
	/* Ungroup composite components into their subcomponents. */
	virtual void UngroupComponent(CODComponent* pGroup, CODIndexMap* pIndexMap = NULL);

	//@cmember
	/* Insert a vertex into a set of <c CODPointComponent>-derived components */
	virtual void InsertVertex(CODComponentSet* pCompSet, int nVertexIndex, CPoint ptVertex);
	//@cmember
	/* Deletes a vertex from a set of <c CODPointComponent>-derived components */
	virtual void DeleteVertex(CODComponentSet* pCompSet, int nVertexIndex);
	//@cmember
	/* Moves a vertex into a set of <c CODPointComponent>-derived components */
	virtual void MoveVertex(CODComponentSet* pCompSet, int nVertexIndex, int nOffsetX, int nOffsetY);

	//@cmember
	/* Changes the provided property amongst the set of provided components */
	virtual void ChangeProperty(CODComponentSet* pCompSet, CODProperty* pProperty, DWORD dwChangeFlags = OD_CHANGE_ALL);

	//@cmember
	/* Change the name of a component. */
	virtual void ChangeName(CODComponent* pComp, CString strName);
	//@cmember
	/* Change the text of a component. */
	virtual void ChangeText(CODComponentSet* pCompSet, const LPCTSTR lpszText);

	//@cmember
	/* Change the line color of a component. */
	virtual void ChangeLineColor(CODComponentSet* pCompSet, COLORREF crLineColor);
	//@cmember
	/* Change the line width of a component. */
	virtual void ChangeLineWidth(CODComponentSet* pCompSet, int nLineWidth);
	//@cmember
	/* Change the line style of a component. */
	virtual void ChangeLineStyle(CODComponentSet* pCompSet, int nLineStyle);

	//@cmember
	/* Change the fill color of the provided set of components */
	virtual void ChangeFillColor(CODComponentSet* pCompSet, COLORREF crFillColor);
	//@cmember
	/* Change the fill style of the provided set of components */
	virtual void ChangeFillStyle(CODComponentSet* pCompSet, int nFillStyle);
	//@cmember
	/* Change the fill hatch of the provided set of components */
	virtual void ChangeFillHatch(CODComponentSet* pCompSet, int nFillHatch);
	//@cmember
	/* Change the fill pattern of the provided set of components */
	virtual void ChangeFillPattern(CODComponentSet* pCompSet, sfl::SECDib* pPattern);

	//@cmember
	/* Change the font of the provided set of components */
	virtual void ChangeFontFaceName(CODComponentSet* pCompSet, LPCTSTR lpszFontFaceName);
	//@cmember
	/* Change the font point size of the provided set of components */
	virtual void ChangeFontPointSize(CODComponentSet* pCompSet, int nPointSize);
	//@cmember
	/* Change the font color of the provided set of components */
	virtual void ChangeFontColor(CODComponentSet* pCompSet, COLORREF crFontColor);
	//@cmember
	/* Change the font weight of the provided set of components */
	virtual void ChangeFontWeight(CODComponentSet* pCompSet, int nFontWeight);
	//@cmember
	/* Change the font italic attribute of the provided set of components */
	virtual void ChangeFontItalic(CODComponentSet* pCompSet, BOOL bFontItalic);
	//@cmember
	/* Change the font underline attribute of the provided set of components */
	virtual void ChangeFontUnderline(CODComponentSet* pCompSet, BOOL bFontUnderline);
	//@cmember
	/* Change the font strikeout attribute of the provided set of components */
	virtual void ChangeFontStrikeout(CODComponentSet* pCompSet, BOOL bFontStrikeout);

//@access Graph navigation
public:
	//@cmember
	/* Get an interface pointer to the given node. */
	virtual IODNode* GetNode(const ODComponentId nodeId);
	//@cmember
	/* Get an interface pointer to the given edge. */
	virtual IODEdge* GetEdge(const ODComponentId edgeId);

//@access Implementation
public:
	//@cmember
	/* Updates component region amongst all canvas model observers */
	void UpdateComponent(CODComponent* pComp, int nType = OD_UPDATE_CURRENT_POS);
	//@cmember
	/* Updates regions of components in provided component
	   set amongst all canvas model observers */
	void UpdateComponents(CODComponentSet* pCompSet, int nType = OD_UPDATE_CURRENT_POS);

	//@cmember
	/* Push this component's transform onto the transform stack */
	virtual void PushTransform();
	//@cmember
	/* Pop the transform stack. */
	virtual void PopTransform();

	//@cmember
	/* Calculates a region based on the model's clipping rectangle */
	virtual void CalculateRgn(CODRgn* pRgn);
	//@cmember
	/* Callback used to notify a parent that a child region has changed. */
	virtual void OnChildRgnUpdate(CODComponent* pComp);

	//@cmember
	/* Called when a property is changed. */
	virtual void OnPropertyChange(const CODProperty& prop);

	//@cmember
	/* Serialize the model. */
	virtual void Serialize(CArchive& ar);

	// Execute and log a command - inherited from MvcPresentationModel_T
	virtual BOOL Do(sfl::MvcCommand* pCmd);

	/////////////////////////////////////////////////////////////////////////
	// IODObject

	BEGIN_GUID_MAP(CODModel)
		GUID_CHAIN_ENTRY(CODComponent)
		GUID_CHAIN_ENTRY(_BaseModel)
		GUID_ENTRY(IODGraph)
	END_GUID_MAP

	//@cmember
	/* Add a reference to this object. */
	virtual ULONG STDMETHODCALLTYPE AddRef();
	//@cmember
	/* Release a reference to this object. */
	virtual ULONG STDMETHODCALLTYPE Release();

#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif // _DEBUG
};

/////////////////////////////////////////////////////////////////////////////
// CODModel inline methods

//@mfunc Return the component ID of the canvas.
//@rdesc The unique ID.
inline ODComponentId CODModel::GetID() const
{
	return CODComponent::GetID();
}

//@mfunc Add a reference to this object.
//@rdesc New reference count value.
inline ULONG CODModel::AddRef()
{
	return CODComponent::AddRef();
}

//@mfunc Release a reference to this object.
//@rdesc New reference count value.
inline ULONG CODModel::Release()
{
	return CODComponent::Release();
}

//@mfunc Gets this component's binary space partitioning tree used to store 
// positional information.
//@rdesc A pointer to the BSP tree.
inline CODBspTree* CODModel::GetBspTree()
{
	return &m_bspTree;
}

//@mfunc Returns the modified state of the canvas.
//@rdesc The canvas modified state.
inline BOOL CODModel::IsModified() const
{
	return m_bIsModified;
}

//@mfunc Sets the modified state of the canvas.
//@rdesc void
//@parm The new canvas modified state.
inline void CODModel::SetModifiedFlag(const BOOL bIsModified)
{
	m_bIsModified = bIsModified;
}

//@mfunc Returns whether the canvas is in a design-mode state
//@rdesc The current state value
inline BOOL CODModel::GetDesignMode() const
{
	BOOL bDesignMode;
	GetValue(OD_PROP_DESIGN_MODE, bDesignMode);
	return bDesignMode;
}

//@mfunc Sets the design-mode state value of the model
//@rdesc void
//@parm The new design-mode state value
inline void CODModel::SetDesignMode(BOOL bDesignMode)
{
	SetValue(OD_PROP_DESIGN_MODE, bDesignMode);
}

//@mfunc Returns whether the canvas is in a read-only state
//@rdesc The current state value
inline BOOL CODModel::GetReadOnly() const
{
	CODEditProperties* pPropEdit = (CODEditProperties*) GetProperty(OD_PROP_EDIT);

	if(pPropEdit)
		return pPropEdit->GetReadOnlyFlag();

	return FALSE;
}

//@mfunc Sets the read-only state value of the model
//@rdesc void
//@parm The new read-only state value
inline void CODModel::SetReadOnly(BOOL bReadOnly)
{
	CODEditProperties propEdit;
	propEdit.SetReadOnly(bReadOnly);
	CODComponent::ChangeProperty(&propEdit, OD_CHANGE_EDIT_READ_ONLY);
}

//@mfunc Returns whether the canvas is in a can-select-components state
//@rdesc The new can-select-components state value
inline BOOL CODModel::GetCanSelect() const
{
	CODEditProperties* pPropEdit = (CODEditProperties*) GetProperty(OD_PROP_EDIT);

	if(pPropEdit)
		return pPropEdit->GetCanSelectFlag();

	return TRUE;
}

//@mfunc Sets the can-select-components state value of the model
//@rdesc void
//@parm The new can-select-components state value
inline void CODModel::SetCanSelect(BOOL bCanSelect)
{
	CODEditProperties propEdit;
	propEdit.SetCanSelect(bCanSelect);
	CODComponent::ChangeProperty(&propEdit, OD_CHANGE_EDIT_CAN_SELECT);
}

//@mfunc Returns whether the canvas is in a can-edit-properties state
//@rdesc The new can-edit-properties state value
inline BOOL CODModel::GetCanEditProps() const
{
	CODEditProperties* pPropEdit = (CODEditProperties*) GetProperty(OD_PROP_EDIT);

	if(pPropEdit)
		return pPropEdit->GetCanEditPropsFlag();

	return TRUE;
}

//@mfunc Sets the can-edit-properties state value of the model
//@rdesc void
//@parm The new can-edit-properties state value
inline void CODModel::SetCanEditProps(BOOL bCanEditProps)
{
	CODEditProperties propEdit;
	propEdit.SetCanEditProps(bCanEditProps);
	CODComponent::ChangeProperty(&propEdit, OD_CHANGE_EDIT_CAN_EDIT_PROPS);
}

//@mfunc Gets the size of the canvas in logical units.
//@rdesc The canvas size.
inline CSize CODModel::GetCanvasSize() const 
{ 
	return GetSize(); 
}

//@mfunc Gets the size of the canvas in logical units.
//@rdesc The canvas size.
inline CPoint CODModel::GetCanvasOrigin() const 
{ 
	return GetOrigin(); 
}

//@mfunc Gets the background color of the canvas.
//@rdesc The background color.
inline COLORREF CODModel::GetBkgndColor() const
{ 
	COLORREF crBkgnd;
	GetValue(OD_PROP_BKCOLOR, crBkgnd);
	return crBkgnd;
}

//@mfunc Gets the background component of the canvas.
//@rdesc A pointer to the background component.
inline CODComponent* CODModel::GetBkgndComponent() const
{
	return m_pBkgndComponent;
}

//@mfunc Returns the page settings for the canvas (printer device-based).
//@rdesc The current canvas page settings.
inline CODPageSettings& CODModel::GetPageSettings()
{
	return m_pageSettings;
}

//@mfunc Callback used to notify a parent that a child region has changed.
//@rdesc void
//@parm Child component that has updated its region.
inline void CODModel::OnChildRgnUpdate(CODComponent*)
{
	return;
}

//@mfunc Push this component's transform onto the transform stack
//@rdesc void
inline void CODModel::PushTransform()
{
	return;
}

//@mfunc Pop the transform stack.
//@rdesc void
inline void CODModel::PopTransform()
{
	return;
}

//@mfunc Returns True if OLE drag operation is originating from this canvas.
//@rdesc TRUE if this is the drag source.
inline BOOL CODModel::IsDragSource() const
{
	return m_bDragSource; 
}

//@mfunc Indicate if OLE drag operation is originating from this canvas
//@rdesc void
inline void CODModel::SetDragSource(const BOOL bDragSource)
{
	m_bDragSource = bDragSource;
}

//@mfunc True if OLE drag operation is terminating at (dragging objects over) this canvas
//@rdesc TRUE if this is the drag target.
inline BOOL CODModel::IsDragTarget() const
{
	return m_bDragTarget;
}

//@mfunc Indicate if OLE drag operation is terminating at (dragging objects over) this canvas
//@rdesc void
inline void CODModel::SetDragTarget(const BOOL bDragTarget)
{
	m_bDragTarget = bDragTarget;
}

//@mfunc Get a pointer to the ID generator interface for this model.
//@rdesc Pointer to Id generator interface.
inline IODIdGenerator* CODModel::GetIdGenerator()
{
	return this;
}




/////////////////////////////////////////////////////////////////////////////

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODMODEL_H__

/////////////////////////////////////////////////////////////////////////////
