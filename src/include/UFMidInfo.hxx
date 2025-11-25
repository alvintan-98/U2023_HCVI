#ifndef UF_MID_INFO_HXX
#define UF_MID_INFO_HXX

/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1992. All rights reserved.

	Module:
		UFMidInfo.hxx

	Created:
		Don Organ 6/19/92

	Purpose:
		Defines information that is in a particular for UserFunctions
		Mids. Intended primarily for the MethodTool, so it will now
		how to create the Mid files.

		See the MidInfo.hxx file.

 ***************************************************************************/

#include <MidInfo.hxx>
#include <UFMid_internal.hxx>

/*****************************************************************************************************
 *****************************************************************************************************/



class UFMidInfo : public BaseMidInfo
	/* See the base class in MidInfo.hxx for comments. */
{
public:
	virtual const char*	Name(EntryFlags)			const;
	virtual const char*	FunctionName(EntryFlags)		const;
	virtual const char*	PrototypeName(EntryFlags, const char*, const char*, const char*) const;
	virtual const char*	FunctionDefinition(EntryFlags, const char*, const char*) const;
	virtual int		NumOfFlags()				const;
	virtual int		NumOfFlagsSet(EntryFlags)		const;
	virtual EntryFlags	GetFlag(int which)			const;
	virtual	int		Which(EntryFlags)			const;
	virtual boolean		IsFlagSet(EntryFlags, int which)	const;
	virtual void		SetFlag(EntryFlags&, int which)	const;

};			/* class UFMidInfo */


#endif

