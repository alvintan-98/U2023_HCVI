////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Julie Techasaratoole (juliet)
// Module:      UTLErrorHandler.cxx
// Created:     Sep 12, 2007
//
// Description: The derived class of the error info.  This class have structured
//    variable information and is compiled in PHASE_EV_LIB and PHASE_EXEC_LIB.
//    The global API for reporting error with structured variable is also
//    defined here.  Processing of the errors that defined here does check
//    whether the error tool is up or not.  If it is, send error message to
//    error tool.  Otherwise, to stdout.
//
// History:
//    Date             Comments
//    ----------  ---  ---------------------------------------------------------
//    2007/09/12       Initial implementation by juliet
//    2007/11/15  JT   Add UTL_ProgramContextList, a temporary one, which is
//                     just a list of base symbol plus a block number.
//                     According to document, this should be ObjectSL, but this
//                     should be enough for now.  When it is needed, then we
//                     will fully implement it later.
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

#include <unistd.h>

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <evx_commands.hxx>
#include <WhereStack.hxx>

#include <UTLErrorHandler.hxx>

#include <include/evxio_cmds.hxx>

#include <mtplib/mtp_client.hxx>
#include <mtplib/nicif_client.hxx>
#include <evxa/ProgramControl.hxx>


#include <dev/PinSupport.h>
#include <TestProg.hxx>
#include <contextStack.hxx>
#include <RunTimeData.hxx>
#include <UTL_UTest.h>
#include "thread_exception.hxx"

#include <cosmlib/socket/Socket.h>
#include "cosmlib/thread_support/Mutex.h"

#include "mtplib/LockFd.h"
#include <mutex>

#include <boost/atomic.hpp>
#include <exception>

boost::atomic<bool> & utlrt_children_killed()
{
    static boost::atomic<bool> * instance = new boost::atomic<bool>(false);
    return *instance;
}

using namespace UTL;
using namespace std;

bool LTXC::WaitingOnErrorResponse::s_waitingOnErrorResponse = false;
std::mutex               LTXC::WaitingOnErrorResponse::s_mtx;
std::condition_variable  LTXC::WaitingOnErrorResponse::s_condVar;
// CONSTANT DECLARATION ********************************************************
// GLOBAL VARIABLE DECLARATION *************************************************
extern char* tr_program_name; // used to get the process name
extern int   ev_i_am_envif;
#if PHASE_EXEC_LIB
extern int   ev_i_am_evtc;
extern int   ev_i_am_evrt;
extern int   ev_i_am_utlrt;
#endif
extern int   ev_i_am_object_mgr;
extern int   tr_sw_test_program;
extern bool  LtxUnitTestProgram;
extern bool  LtxUseExceptionsInUnitTest;
extern boolean tr_suppress_errors;

extern std::stack<void (*)()> utl_program_error_handler_stack;
extern LTXC::Cosmos::Mutex utl_error_nestable_key;

int tr_strncpy( char* str1, const char* str2, int n );
void tr_cleanup();
const char* ev_PG_GetPinName( int pgid );
const char* ev_PG_GetPinGroupName( int pgid );
ev_TesterResource evX_GetResource( const char* );

class ErrorBody;

static IPC_MSG nicif_error_msg;

std::mutex error_handler_mutex;
ObjectSL* UTL_ErrorLogIter::Context = NULL;

// CLASS IMPLEMENTATION ********************************************************
UTL_ErrorValueInfo::UTL_ErrorValueInfo( const char*     the_description,
                                        const BasicVar& the_value )
   : Description( the_description ? the_description : "" ),
     Value( the_value ), ObjectValue()
{}

UTL_ErrorValueInfo::UTL_ErrorValueInfo( const char*     the_description,
                                        const UTL::Object&   the_value )
   : Description( the_description ? the_description : "" ),
     Value(), ObjectValue(the_value)
{}

//------------------------------------------------------------------------------
// a copy constructor necessary for the list below to work.
UTL_ErrorValueInfo::UTL_ErrorValueInfo( const UTL_ErrorValueInfo& the_other )
   : Description( the_other.Description ),
     Value( the_other.Value ),
     ObjectValue( the_other.ObjectValue )
{}

//------------------------------------------------------------------------------
UTL_ErrorValueInfo::~UTL_ErrorValueInfo()
{}

//------------------------------------------------------------------------------
UTL_ErrorValueInfo& UTL_ErrorValueInfo::operator=( const UTL_ErrorValueInfo& the_other )
{
   Description = the_other.Description;
   Value       = the_other.Value;
   return *this;
}

//------------------------------------------------------------------------------
UTL_ErrorInfo::UTL_ErrorInfo( UTL_ERR_CODE the_code,
                              const char*  the_message,
                              statement_id the_statement,
                              const char*  the_file_name,
                              int          the_line_number )
   : UTL_ErrorInfoBase( the_code, the_message, the_statement,
                        the_file_name,
                        the_line_number ),
     ProgramContextList(),
     Pins( UTL_VOID ),
     Site( NO_SITES ),
     Resource( UTL_NULL_RESOURCE ),
     HardwareType( UTL_INVALID_HARDWARE_TYPE ),
     Values()
{
   SetProgramContext();
}

//------------------------------------------------------------------------------
// Creates an error record with site (can be NO_SITES),
// and value (UTL_VOID) information.  Calls the RetrieveContext method to
// fill in the remaining fields.  The values array gets a single element
// with an unspecified description.
UTL_ErrorInfo::UTL_ErrorInfo( UTL_ERR_CODE        the_code,
                              const char*         the_message,
                              SITE                the_site,
                              const BasicVar&     the_value,
                              const char*         the_internal_file_name,
                              int                 the_internal_line_number )
   : UTL_ErrorInfoBase( the_code, the_message,
                        the_internal_file_name,
                        the_internal_line_number ),
     ProgramContextList(),
     Pins( UTL_VOID ),
     Site( the_site ),
     Resource( UTL_NULL_RESOURCE ),
     HardwareType( UTL_INVALID_HARDWARE_TYPE ),
     Values()
{
   UTL_ErrorValueInfo info( NULL, the_value );
   Values.push_back( info );

   SetProgramContext();
}

//------------------------------------------------------------------------------
// Creates an error record with optional pin (UTL_VOID), site (NO_SITES),
// and value (UTL_VOID) information.  Calls the RetrieveContext method to
// fill in the remaining fields.  The values array gets a single element
// with an unspecified description.
UTL_ErrorInfo::UTL_ErrorInfo( UTL_ERR_CODE        the_code,
                              const char*         the_message,
                              const PinML&        the_pins,
                              SITE                the_site,
                              const BasicVar&     the_value,
                              const char*         the_internal_file_name,
                              int                 the_internal_line_number )
   : UTL_ErrorInfoBase( the_code, the_message,
                        the_internal_file_name,
                        the_internal_line_number ),
     ProgramContextList(),
     Pins( UTL_VOID ),
     Site( NO_SITES ),
     Resource( UTL_NULL_RESOURCE ),
     HardwareType( UTL_INVALID_HARDWARE_TYPE ),
     Values()
{
   SetPinInfo( the_pins, the_site );

   UTL_ErrorValueInfo info( NULL, the_value );
   Values.push_back( info );

   SetProgramContext();
}

//------------------------------------------------------------------------------
// In this version, the value argument is an Object instead of a BasicVar.
UTL_ErrorInfo::UTL_ErrorInfo( UTL_ERR_CODE        the_code,
                              const char*         the_message,
                              const PinML&        the_pins,
                              SITE                the_site,
                              const UTL::Object&  the_value,
                              const char*         the_internal_file_name,
                              int                 the_internal_line_number )
   : UTL_ErrorInfoBase( the_code, the_message,
                        the_internal_file_name,
                        the_internal_line_number ),
     ProgramContextList(),
     Pins( UTL_VOID ),
     Site( NO_SITES ),
     Resource( UTL_NULL_RESOURCE ),
     HardwareType( UTL_INVALID_HARDWARE_TYPE ),
     Values()
{
   SetPinInfo( the_pins, the_site );

   UTL_ErrorValueInfo info( NULL, the_value );
   Values.push_back( info );

   SetProgramContext();
}

//------------------------------------------------------------------------------
// Creates an error record from a pin iterator with value (UTL_VOID)
// information.  Calls the RetrieveContext method to fill in the remaining
// fields.  This is intended for use with drivers where an error is
// identified in a pin iteration and the utl_PinSRec structure is
// accessible from the iterator. The values array gets a single element
// with an unspecified description.
UTL_ErrorInfo::UTL_ErrorInfo( UTL_ERR_CODE        the_code,
                              const char*         the_message,
                              const utl_PinSRec&  the_pin_rec,
                              const BasicVar&     the_value,
                              const char*         the_internal_file_name,
                              int                 the_internal_line_number )
   : UTL_ErrorInfoBase( the_code, the_message,
                        the_internal_file_name,
                        the_internal_line_number ),
     ProgramContextList(),
     Pins( UTL_VOID ),
     Site( the_pin_rec.GetSite() ),
     Resource( the_pin_rec.GetResource() ),
     HardwareType( the_pin_rec.GetHardwareType() ),
     Values()
{
   int pgid = the_pin_rec.GetPgid();
   if( pgid > -1 )
   {
      const char* pin_name = ev_PG_GetPinName( pgid );
      if( pin_name == NULL )
         pin_name = ev_PG_GetPinGroupName( pgid );
      if( pin_name != NULL )
         Pins = pin_name;
   }

   UTL_ErrorValueInfo info( NULL, the_value );
   Values.push_back( info );

   SetProgramContext();
}

//------------------------------------------------------------------------------      
// Creates an error record against a hardware type with an optional value
// (UTL_VOID) information.  Calls the RetrieveContext method to fill in
// the remaining fields.  This is intended for use with drivers when
// validating against hardware types.  The values array gets a single
// element with an unspecified description.
UTL_ErrorInfo::UTL_ErrorInfo( UTL_ERR_CODE        the_code,
                              const char*         the_message,
                              int                 the_hardware_type,
                              const BasicVar&     the_value,
                              const char*         the_internal_file_name,
                              int                 the_internal_line_number )
   : UTL_ErrorInfoBase( the_code, the_message,
                        the_internal_file_name,
                        the_internal_line_number ),
     ProgramContextList(),
     Pins( UTL_VOID ),
     Site( NO_SITES ),
     Resource( UTL_NULL_RESOURCE ),
     HardwareType( the_hardware_type ),
     Values()
{
   UTL_ErrorValueInfo info( NULL, the_value );
   Values.push_back( info );

   SetProgramContext();
}

//------------------------------------------------------------------------------
// Creates an error record with site (can be NO_SITES),
// and value (UTL_VOID) information.  Calls the RetrieveContext method to
// fill in the remaining fields.
UTL_ErrorInfo::UTL_ErrorInfo( UTL_ERR_CODE              the_code,
                              const char*               the_message,
                              SITE                      the_site,
                              const UTL_ErrorValueList& the_values,
                              const char*               the_internal_file_name,
                              int                       the_internal_line_number )
   : UTL_ErrorInfoBase( the_code, the_message,
                        the_internal_file_name,
                        the_internal_line_number ),
     ProgramContextList(),
     Pins( UTL_VOID ),
     Site( the_site ),
     Resource( UTL_NULL_RESOURCE ),
     HardwareType( UTL_INVALID_HARDWARE_TYPE ),
     Values( the_values )
{
   SetProgramContext();
}

