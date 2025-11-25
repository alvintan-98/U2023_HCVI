/////////////////////////////////////////////////////////////////////////////
//@doc CODSymbolConverter
//@module OdSymbolConverter.h | Interface of the <c CODSymbolConverter> class.
// 
// Objective Views<tm>
// <nl>Copyright (C) 1999, 2002 Rogue Wave Software Inc.               
// 
// This source code is only intended as a supplement to the Objective 
// Views User's Guide and related electronic documentation provided with 
// the library. See these sources for detailed information regarding the 
// Objective Views product.
// 
// Author: Matthew Mead
// <nl>Created: 5/98
// 
/////////////////////////////////////////////////////////////////////////////

#ifndef __ODSYMBOLCONVERTER_H__
#define __ODSYMBOLCONVERTER_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

#if _MSC_VER < 900
#undef HUGE
#define HUGE huge
#else
#undef HUGE
#define HUGE
#endif

//@struct tagODSYMCONVCLASS | Structure for managing CRuntimeClass info saved via CArchive::WriteObject().
typedef struct tagODSYMCONVCLASS
{
	CString strClassName;  //@field Class name.
	UINT nSchema;          //@field Class schema number.
} ODSYMCONVCLASS, *LPODSYMCONVCLASS;

//@class Symbol converter exception (thrown in CODSymbolConverter class)
class CODConverterException
{
public:

	//@cmember,menum
	/* Exception error codes. */
	const enum ErrorCode
	{
		InvalidFormat = 1,       //@@emem Invalid file format detected.
		ArchiveReadError = 2,    //@@emem Encountered CArchive read difficulties.
		FileCorrupted = 3,       //@@emem File corruption problems encountered.
		UserDataEncountered = 4, //@@emem Symbol contains serialized user data (unsupported).
	};

public:
	//@cmember
	/* Constructor */
	CODConverterException(CString strMessage, ErrorCode nErrorCode);
	//@cmember
	/* Constructor */
	CODConverterException(int nMessageID, ErrorCode nErrorCode);

public:
	//@cmember
	/* Returns an informational message about the exception. */
	CString GetMessage() const;
	//@cmember
	/* Returns error code for the exception. */
	ErrorCode GetErrorCode() const;

protected:

	//@cmember
	/* Informational string describing the exception. */
	CString m_strMessage;

	//@cmember
	/* Error code indicating reason for the exception. */
	ErrorCode m_nErrorCode;
};

//@class Objective diagram 1.01 conversion utilities.
class CODSymbolConverter
{
public:

	//@cmember
	/* Constructor */
	CODSymbolConverter(CODModel* pModel);
	//@cmember
	/* Destructor */
	virtual ~CODSymbolConverter();

	//@cmember
	/* Deserializes an OD 1.01 saved symbol component. */
	CODComponent* LoadSymbolFile(CArchive& ar);
	//@cmember
	/* Deserializes an OD 1.01 saved symbol component and 
	   returns the child components. */
	void LoadSymbolFileComponents(CArchive& ar, CODComponentSet& setComponents);

protected:

	//@cmember
	/* Returns the model to contain deserialized symbol. */
	virtual CODModel* GetModel();
	//@cmember
	/* Returns const pointer to model to contain deserialized symbol. */
	virtual const CODModel* GetModel() const;
	//@cmember
	/* Sets the model to contain deserialized symbol. */
	virtual void SetModel(CODModel* pModel);

protected:

	//@cmember
	/* Reads the object header for a component saved via 
	   CArchive::WriteObject(). */
	BOOL ReadObjHeader(CArchive & ar, CString& strClassName, UINT& nSchema, WORD& wTag, DWORD& dwObjectTag);

	CODComponent* ReadDiagram(CArchive & ar);

	//@cmember
	/* Reads a component of unknown type serialized via 
	   CArchive::WriteObject(). */
	CODComponent* ReadUnknownComponent(CArchive& ar, CODComponent* pComp=NULL);
	//@cmember
	/* Reads a list of components of unknown type serialized via 
	   CArchive::WriteObject(). */
	void ReadUnknownComponentList(CODComponentSet& setComps, CArchive& ar);

