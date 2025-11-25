#include "MatchWord.h"

#include <ctype.h>
#include <assert.h>

//using namespace std;

bool 
MatchWord::IgnoreCaseAndSpace(char **line, const char *words)
{
     assert(line);
     assert(words);

     char *s = *line;

     while(*s && *words)
     {
	  if (isspace(*s) && isspace(*words))
	  {
	       while(isspace(*s))     s++;
	       while(isspace(*words)) words++;
	  }

	  if (toupper(*s) != toupper(*words))
	  {
	       break;
	  }
	  s++;
	  words++;
     }

     if (*words == '\0' && (*s == '\0' || isspace(*s) || !isalnum(*s)))
     {
	  *line = s;
	  return true;
     }

     return false;
}

#ifdef TEST_MatchWord

int
main(char **argv, int argc)
{
     char *line1 = "this is a test";
     char *line2 = "ThIS\t\tis\t\ta\t test A ";
     char *line3 = "this is a Testing";
     char *line4 = "this is a Teasi";

     char *match = "THIS IS A TEST";

     if (!MatchWord::IgnoreCaseAndSpace(&line1, match)) return 1;
     if (*line1 != '\0') return 2;

     if (!MatchWord::IgnoreCaseAndSpace(&line2, match)) return 3;
     if (*(line2+1) != 'A') return 4;

     if ( MatchWord::IgnoreCaseAndSpace(&line3, match)) return 5;
     if (*line3 != 't') return 6;

     if ( MatchWord::IgnoreCaseAndSpace(&line4, match)) return 7;
     if (*line3 != 't') return 8;

     return 0;
}

#endif
		
