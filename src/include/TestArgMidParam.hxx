///////////////////////////////////////////////////////////////////////////////
// Copyright (C) Trillium A Division of LTX 2001
//               ALL RIGHTS RESERVED
////////////////////////////////////////////////////////////////////////////////
// Author:      Julie Techasaratoole (juliet)
// Module:      TestArgMidParam.hxx
// Created:     Feb 05, 2001
// Description: Structure for Methed parameter that is a structure.  Now there
//              are only two structures -- one for Parametric Test and the other
//              for Functional Test.  This is internal structure uses by Test
//              object not by method writer.
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              02/05/01  JT.  Initial implementation by juliet
// 05/01/02  JT.  Redefinition of limit structure
// 08/02/02  JT.  Take out unused information in EV_TAMP_Description
////////////////////////////////////////////////////////////////////////////////
// Source: /vobs/src/4gl/class/mid/TestArgMidParam.cxx
////////////////////////////////////////////////////////////////////////////////

#if !defined(TESTARGMIDPARAM_HXX)
#define TESTARGMIDPARAM_HXX

// IMPORT -- STANDARD LIBRARIES ************************************************

#include <BaseSharedObject.hxx>
#if defined(PHASE_EXEC_LIB) || defined(PHASE_EXEC_TOOLS)
#include <evc_Pgid.hxx>
#endif
#include <expr.hxx>

#include <array_typedefs.hxx>
#include <Multi_Int32.hxx>

// IMPORT -- LOCAL LIBRARIES ***************************************************

// CONSTANT DECLARATION ********************************************************

// CLASS DECLARATION ***********************************************************

class EV_TAMP_Description : public BaseSharedObject
{
   public:
      EV_TAMP_Description( const char*         the_name,
                           const char*         the_desc );
      ~EV_TAMP_Description();

      const char* get_name() const { return my_name; };
      const char* get_desc() const { return my_desc; };

   private:
      sm_chrptr my_name;
      sm_chrptr my_desc;
};

class EVO_Bin;
class EV_TAMidParam : public BaseSharedObject
{
   public:
      enum type_enum { PARAMETRIC_TEST, FUNCTIONAL_TEST, LAST_TEST };
      enum arg_info_enum{ MAJOR_ID, MINOR_ID, TEST_RESULT, TEST_PINS, LOW_LIMIT,
			  HIGH_LIMIT, SIM_VALUE, UNITS, FAIL_BIN, TEST_TEXT,
			  LAST_FIELD };
      EV_TAMidParam( type_enum the_type, BaseSymbol* the_bso,
		     const SharedString* s1,
		     const SharedString* s2, 
		     const SharedString* s3,
		     const SharedString* s4,
		     const SharedString* s5 );
      EV_TAMidParam( const EV_TAMidParam& the_struct, BaseSymbol* the_bso,
		     const SharedString* s1,
		     const SharedString* s2, 
		     const SharedString* s3,
		     const SharedString* s4,
		     const SharedString* s5 );
      void Destruct() { SetVptr(); delete (EV_TAMidParam*)this; };

      EV_TAMidParam& operator=( const EV_TAMidParam& );

      BaseSymbol* get_base_symbol() const { return (BaseSymbol*)my_bso.dref();};
      
      type_enum   get_test_type() const { return my_ttype; };
      const char* type_name() const;

      Expr* alloc_expr( const char* the_name, Expr* the_expr = NULL );
      Expr* alloc_minor_id();
      Expr* alloc_test_rslt();
      Expr* alloc_test_pins();
      Expr* alloc_test_text();

      Expr* get_minor_id_ptr() const { return my_minor.dref(); };
      Expr* get_test_pins_ptr() const { return my_pins.dref(); };
      Expr* get_test_rslt_ptr() const { return my_rslt.dref(); };
      Expr* get_test_text_ptr() const { return my_text.dref(); };

      int         get_major_id() const { return my_major; };
      int         get_minor_id() const;
      EVO_Bin*    get_fail_bin() const;
      
