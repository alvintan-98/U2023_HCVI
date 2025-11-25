////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//       Confidential and Proprietary.  Copyright (C) 2003 by LTX                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//  LTX reserves all rights, title and interest with respect to copying,          //
//  modification or the distribution of such software programs and associated     //
//  documentation. Yes, that means you.                                           //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
// pattern debug model - encapsulates the data sources fom enVision, other
//   places.
// 5/14/03 VG

#ifndef PD_MODEL_HXX
#define PD_MODEL_HXX

#include <stdio.h>
#include <stdlib.h>

#ifndef _XtIntrinsic_h
#include <X11/Intrinsic.h>
#endif

#ifndef TESTPROG_TRIL_HXX
#endif

#ifndef PATTERNDEBUG_HXX
#include <PatternDebug.hxx>
#endif

#ifndef WFCAPTURE_HXX
#endif

#ifndef _graphic_prims_hxx_
#include <graphic_prims.hxx>
#endif

#ifndef _char_list_xt_hxx_
#include <char_list_xt.hxx>
#endif

// #define COLTY_NONE    0x000
// #define COLTY_INDEX   0x001
// #define COLTY_TIME    0x002
// #define COLTY_LABEL   0x004
// #define COLTY_VECTOR  0x008
// #define COLTY_WFT     0x010
// #define COLTY_UCODE   0x020
// #define COLTY_COUNT   0x040
// #define COLTY_COMMENT 0x080
// #define COLTY_EVONO   0x100
// #define COLTY_PATNAME 0x200


#define MAX_FCOL      128
#define MAX_SCOL      22
#define MAX_SHEET     10
#define MAX_SEL       10
#define MAX_FAIL      1000

#define UL_NONE       0x0
#define UL_REOBJECT   0x01
#define UL_LAYOUT     0x02
#define UL_DRAW       0x03
#define UL_ALL        0xff

unsigned short pdcrcAdd( unsigned short crc, char newChar );
class pd_model;

class p_head
{
protected:
  char ptype;     // what it is at this position... 's'pace, 'p'in, 'b'us, ' '
  int  pindex;    // native index in EVD_SetupPinDef
  int  id_num;    // pgid if its a 'p', or bus number if its a 'b'
  int  seg;       // what segment it lives in
  char pfail;     // is it failing??? 0x00..0xff
  int  bus_npins; // how many bus pins there are
  int  bus_wide;  // how many chars wide is the bus.
  int  bus_char;  // which character number it is in the bus.
  EVD_SetupPinrec_t* bus_pins; // need these to feed to GetBusCharData()
  EVD_WaveformMergeType mt;    // merge type from setupdef - should we make a method that will lookup from pindex?

public:
  p_head( char c1 = ' ', char f1 = 0, int p1 = -1, int p2 = -1, int p3 = 0 );
  p_head& operator=(const p_head& ph);//AA.
  virtual ~p_head();
  void set_type( char );  // set type of column
  void set_fail ( char ); // is it failing?
  void set_index ( int ); // set index in pindef
  void set_id ( int );    // set pgid or bus number
  void set_seg ( int);    // set the segment
  void set_num_bus_pins ( int ); // if a bus, how many pins
  void set_bus_pin ( int, const EVD_SetupPinrec_t ); // cache the pinrecs, encode bus character
  void set_merge ( EVD_WaveformMergeType value );
  char get_type();
  char get_fail();
  int get_index();   // gets pin(col) index in the pindef
  int get_busid();   // gets the bus id
  int get_pgid();    // same as get_id
  int get_seg();
  int get_bus_npins(); // how many pins are in the bus
  int get_bus_wide(); // how many characters wide hex values will be
  const EVD_SetupPinrec_t* get_bus_pins();
  int get_bus_pgid ( int );  // get the pgids in the bus
  EVD_WaveformMergeType get_merge();
  void DebugDump();
};

