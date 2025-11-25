////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 1999
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      ev_SiteConfig.cxx
// Created:     Oct 08, 1999
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              10/08/99  rst  Initial implementation by rajanee
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************


#include <unistd.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <VirtNamePool.hxx>
#include <filestuff.h>
#include <TestProg.hxx>
#include <dll_method.hxx>

using namespace std;

// CONSTANT DECLARATION ********************************************************

const int MAX_PATH = 5000;

// GLOBAL VARIABLE DECLARATION *************************************************

// FUNCTIONS IMPLEMENTATION ****************************************************
static const char* Indent( int the_indent )
{
   static char buffer[ MAX_PATH ];
   memset( buffer, 0, sizeof( buffer ));
   for( int ii = 0; ii < the_indent; ii++ )
      strcat( buffer, "   " );
   return buffer;
} // Indent */

// CLASS IMPLEMENTATION ********************************************************
EV_ConfigInfo::EV_ConfigInfo( const EV_ConfigInfo* the_config )
   : BaseSharedObject(),
     my_rule( BEGIN_RULE ),
     my_data(),
     my_data_type( 0 )
{
   if( the_config == NULL ) return;
   my_rule      = the_config->get_rule();
   my_data_type = the_config->what_data_type();

   const ShmptrNamePool* data = the_config->get_data();
   if( data )
      my_data.Initialize( data->GetNameArray(), data->GetIndexArray(),
                          data->NumNames(), BASE_SHARED_SHMINFO );
} // EV_ConfigInfo::EV_ConfigInfo */

//------------------------------------------------------------------------------
// RETURNS: total number currently have in the data if able to add, otherwise
//          zero is return
// RECEIVE: the_data - a string containing the data
int EV_ConfigInfo::add_data( const char* the_data )
{
   if(( the_data == 0 ) || ( the_data[0] == 0 )) return 0;
   if( EV_ConfigInfo::validate( get_rule() ) == 0 ) return 0;

   if( what_data_type() == 1 )        // it is a list of path, so separate it
   {
      char* temp = strdup( the_data );
      char* buf_ptr = temp;
      char* path_ptr = NULL;
      char* l;
      while(( path_ptr = strtok_r( buf_ptr, " ", &l )) != 0 )
      {
         buf_ptr = 0;
         my_data.AddName( path_ptr, BASE_SHARED_SHMINFO );
      } // while
      if( temp ) free( temp );
   }
   else
      my_data.AddName( the_data, BASE_SHARED_SHMINFO );    // just a data

   return total_member();
} // EV_ConfigInfo::add_data */

//------------------------------------------------------------------------------
// RETURNS: location of the member in the data list
// RECEIVE: the_item - the string to be search in the the data
// NOTES:   If the item in the data is a path, then it will check both the
//          relative and absolute version of the path
int EV_ConfigInfo::get_member_location( const char* the_item ) const
{
   if(( the_item == 0 ) || ( the_item[0] == 0 )) return -1;

   if( what_data_type() == 1 )  // a path, need to check both absolute and relative
   {
      const char* fullname      = expanding_path( the_item );
      char*       item_fullname = NULL;
      if( fullname && fullname[0] ) item_fullname = strdup( fullname );

      for( int ii = 0; ii < total_member(); ii++ )
      {
         const char* member_fullname = expanding_path( get_member( ii ));
         if( member_fullname && ( strcmp( item_fullname, member_fullname ) == 0 ))
         {
            if( item_fullname ) free( item_fullname );
            return ii;
         }
      } // for
      if( item_fullname ) free( item_fullname );
      return -1;
   } // if it is a path

   return( my_data.FindName( the_item ));
} // EV_ConfigInfo::get_member_location */

//------------------------------------------------------------------------------
// RETURNS: the indexth data
// RECEIVE: the_index - the location of data
// NOTES:   If the item in the data is a path, then it will returns the absolute
//          path.
const char* EV_ConfigInfo::get_member( int the_index ) const
{
   if( !validate_member( the_index )) return "";

   const char* str = my_data.GetName( the_index );
   if( what_data_type() == 1 )
   {
      if( strcmp( str, SystemDefault() ) == 0 ) return str;
      return( expanding_path( str ));
   } // if

   return str;
} // EV_ConfigInfo::get_member */

//------------------------------------------------------------------------------
// RETURNS: the indexth data
// RECEIVE: the_index - the location of data
const char* EV_ConfigInfo::get_actual_member( int the_index ) const
{
   return( validate_member( the_index ) ? my_data.GetName( the_index ) : "" );
} // EV_ConfigInfo::get_actual_member */

//------------------------------------------------------------------------------
int EV_ConfigInfo::operator==( const EV_ConfigInfo& the_info ) const
{
   if( get_rule()       != the_info.get_rule() )       return 0; // diff rule
   if( what_data_type() != the_info.what_data_type() ) return 0; // diff type

   for( int ii = 0; ii < the_info.total_member(); ii++ )
      if( get_member_location( the_info.get_actual_member( ii )) < 0 )
         return 0;  // diff in the data string

   return 1;
} // EV_ConfigInfo::operator== */

//------------------------------------------------------------------------------
int EV_ConfigInfo::operator==( const EV_ConfigInfo* the_info ) const
{
   if( the_info == 0 ) return 0;      // can't be the same, of course
   if(this == the_info) return 1;
   return operator==( *the_info );    // different address, check content
} // EV_ConfigInfo::operator== */

//------------------------------------------------------------------------------
// RETURNS: the string of the rule
// RECEIVE: the_rule - the rule to be converted to a string
const char* EV_ConfigInfo::get_rule_string( const RULE the_rule )
{
   switch( the_rule )
   {
      case ASSERT:  return "ASSERT";
      case DEFAULT: return "DEFAULT";
      case DISABLE: return "DISABLE";
   } // switch

   return "Unknown";
} // EV_ConfigInfo::get_rule_string */

