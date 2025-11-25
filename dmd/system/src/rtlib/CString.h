
#ifndef _KALOS_CSTRING_H
#define _KALOS_CSTRING_H

#include <stdarg.h>
#include <string.h>
#include "ktypes_i960.h"

//##ModelId=3FCF75B50261
typedef char TCHAR;
//##ModelId=3FCF75A60039
typedef const char* LPCSTR;
//##ModelId=3FCF75A600A8
typedef const char* LPCTSTR;
//##ModelId=3FCF75A60102
typedef char* LPSTR;
//##ModelId=3FCF75A60166
typedef char* LPTSTR;

/////////////////////////////////////////////////////////////////////////////
// Strings



//##ModelId=3FCF75A20052
struct CStringData
{
    //##ModelId=3FCF75C002B7
	signed int nRefs;             // reference count
    //##ModelId=3FCF75C00343
	int nDataLength;        // length of data (including terminator)
    //##ModelId=3FCF75C0034D
	int nAllocLength;       // length of allocation
	// TCHAR data[nAllocLength]

	//##ModelId=3FCF75C0034E
    TCHAR* data()           // TCHAR* to managed data
		{ return (TCHAR*)(this+1); }

    //##ModelId=3FCF75C00361
	int InterlockedIncrement(signed int& val);
    //##ModelId=3FCF75C00376
	int InterlockedDecrement(signed int& val);
};

//##ModelId=3FCF75A2000C
class CString
{
public:
// Constructors

	// constructs empty CString
	//##ModelId=3FCF75BD0032
    CString();
	// copy constructor
	//##ModelId=3FCF75BD003C
    CString(const CString& stringSrc);
	// from a single character
	//##ModelId=3FCF75BD006E
    CString(TCHAR ch, int nRepeat = 1);
	// from an ANSI string (converts to TCHAR)
	//##ModelId=3FCF75BD00A0
    CString(LPCSTR lpsz);
	// subset of characters from an ANSI string (converts to TCHAR)
	//##ModelId=3FCF75BD00D2
    CString(LPCSTR lpch, int nLength);
	// from unsigned characters
	//##ModelId=3FCF75BD010E
    CString(const unsigned char* psz);

// Attributes & Operations

	// get data length
	//##ModelId=3FCF75BD0136
    int GetLength() const;
	// TRUE if zero length
	//##ModelId=3FCF75BD0140
    BOOL IsEmpty() const;
	// clear contents to empty
	//##ModelId=3FCF75BD015E
    void Empty();

	// return single character at zero-based index
	//##ModelId=3FCF75BD01A5
    TCHAR operator[](int nIndex) const;
	// return pointer to const string
	//##ModelId=3FCF75BD0213
    operator LPCTSTR() const;

	// overloaded assignment

	// ref-counted copy from another CString
	//##ModelId=3FCF75BD0227
    const CString& operator=(const CString& stringSrc);
	// set string content to single character
	//##ModelId=3FCF75BD024F
    const CString& operator=(TCHAR ch);
	// copy string content from ANSI string (converts to TCHAR)
	//##ModelId=3FCF75BD0281
    const CString& operator=(LPCSTR lpsz);
    //##ModelId=3FCF75BD02BD
	const CString& operator=(const unsigned char* psz);

	// string concatenation

	// concatenate from another CString
	//##ModelId=3FCF75BD02E5
    const CString& operator+=(const CString& string);

	// concatenate a single character
	//##ModelId=3FCF75BD0317
    const CString& operator+=(TCHAR ch);
	// concatenate a UNICODE character after converting it to TCHAR
	//##ModelId=3FCF75BD033F
    const CString& operator+=(LPCTSTR lpsz);

    //##ModelId=3FCF75BD0367
	friend CString operator+(const CString& string1,
			const CString& string2);
    //##ModelId=3FCF75BD03AD
	friend CString  operator+(const CString& string, TCHAR ch);
    //##ModelId=3FCF75BE0001
	friend CString  operator+(TCHAR ch, const CString& string);
    //##ModelId=3FCF75BE003D
	friend CString  operator+(const CString& string, LPCTSTR lpsz);
    //##ModelId=3FCF75BE007A
	friend CString  operator+(LPCTSTR lpsz, const CString& string);

