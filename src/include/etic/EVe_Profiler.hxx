////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 1996
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      EVe_Profiler.hxx
// Created:     Dec 16, 1996
//
// Description: A bridge for transfering Region Timer information from TPA to
//              TC.  All information in the Region Timer event array are
//              transfered to EVe_Region_Info, which is then transfered to the
//              Waveform Datalog for displaying.
//
//              The data structure implemented for EVe_Profiler is FIFO ( first
//              in, first out ) and a circular array.  This FIFO is used by two
//              asynchronous processes.  One process (TPA) is the writer, the
//              other (TC) the reader.  The writer sends data to the reader.
//              When writer is done writing, a done_writing flag is set to TRUE,
//              and the reader stops reading once the reader comsumes all the
//              data.  The FIFO is of fix size array.
//
//              The write index points to the element to be written.  The write
//              index is increment only if the next element has been freed by
//              the reader and all data has been written and ready for reading.
//
//              The read index points to the element to be read.  The read index
//              is increment only if all data has been consumed and the element
//              is free to be written over.
//
//              Since two processors are running concurrently, the major concern
//              in the AutoProfiler is the Time Synchroneous.
//              EVe_Time_Synch_Info is a fixed array for storing time read by
//              both TC and TPA.  Both indices (TC and TPA) point to the element
//              to be stored.  The index is increment only after the process has
//              stamped the time.
//______________________________________________________________________________
//
// Protocol for FIFO:   r = read_index;  w = write_index;  E = empty;  D = data
//              1. When FIFO is created, the data area is empty.  Both the
//                 read and the write index are equal.  The done_writing flag is
//                 FLASE.
//                             r
//                           +---+---+---+---+---+---+---+---+---+---+---+---+
//                   Init    | E | E | E | E | E | E | E | E | E | E | E | E |
//                           +---+---+---+---+---+---+---+---+---+---+---+---+
//                             w
//
//              2. When the writer wants to send some data to the reader, the
//                 write process first check if able to write.
//                 Able to write: fill the block with data and increment the
//                                write index.  The write process will increment
//                                the index only after the process has filled
//                                the block with data.
//                                 r
//                           +---+---+---+---+---+---+---+---+---+---+---+---+
//                  Before   | E | D | D | D | E | E | E | E | E | E | E | E |
//                           +---+---+---+---+---+---+---+---+---+---+---+---+
//                                             w
//                                 r
//                           +---+---+---+---+---+---+---+---+---+---+---+---+
//                  After    | E | D | D | D | D | E | E | E | E | E | E | E |
//                           +---+---+---+---+---+---+---+---+---+---+---+---+
//                                                 w
//                 Unable to write: busy waiting till able to write.  The write
//                                  index caught up with the read index, and the
//                                  next element is not freed by the read
//                                  process.
//                                     r
//                           +---+---+---+---+---+---+---+---+---+---+---+---+
//                           | D | E | D | D | D | D | D | D | D | D | D | D |
//                           +---+---+---+---+---+---+---+---+---+---+---+---+
//                                 w
//
//              3. When the read wants to read some data from the writer, the
//                 read process first check if able to read.
//                 Able to read: read the data and increment the read index.
//                               The read process will increment the index only
//                               after all data has been consumed.
//                                 r
//                           +---+---+---+---+---+---+---+---+---+---+---+---+
//                  Before   | E | D | D | D | E | E | E | E | E | E | E | E |
//                           +---+---+---+---+---+---+---+---+---+---+---+---+
//                                             w
//                                     r
//                           +---+---+---+---+---+---+---+---+---+---+---+---+
//                  After    | E | E | D | D | E | E | E | E | E | E | E | E |
//                           +---+---+---+---+---+---+---+---+---+---+---+---+
//                                             w
//                 Unable to read: busy waiting till able to read.  The read
//                                 index caught up with the write index, and the
//                                 write process is not done with the writing.
//                                 r
//                           +---+---+---+---+---+---+---+---+---+---+---+---+
//                           | E | E | E | E | E | E | E | E | E | E | E | E |
//                           +---+---+---+---+---+---+---+---+---+---+---+---+
//                                 w
//______________________________________________________________________________
//
// Protocol for Time Synchroneous:  c - TC index;   p - TPA index
//              1. When array is created, the data area is empty.  Both the
//                 tc and the tpa index are equal.
//                             c
//                           +---+---+---+---+---+---+---+---+---+---+---+---+
//                           | E | E | E | E | E | E | E | E | E | E | E | E |
//                    Init   +---+---+---+---+---+---+---+---+---+---+---+---+
//                           | E | E | E | E | E | E | E | E | E | E | E | E |
//                           +---+---+---+---+---+---+---+---+---+---+---+---+
//                             p
//
//              2. If both TPA and TC index are zero, both processes can stamp
//                 the time without waiting.
//                                 c
//                           +---+---+---+---+---+---+---+---+---+---+---+---+
//                    TC     | D | E | E | E | E | E | E | E | E | E | E | E |
//                    stamps +---+---+---+---+---+---+---+---+---+---+---+---+
//                    first  | E | E | E | E | E | E | E | E | E | E | E | E |
//                           +---+---+---+---+---+---+---+---+---+---+---+---+
//                             p
//                             c
//                           +---+---+---+---+---+---+---+---+---+---+---+---+
//                    TPA    | E | E | E | E | E | E | E | E | E | E | E | E |
//                    stamps +---+---+---+---+---+---+---+---+---+---+---+---+
//                    first  | D | E | E | E | E | E | E | E | E | E | E | E |
//                           +---+---+---+---+---+---+---+---+---+---+---+---+
//                                 p
//
//              3. When TPA wants to stamp the time, the TPA process will check
//                 first if able to stamp.
//                 Able to stamp: stamp the time and increment the TPA index.
//                                The TPA process will increment the index only
//                                after the process has stamped the time.
//                                     c
//                           +---+---+---+---+---+---+---+---+---+---+---+---+
//                           | D | D | E | E | E | E | E | E | E | E | E | E |
//                    Before +---+---+---+---+---+---+---+---+---+---+---+---+
//                           | D | E | E | E | E | E | E | E | E | E | E | E |
//                           +---+---+---+---+---+---+---+---+---+---+---+---+
//                                 p
//                                     c
//                           +---+---+---+---+---+---+---+---+---+---+---+---+
//                           | D | D | E | E | E | E | E | E | E | E | E | E |
//                    After  +---+---+---+---+---+---+---+---+---+---+---+---+
//                           | D | D | E | E | E | E | E | E | E | E | E | E |
//                           +---+---+---+---+---+---+---+---+---+---+---+---+
//                                     p
//                 Unable to stamp: busy waiting till able to stamp.  The TC has
//                                  not yet recorded the time in the previous
//                                  element whereas TPA is ready to record in
//                                  the current element.
//                                     c
//                           +---+---+---+---+---+---+---+---+---+---+---+---+
//                           | D | D | E | E | E | E | E | E | E | E | E | E |
//                           +---+---+---+---+---+---+---+---+---+---+---+---+
//                           | D | D | D | E | E | E | E | E | E | E | E | E |
//                           +---+---+---+---+---+---+---+---+---+---+---+---+
//                                         p
//
//              4. When TC wants to stamp the time, the TC process will check
//                 first if able to stamp.
//                 Able to stamp: stamp the time and increment the TC index.
//                                The TC process will increment the index only
//                                after the process has stamped the time.
//                                 c
//                           +---+---+---+---+---+---+---+---+---+---+---+---+
//                           | D | E | E | E | E | E | E | E | E | E | E | E |
//                    Before +---+---+---+---+---+---+---+---+---+---+---+---+
//                           | D | D | E | E | E | E | E | E | E | E | E | E |
//                           +---+---+---+---+---+---+---+---+---+---+---+---+
//                                     p
//                                     c
//                           +---+---+---+---+---+---+---+---+---+---+---+---+
//                           | D | D | E | E | E | E | E | E | E | E | E | E |
//                    After  +---+---+---+---+---+---+---+---+---+---+---+---+
//                           | D | D | E | E | E | E | E | E | E | E | E | E |
//                           +---+---+---+---+---+---+---+---+---+---+---+---+
//                                     p
//                 Unable to stamp: busy waiting till able to stamp.  The TPA
//                                  has not yet recorded the time in the
//                                  previous element whereas TC is ready to
//                                  record in the current element.
//                                     c
//                           +---+---+---+---+---+---+---+---+---+---+---+---+
//                           | D | D | E | E | E | E | E | E | E | E | E | E |
//                           +---+---+---+---+---+---+---+---+---+---+---+---+
//                           | D | E | E | E | E | E | E | E | E | E | E | E |
//                           +---+---+---+---+---+---+---+---+---+---+---+---+
//                                 p
//
//
// History:     Date        Comments
//              --------    ----------------------------------------------------
//              12/16/96    Initial implementation by rajanee
//______________________________________________________________________________
//
// Definition for member functins for class EVe_Time_Synch_Info:
//    constructor      creates an empty EVe_Time_Synch_Info object.
//
//    read_time        reads the time from the system and stores in the
//                     appropriate element pointed to by individual index.
//
//    ave_diff_time    averages the time different in both system.
//                     Formula: sum( tpa_time - tc_time ) / MAX_TIME.
//
//    is_tc_got_time   returns TRUE if TC has stamped time at the index given.
//
//    is_tpa_got_time  returns TRUE if TPA has stamped time at the index given.
//
//    both_got_time    returns TRUE if and only if both TC and TPA have stamped
//                     its time MAX_TIME.
//
//    get_tc_time      returns the ith TC's stamped time.
//
//    get_tpa_time     returns the ith TPA's stamped time.
//
//    tc_diff_time     returns the TC's ith stamped time - TC's (i-1)th
//                     stamped time.
//
//    tpa_diff_time    returns the TPA's ith stamped time - TPA's (i-1)th
//                     stamped time.
//
//    get_diff_time    returns the TPA's ith stamped time - TC's ith stamped
//                     time.
//
//    printing_address shows the address on the TPC and TC for address
//                     alignment.
//
//    operator<<       prints out the time synchroneous information.
//______________________________________________________________________________
//
// Definition for member functins for class EVe_Region_Info:
//    constructor      creates a EVe_Region_info object.  If no argument is
//                     given, an empty object is created.  If arguments are
//                     supplied, the list of arguments are as follows:
//                        description
//                        filename
//                        linenumber
//                        time stamped
//                        type of event.
//
//    dscp             returns the description of the region information.
//
//    file             returns the filename of the region informaiton.
//
//    line             returns the line number.
//
//    time             returns the time.
//
//    start            returns the start time relative to the time.
//
//    stop             returns the stop time relative to the time.
//
//    type             retruns the event type.
//
//    instance_number  returns the instance number.  In the case of transfering
//                     to the waveform, this number represents the level.
//
//    set_dscp         sets the description.
//
//    set_file         sets the filename.
//
//    set_line         sets the linenumber.
//
//    set_time         sets the time.
//
//    set_start        sets the start time.
//
//    set_stop         sets the stop time.
//
//    set_type         sets the type of event.
//
//    set_instance_number  set the instance number.  In the case of transferring
//                         to the waveform datalog, set the level in which the
//                         region info is.
//
//    set              sets the description, the filename, the linenumber, the
//                     time, the start time, the stop time, the type of event,
//                     and the instance number.
//
//    printing_address shows the address on the TPC and TC for address
//                     alignment.
//
//    operator<<       prints out the region timer information.
//______________________________________________________________________________
//
// Definition for member functins for class EVe_Profiler:
//    constructor      creates an EVe_Profiler object.  An argument of type
//                     EVe_Profiler::Action_E and ev_MinorId are needed.
//                     However, if no ev_MinorId, ev_MinorId::NIL can be
//                     supplied.
//
//    read_time             reads the time from the processor -- both TC and
//                          TPA.
//
//    read_beginning_time   reads the time and stores as the beginning time.
//
//    read_ending_time      read the time and stores as the ending time.
//
//    transfer_to_waveform  transfers the region timer array into the waveform
//                          datalog.
//
//    show_list             shows the TPA's region timer array in the TC.
//
//    show_level            shows the TPA's region timer array as a
//                          functionality nested in the TC.
//
//    show_profiler_summary shows the TPA's region timer array as a profiler
//                          summary in the TC.
//
//    printing_address      shows the address on the TPC and TC for address
//                          alignment.
//______________________________________________________________________________
//
// Other functions and procedures:
//    enable_tpa_autoprofiler    bridges for TC to enable the AutoProfiler in
//                               TPA.
//
//    disable_tpa_autoprofiler   bridges for TC to disable the AutoProfiler in
//                               TPA.
//
//    transfer_tpa_autoprofiler  bridges for TC to ask for AutoProfiler events
//                               from TPA to post-process into waveform datalog.
//
//    reset_tpa_autoprofiler     bridges for TC to reset the AutoProfiler in
//                               TPA.
//
//    time_synch_autoprofiler    bridges for TC to synchronous the time with
//                               TPA.
//
//    read_beginning_time_autoprofiler   bridges for TC to synchronous the time
//                                       with the TPA at the beginning of the
//                                       test program.
//
//    read_ending_time_autoprofiler      bridges for TC to synchronous the time
//                                       with the TPA at the ending of the test
//                                       program.
//
//    show_tpa_event_list        bridges for TC to ask for AutoProfiler events
//                               from TPA to display TPA's region timer array.
//
//    show_tpa_nested_level      bridges for TC to ask for AutoProfiler events
//                               from TPA to display TPA's region timer array as
//                               a functionality nested.
//
//    show_tpa_profiler_summary  bridges for TC to ask for AutoProfiler events
//                               from TPA to display TPA's region timer array as
//                               a profiler summary.
//______________________________________________________________________________
//
// NOTES: A member variable with string "patch_" is for address alignment so
//        both TC and TPA (hardware) are looking at the same address of each
//        sharing variable.
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/src/etic/EVe_Profiler.cxx
//
////////////////////////////////////////////////////////////////////////////////

