////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation   2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/objects/application_library/UTL_ApplicationLibrary.cpp
//
////////////////////////////////////////////////////////////////////////////////
#pragma once

#include <time.h>
#include <vector>
#include "mtplib/mtp_boolean.h"
#include <EV_StrArray.hxx>
#include "include/EV_String.hxx"
#include <SM_String.hxx>
#include <SMemArray.hxx>
#include <DLLApplication.hxx>
#include <DLLSearchPath.hxx>
#include <symtab.hxx>
#include <Chrptr1dArray.hxx>

class UTL_ApplicationLibrary;
typedef BaseSymbolShm1D<UTL_ApplicationLibrary> UTL_ApplicationLibraryArray;

typedef std::vector<UTL_ApplicationLibrary *> AppLibList;
class AppLibGroup;
typedef std::vector<AppLibGroup> AppLibGroupList;

class DLLFileStatus;
class HP_ObjectList;

class UTL_ApplicationLibrary : public BaseSymbol
{
   public:
      enum UIEvent { VALUE_CHANGED };
      static const char *EXTENSION;
      static const char *PREFIX;
      static const char *OLD_EXTENSION;

      UTL_ApplicationLibrary();
      UTL_ApplicationLibrary( const char* the_name, const char * from_aio_path = nullptr );
      UTL_ApplicationLibrary( const UTL_ApplicationLibrary& the_lib );
      UTL_ApplicationLibrary& operator=( const UTL_ApplicationLibrary& the_lib );

      const char*  getLibraryName() const;
      EV_RefString getLibraryFullname( bool        the_resolved = true,
                                       const char* the_from     = NULL ) const;

      const char*  getLibraryPath() const;
      EV_RefString getLibraryPath(bool relative) const;
      EV_RefString getLibraryPathFullname( bool        the_resolved = true,
                                           const char* the_from     = NULL ) const;

      const char*  getBuildPath() const;
      EV_RefString getBuildPathFullname( bool        the_resolved = true,
                                         const char* the_from     = NULL ) const;

      bool         isLibraryTypeOptimized() const;

      unsigned     getNumIncludePaths() const;
      const char*  getIncludePath( unsigned the_index ) const;
      EV_RefString getIncludePathFullname( unsigned    the_index,
                                           bool        the_resolved = true,
                                           const char* the_from     = NULL ) const;

      unsigned     getNumIncludeFiles() const;
      const char*  getIncludeFile( unsigned the_index ) const;

      // Will be the first found header file or where the appl. is loaded from
      EV_RefString getIncludeFileFullname( unsigned    the_index,
	                                   bool        the_resolved = true,
	                                   const char* the_from     = NULL ) const;

      unsigned     getNumLinkerPaths() const;
      const char*  getLinkerPath( unsigned the_index ) const;

      unsigned     getNumLinkerFlags() const;
      const char*  getLinkerFlag( unsigned the_index ) const;

      unsigned     getNumCompilerFlags() const;
      const char*  getCompilerFlag( unsigned the_index ) const;

      unsigned     getNumSourceFiles() const;
      const char*  getSourceFile( unsigned the_src ) const;
      const char*  getSourceFileString(unsigned src) const;
      EV_RefString getSourceFileFullname( unsigned    the_src,
                                          bool        the_resolved = true,
                                          const char* the_from     = NULL ) const;
      EV_RefString getSourcePathFullname(unsigned    src,
                                         bool        resolved = true,
                                         const char* from     = NULL ) const;

      unsigned     getNumCompilerFlagsOfSource(unsigned src) const;
      const char * getCompilerFlagOfSource(unsigned src, unsigned index) const;

      unsigned                getNumDependsOnAppl() const;
      unsigned                getNumDependsOnUnso() const;
      UTL_ApplicationLibrary *getDependsOnAppl(unsigned index) const;
      const char             *getDependsOnUnso(unsigned index) const;

      void setLibraryName( const char* the_name );
      void setLibraryPath( const char* the_path, bool save = true);
      void setBuildPath( const char* the_path );
      void setLibType(bool optimized);
      bool setLibraryType(bool optimized); // for tool

      // add...    -- append at the end, string must not be empty
      // remove... -- remove at the index, and compress the array
      // replace.. -- replace at the index only within range, must have string
      // move...   -- move the_num items from the_from into the_to
      bool addIncludePath( const char* the_path, bool addDuplicate = false );
      bool removeIncludePath( unsigned the_index );
      bool replaceIncludePath( unsigned the_index, const char* the_path );
      bool moveIncludePath( unsigned the_from, unsigned the_num, unsigned the_to );

