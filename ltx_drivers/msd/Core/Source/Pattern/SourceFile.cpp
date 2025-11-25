#include "SourceFile.h"
#include <string>
#include <assert.h>
#include <time.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <iostream>
#include <fstream>
#include <cstring>


SourceLine::SourceLine(const char     *line,
                       unsigned int   lineNum,
		       bool            externalMem)
{
     assert(line);
     assert(lineNum);
    
     Init();

     if (externalMem)
     {
	  m_line.buf = line;
     }
     else
     {
	  m_line.cString = new string(line);
     }
     m_lineNum     = lineNum;
     m_externalMem = externalMem;
}

SourceLine::~SourceLine()
{
     if (!m_externalMem && m_line.cString)
     {
	  delete m_line.cString;
	  m_line.cString = (string *)0;
     }
}

const char    *
SourceLine::Line    (void) const
{
     if (m_externalMem)
     {
	  return m_line.buf;
     }
     else if (m_line.cString)
     {
	  return m_line.cString->c_str();
     }
     return (const char *)0;
}

unsigned int  
SourceLine::LineNum (void) const
{
     return m_lineNum;
}

bool
SourceLine::IsEmpty (void) const
{
     if (m_externalMem)
     {
	  return (m_line.buf && *m_line.buf) ? 0 : 1;
     }
     return (m_line.cString && !m_line.cString->empty()) ? 0 : 1;
}
///

CommentLine::CommentLine(const char     *line,
			 unsigned int   lineNum,
			 bool            externalMem)
     : SourceLine(line, lineNum, externalMem)
{
     Init();
}

// load from binary file;
CommentLine::CommentLine(istream               *in,
			 MsgList               *ml)
{
     Init();

     assert(in);
     assert(ml);

     uint32_t lineNum;
     uint32_t n;

     try
     {
	  if (!BinaryFile::Read32BitLong(in, &lineNum))
	  {
	       lineNum = 0;

	       NewErrorMsg(msg, "comment - ");
	       AddMsgType(msg);
	       msg += "unable to read comment line number - setting line number to zero";
	       ml->AddMsg(msg);
	  }

	  if (!BinaryFile::Read32BitLong(in, &n))
	  {
	       n = 0;

	       NewErrorMsg(msg, "comment - ");
	       AddMsgType(msg);
	       msg += "unable to read comment size - setting comment size to zero";
	       ml->AddMsg(msg);
	  }

	  if (n)
	  {
	       char *s = new char[n+1];
	       memset(s, 0, n+1);
	       in->read(s, n);
	       if (in->gcount() != (signed int)n)
	       {
		    NewErrorMsg(msg, "comment - ");
		    AddMsgType(msg);
		    msg += "unable to read comment";
		    ml->AddMsg(msg);
		    memset(s, 0, n+1);
	       }

	       m_line.cString = new string(s);
	       delete s;

	       m_externalMem = 0;
	  }

	  m_lineNum = lineNum;
     }
     catch (...)
     {
	  throw;
     }
}

CommentLine::~CommentLine()
{
}


///

CommentBlock::CommentBlock()
{
     Init();
}

CommentBlock::~CommentBlock()
{
     CommentLine *cl = m_commentLines;
     while(cl)
     {
	  CommentLine *n = (CommentLine *)cl->Next();
	  delete cl;
	  cl = n;
     }
     m_commentLines = m_lastCommentLine = m_curCommentLine = (CommentLine *)0;
     m_cLines             = 0;
     m_readComments       = 0;
}
#ifdef TEST_SourceFile
void          
CommentBlock::WriteBinary    (ostream      *out) const
{
     assert(out);

     try
     {
	  uint32_t n = m_cLines;

	  BinaryFile::Write32BitLong(out, &n);
	  const CommentLine *cl = m_commentLines;
	  while(cl && n)
	  {
	       cl->WriteBinary(out);
	       cl = (CommentLine *)cl->Next();
	       n--;
	  }
     }
     catch (...)
     {
	  throw;
     }
}
#endif

