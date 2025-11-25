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

// GoRandomAutoLayout.h: interface for the CGoRandomAutoLayout class.
//
//////////////////////////////////////////////////////////////////////

#ifndef _GORANDOMAUTOLAYOUT_H_
#define _GORANDOMAUTOLAYOUT_H_

#include "GoAutoLayout.h"

/////////////////////////////////////////////////////////////////////////////
// class CGoRandomAutoLayout
//

//:provides a random position auto-layout
//CGoRandomAutoLayout provides an auto-layout algorithm which randomly
// positions nodes in the document.
class CGoRandomAutoLayout : public CGoAutoLayout
{
public:
	CGoRandomAutoLayout();
    //:Constructor
	CGoRandomAutoLayout(CGoDocument *pGoDoc, CGoView *pGoView, CGoNetwork *pNetwork);
    //:Constructor
	//:!param pGoDoc - the CGoDocument containing the CGoObjects to layout
	//:!param pGoView - the CGoView to be updated for animation purposes
	//:!param pNetwork - the CGoNetwork representation of the CGoObjects to layout
	//This constructor sets the minimum and maximum x and y positions using the size
	//of the CGoDocument.
	CGoRandomAutoLayout(CGoDocument *pGoDoc, 
						CGoView *pGoView,
						CGoNetwork *pNetwork,
						long Nminx, long Nmaxx,
                        long Nminy, long Nmaxy);
    //:Constructor
	//:!param pGoDoc - the CGoDocument containing the CGoObjects to layout
	//:!param pGoView - the CGoView to be updated for animation purposes
	//:!param pNetwork - the CGoNetwork representation of the CGoObjects to layout
	//:!param Nminx - the minimum x coordinate at which a node will be positioned
	//:!param Nmaxx - the maximum x coordinate at which a node will be positioned
	//:!param Nminy - the minimum y coordinate at which a node will be positioned
	//:!param Nmaxy - the maximum y coordinate at which a node will be positioned
	virtual ~CGoRandomAutoLayout();
    //:Destructor

	virtual void PerformLayout();
	//Performs random positioning auto-layout.

protected:
	virtual BOOL isFixed(CGoNetworkNode *pNode);
    //The virtual function isFixed returns TRUE if the node should not be moved
	// by the layout algorithm.
    //The default implementation returns FALSE on all inputs.
	//This function can be overridden to "fix" particular nodes.

	long minx;
	//the minimum x coordinate at which a node will be positioned
	long maxx;
	//the maximum x coordinate at which a node will be positioned
	long miny;
	//the minimum y coordinate at which a node will be positioned
	long maxy;
	//the maximum y coordinate at which a node will be positioned
};

#endif // _GORANDOMAUTOLAYOUT_H_
