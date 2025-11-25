////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//       Confidential and Proprietary.  Copyright (C) 1993 by LTX/Trillium,       //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//  LTX/Trillium reserves all rights, title and interest with respect to copying, //
//  modification or the distribution of such software programs and associated     //
//  documentation.                                                                //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
// 2-14-94 VG bl7 merge
// 11-1-94 VG Multisite merge - phase 1

#ifndef _bin_frame_hxx_
#include <bin_frame.hxx>
#endif

#define GUESSED_MAX 80
#define TOOL_LAST_COL -7
#define RO_COLOR_INDEX 4
extern bin_array *bin_cache;


void set_message_text ( const char* string ); // 8-4-93 VG
void set_alert_text ( const char* string ); // 05-12-2004 VG
extern Widget colorSelectionBox;
extern Widget graph_config_box; // for binTool graph configuration
static int first_expose = False;
static int main_expose = False; // LTXtr10101 Bin Tool does not display sites until the tool is resized.
static int first_soft_scroll = -1;
static char paste_buffer[512]; // 3-28-94 VG
int get_site_fg ( int gcm_color_index ); // 1-6-00 VG
void display_name_dialog (char *old_string ); // from specTool
void update_graph(); // in enVisionInit.cxx


///
/// sorting controls
///
#define SORT_NOT    0  // unknown, once youre sorting, youre doomed to forever sort.
#define SORT_NATIVE 1  // a column specific native sort.
#define SORT_STRING 2  // simp strcmp
#define SORT_TOMMIE 3  // a special sort which does alphanumerics better

int sorting_mode = SORT_NATIVE; // channels as per spr.1339, if == 1, do alphasort(old mode) 6-8-94 VG
static int sorting_site = 1;  // if not set always sort by using site 1, 02-11-98 JT
static int sort_reverse = 0; // 0 = little to big, 1 = big to little
static int bsort_reverse = 0; // 0 = little to big, 1 = big to little

/******************************************************************/
/* This routine simply finds the 1st digit of a number at the     */
/* end of a string, like : ValBoy123 and inserts 0's to make the  */
/* number have MAXDIG digits, so ValBoy123 becomes ValBoy00123 if */
/* MAXDIG is defined as 5.                                        */

#define MAXDIG 5  /* This is the Maximum number of digits for sort*/
void AddZerosBeforeNumber(char *s)
{
    int len = 0,ix = 0,jx = 0,dig = 0;
    char *left = NULL, *num = NULL;
    left = (char *)malloc(strlen(s)+MAXDIG+1);
    if ( left == NULL )
    {
        fprintf(stderr,"Malloc failed !! out of memory\n");
        return;
    }
    num = (char *)malloc(strlen(s)+MAXDIG+1);
    if ( num == NULL )
    {
        fprintf(stderr,"Malloc failed !! out of memory\n");
        return;
    }
    len=strlen(s);
    ix=len-1;
    while ( (ix>=0) && (s[ix]>='0') && (s[ix]<='9') )
    {
        ix = ix-1;
    }
    ix = ix+1; /* ix points to the 1st digit of number on end of string */
    dig=len-ix; /* number of digits in number */

    //7-30-02 VG allow this condition // if (ix == 0) { return;} /* no change if string is all digits */
    if ( dig >=MAXDIG )
    {
        return;
    } /*only change string if number of digits>MAX*/
    if ( dig == 0 )
    {
        return;
    } /*no digits on end of string, no change*/
    strcpy(num,&s[ix]);
    s[ix]='\0';
    strcpy(left,s);  /* rebuild the new string */
    for ( jx=0; jx < (MAXDIG-dig); jx++ )
    {
        strcat(left,"0");
    }
    strcat(left,num);
    strcpy(s,left);   /* s should have room because it was expanded before */
    if ( left )
    {
        free(left); left = NULL;
    } /* free up this leak */
    if ( num )
    {
        free(num); num = NULL;
    }
    return;
}



//   ####      #     #####  ######           ####   #    #  ######  ######   #####
//  #          #       #    #               #       #    #  #       #          #
//   ####      #       #    #####            ####   ######  #####   #####      #
//       #     #       #    #                    #  #    #  #       #          #
//  #    #     #       #    #               #    #  #    #  #       #          #
//   ####      #       #    ###### #######   ####   #    #  ######  ######     #

site_sheet::site_sheet() : SpreadsheetInterface() ,
  cache_result(NULL),
  cache_serial(NULL),
  cache_sb(NULL),
  cache_hb(NULL),
  loaded_site_sensitive(0),
  selected_site_sensitive(0),
  loco_list(NULL),
  font_used(0),
  menu_control(NULL) // 137221
{
  SetColHeading( SH_NO_HEADING );
  SetRowHeading( SH_NO_HEADING );
  SetDimensions( 64, SITECOL_NUM );
  resync_size();
  cache_result = new char_list(17,80); // LTXun08124 bintool useless when running
  cache_serial = new char_list(17,80);
  cache_sb = new char_list(17,80);
  cache_hb = new char_list(17,80);
  for ( int nn=0; nn<17; nn++ )
    {
      cache_result->set_entry ( nn, "" );
      cache_serial->set_entry ( nn, "" );
      cache_sb->set_entry ( nn, "" );
      cache_hb->set_entry ( nn, "" );
    }
  column_set[0] = SITECOL_NUMBER;  // default display set, loaded is hidden
  column_set[1] = SITECOL_DISPLAYABLE;
  column_set[2] = SITECOL_SELECTED;
  column_set[3] = SITECOL_RESULTS;
  column_set[4] = SITECOL_SERIALNO;
  column_set[5] = SITECOL_SBIN;
  column_set[6] = SITECOL_HBIN;
  column_set[7] = SITECOL_TESTTIME;
  column_set[8] = SITECOL_CUMTIME;
  column_set[9] = SITECOL_NONE;
  int *minWidths = new int[SITECOL_NUM];

  minWidths[0] = get_colwidth ( column_set[0] );
  minWidths[1] = get_colwidth ( column_set[1] );
  minWidths[2] = get_colwidth ( column_set[2] );
  minWidths[3] = get_colwidth ( column_set[3] );
  minWidths[4] = get_colwidth ( column_set[4] );
  minWidths[5] = get_colwidth ( column_set[5] );
  minWidths[6] = get_colwidth ( column_set[6] );
  minWidths[7] = get_colwidth ( column_set[7] );
  minWidths[8] = get_colwidth ( column_set[8] );
  minWidths[9] = get_colwidth ( column_set[9] );

  SetColMinWidths(minWidths, True, 0, SITECOL_NUM, True, True);

  delete [] minWidths;

  font_used = GCM_FONT_1;
  loaded_site_sensitive = 0;
  selected_site_sensitive = 0;


}

site_sheet::~site_sheet()
{
  loco_list = NULL;
  if (cache_result) { delete cache_result; cache_result = NULL; } // LTXun08124 bintool useless when running
  if (cache_serial) { delete cache_serial; cache_serial= NULL; }
  if (cache_sb) { delete cache_sb; cache_sb= NULL; }
  if (cache_hb) { delete cache_hb; cache_hb= NULL; }
  if (menu_control) { delete menu_control; menu_control = NULL; }
}

void site_sheet::set_bin_array ( bin_array *bina )
{
  loco_list = bina;
  if ( loco_list )
    {
      // get latest stats
    }
}

bin_array *site_sheet::get_bin_array ()
{
  return loco_list;
}

Boolean site_sheet::StoreCellText(int row, int col, const char* str, char, SHUndoEvent* )
{
  if ( loco_list && loco_list->get_test_state() > BIN_TEST_STATE_BRK ) // dont allow changes while executing!
    {                        // you'd need the semaphore anyway...
      XBell( DisplayP, 50);
      return True;
    }

  int nn = 0;
  int xsite = row_to_site (row);
  if ( str && row > 0 )
    {
      if ( column_set[col] == SITECOL_DISPLAYABLE )
	{
	  if ( strcmp( str, "on" ) == 0 ) // change displayable site
	    {
	      set_site_displayable ( xsite );
	      RedrawAll();
	    }
	}
      if ( column_set[col] == SITECOL_LOADED )
	{
	  if ( strcmp( str, "on" ) == 0 ) // change displayable site
	    set_site_loaded ( xsite, True );
	  else set_site_loaded ( xsite, False );
	  RedrawAll();
	}
      if ( column_set[col] == SITECOL_SELECTED )
	{
	  if ( strcmp( str, "on" ) == 0 ) // change displayable site
	    set_site_enable ( xsite, True );
	  else set_site_enable ( xsite, False );
	  RedrawAll();
	}
    }
  return True;
}

char *site_sheet::FetchCellText (int row, int col, Boolean , Boolean )
{
  int nn = 0;
  int xsite = row_to_site (row);
  if ( row == 0 )
    {
      if ( column_set[col] == SITECOL_NUMBER ) return SHStrDup( "Site" );
      if ( column_set[col] == SITECOL_DISPLAYABLE ) return SHStrDup( "Displayable" );
      if ( column_set[col] == SITECOL_LOADED ) return SHStrDup( "Loaded Site" );
      if ( column_set[col] == SITECOL_SELECTED ) return SHStrDup( "Selected Site" );
      if ( column_set[col] == SITECOL_RESULTS )
	{
	  if ( loco_list && loco_list->get_test_state() > BIN_TEST_STATE_BRK )
	    return SHStrDup( "Testing in progress..." );
	  else if ( loco_list && loco_list->get_test_state() == BIN_TEST_STATE_BRK )
	    return SHStrDup( "Breakpoint..." );
	  else return SHStrDup( "Results/Status" );
	}
      if ( column_set[col] == SITECOL_SERIALNO ) return SHStrDup( "Serial Number" );
      if ( column_set[col] == SITECOL_SBIN ) return SHStrDup( "Software Bin" );
      if ( column_set[col] == SITECOL_HBIN ) return SHStrDup( "Hardware Bin" );
      if ( column_set[col] == SITECOL_TESTTIME ) return SHStrDup( "Site Test Time" );
      if ( column_set[col] == SITECOL_CUMTIME ) return SHStrDup( "Site Cumulative Time" );
    }
  else
    {
      if ( column_set[col] == SITECOL_DISPLAYABLE )
	{
	  if ( get_site_displayable ( xsite ) ) return SHStrDup( "on" );
	  else return SHStrDup( "off" );
	}                                                    // grey out if not loaded
      if (column_set[col] == SITECOL_LOADED )
	{
 	  if ( get_site_loaded ( xsite ) ) return SHStrDup( "on" );
	  else return SHStrDup( "off" );
	}
      if ( column_set[col] == SITECOL_SELECTED )
	{
 	  if ( get_site_enable ( xsite ) ) return SHStrDup( "on" );
	  else return SHStrDup( "off" );
 	}

      if ( column_set[col] == SITECOL_NUMBER )
	{
	  static char snum[20];
	  sprintf ( snum, "%d", xsite );
	  return SHStrDup( snum );
	}
      if ( column_set[col] == SITECOL_SERIALNO ) // LTXun00614 add serial number
	return SHStrDup( get_site_serialno ( xsite ) );
      if ( column_set[col] == SITECOL_RESULTS ) return SHStrDup(get_site_result ( xsite ) );
      if ( column_set[col] == SITECOL_SBIN ) return SHStrDup(get_site_swbin ( xsite ) );
      if ( column_set[col] == SITECOL_HBIN ) return SHStrDup(get_site_hwbin ( xsite ) );
      if ( column_set[col] == SITECOL_TESTTIME ) return SHStrDup( get_site_testtime ( xsite ) );
      if ( column_set[col] == SITECOL_CUMTIME ) return SHStrDup( get_site_cumtime ( xsite ) );
    }
  return SHStrDup( NULL );
}

