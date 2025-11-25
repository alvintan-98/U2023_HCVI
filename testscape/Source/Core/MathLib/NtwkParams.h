#if _MSC_VER > 1000
#pragma once
#endif
#ifndef NTWKPARAMS_H
#define NTWKPARAMS_H
//#pragma message( "NtwkParams.h" )

#include "CComplex.h"
#include "TMatrix.h"

typedef CMatrix<CComplex> CMatrixC;
typedef CVector<CComplex> CVectorC;

// 2-port RF network parameters matrix
class CNtwkParams : public CMatrixC  
{
public:
	CNtwkParams();
	CNtwkParams( const float data[8] );
	CNtwkParams( const CComplex& z11, const CComplex& z12, const CComplex& z21, const CComplex& z22 );
	CNtwkParams( const CNtwkParams &x );
	virtual ~CNtwkParams() {}

	CNtwkParams& operator=( const CNtwkParams &x );

};

#endif // NTWKPARAMS_H
