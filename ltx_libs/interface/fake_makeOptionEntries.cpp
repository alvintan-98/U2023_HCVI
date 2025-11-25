//
// This routine is created to fool other subsystem linkers when they
// are looking for functions that tools using interface library have
// to provide. For instance, tif defines the *makeOptionEntries()
// function that is called from special_option.cxx (in interface
// subsystem).

#include <stdlib.h>
#include <stdio.h>
#include <X11/Intrinsic.h>
#include <string.h>

char *makeOptionEntries(char *option_name)
    {
    static char list[8192] = "no"; 
    printf ("option_name is %s \n",option_name);
    return list;
    }



