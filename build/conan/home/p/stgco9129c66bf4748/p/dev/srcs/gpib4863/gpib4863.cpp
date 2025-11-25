/*!
 * \addtogroup gpib4863Driver gpib4863
 * \ingroup curiEquipModules
 *
 * \section curigpib4863Driver gpib4863 Module
 *
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH>Communication Layer<TH>Mapping
 * <TR><TD>\ref curiNiGpibComms <TD>No
 * </TABLE><br>
 * The gpib4863 module does not react to any CURI settings, except \ref curiAllEquipSettings
 * It does not update any CURI settings.
 *
 * \par Example Configuration File Entry
 *
 * \code
    <Equipment EquipmentName="GPIB-4863" Library="gpib4863">
        <CommunicationsList>
            <GPIB_IF PrimaryAddress="17"/>
        </CommunicationsList>
    </Equipment>
 * \endcode
 *
 */
// Copyright (c) 2005, Credence Systems Corporation, ISG Applications
// 
//  gpib4863.cpp :
//  Supports Credence Unified Robot Interface (CURI)
//
// gpib4863.cpp : Defines the communication routines for the DLL.
//

#include <kph2curi_helper.h>
#include <cmos_PrecisionTimer.h>
#include <cmos_curi_barcode.h>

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
	theHandler *handler = new theHandler(ctrl, "GPIB-4863", "1.0");
	return handler;
}

CMOS_CURI_CLEAR_EQUIPMENT curi_clear_equipment(curi::plugins::equipment* thisRobot)
{
    if (NULL == thisRobot) return false;
    delete (theHandler *) thisRobot;
    return true;
}



//---------------- Special defines for debug ------------------------


#define SRQ_QUERY_SITES 0x48
//---------------- Called once to pefomrm driver initilizations -----

kph_return theHandler::kph_init(void)
{
	ph_set_numSites(2);

#if 0 // MCT - will add back switch later
	phWrite("CONFIGURE:INPUT (@1)");
	phWrite("CONFIGURE:INPUT:POLARITY 0");
	phWrite("CONFIGURE:INPUT:HANDSHAKE OFF");

	phWrite("CONFIGURE:OUTPUT (@2:6)");
	phWrite("CONFIGURE:OUTPUT:POLARITY 0");
	phWrite("CONFIGURE:OUTPUT:HANDSHAKE OFF");

	phWrite("CONFIGURE:DATA:PORT2:POLARITY #H00");
	phWrite("CONFIGURE:DATA:PORT2 0");

	phWrite("CONFIGURE:DATA:PORT3:POLARITY #H00");
	phWrite("CONFIGURE:DATA:PORT3 0");

	phWrite("CONFIGURE:DATA:PORT4:POLARITY #H00");
	phWrite("CONFIGURE:DATA:PORT4 0");

	phWrite("CONFIGURE:DATA:PORT5:POLARITY #H00");
	phWrite("CONFIGURE:DATA:PORT5 0");

	phWrite("CONFIGURE:DATA:PORT6:POLARITY #H00");
	phWrite("CONFIGURE:DATA:PORT6 0");

#else

	phWrite("CONFIGURE:INPUT (@1)");
	phWrite("CONFIGURE:INPUT:POLARITY 0");
	phWrite("CONFIGURE:INPUT:HANDSHAKE OFF");

	phWrite("CONFIGURE:OUTPUT (@2:6)");
	phWrite("CONFIGURE:OUTPUT:POLARITY 0");
	phWrite("CONFIGURE:OUTPUT:HANDSHAKE OFF");

	phWrite("CONFIGURE:DATA:PORT2:POLARITY #H00");
	phWrite("CONFIGURE:DATA:PORT2 0");

	phWrite("CONFIGURE:DATA:PORT3:POLARITY #H00");
	phWrite("CONFIGURE:DATA:PORT3 0");

	phWrite("CONFIGURE:DATA:PORT4:POLARITY #H00");
	phWrite("CONFIGURE:DATA:PORT4 0");

	phWrite("CONFIGURE:DATA:PORT5:POLARITY #H00");
	phWrite("CONFIGURE:DATA:PORT5 0");

	phWrite("CONFIGURE:DATA:PORT6:POLARITY #H00");
	phWrite("CONFIGURE:DATA:PORT6 0");
#endif
	phWrite("FORMAT:LISTEN HEX");
	phWrite("FORMAT:TALK HEX");

	phWrite("STATUS:QUESTIONABLE:ENABLE 15");

	phWrite("*SRE 8");
	phWrite("*CLS");

	return 1;
}

