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
// file that handles complex client message interactions.

#include <tool_globals.hxx>
#include <globalWid.hxx> 
#include <Device.hxx>
#include <ev_UserMode.hxx>
#ifndef _motif_common_hxx_
#include <motif_common.hxx>
#endif
#include <Xm/ScrollBar.h>
#include <Xm/AtomMgr.h>
#include <X11/Xlib.h>
#include <Xm/Xm.h>

extern int map_mode; // 10-12-93 VG
extern int pop_mode;
extern int show_test_time; // 3-23-94 VG
extern bin_array *bin_cache; 
extern graph_display *bin_grapher;
extern EV_Comm *parent_comm; // 5-13-94 VG
extern Widget mainWindow;    //LTXun18597 -phu
extern void tool_sig_handler(int sig, int code=0, sigcontext* scp=NULL, char* addr=NULL);
extern int blowout_sites, blowout_number; // 2-7-95 VG

void update_bin_site ( int override_match = False ); // in ClientMessage.cxx
int get_contrasting_fg ( int gcm_color_index ); // 9-24-93 VG, in bgo.cxx
void set_alert_text ( const char* string ); // 05-12-2004 VG

static int cache_bin = -1;
AccessControl *AccControl = NULL;
static char *overlay_object_name = NULL; // for object overlay 9/9/04 VG
static char *html_results_filename = NULL; 

const char *get_html_filename()
{
  return (const char *)html_results_filename;
}

void set_html_filename ( char *str )
{
  if (html_results_filename)
    delete [] html_results_filename;
  if (str)
    {
      int len = strlen (str);
      if (len>0)
	{
	  html_results_filename = new char [len+1];
	  strcpy ( html_results_filename, str);
	  
	  // test to see if its good, clear it if its not.
	  FILE *fpx = fopen ( html_results_filename, "w" ); // read it?, no write it 102228
	  char msg[2048];
	  
	  if ( fpx == NULL ) // baaaaad
	    {
	      sprintf ( msg, "Can not access file %s", html_results_filename );
	      set_alert_text ( msg ); 
	      
	      if ( html_results_filename) delete [] html_results_filename;
	      html_results_filename = NULL;
	    }
	  else // sok.
	    {
	      sprintf ( msg, "Accepted file %s", html_results_filename );
	      set_message_text ( msg ); 
	      if ( fpx != stderr ) 
		fclose (fpx);

	      if ( XmToggleButtonGetState ( enableHtmlButton ) ) 
		if ( html_results_filename )
		  bin_cache->render_html ( html_results_filename );
	    }
	}
    }
}

void reset_tool_display() // production lockout 4-28-95 VG
{
    if (AccControl == NULL)
        AccControl = new AccessControl ();
    evu_UserMode effective_user_mode = tr_sp -> GetUserMode ();
    evu_UserMode umode = AccControl -> GetUserMode (evu_BinSpreadsheet);
    if ((umode == evu_DeviceEngr) || (umode <= effective_user_mode))
    {
        TR_DEBUG0( TOOL_CLASS, BIT_1, 0, "reset_tool_display() engineering mode" );
        XtSetSensitive ( sheetDrawingArea, True );
        XtSetSensitive ( commandText, True );
    }
    else
    {
        TR_DEBUG0( TOOL_CLASS, BIT_1, 0, "reset_tool_display() production mode" );
        XtSetSensitive ( sheetDrawingArea, False ); // grey out ss command_line, ss drawing area
        XtSetSensitive ( commandText, False );
    }

    umode = AccControl -> GetUserMode (evu_BinSelectBinMap);
    if ((umode == evu_DeviceEngr) || (umode <= effective_user_mode))
        XtSetSensitive ( activeBinmapButton, True );
    else
    	XtSetSensitive ( activeBinmapButton, False );
    
    if (sitez != NULL) {
      umode = AccControl -> GetUserMode (evu_BinLoadedSites);
      if ((umode == evu_DeviceEngr) || (umode <= effective_user_mode))
	sitez->set_loaded_site_sensitive ( True );
      else
	sitez->set_loaded_site_sensitive ( False );
      
      umode = AccControl -> GetUserMode (evu_BinSelectedSites);
      if ((umode == evu_DeviceEngr) || (umode <= effective_user_mode))
	sitez->set_selected_site_sensitive ( True );
      else
	sitez->set_selected_site_sensitive ( False );
      
      sitez->RedrawAll();
    }
}



