////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////

#include "DLLApplication.hxx"
#include "DLLSearchPath.hxx"
#include <unistd.h>
#include <stdlib.h>
#include <CompileUnderSystem.hxx>
#include <StrForFormat.hxx>
#include <UnisonVersion.h>
#include <Source_Selection.hxx>
#include "mtplib/ev_iostream.hxx"
#include "include/EV_String.hxx"
#include "include/VMemString.hxx"
#include "EV_TesterName.hxx"
#include "cosmlib/time/CpuTickTime.h"
#include "cosmlib/file/FileUtil.h"
#include <linux/version.h>
#include <boost/filesystem.hpp>
#include <boost/algorithm/string/replace.hpp>
#include <boost/utility/string_view.hpp>
#include <sstream>
#include <iterator>
#include "UnisonPlugin.h"
#include "fileapi/FileStream.h"
#include <boost/utility/string_view.hpp>

// https://gcc.gnu.org/onlinedocs/cpp/Stringizing.html
#define MAKE_STRING_(x) #x
#define MAKE_STRING(x)  MAKE_STRING_(x)

// CONSTANT DECLARATION ********************************************************
template<template <class T> class A, class T>
const char* DLLApplication<A,T>::EXTENSION     = ".un.so";

template<template <class T> class A, class T>
const char* DLLApplication<A,T>::PREFIX        = "lib";

template<template <class T> class A, class T>
const char* DLLApplication<A,T>::OLD_EXTENSION = ".unso.so";

template<template <class T> class A, class T>
const char* DLLApplication<A,T>::POSTFIX       = ".so";

template<template <class T> class A, class T>
const char* DLLApplication<A,T>::USC_EXT       = ".usc";

// CLASS IMPLEMENTATION ********************************************************
template<template<class T> class A, class T>
inline
DLLApplication<A,T>::DLLApplication()
   : my_libraryName(),
     my_libraryPath(),
     my_buildPath(),
     my_loadFromPath(),
     my_libraryType(false),
     my_includeFiles(),
     my_cmpPathStat( DLLFileStatus::OK ),
     my_libPathStat( DLLFileStatus::OK ),
     my_loadingSource( -1 ),
     my_dirty(Appl_None),
     my_sourceFiles(),
     my_configInfo()
{
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
DLLApplication<A,T>::DLLApplication( const DLLApplication<A,T>& the_application )
   : my_libraryName(),
     my_libraryPath(),
     my_buildPath(),
     my_loadFromPath(),
     my_includeFiles(),
     my_cmpPathStat( DLLFileStatus::OK ),
     my_libPathStat( DLLFileStatus::OK ),
     my_loadingSource( -1 ),
     my_dirty(Appl_None),
     my_sourceFiles(),
     my_configInfo()
{
   operator=( the_application );
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
DLLApplication<A,T>& DLLApplication<A,T>::operator=( const DLLApplication<A,T>& the_appl )
{
   if( this != &the_appl )
   {
      my_libraryName   = the_appl.my_libraryName;
      my_libraryPath   = the_appl.my_libraryPath;
      my_buildPath     = the_appl.my_buildPath;
      my_loadFromPath  = the_appl.my_loadFromPath;
      my_libraryType   = the_appl.my_libraryType;
      my_includeFiles  = the_appl.my_includeFiles;
      my_cmpPathStat   = the_appl.my_cmpPathStat;
      my_libPathStat   = the_appl.my_libPathStat;
      my_loadingSource = the_appl.my_loadingSource;
      my_dirty         = the_appl.my_dirty;
      my_sourceFiles   = the_appl.my_sourceFiles;
      my_configInfo    = the_appl.my_configInfo;
      my_dependsOnNames     = the_appl.my_dependsOnNames;
      my_dependsOnNamesUnso = the_appl.my_dependsOnNamesUnso;
      my_dependsOnIncPaths  = the_appl.my_dependsOnIncPaths;
   }
   return( *this );
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
template<template<class T> class A, class T>
inline
const char* DLLApplication<A,T>::getLibraryName() const
{
   return my_libraryName.getString();
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
const char* DLLApplication<A,T>::getLibraryPath() const
{
   return my_libraryPath.getString();
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
const char* DLLApplication<A,T>::getBuildPath() const
{
   return my_buildPath.getString();
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
const char* DLLApplication<A,T>::getLoadFromPath() const
{
   return my_loadFromPath.getString();
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
bool DLLApplication<A,T>::getLibraryType() const
{
   return my_libraryType;
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
const char *DLLApplication<A,T>::getLibraryTypeName() const
{
   return (my_libraryType ? "Optimized" : "Debug");
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
unsigned DLLApplication<A,T>::getNumIncludePaths() const
{
   return my_configInfo.my_inclPaths.getTotal();
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
const char* DLLApplication<A,T>::getIncludePath( unsigned the_index ) const
{
   return my_configInfo.my_inclPaths[the_index].getString();
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
unsigned DLLApplication<A,T>::getNumIncludeFiles() const
{
   return my_includeFiles.getTotal();
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
const char* DLLApplication<A,T>::getIncludeFile( unsigned the_index ) const
{
   return my_includeFiles[the_index].getString();
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
unsigned DLLApplication<A,T>::getNumLinkerPaths() const
{
   return my_configInfo.my_linkPaths.getTotal();
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
const char* DLLApplication<A,T>::getLinkerPath( unsigned the_index ) const
{
   return my_configInfo.my_linkPaths[the_index].getString();
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
unsigned DLLApplication<A,T>::getNumLinkerFlags() const
{
   return my_configInfo.my_linkFlags.getTotal();
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
const char* DLLApplication<A,T>::getLinkerFlag( unsigned the_index ) const
{
   return my_configInfo.my_linkFlags[the_index].getString();
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
unsigned DLLApplication<A,T>::getNumCompilerFlags() const
{
   return my_configInfo.my_compilers.getTotal();
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
const char* DLLApplication<A,T>::getCompilerFlag( unsigned the_index ) const
{
   return my_configInfo.my_compilers[the_index].getString();
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
unsigned DLLApplication<A,T>::getNumSourceFiles() const
{
   return my_sourceFiles.getTotal();
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
const char* DLLApplication<A,T>::getSourceFile( unsigned the_src, bool filenameOnly ) const
{
   const char *name = getSourceFileString( the_src ).getString();
   if (!filenameOnly || !name || !name[0]) return name;
   const char *file = strrchr(name, '/');
   return (file ? (file + 1) : name);
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
unsigned DLLApplication<A,T>::getNumCompilerFlagsOfSource( unsigned the_src ) const
{
   return my_sourceFiles[the_src].my_flag.getTotal();
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
const char* DLLApplication<A,T>::getCompilerFlagOfSource( unsigned the_src,
                                                          unsigned the_index ) const
{
   return my_sourceFiles[the_src].my_flag[the_index].getString();
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
template<template<class T> class A, class T>
inline
T DLLApplication<A,T>::getLibraryNameString() const
{
   return my_libraryName;
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
T DLLApplication<A,T>::getLibraryPathString() const
{
   return my_libraryPath;
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
T DLLApplication<A,T>::getBuildPathString() const
{
   return my_buildPath;
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
T DLLApplication<A,T>::getLoadFromPathString() const
{
   return my_loadFromPath;
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
T DLLApplication<A,T>::getIncludePathString( unsigned the_index ) const
{
   return my_configInfo.my_inclPaths[the_index];
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
T DLLApplication<A,T>::getIncludeFileString( unsigned the_index ) const
{
   return my_includeFiles[the_index];
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
T DLLApplication<A,T>::getLinkerPathString( unsigned the_index ) const
{
   return my_configInfo.my_linkPaths[the_index];
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
T DLLApplication<A,T>::getLinkerFlagString( unsigned the_index ) const
{
   return my_configInfo.my_linkFlags[the_index];
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
T DLLApplication<A,T>::getCompilerFlagString( unsigned the_index ) const
{
   return my_configInfo.my_compilers[the_index];
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
T DLLApplication<A,T>::getSourceFileString( unsigned the_src ) const
{
   return my_sourceFiles[the_src].my_name;
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
T DLLApplication<A,T>::getCompilerFlagOfSourceString( unsigned the_src,
                                                      unsigned the_index ) const
{
   return my_sourceFiles[the_src].my_flag[the_index];
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
EV_RefString DLLApplication<A,T>::getArchForBuild() const
{
   EV_RefString arch = CompileUnderSystem::CurSystemSubdir();
#if LINUX_VERSION_CODE < KERNEL_VERSION(3,10,0)
   // compile as CentOS6 if compiling in CentOS7
   // and this file(DLLApplication.cxx) is built on CentOS6
   if (arch == "x86_64_linux_3.10.0")   // CentOS 7
      return "x86_64_linux_2.6.32";     // CentOS 6
   else
#endif
   // compile as CentOS4 if compiling in CentOS5
   if (arch == "i686_linux_2.6.18") // CentOS 5.4
      return "i686_linux_2.6.9";    // CentOS 4.6
   return arch;
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
template<template<class T> class A, class T>
inline
EV_RefString DLLApplication<A,T>::getArchWConfig() const
{
   return getArchForBuild() + SLASH;
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
EV_RefString DLLApplication<A,T>::getJustLibraryName(bool the_arch) const
{
   if( my_libraryName.isEmpty() ) return "";

   EV_RefString name;
   if( the_arch ) name = getArchWConfig();

   EV_RefString libName(getLibraryName());
   if (libName.found(EXTENSION))
      name += libName;
   else
      name += PREFIX + libName + EXTENSION;
   return name;
}

extern bool LtxSoftwareUnitTest;

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
EV_RefString DLLApplication<A,T>::getLibraryPathFullnameArch( bool the_resolved,
                                                  const char* the_from, bool the_arch ) const
{
   if( my_libraryName.isEmpty() ) return "";
   EV_RefString name( getLibraryPathFullname( the_resolved, the_from ));
   if( name[name.length()-1] != '/' ) name += SLASH;

   if( the_arch )
   {
      EV_RefString arch(getArchWConfig());
      EV_RefString search( SLASH + arch );
      if( !name.found( search, name.length() - search.length() )) {
#if __x86_64__ 
         if (LtxSoftwareUnitTest) {
            search.removeTail(1); // remove '/'
            search += "_64/";
            if (name.found(search, name.length() - search.length()))
               return name;
         }
#endif
         name += arch;
   }
   }

   return name;
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
EV_RefString DLLApplication<A,T>::getLibFullname( bool the_resolved,
                                                  const char* the_from, bool the_arch ) const
{
   return getLibraryPathFullnameArch(the_resolved, the_from, the_arch) + getJustLibraryName();
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
EV_RefString DLLApplication<A,T>::getLibraryNameFullname( bool        the_resolved,
                                                          const char* the_from,
                                                          bool        the_arch ) const
{
   return( getLibFullname( the_resolved, the_from, the_arch ));
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
EV_RefString DLLApplication<A,T>::searchLibFullname() const
{
   EV_RefString filename(getLibFullname(true, 0, true));

   if (access(filename, F_OK) == -1) { // file not found
      // get the file name with an old extension
      EV_RefString oldFile(filename);
      oldFile.removeTail(strlen(EXTENSION));
      oldFile += OLD_EXTENSION;

      // use the old file if exists
      if (access(oldFile, F_OK) != -1)
         filename = oldFile;
   }

   return filename;
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
EV_RefString DLLApplication<A,T>::getLibraryPathFullname( bool        the_resolved,
                                                          const char* the_from ) const
{
   EV_RefString path( getLibraryPath() );
   const char*  from = ( ( the_from && the_from[0] )
                         ? the_from
                         : getLoadFromPath() );
   return( the_resolved ? expandingPath( path, from ) : path );
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
EV_RefString DLLApplication<A,T>::getBuildPathFullname( bool        the_resolved,
                                                        const char* the_from ) const
{
   EV_RefString path( getBuildPath() );
   const char*  from = ( ( the_from && the_from[0] )
                         ? the_from
                         : getLoadFromPath() );
   return( the_resolved ? expandingPath( path, from ) : path );
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
EV_RefString DLLApplication<A,T>::whereToBuildIntoPath( bool        the_resolved,
                                                        const char* the_from,
                                                        bool        the_arch ) const
{
   EV_RefString path( getBuildPath() );
   if( path.isEmpty() ) path = getLibraryPath();
   if( path.isEmpty() ) path = FULLSTOP;

   if( the_arch )
   {
      EV_RefString arch( SLASH + CompileUnderSystem::CurSystemSubdir());

#if LINUX_VERSION_CODE < KERNEL_VERSION(3,10,0)
      // to create CentOS6 directory and link CentOS7 to it
      // if compiling in CentOS7 and this file(DLLApplication.cxx) is built on CentOS6
      if (arch == "/x86_64_linux_3.10.0") { // CentOS 7
         if (path.found(arch, path.length() - arch.length()))
            path.removeTail(arch.length());
         arch = "/x86_64_linux_2.6.32";      // CentOS 6
      }
      else
#endif
      // to create CentOS4 directory and link CentOS5 to it
      if (arch == "/i686_linux_2.6.18") { // CentOS 5.4
         if (path.found(arch, path.length() - arch.length()))
            path.removeTail(arch.length());
         arch = "/i686_linux_2.6.9";      // CentOS 4.6
      }

      if( !path.found( arch, path.length() - arch.length() )) path += arch;
   }

   const char*  from = ( ( the_from && the_from[0] )
                         ? the_from
                         : getLoadFromPath() );
   return( the_resolved ? expandingPath( path, from ) : path );
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
EV_RefString DLLApplication<A,T>::getIncludePathFullname( unsigned    the_index,
                                                          bool        the_resolved,
                                                          const char* the_from ) const
{
   EV_RefString path( getIncludePath( the_index ));
   const char*  from = ( ( the_from && the_from[0] )
                         ? the_from
                         : getLoadFromPath() );
   return( the_resolved ? expandingPath( path, from ) : path );
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
EV_RefString DLLApplication<A,T>::getIncludeFileFullname( unsigned    index,
                                                          bool        resolved,
                                                          const char* from ) const
{
   return includeFileFullname( index, !resolved, from );
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
EV_RefString DLLApplication<A,T>::includeFileFullname(unsigned    index,
                                                      const char *from,
                                                      int         incIdx,
                                                      int         srcIdx) const
{
   EV_RefString name;

   if (incIdx >= 0)
      name = getIncludePathFullname(incIdx, true, from);
   else if (srcIdx >= 0) {
      name = getSourceFileFullname(srcIdx, true, from);
      int loc = name.locate('/', 0, true); // find last '/'
      name.removeTail(name.length() - loc - 1);
   }
   else
      name = getLoadFromPath();

   if (name[name.length() - 1] != '/')
      name += SLASH;
   name += getIncludeFile(index);

   return name;
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
EV_RefString DLLApplication<A,T>::includeFileFullname( unsigned    the_index,
                                                       bool        the_relative,
                                                       const char *from,
                                                       int        *incIdx,
                                                       int        *srcIdx ) const
{
   if (incIdx) *incIdx = -1;
   if (srcIdx) *srcIdx = -1;

   for( unsigned ii = 0; ii < getNumIncludePaths(); ++ii )
   {
      EV_RefString name( getIncludePathFullname( ii, true, from ));
      if( name[name.length()-1] != '/' ) name += SLASH;
      name += getIncludeFile( the_index );
      if( access( name, F_OK ) == 0 )
      {
         if( the_relative )
         {
            name = getIncludePath( the_index );
            if( name[name.length()-1] != '/' ) name += SLASH;
            name += getIncludeFile( the_index );
         }
         if (incIdx) *incIdx = ii;
         return name;
      }
   }
   
   // search source path
   EV_RefString name(includeFilenameWithSourcePath(the_index, !the_relative, srcIdx));

   return name;
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
EV_RefString DLLApplication<A,T>::includeFilenameWithSourcePath(unsigned index,
                                                                bool     resolved,
                                                                int     *idx) const
{  
   for (unsigned src = 0; src < getNumSourceFiles(); ++src) {
      EV_RefString name(getSourceFileFullname(src, resolved));
      int loc = name.locate('/', 0, true); // find last '/'
      if (loc < 0)
         continue;

      name.removeTail(name.length() - loc - 1);
      name += getIncludeFile(index);
      if (access(name, F_OK) == 0) {
         if (idx) *idx = src;
         return name;
      }
   }

   EV_RefString name(resolved ? getLoadFromPath() : ".");
   name += SLASH;
   name += getIncludeFile(index);
   return name;
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
EV_RefString DLLApplication<A,T>::getSourceFileFullname( unsigned    the_src,
                                                         bool        the_resolved,
                                                         const char* the_from ) const
{
   EV_RefString name(getSourceFile(the_src, false));
   if (the_resolved) {
      const char* from = ( ( the_from && the_from[0] )
                           ? the_from
                           : getLoadFromPath() );
      name = expandingPath(name, from, true);
   }
   return name;
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
EV_RefString DLLApplication<A,T>::getSourcePathFullname(unsigned    src,
                                                        bool        resolved,
                                                        const char* from) const
{
   // get the source file path
   EV_RefString name(getSourceFile(src, false));
   int slash = name.locate('/', 0, true); // find last '/'
   if (slash >= 0)
      name.replace(slash, '\0');
   else
      name = ".";
     
   if (resolved) {
      const char* fromPath = ((from && from[0])
                              ? from
                              : getLoadFromPath());
      name = expandingPath(name, fromPath);
   }
   return name;
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
EV_RefString DLLApplication<A,T>::getLibraryPath(bool relative) const
{
   EV_RefString path(getLibraryPath());
   return (relative ? resolvingPath(getLoadFromPath(), path) : path);
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
template<template<class T> class A, class T>
inline
void DLLApplication<A,T>::setLibraryName( const T& the_name )
{
   my_libraryName = the_name;
   int loc = my_libraryName.locate(EXTENSION);
   if( loc >= 0 ) my_libraryName.replace( loc, '\x0' );
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
void DLLApplication<A,T>::setLibraryPath( const T& the_path )
{
   my_libraryPath = the_path;
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
void DLLApplication<A,T>::setLibraryFullname( const T& the_file )
{
   my_libraryPath = the_file;
   my_libraryName = the_file;
   int slash = my_libraryPath.locate( '/', 0, true );

   if( slash >= 0 )
   {
      my_libraryPath.replace( slash, '\x0' );
      my_libraryName.removeHead( slash+1 );
   }
   else my_libraryPath.destroy();

   // remove extension
   int loc = my_libraryName.locate( EXTENSION );
   if( loc >= 0 ) my_libraryName.replace( loc, '\x0' );

   // remove prefix
   loc = my_libraryName.locate(PREFIX);
   if (loc == 0)
      my_libraryName.removeHead(strlen(PREFIX));
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
void DLLApplication<A,T>::setBuildPath( const T& the_path )
{
   my_buildPath = the_path;
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
void DLLApplication<A,T>::setLoadFromPath( const T& the_path  )
{
   my_loadFromPath = the_path;
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
bool DLLApplication<A,T>::setLibraryType(bool optimized)
{
   if (optimized == my_libraryType)
      return false;

   my_libraryType = optimized;
   my_dirty       = Appl_Recompile;
   return true;
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
void DLLApplication<A,T>::setLibType(bool optimized)
{
   my_libraryType = optimized;
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
unsigned DLLApplication<A,T>::getNumDependsOnNames() const
{
   return my_dependsOnNames.getTotal();
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
const char *DLLApplication<A,T>::getDependsOnName(unsigned index) const
{
   return my_dependsOnNames[index].getString();
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
void DLLApplication<A,T>::addDependsOnName(const T &appLibName)
{
   if (appLibName.hasString()) {
      // check if duplicate
      int numNames = getNumDependsOnNames();
      for (int idx = 0; idx < numNames; ++idx) {
         if (my_dependsOnNames[idx] == appLibName)
            return;
      }

      my_dependsOnNames.add(appLibName);
   }
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
unsigned DLLApplication<A,T>::getNumDependsOnNamesUnso() const
{
   return my_dependsOnNamesUnso.getTotal();
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
const char *DLLApplication<A,T>::getDependsOnNameUnso(unsigned index) const
{
   return my_dependsOnNamesUnso[index].getString();
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
void DLLApplication<A,T>::addDependsOnNameUnso(const T &unsoFile)
{
   if (unsoFile.hasString()) {
      // check if duplicate
      int numNames = getNumDependsOnNamesUnso();
      for (int idx = 0; idx < numNames; ++idx) {
         if (my_dependsOnNamesUnso[idx] == unsoFile)
            return;
      }

      my_dependsOnNamesUnso.add(unsoFile);
   }
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
void DLLApplication<A,T>::clearDependsOnNames()
{
   my_dependsOnNames.clear();
   my_dependsOnNamesUnso.clear();
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
unsigned DLLApplication<A,T>::getNumDependsOnIncPaths() const
{
   return my_dependsOnIncPaths.getTotal();
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
const char *DLLApplication<A,T>::getDependsOnIncPath(unsigned index) const
{
   return my_dependsOnIncPaths[index].getString();
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
void DLLApplication<A,T>::addDependsOnIncPath(const T &path)
{
   if (!path.hasString())
     return;

   // check if the path already exists
   for (unsigned idx = 0; idx < getNumDependsOnIncPaths(); ++idx) {
      if (path == my_dependsOnIncPaths[idx])
         return;
   }

   my_dependsOnIncPaths.add(path);
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
void DLLApplication<A,T>::clearDependsOnIncPaths()
{
   my_dependsOnIncPaths.clear();
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
template<template<class T> class A, class T>
inline
bool DLLApplication<A,T>::addIncludePath( const T& the_path, bool addDuplicate )
{
   return addConfigInfo(INCLPATH, the_path, addDuplicate );
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
bool DLLApplication<A,T>::removeIncludePath( unsigned the_index )
{
   return removeConfigInfo(INCLPATH, the_index );
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
bool DLLApplication<A,T>::replaceIncludePath( unsigned the_index,
                                              const T& the_path )
{
   return replaceConfigInfo(INCLPATH, the_index, the_path  );
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
bool DLLApplication<A,T>::moveIncludePath( unsigned the_from, unsigned the_num,
                                           unsigned the_to )
{
   return moveConfigInfo(INCLPATH, the_from, the_num, the_to );
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
template<template<class T> class A, class T>
inline
bool DLLApplication<A,T>::addIncludeFile( const T& the_file )
{
   return bool( the_file.hasString() ? my_includeFiles.add( the_file ) : false );
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
ApplLibReturnCode DLLApplication<A,T>::addIncludeFileFullname( const T&  the_file,
                                                               bool      the_relative )
{
   if( the_file.isEmpty() ) return ApplLib_FileNameEmpty;

   T name( the_file );
   T path( the_file );
   resolveFileFullname( the_file, name, path, the_relative );
   if( name.hasString() ) {
     if (my_includeFiles.findItem(name) >= 0) {
       // file is already in list
       return ApplLib_DupFileName;
     }
     my_includeFiles.add( name );
     if( path.hasString() )
       addConfigInfo(INCLPATH, path, false );
   }

   return (name.hasString() ? ApplLib_Succeeded : ApplLib_InternalError);
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
bool DLLApplication<A,T>::removeIncludeFile( unsigned the_index )
{
   return my_includeFiles.squeeze( the_index );
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
bool DLLApplication<A,T>::replaceIncludeFile( unsigned the_index,
                                              const T& the_file )
{
   if( the_file.hasString() &&
       (( 0 <= the_index ) && ( the_index < my_includeFiles.getTotal() )) )
   {
      T name( the_file );
      T path( the_file );
      resolveFileFullname( the_file, name, path, false );

      if( name.hasString() )
      {
         if( path.hasString() )
            addConfigInfo(INCLPATH, path, false );
         return my_includeFiles.replace( the_index, name );
      }
   }
   return false;
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
template<template<class T> class A, class T>
inline
bool DLLApplication<A,T>::addLinkerPath( const T& the_path, bool addDuplicate )
{
   return addConfigInfo(LINKPATH, the_path, addDuplicate );
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
bool DLLApplication<A,T>::removeLinkerPath( unsigned the_index )
{
   return removeConfigInfo(LINKPATH, the_index );
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
bool DLLApplication<A,T>::replaceLinkerPath( unsigned the_index,
                                             const T& the_path )
{
   return replaceConfigInfo(LINKPATH, the_index, the_path  );
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
bool DLLApplication<A,T>::moveLinkerPath( unsigned the_from, unsigned the_num,
                                          unsigned the_to  )
{
   return moveConfigInfo(LINKPATH, the_from, the_num, the_to );
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
template<template<class T> class A, class T>
inline
bool DLLApplication<A,T>::addLinkerFlag( const T& the_flag )
{
   return addConfigInfo(LINKFLAG, the_flag );
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
bool DLLApplication<A,T>::removeLinkerFlag( unsigned the_index )
{
   return removeConfigInfo(LINKFLAG, the_index );
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
bool DLLApplication<A,T>::replaceLinkerFlag( unsigned the_index,
                                             const T& the_flag )
{
   return replaceConfigInfo(LINKFLAG, the_index, the_flag  );
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
bool DLLApplication<A,T>::moveLinkerFlag( unsigned the_from, unsigned the_num,
                                          unsigned the_to  )
{
   return moveConfigInfo(LINKFLAG, the_from, the_num, the_to );
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
template<template<class T> class A, class T>
inline
bool DLLApplication<A,T>::addCompilerFlag( const T& the_flag )
{
   return (( my_loadingSource >= 0 )
           ? addCompilerFlagOfSource( my_loadingSource, the_flag )
           : addConfigInfo(COMPILER, the_flag ));
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
bool DLLApplication<A,T>::removeCompilerFlag( unsigned the_index )
{
   return removeConfigInfo(COMPILER, the_index );
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
bool DLLApplication<A,T>::replaceCompilerFlag( unsigned the_index,
                                               const T& the_flag )
{
   return replaceConfigInfo(COMPILER, the_index, the_flag  );
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
bool DLLApplication<A,T>::moveCompilerFlag( unsigned the_from, unsigned the_num,
                                            unsigned the_to )
{
   return moveConfigInfo(COMPILER, the_from, the_num, the_to );
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
template<template<class T> class A, class T>
inline
bool DLLApplication<A,T>::addSourceFile(const T& the_file, bool setDirty)
{
   if( the_file.isEmpty() ) return false;

   unsigned idx = ( ( my_loadingSource >= 0 )
                    ? my_loadingSource
                    : my_sourceFiles.getTotal() );
   if( my_sourceFiles.isNull( idx )) my_sourceFiles.insert( idx, SourceInfo() );

   SourceInfo* src = my_sourceFiles.get( idx );
   if (src) {
      src->my_name = the_file;

      // mark the source file as dirty if not called from objectProcessor
      if (my_loadingSource < 0 && setDirty)
         src->my_dirty = true;
   }

   return bool( src );
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
bool DLLApplication<A,T>::resolveFileFullname( const T& the_fullname,
                                               T&       the_filename,
                                               T&       the_pathname,
                                               bool     the_relative ) const
{
   the_filename = the_fullname;
   the_pathname = the_fullname;
   int loc = the_pathname.locate( '/', 0, true );
   if( loc >= 0 )
   {
      the_filename.removeHead( loc + 1 );
      the_pathname.replace( loc ? loc : 1, '\x0' );
      if( the_relative && the_pathname.hasString() )
      {
         // This will give me either the real source path or the loaded path, so
         // resolve it against.
         EV_RefString to( resolvingPath( getLoadFromPath(), the_pathname ));
         the_pathname = to.getString();
      }
   }
   else the_pathname.destroy();

   return true;
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
ApplLibReturnCode DLLApplication<A,T>::addSourceFileFullname( const T&  the_file,
                                                              bool      the_relative )
{
   if( the_file.isEmpty() ) return ApplLib_FileNameEmpty;

   EV_RefString name(expandingPath(the_file, getLoadFromPath()));

   // if we find the file in the list already, fill in error message and return
   for (unsigned i = 0; i < getNumSourceFiles(); i++) {
     EV_RefString sourceName = getSourceFileFullname(i);
     if (strcmp(sourceName.getString(), name.getString()) == 0) {
       // file is already in the library
       return ApplLib_DupFileName;
     }
   }

   unsigned idx = ( ( my_loadingSource >= 0 )
                    ? my_loadingSource
                    : my_sourceFiles.getTotal() );
   if( my_sourceFiles.isNull( idx )) my_sourceFiles.insert( idx, SourceInfo() );

   SourceInfo* src = my_sourceFiles.get( idx );
   if( src ) {
      if (the_relative) {
         EV_RefString name(resolvingPath(getLoadFromPath(), the_file));
	 src->my_name = name.getString();
      }
      else
	 src->my_name = the_file;

      // mark the source file as dirty if not called from objectProcessor
      if (my_loadingSource < 0)
         src->my_dirty = true;
      return ApplLib_Succeeded;
   }

   return ApplLib_InternalError;
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
bool DLLApplication<A,T>::removeSourceFile( unsigned the_index )
{
   if (my_dirty == Appl_None)
      my_dirty = Appl_Relink;

   return bool( my_sourceFiles.squeeze( the_index ));
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
bool DLLApplication<A,T>::renameSourceFile( unsigned the_index,
                                            const T& the_file,
                                            bool setDirty )
{
   SourceInfo* src = my_sourceFiles.get( the_index );
   if( src && the_file.hasString() )
   {
      src->my_name = the_file;
      if (setDirty)
         src->my_dirty = true;
      return true;
   }
   return false;
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
bool DLLApplication<A,T>::addCompilerFlagOfSource( unsigned the_src,
                                                   const T& the_flag )
{
   SourceInfo* src = my_sourceFiles.get( the_src );
   return bool( ( src && the_flag.hasString() )
                ? src->my_flag.add( the_flag )
                : false );
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
template<template<class T> class A, class T>
inline
DLLFileStatus DLLApplication<A,T>::generateLibrary( bool        the_display,
                                                    bool        forceCompile ) const
{
   DLLFileStatus status = DLLFileStatus::COMPILE;
   EV_RefString cmd( generateLibraryCommand( forceCompile ? "clean" : "library" ));

   if( cmd.hasString() )
   {
      if( !the_display ) cmd += " > /dev/null";
      if( system( cmd ) == 0 ) 
      {
         status = DLLFileStatus::OK;
         // Run again, this time without doing a clean
         if (forceCompile)
            status = generateLibrary(the_display, false);
      }
   }

   return status;
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
EV_RefString DLLApplication<A,T>::generateLibraryCommand( const char *   command,
                                                          const char *   make,
                                                          bool parallel ) const
{
    int numProc = LTXC::Cosmos::ProcCpuInfo::reference().NumProcessors();
    char np[10];
    sprintf(np, "%d", numProc);

    EV_RefString cdPath = getLoadFromPath();

    EV_RefString cmd = make;

    if (cdPath.hasString())
    {
        cmd += " -C ";
        cmd += cdPath;
    }

    // If throttle level is specified, then it means that we are running
    // inside a build. The build already has its own parallelism, so we
    // don't want more processes running in parallel.

    if (parallel && getenv("THROTTLE_LEVEL") == 0)
    {
        cmd += " -j ";
        cmd += np;
    }

    cmd += " -f ";
    cmd += getMakefilePath().c_str();

    if (command)
    {
        cmd += " ";
        cmd += command;
    }

    return cmd;
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
void DLLApplication<A,T>::destroy()
{
   my_libraryName.~T();
   my_libraryPath.~T();
   my_buildPath.~T();
   my_loadFromPath.~T();
   my_libraryType = false;
   my_includeFiles.clear();
   my_loadingSource = -1;
   my_dirty         = Appl_None;
   my_sourceFiles.clear();
   my_configInfo.clear();
   my_dependsOnNames.clear();
   my_dependsOnNamesUnso.clear();
   my_dependsOnIncPaths.clear();
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
template<template<class T> class A, class T>
inline
const char* DLLApplication<A,T>::flagString( InfoEnum the_enum )
{
   switch( the_enum )
   {
      case LINKPATH:
      case LINKFLAG: return "LF ";
      case COMPILER: return "CF ";
      case INCLPATH: return "IF ";
   }
   return " ";
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
template<template<class T> class A, class T>
inline
unsigned DLLApplication<A,T>::getConfigInfoTotal(InfoEnum the_enum) const
{
   switch( the_enum )
   {
      case INCLPATH: return my_configInfo.my_inclPaths.getTotal();
      case LINKPATH: return my_configInfo.my_linkPaths.getTotal();
      case LINKFLAG: return my_configInfo.my_linkFlags.getTotal();
      case COMPILER: return my_configInfo.my_compilers.getTotal();
   }
   return 0;
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
T DLLApplication<A,T>::getConfigInfoString( InfoEnum the_enum,
                                            unsigned the_index ) const
{
   switch( the_enum )
   {
      case INCLPATH: return my_configInfo.my_inclPaths[the_index];
      case LINKPATH: return my_configInfo.my_linkPaths[the_index];
      case LINKFLAG: return my_configInfo.my_linkFlags[the_index];
      case COMPILER: return my_configInfo.my_compilers[the_index];
   }
   return T();
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
template<template<class T> class A, class T>
inline
bool DLLApplication<A,T>::addConfigInfo( InfoEnum the_enum,
                                         const T& the_info, bool addDuplicate )
{
   if (the_info.hasString())
   {
      switch( the_enum )
      {
         case INCLPATH:
	    return ((addDuplicate || my_configInfo.my_inclPaths.findItem(the_info) < 0)
		    ? my_configInfo.my_inclPaths.add(the_info) : true);

         case LINKPATH:
	    return ((addDuplicate || my_configInfo.my_linkPaths.findItem(the_info) < 0)
	            ? my_configInfo.my_linkPaths.add(the_info) : true);

         case LINKFLAG:
	    return ((addDuplicate || my_configInfo.my_linkFlags.findItem(the_info) < 0)
		    ? my_configInfo.my_linkFlags.add(the_info) : true);

         case COMPILER:
	    return ((addDuplicate || my_configInfo.my_compilers.findItem(the_info) < 0)
		    ? my_configInfo.my_compilers.add(the_info) : true);
      }
   }

   return false;
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
bool DLLApplication<A,T>::removeConfigInfo( InfoEnum the_enum,
                                            unsigned the_index )
{
   switch( the_enum )
   {
      case INCLPATH: return bool( my_configInfo.my_inclPaths.squeeze( the_index ));
      case LINKPATH: return bool( my_configInfo.my_linkPaths.squeeze( the_index ));
      case LINKFLAG: return bool( my_configInfo.my_linkFlags.squeeze( the_index ));
      case COMPILER: return bool( my_configInfo.my_compilers.squeeze( the_index ));
   }

   return false;
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
bool DLLApplication<A,T>::replaceConfigInfo( InfoEnum the_enum,
                                             unsigned the_index,
                                             const T& the_info )
{
   if (the_info.hasString())
      switch( the_enum )
      {
         case INCLPATH:
            return bool(( ( 0 <= the_index ) &&
                          ( the_index < my_configInfo.my_inclPaths.getTotal() ))
                        ? my_configInfo.my_inclPaths.replace( the_index, the_info )
                        : false );

         case LINKPATH:
            return bool(( ( 0 <= the_index ) &&
                          ( the_index < my_configInfo.my_linkPaths.getTotal() ))
                        ? my_configInfo.my_linkPaths.replace( the_index, the_info )
                        : false );

         case LINKFLAG:
            return bool(( ( 0 <= the_index ) &&
                          ( the_index < my_configInfo.my_linkFlags.getTotal() ))
                        ? my_configInfo.my_linkFlags.replace( the_index, the_info )
                        : false );

         case COMPILER:
            return bool(( ( 0 <= the_index ) &&
                          ( the_index < my_configInfo.my_compilers.getTotal() ))
                        ? my_configInfo.my_compilers.replace( the_index, the_info )
                        : false );
      }

   return false;
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
bool DLLApplication<A,T>::moveConfigInfo( InfoEnum the_enum,
                                          unsigned the_from,
                                          unsigned the_num,
                                          unsigned the_to )
{
   switch( the_enum )
   {
      case INCLPATH: return my_configInfo.my_inclPaths.move(the_from, the_num, the_to, true);
      case LINKPATH: return my_configInfo.my_linkPaths.move(the_from, the_num, the_to, true);
      case LINKFLAG: return my_configInfo.my_linkFlags.move(the_from, the_num, the_to, true);
      case COMPILER: return my_configInfo.my_compilers.move(the_from, the_num, the_to, true);
   }

   return false;
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
template<template<class T> class A, class T>
inline
DLLFileStatus DLLApplication<A,T>::update_status()
{
   // If this is a link only library, no need to make any build dirs etc.
   // If we do not do this, an empty ARCH_NAME dir will be created for a link only library
   // This was being worked around by setting __BuildPath to /dev/null
   if (isLinkOnlyLib())
      return DLLFileStatus();

   // If there is no build path, the global source path is to be used.
   // If there is no global source path, getloadFromFile() is to be used.
   // If there is no loaded from path, current working (.) is to be used.
   // Library path is where the library (.unso) will be copied into
   T path( getBuildPathString() );
   if( path.isEmpty() ) path = getLoadFromPathString();
   if( path.isEmpty() ) path = FULLSTOP;

   // always append $ARCH_NAME
   T arch(SLASH + getArchForBuild());
   if( !path.found( arch, path.length() - arch.length() )) path += arch;

   EV_RefString compilePath = expandingPath( path, getLoadFromPath() );

   // So, can not access any path to be written to (i.e compiled into)
   my_cmpPathStat = DLLFileStatus::checkNMakeDirectory( compilePath );
   my_libPathStat = DLLFileStatus::checkNMakeDirectory( getLibraryPathFullname() );

   DLLFileStatus status( my_cmpPathStat + my_libPathStat );
   for( unsigned jj = 0; jj < getNumSourceFiles(); ++jj )
      if( access( getSourceFileFullname( jj ), F_OK ) == -1 )
      {
         status += DLLFileStatus::MISSING;
         my_sourceFiles[jj].my_miss = true;
      }
      else my_sourceFiles[jj].my_miss = false;


   return status;
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
bool DLLApplication<A,T>::isLinkOnlyLib() const
{
   if (getLibraryPath() == nullptr)
      return false;
   if (getNumIncludeFiles() > 0)
      return false;
   if (getNumCompilerFlags() > 0)
      return false;
   if (getNumSourceFiles() > 0)
      return false;

   return true;
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
DLLFileStatus DLLApplication<A,T>::update_status( EV_RefString& the_err )
{
   the_err.destroy();
   DLLFileStatus stat = update_status();
   EV_RefString  err;
   if( !stat.ok() ) the_err = compileStatusMsg( err );
   return stat;
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
EV_RefString DLLApplication<A,T>::compileStatusMsg( const EV_RefString& the_err ) const
{
   bool missing = false;
   EV_RefString buf;
   for( unsigned jj = 0; jj < getNumSourceFiles(); ++jj )
   {
      if( my_sourceFiles[jj].my_miss )
      {
         buf += "    missing  ";
         missing = true;
      }
      else
         buf += "             ";
      buf += getSourceFileFullname( jj, false ) + EOLINE;
   }

   if( my_libPathStat.ok() && my_cmpPathStat.ok() && !missing ) return "";

   EV_RefString err = "Dynamic Link Application Methods:\n";
   err += "   Library Path\t= " + getLibraryPathFullname() + EOLINE;
   if( getBuildPathString().hasString() )
      err += "   Build Path\t= " + getBuildPathFullname() + EOLINE;
   err += "   Library Name\t= " + getJustLibraryName() + EOLINE + EOLINE;

   if( !my_libPathStat.ok() )
      err += "   Unable to access the library path." + EOLINE;

   if( !my_cmpPathStat.ok() )
      err += "   Unable to access the compiled path." + EOLINE;

   if( the_err.hasString() ) err += the_err + EOLINE;

   if( missing ) err += "   Some files are missing." + EOLINE + EOLINE + buf;
   return err;
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
bool DLLApplication<A,T>::missingSource() const
{
   for( unsigned jj = 0; jj < getNumSourceFiles(); ++jj )
      if( my_sourceFiles[jj].my_miss ) return true;
   return false;
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
EV_RefString DLLApplication<A,T>::listMissingFile() const
{
   EV_RefString str;
   bool newline = false;
   for( unsigned jj = 0; jj < getNumSourceFiles(); ++jj )
      if( my_sourceFiles[jj].my_miss )
      {
         str.concatSprintf( "%s      %s is missing.", newline ? "\n" : "",
                            getSourceFile( jj, false ));
         newline = true;
      }
   return str;
}


//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
bool DLLApplication<A,T>::accessLibraryPath() const
{
   return( DLLFileStatus::checkNMakeDirectory( getLibraryPathFullname() ).ok() );
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
DLLFileStatus DLLApplication<A,T>::compileStatus() const
{
   DLLFileStatus status( DLLFileStatus::OK );
   if( missingSource() ) status += DLLFileStatus::MISSING;
   return status + my_cmpPathStat + my_libPathStat;
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
EV_RefString DLLApplication<A,T>::genCfgStr4Script() const
{
   unsigned     total = 4;   // Type of flags
   const char*  ln    = ( CompileUnderSystem::LinkerOption4Compiler(
                             CompileUnderSystem::CurrentSystem() ));
   EV_RefString flg("#!G");
   EV_RefString str;

   for( unsigned ee = 0; ee < total; ++ee )
      for( unsigned ii = 0; ii < getConfigInfoTotal(InfoEnum( ee )); ++ii )
      {
         str += flg + flagString( InfoEnum( ee ));
         if( InfoEnum( ee ) == LINKPATH ) str += ln; 
         if( InfoEnum( ee ) == INCLPATH ) str += "-I";
         str += getConfigInfoString( InfoEnum( ee ), ii ).getString() + EOLINE;
      }

   // add depends on include paths
   for (unsigned num = 0; num < getNumDependsOnIncPaths(); ++num)
      str += flg + flagString(INCLPATH) + "-I" + getDependsOnIncPath(num) + EOLINE;

   // add depends on libs with -L and -l options
   for (unsigned num = 0; num < getNumDependsOnNames(); ++num) {
      char path[1028];
      strcpy(path, getDependsOnName(num));
      if (strlen(path) <= strlen(PREFIX) + strlen(EXTENSION))
         continue;

      char *name = strrchr(path, '/'); *name = '\0'; // get the path
      char *file = name + 1 + strlen(PREFIX);        // skip lib prefix
      file[strlen(file) - strlen(POSTFIX)] = '\0';   // remove .so postfix
      str += flg + flagString(LINKPATH) + "-L" + path + " -l" + file + EOLINE;
   }

   return str;
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
EV_RefString DLLApplication<A,T>::genHdrStr4Script( const EV_RefString& the_ltxhome,
                                                    bool                the_common ) const
{
   EV_RefString str;

   if( the_common )
      str += "#!LTX " + the_ltxhome + EOLINE;

   str += "#!LIB " + getLibraryNameFullname( true, NULL, false ) + EOLINE;
   str += "#!BLD " + getBuildPathFullname() + EOLINE;
   str += "#!ARC " + getArchForBuild() + EOLINE;
   str += "#!TYP "; str += getLibraryTypeName() + EOLINE;

   if (my_dirty != Appl_None) { // to force relink or recompile of all files
      str += "#!OPT ";
      str += (my_dirty == Appl_Recompile ? "RECOMPILE" : "RELINK") + EOLINE;
   }

   for( unsigned ii = 0; ii < getNumIncludeFiles(); ++ii )
      str += "#!HDR" + SPACE + getIncludeFile( ii ) + EOLINE;

   return str;
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
EV_RefString DLLApplication<A,T>::genSrcStr4Script() const
{
   EV_RefString src( "#!S" );
   EV_RefString str;
   for( unsigned ss = 0; ss < getNumSourceFiles(); ++ss )
   {
      str += "#!SRC " + getSourceFileFullname( ss ) + EOLINE;
      for( unsigned cc = 0; cc < getNumCompilerFlagsOfSource( ss ); ++cc )
         str += ( src + flagString( COMPILER ) +
                  getCompilerFlagOfSource( ss, cc ) + EOLINE );

      if (isSourceFileDirty(ss))
         str += "#!SRE 1" + EOLINE; // to force recompile
   }
   return str;
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
bool DLLApplication<A,T>::library_lookup() const
{
   return bool( access( getLibraryNameFullname(), F_OK ) == 0 );
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
EV_RefString DLLApplication<A,T>::scriptNMFile( std::ostream&            the_os,
                                                const EV_RefString& the_ltxhome,
                                                const EV_RefString& the_path,
                                                EV_RefString&       the_libraries,
                                                bool                the_header ) const
{
   the_libraries = "";
   DLLFileStatus::checkNMakeDirectory( the_path );
   EV_RefString script;

   EV_RefString name( getLibraryNameString() );
   EV_RefString usc( the_path + SLASH + name + USC_EXT );
   the_libraries += " \\\n\t";
   the_libraries += PREFIX + name + EXTENSION;

   the_os << PREFIX << name << EXTENSION << ":";

   unsigned total = getNumSourceFiles();
   for( unsigned ss = 0; ss < total; ++ss )
   {
      EV_RefString srcName( getSourceFileFullname( ss ));
      the_os << " \\" << std::endl << "\t" << srcName;
   }

   the_os << std::endl << "\t\t@$(SCRIPT) " << usc << std::endl << std::endl;

   EV_RefString uscRst( genCfgStr4Script() + genSrcStr4Script() );
   script += ( genHdrStr4Script( the_ltxhome, the_header ) +
               uscRst );
   std::ofstream os( usc );
   os << genHdrStr4Script( the_ltxhome ) << uscRst;
   os.close();

   return script;
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
bool DLLApplication<A,T>::isSourceFileDirty(unsigned src) const
{
   SourceInfo *srcInfo = my_sourceFiles.get(src);
   return (srcInfo && srcInfo->my_dirty);
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
void DLLApplication<A,T>::setSourceFileDirty(unsigned src, bool dirty)
{
   SourceInfo *srcInfo = my_sourceFiles.get(src);
   if (srcInfo)
     srcInfo->my_dirty = dirty;
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
ApplDirtyType DLLApplication<A,T>::getDirty() const
{
   return my_dirty;
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
void DLLApplication<A,T>::setDirty(ApplDirtyType dirty)
{
   my_dirty = dirty;
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
void DLLApplication<A,T>::clearDirtyFlags()
{
   my_dirty = Appl_None;

   unsigned num = getNumSourceFiles();
   for (unsigned idx = 0; idx < num; ++idx) {
      SourceInfo *src = my_sourceFiles.get(idx);
      if (src)
         src->my_dirty = false;
   }
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
bool DLLApplication<A,T>::hasRelativePath() const
{
   const char *path = getLibraryPath();
   if (!path || path[0] != '/')
      return true;

   path = getBuildPath();
   if (!path || path[0] != '/')
      return true;

   for (unsigned idx = 0; idx < getNumIncludePaths(); ++idx) {
      path = getIncludePath(idx);
      if (path && path[0] != '/')
         return true;
   }
   for (unsigned idx = 0; idx < getNumLinkerPaths(); ++idx) {
      path = getLinkerPath(idx);
      if (path && path[0] != '/')
         return true;
   }
   for (unsigned idx = 0; idx < getNumSourceFiles(); ++idx) {
      const char *file = getSourceFile(idx, false);
      if (file && file[0] != '/')
         return true;
   }

   return false;
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
void DLLApplication<A,T>::updatePath(const char *newPath)
{
   if (!newPath || strcmp(newPath, getLoadFromPath()) == 0) // same path
      return;

   // update all relative paths to be relative to newPath

   EV_RefString relLoadPath;
   const char *libPath   = getLibraryPath();
   const char *buildPath = getBuildPath();

   // get the current load path relative to the newPath
   if (!libPath || !buildPath)
      relLoadPath = resolvingPath(newPath, getLoadFromPath());

   if (!libPath) // same as "."
      setLibraryPath(relLoadPath.getString());
   else if (libPath[0] != '/') {
      EV_RefString libFullPath(getLibraryPathFullname());
      EV_RefString relPath(resolvingPath(newPath, libFullPath.getString()));
      setLibraryPath(relPath.getString());
   }

   if (!buildPath) // same as "."
      setBuildPath(relLoadPath.getString());
   else if (buildPath[0] != '/') {
      EV_RefString buildFullPath(getBuildPathFullname());
      EV_RefString relPath(resolvingPath(newPath, buildFullPath.getString()));
      setBuildPath(relPath.getString());
   }

   for (unsigned idx = 0; idx < getNumIncludePaths(); ++idx) {
      const char *path = getIncludePath(idx);
      if (path && path[0] != '/') {
         EV_RefString incPath(getIncludePathFullname(idx));
         EV_RefString relPath(resolvingPath(newPath, incPath.getString()));
         replaceIncludePath(idx, relPath.isEmpty() ? "." : relPath.getString());
      }
   }
   for (unsigned idx = 0; idx < getNumLinkerPaths(); ++idx) {
      const char *path = getLinkerPath(idx);
      if (path && path[0] != '/') {
         EV_RefString linkPath(expandingPath(getLinkerPath(idx), getLoadFromPath()));
         EV_RefString relPath(resolvingPath(newPath, linkPath.getString()));
         replaceLinkerPath(idx, relPath.isEmpty() ? "." : relPath.getString());
      }
   }
   for (unsigned idx = 0; idx < getNumSourceFiles(); ++idx) {
      const char *file = getSourceFile(idx, false);
      if (file && file[0] != '/') {
         EV_RefString srcFile(getSourceFileFullname(idx));
         EV_RefString relPath(resolvingPath(newPath, srcFile.getString(), false, true));
         renameSourceFile(idx, relPath.getString(), false);
      }
   }

   setLoadFromPath(newPath);
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
void DLLApplication<A,T>::updateLinkerPath(const char *newPath)
{
   // same path
   if (!newPath || !getLoadFromPath() || strcmp(newPath, getLoadFromPath()) == 0)
      return;

   // update linker relative paths to be relative to newPath
   for (unsigned idx = 0; idx < getNumLinkerPaths(); ++idx) {
      const char *path = getLinkerPath(idx);
      if (path && path[0] != '/') {
         EV_RefString linkPath(expandingPath(getLinkerPath(idx), getLoadFromPath()));
         EV_RefString relPath(resolvingPath(newPath, linkPath.getString()));
         replaceLinkerPath(idx, relPath.isEmpty() ? "." : relPath.getString());
      }
   }
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
bool DLLApplication<A,T>::hasTargetFiles(const char *newPath) const
{
   if (!newPath)
      return false;

   // check .unso file
   const char *libPath = getLibraryPath();
   if (!libPath || libPath[0] != '/') { // relative
      EV_RefString curFile(getLibraryNameFullname());
      EV_RefString newFile(getLibraryNameFullname(true, newPath));
      if (curFile != newFile && access(newFile, F_OK) != -1) // file exists
         return true;
   }

   // Previously we checked the .o's here, but in the interest of correctness while under a time constraint,
   // copying the .un.so and not the .o's is correct with the downside beind that customers may take
   // longer to recompile.
   // If we add the .o's back in, we'll also want to check/copy the .d files as well.

   // check .h files
   for (unsigned idx = 0; idx < getNumIncludeFiles(); ++idx ) {
      int incIdx, srcIdx;
      EV_RefString curFile = includeFileFullname(idx, false, 0, &incIdx, &srcIdx);
      EV_RefString newFile = includeFileFullname(idx, newPath, incIdx, srcIdx);
      if (curFile != newFile && access(newFile, F_OK) != -1) // file exists
         return true;
   }

   // check .cpp files
   for (unsigned idx = 0; idx < getNumSourceFiles(); ++idx) {
      EV_RefString curFile = getSourceFileFullname(idx);
      EV_RefString newFile = getSourceFileFullname(idx, true, newPath);
      if (curFile != newFile && access(newFile, F_OK) != -1) // file exists
         return true;
   }

   return false;
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
EV_RefString DLLApplication<A,T>::copyFiles(const char *newPath, bool overwrite) const
{
   EV_RefString err;

   if (!newPath)
      return err;

   // copy files which have a relative path and
   // the new absolute path is different from the current absolute path
   // if the new file exists copy only if overwrite is true

   // copy .unso file
   const char *libPath = getLibraryPath();
   if (!libPath || libPath[0] != '/') { // relative
      EV_RefString curFile(getLibraryNameFullname());
      EV_RefString newFile(getLibraryNameFullname(true, newPath));
      if (!copyFile(curFile, newFile, overwrite, err))
         return err;
   }

   // See the comment in hasTargetFiles for why we are not copying the .o's

   // copy .h files
   for (unsigned idx = 0; idx < getNumIncludeFiles(); ++idx ) {
      int incIdx, srcIdx;
      EV_RefString curFile = includeFileFullname(idx, false, 0, &incIdx, &srcIdx);
      EV_RefString newFile = includeFileFullname(idx, newPath, incIdx, srcIdx);
      if (!copyFile(curFile, newFile, overwrite, err))
         return err;
   }

   // copy .cpp files
   for (unsigned idx = 0; idx < getNumSourceFiles(); ++idx) {
      EV_RefString curFile = getSourceFileFullname(idx);
      EV_RefString newFile = getSourceFileFullname(idx, true, newPath);
      if (!copyFile(curFile, newFile, overwrite, err))
         return err;
   }

   return err;
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
bool DLLApplication<A,T>::copyFile(const EV_RefString &from,
                                   const EV_RefString &to,
                                   bool                overwrite,
                                   EV_RefString       &err) const
{
   // no copy needed
   if (from == to || access(from, F_OK) == -1 || (!overwrite && access(to, F_OK) != -1))
      return true;

   // create the target directory if not exists
   EV_RefString toPath(to);
   toPath.replace(toPath.locate('/', 0, true), '\0');
   if (DLLFileStatus::checkNMakeDirectory(toPath).ok()) {
      DLLFileStatus::backupFile(to, true, true); // backup file if exists
      if (copying_a_file(from, to, "-pf"))       // copy the file
         return true;
      err.sprintf("File '%s' is not writable", to.getSafeString());
   }
   else
     err.sprintf("Directory '%s' is not writable", toPath.getSafeString());

   return false;
}


//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
EV_RefString DLLApplication<A,T>::getUnisonVersion()
{
   return MAKE_STRING(UTL_UNISON_VERSION);
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
bool DLLApplication<A,T>::validVersion(const char *filename, char *err, bool recompile)
{
   if (!filename || access(filename, F_OK ) == -1)
      return false;

   // get the current version
   EV_RefString  cur(getUnisonVersion());
   const char   *curVer   = cur.getSafeString();
   int           curMajor = atoi(curVer);

   // TODO maybe: This would make more sense to use libelf
   // or some other parsing library to get the string

   // Parse the file and do a byte search for UTL_UNISON_VERSION_KEY
   auto strm = stgcore::FileAPI::IFileStream(filename, stgcore::Encryption::StreamKey::CPPSource);
   bool valid = static_cast<bool>(*strm);
   boost::string_view searchStr = UTL_UNISON_VERSION_KEY;
   std::istream_iterator<char> it{*strm}, end {};
   auto searchEnd = searchStr.end();

   std::string version;
   for(; it != end;)
   {
      // Find the first character of the search string
      if (*it != searchStr[0])
      {
         ++it;
         continue;
      }

      // Iterate the search string for the key
      auto searchIt = searchStr.begin();
      for(; searchIt != searchEnd && it != end; ++searchIt)
      {
         if (*it != *searchIt)
            break;
         ++it;
      }
      // If we hit the end, we found the full string
      if (searchIt == searchEnd)
      {
         // Copy characters into version until we hit a null byte
         for(; it != end; ++it)
         {
            if (*it == '\0')
               break;
            version.push_back(*it);
         }
         break;
      }
   }

   // If version is not empty, we have a version from the file
   bool hasVer = !version.empty();

         // lib major revision is larger the the current major or
         // special cases like 1709 which supports 64-bit
   int major = atoi(version.c_str());
   if (version != curVer && (major > curMajor || major < 1709)) {
            if (err) {
               if (recompile)
                  sprintf(err, "%s (library rev %s different "
                         "from the current %s)\n", filename, version.c_str(), curVer);
               else
                  sprintf(err, "Cannot install the library due to different revisions. "
                               "Please recompile the library using "
                               "MethodCompiler -force option or by forcing in TestTool.\n\n"
                               "  Library: %s\n"
                               "  Current Revision       = %s\n"
                         "  Library Built Revision = %s\n", filename, curVer, version.c_str());
            }
            valid = false;
         }

   if (valid && !hasVer) { // no version info in the file
      if (err) {
         if (recompile)
            sprintf(err, "%s (library revision undefined)\n", filename);
         else
            sprintf(err, "Cannot install the library due to missing Unison revision info. "
                         "Please recompile the library using MethodCompiler -force option "
                         "or by forcing in TestTool.\n\n"
                         "  Library: %s\n"
                         "  Current Revision       = %s\n"
                         "  Library Built Revision = Undefined\n", filename, curVer);
      }
      return false;
   }

   return valid;
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
EV_RefString DLLApplication<A,T>::getAppLibName(const EV_RefString &unsoFilename)
{
   // get lib name from file name, e.g. return "ABC" for ".../libABC.un.so"

   EV_RefString name(unsoFilename);

   // remove path
   int loc = name.locate('/', 0, true);
   if (loc >= 0)
      name.removeHead(loc + 1);

   // remove prefix lib
   if (name.locate(PREFIX) == 0)
      name.removeHead(strlen(PREFIX));

   // remove file extension
   loc = name.locate(EXTENSION);
   if (loc >= 0)
      name.replace(loc, '\x0');

   return name;
}

//------------------------------------------------------------------------------
template<template<class T> class A, class T>
inline
void DLLApplication<A,T>::DebugDump( int the_indent ) const
{
   EV_RefString indent( the_indent, " " );
   const char* ln = ( CompileUnderSystem::LinkerOption4Compiler(
                         CompileUnderSystem::CurrentSystem() ));
   std::cout << "========================================"
        << "========================================"
        << std::endl << indent << "LibraryName: " << getLibraryNameString()
        << std::endl << indent << "LibraryFull: " << getLibraryNameFullname()
        << std::endl << indent << "LibraryPath: " << getLibraryPathString()
        << std::endl << indent << "LoadFromPath:" << getLoadFromPathString()
        << std::endl << indent << "BuildPath:   " << getBuildPathString()
        //<< std::endl << indent << "LibraryType: " << getLibraryTypeName()
        << std::endl;

   if( getNumIncludePaths() > 0 )
   {
      std::cout << indent << "IncludePaths:" << std::endl;
      for( unsigned ii = 0; ii < getNumIncludePaths(); ++ii )
         std::cout << indent << "  -I" << getIncludePathString( ii ) << std::endl;
   }

   if( getNumIncludeFiles() > 0 )
   {
      std::cout << indent << "IncludeFiles:" << std::endl;
      for( unsigned ii = 0; ii < getNumIncludeFiles(); ++ii )
         std::cout << indent << "  " << getIncludeFileString( ii ) << std::endl;
   }

   if( getNumLinkerPaths() > 0 )
   {
      std::cout << indent << "LinkerPaths:" << std::endl;
      for( unsigned ii = 0; ii < getNumLinkerPaths(); ++ii )
         std::cout << indent << "  " << ln << getLinkerPathString( ii ) << std::endl;
   }

   if( getNumLinkerFlags() > 0 )
   {
      std::cout << indent << "LinkerFlags:" << std::endl;
      for( unsigned ii = 0; ii < getNumLinkerFlags(); ++ii )
         std::cout << indent << "  " << getLinkerFlagString( ii ) << std::endl;
   }

   if( getNumCompilerFlags() > 0 )
   {
      std::cout << indent << "CompileFlags:" << std::endl;
      for( unsigned ii = 0; ii < getNumCompilerFlags(); ++ii )
         std::cout << indent << "  " << getCompilerFlagString( ii ) << std::endl;
   }

   if( getNumSourceFiles() > 0 )
   {
      std::cout << indent << "Sources:" << std::endl;
      for( unsigned ii = 0; ii < getNumSourceFiles(); ++ii )
      {
         std::cout << indent << "  " << getSourceFileString( ii ) << std::endl
              << indent << "    " << getSourceFileFullname( ii ) << std::endl
              << std::endl;
         for( unsigned jj = 0; jj < getNumCompilerFlagsOfSource( ii ); ++jj )
            std::cout << indent << "      " << getCompilerFlagOfSourceString( ii, jj ) << std::endl;
      }
   }

   std::cout << "----------------------------------------"
        << "----------------------------------------" << std::endl;
}

template<template<class T> class A, class T>
inline EV_RefString DLLApplication<A,T>::getIncludePaths() const
{
  namespace fs = boost::filesystem;
  unsigned     total = 4;   // Type of flags
  EV_RefString flg("#!G");
  EV_RefString str;

  fs::path base = getLoadFromPath() ? : "";
  for( unsigned ee = 0; ee < total; ++ee )
    for( unsigned ii = 0; ii < getConfigInfoTotal(InfoEnum( ee )); ++ii )
    {
      if( InfoEnum( ee ) == INCLPATH )
      {
        str += "-I";
        fs::path path = getConfigInfoString( InfoEnum( ee ), ii ).getString();
        if (path.c_str()[0] != '$' && path.is_relative())
          path = fs::weakly_canonical(fs::absolute(path, base));
        str += path.string().c_str();
        str += " ";
      }
    }

   // add depends on include paths

  for (unsigned num = 0; num < getNumDependsOnIncPaths(); ++num)
  {
    fs::path path = getDependsOnIncPath(num);
    if (path.c_str()[0] != '$' && path.is_relative())
      path = fs::weakly_canonical(fs::absolute(path, base));
    str += EV_RefString("-I") + path.string().c_str() + EV_RefString(" ");
  }

  return str;
}


template<template<class T> class A, class T>
inline string DLLApplication<A,T>::getMakefilePath() const
{
    string path = (const char *)whereToBuildIntoPath(true, 0, false);
    path += "/build/";
    path += getLibraryName();
    path += "/Makefile";

    return path;
}


template<template<class T> class A, class T>
inline void DLLApplication<A,T>::backupMakefile(const string &path) const
{
	const char *section = "### DO NOT EDIT THE SECTION BELOW";

	ifstream in(path.c_str());

	bool found = false;
	while (in.good() && !found)
	{
		string line;
		getline(in, line);

		if (line.find(section) != string::npos)
			found = true;
	}

	in.close();

	if (!found)
	{
		string newPath = path + ".original";
		rename(path.c_str(), newPath.c_str());
	}
}


template<template<class T> class A, class T>
inline bool DLLApplication<A,T>::writeMakefile(const EV_RefString &ltxPath, const EV_RefString &extraCflags, bool saveTmpFiles) const
{
    namespace fs = boost::filesystem;

    fs::path path = getMakefilePath();
    fs::path parentPath = path.parent_path();

    try
    {
        if (!fs::is_directory(parentPath) && !fs::create_directories(parentPath))
            return false;
    }
    catch(std::exception & ex)
    {
        // If we get an exception here, it's likely because is_directory failed due to permission denied
        // FIXME: Figure out how to report errors from all users of DLLApplication.cxx
        std::cerr << ex.what() << '\n';
        return false;
    }


    backupMakefile(path.string());

    ofstream out(path.string());
    if (!out.good())
        return false;

    writeHeader(out);
    writeLibRule(out, ltxPath, extraCflags, saveTmpFiles);
    writeFooter(out);

    // Finished

    if (!out.good())
    return false;

    out.close();
    return true;
}


template<template<class T> class A, class T>
inline void DLLApplication<A,T>::writeHeader(ofstream &out) const
{
    out << "#------------------------------------------------------------------------------" << endl;
    out << "#" << endl;
    out << "# Warning, any modification in this Makefile will be over-written by the" << endl;
    out << "# MethodCompiler. Customers can create \"Makefile.custom\", which will be" << endl;
    out << "# included by this Makefile, to set customized flags required to successfully" << endl;
    out << "# compile the method." << endl;
    out << "#" << endl;
    out << "# The two important targets in this makefile are:" << endl;
    out << "#	all   - build the library (if out of date)" << endl;
    out << "#	clean - remove the library and all intermediate files" << endl;
    out << "#" << endl;
    out << "# Version: 9" << endl;
    out << "#" << endl;
    out << "### DO NOT EDIT THE SECTION BELOW.  IT IS BEING GENERATED BY methodTool." << endl;
    out << "#" << endl;
    out << "#------------------------------------------------------------------------------" << endl;
    out << endl;

    // If we're compiling this file (DLLApplication) on CentOS 7, we don't need to use the compatibility version
    // This #if can be removed in M64BIT as the 64-bit compilers only use the native compiler version, and
    // not the cross compatibility version
    // Also tell GCC where to find executables etc.
    out << "CXX := " << MAKE_STRING(GCC_PATH) << "/g++ -B" << MAKE_STRING(GCC_PATH) << endl;
}

// putting Makefile.custom in the footer so user code happens after other targets
template<template<class T> class A, class T>
inline void DLLApplication<A,T>::writeFooter(ofstream &out) const
{
    EV_RefString the_path = whereToBuildIntoPath(true, 0, false);
    EV_RefString customExtension(".custom");
    EV_RefString customMkfile(the_path + "/Makefile" + customExtension);
    if (access(customMkfile, F_OK) == 0)
    {
        out << "#------------------------------------------------------------------------------" << endl;
        out << "# Including custom makefile" << endl;
        out << "include " << customMkfile << endl;
        out << "#------------------------------------------------------------------------------" << endl;
        out << "" << endl;
    }
}


// CENTOS 7 merge note: The -m64/-m32 and BUILD_BITS stuff is already here.
// Ignore changes from writeLibRule, writeHeader, writeObjRule

namespace
{
    // Figures out the value for LDFLAGS, inserts them into the stream
    template<template<class T> class A, class T>
    inline void OutputLinkerFlags(DLLApplication<A,T> const & appLib, std::ostream & out)
    {
        // Needed for GCC to know to use the correct ld.gold
        out << "-shared -Wl,-rpath='$$ORIGIN'";
        for (size_t it = 0; it < appLib.getNumLinkerPaths(); ++it)
        {
            std::string libPath = appLib.getLinkerPath(it);
            boost::algorithm::replace_all(libPath, "$", "$$");

            out << " -Wl,-R" << libPath;  // Add equal sign -Wl,-R=
        }

        for (size_t it = 0; it != appLib.getNumLinkerFlags(); ++it)
        {
            std::string libFlag = appLib.getLinkerFlag(it);
            boost::algorithm::replace_all(libFlag, "$", "$$");
            out << " " << libFlag;
        }

        for (size_t it = 0; it < appLib.getNumDependsOnNames(); ++it)
        {
            std::string path = appLib.getDependsOnName(it);
            size_t pos = path.rfind('/');
            if (pos == string::npos)    // Why can this happen ??
                continue;

            std::string file = path.substr(pos+4);  // Skip /lib
            file.erase(file.length()-3);        // Remove trailing .so
            path.erase(pos);

            out << " -L" << path << " -l" << file;
        }
    }

    // get includ paths of loaded plugins from $CUSTOMER_DIR/plugins/generic/required 
    std::string getPluginIncPaths()
    {
        std::vector<std::string> paths = UTL::Plugin::GetRequiredGenericPluginPaths();

        std::ostringstream strm;
        for (auto itr = paths.begin(); itr != paths.end(); ++itr)
            strm << "-I" << *itr << "/include ";

        return strm.str();
    }
    
    // Figures out the value for CXXFLAGS, inserts them into the stream
    template<template<class T> class A, class T>
    inline void OutputCompileFlags(DLLApplication<A,T> const & appLib, const EV_RefString &ltxPath, const EV_RefString &extraCflags, std::ostream & out, bool localFlags = true)
    {
        std::string incPath;

        EV_RefString ipath = appLib.getIncludePaths();
        const char *ptr = ipath;
        if (ptr)
        {
            incPath = ptr;
            boost::algorithm::replace_all(incPath, "$", "$$");
        }

        // Create the .pre preprocessed file.

        out << "-std=c++" << MAKE_STRING(CXX_STD_VERSION) << ' ';
        out << "-fno-gnu-unique ";
        out << MAKE_STRING(OPTIMIZATION_ARCH) << ' ';
        out << incPath
           << "-I" << ltxPath << "/unison/ltx/include "
           << getPluginIncPaths()
           << extraCflags;
        if (localFlags)
          out << " $(LOCAL_CFLAGS)";
        out << " -fPIC -Wwrite-strings -fnon-call-exceptions -fcheck-new -Werror -Wreturn-type";

        // Remove any -g's from the compiler flags, we'll add them ourselves
        for (size_t it = 0; it < appLib.getNumCompilerFlags(); ++it)
        {
            const char *flag = appLib.getCompilerFlag(it);
            if (!flag)
              continue;
            boost::string_view flagStr = flag;
            if (flagStr == "-g")
              continue;
            // We define the standard to use above and changing it is very dangerous as it
            // may lead to binary incompatibilities, undefined behavior, and very hard to track down bugs
            // So we remove anything that would override it from the customer. See SPR 182533 for details.
            if (flagStr.starts_with("-std="))
              continue;

            out << " " << flagStr;
        }          
    }

    inline std::string commonPathPrefix(std::vector<std::string> const & dirs)
    {
        std::string ret;
        if (dirs.empty())
            return ret;
        auto it = dirs.begin(), end = dirs.end();
        auto & compareString = *it;
        size_t maxCharactersCommon = compareString.length();
        ++it;
        for (; it != end; ++it)
        {
            auto pair = std::mismatch(compareString.begin(), compareString.end(), it->begin());
            auto len = pair.first - compareString.begin();
            if (len < maxCharactersCommon)
                maxCharactersCommon = len;
        }
        auto found = compareString.rfind('/', maxCharactersCommon);
        ret = compareString.substr(0 , found);
        return ret;
    }
}

template<template<class T> class A, class T>
inline std::vector<std::string> DLLApplication<A,T>::getSourceDestPaths() const
{
    std::vector<std::string> ret;

    std::string localDest = getLocalDestPath();
    std::pair<std::string, std::vector<std::string>> sourcesAndCommonPath = getSourcesSplitCommonPath();
    std::vector<std::string> const & sources = sourcesAndCommonPath.second;
    ret.reserve(sources.size());
    for(auto && source : sources)
    {
        ret.push_back(localDest + "/" + source);
    }

    return ret;
}

template<template<class T> class A, class T>
inline std::string DLLApplication<A,T>::getPathToRunMakefileFrom() const
{
    std::string ret;
    const char * loadPath = getLoadFromPath();

    if (loadPath)
        ret = loadPath;
    else
        ret = getSourcesSplitCommonPath().first;

    return ret;
}

template<template<class T> class A, class T>
inline std::pair<std::string, std::vector<std::string>> DLLApplication<A,T>::getSourcesSplitCommonPath() const
{
    std::pair<std::string, std::vector<std::string>> ret;
    // Generate the list of source files
    std::vector<std::string> & sources = ret.second;;
    for(size_t it = 0; it < getNumSourceFiles(); ++it)
        sources.emplace_back(getSourceFileFullname(it).getSafeString());

    ret.first = commonPathPrefix(sources);
    size_t len = ret.first.size();
    // If there was a common path, add +1 to the length to handle the /
    // We don't add the / to the commonPath variable though as it
    // looks cleaner with rules like $(BASE_PATH)/abc
    if (len)
        ++len;

    for(auto & source : sources)
    {
        source.erase(0, len);
    }
    return ret;
}

template<template<class T> class A, class T>
inline std::string DLLApplication<A,T>::getLocalDestPath() const
{
    std::stringstream strm;
    strm << getBuildPathFullname() << "/build/" << getLibraryName() << "/" << getArchForBuild();
    return strm.str();
}

template<template<class T> class A, class T>
inline void DLLApplication<A,T>::writeLibRule(ofstream &out, const EV_RefString &ltxPath, const EV_RefString &extraCflags, bool saveTmpFiles) const
{
    namespace fs = boost::filesystem;

    // Generate the list of source files
    std::pair<std::string, std::vector<std::string>> sourcesAndCommonPath = getSourcesSplitCommonPath();
    std::string const & commonPath = sourcesAndCommonPath.first;
    std::vector<std::string> const & sources = sourcesAndCommonPath.second;

    out << "PREPROCESSOR := " << ltxPath << "/bin/preprocessor\n";
    out << "LIBRARY := " << getLibFullname(true, 0, true) << "\n";
#if __x86_64__
    out << "BUILD_BITS := -m64" << endl;
#else
    out << "BUILD_BITS := -m32" << endl;
#endif
    out << "LDFLAGS := $(BUILD_BITS) ";
    OutputLinkerFlags(*this, out);
    out << "\n";

    out << "CXXFLAGS := $(BUILD_BITS) ";
    OutputCompileFlags(*this, ltxPath, extraCflags, out);
    out << "\n";

    out << "OPTIMIZATION_FLAGS := " << (strcmp(getLibraryTypeName(), "Debug") == 0 ? "-g -DDEBUG" : MAKE_STRING(OPTIMIZATION_LEVEL) " -DNDEBUG") << "\n";

    fs::path basePath = commonPath;
    fs::path buildPath = getLoadFromPath() ? : "";
    if (buildPath.empty())
        buildPath = basePath;

    fs::path relativeToBase = fs::relative(basePath,buildPath);
    fs::path localDestRelativeToBuildPath = fs::relative(getLocalDestPath(), buildPath);

    out << "BUILD_PATH := " << buildPath.string() << "\n";
    out << "LOCAL_DEST := " << getLocalDestPath() << "\n";
    out << "LOCAL_DEST_REL_BUILD_PATH := " << localDestRelativeToBuildPath.string() << "\n";
    out << "BASE_PATH := " << commonPath << "\n";
    out << "BUILD_RELATIVE_TO_BASE_PATH := " << relativeToBase.string() << "\n";
    out << "SOURCES := \\\n";


    for(auto && source : sources)
    {
        out << "\t" << source << " \\\n";
    }

    out << "\n";

    out << "II_SOURCES := $(addprefix $(LOCAL_DEST_REL_BUILD_PATH)/, $(addsuffix .ii.cpp, $(SOURCES)))\n"
        << "MID_SOURCES := $(addprefix $(LOCAL_DEST_REL_BUILD_PATH)/, $(addsuffix .mid.cpp, $(SOURCES)))\n"
        // Note: Order of the .o's matters! Enum data from the II .o needs to initialize before the mid.o
        // Amusingly, LD is broken in gcc 4.4 so we list them one way for old LD, the other way for new (correct) LD
        // This should be fixed without having to resort to this, but is non-trivial.
        << "OBJECTS := $(II_SOURCES:.cpp=.o) $(MID_SOURCES:.cpp=.o)\n"
        << "DEPEND_FILES := $(addprefix $(LOCAL_DEST_REL_BUILD_PATH)/,$(addsuffix .d,$(SOURCES)))\n\n"
        << "PRE_FILES := $(addprefix $(LOCAL_DEST_REL_BUILD_PATH)/,$(addsuffix .pre,$(SOURCES)))\n\n";

    out << "SECONDARY_FILES := \\\n"
        << "\t$(DEPEND_FILES) \\\n"
        << "\t$(PRE_FILES) \\\n"
        << "\t$(II_SOURCES) \\\n"
        << "\t$(MID_SOURCES)\n\n";

    out << ".SECONDARY: $(SECONDARY_FILES)\n\n";

    out << "all:: $(LIBRARY)\n\n"
        << "first_rule: all\n\n";

    out << "$(LIBRARY): $(OBJECTS)\n"
        << "\tmkdir -p $(dir $@)\n"
        << "\t$(CXX) -fuse-ld=gold -o $@ $^ $(LDFLAGS)\n";

    if (strcmp(getLibraryTypeName(), "Optimized") == 0)
        out << "\t/usr/bin/strip --strip-debug $@\n";

    out << "\n";

    // See http://make.mad-scientist.net/papers/advanced-auto-dependency-generation/ for details
    // on dependency handling
    // Note, we pass OPTIMIZATION_FLAGS here so that -DDEBUG or -DNDEBUG are applied during preprocessing
    out << "$(LOCAL_DEST_REL_BUILD_PATH)/%.pre: $(BASE_PATH)/%\n"
        <<     "\tmkdir -p $(dir $@)\n"
        <<     "\t$(CXX) -E $(OPTIMIZATION_FLAGS) $(CXXFLAGS) $(<:$(BASE_PATH)/%=$(BUILD_RELATIVE_TO_BASE_PATH)/%) -o $@ -MMD -MP -MT $(@:$(BASE_PATH)/%=$(BUILD_RELATIVE_TO_BASE_PATH)/%) -MF $(@:%.pre=%.Td)\n"
        <<     "\tmv $(@:%.pre=%.Td) $(@:%.pre=%.d)\n\n";

    out << "%.mid.cpp %.ii.cpp: %.pre\n"
        <<     "\t$(PREPROCESSOR) $< $(<:%.pre=%.ii.cpp) $(<:%.pre=%.mid.cpp)\n";
    if (!saveTmpFiles)
        out << "\trm $<\n";
    out << "\n";

    // .ii.o - main .o file
    out << "%.ii.o: %.ii.cpp\n"
        <<     "\t$(PRECXX) $(CXX) -c -fpreprocessed $(CXXFLAGS) $(OPTIMIZATION_FLAGS) -o $@ $^\n";

    if (strcmp(getLibraryTypeName(), "Optimized") == 0)
        out << "\t/usr/bin/strip --strip-debug $@\n";

    if (!saveTmpFiles)
        out << "\trm $^\n";
    out << "\n";

    // .mid.o - mid data .o
    out << "%.mid.o: %.mid.cpp\n"
        <<     "\t$(PRECXX) $(CXX) -c $(CXXFLAGS) " << MAKE_STRING(OPTIMIZATION_LEVEL) << " -DNDEBUG -o $@ $^\n";

    if (strcmp(getLibraryTypeName(), "Optimized") == 0)
        out << "\t/usr/bin/strip --strip-debug $@\n";

    if (!saveTmpFiles)
        out << "\trm $^\n";
    out << "\n";

    out << ".PHONY: all clean prebuild compile library depend\n"
        << "clean::\n"
        <<     "\trm -f $(LIBRARY) $(OBJECTS) $(MID_OBJECTS) $(SECONDARY_FILES)\n\n"
        << "prebuild: $(II_SOURCES) $(MID_SOURCES)\n\n"
        << "compile: $(OBJECTS)\n\n"
        << "library: $(LIBRARY)\n\n"
        << "depend: $(PRE_FILES)\n\n";

    out << "ifneq (clean,$(filter clean, $(MAKECMDGOALS)))\n"
        << "-include $(DEPEND_FILES)\n"
        << "else\n"
        << ".NOTPARALLEL:\n"
        << "endif\n\n";
}



template<template<class T> class A, class T>
inline AppLibCompileInfo DLLApplication<A,T>::getCompileInfo(const EV_RefString &ltxPath) const
{
    namespace fs = boost::filesystem;
    AppLibCompileInfo ret {};
    std::stringstream strm;
    OutputCompileFlags(*this, ltxPath, "", strm, false);
    ret.flags = strm.str();

    std::pair<std::string, std::vector<std::string>> sourcesAndCommonPath = getSourcesSplitCommonPath();
    std::string const & commonPath = sourcesAndCommonPath.first;
    std::vector<std::string> const & sources = sourcesAndCommonPath.second;

    fs::path basePath = commonPath;
    fs::path buildPath = getLoadFromPath() ? : "";
    if (buildPath.empty())
        buildPath = basePath;

    ret.workingDir = buildPath.string();

    fs::path relativeToBase = fs::relative(basePath,buildPath);

    for(auto & source : sources)
        ret.sources.emplace_back((relativeToBase / source).string());

    return ret;
}


template<template<class T> class A, class T>
inline std::string DLLApplication<A,T>::locateDependsOn(const EV_RefString &libName, DLLSearchPath<A,T> const& searchPaths) const
{
     // If we have a .so (not .un.so) listed in the DependsOn list,
     // search for it and add it to the fuse mount
     // We search in LinkerPaths / arch_name, LinkerPaths (without arch_name), and the search_paths / arch_name
    namespace fs = boost::filesystem;
    fs::path filename = libName.getStringSafe();
    fs::path arch = CompileUnderSystem::CurSystemSubdir().getSafeString();
    fs::path basePath = getLibraryPathFullname().getSafeString();
    fs::path found;
    auto pathCount = getNumLinkerPaths();
    for(size_t it = 0; it < pathCount; it++)
    {
        const char * path = getLinkerPath(it);
        if (!path)
            continue;
        try
        {
            fs::path searchDir = fs::weakly_canonical(fs::absolute(path, basePath));
            // LinkerPath / ARCH_NAME / file
            {
                fs::path searchFile = searchDir / arch / filename;
                if (fs::exists(searchFile))
                {
                    found = std::move(searchFile);
                    break;
                }
            }
            // LinkerPath / file
            {
                fs::path searchFile = searchDir / filename;
                if (fs::exists(searchFile))
                {
                    found = std::move(searchFile);
                    break;
                }
            }
        }
        catch(std::exception&)
        {
        }        
    }
    if (found.empty())
    {
        const char * dfltPath = getLoadFromPath();
        auto count = searchPaths.numLoadedPaths();
        for(unsigned it = 0; it < count; ++it)
        {
            auto searchPath = searchPaths.getLoadedPath(it);
            auto path = expanding_path(searchPath, dfltPath);
            if (!path)
                continue;
            fs::path searchFile = fs::path(path) / arch / filename;
            if (fs::exists(searchFile))
            {
                found = std::move(searchFile);
                break;
            }
       }
    }
    return found.string();
}


#if !defined(PHASE_BUILD_PREP) && !defined(STAND_ALONE)
template class DLLApplication<SMemArray, SM_RefString>;
#endif

template class DLLApplication<VMemArray, EV_RefString>;
