// 01/22/98 psg	Removed 'const' from 3 StoredObject functions
//				Add definition of StoredObject::Assign()
#pragma once

#include <stdio.h>
#include <time.h>
//#include "develop.h"

#ifndef MC_PLUGIN
    #include <windows.h>
#endif

#ifndef HANDLER_EXPORTS
#include "reqdef.h"
#endif
#include "sharedef.h"

#ifndef DEVELOP_API

#ifdef DEVELOP_DLL
#define DEVELOP_API		__declspec(dllexport)
#define DEVELOP_DATA	extern __declspec(dllexport)
#define DEVELOP_CLASS	__declspec(dllexport)
#else
#define DEVELOP_API		__declspec(dllimport)
#define DEVELOP_DATA	extern __declspec(dllimport)
#define DEVELOP_CLASS	__declspec(dllimport)
#endif

#endif

#ifndef INC_MISC
#define INC_MISC

#define MAXSTRLEN 127
#define SPACES_PER_TAB 4

#ifndef ASL_EXE
#include "storedobject.h"
#endif

//class DEVELOP_CLASS STRING;

#define SIZEOF_INT 4

inline BOOL IsNull (const void *buffer, const int bytes)
{
	if (!(bytes%SIZEOF_INT))
	{
		unsigned int *ib = (unsigned int *) buffer;
		int n = bytes/SIZEOF_INT;
		
		for (int i=0; i<n; i++) 
		{ 
			if (ib[i])
				return FALSE;
		}

		return TRUE;
	}

	unsigned char *c = (unsigned char *) buffer;
	for (int i=0; i<bytes; i++) 
	{ 
		if (c[i])
			return FALSE;
	}

	return TRUE;
}

DEVELOP_API BOOL DoubleToString (double d, char *s, short max_len);

inline int StrLen (const char *s)
{
	int n=0;
	while (s[n]) n++;
	return n;
}

inline short StrMCpy (char *dest, const char *src, short n)
{
	for (short i=0; i<n-1; i++)
	{
		dest[i] = src[i];
		if(!dest[i]) return i;
	}

	dest[i] = 0;
	return i;
}

inline void EliminateTrailingSpaces (char *s)
{
	int n = StrLen (s);
	int i;
	for (i=n-1;i>=0;i--)
	{
		if (!(s[i] == ' ' || s[i] == 0x09)) break;
	}
	s[i+1] = 0;
}

inline void MemSet (void *buffer, const unsigned char byte, const int bytes)
{
	// Assign bytes in sets of sizeof(int)
	union 
	{
		unsigned char c[sizeof(int)];
		unsigned int  i;
	} u;

	for (unsigned int i=0;i<sizeof(int);i++)	u.c[i] = byte;

	unsigned int n = bytes/sizeof(int);

	unsigned int *ibuffer = (unsigned int *) buffer;

	for (i=0;i<n;i++) ibuffer[i] = u.i;

	// Assign the remaining bytes individually
	unsigned char *cbuffer = (unsigned char *) &ibuffer[n];
	n = bytes%sizeof(int);
	for (i=0;i<n;i++) cbuffer[i] = byte;
}

inline void MemMove (void *buffer, const void *src, const int bytes)
{
	if (!(bytes%SIZEOF_INT))
	{
		unsigned int *ib = (unsigned int *) buffer;
        unsigned int *is = (unsigned int *) src;
		int n = bytes/SIZEOF_INT;
		for (int i=0; i<n; i++) { ib[i] = is[i]; }
		return;
	}

	unsigned char *c = (unsigned char *) buffer;
    unsigned char *cs = (unsigned char *) src;
	for (int i=0; i<bytes; i++) { c[i] = cs[i]; }
}

