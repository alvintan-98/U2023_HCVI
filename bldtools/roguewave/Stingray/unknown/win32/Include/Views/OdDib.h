/////////////////////////////////////////////////////////////////////////////
//@doc CODDib 
//@module OdDib.h | DIB class that supports loading from icons and
// and transparency.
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
// <nl>Created: 1/98
//
/////////////////////////////////////////////////////////////////////////////

#ifndef __ODDIB_H__
#define __ODDIB_H__

//
// OV Extension DLL
// Initialize declaration context
//

#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif //_OVDLL


/////////////////////////////////////////////////////////////////////////////
// CODDib class

//@class DIB class that loading from icons and transparency.
//@base public | SECDib
class CODDib : public sfl::SECDib
{
    DECLARE_SERIAL(CODDib)

// Construction/destruction
public:
	//@cmember
	/* Default constructor. */
	CODDib();
	//@cmember
	/* Destructor. */
    virtual ~CODDib();

// Operations
public:
	//@cmember
	/* Load the image from a resource. */
	virtual BOOL LoadImage(UINT nID);
	//@cmember
	/* Load the image from a file. */
	virtual BOOL LoadImage(LPCTSTR lpszFileName);

	//@cmember
	/* Load the image from an icon resource. */
	virtual BOOL LoadIcon(UINT nID, const COLORREF crFill = RGB(255,255,255));
	//@cmember
	/* Load the image from an icon file. */
	virtual BOOL LoadIcon(LPCTSTR lpszFileName, const COLORREF crFill = RGB(255,255,255));
};

/////////////////////////////////////////////////////////////////////////////
// CODSprite class

//@class Wraps a DIB object and implements support for transparency.
//@base public | CObject
class CODSprite : public CObject
{
    DECLARE_SERIAL(CODSprite)

// Construction/destruction
public:
	//@cmember
	/* Default constructor. */
	CODSprite(sfl::SECDib* pDib = NULL, const COLORREF transColor = RGB(255,0,255));
	//@cmember
	/* Destructor. */
    virtual ~CODSprite();

// Operations
public:
	//@cmember
	/* Sets the DIB for this sprite. */
    void SetDib(sfl::SECDib* pDib);

	//@cmember
	/* Set the transparent color. */
	void SetTransparentColor(const COLORREF transColor);
	//@cmember
	/* Get the transparent color. */
	COLORREF GetTransparentColor() const;

	//@cmember
	/* BitBlt with transparency to a device context. */
	void TransparentCopy(CDC *pDstDC, 
	                     int dstX, int dstY,
	                     int width, int height,
	                     int srcX, int srcY);

	//@cmember
	/* StretchBlt with transparency to a device context. */
	void TransparentStretch(CDC *pDstDC, 
	                        int dstX, int dstY,
	                        int dstWidth, int dstHeight,
	                        int srcX, int srcY,
	                        int srcWidth, int srcHeight);

	//@cmember
	/* Create AND and OR sprite masks. */
	BOOL CreateSpriteMasks();
	//@cmember
	/* Destroy sprite masks. */
	void DestroySpriteMasks();

	//@cmember
	/* Serializes the image component. */
	virtual void Serialize(CArchive& ar);

// Attributes
protected:

	//@cmember
	/* Device-independant bitmap. */
	sfl::SECDib* m_pDib;
	//@cmember
	/* Transparent color used for creating sprite masks. */
	COLORREF m_transColor;
	//@cmember
	/* Logical-AND sprite mask. */
	sfl::SECDib *m_pAndMask;
	//@cmember
	/* Logical-OR sprite mask. */
	sfl::SECDib *m_pOrMask;
};

/////////////////////////////////////////////////////////////////////////////
// CODSprite inline methods

//@mfunc Sets the DIB for this sprite.
//@rdesc void
//@parm Pointer to an SECDib object.
inline void CODSprite::SetDib(sfl::SECDib* pDib)
{
	m_pDib = pDib;
	CreateSpriteMasks();
}

//@mfunc Set the transparent color.
//@rdesc void
//@parm The new transparent color.
inline void CODSprite::SetTransparentColor( const COLORREF transColor )
{
	m_transColor = transColor;
	CreateSpriteMasks();
}

//@mfunc Get the transparent color.
//@rdesc The transparent color.
inline COLORREF CODSprite::GetTransparentColor() const
{
	return m_transColor;
}

//
// OV Extension DLL
// Reset declaration context
//

#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODDIB_H__
