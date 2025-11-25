/******************************************************************
 *		Copyright 1999, LTX Corporation, Westwood, MA
 *
 *	Author: Shah Alam
 *	EvxioStreamsClientSingle.cxx
 *
 *      99-05-13  Jim Panopulos  Created
 *
 ******************************************************************/

#include <unistd.h>
#include <include/cmds.h>
#include <EVXAInternalStatusSingle.hxx>
#include <include/evxio.hxx>
#include <include/io_cmds.h>

#include "EvxioStreamsClientSingle.hxx"
#include "TestheadConnectionSingle.hxx"


//class EvxioStreamsClientSingle_IMPL
class EvxioStreamsClientSingle_IMPL
{
private:
  EvxioStreamsClientSingle_IMPL();
  EvxioStreamsClientSingle_IMPL(const EvxioStreamsClientSingle&);
  EvxioStreamsClientSingle_IMPL& operator=(const EvxioStreamsClientSingle&);

public:
  EvxioStreamsClientSingle_IMPL(char *tester_name, int headNum) 
    : evxio_sipc(NULL),
      stream_reply(NULL),
      error_sipc(NULL)
  {
    strcpy(name, "");     // The client name is set when ConnectEvxioStreams() is called.

    if ((headNum != 1) && (headNum != 2))
    {
      status.set(EVXA::BAD_STATUS,"constructor: EvxioStreamsClientSingle  Bad head '%d' (must be 1 or 2)\n",head);
      return;
    }
    
    head = headNum;
    errorDest = 0;
    if(tester_name != NULL)
      strcpy(testerName, tester_name);

    io_type = EV_IO_TYPE_SOCKET;
  }

  ~EvxioStreamsClientSingle_IMPL()
  {
    if(evxio_sipc != NULL) {
      delete evxio_sipc;
      evxio_sipc = NULL;
    }
    
    if(stream_reply != NULL) {
      delete stream_reply;
      stream_reply = NULL;
    }

    if (error_sipc != NULL) {
	delete error_sipc;
	error_sipc = NULL;
    }
    
  }
  
  char name[MAX_CLIENT_NAME+1];     // the name that evxio will use to identify this client
  EVXA_ULONG saved_streams;  // the list of streams enabled at the time clearStreams()
                                    // is called.  (Used to restore the stream list)
  SOCK_IPC *evxio_sipc;  // this is the connection to the evxio streams.
  DSP_HDR *stream_reply; // this is the DSP_HDR used to send replys back to evxio.
  int head;              // this is the head we are connecting to.
  char testerName[1024];      // this is the tester we are connecting to.
  EVXAInternalStatusSingle status;  //Internal status
  SOCK_IPC *error_sipc;  // this is the connection to the evxio error stream.
  int errorDest;
  EV_IO_TYPE io_type;
  
};  


//-h- EvxioStreamsClientSingle::EvxioStreamsClientSingle(char *testerName, int headNum)
//
//
//   Constructor
//
EvxioStreamsClientSingle::EvxioStreamsClientSingle(char *tester_name, int headNum) 
  : client_data(new EvxioStreamsClientSingle_IMPL(tester_name, headNum))
{
}

//-h- EvxioStreamsClientSingle::~EvxioStreamsClientSingle()
//
//
//   Destructor
//
EvxioStreamsClientSingle::~EvxioStreamsClientSingle()
{
  if(client_data != NULL) {
    delete client_data;
    client_data = NULL;
  }
}

