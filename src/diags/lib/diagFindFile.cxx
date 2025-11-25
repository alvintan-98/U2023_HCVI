// Find a Pattern or Timing file (or any file that requires where the local directory should
// be tried when the DIAGENGR parameter is TRUE).


#include "diagFindFile.hxx"
#include "include/EV_StrBase.hxx"
#include <ev_ns.hxx>
#include <stdlib.h>
#include <stdio.h>
#include <sys/stat.h>


// Local Functions

static char* getEnv(const char* name);


void removeQuotes(const EV_String& src, NewString& dst) {
const char* p = src;
char*       q;
char        ch;

  if (!p || !*p) return;

  for (ch = *p; ch == '\'' || ch == ' ' || ch == '\t'; ch = *p) p++;

  if (!*p) return;

  dst = p; q = dst;

  for (ch = *q; ch && ch != '\'' && ch != ' ' && ch != '\t'; ch = *q) q++;

  *q = 0;
  }



const char* removeLeadingWhiteSpace(const char* stg) {
  
  if (!stg) return stg;

  while (*stg && *stg <= ' ') stg++;

  return stg;
  }


static NewString patternDir;


boolean diagFindFile(const char* fileName, NewString& name) {
struct stat buf;
char*       p;

  if (!fileName || !*fileName) 
                     {printf("** Error ** empty filename in diagFindFile\n"); return FALSE;}

  if (diagEngr() && !stat(fileName, &buf)) {name = fileName; return TRUE;}
    
  if (!*patternDir) {

     p = getEnv( "CUSTOMER_DIR" );
     if( !p ) return FALSE;
     patternDir  = p;
     patternDir += "/test_programs/diags/Patterns/"; 

    p = getEnv("TESTER");             if (!p) return FALSE;
    
    patternDir += p; patternDir += "/"; 
    }
  
  name = patternDir; name += fileName;

  if (stat(name, &buf)) {
    
    printf("** Error ** Unable to locate file:  %s on path %s\n", 
                                                              fileName, EV_NS(*patternDir));
    return FALSE;
    }

  return TRUE;
  }



static char* getEnv(const char* name) {
char* p = getenv(name);

  if (!p) {printf("** Error ** unable to get environment %s\n", name); return 0;}

  return p;
  }



boolean diagEngr() {
char* v = getenv("DIAGENGR");

  return v && !strcasecmp(v, "true");
  }
