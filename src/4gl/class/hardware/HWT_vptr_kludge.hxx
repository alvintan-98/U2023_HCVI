// This file is generated from Mangle script. Any changes should be made to the corresponding .symbols file.

// *************** This file should only be include by kludge file only. *****************

// Virtual tables from file 4gl/class/hardware/HWT_vptr_kludge.hxx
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

	extern char _ZTV15EVH_CommandLine;
	extern char _ZTV11EVH_Display;
	extern char _ZTV11EVH_Execute;
	extern char _ZTV16EVH_ScopeTrigger;
	extern char _ZTV16EVH_ObjectUpdate;

//---------------------------------------------------------------------------------
//                                Virtual Table
//---------------------------------------------------------------------------------

static void* HWTool_DerivedVtbls[] = {
	(void*) (((char*) &_ZTV15EVH_CommandLine) + VTABLE_OFFSET_VALUE), // NO_KEYWORD
	(void*) (((char*) &_ZTV11EVH_Display) + VTABLE_OFFSET_VALUE), // NO_KEYWORD
	(void*) (((char*) &_ZTV11EVH_Execute) + VTABLE_OFFSET_VALUE), // NO_KEYWORD
	(void*) (((char*) &_ZTV16EVH_ScopeTrigger) + VTABLE_OFFSET_VALUE), // NO_KEYWORD
	(void*) (((char*) &_ZTV16EVH_ObjectUpdate) + VTABLE_OFFSET_VALUE), // NO_KEYWORD
	NULL                                               // NO_KEYWORD
};

