////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2005
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      MethodToBeCompiled.hxx
// Created:     Aug 10, 2005
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              08/10/05  rst  Initial implementation by rajanee
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/src/primitives/MethodToBeCompiled.cxx
//
////////////////////////////////////////////////////////////////////////////////

#if !defined(METHODTOBECOMPILED_HXX)
#define METHODTOBECOMPILED_HXX

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <EVP_TesterType.hxx>
#include <CompileUnderSystem.hxx>
#include "include/VMemString.hxx"
#include <ptrKprTypeDefs.hxx>
#include "include/EV_String.hxx"
#include <VMemArray.hxx>
#include <EV_AryBase.hxx>
#include "mtplib/ev_iostream.hxx"
#include <DLLApplication.hxx>

// CONSTANT DECLARATION ********************************************************

// CLASS DECLARATION ***********************************************************
class Source_Selection;
class EV_TesterName;
class HP_ObjectList;

class NameNComment
{
   public:
      // When checking a date, need to have .evso to check with
      NameNComment( const EV_RefString the_file, const EV_RefString the_full,
                    bool               the_date_check = false,
                    const EV_RefString the_evso       = "" );
      ~NameNComment( void ) {}

      bool addComment( const EV_RefString the_comment );

      const char* filename( void ) const;
      const char* fullname( void ) const;
      const char* comment( void )  const { return my_comment.getSafeString(); }
      const char* missing( void ) const { return my_missing ? " (missing)" : ""; }

      bool missing_file( void ) const { return my_missing; }
      bool out_of_date( void ) const { return my_out_of_date; }
      bool incomplete( void ) const { return my_missing || my_out_of_date; }
      const EV_RefString fileString( void ) const { return my_filename; }
      const EV_RefString fullString( void ) const { return my_fullname; }
      const EV_RefString cmtString( void ) const { return my_comment; }

      EV_RefString updateFile( const EV_RefString the_fr,
                               const EV_RefString the_to ) const;

      bool createTextfile( std::ostream& os ) const;

   private:
      EV_RefString checkFileInfo( const EV_RefString the_full,
                                  bool               the_date_check );
      EV_RefString fileNameCheck( const EV_RefString the_full,
                                  EVP_TesterType     the_tester );

      EV_RefString       my_comment;
      EV_RefString       my_filename;
      EV_RefString       my_fullname;
      bool               my_missing;
      bool               my_out_of_date;
      bool               my_unified;
      CompileUnderSystem my_system;
      bool               my_testerMissing[EVP_END_TESTER_TYPES];
};
#define NCmtKeeper PointerKeeper<NameNComment>

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
class CompileLinkerOptions
{
   public:
      CompileLinkerOptions( void );

      // This is not a copy constructor, but a transfer of information.
      CompileLinkerOptions( CompileLinkerOptions& the_option );
      bool moveInfo( CompileLinkerOptions& the_option );

      bool addCompileOption( const char* the_option );
      bool addLinkerOption( const char* the_option );
      bool addIncludeOption( const char* the_option );

      int  compileOptions( void ) const { return( my_compileOpts.get_last() + 1 ); }
      bool compileOptGiven( void ) const { return bool( my_compileOpts.get_last() >= 0 ); }
      const char*  compilerOption( int the_index ) const;
      EV_RefString compilerString( int                the_index,
                                   CompileUnderSystem the_system = CompileUnderSystem::NONE ) const;
      EV_RefString compilerRule( CompileUnderSystem the_system = CompileUnderSystem::NONE ) const;

      int  linkOptions( void ) const { return( my_linkOpts.get_last() + 1 ); }
      bool linkOptGiven( void ) const { return bool( my_linkOpts.get_last() >= 0 ); }
      const char*  linkerOption( int the_index ) const;
      EV_RefString linkerString( int                the_index,
                                 CompileUnderSystem the_system = CompileUnderSystem::NONE ) const;
      EV_RefString linkerRule( CompileUnderSystem the_system = CompileUnderSystem::NONE ) const;

