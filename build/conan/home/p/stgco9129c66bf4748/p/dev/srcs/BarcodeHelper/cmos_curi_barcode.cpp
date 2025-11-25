/*************************************************************************\
* (c) Copyright 2022, Cohu Inc.                                           *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "cmos_curi_barcode.h"
#include "cmos_curi_platform.h"
#include "cmos_curi_types.h"
#include "cmos_curi_logging_base.h"
#include "cmos_curi_equipment.h"

#include <sstream>      // std::stringstream
#include <iomanip>
#include "boost/function.hpp"
#include <limits> // std::max
// used for CCD methods
#ifndef FIRST_SITE_NUM
#define FIRST_SITE_NUM 0
#endif

namespace 
{   
    using namespace curi::plugins; 
    void getTranslatedSites(std::map<int32_t,int32_t>& p_TesterSite, equipment_controller &ctrl) {
        static std::map<int32_t,int32_t> testerSiteMap({});

        if (testerSiteMap.empty() == true )
        {
            const std::string l_lookupTranslations = "Equipment Site Translation";
            std::vector<std::string> l_fromSites;
            const bool haveSiteTranslation(ctrl.getList(l_lookupTranslations, "from", l_fromSites));
            if (haveSiteTranslation)
            {
                std::vector<std::string> l_toSites;
                ctrl.getList(l_lookupTranslations, "to", l_toSites);
                for (size_t idx = 0; idx < l_fromSites.size(); idx++) {
                    int32_t fromSiteL = -1, toSiteL = -1;
                    if ((1 == sscanf(l_fromSites[idx].c_str(), "%d" , &fromSiteL)) && (1 == sscanf(l_toSites[idx].c_str(), "%d", &toSiteL))) {
                        if(fromSiteL != toSiteL){
                            testerSiteMap[toSiteL]=fromSiteL;
                        }
                    }
                }
            }
        }
        p_TesterSite=testerSiteMap;
    }
}

namespace
{
    bool _barcodeEchoCode(true);
    uint32_t _barcodeErrorBin(0xff);

    using namespace curi::plugins;

    void nullBarcodeCommand(BarcodeHelper *helper, const BarcodeHelper::SiteVector & sites)
    {

    }
    boost::function<void (BarcodeHelper *, const BarcodeHelper::SiteVector &)> _barcodeFunc = &nullBarcodeCommand;
    bool _removeSpacesFromBarcode(false);
    bool _removeNonAlnumCharsFromBarcode(false);
    void CCDSetup(equipment_controller &ctrl)
    {
        if (!ctrl.getB("Remove Spaces From Barcode", _removeSpacesFromBarcode))
        {
		    _removeSpacesFromBarcode = false;
	    }

        if(!ctrl.getB("Remove Non-Alphanumeric Characters From Barcode", _removeNonAlnumCharsFromBarcode))
        {
            _removeNonAlnumCharsFromBarcode = false;
        }
    }
}
typedef BarcodeHelper::SupportedProtocolsSet Protocols;

/*! \class curi::plugins::BarcodeHelper
 *  \ingroup barcodeHelperAPIs
 *  \brief Base class implementation to use as a reference for developing a derived class
 *
 *  \attention You only need to create your own BarcodeHelper class if you need support for a barcode protocol CURI doesn't natively support yet.<br>
 * 
 *  See \ref curiBarcode for an overview of CURI's support for barcode equipment.<br>
 *  
 *  See the example custom derived BarcodeHelper class in /opt/ateTools/curi/unison/dev/srcs/BarcodeHelper/example for a starting point in developing your own barcode protocol support.<br>
 */

/*!
 * \internal
 * Returns the list of supported barcode protocols provided by the base BarcodeHelper class
 *
 * \remarks
 * To use any of these protocols, set the "BarcodeEnable" curi_conf.xml variable to the corresponding protocol name.
 *
 * \see
 * \ref curiBarcode <br>
 * curi_conf.xml
 *
 */
const Protocols &BarcodeHelper::stockSupportedProtocols()
{
    using std::string;
    static const string supportedBarcodesArr[] = { "BARCODE", "BARCODE_NO_ECHOCODE", "GET2DID", "MATERIALID", "OCRS", "GETBARCODENUMBER", "CCD", "CCD Per Site", "scanstring?", "sn?", "ccd?", "ccd", "HVC" ,"CZ BARCODE" };
    static const size_t supportedBarcodesArrSz(sizeof(supportedBarcodesArr)/sizeof(supportedBarcodesArr[0]));
    static const Protocols _supportedBarcodeProtocols(supportedBarcodesArr, supportedBarcodesArr + supportedBarcodesArrSz);

    return _supportedBarcodeProtocols;
}

/*!
 *
 * 
 * In general, the only time the user should have to call this is in a custom BarcodeHelper derived class' constructor.
 * To use the barcode protocols built into the base class, the user only needs to set the "BarcodeEnable" curi_conf.xml token.
 * \param[in] barcodeEnableStr
 * The name of the barcode protocol requireda reference to the equipment object
 * \param[in] equip
 * Reference to equipment driver
 * \param[in] siteTranslation
 * Whether or not BarcodeHelper should translate the site numbers provided by the robot according to the "Equipment Site Translation" curi_conf.xml variable
 * \param[in] logger
 * Optional pointer to logger object. Only required to log information about the behavior of BarcodeHelper using the \ref curiLogging mechanism.
 *
 * \see
 * \ref curiBarcode <br>
 * \ref curi_conf.xml <br>
 * \ref curiLogging <br>
 * \ref equipSiteTranslation "Equipment Site Translation"
 *
 */
BarcodeHelper::BarcodeHelper( const std::string &barcodeEnableStr
                            , equipment &equip
                            , const bool siteTranslation
                            , LoggerBase *logger) : _barcodeEnableStr(barcodeEnableStr)
                                                  , _equip(equip)
                                                  , _useSiteTranslation(siteTranslation)
                                                  , _logger(logger ? *logger : LoggerBase::nullLogger())
{
    Tokens tokens;

    tokens.push_back("Barcode::Barcode");
    if (barcodeEnableStr == "BARCODE_NO_ECHOCODE")
    {
        _barcodeEchoCode = false;
        _barcodeFunc = &BarcodeHelper::getAndSendBarcodeData;
        tokens.push_back("Using BARCODE_NO_ECHOCODE");
    } else if (barcodeEnableStr == "BARCODE")
    {
        _barcodeEchoCode = true;
        _barcodeFunc = &BarcodeHelper::getAndSendBarcodeData;
        tokens.push_back("Using BARCODE");
    } else if (barcodeEnableStr == "GET2DID")
    {
        _barcodeFunc = &BarcodeHelper::getAndSend2DIDData;
        tokens.push_back("Using GET2DID");
    } else if (barcodeEnableStr == "MATERIALID")
    {
        _barcodeFunc = &BarcodeHelper::getAndSendMaterialIDData;
        tokens.push_back("Using MATERIALID");
    } else if (barcodeEnableStr == "OCRS")
    {
        _barcodeFunc = &BarcodeHelper::getAndSendOcrData;
        tokens.push_back("Using OCRS");
    } else if (barcodeEnableStr == "GETBARCODENUMBER")
    {
        _barcodeFunc = &BarcodeHelper::getAndSendBarcodeNumber;
        tokens.push_back("Using GETBARCODENUMBER");
    } else if (barcodeEnableStr == "CCD")
    {
        _barcodeFunc = &BarcodeHelper::getAndSendCCDDataSingleQuery;
        CCDSetup(_equip.ctrl());
        tokens.push_back("Using CCD");
    } else if (barcodeEnableStr == "CCD Per Site")
    {
        _barcodeFunc = &BarcodeHelper::getAndSendCCDDataQueryPerSite;
        CCDSetup(_equip.ctrl());
        tokens.push_back("Using CCD Per Site");
    } else if (barcodeEnableStr == "scanstring?")
    {
        _barcodeFunc = &BarcodeHelper::getAndSendScanStringData;
        tokens.push_back("Using scanstring");
    } else if (barcodeEnableStr == "sn?")
    {
        _barcodeFunc = &BarcodeHelper::getAndSendSNData;
        tokens.push_back("Using sn");
    } else if (barcodeEnableStr == "ccd?" or barcodeEnableStr == "ccd")
    {
        _barcodeFunc = &BarcodeHelper::getAndSendCCDDataSingleQueryLC;
        tokens.push_back("Using " + barcodeEnableStr);
    } else if (barcodeEnableStr == "HVC")
    {
        _barcodeFunc = &BarcodeHelper::getAndSendHVCData;
        tokens.push_back("Using " + barcodeEnableStr);
    } else if (barcodeEnableStr == "CZ BARCODE")
    {
        _barcodeFunc = &BarcodeHelper::getAndSendCZBarcodeData;
        tokens.push_back("Using " + barcodeEnableStr);
    }

    _logger.log(tokens);
}

