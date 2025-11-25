/*!
 * \file kph2curi_helper.cpp
 *
 * \copyright 2003-2006 Credence Systems Corporation
 *
 * \internal
 *
 * \author Andrew Gilligan
 *
 * \date 10/24/2006
 *
 * example simulator.cpp
 */

#include "cmos_curi_platform.h"
#include "cmos_curi_types.h"
#include "kph2curi_helper.h"
#include <memory.h>
#include <stdarg.h> // for va_arg

bool kph_helper::prepPassthoughData(int32_t nSites)
{
    if (actDuts) { delete [] actDuts; actDuts = NULL; }
    if (isPass)  { delete [] isPass;  isPass = NULL; }
    if (hBins)   { delete [] hBins;   hBins = NULL; }
    if (sBins)   { delete [] sBins;   sBins = NULL; }

    actDuts = new int [1024 + nSites + 1];
    isPass  = new int [1024 + nSites + 1];
    hBins   = new int [1024 + nSites + 1];
    sBins   = new int [1024 + nSites + 1];

    return ((actDuts != NULL) && (isPass != NULL) && (hBins != NULL) && (sBins != NULL));

}

void kph_helper::common_init(curi::plugins::equipment_controller& ctrl, const std::string& driverName, const std::string& driverRev, int32_t numSites)
{
    actDuts = NULL;
    isPass = NULL;
    hBins = NULL;
    sBins = NULL;
    m_settingsBuffer = "";
    m_sitesFailed = false;

    driverID(driverName);
    driverRevision(driverRev);
    prepPassthoughData(ctrl.sitesSupported(numSites));
    ctrl.addVariable("Equipment Model", "");
}

/*!
 * \brief kph_helper
 *
 * Add description comments
 * Use Extra Lines as needed
 *
 * \param ctrl
 * Description of parameter ctrl.
 *
 * \remarks
 * Write remarks for kph_helper here.
 *
 * \see
 * Enter list of references seperated by '|'
 *
 * \todo Complete the comments for kph_helper or delete this reference.
 *
 */

kph_helper::kph_helper(curi::plugins::equipment_controller& ctrl) : equipment(ctrl)
{
    common_init(ctrl, "Unknown", "Not Set", 1);
}

/*!
 * \brief kph_helper
 *
 * Add description comments
 * Use Extra Lines as needed
 *
 * \param ctrl
 * Description of parameter ctrl.
 *
 * \param driverName
 * Description of parameter driverName.
 *
 * \param driverRev
 * Description of parameter driverRev.
 *
 * \param numSites
 * Description of parameter numSites.
 *
 * \remarks
 * Write remarks for kph_helper here.
 *
 * \see
 * Enter list of references seperated by '|'
 *
 * \todo Complete the comments for kph_helper or delete this reference.
 *
 */

kph_helper::kph_helper(curi::plugins::equipment_controller& ctrl, const std::string& driverName, const std::string& driverRev, int32_t numSites) : equipment(ctrl)
{
    common_init(ctrl, driverName, driverRev, numSites);
}

/*!
 * \brief kph_helper
 *
 * Add description comments
 * Use Extra Lines as needed
 *
 * \param ctrl
 * Description of parameter ctrl.
 *
 * \param driverName
 * Description of parameter driverName.
 *
 * \param driverRev
 * Description of parameter driverRev.
 *
 * \param mappingEquipment
 * Description of parameter mappingEquipment.
 *
 * \param numSites
 * Description of parameter numSites.
 *
 * \remarks
 * Write remarks for kph_helper here.
 *
 * \see
 * Enter list of references seperated by '|'
 *
 * \todo Complete the comments for kph_helper or delete this reference.
 *
 */

kph_helper::kph_helper(curi::plugins::equipment_controller& ctrl, const std::string& driverName, bool mappingEquipment, const std::string& driverRev, int32_t numSites) : equipment(ctrl)
{
    common_init(ctrl, driverName, driverRev, numSites);
    ctrl.isMapping(mappingEquipment);
}

/*!
 * \brief ~kph_helper
 *
 * Add description comments
 * Use Extra Lines as needed
 *
 * \remarks
 * Write remarks for ~kph_helper here.
 *
 * \see
 * Enter list of references seperated by '|'
 *
 * \todo Complete the comments for ~kph_helper or delete this reference.
 *
 */


