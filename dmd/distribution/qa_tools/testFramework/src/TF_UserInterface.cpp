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
//   Description: user test interface with the user
//
//-----------------------------------------------------------------------------
#include "TF_UserInterface.h"

//##ModelId=3E6F6A2B01B3
/////////////////////////////////////////////////////////////////////////////
//
//  TF_UserInterface()
//
//  Description:  constructor
//
//  Arguments: none
//
//  Return Value: none
//
//  Comments: 
//
/////////////////////////////////////////////////////////////////////////////
TF_UserInterface::TF_UserInterface()
{
}

/////////////////////////////////////////////////////////////////////////////
//
//  TF_UserInterface()
//
//  Description:  constructor
//
//  Arguments: pointer to test object
//
//  Return Value: none
//
//  Comments: 
//
/////////////////////////////////////////////////////////////////////////////
//##ModelId=3EA9AFB70250
TF_UserInterface::TF_UserInterface( TF_Test *tests )
{
	m_control.setTests( tests );
}

//##ModelId=3E6F6A2B0203
/////////////////////////////////////////////////////////////////////////////
//
//  TF_UserInterface()
//
//  Description: copy constructor
//
//  Arguments: none
//
//  Return Value: none
//
//  Comments: 
//
/////////////////////////////////////////////////////////////////////////////
TF_UserInterface::TF_UserInterface(const TF_UserInterface& right)
{
}

//##ModelId=3E6F6A2B0311
/////////////////////////////////////////////////////////////////////////////
//
//  ~TF_UserInterface()
//
//  Description: destructor
//
//  Arguments: none
//
//  Return Value: none
//
//  Comments: 
//
/////////////////////////////////////////////////////////////////////////////
TF_UserInterface::~TF_UserInterface()
{
}

//##ModelId=3E6E77D90194
/////////////////////////////////////////////////////////////////////////////
//
//  runTests()
//
//  Description: run the test suite
//
//  Arguments: path and name to the test config file
//
//  Return Value: void
//
//  Comments: 
//
/////////////////////////////////////////////////////////////////////////////
void
TF_UserInterface::runTests( const char *const configPathName )
{
	m_control.runTests( configPathName );

	return;
}

/////////////////////////////////////////////////////////////////////////////
//
//  showHelp()
//
//  Description: show help
//
//  Arguments: none
//
//  Return Value: void
//
//  Comments: 
//
/////////////////////////////////////////////////////////////////////////////
//##ModelId=3E7BBFF70121
void
TF_UserInterface::showHelp()
{
	m_control.showHelp();

	return;
}

