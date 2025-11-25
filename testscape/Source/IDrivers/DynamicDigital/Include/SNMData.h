#include "MSVSDefs.h"
#include "include/memory.h"
#include <signal.h>
#include <iostream>
#include "DdpDllApi.h"

#define BLANK_FILLER 0x00			// Note only first 8 bits would be used to fill the memory
#define BLANK_VALUE  0x00000000		// This is used to avoid Microsoft 0xcccccccc value initialization

class DDPDLL_API SNMDataClass
{
public:

	SNMDataClass ();
	SNMDataClass (const unsigned short count, const uintptr_t a1 ...);
	SNMDataClass (const unsigned short count, const uintptr_t * a);
	SNMDataClass (const uintptr_t a4);
	SNMDataClass (const char * a);
	SNMDataClass (const SNMDataClass &a);

	~SNMDataClass ();

	const SNMDataClass &operator = (const SNMDataClass &a);
//	const SNMDataClass &operator = (const CString &a);
	const SNMDataClass &operator = (const char * a);
	const SNMDataClass &operator = (const uintptr_t a);

	const  BOOL operator == (const SNMDataClass &a);
//  const  BOOL operator == (const CString &a);
//  friend BOOL operator == (const CString &a, const SNMDataClass &b);
	const  BOOL operator == (const char * a);
	friend BOOL operator == (const char * a, const SNMDataClass &b);

	const  BOOL operator != (const SNMDataClass &a);
//    const  BOOL operator != (const CString &a);
//	friend BOOL operator != (const CString &a, const SNMDataClass &b);
	const  BOOL operator != (const char * a);
	friend BOOL operator != (const char * a, const SNMDataClass &b);

	const SNMDataClass  operator <<  (const int n);
	const SNMDataClass &operator <<= (const int n);
	
	const SNMDataClass  operator >>  (const int n);
	const SNMDataClass &operator >>= (const int n);

	const uintptr_t operator [] (const int n);

	const int Size () const;
	void Copy ( void * a );

	const SNMDataClass & Delete ( const int n );
	void Set ( const int n, const uintptr_t data );
	const uintptr_t Get ( const int n ) const;

/*	CString & Format ();*/

	const char * GetStr () const { return d.s; };

private:
	void initnum ( SNMDataClass &fill, unsigned short count, const uintptr_t * a);
	void initstr ( SNMDataClass &fill, const char * a );

	struct _dt {
		uintptr_t * u;
		char * s;
	} d;

	int t;
};
