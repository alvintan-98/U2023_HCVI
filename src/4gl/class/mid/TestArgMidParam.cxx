////////////////////////////////////////////////////////////////////////////////
// Copyright (C) Trillium A Division of LTX 2001
//               ALL RIGHTS RESERVED
////////////////////////////////////////////////////////////////////////////////
// Author:      Julie Techasaratoole (juliet)
// Module:      TestArgMidParam.cxx
// Created:     Feb 05, 2001
// Description: Test argument structure for Methed parameter.  Now there are
//              only two test structures -- one for Parametric Test and the
//              other for Functional Test.  This is internal structure uses by
//              Test object not by method writer.
// History:
//   Date           Comments
// --------  ---  ------------------------------------------------
// 02/05/01  JT.  Initial implementation by juliet
// 03/19/01  JT.  Create individual field information inside EV_ParamTest
//                and EV_FuncTest class.  Create only 1 instant and only
//                when needed.
// 04/22/02  JT.  Redefinition of limit structure
// 08/02/02  JT.  Add support for various version of real with unit.  Also get
//                rid of unused information in EV_TAMP_Description.
// 06/05/03  JT.  Site() function needs value from all sites, not just enabled
//                the ones.
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- LOCAL LIBRARIES ***************************************************
#include <TestProg.hxx>

const char* NAME_MAJOR = "major_id";
const char* NAME_MINOR = "minor_id";
const char* NAME_RSLT  = "test_result";
const char* NAME_PINS  = "test_pins";
const char* NAME_LOW   = "low_limit";  // EV_ParamTest
const char* NAME_HIGH  = "high_limit"; // EV_ParamTest
const char* NAME_SIM_V = "sim_value";  // EV_ParamTest and EV_FuncTest
const char* NAME_UNITS = "units";      // EV_ParamTest
const char* NAME_F_BIN = "fail_bin";
const char* NAME_TEXT  = "test_text";

EV_TAMP_DescriptionArray EV_TAMidParam::my_FIELD_INFO( BASE_SHARED_SHMINFO );

//==============================================================================
EV_TAMP_Description::EV_TAMP_Description( const char* the_name,
                                          const char* the_desc )
   : BaseSharedObject(),
     my_name( the_name, BASE_SHARED_SHMINFO ),
     my_desc( the_desc, BASE_SHARED_SHMINFO )
{
} // EV_TAMP_Description::EV_TAMP_Description() */

//------------------------------------------------------------------------------
EV_TAMP_Description::~EV_TAMP_Description()
{
   if( !my_name.IsNull() ) my_name.free();
   if( !my_desc.IsNull() ) my_desc.free();
} // EV_TAMP_Description::~EV_TAMP_Description() */

//==============================================================================
EV_TAMidParam::EV_TAMidParam( type_enum the_type, BaseSymbol* the_bso,
			      const SharedString* s1, const SharedString* s2, 
			      const SharedString* s3, const SharedString* s4,
			      const SharedString* s5 )
   : BaseSharedObject(),
     my_s1( FALSE ),
     my_s2( FALSE ),
     my_s3( FALSE ),
     my_s4( FALSE ),
     my_s5( FALSE ),
     my_ttype ( the_type ),
     my_major( 0 ),
     my_minor(),
     my_rslt (),
     my_pins (),
     my_f_bin(),
     my_text ()
{
   tr_check_shm_sem_c CheckShm( __FILE__, __LINE__ );
   if (the_bso) my_bso = *the_bso;
   if( s1 ) my_s1 = *s1; 
   if( s2 ) my_s2 = *s2;
   if( s3 ) my_s3 = *s3; // if NULL, just leave it, so we know where to put the
   if( s4 ) my_s4 = *s4; // field name
   if( s5 ) my_s5 = *s5; // usually NULL
} // EV_TAMidParam::EV_TAMidParam( type_enum the_test_type ) */

//------------------------------------------------------------------------------
EV_TAMidParam::EV_TAMidParam( const EV_TAMidParam& the_struct,
			      BaseSymbol* the_bso, const SharedString* s1,
			      const SharedString* s2, const SharedString* s3,
			      const SharedString* s4, const SharedString* s5 )
   : BaseSharedObject( the_struct ),
     my_bso( *the_bso ),
     my_s1( FALSE ),
     my_s2( FALSE ),
     my_s3( FALSE ),
     my_s4( FALSE ),
     my_s5( FALSE ),
     my_ttype ( the_struct.my_ttype ),
     my_major( 0 ),
     my_minor(),
     my_rslt (),
     my_pins (),
     my_f_bin(),
     my_text ()
{
   tr_check_shm_sem_c CheckShm( __FILE__, __LINE__ );
   if( s1 ) my_s1 = *s1; 
   if( s2 ) my_s2 = *s2;
   if( s3 ) my_s3 = *s3; // if NULL, just leave it, so we know where to put the
   if( s4 ) my_s4 = *s4; // field name
   if( s5 ) my_s5 = *s5; // usually NULL
   selective_deep_copy( the_struct, 0 ); // don't copy bso and shared string
} // EV_TAMidParam::EV_TAMidParam( type_enum the_test_type ) */

//------------------------------------------------------------------------------
EV_TAMidParam::~EV_TAMidParam()
{
   tr_check_shm_sem_c CheckShm( __FILE__, __LINE__ );

   Expr* ee = my_minor.dref();
   if( ee ) delete ee;
   my_minor.SetNull();

   ee = my_rslt.dref();
   if( ee ) delete ee;
   my_rslt.SetNull();

   ee = my_pins.dref();
   if( ee ) delete ee;
   my_pins.SetNull();

   my_f_bin.SetNull();

   ee = my_text.dref();
   if( ee ) delete ee;
   my_text.SetNull();
} // EV_TAMidParam::~EV_TAMidParam() */

