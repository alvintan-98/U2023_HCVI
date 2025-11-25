#include "PTDIList.h"
#include "msd/Core/Include/SourceFile.h"
#include <assert.h>

// create;
PTDIList::PTDIList()
{
     Init();
}

// copy;

PTDIList::PTDIList(const PTDIList &ptdiList)
{
     Init();
     *this = ptdiList;
}

// load from binary file;
PTDIList::PTDIList(istream        *in,
		   MsgList        *ml)
{
     Init();

     assert(in);
     assert(ml);

     try
     {
	  uint32_t n = 0;

	  if (!BinaryFile::Read32BitLong(in, &n))
	  {
	       NewErrorMsg(msg, "pattern tracking information list - ");
	       AddMsgType(msg);

	       msg += "unable to read PTDI number";
	       ml->AddMsg(msg);
	       return;
	  }

	  if (n < 1)
	  {
	       NewErrorMsg(msg, "pattern tracking information list - ");
	       AddMsgType(msg);
	       msg += "invalid number of tracking blocks "
		    "- aborting";

	       ml->AddMsg(msg);
	       return;
	  }

	  while(n)
	  {
	       PTDI *p = new PTDI(in, ml);
	       if (ml->AddedMsgs())
	       {
		    delete p;
		    return;
	       }
	       if (m_ptdiList)
	       {
		    m_ptdiList->Add((Dlink *)p);
	       }
	       else
	       {
		    m_ptdiList = p;
	       }
	       n--;
	  }
     }
     catch (...)
     {
	  throw;
     }
}

PTDIList::~PTDIList()
{
     PTDI *p = m_ptdiList;
     while(p)
     {
	  PTDI *n = (PTDI *)p->Next();
	  delete p;
	  p = n;
     }
     m_ptdiList = (PTDI *)0;
}


const PTDI    *
PTDIList::AddPTDI    (const PTDI &ptdi,
		      DlinkAddOperation dlOpp)
{
     PTDI *p = new PTDI(ptdi);

     if (m_ptdiList)
     {
	  m_ptdiList->Add((Dlink *)p, dlOpp);
	  m_ptdiList = (PTDI *)m_ptdiList->Head();
     }
     else
     {
	  m_ptdiList = p;
     }
     return (const PTDI *)p;
}


const PTDI    *
PTDIList::GetAtPTDI  (unsigned int index) const
{
     return (m_ptdiList) ? 
	  (const PTDI *)m_ptdiList->GetAt(index) : (const PTDI *)0;
}


const PTDIList &
PTDIList::operator=(const PTDIList &ptdiList)
{
     PTDI *p = m_ptdiList;
     while(p)
     {
	  PTDI *n = (PTDI *)p->Next();
	  delete p;
	  p = n;
     }
     m_ptdiList = (PTDI *)0;

     const PTDI *np;
     np = ptdiList.m_ptdiList;
     while(np)
     {
	  AddPTDI(*np);
	  np = (const PTDI *)np->Next();
     }
     return *this;
}

bool           
PTDIList::SamePTDIList(const PTDIList &pl)  const
{
     const PTDI *p1;
     const PTDI *p2;

     p1 = m_ptdiList;
     p2 = pl.m_ptdiList;
     while(p1 && p2 && *p1 == *p2)
     {
	  p1 = (const PTDI *)p1->Next();
	  p2 = (const PTDI *)p2->Next();
     }
     return (!p1 && !p2) ? 1 : 0;
}

bool           
PTDIList::operator== (const PTDIList &pl)  const
{
     return SamePTDIList(pl);
}

bool           
PTDIList::operator!= (const PTDIList &pl)  const
{
     return (*this == pl) ? 0 : 1;
}

#ifdef TEST_PTDIList

int
main(int argc, char **argv)
{
     PTDIList pl1;

     if (pl1.NumPTDI() != 0) return 1;

     PTDI p1("A", "ptdi test", "1.0");
     PTDI p2("B", "ptdi test", "1.0");

     pl1.AddPTDI(p1);
     pl1.AddPTDI(p2);

     if (pl1.NumPTDI() != 2) return 1;

     PTDIList *pl2 = new PTDIList(pl1);

     if (pl1 != *pl2) return 1;

     delete pl2;

     char *fileName  = "PTDIList.dat";
     char *asciiFile = "PTDIList.txt";

     ofstream bout(fileName, ios::out | ios::binary);
     if (!bout)
     {
	  cout << "File '" << fileName << "' could not be opened\n";
	  return 1;
     }

     pl1.WriteBinary(&bout);
     bout.close();
    
     ifstream bin(fileName, ios::in | ios::binary);
     if (!bin)
     {
	  cout << "File '" << fileName << "' could not be opened\n";
	  return 1;
     }

     MsgList ml;
     pl2 = new PTDIList(&bin, &ml);
     bin.close();

     if (ml.NumMsgs() != 0)   return 1;
     if (pl1 != *pl2)         return 1;
     if (pl2->NumPTDI() != 2) return 1;

     const PTDI *p;

     p = pl2->GetAtPTDI(0);
     if (!p)                  return 1;
     if (*p != p1)            return 1;

     p = pl2->GetAtPTDI(1);
     if (!p)                  return 1;
     if (*p != p2)            return 1;

     p = pl2->GetAtPTDI(2);
     if (p)                   return 1;

     ofstream aout(asciiFile, ios::out | ios::binary);
     if (!aout)
     {
	  cout << "File '" << asciiFile << "' could not be opened\n";
	  return 1;
     }

     pl2->WriteASCII(&aout);
     aout.close();

     delete pl2;

     return 0;
}

#endif