kph_helper::~kph_helper()
{
    ShutdownEquipment();
    if (actDuts) { delete [] actDuts; actDuts = NULL; }
    if (isPass)  { delete [] isPass;  isPass = NULL; }
    if (hBins)   { delete [] hBins;   hBins = NULL; }
    if (sBins)   { delete [] sBins;   sBins = NULL; }
}


bool kph_helper::InitEquipment(void)
{
    return (kph_init() ? true : false);
}

bool kph_helper::ShutdownEquipment(void)
{
    return true;
}


bool kph_helper::StartAutoTest(void)
{
    bool ok = false;
    switch (kph_go()) {
        case DEV_READY:
        case DEV_START_OF_WAFER:
        case DEV_END_OF_WAFER:
        case DEV_START_OF_LOT:
        case DEV_END_OF_LOT:
            ok = true;
            break;
        case DEV_NOT_READY:
        case DEV_WAFER_ALIGNMENT_ERROR:
        case DEV_COMM_ERROR:
            ok = false;
            break;
        default: ok = false;
    }
    return ok;
}


bool kph_helper::GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt)
{
    int nSites = (int) ctrl().sitesSupported();
    activeDuts.clear();

    memset(actDuts, 0, (sizeof(int)*(1024+1+nSites)));

    kph_DevEvent de = kph_isReady(nSites, actDuts);

    switch (de) {
    case DEV_READY:                   evt = START_DEVICE; break;
    case DEV_START_OF_LOT:            evt = START_LOT; break;
    case DEV_START_OF_WAFER:          evt = START_MAP; break;
        break;

    case DEV_NOT_READY:               return false;
    case DEV_END_OF_WAFER:            evt = END_MAP; return false;
    case DEV_END_OF_LOT:              evt = END_LOT; return false;
    case DEV_WAFER_ALIGNMENT_ERROR:   return false;
    case DEV_COMM_ERROR:              return false;
    default:
        return false;
        break;
    }

    bool haveSitesToTest = false;
    for (int idx = 0; idx < nSites; idx++) {
        try {
            if (actDuts[idx] > 0) {
                activeDuts[idx] = actDuts[idx];
                haveSitesToTest = true;
            }
        } catch (...) {} // and ignore
    }
    return haveSitesToTest;
}


bool kph_helper::BinOut(const binInfoArray& binMap)
{
    int nSites = ctrl().sitesSupported();
    size_t memS = sizeof(int)*(1024+nSites+1);

    memset(actDuts, 0, memS);
    memset(isPass, 0, memS);
    memset(hBins, 0, memS);
    memset(sBins, 0, memS);

    binInfoArray::const_iterator siteCheck;
    m_sitesFailed = false;

    for (siteCheck = binMap.begin(); siteCheck != binMap.end(); siteCheck++) {
        int cs = siteCheck->second.siteNumber;
        try {
            actDuts[cs] = 1;
            isPass[cs] = (siteCheck->second.status == TEST_PASS ? 1 : 0);
            if (!isPass[cs]) m_sitesFailed = true;
            hBins[cs] = siteCheck->second.hardBin;
            sBins[cs] = siteCheck->second.softBin;
//std::cout << "From BI : " << cs << " (" << siteCheck->second.hardBin << ":" << siteCheck->second.softBin << ")" << std::endl;
        } catch (...) {} // and ignore

    }

    if (kph_binOut(nSites, actDuts, isPass, hBins, sBins) != K_OKAY) return false;
    return true;
}


/*!
 * Add description comments
 * Use Extra Lines as needed
 *
 * \returns
 * Write description of return value here.
 *
 * \remarks
 * Write remarks for kph_init here.
 *
 * \see
 * Enter list of references seperated by '|'
 *
 * \todo Complete the comments for kph_init or delete this reference.
 *
 */

kph_return kph_helper::kph_init(void)
{
    return 1;
}