class unfolded_pindef
{
protected :
  p_head *s_pin; // array of pin heads.
  int     len;
  void    iset( int num, char c1 = ' ', char f1 = 0, int p1 = -1, int p2 = -1,
		int p3 = 0, EVD_WaveformMergeType p4 = EVD_MergeAll );
public:
  unfolded_pindef();
  virtual ~unfolded_pindef();
  void alloc_num ( int );   // were only going to make as many as we need, so guess right.
  int get_num();            // return number alloced.
  void unfold ( EVD_SetupPinDef *, int );   // unpack the setupdef
  char get_type(int);       // returns what type of column
  int get_fail(int);        // is it failing
  int get_pgid(int);        // pgid for pin or bus pin
  int get_busid(int);       // if a bus, return id
  p_head *get_phead(int);   // get an pin head element
  p_head *get_bushead(int); // get a bus head element ?
  const EVD_SetupPinrec_t* get_bus_pins( int );
  int get_bus_npins(int);   // number of pins in the bus
  int get_index_for_pgid ( int ); // with a pgid, find the index in the ufpd it lives at.
  int end(); // largest used + 1;
  void DebugDump();
};

class frame_marker // time_event_marker, the short version.
{
private:
  int64 m_time; // time of the marked event
  char *name;   // name/reason for the marked time
public:
  frame_marker();
  ~frame_marker();
  frame_marker( const frame_marker & );
  frame_marker &operator = (const frame_marker &);
  void set_marker_time( int64 );
  int64 get_marker_time();
};


#define SEL_NONE       0
//define SEL_RC_HEAD   1
#define SEL_RC_DATA    2
//define SEL_PIN_HEAD  3
#define SEL_PIN_DATA   4
//define SEL_PIN_RANGE 5
#define SEL_EVENT_DATA  6   // MSC
#define SEL_DSP_REFS_DATA 7 // MSDI

// a region of interest, used for selection and fails.
class xselect
{
protected:
  int itype_of_select; // see above
  int icol_num;        // the filtered setupdef column number
  int icol_type;       // type the column
  int iseg;            // seg the column
  int istart_count;    // this is by count
  int istop_count;     // optional end count, for range operations
  int istart_char;     // this is typically the ufpd column
  int istart_sub;      // a sub selection for the column...
  int istart_pid;      // pgid or bus id
  int istop_char;      // optional ending point, dont really know what this means.
 public:
  xselect ();
  virtual ~xselect ();
  xselect ( const xselect & );
  xselect &operator = (const  xselect&);
  void set_start_count( int );
  void set_start_char( int );
  void set_start_pid( int );
  void do_select( int num, int seg, int colty, int r1, int r2, int c1, int c2  );
  int start_count();
  int start_char();
  int start_pid();
  int segment();
  int coltype();
  int colnumber();
  int selecttype();
  void Zap();
  void DebugDump();

  // alt interface for new fails which are keyd by column/count/position/(pgid)/(seg)
  void set_fail_ccpp ( int, int, int, int, int );
  int get_fail_count();
  void set_fail_event ( int, int, int, int, int ); // MSC
  void set_fail_dsp( int, int, int, int, int ); // MSDI
};

// expandable array of selections
// used for selects and fails
class select_array : public pointer_base
{
protected :
  int last_add;
  void dealloc_node ( int at_index );

public :
  select_array();
  virtual ~select_array();
  select_array ( const select_array & );
  select_array  &operator = (const select_array &);
  virtual void Zap();
  int num_selects();
  xselect* get_xselect( int );

  // alt interface for new fails which are keyd by column/count/position/(pgid)
};

// per view local data caches
class local_view_data
{
protected :
  PointerKeeper <time_farm>seg_cycount; // arrays of segment times, per instance
  PointerKeeper <frame_marker> fmarks;  // frame times per cache, per instance

  PointerKeeper<time_farm> pin_cycount; // arrays of pin times, per instance//AA.

public:
  local_view_data();
  virtual ~local_view_data();

  time_farm *get_timefarm ( int segmentnum );
  frame_marker *get_frame_marker ( int segmentnum );
  time_farm *add_timefarm ();
  void calc_frames( int enginenum, pd_model *pmod );
  void add_frame_time ( int64 );
  int num_frames();
  int num_frames_in_range ( int64, int64 );
  int is_time_a_frame ( int64 );
  void zap_frames();
  void tag_time_farm_frames();
  void tag_time_farm_selects();
  void zap_timefarms();
  void DebugDump();
};



