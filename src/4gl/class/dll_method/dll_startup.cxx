////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 1997
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      dll_startup.cxx
// Created:     Sep 17, 1997
//
// Description: Searching both the shared memory and TM_PATH for dynamic link
//              test methods.
//
// History:     Date        Comments
//              --------    ----------------------------------------------------
//              09/17/97    Initial implementation by rajanee
//              06/24/98    When doing a hard reset, the overlay of some of the
//                          dynamic linked didn't show the correct version,
//                          because of the .evso in the TM_PATH overlay those.
//                          So, any dynamic linked method in the TM_PATH doesn't
//                          get open until actually in the
//                          install_from_dll_library().
//              06/25/98    Add #if defined(SHIRLEY_WANT) because in R10.0
//                          build, I can't set the TR_DEBUG before Ev_exec comes
//                          up.  There is the difference between Ev_exec comes
//                          up the first time and subsequent time when double
//                          reset.
//              06/25/98    Add the print out to the output stream when opening
//                          the test method library file.
//              08/10/98    Rewrite the function, find_dll(), not to use stat()
//                          when opening a directory.  Just do an open of the
//                          directory and check if any files in that directory
//                          is .evso -- since the design don't allow to
//                          recursive into the subdirectory.  This code utilizes
//                          the time much better (from 3 secs down to 1 sec.)
//              01/28/99    Modify the ShmptrNamePool to VNamePool since it
//                          doesn't required a shared memory.
//              02/02/99    Takeout the loop for extracting colon-styled path
//                          and placed in the file, makefile_creation.cxx in
//                          /vobs/src/primitives/dll_method.  This loop is
//                          needed in the prepend_anypath_env_variable().
//              03/29/99    When hard-resetting Ev_exec, the info for the save
//                          is gone.  Fix the bug by providing an temporary
//                          storage.
//              03/22/01    Since TM_PATH has 5 elements, need to modify the
//                          displaying of the evso.
//              07/02/01    Rewrite so that each path also check the $TESTER
//                          subdirectory before its own directory
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

#include <sys/stat.h>
#include <limits.h>
#include <dirent.h>
#include <unistd.h>


#include <errno.h>

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <TestProg.hxx>
#include <filestuff.h>

#include <dll_method.hxx>
#include <VirtNamePool.hxx>
#include <Profiler/Region_Timer.hxx>
#include <DLL_Installation.hxx>
#include <UTL_ApplicationLibrary.h>
#include "restricted_file_access/Server.h"

// CONSTANT DECLARATION ********************************************************

const int   MAX_PATH = PATH_MAX;   // use PATH_MAX from <limits.h>
const char* DLL_PATH = "TM_PATH";         // env for test method path

const char* FAILED_DLL  = "... FAIL!!!";
const char* DIFFVER_DLL = "... Different Build Ids!!!";
const char* NOT_EIM_DLL = "... Not External Interface Method!!!";

const char* OTHER_IMPLICIT
   = "             IMPLICIT LOADING OF OTHER DYNAMIC-LINKED LIBRARY FILES "
     "THAT ARE IN THE SHARED MEMORY";

const int   CUSTOM_START = 2;  // corresponding to CUSTOM_AREA
const int   CUSTOM_STOP  = 4;  // corresponding to CUSTOM_AREA
const char* CUSTOM_AREA[]
   = {
      "\n  Installing from (Requested from ev_SWConfig): ",
      "      Total dynamic-linked library files installed: ",
      "\n  Installing from the directory where enVision starts: ",
      "\n  Installing from the custom area per user: ",
      "\n  Installing from the custom area: ",
      "\n  Installing from ",  // $CUSTOMER_DIR/test_methods
      0
     };

// GLOBAL VARIABLE DECLARATION *************************************************

// LOCAL CLASS DECLARATION *****************************************************
class DLL_Saved
{
   public:
      DLL_Saved( void );
      ~DLL_Saved( void );

      int         total_dll_saved( void ) const;
      int         adding( const char* the_filename,
                          const char* the_path_in_eva = 0 );

      const char* dll_filename( int the_dll_position ) const;
      const char* dll_eva_pathname( int the_dll_position ) const;

   private:
      VNamePool my_evso;
      VNamePool my_path_in_eva;
}; // class DLL_Saved */