//-h- EvxioStreamsClientSingle::ConnectEvxioStreams(TestheadConnectionSingle *cxnPtr, char *client_name)
//
//    Send the command to initiate a connection to evxio's output streams.
//
EVXAStatus EvxioStreamsClientSingle::ConnectEvxioStreams(TestheadConnectionSingle *cxnPtr, char *client_name, EV_IO_TYPE io_type)
{
  CONN_MSG cxmsg;
  STS sts;
  LTXService service = eEvxio;
  clearStatus(); // clear status object
  client_data->io_type = io_type;

  client_data->evxio_sipc = new SOCK_IPC();
  client_data->evxio_sipc->setup(client_data->testerName, service, sts);
  if(!sts.ok()) {
    client_data->status.set(EVXA::BAD_STATUS, "ConnectEvxioStreams setup: %s\n", sts.msg());
    if(client_data->evxio_sipc != NULL) {
      delete client_data->evxio_sipc;
      client_data->evxio_sipc = NULL;
    }
    return(getStatus());
  }

  if(client_name == NULL) {
    client_data->status.set(EVXA::BAD_STATUS, "ConnectEvxioStreams client name is NULL\n");
    return(getStatus());
  }

  strcpy(client_data->name, client_name);

  //send CONN_MSG to evxio so it can put this client in routing table
  memset(&cxmsg, 0, sizeof(cxmsg));
  strcpy(cxmsg.name, client_data->name);
  cxmsg.id = 0;  //don't pass pid.
  cxmsg.head = client_data->head;
  cxmsg.type = client_data->io_type;
  write(client_data->evxio_sipc->sid(), &cxmsg, sizeof(cxmsg));

  //send what streams client is interested in to evxio
  if(cxnPtr != NULL) 
  {
      cxnPtr->clearStatus();      
      cxnPtr->setStreams(client_name, client_data->io_type, DFLT_PENDANT_STRM_LIST);
  }
  else
    client_data->status.set(EVXA::BAD_STATUS,"ConnectEvxioStreams TestheadConnectionSingle pointer is NULL\n");
  return(getStatus());
}


//-h- EvxioStreamsClientSingle::addStreams(TestheadConnectionSingle *cxnPtr, long unsigned int streamList)
//
//    Add the evxio stream(s) specified in streamList to this client's enabled streams.
//
EVXAStatus EvxioStreamsClientSingle::addStreams(TestheadConnectionSingle *cxnPtr, EVXA_ULONG streamList)
{
  clearStatus(); // clear status object

  if(cxnPtr != NULL)
  {
    cxnPtr->clearStatus();
    cxnPtr->addStreams(client_data->name, client_data->io_type, streamList);
    return(cxnPtr->getStatus());
  }
  else
    client_data->status.set(EVXA::BAD_STATUS,"addStreams TestheadConnectionSingle pointer is NULL\n");

  return(getStatus());
}


//-h- EvxioStreamsClientSingle::deleteStreams(TestheadConnectionSingle *cxnPtr, long unsigned int streamList)
//
//    Remove the evxio stream(s) specified in streamList from this client's enabled streams.
//
EVXAStatus EvxioStreamsClientSingle::deleteStreams(TestheadConnectionSingle *cxnPtr, EVXA_ULONG streamList)
{
  clearStatus(); // clear status object

  if(cxnPtr != NULL)
  {
    cxnPtr->clearStatus();
    cxnPtr->deleteStreams(client_data->name, client_data->io_type, streamList);
    return(cxnPtr->getStatus());
  }
  else
    client_data->status.set(EVXA::BAD_STATUS,"deleteStreams TestheadConnectionSingle pointer is NULL\n");

  return(getStatus());
}


//-h- EvxioStreamsClientSingle::setStreams(TestheadConnectionSingle *cxnPtr, long unsigned int streamList)
//
//    Enable only those streams indicated in streamList to this client.
//
EVXAStatus EvxioStreamsClientSingle::setStreams(TestheadConnectionSingle *cxnPtr, EVXA_ULONG streamList)
{
  clearStatus(); // clear status object

  if(cxnPtr != NULL)
  {
    cxnPtr->clearStatus();
    cxnPtr->setStreams(client_data->name, client_data->io_type, streamList);
    return(cxnPtr->getStatus());
  }
  else
    client_data->status.set(EVXA::BAD_STATUS,"setStreams TestheadConnectionSingle pointer is NULL\n");

  return(getStatus());
}


//-h- EvxioStreamsClientSingle::getStreams(TestheadConnectionSingle *cxnPtr)
//
//    Return the list of evxio streams currently enabled for this client.
//
EVXA_ULONG EvxioStreamsClientSingle::getStreams(TestheadConnectionSingle *cxnPtr)
{
  EVXA_ULONG streams = 0;

  clearStatus(); // clear status object

  if(cxnPtr != NULL)
  {
    cxnPtr->clearStatus();
    streams = cxnPtr->getStreams(client_data->name, client_data->io_type);
  }
  else
    client_data->status.set(EVXA::BAD_STATUS,"getStreams TestheadConnectionSingle pointer is NULL\n");

  return streams;
}


//-h- EvxioStreamsClientSingle::clearStreams(TestheadConnectionSingle *cxnPtr)
//
//    Disable all evxio streams to this client.
//
EVXAStatus EvxioStreamsClientSingle::clearStreams(TestheadConnectionSingle *cxnPtr)
{
  clearStatus(); // clear status object

  if(cxnPtr != NULL)
  {
    cxnPtr->clearStatus();
    client_data->saved_streams = cxnPtr->getStreams(client_data->name, client_data->io_type);
    if (cxnPtr->getStatus() == EVXA::OK)
        cxnPtr->setStreams(client_data->name, client_data->io_type, 0);
    return(cxnPtr->getStatus());
  }
  else
    client_data->status.set(EVXA::BAD_STATUS,"clearStreams TestheadConnectionSingle pointer is NULL\n");

  return(getStatus());
}


//-h- EvxioStreamsClientSingle::restoreStreams(TestheadConnectionSingle *cxnPtr)
//
//    Enable those streams that were enabled to this client before the most recent call to
//    clearStreams().  If force is TRUE, always restore the saved streams, if FALSE (the
//    default), only restore the streams if the client's current stream list is still empty.
//
EVXAStatus EvxioStreamsClientSingle::restoreStreams(TestheadConnectionSingle *cxnPtr, boolean force )
{
  clearStatus(); // clear status object

  if (client_data->saved_streams == 0)
      return (getStatus());

  if(cxnPtr != NULL)
  {
    cxnPtr->clearStatus();
    if (force == TRUE
        || cxnPtr->getStreams(client_data->name, client_data->io_type) == 0)
    {       
        if (cxnPtr->getStatus() == EVXA::OK)
            cxnPtr->setStreams(client_data->name, client_data->io_type, client_data->saved_streams);
        return(cxnPtr->getStatus());
    }
  }
  else
    client_data->status.set(EVXA::BAD_STATUS,"restoreStreams TestheadConnectionSingle pointer is NULL\n");

  return(getStatus());
}


//-h- EvxioStreamsClientSingle::getEvxioSocketId()
//
//    get the socket descriptor number for evxio
//
int EvxioStreamsClientSingle::getEvxioSocketId()
{
  if(client_data) {
    if(client_data->evxio_sipc == NULL) 
      return -1;
  
    return (client_data->evxio_sipc->sid());
  }
  return -1;
}


//-h- EvxioStreamsClientSingle::getIOType()
//
//    get the EV_IO_TYPE
//
EV_IO_TYPE EvxioStreamsClientSingle::getIOType()
{
    return client_data->io_type;
}


