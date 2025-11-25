#ifndef ExtIntfMID_HXX
#define ExtIntfMID_HXX
/***************************************************************************
        Copyright (C) Trillium A Division of LTX 1992. All rights reserved.

        Module: ExtIntfMid.hxx - Header file for the Mid for External
                Interface Methods.

		Created: Ivy Chow  Sep 24, 1993
		         Revised by Shelley Jeng 2/24/94

	History:

 ***************************************************************************/

#include <stdio.h>

#ifndef STATEMENT_ID
#include <statement_id.h>
#endif

#ifndef MID_HXX
#include <Mid.hxx>
#endif

#ifndef EV_ERROR_HXX
#include <ev_error.hxx>
#endif

#ifndef EV_ENUM
#include <ev_enum.hxx>
#endif

#include <evxa/EVXA.hxx>
#include <sys/types.h>
#include <stdlib.h>
#include <evxa/EVX_Types.hxx>
#include <evxa/ProgramControl.hxx>
#include <include/dsp_msg.h>
  class SOCK_IPC;

/*****************************************************************************
				evm_BaseExtIntfMethod
 ****************************************************************************/

struct ExtIntfGpibDataStruct {
  char gpibString[BUFSIZ];
  int fid;
  ExtIntfGpibDataStruct();
  ~ExtIntfGpibDataStruct();
};

#define EXTINTFGPIBARRAYSIZE 10

