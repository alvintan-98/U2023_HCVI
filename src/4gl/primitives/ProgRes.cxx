////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//       Confidential and Proprietary.  Copyright (C) 1991 by LTX/Trillium,       //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//  LTX/Trillium reserves all rights, title and interest with respect to copying, //
//  modification or the distribution of such software programs and associated     //
//  documentation.                                                                //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//      ***** DO NOT EDIT WITHOUT REVIEW FROM enVision UI DEPT. ******            //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//  Module:  ProgRes.cxx, Program resource objects                                //
//                                                                                //
//  Created:  Val Greene, May 28, 1991                                            //
//                                                                                //
//  History:  Rev   Date     Intls  Comments                                      //
//            ---   ------   -----  --------------------------------------------  //
//            1.0   5/28/91   VG    Initial Implementation                        //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
// The Base class and simple data type program resource objects.
// 5-28-91 VG               

#include "ProgRes.hxx"
#include <signal.h>
#ifndef DO_SAUILIB
#include <stdlib.h>
#endif

base_program_resource_object::base_program_resource_object
        (
          int resource_type,     // set resource type ?
          const char *XdefaultString,  // set xdefault resource match string
          const char *DefaultString,   // otherwise default value
          const char *CurrentString    // the objects current value.
        )
{
     program_resource_type = resource_type;  // initialize to known values
          xdefault_string = NULL;
          default_value = NULL;
          current_value = NULL;
          SetXdefaultString ( XdefaultString );   // assert new constructor data
          SetDefaultValue( DefaultString );
          SetCurrentValue( CurrentString );
          set_enable_app_update ( False );
          assign_app_update ( NULL );
          set_value_delta ( True ); // 6-8-92 VG
          set_change_status ( PRO_XDEF_DYNAMIC );    // 6-15-92 VG
          UpdateData();
}

void base_program_resource_object::SetType ( int resource_type )
{
  TR_DEBUG1 ( UI_SUPPORT, BIT_8, 0, "base_program_resource_object::SetType(%d)",
      resource_type );
  program_resource_type = resource_type;
}

int  base_program_resource_object::GetType () 
{
  TR_DEBUG1 ( UI_SUPPORT, BIT_8, 0, "base_program_resource_object::GetType() = %d", 
     program_resource_type );
  return program_resource_type;
}                              

void base_program_resource_object::SetXdefaultString ( const char *string )
{ 
   int len = 0;
   const char *real_value = NULL;

  TR_DEBUG1 ( UI_SUPPORT, BIT_8, 0, "base_program_resource_object::SetXdefaultString(%s)",
     string );

   if ( string != NULL )
     if ( strlen ( string ) > 0 )
     {
        real_value = string; // these are the only conditions which transfer the string
        len = strlen ( real_value ); 
     }

   if ( real_value == NULL )  // clear out string value
   {
       if ( xdefault_string ) 
         free ( xdefault_string ); 
       xdefault_string = NULL; 
   }
   else // we just want to change it ...
   {
     if ( xdefault_string == NULL ) // no value currently...
     {
        xdefault_string = (char*)malloc ( len + 1  );
        if ( xdefault_string ) 
          strcpy ( xdefault_string, real_value );
     } 
     else // attempt to realloc ...
     {
        xdefault_string = (char*) realloc ( xdefault_string, len+1 );
        if ( xdefault_string ) 
          strcpy ( xdefault_string, real_value );
     }
  }
}

char *base_program_resource_object::GetXdefaultString ()             
{ 
  TR_DEBUG1 ( UI_SUPPORT, BIT_8, 0, "base_program_resource_object::GetXdefaultString() = %s",
     xdefault_string );
  return ( xdefault_string );
}                            

void base_program_resource_object::SetDefaultValue( const char *string )
{ 
   int len = 0;
   const char *real_value = NULL;

  TR_DEBUG1 ( UI_SUPPORT, BIT_8, 0, "base_program_resource_object::SetDefaultValue(%s)",
     string );

   if ( string != NULL )
     if ( strlen ( string ) > 0 )
     {
        real_value = string; // these are the only conditions which transfer the string
        len = strlen ( real_value ); 
     }

   if ( real_value == NULL )  // clear out string value
   {
       if ( default_value ) 
         free ( default_value ); 
       default_value = NULL; 
   }
   else // we just want to change it ...
   {
     if ( default_value == NULL ) // no value currently...
     {
        default_value = (char*)malloc ( len + 1  );
        if ( default_value ) 
          strcpy ( default_value, real_value );
     } 
     else // attempt to realloc ...
     {
        default_value = (char*) realloc ( default_value, len+1 );
        if ( default_value ) 
          strcpy ( default_value, real_value );
     }
  }
}

