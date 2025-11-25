/*!
 * \addtogroup takayaDriver takaya
 * \ingroup curiEquipModules
 *
 * \section curitakayaDriver takaya Module
 *
 * \par The takaya driver is not available on any Windows platform.
 *
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH>Communication Layer<TH>Mapping
 * <TR><TD>\ref curiNiGpibComms <TD>Yes
 * </TABLE><br>
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH colspan="100%">takaya Specific Settings
 * <TR><TH>Setting Token<th>Type</th><TH>Default Value<TH colspan="2">Description
 * <tr><td>Attempt Restart During Test</td><td>bool</td><td>FALSE</td><td>
 * During test, if the prober pauses for a long period of time, the tester
 * will try to recover by sending the "T" command again. Use "FALSE" to disable
 * this behavior.</td></tr>
 * <tr><td>MAP_ORIGIN</td><td>string</td><td>"ORIGIN_BOTTOM_LEFT"</td><td>Set to  
 *  "ORIGIN_TOP_LEFT", "ORIGIN_TOP_RIGHT", "ORIGIN_BOTTOM_LEFT", or
 *  "ORIGIN_BOTTOM_RIGHT".</td></tr>
 * </TABLE>
 *
 * \note This driver defaults the "Binning Mode" global setting to "Hex".
 *       The other setting to use for Binning Mode is "Parallel".
 *
 * \sa \ref curiAllEquipSettings
 *
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH colspan="100%">Settings Retrieved from Robot
 * <TR><TH>Setting Token<th>Type</th><TH>Description
 * <tr><td>Wafer Scribe</td><td>string</td><td>Wafer Scribe</td></tr>
 * </TABLE>
 *
 * \par Example Configuration File Entry
 *
 * \code
    <Equipment EquipmentName="Takaya1800W Hex"  Library="takaya" MappingEquipment="TRUE">
        <CommunicationsList>
            <GPIB_IF PrimaryAddress="5">
                <!-- boolSetting token="USE_IBCLR" value="FALSE"/ -->
            </GPIB_IF>
        </CommunicationsList>
        <Settings>
            <ErrorHardBin> 7</ErrorHardBin>
            <ErrorSoftBin> 9999</ErrorSoftBin>
            <boolSetting token="Equipment Sets Lot ID" value="TRUE"/>
            <boolSetting token="Equipment Sets Map ID" value="TRUE"/>
	    <stringSetting token="MAP_ORIGIN" value="ORIGIN_BOTTOM_LEFT"/>
	    <stringSetting token="Hard Bin Modifier" value="-1"/>
	    <!-- When the start button is pressed, the "T" at the end of the sequence, 
                 use the following to enable this first "T" command -->
            <boolSetting token="AutoStart" value="FALSE"/>
	    <!-- During test, if the prober pauses for a long period of time, the tester will try to 
                 recover by sending the "T" command again, this can be enabled with the following setting -->
            <boolSetting token="Attempt Restart During Test" value="FALSE"/>
	    <!--When Bin Mode is Set to Parallel, Disable the Hard Bin Modifier Token above-->
	    <!--stringSetting token="Hard Bin Mode" value="Parallel"/-->
	    <!--stringSetting token="Min Hard Bin" value="1"/>
	    <stringSetting token="Max Hard Bin" value="32"/-->
	    <!--stringSetting token="BIN_TYPE" value="Soft"/-->
        </Settings>
    </Equipment>

    <Equipment EquipmentName="Takaya1800W Parallel"  Library="takaya" MappingEquipment="TRUE">
        <CommunicationsList>
            <GPIB_IF PrimaryAddress="5">
                <!-- boolSetting token="USE_IBCLR" value="FALSE"/ -->
            </GPIB_IF>
        </CommunicationsList>
        <Settings>
            <ErrorHardBin> 7</ErrorHardBin>
            <ErrorSoftBin> 9999</ErrorSoftBin>
            <boolSetting token="Equipment Sets Lot ID" value="TRUE"/>
            <boolSetting token="Equipment Sets Map ID" value="TRUE"/>
	    <stringSetting token="MAP_ORIGIN" value="ORIGIN_BOTTOM_LEFT"/>
	    <!--stringSetting token="Hard Bin Modifier" value="-1"/-->
	    <!-- When the start button is pressed, the "T" at the end of the sequence, 
                 use the following to enable this first "T" command -->
            <boolSetting token="AutoStart" value="FALSE"/>
	    <!-- During test, if the prober pauses for a long period of time, the tester will try to 
                 recover by sending the "T" command again, this can be enabled with the following setting -->
            <boolSetting token="Attempt Restart During Test" value="FALSE"/>
	    <!--When Bin Mode is Set to Parallel, Disable the Hard Bin Modifier Token above-->
	    <stringSetting token="Hard Bin Mode" value="Parallel"/>
	    <!--stringSetting token="Min Hard Bin" value="1"/>
	    <stringSetting token="Max Hard Bin" value="32"/-->
	    <!--stringSetting token="BIN_TYPE" value="Soft"/-->
        </Settings>
    </Equipment>
    
 * \endcode
 *
 */
// takaya.cpp : Defines the initialization routines for the DLL.
//

#include "curi_logging.h"

using namespace curi;
#include <cmos_curi_platform.h>
#include <cmos_curi_types.h>
#include <cmos_curi_equipment.h>
#include <cmos_curi_barcode.h>

