////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      DLLSearchPath.cxx
// Created:     Apr 07, 2008
//
// Description:
//
// History:
//    Date             Comments
//    ----------  ---  ---------------------------------------------------------
//    2008/04/07       Initial implementation by rajanee
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <DLLSearchPath.hxx>
#include <cfg_profile.hxx>
#include "std_globs.hxx"
#include "CompileUnderSystem.hxx"
#include "StrForFormat.hxx"
#include <linux/version.h>
#include <unistd.h>
#include "cosmlib/file/FileUtil.h"

namespace {
    inline EV_RefString getArchForLoad()
    {
        EV_RefString arch = CompileUnderSystem::CurSystemSubdir();
        return arch;
    }
    [[gnu::used]]
    inline EV_RefString SubstituteCustomerDir (const EV_RefString& path)
    {
        EV_RefString rval(path);
        int loc = rval.locate("$CUSTOMER_DIR");
        if (loc >= 0)
        {
            rval.removeSection(loc, 13);
            rval.insert(loc, LTXC::Cosmos::FileUtil::getArchPath().c_str());
        }
        return rval;
    }
}

// CONSTANT DECLARATION ********************************************************

// GLOBAL VARIABLE DECLARATION *************************************************
template<template<class T> class A, class T>
const char* DLLSearchPath<A,T>::my_siteConfigInfo[] = { "site.cfg",
                                                        "SiteConfigName",
                                                        NULL };

template<template<class T> class A, class T>
const char* DLLSearchPath<A,T>::my_pathConfigInfo[] = { "paths.cfg",
                                                        "path",
                                                        "END OF SEARCH PATH",
                                                        NULL };

template<template<class T> class A, class T>
const char* DLLSearchPath<A,T>::my_pathSectionName[] = { "appl_library_initial_paths",
                                                         "appl_library_default_paths",
                                                         NULL };

template<template<class T> class A, class T>
const char* DLLSearchPath<A,T>::my_standardPaths4PathConfig[] = {
                                     "/opt/ltx/site",
                                     "$HOME/.ltx",
                                     NULL };

template<template<class T> class A, class T>
const char* DLLSearchPath<A,T>::my_dfltSearchPaths[] = {
                                     "$CUSTOMER_DIR/unison/ltx/methods",
                                     "$CUSTOMER_DIR/unison/ltx/libraries",
                                     "$CUSTOMER_DIR/unison/ltx/code_templates",
                                     "$CUSTOMER_DIR/unison/site/methods",
                                     "$CUSTOMER_DIR/unison/site/libraries",
                                     "$CUSTOMER_DIR/unison/site/code_templates",
                                     "./",
                                     NULL };

