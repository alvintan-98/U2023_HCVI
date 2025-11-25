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

// GoNetwork.h: interface for the CGoNetwork class.
//
//////////////////////////////////////////////////////////////////////

#ifndef _GONETWORK_H_
#define _GONETWORK_H_

#include "godoc.h"
#include "goselect.h"

#include "gonetworknode.h"
#include "gonetworklink.h"

class CGoNetworkNode;
class CGoNetworkLink;

/////////////////////////////////////////////////////////////////////////////
// class CGoNetwork
//

//:provides an abstract view of a CGoDocument as a network (graph) of nodes and directed links.
//CGoNetwork provides an abstract view of a CGoDocument as a network (graph)
//of nodes and directed links.  These nodes and links correspond to top-level
//CGoObjects in the CGoDocument.  The CGoNetwork class provides a framework for
//manipulating the state of nodes and links without corrupting the CGoDocument objects.
//See also CGoNetworkNode and CGoNetworkLink.
class CGoNetwork : public CObject  
{
public:
	CGoNetwork();
    //:Constructor
	CGoNetwork(CGoDocument *pGoDocument, CGoSelection *pGoSelection = NULL);
    //:Constructor
	//:!param pGoDoc - the CGoDocument containing the CGoObjects to be added to the network
	//:!param pGoSelection - an optional CGoSelection marking the CGoObjects to be added to the network; if pGoSelection is NULL or empty, all CGoObjects will be added to the network
	virtual ~CGoNetwork();
    //:Destructor

	void AddNode(CGoNetworkNode *pNode);
	//Adds a node to the network.
	void DelNode(CGoNetworkNode *pNode);
	//Deletes a node from the network.
	//This function also deletes all links to or from the node.
	CGoNetworkNode *FindNode(CGoObject *pGoObj);
	//Returns the CGoNetworkNode which was constructed with the pGoObj.
	//Returns NULL if no such node exists.


	void AddLink(CGoNetworkLink *pLink);
	//Adds a link to the network.
	//Although this method is provided for completeness, 
	// LinkNodes provides a more efficient manner of linking 
	// nodes already in the network.
	void DelLink(CGoNetworkLink *pLink);
	//Deletes a link from the network.
	//Also removes the link from its to node's predecessor list
	// and from its from node's successor list. 
	CGoNetworkLink *FindLink(CGoObject *pGoObj);
	//Returns the CGoNetworkLink which was constructed with the pGoObj.
	//Returns NULL if no such link exists.
	
	CGoNetworkLink *LinkNodes(CGoNetworkNode *pFromNode, CGoNetworkNode *pToNode, CGoObject *pGoObj = NULL);
	//:!param pGoObj -- the GoObject to which the created link should correspond
	//Links two nodes already in the network and returns the created link.

	void RevLink(CGoNetworkLink *pLink);
	//Reverses the direction of a link in the network.

	void DelSelfLinks();
	//Deletes all links which link a node to itself.

	int GetNodeCount();
	//Returns the number of nodes in the network.
	POSITION GetFirstNodePos();
	//Returns the POSITION pointer for the first node in the network.  Use 
	//in conjunction with GetNextNode to iterate all nodes in the network.
	CGoNetworkNode *GetNextNode(POSITION& pos); 
	//Returns the CGoNetworkNode pointer for the next node in the network.  Use 
	//in conjunction with GetFirstNodePos to iterate all nodes in the network.

	int GetLinkCount();
	//Returns the number of links in the network.
	POSITION GetFirstLinkPos();
	//Returns the POSITION pointer for the first link in the network.  Use 
	//in conjunction with GetNextLink to iterate all links in the network.
	CGoNetworkLink *GetNextLink(POSITION& pos); 
	//Returns the CGoNetworkLink pointer for the next link in the network.  Use 
	//in conjunction with GetFirstLinkPos to iterate all links in the network.

	void CommitNodes();
	//Commits the positions of all nodes in the network to their corresponding
	//CGoObjects.

	void CommitLinks();
	//Commits the positions of all links in the network to their corresponding
	//CGoObjects.

	void CommitNodesAndLinks();
	//Commits the positions of all nodes and links in the network to their corresponding
	//CGoObjects.

protected:
	CObList m_NetworkNodes;
	//the list of nodes in the network
	CObList m_NetworkLinks;
	//the list of links in the network
	CMapPtrToPtr m_MapGoObjToNode;
	//a mapping of top-level CGoObjects to their corresponding nodes
	CMapPtrToPtr m_MapGoObjToLink;
	//a mapping of top-level CGoObjects to their corresponding links
};

#endif // _GONETWORK_H_