char *base_program_resource_object::GetDefaultValue ()               
{
  TR_DEBUG1 ( UI_SUPPORT, BIT_8, 0, "base_program_resource_object::GetDefaultValue() = %s",
     default_value );
   return ( default_value );
}

int base_program_resource_object::SetCurrentValue( const char *string )
{ 
   int len = 0;
   const char *real_value = NULL;

  TR_DEBUG1 ( UI_SUPPORT, BIT_8, 0, "base_program_resource_object::SetCurrentValue(%s)",
     string );

   if ( string != NULL )
     if ( strlen ( string ) > 0 )
     {
        real_value = string; // these are the only conditions which transfer the string
        len = strlen ( real_value ); 
     }

  TR_DEBUG3 ( UI_SUPPORT, BIT_8, 0,
     "base_program_resource_object::SetCurrentValue(%s) real_value = %s ( %X )",
     string, real_value, real_value );

   if ( real_value == NULL )  // clear out string value
   {
       if ( current_value ) 
         free ( current_value ); 
       current_value = NULL; 
     TR_DEBUG0 ( UI_SUPPORT, BIT_8, 0, 
       "base_program_resource_object::SetCurrentValue() setting string to NULL.");
   }
   else // we just want to change it ...
   {
     if ( current_value == NULL ) // no value currently...
     {
        current_value = (char*)malloc ( len + 1  );
        if ( current_value ) 
          strcpy ( current_value, real_value );
     } 
     else // attempt to realloc ...
     {
        current_value = (char*) realloc ( current_value, len+1 );
        if ( current_value ) 
           strcpy ( current_value, real_value );
     }
  }

//  char *tdef = "", *cdef = "";  // 6-16-92 VG
//  if ( GetDefaultValue() ) tdef = GetDefaultValue(); // 6-15-92 VG
//  if ( current_value ) cdef = current_value; // 6-15-92 VG
//  if ( strcmp ( cdef, tdef ) == 0 )  // its already there, dont change it 
//     set_value_delta ( True ); // 6-8-92 VG
//   else 
     set_value_delta (False); // 6-8-92 VG
//
// added to be able to know which object was changed by the user
//
   set_change_status ( PRO_XDEF_FYI );  


  TR_DEBUG0 ( UI_SUPPORT, BIT_8, 0, 
    "base_program_resource_object::SetCurrentValue() calling UpdateData()");

  if (  UpdateData() ) return (True);
   else
    return ( False );  // update internal data structures.
}

char *base_program_resource_object::GetCurrentValue ()              
{
  TR_DEBUG1 ( UI_SUPPORT, BIT_8, 0, "base_program_resource_object::GetCurrentValue() = %s",
     current_value );
  return ( current_value );
}

char *base_program_resource_object::ProcessXdefaults( Display *dP, const char* program_name )  // check X resource database
{  
  TR_DEBUG3 ( UI_SUPPORT, BIT_8, 0,
     "base_program_resource_object::ProcessXdefaults(%X,%s) for %s",
      dP,  program_name, GetXdefaultString()  );

   if ( dP )
     if ( program_name )
        if ( GetXdefaultString() ) // sanity checks...
           return ( XGetDefault ( dP, program_name, GetXdefaultString() ) );
  
    return ( NULL );  // fall thru error
}

int base_program_resource_object::RestoreDefaultValue ()
{ 
  TR_DEBUG0 ( UI_SUPPORT, BIT_8, 0, "base_program_resource_object::RestoreDefaultValue ()" );
    return ( SetCurrentValue( GetDefaultValue() ) ); // transfer value
}

void base_program_resource_object::assign_app_update ( void (*app_function)() )
{
   TR_DEBUG0 ( UI_SUPPORT, BIT_8, 0, "base_program_resource_object::assign_app_update ()" );
   app_update = app_function;  // function pointer for application update
}

int base_program_resource_object::UpdateData() // update data in derived class
{
  TR_DEBUG0 ( UI_SUPPORT, BIT_8, 0, "base_program_resource_object::UpdateData()" );
  // nothing here in the base class...
   return ( True );
}


