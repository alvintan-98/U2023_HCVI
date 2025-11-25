////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 1993 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
// History:
//   12-09-97  RST  Adding static function "selected_objects_into_list()".  This
//                  is to create and take out ApplicationMethods from the list
//                  of objects to be sent to ObjectProcessor.  Also, display
//                  the message about the ApplicationMethods.
//   07-09-98  RST  Taking out ev_central stuff -- ev_central to
//                  ObjectProcessor.  So spawn ObjectProcessor directly.
//   07-03-03  JT   spr#75828 -- Selected ExternalRef object for save, save as
//                  and overlay will result in using __EV_ExternalRef_?? (the
//                  GetFullName since ExternalRef object doesn't have a name).
//                  To be able to save, save as or overlay, we need to send
//                  ObjectProcessor an object name, so we use internal object
//                  name.  Selecting ExternalRef object for save or save as will
//                  act axactly the same way as selecting other type of object
//                  which is to save the object as part of an external ref.
#define HONKIN_BIG 40048

#include "tool_globals.hxx"
#include "include/wnid.hxx"
#include "include/VirtNamePool.hxx"
#ifndef _XmFSelect_h
#include <Xm/FileSB.h>
#endif
#include <unistd.h>
#include <signal.h>
#include <Xm/TextF.h>

#include <Xm/RowColumn.h>


#ifndef OBJMAN_AGENTS_HXX
#include <obj_man_agents.hxx>
#endif

#define MAX_EV_OBJECTS 32000

#include <object_load.hxx>

#define EMPTY_TP "(Empty)"

char ghost_char[3];
Widget compile_off_togglebutton = NULL;
Widget compile_on__togglebutton = NULL;
Widget autobins_off_togglebutton = NULL;
Widget autobins_on__togglebutton = NULL;
Widget extref_off_togglebutton = NULL;
Widget extref_on_togglebutton = NULL;

extern char *tr_program_name;
extern int16 my_sender_id;
extern int16 sender_id;
extern int16 command_id;
extern Gcm *gcm;
extern Widget evaToggleButton;
extern Widget relocateAgentButton;
extern Widget selected_objs_evaToggleButton;
extern Widget selected_objs_relocateAgentButton;
extern Widget topDrawingArea, test_path_text;
extern obj_frame *lowerArea;
extern iCOORD *lowerCoord;
extern evm_popup *m3_popup;    // m3 popup menu  7-8-93 VG

void load_list();  // 9-2-93 VG in ApplicationArea.cxx
void relocate_external_refs (); // 5-12-94 VG
const char *EV_Name_TP_State(EV_TESTPROGSTATE);
void test_prog_map ( Widget, XtPointer, XmAnyCallbackStruct * );
void test_prog_ok ( Widget, XtPointer, XmSelectionBoxCallbackStruct * );
void set_message_text ( Widget, const char* );

void save_selected_objects();
void overlay_selected_objects();
void overlay_file( char* filename, int the_autocompile = 0 , int auto_bins = 0, int makeExtRef = 0 );
void manage_overlay_file();
Widget overlayfileFileSelector = NULL;
void overlay_file_cb ( Widget, XtPointer, XmFileSelectionBoxCallbackStruct * );
void UpdateStatus (const char* string ); //86643 5/12/2004 VG
void AlertStatus (const char* string ); //86643 5/12/2004 VG
void WaitForObjectProcessorDone();

//------------------------------------------------------------------------------
// PURPOSE: To spawn the ObjectProcessor with all the arguments necessary.
// RECEIVE: the_argument - the switch and the fullpath or the object list.
bool RunObjectProcessor( const char* the_argument, int the_autocompile = 0, int auto_bins = 0, int wantExtRef = 0 )
{
const char* ObjProc = ObjectProcessProcessName_Args( the_autocompile, auto_bins, wantExtRef );
      char buf[20000] = "";
      sprintf( buf, "%s%s", ObjProc, EV_NS( the_argument ));

	ObjectProcessorLauncher(buf);
	return true;;
} // RunObjectProcessor */
//------------------------------------------------------------------------------

void relocate_external_refs () // 5-12-94 VG
{
   TR_DEBUG0(OPERATOR_TOOL,BIT_2,0,"(objman) relocate_external_refs() enter");
   SharedMemory::lock shmLock;
   BaseSymbol *obj_list[MAX_EV_OBJECTS];
   ExternalFinderAgent james;
   PerformRelocate bond;
   int num = 0, objects =0;

   // steal objectmanagertool code, we'll give it back later 5-12-94 VG
   for ( num = 0; num<MAX_EV_OBJECTS; num++ ) obj_list[num] = NULL;  // zip list 7-29-93 VG
   objects = EV_GetObjectPtrList( obj_list, MAX_EV_OBJECTS, EV_NOTHING,  NULL, (boolean)FALSE );
   TR_DEBUG1(OPERATOR_TOOL,BIT_2,0,"(objman) relocate_external_refs() found %d objects", objects );
   for ( num = 0; num<objects; num++ )
   {
      if ( james.MarkObject ( (BaseSymbol *)obj_list[num] ) )
      {
         bond.DoIt ( (BaseSymbol *)obj_list[num], ".", ".", NULL );
         TR_DEBUG2(OPERATOR_TOOL,BIT_2,0,"(objman) relocate_external_refs() matched %d %s, modifying",
            num, obj_list[num]->GetFullName() );
      }
   }
   TR_DEBUG0(OPERATOR_TOOL,BIT_2,0,"(objman) relocate_external_refs() enter");
}

void test_prog_ok ( Widget, XtPointer, XmSelectionBoxCallbackStruct *call_data )
{
   char *string = NULL;
   XmStringGetLtoR ( call_data->value, XmSTRING_DEFAULT_CHARSET, &string );

   TR_DEBUG1(OPERATOR_TOOL,BIT_2,0,"(objman)  Enter find_testprog_cb_r(%s)", string);

    int size = EV_NumOfTestProgs();
    int display_size = 0;
    int new_tpnum = -1;
    char name[256];
    char buffer[132];

    if ( size < 10 ) display_size = 10; // make it look like OT 9-2-93 VG
      else display_size = size + 1;

    memset( name, 0, sizeof(name) );
    int i = 0;
    for (i = 0; i < strlen(string); i++)  // check string for ...
          if ( string[i] != 32 ) break;
    if (isdigit(string[i]))
        sscanf( string, "%d %255s", &new_tpnum, name);    // get the test prog number
    else
    {     // illegal input
      AlertStatus ( "Bad test program number" ); // since we can only have 0 now....
              return;
    }

    EV_TestProg *tp_temp = EV_GetTestProgPtr(new_tpnum);
    if ( ( new_tpnum >= 0 ) && ( new_tpnum < size ) && ( tp_temp != NULL) )
    {
        SharedMemory::lock shmLock;
        TR_SwitchTestProgram(new_tpnum);
        load_list();  // 9-2-93 VG in ApplicationArea.cxx
        snprintf ( buffer,sizeof(buffer),"Switched to test program %s", EV_NS(name ));
        UpdateStatus( buffer );
    }
    else
    {
        SharedMemory::lock shmLock;
        TR_SwitchTestProgram(new_tpnum);
        snprintf ( buffer,sizeof(buffer),"switch to test program %d, an empty test program", new_tpnum );
        UpdateStatus( buffer );
    }
    if ( string ) XtFree ( string );
}


void test_prog_map ( Widget selection_dialog, XtPointer, XmAnyCallbackStruct * )
{
  TR_DEBUG0 ( OPERATOR_TOOL,BIT_2,0,"(objman) test_prog_map()");
  SharedMemory::lock shmLock;     // get semaphore
  int i = 0, num = 0;                 // number of objects found in symbol table
  char_list_xt *Items = NULL;  // char list object for converting char** list to motif
  Widget object_names = None;  // Widget ID in selection box dialog
  object_names = XmSelectionBoxGetChild ( selection_dialog, XmDIALOG_LIST );
  XmListDeleteAllItems ( object_names ); // just clear it out, no items
  const char *name = NULL;
  char buffer[80];

  num = EV_NumOfTestProgs() + 1;
  if ( num < 10 ) num = 10; // make it look like OT 9-2-93 VG
  if ( num > 0 ) // lets fill it up, its got contents
  {
     Items = new char_list_xt ( num, OBJECT_NAME_LENGTH ); // create str container
     for ( i=0; i<num; i++ )
     {
         if ( EV_GetTestProgPtr(i) == NULL)  name = EMPTY_TP;
         else
         {
            name = EV_GetTestProgPtr(i)->GetProgName();
            if (name == NULL) name = "";
         }
         sprintf(buffer,"%5d %s",  i, EV_NS(name));
         Items->set_entry ( i, buffer );
     }
     XmListAddItems ( object_names, Items->create_string_table(), num, 0 ); // send it to list widget
     delete Items;  // destroy transport data structures
  }
}