void site_sheet::FetchCellStyle( int row, int col, SHStyleData *style)
{
  style->baseStyle = SH_STY_PLAIN;
  if ( row == 0 && col >= 0 )
    {
      style->baseStyle = SH_STY_ROW_HEADING;
    }
  else if ( row > 0 && col == 0 )
    {
      style->baseStyle = SH_STY_COL_HEADING;
    }
  else if ( row > 0 && col > 0 )
    {
      int xsite = row_to_site (row);
      int xcolor = get_site_color ( xsite ); // changes color when busy

      if ( column_set[col] > SITECOL_SELECTED )
	{
	  style->changeBackground ( gcm->get_color(xcolor) );
	  style->changeForeground ( gcm->get_color( get_site_fg (xcolor))); // 1-6-00 VG
	}

      if ( column_set[col] == SITECOL_DISPLAYABLE )
	{
	  style->changeBaseStyle(SH_STY_TOGGLE_BUTTON);
	}

      if ( column_set[col] == SITECOL_LOADED )
	{
	  style->changeBaseStyle(SH_STY_TOGGLE_BUTTON);
 	  if ( !is_loaded_site_sensitive() )
 	    {
 	      style->changeBackground ( gcm->get_color(RO_COLOR_INDEX) );
 	      style->changeForeground ( gcm->get_color(GCM_BLACK) );
 	    }
	}

      if ( column_set[col] == SITECOL_SELECTED )
	{
	  style->changeBaseStyle(SH_STY_TOGGLE_BUTTON);
 	  if ( !is_selected_site_sensitive() )
 	    {
 	      style->changeBackground ( gcm->get_color(RO_COLOR_INDEX) );
 	      style->changeForeground ( gcm->get_color(GCM_BLACK) );
 	    }
	}
    }
}

void site_sheet::resync_size()
{
  int obj_rows = get_known_sites();

  int ss_rows = NRows(); // get the number of rows in the spreadsheet

  int total_rows = obj_rows + 1;

  if (total_rows > ss_rows) {
    InsertRows(total_rows - ss_rows, 0, False); // ad them at row 0.
  }
  else if (ss_rows > total_rows) {
    DeleteRows(ss_rows - total_rows, 0, False); // remove them from the beginning
  }
}


int site_sheet::get_colwidth ( int which )
{
  switch ( which )
    {
    case SITECOL_NUMBER :     return 20;
    case SITECOL_DISPLAYABLE: return 25;
    case SITECOL_LOADED:      return 40;
    case SITECOL_SELECTED:    return 40;
    case SITECOL_RESULTS:     return 150;
    case SITECOL_SERIALNO:    return 40;
    case SITECOL_SBIN:        return 40;
    case SITECOL_HBIN:        return 40;
    case SITECOL_TESTTIME:    return 100;
    case SITECOL_CUMTIME:     return 100;
    default :                 return 100;
    }
}


void site_sheet::change_font ( int font_to_use ) // LTXun04355 need LARGE/normal size
{
  font_used = font_to_use;

  int *minWidths = new int[SITECOL_NUM];

  minWidths[0] = get_colwidth ( column_set[0] ) * font_used;
  minWidths[1] = get_colwidth ( column_set[1] ) * font_used;
  minWidths[2] = get_colwidth ( column_set[2] ) * font_used;
  minWidths[3] = get_colwidth ( column_set[3] ) * font_used;
  minWidths[4] = get_colwidth ( column_set[4] ) * font_used;
  minWidths[5] = get_colwidth ( column_set[5] ) * font_used;
  minWidths[6] = get_colwidth ( column_set[6] ) * font_used;
  minWidths[7] = get_colwidth ( column_set[7] ) * font_used;
  minWidths[8] = get_colwidth ( column_set[8] ) * font_used;
  minWidths[9] = get_colwidth ( column_set[9] ) * font_used;

  SetColMinWidths(minWidths, True, 0, SITECOL_NUM, True, True);

  delete [] minWidths;

  if ( font_used > 1 ) // fix row_heights too!
    {
      int fsize = gcm->get_font_height(font_used) + gcm->get_font_descent(font_used);
      SetRowHeight( fsize, True, 0, NRows(), False, True );
    }
  else // restore the original, well, hack
    {
      SetRowHeight( 15, True, 0, NRows(), False, True );
    }
}


void site_sheet::set_loaded_site_sensitive ( boolean value )
{
  if ( value ) loaded_site_sensitive = 1;
  else loaded_site_sensitive = 0;
}

void site_sheet::set_selected_site_sensitive ( boolean value )
{
   if ( value ) selected_site_sensitive = 1;
   else selected_site_sensitive = 0;
}

int site_sheet::row_to_site ( int row_number )
{
  int xsite = row_number+0;
  TR_DEBUG2 ( TOOL_CLASS, BIT_22, 0, "site_sheet::row_to_site ( %d ) = %d", row_number, xsite );
  if ( ValidSite(xsite) ) return (xsite);
  else return ev_NoSite; // ev_MaxSite; // error condition !!! such as it is.
}

const char *site_sheet::get_site_result ( int site_number )
{
  TR_DEBUG1 ( TOOL_CLASS, BIT_20, 0, "site_sheet::get_site_result(%)", site_number );
  if ( !ValidSite( site_number ) ) return ( "Invalid Site" );
  if ( !get_site_loaded( site_number ) ) return ( "Unloaded Site" ); // LTXun02263, 2-24-99 VG
  if ( loco_list && loco_list->get_test_state() > BIN_TEST_STATE_IDLE ) // testing in progress
    {
      if ( get_site_enable ( site_number ) )
	{
	  if ( cache_result ) return (cache_result->get_entry(site_number));
	  else return ( "Running" );
	}
      return ( "Not Selected" );  // LTXtr07192 Bin tool displays RUNNING for
    }                                    // disbled sites, 5-6-97 VG
  else
    {
      if ( get_site_enable ( site_number ) )
	{
	  if (loco_list) // lookup latest info
	    {
	      bin_node *bn = loco_list->get_result_bn (site_number); // 102338
	      if ( bn )
		{
		  if ( cache_result ) cache_result->set_entry(site_number, bn->get_name() );
		  return ( (char*) cache_result->get_entry(site_number) );
		}
	      else
		{
		  if ( cache_result ) cache_result->set_entry(site_number, "Not Binned" );
		  return ( "Not Binned" );
		}
	      // if ( cache_result ) cache_result->set_entry(site_number, (char*)got_bin->GetName() );
	    }
	  return ( "None" );  // LTXtr07192 Bin tool displays RUNNING for
	}
      return ( "Not Selected" );  // LTXtr07192 Bin tool displays RUNNING for
    }
  //  return ( "No ActiveFlow" ); //LTXtr05847 stop crash due to no EV_CURTP->GetActiveNewFlow()
}

const char *site_sheet::get_site_serialno ( int site_number )  // LTXun00614 add serial number
{  // 10-8-98 VG
   TR_DEBUG1 ( TOOL_CLASS, BIT_22, 0, "get_site_serialno (%d)", site_number );
  if ( !ValidSite( site_number ) ) return ( "Invalid Site" );
  if ( !get_site_loaded( site_number ) ) return ( "" ); // LTXun02263, 2-24-99 VG
  if ( loco_list && loco_list->get_test_state() > BIN_TEST_STATE_IDLE ) // testing in progress
    {
      if (cache_serial) return (cache_serial->get_entry(site_number));
      return ( "" );
    }
  else
    {
      static char buffer[40] = "";
      if ( get_site_enable ( site_number ) )
	{
	  if (loco_list) // lookup latest info
	    {
	      int cereal = loco_list->get_site_serial (site_number);
	      if ( cereal >= 0 )
		{
		  sprintf (buffer, "%d", cereal );
		  if (cache_serial) cache_serial->set_entry(site_number, buffer);
		  return (char*) buffer;
		}
 	    }
	  //return ( "None" );  // LTXtr07192 Bin tool displays RUNNING for
	}
      return ( "" );
    }
}

const char *site_sheet::get_site_swbin ( int site_number )
{
  TR_DEBUG1 ( TOOL_CLASS, BIT_22, 0, "get_site_swbin (%d)", site_number );
  if ( !ValidSite( site_number ) ) return ( "Invalid Site" );
  if ( !get_site_loaded( site_number ) ) return ( "" ); // LTXun02263, 2-24-99 VG
  if ( loco_list && loco_list->get_test_state() > BIN_TEST_STATE_IDLE ) // testing in progress
    {
      if (cache_sb) return (cache_sb->get_entry(site_number));
      return ( "" );
    }
  else
    {
      if ( get_site_enable ( site_number) )
	{
	  static char buffer[40] = "";
	  bin_node *bn = loco_list->get_result_bn(site_number); // 102338
	  if ( bn )
	    {
	      int site_swbin = bn->get_sw_bin();
	      sprintf (buffer, "%d", site_swbin );
	      if (cache_sb) cache_sb->set_entry(site_number, buffer);
	      return ( buffer );
	    }
	}
      return ( "" );
    }
 }

const char *site_sheet::get_site_hwbin ( int site_number )
{
  TR_DEBUG1 ( TOOL_CLASS, BIT_22, 0, "site_sheet::get_site_hwbin (%d)", site_number );
  if ( !ValidSite( site_number ) ) return ( "Invalid Site" );
  if ( !get_site_loaded( site_number ) ) return ( "" ); // LTXun02263, 2-24-99 VG
  if ( loco_list && loco_list->get_test_state() > BIN_TEST_STATE_IDLE ) // testing in progress
    {
      if (cache_hb) return (cache_hb->get_entry(site_number));
      return ( "" );
    }
  else
    {
      if ( get_site_enable ( site_number ) )
	{
	  if (loco_list) // lookup latest info
	    {
	      static char buffer[40] = "";
	      bin_node *bn = loco_list->get_result_bn(site_number); // 102338
	      if ( bn )
		{
		  int hbin = bn->get_hw_bin();
		  if ( hbin >= 0 )
		    {
		      sprintf (buffer, "%d", hbin );
		      if (cache_hb) cache_hb->set_entry(site_number, buffer);
		      return ( (char*) cache_hb->get_entry(site_number) );
		    }
		}
	    }
	}
      return ( "" );
    }
}

const char *site_sheet::get_site_testtime ( int site_number )
{
  TR_DEBUG1 ( TOOL_CLASS, BIT_22, 0, "site_sheet::get_site_testtime (%d)", site_number );
  if ( !ValidSite( site_number ) ) return ( "Invalid Site" );
  if ( !get_site_loaded( site_number ) ) return ( "" ); // LTXun02263, 2-24-99 VG
  if ( loco_list )
    {
      return (  loco_list->get_site_testtime (site_number) );
    }

  return ( "" );
}

