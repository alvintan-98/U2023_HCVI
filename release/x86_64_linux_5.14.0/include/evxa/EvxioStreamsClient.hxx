/******************************************************************
 *		Copyright 1999, LTX Corporation, Westwood, MA
 *
 *	Author: Shah Alam
 *	EvxioStreamsClient.hxx
 *
 *
 *      99-05-13  Jim Panopulos  Created.
 *
 ******************************************************************/
#ifndef EvxioStreamsClient_HXX
#define EvxioStreamsClient_HXX

#include "EVXA.hxx"
#include <sys/types.h>
#include <stdlib.h>
#include "TesterConnection.hxx"
#include "EVX_Streams.hxx"
#include "evxa_error_support.h"
#include "EvxioErrorClientTypes.hxx"
#include <string>
#include <vector>



//Forward declarations
class EvxioStreamsClient_IMPL;


//class EvxioStreamsClient
//	This class is the client side of the eim_proc RPC.
//	The methods send out the various commands and the
//	associated data to the server
//
class EvxioStreamsClient
{
private:

  EvxioStreamsClient_IMPL *client_data;
  
  // The following members are not implemented!
  EvxioStreamsClient();
  EvxioStreamsClient(const EvxioStreamsClient&);
  EvxioStreamsClient& operator=(const EvxioStreamsClient&);

  // This function is used to send the error response back to evxio.
  // reply is the struct sent back to evxio.
  EVXAStatus SendErrorResponse(evx_err_recv_rec &reply);


public:
  // constructor
  EvxioStreamsClient(char *tester_name, int headNum);

  // destructor
  virtual ~EvxioStreamsClient();
  
  // Sends a command to initiate a connection to evxio's output
  // client name is the name of the program how it's displayed in the IO Streams GUI
  // Default EV_IO_Type is EV_IO_TYPE_SOCKET
    EVXAStatus ConnectEvxioStreams(TestheadConnection *cxnPtr, char *client_name);

  // Sends a command to initiate a connection to evxio's output
  // client name is the name of the program how it's displayed in the IO Streams GUI
    EVXAStatus ConnectEvxioStreams(TestheadConnection *cxnPtr, char *client_name, EV_IO_TYPE io_type);

  // Add the evxio stream(s) specified in streamList to this client's enabled streams.
  EVXAStatus addStreams(TestheadConnection *cxnPtr, EVXA_ULONG streamList);

  // Remove the evxio stream(s) specified in streamList from this client's enabled streams.
  EVXAStatus deleteStreams(TestheadConnection *cxnPtr, EVXA_ULONG streamList);

  // Enable only those streams indicated in streamList to this client.
  EVXAStatus setStreams(TestheadConnection *cxnPtr, EVXA_ULONG streamList);

  // Return the list of evxio streams currently enabled for this client.
  EVXA_ULONG getStreams(TestheadConnection *cxnPtr);

  // Disable all evxio streams to this client.
  EVXAStatus clearStreams(TestheadConnection *cxnPtr);

  // Enable those streams that were enabled to this client before the most recent call to
  // clearStreams().  If force is TRUE, always restore the saved streams, if FALSE (the
  // default), only restore the streams if the client's current stream list is still empty.
  EVXAStatus restoreStreams(TestheadConnection *cxnPtr, boolean force = FALSE);

  // returns the socket Id that is connected to evxio.
  // This Id is placed in the application's select() loop.
  int getEvxioSocketId();

  // returns the EV_IO_TYPE
  EV_IO_TYPE getIOType();

  // This function is called from the application's select() loop.
  // this fucntion reads the socket and returns the data through
  // the virtual function EvxioMessage. 
  EVXAStatus streamsRespond(void *data = NULL);

  //This function is used to send the response back to evxio.
  //evxio_repsonse_msg is the string to be sent back to evxio
  EVXAStatus EvxioResponse(const char *evxioResponseMsg);

  EVXAStatus EvxioResponseAndModule(const char *evxioResponseMsg, int iModuleNum);

  //Error Handling
  EVXAStatus getStatus(); 
  const char *getStatusBuffer(); 
  EVXAStatus clearStatus(); 
  
  // This function is called when there is data available from the evxio process.
  // responseNeeded is a flag that is set when data is expected back.
  // responseNeeded = 1 when data is expected back on the socket.
  // responseNeeded = 0 when no data is expected back.
  // responseAquired is a flag that is set when the response has been sent to 
  // evxio.  Since multiple processes can send a response, a flag is used.
  // responseAquired = 1 when response has been received by evxio.
  // responseAauired = 0 when a respsonse has not been received yet.
  // Typically the application will set a variable if responseNeeded and unset
  // the variable when responseAquired is set.
  virtual void EvxioMessage(int responseNeeded, int responseAquired, const char *evxio_msg);

  virtual void EvxioMessageWithType(int responseNeeded, int responseAquired, const char *evxioMsg, MsgDeviceType devType);

  virtual void EvxioMessageWithTypeAndModule(int responseNeeded, int responseAquired, const char *evxio_msg, MsgDeviceType devType, int moduleNum);

  //Error Message Processing

  // Sends a command to initiate a connection to evxio's error output
  EVXAStatus ConnectEvxioError();

  // returns the socket Id that is connected to evxio error output.
  // This Id is placed in the application's select() loop.
  int getErrorSocketId();

  // This function is a helper function to get button labels created based on severity.
  int ErrorButtons(struct evx_err_msgrec *msgp, EVX_ERR_SEVERITY &severity, std::vector<std::string> &buttonList, std::string &severityText);

  // This function is called from the application's select() loop.
  // this fucntion reads the socket and returns the data through
  // the virtual function call ErrorMessage. 
  EVXAStatus ErrorRespond(void *data = NULL);

  // This function is used to package the response back to evxio.
  // errorResponseType is the error type responded to.
  EVXAStatus ErrorResponse(ErrorResponseType type);

  EVXAStatus ErrorResponseAndModule(ErrorResponseType type, int moduleNum = -1);

  // This function is called when there is an error available from the evxio process.
  virtual void ErrorMessage(evx_err_msgrec errMsg);

  virtual void ErrorMessageAndModule(evx_err_msgrec errMsg, int moduleNum);

  //  This funciton is called when the response to an error is available from the evxio process.
  virtual void ErrorResponseMessage(evx_err_recv_rec reply);

  virtual void ErrorResponseMessageAndModule(evx_err_recv_rec reply, int moduleNum);

};   // class EvxioStreamsClient

#endif // EvxioStreamsClient_HXX