#if !defined(EVE_PROFILER_HXX)
#define EVE_PROFILER_HXX

// IMPORT -- STANDARD LIBRARIES ************************************************

#include <string.h>
#include <mtplib/ev_iostream.hxx>

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <etic/BaseEtic.hxx>

// CONSTANT DECLARATION ********************************************************

const int  MAX_STRING = 256;      // maximum char in string
const int  MAX_ARRAY  = 50;       // maximum size for fifo 
const int  MAX_TIME   = 20;       // maximum time for synchroneous
const char NULL_CHAR  = 0;

// CLASS DECLARATION ***********************************************************

class Region_Info;

#if defined(TPA)
class Event_List;
class Function_List;
#endif

class EVe_Region_Info
{
   public:
      EVe_Region_Info( void );                    // create empty object
      EVe_Region_Info( const char     the_description[],
                       const char     the_filename[],
                       int            the_linenumber,
                       double         the_start,
                       double         the_stop,
                       const char     the_event_type[],
                       unsigned long  the_instance_number,
                       unsigned       the_end_user
                     );                          // construct from info

      const char*   dscp( void ) const;             // get description
      const char*   file( void ) const;             // get filename
      int           line( void ) const;             // get linenumber
      double        start( void ) const;            // get time start
      double        stop( void ) const;             // get time stop
      const char*   type( void ) const;             // get event type
      unsigned long instance_number( void ) const;  // get instance number
      unsigned      end_user( void ) const;         // get end user

