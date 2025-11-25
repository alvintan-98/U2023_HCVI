// This file is generated from Mangle script. Any changes should be made to the corresponding .symbols file.

// *************** This file should only be include by kludge file only. *****************

// Virtual tables from file 4gl/class/axis/EVO_VarianceVptr.hxx
// (Using GNU C++ Compiler 3.3.0 and above Virtual Pointers)

#ifndef VPTR_KLUDGE_CXX
    #error You Should Not Be Including This File
#endif

#ifdef __x86_64__
enum { VTABLE_OFFSET_VALUE = 16 };
#else
enum { VTABLE_OFFSET_VALUE = 8 };
#endif

//---------------------------------------------------------------------------------
//                                Defining Extern Char
//---------------------------------------------------------------------------------

	extern char _ZTV21EVO_ParameterVariance;
	extern char _ZTV16EVO_SpecVariance;
	extern char _ZTV16EVO_ExprVariance;
	extern char _ZTV20EVO_RelativeVariance;

//---------------------------------------------------------------------------------
//                                Virtual Table
//---------------------------------------------------------------------------------

static void* variance_vtbl[] = {
	(void*) (((char*) &_ZTV21EVO_ParameterVariance) + VTABLE_OFFSET_VALUE), // NO_KEYWORD
	(void*) (((char*) &_ZTV16EVO_SpecVariance) + VTABLE_OFFSET_VALUE), // NO_KEYWORD
	(void*) (((char*) &_ZTV16EVO_ExprVariance) + VTABLE_OFFSET_VALUE), // NO_KEYWORD
	(void*) (((char*) &_ZTV20EVO_RelativeVariance) + VTABLE_OFFSET_VALUE), // NO_KEYWORD
	NULL                                               // NO_KEYWORD
};

