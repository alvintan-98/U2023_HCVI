////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2005
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      MethodToBeCompiled.cxx
// Created:     Aug 10, 2005
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              08/10/05  rst  Initial implementation by rajanee
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

#include <unistd.h>
#include <signal.h>

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <MakefileModification.hxx>
#include <stdlib.h>
#include "Source_Selection.hxx"
#include "EV_TesterName.hxx"
#include "StrForFormat.hxx"

using namespace std;

// CONSTANT DECLARATION ********************************************************

EV_RefString MethodToBeCompiled::compileOptionLine     ( "#!CC " );
EV_RefString MethodToBeCompiled::linkerOptionLine      ( "#!CL " );
EV_RefString MethodToBeCompiled::includeOptionLine     ( "#!CI " );
EV_RefString MethodToBeCompiled::specialMethodLine     ( "#!SpecialFlavor " );

EV_RefString MethodToBeCompiled::compileOptionExtension( ".compile" );
EV_RefString MethodToBeCompiled::includeOptionExtension( ".include" );
EV_RefString MethodToBeCompiled::objectOptionExtension ( ".objects" );
EV_RefString MethodToBeCompiled::libDependentExtension ( ".libFile" );
EV_RefString MethodToBeCompiled::libRunPathExtension   ( ".libRDir" );
EV_RefString MethodToBeCompiled::libLinkerExtension    ( ".libLink" );

const char* MethodToBeCompiled::_SO_EXT = ".so";
const char* MethodToBeCompiled::OBJ_EXT = ".o";
const char* MethodToBeCompiled::MID_EXT = ".mid";
const char* MethodToBeCompiled::HXX_EXT = ".hxx";
const char* MethodToBeCompiled::_PH_EXT = ".pm";
const char* MethodToBeCompiled::FMK_EXT = ".fmk";
const char* MethodToBeCompiled::TMK_EXT = ".tmk";

EV_RefString newLine4MKFile( " \\\n\t" );

// GLOBAL VARIABLE DECLARATION *************************************************

//------------------------------------------------------------------------------
// PURPOSE: To read from the input stream and put into a buffer
// RECEIVE: in - the input stream
const char* read_string( istream& in, bool the_file = false )
{
   static char file[1024] = "";
   static char temp[1024] = "";
   int peek = 0;
   int ii   = 0;
   memset( temp, 0, sizeof( temp ));
   memset( file, 0, sizeof( file ));

/* Suppress WS6.2 iostream Warning */
   while((( peek = in.get() ) != EOF ) && ( peek != '\n' ) && ( peek != '\015' ))
   {
      temp[ii] = peek;
      ii++;
   }

   temp[ii] = 0;

   if( the_file && temp[0] && ( temp[0] == '#' )) return temp;

   void StripSpaces( const char* old_name,  char* new_name );
   StripSpaces( temp, file );
   return file;
} // read_string */

// CLASS IMPLEMENTATION ********************************************************
NameNComment::NameNComment( const EV_RefString the_file,
                            const EV_RefString the_full,
                            bool               the_date_check,
                            const EV_RefString the_evso )
   : my_comment(),
     my_filename( the_file ),
     my_fullname( the_full ),
     my_missing( false ),
     my_out_of_date( false ),
     my_unified( false ),
     my_system( CompileUnderSystem::ALL_SYS )
{
   for( int ii = 0; ii < EVP_END_TESTER_TYPES; ii++ ) my_testerMissing[ii] = false;
   EV_RefString source = checkFileInfo( the_full, the_date_check );
   if( my_missing || !the_date_check || the_evso.isEmpty() ) return;

   const char* buffer[] = { "",
                            MethodToBeCompiled::MID_EXT,
                            MethodToBeCompiled::HXX_EXT,
                            NULL };
   for( int ii = 0; buffer[ii]; ii++ )
   {
      if( buffer[ii][0] ) source = change_extension( source, buffer[ii] );
      if(( access( source, F_OK ) == 0 ) &&
         ( Source_Selection::check_file_date( the_evso, source ) < 0 ))
         my_out_of_date = true;
   }

}

//------------------------------------------------------------------------------
// RETURNS: If the_replace, $TARGET_NAME will be replaced by ev_GetTargetName().
//          If the_replace is false, and if no $TARGET_NAME, return an empty string.
EV_RefString targetEnvReplace( const EV_RefString the_full, bool the_replace = true )
{
   EV_RefString file;
   if( the_replace ) file = the_full;
   // So this is not from either ObjectProcessor nor methodTool, must be from
   // MethodCompiler since the user does not required to have these variables set.
   const char* target_name[] = { "$TARGET_NAME", "$(TARGET_NAME)", NULL };
   int pos = 0;
   int prv = 0;

   const char* ev_GetTargetName ( const char* the_fullname = 0 );
   const char* tgt = ev_GetTargetName();
   if( strstr( tgt, "bl8:" )) tgt = tgt+4;

   for( int ii = 0; target_name[ii]; ii++ )
      if(( pos = the_full.locate( target_name[ii], prv )) >= 0 )
      {
         if( !the_replace ) return the_full;

         file.removeSection( pos, strlen( target_name[ii] ));
         file.insert( pos, tgt );
         prv = pos;
      }

   return file;
}

//------------------------------------------------------------------------------
EV_RefString replaceEnvTarget( const EV_RefString the_original,
                               const EV_RefString the_replaced )
{
   EV_RefString file( the_replaced );
   // So this is not from either ObjectProcessor nor methodTool, must be from
   // MethodCompiler since the user does not required to have these variables set.
   const char* target_name[] = { "$TARGET_NAME", "$(TARGET_NAME)", NULL };
   int pos = 0;
   int prv = 0;

   const char* ev_GetTargetName ( const char* the_fullname = 0 );
   const char* tgt = ev_GetTargetName();
   if( strstr( tgt, "bl8:" )) tgt = tgt+4;

   for( int ii = 0; target_name[ii]; ii++ )
      if(( pos = the_original.locate( target_name[ii], prv )) >= 0 )
      {
         file.removeSection( pos, strlen( tgt ));
         file.insert( pos, target_name[ii] );
      }

   return file;
}

//------------------------------------------------------------------------------
EV_RefString testerEnvReplace( const EV_RefString the_full,
                               const char*        the_tester,
                               bool               the_replace = true )
{
   EV_RefString file;
   if( the_replace ) file = the_full;

   const char* TESTER_NAME[] = { "$TESTER", "$(TESTER)", NULL };
   int pos = 0;
   int prv = 0;
   for( int ii = 0; TESTER_NAME[ii]; ii++ )
      if(( pos = the_full.locate( TESTER_NAME[ii], prv )) >= 0 )
      {
         if( !the_replace ) return the_full;
         file.removeSection( pos, strlen( TESTER_NAME[ii] ));
         file.insert( pos, the_tester );
         prv = pos;
      }
   return file;
}

//------------------------------------------------------------------------------
EV_RefString customerDirEnvReplace( const EV_RefString the_full,
                                    const char*        the_path,
                                    bool               the_replace = true )
{
   EV_RefString file;
   if( the_replace ) file = the_full;

   const char* CUSTDIR_NAME[] = { "$CUSTOMER_DIR", "$(CUSTOMER_DIR)", NULL };
   int pos = 0;
   for( int ii = 0; CUSTDIR_NAME[ii]; ii++ )
      if(( pos = file.locate( CUSTDIR_NAME[ii] )) >= 0 )
      {
         if( !the_replace ) return the_full;
         file.removeSection( pos, strlen( CUSTDIR_NAME[ii] ));
         file.insert( pos, the_path );
      }
   return file;
}

