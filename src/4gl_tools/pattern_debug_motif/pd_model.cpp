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
#include <cinttypes> //32_to_64_porting
#define PCHAR_CONVERT 10 // this SHOULD follow PCHAR_WIDTH, fyi.
#define DEF_HEADER    99

#ifndef PD_MODEL_HXX
#endif

#include <sys/types.h>
#include <time.h>
#include <tool_globals.hxx>
#include "4gl_tools/pattern_debug_motif/pd_view.hxx"

#ifndef WFTDATA_HXX
#endif

using namespace std;

const int MaxNumPins = 4800;

// for generating signatures
unsigned short vcrcAdd( unsigned short crc, char newChar )
{
  int ii = 0;
  unsigned int sum = (crc << 8) + newChar;
  for( ii = 0; ii < 8; ii++)
    {
      sum = sum << 1;
      if (sum & 0x01000000)
	sum = sum ^ 0x01102100;
    }
  return (sum & 0x00ffff00) >> 8;
}


const char* icolnames ( EVD_SetupColTypes colty )
{
   return EVD_SetupColTypesToName (colty);
}

// class p_head::
// {
// protected:
//   int pindex; // native index in EVD_SetupPinDef
//   int id_num; // pgid or bus number
//   int seg;    // what segment it lives in
//   char ptype; // what it is at this position... 's'pace, 'p'in, 'b'us, ' '
//   char pfail; // is it failing??? 0x00..0xff
// public:

//                 type,    fail,  index,   pgid,    seg
p_head::p_head( char c1, char f1, int p1, int p2, int p3 ) :
  pindex(p1),
  id_num(p2),
  ptype (c1),
  pfail(f1),
  seg(p3),
  bus_wide(0),
  bus_npins(0),
  bus_pins(NULL),
  bus_char(0),
  mt(EVD_MergeAll)
{
}

p_head::~p_head()
{
  if (bus_pins)
    {
      delete bus_pins;
      bus_pins = NULL;
    }
}

p_head& p_head::operator=(const p_head& ph)//AA.
{
  if (this !=&ph)
  {
    ptype = ph.ptype;
    pindex = ph.pindex;
    id_num = ph.id_num;
    seg = ph.seg;
    pfail = ph.pfail;
    bus_npins = ph.bus_npins;
    bus_wide = ph.bus_wide;
    bus_char = ph.bus_char;
    mt = ph.mt;

    if(bus_pins != NULL)
    {
      delete bus_pins;
      bus_pins = NULL;
    }
    if(ph.bus_pins)
    {
      set_num_bus_pins ( bus_npins );

      for ( int nn = 0; nn < bus_npins; ++nn)
        set_bus_pin ( nn, ph.bus_pins[nn] ); // cache bus pins so we can get the hex pat data
    }
  }
  return *this;
}



void p_head::set_type( char value )
{
  ptype = value;
}

void p_head::set_fail ( char value )
{
  pfail = value;
}

void p_head::set_index ( int value )
{
  pindex = value;
}

void p_head::set_id ( int value )
{
   id_num = value;
}

void p_head::set_seg ( int value )
{
   seg = value;
}

void p_head::set_merge ( EVD_WaveformMergeType value )
{
  mt = value;
}

char p_head::get_type()
{
  return ptype;
}

char p_head::get_fail()
{
  return pfail;
}

int p_head::get_index()
{
  return pindex;
}

int p_head::get_busid()
{
  return id_num;
}

int p_head::get_pgid()  // same as get_id
{
  return id_num;
}

int p_head::get_seg()
{
  return seg;
}

EVD_WaveformMergeType p_head::get_merge()
{
  return mt;
}

void p_head::set_num_bus_pins ( int num )  // if a bus, how many pins
{
  if (bus_pins)
    {
      delete bus_pins;
      bus_pins = NULL;
      bus_npins = 0;
      bus_wide = 0;
    }
  if ( num > 0 )
    {
      bus_pins = new EVD_SetupPinrec_t[num];
      bus_npins = num;
      bus_wide = bus_npins / 4;
      if ( (bus_wide*4) != bus_npins )
	bus_wide++;
    }
}

void p_head::set_bus_pin ( int num, const EVD_SetupPinrec_t prt )  // cache the pinrecs
{
  // the array is set up, fill it, feel the joy.
  if ( bus_pins && num < bus_npins && num >= 0 )
    {
      bus_pins[num].Pgid = prt.Pgid;
      bus_pins[num].Attribute = prt.Attribute;
      bus_pins[num].BusBit= prt.BusBit;
      bus_pins[num].BusWord= prt.BusWord;
      bus_pins[num].BusNum= prt.BusNum;
      bus_pins[num].PreceedingSpace= prt.PreceedingSpace;
      bus_pins[num].Spare2= prt.Spare2;
      bus_pins[num].ScopeLevel= prt.ScopeLevel;
      bus_pins[num].Merge= prt.Merge;
      bus_pins[num].Scope= prt.Scope;
      bus_pins[num].Spare4= prt.Spare4;

      bus_char = num / 4;
    }
}

int p_head::get_bus_npins()
{
  return bus_npins;
}

int p_head::get_bus_wide()
{
  return bus_wide;
}

const EVD_SetupPinrec_t* p_head::get_bus_pins()
{
  return (const EVD_SetupPinrec_t*) bus_pins;
}

int p_head::get_bus_pgid ( int num )
{
  if ( num >=0 && num < bus_npins )
    return bus_pins[num].Pgid;
  else return -1;
}

void p_head::DebugDump()
{
  fprintf ( stderr, "p_head::DebugDump() = 0x%tX, ", (uintptr_t)this );//32_to_64 porting
  fprintf ( stderr, "ty `%c`, ", ptype );
  fprintf ( stderr, "f %d, ", (int)pfail );
  fprintf ( stderr, "index %d, ", pindex );
  if (ptype == 'b')
    fprintf ( stderr, "busid %d, ", id_num );
  else
    fprintf ( stderr, "pgid  %d, ", id_num );
  fprintf ( stderr, "seg %d, ", seg );
  fprintf ( stderr, "merge %d, ", (int)mt);
  fprintf ( stderr, "bus pins %d, ", bus_npins );
  fprintf ( stderr, "bus width %d\n", bus_wide );
  if (bus_pins)
    {
      int nibble = 0;
      fprintf ( stderr, "\t" );
      for ( int nn=0; nn<bus_npins; nn++)
	{
	  fprintf ( stderr, "pin[%2d] = pgid %d ", nn, bus_pins[nn].Pgid );
	  nibble++;
	  if ( nibble > 3 )
	    {
	      fprintf ( stderr, "\n\t" );
	      nibble = 0;
	    }
	}
      fprintf ( stderr, "\n");
    }
 }

// class unfolded_pindef
// {
// protected :
//  p_head *s_pin;
//  int len;
// public:
unfolded_pindef::unfolded_pindef() :
s_pin(NULL), len(0)
{

}

unfolded_pindef::~unfolded_pindef()
{
  if ( s_pin )
    {
      delete [] s_pin;
      s_pin = 0;
      len = 0;
    }
}

void unfolded_pindef::alloc_num ( int num )
{
  if ( s_pin )
    {
      delete [] s_pin;
      s_pin = 0;
      len = 0;
    }
  if ( num > 0 )
    {
      s_pin = new p_head[num];
      len = num;
    }
}

int unfolded_pindef::get_num()
{
  return len;
}

int unfolded_pindef::end()  // largest used + 1;
{
  int nn=0;

  for ( nn=0; nn<len; nn++)
    if ( s_pin[nn].get_type() == ' ' ) return nn;

  return len+1;
}

void unfolded_pindef::iset( int num, char c1, char f1, int p1, int p2, int p3, EVD_WaveformMergeType p4 )
{
  if ( num >= 0 && num < len && s_pin )
    {
      s_pin[num].set_type( c1 );
      s_pin[num].set_fail ( f1 );
      s_pin[num].set_index ( p1 );
      s_pin[num].set_id ( p2 );
      s_pin[num].set_seg ( p3 );
      s_pin[num].set_merge ( p4 );
    }
  else
    {
//       fprintf ( stderr, "unfolded_pindef::iset( %d, `%c`, %d, %d, %d, %d ) failed.\n",
// 		num, c1, (int)f1, p1, p2, p3 );
    }
}

void unfolded_pindef::unfold ( EVD_SetupPinDef *spd, int segnum )
{
  if ( spd )
    {
      int pp=0, pc=0, /*pmax=0,*/ bwidth = 0;  // note : pp counts pins, pc counts slots
      int ii = 0, bus_width = 0, nn = 0, hasfail = 0;
      const EVD_SetupPinrec_t *pins = spd->GetPins();
      p_head *bushead = NULL;

      // compute num of pins+spaces+compressed buses = pp
      for ( ii=0; ii<spd->NumPins(); ii++) // do all the pinrecs
	{
	  if ( (pins[ii].BusNum > 0) && ( pins[ii].Attribute & EVD_AttrBus) ) // a bus pin in a displayed bus
	    {
	      if ( pins[ii].BusBit == 0 ) // only do bit 0
		{
		  bwidth = 0;
		  bwidth = spd->NumBusPins(pins[ii].BusNum) / 4;
		  if ((bwidth*4) != spd->NumBusPins(pins[ii].BusNum))
		    bwidth++;
		  pp += bwidth; // give count for bus
		}
	    }
	  else // pin
	    {
	      if ( pins[ii].PreceedingSpace ) pp++;
	      pp++;
	    }
	}

//       fprintf ( stderr, "spd %X Pin counts = %d cols = %d, vals = %d\n",
// 	  spd, spd->NumPins(), spd->NumColumns(), pp );
// HEY MARK! Cant you count! NumColumns() is sometimes off by 1....

      //pmax = pp; // spd->NumPins(); // NumColumns();
      alloc_num ( pp );

      for ( ii=0; ii<spd->NumPins(); ii++) // do all the pinrecs
	{
	  if ( (pins[ii].BusNum > 0) && ( pins[ii].Attribute & EVD_AttrBus) ) // a bus pin in a displayed bus
	    {
	      hasfail = (pins[ii].Attribute & EVD_AttrHasFail) ? 1: 0;
	      bushead = get_bushead( pins[ii].BusNum ); // look for bus def
	      if ( bushead == NULL ) // create bus def, otherwise ignore it, its programmed
		{
		  iset( pc, 'b', hasfail, ii, pins[ii].BusNum, segnum, pins[ii].Merge ); // create the bushead
		  pc++;

		  bushead = get_bushead( pins[ii].BusNum ); // look it up to fill its contents
		  if ( bushead) // found it, finish it off
		    {
		      bushead->set_num_bus_pins ( spd->NumBusPins (pins[ii].BusNum) );

		      for ( nn=0; nn<spd->NumBusPins (pins[ii].BusNum); nn++)
			bushead->set_bus_pin ( nn, pins[ii+nn] ); // cache bus pins so we can get the hex pat data

		      for (nn=1; nn<bushead->get_bus_wide(); nn++) // make the number of spaces for the bus hex
			{
			  iset( pc, 'b', hasfail, ii, pins[ii].BusNum, segnum, pins[ii].Merge );
			  pc++;
			}
		    }
		}
	    }
	  else // its a pin or a unbussed bus
	    {
	      if ( pins[ii].PreceedingSpace ) // has a space, account for it.
		{
		  iset( pc, 's', 0, -1, -1, segnum, pins[ii].Merge );
		  pc++;
		}
	      hasfail = (pins[ii].Attribute & EVD_AttrHasFail) ? 1: 0;
	      iset( pc, 'p', hasfail, ii, pins[ii].Pgid, segnum, pins[ii].Merge );
	      pc++;
 	    }
	}
      /*
      fprintf ( stderr, "Columns = %d\n",  spd->NumColumns() );

      pmax = spd->NumPins ( TRUE );
      pins = spd->GetPins(TRUE);
      for ( pc=0; pc <pmax; pc ++ )
	{
	  fprintf ( stderr, "True Pin[%d/%d] = pgid %d\n", pc, pmax, pins[pc].Pgid );
	}

      pmax = spd->NumPins (FALSE);
      pins = spd->GetPins(FALSE);
      for ( pc=0; pc <pmax; pc ++ )
	{
	  fprintf ( stderr, "False Pin[%d/%d] = pgid %d\n", pc, pmax, pins[pc].Pgid );
	}
	*/
    }

  // SharedMemory::lock shmLock;
  // spd->DebugDump();
// if (segnum == 0 )
//    DebugDump();

}

char unfolded_pindef::get_type(int num)
{
  if ( num >= 0 && num < len && s_pin )
    return s_pin[num].get_type();
  return ' ';
}

int unfolded_pindef::get_fail(int num)
{
  if ( num >= 0 && num < len && s_pin )
    return s_pin[num].get_fail();
  return 0;
}


int unfolded_pindef::get_pgid(int num)
{
  if ( num >= 0 && num < len && s_pin )
    return s_pin[num].get_pgid();
  return -1;
}
int unfolded_pindef::get_busid(int num)
{
  if ( num >= 0 && num < len && s_pin )
    return s_pin[num].get_busid();
  return -1;
}

p_head *unfolded_pindef::get_phead(int num)
{
  if ( num >= 0 && num < len && s_pin )
    return &s_pin[num];
  return NULL;
}

p_head *unfolded_pindef::get_bushead(int bnum)
{
  int nn = 0;
  for ( nn=0; nn<len; nn++)
    if ( s_pin[nn].get_type() == 'b' && s_pin[nn].get_busid() == bnum )
      return &s_pin[nn];
  return NULL;
}


const EVD_SetupPinrec_t* unfolded_pindef::get_bus_pins( int num )
{
  if ( num >= 0 && num < len && s_pin )
    return s_pin[num].get_bus_pins();
  return (const EVD_SetupPinrec_t*) NULL;
}

int unfolded_pindef::get_bus_npins(int num)
{
  if ( num >= 0 && num < len && s_pin )
    return s_pin[num].get_bus_npins ();
  return 0;
}


int unfolded_pindef::get_index_for_pgid ( int pgid )
{
  int num = 0, pins = 0;
  for ( num=0; num < len; num++ )
    {
      if ( s_pin[num].get_bus_npins () > 0 )
	{
	  for ( pins=0; pins<s_pin[num].get_bus_npins (); pins++)
	    if ( s_pin[num].get_bus_pgid(pins) == pgid )
	  return num;
	}
      else
	if ( s_pin[num].get_pgid() == pgid )
	  return num;
    }
  return -1;
}

void unfolded_pindef::DebugDump()
{
  fprintf ( stderr, "unfolded_pindef::DebugDump() = 0x%tX\n", (uintptr_t)this );//32_to_64 porting
  int nn = 0;
  for ( nn= 0; nn<len; nn++ )
    {
      fprintf ( stderr, "[%d] ", nn );
      s_pin[nn].DebugDump();
    }
}


//  ######  #####     ##    #    #  ######          #    #    ##    #####   #    #
//  #       #    #   #  #   ##  ##  #               ##  ##   #  #   #    #  #   #
//  #####   #    #  #    #  # ## #  #####           # ## #  #    #  #    #  ####
//  #       #####   ######  #    #  #               #    #  ######  #####   #  #
//  #       #   #   #    #  #    #  #               #    #  #    #  #   #   #   #
//  #       #    #  #    #  #    #  ###### #######  #    #  #    #  #    #  #    #
//
// look at void time_share_base::collect_frames() for the stuffubg of the times.

frame_marker::frame_marker() : m_time(0), name(NULL)
{
}

frame_marker::~frame_marker()
{
  if ( name ) delete [] name;
  name = NULL;
}

frame_marker::frame_marker( const frame_marker &other ) : m_time (other.m_time), name (NULL)
{
  if ( other.name )
    {
      int len = strlen( other.name );
      name = new char [len+1];
      strcpy ( name, other.name );
    }
}

frame_marker &frame_marker::operator = (const frame_marker &other)
{
  m_time = other.m_time;
  if ( other.name )
    {
      int len = strlen( other.name );
      name = new char [len+1];
      strcpy ( name, other.name );
    }
  return *this;
}


void frame_marker::set_marker_time( int64 value) { m_time = value; }
int64 frame_marker::get_marker_time() { return m_time; }



