#ifndef _HEX2BYTE_H_
#define _HEX2BYTE_H_
// Use these routine for testing if you are 
// implementing write for additional fields

// Call the right function depending on
// whether we are using UNICODE.

#ifdef UNICODE
	#define Hex2Bytes	Hex2BytesW
	#define Char2Hex	Char2HexW
#else
	#define Hex2Bytes	Hex2BytesA
	#define Char2Hex	Char2HexA
#endif

// Function Prototypes

LONG WINAPI Hex2BytesW(LPWSTR szRecord, 
                       PBYTE pBuf);

LONG WINAPI Hex2BytesA(LPSTR szRecord, 
                       PBYTE pBuf);

BYTE WINAPI Char2HexW(WCHAR wch);

BYTE WINAPI Char2HexA(CHAR ch);

#endif