/// the number of sites has changed via the adapterboard
/// most probably, recompute and fix the site count in 
/// the main display. This is hopefull a non-realtime
/// operation
void update_site_count() // 10-28-94 VG
{
  int rows = 1, xrows = 0 , loaded_rows = 0;

  {
    SharedMemory::lock shmLock;
    Loadboard *aboard = (Loadboard *)EV_CURTP->GetActiveLoadboard();  // from OT requirements... 12-15-94 VG
    if ( aboard )
      rows = aboard->GetMaxSite(); 
  }

  // 140519 manually count loaded sites 
  char buff[20];
  memset( buff, 0, 20);
  int nn = 1, tcount = EV_CURTP->GetLoadedSites().GetMaxSite();
  for ( nn = EV_CURTP->GetLoadedSites().GetFirstValidSite (); nn<=tcount; nn++) 
    if ( EV_CURTP->GetLoadedSites().IsSiteSet( (ev_SiteNumber) nn ) )
      loaded_rows++;
  sprintf ( buff, "%d", loaded_rows );
  set_motif_text ( loadedText, buff );
  
  if ( rows != bin_cache->get_known_sites() )
    {
      bin_cache->set_known_sites ( rows );
      sitez->resync_size();
      graphz->resync_size();
      if ( rows > 1 && blowout_sites ) // attempt resize operation 2-7-95 VG
	{
	  // change main area window size ...
	  Dimension newheight = 0, xheight = 0, mheight =0, sheight = 0; 
	  XtVaGetValues ( main_window, XmNheight, &mheight, NULL );
	  XtVaGetValues ( siteScrolledWindow, XmNheight, &sheight, NULL );
	  xheight = mheight - sheight;  // compute just main window size...
	  if ( rows > blowout_number ) xrows = blowout_number;  // limit blowout
	  else xrows = rows;       // how big it gets ...
	  newheight = 22 +  // top row height
	    ( 26 * xrows ) + // bin row heights
	    30;  // scroll bar and "fat" height -  compute new scrolled window size
	  XtVaSetValues ( main_window, XmNheight, newheight + xheight, NULL );
	}
      sitez->RedrawAll();
  }
}


/// the system is executing update all relevant displays
void inProcess( int value ) // 2-25-94 VG
{
  TR_DEBUG0( TOOL_CLASS, BIT_1, 0, "************************************************inProcess()" );
  binz->set_in_progress(value);
  sitez->RedrawAll();
  set_message_text ( "Testing in progress..." );
  TR_DEBUG0( TOOL_CLASS, BIT_22, 0, " inProcess() ends" );
}