#ifdef KALOS_KPH_MODE

#include <kph.h>

int tel_GetCurrentWafer(void);
char *tel_GetCurrentWaferID(char *wafID);
std::string tel_bin_to_str(int bin);//char *tel_bin_to_str(int bin, char *str);
int tel_SetAlarm(void);
int tel_ClearAlarm(void);
int tel_GetWaferSlot(void);
int tel_ChuckUp(void);
int tel_ChuckDown(void);
int tel_UnloadWafer(void);
bool m_binaryBinning = false;
bool m_binHardBin = true;
bool m_passFailOnly =false;
bool m_inProbeWaitPhase =false;
bool m_AutoRestartAttempt = true; 


#else // (!defined(KALOS_KPH_MODE) && (defined(WIN32) || defined(_WINDOWS)))

#include <kph2curi_helper.h>

#define kph_initialize    theHandler::kph_init
#define kph_start         theHandler::kph_go
#define kph_DevReady      theHandler::kph_isReady
#define kph_SendBinInfo   theHandler::kph_binOut
#define tel_bin_to_str	  theHandler::bin_to_str

#define tel_ChuckUp       theHandler::connectDevice
#define tel_ChuckDown     theHandler::disconnectDevice
#define tel_UnloadWafer   theHandler::noop_unload
#define tel_SetAlarm      theHandler::noop_SetAlarm
#define tel_ClearAlarm    theHandler::noop_ClearAlarm
#define tel_GetWaferSetup theHandler::tel_GetWfrSetup
#define tel_GetWaferSlot  theHandler::tel_GetWfrSlot

// Must add these to the callbacks.
#define tel_GetCurrentWafer    theHandler::GetCurrentWaferNumber
#define tel_GetCurrentWaferID    theHandler::GetCurrentWaferID

#define ia_set_GetCurrentWafer_func(a) {}
#define ia_set_GetCurrentWaferID_func(a) {}
//#define ia_set_SetAlarm_func(a) {}
//#define ia_set_ClearAlarm_func(a) {}

curi::Logger *createLogger(curi::plugins::equipment_controller &ctrl)
{
    static Logger *logger(NULL);
    if (!logger)
    {
        std::string equipment_name("");
        bool logging_enable(false);
        ctrl.getB("CURI Logging", logging_enable);
        ctrl.getS("Validated Equipment Name", equipment_name);
        logger = new Logger(logging_enable, equipment_name);
    }
    return logger;
}


class theHandler : public kph_helper {
	std::string m_lotID;
	std::string m_waferID;
	bool m_isEow;
	bool m_firstTestAfterInit;
	bool m_binaryBinning;
	bool m_binHardBin;
	bool m_passFailOnly;
	bool m_inProbeWaitPhase;
	bool m_AutoRestartAttempt;
	int m_mapNumber;
	bool m_needMapNumber;
	std::map<int,int> m_ActiveSites;
	bool m_FirstDie;
	SUBSTRATE_TYPE m_substratetype;

	std::string& ph_set_lotName(char *lotID) 
        {
	    m_lotID = lotID;
	    ctrl().setS("equipLotID", m_lotID); // set the global lotID to this so it can be read at mapStart.
	    return m_lotID; 
	}
	bool ph_EOW(void) {return m_isEow; }
	std::string bin_to_str(int bin);	//char *bin_to_str(int bin, char *str);
	Logger *m_logger;
public:
	theHandler(curi::plugins::equipment_controller& ctrl, const std::string& name, const std::string& rev) : kph_helper(ctrl, name, rev), m_logger(createLogger(ctrl))
 
	{ m_isEow = false; m_lotID = "UnknownLot";m_binaryBinning = true; m_binHardBin = true; m_passFailOnly = false; m_inProbeWaitPhase = false;
	m_AutoRestartAttempt = true;m_mapNumber = 0; m_FirstDie=true;
	m_substratetype = SUBSTRATETYPE_WAFER;
	}

	~theHandler() {
		if (m_logger != NULL)
			delete m_logger;
	}

	kph_return kph_init(void);
	kph_return kph_go(void);
	kph_DevEvent kph_isReady(int numDuts, int *activeDuts);
	kph_return kph_binOut(int nDuts, int *activeDuts, int *isPass, int *hardBin, int *softBin);

	int GetCurrentWaferNumber(void);
	char *GetCurrentWaferID(char *buf);

	int connectDevice(void);
	int disconnectDevice(void);
	int noop_unload(void);
	int noop_SetAlarm(void);
	int noop_ClearAlarm(void);
	kph_return tel_GetWfrSetup();
	kph_return tel_GetWfrSlot();

	bool onLotStart(std::string& lotID, CURI_LONG& lotNumber) {

		Tokens tokens;
		tel_GetWaferSetup();
		if(!m_waferID.empty()) m_lotID=m_waferID;		
		lotID=m_lotID;
		lotNumber=m_mapNumber;
		tokens.push_back("OUT:TRUE");
		m_logger->log(tokens);
		return true;
	}

	bool onMapStart(std::string& mapID, CURI_LONG& mapNumber) {		
		Tokens tokens;
		mapID=m_lotID;
		mapNumber=m_mapNumber;
		m_isEow = false;
		tokens.push_back("OUT:TRUE");
		m_logger->log(tokens);
		return true;
	}
};

