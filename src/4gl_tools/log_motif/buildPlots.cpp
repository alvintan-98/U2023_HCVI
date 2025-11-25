////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//       Confidential and Proprietary.  Copyright (C) 1994 by LTX,                //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//  LTX/Trillium reserves all rights, title and interest with respect to copying, //
//  modification or the distribution of such software programs and associated     //
//  documentation.                                                                //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
#include <Xm/Xm.h>

#ifndef TR_TYPEDEFS
#endif
#ifndef SYMTAB_HXX
#endif
#ifndef TESTPROG_HXX
#endif
#ifndef EV_LOGCOMPOSITE_HXX
#endif
#ifndef LOG_OBJECT_HXX
#endif
#ifndef _XmText_h
#include <Xm/Text.h>
#endif
#include <Xm/ScrollBar.h>
#include <Xm/AtomMgr.h>
#include <stdlib.h>
#include <X11/Xlib.h>
#include <stdio.h>
#ifdef EXPORT
#undef EXPORT
#endif
#include <log_matrix.hxx>
#include <SciPlot.h>
 

#define MAX_SCIPLOT_SETS 1024
 
extern char *program_name;
extern Widget Shell000, graph_histo;
extern Widget verticalScrollBar;
extern Widget horizontalScrollBar;
extern Display *DisplayP;
extern Window WindowID;
extern Gcm *gcm;
extern EV_Comm *parent_comm;
extern log_frame *LogFrame;
extern Widget logarea,legendButtonh;  // 1-22-94 VG
// histogram replacement 6-3-05 VG
extern graph_sheet *sheet_histo;

static char **point_labels = NULL; // 3-3-944 VG
static char **set_labels = NULL;
static char **hpoint_labels = NULL;
static char *main_title[] = { NULL, NULL };
static char *footer_title[] = { NULL, NULL,NULL,NULL };

// data for configuring histograms
double h_start,h_stop,h_nbuck,h_sbuck;
Boolean Start = False, Stop = False, nBuck = False, sBuck = False;
extern Widget startButton, stopButton, histo_start_string, histo_stop_string;
extern Widget sBuckButton, nBuckButton,sBuckText, nBuckText;
void UpdateStatus ( char* string );  //86643 5/12/2004 VG 
void AlertStatus ( const char* string ); //86643 5/12/2004 VG


struct siplot_key
{
  int num;
  double *x_array;
  double *y_array;
  char *name;
}; 

struct siplot_config
{
  const char *color;
  int point_style;
  int pixel;
};

siplot_config pconfig[] = 
{
  { "#000000", XtMARKER_CIRCLE,     0 },   //0
  { "#FFFF00", XtMARKER_DIAMOND,    0 },   //1
  { "#000080", XtMARKER_SQUARE,     0 },   //2
  { "#FF00FF", XtMARKER_BOWTIE,     0 },   //3
  { "#008000", XtMARKER_UTRIANGLE,  0 },   //4
  { "#FF0000", XtMARKER_HOURGLASS,  0 },   //5
  { "#008080", XtMARKER_DTRIANGLE,  0 },   //6
  { "#00FFFF", XtMARKER_FUTRIANGLE, 0 },   //7
  { "#800000", XtMARKER_LTRIANGLE,  0 },   //8
  { "#00FF00", XtMARKER_FSQUARE,    0 },   //9
  { "#800080", XtMARKER_RTRIANGLE,  0 },   //10
  { "#0000FF", XtMARKER_FCIRCLE,    0 },   //11
  { "#808000", XtMARKER_FRTRIANGLE, 0 },   //12
  { "#808080", XtMARKER_FLTRIANGLE, 0 },   //13
  { "#C0C0C0", XtMARKER_FDTRIANGLE, 0 },   //14
  { "#FFFFFF", XtMARKER_FDIAMOND,   0 }    //15
};

Widget graph = NULL;
siplot_key sci_list_ref[MAX_SCIPLOT_SETS];
int dopoints = True;

