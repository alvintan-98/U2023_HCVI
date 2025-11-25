/*
 *  Copyright © Northwoods Software Corporation, 1995-2002. All Rights
 *  Reserved.
 *
 *  Restricted Rights: Use, duplication, or disclosure by the U.S.
 *  Government is subject to restrictions as set forth in subparagraph
 *  (c) (1) (ii) of DFARS 252.227-7013, or in FAR 52.227-19, or in FAR
 *  52.227-14 Alt. III, as applicable.
 *
 *  This software is proprietary to and embodies the confidential
 *  technology of Northwoods Software Corporation. Possession, use, or
 *  copying of this software and media is authorized only pursuant to a
 *  valid written license from Northwoods or an authorized sublicensor.
 */

// gobitmap.h : interface of the CGoBitmap class

#ifndef _GOBITMAP_H_
#define _GOBITMAP_H_

#include "godll.h"
#include "goobject.h"

/////////////////////////////////////////////////////////////////////////////
// class CDib2
//
class CLASS_DECL_GODLL CDib2 : public CBitmap
{
    DECLARE_DYNAMIC(CDib2)

public:
    CDib2();
    ~CDib2();
    BOOL Load(HINSTANCE hInst, LPCTSTR lpResourceName);
	BOOL Load(HINSTANCE hInst, LPDISPATCH pDispatch);
    BOOL Attach(HGDIOBJ hbm);
    BITMAP m_bm;
};

class CDib;


/////////////////////////////////////////////////////////////////////////////
// class CGoBitmap
//

//:display .BMP files and bitmap resources
//<p>
//To create a new bitmap:
//<br>CGoBitmap* pBM = new CGoBitmap(CPoint(100, -100), CSize(50,50));
//<br>pBM->SetFileName("node.bmp");
//


class CLASS_DECL_GODLL CGoBitmap : public CGoObject
{
public:
    CGoBitmap();
    DECLARE_SERIAL_EXTDLL(CGoBitmap)
    //:Null Constructor
    CGoBitmap(CRect* pRect);
    //:Constructor with CRect
    CGoBitmap(CPoint location, CSize size);
    //:Constructor with location and size
    virtual ~CGoBitmap();
    //:Destructor
/*
    long VerifyBitmap();
    //:Internal method
*/

    virtual CGoObject* Copy() const;    
    //:create a copy of this

/* Attributes */

public:
	CDib* Dib();
    //:Internal - return the CDib being used

    virtual CString FileName() const;
    //:returns the .BMP file name
    virtual BOOL SetFileName(const CString& sNewFileName);
    //:set the .BMP file for this bitmap

    virtual void SetResource(const CString& sResourceName, int nWidth, int nHeight) { 
		  m_sResourceName = sResourceName;
          m_nBitmapWidth = nWidth;
          m_nBitmapHeight = nHeight;
		  if (m_bBitmapLoaded) {
			  m_Bitmap.Detach();
			  m_bBitmapLoaded = FALSE;
		  }
		  SetUpdateNeeded(TRUE);
	}
    //:SetResource added to support bitmap images specified in resource file

    void SetColorTransparent(COLORREF color) {m_colorTransparent = color;}
    //:Sets a color in the bitmap to make transparent
    COLORREF GetColorTransparent() {return m_colorTransparent;}
    //:return the color in the bitmap that is transparent

	virtual void SetIPictureDisp(IPictureDisp* pIPictureDisp, int nWidth, int nHeight)
	{
        int nRef = pIPictureDisp->AddRef();
		if (m_pIPictureDisp != NULL) {
			    nRef = m_pIPictureDisp->Release();
		}
		m_pIPictureDisp = pIPictureDisp;
		m_nBitmapWidth = nWidth;
		m_nBitmapHeight = nHeight;
		SetUpdateNeeded(TRUE);
	}
    //:SetPictureDisp added to support IPictureDisp images.

/* Implementation */

private: 

    CDib*	m_pDib;	// the device independant bitmap 
    CString	m_sFileName;
    BOOL	m_bScale;
    CString m_sResourceName;
    int     m_nBitmapWidth;
    int     m_nBitmapHeight;
    BOOL    m_bBitmapLoaded;
    CDib2   m_Bitmap;
    COLORREF m_colorTransparent;  // set this to RGB value to make color transparent
	IPictureDisp* m_pIPictureDisp;

/* Operations */

public:
    virtual BOOL DrawObject(CDC* pDC);
    //:Draws this object
        
/* Helper functions */

private:
	void Init();
    BOOL OpenDib(const CString& sNewFileName);
    void Measure(CDC* pDC);                         // Calculate size
    void Measure();

public:
    virtual void Serialize(CArchive& ar);
    //:Serialization support
};

#endif //  _GOBITMAP_H_
