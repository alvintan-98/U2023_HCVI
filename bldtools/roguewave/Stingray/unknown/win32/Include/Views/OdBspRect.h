/////////////////////////////////////////////////////////////////////////////
//@doc CODBspRect
//@module OdBspRect.h | Interface of the <c CODBspRect> class.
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

#ifndef __ODBSPRECT_H__
#define __ODBSPRECT_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

/////////////////////////////////////////////////////////////////////////////
// CODBspRect

//@class This is a special CRect object that is associated with a
// CODComponent object.  This is used in the binary space partitioning tree 
// to keep track of where components are located in space.
//@base public | CRect
//@xref <c CODBspTree>, <c CODBspNode>, <t CODBspRectArray>, <c CODComponent>
class CODBspRect : public CRect
{
//@access Construction
public:
	//@cmember
	/* Constructor. */
	CODBspRect();
	//@cmember
	/* Copy constructor. */
	CODBspRect(const CODBspRect& rcBsp);

//@access Attributes
protected:
	//@cmember
	/* A pointer to the component that occupies this section of space. */
	CODComponent* m_pComponent;

public:
	//@cmember
	/* Gets a pointer to the component occupying this section of space. */
	CODComponent* GetComponent() const;
	//@cmember
	/* Associates this rectangle with a component. */
	void SetComponent(CODComponent* pComponent);

//@access Operations
public:
	//@cmember
	/* Sets this rectangle equal to another. */
	CODBspRect& operator=(const CODBspRect& rcBsp);
};

/////////////////////////////////////////////////////////////////////////////
// CODBspRect member variable descriptions

//@mdata CODComponent* | CODBspRect | m_pComponent | A pointer to the 
// component that occupies the section of space defined by this rectangle.
//@xref <c CODComponent>

/////////////////////////////////////////////////////////////////////////////
// CODBspRect inline methods

//@mfunc Constructor.
//@syntax inline CODBspRect::CODBspRect()
//@syntax inline CODBspRect::CODBspRect(const CODBspRect& rcBsp)
//@parm CODBspRect& | rcBsp | A rectangle to copy the settings of.

inline CODBspRect::CODBspRect()
{
	left = top = right = bottom = 0;
	m_pComponent = NULL;
}

inline CODBspRect::CODBspRect(const CODBspRect& rcBsp)
{
	left = rcBsp.left; top = rcBsp.top;
	right = rcBsp.right; bottom = rcBsp.bottom;
	m_pComponent = rcBsp.GetComponent();
}

//@mfunc Sets this rectangle equal to another.
//@rdesc A reference to this rectangle object.
//@parm The rectangle to copy the settings from.
inline CODBspRect& CODBspRect::operator=(const CODBspRect& rcBsp)
{
	left = rcBsp.left; top = rcBsp.top;
	right = rcBsp.right; bottom = rcBsp.bottom;
	m_pComponent = rcBsp.GetComponent();
	return *this;
}

//@mfunc Gets the component occupying this section of space.
//@rdesc A pointer to the component associated with this rectangle.
//@xref <c CODComponent>
inline CODComponent* CODBspRect::GetComponent() const
{
	return m_pComponent;
}

//@mfunc Associates this rectangle with a component.
//@rdesc void
//@parm A pointer to the component which occupies this rectangle
// of space.
//@xref <c CODComponent>
inline void CODBspRect::SetComponent(CODComponent* pComponent)
{
	m_pComponent = pComponent;
}

/////////////////////////////////////////////////////////////////////////////
// Type definitions

//@type CODBspRectArray | An array of CODBspRect objects.
//@iex typedef CArray<CODBspRect,CODBspRect> CODBspRectArray;
//@xref <c CODBspRect>
typedef CArray<CODBspRect,CODBspRect> CODBspRectArray;

/////////////////////////////////////////////////////////////////////////////

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODBSPRECT_H__

/////////////////////////////////////////////////////////////////////////////
