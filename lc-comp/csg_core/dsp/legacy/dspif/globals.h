
#ifndef	__GLOBALS_H__
#define	__GLOBALS_H__

//#include "tekspd.h"
#include "dspif.h"
#include "JNIException.h"

#define	DOUBLE_FIELD_DESCRIPTOR		"D"
#define	INT_FIELD_DESCRIPTOR		"I"
#define	MARKERLIST_FIELD_DESCRIPTOR	"Lcom/credence/dsp/MarkerList;"
#define	OBJECT_FIELD_DESCRIPTOR		"Ljava/lang/Object;"
#define	STRING_FIELD_DESCRIPTOR		"Ljava/lang/String;"
#define	WAVEFORM_FIELD_DESCRIPTOR	"Lcom/credence/dsp/Waveform;"

#define	WAVEFORM_CLASS_NAME			"com/credence/dsp/Waveform"
#define	MARKER_LIST_CLASS_NAME		"com/credence/dsp/MarkerList"
#define	MARKER_CLASS_NAME			"com/credence/dsp/Marker"
#define	MARKER_DATA_CLASS_NAME		"com/credence/dsp/MarkerData"
#define CUBIC_CLASS_NAME            "com/credence/dsp/Cubic"
#define	DOUBLE_CLASS_NAME			"java/lang/Double"
#define	INTEGER_CLASS_NAME			"java/lang/Integer"

#define	CONSTRUCTOR_METHOD			"<init>"
#define CUBIC_SET_METHOD            "set"

#define	DSPEXCEPTION_CLASS_NAME		"com/credence/dsp/DspException"

#define	MIN_WAVEFORM_SIZE			2

#define	ASCII						0
#define	BINARY						1

//#ifndef WIN32 // Running Win32
#ifndef _countof
#define	_countof(arr)				(sizeof(arr) / sizeof((arr)[0]))
#endif

typedef enum WAVEFORM_FILETYPES
{
	FILE_ADIF = 0, //changed ADIF to FILE_ADIF
	AWAV,
	AWG,
	CP,
	RAW
} WAVEFORM_FILETYPES, *PWAVEFORM_FILETYPES;


//
// Global support routines...
//
extern void EnterJNI(JNIEnv* jenv);
extern void LeaveJNI(JNIEnv* jenv);

#define ENTER_JNI(jenv) \
	EnterJNI(jenv); \
	try {

#define LEAVE_JNI(jenv) \
	} \
	catch (CJNIException* e) { \
		e->CheckExceptions(); \
		delete e;\
	} \
	LeaveJNI(jenv);

extern void ReenterJNI(JNIEnv* jenv);

#define REENTER_JNI(jenv) \
    ReenterJNI(jenv); \
    try {

#define RELEAVE_JNI(jenv) \
    } \
    catch (CJNIException* e) { \
        e->CheckExceptions(); \
        delete e; \
    }

#endif // __GLOBALS_H__