///
const CommentLine *
CommentBlock::AddCommentLine(char        *line,
			     unsigned int lineNum,
			     bool         externalMem)
{
     CommentLine *cl = new CommentLine(line, lineNum, externalMem);
#if 0
     if (cl->IsEmpty())
     {
	  delete cl;
	  return (CommentLine *)0;
     }
#endif
     return AddCommentLine(cl);
}
#ifdef TEST_SourceFile
// insert a comment at the specified line number
const CommentLine *
CommentBlock::InsertComment(char *line,
			    unsigned int lineNum)
{
     assert(line);

     CommentLine *cl = new CommentLine(line, lineNum);

     // try to start the search from where we last were for speed
     if (!m_curCommentLine)
	  m_curCommentLine = m_commentLines;

     CommentLine *fcl = m_curCommentLine;
     
     // if we have nothing to search - add it
     // and then set the search marker

     if (!fcl)
     {
	  m_curCommentLine = (CommentLine *)AddCommentLine(cl);
	  return m_curCommentLine;
     }

     // if the cur line number is <= new line number - search forward

     bool forwards = (fcl->LineNum() <= lineNum) ? 1 : 0;

     if (forwards)
     {
	  while(fcl)
	  {
	       CommentLine *nfcl = (CommentLine *)fcl->Next();
	       if (nfcl)
	       {
		    // keep looking until the next one
		    if (nfcl->LineNum() <= lineNum) fcl = nfcl;
		    else
		    {
			 fcl->Add((Dlink *)cl, DLINK_ADD_AFTER_THIS);
			 m_curCommentLine = cl;
			 m_cLines++;
			 return m_curCommentLine;
		    }
	       }
	       // add to the end
	       else
	       {
		    m_curCommentLine = (CommentLine *)AddCommentLine(cl);
		    return m_curCommentLine;
	       }
	  }
     }
     else
     {
	  while(fcl)
	  {
	       CommentLine *pfcl = (CommentLine *)fcl->Prev();
	       if (pfcl)
	       {
		    // while cur > new - keep seaching backwards
		    if (pfcl->LineNum() > lineNum) fcl = pfcl;
		    else
		    {
			 // add before this - set search marker
			 fcl->Add((Dlink *)cl, DLINK_ADD_BEFORE_THIS);
			 m_curCommentLine = cl;
			 m_cLines++;
			 return m_curCommentLine;
		    }
	       }
	       else
	       {
		    // nothing else in back of us
		    // add as the first comment
		    fcl->Add((Dlink *)cl, DLINK_ADD_BEFORE_THIS);
		    m_commentLines = m_curCommentLine = cl;
		    m_cLines++;
		    return m_curCommentLine;
	       }
	  }
     }
     return m_curCommentLine;
}
#endif

const CommentLine *
CommentBlock::AddCommentLine(CommentLine   *cl)
{
     if (m_lastCommentLine)
     {
	  m_lastCommentLine->Add((Dlink *)cl, DLINK_ADD_AFTER_THIS);
	  m_lastCommentLine = cl;
	  m_cLines++;
     }
     else
     {
	  m_commentLines = m_lastCommentLine = cl;
	  m_cLines = 1;
     }
     return cl;
}

///

SourceFile::SourceFile ()
{
     Init();
}

