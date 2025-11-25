#ifndef __SourceFile_h__
#define __SourceFile_h__

#include "PatternDll.h"
#include "MsgList.h"
#include "msd/Core/Include/ClassUtilsDLL.h"
#include "msd/Core/Include/Version.h"
#include "msd/Core/Include/port.h"
#include "Dlink.h"
#include <string>

#if defined(NEW_BUILD)
#include <iostream>
using namespace std;
#else
#ifdef WS6
#include <iostream>
using std::string;
#else
using namespace std;
#endif

#endif



typedef union
{
     string        *cString;
     const char    *buf;
} SourceLineData;

class PatternExport SourceLine : public Dlink
{
 public:

     SourceLine(const char     *line,
		unsigned int   lineNum,
		bool            externalMem = 0);

     SourceLine() { Init(); }

     ~SourceLine();

     const char    *Line    (void) const;
     unsigned int  LineNum (void) const;

     bool           IsEmpty (void) const;

 protected:

     void Init(void) { m_lineNum = 0; 
     m_externalMem = 0;
     }

     SourceLineData m_line;
     unsigned int  m_lineNum;
     bool           m_externalMem;
};

class PatternExport CommentLine : public SourceLine
{
 public:

     CommentLine(const char     *line,
		 unsigned int   lineNum,
		 bool            externalMem = 0);

     // load from binary file;
     CommentLine(istream               *in,
		 MsgList               *ml);

     ~CommentLine();

 private:

     void Init(void) { }
};


class PatternExport CommentBlock
{
 public:

     CommentBlock();
     ~CommentBlock();

     // save to file;
     void               WriteBinary    (ostream      *out) const;

#ifdef TEST_SourceFile
     // use this method to create new comments - i.e. during translation
     const CommentLine *InsertComment(char        *line,
				      unsigned int lineNum);
#endif

     // use this method to add (append comments) i.e. during parsing
     const CommentLine *AddCommentLine(char        *line,
				       unsigned int lineNum,
				       bool         externalMem = 0);

     
 private:

     const CommentLine *AddCommentLine(CommentLine   *cl);

 private:
     
     void Init(void)
	  {
	       m_commentLines     = (CommentLine *)0;
	       m_lastCommentLine  = (CommentLine *)0;
	       m_curCommentLine   = (CommentLine *)0;
	       m_cLines           = 0;
	       m_readComments     = 0;

	  }

     CommentLine    *m_commentLines;
     CommentLine    *m_lastCommentLine;
     CommentLine    *m_curCommentLine;
     uint32_t        m_cLines;
     unsigned int  m_readComments;
};

class PatternExport SourceFile : public Dlink
{
 public:

     SourceFile ();
     SourceFile (const char *fileName,
		 MsgList    *ml);
     SourceFile (char       *data,
		 MsgList    *ml,
		 bool        extMem = 1);

     ~SourceFile();

     const char       *FileName         (void) const;

#ifdef TEST_SourceFile
     unsigned int     NumSourceLines   (void) const;

     const SourceLine *FirstSourceLine  (void);
#endif
     const SourceLine *CurSourceLine    (void);
     const SourceLine *NextSourceLine   (void);

     unsigned int     CurSourceLineNum (void) const;
     unsigned int     LastSourceLineNum(void) const;

     const SourceLine *AddSourceLine(char        *line,
				     unsigned int lineNum,
				     bool         externalMem = 0);
     //

     CommentBlock     *GetCommentBlock   (void) const
	  { return m_commentBlock; }
     const CommentLine *AddCommentLine(char        *line,
				       unsigned int lineNum,
				       bool         externalMem = 0)
	  { return m_commentBlock->AddCommentLine(line, lineNum, externalMem); }

 private:

     const SourceLine *AddSourceLine(SourceLine   *sl);

 private:

     void Init(void) 
	  { 
	       m_sourceLines = (SourceLine *)0;
	       m_lastLine    = (SourceLine *)0;
	       m_curLine     = (SourceLine *)0;
	       m_lines       = 0;
	       m_read        = 0;

	       m_commentBlock = new CommentBlock();

	       m_buffer      = (char *)0;
	       m_extMem      = 0;
	  }

     string         m_fileName;

     SourceLine    *m_sourceLines;
     SourceLine    *m_lastLine;
     SourceLine    *m_curLine;
     unsigned int  m_lines;
     unsigned int  m_read;

     CommentBlock  *m_commentBlock;

     char          *m_buffer;
     bool           m_extMem;
};

class PatternExport BinaryFile
{
 public:
#ifdef TEST_SourceFile
     static void  Write32BitLong(ostream *out, uint32_t *value);
#endif // TEST_SourceFile
     static bool  Read32BitLong (istream *in,  uint32_t *value);
};


#define AddMsgType(msg)               \
        switch(msg.Type())            \
        {                             \
        case MSG_WARNING:             \
        {                             \
            msg -= "Warning: ";       \
            break;                    \
        }                             \
        case MSG_ERROR:               \
        {                             \
            msg -= "Error: ";         \
            break;                    \
        }                             \
        case MSG_FATAL:               \
        {                             \
            msg -= "Fatal: ";         \
            break;                    \
        }                             \
        default:                      \
        {                             \
            break;                    \
        }                             \
        }                             \


// add fileinfo to error or warning msgs;
#define AddFileInfo(msg, sf, sl) \
        if (sl && sl->LineNum())      \
        {                             \
            msg -= "' ";              \
            msg -= sl->LineNum();     \
            msg -= "line: '";         \
        }                             \
        if (sf && sf->FileName() &&   \
                *(sf->FileName()))    \
        {                             \
            msg -= "' ";              \
            msg -= sf->FileName();    \
            msg -= "file: '";         \
        }                             \
        AddMsgType(msg);              \


// add line number and file name when sl is not known
#define AddSLineInfo(msg, sf, sl) \
        if (sl > 0)                   \
        {                             \
            msg -= "' ";              \
            msg -= (int)sl;           \
            msg -= "line: '";         \
        }                             \
        if (sf && sf->FileName() &&   \
                *(sf->FileName()))    \
        {                             \
            msg -= "' ";              \
            msg -= sf->FileName();    \
            msg -= "file: '";         \
        }                             \
        AddMsgType(msg);              \


#endif