/*!
 * 
 * Bins out all sites passed in to the error bin previously set by setBarcodeErrorBin()
 * 
 * \param[in] sitesFromRobot
 * The sites to be sent to the error bin
 *
 * \remarks
 * The error bin defaults to 255 (0xff) if not set by setBarcodeErrorBin().
 * To check the current error bin number, see barcodeErrorBin().
 *
 * \see
 * \ref curiBarcode <br>
 * setBarcodeErrorBin() <br>
 * barcodeErrorBin() <br>
 * equipment::BinOut()
 *
 */
void BarcodeHelper::sendBarcodeErrorBinInfo(const SiteVector &sitesFromRobot)
{
    binInfoArray binMap;

    size_t l_test_size = _equip.ctrl().sitesSupported();
    if ((sitesFromRobot.size() * 32) < l_test_size) l_test_size = sitesFromRobot.size() * 32;

    uint32_t cnt(0);
    for (size_t idx(0), arrayRef(0); idx < l_test_size; idx++, arrayRef = idx>>5) {
	    binInfo binfo;
	    const unsigned int activeSite = ((sitesFromRobot.rbegin()[arrayRef] & (0x01 << idx%32)) ? 1 : 0);
	    if (1 == activeSite) 
	    {
            binfo.siteNumber = idx;
            binfo.hardBin = _barcodeErrorBin;
            binfo.softBin = _barcodeErrorBin;
            binMap[cnt] = binfo;
            cnt++;
	    }
    }
    _equip.BinOut(binMap);

}

/*!
 * 
 * Should be called in the equipment::GetSitesReady() method with the sites provided by the robot.
 * It is up to the protocol specific method process2DID() calls to query the robot for barcode data.
 * 
 * The method called by process2DID() should set the variables "BarcodeStringFromRobot" and "BarcodeStringsFromRobot" for access by the Unison test program through the FAPROC APIs.
 *
 * This method must be implemented in derived BarcodeHelper classes.
 *  
 * \param[in] sitesFromRobot
 * The sites to query the robot for barcode data.
 *
 * \remarks
 * These methods do not return a status to the equipment driver, so to log information from within derived BarcodeHelper classes you must pass a pointer to a Logger object to the base BarcodeHelper constructor.
 * Another way to report issues from within a BarcodeHelper derived class is to call the equipment_controller::sendCuriMessage() or equipment_controller::sendCuriQuestion() methods on the equipment_controller through the BarcodeHelper's _equip member, like this:
 * \code _equip.ctrl().sendCuriMessage("Error", "Issue in BarcodeHelper."); \endcode
 *
 * Alternatively, you can use sendBarcodeErrorBinInfo() in the case of a fatal error.
 * 
 * \see
 * \ref curiBarcode <br>
 * \ref curi_conf.xml <br>
 * sendBarcodeErrorBinInfo() <br>
 * equipment_controller::sendCuriMessage() <br>
 * equipment_controller::sendCuriQuestion()
 *
 */
void BarcodeHelper::process2DID(const SiteVector &sitesFromRobot)
{
    Tokens tokens;
    std::string barcodeString;
    _barcodeFunc(this, sitesFromRobot);

    _equip.ctrl().getS("BarcodeStringFromRobot", barcodeString);
    barcodeString = "\"" + barcodeString + "\"";
    tokens.push_back(barcodeString);
    _logger.log(tokens);
}

/*!
 * 
 * Queries the robot with "BARCODE?" to fill in the "BarcodeStringsFromRobot" and "BarcodeStringFromRobot" variables for access by the Unison test program.
 * This method should not be called from within the equipment driver. Instead, call process2DID().
 *  
 * \param[in] sitesFromRobot
 * The sites to query the robot for barcode data.
 *
 * \remarks
 * These methods do not return a status to the equipment driver, so to log information from within derived BarcodeHelper classes you must pass a pointer to a Logger object to the base BarcodeHelper constructor.
 * Another way to report issues from within a BarcodeHelper derived class is to call the equipment_controller::sendCuriMessage() or equipment_controller::sendCuriQuestion() methods on the equipment_controller through the BarcodeHelper's _equip member, like this:
 * \code _equip.ctrl().sendCuriMessage("Error", "Issue in BarcodeHelper."); \endcode
 * Alternatively, you can use sendBarcodeErrorBinInfo() in the case of a fatal error.
 * 
 * \remark
 * This method is "Equipment Site Translation" aware.<br>
 * That is, if the curi_conf.xml file has a mapping to go from robot sites to tester sites, this method will take the robot sites provided by the prober or handler and convert them to the tester, or Unison sites.<br>
 * 
 * \see
 * \ref equipSiteTranslation "Equipment Site Translation"<br>
 * process2DID() <br>
 * \ref curiBarcode <br>
 * \ref curi_conf.xml <br>
 * sendBarcodeErrorBinInfo() <br>
 * equipment_controller::sendCuriMessage() <br>
 * equipment_controller::sendCuriQuestion()
 *
 */