//  #    #   ####   ######  #       ######   ####    #####
//   #  #   #       #       #       #       #    #     #
//    ##     ####   #####   #       #####   #          #
//    ##         #  #       #       #       #          #
//   #  #   #    #  #       #       #       #    #     #
//  #    #   ####   ######  ######  ######   ####      #


xselect::xselect () : itype_of_select(0), iseg(-1), icol_type(-1), icol_num (-1),
  istart_count(-1), istart_char(-1), istart_sub(-1),istart_pid(-1),
  istop_count(-1), istop_char(-1)
{
}

xselect::~xselect () { }

xselect::xselect ( const xselect &other ) :
  itype_of_select(other.itype_of_select), iseg(other.iseg),
  icol_type(other.icol_type), icol_num(other.icol_num), istart_count(other.istart_count),
  istart_char(other.istart_char), istop_count(other.istop_count), istart_sub(other.istart_sub),
  istop_char(other.istop_char), istart_pid(other.istart_pid)
{
}

xselect &xselect::operator = (const  xselect &other )
{
  itype_of_select=other.itype_of_select;
  iseg=other.iseg;
  icol_type=other.icol_type;
  icol_num=other.icol_num;
  istart_count=other.istart_count;
  istart_char=other.istart_char;
  istart_sub=other.istart_sub;
  istart_pid=other.istart_pid;
  istop_count=other.istop_count;
  istop_char=other.istop_char;
  return *this;
}

void xselect::Zap()
{
  itype_of_select = SEL_NONE;
  iseg = -1;
  icol_type = -1;
  icol_num = -2;
  istart_count = -2;
  istart_char = -2;
  istop_count = -2;
  istop_char = -2;
}

void xselect::set_start_count( int value) { istart_count = value; }
void xselect::set_start_char( int value) { istart_char = value; }
void xselect::set_start_pid( int value) { istart_pid = value; }

void xselect::DebugDump()
{
  fprintf ( stderr, "xselect::DebugDump() = 0x%tX\n", (uintptr_t)this );//32_to_64 porting
  fprintf ( stderr, "\tseg = %d, ",iseg );
  fprintf ( stderr, "col_num %d, ", icol_num );
  fprintf ( stderr, "col_type %d = %s,\n", (int)icol_type, icolnames((EVD_SetupColTypes)icol_type) );
  fprintf ( stderr, "\tstart_count = %d, ", istart_count );
  fprintf ( stderr, "start_char = %d, \n",istart_char );
  fprintf ( stderr, "\tstart_sub = %d,",istart_sub );
  fprintf ( stderr, "start_pid = %d, \n",istart_pid );
  fprintf ( stderr, "\tstop_count = %d, ",istop_count );
  fprintf ( stderr, "stop_char = %d\n",istop_char );
  // fprintf ( stderr, "\n");
}


int xselect::segment()
{
  return iseg;
}

int xselect::coltype()
{
  return icol_type;
}

int xselect::colnumber()
{
  return icol_num;
}

int xselect::selecttype()
{
  return itype_of_select;
}

int xselect::start_count() { return istart_count; }
int xselect::start_char() { return istart_char; }
int xselect::start_pid() { return istart_pid; }

void xselect::do_select( int num, int segn, int colty, int r1, int r2, int c1, int c2  )
{
  itype_of_select = SEL_RC_DATA; // implied by calling this method
  icol_num = num;
  iseg = segn;
  icol_type = colty;
  istart_count = r1;
  istart_char = c1;
  istop_count = r2;
  istop_char = c2;
}

// alt interface for new fails which are keyd by column/count/position/(pgid)
void xselect::set_fail_ccpp ( int column, int count, int position, int pnum, int seg )
{
  icol_type = EVD_ShowPins; // implied by calling this method.
  itype_of_select = SEL_PIN_DATA; // implied
  icol_num = column;
  istart_count = count;
  istart_char = position;
  istart_pid = pnum;
  istart_sub = 0; // implied
  iseg = seg;
}

// alt interface for new fails which are keyd by column/count/position/(pgid)
void xselect::set_fail_event ( int column, int count, int position, int, int seg )
{
  icol_type = EVD_ShowEvent; // implied by calling this method.
  itype_of_select = SEL_EVENT_DATA; // implied
  icol_num = column;
  istart_count = count;
  istart_char = position;
  istart_pid = -1; // pnum; -- not used in MSC
  istart_sub = 0; // implied
  iseg = seg;
}
// alt interface for new fails which are keyd by column/count/position/(pgid)
void xselect::set_fail_dsp ( int column, int count, int position, int, int seg )
{
  icol_type = EVD_ShowPinRefs; // implied by calling this method.
  itype_of_select = SEL_DSP_REFS_DATA; // implied
  icol_num = column;
  istart_count = count;
  istart_char = position;
  istart_pid = -1; // pnum; -- not used in MSDI ???
  istart_sub = 0; // implied
  iseg = seg;
}


int xselect::get_fail_count()
{
  return istart_count;
}



//   ####   ######  #       ######   ####    #####            ##    #####   #####
//  #       #       #       #       #    #     #             #  #   #    #  #    #
//   ####   #####   #       #####   #          #            #    #  #    #  #    #
//       #  #       #       #       #          #            ######  #####   #####
//  #    #  #       #       #       #    #     #            #    #  #   #   #   #
//   ####   ######  ######  ######   ####      #   #######  #    #  #    #  #    #

void select_array::dealloc_node ( int at_index )
{
  if ( get_index ( at_index ) != NULL )
    {
      xselect* temp = ( xselect*)get_index ( at_index );
      delete temp;
      temp = NULL;
      clear_index ( at_index );
    }
}

select_array::select_array()
  : pointer_base (), last_add(0)
{
  set_grow_size ( 50 ); // sets grow_by sizing
}

select_array::~select_array()
{
  for ( int i=0; i<void_ptr_length; i++ )
    dealloc_node(i);
  last_add = 0;
}


select_array:: select_array ( const select_array &other ) :  pointer_base (), last_add(0)
{
  xselect *xs = NULL;
  for ( int nn=0; nn<other.void_ptr_length; nn++ )
    {
      xs = ( xselect *) other.get_index ( nn );
      if ( xs )
	{
	  xselect xsn (*xs);
	  insert_index ( nn, (void*)&xsn);// deep copy
	}
    }
}

select_array &select_array::operator = (const select_array &other )
{
  xselect *xs = NULL;
  for ( int nn=0; nn<other.void_ptr_length; nn++ )
    {
      xs = ( xselect *) other.get_index ( nn );
      if ( xs )
	{
	  xselect xsn (*xs);
	  insert_index ( nn, (void*)&xsn);// deep copy
	}
    }
  return *this;
}

void select_array::Zap()
{
  for ( int i=0; i<void_ptr_length; i++ )
    dealloc_node(i);
  calculate_internals();
  last_add = 0;
}


xselect* select_array::get_xselect( int nn )
{
  if  ( nn >= 0 && nn<void_ptr_length )
    {
      return (( xselect*)void_ptr[nn] );
    }
  return ( ( xselect*)NULL );
}

int select_array::num_selects()
{
  return get_last()+1;
}


//  #        ####    ####     ##    #               #    #     #    ######  #    #
//  #       #    #  #    #   #  #   #               #    #     #    #       #    #
//  #       #    #  #       #    #  #               #    #     #    #####   #    #
//  #       #    #  #       ######  #               #    #     #    #       # ## #
//  #       #    #  #    #  #    #  #                #  #      #    #       ##  ##
//  ######   ####    ####   #    #  ###### #######    ##       #    ######  #    #
// per view local data caches

local_view_data::local_view_data() :
  fmarks(),
  seg_cycount()
{
}

local_view_data::~local_view_data()
{
  zap_frames();
  zap_timefarms();
}

void local_view_data::zap_frames()
{
  fmarks.remove_all_pointers();
}

time_farm* local_view_data::add_timefarm()
{
  time_farm* tf = new time_farm;
  seg_cycount.set_deltype (PointerKeeper<time_farm>::NO_DELETE);
  seg_cycount.add_pointer_address(tf);
  return tf;
}


int local_view_data::is_time_a_frame ( int64 t1)
{
  int nn = 0;
  int nf = num_frames();
  frame_marker *tem = NULL;
  for ( nn=0; nn< nf; nn++)
    {
      tem = fmarks[nn];
      if (tem)
	if ( tem->get_marker_time() == t1 )
	  //	if ( tr_round(tem->get_marker_time(), 1e-10) == tr_round(t1, 1e-10) )
	  // if ( fmarks[nn].get_marker_time() == t1 )
	  {
	    return 1;
	  }
    }
  return 0;
}


int local_view_data::num_frames()
{
  return fmarks.get_last()+1;
}


void local_view_data::add_frame_time ( int64 value )
{
  if ( is_time_a_frame (value) == 0 ) // dont double add
    {
      frame_marker *tem = new frame_marker;
      if ( tem )
	tem->set_marker_time( value );
      fmarks.add_pointer_address(tem);
    }
}

void local_view_data::tag_time_farm_frames()
{
  time_farm *tf = NULL;
  int nn = 0, nmax = seg_cycount.get_last()+1;
  int tt = 0, tmax = 0;
  for ( nn=0; nn<nmax; nn++)
    {
      tf = seg_cycount[nn];
      if (tf)
	{
	  tmax = tf->get_num();
	  for ( tt=0; tt<tmax; tt++)
	    if ( is_time_a_frame( tf->get_raw_start_time(tt)) )
	      tf->or_flag ( tt, CF_BIT0 ); // tag frame time
	}
    }
}

void local_view_data::tag_time_farm_selects()
{
  time_farm *tf = NULL;
  int nn = 0, nmax = seg_cycount.get_last()+1;
  int tt = 0, tmax = 0;
  for ( nn=0; nn<nmax; nn++)
    {
      tf = seg_cycount[nn];
      if (tf)
	{
	  tmax = tf->get_num();
	  for ( tt=0; tt<tmax; tt++)
	    if ( 0 )
	      tf->or_flag ( tt, CF_BIT1 ); // tag select time
	}
      // tf->DebugDump();
    }
}


time_farm* local_view_data::get_timefarm ( int segment )
{
  time_farm *tf = NULL;
  int nn = 0, nmax = seg_cycount.get_last()+1;
  for ( nn=0; nn<nmax; nn++)
    {
      tf = seg_cycount[nn];
      if (tf)
	{
	  if ( tf->get_seg() == segment )
	    return tf;
	}
    }
  return NULL;
}

void local_view_data::zap_timefarms()
{
  time_farm *tf = NULL;
  int nn = 0, nmax = seg_cycount.get_last() +1;
  // fprintf ( stderr,"pd_model::zap_timefarms() %d present\n", nmax );
  for ( nn=0; nn<nmax; nn++)
    {
      tf = seg_cycount[nn];
      if (tf)
	{
	  delete tf;
	  tf = NULL;
 	}
      seg_cycount.nullout_pointer_address(nn);
    }
}

void local_view_data::DebugDump()
{
  int ns = 0, nn=0;
  fprintf ( stderr,"local_view_data::DebugDump() 0x%tX\n", (uintptr_t)this );//32_to_64 porting
  frame_marker *tem = NULL;
  ns = fmarks.get_last()+1;
  fprintf ( stderr, "frame times (%d)\n", ns );
  for ( nn=0; nn<ns; nn++)
    {
      tem = fmarks[nn];
      if (tem)
 	{
 	  fprintf ( stderr, "\tfmark[%d] = %ss\n", nn, feng( tem->get_marker_time() ));
 	}
    }

  time_farm  *tf = NULL;
  ns = seg_cycount.get_last()+1;
  fprintf ( stderr, "time_farms(%d)\n", ns );
  for ( nn=0; nn<ns; nn++)
    {
      tf = seg_cycount[nn];
      if (tf)
 	{
 	  tf->DebugDump();
 	}
    }
}

///
/// were going to HACK HACK HACK again and voilate the modularity
/// of the program and just directly access the fake data.
///
void local_view_data::calc_frames( int enginenum, pd_model *pmod )
{
  if (pmod == NULL) return;

  int target_seg = -1;
  int seg = 0, cycles = 0, ncyc = 0;
  int64 target_time = 0, this_time = 0;
  int allmatch = False;
  int neq = 0, cc = 0, cwalk = 0;
  int nseg = pmod->num_segs();

  //fprintf ( stderr,"pd_model::calc_frames(%d) segs = %d\n", enginenum, nseg );

  // if ( nseg == 1 ) return; // no framing in 1 segment captures, genius.
  if ( nseg < 2 ) return; // no framing in 1 segment captures, genius.

  for ( seg = 0; seg <nseg; seg++)
    {
      if ( pmod->seg_valid(seg) )
	{
	  if ( pmod->num_data(enginenum,seg) > cycles )
	    {
	      cycles = pmod->num_data(enginenum,seg);
	      target_seg = seg; // the seg with the most cycles
	    }
	  cwalk++; // count num segs...
	}
    }

  if ( cwalk == 1 ) return; // no framing in 1 segment captures, genius.

  // now, walk down stream cycles looking for a time match on the target seg/cycle
  for ( ncyc=0; ncyc<cycles; ncyc++ )
    {
      target_time = pmod->get_time ( enginenum, target_seg, ncyc ); // this is seed frame time
      allmatch = True;
      for ( seg = 0; (seg <nseg) && (allmatch == True); seg++)  // see if we can find a match in all segs
	{
	  if ( pmod->seg_valid(seg) && seg != target_seg )         // just the active ones
	    {                                                // prove they all have a common time...
	      cc = 0;
	      cwalk = pmod->num_data(enginenum,seg);  // walk all until you find a match or run out.
	      while ( cc < cwalk && ( allmatch == True ) )
		{
		  this_time = pmod->get_time(enginenum,seg,cc);
		  //	  neq = ( tr_round(this_time, 1e-10) == tr_round(target_time, 1e-10) );
		  neq = ( this_time == target_time );
		  if ( neq ) break; // were matching, keep on checkin!
		  if ( this_time > target_time ) allmatch = False; // we blew it, go to the next seg/cycle
		  cc++;
		  if ( cc == cwalk ) allmatch = False; // fail because were out of cycles to check (DUH)
		}
	    }
	}
      if ( allmatch ) // we found a frame, decant it.
	{
	  //       fprintf ( stderr, "Frame time found at %g \n",target_time );
	  add_frame_time (target_time);
	}
    }
}






//  #####   #####           #    #   ####   #####   ######  #
//  #    #  #    #          ##  ##  #    #  #    #  #       #
//  #    #  #    #          # ## #  #    #  #    #  #####   #
//  #####   #    #          #    #  #    #  #    #  #       #
//  #       #    #          #    #  #    #  #    #  #       #
//  #       #####  #######  #    #   ####   #####   ######  ######
////// all encompassing information source respository

pd_model::pd_model()
  :
  us(NULL),
  pdd(NULL),
  //moved to timefarm  maximum_time(0),
  smallest_period(0),
  smallest_period_r(0),
  pnam(NULL),
  fails(NULL),
  selects(NULL),
  pgid_fail_map (NULL),
  relevent_fails(NULL),
  dspref_names(NULL),
  edit_point(),
  seg_signature(0),
  pin_signature(0),
  setupdef_sig(0),
  seg_lookup_status(0),
  nSelSeg(0)
{
  for ( int ee=0; ee< MAX_SHEET; ee++)
    {
      datafarm[ee] = NULL;
      localfarm[ee] = NULL;
    }

  selects = new select_array;
  fails = new select_array;
  relevent_fails = new select_array;

  { // cache pin names
    SharedMemory::lock shmLock;
    trigref_names = new char_list ( 4, 80 ); // local copy of triggerref names indexed by id MSC

    dspref_names = new char_list ( 4, 80 ); // local copy of dsp ref names indexed by id MSDI

    pnam = new char_list ( MaxNumPins, 80 ); // local copy of pin names, indexed by pgid.
    pgid_fail_map = new char[MaxNumPins]; // local copy of fails indexed by pgid.
    int pp = 0;
    for ( pp=0; pp<MaxNumPins; pp++)
    {
        pnam->set_entry ( pp, EV_Pgid(pp).GetName() );
        pgid_fail_map[pp] = 0;
    }
    for ( pp=0; pp<MAX_SCOL; pp++)
      {
	if ( pp-1 >= (int)EVD_MaxSetupType )
	  default_setup_map[pp] = EVD_NoColumnType;
	default_setup_map[pp] = (EVD_SetupColTypes)(pp+1);
      }

    for ( pp=0; pp<MAX_FCOL; pp++)
      pindef_map[pp]=NULL;

    //   for ( pp=0; pp<MAX_SCOL; pp++)
    //    fprintf ( stderr, "default_setup_map[%d] = %s\n", pp, EVD_SetupColTypesToName( default_setup_map[pp] ) );
  }
}