//------------------------------------------------------------------------------
// RETURNS: the rule
// RECEIVE: the_rule - the string to be converted to a rule
EV_ConfigInfo::RULE EV_ConfigInfo::get_rule( const char* the_rule )
{
   if(( the_rule == 0 ) || ( the_rule[0] == 0 )) return END_RULE;

   if( strcasecmp( the_rule, EV_ConfigInfo::get_rule_string( ASSERT )) == 0 )
      return ASSERT;

   if( strcasecmp( the_rule, EV_ConfigInfo::get_rule_string( DEFAULT )) == 0 )
      return DEFAULT;

   if( strcasecmp( the_rule, EV_ConfigInfo::get_rule_string( DISABLE )) == 0 )
      return DISABLE;

   return END_RULE;
} // EV_ConfigInfo::get_rule */

//------------------------------------------------------------------------------
const char* EV_ConfigInfo::SystemDefault( void )
{
   return "SystemDefault";
} // EV_ConfigInfo::SystemDefault */

//------------------------------------------------------------------------------
void EV_ConfigInfo::DebugDump( FILE* the_file, int the_indent ) const
{
   fprintf(the_file,"%s Rule: %s\n",Indent( the_indent ), get_rule_string());

   const ShmptrNamePool* data = get_data();
   if( data )
      for( int ii = 0; ii < data->NumNames(); ii++ )
	      fprintf(the_file,"%s %s\n",Indent( the_indent + 1), data->GetName(ii));
} // EV_ConfigInfo::DebugDump */
   
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
SWConfigStatus::SWConfigStatus( const char* the_filename,
                                const char* the_config_section )
   : my_config_file( 0 ),
     my_status( new PointerKeeper<EV_ConfigInfo>*[ END_CONTROL ] )
{
   EV_ASSERT0( my_status, "Failure to create an array of pointer to the Software Configuration" );
   memset( my_status, 0, sizeof( PointerKeeper<EV_ConfigInfo>*[ END_CONTROL ] ));

   if( the_filename && the_filename[0] )
   {
      const char* filename = expanding_path( the_filename );
      my_config_file = new char[ strlen( filename ) + 1 ];
      EV_ASSERT0( my_config_file, "Failure to create the Software Configuration filename" );
      strcpy( my_config_file, filename );
   } // if

   if( the_config_section && the_config_section[0] )
      parsing_section( the_config_section );
   else
      parsing_file();
} // SWConfigStatus::SWConfigStatus */

//------------------------------------------------------------------------------S
SWConfigStatus::~SWConfigStatus( void )
{
   if( my_config_file ) delete[] my_config_file;
   my_config_file = 0;

   if( my_status )
   {
      for( CONTROL ii = (CONTROL)0; ii < END_CONTROL; ii = (CONTROL)((int)ii + 1 ))
      {
         if( my_status[ii] ) delete my_status[ii];
         my_status[ii] = 0;
      }
      delete[] my_status;
   }
   my_status = 0;
} // SWConfigStatus::~SWConfigStatus */

//------------------------------------------------------------------------------
// RETURNS: the propagation rule
// RECEIVE: the_control - the control identifier
const EV_ConfigInfo* SWConfigStatus::get_propagation_rule( const CONTROL the_control ) const
{
   int total = get_total_info( the_control );
   return ( my_status
            ? SWConfigStatus::get_propagation_rule( total,
                                                    my_status[the_control] )
            : 0 );
} // SWConfigStatus::get_propagation_rule */

//------------------------------------------------------------------------------
// RETURNS: the control string
// RECEIVE: the_control - the control identifier to be converted into a string
const char* SWConfigStatus::get_control_string( const CONTROL the_control )
{
   switch( the_control )
   {
      case TESTMETHOD:  return "TestMethodSource";
      case CALIBRATION: return "AutoCalibration";
      case SIGNALMAP:   return "SignalMapSource";
   } // switch

   return "Unknown";
} // SWConfigStatus::get_control_string */

//------------------------------------------------------------------------------
// RETURNS: the control identifier
// RECEIVE: the_control - the string control to be converted into a control
//                        identifier.
SWConfigStatus::CONTROL SWConfigStatus::get_control( const char* the_control )
{
   if(( the_control == 0 ) || ( the_control[0] == 0 )) return END_CONTROL;

   if( strcasecmp( the_control,
                   SWConfigStatus::get_control_string( TESTMETHOD )) == 0 )
      return TESTMETHOD;

   if( strcasecmp( the_control,
                   SWConfigStatus::get_control_string( CALIBRATION )) == 0 )
      return CALIBRATION;

   if( strcasecmp( the_control,
                   SWConfigStatus::get_control_string( SIGNALMAP )) == 0 )
      return SIGNALMAP;

   return END_CONTROL;
} // SWConfigStatus::get_control */

//------------------------------------------------------------------------------
// RETURNS: 0 if the data section of the control identifer is just a data
//          1 if the data section of the control identifer is a path
//          2 if the data section of the control identifer is a boolean
//          3 if the data section of the control identifer is an integer
// RECEIVE: the_control - the control identifier
int SWConfigStatus::what_data_type( const CONTROL the_control )
{
   switch( the_control )
   {
      case SIGNALMAP:
      case TESTMETHOD:  return 1;  // data is a path

      case CALIBRATION: return 2;
   } // switch

   return 0;
} // SWConfigStatus::what_data_type */

//------------------------------------------------------------------------------
// RETURNS: the propagation rule according to
//          the first rule that is set to the Assert propagation rule will be
//          respected.  In absence of an assertion, the last rule that is set to
//          the Default propagation rule will be respected.  In absence of any
//          enabled rule, the system software's rules will be respected that
//          control passed onto the user where applicable.
// RECEIVE: the_total - total number of items in the array of pointers
//          the_info  - array of EV_ConfigInfo pointers
const EV_ConfigInfo* SWConfigStatus::get_propagation_rule( int the_total,
                                                           const PointerKeeper<EV_ConfigInfo>* the_info )
{
   const EV_ConfigInfo* default_rule = 0;
   for( int ii = 0; ii < the_total; ii++ )
   {
      const EV_ConfigInfo* info = the_info->get_pointer_address( ii );
      if( info )
         switch( info->get_rule() )
         {
            // assert this rule and ignore all lower levels.
            case EV_ConfigInfo::ASSERT: return info;
            case EV_ConfigInfo::DEFAULT:
            {
               default_rule = info;
            }
            break;
            case EV_ConfigInfo::DISABLE:  // do nothing, like a comment
            break;
         } // switch
   } // for

   return default_rule;
} // SWConfigStatus::get_propagation_rule */

