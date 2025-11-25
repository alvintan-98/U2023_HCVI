////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 1997
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      dll_Foreman.cxx
// Created:     Nov 04, 1997
//
// Description: To pack and unpack the message of linking or unlinking the
//              ApplicationMethod for the Foreman.
//
// History:     Date        Comments
//              --------    ----------------------------------------------------
//              11/04/97    Initial implementation by rajanee
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <ghost_msgstruct.hxx>
#include <mtplib/mtp_client.hxx>

#include <ShmptrNamePool.hxx>
#include <dll_method.hxx>


//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
// PURPOSE: To pack the name, the filename, the link/unlink indication, and the
//          prompt indication for the Foreman.  
// RECEIVE: the_mid_name  - the name of the mid
//          the_filename  - the name of the file
//          the_close     - the link/unlink indication
//          the_no_prompt - the prompt indication
//          the_unlink_all - to unlink all the methods
void packing_msg_for_foreman( const char* the_mid_name,
                              const char* the_filename,
                              short       the_close,
                              short       the_no_prompt,
			      short       the_unlink_all )
{
   exec_msg message;     memset( &message, 0, sizeof( message ));
  int close_int = the_close;
  int prompt_int = the_no_prompt;
  
  message.mtype = EXEC_DLL_METHOD; // don't care about the other fields 
  message.p1    = 0;     // doing stuff for methodTool/ObjectProcessor
  message.p2    = the_unlink_all;
  
  //send message to EIM_Proc
  
  STS sts;
  IPC_MSG  msg;
  SOCK_IPC* our_sock = MTP_Client::GetSocket(eForeman,sts);

  sts.clear();
  if(our_sock != NULL) {
    msg.write_msg(our_sock, 1, EV_INTERTOOL, 1, 1, sts);
    if(!sts.ok()) {
      fprintf(stderr, "ERROR: packing_msg_for_foreman write_msg: %s\n", sts.msg());
      return;
    }
    
    //write message struct
    sts.clear();
    msg.write_data((void*)&message, sizeof(message), sts);
    if(!sts.ok()) {
      fprintf(stderr, "ERROR: packing_msg_for_foreman write_data: %s\n", sts.msg());
      return;
    }
    
    //write the syncronous flag
    boolean syncronous = FALSE;
    sts.clear();
    msg.write_data((void*)&syncronous, sizeof(syncronous), sts);
    if(!sts.ok()) {
      fprintf(stderr, "ERROR: packing_msg_for_foreman write_data sync: %s\n", sts.msg());
      return;
    }

    //write the_mid_name
    sts.clear();
    msg.write_lstr((NC_TEXT)the_mid_name, sts);
    if(!sts.ok()) {
      fprintf(stderr, "ERROR: packing_msg_for_foreman witr_lstr mid_name: %s\n", sts.msg());
      return;
    }

    //write the filename
    sts.clear();
    msg.write_lstr((NC_TEXT)the_filename, sts);
    if(!sts.ok()) {
      fprintf(stderr, "ERROR: packing_msg_for_foreman witr_lstr file_name: %s\n", sts.msg());
      return;
    }

    //write the_close
    sts.clear();
    msg.write(close_int, sts);
    if(!sts.ok()) {
      fprintf(stderr, "ERROR: packing_msg_for_foreman write the_close: %s\n", sts.msg());
      return;
    }

    //write the_no_prompt
    sts.clear();
    msg.write(prompt_int, sts);
    if(!sts.ok()) {
      fprintf(stderr, "ERROR: packing_msg_for_foreman write the_no_prompt: %s\n", sts.msg());
      return;
    }
  

     //close write
    sts.clear();
    msg.close_write(sts);
    if(!sts.ok()) {
      fprintf(stderr, "ERROR: packing_msg_for_foreman close_write: %s\n", sts.msg());
      return;
    }
  }
 
} // packing_msg_for_foreman */


//------------------------------------------------------------------------------
bool is_ExternalInterfaceMid( const char* the_filename,
                              bool        the_lookupInSharedMemory )
{
   // So assume that this is not from our own application methods
   if(( strstr( the_filename, Source_Selection::CUSTOMER_TM ) == NULL ) &&
      ( strstr( the_filename, Source_Selection::COMMON_TM ) == NULL ))
   {
      if( !the_lookupInSharedMemory ) return true;

      return allInstalledMethods( the_filename, EV_MID_EXT_INTF );
   }

   if( strstr( the_filename, "EIM.evso" )) return true;
   if( strstr( the_filename, "curiMethod.evso" )) return true;
   return false;
}

//==============================================================================
/*************************************************************************
sending_all_open_evsofile can be called 2 different ways.
The 1st is by Ev_exec sending a message to EIM_Proc to send the evso files.
This way this function opens a socket and talks with EIM_PRoc.
The other way this function is called is by EIM_Proc starting the
the communication and opening the socket.  This function is then used
to send a reply to the same socket.
replyToMsg is the flag that is used to determine which way this function
is used.  The default is PassedMsg=NULL and replyToMsg=0.
************************************************************************/

void sending_all_open_evsofile(IPC_MSG *PassedMsg, int replyToMsg )
{
  const ShmptrNamePool* dll_path_string = 0;

#if defined(PHASE_EXEC_LIB)     // this can only be in the Ev_exec.
  dll_path_string = get_all_dll_path();
#endif

  if( dll_path_string == 0 ) return;

  IPC_MSG *msg = NULL;
  IPC_MSG *NewMsg = new IPC_MSG();
  STS sts;

  if(replyToMsg == 0) { //need to do this if sending new message
    exec_msg message;        memset( &message, 0, sizeof( message ));
    message.mtype = EXEC_DLL_METHOD; // don't care about the other fields 
    message.p1    = 1;               // sending all the open evso files.

    sts.clear();
    SOCK_IPC* our_sock = MTP_Client::GetSocket( eForeman, sts );

    sts.clear();
    if( our_sock == NULL )
      {
        if( NewMsg ) delete NewMsg;
	return;
      }
    msg = NewMsg;
 
    msg->write_msg( our_sock, 1, EV_INTERTOOL, 1, 1, sts );
    if( !sts.ok() )
      {
	fprintf( stderr, "ERROR: sending_all_open_evsofile write_msg: %s\n",
		 sts.msg() );
        if( NewMsg ) delete NewMsg;
	return;
      }

    // write message struct
    sts.clear();
    msg->write_data(( void* )&message, sizeof( message ), sts );
    if( !sts.ok() )
      {
	fprintf( stderr, "ERROR: sending_all_open_evsofile write_data: %s\n",
		 sts.msg() );
        if( NewMsg ) delete NewMsg;
	return;
      }
    
    // write the syncronous flag
    boolean syncronous = FALSE;
    sts.clear();
    msg->write_data(( void* )&syncronous, sizeof( syncronous ), sts );
    if( !sts.ok() )
      {
	fprintf( stderr, "ERROR: sending_all_open_evsofile write_data sync: %s\n",
		 sts.msg() );
        if( NewMsg ) delete NewMsg;
	return;
      }

  }

  else { //use existing message and send a reply back on that socket
    msg = PassedMsg;

    sts.clear();
    msg->reply(STS_OK,sts);
    if(!sts.ok()) {
      fprintf(stderr, "ERROR sending_all_open_evsofile reply: %s\n", sts.msg());
      if( NewMsg ) delete NewMsg;
      return;
    }
  }

  int total_files = dll_path_string->NumNames();
  sts.clear();
  msg->write( total_files, sts );
  if( !sts.ok() )
    {
      fprintf( stderr, "ERROR: sending_all_open_evsofile write total_files: %s\n",
               sts.msg() );
      if( NewMsg ) delete NewMsg;
      return;
    }

  for( int ii = 0; ii < total_files; ii++ )
    {
      const char* filename = dll_path_string->GetName( ii );
      if( filename && filename[0] && is_ExternalInterfaceMid( filename, true ))
	{
	  char buffer[ PATH_MAX ] = "";
	  strcpy( buffer, filename );
	  sts.clear();
	  msg->write_lstr(( NC_TEXT )buffer, sts );
	  if( !sts.ok() )
            fprintf( stderr, "ERROR: sending_all_open_evsofile write_lstr "
                     "filename[%d]: %s\n", ii, sts.msg() );
	}
    } // for

  //close write
  sts.clear();
  msg->close_write( sts );
  if( !sts.ok() )
    fprintf( stderr, "ERROR: sending_all_open_evsofile close_write: %s\n",
	     sts.msg() );

  if( NewMsg ) delete NewMsg;

} // sending_all_open_evsofile

//==============================================================================
