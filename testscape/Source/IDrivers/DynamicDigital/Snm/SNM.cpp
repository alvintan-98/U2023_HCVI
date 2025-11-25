#include "SNM.h"

TList::TList ()
{
//	c_Name.Empty ();
	c_Name=new char[256];
	c_DataType = 0;
	c_Data = "";
	c_Index = 0;
	m_prev = (TList *)0;
	m_next = (TList *)0;
}
TList::TList ( const TList & a )
{
	c_Name=new char[256];
	strcpy(c_Name,a.c_Name);
	c_DataType = a.c_DataType;
	c_Data = a.c_Data;
	c_Index = a.c_Index;

	m_prev = (TList *)0;
	m_next = (TList *)0;
}

TList::TList ( const char* n, const unsigned int ind, const unsigned char dt, const SNMDataClass &data )
{
	size_t i;
	
	DDPASSERT (dt, "Invalid <data type>.", SNMLIB)
	c_Name=new char[256];
	
	//c_Name = n;
	i = strlen(n);
	i = ( i < 255 ) ? i : 254;

	memset(c_Name, 0, 255);
	memcpy(c_Name, n, i);

	c_DataType = dt;
	c_Data = data;
	c_Index = ind;

	m_prev = (TList *)0;
	m_next = (TList *)0;
}

TList::~TList ()
{
	Unlink();
	delete[] c_Name;
}
void TList::Update ( const char* n, const unsigned int ind, const unsigned char dt, const SNMDataClass &data )
{
	DDPASSERT (dt, "Invalid <data type>.", SNMLIB)
	
	DDPASSERT (n, "Invalid field name.", SNMLIB )
	DDPASSERT (strlen(n)<255, "Field name is too big.", SNMLIB)

	strcpy(c_Name, n);
	
	c_DataType = dt;
	c_Data = data;
	c_Index = ind;
}

BOOL TList::IsSame (const char* n, const unsigned int ind, const unsigned char dt)
{
	DDPASSERT (n, "Invalid field name.", SNMLIB)
	DDPASSERT (c_Name, "Invalid object error (internal error).", SNMLIB)

	return ( (strncmp(n,c_Name,255)==0) && (dt == c_DataType) && (c_Index == ind) );
}

TList * TList::Find (const char* n, const unsigned int ind, const unsigned char dt)
{
    TList *df = this;

    while(df && (df->m_next != this) && !df->IsSame (n, ind, dt) ) 
	{
		df = df->m_next;
	}

    if (df && df->IsSame (n, ind, dt)) return (TList *)df;

    df = this->m_prev;

    while(df && (df->m_prev != this) && !df->IsSame (n, ind, dt) )
	{
		df = df->m_prev;
	}

	if (df && df->IsSame (n, ind, dt)) return (TList *)df;

    return (TList *)0;
}

TList * TList::Find (const TList & a)
{
    TList *df = this;

    while(df && (df->m_next != this) && !df->IsSame (a.c_Name, a.c_Index, a.c_DataType) ) df = df->m_next;
    if (df->IsSame (a.c_Name, a.c_Index, a.c_DataType)) return (TList *)df;

    df = this->m_prev;
    while(df && (df->m_prev != this) && !df->IsSame (a.c_Name, a.c_Index, a.c_DataType) ) df = df->m_prev;
    if (df->IsSame (a.c_Name, a.c_Index, a.c_DataType)) return (TList *)df;

    return (TList *)0;
}

//**************************************************
// navigation of the list;
//**************************************************

//**************************************************
TList  *
TList::Head  (void) const
{
    const TList *dl = this;
    while(dl && dl->m_prev != this && dl->m_prev) dl = dl->m_prev;
    return (TList *)dl;
}

//**************************************************
TList  *
TList::Tail  (void) const
{
    const TList *dl = this;
    while(dl && dl->m_next != this && dl->m_next) dl = dl->m_next;
    return (TList *)dl;
}

//**************************************************
TList  *
TList::Next  (void) const
{
    return m_next;
}

//**************************************************
TList  *
TList::Prev  (void) const
{
    return m_prev;
}

//**************************************************
// list management;
//**************************************************

//**************************************************
void          
TList::Add   (TList *dl)
{
    DDPASSERT (dl, "Invalid reference object (internal error).", SNMLIB)
    DDPASSERT (dl != this, "Object already in the list (internal error).", SNMLIB)
    dl->m_prev = (TList *)0;
    dl->m_next = (TList *)0;

    Join(dl);
}