//------------------------------------------------------------------------------
void SWConfigStatus::DebugDump( FILE* the_file, int the_indent ) const
{
	fprintf(the_file,"%s Filename: %s\n", Indent( the_indent ),  get_filename() );

   for( CONTROL ii = (CONTROL)0; ii < END_CONTROL; ii = (CONTROL)((int)ii + 1 ))
   {
	   fprintf(the_file,"%s Status[%s]\n", Indent( the_indent + 1 ), SWConfigStatus::get_control_string( ii ));
      for( int jj = 0; jj < get_total_info( ii ); jj++ )
      {
         const EV_ConfigInfo* info = get_info( ii, jj );
         if( info ) info->DebugDump( the_file, the_indent + 2 );
      }

      fprintf(the_file,"%s Propagation Rule Apply: \n", Indent( the_indent + 1 ));
      const EV_ConfigInfo* propagation = get_propagation_rule( ii );
      if( propagation ) propagation->DebugDump( the_file, the_indent + 2 );
      fprintf(the_file,"\n");
   } // for

} // SWConfigStatus::DebugDump */

//------------------------------------------------------------------------------
// RETURNS: non-zero if successfully adding a control, a rule and the data field
// RECEIVE: the_control - the control identifier.
//          the_rule    - the string representing a rule.
//          the_data    - the data string to be added.
int SWConfigStatus::add_control( const CONTROL the_control,
                                 const char*   the_rule,
                                 const char*   the_data )
{
   if( SWConfigStatus::validate( the_control ) == 0 ) return 0;

   if( my_status == 0 )
   {
      my_status = new PointerKeeper<EV_ConfigInfo>*[ END_CONTROL ];
      EV_ASSERT0( my_status, "Failure to create an array of pointer to the Software Configuration" );
      memset( my_status, 0, sizeof( PointerKeeper<EV_ConfigInfo>*[ END_CONTROL ] ));
   }

   EV_ConfigInfo::RULE rule = EV_ConfigInfo::get_rule( the_rule );
   EV_ConfigInfo*      info = get_info( rule, the_control );
   int                 pos  = -1;
   if( info == 0 )
   {
      info = new(BASE_SHARED_SHMINFO) EV_ConfigInfo( rule,
                                SWConfigStatus::what_data_type( the_control ));
      EV_ASSERT0( info, "Failure to create a Software Configuration" );
      if( my_status[ the_control ] == NULL )
      {
         my_status[the_control]
            = new PointerKeeper<EV_ConfigInfo>( SWConfigStatus::get_control_string( the_control ));
         EV_ASSERT0( my_status[the_control], "Failure to create an array of pointer to the Software Configuration" );
      }
      pos = my_status[ the_control ]->add_pointer_address( info );
   }

   if( info->add_data( the_data ) || ( info->is_empty() == 0 )) return 1;

   my_status[ the_control ]->remove_pointer_address( pos );
   return 0;
} // SWConfigStatus::add_control */

//------------------------------------------------------------------------------
// RETURNS: the configuration information of the control identification and the
//          rule.
// RECEIVE: the_control - the control identifier
//          the_rule    - the propagation rule
EV_ConfigInfo* SWConfigStatus::get_info( const EV_ConfigInfo::RULE the_rule,
                                         const CONTROL             the_control )
   const
{
   for( int ii = 0; ii < get_total_info( the_control ); ii++ )
   {
      EV_ConfigInfo* info = ( EV_ConfigInfo* )get_info( the_control, ii );
      if( info && info->is_rule( the_rule )) return info;
   }

   return 0;
} // SWConfigStatus::get_info */

//------------------------------------------------------------------------------
static FILE* preprocess( const char* the_filename )
{
   if(( the_filename == 0 ) || ( the_filename[0] == 0 )) return 0;
   if( access( the_filename, F_OK | R_OK ) == -1 ) return 0; // HEY '|' them dont '&' them!
#if defined(LINUX)
   const char* CPP = "/usr/bin/cpp";
   if( access( CPP, F_OK | X_OK ) == -1 ) return 0; // more error checking
#else
   const char* CPP = "/usr/ccs/lib/cpp -R";
#endif
   char command[ 2048 ];
   memset( command, 0, sizeof(command) );  // really clear it....
   sprintf( command, "cat %s | %s\n", the_filename, CPP );
   return popen( command, "r" );
} // preprocess */
//------------------------------------------------------------------------------
// RETURNS: non-zero if successfully parsing the file
// PURPOSE: Parse the file and update the content of the configuration status.
//          In this ASCII parsing, a C or C++ comment will not be parsed and not
//          saved in the configuration status.  For each control described
//          within the file, the following parameters must be defined:
//            Control identifier:  A symbol that represents the unique control,
//                                 as in SWConfigStatus::CONTROL enumration.
//            Propagation rule:    One of the EV_ConfigInfo::RULE enumeration.
//                                 Please reference to the get_propagation_rule().
//            Data:                A string that is custom to the control to be
//                                 used as data.
// NOTES:   Any changes in the function required a changes in the function
//          parsing_section().
int SWConfigStatus::parsing_file( void )
{
   FILE* file = preprocess( get_filename() );
   if( file == 0 ) return 0;

   char  buffer[5000]   = "";
   int   next           = 0;
   int   ch,nch         = 0;
   int   cpp_comment    = 0;
   int   c_comment      = 0;
   int   within_string  = 0;
   int   result         = 0;

   while(!feof(file) && (( ch = (nch == 0 ? fgetc(file) : nch)) != EOF ))
   {
	nch = fgetc(file);
	if( (ch == '/') && (nch == '/') ) cpp_comment = 1;
	if( (ch == '/') && (nch == '*') ) c_comment   = 1;
	if( ch == '"' ) within_string = ( within_string ? 0 : 1 );
	if((( cpp_comment == 0 ) && ( c_comment == 0 )) && ( ch != '\n' ))
	{
		buffer[next] = ch;
		next++;
	} // if not cpp or c comment and not end of line

      if(( ch == '\n' ) && cpp_comment ) cpp_comment = 0;
      if(( ch == '*' ) && ( nch == '/' ) && c_comment ) c_comment = 2;
      if(( ch == '/' ) && ( c_comment > 1 ))
      {
         c_comment = 0;
         ch = '\n';
      } // if end of c comment
      
      if(( ch == '\n' ) && ( within_string == 0 ))
      {
         buffer[next] = 0;
         next         = 0;
         result       = result + parsing_file_helper( buffer );
         memset( buffer, 0, sizeof( buffer ));
      } // if end line and not within string
   }

   if( file ) pclose( file );

   buffer[next] = 0;
   next         = 0;
   return( result + parsing_file_helper( buffer ));
} // SWConfigStatus::parsing_file */



