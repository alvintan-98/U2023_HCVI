#include "Sparams.h"


CSparams::CSparams( const CSparams &x )
{
	*this = x;
}

CSparams& CSparams::operator=( const CSparams &x )
{
	CNtwkParams::operator=( x );
	return *this;
}

