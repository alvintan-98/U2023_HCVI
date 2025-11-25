/////////////////////////////////////////////////////////////////////////////
//@doc CODCircleEndpoint
//@module OdCircleEndpoint.h | Interface for the CODCircleEndpoint class.
// 
// Objective Views<tm>
// <nl>Copyright (C) 1999, 2002 Rogue Wave Software Inc.               
// 
// This source code is only intended as a supplement to the Objective 
// Views User's Guide and related electronic documentation provided with 
// the library. See these sources for detailed information regarding the 
// Objective Views product.
// 
// Author: Matthew Etter
// <nl>Created: 8/98
// 
/////////////////////////////////////////////////////////////////////////////

#if !defined(AFX_ODCIRCLEENDPOINT_H__A6883715_3048_11D2_BB12_0060970E829E__INCLUDED_)
#define AFX_ODCIRCLEENDPOINT_H__A6883715_3048_11D2_BB12_0060970E829E__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000

/////////////////////////////////////////////////////////////////////////////
//@class Circle endpoint representation.
//@base public | CODEndpoint
//
class CODCircleEndpoint : public CODEndpoint  
{
	DECLARE_SERIAL(CODCircleEndpoint)
public:
	//@cmember
	/* Constructor */
	CODCircleEndpoint();

	//@cmember
	/* Constructor */
	CODCircleEndpoint(int nRadius);

	//@cmember
	/* Destructor */
	virtual ~CODCircleEndpoint();

	//@cmember
	/* Gets the endpoint radius */
	int GetRadius(void);

	//@cmember
	/* Sets the endpoint radius */
	void SetRadius(int nRadius);

	//@cmember
	/* Serialization */
	void Serialize(CArchive& ar);

	//@cmember
	/* Draws the endpoint */
	void OnDraw(CDC* pDC);
	
protected:
	//@cmember
	/* Determines the endpoint's bounding rect. */
	CRect CalculateCircleRect(void);
	//@cmember
	/* The endpoint's radius */
	int m_nRadius;

};

/////////////////////////////////////////////////////////////////////////////
// CODCircleEndpoint inline methods

//@mfunc Gets the endpoint radius.
//@rdesc The endpoint radius.
inline int CODCircleEndpoint::GetRadius()
{
	return m_nRadius;
}

#endif // !defined(AFX_ODCIRCLEENDPOINT_H__A6883715_3048_11D2_BB12_0060970E829E__INCLUDED_)
