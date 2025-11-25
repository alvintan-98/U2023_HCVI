#include "Vector.h"
#include <assert.h>
#include <string>
#include <ctype.h>

const unsigned char VS_NORMAL               = 0x00;
const unsigned char VS_REF                  = 0x01; // vector is being referenced
const unsigned char VS_LVMTRANS             = 0x02; // vector is NOP and is followed;
                                                    // by two more NOP vectors as start 
                                                    // of LVM transition
const unsigned char VS_SUITABLEFORLVM       = 0x04;
const unsigned char VS_EXTMICROCODE         = 0x08; // Vector has ExtMicroCodeList;
const unsigned char VS_LABEL                = 0x10; // Vector has label;
const unsigned char VS_BREAK                = 0x20; // Vector has breakpoint set;
const unsigned char VS_BAD_FOR_LVM_TRANS    = 0x40; // Vector can be in the transition to DPM period
const unsigned char VS_SUITABLE_LVM_SWITCH  = 0x80; // Vector can be switching point to DPM

// copy;
Vector::Vector(const Vector &vector) : Dlink()
{
     Init();

     *this = vector;
}

// create;
Vector::Vector(unsigned int           curOffset,
	       const OpCode           *opCode,
	       const VectorData       *vectorData,
	       const ExtMicroCodeList *extMicroCodeList)

{
     Init();
	
     assert(opCode);
     assert(vectorData);

     m_opCode          = new OpCode         (*opCode);
     m_vectorData      = new VectorData     (*vectorData);

     if (extMicroCodeList)
     {
	  m_extMicroCodeList = new ExtMicroCodeList(*extMicroCodeList);
     }
     else
     {
	  m_extMicroCodeList = new ExtMicroCodeList;
     }

     m_extMicroCodeList->Offset(curOffset);
}


