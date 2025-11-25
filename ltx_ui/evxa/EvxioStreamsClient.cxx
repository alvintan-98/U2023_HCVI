/******************************************************************
 *		Copyright 1999, LTX Corporation, Westwood, MA
 *
 *	Author: Shah Alam
 *	EvxioStreamsClient.cxx
 *
 *      99-05-13  Jim Panopulos  Created
 *
 ******************************************************************/

#include <unistd.h>
#include <include/cmds.h>
#include <evxa/EVXAInternalStatus.hxx>
#include <include/evxio.hxx>
#include <include/io_cmds.h>
#include <evxa/EvxioStreamsClient.hxx>
#include <signal.h>
#include <string>
#include <cassert>

#include "EVXAHelper.hxx"
#include <sys/types.h>
#include <stdlib.h>
#include <sys/ioctl.h>

#include "evxa/MutexSupport.hxx"

// See AddModulePrefix() implementation in ProgramControl.cxx
char* AddModulePrefix(const int ndxModule, const char* szText, char* buffer);

static pthread_mutex_t escMutex = PTHREAD_RECURSIVE_MUTEX_INITIALIZER_NP;

//class EvxioStreamsClient_IMPL
class EvxioStreamsClient_IMPL
{
private:
  EvxioStreamsClient_IMPL();
  EvxioStreamsClient_IMPL(const EvxioStreamsClient&);
  EvxioStreamsClient_IMPL& operator=(const EvxioStreamsClient&);

public:
  EvxioStreamsClient_IMPL(char *tester_name, int headNum) 
    : evxio_sipc(NULL),
      stream_reply(NULL),
      error_sipc(NULL),
      fakeServer(0),
      fakeClient(0),
      fakeErrorServer(0),
      fakeErrorClient(0)
  {
    fakeServer.listen();
    fakeClient.setPort(fakeServer.getPort());
    fakeClient.connect("localhost");

    fakeErrorServer.listen();
    fakeErrorClient.setPort(fakeErrorServer.getPort());
    fakeErrorClient.connect("localhost");

    strcpy(name, "");     // The client name is set when ConnectEvxioStreams() is called.

    if ((headNum != 1) && (headNum != 2))
    {
      status.set(EVXA::BAD_STATUS,"constructor: EvxioStreamsClient  Bad head '%d' (must be 1 or 2)\n",head);
      return;
    }
    
    head = headNum;
    errorDest = 0;
    if(tester_name != NULL)
      strcpy(testerName, tester_name);

    io_type = EV_IO_TYPE_SOCKET;  // default for compatibility.
    
  }

  ~EvxioStreamsClient_IMPL()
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

  EVXAStatus createEvxioStreamsSingleObjs(char *tester_name, int headNum, EvxioStreamsClient* pEvxioStreamsClient)
  {
      EVXAStatus status = EVXAHelper::getInstance().getImaConfig();
      if (status != EVXA::OK)
          return status;
    
      if (!(EVXAHelper::getInstance().isSimNameReady()))
      {
          EVXAHelper::getInstance().prepSimNames();
      }
      for (unsigned int i = 0; i < EVXAHelper::getInstance().getNumberOfModules(); ++i)
      {
          char* simName = (char*)EVXAHelper::getInstance().getSimName(i).c_str();
          UnisonEvxioStreamClient* pStreamsClient = new UnisonEvxioStreamClient(simName, headNum, pEvxioStreamsClient, i);
          m_EvxioStreamsClientSingleVec.push_back(pStreamsClient);
      }
      return status;
  }

