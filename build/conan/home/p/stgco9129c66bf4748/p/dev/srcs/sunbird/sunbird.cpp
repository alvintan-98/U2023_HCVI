/*!
 * \addtogroup sunbirdDriver sunbird
 * \ingroup curiEquipModules
 *
 * \section curisunbirdDriver sunbird Module
 *
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH>Communication Layer<TH>Mapping
 * <TR><TD>\ref curiNiGpibComms <TD>Yes
 * </TABLE><br>
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH colspan="100%">sunbird Specific Settings
 * <TR><TH>Setting Token<th>Type</th><TH>Default Value<TH colspan="2">Description
 * <tr><td>Site Supported</td><td>long</td><td>8</td><td>Max number of supported sites.</td></tr>
 * </TABLE>
 *
 * \sa \ref curiAllEquipSettings
 *
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH colspan="100%">Settings Retrieved from Robot
 * <TR><TH>Setting Token<th>Type</th><TH>Description
 * <tr><td>Robot ID</td><td>string</td><td>Robot ID</td></tr>
 * <tr><td>HEADS</td><td>string</td><td>Head Number of the Testing Site</td></tr>
 * <tr><td>DEVICEIDS</td><td>string</td><td>IDs of the dies in the Reel</td></tr>
 * </TABLE>
 *
 * \par Example Configuration File Entry
 *
 * \code
     <Equipment EquipmentName="Sunbird" Library="sunbird">
        <CommunicationsList>
            <GPIB_IF PrimaryAddress="5"/>
        </CommunicationsList>
        <Settings>
            <ErrorHardBin>0</ErrorHardBin>
            <ErrorSoftBin>9999</ErrorSoftBin>
	    <boolSetting token="Equipment Sets Lot ID" value="TRUE"/>
	    <boolSetting token="Equipment Sets Map ID" value="TRUE"/>
            <stringSetting token="Min Hard Bin" value="0"/>
            <stringSetting token="Max Hard Bin" value="63"/>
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
#include <cmos_curi_barcode.h>

//////////////////////////////////////////////////////////////////////////

class theHandler : public curi::plugins::equipment {
private:
	std::string m_lotID;
	std::string m_mapID;
	std::string m_sites;
	bool m_softBin;
	std::vector<int>m_TDSites;
	std::vector<int>m_Heads;
	std::vector<std::string>m_DeviceIDs;
	bool m_isWafer;
	bool m_isReel;
	bool m_bRetest;
	SUBSTRATE_TYPE m_substratetype;

public:
    theHandler(curi::plugins::equipment_controller& cCtrl,
               const std::string& name,
               const std::string& rev);

    bool InitEquipment(void);
    bool StartAutoTest(void);
    bool GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt);
    bool BinOut(const binInfoArray& binMap);
    
    bool onLotStart(std::string& lotID, CURI_LONG& lotNumber) {
	lotID = m_lotID;
	return true;
   }
    bool onMapStart(std::string& mapID, CURI_LONG& mapNumber) {
	mapID = m_mapID;
	return true;
   }
   bool SendAck(std::string& str1);
   void parseString(char* str_in,std::vector<int>& temp);
   void parseString(char* str_in,std::vector<std::string>& temp);
};

//////////////////////////////////////////////////////////////////////////

CMOS_CURI_REGISTER_EQUIPMENT curi_register_equipment(curi::plugins::equipment_controller& cCtrl)
{
    theHandler *handler = new theHandler(cCtrl, "Sunbird", "1.0");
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
                       const std::string& rev) : equipment(cCtrl),
    m_lotID(""),
    m_mapID(""),
    m_sites(""),
    m_softBin(false),
    m_isWafer(false),
    m_isReel(false),
    m_bRetest(false),
    m_substratetype(SUBSTRATETYPE_WAFER)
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
    CURI_LONG l_nSites = 8;
    std::string l_value("");
    m_softBin = false;
    // Get the number of sites from the configuration
    ctrl().getL("Sites Supported", l_nSites);

    ctrl().sitesSupported(l_nSites);
    if (ctrl().getS("BIN_TYPE", l_value)) {
	if (_STRNICMP_("soft", l_value.c_str()) == 0) m_softBin = true;
    }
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

    ctrl().mapSubstrateType(m_substratetype);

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
    std::string reply="";
    std::string l_coords,l_deviceIDs,l_heads,l_sites;
    char *ch;
    size_t pos,len;
    int l_isRetest=0;
    m_bRetest=false;
    int idx;
    std::vector<uint32_t> l_allSites;
    if(ctrl().curiRead(reply)){
	if(strncmp(reply.c_str(),"SOL",3)==0){
	    pos=reply.find_last_of('=');
	    len=reply.length();
	    m_lotID=reply.substr((pos+1),(len-pos));
	    SendAck(reply);
	    evt=START_LOT;
	}
	else if(strncmp(reply.c_str(),"EOL",3)==0){
	    SendAck(reply);
	    evt=END_LOT;
	}
	else if(strncmp(reply.c_str(),"SOW",3)==0){
	    m_isWafer=true;
	    pos=reply.find_last_of('=');
	    len=reply.length();
	    m_mapID=reply.substr((pos+1),(len-pos));
	    SendAck(reply);
	    evt=START_MAP;
	}
	else if( (strncmp(reply.c_str(),"EOW",3)==0)||(strncmp(reply.c_str(),"EOR",3)==0) ){
	    SendAck(reply);
	    evt=END_MAP;
	}
	else if(strncmp(reply.c_str(),"SOR",3)==0){
	    m_isReel=true;
	    pos=reply.find_last_of('=');
	    len=reply.length();
	    m_mapID=reply.substr((pos+1),(len-pos));
	    SendAck(reply);
	    evt=START_MAP;
	}
	else if(strncmp(reply.c_str(),"SOT",3)==0){
	    ch=strtok((char *)reply.c_str(),"|");
	    while(ch){
	        if(strncmp(ch,"XY",2)==0)
		    l_coords=std::string(ch);
	        if(strncmp(ch,"ST",2)==0){
		    m_sites=std::string(ch);
	    	    l_sites=std::string(ch);
		}
		if(strncmp(ch,"ID",2)==0){
		    l_deviceIDs=std::string(ch);
		}
		if(strncmp(ch,"HD",2)==0){
		    l_heads = std::string(ch);    
	        }
	        else if(strncmp(ch,"R",1)==0){
		    l_isRetest=1;
		    m_bRetest=true;
		}
		ch=strtok(NULL,"|");
	    } 
	    //Find sites
	    parseString((char*)l_sites.c_str(),m_TDSites);
	    std::vector<int>::iterator it;
	    
	    for(it=m_TDSites.begin();it!=m_TDSites.end();++it){
		activeDuts[*it-1]=1+l_isRetest;
                l_allSites.push_back(*it-1);
		evt=START_DEVICE;
	    }

	    //Store Heads into curi token
	    parseString((char*)l_heads.c_str(),m_Heads);
	    char buff[10];
	    for(unsigned int i=0;i<m_TDSites.size();++i){
		sprintf(buff,"%d",m_Heads[i]);
		ctrl().setS(m_TDSites[i],"HEADS",std::string(buff));
	    }

	    //Find Coordinates for Wafer
	    if(m_isWafer){
		ctrl().isMapping(true);
	        int x = 0;
            int y = 0;
            int firstX = 0;
            int firstY = 0;
		ch=strtok((char*)l_coords.c_str(),"=,");
		idx=0;
		while(ch){
		    if(strncmp(ch,"XY",2)!=0){
			sscanf(ch,"%d:%d",&x,&y);
			if(idx==0){
			    firstX=x;
			    firstY=y;
			}
			if(m_TDSites.size()>1){
			    ctrl().siteOffset(m_TDSites[idx]-1,(x-firstX),(y-firstY),0);
			}
			idx+=1;	
		    }
		    ch=strtok(NULL,",");
		    if(m_TDSites.size()>1)
			ctrl().mapSiteCoOrds(firstX,firstY,0);
		}
	    }
	    if(m_isReel){
		ctrl().isMapping(false);
		parseString((char*)l_deviceIDs.c_str(),m_DeviceIDs);
		std::vector<std::string>::iterator its;
            	for(its=m_DeviceIDs.begin(),it=m_TDSites.begin();its!=m_DeviceIDs.end();++its,++it){
		    ctrl().setDeviceNumber((*it-1),atoi((*its).c_str()));
		    ctrl().setS(*it,"DEVICEIDS",*its);
            	}
	    }
	}
    }
    if(evt==START_DEVICE){
        getBarcodeHelper().process2DID(l_allSites);
    }
    return (evt==START_DEVICE)?true:false;
}



//////////////////////////////////////////////////////////////////////////
//
// User Send Bin Info function
//
//////////////////////////////////////////////////////////////////////////
bool theHandler::BinOut(const binInfoArray& binMap)
{
	char buff[10];
	std::string l_binStr("EOT|");
	l_binStr+=m_sites;
 	
    	binInfoArray::const_iterator binIter;
	
 	size_t l_binStrLen = l_binStr.length();
	
	l_binStr+="|BIN=";
	
    	for (binIter = binMap.begin(); binIter != binMap.end(); binIter++) {
		int32_t bin = (m_softBin ? binIter->second.softBin : binIter->second.hardBin);
		sprintf(buff,"%d,",bin & 0x3F);
		l_binStr+=std::string(buff);
	}
	l_binStrLen = l_binStr.length();
	l_binStr=l_binStr.substr(0,(l_binStrLen-1));
	if(m_bRetest)
	    l_binStr+="|R";
	return ctrl().curiWrite(l_binStr);
} // SendBinInfo


bool theHandler::SendAck(std::string &str1){
	str1+="|ACK";
	return ctrl().curiWrite(str1);
}

void theHandler::parseString(char *str_in,std::vector<int> &temp){
	temp.clear();
	std::string str1(str_in);
	size_t pos=str1.find_last_of('=');
	size_t len=str1.length();
	str1=str1.substr(pos+1,len);
	char *pch=strtok((char*)str1.c_str(),",");
	while(pch){
	    temp.push_back(atoi(pch));
	    pch=strtok(NULL,",");
	}
}


void theHandler::parseString(char *str_in,std::vector<std::string> &temp){
        temp.clear();
        std::string str1(str_in);
        size_t pos=str1.find_last_of('=');
        size_t len=str1.length();
        str1=str1.substr(pos+1,len);
        char *pch=strtok((char*)str1.c_str(),",");
        while(pch){
            temp.push_back(pch);
            pch=strtok(NULL,",");
        }
}