	//@cmember
	/* Reads a (base class) component serialized via CArchive::WriteObject(). */
	CODComponent*        ReadComponent     (CArchive& ar, CODComponent* pComp=NULL);
	//@cmember
	/* Reads an OD 1.01 CODComposite component serialized via 
	   CArchive::WriteObject(). */
	CODComponent*        ReadComposite     (CArchive& ar, CODComponent* pComp=NULL);
	//@cmember
	/* Reads an OD 1.01 CODSymbolComp component. */
	CODSymbolComponent*  ReadSymbolComp    (CArchive& ar, CODComponent* pComp=NULL);
	//@cmember
	/* Reads an OD 1.01 CODArrowComp component. */
	CODLineComponent*    ReadArrowComp     (CArchive& ar, CODComponent* pComp=NULL);
	//@cmember
	/* Reads an OD 1.01 CODArrowComp component. */
	CODPolygonComponent* ReadArrowComp     (CArchive& ar, CODPolygonComponent* pComp);
	//@cmember
	/* Reads an OD 1.01 CODArrowComp component. */
	CODImageComponent*   ReadBitmapComp    (CArchive& ar, CODComponent* pComp=NULL);
	//@cmember
	/* Reads an OD 1.01 CODArrowComp component. */
	CODComponent*        ReadBorderComp    (CArchive& ar, CODComponent* pComp=NULL);
	//@cmember
	/* Reads an OD 1.01 CODArrowComp component. */
	CODPortComponent*    ReadConnector     (CArchive& ar, CODComponent* pComp=NULL);
	//@cmember
	/* Reads an OD 1.01 CODEllipseComp component. */
	CODEllipseComponent* ReadEllipseComp   (CArchive& ar, CODComponent* pComp=NULL);
	//@cmember
	/* Reads an OD 1.01 CODLineComp component. */
	CODLineComponent*    ReadLineComp      (CArchive& ar, CODComponent* pComp=NULL);
	//@cmember
	/* Reads an OD 1.01 CODMultiLineComp component. */
	CODLineComponent*    ReadMultiLineComp (CArchive& ar, CODComponent* pComp=NULL);
	//@cmember
	/* Reads an OD 1.01 CODLinkComp component. */
	CODLinkComponent*    ReadLinkComp      (CArchive& ar, CODComponent* pComp=NULL);
	//@cmember
	/* Reads an OD 1.01 CODPinComp component. */
	CODCirclePort*       ReadPinComp       (CArchive& ar, CODComponent* pComp=NULL);
	//@cmember
	/* Reads an OD 1.01 CODPolygonComp component. */
	CODPolygonComponent* ReadPolygonComp   (CArchive& ar, CODComponent* pComp=NULL);
	//@cmember
	/* Reads an OD 1.01 CODRectComp component. */
	CODRectComponent*    ReadRectComp      (CArchive& ar, CODComponent* pComp=NULL);
	//@cmember
	/* Reads an OD 1.01 CODSymTextComp component. */
	CODLabelComponent*   ReadSymTextComp   (CArchive& ar, CODComponent* pComp=NULL);
	//@cmember
	/* Reads an OD 1.01 CODTextComp component. */
	CODTextComponent*    ReadTextComp      (CArchive& ar, CODComponent* pComp=NULL);

	//@cmember
	/* Reads a string saved via OD 1.01 CODCatalog::WriteString() method. */
	LPTSTR ReadString(CArchive& ar);
	//@cmember
	/* Reads a brush saved via OD 1.01 CODCatalog::WriteBrush() method. */
	LOGBRUSH* ReadBrush(CArchive& ar);
	//@cmember
	/* Reads a color value saved via OD 1.01 CODCatalog::WriteColor() method. */
	COLORREF ReadColor(CArchive& ar);
	//@cmember
	/* Reads a font saved via OD 1.01 CODCatalog::WriteFont() method. */
	LOGFONT* ReadFont(CArchive& ar);
	//@cmember
	/* Reads opaque text flag saved via OD 1.01 
	   CODCatalog::WriteOpaqueText() method. */
	BOOL ReadOpaqueText(CArchive& ar);
	//@cmember
	/* Reads a pen saved via OD 1.01 CODCatalog::WritePen() method. */
	LOGPEN* ReadPen(CArchive& ar);
	//@cmember
	/* Reads a vertex array saved via OD 1.01 
	   CODCatalog::WriteVertices() method. */
	void ReadVertices(CArchive& in, CPoint*& points, int& nCount);
	//@cmember
	/* Reads a transformer saved via OD 1.01 
	   CODCatalog::WriteTransformer() method. */
	CODTransform* ReadTransformer(CArchive& ar);

	//@cmember
	/* Reads a bitmap saved in OD 1.01 and returns a handle. */
	HBITMAP ReadHBitmap(CArchive& ar, CDC* pDC);
	//@cmember
	/* Returns a bitmap given serialized DIB data. */
	HBITMAP HBitmapFromDIB(char HUGE* pDIB, CDC* pDC);
	//@cmember
	/* Determines bitmap palette size given color depth 
	   and serialized palette size (bytes). */
	UINT GetBmpPaletteSize(UINT nBitsPerPixel, UINT nSize = sizeof(RGBQUAD));
	//@cmember
	/* Determines bitmap palette size given a pointer to its header structure. */
	UINT GetBmpPaletteSize(BITMAPINFOHEADER* pHeader);

protected:
	//@cmember
	/* Maps object tags assigned in CArchive::WriteObject() to class information. */
	CMap<DWORD,DWORD,LPODSYMCONVCLASS,LPODSYMCONVCLASS> m_mapClass;
	//@cmember
	/* Maps object tags assigned in CArchive::WriteObject() to object instances. */
	CMap<DWORD,DWORD,CODComponent*,CODComponent*> m_mapLoad;

	//@cmember
	/* Count of mapped components. */
	int m_nMapCount;

	//@cmember
	/* Pointer to diagram model to contain converted components. */
	CODModel* m_pModel;

	//@cmember
	/* The list of components (components are AddRef()'d, 
	   then Release()'ed in the destructor). */
	CList<CODComponent*,CODComponent*> m_listComponents;
};

//@mfunc Returns an informational message describing the exception.
//@rdesc String containing the message.
inline CString CODConverterException::GetMessage() const
{
	return m_strMessage;
}

//@mfunc Returns error code for the exception.
//@rdesc Error code.
inline CODConverterException::ErrorCode CODConverterException::GetErrorCode() const
{
	return m_nErrorCode;
}

//@mfunc | CODSymbolConverter | GetModel | Returns model to contain converted components.
//
//@syntax CODModel* CODSymbolConverter::GetModel();
//@syntax const CODModel* CODSymbolConverter::GetModel() const;
//
//@rdesc A pointer to the model.
inline CODModel* CODSymbolConverter::GetModel()
{
	return m_pModel;
}

inline const CODModel* CODSymbolConverter::GetModel() const
{
	return (const CODModel*) m_pModel;
}

//@mfunc Sets model to contain converted components.
//@rdesc void
//@parm Pointer to the model.
inline void CODSymbolConverter::SetModel(CODModel* pModel)
{
	m_pModel = pModel;
}

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODSYMBOLCONVERTER_H__
