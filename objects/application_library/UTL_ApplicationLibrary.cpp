////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation   2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#include <sys/stat.h>
#include <sstream>
#include <map>
#include <queue>
#include <set>
#include <UTL_ApplicationLibrary.h>
#include <TestProg.hxx>
#include <DLL_Installation.hxx>
#include <EVSOExtRef.hxx>
#include "4gl/class/ExternalRef/EVSOToBeInstalled.hxx"
#include <HPObj4Shm.hxx>
#include <filestuff.h>
#include <object_load.hxx>
#include <dll_method.hxx>
#include <GhostExec.hxx>
#include <evxa/ProgramControl.hxx>
#include <linux/version.h>
#include "EV_TesterName.hxx"
#include "UnisonVersion.h"
#include <boost/utility/string_view.hpp>
#include <boost/filesystem.hpp>
#include "restricted_file_access/Server.h"

using namespace std;
namespace fs = boost::filesystem;

namespace
{
std::string prependMountPoint(const char* basePath, const char* mount_point)
{
    return string(mount_point ?: "") + string(basePath ?: "");
}
}

// CONSTANT DECLARATION ********************************************************
typedef DLLApplication<SMemArray, SM_RefString> SMemDllAppl;
const char *UTL_ApplicationLibrary::EXTENSION     = SMemDllAppl::EXTENSION;
const char *UTL_ApplicationLibrary::PREFIX        = SMemDllAppl::PREFIX;
const char *UTL_ApplicationLibrary::OLD_EXTENSION = SMemDllAppl::OLD_EXTENSION;

// CLASS DECLARATION ***********************************************************

UTL_ApplicationLibrary::UTL_ApplicationLibrary()
   : BaseSymbol( EV_APPL_LIB ),
     my_application(),
     my_loadLibrary(),
     my_dependsOnAppl(BASE_SYMBOL_SHMINFO),
     my_dependsOnUnso(BASE_SYMBOL_SHMINFO),
     my_visited(false),
     my_libTimeStamp(0)
{
   my_application.setLoadFromPath( dir_part(( char* )getLoadFromFile() ));
}

//------------------------------------------------------------------------------
UTL_ApplicationLibrary::UTL_ApplicationLibrary( const char* the_name, const char * from_aio_path )
   : BaseSymbol( the_name, EV_APPL_LIB ),
     my_application(),
     my_loadLibrary(),
     my_dependsOnAppl(BASE_SYMBOL_SHMINFO),
     my_dependsOnUnso(BASE_SYMBOL_SHMINFO),
     my_visited(false),
     libraryLoaded(false),
     my_libTimeStamp(0)
{
   setLibraryName( the_name );
   if (from_aio_path)
      PutAioLoadFromFile(from_aio_path);
   my_application.setLoadFromPath( dir_part(( char* )getLoadFromFile() ));
}

//------------------------------------------------------------------------------
UTL_ApplicationLibrary::UTL_ApplicationLibrary( const UTL_ApplicationLibrary& the_lib )
   : BaseSymbol( EV_APPL_LIB ),
     my_application(),
     my_loadLibrary(),
     my_dependsOnAppl(BASE_SYMBOL_SHMINFO, 1, the_lib.getNumDependsOnAppl()),
     my_dependsOnUnso(BASE_SYMBOL_SHMINFO, 1, the_lib.getNumDependsOnUnso())
{
   operator=( the_lib );
}

//------------------------------------------------------------------------------
UTL_ApplicationLibrary& UTL_ApplicationLibrary::operator=( const UTL_ApplicationLibrary& the_lib )
{
   CopyPrivacyFields(&the_lib);
   my_application   = the_lib.my_application;
   my_loadLibrary   = the_lib.my_loadLibrary;
   my_dependsOnAppl = the_lib.my_dependsOnAppl;
   my_visited       = the_lib.my_visited;
   libraryLoaded       = the_lib.libraryLoaded;
   my_libTimeStamp  = the_lib.my_libTimeStamp;

   for (int idx = the_lib.my_dependsOnAppl.LargestDefined(); idx >= 0; --idx)
      my_dependsOnAppl[idx]->AddAncestor(this);

   for (int idx = the_lib.my_dependsOnUnso.LargestDefined(); idx >= 0; --idx)
      my_dependsOnUnso[idx].strcpy(the_lib.my_dependsOnUnso[idx].dref(), BASE_SYMBOL_SHMINFO);

   return *this;
}

