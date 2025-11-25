/////////////////////////////////////////////////////////////////////////////
//@doc CODBspTree
//@module OdBspTree.h | Interface of the <c CODBspTree> class.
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
// <nl>Created: 05/98
// 
/////////////////////////////////////////////////////////////////////////////

#ifndef __ODBSPTREE_H__
#define __ODBSPTREE_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

/////////////////////////////////////////////////////////////////////////////
// Constant declarations

//@const The minimum width or height for a BSP node.
//@iex const int odg_nMinBspSize = 2;
//@xref <c CODBspTree>, <c CODBspNode>
const int odg_nMinBspSize = 2;

//@const The default percentage for the BSP node dimension threshold.
//@iex const int odg_fDefaultThresholdPct = 10.0f;
//@xref <c CODBspTree>, <c CODBspNode>
const float odg_fDefaultThresholdPct = 10.0f;

/////////////////////////////////////////////////////////////////////////////
// CODBspTree

//@class A binary space partitioning tree that stores the bounding rectangles
// of the components in a model. Only rectangles are used, and the z-order of
// components are not stored to speed up the population and searches on the
// tree. This tree must be updated whenever the bounding box of a component 
// changes.
//@xref <c CODBspNode>, <c CODBspRect>
class CODBspTree
{
//@access Construction
public:
	//@cmember
	/* Constructor. */
	CODBspTree();
	//@cmember
	/* Creates the BSP tree representing a rectangle of space. */
	BOOL Create(CRect rcSpace);
	//@cmember
	/* Creates the BSP tree setting the threshold explicitly. */
	BOOL Create(CRect rcSpace, int nThreshold);
	//@cmember
	/* Creates the BSP tree setting the threshold as a percentage. */
	BOOL Create(CRect rcSpace, float fThresholdPct);

//@access Attributes
protected:
	//@cmember
	/* The minimum dimension threshold of a BSP node in this tree. */
	int m_nThreshold;
	//@cmember
	/* A pointer to the root node of this tree. */
	CODBspNode* m_pRootNode;

public:
	//@cmember
	/* Retrieves the minimum dimension threshold of a BSP node in this tree. */
	int GetThreshold();

//@access Operations
public:
	//@cmember
	/* Stores the position information of a component in the tree. */
	void AddComponent(CODComponent* pComp);
	//@cmember
	/* Stores the position information of a set of components in the tree. */
 	void AddComponents(CODComponentSet* pCompSet);

	//@cmember
	/* Removes the position information of a component from the tree. */
	void RemoveComponent(CODComponent* pComp);
	//@cmember
	/* Removes the position information of a set of components from the tree.  */
	void RemoveComponents(CODComponentSet* pCompSet);


	//@cmember
	/* Retrieves the set of components which contain the point passed in. */
	void GetContaining(CODComponentSet* pCompSet, CPoint point, int nPadding = 0);
	//@cmember
	/* Retrieves the set of components which are within the rectangle passed in. */
	void GetWithin(CODComponentSet* pCompSet, CRect rect);
	//@cmember
	/* Retrieves the set of componetns which intersect with the rectangle passed in. */
	void GetIntersecting(CODComponentSet* pCompSet, CRect rect);

//@access Implementation
public:
	//@cmember
	/* Destructor. */
	virtual ~CODBspTree();

	//@cmember
	/* Transfers the components in a map to a set. */
	void MapToSet(CODComponentMap* pCompMap, CODComponentSet* pCompSet);
	//@cmember
	/* Creates BSP rectangles based on the bounding boxes of components. */
	void GetBspRects(CODComponentSet* pCompSet, CODBspRectArray* pRectArray);
};

/////////////////////////////////////////////////////////////////////////////
// CODBspTree member variable descriptions

//@mdata int | CODBspTree | m_nThreshold | The minimum size threshold of a 
// BSP node in this tree. If the rectangle of space that a node represents 
// is smaller than this threshold in both the x and y directions, the space 
// can no longer be divided. Thus, a node who's rectangle of space is 
// smaller than this threshold becomes a leaf node.
//@xref <mf CODBspTree::GetThreshold>

//@mdata CODBspNode* | CODBspTree | m_pRootNode | A pointer to the root BSP
// node of this tree. The root node represents the entire space of the tree.
//@xref <c CODBspNode>

/////////////////////////////////////////////////////////////////////////////
// CODBspTree inline methods

//@mfunc Retrieves the minimum size threshold of a BSP node in this tree. 
// If the dimensions of the rectangle of space that a node represents falls
// below this value, the space can not be divided any further.
//@xref <md CODBspTree::m_nThreshold>
inline int CODBspTree::GetThreshold()
{
	return m_nThreshold;
}

/////////////////////////////////////////////////////////////////////////////

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODBSPTREE_H__

/////////////////////////////////////////////////////////////////////////////