// LOCAL CLASS IMPLEMENTATION **************************************************
DLL_Saved::DLL_Saved( void )
   : my_evso(),
     my_path_in_eva()
{} // DLL_Saved::DLL_Saved */

//------------------------------------------------------------------------------
DLL_Saved::~DLL_Saved( void )
{} // DLL_Saved::~DLL_Saved */

//------------------------------------------------------------------------------
int DLL_Saved::total_dll_saved( void ) const
{
   return my_evso.NumNames();
} // DLL_Saved::total_dll_saved */

//------------------------------------------------------------------------------
int DLL_Saved::adding( const char* the_filename, const char* the_path_in_eva )
{
   if(( the_filename == 0 ) || ( the_filename[0] == 0 )) return -1;

   int index = my_evso.FindName( the_filename );
   if( index < 0 ) index = my_evso.AddName( the_filename );

   if( the_path_in_eva && the_path_in_eva[0] )
      my_path_in_eva.Rename( index, the_path_in_eva );

   return 1;    //Added for Insure++

} // DLL_Saved::adding */

//------------------------------------------------------------------------------
const char* DLL_Saved::dll_filename( int the_dll_position ) const
{
   return my_evso.GetName( the_dll_position );
} // DLL_Saved::dll_filename */

//------------------------------------------------------------------------------
const char* DLL_Saved::dll_eva_pathname( int the_dll_position ) const
{
   return my_path_in_eva.GetName( the_dll_position );
} // DLL_Saved::dll_eva_pathname */

// CLASS IMPLEMENTATION ********************************************************
// PURPOSE: To take out individual path from the env of the test method path and
//          store in the_tm_path given
// RECEIVE: the_tm_path - indication just to get TM_PATH not for install
// PRECOND: the storage has to empty, the function doesn't check, just add the
//          path.
static int tm_path_total = 0;
static const VNamePool* get_tm_path_environment( const int the_tm_path = 1 )
{
    //not we have to make a copy of the string because otherwise using pointer may make it
    //point to a freed memory address for a different session
    static const char* test_methods_path = strdup(getenv( DLL_PATH ) ? getenv( DLL_PATH ) : ""); //make it static for proper cache in multi-thread evtc
   //note: here it use a static variable to record the old path, this works fine in
   //the old process model where Ev_exec is a session process. In the new process model,
   //evtc is a tester process and this path can change from session to session, we'll
   //use another static variable to check if the path changed. - yux 10/20/2003
    static VNamePool tm_path_environment;

    if (strcmp(test_methods_path ? test_methods_path : "", getenv(DLL_PATH) ? getenv(DLL_PATH) : "") == 0) //path not changed
    {
        if (tm_path_environment.NumNames() > 0 ) //already has it, just return
            return &tm_path_environment;
    }
    else
    {
        //path changed, assign new value
        //free old memory if necessary
        if (test_methods_path)
            free ((void *)test_methods_path);
        test_methods_path = getenv(DLL_PATH);
        //clear the cache, no longer valid
        tm_path_environment.Zap();
        tm_path_total = 0;
    }

#if defined(SHIRLEY_WANT)
   cout << endl << "--------------------------------------------------> "
        << __FILE__ << " @ " << __LINE__ << endl
        << "  get_tm_path_environment: " << EV_NS( test_methods_path ) << endl;
#endif

   if( ( test_methods_path == 0 ) || ( test_methods_path[0] == 0 ) || 
       ( tm_path_environment.NumNames() > 0 ))
      return &tm_path_environment;

   int total = listing_colon_style_path( test_methods_path, tm_path_environment );
   for( int ii = 0; ii < total; ii++ )
   {
      const char* path_ptr = tm_path_environment.GetName( ii );
      const char* resolved = expanding_path( path_ptr );
      if( resolved && resolved[0] && strcmp( resolved, path_ptr ) &&
          ( tm_path_environment.FindName( resolved ) < 0 ))
         tm_path_environment.Rename( ii, resolved );
   } // for

   if( !the_tm_path ); //note: change to always set tm_path_total, I don't see any reason why not to set it!
   tm_path_total = total;
   return &tm_path_environment;
} // get_tm_path_environment */

