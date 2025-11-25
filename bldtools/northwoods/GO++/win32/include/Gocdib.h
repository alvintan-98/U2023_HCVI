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

// cdib.h  -- borrowed from Compuserve MFC forum, original files dated  1/18/96

#ifndef _CGO_DIB_H_
#define _CGO_DIB_H_

#include "godll.h"

class CLASS_DECL_GODLL CDib : public CObject
{
   // DECLARE_SERIAL_EXTDLL(CDib)
//private:    
public:
    UINT       m_dwLength; // total buffer length, including file header
    int        m_nBits;    // number of color bits per pixel
    //pointers for internal use
    LPBITMAPFILEHEADER m_lpBMFH;
    LPBITMAPINFOHEADER m_lpBMIH;
    LPBITMAPINFO       m_lpBMI;
    LPSTR              m_lpData;    
    int				   nPaletteSize;       
public:
    CDib();
    CDib(CDC* pDC, int nBt = 0, BOOL bCompr = FALSE, CPalette* = 0);
    //CDib(CDC*, int , BOOL, CBitmap*);	
	#ifdef _WIN32
		char * m_lpBuf;    // DIB data buffer
	#else
		char huge* m_lpBuf;    // DIB data buffer
	#endif
    // nBt = 0 means use default bits/pixel
    ~CDib();
    //virtual void Serialize(CArchive &ar);
    BOOL Read(CFile* pFile);
    BOOL Write(CFile* pFile);
     CBitmap* MakeBitmap(CDC* pDC, CSize& bmSize); // bmsize returned
    BOOL Display(CDC*, CPoint origin);
    BOOL Stretch(CDC*, CPoint origin, CSize size);
    BOOL StretchTransparent(CDC* pDC, CPoint origin, CSize size, COLORREF rgbTransparent);

    int GetColorBits();  // bits per pixel
	int GetNumClrEntries () const;
	RGBQUAD* ColorTableAddress ();

    DWORD GetLength();
    CSize GetSize();
    void SetMonoColors(DWORD dwForeground, DWORD dwBackground);
    BOOL GetMonoColors(DWORD& dwForeground, DWORD& dwBackground);          
private:
    BOOL AllocateMemory(BOOL bRealloc = FALSE);
};

#endif // _CGO_DIB_H_ 