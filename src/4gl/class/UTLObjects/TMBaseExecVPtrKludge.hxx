// This file is generated from Mangle script. Any changes should be made to the corresponding .symbols file.

// *************** This file should only be include by kludge file only. *****************

// Virtual tables from file 4gl/class/UTLObjects/TMBaseExecVPtrKludge.hxx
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

	extern char _ZTV16UTL_TMFamilyExec;
	extern char _ZTV16UTL_FuncCallExec;
	extern char _ZTV25UTL_ResultsProcessingExec;

//---------------------------------------------------------------------------------
//                                Virtual Table
//---------------------------------------------------------------------------------

static void* UTL_TMBaseExec_DerivedVtbls[] = {
	(void*) (((char*) &_ZTV16UTL_TMFamilyExec) + VTABLE_OFFSET_VALUE), // UTL_TMFamilyExec
	(void*) (((char*) &_ZTV16UTL_FuncCallExec) + VTABLE_OFFSET_VALUE), // UTL_FuncCallExec
	(void*) (((char*) &_ZTV25UTL_ResultsProcessingExec) + VTABLE_OFFSET_VALUE) // UTL_ResultsProcessingExec
};

