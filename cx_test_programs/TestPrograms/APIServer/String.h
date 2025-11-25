// Str.h: interface for the CStr class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_STRING_H__DAA23EB8_DCF7_46C3_BEA4_E22F7DC6F87C__INCLUDED_)
#define AFX_STRING_H__DAA23EB8_DCF7_46C3_BEA4_E22F7DC6F87C__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CStr  
{
	char *m_str;

public:
	CStr();
	CStr( const CStr& str );
	CStr( const char *str );
	~CStr();

	CStr& operator=( const CStr& str );
	bool operator<( const CStr& str ) const;

	const char *GetBuf() const {return m_str;}

	static const char *NextWord( char *str );
};

#endif // !defined(AFX_STRING_H__DAA23EB8_DCF7_46C3_BEA4_E22F7DC6F87C__INCLUDED_)