CMOS_CURI_REGISTER_EQUIPMENT curi_register_equipment(curi::plugins::equipment_controller& ctrl) 
{
	theHandler *handler = new theHandler(ctrl, "Takaya", "1.0");
	return handler;
}

CMOS_CURI_CLEAR_EQUIPMENT curi_clear_equipment(curi::plugins::equipment* thisRobot)
{
    if (NULL == thisRobot) return false;
    delete (theHandler *) thisRobot;
    return true;
}

#endif

bool scan_xy_string(char *xyStr, int *x, int *y);


#define SRQ_Z_UP_COMPLETE		0x43
#define SRQ_INDEX_COMPLETE		0x47
#define SRQ_LOT_END				0x48
#define SRQ_TEST_PREP_COMPLETE	0x49
#define SRQ_TEST_FIRST_DIE		0x4a
#define SRQ_END_WAFER			0x4b
#define SRQ_PROBER_ASSIST		0x4e
#define SRQ_MARKING_COMPLETE	0x59


static int	maxSpollCount = 20;	// wait for maxSpollCount * timeout(T3s).


/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/

int tel_configGpib(void)
{

#if 0
	gpibConfig(ph_GPIB_dev(), 3, T10s);	  // timeout
	gpibConfig(ph_GPIB_dev(), 4, 1);	  // no EOT on writes
	gpibConfig(ph_GPIB_dev(), 6, 0);	  // no parallel poll
	gpibConfig(ph_GPIB_dev(), 12, 1);	  // EOS detection disabled
	gpibConfig(ph_GPIB_dev(), 13, 0);	  // no EOI with EOS
	gpibConfig(ph_GPIB_dev(), 15, 0xA);   // EOS char = LF
	gpibConfig(ph_GPIB_dev(), 19, 0);	  // gpibRead byte swapping disabled      
	gpibConfig(ph_GPIB_dev(), 20, 0);	  // ibwrt byte swapping disabled
	gpibConfig(ph_GPIB_dev(), 24, 4);	  // serial poll timeout 300 us
#endif
	//    gpibConfig(ph_GPIB_dev(), 13, 1);	  // no EOI with EOS

	return K_OKAY;
}

/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/

kph_return kph_initialize(void)
{
	Tokens tokens;
	//m_FirstDie = false;
	//ia_set_if_config_func(tel_configGpib); // Should be taken care if by kph.dll now
	ia_set_GetCurrentWafer_func(tel_GetCurrentWafer);
	ia_set_GetCurrentWaferID_func(tel_GetCurrentWaferID);

	//ia_set_SetAlarm_func(tel_SetAlarm);// added for alarm, May 25,2004
	//ia_set_ClearAlarm_func(tel_ClearAlarm);// added for alarm, Aug 26,2004

	tokens.push_back("OUT:TRUE");
	m_logger->log(tokens);
	return 1;
}

/**
 * \brief Split a string in a vector of strings.
 *
 * This version splits the input string an ony of the delimiter characters.<br>
 * No character filtering takes place.
 * \param[in]   SplitString    The input string
 * \param[out]  Tokens         The output vector containing the split string
 * \param[in]   Delimiters     The list of charcaters to split the string
 * \retval      Size           The size of the output vector
 * \par   Example:
 * \code
 *
 * string line = "aaa,bbb;ccc";
 * vector<string> m_typeArray;
 * uSYSTEM.Tokenize(line, m_typeArray, ",;");
 *
 * \endcode
*/
unsigned int Tokenize(const std::string& SplitString, std::vector<std::string>& Tokens, const std::string& Delimiters) {
    char * split_str  = new char[SplitString.length()+1];
    char * delimiters = new char[Delimiters.length()+1];
    char * ptr;

    Tokens.clear();
    strcpy (split_str,  (std::string(SplitString).c_str()));
    strcpy (delimiters, (std::string(Delimiters).c_str()));

    ptr = strtok(split_str, delimiters);
    while (ptr != NULL) {
        Tokens.push_back(std::string(ptr));
        ptr = strtok(NULL, delimiters);
    }
    return(Tokens.size());
} // End Tokenize()

/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/

kph_return kph_start(void) { // This function is called when the start button is pressed on Front Panel
	Tokens tokens;
	//char res[512], *p;

	//p = res;

        static bool l_UseRemoteSet = false;
        if(ctrl().getB("Use Remote Start", l_UseRemoteSet)){
            if(l_UseRemoteSet){
                std::string errStr("Use Remote Start is not supported by this driver.\n");
                errStr += "Disable the setting by making it a comment or set it to false.";
                ctrl().sendCuriMessage("ERROR",errStr);
           }
        }

	clearGPIB_buffer();

	std::string strBuf("TRUE");

	ph_set_subStrateType(m_substratetype);

	if (ph_get_kpi_string("Attempt Restart During Test", strBuf)) {
		if (_STRNICMP_("FALSE", strBuf.c_str()) == 0) m_AutoRestartAttempt = false;
	}

	// The default Binning Mode is "Hex" So if it is not defined in curi_conf.xml 
	// the value will be "Hex"
	strBuf = "Hex";
	if (ph_get_kpi_string("Binning Mode", strBuf)) {
		if (_STRNICMP_("Parallel", strBuf.c_str()) == 0) m_binaryBinning = false;  // Checks "Parallel" and "Parallel with bin 0"
		else if (_STRNICMP_("Pass Fail", strBuf.c_str()) == 0) m_passFailOnly = true;
	}

	if (ph_get_kpi_string("BIN_TYPE", strBuf)) {
		if (_STRNICMP_("SOFT", strBuf.c_str()) == 0) m_binHardBin = false;
	}	    
	tokens.push_back("OUT:TRUE");
	m_logger->log(tokens);
	return true;
}
/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/


