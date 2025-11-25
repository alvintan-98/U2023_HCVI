#include <stdio.h>
#include <diagDlogFuncs.hxx>
// These stubs are to resolve unresolved references when  building TPA server.  
// These are normally resolved from libexec which is not linked to TPA server.

void dcv_DLog_displayTestTitle(char const*) {printf ("Warning: dcv_DLog_displayTestTitle stub being called \n");} 
void dcv_DLog_displaySubTitle(char const*) {printf ("Warning: dcv_DLog_displaySubTitle stub being called \n");}
bool dcv_DLog(int, char const*, double, double, double, STI_UNITS, char const*, int, int)
{printf ("Warning: dcv_DLog stub 1 (double) being called \n"); return true;}
bool dcv_DLog(int, char const*, int, int, int, char const*, int, int)
{printf ("Warning: dcv_DLog stub 2 (int) being called \n"); return true;}
bool dcv_DLog(int, char const*, double, STI_UNITS, bool, char const*, int, int)
{printf ("Warning: dcv_DLog stub 3 (bool) being called \n"); return true;}

void dcv_DLog_useRegistry(DiagRegistry* /*registry*/) {
  printf ("Warning: dcv_DLog_useRegistry() stub being called \n");
}

