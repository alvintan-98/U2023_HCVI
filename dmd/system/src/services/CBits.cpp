//*******************************************************************
//
// Revision Information:
// $Revision: 9 $
// $Date: 2/25/03 4:21p $
// $Author: Cko $
//
//*******************************************************************
//
//	$Workfile: CBits.cpp $
//
//-------------------------------------------------------------------
//
// Copyright (C) 2002 Credence Systems Corporation
//
// Version: 1.0
// 
// Date:	Feb, 20, 2003
//
// Author: Charles Ko
//
// Description: This class hold the collection of bits. It provides
// some operator overload functions.
//             
// Nov 19 2002  Cko		Create

#include <iomanip>
#include <ostream>
#include "CBits.h"

using namespace std;

// Default constructor
//
//##ModelId=3DE1A162031A
CSCBits::CSCBits()
{
	m_pElem = NULL;
	m_ElemNo= 0;
}

// constructor
//
//##ModelId=3DE1A1620324
CSCBits::CSCBits(int param_in )
{
	m_ElemNo = param_in;
	m_pElem  = new CBitsElem[m_ElemNo];
	init();
}

// cpy constructor
//
//##ModelId=3DE1A162032E
CSCBits::CSCBits(const CSCBits &param_in )
{
	
	m_ElemNo = param_in.m_ElemNo;
	m_pElem  = new CBitsElem[m_ElemNo];
	for( int i=0; i < param_in.m_ElemNo; i++ ){
		m_pElem[i] = param_in.m_pElem[i];
	}	
}

// destructor
//
//##ModelId=3DE1A1620338
CSCBits::~CSCBits()
{
	delete []m_pElem;	
}


//##ModelId=3DE1A162037E
void CSCBits::init(void)
{
	for( int i=0; i < m_ElemNo; i++ ){
		m_pElem[i] = false;
	}
}

// = operator overloading
//
//##ModelId=3DE1A162033A
CSCBits& CSCBits::operator=(const CSCBits& param_in)
{
	if( &param_in != this )	{	
		if( m_pElem )
			delete m_pElem;
		m_pElem = new CBitsElem[param_in.m_ElemNo];
		m_ElemNo= param_in.m_ElemNo;

		for( int i=0; (i < m_ElemNo && i < param_in.m_ElemNo ) ; i++ ) {
			assign(i, param_in.m_pElem[i] );
		}
	}				
	return *this;
} 

// [] operator overloading
//
//##ModelId=3DE1A1620342
CBitsElem& CSCBits::operator[](const int position )
{
	static CBitsElem outBoundary = false;
	if( position <= m_ElemNo )
	{
		return( m_pElem[position] );
	} else {
		return outBoundary;
	}
}


//##ModelId=3DE1A1620360
bool CSCBits::assign(const int position, const CBitsElem value_in )
{
	if( position <= m_ElemNo)
	{
		m_pElem[position] = value_in;
	}else{
		return false;
	}
	return true;
}

// ~ operator overloading
//
//##ModelId=3DE1A16203C5
CSCBits CSCBits::operator~() const
{
	CSCBits ret(m_ElemNo);
	for( int i=0; i < m_ElemNo; i++ ){
		ret.m_pElem[i] = !m_pElem[i];
	}
	ret.m_ElemNo = m_ElemNo;
	return ret;
}

// & operator overloading
//
//##ModelId=3DE1A16203CF
CSCBits CSCBits::operator&(const CSCBits &rhs)
{
	CSCBits ret(rhs.m_ElemNo);
	if( m_ElemNo != rhs.m_ElemNo ){
		return ret;
	}
	for( int i=0; i < m_ElemNo; i++ ) {
		ret.m_pElem[i] = m_pElem[i] & rhs.m_pElem[i];
	}
	return( ret );
}

// | operator overloading
//
CSCBits CSCBits::operator |(const CSCBits &rhs)
{
	CSCBits ret(rhs.m_ElemNo);
	if( m_ElemNo != rhs.m_ElemNo ){
		return ret;
	}
	for( int i=0; i < m_ElemNo; i++ ) {
		ret.m_pElem[i] = m_pElem[i] | rhs.m_pElem[i];
	}
	return( ret );
}

// operator overloading
//
CSCBits CSCBits::operator ^(const CSCBits &rhs)
{
	CSCBits ret(rhs.m_ElemNo);
	if( m_ElemNo != rhs.m_ElemNo ){
		return ret;
	}
	for( int i=0; i < m_ElemNo; i++ ) {
		ret.m_pElem[i] = m_pElem[i] ^ rhs.m_pElem[i];
	}
	return( ret );
}

// << operator overloading
//
//##ModelId=3DE1A1630036
CSCBits CSCBits::operator <<(const int shiftPos )
{
	CSCBits ret(m_ElemNo);
	ret.reSetAll();
	int j= shiftPos;
	for( int i=0; i < (m_ElemNo-shiftPos); i++, j++ ) {
		ret.m_pElem[i] = m_pElem[j];
	}
	return( ret );

}

// >> operator overloading
//
CSCBits CSCBits::operator >>(const int shiftPos )
{
	
	CSCBits ret(m_ElemNo);
	ret.reSetAll();
	int j= m_ElemNo-1 - shiftPos;
	for( int i=(m_ElemNo-1); j >= 0; i--, j-- ) {
		ret.m_pElem[i] = m_pElem[j];
	}
	return( ret );	
}

// == operator overloading
//
bool CSCBits::operator ==(const CSCBits& rhs )
{
	if( m_ElemNo != rhs.m_ElemNo )
		return false;
	for( int i=0; i < m_ElemNo; i++ ){
		if(m_pElem[i] != rhs.m_pElem[i] ){
			return false;
		}
	}
	return true;
}


// != operator overloading
//
bool CSCBits::operator !=(const CSCBits& rhs)
{
	return( !operator==(rhs) );
}


//##ModelId=3DE1A1620375
void CSCBits::reSetAll()
{
	for(int i=0; i < m_ElemNo; i++ )
		m_pElem[i]= false;
}


//##ModelId=3DE1A162039C
bool CSCBits::setData( csc :: UINT32 value_in )
{
	//if( m_ElemNo < 32 )
	//	return false;
	csc:: UINT32 checkValue=0;
	for( int i=0; i < m_ElemNo; i++ )
	{
		checkValue = 1 << i;
		if(( value_in & checkValue)!= 0 )
			assign( i, true);
		else
			assign( i, false);
	}	
	return true;
}