  bool createProcessThread()
  {
      pthread_attr_t attr;
      if(pthread_attr_init(&attr) != 0)
      {
          return false;
      }
      if(pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_JOINABLE) != 0)
      {
          return false;
      }
      if(::pthread_create(&m_thread, &attr, asyncHandlerStreamsIMA, this))
      {
          return false;
      }
      return true;
  }

  bool createErrorThread()
  {
      pthread_attr_t attr;
      if(pthread_attr_init(&attr) != 0)
      {
          return false;
      }
      if(pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_JOINABLE) != 0)
      {
          return false;
      }
      if(::pthread_create(&m_Errorthread, &attr, asyncHandlerErrorIMA, this))
      {
          return false;
      }
      return true;
  }


  static void* asyncHandlerErrorIMA(void* arg)
  {
      sigset_t sigset;
      sigemptyset(&sigset);
      sigaddset(&sigset, SIGINT);
      pthread_sigmask(SIG_BLOCK, &sigset, 0);

      EvxioStreamsClient_IMPL* pThis = (EvxioStreamsClient_IMPL*)arg;
      assert(pThis != NULL);

      fd_set fdRD;
      int nMaxFD;

      while (1)
      {
          ::pthread_testcancel();

          nMaxFD = 0;

          //set file descriptor sets
          FD_ZERO(&fdRD);

          //retrieve async sockets
          int asyncFd;
          for(size_t i = 0; i < pThis->m_EvxioStreamsClientSingleVec.size(); ++i)
          {
              asyncFd = pThis->m_EvxioStreamsClientSingleVec[i]->getErrorSocketId();
              if (asyncFd <= 0)
                  return 0;

              FD_SET(asyncFd, &fdRD);
              nMaxFD = (nMaxFD > asyncFd) ? nMaxFD : asyncFd;
          }

          struct timeval tv;
          tv.tv_sec = 0;
          tv.tv_usec = 100000;
          if (::select((int)nMaxFD + 1, &fdRD, 0, 0, &tv) <= 0)
              continue;

          for(size_t i = 0; i < pThis->m_EvxioStreamsClientSingleVec.size(); ++i)
          {
              int socketId = pThis->m_EvxioStreamsClientSingleVec[i]->getErrorSocketId();
              if (FD_ISSET(socketId, &fdRD))
                  pThis->m_EvxioStreamsClientSingleVec[i]->ErrorRespond();
          }
      }
      return 0;
  }

  static void* asyncHandlerStreamsIMA(void* arg)
  {
      sigset_t sigset;
      sigemptyset(&sigset);
      sigaddset(&sigset, SIGINT);
      pthread_sigmask(SIG_BLOCK, &sigset, 0);
        
      EvxioStreamsClient_IMPL* pThis = (EvxioStreamsClient_IMPL*)arg;
      assert(pThis != NULL);
        
      fd_set fdRD;
      int nMaxFD;
        
      while (1)
      {
          ::pthread_testcancel();
        
          nMaxFD = 0;
        
          //set file descriptor sets
          FD_ZERO(&fdRD);
        
          //retrieve async sockets
          int asyncFd;
          for(size_t i = 0; i < pThis->m_EvxioStreamsClientSingleVec.size(); ++i)
          {
              asyncFd = pThis->m_EvxioStreamsClientSingleVec[i]->getEvxioSocketId();
              if (asyncFd <= 0)
                  return 0;
        
              FD_SET(asyncFd, &fdRD);
              nMaxFD = (nMaxFD > asyncFd) ? nMaxFD : asyncFd;
          }
        
          struct timeval tv;
          tv.tv_sec = 0;
          tv.tv_usec = 100000;
          if (::select((int)nMaxFD + 1, &fdRD, 0, 0, &tv) <= 0)
              continue;
        
          //determine which StateNotificationSingle should process input
          for(size_t i = 0; i < pThis->m_EvxioStreamsClientSingleVec.size(); ++i)
          {
              int socketId = pThis->m_EvxioStreamsClientSingleVec[i]->getEvxioSocketId();
              if (FD_ISSET(socketId, &fdRD))
                  pThis->m_EvxioStreamsClientSingleVec[i]->streamsRespond();
          }
      }
      return 0;
  }

  int CloseU2ESocket()
  {
      char buff[1024];
      sprintf(buff, "/tmp/U2EEvxioStreamClient.%d", getpid());
      unlink(buff);
      return (evxio_sipc != NULL) ? evxio_sipc -> sid() : -1;
  }

  char name[MAX_CLIENT_NAME+1];     // the name that evxio will use to identify this client
  EVXA_ULONG saved_streams;  // the list of streams enabled at the time clearStreams()
                                    // is called.  (Used to restore the stream list)
  SOCK_IPC *evxio_sipc;  // this is the connection to the evxio streams.
  DSP_HDR *stream_reply; // this is the DSP_HDR used to send replys back to evxio.
  int head;              // this is the head we are connecting to.
  char testerName[1024];      // this is the tester we are connecting to.
  EVXAInternalStatus status;  //Internal status
  SOCK_IPC *error_sipc;  // this is the connection to the evxio error stream.
  int errorDest;

  std::vector<UnisonEvxioStreamClient*> m_EvxioStreamsClientSingleVec;
  bool m_bIMA;
  bool m_ProcessThreadCreated;
  bool m_ProcessErrorThreadCreated;
  pthread_t m_thread;
  pthread_t m_Errorthread;
  ServerSocket fakeServer;
  ClientSocket fakeClient;
  ServerSocket fakeErrorServer;
  ClientSocket fakeErrorClient;
  EV_IO_TYPE io_type;
};  


