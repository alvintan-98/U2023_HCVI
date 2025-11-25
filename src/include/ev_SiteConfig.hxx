////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 1999
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      ev_SiteConfig.hxx
// Created:     Oct 08, 1999
//
// Description: Parse config file within the system to define the operating
//              modes and rules of the system.  In the ASCII parsing, provide a
//              means for comments that will not be parsed.  Use of the C or C++
//              preprocessor is acceptable.  For each control described within
//              the file, the following parameters must be defined:
//
//     Control identifier:	A symbol that represents the unique control.
//     Propagation rule:	One of the following:
//		ASSERT:		Assert this rule and ignore all lower levels.
//		DEFAULT:	Use this rule as a default but allow lower 
//				levels to over-ride it.
//		DISABLE:	Ignore this rule for now, use this to preserve 
//				the description.
//     Data:			A string that is custom to the control to be
//                              used as data.
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              10/08/99  rst  Initial implementation by rajanee
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/src/4gl/class/dll_method/ev_SiteConfig.cxx
//
////////////////////////////////////////////////////////////////////////////////

#if !defined(EV_SITECONFIG_HXX)
#define EV_SITECONFIG_HXX

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <ptrKprTypeDefs.hxx>
#include "EV_String.hxx"
#include <ShmptrNamePool.hxx>
#include <array_typedefs.hxx>

// CONSTANT DECLARATION ********************************************************

// CLASS DECLARATION ***********************************************************
// Description: The configuration of the rule and its corresponding string that
//              is custom to the control
class EV_ConfigInfo : public BaseSharedObject
{
   public:
      enum RULE
      {
         // When adding new rule, the string name is to be added in
         // get_rule_string(), strcasecmp in get_rule().
         BEGIN_RULE = -1,
         ASSERT,   // Assert this rule and ignore all lower levels
         DEFAULT,  // Use this rule as a default but allow lowel levels to
                   // over-ride it.
         DISABLE,  // Ignore this rule for now, use this to preserve the
                   // description.
         END_RULE
      };

      EV_ConfigInfo( const RULE the_rule      = BEGIN_RULE,
                     int        the_data_type = 0 );
      EV_ConfigInfo( const EV_ConfigInfo* the_config );
      ~EV_ConfigInfo( void );

      int add_data( const char* the_data );
      int is_rule( const RULE the_rule ) const;
      int is_empty( void ) const;

      const char*           get_rule_string( void ) const;
      RULE                  get_rule( void ) const;
      const ShmptrNamePool* get_data( void ) const;

      int         total_member( void ) const;
      int         is_member( const char* the_item ) const;
      int         get_member_location( const char* the_item ) const;

      const char* get_member( int the_index ) const;
      const char* get_actual_member( int the_index ) const;

      // if data is not boolean nor integer, a zero is returned
      // if data is boolean, zero is FALSE, non-zero is TRUE
      // if data is integer, return the integer
      int         get_value( int the_index ) const;

      int operator==( const EV_ConfigInfo& the_info ) const;
      int operator==( const EV_ConfigInfo* the_info ) const;

      void set_data_type( int the_data_type = 0 );
      int  what_data_type( void ) const;

      static const char* get_rule_string( const RULE the_rule );
      static RULE        get_rule( const char* the_rule );
      static int         validate( const RULE the_rule );
      static const char* SystemDefault( void );

      void DebugDump( FILE* the_file = stderr, int the_indent = 0 ) const;

   private:
      int validate_member( int the_index ) const;

      RULE            my_rule;   // the rule of the configuration
      ShmptrNamePool  my_data;   // the infomation in the data

      // 0 - the data stored is just a string
      // 1 - the data stored is a path name.  This is for search the path both
      //     in a relative and absolute from the data list
      // 2 - the data stored is a boolean -- TRUE or FALSE
      // 3 - the data stored is an integer
      int             my_data_type;
}; // class EV_ConfigInfo */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
// Description: For each SiteConfig file, what are the control identifier and
//              their corresponding configuration information (above).  The
//              rules for parsing are,
//  the first rule that is set to the Assert propagation rule will be respected.
//  In absence of an assertion, the last rule that is set to the Default
//  propagation rule will be respected.  In absence of any enabled rule, the
//  system software's rules will be respected that control passed onto the user
//  where applicable.
class SWConfigStatus
{
   public:
      enum CONTROL 
      {
         // When adding new control, the string name is to be added in
         // get_control_string(), strcasecmp in get_control(), and if the data
         // is a path, what_data_type() is to be modified to reflect it.
         BEGIN_CONTROL = -1,
         TESTMETHOD,           // test method (evso stuff).
         CALIBRATION,
         SIGNALMAP,
         END_CONTROL
      };

