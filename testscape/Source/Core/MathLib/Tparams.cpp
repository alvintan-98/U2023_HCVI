#include "Tparams.h"


CTparams::CTparams( const CTparams &x )
{
	*this = x;
}

CTparams& CTparams::operator=( const CTparams &x )
{
	CNtwkParams::operator=( x );
	return *this;
}

