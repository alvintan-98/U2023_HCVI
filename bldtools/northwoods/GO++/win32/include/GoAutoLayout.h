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

// GoAutoLayout.h: interface for the CGoAutoLayout class.
//
//////////////////////////////////////////////////////////////////////

#ifndef _GOAUTOLAYOUT_H_
#define _GOAUTOLAYOUT_H_

#include "godoc.h"
#include "goview.h"
#include "GoNetwork.h"

/////////////////////////////////////////////////////////////////////////////
// class CGoAutoLayout
//

//:provides a common super-class for auto-layout algorithms.
//CGoAutoLayout provides a common super-class for auto-layout algorithms.
//The key aspects of an auto-layout algorithm are an input CGoDocument,
//an input CGoView, an input CGoNetwork and a PerformLayout method.
class CGoAutoLayout : public CObject  
{
public:
	CGoAutoLayout();
    //:Constructor
	CGoAutoLayout(CGoDocument *pGoDoc, CGoView *pGoView, CGoNetwork *pGoNetwork);
    //:Constructor
	//:!param pGoDoc - the CGoDocument containing the CGoObjects to layout
	//:!param pGoView - the CGoView to be updated for animation purposes
	//:!param pNetwork - the CGoNetwork representation of the CGoObjects to layout
	virtual ~CGoAutoLayout();
    //:Destructor
	virtual void PerformLayout() = 0;
	//Performs auto-layout.  This pure virtual method must be overridden by 
	// sub-classes to provide an auto-layout algorithm.
	virtual void progressUpdate(double progress) { }
	//:!param progress - a double between 0.0 and 1.0.
	//The virtual function progressUpdate can be called at specific times in the layout
	// routine to indicate progress through the layout.
	//In particular, progressUpdate should be called once at the start of the layout 
	// with a progress of 0.0 and at the end of the layout with a progress of 1.0.
	//Other calls with progress values should be layout routine specific.

protected:
	CGoDocument *m_pGoDoc;
	//the CGoDocument containing the CGoObjects to layout
	CGoView *m_pGoView;
	//the CGoView to be updated for animation purposes
	CGoNetwork *m_pGoNetwork;
	//the CGoNetwork representation of the CGoObjects to layout
};

#endif // _GOAUTOLAYOUT_H_