//------------------------------------------------------------------------------
UTL_ApplicationLibrary::~UTL_ApplicationLibrary()
{
   unloadLibrary();
   clearDependsOn();
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
const char* UTL_ApplicationLibrary::getLibraryName() const
{
   return my_application.getLibraryName();
}

//------------------------------------------------------------------------------
const char* UTL_ApplicationLibrary::getLibraryPath() const
{
   return my_application.getLibraryPath();
}

//------------------------------------------------------------------------------
EV_RefString UTL_ApplicationLibrary::getLibraryPath(bool relative) const
{
   return my_application.getLibraryPath(relative);
}

//------------------------------------------------------------------------------
const char* UTL_ApplicationLibrary::getBuildPath() const
{
   return my_application.getBuildPath();
}

//------------------------------------------------------------------------------
bool UTL_ApplicationLibrary::isLibraryTypeOptimized() const
{
   return my_application.getLibraryType();
}

//------------------------------------------------------------------------------
unsigned UTL_ApplicationLibrary::getNumIncludePaths() const
{
   return my_application.getNumIncludePaths();
}

//------------------------------------------------------------------------------
const char* UTL_ApplicationLibrary::getIncludePath( unsigned the_index ) const
{
   return my_application.getIncludePath( the_index );
}

//------------------------------------------------------------------------------
unsigned UTL_ApplicationLibrary::getNumIncludeFiles() const
{
   return my_application.getNumIncludeFiles();
}

//------------------------------------------------------------------------------
const char* UTL_ApplicationLibrary::getIncludeFile( unsigned the_index ) const
{
   return my_application.getIncludeFile( the_index );
}

//------------------------------------------------------------------------------
unsigned UTL_ApplicationLibrary::getNumLinkerPaths() const
{
   return my_application.getNumLinkerPaths();
}

//------------------------------------------------------------------------------
const char* UTL_ApplicationLibrary::getLinkerPath( unsigned the_index ) const
{
   return my_application.getLinkerPath( the_index );
}

//------------------------------------------------------------------------------
unsigned UTL_ApplicationLibrary::getNumLinkerFlags() const
{
   return my_application.getNumLinkerFlags();
}

//------------------------------------------------------------------------------
const char* UTL_ApplicationLibrary::getLinkerFlag( unsigned the_index ) const
{
   return my_application.getLinkerFlag( the_index );
}

//------------------------------------------------------------------------------
unsigned UTL_ApplicationLibrary::getNumCompilerFlags() const
{
   return my_application.getNumCompilerFlags();
}

//------------------------------------------------------------------------------
const char* UTL_ApplicationLibrary::getCompilerFlag( unsigned the_index ) const
{
   return my_application.getCompilerFlag( the_index );
}

//------------------------------------------------------------------------------
unsigned UTL_ApplicationLibrary::getNumSourceFiles() const
{
   return my_application.getNumSourceFiles();
}

//------------------------------------------------------------------------------
const char* UTL_ApplicationLibrary::getSourceFile( unsigned the_src ) const
{
   return my_application.getSourceFile( the_src );
}

const char* UTL_ApplicationLibrary::getSourceFileString(unsigned src) const
{
   return my_application.getSourceFileString(src);
}

//------------------------------------------------------------------------------
EV_RefString UTL_ApplicationLibrary::getLibraryFullname( bool        the_resolved,
                                                         const char* the_from ) const
{
   return my_application.getLibraryNameFullname( the_resolved, the_from );
}

//------------------------------------------------------------------------------
EV_RefString UTL_ApplicationLibrary::getLibraryPathFullname( bool        the_resolved,
                                                             const char* the_from ) const
{
   return my_application.getLibraryPathFullname( the_resolved, the_from );
}

//------------------------------------------------------------------------------
EV_RefString UTL_ApplicationLibrary::getBuildPathFullname( bool        the_resolved,
                                                           const char* the_from ) const
{
   return my_application.getBuildPathFullname( the_resolved, the_from );
}

//------------------------------------------------------------------------------
EV_RefString UTL_ApplicationLibrary::getIncludePathFullname( unsigned    the_index,
                                                             bool        the_resolved,
                                                             const char* the_from ) const
{
   return my_application.getIncludePathFullname( the_index, the_resolved, the_from );
}

//------------------------------------------------------------------------------
EV_RefString UTL_ApplicationLibrary::getIncludeFileFullname( unsigned    the_index,
                                                             bool        the_resolved,
                                                             const char* the_from ) const
{
   return my_application.getIncludeFileFullname( the_index, the_resolved, the_from );
}

//------------------------------------------------------------------------------
EV_RefString UTL_ApplicationLibrary::getSourceFileFullname( unsigned    the_src,
                                                            bool        the_resolved,
                                                            const char* the_from ) const
{
   return my_application.getSourceFileFullname( the_src, the_resolved, the_from );
}

//------------------------------------------------------------------------------
EV_RefString UTL_ApplicationLibrary::getSourcePathFullname(unsigned    src,
                                                           bool        resolved,
                                                           const char* from) const
{
   return my_application.getSourcePathFullname(src, resolved, from);
}

//------------------------------------------------------------------------------
unsigned UTL_ApplicationLibrary::getNumCompilerFlagsOfSource(unsigned src) const
{
   return my_application.getNumCompilerFlagsOfSource(src);
}

//------------------------------------------------------------------------------
const char* UTL_ApplicationLibrary::getCompilerFlagOfSource(unsigned src, unsigned index) const
{
   return my_application.getCompilerFlagOfSource(src, index);
}

//------------------------------------------------------------------------------
unsigned UTL_ApplicationLibrary::getNumDependsOnAppl() const
{
   return my_dependsOnAppl.LargestDefined() + 1;
}

//------------------------------------------------------------------------------
unsigned UTL_ApplicationLibrary::getNumDependsOnUnso() const
{
   return my_dependsOnUnso.LargestDefined() + 1;
}

//------------------------------------------------------------------------------
UTL_ApplicationLibrary *UTL_ApplicationLibrary::getDependsOnAppl(unsigned index) const
{
   if (index < getNumDependsOnAppl())
      return my_dependsOnAppl[index].dref();
   return 0;
}

//------------------------------------------------------------------------------
const char *UTL_ApplicationLibrary::getDependsOnUnso(unsigned index) const
{
   if (index < getNumDependsOnUnso())
      return my_dependsOnUnso[index].dref();
   return 0;
}

//------------------------------------------------------------------------------
void UTL_ApplicationLibrary::setLibraryName( const char* the_name )
{
   my_application.setLibraryName( the_name );
}

//------------------------------------------------------------------------------
void UTL_ApplicationLibrary::setLibraryPath( const char* the_path, bool save )
{
   // save current library name to be used during unload
   if (save && !my_oldName.hasString() && getLibraryPath())
      my_oldName = getLibraryFullname();

   my_application.setLibraryPath( the_path );
}

//------------------------------------------------------------------------------
void UTL_ApplicationLibrary::setBuildPath( const char* the_path )
{
   my_application.setBuildPath( the_path );
}

//------------------------------------------------------------------------------
bool UTL_ApplicationLibrary::setLibraryType(bool optimized)
{
   return my_application.setLibraryType(optimized);
}

//------------------------------------------------------------------------------
void UTL_ApplicationLibrary::setLibType(bool optimized)
{
   my_application.setLibType(optimized);
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
bool UTL_ApplicationLibrary::addIncludePath( const char* the_path, bool addDuplicate )
{
   return my_application.addIncludePath( the_path, addDuplicate );
}

//------------------------------------------------------------------------------
bool UTL_ApplicationLibrary::removeIncludePath( unsigned the_index )
{
   return my_application.removeIncludePath( the_index );
}

//------------------------------------------------------------------------------
bool UTL_ApplicationLibrary::replaceIncludePath( unsigned    the_index,
                                                 const char* the_path )
{
   return my_application.replaceIncludePath( the_index, the_path );
}

//------------------------------------------------------------------------------
bool UTL_ApplicationLibrary::moveIncludePath( unsigned the_from,
                                              unsigned the_num,
                                              unsigned the_to )
{
   return my_application.moveIncludePath( the_from, the_num, the_to );
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
bool UTL_ApplicationLibrary::addIncludeFile( const char* the_file )
{
   return my_application.addIncludeFile( the_file );
}

//------------------------------------------------------------------------------
ApplLibReturnCode UTL_ApplicationLibrary::addIncludeFileFullname( const char* the_file,
                                                     bool        the_relative )
{
   return my_application.addIncludeFileFullname( the_file, the_relative );
}

//------------------------------------------------------------------------------
bool UTL_ApplicationLibrary::removeIncludeFile( unsigned the_index )
{
   return my_application.removeIncludeFile( the_index );
}

//------------------------------------------------------------------------------
bool UTL_ApplicationLibrary::replaceIncludeFile( unsigned    the_index,
                                                 const char* the_file )
{
   return my_application.replaceIncludeFile( the_index, the_file );
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
bool UTL_ApplicationLibrary::addLinkerPath( const char* the_path, bool addDuplicate )
{
   return my_application.addLinkerPath( the_path, addDuplicate );
}

//------------------------------------------------------------------------------
bool UTL_ApplicationLibrary::removeLinkerPath( unsigned the_index )
{
   return my_application.removeLinkerPath( the_index );
}

//------------------------------------------------------------------------------
bool UTL_ApplicationLibrary::replaceLinkerPath( unsigned    the_index,
                                                const char* the_path )
{
   return my_application.replaceLinkerPath( the_index, the_path );
}

//------------------------------------------------------------------------------
bool UTL_ApplicationLibrary::moveLinkerPath( unsigned the_from,
                                             unsigned the_num,
                                             unsigned the_to )
{
   return my_application.moveLinkerPath( the_from, the_num, the_to );
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
bool UTL_ApplicationLibrary::addLinkerFlag( const char* the_flag )
{
   return my_application.addLinkerFlag( the_flag );
}

//------------------------------------------------------------------------------
bool UTL_ApplicationLibrary::removeLinkerFlag( unsigned the_index )
{
   return my_application.removeLinkerFlag( the_index );
}

//------------------------------------------------------------------------------
bool UTL_ApplicationLibrary::replaceLinkerFlag( unsigned    the_index,
                                                const char* the_flag )
{
   return my_application.replaceLinkerFlag( the_index, the_flag );
}

//------------------------------------------------------------------------------
bool UTL_ApplicationLibrary::moveLinkerFlag( unsigned the_from,
                                             unsigned the_num,
                                             unsigned the_to )
{
   return my_application.moveLinkerFlag( the_from, the_num, the_to );
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
bool UTL_ApplicationLibrary::addCompilerFlag( const char* the_flag )
{
   return my_application.addCompilerFlag( the_flag );
}

//------------------------------------------------------------------------------
bool UTL_ApplicationLibrary::removeCompilerFlag( unsigned the_index )
{
   return my_application.removeCompilerFlag( the_index );
}

//------------------------------------------------------------------------------
bool UTL_ApplicationLibrary::replaceCompilerFlag( unsigned    the_index,
                                                  const char* the_flag )
{
   return my_application.replaceCompilerFlag( the_index, the_flag );
}

//------------------------------------------------------------------------------
bool UTL_ApplicationLibrary::moveCompilerFlag( unsigned the_from,
                                               unsigned the_num,
                                               unsigned the_to )
{
   return my_application.moveCompilerFlag( the_from, the_num, the_to );
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
bool UTL_ApplicationLibrary::addSourceFile( const char* the_name )
{
   return my_application.addSourceFile( the_name );
}

//------------------------------------------------------------------------------
ApplLibReturnCode UTL_ApplicationLibrary::addSourceFileFullname( const char* the_file,
                                                     bool        the_relative )
{
   return my_application.addSourceFileFullname( the_file, the_relative );
}

//------------------------------------------------------------------------------
bool UTL_ApplicationLibrary::removeSourceFile( unsigned the_index )
{
   return my_application.removeSourceFile( the_index );
}

//------------------------------------------------------------------------------
bool UTL_ApplicationLibrary::renameSourceFile( unsigned    the_index,
                                               const char* the_file )
{
   return my_application.renameSourceFile( the_index, the_file );
}

//------------------------------------------------------------------------------
bool UTL_ApplicationLibrary::addDependsOnAppl(UTL_ApplicationLibrary *appl)
{
   return addDependsOnAppl(appl, true);
}

//------------------------------------------------------------------------------
bool UTL_ApplicationLibrary::addDependsOnUnso(const char *unsoFile)
{
   return addDependsOnUnso(unsoFile, true);
}

//------------------------------------------------------------------------------
bool UTL_ApplicationLibrary::addDependsOnAppl(UTL_ApplicationLibrary *appl, bool setDirty)
{
   // check for duplicate and circular dependency
   if (!validDependsOnAppl(appl))
      return false;

   appl->AddAncestor(this);
   my_dependsOnAppl[getNumDependsOnAppl()] = *appl;

   if (setDirty && my_application.getDirty() == Appl_None)
      my_application.setDirty(Appl_Relink);
   return true;
}

//------------------------------------------------------------------------------
bool UTL_ApplicationLibrary::addDependsOnUnso(const char *unsoFile, bool setDirty)
{
   // check file name
   // depends on can be .un.so or .so
   if (!validFileName(unsoFile, false))
      return false;

   my_dependsOnUnso[getNumDependsOnUnso()].strcpy(unsoFile, BASE_SYMBOL_SHMINFO);

   if (setDirty && my_application.getDirty() == Appl_None)
      my_application.setDirty(Appl_Relink);
   return true;
}

//------------------------------------------------------------------------------
bool UTL_ApplicationLibrary::validFileName(const char *unsoFile, bool unsoOnly) const
{
   // check for duplicate file name
   int numDependsOnUnso = getNumDependsOnUnso();
   for (int idx = 0; idx < numDependsOnUnso; ++idx) {
      if (strcmp(my_dependsOnUnso[idx].dref(), unsoFile) == 0) {
         char buf[512];
         sprintf(buf, "Cannot add duplicate DependsOnLibrary '%s' to ApplicationLibrary '%s'",
                 unsoFile, GetFullName());
         tr_error_handler(EVERROR, DYNAMIC_LINK_MID, TR, "ERROR_1_STR", 0,
                          __FILE__, __LINE__, buf);
         return false;
      }
   }

   bool        valid = true;

   std::stringstream msg;
   if (!unsoFile)
   {
      msg << " No name specified.";
      valid = false;
   }
   else
   {
      boost::string_view file = unsoFile;
      boost::string_view extension = unsoOnly ? EXTENSION : ".so";
      if (file.starts_with(PREFIX) && file.ends_with(extension))
      {
         // If we have a .so (not .un.so) listed in the DependsOn list,
         // search for it and add it to the fuse mount
         // We search in LinkerPaths / arch_name, LinkerPaths (without arch_name), and the search_paths / arch_name
         if (!file.ends_with(EXTENSION))
         {
            UTL_ApplLibSearchPath * srchPath = EV_CURTP->getSearchPath();
            std::string found = my_application.locateDependsOn(unsoFile, srchPath->getPaths());

            if (!found.empty())
            {
               #ifdef PHASE_EXEC_LIB
               stgcore::RestrictedFileAccessServer::AddFile(found);
               #endif
               return true;
            }
         }

         UTL_ApplLibSearchPath *srchPath = EV_CURTP->getSearchPath();
         valid = (srchPath ? srchPath->getFoundLibIndex(unsoFile) >= 0 : false);
         if (!valid) {
            int index = srchPath ? srchPath->getFoundLibIndex(unsoFile, false) : -1;
            if (index < 0)
               msg << " Cannot find the file in the ApplicationLibrary search paths.";
            else
               msg << " Failed to load the file in the ApplicationLibrary search paths.";
         }
      }
      else
      {
         if (!file.starts_with(PREFIX))
            msg << " Library name did not begin with 'lib'.";
         
         if (!file.ends_with(extension))
            msg << " Library name did not end with '" << extension << "'.";

         valid = false;
      }
   }

   if (!valid) {
      char buf[512];
      sprintf(buf, "Invalid DependsOnLibrary '%s' is specified in the "
              "ApplicationLibrary '%s'.%s", unsoFile?:"", GetFullName(), msg.str().c_str());
      tr_error_handler(EVERROR, DYNAMIC_LINK_MID, TR, "ERROR_1_STR", 0,
                       __FILE__, __LINE__, buf);
   }
   return valid;
}

//------------------------------------------------------------------------------
bool UTL_ApplicationLibrary::removeDependsOnAppl(unsigned index)
{
   if (index >= getNumDependsOnAppl())
      return false;

   UTL_ApplicationLibrary *appl = getDependsOnAppl(index);
   if (appl)
     appl->DelAncestor(this);
   my_dependsOnAppl.Squeeze(index);

   if (my_application.getDirty() == Appl_None)
      my_application.setDirty(Appl_Relink);
   return true;
}

//------------------------------------------------------------------------------
bool UTL_ApplicationLibrary::removeDependsOnUnso(unsigned index)
{
   if (index >= getNumDependsOnUnso())
      return false;

   my_dependsOnUnso[index].free();
   my_dependsOnUnso.Squeeze(index);

   if (my_application.getDirty() == Appl_None)
      my_application.setDirty(Appl_Relink);
   return true;
}

//------------------------------------------------------------------------------
bool UTL_ApplicationLibrary::replaceDependsOnAppl(unsigned index, UTL_ApplicationLibrary *appl)
{
   if (!appl || index >= getNumDependsOnAppl())
      return false;

   UTL_ApplicationLibrary *curAppl = getDependsOnAppl(index);
   // check for duplicate and circular dependency
   if (!curAppl || !validDependsOnAppl(appl))
      return false;

   curAppl->DelAncestor(this);
   appl->AddAncestor(this);
   my_dependsOnAppl[index] = *appl;

   if (my_application.getDirty() == Appl_None)
      my_application.setDirty(Appl_Relink);
   return true;
}

//------------------------------------------------------------------------------
bool UTL_ApplicationLibrary::replaceDependsOnUnso(unsigned index, const char *unsoFile)
{
   if (!unsoFile || index >= getNumDependsOnUnso() || !validFileName(unsoFile))
      return false;

   my_dependsOnUnso[index].free();
   my_dependsOnUnso[index].strcpy(unsoFile, BASE_SYMBOL_SHMINFO);

   if (my_application.getDirty() == Appl_None)
      my_application.setDirty(Appl_Relink);
   return true;
}

//------------------------------------------------------------------------------
int UTL_ApplicationLibrary::prepareMove(int max, unsigned from,
                                        unsigned num, unsigned to,
                                        unsigned &fromIndex, unsigned &toIndex,
                                        unsigned &end) const
{
   // the move logic is from EV_AryBase<T,V>::move() for consistency

   if (from >= max)
      return -1;

   if (num == 0 || from == to)
      return 1;

   if (from + num > max)
      num = max - from;

   fromIndex = from;
   toIndex   = to;
   unsigned numIndex  = num;

   // make from larger than to
   if (from < to) {
      fromIndex = from + num;
      toIndex   = from;
      numIndex  = to - from;
   }

   end = fromIndex + numIndex;
   if (fromIndex >= end ||  // happens when 0xffffffff(-1) is passed in as "to"
       fromIndex >= max)
     return 1;

   return 0; // need to move
}

//------------------------------------------------------------------------------
bool UTL_ApplicationLibrary::moveDependsOnAppl(unsigned from, unsigned num, unsigned to)
{
   // the move logic is from EV_AryBase<T,V>::move() for consistency

   unsigned fromIndex, toIndex, end;
   int ret = prepareMove(getNumDependsOnAppl(), from, num, to, fromIndex, toIndex, end);
   if (ret < 0)      return false;
   else if (ret > 0) return true;

   // for each from entry to move
   for (unsigned idx = fromIndex; idx < end; ++idx) {
      UTL_ApplicationLibrary *save = my_dependsOnAppl[idx].dref();

      // shift right to make a space at toIdx
      unsigned toIdx = toIndex + (idx - fromIndex);
      for (unsigned tIdx = idx; tIdx > toIdx; --tIdx)
         my_dependsOnAppl[tIdx] = my_dependsOnAppl[tIdx - 1];

      my_dependsOnAppl[toIdx] = save;
   }

   if (my_application.getDirty() == Appl_None)
      my_application.setDirty(Appl_Relink);
   return true;
}

//------------------------------------------------------------------------------
bool UTL_ApplicationLibrary::moveDependsOnUnso(unsigned from, unsigned num, unsigned to)
{
   // the move logic is from EV_AryBase<T,V>::move() for consistency

   unsigned fromIndex, toIndex, end;
   int ret = prepareMove(getNumDependsOnUnso(), from, num, to, fromIndex, toIndex, end);
   if (ret < 0)      return false;
   else if (ret > 0) return true;

   // for each from entry to move
   for (unsigned idx = fromIndex; idx < end; ++idx) {
      sm_chrptr save;
      save = my_dependsOnUnso[idx];

      // shift right to make a space at toIdx
      unsigned toIdx = toIndex + (idx - fromIndex);
      for (unsigned tIdx = idx; tIdx > toIdx; --tIdx)
         my_dependsOnUnso[tIdx] = my_dependsOnUnso[tIdx - 1];

      my_dependsOnUnso[toIdx] = save;
   }

   if (my_application.getDirty() == Appl_None)
      my_application.setDirty(Appl_Relink);
   return true;
}

//------------------------------------------------------------------------------
void UTL_ApplicationLibrary::clearDependsOn()
{
   int numDependsOnAppl = getNumDependsOnAppl();
   for (int idx = 0; idx < numDependsOnAppl; ++idx) {
      UTL_ApplicationLibrary *appl = my_dependsOnAppl[idx].dref();
      if (appl)
         appl->DelAncestor(this);
   }
   my_dependsOnAppl.Zap();

   int numDependsOnUnso = getNumDependsOnUnso();
   for (int idx = 0; idx < numDependsOnUnso; ++idx)
      my_dependsOnUnso[idx].free();
   my_dependsOnUnso.Zap();

   if (my_application.getDirty() == Appl_None)
      my_application.setDirty(Appl_Relink);
}

//------------------------------------------------------------------------------
bool UTL_ApplicationLibrary::isDependsOn(const UTL_ApplicationLibrary *appl) const
{
   // check if appl is one of my dependsOns
   int numDependsOn = getNumDependsOnAppl();
   for (int idx = 0; idx < numDependsOn; ++idx) {
      UTL_ApplicationLibrary *dep = my_dependsOnAppl[idx].dref();
      if (dep && dep == appl)
         return true;
   }
   return false;
}

//------------------------------------------------------------------------------
void UTL_ApplicationLibrary::addDependsOnName(const char *appLibName)
{
   my_application.addDependsOnName(appLibName);
}

//------------------------------------------------------------------------------
void UTL_ApplicationLibrary::addDependsOnNameUnso(const char *unsoFile)
{
   my_application.addDependsOnNameUnso(unsoFile);
}

//------------------------------------------------------------------------------
bool UTL_ApplicationLibrary::validDependsOnAppl(const UTL_ApplicationLibrary *appl) const
{
   if (!appl)
      return false;

   // check for duplicate
   int numDependsOnAppl = getNumDependsOnAppl();
   for (int idx = 0; idx < numDependsOnAppl; ++idx) {
      if (my_dependsOnAppl[idx].dref() == appl) {
         char buf[512];
         sprintf(buf, "Cannot add duplicate DependsOnLibrary '%s' to ApplicationLibrary '%s'",
                 appl->GetFullName(), GetFullName());
         tr_error_handler(EVERROR, DYNAMIC_LINK_MID, TR, "ERROR_1_STR", 0,
                          __FILE__, __LINE__, buf);
         return false;
      }
   }

   // check for circular dependency
   if (appl->dependsOn(this)) {
      char buf[512];
      sprintf(buf, "Cannot add DependsOnLibrary '%s' to ApplicationLibrary '%s'"
              " due to circular dependency. '%s' already depends on '%s'.",
              appl->GetFullName(), GetFullName(), appl->GetFullName(), GetFullName());
      tr_error_handler(EVERROR, DYNAMIC_LINK_MID, TR, "ERROR_1_STR", 0,
                       __FILE__, __LINE__, buf);
      return false;
   }
   return true;
}

//------------------------------------------------------------------------------
bool UTL_ApplicationLibrary::dependsOn(const UTL_ApplicationLibrary *appl) const
{
   if (this == appl)
      return true;

   int numDependsOn = getNumDependsOnAppl();
   for (int idx = 0; idx < numDependsOn; ++idx) {
      UTL_ApplicationLibrary *dep = my_dependsOnAppl[idx].dref();
      if (dep && dep->dependsOn(appl))
         return true;
   }
   return false;
}

//------------------------------------------------------------------------------
void UTL_ApplicationLibrary::setDependsOnIncPaths(VMemDllAppl &vDll, const char* mount_point) const
{
   // add dependsOn app library include paths
   if (getNumDependsOnAppl() > 0) {
      // breath-first travese
      typedef queue<const UTL_ApplicationLibrary *> ApplQueue;
      ApplQueue depQueue;

      depQueue.push(this);
      while (!depQueue.empty()) {
         const UTL_ApplicationLibrary *appl = depQueue.front();

         // add include path
         if (appl != this) {
            int numIncPaths = appl->getNumIncludePaths();
            for (int num = 0; num < numIncPaths; ++num)
               vDll.addDependsOnIncPath(prependMountPoint(appl->getIncludePathFullname(num), mount_point).c_str());
         }

         // add dependents to the queue
         int numDependsOn = appl->getNumDependsOnAppl();
         for (int idx = 0; idx < numDependsOn; ++idx) {
            const UTL_ApplicationLibrary *dep = appl->my_dependsOnAppl[idx].dref();
            if (dep)
               depQueue.push(dep);
         }

         depQueue.pop(); // remove front
      }
   }

   // add the include paths of all search paths
   UTL_ApplLibSearchPath *srchPath = EV_CURTP->getSearchPath();
   if (getNumDependsOnUnso() > 0 && srchPath) {
      int numLibs = srchPath->getNumFoundLibs();
      for (int idx = 0; idx < numLibs; ++idx) {
         // get the path without arch name and lib name path if exists
         EV_RefString path, libNamePath;
         if (srchPath->getFoundIncPaths(idx, PREFIX, EXTENSION, path, libNamePath)) {
            // add include paths
            if (path.hasString())
               vDll.addDependsOnIncPath(prependMountPoint(path, mount_point).c_str());
            if (libNamePath.hasString())
               vDll.addDependsOnIncPath(prependMountPoint(libNamePath, mount_point).c_str());
         }
      }
   }
}

//------------------------------------------------------------------------------
void UTL_ApplicationLibrary::setDependsOnInfo(VMemDllAppl &vDll, const char* mount_point) const
{
   // clear array first
   vDll.clearDependsOnNames();
   vDll.clearDependsOnIncPaths();

   // add depends on app lib fullpath names
   int numDependsOn = getNumDependsOnAppl();
   for (int idx = 0; idx < numDependsOn; ++idx) {
      UTL_ApplicationLibrary *dep = my_dependsOnAppl[idx].dref();
      if (dep)
         vDll.addDependsOnName(prependMountPoint(dep->my_application.searchLibFullname().getSafeString(), mount_point).c_str());
   }

   // add depends on unso file names
   UTL_ApplLibSearchPath *srchPath = EV_CURTP->getSearchPath();
   int numDependsOnUnso = getNumDependsOnUnso();
   for (int idx = 0; idx < numDependsOnUnso; ++idx) {
      const char *filename = my_dependsOnUnso[idx].dref();
      if (filename) { // add fullpath file name
         int index = srchPath->getFoundLibIndex(filename);
         if (index >= 0)
            vDll.addDependsOnName(prependMountPoint(srchPath->getFoundLibFile(index), mount_point).c_str());
      }
   }

   // set depends on include paths
   setDependsOnIncPaths(vDll, mount_point);

   // check if any dependent's header file is changed
   struct stat tmpStat;
   if (vDll.getDirty() != Appl_Recompile &&
       stat(getLibraryFullname().getSafeString(), &tmpStat) >= 0 &&
       isHeaderFileDirty(tmpStat.st_mtime))
      vDll.setDirty(Appl_Recompile);
}

//------------------------------------------------------------------------------
DLLFileStatus UTL_ApplicationLibrary::generateLibrary( const char* the_cflags,
                                                       bool        the_compile ) const
{
   VMemDllAppl vDll = makeCopy();
   vDll.update_status();
   setDependsOnInfo(vDll, nullptr);

   EV_TesterName tn("appLibBuilder", false, false);
   EV_RefString ltx(tn.GetArchPath().c_str());
   EV_RefString ltxPath = CompileUnderSystem::CurrentSystem().archNameReplacement(ltx);

   vDll.writeMakefile(ltxPath, the_cflags, false);

   return vDll.generateLibrary( false, the_compile );
}

//------------------------------------------------------------------------------
AppLibCompileInfo UTL_ApplicationLibrary::getCompileInfo() const
{
   VMemDllAppl vDll = makeCopy();
   vDll.update_status();
   setDependsOnInfo(vDll, nullptr);

   EV_TesterName tn("appLibBuilder", false, false);
   EV_RefString ltx(tn.GetArchPath().c_str());
   EV_RefString ltxPath = CompileUnderSystem::CurrentSystem().archNameReplacement(ltx);

   return vDll.getCompileInfo(ltxPath);
}

//------------------------------------------------------------------------------
EV_RefString UTL_ApplicationLibrary::generateLibraryCommand( const char*    the_extraCFlags,
                                                             const char *   command,
                                                             const char *   make,
                                                             bool           parallel, 
                                                             const char *   mount_point)
{

    VMemDllAppl vDll = makeCopy();
    DLLFileStatus status = vDll.update_status();
    vDll.setLoadFromPath(prependMountPoint(getLoadFromPath(), mount_point).c_str());
    setDependsOnInfo(vDll, mount_point);

    // if write protection is on, only has unso files, and not need to compile then skip compile
    // this is for TI which links multiple standard unso files to keep them
    // as one component and puts the write protection
    if (status.is_set(DLLFileStatus::NO_WRITE) &&
        getNumSourceFiles() > 0                &&
        getNumDependsOnUnso() > 0              &&
        getNumDependsOnAppl() == 0 && !needCompilation())
    {
        struct stat tmpStat;
        // Test if lib file exists
        if (stat(getLoadedLibFullname().getSafeString(), &tmpStat) >= 0)
        {
            time_t libTime = tmpStat.st_mtime;
            int numDependsOnUnso = vDll.getNumDependsOnNames();
            int idx = 0;

            // check if any unso is newer than lib
            for ( ; idx < numDependsOnUnso; ++idx)
            {
                const char *file = vDll.getDependsOnName(idx);

                if (file && stat(file, &tmpStat) >= 0 && tmpStat.st_mtime > libTime)
                    break;
            }

            // If we iterated through all dependencies and none were out of date
            // we're going to skip this library...
            // Or so I'm assuming that's what this code does.
            if (idx == numDependsOnUnso)
                return "skip";
        }
    }

    EV_TesterName tn("appLibBuilder", false, false);
    EV_RefString ltx(tn.GetArchPath().c_str());
    EV_RefString ltxPath = CompileUnderSystem::CurrentSystem().archNameReplacement(ltx);

    vDll.writeMakefile(ltxPath, the_extraCFlags, false);

    // Generate a command with no rule so the caller can put it on themselves
    EV_RefString rval = vDll.generateLibraryCommand("", make, parallel);

    return rval;
}

//------------------------------------------------------------------------------
bool UTL_ApplicationLibrary::needCompilation() const
{
   // library needs rebuild
   if (my_application.getDirty() != Appl_None)
      return true;

   struct stat tmpStat;

   // lib file does not exist
   if (stat(getLoadedLibFullname().getSafeString(), &tmpStat) < 0)
      return true;

   time_t libTime = tmpStat.st_mtime;

   // for each source file
   for (unsigned int src = 0; src < getNumSourceFiles(); ++src) {
      // dirty bit is set
      if (my_application.isSourceFileDirty(src))
         return true;

      // compare the source file timestamp with the lib
      EV_RefString file(my_application.getSourceFileFullname(src));
      if (stat(file, &tmpStat) >= 0 && tmpStat.st_mtime > libTime)
         return true;
   }

   // compare the header file timestamp with the lib
   if (isHeaderFileDirty(libTime))
      return true;

   return false;
}

//------------------------------------------------------------------------------
bool UTL_ApplicationLibrary::needReloading() const
{
   struct stat tmpStat;

   // return true if the lib file exists and newer than the loaded time stamp
   return (stat(getLoadedLibFullname().getSafeString(), &tmpStat) >= 0 &&
           tmpStat.st_mtime > my_libTimeStamp);
}

//------------------------------------------------------------------------------
void UTL_ApplicationLibrary::updateLibTimeStamp()
{
   struct stat tmpStat;
   if (stat(getLoadedLibFullname().getSafeString(), &tmpStat) >= 0)
      my_libTimeStamp = tmpStat.st_mtime;
}

//------------------------------------------------------------------------------
bool UTL_ApplicationLibrary::isHeaderFileDirty(time_t libTime) const
{
   struct stat tmpStat;

   // compare the header file timestamp with the lib
   for (unsigned int hdr = 0; hdr < getNumIncludeFiles(); ++hdr) {
      EV_RefString file(my_application.getIncludeFileFullname(hdr));
      if (stat(file, &tmpStat) >= 0 && tmpStat.st_mtime > libTime)
         return true;
   }

   // check dependent's header files
   for (int idx = 0; idx < getNumDependsOnAppl(); ++idx) {
      UTL_ApplicationLibrary *appl = my_dependsOnAppl[idx].dref();
      if (appl && appl->isHeaderFileDirty(libTime))
         return true;
   }

   return false;
}

//------------------------------------------------------------------------------
bool UTL_ApplicationLibrary::loadLibrary(const char *filename,
                                         bool keepOld, bool print, bool *timeout)
{
   if (timeout) *timeout = false;
   EV_RefString file(filename ? EV_RefString(filename) : getLibraryFullname());
   if (keepOld && my_oldName.hasString())
      file = my_oldName;
   if (print)
      cout << "Loading " << file << endl;

   // check library version
   if (!validVersion(file))
      return false;

   // if timeout while waiting for utlrt to complete
   if (!link_dll_method(getLibraryName(), file)) {
      if (timeout) *timeout = true;
      return false;
   }

   int attempts = 0;
   while( attempts < 5 )
   {
      {
         SharedMemory::lock shmLock;
         int found_at = EV_CURTP->pos_dll_filename( file );
         if( found_at >= 0 ) {
            if (!keepOld)
               my_application.clearDirtyFlags();

            // update description if not set yet
            if (!getDescription()) {
               EVSODescription *desc = EV_CURTP->dll_description_position(found_at);
               if (desc) {
                  setDescription(desc);
                  desc->SetExternalRef(this);
               }
            }

            updateLibTimeStamp(); // update lib time stamp
            return true;
         }
         else if (EV_CURTP->status_installing_evso() < 0) // load fail
            return false;
      }
      ++attempts;
      sleep( 2 );
   }

   return false;
}

//------------------------------------------------------------------------------
bool UTL_ApplicationLibrary::unloadLibrary(bool keepOld, bool print)
{
   // if renamed or saved to a different path, need to unload the old library
   EV_RefString libFile(getLibraryFullname());
   const char *file = (my_oldName.hasString() ? my_oldName.getString()
                                              : libFile.getSafeString());
   if (print)
      cout << "Unloading " << file << endl;

   // timeout while waiting for utlrt to complete if done is false
   int done = close_dll_method(file, true);

   // clear oldName
   if (!keepOld && my_oldName.hasString())
      my_oldName = 0;

   my_libTimeStamp = 0;

   // LTE - if applib is reloaded, clear the test number cache
   // Doing this for both unload and load in case the load fails
   EV_CURTP->BumpTestNumberCacheTransactionCount();

   return done;
}

//------------------------------------------------------------------------------
void UTL_ApplicationLibrary::loadPrevLibrary(bool failed, bool print)
{
   const char *filename = 0;
   if (my_prevName.hasString()) {
      filename   = my_prevName.getString();
      my_oldName = my_prevName;

      if (my_application.getDirty() == Appl_None)
         my_application.setDirty(Appl_Relink);
   }

   loadLibrary(filename, false, print);

   if (failed)
      my_application.setDirty(Appl_Recompile);
}

//------------------------------------------------------------------------------
void UTL_ApplicationLibrary::unloadPrevLibrary(bool print)
{
   // unload the previous library
   if (my_oldName.isEmpty())
      my_oldName = my_prevName;
   unloadLibrary(false, print);
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
void UTL_ApplicationLibrary::setDescription( const EVSODescription* the_dscp )
{
   my_loadLibrary.SetNull();
   if( the_dscp ) my_loadLibrary = *the_dscp;
}

//------------------------------------------------------------------------------
const EVSODescription* UTL_ApplicationLibrary::getDescription() const
{
   return my_loadLibrary.dref();
}

//------------------------------------------------------------------------------
EV_RefString UTL_ApplicationLibrary::getMethodSourceFile(const char *methodName)
{
   EV_RefString  sourceFile;
   EVSODscp_List *descList = EV_CURTP->all_opened_dlls();

   if (!descList)
      return sourceFile;

   // number of loaded libraries
   int numDlls = descList->total_dll_filename();

   // because the library list is in reverse and the last library loaded wins
   // when the same object appears in multiple libraries, search backwards
   for (int dll = numDlls - 1; dll >= 0; --dll) {
      EVSODescription *desc = descList->get_evso_dscp(dll);
      if (!desc)
         continue;

      // search the method name
      int numMethods = desc->total_methods();
      for (int idx = 0; idx < numMethods; ++idx) {
         const char *name = desc->get_method_name(idx);
         if (!desc->is_method_installed(idx) || !name || strcmp(name, methodName))
            continue;

         const char *filename = desc->get_method_filename(idx);
         if (!filename)
            return sourceFile;

         // find application library of the method and search matching file name
         BaseSymbol *symbol = TR_FindSymbol(name);
         if (symbol && (symbol->GetType() == EV_MID_TM_FAMILY ||
                        symbol->GetType() == EV_MID_FUNC_DESCRIPTOR)) {
            UTL_ApplicationLibrary *appl =
                 (UTL_ApplicationLibrary *)(((ShmBaseMid *)symbol)->get_application());
            if (appl) {
               // first search src file as user given which may contain path
               if (appl->searchSourceFile(filename, false, sourceFile))
                  return sourceFile;

               // search only with the src file name
               if (appl->searchSourceFile(filename, true, sourceFile))
                  return sourceFile;

               // try dll path
               if (appl->getNumSourceFiles() == 0 &&
                   searchSourceFile(filename, desc->get_dll_filename(), sourceFile))
                  return sourceFile;
            }
            // search paths relative to where dll file resides
            else if (searchSourceFile(filename, desc->get_dll_filename(), sourceFile))
               return sourceFile;
         }

         // return filename as compiled to the loaded library when not found
         sourceFile = filename;
         return sourceFile;
      }
   }

   return sourceFile;
}

//------------------------------------------------------------------------------
bool UTL_ApplicationLibrary::searchSourceFile(const char   *filename,
                                              bool          filenameOnly,
                                              EV_RefString &fullSrcFile) const
{
   int numSrcFiles = getNumSourceFiles();

   // search the source file list
   for (unsigned idx = 0; idx < numSrcFiles; ++idx) {
      const char *srcfile = my_application.getSourceFile(idx, filenameOnly);
      if (!srcfile)
         continue;

      // remove any "." at the start
      if (srcfile[0] == '.')
         srcfile = strchr(srcfile, '/') + 1;

      // find matching source file name
      if (strstr(filename, srcfile)) {
         fullSrcFile = getSourceFileFullname(idx);
         if (access(fullSrcFile.getSafeString(), F_OK ) != -1) // file exists?
            return true;
      }
   }
   return false;
}

//------------------------------------------------------------------------------
bool UTL_ApplicationLibrary::searchSourceFile(const char   *filename,
                                              const char   *dllFile,
                                              EV_RefString &fullSrcFile)
{
   if (!dllFile)
      return false;

   EV_RefString srcFile(file_part(filename));
   EV_RefString dllPath(dir_part(dllFile));

   // search dll file path
   fullSrcFile = dllPath + "/" + srcFile;
   if (access(fullSrcFile.getSafeString(), F_OK ) != -1) // file exists?
      return true;

   // search lib name directory under the dll parent path
   return searchLibSrcPath(fullSrcFile, dllPath, dllFile, 0, srcFile.getString());
}

/************************ < NOTE 1 > ******************************************
 * Rule to search source files when dll library is loaded without appl library:
 * First search the directory where dll file resides and if not found
 * search load-path/dll-lib-name.
 * It's when library is loaded by SearchPaths or only .un.so is overlaid.
 * When .un.so is overlaid, an appl library object is created but no src info
 *
 * It expects a certain directory structure. For example,
 *   load-path/$ARCH_NAME/{libAAA.un.so, libBBB.un.so}
 *   load-path/AAA/{a.cpp, a.h}
 *   load-path/BBB/{b.cpp, b.h}
 *
 * DLLSearchPath::getFoundIncPaths() returns load-path and load-path/{AAA,BBB}
 * as include paths.
 *****************************************************************************/

//------------------------------------------------------------------------------
bool UTL_ApplicationLibrary::searchLibSrcPath(EV_RefString       &srcPath,
                                              const EV_RefString &dllPath,
                                              const char         *dllFile,
                                              const char         *libName,
                                              const char         *srcFile)
{
   // if the dll path ends with the arch name,
   // return library name directory under the dll parent path
   // see NOTE 1 above

   // not found $ARCH_NAME
   EV_RefString arch(CompileUnderSystem::CurSystemSubdir());

   if (dllPath.locate(arch, dllPath.length() - arch.length()) < 0)
      return false;

   // remove arch name
   srcPath = dllPath;
   srcPath.removeTail(arch.length());

   // add lib name
   if (libName)
      srcPath += libName;
   else // get the library name from file name
      srcPath += getAppLibName(EV_RefString(dllFile));

   // add source file
   if (srcFile) {
      srcPath += "/";
      srcPath += srcFile;
   }

   // return true if file/dir exists
   return (access(srcPath.getSafeString(), F_OK) != -1);
}

//------------------------------------------------------------------------------
EV_RefString UTL_ApplicationLibrary::getAllSourcePath(const char *delimiter)
{
   EV_RefString path;
   const char *del = ":";
   if (!delimiter)
      delimiter = del;

   // get all loaded dll files
   EVSODscp_List *descList = EV_CURTP->all_opened_dlls();
   if (!descList)
      return path;

   // number of loaded libraries
   int numDlls = descList->total_dll_filename();

   // first add unique source paths of all appl libraries
   for (int dll = numDlls - 1; dll >= 0; --dll) {
      const EVSODescription *desc = descList->get_evso_dscp(dll);
      if (!desc)
         continue;

      // check if libraray is loaded without appl library object
      UTL_ApplicationLibrary *appl = (UTL_ApplicationLibrary *)desc->GetExternalRef();
      if (!appl || appl->GetType() != EV_APPL_LIB)
         continue;

      // add all source paths
      unsigned numSrcFiles = appl->getNumSourceFiles();
      for (unsigned src = 0; src < numSrcFiles; ++src)
         appl->appendPath(path, appl->getSourcePathFullname(src), delimiter);
   }

   // add paths of libraries loaded without proper appl library
   // see NOTE 1 above
   for (int dll = numDlls - 1; dll >= 0; --dll) {
      const EVSODescription *desc = descList->get_evso_dscp(dll);
      if (!desc)
         continue;

      // skip if not appl libraray or appl library is already processed
      UTL_ApplicationLibrary *appl = (UTL_ApplicationLibrary *)desc->GetExternalRef();
      if (appl && (appl->GetType() != EV_APPL_LIB || appl->getNumSourceFiles() > 0))
         continue;

      const char *dllFile = desc->get_dll_filename();
      EV_RefString dllPath(dir_part(dllFile));

      // add dll lib path
      appendPath(path, dllPath, delimiter);

      // add lib name directory under the dll parent path if exists
      EV_RefString srcPath;
      if (searchLibSrcPath(srcPath, dllPath, dllFile, (appl ? appl->getLibraryName() : 0)))
         appendPath(path, srcPath, delimiter);
   }

   return path;
}

//------------------------------------------------------------------------------
void UTL_ApplicationLibrary::appendPath(EV_RefString       &path,
                                        const EV_RefString &pathToAdd,
                                        const char         *delimiter)
{
   int loc = path.locate(pathToAdd);
   if (loc >= 0) { // check if partial match
      const char *pathStr = path.getString() + loc;
      int         delLen  = strlen(delimiter);
      if ((loc > delLen && strncmp(pathStr - delLen, delimiter, delLen) != 0) ||
          (strlen(pathStr) > pathToAdd.length() &&
           strncmp(pathStr + pathToAdd.length(), delimiter, delLen) != 0))
         loc = -1;
   }

   // add if not added already
   if (loc < 0) {
      if (path.hasString())
         path += delimiter;
      path += pathToAdd;
   }
}

//------------------------------------------------------------------------------
bool UTL_ApplicationLibrary::foundAllLibSrcFiles()
{
   // search if source files of the loaded library exist in the appl library
   // return true if all source files are found, false otherwise
   // if library is loaded without appl library object return false

   EVSODscp_List *descList = EV_CURTP->all_opened_dlls();
   if (!descList)
      return false;

   // number of loaded libraries
   int numDlls = descList->total_dll_filename();

   for (int dll = numDlls - 1; dll >= 0; --dll) {
      const EVSODescription *desc = descList->get_evso_dscp(dll);
      if (!desc)
         continue;

      // check if libraray is loaded with appl library object
      BaseSymbol *sym = desc->GetExternalRef();
      if (!sym || sym->GetType() != EV_APPL_LIB)
         return false;

      UTL_ApplicationLibrary *appl = (UTL_ApplicationLibrary *)sym;
      int      numMethods  = desc->total_methods();
      unsigned numSrcFiles = appl->getNumSourceFiles();
      const char *prevFile = "";

      for (int method = 0; method < numMethods; ++method) {
         ev_type type = desc->get_method_type(method);
         if (!desc->is_method_installed(method) ||
             (type != EV_MID_TM_FAMILY && type != EV_MID_FUNC_DESCRIPTOR))
            continue;

         const char *filename = desc->get_method_filename(method);
         if (strcmp(filename, prevFile) == 0)
            continue;
         prevFile = filename;

         // search the file in the source file list of appl library
         unsigned src = 0;
         for ( ; src < numSrcFiles; ++src) {
            if (strcmp(appl->getSourceFileFullname(src).getSafeString(), filename) == 0)
               break;
         }
         if (src == numSrcFiles) // not found
            return false;
      }
   }

   return true;
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
DLLApplication<VMemArray,EV_RefString> UTL_ApplicationLibrary::makeCopy() const
{
   return makeApplicationCopy<SMemArray,SM_RefString,VMemArray,EV_RefString>( my_application );;
}

//------------------------------------------------------------------------------
void UTL_ApplicationLibrary::updateShmem( const DLLApplication<VMemArray,EV_RefString>& the_appl )
{
   my_application = makeApplicationCopy<VMemArray,EV_RefString,SMemArray,SM_RefString>( the_appl );
}

//------------------------------------------------------------------------------
EV_RefString UTL_ApplicationLibrary::getAppLibName(const EV_RefString &unsoFilename)
{
   return SMemDllAppl::getAppLibName(unsoFilename);
}

//------------------------------------------------------------------------------
UTL_ApplicationLibrary* UTL_ApplicationLibrary::create( const EV_RefString& the_unso,
                                                        bool&               the_create,
                                                        bool                the_relative )
{
   // get the app lib name from the file name and find it
   EV_RefString name(getAppLibName(the_unso));
   UTL_ApplicationLibrary *alo = (UTL_ApplicationLibrary *)TR_FindSymbol(name, EV_APPL_LIB);

   EV_RefString path( the_relative
                      ? resolvingPath( GetAIODefaultPath(), the_unso, false, true )
                      : the_unso );

   int loc = path.locate( '/', 0, true );
   path.replace( loc, '\x0' ); // remove "/<name>.un.so"

   // To remove the $ARCH_NAME from the library path
   EV_RefString arch( "/" + CompileUnderSystem::CurSystemSubdir() );
   loc = path.locate( arch );
   if( loc >= 0 ) path.removeSection( loc, arch.length() );

   the_create = false;
   if( alo )
   {
      EV_RefString full( alo->my_application.getLibraryNameFullname() );
      if( full != the_unso )
      {
         EV_RefString err;
         err.sprintf( "The application library named '%s%s%s' was previously loaded from\n   ",
                      PREFIX, name.getSafeString(), EXTENSION );
         err += alo->my_application.getLibraryPathFullname();
         err += "\n\nDo you want to replace it with " + the_unso;

         if( tr_error_handler( ERR_YES_NO, DYNAMIC_LINK_MID, TR, "ERROR_1_STR", 0,
                               __FILE__, __LINE__, err.getSafeString() ) == 2 )
            return NULL;
      }
   }
   else if (!foundInSearchPath(the_unso))
   {
      the_create = true;
      alo = new( BASE_SHMINFO )UTL_ApplicationLibrary( name, GetAIODefaultFullFilename() );
   }

   if( alo )
   {
      alo->my_application.setLibraryPath( path.getString() );
      alo->my_application.setLibraryName( name.getString() );
   }

   return alo;
}

//------------------------------------------------------------------------------
bool UTL_ApplicationLibrary::ableToLoadLibrary( const EV_RefStrAry& the_libs,
                                                EV_RefStrAry&       the_ableToInstall )
{
   if (EV_CURTP->getSessionType() != EVX_UNISON_SESSION_TYPE)
      return false;

   the_ableToInstall.destroy();

   EV_RefStrAry errs;

   for( unsigned ii = 0; ii < the_libs.getTotal(); ++ii )
   {
      EV_RefString ext(getFileExtension(the_libs[ii]));

      if (ext == EXTENSION || ext == OLD_EXTENSION) // .un.so or .unso
         the_ableToInstall.add( the_libs[ii] );
      else
         errs.add( the_libs[ii] );
   }

   unsigned total = errs.getTotal();
   if( total > 0 )
   {
      EV_RefString msg( "Attempt to load invalid " );
      msg += (total > 1 ? "libraries:" : "library:") + EOLINE;
      for( unsigned ii = 0; ii < total; ++ii )
         msg += TAB + errs[ii] + EOLINE;

      tr_error_handler( EVERROR, DYNAMIC_LINK_MID, TR, "ERROR_1_STR", 0,
                        __FILE__, __LINE__, msg.getSafeString() );
   }

   return (the_ableToInstall.getTotal() > 0);
}

//------------------------------------------------------------------------------
EV_RefString UTL_ApplicationLibrary::getFileExtension(const EV_RefString &lib)
{
   EV_RefString ext(lib);
   int len = ext.length();

   if (ext.found(EXTENSION, len - strlen(EXTENSION)))              // .un.so
      return EXTENSION;
   else if (ext.found(OLD_EXTENSION, len - strlen(OLD_EXTENSION))) // .unso.so
      return OLD_EXTENSION;
   else
      ext.removeHead(len - strlen(".evso"));

   return ext;
}

//------------------------------------------------------------------------------
bool UTL_ApplicationLibrary::overlayLibrary( const EV_RefString& the_library,
                                             bool&               the_overlayStatus,
                                             bool                the_objectOverlay,
                                             bool                the_relative )
{
   the_overlayStatus = false;

   EV_RefString ext(getFileExtension(the_library));
   if (ext != EXTENSION) // not un.so
     return false;

   EV_RefStrAry lib;     lib.add( the_library );
   EV_RefStrAry tmp;
   if( !ableToLoadLibrary( lib, tmp )) return true;

   the_overlayStatus = true;

   EVSODescription* info = EV_CURTP->dll_description( the_library );
   if( info )
   {
      cout << "Library: " << the_library << " is found, " << hex << info
           << dec << endl
           << "  ExtRef:" << hex << info->GetExternalRef() << dec << endl
           << "  Handle:" << hex << info->get_handle_address() << dec << endl
           << "  Total: " << info->total_methods() << endl;
      for( int ii = 0; ii < info->total_methods(); ++ii )
         cout << "  method[" << ii+1 << ","
              << ( info->is_method_installed( ii ) ? "Y" : "N" )
              << "]: " << info->get_method_name( ii )
              << "," << info->get_method_filename( ii ) << endl;
   }

   BaseSymbol* obj      = NULL;
   bool        toCreate = false;
   if (validVersion(the_library))
   {
      obj = ( BaseSymbol* )create( the_library, toCreate, the_relative );
      if (obj) {
         if (toCreate)
            EVSOToBeInstalled::addLibrary(the_library, obj);
         else // unload ancestors and add libraries to load
            ((UTL_ApplicationLibrary *)obj)->unloadAndAddLibs();
      }
   }

   if(obj)
   {
      // unload libraries in proper order
      // They will be reloaded in LoadAllEVSO
      unloadAllLibraries();
      if(!EVSOExtRef::LoadAllEVSO() )
      {
         the_overlayStatus = false;
         if( toCreate && obj )
         {
            obj->Destruct();
            obj = NULL;
         }
      }
   }

   if (obj && toCreate) { // add to the object list if new object
      EV_CURTP->AppendObjectInEva( obj );
      if( !the_objectOverlay )
         EV_CURTP->AppendObjectInEva( TR_FindSymbol( EVO_TestProgData::TestProgDataName,
                                                     EV_TEST_PROG ));
   }

   return true;
}

//------------------------------------------------------------------------------
void UTL_ApplicationLibrary::unloadAndAddLibs()
{
   // get all ancestors depending on me, the list includes myself
   AppLibList appLibs;
   getAncestors(appLibs);

   // unload ancestors first then unload myself
   for (AppLibList::reverse_iterator itr = appLibs.rbegin(); itr != appLibs.rend(); ++itr)
      (*itr)->unloadLibrary(*itr != this);

   // add all unloaded libraries to be loaded
   for (AppLibList::iterator itr = appLibs.begin(); itr != appLibs.end(); ++itr)
      EVSOToBeInstalled::addLibrary((*itr)->getLoadedLibFullname(), (*itr));
}

//------------------------------------------------------------------------------
void UTL_ApplicationLibrary::unloadOverlaidFile(const char *prevFile, bool addLibs)
{
   // get all ancestors depending on me, the list includes myself
   AppLibList appLibs;
   getAncestors(appLibs);

   // unload ancestors to unload prev file
   for (AppLibList::reverse_iterator itr = appLibs.rbegin(); itr != appLibs.rend(); ++itr) {
      if (*itr != this) // no need to unload me
         (*itr)->unloadLibrary(true);
   }

   // unload previous file per overlay
   close_dll_method(DLL_Installation::CLOSE_DLL_FILE(), prevFile, true);

   if (addLibs) { // add libraries to load
      for (AppLibList::iterator itr = appLibs.begin(); itr != appLibs.end(); ++itr)
         EVSOToBeInstalled::addLibrary((*itr)->getLoadedLibFullname(), (*itr));
   }
   else if (appLibs.size() > 1) { // reload unloaded ancestors
      for (AppLibList::iterator itr = appLibs.begin(); itr != appLibs.end(); ++itr)
         if (*itr != this) // no need to load me
            (*itr)->loadLibrary(0, true);
   }
}

//------------------------------------------------------------------------------
EV_RefString UTL_ApplicationLibrary::getLoadedLibFullname() const
{
   if (my_oldName.hasString())
      return my_oldName.getString();
   else
      return getLibraryFullname();
}

//------------------------------------------------------------------------------
bool UTL_ApplicationLibrary::loadLibraries( HP_ObjectList* the_list )
{
   if ( the_list == NULL || the_list -> GetHead() == NULL )
      return true;
   unsigned num = 0;
   for( HP_ObjectNode* next = the_list->GetHead(); next; next = next->GetNext() )
   {
      BaseSymbol* sharedObject = (( HPObj4Shm* )next )->GetObjectPointer();
      if( sharedObject && ( sharedObject->GetType() == EV_APPL_LIB ))
      {
         sharedObject->ParseAndLoad();
         ++num;
         char buf[200] = "";
         sprintf( buf, "%d Application Libraries have been checked...", num );
         set_load_progression( -1, buf );
      }
   }
   return true;
}


//------------------------------------------------------------------------------
//
// Build up a list of all the application libraries
//
//------------------------------------------------------------------------------

AppLibList UTL_ApplicationLibrary::getAllLibraries()
{
    int numLibs = TR_GetNumOfNames(EV_APPL_LIB, NULL, NULL, true);

    BaseSymbol *objects[numLibs];
    numLibs = EV_GetObjectPtrList(objects, numLibs, EV_APPL_LIB, NULL, true);

    AppLibList appLibs;
    for (int i = 0; i < numLibs; ++i)
    {
        UTL_ApplicationLibrary *appl = (UTL_ApplicationLibrary *)objects[i];
        appLibs.push_back(appl);
    }

    return appLibs;
}


//------------------------------------------------------------------------------
//
//------------------------------------------------------------------------------

void UTL_ApplicationLibrary::unloadAllLibraries()
{
    SharedMemory::lock shmLock;

    // Get the list of library dependency ancestors of each app lib
    // If lib A depends on lib B, then A is an ancestor of B

    AppLibList appLibs = getAllLibraries();

    AppLibGroupList parents;
    getAncestors(parents, appLibs);

    // Group them and sort them in order of children to parents

    AppLibGroupList sorted;
    buildLibGroups(sorted, parents);

    // Unload them in reverse order (parents before dependent children)
    // I.e: if lib A depends on B and B depends on C, then unload A, B, C in'
    // that order

    for (auto itr = sorted.begin(); itr != sorted.end(); ++itr)
    {
        AppLibList &appLibs = (*itr).getLibList();

        for (auto rit = appLibs.rbegin(); rit != appLibs.rend(); ++rit)
            (*rit)->unloadLibrary();
    }
}


//------------------------------------------------------------------------------
EV_RefString UTL_ApplicationLibrary::getAppLibBuilder(bool force, const char *cflags,
                                                      bool reloadOnly)
{
   EV_RefString cmd;
   const char *builder = tr_find_file(getenv("PATH"), "appLibBuilder");
   if (!builder)
      return cmd;

   int tcid;
   {
   SharedMemory::lock shmLock;
   tcid = tr_sp->tcid;
   }

   cmd.sprintf("%s +C%d", builder, tcid);
   if (force)
      cmd += " -force";

   if (cflags) {
      cmd += " -cflags \"";
      cmd += cflags;
      cmd += "\"";
   }

   if (reloadOnly)
      cmd += " -reload";

   return cmd;
}

//------------------------------------------------------------------------------
bool UTL_ApplicationLibrary::foundInSearchPath(const char *name)
{
   // this function should be called before calling a constructor
   // if the constructor is called after test program is loaded
   // to maintain unique library file names

   UTL_ApplLibSearchPath *srchPath = EV_CURTP->getSearchPath();
   if (!name || !srchPath || srchPath->getNumFoundLibs() < 1)
      return false;

   // get a library file name
   bool unsoFile = strstr(name, EXTENSION);
   const char *filename;
   char buf[512];
   if (unsoFile) { // remove path if file name
      filename = strrchr(name, '/');
      if (filename)
         ++filename;
      else
         filename = name;
   }
   else { // make a file name if application lib name
      sprintf(buf, "%s%s%s", PREFIX, name, EXTENSION);
      filename = buf;
   }

   // check if the same file name is found in search path
    int idx = srchPath->getFoundLibIndex(filename);
    if (idx >= 0) {
       SearchPathLibStatus status;
       EV_RefString        file, path;
       const char         *libfile;
       if (LtxSoftwareUnitTest && srchPath->getFoundLib(idx, status, file, path))
          libfile = file.getSafeString();
       else
          libfile = srchPath->getFoundLibFile(idx);

       char err[1024];
       if (unsoFile)
          snprintf(err, 1024, "Cannot overlay '%s' because the same name library file is "
                  "already loaded from a search path: %s", name, libfile);
       else
          snprintf(err, 1024, "Cannot create ApplicationLibrary '%s' due to name conflict "
                  "with the library file loaded from a search path: %s", name, libfile);
       tr_error_handler(EVERROR, DYNAMIC_LINK_MID, TR, "ERROR_1_STR", 0,
                        __FILE__, __LINE__, err);
       return true;
    }

   return false;
}

//------------------------------------------------------------------------------
EV_RefString UTL_ApplicationLibrary::getUnisonVersion()
{
   return SMemDllAppl::getUnisonVersion();
}

//------------------------------------------------------------------------------
bool UTL_ApplicationLibrary::largerLibVersion(const char   *filename,
                                              EV_RefString &curVer,
                                              EV_RefString &libVer)
{
   if (!filename || access(filename, F_OK ) == -1)
      return false;

   // get the current version
   curVer = getUnisonVersion();

   char buf[1024];
   sprintf(buf, "strings %s | grep %s", filename, UTL_UNISON_VERSION_KEY);
   FILE *file   = popen(buf, "r");
   bool  larger = false;

   // check library versions
   while (!larger && fgets(buf, 1024, file)) {
      // expect something like "UTL_UnisonVersion 1709.1"
      char key[64], ver[64];
      if (sscanf(buf, "%s%s", key, ver) == 2 && strcmp(key, UTL_UNISON_VERSION_KEY) == 0) {
         int major    = atoi(ver);
         int minor    = atoi(strchr(ver, '.') + 1);
         int curMajor = atoi(curVer);
         int curMinor = atoi(strchr((const char *)curVer, '.') + 1);
         if (major > curMajor || (major == curMajor && minor > curMinor)) {
           libVer = ver;
           larger = true;
         }
      }
   }
   pclose(file);

   return larger;
}

//------------------------------------------------------------------------------
bool UTL_ApplicationLibrary::validVersion(const char *filename, bool autoCompile)
{
   char err[1024] = "";
   bool valid     = SMemDllAppl::validVersion(filename, err, autoCompile);

   if (!valid && err[0] != '\0') { // has error message
      if (autoCompile) // output to data viewer
         outputToDataViewer(err);
      else
         tr_error_handler(EVERROR, DYNAMIC_LINK_MID, TR, "ERROR_1_STR", 0,
                          __FILE__, __LINE__, err);
   }
   return valid;
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
void UTL_ApplicationLibrary::begSrcField()
{
   my_application.begSrcField();
}

//------------------------------------------------------------------------------
void UTL_ApplicationLibrary::endSrcField()
{
   my_application.endSrcField();
}

//------------------------------------------------------------------------------
const char *UTL_ApplicationLibrary::getLoadFromFile() const
{
   const char* from = GetAioLoadFromFile();
   if( from && from[0] ) return from;
   return GetAIODefaultFullFilename();
}

//------------------------------------------------------------------------------
const char *UTL_ApplicationLibrary::getLoadFromPath() const
{
   return my_application.getLoadFromPath();
}

//------------------------------------------------------------------------------
bool UTL_ApplicationLibrary::hasRelativePath() const
{
   return my_application.hasRelativePath();
}

//------------------------------------------------------------------------------
void UTL_ApplicationLibrary::updatePath(const char *path, const char *file)
{
   if (!path || !file)
      return;

   // update all relative paths to be relative to "path"
   my_application.updatePath(path);

   // update load from file
   char fullfile[1024];
   sprintf(fullfile, "%s/%s", path, file);
   PutAioLoadFromFile(fullfile);

   // notify tool
   Notify(EV_INTERTOOL, VALUE_CHANGED);
}

//------------------------------------------------------------------------------
void UTL_ApplicationLibrary::updateLoadFrom(const char *path, const char *file)
{
   if (!path)
      return;

   // update load from path
   my_application.setLoadFromPath(path);

    if (file)
    {
        // update load from file
        char fullfile[1024];
        sprintf(fullfile, "%s/%s", path, file);
        PutAioLoadFromFile(fullfile);
    }
}

//------------------------------------------------------------------------------
bool UTL_ApplicationLibrary::processSaveAs(const char *path, const char *file, bool skipQuery)
{
   if (!path || !file)
      return false;

   // save the current library name before update
   EV_RefString prevLib(getLibraryFullname());

   // check if any target files already exist in the new path
   EV_RefString msg;
   bool overwrite = true;
   if (my_application.hasTargetFiles(path) && skipQuery == false) {
      msg.sprintf("Do you want to overwrite source and binary files in '%s' for "
                  "ApplicationLibrary %s?", path, getLibraryName());
      overwrite = (tr_error_handler(ERR_YES_NO, DYNAMIC_LINK_MID, TR, "ERROR_1_STR", 0,
                   __FILE__, __LINE__, msg.getString()) == 1);
   }

   // copy source & binary files with relative paths to the new directory
   EV_RefString err(my_application.copyFiles(path, overwrite));
   if (err.hasString()) {
      msg.sprintf("%s: Not all source and binary files of ApplicationLibrary %s is copied.",
                  err.getString(), getLibraryName());
      tr_error_handler(EVERROR, DYNAMIC_LINK_MID, TR, "ERROR_1_STR", 0,
                       __FILE__, __LINE__, msg.getString());
   }

   // update load from path
   updateLoadFrom(path, file);

   // save the previous name if it's different
   if (prevLib != getLibraryFullname())
       my_prevName = prevLib;

   // notify tool
   Notify(EV_INTERTOOL, VALUE_CHANGED);

   return err.isEmpty();
}

//------------------------------------------------------------------------------
bool UTL_ApplicationLibrary::reloadSaveAsLibs(AppLibList &appLibs, bool print)
{
   if (appLibs.empty())
      return true;

   // get the list of ancestors of each app lib to build
   // the returned list is in the order to unload/load by dependency
   AppLibGroupList groups;
   getAncestors(groups, appLibs);

   // group app lists sharing the same libraries
   AppLibGroupList newGrpList;
   buildLibGroups(newGrpList, groups);

   bool reloaded = true;

   // for each group
   for (AppLibGroupList::iterator itr = newGrpList.begin(); itr != newGrpList.end(); ++itr) {
      // get app libraries of the group
      AppLibList &appLibs = (*itr).getLibList();

      // if lib A depends on B and B depends on C
      // unload A, B, C and load C, B, A in that order

      // unload previous libraries from the last one i.e. from the furthest ancestor
      AppLibList::reverse_iterator rAppItr = appLibs.rbegin();
      for ( ; rAppItr != appLibs.rend(); ++rAppItr)
         (*rAppItr)->unloadPrevLibrary(print);

      // load new libraries from the first one i.e. from myself
      AppLibList::iterator appItr = appLibs.begin();
      for ( ; appItr != appLibs.end(); ++appItr) {
         if (!(*appItr)->loadLibrary(0, false, print)) // fail to load
            break;
      }

      // if failed to load, reload all previous libraries in the group
      if (appItr != appLibs.end())
         reloaded = (*appItr)->reloadPrevLibs(appLibs, print);
   }

   // clear all previous lib names
   for (AppLibList::iterator appItr = appLibs.begin(); appItr != appLibs.end(); ++appItr)
      (*appItr)->clearPrevLibName();

   return reloaded;
}

//------------------------------------------------------------------------------
bool UTL_ApplicationLibrary::oldLibFileLoaded() const
{
   return (my_oldName.hasString() &&
           my_oldName.found(OLD_EXTENSION, my_oldName.length() - strlen(OLD_EXTENSION)));
}

//------------------------------------------------------------------------------
const char *UTL_ApplicationLibrary::getPrevLibName() const
{
   return my_prevName.getString();
}

//------------------------------------------------------------------------------
void UTL_ApplicationLibrary::clearPrevLibName()
{
   my_prevName = 0;
}

//------------------------------------------------------------------------------
bool UTL_ApplicationLibrary::reloadPrevLibs(AppLibList &appLibs, bool print)
{
   // unload newly loaded librares
   bool found = false;
   AppLibList::reverse_iterator rAppItr = appLibs.rbegin();
   for ( ; rAppItr != appLibs.rend(); ++rAppItr) {
      if (found)
         (*rAppItr)->unloadLibrary(false, print);
      else if (*rAppItr == this) // this is failed one
         found = true;
   }

   ostringstream strm;
   strm << (appLibs.size() < 2
         ? "Reloading the previously loaded library because the new library failed to load"
         : "Reloading all previously loaded libraries in the depends on group because "
           "the new library failed to load. Cannot load mix of previous and new libraries");
   strm << ": The failed library should be built and loaded successfully "
           "before test program execution." << endl;
   strm << " Failed   = "
        << my_application.getLibraryNameFullname(!LtxSoftwareUnitTest, 0, !LtxSoftwareUnitTest)
        << endl;
   strm << " Reloaded = ";

   // load previous libraries
   AppLibList::iterator prevItr = appLibs.begin();
   for ( ; prevItr != appLibs.end(); ++prevItr) {
      (*prevItr)->loadPrevLibrary(*prevItr == this, print); // this is failed one

      strm << (prevItr == appLibs.begin() ? "" : "          ")
           << (*prevItr)->getPrevLibName() << endl;
   }
   strm << endl;
   tr_error_handler(EVERROR, DYNAMIC_LINK_MID, TR, "ERROR_1_STR", 0,
                    __FILE__, __LINE__, strm.str().c_str());

   return false;
}

//------------------------------------------------------------------------------
void UTL_ApplicationLibrary::getAncestors(AppLibGroupList &groups, AppLibList &appLibs)
{
   // get the list of ancestors of each app lib to build
   // the returned list is in the order to unload/load by dependency
   for (AppLibList::iterator itr = appLibs.begin(); itr != appLibs.end(); ++itr) {
      AppLibList libs;
      (*itr)->getAncestors(libs);
      groups.push_back(AppLibGroup(libs));
   }
}

//------------------------------------------------------------------------------
void UTL_ApplicationLibrary::getAncestors(AppLibList &appLibs)
{
   // breath-first travese
   queue<UTL_ApplicationLibrary *> applQueue;
   applQueue.push(this);
   while (!applQueue.empty()) {
      UTL_ApplicationLibrary *appl = applQueue.front();

      // if appl is found in the list and not the last entry
      // remove appl from the list then append it to have right load/unload order.
      // examples are when A is myself(this) and C is the ancestor put to the queue twice
      // ex1) (A <- B <- C) and (A <- D <- E <- C)
      //      the list has A,B,D,C,E when it comes to the 2nd C
      //      delete C from the list because C depends on E and append C to be A,B,D,E,C
      // ex2) (A <- C) and (A <- B <- C) : user put redundant dependency (A <- C)
      bool add = true;
      AppLibList::iterator endItr = appLibs.end();
      for (AppLibList::iterator itr = appLibs.begin(); itr != endItr; ++itr) {
         if (*itr == appl) { // found
            if (itr + 1 != endItr) // remove from the list if not the last one
               appLibs.erase(itr);
            else
               add = false;
            break;
         }
      }

      // append unique lib to the list
      if (add)
         appLibs.push_back(appl);

      // add ancestors to the queue
      int numAncestors = appl->NumAncestors();
      for (int num = 0; num < numAncestors; ++num) {
         BaseStatusObj *obj = appl->GetAncestor(num);
         if (obj && obj->GetType() == EV_APPL_LIB)
            applQueue.push((UTL_ApplicationLibrary *)obj);
      }

      applQueue.pop(); // remove front
   }
}

//------------------------------------------------------------------------------
bool UTL_ApplicationLibrary::foundInList(const AppLibList &appLibs) const
{
   AppLibList::const_iterator endItr = appLibs.end();
   for (AppLibList::const_iterator itr = appLibs.begin(); itr != endItr; ++itr) {
      if (*itr == this) // found
         return true;
   }
   return false;
}

//-------------------------------------------------------------------------------
void UTL_ApplicationLibrary::buildLibGroups(AppLibGroupList &newGrpList,
                                            AppLibGroupList &groups)
{
   int numGroups = groups.size();
   if (numGroups < 1)
      return;

   // check if app libs can be grouped
   for (int grp = 0; grp < numGroups; ++grp) {
      AppLibGroup &group   = groups[grp];
      AppLibList   appList = group.getLibList();

      // search group id and merge lib list to the group if found
      // if not found add to the group list as a new group
      if (group.getGroupId() < 0) {
         int groupId = searchGroupId(newGrpList, appList);
         if (groupId < 0) // not found
           groupId = newGrpList.size();

         addListToGroup(newGrpList, group, groupId);
      }
      int myGrpId = group.getGroupId();

      // search remaining groups which have not the group id set yet
      // merge to my group if the group has the same lib
      for (int num = grp + 1; num < numGroups; ++num) {
         AppLibGroup &group2 = groups[num];
         if (group2.getGroupId() >= 0)
            continue;

         for (AppLibList::iterator itr = appList.begin(); itr != appList.end(); ++itr)
            if ((*itr)->foundInList(group2.getLibList())) {
               addListToGroup(newGrpList, group2, myGrpId); // add to my group
               break;
            }
      }
   }
}

//-------------------------------------------------------------------------------
int UTL_ApplicationLibrary::searchGroupId(AppLibGroupList &newGrpList, AppLibList &appList)
{
   // search existing groups
   for (int grp = 0; grp < newGrpList.size(); ++grp) {
      AppLibList &list = newGrpList[grp].getLibList();

      // add libs to the group if group has the same lib
      for (AppLibList::iterator lItr = list.begin(); lItr != list.end(); ++lItr) {
         const UTL_ApplicationLibrary *appl = (*lItr);

         for (AppLibList::iterator itr = appList.begin(); itr != appList.end(); ++itr)
            if ((*itr) == appl) // found
               return grp;
      }
   }

   return -1;
}

//-------------------------------------------------------------------------------
void UTL_ApplicationLibrary::addListToGroup(AppLibGroupList &newGrpList,
                                            AppLibGroup     &group,
                                            int              targetGrpId)
{
   // set the group id to match the target
   group.setGroupId(targetGrpId);

   // new group
   if (newGrpList.size() <= targetGrpId) {
      newGrpList.push_back(group);
      return;
   }

   // merge list to the target group

   AppLibList &appList   = group.getLibList();
   AppLibList &target    = newGrpList[targetGrpId].getLibList();
   int         listStart = 0;
   int         listSize  = appList.size();

   // for each lib in the list
   for (int idx = 0; idx < listSize; ++idx) {
      UTL_ApplicationLibrary *appl = appList[idx];

      // search target to see if the lib exists
      int numTargets = target.size();
      int tIdx = 0;
      for ( ; tIdx < numTargets; ++tIdx) {
         if (target[tIdx] == appl) // found
            break;
      }

      // insert if not found in the target
      if (tIdx == numTargets) {
         // find the position to insert
         // get the lowest position among all libraries depending on the current appl
         int pos = numTargets;
         for (int aIdx = idx + 1; aIdx < listSize; ++aIdx) {
            UTL_ApplicationLibrary *appl2 = appList[aIdx];
            for (int bIdx = 0; bIdx < numTargets; ++bIdx)
               if (target[bIdx] == appl2) { // found
                  if (bIdx < pos) pos = bIdx;
                  break;
               }
         }

         if (pos == numTargets) // append
            target.push_back(appl);
         else
            target.insert(target.begin() + pos, appl);
      }
   }
}

//------------------------------------------------------------------------------
bool UTL_ApplicationLibrary::compile_method(bool force) const
{
   if (!force) { // output to data viewer
      char msg[1024];
      snprintf(msg, 1024, "\nAuto Compiling: %s\n", getLibraryFullname().getSafeString());
      outputToDataViewer(msg);
   }

   return generateLibrary(0, force).ok();
}

//------------------------------------------------------------------------------
void UTL_ApplicationLibrary::outputToDataViewer(const char *msg)
{
   if (LtxSoftwareUnitTest) // skip if unit test
      return;

   // output to data viewer
   ProgramControl *pc = EV_CURTP->GetProgramControlPtr();
   if (pc)
      pc->writeln(STDERR, msg);
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
// PURPOSE: If the_obj is being removed/overlay, need to modify the member data
void UTL_ApplicationLibrary::SetAncChange__vtl( BaseStatusObj*    the_obj,
                                                const EVO_Status& the_status,
                                                EVO_StatusData*   the_data  )
{
   if(( the_status.IsChangeBitSet( EVO_Status::DeletedSubObj )) ||
      ( the_status.IsChangeBitSet( EVO_Status::ChangedSubObj )))
   {
      // When doing a destruct (not overlay), the_obj is the
      // object being deleted.  However, for overlay, the_obj
      // is a_NullSymbol replacing old object.
      const BaseSymbol* oldobj = ( const BaseSymbol* )the_obj;
      const BaseSymbol* newobj = NULL;
      if( the_data && ( the_data->GetType() == EVO_StatusData::SubObjChange ))
      {
         EVO_SubObjChangeData* data = ( EVO_SubObjChangeData* )the_data;
         oldobj = data->GetOldSymbol();
         newobj = data->GetNewSymbol();
      }

      bool found = false;
      ev_type atype = ( oldobj ? oldobj->GetType() : EV_NOTHING );
      if( atype == EV_NULL_SYMBOL )
         atype = (( EVO_NullSymbol* )oldobj )->GetOldType();
      // Here, implement your member data changes

      if (oldobj) {
         bool updated = false;
         for (int idx = getNumDependsOnAppl() - 1; idx >= 0; --idx) {
            if (oldobj == my_dependsOnAppl[idx].dref()) {
               if (newobj)
                  my_dependsOnAppl[idx] = *(UTL_ApplicationLibrary *)newobj;
               else
                  my_dependsOnAppl.Squeeze(idx);
               updated = true;
            }
         }

         if (updated)
            Notify(EV_INTERTOOL, VALUE_CHANGED); // notify tool
      }
   } // if overlay or remove
}

//------------------------------------------------------------------------------
void UTL_ApplicationLibrary::RenameActions__vtl(const char *oldName)
{
   // if name is different
   const char *name = GetFullName();
   if (!oldName || strcmp(oldName, name)) {
      // save current name to be used during unload
      if (!my_oldName.hasString())
         my_oldName = getLibraryFullname();

      my_application.setLibraryName(name);
      if (my_application.getDirty() == Appl_None)
         my_application.setDirty(Appl_Relink);
   }
}

//------------------------------------------------------------------------------
void UTL_ApplicationLibrary::DebugDump__vtl( FILE*        the_file,
                                             unsigned int the_indent,
                                             const char*  ) const
{
   fprintf( the_file, "%sDebugDump of %s, %s:\n",
            EV_NS( Indent( the_indent )),
            EV_NS( ev_GetTypeStr( GetType() )),
            EV_NS( GetName() ));

   BaseSymbol::DebugDump__vtl( the_file, the_indent + 1 );

   EV_RefString anIndent( the_indent+1, " " );
   const char*  indent = anIndent.getSafeString();
   fprintf( the_file, "%sLibraryName: %s\n", indent,
            my_application.getLibraryNameString().getSafeString() );
   fprintf( the_file, "%sLibraryPath: %s\n", indent,
            my_application.getLibraryPathString().getSafeString() );
   fprintf( the_file, "%sBuildPath:   %s\n", indent,
            my_application.getBuildPathString().getSafeString() );
   fprintf( the_file, "%sLibraryType: %s\n", indent,
            my_application.getLibraryTypeName());

   if( my_application.getNumIncludePaths() > 0 )
   {
      fprintf( the_file, "%sIncludePaths:\n", indent );
      for( unsigned ii = 0; ii < my_application.getNumIncludePaths(); ++ii )
         fprintf( the_file, "%s  %s\n", indent,
                  my_application.getIncludePathString( ii ).getSafeString() );
   }

   if( my_application.getNumIncludeFiles() > 0 )
   {
      fprintf( the_file, "%sIncludeFiles:\n", indent );
      for( unsigned ii = 0; ii < my_application.getNumIncludeFiles(); ++ii )
         fprintf( the_file, "%s  %s\n", indent,
                  my_application.getIncludeFileString( ii ).getSafeString() );
   }

   if( my_application.getNumLinkerPaths() > 0 )
   {
      fprintf( the_file, "%sLinkerPaths:\n", indent );
      for( unsigned ii = 0; ii < my_application.getNumLinkerPaths(); ++ii )
         fprintf( the_file, "%s  %s\n", indent,
                  my_application.getLinkerPathString( ii ).getSafeString() );
   }

   if( my_application.getNumLinkerFlags() > 0 )
   {
      fprintf( the_file, "%sLinkerFlags:\n", indent );
      for( unsigned ii = 0; ii < my_application.getNumLinkerFlags(); ++ii )
         fprintf( the_file, "%s  %s\n", indent,
                  my_application.getLinkerFlagString( ii ).getSafeString() );
   }

   if( my_application.getNumCompilerFlags() > 0 )
   {
      fprintf( the_file, "%sCompilerFlags:\n", indent );
      for( unsigned ii = 0; ii < my_application.getNumCompilerFlags(); ++ii )
         fprintf( the_file, "%s  %s\n", indent,
                  my_application.getCompilerFlagString( ii ).getSafeString() );
   }

   if( my_application.getNumSourceFiles() > 0 )
   {
      fprintf( the_file, "%sSources:\n", indent );
      for( unsigned ii = 0; ii < my_application.getNumSourceFiles(); ++ii )
      {
         fprintf( the_file, "%s  %s\n", indent,
                  my_application.getSourceFileString( ii ).getSafeString() );
         for( unsigned jj = 0; jj < my_application.getNumCompilerFlagsOfSource( ii ); ++jj )
            fprintf( the_file, "%s      %s\n", indent,
                     my_application.getCompilerFlagOfSourceString( ii, jj ).getSafeString() );
      }
   }

   int numDependsOn = getNumDependsOnAppl();
   if (numDependsOn > 0) {
      fprintf(the_file, "%sDependsOnLibraries:\n", indent);
      for (int idx = 0; idx < numDependsOn; ++idx) {
         UTL_ApplicationLibrary *appl = my_dependsOnAppl[idx].dref();
         fprintf(the_file, "%s  %d: %s\n", indent, idx, (appl ? appl->GetFullName() : ""));
      }
   }

   int numDependsOnUnso = getNumDependsOnUnso();
   if (numDependsOnUnso > 0) {
      fprintf(the_file, "%sDependsOnLibrariesUnso:\n", indent);
      for (int idx = 0; idx < numDependsOnUnso; ++idx) {
         const char *filename = my_dependsOnUnso[idx].dref();
         fprintf(the_file, "%s  %d: %s\n", indent, idx, (filename ? filename: ""));
      }
   }

   if( !my_loadLibrary.IsNull() )
   {
      fprintf( the_file, "%sDescription:\n", indent );
      my_loadLibrary->DebugDump( the_file, the_indent + 2 );
   }

   if (my_libTimeStamp != 0)
   {
      char tb[32];
      fprintf(the_file, "%sLibTimeStamp: %s\n", indent, ctime_r(&my_libTimeStamp, tb));
   }

   fprintf( the_file, "%sEnd of DebugDump of %s, %s\n",
            EV_NS( Indent( the_indent )),
            EV_NS( ev_GetTypeStr( GetType() )),
            EV_NS( GetName() ));
}

//------------------------------------------------------------------------------
struct ltALO
{
      bool operator()(const UTL_ApplicationLibrary* s1, const UTL_ApplicationLibrary* s2) const
      {
         return ( s1 < s2 );
      }
};

static map< const UTL_ApplicationLibrary*,
            DLLApplication< VMemArray, EV_RefString >,
            ltALO > my_olay;

void UTL_ApplicationLibrary::destroy4overlay()
{
   my_olay[ this ] = makeCopy();
   my_application.destroy();
}

//------------------------------------------------------------------------------
void UTL_ApplicationLibrary::loadDependsOn()
{
   // this is used to prevent reloading of an object which already started loading
   // due to circular dependency
   my_visited = true;

   // add appl lib objects of given names
   unsigned num = my_application.getNumDependsOnNames();
   for (unsigned idx = 0; idx < num; ++idx) {
      const char *name = my_application.getDependsOnName(idx);
      if (name) {
         // load the depends on lib first if not loaded yet
         BaseSymbol *obj = TR_FindSymbol(name);
         if (obj && obj->GetType() == EV_APPL_LIB && obj->ParseAndLoad()) {
            addDependsOnAppl((UTL_ApplicationLibrary *)obj, false);
         }
         else {
            char buf[512];
            sprintf(buf, "Invalid DependsOnLibrary '%s' is specified in the "
                    "ApplicationLibrary '%s'", name, GetFullName());
            tr_error_handler(EVERROR, DYNAMIC_LINK_MID, TR, "ERROR_1_STR", 0,
                             __FILE__, __LINE__, buf);
         }
      }
   }

   // add unso files of given names
   num = my_application.getNumDependsOnNamesUnso();
   for (unsigned idx = 0; idx < num; ++idx) {
      const char *name = my_application.getDependsOnNameUnso(idx);
      if (name)
         addDependsOnUnso(name, false);
   }

   my_application.clearDependsOnNames();
   my_visited = false;
}

//------------------------------------------------------------------------------
boolean UTL_ApplicationLibrary::ParseAndLoad__vtl()
{
   if (EV_CURTP->GetLoadWithNoBinaries()) // skip loading if no binaries
       return true;

   if (my_visited)
      return TRUE;

    if (libraryLoaded)
        return TRUE;

    libraryLoaded = true;

   my_application.setLoadFromPath(dir_part(getLoadFromFile()));

   DLLApplication< VMemArray, EV_RefString > prev;
   if( IsToOverlay() )
   {
      map< const UTL_ApplicationLibrary*,
         DLLApplication< VMemArray, EV_RefString >,
         ltALO >::iterator it = my_olay.find( this );

      if( it != my_olay.end() )
      {
         prev = it->second;
         my_olay.erase( it );
      }

      ResetToOverlay();
   }

#if defined(PHASE_EV_LIB)
   if( ObjectProcess::is_syntax_checked() ) return TRUE;
#endif

   EV_RefString name( getLibraryFullname() );

   bool overlay = false;
   EV_RefString pFull( prev.getLibraryNameFullname() );
   if( pFull.hasString() && ( name != pFull ))
   {
      EV_RefString err;
      err.sprintf( "The application library named '%s%s%s' was previously loaded from\n   ",
                   PREFIX, my_application.getLibraryNameString().getSafeString(), EXTENSION);
      err += prev.getLibraryPathFullname();
      err += "\n\nDo you want to replace it with " + name;

      if( tr_error_handler( ERR_YES_NO, DYNAMIC_LINK_MID, TR, "ERROR_1_STR", 0,
                            __FILE__, __LINE__, err.getSafeString() ) == 2 )
      {
         EVSOToBeInstalled::addEVSOLoadingErrorMsg( name );
         updateShmem( prev );
         PutAioLoadFromFile(pFull.getString());
         return TRUE;
      }
      overlay = true;
   }

   // load depends on libraries
   loadDependsOn();

   {
      ostream& os = ObjectProcess::get_log_stream();
      os << endl
         << "      UNSO File: " << name << " Overlay?(" << boolalpha
         << IsRequestOverlay() << noboolalpha << ")" << endl;
      for( unsigned jj = 0; jj < getNumIncludeFiles(); ++jj )
         os << "         Header: " << getIncludeFileFullname( jj ) << endl;
      for( unsigned jj = 0; jj < getNumSourceFiles(); ++jj )
         os << "         Source: " << getSourceFileFullname( jj ) << endl;
   }

   if (validFileToLoad(name, !overlay))
      if (overlay) // unload prev file and add libraries to load
         unloadOverlaidFile(pFull, true);
      else
         EVSOToBeInstalled::addLibrary( name, this );
   else
      if (overlay) // unload prev file
         unloadOverlaidFile(pFull, false);
      else
         EVSOToBeInstalled::addEVSOLoadingErrorMsg( name );

   return TRUE;
}

//------------------------------------------------------------------------------
bool UTL_ApplicationLibrary::validFileToLoad(EV_RefString &libFile, bool tryOldName)
{
   DLLFileStatus status = DLLFileStatus::OK;

   // If a DCV program, skip loading the library because it's loaded elsewhere (163665)
   if (EV_CURTP->IsUDSProgram())
      return true;

   EV_RefString err("Dynamic Link Application Methods:\n");
   err += "   Library Path = " + getLibraryPathFullname(!LtxSoftwareUnitTest) + EOLINE;
   if (my_application.getBuildPathString().hasString())
      err += "   Build   Path = " + getBuildPathFullname() + EOLINE;
   err += "   Library Name = "
       + my_application.getLibraryNameFullname(false, 0, !LtxSoftwareUnitTest) + EOLINE + EOLINE;

   EV_RefString filename(libFile);
   if (access(getLibraryPathFullname(), (R_OK | X_OK)) == -1) {
      err += "   Unable to access the library path." + EOLINE;
      status += DLLFileStatus::NO_PATH;
   }
   else if (access(libFile, F_OK) == -1) {
      bool noLibFile = true;
      if (tryOldName) { // check if old file exists
         // get the file name with an old extension
         EV_RefString oldFile(libFile);
         oldFile.removeTail(strlen(EXTENSION));
         oldFile += OLD_EXTENSION;

         // use the old file if exists
         if (access(oldFile, F_OK) != -1) {
            filename = oldFile;
            noLibFile = false;
         }
      }
      if (noLibFile) {
         err += "   No application library file. May need to recompile the library." + EOLINE;
         status += DLLFileStatus::NO_EVSO;
      }
   }

   bool out  = false;
   bool miss = false;
   EV_RefString buf;
   for (unsigned jj = 0; jj < getNumIncludeFiles(); ++jj) {
      EV_RefString file(getIncludeFileFullname(jj));
      if (access(file, F_OK) == -1) {
         buf += "    missing  ";
         miss = true;
      }
      else if (!status.is_set(DLLFileStatus::NO_EVSO) &&
               Source_Selection::check_file_date(filename, file) < 0) {
         buf += "    newer    ";
         out = true;
      }
      else
         buf += "             ";
      buf += getIncludeFile(jj) + EOLINE;
   }

   for (unsigned jj = 0; jj < getNumSourceFiles(); ++jj) {
      EV_RefString file(getSourceFileFullname(jj));
      if (access(file, F_OK) == -1) {
         buf += "    missing  ";
         miss = true;
      }
      else if (!status.is_set(DLLFileStatus::NO_EVSO) &&
               Source_Selection::check_file_date(filename, file) < 0) {
         buf += "    newer    ";
         out = true;
      }
      else
         buf += "             ";
      buf += my_application.getSourceFile(jj, false) + EOLINE;
   }

   if (miss) status += DLLFileStatus::MISSING;
   if (out)  status += DLLFileStatus::COMPILE;
   if (out || miss) {
      if (miss) err += "   Some files are missing." + EOLINE;
      err += buf;
   }

   bool compile = EVSOExtRef::auto_compilation();
   bool install = true;
   if (status.is_set(DLLFileStatus::NO_PATH) ||
       status.is_set(DLLFileStatus::NO_EVSO + DLLFileStatus::MISSING) ||
       (!compile && status.is_set(DLLFileStatus::NO_EVSO))) {
      tr_error_handler(EVERROR, DYNAMIC_LINK_MID, TR, "ERROR_2_STR", 0,
                        __FILE__, __LINE__, err.getSafeString(),
                        "Unable to install the library file");
      install = false;
   }
   else if ((status.is_set(DLLFileStatus::COMPILE) ||
             status.is_set(DLLFileStatus::NO_EVSO)) && compile) {
      if (!compile_method())
         install = false;
      else if (filename != libFile) // if old .unso.so
         filename = libFile; // restore file name since successfully compiled with new name
   }
   else if (status.is_set(DLLFileStatus::COMPILE)) {
      char msg[1024];
      snprintf(msg, 1024, "Warning: Found dirty library %s\n",
                          getLibraryFullname().getSafeString());
      outputToDataViewer(msg);
   }

   if (install) {
      if (validVersion(filename, compile)) {
         if (filename != libFile) { // if old .unso.so
            libFile    = filename; // return old file name
            my_oldName = filename; // save old file name for unloadLibrary()
         }
         return true;
      }
      // if invalid version and auto compile is on, force recompile
      else if (compile && compile_method(true))
         return true;
   }
   return false;
}

//------------------------------------------------------------------------------
boolean
UTL_ApplicationLibrary::ValidForSessionType__vtl(EVX_SESSION_TYPE sessionType)
{
   return ((sessionType == EVX_UNISON_SESSION_TYPE) ? true : false);
}


//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
UTL_ApplLibSearchPath::UTL_ApplLibSearchPath()
{}

//------------------------------------------------------------------------------
UTL_ApplLibSearchPath::~UTL_ApplLibSearchPath()
{}

//------------------------------------------------------------------------------
const char* UTL_ApplLibSearchPath::siteConfigName() const
{
   return my_paths.siteConfigName().getString();
}

//------------------------------------------------------------------------------
SM_RefString UTL_ApplLibSearchPath::siteConfigNameString() const
{
   return my_paths.siteConfigName();
}

//------------------------------------------------------------------------------
unsigned UTL_ApplLibSearchPath::getNumSearchPaths() const
{
   return my_paths.numSearchPaths();
}

//------------------------------------------------------------------------------
const char* UTL_ApplLibSearchPath::getSearchPath( unsigned the_index ) const
{
   return my_paths.getSearchPath( the_index ).getString();
}

//------------------------------------------------------------------------------
unsigned UTL_ApplLibSearchPath::getNumLoadedPaths() const
{
   return my_paths.numLoadedPaths();
}

//------------------------------------------------------------------------------
const char* UTL_ApplLibSearchPath::getLoadedPath( unsigned the_index ) const
{
   return my_paths.getLoadedPath( the_index ).getString();
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
bool UTL_ApplLibSearchPath::installLibraries(const char *defaultPath) const
{
   return my_paths.installLibraries(defaultPath);
}

//------------------------------------------------------------------------------
void UTL_ApplLibSearchPath::setSiteConfigName( const char* the_name )
{
   my_paths.setSiteConfigName( the_name );
}

//------------------------------------------------------------------------------
bool UTL_ApplLibSearchPath::addSearchPath( const char* the_path )
{
   return my_paths.addSearchPath( the_path );
}

//------------------------------------------------------------------------------
bool UTL_ApplLibSearchPath::clearSearchPath()
{
   return my_paths.clearSearchPath();
}

//------------------------------------------------------------------------------
void UTL_ApplLibSearchPath::appendAndLoadSearchPath(const char *path)
{
   // expect this function be called from a tool

	{
		SharedMemory::lock shmLock;

	   // append the search path
	   if (!my_paths.appendSearchPath(path, EV_CURTP->GetAioDefaultPath())) {
		  char buf[512];
		  sprintf(buf, "Cannot add a duplicate search path: %s", path);
		  tr_error_handler(EVERROR, DYNAMIC_LINK_MID, TR, "ERROR_1_STR", 0,
						   __FILE__, __LINE__, buf);
		  return;
	   }
	}

   // invoke object processor to load .unl files in the path
   const char *objProc = ObjectProcessProcessName_Args();
   char buf[2048];
   snprintf(buf, 2048, "%s -l", objProc);
   ObjectProcessorLauncher(buf);

   // send an asynchronous message to utlrt to load libraries under the path
   EV_MsgToGhost(EXEC_LOAD_SEARCH_PATH_LIBS);
}

//------------------------------------------------------------------------------
void UTL_ApplLibSearchPath::loadLastSearchPath(const char *defaultPath) const
{
   my_paths.loadLastSearchPath(defaultPath);
}

//------------------------------------------------------------------------------
unsigned UTL_ApplLibSearchPath::getNumFoundLibs() const
{
   return my_paths.numFoundLibs();
}

//------------------------------------------------------------------------------
bool UTL_ApplLibSearchPath::getFoundLib(unsigned             index,
                                        SearchPathLibStatus &status,
                                        EV_RefString        &file,
                                        EV_RefString        &path) const
{
   const char *filename = my_paths.getFoundLibFile(index);
   if (!filename)
      return false;

   // find last slash
   const char *fileptr = strrchr(filename, '/') + 1;

   // set the values to return
   status = my_paths.getFoundLibStatus(index);
   file   = fileptr;
   path.copy(filename, fileptr - filename - 1, 0);
   return true;
}

//------------------------------------------------------------------------------
const char *UTL_ApplLibSearchPath::getFoundLibFile(unsigned index) const
{
   return my_paths.getFoundLibFile(index);
}

//------------------------------------------------------------------------------
void UTL_ApplLibSearchPath::addFoundLib(const char *filename, SearchPathLibStatus status)
{
   my_paths.addFoundLib(filename, status);
}

//------------------------------------------------------------------------------
int UTL_ApplLibSearchPath::getFoundLibIndex(const char *filename, bool loaded) const
{
   return my_paths.getFoundLibIndex(filename, loaded);
}

//------------------------------------------------------------------------------
bool UTL_ApplLibSearchPath::getFoundIncPaths(unsigned      index,
                                             const char   *prefix,
                                             const char   *extension,
                                             EV_RefString &path,
                                             EV_RefString &libNamePath) const
{
   return my_paths.getFoundIncPaths(index, prefix, extension, path, libNamePath);
}

//------------------------------------------------------------------------------
unsigned UTL_ApplLibSearchPath::getNumFoundUNLs() const
{
   return my_paths.numFoundUNLs();
}

//------------------------------------------------------------------------------
bool UTL_ApplLibSearchPath::getFoundUNL(unsigned      index,
                                        EV_RefString &file,
                                        EV_RefString &path) const
{
   const char *filename = my_paths.getFoundUNLFile(index);
   if (!filename)
      return false;

   // find last slash
   const char *fileptr = strrchr(filename, '/') + 1;

   // set the values to return
   file = fileptr;
   path.copy(filename, fileptr - filename - 1, 0);
   return true;
}

//------------------------------------------------------------------------------
const char *UTL_ApplLibSearchPath::getFoundUNLFile(unsigned index) const
{
   return my_paths.getFoundUNLFile(index);
}

//------------------------------------------------------------------------------
void UTL_ApplLibSearchPath::addFoundUNL(const char *filename)
{
   my_paths.addFoundUNL(filename);
}

//------------------------------------------------------------------------------
bool UTL_ApplLibSearchPath::generateLoadedPaths( const char* the_name,
                                                 bool        the_newTestProg )
{
   return my_paths.generateLoadedPaths( the_newTestProg, the_name );
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
void UTL_ApplLibSearchPath::DebugDump( FILE* the_file, int the_indent ) const
{
//   my_paths.DebugDump( the_indent );
   EV_String anIndent( the_indent, " " );
   const char* indent = anIndent.getSafeString();

   fprintf( the_file, "%sSiteConfigName: %s\n", indent,
            siteConfigNameString().getSafeString() );

   fprintf( the_file, "%sSearchPaths: %d paths\n", indent, getNumSearchPaths() );
   for( unsigned ii = 0; ii < getNumSearchPaths(); ++ii )
      fprintf( the_file, "%s             %s\n", indent,
               my_paths.getSearchPath( ii ).getSafeString() );

   fprintf( the_file, "%sLoadedPaths: %d paths\n", indent, getNumLoadedPaths() );
   for( unsigned ii = 0; ii < getNumLoadedPaths(); ++ii )
      fprintf( the_file, "%s             %s\n", indent,
               my_paths.getLoadedPath( ii ).getSafeString() );

   fprintf(the_file, "%sFoundLibs: %d libs\n", indent, getNumFoundLibs());
   for (unsigned ii = 0; ii < getNumFoundLibs(); ++ii)
      fprintf(the_file, "%s           %s, %s\n", indent,
              my_paths.getFoundLibFile(ii), my_paths.getFoundLibStatusStr(ii));
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
DLLSearchPath<SMemArray,SM_RefString> const& UTL_ApplLibSearchPath::getPaths() const
{
   return my_paths;
}


//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
AppLibGroup::AppLibGroup() : _fail(false), _groupId(-1), _skip(0)
{
}

AppLibGroup::AppLibGroup(AppLibList &libList, int groupId)
    : _libList(libList), _fail(false), _groupId(groupId), _skip(0)
{
}

AppLibGroup::AppLibGroup(const AppLibGroup &grp)
    : _libList(grp._libList), _fail(grp._fail), _groupId(grp._groupId), _skip(grp._skip)
{
}

AppLibGroup &AppLibGroup::operator=(const AppLibGroup &grp)
{
  if (&grp != this) {
    _libList = grp._libList;
    _fail    = grp._fail;
    _groupId = grp._groupId;
    _skip    = grp._skip;
  }
  return *this;
}

void AppLibGroup::print()
{
  cout << "AppLibGroup: id=" << _groupId << ",";
  for (AppLibList::iterator itr = _libList.begin(); itr != _libList.end(); ++itr)
    cout << " " << (*itr)->getLibraryName();
  cout << endl;
}
