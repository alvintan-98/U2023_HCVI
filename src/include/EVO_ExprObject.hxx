////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 1998
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Julie Techasaratoole (juliet)
// Module:      EVO_ExprObject.hxx
// Created:     Nov 17, 1998
//
// Description: An object contains a flexible list of valid expressions.
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              11/17/98  JT.  Initial implementation by juliet
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/src/4gl/class/symtab/EVO_ExprObject.cxx
//
////////////////////////////////////////////////////////////////////////////////

#if !defined(EVO_EXPROBJECT_HXX)
#define EVO_EXPROBJECT_HXX

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <symtab.hxx>

// CONSTANT DECLARATION ********************************************************

// CLASS DECLARATION ***********************************************************

class EVO_ExprObject : public BaseSymbol
{
   public:
      EVO_ExprObject( const char* the_name = NULL );
      EVO_ExprObject( const EVO_ExprObject& the_expr_obj );

      Expr* get_expression( int the_index );
      Expr* get_expression( const char* the_expr );

      int add_expression( const int the_array_size, const char** the_expr );
      int add_expression( const char* the_expr );

      int remove_expression( const int the_array_size, const char** the_expr );
      int remove_expression( const char* the_expr );
      
   protected:
      ~EVO_ExprObject();
   private:

      const SharedString* get_sharedstring( const char* the_name );
      int expression_exist( const char* the_expr, const SharedString* the_ss );
      
      virtual void DebugDump__vtl( FILE* file = stderr, unsigned int indent = 0,
                                   const char* selector = NULL ) const;
      
      ExprArray my_exprs; // a list of expressions that are parsable only
};

// FUNCTION & PROCEUDRE DECLARATION ********************************************

// INLINE DEFINITIONS **********************************************************

//------------------------------------------------------------------------------

#endif // EVO_EXPROBJECT_HXX