// focal point for all data sources
class pd_model
{
  EVD_SetupDef *us;      // the user setup object, one instance
  EVO_PatternDebug *pdd; // the pattern debug object
  select_array *selects; // array of selected things, one instance
  select_array *fails;   // array of failing things, one instance
  select_array *relevent_fails; // array of failing things in an instance...
  // moved to time farm.  int64 maximum_time;    // max time for all segments, for all instances
  int64 smallest_period; // smallest period present used for autoscale for all instances
  int64 smallest_period_r; //AA. smallest period present used for autoscale for all instances
  int64 GetMaxPinRatioForSeg (int SegId);//AA.

  EVD_PatDebugDataSet *datafarm[MAX_SHEET]; // array of data, 1:1 match for a view 5-6-03 VG
  local_view_data *localfarm[MAX_SHEET]; // array of local data, 1:1 match for a view 1-14-04 VG
  char_list *pnam;       // cache of pinnames, un-semaphored
  char *pgid_fail_map;   // fast lookup if a pgid failed
  EVD_SetupColTypes default_setup_map[MAX_SCOL]; // the default template of columns
  unfolded_pindef *pindef_map[MAX_FCOL];         // unfolded EVD_SetupPinDef for columns
  xselect edit_point;    // get alias editing going
  unsigned short seg_signature, pin_signature, setupdef_sig;   // look for changes at breakpoints
  char_list *trigref_names;   // unsemaphored lookup of triggerRef names MSC
  char_list *dspref_names;   // unsemaphored lookup of dsp names MSDI
  int seg_lookup_status;    // any errors from the segment look up

  int nSelSeg;//only one header info will be showed, willbeshowed nSelSeg segment's info//AA.
  p_head* m_phead;//AA. //selected pin info
  p_head m_head;//AA. //selected pin info//just for test

public:
  pd_model();
  ~pd_model();

  // initiate context at breakpoint
  void pseudo_load( int enginenum = MAX_SHEET ); //clear old, be at a breakpoint, get the active thread
  void pseudo_execute ( int enginenum, int64, int64, int64 ); // collect view in current context
  int64 pseudo_seek ( int enginenum, int64 start, int64 end, int creq, int segid ); // question the patdebug about counts 121194
  int64 get_min_period();     // smallest period in captured data
  // moved to time farm.  int64 get_max_time();       // max time of captured data
  int64 get_min_period_r();     // AA.


  void set_user_setup( EVD_SetupDef *); // THE setup in use (shared)
  EVD_SetupDef *get_user_setup();
  const EVD_SetupDef& const_user_setup(); // to make the config call happy.

  void set_patterndebug ( EVO_PatternDebug *); // the top level object
  EVO_PatternDebug* get_patterndebug();

  void create_pattern_engine ( int enginenum = 0 ); // creates pat engine, local data cache
  void remove_pattern_engine ( int enginenum = 0 );
  EVD_PatDebugDataSet *get_pattern_engine(int enginenum = 0 );
  local_view_data *get_local_engine(int enginenum = 0 );

  int num_segs();  // number of segments in the current context
  int seg_valid( int );
  int num_data( int enginenum, int seg ); // ie number of cycles in the segment, 89294 = engine num
  int get_index( int enginenum, int, int );
  int8 get_editable( int enginenum, int, int ); //89294 7-26-04
  int64 get_time( int enginenum, int,int );
  int64 get_period( int enginenum, int,int );

  // SPR 154965
  std::string findPinRefName(EVD_PatDebugDataSet* patDebugDataSet, int seg);
  std::string findPinRefName(int enginenum, int seg);
  
  // SPR 160572
  std::vector<std::string> findPinRefNameArr(EVD_PatDebugDataSet* patDebugDataSet, int seg);
  std::vector<std::string> findPinRefNameArr(int enginenum, int seg);

