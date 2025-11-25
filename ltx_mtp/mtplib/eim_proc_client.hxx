/******************************************************************
 *		Copyright 1999, LTX Corporation, Westwood, MA
 *
 *	Author: Shah Alam
 *	eim_proc_client.hxx
 *
 *
 *      99-04-28  Shah Alam  Created.
 *
 ******************************************************************/
#ifndef eim_proc_client_HXX
#define eim_proc_client_HXX
#include "include/sock_ipc.hxx"
#include "evx_typedefs.hxx"


//class EIM_PROC_CLIENT
//	This class is the client side of the eim_proc RPC.
//	The methods send out the various commands and the
//	associated data to the server
//
class EIM_PROC_CLIENT
{
private:

   SOCK_IPC *sipc; // this is the connection to the EIM_proc
   int head;
   IPC_MSG msg;
   int dest;


   // The following members are not implemented!
   EIM_PROC_CLIENT();
   EIM_PROC_CLIENT(const EIM_PROC_CLIENT&);
   EIM_PROC_CLIENT& operator=(const EIM_PROC_CLIENT&);


public:
    EIM_PROC_CLIENT(char *testerName, int headNum, STS &sts);
    ~EIM_PROC_CLIENT();

    //Sends a  command to initiate a custom socket connection
    void sendConnectEimProc(int port_number, char *eim_name, STS& sts);

    //Sends a command to the EIM_Proc
    void sendExtIntfCommand(ExtIntfPort port_type, int address, char *commandData, int responseNeeded,
			    int fid, STS& sts);

    //Gets data from the EIM_proc
    void getExtIntfData(ExtIntfPort port_type, int address, char *responseData,
			int fid, STS& sts);
     

};   // class EIM_PROC_CLIENT

#endif // eim_proc_client_HXX