pd_model::~pd_model()
{
  for ( int ee=0; ee<MAX_SHEET; ee++)
    {
      if ( datafarm[ee] )
	{
	  delete datafarm[ee];
	  datafarm[ee] = NULL;
	}
      if ( localfarm[ee] )
	{
	  delete localfarm[ee];
	  localfarm[ee] = NULL;
	}
    }
  if (pgid_fail_map)
    {
      delete [] pgid_fail_map;
      pgid_fail_map = NULL;
    }
  int nn = 0;
  for ( nn=0; nn<MAX_FCOL; nn++)
    {
      if ( pindef_map[nn] ) delete pindef_map[nn];
      pindef_map[nn] = NULL;
    }

  clear_fails();
  us = NULL;
  if ( pnam )
    {
      delete pnam;
      pnam = NULL;
    }
  if ( trigref_names )
    {
      delete trigref_names;
      trigref_names = NULL;
    }
  if(dspref_names)
  {
      delete dspref_names;
      dspref_names = NULL;
  }
}

void pd_model::set_triggerref_name ( int idx, const char *str )
{
  if ( trigref_names )
    trigref_names->set_entry(idx, str);
}

const char *pd_model::get_triggerref_name ( int idx )
{
  if ( trigref_names )
    return trigref_names->get_entry(idx);
  return NULL;
}

void pd_model::clear_triggerref_names()
{
  if ( trigref_names )
    {
      int nmax = 0, nn = 0;
      nmax = trigref_names->list_length();
      for ( nn=0; nn<nmax; nn++ )
	trigref_names->set_entry(nn, "" );
    }
}

int pd_model::num_triggerref_names ()
{
  if ( trigref_names )
    {
      int nmax = 0, nn = 0, ngot = 0;
      nmax = trigref_names->list_length();
      for ( nn=0; nn<nmax; nn++ )
	if ( trigref_names->get_entry(nn) )
	  if ( strlen (trigref_names->get_entry(nn)) > 0 )
	    ngot++;
      return ngot;
    }
  return 0;
}



void pd_model::set_dspref_name ( int idx, const char *str )
{
  if ( dspref_names )
    dspref_names->set_entry(idx, str);

}

const char *pd_model::get_dspref_name ( int idx )
{
  // SPR 160572 issue_3
  /*
  if ( dspref_names )
    return dspref_names->get_entry(idx);
  return NULL;
  */
  std::vector<std::string> pinRefName = findPinRefNameArr(0, 0);
  int size = pinRefName.size();
  if (idx >= size)
  {
    return NULL;
  }
  else
  {
    return ( (const char*)pinRefName[idx].c_str());
  }

}

void pd_model::clear_dspref_names()
{
  if ( dspref_names )
    {
      int nmax = 0, nn = 0;
      nmax = dspref_names->list_length();
      for ( nn=0; nn<nmax; nn++ )
	dspref_names->set_entry(nn, "" );
    }
}
int pd_model::num_dspref_names ()
{
  if ( dspref_names ) // find largest index of a sting with content
    {
      int nmax = 0, nn = 0, ngot = 0;
      nmax = dspref_names->list_length();
      for ( nn=0; nn<nmax; nn++ )
	if ( dspref_names->get_entry(nn) )
	  if ( strlen (dspref_names->get_entry(nn)) > 0 )
	    ngot = nn;
      return ngot+1;
    }
  return 0;
}


char *pd_model::pinname ( int pgid_num )  // returns pin name without having to be semaphored
{
  if ( pnam )
    return pnam->get_entry(pgid_num);
  return NULL;
}

int pd_model::pinname_pgid ( char *name )  // returns pingid from name without having to be semaphored
{
  if ( name == NULL ) return -1;
  if ( pnam )
    {
      int nmax = 0, nn = 0;
      nmax = pnam->list_length();
      for ( nn=0; nn<nmax; nn++ )
	{
	  if ( pnam->get_entry(nn))
	    {
	      if ( strcmp ( EV_NS(name), EV_NS(pnam->get_entry(nn)) ) == 0 )
		return nn;
	    }
	}
    }
  return -1;
}

void pd_model::clear_pgid_fails()  // faster lookup of pgid fails
{
  int pp = 0;
  for ( pp=0; pp<MaxNumPins; pp++)
      pgid_fail_map[pp] = 0;
}


void pd_model::set_patterndebug ( EVO_PatternDebug *value )
{
  ///fprintf ( stderr, "pd_model::set_patterndebug ( %X ) pdd = %X \n", value, pdd );
  pdd = value;
  // check for setups...
  if (pdd)
    {

      if ( get_pattern_engine(0) == NULL ) // new initial conditions... 5/28/04 VG
	{
	  create_pattern_engine ( 0 );
	}
      else //109211 07/26/06 VG
	{
	  EVD_PatDebugDataSet *ptemp = get_pattern_engine(0);
	  if (ptemp)
	    ptemp->SetDebugObject (pdd);
	}

      const EVD_SMSetupDef *sm_rd = NULL;
      int scount = 0, smax = pdd->NumSetups();
      if ( smax > 0 ) // it has some, use the 1st one
	{
	  while ( scount < smax ) // walk'm
	    {
	      sm_rd = pdd->GetSetup(scount);
	      if ( sm_rd )
		{
		  EVD_SetupDef *def1 = get_user_setup();
		  if ( def1)
		    {
		      delete def1;
		      def1 = NULL;
		    }
		  def1 = new EVD_SetupDef;
		  def1->Init ( *sm_rd );
		  set_user_setup ( def1 );
		  return;
		}
	      scount++;
	    }
	}
      else // put in a templated version
	{
	  EVD_SetupDef *def2 = get_user_setup();
	  if ( def2)
	    {
	      delete def2;
	      def2 = NULL;
	    }
	  set_user_setup ( generate_template_setup() );
	}
    }
  else // clear all contexts - we were passed a null
    {
      EVD_SetupDef *def3 = get_user_setup();
      delete def3;
      def3 = NULL;
      set_user_setup ( NULL );
    }
}

EVO_PatternDebug *pd_model::get_patterndebug()
{
  return pdd;
}

void pd_model::create_pattern_engine ( int enginenum )
{
  ///fprintf ( stderr, "pd_model::create_pattern_engine (%d)\n",  enginenum );
  if ( enginenum >= 0 && enginenum < MAX_SHEET )
    {
      remove_pattern_engine(enginenum);
      datafarm[enginenum] = new EVD_PatDebugDataSet();
       if (datafarm[enginenum])  // spread the patterndebug joy
 	datafarm[enginenum]->SetDebugObject ( get_patterndebug() );
      localfarm[enginenum] = new local_view_data;

    }
}

void pd_model::remove_pattern_engine ( int enginenum  )
{
  if ( enginenum >= 0 && enginenum < MAX_SHEET )
    {
       if ( datafarm[enginenum] )
	 {
	   delete datafarm[enginenum];
	   datafarm[enginenum] = NULL;
	 }
       if ( localfarm[enginenum] )
	 {
	   delete localfarm[enginenum];
	   localfarm[enginenum] = NULL;
	 }
    }
}

EVD_PatDebugDataSet *pd_model::get_pattern_engine(int enginenum )
{
  if ( enginenum>= 0 && enginenum < MAX_SHEET )
    return datafarm[enginenum];
  return NULL;
}

local_view_data *pd_model::get_local_engine(int enginenum )
{
  if ( enginenum>= 0 && enginenum < MAX_SHEET )
    return localfarm[enginenum];
  return NULL;
}

time_farm *pd_model::get_seg_timefarm(int enginenum, int segmentnum )
{
  local_view_data *locdata = get_local_engine( enginenum );
  if (locdata)
    return locdata->get_timefarm(segmentnum );

  return NULL;
}

void pd_model::shd_scroll ( int col, int charactr )  // scroll userdef super header chars.
{
  EVD_SetupDef *usn = get_user_setup(); // get the popular user setup & gen it
  if ( usn )
    {
      int nn = 0, maxn = usn->NumColumns();
      int where = charactr;
      int signature_seg = -1;
      int signature_width = -1;
      EVD_SetupColTypes signature_type = EVD_NoColumnType;

      if ( charactr < 0 ) where = 0;
      //  if ( charactr >= maxn ) where = maxn-1;
      EVD_SetupColumn_t *wr_cols = usn->GetColumns();
      if (wr_cols)
	{
	  wr_cols[col].ScrollPosition = where;
	  signature_seg = wr_cols[col].Seg; // for looking up the real col
	  signature_width = wr_cols[col].Width; // in case there are dups
	  signature_type = wr_cols[col].Type;
	}
      // update the "real" set of columns too
      maxn = usn->NumColumns(False);
      wr_cols = usn->GetColumns(False);
      if (wr_cols)
	{
	  for ( nn=0; nn<maxn; nn++)
	    {
	      if  ( signature_seg == wr_cols[nn].Seg  // somewhat sure we have the right one
		    && signature_width == wr_cols[nn].Width
		    && signature_type == wr_cols[nn].Type )
		wr_cols[nn].ScrollPosition = where;
	    }
	  usn->ProcessFilter(); // wrap it up in a jiffy.
	  post_filter( usn );
	}
    }
}

int pd_model::get_shd_scroll ( int col )
{
  EVD_SetupDef *usn = get_user_setup(); // get the popular user setup & gen it
  if ( usn )
    {
      const EVD_SetupColumn_t *rd_cols = usn->GetColumns();
      if (rd_cols)
	return rd_cols[col].ScrollPosition;
    }
  return 0;
}

void pd_model::change_gwidth ( int col, int value )   // full i/o on graphics width.
{
  EVD_SetupDef *usn = get_user_setup(); // get the popular user setup & gen it
  if ( usn )
    {
      int where = value;
      int nn = 0, signature_seg = -1;
      int maxn = 0, signature_sp = -1;
      EVD_SetupColTypes signature_type = EVD_NoColumnType;

      if ( value < 0 ) where = 0;
      EVD_SetupColumn_t *wr_cols = usn->GetColumns(); // get filtered cols
      if (wr_cols)
	{

	  if ( wr_cols[col].Type == EVD_ShowPins ) // convert incoming pixels to pins
	    where /= PCHAR_CONVERT;

	  wr_cols[col].Width = where;
	  signature_seg = wr_cols[col].Seg; // for looking up the real col
	  signature_sp = wr_cols[col].ScrollPosition; // in case there are dups
	  signature_type = wr_cols[col].Type;
	}

      // update the "real" set of columns too
      maxn = usn->NumColumns(False);
      wr_cols = usn->GetColumns(False);
      if (wr_cols)
	{
	  for ( nn=0; nn<maxn; nn++)
	    {
	      if ( signature_seg == wr_cols[nn].Seg  // somewhat sure we have the right one
		    && signature_sp == wr_cols[nn].ScrollPosition
		   && signature_type == wr_cols[nn].Type
		   && nn == col // this is probably wrong, but...
		   )
		wr_cols[nn].Width = where;
	    }
	  usn->ProcessFilter(); // wrap it up in a jiffy.
	  post_filter(usn); // doesnt update the editor though...
	}
    }
}

int pd_model::get_gwidth ( int col )
{
  EVD_SetupDef *usn = get_user_setup(); // get the popular user setup & gen it
  if ( usn )
    {
      const EVD_SetupColumn_t *rd_cols = usn->GetColumns();
      if (rd_cols)
	{
	  if (rd_cols[col].Type == EVD_ShowPins)
	    return rd_cols[col].Width * PCHAR_CONVERT;
	  else
	    return rd_cols[col].Width;
	}
    }
  return 0;
}

void pd_model::change_gheight ( int value )
{
  EVD_SetupDef *usn = get_user_setup(); // get the popular user setup & gen it
  if ( usn )
    {
      usn->SetHeaderHeight(value);
    }
}

int pd_model::get_gheight()
{
  EVD_SetupDef *usn = get_user_setup(); // get the popular user setup & gen it
  if ( usn )
    {
      return ( usn->GetHeaderHeight() );
    }
  return DEF_HEADER;
}


// generate a EVD_SetupDef that is usable for the current context.
EVD_SetupDef *pd_model::generate_template_setup()
{
  SharedMemory::lock shmLock;
  EVD_SetupDef *us2 = NULL;
  EVO_PatternDebug *pdo = get_patterndebug();
  if ( pdo )
    {
      us2 = new EVD_SetupDef;
      us2->SetHeaderHeight ( DEF_HEADER );
      int ee = 0, emax = MAX_SHEET;
      EVD_PatDebugDataSet *pdds = NULL;

      // HEY, we only need to do one pattern engine! perferrably the 1st one..

      for ( ee=0; ee<emax; ee++ ) // walk All the pattern engines or just the 1st one.
	{
	  pdds = get_pattern_engine(ee); // gentlemen, start your engines...
	  if (pdds)
	    {
	      int icx = pdds->InitializeContext();
	      if ( icx == EVPD_NoError ) // ok do it.
		{
 		  int colinc = 0, cl = 0, nn = 0, nseg = pdds->GetNumSlice();

                  us2->Config(*pdds);

		  for ( nn=0; nn<nseg; nn++)
		    {
		      colinc = 0;
		      while (( colinc < MAX_SCOL) && ( default_setup_map[colinc] != EVD_NoColumnType ))
			{
				    if(nn == nSelSeg || nn != nSelSeg && default_setup_map[colinc] > EVD_ShowCTime)  // hnalband: SPR154938 - changed condition to show "Label, WFTRef, MicroInstruction, Pin Reference, Sync Refs, Comment" columns for every domain./*default_setup_map[colinc] == EVD_ShowPins)*/
                    {
                      us2->InsertColumn( default_setup_map[colinc], nn );
                    }
			  colinc++;
			}
		    }

		  // fix def col widths
		  cl = us2->NumColumns(False);
		  EVD_SetupColumn_t *wr_cols = us2->GetColumns(False);
		  if (wr_cols)
		    {
		      for ( nn=0; nn<cl; nn++)
			{ // fix the widths
			  if ( wr_cols[nn].Type == EVD_ShowCount ) wr_cols[nn].Width = 60;
			  if ( wr_cols[nn].Type == EVD_ShowVector ) wr_cols[nn].Width = 60;
			  if ( wr_cols[nn].Type == EVD_ShowEVOLine ) wr_cols[nn].Width = 40;
			  if ( wr_cols[nn].Type == EVD_ShowLabel ) wr_cols[nn].Width = 80;
			  if ( wr_cols[nn].Type == EVD_ShowWFTRef ) wr_cols[nn].Width = 40;
			  if ( wr_cols[nn].Type == EVD_ShowUInst ) wr_cols[nn].Width = 80;
			  if ( wr_cols[nn].Type == EVD_ShowEvent ) wr_cols[nn].Width = 80;
			  if ( wr_cols[nn].Type == EVD_ShowComment ) wr_cols[nn].Width = 80;
			  if ( wr_cols[nn].Type == EVD_ShowPeriod ) wr_cols[nn].Width = 50;
			  if ( wr_cols[nn].Type == EVD_ShowPatName ) wr_cols[nn].Width = 80;

			  if ( wr_cols[nn].Type == EVD_ShowCTime ) wr_cols[nn].Width = 70; // 89294
        if ( wr_cols[nn].Type == EVD_ShowPinRefs ) wr_cols[nn].Width = 70; // 117266

			  // rinse, lather, add pins if necc.
			  if ( wr_cols[nn].Type == EVD_ShowPins )
			    {
			      EVD_SetupPinDef *pd1 = wr_cols[nn].PinDef;
			      if ( pd1 == NULL ) // if we dont have one, make one
				{
				  pd1 = new EVD_SetupPinDef;
				  wr_cols[nn].PinDef = pd1;
				}
			      int np=0, npins = pdds->GetNumPins( wr_cols[nn].Seg );
			      if ( npins > 0 ) // ask the segment how many default pins
				{
				  const EV_Pgid *booya = pdds->GetDisplayPinList ( wr_cols[nn].Seg, npins);
				  for ( np = 0; np<npins; np++ ) // go get the chars!
				    pd1->InsertPin (booya[np]);

				  // finally fix the colwidth based on the number of pins present
				  if ( npins < 40 ) wr_cols[nn].Width =  npins;
				  else wr_cols[nn].Width = 40;
				}
			      else wr_cols[nn].Width = 40;
			    } // if pin col
			} // col loop
		    }// if wr_cols
		  us2->ProcessFilter(); // wrap it up in a jiffy.
		  post_filter(us2);
		  const EVD_SetupDef &foofoo = *us2;
		  pdds->Config ( foofoo ); /// transmit new info to the waveform part of the engine
 		  // us2->DebugDump();
		} // if no errors
	      return us2;  // hey only do this once!!!
	    }// if pat engine
	}// pat engin loop
    }// if pdo
  return us2;
}


