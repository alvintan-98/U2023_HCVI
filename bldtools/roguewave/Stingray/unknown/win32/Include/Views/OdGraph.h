/////////////////////////////////////////////////////////////////////////////
//@doc CODGraph
//@module OdGraph.h | Interfaces and routines for traversing diagrams
// as directed or undirected graphs.
// 
// Objective Views<tm>
// <nl>Copyright (C) 1999, 2002 Rogue Wave Software Inc.               
// 
// This source code is only intended as a supplement to the Objective 
// Views User's Guide and related electronic documentation provided with 
// the library. See these sources for detailed information regarding the 
// Objective Views product.
// 
// Author: Jeff Boenig
// <nl>Created: 6/98
// 
/////////////////////////////////////////////////////////////////////////////

#ifndef __ODGRAPH_H__
#define __ODGRAPH_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

// forward references
class IODNode;
class IODNodeCollection;
class IODEdge;
class IODEdgeCollection;

/////////////////////////////////////////////////////////////////////////////
// IODGraph
//
//@class This interface provides access to nodes and edges in
// a graph. The nodes and edges in a graph are uniquely identified
// by a component identifier. This is also true of the graph
// itself.
//
// This interface is associated with the GUID identifier IID_IODGraph.
//
//@base public | IODObject
//
class IODGraph : public IODObject
{
public:
	//@cmember
	/* Return the component ID of the graph. */
	virtual ODComponentId GetID() const = 0;
	//@cmember
	/* Get an interface pointer to the given node. */
	virtual IODNode* GetNode(const ODComponentId nodeId) = 0;
	//@cmember
	/* Get an interface pointer to the given edge. */
	virtual IODEdge* GetEdge(const ODComponentId edgeId) = 0;
};

/////////////////////////////////////////////////////////////////////////////
// IODNode
//
//@class This interface provides navigation of edges to and from
// a graph node. It contains methods for retrieving all edges,
// edges leading to the node, and edges leading away from the
// node. The <c IODEdgeCollection> interface is used to add the
// edges retrieved to a collection object.
//
// This interface is associated with the GUID identifier IID_IODNode.
//
//@base public | IODObject
//
class IODNode : public IODObject
{
public:
	//@cmember
	/* Return the component ID of the node. */
	virtual ODComponentId GetID() const = 0;

	//@cmember
	/* Return a pointer to the given edge. */
	virtual IODEdge* GetEdge(const ODComponentId edgeId) = 0;

	//@cmember
	/* Return a count of all edges touching the node. */
	virtual int GetNumEdges() const = 0;
	//@cmember
	/* Return a count of edges leaving the node. */
	virtual int GetNumEdgesLeaving() const = 0;
	//@cmember
	/* Return a count of edges entering the node. */
	virtual int GetNumEdgesEntering() const = 0;

	//@cmember
	/* Retrieve all edges touching the node. */
	virtual int GetEdges(IODEdgeCollection* pIEdges) = 0;
	//@cmember
	/* Retrieve all edges leaving the node. */
	virtual int GetEdgesLeaving(IODEdgeCollection* pIEdges) = 0;
	//@cmember
	/* Retrieve all edges entering the node. */
	virtual int GetEdgesEntering(IODEdgeCollection* pIEdges) = 0;

	//@cmember
	/* Retrieve the node adjacent to this node on a given edge. */
	virtual IODNode* GetNodeAdjacent(IODEdge* pIEdge) = 0;

	//@cmember
	/* Retrieve all adjacent nodes. */
	virtual int GetNodesAdjacent(IODNodeCollection* pINodes) = 0;
	//@cmember
	/* Retrieve nodes adjacent from this node. */
	virtual int GetNodesAdjacentFrom(IODNodeCollection* pINodes) = 0;
	//@cmember
	/* Retrieve nodes adjacent to this node. */
	virtual int GetNodesAdjacentTo(IODNodeCollection* pINodes) = 0;

	//@cmember
	/* Retrieve all connected nodes. */
	virtual int GetNodesConnected(IODNodeCollection* pINodes) = 0;
	//@cmember
	/* Retrieve nodes that are connected from this node. */
	virtual int GetNodesConnectedFrom(IODNodeCollection* pINodes) = 0;
	//@cmember
	/* Retrieve nodes that are connected to this node. */
	virtual int GetNodesConnectedTo(IODNodeCollection* pINodes) = 0;
};