//------------------------------------------------------------------------------
// RETURNS: non-zero if successfully adding the control information
// RECEIVE: the_string - the string contains the following parameters:
//            Control identifier:  A symbol that represents the unique control,
//                                 as in SWConfigStatus::CONTROL enumration.
//            Propagation rule:    One of the EV_ConfigInfo::RULE enumeration.
//                                 Please reference to the get_propagation_rule().
//            Data:                A string that is custom to the control to be
//                                 used as data.
//          Any information after the third one will be ignored.  Also, the
//          string given must not have any comment.
int SWConfigStatus::parsing_file_helper( const char* the_string )
{
   if(( the_string == 0 ) || ( the_string[0] == 0 )) return 0;

   // looking for the identifier -- a word before the first spacing
   char str[ MAX_PATH ] = "";
   strcpy( str, get_rid_of_extra_spaces( the_string ));
   char identifier[ MAX_PATH ] = "";
   strcpy( identifier, take_argument( str, 1 ));

   // looking for the rule -- a word between the first and second spacing
   char rule[ MAX_PATH ] = "";
   strcpy( rule, take_argument( str, 2 ));

   // any words after the second spacing
   char data[ MAX_PATH ] = "";
   strcpy( data, take_argument( str, 3 ));

   return add_control( SWConfigStatus::get_control( identifier ), rule, data );
} // SWConfigStatus::parsing_file_helper */

//------------------------------------------------------------------------------
// RETURNS: the strip string
// RECEIVE: the_string - the string which may or may not contain extra spaces.
const char* SWConfigStatus::get_rid_of_extra_spaces( const char* the_string ) const
{
   if(( the_string == 0 ) || ( the_string[0] == 0 )) return "";

   static char data[ MAX_PATH ] = "";
   strcpy( data, the_string );

   // get rid of white space and/or tab from the end of the string
   int jj = strlen( data ) - 1;
   while(( jj >= 0 ) && (( data[jj] == ' ' ) || ( data[jj] == '\t' )))
      jj--;
   data[ jj + 1 ] = 0;

   // get rid of many spaces and/or tabs within the data field
   char tmp[ MAX_PATH ] = "";
   int space            = 0;

   strcpy( tmp, data );
   int ii = 0;
   int kk = 0;
   for( ii = 0, kk = 0; ii < strlen( tmp ); ii++ )
   {
      if(( tmp[ii] == ' ' ) || ( tmp[ii] == '\t' ))
      {
         if(( space == 0 ) && kk )
         {
            data[kk] = ' ';
            kk++;
         }
         space = 1;
      } // if space or tab
      else
      {
         data[kk] = tmp[ii];
         kk++;
         space = 0;
      } // else
   } // for
   data[kk] = 0;

   return data;
} // SWConfigStatus::get_rid_of_extra_spaces */

//------------------------------------------------------------------------------
// RETURNS: non-zero if successfully parsing the string given
// PURPOSE: Parse the string and update the content of the configuration status.
//          In this ASCII parsing, a C or C++ comment will not be parsed and not
//          saved in the configuration status.  For each control described
//          within the file, the following parameters must be defined:
//            Control identifier:  A symbol that represents the unique control,
//                                 as in SWConfigStatus::CONTROL enumration.
//            Propagation rule:    One of the EV_ConfigInfo::RULE enumeration.
//                                 Please reference to the get_propagation_rule().
//            Data:                A string that is custom to the control to be
//                                 used as data.
// NOTES:   Any changes in the function required a changes in the function
//          parsing_file().
int SWConfigStatus::parsing_section( const char* the_config_section )
{
   if(( the_config_section == 0 ) || ( the_config_section[0] == 0 )) return 0;

   char  buffer[5000]   = "";
   int   next           = 0;
   int   cpp_comment    = 0;
   int   c_comment      = 0;
   int   within_string  = 0;
   int   result         = 0;
   int   length         = strlen( the_config_section );

   for( int ii = 0; ii < length; ii++ )
   {
      int ch   = the_config_section[ii];
      int peek = ((( ii + 1 ) < length ) ? the_config_section[ii+1] : '\x0' );
      if(( ch == '/' ) && ( peek == '/' )) cpp_comment = 1;
      if(( ch == '/' ) && ( peek == '*' )) c_comment   = 1;
      if( ch == '"' )
         within_string = ( within_string ? 0 : 1 );

      if((( cpp_comment == 0 ) && ( c_comment == 0 )) && ( ch != '\n' ))
      {
         buffer[next] = ch;
         next++;
      } // if not cpp or c comment and not end of line

      if(( ch == '\n' ) && cpp_comment ) cpp_comment = 0;
      if(( ch == '*' ) && ( peek == '/' ) && c_comment ) c_comment = 2;
      if(( ch == '/' ) && ( c_comment > 1 ))
      {
         c_comment = 0;
         ch = '\n';
      } // if end of c comment
      
      if(( ch == '\n' ) && ( within_string == 0 ))
      {
         buffer[next] = 0;
         next         = 0;
         result       = result + parsing_file_helper( buffer );
         memset( buffer, 0, sizeof( buffer ));
      } // if end line and not within string
   } // while

   buffer[next] = 0;
   next         = 0;
   return( result + parsing_file_helper( buffer ));
} // SWConfigStatus::parsing_section */