//------------------------------------------------------------------------------
void EV_TAMidParam::selective_deep_copy( const EV_TAMidParam& the_other,
					 int b_and_s )
{
   tr_check_shm_sem_c CheckShm( __FILE__, __LINE__ );

   if( b_and_s )
   {
      my_bso = the_other.my_bso;
      my_s1  = the_other.my_s1;
      my_s2  = the_other.my_s2;
      my_s3  = the_other.my_s3;
      my_s4  = the_other.my_s4;
      my_s5  = the_other.my_s5;
   }

   my_ttype = the_other.my_ttype;
   my_major = the_other.my_major;
   if( the_other.my_minor.dref() )
   {
      if( my_minor.dref() ) delete my_minor.dref();
      my_minor = alloc_expr( NAME_MINOR, the_other.my_minor.dref() );
   }
   if( the_other.my_rslt.dref() )
   {
      if( my_rslt.dref() ) delete my_rslt.dref();
      my_rslt = alloc_expr( NAME_RSLT, the_other.my_rslt.dref() );
   }
   if( the_other.my_pins.dref() )
   {
      if( my_pins.dref() ) delete my_pins.dref();
      my_pins = alloc_expr( NAME_PINS, the_other.my_pins.dref() );
   }
   if( the_other.my_f_bin.dref() ) my_f_bin = the_other.my_f_bin;
   if( the_other.my_text.dref() )
   {
      if( my_text.dref() ) delete my_text.dref();
      my_text = alloc_expr( NAME_TEXT, the_other.my_text.dref() );
   }
} // void EV_TAMidParam::selective_deep_copy( const EV_TAMidParam& the_other) */

//------------------------------------------------------------------------------
EV_TAMidParam& EV_TAMidParam::operator=( const EV_TAMidParam& the_other )
{
   selective_deep_copy( the_other, 0 ); // NOT copy bso or shared strings
   return *this;
} // EV_TAMidParam& EV_TAMidParam::operator=( const EV_TAMidParam& ) */

//------------------------------------------------------------------------------
const SharedString* EV_TAMidParam::GetSharedString( const char* str )
{
   BaseSymbol* bs = get_base_symbol();
   if( bs )
      return EV_CURTP->GetSharedStringTable().Submit( bs->GetType(),  str );
   else return EV_CURTP->GetSharedStringTable().Submit( EV_RESERVED_WORD, str );
} // const SharedString* EV_TAMidParam::GetSharedString( const char* str ) */

//------------------------------------------------------------------------------
const char* EV_TAMidParam::type_name() const
{
   tr_check_shm_sem_c CheckShm( __FILE__, __LINE__ );
   switch( get_test_type() )
   {
      case PARAMETRIC_TEST: return "Parametric Test";
      case FUNCTIONAL_TEST: return "Functional Test";
   }
   return "";
} // const char* type_name() const */

//------------------------------------------------------------------------------
Expr* EV_TAMidParam::alloc_expr( const char* the_str, Expr* the_ee )
{
   if( !the_str || !the_str[0] ) return NULL;

   SharedString* s1 = ( my_s1.IsNull() ? NULL : &my_s1 );
   SharedString* s2 = ( my_s2.IsNull() ? NULL : &my_s2 );
   SharedString* s3 = NULL;
   SharedString* s4 = NULL;
   SharedString* s5 = NULL; // always NULL

   // if my_s3 is null, there is no array or tag number
   if( my_s3.IsNull() )
      s3 = (SharedString*)GetSharedString( the_str );
   else // if my_s3 is NOT null, there is an array or tag number
   {
      s3 = &my_s3;
      s4 = (SharedString*)GetSharedString( the_str );
   }

   BaseSymbol* bs = get_base_symbol();
   Expr* ee = NULL;
   if( bs )
   {
      if( the_ee == NULL )
	 ee = new(BASE_SHARED_SHMINFO) Expr( *bs, s1, s2, s3, s4, s5 );
      else
	 ee = new(BASE_SHARED_SHMINFO) Expr( *the_ee, *bs, s1, s2, s3, s4, s5 );
   }
   else
      if( the_ee == NULL ) ee = new(BASE_SHARED_SHMINFO) Expr();
      else ee = new(BASE_SHARED_SHMINFO) Expr( *the_ee );

   if( ee ) ee->SetStatusFlag( SYSTEM_DEFINED_TYPE );
   return ee;
} // Expr* EV_TAMidParam::alloc_expr( const char* the_str ) */

//------------------------------------------------------------------------------
Expr* EV_TAMidParam::alloc_minor_id()
{
   tr_check_shm_sem_c CheckShmSem( __FILE__, __LINE__ );
   Expr* minor = my_minor.dref();
   if( minor == NULL )
   {
      minor = alloc_expr( NAME_MINOR );
      minor->FixType( EXPR_INTEGER );
      set_expr( minor );
      my_minor = *minor;
   }
   return minor;
} // Expr* EV_TAMidParam::alloc_minor_id() */

//------------------------------------------------------------------------------
Expr* EV_TAMidParam::alloc_test_pins()
{
   tr_check_shm_sem_c CheckShmSem( __FILE__, __LINE__ );
   Expr* pins = my_pins.dref();
   if( pins == NULL )
   {
      pins = alloc_expr( NAME_PINS );
      pins->FixType( EXPR_PIN );
      set_expr( pins );
      my_pins = *pins;
   }
   return pins;
} // Expr* EV_TAMidParam::alloc_test_pins() */

//------------------------------------------------------------------------------
Expr* EV_TAMidParam::alloc_test_rslt()
{
   tr_check_shm_sem_c CheckShmSem( __FILE__, __LINE__ );
   Expr* rslt = my_rslt.dref();
   if( rslt == NULL )
   {
      ExprType etype ("tm_rslt:");
      rslt = alloc_expr( NAME_RSLT );
      rslt->FixType( etype );
      rslt->JamType( etype );
      rslt->SetOutputExpr();
      set_expr( rslt );
      my_rslt = *rslt;
   }
   return rslt;
} // Expr* EV_TAMidParam::alloc_test_rslt() */