#include <mtplib/mtp_client.hxx>
#include <mtplib/nicif_client.hxx>
void save_as_object_mode( char *filename )  // 7-13-93 VG
{
  TR_DEBUG1 ( OPERATOR_TOOL,BIT_2,0,"(objman) save_as_object_mode(%s)", filename );
  bool bObjProcRun = false;
   {
   SharedMemory::lock shmLock;     // get semaphore
   char buffer[1024];

   if (filename == NULL || filename[0] == '\0')  {
      sprintf ( buffer,"Can not save program. No name defined");
      AlertStatus( buffer );
      return;
   }
   else if (strlen(filename) > (PATH_MAX - 5)) {
     AlertStatus("The file name string length exceeds maximum 1024 bytes");
     return;
   }
   char tmpbuf[PATH_MAX];
   memset(tmpbuf,0,sizeof(tmpbuf));
   const char *eva_str = ".eva";
   const char *evc_str = ".evc";
   const char *deep_copy = "-s";  // as per Reza instruction...  5-17-94 VG
   const char *shallow_copy = "-t";
   const char *copy_mode = NULL;

   int i = strlen(filename);
       if (XmToggleButtonGetState(evaToggleButton))      // check for evc flag set
       {
          EV_CURTP->ResetChangeFlags(EVG_SAVE_TO_CACHE); // Reset flag to indicate save to EVA mode.(Ascii)

          if (XmToggleButtonGetState(relocateAgentButton)) {
	     relocate_external_refs ();
	     copy_mode = deep_copy;  // 5-17-94 VG
          }
          else copy_mode = deep_copy; //shallow_copy;

          if (((i > 4) && (strcmp(&filename[i-4],eva_str) != 0))
		|| (strlen(filename) <= 4)  )  {
               snprintf( tmpbuf, sizeof(tmpbuf), "%s %s.eva", EV_NS(copy_mode), EV_NS(filename));
          }
          else {
	    snprintf( tmpbuf, sizeof(tmpbuf), "%s %s", EV_NS(copy_mode), EV_NS(filename));
          }
          TR_DEBUG2 ( OPERATOR_TOOL,BIT_2,0,"(objman) save_as_object_mode(%s) EVA str = %s", filename, tmpbuf );
       }
       else
       {
          EV_CURTP->SetChangeFlags(EVG_SAVE_TO_CACHE); // Set flag to indicate save to EVC mode.(Cache)
	  if (( EV_CURTP->GetProgNumber() != 0 ) || ( EV_NumOfTestProgs() > 1 )) {
	    AlertStatus ("Can only save Cache Test Program when one program loaded in program 0" );
	    return;
	  }
          if (((i > 4) && (strcmp(&filename[i-4],evc_str) != 0))
		|| (strlen(filename) <= 4)  )  {
               snprintf( tmpbuf, sizeof(tmpbuf), "-s %s.evc", EV_NS(filename));
          }
          else {
               snprintf( tmpbuf, sizeof(tmpbuf), "-s %s", EV_NS(filename));
          }
          TR_DEBUG2 ( OPERATOR_TOOL,BIT_2,0,"(objman) save_as_object_mode(%s) EVC str = %s", filename, tmpbuf );
       }

       EV_CURTP->EVXStateNotification(EVX_PROGRAM_SAVING, "Program saving");
       my_sender_id = ev_create_new_wnid(getenv("DISPLAY"),WindowID,EV_X_OT);
       sender_id = my_sender_id;
       command_id = 1;
       EV_CURTP->SetDir( filename );
       set_message_text ( test_path_text, EV_CURTP->GetDir() );
       TR_DEBUG2 ( OPERATOR_TOOL,BIT_2,0,"(objman) save_as_object_mode(%s) sending : %s", filename, tmpbuf );
       strcpy( tr_sp->envif_filename, tmpbuf + 3 );
       bObjProcRun = RunObjectProcessor( tmpbuf );
   }

   if (bObjProcRun)
   {
	   WaitForObjectProcessorDone();
	   SharedMemory::lock shmLock;     // get semaphore
{
   STS sts;
   SOCK_IPC* socket = MTP_Client::GetSocket( eNicif, sts );
   NICIF_CLIENT nc( socket, ( int )tr_sp->test_head + 1, sts );
   if( !sts.ok() ) return;

   sts.clear();
   nc.set_program_path( EV_NS( tr_sp->envif_filename ), sts );
   sts.clear();
}
       EV_CURTP->EVXStateNotification( EVX_PROGRAM_SAVED,
                                       EV_NS( tr_sp->envif_filename ));
   }
       TR_DEBUG1 ( OPERATOR_TOOL,BIT_2,0,"(objman) save_as_object_mode(%s) exit", filename );
}


