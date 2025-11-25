//
// This routine is created to fool other subsystem linkers when they
// are looking for functions that tools using interface library have
// to provide. For instance, tif defines the makeSubPanel() function
// that is called from special_panel.cxx (in interface subsystem).
#include <stdlib.h>
#include <X11/Intrinsic.h>

int makeSubPanel(char*, Widget)
    {
    return False;
    }
