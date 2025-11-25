
#include <symtab.hxx>

/* These are characters that might be in symbol names, so they need to be
supported here */
#define SPECIAL_NAME_CHARS ".:"
extern int ev_i_am_object_mgr;

void DumpingAncestorsStuffForDebug( const char*                         the_string,
				    const BaseSymbol*                   the_object,
				    const PointerKeeper<BaseStatusObj>& the_keeper )
{
   if( the_string && the_string[0] ) fprintf( stderr, "%s\n", the_string );
   for( int zz = 0; zz < the_keeper.get_last(); zz++ )
   {
      BaseSymbol* anc = ( BaseSymbol* )the_keeper[zz];
      if( anc )
	 fprintf( stderr, "  Keeper[%d] = %s(%s) of %s\n", zz, 
		  anc->GetFullName(), anc->to_cmd_line(), 
		  EV_NS( ev_GetTypeStr( anc->GetType() )));
   } // for zz

   if( the_object )
      for( int yy = 0; yy < the_object->NumAncestors(); yy++ )
      {
	 BaseSymbol* anc = ( BaseSymbol* )the_object->GetAncestor( yy );
	 if( anc )
	    fprintf( stderr, "  Ancestor[%d] = %s(%s) of %s\n", yy, 
		     anc->GetFullName(), anc->to_cmd_line(), 
		     EV_NS( ev_GetTypeStr( anc->GetType() )));
      }
} // DumpingAncestorsStuffForDebug */

//------------------------------------------------------------------------------
EVO_NullSymbol::
EVO_NullSymbol(const BaseSymbol &symbol)
  : BaseSymbol(symbol.GetFullName(),EV_NULL_SYMBOL,SPECIAL_NAME_CHARS),
    OldEVType(symbol.GetType() != EV_NULL_SYMBOL
              ? symbol.GetType()
              : (((EVO_NullSymbol*)&symbol)->GetOldType())),
    InsideMyDestructor(FALSE)
{
    // first copy the backarcs from symbol to this, dont allow duplicate
   PointerKeeper<BaseStatusObj> keeper( PointerKeeper<BaseStatusObj>::NO_DELETE );
   int num = symbol.NumAncestors();
   for( int ii = 0; ii < num; ii++ )
   {
      BaseStatusObj* anc = symbol.GetAncestor(ii);
      if( anc && ( anc->GetType() != EV_NULL_SYMBOL ))
      {
	 int pos = keeper.add_pointer_address( symbol.GetAncestor(ii) );
	 AddAncestor( keeper[pos] );
      }
   }

    // Now format a packet to send to the ancestors
    EVO_SubObjChangeData data(&symbol,this);
    // Now send the message to the parents. Switched from calling SetAncChange
    // to PostChange (08/13/93)
    // SetAncChange(this,EVO_Status::DeletedSubObj,&data);
    PostChange(EVO_Status::DeletedSubObj,&data);
    SetErr(EVO_Status::NotResolved);

    if( TR_DEBUG( BASE_SHARED_OBJECT, BIT_31, 0 ))
    {
       fprintf( stderr, "EVO_NullSymbol -- <%s(%s,%s)> vs <%s(%s,%s)>\n",
	       GetFullName(),  to_cmd_line(), 
	       EV_NS( ev_GetTypeStr( GetType() )), symbol.GetFullName(),
	       symbol.to_cmd_line(), EV_NS( ev_GetTypeStr( symbol.GetType() )));
       DumpingAncestorsStuffForDebug( NULL, this, keeper );
    }
    if( ev_i_am_object_mgr ) AncestorRemover( num, &keeper );
}

EVO_NullSymbol::
EVO_NullSymbol(const char *name, ev_type type)
  : BaseSymbol(name, EV_NULL_SYMBOL,SPECIAL_NAME_CHARS),OldEVType(type),
    InsideMyDestructor(FALSE)
{
    // In general, this constructor is used when encountering a forward
    // reference. 
    SetErr(EVO_Status::NotResolved);
}

EVO_NullSymbol::
~EVO_NullSymbol()
{
    BaseStatusObj *anc = NULL;
    InsideMyDestructor = TRUE;
    if (NumAncestors() > 0)
    {
        while ((anc = GetAncestor(0)) != NULL)
            // Make sure to delete the ancestors for this object so that the
            // BaseSymbol destructor will not try to create a NULL symbol
            // reference in them. 
            // D. Snitily - LTXsj20430:
            // Problem is that the EVO_NullSymbol::DelAncestor__vtl calls
            // this->Destruct when NumAncestors == 0... then when we get back 
            // to the top of this loop and call the GetAncestor() virtual
            // function again on our now fully destructed self guess what happens!!
            // So I added the InsideMyDestructor flag.
        {
            DelAncestor(anc);
        }
    }
    InsideMyDestructor = FALSE;
}

void EVO_NullSymbol::
DelAncestor__vtl(const BaseStatusObj *anc)
{
    TR_DEBUG2(SYMBOL_TABLE, BIT_5, FALSE,
              "ENTER EVO_NullSymbol::DelAncestor__vtl(anc=%s), this=%s",
              anc->Id(),Id());

    // capture this event so that if the count goes to zero, this object can be
    // deleted 
    BaseStatusObj::DelAncestor__vtl(anc);
     if (NumAncestors() == 0  &&  !InsideMyDestructor)
     {
       this->Destruct();
     }
    TR_DEBUG1(SYMBOL_TABLE, BIT_5, FALSE,
              "EXIT  EVO_NullSymbol::DelAncestor__vtl(), this=%s",
              to_cmd_line());  // If destruct, Id() will crashes
}

void EVO_NullSymbol::
DebugDump__vtl(FILE *file, unsigned int indent, const char*)
const
{
    fprintf(file,"%s%s\n",EV_NS(Indent(indent)),EV_NS(Id()));
    fprintf(file,"%sOldType = %s\n",
            EV_NS(Indent(indent+1)),
            EV_NS(ev_GetTypeStr(OldEVType)));
}
