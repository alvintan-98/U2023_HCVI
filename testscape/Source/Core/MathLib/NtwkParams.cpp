#include "NtwkParams.h"

CNtwkParams::CNtwkParams()
{
	CVectorC v;
	
	v.push_back( CComplex() );
	v.push_back( CComplex() );
	RappendCol( v );
	RappendCol( v );
}

CNtwkParams::CNtwkParams( const float data[8] )
{
	CVectorC column;

	column.push_back( CComplex(data[0], data[1]) );
	column.push_back( CComplex(data[4], data[5]) );
	RappendCol( column );	// z11, z21 column

	column.clear();
	column.push_back( CComplex(data[2], data[3]) );
	column.push_back( CComplex(data[6], data[7]) );
	RappendCol( column );	// z12, z22 column
}

CNtwkParams::CNtwkParams( const CComplex& z11, const CComplex& z12, const CComplex& z21, const CComplex& z22 )
{
	CVectorC column;

	column.push_back( z11 );
	column.push_back( z21 );
	RappendCol( column );	// z11, z21 column

	column.clear();
	column.push_back( z12 );
	column.push_back( z22 );
	RappendCol( column );	// z12, z22 column
}

CNtwkParams::CNtwkParams( const CNtwkParams &x )
{
	*this = x;
}

CNtwkParams& CNtwkParams::operator=( const CNtwkParams &x )
{
	CMatrixC::operator=( x );
	return *this;
}

