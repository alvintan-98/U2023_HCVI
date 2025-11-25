////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      DLLFileStatus.hxx
// Created:     Mar 26, 2008
//
// Description:
//
// History:
//    Date             Comments
//    ----------  ---  ---------------------------------------------------------
//    2008/03/26       Initial implementation by rajanee
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/src/primitives/EV_String.cxx
//
////////////////////////////////////////////////////////////////////////////////

#if !defined(DLLFILESTATUS_HXX)
#define DLLFILESTATUS_HXX

// IMPORT -- STANDARD LIBRARIES ************************************************
#include <vector>
#include <string>

// IMPORT -- LOCAL LIBRARIES ***************************************************
#include <EV_StrArray.hxx>

// CONSTANT DECLARATION ********************************************************

// CLASS DECLARATION ***********************************************************
class DLLFileStatus
{
   public:
      enum TypeEnum { OK        = 0x0000,
                      NO_EVSO   = 0x0001,
                      COMPILE   = 0x0002,
                      MISSING   = 0x0004,
                      EMPTY     = 0x0008,
                      NO_PATH   = 0x0010,
                      DIFFVER   = 0x0020,
                      NO_ACCESS = 0x0040,  // unable to access the path
                      NO_WRITE  = 0x0080,  // path is not writable
                      LOCKED    = 0x0100 };
      DLLFileStatus( unsigned int the_type = 0 ) : my_type( the_type ) {}
      DLLFileStatus( const DLLFileStatus& the_type )
         : my_type( the_type.my_type ) {}
      ~DLLFileStatus( void ) {}

      DLLFileStatus operator+( const DLLFileStatus& the_type ) const
      { return DLLFileStatus( my_type | the_type.my_type ); };

      DLLFileStatus operator-( const DLLFileStatus& the_type ) const
      { return DLLFileStatus( my_type & ( ~the_type.my_type )); };

      const DLLFileStatus& operator=( const DLLFileStatus& the_type )
      { my_type = the_type.my_type;
         return( *this ); };

      const DLLFileStatus& operator+=( const DLLFileStatus& the_type )
      { *this = *this + the_type;
         return( *this ); };

      const DLLFileStatus& operator-=( const DLLFileStatus& the_type )
      {  *this = *this - the_type;
         return( *this ); };

      bool ok( void ) const { return( my_type == OK ); }
      int is_set( const DLLFileStatus& the_type ) const
      { return(( my_type & the_type.my_type ) == the_type.my_type ); }

      EV_RefString print( void ) const;
      static DLLFileStatus checkNMakeDirectory( const char* the_path );

      static const char* BACKUP_EXTENSION;
      static const char* DEFAULT_NUM_BACKUP;
      static int nextBackupVersionNumber( const char* the_filename );
      static EV_RefString  backupFile( const char* the_filename,
                                       bool        the_copy    = true,
                                       bool        the_version = false );

   private:
      unsigned int my_type;
};

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
class DLLSearchNInstall
{
   public:
      // ALWAYS_SHOW -- show all the libraries from the path
      // FAIL_ONLY   -- show any libraries from the path that are failed only
      // ANY_FOUND   -- show if there are libraries found within the path
      // NO_DISPLAY  -- No adding into the display result
      enum DLLShowType { ALWAYS_SHOW, FAIL_ONLY, ANY_FOUND, NO_DISPLAY };

      static void deletemydisplay();

      static int lookup( const EV_RefString&  the_path,
                         const EV_RefString&  the_extensionToBeInstalled,
                         const EV_RefStrAry&  the_subdirs,
                         bool                 the_buildID,
                         DLLShowType          the_type,
                         EV_RefStrAry        *filenames = 0);

      static int install( const EV_RefString& the_filename,
                          bool                the_buildIDcheck = true,
                          DLLShowType         the_type         = NO_DISPLAY,
                          EV_RefStrAry        *filenames = 0);
      static int install(const std::vector<std::string> &files,
                         bool                            buildID,
                         EV_RefStrAry                   *filenames = 0);

      static void print( void );
      static void addOutput( const EV_RefString& the_string,
                             DLLShowType         the_type = ALWAYS_SHOW );

      static void search(const char *path, const char *extension, EV_RefStrAry &files);

   private:
      static int search( const EV_RefString& the_path,
                         const EV_RefString& the_extension,
                         bool                the_buildID,
                         EV_RefStrAry        *filenames);
      static void appendOutput( const EV_RefString& the_str,
                                DLLShowType         the_type );
};

// FUNCTION & PROCEUDRE DECLARATION ********************************************
EV_RefString expandingPath( const char* the_relative_path,
                            const char* the_startup         = 0,
                            bool        the_relative_a_file = false,
                            bool        the_startup_a_file  = false,
                            bool        the_expand_each     = false );
EV_RefString resolvingPath( const char* the_from_path,
                            const char* the_resolved_path,
                            bool        the_from_a_file     = false,
                            bool        the_resolved_a_file = false );
int copying_a_file( const char* the_from,
                    const char* the_to,
                    const char* the_option = "-p" );
time_t get_file_time( const char* the_filename );

// INLINE DEFINITIONS **********************************************************

#endif // DLLFILESTATUS_HXX
