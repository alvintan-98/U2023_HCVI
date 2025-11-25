/***************************************************************************
        Copyright (C) Trillium A Division of LTX 1992. All rights reserved.

        File: UFMid_internal.cxx - Method Interface Desriptor code that
                implements the classes not seen by Method programmers.

// 12-18-98  RST  Adds ResyncToProcId
// 08-28-02  JT.  Initializes EVO_UFMid given the name to be multisite object.
//                This constructor, EVO_UFMid( name ), is only called when the
//                user called Cadence routine as a user function and since we
//                default all Cadence routine mids to multisite, why should this
//                be difference!!  Structure underneath is set to multisite.
 ***************************************************************************/

#include <UFMid_internal.hxx>

/*****************************************************************************************************
					EVO_UFMid
 *****************************************************************************************************/

#if PHASE_EXEC_LIB 
/*-------------------------------------------------
	EVO_UFMid constructor
  -------------------------------------------------*/
EVO_UFMid::
EVO_UFMid (evm_UFMidData & mid)
    : EVO_BaseMid (mid, EV_MID_USER_FUNC),
      FunctionFlags (mid.GetFunctionFlags ()),
      ClientExpressions (BASE_SYMBOL_SHMINFO),
      isMultiSite(mid.GetMethodSiteType() == MULTI_SITE_METHOD)
{
    TR_DEBUG2 (MID_UF, BIT_10, 0, "In EVO_UFMid::EVO_UFMid() this=%08x (%s)", this, GetFullName ());
    
    if (TR_DEBUG1 (MID_UF, BIT_11, 0, "In EVO_UFMid::EVO_UFMid(%s) - DebugDump:", GetFullName ())) {
	DebugDump__vtl (stderr, 2);
    }

};				       /* EVO_UFMid::EVO_UFMid() */

EVO_UFMid::
EVO_UFMid(const char* name)
    : EVO_BaseMid(name, EV_MID_USER_FUNC),
      FunctionFlags(evm_BaseUFMethod::EXECUTE),
      ClientExpressions(BASE_SYMBOL_SHMINFO),
      isMultiSite( MULTI_SITE_METHOD )
{
}

#endif

/*-------------------------------------------------
	EVO_UFMid destructor
  -------------------------------------------------*/
EVO_UFMid::
~EVO_UFMid ()
{
    TR_DEBUG2 (MID_UF, BIT_12, 0, "In EVO_UFMid::~EVO_UFMid() this=%08x (%s)", this, GetFullName ());

    if (TR_DEBUG1 (MID_UF, BIT_13, 0, "In EVO_UFMid::~EVO_UFMid(%s) - DebugDump:", GetFullName ())) {
	DebugDump__vtl (stderr, 2);
    }
    // D. Snitily, LTXsj20430: This NotifyClientExpressions is not sufficient.
    // It just tells the expr they need parse - but leaves the pointer to this user
    // function in the expr rpn list. Then when the expr destroys its rpn list it
    // will try to remove itself from this user function, which is already gone at
    // that point. Instead call reset which will destroy the rpn list.
    //   NotifyClientExpressions ();
    int max_client_expr_index = ClientExpressions.LargestDefined ();
    for (int i = 0; i <= max_client_expr_index; i++) {
       Expr *expr_ptr = ClientExpressions[i].dref ();
       
       if (expr_ptr)
	 // after we do this be sure not to reference this slot in ClientExpressions 
	 // again because this function will remove the expr from our list.
	 expr_ptr->Reset();
     }
};				       /* EVO_UFMid::~EVO_UFMid() */


/*-------------------------------------------------
	RemoveClientExpression()
  -------------------------------------------------*/
void EVO_UFMid::
RemoveClientExpression (Expr * new_expr)
{
    if (new_expr == NULL)
	return;
    int max_client_expr_index = ClientExpressions.LargestDefined ();
    for (int client_expr_index = 0; client_expr_index <= max_client_expr_index; client_expr_index++) {
	Expr *expr_ptr = ClientExpressions[client_expr_index].dref ();
	if (expr_ptr == new_expr)
	    ClientExpressions[client_expr_index].SetNull(); 
    }				       /* for client_expr_index */
};				       /* EVO_UFMid::RemoveClientExpression() */

/*-------------------------------------------------
	DebugDump__vtl()
  -------------------------------------------------*/
void EVO_UFMid::
DebugDump__vtl (FILE * fout, unsigned int indent, const char*)
const
{
    fprintf (fout, "%sDebugDump of EVO_UFMid this=%0*tx\n", EV_NS(Indent (indent)), int(sizeof(uintptr_t)<<1), (uintptr_t)this);//32_to_64 porting
    EVO_BaseMid::DebugDump__vtl (fout, indent + 1);
    fprintf (fout, "%sFunctionFlags=%08x,\tNumOfFlagsSet=%d:\n", EV_NS(BaseSymbol::Indent (indent + 1)), GetFunctionFlags (), NumOfFlagsSet ());
	int num_flags = evm_BaseUFMethod::NumOfFlags ();
	int ii = 0;
	for (ii = 0; ii < num_flags; ii++)
    fprintf (fout, "%sFunctionFlag #%d=%08x (%s)\n", EV_NS(BaseSymbol::Indent (indent + 2)), ii, GetFunctionFlag (ii),

    EV_NS(evm_BaseUFMethod::Name (GetFunctionFlag (ii))));

	int client_get_size = ClientExpressions.GetSize ();
	int client_largest = ClientExpressions.LargestDefined ();
    fprintf (fout, "%sClientExpressions: (GetSize=%d, LargestDefined=%d)\n", EV_NS(BaseSymbol::Indent (indent + 1)), client_get_size, client_largest);
	for (ii = 0; ii <= client_largest; ii++)
    fprintf (fout, "%sClient[%d]=%s\n", EV_NS(BaseSymbol::Indent (indent + 2)), ii, EV_NS(ClientExpressions[ii] -> Id ()));
    fprintf (fout, "%sEnd of DebugDump of EVO_UFMid\n", EV_NS(Indent (indent)));
};				       /* DebugDump() */

//------------------------------------------------------------------------------
void EVO_UFMid::unlinked_client_expression( const EVO_UFMid* the_ptr )
{
   int client_number = ClientExpressions.LargestDefined() + 1;
   for( int i = 0; i < client_number; i++ )
   {
      Expr* expr_ptr = ClientExpressions[ i ].dref();
      if( expr_ptr )
      {
          if( the_ptr )
              expr_ptr->unlinked_user_function( *the_ptr );
          else
              expr_ptr->unlinked_user_function();
      }
   }
   ClientExpressions.Zap();
} // EVO_UFMid::unlinked_client_expression */

//------------------------------------------------------------------------------
void EVO_UFMid::
#if defined(PHASE_EXEC_LIB) 
ResyncToProcId__vtl( int proc_id )
#else
ResyncToProcId__vtl( int)
#endif
{
} // EVO_UFMid::ResyncToProcId__vtl */

//
// Local Variables:
// c-file-style: "envision"
// End:
//
