#ifndef _H_TF_CUT_INTERFACE
#define _H_TF_CUT_INTERFACE
//****************************************************************************
//
//   Revision Information:
//
//   $Revision: 20 $
//   $Date: 3/06/03 9:51a $
//   $Author: Hcai $
//
//****************************************************************************
//
//   $Workfile: CTestExecutive.cpp $
//
//-----------------------------------------------------------------------------
//
//   Copyright(c) Credence Systems Inc., 2003
//
//   Version:        
//
//   Date:           
//
//   Author:         
//
//   Description: 
//
//-----------------------------------------------------------------------------
#include "TF_Test.h"
#include "DS_Data.h"
class TF_Test;

//##ModelId=741706734113
class TF_CUTInterface
{
  public:
    //##ModelId=3E6F6A2C01E6
    TF_CUTInterface();
    
    //##ModelId=3E6F6A2C0236
    TF_CUTInterface(const TF_CUTInterface& right);

    //##ModelId=3EA9AFB7007D
    void	setTests( TF_Test *tests );

    //##ModelId=3E6F6A2C034F
    ~TF_CUTInterface();

    //##ModelId=3E6E73CD02CB
    bool 	runTest( int whichTest, DS_Data *data );
    //##ModelId=3E7BBFF70012
    int 	getNumTests();
    //##ModelId=3E7BBFF7001C
    const char *const getTestName( int whichTest );
    //##ModelId=40B25B4700BF
    TT_TEST_TYPE getTestType( int whichTest );

  private:
    //##ModelId=3E7BBFF603BE
    TF_Test *m_tests;
};



#endif 
