#if _MSC_VER > 1000
#pragma once
#endif
#ifndef POLYMORPH_VECTOR_H
#define POLYMORPH_VECTOR_H
#if defined(WIN32)
#pragma warning( disable: 4251 )
#endif

#include "TestExecApi.h"


class STI_UTIL_API CSelfReplicator
{
public:
	virtual ~CSelfReplicator() {}
	virtual CSelfReplicator* clone() const = 0;
};

#include <cstddef>
#include <vector>
typedef std::vector<CSelfReplicator*> VecSelfRepl;


class STI_UTIL_API CPolymorphVector : public VecSelfRepl
{
public:
	CPolymorphVector() {}
	CPolymorphVector( const CPolymorphVector &x );
	virtual ~CPolymorphVector();

	CPolymorphVector& operator=( const CPolymorphVector &x );

	void clear();
	void push_back( const CSelfReplicator &x );
	size_t size() const;
};

#endif // POLYMORPH_VECTOR_H
