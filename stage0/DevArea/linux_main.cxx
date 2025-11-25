#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <ev_iostream.hxx>
#include <sys/types.h>
#include <sys/stat.h>

int ltx_main( int a , char **s );
int LtxLicenseManager = 0x120361;

int
main( int argc , char **argv )
{

   // printf("main(): Not using Licensing stuff\n");
   return ( ltx_main( argc , argv ) ); 

}

void LtxLicenseViolation()
{
}

