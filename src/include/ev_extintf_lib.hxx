#ifndef EV_EXTINTF_HXX
#define EV_EXTINTF_HXX
/***************************************************************************
        Copyright (C) Trillium A Division of LTX 1993. All rights reserved.

        Module: ev_extintf_lib.hxx 

                This file defines the external interface library methods.
                They are used in external interface mid methods to execute
                enVision commands.

        Created: Ivy Chow, Feb.23, 1993

 ***************************************************************************/

#include <ev_error.hxx>
#include <TestProg.hxx>
#include <ExtIntfMid.hxx>

class EV_TestProgAOA;

class EV_ExtIntf_lib {
   
    public:

        /************************************************************
         *  Get the total number of test programs currently running * 
         *  on the tester hardware.                                 *
         *  Each test program is identified by its tcid number and  *
         *  program number. It is of EV_TestProgAOA type. This class*
         *  is not a shared memory class. Control library maintain  *
         *  a list of valid test programs. It also keeps a current  *
         *  test program pointer pointing to the most recent message*
         *  originator.                                             * 
         *  GetTotalTestProgListLen() returns the length of the test*
         *  program list, but not every cell of this list has a test*
         *  program. Some test programs can be deleted or exited.   *
         *  GetTotalTestProgNum() returns total valid test programs,* 
         *  The external interface test methods are invoked by      *
         *  message events sent from a test program executive       *
         *  process called Ev_exec. This EV_ExtIntf_lib class       *
         *  provides the test method writers a facility to issue a  *
         *  command to that Ev_exec.                                *
         ************************************************************/

        static int GetTotalTestProgListLen();

        static int GetTotalTestPrograms();

        /************************************************************
         *  Get the test program which is the last executed on the  *
         *  tester hardware. The test program's tcid and program    *
         *  number are returned. The routine returns error status   *
         *  bit. If none zero is returned, the caller can call      *
         *  member function GetErrorStatus() to retrieve the error. * 
         *  ev_error.hxx defines EV_ErrorStatus class.              * 
         ************************************************************/

        static int GetLastExecutedTestProg(int *tcid, int *progNum) ;

        /************************************************************
         *  Get the test program object name. This routine will     *
         *  trigger remote communication to another enVision to get *
         *  the object name. It involves two way data sending.      *
         *  If you are working with the test program that invoked   *
         *  the external interface test methods, you don't have to  *
         *  include two parameters tcid and progno.                 *
         ************************************************************/

        static const char *GetTestProgName( int tcid = -1, int progNum = -1) ; 

        /************************************************************
         *  Get the test program pointer.                           *
         ************************************************************/

        static EV_TestProgAOA *GetTestProg(int tcid = -1, int progNum = -1) ;

        /************************************************************
         *  Get the tcid number from the current test program if no *
         *  index number is given. Otherwise the control library    *
         *  maintain an array of test program pointers, index number*
         *  is the array index number.                              *
         ************************************************************/

        static int GetTcid(int index = -1) ;

        /************************************************************
         *  Same as GetTcid(), returns test program number. Each    *
         *  test program in an enVision enviornment has a test prog *
         *  number. This number starts from 0.                      *
         ************************************************************/

        static int GetProgNum(int index = -1) ;

        /************************************************************
         *  Returns test head number. tcid is the id number of an   *
         *  enVision enviornment, progNum is the test program       *
         *  number. Test head number starts from 1.                 *
         ************************************************************/

        static int GetTestHead(int tcid = -1, int progNum = -1) ;

        /************************************************************
         *  Tell enVision central program switch test program. Used *
         *  only when you want the OperatorTool switches to the     *
         *  test program represented by progNum.                    *
         ************************************************************/

        static int DoSwitchTestProg(int tcid, int progNum);

        /************************************************************
         *  When a test program is executing, it sends out its state*
         *  information from time to time. If you are interested in *
         *  these informations, you need to register your test      *
         *  method to this test program. A example is shown here:   *
         *                                                          *
         *  RegisterTestProgram(this, 33, 0);   or                  *
         *  RegisterTestProgram(this); // for the current test prog *
         *                                                          *
         *  When the test program is loaded, your method is auto-   *
         *  matically registered. You don't really need to call this*
         *  routine.                                                *
         ************************************************************/

