#include "VectorReferenceList.h"
#include <assert.h>

// create;
VectorReferenceList::VectorReferenceList()
{
     Init();
}

// copy;
VectorReferenceList::VectorReferenceList(const VectorReferenceList &vrl)
{
     Init();

     *this = vrl;
}

// load from binary file;
VectorReferenceList::VectorReferenceList(istream *in,
					 MsgList *ml)
{
     Init();

     assert(in);
     assert(ml);

     try
     {
	  uint32_t n = 0;

	  if (!BinaryFile::Read32BitLong(in, &n))
	  {
	       NewErrorMsg(msg, "Vector Reference List - ");
	       AddMsgType(msg);

	       msg += "unable to read number of vector references - aborting";
	       ml->AddMsg(msg);
	       return;
	  }
	  while(n)
	  {
	       VectorReference vr(in, ml);
	       if (ml->AddedMsgs())
	       {
		    VectorReference *v = m_vectorReferenceList;
		    while(v)
		    {
			 VectorReference *nn = (VectorReference *)v->Next();
			 delete v;
			 v = nn;
		    }
		    m_vectorReferenceList = (VectorReference *)0;
		    return;
	       }
	       AddVectorReference(vr);
	       n--;
	  }
     }
     catch(...)
     {
	  VectorReference *v = m_vectorReferenceList;
	  while(v)
	  {
	       VectorReference *n = (VectorReference *)v->Next();
	       delete v;
	       v = n;
	  }
	  m_vectorReferenceList = (VectorReference *)0;

	  throw;
     }
}


VectorReferenceList::~VectorReferenceList()
{
     VectorReference *v = m_vectorReferenceList;
     while(v)
     {
	  VectorReference *n = (VectorReference *)v->Next();
	  delete v;
	  v = n;
     }
     m_vectorReferenceList = (VectorReference *)0;
}


// member access;


#ifdef UNUSED_TEST_VectorReferenceList_CODE
const VectorReference *
VectorReferenceList::FindVectorReference (unsigned int offset) const
{
     const VectorReference *v = m_vectorReferenceList;
     while(v)
     {
	  if (*v == offset)
	  {
	       return v;
	  }
	  v = (const VectorReference *)v->Next();
     }
     return (const VectorReference *)0;
}
#endif // UNUSED_TEST_VectorReferenceList_CODE
const VectorReference *
VectorReferenceList::FirstVectorReference(void)                 const
{
     return m_vectorReferenceList;
}

const VectorReference *
VectorReferenceList::AddVectorReference  (unsigned int offset)
{
     return AddVectorReference(new VectorReference(offset));
}

const VectorReference *
VectorReferenceList::AddVectorReference  (const VectorReference &vr)
{
     return AddVectorReference(new VectorReference(vr));
}

const VectorReference *
VectorReferenceList::AddVectorReference  (VectorReference *vr)
{
     if (m_vectorReferenceList)
     {
	  m_vectorReferenceList->Add((Dlink *)vr);
     }
     else
     {
	  m_vectorReferenceList = vr;
     }
     return vr;
}
// comparison;
bool 
VectorReferenceList::SameVectorReferenceList(const VectorReferenceList &vrl) 
     const
{
     const VectorReference *vr1;
     const VectorReference *vr2;

    
     vr1 = m_vectorReferenceList;
     vr2 = vrl.m_vectorReferenceList;
     while(vr1 && vr2)
     {
	  if (*vr1 != *vr2)
	  {
	       return 0;
	  }
	  vr1 = (const VectorReference *)vr1->Next();
	  vr2 = (const VectorReference *)vr2->Next();
     }
     return (!vr1 && !vr2) ? 1 : 0;
}

bool 
VectorReferenceList::operator==(const VectorReferenceList &vrl) const
{
     return SameVectorReferenceList(vrl);
}

bool 
VectorReferenceList::operator!=(const VectorReferenceList &vrl) const
{
     return (*this == vrl) ? 0 : 1;
}

const VectorReferenceList &
VectorReferenceList::operator=(const VectorReferenceList &vrl)
{
     VectorReference *v = m_vectorReferenceList;
     while(v)
     {
	  VectorReference *n = (VectorReference *)v->Next();
	  delete v;
	  v = n;
     }
     m_vectorReferenceList = (VectorReference *)0;

     const VectorReference *vr = vrl.m_vectorReferenceList;
     while(vr)
     {
	  AddVectorReference(*vr);
	  vr = (const VectorReference *)vr->Next();
     }

     return *this;
}

#ifdef TEST_VectorReferenceList

int
main(int argc, char **argv)
{
     VectorReferenceList vrl;
     if (vrl.NumVectorReferences() != 0) return 1;

     vrl.AddVectorReference(10);

     if (vrl.NumVectorReferences() != 1) return 1;

     const VectorReference *vr;

     vr = vrl.FindVectorReference(10);
     if (!vr) return 1;

     if (*vr != 10) return 1;

     char *fileName  = "VectorReferenceList.dat";
     char *asciiFile = "VectorReferenceList.txt";

     ofstream bout(fileName, ios::out | ios::binary);
     if (!bout)
     {
	  cout << "File '" << fileName << "' could not be opened\n";
	  return 1;
     }

     vrl.WriteBinary(&bout);
    
     bout.close();

     ifstream bin(fileName, ios::in | ios::binary);
     if (!bin)
     {
	  cout << "File '" << fileName << "' could not be opened\n";
	  return 1;
     }

     MsgList ml;

     VectorReferenceList *vrl2 = new VectorReferenceList(&bin, &ml);
     bin.close();

     if (ml.NumMsgs())                   return 1;

     if (*vrl2 != vrl)                     return 1;

     delete vrl2;

     return 0;
}

#endif