      bool addIncludeFile( const char* the_file );
      ApplLibReturnCode addIncludeFileFullname( const char* the_file, bool the_relativeResolved = true );
      bool removeIncludeFile( unsigned the_index );
      bool replaceIncludeFile( unsigned the_index, const char* the_file );

      bool addLinkerPath( const char* the_path, bool addDuplicate = false );
      bool removeLinkerPath( unsigned the_index );
      bool replaceLinkerPath( unsigned the_index, const char* the_path );
      bool moveLinkerPath( unsigned the_from, unsigned the_num, unsigned the_to );

      bool addLinkerFlag( const char* the_flag );
      bool removeLinkerFlag( unsigned the_index );
      bool replaceLinkerFlag( unsigned the_index, const char* the_flag );
      bool moveLinkerFlag( unsigned the_from, unsigned the_num, unsigned the_to );

      bool addCompilerFlag( const char* the_flag );
      bool removeCompilerFlag( unsigned the_index );
      bool replaceCompilerFlag( unsigned the_index, const char* the_flag );
      bool moveCompilerFlag( unsigned the_from, unsigned the_num, unsigned the_to );

      bool addSourceFile( const char* the_file );
      ApplLibReturnCode addSourceFileFullname( const char* the_file, bool the_relativeResolved = true );
      bool removeSourceFile( unsigned the_index );
      bool renameSourceFile( unsigned the_index, const char* the_file );

      bool addDependsOnAppl(UTL_ApplicationLibrary *appl);
      bool removeDependsOnAppl(unsigned index);
      bool replaceDependsOnAppl(unsigned index, UTL_ApplicationLibrary *appl);
      bool moveDependsOnAppl(unsigned from, unsigned num, unsigned to);

      bool addDependsOnUnso(const char *unsoFile);
      bool removeDependsOnUnso(unsigned index);
      bool replaceDependsOnUnso(unsigned index, const char *unsoFile);
      bool moveDependsOnUnso(unsigned from, unsigned num, unsigned to);

      void clearDependsOn();
      bool isDependsOn(const UTL_ApplicationLibrary *appl) const;

      // To generate (compile/link) the library under the configuration.
      // Be default, using no configuration.
      // the_extraCFlags      -- any compiler flags to be added in addition to
      //                         those found in the application library object
      // the_compilationOfAll -- to compiles all the sources regarding of changes.
      DLLFileStatus generateLibrary( const char*  the_extraCFlags = NULL,
                                     bool         the_compilationOfAll = false ) const;

      // This command is mostly a wrapper around DLLApplication::generateLibraryCommand
      // Except it also checks to see if the library should be skipped and writes the makefile
      EV_RefString  generateLibraryCommand( const char*    the_extraCFlags = NULL,
                                            const char *   command = "library",
                                            const char *   make = "gmake",
                                            bool           parallel = true,
                                            const char *   mount_point = NULL);

      bool needCompilation() const;

      // To install the library into the enVision system
      bool loadLibrary(const char *filename = 0,
                       bool keepOld = false, bool print = false, bool *timeout = 0);

      // To uninstall the library.  The_synch is to indicate if the resync to
      // mid needs to be called when uninstalling the library (i.e. fall-back),
      // not during the compilation
      bool unloadLibrary(bool keepOld = false, bool print = false);

      void destroy4overlay();

      //---------------------------------------------------------------------------
      void setDescription( const EVSODescription* the_dscp );
      const EVSODescription* getDescription() const;

      //---------------------------------------------------------------------------
      static EV_RefString getMethodSourceFile(const char *methodName);
      static EV_RefString getAllSourcePath(const char *delimiter = ":");
      static bool foundAllLibSrcFiles();

      // Determine that the filename is a library to be loaded (.evso/.unso).
      // Return true if the filename is a library, otherwise false.
      // the_overlayStatus is the status regarding the successful of the
      // overlaying of the library.
      static bool overlayLibrary( const EV_RefString& the_filename,
                                  bool&               the_overlayStatus,
                                  bool                the_objectOverlay    = true,
                                  bool                the_relativeResolved = true );

      // Request to see if the library given is supposed to be loaded in the
      // correct session type.  And if not, should the error be reported.
      static bool ableToLoadLibrary( const EV_RefStrAry& the_libraries,
                                     EV_RefStrAry&       the_ableToInstall );

      static bool loadLibraries( HP_ObjectList* the_list );
      static void unloadAllLibraries();

      static EV_RefString getUnisonVersion();
      static bool largerLibVersion(const char   *filename, // true if libVer > curVer
                                   EV_RefString &curVer,
                                   EV_RefString &libVer);
      static bool validVersion(const char *filename, bool autoCompile = false);

