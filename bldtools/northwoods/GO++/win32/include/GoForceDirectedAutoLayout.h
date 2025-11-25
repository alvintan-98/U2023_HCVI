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

// GoForceDirectedAutoLayout.h: interface for the CGoForceDirectedAutoLayout class.
//
//////////////////////////////////////////////////////////////////////

#ifndef _GOFORCEDIRECTEDAUTOLAYOUT_H_
#define _GOFORCEDIRECTEDAUTOLAYOUT_H_

#include "GoAutoLayout.h"

/////////////////////////////////////////////////////////////////////////////
// class CGoForceDirectedAutoLayout
//

//:provides a force-directed auto-layout algorithm
//CGoForceDirectedAutoLayout provides an auto-layout algorithm for
//graphs which utilizes a force-directed method.  The graph is viewed as
//a system of bodies with forces acting between the bodies.  The algorithm
//seeks a configuration of the bodies with locally minimal energy, i.e.,
//a position such that the sum of the forces on each body is zero.
class CGoForceDirectedAutoLayout : public CGoAutoLayout
{
public:
	CGoForceDirectedAutoLayout();
    //:Constructor
	CGoForceDirectedAutoLayout(CGoDocument *pGoDoc, CGoView *pGoView, CGoNetwork *pNetwork,
							   int Nmax_iterations = 1000);
    //:Constructor
	//:!param pGoDoc - the CGoDocument containing the CGoObjects to layout
	//:!param pGoView - the CGoView to be updated for animation purposes
	//:!param pNetwork - the CGoNetwork representation of the CGoObjects to layout
	//:!param Nmax_iterations - the maximum number of iterations to use in looking for a local equilibrium
	virtual ~CGoForceDirectedAutoLayout();
    //:Destructor

	virtual void PerformLayout();
	//Performs force-directed auto-layout.  This method can be overridden 
	//to customize the layout algorithm, but care should be taken to ensure that 
	//each node and link in the input network are properly initialized and 
	//terminated.

protected:
	virtual double nodeDistance(CGoNetworkNode *pNodeA, CGoNetworkNode *pNodeB);
	//The virtual function nodeDistance returns the distance between two nodes.
	//The default implementation considers the shortest distance between the two nodes.
	// If the nodes correspond to top-level GO++ objects, the width and height of the
	// CGoObject is factored into the distance between the nodes.  If the nodes do not
	// correspond to top-level GO++ objects, then the nodes implicitly have a width and
	// height of zero, and the distance is calculated.
	virtual double springStiffness(CGoNetworkLink *pLink);
    //The virtual function springStiffness returns the stiffness of the spring
	// representing the CGoNetworkLink pLink.  The to and from nodes of pLink
	// are acted upon by a force of magnitude
	//  springStiffness(pLink) * (distance(pLink->from, pLink->to) - springLength(pLink)).
    //The default implementation gives all links a stiffness of 0.01.
	//This function can be overridden to provide "fine-tuning" of the layout.
	virtual double springLength(CGoNetworkLink *pLink);
    //The virtual function springLength returns the length of the spring
	// representing the CGoNetworkLink pLink.  The to and from nodes of a link L
	// are acted upon by a force of magnitude
	//  springStiffness(L) * (distance(L->from, L->to) - springLength(L)).
    //The default implementation gives all links a length of 200.0.
	//This function can be overridden to provide "fine-tuning" of the layout.

	virtual double electricalCharge(CGoNetworkNode *pNode);
    //The virtual function electricCharge returns the charge of the point
	// representing the CGoNetworkNode pNode.  A node U and a node V
	// are acted upon by a force of magnitude
	//  (electricalCharge(U) * electricalCharge(V)) / (distance(U,V) * distance(U,V)).
	//A node U is acted upon by forces in the X and Y directions of magnitude
	//  electricalFieldX(U->position) * electricalCharge(U) and
	//  electricalFieldY(U->position) * electricalCharge(U).
    //The default implementation gives all nodes a charge of 300.0.
	//This function can be overridden to provide "fine-tuning" of the layout.
	virtual double electricalFieldX(CPoint xy);
    //The virtual function electricalFieldX returns the electrical field
	// in the X direction acting on a node at the logical point CPoint xy.  A node U
	// is acted upon by a force in the X direction of magnitude
	//  electricalFieldX(U->position) * electricalCharge(U).
    //The default implementation gives all points an electrical field of 0.0 in the X direction.
	//This function can be overridden to provide "fine-tuning" of the layout.
	virtual double electricalFieldY(CPoint xy);
    //The virtual function electricalFieldY returns the electrical field
	// in the Y direction acting on a node at the logical point CPoint xy.  A node U
	// is acted upon by a force in the Y direction of magnitude
	//  electricalFieldY(U->position) * electricalMass(U).
    //The default implementation gives all points an electrical field of 0.0 in the Y direction.
	//This function can be overridden to provide "fine-tuning" of the layout.