void BarcodeHelper::getAndSendBarcodeData(const SiteVector &sitesFromRobot)
{
    std::string reply("");
    _equip.ctrl().curiQuery("BARCODE?", reply);

    bool barcodeError(false);
    size_t pos(0), last(0);
    pos = reply.find(":", last);

    Tokens tokens;

	if ( pos != std::string::npos ) 
	{
        std::string resp(reply.substr(last, last + pos));
        last = pos + 1;
        std::string reply2("");
        std::stringstream echoStrm;

        if ( _barcodeEchoCode ) {
            // The response sent by the prober can be 1 of 3 strings.
            // If it replies with "BARCODE" then the vison system is attached and enabled.
            // The other replies there are no barcodes but send data so the field can be cleared.

            // send "ECHOCODE:<barcodes>" back to the handler.
            // always need to send something to the handler and the handler will
            // respond with ECHOCODENG if it failed

            if (resp.compare("BARCODE") == 0)
            {
                echoStrm << "ECHOCODE:" << reply.substr(last, std::string::npos);
                _equip.ctrl().curiQuery(echoStrm.str(), reply2);

                if (_STRNICMP_("ECHOCODENG", reply2.c_str()) == 0)
                {
                    barcodeError = true;
                }
            }
            else if (resp.compare("NOBARCODE") == 0)
            {
                echoStrm << "ECHOCODE:" << reply.substr(last, std::string::npos);
                _equip.ctrl().curiQuery(echoStrm.str(), reply2);

                if (_STRNICMP_("ECHOCODENG", reply2.c_str()) == 0)
                {
                    barcodeError = true;
                }
            }
            else if (resp.compare("DISABLEDBARCODE") == 0)
            {
                echoStrm << "ECHOCODE:" << reply.substr(last, std::string::npos);
                _equip.ctrl().curiQuery(echoStrm.str(), reply2);

                if (_STRNICMP_("ECHOCODENG", reply2.c_str()) == 0)
                {
                    barcodeError = true;
                }
            }
            else 
            {
                std::stringstream errorMsgStrm;
                errorMsgStrm << "Did not receive valid response from \"BARCODE?\": " << reply << std::endl;;
                _equip.ctrl().sendCuriMessage("ERROR", errorMsgStrm.str());
                barcodeError = true;
            }
        }
	}
	else 
	{
        std::stringstream errorMsgStrm;
        errorMsgStrm << "Did not receive response from \"BARCODE?\": " << reply << std::endl;;
        _equip.ctrl().sendCuriMessage("ERROR", errorMsgStrm.str());
        barcodeError = true;
    }

    if (barcodeError)
    {
        sendBarcodeErrorBinInfo(sitesFromRobot);
        tokens.push_back("OUT:FALSE");
        _logger.log(tokens);
        return; // binned the part so don't test.
    }
	
    
	// BARCODE response should give back 32 comma separated responses with site 1
	// being the last. Below is a quad site example:
	// "BARCODE:0,0,0,0,0,0,0,0,0,0,0,0,
	// 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
	// MR1200HJK00000H000000004,
	// MR1200HJK00000H000000003,
	// MR1200HJK00000H000000002,
	// MR1200HJK00000H000000001;

	// parse the reply and put each response as a string in a vector.
	// Then in reverse order go thru the vector and create BarcodeStringFromRobot.
	// From the example above BarcodeStringFromRobot should look like:
	// "1!MR1200HJK00000H000000001!2!MR1200HJK00000H000000002!3!MR1200HJK00000H000000003
	// "!4!MR1200HJK00000H000000004!5!0!6!0!7!0!8!0!9!0!10!0!11!0!12!0!13!0!14!0!15!0!
	// 16!0!17!0!18!0!19!0!20!0!21!0!22!0!23!0!24!0!25!0!26!0!27!0!28!0!29!0!30!0!31!0!32!0
    
	std::vector<std::string> barcodeData;
    
	// if this far then already got past "BARCODE:" and now parse the data
	while ((pos = reply.find(",", last)) != std::string::npos)
	{
        barcodeData.push_back(reply.substr(last, pos - last));
        last = pos + 1;	
	}
	    
    // the last data should end with a semi colon ';'
    if ((pos = reply.find(";", last)) != std::string::npos)
    {
        barcodeData.push_back(reply.substr(last, pos - last));
    }

    // create site translation map
    std::map<int32_t,int32_t>::iterator mapIt;
    std::map<int32_t,int32_t> l_TesterSite;
    if(_useSiteTranslation){
        getTranslatedSites(l_TesterSite,_equip.ctrl());
    }

    // Now go thru the vector in reverse order and create the BarcodeStringFromRobot.
    // BarcodeStringFromRobot is a single string token with all site barcodes in it (used by faproc and faModule).
    // BarcodeStringsFromRobot is a per site token that has a string per site in it.

    int vsize(barcodeData.size());
    std::stringstream barcodeStream;
    for (int site = 0; site < vsize; ++site)
    {
        int newsite(site);
        if(_useSiteTranslation){
            mapIt=l_TesterSite.find(site);
            if(mapIt!=l_TesterSite.end()) newsite=mapIt->second;
        }
        
        int idx = vsize - 1 - newsite;
        barcodeStream << site + 1 << "!" ;
        barcodeStream << barcodeData[idx];
        _equip.ctrl().setS(site + 1, "BarcodeStringsFromRobot", barcodeData[idx]);
        barcodeStream << "!";
    }

    _equip.ctrl().setS("BarcodeStringFromRobot",barcodeStream.str());

    tokens.push_back("OUT:TRUE");
    _logger.log(tokens);
    return;
}

/*!
 * 
 * Queries the robot with "GET2DID?" to fill in the "BarcodeStringsFromRobot" and "BarcodeStringFromRobot" variables for access by the Unison test program.
 * This method should not be called from within the equipment driver. Instead, call process2DID(). See getAndSendBarcodeData() for more general information.
 *  
 * \param[in] sitesFromRobot
 * The sites to query the robot for barcode data.
 * 
 * \remark
 * This method is "Equipment Site Translation" aware.<br>
 * That is, if the curi_conf.xml file has a mapping to go from robot sites to tester sites, this method will take the robot sites provided by the prober or handler and convert them to the tester, or Unison sites.<br>
 * 
 * \see
 * \ref equipSiteTranslation "Equipment Site Translation"<br>
 * process2DID() <br>
 * getAndSendBarcodeData() <br>
 * \ref curiBarcode <br>
 * \ref curi_conf.xml <br>
 * sendBarcodeErrorBinInfo() <br>
 * equipment_controller::sendCuriMessage() <br>
 * equipment_controller::sendCuriQuestion()
 *
 */
void BarcodeHelper::getAndSend2DIDData(const SiteVector &sitesFromRobot)
{
    Tokens tokens;
    std::string reply("");
    _equip.ctrl().curiQuery("GET2DID?", reply);

    bool barcodeError(false);
    if (reply.empty())
    {
        std::string errorStr("Did not receive response from \"GET2DID?\"");
        _equip.ctrl().sendCuriMessage("ERROR", errorStr);
        barcodeError = true;
    }

    if (barcodeError)
    {
        sendBarcodeErrorBinInfo(sitesFromRobot);
        tokens.push_back("OUT:FALSE");
        _logger.log(tokens);
        return; // binned the part so don't test.
    }

    // The response from the prober looks like the following:
    // "partid1,partid2,NULL,NULL,"
    // Site 1 information is the first string, site 4 information is the fourth string.
    // If site is not selected then NULL will be the string. Pass "NULL" 
    // For this example BarcodeStringFromRobot should look like:
    // "1!partid1!2!partid2!3!NULL!4!NULL

    std::vector<std::string> barcodeData;


    // The last data should end with a comma as well.
    size_t pos(0), last(0);
    while ((pos = reply.find(",", last)) != std::string::npos)
    {
        barcodeData.push_back(reply.substr(last, pos - last));
        last = pos + 1;	
    }

        
    // Now go thru the vector and create the BarcodeStringFromRobot.
    // BarcodeStringFromRobot is a single string token with all site barcodes in it (used by faproc and faModule).
    // BarcodeStringsFromRobot is a per site token that has a string per site in it.

    int vsize(barcodeData.size());
    std::stringstream barcodeStream;

    // create site translation map
    std::map<int32_t,int32_t>::iterator mapIt;
    std::map<int32_t,int32_t> l_TesterSite;
    if(_useSiteTranslation){
        getTranslatedSites(l_TesterSite,_equip.ctrl());
    }
    for (int site = 0; site < vsize; ++site)
    {
        int newsite(site);
        if(_useSiteTranslation){
            mapIt=l_TesterSite.find(site);
            if(mapIt!=l_TesterSite.end()) newsite=mapIt->second;
        }
        barcodeStream << site + 1 << "!" ;
        barcodeStream << barcodeData[newsite];
        _equip.ctrl().setS(site + 1, "BarcodeStringsFromRobot", barcodeData[newsite]);
        barcodeStream << "!";
    }

    _equip.ctrl().setS("BarcodeStringFromRobot",barcodeStream.str());
    tokens.push_back("OUT:TRUE");
    _logger.log(tokens);
}

