////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      ProfilerControl.hxx
// Created:     Jan 25, 2007
//
// Description: Profiler is added to move all the global variable into here
//              regarding number of instances, enable of profiler.  Because
//              AutoProfiler is available in all PHASEs (SA_TOOLS, EV_TOOLS,
//              EXEC_TOOLS, and TPA), and a need for AutoProfiler to be a
//              thread-safe, I need to move some codes around and only add
//              thread-safe for EXEC_LIB (i.e evtc only).
//
//              ProfilerControl will also manage the type of profiling regarding
//              what is avaliable.
//              The current type of profiling (Profiling what):
//                  1. For enVision developer (InteralUsed)
//                  2. For public user (i.e. customer).
//              Because there might be some Region_Timer that can act as both
//              type.
//
// Notes:       Any methods that are thread specific will be in PCtrlThread.cxx
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              01/25/07  rst  Initial implementation by rajanee
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/src/primitives/Profiler/ProfilerControl.cxx
//
////////////////////////////////////////////////////////////////////////////////

#if !defined(PROFILERCONTROL_HXX)
#define PROFILERCONTROL_HXX

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************
#include <Profiler/RT_Timer.hxx>
#include "include/VMemString.hxx"
#include <ptrKprTypeDefs.hxx>
#include "include/EV_String.hxx"
#include <thread_index.hxx>
#include <map>
#include <set>
#include <utility>

// CONSTANT DECLARATION ********************************************************

// enum processor_enum { NONE, TC_SIDE, TPA_SIDE, ALL };
enum profiler_status { PROFILER_IDLE = 0,
                       PROFILER_RESET,
                       PROFILER_START,
                       PROFILER_TRANSFER,
                       PROFILER_DAMAGED,
                       PROFILER_LAST }; 

// CLASS DECLARATION ***********************************************************
class RT_List;
class RT_Iterator;
class Function_Info;
class Function_Level;
class Level_Info;
class Region_Info;
class ProfilerList;
class ProfilerNested;

#define TPA_TINDEX TOP_TINDEX
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// ProfilerWhere - where to profile (which thread? or TPA?)
class ProfilerWhere
{
   public:

      ProfilerWhere(ProfilerWhere const&) = default;
      ProfilerWhere( unsigned the_where = 0x0 ) : my_where( the_where ) {}
      ProfilerWhere( ThreadIndex the_thread )
         : my_where( bitCorresponding( the_thread )) {}

      static ProfilerWhere Everywhere( void );
      static ProfilerWhere Nowhere( void ) { return 0; }

      ~ProfilerWhere( void ) {}

      const ProfilerWhere& operator=( const ProfilerWhere& the_where )
         { my_where = the_where.my_where; return( *this ); }

      ProfilerWhere operator+( ThreadIndex the_thread ) const
         { return( ProfilerWhere( my_where | bitCorresponding( the_thread ))); }
      ProfilerWhere operator-( ThreadIndex the_thread ) const
         { return( ProfilerWhere( my_where & ( ~bitCorresponding( the_thread ) ))); }

      ProfilerWhere operator+( unsigned the_thread ) const
         { return( ProfilerWhere( my_where | the_thread )); }
      ProfilerWhere operator-( unsigned the_thread ) const
      { return( ProfilerWhere( my_where & ( ~the_thread ))); }

      const ProfilerWhere& operator+=( ThreadIndex the_thread )
         { my_where |= bitCorresponding( the_thread ); return( *this ); }
      const ProfilerWhere& operator-=( ThreadIndex the_thread )
         { my_where &= ( ~bitCorresponding( the_thread )); return( *this ); }

      const ProfilerWhere& operator+=( unsigned the_thread )
         { my_where |= the_thread; return( *this ); }
      const ProfilerWhere& operator-=( unsigned the_thread )
         { my_where &= ( ~the_thread ); return( *this ); }

      bool isNone( void ) const { return bool( my_where <= 0 ); }
      bool isOneSet( void ) const { return bool( my_where ); }

      bool isSet( const ProfilerWhere& the_where ) const
         { return bool(( my_where & the_where.my_where ) == the_where.my_where ); }

      bool isSet( ThreadIndex the_thread ) const
         {
            unsigned thr = bitCorresponding( the_thread );
            return bool(( my_where & thr ) == thr );
         }

