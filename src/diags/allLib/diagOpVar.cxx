//  File:     diagOpVar.cxx
//  Author:   Todd Kemmerling & RR Van Tuyl
//  Date:     6/15/93, 6/11/01


#include "diagOpVar.hxx"
#include "EVO_Option.hxx"

// This also works for EXPR_BOOLEAN
DiagOpVar::DiagOpVar(
	const char          *Name,
	ExprFundementalType  Type,
	int                  IntVal,
	const char*          file,
	int                  line)
{
	if (init(Name))
		return;

	// Opvar doesn't exist; use the passed-in values as the default.
	type = Type;
	real = double(IntVal);
}


DiagOpVar::DiagOpVar(
	const char          *Name,
	ExprFundementalType  Type,
	double               Real,
	const char*          file,
	int                  line)
{
	if (init(Name))
		return;

	type = Type;
	real = Real;
}


DiagOpVar::DiagOpVar(
	const char          *Name,
	ExprFundementalType  Type,
	EV_Pgid              Pgid,
	const char*          file,
	int                  line)
{
	if (init(Name))
		return;

	type = Type;
	pgid = Pgid;
}


// Returns true if the opvar already exists, otherwise false.
bool DiagOpVar::init(const char* Name)
{
	name = Name;
	opVar = NULL;

	if (Name && *Name && TR_SymbolExists(Name))
	{
		opVar = (EVO_Option*) TR_FindSymbol(Name);
		return true;
	}
	return false;
}

bool DiagOpVar::Boolean()
{
	bool retVal;
	if (opVar) {
		Expr *expr = opVar->GetContent();
		retVal = (expr->GetFundementalType() == EXPR_BOOLEAN) && (expr->GetIntValue() != 0);
	} else {
		retVal = (type                       == EXPR_BOOLEAN) && (real                != 0);
	}
	return retVal;
}