      void set_dscp( const char the_description[] );     // set description
      void set_file( const char the_filename[] );        // set filename
      void set_line( int the_linenumber );               // set linenumber
      void set_start( double the_time );                 // set start time
      void set_stop( double the_time );
      void set_type( const char the_event_type[] );      // set event type
      void set_instance_number( unsigned long the_instance_number );
      void set_end_user( unsigned the_end_user );

      void set( const char     the_description[],
                const char     the_filename[],
                int            the_linenumber,
                double         the_start,
                double         the_stop,
                const char     the_event_type[],
                unsigned long  the_instance_number,
                unsigned       the_end_user
              );                                 // set EVe_Region_Info

      void printing_address( void );  // making sure of address alignment

   private:
      char           my_description[ MAX_STRING ];  // description of the region
      char           my_filename[ MAX_STRING ];     // filename of the region
      char           my_event_type[ MAX_STRING ];   // type of event
      int            my_linenumber;                 // line number of the region
      unsigned long  my_instance_number;
      double         my_timestart;                  // time start of the region
      double         my_timestop;                   // time stop of the region
      unsigned       my_end_user;
}; // class EVe_Region_Info */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

class EVe_Profiler : public EVe_BaseEtic
{
   public:
      enum Action_E { ENABLE, DISABLE, RESET, SHOW_LIST, ADDRESS_PRINTING };