void pd_model::pseudo_load( int enginenum )   //clear old, be at a breakpoint, get the active thread
{
  // fprintf ( stderr, "pd_model::pseudo_load\n" );
  EVO_PatternDebug *pdo = get_patterndebug();

  if ( pdo == NULL ) return;

  SharedMemory::lock shmLock;

  int icx = 0, ee = 0, emax = MAX_SHEET;
  EVD_PatDebugDataSet *pdds = NULL;

  if ( enginenum > 0 && enginenum < MAX_SHEET ) // partial pload for new engine
    {
      pdds = get_pattern_engine(enginenum); // gentlemen, start your engines...
      if (pdds)
	{
	  icx = pdds->InitializeContext();
	  switch( (evpd_error) icx)
	    {
	    case EVPD_InvalidSegId : UpdateStatus ( "Can not debug pattern, Invalid SegId." ); break;
	    case EVPD_NoError : UpdateStatus ("Debug pattern, InitializeContext successful" ); break;
	    case EVPD_ErrMissingThread : UpdateStatus ("Can not debug pattern, Missing Pattern/Burst" ); break;//AA. SPR148530
	    case EVPD_ErrNoSegments : UpdateStatus ("Can not debug pattern, NoSegments" ); break;
	    case EVPD_ErrPgidReusedOrGroup : UpdateStatus ("Can not debug pattern, Pgid Reused Or Group" ); break;
	    case EVPD_ErrNoPins : UpdateStatus ("Can not debug pattern, No Pins" ); break;
	    case EVPD_ErrStartOutOfTimeRange : UpdateStatus ("Can not debug pattern, Start Out Of Time Range" ); break;
	    case EVPD_ErrEndBeforeStart : UpdateStatus ("Can not debug pattern, End Before Start" ); break;
	    case EVPD_ErrNoCycles : UpdateStatus ("Can not debug pattern, No Cycles" ); break;
	    case EVPD_ErrNoVectorMap : UpdateStatus ("Can not debug pattern, No VectorMap" ); break;
	    case EVPD_ErrMissingPatternLV : UpdateStatus ("Can not debug pattern, Missing PatternLV" ); break;
	    case EVPD_ErrBadCpmPattern : UpdateStatus ("Can not debug pattern, Bad Pattern" ); break;
	    case EVPD_ErrMissingLookup : UpdateStatus ("Can not debug pattern, Missing Lookup" ); break;
	    case EVPD_ErrCpmDpmLookupProblem : UpdateStatus ("Can not debug pattern, Error Looking up Dpm from Cpm" ); break;
	    case EVPD_ErrCpmBadExternalJump : UpdateStatus ("Can not debug pattern, Bad External Jump from Pattern" ); break;
	    case EVPD_ErrCpmStackFull : UpdateStatus ("Can not debug pattern, Stack Full" ); break;
	    case EVPD_ErrCpmIndirectJump : UpdateStatus ("Can not debug pattern, Indirect Jump in Pattern" ); break;
	    case EVPD_ErrCpmConditionalJump : UpdateStatus ("Can not debug pattern, Non-Deterministic Conditional Jump in Pattern" ); break;
	    case EVPD_ErrUserReset : UpdateStatus ("Can not debug pattern, User Reset" ); break;
	    case EVPD_ErrInfiniteJump : UpdateStatus ("Can not debug pattern, infinite loop due to Jump in Pattern" ); break;
            case EVPD_ErrInfiniteCondJump : UpdateStatus ("Can not debug pattern, infinite loop due to Conditional Jump in Pattern" ); break;

	    default:
	      break;
	    }
	  pdds->Config ( const_user_setup() ); /// transmit new info to the waveform part of the engine
	  if (icx != EVPD_NoError) {
	      int nn = 0, nseg = pdds->GetNumSlice();
	      EVD_SegInfo *iseg = NULL;
	      for ( nn=0; nn<nseg; nn++ ) {
		  iseg = pdds->GetSegInfoPtr(nn);
		  if (iseg) {
		      const char* err_msg = iseg->GetSupplementalErrorString((evpd_error)icx);
		      if (err_msg)
			  UpdateStatus (err_msg);
		  }
	      }
	  }

	}
    }
  else if ( enginenum == MAX_SHEET || enginenum == 0 ) // do all of the existing engines
    {
      for ( ee=0; ee<emax; ee++ )
	{
	  pdds = get_pattern_engine(ee); // gentlemen, start your engines...
	  if (pdds)
	    {
	      icx = pdds->InitializeContext();
              seg_lookup_status = icx;
	      switch( (evpd_error) icx)
		{
		case EVPD_InvalidSegId : UpdateStatus ( "Can not debug pattern, Invalid SegId." ); break;
		case EVPD_NoError : UpdateStatus ("Debug pattern, InitializeContext successful" ); break;
		case EVPD_ErrMissingThread : UpdateStatus ("Can not debug pattern, Missing Pattern/Burst" ); break;//AA. SPR148530
		case EVPD_ErrNoSegments : UpdateStatus ("Can not debug pattern, NoSegments" ); break;
		case EVPD_ErrPgidReusedOrGroup : UpdateStatus ("Can not debug pattern, Pgid Reused Or Group" ); break;
		case EVPD_ErrNoPins : UpdateStatus ("Can not debug pattern, No Pins" ); break;
		case EVPD_ErrStartOutOfTimeRange : UpdateStatus ("Can not debug pattern, Start Out Of Time Range" ); break;
		case EVPD_ErrEndBeforeStart : UpdateStatus ("Can not debug pattern, End Before Start" ); break;
		case EVPD_ErrNoCycles : UpdateStatus ("Can not debug pattern, No Cycles" ); break;
		case EVPD_ErrNoVectorMap : UpdateStatus ("Can not debug pattern, No VectorMap" ); break;
		case EVPD_ErrMissingPatternLV : UpdateStatus ("Can not debug pattern, Missing PatternLV" ); break;
		case EVPD_ErrBadCpmPattern : UpdateStatus ("Can not debug pattern, Bad Pattern" ); break;
		case EVPD_ErrMissingLookup : UpdateStatus ("Can not debug pattern, Missing Lookup" ); break;
		case EVPD_ErrCpmDpmLookupProblem : UpdateStatus ("Can not debug pattern, Error Looking up Dpm from Cpm" ); break;
		case EVPD_ErrCpmBadExternalJump : UpdateStatus ("Can not debug pattern, Bad External Jump from Pattern" ); break;
		case EVPD_ErrCpmStackFull : UpdateStatus ("Can not debug pattern, Stack Full" ); break;
		case EVPD_ErrCpmIndirectJump : UpdateStatus ("Can not debug pattern, Indirect Jump in Pattern" ); break;
		case EVPD_ErrCpmConditionalJump : UpdateStatus ("Can not debug pattern, Non-Deterministic Conditional Jump in Pattern" ); break;
		case EVPD_ErrUserReset : UpdateStatus ("Can not debug pattern, User Reset" ); break;
		case EVPD_ErrInfiniteJump : UpdateStatus ("Can not debug pattern, infinite loop due to Jump in Pattern" ); break;
                case EVPD_ErrInfiniteCondJump : UpdateStatus ("Can not debug pattern, infinite loop due to Conditional Jump in Pattern" ); break;
		default:
		  break;
		}

	      if ( icx == EVPD_NoError ) // ok do it.
		{
		  EVD_SetupDef *usn = get_user_setup(); // get the popular user setup & gen it
		  if (usn == NULL)
		    {
		      usn = generate_template_setup();
		      set_user_setup(usn);
		    }
		  //  usn->DebugDump();
		  post_filter(usn); // gen the fast luts
		  //   // crashes on c8086 brkpt 15

	          pdds->Config ( const_user_setup() ); /// transmit new info to the waveform
	          //part of the engine make the pat system dance to get the minimum period values
	        }
	      else
                {
		  int nn = 0, nseg = pdds->GetNumSlice();
		  EVD_SegInfo *iseg = NULL;
		  for ( nn=0; nn<nseg; nn++ ) {
		      iseg = pdds->GetSegInfoPtr(nn);
		      if (iseg)
                        {
			  const char* err_msg = iseg->GetSupplementalErrorString((evpd_error)icx);
			  if (err_msg)
			      UpdateStatus (err_msg);
		        }
		   }
	        }

              if (seg_lookup_status == 0 )  // no errors in segment lookup
                {
	          int pdbr = pdds->CheckSegmentLookup();
	          if ( pdbr != (int)EVPD_NoError ) // we got an error of some sort, turn off the pd_model
		    {
		      UpdateStatus ("Can not prime the pattern system." );
		      // maximum_time = 0;
		      smallest_period = 0;
		      smallest_period_r = 0;//AA.
		    }
	          else  // we only need to collect this info once per access to cache
		    {
                EVD_PatDebugDataSet* patDebugDataSet = get_pattern_engine((enginenum == MAX_SHEET) ? 0 : enginenum);
                EVO_PatSetup*  evoPatSetup = (patDebugDataSet != NULL) ? patDebugDataSet->GetPatSetup() : NULL;
                SetPinsRatio(patDebugDataSet,evoPatSetup);

		      //maximum_time = 0;
		      smallest_period = 0;
		      smallest_period_r = 0;//AA.

		      int nseg = pdds->GetNumSlice();
		      int64 /*segt = 0,*/ segp = 0;
 		      int64 segp_r = 0;//AA.
		      int nn=0; //, junk=0;
		      for ( nn=0; nn<nseg; nn++ )
		        {
		          // moved max_time into timefarms
		          //   pdds->GetSegBounds (nn, junk, segt);
		          //  if ( maximum_time == 0 ) maximum_time = segt;
		          //  if ( segt > maximum_time ) maximum_time = segt; // we have a new max time
		          segp = pdds->GetMinPeriod(nn);
		          segp_r = segp / GetMaxPinRatioForSeg(nn);//AA.
		          //AA.
		          // fprintf ( stderr, "pdds->GetMinPeriod(%d) = %lld\n", nn, segp );
		          if  ( smallest_period == 0 ) smallest_period = segp;
		          if ( segp < smallest_period ) smallest_period = segp; // we have a new smallest period

		          if ( smallest_period_r == 0 ) smallest_period_r = segp_r;//AA.
		          if ( segp_r < smallest_period_r ) smallest_period_r = segp_r; // we have a new smallest period//AA.

		        }

		      // collect triggerref names once too. in a non-semaphored buffer 108235
		      clear_triggerref_names ();
		      EVD_SegInfo *eseg = NULL;
		      for ( nn=0; nn<nseg; nn++ ) // for all segs seems wasteful... lets hope they are the same
		        {
                          int ee1=0, enn = 0;
		          eseg = pdds->GetSegInfoPtr(nn);
		          if (eseg)
			    {
			      enn = eseg->GetNumTriggers ();
			      for ( ee1=0; ee1<enn; ee1++)
			        set_triggerref_name ( ee1, eseg->GetTriggerName(ee1) );
			    }
		        }

		      // collect triggerref names once too. in a non-semaphored buffer 117266
		      clear_dspref_names ();
		      for ( nn=0; nn<nseg; nn++ ) // for all segs seems wasteful... lets hope they are the same
		        {
                          int ee1=0, enn = 0;
		          eseg = pdds->GetSegInfoPtr(nn);
		          if (eseg)
			    {
			      enn = eseg->GetNumPinRefs ();
			      for ( ee1=0; ee1<enn; ee1++)
			        set_dspref_name ( ee1, eseg->GetPinRefName(ee1) );
			    }
		        }
                    }  // else err

		} // seg_lookup_status
	    }  // pdds
	}  // end of for loop
    }  // do all engine
  /*
  fprintf(stderr, "Measured %dmS for pseudo_load()\n", ((istop.time - istart.time)*1000) + (istop.millitm - istart.millitm) );
  */

}

// question the patdebug about counts 121194 and return a stop time
// that will satisfy it.
int64 pd_model::pseudo_seek ( int enginenum, int64 start, int64 end, int creq, int segid )
{
  // fprintf ( stderr, "pd_model::pseudo_seek (eng %d, from %lld to %lld, counts %d, seg %d )\n",
  //    enginenum, start, end, creq, segid );

  if ( creq <= 0 ) return end;

  int64 newend = end;
  int64 range1 = 0;
  int got = 0, got1 = 0, got2 = 0;
  int maxcycle = 0;
  int64 maxtime = 0;

  EVD_PatDebugDataSet *pdds = get_pattern_engine( enginenum );
  local_view_data *locdata = get_local_engine( enginenum );
  if ( pdds && locdata )
    {
      SharedMemory::lock shmLock;

      // handle REALLY bad inputs...
      range1 = pdds->GetMinPeriod(segid) * (creq + 2); // initial ranger
      if ( newend < start || newend == 0 ) // cant you program!
	{
	  newend = start + range1;
	}

      // do an initial try to see how many counts are in this time range
      int pdbr = pdds->GetPatternData ( start, newend );
      got = debugdump_tcount ( enginenum, segid );

      // the 1st pass is successful
      if ( pdbr == EVPD_NoError ) // we need to get this many counts...
	{
	  //  fprintf ( stderr, "pd_model::PS wanted %d, got %d cycles, %s.\n", creq, got, ( got < creq )?"more":"done" );
	  if ( got < creq ) // try 1 ...
	    {
	      //increase end time until we get above the target count number
	      newend += range1;	                              // double end time
	      pdbr = pdds->GetPatternData ( start, newend );  // rekick
	      got1 = debugdump_tcount ( enginenum, segid );   // whats we got ?

	      // fprintf ( stderr, "pd_model::PS wants %d, try1 got %d cycles, %s.\n",
	      //    creq, got1, ( got1 < creq )? "more" : "done" );

	      if ( got1 < creq && pdbr == EVPD_NoError ) // try 2
		{
		  pdds->GetSegBounds (segid, maxcycle, maxtime); // fetch maxes

		  if ( got1 - got < (creq/4) )
		    newend += (maxtime/8); // we didnt add many cycles, go aggressive
		  else
		    newend += range1; // just double it again

		  pdbr = pdds->GetPatternData ( start, newend ); // talk pattern
		  got2 = debugdump_tcount ( enginenum, segid );  // get results

		  // fprintf ( stderr, "pd_model::PS wants %d, try2 got %d scycles, %s.\n",
		  //    creq, got2, ( got2 < creq )? "more" : "done" );

		  if ( got2 < creq && pdbr == EVPD_NoError )
		    {
		      // fallback to entire range here ?

		      newend += (maxtime/4); // 1/4 of the time for the pattern, if this dont do it then, oh my!
		      // fprintf ( stderr, "pd_model::PS fell over at %d of %d counts time %lld\n", got2, creq, newend );
		    }
		}
	    }
	}
    }
  return newend;
}


 // tell EVO_PatternDebug what to collect
