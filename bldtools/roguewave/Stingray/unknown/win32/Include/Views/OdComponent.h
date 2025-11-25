/////////////////////////////////////////////////////////////////////////////
//@doc CODComponent
//@module OdComponent.h | Interface of the <c CODComponent> class.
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
#ifndef __ODCOMPONENT_H__
#define __ODCOMPONENT_H__

#include <Foundation\Properties\PropContainer.h>

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

// Forward references
class CODComponent;
class CODBspTree;
class CODComponentPosition;
class CODComponentOrderedSet;

///////////////////////////////////////////////////////////////////////////
// Collection definitions

//@type CODComponentSet | An array of CODComponent pointers.
//@iex typedef CCArray_T<CODComponent*,CODComponent*> CODComponentSet;
//@xref <c CCArray_T>, <c CODComponent>, <t CODComponentIterator>, <t CODComponentMap>
typedef sfl::CCArray_T<CODComponent*,CODComponent*> CODComponentSet;

//@type CODComponentIterator | An iterator for CODComponentSet collections.
//@iex typedef Iterator_T<CODComponent*> CODComponentIterator;
//@xref <c Iterator_T>, <c CODComponent>, <t CODComponentSet>
typedef sfl::Iterator_T<CODComponent*> CODComponentIterator;

//@type CODComponentMap | A map of CODComponent pointers to boolean values.
//@iex typedef CMap<CODComponent*,CODComponent*,BOOL,BOOL> CODComponentMap;
//@xref <c CODComponent>, <t CODComponentSet>
typedef CMap<CODComponent*,CODComponent*,BOOL,BOOL> CODComponentMap;

//@type OD_COMPONENT_COMPARE | Pointer to function that compares two components.
typedef int (*OD_COMPONENT_COMPARE)(CODComponent* pComp1, CODComponent* pComp2);

