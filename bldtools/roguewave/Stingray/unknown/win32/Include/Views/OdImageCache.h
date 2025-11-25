/////////////////////////////////////////////////////////////////////////////
//@doc CODImageCache
//@module OdImageCache.h | Image caching.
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
#pragma once
#ifndef __ODIMAGECACHE_H__
#define __ODIMAGECACHE_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

/////////////////////////////////////////////////////////////////////////////
// CODImageEntry

//@class A container for an image object that is stored in cache. Provides
// reference counting for the image. Also saves the resource ID or filename
// used to load the image for the purpose of doing lookups in the cache.
//@base public | CObject
//@base public | IRefCount
class CODImageEntry : public CObject, public sfl::IRefCount
{
	DECLARE_SERIAL(CODImageEntry)

public:
	//@cmember
	/* Constructor */
	CODImageEntry();
	//@cmember
	/* Destructor */
	~CODImageEntry();

	//@cmember
	/* Load the image from a resource. */
    BOOL LoadImage(UINT nID);

	//@cmember
	/* Load the image from a file. */
    BOOL LoadImage(LPCTSTR lpszFileName);

	//@cmember
	/* Load an image from a bitmap object. */
    BOOL LoadImage(CBitmap& pBitmap, CDC* pDC=NULL);

	//@cmember
	/* Load the image from an icon resource. */
    BOOL LoadIcon(UINT nID, const COLORREF crFill = RGB(255,255,255));

	//@cmember
	/* Load the image from an icon file. */
    BOOL LoadIcon(LPCTSTR lpszFileName, const COLORREF crFill = RGB(255,255,255));

	//@cmember
	/* Fill transparent areas of the icon with the given fill color. */
    BOOL FillIcon(const COLORREF crFill = RGB(255,255,255));

	//@cmember
	/* Compare two image entries for equality. */
	BOOL operator==(const CODImageEntry &src);

	//@cmember
	/* Return reference count. */
	int GetRefCount() const;

	//@cmember
	/* Get a pointer to the image. */
	sfl::SECImage* GetImage();

	//@cmember
	/* Get a pointer to the image. */
	CODDib* GetDib();

	//@cmember
	/* Save and restore image entry. */
	void Serialize(CArchive& ar);

	//@cmember 
	/* Add a reference to this object. */
	ULONG STDMETHODCALLTYPE AddRef()
	{
		return ++m_ulRefCount;
	}
	
	//@cmember
	/* Release a reference to this object. */
	ULONG STDMETHODCALLTYPE Release()
	{
		ULONG ulRefCount = --m_ulRefCount;
		if (0 == m_ulRefCount)
			delete this;
		return ulRefCount;
	}
private:

	//@cmember
	/* The <c CODDib> object which comprises the actual image. */
	CODDib m_image;
	//@cmember
	/* Resource ID of image (if applicable). */
	UINT m_nID;
	//@cmember
	/* Filename of image (if applicable). */
	CString m_szFileName;

	ULONG m_ulRefCount;
};

/////////////////////////////////////////////////////////////////////////////
// CODImageEntry inline methods

//@mfunc Load the image from a file.
//@syntax inline BOOL CODImageEntry::LoadImage(UINT nID)
//@syntax inline BOOL CODImageEntry::LoadImage(LPCTSTR lpszFileName)
//@rdesc Non-zero if successful; otherwise zero.
//@parm UINT | nID | Resource ID of image.
//@parm LPCTSTR | lpszFileName | Name of an image file.

inline BOOL CODImageEntry::LoadImage(UINT nID)
{
	m_nID = nID;
	m_szFileName.Empty();
	return m_image.LoadImage(nID);
}

inline BOOL CODImageEntry::LoadImage(LPCTSTR lpszFileName)
{
	m_szFileName = lpszFileName;
	m_nID = 0;
	return m_image.LoadImage(lpszFileName);
}

//@cmember
	/* Load an image from a bitmap object. */
