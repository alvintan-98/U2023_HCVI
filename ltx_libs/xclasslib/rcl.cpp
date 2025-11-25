/* Revision History:
 *
 *  99-12-01    jhj     LTXun07690: Upgrade to handle Unix or internet sockets.
 *  99-10-11    yux     Free portinfo in the first condtructor to prevent MLK
 *  99-09-10    yux     Add delete "context" in the destructor
 *  96-10-07    tomb    Resolve compilation messages reported by insight of
 *                      insure++ 3.0 (SPR 9376).
 *  96-04-04    INNA    SPR 8587 - fixed compiler's warning messages.
 *  96-02-07    dano    SPR 7798 - RCL_SERVER const. to pass NULL to CONTEXT creation.
 *  95-11-13    sherryl SPR 7785/7786 - added destructor for RCL so that the 
 *                      sock_ipc will be deleted and the file descriptor closed.
 *                      Also, removed delete[] from ::send since the allocated space
 *                      will now be taken care of in the destructor.
 *  95-11-06    dano    Added delete[] to ::send to avoid big leak.
 *  95-11-02    jfs     Removed unused variables to get rid of warnings for
 *                         SPR 7726.
 *  95-04-24    sherryl Look for environment variable first for all tools, not just tif.
 *  15-Dec-94   sherryl In rcl_action close connection when get EOF.
 *                      Default tool_name to "" if NULL.
 *  07-Oct-94   wendy   Added environment var search if tool is tif
 *  23-May-94   alb     gnu: added prototype for gethostname
 *  94-Apr-21   alski   Fixed bug in RCL::RCL, it didn't pass sts onto
 *                      the setup() calls.
 *  94-Apr-13   wendy   Fixing RCL so that debug messages are 
 *                          turned on based on DEBUG class.
 *  94-Apr-06   alski   Fixing RCL such that attempts to talk to a
 *                      tool that is not available fail.
 *  94-Mar-07   alski   Made it register with the hostname and port.
 *                      This will allow tools running on diferent
 *                      machines displaying to a common machine to talk
 *                      via RCL.
 *  94-Feb-04   judd    Dropped 2nd parameter to CONTEXT CTOR which 
 *                      is defaulted anyway.
 *  94-Feb-02   alski   Changed the usage of uname, which doesn't exist
 *                      under Apollo's BSD to use gethostname().
 *  94-Feb-02   judd    Adding further debug information.
 *  94-Jan-10   judd    Converted to use SOCK_IPC class.
 *  93-Apr-26   judd    Shouldn't assume that the command ends with
 *                      a '\n' in 'rcl_action'.  Must write trailing
 *                      '\0' in 'RCL::send'.
 *  93-Feb-21   judd    Unixified: Using 'memcpy' instead of 'bcopy'.
 *  91-Oct-06   judd    Updated for X11R4/Motif1.1.
 *  91-??-????  judd    Created.
 */

#include <stdio.h>
// #include <libc.h>
// #include <osfcn.h>
#include <string.h>
#include <unistd.h>

#include <sys/types.h>
#include <sys/socket.h>

#include "include/rcl.hxx"
#include "include/debug.hxx"
#include "include/mem_strm.hxx"

static const char *propertyFormat = "LTX_%s_RCL";
static const char *propertyValueFormat = "%s - %d"; 


class RCL_INTERNAL
{
public:
   RCL_CALLBACKPROC command_callback;
   XtAppContext     appContext;
   SOCK_IPC *       sockIpc;
   XtInputId        inputId;
   INT              connection;
   IPC_MSG          msg;
   
   CTOR RCL_INTERNAL (RCL_CALLBACKPROC callback, XtAppContext context) 
   {
      command_callback = callback;
      appContext       = context;
      sockIpc          = 0;
      inputId          = 0;
      connection       = 0;

   };
};

/*-h-   VOID RCL::receive (TEXT ** response, STS &sts)
 *
 *      response    - the response from the server to the previously sent
 *                    command
 *      sts         - the status of the operation
 *
 *      This method receives the 'response' from the remote command line server.
 *      The pointer returned must be freed using the free() system call. Returns
 *      NULL in certain error conditions.
 */
