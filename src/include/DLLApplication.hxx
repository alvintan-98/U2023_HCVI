////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#pragma once

#include <functional>
#include <vector>
#include <string>
#include <utility>
#include <iostream>

#include <EV_StrArray.hxx>
#include "include/EV_String.hxx"
#include <pointer_base.hxx>
#include <DLLFileStatus.hxx>
#include "include/EV_String.hxx"

// CONSTANT DECLARATION ********************************************************
enum ApplDirtyType { Appl_None, Appl_Relink, Appl_Recompile };
enum ApplLibReturnCode { ApplLib_Succeeded, ApplLib_DupFileName,
                         ApplLib_FileNameEmpty, ApplLib_InternalError };


// Used to support LSP from TestTool
struct AppLibCompileInfo
{
  std::string workingDir; // g++ command working dir (used to resolve relative includes)
  std::string flags; // g++ command flags (-I's, etc)
  std::vector<std::string> sources; // List of cpp files relative to workingDir
};

template<template<class T> class A, class T> class DLLSearchPath;

// CLASS DECLARATION ***********************************************************
// Class T is a reference counting string either lives in shared or virtual memory
template<template<class T> class A, class T> class DLLApplication
{
   public:
      static const char* EXTENSION;
      static const char* PREFIX;
      static const char* OLD_EXTENSION;

      DLLApplication();
      DLLApplication( const DLLApplication<A,T>& the_application );
      ~DLLApplication() {}

      DLLApplication<A,T>& operator=( const DLLApplication<A,T>& the_appl );

      const char* getLibraryName() const;
      const char* getLibraryPath() const;
      const char* getBuildPath() const;
      const char* getLoadFromPath() const;
      bool        getLibraryType() const;
      const char* getLibraryTypeName() const;

      unsigned    getNumIncludePaths() const;
      const char* getIncludePath( unsigned the_index ) const;

      unsigned    getNumIncludeFiles() const;
      const char* getIncludeFile( unsigned the_index ) const;

      unsigned    getNumLinkerPaths() const;
      const char* getLinkerPath( unsigned the_index ) const;

      unsigned    getNumLinkerFlags() const;
      const char* getLinkerFlag( unsigned the_index ) const;

      unsigned    getNumCompilerFlags() const;
      const char* getCompilerFlag( unsigned the_index ) const;

      unsigned    getNumSourceFiles() const;
      const char* getSourceFile( unsigned the_src, bool filenameOnly = true ) const;

      unsigned    getNumCompilerFlagsOfSource( unsigned the_src ) const;
      const char* getCompilerFlagOfSource( unsigned the_src,
                                           unsigned the_index ) const;

      T getLibraryNameString() const;
      T getLibraryPathString() const;
      T getBuildPathString() const;
      T getLoadFromPathString() const;
      T getIncludePathString( unsigned the_index ) const;
      T getIncludeFileString( unsigned the_index ) const;
      T getLinkerPathString( unsigned the_index ) const;
      T getLinkerFlagString( unsigned the_index ) const;
      T getCompilerFlagString( unsigned the_index ) const;
      T getSourceFileString( unsigned the_src ) const;
      T getCompilerFlagOfSourceString( unsigned the_src, unsigned the_index ) const;

      // Will return just the library name <name>.unso.  However, when the_arch
      // is true, <arch_name>/<name>.unso.  The configuration name is optional.
      // The configuration name is part of the arch_name.
      EV_RefString getJustLibraryName( bool the_arch = false ) const;
      EV_RefString searchLibFullname() const;
      EV_RefString getLibraryNameFullname( bool        the_resolved = true,
                                           const char* the_from     = NULL,
                                           bool        the_arch     = true ) const;
      EV_RefString getLibraryPathFullname( bool        the_resolved = true,
                                           const char* the_from     = NULL ) const;
      EV_RefString getBuildPathFullname( bool        the_resolved = true,
                                         const char* the_from     = NULL ) const;
      EV_RefString whereToBuildIntoPath( bool        the_resolved = true,
                                         const char* the_from     = NULL,
                                         bool        the_arch     = true ) const;
      EV_RefString getIncludePathFullname( unsigned    the_index,
                                           bool        the_resolved = true,
                                           const char* the_from     = NULL ) const;

      // Will be the first found header file or where the appl. is loaded from
      EV_RefString getIncludeFileFullname( unsigned    index,
                                           bool        resolved = true,
                                           const char* from     = NULL ) const;

      EV_RefString getSourceFileFullname( unsigned    the_src,
                                          bool        the_resolved = true,
                                          const char* the_from     = NULL ) const;
      EV_RefString getSourcePathFullname(unsigned    src,
                                         bool        resolved = true,
                                         const char* from     = NULL) const;

      EV_RefString getLibraryPath(bool relative) const;

      void setLibraryName( const T& the_name );
      void setLibraryPath( const T& the_path );
      void setLibraryFullname( const T& the_file );
      void setBuildPath( const T& the_path );
      void setLoadFromPath( const T& the_path  );
      void setLibType(bool optimized);
      bool setLibraryType(bool optimized);

      unsigned    getNumDependsOnNames() const;
      const char *getDependsOnName(unsigned index) const;
      void        addDependsOnName(const T &appLibName);
      unsigned    getNumDependsOnNamesUnso() const;
      const char *getDependsOnNameUnso(unsigned index) const;
      void        addDependsOnNameUnso(const T &unsoFile);
      void        clearDependsOnNames();

      unsigned    getNumDependsOnIncPaths() const;
      const char *getDependsOnIncPath(unsigned index) const;
      void        addDependsOnIncPath(const T &path);
      void        clearDependsOnIncPaths();

      // add...    -- append at the end, string must not be empty
      // remove... -- remove at the index, and compress the array
      // replace.. -- replace at the index only within range, must have string
      // rename... -- rename at the index only within range, must have string
      // move...   -- move the_num items from the_from into the_to
      bool addIncludePath( const T& the_path, bool addDuplicate = true );
      bool removeIncludePath( unsigned the_index );
      bool replaceIncludePath( unsigned the_index, const T& the_path );
      bool moveIncludePath( unsigned the_from, unsigned the_num, unsigned the_to );

      bool addIncludeFile( const T& the_file );
      ApplLibReturnCode addIncludeFileFullname( const T& the_file, bool the_relative = true );
      bool removeIncludeFile( unsigned the_index );
      bool replaceIncludeFile( unsigned the_index, const T& the_file );

      bool addLinkerPath( const T& the_path, bool addDuplicate = true );
      bool removeLinkerPath( unsigned the_index );
      bool replaceLinkerPath( unsigned the_index, const T& the_path );
      bool moveLinkerPath( unsigned the_from, unsigned the_num, unsigned the_to );

      bool addLinkerFlag( const T& the_flag );
      bool removeLinkerFlag( unsigned the_index );
      bool replaceLinkerFlag( unsigned the_index, const T& the_flag );
      bool moveLinkerFlag( unsigned the_from, unsigned the_num, unsigned the_to );

      bool addCompilerFlag( const T& the_flag );
      bool removeCompilerFlag( unsigned the_index );
      bool replaceCompilerFlag( unsigned the_index, const T& the_flag );
      bool moveCompilerFlag( unsigned the_from, unsigned the_num, unsigned the_to );

      bool addSourceFile( const T& the_file, bool setDirty = true );
      ApplLibReturnCode addSourceFileFullname( const T& the_file, bool the_relative = true );
      bool removeSourceFile( unsigned the_index );
      bool renameSourceFile( unsigned the_index, const T& the_file, bool setDirty = true );

      bool addCompilerFlagOfSource( unsigned the_src, const T& the_flag );

      // To generate (compile/link) the library under the configuration.
      // Be default, using no configuration. (i.e. cfg number is -1)
      // the_extraCFlags      -- any compiler flags to be added in addition to
      //                         those found in the application library object
      // the_compilationOfAll -- to compiles all the sources regarding of changes.
      DLLFileStatus generateLibrary( bool        the_display          = true,
                                     bool        the_compilationOfAll = false ) const;

      // command to be called by the user to generate library under the
      // configuration given.  If the command returns is empty, look at the
      // status to see what is the problem.  And if want the error message, the
      // user should supply the EV_RefString.
      // the_extraCFlags is addition flags to the compiler
      EV_RefString  generateLibraryCommand( const char *   command = "library",
                                            const char *   make = "gmake",
                                            bool           parallel = true ) const;

      // To be used by MethodCompiler and ltxhome might not be set
      DLLFileStatus update_status();
      DLLFileStatus update_status( EV_RefString& the_err );
      
      // True if this is an ApplicationLibrary object with no sources, but does have a LibraryPath
      // and optionally __LinkerPath and __DependsOnLibrary fields
      bool isLinkOnlyLib() const;

      bool accessLibraryPath() const;
      bool missingSource() const;
      EV_RefString listMissingFile() const;
      bool library_lookup( void  ) const;

      // Will return list of application library name
      EV_RefString scriptNMFile( std::ostream&            the_os,
                                 const EV_RefString& the_ltxhome,
                                 const EV_RefString& the_path,
                                 EV_RefString&       the_libraries,
                                 bool                the_header = true ) const;

      bool isSourceFileDirty(unsigned src) const;
      void setSourceFileDirty(unsigned src, bool dirty);
      ApplDirtyType getDirty() const;
      void setDirty(ApplDirtyType dirty);
      void clearDirtyFlags();

      bool hasRelativePath() const;               // check if any defined path is relative
      void updatePath(const char *newPath);       // update all relative paths
      void updateLinkerPath(const char *newPath); // update linker relative paths

      bool hasTargetFiles(const char *newPath) const;
      EV_RefString copyFiles(const char *newPath, bool overwrite) const;
      bool copyFile(const EV_RefString &from, const EV_RefString &to,
                    bool overwrite, EV_RefString &err) const;

      void destroy();

      //---------------------------------------------------------------------------
      // For ObjectProcessor only
      //   begSrcField -- so that when doing addSourceFile, addSourcePath and/or
      //                  add CompilerFlags, this is for current source file.
      //   endSrcField -- to terminate the source field info.
      void begSrcField() { my_loadingSource = my_sourceFiles.getTotal(); }
      void endSrcField() { my_loadingSource = -1; }

      //---------------------------------------------------------------------------
      void DebugDump( int the_indent = 0 ) const;

      bool writeMakefile(const EV_RefString &ltxPath, const EV_RefString &extraCflags, bool saveTmpFiles) const;

      static EV_RefString getUnisonVersion();
      static bool validVersion(const char *filename, char *err = 0, bool recompile = false);
      static EV_RefString getAppLibName(const EV_RefString &unsoFilename);

      EV_RefString getIncludePaths() const;

      // Returns the paths to where the .o and .d will be
      std::vector<std::string> getSourceDestPaths() const;

      std::string getPathToRunMakefileFrom() const;

      AppLibCompileInfo getCompileInfo(const EV_RefString &ltxPath) const;

      std::string locateDependsOn(EV_RefString const& libName, DLLSearchPath<A,T> const& searchPaths) const;

   private:
      std::pair<std::string, std::vector<std::string>> getSourcesSplitCommonPath() const;
      std::string getLocalDestPath() const;
	string getMakefilePath() const;
	void backupMakefile(const string &path) const;
	void writeHeader(ofstream &out) const;
	void writeFooter(ofstream &out) const;
	void writeLibRule(ofstream &out, const EV_RefString &ltxPath, const EV_RefString &extraCflags, bool saveTmpFiles) const;

      struct SourceInfo
      {
            SourceInfo()
               : my_name(),
                 my_miss( false ),
                 my_dirty(false),
                 my_flag()
            {}

            SourceInfo( const T& the_name )
               : my_name( the_name ),
                 my_miss( false ),
                 my_dirty(false),
                 my_flag()
            {}

            SourceInfo( const SourceInfo& the_info )
               : my_name( the_info.my_name ),
                 my_miss( the_info.my_miss ),
                 my_dirty( the_info.my_dirty ),
                 my_flag( the_info.my_flag )
            {}

            SourceInfo& operator=( const SourceInfo& the_info )
            {
               if( this != &the_info )
               {
                  my_name = the_info.my_name;
                  my_miss = the_info.my_miss;
                  my_dirty = the_info.my_dirty;
                  my_flag = the_info.my_flag;
               }
               return( *this );
            }

            ~SourceInfo() {}

            void DebugDump( int the_indent ) const
            {
               EV_String indent( the_indent, "   " );
               std::cout << indent << "SourceInfo<" << std::setw( 8 ) << std::hex << this
                    << std::dec << "> size(" << sizeof( SourceInfo ) << ");" << std::endl
                    << indent << "   my_name<" << std::setw( 8 ) << std::hex << &my_name << std::dec << ">"
                    << std::boolalpha << " my_miss=" << my_miss
                    << " my_dirty=" << my_dirty << std::endl;
               my_name.DebugDump( the_indent + 2 );
               std::cout << indent << "   my_flag<" << std::setw( 8 ) << std::hex << &my_flag << std::dec << ">" << std::endl;
               my_flag.DebugDump( the_indent + 2 );
            }

            bool save( FILE* the_file, const char* the_indent ) const;

            T                   my_name;
            bool                my_miss;
            bool                my_dirty;
            EV_AryBase< A, T >  my_flag;
      };

      struct ConfigInfo
      {
            ConfigInfo()
               : my_inclPaths(),
                 my_linkPaths(),
                 my_linkFlags(),
                 my_compilers()
            {}

            ConfigInfo( const ConfigInfo& the_info )
               : my_inclPaths( the_info.my_inclPaths ),
                 my_linkPaths( the_info.my_linkPaths ),
                 my_linkFlags( the_info.my_linkFlags ),
                 my_compilers( the_info.my_compilers )
            {}

            ConfigInfo& operator=( const ConfigInfo& the_info )
            {
               if( this != &the_info )
               {
                  my_inclPaths = the_info.my_inclPaths;
                  my_linkPaths = the_info.my_linkPaths;
                  my_linkFlags = the_info.my_linkFlags;
                  my_compilers = the_info.my_compilers;
               }
               return( *this );
            }

            ~ConfigInfo() {}

            void DebugDump( int the_indent ) const
            {
               EV_String indent( the_indent, "   " );
               std::cout << indent << "ConfigInfo<" << std::setw( 8 ) << std::hex << this
                    << std::dec << "> size(" << sizeof( ConfigInfo ) << ");" << std::endl;
               std::cout << indent << "   my_iPath<" << std::setw( 8 ) << std::hex << &my_inclPaths << std::dec << ">" << std::endl;
               my_inclPaths.DebugDump( the_indent + 2 );
               std::cout << indent << "   my_lPath<" << std::setw( 8 ) << std::hex << &my_linkPaths << std::dec << ">" << std::endl;
               my_linkPaths.DebugDump( the_indent + 2 );
               std::cout << indent << "   my_lFlag<" << std::setw( 8 ) << std::hex << &my_linkFlags << std::dec << ">" << std::endl;
               my_linkFlags.DebugDump( the_indent + 2 );
               std::cout << indent << "   my_cFlag<" << std::setw( 8 ) << std::hex << &my_compilers << std::dec << ">" << std::endl;
               my_compilers.DebugDump( the_indent + 2 );
            }

            void clear()
            {
               my_inclPaths.clear();
               my_linkPaths.clear();
               my_linkFlags.clear();
               my_compilers.clear();
            }

            EV_AryBase< A, T >  my_inclPaths;
            EV_AryBase< A, T >  my_linkPaths;
            EV_AryBase< A, T >  my_linkFlags;
            EV_AryBase< A, T >  my_compilers;
      };

      enum InfoEnum { LINKPATH, LINKFLAG, COMPILER, INCLPATH };
      static const char* flagString( InfoEnum the_enum );

      unsigned getConfigInfoTotal( InfoEnum the_enum ) const;
      T getConfigInfoString( InfoEnum the_enum,
                             unsigned the_index ) const;

      bool addConfigInfo( InfoEnum the_enum,
                          const T& the_info, bool addDuplicate = true );
      bool removeConfigInfo( InfoEnum the_enum,
                             unsigned the_index );
      bool replaceConfigInfo( InfoEnum the_enum,
                              unsigned the_index, const T& the_info );
      bool moveConfigInfo( InfoEnum the_enum,
                           unsigned the_from, unsigned the_num, unsigned the_to );

      DLLFileStatus compileStatus() const;

      EV_RefString compileStatusMsg( const EV_RefString& the_err ) const;

      EV_RefString genCfgStr4Script() const;
      EV_RefString genHdrStr4Script( const EV_RefString& the_ltxhome,
                                     bool                the_common = true ) const;
      EV_RefString genSrcStr4Script() const;

      EV_RefString getLibFullname( bool the_resolved,
                                   const char* the_from, bool the_arch ) const;
      EV_RefString getLibraryPathFullnameArch( bool the_resolved,
                                   const char* the_from, bool the_arch ) const;
      EV_RefString getArchWConfig() const;
      EV_RefString getArchForBuild() const;

      EV_RefString includeFileFullname(unsigned    index,
                                       const char *from,
                                       int         incIdx,
                                       int         srcIdx) const;
      EV_RefString includeFileFullname( unsigned    the_index,
                                        bool        the_relative = false,
	                                const char *from = 0,
                                        int        *incIdx = 0,
                                        int        *srcIdx = 0 ) const;
      EV_RefString includeFilenameWithSourcePath(unsigned index, bool resolved, int *idx) const;

      bool resolveFileFullname( const T& the_fullname,
                                T&       the_filename,
                                T&       the_pathname,
                                bool     the_relative ) const;

      T                           my_libraryName;
      T                           my_libraryPath;
      T                           my_buildPath;
      T                           my_loadFromPath;
      bool                        my_libraryType; // true=optimized, false=debug

      EV_AryBase< A, T >          my_includeFiles;

      DLLFileStatus               my_cmpPathStat;
      DLLFileStatus               my_libPathStat;

      int                         my_loadingSource;
      ApplDirtyType               my_dirty;

      EV_AryBase< A, SourceInfo > my_sourceFiles;
      ConfigInfo                  my_configInfo;

      // temporary storage for depends on lib handling
      EV_AryBase<A, T>            my_dependsOnNames;
      EV_AryBase<A, T>            my_dependsOnNamesUnso;
      EV_AryBase<A, T>            my_dependsOnIncPaths;

      static const char* USC_EXT;
      static const char* POSTFIX;
};