	// string comparison

	// straight character comparison
	//##ModelId=3FCF75BE00C0
    int Compare(LPCTSTR lpsz) const;
	// compare ignoring case
	//##ModelId=3FCF75BE00E8
    int CompareNoCase(LPCTSTR lpsz) const;
	// NLS aware comparison, case sensitive
	//##ModelId=3FCF75BE011A
    int Collate(LPCTSTR lpsz) const;
	// NLS aware conversion to lowercase
	//##ModelId=3FCF75BE02C8
    void MakeLower();

	// trimming whitespace (either side)

	// remove whitespace starting from right edge
	//##ModelId=3FCF75BE02E6
    void TrimRight();
	// remove whitespace starting from left side
	//##ModelId=3FCF75BE02F0
    void TrimLeft();

	// trimming anything (either side)

	// remove continuous occurrences of chTarget starting from right
	//##ModelId=3FCF75BE02FA
    void TrimRight(TCHAR chTarget);
	// remove continuous occcurrences of characters in passed string,
	// starting from right
	//##ModelId=3FCF75BE032D
    void TrimRight(LPCTSTR lpszTargets);
	// remove continuous occurrences of chTarget starting from left
	//##ModelId=3FCF75BE035F
    void TrimLeft(TCHAR chTarget);
	// remove continuous occcurrences of characters in
	// passed string, starting from left
	//##ModelId=3FCF75BE0387
    void TrimLeft(LPCTSTR lpszTargets);

	// advanced manipulation
	// simple formatting

	// printf-like formatting using passed string
	//##ModelId=3FCF75BF0270
    void Format(LPCTSTR lpszFormat, ...);
	// printf-like formatting using variable arguments parameter
	//##ModelId=3FCF75BF02AC
    void FormatV(LPCTSTR lpszFormat, va_list argList);

	// load from string resource
	//##ModelId=3FCF75BF02E8
    BOOL LoadString(UINT nID);


	// Access to string implementation buffer as "C" character array

	// get pointer to modifiable buffer at least as long as nMinBufLength
	//##ModelId=3FCF75BF031A
    LPTSTR GetBuffer(int nMinBufLength);
	// release buffer, setting length to nNewLength (or to first nul if -1)
	//##ModelId=3FCF75BF0342
    void ReleaseBuffer(int nNewLength = -1);
// Implementation
public:
    //##ModelId=3FCF75BF03CE
	~CString();
    //##ModelId=3FCF75BF03CF
	int GetAllocLength() const;

protected:
    //##ModelId=3FCF75BC03CB
	LPTSTR m_pchData;   // pointer to ref counted string data

	// implementation helpers
	//##ModelId=3FCF75BF03E2
    CStringData* GetData() const;
    //##ModelId=3FCF75C0000F
	void Init();
    //##ModelId=3FCF75C00086
	void AllocBuffer(int nLen);
    //##ModelId=3FCF75C000B8
	void AssignCopy(int nSrcLen, LPCTSTR lpszSrcData);
    //##ModelId=3FCF75C000F5
	void ConcatCopy(int nSrc1Len, LPCTSTR lpszSrc1Data, int nSrc2Len, LPCTSTR lpszSrc2Data);
    //##ModelId=3FCF75C00159
	void ConcatInPlace(int nSrcLen, LPCTSTR lpszSrcData);
    //##ModelId=3FCF75C00195
	void CopyBeforeWrite();
    //##ModelId=3FCF75C001A9
	void AllocBeforeWrite(int nLen);
    //##ModelId=3FCF75C001DB
	void Release();
    //##ModelId=3FCF75C001E5
	static void Release(CStringData* pData);
    //##ModelId=3FCF75C00221
	static int SafeStrlen(LPCTSTR lpsz);
    //##ModelId=3FCF75C0025D
	static void FreeData(CStringData* pData);
};

// Globals
extern TCHAR afxChNil;

extern LPCTSTR _afxPchNil;
#define afxEmptyString ((CString&)*(CString*)&_afxPchNil)
//#endif

// CString