//******************************************************************************
static const char* selected_objects_into_list( int& the_object_saved, VNamePool* the_list )
{
  int count = 0;
  Source_Selection* ss = Source_Selection::instance();
  ss->reset_all();
  static char buf[ HONKIN_BIG];
  memset( buf, 0, sizeof( buf ));
  const char *node_name = NULL;
  tree_node **copyb = NULL;
  int num = 0, nn = 0;

  num = lowerArea->select_number();
  TR_DEBUG1 ( OPERATOR_TOOL,BIT_2,0,"(objman)selected_objects_into_list() num = %d", num );
  if ( num > 0 ) // convert to names, then check to see if they are valid objects
    {
      copyb = new tree_node *[num];
      for ( nn=0; nn<num; nn++) copyb[nn] = NULL;
      lowerArea->get_selected_items ( copyb );

      SharedMemory::lock shmLock; // get semaphore
      BaseSymbol* obj = NULL;
      for ( nn=0; nn<num; nn++ )
	{
	  if ( copyb[nn] )
	    {
	      TR_DEBUG2 ( OPERATOR_TOOL,BIT_2,0,
			  "(objman)selected_objects_into_list() obj[%d] = 0x%08X",
			  nn,  copyb[nn]  );
	      if ( copyb[nn]->get_data() )
		{
		  node_name = copyb[nn]->get_data()->GetName();
		  if ( node_name )
		    {
		      obj = TR_FindSymbol( node_name );
		      if ( obj ) /// its real-ish, process...
			{
			  if ( the_list ) the_list->AddName( node_name );
			  strcat( buf, " " );
			  strcat( buf, node_name );
			  count ++; // bump the count
			}
		    }
		  else if( copyb[nn]->get_data()->GetType() == EV_EXTERNAL_REF )
		  {
		     node_name = copyb[nn]->get_data()->GetFullName();
		     if( node_name )
		     {
			obj = TR_FindSymbol( node_name );
			if( obj ) /// its real-ish, process...
			{
			   if( the_list ) the_list->AddName( node_name );
			   strcat( buf, " " );
			   strcat( buf, node_name );
			   count ++; // bump the count
			}
		     }
		  }
		}
	    }
        }
      delete [] copyb;
      copyb = NULL;
    }

  //    for( int row = 0; row < upperArea->get_num_objects(); row++ )
  //    {
  //       const char* name = upperArea->get_string( row, 0, NATURAL_FORMAT );
  //       if( !dll_method_obj( name, upperArea->get_string( row, 3,
  //                                                         NATURAL_FORMAT )))
  //       {
  //          if( the_list ) the_list->AddName( name );
  //          strcat( buf, " " );
  //          strcat( buf, name );
  //       }
  //    } // for

   strcat( buf, "\x0" );

   the_object_saved = count;  // upperArea->get_num_objects() - ss->total_files();
   TR_DEBUG1 ( OPERATOR_TOOL,BIT_2,0,"(objman)selected_objects_into_list()  the_object_saved = %d",
	       the_object_saved  );

   if( ss->total_files() > 0 )
   {
      ss->list_error( "Can not save/load these selected ApplicationMethods", 0 );
      char tmpbuf[HONKIN_BIG] = "";
      if( the_object_saved > 0 )
         snprintf( tmpbuf, sizeof(tmpbuf), "\nThe following %d objects will be saved/loaded:\n"
                  "%s", the_object_saved, EV_NS( buf ));
      else
         snprintf( tmpbuf, sizeof(tmpbuf), "\nNo objects will be saved/loaded." );
      tr_error_handler( ERR_CONTINUE, OPERATOR_TOOL, ERR_TR, "DLL_SS_LISTING_COMMENT", 0,
                        __FILE__, __LINE__, ss->error_result(), tmpbuf );
      if( ss->total_files() >=  0 ) return ""; //upperArea->get_num_objects() ) return "";
   }
   return buf;
} // selected_objects_into_list

//------------------------------------------------------------------------------

