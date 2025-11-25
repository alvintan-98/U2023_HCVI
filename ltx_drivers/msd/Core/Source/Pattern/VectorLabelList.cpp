#include "VectorLabelList.h"
#include <assert.h>
#include <string>

#include <cstring>


VectorLabelList::VectorLabelList(const VectorLabelList &vll)
{
     Init();

     *this = vll;
}

VectorLabelList::VectorLabelList(istream *in,
                                 MsgList *ml)
{
     Init();

     assert(in);
     assert(ml);

     uint32_t n  = 0;
     VectorLabel  *vl = (VectorLabel *)0;
     try
     {
	  if (!BinaryFile::Read32BitLong(in, &n))
	  {
	       n = 0;

	       NewErrorMsg(msg, "vector label list - ");
	       AddMsgType(msg);

	       msg += "unable to read number of vector labels - "
		    "setting number to zero";
	       ml->AddMsg(msg);
	  }

	  while(n)
	  {
	       vl = new VectorLabel(in, ml);
	       if (!ml->AddedMsgs())
	       {
		    AddVectorLabel(vl);
		    vl = (VectorLabel *)0;
		    n--;
	       }
	       else
	       {
		    delete vl;
		    return;
	       }
	  }
     }
     catch(...)
     {
	  if (vl) delete vl;
	  vl =  m_vectorLabelList;
	  while(vl)
	  {
	       VectorLabel *nn = (VectorLabel *)vl->Next();
	       delete vl;
	       vl = nn;
	  }
	  m_vectorLabelList = (VectorLabel *)0;
	  throw;
     }
}

VectorLabelList::~VectorLabelList()
{ 
     VectorLabel *label = m_vectorLabelList;
     while(label)
     {
	  VectorLabel *n=(VectorLabel *)label->Next();
	  delete label;
	  label = n;
     }
     m_vectorLabelList = (VectorLabel *)0;
}



const VectorLabel  *
VectorLabelList::GetAtVectorLabel(unsigned int index) const
{
     if (m_vectorLabelList) 
     {
	  return (const VectorLabel *) m_vectorLabelList->GetAt(index);
     }
     return (const VectorLabel *)0;
}

unsigned int      
VectorLabelList::NumVectorLabels(void) const
{ 
     if (m_vectorLabelList) 
     {
	  return m_vectorLabelList->Num();
     }
     return 0;
}

const VectorLabel *
VectorLabelList::FindVectorLabel(const char *name) const
{ 
     const VectorLabel *label = m_vectorLabelList;
     while(label && name && *name)
     {
	  if (_stricmp(label->Name(), name) == 0)
	       return label;
	  label = (const VectorLabel *)label->Next();
     }
     return (const VectorLabel *)0;
}

const VectorLabel *
VectorLabelList::FindVectorLabel (unsigned int offset) const
{
     const VectorLabel *label = m_vectorLabelList;
     while(label)
     {
	  if (*label == offset)
	       return label;
	  label = (const VectorLabel *)label->Next();
     }
     return (const VectorLabel *)0;
}

const VectorLabel  *
VectorLabelList::FirstVectorLabel(void)               const
{
     return m_vectorLabelList;
}

void            
VectorLabelList::ConvertToLocalName   (const char      *preFix)
{
     VectorLabel *vl = m_vectorLabelList;
     while(vl)
     {
	  vl->ConvertToLocalName(preFix);
	  vl = (VectorLabel *)vl->Next();
     }
}

void VectorLabelList::AdjustVectorOffsets(unsigned int startAfter, unsigned int adjustment)
{
    VectorLabel *vl = m_vectorLabelList;
    unsigned int offset;
    while(vl) {
        offset = vl->Offset();
        if (offset > startAfter) {
            offset += adjustment;
            vl->Offset(offset);
        }

        VectorReference *vr = (VectorReference*) vl->FirstVectorReference();
        while(vr) {
            offset = vr->Offset();
            if (offset > startAfter) {
                offset += adjustment;
                vr->Offset(offset);
            }

            vr = (VectorReference *)vr->Next();
        }

        vl = (VectorLabel *)vl->Next();
    }
}

