#if _MSC_VER > 1000
#pragma once
#endif
#ifndef SPARAMS_H
#define SPARAMS_H
//#pragma message( "SParams.h" )

#include "NtwkParams.h"
class CTparams;

class CSparams : public CNtwkParams
{
public:
	CSparams() {}
	CSparams( const float data[8] ) : CNtwkParams(data) {}
	CSparams( const CSparams &x );
	virtual ~CSparams() {}

	CSparams& operator=( const CSparams &x );
};

#endif // SPARAMS_H
