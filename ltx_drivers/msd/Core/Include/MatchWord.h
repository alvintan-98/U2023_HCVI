#ifndef __MatchWord_h__
#define __MatchWord_h__

#include "PatternDll.h"

class PatternExport MatchWord
{

 public:

     // moved char *line to first char past match
     // ignores case and spaces in match line and words
     // returns true if match, if flase, line is not moved
     static bool IgnoreCaseAndSpace(char **line, const char *words);

};

#endif