        static int RegisterTestProgram(evm_BaseExtIntfMethod *,int tcid = -1,
                                       int progNum = -1);

        /************************************************************
         *  This is the reverse function of RegisterTestProgram().  *
         *  After this call, the testing progress states of this    *
         *  test program will not be reported to this test method   *
         ************************************************************/

        static int UnregisterTestProgram(evm_BaseExtIntfMethod *,int tcid = -1,
                                       int progNum = -1);

        /************************************************************
         *  Issue a delete test program command.                    *
         ************************************************************/

        static int DoDeleteTestProg(int tcid = -1, int progNum = -1);

        /************************************************************
         *  Issue a load test program command.                      *
         ************************************************************/

        static int DoLoadTestProg(char *tpname,int tcid = -1, char *option = NULL);

        /************************************************************
         *  Issue a exit command to an enVision. This command       *
         *  disconnect an enVision and all involved processes are   *
         *  killed.                                                 *
         ************************************************************/

        static int DoQuitSession(int tcid = -1);

        /************************************************************
         *  Logout this user but keep all enVision running.         *
         ************************************************************/

        static int Logout();

        /************************************************************
         *  Logout this user and exit all enVision programs.        *
         ************************************************************/

        static int ReleaseLogout(); 

        /************************************************************
         *  Issue a test command to a test program.                 *
         ************************************************************/

        static int DoTest(int tcid = -1, int progno = -1);

        /************************************************************
         *  Issue a test command with sites attached to a test program.                 *
         ************************************************************/

        static int DoTestSite(int tcid = -1, int progno = -1);

        /************************************************************
         *  Issue a Retest command to a test program.               *
         ************************************************************/

        static int DoRetest(int tcid = -1, int progno = -1);

        /************************************************************
         *  Issue a reset command to a test program.  This command  *
         *  stops the execution of a test program and put it into   *
         *  ready state.                                            *
         ************************************************************/

        static int DoReset(int tcid = -1, int progno = -1);

        /************************************************************
         *  Issue a release resources to a test program. This       *
         *  command will delete all test programs under the tcid    *
         ***********************************************************/

        static int DoReleaseResources(int tcid = -1, int progno = -1);

        /*************************************************************
        *  Following routines are test program functions. You can    *
        *  either call ev_testprogAOA member functions or call       *
        *  following routines, they are essentially the same         *
        *  functions.                                                *
        **************************************************************/

        static int GetSerialNumber(int tcid = -1, int progno = -1);
        static int SetSerialNumber(int serial, int tcid = -1, int progno = -1);
        static const char *GetLotID(int tcid = -1, int progno = -1);
        static int SetLotID(const char *LotID, int tcid = -1, int progno = -1);
        static const char *GetSublotId(int tcid = -1, int progno = -1); // LTXsj20779
        static int SetSublotId(const char *sublotId, int tcid = -1, int progno = -1); // LTXsj20779
        static const char *GetWaferID(int tcid = -1, int progno = -1);
        static int SetWaferID(const char *WaferID, int tcid = -1, int progno = -1);
        static const char *GetDeviceID(int tcid = -1, int progno = -1);
        static int SetDeviceID(const char *, int tcid = -1, int progno = -1);
        static int OutputPartialSummary(int tcid = -1, int progno = -1);
        static int OutputFinalSummary(int tcid = -1, int progno = -1);
        static int ClearPartialSummary(int tcid = -1, int progno = -1);
        static int ClearFinalSummary(int tcid = -1, int progno = -1);
        static int DisableDatalog(int tcid = -1, int progno = -1);
        static int DatalogFailOnly(int tcid = -1, int progno = -1);
        static int DatalogAllOn(int tcid = -1, int progno = -1);
   
        /************************************************************
         *  Issue a command to Ev_exec to execute a test method.    *
         *  Data field can be either string or binary record.       *
         *  Not implemented yet.                                    *
         ************************************************************/

        static int DoMid(char *data,int size, int tcid = -1, int progno = -1);