//------------------------------------------------------------------------------
// RETURNS: the numberth argument
// RECEIVE: the_string - the string which contains >= 1 argument separated by
//                       spaces.
//          the_number - the argument number requested.
// NOTES:   Any words within a quotes is considered 1 argument.
// EXAMPLE: the_string: abc "English Alphabet" Digit
//          the_number: 2
//          The result will be >>> English Alphabet
const char* SWConfigStatus::take_argument( const char* the_string,
                                           int         the_number ) const
{
   if(( the_string == 0 ) || ( the_string[0] == 0 )) return "";

   static char data[ MAX_PATH ] = "";
   strcpy( data, the_string );

   // taking the number argument, making sure that if it is withing string, only
   // the first string of the data is extracted.
   char tmp[ MAX_PATH ] = "";
   int within_string    = 0;
   int string_no        = 1;

   strcpy( tmp, data );
   int ii = 0;
   int kk = 0;
   for( ii = 0, kk = 0;
        ( ii < strlen( tmp )) && ( string_no <= the_number );
        ii++ )
   {
      if( tmp[ii] == '"' )  within_string = ( within_string ? 0 : 1 );
      if(( tmp[ii] == ' ' ) && !within_string ) string_no++;

      if(( string_no == the_number ) && ( tmp[ii] != '"' ) &&
         (( !within_string && ( tmp[ii] != ' ' )) || within_string ))
      {
         data[kk] = tmp[ii];
         kk++;
      } // if not quotes and is the number requested
   } // for

   data[kk] = 0;
   return data;
} // SWConfigStatus::take_argument */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
SWConfigControl::SWConfigControl( const char* the_colon_path )
   : my_config_status( NULL ),
     my_result( new SWConfigResultInfo*[ SWConfigStatus::END_CONTROL ] )
{
   EV_ASSERT0( my_result, "Failure to create an array of the propagation rule of the "
               "Software Configuration" );
   memset( my_result, 0, sizeof( SWConfigResultInfo*[ SWConfigStatus::END_CONTROL ] ));
   if( the_colon_path && the_colon_path[0] ) add_config_path( the_colon_path );
} // SWConfigControl::SWConfigControl */

//------------------------------------------------------------------------------
SWConfigControl::~SWConfigControl( void )
{
   if( my_config_status ) delete my_config_status;
   my_config_status = NULL;

   if( my_result )
   {
      for( SWConfigStatus::CONTROL jj = (SWConfigStatus::CONTROL)0;
           jj < SWConfigStatus::END_CONTROL;
           jj = ( SWConfigStatus::CONTROL )(( int )jj + 1 ))
      {
         if( my_result[jj] ) delete my_result[jj];
         my_result[jj] = NULL;
      }
      delete[] my_result;
   }
   my_result = NULL;
} // SWConfigControl::~SWConfigControl */

//------------------------------------------------------------------------------
// RETURNS: total number of configuration files
// RECEIVE: the_colon_path - the list of paths separated by colon
// PURPOSE: Find every path in the colon-path given for
//          SWConfigControl::SWConfigFilename(), and adding to the list
int SWConfigControl::add_config_path( const char* the_colon_path )
{
   if(( the_colon_path == 0 ) || ( the_colon_path[0] == 0 )) return 0;

   VNamePool sw_config_file;
   find_all_files( the_colon_path, SWConfigControl::SWConfigFilename(),
                   sw_config_file );
   int total = sw_config_file.NumNames();
   for( int ii = 0; ii < sw_config_file.NumNames(); ii++ )
      add_config_file( sw_config_file.GetName( ii ));

   return total_config_files();
} // SWConfigControl::add_config_path */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
const char* SWConfigControl::get_filename( int the_index ) const
{
   return( get_config_status( the_index )
           ? get_config_status( the_index )->get_filename()
           : 0 );
} // SWConfigControl::get_filename */

//------------------------------------------------------------------------------
// RETURNS: total number of configuration files
// RECEIVE: the_colon_path - the list of paths separated by colon
int SWConfigControl::add_config_file( const char* the_filename )
{
   if(( the_filename == 0 ) || ( the_filename[0] == 0 )) return -1;
   if( my_config_status == NULL )
   {
      my_config_status = new PointerKeeper<SWConfigStatus>;
      EV_ASSERT0( my_config_status, "Failure to create an array of pointer to "
                  "Software Configuration Control" );
   }
   int pos = my_config_status->add_pointer_address( new SWConfigStatus( the_filename ));
   update_result( pos );
   return total_config_files();
} // SWConfigControl::add_config_file */

//------------------------------------------------------------------------------
// RETURNS: the propagation rule
// RECEIVE: the_control - the control identifier
const EV_ConfigInfo* SWConfigControl::get_propagation_rule( SWConfigStatus::CONTROL the_control ) const
{
   const SWConfigResultInfo* result = get_result( the_control );
   if( result == 0 ) return 0;

   return( SWConfigStatus::get_propagation_rule( result->total_result(),
                                                 result->get_config_result() ));
} // SWConfigControl::get_propagation_rule */