/*!
 * 
 * Queries the robot with "materialid?" to fill in the "BarcodeStringsFromRobot" and "BarcodeStringFromRobot" variables for access by the Unison test program.
 * This method should not be called from within the equipment driver. Instead, call process2DID(). See getAndSendBarcodeData() for more general information.
 *  
 * \param[in] sitesFromRobot
 * The sites to query the robot for barcode data.
 * 
 * \remark
 * This method is "Equipment Site Translation" aware.<br>
 * That is, if the curi_conf.xml file has a mapping to go from robot sites to tester sites, this method will take the robot sites provided by the prober or handler and convert them to the tester, or Unison sites.<br>
 * 
 * \see
 * \ref equipSiteTranslation "Equipment Site Translation"<br>
 * process2DID() <br>
 * getAndSendBarcodeData() <br>
 * \ref curiBarcode <br>
 * \ref curi_conf.xml <br>
 * sendBarcodeErrorBinInfo() <br>
 * equipment_controller::sendCuriMessage() <br>
 * equipment_controller::sendCuriQuestion()
 *
 */
void BarcodeHelper::getAndSendMaterialIDData(const SiteVector &sitesFromRobot)
{
    Tokens tokens;
    std::string reply("");
    _equip.ctrl().curiQuery("materialid?", reply);

    if (reply.empty())
    {
        std::string errorStr("Did not receive response from \"materialid?\"");
        _equip.ctrl().sendCuriMessage("ERROR", errorStr);
        tokens.push_back("OUT:FALSE");
        _logger.log(tokens);
        return;
    }

    // The response from the handler looks like the following:
    // "Site a id:partid1:Site c id:partid3"
    // Site a information is for site 1, site c is for site 3.
    // The strings are seperated by colons and are in increasing test site number order.
    // If site is not selected then it will not be returned.
    // In the above example, only sites 1 and 3 are selected.
    // For this example BarcodeStringFromRobot should look like:
    // "1!partid1!2!!3!partid3!"

    std::map<int,std::string> barcodeData;
    size_t pos(0), last(0);
    int maxSite = 0,curSite = 0;
    std::string id;
    while ((pos = reply.find("Site", last)) != std::string::npos)
    {
        curSite = reply[pos + 5] - 'a';//find the site
        maxSite = curSite + 1;
        last = pos;
        if ((pos = reply.find(":", last)) != std::string::npos) {
            last = pos + 1;
            pos = reply.find(":", last);
            //the last data does not end with a colon ':'
            if (pos == std::string::npos) pos = reply.length(); 
            id = reply.substr(last, pos - last);
        }
        barcodeData[curSite] = id;
        last = pos + 1;	
    }
        
    // create site translation map
    std::map<int32_t,int32_t>::iterator mapIt;
    std::map<int32_t,int32_t> l_TesterSite;
    if(_useSiteTranslation){
        getTranslatedSites(l_TesterSite,_equip.ctrl());
    }

    //////////////////////////////////////
    // Now go thru the vector and create the BarcodeStringFromRobot.
    // BarcodeStringFromRobot is a single string token with all site barcodes in it (used by faproc and faModule).
    // BarcodeStringsFromRobot is a per site token that has a string per site in it.
    std::map<int,std::string>::iterator iter;
    std::stringstream barcodeStream;
    for (int site = 0; site < maxSite; ++site)
    {
        int newsite(site);
        if(_useSiteTranslation){
            mapIt=l_TesterSite.find(site);
            if(mapIt!=l_TesterSite.end()) newsite=mapIt->second;
        }

        barcodeStream << newsite + 1 << "!" ;
        iter = barcodeData.find(newsite);
        if (iter != barcodeData.end()) 
        {
            barcodeStream << iter->second; 
            _equip.ctrl().setS(site + 1, "BarcodeStringsFromRobot", iter->second);
            ++iter;
        }
        else 
        {
            _equip.ctrl().setS(site + 1, "BarcodeStringsFromRobot", "");
        }
        barcodeStream << "!";
    }
    _equip.ctrl().setS("BarcodeStringFromRobot",barcodeStream.str()); 
    tokens.push_back("OUT:TRUE");
    _logger.log(tokens);
}

/*!
 * 
 * Queries the robot with "OCRs?" to fill in the "BarcodeStringsFromRobot" and "BarcodeStringFromRobot" variables for access by the Unison test program.
 * This method should not be called from within the equipment driver. Instead, call process2DID(). See getAndSendBarcodeData() for more general information.
 *  
 * \param[in] sitesFromRobot
 * The sites to query the robot for barcode data.
 * 
 * \remark Only supports a single site.
 * 
 * \see
 * process2DID() <br>
 * getAndSendBarcodeData() <br>
 * \ref curiBarcode <br>
 *
 */
void BarcodeHelper::getAndSendOcrData(const SiteVector &sitesFromRobot)
{
    Tokens tokens;
    // Synax Angel => restrict to one site 
    // There is only one site. Go for it.
    if(1 == _equip.ctrl().sitesSupported()) {
        std::string ocrReply;
        if(_equip.ctrl().curiQuery("OCRs?", ocrReply)) {
            // Expected reply starts with "OCRs:". So erase it.
            ocrReply.erase(0, std::string("OCRs:").size());
            std::ostringstream barcodeStrStream;
            // BarcodeStringFromRobot is a single string token with all site barcodes in it (used by faproc and faModule).
            // BarcodeStringsFromRobot is a per site token that has a string per site in it.
            // OCR token is kept for no fo ST programs backward compatibility
            _equip.ctrl().setS(FIRST_SITE_NUM, "BarcodeStringsFromRobot", ocrReply);
            barcodeStrStream << FIRST_SITE_NUM << "!" << ocrReply << "!";
            _equip.ctrl().setS("BarcodeStringFromRobot", barcodeStrStream.str());
        }
        else {
            _equip.ctrl().sendCuriMessage("ERROR", "Did not receive response to \"OCRs?\" query");
            tokens.push_back("OUT:FALSE");
            _logger.log(tokens);
            return;
        }
    }
    // User requested OCR, but this is not supported in multisite yet.
    // Return "" as the OCR code.
    else {
        size_t l_test_size = _equip.ctrl().sitesSupported();
        size_t idx;
        std::ostringstream barcodeStrStream;
        for (idx = 0; idx < l_test_size; ++idx) {
            _equip.ctrl().setS(idx + FIRST_SITE_NUM, "BarcodeStringsFromRobot", "");
            barcodeStrStream << (idx + FIRST_SITE_NUM) << "!!";
        }
        _equip.ctrl().setS("BarcodeStringFromRobot", barcodeStrStream.str());
        _equip.ctrl().sendCuriMessage("ERROR","Multisite is not supported in current \"OCRs?\" protocol implementation");
        tokens.push_back("OUT:FALSE");
        _logger.log(tokens);
        return;

    }
    tokens.push_back("OUT:TRUE");
    _logger.log(tokens);
    return;
}