SourceFile::SourceFile (const char *fileName,
                        MsgList    *ml)
{
     assert(fileName);
     assert(ml);

     Init();

     const SourceLine  *sl = (const SourceLine  *)0;

     m_fileName = fileName;

     unsigned int  lineNum = 0;

#ifdef WIN32
     struct _stat sbuf;
     if (_stat(fileName, &sbuf) < 0)
#else
     struct stat sbuf;
     if (stat(fileName, &sbuf) < 0)
#endif
     {
	  NewErrorMsg(msg, "file error: ");
	  if (*fileName)
	  {
	       msg += " '";
	       msg += fileName;
	       msg += "'";
	  }
	  msg += "unable to get file size";
	  ml->AddMsg(msg);
	  return;
     }

     unsigned int n = sbuf.st_size;

     ifstream is(fileName, ios::in | ios::binary);
    
     if (!is)
     {
	  NewErrorMsg(msg, "file open error: ");
	  SourceFile *_this = this; // cheating GCC compiler to avoid nonnull comparison
	  AddFileInfo(msg, _this, sl);
	  ml->AddMsg(msg);
	  return;
     }

     string line;
    
     m_buffer = new char[n+1];

     is.read(m_buffer, n);
     is.close();

     char *s = m_buffer;
     s[n] = '\0';

     char *t = s;
     char *c = 0;

     while(*t)
     {
	  c = 0;
	  while(*t && *t != ';' && *t != '\r' && *t != '\n') t++;

	  if (*t == ';')
	  {
	       *t++ = '\0';
	       c = t;
	       while(*t && *t != '\r' && *t != '\n') t++;
	  }
	  if (*t == '\r')
	  {
	       *t++ = '\0';
	  }
	  if (*t == '\n') 
	  {
	       *t++ = '\0';
	       lineNum++;
	  }

	  if (c)
	  {
	       if (!lineNum) lineNum=1;
	       AddCommentLine(c, lineNum, 1);
	  }

	  if (*s)
	  {
	       while(*s && isspace(*s)) s++;
	       if (*s)
	       {
		    if (!lineNum) lineNum=1;
		    AddSourceLine(s, lineNum, 1);
	       }
	  }
	  s = t;
     }
}

SourceFile::SourceFile (char       *data,
                        MsgList    *ml,
			bool        extMem)
{
     assert(data);
     assert(ml);

     Init();

     unsigned int n = strlen(data);

     if (extMem)
     {
	  m_extMem = true;
	  m_buffer = data;
     }
     else
     {
	  m_extMem = false;
	  m_buffer = new char[n+1];
	  memcpy(m_buffer, data, n);
	  m_buffer[n] = '\0';
     }

     unsigned int  lineNum = 0;
    
     char *s = m_buffer;
     char *t = s;
     char *c = 0;

     while(*t)
     {
	  c = 0;
	  while(*t && *t != ';' && *t != '\r' && *t != '\n') t++;

	  if (*t == ';')
	  {
	       *t++ = '\0';
	       c = t;
	       while(*t && *t != '\r' && *t != '\n') t++;
	  }
	  if (*t == '\r')
	  {
	       *t++ = '\0';
	  }
	  if (*t == '\n') 
	  {
	       *t++ = '\0';
	       lineNum++;
	  }

	  if (c)
	  {
	       if (!lineNum) lineNum=1;
	       AddCommentLine(c, lineNum, 1);
	  }

	  if (*s)
	  {
	       while(*s && isspace(*s)) s++;
	       if (*s)
	       {
		    if (!lineNum) lineNum=1;
		    AddSourceLine(s, lineNum, 1);
	       }
	  }
	  s = t;
     }
}


SourceFile::~SourceFile()
{
     SourceLine *sl = m_sourceLines;
     while(sl)
     {
	  SourceLine *n = (SourceLine *)sl->Next();
	  delete sl;
	  sl = n;
     }
     m_sourceLines = m_lastLine = m_curLine = (SourceLine *)0;
     m_lines       = 0;
     m_read        = 0;

     delete m_commentBlock;
     m_commentBlock = (CommentBlock *)0;

     if (m_buffer != (char *)0 && !m_extMem)
     {
	  delete m_buffer;
     }
     m_buffer = (char *)0;
     m_extMem = false;
}

const char       *
SourceFile::FileName         (void) const
{
     return m_fileName.c_str();
}