//-h- EvxioStreamsClientSingle::streamsRespond(void *data)
//
//    respond to the socket descriptor for evxio streams.
//    go get the data and send it to EvxioMessage.
//
EVXAStatus EvxioStreamsClientSingle::streamsRespond(void *data)
{
  clearStatus(); //clear status object.
  static int responseNeeded = 0; //if question is asked the response is needed.
  int responseAquired = 0; //if some client answered then responseAquired.

  DSP_HDR Hdr;
  DSP_HDR *msgHdr;
  BOOL eoc = NO;
  BOOL allocated = NO;
  STS sts;
  union { /* no endian issue since ioMsg.seek is not used in this code */
    IO_WRITE_T ioMsg;
    char data[1025];
  } buf;
  
  //read the DSP_HDR and get the data
  IPC_MSG *ipc_msg = (IPC_MSG *)data;
  if(ipc_msg == NULL) {
    ipc_msg = new IPC_MSG();
    msgHdr = new DSP_HDR;
    ipc_msg ->read_msg(client_data->evxio_sipc, *msgHdr, sts);
    if(!sts.ok()) {
      delete ipc_msg;
      delete msgHdr;
      return (getStatus());
    }
    allocated = YES;
  }
  else
    msgHdr = ipc_msg->rhdr();

    

  //read header 
  //int hdrLen = msgHdr->len;
  eoc = msgHdr->eoc;

  //create a streams reply DPS_HDR
  if(client_data->stream_reply != NULL) 
    delete client_data->stream_reply;
  client_data->stream_reply = new DSP_HDR;
  client_data->stream_reply->dest   = msgHdr->source;
  client_data->stream_reply->source = msgHdr->dest;
  client_data->stream_reply->head   = msgHdr->head;
  client_data->stream_reply->cmd = IO_R_READ;
  client_data->stream_reply->status = DSP_OK;
  client_data->stream_reply->eoc    = YES;
  client_data->stream_reply->len    = 0; 

  MsgDeviceType devType(msgHdr->dest, (const char*)getDSP_MSGDeviceName(msgHdr->dest));
  int moduleNum = 1;  
  if(client_data->evxio_sipc != NULL) {//have a valid connection to evxio
    switch (msgHdr->cmd) {
    case IO_FFLUSH:  
      {
	client_data->stream_reply->cmd = IO_R_FFLUSH;
	sts.clear();
	ipc_msg->write_msg (client_data->evxio_sipc, *client_data->stream_reply, sts);
	if (!sts.ok())
	  client_data->status.set(EVXA::BAD_STATUS,"Error streamsRespond EvxioStreamsClientSingle write_msg: %s\n", sts.msg());
	sts.clear();
	ipc_msg->close_write(sts);
	if(!sts.ok())
	  client_data->status.set(EVXA::BAD_STATUS,"Error streamsRespond EvxioStreamsClientSingle close_write: %s\n", sts.msg());
      }
    // cascade
    case IO_WRITE:
      {
	sts.clear();
	ipc_msg->read_data(buf.data, msgHdr->len, sts);
	if(!sts.ok())
	  client_data->status.set(EVXA::BAD_STATUS,"Error streamsRespond EvxioStreamsClientSingle read_data: %s\n", sts.msg());
	 
	buf.data[msgHdr->len] = '\0';
	if(responseNeeded == 1) { //some client responded to question.
	  responseAquired = 1;
	  responseNeeded = 0;
	}
	EvxioMessage(responseNeeded, responseAquired, (const char*)buf.ioMsg.data);
	EvxioMessageWithType(responseNeeded, responseAquired, (const char*)buf.ioMsg.data, devType);
	EvxioMessageWithTypeAndModule(responseNeeded, responseAquired, (const char*)buf.ioMsg.data, devType, moduleNum);
      }
    break;
    case IO_READ:
      {
	client_data->stream_reply->cmd = IO_R_READ;
	if (msgHdr->dest == DEV_STDIN) {
	  responseNeeded = 1;
	  EvxioMessage(responseNeeded, responseAquired, "");
	  EvxioMessageWithType(responseNeeded, responseAquired, "", devType);
	  EvxioMessageWithTypeAndModule(responseNeeded, responseAquired, "", devType, moduleNum);
	}
	else
	  client_data->status.set(EVXA::BAD_STATUS, "Error streamRespond EvxioStreamsClientSingle Unknown Device in I/O read: %X\n", msgHdr->dest);
      }
    break;
    default:
      break;
    }

    //close the socket if no more data to read
    sts.clear();
    if(eoc)
      ipc_msg->close_read(sts);   
  
    while (!eoc) {
      ipc_msg->read_msg(client_data->evxio_sipc, Hdr, sts);
      if(!sts.ok()) {
	client_data->status.set(EVXA::BAD_STATUS, "Error streamsRespond EvxioStreamsClientSingle read_msg: %s\n", sts.msg());
	delete ipc_msg;
	delete msgHdr;
	allocated = NO;
	return (getStatus());
      }
      
      MsgDeviceType devType2(Hdr.dest, (const char*)getDSP_MSGDeviceName(Hdr.dest));
      int moduleNum2 = 1;  
      if(Hdr.cmd != DSP_DATA)
	client_data->status.set(EVXA::BAD_STATUS, "Error respond EvxioStreamsClientSingle cmd != DSP_DATA\n");
      sts.clear();
      if(Hdr.len) { //data to be read
	ipc_msg->read(buf.data, Hdr.len, sts);
	buf.data[Hdr.len] = '\0';
	EvxioMessage(responseNeeded, responseAquired, buf.data);
	EvxioMessageWithType(responseNeeded, responseAquired, buf.data, devType2);
	EvxioMessageWithTypeAndModule(responseNeeded, responseAquired, buf.data, devType2, moduleNum2);
      }
      else
	client_data->status.set(EVXA::BAD_STATUS, "Error EvxioStreamsClientSingle no data in continuation.\n");
	
      sts.clear();
      eoc = Hdr.eoc;
      if(eoc == TRUE)
	ipc_msg->close_read(sts);
    }
  }
  else
    client_data->status.set(EVXA::BAD_STATUS,"Error respond EvxioStreamsClientSingle no valid evxio connection.\n");
    
  //clean up
  if(allocated && ipc_msg)
    delete ipc_msg;
  if(allocated && msgHdr)
    delete msgHdr;

  return (getStatus());

}


