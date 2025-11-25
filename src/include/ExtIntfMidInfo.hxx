#ifndef EXTINTF_MID_INFO_HXX
#define EXTINTF_MID_INFO_HXX

/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1992. All rights reserved.

	Module:
		ExtIntfMidInfo.hxx

	Created:
		Ivy Chow  9/27/93

	Purpose:
		Defines information that is in a particular for ExtIntfTestMethods
		Mids. Intended primarily for the MethodTool, so it will now
		how to create the Mid files.

		See the MidInfo.hxx file.

 ***************************************************************************/

#include <MidInfo.hxx>
#include <ExtIntfMid_internal.hxx>
#include "include/array_typedefs.hxx"

/****************************************************************************
 ***************************************************************************/

class ExtIntfMidInfo : public BaseMidInfo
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
	virtual void		SetFlag(EntryFlags&, int which)		const;

};			/* class ExtIntfMidInfo */


#endif