//------------------------------------------------------------------------------
static int tm_path_position( const char* the_path )
{
   const VNamePool* tm_path = get_tm_path_environment();
   return ( tm_path ? tm_path->FindName( the_path ) : -1 );
} // tm_path_position */

//------------------------------------------------------------------------------
static const char* resolve_tm_src_path( const char* the_path )
{
   if(( the_path == 0 ) || ( the_path[0] == 0 )) return the_path;

   const VNamePool* tm_path = get_tm_path_environment();
   const char* tm_src = tm_path->GetName( 1 ); // $HOME/tm_src
   if( strstr( tm_src, the_path )) return tm_src;

   tm_src = tm_path->GetName( 2 ); // /opt/ltx/tm_src
   if( strstr( tm_src, the_path )) return tm_src;

   return the_path;
} // resolve_tm_src_path */

//------------------------------------------------------------------------------
static void adding_to_implicit_path( VNamePool&  the_implicit_path, 
                                     const char* the_path,
                                     int         the_force = 0 )
{
   if( !the_force && access( the_path, F_OK )) return;   // no such path

   int pos = the_implicit_path.FindName( the_path );
   if( pos >= 0 ) the_implicit_path.SqueezeName( pos );
   the_implicit_path.AddName( the_path );
} // adding_to_implicit_path */

//------------------------------------------------------------------------------
// RETURNS: the dll path in the pool
// RECEIVE: the_force - optional, will re-evaluate the path again
static const VNamePool* get_implicit_dll_path( int the_force = 1 )
{
   static VNamePool implicit_dll_path;
   if( implicit_dll_path.NumNames() > 0 )
   {
      if( the_force == 0 ) return &implicit_dll_path;
      implicit_dll_path.Zap();
   }

   bool curiApps = bool( access( "/opt/ateTools/curi/CURI", R_OK | X_OK ) == 0 );
   const EV_ConfigInfo* control = EV_CURTP->get_config_result( SWConfigStatus::TESTMETHOD );
   if( control == NULL )
   {
      const VNamePool* tm_path = get_tm_path_environment( 0 );
      for( int ii = 0; ii < tm_path->NumNames(); ii++ )
      {
         implicit_dll_path.AddName( tm_path->GetName( ii ));
         if( curiApps && ( strstr( tm_path->GetName( ii ), Source_Selection::CUSTOMER_TM )))
         {
            EV_String curi( tm_path->GetName( ii ));  curi += "/CURI";
            implicit_dll_path.AddName( curi );
         }
      }

      return &implicit_dll_path;
   }

#if defined(SHIRLEY_WANT)
   cout << endl << "--------------------------------------------------> "
        << __FILE__ << " @ " << __LINE__ << endl
        << control << endl;
#endif

   for( int ii = ( control->total_member() - 1 ); ii >= 0; ii-- )
   {
      char* apath = strdup( control->get_member( ii ));
      const char* path  = resolve_tm_src_path( apath );
      if( path && path[0] )
      {
         if( strcmp( path, EV_ConfigInfo::SystemDefault() ) == 0 )
         {
            const VNamePool* tm_path = get_tm_path_environment( 0 );
            if( tm_path ) {
		for( int jj = 0; jj < tm_path->NumNames(); jj++ ) {
		    adding_to_implicit_path( implicit_dll_path,
					     tm_path->GetName( jj ), 1 );
		    if( curiApps && ( strstr( tm_path->GetName( jj ), Source_Selection::CUSTOMER_TM )))
		    {
			EV_String curi( tm_path->GetName( jj ));  curi += "/CURI";
			implicit_dll_path.AddName( curi );
		    }
		}
	    }
         } // if
         else
            adding_to_implicit_path( implicit_dll_path, path );
      } // if path
      if( apath ) free( apath );
   } // for

#if defined(SHIRLEY_WANT)
   cout << implicit_dll_path << endl;
#endif

   return &implicit_dll_path;
} // get_implicit_dll_path */

