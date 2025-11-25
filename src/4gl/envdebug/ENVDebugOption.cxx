////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2004
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      ENVDebugOption.cxx
// Created:     Feb 25, 2004
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              02/25/04  rst  Initial implementation by rajanee
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

#include <unistd.h>
#include <stdio.h>

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include "4gl/envdebug/DebugOptions/DbgFilename.hxx"
#include <primitives.h>
#include <StrForFormat.hxx>

using namespace std;

// CONSTANT DECLARATION ********************************************************

const char* SETUP_ENVISION_SCRIPT = "SetupEnVisionScript";

// GLOBAL VARIABLE DECLARATION *************************************************

ENVDebugOption* ENVDebugOption::my_instance = NULL;
bool            ENVDebugOptionCallback::haveOptionsInitialized = false;
int             ENVDebugOptionCallback::my_optionNameSpace     = 0;
bool            ENVDebugOptionCallback::my_sorting             = false;

const EV_RefString ENVDebugOptionCallback::EndLine( EOLINE );
const EV_RefString ENVDebugOptionCallback::ReqLine( "\r" );
const EV_RefString ENVDebugOptionCallback::OptLine( "\1" );
const EV_RefString ENVDebugOptionCallback::TabChar( "\t" );
const EV_RefString ENVDebugOptionCallback::CmdName( "envdebug" );

PointerKeeper<ENVDebugOptionCallback>* ENVDebugOptionCallback::callbacks = NULL;

// PROTOTYPES ******************************************************************

// CLASS IMPLEMENTATION ********************************************************

// RETURNS: TRUE if the env debug library is linked into the process
bool ENVDebugOption::turn_on( void )
{
   return true;
} // ENVDebugOption::turn_on */

//------------------------------------------------------------------------------
// RETURNS: the instance of env debug option
ENVDebugOption* ENVDebugOption::instance( void )
{
   if( my_instance == NULL ) my_instance = get_instance() ;
   return my_instance;
} // ENVDebugOption::instance */


//------------------------------------------------------------------------------
void ENVDebugOption::readFromSetupFile( void )
{
   const char* setup = tr_find_file( getenv( "LTXPATH" ), SETUP_ENVISION_SCRIPT );
   if( my_instance == NULL ) my_instance = get_instance() ;
   if( my_instance ) my_instance->parseFromFile( setup, true );
}

//------------------------------------------------------------------------------
// PURPOSE: construct the env debug option
ENVDebugOption::ENVDebugOption( void )
   : my_setupFile( false )
{}

//------------------------------------------------------------------------------
// PURPOSE: destruct the env debug option
ENVDebugOption::~ENVDebugOption( void )
{} // ENVDebugOption::~ENVDebugOption */

//------------------------------------------------------------------------------
// RETURNS: either the error of the parsing or if in DISPLAY_CMD, return the
//          result of the display
// PURPOSE: to parse the argument given into the env debug command
// RECEIVE: the_argc  -- number of argument in the array
//          the_argv  -- the array of argument
const ENVDebugOptionData& ENVDebugOption::parsing( int the_argc, const char* the_argv[],
                                                   ENVDebugOptionParseMode the_mode )
{
   //bool success = false;

   static ENVDebugOptionData argData;
   argData.Recreate( the_argc, the_argv );

   switch( the_mode )
   {
      case OptionStartup:
         /*success =*/ ENVDebugOptionCallback::CallOptionStartupFunctions( argData );
         break;

      case OptionExecute:
         /*success =*/ ENVDebugOptionCallback::CallOptionExecuteFunctions( argData );
         if( argData.hasReport() && displayResult( argData.GetReport(), true ))
         {
            argData.resetReport(); // has written to file, so remove it
            EV_RefString toFile( "Result is in " );
            toFile += DbgFilename::instance()->filename();
            argData.AppendReport( toFile );
         }
         break;

      case OptionSyntaxCheck:
         /*success =*/ ENVDebugOptionCallback::CallOptionParseFunctions( argData );
         break;
   } // switch the mode so can call the right option callback

   // arguments left in the array, so unknow arguments
   const char* args = NULL;
   while(( args = argData.GetArg() ) != NULL )
   {
      argData.AppendUnknownArgs( args );
      argData.IncArg();
   }

   return argData;
} // ENVDebugOption::parsing */

