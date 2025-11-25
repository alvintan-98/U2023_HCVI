//////////////////////////////////////////////////////////////////////
//             Copyright 1998, LTX Corporation, Westwood, MA
//
// Author: Shah Alam
// generate_notification.cxx
//
//	This class is used by the processes that want to generate a state
//	notification. The class is the RPC for state notification in the
//	generating side. The low level communication is hidden from the
//	generating proccesses.
//
//	The state notification process is fully asynchronous.
//
//
//////////////////////////////////////////////////////////////////////

#include "include/cmds.h"
#include "generate_notification.hxx"
#include "LockFd.h"

//-h- GenerateStateNotification::GenerateStateNotification(SOCK_IPC *sock_ipc, int head_num, STS &sts) 
//
// Constructor
//
GenerateStateNotification::GenerateStateNotification(const char *tester_name, int head_num, STS &sts)
    {
    sipc = new SOCK_IPC (tester_name,eNicif,sts);
    
    allocated_sipc = YES;    
    hd = head_num;
    dest = DEV_NICIF;
    }


//-h- GenerateStateNotification::GenerateStateNotification(SOCK_IPC *sock_ipc, int head_num, STS &sts) 
//
// Constructor
//
GenerateStateNotification::GenerateStateNotification(SOCK_IPC *sock_ipc, int head_num, STS &sts)
    {
    allocated_sipc = NO;
    sipc = sock_ipc;
    hd = head_num;
    dest = DEV_NICIF;

    }

//-h- GenerateStateNotification::~GenerateStateNotification() 
//
// Destructor
//
GenerateStateNotification::~GenerateStateNotification()
    {
    //printf("In ~GenerateStateNotification()\n");
    if (allocated_sipc)
	{
	//printf("Deleting SOCK_IPC\n");
	if (sipc)
	    delete sipc;
	}
    }

//-h-  GenerateStateNotification::programChange(const EVX_PROGRAM_STATE prog_state,
//						     const char *text_message, STS &sts)
//
// 	This notification is generated when the state of the program changes
//	The exact nature of the change is specified in EVX_PROGRAM_STATE. A
//	text message corresponding to the exact nature is also sent.
//
void GenerateStateNotification::programChange(const EVX_PROGRAM_STATE prog_state, const char *text_message, STS &sts)
    {
    LockFd lock(sipc);

    //first write the command
    msg.write_msg(sipc,dest,CMD_PROG_CHANGE,hd,DSP_OK,sts);
    if (!sts.ok())
	return;   

    //write the prog_state
    sts.clear();
    msg.write(prog_state,sts);
    if (!sts.ok())
	return;
    
    //write the text message
    sts.clear();
    msg.write_lstr((char *)text_message,sts);
    if (!sts.ok())
	return;
     
     msg.close_write(sts);

     //no need to read anything back, fully asynchronous

    }

//-h-  void GenerateStateNotification::programRunDone(...,STS &sts)
//
// 	This notification is generated when the program is done running. The
//	site, serial and bin numbers are sent with the notification
//
//
void GenerateStateNotification::programRunDone(const int array_size, const int site[], const int serial[], const int sw_bin[], const int hw_bin[], const int pass[], STS &sts, const LWORD dsp_status)
    {
    LockFd lock(sipc);

    //first write the command
    msg.write_msg(sipc,dest,CMD_PROG_RUN_DONE,hd,DSP_OK,sts);
    if (!sts.ok())
	return;

    //write the array_size
    sts.clear();
    msg.write(array_size,sts);
    if (!sts.ok())
	return;

    //write the site, serial, bin, pass and dsp_status values
    sts.clear();
    msg.write_data((int *)site,array_size*sizeof(int),sts);
    if (!sts.ok())
	{
	return;
	}	
    msg.write_data((int *)serial,array_size*sizeof(int),sts);
    if (!sts.ok())
	{
	return;
	}	
    msg.write_data((int *)sw_bin,array_size*sizeof(int),sts);
    if (!sts.ok())
	{
	return;
	}
    msg.write_data((int *)hw_bin,array_size*sizeof(int),sts);
    if (!sts.ok())
	{
	return;
	}
    msg.write_data((int *)pass,array_size*sizeof(int),sts);
    if (!sts.ok())
	{
	return;
	}
    msg.write(dsp_status,sts);
    if (!sts.ok())
	{
	return;
	}
    msg.close_write(sts);

    //no need to read anything back, fully asynchronous
    }

