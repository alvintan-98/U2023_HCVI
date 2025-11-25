#ifndef TA_CONTROLLER_H_HEADER_INCLUDED_C13E8048
#define TA_CONTROLLER_H_HEADER_INCLUDED_C13E8048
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
//   Description: Controller for test agent
//
// **THIS IS NOT COMPLETE**
// It is archived to continue development after gnu linux supports p_threads
//
//-----------------------------------------------------------------------------
#include <sys/types.h>

//##ModelId=3EC164D400BA
class TA_Controller
{
  public:
    //##ModelId=3EC175360294
    TA_Controller();
    //##ModelId=3EC1753602D2
    TA_Controller(const TA_Controller& right);
    //##ModelId=3EC1753603AC
    ~TA_Controller();

    //##ModelId=3EC165190145
    void	initialize();
    //##ModelId=3EC1651F00D5
    void	connectTestFrameComm();
    //##ModelId=3EC976F502B8
    void	disconnectTestFrameComm();
    //##ModelId=3EC1652B006F
    void	receiveTestInstructions();
    //##ModelId=3EC165390169
    void	setCurrentInstruction();
    //##ModelId=3EC1654402A5
    void	getCurrentInstruction();
    //##ModelId=3EC1655002DF
    void	startBenchmark();
    //##ModelId=3EC1655C0001
    void	checkInstruction();
    //##ModelId=3EC165650357
    void	finishBenchmark();
    //##ModelId=3EC1656E016F
    void	getData();

  private:
    //##ModelId=3EC1650B01F9
    int		m_currentInstruction;

    //##ModelId=3EC976F50258
    int		m_toFrame_fd;
    //##ModelId=3EC976F50297
    int		m_fromFrame_fd;
};


#endif //TA_CONTROLLER_H_HEADER_INCLUDED_C13E8048
