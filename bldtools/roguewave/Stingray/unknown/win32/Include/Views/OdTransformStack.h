/////////////////////////////////////////////////////////////////////////////
//@doc CODTransformStack
//@module OdTransformStack.h | Interface of the <c CODTransformStack> class.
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
// <nl>Created: 01/98
// 
/////////////////////////////////////////////////////////////////////////////

#ifndef __ODTRANSFORMSTACK_H__
#define __ODTRANSFORMSTACK_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

/////////////////////////////////////////////////////////////////////////////
// CODTransformStack

//@class A description of the CODTransformStack class.
//@base public | CNoTrackObject
class CODTransformStack : public CNoTrackObject
{
// Construction/Destruction
public:
	//@cmember
	/* Constructor. */
	CODTransformStack()
	{
	}

	//@cmember
	/* Destructor. */
	virtual ~CODTransformStack()
	{
	}

// Operations
public:
	void Push(CODTransform* pXform);
	CODTransform Pop();
	CODTransform& Peek();
	BOOL IsEmpty() const;

protected:
	CList<CODTransform,CODTransform> m_transforms;
	CODTransform m_defaultXform;
};

/////////////////////////////////////////////////////////////////////////////
// CODTransformStack inline methods

inline void CODTransformStack::Push(CODTransform* pXform)
{
	POSITION pos;

	if (m_transforms.IsEmpty())
	{
		pos = m_transforms.AddHead(m_defaultXform);
	}
	else
	{
		pos = m_transforms.AddHead((CODTransform&)m_transforms.GetHead());
	}

	if (pXform != NULL)
	{
		CODTransform& topXform = m_transforms.GetAt(pos);
		topXform = topXform * (*pXform);
	}
}

inline CODTransform CODTransformStack::Pop()
{
	return (m_transforms.IsEmpty()) ? m_defaultXform : m_transforms.RemoveHead();
}

inline CODTransform& CODTransformStack::Peek()
{
	return (m_transforms.IsEmpty()) ? m_defaultXform : m_transforms.GetHead();
}

inline BOOL CODTransformStack::IsEmpty() const
{
	return m_transforms.IsEmpty();
}
/////////////////////////////////////////////////////////////////////////////

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODTRANSFORMSTACK_H__

/////////////////////////////////////////////////////////////////////////////
