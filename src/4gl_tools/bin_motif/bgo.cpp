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
// This file initializes enVision specific UI objects after BX gets done.

#include <tool_globals.hxx>
#include "include/fm_tool_help.h"
#include <Xm/MessageB.h>

#ifdef PURIFY_PURECOV
#include "purecov.h"
#endif /* PURIFY_PURECOV */

#include "stgcore_browser_support/browser_support.h"

static int good_fg[46];  // precacl good contrasting fg colors for bin colors
static int site_fg[46];  // precacl good contrasting fg colors for site bin colors


void set_alert_text ( const char* string ); // 05-12-2004 VG
const char* ev_GetLibraryRevision(); // not in any header files 4-23-94 VG



void recalc_contrasting_fg() // recalc when a xdef color changes 9-24-93 VG
{
   XColor color = XColor(); 
   for( int i = GCM_COLOR_0; i < FT_BIN_COLOR_9+2; i++ )
   {
      color.pixel = gcm->get_color( i );
      color.flags = DoRed|DoGreen|DoBlue;
      XQueryColor ( gcm->get_display(),  gcm->get_cmap(), &color );
      if  ( ( ( color.red * 0.3 ) + ( color.green * .6 ) + ( color.blue * .11 ) ) >  32000 ) // intensity conversion
	{
	  good_fg[i] = gcm->get_color( GCM_BLACK ); 
	  site_fg[i] = gcm->get_color( GCM_WHITE ); // it was backwards, genius. on 24bit X servers
	}
      else
	{
	  good_fg[i] = gcm->get_color( GCM_WHITE );
	  site_fg[i] = gcm->get_color( GCM_BLACK );
	}
   }
}

int get_contrasting_fg ( int gcm_color_index ) // 9-24-93 VG
{
   if ( gcm_color_index >= GCM_COLOR_0 && gcm_color_index < FT_BIN_COLOR_9 + 2 )
      return ( good_fg[gcm_color_index] );
   else return 0;
}

int get_site_fg ( int gcm_color_index ) // 1-6-00 VG
{
  if ( gcm->get_planes() > 8 )
    {
      if ( gcm_color_index >= GCM_COLOR_0 && gcm_color_index < FT_BIN_COLOR_9 + 2 )
	return ( site_fg[gcm_color_index] );
    }
  else
    { 
      return ( get_contrasting_fg ( gcm_color_index ));
    }
  return 0;
}

/****************************************************************************
 *    help_ontool() : this callback will pull up framemaker with the
 *                    ErrorTool help file.
 ***************************************************************************/

void help_ontool()
{
    stgcore::Browser::OpenHelp("Programming_Tools", "section_BinTool");
}

/****************************************************************************
 *    help_index() : this callback will pull up framemaker with the
 *                   Index help file.
 ***************************************************************************/

void help_index()
{
    stgcore::Browser::OpenHelp();
}

/****************************************************************************
 *    help_version() : this callback will pull up an information dialog
 *                     showing the tool name and target.
 ***************************************************************************/

void help_version()
{
   Arg wargs[2];

#ifdef PURIFY_PURECOV
   if ( purecov_is_running() ) {
      purecov_save_data();
      char buf[1024];
      sprintf(buf, "%s/pure/purecov/pcv/%%v.%%p.%%n.pcv", getenv("dt"));
      purecov_set_filename( buf );
   }
#endif /* PURIFY_PURECOV */

   char* szAboutText = GetVersionString(program_name);

   if(szAboutText)
   {
       if (! XtIsRealized(versionMessageBox)) {
          XtUnmanageChild(XmMessageBoxGetChild(versionMessageBox, XmDIALOG_HELP_BUTTON));
          XtUnmanageChild(XmMessageBoxGetChild(versionMessageBox, XmDIALOG_CANCEL_BUTTON));
          XmString mess = XmStringCreateSimple ( szAboutText );
          XtSetArg ( wargs[0], XmNmessageString, mess );
          XtSetValues ( versionMessageBox, wargs, 1 );
          XmStringFree ( mess );
       }
       XtManageChild(versionMessageBox);

       delete[] szAboutText;
   }
}