//##ModelId=3FCF75C0000F
inline void CString::Init()
	{ m_pchData = afxEmptyString.m_pchData; }
//##ModelId=3FCF75BD0032
inline CString::CString()
	{ m_pchData = afxEmptyString.m_pchData; }
//##ModelId=3FCF75BD00A0
inline CString::CString(LPCSTR lpsz)
	{ Init(); *this = lpsz; }
//##ModelId=3FCF75BD0227
//##ModelId=3FCF75BD024F
//##ModelId=3FCF75BD0281
//##ModelId=3FCF75BD02BD
inline const CString& CString::operator=(const unsigned char* lpsz)
	{ *this = (LPCSTR)lpsz; return *this; }

//##ModelId=3FCF75BD0136
inline int CString::GetLength() const
	{ return GetData()->nDataLength; }
//##ModelId=3FCF75BF03CF
inline int CString::GetAllocLength() const
	{ return GetData()->nAllocLength; }
//##ModelId=3FCF75BD0140
inline BOOL CString::IsEmpty() const
	{ return GetData()->nDataLength == 0; }
//##ModelId=3FCF75BD0213
inline CString::operator LPCTSTR() const
	{ return m_pchData; }
//##ModelId=3FCF75C00221
inline int CString::SafeStrlen(LPCTSTR lpsz)
	{ return (lpsz == NULL) ? 0 : strlen(lpsz); }

// CString support (windows specific)
//##ModelId=3FCF75BE00C0
inline int CString::Compare(LPCTSTR lpsz) const
	{ /*ASSERT(AfxIsValidString(lpsz));*/ return strcmp(m_pchData, lpsz); }    // MBCS/Unicode aware

// CString::Collate is often slower than Compare but is MBSC/Unicode
//  aware as well as locale-sensitive with respect to sort order.
//##ModelId=3FCF75BE011A
inline int CString::Collate(LPCTSTR lpsz) const
	{ /*ASSERT(AfxIsValidString(lpsz));*/ return strcoll(m_pchData, lpsz); }   // locale sensitive


inline bool  operator==(const CString& s1, const CString& s2)
	{ return s1.Compare(s2) == 0; }
inline bool  operator==(const CString& s1, LPCTSTR s2)
	{ return s1.Compare(s2) == 0; }
inline bool  operator==(LPCTSTR s1, const CString& s2)
	{ return s2.Compare(s1) == 0; }
inline  bool  operator!=(const CString& s1, const CString& s2)
	{ return s1.Compare(s2) != 0; }
inline bool  operator!=(const CString& s1, LPCTSTR s2)
	{ return s1.Compare(s2) != 0; }
inline bool  operator!=(LPCTSTR s1, const CString& s2)
	{ return s2.Compare(s1) != 0; }
inline bool  operator<(const CString& s1, const CString& s2)
	{ return s1.Compare(s2) < 0; }
inline bool  operator<(const CString& s1, LPCTSTR s2)
	{ return s1.Compare(s2) < 0; }
inline bool  operator<(LPCTSTR s1, const CString& s2)
	{ return s2.Compare(s1) > 0; }
inline bool  operator>(const CString& s1, const CString& s2)
	{ return s1.Compare(s2) > 0; }
inline bool  operator>(const CString& s1, LPCTSTR s2)
	{ return s1.Compare(s2) > 0; }
inline bool  operator>(LPCTSTR s1, const CString& s2)
	{ return s2.Compare(s1) < 0; }
inline bool  operator<=(const CString& s1, const CString& s2)
	{ return s1.Compare(s2) <= 0; }
inline bool  operator<=(const CString& s1, LPCTSTR s2)
	{ return s1.Compare(s2) <= 0; }
inline bool  operator<=(LPCTSTR s1, const CString& s2)
	{ return s2.Compare(s1) >= 0; }
inline bool  operator>=(const CString& s1, const CString& s2)
	{ return s1.Compare(s2) >= 0; }
inline bool  operator>=(const CString& s1, LPCTSTR s2)
	{ return s1.Compare(s2) >= 0; }
inline bool  operator>=(LPCTSTR s1, const CString& s2)
	{ return s2.Compare(s1) <= 0; }

#endif