//-h- EvxioStreamsClientSingle::EvxioResponse(const char *evxio_response_msg)
//
//    send the response back to evxio
//
EVXAStatus EvxioStreamsClientSingle::EvxioResponse(const char *evxio_response_msg)
{
  clearStatus();
  IPC_MSG msg;
  STS sts;

  //send hdr
  sts.clear();
  msg.write_msg(client_data->evxio_sipc, *client_data->stream_reply, sts);
  if(!sts.ok())
    client_data->status.set(EVXA::BAD_STATUS,"EvxioResponse write_msg: %s\n", sts.msg());

  //send data
  sts.clear();
  msg.write((char *)evxio_response_msg, strlen(evxio_response_msg), sts);
  if(!sts.ok())
    client_data->status.set(EVXA::BAD_STATUS,"EvxioResponse write: %s\n", sts.msg());
    
  //close write
  sts.clear();
  msg.close_write(sts);
  
  return(getStatus());
}


//-h- int EvxioStreamsClientSingle::getStatus()
// 
// 	Return the status code
//
EVXAStatus EvxioStreamsClientSingle::getStatus()
    {

    return(client_data->status.code());
    
    }


//-h- const char *EvxioStreamsClientSingle::getStatusBuffer()
//
//	Return the status buffer
//
const char *EvxioStreamsClientSingle::getStatusBuffer() 
    {

    return(client_data->status.buffer());

    }


//-h- int EvxioStreamsClientSingle::clearStatus() 
//
//	Clear the status and return the status code
//

EVXAStatus EvxioStreamsClientSingle::clearStatus()
    {

    client_data->status.force(EVXA::OK, "\0");
    return (client_data->status.code());

    }


//-h- EvxioStreamsClientSingle::EvxioMessage(int responseNeeded, responseAquired, const char *evxio_msg)
//
//    Default virtual member function
//
void EvxioStreamsClientSingle::EvxioMessage(int, int, const char *)
{
}

void EvxioStreamsClientSingle::EvxioMessageWithType(int, int, const char *, MsgDeviceType)
{
}

void EvxioStreamsClientSingle::EvxioMessageWithTypeAndModule(int, int, const char *, MsgDeviceType, int)
{
}

// Error Message routines

//-h- EvxioStreamsClientSingle::ConnectEvxioError()
//
//    Send the command to initiate a connection to evxio's Error output.
//
EVXAStatus EvxioStreamsClientSingle::ConnectEvxioError()
{
    STS sts;
    LTXService service = eEvxioErrorTool;
    clearStatus(); // clear status object

    client_data->error_sipc = new SOCK_IPC();
    client_data->error_sipc->setup(client_data->testerName, service, sts);
    if(!sts.ok()) {
	client_data->status.set(EVXA::BAD_STATUS, "ConnectEvxioError setup: %s\n", sts.msg());
	if(client_data->error_sipc != NULL) {
	    delete client_data->error_sipc;
	    client_data->error_sipc = NULL;
	}
    }
    else {
	int hd = 1;
	EVX_ERROR_CONNECTION err_conn = EVX_ERR_CONNECT_EXTERNAL; // tell evxio connection came from evxa
	write(client_data->error_sipc->sid(), &hd, sizeof(hd));
	write(client_data->error_sipc->sid(), &err_conn, sizeof(err_conn));
    }

    return(getStatus());
}