const VectorLabel *
VectorLabelList::AddVectorLabel(const VectorLabel &label)
{ 
     VectorLabel *nlabel = new VectorLabel(label);
     return AddVectorLabel(nlabel);
}

const VectorLabel *
VectorLabelList::AddVectorLabel(VectorLabel *label)
{ 
     if (m_vectorLabelList)
     {
	  m_vectorLabelList->Add((Dlink *)label);
     }
     else
     {
	  m_vectorLabelList = label;
     }
     return (const VectorLabel *)label;
}

bool 
VectorLabelList::SameVectorLabelList(const VectorLabelList &vll) const
{
     const VectorLabel *vl1;
     const VectorLabel *vl2;

     vl1 = m_vectorLabelList;
     vl2 = vll.m_vectorLabelList;

     while(vl1 && vl2 && *vl1 == *vl2)
     {
	  vl1 = (const VectorLabel *)vl1->Next();
	  vl2 = (const VectorLabel *)vl2->Next();
     }
     return (!vl1 && !vl2) ? 1 : 0;
}

bool 
VectorLabelList::operator==         (const VectorLabelList &vll) const
{
     return (SameVectorLabelList(vll)) ? 1 : 0;
}

bool 
VectorLabelList::operator!=         (const VectorLabelList &vll) const
{
     return (*this == vll) ? 0 : 1;
}

const VectorLabelList &
VectorLabelList::operator=(const VectorLabelList &vll)
{
     VectorLabel *label = m_vectorLabelList;
     while(label)
     {
	  VectorLabel *n=(VectorLabel *)label->Next();
	  delete label;
	  label = n;
     }
     m_vectorLabelList = (VectorLabel *)0;
     label = vll.m_vectorLabelList;
     while(label)
     {
	  AddVectorLabel(*label);
	  label = (VectorLabel *)label->Next();
     }
     return *this;
}

#ifdef TEST_VectorLabelList

int
main(int argc, char **argcv)
{
     char *line1 = ".extern Line1";
     char *line2 = ".extern Line2 ";

     MsgList ml;
     SourceFile sf;
     sf.AddSourceLine(line1, 1);
     sf.AddSourceLine(line2, 2);

     VectorLabel label1(&sf, &ml);

     sf.NextSourceLine();
     VectorLabel label2(&sf, &ml);

     VectorLabelList *vll = new VectorLabelList;

     vll->AddVectorLabel(label1);
     vll->AddVectorLabel(label2);


     if (vll->NumVectorLabels() != 2) return 1;
     if (vll->FindVectorLabel("LINE1") == (const VectorLabel *)0) return 1;
     if (vll->FindVectorLabel("LINE2") == (const VectorLabel *)0) return 1;

     char *fileName      = "VectorLabelList.dat";
     char *asciiFile     = "VectorLabelList.txt";

     ofstream bout(fileName, ios::out | ios::binary);
     if (!bout)
     {
	  cout << "File '" << fileName << "' could not be opened\n";
	  return 1;
     }

     vll->WriteBinary(&bout);
     bout.close();

     delete vll;

     ifstream bin(fileName, ios::in | ios::binary);
     if (!bin)
     {
	  cout << "File '" << fileName << "' could not be opened\n";
	  return 1;
     }

     vll = new VectorLabelList(&bin, &ml);
     bin.close();

     if (vll->NumVectorLabels() != 2) return 1;
     if (vll->FindVectorLabel("line1") == (const VectorLabel *)0) return 1;
     if (vll->FindVectorLabel("line2") == (const VectorLabel *)0) return 1;

     const VectorLabel *label = vll->FindVectorLabel("line1");
     if (!label) return 1;

     ofstream aout(asciiFile, ios::out | ios::binary);
     if (!aout)
     {
	  cout << "File '" << asciiFile << "' could not be opened\n";
	  return 1;
     }

     vll->WriteASCII(&aout);
     aout.close();

     delete vll;
     return 0;
}


#endif