      int  includeOptions( void ) const { return( my_includeOpts.get_last() + 1 ); }
      bool includeOptGiven( void ) const { return bool( my_includeOpts.get_last() >= 0 ); }
      const char*  includeOption( int the_index ) const;
      EV_RefString includeString( int                the_index,
                                  CompileUnderSystem the_system = CompileUnderSystem::NONE ) const;
      EV_RefString includeRule( CompileUnderSystem the_system = CompileUnderSystem::NONE ) const;

      bool debugFlags( void ) const { return my_debug; }
      bool createTextfile( std::ostream& os ) const;
      bool Zap( void );

   private:
      EVRStrKeeper    my_compileOpts; // from #!CC compiler options
      EVRStrKeeper    my_linkOpts;    // from #!CL linker options
      EVRStrKeeper    my_includeOpts; // from #!CI include options
      bool            my_debug;
};
#define OptKeeper PointerKeeper<CompileLinkerOptions>

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
class MethodToBeCompiled
{
   public:
      static const char* _SO_EXT;
      static const char* OBJ_EXT;
      static const char* MID_EXT;
      static const char* HXX_EXT;
      static const char* _PH_EXT;
      static const char* FMK_EXT;
      static const char* TMK_EXT;

      MethodToBeCompiled( const char* the_tmk = NULL );
      MethodToBeCompiled( const Source_Selection* the_ss );
      MethodToBeCompiled( const EV_RefString& the_tmk );
      explicit MethodToBeCompiled( bool the_interactive, const char* the_library );
      ~MethodToBeCompiled( void );

      bool isMethodEmpty( void ) const { return my_tmk.isEmpty(); }

      const char* path_name( void ) const { return my_path.getSafeString(); }
      EV_RefString path( void ) const { return my_path; }

      const char* evso_file( void ) const;
      const char* evso_full( void ) const { return my_evso.getSafeString(); }
      EV_RefString evso( void ) const { return my_evso; }
      EV_RefString evso_filename( void ) const { return evso_file(); }
      EV_RefString evso_subdir_full( int         the_lvl,
                                     const char* the_tester = NULL,
                                     const char* the_subidr = NULL,
                                     bool the_individual    = false ) const;

      const char* tmk_file( void ) const;
      const char* tmk_full( void ) const { return my_tmk.getSafeString(); }
      EV_RefString tmk( void ) const  { return my_tmk; }

      const char* fmk_file( void ) const;
      const char* fmk_full( void ) const { return my_fmk.getSafeString(); }
      EV_RefString fmk( void ) const { return my_fmk; }

      int sources( void ) const { return( my_cxxs.get_last() + 1 ); }
      const char* cxx_file( int the_index ) const;
      const char* cxx_full( int the_index ) const;
      EV_RefString cxx_filename( int the_index ) const;

      int  libraries( void ) const { return( my_libraries.get_last() + 1 ); }
      bool libGiven( void ) const { return bool( my_libraries.get_last() >= 0 ); }

      EV_RefString library_filename( int the_index ) const;
      EV_RefString library_fullname( int the_index ) const;

      int  objects( void ) const { return( my_objs.get_last() + 1 ); }
      bool objGiven( void ) const { return bool( my_objs.get_last() >= 0 ); }

      EV_RefString obj_filename( int the_index ) const;
      static EV_RefString compileOptionLine;
      int  compileOptions( void ) const { return my_options.compileOptions(); }
      bool compileOptGiven( void ) const { return my_options.compileOptGiven(); }
      const char*  compilerOption( int the_index ) const { return my_options.compilerOption( the_index ); }
      EV_RefString compilerString( int                the_index,
                                   CompileUnderSystem the_system = CompileUnderSystem::NONE ) const
         { return my_options.compilerString( the_index, the_system ); };

      static EV_RefString linkerOptionLine;
      int  linkOptions( void ) const { return my_options.linkOptions(); }
      bool linkOptGiven( void ) const { return my_options.linkOptGiven(); }
      const char*  linkerOption( int the_index ) const { return my_options.linkerOption( the_index ); }
      EV_RefString linkerString( int                the_index,
                                 CompileUnderSystem the_system = CompileUnderSystem::NONE ) const
         { return my_options.linkerString( the_index, the_system ); }