//@type CODNodePtr | A smart pointer to an IODNode interface.
typedef SmartPtr<IODNode> CODNodePtr;

/////////////////////////////////////////////////////////////////////////////
// IODNodeCollection
//
//@class This interface provides access to a collection of <c IODNode>
// interface pointers. This interface is mixed in with concrete collection
// classes. The purpose of this interface is to provide a minimal,
// well-known interface for accessing collections of IODNode interface
// pointers from the graph navigation routines without them having to
// know about a specific collection implementation.
//
class IODNodeCollection
{
public:
	//@cmember
	/* Add a node to the collection. */
	virtual void AddNode(IODNode* pINode) = 0;
	//@cmember
	/* Determine if this collection contains the given node. */
	virtual BOOL ContainsNode(IODNode* pINode) const = 0;
};

/////////////////////////////////////////////////////////////////////////////
// CODNodeArray
//
//@class This class is an array of node pointers that implements the
// <c IODNodeCollection> interface. The array contains smart pointers
// to <c IODNode> interface pointers. Using smart pointers makes
// reference counting on the interface pointers automatic.
//
//@base public | CCArray_T
//@base public | IODNodeCollection
//
class CODNodeArray : public sfl::CCArray_T<CODNodePtr,CODNodePtr>,
                     public IODNodeCollection
{
public:
	//@cmember
	/* Add a node to the collection. */
	virtual void AddNode(IODNode* pINode);
	//@cmember
	/* Determine if this collection contains the given node. */
	virtual BOOL ContainsNode(IODNode* pINode) const;
};

//@mfunc Add a node to the collection.
//@rdesc void
//@parm Pointer to node interface to add to the collection.
//@comm The interface pointer is AddRef'd and added to the
// array.
inline void CODNodeArray::AddNode(IODNode* pINode)
{
	Add(CODNodePtr(pINode));
}

//@mfunc Determine if this collection contains the given node.
//@rdesc TRUE if collection contains the node, otherwise FALSE.
//@parm Pointer to node.
inline BOOL CODNodeArray::ContainsNode(IODNode* pINode) const
{
	return (FindIndex(pINode) != -1);
}

/////////////////////////////////////////////////////////////////////////////
// CODNodeMap
//
//@class This class is a map of node identifiers and pointers that
// implements the <c IODNodeCollection> interface. The key for each
// entry in the map is <t OdComponentId>. The value for each entry
// is a smart pointer to <c IODNode>.
//
//@base public | CMap
//@base public | IODNodeCollection
//
class CODNodeMap : public CMap<ODComponentId, ODComponentId, CODNodePtr,CODNodePtr>,
                   public IODNodeCollection
{
public:
	//@cmember
	/* Add a node to the collection. */
	virtual void AddNode(IODNode* pINode);
	//@cmember
	/* Determine if this collection contains the given node. */
	virtual BOOL ContainsNode(IODNode* pINode) const;
};

//@mfunc Add a node to the collection.
//@rdesc void
//@parm Pointer to node interface to add to the collection.
//@comm The interface pointer is AddRef'd and added to the
// array.
inline void CODNodeMap::AddNode(IODNode* pINode)
{
	SetAt(pINode->GetID(), CODNodePtr(pINode));
}

//@mfunc Determine if this collection contains the given node.
//@rdesc TRUE if collection contains the node, otherwise FALSE.
//@parm Pointer to node.
inline BOOL CODNodeMap::ContainsNode(IODNode* pINode) const
{
	CODNodePtr nodePtr;
	return Lookup(pINode->GetID(), nodePtr);
}

/////////////////////////////////////////////////////////////////////////////
// IODEdge
//
//@class This interface provides access to an edge in a graph.
// It contains methods for retrieving the nodes it is incident
// to.
//
// This interface is associated with the GUID identifier IID_IODEdge.
//
//@base public | IODObject
//
class IODEdge : public IODObject
{
public:
	//@cmember
	/* Return the component ID of the edge. */
	virtual ODComponentId GetID() const = 0;
	//@cmember
	/* Get the nodes adjacent to this edge. */
	virtual int GetNodesAdjacent(IODNode** ppINode1,
	                             IODNode** ppINode2) = 0;
	//@cmember
	/* Get the node at the tail of this edge. */
	virtual IODNode* GetTailNode() = 0;
	//@cmember
	/* Get the node at the head of this edge. */
	virtual IODNode* GetHeadNode() = 0;
	//@cmember
	/* Return a weighted value for the edge. */
	virtual long GetWeight() const = 0;
};