///
#ifdef TEST_SourceFile
unsigned int     
SourceFile::NumSourceLines   (void) const
{
     return m_lines;
}

const SourceLine *
SourceFile::FirstSourceLine  (void)
{
     m_curLine = m_sourceLines;
     m_read++;
     return m_curLine;
}
#endif

const SourceLine *
SourceFile::CurSourceLine    (void)
{
     if (!m_curLine && !m_read)
     {
	  m_curLine = m_sourceLines;
	  m_read++;
     }
     return m_curLine;
}

const SourceLine *
SourceFile::NextSourceLine   (void)
{
     if (m_curLine)
     {
	  m_curLine = (SourceLine *)m_curLine->Next();
     }
     else
     {
	  m_curLine = m_sourceLines;
     }
     m_read++;
     return m_curLine;
}

unsigned int     
SourceFile::CurSourceLineNum (void) const
{
     if (m_curLine)
     {
	  return m_curLine->LineNum();
     }
     return 0;
}

unsigned int     
SourceFile::LastSourceLineNum(void) const
{
     if (m_lastLine)
     {
	  return m_lastLine->LineNum();
     }
     return 0;
}

const SourceLine *
SourceFile::AddSourceLine(char        *line,
                          unsigned int lineNum,
			  bool         externalMem)
{
     SourceLine *sl = new SourceLine(line, lineNum, externalMem);
     if (sl->IsEmpty())
     {
	  delete sl;
	  return (SourceLine *)0;
     }
     return AddSourceLine(sl);
}

const SourceLine *
SourceFile::AddSourceLine(SourceLine   *sl)
{
     if (m_lastLine)
     {
	  m_lastLine->Add((Dlink *)sl, DLINK_ADD_AFTER_THIS);
	  m_lastLine = sl;
	  m_lines++;
     }
     else
     {
	  m_sourceLines = m_lastLine = sl;
	  m_lines = 1;
     }
     return sl;
}

///

#ifdef TEST_SourceFile
void          
BinaryFile::Write32BitLong(ostream *out, uint32_t *value)
{
     assert(out);
     assert(value);

     // may not be byte aligned!!
     uint32_t tmp;
     memcpy((char *)&tmp, (const char *)value, 4);

#if !defined(i386) && !defined(WIN32) && !defined(__linux__)
     BinaryFile::Swab32BitLong(&tmp);
#endif
     out->write((char *)&tmp, 4);
}
#endif // TEST_SourceFile

bool
BinaryFile::Read32BitLong (istream *in, uint32_t *value)
{
     assert(in);
     assert(value);

     // may not be byte aligned!!
     memset((char *)value, '\0', 4);

     in->read((char *)value, 4);
     if (in->gcount() == 4)
     {
#if !defined(i386) && !defined(WIN32) && !defined(__linux__)
	  BinaryFile::Swab32BitLong(value);
#endif	
	  return 1;
     }
     memset((char *)value, '\0', 4);
     return 0;
}


#ifdef TEST_SourceFile