/*!
 * \brief kph_go
 *
 * Add description comments
 * Use Extra Lines as needed
 *
 * \returns
 * Write description of return value here.
 *
 * \remarks
 * Write remarks for kph_go here.
 *
 * \see
 * Enter list of references seperated by '|'
 *
 * \todo Complete the comments for kph_go or delete this reference.
 *
 */

kph_return kph_helper::kph_go(void)
{
    return 1;
}

/*!
 * \brief kph_goto_XY
 *
 * Add description comments
 * Use Extra Lines as needed
 *
 * \param[in] x
 * Description of parameter x.
 *
 * \param[in] y
 * Description of parameter y.
 *
 * \returns
 * Write description of return value here.
 *
 * \remarks
 * Write remarks for kph_goto_XY here.
 *
 * \see
 * Enter list of references seperated by '|'
 *
 * \todo Complete the comments for kph_goto_XY or delete this reference.
 *
 */

int kph_helper::kph_goto_XY(int x, int y) {return K_OKAY; }
/*!
 * \brief connectDevice
 *
 * Add description comments
 * Use Extra Lines as needed
 *
 * \returns
 * Write description of return value here.
 *
 * \remarks
 * Write remarks for connectDevice here.
 *
 * \see
 * Enter list of references seperated by '|'
 *
 * \todo Complete the comments for connectDevice or delete this reference.
 *
 */

int kph_helper::connectDevice(void)       {return K_OKAY; }
/*!
 * \brief disconnectDevice
 *
 * Add description comments
 * Use Extra Lines as needed
 *
 * \returns
 * Write description of return value here.
 *
 * \remarks
 * Write remarks for disconnectDevice here.
 *
 * \see
 * Enter list of references seperated by '|'
 *
 * \todo Complete the comments for disconnectDevice or delete this reference.
 *
 */

int kph_helper::disconnectDevice(void)    {return K_OKAY; }
/*!
 * \brief deviceConnected
 *
 * Add description comments
 * Use Extra Lines as needed
 *
 * \returns
 * Write description of return value here.
 *
 * \remarks
 * Write remarks for deviceConnected here.
 *
 * \see
 * Enter list of references seperated by '|'
 *
 * \todo Complete the comments for deviceConnected or delete this reference.
 *
 */

int kph_helper::deviceConnected(void)     {return 1; }

/////////////////////////////////////////////////////////////////////////////

/*!
 * Add description comments
 * Use Extra Lines as needed
 *
 * \remarks
 * Write remarks for clearGPIB_buffer here.
 *
 * \see
 * Enter list of references seperated by '|'
 *
 * \todo Complete the comments for clearGPIB_buffer or delete this reference.
 *
 */

void kph_helper::clearGPIB_buffer(void)
{
    ctrl().clearAllComms();
    // ni_clearGPIB_buffer();
}

/*!
 * \brief ph_set_numSites
 *
 * Add description comments
 * Use Extra Lines as needed
 *
 * \param[in] numSites
 * Description of parameter numSites.
 *
 * \returns
 * \onTrue Write the true logic here
 * \onFalse Write the true logic here
 *
 * \remarks
 * Write remarks for ph_set_numSites here.
 *
 * \see
 * Enter list of references seperated by '|'
 *
 * \todo Complete the comments for ph_set_numSites or delete this reference.
 *
 */

bool kph_helper::ph_set_numSites(int32_t numSites)
{
    // Not sure about sitesSupported, need to review later
    ctrl().sitesSupported(numSites);
    return prepPassthoughData(numSites);
}

/*!
 * \brief phWrite
 *
 * Add description comments
 * Use Extra Lines as needed
 *
 * \param cmd
 * Description of parameter cmd.
 *
 * \returns
 * Write description of return value here.
 *
 * \remarks
 * Write remarks for phWrite here.
 *
 * \see
 * Enter list of references seperated by '|'
 *
 * \todo Complete the comments for phWrite or delete this reference.
 *
 */

int kph_helper::phWrite(const char *cmd)
{
    // This will become a wrapper into the class later
    if (!ctrl().curiWrite(std::string(cmd))) return 0;
    return 1;
    //return ni_phWrite(cmd);
}