kph_DevEvent kph_DevReady(int numDuts, int *activeDuts)
{
	Tokens tokens;
	int spoll;
	static char buf[512], *p;
	static int spollCount = 0;
	int l_isRetest = 0;


	spoll = ph_directRSP();
	if ((spoll & SRQ_VALID) != SRQ_VALID) {
		// This ph_serial_poll() does an ibwait, which is helpful to
		// insure the device waits long enough for an answer from
		// the prober.
		spoll = ph_serial_poll();
	}

	if ((spoll & SRQ_VALID) != SRQ_VALID) {
		if (!m_AutoRestartAttempt) {
			tokens.push_back("OUT:DEV_NOT_READY");
			m_logger->log(tokens);
			return DEV_NOT_READY;
		}
		spollCount++;
		// If the number of attempts to communcate with the prober results
		// in no responce more than masxSpollCount times, then send the "T" command
		// to start testing. This command responds with the Z status
		// of the prober over serial poll, and thus should allow for the
		// prober and tester to sync up if the tester misses the LOT START
		// or WAFER START serial poll from the prober.
		//
		if ((spollCount > maxSpollCount) && (ph_EOW() == false)) {
			spollCount = 0;
			if (!m_inProbeWaitPhase) {
				clearGPIB_buffer(); // clear all info before SRQ 49/51
				phWrite("T"); // Send test start signal.
			}
		}
		tokens.push_back("OUT:DEV_NOT_READY");
		m_logger->log(tokens);
		return DEV_NOT_READY;
	}

	spollCount = 0; // Reset here as we have a serial poll.

	switch (spoll) {

case SRQ_MARKING_COMPLETE :
	phWrite("Q");
	tokens.push_back("OUT:DEV_NOT_READY");
	m_logger->log(tokens);
	return DEV_NOT_READY;
	break;
	
case SRQ_LOT_END :
	tokens.push_back("OUT:DEV_END_OF_LOT");
	m_logger->log(tokens);
	return DEV_END_OF_LOT;
	break;

case SRQ_INDEX_COMPLETE :	
	break;

case SRQ_Z_UP_COMPLETE :
	tokens.push_back("OUT:DEV_START_OF_LOT");
	m_logger->log(tokens);
	return DEV_START_OF_LOT;
	break;
	
case SRQ_TEST_FIRST_DIE :
	m_FirstDie=true;
	m_mapNumber=tel_GetWaferSlot();
	tokens.push_back("OUT:DEV_NOT_READY");
	m_logger->log(tokens);
	return DEV_NOT_READY;
	break;

case SRQ_TEST_PREP_COMPLETE :
        static std::vector<uint32_t> l_allSites;
	for (unsigned int index = 0; index < m_ActiveSites.size(); index++) {
		activeDuts[index] = m_ActiveSites[index];
                if(activeDuts[index]>=1){
                    l_allSites.push_back(index);
                }
	}
        getBarcodeHelper().process2DID(l_allSites);
	if(m_FirstDie) m_FirstDie=false;
	tokens.push_back("OUT:DEV_READY");
	m_logger->log(tokens);
	return DEV_READY;
	break;
	
case SRQ_END_WAFER :
	phWrite("U");
#ifndef KALOS_KPH_MODE
	m_isEow = true;
#endif
	tokens.push_back("OUT:DEV_END_OF_WAFER");
	m_logger->log(tokens);
	return DEV_END_OF_WAFER;
	break;

case SRQ_PROBER_ASSIST :
	m_inProbeWaitPhase=true;	
	tokens.push_back("OUT:DEV_NOT_READY");
	m_logger->log(tokens);
	return DEV_NOT_READY;
	break;
	
	
default: 
	tokens.push_back("OUT:DEV_NOT_READY");
	m_logger->log(tokens);
	return DEV_NOT_READY;
	break;
	}

	     // Get the on-wafer codes.
	     //
	if(!m_FirstDie){
	     if (phQuery("O", buf, sizeof(buf)) < 0) {
		     tokens.push_back("OUT:DEV_COMM_ERROR");
		     m_logger->log(tokens);
		     return DEV_COMM_ERROR;
	     }

	     int i;
	     char mask;

	     p = buf;

	     for (i = 0, mask=0x01; i < numDuts; i++, mask<<=1) {
		     if (mask & 0x10) {
			     mask = 0x01;
			     p++;
		     }

		     if (*p & mask) {
			     //activeDuts[i] = 1 + l_isRetest;
			     m_ActiveSites[i] = 1 + l_isRetest;
		     }
	     }


	     if (phQuery("A", buf, sizeof(buf)) < 0) {
		     return DEV_COMM_ERROR;
	     }

	     int curX = 0, curY = 0;

	     if (scan_xy_string(buf, &curX, &curY)) {
		     ph_set_xy(curX, curY);
	     }

	     phWrite("T"); //Send T command and wait for pass through
	}
	tokens.push_back("OUT:DEV_NOT_READY");
	m_logger->log(tokens);
	return DEV_NOT_READY;

}


