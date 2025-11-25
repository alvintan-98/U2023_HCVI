////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//       Confidential and Proprietary.  Copyright (C) 2004 by LTX                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//  LTX reserves all rights, title and interest with respect to copying,          //
//  modification or the distribution of such software programs and associated     //
//  documentation.                                                                //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
// started 9-18-93 VG
// re-implementation 11-19-04 VG

#define RED_COLOR_INDEX 2 // make the default created bin color red.

#ifndef _BIN_ARRAY_
#endif

#include <tool_globals.hxx>
void set_message_text (const char* string ); // 8-4-93 VG
void set_alert_text ( const char* string ); // 05-12-2004 VG

extern "C" int sbin_sort (const void *n1, const void *n2);  // 3-28-95 VG


bin_node::bin_node( EVO_Bin *softbin, int ) :
  nubin(softbin),
  cache_count(0),
  cache_max_count(0),
  cache_hw_bin(0),
  cache_sw_bin(EVB_NullBin),
  cache_color(0),
  cache_pf(0),
  cache_overflow(0),
  cache_comment(NULL),
  cache_name(NULL),
  is_visible(0),
  is_editable(true)
{
  int nn = 0;
  for ( nn=0; nn<ev_MaxSite+1; nn++ )
      cache_site_counts[nn] = 0;
}

EVO_Bin *bin_node::get_evobin()
{
  return ( nubin );
}


bin_node::~bin_node()
{
  nubin = NULL;
  if ( cache_comment ) { delete [] cache_comment; cache_comment = NULL; }
  if ( cache_name ) { delete [] cache_name; cache_name = NULL; }
}
 
void bin_node::update_hw_bin( EVO_BinMap *bmx ) // re-cache when binmap is changed
{
  if ( nubin ) // non-active map installed 3-30-95 VG
    {
      if (bmx)
	{
	  SharedMemory::lock shmLock;
	  cache_hw_bin = bmx->GetHWBin( *nubin ); // always get binmap
	}
      else cache_hw_bin = -1;
    }
}


// 138829 2013-03-21 MEM re-read the bin count for this bin
void bin_node::reset_bin_count()   
{
  SharedMemory::lock tryShmLock(SharedMemory::try_to_lock);
  if ( nubin && tryShmLock ) // have semiphore, can program
    {
      cache_count = nubin->GetCount();

// 151176 vsargsya 2014_01_29
	  for (  int nn=1; nn < ev_MaxSite+1; nn++) // site counts too
		  cache_site_counts[nn] = nubin->GetPerSiteCount(nn);
    }
  // else we cant do this now.
}

void bin_node::update_bin( EVO_BinMap *bmx, int lks )  // something in cache is different, re-cache everything
{
  if ( nubin )
    {
      int nn=0;
      SharedMemory::lock shmLock;
      cache_max_count = nubin->GetMaxCount();
      cache_sw_bin = nubin->GetSoftBinNumber();
      cache_color = nubin->GetXColorMapIndex();
      cache_pf= (int) nubin->GetBinType();
      cache_overflow=(int) nubin->GetOverFlow();
      set_comment ( nubin->GetComment() );
      set_name ( nubin->GetName() );
      is_editable = nubin->GetEditable();
      if ( bmx && nubin )      
	cache_hw_bin = bmx->GetHWBin( *nubin ); // always get binmap
      else if ( nubin )
	cache_hw_bin = nubin->GetHWBin();
      else cache_hw_bin = -1;
      cache_count = nubin->GetCombinedCount();
      for ( nn=1; nn<=lks; nn++) // site counts too
      {
	  if(sitez && sitez->get_site_loaded(nn))
	      cache_site_counts[nn] = nubin->GetPerSiteCombinedCount(nn);
      }  
    }
  // else we cant do this now.
}

void bin_node::change_max_count( int value )
{
  SharedMemory::lock shmLock;
  if ( nubin )
    nubin->PutMaxCount( value );
  
  cache_max_count = value;
}

