#include "SyncBusCommand.h"

#include <assert.h>

#define OP "SYNCBUS_SYNC"

// create default
SyncBusCommand::SyncBusCommand()
{
     Init();
}

// default;
SyncBusCommand::SyncBusCommand(const ChannelMapList *cml)
{
     Init();

     assert(cml);

     m_cml = new ChannelMapList(*cml);
}

// copy;
SyncBusCommand::SyncBusCommand(const SyncBusCommand &sbc)
{
     Init();

     *this = sbc;
}

// Load from binary file;
SyncBusCommand::SyncBusCommand(istream *in, 
			       MsgList *ml)
{
     Init();

     m_cml = new ChannelMapList(in, ml);

     if (!DDType::Allowed(LTXFX_DD1))
     {
	  NewWarningMsg(msg, "extended microcode - ");
	  AddMsgType(msg);
	  msg += "INSTR_TRIG is not supported by the target dynamic digital subsystem - ignoring directive";
	  ml->AddMsg(msg);

	  delete m_cml;
	  m_cml = (ChannelMapList *)0;
     }
}

SyncBusCommand::SyncBusCommand(char                 **line,
			       MsgList               *ml,
			       const PatternHeader   *ph,
			       const SourceFile      *sf,
			       const SourceLine      *sl)
{
     Init();

     assert(line && *line);
     assert(ml);
     assert(ph);

     const ChannelMapList *cml = ph->GetChannelMapList();
     assert(cml);

     char *s = *line;
     while(s && *s && isspace(*s)) s++;

     
     if (_strnicmp(s, OP, strlen(OP)) == 0)
     {
	  bool allowed = true;

	  s += strlen(OP);

	  if (!DDType::Allowed(LTXFX_DD1))
	  {
	       NewWarningMsg(msg, "INSTR_TRIG is not supported by the target dynamic digital subsystem - ignoring directive");
	       AddFileInfo(msg, sf, sl);
	       ml->AddMsg(msg);

	       allowed = false;
	  }

	  while(s && *s && isspace(*s)) s++;
	  if (*s == '=')
	  {
	       s++;
	  }
	  else
	  {
	       NewWarningMsg(msg, "extended microcode - ");
	       AddFileInfo(msg, sf, sl);
	       msg += "expected '='";
	       if (*s)
	       {
		    msg += " not '";
		    msg += *s;
		    msg += "'";
	       }
	  }

	  while(*s && isspace(*s)) s++;
	  if (*s != '{')
	  {
	       NewWarningMsg(msg, "extended microcode - ");
	       AddFileInfo(msg, sf, sl);
	       msg += "expected '{'";
	       if (*s)
	       {
		    msg += " not '";
		    msg += *s;
		    msg += "'";
	       }
	  }
	  else
	  {
	       s++;
	  }

	  ChannelMapList *ncml = new ChannelMapList(&s, ml, cml, sf, sl);

	  if (s && *s && isspace(*s)) s++;
	  if (*s != '}')
	  {
	       NewWarningMsg(msg, "extended microcode - ");
	       AddFileInfo(msg, sf, sl);
	       msg += "expected '}'";
	       if (*s)
	       {
		    msg += " not '";
		    msg += *s;
		    msg += "'";
	       }
	  }
	  else 
	  {
	       s++;
	  }

	  if (allowed)
	  {
	       m_cml = ncml;
	  }
	  else
	  {
	       delete ncml;
	  }
     }
     *line = s;
}

SyncBusCommand::~SyncBusCommand()
{
     if (m_cml)
     {
	  delete m_cml;
	  m_cml = (ChannelMapList *)0;
     }
}

// is INSTR_TRIG= ... 

bool 
SyncBusCommand::IsStatement(const char *line)
{
     assert(line);

     while(line && *line && isspace(*line)) line++;

     return (_strnicmp(line, OP, strlen(OP)) == 0) ? 1 : 0;
}

bool          
SyncBusCommand::operator==      (const SyncBusCommand &sbc) const
{
     return (m_cml && sbc.m_cml && m_cml->SameChannelMapList(*sbc.m_cml)) ? 1 : 0;
}

bool          
SyncBusCommand::operator!=      (const SyncBusCommand &sbc) const
{
     return (!(m_cml && sbc.m_cml && m_cml->SameChannelMapList(*sbc.m_cml))) ? 1 : 0;
}

SyncBusCommand &
SyncBusCommand::operator=       (const SyncBusCommand &sbc)
{
	if (this==&sbc) return *this;
     if (m_cml)
     {
	  delete m_cml;
	  m_cml = (ChannelMapList *)0;
     }
     if (sbc.m_cml)
     {
	  m_cml = new ChannelMapList(*sbc.m_cml);
     }
     return *this;
}

#ifdef TEST_SyncBusCommand

int
main(int argc, char **argv)
{
     return 1;
}

#endif

/** EMACS **
 * Local variables:
 * mode: c++
 * c-set-style: k&r
 * End:
 */

