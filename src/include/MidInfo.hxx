#ifndef BASE_MID_INFO_HXX
#define BASE_MID_INFO_HXX

/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1992. All rights reserved.

	Module:
		MidInfo.hxx

	Created:
		Don Organ 6/19/92

	Purpose:
		Defines information that is in a particular Mid class. This
		is intended primarily for the MethodTool, so it will now
		how to create the Mid files.

 ***************************************************************************/

#include <primitives.h>

/*****************************************************************************************************
 *****************************************************************************************************/





class BaseMidInfo
 /* This is an abstract base class. Classes derived from this describes the particulars of the different
  *	Mid classes (to support TestMethods, Datalog formatting, etc.). The objects themselve contain
  *	no information, this class is used for its virtual functions.
  */
{
public:

	/* Each mid class can have several entry points (which are virtual functions in the Mid class).
	 *	Applications programmers may choose to supply any or all of these entry points. Here we
	 *	use a 32bits word as 32 bit-flags, each indicating whether the applications programmer
	 *	is supplying a particular entry point. (Obviously, this limits us to 32 entry points).
	 *	The functions may also be referenced *	by an index, (value of 0 to 31 corresponds to
	 *	the 32 bits flags).
	 */
	typedef unsigned64 EntryFlags;
	virtual const char*	Name(EntryFlags)		const	= 0;	/* Name of the enumeration. Error if
										 * more than one flag is set.
										 */
	virtual const char*	FunctionName(EntryFlags)	const	= 0;	/* Name of the user-definable function.
										 * Error if more than one flag is set.
										 */
	virtual const char*	PrototypeName(EntryFlags, const char*, const char*, const char*)	const	= 0;
										 /* The C++ prototype. Error if more
										 * than one flag is set.
										 */
	virtual const char*	FunctionDefinition(EntryFlags, const char*, const char*)const	= 0;
										 /* Similar to PrototypeName(), but gives
										 * the string to make the actual
										 * definition.
										 */
	virtual int		NumOfFlags()			const	= 0;	/* How many of the bit flags exist. */
	virtual int		NumOfFlagsSet(EntryFlags)	const	= 0;	/* How many of the bit flags are set. */
	virtual EntryFlags	GetFlag(int which)		const	= 0;	/* Returns the indicated single flag.
										 * 0 returns 1st, etc.  max legal which
										 * if NumOfFlagsSet() -1. 0 is returned
										 * on error.
										 */
	virtual int		Which(EntryFlags)		const	= 0;	/* Which bit flag is this Function?
										 * Return -1 if more than one flag is
										 * set.
										 */
	virtual boolean		IsFlagSet(EntryFlags, int which)const	= 0;
	virtual void		SetFlag(EntryFlags&, int which)	const	= 0;

        virtual ~BaseMidInfo() {};
};			/* class BaseMidInfo */


#endif