/////////////////////////////////////////////////////////////////////////////
// CODComponent
//
//@class Base class for component objects.
//
// A component occupies a rectangular area in the logical space of the
// model. The virtual function <mf CODComponent::Draw> is inherited
// from <c MvcVisualComponent>. The virtual function <mf CODComponent::OnDraw>
// is called from <mf CODComponent::Draw> and is overridden in subclasses
// to implement drawing.
//
// The origin and size of a component are stored as logical integers.
// Points are also represented as logical integers. These logical units
// are converted to device units when the component is rendered to a
// device context. The mapping mode, window extents, and viewport extents
// set in the device context determine the number of pixels that are
// drawn on the output device.
//
// All components contain a transform matrix - see <c CODTransform>. The
// transformation matrix is used to translate, rotate, and scale points
// used to draw the component. The functions <mf CODComponent::Translate>,
// <mf CODComponent::Rotate>, and <mf CODComponent::Scale> are used to
// set values in the matrix. Subclasses generally transform their points
// just before rendering in <mf CODComponent::OnPrepareDC>.
//
// Points are referred to as local coordinates prior to having a
// component's transformations applied. Local coordinates are points
// that are relative to the component's own local coordinate system.
// Local coordinates become world coordinates after they are transformed
// using the component's transformation matrix. World coordinates are
// still logical coordinates. They become device coordinates when they
// are used in a device context. The component's <c CODRgn> member
// variable and the bounding rectangle returned by <mf CODComponent::GetBounds>
// are calculated and stored in world coordinates.
//
// Components can be assigned properties at runtime. A property is an
// object that consists of an identifier and a value. The base class for
// all properties is <c CODProperty>. Properties can include fonts, line
// widths and colors, brush colors, booleans, strings, integers, etc. Additionally,
// CODComponent supports <c IODPropertyContainer> which provides a generic way
// to access and manipulate a component's properties.
//
// Components can be nested. A component can have 0 to N child components.
//
// The following properties are added to the component by this class:
//
// OD_PROP_EDIT
//
//@base public | CCmdTarget
//@base public | MvcVisualComponent
//@base public | CPropertyContainer<lt>IODPropertyContainer, CPropertyNoopAccessor<gt>
//
//@xref <t Component Property Identifiers>
//
class CODComponent : public CCmdTarget,
					 public sfl::MvcVisualComponent,
					 public sfl::CPropertyContainer<IODPropertyContainer, sfl::CPropertyNoopAccessor>
{
	DECLARE_SERIAL(CODComponent)

//@access Construction/Destruction
public:
	//@cmember
	/* Constructor. */
	CODComponent();
	//@cmember
	/* Copy constructor. */
	CODComponent(const CODComponent& src);
	//@cmember
	/* Destructor. */
	virtual ~CODComponent();

	//@cmember
	/* Creates the component and initializes the data members. */
	BOOL Create(UINT nID);
	//@cmember
	/* Creates the component out of a list of visual components. */
	BOOL Create(CODComponentSet* pCompSet);
	//@cmember
	/* Initializes the type and name strings of the component. */
	BOOL InitTypeAndName(UINT nID);

	//@cmember
	/* Assignment operator. */
	CODComponent& operator=(const CODComponent& src);

	//@cmember
	/* Create a duplicate copy of this object. */
	virtual CODComponent* Dup() const;
	
//@access Attributes
protected:
	//@cmember
	/* Unique ID for the component. */
	ODComponentId m_lID;
	//@cmember
	/* The order in which this component is drawn with respect to its peers. */
	int m_nZOrder;

	//@cmember
	/* Pen for general drawing or tracking. */
	CPen* m_pPen;
	//@cmember
	/* Font for general drawing or tracking. */
	CFont* m_pFont;
	//@cmember
	/* Brush for general drawing or tracking. */
	CBrush* m_pBrush;

	//@cmember
	/* Region occupied by component. */
	CODRgn m_rgn;

	//@cmember
	/* Rectangle used to align the component to the grid. */
	CRect m_rcAlign;

	//@cmember
	/* The previous bounding rectangle. */
	CRect m_rcOldBounds;

	//@cmember
	/* TRUE if the component is in tracking mode. */
	BOOL m_bTracking;

	//@cmember
	/* Transformation matrix. */
	CODTransform* m_pXform;

	//@cmember
	/* Transformation stack. */
	static CThreadLocal<CODTransformStack> m_transformStack;

	//@cmember
	/* Pointer to component's parent */
	CODComponent* m_pParent;

	//@cmember
	/* List of child components */
	CODComponentSet m_setComponents;

	//@cmember
	/* List of component properties. */
	CList<CODPropPtr,CODPropPtr> m_listProperties;

	//@cmember
	/* Hook for user data object. */
	CObject* m_pUserData;

	//@cmember
	/* Reference count value. */
	ULONG m_ulRefCount;

	typedef sfl::MvcVisualComponent _BaseVisual;
	typedef sfl::IPropertyContainer _IPropertyContainer;
// Operations
public:

	// The GUID map implements the QueryGuid function
	BEGIN_GUID_MAP(CODComponent)
		GUID_ENTRY(IODPropertyContainer)
		GUID_ENTRY(_IPropertyContainer)
		GUID_CHAIN_ENTRY(_BaseVisual)
	END_GUID_MAP

	//@cmember
	/* Add a reference to this object. */
	virtual ULONG STDMETHODCALLTYPE AddRef();
	//@cmember
	/* Release a reference to this object. */
	virtual ULONG STDMETHODCALLTYPE Release();

	/////////////////////////////////////////////////////////////////////////
	//@access Identification methods

	//@cmember
	/* Get the ID of the component. */
	ODComponentId GetID() const;
	//@cmember
	/* Set the ID of this component. Do not call this directly! 
	   This is for use by the diagram model.*/
	void SetID(const ODComponentId lID);

	//@cmember
	/* Get a pointer to the IUnknown for an ActiveX control component */
	virtual IUnknown* GetAxControl() { return NULL; }

	//@cmember
	/* Get a pointer to the ID generator interface for this component. */
	virtual IODIdGenerator* GetIdGenerator();
	//@cmember
	/* Register a unique ID for this component with the ID generator. */
	virtual ODComponentId RegisterID(IODIdGenerator* pIIdGenerator);
	//@cmember
	/* Remove the unique ID for this component from the ID generator. */
	virtual BOOL UnregisterID(IODIdGenerator* pIIdGenerator);

	//@cmember
	/* Get the type of the component. */
	CString GetType() const;
	//@cmember
	/* Set the type of the component. */
	void SetType(const CString strType);

	//@cmember
	/* Get the name of the component. */
	CString GetName() const;
	//@cmember
	/* Set the name of the component. */
	virtual void SetName(const CString strName);

	/////////////////////////////////////////////////////////////////////////
	//@access Z-Order methods

	//@cmember
	/* Gets the z-order of this component with respect to its peers. */
	int GetZOrder() const;
	//@cmember
	/* Sets the z-order of this component. */
	void SetZOrder(const int nZOrder);

	//@cmember
	/* Updates the z-order of this component's children. */
	void UpdateZOrder(int nIndex);

	//@cmember
	/* Sorts a set of components based on their z-order. */
	void ZOrderSort(CODComponentSet* pCompSet);
	//@cmember
	/* Sorts a set of components based on their z-order. */
	void ZOrderSort(CODComponentSet* pCompSet, int nLower, int nUpper);

	//@cmember
	/* Gets the binary space partitioning tree in which to store 
	   positional information.  */
	virtual CODBspTree* GetBspTree();

	//@cmember
	/* Gets the parent's binary space partitioning tree in which to 
	   store positional information. */
	virtual CODBspTree* GetParentBspTree();

	/////////////////////////////////////////////////////////////////////////
	//@access Composite methods

	//@cmember
	/* Return a pointer to the list of child components. */
	virtual CODComponentSet* GetComponents();
	//@cmember
	/* Return number of children in the composite. */
	virtual int GetChildCount() const;
	//@cmember
	/* Set the parent of this component. */
	virtual void SetParent(CODComponent* pParent);
	//@cmember
	/* Return a pointer to the parent of this component. */
	virtual CODComponent* GetParent() const;
	//@cmember
	/* Return the collection index of a given child in the composite. */
	virtual int LocateChild(CODComponent* pChild) const;
	//@cmember
	/* Return a pointer to a child given the collection index. */
	virtual CODComponent* GetChild(const int nIndex) const;
	//@cmember
	/* Add a child to the end of the collection. */
	virtual BOOL AppendChild(CODComponent* pChild);
	//@cmember
	/* Add a set of children to the end of the collection. */
	virtual BOOL AppendChildren(CODComponentSet* pCompSet);
	//@cmember
	/* Insert a child into the composite at a given position. */
	virtual BOOL InsertChild(CODComponent* pChild, const int nIndex);
	//@cmember
	/* Insert a child into the composite at a given position. */
	BOOL InsertChild(CODComponent* pChild, const int nIndex, CPoint ptInsertAt);
	//@cmember
	/* Remove a child from the composite. */
	virtual BOOL RemoveChild(const int nIndex);
	//@cmember
	/* Remove a child from the composite. */
	BOOL RemoveChild(CODComponent* pChild);
	//@cmember
	/* Remove a list of children from the composite. */
	void RemoveChildren(CODComponentSet* pCompSet);
	//@cmember
	/* Remove all children from the composite. */
	void RemoveAllChildren();
	//@cmember
	/* Determines if the given component is a child of this component. */
	virtual BOOL IsChild(CODComponent* pComp) const;
	//@cmember
	/* Return a pointer to the parent component of the given child. */
	CODComponent* LocateParent(CODComponent* pChild);
	//@cmember
	/* Parent has a chance to initialize properties for new children. */
	virtual void InitChildProperties(CODComponent* pChild);
	//@cmember
	/* Test to determine if this component can be included in the given group. */
	virtual BOOL GroupCompatible(CODComponentSet* pCompSet) const;

	/////////////////////////////////////////////////////////////////////////
	//@access Property methods

	//@cmember
	/* Get the number of properties in the container. */
	virtual int GetPropertyCount() const;
	//@cmember
	/* Get the property using an index into the container. */
	virtual sfl::IProperty* GetPropertyAt(const int nPropIdx);
	//@cmember
	/* Get a property value using the property ID. */
	virtual bool GetPropertyValue(const sfl::PropertyId propId, VARIANT& propVal) const;
	//@cmember
	/* Get a string representing the property value using a property ID. */
	virtual bool GetPropertyString(const sfl::PropertyId propId, BSTR& propVal) const;
	//@cmember
	/* Get a property value using the property ID. Converts value to container if applicable. */
	virtual bool GetPropertyContainer(const sfl::PropertyId propId, sfl::IPropertyContainer **container) const;
	//@cmember
	/* Set a property value using the property ID. */
	virtual bool PutPropertyValue(const sfl::PropertyId propId, const VARIANT& propVal);
	//@cmember
	/* Set a property value using the property ID and a string representing the value. */
	virtual bool PutPropertyString(const sfl::PropertyId propId, const BSTR& propVal);

	//@cmember
	/* Return a pointer to the specified property. */
	CODProperty* GetProperty(int nPropId, const BOOL bSearchParents = FALSE) const;
	//@cmember
	/* Return a copy of the specified property. */
	BOOL GetProperty(CODProperty* pPropOut, int nPropId, const BOOL bSearchParents = FALSE) const;
	//@cmember
	/* Set the specified property. */
	virtual void SetProperty(CODProperty* pProperty);
	//@cmember
	/* Changes the specified property. */
	virtual BOOL ChangeProperty(CODProperty* pProperty, DWORD dwChangeFlags = OD_CHANGE_ALL);

	//@cmember
	/* Add the specified property. */
	virtual BOOL AddProperty(CODProperty& prop);
	//@cmember
	/* Updates the specified property. */
	virtual BOOL UpdateProperty(CODProperty& prop);
	//@cmember
	/* Remove the specified property. */
	virtual BOOL RemoveProperty(const int nPropId);
	//@cmember
	/* Return a copy of the specified property. */
	virtual BOOL GetProperty(const int nPropId, CODProperty& prop);

	//@cmember
	/* Gets the value of the given string property. */
	virtual BOOL GetValue(const int nPropId, CString& strValue) const;
	//@cmember
	/* Gets the value of the given integer property. */
	virtual BOOL GetValue(const int nPropId, int& nValue) const;
	//@cmember
	/* Gets the value of the given unsigned integer property. */
	virtual BOOL GetValue(const int nPropId, UINT& nValue) const;
	//@cmember
	/* Gets the value of the given DWORD property. */
	virtual BOOL GetValue(const int nPropId, DWORD& dwValue) const;
	//@cmember
	/* Gets the value of the given float property. */
	virtual BOOL GetValue(const int nPropId, float& fValue) const;
	//@cmember
	/* Sets the value of the given string property. */
	virtual BOOL SetValue(const int nPropId, LPCTSTR lpszValue);
	//@cmember
	/* Sets the value of the given integer property. */
	virtual BOOL SetValue(const int nPropId, const int nValue);
	//@cmember
	/* Sets the value of the given unsigned integer property. */
	virtual BOOL SetValue(const int nPropId, const UINT nValue);
	//@cmember
	/* Sets the value of the given unsigned DWORD property. */
	virtual BOOL SetValue(const int nPropId, const DWORD dwValue);
	//@cmember
	/* Sets the value of the given float property. */
	virtual BOOL SetValue(const int nPropId, const float fValue);

	//@cmember
	/* Return a pointer to the ambient property container. */
	virtual IODPropertyContainer* GetAmbientPropertyContainer() const;

	//@cmember
	/* Called when a property is changed. */
	virtual void OnPropertyChange(const CODProperty& prop);
	//@cmember
	/* Called when an ambient property is changed. */
	virtual void OnAmbientPropertyChange(const int nPropId);

	//@cmember
	/* Assign default properties. */
	virtual void AssignDefaultProperties(CODPropertySet* pDefaults = NULL);
	//@cmember
	/* Update property cache and eliminate duplicates. */
	void CacheProperties();

	//@cmember
	/* Static helper function to determine if the properties of a 
	   component set can be edited */
	static BOOL IsSetEditable(CODComponentSet* pCompSet);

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
	/* Return the transformation matrix for this component. */
	virtual CODTransform* GetTransform();
	//@cmember
	/* Return the transformation matrix for this component. */
	void GetTransform(CODTransform& xForm);
	//@cmember
	/* Set the transformation matrix for this component. */
	virtual void SetTransform(CODTransform* pXform);
	//@cmember
	/* Set the transformation matrix for this component. */
	void SetTransform(const CODTransform& xForm);

	//@cmember
	/* Moves the component by an offset. */
	virtual void Translate(int nOffsetX, int nOffsetY);
	//@cmember
	/* Determines if the component can be moved to the given offsets. */
	virtual BOOL ValidateTranslate(int& nOffsetX, int& nOffsetY) const;

	//@cmember
	/* Rotates the component about a point. */
	virtual void Rotate(int nAngle, float fOriginX, float fOriginY,
	                    CSize sizeAspectRatio = odg_sizeDefaultAspectRatio);

	//@cmember
	/* Determines if the component can be scaled to the given ratios. */
	virtual BOOL ValidateRotate(int& nAngle, float& fOriginX, float& fOriginY,
	                            const CSize& sizeAspectRatio = odg_sizeDefaultAspectRatio) const;

	//@cmember
	/* Scales the component in reference to a point. */
	virtual void Scale(float fScaleX, float fScaleY, float fOriginX, float fOriginY);
	//@cmember
	/* Scales the component about its center to the size specified. */
	virtual void Scale(const CSize& szBounds, const OD_CONTROL_POINT nControlPoint = OD_CENTER);
	//@cmember
	/* Determines if the component can be scaled to the given ratios. */
	virtual BOOL ValidateScale(float& fScaleX, float& fScaleY,
	                           float& fOriginX, float& fOriginY) const;

	//@cmember
	/* Moves the component so its top left corner is at the specified point.  */
	virtual void MoveTo(CPoint point);
	//@cmember
	/* Moves and scales the component so that its bounds match 
	   the given rectangle. */
	virtual void MoveTo(const CRect& rcPosition);
	//@cmember
	/* Centers the component on the point. */
	virtual void CenterOnPoint(CPoint point);

	//@cmember
	/* Get a pointer to the transform stack */
	static CODTransformStack* GetTransformStack();
	//@cmember
	/* Push this component's transform onto the transform stack */
	virtual void PushTransform();
	//@cmember
	/* Pop the transform stack. */
	virtual void PopTransform();
	//@cmember
	/* Push the transforms of this component's parents onto the stack. */
	void PushParentTransforms();
	//@cmember
	/* Pop the stack once for each of this component's parents. */
	void PopParentTransforms();
	//@cmember
	/* Concatenate the transforms of this component's parents 
	   into a single transform */
	void ConcatParentTransforms(CODTransform& transformRes) const;
	//@cmember
	/* Concatenate this component's transform with its parents transforms */
	void ConcatAllTransforms(CODTransform& transformRes) const;

	//@cmember
	/* Returns the current position and size of the component as an object. */
	virtual CODComponentPosition* GetPosition();
	//@cmember
	/* Restores the position and size of the component to a previously saved state. */
	virtual BOOL SetPosition(CODComponentPosition* pCompPos);

	//@cmember
	/* Return a list of components to be translated along with this component. */
	virtual int GetTranslateSet(CODComponentSet& setComponents);
	//@cmember
	/* Return a list of components to be rotated along with this component. */
	virtual int GetRotateSet(CODComponentSet& setComponents);
	//@cmember
	/* Return a list of components to be scaled along with this component. */
	virtual int GetScaleSet(CODComponentSet& setComponents);

	/////////////////////////////////////////////////////////////////////////
	//@access Measurement and conversion

	//@cmember
	/* Convert any real-world measurements, such as points, 
	   to logical units using the given device context.*/
	virtual void CalculateLogicalUnits(CDC* pDC);

	/////////////////////////////////////////////////////////////////////////
	//@access Vertex and control point methods

	//@cmember
	/* Gets one of the control points of the component. */
	virtual CPoint GetControlPoint(OD_CONTROL_POINT nControlPoint) const;
	//@cmember
	/* Gets one of the control points of the component. */
	virtual void GetControlPoint(OD_CONTROL_POINT nControlPoint, float& fControlX, float& fControlY) const;

	//@cmember
	/* Gets one of the alignment points of the component. */
	virtual CPoint GetAlignmentPoint(OD_CONTROL_POINT nAlignPoint);
	//@cmember
	/* Gets one of the alignment points of the component. */
	virtual void GetAlignmentPoint(OD_CONTROL_POINT nAlignPoint, float& fAlignX, float& fAlignY) const;

	//@cmember
	/* Gets the center points of the control handles. */
	virtual void GetHandles(CODPointArray* pHandleArray, BOOL bVertexHandles = FALSE);
	//@cmember
	/* Gets the center points of one handle. */
	virtual CPoint GetHandle(int nIndex, BOOL bVertexHandles = FALSE);

	//@cmember
	/* Gets the vertices for the component. */
	virtual void GetVertices(CODPointArray* pVertexArray, BOOL bTracking = FALSE);
	//@cmember
	/* Determines if points can be inserted to the component. */
	virtual BOOL CanInsertVertex();
	//@cmember
	/* Determines if points can be removed from the component. */
	virtual BOOL CanDeleteVertex();

	/////////////////////////////////////////////////////////////////////////
	//@access Drawing

	//@cmember
	/* Draws the component to a device context. */
	virtual void Draw(CDC* pDC);
	//@cmember
	/* Draws tracking outline of the component to a device context. */
	virtual void Track(CDC* pDC);

	//@cmember
	/* Determine if the component is currently being drawn in tracking mode.*/
	BOOL IsTracking() const;
	//@cmember
	/* Enable or disable tracking mode for the component. */
	void SetTracking(const BOOL bTracking);

	//@cmember
	/* Indicates if component is visible or not. */
	BOOL IsVisible() const;
	//@cmember
	/* Sets a flag that indicates if the component is visible or not. */
	void SetVisible(const BOOL bVisible);

	//@cmember
	/* Creates GDI objects and sets up the device context for drawing. */
	virtual void OnPrepareDC(CDC* pDC);
	//@cmember
	/* Does the actual drawing of the component. */
	virtual void OnDraw(CDC* pDC);
	//@cmember
	/* Frees GDI objects and restores the state of the device context. */
	virtual void OnCleanupDC(CDC* pDC);

	/////////////////////////////////////////////////////////////////////////
	//@access Hit Testing

	//@cmember
	/* Does the bounding rectangle of this component contain the specified point? 
	   This version augments the one implemented in MvcVisualComponent by taking into account
	   the fact that the width or height of a component may be zero (i.e. a line). */
	BOOL ContainsPointEx(const CPoint& pt) const;

	//@cmember
	/* Does the bounding rectangle of this component overlap the specified rectangle? 
	   This version augments the one implemented in MvcVisualComponent by taking into account
	   the fact that the width or height of a component may be zero (i.e. a line). */
	BOOL IntersectsEx(const CRect& rc) const;

	//@cmember
	/* Return a list of all child components at the given point */
	int GetComponentsAt(const CPoint& pt, CODComponentSet& setComponents);
	//@cmember
	/* Gets set of components contained within the specified rectangle */
	int GetComponentsWithin(CRect rcHit, CODComponentSet& setComponents);
	//@cmember
	/* Gets set of components whose bounding rectangles intersect
	   the specified rectangle */
	int GetComponentsIntersecting(CRect rcHit, CODComponentSet& setComponents);

	//@cmember
	/* Return a list of all child components at the given point */
	virtual int GetComponentsHit(const CPoint& pt, CODComponentSet& setComponents, int nPadding = 0);

	//@cmember
	/* Return a list of components contained by this component. */
	virtual int GetContainerSet(CODComponentSet& setComponents);

	/////////////////////////////////////////////////////////////////////////
	//@access Region and bounding rectangle methods

	//@cmember
	/* Gets the region of the component. */
	virtual const CODRgn& GetRgn() const;
	//@cmember
	/* Returns a region surrounding the edges of the component. */
	virtual CODRgn GetEdgeRgn();
	//@cmember
	/* Update the region data and bounding rectangle based on current
	   points, transforms, or any other criteria. */
	virtual CODRgn UpdateRgn(const BOOL bNotifyParents = FALSE);
	//@cmember
	/* Calculate the region occupied by the component. */
	virtual void CalculateRgn(CODRgn* pRgn);
	//@cmember
	/* Called by the framework to notify a parent that a child region has changed. */
	virtual void OnChildRgnUpdate(CODComponent* pComp);
	//@cmember
	/* Performs the work of updating the region of the component and its children. */
	virtual const CODRgn& DoRgnUpdate();

	//@cmember
	/* Return a reference to the base region object. */
	virtual const CODRgn& GetBaseRgn() const;

	//@cmember
	/* Determines if the position of the given bounding rectangle is valid. */
	virtual CPoint ValidatePosition(const CRect& rcIn) const;
	//@cmember
	/* Determines if the size of the given bounding rectangle is valid. */
	virtual CSize ValidateSize(const CRect& rcIn) const;

	//@cmember
	/* Gets the previous bounding rectangle of the component. */
	CRect GetOldBounds() const;
	//@cmember
	/* Sets the previous bounding rectangle of the component. */
	void SetOldBounds(const CRect rcBounds);

	//@cmember
	/* Gets the alignment rectangle of the component. */
	CRect GetAlignRect() const;
	//@cmember
	/* Calculates the aligment rectangle of the component. */
	virtual CRect CalculateAlignRect();

	/////////////////////////////////////////////////////////////////////////
	//@access Input focus

	//@cmember
	/* Set input focus to this component. */
	virtual BOOL SetFocus();

	/////////////////////////////////////////////////////////////////////////
	//@access Callbacks

	//@cmember
	/* Called by the framework when the component is added to a parent. */
	virtual void OnAdd(CODComponent* pParent);
	//@cmember
	/* Called by the framework when the component is removed from its parent. */
	virtual void OnRemove(CODComponent* pParent);
	//@cmember
	/* Called by the framework when a child is added to this component. */
	virtual void OnAddChild(CODComponent* pChild);
	//@cmember
	/* Called by the framework when a child is removed from this component. */
	virtual void OnRemoveChild(CODComponent* pChild);
	//@cmember
	/* Called by the framework when the component changes position. */
	virtual void OnMove();
	//@cmember
	/* Called by the framework when the component is double-clicked. */
	virtual BOOL OnDoubleClick();
	//@cmember
	/* Called by the framework when the component is added to a group. */
	virtual void OnGroup(CODComponent* pGroup);
	//@cmember
	/* Called by the framework when the component is removed from a group. */
	virtual void OnUngroup(CODComponent* pGroup);

	/////////////////////////////////////////////////////////////////////////
	//@access Serialization

	//@cmember
	/* Serialize the component. */
	virtual void Serialize(CArchive& ar);

	/////////////////////////////////////////////////////////////////////////
	//@access User data methods

	//@cmember
	/* Returns pointer to user assigned data object. */
	CObject* GetUserData();
	//@cmember
	/* Assigns pointer to user data object. */
	void SetUserData(CObject* pUserData);

// Implementation
public:
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

	/////////////////////////////////////////////////////////////////////////
	//@access Debug drawing methods

#ifdef _DEBUG
	//@cmember
	/* Draw the bounds of the component. */
	virtual void DrawBounds(CDC* pDC);
	//@cmember
	/* Draw the region of the component. */
	virtual void DrawRgn(CDC* pDC);
	//@cmember
	/* Draw the vertices of the component. */
	virtual void DrawVertices(CDC* pDC);
	//@cmember
	/* Draw bounds of component in tracking mode. */
	virtual void TrackBounds(CDC* pDC);
	//@cmember
	/* Draw region points in tracking mode. */
	virtual void TrackRgn(CDC* pDC);
	//@cmember
	/* Draw vertices in tracking mode. */
	virtual void TrackVertices(CDC* pDC);
#endif

	/////////////////////////////////////////////////////////////////////////
	// Internal helper functions subject to change.
private:

	/* Registers the component property meta-data. */
	bool RegisterProperties();

};

