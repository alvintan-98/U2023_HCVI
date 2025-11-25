////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//       Confidential and Proprietary.  Copyright (C) 1995 by LTX/Trillium,       //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//  LTX/Trillium reserves all rights, title and interest with respect to copying, //
//  modification or the distribution of such software programs and associated     //
//  documentation.                                                                //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//      ***** DO NOT EDIT WITHOUT REVIEW FROM enVision UI DEPT. ******            //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
#include <Xm/Xm.h>
#include <strings.h>
#include <Xm/Form.h>
#include <Xm/Label.h>
#include <Xm/Text.h>
#include <Xm/FileSB.h>
#include <Xm/MessageB.h>
#include <Xm/SelectioB.h>
#include <Xm/ToggleB.h>
#include <Xm/ScrollBar.h>
#include <Xm/AtomMgr.h>
#include <stdlib.h>
#include <X11/Xlib.h>
#include <stdio.h>
#include <tool_globals.hxx>

void set_message_text ( const char* string ); // 8-4-93 VG
extern bin_array *bin_cache; 

int get_ui_button ( Widget which_button )  //  2-21-95, 9-18-95  VG
{
    return ( (int) XmToggleButtonGetState (which_button) );
}

int get_ui_radio ( Widget  which_arbiter ) // 9-18-95  VG
{
    return ( (int)EVM_get_radio(which_arbiter) );
}

void generate_report()
{
  int flag [8];
  const char *no_input_string = "...";
  char PerCent = '%';
  FILE *fp = stderr; // 3-1-95 VG
  
  flag[0] = get_ui_button(swbinButton);
  flag[1] = get_ui_button(binNameButton);
  flag[2] = get_ui_button(countButton1);
  flag[3] = get_ui_button(maxCountButton);
  flag[4] = get_ui_button(hardwareBinButton);
  flag[5] = get_ui_button(passFailButton);
  flag[6] = get_ui_button(overflowButton);
  flag[7] = get_ui_button(commentButton);
  int comma_separator = True;
  const char * separator = ",";
  
  if ( get_ui_radio ( columnSepBox ) != 1 ) separator = " ";
  
  char *filename = XmTextGetString ( fileNText );
  if ( filename )  // in a file or not ?
    {
      if ( filename[0] == '\0' ) fp = stderr;
      else
        {
	  fp = fopen ( filename, "w" );
	  if ( fp == NULL )
            {
	      fp = stderr;
	      set_message_text ( "Cant open file for output, writing to xterm");
            }
	  //           else fprintf ( stderr, "writing to  `%s` \n", filename );
        }
      free ( (char*) filename );
    }
  else fp = stderr;
  
  
  //
  // If you have data output it
  //
  if ( bin_cache )
    {      
      bin_node * bn = NULL;
      int irow = 0, imax = bin_cache->get_array_length();
      for ( irow = 0; irow<imax; irow++)
	{
	  bn = bin_cache->get_row_by_row ( irow );  
	  if ( bn )
	    {
	      if ( flag[0] ) // swbinButton 
		fprintf(fp, "%d%s", bn->get_sw_bin (), separator );
	      if ( flag[1] ) // binNameButton 
		if (bn->get_name())
		  fprintf(fp, "%s%s", bn->get_name(), separator );
		else
		  fprintf(fp, "%s%s", no_input_string, separator );
	      if ( flag[2] ) // countButton1 
		fprintf(fp, "%d%s", bn->get_bin_count(0), separator );
	      if ( flag[3] ) // maxCountButton
		fprintf(fp, "%d%s", bn->get_max_count(), separator );
	      if ( flag[4] ) // hardwareBinButton 
		fprintf(fp, "%d%s", bn->get_hw_bin(), separator );
	      if ( flag[5] ) // passFailButton
		if (bn->get_pf())
		  fprintf(fp, "PASS%s", separator );
		else
		  fprintf(fp, "FAIL%s", separator );
 	      if ( flag[6] ) // overflowButton 
		if (bn->get_overflow ())
		  fprintf(fp, "BYPASS%s", separator );
		else
		  fprintf(fp, "STOP%s", separator );
	      if ( flag[7] ) // commentButton
		if (bn->get_comment())
		  fprintf(fp, "%s%s", bn->get_comment(), separator );
		else
		  fprintf(fp, "%s%s", no_input_string, separator );
	      fprintf ( fp, "\n" );
	    }
 	}
    }
  if ( fp )
    if ( fp != stderr )
      fclose(fp);
}
