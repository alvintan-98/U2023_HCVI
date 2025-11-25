////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2013
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/objects/immediate_mode/UTL_ImmediateMode.cpp
//
////////////////////////////////////////////////////////////////////////////////
#pragma once

#include <symtab.hxx>
#include <Chrptr1dArray.hxx>
#include <time.h>

class UTL_ImmediateMode : public BaseSymbol
{
   public:
      UTL_ImmediateMode();
      UTL_ImmediateMode(const char* name);

      // Immediate code file path
      void setImmediateFilePath( const char* path );
      const char*  getImmediateFilePath( void ) const;

      // Build path
      void setBuildPath( const char* path );
      const char*  getBuildPath( void ) const;

      // List of include paths, used by gcc (-I option)
      bool addIncludePath( const char* path, bool addDuplicate = false );
      bool removeIncludePath( unsigned index );
      bool insertIncludePath( unsigned index, const char* path );
      bool replaceIncludePath( unsigned index, const char* path );
      bool moveIncludePath( unsigned from, unsigned num, unsigned to );
      bool clearIncludePaths( void );
      unsigned     getNumIncludePaths( void ) const;
      const char*  getIncludePath( unsigned index ) const;

      // List of link paths, used by gcc (-L option)
      bool addLinkerPath( const char* path, bool addDuplicate = false );
      bool removeLinkerPath( unsigned index );
      bool insertLinkerPath( unsigned index, const char* path );
      bool replaceLinkerPath( unsigned index, const char* path );
      bool moveLinkerPath( unsigned from, unsigned num, unsigned to );
      bool clearLinkerPaths( void );
      unsigned     getNumLinkerPaths( void ) const;
      const char*  getLinkerPath( unsigned index ) const;

      // Compiler flags
      bool addCompilerFlag( const char* flag );
      bool removeCompilerFlag( unsigned index );
      bool insertCompilerFlag( unsigned index, const char* flag );
      bool replaceCompilerFlag( unsigned index, const char* flag );
      bool moveCompilerFlag( unsigned from, unsigned num, unsigned to );
      bool clearCompilerFlags( void );
      unsigned     getNumCompilerFlags( void ) const;
      const char*  getCompilerFlag( unsigned index ) const;

      // Linker flags
      bool addLinkerFlag( const char* flag );
      bool removeLinkerFlag( unsigned index );
      bool insertLinkerFlag( unsigned index, const char* flag );
      bool replaceLinkerFlag( unsigned index, const char* flag );
      bool moveLinkerFlag( unsigned from, unsigned num, unsigned to );
      bool clearLinkerFlags( void );
      unsigned     getNumLinkerFlags( void ) const;
      const char*  getLinkerFlag( unsigned index ) const;

      // Functions used t oresolve source code file absolut path
      const char *getLoadFromFile() const;
      const char *getLoadFromPath() const;

      // Set/Get temporary
      void setTemporary(bool temp = true, signed int pid = -1);
      bool isTemporary() const;

      bool RemoveImmediateFile();
      bool CreateImmediateFile(const std::string &content, bool forceWrite = false);

      std::string GetRealDisplayName() const;

   protected:
      ~UTL_ImmediateMode();
      virtual boolean ParseAndLoad__vtl();
      virtual void    SetAncChange__vtl(BaseStatusObj*    obj,
                                        const EVO_Status& status,
                                        EVO_StatusData*   data);
      virtual void    DebugDump__vtl(FILE*        file   = stderr,
                                     unsigned int indent = 0,
                                     const char*  select = NULL) const;

   private:
      ShmStringArray m_includePaths;
      ShmStringArray m_linkerPaths;
      ShmStringArray m_compilerFlags;
      ShmStringArray m_linkerFlags;
      sm_chrptr m_buildPath;
      sm_chrptr m_immediateFilePath;
      bool m_temporary;
};