///////////////////////////////////////////////////////////////////////////
// CODComponent inline methods

//@mfunc Get the ID of the component.
//@rdesc The unique ID.
inline ODComponentId CODComponent::GetID() const 
{ 
	return m_lID; 
}

//@mfunc Set the ID of this component.
//@rdesc void
//@parm The new ID.
//@comm Do not call this method directly, unless you are certain that the
// ID is unique within the diagram model! This method is typically used by
// classes like CODModel, which implement the <c IODIdGenerator>
// interface. The <mf CODComponent::RegisterID> method uses the IODIdGenerator
// interface to obtain unique IDs. See <c IODIdGenerator> and <c CODModel>
// for more information about generating component IDs.
inline void CODComponent::SetID(const ODComponentId lID) 
{ 
	m_lID = lID;
}

//@mfunc Gets the z-order of this component.
//@rdesc void
inline int CODComponent::GetZOrder() const
{
	return m_nZOrder;
}

//@mfunc Sets the z-order of this component.
//@rdesc void
//@parm The new z-order of this component.
inline void CODComponent::SetZOrder(const int nZOrder)
{
	m_nZOrder = nZOrder;
}

//@mfunc Get the type of the component.
//@rdesc A string describing the type of component.
inline CString CODComponent::GetType() const 
{ 
	CString strType;
	GetValue(OD_PROP_TYPE, strType);
	return strType;
}