//**************************************************
void          
TList::Join  (TList *dl)
{
    DDPASSERT (dl, "Invalid reference object (internal error).", SNMLIB)

    TList *dh = dl->Head();
    TList *dt = dl->Tail();

    TList *el = this;

    if (el->m_next)
    {
	    el->m_next->m_prev = dt;
        dt->m_next         = el->m_next;
    }
    
	dh->m_prev = el;
    el->m_next = dh;
}

//**************************************************
void          
TList::Unlink(void)
{
    if (m_prev)
    {
        m_prev->m_next = m_next;
    }

    if (m_next)
    {
        m_next->m_prev = m_prev;
    }

    m_next = m_prev = (TList *)0;
}

const TList & TList::operator = (const TList &l)
{
	strcpy(c_Name,l.c_Name);
	c_DataType = l.c_DataType;
	c_Data = l.c_Data; 
	c_Index = l.c_Index;
	m_next = l.m_next;
	m_prev = l.m_prev;
		
	return * this;
}

//**************************************************
// Count the number of elements;
//**************************************************

//**************************************************
unsigned int 
TList::Num   (unsigned char dt) const
{
	const TList *dl;

    dl      = Head();

    const TList   *ds    = dl;
    unsigned int  index = 0;

    while (dl && dl->m_next != ds)
    {
		if ( dt == 0 || dl->c_DataType == dt )
			index++;

		dl = dl->m_next;
    }

	if (dl && dl->m_next == ds)
		if ( dt == 0 || dl->c_DataType == dt )
			index++;

	return index;
}

//**************************************************
//**************************************************

SNM::SNM()
{
	List = (TList *)0;
}

SNM::~SNM()
{
	TList * tl, *ts;

	if (List)
	{
		tl = List->Head();

		while ( tl )
		{
			ts = tl->Next();
			delete tl;
			tl = ts;
		}
	}
}

SNM::SNM ( const SNM &source )
{
	* this = source;
}

void SNM::Add (const char *  Name, const unsigned char DataType, const SNMDataClass &Data)
{
	Add ( Name, 0, DataType, Data );
}

void SNM::Add (const char * Name, const unsigned int Index, const unsigned char DataType, const SNMDataClass &Data)
{
	TList * CL;

	DDPASSERT ( DataType, "Invalid data type.", SNMLIB )
	
	if ( !List || !( CL = List->Find (Name, Index, DataType)))
	{
		DDPASSERT ( CL = new TList (Name, Index, DataType, Data), "Memory allocation failed (system error).", SNMLIB );
		
		if (!List) 
		{ 
			List = CL;
		}
		else
		{
			List->Add (CL);
			List = CL;
		}
	}
	else
	{
		CL->Update (Name, Index, DataType, Data);
		List = CL;
	}
}

const SNM &SNM::operator= (const SNM &source)
{
	TList * CL = (TList *)0;
	const TList * SL = source.List->Head ();

	DDPASSERT (List = new TList (* SL), "Memory allocation failed (system error).", SNMLIB )
	SL = SL->Next();

	while (SL)
	{
		DDPASSERT ( CL = new TList ( * SL ), "Memory allocation failed (system error).", SNMLIB )
		List->Add ( CL );
		SL = SL->Next ();
	}

	return * this;
}

void SNM::Remove (const char * Name, const unsigned char DataType)
{
	Remove (Name, 0, DataType);
}

void SNM::Remove (const char * Name, const unsigned int Index, const unsigned char DataType)
{
	DDPASSERT ( DataType, "Invalid data type.", SNMLIB )

	TList * CL = List->Find (Name, Index, DataType);

	if (!CL)
		return;

	if ( List == CL )
	{
		if (CL->Next())
			List = CL->Next();
		else if (CL->Prev())
			List = CL->Prev();
		else
			List = (TList *)0;
	}
			
	delete CL;
}


void SNM::Update (const char * Name, const unsigned int Index, const unsigned char DataType, const SNMDataClass &Data)
{
	Add(Name,Index,DataType,Data);
}

const SNMDataClass SNM::operator() (const char * Name, const unsigned char DataType ) 
{
	TList * CL = List->Find(Name, 0, DataType);
	
	if (!(CL) )
		return SNMDataClass();

	List = CL;

	return CL->Data();
}
	