void save_as_selected_object_mode( char *filename )  // 7-13-93 VG
{
  TR_DEBUG1 ( OPERATOR_TOOL,BIT_2,0,"(objman) save_as_selected_object_mode(%s)",filename );
  bool bObjProcRun = false;
  if (filename == NULL) return;
  {
  SharedMemory::lock shmLock;     // get semaphore
  int num = 0;
  if ( lowerArea)
    num = lowerArea->select_number ();
  if ( num > 0 )
    {
      int object_saved = 0;
      VNamePool list;
      const char* buf = selected_objects_into_list( object_saved, &list );
      // const char* buf = selected_objects_into_list( object_saved, NULL );
      if( object_saved == 0 ) return;
      char* fullname = strdup( change_extension( filename, ".evo" ));
      EVO_ExternalRef::SetupExternalRef( fullname, list );
      if( fullname ) free( fullname );
      char buffer[HONKIN_BIG];
      sprintf( buffer, "-p %d%s%c", object_saved, buf, '\x0' );		// 32_to_64_porting
      TR_DEBUG2 ( OPERATOR_TOOL,BIT_2,0,"(objman) save_as_selected_object_mode(%s) buffer = %s", filename, buffer );
      EV_CURTP->EVXStateNotification(EVX_PROGRAM_SAVING, "Program saving");
      my_sender_id = ev_create_new_wnid(getenv("DISPLAY"),WindowID,EV_X_OT);
      sender_id = my_sender_id;
      command_id = 1;
      bObjProcRun = RunObjectProcessor( buffer );
    }
  }
  if ( bObjProcRun )
  {
	  WaitForObjectProcessorDone();
	  {
		  SharedMemory::lock shmLock;     // get semaphore
		  EV_CURTP->EVXStateNotification( EVX_PROGRAM_SAVED,
                                     EV_NS( tr_sp->envif_filename ));
	  }
    }
  TR_DEBUG1 ( OPERATOR_TOOL,BIT_2,0,"(objman) save_as_selected_object_mode(%s) exit", filename );
}

void save_object_mode()  // 7-13-93 VG
{
   TR_DEBUG0 ( OPERATOR_TOOL,BIT_2,0,"(objman) save_object_mode()");
   bool bObjProcRun = false;
   char buffer[1024];
   char filename[1024];
   char tmpbuf[1024];
   char save_name[PATH_MAX];
  {
   SharedMemory::lock shmLock;     // get semaphore
   const char *eva_str = ".eva";
   const char *evc_str = ".evc";

   // Save the original to bak file
   const char *temp = EV_CURTP->GetDir();
   if (temp == NULL || temp[0] == 0)  {
      sprintf ( buffer,"Can not save program. No pathname defined");
      AlertStatus( buffer );
      return;
   }

   int i = strlen(temp);
   sprintf(filename,"%s", EV_NS(temp));
   if (!EV_CURTP->TestChangeFlags(EVG_SAVE_TO_CACHE)) {
      if (((i > 4) && (strcmp(&filename[i-4],eva_str) != 0))
	       || (strlen(filename) <= 4)  ) {
	 snprintf( tmpbuf, sizeof(tmpbuf), "%s.eva", EV_NS(filename));
      }
      else {
	 snprintf( tmpbuf, sizeof(tmpbuf), "%s", EV_NS(filename));
      }
   }
   else {
      if (((i > 4) && (strcmp(&filename[i-4],evc_str) != 0))
	       || (strlen(filename) <= 4)  ) {
	 snprintf( tmpbuf, sizeof(tmpbuf), "%s.evc", EV_NS(filename));
      }
      else {
	 snprintf( tmpbuf, sizeof(tmpbuf), "%s", EV_NS(filename));
      }
   }

   memset(save_name,0,sizeof(save_name));

#if defined(NEVER)
   char back_up_name[PATH_MAX];
   memset(back_up_name,0,sizeof(back_up_name));
   sprintf(back_up_name,"%s.bak", EV_NS(temp));
   rename(temp,back_up_name);
#endif

   EV_CURTP->SetDir( tmpbuf );
   XmTextFieldSetString( test_path_text, tmpbuf );

   EV_CURTP->EVXStateNotification(EVX_PROGRAM_SAVING, "Program saving");
   my_sender_id = ev_create_new_wnid(getenv("DISPLAY"),WindowID,EV_X_OT);
   sender_id = my_sender_id;
   command_id = 1;
   // call ev_central to save
   sprintf(save_name,"-s %s", EV_NS(tmpbuf));
   TR_DEBUG1 ( OPERATOR_TOOL,BIT_2,0,"(objman) save_object_mode() save_name = %s ", save_name);
   bObjProcRun = RunObjectProcessor( save_name );
  }
  if (bObjProcRun)
  {
	 WaitForObjectProcessorDone();
	  {
		 SharedMemory::lock shmLock;     // get semaphore
		 EV_CURTP->EVXStateNotification( EVX_PROGRAM_SAVED,
										 EV_NS( tr_sp->envif_filename ));
	  }
  }
   TR_DEBUG1 ( OPERATOR_TOOL,BIT_2,0,"(objman) save_object_mode() exit save_name = %s", save_name);
}

