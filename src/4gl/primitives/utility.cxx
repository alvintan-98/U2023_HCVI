////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 1989 by Trillium,            //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    Trillium reserves all rights, title and interest with respect to copying,   //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//
//  utility functions  10/24/89
//  put into common code tree for use in all programs 11/10/89 VG
//  added slope  2/7/90 VG
//  added quadrant 2/21/90 VG
//  fixed line slope function added cosu_to_string and subline functions 7/2/90 VG
//  7/8/91   VG   Gcm enhancement project
//  R5.6  06/19/96 DHJ    LTXtr06412:  Display RevisionData and
//                        remove TARGET_NAME in help revision.
//  ***** DO NOT EDIT WITHOUT REVIEW FROM enVision UI DEPT. ******
//

#include <X11/Xlib.h>

#include <unistd.h>
#ifndef _common_code_hxx_
#endif

#ifndef FM_TOOL_HELP_H
#endif

#include <signal.h>

/* MMC 3/2/94 - add include for sysinfo call */
/* MMC */
#include <TestProg.hxx>
#include <pwd.h>

extern Display* DisplayP;

const char* ev_GetLibraryRevision(); // not in any header files

/////////////////////////////////////////////////////////////////////
// This function will load the tool name and target into the MWM title bar
/////////////////////////////////////////////////////////////////////
// added lib version stuff 4-23-94 VG
#if NEVER

//////////////////////////////////////////////////////////////////////////////
// This function will load the tool name and target into the MWM title bar
//////////////////////////////////////////////////////////////////////////////

void EV_SetToolTitle ( dlg_long window, Display *display,
char *prog_name, char *tester_name, int tcid_number, int
					   test_number,ev_SiteNumber SiteID )
{
  char *title_bar = NULL;
  char tool_str [20];
  char tcid_str [20];
  char tnum_str [60];
  int l0=0, l1=0, l2=0, l3=0;
  struct passwd *pw;

  TR_DEBUG0 (UI_SUPPORT,BIT_0,0,"ENTER EV_SetToolTitle()");

    int l4=0;
    char SiteIDString[64];                                  // multisite work 11-9-94 VG
//    ev_SiteNumber SiteID = EV_CURTP->GetDisplayableSite();  // based strongly on miket work in ev_motif_common.cxx

    if( SiteID == ev_NoSite) sprintf( SiteIDString, "None" );
       else if (SiteID == ev_DisplayableSite ) sprintf( SiteIDString, "Any" );
          else if (SiteID == ev_AllSites ) sprintf( SiteIDString, "All" );
	    else sprintf( SiteIDString,"%d",(int)SiteID );

     sprintf ( tool_str, "%s %d .", EV_NS(prog_name),test_number );
//     sprintf ( tcid_str, "%d(0x%X):%s", tcid_number, tcid_number, cuserid(0) ); // removed 11-8-93 VG at JW's request

     pw = getpwuid( getuid() );
    char buf_passw[1024];
    int rc;
    struct passwd password;
    struct passwd *pw;

    rc = getpwuid_r(getuid(), &password, buf_passw, 1024, &pw);

    if (pw != NULL)
    {
            errno = rc;
    }
     sprintf ( tcid_str, "%d:%s",  tcid_number, EV_NS(pw->pw_name ? pw->pw_name : "USER" ));
     free( (char *)pw );

     tcid_str[59] = '\0';
     if ( ( EV_CURTP != NULL) && (EV_CURTP->GetProgName() != NULL) )
     {
        char tmp[32];
        strncpy(tmp,EV_CURTP->GetProgName(),32);
        tmp[31] = '\0';
        sprintf ( tnum_str, "%s ", EV_NS(tmp) );
     }
     else sprintf(tnum_str, "%d",test_number);

     l0 = strlen ( tool_str );
     l1 = strlen ( tester_name );
     l2 = strlen ( tcid_str );
     l3 = strlen ( tnum_str );
     l4 = strlen ( SiteIDString );

     title_bar = (char*) malloc ( sizeof ( char ) * (l0+l1+l2+l3+l4+7) );
     if (  title_bar )
     {
        sprintf (title_bar,"%s %s:%s:%s:%s", EV_NS(tool_str), EV_NS(SiteIDString), EV_NS(tnum_str), EV_NS(tcid_str), EV_NS(tester_name) );
        TR_DEBUG1 (UI_SUPPORT,BIT_0,0," EV_SetToolTitle() = %s", title_bar);
        XStoreName ( display, window, title_bar);
        free ( title_bar );
     }

      TR_DEBUG0 (UI_SUPPORT,BIT_0,0,"EXIT EV_SetToolTitle()");
}