const char *site_sheet::get_site_cumtime ( int site_number )
{
  TR_DEBUG1 ( TOOL_CLASS, BIT_22, 0, "site_sheet::get_site_cumtime (%d)", site_number );
  if ( !ValidSite( site_number ) ) return ( "Invalid Site" );
  if ( !get_site_loaded( site_number ) ) return ( "" ); // LTXun02263, 2-24-99 VG
  if ( loco_list )
    {
      return (  loco_list->get_site_cummtime (site_number));
    }

  return ( "" );
}

int site_sheet::get_site_color ( int site_number )
{
  TR_DEBUG1 ( TOOL_CLASS, BIT_22, 0, "site_sheet::get_site_color (%d)", site_number  );
  if ( loco_list && loco_list->get_test_state() > BIN_TEST_STATE_IDLE )  return ( 16 );
  if ( get_site_enable ( site_number ) == False ) return RO_COLOR_INDEX;
  if ( !get_site_loaded( site_number ) ) return RO_COLOR_INDEX; // LTXun02263, 2-24-99 VG
  else
    {
      if (loco_list) // lookup latest info
	{
	  bin_node *bn = loco_list->get_result_bn(site_number); // 102338
	  if ( bn )
	    {
	      return bn->get_color() + 6;
	    }
	}
    }
  return -1;
}

int site_sheet::get_site_enable ( int site_number )
{
  return ( EV_CURTP->GetSelectedSites().IsSiteSet(site_number) ); // 11-16-94 VG
}

int site_sheet::get_site_displayable ( int site_number )
{
  return ( EV_CURTP->GetDisplayableSite() == site_number );
}


void site_sheet::set_site_enable ( int site_number, int enable_state )
{
  TR_DEBUG2 ( TOOL_CLASS, BIT_21, 0, "site_sheet::set_site_enable (%d,%d)",
	      site_number, enable_state );
  SharedMemory::lock shmLock;
  if ( get_site_loaded ( site_number ) ) // LTXun02263, 2-24-99 VG
    {
	if ( enable_state ) EV_CURTP->AddSelectedSite( site_number );
	else EV_CURTP->RemoveSelectedSite(site_number );
	EV_CURTP -> EVXStateNotification(EVX_SELECTED_SITES_CHANGE);
    }
}

void site_sheet::set_site_displayable ( int site_number )
{
  TR_DEBUG1( TOOL_CLASS, BIT_21, 0, "site_sheet::set_site_displayable (%d)",
	      site_number );
  SharedMemory::lock shmLock;
  // check to see if the site is loaded if not it produces BAD errors
  if ( get_site_loaded ( site_number ) ) // 12-15-94 VG
    EV_CURTP->SetDisplayableSite( site_number );
  else // issue warning!?
    {
    }
}

int site_sheet::get_site_loaded ( int site_number ) // 12-15-94 VG
{
   return ( EV_CURTP->GetLoadedSites().IsSiteSet(site_number) ); // 11-16-94 VG
}

void site_sheet::set_site_loaded ( int site_number, int enable_state )  // 12-15-94 VG
{
  TR_DEBUG2( TOOL_CLASS, BIT_21, 0, "site_sheet::set_site_loaded  (%d,%d)",
	     site_number, enable_state );
  SharedMemory::lock shmLock;
  if ( enable_state ) EV_CURTP->AddLoadedSite( site_number );
  else
  {
      if (  EV_CURTP->GetDisplayableSite() == site_number ) // check if displayable site is here, if it is move it.
      {
          for ( int se = 1; se < (int)ev_MaxSite+1; se ++)
          {
              if ( se != site_number && EV_CURTP->GetLoadedSites().IsSiteSet(se) )
              {
                  EV_CURTP->SetDisplayableSite( se );
                  break;
              }
          }
      }
      EV_CURTP->RemoveLoadedSite( site_number );
  }
}



void site_sheet::show_column ( int which_column, int state ) // hide or show the comment/select/meas/minc/maxc columns
{
  if (which_column>=0 && which_column< SITECOL_NUM )
    column_set[which_column] = state;

  int *minWidths = new int[SITECOL_NUM];

  minWidths[0] = get_colwidth ( column_set[0] ) * font_used;  // allow for big font
  minWidths[1] = get_colwidth ( column_set[1] ) * font_used;
  minWidths[2] = get_colwidth ( column_set[2] ) * font_used;
  minWidths[3] = get_colwidth ( column_set[3] ) * font_used;
  minWidths[4] = get_colwidth ( column_set[4] ) * font_used;
  minWidths[5] = get_colwidth ( column_set[5] ) * font_used;
  minWidths[6] = get_colwidth ( column_set[6] ) * font_used;
  minWidths[7] = get_colwidth ( column_set[7] ) * font_used;
  minWidths[8] = get_colwidth ( column_set[8] ) * font_used;
  minWidths[9] = get_colwidth ( column_set[9] ) * font_used;

  SetColMinWidths(minWidths, True, 0, SITECOL_NUM, True, True);

  delete [] minWidths;
}

int site_sheet::get_known_sites()
{
  if (loco_list)
    return loco_list->get_known_sites();
  return 1;
}



// 137221 all site action function
// if site_number is 1..n then leave that site enabled, if it is -1, then
//   operate on all sites
void site_sheet::set_all_site_enable ( int site_number, int enable_state )
{
  TR_DEBUG2 ( TOOL_CLASS, BIT_24, 0, "site_sheet::set_all_site_enable (%d,%d)",
	      site_number, enable_state );

  {
    SharedMemory::lock shmLock; // we need the sem to work on the site structures
    int se = 0;
    bool selectedSitesChanged (false);
    for ( se = 1; se < (int)ev_MaxSite+1; se ++)
      {
 	if ( get_site_loaded ( se ) )
 	  {
	    selectedSitesChanged = true;
	    if ( se == site_number ) // set site enabled if valid
	      {
		EV_CURTP->AddSelectedSite( se );
	      }
	    else
	      {
		if ( enable_state ) EV_CURTP->AddSelectedSite( se );
		else EV_CURTP->RemoveSelectedSite( se );
	      }
 	  }
      }
    if ( selectedSitesChanged == true) 
      {
	EV_CURTP -> EVXStateNotification(EVX_SELECTED_SITES_CHANGE);
      }
  }
  RedrawAll(); // update the whole sheet
}

// 137221 popup menu actions
void site_sheet::main_menu ( Widget widget, XtPointer client_data, XmAnyCallbackStruct * )
{
  std::intptr_t menu_select = reinterpret_cast<std::intptr_t>(client_data);
  int fromRow = 0, fromCol = 0, toRow = 0, toCol = 0;
  int numRows = 0;
  site_sheet *frame = NULL;

  frame =( site_sheet*) evm_get_info_pointer(widget);
  if (frame == NULL) return;

  if (!frame->SelectedCells( fromRow, fromCol, toRow, toCol ))
    {
      frame->EntryCell ( fromRow, fromCol );
      toRow = fromRow;
      toCol = fromCol;
    }

  TR_DEBUG3 ( TOOL_CLASS, BIT_24, 0, "site_sheet::main_menu() %d at %d,%d",
	      menu_select, fromRow, fromCol );

  switch ( menu_select )
    {
    case 2: // Select All
      {
	frame->set_all_site_enable ( -1, true );
      }
      break;
    case 3: // Deselect All
      {
	frame->set_all_site_enable ( -1, false );
      }
      break;
    case 4:  // Deselect Other Sites
      {
	// pass the 1st or only selected cell as the site
	frame->set_all_site_enable ( fromRow, false );
      }
    default : break;
    }
}

//137221 added to support popup menus in a sheet
void site_sheet::PostBGMenu(int row, int col, XEvent *event)
{
  int menu_to_use = -1;

  TR_DEBUG3 ( TOOL_CLASS, BIT_24, 0, "site_sheet::PostBGMenu( %d,%d ) menu_control = 0x%X",
	      row, col, menu_control );

  // create the menu the 1st time it is needed.
  if (menu_control == NULL)
    {
      menu_control = new evm_multimenu ( GetWidget(), 2 );
      menu_control->set_info_pointer ( (XtPointer)this );
      menu_control->add_menu( 0, "Select", (XtCallbackProc)site_sheet::main_menu );
      menu_control->add_menu_entry( 0, XmTITLE  ); // main menu
      menu_control->add_menu_entry( 0, XmSEPARATOR );
      menu_control->add_menu_entry( 0, XmPUSHBUTTON );  // Select All
      menu_control->add_menu_entry( 0, XmPUSHBUTTON );  // Deselect All
      menu_control->add_menu_entry( 0, XmPUSHBUTTON );  // Deselect Other Sites
    }

  // decide which row, column we are at to show the menu.
  if ( menu_control )
    {
      // testing in progress, gray out active menus
      if ( loco_list && loco_list->get_test_state() > BIN_TEST_STATE_BRK )
	{
	  menu_control->disable_menu_entry ( 0, 2 ); // Select All
	  menu_control->disable_menu_entry ( 0, 3 ); // Deselect All
	  menu_control->disable_menu_entry ( 0, 4 ); // Deselect Other Sites
	}
      else
	{
	  menu_control->enable_menu_entry ( 0, 2 ); // Select All
	  menu_control->enable_menu_entry ( 0, 3 ); // Deselect All
	  menu_control->enable_menu_entry ( 0, 4 ); // Deselect Other Sites
	}

      menu_to_use = col;  // select from column

      menu_control->popup_menu ( 0, (XButtonPressedEvent*)event );
    }
  else // no menu, but take care of the grab this function does
    XUngrabPointer( XtDisplay(GetWidget()), CurrentTime);
}




//  #####      #    #    #           ####   #    #  ######  ######   #####
//  #    #     #    ##   #          #       #    #  #       #          #
//  #####      #    # #  #           ####   ######  #####   #####      #
//  #    #     #    #  # #               #  #    #  #       #          #
//  #    #     #    #   ##          #    #  #    #  #       #          #
//  #####      #    #    # #######   ####   #    #  ######  ######     #
const char *bsheet_headings[] = {
  "SW#",
  "Bin Name",
  "Count",
  "Max Count",
  "HW Bin#",
  "P/F",
  "Overflow Action",
  "Comment"
};

int bsheet_cols[] = {
  40,
  150,
  60,
  90,
  40,
  60,
  100,
  300
};

bin_sheet::bin_sheet() : SpreadsheetInterface(),
  menu_control(NULL),
  loco_list(NULL),
  has_popped(false)
{
  SetDimensions( 1, BSHEET_COLS );
  SetRowHeading( SH_NO_HEADING );
  SetColHeadings((const char **)bsheet_headings);
  SetColMinWidths( bsheet_cols, True, 0, BSHEET_COLS, True, True);
  DisableResizeDragging ( True, False );
  resync_size();
}

bin_sheet::~bin_sheet()
{
  loco_list = NULL;
  if (menu_control) { delete menu_control; menu_control = NULL; }
}

