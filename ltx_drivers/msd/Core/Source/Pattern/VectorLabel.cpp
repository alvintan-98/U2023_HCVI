#include "VectorLabel.h"
#include <assert.h>

#include <string>

#include <cstring>

VectorLabel::VectorLabel()
{
     Init();
}

VectorLabel::VectorLabel(const char        *name,
                         unsigned char      vlType,
                         unsigned int      offset) 
     : Label(name)
{ 
     Init();
     m_type = vlType;
     if (vlType & VL_DEFINED)
     {
	  Offset(offset);
     }
}

VectorLabel::VectorLabel(const VectorLabel &vl) 
     : Label(vl)
{ 
     Init();
     *this = vl;
}

VectorLabel::VectorLabel(char            **line, 
                         MsgList          *ml, 
                         const SourceFile *sf,
                         const SourceLine *sl)
{
     Init();

     assert(line && *line);
     assert(ml);

     Parse(line, ml, 0, sf, sl, (bool *)0);
}


VectorLabel::VectorLabel(char            **line, 
			 MsgList          *ml, 
			 int               external,
			 const SourceFile *sf,
			 const SourceLine *sl,
			 bool             *cont)
{
     Init();

     assert(line && *line);
     assert(ml);

     Parse(line, ml, external, sf, sl, cont);
}

#define Abort ml->AddMsg(msg); *line = s; return;

// Parse <label>: ;
// or Parse [ \t]* .extern <label> ; (external = 1)
void
VectorLabel::Parse(char            **line, 
                   MsgList          *ml, 
                   int               external,
                   const SourceFile *sf,
                   const SourceLine *sl,
		   bool             *cont)
{
     assert(line && *line);
     assert(ml);

     char *s;

     if (external)
     {
	  if (cont != (bool *)0)
	  {
	       *cont = 0;
	  }

	  s = *line;

	  string directive;

	  while(*s &&  isspace(*s)) s++;  
	  while(*s && !isspace(*s)) directive += *s++;

	  if (_stricmp(directive.c_str(), ".extern") == 0)
	  {
	       unsigned int n = ml->NumMsgs();

	       Label l(&s, ml, sf, sl);

	       if (ml->NumMsgs() != n)
	       {
		    NewErrorMsg(msg, ".extern directive - ");
		    AddFileInfo(msg, sf, sl);
		    msg += "invalid vector label name";
		    Abort;
	       }

	       // assign vector label name;
	       Label::Name(l);

	       while(*s && isspace(*s)) s++;

	       if (*s == ',' && cont != (bool *)0)
	       {
		    // leave line pointer at ',';
		    *cont = 1;
		    *line = s;
	       }
	       else if (*s != '\0')
	       {
		    NewWarningMsg(msg, ".extern directive - ");
		    AddFileInfo(msg, sf, sl);
		    msg += "unexpected extra characters '";
		    msg += s;
		    msg += "'";
		    ml->AddMsg(msg);
	       }
	  }
	  else if (_stricmp(directive.c_str(), ".wave") == 0)
	  {
	       unsigned int n = ml->NumMsgs();

	       Label l(&s, ml, sf, sl);

	       if (ml->NumMsgs() != n)
	       {
		    NewErrorMsg(msg, ".wave directive - ");
		    AddFileInfo(msg, sf, sl);
		    msg += "invalid wave label name";
		    Abort;
	       }

	       // assign vector label name and type;
	       Label::Name(l);
	       m_type = VL_WAVE;

	       while(*s && isspace(*s)) s++;

	       if (*s == ',' && cont != (bool *)0)
	       {
		    // leave line pointer at ',';
		    *cont = 1;
		    *line = s;
	       }
	       else if (*s != '\0')
	       {
		    NewWarningMsg(msg, ".wave directive - ");
		    AddFileInfo(msg, sf, sl);
		    msg += "unexpected extra characters '";
		    msg += s;
		    msg += "'";
		    ml->AddMsg(msg);
	       }
	  }
	  else
	  {
	       NewErrorMsg(msg, ".extern directive - ");
	       AddFileInfo(msg, sf, sl);
	       if (!directive.empty())
	       {
		    msg += "expected '.extern' or '.wave' not '";
		    msg += directive.c_str();
		    msg += "'";
	       }
	       else
	       {
		    msg += "missing '.extern' or '.wave' directive";
	       }
	       Abort;
	  }


	  *line = s;
     }
     else
     {
	  s = *line;
	  Label l(&s, ml, sf, sl);
	  Label::Name(l);
	  if (*s != ':')
	  {
	       NewErrorMsg(msg, "vector label - ");
	       AddFileInfo(msg, sf, sl);
	       msg += "expected ':'";
	       if (*s)
	       {
		    msg += " not '";
		    msg += *s;
		    msg += "'";
	       }
	       Abort;
	  }
	  s++;
	  *line = s;
     }
}

