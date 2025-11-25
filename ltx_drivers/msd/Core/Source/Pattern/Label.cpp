#include "Label.h"
#include <assert.h>
#include <ctype.h>
#include <string>

#include <cstring>


// copy;
Label::Label(const Label &l) : Dlink()
{
     Init();

     *this = l;
}

// Parse [ \t]* (A-Za-z) [A-Za-z0-9_]* ;
Label::Label(char            **line, 
             MsgList          *ml,
             const SourceFile *sf,
             const SourceLine *sl,
	     const bool        allowDash)
{
     Init();

     assert(line && *line);
     assert(ml);

     char *s;

     s = *line;
     while(*s && isspace(*s)) s++;

     // name is a special type of name '-' only
     if (allowDash && *s == '-')
     {
	  m_name = *s++;
	  *line = s;
	  return;
     }

     if (isalpha(*s))
     {
	  m_name = *s++;
	  while(*s && (isalnum(*s) || *s == '_')) m_name += *s++;
	  *line = s;
     }
     else
     {
	  NewErrorMsg(msg, "label - ");
	  AddFileInfo(msg, sf, sl);
	  msg += "expected letter";
	  if (*s)
	  {
	       msg += " not '";
	       msg += *s;
	       msg += "'";
	  }
	  msg += " labels must start with a letter";
	  ml->AddMsg(msg);
	  *line = s;
     }
}

// construct from binary image;
// can throw cFileException;
Label::Label(istream  *in,
             MsgList *ml)
{
     Init();

     assert(in);
     assert(ml);

     uint32_t nameSize = 0;
     try
     {
	  if (!BinaryFile::Read32BitLong(in, &nameSize))
	  {
	       nameSize = 0;

	       NewErrorMsg(msg, "label - ");
	       AddMsgType(msg);
	       msg += "unable to read label size - setting label size to zero";
	       ml->AddMsg(msg);
	  }

	  if (nameSize > 256)
	  {
	       NewErrorMsg(msg, "label - ");
	       AddMsgType(msg);
	       msg += "invalid label size - setting label size to zero";
	       ml->AddMsg(msg);
	       nameSize = 0;
	  }

	  if (nameSize)
	  {
	       char *s = new char[nameSize+1];
	       memset(s, 0, nameSize+1);
	       in->read(s, nameSize);
	       if (in->gcount() != int(nameSize))
	       {
		    NewErrorMsg(msg, "label - ");
		    AddMsgType(msg);
		    msg += "unable to read label name";
		    ml->AddMsg(msg);
		    memset(s, 0, nameSize+1);
	       }
	       m_name = s;
	       delete[] s;
	  }
     }
     catch (...)
     {
	  throw;
     }

}

Label::Label(const char *name)
{
     Init();
     m_name = name;
}

unsigned int 
Label::IsLabel(const char *s)
{
     unsigned int i = 0;

     if (s && isalpha(*s))
     {
	  while(*s && (isalnum(*s) || *s == '_')) i++, s++;
     }
     return i;
}

bool 
Label::SameLabel (const Label &l2) const
{
     return (_stricmp(m_name.c_str(), l2.m_name.c_str()) == 0) ? 1 : 0;
}

bool 
Label::SameLabel (const char  *l2) const
{
     return (l2 && _stricmp(m_name.c_str(), l2) == 0) ? 1 : 0;
}

// case insensitive comparision;
bool 
Label::operator==(const Label &l2) const
{
     return (SameLabel(l2)) ? 1 : 0;
}

bool 
Label::operator==(const char  *l2) const
{
     return (SameLabel(l2)) ? 1 : 0;
}

bool 
Label::operator!=(const Label &l2) const
{
     return (*this == l2) ? 0 : 1;
}

bool 
Label::operator!=(const char  *l2) const
{
     return (*this == l2) ? 0 : 1;
}

const Label &
Label::operator=(const char    *l)
{
     m_name = l;
     return *this;
}

const Label &
Label::operator=(const Label &l)
{
     m_name = l.m_name
	  ;
     return *this;
}


#ifdef TEST_Label

int
main(int argc, char **argv)
{
     char *line1 = "label1:";
     char *line2 = " label1 ";

     MsgList ml;

     Label l1(&line1, &ml);
     Label l2(&line2, &ml);

     if (ml.NumMsgs() != 0)        return 1;
     if (l1           != l2)       return 1;
     if (l1           != "LABEL1") return 1;

     Label *l = new Label(l1);
     if (*l           != "LABEL1") return 1;

     char *fileName  = "Label.dat";
     char *asciiFile = "Label.txt";

     ofstream bout(fileName, ios::out | ios::binary);

     if (!bout)
     {
	  cout << "File '" << fileName << "' could not be opened\n";
	  return 1;
     }

     l->WriteBinary(&bout);
     bout.close();
     delete l;

     ifstream bin(fileName, ios::in | ios::binary);
     if (!bin)
     {
	  cout << "File '" << fileName << "' could not be opened\n";
	  return 1;
     }

     l = new Label(&bin, &ml);
     bin.close();
     if (*l           != "LABEL1") return 1;

     ofstream aout(asciiFile, ios::out | ios::binary);
     if (!aout)
     {
	  cout << "File '" << asciiFile << "' could not be opened\n";
	  return 1;
     }

     l->WriteASCII(&aout);
     aout.close();
     delete l;

     return 0;
}

#endif