      static void check_expr_default ( Expr* the_expr );
      static void set_expr ( Expr* the_expr, const char* the_value = NULL );
      void set_major_id ( int the_major );
      void set_minor_id ( const char* the_minor );
      void set_test_rslt( const char* the_rslt );
      void set_test_pins( const char* the_pins );
      void set_fail_bin ( EVO_Bin* the_bin );
      void set_test_text( const char* the_text );

      void init() { SetVptr(); init__vtl(); };
      void DebugDump( FILE* fout = stderr, int indent = 0 ) const
         { SetVptr(); DebugDump__vtl( fout, indent ); };
      const char* print_1line_info( int indent = 0 ) const
         { SetVptr(); return print_1line_info__vtl( indent ); };

   protected:
      void selective_deep_copy( const EV_TAMidParam& the_other,
				int b_and_s = 1 );
      void DebugDump_1st_part( FILE* fout, int indent ) const;
      void DebugDump_2nd_part( FILE* fout, int indent ) const;

      virtual ~EV_TAMidParam();

      virtual void init__vtl();
      virtual void DebugDump__vtl( FILE* fout = stderr, int indent = 0 ) const;
      virtual const char* print_1line_info__vtl( int indent = 0 ) const;

   private:
      const SharedString* GetSharedString( const char* the_str );

      void SetVptr() const;
      // sets the value of __vptr depending on the type of the test . The
      // implementation of this call is in a separate file 
      // (TestArgMidParamVptr.cxx). Note that this should *NEVER* be overloaded
      // by the derived classes. All of the virtual functions names will end
      // with __vtl. Note that these should never be called directly, but rather
      // throught the wrapper (above). Although this is a const member function,
      // it does modify some internal data (i.e. the vtable pointer). But this
      // does not affect the state of the object, so it is considered const.

      BaseSymbolPtr my_bso;
      SharedString     my_s1;
      SharedString     my_s2;
      SharedString     my_s3;
      SharedString     my_s4;
      SharedString     my_s5;
      
      type_enum     my_ttype;
      int           my_major;
      ExprPtr    my_minor; // EXPR_INTEGER
      ExprPtr    my_rslt;  // EXPR_ENUM
      ExprPtr    my_pins;  // EXPR_PIN
      EVO_BinPtr my_f_bin;
      ExprPtr    my_text;  // EXPR_STRING

      static EV_TAMP_DescriptionArray my_FIELD_INFO;
};
class EV_multi_Float;
class ev_multi_double;
class EV_ParamTest : public EV_TAMidParam
{
   public:
      EV_ParamTest( BaseSymbol* the_bso = NULL,
		    const SharedString* s1 = NULL,
		    const SharedString* s2 = NULL, 
		    const SharedString* s3 = NULL,
		    const SharedString* s4 = NULL,
		    const SharedString* s5 = NULL );
      EV_ParamTest( const EV_ParamTest& the_pt,
		    BaseSymbol* the_bso = NULL,
		    const SharedString* s1 = NULL,
		    const SharedString* s2 = NULL, 
		    const SharedString* s3 = NULL,
		    const SharedString* s4 = NULL,
		    const SharedString* s5 = NULL );

      EV_ParamTest& operator=( const EV_ParamTest& );

      void    set_type   ( const ExprType& the_type );
      boolean is_type_set() const;
      boolean is_type    ( const ExprType& the_type ) const;
      boolean is_unit    ( const char* the_unit ) const; // unit for expr
      const ExprType& get_type() const;
      const char*     get_unit() const; // for low, high, and sim_value expr

      Expr* alloc_low_limit ( const ExprType& the_type );
      Expr* alloc_high_limit( const ExprType& the_type );
      Expr* alloc_sim_value ( const ExprType& the_type );
      Expr* alloc_units     (); // always EXPR_STRING

      Expr* get_low_limit_ptr () const { return my_low.dref(); }
      Expr* get_high_limit_ptr() const { return my_high.dref(); }
      Expr* get_sim_value_ptr () const { return my_sim_v.dref(); }
      Expr* get_units_ptr     () const { return my_units.dref(); }

