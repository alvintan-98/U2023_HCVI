// Mark Test Bay
// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
//
// Author:      RR Van Tuyl
// Module:      markTestBay.cxx
// Created:     5/15/00
// Description: Add mark (i.e. file) to /opt/ltx/testers/<tester name>/pwrup so that 
//              EVaTrans.dcv can produce a special flow for the testbay.


#include "string.h"
#include "stdio.h"
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <stdlib.h>


enum {false, true};
static const int PATH_MAX = 1024;
static const int NAME_MAX = 512;


static int determine;
static int deleteIt;


// Local Functions

static void displayUsage();



int main(int argc, char* argv[]) {
int   i;
char* testerName;
char path[PATH_MAX];
struct stat *buf = NULL;
char command[PATH_MAX+NAME_MAX+3];

  memset( path, char(0), sizeof(path) ); 
  memset( command, char(0), sizeof(command) ); 

  determine = false;
  deleteIt = false;

  if (argc < 2) {displayUsage(); return 0;}

  for (i = 1; i < argc; i++) {
    if (argv[i][0] == '-')
      switch (argv[i][1]) {
        
        case 'f': determine = true; break;
        
        case 'd': deleteIt  = true; break;
        
        default : displayUsage();   return 0;
	}
    }

  if (i > argc) {displayUsage(); return 0;}


if( determine || deleteIt )
  testerName = argv[2];
else
  testerName = argv[1];

  if (strlen(testerName) == 0) 
                      {printf("Tester name is zero length?\n\n"); displayUsage(); fflush( stdout ); return 0;}

  
  sprintf( path , "/opt/ltx/testers/%s/pwrup/", testerName );
  sprintf( command, "ls " );
  strcat( command, path );
  strcat( command, " > /tmp/temp.dcv");

  if( system( command ) )
      {printf(" %s doesn't exist\n\n", path); displayUsage(); fflush( stdout ); return 0;}

  sprintf( command, "/bin/rm /tmp/temp.dcv");
  system( command );

  strcat( path, "IamATestBay.dcv");


  if( determine ) 
    { // if( determine )
      sprintf( command, "ls " );
      strcat( command, path );
      strcat( command, " > /tmp/temp.dcv");
      if( system( command ) )
	     {printf("%s doesn't exist\n\n", path); sprintf( command, "/bin/rm /tmp/temp.dcv"); system( command );displayUsage(); fflush( stdout ); return 0;}
      else
	     {printf("%s exist\n\n", path); sprintf( command, "/bin/rm /tmp/temp.dcv"); system( command ); return 0;}
    }
  else if( deleteIt ) // else if( deleteIt )
    {
      sprintf( command, "/bin/rm " );
      strcat( command, path );
      if( system( command ) )
	{printf(" Can not remove %s\n\n", path); displayUsage(); fflush( stdout ); return 0;}
      else
	{printf(" File %s was removed successfully\n\n", path); return 0;}
    }
  else
    if( creat( path, O_WRONLY ) == -1 )    // Put Marker
      {printf(" File IamATestBay.dcv was not created\n\n"); displayUsage(); fflush( stdout ); return 0;}
    else
       {
	 sprintf(command, "chmod 555 %s", path);
	 system( command );
	 printf(" File IamATestBay.dcv was created successfully\n\n"); 
	 return 0;
       }


  return 0;
  }



static void displayUsage() {
  printf("USAGE: markTestBay [-f | -d] <tester name>\n");
  printf("where:  -f -- determines if <tester name> is marked\n");
  printf("        -d -- delete mark on <tester name>\n");
  }