//------------------------------------------------------------------------------
Expr* EV_TAMidParam::alloc_test_text()
{
   tr_check_shm_sem_c CheckShmSem( __FILE__, __LINE__ );
   Expr* text = my_text.dref();
   if( text == NULL )
   {
      text = alloc_expr( NAME_TEXT );
      text->FixType( EXPR_STRING );
      set_expr( text );
      my_text = *text;
   }
   return text;
} // Expr* EV_TAMidParam::alloc_test_text() */

//------------------------------------------------------------------------------
int EV_TAMidParam::get_minor_id() const
{
   tr_check_shm_sem_c CheckShm( __FILE__, __LINE__ );
   return( my_minor.dref() ? my_minor.dref()->GetIntValue() : TR_NO_INT );
} // int EV_TAMidParam::get_minor_id() const */
   
//------------------------------------------------------------------------------
void EV_TAMidParam::check_expr_default( Expr* the_expr )
{
   if( the_expr )
   {
      const char *str = the_expr->GetString();
      if( the_expr->IsStatusFlagSet( OUTPUT_EXPR ))
      {
         if( str && strcmp(str, "#") == 0 )
            the_expr->SetStatusFlag( SYSTEM_DEFAULTED_VALUE );
      }
      else if( str == NULL || *str == '\0' )
         the_expr->SetStatusFlag( SYSTEM_DEFAULTED_VALUE );
   }
} // void EV_TAMidParam::check_expr_default( Expr* the_expr )

//------------------------------------------------------------------------------
void EV_TAMidParam::set_expr( Expr* the_expr, const char* the_value )
{
   if( the_expr )
   {
      the_expr->Change( the_value ? the_value : "" );
      check_expr_default( the_expr );
   }
} // void EV_TAMidParam::set_expr( Expr* the_expr, const char* the_value )

//------------------------------------------------------------------------------
void EV_TAMidParam::set_major_id( int the_major )
{
   tr_check_shm_sem_c CheckShm( __FILE__, __LINE__ );
   my_major = the_major;
} // void EV_TAMidParam::set_major_id( int the_major ) */

//------------------------------------------------------------------------------
void EV_TAMidParam::set_minor_id( const char* the_minor )
{
   tr_check_shm_sem_c CheckShm( __FILE__, __LINE__ );
   set_expr( alloc_minor_id(), the_minor );
} // void EV_TAMidParam::set_minor_id( int the_minor ) */

//------------------------------------------------------------------------------
void EV_TAMidParam::set_test_rslt( const char* the_rslt )
{
   tr_check_shm_sem_c CheckShm( __FILE__, __LINE__ );
   set_expr( alloc_test_rslt(), the_rslt );
} // void EV_TAMidParam::set_rslt( const char* the_rslt, ev_SiteNumber ) */

//------------------------------------------------------------------------------
void EV_TAMidParam::set_test_pins( const char* the_pins )
{
   tr_check_shm_sem_c CheckShm( __FILE__, __LINE__ );
   set_expr( alloc_test_pins(), the_pins );
} // void EV_TAMidParam::set_test_pins( const char* the_pins ) */

//------------------------------------------------------------------------------
void EV_TAMidParam::set_fail_bin( EVO_Bin* the_bin )
{
   tr_check_shm_sem_c CheckShm( __FILE__, __LINE__ );
   if( the_bin ) my_f_bin = *the_bin;
   else my_f_bin.SetNull();
} // void EV_TAMidParam::set_fail_bin( BaseSymbol* the_bin ) */

//------------------------------------------------------------------------------
void EV_TAMidParam::set_test_text( const char* the_text )
{
   tr_check_shm_sem_c CheckShm( __FILE__, __LINE__ );
   set_expr( alloc_test_text(), the_text );
} // void EV_TAMidParam::set_test text( const char* the_text ) */

//------------------------------------------------------------------------------
void EV_TAMidParam::init__vtl()
{
   tr_check_shm_sem_c CheckShm( __FILE__, __LINE__ );
   my_major = 0;
   set_expr( my_minor.dref() );
   set_expr( my_pins.dref() );
   set_expr( my_rslt.dref() );
   my_f_bin.SetNull();
   set_expr( my_text.dref() );
} // void EV_TAMidParam::init__vtl() */

//------------------------------------------------------------------------------
void EV_TAMidParam::DebugDump__vtl( FILE* fout, int indent ) const
{
   tr_check_shm_sem_c CheckShm( __FILE__, __LINE__ );
   DebugDump_1st_part( fout, indent );
   DebugDump_2nd_part( fout, indent );
} // void EV_TAMidParam::DebugDump__vtl( FILE* fout, int indent ) */

//------------------------------------------------------------------------------
void EV_TAMidParam::DebugDump_1st_part( FILE* fout, int indent ) const
{
   tr_check_shm_sem_c CheckShm( __FILE__, __LINE__ );
   if( !fout ) fout = stdout;
   fprintf( fout, "%stest_type  = %s\n", EV_NS( Indent( indent )),
            EV_NS( type_name() ));
   fprintf( fout, "%smajor_id   = %d\n", EV_NS( Indent( indent )),
	    my_major );
   Expr* ee = my_minor.dref();
   fprintf( fout, "%sminor_id   = %s\n", EV_NS( Indent( indent )),
            EV_NS( ee ? ee->Id() : "" ));
   ee = my_rslt.dref();
   fprintf( fout, "%stest_rslt  = %s\n", EV_NS( Indent( indent )),
            EV_NS( ee ? ee->Id() : "" ));
   ee = my_pins.dref();
   fprintf( fout, "%stest_pins  = %s\n", EV_NS( Indent( indent )),
            EV_NS( ee ? ee->Id() : "" ));
} // void EV_TAMidParam::DebugDump_1st_part( FILE* fout, int indent ) */