void bin_node::change_hw_bin ( EVO_BinMap *bmx, int value )
{
  SharedMemory::lock shmLock;
  
  BaseSymbol *real_bm = EV_CURTP->GetActiveBinMap(); // 3-30-95 VG
  
  if ( bmx != real_bm ) // LTXun04540 incorrect display of HW bin
    {
      set_alert_text ("Can only assign hardware bin values in the active bin map." );
      set_message_text ("Make this bin map the active bin map to edit values.");
      return;
    }
  
//   static char buffer[132];
//   if ( value < 0 || value > XLAST_HARDBIN )  // 3-11-94 VG, as per tberrys request
//     {   // LTXtr06424 The controllers in Delta Series do not respond to interrupts. 6-26-97 VG
//       sprintf ( buffer, "Can not assign the value %d to the hardware bin number.", value );
//       set_alert_text ( buffer );
//       set_message_text ( "The valid range of hardware bins is 0-256." );
//       return;
//     }
  if ( bmx != real_bm ) // non-active map installed 3-30-95 VG
    {
      if ( bmx != NULL ) /// this wont work, it is now blocked above 9-1-99 VG
	{
	  if ( value < 0 ) // clear the hardbin
	    {  // as per LTXsj22749 B1 Binmap issue
	      nubin->PutHWBin ( -1 ); // clean up after the object!!
	      bmx->RemoveHWBin ( *nubin ); 
	      cache_hw_bin = -1;
	    }
	  else
	    {
	      bmx->AddHWBin( *nubin, value );
	      cache_hw_bin = value;
	    }
	}
    }
  else // active map in use, act normal. 
    {
      if ( value < 0  ) // clear the hardbin
	{  // as per LTXsj22749 B1 Binmap issue
	  nubin->PutHWBin ( -1 ); // clean up after the object!!
	  bmx->RemoveHWBin ( *nubin ); 
	  cache_hw_bin = -1;
	}
      else
	{
	  nubin->PutHWBinAll( value ); 
	  cache_hw_bin = value;
	}
    }
}

void bin_node::change_sw_bin ( int value )
{
  SharedMemory::lock shmLock;
  if ( nubin )
    nubin->PutSoftBinNumber ( value );
   cache_sw_bin = value;
}

void bin_node::change_color ( int value )
{
  SharedMemory::lock shmLock;
  if ( nubin )
    nubin->PutXColorMapIndex ( value );
  cache_color = value;
}

void bin_node::change_pf ( int value )
{
  SharedMemory::lock shmLock;
  if ( nubin )
    nubin->SetBinType ( (evb_bin_type)value );
  cache_pf = value;
}

void bin_node::change_overflow ( int value ) 
{
  SharedMemory::lock shmLock;
  if ( nubin )
    nubin->SetOverFlow ( (boolean)value );
  cache_overflow = value;
}

void bin_node::change_comment ( const char *value )
{
  SharedMemory::lock shmLock;
  if ( nubin )
    nubin->PutComment ( value );
  
  set_comment(value ); 
}

void bin_node::change_name ( const char *value )
{
  SharedMemory::lock shmLock;
  if ( nubin )
    nubin->Rename ( value );
  
  set_name( value );
}


void bin_node::set_name ( const char *value )
{
   if (cache_name) // remove old. if any
    {
      delete [] cache_name;
      cache_name = NULL;
    }
  if (value)
    {
      int len = strlen (value);
      cache_name = new char[len+1];
      strcpy( cache_name,value ); 
    }
}

void bin_node::set_comment ( const char *value )
{
  if (cache_comment) // remove old. if any
    {
      delete [] cache_comment;
      cache_comment = NULL;
    }
  if (value)
    {
      int len = strlen (value);
      cache_comment = new char[len+1];
      strcpy( cache_comment,value ); 
    }
}


int bin_node::get_bin_count(int nsite )
{
  is_visible++;
  if ( nsite == 0 ) return cache_count;
  else if ( nsite >= 1 && nsite < ev_MaxSite+1 )
    {
      return cache_site_counts[nsite];
    }
  return 0;
}

int bin_node::get_max_count()
{
  is_visible++;
  return cache_max_count;
}

int bin_node::get_hw_bin ()
{
  is_visible++;
  return cache_hw_bin;
}

int bin_node::get_sw_bin ()
{
  is_visible++;
  return cache_sw_bin;
}

int bin_node::get_color ()
{
  is_visible++;
  return cache_color;
}

int bin_node::get_pf ()
{
  is_visible++;
  return cache_pf;
}

int bin_node::get_overflow ()
{
  is_visible++;
  return cache_overflow;
}

const char *bin_node::get_comment ()
{
  is_visible++;
  return cache_comment;
}

const char *bin_node::get_name ()
{
  is_visible++;
  return cache_name;
}

void bin_node::dump()
{
  fprintf ( stderr, "bin_node %p %s \n", this, get_name()?get_name(): "NULL" );
  fprintf ( stderr, "\tsw %d, hw %d, count %d, max %d, pf %d, ov %d editable %s\n",
	    get_sw_bin(), get_hw_bin(), get_bin_count(0), get_max_count(),
	     get_pf(), get_overflow(), get_editable() ? "yes" : "no" );
}


