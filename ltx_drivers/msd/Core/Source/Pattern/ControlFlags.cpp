#include "ControlFlags.h"

#include <assert.h>

typedef struct _control
{
     const char    *name;
     unsigned int   min;
     unsigned int  bit;
     unsigned int  ddType;
} Control;

static Control control[] = 
{
     { "MASK",          3,   CF_MASK      ,  STEPTECH_DD1 },                  
     { "BREAK",         1,   CF_BREAK     ,  STEPTECH_DD1 | MTEST_DUTIO_DD1 },
     { "MATCH",         3,   CF_MATCH     ,  STEPTECH_DD1 | MTEST_DUTIO_DD1 },
     { "TMUARM",        1,   CF_TMUARM    ,  STEPTECH_DD1 },                  
     { "A0SYNC",        2,   CF_A0SYNC    ,  STEPTECH_DD1 },                  
     { "A1SYNC",        2,   CF_A1SYNC    ,  STEPTECH_DD1 },                  
     { "S1FLAG",        2,   CF_S1FLAG    ,  STEPTECH_DD1 | MTEST_DUTIO_DD1 },
     { "S2FLAG",        2,   CF_S2FLAG    ,  STEPTECH_DD1 | MTEST_DUTIO_DD1 },
     { "A1TRIG",	1,   CF_DIGSYNC   ,  STEPTECH_DD1 },                  
     { "A0TRIG",        3,   CF_WGSYNC    ,  STEPTECH_DD1 },                  
     { "SCOPESYNC",     2,   CF_SCOPESYNC ,  STEPTECH_DD1 },                  
     { "SEQSYNCT0",     4,   CF_SEQSYNCT0 ,  STEPTECH_DD1 }, // SVM only;     
     { "SEQMASTER",     4,   CF_SEQMASTER ,  STEPTECH_DD1 }, // SVM only;     
     { "T0TRIG",        2,   CF_SBSYNC    ,  STEPTECH_DD1 }, // SVM only;     
     { "WGENTRIG",      3,   CF_TDIO_WGTRIG,                MTEST_DUTIO_DD1 },
     { "WDIGTRIG",      2,   CF_TDIO_WDTRIG,                MTEST_DUTIO_DD1 },
     { "ADCSYNC",       2,   CF_TDIO_ADSYNC,                MTEST_DUTIO_DD1 },
     { "ANAACQTRIG",    2,   CF_TDIO_AATRIG,                MTEST_DUTIO_DD1 },
     { "PRMPRGTRIG",    2,   CF_TDIO_PPTRIG,                MTEST_DUTIO_DD1 },
     { "PMUINTTRIG",    2,   CF_TDIO_PITRIG,                MTEST_DUTIO_DD1 },
     { "TDIOGPTRIG",    2,   CF_TDIO_GPTRIG,                MTEST_DUTIO_DD1 },
     { "PDMACQTRIG",    2,   CF_TDIO_PATRIG,                MTEST_DUTIO_DD1 },
     { (const char *)0, 0,   0            ,  STEPTECH_DD1 | MTEST_DUTIO_DD1 },
};									     


// create default
ControlFlags::ControlFlags(unsigned int flags)
{
     Init();

     m_controlFlags = flags;
}

// copy;
ControlFlags::ControlFlags(const ControlFlags &cf)
{
     Init();

     *this = cf;
}

// Load from binary file;
ControlFlags::ControlFlags(istream *in,
			   MsgList *ml)
{
     Init();

     assert(in);
     assert(ml);

	  if (!BinaryFile::Read32BitLong(in, &m_controlFlags))
	  {
	       NewErrorMsg(msg, "extended microcode - ");
	       AddMsgType(msg);

	       msg += "unable to read extended micro code control bits";
	       ml->AddMsg(msg);
	       return;
	  }

	  int i = 0;
	  while(control[i].name)
	  {
	       if (m_controlFlags & control[i].bit)
	       {
		    if (!DDType::Allowed(control[i].ddType))
		    {
			 NewWarningMsg(msg, "extended microcode - ");
			 AddMsgType(msg);
			 msg += "control flag '";
			 msg += control[i].name;
			 msg += "' is not supported by the target dynamic digital subsystem - ignoring directive";
			 ml->AddMsg(msg);

			 m_controlFlags &= ~control[i].bit;
		    }
	       }
	       i++;
	  }
}

ControlFlags::ControlFlags(char                 **line,
			   MsgList               *ml,
			   const PatternHeader   *ph,
			   const SourceFile      *sf,
			   const SourceLine      *sl)
{
     Init();

     assert(line && *line);
     assert(ml);

     AddControlFlags(line, ml, ph, sf, sl);
}

ControlFlags::~ControlFlags()
{
     m_controlFlags = 0;
}

// is C={ ... 

bool 
ControlFlags::IsStatement(const char *line)
{
     assert(line);

     while(line && *line && isspace(*line)) line++;

     return ((*line == 'C' || *line == 'c') &&
	     (isspace(*(line+1)) || *(line+1) == '=')) ? 1 : 0;
}

unsigned int 
ControlFlags::GetControlFlags(void) const
{
     return m_controlFlags;
}
#ifdef TEST_ControlFlags
bool          
ControlFlags::HasControlFlags(unsigned int flag) const
{
     return (flag & m_controlFlags) ? 1 : 0;
}
#endif

