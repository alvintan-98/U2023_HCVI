/////////////////////////////////////////////////////////////////////////////
//@doc CODLinkComponent
//@module OdLinkComp.h | Interface of the <c CODLinkComponent> class.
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
#ifndef __ODLINKCOMP_H__
#define __ODLINKCOMP_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

#include <Views\OdGuids.h>

//@const Default spacing between a symbol and an attached link: 4
const int odg_nDefaultLinkSpacing = 4;

class CODSymbolComponent;
class IODLinkShape;

/////////////////////////////////////////////////////////////////////////////
// CODLinkComponent
//
//@class Link components are symbols that have at least two ports, where
// one port is designated as the tail and another port is designated as
// the head. The head and tail ports can be connected to ports on other
// symbols, and the link adjusts itself so that it "docks" with the ports
// it is connected to. The ports on other symbols that are connected to
// the tail and head port of the link are referred to as the source and
// and target ports, respectively. The dependent component connected to
// the tail port is the source component and the dependent component
// connected to the head port is the target component.
//
// The link uses the <c IODLinkShape> interface to dock itself to the
// source and target. The IODLinkShape interface allows the link to
// synchronize the head and tail ports with some arbitrary shape. By
// default, the link shape is a line. The IODLinkShape interface is
// implemented by classes derived from CODComponent, so any type of
// component can represent the link shape as long as it supports this
// interface. The link shape determines how the head and tail ports map
// to actual points.
//
// The function <mf CODLinkComponent::AdjustPoints> adjusts the link
// shape so that it docks with the source and target ports. It calls
// the <mf IODLinkShape::Dock> method and allows the shape to determine
// how to adjust itself to dock with the source and target ports. The
// AdjustPoints method is called from <mf CODLinkComponent::OnConnectionMove>
// if the OD_PROP_FOLLOW_CONNECTION property is set to TRUE. This boolean
// property forces the link to follow or re-dock itself when the
// source or target ports move.
//
// Links implement the <c IODEdge> interface, which provides
// methods to traverse symbols and links as a directed or undirected
// graph. An edge is a graph element that connects two components
// that support the <c IODNode> interface.
//
// The following properties are added to the component by this class:
//
// OD_PROP_LINK_SPACING
//
//@base public | CODSymbolComponent
//@base public | IODVertices
//@base public | IODEdge
//
//@xref <c CODSymbolComponent>, <c IODVertices>, <c IODEdge>, <c IODLinkShape>
//
class CODLinkComponent : public CODSymbolComponent,
                         public IODVertices,
                         public IODEdge
{
	DECLARE_SERIAL(CODLinkComponent)

// Construction/Destruction
public:
	//@cmember
	/* Constructor. */
	CODLinkComponent();
	//@cmember
	/* Destructor. */
	virtual ~CODLinkComponent();

// Attributes
protected:
	//@cmember
	/* Interface to object that implements the link shape. */
	IODLinkShape* m_pILinkShape;

// Operations
public:

	/////////////////////////////////////////////////////////////////////////
	// Create methods

	//@cmember
	/* Creates the link component from an array of points. */
	BOOL Create(CODPointArray* pPointArray,
	            CODPortComponent* pSourcePort = NULL,
	            CODPortComponent* pTargetPort = NULL);

	//@cmember
	/* Creates the link component from an array of points. */
	BOOL Create(LPPOINT lpPoints, int nCount,
	            CODPortComponent* pSourcePort = NULL,
	            CODPortComponent* pTargetPort = NULL);

	//@cmember
	/* Creates the link component with two vertices. */
	BOOL Create(CODPortComponent* pSourcePort = NULL,
	            CODPortComponent* pTargetPort = NULL);

	//@cmember
	/* Create the line using an orthogonal line as the shape. */
	BOOL CreateOrthogonal(CODPortComponent* pSourcePort = NULL,
	                      CODPortComponent* pTargetPort = NULL);

	/////////////////////////////////////////////////////////////////////////
	// Component identification

	//@cmember
	/* Return the component ID of the link. */
	virtual ODComponentId GetID() const;

	/////////////////////////////////////////////////////////////////////////
	// Ports and connections

	//@cmember
	/* Create a connection to the tail port. */
	virtual CODConnection* ConnectTail(CODPortComponent* pTargetPort);
	//@cmember
	/* Create a connection to the head port. */
	virtual CODConnection* ConnectHead(CODPortComponent* pTargetPort);

	//@cmember
	/* Delete the connection to the tail port. */
	virtual void DisconnectTail();
	//@cmember
	/* Delete the connection to the tail port. */
	virtual void DisconnectHead();

	//@cmember
	/* Return connected port on the source component. */
	CODPortComponent* GetSourcePort() const;
	//@cmember
	/* Return connected port on the target component. */
	CODPortComponent* GetTargetPort() const;

	//@cmember
	/* Gets a pointer to the component at the source end of the link. */
	CODComponent* GetSourceComponent() const;
	//@cmember
	/* Gets a pointer to the component at the target end of the link. */
	CODComponent* GetTargetComponent() const;

	//@cmember
	/* Gets a pointer to the component at the source end of the link (obsolete). */
	CODComponent* GetTailComponent() const;
	//@cmember
	/* Gets a pointer to the component at the target end of the link (obsolete). */
	CODComponent* GetHeadComponent() const;

	//@cmember
	/* Gets a pointer to the port at the source end of the link. */
	CODPortComponent* GetTailPort() const;
	//@cmember
	/* Gets a pointer to the port at the target end of the link. */
	CODPortComponent* GetHeadPort() const;

	//@cmember
	/* Determines if the two given ports can be connected. */
	virtual BOOL AcceptConnection(CODPortComponent* pSourcePort, CODPortComponent* pTargetPort);

	//@cmember
	/* Moves a port attached to the symbol. */
	virtual BOOL MovePort(CODPortComponent* pPort, const int nOffsetX, const int nOffsetY);

	//@cmember
	/* Adjust endpoint to follow the given connection. */
	virtual BOOL FollowConnection(CODConnection* pConnection);

	/////////////////////////////////////////////////////////////////////////
	// Link shape interface

	//@cmember
	/* Assign a shape to the link. */
	virtual BOOL AssignShape(IODLinkShape* pILinkShape);
	//@cmember
	/* Return a pointer to the shape interface for this link. */
	IODLinkShape* GetShape() const;
	//@cmember
	/* Updates the position of the tail and head port to match the link shape. */
	virtual void UpdatePorts();
	//@cmember
	/* Adjusts the link shape to dock with the source and target ports. */
	virtual void AdjustPoints();

	/////////////////////////////////////////////////////////////////////////
	// Labels

	//@cmember
	/* Creates a new label and adds it to the symbol. */
	virtual CODLabelComponent* CreateLabel(const LPCTSTR lpszText,
	                                       const OD_CONTROL_POINT ctlPoint,
	                                       CDC* pDC = NULL);

	//@cmember
	/* Creates a new label and adds it to the symbol. */
	virtual CODLabelComponent* CreateLabel(const LPCTSTR lpszText,
	                                       CDC* pDC = NULL);

	//@cmember
	/* Calculates the position of a givel label. */
	virtual CPoint CalcLabelPosition(CODLabelComponent* pLabel);

	/////////////////////////////////////////////////////////////////////////
	// Properties

	//@cmember
	/* Assign default properties. */
	virtual void AssignDefaultProperties(CODPropertySet* pDefaults = NULL);

	/////////////////////////////////////////////////////////////////////////
	// Line/endpoint manipulation

	//@cmember
	/* Get a pointer to the line component. */
	CODLineComponent* GetLine();

	//@cmember
	/* Gets the representation of the source endpoint. */
	CODEndpoint* GetSourceEndpoint();
	//@cmember
	/* Sets the representation of the source endpoint. */
	void SetSourceEndpoint(CODEndpoint* pEndpoint);

	//@cmember
	/* Gets the representation of the target endpoint. */
	CODEndpoint* GetTargetEndpoint();
	//@cmember
	/* Sets the representation of the target endpoint. */
	void SetTargetEndpoint(CODEndpoint* pEndpoint);

	/////////////////////////////////////////////////////////////////////////
	// Vertex management

	//@cmember
	/* Retrieves the number of vertices associated with this component. */
	virtual int GetPointCount() const;
	//@cmember
	/* Retrieves the vertices associated with the component. */
	virtual int GetPoints(LPPOINT lpPoints) const;
	//@cmember
	/* Retrieves the vertices associated with the component. */
	virtual int GetPoints(CODPointArray& ptArray) const;
	//@cmember
	/* Sets the component's vertex positions. */
	virtual void SetPoints(LPPOINT lpPoints, const int nCount);
	//@cmember
	/* Sets the component's vertex positions. */
	virtual void SetPoints(const CODPointArray& ptArray);
	//@cmember
	/* Gets one of the vertices of the component. */
	virtual CPoint GetVertex(const int nIndex) const;
	//@cmember
	/* Sets the value of a vertex. */
	virtual CPoint SetVertex(const int nIndex, const CPoint& ptVertex);
	//@cmember
	/* Adds a vertex to the component. */
	virtual void AddVertex(const CPoint& ptVertex);
	//@cmember
	/* Inserts a vertex into the component. */
	virtual void InsertVertex(const int nIndex, const CPoint& ptVertex);
	//@cmember
	/* Removes a vertex from the component. */
	virtual CPoint DeleteVertex(const int nIndex);
	//@cmember
	/* Moves one of the component's vertices. */
	virtual OD_MOVEVERTEX_RC MoveVertex(int nIndex, int nOffsetX, int nOffsetY);
	//@cmember
	/* Calculates the new position of a vertex given an offset. */
	virtual OD_MOVEVERTEX_RC CalculateMovedVertices(int nIndex, int nOffsetX, int nOffsetY);

	//@cmember
	/* Returns TRUE if a vertex can be added to this link. */
	virtual BOOL CanInsertVertex();
	//@cmember
	/* Returns TRUE if a vertex can be deleted from this link. */
	virtual BOOL CanDeleteVertex();

	/////////////////////////////////////////////////////////////////////////
	// Graph navigation

	//@cmember
	/* Get the nodes adjacent to this edge. */
	virtual int GetNodesAdjacent(IODNode** ppINode1,
	                             IODNode** ppINode2);
	//@cmember
	/* Get the node at the tail of this edge. */
	virtual IODNode* GetTailNode();
	//@cmember
	/* Get the node at the head of this edge. */
	virtual IODNode* GetHeadNode();
	//@cmember
	/* Return a weighted value for the edge. */
	virtual long GetWeight() const;

	/////////////////////////////////////////////////////////////////////////
	// Region and bounding rectangle methods

	//@cmember
	/* Calculates the region of the symbol. */
	virtual const CODRgn& DoRgnUpdate();

	//@cmember
	/* Returns a region surrounding the edges of the link. */
	virtual CODRgn GetEdgeRgn();

	//@cmember
	/* Gets array of handle positions (transformed vertices). */
	virtual void GetHandles(CODPointArray* pHandleArray, BOOL bVertexHandles = FALSE);

	//@cmember
	/* Returns the current position and size of the component as an object. */
	virtual CODComponentPosition* GetPosition();
	//@cmember
	/* Restores the position and size of the component to a previously saved state. */
	virtual BOOL SetPosition(CODComponentPosition* pCompPos);

	/////////////////////////////////////////////////////////////////////////
	// Callbacks

	//@cmember
	/* Called by the framework when the component changes position. */
	virtual void OnMove();
	//@cmember
	/* Called by the framework when a connection is created. */
	virtual void OnConnect(CODConnection* pConnection);
	//@cmember
	/* Called by the framework before a connection is destroyed. */
	virtual void OnDisconnect(CODConnection* pConnection);
	//@cmember
	/* Called by the framework when a connection moves. */
	virtual BOOL OnConnectionMove(CODConnection* pConnection);
	//@cmember
	/* Called by the framework when the dependent on the given connection is removed. */
	virtual BOOL OnRemoveDependent(CODConnection* pConnection);
	//@cmember
	/* Called by the framework when the component is removed from its parent. */
	virtual void OnRemove(CODComponent* pParent);

	/////////////////////////////////////////////////////////////////////////
	// Serialization

	//@cmember
	/* Serializes the link component. */
	virtual void Serialize(CArchive& ar);

	/////////////////////////////////////////////////////////////////////////
	// IODObject interface

	BEGIN_GUID_MAP(CODLinkComponent)
		GUID_ENTRY(IODEdge)
		GUID_ENTRY(IODNode)
		GUID_ENTRY(IODPoints)
		GUID_ENTRY(IODVertices)
		GUID_CHAIN_ENTRY(CODSymbolComponent)
	END_GUID_MAP

	//@cmember
	/* Add a reference to this object. */
	virtual ULONG STDMETHODCALLTYPE AddRef();
	//@cmember
	/* Release a reference to this object. */
	virtual ULONG STDMETHODCALLTYPE Release();

	/////////////////////////////////////////////////////////////////////////
	// Internal helper functions subject to change.
public:
	SFL_PROPERTY_MAP(CODLinkComponent)
private:
	/* Registers property meta-data. */
	bool RegisterProperties();

// Implementation
public:
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif //_DEBUG
};