//------------------------------------------------------------------------------
EV_RefString NameNComment::fileNameCheck( const EV_RefString the_full,
                                          EVP_TesterType     the_tester )
{
   EV_RefString source( the_full );
   if( CompileUnderSystem::isUnifiedBuild( the_full ))
   {
      my_unified = true;
      for( CUSIterator ci; !my_testerMissing[the_tester] && ci.more(); ci.next() )
         if( access( ci.curr().archNameReplacement( the_full ), F_OK ) == -1 )
         {
            my_testerMissing[the_tester] = true;
            my_missing = true;
         }
      return the_full;
   }

   if( access( the_full, F_OK ) == 0 ) return the_full;

   // This section would remove any subdir to look at the parent directory.
   // This section is required to remove the path, not part of the file in .tmk
   // since the makefile use any string in .tmk to generate it.
   int objPos = source.locate( my_filename );
   source.truncate( objPos );
   bool found = false;
   for( unsigned ii = Source_Selection::get_subdirEVSOLevels();
        !found && ( ii > 0 );
        ii-- )
   {
      EV_RefString dir( Source_Selection::get_justSubdir( ii ));
      int pos = source.locate( dir );
      if( pos >= 0 ) source.removeSection( pos, dir.length() );
      if( access( targetEnvReplace( source+my_filename ), F_OK ) == 0 )
         return source+my_filename;
   }

   my_testerMissing[the_tester] = true;
   my_missing = true;
   return the_full;
}

//------------------------------------------------------------------------------
EV_RefString NameNComment::checkFileInfo( const EV_RefString the_full,
                                          bool               the_date_check )
{
   EV_RefString source( my_fullname );
   bool         tgtFound = false;
   if(( tgtFound = targetEnvReplace( source, false ).hasString() ))
      source = targetEnvReplace( source );

   if( testerEnvReplace( source, "DNT", false ).isEmpty() )
   {
      EV_RefString ss( fileNameCheck( source, EVP_NO_TESTER ));
      if( ss != source )
      {
         if( tgtFound ) ss = replaceEnvTarget( my_fullname, ss );
         my_fullname = ss;
      }

      if( !my_missing && the_date_check && my_unified )
         return CompileUnderSystem::CurrentSystem().archNameReplacement( source );

      return ss;
   }

   for( int ii = EVP_DNT; ii < EVP_NO_TESTER; ii++ )
      fileNameCheck( testerEnvReplace( source,
                                       EVP_TesterTypeName(( EVP_TesterType )ii,
                                                          true )),
                     ( EVP_TesterType )ii );

   // To check to see if all the tester dependent file are missing
   for( int ii = EVP_DNT; ii < EVP_NO_TESTER; ii++ )
      if( !my_testerMissing[ii] ) my_missing = false;

   my_fullname = the_full;
   source      = my_fullname;

   return source;
}

//------------------------------------------------------------------------------
bool NameNComment::addComment( const EV_RefString the_comment )
{
   my_comment = the_comment;
   return true;
}

//------------------------------------------------------------------------------
const char* NameNComment::filename( void ) const
{
   return my_filename.getSafeString();
}

//------------------------------------------------------------------------------
const char* NameNComment::fullname( void ) const
{
   return my_fullname.getSafeString();
}

//------------------------------------------------------------------------------
EV_RefString NameNComment::updateFile( const EV_RefString the_fr,
                                       const EV_RefString the_to ) const
{
   EV_RefString err;
   if( the_to.found( Source_Selection::CUSTOMER_TM ) ||
       the_to.found( Source_Selection::COMMON_TM )) return err;

   const char* buffer[] = { "",
                            MethodToBeCompiled::MID_EXT,
                            MethodToBeCompiled::HXX_EXT,
                            MethodToBeCompiled::_PH_EXT,
                            NULL };

   for( int jj = 0; buffer[jj]; jj++ )
   {
      EV_RefString file( fileString() );
      if( buffer[jj][0] ) file = change_extension( file, buffer[jj] );

      EV_RefString frFile( the_fr + SLASH + file );
      EV_RefString toFile( the_to + SLASH + file );

      for( CUSIterator ci; ci.more(); ci.next() )
      {
         EV_RefString fr( ci.curr().archNameReplacement( frFile ));
         EV_RefString to( ci.curr().archNameReplacement( toFile ));

         if(( access( fr, F_OK ) == 0 ) && ( access( to, F_OK ) == -1 ))
         {
            EV_RefString dir( to );
            dir.truncate( dir.locate( SLASH[0], 0, 1 ));
            if( dir.hasString() && ( access( dir, X_OK ) == -1 ))
            {
               EV_RefString cmd( "mkdir -m 0777 -p " + dir );

               system( cmd ); // run command

            }

            if( !copying_a_file( fr, to ))
               if( !err.found( frFile )) err += TAB + frFile + EOLINE;
         }
      }
   }

   return err;
}

