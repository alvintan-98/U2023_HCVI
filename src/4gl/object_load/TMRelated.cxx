////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      ObjProc_TMRelated.cxx
// Created:     Jan 09, 2007
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              01/09/07  rst  Initial implementation by rajanee
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <object_load.hxx>
#include <expr.hxx>
#include <Mid.hxx>
#include <HWT_Primitives.hxx>

// CONSTANT DECLARATION ********************************************************

// GLOBAL VARIABLE DECLARATION *************************************************

// CLASS IMPLEMENTATION ********************************************************

int installing_expression_enums( void )
{
   // Initialize the expression enumerations. Reading any file in $PATH that is
   // names either ExprEnums or ExprEnums.x where x is a single digit (0-9). 

   const char* file_name = "ExprEnums";
   ev_EnumInit( file_name, ( ev_ExprEnumType )SystemDefined );
   char buffer[30] = "";
   for( int ii=0; ii <= 9; ii++ )
   {
      sprintf( buffer,"%s.%d", EV_NS( file_name ), ii );
      ev_EnumInit( buffer, ( ev_ExprEnumType )SystemDefined );
   }

   // Initialize the register enumerations
   const char* reg_enum_name = "REG:";
   int enum_type	     = ev_EnumTypeLookup( reg_enum_name );
   if( enum_type >= 0 ) return 1;

   // count the registers because a max is needed in creating the enumeration type
   int max_enum = 0;
   int reg = 0;
   for( reg = 0; evH_reg_info[reg].reg_enum > 0; reg++ )
      if( evH_reg_info[reg].reg_enum > max_enum )
         max_enum = evH_reg_info[reg].reg_enum;

   enum_type = ev_EnumCreateType( reg_enum_name, max_enum+1, SystemDefined );
   if( enum_type > 0 )
      for( reg = 0; evH_reg_info[reg].reg_enum > 0; reg++ )
         ev_EnumAddElement( enum_type, evH_reg_info[reg].name,
                            evH_reg_info[reg].reg_enum );
   return 1;
} // installing_expression_enums */

//------------------------------------------------------------------------------
int install_method_configuration_N_library( boolean the_EIMProc = FALSE )
{
    int setup_configuration_control( const char* );
    setup_configuration_control( tr_sp->envif_filename );

    // Initialize TestMethods and Mids -- static
    evm_FundementalMid::DoAction( evm_FundementalMid::Mid_CheckBuildInfomation,
                                  the_EIMProc);
    if( TR_DEBUG0( GHOST, BIT_8, FALSE, "DebugDump of Mids before installation "
                   "into shared memory:" ))
       evm_FundementalMid::DoAction( evm_FundementalMid::Mid_DebugDump,
                                     the_EIMProc );
    evm_FundementalMid::DoAction( evm_FundementalMid::Mid_InstallIntoSharedMemory,
                                  the_EIMProc );
    evm_FundementalMid::DoAction( evm_FundementalMid::Mid_VerifySharedMemory,
                                  the_EIMProc );
    evm_FundementalMid::DoAction( evm_FundementalMid::Mid_ProcessStart,
                                  the_EIMProc);
    if( TR_DEBUG0( GHOST, BIT_9, FALSE, "DebugDump of Mids after installation "
                   "into shared memory and initialization:" ))
       evm_FundementalMid::DoAction( evm_FundementalMid::Mid_DebugDump,
                                     the_EIMProc);

    void install_from_shmem_mid( int the_foreman, const char* the_string );
    install_from_shmem_mid(( the_EIMProc ? 1 : 0 ), NULL );
    return 1;
} // install_method_configuration_N_library */

//------------------------------------------------------------------------------
extern int tr_sw_test_program;
int install_necessary_method_for_loading( void )
{
   const char* TESTER = "TESTER";
   const char* a_tst = getenv( TESTER );

   if( tr_sw_test_program )
   {
      void setup_TMPATH( const char* the_target,
                         const char* the_tester  = NULL,
                         const char* the_home    = NULL,
                         const char* the_ltxhome = NULL );
      setup_TMPATH( getenv( "TARGET_NAME" ), a_tst );
   }
   else
   {
      void evxInitEnvironment( const char*, char* );
      evxInitEnvironment( tr_sp->tester_name, NULL );
   }

   // Checking getenv( TESTER ) again because evxInitEnvironment might putenv
   if(( ObjectProcess::is_stand_alone() || tr_sw_test_program ) &&
      a_tst && a_tst[0] && strcmp( a_tst, EV_NS( getenv( TESTER ))))
   {
      static char buf[100] = "";
      sprintf( buf, "%s=%s", TESTER, a_tst );
      putenv( buf );
   }

   return ( installing_expression_enums() +
            install_method_configuration_N_library() );
} // install_necessary_method_for_loading */

//==============================================================================
