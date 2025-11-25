/**************************************************************************

  History:
    07-17-97  vas  Revised for Delta NT (SPR LTXtr12059)

**************************************************************************/

#ifndef TPAT1_MALLOC_HXX
#define TPAT1_MALLOC_HXX

#include <stdio.h>

void tpat1_free(void *ptr);
void * tpat1_realloc(void *ptr, size_t size);
int tpat1_ev_list_free( unsigned int *ptr, int size);

/* THIS is the D50/DNT two TPAT stuff */
void * tpat_realloc(void *ptr, size_t size);
void tpat_ev_print_free( FILE *fp);
int tpat_ev_list_free( unsigned int *ptr, int size, int tpat);

#endif /* TPAT1_MALLOC_HXX */
