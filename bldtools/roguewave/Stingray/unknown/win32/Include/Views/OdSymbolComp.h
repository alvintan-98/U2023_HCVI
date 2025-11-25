/////////////////////////////////////////////////////////////////////////////
//@doc CODSymbolComponent
//@module OdSymbolComp.h | Symbol component.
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

#ifndef __ODSYMBOLCOMP_H__
#define __ODSYMBOLCOMP_H__

#ifndef __ODGRAPH_H__
#include "Views\OdGraph.h"
#endif

#ifndef __ODCONNECTIONEVENT_H__
#include "Views\OdConnectionEvent.h"
#endif

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

/////////////////////////////////////////////////////////////////////////////
// CODSymbolComponent
//
//@class Symbol components are composite components that can have
// labels and connections to other symbols.
//
// Symbols are typically composed of more primitive components. They
// can be loaded from files or as application resources.
//
// A symbol can have one or more ports. Each port can have one or more
// connection. The symbol maintains a list of ports and a list of
// connections. Each connection object binds two ports together. Both
// symbols involved in the connection have a pointer to the connection
// object. Ports and symbols on the opposite end of a connection
// from a given symbol are referred to as dependents.
//
// A symbol can have one or more labels. Symbols and labels are sibling
// components and have an owner-slave relationship, rather than a
// parent-child relationship. This is so that the symbols and labels
// can be transformed somewhat independently of each other. Labels are
// always included in their owner's translate set, which means that
// the same translations applied to the symbol are also applied to the
// labels. The bounding region of a symbol includes its labels. When
// the region of a label is changed, its parent is notified through the
// <mf CODSymbolComponent::OnLabelRgnUpdate> method.
//
// Symbols implement the <c IODNode> interface, which provides
// methods to traverse symbols and links as a directed or undirected
// graph. Edges are defined by dependent (i.e. connected) symbols
// that support the <c IODEdge> interface.
//
//@base public | CODComponent
//@base public | IODNode
//@base public | IODConnectionEventListener
//
//@xref <c CODComponent>, <c IODNode>, <c CODPortComponent>, <c CODLabelComponent>,
// <c CODConnection>, <c IODConnectionEventListener>, <t Component Property Identifiers>
//
class CODSymbolComponent : public CODComponent, public IODNode, public IODConnectionEventListener
{
	DECLARE_SERIAL(CODSymbolComponent)

// Construction/Destruction
public:
	//@cmember
	/* Constructor. */
	CODSymbolComponent();
	//@cmember
	/* Copy constructor. */
	CODSymbolComponent(const CODSymbolComponent& src);
	//@cmember
	/* Destructor. */
	virtual ~CODSymbolComponent();

	//@cmember
	/* Creates the symbol component. */
	BOOL Create();
	//@cmember
	/* Creates the symbol component from a file. */
	BOOL Create(LPCTSTR lpszPath);
	//@cmember
	/* Creates the symbol component from a resource. */
	BOOL Create(UINT nID);
	//@cmember
	/* Creates the symbol component from a resource. */
	BOOL Create(UINT nID, HINSTANCE hInst);
	//@cmember
	/* Creates the symbol component from a list of existing components.*/
	BOOL Create(CODComponentSet* pCompSet);

	//@cmember
	/* Assignment operator. */
	CODSymbolComponent& operator=(const CODSymbolComponent& src);

	//@cmember
	/* Create a duplicate copy of this object. */
	virtual CODComponent* Dup() const;

// Attributes
protected:
	//@cmember
	/* The ports that this component contains. */
	CODPortSet m_setPorts;
	//@cmember
	/* All components have a port at their center. */
	CODCirclePort *m_pCenterPort;
	//@cmember
	/* The connections that this component contains. */
	CODConnectionSet m_setConnections;
	//@cmember
	/* The list of labels of the symbol. */
	CODLabelSet m_setLabels;
	//@cmember
	/* Region occupied by symbol excluding its labels. */
	CODRgn m_rgnWithoutLabels;

// Operations
public:

	/////////////////////////////////////////////////////////////////////////
	// Identification

	//@cmember
	/* Return the component ID of the symbol. */
	ODComponentId GetID() const;

	/////////////////////////////////////////////////////////////////////////
	// Port and connection methods

	//@cmember
	/* Adds a port to the symbol. */
	BOOL AddPort(CODPortComponent* pPort);
	//@cmember
	/* Returns the number of ports in the symbol. */
	int GetNumPorts() const;
	//@cmember
	/* Returns a pointer to the port at the given index. */
	CODPortComponent* GetPort(const int nPortIdx) const;
	//@cmember
	/* Removes a port from the symbol. */
	BOOL RemovePort(const int nPortIdx);
	//@cmember
	/* Moves a port attached to the symbol. */
	virtual BOOL MovePort(CODPortComponent* pPort, const int nOffsetX, const int nOffsetY);
	//@cmember
	/* Removes all ports from the symbol. */
	void RemoveAllPorts();
	//@cmember
	/* Returns a pointer to the port at the given point. */
	virtual CODPortComponent* GetPortAt(const CPoint& ptAt, const int nSlop = 0) const;
	//@cmember
	/* Create the center port for the symbol. */
	virtual CODPortComponent* CreateCenterPort();
	//@cmember
	/* Returns a pointer to the built-in port located at the center of the bounding rectangle of the symbol.*/
	CODPortComponent* GetCenterPort() const;
	//@cmember
	/* Enables or disables the center port. */
	void EnableCenterPort(const BOOL bEnable);
	//@cmember
	/* Returns a list of all ports in the symbol. */
	void GetAllPorts(CODPortSet& setPorts);
	//@cmember
	/* Draw all ports in the symbol to the given DC. */
	void DrawPorts(CDC *pDC);
	//@cmember
	/* Set visibility for all ports belonging to the symbol. */
	void SetPortsVisible(const BOOL bVisibleFlag);

	//@cmember
	/* Locates the connection associated with the given ports. */
	CODConnection* GetConnection(CODPortComponent* pSourcePort, CODPortComponent* pTargetPort) const;
	//@cmember
	/* Returns a list of all connections for the symbol. */
	void GetAllConnections(CODConnectionSet& setConnections) const;
	//@cmember
	/* Returns a list of all connections on a given port. */
	void GetConnectionsOnPort(const int nPortIdx, CODConnectionSet& setConnections) const;
	//@cmember
	/* Returns a list of all connections on a given port. */
	void GetConnectionsOnPort(CODPortComponent* pPort, CODConnectionSet& setConnections) const;
	//@cmember
	/* Returns the port which the symbol owns on a given connection. */
	CODPortComponent* GetPortOnConnection(CODConnection* pConnection) const;
	//@cmember
	/* Returns the port at the other end of a given connection. */
	CODPortComponent* GetDependentPortOnConnection(CODConnection* pConnection) const;
	//@cmember
	/* Returns a list of connections from this symbol to another symbol. */
	void GetConnectionsToComponent(CODComponent* pTargetComponent, CODConnectionSet& setConnections) const;
	//@cmember
	/* Determines if this symbol owns the source port of the given connection. */
	BOOL IsConnectionSource(CODConnection* pConnection) const;
	//@cmember
	/* Positions this symbol so that it follows the given connection. */
	virtual BOOL FollowConnection(CODConnection* pConnection);

	//@cmember
	/* Get all components connected to this symbol. */
	virtual void GetAllDependents(CODComponentSet* pDependentSet);
	//@cmember
	/* Gets all connections to this symbols that potentially move when the symbol moves. */
	virtual void GetMovingConnections(CODConnectionSet& setConnections);