      // Command to start appLibBuilder
      static EV_RefString getAppLibBuilder(bool force = false, const char *cflags = 0,
                                           bool reloadOnly = false);

      // Check if the same name library file is found in search path
      // name can be application lib name or unso file name
      static bool foundInSearchPath(const char *name);

      //---------------------------------------------------------------------------
      // For ObjectProcessor only
      //   begSrcField -- so that when doing addSourceFile, addSourcePath and/or
      //                  add CompilerFlags, this is for current source file.
      //   endSrcField -- to terminate the source field info.
      void begSrcField();
      void endSrcField();
      void addDependsOnName(const char *appLibName);
      void addDependsOnNameUnso(const char *unsoFile);

      const char *getLoadFromFile() const;
      const char *getLoadFromPath() const;

      bool hasRelativePath() const;
      void updatePath(const char *path, const char *file);
      void updateLoadFrom(const char *path, const char *file);

      bool processSaveAs(const char *path, const char *file, bool skipQuery = false);
      static bool reloadSaveAsLibs(AppLibList &appLibs, bool print);

      static void getAncestors(AppLibGroupList &groups, AppLibList &appLibs);
      static void buildLibGroups(AppLibGroupList &newGrpList, AppLibGroupList &groups);
      bool  oldLibFileLoaded() const;
      const char *getPrevLibName() const;
      static EV_RefString getAppLibName(const EV_RefString &unsoFilename);

      bool needReloading() const;
      void updateLibTimeStamp();
      static void outputToDataViewer(const char *msg);

      std::vector<std::string> getSourceDestPaths() const { return my_application.getSourceDestPaths(); }
      std::string getPathToRunMakefileFrom() const { return my_application.getPathToRunMakefileFrom(); }


      AppLibCompileInfo getCompileInfo() const;

      static AppLibList getAllLibraries();
      
      // True if this is an ApplicationLibrary object with no sources, but does have a LibraryPath
      // and optionally __LinkerPath and __DependsOnLibrary fields
      bool isLinkOnlyLib() const { return my_application.isLinkOnlyLib(); }

   protected:
      ~UTL_ApplicationLibrary();

      virtual boolean ParseAndLoad__vtl();
      virtual void    SetAncChange__vtl( BaseStatusObj*    the_obj,
                                         const EVO_Status& the_status,
                                         EVO_StatusData*   the_data );
      virtual void    DebugDump__vtl( FILE*        the_file,
                                      unsigned int the_indent,
                                      const char*  the_select ) const;
      virtual void    RenameActions__vtl(const char *oldName);

      virtual boolean ValidForSessionType__vtl(EVX_SESSION_TYPE sessionType);

   private:
      bool compile_method(bool force = false) const;
      bool searchSourceFile(const char   *filename,
                            bool          filenameOnly,
                            EV_RefString &fullSrcFile) const;
      static bool searchSourceFile(const char   *filename,
                                   const char   *dllFile,
                                   EV_RefString &fullSrcFile);
      static bool searchLibSrcPath(EV_RefString &srcPath,
                                   const EV_RefString &dllPath, const char *dllFile,
                                   const char *libName, const char *srcFile = 0);
      static void appendPath(EV_RefString       &path,
                             const EV_RefString &pathToAdd,
                             const char         *delimiter);

      static UTL_ApplicationLibrary* create( const EV_RefString& the_unso,
                                             bool&               the_create,
                                             bool                the_relative );

      static EV_RefString getFileExtension(const EV_RefString &lib);

      typedef DLLApplication<VMemArray,EV_RefString> VMemDllAppl;

      bool addDependsOnAppl(UTL_ApplicationLibrary *appl, bool setDirty);
      bool addDependsOnUnso(const char *unsoFile, bool setDirty);
      bool dependsOn(const UTL_ApplicationLibrary *appl) const;
      bool validDependsOnAppl(const UTL_ApplicationLibrary *appl) const;
      void setDependsOnIncPaths(VMemDllAppl &vDll, const char* mount_point) const;
      void setDependsOnInfo(VMemDllAppl &vDll, const char* mount_point) const;
      void loadDependsOn();
      bool isHeaderFileDirty(time_t libTime) const;
      bool validFileName(const char *unsoFile, bool unsoOnly = true) const;
      int  prepareMove(int max, unsigned from, unsigned num, unsigned to,
                       unsigned &fromIndex, unsigned &toIndex, unsigned &end) const;

      static int  searchGroupId(AppLibGroupList &newGrpList, AppLibList &appList);
      static void addListToGroup(AppLibGroupList &newGrpList,
                                 AppLibGroup     &group, int targetGrpId);

