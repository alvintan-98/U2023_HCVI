#include "ModeState.h"
#include "MatchWord.h"

#include <assert.h>

typedef struct _mode
{
     const char    *name;
     unsigned int   min;
     unsigned int  bit;
     unsigned int  ddType;
} Mode;

#define OP "MODE"

static Mode mode[] = 
{
     { "IF ON",         5,   MODE_IFON    ,  LTXFX_DD1 },
     { "IF OFF",        6,   MODE_IFOFF   ,  LTXFX_DD1 },
     { "TCI ON",        6,   MODE_TCION   ,  LTXFX_DD1 },
     { "TCI OFF",       7,   MODE_TCIOFF  ,  LTXFX_DD1 },
     { (const char *)0, 0,   0            ,  LTXFX_DD1 },
};									     

// create default
ModeState::ModeState()
{
     Init();
}

// create default
ModeState::ModeState(unsigned int state)
{
     Init();

     m_modeState = state;
}

// copy;
ModeState::ModeState(const ModeState &ms)
{
     Init();

     *this = ms;
}

// Load from binary file;
ModeState::ModeState(istream *in,
		     MsgList *ml)
{
     Init();

     assert(in);
     assert(ml);

     try
     {
	  if (!BinaryFile::Read32BitLong(in, &m_modeState))
	  {
	       NewErrorMsg(msg, "extended microcode - ");
	       AddMsgType(msg);

	       msg += "unable to read extended micro code mode bits";
	       ml->AddMsg(msg);
	       return;
	  }
	  
	  int i = 0;
	  while(mode[i].name)
	  {
	       if (m_modeState & mode[i].bit)
	       {
		    if (!DDType::Allowed(mode[i].ddType))
		    {
			 NewWarningMsg(msg, "extended microcode - ");
			 AddMsgType(msg);
			 msg += "mode flag '";
			 msg += mode[i].name;
			 msg += "' is not supported by the target dynamic digital subsystem - ignoring directive";
			 ml->AddMsg(msg);

			 m_modeState &= ~mode[i].bit;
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

ModeState::ModeState(char                 **line,
		     MsgList               *ml,
		     const PatternHeader   *,
		     const SourceFile      *sf,
		     const SourceLine      *sl)
{
     Init();

     assert(line && *line);
     assert(ml);

     AddModeState(line, ml, sf, sl);
}

ModeState::~ModeState()
{
     m_modeState = 0;
}

// is MODE={ ... 

bool 
ModeState::IsStatement(const char *line)
{
     assert(line);

     while(line && *line && isspace(*line)) line++;
     return (_strnicmp(line, OP, strlen(OP)) == 0 ||
	     ((*line == 'M' || *line == 'm') && (isspace(*(line+1)) || *(line+1) == '=')))
	  ? 1 : 0;
}

#ifdef TEST_ModeState
bool          
ModeState::HasModeState(unsigned int flag) const
{
     return (flag & m_modeState) ? 1 : 0;
}
#endif

//parse
unsigned int
ModeState::AddModeState(char                 **line,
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
     else if ((*s == 'M' || *s == 'm') && (isspace(*(s+1)) || *(s+1) == '='))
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
	    
	       msg += "mode state expected '='";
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
	    
	       msg += "mode state expected '{'";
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
	       for(i=0; mode[i].name; i++)
	       {
		    if (MatchWord::IgnoreCaseAndSpace(&s, mode[i].name))
		    {
			 break;
		    }
	       }
	       if (mode[i].name)
	       {
		    if (!DDType::Allowed(mode[i].ddType))
		    {
			 NewWarningMsg(msg, "mode flag - ");
			 AddFileInfo(msg, sf, sl);
			 msg += "'";
			 msg += mode[i].name;
			 msg += "' is not supported by the target dynamic digital subsystem - ignoring directive";
			 ml->AddMsg(msg);
		    }
		    else
		    {
			 bits |= mode[i].bit;
		    }
	       }
	       else
	       {
		    NewErrorMsg(msg, "extended microcode - ");
		    AddFileInfo(msg, sf, sl);

		    if (*s)
		    {
			 msg += "unknown mode flag '";
			 while(*s && !isspace(*s) && *s != ',' && *s != '}') 
			 {
			      msg += *s;
			      s++;
			 }
			 msg += "'";
		    }
		    else
		    {
			 msg += "missing mode flag";
		    }
		    ml->AddMsg(msg);
		    while(*s) s++;
	       }
	  }
	  if (!bits)
	  {
	       NewWarningMsg(msg, "extended microcode - ");
	       AddFileInfo(msg, sf, sl);

	       msg += "no mode bits set - ignoring directive";
	       ml->AddMsg(msg);
	  }
	  else
	  {
	       m_modeState |= bits;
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

	  msg += "expecting mode flag statement 'MODE = { <mode flag list> }' not '";
	  msg += *s;
	  msg += "'";

	  ml->AddMsg(msg);
     }

     *line = s;
     return m_modeState;
}
 
bool          
ModeState::operator==      (const ModeState &ms) const
{
     return (ms.m_modeState == m_modeState) ? 1 : 0;
}

bool          
ModeState::operator!=      (const ModeState &ms) const
{
     return (ms.m_modeState != m_modeState) ? 1 : 0;
}

ModeState &
ModeState::operator=       (const ModeState &ms)
{
     m_modeState = ms.m_modeState;
     return *this;
}

#ifdef TEST_ModeState

int
main(int argc, char **argv)
{
     DDType::SetDDType(LTXFX_DD1);

     ModeState ms;
     MsgList      ml;

     char *line1 = "MODE = {IF ON}";
     char *line2 = "MODE = {TCI OFF}";

     if (!ms.IsStatement(line1)) return 1;

     ms.AddModeState(&line1, &ml);
     if (!ms.HasModeState(MODE_IFON)) return 1;
     if ( ms.HasModeState(MODE_IFOFF)) return 1;

     ms.AddModeState(&line2, &ml);
     if (!ms.HasModeState(MODE_IFON)) return 1;
     if (!ms.HasModeState(MODE_TCIOFF)) return 1;

     return 0;
}

#endif

/** EMACS **
 * Local variables:
 * mode: c++
 * c-set-style: k&r
 * End:
 */

