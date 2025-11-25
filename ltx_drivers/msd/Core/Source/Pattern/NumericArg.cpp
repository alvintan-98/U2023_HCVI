#include "NumericArg.h"
#include <assert.h>
#include <ctype.h>
#include <string>
#include <stdio.h>

#ifndef WIN32
#define _snprintf snprintf
#endif

#include <cstring>
#include <cstdlib>


const char RELATIVE_PREFIX[] = "_Rel";

// create;
NumericArg::NumericArg(NumericArgType     type,
		       signed int               value)
{
     Init();

     assert((unsigned char)type <= (unsigned char)NUMERICARG_VECTORLABEL);
     if (type == NUMERICARG_VECTORLABEL) assert(value >= 0);

     m_numericArgType = (unsigned char )type;
     m_value          = value;
}

// copy;
NumericArg::NumericArg(const NumericArg &numericArg)
{
     Init();

     *this = numericArg;
}

#define Abort ml->AddMsg(msg); *line = s; return;

// parse;
// [ \t]* . [\ t]* [(+|-)] [ \t]* [0-9]+;
//        <vector label> | <pattern label>;
//        [0-9]+
NumericArg::NumericArg(char             **line,
		       MsgList           *ml,
		       VectorLabelList   *vll,
		       unsigned int      curOffset,
		       const SourceFile  *sf,
		       const SourceLine  *sl,
		       unsigned char      vlType)
{
     Init();

     assert(line && *line);
     assert(ml);
     assert(vll);

     Parse(&m_numericArgType, &m_value, 
	   line, ml, vll, curOffset, sf, sl, vlType);
}	

void 
NumericArg::Parse     (unsigned char     *numericArgType,
		       signed int              *value,
		       char             **line,
		       MsgList           *ml,
		       VectorLabelList   *vll,
		       unsigned int      curOffset,
		       const SourceFile  *sf,
		       const SourceLine  *sl,
		       unsigned char      vlType)
{
     assert(line && *line);
     assert(ml);
     assert(vll);
     assert(numericArgType);
     assert(value);

     char *s = *line;

     while(*s && isspace(*s)) s++;
     if (*s == '.')
     {
	  // real offset arg;
	  *numericArgType = NUMERICARG_RELOFFSET;

	  s++;

	  // save the location of the ., if the offset is negative and
	  // the next non space is not a numeric, Assume the micro
	  // instruction addess is ".". This fixes the problem of
	  // a vector with a cjmp . followed by the first alias being
	  // a -.
          char* start_of_dot = s;
	  while(*s && isspace(*s)) s++;

	  if (*s == '-' || *s == '+')
	  {
	       int signNeg = 0;
               int jump_to_dot = 0;

	       if (*s == '-')
	       {
		    signNeg++;
		    s++;
	       }
	       else 
	       {
		    signNeg = 0;
		    s++;
	       }
	       while(*s && isspace(*s)) s++;
	       if (!isdigit(*s))
	       {
		    if (signNeg == 0)
		    {
		         NewErrorMsg(msg, "numeric arg - ");
		         AddFileInfo(msg, sf, sl);
		         msg += "expected digit";
		         if (*s)
		         {
			      msg += "not '";
			      msg += *s;
			      msg += "'";
		         }
		    Abort;
                    }
		    else
		    {
  		         // The address is . and the offset is negative, but the
		         // next character is not a numeric. This case will happen
		         // only if the offset is not valid or the label is supposed
		         // to be . and the vector data of the first pin is - followed
		         // by a non numeric alias. Assume this is a jmp . and the alias
   		         // is -. If this is not the case the error will be caught later.
		        *value = 0;
                        jump_to_dot = 1;
			s = start_of_dot++;
		    }
	       }

               if (jump_to_dot == 0)
	       {
	           signed int v = atol(s);
	           while(*s && isdigit(*s)) s++;
	           if (signNeg)
	           {
		        *value = 0 - v;
	           }
	           else
	           {
		        *value = v;
	           }
	       }
	  }
	  else
	  {
	       *value = 0;
	  }
	  if ((*value < 0) && (curOffset < (unsigned int)(-(*value))))
	  {
	       NewErrorMsg(msg, "numeric arg - ");
	       AddFileInfo(msg, sf, sl);
	       msg += "relative offset falls before first pattern vector";
	       Abort;
	  }

     }
     else if (isdigit(*s))
     {
	  *numericArgType  = NUMERICARG_ABSNUMBER;
	  *value = atol(s);
	  while(*s && isdigit(*s)) s++;
     }
     else
     {
	  // VECTORLABEL;
	  unsigned int n = ml->NumMsgs();
	  Label l(&s, ml, sf, sl);
	  if (ml->NumMsgs() != n)
	  {
	       NewErrorMsg(msg, "numeric arg - ");
	       AddFileInfo(msg, sf, sl);
	       msg += "illegal vector label or "
		    "invalid relative offset or numeric arg value";
	       Abort;
	  }

	  const VectorLabel *vl;
	  vl = vll->FindVectorLabel(l.Name());
	  if (!vl)
	  {
	       // undefined local label not yet defined in pattern;
	       // offset is not known relative to this pattern;
	       VectorLabel nvl(l.Name(), vlType);

	       vl    = vll->AddVectorLabel(nvl);
	  }

	  // undefined or defined, local, pattern, scan or global label;
	  // get vector label index;
	  *numericArgType = NUMERICARG_VECTORLABEL;
	  *value          = (signed int)vl->Num(DLINK_NUM_BEFORE); 
	  ((VectorLabel *)vl)->AddVectorReference(curOffset);

	  if (*value < 0)
	  {
	       *value = 0;
	       NewErrorMsg(msg, "numeric arg - ");
	       AddFileInfo(msg, sf, sl);
	       msg += "too many vector labels!";
	       ml->AddMsg(msg);
	  }
     }

     *line = s;
}


