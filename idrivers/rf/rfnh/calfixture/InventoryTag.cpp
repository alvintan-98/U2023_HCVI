#include "InventoryTag.h"


CInventoryTag::CInventoryTag( const string &name, const string &PN, const string &ver )
{
	m_strName = name;
	m_strPN = PN;
	m_strVer = ver;
}


CInventoryTag& CInventoryTag::operator=( const CInventoryTag& x )
{
	m_strName = x.m_strName;
	m_strPN = x.m_strPN;
	m_strVer = x.m_strVer;
	m_strRev = x.m_strRev;
	m_strSN = x.m_strSN;
	return *this;
}

void CInventoryTag::SetName( const string &x )
{
	m_strName = x;
}

void CInventoryTag::SetPN( const string &x )
{
	m_strPN = x;
}

void CInventoryTag::SetVer( const string &x )
{
	m_strVer = x;
}

void CInventoryTag::SetRev( const string &x )
{
	m_strRev = x;
}

void CInventoryTag::SetSN( const string &x )
{
	m_strSN = x;
}

bool CInventoryTag::operator==( const CInventoryTag& x ) const
{
	if ( !GetName().empty()  &&  !x.GetName().empty()  &&  GetName() != x.GetName() )
		return false;

	if ( !GetPN().empty()  &&  !x.GetPN().empty()  &&  GetPN() != x.GetPN() )
		return false;

	if ( !GetVer().empty()  &&  !x.GetVer().empty()  &&  GetVer() != x.GetVer() )
		return false;

	if ( !GetRev().empty()  &&  !x.GetRev().empty()  &&  GetRev() != x.GetRev() )
		return false;

	if ( !GetSN().empty()  &&  !x.GetSN().empty()  &&  GetSN() != x.GetSN() )
		return false;

	return true;
}

bool CInventoryTag::operator!=( const CInventoryTag& x ) const
{
	return !(operator==(x));
}

void CInventoryTag::clear()
{
	m_strName.erase();
	m_strPN.erase();
	m_strVer.erase();
	m_strRev.erase();
	m_strSN.erase();
}


CInventoryTag* CInventoryTagArray::find( const CInventoryTag &x ) const
{
	const_iterator i;

	for ( i = begin();  i != end() && static_cast<const CInventoryTag*>(*i)->operator!=(x);  i++ );

	if ( i != end() )
		return static_cast<CInventoryTag*>(*i);
	else
		return 0;
}


CInventoryTag* CInventoryTagArray::FindByName( const string &name ) const
{
	const_iterator i;

	for ( i = begin();  i != end();  i++ )
	{
		const string &nm = static_cast<CInventoryTag*>(*i)->GetName();
		if ( nm.find(name) != nm.npos )
			break;
	}

	if ( i != end() )
		return static_cast<CInventoryTag*>(*i);
	else
		return 0;
}


CInventoryTag* CInventoryTagArray::FindByEEPROM( const CInventoryTag &x ) const
{
	const_iterator i;
	CInventoryTag a, b(x);
	b.SetName(string());

	for ( i = begin();  i != end();  i++ )
	{
		const CInventoryTag *pIT = static_cast<CInventoryTag*>(*i);

		if ( pIT->GetName().empty() )
		{
			if ( *pIT == b ) break;
		} else
		{
			a = CInventoryTag(*pIT);
			a.SetName(string());
			if ( a == b ) break;
		}
	}

	if ( i != end() )
		return static_cast<CInventoryTag*>(*i);
	else
		return 0;
}
