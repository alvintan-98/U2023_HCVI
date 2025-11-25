/////////////////////////////////////////////////////////////////////////////
//@doc CODComponentPosition
//@module ODComponentPos.h | Declaration of the <c CODComponentPosition> class.
// 
// Objective Views<tm>
// <nl>Copyright (C) 1999, 2002 Rogue Wave Software Inc.               
// 
// This source code is only intended as a supplement to the Objective 
// Views User's Guide and related electronic documentation provided with 
// the library. See these sources for detailed information regarding the 
// Objective Views product.
// 
// Author: Jeff Boenig
// <nl>Created: 10/98
// 
/////////////////////////////////////////////////////////////////////////////

#ifndef __ODCOMPONENTPOS_H__
#define __ODCOMPONENTPOS_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

class CODComponent;   // Forward reference

/////////////////////////////////////////////////////////////////////////////
// CODComponentPosition
//
//@class This class encapsulates the position and size of a component. This
// class is used in conjuction with <mf CODComponent::GetPosition> and
// <mf CODComponent::SetPosition> to save and restore the position and size
// of components. This class stores the following information for components:
// bounding rectangle in world coordinates, transform, and local points. This
// class can be extended for types of components that require additional
// information to describe their position and size.
//
//@base public | CObject
//
//@xref <c CODComponent>
//
class CODComponentPosition : public CObject
{
	DECLARE_SERIAL(CODComponentPosition)

// Construction/Destruction
public:
	//@cmember
	/* Constructor. */
	CODComponentPosition(CODComponent* pComp = NULL);
	//@cmember
	/* Destructor. */
	virtual ~CODComponentPosition();

// Attributes
protected:
	//@cmember
	/* Bounding rectangle for the component in world coordinates. */
	CRect m_rcBounds;
	//@cmember
	/* Pointer to transform for the component. */
	CODTransform* m_pXform;
	//@cmember
	/* Pointer to array of local points for the component. */
	LPPOINT m_lpPoints;
	//@cmember
	/* Number of local points stored. */
	int m_nPointCount;

// Operations
public:
	//@cmember
	/* Assign a component position object to this object. */
	CODComponentPosition& operator=(const CODComponentPosition& src);

	//@cmember
	/* Set the position and size of the given component. */
	virtual BOOL MoveTo(CODComponent* pComp);

	//@cmember
	/* Set the bounding rectangle for the component. */
	void SetBounds(const CRect& rcBounds);
	//@cmember
	/* Get the bounding rectangle for the component. */
	CRect GetBounds() const;

	//@cmember
	/* Set the transform for the component. */
	void SetTransform(CODTransform* pXform);
	//@cmember
	/* Get the transform for the component. */
	CODTransform* GetTransform() const;

	//@cmember
	/* Set the local points for the component. */
	void SetPoints(LPPOINT lpPoints, const int nPointCount);
	//@cmember
	/* Set the local points for the component. */
	void SetPoints(IODPoints* pIPoints);
	//@cmember
	/* Get the local points for the component. */
	LPPOINT GetPoints() const;
	//@cmember
	/* Get the number of local points for the component. */
	int GetPointCount() const;

	//@cmember
	/* Serializes the component position to an archive. */
	virtual void Serialize(CArchive& ar);
};

//@mfunc Get the bounding rectangle for the component.
//@rdesc Bounding rectangle in world coordinates.
inline CRect CODComponentPosition::GetBounds() const
{
	return m_rcBounds;
}

//@mfunc Get the transform for the component.
//@rdesc Pointer to transform.
inline CODTransform* CODComponentPosition::GetTransform() const
{
	return m_pXform;
}

//@mfunc Get the local points for the component.
//@rdesc Pointer to array of points.
inline LPPOINT CODComponentPosition::GetPoints() const
{
	return m_lpPoints;
}

//@mfunc Get the number of local points for the component.
//@rdesc Number of points stored in the position object.
inline int CODComponentPosition::GetPointCount() const
{
	return m_nPointCount;
}

/////////////////////////////////////////////////////////////////////////////

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODCOMPONENTPOS_H__

/////////////////////////////////////////////////////////////////////////////
