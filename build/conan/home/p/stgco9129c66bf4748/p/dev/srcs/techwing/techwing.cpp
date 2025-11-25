/*!
 * \addtogroup techwingDriver techwing
 * \ingroup curiEquipModules
 *
 * \section curitechwingDriver techwing Module
 * \deprecated use \ref fullsitesDriver driver instead.
 *
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH>Communication Layer<TH>Mapping<th>Get Test Sites Command</th><th>Bin Command</th></tr>
 * <TR><TD>\ref curiNiGpibComms <TD>No<td>"FULLSITES?"</td><td>"BINON:4,3;"</td></tr>
 * </TABLE><br>
 * The techwing module does not react to any CURI settings, except \ref curiAllEquipSettings.
 * It does not update any CURI settings.
 *
 * \par Example Configuration File Entry
 *
 * \dontinclude curi_conf.xml
 * \skip <Equipment
 * \skip Library="techwing"
 * \until /Equipment
 *
 */
// Copyright (c) 2001, Credence Systems Corporation, International Applications
// 
//  techwing.cpp :
//  Supports Kalos Device Interface Library
//
//	Version 3.1
//	Updated by: Andrew Gilligan
//	Last Update: 7/11/05
//	Update Notes: Converted to support curi system.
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
	theHandler *handler = new theHandler(ctrl, "TechWing", "1.0");
	return handler;
}

CMOS_CURI_CLEAR_EQUIPMENT curi_clear_equipment(curi::plugins::equipment* thisRobot)
{
    if (NULL == thisRobot) return false;
    delete (theHandler *) thisRobot;
    return true;
}

#endif // (!defined(CMOS_PHIF_EXPORTS))

#define SRQ_READY (SRQ_VALID | 0x01)

// ****************************************************************
//	prober/handler Routines
// ****************************************************************

kph_return kph_initialize(void)
{
	int numSites;
	char buf[512];
	
	// This is called once only and is the very first function called in
	// this driver.
	//
	// ph_set_numSites(128);//wenz
	ctrl().sendCuriMessage("Warning","The techwing driver is deprecated and replaced by fullsites driver.");
	numSites = 256;
	if (ph_get_kpi_string("MAX_NUM_SITES", buf)) { 
		sscanf(buf, "%d", &numSites);
	}
	ph_set_numSites(numSites);

	return 1;
}

kph_return kph_start(void)
{
	// This is called each time the start button on front panel is pressed.
	clearGPIB_buffer();

	// set the Robot ID if available.
	std::string l_reply("");
	std::string l_cmd("");
	if (ctrl().getS("RobotIDCommand", l_cmd)) {
	    ctrl().curiQuery(l_cmd, l_reply);
	    ctrl().setS("RobotID", l_reply);
	}

	return 1;
}



/******************************************************************************\
*
*	FUNCTION:	kph_DevReady
*
*	PURPOSE:	wait for device to be ready for testing
*	
*	INPUTS:		
*
*	RETURNS:	Return code of K_OKAY or knet error
*
*	REMARKS:	the returned activeDuts array indicates which
*			devices are ready to test in most cases, DUT mask
*			will be 0 to indicate no devices ready to test
*           		the prober will indicate all DUT sites ready to
*           		test after DLSendBinInfo has been sent results
*           		for all DUT sites and indexed to next die location
*
*	EXAMPLE:	
*
\******************************************************************************/
kph_DevEvent kph_DevReady (int numDuts, int *activeDuts)
{
	char buf[512], *p;
	int spoll = 0;
	int site_count;


    spoll = ph_serial_poll();
	if (spoll != SRQ_READY) return DEV_NOT_READY;

	memset(buf, 0, 512); // make sure buf is cleared
    if (phQuery("FULLSITES?", buf, 512) < 0) {
        return DEV_COMM_ERROR;
    }
	
    if (_STRNICMP_("Fullsites ", buf) != 0) {
        return DEV_NOT_READY;
    }


	// Response: FullSites FFFFFFFF
	// Each hex char is 4 sites
	// 1 = ON, 0 = OFF
	// MSB = Max site, LSB = site 0
	uint32_t onsite[32], curOnSite; // Supports up to max of 32 * 32 sites
	memset(onsite, 0, sizeof(uint32_t) * 32); // make sure all sites are cleared


	p = buf + strlen("FullSites ");
	site_count=strlen(p);
	unsigned int nSteps = (unsigned int )(site_count / 8); // number of 32 site blocks (4 sites per char)
	if (site_count%8) nSteps++; // in case site_count is not evenly divisable by 32 (8 times 4 sites per char)

	char siteBuf[32];
	int i, j;
	for (i = nSteps, j = 0; i > 0; i--, j++) {
		memset(siteBuf, 0, 32);
		stpncpy(siteBuf, (p+(j*8)), 8); // grab next 32 sites
//		onsite[(i-1)] = strtoul(siteBuf, &stopstr, 16); // 
        // Using sscanf to be compatable with Linux
        sscanf(siteBuf, "%x", &curOnSite);
        onsite[(i-1)] = curOnSite;
	}

	unsigned int mask = 0x01;
	bool foundSite = false;

	for (i = 0, j = 0; i < numDuts; i++, mask <<= 1) {
		if ((i != 0) && (i%32 == 0)) { mask = 0x01; j++; } // reset mask at beginning of ea 32 site block
		if (onsite[j] & mask) { activeDuts[i] = 1; foundSite = true; } // if onsite, set activeDut
	}

	return (foundSite ? DEV_READY : DEV_NOT_READY);
}

/******************************************************************************\
*
*	FUNCTION:	kph_SendBinInfo
*
*	PURPOSE:	Bin device:
*
*	BINON 87654321,87654321,87654321,87654321;CR LF
* 	      ^        ^        ^        ^
*             32       24       16       8
*	
*	INPUTS:		pResult
*             result struct passed from target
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
    std::string binOut("BINON:");
    static char echo[2048];
    int i, retry = 0;

    for (i = nDuts - 1; i >= 0; i--) {
        binOut += ctrl().number2HexStr((activeDuts[i] == 1) ? hardBin[i] : 0x0);
        if (i%8 == 0)
            binOut += ((i > 0) ? ',' : ';');
    }

   	while (retry < 2) {
		if (phQuery(binOut.c_str(), echo, sizeof(echo)) < 0) return K_DEV_COMM_ERR;
		const char *p1 = binOut.c_str() + sizeof ("BINON:");
		const char *p2 = echo + sizeof ("ECHO:");
		if (strcmp(p1, p2) == 0) {
			phWrite ("ECHOOK");
			break;
		} else {
			phWrite ("ECHONG");
			retry++;
		}
	}

    return K_OKAY;
} // SendBinInfo