// load from binary file;
NumericArg::NumericArg(istream          *in,
		       MsgList          *ml,
		       NumericArgType    type)
{
     Init();

     assert(in);
     assert(ml);
     assert((unsigned char)type <= (unsigned char)NUMERICARG_VECTORLABEL);

	  uint32_t          v    = 0;

	  if (!ml->AddedMsgs())
	  {
	       if (!BinaryFile::Read32BitLong(in, &v))
	       {
		    m_value = 0;
	    
		    NewErrorMsg(msg, "numeric arg - ");
		    AddMsgType(msg);

		    msg += "unable to read numeric argument value - "
			 "setting to zero";
		    ml->AddMsg(msg);
	       }
	       else
	       {
		    m_numericArgType = (unsigned char)type;
		    m_value          = v;
		    if (type == NUMERICARG_VECTORLABEL && m_value < 0)
		    {
			 m_value = 0;
			 NewErrorMsg(msg, "numeric arg - ");
			 AddMsgType(msg);

			 msg += "bad numeric argument value - "
			      "setting to zero";
			 ml->AddMsg(msg);
		    }
	       }
	  }
}


#ifdef TEST_NumericArg
void            
NumericArg::WriteASCII (ostream               *out,
			const VectorLabelList *vll,
			unsigned int          curOffset) const
{
     assert(out);
     assert(vll);

     NumericArg::WriteASCII(&m_numericArgType, &m_value, out, vll, curOffset);
}
#endif

