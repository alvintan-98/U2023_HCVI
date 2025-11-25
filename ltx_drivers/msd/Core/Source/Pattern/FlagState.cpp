#include "FlagState.h"

#include <assert.h>

typedef struct _flag
{
     const char    *name;
     unsigned int   min;
     unsigned int  bit;
     unsigned int  ddType;
} Flag;

#define OP "FLAG"

static Flag flag[] = 
{
     { "CONT",          2,   FLAG_S1      ,  LTXFX_DD1 },
     { "!S1",           3,   FLAG_NOTS1   ,  LTXFX_DD1 },
     { "GF",            2,   FLAG_GF      ,  LTXFX_DD1 },
     { "!GF",           3,   FLAG_NOTGF   ,  LTXFX_DD1 },
     { "F1",            2,   FLAG_F1      ,  LTXFX_DD1 },
     { "!F1",           3,   FLAG_NOTF1   ,  LTXFX_DD1 },
     { "F2",            2,   FLAG_F2      ,  LTXFX_DD1 },
     { "!F2",           3,   FLAG_NOTF2   ,  LTXFX_DD1 },
     { "F3",            2,   FLAG_F3      ,  LTXFX_DD1 },
     { "!F3",           3,   FLAG_NOTF3   ,  LTXFX_DD1 },
     { (const char *)0, 0,   0            ,  LTXFX_DD1 },
};									     

// create default
FlagState::FlagState()
{
     Init();
}

// create default
FlagState::FlagState(unsigned int state)
{
     Init();

     m_flagState = state;
}

// copy;
FlagState::FlagState(const FlagState &ms)
{
     Init();

     *this = ms;
}

// Load from binary file;
FlagState::FlagState(istream *in,
		     MsgList *ml)
{
     Init();

     assert(in);
     assert(ml);

     try
     {
	  if (!BinaryFile::Read32BitLong(in, &m_flagState))
	  {
	       NewErrorMsg(msg, "extended microcode - ");
	       AddMsgType(msg);

	       msg += "unable to read extended micro code flag bits";
	       ml->AddMsg(msg);
	       return;
	  }
	  
	  int i = 0;
	  while(flag[i].name)
	  {
	       if (m_flagState & flag[i].bit)
	       {
		    if (!DDType::Allowed(flag[i].ddType))
		    {
			 NewWarningMsg(msg, "extended microcode - ");
			 AddMsgType(msg);
			 msg += "flag flag '";
			 msg += flag[i].name;
			 msg += "' is not supported by the target dynamic digital subsystem - ignoring directive";
			 ml->AddMsg(msg);

			 m_flagState &= ~flag[i].bit;
		    }
	       }
	       i++;
	  }
     }
     catch(...)
     {
	  throw;
    }

}

FlagState::FlagState(char                 **line,
		     MsgList               *ml,
		     const PatternHeader   *,
		     const SourceFile      *sf,
		     const SourceLine      *sl)
{
     Init();

     assert(line && *line);
     assert(ml);

     AddFlagState(line, ml, sf, sl);
}

FlagState::~FlagState()
{
     m_flagState = 0;
}

// is FLAG={ ... 

bool 
FlagState::IsStatement(const char *line)
{
     assert(line);

     while(line && *line && isspace(*line)) line++;
     return ((_strnicmp(line, OP, strlen(OP)) == 0) ||
	     ((*line == 'F' || *line == 'f') && (isspace(*(line+1)) || *(line+1) == '=')))
	  ? 1 : 0;
}


