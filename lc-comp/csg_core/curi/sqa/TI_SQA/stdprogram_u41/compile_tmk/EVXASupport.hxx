

 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : EVXASupport.hxx                
        VERSION NO.     : 1.12
        FILE CREATED    : 11/29/12 14:31:29
        PREVIOUS DELTA  : 04/01/07 21:19:20
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.EVXASupport.hxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  EVXASupport.hxx                  ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***        1.0     04/27/00    First releae of EVXASupport          ***/
/***        1.1     11/15/00    Chg ProgramRunDone to programRunDone ***/
/***  dvo   1.2     12/03/00    Add TestProgramLoadComplete          ***/
/***  msh   1.3     02/15/04    Change BasicEvxioStreamClient        ***/
/***                            constructor arg tester_name to const.***/
/***                            and do const_cast here until LTX     ***/
/***                            fixes decl of EvxioStreamsClient.    ***/
/***                            Change BasicEvxioStreamClient::      ***/
/***                            EvxioMessage evxio_msg arg to const. ***/
/***                            Change TesterObjectsStruct::         ***/
/***                            createTesterObjects arg tester_name  ***/
/***                            to const.                            ***/
/***  dvo   1.4     02/19/04    Add the changes from Michael Holman  ***/
/***                            of LTX for stability and cleanup     ***/
/***  dvo   1.5     03/09/04    Add TestProgramLoadInitiated         ***/
/***  dvo   1.6     08/11/04    Add TestProgram100LoadPercent        ***/
/***  dvo   1.7     08/20/04    Add HandlerInitializationComplete    ***/
/***  dvo   1.8     10/02/04    Add OnLoadExecutionStarted           ***/
/***  dvo   1.9     10/15/04    Add restartTester detection          ***/
/***  dvo   1.10    10/15/04    Add TestProgramExternalUnloadInitiate***/
/***  dvo   1.11    12/29/04    Add TIStandardInitializationComplete ***/
/***  dvo   1.12    03/01/07    Add evtcDisconnected and alarmChange ***/
/***                                                                 ***/
/***********************************************************************/

//
// Copyright (C) Trillium A Division of LTX 1999
//               ALL RIGHTS RESERVED
//
// Author: Jim Panopulos
// Module: evxa_core_program.hxx
// Created: May 13, 1999
// Description:
//

#ifndef EVXA_BASIC_PROGRAM_HXX
#define EVXA_BASIC_PROGRAM_HXX

#include <evxa/ProgramControl.hxx>
#include <evxa/StateNotification.hxx>
#include <evxa/EvxioStreamsClient.hxx>


class BasicStateNotification;  //forward declaration of class
class BasicEvxioStreamClient;  //forward declaration of class
class TesterObjectsStruct;     //forward declaration of class


//---- Tester objects structure ------------------------------
class TesterObjectsStruct 
{
public:
  TesterConnection *Tester;
  TestheadConnection *cxnPtr;
  ProgramControl *Program;
  BasicStateNotification *statePtr;
  BasicEvxioStreamClient *evxioPtr;
  boolean TestProgramLoadInitiated;
  boolean TestProgramLoad100Percent;
  boolean TestProgramLoadComplete;
  boolean TIStandardInitializationComplete;
  boolean TestProgramExternalUnloadInitiated;
  boolean HandlerInitializationComplete;
  boolean OnLoadExecutionStarted;
  TesterObjectsStruct();
  ~TesterObjectsStruct();
  int createTesterObjects(const char *tester_name, int head);
  void deleteTesterObjects();
};


//---- State Notification Class --------------------------------
class BasicStateNotification : public StateNotification
{
public:
  BasicStateNotification(const TestheadConnection &thc):StateNotification(thc) {}
  void programChange(const EVX_PROGRAM_STATE state, const char *text_msg);
  void programRunDone(const int array_size, int site[], int serial[], int sw_bin[],
                                int hw_bin[], int pass[], unsigned long dsp_status);
  void dlogChange(const EVX_DLOG_STATE state);
  void tcBooting();
  void restartTester();
  void testerReady();
  void evtcDisconnected(void);
  void alarmChange(const EVX_ALARM_STATE alarm_state, const ALARM_TYPE alarm_type,
                          const long time_occurred, const char *description = NULL);

};


//---- evxio streams client class ------------------------------
class BasicEvxioStreamClient : public EvxioStreamsClient
{
public:
	BasicEvxioStreamClient(const char *tester_name, int headNum):EvxioStreamsClient(const_cast<char*>(tester_name), headNum) {}
	void EvxioMessage(int responseNeeded, int responseAquired, const char *evxio_msg);
	void EvxioMessage(int responseNeeded, int responseAquired, char *evxio_msg) // avoid compiler warning until they fix EvxioMessage to use const
	{	EvxioMessage(responseNeeded, responseAquired, const_cast<const char*>(evxio_msg));
	}

};



// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:
#endif