// 138829 2013-03-21 MEM re-read the bin counts for all of the bins.
void reset_bin_counts()
{
 if(bin_cache)
 {
   SharedMemory::lock shmLock;
   bin_cache->reset_bin_counts();
 }
}
/// Testing is completed, find out the results as quickly 
/// as possible because the next test may happen VERY soon.
/// Use the semaphore as little as possible.
void update_bin_site ( int ) // find out what happened ?!
{
  // For ILQA, we use the last bin (from the ILQA run) or the bin from production
  // The CombinedBins in EVO_Flow will contain the right data for this
  // This UseCombinedBins flag will make GetBin and any other API use that bin set.
  EVO_Flow::SetUseCombinedBins(true);

  char Buff[80], buffer[1024];
  double etime1 = 0.0, etime2 = 0.0, etimex = 0.0;  
  binz->not_in_progress();
  TR_DEBUG0( TOOL_CLASS, BIT_1, 0, "update_bin_site ()" );
  if ( map_mode == 1 ) XMapWindow ( DisplayP, WindowID);  // 10-4-93 VG
  if ( pop_mode == 1 ) UnisonRaiseTool ( DisplayP, WindowID ); //140398 replace XRaiseWindow


  ////
  ////  semaphore ops here 
  ////
  {
    SharedMemory::lock shmLock;
    EVO_Flow *real_flow = (EVO_Flow *)EV_CURTP->GetActiveNewFlow();  // 1-25-95 VG
    if ( real_flow )
      {
	int site_number =0, msites = 1;
	msites = sitez->get_known_sites();  // iterate thru active sites
        std::set<EVO_Bin*> currentBins;
	for ( site_number =1; site_number<msites+1; site_number ++ )
	  {
	    if ( sitez->get_site_enable ( site_number) )// feed it to our model
	      {
                 if( real_flow->GetBinWithNullHardware( site_number ) != NULL )
                    bin_cache->update_site_bin( site_number, NULL );
                 else
                 {
                    auto bin = static_cast<EVO_Bin*>(real_flow->GetBin(site_number));
                    bin_cache->update_site_bin(site_number, bin);
                    currentBins.insert(bin);
                 }
		bin_cache->update_site_serial(site_number, EV_CURTP->GetCurSerial ( site_number ));
		bin_cache->update_site_testtime (site_number,
		   EV_NS(real_flow->GetLastExecTimeExpr()->GetValue(NATURAL_FORMAT, 0, site_number ) ) ); 
		bin_cache->update_site_cummtime (site_number,
                   EV_NS(real_flow->GetCumulativeTimeExpr()->GetValue(NATURAL_FORMAT, 0, site_number ) ) );
 	      }
	  }

        // to always show ILQA bins if it has any bin count.
        // currentBins has no ILQA bins if the ILQA subflow is not executed in the current run.
        if (!currentBins.empty())
        {
            auto &ilqaBins = real_flow->GetILQABins();
            int num = ilqaBins.LargestDefined() + 1;
            if (num > 0)
            {
                num = min(num, msites + 1);
                for (int site = 1; site < num; ++site)
                {
                    auto bin = static_cast<EVO_Bin*>(ilqaBins[site].dref());
                    // update ilqa bin data if not updated yet and has count
                    if (bin && currentBins.count(bin) == 0 && bin->GetCombinedCount() > 0)
                        bin_cache->update_site_bin(-1, bin);
                }
            }
        }
      }
    etime1 = EV_CURTP->evExecuteTime(ev_False); // 1st exec time 
    etime2 = EV_CURTP->evExecuteTime(ev_True); // current exec time
    if ( etime2 == 0.0 ) etimex = etime1;   // get rid of 1st time exec time bug ??? 7-10-95 VG
    else etimex = etime2;
   }
  ////
  //// end semaphore ops 
  ////

  bin_grapher->update(); // get new info from bin_cache, recalc plots
  sitez->RedrawAll();    // and redraw everything for added freshness.
  binz->RedrawAll();  
  graphz->resync_size();
  graphz->RedrawAll();  

  sprintf(Buff, "%sS", EV_NS(feng( etimex, 6) ));
  set_motif_text ( totalTimeText, Buff ); // by popular demand 6-23-95 VG
  sprintf ( buffer, "Testing completed in %s", Buff );
  set_message_text (buffer );

  /// testing results ...  
  if ( XmToggleButtonGetState ( enableHtmlButton ) ) 
    if ( html_results_filename )
      bin_cache->render_html ( html_results_filename );
  
  /////bin_cache->DebugDump(); // look at the cached database
  
  TR_DEBUG0( TOOL_CLASS, BIT_1, 0, "EXIT update_bin_site ()" );
}