VectorLabel::VectorLabel(istream           *in,
                         MsgList           *ml) 
     : Label(in, ml)
{
     Init();

     assert(in);
     assert(ml);

     if (!ml->AddedMsgs())
     {
	       in->read((char *)&m_type, 1);
	       if (in->gcount() != 1)
	       {
		    m_type = VL_LOCAL;

		    NewErrorMsg(msg, "vector label - ");
		    AddMsgType(msg);

		    msg += "unable to read vector label type "
			 "- setting to local label";
		    ml->AddMsg(msg);
	       }

	       if (ml->AddedMsgs())
	       {
		    return;
	       }

	       if (!BinaryFile::Read32BitLong(in, &m_offset))
	       {
		    m_offset = 0;

		    NewErrorMsg(msg, "vector label - ");
		    AddMsgType(msg);

		    msg += "unable to read vector offset value "
			 "- setting to zero";
		    ml->AddMsg(msg);
	       }

	       VectorReferenceList nvrl(in, ml);

	       if (ml->AddedMsgs())
	       {
		    return;
	       }

	       m_vrl = nvrl;
	  }
}


#ifdef TEST_VectorLabel
// writes '<name> ';
void          
VectorLabel::WriteASCIIRef   (ostream *out) const
{
     assert(out);

	  Label::WriteASCII(out);
	  out->write(" ", 1);
}
#endif

unsigned char 
VectorLabel::Type     (void) const 
{ 
     return m_type; 
}

bool          
VectorLabel::IsDefined(void) const 
{ 
     return (m_type & VL_DEFINED) ? 1 : 0; 
}

bool          
VectorLabel::IsLocal  (void) const 
{ 
     return (m_type & VL_LOCAL)   ? 1 : 0; 
}

bool          
VectorLabel::IsGlobal (void) const 
{ 
     return (!m_type || IsLocal())         ? 0 : 1; 
}

bool          
VectorLabel::IsPattern(void) const 
{ 
     return (m_type & VL_PATTERN) ? 1 : 0; 
}

bool          
VectorLabel::IsWave         (void)                  const
{
     return (m_type & VL_WAVE) ? 1 : 0;
}

bool          
VectorLabel::IsScan         (void)                  const
{
     return (m_type & VL_SCAN) ? 1 : 0;
}

unsigned int
VectorLabel::IsVectorLabel(const char *s)
{
     if (s)
     {
	  unsigned int n = Label::IsLabel(s);
	  if (n && s[n] == ':') return n;
     }
     return 0;
}
bool          
VectorLabel::SameVectorLabel(const VectorLabel &vl) const
{
     return (SameOffset(vl) && 
	     SameType(vl)   &&
	     SameLabel(vl)) ? 1 : 0;
}

bool          
VectorLabel::SameLabel      (const VectorLabel &vl) const
{
     return Label::SameLabel(vl);
}

bool          
VectorLabel::SameType  (const VectorLabel &vl) const
{
     return (m_type == vl.m_type) ? 1 : 0;
}

bool          
VectorLabel::SameType  (unsigned char type)    const
{
     return (m_type == type) ? 1 : 0;
}

bool          
VectorLabel::SameOffset(const VectorLabel &vl) const
{
     return (m_offset == vl.m_offset) ? 1 : 0;
}

bool          
VectorLabel::SameOffset(unsigned int offset)  const
{
     return (m_offset == offset) ? 1 : 0;
}

bool          
VectorLabel::operator==(const VectorLabel &vl) const
{
     return (SameVectorLabel(vl)) ? 1 : 0;
}

bool          
VectorLabel::operator==(unsigned char type)    const
{
     return (SameType(type)) ? 1 : 0;
}

bool          
VectorLabel::operator==(unsigned int offset)  const
{
     return (SameOffset(offset)) ? 1 : 0;
}

bool          
VectorLabel::operator!=(const VectorLabel &vl) const
{
     return (*this == vl) ? 0 : 1;
}

bool          
VectorLabel::operator!=(unsigned char type)    const
{
     return (*this == type) ? 0 : 1;
}

bool          
VectorLabel::operator!=(unsigned int offset)  const
{
     return (*this == offset) ? 0 : 1;
}

bool          
VectorLabel::operator==     (const Label       &l)  const
{
     return Label::SameLabel(l);
}

bool          
VectorLabel::operator==     (const char        *s)  const
{
     return Label::SameLabel(s);
}

bool          
VectorLabel::operator!=     (const Label       &l)  const
{
     return (*this == l) ? 0 : 1;
}

bool          
VectorLabel::operator!=     (const char        *s)  const
{
     return (*this == s) ? 0 : 1;
}

unsigned int 
VectorLabel::Offset   (void) const 
{ 
     if (m_type & VL_DEFINED)
	  return m_offset; 
     return 0;
}

void          
VectorLabel::Offset   (unsigned int offset) 
{ 
     m_offset = offset;
     m_type |= VL_DEFINED; 
}

void          
VectorLabel::IncrOffset(unsigned int offset)
{ 
     Offset(m_offset + offset); 
}


