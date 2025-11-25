//
// Copyright (C) Trillium A Division of LTX 1994
//               ALL RIGHTS RESERVED
//
// Author: Michael D. Carney 
// Module: PinGroupExpr.hxx
// Created: Jul 26, 1994
// Description:
//

#ifndef PINGROUPEXPR_HXX
#define PINGROUPEXPR_HXX

#include <rtm.hxx>
#include <BaseSharedObject.hxx>
#include <PinGroupData.hxx>
#include <expr.hxx>

#include <array_typedefs.hxx>
class EVO_PinGroupExpr
  : public Expr
{
  public:
    EVO_PinGroupExpr(BaseSymbol *parent,
		     const SharedString *s1 = NULL,
		     const SharedString *s2 = NULL,
		     const SharedString *s3 = NULL);

    EVO_PinGroupExpr(BaseSymbol *parent,
		     const char *file, int line);

    EVO_PinGroupExpr(EVO_PinGroupExpr &pge);
    EVO_PinGroupExpr(const EVO_PinGroupExpr &pge, BaseSymbol *parent,
		     const SharedString *s1 = NULL,
		     const SharedString *s2 = NULL,
		     const SharedString *s3 = NULL);
    EVO_PinGroupExpr(const EVO_PinGroupExpr &pge,
		     BaseSymbol *parent,
		     const char*file,
		     int line);
    ~EVO_PinGroupExpr();

    int GetPGID() const;
			// returns (int)Expr::GetValue()
    int GetJamPGID();
			// stores (int)Expr::GetValue() in old_pgid
			// does new_pgid = ev_PG_Allocate();
			// does ev_PG_Copy(old_pgid, new_pgid);
			// does a Expr::Jam((double)new_pgid)
			// returns new_pgid.
    void RestorePGID();
			// does int jam_pgid = (int)GetValue();
			// does ev_PG_Deallocate(jam_pgid);
			// does Expr::UnJam()
};

#endif
