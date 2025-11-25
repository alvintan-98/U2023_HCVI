/*
  * object.cxx
 */

/*
 *  Revision history
 *
 *  18-Nov-94     shm     Changed printf to fprintf.
 */





#include <stdio.h>

#include "object.hxx"


void OBJECT::print ()
{

   fprintf(stderr,"Warning: Using OBJECT::print instead of specific::print\n");
};
