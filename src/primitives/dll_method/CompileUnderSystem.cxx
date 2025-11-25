////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2005
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      CompileUnderSystem.cxx
// Created:     Aug 17, 2005
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              08/17/05  rst  Initial implementation by rajanee
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <CompileUnderSystem.hxx>

// CONSTANT DECLARATION ********************************************************

EV_RefString CompileUnderSystem::my_archName( "$ARCH_NAME" );
EV_RefString CompileUnderSystem::my_x86Legacy( "i686_linux" );

#if defined(SYSV)
CompileUnderSystem CompileUnderSystem::my_curSys( CompileUnderSystem::SPARC );
#elif defined(LINUX)
CompileUnderSystem CompileUnderSystem::my_curSys( CompileUnderSystem::X86 );
#else
CompileUnderSystem CompileUnderSystem::my_curSys( CompileUnderSystem::NONE );
#endif

// GLOBAL VARIABLE DECLARATION *************************************************

// CLASS IMPLEMENTATION ********************************************************
//------------------------------------------------------------------------------
bool CompileUnderSystem::isUnifiedBuild( const char* the_path )
{
   if( the_path && the_path[0] )
      return bool( strstr( the_path, my_archName ));
   return false;
}

//------------------------------------------------------------------------------
bool CompileUnderSystem::isUnifiedBuild( const EV_RefString& the_path )
{
   return the_path.found( my_archName );
}

//------------------------------------------------------------------------------
EV_RefString CompileUnderSystem::archName( void ) const
{
   if( !isSystemSpecific() ) return "";
   if( isSystemSet( USER_DEFINED ) && my_subdir.hasString() ) return my_subdir;

   return SystemSubdir( SystemEnum( my_status ) );
}

//------------------------------------------------------------------------------
EV_RefString CompileUnderSystem::archNameReplacement( const char* the_path ) const
{
   EV_RefString path( the_path );
   if( !isSystemSpecific() ) return path;
   EV_RefString arch( archName());

   int loc = 0;
   int prv = 0;
   if(( 0 < my_status ) && ( my_status < ALL_SYS ))
      while(( loc = path.locate( my_archName, prv )) >= 0 )
      {
         path.removeSection( loc, my_archName.length() );
         path.insert( loc, arch );
         prv = loc+1;
      }

   return path;
}


//------------------------------------------------------------------------------
const EV_RefString CompileUnderSystem::SystemName( SystemEnum the_enum )
{
   static EV_RefString X86Str( "X86" );
   static EV_RefString SPCStr( "SPARC" );

   switch( the_enum )
   {
      case X86:     return X86Str;
      case SPARC:   return SPCStr;
      case ALL_SYS: return X86Str + " " + SPCStr;
      default:      break;
   };
   return "";
}

//------------------------------------------------------------------------------
CompileUnderSystem CompileUnderSystem::SystemSubdirLookup( const char* the_name )
{
   unsigned ss = 0x2;
   if( the_name && the_name[0] )
      for( unsigned aa = ALL_SYS; aa; aa >>= 1, ss <<= 1 )
         if( SystemSubdir( SystemEnum( ss )).locate( the_name ) == 0 )
            return CompileUnderSystem( ss );

   static CompileUnderSystem noSystem;
   return noSystem;
}

//------------------------------------------------------------------------------
const EV_RefString CompileUnderSystem::SystemSubdir( SystemEnum the_enum )
{
   extern char* evx_arch_name();
   static EV_RefString X86Str( evx_arch_name() );
   static EV_RefString SPCStr( "sun4_solaris" );

   switch( the_enum )
   {
      case SPARC:   return SPCStr;
#if defined(SYSV)
      case X86:     return my_x86Legacy;
#else
      case X86:     return X86Str ;
#endif
      default: break;
   };
   return X86Str;
}

//------------------------------------------------------------------------------
const char* CompileUnderSystem::TargetExtension( SystemEnum the_enum )
{
   switch( the_enum )
   {
      case X86:     return "_L";
      case SPARC:   return "";
      default:      break;
   };
   return "";
}

//------------------------------------------------------------------------------
const char* CompileUnderSystem::LinkerOption4Compiler( SystemEnum the_enum )
{
   switch( the_enum )
   {
      case X86:     return "-Wl,-R";
      case SPARC:   return "-R";
      default:      break;
   };
   return "";
}


//------------------------------------------------------------------------------
CompileUnderSystem CUSIterator::next( void )
{
   my_loop <<= 1;
   my_ctrl >>= 1;
   return CompileUnderSystem( my_loop );
}

//==============================================================================
