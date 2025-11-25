/*!
 * \addtogroup tesec9710Driver tesec9710
 * \ingroup curiEquipModules
 *
 * \section curitesec9710Driver tesec9710 Module
 *
 * \par The tesec9710 driver is not available on any Windows Platform.
 *
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH>Communication Layer<TH>Mapping
 * <TR><TD>\ref curiNiGpibComms <TD>No
 * </TABLE><br>
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH colspan="100%">tesec Specific Settings
 * <TR><TH>Setting Token<th>Type</th><TH>Default Value<TH colspan="2">Description
 * <tr><td>CATEGORY_DATA</td><td>string</td><td>32_BIT</td><td>Set to "32_BIT" or "64_BIT", Will be overwrite if queried CATE_NUM? succesfully from the Handler</td></tr>
 * <tr><td>GET LOT START END TIME</td><td>bool</td><td>false</td><td>If true, retrieve lot start and lot end time from Handler</td></tr>
 * <tr><td>USE_DEVICE_AS_LOTID</td><td>bool</td><td>false</td><td>If true, use device name as lot id.</td></tr>
 * </TABLE>
 *
 * \sa \ref curiAllEquipSettings
 *
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH colspan="100%">Settings Retrieved from Robot
 * <TR><TH>Setting Token<th>Type</th><TH>Description
 * <tr><td>Robot ID</td><td>string</td><td>Robot ID</td></tr>
 * <tr><td>LotStartTime</td><td>string</td><td>Lot Start Date and Time in YYMMDDhhmm format</td></tr>
 * <tr><td>LotEndTime</td><td>string</td><td>Lot Start Date and Time in YYMMDDhhmm format</td></tr>
 * </TABLE>
 *
 * \par Example Configuration File Entry
 *
 * \code
     <Equipment EquipmentName="Tesec9710" Library="tesec9710">
        <CommunicationsList>
            <GPIB_IF PrimaryAddress="5"/>
        </CommunicationsList>
        <Settings>
            <ErrorHardBin>0</ErrorHardBin>
            <ErrorSoftBin>9999</ErrorSoftBin>
			<boolSetting token="Equipment Sets Lot ID" value="TRUE"/>
            <stringSetting token="Min Hard Bin" value="1"/>
            <stringSetting token="Max Hard Bin" value="32"/>
			<stringSetting token="Hard Bin Modifier" value="-1"/>
			<stringSetting token="CATEGORY_DATA" value="32_BIT"/>
        </Settings>
    </Equipment>
 
      <Equipment EquipmentName="Tesec9710 64Bins" Library="tesec9710">
        <CommunicationsList>
            <GPIB_IF PrimaryAddress="5"/>
        </CommunicationsList>
        <Settings>
            <ErrorHardBin>0</ErrorHardBin>
            <ErrorSoftBin> 9999</ErrorSoftBin>
			<boolSetting token="Equipment Sets Lot ID" value="TRUE"/>
            <stringSetting token="Min Hard Bin" value="1"/>
            <stringSetting token="Max Hard Bin" value="64"/>
			<stringSetting token="Hard Bin Modifier" value="-1"/>
			<stringSetting token="CATEGORY_DATA" value="64_BIT"/>
        </Settings>
    </Equipment>

    <Equipment EquipmentName="Tesec9710" Library="tesec9710">
        <CommunicationsList>
            <GPIB_IF PrimaryAddress="5"/>
        </CommunicationsList>
        <Settings>
            <ErrorHardBin>0</ErrorHardBin>
            <ErrorSoftBin> 9999</ErrorSoftBin>
			<boolSetting token="Equipment Sets Lot ID" value="TRUE"/>
			<boolSetting token="GET LOT START END TIME" value="TRUE"/>
			<boolSetting token="USE_DEVICE_AS_LOTID" value="TRUE"/>
            <stringSetting token="Min Hard Bin" value="1"/>
            <stringSetting token="Max Hard Bin" value="32"/>
			<stringSetting token="Hard Bin Modifier" value="-1"/>
        </Settings>
    </Equipment>
	
 * \endcode
 *
 */

#include <cmos_curi_platform.h>
#include <cmos_curi_types.h>
#include <cmos_curi_equipment.h>
#include <sstream>
#include <algorithm>
#include <vector>

#define SRQ_VALID			0x40
#define SRQ_INDEX_COMPLETE	0x47
#define SRQ_LOT_END			0x48
#define SRQ_TEST_START		0x49
#define SRQ_LOT_START		0x4a
#define SRQ_TIMEOUT			0x4e
#define SRQ_MARKING_DONE		0x59

