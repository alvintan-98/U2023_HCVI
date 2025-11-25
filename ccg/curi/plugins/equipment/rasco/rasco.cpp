// Copyright (c) 2000, Credence Systems Corporation, International Applications
// 
//  RASCO rasco.cpp :
//  Supports Kalos Device Interface Library
//
// RASCO.cpp : Defines the initialization routines for the DLL.
//


#ifdef KALOS_KPH_MODE

#include <kph.h>

#else // (!defined(CMOS_PHIF_EXPORTS) && (defined(WIN32) || defined(_WINDOWS)))
// For debug sessions.
// #define __USING_EPEE__

#include <kph2curi_helper.h>



#define kph_initialize  theHandler::kph_init
#define kph_start       theHandler::kph_go
#define kph_DevReady    theHandler::kph_isReady
#define kph_SendBinInfo theHandler::kph_binOut

class theHandler : public kph_helper {

public:
	theHandler(curi::plugins::equipment_controller& ctrl, const std::string& name, const std::string& rev) : kph_helper(ctrl, name, rev) {}
	kph_return kph_init(void);
	kph_return kph_go(void);
	kph_DevEvent kph_isReady(int numDuts, int *activeDuts);
	kph_return kph_binOut(int nDuts, int *activeDuts, int *isPass, int *hardBin, int *softBin);
};

CMOS_CURI_REGISTER_EQUIPMENT curi_register_equipment(curi::plugins::equipment_controller& ctrl) 
{
	theHandler *handler = new theHandler(ctrl, "Rasco", "4.0");
	return handler;
}


#endif

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


#if (!defined(SRQ_VALID))
#define SRQ_VALID      0x40
#endif
#define SRQ_SITE1      0x01
#define SRQ_SITE2      0x02
#define SRQ_SITE3      0x04
#define SRQ_SITE4      0x08
#define SRQ_SITE_MASK  0x0F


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

#ifdef __USING_EPEE__
    ph_set_numSites(1);
#else
    ph_set_numSites(4);
#endif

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

    // As the tester is the master, and the Handler is the slave, the tester
    // must initiate the communications.

    // Clear the GPIB buffer.

    clearGPIB_buffer();

    // Send the start Command.

    phWrite("STA!");

#ifdef __USING_EPEE__
	ph_serial_poll();
#endif

    return 1;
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
	DEV_EVENT ret = DEV_NOT_READY;

#ifdef __USING_EPEE__
    char reply[256];
	int len = phQuery("SQB?", reply, 256);

	if (len > 0) {
		int i;
		if (reply[0] == '?') {
			for (i = 0; i < numDuts; i++) activeDuts[i] = 1; // All duts ready
			ret = DEV_READY;
		}
		else {
			unsigned int sitesReady = (unsigned int)((unsigned char)reply[0] - '0');
			unsigned int mask = 0x01;
			for (i = 0; i < 4; i++, mask <<= 0x01) {
				if (sitesReady & mask) activeDuts[i] = 1;
			}
			ret = DEV_READY;
		}
	}
	
#else
    int spoll = 0x0;
	if ((spoll = ph_serial_poll()) < 0) return DEV_COMM_ERROR;

    if ((spoll & SRQ_VALID) == SRQ_VALID) { // Valid serial poll, query for sites.
        // Check the easy one on the serial poll.
        if (spoll & SRQ_SITE_MASK) { // Valid sites are on the serial poll.
            // Just use if and manual check as there are only 4 sites.
            if (spoll & SRQ_SITE1) activeDuts[0] = 1;
            if (spoll & SRQ_SITE2) activeDuts[1] = 1;
            if (spoll & SRQ_SITE3) activeDuts[2] = 1;
            if (spoll & SRQ_SITE4) activeDuts[3] = 1;
            ret = DEV_READY;
        }
        else { // Query for the sites.
            char reply[32];
            reply[0] = '\0'; // Just to be sure.
            unsigned char c;

            if (phQuery("SQB?", reply, 256) < 0) return DEV_COMM_ERROR;

            if ((c = (reply[0] & 0x0F))) { // duplicity here, could collapse this into one check
                if (c & SRQ_SITE1) activeDuts[0] = 1;
                if (c & SRQ_SITE2) activeDuts[1] = 1;
                if (c & SRQ_SITE3) activeDuts[2] = 1;
                if (c & SRQ_SITE4) activeDuts[3] = 1;
                ret = DEV_READY;
            }

        }

    }

#endif
	return ret;
} // end DLDevReady


/******************************************************************************\
*
*	FUNCTION:	kph_SendBinInfo
*
*	PURPOSE:	
*	
*	INPUTS:		
*
*	RETURNS:	
*
*	REMARKS:	
*
*	EXAMPLE:	
*
\******************************************************************************/

kph_return kph_SendBinInfo(int nDuts, int *activeDuts, int *isPass, int *hardBin, int *softBin)
{

    static char binBuffer[256];
    int i;
    char site;

    binBuffer[0] = '\0'; // Just to be sure.
    //
    // Send the Hard bins.
    //

    char buf[32];

    for (i = 0, site = 'A'; i < nDuts; i++, site++) {
        if ((activeDuts[i]) && (hardBin[i] > -1)) {
            sprintf(buf, "%c BIN %d ", site, hardBin[i]);
            strcat(binBuffer, buf);
        }
    }

    // Strip the last space from the string as it is not sure how the handler will
    // react to this space.

    int len = strlen(binBuffer);
    char *p = &(binBuffer[len]);
    p--;

    if (*p == ' ') *p = '\0';

    phWrite(binBuffer);

   	return K_OKAY;
} // SendBinInfo