// 257 (0x101) comes to replace previously set value 256, because while being ok for binary binning mmode
// in parellel mode 256 (0x100) is a legal value for bin #8. Not fit to use for "not set bin".
// The value 257 is greater than max bin number supported by format in binary binning mode, and (0x101) is not legal 
// bin number in parallel binning mode. Si, it is safe to use it as an indication of "not set bin". (aararaty)
static const int BIN_NOT_SET = 0x257;

/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/

std::string tel_bin_to_str(int bin){
	std::string binStr="@@@@@@@@";
	unsigned int sendBin=bin;

#if 0  // Shifting left is being done in binModifier (cmos_curi_settings_siteControl.cpp) by setting "Hard Bin Modifier" to 1 in curi_conf.xml.
	   // Otherwise it causes bin #0 to be lost in parallel (non-binary) mode.
	if (m_binaryBinning) {
		sendBin = bin;
	} 
	
	else {
		//as per andrew, the non-binary binning,the core/native processed already, eg, hbin30 from Unison.
		//the bin will be 536870912, ie, 0010 0000 0000 0000 0000 0000 0000 0000; need to shift left by one,then can use the binnary algo below!!
		sendBin = bin << 1;
	}
#endif

	for(unsigned int i=0; i<8; i++, sendBin >>= 4) {
		binStr[i] = (0x40 | (sendBin & 0x0F));
	}	
			
	
	if (bin == BIN_NOT_SET){
		binStr="";
	}
	return binStr;	
}

/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/

kph_return kph_SendBinInfo(int nDuts, int *activeDuts, int *isPass, int *hardBin, int *softBin)
{
	Tokens tokens;
	int i;
	std::string new_buf = "";
	
	if (!m_passFailOnly) {
		new_buf = "C";
	}
	else{                 
		new_buf = "c";	
	}
	
	if (nDuts == 1) {
		if (!m_passFailOnly) {
			new_buf = new_buf + "@" + tel_bin_to_str((m_binHardBin ? hardBin[0] : softBin[0]));
		}
		else {
			new_buf = new_buf + "@";
		}
		
		if ((activeDuts[0] < 1) || (isPass[0] < 1)) {
			new_buf.at(1)|= 0x01; //at will be same as vector access, start from 0 index
		}
		phWrite(const_cast<char*>(new_buf.c_str()));
		return K_OKAY;
	}

	// From here on it is for multi-site.
	int probeSite = 0;
	int bins[4], ii;
	
	int j = nDuts/4;
	if(nDuts % 4){
		j++;
	}

	for (i = 0; i < j; i++) {
		new_buf = new_buf + "@";// pass/fail Byte. init, 0100 0000 4LSB all 0, means all pass. 
		
		for (ii = 0; ii < 4; ii++, probeSite++) {
			
			bins[ii]=0; //init all the 4 sites to bin 0 first.
			
			if (probeSite >= nDuts) {
				bins[ii] = BIN_NOT_SET; //updated to BIN_NOT_SET if they are NOT active sites
			}
			else {
				if (isPass[probeSite] < 1){  //<1 means they are failed 
					new_buf.at(new_buf.length()-1) |= (0x01 << ii); //failed suppose to be 1;
				}
				bins[ii] = (m_binHardBin ? hardBin[probeSite] : softBin[probeSite]); //update to 0 (unison) if they are NOT tested sites.
			}
		}

		if (!m_passFailOnly) {
			new_buf = new_buf +tel_bin_to_str(bins[0])+tel_bin_to_str(bins[1])+tel_bin_to_str(bins[2])+tel_bin_to_str(bins[3]);
		}
	}

	phWrite(const_cast<char*>(new_buf.c_str()));
	tokens.push_back("OUT:K_OKAY");
	m_logger->log(tokens);
	return K_OKAY;

} // SendBinInfo

/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/


int tel_ChuckUp(void)
{
	//if (phWrite("Z") < 0) {
	//	return K_DEV_COMM_ERR;
	//}
	return K_OKAY;

} // end tel_ChuckUp


/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/

int tel_ChuckDown(void)
{
	if (phWrite("D") < 0) {
		return K_DEV_COMM_ERR;
	}
	return K_OKAY;

} // end tel_ChuckDown



/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/
int tel_UnloadWafer(void)
{

	if (phWrite("U") < 0) return K_DEV_COMM_ERR;

	return K_OKAY;

} // end tel_UnloadWafer


/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/
int tel_GetCurrentWafer(void)
{
	return m_mapNumber;	
} // end DLGetCurrentWafer


/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/
int tel_GetWaferSlot(void)
{
	char buf[256];
	int waf = 0;

	// Get the cassette slot number now.
	if (phQuery("S", buf, sizeof(buf)) < 0) return K_DEV_COMM_ERR;
	char slotBuf[8], wafRem[8], cas1, cas2;
	slotBuf[0] = buf[0]; slotBuf[1] = buf[1]; slotBuf[2] = '\0';
	wafRem[0] = buf[2]; wafRem[1] = buf[3]; wafRem[2] = '\0';
	cas1 = buf[4];
	cas2 = buf[5];

	int cas = 0;
	if (cas1 == '2') cas = 1;
	else if (cas2 == '2') cas = 2;

	int sl = atoi(slotBuf);
	ph_set_cassette_slot(cas, sl);

	int wr = atoi(wafRem);

	ph_set_numWafers(wr);

	waf = sl;
	
	phWrite("Z");
	
	return waf;
}