const SNMDataClass SNM::operator() (const char * Name, const unsigned int Index, const unsigned char DataType ) 
{
	TList * CL = List->Find(Name, Index, DataType);
	
	if (!(CL) )
		return SNMDataClass();

	List = CL;

	return CL->Data();
}

const SNMDataClass SNM::Get (const char * Name, const unsigned char DataType ) 
{
	TList * CL = List->Find(Name, 0, DataType);
	
	if (!(CL) )
		return SNMDataClass();

	List = CL;

	return CL->Data();
}
	
const SNMDataClass SNM::Get (const char * Name, const unsigned int Index, const unsigned char DataType ) 
{
	TList * CL = List->Find(Name, Index, DataType);
	
	if (!(CL) )
		return SNMDataClass();

	List = CL;

	return CL->Data();
}

const BOOL SNM::IsDefined (const char * Name, const unsigned char DataType)
{
	return (List) ? (List->Find (Name, 0, DataType)) ? true : false : false;
}

const BOOL SNM::IsDefined (const char * Name, const unsigned int Index, const unsigned char DataType)
{
	return (List) ? (List->Find (Name, Index, DataType)) ? true : false : false;
}

const SNM SNM::operator & (const SNM &second) const
{
	SNM out;
	TList * CL = (TList *)0;
	const TList * SL = List->Head ();

	while (SL)
	{
		if ( second.List->Find ( * SL ) )
		DDPASSERT ( CL = new TList ( * SL ), "Memory allocation failed (system error).", SNMLIB )
		out.List->Add ( CL );
		SL = SL->Next ();
	}

	return out;
}

const SNM SNM::operator - (const SNM &second) const
{
	SNM out;

	TList * CL = (TList *)0;
	const TList * SL = List->Head ();

	while (SL)
	{
		if (!second.List->Find( * SL))
			if ( out.List )
			{
				DDPASSERT ( CL = new TList ( * SL ), "Memory allocation failed (system error).", SNMLIB )
				out.List->Add ( CL );
			}
			else
			{
				DDPASSERT ( out.List = new TList ( * SL ), "Memory allocation failed (system error).", SNMLIB )
			}

		SL = SL->Next ();
	}

	return out;
}

const SNM SNM::operator | (const SNM &second) const
{
	SNM out = * this;
	TList * CL = (TList *)0;
	const TList * SL = second.List->Head ();

	while (SL)
	{
		if ( !out.List->Find ( * SL ) )
		DDPASSERT ( CL = new TList ( * SL ), "Memory allocation failed (system error).", SNMLIB )
		out.List->Add ( CL );
		SL = SL->Next ();
	}

	return out;
}


		
const int SNM::Count(const unsigned char DataType)
{
	if (!List)
		return 0;
	return List->Num ( DataType );
}

/*
const char * SNM::Dump ( ) const
{
	static char a[128];
	char c[128], f[128];
	int nl = 4;

	TList * tl = List->Head();
	TList * ts = tl;

	while ( ts && ts->Next() != tl ) 
	{
		if ( ts->Name().GetLength() > nl )
			nl = ts->Name().GetLength();

		ts = ts->Next();
	}

	if ( ts && ts->Next() == tl )
	{
		if ( ts->Name().GetLength() > nl )
			nl = ts->Name().GetLength();
	}
		
	sprintf ( f, "       %%%ds   Index   DataType   Data\n", nl );
	sprintf ( c, f, "Name" );

	//a = CString(c);
	sprtinf (a, "%s", c);

	nl = 1;
	ts = tl;

	while ( ts && ts->Next() != tl ) 
	{
		if (ts->Index())
		{
			sprintf ( f, "%%03   %%%ds    %%03d    %%04d     %%s\n", nl );
			sprintf ( c, f, nl, (LPCTSTR)(CString("\"")+ts->Name()+CString("\"")), ts->Index(), ts->DataType(), (LPCTSTR)ts->Data().Format() );
		}
		else
		{
			sprintf ( f, "%%03   %%%ds           %%04d     %%s\n", nl );
			sprintf ( c, f, nl, (LPCTSTR)(CString("\"")+ts->Name()+CString("\"")), ts->DataType(), (LPCTSTR)ts->Data().Format() );
		}

		a = a+CString(c);
		nl++;

		ts = ts->Next();
	}

	if ( ts && ts->Next() == tl )
	{
		sprintf ( c, f, nl, (LPCTSTR)ts->Name(), ts->DataType(), (LPCTSTR)ts->Data().Format() );
		a = a+CString(c);
	}

	return a;

}
  */

