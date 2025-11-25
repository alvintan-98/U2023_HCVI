//////////////////////////////////////////////////////////////////////
//             Copyright 1998, LTX Corporation, Westwood, MA
//
// Author: Shah Alam
// generate_notification.hxx
//
//   Header file for the class  GenerateStateNotification. This is
//   a convenience class that provides methods to easily generate
//   various state notifications. The class takes care of all RPC
//   communication.
//
//
//////////////////////////////////////////////////////////////////////
#ifndef GENERATE_NOTIFICATION_HXX
#define GENERATE_NOTIFICATION_HXX

#include <X11/Xlib.h>

#include <string>

#include "include/sock_ipc.hxx"
#include "evxa/EVX_Types.hxx"
#include "evx_typedefs.hxx"
#include "evxa/alarms_def.hxx"
#include <vector>

class GenerateStateNotification 
        { 
  
        private: 

	SOCK_IPC *sipc;     //socket connection to nicif
	IPC_MSG msg;        //ipc msg to send cmds and data to nicif
	int hd;             //head number, 1 or 2
	int dest;           //destination id, in this case DEV_NICIF
	BOOL allocated_sipc; //flag to tell if sipc was allocated in the second constructor
	 
	    
        GenerateStateNotification(); 
        GenerateStateNotification(const GenerateStateNotification &); 
        GenerateStateNotification & operator=(const GenerateStateNotification &); 

        public: 

        //constructors
	//use this constructor if the process does not have a connection to nicif
	GenerateStateNotification(const char *tester_name, int head_num, STS &sts );

	//use this constructor if the process already has a connection to nicif
        GenerateStateNotification(SOCK_IPC *sock_ipc, int head_num, STS &sts ); 
  
        //destructor 
	~GenerateStateNotification();

        //the following methods are called to generate the appropriate 
        //state change notifications 
        void programChange(const EVX_PROGRAM_STATE prog_state, 
			   const char *text_message, STS &sts ); 

        
	void programRunDone(const int array_size, const int site[], const int serial[],
			    const int sw_bin[], const int hw_bin[], const int pass[],
			    STS &sts , const LWORD dsp_status = 0);    
        void tcBooting(STS &sts ); 

        void testerReady(STS &sts ); 
 
        void streamChange(STS &sts );


        void objectChange(const unsigned16 sock_id, const XClientMessageEvent xmsg, STS &sts );

        void expressionChange(const unsigned16 sock_id, const char *expr_obj_name,
                              const char *expr_name, const char *value,
                              int site,  STS &sts );
            
        void waferChange(const EVX_WAFER_STATE state, const char *wafer_id, STS &sts );

        void lotChange(const EVX_LOT_STATE state, const char *lot_id, STS &sts );
            
	void alarmChange(const EVX_ALARM_STATE state, const ALARM_TYPE alarmType, signed int timeOccurred, const char *desc, STS &sts );

        void testerStateChange(const EVX_TESTER_STATE state, STS &sts );
            
	void gemRunning(STS &sts );

	void selectedSitesChange(int overallMaxSite, std::vector<int> moduleSelectedSitesList, STS &sts );

	void loadedSitesChange(int overallMaxSite, std::vector<int> moduleLoadedSitesList, STS &sts );

        void testerMessage(const EVX_TESTER_MESSAGE_TYPE msg_type, 
			   const char *text_message, STS &sts ); 

        void gemStateChange(const bool linkChange, const bool controlChange, const bool spoolChange, const char *text_msg, STS &sts);

	void gemTerminalMessage(const std::string &pcMessage,  STS &sts);

	// broadcasts the state of a datalog file, open or closed.
        void datalogChange(const EVX_DATALOG_STATE state, const std::string &datalogType, const std::string &identifier, const std::string &interim, STS &sts); 

        };//class GenerateStateNotification 


#endif
 
