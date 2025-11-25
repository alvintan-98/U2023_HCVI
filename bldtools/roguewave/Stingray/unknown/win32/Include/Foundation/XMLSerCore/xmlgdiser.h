/////////////////////////////////////////////////////////////////////////////
// XMLGDISer.h : MFC GDI Formatters
//
// Stingray Foundation Library
// Copyright (C) 2000 RogueWave Software Inc,
// All rights reserved.
//
// Authors:      Praveen Ramesh and Prakash Surendra
// Description:  XML Formatters for the MFC GDI classes
//

#ifndef __SFL_XMLGDIFTRS_H__
#define __SFL_XMLGDIFTRS_H__

#include <foundation\XMLSerCore\xmlarch.h>

namespace stingray {
	namespace foundation {


///////////////////////////////////////////////////////////////////////////
//@doc CBrushFTR
//
//@mfunc | CBrushFTR | CBrushFTR | Constructor. 
//@parm LOGBRUSH& | lb | Reference to a LOGBRUSH.
//@parm LPCTSTR | strTag = _T("Brush") | XML tagname for the CBrush.
//
//@class CBrushFTR | CBrushFTR is the XML formatter for the MFC CBrush class. Implementations of XMLSerialize() that
// attempt to serialize a CBrush, should create an instance of the CBrushFTR class, initialize it with the LOGBRUSH object
// attached to the CBrush and then pass the formatter to the SECXMLArchive::Read/Write method. 
//
// See Also <c SECXMLArchive> and <c CXMLSerializeImp>
//
//@base public | CXMLSerializeImp
//
//@comm Getting a LOGBRUSH instead of a CBrush, since while storing the CBrush contents could contain application
// specifics (like lbHatch pointing to a packed DIB) that are not meant to be persisted, and while reading
// there might be insufficient information to create a CBrush out of the persisted information.
//
class CBrushFTR : public CXMLSerializeImp
{
public:
	//@cmember
	/* Constructor.*/
	CBrushFTR(LOGBRUSH& lb, LPCTSTR strElementType = _T("Brush"))
		: CXMLSerializeImp(strElementType), m_lb(lb)	{ };

	virtual void XMLSerialize(SECXMLArchive& ar);

protected:
	LOGBRUSH& m_lb;
};



///////////////////////////////////////////////////////////////////////////
//@doc CPenFTR
//
//@mfunc | CPenFTR | CPenFTR | Constructor. 
//@parm LOGPEN& | lopn | Reference to a LOGPEN.
//@parm LPCTSTR | strTag = _T("Pen") | XML tagname for the CPen.
//
//@class CPenFTR | CPenFTR is the XML formatter for the MFC CPen class. Implementations of XMLSerialize() that
// attempt to serialize a CPen, should create an instance of the CPenFTR class, initialize it with the LOGPEN object
// attached to the CPen and then pass the formatter to the SECXMLArchive::Read/Write method. 
//
// See Also <c SECXMLArchive> and <c CXMLSerializeImp>
//
//@base public | CXMLSerializeImp
//
//@comm The formatter references a LOGPEN instead of a CPen, since while storing the CPen contents could contain application
// specifics that are not meant to be persisted, and while reading there might be insufficient information to
// create a CPen out of the persisted information.
//
class CPenFTR : public CXMLSerializeImp
{
public:
	//@cmember
	/* Constructor.*/
	CPenFTR(LOGPEN& lopn, LPCTSTR strElementType = _T("Pen"))
		: CXMLSerializeImp(strElementType), m_lopn(lopn)	{ };

	virtual void XMLSerialize(SECXMLArchive& ar);

protected:
	LOGPEN& m_lopn;
};


///////////////////////////////////////////////////////////////////////////
//@doc CFontFTR
//
//@mfunc | CFontFTR | CFontFTR | Constructor. 
//@parm LOGFONT& | lf | Reference to a LOGFONT.
//@parm LPCTSTR | strTag = _T("Font") | XML tagname for the CFont.
//
//@class CFontFTR | CFontFTR is the XML formatter for the MFC CFont class. Implementations of XMLSerialize() that
// attempt to serialize a CFont, should create an instance of the CFontFTR class, initialize it with the LOGFONT object
// attached to the CFont and then pass the formatter to the SECXMLArchive::Read/Write method. 
//
// See Also <c SECXMLArchive> and <c CXMLSerializeImp>
//
//@base public | CXMLSerializeImp
//
//@comm The formatter references a LOGFONT instead of a CFont, since while storing the CFont contents could contain application
// specifics that are not meant to be persisted, and while reading there might be insufficient information to
// create a CFont out of the persisted information.
//
class CFontFTR : public CXMLSerializeImp
{
public:
	//@cmember
	/* Constructor.*/
	CFontFTR(LOGFONT& lf, LPCTSTR strElementType = _T("Font"))
		: CXMLSerializeImp(strElementType), m_lf(lf)	{ };

	virtual void XMLSerialize(SECXMLArchive& ar);

protected:
	LOGFONT& m_lf;
};

}; // namespace stingray::foundation
}; // namespace stingray

#endif //__SFL_XMLGDIFTRS_H__