//------------------------------------------------------------------------------
bool NameNComment::createTextfile( ostream& os ) const
{
   if( !my_comment.isEmpty() ) os << my_comment << endl;
   os << my_filename << endl;
   return true;
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
CompileLinkerOptions::CompileLinkerOptions( void )
   : my_compileOpts(),
     my_linkOpts(),
     my_includeOpts(),
     my_debug( false )
{}

//------------------------------------------------------------------------------
CompileLinkerOptions::CompileLinkerOptions( CompileLinkerOptions& the_option )
   : my_compileOpts(),
     my_linkOpts(),
     my_includeOpts(),
     my_debug( the_option.my_debug )
{
   moveInfo( the_option );
}

//------------------------------------------------------------------------------
bool CompileLinkerOptions::moveInfo( CompileLinkerOptions& the_option )
{
   Zap();
   for( int ii = 0; ii < the_option.compileOptions(); ii++ )
   {
      my_compileOpts.add_pointer_address( the_option.my_compileOpts[ii], true );
      the_option.my_compileOpts.nullout_pointer_address( ii );
   }

   for( int ii = 0; ii < the_option.linkOptions(); ii++ )
   {
      my_linkOpts.add_pointer_address( the_option.my_linkOpts[ii], true );
      the_option.my_linkOpts.nullout_pointer_address( ii );
   }

   for( int ii = 0; ii < the_option.includeOptions(); ii++ )
   {
      my_includeOpts.add_pointer_address( the_option.my_includeOpts[ii], true );
      the_option.my_includeOpts.nullout_pointer_address( ii );
   }

   my_debug = the_option.my_debug;
   return true;
}

//------------------------------------------------------------------------------
bool CompileLinkerOptions::addCompileOption( const char* the_option )
{
   if( the_option )
   {
      int pos = my_compileOpts.add_pointer_address( new EV_RefString( the_option ),
                                                    true );
      if(( pos >= 0 ) && my_compileOpts[pos]->found( "-g" )) my_debug = true;
   }
   return bool( the_option );
}

//------------------------------------------------------------------------------
bool CompileLinkerOptions::addLinkerOption( const char* the_option )
{
   if( the_option )
      my_linkOpts.add_pointer_address( new EV_RefString( the_option ), true );
   return bool( the_option );
}

//------------------------------------------------------------------------------
bool CompileLinkerOptions::addIncludeOption( const char* the_option )
{
   if( the_option )
      my_includeOpts.add_pointer_address( new EV_RefString( the_option ), true );
   return bool( the_option );
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
MethodToBeCompiled::MethodToBeCompiled( const char* the_tmk )
   : my_tmk(),
     my_evso(),
     my_path(),
     my_headCmt(),
     my_tailCmt(),
     my_cxxs(),
     my_libraries(),
     my_objs(),
     my_debug( false ),
     my_tmkFound( false ),
     my_options(),
     my_specialOpts(),
     my_specialFlags(),
     my_fmk(),
     my_fmkFound( false ),
     my_fmk_pos( -1 )
{
   if( the_tmk )
   {
      update_tmk( the_tmk, "." );
      updateEVSOSource( false );
   }
}

//------------------------------------------------------------------------------
MethodToBeCompiled::MethodToBeCompiled( const EV_RefString& the_tmk )
   : my_tmk(),
     my_evso(),
     my_path(),
     my_headCmt(),
     my_tailCmt(),
     my_cxxs(),
     my_libraries(),
     my_objs(),
     my_debug( false ),
     my_tmkFound( false ),
     my_options(),
     my_specialOpts(),
     my_specialFlags(),
     my_fmk(),
     my_fmkFound( false ),
     my_fmk_pos( -1 )
{
   if( the_tmk.hasString() )
   {
      update_tmk( the_tmk, "." );
      updateEVSOSource( false );
   }
}

//------------------------------------------------------------------------------
MethodToBeCompiled::MethodToBeCompiled( bool        the_interactive,
                                        const char* the_library )
   : my_tmk(),
     my_evso(),
     my_path(),
     my_headCmt(),
     my_tailCmt(),
     my_cxxs(),
     my_libraries(),
     my_objs(),
     my_debug( false ),
     my_tmkFound( false ),
     my_options(),
     my_specialOpts(),
     my_specialFlags(),
     my_fmk(),
     my_fmkFound( false ),
     my_fmk_pos( -1 )
{
   if( the_interactive ) updateEVSOSourceFromUser( the_library );
}

//------------------------------------------------------------------------------
MethodToBeCompiled::MethodToBeCompiled( const Source_Selection* the_ss )
   : my_tmk(),
     my_evso(),
     my_path(),
     my_headCmt(),
     my_tailCmt(),
     my_cxxs(),
     my_libraries(),
     my_objs(),
     my_debug( false ),
     my_tmkFound( false ),
     my_options(),
     my_specialOpts(),
     my_specialFlags(),
     my_fmk(),
     my_fmkFound( false ),
     my_fmk_pos( -1 )
{
   if( the_ss ) updateFrSS( the_ss );
}

//------------------------------------------------------------------------------
MethodToBeCompiled::~MethodToBeCompiled( void )
{}

//------------------------------------------------------------------------------
const char* MethodToBeCompiled::evso_file( void ) const
{
   return( my_evso.isEmpty()
           ? ""
           : my_evso.getSafeString() + my_evso.locate( '/', 0, 1 ) + 1 );
}

//------------------------------------------------------------------------------
EV_RefString MethodToBeCompiled::evso_subdir_full( int         the_lvl,
                                                   const char* the_tester,
                                                   const char* the_subdir,
                                                   bool        the_individual ) const
{
   if( the_lvl <= 0 ) return evso();
   if(( the_tester == NULL ) && ( the_subdir == NULL ))
      return( path() + Source_Selection::get_justSubdir( the_lvl, the_individual ) +
              SLASH + evso_file() );

   EV_RefString str( path() );
   if( the_lvl >= 1 )
   {
      if( the_tester )
         str += SLASH + the_tester;
      else
         str += Source_Selection::get_justSubdir( 1, the_individual );
      if( the_individual && ( the_lvl <= 1 ))
         return ( str + SLASH + evso_file() );
   }

   if( the_individual ) str = path();
   if( the_lvl >= 2 )
   {
      if( the_subdir )
         str += SLASH + the_subdir;
      else
         str += Source_Selection::get_justSubdir( 2, the_individual );
   }

   return( str + SLASH + evso_file() );
}

//------------------------------------------------------------------------------
const char* MethodToBeCompiled::tmk_file( void ) const
{
   return( my_tmk.isEmpty()
           ? ""
           : my_tmk.getSafeString() + my_tmk.locate( '/', 0, 1 ) + 1 );
}
//------------------------------------------------------------------------------
const char* MethodToBeCompiled::cxx_file( int the_index ) const
{
   return my_cxxs[the_index] ? my_cxxs[the_index]->filename() : "";
}

//------------------------------------------------------------------------------
const char* MethodToBeCompiled::cxx_full( int the_index ) const
{
   return my_cxxs[the_index] ? my_cxxs[the_index]->fullname() : "";
}

//------------------------------------------------------------------------------
EV_RefString MethodToBeCompiled::cxx_filename( int the_index ) const
{
   if( my_cxxs[the_index] ) return my_cxxs[the_index]->fileString();
   return EMPTY;
}

//------------------------------------------------------------------------------
EV_RefString MethodToBeCompiled::library_fullname( int the_index ) const
{
   if( my_libraries[the_index] ) return my_libraries[the_index]->fullString();
   return EMPTY;
}

//------------------------------------------------------------------------------
EV_RefString MethodToBeCompiled::library_filename( int the_index ) const
{
   if( my_libraries[the_index] ) return my_libraries[the_index]->fileString();
   return EMPTY;
}

//------------------------------------------------------------------------------
EV_RefString MethodToBeCompiled::obj_filename( int the_index ) const
{
   if( my_objs[the_index] ) return my_objs[the_index]->fileString();
   return EMPTY;
}

//------------------------------------------------------------------------------
const char* CompileLinkerOptions::compilerOption( int the_index ) const
{
   if( my_compileOpts[the_index] )
      return my_compileOpts[the_index]->getSafeString();
   return "";
}

//------------------------------------------------------------------------------
EV_RefString CompileLinkerOptions::compilerString( int                the_index,
                                                   CompileUnderSystem the_system ) const
{
   if( my_compileOpts[the_index] )
      return the_system.archNameReplacement( *my_compileOpts[the_index] );
   return EMPTY;
}

//------------------------------------------------------------------------------
const char* CompileLinkerOptions::linkerOption( int the_index ) const
{
   return my_linkOpts[the_index] ? my_linkOpts[the_index]->getSafeString() : "";
}

//------------------------------------------------------------------------------
EV_RefString CompileLinkerOptions::linkerString( int                the_index,
                                                 CompileUnderSystem the_system ) const
{
   if( my_linkOpts[the_index] )
      return the_system.archNameReplacement( *my_linkOpts[the_index] );
   return EMPTY;
}

//------------------------------------------------------------------------------
const char* CompileLinkerOptions::includeOption(int the_index ) const
{
   return my_includeOpts[the_index] ? my_includeOpts[the_index]->getSafeString() : "";
}

//------------------------------------------------------------------------------
EV_RefString CompileLinkerOptions::includeString( int                the_index,
                                                  CompileUnderSystem the_system ) const
{
   if( my_includeOpts[the_index] )
      return the_system.archNameReplacement( *my_includeOpts[the_index] );
   return EMPTY;
}

//------------------------------------------------------------------------------
const char* MethodToBeCompiled::specialOption( int the_index ) const
{
   return my_specialOpts[the_index] ? my_specialOpts[the_index]->getSafeString() : "";
}

//------------------------------------------------------------------------------
EV_RefString MethodToBeCompiled::specialString( int the_index ) const
{
   if( my_specialOpts[the_index] ) return *my_specialOpts[the_index];
   return EMPTY;
}

//------------------------------------------------------------------------------
EV_RefString MethodToBeCompiled::objectOptionName( void ) const
{
   return evso_filename() + objectOptionExtension;
}

//------------------------------------------------------------------------------
EV_RefString MethodToBeCompiled::libDependentName( void ) const
{
   return evso_filename() + libDependentExtension;
}

//------------------------------------------------------------------------------
EV_RefString MethodToBeCompiled::libRunPathName( void ) const
{
   return evso_filename() + libRunPathExtension;
}

//------------------------------------------------------------------------------
EV_RefString MethodToBeCompiled::libLinkerName( void ) const
{
   return evso_filename() + libLinkerExtension;
}

//------------------------------------------------------------------------------
void MethodToBeCompiled::update_path( const char* the_usingPath )
{
   my_path = the_usingPath;
   if( the_usingPath == NULL )
   {
      my_path = my_tmk;
      my_path.truncate( my_tmk.locate( '/', 0, 1 ));
   }
}

//------------------------------------------------------------------------------
bool MethodToBeCompiled::updateFrSSFrTMKFile( void )
{
   if( access( tmk_full(), R_OK )) return false;
   my_tmkFound = true;

   MethodToBeCompiled frTmk( tmk_full() );
   if( frTmk.my_headCmt.hasString() ) my_headCmt = frTmk.my_headCmt;
   if( frTmk.my_tailCmt.hasString() ) my_tailCmt = frTmk.my_tailCmt;

   for( int ff = 0; ff <= frTmk.sources(); ff++ )
   {
      int pos = cxxLookup( frTmk.my_cxxs[ff] );
      if( pos >= 0 )
         my_cxxs[pos]->addComment( frTmk.my_cxxs[ff]->cmtString() );
   }

   for( int ff = 0; ff <= frTmk.libraries(); ff++ )
   {
      int pos = libLookup( frTmk.my_libraries[ff] );
      if( pos >= 0 )
         my_libraries[ff]->addComment( frTmk.my_libraries[ff]->cmtString() );
   }

   for( int ff = 0; ff <= frTmk.objects(); ff++ )
   {
      int pos = objLookup( frTmk.my_objs[ff] );
      if( pos >= 0 )
         my_objs[ff]->addComment( frTmk.my_objs[ff]->cmtString() );
   }

   my_options.moveInfo( frTmk.my_options );

   if( frTmk.isFmkFound() )
   {
      my_fmk = frTmk.my_fmk;
      my_fmkFound = frTmk.my_fmkFound;
      fmkLookup();
   }
   return true;
}

//------------------------------------------------------------------------------
bool MethodToBeCompiled::updateFrSS( const Source_Selection* the_ss )
{
   int total = 0;
   if(( the_ss == NULL ) || (( total = the_ss->total_dynamic() ) <= 0 )) return false;
   EV_RefString evso( the_ss->evso_fullname() );
   for( unsigned ii = Source_Selection::get_subdirEVSOLevels(); ii > 0; ii-- )
   {
      EV_RefString dir( Source_Selection::get_justSubdir( ii ));
      int pos = evso.locate( dir );
      if( pos >= 0 ) evso.removeSection( pos, dir.length() );
   }
   update_evso( evso, true );

   for( int ii = 0; total && ( ii < the_ss->total_files()); ii++ )
      if( the_ss->is_dynamic( ii ))
         adding_cxx( the_ss->filename( ii ));

   if( the_ss->getFlavor().hasString() )
   {
      updateSpecialOption( the_ss->getFlavor() );
      specialOptLookup();
   }

   updateFrSSFrTMKFile();
   return true;
}

//------------------------------------------------------------------------------
bool MethodToBeCompiled::updateFrTMK( const char* the_tmk,
                                      bool        the_date_check,
                                      const char* the_usingPath )
{
   if(( the_tmk == NULL ) || ( access( the_tmk, R_OK ) == -1 )) return false;
   update_tmk( the_tmk, ".", the_usingPath );
   updateEVSOSource( the_date_check );
   if( the_usingPath ) update_tmk( tmk_file(), the_usingPath );

   return true;
}

//------------------------------------------------------------------------------
void MethodToBeCompiled::update_evso( const char* the_file,
                                      bool        the_update_tmk,
                                      const char* the_startup )
{
   if( the_update_tmk  ) update_tmk( the_file, the_startup );

   bool is_path = bool( strrchr( the_file, '/' ));
   my_evso = the_file;
   if( strcmp( the_file, "STATIC" ))
      my_evso = expandingPath( the_file, the_startup ? the_startup : path_name(),
                               is_path );
}

//------------------------------------------------------------------------------
void MethodToBeCompiled::update_tmk( const EV_RefString& the_file,
                                     const char*         the_startup,
                                     const char*         the_usingPath )
{
   bool is_path = the_file.found( '/', 0, true );//bool( strrchr( the_file, '/' ));
   my_tmk = expandingPath( the_file,
                           the_startup ? the_startup : path_name(),
                           is_path );

   if( !chk_enVision_tmk( tmk_full() ))
   {
      int  pos = my_tmk.locate( '.', 0, 1 );
      bool fmk = my_tmk.found( FMK_EXT, pos );
      my_tmk.replace( pos, fmk ? FMK_EXT : TMK_EXT );
   }

   my_fmk = my_tmk;
   if( !my_tmk.found( FMK_EXT )) my_fmk = change_extension( my_tmk, FMK_EXT );
   my_fmkFound = bool( access( my_fmk, R_OK ) == 0 );

   update_path( the_usingPath );
}

//------------------------------------------------------------------------------
int MethodToBeCompiled::adding_cxx( const char* the_file,
                                    const char* the_startup,
                                    bool        the_date_check )
{
   NameNComment* cxx = updateArchName( the_file, the_startup,
                                       the_date_check );
   return my_cxxs.add_pointer_address( cxx, true );
}

//------------------------------------------------------------------------------
NameNComment* MethodToBeCompiled::updateArchName( const char*   the_file,
                                                  const char*   the_startup,
                                                  bool          the_date_check ) const
{
   bool is_path = bool( strrchr( the_file, '/' ));
   EV_RefString file( the_file );

   bool archFound = CompileUnderSystem::isUnifiedBuild( the_file );
   if( archFound )
      file = CompileUnderSystem::CurrentSystem().archNameReplacement( the_file );

   if( targetEnvReplace( the_file, false ).hasString() )
   {
      file = targetEnvReplace( file );
      archFound = true;
   }

   if( testerEnvReplace( the_file, NULL ).hasString() )
   {
      file = testerEnvReplace( file, "DNT" );
      archFound = true;
   }

   EV_RefString full( expanding_path( file,
                                      the_startup ? the_startup : path_name(),
                                      is_path ));

   EV_RefString name( resolving_path( my_path, full ));

   if( archFound )
   {
      int pos = full.locate( file );
      full.replace( pos, the_file );

      pos = name.locate( file );
      name.replace( pos, the_file );
   }

   if( name.found( "./" )) name.removeHead( 2 );

   EV_RefString evso;
   if( the_date_check )
   {
      for( unsigned lvl = 0;
           evso.isEmpty() && ( lvl <= Source_Selection::get_subdirEVSOLevels());
           lvl++ )
      {
         EV_RefString tmp( evso_subdir_full( lvl ));
         if( access( tmp, F_OK ) == 0 ) evso = tmp;
      }
      for( unsigned lvl = 1;
           evso.isEmpty() && ( lvl <= Source_Selection::get_subdirEVSOLevels());
           lvl++ )
      {
         EV_RefString tmp( evso_subdir_full( lvl, NULL, NULL, true ));
         if( access( tmp, F_OK ) == 0 ) evso = tmp;
      }
   }

   return new NameNComment( name, full, the_date_check, evso );
}

//------------------------------------------------------------------------------
int MethodToBeCompiled::adding_library( const char* the_file,
                                        const char* the_startup,
                                        bool        the_date_check )
{
   NameNComment* lib = updateArchName( the_file, the_startup,
                                       the_date_check );
   return my_libraries.add_pointer_address( lib, true );
}

//------------------------------------------------------------------------------
int MethodToBeCompiled::adding_obj( const char* the_file,
                                    const char* the_startup,
                                    bool        the_date_check )
{
   NameNComment* obj = updateArchName( the_file, the_startup,
                                       the_date_check );
   return my_objs.add_pointer_address( obj, true );
}

//------------------------------------------------------------------------------
bool MethodToBeCompiled::missing_file( void ) const
{
   for( int ii = 0; ii < sources(); ii++ )
      if( my_cxxs[ii]->missing_file() ) return true;
   for( int ii = 0; ii < libraries(); ii++ )
      if( my_libraries[ii]->missing_file() ) return true;
   for( int ii = 0; ii < objects(); ii++ )
      if( my_objs[ii]->missing_file() ) return true;
   return false;
}

//------------------------------------------------------------------------------
bool MethodToBeCompiled::isCXXmissing( int the_index ) const
{
   return bool( my_cxxs[the_index] && my_cxxs[the_index]->missing_file() );
}

//------------------------------------------------------------------------------
bool MethodToBeCompiled::isLIBmissing( int the_index ) const
{
   return bool( my_libraries[the_index] && my_libraries[the_index]->missing_file() );
}

//------------------------------------------------------------------------------
bool MethodToBeCompiled::isOBJmissing( int the_index ) const
{
   return bool( my_objs[the_index] && my_objs[the_index]->missing_file() );
}

//------------------------------------------------------------------------------
bool MethodToBeCompiled::out_of_date( void ) const
{
   for( int ii = 0; ii < sources(); ii++ )
      if( my_cxxs[ii]->out_of_date() ) return true;
   for( int ii = 0; ii < libraries(); ii++ )
      if( my_libraries[ii]->out_of_date() ) return true;
   for( int ii = 0; ii < objects(); ii++ )
      if( my_objs[ii]->out_of_date() ) return true;
   return false;
}

//------------------------------------------------------------------------------
EV_RefString MethodToBeCompiled::listFileInformation( bool the_out_of_date ) const
{
   EV_RefString str;

   for( int ii = 0; ii < sources(); ii++ )
      if( my_cxxs[ii] )
      {
         if( the_out_of_date && my_cxxs[ii]->out_of_date() )
            str += "    newer    ";
         else if( my_cxxs[ii]->missing_file() )
            str += "    missing  ";
         else
            str += "             ";
         str += my_cxxs[ii]->fileString() + "\n";
      }

   for( int ii = 0; ii < libraries(); ii++ )
      if( my_libraries[ii] )
      {
         if( the_out_of_date && my_libraries[ii]->out_of_date() )
            str += "    newer    ";
         else if( my_libraries[ii]->missing_file() )
            str += "    missing  ";
         else
            str += "             ";
         str += my_libraries[ii]->fileString() + "\n";
      }

   for( int ii = 0; ii < objects(); ii++ )
      if( my_objs[ii] )
      {
         if( the_out_of_date && my_objs[ii]->out_of_date() )
            str += "    newer    ";
         else if( my_objs[ii]->missing_file() )
            str += "    missing  ";
         else
            str += "             ";
         str += my_objs[ii]->fileString() + "\n";
      }

   return str;
}

//------------------------------------------------------------------------------
bool MethodToBeCompiled::writeMakefileDependentRule( ostream& os ) const
{
   os << evso_file() << " =";
   for( int ii = 0; ii < sources(); ii++ )
      os << newLine4MKFile << cxx_file( ii );
   os << endl << endl;
   return true;
}

//------------------------------------------------------------------------------
EV_RefString CompileLinkerOptions::compilerRule( CompileUnderSystem the_system ) const
{
   EV_RefString opt;
   for( int jj = 0; jj < compileOptions(); jj++ )
      opt += newLine4MKFile + compilerString( jj, the_system );
   return opt;
}

//------------------------------------------------------------------------------
bool MethodToBeCompiled::writeDebugFlagsDependentRule( ostream&           os,
                                                       CompileUnderSystem the_system,
                                                       const EV_RefString the_optimizedFlags,
                                                       bool               the_global_debug ) const
{
   EV_RefString opt;
   if( compileOptGiven() )
      for( int jj = 0; jj < compileOptions(); jj++ )
         opt += newLine4MKFile + compilerString( jj, the_system );

   int pos = TargetNameKeeper::currentLocationCompiledTarget();
   if(( pos < 0 ) && ( TargetNameKeeper::instance() == NULL )) pos = 0;

   if( my_specialFlags[pos] )
   {
      for( int ii = 0; ii < specialOptions(); ii++ )
      {
         const CompileLinkerOptions* clo = my_specialFlags[pos]->get_pointer_address( ii );
         if( clo ) opt += clo->compilerRule( the_system );
      }

      if( my_fmk.hasString() )
      {
         const CompileLinkerOptions* clo = my_specialFlags[pos]->get_pointer_address( my_fmk_pos );
         if( clo ) opt += clo->compilerRule( the_system );
      }
   }

   if( !my_debug ) // No -g within my list of debug flags
   {
      if( the_global_debug )  // Dont want to many -g
         opt += " \\\n\t-g";
      else if( the_optimizedFlags.hasString() )
         opt += newLine4MKFile + the_optimizedFlags;
   }

   if( opt.isEmpty() ) return false;

   for( int ii = 0; ii < sources(); ii++ )
      os << cxx_file( ii ) << compileOptionExtension << " ="
         << opt << endl << endl;

   return true;
}

//------------------------------------------------------------------------------
EV_RefString CompileLinkerOptions::includeRule( CompileUnderSystem the_system ) const
{
   EV_RefString opt;
   for( int jj = 0; jj < includeOptions(); jj++ )
      opt += newLine4MKFile + includeString( jj, the_system );
   return opt;
}

//------------------------------------------------------------------------------
bool MethodToBeCompiled::writeIncludeFlagsDependentRule( ostream&           os,
                                                         CompileUnderSystem the_system ) const
{
   EV_RefString opt;
   if( includeOptGiven() )
      for( int jj = 0; jj < includeOptions(); jj++ )
         opt += newLine4MKFile + includeString( jj, the_system );

   int pos = TargetNameKeeper::currentLocationCompiledTarget();
   if(( pos < 0 ) && ( TargetNameKeeper::instance() == NULL )) pos = 0;

   if( my_specialFlags[pos] )  // So there is a special flags for this target
   {
      for( int ii = 0; ii < specialOptions(); ii++ )
      {
         const CompileLinkerOptions* clo = my_specialFlags[pos]->get_pointer_address( ii );
         if( clo ) opt += clo->includeRule( the_system );
      }

      if( my_fmk.hasString() )
      {
         const CompileLinkerOptions* clo = my_specialFlags[pos]->get_pointer_address( my_fmk_pos );
         if( clo ) opt += clo->includeRule( the_system );
      }
   }

   if( opt.isEmpty() ) return false;

   for( int ii = 0; ii < sources(); ii++ )
      os << cxx_file( ii ) << includeOptionExtension << " ="
         << opt << endl << endl;

   return true;
}

//------------------------------------------------------------------------------
bool MethodToBeCompiled::writeObjectDependentRule( ostream&           os,
                                                   CompileUnderSystem the_system
                                                   ) const
{
   if( !objGiven() ) return false;

   os << objectOptionName() << " =";
   for( int ii = 0; ii < objects(); ii++ )
      os << newLine4MKFile
         << ( CompileUnderSystem::isUnifiedBuild( obj_filename( ii ))
              ? the_system.archNameReplacement( obj_filename( ii ))
              : obj_filename( ii ));
   os << endl << endl;

   return true;
}

//------------------------------------------------------------------------------
bool MethodToBeCompiled::writeLibraryDependentRule( ostream&           os,
                                                    CompileUnderSystem the_system ) const
{
   EV_RefString libs = ( libraryDependentRule( os, the_system ) +
                         my_options.linkerRule( the_system ) +
                         specialLinkerDependentRule( the_system ));
   if( libs.isEmpty() ) return false;

   os << libLinkerName() << " =" << libs
      << endl << endl;

   return true;
}

//------------------------------------------------------------------------------
EV_RefString MethodToBeCompiled::libraryDependentRule( ostream&           os,
                                                       CompileUnderSystem the_system ) const
{
   if( !libGiven() ) return EMPTY;

   int          total = libraries();
   const char*    opt = ( the_system.isSystemSet( CompileUnderSystem::X86 )
                          ? "-Wl,"
                          : "" );

   EVRStrKeeper   path;
   EV_RefString   rule( 20 * total );
   EV_RefString   libs( 20 * total );

   for( int ii = 0; ii < total; ii++ )
   {
      EV_RefString file( library_filename( ii ));
      EV_RefString full( library_fullname( ii ));

      if( CompileUnderSystem::isUnifiedBuild( file ))
      {
         file = the_system.archNameReplacement( file );
         full = the_system.archNameReplacement( full );
      }

      rule += newLine4MKFile + file;

      if( file.found( _SO_EXT, 0, 1 ) && file.found( "lib", 0, 1 ))
      {
         file.removeTail( 3 );
         int pos = file.locate( SLASH[0], 0, 1 );
         if( pos >= 0 ) file.removeHead( pos + 1 );
         file.removeHead( file.locate( "lib" ) + 3 );
         libs += " \\\n\t-l" + file;
      }
      else
         libs += newLine4MKFile + file;

      full.removeTail( full.length() - full.locate( '/', 0, 1 ));
      bool found = false;
      for( int jj = 0; !found && ( jj <= path.get_last()); jj++ )
         if( path[jj] && path[jj]->operator==( full ))
            found = true;
      if( !found ) path.add_pointer_address( new EV_RefString( full ), true );
   }

   os << libDependentName() << " =" << rule << endl << endl
      << libRunPathName()   << " =";

   for( int ii = 0; ii <= path.get_last(); ii++ )
      if( path[ii] )
      {
         const char* dir = path[ii]->getSafeString();
         os << newLine4MKFile << opt << "-R" << dir
            << newLine4MKFile << "-L" << dir;
      }

   os << endl << endl;

   return libs;
}

//------------------------------------------------------------------------------
bool MethodToBeCompiled::specialLinkGiven( void ) const
{
   int pos = TargetNameKeeper::currentLocationCompiledTarget();
   if(( pos < 0 ) && ( TargetNameKeeper::instance() ==  NULL )) pos = 0;

   if( my_specialFlags[pos] == NULL ) return false;

   const CompileLinkerOptions* clo = my_specialFlags[pos]->get_pointer_address( my_fmk_pos );
   if( clo && clo->linkOptGiven() ) return true;

   for( int ii = 0; ii < specialOptions(); ii++ )
   {
      clo = my_specialFlags[pos]->get_pointer_address( ii );
      if( clo && clo->linkOptGiven() ) return true;
   }

   return false;
}

//------------------------------------------------------------------------------
EV_RefString CompileLinkerOptions::linkerRule( CompileUnderSystem the_system ) const
{
   EV_RefString libs;

   const char*  opt = ( the_system.isSystemSet( CompileUnderSystem::X86 )
                        ? "-Wl,-R"
                        : "-R" );

   for( int jj = 0; jj < linkOptions(); jj++ )
   {
      EV_RefString str( linkerString( jj, the_system ));
      int pos = 0;
      int prv = 0;

      if( !str.found( "-R" ))
         while(( pos = str.locate( "-L", prv )) >= 0 ) // Found myself a -L
         {
            int end = str.locate( SPACE, pos ); // lookup the end of -L
            EV_RefString dir( str, end - ( pos + 2 ), pos + 2 );
            str.insert( end, SPACE + opt + dir );
            pos = end + strlen( dir ) + 1;
            prv = pos+1;
         }
      else if( !str.found( opt )) // So I got the -R path, but not the right one
         while(( pos = str.locate( "-R", prv )) >= 0 ) // Found myself a -R
         {
            str.removeSection( pos, 2 );
            str.insert( pos, opt );
            prv = pos + strlen( opt ) + 1;
         }

      libs += newLine4MKFile + str;
   }
   return libs;
}

//------------------------------------------------------------------------------
EV_RefString MethodToBeCompiled::specialLinkerDependentRule( CompileUnderSystem the_system ) const
{
   int pos = TargetNameKeeper::currentLocationCompiledTarget();
   if(( pos < 0 ) && ( TargetNameKeeper::instance() ==  NULL )) pos = 0;

   if( my_specialFlags[pos] == NULL ) return EMPTY;

   EV_RefString libs;
   for( int ii = 0; ii < specialOptions(); ii++ )
   {
      const CompileLinkerOptions* clo = my_specialFlags[pos]->get_pointer_address( ii );
      if( clo ) libs += clo->linkerRule( the_system );
   }

   if( my_fmk.hasString() )
   {
      const CompileLinkerOptions* clo = my_specialFlags[pos]->get_pointer_address( my_fmk_pos );
      if( clo ) libs += clo->linkerRule( the_system );
   }

   return libs;
}

//------------------------------------------------------------------------------
const char* MethodToBeCompiled::headComment( void ) const
{
   return my_headCmt.getSafeString();
}

//------------------------------------------------------------------------------
const char* MethodToBeCompiled::tailComment( void ) const
{
   return my_tailCmt.getSafeString();
}

//------------------------------------------------------------------------------
const NameNComment* MethodToBeCompiled::sourceFile( int the_index ) const
{
   return my_cxxs[the_index];
}

//------------------------------------------------------------------------------
const NameNComment* MethodToBeCompiled::libraryFile( int the_index ) const
{
   return my_libraries[the_index];
}

//------------------------------------------------------------------------------
const NameNComment* MethodToBeCompiled::objectFile( int the_index ) const
{
   return my_objs[the_index];
}

//------------------------------------------------------------------------------
bool MethodToBeCompiled::createTextfile( void ) const
{
   bool success = true;
   ofstream out( tmk_full() );

   if( !my_headCmt.isEmpty() ) out << my_headCmt << endl;
   out << evso_file() << endl;

   for( int ii = 0; ii < sources(); ii++ )
      if( my_cxxs[ii] )
         success = my_cxxs[ii]->createTextfile( out ) && success;

   for( int ii = 0; ii < libraries(); ii++ )
      if( my_libraries[ii] )
         success = my_libraries[ii]->createTextfile( out ) && success;

   for( int ii = 0; ii < objects(); ii++ )
      if( my_objs[ii] )
         success = my_objs[ii]->createTextfile( out ) && success;

   success = my_options.createTextfile( out ) && success;
   success = createSpecialOptions( out ) && success;

   if( !my_tailCmt.isEmpty() ) out << my_tailCmt << endl;
   out.close();

   return success;
}

//------------------------------------------------------------------------------
bool CompileLinkerOptions::createTextfile( ostream& os ) const
{
   for( int ii = 0; ii < compileOptions(); ii++ )
      if( my_compileOpts[ii] )
         os << MethodToBeCompiled::compileOptionLine << compilerOption( ii ) << endl;

   for( int ii = 0; ii < includeOptions(); ii++ )
      if( my_includeOpts[ii] )
         os << MethodToBeCompiled::includeOptionLine << includeOption( ii ) << endl;

   for( int ii = 0; ii < linkOptions(); ii++ )
      if( my_linkOpts[ii] )
         os << MethodToBeCompiled::linkerOptionLine << linkerOption( ii ) << endl;
   return true;
}

//------------------------------------------------------------------------------
bool MethodToBeCompiled::Zap( void )
{
   my_tmk.destroy();
   my_evso.destroy();
   my_path.destroy();
   my_headCmt.destroy();
   my_tailCmt.destroy();

   my_cxxs.remove_all_pointers();
   my_objs.remove_all_pointers();
   my_libraries.remove_all_pointers();
   my_options.Zap();

   my_specialFlags.remove_all_pointers();
   my_fmk.destroy();

   my_debug    = false;
   my_tmkFound = false;
   my_fmkFound = false;
   my_fmk_pos  = -1;
   return true;
}

//------------------------------------------------------------------------------
bool CompileLinkerOptions::Zap( void )
{
   my_compileOpts.remove_all_pointers();
   my_includeOpts.remove_all_pointers();
   my_linkOpts.remove_all_pointers();
   my_debug = false;
   return true;
}

//------------------------------------------------------------------------------
EV_RefString MethodToBeCompiled::updateCXXfrom( const EV_RefString the_path ) const
{
   EV_RefString err;

   for( int ii = 0; ii < sources(); ii++ )
      if( isCXXmissing( ii ))
         err += sourceFile( ii )->updateFile( the_path, path() );
   return err;
}

//------------------------------------------------------------------------------
EV_RefString MethodToBeCompiled::updateLIBfrom( const EV_RefString the_path ) const
{
   EV_RefString err;
   for( int ii = 0; ii < libraries(); ii++ )
      if( isLIBmissing( ii ))
         err += libraryFile( ii )->updateFile( the_path, path() );
   return err;
}

//------------------------------------------------------------------------------
EV_RefString MethodToBeCompiled::updateOBJfrom( const EV_RefString the_path ) const
{
   EV_RefString err;
   for( int ii = 0; ii < objects(); ii++ )
      if( isOBJmissing( ii ))
         err += objectFile( ii )->updateFile( the_path, path() );
   return err;
}

//------------------------------------------------------------------------------
EV_RefString MethodToBeCompiled::updateMethodFrom( const EV_RefString the_path,
                                                   const EV_RefString the_cpath ) const
{
   EV_RefString file( evso_filename() );

   EV_RefString err;
   EV_RefString tmp;

   EV_RefString cache( resolving_path( the_path, the_cpath ));

   // For each CompileUnderSystem, and for each of the evos subdir, look for
   // evso.  If found, copy into the corresponding subdir/CompileUnderSystem
   for( CUSIterator ci; ci.more(); ci.next() )
      for( unsigned ii = 0; ii <= Source_Selection::get_subdirEVSOLevels(); ii++ )
      {
         EV_RefString sub( Source_Selection::get_justSubdir( ii, false, true ));
         EV_RefString fr( the_cpath + sub + SLASH + file );
         EV_RefString to( ci.curr().archNameReplacement( expanding_path( cache,
                                                                         path()
                                                                         ) +
                                                         sub + SLASH + file ));
         EV_RefString evso(  ci.curr().archNameReplacement( fr ));
         if(( access( evso, F_OK ) == 0 ) && ( access( to, F_OK ) == -1 ))
            if( !copying_a_file( evso, to ))
               if( !tmp.found( fr )) tmp += TAB + fr + EOLINE;
      }

   if( tmp.hasString() )
      err = ( "Unable to copy" + EOLINE + err + "into the directory, " +
              path() + EOLINE );

   tmp.copy( "" );
   file = the_path + SLASH + tmk_file();
   if(( access( file, F_OK ) == 0 ) && ( access( tmk(), F_OK ) == -1 ))
      if( !copying_a_file( file, tmk() )) tmp += TAB + file + EOLINE;


   if( missing_file() )
      tmp += ( updateCXXfrom( the_path ) +
               updateLIBfrom( the_path ) +
               updateOBJfrom( the_path ));

   if( tmp.hasString() )
   {
      if( err.hasString() ) err += EOLINE;
      err += "Unable to copy" + EOLINE + tmp + TAB + TAB + "into " + path();
   }

   return err;
}

//------------------------------------------------------------------------------
bool MethodToBeCompiled::updateMakefile( CompileUnderSystem the_system,
                                         bool               the_optimized_flags_removal,
                                         bool               the_txt_makefile,
                                         const char*        the_tester ) const
{
   if( the_txt_makefile ) createTextfile();

   MethodKeeper mkpr( MethodKeeper::NO_DELETE, "MethodToBeCompiled", 2 );
   mkpr.add_pointer_address(( MethodToBeCompiled* )this, true );
   MakefileModification mm( the_optimized_flags_removal,
                            &mkpr, the_system );
   return mm.updateMakefile( the_tester );
}

//------------------------------------------------------------------------------
bool MethodToBeCompiled::updateEVSOSource( bool the_date_check )
{
   if( interactive() ) return updateEVSOSourceFromUser();
   if( access( tmk_full(), R_OK ) == -1 ) return false;

   ifstream is( tmk_full() );
   my_tmkFound = true;

   const char* file = read_string( is, true );
   while( file && file[0] && ( file[0] == '#' ))
   {
      if( !updateCompileLine( file ) && !updateLinkerLine( file ) &&
          !updateIncludeLine( file ) && !updateSpecialLine( file ))
      {
         if( my_headCmt.hasString() ) my_headCmt += EOLINE;
         my_headCmt += file;
      }
      file = read_string( is, true );
   }

   if(( file == NULL ) || ( file[0] == 0 ))
   {
      is.close();
      return false;
   }
   update_evso( file );

   EV_RefString cmt;
   while(( file = read_string( is, true )) && file[0] )
      if( file[0] == '#' )
      {
         if( !updateCompileLine( file ) && !updateLinkerLine( file ) &&
             !updateIncludeLine( file ) && !updateSpecialLine( file ))
         {
            if( cmt.hasString() ) cmt += EOLINE;
            cmt += file;
         }
      }
      else if( chk_extension( file, "cxx" ))
      {
         int pos = adding_cxx( file, NULL, the_date_check );
         if( cmt.hasString() ) my_cxxs[pos]->addComment( cmt );
         cmt = NULL;
      }
      else if( chk_extension( file, _SO_EXT+1 ))
      {
         int pos = adding_library( file, NULL, the_date_check );
         if( cmt.hasString() ) my_libraries[pos]->addComment( cmt );
         cmt = NULL;
      }
      else if( chk_extension( file, OBJ_EXT+1 ))
      {
         int pos = adding_obj( file, NULL, the_date_check );
         if( cmt.hasString() ) my_objs[pos]->addComment( cmt );
         cmt = NULL;
      }

   is.close();
   if( cmt.hasString() ) my_tailCmt = cmt;
   specialOptLookup();
   fmkLookup();

   if( my_options.debugFlags() ) my_debug = true;

   return true;
}

//------------------------------------------------------------------------------
bool MethodToBeCompiled::checkLibraryExtension( const char* the_file )
{
   if( chk_enVision_dll( the_file )) return true;
   if( chk_extension( the_file, ".un.so" )) return true;
   return false;
}

//------------------------------------------------------------------------------
bool MethodToBeCompiled::updateEVSOSourceFromUser( const char* the_library )
{
   if( !interactive() ) return false;

   const char* file = the_library;
   if(( file == 0 ) || ( file[0] == 0 ))
   {
      cout << endl << "  Please enter the name of the method library file: ";
      file = read_string( cin );
   }

   while( file && file[0] && ( chk_enVision_dll( file ) == 0 ))
   {
      cout << "  This is not a method library file, please reenter: ";
      file = read_string( cin );
   }
   if(( file == 0 ) || ( file[0] == 0 )) return true;

   update_evso( file, true, "." );

   do
   {
      cout << "  Please enter the source file: ";
      file = read_string( cin );
      if( file && file[0] ) adding_cxx( file );
   } while( file && file[0] );

   return true;
}

//------------------------------------------------------------------------------
bool MethodToBeCompiled::updateCompileLine( const char* the_line )
{
   if( compileOptionLine.compareNChar( the_line, compileOptionLine.length() ))
      return false;

   char* str = ( char* )the_line + compileOptionLine.length();
   while( str && ( *str == ' ' )) str++;
   return my_options.addCompileOption( str );
}

//------------------------------------------------------------------------------
bool MethodToBeCompiled::updateLinkerLine( const char* the_line )
{
   if( linkerOptionLine.compareNChar( the_line, linkerOptionLine.length() ))
      return false;

   char* str = ( char* )the_line + linkerOptionLine.length();
   while( str && ( *str == ' ' )) str++;
   return my_options.addLinkerOption( str );
}

//------------------------------------------------------------------------------
bool MethodToBeCompiled::updateIncludeLine( const char* the_line )
{
   if( includeOptionLine.compareNChar( the_line, includeOptionLine.length() ))
      return false;

   char* str = ( char* )the_line + includeOptionLine.length();
   while( str && ( *str == ' ' )) str++;
   return my_options.addIncludeOption( str );
}

//------------------------------------------------------------------------------
bool MethodToBeCompiled::updateSpecialLine( const char* the_line )
{
   if( specialMethodLine.compareNChar( the_line, specialMethodLine.length() ))
      return false;

   return updateSpecialOption( the_line + specialMethodLine.length() );
}

//------------------------------------------------------------------------------
bool MethodToBeCompiled::updateSpecialOption( const EV_RefString the_str )
{
   unsigned loc = 0;
   while( the_str[loc] == ' ' ) loc++;
   if( loc >= the_str.length() ) return false;

   EV_RefString tmp( the_str, -1, loc );
   unsigned prv = 0;
   if( tmp.found( ' ' ))
   {
      unsigned pos = 0;
      while( prv < tmp.length() )
      {
         pos = tmp.locate( ' ', prv );
         my_specialOpts.add_pointer_address( new EV_RefString( tmp,
                                                               pos - prv,
                                                               prv ),
                                             true );
         prv = pos+1;
         while(( prv < tmp.length() ) && ( tmp[prv] == ' ' )) prv++;
      }
   }

   if( prv < tmp.length() )
      my_specialOpts.add_pointer_address( new EV_RefString( tmp,
                                                            -1,
                                                            prv ),
                                          true );
   return true;
}

//------------------------------------------------------------------------------
bool MethodToBeCompiled::specialOptLookup( void )
{
   if( !specialOptGiven() ) return true;

   TargetNameKeeper* tgt = TargetNameKeeper::instance();
   if( tgt == NULL )
   {
      EV_RefString file( expanding_path( "$CUSTOMER_DIR/bin/SpecialFlavorMethod" ));
      return specialOptLookup( file, 0 );
   }

   for( int ii = 0; ii <= tgt->get_last(); ii++ )
   {
      const EV_TesterName* tst = ( *tgt )[ii];
      EV_RefString path( tst->GetCustomerBin().c_str() );
      specialOptLookup( path + SLASH + "SpecialFlavorMethod", ii );
   }

   return true;
}

//------------------------------------------------------------------------------
bool MethodToBeCompiled::specialOptLookup( const EV_RefString the_file,
                                           int                the_pos )
{
   TargetNameKeeper* tnk = TargetNameKeeper::instance();
   const EV_TesterName* tgt = NULL;
   if( tnk && ( *tnk )[the_pos] ) tgt = ( *tnk )[the_pos];

   EV_RefString file( filenameLookupNReplace( the_file, tgt ));
   if( access( file, R_OK ) == -1 ) return false;

   EVRStrKeeper strKpr;
   const int MAX_BUFFER   = 2048;
   char buf[MAX_BUFFER+1] = "";
   ifstream in( file );
   while( in.getline( buf, MAX_BUFFER ))
      if( buf[0] != '#' )
         strKpr.add_pointer_address( new EV_RefString( buf ), true );
   in.close();

   for( int ii = 0; ii < specialOptions(); ii++ )
      for( int jj = 0; jj <= strKpr.get_last(); jj++ )
         if( strKpr[jj]->found( specialString( ii )))
            addSpecialFile( the_pos, ii, *( strKpr[jj] ), tgt );
   return true;
}

//------------------------------------------------------------------------------
EV_RefString MethodToBeCompiled::filenameLookupNReplace( const EV_RefString   the_file,
                                                         const EV_TesterName* the_tgt ) const
{
   EV_RefString path( expanding_path( "$CUSTOMER_DIR" ));
   if( the_tgt ) path = the_tgt->GetCustomerDir().c_str();
   EV_RefString file( customerDirEnvReplace( the_file, path ));
   EV_RefString full( file );

   if( CompileUnderSystem::isUnifiedBuild( file ))
   {
      CompileUnderSystem cus( CompileUnderSystem::CurrentSystem() );

      bool done = false;
      if( cus.isAllSystem() )
         for( CUSIterator ci; !done && ci.more(); ci.next() )
         {
            file = ci.curr().archNameReplacement( full );
            if( access( file, R_OK ) == 0 ) done = true;
         }
      else
         file = cus.archNameReplacement( full );
   }

   return file;
}

//------------------------------------------------------------------------------
bool MethodToBeCompiled::addSpecialFile( int                  the_pos,
                                         int                  the_special,
                                         const EV_RefString   the_file,
                                         const EV_TesterName* the_tgt )
{
   if( my_specialFlags[the_pos] == NULL )
      my_specialFlags.insert_pointer_address( the_pos,
                                              new OptKeeper,
                                              true );
   OptKeeper* kpr = my_specialFlags[the_pos];

   if(( *kpr )[the_special] ) return true;

   unsigned head = the_file.locate( SPACE );
   while(( head < the_file.length() ) && ( the_file[head] == ' ' )) head++;
   unsigned tail = the_file.locate( ' ', 0, 1 );
   while(( tail > head ) && ( the_file[tail] == ' ' )) tail--;

   EV_RefString file( filenameLookupNReplace( EV_RefString( the_file,
                                                            tail - head,
                                                            head ),
                                              the_tgt ));
   return addSpecialFlags( the_pos, the_special, file );
}

//------------------------------------------------------------------------------
bool MethodToBeCompiled::addSpecialFlags( int                the_tgt,
                                          int                the_special,
                                          const EV_RefString the_file )
{
   if( access( the_file, R_OK ) == -1 ) return false;

   if( my_specialFlags[the_tgt] == NULL )
      my_specialFlags.insert_pointer_address( the_tgt,
                                              new OptKeeper,
                                              true );
   const OptKeeper* kpr = my_specialFlags[the_tgt];
   if(( *kpr )[the_special] ) return true;

   MethodToBeCompiled frTmk( the_file.getString() );
   CompileLinkerOptions* clo = new CompileLinkerOptions( frTmk.my_options );
   my_specialFlags[the_tgt]->insert_pointer_address( the_special,
                                                     clo,
                                                     true );
   if( clo->debugFlags() ) my_debug = true;
   return true;
}

//------------------------------------------------------------------------------
bool MethodToBeCompiled::createSpecialOptions( ostream& os ) const
{
   if( !specialOptGiven() ) return true;

   int pos = TargetNameKeeper::currentLocationCompiledTarget();
   if(( pos < 0 ) && ( TargetNameKeeper::instance() ==  NULL )) pos = 0;

   if( my_specialFlags[pos] == NULL ) return true;

   for( int ii = 0; ii < specialOptions(); ii++ )
      if( my_specialFlags[pos]->get_pointer_address( ii ))
         os << specialMethodLine << specialOption( ii ) << endl;

   return true;
}

//------------------------------------------------------------------------------
bool MethodToBeCompiled::fmkLookup( void )
{
   if( !my_fmkFound ) return true; // So no fmk to be looked at
   if( my_fmk == my_tmk ) return true; // Has already open the file

   my_fmk_pos = my_specialOpts.get_last() + 1;
   TargetNameKeeper* tgt = TargetNameKeeper::instance();
   if( tgt == NULL )
      return addSpecialFlags( 0, my_fmk_pos, my_fmk );

   for( int ii = 0; ii <= tgt->get_last(); ii++ )
   {
//      const EV_TesterName* tst = ( *tgt )[ii];
      addSpecialFlags( ii, my_fmk_pos, my_fmk );
   }

   return true;
}

//------------------------------------------------------------------------------
int MethodToBeCompiled::cxxLookup( const NameNComment* the_nameNcmt )
{
   if( the_nameNcmt )
      for( int ii = 0; ii < sources(); ii++ )
         if( the_nameNcmt->fullString().operator==( my_cxxs[ii]->fullString() ))
            return ii;
   return -1;
}

//------------------------------------------------------------------------------
int MethodToBeCompiled::libLookup( const NameNComment* the_nameNcmt )
{
   if( the_nameNcmt )
      for( int ii = 0; ii < libraries(); ii++ )
         if( the_nameNcmt->fullString().operator==( my_libraries[ii]->fullString() ))
            return ii;
   return -1;
}

//------------------------------------------------------------------------------
int MethodToBeCompiled::objLookup( const NameNComment* the_nameNcmt )
{
   if( the_nameNcmt )
      for( int ii = 0; ii < libraries(); ii++ )
         if( the_nameNcmt->fullString().operator==( my_objs[ii]->fullString() ))
            return ii;
   return -1;
}

//==============================================================================
CompileMethodArray::CompileMethodArray( bool the_delete )
   : my_methods( the_delete ? MethodKeeper::DELETE_PTR : MethodKeeper::NO_DELETE )
{}

//------------------------------------------------------------------------------
CompileMethodArray::~CompileMethodArray( void )
{}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
ostream& operator<<( ostream& os, const NameNComment& the_method )
{
   os << "    " << the_method.fullname() << endl
      << "      CMTs: " << the_method.comment()  << endl
      << "      FILE: " << the_method.filename()
      << ( the_method.missing_file()
           ? the_method.missing()
           : "" )
      << endl;
   return os;
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
ostream& operator<<( ostream& os, const CompileLinkerOptions& the_option  )
{
   os << "      Compile: " << the_option.compileOptions() << endl
      << "      Linker : " << the_option.linkOptions() << endl
      << "      Include: " << the_option.includeOptions() << endl;

   for( int ii = 0; ii < the_option.compileOptions(); ii++ )
      os << "        CC[" << ii << "]: " << the_option.compilerOption( ii ) << endl;

   for( int ii = 0; ii < the_option.linkOptions(); ii++ )
      os << "        CL[" << ii << "]: " << the_option.linkerOption( ii ) << endl;

   for( int ii = 0; ii < the_option.includeOptions(); ii++ )
      os << "        CI[" << ii << "]: " << the_option.includeOption( ii ) << endl;

   return os;
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
ostream& operator<<( ostream& os, const MethodToBeCompiled& the_method )
{
   if( the_method.isMethodEmpty() ) return os;

   os << "PATH: " << the_method.path_name() << endl
      << "TMK : " << the_method.tmk_full() << endl
      << "CmtH: " << the_method.headComment() << endl
      << "EVSO: " << the_method.evso_full() << endl
      << "CmtT: " << the_method.tailComment() << endl;

   os << "CXXs: " << endl;
   int total = the_method.sources();
   for( int ii = 0; ii < total; ii++ ) os << *the_method.sourceFile( ii ) << endl;

   os << "LIBs: " << endl;
   total = the_method.libraries();
   for( int ii = 0; ii < total; ii++ ) os << *the_method.libraryFile( ii ) << endl;

   os << "OBJs: " << endl;
   total = the_method.objects();
   for( int ii = 0; ii < total; ii++ ) os << *the_method.objectFile( ii ) << endl;

   os << "FLVR: " << endl;
   total = the_method.specialOptions();
   for( int ii = 0; ii < total; ii++ ) os << "  " << the_method.specialString( ii ) << endl;

   os << "OPTs: " << endl
      << the_method.getOptions() << endl;
   return os;
}

//==============================================================================