//------------------------------------------------------------------------------
// RETURNS: non-zero if success
// PURPOSE: Evaluate the whole list of all the opened files to get the
//          propagation rule to be stored in the EV_CURTP.
int SWConfigControl::installSWConfig( void ) const
{
   for( SWConfigStatus::CONTROL ii = (SWConfigStatus::CONTROL)0;
        ii < SWConfigStatus::END_CONTROL;
        ii = ( SWConfigStatus::CONTROL )(( int )ii + 1 ))
   {
      const EV_ConfigInfo* config = get_propagation_rule( ii );
      if( config ) EV_CURTP->updating_configuration( ii, config );
   }
   return 1;
} // SWConfigControl::installSWConfig */

//------------------------------------------------------------------------------
// RETURNS: the name of the file to be searched for software configuration
const char* SWConfigControl::SWConfigFilename( void )
{
   return "ev_SWConfig";
} // SWConfigControl::SWConfigFilename */

//------------------------------------------------------------------------------
// RETURNS: the propagation rule of the file at the_index
// RECEIVE: the_index   - the position of the file in the array
//          the_control - the control identifier
const EV_ConfigInfo* SWConfigControl::get_propagation_rule( int the_index,
                                                            SWConfigStatus::CONTROL the_control ) const
{
   const SWConfigStatus* status = get_config_status( the_index );
   if( status ) return status->get_propagation_rule( the_control );
   return 0;
} // SWConfigControl::get_propagation_rule */

//------------------------------------------------------------------------------
// RETURNS: updating the result array to reflect the new added propagation rule
//          from the new start to the end of the list
// RECEIVE: the_start - the starting position
// NOTES:   This function is called right after adding a new configuration file
int SWConfigControl::update_result( int the_start )
{
   if( my_result == NULL )
   {
      my_result = new SWConfigResultInfo*[ SWConfigStatus::END_CONTROL ];
      EV_ASSERT0( my_result, "Failure to create an array of the result of the "
                  "propagation rule of the Software Configuration" );
      memset( my_result, 0, sizeof( SWConfigResultInfo*[ SWConfigStatus::END_CONTROL ] ));
   }

   for( int ii = the_start; ii < total_config_files(); ii++ )
      for( SWConfigStatus::CONTROL jj = (SWConfigStatus::CONTROL)0;
           jj < SWConfigStatus::END_CONTROL;
           jj = ( SWConfigStatus::CONTROL )(( int )jj + 1 ))
      {
         const EV_ConfigInfo* info = get_propagation_rule( ii, jj );
         if( my_result[jj] == 0 )
         {
            my_result[jj] = new SWConfigResultInfo;
            EV_ASSERT0( my_result[jj], "Failure to create a Software "
                        "Configuration result" );
         }
         my_result[jj]->add_result( ii, get_filename( ii ), info );
      } // for

   return 1;
} // SWConfigControl::update_result */

//------------------------------------------------------------------------------
void SWConfigControl::DebugDump( FILE* the_file, int the_indent ) const
{
	fprintf(the_file,"%s Total configuration files: %d\n", Indent( the_indent ),  total_config_files() ); //SPR 161389
   for( int ii = 0; ii < total_config_files(); ii++ )
   {
      const SWConfigStatus* status = get_config_status( ii );
      if( status ) status->DebugDump( the_file, the_indent + 1 );
   }

   for( SWConfigStatus::CONTROL jj = (SWConfigStatus::CONTROL)0;
        jj < SWConfigStatus::END_CONTROL;
        jj = ( SWConfigStatus::CONTROL )(( int )jj + 1 ))
   {
	   fprintf(the_file,"%s Result[%s]:\n", Indent( the_indent + 1 ), SWConfigStatus::get_control_string( jj ));
      const SWConfigResultInfo* result = get_result( jj );
      if( result ) result->DebugDump( the_file, the_indent + 3 );

      fprintf(the_file,"%s is \n", Indent( the_indent + 2 ));
      const EV_ConfigInfo* info = get_propagation_rule( jj );
      if( info ) info->DebugDump( the_file, the_indent + 3 );
      fprintf(the_file,"\n");
   }

} // SWConfigControl::DebugDump */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
SWConfigResultInfo::SWConfigResultInfo( void )
   : my_config_file( 0 ),
     my_config_result( 0 )
{
   my_config_file   = new StringKeeper( StringKeeper::NO_DELETE, "ResultInfo" );
   EV_ASSERT0( my_config_file, "Failure to create an array of the Software "
               "Configuration filename" );
   my_config_result = new PointerKeeper<EV_ConfigInfo>( PointerKeeper<EV_ConfigInfo>::NO_DELETE,
                                                        "ResultInfo" );
   EV_ASSERT0( my_config_result, "Failure to create an array of the Software Configuration" );
} // SWConfigResultInfo::SWConfigResultInfo */

//------------------------------------------------------------------------------
SWConfigResultInfo::~SWConfigResultInfo( void )
{
   if( my_config_file )   delete my_config_file;
   if( my_config_result ) delete my_config_result;

   my_config_file   = NULL;
   my_config_result = NULL;
} // SWConfigResultInfo::~SWConfigResultInfo */

//------------------------------------------------------------------------------
// RETURNS: the indexth result configuration filename.
// RECEIVE: the_index   - the location of the configuration file
const char* SWConfigResultInfo::get_config_file( int the_index ) const
{
   return( ( validate_result( the_index ))
           ? my_config_file->get_pointer_address( the_index )
           : 0 );
} // SWConfigResultInfo::get_config_file */

//------------------------------------------------------------------------------
// RETURNS: the indexth result configuration information.
// RECEIVE: the_index   - the location of the configuration file
const EV_ConfigInfo* SWConfigResultInfo::get_config_result( int the_index ) const
{
   return( ( validate_result( the_index ))
           ? my_config_result->get_pointer_address( the_index )
           : 0 );
} // SWConfigResultInfo::get_config_result */