inline BOOL CODImageEntry::LoadImage(CBitmap& bmp, CDC* pDC)
{
	m_nID = 0;
	m_szFileName.Empty();
	BOOL bDefaultDC = FALSE;

	if(!pDC) {
		pDC = new CDC;
		pDC->CreateCompatibleDC(NULL);

		bDefaultDC = TRUE;
	}

	BOOL bReturn = m_image.CreateFromBitmap(pDC, &bmp);

	if(bDefaultDC)
		delete pDC;

	return bReturn;
}

//@mfunc Load the image from an icon.
//@syntax inline BOOL CODImageEntry::LoadImage(UINT nID, CDC *pDC)
//@syntax inline BOOL CODImageEntry::LoadImage(LPCTSTR lpszFileName)
//@rdesc Non-zero if successful; otherwise zero.
//@parm UINT | nID | Resource ID of image.
//@parm CDC* | pDC | Device context for convert from bitmap to DIB.
//@parm LPCTSTR | lpszFileName | Name of an image file.
//@parm const COLORREF | crFill | Fill color to use transparent areas of icon.

inline BOOL CODImageEntry::LoadIcon(UINT nID, const COLORREF crFill)
{
	m_nID = nID;
	m_szFileName.Empty();
	return m_image.LoadIcon(nID, crFill);
}

inline BOOL CODImageEntry::LoadIcon(LPCTSTR lpszFileName, const COLORREF crFill)
{
	m_szFileName = lpszFileName;
	m_nID = 0;
	return m_image.LoadIcon(lpszFileName, crFill);
}

//@mfunc Fill transparent areas of the icon with the given fill color.
//@rdesc Non-zero if successful; otherwise zero.
//@parm const COLORREF | crFill | Fill color to use transparent areas of icon.
//@comm This function reloads the icon and draws it onto the new background.
inline BOOL CODImageEntry::FillIcon(const COLORREF crFill)
{
	if (m_nID != 0)
		return m_image.LoadIcon(m_nID, crFill);
	else if (!m_szFileName.IsEmpty())
		return m_image.LoadIcon(m_szFileName, crFill);
	return FALSE;
}

//@mfunc Compare two image entries for equality.
//@rdesc Non-zero if entries reference the same image, otherwise zero.
//@parm Reference to an image entry.
inline BOOL CODImageEntry::operator==( const CODImageEntry &src )
{
	if( m_nID != 0 && m_nID == src.m_nID )
	{
		return TRUE;
	}

	if( m_szFileName.GetLength() > 0 && m_szFileName == src.m_szFileName )
	{
		return TRUE;
	}

	return FALSE;
}

//@mfunc Return reference count.
//@rdesc Number of references to this image.
inline int CODImageEntry::GetRefCount() const
{
	return m_ulRefCount;
}

//@mfunc Get a pointer to the image.
//@rdesc Pointer to the image contained by the entry.
inline sfl::SECImage* CODImageEntry::GetImage()
{
	return &m_image;
}

//@mfunc Get a pointer to the image.
//@rdesc Pointer to the image contained by the entry.
inline CODDib* CODImageEntry::GetDib()
{
	return &m_image;
}

//@mfunc Save and restore image entry.
//@rdesc void
//@parm Reference to an archive to read or write.
inline void CODImageEntry::Serialize(CArchive& ar)
{
	if (ar.IsStoring())
	{
		ar << m_nID;
		ar << m_szFileName;
	}
	else
	{
		ar >> m_nID;
		ar >> m_szFileName;
	}
	m_image.Serialize(ar);
}

typedef SmartPtr<CODImageEntry> CODImageEntryPtr;

/////////////////////////////////////////////////////////////////////////////
// CODImageCache

//@class A list of smart pointers to image entries used to cache images.
//@base public | CList
class CODImageCache : public CList<CODImageEntryPtr,CODImageEntryPtr>
{
public:
	//@cmember
	/* Constructor */
	CODImageCache();
	//@cmember
	/* Destructor */
	~CODImageCache();

	//@cmember
	/* Looks up the given image entry in the cache. If a copy already 
	   exists in cache, the existing image is returned to the caller. If not,
	   the image entry passed in is added to the cache. */
	CODImageEntryPtr& Lookup( CODImageEntryPtr &pSrc );
	//@cmember
	/* Removes images that are no longer referenced outside of the cache.*/
	void Purge();
};

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODIMAGECACHE_H__