//------------------------------------------------------------------------------
// RETURNS: either the error of the parsing or if in DISPLAY_CMD, return the
//          result of the display
// PURPOSE: to parse the argument given into the env debug command
// RECEIVE: the_argv  -- the argument all in one long buffer
const ENVDebugOptionData& ENVDebugOption::parsing( const char*             the_argv,
                                                   ENVDebugOptionParseMode the_mode )
{
   char* tmp_str = strdup( the_argv );
   char* buf_ptr = tmp_str;
   char* arg_ptr = NULL;

   int size = 100;
   char** array = new char*[100];
   memset( array, 0, sizeof( char* ) * size );
   int idx = 0;
   char* l;
   while(( arg_ptr = strtok_r( buf_ptr, " \t", &l )) != NULL )
   {
      buf_ptr = NULL;
      if( idx < size ) array[idx] = arg_ptr;
      idx++;
   }

   const ENVDebugOptionData& data( parsing( idx, ( const char** )array, the_mode ));
   if( tmp_str ) free( tmp_str );
   if( array ) delete[] array;

   return data;
} // ENVDebugOption::parsing */

//------------------------------------------------------------------------------
const ENVDebugOptionData& ENVDebugOption::parseFromFile( const char* the_file,
                                                         bool        the_setupFile )
{
   static ENVDebugOptionData temp;
   if(( the_file == NULL ) || ( the_file[0] == 0 ) ||
      ( access( the_file, R_OK & R_OK ) == -1 ))
      return temp;

   ifstream is( the_file );
   const ENVDebugOptionData& data = parseFromFile( is, the_setupFile );
   is.close();
   cout << ( *this );
   return data;
} // ENVDebugOption::parseFromFile */

//------------------------------------------------------------------------------
const ENVDebugOptionData& ENVDebugOption::parseFromFile( istream& the_is,
                                                         bool     the_setupFile )
{
   static ENVDebugOptionData temp;
   temp.Reset();

   char buf[1024] = "";
   int  length    = ENVDebugOptionCallback::CmdName.length();
   while( the_is.getline( buf, 1024 ))
   {
      if(buf[0] && strstr( buf, ( const char* )ENVDebugOptionCallback::CmdName ))
      {
         const char* str = strstr( buf, ( const char* )ENVDebugOptionCallback::CmdName ) + length;
         int         len = strlen( str );
         int         idx = 0;
         while( str && str[0] && ( idx < len ) &&
                (( str[idx] == ' ' ) || ( str[idx] == '\t' )))
            idx++;  // taking out any leading spaces
         const ENVDebugOptionData& data = parsing( str + idx,
                                                   ( the_setupFile
                                                     ? OptionStartup
                                                     : OptionExecute ));
         temp.AppendError( data.GetErrorMsg() );
         temp.AppendReport( data.GetReport() );
         temp.AppendUnknownArgs( data.GetUnknownArgs() );
         temp.AppendHelp( data.GetHelp() );
         if( the_setupFile ) my_setupFile = true;
      }
   }
   return temp;
}


//------------------------------------------------------------------------------
// RETURNS: the shared memory segment for the env debug option
ENVDebugOption* ENVDebugOption::get_instance( void )
{
   bool new_segment = false;

   // Find the section if it already exists
   ENVDebugOption *ptr = (ENVDebugOption *) EV_DebugShmemCore::FindSection( "DebugOption" );

   // Otherwise make a new section
   if( !ptr )
      ptr = ( ENVDebugOption* ) EV_DebugShmemCore::SetSection( "DebugOption",
                                                               new ENVDebugOption() );

   // Return the pointer
   return ptr;
} // ENVDebugOption::get_instance */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
int ENVDebugOptionCallback::comparingOptionName( const void* the_arg1, const void* the_arg2, void* )
{
   const ENVDebugOptionCallback* cc1 = *(( const ENVDebugOptionCallback** )the_arg1 );
   const ENVDebugOptionCallback* cc2 = *(( const ENVDebugOptionCallback** )the_arg2 );
   return( cc1->optionName.compare( cc2->optionName ));
}

