#if _MSC_VER > 1000
#pragma once
#endif
#ifndef TPARAMS_H
#define TPARAMS_H
//#pragma message( "TParams.h" )

#include "NtwkParams.h"
class CSparams;

class CTparams : public CNtwkParams  
{
public:
	CTparams() {}
	CTparams( const float data[8] ) : CNtwkParams(data) {}
	CTparams( const CTparams &x );
	virtual ~CTparams() {}

	CTparams& operator=( const CTparams &x );
};

#endif // TPARAMS_H