//-h- EvxioStreamsClient::EvxioStreamsClient(char *testerName, int headNum)
//
//
//   Constructor
//
EvxioStreamsClient::EvxioStreamsClient(char *tester_name, int headNum) 
  : client_data(new EvxioStreamsClient_IMPL(tester_name, headNum))
{ EvxaMutex mutexLock(escMutex);
    client_data->m_bIMA = false;
}

//-h- EvxioStreamsClient::~EvxioStreamsClient()
//
//
//   Destructor
//
EvxioStreamsClient::~EvxioStreamsClient()
{ EvxaMutex mutexLock(escMutex);
  if(client_data != NULL)
  {
    delete client_data;
    client_data = NULL;
  }
}

//-h- EvxioStreamsClient::ConnectEvxioStreams(TestheadConnection *cxnPtr, char *client_name)
//
//    Send the command to initiate a connection to evxio's output streams.
//
EVXAStatus EvxioStreamsClient::ConnectEvxioStreams(TestheadConnection *cxnPtr, char *client_name)
{ EvxaMutex mutexLock(escMutex);
  {
      CONN_MSG cxmsg;
      STS sts;
      LTXService service = eEvxio;
      clearStatus(); // clear status object
    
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
        client_data->status.set(EVXA::BAD_STATUS,"ConnectEvxioStreams TestheadConnection pointer is NULL\n");
  }
  return(getStatus());
}


//-h- EvxioStreamsClient::ConnectEvxioStreams(TestheadConnection *cxnPtr, char *client_name, EV_IO_TYPE io_type)
//
//    Send the command to initiate a connection to evxio's output streams.
//
EVXAStatus EvxioStreamsClient::ConnectEvxioStreams(TestheadConnection *cxnPtr, char *client_name, EV_IO_TYPE io_type)
{ EvxaMutex mutexLock(escMutex);
  if (io_type >= EV_IO_TYPE_END) {
      client_data->status.set(EVXA::BAD_STATUS,"EVXAStatus EV_IO_TYPE out of range\n");
      return(getStatus());
  }
  client_data->io_type = io_type;
  return ConnectEvxioStreams(cxnPtr, client_name);
}


//-h- EvxioStreamsClient::addStreams(TestheadConnection *cxnPtr, unsigned int streamList)
//
//    Add the evxio stream(s) specified in streamList to this client's enabled streams.
//
EVXAStatus EvxioStreamsClient::addStreams(TestheadConnection *cxnPtr, EVXA_ULONG streamList)
{ EvxaMutex mutexLock(escMutex);

  clearStatus(); // clear status object
  {
      if(cxnPtr != NULL)
      {
      CONN_MSG cxmsg;
        cxnPtr->clearStatus();
        cxnPtr->addStreams(client_data->name, client_data->io_type, streamList);
        return(cxnPtr->getStatus());
      }
      else
        client_data->status.set(EVXA::BAD_STATUS,"addStreams TestheadConnection pointer is NULL\n");
  }

  return(getStatus());
}


//-h- EvxioStreamsClient::deleteStreams(TestheadConnection *cxnPtr, unsigned int streamList)
//
//    Remove the evxio stream(s) specified in streamList from this client's enabled streams.
//
EVXAStatus EvxioStreamsClient::deleteStreams(TestheadConnection *cxnPtr, EVXA_ULONG streamList)
{ EvxaMutex mutexLock(escMutex);

  clearStatus(); // clear status object
  {
      if(cxnPtr != NULL)
      {
        cxnPtr->clearStatus();
        cxnPtr->deleteStreams(client_data->name, client_data->io_type, streamList);
        return(cxnPtr->getStatus());
      }
      else
        client_data->status.set(EVXA::BAD_STATUS,"deleteStreams TestheadConnection pointer is NULL\n");
  }

  return(getStatus());
}


