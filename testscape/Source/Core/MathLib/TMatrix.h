#if _MSC_VER > 1000
#pragma once
#endif
#ifndef TMATRIX_H
#define TMATRIX_H
//#pragma message( "TMatrix.h" )

#include <vector>
using std::vector;
#include "ExcpMath.h"

template <class T> class CVector : public vector<T>
{
public:
	typedef T element_type;

	CVector() {}
	CVector( const CVector &x )
	{
		*this = x;
	}
	virtual ~CVector() {}

	CVector& operator=( const CVector &x )
	{
		vector<T>::operator=( x );
		return *this;
	}
};


template <class T> class CMatrix : private vector< CVector<T> >
{
public:
	typedef T element_type;
	typedef CVector<T> vector_type;

	CMatrix() {}
	CMatrix( const CMatrix &x )
	{
		*this = x;
	}
	virtual ~CMatrix() {}

	CMatrix& operator=( const CMatrix &x )
	{
		vector<vector_type>::operator=( x );
		return *this;
	}

	CMatrix operator*( const CMatrix& x ) const
	{
		// In order for matrix multiplication to be defined, the dimensions of the matrices must satisfy:
		// (n x m)(m x p) = (n x p), where (a x b) denotes a matrix with 'a' rows and 'b' columns.
		if ( !this->size()  ||  !x.size()  ||  this->size() != x[0].size() )
			throw CExcpMath( CExcpMath::eMatrixDim );

		CMatrix res;
		unsigned int	n = (*this)[0].size(),
						p = x.size();

		for ( unsigned int c = 0;  c < p;  c++ )
		{
			vector_type col;

			for ( unsigned int r = 0;  r < n;  r++ )
				col.push_back( (*this)[0][r] * x[c][0]  +  (*this)[1][r] * x[c][1] );

			res.RappendCol( col );
		}

		return res;
	}

	unsigned int GetNcols() const {return this->size();}
	unsigned int GetNrows() const
	{
		if ( this->size() )
			return (*this)[0].size();
		else
			return 0;
	}

	T& GetElem( unsigned int row, unsigned int col )
	{
		if ( this->size() < col + 1  ||  (*this)[col].size() < row + 1 )
			throw CExcpMath( CExcpMath::eMatrixDim );

		return (*this)[col][row];
	}
	const T& GetElem( unsigned int row, unsigned int col ) const
	{
		return const_cast<CMatrix*>(this)->GetElem( row, col );
	}

	CMatrix& RappendCol( const vector_type &col )
	{
		if ( this->size()  &&  (*this)[0].size() != col.size() )
			throw CExcpMath( CExcpMath::eMatrixDim );

		this->push_back( col );
		return *this;
	}
};
#endif // TMATRIX_H
