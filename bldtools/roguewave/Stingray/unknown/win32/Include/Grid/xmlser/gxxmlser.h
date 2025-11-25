// gxxmlser.h

#ifndef _GX_XMLSER_
#define _GX_XMLSER_

// Common Library includes
// If Grid is a DLL, then CMN must be a DLL
#ifdef _GXDLL
	#ifndef _SFLDLL
		#define _SFLDLL
	#endif
#endif // _GXDLL

// version info
#define _SFLNOMSG
#include "Foundation\SflCommon.h"

#ifdef WIN32
#include "foundation\SflDef.h"
#endif

#include <foundation\XMLSerialize.h>

using namespace stingray::foundation;

#include "grid\gxoleusr.h"

using namespace stingray::foundation;

class CGXDataFTR : public CXMLSerializeImp
{
public:
	CGXDataFTR(CGXData*& data, LPCTSTR strElementType = _T("GridData"))
		: CXMLSerializeImp(strElementType), m_ptrObj(data){};

	virtual void XMLSerialize(SECXMLArchive& ar);

	SEC_XML_DYNCREATE_OBJECT(CGXData)
};

class CGXPrintDeviceFTR : public CXMLSerializeImp
{
public:
	CGXPrintDeviceFTR(CGXPrintDevice*& dev, LPCTSTR strElementType = _T("PrintDeviceInfo"))
		: CXMLSerializeImp(strElementType), m_ptrObj(dev){};

	virtual void XMLSerialize(SECXMLArchive& ar);

	SEC_XML_DYNCREATE_OBJECT(CGXPrintDevice)

};

class CGXPropertiesFTR : public CXMLSerializeImp
{
public:
	CGXPropertiesFTR(CGXProperties*& prop, LPCTSTR strElementType = _T("GridProperties"))
		: CXMLSerializeImp(strElementType), m_ptrObj(prop){};

	virtual void XMLSerialize(SECXMLArchive& ar);

	SEC_XML_DYNCREATE_OBJECT(CGXProperties)


};

class CGXRangeFTR : public CXMLSerializeImp
{
public:
	CGXRangeFTR(CGXRange*& pRange, LPCTSTR strElementType = _T("GridRange"))
		: CXMLSerializeImp(strElementType), m_ptrObj(pRange){int n =0;};

	virtual void XMLSerialize(SECXMLArchive& ar);

	SEC_XML_DYNCREATE_OBJECT(CGXRange)

};


class CGXStyleFTR : public CXMLSerializeImp
{
public:
	CGXStyleFTR(CGXStyle*& style, LPCTSTR strElementType = _T("GridStyle"))
		: CXMLSerializeImp(strElementType), m_ptrObj(style){};

	virtual void XMLSerialize(SECXMLArchive& ar);

	SEC_XML_DYNCREATE_OBJECT(CGXStyle)
};

class CGXStylesMapFTR : public CXMLSerializeImp
{
public:
	CGXStylesMapFTR(CGXStylesMap*& stylesMap, LPCTSTR strElementType = _T("GridStylesMap"))
		: CXMLSerializeImp(strElementType), m_ptrObj(stylesMap){};

	virtual void XMLSerialize(SECXMLArchive& ar);

	SEC_XML_DYNCREATE_OBJECT(CGXStylesMap)


};


class CGXGridParamFTR : public CXMLSerializeImp
{
public:
	CGXGridParamFTR(CGXGridParam*& gridParam, LPCTSTR strElementType = _T("GridParam"))
		: CXMLSerializeImp(strElementType), m_ptrObj(gridParam){};

	virtual void XMLSerialize(SECXMLArchive& ar);

	SEC_XML_DYNCREATE_OBJECT(CGXGridParam)

};

class CGXBrushFTR : public CXMLSerializeImp
{
public:
	CGXBrushFTR(CGXBrush& lb, LPCTSTR strElementType = _T("GXBRUSH"))
		: CXMLSerializeImp(strElementType), m_lb(lb){};

	virtual void XMLSerialize(SECXMLArchive& ar);

protected:
	CGXBrush& m_lb;
};

class CGXFontFTR : public CXMLSerializeImp
{
public:
	CGXFontFTR(CGXFont*& pFont, LPCTSTR strElementType = _T("GXFONT"))
		: CXMLSerializeImp(strElementType), m_ptrObj(pFont){};

	virtual void XMLSerialize(SECXMLArchive& ar);

	SEC_XML_DYNCREATE_OBJECT(CGXFont)

};

class CGXCollMapDWordToLongFTR : public CXMLSerializeImp
{
public:
	CGXCollMapDWordToLongFTR(CGXCollMapDWordToLong*& pMap, LPCTSTR strElementType = _T("HASH_TABLE"))
		: CXMLSerializeImp(strElementType), m_ptrObj(pMap){};

	virtual void XMLSerialize(SECXMLArchive& ar);

	SEC_XML_DYNCREATE_OBJECT(CGXCollMapDWordToLong)

};

class CGXUserPropertyInfoFTR : public CXMLSerializeImp
{
public:
	CGXUserPropertyInfoFTR(CGXProperties::UserPropertyInfo*& pInfo, LPCTSTR strElementType = _T("UserPropertyInfo"))
		: CXMLSerializeImp(strElementType), m_ptrObj(pInfo){};

