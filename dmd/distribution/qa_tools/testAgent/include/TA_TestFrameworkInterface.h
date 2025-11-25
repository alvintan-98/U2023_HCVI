#ifndef TA_TESTFRAMEWORKINTERFACE_H_HEADER_INCLUDED_C13EEB33
#define TA_TESTFRAMEWORKINTERFACE_H_HEADER_INCLUDED_C13EEB33
//****************************************************************************
//
//   Revision Information:
//
//   $Revision: 
//   $Date: 
//   $Author:
//
//****************************************************************************
//
//   $Workfile:
//
//-----------------------------------------------------------------------------
//
//   Copyright(c) Credence Systems Inc., 2003
//
//   Version: 1.0
//
//   Date: 5/14/03
//
//   Author: don hoskin
//
//   Description: Interface for the test agent to the test framework.
//
//-----------------------------------------------------------------------------

//##ModelId=3EC16465027D
class TA_TestFrameworkInterface
{
  public:
    //##ModelId=3EC1753E02B2
    TA_TestFrameworkInterface();
    //##ModelId=3EC1753E02F0
    TA_TestFrameworkInterface(const TA_TestFrameworkInterface& right);
    //##ModelId=3EC1753E03CA
    ~TA_TestFrameworkInterface();

    //##ModelId=3EC164970260
    void	receiveTestInstructions();
    //##ModelId=3EC164A1005C
    void	getData();

  private:
};

#endif /* TA_TESTFRAMEWORKINTERFACE_H_HEADER_INCLUDED_C13EEB33 */