/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:

*
*    EXAMPLE:
*
\******************************************************************************/
char *tel_GetCurrentWaferID(char *buf)
{
	static char wafFailed[] = "Unknown Wafer";

	// Retrieve from m_waferID
	if(!m_waferID.empty()){
		strcpy(buf,m_waferID.c_str());
	}else{
		strcpy(buf,wafFailed);
	}
	return buf;
} // end DLGetCurrentWaferID



bool scan_xy_string(char *xyStr, int *x, int *y)
{
	if (!xyStr) return false;

	int len = strlen(xyStr);

	if (len < 6) return false;

	char xS[32], yS[32], *p;

	strcpy(xS, xyStr);
	p = xS;

	if ((*p == '-') || (*p == '+')) p++;

	p+= 3;

	strcpy(yS, p);
	*p = '\0';

	*x = atoi(xS);
	*y = atoi(yS);

	return true;
}


/******************************************************************************\
*
*    FUNCTION:	tel_SetAlarm
*
*    PURPOSE:	Set Alarm on Prober	
*    
*    INPUTS:	None
*
*    RETURNS:	K_OKAY, K_ERROR
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/

// added for alarm, May 25,2004

int tel_SetAlarm(void)
{
	if (phWrite("e") < 0) {
		return K_DEV_COMM_ERR;
	}

	return K_OKAY;

} // end tel_SetAlarm

int tel_ClearAlarm(void)
{
	clearGPIB_buffer();
	if (phWrite("T") < 0) {
		return K_DEV_COMM_ERR;
	}

	return K_OKAY;
}

/******************************************************************************\
*
*    FUNCTION:	tel_GetWaferSetup
*
*    PURPOSE:	Get Machine ID, softeare version and wafer setup information	
*    
*    INPUTS:	None
*
*    RETURNS:	true
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/
kph_return tel_GetWaferSetup(void)
{
    Tokens tokens;
    char res[512], *p, buf[512];
    p = res;
    int xr,yr,l_numSites = 0;
    DI_WAFER_ORIGIN l_origin = ORIGIN_TOP_LEFT;


    std::string strBuf("TRUE");

    if (ph_get_kpi_string("MAP_ORIGIN", strBuf)) {
	if      (_STRNICMP_("ORIGIN_TOP_LEFT", strBuf.c_str()) == 0) l_origin = ORIGIN_TOP_LEFT;
	else if (_STRNICMP_("ORIGIN_TOP_RIGHT", strBuf.c_str()) == 0) l_origin = ORIGIN_TOP_RIGHT;
	else if (_STRNICMP_("ORIGIN_BOTTOM_LEFT", strBuf.c_str()) == 0) l_origin = ORIGIN_BOTTOM_LEFT;
	else if (_STRNICMP_("ORIGIN_BOTTOM_RIGHT", strBuf.c_str()) == 0) l_origin = ORIGIN_BOTTOM_RIGHT;
    }

    ph_set_origin(l_origin);

    //
    // Get the wafer parameters
    //

    if (phQuery("G", res, sizeof(res)) < 0) {
        tokens.push_back("OUT:FASLE");
        m_logger->log(tokens);
        return false;
    }

    p = res;

    strncpy(buf, p, 20);

    buf[20] = '\0';
    m_waferID=buf;
    ph_set_lotName(buf);	
    ph_set_waferName(buf);
    ctrl().setS("Wafer Scribe", buf);

    // This string can also be a TEL device setup, so pass as hidden
    // string to datalogger.
    kph_dlog_key_value("WAFER_SETUP_NAME", buf);

    p+= 20;


    switch (*p) {
    case '4' : ph_set_waferSize(WAFER_SIZE_4); break;
    case '5' : ph_set_waferSize(WAFER_SIZE_5); break;
    case '6' : ph_set_waferSize(WAFER_SIZE_6); break;
    case '8' : ph_set_waferSize(WAFER_SIZE_8); break;
    case '9' : ph_set_waferSize(WAFER_SIZE_9); break;
    case 'A' : ph_set_waferSize(WAFER_SIZE_10); break;
    case 'B' : ph_set_waferSize(WAFER_SIZE_11); break;
    case 'C' : ph_set_waferSize(WAFER_SIZE_12); break;
    default  : ph_set_waferSize(WAFER_SIZE_UNDEFINED);
    }

    p++;

    switch (*p) {
    case '0' : ph_set_waferFlat(FLAT_TOP);      break;
    case '3' : ph_set_waferFlat(FLAT_RIGHT);    break;
    case '5' : ph_set_waferFlat(FLAT_BOTTOM);   break;
    case '7' : ph_set_waferFlat(FLAT_LEFT);     break;
    default  : ph_set_waferFlat(FLAT_UNDEFINED);
    }

    p++;

    int val;

    strncpy(buf, p, 5);
    buf[5] = '\0';
    xr = atoi(buf); // Was looking at atoi(p), should be buf

    p+= 5;
    strncpy(buf, p, 5);
    buf[5] = '\0';
    yr = atoi(buf); // Was looking at atoi(p), should be buf

    ph_setDieSize(xr, yr);


    p+= 5;
    strncpy(buf, p, 3);
    buf[3] = '\0';
    val = atoi(buf); // Was looking at atoi(p), should be buf

    ph_setOverDrive(val);

    p+= 3;
    strncpy(buf, p, 2);
    buf[2] = '\0';
    ph_set_edgeCorrection(buf);

    p+= 2;
    strncpy(buf, p, 1);
    buf[1] = '\0';
    ph_set_consecFailMode(buf);
    p++;

    strncpy(buf, p, 2);
    buf[2] = '\0';
    val = atoi(buf);
    ph_set_consecFailCount(val);


    p+= 2;

    ph_set_consecFailSkip((int)(*p));

    p++;

    strncpy(buf, p, 3);
    buf[3] = '\0';
    xr = atoi(buf);
    p+= 3;

    strncpy(buf, p, 3);
    buf[3] = '\0';
    yr = atoi(buf);
    p+= 3;
    //
    // The preset is over-riding the center co-ords for wafermap
    // offseting! Remove reference to this.
    //
    //    ph_set_presetXY(xr, yr);

    p+=15; // Skip Dummy "0"'s

    //
    // Now Check the multi-die portion of the string.
    //
    if (*p == '0') { // Single die.
	ph_make_offset_table(1);
    }
    else if (*p == '1') { // standard multiDie with location code.
	int mode, loc, ch2loc;

	p++;
	mode = (int)((*p) - '0');
	p++;

	strncpy(buf, p, 2);
	buf[2] = '\0';
	loc = atoi(buf);
	p+= 2;

	if (*p == '0') ch2loc = 0;
	else ch2loc = 1;

	l_numSites=mode;
	switch (mode) {
	case 2 : 
	    if (ch2loc) loc += 4;
	    switch (loc) {
	    case 1: 
		ph_set_dieConfig(DI_2_DIAG_TL); 
		ph_make_offset_table(2, 1, -1);
		break;
	    case 2: 
		ph_set_dieConfig(DI_2_VERT_T);  
		ph_make_offset_table(2, 0, -1);
		break;
	    case 3: 
		ph_set_dieConfig(DI_2_DIAG_TR); 
		ph_make_offset_table(2, -1, -1);
		break;
	    case 4: 
		ph_set_dieConfig(DI_2_HORZ_R); 
		ph_make_offset_table(2, -1, 0);
		break;
	    case 5: 
		ph_set_dieConfig(DI_2_DIAG_BR); 
		ph_make_offset_table(2, -1, 1);
		break;
	    case 6:
		ph_set_dieConfig(DI_2_VERT_B); 
		ph_make_offset_table(2, 0, 1);
		break;
	    case 7: 
		ph_set_dieConfig(DI_2_DIAG_BL); 
		ph_make_offset_table(2, 1, 1);
		break;
	    case 8: 
		ph_set_dieConfig(DI_2_HORZ_L); 
		ph_make_offset_table(2, 1, 0);
		break;
	    case 11:
		ph_make_offset_table(2, -2, -1);
		break;
	    case 12:
		ph_make_offset_table(2, -2, 1);
		break;
	    case 13:
		ph_make_offset_table(2, 2, 1);
		break;
	    case 14:
		ph_make_offset_table(2, 2, -1);
		break;
	    case 15:
		ph_make_offset_table(2, 1, -2);
		break;
	    case 16:
		ph_make_offset_table(2, -1, -2);
		break;
	    case 17:
		ph_make_offset_table(2, -1, 2);
		break;
	    case 18:
		ph_make_offset_table(2, 1, 2);
		break;
	    default :
		break;
	    }
	    break; // case 2

	case 3:	{   // SPR 162546:
				// (see comments about same SPR above)
				char ares[30];
				int CH1_Position = 0;  // default LeftCH1  or  UpperCH1
			    if (0 <= phQuery("?aAD005", ares, sizeof(ares)))
				{
					char* ptr = ares;
					// Find third comma
					int nCommas = 0;
					while(*ptr   &&   nCommas < 3)
					{
						if(*ptr  &&  *ptr == ',')
							++nCommas;

						++ptr;
					}

					if(nCommas == 3)
					{
						CH1_Position = (*ptr - '0');
					}
				}

				switch (loc)
				{
					case 9:  if(CH1_Position == 0   ||   CH1_Position == 1)
							     ph_make_offset_table(3, 1, 0, 2, 0);      // Left  CH1
							 else
							     ph_make_offset_table(3, -1, 0, -2, 0);    // Right CH1
							 break;

					case 10: if(CH1_Position == 0   ||   CH1_Position == 2)
							     ph_make_offset_table(3, 0, 1, 0, 2);      // Upper CH1
							 else
							     ph_make_offset_table(3, 0, -1, 0, -2);    // Lower CH1
							 break;
					default: ;
				}
			}

	    break; // case 3

	case 4:
	    switch (loc) {
	    case 9: 
		ph_set_dieConfig(DI_4_HORZ_L); 
		ph_make_offset_table(4, 1, 0, 2, 0, 3, 0);
		break;
	    case 10: 
		ph_set_dieConfig(DI_4_VERT_B); 
		ph_make_offset_table(4, 0, 1, 0, 2, 0, 3);
		break;
	    case 16: 
		ph_set_dieConfig(DI_4_VERT_T); 
		ph_make_offset_table(4, 0, -1, 0, -2, 0, -3);
		break;
	    case 18: 
		ph_set_dieConfig(DI_4_HORZ_R); 
		ph_make_offset_table(4, -1, 0, -2, 0, -3, 0);
		break;
		// The following are taken from GPIB manual Ref: 3297-420003-28, Dec 15 2005, pg 20, 21
	    case 25: 
		ph_make_offset_table(4, 1, 0, 0, -1, 1, -1);
		break;
	    case 26: 
		ph_make_offset_table(4, 0, -1, 1, 0, 1, -1);
		break;
	    case 27: 
		ph_make_offset_table(4, 1, 0, 0, 1, 1, 1);
		break;
	    case 28: 
		ph_make_offset_table(4, 0, 1, 1, 0, 1, 1);
		break;
	    case 29: 
		ph_make_offset_table(4, -1, 0, 0, -1, -1, -1);
		break;
	    case 30: 
		ph_make_offset_table(4, 0, -1, -1, 0, -1, -1);
		break;
	    case 31: 
		ph_make_offset_table(4, -1, 0, 0, 1, -1, 1);
		break;
	    case 32: 
		ph_make_offset_table(4, 0, 1, -1, 0, -1, 1);
		break;
	    case 33: 
		ph_make_offset_table(4, 1, -1, 2, -2, 3, -3);
		break;
	    case 34: 
		ph_make_offset_table(4, 1, 1, 2, 2, 3, 3);
		break;
	    case 35: 
		ph_make_offset_table(4, -1, -1, -2, -2, -3, -3);
		break;
	    case 36: 
		ph_make_offset_table(4, -1, 1, -2, 2, -3, 3);
		break;
	    default :
		break;
	    }

	    break; // case 4

	case 8:
	    switch (loc) {
	    case 15: 
		ph_set_dieConfig(DI_8_VERT_B); 
		ph_make_offset_table(8, 0, 1, 0, 2, 0, 3, 0, 4, 0, 5, 0, 6, 0, 7);
		break;
	    case 17: 
		ph_set_dieConfig(DI_8_HORZ_L); 
		ph_make_offset_table(8, 1, 0, 2, 0, 3, 0, 4, 0, 5, 0, 6, 0, 7, 0);
		break;
	    case 19: 
		ph_set_dieConfig(DI_8_HORZ_R); 
		ph_make_offset_table(8, -1, 0, -2, 0, -3, 0, -4, 0, -5, 0, -6, 0, -7, 0);
		break;
	    case 20: 
		ph_set_dieConfig(DI_8_VERT_T); 
		ph_make_offset_table(8, 0, -1, 0, -2, 0, -3, 0, -4, 0, -5, 0, -6, 0, -7);
		break;
	    case 33: 
		ph_make_offset_table(4, 1, -1, 2, -2, 3, -3, 4, -4, 5, -5, 6, -6, 7, -7);
		break;
	    case 34: 
		ph_make_offset_table(4, 1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 6, 7, 7);
		break;
	    case 35: 
		ph_make_offset_table(4, -1, -1, -2, -2, -3, -3, -4, -4, -5, -5, -6, -6, -7, -7);
		break;
	    case 36: 
		ph_make_offset_table(4, -1, 1, -2, 2, -3, 3, -4, 4, -5, 5, -6, 6, -7, 7);
		break;
	    default :
		break;
	    }
	    break; // case 8
	default :
	    break; // switch mode

	}

	// Check for translation requirements on location code settings, this is
	// not needed for ML codes as they are already translated by the prober.

	int32_t l_xTrans = 1, l_yTrans = 1;
	switch (l_origin) {
	case ORIGIN_TOP_LEFT:
	    l_xTrans = 1;
	    l_yTrans = -1;
	    break;
	case ORIGIN_TOP_RIGHT:
	    l_xTrans = -1;
	    l_yTrans = -1;
	    break;
	case ORIGIN_BOTTOM_LEFT:
	    l_xTrans = 1;
	    l_yTrans = 1;
	    break;
	case ORIGIN_BOTTOM_RIGHT:
	    l_xTrans = -1;
	    l_yTrans = 1;
	    break;
	case ORIGIN_UNDEFINED:
	    break;
	}
	ph_set_xy_translation(l_xTrans, l_yTrans);

    }  // end else if *p == '1'

    if(m_FirstDie){
	 if (phQuery("O", buf, sizeof(buf)) < 0) {
		 tokens.push_back("OUT:DEV_COMM_ERROR");
		 m_logger->log(tokens);
		 return DEV_COMM_ERROR;
	 }

	 int i;
	 char mask;

	 p = buf;

	 for (i = 0, mask=0x01; i < l_numSites; i++, mask<<=1) {
		 if (mask & 0x10) {
			 mask = 0x01;
			 p++;
		 }

		 if (*p & mask) {
			 //activeDuts[i] = 1 + l_isRetest;
			 m_ActiveSites[i] = 1;// + l_isRetest;
		 }
	 }


	 if (phQuery("A", buf, sizeof(buf)) < 0) {
		 tokens.push_back("OUT:DEV_COMM_ERROR");
		 m_logger->log(tokens);
		 return DEV_COMM_ERROR;
	 }

	 int curX = 0, curY = 0;

	 if (scan_xy_string(buf, &curX, &curY)) {
		 ph_set_xy(curX, curY);
	 }

	 phWrite("T"); //Send T command and wait for pass through
    }  

    tokens.push_back("OUT:TRUE");
    m_logger->log(tokens);
    return true;
}

