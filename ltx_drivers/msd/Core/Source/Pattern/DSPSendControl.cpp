#include "DSPSendControl.h"
#include "MatchWord.h"
#include <string.h>
#include <assert.h>

static const char command[] = "INIT";

// Create default
DSPSendControl::DSPSendControl()
{
     Init();
}

DSPSendControl::DSPSendControl(unsigned int segmentID)
{
     Init();

     m_segmentID = (segmentID) ? segmentID : 1;
}

// Copy;
DSPSendControl::DSPSendControl(const DSPSendControl &dsc)
{
     Init();

     *this = dsc;
}

// Load from Binary
DSPSendControl::DSPSendControl(istream *in,
				 MsgList *ml)
{
     Init();

     assert(in);
     assert(ml);

     try
     {
	  uint32_t segID;
	  if (!BinaryFile::Read32BitLong(in, &segID))
	  {
	       NewErrorMsg(msg, "extended microcode - ");
	       AddMsgType(msg);

	       msg += "unable to read extended micro code DSPSend init segment number";
	       ml->AddMsg(msg);
	       return;
	  }

	  m_segmentID = segID;
     }
     catch (...)
     {
	  throw;
    }
}

// Parse
DSPSendControl::DSPSendControl(char               **line,
				 MsgList             *ml,
				 const PatternHeader *,
				 const SourceFile    *sf,
				 const SourceLine    *sl)
{
     Init();

     assert(line && *line);
     assert(ml);

     bool allowed = true;

     if (DDType::GetDDType() != LTXFX_DD1)
     {
	  NewWarningMsg(msg, 
			"DSP Send is not supported by the target dynamic digital subsystem "
			"- ignoring directive");
	  AddFileInfo(msg, sf, sl);
	  ml->AddMsg(msg);

	  allowed = false;
     }

     unsigned int segmentID        = 0;

     char *s = *line;
     while(s && *s && isspace(*s));

     if (MatchWord::IgnoreCaseAndSpace(&s, command))
     {
	  while(s && *s && isspace(*s)) s++;

	  if (!isdigit(*s)) {
	       NewWarningMsg(msg, "extended microcode - ");
	       AddFileInfo(msg, sf, sl);

	       msg += "DSP Send INIT missing segment number.";
	       ml->AddMsg(msg);

           allowed = false;
	  }
	  else {
	       segmentID = atol(s);
	       while(*s && isdigit(*s)) s++;
	       if (segmentID < 1) {
               NewWarningMsg(msg, "extended microcode - ");
               AddFileInfo(msg, sf, sl);

               msg += "DSP Send segment numbers start at 1 not 0 ";
               ml->AddMsg(msg);
               allowed = false;
	       }
	  }
     }

     if (allowed) {
	       m_segmentID = segmentID;
	 }             
     
     *line = s;
}

DSPSendControl::~DSPSendControl()
{
}

// is INIT ....
bool 
DSPSendControl::IsStatement(const char *line)
{
     while(line && *line && isspace(*line)) line++;
     return (_strnicmp(line, command, strlen(command)) == 0) ? 1 : 0;
}

bool 
DSPSendControl::operator== (const DSPSendControl &dsc) const
{
     return (m_segmentID == dsc.m_segmentID) ? 1 : 0;
}

bool 
DSPSendControl::operator!= (const DSPSendControl &dsc) const
{
     return (m_segmentID != dsc.m_segmentID) ? 1 : 0;
}

DSPSendControl &
DSPSendControl::operator= (const DSPSendControl &dsc)
{
     m_segmentID = dsc.m_segmentID;
     return *this;
}

#ifdef TEST_DSPSendControl

int 
main(int argc, char **argv)
{

     
     return 0;
}

#endif
