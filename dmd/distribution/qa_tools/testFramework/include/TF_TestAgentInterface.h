#ifndef TF_TESTAGENTINTERFACE_H_HEADER_INCLUDED_C13C7111
#define TF_TESTAGENTINTERFACE_H_HEADER_INCLUDED_C13C7111
//****************************************************************************
//
//   Revision Information:
//
//   $Revision: 19 $
//   $Date: 2/25/03 3:29p $
//   $Author: Dhoskin $
//
//****************************************************************************
//
//   $Workfile: CTestExecutive.cpp $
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
//   Description: Test.exe main controller
//
//-----------------------------------------------------------------------------
#include <sys/types.h>

//##ModelId=3EC3EFDA003C
class TF_TestAgentInterface
{
  public:
    //##ModelId=3EC9774E03C0
    TF_TestAgentInterface();
    //##ModelId=3EC9774E03D0
    TF_TestAgentInterface( const TF_TestAgentInterface& right );
    //##ModelId=3EC9774E03DF
    ~TF_TestAgentInterface();

    //##ModelId=3EC3F002019D
    void sendTestInstructions();
    //##ModelId=3EC3F01F02ED
    void getData();

  private:
    //##ModelId=3EC9774E03A1
    int	m_toAgent_fd;
    //##ModelId=3EC9774E03B1
    int m_fromAgent_fd;

    //##ModelId=3EC9774E03E0
    void createAgentLink();
    //##ModelId=3EC9774F0007
    void destroyAgentLink();
    //##ModelId=3EC9774F0017
    void connectTestAgentComm();
    //##ModelId=3EC9774F0026
    void disconnectTestAgentComm();
};

#endif /* TF_TESTAGENTINTERFACE_H_HEADER_INCLUDED_C13C7111 */