	//@cmember
	/* Determines if the two given ports can be connected. */
	virtual BOOL AcceptConnection(CODPortComponent* pSourcePort, CODPortComponent* pTargetPort);
	//@cmember
	/* Create a connection between two ports. */
	virtual CODConnection* Connect(CODPortComponent* pSourcePort, CODPortComponent* pTargetPort);
	//@cmember
	/* Delete a connection between two ports. */
	virtual void Disconnect(CODPortComponent* pSourcePort, CODPortComponent* pTargetPort);
	//@cmember
	/* Delete a given connection. */
	virtual void Disconnect(CODConnection* pConnection);
	//@cmember
	/* Delete all connections to the given symbol. */
	virtual void Disconnect(CODComponent* pTargetComponent);
	//@cmember
	/* Delete all connections to this symbol. */
	void DisconnectAll();
	//@cmember
	/* Delete all connections except ones to the given set of components. */
	int DisconnectAllExcept(CODComponentSet& setComponents);

	//@cmember
	/* Add an existing connection to the symbol. */
	virtual BOOL Attach(CODConnection* pConnection);
	//@cmember
	/* Remove the connection from the symbol. */
	virtual BOOL Detach(CODConnection* pConnection);

	//@cmember
	/* Add the connection to the dependent symbol. */
	virtual BOOL AttachDependent(CODConnection* pConnection);
	//@cmember
	/* Remove the connection from the dependent symbol. */
	virtual BOOL DetachDependent(CODConnection* pConnection);
	//@cmember
	/* Attach all connections belonging to this symbol. */
	void AttachAllDependents();
	//@cmember
	/* Detach all connections belonging to this symbol. */
	void DetachAllDependents();

	//@cmember
	/* Queues a connection event to connections on a given port. */
	BOOL QueueConnectionEvent(CODPortComponent* pPort, const int nNotifyCode, const UINT nPriority);
	//@cmember
	/* Queues a connection event on connections of every port. */
	BOOL QueueConnectionEvent(const int nNotifyCode, const UINT nPriority);
	//@cmember
	/* Dispatches all queued connection events. */
	void DispatchConnectionEvents(CODConnectionMap& mapNotified);
	//@cmember
	/* Removes all queued connection events without dispatching them. */
	void ClearConnectionEvents();

	/////////////////////////////////////////////////////////////////////////
	// Label methods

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
	/* Adds a label to the symbol. */
	BOOL AddLabel(CODLabelComponent* pLabelComp);
	//@cmember
	/* Inserts a label into the symbol. */
	BOOL InsertLabel(CODLabelComponent* pLabelComp, const int nLabelIdx);
	//@cmember
	/* Returns the number of labels in the symbol. */
	int GetNumLabels() const;
	//@cmember
	/* Returns a pointer to the label at the given index. */
	CODLabelComponent* GetLabel(const int nLabelIdx) const;
	//@cmember
	/* Removes a label from the symbol. */
	BOOL RemoveLabel(const int nLabelIdx);
	//@cmember
	/* Removes a label from the symbol. */
	BOOL RemoveLabel(CODLabelComponent* pLabelComp);
	//@cmember
	/* Removes all labels from the symbol. */
	void RemoveAllLabels();
	//@cmember
	/* Calculates the position of a given label. */
	virtual CPoint CalcLabelPosition(CODLabelComponent* pLabel);

	/////////////////////////////////////////////////////////////////////////
	// Transformation and movement methods

	//@cmember
	/* Set the origin of this component relative to the container and in the container's units */
	virtual CPoint SetOrigin(int x, int y);
	//@cmember
	/* Move the origin of this component by specified deltas */
	virtual CPoint MoveOrigin(int xOff,int yOff);
	//@cmember
	/* Offset the origin of this component by specified deltas */
	virtual CPoint OffsetOrigin(int xOff, int yOff);

	//@cmember
	/* Scales the component in reference to a point. */
	virtual void Scale(float fScaleX, float fScaleY, float fOriginX, float fOriginY);
	//@cmember
	/* Return a list of components to be translated along with this component. */
	virtual int GetTranslateSet(CODComponentSet& setComponents);