/*!
 * \brief phQuery
 *
 * Add description comments
 * Use Extra Lines as needed
 *
 * \param cmd
 * Description of parameter cmd.
 *
 * \param reply
 * Description of parameter reply.
 *
 * \param[in] len
 * Description of parameter len.
 *
 * \returns
 * Write description of return value here.
 *
 * \remarks
 * Write remarks for phQuery here.
 *
 * \see
 * Enter list of references seperated by '|'
 *
 * \todo Complete the comments for phQuery or delete this reference.
 *
 */

int kph_helper::phQuery(const char *cmd, char *reply, int len)
{
    // This will become a wrapper into the class later
    std::string curiReply = "";
    reply[0] = '\0';
    if (!ctrl().curiQuery(std::string(cmd), curiReply)) return 0;

    if (len < (int) curiReply.length()) strcpy(reply, curiReply.c_str());
    else { strncpy(reply, curiReply.c_str(), len); reply[len-1] = '\0'; }

    return strlen(reply);
//  return ni_phQuery(cmd, reply, len);
}

/*!
 * \brief phRead
 *
 * Add description comments
 * Use Extra Lines as needed
 *
 * \param buf
 * Description of parameter buf.
 *
 * \param[in] len
 * Description of parameter len.
 *
 * \returns
 * Write description of return value here.
 *
 * \remarks
 * Write remarks for phRead here.
 *
 * \see
 * Enter list of references seperated by '|'
 *
 * \todo Complete the comments for phRead or delete this reference.
 *
 */

int kph_helper::phRead(char *buf, int len)
{
    // This will become a wrapper into the class later
    std::string curiReply = "";
    buf[0] = '\0';
    if (!ctrl().curiRead(curiReply)) return 0;

    if (len < (int) curiReply.length()) strcpy(buf, curiReply.c_str());
    else { strncpy(buf, curiReply.c_str(), len); buf[len-1] = '\0'; }

    return strlen(buf);
//  return ni_phRead(buf, len);
}

/*!
 * \brief ph_directRSP
 *
 * Add description comments
 * Use Extra Lines as needed
 *
 * \returns
 * Write description of return value here.
 *
 * \remarks
 * Write remarks for ph_directRSP here.
 *
 * \see
 * Enter list of references seperated by '|'
 *
 * \todo Complete the comments for ph_directRSP or delete this reference.
 *
 */

unsigned char kph_helper::ph_directRSP(void)
{
    // This will become a wrapper into the class later
    unsigned char chReply;
    if (!ctrl().directCommand("DIRECT_RSP", chReply)) return '\0';
    return chReply;

    //return ni_ph_directRSP();
}

/*!
 * \brief ph_serial_poll
 *
 * Add description comments
 * Use Extra Lines as needed
 *
 * \returns
 * Write description of return value here.
 *
 * \remarks
 * Write remarks for ph_serial_poll here.
 *
 * \see
 * Enter list of references seperated by '|'
 *
 * \todo Complete the comments for ph_serial_poll or delete this reference.
 *
 */

int kph_helper::ph_serial_poll(void)
{
    // This will become a wrapper into the class later
    CURI_LONG iReply;
    if (!ctrl().directCommand("SERIAL_POLL", iReply)) return 0;
    return static_cast<int>(iReply);

//  return ni_ph_serial_poll();
}

/*!
 * \brief ph_gpibTerm
 *
 * Add description comments
 * Use Extra Lines as needed
 *
 * \param[in] term
 * Description of parameter term.
 *
 * \returns
 * Write description of return value here.
 *
 * \remarks
 * Write remarks for ph_gpibTerm here.
 *
 * \see
 * Enter list of references seperated by '|'
 *
 * \todo Complete the comments for ph_gpibTerm or delete this reference.
 *
 */

const char *kph_helper::ph_gpibTerm(const char *term)
{
    const std::string& curiSetting = ctrl().communicationsSetting(std::string("Termination"), std::string(term));
    return curiSetting.c_str();

    // return ni_ph_gpibTerm(term);
}

/*!
 * Add description comments
 * Use Extra Lines as needed
 *
 * \param[in] wafSize
 * Description of parameter wafSize.
 *
 * \remarks
 * Write remarks for ph_set_waferSize here.
 *
 * \see
 * Enter list of references seperated by '|'
 *
 * \todo Complete the comments for ph_set_waferSize or delete this reference.
 *
 */

