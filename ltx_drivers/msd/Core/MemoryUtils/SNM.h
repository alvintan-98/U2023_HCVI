#ifndef SNM_H
#define SNM_H

#include <string.h>
#include "SNMData.h"
#include "Source/IDrivers/DynamicDigital/Include/DdpAssert.h"

class DDPDLL_API TList
{
public:
	TList ();
	TList ( const TList & a );
//	TList ( const char * n, const unsigned char dt, const SNMDataClass &d );
	TList ( const char * n, const unsigned int ind, const unsigned char dt, const SNMDataClass &d );
	// navigation of the list;
    TList *Head      (void)                const;
    TList *Tail      (void)                const;
    TList *Next      (void)                const;
    TList *Prev      (void)                const;

     // list management;
     void Add   (TList *dl);
     void Join  (TList *dl);
     void Unlink(void);

     // Count the number of elements;
     unsigned int Num   (unsigned char dt = 0) const;
     
	void Update (const char * n, const unsigned int ind, const unsigned char dt, const SNMDataClass &d );
	TList * Find (const char * n, const unsigned char dt);
	TList * Find (const char * n, const unsigned int ind, const unsigned char dt);
	TList * Find (const TList & a);

	~TList();
	const TList &operator = (const TList &l);

	SNMDataClass Data () { return c_Data; };
	char * Name () { return c_Name; };
	unsigned char DataType () {  return c_DataType; };
	unsigned int Index() { return c_Index; };

private:

     TList *m_next;
     TList *m_prev;

protected:

	BOOL IsSame (const char* n, const unsigned char dt);
	BOOL IsSame (const char* n, const unsigned int ind, const unsigned char dt);

		SNMDataClass c_Data;
		unsigned char c_DataType;
		char* c_Name;
		unsigned int c_Index;
};


class DDPDLL_API SNM 
{
public:

	SNM ( void );					// Class constructor
	SNM ( const SNM &source );	// Copy constructor

	~SNM ( void );

	void Add (const char * Name, const unsigned char DataType, const SNMDataClass &Data);
	void Remove (const char * Name, const unsigned char DataType);
	void Update (const char * Name, const unsigned char DataType, const SNMDataClass &Data);
	
	const SNMDataClass operator() (const char * Name, const unsigned char DataType);
	const SNMDataClass Get (const char * Name, const unsigned char DataType);
	const BOOL IsDefined (const char * Name, const unsigned char DataType);

	void Add (const char * Name, const unsigned int Index, const unsigned char DataType, const SNMDataClass &Data);
	void Remove (const char * Name, const unsigned int Index, const unsigned char DataType);
	void Update (const char * Name, const unsigned int Index, const unsigned char DataType, const SNMDataClass &Data);
	
	const SNMDataClass operator() (const char * Name, const unsigned int Index, const unsigned char DataType);
	const SNMDataClass Get (const char * Name, const unsigned int Index, const unsigned char DataType);
	const BOOL IsDefined (const char * Name, const unsigned int Index, const unsigned char DataType);

	const SNM  operator & (const SNM &second) const;
	const SNM  operator - (const SNM &second) const;

	const SNM &operator = (const SNM &source);
	const SNM  operator | (const SNM &second) const;

	const int Count(const unsigned char DataType);


/*	const char * SNM::Dump () const;*/

	TList *List;
protected:

	
};

#endif// SNM_H