//-h- EvxioStreamsClient::setStreams(TestheadConnection *cxnPtr, unsigned int streamList)
//
//    Enable only those streams indicated in streamList to this client.
//
EVXAStatus EvxioStreamsClient::setStreams(TestheadConnection *cxnPtr, EVXA_ULONG streamList)
{ EvxaMutex mutexLock(escMutex);

  clearStatus(); // clear status object
  {
      if(cxnPtr != NULL)
      {
        cxnPtr->clearStatus();
        cxnPtr->setStreams(client_data->name, client_data->io_type, streamList);
        return(cxnPtr->getStatus());
      }
      else
        client_data->status.set(EVXA::BAD_STATUS,"setStreams TestheadConnection pointer is NULL\n");
  }

  return(getStatus());
}


//-h- EvxioStreamsClient::getStreams(TestheadConnection *cxnPtr)
//
//    Return the list of evxio streams currently enabled for this client.
//
EVXA_ULONG EvxioStreamsClient::getStreams(TestheadConnection *cxnPtr)
{ EvxaMutex mutexLock(escMutex);

  EVXA_ULONG streams = 0;

  clearStatus(); // clear status object
  {
      if(cxnPtr != NULL)
      {
        cxnPtr->clearStatus();
        streams = cxnPtr->getStreams(client_data->name, client_data->io_type);
      }
      else
        client_data->status.set(EVXA::BAD_STATUS,"getStreams TestheadConnection pointer is NULL\n");
  }

  return streams;
}


//-h- EvxioStreamsClient::clearStreams(TestheadConnection *cxnPtr)
//
//    Disable all evxio streams to this client.
//
EVXAStatus EvxioStreamsClient::clearStreams(TestheadConnection *cxnPtr)
{ EvxaMutex mutexLock(escMutex);

  clearStatus(); // clear status object
  {
      if(cxnPtr != NULL)
      {
        cxnPtr->clearStatus();
        client_data->saved_streams = cxnPtr->getStreams(client_data->name, client_data->io_type);
        if (cxnPtr->getStatus() == EVXA::OK)
            cxnPtr->setStreams(client_data->name, client_data->io_type, 0);
        return(cxnPtr->getStatus());
      }
      else
        client_data->status.set(EVXA::BAD_STATUS,"clearStreams TestheadConnection pointer is NULL\n");
  }

  return(getStatus());
}


//-h- EvxioStreamsClient::restoreStreams(TestheadConnection *cxnPtr)
//
//    Enable those streams that were enabled to this client before the most recent call to
//    clearStreams().  If force is TRUE, always restore the saved streams, if FALSE (the
//    default), only restore the streams if the client's current stream list is still empty.
//
EVXAStatus EvxioStreamsClient::restoreStreams(TestheadConnection *cxnPtr, boolean force )
{ EvxaMutex mutexLock(escMutex);

  clearStatus(); // clear status object
  {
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
        client_data->status.set(EVXA::BAD_STATUS,"restoreStreams TestheadConnection pointer is NULL\n");
  }

  return(getStatus());
}


//-h- EvxioStreamsClient::getEvxioSocketId()
//
//    get the socket descriptor number for evxio
//
int EvxioStreamsClient::getEvxioSocketId()
{
  EvxaMutex mutexLock(escMutex);

	  if(client_data) {
		if(client_data->evxio_sipc == NULL) 
		  return -1;
	  
		return (client_data->evxio_sipc->sid());
	  }
  return -1;
}


//-h- EvxioStreamsClient::getIO_Type()
//
//    get the socket descriptor number for evxio
//
EV_IO_TYPE EvxioStreamsClient::getIOType()
{ EvxaMutex mutexLock(escMutex);
  EV_IO_TYPE io_type {};
  {
    io_type = client_data->io_type;
  }
  return io_type;
}


