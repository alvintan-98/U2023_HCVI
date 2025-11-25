
#include <Device.hxx>
#include "TestProg.hxx"

EVO_PinGroup::
EVO_PinGroup( const char* name)
  : BaseSymbol(name,EV_PIN_GROUP),
    PinExpr(), HiddenExpr()
{
    tr_check_shm_sem_c CheckShm(__FILE__,__LINE__);
    
    EVO_PinGroupExpr *expr = new(BASE_SYMBOL_SHMINFO) EVO_PinGroupExpr(this, EV_CURTP -> GetSharedStringTable ().Submit (EV_PIN_GROUP, "Value"));
    PinExpr		   = *expr;
    expr = new(BASE_SYMBOL_SHMINFO) EVO_PinGroupExpr(this);
    HiddenExpr		   = *expr;
    expr -> Change("PinGroupOf(.Value)");
    
    // D. Snitily, LTXtr11686 - If this object was created to overlay an existing one,
    // then an EV_NULL_SYMBOL was created as a place holder for the original object.
    // This function tells the ancestors to replace that EV_NULL_SYMBOL with this one.
    CheckNullReplace();
}

EVO_PinGroup::
EVO_PinGroup()
  : BaseSymbol(EV_PIN_GROUP),
    PinExpr(), HiddenExpr()
{
    tr_check_shm_sem_c CheckShm(__FILE__,__LINE__);

    EVO_PinGroupExpr *expr = new(BASE_SYMBOL_SHMINFO) EVO_PinGroupExpr(this, EV_CURTP -> GetSharedStringTable ().Submit (EV_PIN_GROUP, "Value"));
    PinExpr		   = *expr;
    expr = new(BASE_SYMBOL_SHMINFO) EVO_PinGroupExpr(this);
    HiddenExpr		   = *expr;
    expr -> Change("PinGroupOf(.Value)");
}

EVO_PinGroup::
EVO_PinGroup(const EVO_PinGroup &pg)
  : BaseSymbol(pg), PinExpr(), HiddenExpr()
{
    EVO_PinGroupExpr *pge = ((EVO_PinGroup&)pg).PinExpr.dref();
    if (pge != NULL)
    {
	PinExpr	= *new(BASE_SYMBOL_SHMINFO) EVO_PinGroupExpr(*pge);
	PinExpr->SetBasePointer(*this);
    	EVO_PinGroupExpr *expr = new(BASE_SYMBOL_SHMINFO) EVO_PinGroupExpr(this);
    	HiddenExpr		   = *expr;
    	expr -> Change("PinGroupOf(.Value)");
    }
}

EVO_PinGroup::
~EVO_PinGroup()
{
    tr_check_shm_sem_c CheckShm(__FILE__,__LINE__);

    EVO_PinGroupExpr *expr = PinExpr.dref();
    if (expr != NULL) {
    	delete expr;
    	PinExpr.SetNull(); 
    }
    expr = HiddenExpr.dref();
    if (expr != NULL) {
    	delete expr;
    	HiddenExpr.SetNull(); 
    }
}

int EVO_PinGroup::
GetGroupID()
{
    tr_check_shm_sem_c CheckShm(__FILE__,__LINE__);

    EVO_PinGroupExpr *expr = HiddenExpr.dref();
    if (expr != NULL)
	return expr->GetPGID();
    expr = PinExpr.dref();
    tr_assert(expr != NULL);
    return(expr->GetPGID());
}

EVO_PinGroupExpr *EVO_PinGroup::
GetExpr()
{
    tr_check_shm_sem_c CheckShm(__FILE__,__LINE__);

    return PinExpr.dref();
}

void EVO_PinGroup::
DebugDump__vtl(FILE *file, unsigned int indent, const char*)
const
{
    fprintf(file,
	    "%sDebugDump of EVO_PinGroup %s %s\n",
	    EV_NS(Indent(indent)),EV_NS(GetFullName()),EV_NS(to_cmd_line()));
    BaseSymbol::DebugDump__vtl(file,indent+2);
    fprintf(file,
	    "%sGroup=%s\n",
	    EV_NS(Indent(indent+1)),
	    EV_NS(((EVO_PinGroupExprPtr)PinExpr)->Id()));
    fprintf(file,
	    "%sHiddenGroup=%s\n",
	    EV_NS(Indent(indent+1)),
	    EV_NS(((EVO_PinGroupExprPtr)HiddenExpr)->Id()));
    fprintf(file,
	    "%sEnd of DebugDump of EVO_PinGroup %s\n",
	    EV_NS(Indent(indent)),EV_NS(GetFullName()));
}

