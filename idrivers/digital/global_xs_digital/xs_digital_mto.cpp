// ***************************************************************************** 
// xs_digital_mto.cpp
// This is the global physical driver for the X series digital. It handles all 
// global digital properties of mto.
// ***************************************************************************** 
#include "xs_digital.h"
#include <FX1_tester_specific.hxx>

#include <dev/UTLDigitalSupport.h>

static UTL_PROPERTY_MANAGER *pMan = NULL;


// ***************************************************************************** 
// Properties classes


// ***************************************************************************** 

void XS_DIGITAL_DRIVER::InitializeMto()
{
    pMan = GetPropertyManager();
		// RegisterProperty calls should start here.
}
