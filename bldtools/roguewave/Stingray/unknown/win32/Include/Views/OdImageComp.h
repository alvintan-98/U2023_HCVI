/////////////////////////////////////////////////////////////////////////////
//@doc CODImageComponent
//@module OdImageComp.h | Bitmapped image component.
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

#ifndef __ODIMAGECOMP_H__
#define __ODIMAGECOMP_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

/////////////////////////////////////////////////////////////////////////////
// CODImageComponent
//
//@class This class encapsulates a device-independent bitmap (DIB) as a
// component. Image components can be loaded from application resources,
// files, device-dependent bitmaps (DDBs), or other DIBs. Image components
// support transparency through the OD_PROP_TRANSPARENT and
// OD_PROP_TRANSPARENT_COLOR properties. Setting the OD_PROP_TRANSPARENT
// to TRUE enables transparency for the image component. The
// OD_PROP_TRANSPARENT_COLOR property determines which color in the
// image is made transparent.
//
// The following properties are added to the component by this class:
//
// OD_PROP_TRANSPARENT, OD_PROP_TRANSPARENT_COLOR
//
//@base public | CODPointComponent
//
//@xref <t Component Property Identifiers>
//
class CODImageComponent : public CODPointComponent
{
	DECLARE_SERIAL(CODImageComponent)

// Construction/Destruction
public:
	//@cmember
	/* Constructor. */
	CODImageComponent();
	//@cmember
	/* Copy constructor. */
	CODImageComponent(const CODImageComponent& src);
	//@cmember
	/* Destructor. */
	virtual ~CODImageComponent();

	//@cmember
	/* Creates the image component from a bitmap resource. */
	BOOL Create(UINT nID, CDC* pDC,
	            const BOOL bTransparent = FALSE,
	            const COLORREF transColor = RGB(0,0,0));

	//@cmember
	/* Creates the image component from a bitmap resource. */
	BOOL Create(UINT nID,
	            const BOOL bTransparent = FALSE,
	            const COLORREF transColor = RGB(0,0,0));

	//@cmember
	/* Creates the image component from a image file. */
	BOOL Create(CString strImagePath,
	            const BOOL bTransparent = FALSE,
	            const COLORREF transColor = RGB(0,0,0));

	//@cmember
	/* Creates the image component from a bitmap object. */
	BOOL Create(CBitmap& bmp,
	            const BOOL bTransparent = FALSE,
	            const COLORREF transColor = RGB(0,0,0));

	//@cmember
	/* Loads the image component from a bitmap resource. */
	BOOL Load(UINT nID, CDC* pDC,
	          const BOOL bTransparent = FALSE,
	          const COLORREF transColor = RGB(0,0,0));

	//@cmember
	/* Loads the image component from a bitmap resource. */
	BOOL Load(UINT nID,
	          const BOOL bTransparent = FALSE,
	          const COLORREF transColor = RGB(0,0,0));

	//@cmember
	/* Loads the image component from a image file. */
	BOOL Load(CString strImagePath,
	          const BOOL bTransparent = FALSE,
	          const COLORREF transColor = RGB(0,0,0));

	//@cmember
	/* Loads the image component from a bitmap object. */
	BOOL Load(CBitmap& bmp,
	          const BOOL bTransparent = FALSE,
	          const COLORREF transColor = RGB(0,0,0));

	//@cmember
	/* Loads the image component from a DIB object. */
	BOOL Load(sfl::SECDib& dib,
	          const BOOL bTransparent = FALSE,
	          const COLORREF transColor = RGB(0,0,0));

	//@cmember
	/* Assignment operator: sets the component's attributes equal to that of the r-value component.*/
	CODImageComponent& operator=(const CODImageComponent& src);

	//@cmember
	/* Creates a copy of this component. */
	virtual CODComponent* Dup() const;

// Attributes
protected:
	//@cmember
	/* Static image cache. */
	static CODImageCache m_imageCache;
	//@cmember
	/* Smart pointer to an image entry in cache. */
	CODImageEntryPtr m_pImage;
	//@cmember
	/* Pointer to sprite object for supporting transparency. */
	CODSprite* m_pSprite;
	//@cmember
	/* Flag that indicates if image was loaded from an icon. */
	BOOL m_bIsIcon;

// Operations
public:
	//@cmember
	/* Assign default properties. */
	virtual void AssignDefaultProperties(CODPropertySet* pDefaults = NULL);

	//@cmember
	/* Gets the value of the image's transparency flag. */
	BOOL GetTransparent() const;
	
	//@cmember
	/* Sets the value of the image's transparency flag. */
	void SetTransparent(BOOL bTransparent);

	//@cmember
	/* Gets the value of the image's transparency color. */
	COLORREF GetTransparentColor() const;

	//@cmember
	/* Sets the value of the image's transparency color. */
	void SetTransparentColor(COLORREF clrTransparent);

	//@cmember
	/* Gets a pointer to the image object. */
	sfl::SECImage* GetImage();

	//@cmember
	/* Calculates the rectangle taken up by the image. */
	void CalculateBox();

	//@cmember
	/* Draws the image */
	virtual void OnDraw(CDC* pDC);
	//@cmember
	/* Calculates the new position of a vertex given an offset. */
	virtual OD_MOVEVERTEX_RC CalculateMovedVertices(int nIndex, int nOffsetX, int nOffsetY);

	//@cmember
	/* Serializes the image component. */
	virtual void Serialize(CArchive& ar);

	/////////////////////////////////////////////////////////////////////////
	// Property Map
	//@cmember
	/* Returns the property map. */
	SFL_PROPERTY_MAP(CODImageComponent)

	/////////////////////////////////////////////////////////////////////////
	// Internal Helper functions.
private:
	/* Registers image component property meta-data. */
	bool RegisterProperties();

	// Implementation
public:
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif //_DEBUG
};

/////////////////////////////////////////////////////////////////////////////
// CODImageComponent member variable descriptions

//@mdata CODImageCache | CODImageComponent | m_imageCache | Static image
// cache.
//
//@mdata CODImageEntryPtr | CODImageComponent | m_pImage | Smart pointer to
// an image entry in cache.
//

/////////////////////////////////////////////////////////////////////////////
// CODImageComponent inline methods

//@mfunc Gets the value of the image's transparency flag.
//@rdesc The transparency flag value.
//@comm Returns the value of the OD_PROP_TRANSPARENT property.
inline BOOL CODImageComponent::GetTransparent() const
{
	BOOL bTransparent;
	GetValue(OD_PROP_TRANSPARENT, bTransparent);
	return bTransparent;
}

//@mfunc Gets the value of the image's transparency color.
//@rdesc The transparency color value.
//@comm Returns the value of the OD_PROP_TRANSPARENT_COLOR property.
inline COLORREF CODImageComponent::GetTransparentColor() const
{
	COLORREF crTransparent;
	GetValue(OD_PROP_TRANSPARENT_COLOR, crTransparent);
	return crTransparent;
}

//@mfunc Gets a the image object.
//@rdesc A pointer to the image object. 
inline sfl::SECImage* CODImageComponent::GetImage()
{ 
	return m_pImage->GetImage();
}

/////////////////////////////////////////////////////////////////////////////

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODIMAGECOMP_H__