inline void	MemInsert (void *dest_buffer, 
					   const int &old_size, 
					   const int &insert_size, 
					   const int &insert_offset, 
					   const void *insert_buffer)
{
	if (insert_size%SIZEOF_INT || old_size%SIZEOF_INT)
	{
		///////////////////////////////////////
		// Must process one byte at a time

		// Shift the contents of dest_buffer
		unsigned char *cd = (unsigned char *) dest_buffer;

		int n_to_move = old_size - insert_offset;

		int is = old_size-1;
		int id = old_size+insert_size-1;

		while (n_to_move--)	{ cd[id++] = cd[is++]; }

		// Copy from insert_buffer to dest_buffer
		is = 0;
		id = insert_offset;

		const unsigned char *cs = (const unsigned char *) insert_buffer;
		int n_to_copy = insert_size;

		while (n_to_copy--) { cd[id++] = cs[is++]; }
	}
	else
	{
		/////////////////////////////////////////////////////////////////////////
		// Process in chunks that the machine is designed to handle optimally

		// Shift the contents of dest_buffer
		unsigned int *cd = (unsigned int *) dest_buffer;

		int n_to_move = old_size - insert_offset;
		n_to_move /= SIZEOF_INT;

		int is = old_size/SIZEOF_INT - 1;
		int id = old_size/SIZEOF_INT + insert_size/SIZEOF_INT - 1;

		while (n_to_move--)	{ cd[id++] = cd[is++]; }

		// Copy from insert_buffer to dest_buffer
		is = 0;
		id = insert_offset/SIZEOF_INT;

		const unsigned int *cs = (const unsigned int *) insert_buffer;
		int n_to_copy = insert_size/SIZEOF_INT;

		while (n_to_copy--) 
		{ 
			cd[id++] = cs[is++]; 
		}
	}
}

BOOL EngineeringNotation
(
	double input_variable,
	char *output_var_str,
	short max_output_str_len,
	short sig_digits
);

DEVELOP_API void eliminate_trailing_spaces (char *s);
DEVELOP_API void trim (char *s);
DEVELOP_API short strmcat (char *dest, const char *source, short maxlen);
DEVELOP_API const char *stristr (const char *s0, const char *sub_str);
//DEVELOP_API char upper_case (char);
//DEVELOP_API char lower_case (char);

DEVELOP_API BOOL RoundOff (double d, short *i);

DEVELOP_API const char *GetString (unsigned short);
DEVELOP_API const char *GetString (unsigned long);
DEVELOP_API const char *GetString (short);
DEVELOP_API const char *GetString (long);
DEVELOP_API const char *GetString (UINT);

DEVELOP_API BOOL IsNumber (char);
DEVELOP_API BOOL IsWhiteSpace (char);

#ifndef MAX_SHORT
    #define MAX_SHORT +32767
#endif

#ifndef MIN_SHORT
    #define MIN_SHORT -32768
#endif

#ifndef MAX_USHORT
    #define MAX_USHORT +65535
#endif

#ifndef MAX_LONG
    #define MAX_LONG +2147483647
#endif

#ifndef MIN_LONG
    #define MIN_LONG -2147483647
#endif

#ifndef MAX_ULONG
    #define MAX_ULONG 4294967295
#endif

inline short CVT_SHORT (double &d)
{
    if (d < MIN_SHORT) return (MIN_SHORT);
    if (d > MAX_SHORT) return (MAX_SHORT);
    return ((short) d);
}

inline unsigned short CVT_USHORT (double &d)
{
    if (d < 0) return 0;
    if (d > MAX_USHORT) return (MAX_USHORT);
    return ((unsigned short) d);
}

inline long CVT_LONG (double &d)
{
    if (d < MIN_LONG) return (MIN_LONG);
    if (d > MAX_LONG) return (MAX_LONG);
    return ((long) d);
}

inline unsigned long CVT_ULONG (double &d)
{
    if (d < 0) return 0;
    if (d > MAX_ULONG) return (MAX_ULONG);
    return ((unsigned long) d);
}


/////////////////////////////////////////////////////////////////////////////////////////////////
// Time/Date Translation Routines...
//
/////
// Translate julian time (js = seconds elapsed since Jan 1, 1970 00:00:00)
// to file (bit packed) time and date unsigned short integers
// 
// js - valid range,   1970 -> 2106 - Resolution 1 sec
// date - valid range, 1980 -> 2099 - Resolution 2 sec (for *time)
DEVELOP_API void TranslateTimeDate (time_t js, unsigned short *time, unsigned short *date);

DEVELOP_API const char *TranslateDate (const char *s_date);
DEVELOP_API unsigned short StringToDate (const char *s_date);
DEVELOP_API void DateToString (unsigned short date, STRING *s_date);
DEVELOP_API void TimeToString (unsigned short time, STRING *s_time);
DEVELOP_API short DateCmp (unsigned short date0, unsigned short date1);