      SWConfigStatus( const char* the_filename       = 0,
                      const char* the_config_section = 0 );
      ~SWConfigStatus( void );

      const char*           get_filename( void ) const;
      const EV_ConfigInfo*  get_propagation_rule( const CONTROL the_control ) const;

      const PointerKeeper<EV_ConfigInfo>* get_info( const CONTROL the_control ) const;

      static const char* get_control_string( const CONTROL the_control );
      static CONTROL     get_control( const char* the_control );
      static int         what_data_type( const CONTROL the_control );
      static int         validate( const CONTROL the_control );

      static const EV_ConfigInfo* get_propagation_rule( int the_total,
                                                        const PointerKeeper<EV_ConfigInfo>* the_info );

      void DebugDump( FILE* the_file = stderr, int the_indent = 0 ) const;

   private:
      int get_total_info( const CONTROL the_control ) const;
      int add_control( const CONTROL the_control, const char* the_rule,
                       const char*   the_data );
      EV_ConfigInfo* get_info( const EV_ConfigInfo::RULE the_rule,
                               const CONTROL             the_control ) const;
      EV_ConfigInfo* get_info( const CONTROL the_control, int the_index );
      const EV_ConfigInfo* get_info( const CONTROL the_control, int the_index ) const;

      int parsing_file( void );
      int parsing_file_helper( const char* the_string );
      const char* get_rid_of_extra_spaces( const char* the_string ) const;

      // to parse the section from eva file
      int parsing_section( const char* the_config_section );
      
      // take argument number from the string given.
      const char* take_argument( const char* the_string,
                                 int         the_number = 1 ) const;

      char*                          my_config_file;
      PointerKeeper<EV_ConfigInfo>** my_status;
}; // class SWConfigStatus */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
// Description: This is a result of the propagation rule from each file being
//              parsed.  
class SWConfigResultInfo
{
   public:
      SWConfigResultInfo( void );
      ~SWConfigResultInfo( void );

      int total_result( void ) const;
      int add_result( int                  the_index,
                      const char*          the_filename,
                      const EV_ConfigInfo* the_info );

      const char*          get_config_file( int the_index ) const;
      const EV_ConfigInfo* get_config_result( int the_index ) const;

      const PointerKeeper<EV_ConfigInfo>* get_config_result( void ) const;

      void DebugDump( FILE* the_file = stderr, int the_indent = 0 ) const;

   private:
      int validate_result( int the_index ) const;

      // This two array of pointers are one-to-one.
      StringKeeper*                 my_config_file;
      PointerKeeper<EV_ConfigInfo>* my_config_result;
}; // class SWConfigResultInfo

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
// Description: Storage for all the config file parsed.
class SWConfigControl
{
   public:
      SWConfigControl( const char* the_colon_path = NULL );
      ~SWConfigControl( void );

      int total_config_files( void ) const;
      int add_config_path( const char* the_colon_path );
      int add_config_file( const char* the_filename );

      const EV_ConfigInfo*  get_propagation_rule( SWConfigStatus::CONTROL the_control ) const;

      SWConfigStatus*       get_config_status( int the_index );
      const SWConfigStatus* get_config_status( int the_index ) const;

      const SWConfigResultInfo*  get_result( SWConfigStatus::CONTROL the_control ) const;

      int   installSWConfig( void ) const;

      static const char* SWConfigFilename( void );

      void DebugDump( FILE* the_file = stderr, int the_indent = 0 ) const;

   private:
      int validate_status( int the_index ) const;
      int update_result( int the_start = 0 );
      int validate_control( SWConfigStatus::CONTROL the_control ) const;