/// assume table entry structure 
void bin_node::to_html ( FILE *fpx, float maxnumbins )  // html rendering 
{
  if (fpx)
    {
      float pc = 0.0;
      if ( maxnumbins > 0.0 )
	pc = ((float)get_bin_count(0) / maxnumbins ) * 100.0;
      fprintf ( fpx, "<tr> " ); // table row starts
      fprintf ( fpx, "<td>%d</td> ", get_sw_bin() ); // softbin number
      fprintf ( fpx, "<td>%s</td> ", get_name()?get_name(): "NULL" ); // softbin name
      fprintf ( fpx, "<td>%d</td> ", get_bin_count(0) ); // softbin count
      fprintf ( fpx, "<td>%3.2f%%</td> ", pc ); // percent
      if ( pc > 0.0 ) // draw a bar
	{
	  fprintf ( fpx, "<td>\n" );  
	  fprintf ( fpx, "<TABLE Width=\"%3.2f%%\" cellSpacing=0 cellPadding=0 border=0 Align=left><TR><TD Width=\"100%%\" bgColor=%s>|</TD></TR></TABLE>\n", pc, get_pf()?"#22FF33":"#CC0000");  
	  fprintf ( fpx, "</td>\n" );  
	}
      else
	{
	  fprintf ( fpx, "<td></td> " ); // stub it
	}
      fprintf ( fpx, "</tr>\n" );// table row ends
    }
}


hbin_node::hbin_node() : count(0), passfail(1)
{
}

hbin_node::~hbin_node()
{ 
  ; 
}

void hbin_node::clear()
{
  count=0;
  passfail=1;
}


void hbin_node::add( int ncount, int npf ) 
{
  count+=ncount;
  passfail=npf;
}


int hbin_node::get_count() 
{
  return count;
}

int hbin_node::get_passfail()
{
  return passfail;
} 

void hbin_node::dump() const
{
  fprintf ( stderr, "HWB count = %d, %s\n", count,  passfail ? "PASS" : "FAIL" ); 
} 

/// assume table entry structure 
void  hbin_node::to_html ( FILE *fpx, int hbn, float maxnumbins )  // html rendering 
{
  if (fpx)
    {
      float pc = 0.0;
      if ( maxnumbins > 0.0 )
	pc = ((float) count / maxnumbins ) * 100.0;
      fprintf ( fpx, "<tr> " ); // table row starts
      fprintf ( fpx, "<td>%d</td> ", hbn ); // hardbin number
      fprintf ( fpx, "<td>%s</td> ", passfail ? "PASS" : "FAIL" ); // type of bin
      fprintf ( fpx, "<td>%d</td> ", count ); // countbin number
      fprintf ( fpx, "<td>%3.2f%%</td> ", pc ); // percent
      if ( pc > 0.0 ) // draw a bar
	{
	  fprintf ( fpx, "<td>\n" );  
	  fprintf ( fpx, "<TABLE Width=\"%3.2f%%\" cellSpacing=0 cellPadding=0 border=0 Align=left><TR><TD Width=\"100%%\" bgColor=%s>|</TD></TR></TABLE>\n", pc, passfail ?"#22FF33":"#CC0000");  
	  fprintf ( fpx, "</td>\n" );  
	}
      else
	{
	  fprintf ( fpx, "<td></td> " ); // stub it
	}
      fprintf ( fpx, "</tr>\n" );// table row ends
    }
}




//////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////
////   
////   
////    #####    #    #    #             ##    #####   #####     ##     #   #
////    #    #   #    ##   #            #  #   #    #  #    #   #  #     # #
////    #####    #    # #  #           #    #  #    #  #    #  #    #     #
////    #    #   #    #  # #           ######  #####   #####   ######     #
////    #    #   #    #   ##           #    #  #   #   #   #   #    #     #
////    #####    #    #    #  #######  #    #  #    #  #    #  #    #     #
////   
////   
//////////////////////////////////////////////////////////////////////////////////
//////////////////////////////   BL7 Merge  //////////////////////////////////////