#if PHASE_EXEC_LIB || PHASE_EXEC_TOOLS || PHASE_TM
class evm_BaseExtIntfMethod : public evm_BaseMethod
#else
class evm_BaseExtIntfMethod
#endif
{
public:
  enum ExtIntfFunction {          /* A set of bit-flags to indicate which
				   * external interface  routines are 
				   * being defined by the user. When 
				   * adding new events, be sure to add to
				   * these enumerations, to the 
				   * corresponding virtual functions 
				   * below, and to ExtIntfMid.cxx */

    EXTINTF_INIT              = 0x00000001,
    EXTINTF_INPUT             = 0x00000002,
    EXTINTF_EXIT              = 0x00000004,
    START_TEST                = 0x00000008,
    END_OF_TEST               = 0x00000010,
    RESETTING                 = 0x00000020,
    END_OF_RESET              = 0x00000040,
    TEST_PROG_STATE_CHANGE    = 0x00000080,
    LOADING_TEST_PROG         = 0x00000100,
    END_OF_LOAD_TEST_PROG     = 0x00000200,
    SAVING_TEST_PROG          = 0x00000400,
    END_OF_SAVE_TEST_PROG     = 0x00000800,
    DELETING_TEST_PROG        = 0x00001000,
    END_OF_DELETE_TEST_PROG   = 0x00002000,
    ERROR_REPORT              = 0x00004000,
    EVXIO_MESSAGE             = 0x00008000,
    EXTINTF_CHANGE_DLOG       = 0x00010000,
    EXTINTF_SOCKET_CONNECT    = 0x00020000,
    EXTINTF_SEND_COMMAND      = 0x00040000,
    EXTINTF_GET_DATA          = 0x00080000,
    EXTINTF_TIMER_EXPIRE      = 0x00100000,
    EXTINTF_BEFORE_CAL        = 0x00200000,
    EXTINTF_AFTER_CAL         = 0x00400000,
    END_FUNCTIONS             = 0x00800000

  };
        struct EIfunction_names_struct {
            evm_BaseExtIntfMethod::ExtIntfFunction function;
            const char *name;
            const char *function_name;
            const char *prototype_name;
            const char *func_definition;
        };
    static EIfunction_names_struct *function_names;
    
        static  const char*  Name(ExtIntfFunction);
        static  const char*  FunctionName(ExtIntfFunction);
        static  const char*  PrototypeName(ExtIntfFunction, const char*, const char*, const char*);
        static  const char*  FunctionDefinition(ExtIntfFunction, const char*, const char*);
        static  int  NumOfFlags();   
        static  int  NumOfFlagsSet(ExtIntfFunction);
        static  ExtIntfFunction  GetFlag(int which) {

            return (((which >= 0) && (which < NumOfFlags ())) ?
                function_names[which].function :
                ExtIntfFunction (0));
        };  

        // max legal which if NumOfFlagsSet() -1. 0 is returned on error. 
        static    int        Which(ExtIntfFunction);

        // Which bit flag is this Function? Return -1 if more than one flag 
        // is set.
        static  boolean IsFlagSet(ExtIntfFunction, int which);
        static  void    SetFlag(ExtIntfFunction&, int which);

#if PHASE_EXEC_LIB || PHASE_EXEC_TOOLS || PHASE_TM
        evm_BaseExtIntfMethod();
      virtual ~evm_BaseExtIntfMethod( void );

        /* Any of the following virtual functions may be defined in the derived
         * class's TestMethod. These correspond to the flags in enum Function.
         * In some cases, four int16 are passed from the sender. They are param1
         * , param2, param3 and param4 in msgstruct class. 
         */

        /* Each test program has an object EVO_ExtIntf which contains the names
         * of external interface methods. After the program is loaded, this
         * object is sent to Foreman, Foreman initializes each test method
         * by calling following routine. Remember, this routine could be called
         * more than once if multiple test programs contain this method.
         * The parameters tcid and progno shows the test program this method
         * belongs to. If they are 0, then this method belongs to Foreman
         * default external interface method. The default method's name is
         * configured in the database file controllers.dbm. When Foreman is
         * executed, it gets the name from ev_cm, then call this routine to
         * initialize the method. This default method will handle external
         * interfaces when there is no test program loaded.
         * It is suggested that you register the interrupt signal line
         * you are interested and set the test program selection choice
         * inside this routine. These two calls are available in
         * ev_extintf_lib.hxx. You can register more than one hardware
         * signals and software signals at a time.
         */
    
        virtual void ExtIntfInit(ProgramControl *program, const int head);

        /* ExtIntfInput() is invoked when the interrupt daemon informs a signal
         * about the incoming input. Foreman delivers this input signal to  
         * test programs according to following algorithm: 
         *
         * 0. If no registered test program, call default method.
         * 1. If only one test program is registered, then call its method.
         * 2. If more than one are registered, but one of them is the selected
         *    active test program, then its method is called.
         * 3. If in the case of 2, none is the selected active, then Foreman
         *    will select one test program according to EV_SELECT_ACTIVE_TP
         *    selection. This selection will be default to EV_MOST_RECENT.
         *
	 * hwid is the hardware identifier.
         * event is an id for simulation to determine which event caused the 
	 * entry.
         */

        virtual void ExtIntfInput(ProgramControl *program, int head, int hwid, int event);


        /* ExtIntfExit() is invoked when a test program is deleting, or
         * external interface methods are changed by a user from the
         * OperatorTool. In the later case, older methods are deleted,
         * new methods are created. You do not need to call any unregister
         * calls because system will do all unregister work for you. Last
         * is TRUE when this method is the last one registered with fid.  
         * Tcid and progno are both 0 when this is a default extintf.
         */

        virtual void ExtIntfExit(ProgramControl *program, boolean last);


        /* StartTest() is invoked when a regular Ev_exec starts to execute a 
         * flow object. Tcid and progno identify which tcid and which program
         * number is executing, s_id indicates which process issued the execute
         * command, c_id is the command number of the originated process.
         */

        virtual void StartTest(ProgramControl *program, const char *text_msg);

        /* EndOfTest() is invoked when the test is completed. s_bin is the 
         * result soft bin number, h_bin is the result hard bin number, serial
         * is the result device's serial number, pass is TRUE when the soft bin
         * is a pass bin, FALSE when otherwise.
         */


        virtual void EndOfTest(ProgramControl *program,const int array_size, 
			       const int site[],const int serial[],const int hwbin[],
			       const int swbin[],const int pass[]);
    
    
        /* Resetting() is invoked when ev_central sends a reset command to 
         * Ev_exec. The current device serial number is also reported. 
         */

        virtual void Resetting(ProgramControl *program,const char *text_msg);

        /* EndOfReset() is invoked when ev_central detects the Ev_exec() 
         * has finished resetting.
         */ 

        virtual void EndOfReset(ProgramControl *program,const char *text_msg);

        /* ChangeState() is invoked when a test program is changing its state.
         * The state enum number and its string are passed to the method.
         * ChangeState is sent either from ev_central or Ev_exec.
         */

        virtual void ChangeState(ProgramControl *program,EVX_PROGRAM_STATE state,const char *text_msg);

        /* LoadTestProg() is invoked when ev_central is loading a test program.
         * Since the test program is loading, its program number is unknown.
         * s_id is the load test program command originator, c_id is its 
         * command number, proname is the path name of the test program which 
         * is loading.
         */

        virtual void LoadTestProg(ProgramControl *program, const char *text_msg);

        /* EndLoadTestProg() is invoked when ev_central completes the loading 
         * operation. 
	 */

        virtual void EndLoadTestProg(ProgramControl *program,const char *text_msg);
  
        /* SaveTestProg() is invoked when ev_central is saving a test program.
         * s_id is the command originator, c_id is the command number.
         * progno is the program number that is saving. Proname is the path name
         * of the saving file.
         */ 
        virtual void SaveTestProg(ProgramControl *program,const char *text_msg);

        /* EndSaveTestProg() is invoked when ev_central completes the saving
         * operation. s_id is the command originator, c_id is the command
         * number.
         */
        virtual void EndSaveTestProg(ProgramControl *program,const char *text_msg);


        /* DeletingTestProg() is invoked when a test program is about to be 
         * deleted,  progno is the test program number being deleted .
         */

        virtual void DeletingTestProg(ProgramControl *program, const char *text_msg);

        /* EndDeleteTestProg() is invoked when a test program is deleted. 
         * ev_central will automately switch to another test program. Curprog 
         * indicates the existing test program, not the one was deleted.
         * Only default external interface method receives this call.
         */ 

        virtual void EndDeleteTestProg(ProgramControl *program, const char *text_msg);

        /* ErrorReport() is called when an error has occurred in Ev_exec.
         * THis allows the EIM's to respond to error messages.
         */
        virtual void ErrorReport(ProgramControl *program, boolean response, const char *error_msg, int num_of_buttons, const char *button_labels, const char *severity, WORD destination);
 

        /* EvxioMessage() is called when data that is written to a stream that
	 * EIM_Proc is interested in.  The message and what stream is sent.
	 */
        virtual void EvxioMessage(ProgramControl *program, boolean responseNeeded, boolean responseAquired, const char *evxio_msg, DSP_HDR *rpl, SOCK_IPC *sipc);


        /* ExtIntfChangeDlog() is called when a dlog state is changed.
	 */

        virtual void ExtIntfChangeDlog(ProgramControl *progam,  const EVX_DLOG_STATE state, const char *text_msg);

        /* ExtIntfSocketConnection is called when a client wants to connect to EIM_Proc 
        and interface with an EIM.  
        */

        virtual void ExtIntfSocketConnection(ProgramControl *program, int port_number, const char *hostName, int head, const char * eim_name);

       /* ExtIntfSendCommand is called when a client wants to send a command to a gpib instrument
	  This is the way commands other than the ones in the EIM can be called.
	  For example, setting tempurature or asking temperature.
	  */

        virtual void ExtIntfSendCommand(ProgramControl *program, const ExtIntfPort port_type, const int address, const char *commandData, const int responseNeeded, const int fid);

        /* ExtIntfGpibData is called when a client wants get data back from a gpib instrument.
	 */
       
        virtual void ExtIntfGetData(ProgramControl *program, const ExtIntfPort port_type, const int address, char *commandData, const int fid);
 
 
       /* ExtIntfTimerExpire is called when a timer has expired and this notifies the 
	  user of such.
	  */

        virtual void ExtIntfTimerExpire(ProgramControl *program, const int timerId);


        /* ExtIntfBeforeCalibration() is invoked just before Ev_exec does focus cal.
	 * This is the first entry point called after a test program is loaded. 
         * If the new program has external interface methods, then
         * these methods will be initialized and receives the following routine call.
         * Otherwise, the default external interface method will receive this call.
         */

        virtual void ExtIntfBeforeCalibration(ProgramControl *program, const char* text_msg);


        /* ExtIntfBeforeCalibration() is invoked just after Ev_exec does focus cal.
	 */

        virtual void ExtIntfAfterCalibration(ProgramControl *program, const char* text_msg);


       // The following virtual functions must be defined by Method Tool
        // (reside in the Mid) 
        virtual    void        DebugDump(FILE *fout=stderr,int indent=0);

protected:


//This enum is also defined in tr_error.h as #defines
    //enum errorCallbackButtons {YES_BUTTON=0, NO_BUTTON=1, RESET_BUTTON=2, CONT_BUTTON=3, CONT1_BUTTON=4, ABORT_BUTTON=7, ACK_BUTTON=5, CLEAR_BUTTON=6};

private:
  int errorResponseDestination;
  DSP_HDR evxioResponseDestination;
  SOCK_IPC *evxioSipc;
  struct ExtIntfGpibDataStruct gpibData[EXTINTFGPIBARRAYSIZE];
  int gpibDataNextAvail;

#endif
}; /* class evm_BaseExtIntfMethod */

