/*!
 * \addtogroup aetrium_55vxMemsDriver aetrium_55VxMems
 * \ingroup curiEquipModules
 *
 * \section curiaetrium_55vxMemsDriver aetrium_55vxMems Module
 *
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH>Communication Layer<TH>Mapping
 * <TR><TD>\ref curiNiGpibComms <TD>No
 * </TABLE><br>
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH colspan="100%">aetrium_55vxMems Specific Settings
 * <TR><TH>Setting Token<th>Type</th><TH>Default Value<TH colspan="2">Description
 * <tr><td>Sites Supported</td><td>long</td><td>8</td><td>Number of sites supported by handler.</td></tr>
 * <tr><td>Serial Poll Mode</td><td>bool</td><td>true</td><td>True if using Serial Poll to check for SOT available.</td></tr>
 * </TABLE>
 *
 * \sa \ref curiAllEquipSettings
 *
 * \par Example Configuration File Entry
 *
 * \code
    <Equipment EquipmentName="Aetrium 55Vx MEMS MS" Library="aetrium_55vxMems">
        <CommunicationsList>
            <GPIB_IF PrimaryAddress="10"/>
            <!--GPIB_IF PrimaryAddress="10" termination="\n"-->  <!-- change the termination character if needed (comment out the line above) /-->
        </CommunicationsList>
        <Settings>
            <ErrorHardBin>0</ErrorHardBin>
            <ErrorSoftBin> 9999</ErrorSoftBin>
            <stringSetting token="Min Hard Bin" value="1"/>
            <stringSetting token="Max Hard Bin" value="15"/>
        </Settings>
    </Equipment>

    <Equipment EquipmentName="Aetrium 55Vx MEMS SP" Library="aetrium_55vxMems">
        <CommunicationsList>
            <GPIB_IF PrimaryAddress="10"/>
        </CommunicationsList>
        <Settings>
            <ErrorHardBin>0</ErrorHardBin>
            <ErrorSoftBin> 9999</ErrorSoftBin>
            <stringSetting token="Min Hard Bin" value="1"/>
            <stringSetting token="Max Hard Bin" value="15"/>
            <boolSetting token="Serial Poll Mode" value="FALSE"/>
        </Settings>
    </Equipment>
 * \endcode
 *
 */

#include <cmos_curi_platform.h>
#include <cmos_curi_types.h>
#include <cmos_curi_equipment.h>
#include <cmos_curi_barcode.h>

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

#define SRQ_VALID  0x40
#define SRQ_SOT (SRQ_VALID | 0x08)

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

class theHandler : public curi::plugins::equipment {
private:
    bool m_useSerialPoll;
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

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

CMOS_CURI_REGISTER_EQUIPMENT curi_register_equipment(curi::plugins::equipment_controller& cCtrl)
{
    theHandler *handler = new theHandler(cCtrl, "Aetrium 55Vx MEMS", "1.0");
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

#ifdef WINDOWS_CURI

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#endif

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

theHandler::theHandler(curi::plugins::equipment_controller& cCtrl,
                       const std::string& name,
                       const std::string& rev) : equipment(cCtrl)
{
    driverID(name);
    driverRevision(rev);
    m_useSerialPoll = true;
}

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

bool theHandler::InitEquipment(void)
{
    CURI_LONG l_nSites = 8;
    if (!ctrl().getL("Sites Supported", l_nSites)) ctrl().sitesSupported(l_nSites);

    ctrl().getB("Serial Poll Mode", m_useSerialPoll);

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
    CURI_LONG l_nSites = 8;
    if (ctrl().getL("Sites Supported", l_nSites)) {
        ctrl().sitesSupported(l_nSites);
    }

    static bool l_UseRemoteSet = false;
    if(ctrl().getB("Use Remote Start", l_UseRemoteSet)){
        if(l_UseRemoteSet){
            std::string errStr("Use Remote Start is not supported by this driver.\n");
            errStr += "Disable the setting by making it a comment or set it to false.";
            ctrl().sendCuriMessage("ERROR",errStr);
       }
    }

    if (m_useSerialPoll) ctrl().curiWrite("*CLS");

    ctrl().mapSubstrateType(SUBSTRATETYPE_TRAY);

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
    CURI_LONG l_spoll = 0;

    if (m_useSerialPoll) {
        if (!ctrl().directCommand("SERIAL_POLL", l_spoll)) return false;
        if ((l_spoll & SRQ_SOT) != SRQ_SOT) return false;
        ctrl().curiWrite("*CLS");
    }

    std::string reply("");

    if (!ctrl().curiQuery("SITES?", reply)) return false;

    if (reply.length() != 2) return false;

    unsigned int l_actSites = (reply[0] & 0x0F);
    l_actSites |= ((reply[1] & 0x0F) << 4);

    std::vector<uint32_t> l_allSites;

    uint32_t mask = 0x01;
    for(int32_t idx = 0; ((idx < ctrl().sitesSupported()) && (idx < 8)); idx++, mask <<=1) {
        if (l_actSites & mask) {
            activeDuts[idx] = 1;
            evt = START_DEVICE;
            l_allSites.push_back(idx);
        }
    }
    getBarcodeHelper().process2DID(l_allSites);

    return (START_DEVICE == evt);
}

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

bool theHandler::BinOut(const binInfoArray& binMap)
{
    bool ok = true;

    std::string l_binStr("BN XXXXXXXX");
    size_t l_binOffset = l_binStr.find_first_of("X");
    binInfoArray::const_iterator binIter;

    for (binIter = binMap.begin(); binIter != binMap.end(); binIter++) {
        l_binStr.at(l_binOffset +(binIter->second.siteNumber)) = (char )(0x30 | binIter->second.hardBin);
    }


    std::string l_reply("");

    ctrl().curiQuery(l_binStr, l_reply);

    l_binStr += ":0"; // For comparison

    if (_STRNICMP_(l_binStr.substr(l_binOffset, std::string::npos).c_str(), l_reply.c_str()) != 0) ok = false;
    // May do some processing here on bad replay later.

    return ok;
}