      bool isSet( unsigned the_thread ) const
         {
            unsigned thr = bitCorresponding( the_thread );
            return bool(( my_where & thr ) == thr );
         }

      operator unsigned( void ) const { return my_where; }

   private:
      static unsigned bitCorresponding( ThreadIndex the_thread ) { return( 0x1 << the_thread ); }
      static unsigned bitCorresponding( unsigned    the_thread ) { return( 0x1 << the_thread ); }

      // Because currently we have to ability to 
      //   1. profiling the evtc (execution thread)
      //   2. profiling the tpa processor
      //   3. profiling both processor.
      // With new stuff, I see the potential to profiling any of the thread,
      // where execution thread is the main processor (i.e like envif,
      // objectProcessor, etc).  So my_location is depending on the
      // thread_index.hxx.  For each bit-field is representing each thread.
      // Default: all threads.
      unsigned              my_where;

      // Global to indicate all the threads and process
      static unsigned       my_everywhere;

}; // class ProfilerWhere */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
// ProfilerWho - who is the profiler for?
// Default:  PublicUsed.
// Purpose:  To set the who, an environment needs to be set before running.
//           For Region_Timer, the Region_Timer need to set the type of
//           ProfilerWho.  If that Region_Timer is for all user to see the
//           information, then the_end_user argument will be "ForAll", so that
//           when profiling, that Region_Timer will be timed and stored.
class ProfilerWho
{
   public:
      enum WhoType { NoOne        = 0x0,
                     PublicUsed   = 0x1,
                     InternalUsed = 0x2,
                     ForAll       = 0xFFFFFFFF };

      static const char* EnvironmentName( WhoType the_who );
      static WhoType EnvironmentType( const char* the_who );

      ProfilerWho( void ) : my_who( PublicUsed ) {}
      ProfilerWho( unsigned the_who ) : my_who( the_who ) {}

      ~ProfilerWho( void ) {}

      const ProfilerWho& operator=( const ProfilerWho& the_who )
         { my_who = the_who.my_who; return ( *this ); }

      ProfilerWho operator+( const ProfilerWho& the_who ) const
         { return( ProfilerWho( my_who | the_who.my_who )); }

      ProfilerWho operator-( const ProfilerWho& the_who ) const
         { return( ProfilerWho( my_who & ( ~the_who.my_who ))); }

      const ProfilerWho& operator+=( const ProfilerWho& the_who )
         { my_who |= the_who.my_who; return ( *this ); }

      const ProfilerWho& operator-=( const ProfilerWho& the_who )
         { my_who &= ( ~the_who.my_who ); return ( *this ); }

      bool isNoOne( void ) const { return bool( my_who <= NoOne ); }
      bool isOneSet( void ) const { return bool( my_who ); }
      bool isEveryOne( void ) const { return bool( my_who >= ForAll ); }

      bool isSet( const ProfilerWho& the_who ) const
         { return bool(( my_who & the_who.my_who ) == the_who.my_who ); }

      bool isSet( WhoType the_who ) const
         { return bool(( my_who & the_who ) == the_who ); }

      operator unsigned( void ) const { return my_who; }

      static bool isMe( const ProfilerWho& the_who )
         { return bool(( my_Who & the_who.my_who ) == my_Who ); }

      static bool isMe( WhoType the_who )
         { return bool(( my_Who & the_who ) == my_Who ); }

      static void UpdateMyWho (unsigned who)
         { my_Who = who; }

      static unsigned my_envVariableWho;

private:
      unsigned my_who;

      // Global to all threads/processes because the result of the profiler must
      // be for the same customer across.  This is the value from the
      // enVironment variable set by the customer/user before running.
      // It is a single user, cannot be ForAll users.
      static unsigned my_Who;
}; // class ProfilerWho */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
// ProfilerHow - how is the result of the profiler will be presented?
class ProfilerHow
{
   public:
      enum HowType { NoOut       = 0x00000000,
           // This section is corresponding to ProfilerList::SortedENUM
                     DO_TIMES    = 0x00000001, // Summary sorting by times
                     DO_CALLS    = 0x00000002, // Summary sorting by calls
                     DO_NAMES    = 0x00000004, // Summary sorting by names