//------------------------------------------------------------------------------
// Creates an error record with optional pin (UTL_VOID), site (NO_SITES),
// and value (UTL_VOID) information.  Calls the RetrieveContext method to
// fill in the remaining fields.
UTL_ErrorInfo::UTL_ErrorInfo( UTL_ERR_CODE              the_code,
                              const char*               the_message,
                              const PinML&              the_pins,
                              SITE                      the_site,
                              const UTL_ErrorValueList& the_values,
                              const char*               the_internal_file_name,
                              int                       the_internal_line_number )
   : UTL_ErrorInfoBase( the_code, the_message,
                        the_internal_file_name,
                        the_internal_line_number ),
     ProgramContextList(),
     Pins( the_pins ),
     Site( the_site ),
     Resource( UTL_NULL_RESOURCE ),
     HardwareType( UTL_INVALID_HARDWARE_TYPE ),
     Values( the_values )
{
   if( Pins.GetNumPins() == 1 ) // only 1 pin
   {
      const PinMLIter iter = Pins.Begin();
      if( iter.End() == false ) // we do have 1 pin
      {
         const StringS resource_name = ( (PinM)*iter ).GetChannelName( Site );
         Resource = evX_GetResource( (const char*)resource_name );
      }
   }

   SetProgramContext();
}

//added functions to accept more values 

 UTL_ERR_DIALOG_ANSWER UTL_ReportError( UTL_ERR_CODE              code,
                                       const char*               message,
                                       const PinML&              the_pins,
                                       SITE                      the_site,
                                       const char*               value1_description,
                                       const                     BasicVar& value1,                                       
                                       const char*               internal_file_name,
                                       int                       internal_line_number )
{
  UTL_ErrorValueList error_list;
  error_list.push_back(UTL_ErrorValueInfo(value1_description, value1));
  
  return UTL_ReportError( code, message, the_pins, the_site, error_list, internal_file_name, internal_line_number);
  
}                                        

//Two error values                                       
 UTL_ERR_DIALOG_ANSWER UTL_ReportError( UTL_ERR_CODE              code,
                                       const char*               message,
                                       const PinML&              the_pins,
                                       SITE                      the_site,
                                       const char*               value1_description,
                                       const                     BasicVar& value1,
                                       const char*               value2_description,
                                       const                     BasicVar& value2,                                       
                                       const char*               internal_file_name,
                                       int                       internal_line_number )
{
  UTL_ErrorValueList error_list;
  error_list.push_back(UTL_ErrorValueInfo(value1_description, value1));
  if (value2_description) error_list.push_back(UTL_ErrorValueInfo(value2_description, value2));
  
  return UTL_ReportError( code, message, the_pins, the_site, error_list, internal_file_name, internal_line_number);
  
}  
 //Three error values                                      
 UTL_ERR_DIALOG_ANSWER UTL_ReportError( UTL_ERR_CODE              code,
                                       const char*               message,
                                       const PinML&              the_pins,
                                       SITE                      the_site,
                                       const char*               value1_description,
                                       const                     BasicVar& value1,
                                       const char*               value2_description,
                                       const                     BasicVar& value2,
                                       const char*               value3_description,
                                       const                     BasicVar& value3,                                       
                                       const char*               internal_file_name,
                                       int                       internal_line_number )
{
  UTL_ErrorValueList error_list;
  error_list.push_back(UTL_ErrorValueInfo(value1_description, value1));
  if (value2_description) error_list.push_back(UTL_ErrorValueInfo(value2_description, value2));
  if (value3_description) error_list.push_back(UTL_ErrorValueInfo(value3_description, value3));
  
  return UTL_ReportError( code, message, the_pins,  the_site, error_list, internal_file_name, internal_line_number);

}  
//Four error values                                       
 UTL_ERR_DIALOG_ANSWER UTL_ReportError( UTL_ERR_CODE              code,
                                       const char*               message,
                                       const PinML&              the_pins,
                                       SITE                      the_site,
                                       const char*               value1_description,                                       
                                       const                     BasicVar& value1,
                                       const char*               value2_description,
                                       const                     BasicVar& value2,
                                       const char*               value3_description,
                                       const                     BasicVar& value3,
                                       const char*               value4_description,
                                       const                     BasicVar& value4,                                       
                                       const char*               internal_file_name,
                                       int                       internal_line_number )
{
  UTL_ErrorValueList error_list;
  error_list.push_back(UTL_ErrorValueInfo(value1_description, value1));
  if (value2_description) error_list.push_back(UTL_ErrorValueInfo(value2_description, value2));
  if (value3_description) error_list.push_back(UTL_ErrorValueInfo(value3_description, value3));
  if (value4_description) error_list.push_back(UTL_ErrorValueInfo(value4_description, value4));
  
  return UTL_ReportError( code, message, the_pins, the_site, error_list, internal_file_name, internal_line_number);

}  
                           

//------------------------------------------------------------------------------
// Creates an error record from a pin iterator with value (UTL_VOID)
// information.  Calls the RetrieveContext method to fill in the remaining
// fields.  This is intended for use with drivers where an error is
// identified in a pin iteration and the utl_PinSRec structure is
// accessible from the iterator.
UTL_ErrorInfo::UTL_ErrorInfo( UTL_ERR_CODE              the_code,
                              const char*               the_message,
                              const utl_PinSRec&        the_pin_rec,
                              const UTL_ErrorValueList& the_values,
                              const char*               the_internal_file_name,
                              int                       the_internal_line_number )
   : UTL_ErrorInfoBase( the_code, the_message,
                        the_internal_file_name,
                        the_internal_line_number ),
     ProgramContextList(),
     Pins( UTL_VOID ),
     Site( the_pin_rec.GetSite() ),
     Resource( the_pin_rec.GetResource() ),
     HardwareType( the_pin_rec.GetHardwareType() ),
     Values( the_values )
{
   int pgid = the_pin_rec.GetPgid();
   if( pgid > -1 )
   {
      const char* pin_name = ev_PG_GetPinName( pgid );
      if( pin_name == NULL )
         pin_name = ev_PG_GetPinGroupName( pgid );
      if( pin_name != NULL ) 
         Pins = pin_name;
   }

   SetProgramContext();
}

//------------------------------------------------------------------------------
// Creates an error record against a hardware type with an optional value
// (UTL_VOID) information.  Calls the RetrieveContext method to fill in
// the remaining fields.  This is intended for use with drivers when
// validating against hardware types.
UTL_ErrorInfo::UTL_ErrorInfo( UTL_ERR_CODE              the_code,
                              const char*               the_message,
                              int                       the_hardware_type,
                              const UTL_ErrorValueList& the_values,
                              const char*               the_internal_file_name,
                              int                       the_internal_line_number )
   : UTL_ErrorInfoBase( the_code, the_message,
                        the_internal_file_name,
                        the_internal_line_number ),
     ProgramContextList(),
     Pins( UTL_VOID ),
     Site( NO_SITES ),
     Resource( UTL_NULL_RESOURCE ),
     HardwareType( the_hardware_type ),
     Values( the_values )
{
   SetProgramContext();
}

//------------------------------------------------------------------------------
UTL_ErrorInfo::UTL_ErrorInfo()
   : UTL_ErrorInfoBase(),
     ProgramContextList(),
     Pins( UTL_VOID ),
     Site( NO_SITES ),
     Resource( UTL_NULL_RESOURCE ),
     HardwareType( UTL_INVALID_HARDWARE_TYPE ),
     Values()
{
   SetProgramContext();
}

//------------------------------------------------------------------------------
UTL_ErrorInfo::UTL_ErrorInfo( const UTL_ErrorInfo& the_err )
   : UTL_ErrorInfoBase( the_err ),
     ProgramContextList( the_err.ProgramContextList ),
     Pins( the_err.Pins ),
     Site( the_err.Site ),
     Resource( the_err.Resource ),
     HardwareType( the_err.HardwareType ),
     Values( the_err.Values )
{
}

//------------------------------------------------------------------------------
UTL_ErrorInfo& UTL_ErrorInfo::operator=( const UTL_ErrorInfo& the_err )
{
   UTL_ErrorInfoBase::operator=( (UTL_ErrorInfoBase)the_err );
   ProgramContextList = the_err.ProgramContextList;
   Pins = the_err.Pins;
   Site = the_err.Site;
   Resource = the_err.Resource;
   HardwareType = the_err.HardwareType;
   Values = the_err.Values;
   return( *this );
}

//------------------------------------------------------------------------------
UTL_ErrorInfo::~UTL_ErrorInfo()
{
}

//------------------------------------------------------------------------------
// Modifies the pin information. UTL_VOID if pins are unknown.
// NO_SITES if site is unknown. It updates the resource accordingly.
void UTL_ErrorInfo::SetPinInfo( const PinML& the_pins, SITE the_site )
{
   Pins = the_pins;
   Site = the_site;
   if( Pins.GetNumPins() == 1 ) // only 1 pin
   {
      const PinMLIter iter = Pins.Begin();
      if( iter.End() == false )
      {
         const StringS resource_name = ( (PinM)*iter ).GetChannelName( the_site );
         Resource = evX_GetResource( (const char*)resource_name );
      }
      else 
         Resource = UTL_NULL_RESOURCE;
   }
   else Resource = UTL_NULL_RESOURCE;
}

//------------------------------------------------------------------------------
void UTL_ErrorInfo::SetSite( SITE the_site )
{
   Site = the_site;
}


//------------------------------------------------------------------------------
// Produces a multi-line message for display purposes.
std::string UTL_ErrorInfo::GetDisplayMessageString() const
{
   std::string str( GetDisplayMessageLine() );
   char temp_str[UTL_ERR_BUFFER_LENGTH] = "";

   if( HardwareType != UTL_INVALID_HARDWARE_TYPE )
   {
      UTL_RESOURCE_MANAGER_PORTAL* utl_rs_mgr = UTL_RESOURCE_MANAGER_PORTAL::instance();
      const char* hw_name = NULL;
      if( utl_rs_mgr )
         hw_name = utl_rs_mgr->GetHardwareTypeName( HardwareType );
      if( hw_name && hw_name[0] )
         str += STR_HARDWARE + (std::string)hw_name + NEW_LINE;
   }

   if( Pins.GetNumPins() > 0 )
   {
      StringS pinNameTmp = Pins.GetName();
      const char* pin_name = pinNameTmp;
      if( pin_name && pin_name[0] )
      {
         str += STR_PIN + (std::string)pin_name;

         if(( NO_SITES < Site ) && ( Site <= LOADED_SITES ))
         {
            str += COMMA_SPACE + (std::string)STR_SITE;
            if( Site == ACTIVE_SITES )
               str += std::string( "ACTIVE_SITES" );
            else if( Site == LOADED_SITES )
               str += std::string( "LOADED_SITES" );
            else if( Site != MAX_SUPPORTED_SITES )
            {
               sprintf( temp_str, "%d", Site );
               str += (std::string)temp_str;
            }
         }
         
         if( Resource != UTL_NULL_RESOURCE )
         {
            UTL_RESOURCE_MANAGER_PORTAL* utl_rs_mgr = UTL_RESOURCE_MANAGER_PORTAL::instance();
            const char* rs_name = NULL;
            if( utl_rs_mgr )
               rs_name = utl_rs_mgr->GetResourceName( Resource );
            if( rs_name && rs_name[0] )
               str += COMMA_SPACE + (std::string)STR_RESOURCE + rs_name;
         }
         str += NEW_LINE;
      }
   }
   else if(( NO_SITES < Site ) && ( Site <= LOADED_SITES ))
   {
      str += STR_SITE;
      if( Site == ACTIVE_SITES )
         str += std::string( "ACTIVE_SITES" );
      else if( Site == LOADED_SITES )
         str += std::string( "LOADED_SITES" );
      else if( Site != MAX_SUPPORTED_SITES )
      {
         sprintf( temp_str, "%d", Site );
         str += (std::string)temp_str;
      }
      str += NEW_LINE;
   }

   UTL_ErrorValueList::const_iterator list_iter;
   for( list_iter = Values.begin(); list_iter != Values.end(); ++list_iter )
   {
      UTL_ErrorValueInfo ev_info = *list_iter;
      if( ev_info.GetDescription().empty() )
         str += STR_VALUE;
      else
         str += ev_info.GetDescription() + COLON_SPACE;

      // if there is a value then print it, otherwise print the object
      // if both are UTL_VOID the object test will be that as well so that case is
      // still covered
      StringS value_text = ev_info.GetValue().GetText();
      StringS object_text = ev_info.GetObjectValue().GetText();
      if( value_text.Length() > 0 && value_text != "UTL_VOID" )
        str += (const char *)value_text;
      else if ( object_text.Length() > 0)
        str += (const char *)object_text;

      str += NEW_LINE;
   }

   if( ProgramContextList.Empty() == false )
      str += ProgramContextList.GetContextString() + NEW_LINE;

   str += GetDisplayFileLine();
   return str;
}

