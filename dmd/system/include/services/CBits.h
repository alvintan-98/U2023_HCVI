//*******************************************************************
//
// Revision Information:
// $Revision: 8 $
// $Date: 2/25/03 4:24p $
// $Author: Cko $
//
//*******************************************************************
//
//	$Workfile: CBits.h $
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

#ifndef CSC_BITS_H
#define CSC_BITS_H

#include "CSCBasicTypes.h"
#include <iostream>
#include <fstream>
class CSCBits;


//##ModelId=3DE1A16201A7
typedef bool CBitsElem;

//##ModelId=3DE1A1620189
class CSCBits
{
public:
    //##ModelId=3DE1A162031A
	CSCBits();
    //##ModelId=3DE1A1620324
	CSCBits( int param_in );
    //##ModelId=3DE1A162032E
	CSCBits( const CSCBits &param_in );
    //##ModelId=3DE1A1620338
	virtual ~CSCBits();
    //##ModelId=3DE1A162033A
	CSCBits& operator=(const CSCBits& rhs); // whole assignment

	//Access to element
    //##ModelId=3DE1A1620342
	CBitsElem& operator[](const int position );
    //##ModelId=3DE1A162034D
    //##ModelId=3DE1A1620360
	bool assign( const int position, const CBitsElem value);
    //##ModelId=3DE1A1620374
    //##ModelId=3DE1A1620375
	void reSetAll();
    //##ModelId=3DE1A1620376
    //##ModelId=3DE1A162037E
	void init(void);


    //##ModelId=3DE1A162039C
	bool setData( csc:: UINT32 value_in );


	//operators
    //##ModelId=3DE1A16203C5
	CSCBits operator~() const;             //Bit wise inverse
    //##ModelId=3DE1A16203CF
	CSCBits operator& ( const CSCBits & rhs ); // Bit wise AND
    //##ModelId=3DE1A16203D8
	CSCBits operator| ( const CSCBits & rhs ); // Bit wise OR
    //##ModelId=3DE1A16203E2
	CSCBits operator^ ( const CSCBits & rhs ); // Bit wise XOR

    //##ModelId=3DE1A1630004
	CSCBits operator << ( const int shiftPos );
    //##ModelId=3DE1A163000F
	CSCBits operator >> ( const int shiftPos );

	//compare
    //##ModelId=3DE1A1630019
	bool operator==( const CSCBits &rhs );
    //##ModelId=3DE1A1630023
	bool operator!=( const CSCBits &rhs );

    //##ModelId=3DE1A1630036
	friend std::ostream& operator <<(std::ostream& os, const CSCBits &param_in);



protected:
    //##ModelId=3F33F4860068
	CBitsElem *m_pElem;
    //##ModelId=3DE1A1620310
	int  m_ElemNo;

};

#endif
