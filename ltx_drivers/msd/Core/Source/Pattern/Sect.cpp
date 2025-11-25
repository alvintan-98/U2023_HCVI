#include "Sect.h"
#include "MatchWord.h"

#include <assert.h>

#define STATEMENT ".sect"

typedef struct
{
     const char *name;
     VectorBlockType vbType;
     unsigned int ddType;
} SectOptions;

SectOptions options[] =
{
     { "auto",           VBT_NOTSET, STEPTECH_DD1 | MTEST_DUTIO_DD1 | LTXFX_DD1 },
     { "svm",            VBT_SVM,    STEPTECH_DD1                               },
     { "lvm",            VBT_LVM,    STEPTECH_DD1                               },
     { "cpm only",       VBT_CPMO,                                    LTXFX_DD1 },
     { "dpm only",       VBT_DPMO,                                    LTXFX_DD1 },
     { "cpm",            VBT_CPM,                                     LTXFX_DD1 },
     { "dpm",            VBT_DPM,                                     LTXFX_DD1 },
     { "keep alive",     VBT_KA,                                      LTXFX_DD1 },
     { "cpm bg",         VBT_CPMBG,                                   LTXFX_DD1 },
     { "keep alive end", VBT_NOTSET,                                  LTXFX_DD1 },
     { (const char *)0,  VBT_LAST, 0 }
};

// default
Sect::Sect()
{
     Init();
}

// specific
Sect::Sect(VectorBlockType type)
{
     Init();

     m_type = type;
}

Sect::Sect(VectorBlockType type,
	   const char     *name,
	   bool            isDefined)
     : Label(name)
{
     Init();

     m_type    = type;
     m_defined = isDefined;
}



// copy
Sect::Sect(const Sect &sect) : Label()
{
     Init();

     *this = sect;
}

// Load from binary
Sect::Sect(istream             *in,
	   MsgList             *ml,
	   const PatternHeader *ph)
     : Label(in, ml)
{
     assert(in);
     assert(ml);
     assert(ph);

     Init();

     try
     {
	  unsigned char c;

	  in->read((char *)&c, 1);

	  VectorBlockType vbt     = (VectorBlockType)(c & 0x7F);
	  bool            defined = (c & 0x80) ? true : false;

	  if ((VectorBlockType)vbt >= VBT_LAST)
	  {
	       NewErrorMsg(msg, STATEMENT);
	       msg += " - unable to read vector block type - read '";
	       msg += c;
	       msg += "'";
	       ml->AddMsg(msg);
	       return;
	  }

	  if (!DDType::Allowed(options[vbt].ddType))
	  {
	       NewErrorMsg(msg, STATEMENT);
	       msg += " - vector block type not defined for the target hardware platform";
	       ml->AddMsg(msg);
	       return;
	  }

	  m_type    = (VectorBlockType)vbt;
	  m_defined = defined;
     }
     catch (...)
     {
	  throw;
     }
}

// Parse
Sect::Sect(char               **line,
	   MsgList             *ml,
	   const PatternHeader *ph,
	   const SourceFile    *sf,
	   const SourceLine    *sl)
{
     assert(line && *line);
     assert(ml);
     assert(ph);

     char *s = *line;

     if (_strnicmp(s, STATEMENT, strlen(STATEMENT)) == 0)
     {
	  s += strlen(STATEMENT);
	  while(*s && isspace(*s)) s++;

	  unsigned int i;
	  for(i=0; options[i].name; i++)
	  {
	       if (MatchWord::IgnoreCaseAndSpace(&s, options[i].name))
	       {
		    break;
	       }
	  }
	  if (!options[i].name)
	  {
	       NewWarningMsg(msg, STATEMENT);
	       AddFileInfo(msg, sf, sl);
	       if (*s)
	       {
		    msg += " - undefined section type '";
		    msg += s;
		    msg += "' - ignoring command";
	       }
	       else
	       {
		    msg += "- expected section type";
	       }
	       ml->AddMsg(msg);
	  }
	  else if (!DDType::Allowed(options[i].ddType))
	  {
	       NewWarningMsg(msg, STATEMENT);
	       AddFileInfo(msg, sf, sl);
	       msg += "- section type '";
	       msg += options[i].name;
	       msg += "' not supported on target hardware";
	       ml->AddMsg(msg);
	  }
	  else
	  {
	       m_type    = options[i].vbType;
	       m_defined = true;

	       while(*s && isspace(*s)) s++;
	       if (Label::IsLabel(s))
	       {
		    Label vbn(&s, ml, sf, sl);
		    Name(vbn.Name());
		    while(*s && isspace(*s)) s++;
	       }
	       if (*s)
	       {
		    NewWarningMsg(msg, STATEMENT);
		    AddFileInfo(msg, sf, sl);
		    msg += "unexpected extra characters after optional section name argument";
		    ml->AddMsg(msg);
	       }
	  }
     }
     *line = s;
}

Sect::~Sect()
{
}


VectorBlockType 
Sect::GetSectType(void) const
{
     return m_type;
}

void            
Sect::SetSectType(VectorBlockType type)
{
     m_type = type;
}

bool            
Sect::IsDefined  (void) const
{
     return m_defined;
}

// .sect <type> statement
bool 
Sect::IsDirective(const char *s)
{
     assert(s);

     return (_strnicmp(s, STATEMENT, strlen(STATEMENT)) == 0)
	  ? true : false;
}

bool 
Sect::SameSect  (const Sect &sect) const
{
     return (m_type == sect.m_type) ? true : false;
}

bool 
Sect::operator==(const Sect &sect) const
{
     return SameSect(sect);
}

bool 
Sect::operator!=(const Sect &sect) const
{
     return (SameSect(sect)) ? false : true;
}

bool
Sect::operator==(const Label &l2) const
{
     return (SameLabel(l2)) ? 1 : 0;
}

bool 
Sect::operator==(const char  *l2) const
{
     return (SameLabel(l2)) ? 1 : 0;
}

bool 
Sect::operator!=(const Label &l2) const
{
     return (*this == l2) ? 0 : 1;
}

bool 
Sect::operator!=(const char  *l2) const
{
     return (*this == l2) ? 0 : 1;
}


Sect &
Sect::operator=(const Sect &sect)
{
     Name(sect);
     m_type    = sect.m_type;
     m_defined = sect.m_defined;

     return *this;
}

const char *
Sect::GetSectTypeName(const VectorBlockType vbt)
{
     if (vbt >= VBT_NOTSET && vbt < VBT_LAST)
     {
	  return options[vbt].name;
     }
     return (const char *)0;
}

#ifdef TEST_Sect

int
main(int argc, char **argv)
{
     return 1;
}

#endif
