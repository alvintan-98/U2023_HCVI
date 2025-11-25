/////////////////////////////////////////////////////////////////////////////
//@doc CODCirclePort
//@module OdCirclePort.h | Interface of the <c CODCirclePort> class.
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
// <nl>Created: 11/97
// 
/////////////////////////////////////////////////////////////////////////////

#ifndef __ODCIRCLEPORT_H__
#define __ODCIRCLEPORT_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

//@const The default radius of a circle port: 3
const int odg_nDefaultPortRadius = 3;

/////////////////////////////////////////////////////////////////////////////
// CODCirclePort

//@class Port component represented by a circle with an cross 
// through the center.
//@base public | <c CODPortComponent>
class CODCirclePort : public CODPortComponent
{
	DECLARE_SERIAL(CODCirclePort)

// Construction/Destruction
public:
	//@cmember
	/* Constructor. */
	CODCirclePort();
	//@cmember
	/* Constructor. */
	CODCirclePort(CODSymbolComponent* pOwner);
	//@cmember
	/* Copy constructor. */
	CODCirclePort(const CODCirclePort& src);
	//@cmember
	/* Destructor. */
	virtual ~CODCirclePort();

	//@cmember
	/* Creates the port component from a point and radius. */
	BOOL Create(CPoint ptConnect, int nRadius);

	//@cmember
	/* Sets this port equal to the one passed in. */
	CODCirclePort& operator=(const CODCirclePort& src);
	//@cmember
	/* Creates a new instance of this circle port. */
	virtual CODComponent* Dup() const;

public:
	//@cmember
	/* Gets the radius of the port. */
	int GetRadius() const;
	//@cmember
	/* Sets the radius of the port. */
	void SetRadius(const int nRadius);

	//@cmember
	/* Calculate the region occupied by the component. */
	virtual void CalculateRgn(CODRgn* pRgn);

// Operations
public:
	//@cmember
	/* Assign default properties. */
	virtual void AssignDefaultProperties(CODPropertySet* pDefaults = NULL);

	//@cmember
	/* Draws the circle port. */
	virtual void OnDraw(CDC* pDC);

	//@cmember
	/* Serializes the port. */
	virtual void Serialize(CArchive& ar);

	/////////////////////////////////////////////////////////////////////////
	// Internal helper functions subject to change.
public:
	SFL_PROPERTY_MAP(CODCirclePort)
private:
	/* Registers property meta-data. */
	bool RegisterProperties();

// Implementation
protected:
	//@cmember
	/* Circle radius. */
	int m_nRadius;

public:
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif
};

/////////////////////////////////////////////////////////////////////////////
// CODCirclePort inline methods

//@mfunc Returns the radius of the port
//@rdesc The radius, in points.
inline int CODCirclePort::GetRadius() const
{
	return m_nRadius;
}

/////////////////////////////////////////////////////////////////////////////

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODCIRCLEPORT_H__

/////////////////////////////////////////////////////////////////////////////