//-h-  void GenerateStateNotification::tcBooting(STS &sts)
//
// 	This notification is generated when the TC starts booting
//
//
void GenerateStateNotification::tcBooting(STS &sts)
    {
    LockFd lock(sipc);

    //write the command
    msg.write_cmd(sipc,dest,CMD_TC_BOOTING,hd,DSP_OK,sts);
    if (!sts.ok())
	return;   

    //no need to read anything back, fully asynchronous
     
    }


//-h-  void GenerateStateNotification::testerReady(STS &sts)
//
// 	This notification is generated when the TC is done booting
//
//
void GenerateStateNotification::testerReady(STS &sts)
    {
    LockFd lock(sipc);

     //write the command
    msg.write_cmd(sipc,dest,CMD_TESTER_READY,hd,DSP_OK,sts);
    if (!sts.ok())
	return;   

    //no need to read anything back, fully asynchronous
     
    }


//-h- void GenerateStateNotification::streamChange(STS &sts)
//
// 
//
void GenerateStateNotification::streamChange(STS &sts)
    {
    LockFd lock(sipc);

     //write the command
    msg.write_cmd(sipc,dest,CMD_STREAM_CHANGE,hd,DSP_OK,sts);
    if (!sts.ok())
	return;   

    //no need to read anything back, fully asynchronous
     
    }

//-h- void GenerateStateNotification::objectChange()
//
//     This notification is generated when there is a change in
//     an object's state. The exact nature of change is encoded
//     in xmsg.
//
void GenerateStateNotification::objectChange(const unsigned16 sock_id, const XClientMessageEvent xmsg, STS &sts)
    {
    LockFd lock(sipc);

    //first write the command
    msg.write_msg(sipc,sock_id,CMD_OBJECT_CHANGE,hd,DSP_OK,sts);
    if (!sts.ok())
	return;

    //write the data
    sts.clear();
    msg.write_data((XClientMessageEvent *)&xmsg,sizeof(xmsg),sts);
    if (!sts.ok())
	return;

    msg.close_write(sts);

    //no need to read anything back, fully asynchronous
    }



//-h- void GenerateStateNotification::expressionChange()
//
// 	This notification is generated when there is a change in
//	an object's expression state.
//
//   Format of the message to be sent:
//      INT1/STRING1/BOOLEAN1/STRING2/BOOLEAN2/STRING3|INT2
//   
//      INT1 = length of the expr_obj_name
//      STRING1 = expr_obj_name
//      BOOLEAN1 = flag to indicate whether expr_name is included
//      STRING2 = expr_name
//      BOOLEAN2 = flag to inndiate whether value is included
//      STRING3 = value
//      INT2 = site number
void GenerateStateNotification::expressionChange(const unsigned16 sock_id, const char *expr_obj_name,
                      const char *expr_name, const char *value, int site, STS &sts)
    {
    LockFd lock(sipc);

    //first write the command
    msg.write_msg(sipc,sock_id,CMD_EXPR_CHANGE,hd,DSP_OK,sts);
    if (!sts.ok())
	return;   

    //write the expr object name
    sts.clear();
    msg.write_lstr((char *)expr_obj_name, sts);
    if (!sts.ok())
	return;

    //write data if given
    if (expr_name)
        {
            sts.clear();
            msg.write(TRUE, sts);
            if (!sts.ok())
                return;

            //write the expr name
            sts.clear();
            msg.write_lstr((char *)expr_name,sts);
            if (!sts.ok())
                return;

            //write value
            if (value)
            {
                sts.clear();
                msg.write(TRUE, sts);
                if (!sts.ok())
                    return;

                //write the string representing the expression's calculated value
                sts.clear();
                msg.write_lstr((char *)value, sts);
                if (!sts.ok())
                    return;
            }
            else
            {
                sts.clear();
                msg.write(FALSE, sts);
                if (!sts.ok())
                    return;
            }

            //write the site number
            sts.clear();
            msg.write(site, sts);
            if (!sts.ok())
                return;
        }
    else
        {
            sts.clear();
            msg.write(FALSE, sts);
            if (!sts.ok())
                return;
        }
    
    msg.close_write(sts);

    //no need to read anything back, fully asynchronous
    }


