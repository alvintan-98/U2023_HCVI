/////////////////////////////////////////////////////////////////////////////
//@doc CODMetafileComponent
//@module OdMetaFileComp.h | Enhanced metafile component.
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
// <nl>Created: 7/98
// 
/////////////////////////////////////////////////////////////////////////////

#ifndef __ODMETACOMP_H__
#define __ODMETACOMP_H__


// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

/////////////////////////////////////////////////////////////////////////////
// CODMetafileComponent
//
//@class The metafile component encapsulates a Windows enhanced metafile
// object. The class contains methods for loading and drawing the
// metafile as a component. The metafile component contains four points
// that define the bounding rectangle in local coordinates. Transformations
// are applied to the local coordinates to produce world coordinates. The
// bounding box for the world coordinates is the rectangle used for
// drawing the metafile. The <mf CODMetafileComponent::OnDraw> method
// plays the metafile into the bounding rectangle defined by the world
// coordinates. World coordinates are still logical coordinates, and are
// not mapped to device coordinates until used in a device context.
//
// Windows 3.1 metafiles are not supported. Rotation is not currently
// supported for metafile components.
//
//@base public | CODPointComponent
//
class CODMetafileComponent : public CODPointComponent
{
	DECLARE_SERIAL(CODMetafileComponent)

// Construction/Destruction
public:
	//@cmember
	/* Constructor. */
	CODMetafileComponent();
	//@cmember
	/* Copy constructor. */
	CODMetafileComponent(const CODMetafileComponent& src);
	//@cmember
	/* Destructor. */
	virtual ~CODMetafileComponent();

// Attributes
protected:
	//@cmember
	/* Handle to enhanced metafile. */
	HENHMETAFILE m_hMetafile;

// Operations
public:

	//@cmember
	/* Creates the metafile component with a default bounding box. */
	BOOL Create();

	//@cmember
	/* Creates the metafile component given a bounding box. */
	BOOL Create(const CRect& rect);

	//@cmember
	/* Loads the metafile from a file. */
	BOOL LoadFromFile(LPCTSTR lpszFileName);

	//@cmember
	/* Loads the metafile from a resource. */
	BOOL LoadFromResource(UINT nResId);

	//@cmember
	/* Loads the metafile from a resource. */
	BOOL LoadFromResource(UINT nResId, HINSTANCE hInst);

	//@cmember
	/* Attach the handle to the metafile component. */
	BOOL Attach(const HENHMETAFILE hMetafile);

	//@cmember
	/* Make a copy of the given metafile and assign it to this component. */
	BOOL Copy(const HENHMETAFILE hMetafile);

	//@cmember
	/* Sets the local points to the given logical rectangle. */
	BOOL SetLocalBounds(const CRect& rect);

	//@cmember
	/* Assignment operator: sets the component's attributes equal to	that of the r-value component. */
	CODMetafileComponent& operator=(const CODMetafileComponent& src);

	//@cmember
	/* Creates a copy of this component. */
	virtual CODComponent* Dup() const;

	//@cmember
	/* Return the metafile handle. */
	HENHMETAFILE GetHandle() const;

	//@cmember
	/* Delete the metafile handle. */
	BOOL Delete();

	//@cmember
	/* Get header information for metafile. */
	UINT GetHeaderInfo(ENHMETAHEADER* pHdrInfo, UINT cbBuffer = sizeof(ENHMETAHEADER)) const;

	//@cmember
	/* Get description of metafile. */
	UINT GetDescription(CString& strDescription) const;

	//@cmember
	/* Return the width and height of the metafile frame. */
	BOOL GetFrameSize(CODMeasure& width, CODMeasure& height) const;

	//@cmember
	/* Return the metafile frame in logical units. */
	BOOL GetLogFrame(IODRuler* pIRuler, CRect& rcFrame);

	//@cmember
	/* Adjust logical size of component to match frame size stored in original metafile.*/
	BOOL SizeToFrame(IODRuler* pIRuler);

	//@cmember
	/* Plays the metafile onto a device context. */
	virtual void OnDraw(CDC* pDC);

	//@cmember
	/* Serializes the metafile component. */
	virtual void Serialize(CArchive& ar);

	//@cmember
	/* Calculates the new position of a vertex being moved. */
	virtual OD_MOVEVERTEX_RC CalculateMovedVertices(int nIndex, int nOffsetX, int nOffsetY);

	/////////////////////////////////////////////////////////////////////////
	// Internal helper functions subject to change.
public:
	SFL_PROPERTY_MAP(CODMetafileComponent)
private:
	/* Registers property meta-data. */
	bool RegisterProperties();


// Implementation
public:
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif //_DEBUG
};

/////////////////////////////////////////////////////////////////////////////
// CODMetafileComponent inline methods

inline BOOL CODMetafileComponent::Create()
{
	return Create(CRect(0,0,100,100));
}

//@mfunc Return the metafile handle.
//@rdesc Handle to an enhanced metafile.
//@comm This method returns a handle to the enhanced metafile.
inline HENHMETAFILE CODMetafileComponent::GetHandle() const
{
	return m_hMetafile;
}

/////////////////////////////////////////////////////////////////////////////
// CODMetafileComponent member descriptions

/////////////////////////////////////////////////////////////////////////////

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODMETACOMP_H__