void bin_sheet::set_in_progress( int value )
{
  if (loco_list)
    loco_list->in_test (value );

  if ( value > BIN_TEST_STATE_IDLE && menu_control )
    {
      menu_control->disable_menu_entry ( MAIN_MENU, 3 );// insert
      menu_control->disable_menu_entry ( MAIN_MENU, 4 );// delete
      menu_control->disable_menu_entry ( MAIN_MENU, 5 ); // paste
      menu_control->disable_menu_entry ( HWBIN_MENU, 3 ); // paste
      menu_control->disable_menu_entry ( HWBIN_MENU, 4 );// clear
      menu_control->disable_menu_entry ( PF_MENU, 2);  // pass
      menu_control->disable_menu_entry ( PF_MENU, 3);  //fail
      menu_control->disable_menu_entry ( OVERFLOW_MENU, 2);  //overflow
      menu_control->disable_menu_entry ( OVERFLOW_MENU, 3);  //bypass
      menu_control->disable_menu_entry ( MAX_MENU, 2);  //reset
      menu_control->disable_menu_entry ( MAX_MENU, 3);  //max
    }
}

void bin_sheet::not_in_progress()
{
  if (loco_list) loco_list->done_test();

  if ( menu_control )
    {
      menu_control->enable_menu_entry ( MAIN_MENU, 3 );// insert
      menu_control->enable_menu_entry ( MAIN_MENU, 4 );// delete
      menu_control->enable_menu_entry ( MAIN_MENU, 5 ); // paste
      menu_control->enable_menu_entry ( HWBIN_MENU, 3 ); // paste
      menu_control->enable_menu_entry ( HWBIN_MENU, 4 );// clear
      menu_control->enable_menu_entry ( PF_MENU, 2);  // pass
      menu_control->enable_menu_entry ( PF_MENU, 3);  //fail
      menu_control->enable_menu_entry ( OVERFLOW_MENU, 2);  //overflow
      menu_control->enable_menu_entry ( OVERFLOW_MENU, 3);  //bypass
      menu_control->enable_menu_entry ( MAX_MENU, 2);  //reset
      menu_control->enable_menu_entry ( MAX_MENU, 3);  //max
    }
}


void bin_sheet::init_sheet()
{
  menu_control = new evm_multimenu ( GetWidget(), 10 );
  menu_control->set_info_pointer ( (XtPointer)this );
  menu_control->add_menu( SORT_MENU, "Sort", (XtCallbackProc)bin_sheet::sort_menu );
  menu_control->add_menu( MAIN_MENU, "Main", (XtCallbackProc)bin_sheet::main_menu );
  // menu_control->add_menu( COUNT_MENU, "Count", (XtCallbackProc)bin_sheet::count_menu );
  menu_control->add_menu( MAX_MENU, "MaxCount", (XtCallbackProc)bin_sheet::max_menu );
  menu_control->add_menu( PF_MENU, "PF", (XtCallbackProc)bin_sheet::pf_menu );
  menu_control->add_menu( OVERFLOW_MENU, "Overflow", (XtCallbackProc)bin_sheet::overflow_menu );
  menu_control->add_menu( HWBIN_MENU, "HwBin", (XtCallbackProc)bin_sheet::hwbin_menu );

  menu_control->add_menu_entry( SORT_MENU, XmTITLE  );    // sort menu
  menu_control->add_menu_entry( SORT_MENU, XmSEPARATOR );
  menu_control->add_menu_entry( SORT_MENU, XmPUSHBUTTON );   // sort

  menu_control->add_menu_entry( MAIN_MENU, XmTITLE  ); // main menu
  menu_control->add_menu_entry( MAIN_MENU, XmSEPARATOR );
  menu_control->add_menu_entry( MAIN_MENU, XmPUSHBUTTON );  // copy
  menu_control->add_menu_entry( MAIN_MENU, XmPUSHBUTTON );  // insert
  menu_control->add_menu_entry( MAIN_MENU, XmPUSHBUTTON );  // delete
  menu_control->add_menu_entry( MAIN_MENU, XmPUSHBUTTON );  // paste
  menu_control->add_menu_entry( MAIN_MENU, XmPUSHBUTTON );  // change color
  menu_control->add_menu_entry( MAIN_MENU, XmPUSHBUTTON, True, True, -1, 0, "Unhide Columns" );  // unhide

// 105286 make bin counts read-only
//   menu_control->add_menu_entry( COUNT_MENU, XmTITLE  ); // count menu
//   menu_control->add_menu_entry( COUNT_MENU, XmSEPARATOR );
//   menu_control->add_menu_entry( COUNT_MENU, XmPUSHBUTTON );  // reset

  menu_control->add_menu_entry( PF_MENU, XmTITLE  ); // pf menu
  menu_control->add_menu_entry( PF_MENU, XmSEPARATOR );
  menu_control->add_menu_entry( PF_MENU, XmPUSHBUTTON );  // pass
  menu_control->add_menu_entry( PF_MENU, XmPUSHBUTTON );  // fail
//  menu_control->add_menu_entry( PF_MENU, XmPUSHBUTTON );  // xcare

  menu_control->add_menu_entry( OVERFLOW_MENU, XmTITLE  ); //  overflow menu
  menu_control->add_menu_entry( OVERFLOW_MENU, XmSEPARATOR );
  menu_control->add_menu_entry( OVERFLOW_MENU, XmPUSHBUTTON );  // overflow
  menu_control->add_menu_entry( OVERFLOW_MENU, XmPUSHBUTTON );  // bypass

  menu_control->add_menu_entry( MAX_MENU, XmTITLE  ); // max menu 2-25-94 VG
  menu_control->add_menu_entry( MAX_MENU, XmSEPARATOR );
  menu_control->add_menu_entry( MAX_MENU, XmPUSHBUTTON );  // reset
  menu_control->add_menu_entry( MAX_MENU, XmPUSHBUTTON );  // Max 2-14-94 VG

  menu_control->add_menu_entry( HWBIN_MENU, XmTITLE  ); // 3-39-94 VG
  menu_control->add_menu_entry( HWBIN_MENU, XmSEPARATOR );
  menu_control->add_menu_entry( HWBIN_MENU, XmPUSHBUTTON );  // copy
  menu_control->add_menu_entry( HWBIN_MENU, XmPUSHBUTTON );  // paste
  menu_control->add_menu_entry( HWBIN_MENU, XmPUSHBUTTON );  // clear
 }

Boolean bin_sheet::StoreCellText( int row, int col, const char *str, char, SHUndoEvent* )
{
  int bin_num = -1;

  if ( loco_list )
    {
      if ( loco_list->get_test_state() > BIN_TEST_STATE_BRK )
	{
	  set_alert_text ( "Testing in progress, can not edit at this time" );
	  return True;  // dont allow editting during testing
	}

      bin_node *bn = loco_list->get_row_by_row ( row );
      switch (col )
	{
	case BinColSWNumber :
	  {
	    bin_num = atoi (str);
	    if (bn)
	      {
		EVO_Bin *binx = bn->get_evobin(); // look up the bin, if in database.
		if ( binx )  // is there an evobin at this row ?
		  {	// if yes, just change the swbin num
		    if ( unique_sbin(bin_num ) ) // dont do duplicate SW bins any more
		      {
			bn->change_sw_bin (bin_num);
			loco_list->collect_evobins();  // repack row order - with a sledge hammer
			RedrawAll();
		      }
		    else
		      {
			set_alert_text ( "The entered bin number is already in use, select another." );
			return True;
		      }
		  }
		else // if no, create one, autoname it, and finalize it with the swbin num
		  {
		    if ( unique_sbin(bin_num ) ) // dont do duplicate SW bins any more
		      {
			loco_list->create_evobin_number ( row, bin_num );
			resync_size();
		 	RedrawAll();
			update_graph(); // tell the graph_sheet too.
		      }
		    else
		      {
			set_alert_text ( "The entered bin number is already in use, select another." );
			return True;
		      }
		  }
	      }
	    else // new entry
	      {
		if ( unique_sbin(bin_num) ) // dont do duplicate SW bins any more
		  {
		    loco_list->create_evobin_number ( row, bin_num );
		    resync_size();
		    RedrawAll();
		    update_graph(); // tell the graph_sheet too.
		  }
		else
		  {
		    set_alert_text ( "The entered number is already in use, select another." );
		    return True;
		  }
	      }
	  }
	break;
	case BinColSWName :
	  if (bn)
	    {
	      EVO_Bin *binx = bn->get_evobin(); // look up the bin, if in database.
	      if ( binx )  // is there an evobin at this row ?
		{  	   // if yes, just change the swbin num
		  if ( unique_bname(str) ) // dont duplicate names
		    {
		      bn->change_name (str);
		      RedrawAll();
		    }
		  else if ( strcmp ( EV_NS(bn->get_name()), EV_NS(str)) == 0 ) // same name?
		    { // just return
		      return True;
		    }
		  else
		    {
		      set_alert_text ( "The entered name is already in use, select another." );
		      return True;
		    }
		}
	      else // if no, create one, autoname it, and finalize it with the swbin num
		{
		  if ( unique_bname(str) ) // dont duplicate names
		    {
		      loco_list->create_evobin_name ( row, str );
		      resync_size();
		      RedrawAll();
		      update_graph(); // tell the graph_sheet too.
		    }
		  else
		    {
		      set_alert_text ( "The entered name is already in use, select another." );
		      return True;
		    }
 		}
	    }
	  else // new entry
	    {
	      if ( unique_bname(str) ) // dont duplicate names
		{
		  loco_list->create_evobin_name ( row, str );
		  resync_size();
		  RedrawAll();
		  update_graph(); // tell the graph_sheet too.
		}
	      else
		{
		  set_alert_text ( "The entered name is already in use, select another." );
		  return True;
		}
	    }
	  break;
	case BinColCount :
// 105286 make bin counts read-only  12/7/05 VG
// 	  if (bn)
// 	    {
// 	      bin_num = atoi (str);
// 	      if ( bin_num > -1 )
// 		bn->change_bin_count( bin_num );
// 	    }
	  break;
	case BinColMax :
	  if (bn)
	    {
	      bin_num = atoi (str);
	      if ( bin_num > -1 )
		bn->change_max_count( bin_num );
	    }
	  break;
	case BinColHW :
	  if (bn)
	    {
	      if ( str[0] == '\0')
		{
		  bn->change_hw_bin (loco_list->get_evobinmap(), -1 );  // clear it
		}
	      else
		{
		  bin_num = atoi (str);
		  if ( bin_num  < 0 || bin_num > XLAST_HARDBIN )  // 3-11-94 VG, as per tberrys request
		    {   // LTXtr06424 The controllers in Delta Series do not respond to interrupts. 6-26-97 VG
		      static char bbuffer[256];
		      sprintf ( bbuffer,
				"Can not assign the value %d to the hardware bin number. Range[0-256]", bin_num  );
		      set_alert_text ( bbuffer );
		      return True;
		    }
		  if ( bin_num > -1 )
		    bn->change_hw_bin (loco_list->get_evobinmap(),  bin_num );
		}
	    }
	  break;
	case BinColPF :
	  if ( bn)
	    {
	      if ( str[0] == 'p' ||  str[0] == 'P' ) bn->change_pf ( (int)EVB_PASS );
	      else bn->change_pf ( (int)EVB_FAIL );
	    }
	  break;
	case BinColOverflow :
	  if ( bn)
	    {
	      if ( str[0] == 's' ||  str[0] == 'S' ) bn->change_overflow ( (int)False );
	      else bn->change_overflow ( (int)True );
	    }
	  break;

	case BinColComment :
	  if ( bn)
	    {
	      bn->change_comment ( str);
	    }
	  break;
	default :
	  break;
	}
    }


  return True;
}