	virtual void XMLSerialize(SECXMLArchive& ar);

	SEC_XML_DYNCREATE_OBJECT(CGXProperties::UserPropertyInfo)

};

class CGXAbstractUserAttributeFTR : public CXMLSerializeImp
{
public:
	CGXAbstractUserAttributeFTR(CGXAbstractUserAttribute*& pUA, LPCTSTR strElementType = _T("AbstractUserAttribute"))
		: CXMLSerializeImp(strElementType), m_ptrObj(pUA){};

	virtual void XMLSerialize(SECXMLArchive& ar);

	BEGIN_SEC_XMLFORMATTERMAP(CGXAbstractUserAttributeFTR)
		XMLFORMATTERMAP_ADDENTRY(CGXAbstractUserAttribute, CGXAbstractUserAttributeFTR)
	END_SEC_XMLFORMATTERMAP()

	SEC_XML_DYNCREATE_OBJECT(CGXAbstractUserAttribute)
};

class CGXUserAttributeFTR : public CGXAbstractUserAttributeFTR
{
public:
	CGXUserAttributeFTR(CGXUserAttribute*& pUA, LPCTSTR strElementType = _T("UserAttribute"))
		: CGXAbstractUserAttributeFTR((CGXAbstractUserAttribute*&)pUA, strElementType), m_ptrObj(pUA){};

	virtual void XMLSerialize(SECXMLArchive& ar);

	BEGIN_SEC_XMLFORMATTERMAP(CGXUserAttributeFTR)
		XMLFORMATTERMAP_ADDENTRY(CGXUserAttribute, CGXUserAttributeFTR)
	END_SEC_XMLFORMATTERMAP()

	SEC_XML_DYNCREATE_OBJECT(CGXUserAttribute)

};

class CGXEllipseUserAttributeFTR : public CGXAbstractUserAttributeFTR
{
public:
	CGXEllipseUserAttributeFTR(CGXEllipseUserAttribute*& pUA, LPCTSTR strElementType = _T("EllipseUserAttribute"))
		: CGXAbstractUserAttributeFTR((CGXAbstractUserAttribute*&)pUA, strElementType), m_ptrObj(pUA){};

	virtual void XMLSerialize(SECXMLArchive& ar);

	BEGIN_SEC_XMLFORMATTERMAP(CGXEllipseUserAttributeFTR)
		XMLFORMATTERMAP_ADDENTRY(CGXEllipseUserAttribute, CGXEllipseUserAttributeFTR)
	END_SEC_XMLFORMATTERMAP()

	SEC_XML_DYNCREATE_OBJECT(CGXEllipseUserAttribute)
};

class CGXOleVarUserAttributeFTR : public CGXAbstractUserAttributeFTR
{
public:
	CGXOleVarUserAttributeFTR(CGXOleVarUserAttribute*& pUA, LPCTSTR strElementType = _T("OleVarUserAttribute"))
		: CGXAbstractUserAttributeFTR((CGXAbstractUserAttribute*&)pUA, strElementType), m_ptrObj(pUA){};

	virtual void XMLSerialize(SECXMLArchive& ar);

	BEGIN_SEC_XMLFORMATTERMAP(CGXOleVarUserAttributeFTR)
		XMLFORMATTERMAP_ADDENTRY(CGXOleVarUserAttribute, CGXOleVarUserAttributeFTR)
	END_SEC_XMLFORMATTERMAP()

	SEC_XML_DYNCREATE_OBJECT(CGXOleVarUserAttribute)

};

class CGXDelayedRangeFTR : public CXMLSerializeImp
{
public:
	CGXDelayedRangeFTR(CGXDelayedRange*& pDelRang, LPCTSTR strElementType = _T("DelayedRange"))
		: CXMLSerializeImp(strElementType), m_ptrObj(pDelRang){};

	virtual void XMLSerialize(SECXMLArchive& ar);

	BEGIN_SEC_XMLFORMATTERMAP(CGXDelayedRangeFTR)
		XMLFORMATTERMAP_ADDENTRY(CGXDelayedRange, CGXDelayedRangeFTR)
	END_SEC_XMLFORMATTERMAP()

	SEC_XML_DYNCREATE_OBJECT(CGXDelayedRange)

};

// replace escape sequences with XML compatible chars
class CStringXMLCompatibleFTR : public CXMLSerializeImp
{
public:
	CStringXMLCompatibleFTR(CString*& pString, LPCTSTR lpszOrig = _T("\r\n\t"), LPCTSTR lpszWrite = _T("RNT"), LPCTSTR strElementType = _T("XMLCompatibleString"))
		: CXMLSerializeImp(strElementType), m_ptrObj(pString), m_strOrig(lpszOrig), m_strWrite(lpszWrite){};

	virtual void XMLSerialize(SECXMLArchive& ar);

	SEC_XML_DYNCREATE_OBJECT(CString)

	CString m_strOrig;
	CString m_strWrite;
};

class CInt64FTR : public CXMLSerializeImp
{
public:
	CInt64FTR(__int64& iVal, LPCTSTR strElementType = _T("Int64"))
		: CXMLSerializeImp(strElementType), m_iVal(iVal){};

	virtual void XMLSerialize(SECXMLArchive& ar);

	__int64& m_iVal;
};

#endif //_GX_XMLSER_