void save_selected_objects()
{
  TR_DEBUG0 ( OPERATOR_TOOL,BIT_2,0,"(objman) save_selected_objects()");
  bool bObjProcRun = false;
  {
  SharedMemory::lock shmLock;     // get semaphore
  int num = 0;
  if ( lowerArea)
    num = lowerArea->select_number ();

  if ( num >0 ) { //    if ( upperArea->get_num_objects() > 0 ) {
    int object_saved = 0;
    const char* buf = selected_objects_into_list( object_saved, NULL );
    if( object_saved == 0 ) return;
    char buffer[HONKIN_BIG];
    sprintf( buffer, "-p %d%s%c", object_saved, buf, '\x0' );	// 32_to_64_porting

    TR_DEBUG1 ( OPERATOR_TOOL,BIT_2,0,"(objman) save_selected_objects() buffer = %s", buffer);
    EV_CURTP->EVXStateNotification(EVX_PROGRAM_SAVING, "Program saving");
    my_sender_id = ev_create_new_wnid(getenv("DISPLAY"),WindowID,EV_X_OT);
    sender_id = my_sender_id;
    command_id = 1;
    bObjProcRun = RunObjectProcessor( buffer );
   }
  }
  if (bObjProcRun)
  {
	  WaitForObjectProcessorDone();
	  {
		  SharedMemory::lock shmLock;     // get semaphore
		  EV_CURTP->EVXStateNotification( EVX_PROGRAM_SAVED,
										  EV_NS( tr_sp->envif_filename ));
	  }
  }
  TR_DEBUG0 ( OPERATOR_TOOL,BIT_2,0,"(objman) save_selected_objects() exit");
}

void load_object_mode( char *tp_name ) // 9-2-93 VG, in load_program.cxx
{
   TR_DEBUG1 ( OPERATOR_TOOL,BIT_2,0,"(objman) load_object_mode( %s )", tp_name );
   bool bObjProcRun = false;
   {
   SharedMemory::lock shmLock;     // get semaphore
   char buffer[132];
   char command_arg[PATH_MAX];
   EV_TESTPROGSTATE state = (EV_TESTPROGSTATE)-1;

   if ( EV_CURTP != NULL ) {
      state = EV_CURTP->GetState();

      if ( state == EV_TP_READY ) {
         my_sender_id = ev_create_new_wnid(getenv("DISPLAY"),WindowID,EV_X_OT);
         sender_id = my_sender_id;
         command_id = 1;
	 memset(command_arg,0,sizeof(command_arg));
	 sprintf(command_arg,"-l %s", EV_NS(tp_name));
         TR_DEBUG2 ( OPERATOR_TOOL,BIT_2,0,"(objman) load_object_mode( %s ), command_arg = %s", tp_name, command_arg );
         bObjProcRun = RunObjectProcessor( command_arg );
      }
      else {
         sprintf ( buffer,"Can not load %s, test program state = %s", EV_NS(tp_name),
              EV_NS(EV_Name_TP_State( (EV_TESTPROGSTATE) state ) ));
	 AlertStatus( buffer );
      }
   }
  }
   if (bObjProcRun)
   {
	   WaitForObjectProcessorDone();
   }
   TR_DEBUG1 ( OPERATOR_TOOL,BIT_2,0,"(objman) load_object_mode( %s ) exit ", tp_name );
}

void overlay_selected_objects()
{
  TR_DEBUG0 ( OPERATOR_TOOL,BIT_2,0,"(objman) overlay_selected_objects()");
  bool bObjProcRun = false;
  {
  SharedMemory::lock shmLock;     // get semaphore
  int num = 0;
  if ( lowerArea)
    num = lowerArea->select_number ();

  if ( num > 0 ) { //    if ( upperArea->get_num_objects() > 0 ) {
    int object_saved = 0;
    const char* buf = selected_objects_into_list( object_saved, NULL );
    if( object_saved == 0 ) return;
    char buffer[HONKIN_BIG];
    sprintf( buffer, "-g %d%s%c", object_saved, buf, '\x0' );	// 32_to_64_porting

    my_sender_id = ev_create_new_wnid(getenv("DISPLAY"),WindowID,EV_X_OT);
    sender_id = my_sender_id;
    command_id = 1;
    // call ev_central to save... hello ? ev_central are you there, hello... hello... hell-o...
    TR_DEBUG1 ( OPERATOR_TOOL,BIT_2,0,"(objman) overlay_selected_objects() buffer = %s", buffer );
    bObjProcRun = RunObjectProcessor( buffer );
  }
 }
  if (bObjProcRun)
  {
	  WaitForObjectProcessorDone();

	  SharedMemory::lock shmLock;     // get semaphore
    // try to stop crashes from obj pointer changes 2-16-01 VG
    load_list();
    UpdateStatus( "Overlayed Selected objects" );
  }
  TR_DEBUG0 ( OPERATOR_TOOL,BIT_2,0,"(objman) overlay_selected_objects() exit");
}