/*!
 * 
 * Queries the robot with "GETBARCODENUMBER" to fill in the "BarcodeStringsFromRobot" and "BarcodeStringFromRobot" variables for access by the Unison test program.<br>
 * Verifies accurate data by computing and sending checksums of received data for verification.<br>
 * This method should not be called from within the equipment driver. Instead, call process2DID(). See getAndSendBarcodeData() for more general information.<br>
 *  
 * \param[in] sitesFromRobot
 * The sites to query the robot for barcode data.
 * 
 * \remark
 * This method is "Equipment Site Translation" aware.<br>
 * That is, if the curi_conf.xml file has a mapping to go from robot sites to tester sites, this method will take the robot sites provided by the prober or handler and convert them to the tester, or Unison sites.<br>
 * 
 * \see
 * \ref equipSiteTranslation "Equipment Site Translation"<br>
 * process2DID() <br>
 * getAndSendBarcodeData() <br>
 * \ref curiBarcode <br>
 *
 */
void BarcodeHelper::getAndSendBarcodeNumber(const SiteVector &sitesFromRobot)
{
    Tokens tokens;
    // Dynamically build the query on first run
    static std::string getBarcodeNumberQuery("");
    if(getBarcodeNumberQuery.length() == 0) {
        const std::string get2dCodeNumber("GETBARCODENUMBER");
        std::ostringstream queryStream;
        queryStream << std::setfill('0') << std::setw(3) << std::dec << get2dCodeNumber.length();
        queryStream << get2dCodeNumber;
        queryStream << std::setfill('0') << std::setw(3) << barcodeNumberProtocolChecksum(get2dCodeNumber);
        getBarcodeNumberQuery = queryStream.str();
    }
    std::string barcodeQueryReply("");
    if(!_equip.ctrl().curiQuery(getBarcodeNumberQuery, barcodeQueryReply) || barcodeQueryReply.empty()) {
        _equip.ctrl().sendCuriMessage("ERROR", "GETBARCODENUMBER query failed");
        tokens.push_back("OUT:FALSE");
        _logger.log(tokens);
        return;
    }
    if(barcodeQueryReply.length() < 6) {
        _equip.ctrl().sendCuriMessage("ERROR", "GETBARCODENUMBER reply is too short (less than 6 characters)");
        tokens.push_back("OUT:FALSE");
        _logger.log(tokens);
        return;
    }
    // Split the reply:
    // chars [0,2] to 3 are the payload length
    // chars [3,length-4] are the payload
    // chars [length-3,length-1] are the payload checksum
    std::ostringstream echoStrm;
    const size_t replyLen(barcodeQueryReply.length()), payloadLen(std::stoi(barcodeQueryReply.substr(0, 3)));
    const std::string payload(barcodeQueryReply.substr(3, payloadLen));
    const unsigned int rxChkSum(std::stoi(barcodeQueryReply.substr(replyLen-3)));
    const unsigned int payloadChkSum(barcodeNumberProtocolChecksum(payload));
    // Computed and expected checksums do not match => Return
    if(rxChkSum != payloadChkSum) {
        std::ostringstream errorMsgStrm;
        errorMsgStrm << "GETBARCODENUMBER reply checksum error." << std::endl;
        errorMsgStrm << "Received checksum: " << std::setfill('0') << std::setw(3) << std::dec << rxChkSum;
        errorMsgStrm << " Computed checksum: " << std::setfill('0') << std::setw(3) << std::dec << payloadChkSum << std::endl;
        _equip.ctrl().sendCuriMessage("ERROR", errorMsgStrm.str());
        tokens.push_back("OUT:FALSE");
        _logger.log(tokens);
        return;
    }
    // First thing to do: acknowledge the handler: send:
    //  * Received barcode query length (already in payloadLen) +
    //  * "ECHO "+payload +
    //  * Received barcode query checksum (already in rxChkSum)
    std::string handlerReplyToEcho;
    echoStrm << std::setfill('0') << std::setw(3) << std::dec << payloadLen;
    echoStrm << "ECHO " << payload;
    echoStrm << std::setfill('0') << std::setw(3) << std::dec << rxChkSum;
    if(!_equip.ctrl().curiQuery(echoStrm.str(), handlerReplyToEcho)) {
        _equip.ctrl().sendCuriMessage("ERROR", "Failed to send Barcode ECHO to handler.");
        tokens.push_back("OUT:FALSE");
        _logger.log(tokens);
        return;
    }
    // Handler did not send ECHOOK. Notify user and abort.
    if (_STRNICMP_("006ECHOOK057", handlerReplyToEcho.c_str()) != 0)
    {
        // display error that received NG. show original string and echo string.
        std::ostringstream errorMsgStrm;
        errorMsgStrm << "Did not receive 'ECHOOK' for BARCODE: '" << payload << "'. Handler reply: '" << handlerReplyToEcho << "'" << std::endl;
        _equip.ctrl().sendCuriMessage("ERROR", errorMsgStrm.str());
        tokens.push_back("OUT:FALSE");
        _logger.log(tokens);
        return;
    }
    // If we're here, then all the protocol stuff was handled.
    // Just need to parse the results
    // Handler says barcode feature is disabled. No need to clear tokens here, they have
    // already been cleaned up by the last BinOut call.
    if(_STRNICMP_("BARCODEDISABLED", payload.c_str()) == 0) {
        _equip.ctrl().sendCuriMessage("ERROR", "I received BARCODEDISABLED. Please check handler setup.");
        tokens.push_back("OUT:FALSE");
        _logger.log(tokens);
        return;// false;
    }
    // We have a valid reply. Parse it
    // Response should give back comma separated responses with site 1 being the first
    // Below is a quad site example:
    //   D12345678,D23456789,D34567890,D45678901
    // If any site decode fails, the barcode number will be replaced by "DECODEFAIL" string:
    //   D12345678,DECODEFAIL,D34567890,D45678901
    // If handler fails to read back decoded barcode number for any site, the barcode number will
    // be replaced by "READBACKFAIL" string. E.g:
    //   D12345678,READBACKFAIL,D34567890,D45678901
    // If any site is disabled, the the handler will return "NA" string as the barcode. E.g for disabled sites 3 and 4:
    //   D12345678,D23456789,NA,NA
    // From the example above BarcodeStringFromRobot should look like:
    // "1!D12345678!2!D23456789!3!D34567890!4!D45678901!"
    std::istringstream payloadProcessStrm(payload);
    std::vector<std::string> barcodeData;
    bool oneBarcodeFailed(false);
    while(!payloadProcessStrm.eof() && !payloadProcessStrm.bad()) {
        std::string oneBarCode;
        std::getline(payloadProcessStrm, oneBarCode, ',');
        if(oneBarCode == "NA" || oneBarCode == "DECODEFAIL" || oneBarCode == "READBACKFAIL") {
            if(oneBarCode != "NA") { // DECODEFAIL or READBACKFAIL
                oneBarcodeFailed = true;
            }
            oneBarCode = "";
        }
        barcodeData.push_back(oneBarCode);
    }

    // create site translation map
    std::map<int32_t,int32_t>::iterator mapIt;
    std::map<int32_t,int32_t> l_TesterSite;
    if(_useSiteTranslation){
        getTranslatedSites(l_TesterSite,_equip.ctrl());
    }

    // Now go thru the vector and create the tokens
    // BarcodeStringFromRobot is a single string token with all site barcodes in it (used by faproc and faModule).
    // BarcodeStringsFromRobot/OCR (backward compatibility) is a per site token that has a string per site in it.
    const CURI_LONG siteCountToProcess(std::min(_equip.ctrl().sitesSupported(), static_cast< CURI_LONG >(barcodeData.size())));
    std::ostringstream barcodeStream;
    for(CURI_LONG site = 0; site < siteCountToProcess; ++site) {
        int newsite(site);
        if(_useSiteTranslation){
            mapIt=l_TesterSite.find(site);
            if(mapIt!=l_TesterSite.end()) newsite=mapIt->second;
        }
        const std::string ocrData(barcodeData.at(newsite));
        barcodeStream << (site + FIRST_SITE_NUM) << "!" << ocrData << "!";
        _equip.ctrl().setS(site + FIRST_SITE_NUM, "BarcodeStringsFromRobot", ocrData);
    }
    _equip.ctrl().setS("BarcodeStringFromRobot",barcodeStream.str());
    if(oneBarcodeFailed) {
        _equip.ctrl().sendCuriMessage("ERROR", "There is at least one site where barcode is DECODEFAIL or READBACKFAIL. I can't test.");
        tokens.push_back("OUT:FALSE");
        _logger.log(tokens);
        return;
    }
    tokens.push_back("OUT:TRUE");
    _logger.log(tokens);
    return;
}

