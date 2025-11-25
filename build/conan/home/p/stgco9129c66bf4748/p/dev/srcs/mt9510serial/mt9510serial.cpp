/*!
 * \addtogroup mt9510serialDriver mt9510serial
 * \ingroup curiEquipModules
 *
 * \section curimt9510serialDriver mt9510serial Module
 * \deprecated Use the \ref p849Driver driver instead.
 *
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH>Communication Layer<TH>Mapping
 * <TR><TD>\ref curiSerialComms <TD>No
 * </TABLE><br>
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH colspan="100%">mt9510serial Specific Settings
 * <TR><TH>Setting Token<th>Type</th><TH>Default Value<TH colspan="2">Description
 * <tr><td>Sites Supported</td><td>string</td><td>1</td><td>Number of sites supported</td></tr>
 * </TABLE>
 *
 * \sa \ref curiAllEquipSettings
 *
 * \par Example Configuration File Entry
 *
 * \dontinclude curi_conf.xml
 * \skip <Equipment
 * \skip Library="mt9510serial"
 * \until /Equipment
 *
 */
/*!
 * \file mt9510serial.cpp
 *
 * \copyright 2006, Credence Systems Corporation, Integration Software Group
 *
 * A typical setup in the configuration file would be as follows:
 * \code
    <Equipment EquipmentName="MultiTest 9510" Library="mt9510serial">
        <CommunicationsList>
            <RSR232_IF PORT="1"/>
        </CommunicationsList>
        <Settings>
            <ErrorHardBin> 7 </ErrorHardBin>
            <ErrorSoftBin> 9999 </ErrorSoftBin>
            <stringSetting token="Sites Supported" value="4"/>
            <boolSetting token="Serial Poll Sets Sites Ready" value="true"/>
        </Settings>
    </Equipment>
 * \endcode
 *
 */

#include <cmos_curi_platform.h>
#include <cmos_curi_types.h>
#include <cmos_curi_equipment.h>

#define CHUCK_DOWN 0
#define CHUCK_UP   1

#define SRQ_VALID	  0x40
#define SRQ_SITE_MASK 0x0F
#define CHAR_ENQ (0x05)
#define CHAR_ACK (0x06)
#define CHAR_STX (0x02)
#define CHAR_ETX (0x03)
#define CHAR_NAK (0x0F)
#define MT9510_MAX_SITES (8)
//////////////////////////////////////////////////////////////////////////


class theHandler : public curi::plugins::equipment {
private:
	int32_t localLotId;

public:
    theHandler(curi::plugins::equipment_controller& cCtrl,
               const std::string& name,
               const std::string& rev);

    bool InitEquipment(void);
    bool StartAutoTest(void);
    bool GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt);
    bool BinOut(const binInfoArray& binMap);
	bool onLotStart(std::string& lotID, CURI_LONG& lotNumber);
	std::string convertFromIntToStdStr(int value)
	{
		char buffer[128];
		sprintf(buffer,"%d",value);
		{
			std::string myStdStr = buffer;
			return (myStdStr);
		}
	}
};

//////////////////////////////////////////////////////////////////////////

CMOS_CURI_REGISTER_EQUIPMENT curi_register_equipment(curi::plugins::equipment_controller& cCtrl)
{
    theHandler *handler = new theHandler(cCtrl, "MT9510 Serial", "1.0");
    return handler;
}

CMOS_CURI_CLEAR_EQUIPMENT curi_clear_equipment(curi::plugins::equipment* thisRobot)
{
    if (NULL == thisRobot) return false;
    delete (theHandler *) thisRobot;
    return true;
}

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

theHandler::theHandler(curi::plugins::equipment_controller& cCtrl,
                       const std::string& name,
                       const std::string& rev) : equipment(cCtrl)
{
    driverID(name);
    driverRevision(rev);
}