//==============================================================================
// This is to convert the DLLApplication between the virtual memory and shared
// memory.
template<template<class FE> class FA, class FV,template<class TE> class TA, class TV>
inline
DLLApplication<TA,TV> makeApplicationCopy( const DLLApplication<FA,FV>& the_appl )
{
   DLLApplication<TA,TV> dll;

   dll.setLibraryName( the_appl.getLibraryName() );
   dll.setLibraryPath( the_appl.getLibraryPath() );
   dll.setBuildPath( the_appl.getBuildPath() );
   dll.setLoadFromPath( the_appl.getLoadFromPath() );
   dll.setLibType( the_appl.getLibraryType() );
   dll.setDirty(the_appl.getDirty());

   for( unsigned ii = 0; ii < the_appl.getNumIncludePaths(); ++ii )
      dll.addIncludePath( the_appl.getIncludePath( ii ));

   for( unsigned ii = 0; ii < the_appl.getNumIncludeFiles(); ++ii )
      dll.addIncludeFile( the_appl.getIncludeFile( ii ));

   for( unsigned ii = 0; ii < the_appl.getNumLinkerPaths(); ++ii )
      dll.addLinkerPath( the_appl.getLinkerPath( ii ));

   for( unsigned ii = 0; ii < the_appl.getNumLinkerFlags(); ++ii )
      dll.addLinkerFlag( the_appl.getLinkerFlag( ii ));

   for( unsigned ii = 0; ii < the_appl.getNumCompilerFlags(); ++ii )
      dll.addCompilerFlag( the_appl.getCompilerFlag( ii ));

   for( unsigned ii = 0; ii < the_appl.getNumSourceFiles(); ++ii )
   {
      dll.addSourceFile( the_appl.getSourceFile( ii, false ));
      dll.setSourceFileDirty(ii, the_appl.isSourceFileDirty(ii));

      for( unsigned jj = 0;
           jj < the_appl.getNumCompilerFlagsOfSource( ii ); ++jj )
         dll.addCompilerFlagOfSource( ii,
                                      the_appl.getCompilerFlagOfSource( ii,
                                                                        jj ));
   }

   return dll;
}

