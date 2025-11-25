/*!
 * \addtogroup mt9510Driver mt9510
 * \ingroup curiEquipModules
 *
 * \section curimt9510Driver mt9510 Module
 * \deprecated Use the \ref sqb_protocolDriver driver instead.
 *
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH>Communication Layer<TH>Mapping
 * <TR><TD>\ref curiNiGpibComms <TD>No
 * </TABLE><br>
 * The mt9510 module does not react to any CURI settings, except \ref curiAllEquipSettings.
 * It does not update any CURI settings.
 *
 * \par Example Configuration File Entry
 *
 * \dontinclude curi_conf.xml
 * \skip <Equipment
 * \skip Library="mt9510"
 * \until /Equipment
 *
 */
// Copyright (c) 2000, Credence Systems Corporation, International Applications
// 
//  mt9510.cpp :
//  Supports Kalos Device Interface Library
//
// mt9510.cpp : Defines the initialization routines for the DLL.
//

#ifdef KALOS_KPH_MODE

#include <kph.h>

#else // (!defined(CMOS_PHIF_EXPORTS) && (defined(WIN32) || defined(_WINDOWS)))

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
	theHandler *handler = new theHandler(ctrl, "MT 95xx", "4.0");
	return handler;
}

CMOS_CURI_CLEAR_EQUIPMENT curi_clear_equipment(curi::plugins::equipment* thisRobot)
{
    if (NULL == thisRobot) return false;
    delete (theHandler *) thisRobot;
    return true;
}

#endif // (!defined(CMOS_PHIF_EXPORTS))

#define SRQ_SITE1      0x01
#define SRQ_SITE2      0x02
#define SRQ_SITE3      0x04
#define SRQ_SITE4      0x08

#define SRQ_SITE_MASK  0x0F //is this correct for by8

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

//    ph_set_numSites(4); //JR 2/23/06
    ctrl().sendCuriMessage("Warning","The mt9510 driver is deprecated and replaced by sqb_protocol driver.");
    ph_set_numSites(8);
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

    ph_set_subStrateType(SUBSTRATETYPE_TRAY);

    // Send the start Command.

    phWrite("STA!");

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
    int spoll = 0x0;
	DEV_EVENT ret = DEV_NOT_READY;

    if ((spoll = ph_serial_poll()) < 0) return DEV_COMM_ERROR;

    if ((spoll & SRQ_VALID) == SRQ_VALID) 
    { // Valid serial poll, query for sites.
        // Check the easy one on the serial poll.
            //if (spoll & SRQ_SITE_MASK) { // Valid sites are on the serial poll.//JR 2/23/06
        if (0) 
        { // Valid sites are on the serial poll.
            // Just use if and manual check as there are only 4 sites.
            if (spoll & SRQ_SITE1) activeDuts[0] = 1;
            if ((numDuts > 1) && (spoll & SRQ_SITE2)) activeDuts[1] = 1;
            if ((numDuts > 2) && (spoll & SRQ_SITE3)) activeDuts[2] = 1;
            if ((numDuts > 3) && (spoll & SRQ_SITE4)) activeDuts[3] = 1;
            ret = DEV_READY;
        }
        else 
        { // Query for the sites.
            char reply[256];
            reply[0] = '\0'; // Just to be sure.
            unsigned char c;

            if (phQuery("SQB?", reply, 256) < 0) return DEV_COMM_ERROR;
            if (reply[0]!= '`') return DEV_READY; //check for sites ready to test

            if (phQuery("SITES?", reply, 256) < 0) return DEV_COMM_ERROR;


//lower sites
            if ((c = (reply[0] & 0x0F))) 
            { // duplicity here, could collapse this into one check
                if (c & SRQ_SITE1) activeDuts[0] = 1;
                if ((numDuts > 1) && (c & SRQ_SITE2)) activeDuts[1] = 1;
                if ((numDuts > 2) && (c & SRQ_SITE3)) activeDuts[2] = 1;
                if ((numDuts > 3) && (c & SRQ_SITE4)) activeDuts[3] = 1;
	    }

//upper sites
            if ((c = (reply[1] & 0x0F))) 
            { // duplicity here, could collapse this into one check
//JR 2/23/06
                if (c & SRQ_SITE1) activeDuts[4] = 1;
                if ((numDuts > 1) && (c & SRQ_SITE2)) activeDuts[5] = 1;
                if ((numDuts > 2) && (c & SRQ_SITE3)) activeDuts[6] = 1;
                if ((numDuts > 3) && (c & SRQ_SITE4)) activeDuts[7] = 1;
	    }

              ret = DEV_READY;
        }

  }

   // }


	return ret;
} // end DLDevReady




#ifdef not_use
            if ((c = (reply[0] & 0x0F))) { // duplicity here, could collapse this into one check
                if (c & SRQ_SITE1) activeDuts[0] = 1;
                if ((numDuts > 1) && (c & SRQ_SITE2)) activeDuts[1] = 1;
                if ((numDuts > 2) && (c & SRQ_SITE3)) activeDuts[2] = 1;
                if ((numDuts > 3) && (c & SRQ_SITE4)) activeDuts[3] = 1;
//JR 2/23/06
                if ((numDuts > 4) && (c & SRQ_SITE5)) activeDuts[4] = 1;
                if ((numDuts > 5) && (c & SRQ_SITE6)) activeDuts[5] = 1;
                if ((numDuts > 6) && (c & SRQ_SITE7)) activeDuts[6] = 1;
                if ((numDuts > 7) && (c & SRQ_SITE8)) activeDuts[7] = 1;

#endif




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