                     DO_WFC      = 0x00000100,
                     DO_LEVEL    = 0x00000200,
                     DO_LIST     = 0x00000400,
                     DO_NESTED   = 0x00000800,
                     DO_FUNC     = 0x00001000,
                     DO_COLLECT  = 0x00002000, // Collect data for PUT validation
                     DO_VALIDATE = 0x00004000, // validate PUT measurements
                     DO_XML      = 0x00008000, // Output PUT measurements to XML
                     DO_SUMMARY  = 0x00010000, // Output AutoProfilerSummary
                     DO_INFO     = 0x00020000, // Output info file
                     GENERATE_CSV = 0x20000000,
           // When adding new profiler presentation type, need to update the following: 
           //  1. ProfilerHow::extension() methods
           //  2. ProfilerHow::Ary[] -- for generating html
           //  3. ProfilerControl::toPresent() -- adding if statement and a
           //     corresponding method for presenting the new type
                     DO_HTML   = 0x80000000, // So need summary, must be last

                     DO_ALL    = 0xFFFFFFFF };

      static const char* extension( HowType the_enum, bool csv = false );

      static ProfilerHow::HowType Ary[];

      ProfilerHow( unsigned the_how = DO_ALL ) : my_how( the_how ) {}
      ProfilerHow( const ProfilerHow& the_how )
         : my_how( the_how.my_how ) {}
                     
      ~ProfilerHow( void ) {}

      const ProfilerHow& operator=( const ProfilerHow& the_how )
         { my_how = the_how.my_how; return ( *this ); }

      ProfilerHow operator+( const ProfilerHow& the_how ) const
         { return( ProfilerHow( my_how | the_how.my_how )); }

      ProfilerHow operator-( const ProfilerHow& the_how ) const
         { return( ProfilerHow( my_how & ( ~the_how.my_how ))); }

      ProfilerHow operator-( const HowType& the_how ) const
         { return( ProfilerHow( my_how & ( ~the_how ))); }

      const ProfilerHow& operator+=( const ProfilerHow& the_how )
         { my_how |= the_how.my_how; return ( *this ); }

      const ProfilerHow& operator-=( const ProfilerHow& the_how )
         { my_how &= ( ~the_how.my_how ); return ( *this ); }

      bool isNone( void ) const { return bool( my_how <= NoOut ); }
      bool isOneSet( void ) const { return bool( my_how ); }
      bool isAll( void ) const { return bool( my_how >= DO_ALL ); }

      bool isSet( const ProfilerHow& the_how ) const
         { return bool(( my_how & the_how.my_how ) == the_how.my_how ); }

      bool isSet( HowType the_how ) const
         { return bool(( my_how & the_how ) == the_how ); }

      operator unsigned( void ) const { return my_how; }

   private:
      unsigned my_how;
}; // class ProfilerHow */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
// Will store the RT_List or array of Region_Info to be presented in the
// form request by the user.  When the constructor is called, the
// ProfilerList and Function_Level will be created.  The name is the name
// of thread/process used for displaying information.
class ProfilerPresent
{
   public:
      ProfilerPresent( const char*                 the_name    = NULL,
                       RT_List*                    the_list    = NULL,
                       bool                        the_summary = false );
      ProfilerPresent( const char*                 the_name,
                       PointerKeeper<Region_Info>* the_list,
                       bool                        the_summary = false );
      ~ProfilerPresent( void );

      bool showEventList( std::ostream& os ) const;
      bool showLevelInfo( std::ostream& os ) const;
      bool showPfSummary( std::ostream& os, const ProfilerHow& the_how );
      bool showWFCBinary( const EV_RefString& the_wfName, bool the_patch = false ) const;
      bool showSamplesList( std::ostream & os ) const;
      bool storeSamplesInMeasurementSet() const;

      double getFirstEventTime( void ) const;
      const EV_RefString&   name( void ) const { return my_name; }
      const Function_Level* func( void ) const { return my_fl; }

   private:
      bool showRTList( std::ostream& os ) const;
      bool showRgInfo( std::ostream& os ) const;
      bool showPSInfo( std::ostream& os ) const;

      EV_RefString                    my_name;
      RT_List*                        my_rt;
      PointerKeeper<Region_Info>*     my_ri;
      ProfilerList*                   my_pl;
      Function_Level*                 my_fl;
};

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
class ProfilerControl
{
   public:
      // Command Line enable profiler
      static const char* ArgumentName;
      static const char* ReverseString;
      static const char* UnitGivenString;
      static const char* PrecisionString;