typedef enum _CAT_MODE_ {
    PARALLEL_32_BIT,
    PARALLEL_64_BIT		
} categoryMode;

//////////////////////////////////////////////////////////////////////////

class theHandler : public curi::plugins::equipment {
private:
	std::string m_lotname;
	std::string m_devicename;
	std::string m_machinenum;
	std::string m_StartTime;
	std::string m_EndTime;
	int m_numSites;
	bool m_siteCheckComplete;
 	bool m_makeTemplate;
	std::string m_binTemplate;
	uint32_t m_groupSize;
	uint32_t m_bytesPerSite;
	categoryMode m_catMode;
	bool m_bRetest;
	bool m_softBin;
	std::map<int,int> m_ActiveSites;
	uint32_t m_tdSiteCount;
	bool m_bMaxBin64;
	int m_MaxBinPerSite;
	bool m_getCateMax;
	bool m_useDeviceName;

public:
    theHandler(curi::plugins::equipment_controller& cCtrl,
               const std::string& name,
               const std::string& rev);

    bool InitEquipment(void);
    bool StartAutoTest(void);
    bool GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt);
    bool GetActiveSites(i2iMap &activeDuts, InterfaceControlEvent & evt);
    bool BinOut(const binInfoArray& binMap);
    
    bool onLotStart(std::string& lotID, CURI_LONG& lotNumber) {
	if(m_useDeviceName)
		lotID = m_devicename;
	else
		lotID = m_lotname;
	return true;
   }

	bool siteCheck(const std::string& GReply) {
		int i, nX, nY, xSign = 1, ySign = 1, cX, cY, nSites;
		bool horz=true;
		if (m_siteCheckComplete) return true; 
		std::string string1=GReply.substr(1,2);
		std::string string2=GReply.substr(4,2);
		nX=atoi(string1.c_str());
		nY=atoi(string2.c_str());
		if (!nX) nX = 1; // Insure never 0
		if (!nY) nY = 1; // Insure never 0		
		nSites = nX * nY;
		m_numSites=nSites;
		ctrl().sitesSupported(nSites);
		if(ctrl().isMapping()){
			string1=GReply.substr(6,1);
			if (nX > 1) {
			    if (_STRNICMP_(string1.c_str(), "R") == 0) xSign = -1;
			}
			string1=GReply.substr(7,1);	
			if (nY > 1) {
			    if (_STRNICMP_(string1.c_str(), "D") == 0) ySign = -1;
			}
			string1=GReply.substr(8,1);	
			if (_STRNICMP_(string1.c_str(), "Y") == 0) horz=false;
			nSites = nX * nY;
			ctrl().siteOffset(0, 0, 0, 0);

			for (i=1; i<nSites; i++) {
			        if (horz == true) {
			            cX = i%nX;
			            cY = (int)(i/nX);
			        } else {
			            cX = (int)(i/nY);
			            cY = i%nY;
			        }
				ctrl().siteOffset(i, (cX*xSign), (cY*ySign), 0);
			}
		}
		m_siteCheckComplete=true;
		m_makeTemplate = true;
		return m_siteCheckComplete;
	}

	bool makeBinTemplate(uint32_t nSites) {
		m_groupSize = 33;
		m_bytesPerSite = 8;
		m_binTemplate = "";
		uint32_t l_TotalSites=m_numSites;
		
		switch (m_catMode) {
			case PARALLEL_32_BIT: // 32 bit category data
				// 8 sites: "CPccccccccccccccccccccccccccccccccPcccccccccccccccccccccccccccccccc"
				m_groupSize = 33; // P/F byte offset
				m_bytesPerSite = 8; // 8 bytes per site
				break;
			case PARALLEL_64_BIT: // 32 bit category data
				// 8 sites: "CPccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccPcccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccc"
				m_groupSize = 65; // P/F byte offset
				m_bytesPerSite = 16; // 8 bytes per site
				break;
			default: // 8 sites: 32 bit category data
				m_groupSize = 33; // P/F byte offset; 8-byte per site
				m_bytesPerSite = 8;
				break;
		}

		int nGroups = (int)(nSites/4);
		int stripTrailing = 0;//m_tdSiteCount%4;

		//Determine which site to be removed from the binning string
		//There is no need to remove if Site 4 is active.
		bool needStrip=true;
		bool foundActiveSite=false;
		if(m_ActiveSites[m_numSites-1]==1){
			needStrip=false;
			foundActiveSite=true;
		}
		int i=1;
		while((!foundActiveSite)&&(i<m_numSites)){
			if(m_ActiveSites[m_numSites-1-i]==1){
				stripTrailing=i;
				foundActiveSite=true;
			}
			++i;
		}
		if(stripTrailing>4){
			nGroups--;
			stripTrailing-=4;
			l_TotalSites-=4;
		}
		
		if( (l_TotalSites<=4)&&(stripTrailing>2))	stripTrailing=2;//If only 1 DUT, need to send binning length of 2 DUTs
		
		
		if (needStrip) stripTrailing *= m_bytesPerSite;
		m_binTemplate.resize(((m_groupSize * nGroups) - stripTrailing), '@');
		m_makeTemplate = false;
		return (m_binTemplate.length() > 1);
	}
	
	const std::string& binTemplate(uint32_t& groupSize, uint32_t& bytesPerSite) {
		if (m_makeTemplate) makeBinTemplate(ctrl().sitesSupported()); // Should not happen, but to be safe.
		groupSize = m_groupSize;
		bytesPerSite = m_bytesPerSite;
		return m_binTemplate;
	}
};