// int isNewBin; // the new flow way 2-6-95 VG == is always true 
// int compact; // show array as 1:1 or just programmed bins == is always true 
bin_array::bin_array() :
  pointer_base(),
  testing_lockout(BIN_TEST_STATE_IDLE),
  cached_evobm(NULL),
  cache_site_ttime(NULL),
  cache_site_ctime(NULL),
  total_count(0),   // total number of items tested, calculated on change
  total_pass(0),
  total_fail(0),
  largest_sb_count(0),  // largest sw bin count, calculated on change
  largest_hb_count(0),  // largest hw bin count
  needs_crunching(1),  // lookup TC, largest counts when needed.
  tstrname(NULL),
  prgname(NULL), // for html output
  biggest_hb(0),
  max_know_sites(1)
{
  TR_DEBUG0 ( TOOL_CLASS ,BIT_28,0, "bin_array::bin_array()" );
  int nn = 0;
  for ( nn=0; nn<ev_MaxSite+1; nn++ )
    {
      cache_site_serial[nn] = 0;
      cache_site_swbin[nn] = -1;
      cache_site_bin[nn] = NULL;
    }
  cache_site_ttime = new char_list(17,80);
  cache_site_ctime = new char_list(17,80);
  for ( nn=0; nn< XLAST_HARDBIN+1; nn++ )
    cache_hwbin[nn].clear();
}

bin_array::~bin_array()
{
   TR_DEBUG0 ( TOOL_CLASS ,BIT_28,0, "bin_array::~bin_array()" );
   cached_evobm = NULL;
   for ( int i=0; i<void_ptr_length; i++ )
   {
      bin_node *bn = ( bin_node*) get_index (i);
      if ( bn )
        delete bn; 
   }
   if (cache_site_ttime) delete cache_site_ttime; 
   if (cache_site_ctime) delete cache_site_ctime; 
   if (tstrname) delete [] tstrname;
   if (prgname) delete [] prgname;
}

void bin_array::clear_array()
{
   TR_DEBUG0 ( TOOL_CLASS ,BIT_28,0, "bin_array::clear_array()" );
   for ( int i=0; i<void_ptr_length; i++ )
   {
      bin_node *bn = ( bin_node*) get_index (i);
      if ( bn )
        delete bn; 
      clear_index ( i );
   }
   int nn = 0;
   for ( nn=0; nn<ev_MaxSite+1; nn++ )
     {
       cache_site_serial[nn] = 0;
       cache_site_swbin[nn] = -1;
       cache_site_bin[nn] = NULL;
       cache_site_ttime->set_entry ( nn, "" );
       cache_site_ctime->set_entry ( nn, "" );
     }
   zap_hwbins();
   cached_evobm = NULL;
   needs_crunching = 1;
}

void bin_array::set_tester_name ( const char *str ) 
{
  if (str)
    {
      if (tstrname) delete [] tstrname;
      int len = strlen (str );
      tstrname = new char [ len + 1 ];
      strcpy ( tstrname, str );
    }
}

void bin_array::set_program_name ( const char *str ) 
{
  if (str)
    {
      if (prgname) delete [] prgname;
      int len = strlen (str );
      prgname = new char [ len + 1 ];
      strcpy ( prgname, str );
    }
}
 
void bin_array::set_known_sites( int value ) 
{
  max_know_sites = value;
}

int bin_array::get_known_sites()
{
  return max_know_sites;
}

void bin_array::set_evobinmap ( EVO_BinMap *new_bm )
{
  cached_evobm = new_bm;
  int nn = 0;
  bin_node *bn = NULL;
  for ( nn=0; nn<void_ptr_length; nn++ )
    {
      bn = ( bin_node *)get_index (nn);
      if (bn)
	bn->update_hw_bin( cached_evobm );
    }
}

EVO_BinMap *bin_array::get_evobinmap()
{
  return cached_evobm;
}

#define MAX_BIN_OBJECTS 32000

/// this is an increadibly heavyweight method,
/// it could be done by actually managing the 
/// list instead of blast-recreate 

void bin_array::collect_evobins()  // (re)load softbins from test program object
{
   TR_DEBUG0 ( TOOL_CLASS ,BIT_28,0, "bin_array::get_softbins()" );
   EVO_BinMap *current_evobm = cached_evobm; // 98776 preserve current binmap
   clear_array();
   // if ( isNewBin ) // the new flow way 2-6-95 VG
   {
      cached_evobm = current_evobm; // 98776 restore binmap so we can edit hw bins.
      SharedMemory::lock shmLock;
      BaseSymbol *obj_list[MAX_BIN_OBJECTS];
      int num = 0, objects = 0;
      for ( num = 0; num<MAX_BIN_OBJECTS; num++ ) obj_list[num] = NULL;  // zip list 7-29-93 VG
      objects = EV_GetObjectPtrList( obj_list, MAX_BIN_OBJECTS, EV_BIN, NULL, (boolean)TRUE );
      qsort ((void *)obj_list, objects, sizeof (EVO_Bin*), sbin_sort ); // 3-28-95 VG
      for ( num = 0; num<objects; num++ ) 
	  set_row_evobin ( num, (EVO_Bin*)obj_list[num], num );
      calculate_internals(); // gen last, and # valid
      TR_DEBUG2 ( TOOL_CLASS,BIT_28,0,"bin_array::get_softbins() did %d rows vs %d in obj",
		  objects, get_last() );
   }
}