//-h- EvxioStreamsClient::streamsRespond(void *data)
//
//    respond to the socket descriptor for evxio streams.
//    go get the data and send it to EvxioMessage.
//
EVXAStatus EvxioStreamsClient::streamsRespond(void *data)
{ EvxaMutex mutexLock(escMutex);
  bool esocket_error = false;

  clearStatus(); //clear status object.
  static int responseNeeded = 0; //if question is asked the response is needed.
  int responseAquired = 0; //if some client answered then responseAquired.

  DSP_HDR Hdr;
  DSP_HDR *msgHdr;
  DSP_HDR msgHdrStorage;
  IPC_MSG ipc_msgStorage;
  BOOL eoc = NO;
  STS sts;
  union { /* no endian issue since ioMsg.seek is not used in this code */
    IO_WRITE_T ioMsg;
    char data[1025];
  } buf;
  
  //read the DSP_HDR and get the data
  IPC_MSG *ipc_msg = (IPC_MSG *)data;
  if(ipc_msg == NULL) {
    ipc_msg = &ipc_msgStorage;
    msgHdr = &msgHdrStorage;
    ipc_msg ->read_msg(client_data->evxio_sipc, *msgHdr, sts);
    if(!sts.ok() || esocket_error) {
      client_data->CloseU2ESocket();
      return (EVXA::CONNECTION_RESET);
    }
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
  int moduleNum = -1;  
  if(client_data->evxio_sipc != NULL) {//have a valid connection to evxio
    switch (msgHdr->cmd) {
    case IO_FFLUSH:  
      {
	client_data->stream_reply->cmd = IO_R_FFLUSH;
	sts.clear();
	ipc_msg->write_msg (client_data->evxio_sipc, *client_data->stream_reply, sts);
	if (!sts.ok())
	  client_data->status.set(EVXA::BAD_STATUS,"Error streamsRespond EvxioStreamsClient write_msg: %s\n", sts.msg());
	sts.clear();
	ipc_msg->close_write(sts);
	if(!sts.ok())
	  client_data->status.set(EVXA::BAD_STATUS,"Error streamsRespond EvxioStreamsClient close_write: %s\n", sts.msg());
      }
    // cascade
    case IO_WRITE:
      {
	sts.clear();
	ipc_msg->read_data(buf.data, msgHdr->len, sts);
	if(!sts.ok())
	  client_data->status.set(EVXA::BAD_STATUS,"Error streamsRespond EvxioStreamsClient read_data: %s\n", sts.msg());
	 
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
	  client_data->status.set(EVXA::BAD_STATUS, "Error streamRespond EvxioStreamsClient Unknown Device in I/O read: %X\n", msgHdr->dest);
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
	client_data->status.set(EVXA::BAD_STATUS, "Error streamsRespond EvxioStreamsClient read_msg: %s\n", sts.msg());
	return (getStatus());
      }
      
      MsgDeviceType devType2(Hdr.dest, (const char*)getDSP_MSGDeviceName(Hdr.dest));
      int moduleNum2 = -1;  
      if(Hdr.cmd != DSP_DATA)
	client_data->status.set(EVXA::BAD_STATUS, "Error respond EvxioStreamsClient cmd != DSP_DATA\n");
      sts.clear();
      if(Hdr.len) { //data to be read
	ipc_msg->read(buf.data, Hdr.len, sts);
	buf.data[Hdr.len] = '\0';
	EvxioMessage(responseNeeded, responseAquired, buf.data);
	EvxioMessageWithType(responseNeeded, responseAquired, buf.data, devType2);
	EvxioMessageWithTypeAndModule(responseNeeded, responseAquired, buf.data, devType2, moduleNum2);
      }
      else
	client_data->status.set(EVXA::BAD_STATUS, "Error EvxioStreamsClient no data in continuation.\n");
	
      sts.clear();
      eoc = Hdr.eoc;
      if(eoc == TRUE)
	ipc_msg->close_read(sts);
    }
  }
  else
    client_data->status.set(EVXA::BAD_STATUS,"Error respond EvxioStreamsClient no valid evxio connection.\n");
    
  return (getStatus());

}


//-h- EvxioStreamsClient::EvxioResponse(const char *evxioResponseMsg)
//
//    send the response back to evxio
//
EVXAStatus EvxioStreamsClient::EvxioResponse(const char *evxioResponseMsg)
{ EvxaMutex mutexLock(escMutex);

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
  msg.write((char *)evxioResponseMsg, strlen(evxioResponseMsg), sts);
  if(!sts.ok())
    client_data->status.set(EVXA::BAD_STATUS,"EvxioResponse write: %s\n", sts.msg());
    
  //close write
  sts.clear();
  msg.close_write(sts);
  
  return(getStatus());
}

EVXAStatus EvxioStreamsClient::EvxioResponseAndModule(const char *evxioResponseMsg, int iModuleNum)
    { EvxaMutex mutexLock(escMutex);
        EVXAStatus status;
            status = EvxioResponse(evxioResponseMsg);

        return status;
    }

//-h- int EvxioStreamsClient::getStatus()
// 
// 	Return the status code
//
EVXAStatus EvxioStreamsClient::getStatus()
    { EvxaMutex mutexLock(escMutex);
        return(client_data->status.code());
    
    }


//-h- const char *EvxioStreamsClient::getStatusBuffer()
//
//	Return the status buffer
//
const char *EvxioStreamsClient::getStatusBuffer() 
    { EvxaMutex mutexLock(escMutex);

    static char buffer[2000];
    {
        return(client_data->status.buffer());
    }
    return buffer;
    }


//-h- int EvxioStreamsClient::clearStatus() 
//
//	Clear the status and return the status code
//

EVXAStatus EvxioStreamsClient::clearStatus()
    { EvxaMutex mutexLock(escMutex);
        {
            client_data->status.force(EVXA::OK, "\0");
            return (client_data->status.code());
        }

    }


//-h- EvxioStreamsClient::EvxioMessage(int responseNeeded, responseAquired, const char *evxio_msg)
//
//    Default virtual member function
//
void EvxioStreamsClient::EvxioMessage(int, int, const char *)
{
}

void EvxioStreamsClient::EvxioMessageWithType(int, int, const char *, MsgDeviceType)
{
}

void EvxioStreamsClient::EvxioMessageWithTypeAndModule(int, int, const char *, MsgDeviceType, int)
{
}

// Error Message routines

//-h- EvxioStreamsClient::ConnectEvxioError()
//
//    Send the command to initiate a connection to evxio's Error output.
//
EVXAStatus EvxioStreamsClient::ConnectEvxioError()
{ EvxaMutex mutexLock(escMutex);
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
    }
    return(getStatus());
}


