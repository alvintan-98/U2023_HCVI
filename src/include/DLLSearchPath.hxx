////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      DLLSearchPath.hxx
// Created:     Apr 06, 2008
//
// Description:
//
// History:
//    Date             Comments
//    ----------  ---  ---------------------------------------------------------
//    2008/04/06       Initial implementation by rajanee
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/src/include/DLLSearchPath.cxx
//
////////////////////////////////////////////////////////////////////////////////

#if !defined(DLLSEARCHPATH_HXX)
#define DLLSEARCHPATH_HXX

#include "EV_StrArray.hxx"
#include "include/EV_String.hxx"
#include "DLLFileStatus.hxx"
#include "include/EV_String.hxx"
#include "DLLApplication.hxx"

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

// CONSTANT DECLARATION ********************************************************
enum SearchPathLibStatus {
   Lib_Undefined,     // initial status
   Lib_Loaded,        // loaded successfully
   Lib_DupInAppLib,   // not loaded due to duplicate in app lib, app lib is loaded
   Lib_DupInSrchPath, // not loaded due to duplicate in search paths, 1st found is loaded
   Lib_InvalidVer,    // not loaded due to invalid unison lib version
   Lib_FailToLoad     // fail to load the lib
};

// CLASS DECLARATION ***********************************************************
class CfgProfile;
// class T is either EV_RefString or SM_RefString
template<template<class T> class A, class T> class DLLSearchPath
{
   public:
      // When creating DLLSearchPath, 2 arrays of strings with NULL as the last
      // element must be supplied.
      //  the_pathsDotCfg -- is the list of path to look for paths.cfg
      //  the_searchPaths -- is the default search path.
      DLLSearchPath( const char** the_pathsDotCfg = NULL,
                     const char** the_searchPaths = NULL );

      ~DLLSearchPath( void ) {
	  DLLSearchNInstall::deletemydisplay();
       }

      T siteConfigName( void ) const;

      // All the path to be part of ASCII of test prog.
      unsigned               numSearchPaths( void ) const;
      T                      getSearchPath( unsigned the_index ) const;
      const EV_AryBase<A,T>& searchPaths( void ) const;

      // All the path for searching all libraries to be installed
      unsigned               numLoadedPaths( void ) const;
      T                      getLoadedPath( unsigned the_index ) const;
      const EV_AryBase<A,T>& loadedPaths( void ) const;

      bool installLibraries(const char *defaultPath, EV_RefStrAry *filenames = 0) const;
      void setSiteConfigName( const T& the_name );

      // Will look at paths.cfg in all the paths given (during construction).
      // If the_name is given, then look at the site of the_name as well.  If
      // the_name is not given, and has not previously been set, the routine
      // will look at the first path of "pathsDotCfg" for site.cfg file.
      bool pathConfigFileLookup( const T& the_name = T() );

      bool addSearchPath( const T& the_path );
      bool clearSearchPath( void );

      bool appendSearchPath(const T &path, const char *defaultPath);
      void loadLastSearchPath(const char *defaultPath) const;

      // .un.so libraries found in search paths
      unsigned             numFoundLibs() const;
      const char          *getFoundLibFile(unsigned index) const;
      SearchPathLibStatus  getFoundLibStatus(unsigned index) const;
      const char          *getFoundLibStatusStr(unsigned index) const;
      void                 addFoundLib(const char *filename, SearchPathLibStatus status);
      int                  getFoundLibIndex(const char *filename, bool loaded = true) const;
      bool                 getFoundIncPaths(unsigned      index,
                                            const char   *prefix,
                                            const char   *extension,
                                            EV_RefString &path,
                                            EV_RefString &libNamePath) const;

      // .unl files found in search paths
      unsigned             numFoundUNLs() const;
      const char          *getFoundUNLFile(unsigned index) const;
      void                 addFoundUNL(const char *filename);

      // for PatternCompiler
      void getAllUNLFiles(const char *defaultPath, EV_RefStrAry &filenames) const;

      // Update the search path array, i.e. replace with the array given
      void updateSearchPaths( const EV_AryBase<A,T>& the_paths );

      // generate the loaded paths for application library.  The_name is the
      // SiteConfigName to be lookup if given, or if not yet previously set,
      // look at the site.cfg if any.  The_useInitialPaths is true, when doing a
      // -new.
      bool generateLoadedPaths( bool     the_useInitialPaths = false,
                                const T& the_name            = T() );

      void DebugDump( int the_indent = 0 ) const;

   private:
      bool siteConfigFileLookup( void );
      void updateLoadedPaths( void );
      void readPathSection( CfgProfile&      the_cfg,
                            const char*      the_section,
                            EV_AryBase<A,T>& the_unique,
                            EV_AryBase<A,T>& the_paths );

      T lookupNadd( const T& the_path );
      void lookupNremove( const T& the_path );

      // Will look into my_sumOfAllPaths, if found use that to add to the_ary.
      // If not, add to my_sumOfAllPaths, as well as the_ary.
      bool addUniquePath( const T&         the_path,
                          EV_AryBase<A,T>& the_ary,
                          EV_AryBase<A,T>* the_unique = NULL );

      const char *getLibStatusStr(SearchPathLibStatus status) const;

      // For each configuration, that paths in that configuration
      struct ConfigPath
      {
            ConfigPath( void )
               : my_file(),
                 my_init(),
                 my_start()
            {}

            ConfigPath( const T& the_file )
               : my_file( the_file ),
                 my_init(),
                 my_start()
            {}

            ConfigPath( const ConfigPath& the_info )
               : my_file( the_info.my_file ),
                 my_init( the_info.my_init ),
                 my_start( the_info.my_start )
            {}

            ConfigPath& operator=( const ConfigPath& the_info )
            {
               if( this != &the_info )
               {
                  my_file  = the_info.my_file;
                  my_init  = the_info.my_init;
                  my_start = the_info.my_start;
               }
               return( *this );
            }

            ~ConfigPath( void ) {}

            void DebugDump( int the_indent ) const
            {
               EV_String indent( the_indent, "   " );
               std::cout << indent << "ConfigPath<" << std::setw( 8 ) << std::hex << this
                    << std::dec << "> size(" << sizeof( ConfigPath ) << ");" << std::endl
                    << indent << "   my_file <" << std::setw( 8 ) << std::hex << &my_file << std::dec << ">" << std::endl;
               my_file.DebugDump( the_indent + 2 );
               std::cout << indent << "   my_init <" << std::setw( 8 ) << std::hex << &my_init << std::dec << ">" << std::endl;
               my_init.DebugDump( the_indent + 2 );
               std::cout << indent << "   my_start<" << std::setw( 8 ) << std::hex << &my_start << std::dec << ">" << std::endl;
               my_start.DebugDump( the_indent + 2 );
            }

            T                  my_file;
            EV_AryBase< A, T > my_init;  // initial value for newly created TestProg.
            EV_AryBase< A, T > my_start; // paths to be searched prior to those in TestProg
      };

      // .un.so library found in search paths
      class LibState {
      public:
         LibState() : _status(Lib_Undefined) {}
         LibState(const char *filename, SearchPathLibStatus status)
                    : _status(status), _filename(filename) {}
         LibState(const LibState &state)
                    : _status(state._status), _filename(state._filename) {}
         LibState &operator=(const LibState &state) {
            if (this != &state) {
               _status   = state._status;
               _filename = state._filename;
            }
            return *this;
         }
         ~LibState() {}

         SearchPathLibStatus _status;
         T                   _filename; // fullpath lib file name
      };

      // Either from SiteConfigName of the TestProg's ASCII, optool configurable
      // string field, or from the file /opt/ltx/site/site.cfg.
      T                            my_siteConfig;

      // Using the same struct for site config name.  The name of the site will
      // be part of my_init.
      EV_AryBase< A, ConfigPath >  my_cfgSites;

      // All the paths.cfg files read from my_defaultPathsDotCfg + SiteConfigName.
      EV_AryBase< A, ConfigPath >  my_cfgPaths;

      // Sum of all the startup/initial search paths from all the paths.cfg.
      // This is unique path.  When identical paths are found in > 2 paths.cfg,
      // the last one in the paths.cfg wins.
      EV_AryBase< A, T >           my_startupPaths;
      EV_AryBase< A, T >           my_initialPaths;

      // If searchPath is in TestProg, or not.  This is the one to be saved.
      // When doing -new, this will be the result from initialPaths.  However,
      // when doing -load, and there is not searchPath from TestProg, what
      // should be done her????????
      EV_AryBase< A, T >           my_searchPaths;

      // The startup from all paths.cfg + searchPath in TestProg if found.
      // When no paths.cfg nor searchPath in TestProg, use defaultSearchPaths,
      // in the case of -new, otherewise, nothing.
      EV_AryBase< A, T >           my_loadedPaths;

      EV_AryBase< A, T >           my_defaultPathsDotCfg;
      EV_AryBase< A, T >           my_defaultSearchPaths;
      EV_AryBase< A, T >           my_sumOfAllPaths;

      // store all .un.so lib files found in search paths
      EV_AryBase<A, LibState>      my_foundLibs;

      // store all .ual files found in search paths
      EV_AryBase<A, T>             my_foundUNLs;

      // Array of "filename", "entry name", NULL for each ConfigInfo array.
      static const char* my_siteConfigInfo[];
      static const char* my_pathConfigInfo[];

      // Name of the section within paths.cfg
      static const char* my_pathSectionName[];

      static const char *my_standardPaths4PathConfig[];
      static const char *my_dfltSearchPaths[];
};

#include <DLLSearchPath.cxx>
//------------------------------------------------------------------------------

#endif // DLLSEARCHPATH_HXX
