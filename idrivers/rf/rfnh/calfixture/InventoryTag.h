#if _MSC_VER > 1000
#pragma once
#endif
#ifndef RF16LIB_INVENTORYTAG_H
#define RF16LIB_INVENTORYTAG_H

#include "PolymorphVector.h"
#include <string>
using std::string;


class CInventoryTag : public CSelfReplicator
{
protected:
	string	m_strName;	// part name/description
	string	m_strPN;	// part number
	string	m_strVer;	// part version
	string	m_strRev;	// revision number
	string	m_strSN;	// part serial number

public:
	CInventoryTag( const string &name = "", const string &PN = "", const string &ver = "" );
	virtual ~CInventoryTag() {}
	CInventoryTag& operator=( const CInventoryTag& x );
	CSelfReplicator* clone() const {return new CInventoryTag(*this);}
	bool operator==( const CInventoryTag& x ) const;
	bool operator!=( const CInventoryTag& x ) const;

	void clear();

	void SetName( const string &x );
	const string& GetName() const {return m_strName;}

	void SetPN( const string &x );
	const string& GetPN() const {return m_strPN;}

	void SetVer( const string &x );
	const string& GetVer() const {return m_strVer;}

	void SetRev( const string &x );
	const string& GetRev() const {return m_strRev;}

	void SetSN( const string &x );
	const string& GetSN() const {return m_strSN;}

	bool ReadEEPROMHeader();
};


class CInventoryTagArray : public CPolymorphVector
{
public:
	virtual CInventoryTag* find( const CInventoryTag &x ) const;
	CInventoryTag* FindByEEPROM( const CInventoryTag &x ) const;
	CInventoryTag* FindByName( const string &name ) const;
};
#endif // RF16LIB_INVENTORYTAG_H
