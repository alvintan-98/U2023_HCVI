/////////////////////////////////////////////////////////////////////////////
//@doc CODArrowEndpoint
//@module OdArrowEndpt.h | Interface of the <c CODArrowEndpoint> class.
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

#ifndef __ODARROWENDPT_H__
#define __ODARROWENDPT_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

/////////////////////////////////////////////////////////////////////////////
// CODArrowEndpoint default sizes

//@const Default arrow endpoint length.
const int odg_nDefaultArrowLength = 10;
//@const Default arrow endpoint width.
const int odg_nDefaultArrowWidth = 8;

/////////////////////////////////////////////////////////////////////////////
// CODArrowEndpoint

//@class Arrow endpoint representation.
//@base public | CODEndpoint
class CODArrowEndpoint : public CODEndpoint
{
	DECLARE_SERIAL(CODArrowEndpoint)

public:
	//@cmember
	/* Constructor */
	CODArrowEndpoint();
	//@cmember
	/* Copy constructor. */
	CODArrowEndpoint(const CODArrowEndpoint& src);
	//@cmember
	/* Destructor */
	virtual ~CODArrowEndpoint();

	//@cmember
	/* Assignment operator. */
	CODArrowEndpoint& operator=(const CODArrowEndpoint& src);

	//@cmember
	/* Create a duplicate copy of this object. */
	virtual CODEndpoint* Dup() const;

// Attributes
protected:
	//@cmember
	/* The length of the arrow. */
	int m_nArrowLength;
	//@cmember
	/* The width of the arrow. */
	int m_nArrowWidth;

public:
	//@cmember
	/* Gets the arrow length. */
	int GetArrowLength() const;
	//@cmember
	/* Sets the arrow length. */
	void SetArrowLength(const int nLength);

	//@cmember
	/* Gets the arrow width. */
	int GetArrowWidth() const;
	//@cmember
	/* Sets the arrow width. */
	void SetArrowWidth(const int nWidth);

// Implementation
public:
	//@cmember
	/* Draws the arrow endpoint. */
	virtual void OnDraw(CDC* pDC);
	//@cmember
	/* Calculate the region occupied by the endpoint. */
	virtual void CalculateRgn(CODRgn* pRgn);
	//@cmember
	/* Calculates the polygon of the arrow. */
	virtual void CalculateArrow(LPPOINT lpPoints);
	//@cmember
	/* Serializes the endpoint. */
	virtual void Serialize(CArchive& ar);

// Implementation
public:
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif
};

/////////////////////////////////////////////////////////////////////////////
// CODArrowEndpoint inline methods

//@mfunc Gets the length of the arrow.
//@rdesc The arrow length.
inline int CODArrowEndpoint::GetArrowLength() const
{
	return m_nArrowLength;
}

//@mfunc Gets the length of the width.
//@rdesc The arrow width.
inline int CODArrowEndpoint::GetArrowWidth() const
{
	return m_nArrowWidth;
}

/////////////////////////////////////////////////////////////////////////////
// CODBasicPropertiesDlg member variable descriptions

/////////////////////////////////////////////////////////////////////////////

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODARROWENDPT_H__

/////////////////////////////////////////////////////////////////////////////