void init_sciplot ()
{
  int nn=0;
  
  for ( nn=0; nn<16; nn++ )
    pconfig[nn].pixel = SciPlotAllocNamedColor( graph, (pconfig[nn].color) );
  
  for ( nn=0; nn<MAX_SCIPLOT_SETS; nn++ )
    {
      sci_list_ref[nn].num = 0;
      sci_list_ref[nn].x_array = NULL;
      sci_list_ref[nn].y_array = NULL;
      sci_list_ref[nn].name = NULL;
    }  
}

int read_histogram_window()
{
  char *txtstring = NULL;
  int state = 0;
  
  Start = XmToggleButtonGetState  ( startButton );
  Stop  = XmToggleButtonGetState  ( stopButton );
  nBuck = XmToggleButtonGetState  ( nBuckButton );
  sBuck = XmToggleButtonGetState  ( sBuckButton );
  
  // remember, atof returns 0.0 on an illegal value...
  if(Start)
    {
      txtstring = XmTextGetString( histo_start_string );
      if( txtstring )
	{
	  h_start = atof(txtstring);
	  XtFree( txtstring );
	}
    }
  if(Stop)
    {
      txtstring = XmTextGetString( histo_stop_string );
      if( txtstring )
	{
	  h_stop = atof(txtstring);
	  XtFree( txtstring );
	}
    }
  if(nBuck)
    {
      txtstring = XmTextGetString( nBuckText );
      if( txtstring )
	{
	  h_nbuck = atof(txtstring);
	  XtFree( txtstring );
	}
      if(h_nbuck == 0.0) nBuck = False; // can\'t use 0 buckets
    }
  if(sBuck)
    {
      txtstring = XmTextGetString( sBuckText );
      if( txtstring )
	{
	  h_sbuck = atof(txtstring);
	  XtFree( txtstring );
	}
      if( h_sbuck == 0.0) sBuck = False; // can\'t use a bucket size of 0
    }
  // see histogram_931109 (valGreene) for this table
  if( Start ) state += 8;
  if( Stop ) state += 4;
  if( nBuck ) state += 2;
  if( sBuck ) state += 1;
  TR_DEBUG8( LOG_TOOL, BIT_1, 0, "histogram buttons: Start(%c):%f    Stop(%c):%f   Num(%c):%f   Size(%c):%f",
	     Start?'T':'F',h_start,
	     Stop?'T':'F',h_stop,
	     nBuck?'T':'F',h_nbuck,
	     sBuck?'T':'F',h_sbuck);
  return state;
}


void hist_limits( int Set, double *min, double *max)
{
  double dtmp = 0.0;
  double Min = 99999999.0, Max = 0.0;
  EVO_Log *log1 = LogFrame->get_log();
  int rows = log1->GetMaxRowIndex(0) + 1;
  int status = 0;
  
  for(int indx=0;indx<rows;indx++)
    {
      dtmp = LogFrame->get_data(indx,Set,&status);
      if(status)continue;
      if( dtmp > Max ) Max = dtmp;
      if( dtmp < Min ) Min = dtmp;
    }
  *min = Min;
  *max = Max;
}

#define NUM_BARS 20