void kph_helper::ph_set_waferSize(DI_WAFER_SIZE wafSize)
{
    // ph_set_waferSize gets called with either an inch value or an
    // inch enum.
    // ctrl().setMapSize() uses uM, so must convert the enum to uM.
   double waferSize = 8.0; // Start with 8 inch
    switch (wafSize) {
    case (WAFER_SIZE_4) : waferSize = 4.0;
        break;
    case (WAFER_SIZE_4_5) : waferSize = 4.5;
        break;
    case (WAFER_SIZE_5) : waferSize = 5.0;
        break;
    case (WAFER_SIZE_6) : waferSize = 6.0;
        break;
    case (WAFER_SIZE_8) : waferSize = 8.0;
        break;
    case (WAFER_SIZE_9) : waferSize = 9.0;
        break;
    case (WAFER_SIZE_10) : waferSize = 10.0;
        break;
    case (WAFER_SIZE_11) : waferSize = 11.0;
        break;
    case (WAFER_SIZE_12) : waferSize = 12.0;
        break;
    case (WAFER_SIZE_UNDEFINED) : break; // Defaulting to 8 inch
    default: waferSize = (double)wafSize;
    }

    waferSize *= (2.54 * 1e4);

    ctrl().setMapSize_uM(waferSize);
}

/*!
 * \brief ph_get_site_xy
 *
 * Add description comments
 * Use Extra Lines as needed
 *
 * \param[in] probeSite
 * Description of parameter probeSite.
 *
 * \param x
 * Description of parameter x.
 *
 * \param y
 * Description of parameter y.
 *
 * \returns
 * \onTrue Write the true logic here
 * \onFalse Write the true logic here
 *
 * \remarks
 * Write remarks for ph_get_site_xy here.
 *
 * \see
 * Enter list of references seperated by '|'
 *
 * \todo Complete the comments for ph_get_site_xy or delete this reference.
 *
 */

bool kph_helper::ph_get_site_xy(int probeSite, int *x, int *y)
{
    CURI_LONG xx, yy, zz;
    bool ok = ctrl().getMapSiteCoOrds(static_cast<CURI_LONG>(probeSite), xx, yy, zz);

    if (ok) {
        *x = static_cast<int>(xx);
        *y = static_cast<int>(yy);
    }
    return ok;
}

/*!
 * \brief ph_set_origin
 *
 * Add description comments
 * Use Extra Lines as needed
 *
 * \param[in] origin
 * Description of parameter origin.
 *
 * \remarks
 * Write remarks for ph_set_origin here.
 *
 * \see
 * Enter list of references seperated by '|'
 *
 * \todo Complete the comments for ph_set_origin or delete this reference.
 *
 */

void kph_helper::ph_set_origin(DI_WAFER_ORIGIN origin)
{
//    |
//    0--        rotation = 0
//
//    0--
//    |          rotation = 90
//
//  --0
//    |          rotation = 180
//
//    |
//  --0          rotation = 270
//
    double rotation = 0.0;
    switch (origin) {
        case ORIGIN_BOTTOM_LEFT  : rotation = 0.0; break;
        case ORIGIN_BOTTOM_RIGHT : rotation = 270.0; break;
        case ORIGIN_TOP_LEFT     : rotation = 90.0; break;
        case ORIGIN_TOP_RIGHT    : rotation = 180.0; break;
        default                  : rotation = 0.0;
    }

    ctrl().mapOriginPosition(rotation);
}

/*!
 * \brief ph_set_waferFlat
 *
 * Add description comments
 * Use Extra Lines as needed
 *
 * \param[in] flat
 * Description of parameter flat.
 *
 * \returns
 * \onTrue Write the true logic here
 * \onFalse Write the true logic here
 *
 * \remarks
 * Write remarks for ph_set_waferFlat here.
 *
 * \see
 * Enter list of references seperated by '|'
 *
 * \todo Complete the comments for ph_set_waferFlat or delete this reference.
 *
 */

