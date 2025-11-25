/*!
 * \addtogroup ht8080Driver ht8080
 * \ingroup curiEquipModules
 *
 * \section curiht8080Driver ht8080 Module
 * \deprecated Use the \ref fullsitesDriver driver instead.
 *
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH>Communication Layer<TH>Mapping<th>Get Test Sites Command</th><th>Bin Command</th></tr>
 * <TR><TD>\ref curiNiGpibComms <TD>No<td>"FULLSITES?"</td><td>"BINON:4,3;"</td></tr>
 * </TABLE><br>
 * The ht8080 module does not react to any CURI settings, except \ref curiAllEquipSettings
 * It does not update any CURI settings.
 *
 * \par Example Configuration File Entry
 *
 * \dontinclude curi_conf.xml
 * \skip <Equipment
 * \skip Library="ht8080"
 * \until /Equipment
 *
 */
// Copyright (c) 2001, Credence Systems Corporation, International Applications
// 
//   ht8080.cpp :
//  Supports Kalos Device Interface Library
//
//	Version 3.0
//	Updated by: Andrew Gilligan
//	Last Update: 4/27/04
//	Update Notes: Converted to support kph system.
//			Driver Also supports the ns6000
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
	theHandler *handler = new theHandler(ctrl, "HT8080", "4.0");
	return handler;
}

CMOS_CURI_CLEAR_EQUIPMENT curi_clear_equipment(curi::plugins::equipment* thisRobot)
{
    if (NULL == thisRobot) return false;
    delete (theHandler *) thisRobot;
    return true;
}

#endif // (!defined(CMOS_PHIF_EXPORTS))

#define SRQ_Handler_Ready 0x41

// ****************************************************************
//	prober/handler Routines
// ****************************************************************

kph_return kph_initialize(void)
{
	// This is called once only and is the very first function called in
	// this driver.
	ctrl().sendCuriMessage("Warning","The ht8080 driver is deprecated and replaced by fullsites driver.");
	ph_set_numSites(32);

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
	static char buf[512], *p;
	char *stopstr;
	int spoll; 

//
// If we get this far, then should be ready to test.
//
// Check if devices in socket.
//
//    if (phQuery("FR?", buf, 512) < 0) {
//        return DEV_COMM_ERROR;
//    }
//
//    if (_STRNICMP_(buf, "FR1") != 0) {
//        return DEV_NOT_READY;
//    }
//
//
// Get the sites to test.
//

    if ((spoll = ph_serial_poll()) < 0) return DEV_COMM_ERROR;   // gpib error
    
	spoll &= SRQ_MASK;

    //check if the prober is marking or positioning die when it is stopped
    if (spoll == SRQ_Handler_Ready)
    { 
		if (phQuery("FULLSITES?", buf, 512) < 0) {
			return DEV_COMM_ERROR;
		}
//AfxMessageBox("stop001");
//	    if (_STRNICMP_(buf, "Fullsites ")) 	// Robin
	    if (_STRNICMP_("Fullsites ", buf)) {
		    return DEV_COMM_ERROR;
		}

		// Response: FullSites FFFFFFFF
		// Each hex char is 4 sites
		// 1 = ON, 0 = OFF
		// MSB = Max site, LSB = site 0
		uint32_t onsite;

		// Set up variables
		//	p points to the onsite string.
	    p = buf + strlen("Fullsites ");
		onsite = strtoul(p, &stopstr, 16);

		//	i is the loop index for checking the 32 bits in onsite.
		int i;
		for (i=0; i<32; i++)
		{
			if (onsite & (0x01<<i)) {
			// for each bit set in onsite, set activeDuts[current dut].
				activeDuts[i] = 1;
			}
		}

		return DEV_READY;   // indicate device not yet ready to test
	}

	return DEV_NOT_READY;
} // end DLDevReady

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
    static char echo[2048];
	std::string binOut("BINON:");
    int i, retry = 0;

    for (i = nDuts - 1; i >= 0; i--) {
        binOut += ((activeDuts[i] == 1) ? ctrl().number2HexStr(hardBin[i]) : "0");
		if (i%8 == 0) 
			binOut += ((i > 0) ? ',' : ';');
    }

   	while (retry < 2) {
		if (phQuery(binOut.c_str(), echo, sizeof(echo)) < 0) return DEV_COMM_ERROR;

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