void translate_logdata_to_histogram()
{
  int set=1, sets = 0,status = 0;
  int rows = 0;
  double Min = 99999999.0, Max = 0.0;
  int maxInt=0;
  double barCnt = 0.0;
  double barIncr = 0.0, dtmp = 0.0;
  int indx =0, orange_p = 0, orange_m = 0;
  int *darr = NULL;
  double average = 0.0;
  char tmpstr[64],setnames[256];
  int state = 0;
  const char *dummy = NULL;
  
  EVO_Log *log1 = LogFrame->get_log ();
  if ( log1 )
    {
      SharedMemory::lock shmLock;
      state = read_histogram_window(); // loads Booleans and values
      
      // here, perhaps figure out WHICH column to use, put it into "set".
      {
	int cols = 0,indx_inner=0;
	double tMax =0.0,tMin =0.0;
	set = 0;
	cols = log1->GetMaxColumnIndex();
	
	for(indx_inner=1;indx_inner<=cols;indx_inner++)
	  {
	    if( log1->GetColumnEnable(indx_inner))
	      {
	    
		hist_limits(indx_inner,&tMin,&tMax);
		if( tMin < Min ) Min = tMin;
		if( tMax > Max ) Max = tMax;
		if(!set) set = indx_inner;
	      }
	  }
      }
      if( !set )
	{
	  AlertStatus( "ILLEGAL: select at least one column." );
	  return;
	}
      
      barCnt = NUM_BARS;
      
      switch(state)
	{
	case 0:
	  barIncr = (Max-Min)/barCnt;
	  break;
	case 1: // Size only...
	  barIncr = h_sbuck;
	  barCnt = (Max-Min)/barIncr + 1.0;
	  break;
	case 2: // only number of buckets specified
	  barCnt = h_nbuck;
	  barIncr = (Max-Min)/barCnt;
	  break;
	case 3: // ?? Number of buckets, size given
	  barIncr = h_sbuck;
	  barCnt = h_nbuck;
	  Max = Min + barCnt*barIncr;
	  break;
	case 4: // ?? stop value only
	  Max = h_stop;
	  barIncr = (Max-Min)/barCnt;
	  break;
	case 5: // Stop and size given
	  Max = h_stop;
	  barIncr = h_sbuck;
	  barCnt = (Max-Min)/barIncr + 1.0;
	  break;
	case 6:  // Stop value, number of buckets given.
	  Max = h_stop;
	  barIncr = (Max-Min)/barCnt;
	  break;
	case 7: // ?? stop, number, and size given?
	  Max = h_stop;
	  barIncr = h_sbuck;
	  barCnt = h_nbuck;
	  Min = Max - barIncr*barCnt;
	  break;
	case 8: // ?? Start value only
	  Min = h_start;
	  barIncr = (Max-Min)/barCnt;
	  break;
	case 9: // Start and size given
	  Min = h_start;
	  barIncr = h_sbuck;
	  barCnt = (Max-Min)/barIncr + 1.0;
	  break;
	case 10: // Start value, number of buckets given.
	  Min = h_start;
	  barCnt = h_nbuck;
	  barIncr = (Max-Min)/barCnt;
	  break;
	case 11: // ?? Start, number and size given.
	  Min = h_start;
	  barIncr = h_sbuck;
	  barCnt = h_nbuck;
	  Max = Min + barIncr*barCnt;
	  break;
	case 12: // Start and Stop given.
	  Min = h_start;
	  Max = h_stop;
	  barIncr = (Max-Min)/barCnt;
	  break;
	case 13: // Start, stop, and size given.
	  Min = h_start;
	  Max = h_stop;
	  barIncr = h_sbuck;
	  barCnt = (Max-Min)/barIncr + 1.0;
	  break;
	case 14: // Start, Stop, and number of buckets given.
	  Min = h_start;
	  Max = h_stop;
	  barCnt = h_nbuck;
	  barIncr = (Max-Min)/barCnt;
	  break;
	default: // probably only 15, all specified.
	  AlertStatus( "ILLEGAL: turn off at least one option." );
	  return;
	}
      // assume a single data set for now...
      
      rows = log1->GetMaxRowIndex(0) + 1;
      TR_DEBUG4( LOG_TOOL, BIT_1, 0, "Min:%f Max:%f %d steps of %f",Min,Max,(int)barCnt,barIncr );
      
      // construct Min/Max data for the histogram
      strcpy(setnames,"Histogram of ");
      for(set=1;set<=log1->GetMaxColumnIndex(); set++)
	{
	  if( log1->GetColumnEnable( set ) )
	    {
	      if(sets)strcat(setnames,", ");
	      // strcat(setnames,log1->GetString(set,0));
	      strcat(setnames,LogFrame->get_string( -1, set, 0, LogFrame->get_site_number() ));
	      sets++;
	      for(indx=0;indx<rows;indx++)
		{
		  dtmp = LogFrame->get_data(indx,set,&status); // data starts at column 1
		  if( !status )
		    average += dtmp;
		}
	    }
	}
      strcat(setnames,"\0");
      average = average/(double)(rows*sets);
      
      // start the bucketization
///fprintf ( stderr, "bucketization = %d\n", barCnt+1 );
      darr = new int[(int)barCnt+1];
      sheet_histo->set_num_buckets ( (int)barCnt+1 );

      for(indx=0;indx<barCnt;indx++)
	darr[indx] = 0; // init the array
      
      for(set=1;set<=log1->GetMaxColumnIndex(); set++)
	{
	  if( log1->GetColumnEnable( set ) )
	    {
	      for(indx=0;indx<rows;indx++)
		{
		  dtmp = LogFrame->get_data(indx,set,&status); // data starts at 1 in LogFrame?
		  if(status)continue;
///fprintf ( stderr, "dtmp[%d,%d] = %g\n", set, indx,  dtmp );
		  if( dtmp >= Min && dtmp < Max )
		    darr[ (int)( (dtmp-Min)/barIncr ) ]++;
		  else if(dtmp == Max)
		    darr[(int)(barCnt)-1]++;
		  else{
		    if( dtmp > Max ) orange_p++;
		    if( dtmp < Min ) orange_m++;
		  }
		}
	    }
	}
      
      // now find out how high the histogram scale goes
      for(indx=0;indx<barCnt;indx++) 
	{
	  if ( darr[indx] > maxInt ) 
	    maxInt = darr[indx];
	}
      
      dummy = log1->GetTitle();
      if( dummy != NULL && dummy[0]!= 0 )
	{
	  sheet_histo->StoreCellText ( 0, 1, dummy, 0, NULL ); // main_title[0] = strdup(dummy);
	}
      else // nada there, make something up...
	{
	  sprintf(tmpstr,"Histogram : %s", EV_NS(log1->GetName() ));
	  sheet_histo->StoreCellText ( 0, 1,tmpstr, 0, NULL ); // main_title[0] = strdup(tmpstr);
	}
      
      sprintf(tmpstr,"%d steps (each %s)", (int)barCnt,EV_NS(feng(barIncr,0)));
      sheet_histo->StoreCellText ( 1, 1, tmpstr, 0, NULL ); // main_title[0] = strdup(tmpstr);
      sprintf(tmpstr,"%d points. Average:%f (under:%d over:%d)",rows*sets,average,orange_m,orange_p);
      sheet_histo->StoreCellText ( 2, 1, tmpstr, 0, NULL ); // main_title[0] = strdup(tmpstr);
      for(indx=0;indx<(int)barCnt;indx++)
	{
  	  sprintf(tmpstr,"%s%c", EV_NS(feng((double)(indx*barIncr + Min),0)),'\0');
///fprintf ( stderr, "bar[%d] value = %s\n", indx, tmpstr );
	  sheet_histo->StoreCellText ( indx+HDATA_OFFSET, 0, tmpstr, 0, NULL  );

	}

      for(indx=0;indx<(int)barCnt;indx++)
	{ 
  	  sprintf(tmpstr, "%d", darr[indx] );
///fprintf ( stderr, "bar[%d] count = %s\n", indx, tmpstr );
	  sheet_histo->StoreCellText ( indx+HDATA_OFFSET, 1, tmpstr, 0, NULL );
	}

      delete[] darr;

      sheet_histo->resync_size();
      sheet_histo->RedrawAll();
    }
}

