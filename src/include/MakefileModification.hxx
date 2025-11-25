////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2005
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      MakefileModification.hxx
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
// Source: /vobs/src/tools/MethodCompiler/MakefileModification.cxx
//
////////////////////////////////////////////////////////////////////////////////

#if !defined(MAKEFILEMODIFICATION_HXX)
#define MAKEFILEMODIFICATION_HXX

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <MethodToBeCompiled.hxx>

// CONSTANT DECLARATION ********************************************************
typedef DLLApplication<VMemArray,EV_RefString>  EV_DLLAppl;
typedef PointerKeeper< EV_DLLAppl >             ApplKeeper;

// CLASS DECLARATION ***********************************************************
class MakefileModification
{
   public:
      MakefileModification( void );
      MakefileModification( const CompileUnderSystem& the_system,
                            const char*               the_customer_dir );
      MakefileModification( bool                      the_optimized_flags_removal,
                            const MethodKeeper*       the_methods,
                            const CompileUnderSystem& the_system,
                            const char*               the_customer_dir = NULL,
                            const ApplKeeper*         the_applications = NULL );

      ~MakefileModification( void );

      bool updateMakefile( const char*         the_tester  = NULL,
                           const char*         the_ltxhome = NULL,
                           bool                the_compileAll = false,
						   bool                saveTmpFile    = false);

      static CompileUnderSystem whichSystem( const char* the_customer_dir = NULL,
                                             bool        the_dont_lookup  = false );
      static EV_RefString makefile_name( const char* the_customer_dir = NULL );
      static EV_RefString evso_subdir( const char* the_customer_dir = NULL,
                                       bool        the_dont_lookup  = false );

   private:
      bool getMakefileName( const EV_RefString& the_path,
                            EV_RefString&       the_frMFile,
                            EV_RefString&       the_toMFile ) const;

      bool moveRremoveMakefile( const char* the_path ) const;
      bool optimizedFlagsRemoval( void ) const
         { return my_optimized_flags_removal; }

      EV_RefString readNwriteHdrSection( std::istream&            is, std::ostream& os,
                                         const EV_RefString& the_path,
                                         const char*         the_tester = NULL,
                                         const char*         the_cflags = NULL ) const;
      bool readNwriteEndSection( std::istream& is, std::ostream& os ) const;
      bool writeEVSOsection( std::ostream& os, const EV_RefString the_optimizedFlags ) const;
      EV_RefString evsoCompileRule( bool the_library, bool the_object ) const;

      const MethodToBeCompiled* get_method( int the_index ) const;
      int totalMethods( void ) const
      {
         return( my_methods ? my_methods->get_last() : 0 );
      }

      const DLLApplication<VMemArray,EV_RefString>* get_appl( int the_index ) const;
      int totalApplications( void ) const
      {
         return( my_applications ? my_applications->get_last() + 1 : 0 );
      }

      static bool readMKFile4EVSOSubdir( const EV_RefString& the_mkfile );
      static EV_RefString nameOfMKFile(  const char* the_customer_dir = NULL,
                                         bool        the_dont_lookup  = false );

      // all methods are from the same path, so makefile will be created once
      const ApplKeeper*     my_applications;
      const MethodKeeper*   my_methods;
      bool                  my_optimized_flags_removal;
      CompileUnderSystem    my_system;
      const char*           my_customer_dir;
      bool                  my_unified_build;

      static EV_RefString TM_PATH;
      static EV_RefString MAKEFILE;
      static EV_RefString MakefileLookup;
      static EV_RefString EVSOSubdirName;
      static EV_RefString CompilerName;
      static bool         CreateEVSOSubdir;
};

// INLINE DEFINITIONS **********************************************************

//------------------------------------------------------------------------------

#endif // MAKEFILEMODIFICATION_HXX