        /************************************************************
         *  In external interface method, there is a routine call   *
         *  ExtIntfInit(), you should register the right interrupt  *
         *  signal at this time. This call will inform ev_interrupt *
         *  _daemon that you want to receive the interrupt signals. *
         *  After the registration, ExtIntfInput() will be called   *
         *  whenever the signal happens.                            *
         *  The signals in ev_interrupt_daemon can be either hard-  *
         *  ware signals or software signals. If you are interested *
         *  in hardware interrupt, you just pass the hardware       *
         *  interrupt identifier, head and your method to the       *
         *  following function                                      *
         *  An example is shown here:                               *
         *                                                          *
         *      RegisterHWIntr(21,1,this);                          * 
         *                                                          *
         *  This call returns fid, an interrupt line id number      *
         ************************************************************/

        static int RegisterHWIntr(int hwid, int head, evm_BaseExtIntfMethod *method,
                                  int tcid = -1, int progno = -1);
      
        /************************************************************
         *  If you are interested in a software interrupt, you      *
         *  should call following routine and pass more information *
         *  to it. EV_INTERRUPT_TYPE is an enum type defines it is  *
         *  an operator panel or other types, this enum type can be *
         *  extended by users. EV_INTERRUPT_MODE contains only sim- *
         *  ulation mode or hardware mode. hwid is the hardware     *
         *  identifier, it is meaningful only when you want a exter-*
         *  nal interface driver simulator, this field tells which  *
         *  hardware driver you want to simulate. Examples are:     *
	 *                                                          *
         *     panel simulator:                                     *
         *     RegisterSWIntr(EV_PANEL_INTERRUPT,EV_SIM_DRIVER,     *
         *           1, 21, this); // simulate driver 21            *
         *                                                          *
         *     simulation eim:                                      *
         *     RegisterSWIntr(EV_SIM_INTERRUPT,EV_SIM_DRIVER,       *
         *           1, 0, this);  // software interrupt            *
	 *                                                          *
	 *     socket interrupt to control hardware                 *
	 *     hwid represents user defined communication id        *
         *     RegisterSWIntr(EV_COMM_INTERRUPT,EV_HW_DRIVER,       *
         *           1, 1, this);  // software interrupt            *
         *                                                          *
         *  This call returns fid, an interrupt line id number      *	 
         ************************************************************/ 

        static int RegisterSWIntr(EV_INTERRUPT_TYPE type, EV_INTERRUPT_MODE mode,
                                  int head, int hwid, evm_BaseExtIntfMethod *method,
                                  int tcid = -1, int progno = -1);

        /************************************************************
         *  After you register with a software signal, you can talk * 
         *  to the external interface through a file pointer. You   *
         *  can make following call to get the file pointer. If the *
         *  external interface is not running, you will get a NULL  *
         *  pointer back. An external interface method routine      *
         *  ExtIntfChange() will be called whenever the process is  *
         *  running or exited.  You may call this routine when you  *
         *  know the process is running and stop using the file     *
         *  pointer when the process is exited. This file pointer   *
         *  is good for fprintf and fscanf. You can continue to use *
         *  it until you are informed that the process has exited   *
         *  by ExtIntfChange(). You don't have to unregister this   *
         *  interrupt, because the process may come to alive again  *
         *  later.                                                  * 
         ************************************************************/

        static FILE *GetIntrReadFP(int fid,evm_BaseExtIntfMethod *method);
        static FILE *GetIntrWriteFP(int fid,evm_BaseExtIntfMethod *method);

        /************************************************************
         *  If you decide to switch from hardware to simulation,    *
         *  you can call this routine then call RegisterSWIntr().   *
         *  When a test program is deleted, this call is automatical*
         *  ly called for you by the Foreman process.               *
         ***********************************************************/

        static int UnRegisterHWIntr(int hwid, evm_BaseExtIntfMethod *method,
                                  int tcid = -1, int progno = -1);

        /************************************************************
         *  If you decide to switch from simulation to hardware,    *
         *  you may call this routine then call RegisterHWIntr().   *
         *  When a test program is deleted, this call is automatical*
         *  ly called for you by the Foreman process.               *
         ***********************************************************/

        static int UnRegisterSWIntr(int fid, evm_BaseExtIntfMethod *method,
                                  int tcid = -1, int progno = -1);