	/////////////////////////////////////////////////////////////////////////
	// Property methods

	//@cmember
	/* Parent has a chance to initialize properties for new children */
	virtual void InitChildProperties(CODComponent* pChild);

	/////////////////////////////////////////////////////////////////////////
	// Region and bounding rectangle methods

	//@cmember
	/* Returns a region surrounding the edges of the component. */
	virtual CODRgn GetEdgeRgn();
	//@cmember
	/* Update the region data and bounding rectangle based on current points, transforms, or any other criteria.*/
	virtual CODRgn UpdateRgn(const BOOL bNotifyParents = FALSE);
	//@cmember
	/* Calculates the region of the symbol. */
	virtual const CODRgn& DoRgnUpdate();
	//@cmember
	/* Return a reference to the base region object. */
	virtual const CODRgn& GetBaseRgn() const;
	//@cmember
	/* Called by the framework to notify a parent that a label region has changed. */
	virtual void OnLabelRgnUpdate(CODLabelComponent* pLabel);

	/////////////////////////////////////////////////////////////////////////
	// Graph navigation

	//@cmember
	/* Return a pointer to the given edge. */
	virtual IODEdge* GetEdge(const ODComponentId edgeId);
	//@cmember
	/* Return a count of all edges touching the node. */
	virtual int GetNumEdges() const;
	//@cmember
	/* Return a count of edges leaving the node. */
	virtual int GetNumEdgesLeaving() const;
	//@cmember
	/* Return a count of edges entering the node. */
	virtual int GetNumEdgesEntering() const;
	//@cmember
	/* Retrieve all edges touching the node. */
	virtual int GetEdges(IODEdgeCollection* pIEdges);
	//@cmember
	/* Retrieve all edges leaving the node. */
	virtual int GetEdgesLeaving(IODEdgeCollection* pIEdges);
	//@cmember
	/* Retrieve all edges entering the node. */
	virtual int GetEdgesEntering(IODEdgeCollection* pIEdges);
	//@cmember
	/* Retrieve the node adjacent to this node on a given edge. */
	virtual IODNode* GetNodeAdjacent(IODEdge* pIEdge);
	//@cmember
	/* Retrieve all adjacent nodes. */
	virtual int GetNodesAdjacent(IODNodeCollection* pINodes);
	//@cmember
	/* Retrieve nodes adjacent from this node. */
	virtual int GetNodesAdjacentFrom(IODNodeCollection* pINodes);
	//@cmember
	/* Retrieve nodes adjacent to this node. */
	virtual int GetNodesAdjacentTo(IODNodeCollection* pINodes);
	//@cmember
	/* Retrieve all connected nodes. */
	virtual int GetNodesConnected(IODNodeCollection* pINodes);
	//@cmember
	/* Retrieve nodes that are connected from this node. */
	virtual int GetNodesConnectedFrom(IODNodeCollection* pINodes);
	//@cmember
	/* Retrieve nodes that are connected to this node. */
	virtual int GetNodesConnectedTo(IODNodeCollection* pINodes);

	/////////////////////////////////////////////////////////////////////////
	// Callbacks

	//@cmember
	/* Does the actual drawing of the component. */
	virtual void OnDraw(CDC* pDC);
	//@cmember
	/* Called by the framework when the component is added to a parent. */
	virtual void OnAdd(CODComponent* pParent);
	//@cmember
	/* Called by the framework when the component is removed from its parent. */
	virtual void OnRemove(CODComponent* pParent);
	//@cmember
	/* Called by the framework when the component changes position. */
	virtual void OnMove();
	//@cmember
	/* Called by the framework when a connection is created. */
	virtual void OnConnect(CODConnection* pConnection);
	//@cmember
	/* Called by the framework when a given connection is moving. */
	virtual BOOL OnConnectionMove(CODConnection* pConnection);
	//@cmember
	/* Called by the framework before a connection is destroyed. */
	virtual void OnDisconnect(CODConnection* pConnection);
	//@cmember
	/* Called by the framework when the dependent on the given connection is removed. */
	virtual BOOL OnRemoveDependent(CODConnection* pConnection);
	//@cmember
	/* Called by the framework when the component is added to a group. */
	virtual void OnGroup(CODComponent* pGroup);