// parse;
// [<vector label>] <opcode> <vector data> [<extended microcode>];
Vector::Vector(SourceFile            *sf,
	       MsgList               *ml,
	       const PatternHeader   *ph,
	       unsigned int          offset)
{
     Init();

     assert(sf);
     assert(ml);
     assert(ph);

     VectorLabelList       *vll = (VectorLabelList *)ph->GetVectorLabelList();
     const PatternLabel    *pl  = ph->GetPatternLabel();

     assert(vll);
     assert(pl);
     assert(pl->NumChannelMaps());

     const SourceLine *sl;
     sl = sf->CurSourceLine();

     assert(sl);

     string             line = sl->Line();
     unsigned int       x    = line.size();
     char               *s    = new char[x+1];
     char               *h    = s;

     strncpy(s, line.c_str(), x);
     s[x] = '\0';

     unsigned int n;

     while(*s && isspace(*s)) s++;

     while(VectorLabel::IsVectorLabel(s))
     {
	  n = ml->NumMsgs();
	  VectorLabel vl(&s, ml, sf, sl);

	  if (n != ml->NumMsgs())
	  {
	       NewErrorMsg(msg, "vector - ");
	       AddFileInfo(msg, sf, sl);
	       msg += "ignoring bad vector label";
	       ml->AddMsg(msg);
	  }
	  else
	  {
	       // no error check for dups;
	       VectorLabel *fvl = (VectorLabel *)vll->FindVectorLabel(vl.Name());
	       if (fvl)
	       {
		    if (fvl->IsDefined())
		    {
			 NewErrorMsg(msg, "vector - ");
			 AddFileInfo(msg, sf, sl);
			 msg += "duplicate label definitions found for '";
			 msg += vl.Name();
			 msg += "' previous definition is at offset '";
			 msg += fvl->Offset();
			 msg += "'";
			 ml->AddMsg(msg);
		    }
		    else
		    {
			 fvl->Offset(offset);
			 m_state |= VS_LABEL;
		    }
	       }
	       else
	       {
		    // not found - local label at offset;
		    VectorLabel nvl(vl.Name(),
				    VL_LOCAL | VL_DEFINED,
				    offset);
		    vll->AddVectorLabel(nvl);
		    m_state |= VS_LABEL;
	       }
	  }

	  while(*s && isspace(*s)) s++;
	  if (*s) 
	  {
	       // only one vector label per line;
	       break;
	  }
	  else
	  {
	       // see if we have more vector labels on the next line;
	       delete []h;
		   h = NULL;
	       sl = sf->NextSourceLine();
	       if (sl)
	       {
		    line = sl->Line();
		    unsigned int xx = line.size();
		    s = h  = new char[xx+1];
		    strncpy(s, line.c_str(), xx);
		    while(*s && isspace(*s)) s++;
	       }
	       else
	       {
		    NewErrorMsg(msg, "vector - ");
		    AddFileInfo(msg, sf, sl);
		    msg += "unexpected end of file";
		    msg += "adding halt vector";
		    ml->AddMsg(msg);

		    // create dummy opcode;
		    CondArg    ca(CONDARG_NONE);
		    NumericArg na(NUMERICARG_NONE, 0);
		    NumericArg cntr(NUMERICARG_NONE, 0);
		    m_opCode = new OpCode(OPCODE_HALT, ca, na);

		    // create dummy vector data;
		    n                 = pl->NumChannelMaps();
		    ChannelData **cdp = new ChannelData *[n];
		    memset(cdp, 0, sizeof(ChannelData *) * n);

		    unsigned int i;
		    for(i=0; i < n; i++)
		    {
			 unsigned int numPins;
			 const ChannelMap *chmap = pl->GetAtChannelMap(i);
			 if (chmap)
			 {
			      numPins = chmap->NumPins();
			 }
			 else
			 {
			      numPins = 0;
			 }
			 cdp[i] = new ChannelData(CV_0,
						  numPins);
		    }

		    // assign dummy vector data;
		    m_vectorData = new VectorData(n, (const ChannelData **)cdp);

		    // clean up;
		    for(i=0; i < n; i++)
		    {
			 delete cdp[i];
		    }
		    delete []cdp;
		    delete []h;
			h = NULL;
		    return;
	       } 
	  }
     } // while IsVectorLabel (one per line);

     m_opCode     = new OpCode    (&s, ml, vll, offset, sf, sl);

     m_vectorData = new VectorData(&s, ml, pl, (const VectorData *)0, sf, sl);

     while(*s && isspace(*s)) s++;

     while (*s)
     {
	  n = ml->NumMsgs();
	  ExtMicroCode xm(&s, ml, ph, sf, sl);
	  if (n != ml->NumMsgs())
	  {
	       NewErrorMsg(msg, "vector - ");
	       AddFileInfo(msg, sf, sl);

	       msg += "bad micro code - ignoring rest of line";
	       ml->AddMsg(msg);

	       while(*s) s++;
	  }
	  else if (xm.Type() != XMC_NONE)
	  {
	       if (!m_extMicroCodeList)
	       {
		    m_extMicroCodeList = new ExtMicroCodeList;
		    m_extMicroCodeList->Offset(offset);
	       }
	       m_extMicroCodeList->AddExtMicroCode(xm, ml);
	  }
     }

     SetSuitableForLVM();
     delete []h;\
	 h = NULL;
}

Vector::~Vector()
{
     if (m_opCode)
     {
	  delete m_opCode;
	  m_opCode = (OpCode *)0;
     }
     if (m_vectorData)
     {
	  delete m_vectorData;
	  m_vectorData = (VectorData *)0;
     }
     if (m_extMicroCodeList)
     {
	  delete m_extMicroCodeList;
	  m_extMicroCodeList = (ExtMicroCodeList *)0;
     }
}
#ifdef TEST_Vector
// save to file;
void               
Vector::WriteBinary(ostream *out,
		    bool   compact) const
{
     assert(out);
     assert(m_opCode);
     assert(m_vectorData);

	  out->write((const char *)&m_state, 1);
	  m_opCode->    WriteBinary(out);
	  m_vectorData->WriteBinary(out, compact);

	  if (m_extMicroCodeList)
	  {
	       m_extMicroCodeList->WriteBinary(out);
	  }
	  else
	  {
	       ExtMicroCodeList xml;
	       xml.WriteBinary(out);
	  }
     }