bool kph_helper::ph_set_waferFlat(DI_WAFER_FLAT flat)
{
    double rotation = 0.0;
    switch (flat) {
        case FLAT_BOTTOM         : rotation = 0.0; break;
        case FLAT_LEFT           : rotation = 90.0; break;
        case FLAT_RIGHT          : rotation = 270.0; break;
        case FLAT_TOP            : rotation = 180.0; break;
        default                  : rotation = 0.0;
    }

    return ctrl().mapFlatPosition(rotation);
}

/*!
 * \brief ph_get_kpi_string
 *
 * Add description comments
 * Use Extra Lines as needed
 *
 * \param[in] token
 * Description of parameter token.
 *
 * \param value
 * Description of parameter value.
 *
 * \returns
 * \onTrue Write the true logic here
 * \onFalse Write the true logic here
 *
 * \remarks
 * Write remarks for ph_get_kpi_string here.
 *
 * \see
 * Enter list of references seperated by '|'
 *
 * \todo Complete the comments for ph_get_kpi_string or delete this reference.
 *
 */

bool kph_helper::ph_get_kpi_string(const std::string& token, char *value)
{
    bool b = ctrl().getS(token, m_settingsBuffer);
    try {
        strcpy(value, m_settingsBuffer.c_str());
    } catch (...) { b = false; }

    return b;
}

/*!
 * Add description comments
 * Use Extra Lines as needed
 *
 * \param[in] token
 * Description of parameter token.
 *
 * \param[in] defaultCondition
 * Description of parameter token.
 *
 * \returns
 * \onTrue Write the true logic here
 * \onFalse Write the true logic here
 *
 * \remarks
 * Write remarks for settingCondition here.
 *
 * \see
 * Enter list of references seperated by '|'
 *
 * \todo Complete the comments for settingCondition or delete this reference.
 *
 */

bool kph_helper::settingCondition(const std::string& token, bool defaultCondition)
{
    std::string lStr;
    if (!ctrl().getS(token, lStr)) return defaultCondition;

    bool b = false;

    if      (_STRNICMP_("true", lStr.c_str()) == 0) b = true;
    else if (_STRNICMP_("yes", lStr.c_str()) == 0) b = true;
    else if (_STRNICMP_("1", lStr.c_str()) == 0) b = true;

    return b;
}

/*!
 * Add description comments
 * Use Extra Lines as needed
 *
 * \param[in] code
 * Description of parameter code.
 *
 * \returns
 * \onTrue Write the true logic here
 * \onFalse Write the true logic here
 *
 * \remarks
 * Write remarks for ph_set_prober_code here.
 *
 * \see
 * Enter list of references seperated by '|'
 *
 * \todo Complete the comments for ph_set_prober_code or delete this reference.
 *
 */

bool kph_helper::ph_set_prober_code(const std::string& code)
{
    int32_t numSites = 1;

    if (ctrl().useXmlLocationCode(code)) numSites = ctrl().sitesSupported();

    return prepPassthoughData(numSites);
}


/*!
 * \brief ph_set_xy_translation
 *
 * Add description comments
 * Use Extra Lines as needed
 *
 * \param[in] x_translation
 * Description of parameter x_translation.
 *
 * \param[in] y_translation
 * Description of parameter y_translation.
 *
 * \returns
 * \onTrue Write the true logic here
 * \onFalse Write the true logic here
 *
 * \remarks
 * Write remarks for ph_set_xy_translation here.
 *
 * \see
 * Enter list of references seperated by '|'
 *
 * \todo Complete the comments for ph_set_xy_translation or delete this reference.
 *
 */

bool kph_helper::ph_set_xy_translation(int32_t x_translation, int32_t y_translation)
{
    return ctrl().mapSiteOffsetTranslation(x_translation, y_translation, 1);
}

/*!
 * \brief ph_set_dieConfig
 *
 * Add description comments
 * Use Extra Lines as needed
 *
 * \param[in] dieConfig
 * Description of parameter dieConfig.
 *
 * \returns
 * \onTrue Write the true logic here
 * \onFalse Write the true logic here
 *
 * \remarks
 * Write remarks for ph_set_dieConfig here.
 *
 * \see
 * Enter list of references seperated by '|'
 *
 * \todo Complete the comments for ph_set_dieConfig or delete this reference.
 *
 */