      static EV_RefString includeOptionLine;
      int  includeOptions( void ) const { return my_options.includeOptions(); }
      bool includeOptGiven( void ) const { return my_options.includeOptGiven(); }
      const char*  includeOption( int the_index ) const { return my_options.includeOption( the_index ); }
      EV_RefString includeString( int                the_index,
                                  CompileUnderSystem the_system = CompileUnderSystem::NONE ) const
         { return my_options.includeString( the_index, the_system ); }

      static EV_RefString specialMethodLine;
      int  specialOptions( void ) const { return( my_specialOpts.get_last() + 1 ); }
      bool specialOptGiven( void ) const { return bool( my_specialOpts.get_last() >= 0 ); }
      bool specialLinkGiven( void ) const;
      const char*  specialOption( int the_index ) const;
      EV_RefString specialString( int the_index ) const;

      const CompileLinkerOptions& getOptions( void ) const { return my_options; }

      // This is a compile section for each .o
      static EV_RefString compileOptionExtension;
      // This is a include section for each .o
      static EV_RefString includeOptionExtension;
      // This is a object section for .evso
      static EV_RefString objectOptionExtension;
      EV_RefString objectOptionName( void ) const;

      // This is a library dependent section for .evso
      static EV_RefString libDependentExtension;
      EV_RefString libDependentName( void ) const;

      // This is a library run path and directory for .evso
      static EV_RefString libRunPathExtension;
      EV_RefString libRunPathName( void ) const;

      // This is a library link for .evso
      static EV_RefString libLinkerExtension;
      EV_RefString libLinkerName( void ) const;

      bool updateFrSS( const Source_Selection* the_ss );

      // Read the_tmk from "." or from the fullpath of the_tmk, but when stores
      // info, use the_usingPath.  This is for save_as from EVO_ExternalRef.
      bool updateFrTMK( const char* the_tmk,
                        bool        the_date_check = false,
                        const char* the_usingPath  = NULL );

      void update_evso( const char* the_file,
                        bool        the_tmk_update  = false,
                        const char* the_startup     = NULL );
      int adding_cxx( const char* the_file,
                      const char* the_startup    = NULL,
                      bool        the_date_check = false );
      int adding_library( const char* the_file,
                          const char* the_startup    = NULL,
                          bool        the_date_check = false );
      int adding_obj( const char* the_file,
                      const char* the_startup    = NULL,
                      bool        the_date_check = false );

      bool missing_file( void ) const;
      bool isCXXmissing( int the_index ) const;
      bool isLIBmissing( int the_index ) const;
      bool isOBJmissing( int the_index ) const;
      bool out_of_date( void ) const;
      EV_RefString listFileInformation( bool the_out_of_date ) const;
      bool writeMakefileDependentRule( std::ostream& os ) const;
      bool writeDebugFlagsDependentRule( std::ostream&           os,
                                         CompileUnderSystem the_system,
                                         const EV_RefString the_optimizedFlags,
                                         bool               the_global_debug ) const;
      bool writeIncludeFlagsDependentRule( std::ostream&           os,
                                           CompileUnderSystem the_system )
                                           const;
      bool writeObjectDependentRule( std::ostream&           os,
                                     CompileUnderSystem the_system ) const;
      bool writeLibraryDependentRule( std::ostream&           os,
                                      CompileUnderSystem the_system ) const;

      const char* headComment( void ) const;
      const char* tailComment( void ) const;

      const NameNComment* sourceFile( int the_index ) const;
      const NameNComment* libraryFile( int the_index ) const;
      const NameNComment* objectFile( int the_index ) const;

      bool debugFlags( void ) const { return my_debug; }
      bool isTmkFound( void ) const { return my_tmkFound; }
      bool isFmkFound( void ) const { return my_fmkFound; }
      bool createTextfile( void ) const;
      bool Zap( void );

      EV_RefString updateMethodFrom( const EV_RefString the_path,
                                     const EV_RefString the_cpath ) const;
      EV_RefString updateMethodInto( const EV_RefString the_path,
                                     const EV_RefString the_cpath ) const;
      bool updateMakefile( CompileUnderSystem the_system                  = CompileUnderSystem::NONE,
                           bool               the_optimized_flags_removal = false,
                           bool               the_txt_makefile            = true,
                           const char*        the_tester                  = NULL ) const;