// CLASS IMPLEMENTATION ********************************************************
//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
DLLSearchPath<A,T>::DLLSearchPath( const char** the_pathsDotCfg,
                                   const char** the_searchPaths )
{
   if (!the_pathsDotCfg)
      the_pathsDotCfg = my_standardPaths4PathConfig;
   if (!the_searchPaths)
      the_searchPaths = my_dfltSearchPaths;

   if( the_pathsDotCfg )
      for( unsigned ii = 0; the_pathsDotCfg[ii]; ++ii )
      {
         T path( the_pathsDotCfg[ii] );
         my_sumOfAllPaths.add( path );
         my_defaultPathsDotCfg.add( path );
      }

   if( the_searchPaths )
      for( unsigned ii = 0; the_searchPaths[ii]; ++ii )
         addUniquePath( the_searchPaths[ii], my_defaultSearchPaths );

   my_searchPaths = my_defaultSearchPaths;
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
template<template<class T> class A, class T>
inline
T DLLSearchPath<A,T>::siteConfigName( void ) const
{
   return my_siteConfig;
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
unsigned DLLSearchPath<A,T>::numSearchPaths( void ) const
{
   return my_searchPaths.getTotal();
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
T DLLSearchPath<A,T>::getSearchPath( unsigned the_index ) const
{
   return my_searchPaths[the_index];
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
const EV_AryBase<A,T>& DLLSearchPath<A,T>::searchPaths( void ) const
{
   return my_searchPaths;
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
template<template<class T> class A, class T>
inline
unsigned DLLSearchPath<A,T>::numLoadedPaths( void ) const
{
   return my_loadedPaths.getTotal();
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
T DLLSearchPath<A,T>::getLoadedPath( unsigned the_index ) const
{
   return my_loadedPaths[the_index];
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
const EV_AryBase<A,T>& DLLSearchPath<A,T>::loadedPaths( void ) const
{
   return my_loadedPaths;
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
bool DLLSearchPath<A,T>::installLibraries(const char   *defaultPath,
                                          EV_RefStrAry *filenames) const
{
   DLLSearchNInstall::addOutput( "                     IMPLICIT LOADING OF "
                                 "DYNAMIC-LINKED LIBRARY FILES" );

   EV_RefStrAry subdirs;
   subdirs.add(getArchForLoad());
   for( unsigned ii = 0; ii < my_loadedPaths.getTotal(); ++ii )
   {
      DLLSearchNInstall::lookup( expandingPath( SubstituteCustomerDir(my_loadedPaths[ii].getString()), defaultPath ),
                                 DLLApplication<A,T>::EXTENSION,
                                 subdirs,
                                 false,
                                 DLLSearchNInstall::FAIL_ONLY,
                                 filenames );
   }

   if( getenv( "DLL_DISPLAY" )) DLLSearchNInstall::print();
   return true;
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
void DLLSearchPath<A,T>::loadLastSearchPath(const char *defaultPath) const
{
   int last = my_loadedPaths.getTotal() - 1;
   if (last < 0)
      return;

   EV_RefStrAry subdirs;
   subdirs.add(getArchForLoad());
   DLLSearchNInstall::lookup(expandingPath(SubstituteCustomerDir(my_loadedPaths[last].getString()), defaultPath),
                             DLLApplication<A,T>::EXTENSION,
                             subdirs,
                             false,
                             DLLSearchNInstall::FAIL_ONLY);
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
template<template<class T> class A, class T>
inline
void DLLSearchPath<A,T>::setSiteConfigName( const T& the_name )
{
   my_siteConfig = the_name;
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
bool DLLSearchPath<A,T>::pathConfigFileLookup( const T& the_name )
{
   my_cfgPaths.destroy();
   my_startupPaths.destroy();
   my_initialPaths.destroy();

   if( the_name.hasString() ) my_siteConfig = the_name;
   if( my_siteConfig.isEmpty() ) siteConfigFileLookup();

   EV_AryBase<A,T> site;
   site.add( "" );
   if( my_siteConfig.hasString() ) site.add( T( SLASH.getString() ) + my_siteConfig );

   for( unsigned ii = 0; ii < site.getTotal(); ++ii )
      for( unsigned jj = 0; jj < my_defaultPathsDotCfg.getTotal(); ++jj )
      {
         T path( expandingPath( SubstituteCustomerDir((my_defaultPathsDotCfg[jj] ).getString()) ));
         T file( path + site[ii] + SLASH.getString() + my_pathConfigInfo[0] );
         if( access( file, R_OK ) == 0 )
         {
            unsigned idx = my_cfgPaths.add( ConfigPath( file )) - 1;

            CfgProfile cfg( file );
            readPathSection( cfg, my_pathSectionName[0],
                             my_initialPaths, my_cfgPaths[idx].my_init );
            readPathSection( cfg, my_pathSectionName[1],
                             my_startupPaths, my_cfgPaths[idx].my_start );
            cfg.Close();
         } // able to access the file
      }
   return true;
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
bool DLLSearchPath<A,T>::addSearchPath( const T& the_path )
{
   return addUniquePath( the_path, my_searchPaths );
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
bool DLLSearchPath<A,T>::clearSearchPath( void )
{
   for( unsigned ii = 0; ii < my_searchPaths.getTotal(); ++ii )
      lookupNremove( my_searchPaths[ii] );
   return my_searchPaths.destroy();
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
bool DLLSearchPath<A,T>::appendSearchPath(const T& path, const char *defaultPath)
{
   int found = my_searchPaths.findItem(path);
   if (found >= 0)
     return false;

   // make a relative path
   EV_RefString relPath = resolvingPath(defaultPath, path);
   if (relPath.isEmpty())
     relPath = ".";

   my_searchPaths.add(relPath.getString()); // add to searchPaths
   my_loadedPaths.add(relPath.getString()); // add to loadedPaths to load
   return true;
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
unsigned DLLSearchPath<A,T>::numFoundLibs() const
{
   return my_foundLibs.getTotal();
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
const char *DLLSearchPath<A,T>::getFoundLibFile(unsigned index) const
{
   return (index < numFoundLibs() ? my_foundLibs[index]._filename.getString() : 0);
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
SearchPathLibStatus DLLSearchPath<A,T>::getFoundLibStatus(unsigned index) const
{
   return (index < numFoundLibs() ? my_foundLibs[index]._status : Lib_Undefined);
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
const char *DLLSearchPath<A,T>::getFoundLibStatusStr(unsigned index) const
{
   return getLibStatusStr(index < numFoundLibs() ? my_foundLibs[index]._status
                                                 : Lib_Undefined);
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
void DLLSearchPath<A,T>::addFoundLib(const char *filename, SearchPathLibStatus status)
{
   if (filename && filename[0] != '\0')
      my_foundLibs.add(LibState(filename, status));
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
int DLLSearchPath<A,T>::getFoundLibIndex(const char *filename, bool loaded) const
{
   if (!filename || filename[0] == '\0')
      return -1;

   // remove path if found
   const char *name = strrchr(filename, '/');
   if (name)
     ++name;
   else
      name = filename;

   // search successfully loaded file matching the given file name
   int numLibs = numFoundLibs();
   for (int idx = 0; idx < numLibs; ++idx) {
      const char *fullfile = getFoundLibFile(idx);
      if (fullfile && strcmp(name, strrchr(fullfile, '/') + 1) == 0 &&
          (!loaded || getFoundLibStatus(idx) == Lib_Loaded))
         return idx;
   }

   return -1;
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
bool DLLSearchPath<A,T>::getFoundIncPaths(unsigned      index,
                                          const char   *prefix,
                                          const char   *extension,
                                          EV_RefString &path,
                                          EV_RefString &libNamePath) const
{
   const char *filename = getFoundLibFile(index);
   if (!filename)
      return false;

   const char *file = strrchr(filename, '/') + 1; // find last slash
   path.copy(filename, file - filename - 1, 0);

   // remove arch name from path if exists
   EV_RefString arch(getArchForLoad());
   if (path.locate(arch, path.length() - arch.length()) >= 0)
      path.removeTail(arch.length());

   // get app lib name
   EV_RefString libName(file);
   if (libName.locate(prefix) == 0) // remove prefix lib
      libName.removeHead(strlen(prefix));
   int loc = libName.locate(extension); // remove file extension
   if (loc >= 0)
      libName.replace(loc, '\x0');

   // set the library name path if exists
   EV_RefString libPath(path + libName);
   if (access(libPath.getSafeString(), F_OK) != -1)
      libNamePath = libPath;

   // remove ending '/' from path
   if (path[path.length() - 1] == '/')
      path.removeTail(1);

   return true;
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
unsigned DLLSearchPath<A,T>::numFoundUNLs() const
{
   return my_foundUNLs.getTotal();
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
const char *DLLSearchPath<A,T>::getFoundUNLFile(unsigned index) const
{
   return (index < numFoundUNLs() ? my_foundUNLs[index].getString() : 0);
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
void DLLSearchPath<A,T>::addFoundUNL(const char *filename)
{
   if (filename && filename[0] != '\0')
      my_foundUNLs.add(filename);
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
void DLLSearchPath<A,T>::getAllUNLFiles(const char *defaultPath, EV_RefStrAry &files) const
{
   for (unsigned idx = 0; idx < my_loadedPaths.getTotal(); ++idx)
      DLLSearchNInstall::search(expandingPath(SubstituteCustomerDir(my_loadedPaths[idx].getString()), defaultPath),
                                ".unl", files);
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
void DLLSearchPath<A,T>::updateSearchPaths( const EV_AryBase<A,T>& the_paths )
{
   my_searchPaths = the_paths;
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
bool DLLSearchPath<A,T>::generateLoadedPaths( bool     the_useInitialPaths,
                                              const T& the_name )
{
   // Doing -new/-load:
   //   SiteConfigName -- optool set before -new, hence the name is given
   //                  -- read from site.cfg if there is none
   //   initial path   -- read all the inital path
   //   additional path-- read all the additional path
   pathConfigFileLookup( the_name );

   if( the_useInitialPaths )  // Doing -new, need to initialize the searchPaths
   {
      if( my_initialPaths.getTotal() ) // initial path is found from config file
         my_searchPaths = my_initialPaths;
      else
         my_searchPaths = my_defaultSearchPaths;
   }

   if( my_searchPaths.getTotal() <= 0 ) // what should i do here??????
      ;  // Please look at pg7, footnotes 3

   updateLoadedPaths();
   return true;
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
template<template<class T> class A, class T>
inline
bool DLLSearchPath<A,T>::siteConfigFileLookup( void )
{
   if( my_siteConfig.hasString() ) return true;

   T file( my_defaultPathsDotCfg[0] );
   file += SLASH.getString();
   file += my_siteConfigInfo[0];
   if( access( file, R_OK ) == 0 )
   {
      unsigned idx = my_cfgSites.add( ConfigPath( file )) - 1;

      CfgProfile cfg( file );
      const char* rst = cfg.GetStr( my_siteConfigInfo[1] );
      if( rst && rst[0] ) my_cfgSites[idx].my_init.add( rst );
      cfg.Close();
   }

   if( my_cfgSites.getTotal() > 0 )
   {
      int      last  = my_cfgSites.largestDefined();
      unsigned total = my_cfgSites[last].my_init.getTotal();
      while(( last >= 0 ) && ( total <= 0 ))
      {
         --last;
         total = my_cfgSites[last].my_init.getTotal();
      }

      if( last >= 0 ) my_siteConfig = my_cfgSites[last].my_init[0];
   }

   return bool( my_siteConfig.hasString() );
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
void DLLSearchPath<A,T>::updateLoadedPaths( void )
{
   my_loadedPaths = my_startupPaths;
   for( unsigned ii = 0; ii < my_searchPaths.getTotal(); ++ii )
   {
      int found = my_loadedPaths.findItem( my_searchPaths[ii] );
      if( found >= 0 ) my_loadedPaths.squeeze( found );
      my_loadedPaths.add( my_searchPaths[ii] );
   }
}

//------------------------------------------------------------------------------
// the_unique -- the unique paths for that particular section.
// the_paths  -- all the paths found in that particular section.
template<template<class T> class A, class T>
inline
void DLLSearchPath<A,T>::readPathSection( CfgProfile&      the_cfg,
                                          const char*      the_section,
                                          EV_AryBase<A,T>& the_unique,
                                          EV_AryBase<A,T>& the_paths )
{
   if( !the_cfg.SetSection( the_section )) return;

   the_cfg.ResetSection(false); // disable wrap to avoid infinite loop

   T path( the_cfg.GetStr( my_pathConfigInfo[1] ));
   while( path.hasString() && ( path != my_pathConfigInfo[2] ))
   {
      addUniquePath( path, the_paths, &the_unique );
      path = the_cfg.GetStr( my_pathConfigInfo[1] );
   } // while there is path
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
T DLLSearchPath<A,T>::lookupNadd( const T& the_path )
{
   T path( the_path );
   if( path.hasString() )
   {
      int found = my_sumOfAllPaths.findItem( path );
      if( found >= 0 ) return my_sumOfAllPaths[found];
      my_sumOfAllPaths.add( path );
   }
   return path;
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
void DLLSearchPath<A,T>::lookupNremove( const T& the_path )
{
   if( the_path.getNumReferences() <= 2 )
   {
      int found = my_sumOfAllPaths.findItem( the_path );
      if( found >= 0 ) my_sumOfAllPaths.squeeze( found );
   }
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
bool DLLSearchPath<A,T>::addUniquePath( const T&         the_path,
                                        EV_AryBase<A,T>& the_ary,
                                        EV_AryBase<A,T>* the_unique )
{
   T path( lookupNadd( the_path ));

   if( the_unique && path.hasString() )
   {
      int found = the_unique->findItem( path );
      if( found >= 0 ) the_unique->squeeze( found );
      the_unique->add( path );
   }

   return bool( path.hasString() ? ( the_ary.add( path ) >= 0 ) : false );
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
const char *DLLSearchPath<A,T>::getLibStatusStr(SearchPathLibStatus status) const
{
   switch(status) {
      case Lib_Loaded:        return "Loaded";
      case Lib_DupInAppLib:   return "DupInAppLib";
      case Lib_DupInSrchPath: return "DupInSrchPath";
      case Lib_InvalidVer:    return "InvalidVer";
      case Lib_FailToLoad:    return "FailToLoad";
      case Lib_Undefined:     return "Undefined";
   }
   return "Undefined";
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
#include <mtplib/ev_iostream.hxx>
template<template<class T> class A, class T>
inline
void DLLSearchPath<A,T>::DebugDump( int the_indent ) const
{
   EV_String indent( the_indent, "   " );
   std::cout << indent << "DLLSearchPath<" << std::setw( 8 ) << std::hex << this
        << std::dec << "> size(" << sizeof( DLLSearchPath ) << ");" << std::endl
        << indent << "   siteConfig  <" << std::setw( 8 ) << std::hex << &my_siteConfig << std::dec << ">" << std::endl;
   my_siteConfig.DebugDump( the_indent + 2 );
   std::cout << indent << "   cfgSites    <" << std::setw( 8 ) << std::hex << &my_cfgSites << std::dec << ">" << std::endl;
   my_cfgSites.DebugDump( the_indent + 2 );
   std::cout << indent << "   cfgPaths    <" << std::setw( 8 ) << std::hex << &my_cfgPaths << std::dec << ">" << std::endl;
   my_cfgPaths.DebugDump( the_indent + 2 );
   std::cout << indent << "   startupPaths<" << std::setw( 8 ) << std::hex << &my_startupPaths << std::dec << ">" << std::endl;
   my_startupPaths.DebugDump( the_indent + 2 );
   std::cout << indent << "   initialPaths<" << std::setw( 8 ) << std::hex << &my_initialPaths << std::dec << ">" << std::endl;
   my_initialPaths.DebugDump( the_indent + 2 );
   std::cout << indent << "   searchPaths<" << std::setw( 8 ) << std::hex << &my_searchPaths << std::dec << ">" << std::endl;
   my_searchPaths.DebugDump( the_indent + 2 );
   std::cout << indent << "   loadedPaths <" << std::setw( 8 ) << std::hex << &my_loadedPaths << std::dec << ">" << std::endl;
   my_loadedPaths.DebugDump( the_indent + 2 );
   std::cout << indent << "   Paths.Cfg   <" << std::setw( 8 ) << std::hex << &my_defaultPathsDotCfg << std::dec << ">" << std::endl;
   my_defaultPathsDotCfg.DebugDump( the_indent + 2 );
   std::cout << indent << "   defaultPaths<" << std::setw( 8 ) << std::hex << &my_defaultSearchPaths << std::dec << ">" << std::endl;
   my_defaultSearchPaths.DebugDump( the_indent + 2 );
   std::cout << indent << "   allThePaths <" << std::setw( 8 ) << std::hex << &my_sumOfAllPaths << std::dec << ">" << std::endl;
   my_sumOfAllPaths.DebugDump( the_indent + 2 );
   std::cout << indent << "   foundLibs   <" << std::setw( 8 ) << std::hex << &my_foundLibs << std::dec << ">" << std::endl;
   my_foundLibs.DebugDump( the_indent + 2 );

   std::cout << indent << "SiteConfigName: " << my_siteConfig << std::endl;

   if( my_cfgSites.getTotal() > 0 )
      for( unsigned ii = 0; ii < my_cfgSites.getTotal(); ++ii )
      {
         std::cout << indent << "site.cfg:       " << my_cfgSites[ii].my_file << std::endl;
         for( unsigned jj = 0; jj < my_cfgSites[ii].my_init.getTotal(); ++jj )
            std::cout << indent << "       name:    " << my_cfgSites[ii].my_init[jj] << std::endl;
      }

   if( my_cfgPaths.getTotal() > 0 )
      for( unsigned ii = 0; ii < my_cfgPaths.getTotal(); ++ii )
      {
         std::cout << indent << "paths.cfg:      " << my_cfgPaths[ii].my_file << std::endl;
         for( unsigned jj = 0; jj < my_cfgPaths[ii].my_init.getTotal(); ++jj )
            std::cout << indent << "          init: " << my_cfgPaths[ii].my_init[jj] << std::endl;
         for( unsigned jj = 0; jj < my_cfgPaths[ii].my_start.getTotal(); ++jj )
            std::cout << indent << "         start: " << my_cfgPaths[ii].my_start[jj] << std::endl;
      }

   if( my_startupPaths.getTotal() > 0 )
   {
      std::cout << indent << "Startup Paths:  " << my_startupPaths[0] << std::endl;
      for( unsigned ii = 1; ii < my_startupPaths.getTotal(); ++ii )
         std::cout << indent << "                " << my_startupPaths[ii] << std::endl;
   }

   if( my_initialPaths.getTotal() > 0 )
   {
      std::cout << indent << "Initial Paths:  " << my_initialPaths[0] << std::endl;
      for( unsigned ii = 1; ii < my_initialPaths.getTotal(); ++ii )
         std::cout << indent << "                " << my_initialPaths[ii] << std::endl;
   }

   if( my_searchPaths.getTotal() > 0 )
   {
      std::cout << indent << "Search Paths:   " << my_searchPaths[0] << std::endl;
      for( unsigned ii = 1; ii < my_searchPaths.getTotal(); ++ii )
         std::cout << indent << "                " << my_searchPaths[ii] << std::endl;
   }

   if( my_loadedPaths.getTotal() > 0 )
   {
      std::cout << indent << "Loaded Paths:   " << my_loadedPaths[0] << std::endl;
      for( unsigned ii = 1; ii < my_loadedPaths.getTotal(); ++ii )
         std::cout << indent << "                " << my_loadedPaths[ii] << std::endl;
   }

   if( my_defaultPathsDotCfg.getTotal() > 0 )
   {
      std::cout << indent << "Paths paths.cfg:" << my_defaultPathsDotCfg[0] << std::endl;
      for( unsigned ii = 1; ii < my_defaultPathsDotCfg.getTotal(); ++ii )
         std::cout << indent << "                " << my_defaultPathsDotCfg[ii] << std::endl;
   }

   if( my_defaultSearchPaths.getTotal() > 0 )
   {
      std::cout << indent << "Default Paths:  " << my_defaultSearchPaths[0] << std::endl;
      for( unsigned ii = 1; ii < my_defaultSearchPaths.getTotal(); ++ii )
         std::cout << indent << "                " << my_defaultSearchPaths[ii] << std::endl;
   }

   if( my_sumOfAllPaths.getTotal() > 0 )
   {
      std::cout << indent << "All The Paths:  " << my_sumOfAllPaths[0] << std::endl;
      for( unsigned ii = 1; ii < my_sumOfAllPaths.getTotal(); ++ii )
         std::cout << indent << "                " << my_sumOfAllPaths[ii] << std::endl;
   }

   if (my_foundLibs.getTotal() > 0) {
      std::cout << indent << "Found Libs:  " << std::endl;
      for (unsigned ii = 0; ii < my_foundLibs.getTotal(); ++ii)
         std::cout << indent << "     " << my_foundLibs[ii]._filename << ", "
                         << getLibStatusStr(my_foundLibs[ii]._status) << std::endl;
   }
}

//==============================================================================