/***********************************************************************
                evmExtIntfMidData
 **********************************************************************/


#if PHASE_EXEC_LIB || PHASE_EXEC_TOOLS || PHASE_TM
class evm_ExtIntfMidData : public evm_BaseMidData
{
  public:
    evm_ExtIntfMidData(    const char*    name,
			   int        rev,
			   const char*    file,
			   const char*    date,
			   const char*    descr,
			   evm_BaseExtIntfMethod::ExtIntfFunction,
			   const char*     filter,
			   method_siteType ms_type,
			   const char*     build_info );

    evm_ExtIntfMidData(	const char*	                        the_name,
			int		                        the_rev,
			const char*	                        the_file,
			const char*	                        the_date,
			const char*	                        the_descr,
			EV_Enum*	                        the_elist,
			int		                        the_elist_size,
			EV_MidParam*	                        the_plist,
			int		                        the_plist_size,
			evm_BaseExtIntfMethod::ExtIntfFunction  the_function,
			const char*	                        the_filter,
			method_siteType                         the_ms_type,
			const char*                             the_build_info );

    evm_BaseExtIntfMethod::ExtIntfFunction GetFunctionFlags()   { return FunctionFlags; };
    int NumOfFlagsSet()    { return evm_BaseExtIntfMethod::NumOfFlagsSet(FunctionFlags); };
    evm_BaseExtIntfMethod::ExtIntfFunction GetFunctionFlag(int which) 
                  { return evm_BaseExtIntfMethod::GetFlag(which); };

    virtual void DebugDump(FILE *fout=stderr, int indent=0);
    virtual boolean InstallIntoSharedMemory();
    virtual boolean VerifySharedMemory();
    virtual ev_type GetType()        { return EV_MID_EXT_INTF; };

  private:
    evm_BaseExtIntfMethod::ExtIntfFunction    FunctionFlags;
};
#endif

#endif