void initalize_gcm ( Display *dpy, Window wid, const char *program_string )  // generic gcm initialization
{
    TR_DEBUG0 ( OPERATOR_TOOL, BIT_23, 0, "initalize_gcm()");
   if ( wid == 0 ) return;
   if ( gcm != NULL ) return;
   //WindowID = wid; // 08-26-2004 91722 MEM
   //DisplayP = dpy;// 08-26-2004 91722 MEM
   if ( gcm == NULL ) gcm = new Gcm;   // make a Graphics Context Manager
   if ( gcm )  // set up the basics first ...
   {
     gcm->set_display (dpy);
     gcm->set_screen ( DefaultScreen( gcm->get_display()) );
     gcm->set_planes ( XDisplayPlanes ( gcm->get_display(), gcm->get_screen()) );
     gcm->set_cmap   ( DefaultColormap( gcm->get_display(), gcm->get_screen()) );
     if ( gcm->get_planes() > 1 ) gcm->color_init(); // color initialization
     else  gcm->mono_init();
     
     gcm->init_font ( GCM_FONT_5, gcm->get_display(), "-*-*-*-*-*-*-36-*-*-*-*-*-iso8859-*", 
		      "largeFont", program_name );
     gcm->init_font ( GCM_FONT_4, gcm->get_display(), "variable", "titleFont", program_name );
     gcm->init_font ( GCM_FONT_3, gcm->get_display(), "variable", "cellFont", program_name );
     gcm->init_font ( GCM_FONT_2, gcm->get_display(), "variable", "textFont", program_name );
     gcm->init_font ( GCM_FONT_1, gcm->get_display(), "variable", "mainFont", program_name );
     gcm->init_font ( GCM_FONT_0, gcm->get_display(), "variable", "xdefFont", program_name );
                      
     gcm->init_color( 17,  gcm->get_display(), gcm->get_cmap(),"#ff1111", 
                      "radioColor", program_name, GCM_WHITE );
     gcm->init_color( 16,  gcm->get_display(), gcm->get_cmap(),"#CDC1C5", 
                      "inProcessColor", program_name, GCM_WHITE );
     gcm->init_bin_colors( FT_BIN_COLOR_0, program_name );
     gcm->init_color( GCM_COLOR_3, gcm->get_display(), gcm->get_cmap(),"#5F9EA0", 
                      "bgoSelect", program_name, GCM_BLACK );
     gcm->init_color( GCM_COLOR_2, gcm->get_display(), gcm->get_cmap(), "#B6AEA6", 
                      "ReadOnlyColor", program_name, GCM_BLACK );
     gcm->init_color( GCM_COLOR_1, gcm->get_display(), gcm->get_cmap(),"black", 
                      "cellText", program_name, GCM_BLACK );
     gcm->init_color( GCM_COLOR_0, gcm->get_display(), gcm->get_cmap(),"black", 
                      "cellBorder", program_name, GCM_BLACK );
     
     gcm->init_gc ( -1, wid, GCM_FONT_0, 0 ); // init all GCs

     gcm->scan_Xdefaults ( program_string );
     
     gcm->change_font_in_gc ( GCM_FONT_1, GCM_5 );
     gcm->change_font_in_gc ( GCM_FONT_1, GCM_6 );
     gcm->change_font_in_gc ( GCM_FONT_1, GCM_7 );

     gcm->init_standard_cursor ( GCM_CURSOR_0, gcm->get_display(), WindowID, XC_watch ); // creates and loads a cursor  1-16-93
     gcm->init_standard_cursor ( GCM_CURSOR_1, gcm->get_display(), WindowID, XC_dotbox ); // creates and loads a cursor  1-16-93
     gcm->init_standard_cursor ( GCM_CURSOR_2, gcm->get_display(), WindowID, XC_icon ); 
     gcm->init_standard_cursor ( GCM_CURSOR_3, gcm->get_display(), WindowID, XC_sb_v_double_arrow ); 
     gcm->init_standard_cursor ( GCM_CURSOR_4, gcm->get_display(), WindowID, XC_sb_h_double_arrow ); 

     recalc_contrasting_fg(); // recalc when a xdef color changes 9-24-93 VG
   }
}