void GenerateStateNotification::waferChange(const EVX_WAFER_STATE state, const char *wafer_id, STS &sts)

{
    LockFd lock(sipc);

    //first write the command
    msg.write_msg(sipc,dest,CMD_WAFER_CHANGE,hd,DSP_OK,sts);
    if (!sts.ok())
	return;   

    //write the data
    sts.clear();
    msg.write(state, sts);
    if (!sts.ok())
	return;
    
    sts.clear();
    msg.write_lstr(wafer_id ? (char *) wafer_id : (char *)"" ,sts);
    if (!sts.ok())
	return;
    
    msg.close_write(sts);

    //no need to read anything back, fully asynchronous
}


void GenerateStateNotification::lotChange(const EVX_LOT_STATE state, const char *lot_id, STS &sts)
{
    LockFd lock(sipc);

    //first write the command
    msg.write_msg(sipc,dest,CMD_LOT_CHANGE,hd,DSP_OK,sts);
    if (!sts.ok())
	return;   

    //write the data
    sts.clear();
    msg.write(state, sts);
    if (!sts.ok())
	return;
    
    sts.clear();
    msg.write_lstr(lot_id ? (char *) lot_id : (char *)"" ,sts);
    if (!sts.ok())
	return;
    
    msg.close_write(sts);

    //no need to read anything back, fully asynchronous
}


void GenerateStateNotification::testerStateChange(const EVX_TESTER_STATE state, STS &sts)
{
    LockFd lock(sipc);

    //first write the command
    msg.write_msg(sipc,dest,CMD_TESTER_STATE_CHANGE,hd,DSP_OK,sts);
    if (!sts.ok())
	return;   

    //write the data
    sts.clear();
    msg.write(state, sts);
    if (!sts.ok())
	return;
    
    msg.close_write(sts);

    //no need to read anything back, fully asynchronous
}


//-h- void GenerateStateNotification::alarmChange()
//
// 	This notification is generated whenever an error is generated
//      or cleared in the system
//
void GenerateStateNotification::alarmChange(const EVX_ALARM_STATE state, const ALARM_TYPE alarmType, signed int timeOccurred, const char *desc, STS &sts)
    {  
    LockFd lock(sipc);

	// write the alarm set cmd
	msg.write_msg(sipc, dest, CMD_ALARM_CHANGE, hd, DSP_OK, sts);
	if (!sts.ok())
	    return;

        //send out the alarm state
	sts.clear();
	msg.write_data((int *)&state, sizeof(state), sts);
	if (!sts.ok())
	    return; 
        
	//send out the alarm type
	sts.clear();
	msg.write_data((int *)&alarmType, sizeof(alarmType), sts);
	if (!sts.ok())
	    return;
        
	//send out the time
	sts.clear();
	msg.write_data((signed int *)&timeOccurred, sizeof(signed int), sts);
	if (!sts.ok())
	    return; 
		
	//send out the description
	int length = desc ? strlen(desc) : 0;
	msg.write_data(&length, sizeof(int), sts);
	if (!sts.ok())
	    return;
	if (length > 0)
	{
	    msg.write_data((char *)desc, length + 1, sts);
	    if (!sts.ok())
		return;
	}

	//close write
	msg.close_write(sts);

	//no need to read the reply - fully asynchronous
    }