//------------------------------------------------------------------------------
// Produces a multi-line message for logging into a file.
std::string UTL_ErrorInfo::GetLogMessageString( bool the_ut ) const
{
   char time_str[UTL_ERR_BUFFER_LENGTH] = "";
   std::string str( !the_ut ? GetLogSystemLine( time_str ) : "" );

   if( !the_ut )
   {
      tm t;
      const char* p_name = GetProcessName();
      size_t size = strftime( time_str, UTL_ERR_BUFFER_LENGTH,
                              "%Y%m%d%H%M%S - ", localtime_r( GetTimePtr(), &t ));
      if( size == 0 ) time_str[0] = '\0';
   if( p_name )
      str += ( !the_ut ? COMMA_SPACE : "" ) + (std::string)STR_PROCESS + p_name;
   if( str.empty() == false ) str += NEW_LINE;
   }

   char temp_str[UTL_ERR_BUFFER_LENGTH] = "";

   str += GetLogMessageLine( time_str );

   if( HardwareType != UTL_INVALID_HARDWARE_TYPE )
   {
      UTL_RESOURCE_MANAGER_PORTAL* utl_rs_mgr = UTL_RESOURCE_MANAGER_PORTAL::instance();
      const char* hw_name = NULL;
      if( utl_rs_mgr )
         hw_name = utl_rs_mgr->GetHardwareTypeName( HardwareType );
      if( hw_name && hw_name[0] )
      {
         str += time_str;
         str += STR_HARDWARE + (std::string)hw_name + NEW_LINE;
      }
   }
   else if( Pins.GetNumPins() > 0 )
   {
      std::string pin_name = Pins.GetName().operator const char *();
      if( !pin_name.empty() )
      {
         str += time_str;
         str += STR_PIN + pin_name;

         if(( NO_SITES < Site ) && ( Site <= LOADED_SITES ))
         {
            str += COMMA_SPACE + (std::string)STR_SITE;
            if( Site == ACTIVE_SITES )
               str += std::string( "ACTIVE_SITES" );
            else if( Site == LOADED_SITES )
               str += std::string( "LOADED_SITES" );
            else if( Site != MAX_SUPPORTED_SITES )
            {
               sprintf( temp_str, "%d", Site );
               str += (std::string)temp_str;
            }
         }

         if( Resource != UTL_NULL_RESOURCE )
         {
            UTL_RESOURCE_MANAGER_PORTAL* utl_rs_mgr = UTL_RESOURCE_MANAGER_PORTAL::instance();
            const char* rs_name = NULL;
            if( utl_rs_mgr )
               rs_name = utl_rs_mgr->GetResourceName( Resource );
            if( rs_name && rs_name[0] )
               str += COMMA_SPACE + (std::string)STR_RESOURCE + (std::string)rs_name;
         }
         str += NEW_LINE;
      }
   }
   else if(( NO_SITES < Site ) && ( Site <= LOADED_SITES ))
   {
      str += time_str;
      str += STR_SITE;
      if( Site == ACTIVE_SITES )
         str += std::string( "ACTIVE_SITES" );
      else if( Site == LOADED_SITES )
         str += std::string( "LOADED_SITES" );
      else if( Site != MAX_SUPPORTED_SITES )
      {
         sprintf( temp_str, "%d", Site );
         str += (std::string)temp_str;
      }
      str += NEW_LINE;
   }

   UTL_ErrorValueList::const_iterator list_iter;
   for( list_iter = Values.begin(); list_iter != Values.end(); ++list_iter )
   {
      str += time_str;

      UTL_ErrorValueInfo ev_info = *list_iter;
      if( ev_info.GetDescription().empty() )
         str += STR_VALUE;
      else
         str += ev_info.GetDescription() + COLON_SPACE;

      // if there is a value then print it, otherwise print the object
      // if both are UTL_VOID the object test will be that as well so that case is
      // still covered
      StringS value_text = ev_info.GetValue().GetText();
      StringS object_text = ev_info.GetObjectValue().GetText();
      if( value_text.Length() > 0 && value_text != "UTL_VOID" )
        str += (const char *)value_text;
      else if ( object_text.Length() > 0)
        str += (const char *)object_text;

      str += NEW_LINE;
   }

   str += GetLogDialogAnswerLine( time_str );

   // Program context would be here ????
   if( ProgramContextList.Empty() == false )
   {
      str += time_str;
      str += ProgramContextList.GetContextString() + NEW_LINE;
   }

   if( !the_ut ) str += GetLogFileLine( time_str );
   return str;
}

//------------------------------------------------------------------------------
// Produces a multi-line message for Extended Validaton.
std::string UTL_ErrorInfo::GetExtValidationMessageString( bool the_ut ) const
{
   char time_str[UTL_ERR_BUFFER_LENGTH] = "";
   std::string str ("");

   if( !the_ut )
   {
      tm t;
      const char* p_name = GetProcessName();
      size_t size = strftime( time_str, UTL_ERR_BUFFER_LENGTH,
                              "%Y%m%d%H%M%S - ", localtime_r( GetTimePtr(), &t ));
      if( size == 0 ) time_str[0] = '\0';
      if( p_name )
	  str += (std::string)STR_PROCESS + p_name;
      if( str.empty() == false ) str += NEW_LINE;
   }


   char temp_str[UTL_ERR_BUFFER_LENGTH] = "";

   if (false == LtxUnitTestProgram)
       str += time_str;

   std::string message_string = StripMessageFromNewLineBeginNEnd();
   str += message_string;
   str += NEW_LINE;

   if( HardwareType != UTL_INVALID_HARDWARE_TYPE )
   {
      UTL_RESOURCE_MANAGER_PORTAL* utl_rs_mgr = UTL_RESOURCE_MANAGER_PORTAL::instance();
      const char* hw_name = NULL;
      if( utl_rs_mgr )
         hw_name = utl_rs_mgr->GetHardwareTypeName( HardwareType );
      if( hw_name && hw_name[0] )
      {
         str += time_str;
         str += STR_HARDWARE + (std::string)hw_name + NEW_LINE;
      }
   }

   // Program context would be here ????
   if( ProgramContextList.Empty() == false )
   {
      if (false == LtxUnitTestProgram)
	  str += time_str;
      str += ProgramContextList.GetContextString() + NEW_LINE;
   }

   return str;
}

//------------------------------------------------------------------------------
void UTL_ErrorInfo::ExecuteTestMethodErrorHandler()
{
   if( ProgramContextList.Empty() ) return;

   const EVO_Test* test     = ProgramContextList.GetTest();
   if( test && ( test->GetType() == EV_UTEST ))
      ( (UTL_UTest*)test )->CallExecObjErrorHandler( ProgramContextList.GetBlockNumber(),
                                                     (EVO_FlowNode*)ProgramContextList.GetFlowNodeInstance() );
}

//==============================================================================
// Creates a record in the error log with site and value information.
// If it’s not a dialog or a fatal error, and it occurs at data entry time or
// recursively at run-time, the processing will be deferred until a call to
// UTL_ProcessErrorLog. Otherwise it will be processed immediately.
// Returns UTL_ERR_DIALOG_ANSWER_INVALID if this is not a dialog.
UTL_ERR_DIALOG_ANSWER UTL_ReportError( UTL_ERR_CODE    the_code,
                                       const char*     the_message,
                                       SITE            the_site,
                                       const BasicVar& the_value,
                                       const char*     the_ifile_name,
                                       int             the_iline_number )
{
   UTL_ERR_DIALOG_ANSWER answer = UTL_ERR_DIALOG_ANSWER_INVALID;
   UTL_ErrorLog*  log = UTL_ErrorLog::instance();
   if( log == NULL || log->IsErrorSuppressed() ) return answer;

   LTXC::Cosmos::Mutex::Lock mutex_lock( utl_error_nestable_key );
   UTL_ErrorRecursion countSetup(log);
   UTL_ERR_CODE code = log->RecursiveDialogToFatal( the_code );
   if( log->IsRecursiveTooDeep() == false )
   {
      UTL_ErrorInfo* err = new UTL_ErrorInfo( code,
                                              the_message,
                                              the_site,
                                              the_value,
                                              the_ifile_name,
                                              the_iline_number );
      answer = log->ProcessFromReportError( err );
   }
   return answer;
}


//------------------------------------------------------------------------------
// Creates a record in the error log with optional pin (UTL_VOID), site
// (NO_SITES), and value (UTL_VOID) information.
// If it's not a dialog or a fatal error, and it occurs at data entry time or
// recursively at run-time, the processing will be deferred until a call to
// UTL_ProcessErrorLog. Otherwise it will be processed immediately.
// Returns UTL_ERR_DIALOG_ANSWER_INVALID if this is not a dialog.
UTL_ERR_DIALOG_ANSWER UTL_ReportError( UTL_ERR_CODE    the_code,
                                       const char*     the_message,
                                       const PinML&    the_pins,
                                       SITE            the_site,
                                       const UTL::Object& the_value,
                                       const char*     the_ifile_name,
                                       int             the_iline_number )
{
   UTL_ERR_DIALOG_ANSWER answer = UTL_ERR_DIALOG_ANSWER_INVALID;
   UTL_ErrorLog*  log = UTL_ErrorLog::instance();
   if( log == NULL || log->IsErrorSuppressed()) return answer;

   LTXC::Cosmos::Mutex::Lock mutex_lock( utl_error_nestable_key );
   UTL_ErrorRecursion countSetup(log);
   UTL_ERR_CODE code = log->RecursiveDialogToFatal( the_code );
   if( log->IsRecursiveTooDeep() == false )
   {
      UTL_ErrorInfo* err = new UTL_ErrorInfo( code,
                                              the_message,
                                              the_pins,
                                              the_site,
                                              the_value,
                                              the_ifile_name,
                                              the_iline_number );
      answer = log->ProcessFromReportError( err );
   }
   return answer;
}

UTL_ERR_DIALOG_ANSWER UTL_ReportError( UTL_ERR_CODE    the_code,
                                       const char*     the_message,
                                       const PinML&    the_pins,
                                       SITE            the_site,
                                       const BasicVar& the_value,
                                       const char*     the_ifile_name,
                                       int             the_iline_number )
{
   UTL_ERR_DIALOG_ANSWER answer = UTL_ERR_DIALOG_ANSWER_INVALID;
   UTL_ErrorLog*  log = UTL_ErrorLog::instance();
   if( log == NULL || log->IsErrorSuppressed()) return answer;

   LTXC::Cosmos::Mutex::Lock mutex_lock( utl_error_nestable_key );
   UTL_ErrorRecursion countSetup(log);
   UTL_ERR_CODE code = log->RecursiveDialogToFatal( the_code );
   if( log->IsRecursiveTooDeep() == false )
   {
      UTL_ErrorInfo* err = new UTL_ErrorInfo( code,
                                              the_message,
                                              the_pins,
                                              the_site,
                                              the_value,
                                              the_ifile_name,
                                              the_iline_number );
      answer = log->ProcessFromReportError( err );
   }
   return answer;
}

