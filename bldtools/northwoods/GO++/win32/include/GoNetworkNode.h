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

// GoNetworkNode.h: interface for the CGoNetworkNode class.
//
//////////////////////////////////////////////////////////////////////

#ifndef _GONETWORKNODE_H_
#define _GONETWORKNODE_H_

#include "goobject.h"
#include "gonetwork.h"
#include "gonetworklink.h"

class CGoNetwork;
class CGoNetworkLink;

/////////////////////////////////////////////////////////////////////////////
// class CGoNetworkNode
//

//:provides an abstract view of a CGoObject as a node in a network (graph) of nodes and directed links.
//CGoNetworkNode provides an abstract view of a CGoObject as a node in a network (graph)
//of nodes and directed links.  Nodes can also be created which do not correspond
//to any top-level CGoObjects in a CGoDocument.  The CGoNetworkNode class provides
//a framework for manipulating the state of nodes without corrupting the CGoDocument
//objects.
//See also CGoNetwork and CGoNetworkLink.
class CGoNetworkNode : public CObject  
{
	DECLARE_DYNAMIC(CGoNetworkNode)
public:
	CGoNetworkNode();
    //:Constructor
	CGoNetworkNode(CGoNetwork *pGoNetwork, CGoObject *pGoObject = NULL);
    //:Constructor
	//:!param pGoNetwork - the CGoNetwork to which the node will belong
	//:!param pGoObject - the CGoObject to which the node will correspond
	virtual ~CGoNetworkNode();
	//:Destructor

	CGoObject *GetGoObject() const { return m_pGoObject; };
	//Returns the CGoObject to which the node corresponds.

	CObList *GetPredLinksList();
	//Returns the list of predecessor links (i.e., the links are to this node).
	void AddPredLink(CGoNetworkLink *pPredNetworkLink);
	//Adds a CGoNetworkLink to the list predecessors (i.e., the link will be to this node).
	void DelPredLink(CGoNetworkLink *pPredNetworkLink);
	//Deletes a CGoNetworkLink from the list of predecessors (i.e., the link was to this node).

	CObList *GetSuccLinksList();
	//Returns the list of successor links (i.e., the links are from this node).
	void AddSuccLink(CGoNetworkLink *pSuccNetworkLink);
	//Adds a CGoNetworkLink to the list successors (i.e., the link will be from this node).
	void DelSuccLink(CGoNetworkLink *pSuccNetworkLink);
	//Deletes a CGoNetworkLink from the list of successors (i.e., the link was from this node).

	CPoint GetCenter() const { return m_center; };
	//Returns the center point of the node in the document.
	//Note: the corresponding CGoObject is not necessarily centered at this point.  See SetCenter(), CommitPosition().
	void SetCenter(CPoint newCenter) { m_center = newCenter; };
	//Sets the center point of the node in the document.
	//Note: the corresponding CGoObject is not necessarily centered at this point.  See GetCenter(), CommitPosition().

	virtual void CommitPosition();
	//Moves the corresponding CGoObject to the center point of the node in the document.  See GetCenter(), SetCenter().

	void *NodeData;
	//Hook for associating customizable data with the node.
	//Used by auto-layout routines, so modify with care.
	void* NodeUserData;
	//Hook for associating cutomizable data with the node
	//Not used by auto-layout routines.

protected:
	CGoNetwork *m_pGoNetwork;
	//the CGoNetwork to which the node belongs
	CGoObject *m_pGoObject;
	//the CGoObject to which the node corresponds
	CPoint m_center;
	//the center point of the node in the document
	CObList predLinks;
	//the list of predecessor links (i.e., the links are to this node)
	CObList succLinks;
	//the list of successor links (i.e., the links are from this node).
};

#endif // _CGONETWORKNODE_H_