unsigned int
VectorLabel::PhysicalAddress      (void)                       const
{
     return m_physAddr;
}


unsigned int 
VectorLabel::operator=(unsigned int offset) 
{ 
     Offset(offset); 
     return Offset(); 
}

unsigned int 
VectorLabel::operator+=(unsigned int offset) 
{ 
     IncrOffset(offset); 
     return Offset(); 
} 

const VectorLabel &
VectorLabel::operator=(const VectorLabel &vl)
{ 
     Name(vl);
     m_offset   = vl.m_offset;
     m_type     = vl.m_type;
     m_physAddr = vl.m_physAddr;
     m_vrl      = vl.m_vrl;
     return *this;
}

void          
VectorLabel::ConvertToLocalName   (const char            *preFix)
{
     const char *n = Name();
     if (IsLocal() && n && *n && strchr(n, '/') == 0)
     {
	  string newName;
	  newName  = preFix;
	  newName += "/";
	  newName += n;

	  Name(newName.c_str());
     }
}

bool   
VectorLabel::IsDirective       (const char *line)
{
     const char *s    = line;

     if (!s || !*s) return 0;

     string directive;

     while(*s &&  isspace(*s)) s++;  
     while(*s && !isspace(*s)) directive += *s++;

     return (_stricmp(directive.c_str(), ".extern") == 0 ||
	     _stricmp(directive.c_str(), ".wave")   == 0) ? 1 : 0;
}
#ifdef TEST_VectorLabel
unsigned int          
VectorLabel::NumVectorReferences(void)                  const
{
     return m_vrl.NumVectorReferences();
}
#endif

const VectorReference *
VectorLabel::FirstVectorReference(void)                 const
{
     return m_vrl.FirstVectorReference();
}

const VectorReference *
VectorLabel::AddVectorReference  (unsigned int offset)
{
     return m_vrl.AddVectorReference  (offset);
}

// comparison;
bool 
VectorLabel::SameVectorReferenceList(const VectorReferenceList &vrl) const
{
     return m_vrl.SameVectorReferenceList(vrl);
}

bool 
VectorLabel::operator==(const VectorReferenceList &vrl) const
{
     return (m_vrl == vrl) ? 1 : 0;
}
bool 
VectorLabel::operator!=(const VectorReferenceList &vrl) const
{
     return (m_vrl == vrl) ? 0 : 1;
}

#ifdef TEST_VectorLabel

int
main(int argc, char **argv)
{
     VectorLabel *vl = new VectorLabel("ed", VL_DEFINED | VL_LOCAL, 10);

     vl->AddVectorReference(10);

     if ( vl->Offset() != 10)            return 1;
     if (!vl->IsLocal())                 return 1;
     if ( vl->IsPattern())               return 1;
     if ( vl->IsGlobal())                return 1;
     if (_stricmp(vl->Name(), "ed") != 0)  return 1;
     if (vl->NumVectorReferences() != 1) return 1;

     char *fileName  = "VectorLabel.dat";
     char *asciiFile = "VectorLabel.txt";

     ofstream bout(fileName, ios::out | ios::binary);
     if (!bout)
     {
	  cout << "File '" << fileName << "' could not be opened\n";
	  return 1;
     }

     vl->WriteBinary(&bout);
     bout.close();
     delete vl;

     ifstream bin(fileName, ios::in | ios::binary);
     if (!bin)
     {
	  cout << "File '" << fileName << "' could not be opened\n";
	  return 1;
     }

     MsgList     ml;
     vl = new VectorLabel(&bin, &ml);
     bin.close();

     if ( vl->Offset() != 10)            return 1;
     if (!vl->IsLocal())                 return 1;
     if ( vl->IsPattern())               return 1;
     if ( vl->IsGlobal())                return 1;
     if (_stricmp(vl->Name(), "ed") != 0)  return 1;
     if (vl->NumVectorReferences() != 1) return 1;

     ofstream aout(asciiFile, ios::out | ios::binary);
     if (!aout)
     {
	  cout << "File '" << asciiFile << "' could not be opened\n";
	  return 1;
     }

     vl->WriteASCIIExternRef(&aout, 1);
     vl->WriteASCIILabel(&aout, 1);
     vl->WriteASCIIRef(&aout);

     VectorLabel *vln = new VectorLabel(*vl);
     delete vl;

     char       *line3 = ".extern label1";

     SourceFile sf;
     sf.AddSourceLine(line3, 1);

     VectorLabel v2(&sf, &ml);

     v2.WriteASCIIExternRef(&aout);
     if (v2 != "LABEL1") return 1;

     aout.close();

     if ( vln->Offset() != 10) return 1;
     if (!vln->IsLocal())      return 1;
     if ( vln->IsPattern())    return 1;
     if ( vln->IsGlobal())     return 1;
     if (*vln != "ED")         return 1;
     if (vln->NumVectorReferences() != 1) return 1;

     delete vln;

     return 0;
}

#endif