// used to unpack bins form SM
void bin_array::set_row_evobin( int row, EVO_Bin* softbin, int swb_num )  // 2-6-95 VG
{
   TR_DEBUG3 ( TOOL_CLASS ,BIT_28,0, "bin_array::set_row_nubin(%d, 0x%X, %d)", row, softbin, swb_num );
   bin_node *bn = ( bin_node *)get_index (row);
   if ( bn == NULL )
   {
      bn = new bin_node( softbin, swb_num );
      set_index ( row, (void*)bn );
      bn->update_bin(get_evobinmap(), get_known_sites() ); // new method... 11-22-04 VG
   }
}

// create a bin at a row, if all you have is the softbin number
void bin_array::create_evobin_number ( int row, int sbin_num )
{
   TR_DEBUG2 ( TOOL_CLASS ,BIT_28,0, " bin_array::create_softbin_number ( %d,%d )", row, sbin_num );
   bin_node *bn = ( bin_node *)get_index (row);
   if ( bn == NULL )
   {
     ///if ( isNewBin ) // the new flow way 2-6-95 VG
      {
	static char bname[128];
	SharedMemory::lock shmLock;
	sprintf ( bname, "Bin%04d", sbin_num ); 

  EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // MEM 146032 01-15-2013 Tell who ever is listening to stop listening
  EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 02-25-2013 So no other messages are sent
  XFlush(gcm->get_display());            // now flush that message out quickly

	EVO_Bin *binn = new(BASE_SHMINFO) EVO_Bin (bname);  // how do we scope into this new bin once created ???

  EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 02-25-2013 So no other messages are sent
  EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 01-15-2013 Tell who ever is listening to START listening
                                                      // Note that we're sort of hacking this but, we want the flow tool
                                                      // to reread the subflow when this message is recieved
   XFlush(gcm->get_display());            // now flush that message out quickly

	if ( binn )
	  {   
	    binn->PutXColorMapIndex(RED_COLOR_INDEX); //131274 point 2, make default color red
	    binn->PutSoftBinNumber ( sbin_num );
	    collect_evobins ();  // redo EVERYTHING
	  }
       }
   }
}
 
// create a bin at a row, if all you have is the bin name
void bin_array::create_evobin_name ( int row, const char* name )
{
  TR_DEBUG2 ( TOOL_CLASS ,BIT_28,0, " bin_array::create_evobin_name ( %d,%s )", row, name?name:"" );
  bin_node *bn = ( bin_node *)get_index (row);
  if ( bn == NULL )
    {
      // find highest sbin #
      int nn = 0, len = 0, sbin_num = 0;
      len = get_array_length();
      bin_node *lbn = NULL;
      for ( nn=0; nn<len; nn++ )
	{
	  lbn= ( bin_node *)get_index (nn);
	  if (lbn)
	    if ( lbn->get_sw_bin() > sbin_num )
	      sbin_num = lbn->get_sw_bin();
	}

      SharedMemory::lock shmLock;
      EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // MEM 146032 01-15-2013 Tell who ever is listening to stop listening
      EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 02-25-2013 So no other messages are sent
      XFlush(gcm->get_display());            // now flush that message out quickly

      EVO_Bin *binn = new(BASE_SHMINFO) EVO_Bin (name);  // how do we scope into this new bin once created ???

      EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 02-25-2013 So no other messages are sent
      EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 01-15-2013 Tell who ever is listening to START listening
                                                          // Note that we're sort of hacking this but, we want the flow tool
                                                          // to reread the subflow when this message is recieved
       XFlush(gcm->get_display());            // now flush that message out quickly

      if ( binn )
	{   
	  binn->PutXColorMapIndex(RED_COLOR_INDEX); //131274 point 2, make default color red
	  binn->PutSoftBinNumber ( sbin_num + 1 );
	  collect_evobins ();  // redo EVERYTHING
	}
    }
}


