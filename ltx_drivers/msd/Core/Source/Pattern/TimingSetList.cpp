#include "TimingSetList.h"
#include <assert.h>

// copy;
TimingSetList::TimingSetList(const TimingSetList &tsl)
{
     Init();

     *this = tsl;
}

// create;
TimingSetList::TimingSetList()
{
     Init();
}

// load from binary file;
TimingSetList::TimingSetList(istream *in,
                             MsgList *ml)
{
     Init();

     assert(in);
     assert(ml);

     try
     {
	  uint32_t i = 0;

	  if (!BinaryFile::Read32BitLong(in, &i))
	  {
	       i = 0;

	       NewErrorMsg(msg, "timing set list - ");
	       AddMsgType(msg);

	       msg += "unable to read timing set count - set to zero";
	       ml->AddMsg(msg);
	  }

	  while(i)
	  {
	       TimingSet ts(in, ml);
	       if (!ml->AddedMsgs())
	       {
		    AddTimingSet(ts);
		    i--;
	       }
	       else
	       {
		    return;
	       }
	  }
     }
     catch (...)
     {
	  TimingSet *ts = m_timingSetList;
	  while(ts)
	  {
	       TimingSet *n = (TimingSet *)ts->Next();
	       delete ts;
	       ts = n;
	  }
	  m_timingSetList = (TimingSet *)0;

	  throw;
    }
}



TimingSetList::~TimingSetList()
{
     TimingSet *ts = m_timingSetList;
     while(ts)
     {
	  TimingSet *n = (TimingSet *)ts->Next();
	  delete ts;
	  ts = n;
     }
     m_timingSetList = (TimingSet *)0;
}


// member access;

unsigned int    
TimingSetList::NumTimingSets (void)                const
{
     if (m_timingSetList)
     {
	  return m_timingSetList->Num();
     }
     return 0;
}

const TimingSet *
TimingSetList::GetAtTimingSet(unsigned int index) const
{
     if (m_timingSetList)
     {
	  return (const TimingSet *)m_timingSetList->GetAt(index);
     }
     return (const TimingSet *)0;
}


const TimingSet *
TimingSetList::FindTimingSet (const char   *name)  const
{
     const TimingSet *ts = m_timingSetList;
     while(ts)
     {
	  if (ts->SameLabel(name))
	  {
	       return ts;
	  }
	  ts = (const TimingSet *)ts->Next();
     }
     return (const TimingSet *)0;
}
 
signed int             
TimingSetList::FindTimingSetReference (const char   *name)  const
{
     if (!name || !*name)
	  return TSET_NOTFOUND;

     if (name && *name == '-' && *(name+1) == '\0')
	  return TSET_PREVIOUS;

     const TimingSet *ts     = m_timingSetList;
     signed int             tindex = 0;
     while(ts)
     {
	  if (ts->SameLabel(name))
	  {
	       return tindex;
	  }
	  ts = (const TimingSet *)ts->Next();
	  tindex++;
     }
     return TSET_NOTFOUND;
}

const TimingSet *
TimingSetList::AddTimingSet  (const TimingSet &ts,
                              MsgList          *ml,
                              const SourceFile *sf,
                              const SourceLine *sl)
{
     const TimingSet *cts;

     cts = FindTimingSet(ts.Name());
     if (cts)
     {
	  if (ml && ts != *cts)
	  {
	       NewErrorMsg(msg, "timing set list - ");
	       AddFileInfo(msg, sf, sl);
	       msg += "multiple timing sets with the same name";
	       msg += " and different channel maps found";
	       ml->AddMsg(msg);
	  }
	  // can not add timing set;
	  // return first definition;
	  return cts;
     }

     TimingSet *nts;

     nts = new TimingSet(ts);
     return AddTimingSet(nts);
}

const TimingSet *
TimingSetList::AddTimingSet  (TimingSet *ts)
{
     if (m_timingSetList)
     {
	  m_timingSetList->Add((Dlink *)ts);
     }
     else
     {
	  m_timingSetList = ts;
     }
     return (const TimingSet *)ts;
}

bool             
TimingSetList::SameTimingSetList(const TimingSetList &tsl) const
{
     const TimingSet *ts1 = m_timingSetList;
     const TimingSet *ts2 = tsl.m_timingSetList;

     while(ts1 && ts2 && *ts1 == *ts2)
     {
	  ts1 = (const TimingSet *)ts1->Next();
	  ts2 = (const TimingSet *)ts2->Next();
     }
     return (!ts1 && !ts2) ? 1 : 0;
}
 
bool             
TimingSetList::operator==       (const TimingSetList &tsl) const
{
     return (SameTimingSetList(tsl)) ? 1 : 0;
}

bool             
TimingSetList::operator!=       (const TimingSetList &tsl) const
{
     return (*this == tsl) ? 0 : 1;
}


const TimingSetList &
TimingSetList::operator=(const TimingSetList &tsl)
{
	if (this==&tsl) return *this;
     if (m_timingSetList)
     {
	  delete m_timingSetList;
	  m_timingSetList = (TimingSet *)0;
     }

     const TimingSet *ts = tsl.m_timingSetList;
     while(ts)
     {
	  AddTimingSet(*ts);
	  ts = (const TimingSet *)ts->Next();
     }

     return *this;
}

#ifdef TEST_TimingSetList

int
main(int argc, char **argv)
{
     PinList      pinList;
     pinList.AddPin(8);

     PinState     ps("io", pinList, PINSTATE_DRIVE);

     PinStateList psl;
     psl.AddPinState(ps);
 
     TimingSet     ts("Drive", psl);
     TimingSetList tsl;
     tsl.AddTimingSet(ts);

     if (tsl.NumTimingSets() != 1) return 1;
    
     char *fileName  = "TimingSetList.dat";
     char *asciiFile = "TimingSetList.txt";

     ofstream bout(fileName, ios::out | ios::binary);
     if (!bout)
     {
	  cout << "File '" << fileName << "' could not be opened\n";
	  return 1;
     }


     tsl.WriteBinary(&bout);

     bout.close();

     ifstream bin(fileName, ios::in | ios::binary);
     if (!bin)
     {
	  cout << "File '" << fileName << "' could not be opened\n";
	  return 1;
     }

     MsgList ml;
     TimingSetList *tsl2 = new TimingSetList(&bin, &ml);

     bin.close();

     if (tsl != *tsl2) return 1;

     ofstream aout(asciiFile, ios::out | ios::binary);
     if (!aout)
     {
	  cout << "File '" << asciiFile << "' could not be opened\n";
	  return 1;
     }

     tsl.WriteASCII(&aout);
     tsl2->WriteASCII(&aout);

     aout.close();

     delete tsl2;

     tsl2 = new TimingSetList(tsl);

     if (tsl != *tsl2) return 1;

     delete tsl2;

     return 0;
}

#endif
