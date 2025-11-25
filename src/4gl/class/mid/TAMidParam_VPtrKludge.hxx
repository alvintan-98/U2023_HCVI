// This file is generated from Mangle script. Any changes should be made to the corresponding .symbols file.

// *************** This file should only be include by kludge file only. *****************

// Virtual tables from file 4gl/class/mid/TAMidParam_VPtrKludge.hxx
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

	extern char _ZTV12EV_ParamTest;
	extern char _ZTV11EV_FuncTest;

//---------------------------------------------------------------------------------
//                                Virtual Table
//---------------------------------------------------------------------------------

static void* TAMidParam_vtbl[] = {
	(void*) (((char*) &_ZTV12EV_ParamTest) + VTABLE_OFFSET_VALUE), // PARAMETRIC_TEST
	(void*) (((char*) &_ZTV11EV_FuncTest) + VTABLE_OFFSET_VALUE) // FUNCTIONAL_TEST
};