//------------------------------------------------------------------------------
void EV_TAMidParam::DebugDump_2nd_part( FILE* fout, int indent ) const
{
   tr_check_shm_sem_c CheckShm( __FILE__, __LINE__ );
   if( !fout ) fout = stdout;
   fprintf( fout, "%sfail_bin   = %s\n", EV_NS( Indent( indent )),
            EV_NS( my_f_bin.dref() ?
		   ( (BaseSymbol*)my_f_bin.dref() )->Id() : "" ));
   Expr* ee = my_text.dref();
   fprintf( fout, "%stest_text  = %s\n", EV_NS( Indent( indent )),
            EV_NS( ee ? ee->Id() : "" ));
} // void EV_TAMidParam::DebugDump_2nd_part( FILE* fout, int indent ) */

//------------------------------------------------------------------------------
const char* EV_TAMidParam::print_1line_info__vtl( int indent ) const
{
   tr_check_shm_sem_c CheckShm( __FILE__, __LINE__ );
   EV_String buffer;
   buffer.concat( Indent( indent ));
   buffer.concat( type_name() );
   buffer.concat( ": " );

   char buff[100];
   sprintf( buff, "major_id<%d>", my_major );
   buffer.concat( buff );

   if( my_minor.dref() )
   {
      sprintf( buff, ", minor_id<%d>", my_minor.dref()->GetIntValue() );
      buffer.concat( buff );
   }
   if( my_rslt.dref() )
   {
      sprintf( buff, "%s", "\0" );
      ev_SiteIterator Iter( EV_CURTP->GetEnabledSites() );
      ev_SiteNumber site = Iter.Start();
      ev_SiteNumber sn = site;
      for( ; Iter.Done() == FALSE; site = Iter.Next() )
      {
	 if( site != sn ) strcat( buff, "," );
	 strcat( buff, EV_NS( my_rslt.dref()->GetValue( NATURAL_FORMAT, 0, 
							site )));
      }
      buffer.concat( ", test_result<" );
      buffer.concat( buff );
      buffer.concat( ">" );
   }
   if( my_pins.dref() )
   {
      buffer.concat( ", test_pins<" );
      buffer.concat( my_pins.dref()->GetValue( NATURAL_FORMAT ));
      buffer.concat( ">" );
   }
   if( my_f_bin.dref() )
   {
      buffer.concat( ", fail_bin<" );
      buffer.concat(( (EVO_Bin*)my_f_bin.dref() )->GetName() );
      buffer.concat( ">" );
   }
   if( my_text.dref() )
   {
      buffer.concat( ", test_text<" );
      buffer.concat( my_text.dref()->GetValue( NATURAL_FORMAT ));
      buffer.concat( ">" );
   }
   return buffer;
} // const char* EV_TAMidParam::print_1line_info__vtl( int ) const */

//------------------------------------------------------------------------------
EVO_Bin *EV_TAMidParam::get_fail_bin() const
{
    return ((EVO_Bin*)my_f_bin.dref());
} // EVO_Bin *EV_TAMidParam::get_fail_bin() const*/

//==============================================================================
EV_ParamTest::EV_ParamTest( BaseSymbol* the_bso, const SharedString* s1,
			    const SharedString* s2, const SharedString* s3,
			    const SharedString* s4, const SharedString* s5 )
   : EV_TAMidParam( EV_TAMidParam::PARAMETRIC_TEST, the_bso, s1, s2, s3, s4, 
		    s5 ),
     my_low  (),
     my_high (),
     my_sim_v(),
     my_units()
{
   tr_check_shm_sem_c CheckShm( __FILE__, __LINE__ );
} // EV_ParamTest::EV_ParamTest() */

//------------------------------------------------------------------------------
EV_ParamTest::EV_ParamTest( const EV_ParamTest& the_pt, BaseSymbol* the_bso,
			    const SharedString* s1, const SharedString* s2, 
			    const SharedString* s3, const SharedString* s4,
			    const SharedString* s5 )
   : EV_TAMidParam( (const EV_TAMidParam&)the_pt, the_bso, s1, s2, s3, s4, s5 ),
     my_low  (),
     my_high (),
     my_sim_v(),
     my_units()
{
   if( the_bso || s1 || s2 || s3 || s4 || s5 )
      deep_copy( the_pt, 0 ); // don't copy base symbol and sharedstring
   else deep_copy( the_pt );
} // EV_ParamTest::EV_ParamTest( const EV_ParamTest& the_pt ) */

//------------------------------------------------------------------------------
EV_ParamTest::~EV_ParamTest()
{
   tr_check_shm_sem_c CheckShm( __FILE__, __LINE__ );
   Expr* ee = my_low.dref();
   if( ee ) delete ee;
   my_low.SetNull();

   ee = my_high.dref();
   if( ee ) delete ee;
   my_high.SetNull();

   ee = my_sim_v.dref();
   if( ee ) delete ee;
   my_sim_v.SetNull();

   ee = my_units.dref();
   if( ee ) delete ee;
   my_units.SetNull();
} // EV_ParamTest::~EV_ParamTest() */

