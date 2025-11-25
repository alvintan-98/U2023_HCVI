#include "PolymorphVector.h"




CPolymorphVector::CPolymorphVector( const CPolymorphVector &x )
{
	*this = x;
}

CPolymorphVector& CPolymorphVector::operator=( const CPolymorphVector &x )
{
	resize( x.size(), 0 );

	iterator i = begin();
	const_iterator j = x.begin();

	for ( ;  i != end();  i++, j++ )
	{
		if ( *j )
			*i = (*j)->clone();
	}

	return *this;
}

CPolymorphVector::~CPolymorphVector()
{
	clear();
}

void CPolymorphVector::clear()
{
	for ( const_iterator i = begin();  i != end();  i++ )
	{
		if ( *i )
			delete (*i);
	}

	VecSelfRepl::clear();
}

void CPolymorphVector::push_back( const CSelfReplicator &x )
{
	VecSelfRepl::push_back( x.clone() );
}

size_t CPolymorphVector::size() const
{
	return VecSelfRepl::size();
}
