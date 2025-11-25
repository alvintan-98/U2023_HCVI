// TesterAPIWrap.h: interface for the CTesterAPIWrap class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_TESTERAPIWRAP_H__34F1912D_BC25_43E3_9BF0_7664E961E7F8__INCLUDED_)
#define AFX_TESTERAPIWRAP_H__34F1912D_BC25_43E3_9BF0_7664E961E7F8__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "Rf16APIWrap.h"
#include "OviAPIWrap.h"

class CTesterAPIWrap :	protected CRf16APIWrap,
						protected COviAPIWrap
{
public:
	CTesterAPIWrap();
	virtual ~CTesterAPIWrap();

	void AddAPItoMap( CAPIMap &apimap );
};

#endif // !defined(AFX_TESTERAPIWRAP_H__34F1912D_BC25_43E3_9BF0_7664E961E7F8__INCLUDED_)