VOID *RCL::receive (STS &sts)
{
    IPC_MSG     msg;
    DSP_HDR	resp_msg;
	MEM_STRM	m_strm(sts);

        TEXT str_data[MAX_MBUF];
        memset(str_data, 0, sizeof(str_data));
	
	ltx_debug ("rcl", "Getting response\n");
	
	// Make sure the connection is made.
	if (sock_ipc == NULL)
	   {
		   sts.error (STS_ERROR, "RCL::receive: Command line connection not established");
		   return (NULL);
	   }
	
	// Read until there is an end-of-command response.
	resp_msg.eoc = NO;
	while (!resp_msg.eoc)
            {
            // Read a message.
            msg.read_msg (sock_ipc, resp_msg, sts);
            if (!sts.ok ())
                break;

            // Get data.
            msg.read_data (str_data, resp_msg.len);
            
            // Write the data to the memory stream.
            m_strm.write_data (str_data, resp_msg.len, sts);
            }
	
	// Return a copy of the MEM_STRM buffer.
	return (m_strm.data_to_buffer (sts));
}

/*-h-   VOID RCL::send (TEXT * command, BOOL response_expected, STS &sts)
 *
 *      command           - command to be sent to server
 *      response_expected - indicates that the client is going to wait for some
 *                          type of response
 *      sts               - the status of the operation
 *
 *      This method sends the 'command' to the remote command line server.
 */
VOID RCL::send (TEXT * command, BOOL response_expected, STS &sts)
{
   // See if the RCL channel is valid.
   if (sock_ipc == NULL)
	   {
		   sts.error (STS_ERROR, "RCL::send: channel to tool not open");
		   return;
	   }
   
   IPC_MSG ipc_msg;
   DSP_HDR dsp_hdr;

   dsp_hdr.source = 0;
   dsp_hdr.dest = 0;
   dsp_hdr.cmd = 0;
   dsp_hdr.status = response_expected;

   ipc_msg.write_msg (sock_ipc, dsp_hdr);
   ipc_msg.write_data (command, strlen(command)+1);
   ipc_msg.close_write (sts);

   ltx_debug ("rcl", "Sent command \"%s\"\n", command);
};

/*-h-    RCL::RCL (TEXT * tool_name, STS &sts)
 *
 *      tool_name   - name of server
 *      sts         - the status of the object
 *
 *      This constructor creates a connection to the remote command line
 *      of the server denoted by 'tool_name'.
 */
 RCL::RCL (const char *tool_name, STS &sts)
{
   CONTEXT context;
   TEXT *str;

   if ( !tool_name )
       tool_name = "";
      
	ltx_debug.set_debug_flags(getenv("DEBUG"));

   TEXT buffer[1024];
   sprintf (buffer, propertyFormat, tool_name);

   static TEXT * portinfo;
     if((str = getenv(buffer)))
         {
         portinfo=strdup(str);
         }
     else
       context.get_property (buffer, &portinfo);

   ltx_debug ("rcl", "Retrieved port info = \"%s\"\n", portinfo);
   
   // If the returned property length is 0, the property is not defined.
   if (!portinfo || strlen (portinfo) == 0)
	   {
		   sts.error (STS_ERROR, "RCL::RCL: tool named \"%s\" is not running",
					  tool_name);
                   //if (portinfo)    XFree (portinfo);
		   sock_ipc = NULL;
		   return;
	   }
   
   TEXT	hostname [MAX_PNAME + 1];
   int  port;
   
   sscanf (portinfo, propertyValueFormat, hostname, &port);
   //if (portinfo)    free(portinfo);
   sock_ipc = new SOCK_IPC ();
   if (ltx_debug ("rcl"))
        sock_ipc->setup (hostname, port,YES, sts);
   else
        sock_ipc->setup (hostname, port, NO, sts);
}

/*-h-   RCL::~RCL ()
 *
 *  If the sock_ipc is set then a file descriptor is in use for the socket.
 *  delete the sock_ipc which will close the socket and free the file descriptor.
 *  Also, any memory allocated for a write buffer will be properly deleted.
 */
 RCL::~RCL ()

{
    if (sock_ipc)
        {
        delete sock_ipc;
        sock_ipc = NULL;
        }
}

/*-h-   VOID rcl_action (RCL_INTERNAL *internak, int * fid, XtInputId * inputId)
 *
 *      rcl_internal        -   contains connection info for the RCL
 *      fid                 -   the stream being monitored for activity
 *      input_id            -   the id from a previous XtAddInput
 *
 *      This function reads the next command from the file denoted by 'fid' and 
 *      sends the command to the callback function denoted by 'command_callback'.
 *      On end-of-file, the 'inputId' is removed from the monitored input list.
 */
