// Mark Error Line for display
// rrvt 11/6/03


#include <MarkErrorLine.hxx>
#include <mtplib/evx_typedefs.hxx>
#include <stdio.h>


// Local Functions
#if defined(SHIRLEY_STANDALONE_TESTING)
typedef char unsigned8;
#endif

static const unsigned8* findEol(const char* p, const char* endLine);




// Copies Line into stg such that one line surrounds the token that begins at tokenStart.
// Places an up-arrow ('^') character in mark at the same position as tokenStart.

void MarkErrorLine::msgStgs(const char* Line, const char* endLine,
			    const char* tokenStart)
{
  const unsigned8* line  = (const unsigned8*) Line;
  const unsigned8* eolP  = findEol(tokenStart, endLine);
  char*            p;
  char*            endStg = stg + sizeof(stg) - 5;
  char*            endMrk = mrk + sizeof(mrk) - 5;
  const unsigned8* q;
  const unsigned8* startTok = (const unsigned8*) tokenStart;
  unsigned8        ch;

  if (!Line || !endLine || !tokenStart) {
    stg[0] = 0;
    mrk[0] = 0;
    return;
  }

  for (q = (const unsigned8*) tokenStart - 1; q >= line && *q != '\n'; q--)
    continue;

  q++;

  for (p = stg; q < eolP && p < endStg; q++) {

    ch = *q;

    if (ch <  ' ') {
      if (ch != '\n' && ch != '\t') {
	ch += '@';
	*p++ = '^';
      }
    }
    else if (ch >= 127 && p < endStg - 4) {
      sprintf(p, "\\%3o", ch);
      p += 4;
      continue;
    }

    if (p < endStg) *p++ = ch;   
  }
   
  for (p--; p >= stg; p--)
    if (*p > ' ')
      break;

  p++;
  *p = 0;

  for (p = mrk, q = line; q < startTok && p < endMrk; q++) {

    ch = *q;

    if (ch == '\n') {
      p = mrk;
      continue;
    }

    if (ch <  ' ') {
      if (ch != '\t')
	*p++ = ' ';
    }
    else if (ch >= 127 && p < endMrk - 4) {
      sprintf(p, "    ");
      p += 4;
      continue;
    }

    if (p < endMrk)
      *p++ = ch == '\t' ? ch : ' ';
  }

  *p++ = '^';
  *p = 0;
}


static const unsigned8* findEol(const char* p, const char* endLine)
{
  if (!p)
    return 0;

  for (; p < endLine; p++)
    if (*p == '\n')
      return (unsigned8*) p;

  return (unsigned8*) endLine;
}