	virtual double gravitationalMass(CGoNetworkNode *pNode);
    //The virtual function gravitationalMass returns the mass of the point
	// representing the CGoNetworkNode pNode.  A node U 
	// is acted upon by forces in the X and Y directions of magnitude
	//  gravitationalFieldX(U->position) * gravitationalMass(U) and
	//  gravitationalFieldY(U->position) * gravitationalMass(U).
    //The default implementation gives all nodes a mass of 0.0.
	//This function can be overridden to provide "fine-tuning" of the layout.
	virtual double gravitationalFieldX(CPoint xy);
    //The virtual function gravitationalFieldX returns the graviational field
	// in the X direction acting on a node at the logical point CPoint xy.  A node U
	// is acted upon by a force in the X direction of magnitude
	//  gravitationalFieldX(U->position) * gravitationalMass(U).
    //The default implementation gives all points a gravitaional field of 0.0 in the X direction.
	//This function can be overridden to provide "fine-tuning" of the layout.
	virtual double gravitationalFieldY(CPoint xy);
    //The virtual function gravitationalFieldY returns the graviational field
	// in the Y direction acting on a node at the logical point CPoint xy.  A node U
	// is acted upon by a force in the Y direction of magnitude
	//  gravitationalFieldY(U->position) * gravitationalMass(U).
    //The default implementation gives all points a gravitaional field of 0.0 in the Y direction.
	//This function can be overridden to provide "fine-tuning" of the layout.

	virtual BOOL isFixed(CGoNetworkNode *pGoNode);
    //The virtual function isFixed returns TRUE if the node should not be moved
	// by the layout algorithm.
    //The default implementation returns FALSE on nodes.
	//This function can be overridden to provide "fine-tuning" of the layout.

	virtual BOOL UpdatePositions();
	//Peforms one step of the iteration.  Returns true if additional iterations
	// are needed to find a solution.
	//This method can be overridden to customize the layout algorithm.
	virtual void LayoutNodesAndLinks(BOOL final);
	//:!param final - TRUE if this is the final call to LayoutNodesAndLinks
	//Updates the physical location of "real" nodes and links to reflect
	// the layout.
	//This method can be overridden to customize the layout algorithm.
	//One reason to override this method would be to accomodate an animated
	// layout algorithm.  The LayoutNodesAndLinks method is called once each
	// iteration and one final time.  At a minimum, sub-classes that override
	// this method should perform m_pGoNetwork->CommitNodesAndLinks() on the final
	// call to LayoutNodesAndLinks.

	int max_iterations;
	//the maximum number of iterations to use in looking for a layout
	int iterations;
	//the number of iterations used in looking for a layout
};

/////////////////////////////////////////////////////////////////////////////
// struct CGoForceDirectedAutoLayoutNodeData
//
struct CGoForceDirectedAutoLayoutNodeData
{
	long changeX, changeY;
	double forceY;
	double forceX;
	double charge;
	double mass;
};
//Force-directed auto-layout specific data associated with each node in the network.
//:!param changeX - total change in the X coordinate of the node over 10 iterations
//:!param changeY - total change in the Y coordinate of the node over 10 iterations
//:!param forceX - cumulative force on the node in the X-direction
//:!param forceY - cumulative force on the node in the Y-direction
//:!param charge - charge of the node; see electricalCharge method
//:!param mass - mass of the node; see gravitationalMass method

/////////////////////////////////////////////////////////////////////////////
// struct CGoForceDirectedAutoLayoutLinkData
//
struct CGoForceDirectedAutoLayoutLinkData 
{
	double stiffness;
	double length;
};
//Force-directed auto-layout specific data associated with each node in the network.
//:!param stiffness - stiffness of the link; see springStiffness method
//:!param length - length of the link; see springLength method

#endif // _GOFORCEDIRECTEDAUTOLAYOUT_H_