char *bin_sheet::FetchCellText (int row, int  col, Boolean , Boolean )
{
  static char buffer[128];
  if ( loco_list )
    {
      bin_node *bn = loco_list->get_row_by_row ( row );
      if ( bn)
	{
	  switch (col )
	    {
	    case BinColSWNumber :
	      {
		sprintf ( buffer, "%d", bn->get_sw_bin() );
		return SHStrDup( buffer );
	      }
	    case BinColSWName :
	      return SHStrDup( bn->get_name() );
	    case BinColCount :
	      {
		sprintf ( buffer, "%d", bn->get_bin_count(0) );
		return SHStrDup( buffer );
	      }
	    case BinColMax :
	      {
		sprintf ( buffer, "%d", bn->get_max_count() );
		return SHStrDup( buffer );
	      }
	    case BinColHW :
	      {
		if ( bn->get_hw_bin () == -1 )	return SHStrDup( NULL );
		sprintf ( buffer, "%d", bn->get_hw_bin () );
		return SHStrDup( buffer );
	      }
	    case BinColPF :
	      {
		if ( bn->get_pf() )  return SHStrDup( "PASS" );
		else return SHStrDup( "FAIL" );
	      }
	    case BinColOverflow :
	      {
		if ( bn->get_overflow() )  return SHStrDup( "BYPASS" );
		else return SHStrDup( "STOP" );
	      }
	    case BinColComment :
	      return SHStrDup( bn->get_comment() );
 	    }
	}
    }
  return SHStrDup( NULL );
}

// MEM: refactored function so that Nullbin is readonly
void bin_sheet::FetchCellStyle( int row, int col, SHStyleData *style)
{
  style->baseStyle = SH_STY_PLAIN;

  // make bin counts read-only
  if (row >= 0 && col == 2)
  {
    style->baseStyle = SH_STY_READ_ONLY;
    style->changeBackground ( gcm->get_color(RO_COLOR_INDEX) );
    style->changeForeground ( gcm->get_color(GCM_BLACK) );
    return;
  }
  if ( loco_list )
  {
    bin_node *bn = loco_list->get_row_by_row ( row );
    if ( bn)
    {
      if (bn->get_editable() && row >= 0 && col >= 0 && col < 2)
      {
        style->changeBackground ( gcm->get_color( bn->get_color()+ 6) );
        style->changeForeground ( gcm->get_color( get_site_fg ( bn->get_color ()+ 6))); // 1-6-00 VG
      }
      else if (!bn->get_editable())
      {
        style->baseStyle = SH_STY_READ_ONLY;
        style->changeBackground ( gcm->get_color(RO_COLOR_INDEX) );
        style->changeForeground ( gcm->get_color(GCM_BLACK) );
      }
    }
  }
}

void bin_sheet::EntryCellChange(int, int )
{
}

void bin_sheet::resync_size()
{
  int obj_rows = 1;

  if ( loco_list )
    {
      obj_rows = loco_list->get_last() + 1; // add magic entry row
    }

  int ss_rows = NRows(); // get the number of rows
  // currently in the spreadsheet

  // The total number of spreadsheet rows that we need is dependent upon
  // the number of rows in the object and the last row  that we use as the
  // new item entry row.
  int total_rows = obj_rows + 1;

  // decide whether to shorten or lengthen our spreadsheet presentation
  // we have more rows than are visible than in the spreadsheet, so
  // add more rows to the spreadsheet
  if (total_rows > ss_rows) {
    InsertRows(total_rows - ss_rows, 0, False); // ad them at row 0.
  }
  // we have less visible rows than the number in the spreadsheet, so
  // reduce the number of rows in the spreadsheet
  else if (ss_rows > total_rows) {
    DeleteRows(ss_rows - total_rows, 0, False); // remove them from
    // the beginning
  }
}

void bin_sheet::scroll_to_row ( int sbin_num )
{
  int row_number = 0;

  if ( loco_list ) // do we have context?
    {
       row_number = loco_list->get_row_for_swbin ( sbin_num );
       ScrollVertically( row_number ); // scroll there
    }

}

int bin_sheet::unique_sbin ( int sbnum ) // is this soft bin number unique?
{
  if ( loco_list )
    {
      int nn = 0, len = 0;
      bin_node *bn = NULL;
      len = loco_list->get_array_length();
      for ( nn=0; nn<len; nn++)
	{
	  bn = loco_list->get_row_by_row ( nn );
	  if (bn)
	    if ( bn->get_sw_bin() == sbnum ) return False;
	}
      return True;
    }
  return False;
}

int bin_sheet::unique_bname ( const char *cbname ) // is this soft bin number unique?
{
  if ( cbname && loco_list )
    {
      int nn = 0, len = 0;
      bin_node *bn = NULL;
      len = loco_list->get_array_length();
      for ( nn=0; nn< len; nn++)
	{
	  bn = loco_list->get_row_by_row ( nn );
	  if (bn)
	    if ( strcmp( bn->get_name()?bn->get_name():"", cbname ) == 0 ) return False;
	}

      { // search symbol table too?
	SharedMemory::lock shmLock;
	if ( TR_FindSymbol(cbname) != NULL )
	  return False;
      }
      return True;
    }
  return False;
}

void bin_sheet::set_bin_array ( bin_array *bina )
{
  loco_list = bina;
  if ( loco_list )
    {
      loco_list->collect_evobins();
      resync_size();
    }
}

bin_array *bin_sheet::get_bin_array ()
{
  return loco_list;
}

void bin_sheet::set_bin_map ( EVO_BinMap *binm )
{
  if ( loco_list )
    loco_list->set_evobinmap ( binm );
}

EVO_BinMap *bin_sheet::get_bin_map()
{
  if ( loco_list )
    return loco_list->get_evobinmap ();
  return NULL;
}

void bin_sheet::PostBGMenu(int row, int col, XEvent *event)
{
  int fromRow = 0, fromCol = 0, toRow = 0, toCol = 0;
  int menu_to_use = -1;

  // We can find out if the row where the mouse clicked is editable
  bin_node *bn = NULL;
  if (loco_list)
  {
    bn = loco_list->get_row_by_row ( row );
  }
  if ( menu_control )
    {
      if (SelectedCells(fromRow, fromCol, toRow, toCol))
	{
	  // There is a selection, is our point in the selection?
	  // we check that the column 0 isn't selected when we are in ROW
	  // selection mode and we check that row 0 isn't selected when we are
	  // in Column selection mode.
	  if (((row >= fromRow) && (row <= toRow) && (col >= fromCol) && (col <= toCol))
	      || ((row >= fromRow) && (row <= toRow) && (col == 0)
		  && (HasSelection() == SH_ROW_SELECTION))
	      || ((col >= fromCol) && (col <= toCol) && (row == 0)
		  && (HasSelection() == SH_COL_SELECTION)))
	    {
	      // our point is in the selection, but what kind of selection is this?
	      if (HasSelection() == SH_ROW_SELECTION)
		{
		  // if it is a row selection, then we present the RowMenu.
		  menu_to_use = -1;
		}
	      else  {
		// else we present the column's
		// menu.
		menu_to_use = col;
	      }
            }
        }
      else
	{
	  // Either no selection exists or the mouse click was not in the
	  // selected region. We need to adjust the current selection and the
	  // entry cell as appropriate.

// 	  if (row == 0) {
// 	    // mouse click was in the column heading. Select the entire
// 	    // column per that heading
// 	    SelectCols(col, col);
// 	  }
// 	  else if (col == 0) {
// 	    // mouse click was in the row heading. So, select the entire row
// 	    // per that heading
// 	    SelectRows(row, row);
// 	  }
// 	  else
	  {
	    // mouse click was in an everyday cell. move the entry cell and
	    // select the cell
	    ChangeEntryCell(row, col);
	    SelectCells(row, col, row, col);
	  }

	  // As long as this is not the last row, then, the menu_to_use
	  // is based upon the column. Note that the setupmenu functions
	  // must deal with the case of the single cell in the blank row.
 	  if ( row <= NRows() )
 	    {
 	      menu_to_use = col;
 	    }

	  // update our froms and tos.
	  SelectedCells(fromRow, fromCol, toRow, toCol);
	}

      // set up the pop-up menu items availabilities based upon the current
      // selection values.
      // setupMenu(menu_to_use, fromRow, toRow, fromCol, toCol);

      if  (menu_to_use > -1 )
	{
	  if ( loco_list && loco_list->get_test_state() > BIN_TEST_STATE_BRK ) // testing in progress  put in default menu
	    {
	      set_alert_text ( "Testing in progress, can not edit at this time" );
	      menu_control->popup_menu ( MULTIMENU_DEFAULT, (XButtonPressedEvent*)event );
	    }
          else if(bn && !bn->get_editable())
	    {
	      // there is no popup if this isn't editable ... same as if they are on the count column
 	      menu_control->popup_menu ( MULTIMENU_DEFAULT, (XButtonPressedEvent*)event );
 	    }
	  else if ( menu_to_use == BinColSWNumber )
	    menu_control->popup_menu ( MAIN_MENU, (XButtonPressedEvent*)event );
	  else if ( menu_to_use == BinColSWName )
	    menu_control->popup_menu ( MAIN_MENU, (XButtonPressedEvent*)event );
// 	  else if ( menu_to_use == BinColCount )
// 	    menu_control->popup_menu ( COUNT_MENU, (XButtonPressedEvent*)event );
	  else if ( menu_to_use == BinColHW )
	    menu_control->popup_menu ( HWBIN_MENU, (XButtonPressedEvent*)event );
	  else if ( menu_to_use == BinColPF )
	    menu_control->popup_menu ( PF_MENU, (XButtonPressedEvent*)event );
	  else if ( menu_to_use == BinColMax )
	    menu_control->popup_menu ( MAX_MENU, (XButtonPressedEvent*)event );
	  else if ( menu_to_use == BinColOverflow )
	    menu_control->popup_menu ( OVERFLOW_MENU, (XButtonPressedEvent*)event );
	  else if ( menu_to_use == BinColComment )
	    menu_control->popup_menu (MAIN_MENU, (XButtonPressedEvent*)event );
	  else menu_control->popup_menu ( MULTIMENU_DEFAULT, (XButtonPressedEvent*)event );
	}
      else // keep this here or bad things will happen!
	menu_control->popup_menu ( MULTIMENU_DEFAULT, (XButtonPressedEvent*)event );
    }
}


void bin_sheet::sort_menu ( Widget, XtPointer, XmAnyCallbackStruct * ) // for sorting columns
{
}