      EVe_Profiler( Action_E the_act, const ev_MinorId& the_id );

#if !defined(TPA)
      void getRegionInfo( StringKeeper&                the_dscp,
                          StringKeeper&                the_file,
                          PointerKeeper<Region_Info>&  the_list );
#endif // !TPA

      void printing_address( void );  // making sure of address alignment

   private:
      void          increment_read( void );            // increment read index
      void          increment_write( void );           // increment write index

      boolean  can_read( void ) const;        // TRUE iff can read data
      boolean  cannot_read( void ) const;     // TRUE iff can't read data
      boolean  done_reading( void ) const;    // TRUE iff done reading data

      boolean  can_write( void ) const;       // TRUE iff can write data
      boolean  cannot_write( void ) const;    // TRUE iff can't write data

#if defined(TPA)
      void write_info( const char     the_description[],
                       const char     the_filename[],
                       int            the_linenumber,
                       double         the_start,
                       const char     the_event_type[],
                       unsigned long  the_instance_number,
                       unsigned       the_end_user
         );  // Writing Process -- writing the info for TC to read
      void write_info( const char     the_description[],
                       const char     the_filename[],
                       int            the_linenumber,
                       double         the_start,
                       double         the_stop,
                       const char     the_event_type[],
                       unsigned long  the_instance_number,
                       unsigned       the_end_user
         );  // Writing Process -- writing the info for TC to read
      void transferRegionInfo( void );  // transfer fr region timer array
#endif // TPA

#if !defined(TPA)
      boolean read_info( Region_Info& the_info );
#endif // !TPA

      Action_E        my_action;                 // action of the profiler

      // read_index indicates "I'm ready to read data at read_index, i.e. I'm
      // reading data"
      // Read pointer is being modified only by the reading process.  It points
      // to the element to be read.  Pointer is advanced after all data has been
      // consumed and the element is free to be written over.
      volatile unsigned int    my_read_index;

      // write_index indicates "I'm ready to write into data write_index"
      // Write pointer is being modified only by the writing process.  It points
      // to the element to be written.  Pointer is advanced after all data has
      // been written and it is ready for reading AND the next element has been
      // freed by the reader.
      volatile unsigned int    my_write_index;
      volatile boolean         my_done_writing;       // no more data to write

      EVe_Region_Info      my_info[ MAX_ARRAY ];      // data transfer to TC

      ETIC_DECLARATIONS(EVe_Profiler);
}; // class EVe_Profiler */

// FUNCTION & PROCEUDRE DECLARATION ********************************************

std::ostream& operator<<( std::ostream& os, const EVe_Region_Info& the_info );
std::ostream& operator<<( std::ostream& os, const EVe_Region_Info* the_info );

//------------------------------------------------------------------------------

#endif // EVE_PROFILER_HXX