//------------------------------------------------------------------------------
// Same as previous version except the value is an Object instead of a BasicVar.


//------------------------------------------------------------------------------
// Creates a record in the error log from a pin iterator with an optional
// value (UTL_VOID) information. This is intended for use with drivers where
// an error is identified in a pin iteration and the utl_PinSRec structure is
// accessible from the iterator.
// If it's not a dialog or a fatal error, and it occurs at data entry time or
// recursively at run-time, the processing will be deferred until a call to
// UTL_ProcessErrorLog. Otherwise it will be processed immediately.
// Returns UTL_ERR_DIALOG_ANSWER_INVALID if this is not a dialog.
UTL_ERR_DIALOG_ANSWER UTL_ReportError( UTL_ERR_CODE       the_code,
                                       const char*        the_message,
                                       const utl_PinSRec& the_pin_rec,
                                       const BasicVar&    the_value,
                                       const char*        the_ifile_name,
                                       int                the_iline_number )
{
   UTL_ERR_DIALOG_ANSWER answer = UTL_ERR_DIALOG_ANSWER_INVALID;
   UTL_ErrorLog*  log = UTL_ErrorLog::instance();
   if( log == NULL || log->IsErrorSuppressed()) return answer;

   LTXC::Cosmos::Mutex::Lock mutex_lock( utl_error_nestable_key );
   UTL_ErrorRecursion countSetup(log);
   UTL_ERR_CODE code = log->RecursiveDialogToFatal( the_code );
   if( log->IsRecursiveTooDeep() == false )
   {
      UTL_ErrorInfo* err = new UTL_ErrorInfo( code,
                                              the_message,
                                              the_pin_rec,
                                              the_value,
                                              the_ifile_name,
                                              the_iline_number );
      answer = log->ProcessFromReportError( err );
   }
   return answer;
}
 UTL_ERR_DIALOG_ANSWER UTL_ReportError( UTL_ERR_CODE              code,
                                       const char*               message,
                                       const utl_PinSRec&        pin_rec,
                                       const char*               value1_description,
                                       const                     BasicVar& value1,                                      
                                       const char*               internal_file_name,
                                       int                       internal_line_number )
{
  UTL_ErrorValueList error_list;
  error_list.push_back(UTL_ErrorValueInfo(value1_description, value1));  
  return UTL_ReportError( code, message, pin_rec, error_list, internal_file_name, internal_line_number);
  
}  
//added functions to accept more values 
//Two error values                                       
 UTL_ERR_DIALOG_ANSWER UTL_ReportError( UTL_ERR_CODE              code,
                                       const char*               message,
                                       const utl_PinSRec&        pin_rec,
                                       const char*               value1_description,
                                       const                     BasicVar& value1,
                                       const char*               value2_description,
                                       const                     BasicVar& value2,                                       
                                       const char*               internal_file_name,
                                       int                       internal_line_number )
{
  UTL_ErrorValueList error_list;
  error_list.push_back(UTL_ErrorValueInfo(value1_description, value1));
  if (value2_description) error_list.push_back(UTL_ErrorValueInfo(value2_description, value2));
  
  return UTL_ReportError( code, message, pin_rec, error_list, internal_file_name, internal_line_number);
  
}  
 //Three error values                                      
 UTL_ERR_DIALOG_ANSWER UTL_ReportError( UTL_ERR_CODE              code,
                                       const char*               message,
                                       const utl_PinSRec&        pin_rec,
                                       const char*               value1_description,
                                       const                     BasicVar& value1,
                                       const char*               value2_description,
                                       const                     BasicVar& value2,
                                       const char*               value3_description,
                                       const                     BasicVar& value3,                                       
                                       const char*               internal_file_name,
                                       int                       internal_line_number )
{
  UTL_ErrorValueList error_list;
  error_list.push_back(UTL_ErrorValueInfo(value1_description, value1));
  if (value2_description) error_list.push_back(UTL_ErrorValueInfo(value2_description, value2));
  if (value3_description) error_list.push_back(UTL_ErrorValueInfo(value3_description, value3));
  
  return UTL_ReportError( code, message, pin_rec, error_list, internal_file_name, internal_line_number);

}  
//Four error values                                       
 UTL_ERR_DIALOG_ANSWER UTL_ReportError( UTL_ERR_CODE              code,
                                       const char*               message,
                                       const utl_PinSRec&        pin_rec,
                                       const char*               value1_description,                                       
                                       const                     BasicVar& value1,
                                       const char*               value2_description,
                                       const                     BasicVar& value2,
                                       const char*               value3_description,
                                       const                     BasicVar& value3,
                                       const char*               value4_description,
                                       const                     BasicVar& value4,                                       
                                       const char*               internal_file_name,
                                       int                       internal_line_number )
{
  UTL_ErrorValueList error_list;
  error_list.push_back(UTL_ErrorValueInfo(value1_description, value1));
  if (value2_description) error_list.push_back(UTL_ErrorValueInfo(value2_description, value2));
  if (value3_description) error_list.push_back(UTL_ErrorValueInfo(value3_description, value3));
  if (value4_description) error_list.push_back(UTL_ErrorValueInfo(value4_description, value4));
  
  return UTL_ReportError( code, message, pin_rec, error_list, internal_file_name, internal_line_number);

}  
                                       
                                       
//------------------------------------------------------------------------------
// Creates a record in the error log against a hardware type with an optional
// value (UTL_VOID). This is intended for use with drivers when validating
// against HW types. If it’s not a dialog or a fatal error, and it occurs at
// data entry time or recursively at run-time, the processing will be deferred
// until a call to UTL_ProcessErrorLog. Otherwise it will be processed
// immediately. Returns UTL_ERR_DIALOG_ANSWER_INVALID if this is not a dialog.
UTL_ERR_DIALOG_ANSWER UTL_ReportError( UTL_ERR_CODE    the_code,
                                       const char*     the_message,
                                       int             the_hardware_type,
                                       const BasicVar& the_value,
                                       const char*     the_ifile_name,
                                       int             the_iline_number )
{
   UTL_ERR_DIALOG_ANSWER answer = UTL_ERR_DIALOG_ANSWER_INVALID;
   UTL_ErrorLog*  log = UTL_ErrorLog::instance();
   if( log == NULL ) return answer;

   LTXC::Cosmos::Mutex::Lock mutex_lock( utl_error_nestable_key );
   UTL_ErrorRecursion countSetup(log);
   UTL_ERR_CODE code = log->RecursiveDialogToFatal( the_code );
   if( log->IsRecursiveTooDeep() == false )
   {
      UTL_ErrorInfo* err = new UTL_ErrorInfo( code,
                                              the_message,
                                              the_hardware_type,
                                              the_value,
                                              the_ifile_name,
                                              the_iline_number );
      answer = log->ProcessFromReportError( err );
   }
   return answer;
}

//added functions to accept more values 
UTL_ERR_DIALOG_ANSWER UTL_ReportError( UTL_ERR_CODE              code,
                                       const char*               message,
                                       int                       hardware_type,
                                       const char*               value1_description,                                       
                                       const                     BasicVar& value1,
                                       const char*               internal_file_name,
                                       int                       internal_line_number )
                                       
{
  UTL_ErrorValueList error_list;
  error_list.push_back(UTL_ErrorValueInfo(value1_description, value1));
  return UTL_ReportError( code, message, hardware_type, error_list, internal_file_name, internal_line_number);
}   
//Two error values                                       
UTL_ERR_DIALOG_ANSWER UTL_ReportError( UTL_ERR_CODE              code,
                                       const char*               message,
                                       int                       hardware_type,
                                       const char*               value1_description,                                       
                                       const                     BasicVar& value1,
                                       const char*               value2_description,
                                       const                     BasicVar& value2,
                                       const char*               internal_file_name,
                                       int                       internal_line_number )
                                       
{
  UTL_ErrorValueList error_list;
  error_list.push_back(UTL_ErrorValueInfo(value1_description, value1));
  if (value2_description) error_list.push_back(UTL_ErrorValueInfo(value2_description, value2));
  
  return UTL_ReportError( code, message, hardware_type, error_list, internal_file_name, internal_line_number);
}   
 //Three error values                                                                         
UTL_ERR_DIALOG_ANSWER UTL_ReportError( UTL_ERR_CODE              code,
                                       const char*               message,
                                       int                       hardware_type,
                                       const char*               value1_description,                                       
                                       const                     BasicVar& value1,
                                       const char*               value2_description,
                                       const                     BasicVar& value2,
                                       const char*               value3_description,
                                       const                     BasicVar& value3,
                                       const char*               internal_file_name,
                                       int                       internal_line_number )
{
  UTL_ErrorValueList error_list;
  error_list.push_back(UTL_ErrorValueInfo(value1_description, value1));
  if (value2_description) error_list.push_back(UTL_ErrorValueInfo(value2_description, value2));
  if (value3_description) error_list.push_back(UTL_ErrorValueInfo(value3_description, value3));
  
  return UTL_ReportError( code, message, hardware_type, error_list, internal_file_name, internal_line_number);
}
 //Four error values                                      
 UTL_ERR_DIALOG_ANSWER UTL_ReportError( UTL_ERR_CODE              code,
                                       const char*               message,
                                       int                       hardware_type,
                                       const char*               value1_description,                                       
                                       const                     BasicVar& value1,
                                       const char*               value2_description,
                                       const                     BasicVar& value2,
                                       const char*               value3_description,
                                       const                     BasicVar& value3,
                                       const char*               value4_description,
                                       const                     BasicVar& value4,
                                       const char*               internal_file_name,
                                       int                       internal_line_number )
{
  UTL_ErrorValueList error_list;
  error_list.push_back(UTL_ErrorValueInfo(value1_description, value1));
  if (value2_description) error_list.push_back(UTL_ErrorValueInfo(value2_description, value2));
  if (value3_description) error_list.push_back(UTL_ErrorValueInfo(value3_description, value3));
  if (value4_description) error_list.push_back(UTL_ErrorValueInfo(value4_description, value4));
  
  return UTL_ReportError( code, message, hardware_type, error_list, internal_file_name, internal_line_number);
}                                             

//------------------------------------------------------------------------------
// Creates a record in the error log with site (can be NO_SITES), and values. If
// it’s not a dialog or a fatal error, and it occurs at data entry time or
// recursively at run-time, the processing will be deferred until a call to
// UTL_ProcessErrorLog. Otherwise it will be processed immediately. Returns
// UTL_ERR_DIALOG_ANSWER_INVALID if this is not a dialog. 
UTL_ERR_DIALOG_ANSWER UTL_ReportError( UTL_ERR_CODE              the_code,
                                       const char*               the_message,
                                       SITE                      the_site,
                                       const UTL_ErrorValueList& the_values,
                                       const char*               the_ifile_name,
                                       int                       the_iline_number )
{
   UTL_ERR_DIALOG_ANSWER answer = UTL_ERR_DIALOG_ANSWER_INVALID;
   UTL_ErrorLog*  log = UTL_ErrorLog::instance();
   if( log == NULL || log->IsErrorSuppressed() ) return answer;

   LTXC::Cosmos::Mutex::Lock mutex_lock( utl_error_nestable_key );
   UTL_ErrorRecursion countSetup(log);
   UTL_ERR_CODE code = log->RecursiveDialogToFatal( the_code );
   if( log->IsRecursiveTooDeep() == false )
   {
      UTL_ErrorInfo* err = new UTL_ErrorInfo( code,
                                              the_message,
                                              the_site,
                                              the_values,
                                              the_ifile_name,
                                              the_iline_number );
      answer = log->ProcessFromReportError( err );
   }
   return answer;
}