void pd_model::pseudo_execute ( int enginenum, int64 start, int64 end, int64 tpp  )
{
  //fprintf ( stderr, "pd_model::pseudo_execute ( %d, %lld, %lld, %lld  )\n", enginenum, start, end, tpp );

  EVD_PatDebugDataSet *pdds = get_pattern_engine( enginenum );
  local_view_data *locdata = get_local_engine( enginenum );
  if ( pdds && locdata )
    {
      char brk_message [128];
      SharedMemory::lock shmLock;
      int pdbr = pdds->GetPatternData ( start, end );
      switch( (evpd_error) pdbr )
	{
	case EVPD_InvalidSegId : UpdateStatus ("Can not get pattern data, Invalid SegId" ); break;
	case EVPD_NoError :
	  {
	    int brknum = EV_CURTP->GetBreakId();
	    if ( brknum >= 0 )
	      sprintf ( brk_message, "Collected Pattern Data for breakpoint %d", brknum );
	    else
	       sprintf ( brk_message, "%s", "Not at a breakpoint" );
	    UpdateStatus (brk_message); //"Get pattern data success." );
	  }
	  break;
	case EVPD_ErrMissingThread :UpdateStatus ("Can not get pattern data, Missing Pattern/Burst" ); break;//AA. SPR148530
	case EVPD_ErrNoSegments :UpdateStatus ("Can not get pattern data, No Segments" ); break;
	case EVPD_ErrPgidReusedOrGroup :UpdateStatus ("Can not get pattern data, Pgid Reused Or Group" ); break;
	case EVPD_ErrNoPins :UpdateStatus ("Can not get pattern data, No Pins" ); break;
	case EVPD_ErrStartOutOfTimeRange :UpdateStatus ("Can not get pattern data, Start Out Of Time Range" ); break;
	case EVPD_ErrEndBeforeStart :UpdateStatus ("Can not get pattern data, End Before Start" ); break;
	case EVPD_ErrNoCycles : UpdateStatus ("Can not get pattern data, No Cycles" ); break;
	case EVPD_ErrNoVectorMap : UpdateStatus ("Can not get pattern data, No VectorMap" ); break;
	case EVPD_ErrMissingPatternLV : UpdateStatus ("Can not get pattern data, Missing PatternLV" ); break;
	case EVPD_ErrBadCpmPattern : UpdateStatus ("Can not get pattern data, Bad Cpm Pattern" ); break;
	case EVPD_ErrMissingLookup : UpdateStatus ("Can not get pattern data, Missing Lookup" ); break;
	case EVPD_ErrCpmDpmLookupProblem : UpdateStatus ("Can not get pattern data, Error Looking up Dpm from Cpm" ); break;
	case EVPD_ErrCpmBadExternalJump : UpdateStatus ("Can not get pattern data, Bad External Jump from Cpm" ); break;
	case EVPD_ErrCpmStackFull : UpdateStatus ("Can not get pattern data, Cpm Stack Full" ); break;
	case EVPD_ErrCpmIndirectJump : UpdateStatus ("Can not get pattern data, Indirect Jump in Cpm Pattern" ); break;
	case EVPD_ErrCpmConditionalJump : UpdateStatus ("Can not get pattern data, Non-Deterministic Conditional Jump in Cpm Pattern" ); break;
	case EVPD_ErrUserReset : UpdateStatus ("Can not get pattern data, User Reset" ); break;
	default:
	  break;
	}

    if ( pdbr == EVPD_NoError ) // we did ok
	{
	  EVD_PatDebugDataSet* patDebugDataSet = get_pattern_engine((enginenum == MAX_SHEET) ? 0 : enginenum);
      EVO_PatSetup*  evoPatSetup = (patDebugDataSet != NULL) ? patDebugDataSet->GetPatSetup() : NULL;
	  SetPinsRatio(patDebugDataSet,evoPatSetup);

	  locdata->zap_timefarms(); // clear global info sources
          locdata->zap_frames (); // clear out for re-framing 10-14-03 VG

	  int numc = 0, srtv = 0;
	  int seg = 0, nseg = pdds->GetNumSlice();
	  int64 segt = 0, segp = 0;
	  int nn=0, ii=0, junk = 0;
	  EVD_SegInfo *iseg = NULL;
	  time_farm *tf = NULL;
	  for ( nn=0; nn<nseg; nn++ )
	    {
	      // fill up the time farms for all segments
	      iseg = pdds->GetSegInfoPtr(nn);
	      if (iseg)
		{
		  tf = locdata->get_timefarm (nn);
		  if ( tf == NULL )
		    tf = locdata->add_timefarm();
		  numc = iseg->GetNumCycles();

		  int maxcycle = 0;
		  int64 maxtime = 0;
		  pdds->GetSegBounds (nn, maxcycle, maxtime);
		  tf->set_max_counts (maxcycle); // 121194
		  tf->set_max_time (maxtime); // 121194

		  tf->set_num (numc); // init time farm
		  tf->declare_times ( start, end, tpp ); // get the big 3
		  tf->set_seg (nn); // how many cycles will we be doing?

          tf->initPinVectors(pdds, nn); // AA.,  init vector part of time farm //1.

		  int32 *counts = iseg->GetCycleCountArray();
		  int64 *times = iseg->GetCycleTimeArray();

		  if ( counts != NULL && times != NULL )
		    {
		      for ( ii=0; ii<numc; ii++)
			{
			  // fprintf ( stderr, "fill timefarm[%d, %d], %d, %ss\n",
			  //    seg, ii,  counts[ii], feng(times[ii]) );
			  tf->set_count ( ii, counts[ii], times[ii], 0 ); // get raw data
			}
            tf->setPinVectors ( counts, times, 0);//AA.//2.
		      tf->compute_values();  // compute integer values

            tf->computePinValues();//AA.//3
		    }
		  // fprintf ( stderr, " timefarm[%d] = %X\n", seg, tf );
		}
	    }

	  // figure out frame times
	  locdata->calc_frames(enginenum, this);

	  // now spread frame information into time farms
	  locdata->tag_time_farm_frames();

	  // overlay converted fail info into time farms
	  decompose_fails(); // locdata->tag_time_farm_fails();

	  // overlay select info ??
	  locdata->tag_time_farm_selects();

      /**/ //AA.
      static int a = 1;
      if(a==1)
      {
         p_head* phead = find_segment_phead( 0, 0);
         if (phead) // hnalband: SPR156425 - added check for "phead".
         {
             set_selected_pin(phead);
             a++;
         }
      }
      /**/
	}
      else /// we hit an error - draw NOTHING
	{
	  //  fprintf ( stderr, "pseudo_execute - we hit an error\n" );
	  //  maximum_time = 0;
	  //  smallest_period = 0;  // we dont need to clear these, they are still valid!
	  int nn = 0, nseg = pdds->GetNumSlice();
	  EVD_SegInfo *iseg = NULL;
	  for ( nn=0; nn<nseg; nn++ ) {
	      iseg = pdds->GetSegInfoPtr(nn);
	      if (iseg) {
		  const char* err_msg = iseg->GetSupplementalErrorString((evpd_error)pdbr);
		  if (err_msg)
		      UpdateStatus (err_msg);
	      }
	  }
	  locdata->zap_timefarms();
	}
      // DebugDump();
    }
  else // we got scuttled...
    {
      UpdateStatus ("Can not debug pattern, failed to get pattern data." );
    }
  /*
  fprintf(stderr, "Measured %smS for pseudo_execute ( %d, %lld, %lld, %lld )\n", feng(milli_secs, 8), enginenum, start, end, tpp );
  */
}

int pd_model::find_segment_pgids ( int segment, int *&pins ) // for fail processing 11-12-04 VG
{
  EVD_SetupDef *usn = get_user_setup(); // use current setup
  if (usn)
    {
      int nn = 0, pp = 0, rp = 0, maxn = usn->NumColumns();
      const EVD_SetupColumn_t *rd_cols = usn->GetColumns();
      const EVD_SetupPinrec_t *cpins = NULL;
      int *ipins = NULL;
      if (rd_cols)
	{
	  for (nn=0; nn<maxn; nn++)
	    {
	      if (rd_cols[nn].Type == EVD_ShowPins && rd_cols[nn].Seg == segment) // found it
		{
		  cpins = rd_cols[nn].PinDef->GetPins();
		  for ( pp=0; pp<rd_cols[nn].PinDef->NumColumns(); pp++) // count the ones we like
		    {
		      if ( !( cpins[pp].Attribute & EVD_AttrHidden ) )
			rp++;
		    }
		  if ( rp > 0 )
		    {
		      ipins = new int[rp]; // make the array to return
		      rp = 0; // reset the counter
		    }
		  for ( pp=0; pp<rd_cols[nn].PinDef->NumColumns(); pp++) // capture the ones we like
		    {
		      if ( !( cpins[pp].Attribute & EVD_AttrHidden ) )
			{
			  ipins[rp] = cpins[pp].Pgid;
			  rp++;
			}
		    }
		  pins = ipins;
		  return rp;
		}
	    }
	}
    }
  return 0; // did nutin
}

p_head* pd_model::find_segment_phead ( int segment, int pI) // AA.
{
  EVD_SetupDef *usn = get_user_setup(); // use current setup
  if (usn)
  {
    int nn = 0, pp = 0, rp = 0, maxn = usn->NumColumns();
    const EVD_SetupColumn_t *rd_cols = usn->GetColumns();
    //const EVD_SetupPinrec_t *cpins = NULL;
    int *ipins = NULL;
    if (rd_cols)
    {
      for (nn=0; nn<maxn; nn++)
      {
        if (rd_cols[nn].Type == EVD_ShowPins && rd_cols[nn].Seg == segment) // found it
        {
          unfolded_pindef * un_pindef = get_fpindef( nn );
          if(un_pindef)
          {
            p_head* ph1 = un_pindef->get_phead( pI );  // look up pin stats
            return ph1;
          }
        }
      }
    }
  }
  return NULL; // did nutin
}

// convert fails from system to local
void pd_model::decompose_fails()
{
  EVO_PatternDebug *pdo = get_patterndebug();
  if ( pdo )
    {
      EVD_SetupDef *us1 = get_user_setup();
      const EVD_FailData *fd1 = pdo->GetFailData();
      if ( us1 && fd1 )
	{
	  ((EVD_FailData*)fd1)->ResetLastFailLoc();// re-initialize last fail loc info
	  us1->MarkError( *fd1 ); // fix the setup, transmit fails
	  us1->ProcessFilter();   // make the changes
	  post_filter(us1);       // fix the fast luts

	  EVD_CycleAndFail *failcycles = NULL;
	  int *segmentpins = NULL;
	  int numcycle = 0, numpin = 0;
	  time_farm *tfn = NULL;
	  int seg = 0, nseg = 0, nn=0, ii=0, ee = 0, emax = MAX_SHEET;

	  EVD_PatDebugDataSet *pdds = NULL;
	  for ( ee=0; ee<emax; ee++ ) // needs to service all engines, they can be looking anywhere
	    {
	      pdds = get_pattern_engine(ee); // gentlemen, start your engines...
	      if (pdds)
		{
		  nseg = pdds->GetNumSlice();
		  for ( nn=0; nn<nseg; nn++ )  // walk the timefarms/segments
		    {
		      tfn = get_seg_timefarm ( ee, nn ); // for view (non)sharing
		      if ( tfn ) // to get cycle start times.
			{
			  numcycle = tfn->get_num();
			  if (numcycle > 0 ) failcycles = new EVD_CycleAndFail[numcycle];
			  for ( ii=0; ii<numcycle; ii++)
			      failcycles[ii].CycleStart = tfn->get_raw_start_time(ii);

			  numpin = find_segment_pgids (nn, segmentpins); // lookup pgids in this segment

			  if ( segmentpins && fd1->DidCycleFail( failcycles, numcycle, segmentpins, numpin ))
			    {
			      for ( ii=0; ii<numcycle; ii++) // tell the timefarms
				if (failcycles[ii].Fail ) tfn->or_flag ( ii, CF_BIT2 ); // tag as failure
			    }
			  if (failcycles) { delete [] failcycles; failcycles = NULL; numcycle = 0; }
			  if (segmentpins) { delete [] segmentpins; segmentpins = NULL; numpin = 0; }
			}
		    }
		}
	    }
	}
    }
}


int64 pd_model::get_min_period()  // start time of captured data
{
  return smallest_period;
}

int64 pd_model::get_min_period_r()  // AA.
{
return smallest_period_r;
}



//AA.
int64 pd_model::GetMaxPinRatioForSeg (int SegId)
{
  SharedMemory::lock shmLock;
  EVD_PatDebugDataSet *pdds = get_pattern_engine(0);
  if(pdds == NULL)
    return 0;

  int num_pins = 0;

  EVD_SegInfo* seg_info = pdds->GetSegInfoPtr(SegId);
  if(seg_info == NULL)
    return 0;

  int iMaxRatio = 1;
  int iRatio = 1;
  int npins;
  const EV_Pgid *booya = pdds->GetDisplayPinList ( SegId, npins);

  for (int pinN = 0; pinN < npins; ++pinN)
  {
    EVD_PinInfo* pin_info = seg_info->GetPinInfoPtr(booya[pinN]);

    //iRatio = pin_info->GetPinDataRatio();
    iRatio = 1;

    if (iRatio > iMaxRatio)
    {
      iMaxRatio = iRatio;
    }
  }
  return iMaxRatio;
}

// moved into timefarm
// int64 pd_model::get_max_time()  // end time of captured data
// {
//   return maximum_time;
// }

void pd_model::set_user_setup( EVD_SetupDef *usx )
{
  us = usx;
}

EVD_SetupDef *pd_model::get_user_setup()
{
  return us;
}

const EVD_SetupDef& pd_model::const_user_setup()  // to make the config call happy.
{
//   if (us == NULL)
//     fprintf (stderr,"...rut row  pd_model::const_user_setup() == NULL \n" );
  return (const EVD_SetupDef&) *us;
}

void pd_model::delete_user_setup()
{
  if ( us ) delete us;
  us = NULL;
  // fprintf ( stderr, "***pd_model::delete_user_setup()\n" );
}

int pd_model::num_segs()
{
  int ee = 0, emax = MAX_SHEET;
  EVD_PatDebugDataSet *pdds = NULL;
  for ( ee=0; ee<emax; ee++ ) // only needs one engine to answer, they all will have the same info
    {
      pdds = get_pattern_engine(ee); // gentlemen, start your engines...
      if ( pdds )
	{
	  SharedMemory::lock shmLock;
	  return pdds->GetNumSlice();
	}
    }
  return 0;
}

int pd_model::seg_valid ( int seg )
{
  if ( seg < 0 ) return False;
  else return True; // how do we check?
}

int pd_model::get_segcount ( int enginenum, int seg, int64 timex )
{
  EVD_PatDebugDataSet *pdds = get_pattern_engine( enginenum ); // gentlemen, start your engines...
  if (seg_valid(seg) && pdds )
    {
      SharedMemory::lock shmLock;
      EVD_SegInfo *segslice = pdds->GetSegInfoPtr(seg);
      if ( segslice)
	{
	  return ( segslice->GetCycleNumber(timex) );
	}
    }
  return TR_NO_INT;
}

int64 pd_model::get_segtime ( int enginenum, int seg, int count )
{
  EVD_PatDebugDataSet *pdds = get_pattern_engine( enginenum ); // gentlemen, start your engines...
  if (seg_valid(seg) && pdds )
    {
      SharedMemory::lock shmLock;
      EVD_SegInfo *segslice = pdds->GetSegInfoPtr(seg);
      if ( segslice)
	{
	  return ( segslice->GetCycleTime (count) );
	}
    }
  return -1; // nope.
}


int pd_model::num_data( int enginenum, int seg ) // 89294 add engine number to fix split updates
{
  static int num = -1;
  if (seg_valid(seg) && pdd)
    {
      SharedMemory::lock shmLock;
      //    num = pdd->GetNumCycles(seg);
      // fprintf ( stderr, "pd_model::num_data (%d) = %d\n", seg,num );
      EVD_PatDebugDataSet *pdds = NULL;
      pdds = get_pattern_engine( enginenum ); // gentlemen, start your engines...
      if( pdds)
	{
	  EVD_SegInfo *iseg = NULL;
	  iseg = pdds->GetSegInfoPtr(seg);
	  if (iseg)
	    num = iseg->GetNumCycles();
	}
    }
  return num;
}

int pd_model::get_index( int enginenum, int seg, int indx )
{
  // fprintf ( stderr, "pd_model:: get_index (%d, %d) ", seg, indx );
  EVD_PatDebugDataSet *pdds = get_pattern_engine(enginenum ); // gentlemen, start your engines...
  if (seg_valid(seg) && pdds )
    {
      SharedMemory::lock shmLock;
      EVD_SegInfo *segslice = pdds->GetSegInfoPtr(seg);
      if ( segslice)
	{
	  int num = segslice->GetNumCycles();
	  if ( indx >= 0 && indx < num )
	    {
	      int *voa = segslice->GetVectorOffsetArray();
	      //   fprintf ( stderr, "array 0x%X, n%d ", voa, num );
	      if ( voa )
		//	if ( voa[indx] )
		  {
		    // fprintf ( stderr, "= %d\n", voa[indx]  );
		    return voa[indx];
		  }
	    }
	}
    }
  // fprintf ( stderr, " bombs out\n", seg, indx );
   return TR_NO_INT;
   // return 0;
}