DEVELOP_API const char *TranslateTime (const char *s_time);
DEVELOP_API unsigned short StringToTime (const char *s_time);

DEVELOP_API const char *TranslateNumber (const char *s_number);
DEVELOP_API BOOL StringToNumber (const char *s_number, long *number);
/////////////////////////////////////////////////////////////////////////////////////////////////


BOOL sanity_check_adjust (double *);

class FileChangeStatus 
{
	public:
	
	FileChangeStatus (const char *);
	~FileChangeStatus (void); 
	
	const char *Get (void);

	BOOL operator == (const char *);
	BOOL operator == (FileChangeStatus &);
	
	BOOL err;
	
	STRING m_file_name;
	UINT m_modify_date;
	UINT m_modify_time;
	long m_size;
	
	STRING m_static_str;
};

inline const char *Extension (const char *file_name)
{
    int i=0;
    int i_last_dot=0;

    while (1)
    {
        if (file_name[i] == '.') i_last_dot = i;
        if (!file_name[i]) break;
		i++;
    }

    if (i_last_dot)
        return &file_name[i_last_dot+1];

    return &file_name[i]; // NULL string
}


inline BOOL Copy (FILE *&stream_out, FILE *&stream_in)
{
	int buffer_size = 0x7FFF;

	unsigned char *buffer = new unsigned char[buffer_size];
	if (!buffer) return FALSE;

	int nread,nwritten;

	while (1)
	{
		nread = fread (buffer,1,buffer_size,stream_in);
		if (!nread) { delete buffer; return TRUE; }

		nwritten = fwrite (buffer,1,nread,stream_out);
		if (nwritten != nread) { delete buffer; return FALSE; }

		if (nread < buffer_size)
        {
            delete buffer; 
			return TRUE;
        }
	}
}

class ZEROED_BLOCK_128
{
private:
	BYTE b[128];

public:
	inline ZEROED_BLOCK_128 (void) { MemSet (b,0,128); }
};

class ZEROED_BLOCK_1024
{
private:
	BYTE b[1024];

public:  
	inline ZEROED_BLOCK_1024 (void) { MemSet (b,0,1024); }
};

inline BOOL IsEqualTo (const char *c0, const char *c1, BOOL case_sensitive=FALSE, short len=0)
{
	int i=0;
	while (1)
	{
		if (case_sensitive==FALSE) 
        {
			if (upper_case (c0[i]) != upper_case(c1[i])) 
                return FALSE;
        }
        else
        {
		    if (c0[i] != c1[i]) return FALSE;
        }

		if (!c0[i]) return TRUE;
		if (len && i == len) return TRUE;
		i++;
		if (len && i == len) return TRUE;
	}
}

inline BOOL IsLessThan (const char *c0, const char *c1, BOOL case_sensitive=FALSE)
{
	int i=0;
	while (1)
	{
		if (!c0[i])
		{
			if (c1[i]) return TRUE;
			return FALSE;
		}

		if (!c1[i]) return FALSE;

		if (case_sensitive==FALSE) 
		{
			if (upper_case (c0[i]) > upper_case(c1[i])) return FALSE;
			if (upper_case (c0[i]) < upper_case(c1[i])) return TRUE;
		}
		else
		{
			if (c0[i] > c1[i]) return FALSE;
			if (c0[i] < c1[i]) return TRUE;
		}

		i++;
	}
}

inline BOOL IsGreaterThan (const char *c0, const char *c1, BOOL case_sensitive=FALSE)
{
	int i=0;
	while (1)
	{
		if (!c1[i]) 
		{
			if (!c0[i]) return FALSE;
			return TRUE;
		}

		if (!c0[i]) return FALSE;

		if (case_sensitive==FALSE) 
		{
			if (upper_case (c0[i]) < upper_case (c1[i])) return FALSE;
			if (upper_case (c0[i]) > upper_case (c1[i])) return TRUE;
		}
		else
		{
			if (c0[i] < c1[i]) return FALSE;
			if (c0[i] > c1[i]) return TRUE;
		}

		i++;
	}
}

#ifndef LFB
#define LFB(v)\
{\
	MemMove (&v,b+i,sizeof(v));\
	i += sizeof(v);\
}
#endif

#ifndef STB
#define STB(v)\
{\
	MemMove (b+i,&v,sizeof(v));\
	i += sizeof(v);\
}
#endif


#endif