      // To enable all the proccess/thread.  If the_where is not given, then
      // whatever the current ProfilerWhere is, will enable those process/thread.
      static bool toEnable( void );
      static bool toEnable( const ProfilerWhere& the_where );

      // To always disable all the process/thread.
      static bool toDisable( void );

      // This is a thread specific or process
      static bool toReset( void );
      static bool toReset( const ProfilerWhere& the_where );

      // To gather all info from all process/thread
      // When HTML is requested, the fileRpath will be a pathname, and a
      // subdirectory with yyyymmdd-hhmmss will be created to stored all the
      // information.
      static bool toPresent( void );
      static bool toPresent( const ProfilerWhere& the_where,
                             const ProfilerHow&   the_how,
                             const EV_RefString&  the_filename  = "",
                             const EV_RefString&  the_pathname  = "",
                             const EV_RefString&  the_wfcName   = "",
                             bool                 the_ascending = true,
                             const RT_Timer&      the_timeFrame = RT_Timer() );

      //----------------------------------------------------------------------
      static bool toPresentInWFCBinary( void );
      static bool toPresentInListArray( void );
      static bool toPresentInLevelInfo( void );
      static bool toPresentInNestedLvl( void );
      static bool toPresentInFuncTimed( void );
      static bool toPresentInPfSummary( void );
      static bool toPresentInHTML_File( void );
      static bool toPresentInPUTSamples( void );
      static bool storePUTMeasurements( void );
      static bool doPUTValidation( void );
      static bool toPresentInXML( void );

      //----------------------------------------------------------------------
      // To check is my current thread is enable for profiling
      static ProfilerWhere whereToCollect( void ) { return my_where; }
      static ProfilerHow   howToPresent( void ) { return my_how; }

      //----------------------------------------------------------------------
      static bool isEnabled( void ) { return my_enable_flag && getEnablePerThread(); }
      static bool isEmpty( void );

      static unsigned int updateInstanceNumber( void );

      static RT_List*     RTList( void );
      static RT_List*     RegionTimer( const ProfilerWho& the_end_user );

      static bool         isReverse( void ) { return !my_ascending; }
      static bool         isAscending( void ) { return my_ascending; }

      static bool         isArgumentEnabled( void );
      static bool         argumentEnable( int the_argc, const char* the_argv[] );
      static bool         argumentFileGiven( void );
      static EV_RefString argumentFilename( void );
      static bool         argumentTransfer( const char* the_process,
                                            bool        the_waveform = true,
                                            bool        the_ignore   = false );
      static void resetTimeFrame( void );
      static bool withinTimeFrame( const RT_Timer& the_time );

      // additional static functions for instance programs
      static bool isInstanced();
      static std::string instanceName();

      // Move to /vobs/src/4gl/base/shmptr/ShmDebug/ShmLeak.cxx
      // Cause I need the shmem leak infomation the same way as automate profiler
      static std::pair<int, EV_RefString> startup( const char        the_filename[],
                                                   EVX_PROFILER_MODE the_mode );
      static void         setup( bool the_dateTimeAppend = true );
      static void         done( const std::pair<int, EV_RefString> & the_data,
                                EVX_PROFILER_MODE   the_mode,
                                bool                the_programEnd,
                                double              elapsed );

      // The part is required by the Thread-Specific Data.
      static void destructor( void* the_ptr );

      ~ProfilerControl( void );

      // Allow more things to output to the 'info' file without requireing AutomateProfiler.cxx have access to the other code

      typedef void (*AppendSystemInfoFunc)(EV_RefString&);
      typedef std::map<std::string, AppendSystemInfoFunc> system_info_append_list_type;
      static system_info_append_list_type & SystemInfoAppendList();
      static std::string   convertHWAttrToInstrumentList (const std::set<int> &hwattr);

      // For the last completed event caused by ProfilerWrapper's destructor (see class below)
      // store the elapsed time
      // This is used for the summary data in: bool ProfilerPresent::showPSInfo( ostream& os ) const
      static double getLastElapsedTime()
      {
         return lastElapsedTime;
      }
      static void setLastElapsedTime(double value)
      {
         lastElapsedTime = value;
      }
      static double getLastStartTime()
      {
         return lastStartTime;
      }
      static void setLastStartTime(double value)
      {
         lastStartTime = value;
      }