/////////////////////////////////////////////////////////////////////
// This function will find the Tool Icon bitmap and tell X about it
// This function should be used by tools that don`t use GCM objects, i.e. PatternTool
/////////////////////////////////////////////////////////////////////
Stipple *EV_SetToolIcon (dlg_long window,Display *display,char *bitmap_file,int tool_name)
{
   XWMHints wmhints;
   Stipple *bitmap = NULL;

	TR_DEBUG4 (UI_SUPPORT,BIT_0,0,
				"ENTER EV_SetToolIcon: window = %d, display = %d,bitmap_file = %s,tool_name = %d",
				window,display,bitmap_file,tool_name);
  	bitmap = new Stipple ( bitmap_file, display, window ); //
	if (bitmap != NULL)
	{
    		if (bitmap->stipple_pixmap != NULL)
		{
      			wmhints.flags = IconPixmapHint;
      			wmhints.icon_pixmap = bitmap->stipple_pixmap;
      			XSetWMHints( display, window, &wmhints );
			TR_DEBUG1 (UI_SUPPORT,BIT_0,0,"EXIT EV_SetToolIcon: return bitmap = %x",bitmap);
			return (bitmap);
   		}
		else
		{
			delete bitmap;
			bitmap = NULL;
    			tr_error_handler( ADVISORY,statement_id(tool_name),TR,"ICONBM",0,__FILE__,__LINE__,EV_NS(bitmap_file));
			TR_DEBUG1 (UI_SUPPORT,BIT_0,0,"EXIT EV_SetToolIcon: return bitmap = %x",bitmap);
			return (bitmap);
		}
	}
	tr_error_handler(ADVISORY,statement_id(tool_name),TR,"ICONBM",0,__FILE__,__LINE__,EV_NS(bitmap_file));
	TR_DEBUG1 (UI_SUPPORT,BIT_0,0,"EXIT EV_SetToolIcon: return bitmap = %x",bitmap);
	return (bitmap);
}


#endif

/////////////////////////////////////////////////////////////////////
//
//   slope of line function
//
//   Inputs
//     - 2 x,y integer pairs that define a line
//
//   Outputs
//     - returns float slope value
//
// Tommie Berry changes 4-25-91
//
/////////////////////////////////////////////////////////////////////

//float line_slope ( int x1, int y1, int x2, int y2 ) // return slope of line
//{
//   if (x1 == x2) return ( 0.0 ); //  slope of ZERO !!!!
//   if (y1 == y2) return ( -100000000.0 ); // slope of infinity, we will use -100,000,000 instead.
//   float xdiff = x2-x1;
//   if ( xdiff == 0.0 ) return ( 0.0 );
//   float ydiff = y2-y1;
//   if ( ydiff == 0.0 ) return ( -100000000.0  ); // bad, bad, bad things !!
//   return ( ydiff/xdiff ); // return slope of line
//}

/////////////////////////////////////////////////////////////////////
//
//   subline - calculates the end points of a line
//
/////////////////////////////////////////////////////////////////////



/////////////////////////////////////////////////////////////////////
//
//   integer min and max functions
//
//   Inputs
//     - 2 integers
//
//   Outputs
//     - return min, max integer values
//
/////////////////////////////////////////////////////////////////////

int imin ( int a, int b ) // integer min function
{
  if (a < b) return (a);  else return (b);
}

int imax (int a, int b ) // integer max function
{
  if (a > b) return (a); else return (b);
}

/////////////////////////////////////////////////////////////////////
//
//   Determines scaling factor
//    - avoids div by zero errors
//
//   Inputs
//     - integer extent
//     - integer min and max values.
//
//   Outputs
//     - float scale factor
//
/////////////////////////////////////////////////////////////////////

float scale_factor (int extent, int min, int max )
{
  if ( max-min == 0 ) return ( 0.0 );  // avoid trap div by zero errors
  if ( extent == 0 ) return ( 0.0 );
  return ( (float)extent /(float) (max - min) );
}



#if NEVER

////////////////////////////////////////////////////////////////////////////////////
void set_ui_text ( dlg_obj text_object, char* string ) // sets a UI string, no callbacks
{
  dlg_long status;

    dlg_set_bool ( text_object, dlg_obj_no_propagate, dlg_true,  &status );  // dont str_dst
    if (string)
      dlg_set_asciz( text_object, dlg_text_value, string, &status );  // write our stuff
    else
      dlg_set_asciz( text_object, dlg_text_value, "", &status );  // write our stuff
    dlg_set_bool ( text_object, dlg_obj_no_propagate, dlg_false, &status );  // enable str_dst
}



////////////////////////////////////////////////////////////////////////////////////
void ev_object_disable (dlg_obj od_object)
{
  dlg_status st;
    dlg_set_bool (od_object,dlg_obj_disable,dlg_true,&st);
}
////////////////////////////////////////////////////////////////////////////////////
void ev_object_enable (dlg_obj od_object)
{
  dlg_status st;
    dlg_set_bool (od_object,dlg_obj_disable,dlg_false,&st);
}
#endif