namespace
{
    void parseCCDReply(const std::string& reply, std::vector< std::pair< int, std::string> >& p_ccds) {
        std::string l_reply(reply);
        // Reply starts with "CCD ", so 4 bytes length
        if(l_reply.length() > 4) {
            l_reply = l_reply.substr(4);
        }
        // CCD reply parsing. Step one: tokenize per site using ";" as delimiter
        std::stringstream tokenizer(l_reply);
        std::string token;
        while (std::getline(tokenizer, token, ';')) {
            std::string siteToken;
            std::istringstream siteTokenizer(token);
            // Get the site number
            std::getline(siteTokenizer, siteToken, ',');
            const int siteNum(atoi(siteToken.c_str()) - 1); // -1, as the handler fisrt site is site 1 while CURI 1st site is site 0
            // Get the CCD value itself
            std::getline(siteTokenizer, siteToken);
            const std::string siteCcd(siteToken == "DATANG" ? "" : siteToken);
            p_ccds.push_back(std::pair< int, std::string >(siteNum, siteCcd));
        }
    }

    struct EqualsSiteNum
    {
    public:
        EqualsSiteNum(const int s) : m_s(s) {}
        bool operator()(const std::pair< int, std::string>& l_ccd) const { return l_ccd.first == m_s; }
    private:
        const int m_s;
    };
}

/*!
 * \internal
 */
void BarcodeHelper::getAndSendCCDDataCommon(const std::vector< std::pair< int, std::string> > &ccds)
{
    Tokens tokens;
    // create site translation map
    std::map<int32_t,int32_t> l_TesterSite;
    std::map<int32_t,int32_t>::iterator mapIt;
    if(_useSiteTranslation){
        getTranslatedSites(l_TesterSite,_equip.ctrl());
    }
    
    // Ok, now I have the ccd values. Time to push them to the tester OS
    std::ostringstream barcodeStream;
    for(std::vector< std::pair< int, std::string> >::const_iterator itr = ccds.begin(); itr != ccds.end(); ++itr) {
        int newsite(itr->first); 
        if(_useSiteTranslation){
           mapIt=l_TesterSite.find(newsite);
           if(mapIt!=l_TesterSite.end()) newsite=mapIt->second;
        }

        const int siteNum(newsite + FIRST_SITE_NUM);
        std::string ccd(itr->second);
        // Remove non-alphanumeric characters (or just spaces) in the returned 2DCodes
        if(_removeNonAlnumCharsFromBarcode) {
            ccd.erase(std::remove_if(ccd.begin(), ccd.end(), std::not1(std::ptr_fun(::isalnum))), ccd.end());
        }
        else if(_removeSpacesFromBarcode) {
            ccd.erase(std::remove_if(ccd.begin(), ccd.end(),::isspace), ccd.end());
        }
        barcodeStream << siteNum << "!" << ccd << "!";
        _equip.ctrl().setS(siteNum, "OCR", ccd);
        _equip.ctrl().setS(siteNum, "BarcodeStringsFromRobot", ccd);
    }
    _equip.ctrl().setS("BarcodeStringFromRobot",barcodeStream.str());
    tokens.push_back("OUT:TRUE");
    _logger.log(tokens);
    return;
}

/*!
 * 
 * Queries the robot with "CCD [site number]?" to fill in the "BarcodeStringsFromRobot" and "BarcodeStringFromRobot" variables for access by the Unison test program.
 * This method should not be called from within the equipment driver. Instead, call process2DID(). See getAndSendBarcodeData() for more general information.
 *  
 * \param[in] sitesFromRobot
 * The sites to query the robot for barcode data.
 * 
 * \remark
 * This method is "Equipment Site Translation" aware.<br>
 * That is, if the curi_conf.xml file has a mapping to go from robot sites to tester sites, this method will take the robot sites provided by the prober or handler and convert them to the tester, or Unison sites.<br>
 * 
 * \see
 * \ref equipSiteTranslation "Equipment Site Translation"<br>
 * process2DID() <br>
 * getAndSendBarcodeData() <br>
 * \ref curiBarcode <br>
 * \ref curi_conf.xml <br>
 * sendBarcodeErrorBinInfo() <br>
 * equipment_controller::sendCuriMessage() <br>
 * equipment_controller::sendCuriQuestion()
 *
 */
void BarcodeHelper::getAndSendCCDDataQueryPerSite(const SiteVector &sitesFromRobot)
{
    Tokens tokens;
    std::string reply;
    std::vector< std::pair< int, std::string> > ccds;

    // Query the handler for CCD info once for every active site
    size_t l_test_size = _equip.ctrl().sitesSupported();
    if ((sitesFromRobot.size() * 32) < l_test_size) l_test_size = sitesFromRobot.size() * 32;

    size_t idx, arrayRef;
    for (idx=0, arrayRef = 0; idx < l_test_size; idx++, arrayRef = idx>>5) {
        unsigned int activeSite = ((sitesFromRobot.rbegin()[arrayRef] & (0x01 << idx%32)) ? 1 : 0);
        if (1 == activeSite) {
            // Site is active, send the query for this site
            const int hdlSiteNum(idx + 1); // Handler 1st site is site 1, CURI 1st site is site 0
            std::ostringstream query;
            query << "CCD " << hdlSiteNum << "?";
            if(!_equip.ctrl().curiQuery(query.str(), reply)) {
                sendBarcodeErrorBinInfo(sitesFromRobot);
                tokens.push_back("OUT:FALSE");
                _logger.log(tokens);
                return; // binned the part so don't test.
            }
            std::vector< std::pair< int, std::string> > siteCcd;
            parseCCDReply(reply, siteCcd);
            // Get the 2DCode for the active site only if any
            const std::vector< std::pair< int, std::string> >::const_iterator thisSiteCcd =
						std::find_if(siteCcd.begin(), siteCcd.end(), ::EqualsSiteNum(idx));
            // I found it, so save it
            if(thisSiteCcd != siteCcd.end()) {
                ccds.push_back(*thisSiteCcd);
            }
        }
    }

    getAndSendCCDDataCommon(ccds);
}

