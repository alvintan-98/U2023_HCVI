////////////////////////////////////////////////////////////////////////
// test_circlebuf.cxx - implementation of module 'test_circlebuf'
////////////////////////////////////////////////////////////////////////
// Revision History
//
// 95-04-11  jfs  Created.
////////////////////////////////////////////////////////////////////////

#include <util/ltx_trans_path.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "include/ltx_std.h"
#include "include/circlebuf.hxx"

static TEXT *msg = {"Now is the time for all good men" };
static TEXT *msg1 = {"Now is the" };
static TEXT *msg2 = {" time for all " };
static TEXT *msg3 = {"good men" };
static CIRCLEBUF cb (strlen (msg), YES);

int main (int, char **)
{
    TEXT obuf[128], *p1, *p2;

    INT msglen = strlen (msg);
    INT l;

    if (!cb.empty ())
      {
        printf ("empty failed before append.\n");
        exit(1);
      }
    if (cb.len ()!= 0)
      {
        printf ("len failed before append.\n");
        exit(1);
      }
    p1 = cb.get (obuf);
    if (p1 != obuf)
      {
        printf ("get failed to return buffer pointer before append.\n");
        exit (1);
      }
    p1 = cb.getln (obuf);
    if (p1 != obuf)
      {
        printf ("getln failed to return buffer pointer before append.\n");
        exit (1);
      }
    cb.append (msg);
    if (cb.len() != msglen)
      {
        printf ("len reads %d; should be %d\n", cb.len(), msglen);
        exit (1);
      }
    if (cb.empty ())
      {
        printf ("empty failed after append.\n");
        exit(1);
      }
    p1 = cb.get (obuf); // Clears the buffer (Read all)
    if (p1 != obuf)
      {
        printf ("get failed to return buffer address.\n");
        exit(1);
      }
    if ((l = strlen (obuf)) != msglen)
      {
        printf ("get failed to return correct message after append:\n");
        printf ("sent \"%s\": got \"%s\"\n", msg, p1);
        exit(1);
      }
    if (strcmp (p1, msg))
      {
        printf ("Error: get using new buffer failed:\n");
        printf ("sent \"%s\": got \"%s\"\n", msg, p1);
        exit(1);
      }
    if (!cb.empty ())
      {
        printf ("empty failed after reading all text.\n");
        exit(1);
      }
    if (cb.len () != 0)
      {
        printf ("len failed after reading all text.\n");
        exit(1);
      }

    cb.append (msg1);
    cb.append (msg2);
    cb.append (msg3);
    if (cb.len () != msglen)
      {
        printf ("len failed after three appends. Got %d: should be %d\n", 
                cb.len (), msglen);
        exit(1);
      }

    if (strcmp (p1 = cb.get (NULL), msg))
      {
        printf ("get failed.\n");
        printf ("sent \"%s%s%s\": got \"%s\"\n", msg1, msg2, msg3, p1);
        exit(1);
      }
    delete [] p1;
    
// Now, test getln
    sprintf (obuf, "%s\nNo Newline", msg1);
    cb.append (obuf);
    l = strlen (obuf) - strlen (msg1) - 1;

    p2 = cb.getln (NULL); // Should get back msg1
    if (strcmp (p2, msg1))
      {
        printf ("getln failed to return correct data.\n");
        printf ("   got \"%s\" instead of \"%s\"\n", p2, msg1);
        exit(1);
      }
    delete [] p2;
    if (cb.len () != l)
      {
        printf ("len failed after first getln: got %d instead of %d.\n", 
                cb.len (), l);
        exit(1);
      }
    if (strcmp ("No Newline", p1 = cb.getln (NULL)))
      {
        printf ("getln failed with no newline test.\n");
        printf ("  got \"%s\" instead of \"No Newline\"\n", p1);
        exit(1);
      }
    delete [] p1;

    printf ("No errors found in CIRCLEBUF class.\n");
    return (0);
}