//-h- EvxioStreamsClient::getErrorSocketId()
//
//    get the socket descriptor number for evxio error stream
//
int EvxioStreamsClient::getErrorSocketId()
{ EvxaMutex mutexLock(escMutex);
    if(client_data) {
	if(client_data->error_sipc == NULL) {
	    return -1;
	} 
	return (client_data->error_sipc->sid());
    }
    return -1;
}


//-h- EvxioStreamsClient::errorButtons()
//
//    generate the button list for this msgrec.
//
int EvxioStreamsClient::ErrorButtons(struct evx_err_msgrec *msgp, EVX_ERR_SEVERITY &severity, std::vector<std::string> &buttonList, std::string &severityText)
{ EvxaMutex mutexLock(escMutex);
    /** 
	EVX_ERR_ADVISORY: no button, no pop up (advisory_list)
	EVX_ERR_WARNING:  no button, but pop up (error_list) 
	EVX_ERR_DIALOG_YES_NO: 5 buttons, Yes, Yes to All, No, No to All and Reset (yes_no_list)
	EVX_ERR_CRITICAL: no button, but pop up (severe_list)
	EVX_ERR_FATAL:    1 button called Reset (fatal_list)
	  
    */

    if(msgp == NULL) {
	return 0;
    }

    // clear the button vector
    // Need to stuff buttonList.
    buttonList.erase(buttonList.begin(), buttonList.end());

    severity = msgp->severity;

    switch (severity) {

    case EVX_ERR_ADVISORY:
	{
	    severityText = "ADVISORY";
	}
	break;

    case EVX_ERR_DIALOG_YES_NO:
	{
	    buttonList.push_back("Yes");
	    buttonList.push_back("No");
	    buttonList.push_back("Yes to All");
	    buttonList.push_back("No to All");
	    buttonList.push_back("Reset");
	    severityText = "WARNING";
	}
	break;

    case EVX_ERR_DIALOG_OK:
	{
	    buttonList.push_back("Acknowledge");
	    severityText = "WARNING";
	}
	break;
		
    case EVX_ERR_WARNING:
	{
	    severityText = "WARNING";
	}
	break;

    case EVX_ERR_CRITICAL:
	{
	    severityText = "CRITICAL";
	}
	break;

    case EVX_ERR_FATAL:
	{
	    buttonList.push_back("Reset");
	    severityText = "FATAL";
	}
	break;

    default:
	{
	    buttonList.push_back("Unknown");
	    severityText = "Unknown";
	}
	break;
    }
    return 1;
}


//-h- EvxioStreamsClient::ErrorMessage()
//
//    default virtual ErrorMessage.
//
void EvxioStreamsClient::ErrorMessage(evx_err_msgrec errMsg)
{
}

void EvxioStreamsClient::ErrorMessageAndModule(evx_err_msgrec errMsg, int moduleNum)
{
}

