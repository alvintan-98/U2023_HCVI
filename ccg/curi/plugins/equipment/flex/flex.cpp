// Copyright (c) 2000, Credence Systems Corporation, International Applications
// 
//  FLEX flex.cpp :
//  Supports Kalos Device Interface Library
//
//

#ifdef KALOS_KPH_MODE

#include <kph.h>

#else
// For debug sessions.
// #define __USING_EPEE__

#include <kph2curi_helper.h>



#define kph_initialize  theHandler::kph_init
#define kph_start       theHandler::kph_go
#define kph_DevReady    theHandler::kph_isReady
#define kph_SendBinInfo theHandler::kph_binOut

class theHandler : public kph_helper {

public:
	theHandler(curi::plugins::equipment_controller& ctrl, const std::string& name, const std::string& rev) : kph_helper(ctrl, name, rev, false) {}
	kph_return kph_init(void);
	kph_return kph_go(void);
	kph_DevEvent kph_isReady(int numDuts, int *activeDuts);
	kph_return kph_binOut(int nDuts, int *activeDuts, int *isPass, int *hardBin, int *softBin);
};

CMOS_CURI_REGISTER_EQUIPMENT curi_register_equipment(curi::plugins::equipment_controller& ctrl) 
{
	theHandler *handler = new theHandler(ctrl, "Delta Flex", "4.0");
	return handler;
}


#endif

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#if (!defined(SRQ_VALID))
#define SRQ_VALID   0x40
#endif
#define SRQ_SITE1   0x01
#define SRQ_SITE2   0x02
#define SRQ_SITE3   0x04
#define SRQ_SITE4   0x08
#define SRQ_SITE_MASK  0x0F

#ifdef __USING_EPEE__
#define MAX_FLEX_SITES 1
#else
#define MAX_FLEX_SITES 8
#endif
#define MAX_FLEX_HARD_BINS MAX_HARD_BINS




/******************************************************************************\
*
*	FUNCTION:	kph_initialize
*
*	PURPOSE:	Called once at dll load time.
*               As there is no way to read back the number of sites, set to max 4
*	
*	INPUTS:		None
*
*	RETURNS:	Status, 1 = Good, 0 = Bad
*
*	REMARKS:
*
*	EXAMPLE:	
*
\******************************************************************************/

kph_return kph_initialize(void)
{
#ifndef KALOS_KPH_MODE
	ctrl().communicationsSetting("Poll On Query", "FALSE");
#endif


    ph_set_numSites(MAX_FLEX_SITES);

	return true;
}

/******************************************************************************\
*
*	FUNCTION:	kph_start
*
*	PURPOSE:	Called each time the start button is pressed.
*	
*	INPUTS:		None
*
*	RETURNS:	Status, 1 = Good, 0 = Bad
*
*	REMARKS:
*
*	EXAMPLE:	
*
\******************************************************************************/
kph_return kph_start(void)
{


    clearGPIB_buffer(); // Clear anything that comes after.

    phWrite("srqmask 15"); // Up to 8 sites to test.
#ifdef __USING_EPEE__
    phWrite("start"); // Tell the handler to start.
#else
    phWrite("sta!"); // Tell the handler to start.
#endif

	return true;
}

/******************************************************************************\
*
*	FUNCTION:	kph_DevReady
*
*	PURPOSE:	wait for device to be ready for testing
*	
*	INPUTS:		numDuts:
*               activeDuts;
*
*	RETURNS:	Device status code
*
*	REMARKS:
*
*	EXAMPLE:	
*
\******************************************************************************/
kph_DevEvent kph_DevReady (int numDuts, int *activeDuts)
{
    char buf[512];
    unsigned int tsites = 0;
    static int i, mask;

	buf[0] = '\0';
 
#ifdef __USING_EPEE__ // Uses serial poll!!!
    int spoll = ph_serial_poll();
    if (spoll & SRQ_VALID) tsites = spoll & 0x0F; // Spoll method only allows 4 sites
#else
    ph_directRSP(); // Clear a serial poll if it is there.
    if (phQuery("tpr?", buf, 512) < 0) {
        return DEV_COMM_ERROR;
    }

    sscanf(buf, "%d", &tsites);
#endif

    if (tsites == 0) return DEV_NOT_READY;

    for (i = 0, mask = 0x01; i < numDuts; i++, mask <<= 1) {
       if ((i < MAX_FLEX_SITES) && (tsites & mask)) activeDuts[i] = 1;
    }

    return DEV_READY;
} // end kph_DevReady


/******************************************************************************\
*
*	FUNCTION:	DLSendBinInfo
*
*	PURPOSE:	Bin device:
*	
*	INPUTS:		nDuts:
*               activeDuts:
*               isPass:
*               hardBin:
*               softBin:
*
*	RETURNS:	K_OKAY or knet error
*
*	REMARKS:	
*
*	EXAMPLE:	
*
\******************************************************************************/
kph_return kph_SendBinInfo(int nDuts, int *activeDuts, int *isPass, int *hardBin, int *softBin)
{

    static char binOut[2048], binning[32];
    int i, addSpace;

    binOut[0] = '\0'; // Terminate the string for strcat later.

    addSpace = 0;
    for (i = 0; i < nDuts; i++) {
        if (activeDuts[i] > 0) {
            if (addSpace) strcat(binOut, " ");
            else addSpace = 1;
            if ((hardBin[i] < 0) || (hardBin[i] > MAX_FLEX_HARD_BINS)) {
                sprintf(binning, "%c bin retest", ('a'+i));
            }
            else {
                sprintf(binning, "%c bin %d", ('a'+i), hardBin[i]);
            }
            strcat(binOut, binning);
        }
    }

    if (phWrite(binOut) < 0) {
        return DEV_COMM_ERROR;
    }
    
    return K_OKAY;
} // kph_SendBinInfo