int
main(int argc, char **argv)
{

     const char *fileLines = 
	  "\n"
	  "\r\n"
	  ".extern foo           \n"
	  "                      \n"
	  "; this is blank line  \n"
	  ".chmap Data = { 1..8 }\r\n"
	  ".pattern   pat1\n"
	  "           Data\n"
	  " foo: halt 1 ; send all ones on the data lines and halt\n";

     const char *fileName = "SourceFile.txt";

     if (argc > 1)
     {
	  fileName = argv[1];

	  fprintf(stderr, 
		  "loading '%s'\n",
		  fileName);

	  MsgList ml;
	  SourceFile sf(fileName, &ml);

	  fprintf(stderr, 
		  "loaded '%s'\n",
		  fileName);

	  fprintf(stderr,
		  "%lu lines",
		  sf.NumSourceLines());

	  fprintf(stderr,
		  "%lu comment lines",
		  sf.NumCommentLines());
	  return 0;
     }

     ofstream aout(fileName, ios::out | ios::binary);
     aout << fileLines;
     aout.close();

     MsgList ml;
     SourceFile sf(fileName, &ml);

     if (ml.NumMsgs() != 0) return 1;
     if (sf.NumSourceLines() != 5) return 1;
     if (sf.NumCommentLines() != 2) return 1;


     const SourceLine *sl = sf.FirstSourceLine();
     if (!sl) return 1;
     if (sl->LineNum() != sf.CurSourceLineNum()) return 1;
     if (sl->LineNum() != 3) return 1;

     sl = sf.NextSourceLine();
     if (!sl) return 1;
     if (sl->LineNum() != sf.CurSourceLineNum()) return 1;
     if (sl->LineNum() != 6) return 1;

     sl = sf.NextSourceLine();
     if (!sl) return 1;
     if (sl->LineNum() != sf.CurSourceLineNum()) return 1;
     if (sl->LineNum() != 7) return 1;

     sl = sf.NextSourceLine();
     if (!sl) return 1;
     if (sl->LineNum() != sf.CurSourceLineNum()) return 1;
     if (sl->LineNum() != 8) return 1;
    
     sl = sf.NextSourceLine();
     if (!sl) return 1;
     if (sl->LineNum() != sf.CurSourceLineNum()) return 1;
     if (sl->LineNum() != 9) return 1;

     sl = sf.NextSourceLine();
     if (sl) return 1;
    
     const CommentLine *cl = sf.FirstCommentLine();
     if (!cl) return 1;
     if (cl->LineNum() != sf.CurCommentLineNum()) return 1;
     if (cl->LineNum() != 5) return 1;
    
     cl = sf.NextCommentLine();
     if (!cl) return 1;
     if (cl->LineNum() != sf.CurCommentLineNum()) return 1;
     if (cl->LineNum() != 9) return 1;
    
     ofstream os(fileName, ios::out | ios::binary);
     if (!os)
     {
	  cout << "File '" << fileName << "' could not be opened\n";
	  return 1;
     }

     CommentBlock *cb = sf.GetCommentBlock();
     cb->WriteBinary(&os);
     os.close();

     ifstream in(fileName, ios::in | ios::binary);
     cb = new CommentBlock(&in, &ml);
     in.close();

     cl = cb->FirstCommentLine();
     if (!cl) return 1;
     if (cl->LineNum() != cb->CurCommentLineNum()) return 1;
     if (cl->LineNum() != 5) return 1;
    
     cl = cb->NextCommentLine();
     if (!cl) return 1;
     if (cl->LineNum() != cb->CurCommentLineNum()) return 1;
     if (cl->LineNum() != 9) return 1;
    

     if (ml.NumMsgs() != 0) return 1;


     CommentBlock tmp;
     tmp.InsertComment(" 10", 10);
     tmp.InsertComment(" 11", 11);
     tmp.InsertComment(" 12", 12);
     tmp.InsertComment(" 13", 13);
     tmp.InsertComment(" 1",   1);
     tmp.InsertComment(" 9",   9);
     tmp.InsertComment(" 1A",  1);
     tmp.InsertComment(" 1B",  1);
     tmp.InsertComment(" 1C",  1);
     tmp.InsertComment(" 10A", 10);
     tmp.InsertComment(" 10B", 10);
     tmp.InsertComment(" 10C", 10);
     tmp.InsertComment(" 12A", 12);
     tmp.InsertComment(" 12B", 12);
     tmp.InsertComment(" 12C", 12);
     tmp.InsertComment(" 13A", 13);
     tmp.InsertComment(" 13B", 13);
     tmp.InsertComment(" 13C", 13);

     cl = tmp.FirstCommentLine();
     while(cl)
     {
	  cl->WriteASCII(&cout);
	  cl = (CommentLine *)cl->Next();
     }

     return 0;
}

#endif