	/////////////////////////////////////////////////////////////////////////
	// IEventListener interface

	//@cmember
	/* Receive an event and attempt to handle it. */
	virtual bool HandleEvent(sfl::IEvent* pIEvent);

	/////////////////////////////////////////////////////////////////////////
	// Serialization

	//@cmember
	/* Loads the symbol from a file. */
	BOOL LoadFromFile(LPCTSTR lpszPath);
	//@cmember
	/* Loads the symbol from a resource. */
	BOOL LoadFromResource(UINT nID);
	//@cmember
	/* Loads the symbol from a resource. */
	BOOL LoadFromResource(UINT nID, HINSTANCE hInst);
	//@cmember
	/* Serializes the symbol. */
	virtual void Serialize(CArchive& ar);

	/////////////////////////////////////////////////////////////////////////
	// IODObject

	BEGIN_GUID_MAP(CODSymbolComponent)
		GUID_CHAIN_ENTRY(CODComponent)
		GUID_ENTRY(IODConnectionEventListener)
		GUID_ENTRY(IODNode)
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
	SFL_PROPERTY_MAP(CODSymbolComponent)
private:
	/* Registers property meta-data. */
	bool RegisterProperties();

// Implementation
protected:

	//@cmember
	/* Called by the framework to update the properties of the center port.*/
	virtual void UpdateCenterPort();

public:
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif
};

///////////////////////////////////////////////////////////////////////////
// CODSymbolComponent inline methods

//@mfunc Return the component ID of the symbol.
//@rdesc The unique ID.
inline ODComponentId CODSymbolComponent::GetID() const
{
	return CODComponent::GetID();
}

//@mfunc Add a reference to this object.
//@rdesc New reference count value.
inline ULONG CODSymbolComponent::AddRef()
{
	return CODComponent::AddRef();
}

//@mfunc Release a reference to this object.
//@rdesc New reference count value.
inline ULONG CODSymbolComponent::Release()
{
	return CODComponent::Release();
}

//@mfunc Returns the number of labels associated with the component.
//@rdesc The number of labels.
inline int CODSymbolComponent::GetNumLabels() const
{
	return static_cast<int>(m_setLabels.GetSize());
}

//@mfunc Returns the label at the given index.
//@rdesc A pointer to the label component object.
//@parm The index of the label within the component.
inline CODLabelComponent *CODSymbolComponent::GetLabel(const int nLabelIdx) const
{
	return m_setLabels.GetAt(nLabelIdx);
}

//@mfunc Returns the component's center port.
//@rdesc A pointer to the port component object.
inline CODPortComponent* CODSymbolComponent::GetCenterPort() const
{
	return m_pCenterPort;
}

//@mfunc Return a reference to the base region object.
//@rdesc Reference to a region object.
inline const CODRgn& CODSymbolComponent::GetBaseRgn() const
{
	return m_rgnWithoutLabels;
}

//@mfunc Determines if the two given ports can be connected.
//@rdesc TRUE if ports are compatible, otherwise FALSE.
//@parm Source port.
//@parm Target port.
inline BOOL CODSymbolComponent::AcceptConnection(CODPortComponent* pSourcePort, CODPortComponent* pTargetPort)
{
	pSourcePort; // unused
	pTargetPort; // unused
	return TRUE;
}

///////////////////////////////////////////////////////////////////////////

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODSYMBOLCOMP_H__

///////////////////////////////////////////////////////////////////////////