      // need to set the type above first before low, high, value and sim value
      // can be set
      boolean set_low_limit ( const char* the_low );
      boolean set_high_limit( const char* the_high );
      boolean set_sim_value ( const char* the_sim_v );
      boolean set_units     ( const char* the_units );

      const char* get_units() const;

   private:
      void deep_copy( const EV_ParamTest& the_other, int b_and_s = 1 );

      virtual void init__vtl();
      virtual void DebugDump__vtl( FILE* fout = stderr, int indent = 0 ) const;
      virtual const char* print_1line_info__vtl( int indent = 0 ) const;

      // the type of these expression depends on the selection at the time of
      // creating this object.  The type of these expressions are the same and
      // are set to one of the following EXPR_INTEGER, EXPR_REAL or
      // EXPR_ANY_REAL. (These info are gotten from EV_MidParam.)
      ExprPtr my_low;   // can be EXPR_INTEGER, EXPR_REAL, or EXPR_ANY_REAL
      ExprPtr my_high;  // can be EXPR_INTEGER, EXPR_REAL, or EXPR_ANY_REAL
      ExprPtr my_sim_v; // can be EXPR_INTEGER, EXPR_REAL, or EXPR_ANY_REAL
      ExprPtr my_units; // always EXPR_STRING
   protected:
      virtual ~EV_ParamTest();
};

//------------------------------------------------------------------------------

class EV_FuncTest : public EV_TAMidParam
{
   public:
      EV_FuncTest( BaseSymbol* the_bso = NULL,
		   const SharedString* s1 = NULL,
		   const SharedString* s2 = NULL, 
		   const SharedString* s3 = NULL,
		   const SharedString* s4 = NULL,
		   const SharedString* s5 = NULL );
      EV_FuncTest( const EV_FuncTest& the_ft,
		   BaseSymbol* the_bso = NULL,
		   const SharedString* s1 = NULL,
		   const SharedString* s2 = NULL, 
		   const SharedString* s3 = NULL,
		   const SharedString* s4 = NULL,
		   const SharedString* s5 = NULL );

      EV_FuncTest& operator=( const EV_FuncTest& );

      Expr* alloc_sim_value();
      Expr* get_sim_value_ptr() const { return my_sim_v.dref(); };

      boolean set_sim_value( const char* the_sim_v );

   private:
      void deep_copy( const EV_FuncTest& the_other, int b_and_s = 1 );

      virtual void init__vtl();
      virtual void DebugDump__vtl( FILE* fout = stderr, int indent = 0 ) const;
      virtual const char* print_1line_info__vtl( int indent = 0 ) const;

      ExprPtr my_sim_v; // always EXPR_BOOLEAN
   protected:
      virtual ~EV_FuncTest();
};

//------------------------------------------------------------------------------

class ev_ArrayOfTAMidParam : public BaseSharedObject
{
   public:
      ev_ArrayOfTAMidParam( EV_TAMidParam::type_enum the_type );
      ev_ArrayOfTAMidParam( EV_TAMidParam::type_enum the_type,
                            int min, int length );
      ~ev_ArrayOfTAMidParam();

      EV_TAMidParam& operator[]( int ii );
      int GetMin() const { return my_min; }
      int GetLen() const { return my_length; }
      EV_TAMidParam* GetElement( int ii );
      void SetElement( int ii, EV_TAMidParam* );
      void InsertElement( int ii, EV_TAMidParam* );
      void RemoveElement( int ii ); // for setting the element to SHMNULL
      void DeleteElement( int ii ); // delete element that is NULL


   private:
      int my_min;
      int my_length;
      EV_TAMidParamArray my_array;
      EV_TAMidParam::type_enum my_array_type;
}; // ArrayOfTAMidParam

// FUNCTION & PROCEUDRE DECLARATION ********************************************

// INLINE DEFINITIONS **********************************************************

//------------------------------------------------------------------------------

#endif // TESTARGMIDPARAM_HXX
