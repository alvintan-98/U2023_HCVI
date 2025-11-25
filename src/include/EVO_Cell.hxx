#ifndef EVO_CELL_HXX
#define EVO_CELL_HXX

/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1990. All rights reserved.

	Module: <name and brief description>

	Created: <date and author>

	Purpose: <a description for someone who doesn't know what
		this module does, or why it was developed>

	Example: <show how it is used>

	Performance: <time and / or space measurements>

	Bugs:	<if you know any, describe them here>

	Limitations & Side effects: <cautions to the user>

	Coding and Maintenance Information: <notes to however may maintain this>

	History:
		<Short entry for each revision, initials, date and nature of change>

 ***************************************************************************/


#ifndef RTM_HXX
#include <rtm.hxx>
#endif

#ifndef BSO_HXX
#include <BaseSharedObject.hxx>
#endif

#ifndef EXPR_HXX
#include <expr.hxx>
#endif
#include <array_typedefs.hxx>

class BaseSymbol;

class EVO_Cell : public Expr
{
	private:
		BaseSymbolPtr Parent;
		Expr Constraint;
	public:
		EVO_Cell(BaseSymbol *parent);
		~EVO_Cell();
		
		boolean ChangeConstraint(char *constraint);
		const char *GetConstraintString();
		const char *GetConstraintVal(ValueDisplayType type);
		double GetConstraintVal();

/*
		boolean Change(char *expr);
		This should go back in later when bgo_cell knows about it!!!
*/

};


#endif