void bin_sheet::main_menu ( Widget widget, XtPointer client_data, XmAnyCallbackStruct * ) // main operations
{
  std::intptr_t menu_select = reinterpret_cast<std::intptr_t>(client_data);
  int fromRow = 0, fromCol = 0, toRow = 0, toCol = 0;
  int numRows = 0;
  bin_sheet *frame = NULL;

  frame =( bin_sheet*) evm_get_info_pointer(widget);
  if (frame == NULL) return;

  if (!frame->SelectedCells( fromRow, fromCol, toRow, toCol ))
    {
      frame->EntryCell ( fromRow, fromCol );
      toRow = fromRow;
      toCol = fromCol;
    }

  switch ( menu_select )
  {
      case 2 : // copy
         {
	   evm_copy( frame->GetWidget() );
         }
        break;
      case 3 :  // paste
        {
	  // 95189  BinTool Spreadsheet Copy function needs to provide user option
	  // of renaming bin name break in here to intercept name pastes, and provide
	  // spectool like duplicate name handling dialog(s) AND it should copy the
	  // other stuff from the original bin(s)
	  if ( fromCol == BinColSWName ) // binname column checker
	    {
	      int rows=0, cols=0;
	      if ( frame->ClipboardStats ( &rows, &cols ))  // returns some paste buffer range
		{
		  if ( rows == 1 && cols == 0 ) // if we get 1,0, were good.
		    {
		      char **foofoo = frame->DecomposeClipboard( &rows, &cols );
		      if ( foofoo)
			{
			  if ( !frame->unique_bname ( foofoo[0] ) ) // is this bin name unique?
			    {
			      // fprintf ( stderr, "paste binname = %s, is NOT unique\n ", foofoo[0] );
			      display_name_dialog ( foofoo[0] ); ///bring up the box.
			      delete [] foofoo;
			      foofoo = NULL;
			      return;
			    }
			  else
			    {
			      // fprintf ( stderr, "paste binname = %s\n", foofoo[0] );
			      evm_paste( frame->GetWidget() ); // do normal action
			    }
			  delete [] foofoo;
			  foofoo = NULL;
			}
		      else set_message_text ( "Can not paste, buffer is empty." );
		    }
		  else set_message_text ( "Can not paste, wrong number of items in buffer." );
		}
	      else set_message_text ( "Can not paste, buffer is empty." );
	    }
	  else // get'r done
	    evm_paste( frame->GetWidget() );
	  frame->RedrawAll();

	  update_graph();  // tell the graph_sheet too.
        }
        break;
      case 4 : // insert
        {
	  // find next unused softbin number and create a softbin there
	  // autogen name ?
	  int next_empty = 0;
	  int current_sbin = 0;
	  bin_array *bax = frame->get_bin_array ();
	  if ( bax )
	    {
	      bin_node *bn = bax->get_row_by_row ( fromRow );
	      if ( bn )
		current_sbin = bn->get_sw_bin();

	      for ( next_empty= current_sbin; next_empty<64000; next_empty++ ) // find next unique number
		if ( frame->unique_sbin(next_empty)) break;

	      bax->create_evobin_number ( -2, next_empty );
	    }
	  frame->resync_size();
	  frame->RedrawAll();

	  update_graph();  // tell the graph_sheet too.
        }
        break;
      case 5 :  // delete
	{
	  // frame->delete_softbin_row ( row );
	  // frame->get_test_program_bins(); // reanimate bin_array  2-14-94 VG
	  bin_array *bax = frame->get_bin_array ();
	  if ( bax )
	    bax->delete_evobin( fromRow, toRow );

	  frame->resync_size();
	  frame->RedrawAll();

	  update_graph();  // tell the graph_sheet too.
	}
      break;
      case 6 :  // change color
        XtManageChild ( colorSelectionBox );
	break;
      case 7 :  // unhide columns
        frame->ShowAllHidden();
	break;
      default : break;
  }
}

void bin_sheet::hwbin_menu ( Widget widget, XtPointer client_data, XmAnyCallbackStruct * ) // main operations
{
  std::intptr_t menu_select = reinterpret_cast<std::intptr_t>(client_data);
  int fromRow = 0, fromCol = 0, toRow = 0, toCol = 0;
  int numRows = 0;
  bin_sheet *frame = NULL;

  frame =( bin_sheet*) evm_get_info_pointer(widget);
  if (frame == NULL) return;
  if (!frame->SelectedCells( fromRow, fromCol, toRow, toCol ))
    {
      frame->EntryCell ( fromRow, fromCol );
      toRow = fromRow;
      toCol = fromCol;
    }

  switch ( menu_select )
  {
      case 2 : // copy
         {
	   evm_copy(frame->GetWidget() );
         }
        break;
      case 3 :  // paste
        {
	  evm_paste(frame->GetWidget() );
	  frame->RedrawAll();
        }
        break;
      case 4 :  // clear ( back to -1 )
        {
	  bin_node *bnx = NULL;
	  bin_array *bax = frame->get_bin_array ();
	  if ( bax )
	    {
	      for ( numRows = fromRow; numRows <= toRow; numRows++ )
		{
		  bnx = bax->get_row_by_row ( numRows );
		  if ( bnx )
		    bnx->change_hw_bin ( bax->get_evobinmap(), -1 );  // clear it the hard way
		}
	      frame->RedrawCells( fromRow, fromCol, toRow, toCol );
	    }
	}
      break;
  default : break;
  }
}

void bin_sheet::max_menu ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *) //count column operations
{
  std::intptr_t menu_select = reinterpret_cast<std::intptr_t>(client_data);
  int fromRow = 0, fromCol = 0, toRow = 0, toCol = 0;
  int numRows = 0;
  bin_sheet *frame = NULL;

  frame =( bin_sheet*) evm_get_info_pointer(widget);
  if (frame == NULL) {
    return;
  }
  if (!frame->SelectedCells( fromRow, fromCol, toRow, toCol ))
    {
      frame->EntryCell ( fromRow, fromCol );
      toRow = fromRow;
      toCol = fromCol;
    }
  for ( numRows = fromRow; numRows <= toRow; numRows++ )
    {
      if ( menu_select == 2 )
	frame->SetCellText( numRows, (BinColumn)fromCol, "1", 0, LABEL_WITH_CONTENT, True );
      if ( menu_select == 3 )
	frame->SetCellText( numRows, (BinColumn)fromCol, "2147483647", 0, LABEL_WITH_CONTENT, True );
    }
  frame->RedrawCells( fromRow, fromCol, toRow, toCol );
}


void bin_sheet::pf_menu ( Widget widget, XtPointer client_data, XmAnyCallbackStruct * ) // p/f/x
{
  std::intptr_t menu_select = reinterpret_cast<std::intptr_t>(client_data);
  int fromRow = 0, fromCol = 0, toRow = 0, toCol = 0;
  int numRows = 0;
  bin_sheet *frame = NULL;

  frame =( bin_sheet*) evm_get_info_pointer(widget);
  if (frame == NULL) {
    return;
  }
  if (!frame->SelectedCells( fromRow, fromCol, toRow, toCol ))
    {
      frame->EntryCell ( fromRow, fromCol );
      toRow = fromRow;
      toCol = fromCol;
    }
  for ( numRows = fromRow; numRows <= toRow; numRows++ )
    {
      if (menu_select == 2 )
	frame->SetCellText( numRows, (BinColumn)fromCol, "PASS", 0, LABEL_WITH_CONTENT, True );
      if (menu_select == 3 )
	frame->SetCellText( numRows, (BinColumn)fromCol, "FAIL", 0, LABEL_WITH_CONTENT, True );
    }
  frame->RedrawCells( fromRow, fromCol, toRow, toCol );
}

void bin_sheet::overflow_menu ( Widget widget, XtPointer client_data, XmAnyCallbackStruct * ) // oflow, bypass
{
  std::intptr_t menu_select = reinterpret_cast<std::intptr_t>(client_data);
  int fromRow = 0, fromCol = 0, toRow = 0, toCol = 0;
  int numRows = 0;
  bin_sheet *frame = NULL;

  frame =( bin_sheet*) evm_get_info_pointer(widget);
  if (frame == NULL) {
    return;
  }
  if (!frame->SelectedCells( fromRow, fromCol, toRow, toCol ))
    {
      frame->EntryCell ( fromRow, fromCol );
      toRow = fromRow;
      toCol = fromCol;
    }
  for ( numRows = fromRow; numRows <= toRow; numRows++ )
    {
      if ( menu_select == 2 )
	frame->SetCellText( numRows, (BinColumn)fromCol, "BYPASS", 0, LABEL_WITH_CONTENT, True );
      if ( menu_select == 3 )
	frame->SetCellText( numRows, (BinColumn)fromCol, "STOP", 0, LABEL_WITH_CONTENT, True );
    }
  frame->RedrawCells( fromRow, fromCol, toRow, toCol );
}








//   ####   #####     ##    #####   #    #           ####   #    #  ######  ######
//  #    #  #    #   #  #   #    #  #    #          #       #    #  #       #
//  #       #    #  #    #  #    #  ######           ####   ######  #####   #####
//  #  ###  #####   ######  #####   #    #               #  #    #  #       #
//  #    #  #   #   #    #  #       #    #          #    #  #    #  #       #
//   ####   #    #  #    #  #       #    # #######   ####   #    #  ######  ######
#define OFFSET 4

static int on_dash_value = 0x4;
static int off_dash_value = 0x4;
static char dash75[2] = { 1,1 };
static char dash50[2] = { 1,2 };
static char dash25[2] = { 1,3 };
static char dash00[2] = { 1,4 };

// changed the following tables to support >16 sites MEM 129716 06/15/2010
const int GRAPH_SHEET_SITE1 = 5;

const char *sheet_headings_sw[ev_MaxSite+GRAPH_SHEET_SITE1] = {
  "SW#",
  "Bin Name",
  "Count",
  "Percent",
  "Graph"
};

const char *sheet_headings_hw[ev_MaxSite+GRAPH_SHEET_SITE1] = {
  "HW#",
  "Bin Type",
  "Count",
  "Percent",
  "Graph"};

int gsheet_cols[ev_MaxSite+GRAPH_SHEET_SITE1] = {
  40,
  150,
  60,
  60,
  250,
  40,  40,  40,  40,
  40,  40,  40,  40,
  40,  40,  40,  40,
  40,  40,  40,  40
};

graph_sheet::graph_sheet() :
  SpreadsheetInterface(),
  loco_graph(NULL),
  has_sw_heading(0)
{
  init_sheet();
}

graph_sheet::~graph_sheet()
{
  loco_graph = NULL;
}

double graph_sheet::get_totaltested ()
{
  if ( loco_graph )
    return loco_graph->get_totaltested();
  return 0;
}

double graph_sheet::get_countmax ()
{
  if ( loco_graph )
    return loco_graph->get_countmax ();
  return 0.0;
}

void graph_sheet::init_sheet()
{
  int numcols = 5; // add site display
  SetRowHeading( SH_NUMBERED );

  // add sites to the list of headings regardless as to number of sites
  // since during construction, we don't know yet how many we have
  for (int site = 0; site < ev_MaxSite; site++)
  {
    char siteHeading[12];
    sprintf (siteHeading, "Site %d", site+1);
    sheet_headings_sw[GRAPH_SHEET_SITE1+site] = SHStrDup (siteHeading);
    sheet_headings_hw[GRAPH_SHEET_SITE1+site] = SHStrDup(NULL);
    gsheet_cols[GRAPH_SHEET_SITE1+site] = 40;
  }

  SetDimensions( 20,  numcols );
  SetColHeadings((const char **)sheet_headings_sw);
  SetColMinWidths( gsheet_cols, True, 0, numcols, True, True);
  DisableResizeDragging ( True, False );
  resync_size(true);
}