      const char*          get_filename( int the_index ) const;
      const EV_ConfigInfo* get_propagation_rule( int the_index,
                                              SWConfigStatus::CONTROL the_control ) const;
      
      PointerKeeper<SWConfigStatus>* my_config_status;
      SWConfigResultInfo**           my_result;
}; // class SWConfigControl */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
// Description: The propagation rule of all the file in the current system, as
//              well as the configuration information to be saved into .eva
class EV_ResultConfig : public BaseSharedObject
{
   public:
      EV_ResultConfig( void );
      ~EV_ResultConfig( void );

      int   updating_configuration( SWConfigStatus::CONTROL the_control,
                                    const EV_ConfigInfo*    the_config );
      EV_ConfigInfo*       get_config_result( SWConfigStatus::CONTROL the_control );
      EV_ConfigInfo*       get_config_result( int the_control );
      const EV_ConfigInfo* get_config_result( SWConfigStatus::CONTROL the_control ) const;
      const EV_ConfigInfo* get_config_result( int the_control ) const;


      EV_ConfigInfo*       get_config_fr_eva( SWConfigStatus::CONTROL the_control,
                                              int                     the_index );
      EV_ConfigInfo*       get_config_fr_eva( int the_control, int the_index  );
      const EV_ConfigInfo* get_config_fr_eva( SWConfigStatus::CONTROL the_control,
                                              int                     the_index ) const;
      const EV_ConfigInfo* get_config_fr_eva( int the_control, int the_index ) const;

      void  DebugDump( FILE* the_file, int the_indent ) const;


   private:
      void  destroy_config_fr_eva( SWConfigStatus::CONTROL the_control,
                                   int                     the_position );
      void  destroy_config_fr_eva( int the_control, int the_postion );
      int   validate_config_fr_eva( SWConfigStatus::CONTROL the_control,
                                    int                     the_index ) const;
      int   is_config_fr_eva_empty( SWConfigStatus::CONTROL the_control ) const;

      EV_ConfigInfoArray  my_config_result;
      EV_ConfigInfo2dArray  my_config_fr_eva;
}; // class EV_ResultConfig */

// FUNCTION & PROCEUDRE DECLARATION ********************************************

std::ostream& operator<<( std::ostream& os, const EV_ConfigInfo& the_config );
std::ostream& operator<<( std::ostream& os, const EV_ConfigInfo* the_config );

std::ostream& operator<<( std::ostream& os, const SWConfigStatus& the_config );
std::ostream& operator<<( std::ostream& os, const SWConfigStatus* the_config );

std::ostream& operator<<( std::ostream& os, const SWConfigResultInfo& the_config );
std::ostream& operator<<( std::ostream& os, const SWConfigResultInfo* the_config );

std::ostream& operator<<( std::ostream& os, const SWConfigControl& the_config );
std::ostream& operator<<( std::ostream& os, const SWConfigControl* the_config );

int setup_configuration_control( const char* the_program_filename = 0 );
// INLINE DEFINITIONS **********************************************************
inline EV_ConfigInfo::EV_ConfigInfo( const RULE the_rule,
                                     int        the_data_type )
   : BaseSharedObject(),
     my_rule( the_rule ),
     my_data(),
     my_data_type( the_data_type )
{} // EV_ConfigInfo::EV_ConfigInfo */

//------------------------------------------------------------------------------
inline EV_ConfigInfo::~EV_ConfigInfo( void )
{
   my_rule      = BEGIN_RULE;
   my_data_type = 0;
} // EV_ConfigInfo::~EV_ConfigInfo */

//------------------------------------------------------------------------------
// RETURNS: non-zero if the rule given is the same as this rule
inline int EV_ConfigInfo::is_rule( const RULE the_rule ) const
{
   return( my_rule == the_rule );
} // EV_ConfigInfo::is_rule */

//------------------------------------------------------------------------------
// RETURNS: total number of member in the data
inline int EV_ConfigInfo::total_member( void ) const
{
   return( my_data.NumNames() );
} // EV_ConfigInfo::total_member */

//------------------------------------------------------------------------------
// RETURNS: non-zero if the data field is empty
inline int EV_ConfigInfo::is_empty( void ) const
{
   return( total_member() <= 0 );
} // EV_ConfigInfo::is_empty */


