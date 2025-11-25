#ifndef ENVISION_EXTERNALS
#define ENVISION_EXTERNALS

/***********************************************************
	File: EnvisionExternals.hxx

	Created: Don Organ, August 27, 1993

	Purpose: Provide external (forward) definitions of
		the enVision classes, without requiring the
		complete class definition.

		Many classes require limited knowledge of
		other classes. Our previous way of dealing
		with this was to #include the other classes's
		.hxx files. This may bring in much more
		information then is necessary. The problem
		is that the #included class may need other
		classes, thus pulling in much of enVision
		through nested #includes.

		In working on the StagedBuild project, I'm
		finding it is very difficult to isolate what
		I think should be Stage1 files from Stage2
		and Stage3 file because of this cascading
		#includes.

		This file is intended to provide a minimal
		declaration of a class, to publish the knowledge
		that a class exists, without publishing that
		class's definition.

		What belong in here? For a class X, the following
		are acceptable:

		class X;		// the forward declaration
		class Xptr : public shmptr { ... }; // A pointer to the class
		class X1dArray : public ShmptrArray { ... };
		class X2dArray : public ShmptrArray { ... };

		// Also some limited functions (not member functions)
		// dealing with the class:
		X* Clone(const X&);


		// Enumerations may also make sense to put in here.
		enum Y { ... };		// The definition of the enum
		const char* Name(Y);
		Y GetEnum(const char*);


		THIS FILE SHOULD #INCLUDE THE NECESSARY SHMPTR (AND
		ARRAY .HXX FILES - PUT SHOULD NOT NEED ANY OTHER #INCLUDE!
		SPECIFICALLY - NO CLASS DEFINITIONS SHOULD
		BE #INCLUDED.
		


	History:
	------------------------------------------------------

 *************************************************************/

#include <ExprEnums.0>

#include <array_typedefs.hxx>
/*********************************************************************
		Enumerations
 ***********************************************************************/
const char* Name(arg_switch);



/*********************************************************************
		EnVision BaseSymbol Classes
 ***********************************************************************/


/*+++++++++++++++++             BaseSymbol           +++++++++++++++++*/
class BaseSymbol;


/*+++++++++++++++++             EVO_PSeq             +++++++++++++++++*/
class EVO_PSeq;


#endif /*  ENVISION_EXTERNALS */