//------------------------------------------------------------------------------
// RETURNS: non-zero if the filename given is found in the the_tm_path given.
// RECEIVE: the_filename - the fullname of the file to be checked.
//          the_tm_path  - the name pool of the tm_path.
int in_the_implicit_dll_path( const char*      the_filename,
                              const VNamePool* the_tm_path )
{
   if( the_tm_path  == 0 ) return 0;
   if(( the_filename == 0 ) || ( the_filename[0] == 0 )) return 0;

   const char* dir = EV_NS( dir_part( the_filename ));

   for( int ii = 0; ii < the_tm_path->NumNames(); ii++ )
   {
      const char* filename = the_tm_path->GetName( ii );
      if( filename && filename[0] && ( strcmp( filename, dir ) == 0 ) ||
          ( strcmp( filename, the_filename ) == 0 ))
      {
#if defined(SHIRLEY_WANT)
         cout << "..... found at " << ii;
#endif
         return 1;
      }
   }

#if defined(SHIRLEY_WANT)
         cout << "..... NOT!!!!! found";
#endif
   return 0;
} // in_the_implicit_dll_path */

//------------------------------------------------------------------------------
// PURPOSE: Search a list of EVO_Mid of type the_type for dynamic link TM.  If
//          EVO_Mid is a dynamic link TM, open that DLL_EXT file.
// RECEIVE: the_tm_path - the full path of TM_PATH
//          the_other_path - the other evso that is not in the TM_PATH
static void search_shmem_N_open_dll( const VNamePool* the_tm_path,
                                     VNamePool*       the_other_path,
                                     DLL_Saved&       the_saved )
{
   TR_DEBUG1( DYNAMIC_LINK_MID, BIT_2, FALSE, "search_shmem_N_open_dll\n -- "
              "File previously opened: %d", EV_CURTP->total_dll_filename() );

   int ii = 0;
   for( ii = 0; ii < EV_CURTP->total_dll_filename(); ii++ )
   {
      const char* dll_path = EV_CURTP->dll_filename( ii );
      TR_DEBUG1( DYNAMIC_LINK_MID, BIT_2, FALSE, "File previously opened: %s",
                 ( dll_path ? dll_path : "(null)" ));
      // there is a file and not part of the TM_PATH -- adds so we can opened.
      if( dll_path && dll_path[0] && ( access( dll_path, F_OK ) == 0 ) &&
          ( in_the_implicit_dll_path( dll_path, the_tm_path ) == 0 ))
         the_other_path->AddName( dll_path );

      if( dll_path && dll_path[0] && EV_CURTP->is_dll_filename_saved( ii ))
         the_saved.adding( dll_path, EV_CURTP->dll_eva_pathname( ii ));
   }

   // remove so it don't think that it is already opened.
   for( ii = ( EV_CURTP->total_dll_filename() -1 ); ii >= 0; ii-- )
      EV_CURTP->removing_dll_filename( ii );
} // search_shmem_N_open_dll */

//------------------------------------------------------------------------------
bool is_ExternalInterfaceMid( const char* the_filename,
                              bool        the_lookupInSharedMemory );

//------------------------------------------------------------------------------
static SearchPathLibStatus getLibStatus(const char *filename)
{
   // if the same name appl library exists
   EV_RefString applName(UTL_ApplicationLibrary::getAppLibName(filename));
   SharedMemory::lock shmLock;
   if (TR_FindSymbol(applName, EV_APPL_LIB))
      return Lib_DupInAppLib;

   // if the same name file, without path, is already found in search paths
   if (EV_CURTP->foundInSearchPath(filename))
      return Lib_DupInSrchPath;

   // for SystemEnums.unso which is already loaded
   if (EV_CURTP->pos_dll_filename(filename) >= 0)
      return Lib_Loaded;

   // check the unison lib version
   if (!UTL_ApplicationLibrary::validVersion(filename))
      return Lib_InvalidVer;

   return Lib_Undefined;
}

//------------------------------------------------------------------------------
static bool checkBuildID(const char *filename)
{
   char build_id[100] = "";
   if (isDifferentVersion(filename, false, build_id)) {
      EV_RefString str;
      str.sprintf("Build Consistency Check Failure:\n"
                  "\n"
                  "           Current BuildID: <%s>\n"
                  "  Dynamic-Linked's BuildID: <%s>\n"
                  "\n"
                  "  Unable to install the dynamic-link library into shared memory.\n"
                  "%s", ev_GetBuildId(), build_id, filename);

      // SPR 127244. If this is eimproc don't try to send a message to errorTool.
      if (is_foreman_running())
          fprintf(stderr, "%s\n",str.getSafeString());
      else
          tr_error_handler(EVERROR, DYNAMIC_LINK_MID, TR, "ERROR_1_STR", 0,
                           __FILE__, __LINE__, str.getSafeString());
      return false;
   }
   return true;
}