//------------------------------------------------------------------------------
// RETURNS: the index where the new configuration info is added
// RECEIVE: the_index    - the position where the info is to be added
//          the_filename - the name of the file where the info is from
//          the_info     - the configuration info
int SWConfigResultInfo::add_result( int                  the_index,
                                    const char*          the_filename,
                                    const EV_ConfigInfo* the_info )
{
   if( the_index < 0 ) return -1;

   if( my_config_result == 0 )
   {
      my_config_result
         = new PointerKeeper<EV_ConfigInfo>( PointerKeeper<EV_ConfigInfo>::NO_DELETE,
                                             "SWConfigResultInfo" );
      EV_ASSERT0( my_config_result, "Failure to create an array of the Software Configuration" );
   }
   my_config_result->insert_pointer_address( the_index,( EV_ConfigInfo* )the_info );

   if( my_config_file == 0 )
   {
      my_config_file = new StringKeeper( StringKeeper::NO_DELETE, "SWConfigResultInfo" );
      EV_ASSERT0( my_config_file, "Failure to create an array of the Software "
                  "Configuration filename" );
   }
   my_config_file->insert_pointer_address( the_index,( char* )the_filename );

   return the_index;
} // SWConfigResultInfo::add_result */

//------------------------------------------------------------------------------
void SWConfigResultInfo::DebugDump( FILE* the_file, int the_indent ) const
{
   for( int ii = 0; ii < total_result(); ii++ )
   {
	   fprintf(the_file,"%s on file %s\n", Indent( the_indent ),get_config_file( ii ));
      const EV_ConfigInfo* info = get_config_result( ii );
      if( info ) info->DebugDump( the_file, the_indent + 1 );
   }
} // SWConfigResultInfo::DebugDump */

//==============================================================================
EV_ResultConfig::EV_ResultConfig( void )
   : BaseSharedObject(),
     my_config_result(BASE_SHARED_SHMINFO),
     my_config_fr_eva(BASE_SHARED_SHMINFO)
{
   // create upto SWConfigStatus::END_CONTROL
   my_config_result[( int )SWConfigStatus::END_CONTROL ];
   my_config_fr_eva[( int )SWConfigStatus::END_CONTROL ];
} // EV_ResultConfig::EV_ResultConfig */

//------------------------------------------------------------------------------
EV_ResultConfig::~EV_ResultConfig( void )
{
   for( int control = ( (int)SWConfigStatus::END_CONTROL - 1 ); control >= 0; control-- )
   {
      EV_ConfigInfo* info = get_config_result( control );
      if( info ) delete info;
      my_config_result.Zap( control );

       if( !is_config_fr_eva_empty(( SWConfigStatus::CONTROL )control ))
       {
          for( int ii = my_config_fr_eva[control].LargestDefined(); ii >= 0; ii-- )
             destroy_config_fr_eva( control, ii );

          my_config_fr_eva[control].Zap();
          my_config_fr_eva.Squeeze( control );
       }
   }
   my_config_result.Zap();
} // EV_ResultConfig::~EV_ResultConfig */

//------------------------------------------------------------------------------
void EV_ResultConfig::destroy_config_fr_eva( SWConfigStatus::CONTROL the_control,
                                             int                     the_position )
{
   if( !is_config_fr_eva_empty( the_control ))
   {
      EV_ConfigInfo* killed = get_config_fr_eva( the_control, the_position );
      if( killed ) delete killed;
      my_config_fr_eva[the_control].Zap( the_position );
   }
} // EV_ResultConfig::destroy_config_fr_eva */

//------------------------------------------------------------------------------
int EV_ResultConfig::validate_config_fr_eva( SWConfigStatus::CONTROL the_control,
                                             int                     the_index ) const
{
   return( !is_config_fr_eva_empty( the_control )
           ? (( 0 <= the_index ) &&
              ( the_index <= my_config_fr_eva[the_control].LargestDefined() ))
           : 0 );
} // EV_ResultConfig::validate_config_fr_eva */

//------------------------------------------------------------------------------
int EV_ResultConfig::updating_configuration( SWConfigStatus::CONTROL the_control,
                                             const EV_ConfigInfo*    the_config )
{
   if( SWConfigStatus::validate( the_control ) == 0 ) return -1;
   EV_ConfigInfo* config = get_config_result( the_control );
   if( config == the_config ) return 1;

   if( config ) delete config;
   config = NULL;
   if( the_config ) config = new(BASE_SHARED_SHMINFO) EV_ConfigInfo( the_config );

   my_config_result[the_control] = config;
   return 1;
} // EV_ResultConfig::updating_configuration */

//------------------------------------------------------------------------------
const EV_ConfigInfo* EV_ResultConfig::get_config_result( SWConfigStatus::CONTROL the_control ) const
{
   return( SWConfigStatus::validate( the_control )
           ? my_config_result[the_control].dref()
           : 0 );
} // EV_ResultConfig::get_config_result */

//------------------------------------------------------------------------------
EV_ConfigInfo* EV_ResultConfig::get_config_result( SWConfigStatus::CONTROL the_control )
{
   return( SWConfigStatus::validate( the_control )
           ? my_config_result[the_control].dref()
           : 0 );
} // EV_ResultConfig::get_config_result */

//------------------------------------------------------------------------------
EV_ConfigInfo* EV_ResultConfig::get_config_fr_eva( SWConfigStatus::CONTROL the_control,
                                                   int                     the_index )
{
   return( ( SWConfigStatus::validate( the_control ) &&
             validate_config_fr_eva( the_control, the_index ))
           ? (( my_config_fr_eva[the_control] )[ the_index ]).dref()
           : 0 );
} // EV_ResultConfig::get_config_fr_eva */

//------------------------------------------------------------------------------
const EV_ConfigInfo* EV_ResultConfig::get_config_fr_eva( SWConfigStatus::CONTROL the_control,
                                                         int                     the_index ) const
{
   return( ( SWConfigStatus::validate( the_control ) &&
             validate_config_fr_eva( the_control, the_index ))
           ? (( my_config_fr_eva[the_control] )[ the_index ]).dref()
           : 0 );
} // EV_ResultConfig::get_config_fr_eva */