void client_message_handler( Widget, XtPointer, XEvent *event )
{
  if ( event->type != ClientMessage )
    {
      TR_DEBUG0( TOOL_CLASS, BIT_1, 0, "Ouch, that wasnt a client message !!!" );
    }
  else
    {
      int16 message1 = ((window_notify_data_field *)&event->xclient.data)->param1;
      int16 message2 = ((window_notify_data_field *)&event->xclient.data)->param2;
      int16 message3 = ((window_notify_data_field *)&event->xclient.data)->param3;
      int16 message4 = ((window_notify_data_field *)&event->xclient.data)->param4;
      int queue_len = QLength( gcm->get_display());
      for (int i=0; i < queue_len; i++)
	{
	  XEvent next_match_event;
	  memset( &next_match_event, 0, sizeof( XEvent ));
	  XPeekEvent (gcm->get_display(), &next_match_event);
	  Window wid	= next_match_event.xclient.window;	
	  int16 next_msg1	= ((window_notify_data_field *)&next_match_event.xclient.data)->param1;
	  int16 next_msg2	= ((window_notify_data_field *)&next_match_event.xclient.data)->param2;
	  int16 next_msg3	= ((window_notify_data_field *)&next_match_event.xclient.data)->param3;
	  int16 next_msg4	= ((window_notify_data_field *)&next_match_event.xclient.data)->param4;
	  TR_DEBUG4( TOOL_CLASS,(BIT_1 | BIT_22),0,
		     "ClientMessage:next_match_event:msg1=%d,msg2=%d,msg3=%d,msg4=%d",
		     next_msg1, next_msg2, next_msg3, next_msg4);
	  if ((wid == WindowID) && (next_msg1 == message1) && (next_msg2 == message2) &&
	      (next_msg3 == message3) && (next_msg4 == message4) )
	    {
	      // if event is exactly the same as previous one, remove it
	      XNextEvent (gcm->get_display(), &next_match_event);
	    }
	} // end for
      
      TR_DEBUG7( TOOL_CLASS, BIT_3, 0, 
		 "client message %s %d (%X) %d, %d, %d - serial = %X qualified past gobbler...",
		 EV_Name_ev_action( message1), message1, message1, 
		 message2, message3, message4, event->xclient.serial );
 
      switch (message1)
	{
        case EV_NOTIFY_LICENSE: 
	  {
	    reset_tool_display();  // production lockout 4-28-95 VG
	    set_message_text ( "Received message to reset tool mode..." );
	  }
        break;
	
	case EV_DISCONNECT  :
	  {
	    if (message2 == EV_BEGIN_ACTIONS)
	      {
		if ( bin_cache && bin_cache->get_evobinmap()  ) // only if there is an object loaded
		  {
		    char *oname = XmTextGetString ( binmapText ); // get name out of tool, the object  
		    bin_cache->set_evobinmap( NULL );  // found it, 
		    set_motif_text( binmapText, "" );
		    if ( oname ) overlay_object_name = strdup(oname); // save name for reload
		    set_message_text ( "Overlaying object, it will be reloaded upon completion." ); 
		    XtFree((char*)oname );
		  }
	      }
	    else if ( message2 == EV_END_ACTIONS )
	      {
		if ( overlay_object_name != NULL ) // only if we captured a name
		  {
		    BaseSymbol *temp_bm = NULL;
		    SharedMemory::lock shmLock;
		    temp_bm = TR_FindSymbol ( overlay_object_name );
		    if ( temp_bm && bin_cache )
		      {
			bin_cache->set_evobinmap ( (EVO_BinMap *)temp_bm  ); 
			  if ( bin_cache->get_evobinmap()  )
			  {
			    bin_cache->get_evobinmap()->InstallBinMap();
			    set_motif_text( binmapText, bin_cache->get_evobinmap()->GetName() );
			    bin_grapher->update(); // get new info from bin_cache, recalc plots
			    binz->RedrawAll();  
			  }
		      }
		    if (overlay_object_name) free (overlay_object_name);
		    overlay_object_name = NULL;
		    set_message_text ( "Done with object overlay operation." );  
		  }
	      }
	    
	  }
	break;
	
	case EV_CHANGE :  // may get this message to open the SS, and scroll to a softbin number
	  {               // to fix spr.1572 only 1 bintool, 5-13-94 VG
	    if ( parent_comm ) 
	      { 
		if ( parent_comm->get_uif1() == 1 ) 
		  {
		    if (! XtIsManaged(mainWindow) ) // called to duty ?  //LTXun18597
		      {
			XtManageChild(mainWindow);    //LTXun18597
			XtPopup(XtParent(mainWindow), XtGrabNone);    //LTXun18597
		      }
		    else UnisonRaiseTool ( XtDisplay(mainWindow), XtWindow(XtParent(mainWindow)) );  // 3-28-95 VG
 		    int sw_bin = parent_comm->get_uif2();
		    if ( binz->GetWidget() > reinterpret_cast<void*>(0) )
		      {
			char buf[132];
			sprintf ( buf, "Scroll to Software bin number %d", sw_bin );
			set_message_text (  buf );
			binz->scroll_to_row ( sw_bin );
			binz->RedrawAll();
		      }
		    parent_comm->set_uif1 ( 0 );  // turn it off, just in case...
		  }
		parent_comm->notify_parent(EV_CURSOR_CHANGE); // change cursor in parent back to original
	      }
	  }
	break;

        // 138829 2013-03-21 MEM need to re-read just the bincounts after a refresh.
        // however, bintool wasn't actually gettting the reset events.
      case EV_RESET:
        {
          set_message_text ( "Test Program has been reset." );  
        }
break;
	case EV_TEST_PROG :
	  {
	    char buf[132];
	    sprintf ( buf, "EV_TEST_PROG, %d, %d, %d - serial = %lX",
		      message2,message3,message4, event->xclient.serial );
	    // spammy - no value         set_message_text (  buf );

      // 138829 2013-03-21 MEM removed the unused message2== EV_RESET etc code

	    if ( message2 == EV_TP_NT_SHOW_STATE && message3 == EV_TP_RUNNING )
	      inProcess( BIN_TEST_STATE_TEST ); // 2-25-94 VG

	    if ( message2 == EV_TP_NT_SHOW_STATE && message3 == EV_TP_CADENCE_BREAK ) 
	      inProcess( BIN_TEST_STATE_BRK ); // 100738 AE 120307

	    if ( message2 == EV_TP_NT_BREAK ) 
	      inProcess( BIN_TEST_STATE_BRK ); // 102059 

	    if ( message2 == EV_TP_NT_LOADBOARD )
	      update_site_count(); //active loadboard changed 12-15-94 VG
	    if ( message2 == EV_TP_NT_BINMAP ) // LTXtr07587, 8-5-96 VG
	      {
		if ( XtIsRealized(activeBinmapText ) )
		  if ( XtIsManaged(activeBinmapText ) ) // update it if visible, necessary.
		    {
		      SharedMemory::lock shmLock;  
		      if ( EV_CURTP->GetActiveBinMap() ) 
			set_motif_text( activeBinmapText, EV_CURTP->GetActiveBinMap()->GetName() );
		      else
			set_motif_text( activeBinmapText, NULL );
		    }
	      }
  
	  }
	if ( message2 == EXEC_SUMMARY ) // && ( message3 == EV_CLEAR_PARTIAL || message3 == EV_CLEAR_FINAL ))
	  { // 105275 bintool doesnt clear counts at summary. Rebuild internal cache on ANY summary change.
	    bin_cache->collect_evobins(); // (re)load bins from symbol table to fill our model
	    update_bin_site( True ); // need to update the main display too 12-9-05 VG
	  }
//	if (message2 == EV_OBJECT_DEL) // Test has been deleted time to update screen. --peh 02-20-02
//	  if ( XtIsRealized(activeBinmapText ) ){
	    // binz->get_test_program_bins();
	    // binz->update();
	    // binz->draw_list();
//	  }
    /// 135783 2013-08-01 MEM So that the spreadsheet will get updated
    if(message2 == EV_TP_NT_ENDBATCH || message2 == EV_RENAME)
    {
      bin_array *ba = binz->get_bin_array ();
      binz->set_bin_array(ba);
      binz->RedrawAll();
    }
	break;
	case EV_BIN :  // talk to a flowtool, 4-18-95 VG
	  if ( message2 == EV_INTERTOOL && message3 == EV_GLOBAL_REFRESH )
	    {
	      // binz->get_test_program_bins();
	      // binz->update();
	      // binz->draw_list();
	    }
	  break;
	case EV_FLOW:
	  update_bin_site( True );
	  break;
	case EV_ETEST:
	  break;
	case EV_GLOBAL_REFRESH :
	  {
	    SharedMemory::lock shmLock;
	    if ( EV_CURTP->GetState() == EV_TP_BREAK ) inProcess( BIN_TEST_STATE_BRK ); // 102059 
	      else 
        {
// 151176 vsargsya 2014_01_29
          reset_bin_counts(); // update all of the bin counts

          update_bin_site( True ); // carry on with normal updating

        }
	  }
	break;
	case EV_DISPLAY_SITE_CHANGE :
	  {
	    set_message_text ( "The Displayable Sites status has changed." );  // 10-28-94 VG
	    update_site_count(); // 10-28-94 VG
	    if (  bin_cache && bin_cache->get_test_state() < BIN_TEST_STATE_BRK ) // 102059
	      update_bin_site( True );
	  }
	break;
	case EV_LOADED_SITE_CHANGE :// 12-15-94 VG
	  {
	    set_message_text ( "The Loaded Sites status has changed." );  // 10-28-94 VG
	    if (  bin_cache && bin_cache->get_test_state() < BIN_TEST_STATE_BRK ) // 102059
	      update_site_count(); 
	  }
	break;
	case EV_TP_DELETE: // SHUTDOWN TOOL
	case EV_QUIT:
	  set_message_text ( "Exiting Tool." ); 
	  tool_sig_handler(0);
	  break;
	default : 
	  { 
	    TR_DEBUG7( TOOL_CLASS, BIT_1, 0, 
		       "client message %s %d (%X) %d, %d, %d - serial = %X not handled",
		       EV_Name_ev_action( message1), message1, message1, 
		       message2, message3, message4, event->xclient.serial );
	  }
	break;
	} // end switch
    } // end else
}

/* ***************************************************************************** */

#define EV_USER_MODE_CXX
#include <ev_UserMode.hxx>