//-h- void GenerateStateNotification::gemRunning()
//
//    This notification is generated when GEM is started in the tester
//
void GenerateStateNotification::gemRunning(STS &sts)
   {
    LockFd lock(sipc);

       //write the command
       msg.write_cmd(sipc, dest, CMD_GEM_RUNNING, hd, DSP_OK, sts);
       if (!sts.ok())
	   return;   

       //no need to read anything back, fully asynchronous
   }


//-h- void GenerateStateNotification::selectedSitesChange()
//
//    This notification is generated when SelectedSites change in the TestProg object.
//    maxSite is the maximum loaded sites for the tester.  
//    selectedSiteList is a packed array of int's with bit0 of int[0] being site1.
//    bits are valid up to maxSite.  bit=1 site is enabled.  bit=0 is site disabled.
//
void GenerateStateNotification::selectedSitesChange(int overallMaxSite, std::vector<int> moduleSelectedSitesList, STS &sts)
   {
    LockFd lock(sipc);

       //write the command
       msg.write_msg(sipc, dest, CMD_SELECTED_SITES_CHANGE, hd, DSP_OK, sts);
       if (!sts.ok())
	   return;   

       // send maxSite
       sts.clear();
       msg.write(overallMaxSite, sts);
       if (!sts.ok())
	   return; 

       // send the list
       int numArr =  moduleSelectedSitesList.size();
       msg.write(numArr, sts);
       if (!sts.ok())
	   return; 
       
       for (int ii=0; ii<numArr; ii++) {
	   msg.write(moduleSelectedSitesList[ii], sts);
	   if (!sts.ok())
	       return;
       }

       //close write
       msg.close_write(sts);

       // no reply to read.
   }

//-h- void GenerateStateNotification::loadedSitesChange()
//
//    This notification is generated when LoadedSites change in the TestProg object.
//    maxSite is the maximum loaded sites for the tester.  
//    loadedSiteList is a packed array of int's with bit0 of int[0] being site1.
//    bits are valid up to maxSite.  bit=1 site is enabled.  bit=0 is site disabled.
//
void GenerateStateNotification::loadedSitesChange(int overallMaxSite, std::vector<int> moduleLoadedSitesList, STS &sts)
   {
    LockFd lock(sipc);

       //write the command
       msg.write_msg(sipc, dest, CMD_LOADED_SITES_CHANGE, hd, DSP_OK, sts);
       if (!sts.ok())
	   return;   

       // send maxSite
       sts.clear();
       msg.write(overallMaxSite, sts);
       if (!sts.ok())
	   return; 

       // send the list
       int numArr =  moduleLoadedSitesList.size();
       msg.write(numArr, sts);
       if (!sts.ok())
	   return; 
       
       for (int ii=0; ii<numArr; ii++) {
	   msg.write(moduleLoadedSitesList[ii], sts);
	   if (!sts.ok())
	       return;
       }

       //close write
       msg.close_write(sts);

       // no reply to read.
   }

//-h-  GenerateStateNotification::testerMessage(const EVX_TESTER_MESSAGE_TYEP msg_type,
//						     const char *text_message, STS &sts)
//
// 	This notification is generated when the tester wants to send a message
//	The type of message is specified in EVX_TESTER_MESSAGE_TYPE. A
//	text message corresponding to the exact nature is also sent.
//
void GenerateStateNotification::testerMessage(const EVX_TESTER_MESSAGE_TYPE msg_type, const char *text_message, STS &sts)
    {
    LockFd lock(sipc);

    //first write the command
    msg.write_msg(sipc,dest,CMD_TESTER_MESSAGE,hd,DSP_OK,sts);
    if (!sts.ok())
	return;   

    //write the prog_state
    sts.clear();
    msg.write(msg_type,sts);
    if (!sts.ok())
	return;
    
    //write the text message
    sts.clear();
    msg.write_lstr((char *)text_message,sts);
    if (!sts.ok())
	return;
     
     msg.close_write(sts);

     //no need to read anything back, fully asynchronous

    }