//////////////////////////////////////////////////////////////////////////
//
// User Initialization function.
//
// Here we query the configuation file to see how many sites the equipment
// supports. If the configuration file does not set teh "Sites Supported"
// setting, the default to single site mode.
//

bool theHandler::InitEquipment(void)
{
  int32_t l_nSites = 1;

  ctrl().sendCuriMessage("Warning","The mt9510serial driver is deprecated and replaced by p849 driver.");

	std::string value;
    // Get the number of sites from the configuration file as there
    // is no way to read it back from the handler.
	if(!ctrl().getS("Sites Supported", value) ) 
		l_nSites =1;
	else
	{
		for(int i=1;i<=MT9510_MAX_SITES;i++) 
			if(convertFromIntToStdStr(i) == value)
				l_nSites = i;
	}
    
    ctrl().sitesSupported(l_nSites);
    // We can use two methods for querying for sites ready, the first is using
    // the serial poll (only if sites supported is 4 or lower), the second is to
    // use the "CE" for MT9510 Serial

    return true;
}

//////////////////////////////////////////////////////////////////////////
//
// User Start Function
//
// As per the mt9510serial, on a start condtion we can issue the "AW!"
// Command.
//

bool theHandler::StartAutoTest(void)
{
    // As this is a start, lets clear the communications first.

    if (!ctrl().clearAllComms()) return false;
    std::string l_reply("");
	std::string buffStd_AW_Cmd("AW");

	if (!ctrl().curiWrite(buffStd_AW_Cmd)) 
		return false;
	return true;
}

//////////////////////////////////////////////////////////////////////////
//
// Ready To Test? function.
//
//

bool theHandler::GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt)
{
	// long l_spoll = 0;

	uint32_t l_sitesReady = 0;

	{ // Use mt9510serial method.
		std::string l_reply("");
		std::string buff_CE_Cmd("CE");

		if (!ctrl().curiQuery(buff_CE_Cmd, l_reply)) 
			return false;

		if(l_reply.length() < 1) 
			return false;
		if(l_reply[1] < '0' || l_reply[1] > '9')
			return false;

		l_sitesReady = (uint32_t)(l_reply[1] - '0') ; // assuming the value is 
															// ascii single value char
		if(l_reply.length() > 1 ) // if there are more than 2 digits in the reply
		{
			if(l_reply[2]>='0' &&l_reply[2]<='9')
				l_sitesReady = (uint32_t)(l_reply[2] - '0')*10 + l_sitesReady;
			if(l_reply.length() > 2)
				if( l_reply[2]>='0' && l_reply[2]<='9')
					l_sitesReady = (uint32_t)(l_reply[3] - '0')*100 + l_sitesReady;
		}
	}

	if (!l_sitesReady) 
			return false;

    i2iMap::iterator dutIter;
    for (dutIter = activeDuts.begin(); dutIter != activeDuts.end(); dutIter++) 
	{
		dutIter->second = 1; // Set active
    }
    evt = START_DEVICE;
    return true; // Get out now.
}


//////////////////////////////////////////////////////////////////////////
//
// User Send Bin Info function
//
// Build up the output buffer using the defined protocol.
//
// eg, site 1, bin 4
//     site 3, bin 2
//
// Output A BIN 4 C BIN 2
//

bool theHandler::BinOut(const binInfoArray& binMap)
{
    char binBuffer[256];

    binInfoArray::const_iterator binIter;

	for (binIter = binMap.begin(); binIter != binMap.end(); binIter++) 
	{
		std::string binOut("");
		std::string l_reply("");
        sprintf(binBuffer, "BA%d,%d,%d",(int)(binIter->second.siteNumber+1),(int)localLotId++, 
			(int)binIter->second.hardBin); 
		binOut += binBuffer;
		if(!ctrl().curiWrite(binOut) )
			return false;
	}	
	return true;
}

bool theHandler::onLotStart(std::string& lotID, CURI_LONG& lotNumber)
{
	localLotId = 0;
    return true;
}