bool kph_helper::ph_set_dieConfig(DI_DIE_CONFIG dieConfig)
{
    bool b = false;

    switch (dieConfig) {
    case DI_2_DIAG_TL:
        b = ph_make_offset_table(2, 1, -1);
        break;
    case DI_2_DIAG_TR:
        b = ph_make_offset_table(2, -1, -1);
        break;
    case DI_2_DIAG_BR:
        b = ph_make_offset_table(2, -1, 1);
        break;
    case DI_2_DIAG_BL:
        b = ph_make_offset_table(2, 1, 1);
        break;
    case DI_2_VERT_T:
        b = ph_make_offset_table(2, 0, -1);
        break;
    case DI_2_HORZ_R:
        b = ph_make_offset_table(2, -1, 0);
        break;
    case DI_2_VERT_B:
        b = ph_make_offset_table(2, 0, 1);
        break;
    case DI_2_HORZ_L:
        b = ph_make_offset_table(2, 1, 0);
        break;
    case DI_4_HORZ_R:
        b = ph_make_offset_table(4, -1, 0, -2, 0, -3, 0);
        break;
    case DI_4_VERT_B:
        b = ph_make_offset_table(4, 0, 1, 0, 2, 0, 3);
        break;
    case DI_4_HORZ_L:
//        MessageBox(GetFocus(), "ph_make_offset_table(4, 1, 0, 2, 0, 3, 0);", (LPCTSTR) stats.ifName, MB_OK | MB_TOPMOST);
        b = ph_make_offset_table(4, 1, 0, 2, 0, 3, 0);
        break;
    case DI_4_VERT_T:
        b = ph_make_offset_table(4, 0, -1, 0, -2, 0, -3);
        break;
    case DI_8_VERT_T_T:
        b = ph_make_offset_table(8, 0, -1, 0, -2, 0, -3, 1, 0, 1, -1, 1, -2, 1, -3);
        break;
    case DI_8_HORZ_L:
        b = ph_make_offset_table(8, 1, 0, 2, 0, 3, 0, 4, 0, 5, 0, 6, 0, 7, 0);
        break;
    case DI_8_HORZ_R:
        b = ph_make_offset_table(8, -1, 0, -2, 0, -3, 0, -4, 0, -5, 0, -6, 0, -7, 0);
        break;
    case DI_8_VERT_B:
        b = ph_make_offset_table(8, 0, 1, 0, 2, 0, 3, 0, 4, 0, 5, 0, 6, 0, 7);
        break;
    case DI_8_VERT_T:
        b = ph_make_offset_table(8, 0, -1, 0, -2, 0, -3, 0, -4, 0, -5, 0, -6, 0, -7);
        break;
    default:
        ph_make_offset_table(1);
        b = false;
        break;
    }

    return b;
}

/*!
 * \brief ph_make_offset_table
 *
 * Add description comments
 * Use Extra Lines as needed
 *
 * \param[in] numSites
 * Description of parameter numSites.
 *
 * \param[in] ...
 * Description of parameter .
 *
 * \returns
 * \onTrue Write the true logic here
 * \onFalse Write the true logic here
 *
 * \remarks
 * Write remarks for ph_make_offset_table here.
 *
 * \see
 * Enter list of references seperated by '|'
 *
 * \todo Complete the comments for ph_make_offset_table or delete this reference.
 *
 */

bool kph_helper::ph_make_offset_table(int32_t numSites, ...)
{
    if (numSites < 1) return false;
    if (!prepPassthoughData(numSites)) return false;

    ctrl().sitesSupported(numSites);

    if (numSites < 2) return true; // No table to generate

    va_list ap;
    int32_t i, x, y;

    try {
        va_start(ap, numSites);
    } catch (...) { return false; }

    bool retValue = true;

    try {
        for (i=1; i<numSites; i++) {
            x = va_arg(ap, int32_t);
            y = va_arg(ap, int32_t);
            ctrl().siteOffset(i, x, y);
        }
    } catch (...) { retValue = false; }

    va_end(ap);

    return retValue;

}


#if (defined(WIN32) || defined(_WINDOWS))

void kph_set_handle(HINSTANCE h)
{
    return;
}

#endif