      static void getLevelsInfo(std::ostream & os)
      {
          updateProfilerPresent(RTList(), NULL);
          showAllLevelInfo(os);
      }

   protected:
      ProfilerControl( unsigned the_size = 10000 );

   private:
      // Static double for above get and set LastElapsedTime calls
      static double lastElapsedTime;
      static double lastStartTime;

      // Global within a process, not a thread-specific data.  This is to
      // indicate what thread/process is being enable for profiling
      static ProfilerWhere  my_where;
      static ProfilerHow    my_how;

      // Definately global within a process
         // When enabling profiler from command line, and filename is given for
         // information to be saved into.  Because this is for post-processing
         // data, the other thread will not be using it.
      static EV_RefString  my_filename;
      static EV_RefString  my_pathname;  // For HTML presentation

        // For indicating a command line enabling of Profiler
      static bool          my_argument_enable;

      // Will be a global for all the threads.
      // Assumption, only execution thread will be modifying the value, and the
      // other thread will read only.  Not concern regarding the value to be
      // absolutely correct.
      static bool          my_enable_flag;


      // Assumption, only execution thread will be using this time frame to
      // display the result of profile within given time frame.  Since only
      // execution thread is doing a post-processing of the data from other
      // threads including TPA.
      static RT_Timer      my_time_frame;

      static EV_RefString   my_head;
      static EV_RefString   my_run;
      static EV_RefString   my_wfName;
      static EV_RefString   profilerStartStringInstanced;
      static bool           my_infoWritten;
      static bool           my_ascending;

      static bool whereToProfile( const ProfilerWhere& the_exception );
      static bool showAllEventList( std::ostream& os );
      static bool showAllLevelInfo( std::ostream& os );
      static bool showAllPfSummary( std::ostream& os, const ProfilerHow& the_how );
      static bool showAllFuncTimed( std::ostream& os );
      static bool showAllNestedLvl( std::ostream& os, unsigned the_maxLevel );

      static void systemInformation( void );

      //----------------------------------------------------------------------
      // The skeleton of these are defined in PCtrlSkeleton
      //   In AutoProfiler.cxx: doingStartup, doneWprofiler, updateShmemSegment
      static void updateShmemSegment( void );
      static bool updatePathnameNwfName( void );
      static std::pair<int, EV_RefString>  doingStartup( const char        the_filename[],
                                                         EVX_PROFILER_MODE the_mode = EVX_PROFILER_MANUAL );
      static void generateInfoFile( void );
      static void doneWprofiler( const std::pair<int, EV_RefString> & the_data,
                                 EVX_PROFILER_MODE   the_mode,
                                 bool                the_programEnd,
                                 double              elapsed );
      static void enable( void );
      static void disable( void );

      static void reset( void );
      static void updateAllStampTime( void );
      static void updateMaxChar4Time( void );
      static void resetMaxCharDscp( void );

      static bool updateProfilerPresent( RT_List*    the_list,
                                         const char* the_name );
      static bool updateProfilerPresent( ProfilerControl& the_pc,
                                         const char*      the_name );

      static bool updateFuncTimed( const char*           the_name,
                                   const Function_Level* the_func );

      static bool updateNestedLvl( const char*           the_name,
                                   const Function_Level* the_func );

      //----------------------------------------------------------------------
      // /vobs/src/exec/thread/ProfilerThread.cxx
      // Need to be in there because this is thread (evtc and tpa) related stuff.
      static void getRegionInfo( ProfilerControl& the_profiler );
      static void profilerPresent( ProfilerControl& the_profiler );

      //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
      // These data are thread specific data.
      struct PCtrlHelper
      {
         public:
            PCtrlHelper( int the_location = -1 );
            ~PCtrlHelper( void );

            RT_List*       my_list;
            unsigned int  my_instanceNum;
            int            my_location;
      };

      static PointerKeeper<PCtrlHelper>      my_info;
      static PointerKeeper<ProfilerPresent>  my_show;

      struct NestCompare
      {
          bool operator()(const ProfilerNested& a, const ProfilerNested &b) const;
      };
      static std::set<ProfilerNested,NestCompare>   my_func;
      static std::list<ProfilerNested>   my_nest;

