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

// GoNetworkLink.h: interface for the CGoNetworkLink class.
//
//////////////////////////////////////////////////////////////////////

#ifndef _GONETWORKLINK_H_
#define _GONETWORKLINK_H_

#include "goobject.h"
#include "gonetwork.h"
#include "gonetworknode.h"

class CGoNetwork;
class CGoNetworkNode;

/////////////////////////////////////////////////////////////////////////////
// class CGoNetworkLink
//

//:provides an abstract view of a CGoLink as a link in a network (graph) of nodes and directed links.
//CGoNetworkLink provides an abstract view of a CGoLink as a link in a network (graph)
//of nodes and directed links.  Links can also be created which do not correspond
//to any top-level CGoLink in a CGoDocument.  The CGoNetworkLink class provides
//a framework for manipulating the state of links without corrupting the CGoDocument
//objects.
//See also CGoNetwork and CGoNetworkNode.
class CGoNetworkLink : public CObject  
{
	DECLARE_DYNAMIC(CGoNetworkLink)
public:
	CGoNetworkLink();
    //:Constructor
	CGoNetworkLink(CGoNetwork *pGoNetwork, CGoObject *pGoObject = NULL, CGoNetworkNode *pFromNode = NULL, CGoNetworkNode *pToNode = NULL);
    //:Constructor
	//:!param pGoNetwork - the CGoNetwork to which link node will belong
	//:!param pGoObject - the CGoObject to which the link will correspond (usually a CGoLink)
	//:!param pFromNode - the CGoNetworkNode from which the link will be directed
	//:!param pToNode - the CGoNetworkNode to which the link will be directed
	virtual ~CGoNetworkLink();
	//:Destructor

	CGoObject *GetGoObject() const { return m_pGoObject; }
	//Returns the CGoObject to which the link corresponds.

	CGoNetworkNode *GetFromNode() const { return m_pFromNode; }
	//Returns the CGoNetworkNode from which the link is directed.
	CGoNetworkNode *GetToNode() const { return m_pToNode; }
	//Returns the CGoNetworkNode to which the link is directed.

	void RevLink();
	//Reverses the link; i.e., reverses the from and to nodes.

	virtual void CommitPosition();
	//Commits the position of the link to the corresponding CGoObject.
	//Note: Currently this method does nothing; future developments or sub-classes
	// could expand the functionality of the CGoNetworkLink class to 
	// include more sophisticated link routing which would need to be
	// commited to the top-level CGoObjects.

	void* LinkData;
	//Hook for associating customizable data with the link.
	//Used by auto-layout routines, so modify with care.
	void* LinkUserData;
	//Hook for associating cutomizable data with the link.
	//Not used by auto-layout routines.

protected:
	CGoNetwork *m_pGoNetwork;
	//:!param pGoNetwork - the CGoNetwork to which link node will belong
	CGoObject *m_pGoObject;
	//:!param pGoObject - the CGoObject to which the link will correspond (usually a CGoLink)
	CGoNetworkNode *m_pFromNode;
	//:!param pFromNode - the CGoNetworkNode from which the link will be directed
	CGoNetworkNode *m_pToNode;
	//:!param pToNode - the CGoNetworkNode to which the link will be directed
};

#endif // _GONETWORKLINK_H_