//------------------------------------------------------------------------------
// Creates a record in the error log with optional pin (UTL_VOID), site
// (NO_SITES), and values. If it’s not a dialog or a fatal error, and it occurs
// at data entry time or recursively at run-time, the processing will be
// deferred until a call to UTL_ProcessErrorLog. Otherwise it will be processed
// immediately. Returns UTL_ERR_DIALOG_ANSWER_INVALID if this is not a dialog.
UTL_ERR_DIALOG_ANSWER UTL_ReportError( UTL_ERR_CODE              the_code,
                                       const char*               the_message,
                                       const PinML&              the_pins,
                                       SITE                      the_site,
                                       const UTL_ErrorValueList& the_values,
                                       const char*               the_ifile_name,
                                       int                       the_iline_number )
{
   UTL_ERR_DIALOG_ANSWER answer = UTL_ERR_DIALOG_ANSWER_INVALID;
   UTL_ErrorLog*  log = UTL_ErrorLog::instance();
   if( log == NULL || log->IsErrorSuppressed()) return answer;

   LTXC::Cosmos::Mutex::Lock mutex_lock( utl_error_nestable_key );
   UTL_ErrorRecursion countSetup(log);
   UTL_ERR_CODE code = log->RecursiveDialogToFatal( the_code );
   if( log->IsRecursiveTooDeep() == false )
   {
      UTL_ErrorInfo* err = new UTL_ErrorInfo( code,
                                              the_message,
                                              the_pins,
                                              the_site,
                                              the_values,
                                              the_ifile_name,
                                              the_iline_number );
      answer = log->ProcessFromReportError( err );
   }
   return answer;
}

//------------------------------------------------------------------------------
// Creates a record in the error log from a pin iterator with an array of
// values. This is intended for use with drivers where an error is identified in
// a pin iteration and the utl_PinSRec structure is accessible from the
// iterator. If it’s not a dialog or a fatal error, and it occurs at data entry
// time or recursively at run-time, the processing will be deferred until a call
// to UTL_ProcessErrorLog. Otherwise it will be processed immediately. Returns
// UTL_ERR_DIALOG_ANSWER_INVALID if this is not a dialog. 
UTL_ERR_DIALOG_ANSWER UTL_ReportError( UTL_ERR_CODE              the_code,
                                       const char*               the_message,
                                       const utl_PinSRec&        the_pin_rec,
                                       const UTL_ErrorValueList& the_values,
                                       const char*               the_ifile_name,
                                       int                       the_iline_number )
{
   UTL_ERR_DIALOG_ANSWER answer = UTL_ERR_DIALOG_ANSWER_INVALID;
   UTL_ErrorLog*  log = UTL_ErrorLog::instance();
   if( log == NULL || log->IsErrorSuppressed()) return answer;

   LTXC::Cosmos::Mutex::Lock mutex_lock( utl_error_nestable_key );
   UTL_ErrorRecursion countSetup(log);
   UTL_ERR_CODE code = log->RecursiveDialogToFatal( the_code );
   if( log->IsRecursiveTooDeep() == false )
   {
      UTL_ErrorInfo* err = new UTL_ErrorInfo( code,
                                              the_message,
                                              the_pin_rec,
                                              the_values,
                                              the_ifile_name,
                                              the_iline_number );
      answer = log->ProcessFromReportError( err );
   }
   return answer;
}

//------------------------------------------------------------------------------
// Creates a record in the error log against a hardware type with an array of
// values. This is intended for use with drivers when validating against HW
// types. If it’s not a dialog or a fatal error, and it occurs at data entry
// time or recursively at run-time, the processing will be deferred until a call
// to UTL_ProcessErrorLog. Otherwise it will be processed immediately. Returns
// UTL_ERR_DIALOG_ANSWER_INVALID if this is not a dialog. 
UTL_ERR_DIALOG_ANSWER UTL_ReportError( UTL_ERR_CODE              the_code,
                                       const char*               the_message,
                                       int                       the_hardware_type,
                                       const UTL_ErrorValueList& the_values,
                                       const char*               the_ifile_name,
                                       int                       the_iline_number )
{
   UTL_ERR_DIALOG_ANSWER answer = UTL_ERR_DIALOG_ANSWER_INVALID;
   UTL_ErrorLog*  log = UTL_ErrorLog::instance();
   if( log == NULL || log->IsErrorSuppressed()) return answer;

   LTXC::Cosmos::Mutex::Lock mutex_lock( utl_error_nestable_key );
   UTL_ErrorRecursion countSetup(log);
   UTL_ERR_CODE code = log->RecursiveDialogToFatal( the_code );
   if( log->IsRecursiveTooDeep() == false )
   {
      UTL_ErrorInfo* err = new UTL_ErrorInfo( code,
                                              the_message,
                                              the_hardware_type,
                                              the_values,
                                              the_ifile_name,
                                              the_iline_number );
      answer = log->ProcessFromReportError( err );
   }
   return answer;
}

//------------------------------------------------------------------------------
// Creates an error record for messages originating from tr_error_handler.  If
// it's not a dialog or a fatal error, and it occurs at data entry time or
// recursively at run-time, the processing will be deferred until a call to
// UTL_ProcessErrorLog.  Otherwise it will be processed immediately.  Return
// UTL_ERR_DIALOG_ANSWER_INVALID if this is not a dialog.
UTL_ERR_DIALOG_ANSWER UTL_ReportError( UTL_ERR_CODE the_code,
                                       const char*  the_message,
                                       statement_id the_statement,
                                       const char*  the_file_name,
                                       int          the_line_number )
{
   UTL_ERR_DIALOG_ANSWER answer = UTL_ERR_DIALOG_ANSWER_INVALID;
   UTL_ErrorLog*  log = UTL_ErrorLog::instance();
   if( log == NULL || log->IsErrorSuppressed()) return answer;

   LTXC::Cosmos::Mutex::Lock mutex_lock( utl_error_nestable_key );
   UTL_ErrorRecursion countSetup(log);
   UTL_ERR_CODE code = log->RecursiveDialogToFatal( the_code );
   if( log->IsRecursiveTooDeep() == false )
   {
      UTL_ErrorInfoBase* err = new UTL_ErrorInfo( code,
                                                  the_message,
                                                  the_statement,
                                                  the_file_name,
                                                  the_line_number );
      answer = log->ProcessFromReportError( err );
   }
   return answer;
}

void UTL_ReportFatalError(const char* message)
{
	UTL_ReportError (UTL_ERR_INTERNAL, message, 
						NO_SITES, UTL_VOID, __FILE__, __LINE__);
}

void UTL_ReportCriticalError(const char* message)
{
	UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, message, 
						NO_SITES, UTL_VOID, __FILE__, __LINE__);
}

void UTL_ReportWarning(const char* message)
{
	UTL_ReportError (UTL_ERR_GENERIC_WARNING, message, 
						NO_SITES, UTL_VOID, __FILE__, __LINE__);
}

void UTL_ReportExtValidationError(const char *message)
{
    bool mode = EV_CURTP->GetExtendedValidationMode();
    if (false == mode) return;

    static std::ostream *outputp = &std::cout;
    FILE *sfile = get_execfp(IO_EXTVALIDATION);
    LTXC::Cosmos::Socket *temp_sock = NULL;
    if (sfile != NULL) {
	temp_sock = new LTXC::Cosmos::Socket(fileno(sfile));
	if (temp_sock != NULL)
	    outputp = temp_sock;
    }
    std::ostream &output = *outputp;

    // Create a UTL_ErrorInfo object. This object will grab info from runtime to output.
    UTL_ErrorInfoBase* err = new UTL_ErrorInfo( UTL_ERR_INTERNAL, message, NO_SITES, UTL_VOID, __FILE__, __LINE__ );
    std::string err_str = err->GetExtValidationMessageString(false);
    output << "Extended Validation Error:" << endl;
    output << err_str << endl;

    if (true ==  LtxUnitTestProgram) {
	UTL_ErrorLog*  log = UTL_ErrorLog::instance();
	log->AddError(err);
	if (NULL != log)  log->ProcessExtendedValidation();
    }

    if (temp_sock != NULL)
	delete temp_sock;
}

void UTL_ReportExtValidationWarning(const char *message)
{
    bool mode = EV_CURTP->GetExtendedValidationMode();
    if (false == mode) return;

    static std::ostream *outputp = &std::cout;
    FILE *sfile = get_execfp(IO_EXTVALIDATION);
    LTXC::Cosmos::Socket *temp_sock = NULL;
    if (sfile != NULL) {
	temp_sock = new LTXC::Cosmos::Socket(fileno(sfile));
	if (temp_sock != NULL)
	    outputp = temp_sock;
    }	
    std::ostream &output = *outputp;

    // Create a UTL_ErrorInfo object. This object will grab info from runtime to output.
    UTL_ErrorInfoBase* err = new UTL_ErrorInfo( UTL_ERR_INTERNAL, message, NO_SITES, UTL_VOID, __FILE__, __LINE__ );
    std::string err_str = err->GetExtValidationMessageString(false);
    output << "Extended Validation Warning:" << endl;
    output << err_str << endl;

    if(true ==  LtxUnitTestProgram) {
	UTL_ErrorLog*  log = UTL_ErrorLog::instance();
	log->AddError(err);
	if (NULL != log)  log->ProcessExtendedValidation();
    }

    if (temp_sock != NULL)
	delete temp_sock;
}

// LOCAL FUNCTION **************************************************************

bool isErrorToolRunning( SOCK_IPC* the_socket )
{
    // errorTool is deprecated as of the miu project
   if( the_socket == NULL ) // no socket, can't ask nicif
      return false;
   if( tr_sp == NULL ) // no tr_sp, hence no error tool
      return false;

    static bool is_up = 0;
    // Only really do this function one time
    if ( is_up )
        return TRUE;

    LockFd lock(the_socket);

#if PHASE_EXEC_LIB
   static bool first_time = true;
   static int  retry      = 10;
   if( ev_i_am_evtc || ev_i_am_evrt || ev_i_am_utlrt )
   {
      static pthread_t prev_thread = pthread_self();
      if( !pthread_equal( prev_thread, pthread_self() ))
      {
         prev_thread = pthread_self();
         first_time  = true;
         retry       = 10;
      }
   }
#else
   static int first_time = false;
   static int retry      = 1;
#endif

   STS     sts;
   LWORD   status = 0;
   IPC_MSG msg;
   int     head = tr_sp->test_head + 1;
   for( int ii = 0; ii < retry; ii++ )
   {
      msg.write_cmd( the_socket, DEV_EVXIO, EVXIO_ETOOL_UP, head, DSP_OK, sts );
      if( !sts.ok() )
      {
         cout << "Error in writing message to nicif socket in "
              << "isErrorToolRunning(): " << sts.msg() << endl;
         if( first_time )
         {
            first_time = false;
            retry      = 1; // stop, don't retry
         }
         return false;
      }
      sts.clear();
      msg.read_reply_msg( status, sts );
      if( !sts.ok() )
      {
         cout << "Error in reading message from nicif socket in "
              << "isErrorToolRunning(): " << sts.msg() << endl;
         if( first_time )
         {
            first_time = false;
            retry      = 1; // stop, don't retry
         }
         return false;
      }
      sts.clear();
      msg.close_read( sts );
      if( status != STS_OK )
      {
         if( first_time )
            sleep( 1 );
         else
            return false;
      }
      else 
      {
         if( first_time )
         {
            first_time = false;
            retry = 1;
         }
	is_up = TRUE;
         return true;
      }
   }
   return false;
}

