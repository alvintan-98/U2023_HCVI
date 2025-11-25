/*
 *  test_dbg_heap.cxx  --  does a rudimentary test on the debuggable heap
 *
 *  Revision History:
 *  ~~~~~~~~~~~~~~~~~
 *
 *  15-Jul-93   JHP     Created
 */

#include <util/ltx_trans_path.h>
#include <stdio.h>
#include <malloc.h>

#include "include/ltx_std.h"

extern VOID check_heap();

int main()
{
    BYTE    *arr[20];
    INT     i;
    INT     j;
    BYTE    *p;
    BYTE    *large;

  /*allocate a real big item first*/
    large = (BYTE *) malloc (64 * 1024);

     for (i = 0; i < 20; i++)
         arr[i] = (BYTE *) malloc (50);

    check_heap();

      for (i = 0; i < 20; i++)
          free (arr[i]);
    
    check_heap();

    for (i = 0; i < 20; i++)
        {
        p = arr[i] = (BYTE *) calloc (50, 1);
        for (j = 0; j < 50; j++)
            {
            if (p[j] != 0)
                fprintf (stderr, "calloc not zeroing\n");
            p[j] = j;
            }
        }

    check_heap();

    for (i = 0; i < 20; i++)
        {
        p = arr[i] = (BYTE *) realloc (arr[i], 100);
        for (j = 0; j < 50; j++)
            {
            if (p[j] != j)
                fprintf (stderr, "realloc not copying\n");
            p[j] = j;
            }
        }
 
    check_heap();

    for (i = 0; i < 20; i++)
        free (arr[i]);

  /*write to a freed element and make sure it blows up*/
    p = arr[5];
    p[5] = 0;
    check_heap();
}
