/////////////////////////////////////////////////////////////////////////////
//@doc CODDiamondEndpoint
//@module OdDiamondEndpt.h | Interface of the <c CODDiamondEndpoint> class.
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

#ifndef __ODDIAMONDENDPT_H__
#define __ODDIAMONDENDPT_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

/////////////////////////////////////////////////////////////////////////////
// CODDiamondEndpoint default sizes

//@const Default diamond endpoint length.
const int odg_nDefaultDiamondLength = 12;
//@const Default diamond endpoint width.
const int odg_nDefaultDiamondWidth = 8;

/////////////////////////////////////////////////////////////////////////////
// CODDiamondEndpoint

//@class Diamond endpoint representation.
//@base public | CODEndpoint
class CODDiamondEndpoint : public CODEndpoint
{
	DECLARE_SERIAL(CODDiamondEndpoint)

public:
	//@cmember
	/* Constructor. */
	CODDiamondEndpoint();
	//@cmember
	/* Copy constructor. */
	CODDiamondEndpoint(const CODDiamondEndpoint& src);
	//@cmember
	/* Destructor. */
	virtual ~CODDiamondEndpoint();

	//@cmember
	/* Assignment operator. */
	CODDiamondEndpoint& operator=(const CODDiamondEndpoint& src);

	//@cmember
	/* Create a duplicate copy of this object. */
	virtual CODEndpoint* Dup() const;

// Attributes
protected:
	//@cmember
	/* Length of the diamond. */
	int m_nDiamondLength;
	//@cmember
	/* Width of the diamond. */
	int m_nDiamondWidth;

public:
	//@cmember
	/* Gets the length of the diamond. */
	int GetDiamondLength() const;
	//@cmember
	/* Sets the length of the diamond. */
	void SetDiamondLength(const int nLength);

	//@cmember
	/* Gets the width of the diamond. */
	int GetDiamondWidth() const;
	//@cmember
	/* Sets the width of the diamond. */
	void SetDiamondWidth(const int nWidth);

// Implementation
public:
	//@cmember
	/* Draws the diamond endpoint. */
	virtual void OnDraw(CDC* pDC);
	//@cmember
	/* Calculate the region occupied by the endpoint. */
	virtual void CalculateRgn(CODRgn* pRgn);
	//@cmember
	/* Calculates the polygon of the diamond. */
	virtual void CalculateDiamond(LPPOINT lpPoints);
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
// CODDiamondEndpoint inline methods

//@mfunc Gets the length of the diamond.
//@rdesc The diamond length.
inline int CODDiamondEndpoint::GetDiamondLength() const
{
	return m_nDiamondLength;
}

//@mfunc Gets the length of the diamond.
//@rdesc The arrow diamond.
inline int CODDiamondEndpoint::GetDiamondWidth() const
{
	return m_nDiamondWidth;
}

/////////////////////////////////////////////////////////////////////////////

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODDIAMONDENDPT_H__

/////////////////////////////////////////////////////////////////////////////