//------------------------------------------------------------------------------
#if defined(PHASE_EXEC_LIB)
extern gui_error_router* error_router;   // error blue wire

int blue_wire( UTL_ERR_SEVERITY severity )
{
   if(( ev_i_am_evtc || ev_i_am_evrt || ev_i_am_utlrt ) &&
      error_router && error_router->active() )
   {
      if( severity <= UTL_ERR_ADVISORY )
      {
         return 1; // we can do it
      }
   }
   return 0;
}

//------------------------------------------------------------------------------
void gui_blue_wire_string ( const char* error_message )
{
   if(( ev_i_am_evtc || ev_i_am_evrt || ev_i_am_utlrt ) &&
      error_router && error_router->active() )
   {
      error_router->push_error ( error_message );
   }
}
#endif

//------------------------------------------------------------------------------
void ComposeNSendMessage( UTL_ErrorInfoBase* the_err, SOCK_IPC* the_socket )
{
   if( the_err == NULL )
      return;
   if( tr_sp == NULL )
      return;

   std::unique_lock<std::mutex> error_mutex( error_handler_mutex );

#if defined(PHASE_EXEC_LIB)
   if( blue_wire( the_err->GetSeverity() ))
   {
      gui_blue_wire_string( the_err->GetMessage() );
      return;
   }
#endif

   char tb[32];
   struct msgrec msg;
   memset( &msg, 0, sizeof( msg ));
   msg.u.mtype = USER_TYPE;
   tr_strncpy( msg.u.urec.toolname, the_err->GetProcessName(), TOOLBUF );
   tr_strncpy( msg.u.urec.timestamp, ctime_r( the_err->GetTimePtr(), tb ), TIMEBUF );

   strncpy( msg.error_msg, the_err->GetDisplayMessage(), MSGBUF );
   msg.error_msg[MSGBUF-1] = '\0';
   msg.u.urec.error_msg_size = strlen( msg.error_msg ) + 1;

   msg.u.urec.severity = the_err->GetSeverity();

   tr_strncpy( msg.u.urec.module, the_err->GetStatementName(), TOOLBUF );

//   msg.u.urec.error_type; //????

   msg.u.urec.lineno = the_err->GetLineNumber();

   tr_strncpy( msg.sccs, the_err->GetFileName(), SCCSBUF );
   msg.u.urec.sccs_size = strlen( msg.sccs ) + 1;

   STS sts;
   nicif_error_msg.write_msg( the_socket, DEV_ERROR_TOOL, MTP_ERROR,
                              tr_sp->test_head + 1, STS_OK, sts );
   if( !sts.ok() )
      cout << "Error in UTL_ErrorLog::DisplayNSaveLog: " << sts.msg() << endl;

   nicif_error_msg.write_data( &msg.u, sizeof( msg.u ), sts );
   if( !sts.ok() )
      cout << "Error in UTL_ErrorLog::DisplayNSaveLog: " << sts.msg() << endl;

   nicif_error_msg.write_data( msg.error_msg, msg.u.urec.error_msg_size, sts );
   if( !sts.ok() )
      cout << "Error in UTL_ErrorLog::DisplayNSaveLog: " << sts.msg() << endl;

   nicif_error_msg.write_data( msg.sccs, msg.u.urec.sccs_size, sts );
   if( !sts.ok() )
      cout << "Error in UTL_ErrorLog::DisplayNSaveLog: " << sts.msg() << endl;

   nicif_error_msg.close_write( sts );
   if( !sts.ok() )
      cout << "Error in UTL_ErrorLog::DisplayNSaveLog: " << sts.msg() << endl;
}

//------------------------------------------------------------------------------
UTL_ERR_DIALOG_ANSWER GetReturnMessage( UTL_ErrorInfoBase* the_err,
                                        SOCK_IPC*          the_socket )
{
   UTL_ERR_DIALOG_ANSWER ans = UTL_ERR_DIALOG_ANSWER_INVALID;
   if( the_err == NULL )
      return ans;
   the_err->SetDialogAnswer( ans );

   struct err_recv_rec rtnmsg;
   rtnmsg.mtype       = 0;
   rtnmsg.button_type = 0;
   rtnmsg.mtext[0]    = 0;

   UTL_ERR_SEVERITY severity = the_err->GetSeverity();
   if(( severity != UTL_ERR_ADVISORY )) 
   {
      LTXC::WaitingOnErrorResponse a; // flag the fact that we are stuck here
      STS sts;
      DSP_HDR hdr;

      nicif_error_msg.read_msg( the_socket, hdr, sts );
      if( !sts.ok() )
         cout << "Error in UTL_ErrorLog::GetReturnMessage: " << sts.msg() 
              << endl;

      nicif_error_msg.read_data( &rtnmsg, sizeof( rtnmsg ), sts );
      if( !sts.ok() )
         cout << "Error in UTL_ErrorLog::GetReturnMessage: " << sts.msg() 
              << endl;

      nicif_error_msg.close_read( sts );
      if( !sts.ok() )
         cout << "Error in UTL_ErrorLog::GetReturnMessage: " << sts.msg() 
              << endl;

      if( rtnmsg.mtype == BAD_QUEUE_TYPE ) // ErrorTool is killed
      {
      }
      else if( rtnmsg.mtype == ABORT_TYPE )
      {
         the_err->SetSeverity( UTL_ERR_FATAL );
      }
      else if( rtnmsg.mtype == NON_RETURN_COMMAND )
      {
         switch( rtnmsg.mtext[0] )
         {
            case ev_nrc_UserStackTraceback:
               ev_BaseWhereStack::DumpUserTraceback( stdout );
               break;
            case ev_nrc_UserStackTracebackPlus:
               ev_BaseWhereStack::DumpUserTraceback( stdout, ev_True );
               break;
            default:
               cout << "Unrecognized command in error handling! "
                    << "rtnmsg.mtext[0]=" << (int)rtnmsg.mtext[0]
                    << " (" << EV_NS( __FILE__ ) << ", " << __LINE__ << ")"
                    << endl;
               break;
         }
      }
   }

    if( rtnmsg.button_type == RESET_BUTTON )
    {
        ans = UTL_ERR_DIALOG_ANSWER_RESET;
        the_err->SetDialogAnswer( ans );
    }
    else if( severity == UTL_ERR_DIALOG_YES_NO )
    {
      if( rtnmsg.button_type == NO_BUTTON )       // no
         ans = UTL_ERR_DIALOG_ANSWER_NO;
      else if( rtnmsg.button_type == YES_BUTTON )  // yes
         ans = UTL_ERR_DIALOG_ANSWER_YES;
      the_err->SetDialogAnswer( ans );
   }
   else if ( severity == UTL_ERR_DIALOG_OK )
   {
     ans = UTL_ERR_DIALOG_ANSWER_YES;
     the_err->SetDialogAnswer( ans );
   }
   return ans;
}

// CLASS IMPLEMENTATION ********************************************************
bool UTL_ErrorInfo::HasTestMethodContext() const
{
   if( ProgramContextList.GetTest() != NULL ) return true;
   return false;
}

//------------------------------------------------------------------------------
bool UTL_ErrorInfo::ContainContext() const
{
   if( ProgramContextList.Empty() ) return false;

   ObjectSL* context = UTL_ErrorLogIter::GetContext();
   if( context == NULL ) return false;

   if( context->Empty() ) return false;

   for( ObjectSLIter iter = context->Begin(); !iter.End(); ++iter )
   {
      UTL::Object obj = *iter;
      if( obj.Valid() && ( ProgramContextList.FindSymbol( obj ) == false ))
         return false;
   }
   return true;
}

//------------------------------------------------------------------------------
void UTL_ErrorInfo::SetProgramContext()
{
   ContextStackIterator iter;
   for( BaseSymbol* node = iter.startLoop(); node; node = iter.nextEntry() )
   {
      ProgramContextList.AppendSymbol( node );
   }
}

//------------------------------------------------------------------------------
void UTL_ErrorInfoBase::SetProgramContext()
{
   char                 temp_str[UTL_ERR_BUFFER_LENGTH] = "";
   ErrorBody            errorBody( temp_str, sizeof( temp_str ));
   ContextStackIterator iter;
   for( BaseSymbol* node = iter.startLoop(); node; node = iter.nextEntry() )
   {
      node->getObjectDescription( errorBody );
   }

   ProgramContext = temp_str;
}

//------------------------------------------------------------------------------
void UTL_ErrorInfoBase::SetProcessName()
{
   ProcessName = tr_program_name ? tr_program_name : "";
}

//------------------------------------------------------------------------------
UTL_ERR_SEVERITY UTL_ErrorInfoBase::ObtainSeverity( UTL_ERR_CODE  the_code )
{
   if( the_code == UTL_ERR_XLEGACY_CRITICAL )
      if( MTP_Client::GetSessionType() == EVX_UNISON_SESSION_TYPE )
         return UTL_ERR_CRITICAL;
      else
         return UTL_ERR_WARNING;

   switch( the_code )
   {
      case UTL_ERR_GENERIC_ADVISORY:
         return UTL_ERR_ADVISORY;

      case UTL_ERR_GENERIC_WARNING:
//      case UTL_ERR_XLEGACY_CRITICAL:
         return UTL_ERR_WARNING;

      case UTL_ERR_GENERIC_CRITICAL:
      case UTL_ERR_INVALID_PIN:
      case UTL_ERR_INVALID_SITE:
      case UTL_ERR_INVALID_PARAMETER:
      case UTL_ERR_INVALID_OBJECT:
      case UTL_ERR_INVALID_CONTEXT:
      case UTL_ERR_INVALID_NAME:
      case UTL_ERR_INVALID_SETUP:
      case UTL_ERR_PARAMETER_OUT_OF_RANGE:
      case UTL_ERR_OBJECT_NOT_FOUND:
      case UTL_ERR_TYPE_MISMATCH:
      case UTL_ERR_TYPE_CHANGE:
      case UTL_ERR_DELETE_NOT_ALLOWED:
      case UTL_ERR_CHANGE_NOT_ALLOWED:
      case UTL_ERR_RESOURCE_UNAVAILABLE:
      case UTL_ERR_INSUFFICIENT_DATA:
      case UTL_ERR_INSUFFICIENT_CRITICAL_MEMORY:
         return UTL_ERR_CRITICAL;

      case UTL_ERR_RECURSIVE_ERROR_HANDLER:
      case UTL_ERR_INTERNAL:
      case UTL_ERR_INSUFFICIENT_FATAL_MEMORY:
         return UTL_ERR_FATAL;

      case UTL_ERR_GENERIC_YES_NO_DIALOG:
         return UTL_ERR_DIALOG_YES_NO;

      case UTL_ERR_GENERIC_OK_DIALOG:
         return UTL_ERR_DIALOG_OK;

      default:
         break;
   }
   return UTL_ERR_INVALID;
}

//------------------------------------------------------------------------------
std::string UTL_ErrorLog::GetFileName()
{
   if( !Filename.empty() ) return Filename;

   if( LtxUnitTestProgram )
   {
      if( tr_program_name && tr_program_name[0] )
      {
         Filename = tr_program_name;
         std::string::size_type at_dot = Filename.find_last_of( '.' );
         if( at_dot != std::string::npos )
            Filename.replace( Filename.begin() + at_dot, Filename.end(), ".err" );
         else
            Filename += ".err";
      }
      else Filename = UTL_ERR_LOG_FILENAME;
      return Filename;
   }

   const char* ltxhome = getenv( "LTXHOME" );
   const char* ltxtester = getenv( "LTX_TESTER" );
   if( ltxhome && ltxhome[0] && ltxtester && ltxtester[0] )
      Filename = ( ltxhome + std::string( "/testers/" ) + ltxtester +
                   std::string( "/log/" ) + UTL_ERR_LOG_FILENAME );
   else Filename = UTL_ERR_LOG_FILENAME;
   return Filename;
}