static VOID rcl_action (RCL_INTERNAL * internal, int *, XtInputId *)
{
    STS sts;

    DSP_HDR dspMessage;
    IPC_MSG ipc_msg;
    TEXT str_data[MAX_MBUF];
    memset(str_data, 0, sizeof(str_data));

    ipc_msg.read_msg (internal->sockIpc, dspMessage, sts);
    
    if (sts.code() == (STS_SOCK_EOF | 0)) // i.e., if EOF 
        {
        close(internal->connection);
        XtRemoveInput (internal->inputId);
        delete internal;
        }
   else if (!sts.ok ())
        {
        printf ("%s\n", sts.msg ());
        exit (1); //s this can't be right
        }
   else

       {
       ipc_msg.read_data (str_data, dspMessage.len);

       ltx_debug ("rcl", "Incoming command: %s\n", str_data);

	  // Setup the ipc message used in responses.
	  internal->msg.write_msg (internal->sockIpc, 0, 0, 0, 0, sts);
	  
	  // Call the registered callback.
      (internal->command_callback) (str_data, (BOOL)dspMessage.status, internal);
	  
    
    }

}

/*-h-   VOID accept_action (VOID_FUNC_TEXT command_callback, int * fid, XtInputId *)
 *
 *      command_callback    -   a function to be executed for each incoming command
 *      fid                 -   the stream being monitored for activity
 *
 *      Activity on the file denoted by 'fid' is deemed to be a connect request.
 *      This callback routine attempts to "accept" the connect request.  A proper
 *      "acceptance" will create another file which will be where the remote 
 *      commands arrive.  Each remote command is to be processed by the callback
 *      denoted by 'command_callback'.
 */
static VOID accept_action (RCL_INTERNAL * rclInternal, int * fid, XtInputId * /* id */)
{
   INT connect = accept (*fid, 0, 0);
   ltx_debug ("rcl", "accepted connection = %d\n", connect);
   if (connect < 0)
      perror ("SOCKET ACCEPT ERROR");
   else
   {
      RCL_INTERNAL * newInternal = new RCL_INTERNAL (rclInternal->command_callback, rclInternal->appContext);
      newInternal->sockIpc = new SOCK_IPC (connect);
      XtInputId id = XtAppAddInput (rclInternal->appContext, connect, (XtPointer) XtInputReadMask, 
				    (XtInputCallbackProc)rcl_action,
				    (XtPointer)newInternal);
      newInternal->inputId = id;
      newInternal->connection = connect;
      ltx_debug ("rcl", "accept id = %x\n", id);
   };
}

/*-h-    RCL_SERVER::RCL_SERVER (TEXT * tool_name, XtAppContext appContext, VOID_FUNC_TEXT command_callback)
 *
 *      tool_name           -   name of tool
 *      command_callback    -   the routine that executes each remote command
 *  
 *      This constructor creates a remote command line server.  The value of 
 *      'tool_name' determines the external name of the server.  Each remote command
 *      arriving at the server is executed by calling the callback denoted by
 *      'command_callback'.
 */
 RCL_SERVER::RCL_SERVER(const char *tool_name, XtAppContext appContext,
                                    RCL_CALLBACKPROC command_callback)
{
   if ( !tool_name )
       tool_name = "";
      
   ltx_debug.set_debug_flags(getenv("DEBUG"));
	
   if (ltx_debug("rcl"))
      sock_ipc.dbg ();
   
   sock_ipc.make_connect_sock (AF_INET);
   
   TEXT buffer[1024];
   sprintf (buffer, propertyFormat, tool_name);
   registryName = (TEXT *)XtNewString(buffer);
   
   context = new CONTEXT(NULL);
   TEXT portinfo[1024];
   TEXT hostname [1024];
   
   gethostname (hostname, sizeof (hostname));
   sprintf (portinfo, propertyValueFormat, hostname, sock_ipc.connect_port ());
   
   context->set_property (registryName, portinfo);
   ltx_debug ("rcl", "Setting <%s> to \"%s\"\n", registryName, portinfo);
   
   INT s = sock_ipc.sid ();

//added this so that the portifno could be passed back to tool
   strcpy(info,portinfo);
   
   ltx_debug ("rcl", "Listening for connections on socket.\n");
   if (listen (s, 5))
      perror ("SOCKET LISTEN ERROR");
   
   RCL_INTERNAL * rclInternal = new RCL_INTERNAL (command_callback, appContext);
   XtAppAddInput (appContext, 
		  s, 
		  (XtPointer) XtInputReadMask, 
		  (XtInputCallbackProc)accept_action, 
		  (XtPointer)rclInternal);
}


/*-h-   DTOR RCL_SERVER::~RCL_SERVER ()
 *  
 *      This destructor ensures that the RCL is unregistered.
 */
DTOR RCL_SERVER::~RCL_SERVER ()
{
   ltx_debug ("rcl", "Deleting RCL server registered by the name %s\n", registryName);
   context->del_property (registryName);
   if (registryName)    XtFree(registryName);
   if (context)    delete context;
}