void bin_array::delete_evobin ( int fromrow, int torow )   // deletes real index
{
  //if ( isNewBin ) // the new flow way 2-6-95 VG
  {
    int nn = 0;
    EVO_Bin *binn = NULL;
    for ( nn=fromrow; nn<=torow; nn++ )
      {
	binn = get_row_evobin( nn );  // 2-6-95 VG
	if ( binn )
	  {
	    TR_DEBUG2 ( TOOL_CLASS ,BIT_28,0, "bin_array::delete_softbin (%d) bin = 0x%X", nn, binn );
	    SharedMemory::lock shmLock;

      EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // MEM 146032 01-15-2013 Tell who ever is listening to stop listening
      EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 02-25-2013 So no other messages are sent
      XFlush(gcm->get_display());            // now flush that message out quickly

	   // binn->Destruct();
      binn->DestroyBin();

      EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 02-25-2013 So no other messages are sent
      EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 01-15-2013 Tell who ever is listening to START listening
                                                          // Note that we're sort of hacking this but, we want the flow tool
                                                          // to reread the subflow when this message is recieved
       XFlush(gcm->get_display());            // now flush that message out quickly

	    binn = NULL; 
 	  }
      }
    collect_evobins();  // redo EVERYTHING
  }
}

void bin_array::update_site_bin ( int sitex, const EVO_Bin *binx )  // update model with this bins new stats.
{
  bin_node *bn = get_row_by_evobin ( (EVO_Bin *)binx );
  if ( bn )
    {
      bn->update_bin(get_evobinmap(), get_known_sites() ); // copy the evobin's info
      if ( sitex >= 0 && sitex < ev_MaxSite+1 ) // and cache info
	{
	  cache_site_swbin[sitex] = bn->get_sw_bin();
	  cache_site_bin[sitex] = (EVO_Bin *)binx;
	}
    }
  else // 103214 not binned unhandled
    {
      if ( sitex >= 0 && sitex < ev_MaxSite+1 ) // and cache info
	{
	  cache_site_swbin[sitex] = -1; // i.e no bin
	  cache_site_bin[sitex] = NULL;
	}
    }

  needs_crunching = 1;
}

const EVO_Bin *bin_array::get_site_bin( int sitex )
{ 
  if ( sitex >= 0 && sitex < ev_MaxSite+1 )
    return (const EVO_Bin *)cache_site_bin[sitex];
  return NULL;
}

// Use a different lookup parameter to get past users 
// having the same swbin number on different bins. 102338
bin_node *bin_array::get_result_bn ( int sitex )
{ 
  return get_row_by_evobin ( (EVO_Bin *)get_site_bin(sitex) );
}


void bin_array::update_site_serial( int sitex, int value )
{
  if ( sitex >= 0 && sitex < ev_MaxSite+1 )
    cache_site_serial[sitex] = value;
}

int bin_array::get_site_serial (int sitex) 
{
  if ( sitex >= 0 && sitex < ev_MaxSite+1 )
      return cache_site_serial[sitex];
  return 0;
}

int bin_array::render_html ( char *filename  )
{
  int nn = 0;
  bin_node *bn = NULL;
  
  if ( filename == NULL ) return -1;
  
  FILE *fpx = fopen ( filename, "w" );
  if ( fpx == NULL ) return -1;
  
  // make a html page 
  fprintf ( fpx, "<HTML><HEAD><TITLE>Results for LTX Tester %s</TITLE></HEAD><BODY>\n", tstrname?tstrname:"" );
  fprintf ( fpx, "<br><p><table><table border=2>\n" );
  time_t the_time = time(NULL);
  tm t;
  struct tm *clock= localtime_r (&the_time, &t);
  char acb[32];
  char *atm = asctime_r( clock, acb );
  fprintf ( fpx, "<tr><th>Time</th><td>%s</td></tr>\n", atm?atm:"" );
  fprintf ( fpx, "<tr><th>Tester Name</th><td>%s</td></tr>\n", tstrname?tstrname:"" );
  fprintf ( fpx, "<tr><th>Program Name</th><td>%s</td></tr>\n", prgname?prgname:"" );
  fprintf ( fpx, "<tr><th>Total Tested</th><td>%d</td></tr>\n", total_count );
  fprintf ( fpx, "<tr><th>Total Pass</th><td>%d</td></tr>\n", total_pass );
  fprintf ( fpx, "<tr><th>Total Fail</th><td>%d</td></tr>\n", total_fail );
  fprintf ( fpx, "</table><br><p>\n" );
 
  fprintf ( fpx, "<h2>Hardware Bins</h2><table><table border=2 width=\"100%%\">\n" );
  fprintf ( fpx, "<tr><th width=\"5%%\">Number</th><th width=\"25%%\">Type</th><th width=\"10%%\">Count</th><th width=\"10%%\">Percent</th><th width=300>Graph</th> </tr>\n" );
  // how many were referenced by swbins?
  for ( nn=-1; nn<biggest_hb+1; nn++ ) // 100518 
    cache_hwbin[nn+1].to_html ( fpx, nn, (float)total_count );
  fprintf ( fpx, "</table><br><p>\n" );
  fprintf ( fpx, "<h2>Software Bins</h2><table><table border=2 width=\"100%%\">\n" );
  fprintf ( fpx, "<tr><th width=\"5%%\">Number</th><th width=\"25%%\">Bin Name</th><th width=\"10%%\">Count</th><th width=\"10%%\">Percent</th><th width=300>Graph</th></tr>\n" );
  
  // how many were referenced by swbins?
  for ( nn=0; nn<void_ptr_length; nn++ ) 
    {
      bn = ( bin_node *)get_index (nn);
      if ( bn)
	bn->to_html ( fpx, (float)total_count );
    }
  fprintf ( fpx, "</table><br><p>\n</BODY></HTML>\n" );
  
  if ( fpx != stderr )
    fclose ( fpx );
  
  return 0;
}

