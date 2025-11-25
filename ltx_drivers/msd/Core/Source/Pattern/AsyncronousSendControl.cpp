#include "AsyncronousSendControl.h"
#include "MatchWord.h"

#include <assert.h>


typedef struct {
     const char    *name;
     unsigned int   min;
     ASRMType       asrmType;
     unsigned int  ddType;
} Commands;


// keep in order of ASRMType enum list
static Commands command[] =
{
     { "nop",           3, ASRM_NOP,     STEPTECH_DD1 },
     { "trigger",       7, ASRM_TRIGGER, STEPTECH_DD1 },
     { (const char *)0, 0, ASRM_NOP,     0            }
};

// Create default
AsyncronousSendControl::AsyncronousSendControl()
{
     Init();
}

AsyncronousSendControl::AsyncronousSendControl(unsigned int unit,
					       const ASRMType type)
{
     Init();

     m_unit = (unit) ? unit : 1;
     m_type = type;
}

// Copy;
AsyncronousSendControl::AsyncronousSendControl(const AsyncronousSendControl &asrm)
{
     Init();

     *this = asrm;
}

// Load from Binary
AsyncronousSendControl::AsyncronousSendControl(istream *in,
					       MsgList *ml)
{
     Init();

     assert(in);
     assert(ml);

     try
     {
	  uint32_t unit;
	  if (!BinaryFile::Read32BitLong(in, &unit))
	  {
	       NewErrorMsg(msg, "extended microcode - ");
	       AddMsgType(msg);

	       msg += "unable to read extended micro code send unit";
	       ml->AddMsg(msg);
	       return;
	  }

	  unsigned char c;
	  in->read((char *)&c, 1);
	  if (in->gcount() != 1)
	  {
	       NewErrorMsg(msg, "extended microcode - ");
	       AddMsgType(msg);

	       msg += "unable to read extended micro code send type";
	       ml->AddMsg(msg);
	       return;
	  }

	  if ((ASRMType )c < ASRM_MAXTYPE)
	  {
	       if (!DDType::Allowed(command[(unsigned int )c].ddType)) 
	       {
		    NewErrorMsg(msg, "extended microcode - ");
		    AddMsgType(msg);
		    msg += "send ram not supported by the target dynamic digital subsystem - ignoring directive";
		    ml->AddMsg(msg);
		    return;
	       }
	  }
	  else
	  {
	       NewErrorMsg(msg, "extended microcode - ");
	       AddMsgType(msg);
	       msg += "illegal send type";
	       ml->AddMsg(msg);
	       return;
	  }
	  m_unit = unit;
	  m_type = (ASRMType )c;
     }
     catch (...)
     {
	  throw;
    }
}

// Parse
AsyncronousSendControl::AsyncronousSendControl(char               **line,
					       MsgList             *ml,
					       const PatternHeader *,
					       const SourceFile    *sf,
					       const SourceLine    *sl)
{
     Init();

     assert(line && *line);
     assert(ml);

     bool allowed = true;

     if (DDType::GetDDType() == MTEST_DUTIO_DD1)
     {
	  NewWarningMsg(msg, 
			"send ram is not supported by the target dynamic digital subsystem "
			"- ignoring directive");
	  AddFileInfo(msg, sf, sl);
	  ml->AddMsg(msg);

	  allowed = false;
     }

     unsigned int unit        = 0;
     ASRMType      type        = ASRM_NOP;

     char *s = *line;
     while(s && *s && isspace(*s));
     if (*s == 'R' || *s == 'r')
     {
	  s++;
	  if (!isdigit(*s))
	  {
	       NewWarningMsg(msg, "extended microcode - ");
	       AddFileInfo(msg, sf, sl);

	       msg += "send ram missing unit number assuming unit 1";
	       ml->AddMsg(msg);

	       unit = 1;
	  }
	  else
	  {
	       unit = atol(s);
	       while(*s && isdigit(*s)) s++;
	       if (unit < 1)
	       {
		    NewWarningMsg(msg, "extended microcode - ");
		    AddFileInfo(msg, sf, sl);

		    msg += "send ram unit number starts at 1 not 0 "
			 "- seting unit to 1";
		    ml->AddMsg(msg);
		    unit = 1;
	       }
	  }

	  while(*s && isspace(*s)) s++;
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

	  unsigned int i;
	  for(i=0; command[i].name; i++)
	  {
	       if (MatchWord::IgnoreCaseAndSpace(&s, command[i].name))
	       {
		    if (!DDType::Allowed(command[i].ddType))
		    {
			 NewErrorMsg(msg, "extended microcode - ");
			 AddFileInfo(msg, sf, sl);

			 msg += "the extended opcode '";
			 msg += command[i].name;
			 msg += "' is not supported on the '";
			 msg += DDType::CurTarget();
			 msg += "' - ignoring directive";
		    }
		    else
		    {
			 allowed = true;
			 type = command[i].asrmType;
		    }
		    break;
	       }
	  }
	  if (!command[i].name)
	  {
	       NewErrorMsg(msg, "extended microcode - ");
	       AddFileInfo(msg, sf, sl);
	    
	       if (*s)
	       {
		    msg += "ignoring unknown ";
	       }
	       else
	       {
		    msg += "missing ";
	       }
	       msg += "send ram microcode option";
	       ml->AddMsg(msg);

	       while(*s && !isspace(*s)) s++;
	       *line = s;

	       return;
	  }

	  if (allowed)
	  {
	       m_type = type;
	       m_unit = unit;
	  }
     }
     *line = s;
}

AsyncronousSendControl::~AsyncronousSendControl()
{
}

// is W# = ....
bool 
AsyncronousSendControl::IsStatement(const char *line)
{
     while(line && *line && isspace(*line)) line++;
     return (*line == 'R' || *line == 'r') ? 1 : 0;
}

bool 
AsyncronousSendControl::operator== (const AsyncronousSendControl &asrm) const
{
     return (m_unit == asrm.m_unit && m_type == asrm.m_type) ? 1 : 0;
}

bool 
AsyncronousSendControl::operator!= (const AsyncronousSendControl &asrm) const
{
     return (m_unit != asrm.m_unit || m_type != asrm.m_type) ? 1 : 0;
}

AsyncronousSendControl &
AsyncronousSendControl::operator= (const AsyncronousSendControl &asrm)
{
     m_unit = asrm.m_unit;
     m_type = asrm.m_type;
     return *this;
}

#ifdef TEST_AsyncronousSendControl

int 
main(int argc, char **argv)
{

     
     return 0;
}

#endif