//------------------------------------------------------------------------------
void EV_ResultConfig::DebugDump( FILE* the_file, int the_indent ) const
{
   for( int ii = 0; ii < ( int )SWConfigStatus::END_CONTROL; ii++ )
   {
      fprintf( the_file, "%s%s:\n", EV_NS( Indent( the_indent )),
               SWConfigStatus::get_control_string(( SWConfigStatus::CONTROL ) ii ));
      const EV_ConfigInfo* info = get_config_result( ii );
      if( info ) info->DebugDump( the_file, the_indent + 1 );

      if( !is_config_fr_eva_empty(( SWConfigStatus::CONTROL )ii ))
      {
         fprintf( the_file, "%sTo be saved:\n", EV_NS( Indent( the_indent + 1 )));
         for( int jj = 0; jj <= my_config_fr_eva[ii].LargestDefined(); jj++ )
         {
            const EV_ConfigInfo* info_inner = get_config_fr_eva( ii, jj );
            if( info_inner ) info_inner->DebugDump( the_file, the_indent + 2 );
         }
      } // if
   }
} // EV_ResultConfig::DebugDump */

//==============================================================================
ostream& operator<<( ostream& os, const EV_ConfigInfo& the_config )
{
   os << "    Rule: " << the_config.get_rule_string() << endl;

   const ShmptrNamePool* data = the_config.get_data();
   if( data )
      for( int ii = 0; ii < data->NumNames(); ii++ )
         os << "      " << data->GetName( ii ) << endl;

   return os;
} // overload operator<< for EV_ConfigInfo */

//------------------------------------------------------------------------------
ostream& operator<<( ostream& os, const EV_ConfigInfo* the_config )
{
   if( the_config == 0 ) return os;
   return operator<<( os, *the_config );
} // overload operator<< for EV_ConfigInfo */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
ostream& operator<<( ostream& os, const SWConfigStatus& the_config )
{
   os << "Filename: " << the_config.get_filename() << endl;

   for( SWConfigStatus::CONTROL control = (SWConfigStatus::CONTROL)0;
        control < SWConfigStatus::END_CONTROL;
        control = ( SWConfigStatus::CONTROL )(( int )control + 1 ))
   {
      os << "  Status[" << SWConfigStatus::get_control_string( control )
         << "]: " << endl;
      const PointerKeeper<EV_ConfigInfo>* info = the_config.get_info( control );
      if( info )
         for( int jj = 0; jj <= info->get_last(); jj++ )
            os << info->get_pointer_address( jj ) << endl;

      os << "  Propagation Rule Apply: " << endl
         << the_config.get_propagation_rule( control ) << endl;
   } // for

   return os;
} // overload operator<< for SWConfigStatus */

//------------------------------------------------------------------------------
ostream& operator<<( ostream& os, const SWConfigStatus* the_config )
{
   if( the_config == 0 ) return os;
   return operator<<( os, *the_config );
} // overload operator<< for SWConfigStatus */

//------------------------------------------------------------------------------
ostream& operator<<( ostream& os, const SWConfigResultInfo& the_config )
{
   for( int ii = 0; ii < the_config.total_result(); ii++ )
      os << "   for file: " << the_config.get_config_file( ii ) << endl
         << the_config.get_config_result( ii ) << endl;
   return os;
} // overload operator<< for SWConfigResultInfo */

//------------------------------------------------------------------------------
ostream& operator<<( ostream& os, const SWConfigResultInfo* the_config )
{
   if( the_config == 0 ) return os;
   return operator<<( os, *the_config );
} // overload operator<< for SWConfigResultInfo */

//------------------------------------------------------------------------------
ostream& operator<<( ostream& os, const SWConfigControl& the_config )
{
   os << "Total configuration files: " << the_config.total_config_files() << endl;
   for( int ii = 0; ii < the_config.total_config_files(); ii++ )
      os << the_config.get_config_status( ii ) << endl;

   for( SWConfigStatus::CONTROL jj = (SWConfigStatus::CONTROL)0;
        jj < SWConfigStatus::END_CONTROL;
        jj = ( SWConfigStatus::CONTROL )(( int )jj + 1 ))
      os << "Result[" << SWConfigStatus::get_control_string( jj ) << "]:"
         << endl << the_config.get_result( jj ) << endl << "is"
         << endl << the_config.get_propagation_rule( jj ) << endl;

   return os;
} // overload operator<< for SWConfigControl */

//------------------------------------------------------------------------------
ostream& operator<<( ostream& os, const SWConfigControl* the_config )
{
   if( the_config == 0 ) return os;
   return operator<<( os, *the_config );
} // overload operator<< for SWConfigControl */

//==============================================================================
// RETURNS: non-zero if successfull setup the config control
// PURPOSE: To setup the control for Dynamic-Linked or any other program that
//          used a specific environment variable to load
// RECEIVE: the_program_filename - the fullpath to where the test program is
//          located.
int setup_configuration_control( const char* the_program_filename )
{
   SWConfigControl* config_control =  new SWConfigControl;
   EV_ASSERT0( config_control, "Failure to create a control for the Software Configuration" );

   const char* customer_dir = getenv( "CUSTOMER_DIR" );
   if( customer_dir && customer_dir[0] )
   {
      const char* SiteConfig = "SiteConfig";
      char* path = new char[ strlen( customer_dir ) + strlen( SiteConfig ) + 2 ];
      EV_ASSERT0( path, "Failure to create a path to SiteConfig" );
      sprintf( path, "%s/%s", customer_dir, SiteConfig );
      config_control->add_config_path( path );
      if( path ) delete[] path;
   }

   const char* home = getenv( "HOME" );
   if( home && home[0] ) config_control->add_config_path( home );

   // adding the current path
   config_control->add_config_path( "." );

   // there is a program filename and it is not a envifNoTestProg.
   if( the_program_filename &&
       strcmp( the_program_filename, "Untitled" ))
   {
      const char* load_path = dir_part( the_program_filename );
      if( load_path && load_path[0] )
         config_control->add_config_path( load_path );
   }

   config_control->installSWConfig();

   if( config_control ) delete config_control;
   return 1;
} // setup_configuration_control */

//==============================================================================
