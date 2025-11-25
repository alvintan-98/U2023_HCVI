////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 1998
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Julie Techasaratoole (juliet)
// Module:      EVO_ExprObject.cxx
// Created:     Nov 17, 1998
//
// Description: An object contains a flexible list of valid expressions.
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              11/17/98  JT.  Initial implementation by juliet
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************


// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <TestProg.hxx>
#include <EVO_ExprObject.hxx>

// CONSTANT DECLARATION ********************************************************

// GLOBAL VARIABLE DECLARATION *************************************************

// CLASS IMPLEMENTATION ********************************************************
// the_name - name of this object
EVO_ExprObject::EVO_ExprObject( const char* the_name )
   : BaseSymbol( the_name, EV_EXPR_OBJECT ),
     my_exprs(BASE_SYMBOL_SHMINFO)
{
} // EVO_ExprObject::EVO_ExprObject */

//------------------------------------------------------------------------------
// the_expr_obj - the object in which to copy from
EVO_ExprObject::EVO_ExprObject( const EVO_ExprObject& the_expr_obj )
   : BaseSymbol( the_expr_obj ),
     my_exprs( the_expr_obj.my_exprs, *this, BASE_SYMBOL_SHMINFO )
{
} // EVO_ExprObject::EVO_ExprObject */



//------------------------------------------------------------------------------
// add an expression, return 1 if added, 0 otherwise
// only expression that is parsable and is not already in the expression list
// is added
int EVO_ExprObject::add_expression( const char* the_expr )
{
   tr_check_shm_sem_c GetShmSem( __FILE__, __LINE__ );

   if(( the_expr == NULL ) || ( the_expr[0] == 0 )) return 0; // don't add empty
   
   const SharedString* ss = get_sharedstring( the_expr ); // get sharedstring

   int expr_exist = expression_exist( the_expr, ss );
   if( expr_exist == 1 ) return 0; // expression exist
   else if( expr_exist == 2 ) return 0; // invalid expression

   int size = my_exprs.LargestDefined() + 1;
   Expr* expr = my_exprs[size].dref();
   if( expr == NULL )
   {
      expr = new(BASE_SYMBOL_SHMINFO) Expr( *this, ss );
      if( expr == NULL ) return 0; // no adding, can't create expression

      boolean result = expr->Change( the_expr );
      if( result == TRUE )
         my_exprs[size] = *expr;
      else
         return 0; // no adding, not valid return value of expression given
   }
   else // we should never come here
   {
      boolean result = expr->Change( the_expr );
      if( result == FALSE )
      {  // no adding, not valid return value of expression given
         my_exprs.Zap( size ); // this is the last element, no need to squeeze
         delete expr;
         return 0;
      }
   }
   return 1; // add one expression
} // EVO_ExprObject::add_expression */


//------------------------------------------------------------------------------
// remove an expression from expression list, return 1 if successful and 0
// otherwise.  remove the expression that has input the same as the_expr from
// the list, uninstall expression from the expression table, and condence the
// list.
int EVO_ExprObject::remove_expression( const char* the_expr )
{
   tr_check_shm_sem_c GetShmSem( __FILE__, __LINE__ );
   
   int size = my_exprs.LargestDefined() + 1;
   for( int ii = 0; ii < size; ii++ )
   {
      Expr* temp_expr = my_exprs[ii].dref();
      if( temp_expr != NULL )
      {
         const char* temp = temp_expr->GetString();
         if(( temp != NULL ) && ( strcmp( temp, the_expr ) == 0 ))
         {  // found and delete the expression
            my_exprs.Zap( ii );
            my_exprs.Squeeze( ii );
            delete temp_expr;
            return 1;
         }
      }
   }
   return 0; // not found
} // EVO_ExprObject::remove_expression */

//------------------------------------------------------------------------------

EVO_ExprObject::~EVO_ExprObject()
{
   tr_check_shm_sem_c GetShmSem( __FILE__, __LINE__ );
   int size = my_exprs.LargestDefined() + 1;
   for( int ii = 0; ii < size; ii++ )
   {
      Expr* temp_expr = my_exprs[ii].dref();
      my_exprs.Zap( ii );
      delete temp_expr;
   }
} // EVO_ExprObject::~EVO_ExprObject */

//------------------------------------------------------------------------------
// get the shared string from the pool
const SharedString *EVO_ExprObject::get_sharedstring( const char* the_name )
{
   return EV_CURTP->GetSharedStringTable().Submit( EV_EXPR_OBJECT, the_name );
} // EVO_ExprObject::get_sharedstring */

//------------------------------------------------------------------------------
// check if the_expr exists on the expression table which all expressions in the
// list have installed the expression to.  return 1 if exist, 0 otherwise
int EVO_ExprObject::expression_exist( const char* the_expr,
                                      const SharedString* the_ss )
{
   Expr expr; // parse the expression
   if( expr.Change( the_expr ) == FALSE ) return 2; // invalid expression
   
   // check if the_expr already exists, if so, no add
   Expr* expr_in_table = GetExprTable().Lookup( &expr, *the_ss );

   if( expr_in_table != NULL ) return 1; // expression exist
   return 0;
} // EVO_ExprObject::expression_exist */

//------------------------------------------------------------------------------

void EVO_ExprObject::DebugDump__vtl( FILE* file, unsigned int indent,
                                     const char* ) const
{
   BaseSymbol::DebugDump__vtl(file,indent+2);

   int size = my_exprs.LargestDefined()+1;
   fprintf( file, "%smy_exprs: size = %d\n", EV_NS( Indent( indent )),
            size );
   for( int ii = 0; ii < size; ii++ )
   {
      Expr* temp_expr = my_exprs[ii].dref();
      if( temp_expr != NULL )
         fprintf( file, "%s%d = %s\n", EV_NS( Indent( indent + 2 )), ii,
                  EV_NS( temp_expr->Id() ));
   }
} // EVO_ExprObject::DebugDump__vtl */

//==============================================================================