//------------------------------------------------------------------------------
int DLLSearchNInstall::install( const EV_RefString& the_filename,
                                bool                the_buildID,
                                DLLShowType         the_type,
                                 EV_RefStrAry      *filenames)
{
   if( the_filename.isEmpty() ) return 0;

#if defined(SHIRLEY_WANT)
   int mid_before_open = evm_FundementalMid::total_mids();
#endif

   EV_RefString out( "    Opening " + the_filename );
   SearchPathLibStatus libStatus = Lib_Undefined;
   bool                unison    = false;
   bool                success   = true;

   // in unison, don't display error if lib cannot be loaded due to duplicate name
   const char *ext = UTL_ApplicationLibrary::EXTENSION;
   if (the_filename.found(ext, the_filename.length() - strlen(ext))) {
      unison    = true;
      libStatus = getLibStatus(the_filename);

      if (libStatus == Lib_InvalidVer) {
         out += DIFFVER_DLL;
         success = false;
      }
   }

   if (success && the_buildID && !checkBuildID(the_filename)) {
      out += DIFFVER_DLL;
      success = false;
   }

   if (success && libStatus == Lib_Undefined) {
      if( !is_foreman_running() || is_ExternalInterfaceMid( the_filename, false ))
      {
         DLL_Installation dll( the_filename, DLL_Installation::LINK );
         success = dll.success_install();
         if( !success ) out += FAILED_DLL;
         if (unison)
            libStatus = success ? Lib_Loaded : Lib_FailToLoad;
      }
      else
      {
         out += NOT_EIM_DLL;
         success = false;
      }
   }

#if defined(SHIRLEY_WANT)
   out.concatSprintf( "\n\t with %3d mids before open, %3d mids after open",
                      mid_before_open, evm_FundementalMid::total_mids() );
#endif

   // add to the search path found list
   if (libStatus != Lib_Undefined)
      EV_CURTP->addSearchPathLib(the_filename, libStatus);

   if (libStatus == Lib_Loaded)
     std::cout << "UNSO from SearchPath: " << the_filename << std::endl;

   appendOutput( out, the_type );
   EV_CURTP->updating_installed_method();
   return success;
} // open_install_library */

//------------------------------------------------------------------------------
int DLLSearchNInstall::install(const std::vector<std::string> &files,
                               bool                            buildID,
                               EV_RefStrAry                   *filenames)
{
   int size = files.size();
   if (size < 1)
      return 0;

   SearchPathLibStatus libStatus[size];

   // copy all libraries to the tmp directory first so when a library A is linked
   // with a library B in the same search path and A is loaded before B,
   // B is loaded automatically while loading A
   for (int idx = 0; idx < size; ++idx) {
      const char *file = files[idx].c_str();
      libStatus[idx] = getLibStatus(file);
      if (libStatus[idx] == Lib_Undefined) { // copy the file to the tmp if valid
         stgcore::RestrictedFileAccessServer::AddFile(file);
        //  EV_RefString tmpName = DLL_Installation::createTempEVSOname(file);
        //  if (!tmpName.isEmpty())
        //     copying_a_file(file, tmpName, "-fpr");
      }
   }

   // load valid libraries
   int numLoaded = 0;
   for (int idx = 0; idx < size; ++idx) {
      const char *file = files[idx].c_str();
      if ((!buildID || checkBuildID(file)) &&
          libStatus[idx] == Lib_Undefined && !is_foreman_running()) {
         DLL_Installation dll(file, DLL_Installation::LINK, false);
         bool loaded = dll.success_install();
         libStatus[idx] = loaded ? Lib_Loaded : Lib_FailToLoad;
         if (loaded) {
            std::cout << "UNSO from SearchPath: " << file << std::endl;
            ++numLoaded;
         }
      }

      // add to the search path found list
      if (libStatus[idx] != Lib_Undefined)
         EV_CURTP->addSearchPathLib(file, libStatus[idx]);
   }

   EV_CURTP->updating_installed_method();
   return numLoaded;
}