const char *pd_model::get_tindex( int enginenum, int seg, int ndx )
{
  //  fprintf ( stderr, "pd_model:: get_tindex (%d, %d)\n", seg, ndx );
  static char gindex[32];
  int wti = TR_NO_INT, scannum = -1;
  EVD_PatDebugDataSet *pdds = get_pattern_engine(enginenum ); // gentlemen, start your engines...

  wti = get_index (enginenum, seg, ndx );

  if ( pdds ) // get part for scan data now... 5-27-03 VG
    {
      SharedMemory::lock shmLock;
      EVD_SegInfo *segslice = pdds->GetSegInfoPtr(seg);
      if ( segslice)
	{
	  int num = segslice->GetNumCycles();
	  if ( ndx >= 0 && ndx < num )
	    {
	      int *vsi = segslice->GetScanIndexArray();
	      if ( vsi ) scannum = vsi[ndx];
	    }
	}
    }

  if ( wti != TR_NO_INT )
    {
      if ( scannum != -1 ) sprintf ( gindex, "%d.%d", wti, scannum );
	else sprintf ( gindex, "%d",  wti );
      return ( const char *) gindex;
    }
  return "";
}

int8 pd_model::get_editable( int enginenum, int seg, int ndx )  //89294 7-26-04
{
  EVD_PatDebugDataSet *pdds = get_pattern_engine(enginenum ); // gentlemen, start your engines...
  if (seg_valid(seg) && pdds && ndx >= 0 )
    {
      SharedMemory::lock shmLock;
      EVD_SegInfo *segslice = pdds->GetSegInfoPtr(seg);
      if (segslice)
	{
	  int numc = segslice->GetNumCycles();
	  if ( ndx >= 0 && ndx < numc )
	    {
	      int8 *gcd = segslice->GetEditFlagArray ();
	      if ( gcd )
		return (int8)gcd[ndx];
	    }
	}
    }
  return False;
}



// for easily reporting where you are...

const char *pd_model::get_col_string ( int enginenum, EVD_SetupColTypes col, int seg, int ndx )
{
  switch ( col )
    {
    case EVD_ShowCount: return get_tcount(enginenum, seg, ndx);
    case EVD_ShowVector: return get_tindex (enginenum, seg, ndx );
    case EVD_ShowEVOLine: return get_evonum(enginenum, seg, ndx);
    case EVD_ShowLabel: return get_label(enginenum, seg, ndx) ;
      // case EVD_ShowPins: return  (enginenum, seg, ndx);
    case EVD_ShowWFTRef: return get_wft(enginenum, seg, ndx);
    case EVD_ShowUInst: return get_ucode(enginenum, seg, ndx);
    case EVD_ShowEvent: return get_event(enginenum, seg, ndx);
    case EVD_ShowComment: return get_comment(enginenum, seg, ndx);
    case EVD_ShowPeriod: return get_tperiod(enginenum, seg, ndx);
    case EVD_ShowPatName: return get_patname(enginenum, seg, ndx);
    case EVD_ShowCTime: return get_ctime( enginenum, seg, ndx); //89294
    case EVD_ShowPinRefs: return get_dsp( enginenum, seg, ndx); //89294
    }

  return "";
}

// construct to deliver the dsp string
const char *pd_model::get_dsp( int enginenum, int seg, int ndx ) //117266 2007-11-14 MEM
{
  static char dspString[1024];
  EVD_PatDebugDataSet *pdds = get_pattern_engine(enginenum );
  if (seg_valid(seg) && pdds && ndx >= 0 )
  {
    int num = num_data (enginenum,seg);
    if ( ndx >= 0 && ndx < num )
	  {
  	  SharedMemory::lock shmLock;
  	  EVD_SegInfo *segslice = pdds->GetSegInfoPtr(seg);
  	  if (segslice)
	    {
	      int numc = segslice->GetNumCycles();
	      if ( ndx >= 0 && ndx < numc )
		    {
     		   memset( dspString, 0, sizeof(dspString));
    		  // build string
    		  int dsp = 0, ndsp = segslice->GetNumPinRefs(); // what we got?
    		  int8 *dsp_data = NULL;
     		  for ( dsp=0; dsp<ndsp; dsp++)
		      {
		        dsp_data = segslice->GetPinRefInstrData (dsp); // fetch trig array
            //  The codes are 0=No Instr, 1=Start, 2=Next, 3=Hold, 4=Incr.
		        if ( dsp_data ) // unpack
			      {
			        if ( dsp_data[ndx] == 0 ) //  not-editable/no instrument
			        {
			          strcat ( dspString, " " );
			        }
			        if ( dsp_data[ndx] == 1 ) // Start
			        {
			          strcat ( dspString, "S" );
			        }
			        if ( dsp_data[ndx] == 2 ) // Next
			        {
			          strcat ( dspString, "N" );
			        }
			        else if ( dsp_data[ndx] == 3 ) // Hold
			        {
			          strcat ( dspString, "H" );
			        }
			        else if ( dsp_data[ndx] == 4 ) // Incr
  			      {
  				      strcat ( dspString, "I" );
  			      }
			        else if ( dsp_data[ndx] == 5 ) // Begin
			        {
			          strcat ( dspString, "B" );
			        }
			        else if ( dsp_data[ndx] == 6 ) // End
			        {
			          strcat ( dspString, "E" );
			        }
			        else if ( dsp_data[ndx] ==  7) // Align
			        {
			          strcat ( dspString, "A" );
			        }
			      }
		      }

		      return (const char*)dspString;
		    }
	    }
	  }
  }
  return "";

}


// construct to deliver the cumulative time string
const char *pd_model::get_ctime( int enginenum, int seg, int ndx ) //89294, 7-16-04 VG
{
  static char ctime[32];
  memset( ctime, 0, sizeof(ctime));
  EVO_PatternDebug *pdo = get_patterndebug();
  time_farm *tfx = get_seg_timefarm( enginenum, seg );
  if ( tfx && pdo )
    {
      int64 teh_time = tfx->get_raw_start_time(ndx); // look up time
      sprintf (ctime, "%sS", feng ( pdo->TicksToTime (teh_time)) ); // convert to string form
    }
  return (const char *)ctime; //and send it home.
}

const char *pd_model::get_ctime_pin( int enginenum, int seg, int pinN, int ndx_p ) //AA.
{
  static char ctime[32];
  memset( ctime, 0, sizeof(ctime));
  EVO_PatternDebug *pdo = get_patterndebug();
  time_farm *tfx = get_seg_timefarm( enginenum, seg );
  if ( tfx && pdo )
  {
    int64 teh_time = tfx->get_raw_pin_start_time( pinN, ndx_p );//AA.
    //int64 teh_time = tfx->get_raw_start_time(ndx_p); // look up time
    sprintf (ctime, "%sS", feng ( pdo->TicksToTime (teh_time)) ); // convert to string form
  }
  return(const char *)ctime; //and send it home.
}

// construct to deliver the cumulative time string
// for vector view...
const char *pd_model::get_vtime( int enginenum, int segid, int ndx )
{
  int64 mytime = 0;
  static char vtime[32];
  memset( vtime, 0, sizeof(vtime));

  EVD_PatDebugDataSet *pdds = get_pattern_engine(enginenum); // gentlemen, start your engines...
  if (seg_valid(segid) && pdds )
    {
      SharedMemory::lock shmLock;
      EVD_SegInfo *segslice = pdds->GetSegInfoPtr(segid);
      if (segslice)
	{
	  int gcount = 0, numc = segslice->GetNumCycles();
	  if ( ndx < numc )
	    {
	      int *gcd = segslice->GetCycleCountArray ();
 	      if ( gcd )
		{
		  mytime = segslice->GetCycleTime( gcd[ndx] );
		}
	    }
	}
      EVO_PatternDebug *pdo = get_patterndebug();
      if ( pdo )
	{
	  sprintf (vtime, "%sS", feng ( pdo->TicksToTime (mytime)) ); // convert to string form
	}
    }
  return (const char *)vtime; //and send it home.
}



int pd_model::debugdump_tcount ( int enginenum, int segid )
{
  static int gnc = 0;
  EVD_PatDebugDataSet *pdds = get_pattern_engine(enginenum ); // gentlemen, start your engines...
  if (seg_valid(segid) && pdds )
    {
      SharedMemory::lock shmLock;
      EVD_SegInfo *segslice = pdds->GetSegInfoPtr(segid);
      if (segslice)
	{
	  int ndx = 0, numc = segslice->GetNumCycles();
	  gnc = numc;
	} else gnc = -1;
    } else gnc = -1;

  //  fprintf ( stderr, "pd_model::debugdump_tcount (%d, %d) cycles = %d\n", enginenum, segid, gnc );

  return gnc;
}


const char *pd_model::get_tcount( int enginenum, int seg, int ndx )
{
  //  fprintf ( stderr, "pd_model::get_count (%d, %d)\n", seg, ndx );
  static char gcount[16];
  EVD_PatDebugDataSet *pdds = get_pattern_engine(enginenum ); // gentlemen, start your engines...
  if (seg_valid(seg) && pdds && ndx >= 0 )
    {
      SharedMemory::lock shmLock;
      EVD_SegInfo *segslice = pdds->GetSegInfoPtr(seg);
      if (segslice)
	{
	  int numc = segslice->GetNumCycles();
	  if ( ndx >= 0 && ndx < numc )
	    {
	      int *gcd = segslice->GetCycleCountArray ();
 	      if ( gcd )
		{
		  sprintf ( gcount, "%d", gcd[ndx] );
		  return (const char*)gcount;
		}
	    }
	}
    }
  return "";
}

const char *pd_model::get_tcount_pin( int enginenum, int seg, int pinN, int ndx_p ) //AA.
{
  static char gpcount[16];
  EVO_PatternDebug *pdo = get_patterndebug();
  time_farm *tfx = get_seg_timefarm( enginenum, seg );
  if ( tfx && pdo )
  {
    int count = tfx->get_pin_count(pinN, ndx_p);//AA.
    sprintf ( gpcount, "%d", count );
    return(const char*)gpcount;
  }
  return "";
}

const char *pd_model::get_evonum( int enginenum, int seg, int ndx)
{
  static char gcount[16];
  EVD_PatDebugDataSet *pdds = get_pattern_engine(enginenum ); // gentlemen, start your engines...
  if (seg_valid(seg) && pdds && ndx >= 0 )
    {
      SharedMemory::lock shmLock;
      EVD_SegInfo *segslice = pdds->GetSegInfoPtr(seg);
      if (segslice)
	{
	  int numc = segslice->GetNumCycles();
	  if ( ndx >= 0 && ndx < numc )
	    {
	      int *gcd = segslice->GetEvoLineArray();
 	      if ( gcd )
		{
		  sprintf ( gcount, "%d", gcd[ndx] );
		  return (const char*)gcount;
		}
	    }
	}
    }
  return "";
}

const char *pd_model::get_patname( int enginenum, int seg, int ndx )
{
  EVD_PatDebugDataSet *pdds = get_pattern_engine(enginenum ); // gentlemen, start your engines...
  if (seg_valid(seg) && pdds && ndx >= 0 )
    {
      int num = num_data (enginenum,seg);
      if ( ndx >= 0 && ndx < num )
	{
	  SharedMemory::lock shmLock;
	  EVD_SegInfo *segslice = pdds->GetSegInfoPtr(seg);
	  if (segslice)
	    {
	      int numc = segslice->GetNumCycles();
	      if ( ndx >= 0 && ndx < numc )
		{
		  const char **gpd = segslice->GetPatternNameArray();
		  if ( gpd )
		    if ( gpd[ndx] )
		      return gpd[ndx];
		}
	    }
	}
    }
  return "";
}


int64 pd_model::get_time( int enginenum, int seg, int ndx ) // returns cumulative time for start of cycle
{
  //fprintf ( stderr, "pd_model::get_time(%d, %d)\n", seg, ndx );
  // count it up!
  EVD_PatDebugDataSet *pdds = get_pattern_engine(enginenum ); // gentlemen, start your engines...
  if (seg_valid(seg) && pdds && ndx >= 0 )
    {
      int num = num_data (enginenum,seg);
      if ( ndx >= 0 && ndx < num )
	{
	  SharedMemory::lock shmLock;
	  EVD_SegInfo *segslice = pdds->GetSegInfoPtr(seg);
	  if (segslice)
	    {
	      int numc = segslice->GetNumCycles();
	      if ( ndx >= 0 && ndx <  numc )
		{
		  int64 *gtd = segslice->GetCycleTimeArray();
		  if ( gtd )
		    //	if ( gtd[ndx] )
		    return gtd[ndx];
		}
	    }
	}
    }
  return 0;
   // return  0.0;
}

int64 pd_model::get_period( int enginenum, int seg, int ndx )
{
  //  fprintf ( stderr, "pd_model::get_period (%d, %d)\n", seg, ndx );
  EVD_PatDebugDataSet *pdds = get_pattern_engine(enginenum ); // gentlemen, start your engines...
  if (seg_valid(seg) && pdds && ndx >= 0 )
    {
      int num = num_data (enginenum,seg);
      if ( ndx >= 0 && ndx < num )
	{
	  SharedMemory::lock shmLock;
	  EVD_SegInfo *segslice = pdds->GetSegInfoPtr(seg);
	  if (segslice)
	    {
	      int numc = segslice->GetNumCycles();
	      if ( ndx >= 0 && ndx <  numc )
		{
		  int64 *gpd = segslice->GetVectorPeriodArray();
		  if ( gpd )
		    return gpd[ndx];
		}
	    }
	}
    }
  return 0;
}

const char *pd_model::get_tperiod( int enginenum, int seg, int ndx )
{
  // fprintf ( stderr, "pd_model::get_tperiod (%d, %d)\n", seg, ndx );
  static char gper[64];
  int64 wtd = 0;
  EVO_PatternDebug *pdo = get_patterndebug();
  wtd = get_period (enginenum, seg, ndx );
  if ( wtd != 0 && pdo )
    {
      sprintf ( gper, "%ss", feng ( pdo->TicksToTime(wtd) ) );
      return ( const char *)gper;
    }
  return "";
}

const char *pd_model::get_tperiod_ratio( int enginenum, int seg, int ndx, int ratio ) //AA.
{
  // fprintf ( stderr, "pd_model::get_tperiod (%d, %d)\n", seg, ndx );
  static char gper[64];
  int64 wtd = 0;
  EVO_PatternDebug *pdo = get_patterndebug();
  wtd = get_period (enginenum, seg, ndx );
  wtd/=ratio;//AA.
  if ( wtd != 0 && pdo )
  {
    sprintf ( gper, "%ss", feng ( pdo->TicksToTime(wtd) ) );
    return( const char *)gper;
  }
  return "";
}

const char *pd_model::get_label( int enginenum, int seg, int ndx )
{
  // fprintf ( stderr, "pd_model::get_label (%d, %d)\n", seg, ndx );
  EVD_PatDebugDataSet *pdds = get_pattern_engine(enginenum ); // gentlemen, start your engines...
  if (seg_valid(seg) && pdds && ndx >= 0 )
    {
      int num = num_data (enginenum,seg);
      if ( ndx >= 0 && ndx < num )
	{
	  SharedMemory::lock shmLock;
	  EVD_SegInfo *segslice = pdds->GetSegInfoPtr(seg);
	  if (segslice)
	    {
	      int numc = segslice->GetNumCycles();
	      if ( ndx >= 0 && ndx <  numc )
		{
		  const char **gld = segslice->GetLabelData();
		  if ( gld )
		    if ( gld[ndx] )
		      return gld[ndx];
		}
	    }
	}
    }
  return "";
}

EVD_SegInfo *pd_model::get_seginfo (int enginenum, int seg )
{
  EVD_PatDebugDataSet *pdds = get_pattern_engine(enginenum ); // gentlemen, start your engines...
  if (seg_valid(seg) && pdds )
    {
      return ( pdds->GetSegInfoPtr(seg));
    }
  return NULL;
}