//------------------------------------------------------------------------------
int UTL_ErrorLog::GetOperationMode()
{
   if( OperationMode > 0 ) return OperationMode;

   EVX_OPERATION_MODE mode = INVALID_OPERATION_MODE;

   if( tr_sp == NULL ) return mode;

   STS sts;
   SOCK_IPC* socket = MTP_Client::GetSocket( eNicif, sts );
   if( !sts.ok() )
   {
      cout << "Error in UTL_ErrorLog::GetOperationMode get nicif socket: "
           << sts.msg() << endl;
      return mode;
   }

   NICIF_CLIENT nicif( socket, tr_sp->test_head + 1, sts );
   if( !sts.ok() )
   {
      cout << "Error in UTL_ErrorLog::GetOperationMode setup NICIF_CLIENT: "
           << sts.msg() << endl;
      return mode;
   }

   nicif.get_operation_mode( mode, sts );
   if( !sts.ok() )
      cout << "Error in UTL_ErrorLog::GetOperationMode: " << sts.msg() << endl;

   OperationMode = mode;

   return OperationMode;
}

//------------------------------------------------------------------------------
UTL_ERR_DIALOG_ANSWER UTL_ErrorLog::DisplayNSaveLog( UTL_ERR_SEVERITY& the_severity )
{
   // figuring out whether error tool is up
   STS sts;
   SOCK_IPC* socket = MTP_Client::GetSocket( eNicif, sts );
   if(!sts.ok() || isErrorToolRunning(socket) == false)
      return DisplayNSaveLogStdout( the_severity );

   ofstream fout( GetFileName().c_str(), ios::app | ios::out );

   if( Header.empty() == false )
   {
      cout << Header.c_str() << endl;
      if( fout.is_open() && !( LtxUnitTestProgram && !UnitTestLearnMode ))
         fout << Header.c_str() << endl;
   }

   UTL_ERR_DIALOG_ANSWER ans = UTL_ERR_DIALOG_ANSWER_INVALID;
   for( std::list<UTL_ErrorInfoBase*>::iterator list_iter = ErrorList.begin();
        list_iter != ErrorList.end(); ++list_iter )
   {
      UTL_ErrorInfoBase* err = *list_iter;
      if( err )
      {
         if(( the_severity != UTL_ERR_CRITICAL ) &&
            ( the_severity != UTL_ERR_FATAL ))
            the_severity = err->GetSeverity();

         if( fout.is_open() && !( LtxUnitTestProgram && !UnitTestLearnMode ))
         {
            fout << err->GetLogMessageString( UnitTestLearnMode ).c_str();
            fout.flush();
         }

         if (!utlrt_children_killed()) 
         {
             LockFd lock(socket);

             ComposeNSendMessage( err, socket );
             ans = GetReturnMessage( err, socket );
         }

         if( LtxUnitTestProgram && !UnitTestLearnMode )
            ++UnitTestErrorNum;
      }
   }
   if( fout ) fout.close();
   return ans;
}

//------------------------------------------------------------------------------
UTL_ERR_DIALOG_ANSWER UTL_ErrorLog::ProcessFromReportError( UTL_ErrorInfoBase* the_err )
{
   if( the_err == NULL ) return UTL_ERR_DIALOG_ANSWER_INVALID;

   bool done = AddError( the_err );

   UTL_ERR_SEVERITY severity = the_err->GetSeverity();
   // SPR130102
   // Errors are always processed - tools (such as GDT) that need to process their errors 
   // separately should install a custom error handler before calling into utlrt and clear 
   // it after the call is complete.

   // if it's recursive, we want to just return. don't do anything else.
    int recursive = GetRecursive();
    if ( ( tr_sw_test_program || LtxUnitTestProgram ) &&
        !LtxUseExceptionsInUnitTest &&
         ( severity == UTL_ERR_CRITICAL ) )
        the_err->SetSeverity( UTL_ERR_WARNING );
    if ( recursive == 1 )
    {                                                                  // when this error causes the process to occur, it should be on the
        // list of error, so force it if it isn't.
        if ( !done )
            ForceAddError( the_err );
        return ProcessErrorLog( UTL_ERR_PROCESS_CONTEXT_ALL );
    }
    else if ( ( recursive > 1 ) && (( severity == UTL_ERR_FATAL ) ||
                                    ( severity == UTL_ERR_DIALOG_YES_NO )) )
    {                                                                  // recursive and ( fatal or dialog )
        the_err->SetSeverity( UTL_ERR_FATAL );
        return ProcessErrorLog( UTL_ERR_PROCESS_CONTEXT_NONE );
    }

   return UTL_ERR_DIALOG_ANSWER_INVALID;
}

//------------------------------------------------------------------------------
// Intended for calling by both UTL_ReportError and UTL_ProcessErrorLog.
UTL_ERR_DIALOG_ANSWER UTL_ErrorLog::ProcessErrorLog( UTL_ERR_PROCESS_CONTEXT the_context )
{
   ErrorHandlerFlag = true;
   switch( the_context )
   {
      case UTL_ERR_PROCESS_CONTEXT_CURRENT:
      {
         std::list<UTL_ErrorInfoBase*>::reverse_iterator rlist_iter = ErrorList.rbegin();
         UTL_ErrorInfoBase* err = *rlist_iter;
         if( err )
            err->ExecuteTestMethodErrorHandler();
         break;
      }

      case UTL_ERR_PROCESS_CONTEXT_GLOBAL:
      {
         if (GetErrorNum() > 0 && !utl_program_error_handler_stack.empty())
         {
            void (*utl_program_error_handler)() = utl_program_error_handler_stack.top();
            if (utl_program_error_handler != NULL)
               (*utl_program_error_handler)();
         }
         break;
      }

      case UTL_ERR_PROCESS_CONTEXT_ALL:
      {  // will be the list of context that has test object
         std::list<UTL_ProgramContext*> pc_list;

         // creating list of context
         for( std::list<UTL_ErrorInfoBase*>::reverse_iterator r_iter = ErrorList.rbegin();
              r_iter != ErrorList.rend(); ++r_iter )
         {
            UTL_ErrorInfoBase* err = *r_iter;
            if( err && ( err->HasTestMethodContext() ))
            {
               UTL_ErrorInfo* utlerr = (UTL_ErrorInfo*)err;
               UTL_ProgramContext* pc = new UTL_ProgramContext( utlerr->GetProgramContextList() );
               pc_list.push_back( pc );
            }
         }

         // traverse the list of context, also check that the log isn't empty
         for( std::list<UTL_ProgramContext*>::iterator iter = pc_list.begin();
              ( GetErrorNum() > 0 ) && ( iter != pc_list.end() ); ++iter )
         {
            UTL_ProgramContext* pc   = *iter;
            const EVO_Test*     test = ( pc ? pc->GetTest() : NULL );
            if( test && ( test->GetType() == EV_UTEST ))
               ( (UTL_UTest*)test )->CallExecObjErrorHandler( pc->GetBlockNumber(),
                                                              (EVO_FlowNode*)pc->GetFlowNodeInstance() );
         }

         for( std::list<UTL_ProgramContext*>::iterator iter = pc_list.begin();
              iter != pc_list.end(); ++iter )
         {
            UTL_ProgramContext* pc = *iter;
            if( pc )
            {
               delete pc;
               pc = NULL;
            }
         }
         pc_list.clear();

         if (GetErrorNum() > 0 && !utl_program_error_handler_stack.empty())
         {
            void (*utl_program_error_handler)() = utl_program_error_handler_stack.top();
            if (utl_program_error_handler != NULL)
               (*utl_program_error_handler)();
         }
         break;
      }
         
      case UTL_ERR_PROCESS_CONTEXT_NONE:
         break;
   }
   ErrorHandlerFlag = false;

   UTL_ERR_SEVERITY      severity = UTL_ERR_INVALID;
   UTL_ERR_DIALOG_ANSWER answer   = (tr_suppress_errors ? UTL_ERR_DIALOG_ANSWER_YES
	                                                : DisplayNSaveLog( severity ));
   Clear();

   if( tr_sw_test_program && ( severity != UTL_ERR_FATAL ))
   {
      return( answer == UTL_ERR_DIALOG_ANSWER_INVALID ?
              UTL_ERR_DIALOG_ANSWER_YES : answer );
   }

   switch( severity )
   {
      case UTL_ERR_FATAL: // Hard reset
#if PHASE_EXEC_LIB
	 if (ev_i_am_utlrt)
	     throw LTXC::Exception::ResetExecution();
         else if( ev_i_am_evtc || ev_i_am_evrt)
         {
            extern void ev_RuntimeFault( int sig, const char* str );
            ev_RuntimeFault( 0, "" );
            break;
         }
#endif
         if( ev_i_am_object_mgr )
         {
            ProgramControl* ptr = EV_TestProg::programControlInstance();
            if( ptr )
               ptr->abortLoad();
         }
         else
            tr_cleanup();
         break; // hard reset

      case UTL_ERR_DIALOG_YES_NO:
      case UTL_ERR_DIALOG_OK:
         // if it's reset, just continue thru the soft reset in UTL_ERR_CRITICAL
         if( answer != UTL_ERR_DIALOG_ANSWER_RESET )
            break; // return the answer

      case UTL_ERR_CRITICAL: // soft reset
        if (tr_sp && (tr_sp->run_mode_flag == EVx_EXEC_RUN))
        {
#if PHASE_EXEC_LIB
          if ((GetOperationMode() == EVX_PRODUCTION_MODE) &&
              !EVO_Flow::IsDoingUsrCal())
#else
          if (GetOperationMode() == EVX_PRODUCTION_MODE)
#endif
            tr_sp->reset_flag = EVs_RUNTIME_ERROR;
          else
          {
#if PHASE_EXEC_LIB
            if (ev_i_am_utlrt)
              throw LTXC::Exception::ResetExecution();
#endif
            ev_reset_exec("Requesting a reset due to critical error.");
          }
        }

        break;

      default:
         break;
   }
   return answer;
}

//==============================================================================
UTL_ProgramContext::UTL_ProgramContext()
   : my_symbols(),
     my_objects(),
     my_flow( -1 ),
     my_subflow( -1 ),
     my_flownode( -1 ),
     my_test( -1 ),
     my_block( -1 )
{}

//------------------------------------------------------------------------------
UTL_ProgramContext::UTL_ProgramContext( const UTL_ProgramContext& the_context )
   : my_symbols(),
     my_objects(),
     my_flow( -1 ),
     my_subflow( -1 ),
     my_flownode( -1 ),
     my_test( -1 ),
     my_block( -1 )
{
   operator=( the_context );
}

//------------------------------------------------------------------------------
UTL_ProgramContext& UTL_ProgramContext::operator=( const UTL_ProgramContext& the_context )
{
   my_flow     = the_context.my_flow;
   my_subflow  = the_context.my_subflow;
   my_flownode = the_context.my_flownode;
   my_test     = the_context.my_test;
   my_block    = the_context.my_block;
   if( my_symbols.empty() == false )
      my_symbols.clear();
   if( the_context.my_symbols.empty() == false )
   {
      for( int ii = 0; ii < the_context.my_symbols.size(); ++ii )
         my_symbols.push_back( the_context.GetSymbol( ii ));
   }

   if( my_objects.Empty() == false )
      my_objects.Erase();

   if( the_context.my_objects.Valid() && !the_context.my_objects.Empty() )
   {  // for some reason, the const ObjectSL crashes when getting *ii
      ObjectSL objs = the_context.my_objects;
      for( ObjectSLIter ii = objs.Begin(); !ii.End(); ++ii )
         my_objects.PushBack( *ii );
   }

   return *this;
}

