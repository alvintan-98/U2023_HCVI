// This file is generated from Mangle script. Any changes should be made to the corresponding .symbols file.

// *************** This file should only be include by kludge file only. *****************

// Virtual tables from file 4gl/class/TIPattern/BaseSignalHeaderRec_VPtrKludge.hxx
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

	extern char _ZTV18SignalHeaderPinRec;
	extern char _ZTV18SignalHeaderBusRec;
	extern char _ZTV19SignalHeaderScanRec;

//---------------------------------------------------------------------------------
//                                Virtual Table
//---------------------------------------------------------------------------------

static void* BaseSignalHeaderRec_DerivedVtbls[] = {
	NULL,                                              // No_Keyword
	(void*) (((char*) &_ZTV18SignalHeaderPinRec) + VTABLE_OFFSET_VALUE), // SignalHeaderPinRec
	(void*) (((char*) &_ZTV18SignalHeaderBusRec) + VTABLE_OFFSET_VALUE), // SignalHeaderBusRec
	(void*) (((char*) &_ZTV19SignalHeaderScanRec) + VTABLE_OFFSET_VALUE) // SignalHeaderScanRec
};