//------------------------------------------------------------------------------
// PURPOSE: to set that the data field is a path
inline void EV_ConfigInfo::set_data_type( int the_data_type )
{
   my_data_type = the_data_type;
} // EV_ConfigInfo::set_data_type */

//------------------------------------------------------------------------------
// RETURNS: non-zero if the data field is a path
inline int EV_ConfigInfo::what_data_type( void ) const
{
   return my_data_type;
} // EV_ConfigInfo::what_data_type */

//------------------------------------------------------------------------------
// RETURNS: the rule
inline EV_ConfigInfo::RULE EV_ConfigInfo::get_rule( void ) const
{
   return my_rule;
} // EV_ConfigInfo::get_rule */

//------------------------------------------------------------------------------
// RETURNS: the name of the rule
inline const char* EV_ConfigInfo::get_rule_string( void ) const
{
   return EV_ConfigInfo::get_rule_string( get_rule() );
} // EV_ConfigInfo::get_rule_string */

//------------------------------------------------------------------------------
// RETURNS: the data list
inline const ShmptrNamePool* EV_ConfigInfo::get_data( void ) const
{
   return &my_data;
} // EV_ConfigInfo::get_data */

//------------------------------------------------------------------------------
inline int EV_ConfigInfo::validate_member( int the_index ) const
{
   return(( 0 <= the_index ) && ( the_index < total_member() ));
} // EV_ConfigInfo::validate_member */

//------------------------------------------------------------------------------
// RETURNS: non-zero if the rule given is within the range
// RECEIVE: the_rule - the rule to be checked
inline int EV_ConfigInfo::validate( const RULE the_rule )
{
   return(( BEGIN_RULE < the_rule ) && ( the_rule < END_RULE ));
} // EV_ConfigInfo::validate */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
// RETURNS: non-zero if the control given is within the range
// RECEIVE: the_control - the control to be checked
inline int SWConfigStatus::validate( const CONTROL the_control )
{
   return(( BEGIN_CONTROL < the_control ) && ( the_control < END_CONTROL ));
} // SWConfigStatus::validate */

//------------------------------------------------------------------------------
// RETURNS: the configuration information for the control identifier
// RECEIVE: the_control - the control identifier
inline const PointerKeeper<EV_ConfigInfo>* SWConfigStatus::get_info( const CONTROL the_control ) const
{
   return( validate( the_control )
           ? ( my_status ? my_status[the_control] : 0 )
           : 0 );
} // SWConfigStatus::get_info */

//------------------------------------------------------------------------------
inline EV_ConfigInfo* SWConfigStatus::get_info( const CONTROL the_control, int the_index )
{
   return (( my_status && validate( the_control ))
           ? ( my_status[the_control]
               ? my_status[the_control]->get_pointer_address( the_index )
               : 0 )
           : 0 );
} // SWConfigStatus::get_info */

//------------------------------------------------------------------------------
inline const EV_ConfigInfo* SWConfigStatus::get_info( const CONTROL the_control, int the_index ) const
{
   return (( my_status && validate( the_control ))
           ? ( my_status[the_control]
               ? my_status[the_control]->get_pointer_address( the_index )
               : 0 )
           : 0 );
} // SWConfigStatus::get_info */

//------------------------------------------------------------------------------
inline int SWConfigStatus::get_total_info( const CONTROL the_control ) const
{
   return (( my_status && validate( the_control ))
           ? ( my_status[the_control]
               ? my_status[the_control]->total_pointer_address()
               : 0 )
           : 0 );
} // SWConfigStatus::get_total_info */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
// RETURNS: total configuration files
inline int SWConfigControl::total_config_files( void ) const
{
   return ( my_config_status ? my_config_status->total_pointer_address() : 0 );
} // SWConfigControl::total_config_files */

//------------------------------------------------------------------------------
// RETURNS: non-zero if the index given is within the range (total configuration
//          files)
// RECIEVE: the_index - the location of the configuration file
inline int SWConfigControl::validate_status( int the_index ) const
{
   return(( 0 <= the_index ) && ( the_index < total_config_files() ));
} // SWConfigControl::validate_status */