void base_program_resource_object::change_xrdb_state ( char *prg_name )  // 6-8-92 VG
{
  TR_DEBUG2 ( UI_SUPPORT, BIT_8, 0, 
    "base_program_resource_object::change_xrdb_state(%s) value_delta = %d", 
       prg_name, value_delta );

   char buffer [1023];
   if ( get_value_delta() == False ) // write out value change
   {
      const char *cv = GetCurrentValue();
      if ( cv == NULL ) cv = "";
      if ( GetXdefaultString() != NULL )
      {
         sprintf (buffer, "echo '" );
         strcat ( buffer, prg_name );
         strcat ( buffer, "*" );
         strcat ( buffer, GetXdefaultString() );
         strcat ( buffer, ": " );
         strcat ( buffer, cv );
         strcat ( buffer, "\n" );
         strcat ( buffer, "' | xrdb -merge" ); // finish buffer string
         system ( buffer );

         TR_DEBUG2 ( UI_SUPPORT, BIT_8, 0, 
           "base_program_resource_object::change_xrdb_state(%s) wrote %s", 
             prg_name, buffer );
      }
   }
}

void base_program_resource_object::set_value_delta ( int value ) // 6-8-92 VG
{
  TR_DEBUG2 ( UI_SUPPORT, BIT_8, 0, 
    "base_program_resource_object::set_value_delta (%d) was = %d", 
      value, value_delta );
  value_delta = value;
}

int base_program_resource_object::get_value_delta ()  // 6-8-92 VG
{
  TR_DEBUG1 ( UI_SUPPORT, BIT_8, 0, 
    "base_program_resource_object::get_value_delta () = %d", 
      value_delta );
  return ( value_delta );
}

void base_program_resource_object::set_change_status ( int value ) // 6-15-92 VG
{
  TR_DEBUG2 ( UI_SUPPORT, BIT_8, 0, 
    "base_program_resource_object::set_change_status (%d) was = %d", 
      value, change_status );
  change_status = value;
}

int base_program_resource_object::get_change_status ()  // 6-15-92 VG
{
  TR_DEBUG1 ( UI_SUPPORT, BIT_8, 0, 
    "base_program_resource_object::get_change_status () = %d", 
      change_status );
  return ( change_status );
}

int int_resource::GetValue() // returns current int value
{ 
   TR_DEBUG1( UI_SUPPORT, BIT_9, 0, "int_resource::GetValue() = %d", actual_value );
   return ( actual_value );
}

void int_resource::SetValue ( int current_val ) // jam in value, backfill string
{
   TR_DEBUG1( UI_SUPPORT, BIT_9, 0, "int_resource::SetValue(%d)", current_val );
   actual_value = current_val;           // assign new value
   char buffer[132];
   sprintf ( buffer, "%d", actual_value );
   SetCurrentValue( buffer );              // transfer value to string
}

int int_resource::UpdateData()      // update data in derived class
{                        // this is done after the string is changed
   TR_DEBUG0( UI_SUPPORT, BIT_9, 0, "int_resource::UpdateData()" );
   if (  GetCurrentValue() != NULL )
     actual_value = atoi ( GetCurrentValue() );  // convert to int
   else 
     actual_value = 0;  // make assignment

   if ( get_enable_app_update () == True )
        (*app_update)(); // function pointer for application update
   return ( True );
}

double double_resource::GetValue() // returns current int value
{ 
  TR_DEBUG1( UI_SUPPORT, BIT_10, 0, "double_resource::GetValue() = %g", actual_value );
  return (actual_value);
}
int double_resource::UpdateData()      // update data in derived class
{
   TR_DEBUG0( UI_SUPPORT, BIT_10, 0, "double_resource::UpdateData()" );
   double value = atof ( base_program_resource_object::GetCurrentValue() );  // convert to double 
   actual_value = double( value );  // make assignment
   if ( get_enable_app_update () == True )
        (*app_update)(); // function pointer for application update
   return ( True );
}

char* string_resource::GetValue() // returns current char* value
{             
  TR_DEBUG1( UI_SUPPORT, BIT_11, 0, "string_resource::GetValue() = %s",
       GetCurrentValue());
  return ( GetCurrentValue() );
}
int string_resource::UpdateData() // update data in derived class
{
   TR_DEBUG0( UI_SUPPORT, BIT_11, 0, "string_resource::UpdateData()" );
   if ( get_enable_app_update () == True )
        (*app_update)(); // function pointer for application update
   return ( True );
}





