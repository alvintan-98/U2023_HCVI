#include "PatternLabel.h"
#include <assert.h>
#include <string>

#include <cstring>


// create from scratch;
PatternLabel::PatternLabel(const char           *label,
			   const ChannelMapList &cml)
     : VectorLabel(label, VL_PATTERN, 0)
{
     Init();

     m_cml = new ChannelMapList(cml);
}
    
// copy;
PatternLabel::PatternLabel(const PatternLabel &pl)
     : VectorLabel(pl)
{
     Init();

     if (pl.m_cml)
     {
	  m_cml = new ChannelMapList(*pl.m_cml);
     }
}

#define Abort ml->AddMsg(msg); return;

// Parse
PatternLabel::PatternLabel(SourceFile         *sf,
			   MsgList            *ml, 
			   ChannelMapList     *cml)
{
     Init();

     assert(sf);
     assert(ml);
     assert(cml);

     const   SourceLine *sl   = sf->CurSourceLine(); 
     assert(sl);
     string             line = sl->Line();
     unsigned int       x    = line.size();
     char               *s    = new char[x+1];
     char               *h    = s;

     strncpy(s, line.c_str(), x);
     s[x] = '\0';

     string directive;

     while(*s &&  isspace(*s)) s++;  
     while(*s && !isspace(*s)) directive += *s++;

     if (_stricmp(directive.c_str(), ".pattern") != 0)
     {
	  NewErrorMsg(msg, ".pattern directive - ");
	  AddFileInfo(msg, sf, sl);
	  if (!directive.empty())
	  {
	       msg += "expected '.pattern' not '";
	       msg += directive.c_str();
	       msg += "'";
	  }
	  else
	  {
	       msg += "missing '.pattern' directive";
	  }
	  delete []h;
	  h = NULL;
	  Abort;
     }

     unsigned int n = ml->NumMsgs();

     Label l(&s, ml, sf, sl);

     if (ml->NumMsgs() != n)
     {
	  NewErrorMsg(msg, ".pattern directive - ");
	  AddFileInfo(msg, sf, sl);
	  msg += "invalid pattern name";
	  delete []h;
	  h = NULL;
	  Abort;
     }

     // assign pattern name;
     Name(l);

     while(*s && isspace(*s)) s++;
     if (!*s)
     {
	  sl   = sf->NextSourceLine(); 
	  if (!sl)
	  {
	       NewErrorMsg(msg, ".pattern directive - ");
	       AddFileInfo(msg, sf, sl);
	       msg += "missing channel map list";
		   delete []h;
		   h = NULL;
	       Abort;
	  }

	  delete [] h;
	  line = sl->Line();
	  x    = line.size();
	  s    = new char[x+1];
	  h    = s;
	  strncpy(s, line.c_str(), x);
	  s[x] = '\0';
     }
    
     n = ml->NumMsgs();
     m_cml = new ChannelMapList(&s, ml, cml, sf, sl);
     if (ml->NumMsgs() != n)
     {
	  NewErrorMsg(msg, ".pattern directive - ");
	  AddFileInfo(msg, sf, sl);
	  msg += "invalid channel map list";
	  delete []h;
	  h = NULL;
	  Abort;
     }

     while(*s && isspace(*s)) s++;
     if (*s)
     {
	  NewErrorMsg(msg, ".pattern directive - ");
	  AddFileInfo(msg, sf, sl);
	  msg += "unexpected extra characters in channel map list";
	  delete []h;
	  h = NULL;
	  Abort;
     }
}

// load from binary file;
PatternLabel::PatternLabel(istream            *in,
			   MsgList            *ml)
     : VectorLabel(in, ml)
{
     Init();

     assert(in);
     assert(ml);

     try
     {
	  if (!ml->AddedMsgs())
	  {
	       m_cml = new ChannelMapList(in, ml);
	  }
	  else
	  {
	       m_cml = new ChannelMapList;
	  }
     }
     catch(...)
     {
	  throw;
     }
}

PatternLabel::~PatternLabel()
{
     if (m_cml)
     {
	  delete m_cml;
	  m_cml = (ChannelMapList *)0;
     }
}