//------------------------------------------------------------------------------
// RETURNS: the indexth configuration status
// RECEIVE: the_index - the location of the configuration file
inline SWConfigStatus* SWConfigControl::get_config_status( int the_index )
{
   return( validate_status( the_index )
           ? my_config_status->get_pointer_address( the_index )
           : 0 );
} // SWConfigControl::get_config_status */

//------------------------------------------------------------------------------
// RETURNS: the indexth configuration status
// RECEIVE: the_index - the location of the configuration file
inline const SWConfigStatus* SWConfigControl::get_config_status( int the_index ) const
{
   return( validate_status( the_index )
           ? my_config_status->get_pointer_address( the_index )
           : 0 );
} // SWConfigControl::get_config_status */

//------------------------------------------------------------------------------
// RETURNS: non-zero if the control identifier is within range
// RECEIVE: the_control - the control identifier
inline int SWConfigControl::validate_control( SWConfigStatus::CONTROL the_control ) const
{
   return SWConfigStatus::validate( the_control );
} // SWConfigControl::validate_control */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
// RETURNS: the name of the config file
inline const char* SWConfigStatus::get_filename( void ) const
{
   return( my_config_file ? my_config_file : "" );
} // SWConfigStatus::get_filename */

//------------------------------------------------------------------------------
inline const SWConfigResultInfo* SWConfigControl::get_result( SWConfigStatus::CONTROL the_control ) const
{
   return(( my_result && validate_control( the_control ))
          ? my_result[ the_control ]
          : 0 );
} // SWConfigControl::get_result */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
// RETURNS: total number of configuration files parsed
inline int SWConfigResultInfo::total_result( void ) const
{
   return ( my_config_result ? ( my_config_result->get_last() + 1 ) : 0 );
} // SWConfigResultInfo::total_result */

//------------------------------------------------------------------------------
// RETURNS: non-zero if the index given is within the range (total configuration
//          files)
// RECIEVE: the_index - the location of the configuration file
inline int SWConfigResultInfo::validate_result( int the_index ) const
{
   return(( 0 <= the_index ) && ( the_index < total_result() ));
} // SWConfigResultInfo::validate_result */


//------------------------------------------------------------------------------
inline const PointerKeeper<EV_ConfigInfo>* SWConfigResultInfo::get_config_result( void ) const
{
   return my_config_result;
} // SWConfigResultInfo::get_config_result */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
inline int EV_ResultConfig::is_config_fr_eva_empty( SWConfigStatus::CONTROL the_control ) const
{
   return( my_config_fr_eva[the_control].LargestDefined() < 0 );
} // EV_ResultConfig::is_config_fr_eva_empty */

//------------------------------------------------------------------------------
inline void EV_ResultConfig::destroy_config_fr_eva( int  the_control, int the_position )
{
   destroy_config_fr_eva(( SWConfigStatus::CONTROL )the_control, the_position );
} // EV_ResultConfig::destroy_config_fr_eva */

//------------------------------------------------------------------------------
inline EV_ConfigInfo* EV_ResultConfig::get_config_result( int the_control )
{
   return( get_config_result(( SWConfigStatus::CONTROL )the_control ));
} // EV_ResultConfig::get_config_result */

//------------------------------------------------------------------------------
inline const EV_ConfigInfo* EV_ResultConfig::get_config_result( int the_control ) const
{
   return( get_config_result(( SWConfigStatus::CONTROL )the_control ));
} // EV_ResultConfig::get_config_result */

//------------------------------------------------------------------------------
inline EV_ConfigInfo* EV_ResultConfig::get_config_fr_eva( int the_control, int the_index  )
{
   return get_config_fr_eva(( SWConfigStatus::CONTROL )the_control, the_index );
} // EV_ResultConfig::get_config_fr_eva */

//------------------------------------------------------------------------------
inline const EV_ConfigInfo* EV_ResultConfig::get_config_fr_eva( int the_control, int the_index ) const
{
   return get_config_fr_eva(( SWConfigStatus::CONTROL )the_control, the_index );
} // EV_ResultConfig::get_config_fr_eva */

#endif // EV_SITECONFIG_HXX
