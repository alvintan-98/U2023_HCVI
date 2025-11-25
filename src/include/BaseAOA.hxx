#ifndef BASE_AOA_HXX
#define BASE_AOA_HXX
/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1992. All rights reserved.

	Module: BaseAOA.hxx - Implements the Application Object Access
		base class.
		See documentation in $ms/doc/tech

        SourceFile Location: 4gl/customer_interface/AOA.cxx

	Created: Don Organ - May 4, 1992

 ***************************************************************************/

#include <stdio.h>
#include <tr_typedefs.h> 

typedef int ev_AOAIndex;						/* Index into AOAContext and AOACount in the EVO_TMMid. -1 means unused. */

class ev_AOAFlags {
	public:
	enum Flag {
		NoFlag      = 0,
		UniqueAccess    = 0x01,     				/* Don't allow the enVision object to be accessed
										by any other AOA. */
		GlobalContext = 0x02,       				/* Allow this object to be shared between test methods. Note
										that GlobalContext and UniqueAccess are mutually exclusive (i.e.
										if one is on, the other cannot be, they can both be off however). */
		DontCreate  = 0x04          				/* Allows access to an existing enVision object, but does
										not create another. */
	};
	ev_AOAFlags(void)           : Value(Flag(0))    {};
	ev_AOAFlags(const ev_AOAFlags&other)    : Value(other.Value)    {};
	~ev_AOAFlags(void)                  {};

	void Zap(void)                      { Value = Flag(0); };

	ev_AOAFlags& operator=(const ev_AOAFlags &other)     { Value = other.Value; return *this;};
	int     operator==(const ev_AOAFlags&other)     const   { return Value == other.Value; };
	int     operator!=(const ev_AOAFlags&other)     const   { return Value != other.Value; };
	operator unsigned32(void)           const   { return Value; };
	unsigned32 GetValue(void)           const   { return Value; };

	void SetFlag(Flag flag)                 { Value = Flag(Value | flag); };
	void ResetFlag(Flag flag)               { Value = Flag(Value & ~flag); };
	boolean IsFlagSet(Flag flag)            const   { return boolean((Value & flag) == flag); };

	private:
		Flag Value;
};

class BaseSymbol;
class EVO_TMMid;
class ev_AOAContext;
// class FlowNode;

#if defined (PHASE_EXEC_LIB) || defined(PHASE_EXEC_TOOLS) || defined(PHASE_TM)
/***************************************************************************
			ev_BaseAOA
 ***************************************************************************/
class	ev_BaseAOA { 					/* This is the base class for the AOAObjects that reside in the TestMethods.
								Basically, these are delegator objects. They have private pointers and methods that
								lead to the "real" objects (BaseSymbol in the enVision symbol table in shared memory).
								The derived classes should have member functions matching those of the enVision object.
								The derived classes' methods mostly just dereference the enVision object and perform
								the matching member function. */

	public:
		~ev_BaseAOA(void);

	protected:
		ev_BaseAOA(ev_type, const char* object_name = NULL);
		ev_BaseAOA(ev_type, const BaseSymbol*);	/* NOT YET IMPLEMENTED! */

	private:
		ev_AOAIndex	AOAIndex;		/* This is an index into the Context (see below) that is currently active to get a
								pointer for this object. Note that the same index is used in all contexts for this
								object */
		char*	Name;			/* The name that the object should have. Note that this may not be the full name, but
								may have additional parts depending on whether the flag UniqueAccess is set or not */
		char*	Qualifier;
		ev_type		Type;			/* What type of enVision object should this ev_BaseAOA point to. Must be defined */
		ev_AOAFlags	Flags;			/* Set of flags that define different attributes for this object, such as whether or not
								its context is global, and whether or not it has unique access */
		EVO_TMMid*	Mid;			/* The test method that this object was first accessed in. This is used to ensure that
								objects that are not in the global context can only be accessed from one test method. Note
								that this does no preclude different contexts, only different contexts with different
								test methods. If the global context bit is not set in the flags, then Mid==CurrentMid
								whenever this object is accessed. */
		ev_AOAContext *Context;			/* The context in which this object was first accessed. Used when the UniqueAccess flag
								is set, to make sure that the CurrentContext matches this context */
		static	ev_AOAContext*	CurrentContext;	/* This field, and Context are used to check the
								UniqueAccess flag. If the UniqueAccess
								flag is set, then Context == CurrentContext at all times */
		static EVO_TMMid *CurrentMid;		/* This field, and Mid are used to check the 
								GlobalContext flag. If the GlobalContext
								flag is not set, then Mid == CurrentMid at all times */

//		int	InitializeIndex(FlowNode *);	/* Checks the AOAIndex, if not yet initialized then initialize it. Returns -1 on failure
//								0 on success. */

		ev_BaseAOA(void);			/* This does not exist. */
		ev_BaseAOA(ev_BaseAOA&);		/* This does not exist. */
		ev_BaseAOA& operator=(ev_BaseAOA&);	/* This does not exist. */

};				/* class ev_BaseAOA */
#endif
#endif