//static int fcount = 0;

void translate_logdata_to_graph()
{
  int nn = 0, ii=0;
  int set= 0, sets = 0;
  int row= 0, rows = 0;
  int indx= 0;
  int status= 0;
  double tmpd= 0.0;
  char settitle[80];
  const char *dummy = NULL;
   
  SharedMemory::lock shmLock;
  
  // test code
  //   if ( fcount < -1 )
  //     {
  //       sprintf ( settitle,"log%03d", fcount );
  //       EVO_Log *obj = new(BASE_SHMINFO) EVO_Log(settitle );
  //       if ( obj )
  // 	{
  // 	  int col=0;
  // 	  obj->SetTitle("A freekin log");
  // 	  for( col=0; col<5; col++ )
  // 	    obj->DefineColumn ( col, "header", EVS_TYPE_INT ); 
  // 	  for ( row=0; row<75; row++ )
  // 	    for( col=0; col<5; col++ )
  // 	      obj->SetValue(col, row, (int)(random()%10000 ));
  // 	}
  //       fcount++; 
  //     }
  
  EVO_Log *log1 = LogFrame->get_log();
  if ( log1 )
    {
      for ( nn=0; nn< MAX_SCIPLOT_SETS; nn++ ) // clear datasets
	{
	  sci_list_ref[nn].x_array = NULL;
	  sci_list_ref[nn].y_array = NULL;
	  if ( sci_list_ref[nn].name) 
	    free (sci_list_ref[nn].name);
	  sci_list_ref[nn].name = NULL;
	  
	  if ( sci_list_ref[nn].num >= 0 )
	    {
	      SciPlotListDelete( graph, sci_list_ref[nn].num );
	      sci_list_ref[nn].num = -1;
	    }
	}
      
      for(set=1;set<=log1->GetMaxColumnIndex(); set++) // find number of data sets were using
	if(log1->GetColumnEnable(set)) // is it enabled ?
	  sets++; // yes, count it.
      
      rows = log1->GetMaxRowIndex(0)+1;     // take the number of rows from data column 0
      
      dummy = log1->GetTitle(); // XmTextGetString(headerText);
      if( dummy != NULL )
	{
          if( dummy[0] != 0 ) main_title[0] = strdup(dummy);
          // XtFree( (char*)(dummy) ); GetTitle returns object private data!
	}
      else // nada there, make something up...
	{
          char tmpstr[512];
          sprintf(tmpstr,"Plot : %s", EV_NS(log1->GetName() ));
          main_title[0] = strdup(tmpstr);
	}
      
      XtVaSetValues( graph, // stuff scipolt titles
		     XtNplotTitle, main_title[0] ,
		     XtNyLabel, log1->ColumnTitle(0)? log1->ColumnTitle(0): "Columns" , 
		     XtNxLabel, log1->ColumnTitle2(0)?log1->ColumnTitle2(0): "Rows",
		     NULL );
      
      for ( nn=0; nn<sets; nn++)  // create storage data
	{
	  sci_list_ref[nn].x_array = new double[rows];
	  sci_list_ref[nn].y_array = new double[rows];  //SCIPLOT data collection
	  for ( ii=0; ii<rows; ii++ )
	    {
	      sci_list_ref[nn].x_array[ii] = (double)ii;
	      sci_list_ref[nn].y_array[ii] = 0.0;
	    }
	}
            
      for ( set = 1,indx=0; set<=log1->GetMaxColumnIndex(); set++)
	{
	  if( log1->GetColumnEnable(set))
	    {
	      sprintf ( settitle, "Col %d", set );
	      if ( log1->ColumnTitle(set) )  // is this column enabled ???
		sci_list_ref[indx].name = strdup ( LogFrame->get_string( (-1), set, 1, LogFrame->get_site_number() )
						   ? LogFrame->get_string( (-1), set, 1, LogFrame->get_site_number() )
						   : settitle );
	      else 
		{
		  sci_list_ref[indx].name = strdup ( settitle );
		}
	      	      
	      for ( row =0; row<rows; row ++)
		{
		  tmpd = LogFrame->get_data( row, set, &status );
		  if(status) continue;
		  sci_list_ref[indx].y_array[row] = tmpd; 
		}
	      indx++;
	    }
	}
    }
  
  int set_config = 0;
  int pt_config = 3;
  for ( nn=0; nn<sets; nn++)  // transfer storage data into sciplot
    {
      sci_list_ref[nn].num = SciPlotListCreateDouble( graph, rows,
						      sci_list_ref[nn].x_array,
						      sci_list_ref[nn].y_array,
						      sci_list_ref[nn].name ); 

      if ( set_config > 15 ) 
	{ 
	  set_config = 0; 
	  pt_config++; // rotate different markers thru
	}

      if ( pt_config > 15 ) pt_config = 0;
      SciPlotListSetStyle( graph,
			   sci_list_ref[nn].num, 
			   pconfig[set_config].pixel,  
			   dopoints ? pconfig[pt_config].point_style : XtMARKER_NONE,  
			   pconfig[set_config].pixel, 
			   XtLINE_SOLID );
      set_config++;
      pt_config++;
      
      // and clean up our temp data containers after we moved the data into the widget
      if (sci_list_ref[nn].x_array ) delete [] sci_list_ref[nn].x_array;
      sci_list_ref[nn].x_array = NULL;
      
      if (sci_list_ref[nn].y_array) delete [] sci_list_ref[nn].y_array;
      sci_list_ref[nn].y_array = NULL;
    }
  
  SciPlotUpdate( graph ); // flush every thing ?
}