void display_compile_method_radiobox( Widget the_parent )
{
   Widget compile_method = XtVaCreateManagedWidget( "DLLTitle",
                                                    xmRowColumnWidgetClass,
                                                    the_parent, XmNorientation,
                                                    XmHORIZONTAL, XmNmarginHeight,
                                                    0, NULL );
   XmString xmstr = XmStringCreateLtoR( (char*)"Auto Compilation of\nDynamic-Linked Method:",
                                        XmSTRING_DEFAULT_CHARSET );
   XtVaCreateManagedWidget( "DLLTitle", xmLabelWidgetClass, compile_method,
                            XmNlabelString, xmstr, NULL );
   XmStringFree( xmstr );

   Arg argv[1];
   XtSetArg( argv[0], XmNorientation, XmHORIZONTAL );
   Widget compile_method_rb = XmCreateRadioBox( compile_method, (String)"DLLTitle", argv, 1 );

   compile_off_togglebutton = XtVaCreateManagedWidget( "Off",
                                                       xmToggleButtonWidgetClass,
                                                       compile_method_rb, XmNset,
                                                       True, NULL );
   compile_on__togglebutton = XtVaCreateManagedWidget( "On",
                                                       xmToggleButtonWidgetClass,
                                                       compile_method_rb, NULL );

   XtManageChild( compile_method_rb );
   XtManageChild( compile_method );
}

void display_autobins_radiobox( Widget the_parent )
{
   Widget autobins = XtVaCreateManagedWidget( "AutobinTitle",
                                                    xmRowColumnWidgetClass,
                                                    the_parent, XmNorientation,
                                                    XmHORIZONTAL, XmNmarginHeight,
                                                    0, NULL );
   XmString xmstr = XmStringCreateLtoR((char*) "Auto Creation of \nCadence Bins:",
                                        XmSTRING_DEFAULT_CHARSET );
   XtVaCreateManagedWidget( "AutobinTitle", xmLabelWidgetClass, autobins,
                            XmNlabelString, xmstr, NULL );
   XmStringFree( xmstr );

   Arg argv[1];
   XtSetArg( argv[0], XmNorientation, XmHORIZONTAL );
   Widget autobins_rb = XmCreateRadioBox( autobins, (String)"AutobinTitle", argv, 1 );

   autobins_off_togglebutton = XtVaCreateManagedWidget( "Off",
                                                       xmToggleButtonWidgetClass,
                                                       autobins_rb, XmNset,
                                                       True, NULL );
   autobins_on__togglebutton = XtVaCreateManagedWidget( "On",
                                                       xmToggleButtonWidgetClass,
                                                       autobins_rb, NULL );

   XtManageChild( autobins_rb );
   XtManageChild( autobins );
}

void display_extref_radiobox( Widget the_parent )
{
   Widget extref = XtVaCreateManagedWidget( "ExtRefTitle",
                                                    xmRowColumnWidgetClass,
                                                    the_parent, XmNorientation,
                                                    XmHORIZONTAL, XmNmarginHeight,
                                                    0, NULL );
   XmString xmstr = XmStringCreateLtoR((char*) "Create External Reference:",
                                        XmSTRING_DEFAULT_CHARSET );
   XtVaCreateManagedWidget( "ExtRefTitle", xmLabelWidgetClass, extref,
                            XmNlabelString, xmstr, NULL );
   XmStringFree( xmstr );

   Arg argv[1];
   XtSetArg( argv[0], XmNorientation, XmHORIZONTAL );
   Widget extref_rb = XmCreateRadioBox( extref, (String)"ExtRefTitle", argv, 1 );

   extref_off_togglebutton = XtVaCreateManagedWidget( "Off",
                                                       xmToggleButtonWidgetClass,
                                                       extref_rb, NULL );
   extref_on_togglebutton = XtVaCreateManagedWidget( "On",
                                                       xmToggleButtonWidgetClass,
                                                       extref_rb, XmNset, True, NULL );

   XtManageChild( extref_rb );
   XtManageChild( extref );
}