//////////////////////////////////////////////////////////////////////////

CMOS_CURI_REGISTER_EQUIPMENT curi_register_equipment(curi::plugins::equipment_controller& cCtrl)
{
    theHandler *handler = new theHandler(cCtrl, "Tesec9710", "1.0");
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
    m_MaxBinPerSite=32;
    m_bMaxBin64=false;
    m_numSites = 0;
    m_siteCheckComplete = false;
    m_getCateMax=true;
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
    CURI_LONG l_nSites = 16;
    std::string l_value("");
    m_siteCheckComplete = false;
    m_softBin = false;
    m_bMaxBin64=false;
    m_catMode = PARALLEL_32_BIT;
    m_makeTemplate = true;
    m_getCateMax=true;
    m_useDeviceName=false;
    // Get the number of sites from the configuration
    // siteCheck will reset it as needed
    ctrl().getL("Sites Supported", l_nSites);

    ctrl().sitesSupported(l_nSites);
	if (ctrl().getS("CATEGORY_DATA", l_value)) {
		if (_STRNICMP_("64_BIT", l_value.c_str()) == 0){
		        m_catMode = PARALLEL_64_BIT;
			m_bMaxBin64 = true;
		}
			
	}
	if (ctrl().getS("BIN_TYPE", l_value)) {
		if (_STRNICMP_("soft", l_value.c_str()) == 0) m_softBin = true;
	}
	ctrl().getB("USE_DEVICE_AS_LOTID", m_useDeviceName);
    return true;
}

//////////////////////////////////////////////////////////////////////////
//
// User Start Function
//
//

bool theHandler::StartAutoTest(void)
{
    // As this is a start, lets clear the communications first.
 
    if (!ctrl().clearAllComms()) return false;

     // set the Robot ID if available.
    std::string l_reply("");
    std::string l_cmd("");
    if (ctrl().getS("RobotIDCommand", l_cmd)) {
		ctrl().curiQuery(l_cmd, l_reply);
		ctrl().setS("RobotID", l_reply);
    }
    return true;
}

//////////////////////////////////////////////////////////////////////////
//
// Ready To Test? function.
//
//////////////////////////////////////////////////////////////////////////