//-h- EvxioStreamsClientSingle::getErrorSocketId()
//
//    get the socket descriptor number for evxio error stream
//
int EvxioStreamsClientSingle::getErrorSocketId()
{
    if(client_data) {
	if(client_data->error_sipc == NULL) {
	    return -1;
	} 
	return (client_data->error_sipc->sid());
    }
    return -1;
}


//-h- EvxioStreamsClientSingle::ErrorMessage()
//
//    default virtual ErrorMessage.
//
void EvxioStreamsClientSingle::ErrorMessage(evx_err_msgrec errMsg)
{
}

void EvxioStreamsClientSingle::ErrorMessageAndModule(evx_err_msgrec errMsg, int moduleNum)
{
}

//-h- EvxioStreamsClientSingle::ErrorResponseMessage()
//
//    default virtual ErrorResponseMessage.
//
void EvxioStreamsClientSingle::ErrorResponseMessage(evx_err_recv_rec reply)
{
}

void EvxioStreamsClientSingle::ErrorResponseMessageAndModule(evx_err_recv_rec reply, int moduleNum)
{
}

//-h- EvxioStreamsClientSingle::ErrorRespond(void *data)
//
//    respond to the socket descriptor for evxio error streams.
//    go get the data and send it to ErrorMessage.
//
EVXAStatus EvxioStreamsClientSingle::ErrorRespond(void *data)
{
    clearStatus(); //clear status object.

    DSP_HDR *hdr;
    BOOL allocated = NO;
    STS sts;

    //read the DSP_HDR and get the data
    IPC_MSG *msg = (IPC_MSG *)data;
    if(msg == NULL) {
	msg = new IPC_MSG();
	hdr = new DSP_HDR;
	msg ->read_msg(client_data->error_sipc, *hdr, sts);
	if(!sts.ok()) {
	    delete msg;
	    delete hdr;
	    return (getStatus());
	}
	allocated = YES;
    }
    else
	hdr = msg->rhdr();

    client_data->errorDest = hdr->source;

    switch (hdr->cmd) {
    case MTP_ERROR:
	{
	    struct evx_err_msgrec msgp;
	    sts.clear();
	    if (sts.ok()) msg->read_data(&msgp.severity, sizeof(msgp.severity), sts);
	    if (sts.ok()) msg->read_data(&msgp.err_msg_len, sizeof(msgp.err_msg_len), sts);
	    if (sts.ok()) msg->read_data(msgp.error_msg, msgp.err_msg_len, sts);
	    if (!sts.ok()) {
		client_data->status.set(EVXA::BAD_STATUS, "Error EvxioStreamsClientSingle no data in ErrorRespond.\n");
	    }	
	    msg->close_read(sts);
	
	    ErrorMessage(msgp);  
	    ErrorMessageAndModule(msgp, 0);
	}
	break;

    case MTP_ERROR_RESPONSE:
	{
	    evx_err_recv_rec reply;
	    msg->read_data(&reply, sizeof(reply));
	    msg->close_read(sts);

	    ErrorResponseMessage(reply);
	    ErrorResponseMessageAndModule(reply, 0);
	}
	break;

    default:
	fprintf(stderr, "Error ErrorRespond unknown error command 0x%x\n", hdr->cmd);
	msg->close_read(sts);
	break;
    }
 
    //clean up
    if(allocated && msg)
	delete msg;
    if(allocated && hdr)
	delete hdr;
    return (getStatus());
}


//-h- EvxioStreamsClientSingle::SendErrorResponse(err_recv_rec &reply)
//
//    send the error response back to evxio
//
EVXAStatus EvxioStreamsClientSingle::SendErrorResponse(evx_err_recv_rec &reply)
{
    clearStatus(); // clear status object
    STS sts;
    IPC_MSG msg;
    sts.clear();
    msg.write_msg(client_data->error_sipc, client_data->errorDest, MTP_ERROR_RESPONSE, client_data->head, STS_OK);
    msg.write_data(&reply, sizeof(reply), sts);
    msg.close_write(sts);
    if (!sts.ok()) {
	client_data->status.set(EVXA::BAD_STATUS, "Error EvxioStreamsClientSingle::SendErrorResponse: %s\n", sts.msg());
    }
    return getStatus();
}

//--------------------------------------------------------------------------------------------