//@type CODEdgePtr | A smart pointer to an IODEdge interface.
typedef SmartPtr<IODEdge> CODEdgePtr;

/////////////////////////////////////////////////////////////////////////////
// IODEdgeCollection
//
//@class This interface provides access to a collection of <c IODEdge>
// interface pointers. This interface is mixed in with concrete collection
// classes. The purpose of this interface is to provide a minimal,
// well-known interface for accessing collections of IODEdge interface
// pointers from the graph navigation routines without them having to
// know about a specific collection implementation.
//
class IODEdgeCollection
{
public:
	//@cmember
	/* Add an edge to the collection. */
	virtual void AddEdge(IODEdge* pIEdge) = 0;
	//@cmember
	/* Determine if this collection contains the given edge. */
	virtual BOOL ContainsEdge(IODEdge* pIEdge) const = 0;
};

/////////////////////////////////////////////////////////////////////////////
// CODEdgeArray
//
//@class This class is an array of edge pointers that implements the
// <c IODEdgeCollection> interface. The array contains smart pointers
// to <c IODEdge> interface pointers. Using smart pointers makes
// reference counting on the interface pointers automatic.
//
//@base public | CCArray_T
//@base public | IODEdgeCollection
//
class CODEdgeArray : public sfl::CCArray_T<CODEdgePtr,CODEdgePtr>,
                     public IODEdgeCollection
{
public:
	//@cmember
	/* Add an edge to the collection. */
	virtual void AddEdge(IODEdge* pIEdge);
	//@cmember
	/* Determine if this collection contains the given edge. */
	virtual BOOL ContainsEdge(IODEdge* pIEdge) const;
};

//@mfunc Add an edge to the collection.
//@rdesc void
//@parm Pointer to edge interface to add to the collection.
//@comm The interface pointer is AddRef'd and added to the
// array.
inline void CODEdgeArray::AddEdge(IODEdge* pIEdge)
{
	Add(CODEdgePtr(pIEdge));
}

//@mfunc Determine if this collection contains the given edge.
//@rdesc TRUE if collection contains the edge, otherwise FALSE.
//@parm Pointer to edge.
inline BOOL CODEdgeArray::ContainsEdge(IODEdge* pIEdge) const
{
	return (FindIndex(pIEdge) != -1);
}

/////////////////////////////////////////////////////////////////////////////
// CODEdgeMap
//
//@class This class is a map of edge identifiers and pointers that
// implements the <c IODEdgeCollection> interface. The key for each
// entry in the map is <t OdComponentId>. The value for each entry
// is a smart pointer to <c IODEdge>.
//
//@base public | CMap
//@base public | IODEdgeCollection
//
class CODEdgeMap : public CMap<ODComponentId, ODComponentId, CODEdgePtr,CODEdgePtr>,
                   public IODEdgeCollection
{
public:
	//@cmember
	/* Add an edge to the collection. */
	virtual void AddEdge(IODEdge* pIEdge);
	//@cmember
	/* Determine if this collection contains the given edge. */
	virtual BOOL ContainsEdge(IODEdge* pIEdge) const;
};

//@mfunc Add an edge to the collection.
//@rdesc void
//@parm Pointer to edge interface to add to the collection.
//@comm The interface pointer is AddRef'd and added to the
// array.
inline void CODEdgeMap::AddEdge(IODEdge* pIEdge)
{
	SetAt(pIEdge->GetID(), CODEdgePtr(pIEdge));
}

//@mfunc Determine if this collection contains the given edge.
//@rdesc TRUE if collection contains the edge, otherwise FALSE.
//@parm Pointer to edge.
inline BOOL CODEdgeMap::ContainsEdge(IODEdge* pIEdge) const
{
	CODEdgePtr edgePtr;
	return Lookup(pIEdge->GetID(), edgePtr);
}

/////////////////////////////////////////////////////////////////////////////

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODGRAPH_H__

/////////////////////////////////////////////////////////////////////////////
