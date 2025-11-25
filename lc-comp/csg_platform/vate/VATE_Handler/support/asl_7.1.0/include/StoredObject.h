// StoredObject.h include file for the StoredObject class
//
#ifndef INC_STOREDOBJECT_H
#define INC_STOREDOBJECT_H

#include <string.h>
#include "ms_defs.h"

#pragma warning(disable : 4996)

/////////////////////////////////////////
// Required definitions
//
#ifdef SCREEN_DLL
#define SCREEN_API		__declspec(dllexport)
#define SCREEN_DATA	extern __declspec(dllexport)
#define SCREEN_CLASS	__declspec(dllexport)
#else
#define SCREEN_API		__declspec(dllimport)
#define SCREEN_DATA	extern __declspec(dllimport)
#define SCREEN_CLASS	__declspec(dllimport)
#endif

class SCREEN_CLASS StoredObject
{
public:
	StoredObject (void);
	~StoredObject (void);

	virtual long GetStorageSizeBytes (void) = 0;
	virtual long SaveToBuffer (void *v) = 0;
	virtual long LoadFromBuffer (const void *v) = 0;

	BOOL Assign (StoredObject &);
};

class SCREEN_CLASS STRING
{
public:

	STRING (void);
	STRING (const char *);
	STRING (const STRING&);
	~STRING (void);

	BOOL Error ();

private:
	char err;

public:

	operator const char*& ();
	operator short ();
	operator long ();
	operator unsigned short ();
	operator unsigned long ();
	operator double ();

	long GetStorageSizeBytes (void);
	long SaveToBuffer (void *v);
	long LoadFromBuffer (const void *v);

	STRING &operator = (STRING &);
	STRING &operator += (STRING &);

	STRING &operator = (const char*);
	STRING &operator += (const char*);
	
	STRING &operator =  (short);
	STRING &operator += (short);

    STRING &operator = (unsigned short);
    STRING &operator += (unsigned short);

	STRING &operator =  (long);
	STRING &operator += (long);

    STRING &operator = (unsigned long);
    STRING &operator += (unsigned long);
	
	STRING &operator =  (UINT);
	STRING &operator += (UINT);

	STRING &operator = (double v);
	STRING &operator += (double v);
	
	BOOL operator < 	(const char *);
	BOOL operator > 	(const char *);
	BOOL operator >= 	(const char *);
	BOOL operator <= 	(const char *);
	BOOL operator == 	(const char *);
	BOOL operator != 	(const char *);
	
	BOOL operator < 	(STRING &);
	BOOL operator > 	(STRING &);
	BOOL operator >= 	(STRING &);
	BOOL operator <= 	(STRING &);
	BOOL operator == 	(STRING &);
	BOOL operator != 	(STRING &);
	
	short len (void);
	BOOL Includes (const char *);
	BOOL HasLen (void);
	void Clear (void);
    void Trim (BOOL leading=TRUE, BOOL extra=TRUE, BOOL trailing=TRUE); 
    void LowerCase (void);
    void UpperCase (void);
    void Truncate (short len);
    
    BOOL SetValidFileName (const char *path, const char *file_name);
	BOOL LoadFileName (const char *file_name, BOOL include_path, BOOL include_name, BOOL include_ext);
	BOOL RemoveSubString (const char *s0);

	BOOL SetAt (short i, const char ch);
	BOOL GetAt (short i, char& ch);

    BOOL Assign (const char *s, short n);
	BOOL Assign (const char *s0);
	BOOL Assign (const char *s0, const char *s1);
	BOOL Assign (const char *s0, const char *s1, const char *s2);
	BOOL Assign (const char *s0, const char *s1, const char *s2, const char *s3);
    
    BOOL Overwrite (short i, const char *c, short width);
    BOOL Insert    (short i, const char *c, short width);
    BOOL Remove    (short i, short width);
    STRING *Cut	   (short i, short width = -1); // Default width - to the end of the string
    
    BOOL AssignAfterSubString (const char *s0, const char *substr);
    BOOL AssignBeforeSubString (const char *s0, const char *substr);
    short FirstDifference (const char *);
    
    short PrevWord (short i);
    short NextWord (short i);
	inline const char* GetStringPtr() {return (s == NULL ? "" : s);}
	inline char* GetStringIntPtr() {return (s == NULL ? "" : s);}
	

protected:
	char *s;
};

inline BOOL STRING::HasLen (void)
{
	if (s[0]) return TRUE;
	return FALSE;
}

inline void STRING::Clear (void)
{
	s[0] = 0;
}

inline STRING::operator const char*& ()
{
    return (const char*&)s;
}

class STRING_SO : public StoredObject
{
public:
	
	inline STRING_SO (const char *s)
	{
        long len = strlen (s);
		m_s = new char[len+1];
        memmove (m_s,s,len+1); 
	}

	inline ~STRING_SO ()
	{
		delete [] m_s;
	}

	inline operator const char *& ()
	{
		return (const char*&)m_s;
	}

	long GetStorageSizeBytes (void)
	{
		return strlen (m_s) + 1;
	}

	long SaveToBuffer (void *buffer)
	{
		long len = GetStorageSizeBytes ();
		BYTE *b = (BYTE *) buffer;
		memmove (b,m_s,len);
		return len;
	}

	long LoadFromBuffer (const void *buffer)
	{
		delete [] m_s;
		const char *c = (const char *) buffer;
		long len = strlen (c) + 1;
		m_s = new char[len];
		memmove (m_s,c,len);
		return len;
	}



protected:

	char *m_s;
};

// extra C routine externs
SCREEN_API char upper_case (char);
SCREEN_API char lower_case (char);

#endif