#if !defined(PHASE_BUILD_PREP) && !defined(STAND_ALONE)

#include "SM_String.hxx"
#include "SMemArray.hxx"
extern template class DLLApplication<SMemArray, SM_RefString>;

#endif

extern template class DLLApplication<VMemArray, EV_RefString>;

namespace LTXC
{
    namespace AppLibBuilder
    {
        // Holds info about an applib needed to create a top level Makefile to build all libraries
        struct LibraryData
        {
            std::string name;
            std::string baseCmd;
            std::string workingDir;
            std::vector<std::string> dependencies;
        };

        // Uses ev_system to execute, throws on error
        void ExecuteWithEvSystem(std::string const &);

        // This will create a top level makefile to build the provided libraries
        // This requires the individual makefiles already exist
        // Throws a std::runtime_error for any errors seen.
        // You can pass in a function to actually execute the command in case you need to monitor for errors,
        // check stdout, etc. Default is to just use ev_system and throw on failure.
        void Build(std::vector<LTXC::AppLibBuilder::LibraryData> const & libs, bool force, std::function<void(std::string const &)> const & execute = &ExecuteWithEvSystem);

        std::vector<std::string> GetFailedLibraries(const std::string &output);

        class BuildExitRequested : public std::exception
        {
        public:
           virtual const char * what() const noexcept { return "Build exit requested."; }
        };

    }
}
