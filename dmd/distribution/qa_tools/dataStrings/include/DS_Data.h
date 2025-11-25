//****************************************************************************
//
//   Revision Information:
//
//   $Revision: 3 $
//   $Date: 2/25/03 3:32p $
//   $Author: Dhoskin $
//
//****************************************************************************
//
//   $Workfile: $
//
//-----------------------------------------------------------------------------
//
//   Copyright(c) Credence Systems Inc., 2003
//
//   Version:        1.0
//
//   Date:           3/18/03
//
//   Author:         don hoskin
//
//   Description: Table used for flow control of unit tests for a class
//
//-----------------------------------------------------------------------------
#ifndef _H_DS_DATA
#define _H_DS_DATA

#define TEMP_DATA_SIZE 100

//##ModelId=3EA9AFB50034
class DS_Data
{
public: 
    //##ModelId=3EA9AFB603AB
	DS_Data();
    //##ModelId=3EA9AFB603AC
	DS_Data( const char *data );
    //##ModelId=3EA9AFB603AE
	DS_Data( const DS_Data& right );
    //##ModelId=3EA9AFB603B9
	~DS_Data();

    //##ModelId=3EA9AFB603BA
	void	clear();
    //##ModelId=3EA9AFB603BB
	void 	set( const char *data );
    //##ModelId=3EA9AFB603BD
	const char 	*get();
    //##ModelId=3EA9AFB603BE
	void	add( const char *data );
    //##ModelId=3EA9AFB603CA
	void	add( int data );
    //##ModelId=3EA9AFB603CC
	void	add( long data );
    //##ModelId=3EA9AFB603CE
	void 	add( float data );
    //##ModelId=3EA9AFB603D8
	void	add( double data );

private:
    //##ModelId=3EA9AFB603AA
	char *m_data;
};



#endif

       