//------------------------------------------------------------------------------
void ENVDebugOptionCallback::sortOptionName( void )
{
   if( !my_sorting )
   {
      my_sorting = true;
      callbacks->pointer_sort( comparingOptionName, NULL );
   }
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
ENVDebugOptionCallback::ENVDebugOptionCallback(
   const char*                 name,
   ENVDebugStartupFunc         startup,
   ENVDebugParseFunc           parse,
   ENVDebugExecFunc            exec,
   ENVDebugHelpOptionsFunc     hOption,
   ENVDebugHelpDescriptionFunc hDscp,
   ENVDebugHelpDetailFunc      hDetail,
   ENVDebugStatusFunc          the_status,
   ENVDebugShutdownFunc        shutdown,
   ENVDebugResetFunc           the_reset,
   bool                        the_enableAtStartup,
   bool                        the_enableEnvironment )
   : optionName(name),
     startupFn(startup),
     parseFn(parse),
     executeFn(exec),
     helpOptionsFn(hOption),
     helpDescriptionFn(hDscp),
     helpDetailFn(hDetail),
     my_statusFn( the_status ),
     shutdownFn(shutdown),
     my_resetFn( the_reset ),
     isEnabled(false),
     my_enableAtStartup( the_enableAtStartup ),
     my_enableEnvironment( the_enableEnvironment )
{
   if( callbacks == NULL )
      callbacks = new PointerKeeper<ENVDebugOptionCallback>( PointerKeeper<ENVDebugOptionCallback>::NO_DELETE );

   callbacks->add_pointer_address( this );

   if( optionName.length() > my_optionNameSpace )
      my_optionNameSpace = optionName.length() + 1;

   my_sorting = false;
}

//------------------------------------------------------------------------------
ENVDebugOptionCallback::ENVDebugOptionCallback(
   const EV_RefString&         name,
   ENVDebugStartupFunc         startup,
   ENVDebugParseFunc           parse,
   ENVDebugExecFunc            exec,
   ENVDebugHelpOptionsFunc     hOption,
   ENVDebugHelpDescriptionFunc hDscp,
   ENVDebugHelpDetailFunc      hDetail,
   ENVDebugStatusFunc          the_status,
   ENVDebugShutdownFunc        shutdown,
   ENVDebugResetFunc           the_reset,
   bool                        the_enableAtStartup,
   bool                        the_enableEnvironment )
   : optionName(name),
     startupFn(startup),
     parseFn(parse),
     executeFn(exec),
     helpOptionsFn(hOption),
     helpDescriptionFn(hDscp),
     helpDetailFn(hDetail),
     my_statusFn( the_status ),
     shutdownFn(shutdown),
     my_resetFn( the_reset ),
     isEnabled(false),
     my_enableAtStartup( the_enableAtStartup ),
     my_enableEnvironment( the_enableEnvironment )
{
   if( callbacks == NULL )
      callbacks = new PointerKeeper<ENVDebugOptionCallback>( PointerKeeper<ENVDebugOptionCallback>::NO_DELETE );

   callbacks->add_pointer_address( this );

   if( optionName.length() > my_optionNameSpace )
      my_optionNameSpace = optionName.length() + 1;

   my_sorting = false;
}

//------------------------------------------------------------------------------
ENVDebugOptionCallback::~ENVDebugOptionCallback()
{
   // if there's a shutdown function, then call it
   if (shutdownFn) (*shutdownFn)();
}


ENVDebugOptionCallback* ENVDebugOptionCallback::Find(const char *name)
{
   // No callbacks has been registered yet
   if( callbacks->get_last() < 0 ) return NULL;

   for (int ii = 0; ii <= callbacks->get_last(); ii++) {
      ENVDebugOptionCallback* callback = (*callbacks)[ii];
      if( callback && ( callback->optionName == name ))
         return callback;
   }

   return NULL;
}

//------------------------------------------------------------------------------
void ENVDebugOptionCallback::updateOptionNameSpace( void )
{
   if( my_optionNameSpace <= 4 )
      for( int ii = 0; ii <= callbacks->get_last(); ii++ )
      {
         ENVDebugOptionCallback* callback = (*callbacks)[ii];
         if( callback && ( callback->optionName.length() > my_optionNameSpace ))
            my_optionNameSpace = callback->optionName.length() + 1;
      }
}

//------------------------------------------------------------------------------
bool ENVDebugOptionCallback::PrintHelp( ENVDebugOptionData&     the_data,
                                        HelpMode                the_help,
                                        ENVDebugOptionCallback* the_callback,
                                        ENVDebugOptionParseMode the_mode )
{
   sortOptionName();

   ENVDebugOptionData tmp;
   EV_RefString       helpStr;
   switch( the_help )
   {
      case OptionHelp:
         helpStr = PrintOption( tmp );
         break;

      case DescHelp:
         helpStr = PrintDesc( tmp );
         break;

      case DetailHelp:
         if( the_callback )
            helpStr = PrintDetails( tmp, the_callback, the_mode );
         else
         {
            for( int ii = 0; ii <= callbacks->get_last(); ii++ )
            {
               ENVDebugOptionCallback* callback = (*callbacks)[ii];
               if( callback ) PrintHelp( tmp, the_help, callback, the_mode );
            }
            if( tmp.hasHelp() ) helpStr = tmp.GetHelp();
         }
         break;
   }

   if( tmp.hasErrorMsg() ) the_data.AppendError( tmp.GetErrorMsg() );

   if( !helpStr.isEmpty() )
   {
      if( the_data.hasHelp() )
         the_data.AppendHelp( EOLINE + LINE + EOLINE + EOLINE );
      the_data.AppendHelp( helpStr );
   }
   return( tmp.hasErrorMsg() ? false : true );
}

//------------------------------------------------------------------------------
EV_RefString ENVDebugOptionCallback::AcquireStatus( ENVDebugOptionData& )
{
   updateOptionNameSpace();
   sortOptionName();

   EV_RefString indent( TAB );
   indent.concat( BLANK, my_optionNameSpace );

   EV_RefString str( LINE.length() * ( callbacks->get_last() * 2 ));
   for( int ii = 0; ii <= callbacks->get_last(); ii++ )
   {
      ENVDebugOptionCallback* callback = (*callbacks)[ii];
      if( callback && callback->IsEnabled() )
      {
         bool on = true;

         ENVDebugStatusFunc sFn = callback->my_statusFn;
         EV_RefString tmp;
         tmp = NULL;  // Will not destroy the memory, just set to empty string
         if( sFn ) on = (( *sFn )( tmp ));

         if( on )
         {
            str += TAB + callback->optionName;
            str.concat( BLANK,
                        my_optionNameSpace - callback->optionName.length() );
            str += FormatPara( tmp, indent, false, false );
            if( str[str.length()-1] != EOLINE[0] ) str += EOLINE;
         }
      }
   }

   return str;
}

//------------------------------------------------------------------------------
bool ENVDebugOptionCallback::ResetCallOption( void )
{
   bool success = true;
   for( int ii = 0; ii <= callbacks->get_last(); ii++ )
   {
      ENVDebugOptionCallback* callback = (*callbacks)[ii];
      ENVDebugResetFunc reset = callback->my_resetFn;
      if( reset )
         if(( *reset )() == false ) success = false;
   }
   ENVDebugOption::reset();
   EV_DebugShmemCore::Reset();

   return success;
}

//------------------------------------------------------------------------------
bool ENVDebugOptionCallback::isCommandName( const char* the_name )
{
   ENVDebugOptionCallback* callback = Find( the_name );
   return bool( callback != NULL );
}

//------------------------------------------------------------------------------
EV_RefString ENVDebugOptionCallback::PrintNote( ENVDebugOptionCallback* the_callback,
                                                const EV_RefString&     the_indent )
{
   EV_RefString star( "In order to use this feature, it must be enabled at "
                      "startup time in the 'SetupEnVisionScript' file found "
                      "in the path specified by LTXPATH." );
   EV_RefString plus( "In order to use this feature, the environment variable, "
                      "'ENVDEBUG', must be set before running your enVision "
                      "session." );

   if( the_callback )
   {
      EV_RefString help;
      if( the_callback->isEnableAtStartup() )
         help += the_indent + FormatLine( star, the_indent, true ) + EOLINE;

      if( the_callback->isEnableEnvironment() )
         help += the_indent + FormatLine( plus, the_indent, true ) + EOLINE;
      return help;
   }

   EV_RefString indent( BLANK, TAB.length() + STAR.length() + dashStr.length() +
                        SPACE.length() );
   return( EOLINE + " NOTES" + EOLINE +
           TAB + STAR + dashStr + SPACE + FormatLine( star, indent, false ) +
           TAB + PLUS + dashStr + SPACE + FormatLine( plus, indent, false ));
}

//------------------------------------------------------------------------------
EV_RefString ENVDebugOptionCallback::PrintOption( ENVDebugOptionData& the_data,
                                                  bool                the_description,
                                                  const char*         the_indent )
{
   updateOptionNameSpace();

   // Max char per line multiplies by ( total numCallbacks + option line + help line
   int maxChar = LINE.length() * ( 3 + callbacks->get_last() );
   EV_RefString help( maxChar );
   if( the_description )
      help = ( the_indent + ENVDebugOptionCallback::CmdName + SPACE + "<command> [options | help]" +
               EOLINE + EOLINE );
   else
      help = ( the_indent + ENVDebugOptionCallback::CmdName + SPACE + "<command | help> [options]" +
               EOLINE + EOLINE );

   EV_RefString indent( the_indent + SPACE + TAB );
   indent.concat( BLANK, my_optionNameSpace );

   for( int ii = 0; ii <= callbacks->get_last(); ii++ )
   {
      ENVDebugOptionCallback* callback = (*callbacks)[ii];
      ENVDebugHelpOptionsFunc helpFn = callback->helpOptionsFn;
      if( helpFn )
      {
         // To do the command name with STAR if it required enable at startup,
         // and PLUS if it required enable with envdebug environment
         EV_RefString special( TAB );
         if( callback->isEnableAtStartup() )   special.replace( 0, STAR[0] );
         if( callback->isEnableEnvironment() ) special.replace( 1, PLUS[0] );
         help += the_indent + SPACE + special + callback->optionName;

         // To space out to the starting of the option's argument lists
         help.concat( BLANK,
                      my_optionNameSpace - callback->optionName.length() );

         if(( callback->optionName == HelpStr ) && the_description )
            help += EOLINE;
         else
            help += FormatLine( RewriteLine(( *helpFn )() ), indent, false );
      }
      else
         the_data.AppendError( "Sorry -- there is no option help function for feature " +
                               callback->optionName + EOLINE );
   }

   if( !the_description ) help += PrintNote();
   return help;
}

//------------------------------------------------------------------------------
EV_RefString ENVDebugOptionCallback::PrintDesc( ENVDebugOptionData& the_data )
{
   updateOptionNameSpace();
   int maxChar = LINE.length() + ( 10 + ( callbacks->get_last() * 2 ));

   EV_RefString help( maxChar );
   help += ( FormatHead( ENVDebugOptionCallback::CmdName ) +
             " Name" + EOLINE +
             TAB + ENVDebugOptionCallback::CmdName + " - enable the env debug option." + EOLINE +
             EOLINE +
             " SYNOPSIS\n" );
   help += PrintOption( the_data, true, TAB ) + EOLINE + TAB + "commands:\n";

   EV_RefString indent( TAB + SPACE + TAB );
   indent.concat( BLANK, my_optionNameSpace );

   for( int ii = 0; ii <= callbacks->get_last(); ii++ )
   {
      ENVDebugOptionCallback* callback = (*callbacks)[ii];
      ENVDebugHelpDescriptionFunc helpFn = callback->helpDescriptionFn;
      if( helpFn )
      {
         EV_RefString special( TAB );
         if( callback->isEnableAtStartup() )   special.replace( 0, STAR[0] );
         if( callback->isEnableEnvironment() ) special.replace( 1, PLUS[0] );
         help += TAB + SPACE + special + callback->optionName;
         help.concat( BLANK,
                      my_optionNameSpace - callback->optionName.length() );
         help += FormatLine( RewriteLine(( *helpFn )() ), indent, false );
      }
      else
         the_data.AppendError( "Sorry -- there is no description help function for feature " +
                               callback->optionName + EOLINE );
   }

   return help + PrintNote();
}

//------------------------------------------------------------------------------
EV_RefString ENVDebugOptionCallback::PrintDetails( ENVDebugOptionData&     the_data,
                                                   ENVDebugOptionCallback* the_callback,
                                                   ENVDebugOptionParseMode the_mode )
{
   EV_RefString help;

   if( the_callback == NULL ) return help;
   ENVDebugHelpDetailFunc hDtailFn = the_callback->helpDetailFn;
   if( hDtailFn == NULL )
   {
      the_data.AppendError( "Sorry -- there is no detailed help function for feature " +
                            the_callback->optionName + EOLINE );
      return help;
   }

   if( the_mode == OptionSyntaxCheck ) return help;
   if( the_callback->optionName == HelpStr ) return help;

   int maxChar = LINE.length() * 40;
   help.presize( maxChar );
   help = ( FormatHead( the_callback->optionName ) +
            " NAME" + EOLINE + TAB + the_callback->optionName + optStr );

   ENVDebugHelpDescriptionFunc hdFn = the_callback->helpDescriptionFn;
   if( hdFn )
   {
      EV_RefString indent( TAB + "   " );
      indent.concat( BLANK, the_callback->optionName.length() );
      help += FormatLine( RewriteLine(( *hdFn )() ), indent, false );
   }
   help += EOLINE + " SYNOPSIS" + EOLINE + TAB + the_callback->optionName;

   ENVDebugHelpOptionsFunc hoFn = the_callback->helpOptionsFn;
   if( hoFn )
   {
      EV_RefString indent( TAB + SPACE );
      indent.concat( BLANK, the_callback->optionName.length() );
      help += SPACE + FormatLine( RewriteLine(( *hoFn )() ), indent, false );
   }

   return( help + EOLINE + EOLINE + PrintNote( the_callback, TAB ) +
           FormatDetails(( *hDtailFn )(), TAB ));
}

//------------------------------------------------------------------------------
EV_RefString ENVDebugOptionCallback::FormatDetails( const EV_RefString& the_help,
                                                    const EV_RefString& the_indent )
{
   // replace all the TabChar with the correct number of spaces first
   EV_RefString noTab( replaceStrWStr( the_help, TabChar, TAB ));

   // Format the rest of the paragraph and ignore option for now
   EV_RefString opts( FormatPara( noTab, the_indent, true, true, true ));

   return( FormatOptLine( opts ));
}

//------------------------------------------------------------------------------
EV_RefString ENVDebugOptionCallback::FormatOptLine( const EV_RefString& the_option )
{
   // If no OptLine within, then no need to format the option line
   int pos = -1;
   if(( pos = the_option.locate( OptLine )) < 0 ) return the_option;

   // look for previous non-space char, that the end of the description before
   // OptLine start.
   int prv = pos - 1;
   for( ; ( prv >= 0 ) && ( the_option[prv] == SPACE[0] ); prv-- )  ;
   if( prv < 0 ) prv = 0;
   if( prv > 0 ) prv++;  // to ignore non-space char
   int optLineStart = prv;
   bool eopara = bool(( prv <= 0 ) || ( the_option[prv-1] == EOLINE[0] ));

   EV_RefString indent; // will be the indentation before the option name
   if( !eopara ) indent = TAB;

   {
      // calculate number of spaces before the start of option name
      int beg = pos + OptLine.length(); // to ignore OptLine
      for( ;
           ( beg < the_option.length() ) && ( the_option[beg] == SPACE[0] );
           beg++ )
         ;
      beg -= OptLine.length();  // take away OptLine

      indent.concat( BLANK, ( beg - optLineStart ));
   }
   if( indent.isEmpty() ) indent = TAB;

   int end = 0;
   EV_RefString option;

   do
   {
      // look for end of option -- either EOLINE or start of another OptLine
      end        = the_option.locate( OptLine, pos + OptLine.length() );
      int  whr   = the_option.locate( EOLINE, pos );
      bool frOpt = true;
      if(( whr >= 0 ) && ( whr < end )) { end = whr; frOpt = false; }
      if( end < 0 ) end = the_option.length();

      // look for start of the option name
      int beg = pos + 1;
      for( ; ( beg < end ) && ( the_option[beg] == SPACE[0] ); beg++ )  ;

      // Create string just for that option line, starting at optionName, and
      // upto (end-prv) characters, taking out any spaces before and after the
      // option
      EV_RefString tmp( RewriteLine( EV_RefString( the_option, end - beg, beg )));

      // look for start of option description
      int opt = tmp.locate( SPACE );
      for( ; ( opt < tmp.length() ) && ( tmp[opt] == SPACE[0] ); opt++ ) ;

      option += indent;  // so all option line will be indent the same
      option.concat( tmp, opt-1 ); // get the option name

      // remove option name, so option description can be formated
      tmp.removeHead( opt-1 );
      option += dashStr + FormatLine( tmp,
                                   indent + EV_RefString( BLANK,
                                                          opt + dashStr.length() ),
                                   false );

      prv = end + ( frOpt ? 0 : 1 );

      if(( pos = the_option.locate( OptLine, prv )) >= 0 )
      {
         // There is a line without OptLine, need to copy that section
         int loc = -1;
         while(( 0 <= ( loc = the_option.locate( EOLINE, prv ))) &&
               ( loc < pos ))
         {
            option.concat( the_option,( loc - prv ) + 1, prv );
            prv = loc + 1;
         }
      }
   } while( pos >= 0 );

   EV_RefString para( the_option, optLineStart );
   if( !eopara ) para += EOLINE;
   para += option;
   para.concat( the_option, -1, end+1 );
   return para;
}

//------------------------------------------------------------------------------
EV_RefString ENVDebugOptionCallback::RewritePara( const EV_RefString& the_para,
                                                  const EV_RefString& the_indent )
{
   // replace request line with actual EOLINE
   EV_RefString nLine( replaceStrWStr( the_para, ReqLine, EOLINE ));

   int prv = 0;
   int pos = -1;
   int beg = 0;
   int end = 0;
   EV_RefString options;
   while( !nLine.isEmpty() && (( pos = nLine.locate( OptLine, prv )) >= 0 ))
   {
      if( !beg ) beg = pos;

      end     = nLine.locate( EOLINE, pos );
      if( end < 0 ) end = nLine.length();
      int opt = nLine.locate( SPACE,  pos );
      for( ; ( opt < end ) && ( nLine[opt] == ' ' ); opt++ ) ;
      options += FormatLine( EV_RefString( nLine, ( end - pos ), pos+1 ),
                             EV_RefString( BLANK, opt - pos ), false );

      prv = end + 1;
   }

   return( FormatPara( nLine, the_indent, false, false, false ) + EOLINE );
}

//------------------------------------------------------------------------------
// the_eopara      -- Want a new line after end of paragraph or not
// the_firstIndent -- Want to indent the first line or not
EV_RefString ENVDebugOptionCallback::FormatPara( const EV_RefString& the_help,
                                                 const EV_RefString& the_indent,
                                                 bool  the_eopara,
                                                 bool  the_firstIndent,
                                                 bool  the_replace )
{
   EV_RefString help( LINE.length() * 40 );
   int prv = 0;
   int pos = -1;
   bool firstLine = true;
   while( !the_help.isEmpty() && (( pos = the_help.locate( EndLine, prv )) >= 0 ))
   {
      if( !firstLine || the_firstIndent ) help += the_indent;
      EV_RefString str( the_help, ( pos - prv ) + 1, prv );
      bool opt = bool( str.locate( OptLine ) >= 0 );

      help += ( the_replace
                ? RewritePara( str, the_indent )
                : (( str.locate( OptLine ) >= 0 )
                   ? str
                   : FormatLine( str, the_indent, the_eopara )));
      prv = pos + 1;
      firstLine = false;
   }

   // Last paragraph, dont want to see extra '\n', and more to be printed
   if( prv < the_help.length() )
   {
      if( !firstLine || the_firstIndent ) help += the_indent;
      EV_RefString str( the_help, -1, prv );
      help += ( the_replace
                ? RewritePara( str, the_indent )
                : (( str.locate( OptLine ) >= 0 )
                   ? str
                   : FormatLine( str, the_indent, false )));
   }
   return help;
}

//------------------------------------------------------------------------------
EV_RefString ENVDebugOptionCallback::RewriteLine( const EV_RefString& the_line )
{
   if( the_line.isEmpty() ) return the_line;

   EV_RefString line = replaceStrWStr( replaceStrWStr( the_line, EOLINE, SPACE ),
                                       TabChar, SPACE );

   int beg = 0;
   int pos = -1;

   for( beg = 0; line[beg] == SPACE[0]; beg++ ) ; // looking until non-space found
   if( beg > 0 ) line.removeHead( beg );

   // Keep looking from the end of the string until non-space found
   beg = 0;
   for( pos = line.length() - 1; line[pos] == SPACE[0]; pos--, beg++ ) ;
   if( beg > 0 ) line.removeTail( beg );

   return line;
}

//------------------------------------------------------------------------------
EV_RefString ENVDebugOptionCallback::FormatLine( const EV_RefString& the_help,
                                                 const EV_RefString& the_indent,
                                                 bool                the_eoline )
{
   EV_RefString help( LINE.length() * 10 );
   unsigned rCol = LINE.length() - the_indent.length();

   int  start = 0;
   bool aline = false;

   if( the_help.length() > rCol )
   {
      aline = true;

      int end = start;
      int pos = 0;

      // Lookup for space until found that is beyond the right column, so
      // the last found space, "end" before going beyond is where we copy
      // the string upto.
      while(( 0 <= ( pos = the_help.locate( SPACE, end ))) &&
            ( pos < rCol ))
         end = pos + 1;
      help.concat( the_help, end );

      int beg = end;

      while( 0 <= ( pos = the_help.locate( SPACE, end )) &&
             (( the_help.length() - pos ) > rCol ))
      {
         // Lookup for space until found that is beyond the right column, so
         // the last found space, "end" before going beyond is where we copy
         // the string upto.
         while(( 0 <= ( pos = the_help.locate( SPACE, end ))) &&
               (( pos - beg ) <= rCol ))
            end = pos + 1;

         help += EOLINE + the_indent;
         help.concat( the_help, ( end - beg ) - 1, beg );
         beg = end;
      }

      start = end;
   }

   if( aline ) help += EOLINE + the_indent;
   help.concat( the_help, -1, start );

   // When the_eoline is true, append the end of line no matter what.
   // Otherwise, see that the last char of the string in not eoline
   aline = ( the_eoline ? true : bool( the_help[the_help.length() - 1] != '\n' ));
   if( aline ) help += EOLINE;

   return help;
}

//------------------------------------------------------------------------------
EV_RefString ENVDebugOptionCallback::FormatHead( const EV_RefString& the_name )
{
   static EV_RefString LTX( "L T X" );
   static int          LEN = ( LTX.length() + 1 ) * 2;

   EV_RefString help( LINE.length() + 5 );
   help  = EOLINE + SPACE + LTX;

   int half = ( LINE.length() - LEN - the_name.length() ) >> 1;
   help.concat( BLANK, half );
   help += the_name;
   help.concat( BLANK, LINE.length() - half - the_name.length() - LEN );

   help += LTX + SPACE + EOLINE + EOLINE;
   return help;
}

//------------------------------------------------------------------------------
bool ENVDebugOptionCallback::IsEnabled(const char *name)
{
   ENVDebugOptionCallback *callback = Find(name);

   return (callback != NULL  && callback->IsEnabled());
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
bool
ENVDebugOptionCallback::CallOptionStartupFunctions(ENVDebugOptionData &commandData)
{
   bool overallSuccess = true;

   const char* nextArg = commandData.GetArg();
   while (nextArg != NULL) {
      ENVDebugOptionCallback *callback = Find(nextArg);
      if (callback) {
         // set the static that tells us that we have some options on
         // ShmMakeInstances uses this to decide if it should make debug managers
         // ShmData also uses this to determine if it should put the DbgManagerData in
         // its segment. It is important to set this before calling the setup function
         // because if the setup function accesses that data, then that segment may get
         // created  now (it gets created or mapped the first time it is accessed for
         // any given process).
         haveOptionsInitialized = true;

         // set the feature enabled flag - we do this even if there is no setup function
         // because features are not required to have a setup function
         callback->SetEnabled();

         commandData.IncArg(); // increment over the command name which we recognized

         ENVDebugStartupFunc initFn = callback->startupFn;
         if (initFn) {
            bool status = (*initFn)(commandData);

            // set the overall success status to false if any of the commands have an error
            if (!status) overallSuccess = false;
         }

         // the startup function, if there was one, left the args at the first one it
         // did not recognize - if there wasn't one then we incremented the args above
         nextArg = commandData.GetArg();
      }
      else
         // command is not registered
         // stop processing and return remaining args to caller
         nextArg = NULL;
   }

   return overallSuccess;
}

bool ENVDebugOptionCallback::CallOptionExecuteFunctions(ENVDebugOptionData &commandData)
{
   // make sure this process has its shared memory manager instances - some of the
   // debug features need them and when called from shmem they may not exist yet
   EV_SharedMemory::MapAll();

   return CallOptionParseExecute( commandData, OptionExecute );
}

//------------------------------------------------------------------------------
bool ENVDebugOptionCallback::CallOptionParseFunctions( ENVDebugOptionData& the_data )
{
   return CallOptionParseExecute( the_data, OptionSyntaxCheck );
}

//------------------------------------------------------------------------------
bool ENVDebugOptionCallback::CallOptionParseExecute( ENVDebugOptionData&     the_data,
                                                     ENVDebugOptionParseMode the_mode )
{
   // When in execution mode, then doing a help means print the help document

   bool success = true;
   const char* argv = the_data.GetArg();
   if( argv == NULL )
   {
      if( the_mode == OptionExecute )
         success = PrintHelp( the_data, OptionHelp );
      return success; // No checking of syntax or executing, just return
   }

   while( argv )
   {
      if( HelpStr.compare( argv ) == 0 )
      {
         if(( the_mode == OptionExecute ) && !PrintHelp( the_data, DescHelp ))
            success = false;
         argv = the_data.NextArg();
      }

      else
      {
         ENVDebugOptionCallback* callback = Find( argv );
         if( callback )
         {
            the_data.IncArg(); // increment over the command name we recognized
            argv = the_data.GetArg(); // get the next arguemnt

            // doing a detailed help when in execution mode.
            // Assume that when "help" is present, there will be no other
            // options allowed
            if( HelpStr.compare( argv ) == 0 )
            {
               the_data.IncArg();
               if( !PrintHelp( the_data, DetailHelp, callback, the_mode ))
                  success = false;
            }
            else
            {
               bool        found  = true; // callback found
               const char* type   = "";
               bool        status = true;

               // either do a syntax check or executing a callback
               switch( the_mode )
               {
                  case OptionExecute:
                  {
                     ENVDebugExecFunc execFn = callback->executeFn;
                     if( execFn )
                        status = ( *execFn )( the_data );
                     else
                     {
                        found = false;
                        type  = "execute";
                     }
                  }
                  break;

                  case OptionSyntaxCheck:
                  {
                     ENVDebugParseFunc parseFn = callback->parseFn;
                     if( parseFn )
                        status = ( *parseFn )( the_data, OptionSyntaxCheck );
                     else
                     {
                        found = false;
                        type  = "parse";
                     }
                  }
                  break;
               } // switch the mode

               if( !found )
               {
                  EV_RefString err;
                  err.sprintf( "Cannot %s -- there is no %s function for feature %s\n",
                               type, type, callback->optionName.getSafeString() );
                  the_data.AppendError( err );
                  success = false;
               }
               if( !status ) success = false;
            }

            argv = the_data.GetArg();
         } // if there is callback
         else argv = NULL;
      } // else if not help
   } // while

   return success;
}

//------------------------------------------------------------------------------
EV_RefString ENVDebugOptionCallback::test_SyntaxCheckFunc( void )
{
   EV_RefString err;
   for( int ii = 0; ii <= callbacks->get_last(); ii++ )
   {
      ENVDebugOptionCallback* callback = (*callbacks)[ii];

      ENVDebugParseFunc parseFn = callback->parseFn;
      if( !parseFn )
         err.concatSprintf( "There is no parse function for feature %s\n",
                            callback->optionName.getSafeString() );
   }
   return err;
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
void displayENVDebugLibraryRevision( void )
{
   bool print = false;
   ENVDebugOption* dbg = ENVDebugOption::instance();
   if( dbg && dbg->is_readFromSetupFile() )
   {
      ENVDebugOptionData data;
      if( !print ) cerr << "   Enabling ENV Debug Feature" << endl;
      cerr << endl << "From " << SETUP_ENVISION_SCRIPT << ": " << endl
           << ENVDebugOptionCallback::AcquireStatus( data ) << endl << endl;
   }
}

//------------------------------------------------------------------------------
ostream& operator<<( ostream& os, const ENVDebugOption& )
{
   return os;
}