const ChannelMap     *
PatternLabel::GetAtChannelMap(unsigned int index)  const
{
     if (m_cml)
     {
	  return m_cml->GetAtChannelMap(index);
     }
     return (const ChannelMap *)0;
}

unsigned int         
PatternLabel::NumChannelMaps (void)                 const
{
     if (m_cml)
     {
	  return m_cml->NumChannelMaps();
     }
     return 0;
}

unsigned int         
PatternLabel::NumPins          (void)               const
{
     if (m_cml)
     {
	  return m_cml->NumPins();
     }
     return 0;
}

const ChannelMap     *
PatternLabel::FirstChannelMap(void)                const
{
     if (m_cml)
     {
	  return m_cml->FirstChannelMap();
     }
     return (const ChannelMap *)0;
}

const ChannelMapList *
PatternLabel::GetChannelMapList(void)              const
{
     return m_cml;
}

int PatternLabel::FindPin(unsigned int pinValue) const
{
    const ChannelMap* cm = FirstChannelMap();
    const Pin* p;
    int i = 0;
    while (cm) {
        p = cm->FirstPin();
        while (p) {
            if (p->Value() == pinValue)
                return i;

            p = (const Pin*) p->Next();
            i++;
        }

        cm = (const ChannelMap*) cm->Next();
    }
    return -1;
}

// comparision;
bool 
PatternLabel::SamePatternLabel  (const PatternLabel   &pl) const
{
     return (SameVectorLabel(pl) &&
	     SameChannelMapList(pl)) ? 1 : 0;
}

bool 
PatternLabel::SameChannelMapList(const PatternLabel   &pl) const
{
     return ((!m_cml && !pl.m_cml) ||
	     ( m_cml &&  pl.m_cml &&
	       m_cml->SameChannelMapList(*pl.m_cml)))
	  ? 1 : 0;
}   

bool 
PatternLabel::SameChannelMapList(const ChannelMapList &cml) const
{
     return (m_cml && m_cml->SameChannelMapList(cml)) 
	  ? 1 : 0;
}

bool 
PatternLabel::operator==        (const PatternLabel   &pl) const
{
     return (SamePatternLabel(pl)) ? 1 : 0;
}

bool 
PatternLabel::operator!=        (const PatternLabel   &pl) const
{
     return (*this == pl) ? 1 : 0;
}

bool 
PatternLabel::operator==        (const ChannelMapList &cml) const
{
     return (SameChannelMapList(cml)) ? 1 : 0;
}

bool 
PatternLabel::operator!=        (const ChannelMapList &cml) const
{
     return (*this == cml) ? 0 : 1;
}

bool PatternLabel::operator==     (const VectorLabel &vl) const
{
    return (VectorLabel::SameVectorLabel(vl)) ? 1 : 0;
}

bool PatternLabel::operator!=     (const VectorLabel &vl) const
{
    return (*this == vl) ? 0 : 1;
}

bool PatternLabel::operator==     (const Label       &l)  const
{
    return (Label::SameLabel(l)) ? 1 : 0;
}

bool PatternLabel::operator==     (const char        *s)  const
{
    return (Label::SameLabel(s)) ? 1 : 0;
}

bool PatternLabel::operator!=     (const Label       &l)  const
{
    return (*this == l) ? 0 : 1;
}

bool PatternLabel::operator!=     (const char        *s)  const
{
    return (*this == s) ? 0 : 1;
}

bool PatternLabel::operator==     (unsigned char type)    const
{
    return (VectorLabel::SameType(type)) ? 1 : 0;
}

bool PatternLabel::operator!=     (unsigned char type)    const
{
    return (*this == type) ? 0 : 1;
}

bool PatternLabel::operator==     (unsigned int offset)  const
{
     return (VectorLabel::SameOffset(offset)) ? 1 : 0;
}

bool PatternLabel::operator!=     (unsigned int offset)  const
{
    return (*this == offset) ? 0 : 1;
}

bool 
PatternLabel::operator==(const VectorReferenceList &vrl) const
{
     return (SameVectorReferenceList(vrl)) ? 1 : 0;
}
bool 
PatternLabel::operator!=(const VectorReferenceList &vrl) const
{
     return (*this == vrl) ? 0 : 1;
}