//@mfunc Get the name of the component.
//@rdesc The name of the component.
inline CString CODComponent::GetName() const 
{
	CString strName;
	GetValue(OD_PROP_NAME, strName);
	return strName;
}

//@mfunc Gets the previous bounding rectangle of the component.
//@rdesc A CRect representing the previous bounds.
inline CRect CODComponent::GetOldBounds() const 
{ 
	return m_rcOldBounds; 
}

//@mfunc Gets the previous bounding rectangle of the component.
//@rdesc void
//@rdesc A CRect representing the previous bounds.
inline void CODComponent::SetOldBounds(const CRect rcBounds)
{
	m_rcOldBounds = rcBounds;
}

//@mfunc Gets the alignment rectangle of the component.
//@rdesc The alignment rectangle.
inline CRect CODComponent::GetAlignRect() const
{
	return m_rcAlign;
}

//@mfunc Determine if the component is currently being drawn
// in tracking mode.
//@rdesc TRUE if being drawn in tracking mode.
inline BOOL CODComponent::IsTracking() const 
{ 
	return m_bTracking; 
}

//@mfunc Indicates if component is visible or not.
//@rdesc Boolean flag indicating if component is visible.
inline BOOL CODComponent::IsVisible() const
{
	BOOL bVisible;
	GetValue(OD_PROP_VISIBLE, bVisible);
	return bVisible;
}