//------------------------------------------------------------------------------
void EV_ParamTest::deep_copy( const EV_ParamTest& the_other, int b_and_s )
{
   tr_check_shm_sem_c CheckShm( __FILE__, __LINE__ );

   EV_TAMidParam::selective_deep_copy( the_other, b_and_s );
   if( the_other.my_low.dref() )
   {
      if( my_low.dref() ) delete my_low.dref();
      my_low = alloc_expr( NAME_LOW, the_other.my_low.dref() );
   }
   if( the_other.my_high.dref() )
   {
      if( my_high.dref() ) delete my_high.dref();
      my_high = alloc_expr( NAME_HIGH, the_other.my_high.dref() );
   }
   if( the_other.my_sim_v.dref() )
   {
      if( my_sim_v.dref() ) delete my_sim_v.dref();
      my_sim_v = alloc_expr( NAME_SIM_V, the_other.my_sim_v.dref() );
   }
   if( the_other.my_units.dref() )
   {
      if( my_units.dref() ) delete my_units.dref();
      my_units = alloc_expr( NAME_UNITS, the_other.my_units.dref() );
   }
} // void EV_ParamTest::deep_copy( const EV_ParamTest* the_other ) */

//------------------------------------------------------------------------------
EV_ParamTest& EV_ParamTest::operator=( const EV_ParamTest& the_other )
{
   deep_copy( the_other, 0 ); // don't want to copy symbol or shared strings
   return *this;
} // EV_ParamTest& EV_ParamTest::operator=( const EV_ParamTest& the_other ) */

//------------------------------------------------------------------------------
void EV_ParamTest::set_type( const ExprType& the_type )
{
   tr_check_shm_sem_c CheckShm( __FILE__, __LINE__ );
   if( the_type.IsAnyRealCompatible() )
   {
      /*Expr* ee =*/ alloc_low_limit( the_type );
      /*ee =*/ alloc_high_limit( the_type );
      /*ee =*/ alloc_sim_value( the_type );
      /*ee =*/ alloc_units();
   }
} // void EV_ParamTest::set_type( const ExprType& the_type ) */

//------------------------------------------------------------------------------
boolean EV_ParamTest::is_type_set() const
{
   tr_check_shm_sem_c CheckShm( __FILE__, __LINE__ );
   if( my_low.dref() == NULL ) return FALSE;
   ExprType& type = my_low.dref()->GetExprType();
   return( type.IsAnyRealCompatible() );
} // boolean EV_ParamTest::is_type_set() const */

//------------------------------------------------------------------------------
boolean EV_ParamTest::is_type( const ExprType& the_type ) const
{
   tr_check_shm_sem_c CheckShm( __FILE__, __LINE__ );
   if( my_low.dref() == NULL ) return FALSE;
   ExprFundementalType type = my_low.dref()->GetFundementalType();
   return( type == the_type.GetType() );
} // boolean EV_ParamTest::is_type( const ExprType& the_type ) const */

//------------------------------------------------------------------------------
boolean EV_ParamTest::is_unit( const char* the_unit ) const
{
   tr_check_shm_sem_c CheckShm( __FILE__, __LINE__ );
   if( my_low.dref() == NULL ) return FALSE;
   const char* unit = my_low.dref()->GetUnit();
   if( the_unit && unit && ( strcmp( unit, the_unit ) == 0 ))
      return TRUE;
   if((( the_unit == NULL ) || ( the_unit[0] == '\0' )) &&
      (( unit == NULL ) || ( unit[0] == '\0' )))
      return TRUE; // no unit
   return FALSE;
} // boolean EV_ParamTest::is_unit( const char* the_unit ) */

//------------------------------------------------------------------------------
const char* EV_ParamTest::get_unit() const
{
   tr_check_shm_sem_c CheckShm( __FILE__, __LINE__ );
   return( my_low.dref() ? my_low.dref()->GetUnit() : "" );
} // const char* EV_ParamTest::get_unit() const */

//------------------------------------------------------------------------------
const ExprType& EV_ParamTest::get_type() const
{
   tr_check_shm_sem_c CheckShm( __FILE__, __LINE__ );
   return( my_low.dref() ? my_low.dref()->GetExprType() : ExprType::NIL );
} // const ExprType& EV_ParamTest::get_type() const */

//------------------------------------------------------------------------------
Expr* EV_ParamTest::alloc_low_limit( const ExprType& the_type )
{
   tr_check_shm_sem_c CheckShmSem( __FILE__, __LINE__ );
   Expr* low = my_low.dref();
   if( low == NULL )
   {
      low = alloc_expr( NAME_LOW );
      low->FixType( the_type );
      set_expr( low );
      my_low = *low;
   }
   else
   {
      low->FixType( the_type );
      check_expr_default( low );
   }
   return low;
} // Expr* EV_TAMidParam::alloc_low() */

//------------------------------------------------------------------------------
Expr* EV_ParamTest::alloc_high_limit( const ExprType& the_type )
{
   tr_check_shm_sem_c CheckShmSem( __FILE__, __LINE__ );
   Expr* high = my_high.dref();
   if( high == NULL )
   {
      high = alloc_expr( NAME_HIGH );
      high->FixType( the_type );
      set_expr( high );
      my_high = *high;
   }
   else
   {
      high->FixType( the_type );
      check_expr_default( high );
   }
   return high;
} // Expr* EV_TAMidParam::alloc_high() */

//------------------------------------------------------------------------------
Expr* EV_ParamTest::alloc_sim_value( const ExprType& the_type )
{
   tr_check_shm_sem_c CheckShmSem( __FILE__, __LINE__ );
   Expr* sim_value = my_sim_v.dref();
   if( sim_value == NULL )
   {
      sim_value = alloc_expr( NAME_SIM_V );
      sim_value->FixType( the_type );
      set_expr( sim_value );
      my_sim_v = *sim_value;
   }
   else
   {
      sim_value->FixType( the_type );
      check_expr_default( sim_value );
   }
   return sim_value;
} // Expr* EV_TAMidParam::alloc_sim_value() */

//------------------------------------------------------------------------------
Expr* EV_ParamTest::alloc_units()
{
   tr_check_shm_sem_c CheckShmSem( __FILE__, __LINE__ );
   Expr* units = my_units.dref();
   if( units == NULL )
   {
      units = alloc_expr( NAME_UNITS );
      units->FixType( EXPR_STRING );
      set_expr( units );
      my_units = *units;
   }
   return units;
} // Expr* EV_TAMidParam::alloc_units() */

