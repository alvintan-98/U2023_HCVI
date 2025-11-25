/////////////////////////////////////////////////////////////////////////////
//@doc CODBspNode
//@module OdBspNode.h | Interface of the <c CODBspNode> class.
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

#ifndef __ODBSPNODE_H__
#define __ODBSPNODE_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

/////////////////////////////////////////////////////////////////////////////

//@enum OD_BSP_TYPE | Classifications for binary space partitioning trees.
// These values determine how an element (such as a rectangle or point) is
// situated with respect to a tree node's partition.
//@xref <c CODBspTree>, <c CODBspNode>
enum OD_BSP_TYPE
{
	OD_BSP_COINCIDENT,	//@emem Element falls directly on the node's partition.
	OD_BSP_IN_BACK_OF,	//@emem Element falls behind the node's partition.
	OD_BSP_IN_FRONT_OF,	//@emem Element falls in front of the node's partition.
	OD_BSP_SPANNING		//@emem Element falls on both sides of the node's parititon.
};

/////////////////////////////////////////////////////////////////////////////
// CODBspNode

//@class This is a single node of the binary space partitioning tree. A BSP
// node represents a rectangle in space which can be further divided up into 
// two smaller rectangles. This partition of space always happens on the 
// horizontal or vertical center of the node's rectangle. The two smaller 
// rectangles are then represented by BSP node themselves, which are children
// of the current node.
//
// Each node can can have an array of rectangles which are within its section 
// of space. Typically, only the leaf nodes will have anything in their arrays.
//
//@xref <c CODBspTree>, <c CODBspRect>
class CODBspNode
{
//@access Construction
public:
	//@cmember
	/* Constructor. */
	CODBspNode(CRect rcSpace);

//@access Attributes
protected:
	//@cmember
	/* The rectangle of space that this node represents. */
	CRect m_rcSpace;
	//@cmember
	/* An array of rectangles that are in this section of space. */
	CODBspRectArray m_arBspRects;

	//@cmember
	/* BSP node containing rectangles in back of the partition. */
	CODBspNode* m_pBackNode;
	//@cmember
	/* BSP node containing rectangles in front of the partition. */
	CODBspNode* m_pFrontNode;

public:
	//@cmember
	/* Returns TRUE if the partition of this node is vertical. */
	BOOL IsPartitionVertical();
	//@cmember
	/* Returns TRUE if this is a leaf node of the BSP tree. */
	BOOL IsLeaf() const;
	//@cmember
	/* Returns TRUE if this node is empty and can be removed. */
	BOOL IsEmpty() const;
	//@cmember
	/* Gets the point where this node can be partitioned. */
	CPoint GetPartitionPoint() const;

//@access Operations
public:
	//@cmember
	/* Adds an array of rectangles to this section of the tree. */
	void AddRects(CODBspRectArray* pRectArray, int nThreshold);
	//@cmember
	/* Removes a list of rectangles from this section of the tree. */
	BOOL RemoveRects(CODBspRectArray* pRectArray);

	//@cmember
	/* Retrieves all of the components in this section of the tree 
	   that contain the point passed in.*/
	void GetContaining(CODComponentMap* pCompMap, CPoint point);
	//@cmember
	/* Retrieves all of the components in this section of the tree 
	   that are within the rectangle passed in.*/
	void GetWithin(CODComponentMap* pCompMap, CRect rect);
	//@cmember
	/* Retrieves all of the components in this section of the tree 
	   that intersect the rectangle passed in.*/
	void GetIntersecting(CODComponentMap* pCompMap, CRect rect);

//@access Implementation
public:
	//@cmember
	/* Destructor. */
	virtual ~CODBspNode();

protected:
	//@cmember
	/* Determines where a rectangle is with respect to the partition. */
	OD_BSP_TYPE ClassifyRect(CRect rect);
	//@cmember
	/* Determines where a point is with respect to the partition. */
	OD_BSP_TYPE ClassifyPoint(CPoint point);

	//@cmember
	/* Divides a rectangle into two pieces using the partition. */
	void SplitRect(CRect* pOriginalRect, CRect* pBackRect, CRect* pFrontRect);
	//@cmember
	/* Divides a rectangle into two pieces using the partition. 
	   This method also maintains the component associations of the rectangles. */
	void SplitBspRect(CODBspRect* pOriginalRect, CODBspRect* pBackRect, CODBspRect* pFrontRect);
};

/////////////////////////////////////////////////////////////////////////////
// CODBspNode member variable descriptions

//@mdata CRect | CODBspNode | m_rcSpace | The rectangle of space that this 
// node represents. If the node has children, this rectangle will be 
// partitioned either horizontally or vertically through the center and half 
// associated with each child.

//@mdata CODBspRectArray | CODBspNode | m_arBspRects | An array of rectangles 
// that are in this section of space. This will typically be empty except for
// leaf nodes. The only way a non-leaf node will have rectangles in this 
// array is if the rectangles lie exactly on the partition.
//@xref <c CODBspRect>, <t CODBspRectArray>

//@mdata CODBspNode* | CODBspNode | m_pBackNode | A pointer to the child node
// which represents the space in back of this node's partition. The "back" of
// a partition is the side with lower values. For instance, if the partition
// is vertical, the back would be the half with lower x values (the left side).
//@xref <md CODBspNode::m_pFrontNode>

//@mdata CODBspNode* | CODBspNode | m_pFrontNode | A pointer to the child 
// node which represents the space in back of this node's partition. The 
// "front" of a partition is the side with higher values. For instance, if 
// the partition is vertical, the front would be the half with higher y 
// values (the right side).
//@xref <md CODBspNode::m_pBackNode>

/////////////////////////////////////////////////////////////////////////////
// CODBspNode inline methods

//@mfunc Determines if the partition of the node is horizontal or vertical.
//@rdesc TRUE if the partition is vertical, FALSE if it is horizontal.
inline BOOL CODBspNode::IsPartitionVertical()
{
	return (m_rcSpace.Width() >= m_rcSpace.Height());
}

//@mfunc Determines if this node is a leaf node (i.e. there are no more nodes
// below this one.
//@rdesc TRUE if this is a leaf node, FALSE if it is not.
//@xref <mf CODBspNode::IsEmpty>
inline BOOL CODBspNode::IsLeaf() const
{
	return (m_pBackNode == NULL && m_pFrontNode == NULL);
}

//@mfunc Determines if this node is a leaf that is not storing any rectangles.
//@rdesc TRUE if the node is empty, FALSE if it is not.
//@xref <mf CODBspNode::IsLeaf>
inline BOOL CODBspNode::IsEmpty() const
{
	return (m_arBspRects.GetSize() == 0 && IsLeaf());
}

//@mfunc Gets the point in the node where it can be paritioned.
//@rdesc The partition point. For this tree, it is the center point of the 
// space occupied by the node.
inline CPoint CODBspNode::GetPartitionPoint() const
{
	return m_rcSpace.CenterPoint();
}

/////////////////////////////////////////////////////////////////////////////

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODBSPNODE_H__

/////////////////////////////////////////////////////////////////////////////
