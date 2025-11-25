// This file is generated from Mangle script. Any changes should be made to the corresponding .symbols file.

// *************** This file should only be include by kludge file only. *****************

// Virtual tables from file 4gl/class/pat_support/EVP_TimsetLookup_VPtrKludge.hxx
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

	extern char _ZTV28EVP_HomogeneousTimesetLookup;
	extern char _ZTV27EVP_MixedCardsTimesetLookup;

//---------------------------------------------------------------------------------
//                                Virtual Table
//---------------------------------------------------------------------------------

static void* EVP_TimsetLookup_DerivedVtbls[] = {
	(void*) (((char*) &_ZTV28EVP_HomogeneousTimesetLookup) + VTABLE_OFFSET_VALUE), // EVP_HomogeneousTimesetLookup
	(void*) (((char*) &_ZTV27EVP_MixedCardsTimesetLookup) + VTABLE_OFFSET_VALUE) // EVP_MixedCardsTimesetLookup
};