        /************************************************************
         *  When there are more than one test program registered    *
         *  with a interrupt input, a selected active test program  *
         *  is needed for resolving the problem that which test     *
         *  program gets the interrupt signal.                      *
         *  Whenever the selected active test program is a NULL     *
         *  pointer due to starting or deleting a test program, a   *
         *  routine SelectActiveTestProg() is called. If still      * 
         *  there is no active test program set, then Foreman will  *
         *  call a test program according to a user selected rule,  *
         *  this rule is defined as EV_SELECT_ACTIVE_TP and can be  *
         *  found in ev_enum.hxx. The default setting is EV_MOST_   *
         *  RECENT.                                                 *
         ************************************************************/

        static void SelectActiveTestProg(int fid, int tcid = -1, 
                                         int progno = -1);
       
        static void SetSelectRule(EV_SELECT_ACTIVE_TP rule);

        /************************************************************
         *  Ev_cm allocates a foreman id for each Foreman process.  *
         *  This id is used to identify youself.  Each routine in   *
         *  ExtIntfMid.hxx has sender_id to identify who originates *
         *  the command.                                            *
         ************************************************************/

        static int16 GetSenderId() ;

        /************************************************************
         *  Each command sent to an enVision has an identifier      *
         *  called command_id. You can match this id to the command *
         *  you sent to see if the event was your specific command's*
         *  response.                                               *
         ************************************************************/

        static int16 GetCommandId() ;

        /************************************************************
         *  The control library maintains a default command id for  *
         *  each command you issued. You can also set it to any     *
         *  number you wish.                                        *
         ************************************************************/

        static int16 SetCommandId(int16 );

        /************************************************************
         *  Many routines in TestProg object return ErrorBits. If   *
         *  they are not zero, that means error condition has       *
         *  happened. You can retrieve the error by calling this    *
         *  routine or GetErrorStatus(). Please note that the test  *
         *  method ErrorReport() has been called when the error     *
         *  happened. Also please see ev_error.hxx. This file       *
         *  contains enVision  error algorithm and data structure.  *
         ************************************************************/

        static int GetErrorBits();

        /************************************************************
         *  Please see the comments for GetErrorBits().             *
         ************************************************************/

        static EV_ErrorStatus *GetErrorStatus();

        /************************************************************
         *  This routine will reset all error data structures.      *
         *  It's usage is equivalent to UNIX errno = 0;             * 
         ************************************************************/

        static void ResetErrorStatus();


        /************************************************************
         *  The following are Wafer Control/Communication routines  *
         ************************************************************/

        static void SetLocalWaferCoords( ev_multi_int32 x , ev_multi_int32 y ,
                                        int tcid = -1, int testprog = -1 );

	static void SetWaferCoords( ev_multi_int32 x , ev_multi_int32 y , 
					int tcid = -1, int testprog = -1 );

	static void StartOfWafer( const char *WaferId = NULL , int tcid = -1, 
					int testprog = -1);

	static void EndOfWafer( int tcid = -1, int testprog = -1);

	static void GetWaferCoords( ev_multi_int32 &x , ev_multi_int32 &y , int tcid = -1, int testprog = -1);

        /*************************************************************
         *  The following are support routines for controlling and   *
	 *  caching the loaded and selected sites on a test program. *
	 *  Loaded sites are the sites to be loaded to the hardware. *
	 *  Selected sites are the sites to be tested.               *
         *************************************************************/

       static void SetLocalSelectedSites(const ev_PackedSiteInfo &Sites, int tcid = -1, int testprog = -1);
       static void SetLocalLoadedSites(const ev_PackedSiteInfo &Sites, int tcid = -1, int testprog = -1);
       static void SetSelectedSites(const ev_PackedSiteInfo &Sites, int tcid = -1, int testprog = -1);
       static void SetLoadedSites(const ev_PackedSiteInfo &Sites, int tcid = -1, int testprog = -1);

       static const ev_PackedSiteInfo &GetLocalSelectedSites(int tcid = -1, int testprog = -1);
       static const ev_PackedSiteInfo &GetLocalLoadedSites(int tcid = -1, int testprog = -1);
       static const ev_PackedSiteInfo &GetSelectedSites(int tcid = -1, int testprog = -1);
       static const ev_PackedSiteInfo &GetLoadedSites(int tcid = -1, int testprog = -1);


};
#endif