//@mfunc Sets a flag that indicates if the component is visible or not.
//@rdesc void
//@parm Boolean flag indicating if component is visible.
inline void CODComponent::SetVisible(const BOOL bVisible)
{
	SetValue(OD_PROP_VISIBLE, bVisible);
}

//@mfunc Get a pointer to the user data object.
//@rdesc Pointer to a user defined object.
inline CObject* CODComponent::GetUserData()
{
	return m_pUserData;
}

//@mfunc Set the user object pointer.
//@rdesc void
//@parm Pointer to user defined CObject.
inline void CODComponent::SetUserData(CObject* pUserData)
{
	m_pUserData = pUserData;
}

/////////////////////////////////////////////////////////////////////////////
//@doc CODComponentOrderedSet
//
//@class Set of ordered components. This class maintains a set of components
// in sorted order based on a comparison function. The Add and Append methods
// use the comparison function to insert new components at their correct
// ordered position. The comparison function prototype is <t OD_COMPONENT_COMPARE>.
//
//@base public | CODComponentSet
//
class CODComponentOrderedSet : public CODComponentSet
{
public:
	//@cmember
	/* Constructor. */
	CODComponentOrderedSet(OD_COMPONENT_COMPARE fnCompare);
	//@cmember
	/* Copy constructor. */
	CODComponentOrderedSet(OD_COMPONENT_COMPARE fnCompare, const CODComponentSet& src);
	//@cmember
	/* Add a component to the set. */
	int Add(CODComponent* pComp);
	//@cmember
	/* Append a set of components. */
	int Append(const CODComponentSet& src);

protected:
	//@cmember
	/* Pointer to comparison function. */
	OD_COMPONENT_COMPARE m_fnCompare;
};

//@func Compares the X coordinate of the center points of two components.
//@rdesc 0 for equal, 1 for greater than, -1 for less than.
//@parm Pointer to first component to compare.
//@parm Pointer to second component to compare.
int ODCompareCenterX(CODComponent* pComp1, CODComponent* pComp2);

//@func Compares the Y coordinate of the center points of two components.
//@rdesc 0 for equal, 1 for greater than, -1 for less than.
//@parm Pointer to first component to compare.
//@parm Pointer to second component to compare.
int ODCompareCenterY(CODComponent* pComp1, CODComponent* pComp2);

///////////////////////////////////////////////////////////////////////////

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODCOMPONENT_H__

///////////////////////////////////////////////////////////////////////////