///////////////////////////////////////////////////////////////////////////
// CODLinkComponent inline methods

//@mfunc Gets a pointer to the port at the target end of the link.
//@rdesc Pointer to the component at the target end of the link.
//@comm Returns a port that belongs to the link that is designated
// as the tail of the link.
inline CODPortComponent* CODLinkComponent::GetTailPort() const
{
	return m_setPorts.GetAt(0);
}

//@mfunc Gets a pointer to the port at the source end of the link.
//@rdesc Pointer to the component at the target end of the link.
//@comm Returns a port that belongs to the link that is designated
// as the head of the link.
inline CODPortComponent* CODLinkComponent::GetHeadPort() const
{
	return m_setPorts.GetAt(1);
}

///////////////////////////////////////////////////////////////////////////
// CODLinkComponent member variable descriptions

//@mdata IODLinkShape* | CODLinkComponent | m_pILinkShape | The link shape
// interface is used to map the head and tail of the link onto the vertices
// of one or more components. The link shape interface is implemented
// by classes derived from CODComponent, and the link shape object is
// usually a child of the link symbol. The default link shape object is
// a line component.

///////////////////////////////////////////////////////////////////////////
// Set definitions

//@type CODLinkSet | An <c MvcSet_T> of <c CODLinkComponent> pointers.
typedef sfl::CCArray_T<CODLinkComponent*,CODLinkComponent*> CODLinkSet;

///////////////////////////////////////////////////////////////////////////

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODLINKCOMP_H__

///////////////////////////////////////////////////////////////////////////