void graph_sheet::set_graph ( graph_display *gdx )
{
  loco_graph = gdx;
  if (loco_graph )
    {
      loco_graph->update();
      resync_size();
    }
  RedrawAll();
}


// will redraw if something changes or needs_heading_reload is true
// added needs_heading_reload so that the sheet can get the proper headings
// when the known sites have actually been determined. MEM 129716 06/15/2010
void graph_sheet::resync_size(bool needs_heading_reload)
{
  bool do_redraw = false;
  int obj_rows = 1;
  int numcols = GRAPH_SHEET_SITE1;
  int numsites = 1;
  if(bin_cache)
  {
    numsites = bin_cache->get_known_sites();
  }
  numcols += numsites;

  int ss_cols = NCols(); // get the number of rows in the spreadsheet
  do_redraw = needs_heading_reload || ss_cols != numcols;

  if (numcols > ss_cols) {
    needs_heading_reload = true; // overrides
    InsertCols(numcols - ss_cols, ss_cols, False, 0, "", True); // add them at col end. (don't need -1 here)
  }
  else if (ss_cols > numcols) {
    DeleteCols(ss_cols - numcols, numcols-1, False, 0, "", True); // remove them from the end (-1 turns it to an index)
  }

  if ( loco_graph )
    {
      obj_rows = loco_graph->get_last()+1;

      if ( loco_graph->get_show_type() == 0     // change the graph headings, at times
	   || loco_graph->get_show_type() == 2
	   || loco_graph->get_show_type() == 4)
	{
    has_sw_heading = 0; // because of the values above
	  if ( needs_heading_reload ) // we should show the sw
	    {
	      SetColHeadings((const char **)sheet_headings_sw, true);
	    }
	}
      else
	{
      has_sw_heading = 1; // because of the show type values above
	    if (needs_heading_reload)
	    {
	      SetColHeadings((const char **)sheet_headings_hw, true);
	    }
	}
    }

  int ss_rows = NRows(); // get the number of rows in the spreadsheet

  int total_rows = obj_rows;
  do_redraw = do_redraw || total_rows != ss_rows;

  if (total_rows > ss_rows) {
    InsertRows(total_rows - ss_rows, 0, False, 0, "",true); // ad them at row 0.
  }
  else if (ss_rows > total_rows) {
    DeleteRows(ss_rows - total_rows, 0, False, 0, "",true); // remove them from the beginning
  }

  if(do_redraw)
  {
    RedrawAll();
  }
}

Boolean graph_sheet::StoreCellText(int, int, const char*, char, SHUndoEvent* )
{
  return True;
}

char *graph_sheet::FetchCellText (int row, int col, Boolean , Boolean )
{
  static char buffer[1024];
  if (loco_graph)
    {
      graph_row *gr = (graph_row  *)loco_graph->get_index ( row );
      if (gr)
	{
	  switch (col )
	    {
	    case 0 : // number
	      {
		sprintf ( buffer, "%d", gr->get_number() );
		return SHStrDup( buffer );
	      }
	    case 1 : // name
	      return SHStrDup( gr->get_name()? gr->get_name(): "" );
	    case 2 : // count
	      {
	  	sprintf ( buffer, "%d", gr->get_count(0) );
		return SHStrDup( buffer );
	      }
	    case 3 :	// calc % of total
	      {
		double value = 0.0;
		if ( get_totaltested () > 0.0 )
		  value =( (double)gr->get_count(0) / get_totaltested () ) * 100; // percentage
		sprintf ( buffer, "%3.2f%%", value );
		return SHStrDup( buffer );
	      }
	    case 4 : // feeds the graph cell
	      {
		sprintf ( buffer, "%d", gr->get_count(0) );
		return SHStrDup( buffer );
	      }
	    default : // site display
	      {
		if (has_sw_heading == 1) return SHStrDup( "" ); // none for hardbins
		else
		  {
		    int count = gr->get_count(col-4);
		    if ( count <= 0 ) return SHStrDup( "" );
		    sprintf ( buffer, "%d", count );
		    return SHStrDup( buffer );
		  }
	      }
	    }
	}
    }
  return SHStrDup( "" );
}

void graph_sheet::FetchCellStyle( int row, int col, SHStyleData *style)
{
  style->baseStyle = SH_STY_PLAIN;
  if ( row >= 0 && col >= 0 && col < 2 )
    {
      if ( loco_graph )
	{
	  graph_row *gr = (graph_row*)loco_graph->get_index ( row );
	  if (gr)
	    {
	      style->changeBackground ( gcm->get_color( gr->get_color()+ 6) );
	      style->changeForeground ( gcm->get_color( get_site_fg ( gr->get_color ()+ 6))); // 1-6-00 VG
	    }
	}
    }
  if ( col == 4 )
    {
      style->baseStyle = SH_STY_GRAPHIC;
    }
}

void graph_sheet::DrawCell(int row, int col )
{
  SHStyleData style;
  Widget wid = GetWidget();
  Display *display = XtDisplay(wid);
  Window window = XtWindow(wid);
  GC gc = GetGC(row, col);
  int left= 0, top=0, right=0, bottom=0, ox=0, oy = 0;

  GetCellStyleData(row, col, &style);
  GetCellLocation(row, col, left, top, right, bottom);

  if ( style.baseStyle = SH_STY_GRAPHIC )
    {
      //XClearArea ( display, window, left, top, (right-left), (bottom-top), False );
      XSetForeground( display, gc, style.background);
      XFillRectangle( display, window, gc, left, top, (right-left), (bottom-top));

      // do bargraph  -- countmax is determined elsewhere
      char *fct = FetchCellText ( row, col, False, False); // get copy of text value
      if (fct) // check mr.pointer
	{
	  int slen = fct ? strlen(fct): 0;
	  int cellvalue = atoi ( fct );  // convert it to integer

	  double step = (double)(right-left) / get_countmax(); // a step size of the max

	  double graphit = (double)cellvalue * step; // this cells pixel value

	  int plus00 = 0;
	  int plus25 = int (get_countmax() * 0.25 * step);
	  int plus50 = int (get_countmax() * 0.50 * step);
	  int plus75 = int (get_countmax() * 0.75 * step);

	  // draw the 0%,25%,50%,75% lines
	  XSetLineAttributes ( display, gc, 0, FillStippled, CapButt, JoinMiter );
	  XSetForeground( display, gc, style.foreground);
	  XSetDashes ( display, gc, 0, dash00, 2 );
	  XDrawLine ( display, window, gc, left+plus00, top, left+plus00, bottom );
	  XSetDashes ( display, gc, 0, dash25, 2 );
	  XDrawLine ( display, window, gc, left+plus25, top, left+plus25, bottom );
	  XSetDashes ( display, gc, 0, dash50, 2 );
	  XDrawLine ( display, window, gc, left+plus50, top, left+plus50, bottom );
	  XSetDashes ( display, gc, 0, dash75, 2 );
	  XDrawLine ( display, window, gc, left+plus75, top, left+plus75, bottom );

	  if ( graphit > 0.0 ) // draw bar
	    {
	      XSetForeground( display, gc, style.foreground);
	      XFillRectangle( display, window, gc,
			      // 			  left,
			      // 			  top + 2,
			      // 			  (int)graphit,
			      // 			  (bottom-top) - 3 );
			      left,
			      top + 1,
			      (int)graphit,
			      (bottom-top) - 1 );
	    }

	  if ( row == 0 ) // only label the 1st row...
	    {
	      //xor the gc
	      XSetState ( display, gc, style.background, style.foreground, GXxor, AllPlanes );
	      char number25[40], number50[40], number75[40], number100[40];
	      int fw25 = 0, fw50 = 0, fw75 = 0, fw100 = 0;
	      int s25 = 0, s50 = 0, s75 = 0;

	      sprintf (number25, "%d", int ( get_countmax() * 0.25) ); // build the strings
	      fw25 = XTextWidth (style.font, number25, strlen(number25) ); // get the widths
	      sprintf (number50, "%d", int ( get_countmax() * 0.5 ));
	      fw50 = XTextWidth (style.font, number50, strlen(number50) );
	      sprintf (number75, "%d", int ( get_countmax() * 0.75));
	      fw75 = XTextWidth (style.font, number75, strlen(number75) );
	      sprintf (number100, "%d", int (get_countmax() ) );
	      fw100 = XTextWidth (style.font, number100, strlen(number100) );

	      if ( (right-left) > (fw100 + fw25+ fw50 + fw75 + 16 ) ) { s25 = 1; s50 = 1; s75 = 1; }
	      else if ( (right-left) > ( fw100 + fw50 + 8 ) ) { s50 = 1; }

	      if (s25 > 0) XDrawString( display, window, gc, // draw 25% text
					left + plus25 - fw25 - 4, top + (bottom-top) - 1, number25, strlen(number25) );
	      if (s50 > 0) XDrawString( display, window, gc, // draw 50% text
					left + plus50 - fw50 - 4, top + (bottom-top) - 1, number50, strlen(number50) );
	      if (s75 > 0) XDrawString( display, window, gc, // draw 75% text
					left + plus75 - fw75 - 4, top + (bottom-top) - 1, number75, strlen(number75) );
	      XDrawString( display, window, gc, // always draw 100% text
			   left + (right-left) - fw100 - 4, top + (bottom-top) - 1, number100, strlen(number100) );

	      // un-xor the gc
	      XSetState ( display, gc, style.foreground, style.background, GXcopy, AllPlanes );
	      // oh! this looks like crap... use a mixed cell if you want to show graph+text!
	    }
	  XtFree (fct);
	}
    }
}

int sbnum_sort (const void *n1, const void *n2, void* bsort)
{
  int* iBsort_reverse = (int*)bsort;
  if ( n1 == NULL && n2 == NULL ) return 0;
  if ( n1 == NULL ) return (*iBsort_reverse)==0 ? 1 : -1;    // This stuff makes the empties
  if ( n2 == NULL ) return (*iBsort_reverse)==0 ? -1 : 1;    // appear at the bottom
  graph_row *gr1 = *(graph_row **) n1;
  graph_row *gr2 = *(graph_row **) n2;
  if ( gr1 == NULL && gr2 == NULL ) return 0;
  if ( gr1 == NULL ) return (*iBsort_reverse)==0 ? 1 : -1;    // This stuff makes the empties
  if ( gr2 == NULL ) return (*iBsort_reverse)==0 ? -1 : 1;    // appear at the bottom
  return( (*iBsort_reverse)==0 ? gr1->get_number () - gr2->get_number()
	  :  gr2->get_number() - gr1->get_number() );
}

