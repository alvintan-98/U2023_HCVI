//////////////////////////////////////////////////////////////////////
//             Copyright 1998, LTX Corporation, Westwood, MA
//
// Author: Shah Alam
// nicif_client.hxx 
//
//      This is the header file for the class NICIF_CLIENT and
//      provides the client side of the RPC for the NICIF server
//	process.
//
//      Client Applications (EVXA, envif etc.) must include
//	mtplib/nicif_client.hxx and must link in any one of the following:
//		/vobs/ltx_mtp/mtplib/sun/nicif_client.o
//		/vobs/ltx_mtp/mtplib/envision/nicif_client.o
//
//
//
//////////////////////////////////////////////////////////////////////
#ifndef NICIF_CLIENT_HXX
#define NICIF_CLIENT_HXX

#include <string>
#include "include/sock_ipc.hxx"
#include "evxa/EVX_Types.hxx"

   

//class NICIF_CLIENT
class NICIF_CLIENT
    {
private:

    SOCK_IPC *sipc;  //this is the connection to the NICIF and will be
	             //passed in via the constructor
    int hd;	     // head number
    IPC_MSG msg;     //ipc msg for communication
    int dest;	     //destination, DEV_NICIF
	
    NICIF_CLIENT();
    NICIF_CLIENT(const NICIF_CLIENT &);
    NICIF_CLIENT & operator=(const NICIF_CLIENT &);

    void wait_for_reply(WORD expected_reply_cmd, STS &sts);

public:

    NICIF_CLIENT(SOCK_IPC *sock_ipc, int head, STS &sts);
    ~NICIF_CLIENT(){};

      
    /////////////////////////////////////////////////////////////////
    // set methods - intended to be used by the envif process.
    // The exception is set_operation_mode(), the OpTool is expected
    // to use it via the EVXA wrapper function
    /////////////////////////////////////////////////////////////////

    //This function sets if a program is loaded or not
    //(i.e., is a session running or not, valid values, YES or NO
    void set_program_loaded(const BOOL pgm_loaded, STS &sts);



    //This function sets if the envision portion of the program is loaded or not
    //valid values, YES or NO
    void set_envision_loaded(const BOOL envision_loaded, STS &sts);

    //This function sets if a program is running or not
    void set_program_running(const BOOL pgm_running, STS &sts);

    // Set the status and status string for a load.
    void set_program_load_status(const EVX_LOAD_STATUS status,
                                 const char *status_string,
                                 STS &sts);
        
    //This function sets the program name
    void set_program_name(const char *pgm_name, STS &sts);

    //This function sets the program path
    void set_program_path(const char *pgm_path, STS &sts);
    //This function sets the user name for the owner of the session
    void set_user_name(const char *user_name, STS &sts);
    //This function sets the start time 
    void set_start_time(const char *start_time, STS &sts);

    //This function sets the display for the session processes
    void set_display(const char *display, STS &sts);

    //This function sets the operation mode, i.e., production
    //vs. engineering. Valid values are EVX_PRODUCTION_MODE or
    //EVX1G1_ENGINEERING_MODE   
    void set_operation_mode(const EVX_OPERATION_MODE op_mode, STS &sts);



    // This function sets the envif pid (used to kill envif when aborting
    // a program load).
    void set_envif_pid(const pid_t envif_pid, STS &sts);

    ////////////////////////////////////////////////////////////
    // get methods - intended to be used by clients such as
    // Envision++ Access Library (EVXA). EVXA is expected to
    // provide wrapper functions. The exception is get_tester_mode(),
    // envif will use this function.
    /////////////////////////////////////////////////////////////

    //This function finds out if the tester is completely
    //booted up (and ready to load program)  or not, valid values, YES or NO
    void is_tester_ready(BOOL &tetser_ready, STS &sts);
	
    //This function finds whether or not a program is loaded on the current
    //head (i.e.,  is a session running or not), valid values, YES or NO
    void is_program_loaded(BOOL &pgm_loaded, STS &sts);

    //This function finds out if a program is running or not
    void is_program_running(BOOL &pgm_running, STS &sts);
	
#ifdef UNUSED_CADENCE
    //This function finds out if the cadence portion of the program is
    //loaded or not, valid values, YES or NO
    void is_cadence_loaded(BOOL &cadence_loaded, STS &sts);
#endif // UNUSED_CADENCE
	
    //This function finds out if the envision portion of the program is
    //loaded or not, valid values, YES or NO
    void is_envision_loaded(BOOL &envision_loaded, STS &sts);
    
    //This function finds whether or not a program is loaded on any head on
    //the tester, valid values, YES or NO
    void is_tester_loaded(BOOL &tester_loaded, STS &sts);


    // Get the status and status string for a load.
    void get_program_load_status(EVX_LOAD_STATUS &status,
                                 char *&status_string,
                                 STS &sts);

    //This function gets the tester_tcid
    void get_tester_tcid(int &tester_tcid, STS &sts);
        
    //This function gets the program name
    void get_program_name(char *&pgm_name, STS &sts);

    //This function gets the program path
    void get_program_path(char *&pgm_path, STS &sts);


    //This function gets the user info for the owner of the session
    void get_user_name(char *&user_name, STS &sts);

    //This function gets the user id for the owner of the session
    void get_user_id(int &user_id, STS &sts);

    //This function gets the host id in which tester process is running
    void get_tester_host_id(long &host_id, STS &sts);

    //This function gets the start time 
    void get_start_time(char *&start_time, STS &sts);

    //This function gets the display for the session processes
    void get_display(char *&display, STS &sts);

    //This function gets the the value currently set as LTXHOME
    void get_nic_ltxhome(char *&ltx_home, STS &sts);

    //This function gets the operation mode, i.e., production
    //vs. engineering. Valid values are EVX_PRODUCTION_MODE or
    //EVX_ENGINEERING_MODE   
    void get_operation_mode(EVX_OPERATION_MODE &op_mode, STS &sts);

    //This function gets the tester mode, i.e., hw vs. sim
    //valid values are EVX_HW_MODE or EVX_SIM_MODE
    void get_tester_mode(EVX_TESTER_MODE &tester_mode, STS &sts);

    //This function finds out if the led/debugger is running or not
    //valid values, YES or NO
    void is_led_running(BOOL &led_running, STS &sts);


    // This function finds out if gem is running in the tester.
    // Valid values: YES or NO
    void is_gem_running(BOOL &gem_running, STS &sts);

    // This fuction gets the EVX_SESSION_TYPE.
    void get_session_type(EVX_SESSION_TYPE &type, STS &sts);

    void get_default_file_filter(const std::string& filterType, std::string& defaultFilter, STS &sts);
    };
    
#endif
