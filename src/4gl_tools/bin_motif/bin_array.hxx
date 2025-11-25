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
// started 9-27-93 VG
// merge from Bl7 2-14-94 VG
// re-implementation 11-19-04 VG

#ifndef _BIN_ARRAY_
#define _BIN_ARRAY_

#define XLAST_HARDBIN 256 // LTXsj20426 4-9-98 VG

#define BIN_TEST_STATE_IDLE 0  //102059 cant change sites at breakpoint
#define BIN_TEST_STATE_BRK  1
#define BIN_TEST_STATE_TEST 2


#include <TestProg.hxx>

#ifndef _POINTER_BASE_
#endif

class bin_node
{
private :

  // the enVision objects that power the model
  EVO_Bin *nubin; 
  
  // cache values to operate w/o semaphore
  int cache_site_counts[ev_MaxSite+1];
  int cache_count;
  int cache_max_count;
  int cache_hw_bin;
  int cache_sw_bin;
  int cache_color;
  int cache_pf;
  int cache_overflow;
  char *cache_comment;
  char *cache_name;
  int is_visible;
  bool is_editable; 
  
public :
  bin_node( EVO_Bin *softbin, int sw_bin_number );  // 2-6-95 VG
  ~bin_node();
  EVO_Bin *get_evobin();
  
  void set_comment( const char* );
  void set_name( const char* );

  void change_max_count( int );
  void change_hw_bin ( EVO_BinMap *, int );
  void change_sw_bin ( int );
  void change_color ( int );
  void change_pf ( int );
  void change_overflow ( int );
  void change_comment ( const char * );
  void change_name ( const char * );
  
  void reset_bin_count(); // 138829 2013-03-21 MEM re-reads the bin count
  void update_bin(EVO_BinMap *, int ); // something in cache is different, re-cache.
  void update_hw_bin(EVO_BinMap *); // re-cache when binmap is changed

  
  int get_bin_count( int nsite );
  int get_max_count();
  int get_hw_bin ();
  int get_sw_bin ();
  int get_color ();
  int get_pf ();
  int get_overflow ();
  const char *get_comment ();
  const char *get_name ();
  bool get_editable() { return is_editable; }
  
  void dump();
  void to_html ( FILE *, float ); // html rendering
};


// row class for hardware bin cache
class hbin_node
{
private:
  int count;
  int passfail;
public:
  hbin_node();
  ~hbin_node();
  void clear();
  void add ( int, int );
  int get_count();
  int get_passfail();
  void dump()  const;
  void to_html ( FILE *, int, float ); // html rendering
};

// class which embodies the bin database
// 98794,100686 note ev_MaxSite == the number of sites
class bin_array : public pointer_base
{
protected :
  
  int testing_lockout;  // lock editing abilities when testing.
  int cache_site_serial[ev_MaxSite+1]; // result serial numbers
  int cache_site_swbin[ev_MaxSite+1]; // result software bin numbers
  char_list *cache_site_ttime; // current site execution times
  char_list *cache_site_ctime; // cummulative site execution times
  EVO_Bin *cache_site_bin[ev_MaxSite+1]; // pointers to result bins from last execution
  EVO_BinMap *cached_evobm; // pointer to current binmap
  hbin_node cache_hwbin[XLAST_HARDBIN +1]; // handle -1 hwbin ??
  int total_count;  // total number of items tested,  calculated on change
  int total_pass;   // total number of passing items tested 
  int total_fail;   // total number of failing items tested 
  int largest_sb_count; // largest sw bin count, calculated on change
  int largest_hb_count; // largest hw bin count
  int needs_crunching; // lookup TC, largest counts when needed.
  int biggest_hb; // largest hardware bin used
  char *tstrname, *prgname; // for html output
  int max_know_sites;  // how many sites are in the adapterboard.

public :
  
  bin_array();
  ~bin_array();
 
  void clear_array();    
  void DebugDump() const;
  void reset_bin_counts(); // 138829 2013-03-21 MEM re-read all of the bin counts

  /// api to program bins - not for realtime operation - very semaphored
  /// some should probably move into the bin_sheet class
  void collect_evobins();  // (re)load bins from symbol table to fill our model
  void set_row_evobin( int row, EVO_Bin* softbin, int swb_num ); // used by collect_evobins
  EVO_Bin *get_row_evobin( int row );  // 2-6-95 VG
  void create_evobin_number ( int row, int sbin_num );
  void create_evobin_name ( int row, const char* name );
  void delete_evobin ( int fromrow, int torow );
  void set_evobinmap ( EVO_BinMap * );

  /// api to update bins in real time - focused semaphored usage
  /// in response to test result client messages, get in, get out
  /// as fast as possibe
  void in_test ( int );    // we are testing
  void done_test ();  // we have completed testing, need to collect results
  int get_test_state(); // what is the state now ?

  void update_site_bin ( int, const EVO_Bin * ); // update model with this bins new stats.
  void update_site_serial ( int, int ); // update model with this bins new stats.
  void update_site_testtime ( int, const char * ); // update model with this bins new stats.
  void update_site_cummtime ( int, const char * ); // update model with this bins new stats.
  
  /// api to view cached bin information - no semaphore needed 
  /// may be done while system is executing even.
  bin_node *get_row_by_evobin ( EVO_Bin * );
  bin_node *get_row_by_row ( int row );  
  int get_row_for_swbin ( int swbin ); 

  /// api to view hardware bin information
  int get_hwbin_count ( int ); // gets the count for this hwbin
  int get_hwbin_pf ( int ); // gets the pass/fail flag for this hwbin
  void zap_hwbins(); // resets all counts and flags
  void add_hwbin_count ( int, int, int ); // add the count (and pf) to a hwbin

  void crunch_numbers(); // walk thru arrays and count up stuff
  int get_largest_sw_count();  // what is the largest count in the bins
  int get_largest_hw_count();  // what is the largest count in the bins
  int get_total_count();  
  const EVO_Bin *get_site_bin( int );
  int get_site_serial (int);
  EVO_BinMap *get_evobinmap ();
  const char* get_site_testtime ( int );
  const char* get_site_cummtime ( int );

  int render_html ( char *filename );
  void set_tester_name ( const char *);
  void set_program_name ( const char *);
  void set_known_sites( int );
  int get_known_sites();

  bin_node *get_result_bn( int ); // 102338 bins are wrong

};


#endif

