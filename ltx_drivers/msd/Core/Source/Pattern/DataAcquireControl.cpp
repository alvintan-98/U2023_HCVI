#include "DataAcquireControl.h"
#include "MatchWord.h"

#include <assert.h>

typedef struct {
     const char    *name;
     unsigned int   min;
     DACType        dacType;
     unsigned int  ddType;
} Commands;

static Commands command[] =
{
     { "hold",          4, DAC_HOLD,    STEPTECH_DD1 | MTEST_DUTIO_DD1 }, 
     { "shift",         5, DAC_SHIFT,   STEPTECH_DD1 | MTEST_DUTIO_DD1 },
     { "store",         5, DAC_STORE,   STEPTECH_DD1 | MTEST_DUTIO_DD1 },
     { "shftst",        7, DAC_SHIFTST, STEPTECH_DD1 | MTEST_DUTIO_DD1 },
     { "shiftst",       7, DAC_SHIFTST, STEPTECH_DD1 | MTEST_DUTIO_DD1 },
     { "next",          4, DAC_NEXT,    STEPTECH_DD1                   },
     { (const char *)0, 0, DAC_HOLD,    0                              }
};

// Create default
DataAcquireControl::DataAcquireControl()
{
     Init();
}

DataAcquireControl::DataAcquireControl(unsigned int unit,
				       const DACType type)
{
     Init();

     m_unit = (unit) ? unit : 1;
     m_type = type;
}

// Copy;
DataAcquireControl::DataAcquireControl(const DataAcquireControl &dac)
{
     Init();

     *this = dac;
}

// Load from Binary
DataAcquireControl::DataAcquireControl(istream *in,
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

	       msg += "unable to read extended micro code acquire unit";
	       ml->AddMsg(msg);
	       return;
	  }

	  unsigned char c;
	  in->read((char *)&c, 1);
	  if (in->gcount() != 1)
	  {
	       NewErrorMsg(msg, "extended microcode - ");
	       AddMsgType(msg);

	       msg += "unable to read extended micro code acquire type";
	       ml->AddMsg(msg);
	       return;
	  }

	  if ((DACType )c < DAC_MAXTYPE)
	  {
	       if (!DDType::Allowed(command[(unsigned int )c].ddType)) 
	       {
		    NewErrorMsg(msg, "extended microcode - ");
		    AddMsgType(msg);
		    msg += "acquire ram not supported by the target dynamic digital subsystem - ignoring directive";
		    ml->AddMsg(msg);
		    return;
	       }
	  }
	  else
	  {
	       NewErrorMsg(msg, "extended microcode - ");
	       AddMsgType(msg);
	       msg += "illegal acquire type";
	       ml->AddMsg(msg);
	       return;
	  }
	  m_unit = unit;
	  m_type = (DACType )c;
     }
     catch (...)
     {
	  throw;
    }
}

// Parse
DataAcquireControl::DataAcquireControl(char               **line,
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
			"acquire ram is not supported by the target dynamic digital subsystem "
			"- ignoring directive");
	  AddFileInfo(msg, sf, sl);
	  ml->AddMsg(msg);

	  allowed = false;
     }

     unsigned int unit        = 0;
     DACType       type        = DAC_HOLD;

     char *s = *line;
     while(s && *s && isspace(*s));
     if (*s == 'a' || *s == 'A')
     {
	  s++;
	  if (!isdigit(*s))
	  {
	       NewWarningMsg(msg, "extended microcode - ");
	       AddFileInfo(msg, sf, sl);

	       msg += "acquire ram missing unit number assuming unit 1";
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

		    msg += "acquire ram unit number starts at 1 not 0 "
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
			 ml->AddMsg(msg);
		    }
		    else
		    {
			 allowed = true;
			 type = command[i].dacType;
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
	       msg += "acquire ram microcode option";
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

DataAcquireControl::~DataAcquireControl()
{
}

// is A# = ....
bool 
DataAcquireControl::IsStatement(const char *line)
{
     while(line && *line && isspace(*line)) line++;
     return (*line == 'A' || *line == 'a') ? 1 : 0;
}

bool 
DataAcquireControl::operator== (const DataAcquireControl &dac) const
{
     return (m_unit == dac.m_unit && m_type == dac.m_type) ? 1 : 0;
}

bool 
DataAcquireControl::operator!= (const DataAcquireControl &dac) const
{
     return (m_unit != dac.m_unit || m_type != dac.m_type) ? 1 : 0;
}

DataAcquireControl &
DataAcquireControl::operator= (const DataAcquireControl &dac)
{
     m_unit = dac.m_unit;
     m_type = dac.m_type;
     return *this;
}

#ifdef TEST_DataAcquireControl

int 
main(int argc, char **argv)
{

     
     return 0;
}

#endif