void     
NumericArg::WriteASCII (const unsigned char   *type,
			const signed int            *value,
			ostream               *out,
			const VectorLabelList *vll,
			unsigned int          curOffset)
{
     assert(out);
     assert(vll);
     assert(type);
     assert(value);

     try
     {
	  switch((NumericArgType)*type)
	  {
	  case NUMERICARG_VECTORLABEL:
	  {
	       assert(*value >= 0);

	       const VectorLabel *vl = vll->GetAtVectorLabel(*value);
	       if (!vl)
	       {
		    const char *s = "????";
		    out->write(s, strlen(s));
	       }
	       else
	       {
		    const char *name = vl->Name();
		    const char *t = strchr(name, '/');
		    if (t)
		    {
			 name = t+1;
		    }
		    if (strncmp(name, 
				RELATIVE_PREFIX, 
				strlen(RELATIVE_PREFIX)) == 0)
		    {
			 // really relative offset;
			 signed int vectorOffset;

			 vectorOffset = (signed int)(vl->Offset() - curOffset);

			 char buf[10];
		    
			 memset(buf, 0, sizeof(buf));
			 _snprintf(buf, 10, "%d", vectorOffset);

			 out->write(".", 1);
			 if (vectorOffset > 0)
			 {
			      out->write("+", 1);
			 }
			 // - is part of number via sprintf;

			 if (vectorOffset)
			 {
			      out->write(buf, strlen(buf));
			 }
		    }
		    else
		    {
			 out->write(name, strlen(name));
		    }
	       }
	       break;
	  }
	  case NUMERICARG_RELOFFSET:
	  {
	       unsigned int vectorOffset;

	       vectorOffset = curOffset + *value;
		
	       const VectorLabel *vl = vll->FindVectorLabel(vectorOffset);
	       if (vl)
	       {
		    const char *name = vl->Name();
		    const char *t = strchr(name, '/');
		    if (t)
		    {
			 name = t+1;
		    }
		    if (strncmp(name, 
				RELATIVE_PREFIX, 
				strlen(RELATIVE_PREFIX)) == 0)
		    {
			 // really relative offset;
			 signed int vectorOffset;

			 vectorOffset = (signed int)(vl->Offset() - curOffset);

			 char buf[10];
		    
			 memset(buf, 0, sizeof(buf));
			 _snprintf(buf, 10, "%d", vectorOffset);

			 out->write(".", 1);
			 if (vectorOffset > 0)
			 {
			      out->write("+", 1);
			 }
			 // - is part of number via sprintf;

			 if (vectorOffset)
			 {
			      out->write(buf, strlen(buf));
			 }
		    }
		    else
		    {
			 out->write(name, strlen(name));
		    }
	       }
	       else
	       {
		    char buf[10];
		    
		    memset(buf, 0, sizeof(buf));
		    _snprintf(buf, 10, "%d", *value);

		    out->write(".", 1);
		    if (*value > 0)
		    {
			 out->write("+", 1);
		    }
		    // - is part of number via sprintf;

		    if (*value)
		    {
			 out->write(buf, strlen(buf));
		    }
	       }
	       break;
	  }
	  case NUMERICARG_ABSNUMBER:
	  {
	       char buf[10];

	       memset(buf, 0, sizeof(buf));
	       _snprintf(buf, 10, "%u", *value);

	       out->write(buf, strlen(buf));
	       break;
	  }
      default:
          ; // nothing

	  }
     }
     catch (...)
     {
	  throw;
     }
}


bool            
NumericArg::SameNumericArg(const NumericArg &na)  const
{
     return (SameNumericArgType(na) && 
	     SameNumericArgValue(na))
	  ? 1 : 0;
}

bool            
NumericArg::SameNumericArgType   (const NumericArg &na)     const
{
     return (m_numericArgType == na.m_numericArgType) ? 1 : 0;
}

bool            
NumericArg::SameNumericArgType   (NumericArgType    naType) const
{
     return (m_numericArgType == (unsigned char)naType) ? 1 : 0;
}
			                                      
bool            
NumericArg::SameNumericArgValue  (const NumericArg &na)     const
{
     return (m_value == na.m_value) ? 1 : 0;
}

bool            
NumericArg::SameNumericArgValue  (signed int              value)  const
{
     return (m_value == value) ? 1 : 0;
}

bool            
NumericArg::operator== (const NumericArg &na)     const
{
     return SameNumericArg(na);
}

bool            
NumericArg::operator== (NumericArgType    naType) const
{
     return SameNumericArgType(naType);
}
			                                        
bool            
NumericArg::operator== (signed int              value)  const
{
     return SameNumericArgValue(value);
}

bool            
NumericArg::operator!= (const NumericArg &na)     const
{
     return (*this == na) ? 0 : 1;
}

bool            
NumericArg::operator!= (NumericArgType    naType) const
{
     return (*this == naType) ? 0 : 1;
}

bool            
NumericArg::operator!= (signed int              value)  const
{
     return (*this == value) ? 0 : 1;
}

unsigned char   *
NumericArg::GetNumericArgTypeData (void)
{
     return &m_numericArgType;
}

signed int             *
NumericArg::GetNumericArgValueData(void)
{
     return &m_value;
}

const NumericArg &
NumericArg::operator=(const NumericArg &numericArg)
{
     m_numericArgType  = numericArg.m_numericArgType;
     m_value           = numericArg.m_value;
     return *this;
}

