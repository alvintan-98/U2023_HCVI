/////////////////////////////////////////////////////////////////////////////
// NodeHT.h : Declaration of SECLNHitTester
//
// Stingray Software Extension Classes
// Copyright © 1999, 2002 Rogue Wave Software Inc.  
// All rights reserved.
//
// This source code is only intended as a supplement to
// the Objective Toolkit Class Reference and related
// electronic documentation provided with the library.
// See these sources for detailed information regarding
// the Objective Toolkit product.
//
// Author:       Mark Isham
// Description:  Declaration of SECLNHitTester
//
// $Header: $
// $NoKeywords: $

//
// SECLNHitTester
// Utility class for layout node HitTesting operations
// 

#ifndef __SEC_LN_HITTEST_H__
#define __SEC_LN_HITTEST_H__

// Header Includes
#include <math.h>

//
// SEC Extension DLL
// Initialize declaration context
//
#ifdef _SECDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA    SEC_DATAEXT
#endif //_SECDLL

// Types

// Forward Declarations

// Macros

/////////////////////////////////////////////////////////////////////////////
// SECLNHitTester

class SECLNHitTester {
public:
	SECLNHitTester();
	virtual ~SECLNHitTester();

	static SECLayoutNode* HitTestNodeChildren(SECLayoutNode* pParent,
						const CPoint& ptClientTest,BOOL bRecurse=FALSE);	

	static SECLayoutNode* FindClosestChildNode(SECLayoutNode* pParent,
											const CPoint& ptClientTest,
											CPoint& ptClientChildNodeClosest,
											BOOL& bDirectHit);
	static BOOL IsChildNode(SECLayoutNode* pParent,SECLayoutNode* pChild);
protected:
	static double GetDistanceBetweenPoints(const CPoint& pt1,const CPoint& pt2);
	static CPoint GetClosestRectPoint(const CRect& rect,const CPoint& ptTest);			
};	

/////////////////////////////////////////////////////////////////////////////
// ISECOffNodeHitTest

// Mixin interface to facilitate hit-testing of nodes when mouse point
// is within a certain threshold (but still outside) of a particular node.
// Client returns TRUE if it accepts the point as a hit.

class ISECOffNodeHitTest {
public:
	virtual ~ISECOffNodeHitTest() {}

	virtual BOOL AcceptOffNodeHit(const CPoint& ptNodeTest)=0;
};


/////////////////////////////////////////////////////////////////////////////
// SECLNOffNodeIFaceHitTest_T

// Worker class to recursively parse a tree of nodes (breadth first traversal),
// returning the first node that supports ISECOffNodeHitTest, accepts
// an off-node hit, and supports the templatized interface passed in.

template <class IFACETEST>
class SECLNOffNodeIFaceHitTest_T 
{
	//---------------------------------------------------------------------//
	// 						   Public Interface							   //
	//---------------------------------------------------------------------//
public:
	// Initialization/Destruction
	SECLNOffNodeIFaceHitTest_T() {}
	virtual ~SECLNOffNodeIFaceHitTest_T() {}

	virtual IFACETEST* GetOffNodeHit(SECLayoutNode* pNodeTest,const CPoint& ptNodeTest);

protected:
	virtual IFACETEST* GetOffNodeHitRecurse(SECLayoutNode* pNodeTest,const CPoint& ptNodeTest);
	virtual IFACETEST* TestOffNodeHit(SECLayoutNode* pNodeTest,const CPoint& ptNodeTest);
};

/////////////////////////////////////////////////////////////////////////////

//
// SEC Extension DLL
// Reset declaration context
//

#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR


#endif //__SEC_LN_HITTEST_H__
