#ifndef _H_TF_USER_INTERFACE
#define _H_TF_USER_INTERFACE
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
//   Version: 1.0       
//
//   Date: 3/19/03          
//
//   Author: dhoskin      
//
//   Description: unit test interface with the user
//
//-----------------------------------------------------------------------------
#include "TF_Controller.h"
#include "TF_Test.h"
class TF_Test;

//##ModelId=743611F34113
class TF_UserInterface
{
  public:
    //##ModelId=3E6F6A2B01B3
    TF_UserInterface();

    //##ModelId=3E6F6A2B0203
    TF_UserInterface(const TF_UserInterface& right);

    //##ModelId=3EA9AFB70250
    TF_UserInterface(TF_Test *tests);

    //##ModelId=3E6F6A2B0311
    ~TF_UserInterface();

    //##ModelId=3E6E77D90194
    void runTests( const char *const configPathName );

    //##ModelId=3E7BBFF70121
    void showHelp();

  private:
    //##ModelId=3EA9AFB70223
    TF_Controller	m_control;
};



#endif 