void manage_overlay_file()
{
   TR_DEBUG0 ( OPERATOR_TOOL,BIT_2,0,"(objman) manage_overlay_file()");
   SharedMemory::lock shmLock;

   if ( overlayfileFileSelector == NULL)
   {
      overlayfileFileSelector = enVision_FileSelectionDialog( main_window,
                                                              "ObjectManagerTool" );
      XtAddCallback( overlayfileFileSelector, XmNokCallback, (XtCallbackProc)overlay_file_cb, (XtPointer)0 );
      XtAddCallback( overlayfileFileSelector, XmNcancelCallback, (XtCallbackProc)overlay_file_cb, (XtPointer)1 );

      Widget overlay_options = XtVaCreateManagedWidget( "OptionTitle",
                                                    xmRowColumnWidgetClass,
                                                    overlayfileFileSelector, XmNorientation,
                                                    XmVERTICAL, XmNmarginHeight,
                                                    0, NULL );
      display_compile_method_radiobox( overlay_options );
      display_autobins_radiobox( overlay_options );
      display_extref_radiobox( overlay_options );
   }
   char current_dir[ PATH_MAX ] = "";
   // this seems totally broke, lets simplify to get it to at least display
   // the evo's and evso's  -BB 1/21/03
   //const char* cadence_extension = "|tp|vti";
   //sprintf( current_dir, "%s/*.(evo|evso%s)", EV_NS( GetAIODefaultPath() ),
   //	    cadence_extension );
   sprintf( current_dir, "%s/*.ev*o", EV_NS( GetAIODefaultPath() ) );
   XmString d = XmStringCreateSimple( current_dir );
   XmFileSelectionDoSearch( overlayfileFileSelector, d );
   XtUnmanageChild( overlayfileFileSelector );
   XtManageChild( overlayfileFileSelector );
   TR_DEBUG0 ( OPERATOR_TOOL,BIT_2,0,"(objman) manage_overlay_file() exit ");
}

void overlay_file_cb ( Widget widget, XtPointer client_data, XmFileSelectionBoxCallbackStruct *callback )
{
  TR_DEBUG0 ( OPERATOR_TOOL,BIT_2,0,"(objman) overlay_file_cb()");
  char *text = NULL;
  char *new_filename = NULL;
  // 32_to_64_porting
  intptr_t number = reinterpret_cast<intptr_t>(client_data);

  if ( number == 1) {  // Cancel
     XtUnmanageChild ( widget );
     return;
  }

  if ( XmStringGetLtoR ( callback->value, XmSTRING_DEFAULT_CHARSET, &text ) )
  {
     if (*text)
     {
        if ( evm_need_to_evaluate(text) )
           new_filename = evm_evaluate(text);
         else
           new_filename = text;
     }
     XtUnmanageChild ( widget );
     XmUpdateDisplay(main_window);
     TR_DEBUG1 ( OPERATOR_TOOL,BIT_2,0,"(objman) overlay_file_cb() %s", new_filename );
     overlay_file( new_filename, XmToggleButtonGetState( compile_on__togglebutton ),
                   XmToggleButtonGetState( autobins_on__togglebutton ),
		   XmToggleButtonGetState( extref_on_togglebutton ));
  }
  if ( text ) XtFree ( text );
  TR_DEBUG0 ( OPERATOR_TOOL,BIT_2,0,"(objman) overlay_file_cb() exit");
}

void
overlay_file( char *filename, int the_autocompile, int auto_bins, int wantExtRef )
{
  TR_DEBUG1 ( OPERATOR_TOOL,BIT_2,0,"(objman) overlay_file( %s )", filename);
  bool bObjProcRun = false;
  {
   SharedMemory::lock shmLock;     // get semaphore
   char command_arg[PATH_MAX];
   EV_TESTPROGSTATE state = (EV_TESTPROGSTATE)-1;

   if ( EV_CURTP != NULL ) {
      state = EV_CURTP->GetState();

      if ( state == EV_TP_READY ) {
         my_sender_id = ev_create_new_wnid(getenv("DISPLAY"),WindowID,EV_X_OT);
         sender_id = my_sender_id;
         command_id = 1;
         memset(command_arg,0,sizeof(command_arg));
         sprintf(command_arg,"-o %s", EV_NS(filename));
         TR_DEBUG2 ( OPERATOR_TOOL,BIT_2,0,"(objman) overlay_file( %s ) command_arg = %s ", filename, command_arg );
         bObjProcRun = RunObjectProcessor( command_arg, the_autocompile , auto_bins, wantExtRef );
      }
   }
  }
  if (bObjProcRun)
  {
	  WaitForObjectProcessorDone();
	  SharedMemory::lock shmLock;     // get semaphore
	 // try to stop crashes from obj pointer changes 2-16-01 VG
	 load_list();
	 UpdateStatus( "Overlayed File" );
   }
  TR_DEBUG1 ( OPERATOR_TOOL,BIT_2,0,"(objman) overlay_file( %s ) exit ", filename);
}

