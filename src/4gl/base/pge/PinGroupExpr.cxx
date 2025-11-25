

#include <PinGroupExpr.hxx>

EVO_PinGroupExpr::
EVO_PinGroupExpr(EVO_PinGroupExpr &pge)
  : Expr(pge)
{
}

EVO_PinGroupExpr::
EVO_PinGroupExpr(const EVO_PinGroupExpr &pge,
		 BaseSymbol *parent,
		 const char*file,
		 int line)
  : Expr(pge,BaseSymbolPtr(parent),file,line)
{
}

EVO_PinGroupExpr::
EVO_PinGroupExpr(const EVO_PinGroupExpr &pge,
		 BaseSymbol *parent,
		 const SharedString *s1,
		 const SharedString *s2,
		 const SharedString *s3)
  : Expr(pge,BaseSymbolPtr(parent), s1, s2, s3)
{
}

EVO_PinGroupExpr::
EVO_PinGroupExpr(BaseSymbol *parent, const SharedString *s1, const SharedString *s2, const SharedString *s3) :
	Expr(BaseSymbolPtr(parent),s1,s2,s3)
{
	tr_check_shm_sem_c CheckShm(__FILE__,__LINE__);

	FixType(EXPR_PIN);
	Jam((double)TR_NULL_PIN);
	SetStatusFlag(ExprStatusType(SYSTEM_DEFINED_TYPE | SYSTEM_DEFAULTED_VALUE));
}

EVO_PinGroupExpr::
EVO_PinGroupExpr(BaseSymbol *parent, const char *file, int line) :
	Expr(BaseSymbolPtr(parent),file,line)
{
	tr_check_shm_sem_c CheckShm(__FILE__,__LINE__);

	FixType(EXPR_PIN);
	Jam((double)TR_NULL_PIN);
	SetStatusFlag(ExprStatusType(SYSTEM_DEFINED_TYPE | SYSTEM_DEFAULTED_VALUE));
}

EVO_PinGroupExpr::
~EVO_PinGroupExpr()
{
	tr_check_shm_sem_c CheckShm(__FILE__,__LINE__);

	if (IsStatusFlagSet(JAM_ONLY))
		RestorePGID();
}

int EVO_PinGroupExpr::
GetPGID() const
{
	tr_check_shm_sem_c CheckShm(__FILE__,__LINE__);

	int rval = (int)Expr::GetValue();
	if ((IS_PGID(rval)) || (IS_PIN(rval)))
		return rval;
	else
		return TR_NULL_PIN;
}

int EVO_PinGroupExpr::
GetJamPGID()
{
	tr_check_shm_sem_c CheckShm(__FILE__,__LINE__);

	int pgid = ev_PG_Allocate(BASE_SHARED_SHMINFO, this);
	tr_assert(IS_PGID(pgid));

	Expr::SetJamOnly();
	Expr::Jam((double)pgid);
	return pgid;
}

void EVO_PinGroupExpr::
RestorePGID()
{
	tr_check_shm_sem_c CheckShm(__FILE__,__LINE__);

	int pgid = GetPGID();
	ev_PG_Deallocate(pgid);
	Expr::ResetJamOnly();
}