void bin_array::DebugDump() const
{
  SharedMemory::lock shmLock;
  fprintf ( stderr, "bin_array::DebugDump(), void_ptr = %p\n", void_ptr );
  fprintf ( stderr, "void_ptr_length = %d, last_used = %d\n",
    void_ptr_length, get_last() );
  fprintf ( stderr, "number_valid = %d, grow_by = %d\n",
    get_non_null(), grow_by );
  fprintf ( stderr, "pointer array : \n" );
  for ( int i=0; i<void_ptr_length; i++ )
  {
    bin_node *bn = ( bin_node *)get_index (i);
    if ( bn)
      {
	fprintf ( stderr, "\tvoid_ptr[%3d] = ", i );
	bn->dump();
      }
    else
      {
	fprintf ( stderr, "void_ptr[%3d] = NULL\n", i );
      }
  }
  fprintf ( stderr, "\n" );
  int nn=0;
  fprintf ( stderr, "Hardbins\n" );
  for ( nn=0; nn< XLAST_HARDBIN+1; nn++ )
    {
      fprintf ( stderr, "HB[%d] = ", nn-1 );
      cache_hwbin[nn].dump();
    }

  fprintf ( stderr, "\n" );
  fprintf ( stderr, "site stuff\n" );
  for ( nn=0; nn<ev_MaxSite+1; nn++ )
    {
      fprintf ( stderr, "site[%2d] swbin %4d, serial %4d \n",nn, cache_site_swbin[nn],cache_site_serial[nn] );
    }

  fprintf ( stderr, "total tested = %d\n", total_count );
  fprintf ( stderr, "total pass = %d\n", total_pass );
  fprintf ( stderr, "total fail = %d\n", total_fail );
  fprintf ( stderr, "largest sw count = %d\n",largest_sb_count );
  fprintf ( stderr, "largest hw count = %d\n", largest_hb_count );
  fprintf ( stderr, "\n" );
}

// 138829 2013-03-21 MEM re-read the bin counts for all of the bins
void bin_array::reset_bin_counts()
{
  int nn = 0;
  bin_node *bn = NULL;
  for( nn=0; nn<void_ptr_length; nn++ )
  {
    bn = ( bin_node *)get_index (nn);
    if(bn)
    {
      bn->reset_bin_count();
    }
  }
}

EVO_Bin *bin_array::get_row_evobin( int row )  // 2-6-95 VG
{
   bin_node *bn = ( bin_node *)get_index (row);
   if ( bn )
      return ( bn->get_evobin() );
   else return NULL;
}

bin_node *bin_array::get_row_by_evobin ( EVO_Bin *evobin ) // by bin pointer
{
  if ( evobin == NULL ) return NULL;
  
  int nn = 0;
  bin_node *bn = NULL;
  for ( nn=0; nn<void_ptr_length; nn++ )
    {
      bn = ( bin_node *)get_index (nn);
      if (bn)
	if ( bn->get_evobin() == evobin )
	  return bn;
    } 
  return NULL;
} 


int bin_array::get_row_for_swbin ( int swbin ) 
{
  int nn = 0;
  bin_node *bn = NULL;
  for ( nn=0; nn<void_ptr_length; nn++ )
    {
      bn = ( bin_node *)get_index (nn);
      if (bn)
	if ( bn->get_sw_bin() == swbin )
	  return nn;
    } 
  return -1;
} 

bin_node *bin_array::get_row_by_row ( int row ) // by row 
{
  return ( bin_node *)get_index (row);
}
  
