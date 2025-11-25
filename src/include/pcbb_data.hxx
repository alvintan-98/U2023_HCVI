#ifndef PCBB_HXX
#define PCBB_HXX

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

#include <register_names.h>
#ifndef RTM_HXX
#include <rtm.hxx>
#endif
#ifndef BSO_HXX
#include <BaseSharedObject.hxx>
#endif
#include <array_typedefs.hxx>

class PcbbData : public BaseSharedObject
{
	public:
		reg_names reg;
		int32 instance;
		int32 value;
		PcbbData(reg_names rr = FIRST_REG, int32 inst = 0, int32 val = 0);
		~PcbbData();
};

 

int32 PcbbFromGhost(reg_names reg, int32 inst);
void PcbbToGhost(reg_names reg, int32 inst, int32 val);

#endif