//parse
unsigned int
FlagState::AddFlagState(char                 **line,
			MsgList               *ml,
			const SourceFile      *sf,
			const SourceLine      *sl)
{
     assert(line && *line);
     assert(ml);

     char *s = *line;

     while(*s && isspace(*s)) s++;

     bool okay = false;
     if (_strnicmp(s, OP, strlen(OP)) == 0)
     {
	  s += strlen(OP);
	  okay = true;
     }
     else if ((*s == 'F' || *s == 'f') && 
	      (isspace(*(s+1)) || *(s+1) == '='))
     {
	  s++;
	  okay = true;
     }
     if (okay)
     {
	  while(*s && isspace(*s)) s++;
	  if (*s == '=')
	  {
	       s++;
	  }
	  else
	  {
	       NewWarningMsg(msg, "extended microcode - ");
	       AddFileInfo(msg, sf, sl);
	    
	       msg += "flag state expected '='";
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
	    
	       msg += "flag state expected '{'";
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
	       for(i=0; flag[i].name; i++)
	       {
		    char  *h = s;
		    const char  *t = flag[i].name;
		    unsigned int n = 0;
		    while(*h && *t && toupper(*h) == toupper(*t)) h++, t++, n++;
		    if ((isspace(*h) || *h == ',' || *h == '}' || *h == '\0') &&
			(n >= flag[i].min))
		    {
			 s = h;
			 break;
		    }
	       }
	       if (flag[i].name)
	       {
		    if (!DDType::Allowed(flag[i].ddType))
		    {
			 NewWarningMsg(msg, "flag flag - ");
			 AddFileInfo(msg, sf, sl);
			 msg += "'";
			 msg += flag[i].name;
			 msg += "' is not supported by the target dynamic digital subsystem - ignoring directive";
			 ml->AddMsg(msg);
		    }
		    else
		    {
			 bits |= flag[i].bit;
		    }
	       }
	       else
	       {
		    NewErrorMsg(msg, "extended microcode - ");
		    AddFileInfo(msg, sf, sl);

		    if (*s)
		    {
			 msg += "unknown flag flag '";
			 while(*s && !isspace(*s) && *s != ',' && *s != '}') 
			 {
			      msg += *s;
			      s++;
			 }
			 msg += "'";
		    }
		    else
		    {
			 msg += "missing flag flag";
		    }
		    ml->AddMsg(msg);
		    while(*s) s++;
	       }
	  }
	  if (!bits)
	  {
	       NewWarningMsg(msg, "extended microcode - ");
	       AddFileInfo(msg, sf, sl);

	       msg += "no flag bits set - ignoring directive";
	       ml->AddMsg(msg);
	  }
	  else
	  {
	       m_flagState |= bits;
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

	  msg += "expecting flag flag statement 'FLAG = { <flag flag list> }' not '";
	  msg += *s;
	  msg += "'";

	  ml->AddMsg(msg);
     }

     *line = s;
     return m_flagState;
}
 
bool          
FlagState::operator==      (const FlagState &ms) const
{
     return (ms.m_flagState == m_flagState) ? 1 : 0;
}

bool          
FlagState::operator!=      (const FlagState &ms) const
{
     return (ms.m_flagState != m_flagState) ? 1 : 0;
}

FlagState &
FlagState::operator=       (const FlagState &ms)
{
     m_flagState = ms.m_flagState;
     return *this;
}

#ifdef TEST_FlagState

int
main(int argc, char **argv)
{
     DDType::SetDDType(LTXFX_DD1);

     FlagState ms;
     MsgList      ml;

     char *line1 = "FLAG = {S1}";
     char *line2 = "FLAG = {!F2}";

     if (!ms.IsStatement(line1)) return 1;

     ms.AddFlagState(&line1, &ml);
     if (!ms.HasFlagState(FLAG_S1)) return 1;
     if ( ms.HasFlagState(FLAG_NOTS1)) return 1;

     ms.AddFlagState(&line2, &ml);
     if (!ms.HasFlagState(FLAG_S1)) return 1;
     if (!ms.HasFlagState(FLAG_NOTF2)) return 1;

     return 0;
}

#endif

/** EMACS **
 * Local variables:
 * mode: c++
 * c-set-style: k&r
 * End:
 */