/*!
 * Queries the robot with "CCD?" to fill in the "BarcodeStringsFromRobot" and "BarcodeStringFromRobot" variables for access by the Unison test program.
 * This method should not be called from within the equipment driver. Instead, call process2DID(). See getAndSendBarcodeData() for more general information.
 *  
 * \param[in] sitesFromRobot
 * The sites to query the robot for barcode data.
 * 
 * \remarks
 * This is different from getAndSendCCDDataQueryPerSite(), because this sends a single query for all sites, while getAndSendCCDDataQueryPerSite() will send a query for each site, along with the site number.
 * See getAndSendCCDDataSingleQueryLC() for a protocol using all lower-case "ccd?" instead.
 * 
 * \remark
 * This method is "Equipment Site Translation" aware.<br>
 * That is, if the curi_conf.xml file has a mapping to go from robot sites to tester sites, this method will take the robot sites provided by the prober or handler and convert them to the tester, or Unison sites.<br>
 * 
 * \see
 * \ref equipSiteTranslation "Equipment Site Translation"<br>
 * getAndSendCCDDataSingleQueryLC() <br>
 * process2DID() <br>
 * getAndSendBarcodeData() <br>
 * \ref curiBarcode <br>
 * \ref curi_conf.xml <br>
 * sendBarcodeErrorBinInfo() <br>
 * equipment_controller::sendCuriMessage() <br>
 * equipment_controller::sendCuriQuestion()
 *
 */
void BarcodeHelper::getAndSendCCDDataSingleQuery(const SiteVector &sitesFromRobot)
{
    Tokens tokens;
    std::string reply;
    std::vector< std::pair< int, std::string> > ccds;

    // Query once for all sites and process
    if(!_equip.ctrl().curiQuery("CCD?", reply)) {
        sendBarcodeErrorBinInfo(sitesFromRobot);
        tokens.push_back("OUT:FALSE");
        _logger.log(tokens);
        return; // binned the part so don't test.
    }

    parseCCDReply(reply, ccds);

    getAndSendCCDDataCommon(ccds);
}

/*!
 * 
 * Returns the barcode error bin.
 * 
 * \see
 * sendBarcodeErrorBinInfo() <br>
 * setBarcodeErrorBin()
 * 
 */
uint32_t BarcodeHelper::barcodeErrorBin() const
{
    return _barcodeErrorBin;
}

/*!
 * 
 * Sets the barcode error bin.
 * 
 * \see
 * barcodeErrorBin() <br>
 * sendBarcodeErrorBinInfo()
 * 
 */
void BarcodeHelper::setBarcodeErrorBin(const uint32_t errorBin)
{
    _barcodeErrorBin = errorBin;
}

/*!
 * \internal
 */
void BarcodeHelper::updateBarcodeStringsForScanStrSNCCD(const std::vector<std::string> &ccds)
{
    const int sitesSupported(_equip.ctrl().sitesSupported());
    const int ccdsSize(ccds.size());

    std::ostringstream barcodeStrStream;
    for(int l_siteNum(0); l_siteNum < sitesSupported; ++l_siteNum)
    {
        // If site is active, push the token. Otherwise, clear it.
        std::string siteCcd("");
        if(l_siteNum < ccdsSize) {
            siteCcd = ccds.at(l_siteNum);
        }
        // Remove spaces if needed
        if(_removeSpacesFromBarcode) {
            siteCcd.erase(std::remove_if(siteCcd.begin(), siteCcd.end(),::isspace), siteCcd.end());
        }
        // Need l_siteNum+1 for Unison as site numbering starts at 1 in Unison.
        _equip.ctrl().setS(l_siteNum+1, "BarcodeStringsFromRobot", siteCcd);
        barcodeStrStream << l_siteNum+1 << "!" << siteCcd << "!";
	}
	
    _equip.ctrl().setS("BarcodeStringFromRobot", barcodeStrStream.str());

}

/*!
 * Queries the robot with "scanstring?" to fill in the "BarcodeStringsFromRobot" and "BarcodeStringFromRobot" variables for access by the Unison test program.
 * This method treats each of element in the passed-in sitesFromRobot as a site mask for 32 sites, with sitesFromRobot[0] holding sites 1 - 32.<br>
 * This method should not be called from within the equipment driver. Instead, call process2DID(). See getAndSendBarcodeData() for more general information.
 *  
 * \param[in] sitesFromRobot
 * The sites to query the robot for barcode data.
 * 
 * \see
 * process2DID() <br>
 * getAndSendBarcodeData() <br>
 * \ref curiBarcode <br>
 * \ref curi_conf.xml <br>
 * sendBarcodeErrorBinInfo() <br>
 * equipment_controller::sendCuriMessage() <br>
 * equipment_controller::sendCuriQuestion()
 *
 */
void BarcodeHelper::getAndSendScanStringData(const SiteVector &sitesFromRobot)
{
    static const std::string query("scanstring?");

    std::vector<std::string> ccds;

    getSitesForScanStrSN(sitesFromRobot, query, ccds);

    updateBarcodeStringsForScanStrSNCCD(ccds);
}

/*!
 * \internal
 */
void BarcodeHelper::getSitesForScanStrSN(const SiteVector &sitesFromRobot, const std::string &query, std::vector<std::string> &ccds)
{
    Tokens tokens;
	std::string reply;

    Tokens tempTokens;
    std::ostringstream tempstrstrm;
    int siteNdx(0);
    const int sitesSupported(_equip.ctrl().sitesSupported());
    for (SiteVector::const_iterator comboSiteItr(sitesFromRobot.begin()); ( siteNdx < sitesSupported ) and ( comboSiteItr != sitesFromRobot.end() ); ++comboSiteItr)
    {
        static const uint32_t BITS_PER_BYTE(8);
        static const uint32_t lastSite( 1 << ( ( sizeof(uint32_t) * BITS_PER_BYTE ) - 1 ) );
        const uint32_t siteMask(*comboSiteItr);
        for (uint32_t activeSite(0x01); ( activeSite <= lastSite ) and ( siteNdx < sitesSupported ); activeSite <<= 1, ++siteNdx)
        {
            const bool siteEnabled( ( activeSite & siteMask ) == activeSite );

            if (!siteEnabled)
            {
                ccds.push_back("");
                continue;
            }

            std::ostringstream scanStringQuery;
            // Build command
            if (siteNdx >= 26)
            {
                scanStringQuery << static_cast< char >( 'a' + ( siteNdx - 26 ) / 26 );
            }
            scanStringQuery << static_cast< char >( 'a' + siteNdx % 26 ) << " " << query;
            // Query the handler for 2DCode info
            std::string reply;
            if(!_equip.ctrl().curiQuery(scanStringQuery.str(), reply))
            {
                // Well... we received a SOT and should have 2DCode info, but scanstring? command failed.
                // OCR info will be cleared and SOT will be sent to the program.
                // Just expect the test program will handle it properly...
                reply = "";
            }
            ccds.push_back(reply);
        }
    }
}

/*!
 * Queries the robot with "sn?" to fill in the "BarcodeStringsFromRobot" and "BarcodeStringFromRobot" variables for access by the Unison test program.
 * This method treats each of element in the passed-in sitesFromRobot as a site mask for 32 sites, with sitesFromRobot[0] holding sites 1 - 32.<br>
 * This method should not be called from within the equipment driver. Instead, call process2DID(). See getAndSendBarcodeData() for more general information.
 *  
 * \param[in] sitesFromRobot
 * The sites to query the robot for barcode data.
 * 
 * \see
 * process2DID() <br>
 * getAndSendBarcodeData() <br>
 * \ref curiBarcode <br>
 * \ref curi_conf.xml <br>
 * sendBarcodeErrorBinInfo() <br>
 * equipment_controller::sendCuriMessage() <br>
 * equipment_controller::sendCuriQuestion()
 *
 */