//------------------------------------------------------------------------------
// need to set the type above first before low, high, value and sim value
// can be set
boolean EV_ParamTest::set_low_limit( const char* the_low )
{
   tr_check_shm_sem_c CheckShm( __FILE__, __LINE__ );
   Expr* low = my_low.dref();
   if( !is_type_set() || low == NULL )
   {
      Expr ee( the_low );
      set_type( ee.GetExprType() );
      low = my_low.dref();
   }
   set_expr( low, the_low );
   return low != NULL;
} // boolean EV_ParamTest::set_low_limit( const char* ) */

//------------------------------------------------------------------------------
boolean EV_ParamTest::set_high_limit( const char* the_high )
{
   tr_check_shm_sem_c CheckShm( __FILE__, __LINE__ );
   Expr* high = my_high.dref();
   if( !is_type_set() || high == NULL )
   {
      Expr ee( the_high );
      set_type( ee.GetExprType() );
      high = my_high.dref();
   }
   set_expr( high, the_high );
   return high != NULL;
} // boolean EV_ParamTest::set_high_limit( const char* ) */

//------------------------------------------------------------------------------
boolean EV_ParamTest::set_sim_value( const char* the_sim_v )
{
   tr_check_shm_sem_c CheckShm( __FILE__, __LINE__ );
   Expr* sim_v = my_sim_v.dref();
   if( !is_type_set() || sim_v == NULL )
   {
      Expr ee( the_sim_v );
      set_type( ee.GetExprType() );
      sim_v = my_sim_v.dref();
   }
   set_expr( sim_v, the_sim_v );
   return sim_v != NULL;
} // boolean EV_ParamTest::set_sim_value( const char* ) */

//------------------------------------------------------------------------------
boolean EV_ParamTest::set_units( const char* the_value )
{
   tr_check_shm_sem_c CheckShm( __FILE__, __LINE__ );
   Expr* units = alloc_units();
   set_expr( units, the_value );
   return units != NULL;
} // boolean EV_ParamTest::set_units( const char* ) */


//------------------------------------------------------------------------------
const char* EV_ParamTest::get_units() const
{
   tr_check_shm_sem_c CheckShm( __FILE__, __LINE__ );
   Expr* units = my_units.dref();
   if( units ) return( units->GetValue( NATURAL_FORMAT ));
   else return NULL;
} // const char* EV_ParamTest::get_units() const */

//------------------------------------------------------------------------------
void EV_ParamTest::init__vtl()
{
   tr_check_shm_sem_c CheckShm( __FILE__, __LINE__ );
   EV_TAMidParam::init__vtl();
   set_expr( my_low.dref() );
   set_expr( my_high.dref() );
   set_expr( my_sim_v.dref() );
   set_expr( my_units.dref() );
} // void EV_ParamTest::init__vtl() */

//------------------------------------------------------------------------------
void EV_ParamTest::DebugDump__vtl( FILE* fout, int indent ) const
{
   tr_check_shm_sem_c CheckShm( __FILE__, __LINE__ );
   if( !fout ) return;
   EV_TAMidParam::DebugDump_1st_part( fout, indent );
   fprintf( fout, "%slow_limit  = %s\n", EV_NS( Indent( indent )),
            EV_NS( my_low.dref() ? my_low.dref()->Id() : "" ));
   fprintf( fout, "%shigh_limit = %s\n", EV_NS( Indent( indent )),
            EV_NS( my_high.dref() ? my_high.dref()->Id() : "" ));
   fprintf( fout, "%ssim_value  = %s\n", EV_NS( Indent( indent )),
            EV_NS( my_sim_v.dref() ? my_sim_v.dref()->Id() : "" ));
   fprintf( fout, "%sunits      = %s\n", EV_NS( Indent( indent )),
            EV_NS( my_units.dref() ? my_units.dref()->Id() : "" ));
   EV_TAMidParam::DebugDump_2nd_part( fout, indent );
} // void EV_ParamTest::DebugDump__vtl( FILE* fout, int indent ) */