      StringKeeper                my_pc_dscp;
      StringKeeper                my_pc_file;
      PointerKeeper<Region_Info>  my_pc_info;
public:

      static void setEnablePerThread(bool val);
      static bool getEnablePerThread();

      static void cleanupProfiler();
      struct PUTControl
      {
      public:
         // Read access
         // Used to know if PUT is turned on, not if PUT is ready or collecting data
         // This is used when generating the info file
         static bool put_enabled() { return my_enabled; }
         static bool enabled() { return my_enabled && ProfilerControl::isEnabled(); }
         static void set_validation_result(bool result) { m_validationResult = result; }
         static bool get_validation_result() { return m_validationResult; }
         static bool collect_data() { return my_collectData; }
         static size_t num_runs() { return my_numRuns; }
         static size_t current_runs() { return my_currentRuns; }
         static bool last_run() { return num_runs() == current_runs(); }
         static RT_Iterator* iterator() { return my_iterator; }
         static int get_site_count() { return my_site_count; }

         static void DebugDump();

         // Write access
         static void reset_iterator(); // starts the iterator over again
         static void check_iterator(); // Verifies the iterator is at the end or throws an error
         static void reserve_times(); // Iterates all RT_Node's and reserves space for the vector of times
         static void setup_iterator(RT_Iterator* ptr);
         static void increment_runs() { ++my_currentRuns; }
         static void enable_collection(bool value)
         {
            my_collectData = value;
         }
         static void enable(bool val, size_t runs = 0)
         {
            my_enabled = val;
            my_numRuns = runs;
            my_currentRuns = 0;
            setup_iterator(NULL);
            my_collectData = false;
         }
         static void reset()
         {
            my_currentRuns = 0;
            my_collectData = false;
            setup_iterator(NULL);
            cleanupProfiler();
         }
         static void set_prog_name (std::string prog_name_arg)
         {
             prog_name = prog_name_arg;
         }
         static std::string& get_prog_name()
         {
             return prog_name;
         }
         static void setup();

         static void insert_event(double time,
                                  const char * desc,
                                  const char * file,
                                  int line,
                                  const char * comment);

      private:
         static bool my_enabled;
         static bool m_validationResult; // pass/fail result of validation test
         static bool my_collectData;
         // numRuns = total # of runs to execute
         // currentRuns = runs executed so far
         static size_t my_numRuns,my_currentRuns;
         // Iterator for current RT_Node
         static RT_Iterator * my_iterator;
         static int my_site_count;
         static std::string prog_name;
      };

}; // class ProfilerControl */

// Class for PUT implementation
// Stores data for the event:
//    'filename' for the file 'Total' for whole program, or the test for individual test
//    The start time for the event
class ProfilerWrapper
{
public:
   ProfilerWrapper();
   ~ProfilerWrapper();
   double getStartTime()
   {
      return startTime;
   }
   // This sets the elapsed time given the current time and startTime
   // It has the side effect of also setting ProfilerControl::setLastElapsedTime
   void setElapsedTime();
   // You must call setElapsedTime before calling getElapsedTime
   double getElapsedTime()
   {
      return elapsedTime;
   }
   void setPutData(const std::pair<int, EV_RefString> & in_data)
   {
      put_data() = data = in_data;
   }
   static const std::pair<int, EV_RefString> & getPutData()
   {
      return put_data();
   }
   void setData(const std::pair<int, EV_RefString> & in_data)
   {
      data = in_data;
   }
   const std::pair<int, EV_RefString> & getData()
   {
      return data;
   }
private:
   double startTime;
   double elapsedTime;
   std::pair<int, EV_RefString> data;
   static std::pair<int, EV_RefString> & put_data();
};

class WholeProgramProfilerWrapper : public ProfilerWrapper
{
public:
   WholeProgramProfilerWrapper();
   ~WholeProgramProfilerWrapper();
};

// Class for individual test mode:
class IndividualTestProfilerWrapper : public ProfilerWrapper
{
public:
   IndividualTestProfilerWrapper(const EV_RefString & displayName);
   ~IndividualTestProfilerWrapper();
};

// FUNCTION & PROCEUDRE DECLARATION ********************************************

// INLINE DEFINITIONS **********************************************************

//------------------------------------------------------------------------------

#endif // PROFILERCONTROL_HXX