//-h- EvxioStreamsClient::ErrorResponseMessage()
//
//    default virtual ErrorResponseMessage.
//
void EvxioStreamsClient::ErrorResponseMessage(evx_err_recv_rec reply)
{
}

void EvxioStreamsClient::ErrorResponseMessageAndModule(evx_err_recv_rec reply, int moduleNum)
{
}

//-h- EvxioStreamsClient::ErrorRespond(void *data)
//
//    respond to the socket descriptor for evxio error streams.
//    go get the data and send it to ErrorMessage.
//
EVXAStatus EvxioStreamsClient::ErrorRespond(void *data)
{ EvxaMutex mutexLock(escMutex);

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
	    return (EVXA::CONNECTION_RESET);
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
	    msgp.error_msg[msgp.err_msg_len] = '\0';
	    if (!sts.ok()) {
		client_data->status.set(EVXA::BAD_STATUS, "Error EvxioStreamsClient no data in ErrorRespond.\n");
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


//-h- EvxioStreamsClient::EvxioResponse(const char *evxioResponseMsg)
//
//    send the response back to evxio
//
EVXAStatus EvxioStreamsClient::ErrorResponse(ErrorResponseType type)
{ EvxaMutex mutexLock(escMutex);
    return (ErrorResponseAndModule(type));
}

EVXAStatus EvxioStreamsClient::ErrorResponseAndModule(ErrorResponseType type, int moduleNum)
{
EvxaMutex mutexLock(escMutex);
    clearStatus(); // clear status object
    struct evx_err_recv_rec reply; 
    memset( &reply, 0, sizeof( reply ));
 
   switch (type) {
   case err_NoneButton:
       reply.mtype = EVX_NON_RETURN_COMMAND; // NORMAL_TYPE;
       reply.button_type = EVX_NO_BUTTON_PRESS; //CONT_BUTTON;
       reply.mtext[0] = 1;
       break;
   case err_YesButton:
       reply.mtype = EVX_NORMAL_TYPE;
       reply.button_type = EVX_YES_BUTTON;
       reply.mtext[0] = 1;
       break;
   case err_NoButton:
       reply.mtype = EVX_NORMAL_TYPE;
       reply.button_type = EVX_NO_BUTTON;
       reply.mtext[0] = '\0';
       break;
   case err_AbortButton:
       reply.mtype = EVX_ABORT_TYPE;
       reply.button_type = EVX_ABORT_BUTTON;
       reply.mtext[0] = '\0';
       break;
   case err_ResetButton:
       reply.mtype = EVX_NORMAL_TYPE;
       reply.button_type = EVX_RESET_BUTTON;
       reply.mtext[0] = '\0';
       break;
   case err_Reset1Button:
       reply.mtype = EVX_NORMAL_TYPE;
       reply.button_type = EVX_RESET_BUTTON;
       reply.mtext[0] = '\0';
       break;
   case err_ContButton:
       reply.mtype = EVX_NORMAL_TYPE;
       reply.button_type = EVX_CONT_BUTTON;
       reply.mtext[0] = 1;
       break;
   case err_Cont1Button:
       reply.mtype = EVX_NORMAL_TYPE;
       reply.button_type = EVX_CONT1_BUTTON;
       reply.mtext[0] = 1;
       break;
   case err_AckButton:
       reply.mtype = EVX_NORMAL_TYPE;
       reply.button_type = EVX_ACK_BUTTON;
       reply.mtext[0] = 1;
       break;
   default:
       break;
   }
       SendErrorResponse(reply);

   return getStatus();
}


//-h- EvxioStreamsClient::SendErrorResponse(evx_err_recv_rec &reply)
//
//    send the error response back to evxio
//
EVXAStatus EvxioStreamsClient::SendErrorResponse(evx_err_recv_rec &reply)
{
EvxaMutex mutexLock(escMutex);
    clearStatus(); // clear status object
    STS sts;
    IPC_MSG msg;
    sts.clear();
    msg.write_msg(client_data->error_sipc, client_data->errorDest, MTP_ERROR_RESPONSE, client_data->head, STS_OK);
    msg.write_data(&reply, sizeof(reply), sts);
    msg.close_write(sts);
    if (!sts.ok()) {
    client_data->status.set(EVXA::BAD_STATUS, "Error EvxioStreamsClient::SendErrorResponse: %s\n", sts.msg());
    }
    return getStatus();
}

//--------------------------------------------------------------------------------------------