//------------------------------------------------------------------------------
const char* EV_ParamTest::print_1line_info__vtl( int indent ) const
{
   tr_check_shm_sem_c CheckShm( __FILE__, __LINE__ );
   EV_String buffer;
   buffer.concat( Indent( indent ));
   buffer.concat( EV_TAMidParam::print_1line_info__vtl() );
   buffer.concat( ", " );

   EV_String l_buff( "low_limit<" );
   EV_String h_buff( "high_limit<" );
   EV_String s_buff( "sim_limit<" );
   char buff[100];
   if( is_type( EXPR_INTEGER ))
   {
      ev_SiteIterator Iter( EV_CURTP->GetEnabledSites() );
      ev_SiteNumber site = Iter.Start();
      ev_SiteNumber sn = site;
      for( ; Iter.Done() == FALSE; site = Iter.Next() )
      {
	 if( site != sn )
	 {
	    l_buff.concat( "," );
	    h_buff.concat( "," );
	    s_buff.concat( "," );
	 }
	 if( my_low.dref() )
	 {
	    int low = my_low.dref()->GetIntValue( site );
	    sprintf( buff, "%d", low );
	    l_buff.concat( buff );
	 }
	 if( my_high.dref() )
	 {
	    int high = my_high.dref()->GetIntValue( site );
	    sprintf( buff, "%d", high );
	    h_buff.concat( buff );
	 }
	 if( my_sim_v.dref() )
	 {
	    int sim = my_sim_v.dref()->GetIntValue( site );
	    sprintf( buff, "%d", sim );
	    s_buff.concat( buff );
	 }
      }
   }
   else
   {
      ev_SiteIterator Iter( EV_CURTP->GetEnabledSites() );
      ev_SiteNumber site = Iter.Start();
      ev_SiteNumber sn = site;
      for( ; Iter.Done() == FALSE; site = Iter.Next() )
      {
	 if( site != sn )
	 {
	    l_buff.concat( "," );
	    h_buff.concat( "," );
	    s_buff.concat( "," );
	 }
	 const char* unit;
	 if( my_low.dref() )
	 {
	    unit = my_low.dref()->GetUnit();
	    double low  = my_low.dref()->GetValue( site );
	    sprintf( buff, "%10.10g%s", low, EV_NS( unit ));
	    l_buff.concat( buff );
	 }
	 if( my_high.dref() )
	 {
	    unit = my_high.dref()->GetUnit();
	    double high = my_high.dref()->GetValue( site );
	    sprintf( buff, "%10.10g%s", high, EV_NS( unit ));
	    h_buff.concat( buff );
	 }
	 if( my_sim_v.dref() )
	 {
	    unit = my_sim_v.dref()->GetUnit();
	    double sim  = my_sim_v.dref()->GetValue( site );
	    sprintf( buff, "%10.10g%s", sim, EV_NS( unit ));
	    s_buff.concat( buff );
	 }
      }
   }
   l_buff.concat( ">, " );
   h_buff.concat( ">, " );
   s_buff.concat( ">, " );
   buffer.concat( l_buff );
   buffer.concat( h_buff );
   buffer.concat( s_buff );
   if( my_units.dref() )
   {
      buffer.concat( "units<" );
      buffer.concat( my_units.dref()->GetValue( NATURAL_FORMAT ));
      buffer.concat( ">" );
   }

   return (const char*)buffer;
} // const char* EV_ParamTest::print_line_info__vtl( int ) const */

//==============================================================================
EV_FuncTest::EV_FuncTest( BaseSymbol* the_bso, const SharedString* s1,
			  const SharedString* s2, const SharedString* s3,
			  const SharedString* s4, const SharedString* s5 )
   : EV_TAMidParam( EV_TAMidParam::FUNCTIONAL_TEST, the_bso, s1, s2, s3, s4,
		    s5 ),
     my_sim_v()
{
   tr_check_shm_sem_c CheckShm( __FILE__, __LINE__ );
} // EV_FuncTest::EV_FuncTest() */

//------------------------------------------------------------------------------
EV_FuncTest::EV_FuncTest( const EV_FuncTest& the_ft, BaseSymbol* the_bso,
			  const SharedString* s1, const SharedString* s2, 
			  const SharedString* s3, const SharedString* s4,
			  const SharedString* s5 )
   : EV_TAMidParam( (const EV_FuncTest&)the_ft, the_bso, s1, s2, s3, s4, s5 ),
     my_sim_v()
{
   tr_check_shm_sem_c CheckShm( __FILE__, __LINE__ );
   if( the_ft.my_sim_v.dref() )
      my_sim_v = alloc_expr( NAME_SIM_V, the_ft.my_sim_v.dref() );
} // EV_FuncTest::EV_FuncTest( const EV_FuncTest& the_ft ) */

//------------------------------------------------------------------------------
EV_FuncTest::~EV_FuncTest()
{
   tr_check_shm_sem_c CheckShm( __FILE__, __LINE__ );
   Expr* ee = my_sim_v.dref();
   if( ee ) delete ee;
   my_sim_v.SetNull();
} // EV_FuncTest::~EV_FuncTest() */

//------------------------------------------------------------------------------
void EV_FuncTest::deep_copy( const EV_FuncTest& the_other, int b_and_s )
{
   tr_check_shm_sem_c CheckShm( __FILE__, __LINE__ );
   EV_TAMidParam::selective_deep_copy( the_other, b_and_s );
   if( the_other.my_sim_v.dref() )
   {
      if( my_sim_v.dref() ) delete my_sim_v.dref();
      my_sim_v = alloc_expr( NAME_SIM_V, the_other.my_sim_v.dref() );
   }
} // void EV_FuncTest::deep_copy( const EV_FuncTest* the_other ) */

//------------------------------------------------------------------------------
EV_FuncTest& EV_FuncTest::operator=( const EV_FuncTest& the_other )
{
   deep_copy( the_other, 0 ); // don't want to copy symbol or shared strings
   return *this;
} // EV_FuncTest& EV_FuncTest::operator=( const EV_FuncTest& the_other ) */

//------------------------------------------------------------------------------
Expr* EV_FuncTest::alloc_sim_value()
{
   tr_check_shm_sem_c CheckShmSem( __FILE__, __LINE__ );
   Expr* sim_v = my_sim_v.dref();
   if( sim_v == NULL )
   {
      sim_v = alloc_expr( NAME_SIM_V );
      sim_v->FixType( EXPR_BOOLEAN );
      set_expr( sim_v );
      my_sim_v = *sim_v;
   }
   return sim_v;
} // Expr* EV_FuncTest::alloc_sim_pass() */

//------------------------------------------------------------------------------
boolean EV_FuncTest::set_sim_value( const char* the_sim_v )
{
   tr_check_shm_sem_c CheckShm( __FILE__, __LINE__ );
   Expr* sim_v = alloc_sim_value();
   set_expr( sim_v, the_sim_v );
   return sim_v != NULL;
} // boolean EV_FuncTest::set_sim_value( const char* the_sim_v ) */

//------------------------------------------------------------------------------
void EV_FuncTest::init__vtl()
{
   tr_check_shm_sem_c CheckShm( __FILE__, __LINE__ );
   EV_TAMidParam::init__vtl();
   set_expr( my_sim_v.dref() );
} // void EV_FuncTest::init__vtl() */