#ifdef TEST_NumericArg

int
main(int argc, char **argv)
{
     char *line1 = ".+5";
     char *line2 = "56";
     char *line3 = "foo";
     char *line4 = "bar";
     char *line5 = ".";
     char *line6 = ".-5";

     char *fileName  = "NumericArg.dat";
     char *asciiFile = "NumericArg.txt";

     ofstream aout(asciiFile, ios::out | ios::binary);

     if (!aout)
     {
	  cout << "File '" << asciiFile << "' could not be opened\n"; 
	  return 1;
     }

     char *s = line3;

     MsgList ml;

     VectorLabel vl("foo", VL_DEFINED, 200);

     VectorLabelList vll;

     vll.AddVectorLabel(vl);

     NumericArg *na;

     s = line1;
     na = new NumericArg(&s, &ml, &vll, 100);

     if ( ml.NumMsgs()  != 0)                    return 1;
     if ( na->Type()    != NUMERICARG_VECTORLABEL) return 1;
     na->WriteASCII(&aout, &vll, 100);
     aout.write("\r\n", 2);

     delete na;

     s = line2;
     na = new NumericArg(&s, &ml, &vll, 100);

     if ( ml.NumMsgs()  != 0)                    return 1;
     if ( na->Type()    != NUMERICARG_ABSNUMBER) return 1;
     if ( na->Value()   != 56)                   return 1;
     na->WriteASCII(&aout, &vll, 100);
     aout.write("\r\n", 2);

     delete na;

     s = line3;
     na = new NumericArg(&s, &ml, &vll, 100);

     if ( ml.NumMsgs()  != 0)                    return 1;
     if ( na->Type()    != NUMERICARG_VECTORLABEL) return 1;
     na->WriteASCII(&aout, &vll, 100);
     aout.write("\r\n", 2);

     delete na;

     s = line4;
     na = new NumericArg(&s, &ml, &vll, 100);

     if ( ml.NumMsgs()  != 0)                    return 1;
     if ( na->Type()    != NUMERICARG_VECTORLABEL) return 1;
     if (vll.NumVectorLabels() != 3)             return 1;

     const VectorLabel *vlp = vll.GetAtVectorLabel((unsigned int)na->Value());
     if (!vlp)                                   return 1;
     if ( vlp->Offset()  != 0)                   return 1;
     if (!vlp->IsLocal())                        return 1;
     if ( vlp->IsGlobal())                       return 1;
     if ( vlp->IsPattern())                      return 1;
     if ( vlp->IsDefined())                      return 1;
     if (strcmp(vlp->Name(), "bar") != 0)        return 1;
     na->WriteASCII(&aout, &vll, 100);
     aout.write("\r\n", 2);

     delete na;

     s = line5;
     na = new NumericArg(&s, &ml, &vll, 100);

     if ( ml.NumMsgs()  != 0)                    return 1;
     if ( na->Type()    != NUMERICARG_VECTORLABEL) return 1;
     if (vll.NumVectorLabels() != 4)             return 1;
     na->WriteASCII(&aout, &vll, 100);
     aout.write("\r\n", 2);

     delete na;

     s = line6;
     na = new NumericArg(&s, &ml, &vll, 100);

     if ( ml.NumMsgs()  != 0)                    return 1;
     if ( na->Type()    != NUMERICARG_VECTORLABEL) return 1;
     if (vll.NumVectorLabels() != 5)             return 1;
     na->WriteASCII(&aout, &vll, 100);
     aout.write("\r\n", 2);

     aout.close();

     ofstream bout(fileName, ios::out | ios::binary);
     if (!bout)
     {
	  cout << "File '" << fileName << "' could not be opened\n";
	  return 1;
     }

     NumericArgType naType = na->Type();
     na->WriteBinary(&bout);
     delete na;

     bout.close();

     ifstream bin(fileName, ios::in | ios::binary);
     if (!bin)
     {
	  cout << "File '" << fileName << "' could not be opened\n"; 
	  return 1;
     }

     na = new NumericArg(&bin, &ml, naType);
     bin.close();

     if ( na->Type()    != NUMERICARG_VECTORLABEL) return 1;

     delete na;

     return 0;
}

#endif