bool theHandler::GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt)
{
	CURI_LONG l_spoll = 0;
	std::string reply("");
	bool startNextTest = false;
	bool isLogTime=false;
	if (!ctrl().directCommand("SERIAL_POLL", l_spoll)) return false;

	if ((l_spoll & SRQ_VALID) != SRQ_VALID) return false;
    	
	if(m_getCateMax){
		reply="";
		if(ctrl().curiQuery("CATE_NUM?",reply)){
    			if(_STRNICMP_("64", reply.c_str()) == 0){
			        m_catMode = PARALLEL_64_BIT;
				m_bMaxBin64 = true;
				m_MaxBinPerSite=64;
			}else{
				m_catMode = PARALLEL_32_BIT;
				m_bMaxBin64 = false;
				m_MaxBinPerSite=32;
			}		
    		}
		m_getCateMax=false;
	}
	if (l_spoll == SRQ_LOT_START){
		//Get Lot Start Time
		ctrl().getB("GET LOT START END TIME",isLogTime);
		if(isLogTime)
		{
			reply="";
			ctrl().curiQuery("TIME_LSTART?",reply); 
			ctrl().setS("LotStartTime",reply);
		}
		//Get Multi Site Infomation
		reply="";
		if (!ctrl().curiQuery("G#003", reply)) return false;
		siteCheck(reply);
		
		//Get Machine Number
		reply="";
		if (!ctrl().curiQuery("F", reply)) return false;
		m_machinenum=reply;
		
		//Get Device Name
		reply="";
		if (!ctrl().curiQuery("G", reply)) return false;
		m_devicename=reply;

		//Get Lot Name
		reply="";
		if (!ctrl().curiQuery("g", reply)) return false;
		m_lotname=reply;
		
		evt=START_LOT;
		ctrl().curiWrite("Q"); //Send out Q command to indicate Lot Start Process Completed

	}
	else if (l_spoll == SRQ_INDEX_COMPLETE){

		//Get Active Sites
		startNextTest=GetActiveSites(activeDuts, evt);
		if(startNextTest){
			reply="";
			if (!ctrl().curiQuery("A", reply)) return false;
			m_bRetest= (_STRNICMP_("000001", reply.c_str()) == 0)? true : false;
			if(m_bRetest){
				for(int i=0;i<m_numSites;i++){
					if(m_ActiveSites[i]==1)
						m_ActiveSites[i]=1+1;
				}
			}
			ctrl().curiWrite("T");//Send T command and wait for SRQ(0x49)
		}
	}
	else if (l_spoll == SRQ_MARKING_DONE){
		ctrl().curiWrite("Q");//Index to next test
	}
	else if (l_spoll == SRQ_TEST_START){
		for(int i=0;i<m_numSites;i++){
			activeDuts[i]=m_ActiveSites[i];	
		}
		if(ctrl().isMapping()) {
        		ctrl().mapSiteCoOrds(0,0);
    		}
		evt=START_DEVICE;
	}
	else if (l_spoll ==SRQ_LOT_END){
		ctrl().getB("GET LOT START END TIME",isLogTime);
    		if(isLogTime){
			reply="";
			ctrl().curiQuery("TIME_LEND?",reply);
			ctrl().setS("LotEndTime",reply);
		}
		evt = END_LOT;
	}
	return (evt==START_DEVICE)?true:false;
}



//////////////////////////////////////////////////////////////////////////
//
// Get Active Sites Information
//
/////////////////////////////////////////////////////////////////////////
bool theHandler::GetActiveSites(i2iMap &activeDuts, InterfaceControlEvent & evt)
{

	std::string reply;
    	unsigned char quadSite = 0x0;

	if (!ctrl().curiQuery("O", reply)) return false;   // error sending on-wafer command

    	std::string::size_type pos = 0, sLen = reply.length();
	m_tdSiteCount=0;
	unsigned int n = 0, mask = 0x01;
	for (; pos < sLen; pos++) {
		quadSite = ((unsigned char)reply[pos] & 0x0F);
		if (quadSite) {
			for (n = 0, mask = 0x01; n < 4; n++, mask <<= 1) {
				if (quadSite & mask){
					m_ActiveSites[(((pos)*4)+n)] = 1;
					m_tdSiteCount++;
				}
			}
		}
	}
	m_makeTemplate=true;
	
	if (m_makeTemplate) {
		uint32_t checkSites = reply.length() * 4;
		if ((ctrl().sitesSupported() - checkSites ) >= 4) checkSites = ctrl().sitesSupported(); // delta less than 4
		makeBinTemplate(checkSites); 
	}

    return true;

} // end GetOnwaferInfo


//////////////////////////////////////////////////////////////////////////
//
// User Send Bin Info function
//
//
bool theHandler::BinOut(const binInfoArray& binMap)
{
    uint32_t grp4sites, charPerSite;
	std::string l_binStr("C");


    // determine Marking command mode & set variables
    l_binStr += binTemplate(grp4sites, charPerSite);

 	size_t l_binStrLen = l_binStr.length();
    binInfoArray::const_iterator binIter;


    	for (binIter = binMap.begin(); binIter != binMap.end(); binIter++) {
		int32_t sn = binIter->second.siteNumber;
		int32_t gso = (sn%4);
		size_t l_pfPos = (((int)(sn/4))*grp4sites) + 1; // +1 for "C"
		if (l_pfPos > l_binStrLen) continue;
		if (binIter->second.status != TEST_PASS) l_binStr[l_pfPos] |= (1 << gso);

		//if (m_doCatWithBin) {
		size_t l_binPos = l_pfPos + (charPerSite*gso) + 1; // +1 for Pass/Fail char.
		int32_t bin = (m_softBin ? binIter->second.softBin : binIter->second.hardBin);
    		if (l_binPos >= l_binStrLen) continue;
		size_t offset = (int)(bin/4);
       		if ((l_binPos+offset) >= l_binStrLen) continue;
		if (offset < charPerSite) {
			l_binStr[l_binPos + offset] |= (0x1<<(bin%4));
		}
		

		
	}

	return ctrl().curiWrite(l_binStr);

} // SendBinInfo

