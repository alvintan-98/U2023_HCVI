#ifndef TA_TESTTABLE_H_HEADER_INCLUDED_C13EED67
#define TA_TESTTABLE_H_HEADER_INCLUDED_C13EED67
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
//   Description: Iinstruction table for test agent.
//
//-----------------------------------------------------------------------------

//##ModelId=3EC165B00228
class TA_TestTable
{
  public:
    //##ModelId=3EC1751A0215
    TA_TestTable();
    //##ModelId=3EC1751A0263
    TA_TestTable(const TA_TestTable& right);
    //##ModelId=3EC1751A036C
    ~TA_TestTable();

    //##ModelId=3EC165DB0248
    void	setInstruction();
    //##ModelId=3EC165E4009D
    void	getInstruction();

  private:
};



#endif /* TA_TESTTABLE_H_HEADER_INCLUDED_C13EED67 */

