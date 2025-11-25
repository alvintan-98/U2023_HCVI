// APIWrap.h: interface for the CAPIWrap class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_APIWRAP_H__86B69397_E04A_4E30_80A8_6B6D72756FE1__INCLUDED_)
#define AFX_APIWRAP_H__86B69397_E04A_4E30_80A8_6B6D72756FE1__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CAPIMap;

class CAPIWrap
{
public:
	CAPIWrap();
	virtual ~CAPIWrap();

	virtual void AddAPItoMap( CAPIMap &apimap ) = 0;
};

#endif // !defined(AFX_APIWRAP_H__86B69397_E04A_4E30_80A8_6B6D72756FE1__INCLUDED_)