bool    
PatternLabel::IsDirective  (const char *line)
{
     const char *s    = line;

     if (!s || !*s) return 0;

     string directive;

     while(*s &&  isspace(*s)) s++;  
     while(*s && !isspace(*s)) directive += *s++;

     return (_stricmp(directive.c_str(), ".pattern") == 0) ? 1 : 0;
}

const SourceLine *
PatternLabel::ParsePatternContinue(SourceFile *sf,
				   MsgList    *ml)
{
     assert(sf);
     assert(ml);

     const SourceLine *sl = sf->CurSourceLine();
     if (sl && IsDirective(sl->Line()))
     {
	  const char *s    = sl->Line();
	  while(*s &&  isspace(*s)) s++;  
	  while(*s && !isspace(*s)) s++;
	  while(*s &&  isspace(*s)) s++;  
	  if (*s)
	  {
	       NewWarningMsg(msg, "pattern directive - ");
	       AddFileInfo(msg, sf, sl);
	       msg += "unexpected extra characters in pattern directive";
	
	       ml->AddMsg(msg);
	  }
	  sl = sf->NextSourceLine();
     }
     return sl;
}

const PatternLabel &
PatternLabel::operator=(const PatternLabel &pl)
{
	if (this==&pl) return *this;
     if (m_cml)
     {
	  delete m_cml;
	  m_cml = (ChannelMapList *)0;
     }
     if (pl.m_cml)
     {
	  m_cml = new ChannelMapList(*pl.m_cml);
     }
     return *this;
}

#ifdef TEST_PatternLabel

int
main(int argc, char **argv)
{
     char *line1 = ".chmap Line1 = {1..8}";
     char *line2 = ".chmap Line2 = {9}";
     char *line3 = ".pattern pat1 Line1 16..17 Line2 18 19";

     MsgList    ml;
     SourceFile sf;

     sf.AddSourceLine(line1, 1);
     sf.AddSourceLine(line2, 2);
     sf.AddSourceLine(line3, 3);

     ChannelMap chmap1(&sf, &ml);
     sf.NextSourceLine();
     ChannelMap chmap2(&sf, &ml);

     ChannelMapList *cml = new ChannelMapList;

     cml->AddChannelMap(chmap1);
     cml->AddChannelMap(chmap2);

     sf.NextSourceLine();
     PatternLabel *pl = new PatternLabel(&sf, &ml, cml);
     delete cml;

     const ChannelMap *chmap;

     if (ml.NumMsgs() != 0)                  return 1;
     if (pl->NumChannelMaps() != 5)          return 1;

     chmap = pl->GetAtChannelMap(1);
     if (!chmap)                             return 1;
     if (chmap->NumPins() != 2)              return 1;

     chmap = pl->GetAtChannelMap(3);
     if (!chmap)                             return 1;
     if (chmap->NumPins() != 1)              return 1;
     if ((chmap->FirstPin())->Value() != 18) return 1;
    
     chmap = pl->GetAtChannelMap(4);
     if (!chmap)                             return 1;
     if (chmap->NumPins() != 1)              return 1;
     if ((chmap->FirstPin())->Value() != 19) return 1;

     pl->Offset(10);

     PatternLabel p2(*pl);

     if (strcmp(p2.Name(), pl->Name()) != 0) return 1;
     if (p2.Offset() != pl->Offset())        return 1;
     if (p2.Type()   != pl->Type())          return 1;
     if (p2.Offset() != 10)                  return 1;
     if (p2.Type() & VL_PATTERN)             return 1;

     delete pl;

     chmap = p2.GetAtChannelMap(1);
     if (!chmap)                             return 1;
     if (chmap->NumPins() != 2)              return 1;

     chmap = p2.GetAtChannelMap(3);
     if (!chmap)                             return 1;
     if (chmap->NumPins() != 1)              return 1;
     if ((chmap->FirstPin())->Value() != 18) return 1;
    
     chmap = p2.GetAtChannelMap(4);
     if (!chmap)                             return 1;
     if (chmap->NumPins() != 1)              return 1;
     if ((chmap->FirstPin())->Value() != 19) return 1;

     return 0;
}

#endif