#endif


// member access;

const OpCode      *
Vector::GetOpCode     (void)      const
{
     return m_opCode;
}


const VectorData  *
Vector::GetVectorData (void)      const
{
     return m_vectorData;
}


void
Vector::SetSuitableForLVM (void)
{
     m_state &= ~VS_SUITABLEFORLVM;

     Vector *vp; 
     bool flag = true;

     //vector next after JSR is NOT sutable for LVM
     vp = (Vector*)this->Prev();
     if (vp)
	  if ( (*vp == OPCODE_JSR) || (*vp == OPCODE_CJSR) ) {
	       flag = false;
	  }
	
     if ((*this == OPCODE_NOP || *this == OPCODE_REP) &&
	 flag &&
	 (m_state & VS_REF) == VS_NORMAL)
     {
	  const ExtMicroCode *xm = (m_extMicroCodeList)
	       ? m_extMicroCodeList->FirstExtMicroCode() 
	       : (const ExtMicroCode *)0;
	  while(xm)
	  {
	       switch(xm->Type())
	       {
		    // TEMP we should make sure we are the correct platform
		    // only can be set if STEPTECH_DD1DD1 so not a problem yet
	       case XMC_CFLAG:
	       {
		    unsigned int cbits = xm->GetControlBits();
		    if (cbits & (CF_SEQSYNCT0 | CF_SEQMASTER | CF_SBSYNC))
		    {
			 return;
		    }
		    xm = (const ExtMicroCode *)xm->Next();
		    break;
	       }
	       // TEMP we should make sure we are the correct platform
	       // allowed for all platforms that support svm & lvm type memory
	       // so not a problem yet
	       case XMC_NONE:
	       case XMC_TSET:
	       {
		    xm = (const ExtMicroCode *)xm->Next();
		    break;
	       }
	       // TEMP we should make sure we are the correct platform
	       // only can be set if LTXFX_DD1 so not a problem yet
	       case XMC_WTC:
	       {
		    switch (xm->GetWaveTypeOpcode())
		    {
		    case WTC_HOLD:
		    case WTC_NEXT:
		    {
			 xm = (const ExtMicroCode *)xm->Next();
			 break;
		    }
		    default:
		    {
			 return;
		    }
		    }
		    break;
	       }
	       default:
	       {
		    return;
	       }
	       }
	  }
	  m_state |= VS_SUITABLEFORLVM;
     }
     return;
}
	

bool       
Vector::SameVector         (const Vector          &v)   const
{
     return (SameOpCode          (v) &&
	     SameState           (v) &&
	     SameVectorData      (v) &&
	     SameExtMicroCodeList(v)) ? 1 : 0;
}

bool
Vector::SameState          (const Vector          &v)   const
{
     return (m_state == v.m_state) ? 1 : 0;
}

bool                   
Vector::SameOpCode       (const Vector &vector) const
{
     assert(m_opCode     && vector.m_opCode);

     return m_opCode->SameOpCode(*vector.m_opCode);
}

bool                   
Vector::SameOpCode       (const OpCode &oc) const
{
     assert(m_opCode);

     return m_opCode->SameOpCode(oc);
}

bool       
Vector::SameOpCodeType     (OpCodeType             oct) const
{
     assert(m_opCode);

     return m_opCode->SameOpCodeType(oct);
}
bool    
Vector::SameNumericArg     (const NumericArg      &na)  const
{
     assert(m_opCode);

     return m_opCode->SameNumericArg(na);
}


