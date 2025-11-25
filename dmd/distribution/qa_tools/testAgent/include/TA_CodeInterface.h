#ifndef TA_CODEINTERFACE_H_HEADER_INCLUDED_C13EC563
#define TA_CODEINTERFACE_H_HEADER_INCLUDED_C13EC563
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
//   Description: Interface to the code being tested for the test agent
//
//-----------------------------------------------------------------------------

//##ModelId=3EC166D3010E
class TA_CodeInterface
{
  public:
    //##ModelId=3EC1752E02C4
    TA_CodeInterface();
    //##ModelId=3EC1752E0302
    TA_CodeInterface(const TA_CodeInterface& right);
    //##ModelId=3EC1752E03CD
    ~TA_CodeInterface();

    //##ModelId=3EC166F000FC
    void	startBenchmark();
    //##ModelId=3EC166F80021
    void	finishBenchmark();

  private:
};

#endif /* TA_CODEINTERFACE_H_HEADER_INCLUDED_C13EC563 */