EVD_PinInfo *pd_model::get_pininfo (int enginenum, int seg, int pgid )
{
  EVD_PatDebugDataSet *pdds = get_pattern_engine(enginenum ); // gentlemen, start your engines...
  if (seg_valid(seg) && pdds )
    {
      const EVD_SetupPinrec_t *pins= NULL;
      EVD_PinInfo *pinslice = NULL;
      EVD_SegInfo *segslice = pdds->GetSegInfoPtr(seg);
      if ( segslice )
	{
	  pinslice = segslice->GetPinInfoPtr( EV_Pgid(pgid) );
	  return( pinslice );
	}
    }
  return NULL;
}


char *pd_model::get_bus ( int enginenum, int seg, int ndx,
			  const EVD_SetupPinrec_t* pinrec, int npins )
{
  EVD_PatDebugDataSet *pdds = get_pattern_engine(enginenum );
  if (seg_valid(seg) && pdds && ndx >= 0 && pinrec )
    {
      int num = num_data (enginenum,seg);
      if ( ndx >= 0 && ndx < num )
	{
	  SharedMemory::lock shmLock;
	  EVD_SegInfo *segslice = pdds->GetSegInfoPtr(seg);
	  if (segslice)
	    {
	      int numc = segslice->GetNumCycles();
	      if ( ndx >= 0 && ndx < numc )
		{
		  static char retstr[128];
		  int nn=0, back = 0;
		  char *got = segslice->GetBusCharData ( pinrec, npins, back );
		  for (nn=0; nn<128; nn++) retstr[nn] = '\0'; // clear
		  if ( got ) // fix crashy 7-1-04 VG
		    for (nn=0; nn<back; nn++)
		      retstr[nn] = got[(ndx*back)+nn]; // get what we need back
// 		  fprintf ( stderr, "pd_model::get_bus (%d,%d,%d, %X, %d) = %s, %d %s\n",
// 			  enginenum, seg, ndx, pinrec, npins,
// 			    got?got:"NULL", back , retstr);
 		  return ( (char *)retstr );
		}
	    }
	}
    }
  return NULL;
}


// returns char(s) for a column in the unfolded_pindef,
// we are assuming that this is an individual pin, not a bus.
const char *pd_model::get_uc_vector( int enginenum, int col, int ndx, int pin_col )
{
  static char pseudo_alias[16]; // if its bigger than this, weve got problems.
  int nn = 0, seg = 0;
  SharedMemory::lock shmLock;
  const char* pdat = NULL;
  p_head *ourpin = NULL;
  EVD_PinInfo *pinslice = NULL;
  EVD_SegInfo *segslice = NULL;
  EVD_PatDebugDataSet *pdds = get_pattern_engine( enginenum ); // gentlemen, start your engines...
  unfolded_pindef *upc = get_fpindef ( col ); // and find out how the pins are arranged

  for ( nn=0; nn<16; nn++ )
    pseudo_alias[nn] = '\0'; // clear string

  if ( upc && pdds && ndx >= 0 ) // are we qualified?
    {
      ourpin = upc->get_phead(pin_col);
      if (ourpin)
	{
	  seg = ourpin->get_seg();
	  segslice = pdds->GetSegInfoPtr(seg);
	  if ( segslice )
	    {
	      pinslice = segslice->GetPinInfoPtr( EV_Pgid(ourpin->get_pgid()) );
	      if ( pinslice )
		{
		  pdat = pinslice->GetPinData(); // this returns RELATIVE indexes!!!!
		  if (pdat)
		    {
 		      if (pdat[ndx])
			pseudo_alias[0] = pdat[ndx]; // bingo.
		      else
			{
// 			  fprintf ( stderr, "get_uc_vector(%d,%d,%d,%d) pdat = `%s`, pdat[%d] = %d\n",
// 				    enginenum, col, ndx, pin_col, pdat,ndx, pdat[ndx] );
			  pseudo_alias[0] = ' '; // we failed to get data
			}
		    } // else bad pindata
		} // get pinslice
	    } // get segslice
	} // get our upc pin
    }// get upc and pds
  return pseudo_alias; // give it up
}

// retrieve pin background color data for each cycle
// color data members of EVD_PatSource enum 117844
int pd_model::get_uc_bcolor( int enginenum, int col, int ndx, int pin_col )
{
  int nn = 0, seg = 0;
  SharedMemory::lock shmLock;
  int *pdat = NULL;
  int got_color = 0;
  p_head *ourpin = NULL;
  EVD_PinInfo *pinslice = NULL;
  EVD_SegInfo *segslice = NULL;
  EVD_PatDebugDataSet *pdds = get_pattern_engine( enginenum ); // gentlemen, start your engines...
  unfolded_pindef *upc = get_fpindef ( col ); // and find out how the pins are arranged

  if ( upc && pdds && ndx >= 0 ) // are we qualified?
    {
      ourpin = upc->get_phead(pin_col);
      if (ourpin)
	{
	  seg = ourpin->get_seg();
	  segslice = pdds->GetSegInfoPtr(seg);
	  if ( segslice )
	    {
	      pinslice = segslice->GetPinInfoPtr( EV_Pgid(ourpin->get_pgid()) );
	      if ( pinslice )
		{
		  pdat = pinslice->GetPinBkColorData(); // this returns RELATIVE indexes!!!!
		  if (pdat)
		    {
 		      if (pdat[ndx])
			 got_color = pdat[ndx]; // bingo.
		    } // else bad pindata
		} // get pinslice
	    } // get segslice
	} // get our upc pin
    }// get upc and pds

  if ( got_color == 1 ) got_color = 27; // warp it
  else if ( got_color == 2 ) got_color = 29; // warp it
  TR_DEBUG5 (LWF_TOOL, BIT_17, 0, "pd_model::get_uc_bcolor( %d,%d,%d,%d) = %d",
	     enginenum, col, ndx, pin_col, got_color );
  return got_color; // give it up
}


const char *pd_model::get_wft( int enginenum, int seg, int ndx )
{
  EVD_PatDebugDataSet *pdds = get_pattern_engine(enginenum ); // gentlemen, start your engines...
  if (seg_valid(seg) && pdds && ndx >= 0 )
    {
      int num = num_data (enginenum,seg);
      if ( ndx >= 0 && ndx < num )
	{
	  SharedMemory::lock shmLock;
	  EVD_SegInfo *segslice = pdds->GetSegInfoPtr(seg);
	  if (segslice)
	    {
	      int numc = segslice->GetNumCycles();
	      if ( ndx >= 0 && ndx <  numc )
		{
		  const char **gwd = segslice->GetWFRefData ();
		  if ( gwd )
		    if( gwd[ndx] )
		      return gwd[ndx];
		}
	    }
	}
    }
  return "";
}

const char *pd_model::get_ucode( int enginenum, int seg, int ndx )
{
  // fprintf ( stderr, "pd_model::get_ucode(%d, %d)\n", seg, ndx );
  EVD_PatDebugDataSet *pdds = get_pattern_engine(enginenum ); // gentlemen, start your engines...
  if (seg_valid(seg) && pdds && ndx >= 0 )
    {
      int num = num_data (enginenum,seg);
      if ( ndx >= 0 && ndx < num )
	{
	  SharedMemory::lock shmLock;
	  EVD_SegInfo *segslice = pdds->GetSegInfoPtr(seg);
	  if (segslice)
	    {
	      int numc = segslice->GetNumCycles();
	      if ( ndx >= 0 && ndx <  numc )
		{
		  const char **gud = segslice->GetMicroInstrData ();
		  if ( gud )
		    if ( gud[ndx] )
		      return gud[ndx];
		}
	    }
	}
    }
  return "";
}

const char *pd_model::get_event( int enginenum, int seg, int ndx )
{
  static char event_str[1024];
  EVD_PatDebugDataSet *pdds = get_pattern_engine(enginenum );
  if (seg_valid(seg) && pdds && ndx >= 0 )
    {
      int num = num_data (enginenum,seg);
      if ( ndx >= 0 && ndx < num )
	{
	  SharedMemory::lock shmLock;
	  EVD_SegInfo *segslice = pdds->GetSegInfoPtr(seg);
	  if (segslice)
	    {
	      int numc = segslice->GetNumCycles();
	      if ( ndx >= 0 && ndx < numc )
		{
 		   memset( event_str, 0, sizeof(event_str));
		  // build string
		  int trigger = 0, ntrig = segslice->GetNumTriggers(); // what we got?
		  int8 *trig_data = NULL;
 		  for ( trigger=0; trigger<ntrig; trigger++)
		    {
		      trig_data = segslice->GetTrigData (trigger); // fetch trig array
  // values : 0 not-editable; 1 = No Trigger; 2 = Trigger; 3 = trigger_init.
  // cant tell the difference between non-editable and no trigger really. two things that arent there...
		      if ( trig_data ) // unpack
			{
			  if ( trig_data[ndx] == 0 ) //  not-editable
			    {
			       strcat ( event_str, " " );
			       // if ( trigger<ntrig-1) strcat ( event_str, "," );
			    }
			  if ( trig_data[ndx] == 1 ) // No Trigger
			    {
			      strcat ( event_str, " " );
			      //  if ( trigger<ntrig-1) strcat ( event_str, "," );
			    }
			  if ( trig_data[ndx] == 2 ) // Trigger
			    {
			      strcat ( event_str, "T" );
			      // strcat ( event_str, "TRIG" );
			      // if ( trigger<ntrig-1) strcat ( event_str, "," );
			    }
			  else if ( trig_data[ndx] == 3 ) // trigger_init
			    {
			      strcat ( event_str, "I" );
			      // strcat ( event_str, "INIT" );
			      // if ( trigger<ntrig-1) strcat ( event_str, "," );
			    }
			}
		    }

		  return (const char*)event_str;
		}
	    }
	}
    }
  return "";
}

// returns char(s) for a column in the unfolded_pindef,
// we are assuming that this is an individual pin, not a bus.
const char *pd_model::get_uc_event( int enginenum, int iseg, int ndx, int triggernum )
{
  static char pseudo_alias[2]; // if its bigger than this, weve got problems.
  SharedMemory::lock shmLock;

  pseudo_alias[0] = '\0';
  pseudo_alias[1] = '\0';

  EVD_PatDebugDataSet *pdds = get_pattern_engine(enginenum);
  if (seg_valid(iseg) && pdds && ndx >= 0 )
    {
      int num = num_data (enginenum, iseg);
      if ( ndx >= 0 && ndx < num )
	{
	  SharedMemory::lock shmLock;
	  EVD_SegInfo *segslice = pdds->GetSegInfoPtr(iseg);
	  if (segslice)
	    {
	      int numc = segslice->GetNumCycles();
	      if ( ndx >= 0 && ndx < numc )
		{
 		  int8 *trig_data = segslice->GetTrigData (triggernum); // fetch trig array
		  if ( trig_data )
		    {
		      if ( trig_data[ndx] == 0 ) //  not-editable
			pseudo_alias[0] = ' ';
		      else if ( trig_data[ndx] == 1 ) // No Trigger
			pseudo_alias[0] = ' ';
		      else if ( trig_data[ndx] == 2 ) // Trigger
			pseudo_alias[0] = 'T';
		      else if ( trig_data[ndx] == 3 ) // Init
			pseudo_alias[0] = 'R';
		    }
		}
	    }
	}
    }

  //  pseudo_alias[0] = 'a'+ triggernum;  // fake it until some data shows up....

  return (char*) pseudo_alias; // give it up
}


// returns char(s) for a column in the unfolded_pindef,
// we are assuming that this is an individual pin, not a bus.
const char *pd_model::get_uc_dsp( int enginenum, int iseg, int ndx, int dspnum )
{
  static char pseudo_alias[2]; // if its bigger than this, weve got problems.
  SharedMemory::lock shmLock;

  pseudo_alias[0] = '\0';
  pseudo_alias[1] = '\0';

  EVD_PatDebugDataSet *pdds = get_pattern_engine(enginenum);
  if (seg_valid(iseg) && pdds && ndx >= 0 )
  {
    int num = num_data (enginenum, iseg);
    if ( ndx >= 0 && ndx < num )
	  {
  	  SharedMemory::lock shmLock;
  	  EVD_SegInfo *segslice = pdds->GetSegInfoPtr(iseg);
  	  if (segslice)
	    {
	      int numc = segslice->GetNumCycles();
	      if ( ndx >= 0 && ndx < numc )
		    {
     		  int8 *dsp_data = segslice->GetPinRefInstrData (dspnum); // fetch dsp array
          // The codes are 0=No Instr, 1=Start, 2=Next, 3=Hold, 4=Incr, 5=Begin, 6=End, 7=Align.
		      if ( dsp_data )
		      {
		        if ( dsp_data[ndx] == 0 ) //  not-editable/No Instru
			        pseudo_alias[0] = ' ';
		        else if ( dsp_data[ndx] == 1 ) // Start
			        pseudo_alias[0] = 'S';
		        else if ( dsp_data[ndx] == 2 ) // Next
			        pseudo_alias[0] = 'N';
		        else if ( dsp_data[ndx] == 3 ) // Hold
			        pseudo_alias[0] = 'H';
            else if ( dsp_data[ndx] == 4 ) // Incr
              pseudo_alias[0] = 'I';
		        else if ( dsp_data[ndx] == 5 ) // Begin
			        pseudo_alias[0] = 'B';
		        else if ( dsp_data[ndx] == 6 ) // End
			        pseudo_alias[0] = 'E';
                        else if ( dsp_data[ndx] == 7 ) // End
                                pseudo_alias[0] = 'A';
          }
		    }
	    }
	  }
  }

  //  pseudo_alias[0] = 'a'+ triggernum;  // fake it until some data shows up....

  return (char*) pseudo_alias; // give it up
}

const char *pd_model::get_comment( int enginenum, int seg, int ndx )
{
  //fprintf ( stderr, "pd_model::get_comment (%d, %d)\n", seg, ndx );
  EVD_PatDebugDataSet *pdds = get_pattern_engine(enginenum ); // gentlemen, start your engines...
  if (seg_valid(seg) && pdds && ndx >= 0 )
    {
      int num = num_data (enginenum,seg);
      if ( ndx >= 0 && ndx < num )
	{
	  SharedMemory::lock shmLock;
	  EVD_SegInfo *segslice = pdds->GetSegInfoPtr(seg);
	  if (segslice)
	    {
	      int numc = segslice->GetNumCycles();
	      if ( ndx >= 0 && ndx <  numc )
		{
		  const char **gud = segslice->GetCommentData ();
		  if ( gud )
		    if (gud[ndx])
		      return gud[ndx];
		}
	    }
	}
    }
  return "";
}

void pd_model::DebugDump()
{
  SharedMemory::lock shmLock;
  fprintf ( stderr, "pd_model::DebugDump() 0x%tX \n", (uintptr_t)this );//32_to_64 porting

  if (pdd)  pdd->DebugDump();
  else fprintf ( stderr, "PatternDebug object is NULL \n" );

  if ( us )
    us->DebugDump();

  edit_point.DebugDump();

  int ee = 0, nn= 0, num = 0;

  unfolded_pindef *upc = NULL;
  for ( ee=0; ee<MAX_FCOL; ee++)
    {
      upc = get_fpindef(ee);
      if ( upc ) upc->DebugDump();
    }

  int ss = 0, ns = num_segs();
  fprintf ( stderr, "\tsegments = %d\n", ns );
  for ( ee = 0; ee<MAX_SHEET; ee++ )
    {
      if ( datafarm[ee] )
	for ( ss = 0; ss<ns; ss++ )
	  {
	    fprintf ( stderr, "\t instance %d, segment %d num_data = %d\n", ee, ss, num_data(ee,ss));
	    num = num_data(ee,0);
	    for ( nn=0; nn<num; nn++ )
	      {
		fprintf ( stderr, "[%3d] = %3d,", nn, get_index (ee,ss,nn) );
		fprintf ( stderr, "\t%4s,", get_tcount (ee,ss,nn)?get_tcount (ee,ss,nn) :"NULL"  );
		fprintf ( stderr, "\t%4s,", get_tindex (ee,ss,nn)?get_tindex (ee,ss,nn) :"NULL" );
		fprintf ( stderr, "\t%6s,", get_tperiod (ee,ss,nn)?get_tperiod (ee,ss,nn) :"NULL"  );
		fprintf ( stderr, "\t%6s,", get_label (ee,ss,nn)?get_label (ee,ss,nn) :"NULL"  );
		fprintf ( stderr, "\t%6s,", get_wft (ee,ss,nn)?get_wft (ee,ss,nn) :"NULL"  );
		fprintf ( stderr, "\t%6s,", get_ucode (ee,0,nn)?get_ucode (ee,0,nn) :"NULL"  );
		fprintf ( stderr, "\t%4s,", get_evonum (ee,ss,nn)?get_evonum (ee,ss,nn) :"NULL"  );
		fprintf ( stderr, "\t%4s,", get_patname (ee,ss,nn)?get_patname (ee,ss,nn) :"NULL"  );
		fprintf ( stderr, "\t%sS,", feng( get_time (ee,ss,nn)) );
		fprintf ( stderr, "\t%sS,", feng( get_period (ee,ss,nn)));
		fprintf ( stderr, "\t%" __PRI64_PREFIX "d, ", get_period (ee,ss,nn) );//32_to_64_porting
		//  fprintf ( stderr, "\t%s \n", get_vector (ee,ss,nn,0)?get_vector (ee,ss,nn,0) :"NULL"  );
		fprintf ( stderr, "\n" );
	      }
	  }
      if (localfarm[ee])
	localfarm[ee]->DebugDump();
    }


  if (selects)  // array of selected things
    {
      xselect* x1 = NULL;
      ns =  selects->num_selects();
      fprintf ( stderr, "selects (%d)\n", ns );
      for ( nn=0; nn<ns; nn++)
	{
	  x1= selects->get_xselect(nn);
	  if (x1)
	    {
	      x1->DebugDump();
	    }
	}
    }

  if ( fails ) // array of failing things
    {
      xselect* f1 = NULL;
      ns = fails->num_selects();
      fprintf ( stderr, "fails (%d)\n", ns );
      for ( nn=0; nn<ns; nn++)
	{
	  f1=  fails->get_xselect(nn);
	  if (f1)
	    {
	      f1->DebugDump();
	    }
	}
    }
}