//-- Called each time a start is issued from the tester -------------

kph_return theHandler::kph_go(void)
{
	ph_set_subStrateType(SUBSTRATETYPE_TRAY);

	// set the Robot ID if available.
	std::string l_reply("");
	std::string l_cmd("");
	if (ctrl().getS("RobotIDCommand", l_cmd)) {
	    ctrl().curiQuery(l_cmd, l_reply);
	    ctrl().setS("RobotID", l_reply);
	}

	return 1;
}

//--- Called when the tester is ready to test and needs the active site info 

kph_DevEvent theHandler::kph_isReady(int numDuts, int *activeDuts)
{
	int spoll = ph_serial_poll();
	if (spoll != SRQ_QUERY_SITES) {
		static bool firstReady = true;
		if (!firstReady) return DEV_NOT_READY;
		firstReady = false;
	}


	char siteRdyBuf[256];
	phQuery("STAT:QUES:EVENT?", siteRdyBuf, 256);

	if (siteRdyBuf[0] == '0') return DEV_NOT_READY;
	activeDuts[0] = 1;
        std::vector<uint32_t> l_allSites;
        l_allSites.push_back(0);
        getBarcodeHelper().process2DID(l_allSites);

	phWrite("SOURCE:DATA:PORT4 255");

	return DEV_READY;
}

//---- Called when all synchronous sites from GetSitesReady have finished testing

kph_return theHandler::kph_binOut(int nDuts, int *activeDuts, int *isPass, int *hardBin, int *softBin)
{
	char binBuf[256];

#if 0 // MCT - will add back switch later
	sprintf(binBuf, "SOURCE:DATA:PORT2 %d", (0x01 << (hardBin[0] -1)));
	phWrite(binBuf);
//	std::cout << "Bin " << hardBin[0] << " : " << binBuf << std::endl;
	_SLEEP_MSEC_(10);
	phWrite("SOURCE:DATA:PORT2 0");

#else
	int binNo = hardBin[0];
#if 0
	if (binNo > 8) binNo = 8;
#else
	switch (binNo) {
		case 1:
		case 2: binNo = 1;
			break;
		case 3:
		case 4: binNo = 2;
			break;
		case 5:
		case 6: binNo = 3;
			break;
		default: binNo = 4;
	}
#endif
	unsigned char binCh = (~(0x01 << (binNo -1)));
	sprintf(binBuf, "SOURCE:DATA:PORT4 %d", binCh);
//	std::cout << "Bin " << hardBin[0] << " : " << binBuf << std::endl;
	phWrite(binBuf);
	phWrite("SOURCE:DATA:PORT3 1");
	//_SLEEP_SEC_(20);
	_SLEEP_MSEC_(20); // MilliSeconds
	phWrite("SOURCE:DATA:PORT3 0");
//	phWrite("SOURCE:DATA:PORT4 255");
/*
	phWrite("SOURCE:DATA:PORT4 0");
	phWrite("SOURCE:DATA:PORT4 247");
	phWrite("SOURCE:DATA:PORT3 1");
	Sleep(50);
	phWrite("SOURCE:DATA:PORT3 0");
	phWrite("SOURCE:DATA:PORT4 255");
*/
#endif

	return 1;
}


