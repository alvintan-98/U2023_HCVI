#ifndef TA_TESTTABLEENTRY_H_HEADER_INCLUDED_C13E84B4
#define TA_TESTTABLEENTRY_H_HEADER_INCLUDED_C13E84B4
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
//   Description: Entries for the instruction table used by the test agent
//
//-----------------------------------------------------------------------------

//##ModelId=3EC1660B02F2
class TA_TestTableEntry
{
  public:
    //##ModelId=3EC17522030E
    TA_TestTableEntry();
    //##ModelId=3EC17522038A
    TA_TestTableEntry(const TA_TestTableEntry& right);
    //##ModelId=3EC17523006D
    ~TA_TestTableEntry();

    //##ModelId=3EC16666016C
    void	setInstruction();
    //##ModelId=3EC1666F02AF
    void	getInstruction();
    //##ModelId=3EC166760197
    void	setStartBenchmark();
    //##ModelId=3EC1667E0166
    void	getStartBenchmark();
    //##ModelId=3EC166880251
    void	setEndBenchmark();
    //##ModelId=3EC1668F02B5
    void	getEndBenchmark();
    //##ModelId=3EC16697020D
    void	setDeltaBenchmark();
    //##ModelId=3EC1669E0285
    void	getDeltaBenchmark();

  private:
    //##ModelId=3EC16631024C
    int		m_instruction;
    //##ModelId=3EC1663A01FF
    int		m_startBenchmark;
    //##ModelId=3EC1664802DB
    int		m_endBenchmark;
    //##ModelId=3EC16653013C
    int		m_deltaBenchmark;
};

#endif /* TA_TESTTABLEENTRY_H_HEADER_INCLUDED_C13E84B4 */

