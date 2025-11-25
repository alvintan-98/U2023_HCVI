#ifndef _BINCONV_H
#define _BINCONV_H

#include <assert.h>

#ifdef Kalos_Tester
#include "stdarg.h"
#include "string.h"
#include "ktypes_i960.h"
#endif

//
// Functions to convert ascii strings to unsigned values
//
// Classification:	NT and i960
// Requirements:	ELC10.lib
//

//
// DLL Import/Export control. Three cases
//   1. Inside ELC (export)
//   2. Outside ELC (import)
//   3. i960 (empty macro)
//
#ifndef ELCAPI
#ifdef Kalos_NT
#if !defined(_insideELC_)
#define ELCAPI _declspec(dllimport)
#else
#define ELCAPI _declspec(dllexport)
#endif
#else
#define ELCAPI
#endif
#endif

//
// Convert strings in specific bases into binary representation
//
ELCAPI int bin2int(const char* text, UINT& value);
ELCAPI int mask2int(const char* text, UINT& value);
ELCAPI int oct2int(const char* text, UINT& value);
ELCAPI int dec2int(const char* text, UINT& value);
ELCAPI int hex2int(const char* text, UINT& value);
ELCAPI int bin2int64(const char* text, UINT64& value);
ELCAPI int mask2int64(const char* text, UINT64& value);
ELCAPI int oct2int64(const char* text, UINT64& value);
ELCAPI int dec2int64(const char* text, UINT64& value);
ELCAPI int hex2int64(const char* text, UINT64& value);
//
// convert numeric value stored as ascii text to an unsigned
// 32 or 64 bit int. Supports all C style integer representations
// plus binary (0b), mask [n] or [n:m] plus verilog syntax.
// Optional radix pointer receives the radix used for conversion.
//
ELCAPI BOOL str2int(const char* text, UINT& value, int* pBase=(int *)0);
ELCAPI BOOL str2int64(const char* text, UINT64& value, int* pBase=(int *)0);

//
// Retrieve the radix of a text string. Recognizes C style plus
// binary (0b) plus mask [n:m]. Does not recognize verilog syntax.
//
ELCAPI int str2intBase(const char* text);


//
// Handy string compare functions. There is no stricmp in vxworks
//
extern "C" ELCAPI int strncmpNoCase(const char* s, const char* d, unsigned count);


//
// DDX using the str2int/int2str routines (NT only)
//
#ifdef Kalos_NT
class CDataExchange;
void ELCAPI DDX_TextIntwRadix(CDataExchange* pDX, int nIDC, unsigned& value, int& radix);
void ELCAPI DDX_TextIntwRadix(CDataExchange* pDX, int nIDC, int& value, int& radix);
#endif

#endif