//-h- void GenerateStateNotification::gemStateChange()
//
//    This notification is generated when GEM chagnes a state.
//
void GenerateStateNotification::gemStateChange(const bool linkChange, const bool controlChange, const bool spoolChange, const char *text_msg, STS &sts)
{
    LockFd lock(sipc);

    //write the command
    msg.write_msg(sipc, static_cast<WORD>(dest), CMD_GEM_STATE_CHANGE, static_cast<WORD>(hd), DSP_OK, sts);
    if (!sts.ok())
	return;   

    //send out the link state
    sts.clear();
    msg.write_data((int *)&linkChange, sizeof(linkChange), sts);
    if (!sts.ok())
	return; 
        
    //send out the control state
    sts.clear();
    msg.write_data((int *)&controlChange, sizeof(controlChange), sts);
    if (!sts.ok())
	return; 
        
    //send out the spool state
    sts.clear();
    msg.write_data((int *)&spoolChange, sizeof(spoolChange), sts);
    if (!sts.ok())
	return; 
        
    //write the text message
    sts.clear();
    msg.write_lstr((char *)text_msg,sts);
    if (!sts.ok())
	return;
     
    //close write
    msg.close_write(sts);

    //no need to read anything back, fully asynchronous
}

//-h- void GenerateStateNotification::gemStateChange()
//
//    This notification is generated when host sends a message to optool..
//
void GenerateStateNotification::gemTerminalMessage(const std::string &pcMessage, STS &sts)
{
    LockFd lock(sipc);

    //write the command
    msg.write_msg(sipc, static_cast<WORD>(dest), CMD_GEM_TERMINAL_MESSAGE, static_cast<WORD>(hd), DSP_OK, sts);
    if (!sts.ok())
	return;   

    int rsize = pcMessage.size();
    msg.write_data(&rsize, sizeof(rsize), sts);
    if (!sts.ok())
	return;

    //write the text message
    sts.clear();
    msg.write_lstr((char *)pcMessage.c_str(),sts);
    if (!sts.ok())
	return;
     
    //close write
    msg.close_write(sts);

    //no need to read anything back, fully asynchronous
}

//-h- void GenerateStateNotification::datalogChange()
//
//    This notification is generated when a datalog file is changed (open/closed).
//    identifier is the name of the file.
//    interum is the interim file name (name.std.open)
//
void GenerateStateNotification::datalogChange(const EVX_DATALOG_STATE state, const std::string &datalogType, const std::string &identifier, const std::string &interim, STS &sts)
{
    LockFd lock(sipc);

   //write the command
    msg.write_msg(sipc, static_cast<WORD>(dest), CMD_DATALOG_CHANGE, static_cast<WORD>(hd), DSP_OK, sts);
    if (!sts.ok())
	return;   

    //write the state
    sts.clear();
    msg.write_data((int *)&state, sizeof(state), sts);
    if (!sts.ok())
	return;    
 
    int rsize = datalogType.size();
    msg.write_data(&rsize, sizeof(rsize), sts);
    if (!sts.ok())
	return;

    //write the text message
    if (rsize > 0) {
	sts.clear();
	msg.write_lstr((char *)datalogType.c_str(),sts);
	if (!sts.ok())
	    return;
    }
     
    int rsize1 = identifier.size();
    msg.write_data(&rsize1, sizeof(rsize1), sts);
    if (!sts.ok())
	return;

    //write the text message
    if (rsize1 > 0) {
	sts.clear();
	msg.write_lstr((char *)identifier.c_str(),sts);
	if (!sts.ok())
	    return;
    }
     
    int rsize2 = interim.size();
    msg.write_data(&rsize2, sizeof(rsize2), sts);
    if (!sts.ok())
	return;

    //write the text message
    if (rsize2 > 0) {
	sts.clear();
	msg.write_lstr((char *)interim.c_str(),sts);
	if (!sts.ok())
	    return;
    }
     
    //close write
    msg.close_write(sts);

    //no need to read anything back, fully asynchronous
}
