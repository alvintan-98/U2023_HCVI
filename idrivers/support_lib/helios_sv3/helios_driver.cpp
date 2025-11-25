/*************************************************************************\
* (c) Copyright 2017-2017 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "support_lib/helios_sv3/manageHwRuntime.h"
#include "support_lib/helios_sv3/helios_timing.h"
#include "dev/UTL_ModelSupport.h" // RuntimeSupport


#include "testerbus/manager/TesterBusIf.h"

#include "instrument_generic/generic/Instrument.h"   // for LTXC::Core::Resource
#include "testerbus/manager/InstrumentTable.h"
#include "instrument_generic/generic/IdEeprom.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "support_lib/hsix/resource_converter/sv3dResourceConverter.h"

using namespace LTXC;
using namespace LTXC::Core;
using Helios::SV3DResourceConverter;

namespace {

    // This is the translation array to get group from TX channel
    int TxChanToGroup[] {-1, 1, 1, 1, 1, 2, 2, 2, 2, 3, 3, 4, 4, 3, 3, 4, 4, 5, 5, 5, 6, 5, 6, 6, 6, 7, 7, 8, 8, 7, 7, 8, 8};

    // Used by CheckCalWarning 
    static bool cal_data_warning = true;

} // End of private namespace global section.

//-------------------------------------------------------------------------------
// HELIOS_DRIVER::HELIOS_DRIVER()
//-------------------------------------------------------------------------------
HELIOS_DRIVER::HELIOS_DRIVER(
    const char *driverName, 
    const char *genericName,
    const char *driverVersion,
    UTL_DRIVER_TYPE driverType) :
    UTL_DRIVER(driverName, genericName, driverVersion, driverType)
{
}

HELIOS_DRIVER::~HELIOS_DRIVER()
{
}

//-------------------------------------------------------------------------------
void HELIOS_DRIVER::InitializeEntirePropertyCache ()
{
    for (int idx(0); idx < GetPropertiesNum(); ++idx)
        if (GetProperty(idx))
            GetProperty(idx) -> InitializeCache ();

}

//-------------------------------------------------------------------------------
void HELIOS_DRIVER::SetBertSyncErrThreshold(unsigned int value)
{
    Helios::RuntimeManager::Reference().setBertSyncErrThreshold(value);
}

//-------------------------------------------------------------------------------
unsigned int HELIOS_DRIVER::GetBertSyncErrThreshold()
{
    return Helios::RuntimeManager::Reference().getBertSyncErrThreshold();
}

//-------------------------------------------------------------------------------
bool HELIOS_DRIVER::SetDataRate(const utl_IPinML &pins, const FloatM1D &data_rate_values)
{
    bool ret = false;
    HeliosTiming *HeliosTimingPtr = HeliosTiming::GetInstance();
    if (HeliosTimingPtr != NULL){
        if (!HeliosTimingPtr -> SerdesUsageModelCheck(pins))
        {   std::stringstream err_str;
            err_str << "HSI2x: Data rates can only be set while instrument is in Serdes usage model.";
            UTL_ReportError(UTL_ERR_GENERIC_WARNING, err_str.str().c_str() );
            return false;
        }
	    ret = HeliosTimingPtr -> SetDataRate (pins, data_rate_values);
    }
    return ret;
}

//-------------------------------------------------------------------------------
bool HELIOS_DRIVER::GetDataRate(const utl_IPinML &pins, FloatM1D &data_rate_values)
{
    bool ret = false;
    HeliosTiming *HeliosTimingPtr = HeliosTiming::GetInstance();
    if (HeliosTimingPtr != NULL)
	ret = HeliosTimingPtr -> GetDataRate (pins, data_rate_values);
    return ret;
}


//-------------------------------------------------------------------------------
void HELIOS_DRIVER::CheckCalWarning(const PinML &allPins)
{
    bool    is_sim = LTXC::Core::TesterBusIf().isSimMode();

    if ((cal_data_warning) && (!is_sim) && (UTL_DRIVER_MANAGER::IsUDSProgram()))
    {
        cal_data_warning        = false;        // run the block once only
        const char signature[]  = "AaBbCcDdZz"; // The signature of cal date signature on EEPROM

	    time_t currentTime;
	    time(&currentTime);

        utl_IPinML iPins = UTL_GetInternalPinML(allPins); 

        iPins.SetFilter(getHWAttrAll());
        Core::Resource rsrc = iPins.GetFilteredTesterBusResource(); // Filt out non-HSI1x resources

        for (Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr)
        {
            int thisSlot = slotItr.getSlotId();

            char        buff1[64];
            char        buff2[256];
            HWContext   hwc;
            int         readback_current = 0;
            int         readback_expire  = 0;
            char        sig[11];

            Core::Register &reg(hwc.getRegister());
            Core::Resource const & rsrc(*slotItr);
            Core::HWContext::ResourcePusher pusher(hwc, rsrc);
            reg.setResource(rsrc);

            Core::Instrument *myInstr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(thisSlot));

            Core::Eeprom &calEep(myInstr->getEeprom("SV3_CALINFO"));
            calEep.read( hwc, 0, (unsigned char *)buff1, 64);
            buff1[10] = ' ';  // inject a space character to prevent over read signature data
            sscanf(buff1, "%s %d  %d", sig, &readback_current, &readback_expire);

            if (strncmp(sig, signature, sizeof(signature))) continue;   // Ignore the board that is not calibarated.

            if (readback_expire > currentTime)                          // Not expired yet
            {
                if (readback_expire - 183 * 24 * 3600 < currentTime)    // Within the last 6 months period 
                {
                    time_t  exp_date = readback_expire;
                    sprintf(buff2, "%s: Slot=%d Factory calibration is about to expire, expiration date is %s\n",
                        GetDriverName(), thisSlot, ctime(&exp_date));
                    UTL_ReportError(UTL_ERR_GENERIC_WARNING, buff2);
                }
            }
        }       // end of for (Core::SlotRsrcIter slotItr....
    }           // end of if ((cal_data_warning) ...
}

//-------------------------------------------------------------------------------
void HELIOS_DRIVER::CheckLaneLicense(const PinML &pins)
{
    int npins = pins.GetNumPins();
    if (npins < 0)
        return;

    std::map<int, std::set<int> > TxLanesUsage; // <slot, set<lane>>
    std::map<int, std::set<int> > RxLanesUsage; // <slot, set<lane>>

    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    ipins.SetFilter(getHWAttrAll());
    if (ipins.GetFilteredTesterBusResource().empty())
	return;

    for (SiteIter siteIter = LoadedSites.Begin(); !siteIter.End(); ++siteIter) {
        for (int ii = 0; ii < npins; ii++) {
            utl_PinSRec Rec = ipins.GetFilteredPinRec(*siteIter, ii);
            if (Rec.GetResource() >= 0) {
                if (Rec.GetHardwareType() == GetTxHWType()) {
                    TxLanesUsage[Rec.GetBoardSlot()].insert(Rec.GetBoardChannel());
                }
                else {
                    RxLanesUsage[Rec.GetBoardSlot()].insert(Rec.GetBoardChannel());
                }
            }
        }
    }
    int numLicenses = 0;
    std::map<int, std::set<int>>::iterator iter;
    for (iter = TxLanesUsage.begin(); iter!=TxLanesUsage.end(); ++iter) {
        numLicenses += ( ((iter->second).size() > 8) ? (iter->second).size() : 0); // upto 8 lanes/board are free
    }
    CheckLicense("HS-TX-LANE", numLicenses);

    numLicenses = 0;
    for (iter = RxLanesUsage.begin(); iter!=RxLanesUsage.end(); ++iter) {
        numLicenses += ( ((iter->second).size() > 8) ? (iter->second).size() : 0); // upto 8 lanes/board are free
    }
    CheckLicense("HS-RX-LANE", numLicenses);
}


//-------------------------------------------------------------------------------
bool HELIOS_DRIVER::CheckLicense(const std::string feature, const int numLicenses)
{
    bool status = true;
    static std::map<std::string, int> featureLicenseCountMap;
    if (numLicenses > 0) {
        auto itr = featureLicenseCountMap.find(feature);
        if((itr == featureLicenseCountMap.end()) || (itr->second < numLicenses)) {
            status = UTLRuntimeSupport::TestAndCheckoutLicense(feature, numLicenses);
            if(status != false) {
              featureLicenseCountMap[feature] = numLicenses; // use operator[] rather than insert or emplace so that numLicenses is always updated
            }
        }
    }
    if (status == false) {
        ostringstream msg;
        if (feature.compare("HS-TX-LANE")==0) {
            msg << GetDriverName() << " SW license violation for TX lane usages. Unable to checkout " 
                << numLicenses << " \"" << feature << "\"" << " license keys. \n";
        }
        else if (feature.compare("HS-RX-LANE")==0) {
            msg << GetDriverName() << " SW license violation for RX lane usages. Unable to checkout " 
                << numLicenses << " \"" << feature << "\"" << " license keys. \n";
        }
        else if (feature.compare("HS-TX-JITTER")==0) {
            msg << GetDriverName() << " SW license violation for jitter injection. Unable to checkout " 
                << numLicenses << " \"" << feature << "\"" << " license keys. \n";
        }
        else if (feature.compare("HS-TX-OFFSET")==0) {
            msg << GetDriverName() << " SW license violation for drive offset. Unable to checkout " 
                << numLicenses << " \"" << feature << "\"" << " license keys. \n";
        }
        else if (feature.compare("HSI1X-TX-M8G")==0) {
            msg << GetDriverName() << " SW license violation for TX memory usage. Unable to checkout " 
                << numLicenses << " \"" << feature << "\"" << " license keys. \n";
        }
        else if (feature.compare("HSI1X-RX-M1M")==0) {
            msg << GetDriverName() << " SW license violation for RX memory usage. Unable to checkout " 
                << numLicenses << " \"" << feature << "\"" << " license keys. \n";
        }
        else if (feature.compare("HS-F4G")==0) {
            msg << "Unable to program the data rate for PatternSetup \"" << RunTime.GetActivePatternSetup().GetName() << "\" for " 
                << GetDriverName() << " instrument due to SW Speed License violation. The PatternSetup requires " 
                << numLicenses << " \"" << feature << "\"" << " license keys. \n";
        }
        else {
            msg << GetDriverName() << " SW license violation. Unable to checkout " << numLicenses << " \"" << feature << "\"" << " license keys. \n";
        }
        UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, msg.str().c_str());
    }
    return status;
}


//-------------------------------------------------------------------------------
bool TxGroups::Submit(const utl_PinSRec& srec, const double val)
	{
	    bool result(true);
	    int chan (srec.GetBoardChannel());
	    int slot (srec.GetBoardSlot());

	    int group (TxChanToGroup[chan]);
	    int key (slot);
	    key <<= 4;
	    key |= group;
	    
	    SrecVal curVal(srec, val);
	    TxGroupRet ret (txGroupVal.insert(TxGroupVal::value_type(key, curVal)));
#if 0
		std::cout << "TxChanToGroup chan " << chan;
		std::cout << std::hex << " slot 0x" << slot;
		std::cout << " group 0x" << group;
		std::cout << " key 0x" << key;
		std::cout << std::dec << " val " << val << std::endl;
#endif
	    if (ret.second == false) { 
		if (ret.first->second.second != val) { // insert failed and values are different.
		    result = false;
		}
	    }
	    return result; 
	}

//-------------------------------------------------------------------------------
void TxGroups::GetSRecVal(const utl_PinSRec& srec, utl_PinSRec& prevsrec, double &prevval)
	{
	    int chan (srec.GetBoardChannel());
	    int slot (srec.GetBoardSlot());

	    int group (TxChanToGroup[chan]);
	    int key (slot);
	    key <<= 4;
	    key |= group;

	    TxGroupVal::iterator vit (txGroupVal.find(key));
	    if (vit != txGroupVal.end()) {
		prevsrec = vit->second.first; // iterator->first of pair
		prevval = vit->second.second; // iterator->second of pair		
	    }
	}

HeliosDriverMrg::HeliosDriverMrg()
{
    heliosDriverMap[Hsi1xDriver] = NULL;
    heliosDriverMap[Hsi2xDriver] = NULL;
}

HeliosDriverMrg *HeliosDriverMrg::getInstance()
{
    static HeliosDriverMrg *instance = 0;

    if (instance == 0) {
        instance = new HeliosDriverMrg();

    }
    return instance;
}

HeliosDriverMrg::~HeliosDriverMrg()
{
    heliosDriverMap.clear();
}

void HeliosDriverMrg::setHeliosDriver(HeliosDriverType heliosDriverType, HELIOS_DRIVER *heliosDrv)
{
    heliosDriverMap[heliosDriverType] = heliosDrv;
}

HELIOS_DRIVER * HeliosDriverMrg::getHeliosDriver(HeliosDriverType heliosDriverType)
{
    return heliosDriverMap[heliosDriverType];
}

// iPins should only include either HSI1x or HSI2x (not both)
HELIOS_DRIVER * HeliosDriverMrg::getHeliosDriver(const utl_IPinML &iPins)
{
    return getHeliosDriver (iPins.GetFilteredTesterBusResource());
}

// Resource should only include either HSI1x or HSI2x (not both)
HELIOS_DRIVER * HeliosDriverMrg::getHeliosDriver(const Core::Resource & rsrc)
{
    if (rsrc.any()) {
        Core::Resource allHsi1xRsrc(Helios::UTL_PHX_BOARD_NAME_HSI1x);
        allHsi1xRsrc &= rsrc;
        if (allHsi1xRsrc.any())
            return heliosDriverMap[Hsi1xDriver];

        Core::Resource allHsi2xRsrc(Helios::UTL_PHX_BOARD_NAME_HSI2x);
        allHsi2xRsrc &= rsrc;
        if (allHsi2xRsrc.any())
            return heliosDriverMap[Hsi2xDriver];
    }
    return NULL;
}