bool    
Vector::SameNumericArgType (NumericArgType         nat) const
{
     assert(m_opCode);

     return m_opCode->SameNumericArgType(nat);
}

bool                   
Vector::SameVectorData    (const Vector &vector) const
{
     assert(m_vectorData && vector.m_vectorData);

     return (*m_vectorData == *vector.m_vectorData) ? 1 : 0;
}

bool                   
Vector::SameVectorData    (const VectorData &vd) const
{
     assert(m_vectorData);

     return (*m_vectorData == vd) ? 1 : 0;
}

bool       
Vector::SameExtMicroCodeList(const Vector &v) const
{
     return ((!m_extMicroCodeList && !v.m_extMicroCodeList) ||
	     (( m_extMicroCodeList &&  v.m_extMicroCodeList && 
		m_extMicroCodeList
		->SameExtMicroCodeList(*v.m_extMicroCodeList)) ||
	      ( m_extMicroCodeList && !v.m_extMicroCodeList &&
		m_extMicroCodeList->NumExtMicroCodes() == 0) ||
	      (!m_extMicroCodeList && v.m_extMicroCodeList &&
	       (v.m_extMicroCodeList)->NumExtMicroCodes() == 0)))
	  ? 1 : 0;
}

bool       
Vector::SameExtMicroCodeList(const ExtMicroCodeList &xml) const
{
     return ((m_extMicroCodeList && 
	      m_extMicroCodeList->SameExtMicroCodeList(xml)) ||
	     (!m_extMicroCodeList && xml.NumExtMicroCodes() == 0)) 
	  ? 1 : 0;
}

bool                   
Vector::operator==        (const Vector &v) const
{

     return (SameVector(v)) ? 1 : 0;
}

bool                   
Vector::operator!=        (const Vector &v) const
{
     return (*this == v) ? 0 : 1;
}

bool       
Vector::operator==         (const OpCode          &oc)  const
{
     return (SameOpCode(oc)) ? 1 : 0;
}

bool       
Vector::operator!=         (const OpCode          &oc)  const
{
     return (*this == oc) ? 0 : 1;
}

bool       
Vector::operator==         (OpCodeType             oct) const
{
     return (SameOpCodeType(oct)) ? 1 : 0;
}

bool       
Vector::operator!=         (OpCodeType             oct) const
{
     return (*this == oct) ? 0 : 1;
}

bool       
Vector::operator==         (const NumericArg      &na)  const
{
     return SameNumericArg(na);
}

bool       
Vector::operator!=         (const NumericArg      &na)  const
{
     return (*this == na) ? 0 : 1;
}
	
bool       
Vector::operator==         (NumericArgType         nat) const
{
     return SameNumericArgType(nat);
}

bool       
Vector::operator!=         (NumericArgType         nat) const
{
     return (*this == nat) ? 0 : 1;
}

bool       
Vector::operator==         (const VectorData      &vd)  const
{
     return (SameVectorData(vd)) ? 1 : 0;
}

bool       
Vector::operator!=         (const VectorData      &vd)  const
{
     return (*this == vd) ? 0 : 1;
}

bool       
Vector::operator==         (const ExtMicroCodeList xml) const
{
     return SameExtMicroCodeList(xml);
}

bool       
Vector::operator!=         (const ExtMicroCodeList xml) const
{
     return (*this == xml) ? 0 : 1;
}

const Vector &
Vector::operator=(const Vector &vector)
{
	if (this==&vector) return *this;
     m_state = VS_NORMAL;
     if (m_opCode)
     {
	  delete m_opCode;
	  m_opCode = (OpCode *)0;
     }
     if (m_vectorData)
     {
	  delete m_vectorData;
	  m_vectorData = (VectorData *)0;
     }

     if (m_extMicroCodeList)
     {
	  delete m_extMicroCodeList;
	  m_extMicroCodeList = (ExtMicroCodeList *)0;
     }

     m_state            = vector.m_state;

     const OpCode      *oc = vector.GetOpCode();
     assert(oc);
     m_opCode              = new OpCode(*oc);

     const VectorData  *vd = vector.GetVectorData();
     assert(vd);
     m_vectorData          = new VectorData(*vd);

     if (vector.m_extMicroCodeList)
     {
	  m_extMicroCodeList = new ExtMicroCodeList(*vector.m_extMicroCodeList);
     }

     return *this;
}