  const char *get_dsp( int enginenum, int seg, int ndx ); //117266 2007-11-14 MEM
  const char *get_ctime( int enginenum, int, int ); //89294
  const char *get_tindex( int enginenum, int,int );
  const char *get_tperiod( int enginenum, int,int );
  const char *get_label( int enginenum,  int,int );
  const char *get_wft( int enginenum, int,int );
  const char *get_ucode( int enginenum, int,int );
  const char *get_event( int enginenum, int,int ); // MSC TriggerRefs
  const char *get_tcount( int enginenum, int,int );
  const char *get_comment( int enginenum, int, int );
  const char *get_evonum( int enginenum, int, int );
  const char *get_patname( int enginenum, int, int );
  int get_uc_bcolor( int enginenum, int col, int ndx, int pin_col); // lookup thru ufpd 117844
  const char *get_uc_vector( int enginenum, int col, int ndx, int pin_col); // lookup thru ufpd
  const char *get_uc_event( int enginenum, int iseg, int ndx, int triggernum );
  const char *get_uc_dsp( int enginenum, int iseg, int ndx, int dspnum );
  const char *get_col_string ( int enginenum, EVD_SetupColTypes col, int seg, int ndx );
  char *get_bus ( int enginenum, int seg, int ndx, const EVD_SetupPinrec_t* pinrec, int npins );
  int get_segcount ( int enginenum, int seg, int64 timex );
  int64 get_segtime ( int enginenum, int seg, int count );
  EVD_PinInfo *get_pininfo (int enginenum, int seg, int pgid );
  EVD_SegInfo *get_seginfo (int enginenum, int seg  );

  void shd_scroll ( int col, int charactr );  // scroll userdef super header chars.
  int get_shd_scroll ( int col );
  void change_gwidth ( int col, int value );  // full i/o on graphics width.
  int get_gwidth ( int col );
  void change_gheight ( int value );  // full i/o on graphics height
  int get_gheight ();

  void user_change_select ( int ox, int oy ); // change select origin 5-6-03
  void user_select ( int seg, int colty, int r1, int r2, int c1, int c2 );
  void user_fail ( int seg, int colty, int r1, int r2, int c1, int c2 );
  void clear_fails();


  time_farm* get_seg_timefarm ( int enginenum = 0, int segmentnum = 0 ); // for view (non)sharing
  frame_marker *get_frame_marker (int enginenum = 0, int segmentnum = 0 );

  char *pinname ( int pgid_num ); // returns pin name without having to be semaphored
  int pinname_pgid ( char *name );  // returns pingid from name without having to be sem
  int select_pgid ( int pgid_num, int64 cycle ); // tag a pin, returns -1 on success
  void decompose_fails();

  void clear_pgid_fails(); // faster lookup of pgid fails
  void change_setup_map ( char_list_xt *); // change composition of default cols in setup
  EVD_SetupDef *generate_template_setup();

  unfolded_pindef *get_fpindef ( int col ); // what the unfolded EVD_SetupPinDef looks like
  void post_filter( EVD_SetupDef* ); // recreate fast pin luts, arg 7-15-03 VG

  xselect* get_edit_point();  // get alias editing going
  void reset_edit_point();

  void delete_user_setup(); // remove current user_setup cleanly. 7-15-03 VG

  unsigned short get_current_pin_signature();
  unsigned short get_current_seg_signature();
  int is_signature_same();   // did things change
  void force_setup_change(Boolean isSignatureSame); // signature for seg or pin changed
                                                    // 118096 02-15-2008 AE - added isSignatureSame arg

  int find_segment_pgids ( int segment, int *&pins ); // for fail processing 11-12-04 VG
  void DebugDump();

  void set_triggerref_name ( int, const char* );
  const char *get_triggerref_name ( int );
  void clear_triggerref_names ();
  int num_triggerref_names ();



  void set_dspref_name ( int, const char* );
  const char *get_dspref_name ( int );
  void clear_dspref_names ();
  int num_dspref_names ();


  //Debug for 121194
  int debugdump_tcount ( int enginenum, int segid );
  const char *get_vtime( int enginenum, int, int );

  int get_lookup_status() { return seg_lookup_status; }
  void clear_lookup_status() { seg_lookup_status = 0; }

  int getShowedSeg() {return nSelSeg;}//AA.
  void setShowedSeg(int nSeg) { nSelSeg = nSeg;}//AA.

    bool SetPinsRatio(EVD_PatDebugDataSet* patDebugDataSet, EVO_PatSetup*  evoPatSetup);

    ////////////////////////////////
    //
    p_head* find_segment_phead ( int segment, int pI); // AA.
    void set_selected_pin(p_head *ph1);//AA.

    p_head& get_selected_pin_1(){return m_head;}//AA.

    const char *get_tperiod_ratio( int enginenum, int seg, int ndx, int ratio ); //AA.
    const char *get_ctime_pin( int enginenum, int seg, int pinN, int ndx_p ); //AA.
    const char *get_tcount_pin( int enginenum, int seg, int pinN, int ndx_p ); //AA.

};


#endif




