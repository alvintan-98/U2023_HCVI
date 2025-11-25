/*!
 * \addtogroup delta_1688Driver delta_1688
 * \ingroup curiEquipModules
 *
 * \section curidelta_1688Driver delta_1688 Module
 *
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH>Library<TH>Communication Layer<TH>Mapping
 * <TR><TD>delta_1688<TD>\ref curiSerialComms <TD>no
 * </TABLE><br>
 * 
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH colspan="100%">delta_1688 Specific Settings
 * <TR><TH>Setting Token       <th>Type</th><TH>Default Value<TH colspan="2">Description
 * <tr><td>Sites Supported</td><td>long</td><td>8</td><td>Max number of supported sites.</td></tr>
 * </TABLE>
 *
 * \sa \ref curiAllEquipSettings
 *
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH colspan="100%">Settings Retrieved from Robot
 * <TR><TH>Setting Token<th>Type</th><TH>Description
 * <tr><td>Handler ID</td><td>string</td><td>Handler ID</td></tr>
 * </TABLE>
 *
 * \par Serial Configuration file entry
 *
 * \code
    <Equipment EquipmentName="Delta 1688" Library="delta_1688">
        <CommunicationsList>
            <RS232_IF>
                <Settings>
                    <!-- stringSetting token="Port" value="/dev/ttyS1"/ -->
                    <stringSetting token="BAUD" value="9600"/>
                    <stringSetting token="Parity" value="NONE"/>
                    <stringSetting token="StopBit" value="ONE"/>
                    <stringSetting token="DataSize" value="8"/>
                    <stringSetting token="Timeout" value="500"/>
                    <boolSetting token="STX ETX" value="TRUE"/>
                    <stringSetting token="Termination" value=""/>
                    <!--stringSetting token="Termination" value=""/-->
                </Settings>
            </RS232_IF>
        </CommunicationsList>
        <Settings>
            <ErrorHardBin> 7</ErrorHardBin>
            <ErrorSoftBin> 9999</ErrorSoftBin>
            <stringSetting token="Sites Supported" value="2"/>
        </Settings>
    </Equipment>
 * \endcode
 *
 */


#include <cmos_curi_platform.h>
#include <cmos_curi_types.h>
#include <cmos_curi_equipment.h>
#include <sstream>



class theHandler : public curi::plugins::equipment {
private:

public:
    theHandler(curi::plugins::equipment_controller& cCtrl,
               const std::string& name,
               const std::string& rev);

    bool InitEquipment(void);
    bool ShutdownEquipment(void);
    bool StartAutoTest(void);
    bool GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt);
    bool BinOut(const binInfoArray& binMap);
};

CMOS_CURI_REGISTER_EQUIPMENT curi_register_equipment(curi::plugins::equipment_controller& cCtrl)
{
    theHandler *handler = new theHandler(cCtrl, "Delta 1688", "1.0");
    return handler;
}

CMOS_CURI_CLEAR_EQUIPMENT curi_clear_equipment(curi::plugins::equipment* thisRobot)
{
    if (NULL == thisRobot) return false;
    delete (theHandler *) thisRobot;
    return true;
}


//////////////////////////////////////////////////////////////////////////
theHandler::theHandler(curi::plugins::equipment_controller& cCtrl,
                       const std::string& name,
                       const std::string& rev) : equipment(cCtrl)
{
    driverID(name);
    driverRevision(rev);
}

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

bool theHandler::InitEquipment(void)
{
    CURI_LONG value = 8, l_nSites = 8; // Default to 8 site if not set
    if (ctrl().getL("Sites Supported", value)) {
        l_nSites = value;
    }
    ctrl().sitesSupported(l_nSites);

    return true;
}

bool theHandler::ShutdownEquipment(void)
{
    return true;
}

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

bool theHandler::StartAutoTest(void)
{

    std::string reply("");

    if (ctrl().curiQuery("CD", reply)) {
        if (reply.length() > 0) ctrl().setS("Handler ID", reply);
    }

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
//////////////////////////////////////////////////////////////////////////

bool theHandler::GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt)
{
    std::string reply("");

    if (ctrl().curiQuery("CE", reply)) {
        if (reply.length() < 1) return false;
    } else return false;


    // Lets read the sites that are ready.
    std::string::size_type l_startSite = 0, l_endSite = std::string::npos; 

    do {
        l_endSite = reply.find_first_of(";", l_startSite); // was " ,;"
        int32_t l_site = 0;
        if (1 == sscanf(reply.substr(l_startSite, l_endSite).c_str(), "%d", & l_site)) {
            activeDuts[l_site-1] = 1;
            evt = START_DEVICE;
        }
        l_startSite = l_endSite+1;
    }while (l_endSite != std::string::npos);


    return(START_DEVICE == evt);
}

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

bool theHandler::BinOut(const binInfoArray& binMap)
{ // Switched binning to direct "BA" command instead of indirect "AE " GPIB command.
    binInfoArray::const_iterator binIter;

    bool ok = true;
    std::string l_bin("BA");

    char binBuf[256];
    memset(binBuf, 0, sizeof(binBuf));
    bool sep = false;

    for (binIter = binMap.begin(), sep = false; binIter != binMap.end(); binIter++, sep = true) {
        binBuf[0] = '\0';
        sprintf(binBuf,  "%d,%d,%d",static_cast<int32_t>(binIter->second.siteNumber+1), static_cast<int32_t>(binIter->second.siteNumber+1) , static_cast<int32_t>(binIter->second.hardBin));

        if (sep) l_bin += ";";

        l_bin += binBuf;
    }

    if (ok) ok = ctrl().curiWrite(l_bin);

    return ok;
}