      // Check for any application library extension -- .evso, .unso
      static bool checkLibraryExtension( const char* the_file );

   private:
      void update_tmk( const EV_RefString& the_file,
                       const char* the_startup   = NULL,
                       const char* the_usingPath = NULL );
      void update_path( const char* the_usingPath = NULL );
      bool interactive( void ) const { return my_tmk.isEmpty(); }
      bool updateEVSOSource( bool the_date_check = false );
      bool updateEVSOSourceFromUser( const char* the_library = NULL );

      bool updateCompileLine( const char* the_line );
      bool updateLinkerLine( const char* the_line );
      bool updateIncludeLine( const char* the_line );
      bool updateSpecialLine( const char* the_line );
      bool updateSpecialOption( const EV_RefString the_str );

      bool specialOptLookup( void );
      bool specialOptLookup( const EV_RefString the_file,
                             int                the_pos );
      bool addSpecialFile( int                  the_pos,
                           int                  the_special,
                           const EV_RefString   the_file,
                           const EV_TesterName* the_tgt );
      EV_RefString filenameLookupNReplace( const EV_RefString   the_file,
                                           const EV_TesterName* the_tgt ) const;
      bool createSpecialOptions( std::ostream& os ) const;

      bool fmkLookup( void );
      bool addSpecialFlags( int                the_tgt,
                            int                the_special,
                            const EV_RefString the_file );

      int cxxLookup( const NameNComment* the_nameNcmt );
      int libLookup( const NameNComment* the_nameNcmt );
      int objLookup( const NameNComment* the_nameNcmt );
      bool updateFrSSFrTMKFile( void );

      EV_RefString updateCXXfrom( const EV_RefString the_path ) const;
      EV_RefString updateLIBfrom( const EV_RefString the_path ) const;
      EV_RefString updateOBJfrom( const EV_RefString the_path ) const;

      NameNComment* updateArchName( const char* the_file,
                                    const char* the_startup,
                                    bool        the_date_check ) const;
      EV_RefString libraryDependentRule( std::ostream&           os,
                                         CompileUnderSystem the_system ) const;
      EV_RefString specialLinkerDependentRule( CompileUnderSystem the_system ) const;

      EV_RefString    my_tmk;
      EV_RefString    my_evso;  // .evso or STATIC as found in .tmk
      EV_RefString    my_path;
      EV_RefString    my_headCmt;
      EV_RefString    my_tailCmt;
      NCmtKeeper      my_cxxs;        // Source file
      NCmtKeeper      my_libraries;   // library files
      NCmtKeeper      my_objs;        // object file
      bool            my_debug;
      bool            my_tmkFound;
      CompileLinkerOptions     my_options;
      EVRStrKeeper             my_specialOpts; // from #!SpecialFlavor options

      // 2-D of speical option, the 2nd dimension is the index corresponding
      // to the my_specialOpts, the 1nd dimension is the index correspoinding to
      // the TargetNameKeeper
      PointerKeeper<OptKeeper> my_specialFlags;

      EV_RefString    my_fmk; // .fmk if there is one
      bool            my_fmkFound;
      int             my_fmk_pos; // position in the my_specialFlags
};

#define MethodKeeper PointerKeeper<MethodToBeCompiled>

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
class CompileMethodArray
{
   public:
      CompileMethodArray( bool the_delete = true );
      ~CompileMethodArray( void );

      int total( void ) const { return( my_methods.get_last() + 1 ); }
      const MethodToBeCompiled* get_method( int the_index ) const
      { return my_methods[the_index]; }

      const MethodKeeper& methods( void ) const { return my_methods; }

   private:
      MethodKeeper my_methods;
};

// FUNCTION & PROCEUDRE DECLARATION ********************************************
std::ostream& operator<<( std::ostream& os, const NameNComment&         the_method );
std::ostream& operator<<( std::ostream& os, const CompileLinkerOptions& the_option );
std::ostream& operator<<( std::ostream& os, const MethodToBeCompiled&   the_method );

// INLINE DEFINITIONS **********************************************************

//------------------------------------------------------------------------------

#endif // METHODTOBECOMPILED_HXX