#ifdef TEST_Vector

int
main(int argc, char **argv)
{
     char *lines[] = 
     {
	  { ".chmap Data    = {1..8}"                 },
	  { ".chmap Address = {9..16}"                },
	  { ".chmap IO      = {17}"                   },
	  { ".pattern VectorDataTest Data Address IO" },
	  { "begin:"                                  },
	  { "       lcnt 10          Cx5  Dx5     T A1=shift"  },
	  { "end:"                                    },
	  { "endl:  endl begin       CxA  DxA     1"  },
	  { (char *)0 },
     };

     SourceFile    sf;
     unsigned int line;

     for (line = 0; lines[line]; line++)
     {
	  sf.AddSourceLine(lines[line], line+1);
     }

     MsgList        ml;
     ChannelMapList cml;

     ChannelMap data(&sf, &ml);
     cml.AddChannelMap(data);

     sf.NextSourceLine();
     ChannelMap address(&sf, &ml);
     cml.AddChannelMap(address);

     sf.NextSourceLine();
     ChannelMap io(&sf, &ml);
     cml.AddChannelMap(io);

     sf.NextSourceLine();
     PatternLabel pl(&sf, &ml, &cml);

     VectorLabelList vll;
     TimingSetList   tsl;

     PatternHeader   ph;
     ph.SetVectorLabelList(&vll);
     ph.SetTimingSetList(&tsl);
     ph.SetChannelMapList(&cml);
     ph.SetPatternLabel(&pl);

     sf.NextSourceLine();
     Vector *v1 = new Vector(&sf, &ml, &ph, 0);

     if (ml.NumMsgs() != 0)          return 1;
     if (vll.NumVectorLabels() != 1) return 1;

     const OpCode *oc;
     oc = v1->GetOpCode();
     if (!oc) return 1;
     if (*oc != OPCODE_LCNT) return 1;

     sf.NextSourceLine();
     Vector *v2 = new Vector(&sf, &ml, &ph, 1);
     if (ml.NumMsgs() != 0)          return 1;
     if (vll.NumVectorLabels() != 3) return 1;
     oc = v2->GetOpCode();
     if (!oc) return 1;
     if (*oc != OPCODE_ENDL) return 1;

     char *fileName  = "Vector.dat";
     char *asciiFile = "Vector.txt";

     ofstream bout(fileName, ios::out | ios::binary);
     if (!bout)
     {
	  cout << "File '" << fileName << "' could not be opened\n";
	  return 1;
     }

     v1->WriteBinary(&bout);

     bout.close();
     delete v1;

     ifstream bin(fileName, ios::in | ios::binary);
     if (!bin)
     {
	  cout << "File '" << fileName << "' could not be opened\n";
	  return 1;
     }

     v1 = new Vector(&bin, &ml);
     bin.close();

     oc = v1->GetOpCode();
     if (!oc) return 1;
     if (*oc != OPCODE_LCNT) return 1;

     ofstream aout(asciiFile, ios::out | ios::binary);
     if (!aout)
     {
	  cout << "File '" << asciiFile << "' could not be opened\n";
	  return 1;
     }

     v1->WriteASCII(&aout, &vll, 0);
     v2->WriteASCII(&aout, &vll, 1);

     aout.close();

     delete v1;

     v1 = new Vector(*v2);
     if (*v1 != *v2) return 1;

     delete v1;
     delete v2;

     return 0;
}

#endif