//------------------------------------------------------------------------------
static void install_from_dll_library( const VNamePool* the_tm_path )
{
   Region_Timer rt( "install_from_dll_library", __FILE__, __LINE__, 0 );
   DLLSearchNInstall::addOutput( EV_RefString( "                     IMPLICIT "
                                               "LOADING OF DYNAMIC-LINKED"
                                               " LIBRARY FILES" ));

   if( the_tm_path == 0 ) return;
   const char* target = ev_GetTargetName();
   EV_RefString tm_src;
   if( target && target[0] ) tm_src = "tm_src" + SLASH + target;

   EV_RefStrAry subdirs;
   subdirs.add( "" );
   if( !Source_Selection::isTesterTypeEmpty() )
      for( int jj = 1; jj <= Source_Selection::get_subdirEVSOLevels(); ++jj )
         subdirs.add( Source_Selection::get_justSubdir( jj, false ));

   for( int ii = the_tm_path->NumNames() - 1; ii >= 0; ii-- )
   {
      EV_RefString path( the_tm_path->GetName( ii ));
      int pos = tm_path_position( path );
      DLLSearchNInstall::lookup( path, dll_extension(), subdirs,
                                 true,
                                 ( ( pos > 2 )
                                   ? DLLSearchNInstall::FAIL_ONLY
                                   : DLLSearchNInstall::ANY_FOUND ));

      if( tm_src.hasString() && path.found( tm_src ))
      {
         tm_src = path + "." + Source_Selection::get_TESTER_TYPE();
         DLLSearchNInstall::lookup( tm_src, dll_extension(), subdirs,
                                    true,
                                    ( ( pos > 2 )
                                      ? DLLSearchNInstall::FAIL_ONLY
                                      : DLLSearchNInstall::ANY_FOUND ));
      }
   }
} // install_from_dll_library

//==============================================================================
// PURPOSE: To look into EVO_Mid for any dynamic link mid.  If found, open that
//          file if exists
void install_from_shmem_mid( int the_foreman, const char* the_string )
{
   Region_Timer rt( "install_from_shmem_mid", __FILE__, __LINE__, 0 );
   TR_DEBUG0( DYNAMIC_LINK_MID, BIT_1, FALSE, "install_from_shmem_mid" );
   const VNamePool* tm_path    = get_implicit_dll_path();
   VNamePool*       other_path = new VNamePool();
   DLL_Saved        saved_dll;
   search_shmem_N_open_dll( tm_path, other_path, saved_dll );

   if( the_string && the_string[0] ) DLLSearchNInstall::addOutput( the_string );
   EV_RefString line( 110, "-" );  line += EOLINE;
   DLLSearchNInstall::addOutput( line );

   // because the tm_path is already being access for all the mid in the shared
   // memory, to save time, I decided to move the install_from_dll_library(void)
   // to call install_from_dll_library( VNamePool* ) instead.  Hence, I
   // don't have to reaccess the environment.  Also, I want to install the
   // implicit first (this is for hard reset of Ev_exec).
   install_from_dll_library( tm_path );
   if( other_path->NumNames() )
   {
      DLLSearchNInstall::addOutput( line );
      DLLSearchNInstall::addOutput( OTHER_IMPLICIT );
      for( int ii = 0; ii < other_path->NumNames(); ii++ )
         DLLSearchNInstall::install( other_path->GetName( ii ), true,
                                     DLLSearchNInstall::ALWAYS_SHOW );
   }

   DLLSearchNInstall::addOutput( line );
   if( other_path ) delete other_path;

   for( int ii = 0; ii < saved_dll.total_dll_saved(); ii++ )
      EV_CURTP->saved_dll_filename( saved_dll.dll_filename( ii ), 1,
                                    saved_dll.dll_eva_pathname( ii ));

   if( getenv( "DLL_DISPLAY" ) || !is_foreman_running() )
      DLLSearchNInstall::print();
   DLLSearchNInstall::deletemydisplay();
} // install_from_shmem_mid */


//==============================================================================