//------------------------------------------------------------------------------
UTL_ProgramContext::~UTL_ProgramContext()
{
   if( my_symbols.empty() == false )
      my_symbols.clear();
   if( my_objects.Empty() == false )
      my_objects.Erase();
}

//------------------------------------------------------------------------------
void UTL_ProgramContext::AppendSymbol( const BaseSymbol* the_symbol )
{
   if( the_symbol == NULL ) return;

   my_symbols.push_back( the_symbol );

   const char* name = GetObjectName(the_symbol);
   UTL::Object obj  = ( name && name[0] ? UTL::Object::Find( name ) : UTL_VOID );
   if( obj.Valid() )
      my_objects.PushBack( obj );

   ev_type type = the_symbol->GetType();
   int index = my_symbols.size() - 1;
   switch( type )
   {
      case EV_NEW_FLOW:
         my_flow = index;
         break;

      case EV_SUBFLOW:
         my_subflow = index;
         break;

      case EV_FLOWNODE:
         my_flownode = index;
         break;

      case EV_ETEST:
      case EV_CTEST:
      case EV_UTEST:
         my_test = index;
#if PHASE_EXEC_LIB
         my_block = ev_RunTime.GetTMColumn();
#endif
         break;

      default: break;
   }
}

//------------------------------------------------------------------------------
const BaseSymbol* UTL_ProgramContext::GetSymbol( int the_index ) const
{
   int size = my_symbols.size();
   if(( the_index < 0 ) || ( size <= the_index )) return NULL;
   return my_symbols[the_index];
}


//------------------------------------------------------------------------------
const EVO_FlowNode* UTL_ProgramContext::GetFlowNodeInstance() const
{
   if( my_flownode < 0 ) return NULL;
   return (const EVO_FlowNode*)my_symbols[my_flownode];
}

//------------------------------------------------------------------------------
const EVO_Test* UTL_ProgramContext::GetTest() const
{
   if( my_test < 0 ) return NULL;
   return (const EVO_Test*)my_symbols[my_test];
}

//------------------------------------------------------------------------------
int UTL_ProgramContext::GetBlockNumber() const
{
   return my_block;
}

//------------------------------------------------------------------------------
bool UTL_ProgramContext::FindSymbol( UTL::Object the_obj ) const
{
   if( !the_obj.Valid() ) return false;

   if( my_objects.Find( the_obj ) >= 0 )
      return true;

   return false;
}

//------------------------------------------------------------------------------
std::string UTL_ProgramContext::GetContextString() const
{
   int size = my_symbols.size();

   char temp_str[UTL_ERR_BUFFER_LENGTH] = "";
   ErrorBody errorBody( temp_str, sizeof( temp_str ));
   for( int ii = 0; ii < size; ++ii )
   {
      const BaseSymbol* symbol = my_symbols[ii];
      if( symbol )
      {
         ( (BaseSymbol*)symbol )->getObjectDescription( errorBody );
         if(( symbol->GetType() == EV_ETEST  ||  symbol->GetType() == EV_UTEST ) && 
            ( my_block != -1 ))
         {
            const char* blockTitle = NULL;
            const char* midName  = NULL;
            if (symbol->GetType() == EV_ETEST)
            {
              EVET_Block* block = ( (EVO_ETest*)symbol )->GetBlock( my_block );
              if( block )
              {
                blockTitle = block->GetTitle();
                midName = block->GetMidName();
              }
            } // if ETest
            else if(symbol->GetType() == EV_UTEST)
            {
              UUT_Block* block = ( (UTL_UTest*)symbol )->GetBlock( my_block );
              if( block )
              {
                blockTitle = block->GetTitle();
                midName = block->GetExecObjectName();
              }
            } // if UTest

            char tname[UTL_ERR_BUFFER_LENGTH] = "";
            if( blockTitle && blockTitle[0] )
              sprintf( tname, "%s(%d)",  blockTitle, my_block );
            else
              sprintf( tname, "%d", my_block );
            errorBody.add( "Block", tname );
            errorBody.add( "Test Method", midName == NULL ? "(None)" : midName );
         } // if ETest || UTest
      } // if symbol != NULL
   } // for loop

   std::string str( temp_str );
   return str;
}

//------------------------------------------------------------------------------
bool UTL_ProgramContext::Empty() const
{
   if( my_symbols.size() <= 0 ) return true;
   return false;
}


//------------------------------------------------------------------------------
const char *UTL_ProgramContext::GetObjectName(const BaseSymbol *obj)
{
   // UTL::Object expects EV_SHARED_SUBFLOW name
   return (obj->GetType() == EV_SUBFLOW ? obj->GetDisplayName() : obj->GetName());
}

//==============================================================================
// Instantiates an iterator to go through the error log entries of a given
// context, i.e. the iterator will show an error if the ProgramContext of
// the error is a superset of the given context. The context must have
// been specified previously with SetContext.
UTL_ErrorLogIter::UTL_ErrorLogIter()
   : Index( -1 )
{}

//------------------------------------------------------------------------------
UTL_ErrorLogIter::~UTL_ErrorLogIter()
{
   Index = -1;
}

//------------------------------------------------------------------------------
void UTL_ErrorLogIter::SetContext( const ObjectSL* context )
{  // doing a copy of the context, not just keeping the pointer.  So that the
   // bifs iterator can do local and won't have to new and keep newing and don't
   // know when can be deleted.
   if( context == NULL )
   {
      if( Context )
      {
         delete Context;
         Context = NULL;
      }
   }
   else
   {
      if( Context == NULL )
         Context = new ObjectSL( *context );
      else
      {
         Context->Erase();
         Context->PushBack( *context );
      }
   }
}

//------------------------------------------------------------------------------
// Rewinds the iterator to the beginning of the log.
void UTL_ErrorLogIter::Start()
{
   Index = -1;
   if( GetContext() == NULL ) return;

   UTL_ErrorLog* log = UTL_ErrorLog::instance();
   if( log == NULL ) return;

   int num = log->GetErrorNum();
   for( int ii = 0; ii < num; ++ii )
   {
      UTL_ErrorInfoBase* error = log->GetError( ii );
      if( error && error->ContainContext() )
      {
         Index = ii;
         return;
      }
   }
}

//------------------------------------------------------------------------------
// Tests if the iterator points beyond the end of the log. Note that if the log
// size changes during the iteration, this method will continue to be accurate.
bool UTL_ErrorLogIter::End() const
{
   if( Index == -1 ) return true;

   UTL_ErrorLog* log = UTL_ErrorLog::instance();
   if( log == NULL ) return true;

   int num = log->GetErrorNum();
   for( int ii = Index; ii < num; ++ii )
   {
      UTL_ErrorInfoBase* error = log->GetError( ii );
      if( error && error->ContainContext() )
         return false;
   }

   return true;
}

//------------------------------------------------------------------------------
// Returns a pointer to the information of the current error or NULL if the
// iterator points outside of the log.
UTL_ErrorInfoBase* UTL_ErrorLogIter::operator*() const
{
   if( Index == -1 ) return NULL;

   UTL_ErrorLog* log = UTL_ErrorLog::instance();
   if( log == NULL ) return NULL;

   int num = log->GetErrorNum();
   if(( 0 <= Index ) && ( Index < num ))
      return( log->GetError( Index ));
   return NULL;
}

//------------------------------------------------------------------------------
// Pre-increment - increments the iterator and return it back.
UTL_ErrorLogIter& UTL_ErrorLogIter::operator++()
{
   if( Index == -1 ) return *this;

   UTL_ErrorLog* log = UTL_ErrorLog::instance();
   if( log == NULL ) return *this;

   int num = log->GetErrorNum();
   for( int ii = Index + 1; ii < num; ++ii )
   {
      UTL_ErrorInfoBase* error = log->GetError( ii );
      if( error && error->ContainContext() )
      {
         Index = ii;
         return *this;
      }
   }
   Index = -1;
   return *this;
}

//------------------------------------------------------------------------------
// Post-increment - returns the iterator and increments it afterwards.
UTL_ErrorLogIter& UTL_ErrorLogIter::operator++( int )
{
   ++(*this);
   return *this;
}

//------------------------------------------------------------------------------
// Pre-decrement - decrements the iterator and return it back.
UTL_ErrorLogIter& UTL_ErrorLogIter::operator--()
{
   if( Index == -1 ) return *this;

   UTL_ErrorLog* log = UTL_ErrorLog::instance();
   if( log == NULL ) return *this;

   int num = log->GetErrorNum();
   for( int ii = Index - 1; ii > -1; --ii )
   {
      UTL_ErrorInfoBase* error = log->GetError( ii );
      if( error && error->ContainContext() )
      {
         Index = ii;
         return *this;
      }
   }
   Index = -1;
   return *this;
}

//------------------------------------------------------------------------------
// Post-decrement - decrements the iterator and decrements it afterwards.
UTL_ErrorLogIter& UTL_ErrorLogIter::operator--( int )
{
   --(*this);
   return *this;
}

//------------------------------------------------------------------------------
// Deletes the current error from the error log.  Leaves the iterator
// pointing to the next one, which may be beyond the end of the log.
void UTL_ErrorLogIter::Delete()
{
   if( Index == -1 ) return;

   UTL_ErrorLog* log = UTL_ErrorLog::instance();
   if( log == NULL ) return;

   int num = log->GetErrorNum();
   if(( 0 <= Index ) && ( Index < num ))
      log->DeleteError( Index );
}

//------------------------------------------------------------------------------
// Inserts a new error to the log right before the current index.  Will be
// ignored if the iterator does not point to a valid error log element.
void UTL_ErrorLogIter::Insert( const UTL_ErrorInfoBase* error )
{
   if(( Index == -1 ) || ( error == NULL )) return;

   UTL_ErrorLog* log = UTL_ErrorLog::instance();
   if( log == NULL ) return;

   int num = log->GetErrorNum();
   if(( 0 <= Index ) && ( Index < num ))
      log->InsertError( Index, (UTL_ErrorInfoBase*)error );
}

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

void LTXC::Exception::ThrowExceptionOnReset()
{
	if (tr_sp->reset_flag == EVs_SOFT_RESET && std::uncaught_exceptions() == 0)
		throw LTXC::Exception::ResetExecution();
}

//-----------------------------------------------
// Set waiting flag
LTXC::WaitingOnErrorResponse::WaitingOnErrorResponse() { 
    std::unique_lock<std::mutex> lck(s_mtx);
    s_waitingOnErrorResponse = true; 
}

// Clear waiting flag, notify any threads monitoring the flag
LTXC::WaitingOnErrorResponse::~WaitingOnErrorResponse() { 
    std::unique_lock<std::mutex> lck(s_mtx);
    s_waitingOnErrorResponse = false;
    lck.unlock();
    s_condVar.notify_all();
}

// true if we are waiting on an error response
bool LTXC::WaitingOnErrorResponse::isWaiting() { 
    std::unique_lock<std::mutex> lck(s_mtx);
    return s_waitingOnErrorResponse; 
}

// wait for flag to be cleared with optional timeout
void LTXC::WaitingOnErrorResponse::wait(const std::chrono::seconds& timeout) {
    std::unique_lock<std::mutex> lock(s_mtx);

    while (s_waitingOnErrorResponse)
        if (timeout == std::chrono::seconds::zero())
            s_condVar.wait(lock);
        else
            s_condVar.wait_for(lock, timeout);
}