void BarcodeHelper::getAndSendSNData(const SiteVector &sitesFromRobot)
{
    static const std::string query("sn?");

    std::vector<std::string> ccds;

    getSitesForScanStrSN(sitesFromRobot, query, ccds);

    updateBarcodeStringsForScanStrSNCCD(ccds);
}

/*!
 * Queries the robot with "ccd?" to fill in the "BarcodeStringsFromRobot" and "BarcodeStringFromRobot" variables for access by the Unison test program.
 * This method should not be called from within the equipment driver. Instead, call process2DID(). See getAndSendBarcodeData() for more general information.
 *  
 * \param[in] sitesFromRobot
 * The sites to query the robot for barcode data.
 * 
 * \remark See getAndSendCCDDataSingleQuery() for a protocol using all upper-case "CCD" instead.
 * 
 * \see
 * process2DID() <br>
 * getAndSendBarcodeData() <br>
 * getAndSendCCDDataSingleQuery()
 *
 */
void BarcodeHelper::getAndSendCCDDataSingleQueryLC(const SiteVector &sitesFromRobot)
{
    static const std::string ocrReplyHeader("ccd");

    std::vector<std::string> ccds;
    std::string reply;
    // Query the handler for CCD info
    if(!_equip.ctrl().curiQuery("ccd?", reply))
    {
        // Well... we received a SOT and should have CCD info, but ccd? command failed.
        // CCD info will be cleared and SOT will be sent to the program.
        // Just expect the test program will handle it properly...
        reply = "";
    }
    if(reply.length() > ocrReplyHeader.length())
    {
        reply = reply.substr(ocrReplyHeader.length());
    }
    // CCD reply parsing
    std::stringstream tokenizer;
    std::string token;
    tokenizer << reply;
    while (std::getline(tokenizer, token, ','))
    {
        ccds.push_back(token);
    }

    updateBarcodeStringsForScanStrSNCCD(ccds);
}

/*!
 * Queries the robot with "HVC"+Site Number to fill in the "BarcodeStringsFromRobot" and "BarcodeStringFromRobot" variables for access by the Unison test program.
 * This method treats each of element in the passed-in sitesFromRobot as a site mask for 32 sites, with sitesFromRobot[0] holding sites 1 - 32.<br>
 * This method should not be called from within the equipment driver. Instead, call process2DID(). See getAndSendBarcodeData() for more general information.
 *  
 * \param[in] sitesFromRobot
 * The sites to query the robot for barcode data.
 * 
 * \see
 * process2DID() <br>
 * getAndSendBarcodeData() <br>
 * \ref curiBarcode <br>
 * \ref curi_conf.xml <br>
 * sendBarcodeErrorBinInfo() <br>
 * equipment_controller::sendCuriMessage() <br>
 * equipment_controller::sendCuriQuestion()
 *
 */
void BarcodeHelper::getAndSendHVCData(const SiteVector &sitesFromRobot)
{
    Tokens tokens;
    std::string reply("");

    static std::string HVC("HVC");
    std::stringstream barcodeStream, cmdStream, strSite;
    size_t l_test_size = _equip.ctrl().sitesSupported();

    // create site translation map
    std::map<int32_t,int32_t>::iterator mapIt;
    std::map<int32_t,int32_t> l_TesterSite;
    if(_useSiteTranslation){
        getTranslatedSites(l_TesterSite,_equip.ctrl());
    }

    if ((sitesFromRobot.size() * 32) < l_test_size) l_test_size = sitesFromRobot.size() * 32;

    size_t idx, arrayRef;
    for (idx=0, arrayRef = 0; idx < l_test_size; idx++, arrayRef = idx>>5) {
        cmdStream.str(std::string());
        // Site is active, send the query for this site
        if( sitesFromRobot.rbegin()[arrayRef] & (0x01 << idx%32)){
	    strSite << std::setfill('0') << std::setw(2) << idx+1;
	    cmdStream << HVC << strSite.str();
            _equip.ctrl().curiQuery(cmdStream.str(),reply);

            int newsite(idx);
            if(_useSiteTranslation){
                mapIt=l_TesterSite.find(idx);
                if(mapIt!=l_TesterSite.end()) newsite=mapIt->second;
            }
            _equip.ctrl().setS(newsite+1, "BarcodeStringsFromRobot", reply);
            barcodeStream << newsite+1 << "!" << reply << "!";
            strSite.str(std::string());
        }
    }
    _equip.ctrl().setS("BarcodeStringFromRobot", barcodeStream.str());
    tokens.push_back("OUT:TRUE");
    _logger.log(tokens);
    return;
}

void BarcodeHelper::getAndSendCZBarcodeData(const std::vector<uint32_t> &sitesFromRobot)
{
    Tokens tokens;
    std::string reply("");
    _equip.ctrl().curiQuery("CZ BARCODE?", reply);

    bool barcodeError(false);
    if (reply.empty())
    {
        std::string errorStr("Did not receive response from \"CZ BARCODE?\"");
        _equip.ctrl().sendCuriMessage("ERROR", errorStr);
        barcodeError = true;
    }

    if (barcodeError)
    {
        sendBarcodeErrorBinInfo(sitesFromRobot);
        tokens.push_back("OUT:FALSE");
        _logger.log(tokens);
        return; // binned the part so don't test.
    }
	
    // The response from the handler looks like the following:
    // "partid1,partid2,NULL,NULL,"
    // Site 1 information is the first string, site 4 information is the fourth string.
    // If site is not selected then NULL will be the string. Pass "NULL" 
    // For this example BarcodeStringFromRobot should look like:
    // "1!partid1!2!partid2!3!NULL!4!NULL
	 					    
    std::vector<std::string> barcodeData;
	 					    		
	
    // The last data should end with a comma as well.
    size_t pos(0), last(0);
    while ((pos = reply.find(",", last)) != std::string::npos)
    {
        barcodeData.push_back(reply.substr(last, pos - last));
        last = pos + 1;	
    }
    if( last != reply.length() ){//not comma terminated
        barcodeData.push_back(reply.substr(last, reply.length()));
    }
    // Now go thru the vector and create the BarcodeStringFromRobot.
    // BarcodeStringFromRobot is a single string token with all site barcodes in it (used by faproc and faModule).
    // BarcodeStringsFromRobot is a per site token that has a string per site in it.

    int vsize(barcodeData.size());
    std::stringstream barcodeStream;

    // create site translation map
    std::map<int32_t,int32_t>::iterator mapIt;
    std::map<int32_t,int32_t> l_TesterSite;
    if(_useSiteTranslation){
        getTranslatedSites(l_TesterSite,_equip.ctrl());
    }
    for (int site = 0; site < vsize; ++site)
    {
        int newsite(site);
        if(_useSiteTranslation){
            mapIt=l_TesterSite.find(site);
            if(mapIt!=l_TesterSite.end()) newsite=mapIt->second;
        }
        barcodeStream << site + 1 << "!" ;
        barcodeStream << barcodeData[newsite];
        _equip.ctrl().setS(site + 1, "BarcodeStringsFromRobot", barcodeData[newsite]);
        barcodeStream << "!";
    }

    _equip.ctrl().setS("BarcodeStringFromRobot",barcodeStream.str());
    tokens.push_back("OUT:TRUE");
    _logger.log(tokens);
    return;
}