      void getAncestors(AppLibList &appLibs);
      bool foundInList(const AppLibList &appLibs) const;
      void loadPrevLibrary(bool failed, bool print);
      void unloadPrevLibrary(bool print);
      void clearPrevLibName();
      bool reloadPrevLibs(AppLibList &appLibs, bool print);
      void unloadAndAddLibs();
      void unloadOverlaidFile(const char *prevFile, bool addLibs);
      bool validFileToLoad(EV_RefString &libFile, bool tryOldName);
      EV_RefString getLoadedLibFullname() const;

      //---------------------------------------------------------------------------
      // Make a copy of the application library information to be used.  This is
      // a virtual memory copy of the application.
      DLLApplication<VMemArray,EV_RefString> makeCopy() const;
      void updateShmem( const DLLApplication<VMemArray,EV_RefString>& the_appl );

      DLLApplication<SMemArray,SM_RefString> my_application;
      EVSODescriptionPtr                     my_loadLibrary;
      SM_RefString                           my_oldName; // for unloadLibrary()
      UTL_ApplicationLibraryArray            my_dependsOnAppl;
      Chrptr1dArray                          my_dependsOnUnso;
      bool                                   my_visited;  // for loadDependsOn()
      bool                                   libraryLoaded;
      SM_RefString                           my_prevName; // for SaveAs support
      time_t                                 my_libTimeStamp;
}; // UTL_ApplicationLibrary */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
class UTL_ApplLibSearchPath : public BaseSharedObject
{
   public:
      UTL_ApplLibSearchPath();
      ~UTL_ApplLibSearchPath();

      const char*  siteConfigName() const;
      SM_RefString siteConfigNameString() const;
      
      // The initial paths to be looked at and saved as part of test prog.
      unsigned     getNumSearchPaths() const;
      const char*  getSearchPath( unsigned the_index ) const;

      // All the paths (initial and any additional paths found in paths.cfg)
      unsigned     getNumLoadedPaths() const;
      const char*  getLoadedPath( unsigned the_index ) const;

      bool installLibraries(const char *defaultPath) const;

      void setSiteConfigName( const char* the_name );

      bool addSearchPath( const char* the_path );
      bool clearSearchPath();

      void appendAndLoadSearchPath(const char *path);
      void loadLastSearchPath(const char *defaultPath) const;

      // for .un.so libraries found in search paths
      // status tells why some are found but not loaded
      unsigned    getNumFoundLibs() const;
      bool        getFoundLib(unsigned             index,
                              SearchPathLibStatus &status,
                              EV_RefString        &file,
                              EV_RefString        &path) const;
      const char *getFoundLibFile(unsigned index) const;
      void        addFoundLib(const char *filename, SearchPathLibStatus status);
      int         getFoundLibIndex(const char *filename, bool loaded = true) const;
      bool        getFoundIncPaths(unsigned      index,
                                   const char   *prefix,
                                   const char   *extension,
                                   EV_RefString &path,
                                   EV_RefString &libNamePath) const;

      // for .unl files found in search paths
      unsigned    getNumFoundUNLs() const;
      bool        getFoundUNL(unsigned index, EV_RefString &file, EV_RefString &path) const;
      const char *getFoundUNLFile(unsigned index) const;
      void        addFoundUNL(const char *filename);

      bool generateLoadedPaths( const char* the_name        = NULL,
                                bool        the_newTestProg = false );

      void DebugDump( FILE* the_os = stderr, int the_indent = 0 ) const;

      DLLSearchPath<SMemArray,SM_RefString> const& getPaths() const;

   private:
      DLLSearchPath<SMemArray,SM_RefString> my_paths;
      bool                                  my_loaded;
};

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
class AppLibGroup
{
public:
   AppLibGroup();
   AppLibGroup(AppLibList &libList, int groupId = -1);
   AppLibGroup(const AppLibGroup &grp);
   ~AppLibGroup() {}

   AppLibGroup &operator=(const AppLibGroup &grp);

   AppLibList             &getLibList()          { return _libList; }
   int                     getNumLibs() const    { return _libList.size(); }
   bool                    compileFailed() const { return _fail; }
   int                     getGroupId() const    { return _groupId; }
   UTL_ApplicationLibrary *getSkip() const       { return _skip; }

   void setFail()                            { _fail = true; }
   void setGroupId(int id)                   { _groupId = id; }
   void setSkip(UTL_ApplicationLibrary *app) { if (!_skip) _skip = app; }
   void print();

private:
   AppLibList              _libList; // libs belong to the group
   bool                    _fail;    // some libraries fail to compile
   int                     _groupId; // used while building the groups
   UTL_ApplicationLibrary *_skip;    // first lib skipped compile
};
