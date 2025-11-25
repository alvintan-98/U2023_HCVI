#include "VectorReference.h"    
#include <assert.h>

#include <cstring>


// copy;
VectorReference::VectorReference(const VectorReference &vr) : Dlink()
{
     Init();

     *this = vr;
}

// create;
VectorReference::VectorReference(unsigned int offset)
{
     Init();

     m_offset = offset;
}

// load from binary file;
VectorReference::VectorReference(istream *in,
				 MsgList *ml)
{
     Init();

     assert(in);
     assert(ml);

     try
     {
	  if (!BinaryFile::Read32BitLong(in, &m_offset))
	  {
	       NewErrorMsg(msg, "Vector Reference - ");
	       AddMsgType(msg);

	       msg += "unable to read vector reference - aborting";
	       ml->AddMsg(msg);
	       m_offset = 0;
	       return;
	  }
     }
     catch(...)
     {
	  m_offset = 0;
	  throw;
    }
}

VectorReference::~VectorReference()
{
}



// member functions;
unsigned int    
VectorReference::Offset     (void)                           const
{
     return m_offset;
}

unsigned int    
VectorReference::Offset     (unsigned int         offset)
{
     m_offset = offset;
     return m_offset;
}

unsigned int    
VectorReference::IncrOffset (unsigned int         offset)
{
     m_offset += offset;
     return m_offset;
}

VectorReference &
VectorReference::IncrOffset (const VectorReference &vr)
{
     m_offset += vr.m_offset;
     return *this;
}

VectorReference &
VectorReference::operator=  (unsigned int          offset)
{
     m_offset = offset;
     return *this;
}

VectorReference &
VectorReference::operator=  (const VectorReference &vr)
{
     m_offset = vr.m_offset;
     return *this;
}

VectorReference &
VectorReference::operator+= (const VectorReference &vr)
{
     return IncrOffset(vr);
}

VectorReference &
VectorReference::operator+= (unsigned int          offset)
{
     IncrOffset(offset);
     return *this;
}

// comparison;

bool 
VectorReference::SameVectorReference(unsigned int offset)   const
{
     return (m_offset == offset) ? 1 : 0;
}

bool 
VectorReference::SameVectorReference(const VectorReference &vr) const
{
     return (m_offset == vr.m_offset) ? 1 : 0;
}

bool             
VectorReference::operator== (unsigned int offset)           const
{
     return SameVectorReference(offset);
}

bool             
VectorReference::operator!= (unsigned int offset)           const
{
     return (SameVectorReference(offset)) ? 0 : 1;
}

bool             
VectorReference::operator== (const VectorReference &vr)      const
{
     return SameVectorReference(vr);
}

bool             
VectorReference::operator!= (const VectorReference &vr)      const
{
     return (SameVectorReference(vr)) ? 0 : 1;
}

#ifdef TEST_VectorReference

int
main(int argc, char **argv)
{
     VectorReference vr(10);

     if (vr != 10) return 1;

     char *fileName  = "VectorReference.dat";
     char *asciiFile = "VectorReference.txt";

     ofstream bout(fileName, ios::out | ios::binary);
     if (!bout)
     {
	  cout << "File '" << fileName << "' could not be opened\n";
	  return 1;
     }

     vr.WriteBinary(&bout);
    
     bout.close();

     ifstream bin(fileName, ios::in | ios::binary);
     if (!bin)
     {
	  cout << "File '" << fileName << "' could not be opened\n";
	  return 1;
     }

     MsgList ml;

     VectorReference *vr2 = new VectorReference(&bin, &ml);
     bin.close();

     if (ml.NumMsgs())                   return 1;

     if (*vr2 != vr)                     return 1;
     if (*vr2 != vr.Offset())            return 1;
     if (*vr2 != 10)                     return 1;

     *vr2 += vr;
     if (*vr2 != 2 * vr.Offset())        return 1;

     delete vr2;

     return 0;
}

#endif
