#include "TsetReference.h"

#include <assert.h>

// create default
TsetReference::TsetReference()
{
     Init();
}

// create default
TsetReference::TsetReference(const char *name)
     : Label(name)
{
     Init();
}

// copy;
TsetReference::TsetReference(const TsetReference &tsr) : Label()
{
     Init();

     *this = tsr;
}

// Load from binary file;
TsetReference::TsetReference(istream *in,
			     MsgList *ml)
     : Label(in, ml)
{
     Init();

     if (!DDType::Allowed(STEPTECH_DD1 | LTXFX_DD1))
     {
	  NewWarningMsg(msg, "extended microcode - ");
	  AddMsgType(msg);
	  msg += "timing sets not supported by the target dynamic digital subsystem - ignoring directive";
	  ml->AddMsg(msg);

	  Name("");
     }
}

TsetReference::TsetReference(char                 **line,
			     MsgList               *ml,
			     const PatternHeader   *ph,
			     const SourceFile      *sf,
			     const SourceLine      *sl)
{
     Init();

     assert(line && *line);
     assert(ml);
     assert(ph);

     const TimingSetList *tsl = ph->GetTimingSetList();
     assert(tsl);

     char *s = *line;
     while(s && *s && isspace(*s)) s++;

     if ((*s == 'T' || *s == 't') && (isspace(*(s+1)) || *(s+1) == '='))
     {
	  bool allowed = true;

	  if (!DDType::Allowed(STEPTECH_DD1 | LTXFX_DD1))
	  {
	       NewWarningMsg(msg, "timing sets are not supported by the target dynamic digital subsystem - ignoring directive");
	       AddFileInfo(msg, sf, sl);
	       ml->AddMsg(msg);

	       allowed = false;
	  }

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
	       msg += "expected '='";
	       if (*s)
	       {
		    msg += " not '";
		    msg += *s;
		    msg += "'";
	       }
	  }
	  unsigned int n = ml->NumMsgs();

	  // allow dash as special tset name
	  Label *l = new Label(&s, ml, sf, sl, 1);
	  if (n != ml->NumMsgs())
	  {
	       NewWarningMsg(msg, "extended microcode - ");
	       AddFileInfo(msg, sf, sl);

	       msg += "bad timing set name - ignoring tset selection";
	       ml->AddMsg(msg);
	       delete l;
	       *line = s;
	       return;
	  }

	  if (*l != "-" && !tsl->FindTimingSet(l->Name()))
	  {
	       NewErrorMsg(msg, "extended microcode - ");
	       AddFileInfo(msg, sf, sl);

	       msg += "timing set name '";
	       msg += l->Name();
	       msg += "' not defined - ignoring tset selection";
	       ml->AddMsg(msg);
	       delete l;
	       *line = s;
	       return;
	  }
	
	  if (allowed)
	  {
	       Name(l->Name());
	  }
	  else
	  {
	       delete l;
	  }
     }
     *line = s;
}

TsetReference::~TsetReference()
{
}

// is T= ... 

bool 
TsetReference::IsStatement(const char *line)
{
     assert(line);

     while(line && *line && isspace(*line)) line++;

     return ((*line == 'T' || *line == 't') && (isspace(*(line+1)) || *(line+1) == '=')) ? 1 : 0;
}


bool          
TsetReference::operator==      (const TsetReference &tsr) const
{
     return (SameLabel(tsr)) ? 1 : 0;
}

bool          
TsetReference::operator!=      (const TsetReference &tsr) const
{
     return (!SameLabel(tsr)) ? 1 : 0;
}

bool 
TsetReference::operator==(const Label &l2) const
{
     return (SameLabel(l2)) ? 1 : 0;
}

bool 
TsetReference::operator==(const char  *l2) const
{
     return (SameLabel(l2)) ? 1 : 0;
}

bool 
TsetReference::operator!=(const Label &l2) const
{
     return (*this == l2) ? 0 : 1;
}

bool 
TsetReference::operator!=(const char  *l2) const
{
     return (*this == l2) ? 0 : 1;
}

TsetReference &
TsetReference::operator=       (const TsetReference &tsr)
{
     Name(tsr.Name());
     return *this;
}

#ifdef TEST_TsetReference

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