int sbcount_sort (const void *n1, const void *n2, void* bsort)
{
  int* iBsort_reverse = (int*)bsort;
  if ( n1 == NULL && n2 == NULL ) return 0;
  if ( n1 == NULL ) return (*iBsort_reverse)==0 ? 1 : -1;    // This stuff makes the empties
  if ( n2 == NULL ) return (*iBsort_reverse)==0 ? -1 : 1;    // appear at the bottom
  graph_row *gr1 = *(graph_row **) n1;
  graph_row *gr2 = *(graph_row **) n2;
  if ( gr1 == NULL && gr2 == NULL ) return 0;
  if ( gr1 == NULL ) return (*iBsort_reverse)==0 ? 1 : -1;    // This stuff makes the empties
  if ( gr2 == NULL ) return (*iBsort_reverse)==0 ? -1 : 1;    // appear at the bottom
  return( (*iBsort_reverse)==0 ? gr1->get_count(0) - gr2->get_count(0)
	  : gr2->get_count(0) - gr1->get_count(0) );
}

int sbname_sort (const void *n1, const void *n2, void* bsort)
{
  int* iBsort_reverse = (int*)bsort;
  if ( n1 == NULL && n2 == NULL ) return 0;
  if ( n1 == NULL ) return (*iBsort_reverse)==0 ? 1 : -1;    // This stuff makes the empties
  if ( n2 == NULL ) return (*iBsort_reverse)==0 ? -1 : 1;    // appear at the bottom
  graph_row *gr1 = *(graph_row **) n1;
  graph_row *gr2 = *(graph_row **) n2;
  if ( gr1 == NULL && gr2 == NULL ) return 0;
  if ( gr1 == NULL ) return (*iBsort_reverse)==0 ? 1 : -1;    // This stuff makes the empties
  if ( gr2 == NULL ) return (*iBsort_reverse)==0 ? -1 : 1;    // appear at the bottom
  const char *s1 = gr1->get_name();
  const char *s2 = gr2->get_name();
  if ( s1 == NULL ) return (*iBsort_reverse)==0 ? 1 : -1;    // This stuff makes the empties
  if ( s2 == NULL ) return (*iBsort_reverse)==0 ? -1 : 1;    // appear at the bottom
  return (*iBsort_reverse)==0 ? strcmp (s1, s2) : strcmp (s2, s1);
}


///////////////////////////////////////////////////////////////

graph_row::graph_row( bin_node *bnx ) :
  bin_nodex(bnx),
  hb_num(-1),
  hb_count(0),
  hb_passfail(False)
{
}

graph_row::~graph_row()
{
  bin_nodex = NULL;
}

void graph_row::set_sbn ( bin_node *bnx )
{
  bin_nodex = bnx;
}


void graph_row::set_hbn ( int num, int count, int pf )
{
  hb_num = num;
  hb_count = count;
  hb_passfail = pf;
}


const int graph_row::get_number() // softbin number
{
  if ( bin_nodex )
    return bin_nodex->get_sw_bin();
  else
    return hb_num;
}

const int graph_row::get_count( int nsite )  // softbin count
{
  if ( bin_nodex )
    return bin_nodex->get_bin_count ( nsite );
  else
    return hb_count;
}

const char *graph_row::get_name()   // softbin name
{
  if ( bin_nodex )
    return bin_nodex->get_name ();
  else
    {
      if ( hb_passfail ) return "PASS";
      else  return "FAIL";
    }
}

const int graph_row::get_color()    // color of sb
{
  if ( bin_nodex )
    return bin_nodex->get_color();
  else
    {
      if ( hb_passfail ) return 0;
      else return 2;
    }

}


///////////////////////////////////////////////////////////////
// class graph_display : public pointer_base
// {
// protected :
//   int show_type;    // sw or hw bins
//   int show_always;  // use always bins
//   int show_limit;   // limit trip point
//   int show_sort;    // ascend/decend
//   bin_array *local_bin_cache; // pointer to bin_array object

graph_display::graph_display() :
  local_bin_cache(NULL),
  show_type(0),
  show_always(0),
  show_limit(0),
  show_sort(0),
  scountmax (10.0),
  hcountmax (10.0),
  totaltested (0.0)
{
}

graph_display::~graph_display()
{
  local_bin_cache = NULL;
  Zap();
}

graph_row *graph_display::alloc_node ()
{
  graph_row *temp = new graph_row;
  return ( temp );
}

void graph_display::dealloc_node ( int at_index )
{
  if ( get_index ( at_index ) != NULL )
    {
      graph_row* temp = ( graph_row*)get_index ( at_index );
      delete temp;
      temp = NULL;
      clear_index ( at_index );
    }
}

void graph_display::set_bin_cache ( bin_array *bax )  // pointer to the bin_array
{
  local_bin_cache = bax;
}


void graph_display::set_totaltested ( double value )
{
  totaltested = value;
}

double graph_display::get_totaltested ()
{
  return totaltested;
}

#include <math.h>
#include <float.h>

#define powi(a,i) (float)pow(a,(double)((int)i))
#define NUMBER_MINOR	8
#define MAX_MAJOR	8
static float pretty_nums[8] =
{
  0.1,
  0.2,
  0.25,
  0.5,
  1.0,
  2.0,
  2.5,
  5.0
};

double bigger ( double value )
{
  double range = 0.0, rnorm = 0.0, delta = 0.0, calcmax = 0.0;
  int nexp = 0, majornum = 0, minornum = 0, majordecimals = 0, ii = 0;

  range = value; // new ranger, always starts at 0
  if (range==0.0) nexp=0;
  else nexp = (int) floor(log10(range));
  rnorm = range / powi(10.0, nexp);
  for (ii = 0; ii < NUMBER_MINOR; ii++)
    {
      delta = pretty_nums[ii];
      majornum = (int) ((rnorm + 0.9999 * delta) / delta);
      if (majornum <= MAX_MAJOR)
	break;
    }
  delta *= powi(10.0, nexp);

  if (value > 0.0)
    calcmax = ((float) ((int) (( value + .9999 * delta) / delta))) * delta;
  else
    calcmax = value;

  return calcmax;
}

void graph_display::compute_autoscale ( double value )
{

  if ( show_type == 0 || show_type == 2 || show_type == 4 ) // swb
    {
      if (value < 10.0 )
	scountmax = 10.0;
      else if ( value >= scountmax ) // we his the ceiling, add more
	scountmax = bigger ( value);
    }
  else
    {
      if (value < 10.0 )
	hcountmax = 10.0;
      else if ( value >= hcountmax ) // we his the ceiling, add more
	hcountmax = bigger ( value);
    }
}

double graph_display::get_countmax ()
{
  if ( show_type == 0 || show_type == 2 || show_type == 4 ) // swb
    return scountmax;
  else
    return hcountmax;
}

void graph_display::set_show_type( int value ) { show_type = value; }
int graph_display::get_show_type() { return show_type; }
void graph_display::set_show_limit( int value )
{
  if (value<0)
    show_limit = 0;
  else
    show_limit = value;
}
int graph_display::get_show_limit(){ return show_limit; }
void graph_display::set_show_sort( int value )
{
  show_sort = value;
  value ? bsort_reverse = 1 : bsort_reverse = 0;
}

// softbin display
void graph_display::get_all_sbins_list() // get all sbins from bin_cache
{
  if (local_bin_cache)
    {
      compute_autoscale ( (double)local_bin_cache->get_largest_sw_count() );
      set_totaltested ((double)local_bin_cache->get_total_count() );
    }
}

void graph_display::filter_sbins_always () // get list of always display softbins
{
}

void graph_display::filter_sbins_limit ( int limitpt ) // add sbins that have tripped the limits
{
  int nn = 0, nmax = 0;
  bin_node *bnx = NULL;
  graph_row *grx = NULL;
  if ( local_bin_cache )
    {
      nmax = local_bin_cache->get_array_length();
      for ( nn=0; nn<nmax; nn++ )
	{
	  bnx = local_bin_cache->get_row_by_row (nn);
	  if ( bnx )
	    {
	      if ( bnx->get_bin_count(0) >= limitpt )
		{
		  grx = alloc_node();
		  if ( grx )
		    {
		      grx->set_sbn ( bnx);
		      insert_index ( 0, (void*)grx );
		      calculate_internals();
		    }
		}
	    }
	}
    }
}

void graph_display::filter_sbins_direction ( int skind ) // sort sbins ascend/decend
{
  int iBsort_reverse = bsort_reverse;
  if ( skind == 0 ) do_sort ( sbnum_sort, &iBsort_reverse );
  if ( skind == 2 ) do_sort ( sbcount_sort, &iBsort_reverse );
  if ( skind == 4 ) do_sort ( sbname_sort, &iBsort_reverse );
}

void graph_display::get_all_hbins_list() // get all hbins from bin_cache
{
  int nn = 0, nmax = 0, hbmax = 0;
  int hbn = 0;
  bin_node *bnx = NULL;
  graph_row *grx = NULL;
  if ( local_bin_cache )
    {
      compute_autoscale ( (double)local_bin_cache->get_largest_hw_count() );
      set_totaltested ((double)local_bin_cache->get_total_count() );

      nmax = local_bin_cache->get_array_length(); // find the largest defined HB programmed
      for ( nn=0; nn<nmax; nn++ )
	{
	  bnx = local_bin_cache->get_row_by_row (nn);
	  if ( bnx )
	    {
	      if ( bnx->get_hw_bin() > hbmax ) // see if we are already have this hb
		hbmax = bnx->get_hw_bin();
	    }
	}

      for ( nn=-1; nn<hbmax+1; nn++ ) // get the data from the cache  -100518 added 1
	{
	  grx = alloc_node();
	  if ( grx )
	    {
	      grx->set_hbn ( nn, local_bin_cache->get_hwbin_count(nn), local_bin_cache->get_hwbin_pf(nn));
	      insert_index ( 0, (void*)grx );
	      calculate_internals();
	    }
	}
    }
}

void graph_display::filter_hbins_always (int ) // always show all hbins?
{
}

void graph_display::filter_hbins_limit ( int value ) // add hbins that have tripped the limits
{
  graph_row *grx = NULL;
  int nn = 0, nmax = get_array_length();
  for ( nn=0; nn<nmax; nn++ )
    {
      grx = ( graph_row*)get_index ( nn );
      if ( grx )
	{
	  if ( grx->get_count(0) < value)
	    {
	      dealloc_node(nn); // and squeeze the slot
	    }
	}
    }
  compress_array();
  calculate_internals();
}

void graph_display::filter_hbins_direction ( int skind ) // sort hbins ascend/decend
{
  int iBsort_reverse = bsort_reverse;
  if ( skind == 1 ) do_sort ( sbnum_sort, &iBsort_reverse );
  if ( skind == 3 ) do_sort ( sbcount_sort, &iBsort_reverse );
}

void graph_display::update() // conditions have changed, recreate the display list
{
  Zap();
  if ( show_type == 0 || show_type == 2 || show_type == 4 ) // swb
    {
      get_all_sbins_list();
      filter_sbins_always ();
      filter_sbins_limit(show_limit);
      filter_sbins_direction(show_type);
    }
  else // hwb
    {
      get_all_hbins_list();
      filter_hbins_always (show_always);
      filter_hbins_direction(show_type);
      filter_hbins_limit(show_limit);
     }
}

void graph_display::Zap()  // removes contents in the list
{
  for ( int i=0; i<void_ptr_length; i++ )
    dealloc_node(i);
  calculate_internals();
}
