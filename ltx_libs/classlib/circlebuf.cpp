////////////////////////////////////////////////////////////////////////
// circlebuf.cxx - implementation of class 'circlebuf'
////////////////////////////////////////////////////////////////////////
// Revision History
//
// 95-11-02  jfs  Fixed printf formats to quiet compiler warnings for
//                   SPR 7725.
// 95-04-07  jfs  Created.
////////////////////////////////////////////////////////////////////////

#include <string.h>
#include <stdio.h>
#include "include/circlebuf.hxx"


//fct///////////////////////////////////////////////////////////////////
// append - method which adds text to the circular buffer
////////////////////////////////////////////////////////////////////////
VOID CIRCLEBUF::append (TEXT *str)
{
  INT l = strlen (str);

  if (l > bufsz)
// skip the leading characters, which would be overwritten anyway
      {
      strcpy (buf, str + (l - bufsz + 1));
      g = buf;
      p = e - 1;
      }
  else if (l > 0)
      {
      while (*str)
          {
          *p++ = *str++;
          if (p == e) p = buf;
          if (p == g) g++;
          if (g == e) g = buf;
          }
      }
  return;
}

//fct///////////////////////////////////////////////////////////////////
// get - method which returns some or all of the text in the buffer.
////////////////////////////////////////////////////////////////////////
TEXT * CIRCLEBUF::get (TEXT *obuf, INT sz)
{
    TEXT *s, *d = obuf;

    if ((sz == 0) || (sz > len ()))
      {
        sz = len ();
      }
    if (d == NULL)
        d = (TEXT *) new TEXT[sz+1];
    if (!d) return NULL; // failure of new

    s = d;
    while (sz)
        {
        *d++ = *g++;
        if (g == e) g = buf;
        if (g == p) break;
        }
    *d = '\0';
    return (s);
}