int pd_model::select_pgid ( int pgid_num, int64 cycle )  // tag a pin
{
  xselect *epoint = NULL;
  EVD_SetupDef *setup = get_user_setup();
  epoint = get_edit_point();
  if ( setup && epoint )
    {
      int colx = 0, cnum = setup->NumColumns(); // seach viewed cols
      int pp = 0, pmax = 0, nn = 0, nmax = 0;
      unfolded_pindef *upn = NULL;
      p_head *phx = NULL;
      int count = 1; // convert cycle time into count...

      for ( colx = 0; colx<cnum; colx++)
	{
	  upn = get_fpindef ( colx );  // what the unfolded EVD_SetupPinDef looks like
	  if ( upn ) // we will only have cols that are pin cols in this data structure
	    {
	      pmax = upn->get_num(); // how wide is the unfolded setup
	      for ( pp=0; pp<pmax; pp++)
		{
		  phx = upn->get_phead(pp); // get a position in the unfolded setup
		  if (phx)
		    {
		      if ( phx->get_type() == 'p' ) // its a pin
			{
			  if ( phx->get_pgid() == pgid_num ) // is it our pgid
			    {
			      if (epoint)
				{
				  count = get_segcount ( 0, phx->get_seg(), cycle );
				  epoint->set_fail_ccpp ( colx,             // column
							  count,            // cycle time
							  pp,               // ufpd position
							  phx->get_pgid(),  // pid
							  phx->get_seg() ); // seg
				  //epoint->DebugDump();
				  return -1;
				}
 			    }
			}
		      else if ( phx->get_type() == 'b' ) // need to look into bus ?
			{
			  nmax = phx->get_bus_npins(); // a bus will have the pins inline
			  for ( nn=0; nn<nmax; nn++ )
			    {
			      if ( phx->get_bus_pgid(nn) == pgid_num ) // our pgid
				{
				  if (epoint)
				    {
				      count = get_segcount ( 0, phx->get_seg(), cycle );
				      epoint->set_fail_ccpp ( colx,             // column
							      count,            // cycle time
							      pp + nn/4,        // ufpd position
							      phx->get_bus_pgid(0), // pgid
							      phx->get_seg() ); // seg
 				      return -1;
				    }
				}
			    }
			}
		    }
		}
	    }
	}
      reset_edit_point(); // not found, clear it?
    }
  return pgid_num;
}

void pd_model::clear_fails()
{
  clear_pgid_fails(); // faster lookup of pgid fails
  fails->Zap();
}

EVD_SetupColTypes cstring_tocol ( char *strx ) // conversion str
{
  int count = 1;
  if ( strx == NULL )  return EVD_NoColumnType;
  while ( count < (int)EVD_MaxSetupType )
  {
    if (strcmp ( strx, EVD_SetupColTypesToName( (EVD_SetupColTypes)count )) == 0 )
      return (EVD_SetupColTypes)count;

    count++;
  }
  return EVD_NoColumnType;
}

void pd_model::change_setup_map ( char_list_xt *clx )  // change composition of default cols in setup
{
  if ( clx == NULL ) return;

  // get charlistxt, walk it
  int cc = 0, cmax = MAX_SCOL;
  for ( cc=0; cc<cmax; cc++)
    default_setup_map[cc] = EVD_NoColumnType; // clear list

  cmax = clx->list_length(); // do inputs
  if ( cmax >= MAX_SCOL )
    cmax = MAX_SCOL;
  for ( cc=0; cc<cmax; cc++)
    default_setup_map[cc] = cstring_tocol ( clx->get_entry(cc) ); // fill list
}


unfolded_pindef *pd_model::get_fpindef ( int col )  // what the unfolded EVD_SetupPinDef looks like
{
  if ( col >= 0 && col < MAX_FCOL )
    return pindef_map[col];

  return NULL;
}

//  unfolded_pindef *pindef_map[MAX_FCOL]; // unfolded EVD_SetupPinDef for columns
void pd_model::post_filter( EVD_SetupDef *setupx )  // recreate fast pin luts
{

  int nn = 0, nmax = MAX_FCOL;
  for ( nn=0; nn<nmax; nn++) // grt rid of old ones
    {
      if ( pindef_map[nn] ) delete pindef_map[nn];
      pindef_map[nn] = NULL;
    }

  const EVD_SetupColumn_t *cdn = NULL;
  // lookup col from passed in setup object
  if ( setupx )
    {
      int cc = 0, cnum = setupx->NumColumns(); // seach viewed cols
      // fprintf ( stderr, "pd_model::post_filter() cols = %d for sd %X\n", cnum, setupx );
      cdn = setupx->GetColumns(); // get native cols
      if (cdn)
	{
	  for ( cc=0; cc<cnum; cc++)
	    {
	      if ( cdn[cc].Type == EVD_ShowPins )
		{
		  pindef_map[cc] = new unfolded_pindef;
		  //  fprintf ( stderr, "pd_model::post_filter() col = %d, pins = %d\n" , cc, cdn[cc].PinDef );
		  pindef_map[cc]->unfold ( cdn[cc].PinDef, cdn[cc].Seg );
// fprintf ( stderr, "pd_model::post_filter() %s:%d unfold() for col %d, seg %d\n" , __FILE__, __LINE__ , cc, cdn[cc].Seg);
//   		  pindef_map[cc]->DebugDump();
		}
	    }
	}
    }
}

xselect* pd_model::get_edit_point()   // get alias editing going
{
  return &edit_point;
}

void pd_model::reset_edit_point()
{
  edit_point.Zap();
}



int pd_model::is_signature_same()   // did things change
{
  int ret_val = True;

  { /////////////////////////// reinit context after going to breakpoint
    SharedMemory::lock shmLock;
    EVO_PatternDebug *pdo = get_patterndebug();
    if ( pdo )
      {
	int ee = 0, emax = MAX_SHEET;
	EVD_PatDebugDataSet *pdds = NULL;

	for ( ee=0; ee<emax; ee++ )
	  {
	    pdds = get_pattern_engine(ee); // gentlemen, start your engines...
	    if (pdds)
	      {
		int icx = pdds->InitializeContext();
		if ( icx == EVPD_NoError ) // ok do it.
		  {
		    if ( get_user_setup() != NULL ) // dont give Loren a NULL setup!
		      pdds->Config ( const_user_setup() ); /// send new info to the waveform part of the engine
		  }
	      }
	  }
      }
  }

  // gen segment signature
  unsigned short xseg = get_current_seg_signature();
  // gen pin usage signature
  unsigned short xpin = get_current_pin_signature();

  // unsigned short xsd = get_current_setupdef_signature();

//    fprintf ( stderr, "Signature check : current = s 0x%04X, p 0x%04X s 0x%04X ", xseg, xpin, xsd );
//    fprintf ( stderr, "local   = s 0x%04X, p 0x%04X  s 0x%04X", seg_signature, pin_signature, setupdef_sig  );

  // compare them to current cached numbers
  if ( xseg == seg_signature && xpin == pin_signature ) // && xsd == setupdef_sig ) // do comparison
    ret_val = True;
  else
    ret_val = False;

  //   fprintf ( stderr, " == %s\n", ret_val? "Same" : "Different" );

  seg_signature = xseg; // and then cache them
  pin_signature = xpin;
  //  setupdef_sig = xsd;

  return ret_val;
}


// 118096 02-15-2008 AE - don't trash user settings unnecessarily!
void pd_model::force_setup_change(Boolean isSignatureSame) // signature for seg or pin changed
{
   if (!isSignatureSame) {
      delete_user_setup();
   }
   pseudo_load();
}

unsigned short pd_model::get_current_pin_signature()
{
  int ee = 0, emax = MAX_SHEET;
  int seg = 0, maxseg = 0;
  unsigned short crc_seed = 0;
  EVD_PatDebugDataSet *pdds = NULL;
//   for ( ee=0; ee<emax; ee++ )
//     {

  //only do the 1st engine - the all SHARE the same user_setup!!! 6-29-04 VG

      pdds = get_pattern_engine(ee); // gentlemen, start your engines...
      if (pdds)
	{
	  SharedMemory::lock shmLock;
	  // look into current setup for segments
	  // and sig all the pins in order
	  maxseg = pdds->GetNumSlice();
	  for ( seg = 0; seg<maxseg; seg++)
	    {
		int numPins = 0;
		const EV_Pgid* pins = pdds->GetDisplayPinList (seg, numPins);

		crc_seed = vcrcAdd ( crc_seed, numPins); // how does THIS work!
		for (int pinIndex =0; pinIndex < numPins; pinIndex++) {
		    int pinPgid = (int)pins[pinIndex];
		    crc_seed = vcrcAdd ( crc_seed, pinPgid); // how does THIS work!
		}
	    }
	}
//     }

  // fprintf ( stderr,"pd_model::get_current_pin_signature() = %u\n", crc_seed );
  return crc_seed;
}



unsigned short pd_model::get_current_seg_signature()
{
  int ee = 0, emax = MAX_SHEET;
  int seg = 0, maxseg = 0;
  unsigned short crc_seed = 0;
  EVD_PatDebugDataSet *pdds = NULL;

//   for ( ee=0; ee<emax; ee++ )
//     {
  // only do the 1st engine - the all SHARE the same user_setup!!! 6-29-04 VG
      pdds = get_pattern_engine(ee); // gentlemen, start your engines...
      if (pdds)
	{
	  SharedMemory::lock shmLock;
	  // look into current setup for segments and crc them
 	  maxseg = pdds->GetNumSlice();
	  for ( seg = 0; seg<maxseg; seg++)
	    {
	      crc_seed = vcrcAdd ( crc_seed, pdds->GetDigitalSliceAsInt(seg) );
	    }
	}
//     }

      /// fprintf ( stderr,"pd_model::get_current_seg_signature() = %u\n", crc_seed );
  return crc_seed;
}

// SPR 154695
// SPR 160572
//adjust previous fix
std::string pd_model::findPinRefName(EVD_PatDebugDataSet* patDebugDataSet, int seg)
{
  EVD_SegInfo* segInfo = patDebugDataSet->GetSegInfoPtr(seg);

  if( segInfo == NULL)
  {
    return "";
  }

  /*
  (void) findPinRefNameArr(patDebugDataSet,seg);
  int size = m_pinRefName.size();
  std::string pinRefName = "";
  for ( int i = 0; i < size; ++i)
  {
    pinRefName = pinRefName + " " + m_pinRefName[i];
  }
  */
  int pinRefCnt = segInfo->GetNumPinRefs();

  //cout << "Segment: " << cdn[acol].Seg <<
  //    " pinRefCnt: " << pinRefCnt <<
  //    endl;
  std::string pinRefName = "";
  for ( int i = 0; i < pinRefCnt; ++i)
  {
    pinRefName = pinRefName + " " + segInfo->GetPinRefName(i);
  }

  return pinRefName;
}


std::string pd_model::findPinRefName(int enginenum, int seg)
{
  EVD_PatDebugDataSet* patDebugDataSet = get_pattern_engine(enginenum);
  if (patDebugDataSet)
    return findPinRefName(patDebugDataSet, seg);
  return "";
}

// SPR 160572
// findPinRefName function returns the concataneted pin reference names.
// It is used for information bar. In a header the pin refernce names
// should be outputed per column
std::vector<std::string> pd_model::findPinRefNameArr(EVD_PatDebugDataSet* patDebugDataSet, int seg)
{
  std::vector<std::string> pinRefName;
  pinRefName.clear();

  EVD_SegInfo* segInfo = patDebugDataSet->GetSegInfoPtr(seg);
  if (segInfo != NULL)
  {
    int pinRefCnt = segInfo->GetNumPinRefs();
    for ( int i = 0; i < pinRefCnt; ++i)
    {
      pinRefName.push_back(segInfo->GetPinRefName(i));
    }
  }

return pinRefName;
}


std::vector<std::string> pd_model::findPinRefNameArr(int enginenum, int seg)
{
  std::vector<std::string> pinRefName;
  pinRefName.clear();
  EVD_PatDebugDataSet* patDebugDataSet = get_pattern_engine(enginenum);
  if (patDebugDataSet)
  {
    return findPinRefNameArr(patDebugDataSet, seg);
  }
  return pinRefName;
}




bool pd_model::SetPinsRatio(EVD_PatDebugDataSet* patDebugDataSet, EVO_PatSetup*  patSetup)
{

    int numSegs = num_segs();
    int numPins = 0;

    //EVO_PatSetup*  patSetup = patDebugDataSet->GetPatSetup();

    bool isMTD = (patSetup->GetNumDigitalSlices() > 1) ? true : false;

    //isMTD = true;

    //cout << "numSegs: " << numSegs <<
    //    endl;

    for (int segId = 0; segId < numSegs; ++segId)
    {

        EVD_SegInfo *segInfo = patDebugDataSet->GetSegInfoPtr(segId);


        const EV_Pgid* pinList = patDebugDataSet->GetDisplayPinList ( segId, numPins);

        //cout << "\tnumPins[" << segId << "]: " << numPins <<
        //  endl;

        for(int pinId = 0; pinId < numPins; ++pinId)
        {
            int pinRatio = 1;

            if (isMTD)
            {
              // SPR 155421
              //pinRatio = patSetup->GetPinDataRatio(pinList[pinId]); // pin data ratio in
                // EVO_PatSetup
                pinRatio = 1;
                //cout << "\t\t" <<
                //    "pin[" << pinId << "]: " << pinRatio <<
                //    endl;
            }

            SharedMemory::lock shmLock;

            //cout << "\t" <<
            //        "segInfo: " << hex << segInfo << dec <<
            //        endl;

            EVD_PinInfo* pinInfo = segInfo->GetPinInfoPtr(pinList[pinId]);
            if (pinInfo == NULL)
            {
                cout << "pd_model::SetPinsRatio \t" <<
                    "pinInfo[" << pinId << "] is NULL" <<
                    endl;
            }
            pinInfo->SetPinDataRatio(pinRatio); // save pin data ratio in EVD_PinInfo
        }
        //cout << "\tend of pins\n";
    } //segment cycles

    //cout << "pd_model::SetPinsRatio ended"<<
    //    endl;

    return true;
}

/////////////////////////////////////////////////

void pd_model::set_selected_pin(p_head *ph1 )//AA
{
  //cout<<"PD_MODEL::set_selected_pin,\n\t pin number = "<<ph1->get_index()<<endl;
  m_phead = ph1;
  m_head = *ph1;
  //cout<<"PD_MODEL::set_selected_pin,\n\t (1) pin number = "<<m_head.get_index()<<endl;

  m_head.set_index(ph1->get_index());
  m_head.set_seg(ph1->get_seg());
}
