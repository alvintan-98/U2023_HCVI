#include "ExtMicroCodeList.h"
#include <assert.h>

// create;
ExtMicroCodeList::ExtMicroCodeList(unsigned int offset)
{
     Init();

     m_offset = offset;
}

// copy;

ExtMicroCodeList::ExtMicroCodeList(const ExtMicroCodeList &xml) : Dlink()
{
     Init();

     *this = xml;
}

// Load from binary file;

ExtMicroCodeList::ExtMicroCodeList(istream *in,
				   MsgList *ml)
{
     Init();

     assert(in);
     assert(ml);

     uint32_t n  = 0;
     ExtMicroCode *xm = (ExtMicroCode *)0;
     try
     {
	  if (!BinaryFile::Read32BitLong(in, &m_offset))
	  {
	       NewErrorMsg(msg, "extended micro code list - ");
	       AddMsgType(msg);
	    
	       msg += "unable to read micro code list offset - aborting";
	       ml->AddMsg(msg);
	       return;
	  }

	  if (!BinaryFile::Read32BitLong(in, &n))
	  {
	       NewErrorMsg(msg, "extended micro code list - ");
	       AddMsgType(msg);
	    
	       msg += "unable to read micro code list number - aborting";
	       ml->AddMsg(msg);
	       return;
	  }

	  while(n)
	  {
	       ExtMicroCode *xm_1 = new ExtMicroCode(in, ml);
	       if (!ml->AddedMsgs())
	       {
		    if (m_extMicroCodeList)
		    {
			 m_extMicroCodeList->Add((Dlink *)xm_1);
		    }
		    else
		    {
			 m_extMicroCodeList = xm_1;
		    }
		    xm_1 = (ExtMicroCode *)0;
	       }
	       else
	       {
		    delete xm_1;
		    return;
	       }
	       n--;
	  }

     }
     catch (...)
     {
	  if (xm) delete xm;
	  xm = m_extMicroCodeList;
	  while(xm)
	  {
	       ExtMicroCode *nn = (ExtMicroCode *)xm->Next();
	       delete xm;
	       xm = nn;
	  }
	  m_extMicroCodeList = (ExtMicroCode *)0;

	  throw;
     }
}

ExtMicroCodeList::~ExtMicroCodeList()
{
     ExtMicroCode *xm = m_extMicroCodeList;
     while(xm)
     {
	  ExtMicroCode *n = (ExtMicroCode *)xm->Next();
	  delete xm;
	  xm = n;
     }
     m_extMicroCodeList = (ExtMicroCode *)0;
}
// member access;

unsigned int       
ExtMicroCodeList::NumExtMicroCodes   (void)                const
{
     return (m_extMicroCodeList) ?
	  m_extMicroCodeList->Num() :
	  0;
}

const ExtMicroCode *
ExtMicroCodeList::FirstExtMicroCode  (void)                const
{
     return m_extMicroCodeList;
}

const ExtMicroCode *
ExtMicroCodeList::AddExtMicroCode  (const ExtMicroCode &xm,
				    MsgList*)
{
     ExtMicroCode *nxm = new ExtMicroCode(xm);

     if (m_lastExtMicroCode)
     {
      
	  m_lastExtMicroCode->Add((Dlink *)nxm);
	  m_lastExtMicroCode = nxm;
     }
     else
     {
	  m_extMicroCodeList = m_lastExtMicroCode = nxm;
     }
     return (const ExtMicroCode *)nxm;
}

unsigned int       
ExtMicroCodeList::Offset    (void)                  const
{
     return m_offset;
}
unsigned int       
ExtMicroCodeList::Offset    (unsigned int offset)
{
     m_offset = offset;
     return m_offset;
}

// comparison;

bool 
ExtMicroCodeList::SameExtMicroCodeList(const ExtMicroCodeList &exml) const
{
     const ExtMicroCode *xm1;
     const ExtMicroCode *xm2;

     xm1 = m_extMicroCodeList;
     xm2 = exml.m_extMicroCodeList;

     while(xm1 && xm2)
     {
	  if (*xm1 != *xm2) return 0;
	  xm1 = (const ExtMicroCode *)xm1->Next();
	  xm2 = (const ExtMicroCode *)xm2->Next();
     }
     if (!xm1 && !xm2)
     {
	  return 1;
     }
     return 0;
}

bool 
ExtMicroCodeList::operator==          (const ExtMicroCodeList &exml) const
{
     return SameExtMicroCodeList(exml);
}

bool 
ExtMicroCodeList::operator!=          (const ExtMicroCodeList &exml) const
{
     return (*this == exml) ? 0 : 1;
}

const ExtMicroCodeList &
ExtMicroCodeList::operator=(const ExtMicroCodeList &exml)
{
     ExtMicroCode *xm = m_extMicroCodeList;
     while(xm)
     {
	  ExtMicroCode *n = (ExtMicroCode *)xm->Next();
	  delete xm;
	  xm = n;
     }
     m_extMicroCodeList = (ExtMicroCode *)0;

     const ExtMicroCode *exm = exml.m_extMicroCodeList;
     while(exm)
     {
	  AddExtMicroCode(*exm);
	  exm = (const ExtMicroCode *)exm->Next();
     }

     m_offset = exml.m_offset;

     return *this;
}

#ifdef TEST_ExtMicroCodeList

int
main(int argc, char **argv)
{
     ExtMicroCodeList xml;

     ExtMicroCode xm(2, DAC_SHIFT);

     if (xml.NumExtMicroCodes() != 0)   return 1;

     xml.AddExtMicroCode(xm);
     if (xml.NumExtMicroCodes() != 1)   return 1;

     const ExtMicroCode *xmp;

     xmp = xml.GetAtExtMicroCode(0);
     if (!xmp)                          return 1;
     if (*xmp != xm)                    return 1;

     ExtMicroCodeList *xml2;

     xml2 = new ExtMicroCodeList(xml);
     if (xml2->NumExtMicroCodes() != 1) return 1;
     if (*xml2 != xml)                  return 1;

     xmp = xml2->GetAtExtMicroCode(0);
     if (!xmp)                          return 1;
     if (*xmp != xm)                    return 1;

     char *fileName  = "ExtMicroCodeList.dat";
     char *asciiFile = "ExtMicroCodeList.txt";

     ofstream bout(fileName, ios::out | ios::binary);
     if (!bout)
     {
	  cout << "File '" << fileName << "' could not be opened\n";
	  return 1;        
     }

     xml2->WriteBinary(&bout);
     bout.close();

     delete xml2;

     ifstream bin(fileName, ios::in | ios::binary);
     if (!bin)
     {
	  cout << "File '" << fileName << "' could not be opened\n";
	  return 1;
     }

     MsgList ml;
     xml2 = new ExtMicroCodeList(&bin, &ml);
     bin.close();

     if (ml.NumMsgs() != 0)             return 1;

     if (xml2->NumExtMicroCodes() != 1) return 1;
     if (*xml2 != xml)                  return 1;

     xmp = xml2->GetAtExtMicroCode(0);
     if (!xmp)                          return 1;
     if (*xmp != xm)                    return 1;

     ofstream aout(asciiFile, ios::out | ios::binary);
     if (!aout)
     {
	  cout << "File '" << asciiFile << "' could not be opened\n";
	  return 1;
     }

     xml2->WriteASCII(&aout);
     aout.close();
    
     delete xml2;

     return 0;
}

#endif