/// api to update bins in real time - focused semaphored usage
/// in response to test result client messages, get in, get out
/// as fast as possibe
void bin_array::in_test( int value ) // we are testing 
{ // it will be either BIN_TEST_STATE_BRK or BIN_TEST_STATE_TEST
  testing_lockout = value; 
}  

void bin_array::done_test() // we have completed testing, need to collect results
{
  in_test( BIN_TEST_STATE_IDLE );
  needs_crunching = 1;
} 

int bin_array::get_test_state() { return testing_lockout; } // what is the state now ?

int bin_array::get_largest_sw_count()   // what is the largest count in the bins
{
  if ( needs_crunching > 0 )
    crunch_numbers(); // walk thru arrays and count up stuff
  return largest_sb_count;
}

int bin_array::get_largest_hw_count()  // what is the largest count in the bins
{
  if ( needs_crunching > 0 )
     crunch_numbers(); // walk thru arrays and count up stuff
  return largest_hb_count;
}

int bin_array::get_total_count()   
{
  if ( needs_crunching > 0 )
     crunch_numbers(); // walk thru arrays and count up stuff
  return total_count;
}  
  
void bin_array::crunch_numbers() // what is the largest count in the bins
{
  if ( needs_crunching == 0 ) return;

  int nn = 0, len = 0, big_count = 0, hwb = 0;
  len = get_array_length();
  bin_node *lbn = NULL;
  
  total_count=0;  // total number of items tested,  calculated on change
  total_pass=0;  // total number of items tested,  calculated on change
  total_fail=0;  // total number of items tested,  calculated on change
  largest_sb_count=0; // largest sw bin count, calculated on change
  biggest_hb=0;
  zap_hwbins(); // resets all counts and flags
 
  for ( nn=0; nn<len; nn++ )
    {
      lbn= ( bin_node *)get_index (nn);
      if (lbn)
	{
	  big_count = lbn->get_bin_count(0);   // get softbin count for all sites
	  hwb = lbn->get_hw_bin();             // get the hwbin number
	  if ( big_count > largest_sb_count )  // seek largest sb count
	    largest_sb_count = big_count;      // found, assign
	  total_count += big_count;            // update total  
	  if (lbn->get_pf()) total_pass += big_count; //update pass
	  else total_fail += big_count;        // or update fail
	  add_hwbin_count ( hwb, big_count, lbn->get_pf() ); // rectify hwbin count
	  if ( hwb > biggest_hb ) biggest_hb = hwb; // seek largest bin count
	}
    }

  largest_hb_count=0; // largest hw bin count
  for ( nn=-1; nn<XLAST_HARDBIN+1; nn++ ) // fix hb counts too.
    {
      big_count = get_hwbin_count (nn);
      if ( big_count > largest_hb_count )
	  largest_hb_count = big_count;
    }
 
  needs_crunching = 0;
}

void bin_array::update_site_testtime ( int sitex, const char *str )
{
  if ( sitex >= 0 && sitex < ev_MaxSite+1 )
     cache_site_ttime->set_entry (sitex, str);
}

void bin_array::update_site_cummtime ( int sitex, const char *str )
{
  if ( sitex >= 0 && sitex < ev_MaxSite+1 )
     cache_site_ctime->set_entry (sitex, str);
}

const char* bin_array::get_site_testtime ( int sitex )
{
  if ( sitex >= 0 && sitex < ev_MaxSite+1 )
    return cache_site_ttime->get_entry (sitex);
  return NULL;
}

const char* bin_array::get_site_cummtime ( int sitex )
{
  if ( sitex >= 0 && sitex < ev_MaxSite+1 )
    return cache_site_ctime->get_entry (sitex);
  return NULL;
}

  /// api to view hardware bin information
int bin_array::get_hwbin_count ( int hwb )  // gets the count for this hwbin
{
  if ( hwb >= -1 && hwb < XLAST_HARDBIN )
    return cache_hwbin[hwb+1].get_count();
  return 0;  
}

int bin_array::get_hwbin_pf ( int hwb ) // gets the pass/fail flag for this hwbin
{
  if ( hwb >= -1 && hwb < XLAST_HARDBIN )
    return cache_hwbin[hwb+1].get_passfail();
  return 0;
}

void bin_array::zap_hwbins() // resets all counts and flags
{
  int nn = 0;
  for ( nn=0; nn< XLAST_HARDBIN+1; nn++ )
    cache_hwbin[nn].clear();
}

void bin_array::add_hwbin_count ( int hwb, int count, int pf )// add the count (and pf) to a hwbin
{
  if ( hwb >= -1 && hwb < XLAST_HARDBIN+1 )
     cache_hwbin[hwb+1].add ( count, pf );
}