//------------------------------------------------------------------------------
void EV_FuncTest::DebugDump__vtl( FILE* fout, int indent ) const
{
   tr_check_shm_sem_c CheckShm( __FILE__, __LINE__ );
   if( !fout ) return;
   EV_TAMidParam::DebugDump_1st_part( fout, indent );
   fprintf( fout, "%ssim_value  = %s\n", EV_NS( Indent( indent )),
            EV_NS( my_sim_v.dref() ? my_sim_v.dref()->Id() : "" ));
   EV_TAMidParam::DebugDump_2nd_part( fout, indent );
} // void EV_ParamTest::DebugDump__vtl( FILE* fout, int indent ) */

//------------------------------------------------------------------------------
const char* EV_FuncTest::print_1line_info__vtl( int indent ) const
{
   tr_check_shm_sem_c CheckShm( __FILE__, __LINE__ );
   EV_String buffer;
   buffer.concat( Indent( indent ));
   buffer.concat( EV_TAMidParam::print_1line_info__vtl() );
   if( my_sim_v.dref() )
   {
      buffer.concat( "sim_value<" );
      ev_SiteIterator Iter( EV_CURTP->GetEnabledSites() );
      ev_SiteNumber site = Iter.Start();
      ev_SiteNumber sn = site;
      for( ; Iter.Done() == FALSE; site = Iter.Next() )
      {
	 if( site != sn ) buffer.concat( "," );
	 buffer.concat( my_sim_v.dref()->GetValue( NATURAL_FORMAT, 0, site ));
      }
      buffer.concat( ">" );
   }
   return (const char*)buffer;
} // void EV_FuncTest::print_1line_info__vtl( int ) const */

//==============================================================================
ev_ArrayOfTAMidParam::ev_ArrayOfTAMidParam( EV_TAMidParam::type_enum the_type )
   : BaseSharedObject(),
     my_array( BASE_SHARED_SHMINFO ),
     my_min( 0 ),
     my_length( 0 ),
     my_array_type( the_type )
{
   tr_check_shm_sem_c CheckShm( __FILE__, __LINE__ );
} // ev_ArrayOfTAMidParam::ev_ArrayOfTAMidParam(...) */

//------------------------------------------------------------------------------
ev_ArrayOfTAMidParam::ev_ArrayOfTAMidParam( EV_TAMidParam::type_enum the_type,
                                            int min, int length )
   : BaseSharedObject(),
     my_array( BASE_SHARED_SHMINFO ),
     my_min( min ),
     my_length( length ),
     my_array_type( the_type )
{
   tr_check_shm_sem_c CheckShm( __FILE__, __LINE__ );
} // ev_ArrayOfTAMidParam::ev_ArrayOfTAMidParam(...) */

//------------------------------------------------------------------------------
ev_ArrayOfTAMidParam::~ev_ArrayOfTAMidParam()
{
   tr_check_shm_sem_c CheckShm( __FILE__, __LINE__ );
} // ev_ArrayOfTAMidParam::~ev_ArrayOfTAMidParam() */

//------------------------------------------------------------------------------
EV_TAMidParam& ev_ArrayOfTAMidParam::operator[]( int ii )
{
   tr_check_shm_sem_c CheckShm( __FILE__, __LINE__ );
   tr_assert(( ii >= my_min ) && ( ii < ( my_min + my_length )));
   return *(my_array[ii - my_min].dref());
} // EV_TAMidParam& ev_ArrayOfTAMidParam::operator[]( int ii ) */

//------------------------------------------------------------------------------
EV_TAMidParam* ev_ArrayOfTAMidParam::GetElement( int ii )
{
   tr_check_shm_sem_c CheckShm( __FILE__, __LINE__ );
   tr_assert(( ii >= my_min ) && ( ii < ( my_min + my_length )));
   return my_array[ii - my_min].dref();
} // EV_TAMidParam* ev_ArrayOfTAMidParam::GetElement( int ii ) */

//------------------------------------------------------------------------------
void ev_ArrayOfTAMidParam::SetElement( int ii, EV_TAMidParam* pt )
{
   tr_check_shm_sem_c CheckShm( __FILE__, __LINE__ );

   my_length = ( ii >= my_min + my_length ? ( ii - my_min ) + 1 : my_length );
   if( pt ) my_array[ii - my_min] = *pt;
   else my_array[ii - my_min].SetNull();
} // void ev_ArrayOfTAMidParam::SetElement( int ii, EV_TAMidParam* pt ) */

//------------------------------------------------------------------------------
void ev_ArrayOfTAMidParam::InsertElement( int ii, EV_TAMidParam* pt )
{
   tr_check_shm_sem_c CheckShm( __FILE__, __LINE__ );

   my_array.Skootch( ii - my_min );
   my_length = ( ii >= my_min + my_length ? ( ii - my_min ) + 1 :
		 my_length + 1 );
   if( pt ) my_array[ii - my_min] = *pt;
   else my_array[ii - my_min].SetNull();
} // void ev_ArrayOfTAMidParam::InsertElement( int, EV_TAMidParam* )*/

//------------------------------------------------------------------------------
void ev_ArrayOfTAMidParam::RemoveElement( int ii )
{
   tr_check_shm_sem_c CheckShm( __FILE__, __LINE__ );

   tr_assert(( ii >= my_min ) && ( ii <= ( my_min + my_length )));

   my_array[ii - my_min].SetNull();
} // void ev_ArrayOfTAMidParam::RemoveElement( int ii ) */

//------------------------------------------------------------------------------
void ev_ArrayOfTAMidParam::DeleteElement( int ii )
{
   tr_check_shm_sem_c CheckShm( __FILE__, __LINE__ );
	
   tr_assert(( ii >= my_min ) && ( ii <= ( my_min + my_length )));
   tr_assert( my_array[ii - my_min].dref() == NULL );
	
   my_array.Squeeze( ii - my_min );
   my_length--;
} // void ev_ArrayOfTAMidParam::DeleteElement( int ii ) */

//==============================================================================