//parse
unsigned int
ControlFlags::AddControlFlags(char                 **line,
			      MsgList               *ml,
			      const PatternHeader   *,
			      const SourceFile      *sf,
			      const SourceLine      *sl)
{
     assert(line && *line);
     assert(ml);

     char *s = *line;

     while(*s && isspace(*s)) s++;

     if ((*s == 'C' || *s == 'c') &&
	 (isspace(*(s+1)) || *(s+1) == '='))
     {
	  s++;

	  while(*s && isspace(*s)) s++;
	  if (*s == '=')
	  {
	       s++;
	  }
	  else
	  {
	       NewWarningMsg(msg, "extended microcode - ");
	       AddFileInfo(msg, sf, sl);
	    
	       msg += "control flags expected '='";
	       if (*s)
	       {
		    msg += "not '";
		    msg += *s;
		    msg += "'";
	       }

	       ml->AddMsg(msg);
	  }

	  while(*s && isspace(*s)) s++;
	  if (*s == '{')
	  {
	       s++;
	  }
	  else
	  {
	       NewWarningMsg(msg, "extended microcode - ");
	       AddFileInfo(msg, sf, sl);
	    
	       msg += "control flags expected '{'";
	       if (*s)
	       {
		    msg += "not '";
		    msg += *s;
		    msg += "'";
	       }

	       ml->AddMsg(msg);
	  }

	  unsigned int bits = 0;

	  while(*s && *s != '}')
	  {
	       while(*s && isspace(*s)) s++;
	       if (*s == ',') 
	       {
		    s++;
		    while(*s && isspace(*s)) s++;
	       }

	       if (*s == '\0' || *s == '}')
		    break;

	       unsigned int i;
	       for(i=0; control[i].name; i++)
	       {
		    char  *h = s;
		    const char  *t = control[i].name;
		    unsigned int n = 0;
		    while(*h && *t && toupper(*h) == toupper(*t)) h++, t++, n++;
		    if ((isspace(*h) || *h == ',' || *h == '}' || *h == '\0') &&
			(n >= control[i].min))
		    {
			 s = h;
			 break;
		    }
	       }
	       if (control[i].name)
	       {
		    if (!DDType::Allowed(control[i].ddType))
		    {
			 NewWarningMsg(msg, "control flag - ");
			 AddFileInfo(msg, sf, sl);
			 msg += "'";
			 msg += control[i].name;
			 msg += "' is not supported by the target dynamic digital subsystem - ignoring directive";
			 ml->AddMsg(msg);
		    }
		    else
		    {
			 bits |= control[i].bit;
		    }
	       }
	       else
	       {
		    NewErrorMsg(msg, "extended microcode - ");
		    AddFileInfo(msg, sf, sl);

		    if (*s)
		    {
			 msg += "unknown control flag '";
			 while(*s && !isspace(*s) && *s != ',' && *s != '}') 
			 {
			      msg += *s;
			      s++;
			 }
			 msg += "'";
		    }
		    else
		    {
			 msg += "missing control flag";
		    }
		    ml->AddMsg(msg);
		    while(*s) s++;
	       }
	  }
	  if (!bits)
	  {
	       NewWarningMsg(msg, "extended microcode - ");
	       AddFileInfo(msg, sf, sl);

	       msg += "no control bits set - ignoring directive";
	       ml->AddMsg(msg);
	  }
	  else
	  {
	       m_controlFlags |= bits;
	  }
	  if (*s == '}')
	  {
	       s++;
	  }
     }
     else
     {
	  NewErrorMsg(msg, "extended microcode - ");
	  AddFileInfo(msg, sf, sl);

	  msg += "expecting control flag statement 'C = { <control flag list> }' not '";
	  msg += *s;
	  msg += "'";

	  ml->AddMsg(msg);
     }

     *line = s;
     return m_controlFlags;
}
 
bool          
ControlFlags::operator==      (const ControlFlags &cf) const
{
     return (cf.m_controlFlags == m_controlFlags) ? 1 : 0;
}

bool          
ControlFlags::operator!=      (const ControlFlags &cf) const
{
     return (cf.m_controlFlags != m_controlFlags) ? 1 : 0;
}

ControlFlags &
ControlFlags::operator=       (const ControlFlags &cf)
{
     m_controlFlags = cf.m_controlFlags;
     return *this;
}

#ifdef TEST_ControlFlags

int
main(int argc, char **argv)
{
     ControlFlags  cf;
     PatternHeader ph;
     MsgList       ml;

     char *line1 = "C = {S1}";
     char *line2 = "C = {S1, S2}";

     if (!cf.IsStatement(line1)) return 1;

     cf.AddControlFlags(&line1, &ml, &ph);
     if (!cf.HasControlFlags(CF_S1FLAG)) return 1;
     if ( cf.HasControlFlags(CF_S2FLAG)) return 1;

     cf.AddControlFlags(&line2, &ml, &ph);
     if (!cf.HasControlFlags(CF_S1FLAG)) return 1;
     if (!cf.HasControlFlags(CF_S2FLAG)) return 1;

     return 0;
}

#endif

/** EMACS **
 * Local variables:
 * mode: c++
 * c-set-style: k&r
 * End:
 */

