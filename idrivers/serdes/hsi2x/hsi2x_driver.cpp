/*************************************************************************\
* (c) Copyright 2018-2018 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "support_lib/helios_sv3/helios.h"
#include "support_lib/helios_sv3/manageHwRuntime.h"
#include "support_lib/helios_sv3/helios_timing.h"
#include "dev/UTL_ModelSupport.h" // RuntimeSupport
#include "hsi2x_properties.h"
//-------------------------------------------------------------------------------------------------
// DEFINES
//-------------------------------------------------------------------------------------------------
#define HELIOS_PHYSICAL_NAME   "HSI2x"
#define HELIOS_GENERIC_NAME    "serdes"
#define HELIOS_VERSION         BUILD_ID

#include "target_name.h" // For Unison BUILD_ID

#include "XDB/Phoenix/derived/registers/PHX_HSI2x.h"
#include "config/phx_hsi1x/HeliosGlobals.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/hwaccess/HWContext.h"

////////////////////////////////////////////////////////////////////////////////
//
uint32_t verboseLevel()
{
#if 0
    static char *tmp = getenv("VERBOSE");
    int verboseLevel = 0;
    if (tmp)
        verboseLevel = strtol(tmp, 0, 10);
    return verboseLevel;
#else
    return 0;
#endif
}

#define dname if (verboseLevel() >= 1) std::cout<<__FILE__ << ":" << __LINE__ <<":" <<__FUNCTION__  << " "

#define READ_ONLY           false
#define WRITEABLE           true
#define NO_UNITS            NULL

using namespace LTXC;
using namespace LTXC::PHX_HSI2X;
namespace LTXC {
    UTL_PROPERTY_MANAGER *propMgr;
    namespace PHX_HSI2X { 
        HSI2x_Connect *hsi2x_Connect;
        HSI2x_ConnectPath *hsi2x_ConnectPath;
        HSI2xCommonMode *hsi2x_VcomMode;
        HSI2x_VIH *hsi2x_vih;
        HSI2x_VIL *hsi2x_vil;
        HSI2x_VOB *hsi2x_vob;
        HSI2x_VCOM *hsi2x_vcom;
        HSI2x_VREF *hsi2x_vref;
        HSI2x_VSWING *hsi2x_vswing;
        HSI2x_EMPHASIS *hsi2x_emphasis;
        HSI2x_EMPHASIS_POST_TAP1 *hsi2x_emphasis_post_tap1;
        HSI2x_EMPHASIS_POST_TAP2 *hsi2x_emphasis_post_tap2;
        HSI2x_EMPHASIS_WITH_CONTROL *hsi2x_emphasis_with_control;
        HSI2x_EQUALIZATION *hsi2x_equalization;
        HSI2x_EQUALIZATION_DCGAIN *hsi2x_equalization_dcgain;
        HSI2x_EQUALIZATION_SETUP *hsi2x_equalization_setup;
        HSI2x_VOD *hsi2x_vod;
    } // PHX_HSI2X
} // LTXC

bool GetDifferentialPair (int pgid, UTL::SITE site, PinML& diffPin, bool &isPrimary)
{
    // the tester bus resource item should tell us the partner pin and whether the pin is
    // the primary of the pair or the secondary.

    const utl_PinSRec& pinRec = UTL_GetPinRecFromPgid(pgid, site);

    if (pinRec.Valid()){
        const LTXC::Core::ResourceItem& resourceItem = pinRec.GetTesterBusResourceItem();
        const std::set<std::string>& isPrimaryStringSet = resourceItem.getAttribute("pinIsPrimary");
        const std::set<std::string>& partnerPinStringSet = resourceItem.getAttribute("partnerPin");
        if (!isPrimaryStringSet.empty() && !partnerPinStringSet.empty())
        {
            string partnerPinString = *(partnerPinStringSet.begin());
            isPrimary = (*(isPrimaryStringSet.begin()) == "true");

            bool valid = false;
            // lookup partner resource by name
            LTXC::Core::Resource partnerResource(partnerPinString, &valid); 

            if (valid && !partnerResource.empty())
            {
                const LTXC::Core::ResourceItem& partnerResourceItem = partnerResource.getFirstResourceItem();
                string pinAndSiteName = partnerResourceItem.getName();          // this string is in the form pinName.site#

                string pinName = pinAndSiteName.substr(0, pinAndSiteName.find("."));   // strip off the site#

                if (!pinName.empty())
                {
                    UTL::PinM pin(pinName.c_str());                             // make a PinM initialized to the name of the pin
                    if (pin.Valid()){
                        diffPin = pin;                        
                        return true;
                    }
                }       
            }
        }
    }
    return false;
}

namespace {
    //%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
    //%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
    // Define the GDT class here to be used up by this physical driver  
    enum HSI2X_SERDES_GDT_PR
    {
        HSI2X_SERDES_GDT_PR_SPECIFIC = SERDES_GDT_PR_NUM,
        SERDES_GDT_PR_DATA_RATE,
        SERDES_GDT_PR_CONNECT_STATE_TXRX_P,
        SERDES_GDT_PR_CONNECT_STATE_TXRX_N,
        SERDES_GDT_PR_AC_COUP_RELAY_P_TXRX,
        SERDES_GDT_PR_AC_COUP_RELAY_N_TXRX,
        SERDES_GDT_PR_DC_COUP_RELAY_P_TXRX,
        SERDES_GDT_PR_DC_COUP_RELAY_N_TXRX,
        SERDES_GDT_PR_COMMON_MODE_TX_HSI2X,
        SERDES_GDT_PR_PPMU_RELAY_P_TXRX,
        SERDES_GDT_PR_PPMU_RELAY_N_TXRX
    };

    class HSI2x_TX_GDT_Instrument: public UTL_SERDES_GDT_Instrument {
    public:
        HSI2x_TX_GDT_Instrument(int hw_type): UTL_SERDES_GDT_Instrument(hw_type) { }
        ~HSI2x_TX_GDT_Instrument() { }
        void InitializeSpecific() {
            HELIOS_DRIVER *heliosDriver(HeliosDriverMrg::getInstance()->getHeliosDriver(Hsi2xDriver));
            int HwTypeTx(heliosDriver->GetTxHWType());
            std::string tabName = heliosDriver->GetDriverName();
 
            RegisterProperty (SERDES_GDT_PR_DATA_RATE,             new UTL_GDT_PROPERTY ("DataRate",         GDT_PROPERTY_TYPE_FLOAT,     "Hz",       WRITEABLE,  "DataRate",             true));
            RegisterProperty (SERDES_GDT_PR_AC_COUP_RELAY_P_TXRX,  new UTL_GDT_PROPERTY ("TXRX_AcCoupRelP",  GDT_PROPERTY_TYPE_BOOLEAN,   NO_UNITS,   READ_ONLY,  "AC Coupling Relay P",  true));
            RegisterProperty (SERDES_GDT_PR_AC_COUP_RELAY_N_TXRX,  new UTL_GDT_PROPERTY ("TXRX_AcCoupRelN",  GDT_PROPERTY_TYPE_BOOLEAN,   NO_UNITS,   READ_ONLY,  "AC Coupling Relay N",  true));
            RegisterProperty (SERDES_GDT_PR_DC_COUP_RELAY_P_TXRX,  new UTL_GDT_PROPERTY ("TXRX_DcCoupRelP",  GDT_PROPERTY_TYPE_BOOLEAN,   NO_UNITS,   READ_ONLY,  "DC Coupling Relay P",  true));
            RegisterProperty (SERDES_GDT_PR_DC_COUP_RELAY_N_TXRX,  new UTL_GDT_PROPERTY ("TXRX_DcCoupRelN",  GDT_PROPERTY_TYPE_BOOLEAN,   NO_UNITS,   READ_ONLY,  "DC Coupling Relay N",  true));
            RegisterProperty (SERDES_GDT_PR_PPMU_RELAY_P_TXRX,  new UTL_GDT_PROPERTY ("TXRX_RelPpmuP",  GDT_PROPERTY_TYPE_BOOLEAN,   NO_UNITS,   READ_ONLY,  "PPMU Relay P",  true));
            RegisterProperty (SERDES_GDT_PR_PPMU_RELAY_N_TXRX,  new UTL_GDT_PROPERTY ("TXRX_RelPpmuN",  GDT_PROPERTY_TYPE_BOOLEAN,   NO_UNITS,   READ_ONLY,  "PPMU Relay N",  true));

            //CONNECT_STATE
            RegisterProperty(SERDES_GDT_PR_CONNECT_STATE_TXRX_P, new UTL_GDT_PROPERTY("TXRX_ConnectState_P", GDT_PROPERTY_TYPE_ENUM, NO_UNITS, WRITEABLE, "CONNECT STATE P"));
            LoadEnum (SERDES_GDT_PR_CONNECT_STATE_TXRX_P,     0,  "CONNECT_OFF",  CONNECT_OFF);
            LoadEnum (SERDES_GDT_PR_CONNECT_STATE_TXRX_P,     1,  "DCL_AC_TO_DUT", SERDES_DCL_AC_TO_DUT );
            LoadEnum (SERDES_GDT_PR_CONNECT_STATE_TXRX_P,     2,  "DCL_DC_TO_DUT", SERDES_DCL_DC_TO_DUT );
            RegisterProperty(SERDES_GDT_PR_CONNECT_STATE_TXRX_N, new UTL_GDT_PROPERTY("TXRX_ConnectState_N", GDT_PROPERTY_TYPE_ENUM, NO_UNITS, WRITEABLE, "CONNECT STATE N"));
            LoadEnum (SERDES_GDT_PR_CONNECT_STATE_TXRX_N,     0,  "CONNECT_OFF",  CONNECT_OFF);
            LoadEnum (SERDES_GDT_PR_CONNECT_STATE_TXRX_N,     1,  "DCL_AC_TO_DUT", SERDES_DCL_AC_TO_DUT );
            LoadEnum (SERDES_GDT_PR_CONNECT_STATE_TXRX_N,     2,  "DCL_DC_TO_DUT", SERDES_DCL_DC_TO_DUT );

            //DRIVER
            LoadEnum (SERDES_GDT_PR_DRIVER_TX,     0,  "PATTERN",   SERDES_TX_DRIVER_PATTERN);
            LoadEnum (SERDES_GDT_PR_DRIVER_TX,     1,  "LOW",       SERDES_TX_DRIVER_LOW);
            LoadEnum (SERDES_GDT_PR_DRIVER_TX,     2,  "HIGH",      SERDES_TX_DRIVER_HIGH);
            LoadEnum (SERDES_GDT_PR_DRIVER_TX,     3,  "LOOPBACK",  SERDES_TX_DRIVER_LOOPBACK);

            //COMMON_MODE
            RegisterProperty (SERDES_GDT_PR_COMMON_MODE_TX_HSI2X,   		new UTL_GDT_PROPERTY ("TX_Common_Mode",    			GDT_PROPERTY_TYPE_ENUM,			NO_UNITS,		WRITEABLE,		"Common Mode", true));            
            LoadEnum (SERDES_GDT_PR_COMMON_MODE_TX_HSI2X,     0,  "OFF",  SERDES_TX_COMMON_MODE_OFF);
            LoadEnum (SERDES_GDT_PR_COMMON_MODE_TX_HSI2X,     1,  "ON",   SERDES_TX_COMMON_MODE_ON);
             
            RegisterProperty (SERDES_GDT_PR_VCOM_TX,	new UTL_GDT_PROPERTY ("TX_Vcom", GDT_PROPERTY_TYPE_FLOAT,		"V",			WRITEABLE,		"Vcom",							true));

            //JITTER MODE
            LoadEnum (SERDES_GDT_PR_JITTER_MODE_TX,     0,  "OFF",  		SERDES_TX_JT_MODE_OFF);
            LoadEnum (SERDES_GDT_PR_JITTER_MODE_TX,     1,  "ON",  		SERDES_TX_JT_MODE_ON);

            //WAVEFORM TYPE
            LoadEnum (SERDES_GDT_PR_WAVEFORM_TYPE_TX,     0,  "SINE_WAVE",  	SERDES_TX_JT_SINE_WAVE);

            RegisterPanel(heliosDriver->GetDriverName(), 0, new UTL_GDT_PANEL("GDT_HSI2x_TX_LINK", "HSI2x_TX.xml", (tabName + "_TX").c_str(), HwTypeTx));
            RegisterPanel(heliosDriver->GetDriverName(), 1, new UTL_GDT_PANEL("GDT_HSI2x_SEQ_WAVE_TX_Link", "HSI2x_SEQ_WAVE_TX.xml", (tabName + "_SEQ_WAVE_TX").c_str(), HwTypeTx));

        } 
    protected:  
        void GetProperties(const PinML& pins);
        void CheckProperties (const PinM& pin);
        void ApplyProperties(const PinM& pin);
        IntM1D GetConnectPath(const PinML& pins, IntM1D &valueN, IntM1D &viValueP, IntM1D &viValueN);    
    };

    IntM1D HSI2x_TX_GDT_Instrument::GetConnectPath(const PinML& pins, IntM1D &valueN, IntM1D &viValueP, IntM1D &viValueN)
    {
        dname << pins.GetName() << endl;
        int const numPins(pins.GetNumPins());
        IntM1D valueP(numPins, CONNECT_OFF);
#if 0        
        for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
        {
            SITE siteNo = siter.GetValue();
            dname << "SITE = " << *siter << std::endl;
            for (int pinNo = 0; pinNo < numPins; pinNo++) {
               std::cout << " pinNo = " << pinNo << " pinName = " << pins[pinNo].GetName() << " rscId = " << (pins[pinNo].GetResourceInstance())[*siter] << std::endl;
            }
        }
#endif        
      
        ConnectStateM1D acConnectState = SERDES.GetConnectState(pins, SERDES_DCL_AC_TO_DUT);
        ConnectStateM1D dcConnectState = SERDES.GetConnectState(pins, SERDES_DCL_DC_TO_DUT);
        VIConnectPathM1D viConnectState = VI.GetConnectPath(pins);

        for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
        {
            SITE siteNo = siter.GetValue();
            for (int pinNo = 0; pinNo < numPins; pinNo++)
            {
                PinML diffPin;
                bool isPrimary;
           
                if( GetDifferentialPair(UTL_GetPgidFromPinML(pins[pinNo]), siteNo, diffPin, isPrimary) ) {
                    ConnectStateM1D acTiedConnectState = SERDES.GetConnectState(diffPin, SERDES_DCL_AC_TO_DUT);
                    ConnectStateM1D dcTiedConnectState = SERDES.GetConnectState(diffPin, SERDES_DCL_DC_TO_DUT);
                    VIConnectPathM1D viTiedConnectState = VI.GetConnectPath(diffPin);
                    int i_ResInst = (pins[pinNo].GetResourceInstance())[*siter];
                    if (i_ResInst & 1) // P
                    {
                        if (acConnectState[siteNo][pinNo] == CONNECT_ON) valueP[siteNo][pinNo] = SERDES_DCL_AC_TO_DUT;
                        else if (dcConnectState[siteNo][pinNo] == CONNECT_ON) valueP[siteNo][pinNo] = SERDES_DCL_DC_TO_DUT;
                        if (acTiedConnectState[siteNo][0] == CONNECT_ON) valueN[siteNo][pinNo] = SERDES_DCL_AC_TO_DUT;
                        else if (dcTiedConnectState[siteNo][0] == CONNECT_ON) valueN[siteNo][pinNo] = SERDES_DCL_DC_TO_DUT;
                        if (viConnectState[siteNo][0] == VI_TO_DUT) viValueP[siteNo][pinNo] = VI_TO_DUT;
                        if (viTiedConnectState[siteNo][0] == VI_TO_DUT) viValueN[siteNo][pinNo] = VI_TO_DUT;
                    } else { // N
                        if (acConnectState[siteNo][pinNo] == CONNECT_ON) valueN[siteNo][pinNo] = SERDES_DCL_AC_TO_DUT;
                        else if (dcConnectState[siteNo][pinNo] == CONNECT_ON) valueN[siteNo][pinNo] = SERDES_DCL_DC_TO_DUT;
                        if (acTiedConnectState[siteNo][0] == CONNECT_ON) valueP[siteNo][pinNo] = SERDES_DCL_AC_TO_DUT;
                        else if (dcTiedConnectState[siteNo][0] == CONNECT_ON) valueP[siteNo][pinNo] = SERDES_DCL_DC_TO_DUT;
                        if (viConnectState[siteNo][0] == VI_TO_DUT) viValueN[siteNo][pinNo] = VI_TO_DUT;
                        if (viTiedConnectState[siteNo][0] == VI_TO_DUT) viValueP[siteNo][pinNo] = VI_TO_DUT;
                    }
                } 
            }
        }
        return valueP;
    }

    void HSI2x_TX_GDT_Instrument::GetProperties(PinML const &pins)
    {
        dname << pins.GetName() << endl;
        int const numPins(pins.GetNumPins());
        utl_IPinML ipins = UTL_GetInternalPinML(pins);
        UTL_SERDES_GDT_Instrument::GetProperties(pins);
        FloatM1D dataRate(pins.GetNumPins(), 0);
        HSI2x_DRIVER * hsi2xDriver(HSI2x_DRIVER::getInstance());

        hsi2xDriver->GetDataRate (ipins, dataRate);
        SetPropertyValueFloatM1D(SERDES_GDT_PR_DATA_RATE, pins, dataRate);

        IntM1D connectPathN(pins.GetNumPins(), CONNECT_OFF);
        IntM1D viConnectPathP(pins.GetNumPins(), VI_DISCONNECTED);
        IntM1D viConnectPathN(pins.GetNumPins(), VI_DISCONNECTED);
        IntM1D connectPathP = GetConnectPath(pins, connectPathN, viConnectPathP, viConnectPathN);

        SetPropertyValueIntM1D (SERDES_GDT_PR_CONNECT_STATE_TXRX_P, pins, connectPathP);
        SetPropertyValueIntM1D (SERDES_GDT_PR_CONNECT_STATE_TXRX_N, pins, connectPathN);
        for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
        {
            SITE siteNo = siter.GetValue();    
            for (int pinNo = 0; pinNo < numPins; pinNo++)
            {                    
                SetPropertyValueBoolS(SERDES_GDT_PR_AC_COUP_RELAY_P_TXRX, pinNo, siteNo, (connectPathP[siteNo][pinNo] == SERDES_DCL_AC_TO_DUT)); 
                SetPropertyValueBoolS(SERDES_GDT_PR_DC_COUP_RELAY_P_TXRX, pinNo, siteNo, (connectPathP[siteNo][pinNo] == SERDES_DCL_DC_TO_DUT)); 
                SetPropertyValueBoolS(SERDES_GDT_PR_PPMU_RELAY_P_TXRX, pinNo, siteNo, (viConnectPathP[siteNo][pinNo] == VI_TO_DUT)); 
                SetPropertyValueBoolS(SERDES_GDT_PR_AC_COUP_RELAY_N_TXRX, pinNo, siteNo, (connectPathN[siteNo][pinNo] == SERDES_DCL_AC_TO_DUT)); 
                SetPropertyValueBoolS(SERDES_GDT_PR_DC_COUP_RELAY_N_TXRX, pinNo, siteNo, (connectPathN[siteNo][pinNo] == SERDES_DCL_DC_TO_DUT)); 
                SetPropertyValueBoolS(SERDES_GDT_PR_PPMU_RELAY_N_TXRX, pinNo, siteNo, (viConnectPathN[siteNo][pinNo] == VI_TO_DUT)); 
            }
        }
        if (PropertyExists (SERDES_GDT_PR_COMMON_MODE_TX_HSI2X) )       {
            SetPropertyValueIntM1D (SERDES_GDT_PR_COMMON_MODE_TX_HSI2X, pins, UTL::SERDES.GetCommonMode(pins)); 
        }
            
        if (PropertyExists (SERDES_GDT_PR_VCOM_TX)) {
            SetPropertyValueFloatM1D (  SERDES_GDT_PR_VCOM_TX, pins, UTL::SERDES.GetVcom (pins));    
        }
    }


    void HSI2x_TX_GDT_Instrument::CheckProperties (const PinM& pin)
    {
        dname << pin.GetName() << std::endl;
        FloatM1D fValue;
        PinML diffPin;
        bool isPrimary;
        UTL_SERDES_GDT_Instrument::CheckProperties(pin);       
        if ( GetDifferentialPair(UTL_GetPgidFromPinML(pin), ActiveSites.Begin().GetValue(), diffPin, isPrimary)) {
            if ( PropertyExists (SERDES_GDT_PR_CONNECT_STATE_TXRX_P) && PropertyHasNewValue (SERDES_GDT_PR_CONNECT_STATE_TXRX_P, pin) )
            {
                if (!isPrimary) {
                    IntM1D connectStateP = (IntM1D)GetPropertyValueIntM1D (SERDES_GDT_PR_CONNECT_STATE_TXRX_P, pin);
                    SetPropertyValueIntM1D ( SERDES_GDT_PR_CONNECT_STATE_TXRX_P, diffPin, connectStateP);
                }
            }
            
            if ( PropertyExists (SERDES_GDT_PR_CONNECT_STATE_TXRX_N) && PropertyHasNewValue (SERDES_GDT_PR_CONNECT_STATE_TXRX_N, pin) )
            {
                if (isPrimary) {
                    IntM1D connectStateN = (IntM1D)GetPropertyValueIntM1D (SERDES_GDT_PR_CONNECT_STATE_TXRX_N, pin);
                    SetPropertyValueIntM1D ( SERDES_GDT_PR_CONNECT_STATE_TXRX_N, diffPin, connectStateN);
                }
            }
        }
    }
    
    
    void HSI2x_TX_GDT_Instrument::ApplyProperties (const PinM& pin)
    {
        dname << pin.GetName() << endl;
        bool isPrimary;
        PinML diffPin;
        UTL_SERDES_GDT_Instrument::ApplyProperties(pin);

        if (GetDifferentialPair(UTL_GetPgidFromPinML(pin), ActiveSites.Begin().GetValue(), diffPin, isPrimary)){
            if ( PropertyExists (SERDES_GDT_PR_CONNECT_STATE_TXRX_P) && PropertyHasNewValue (SERDES_GDT_PR_CONNECT_STATE_TXRX_P, pin) )
            {
                int connectStateP = (CONNECT_STATE)GetPropertyValueIntS (SERDES_GDT_PR_CONNECT_STATE_TXRX_P, pin);
                if (connectStateP == CONNECT_OFF)
                    SERDES.Disconnect(isPrimary ? pin : diffPin, SERDES_DCL_TO_DUT);
                else
                    SERDES.Connect (isPrimary ? pin : diffPin, static_cast<SerdesConnectPathS>(connectStateP));
            }
            if ( PropertyExists (SERDES_GDT_PR_CONNECT_STATE_TXRX_N) && PropertyHasNewValue (SERDES_GDT_PR_CONNECT_STATE_TXRX_N, pin) )
            {
                int connectStateN = (CONNECT_STATE)GetPropertyValueIntS (SERDES_GDT_PR_CONNECT_STATE_TXRX_N, pin);
                if (connectStateN == CONNECT_OFF)
                    SERDES.Disconnect(isPrimary ? diffPin : pin, SERDES_DCL_TO_DUT);
                else
                    SERDES.Connect (isPrimary ? diffPin : pin, static_cast<SerdesConnectPathS>(connectStateN));
            }            
        }
        if (PropertyHasNewValue(SERDES_GDT_PR_COMMON_MODE_TX_HSI2X, pin)) {
		    SERDES_COMMON_MODE common_mode = (SERDES_COMMON_MODE)GetPropertyValueIntS (SERDES_GDT_PR_COMMON_MODE_TX_HSI2X, pin);
		    UTL::SERDES.SetCommonMode (pin, common_mode);
        }

        if (PropertyHasNewValue(SERDES_GDT_PR_VCOM_TX, pin)) {
            FloatM1D vcom = GetPropertyValueFloatM1D(SERDES_GDT_PR_VCOM_TX, pin);
            UTL::SERDES.SetVcom(pin, vcom);
        }
        if (PropertyHasNewValue(SERDES_GDT_PR_DATA_RATE, pin)) {
            HSI2x_DRIVER * hsi2xDriver(HSI2x_DRIVER::getInstance());
            FloatS dataRate = GetPropertyValueFloatS(SERDES_GDT_PR_DATA_RATE, pin);
            utl_IPinML ipins(UTL_GetInternalPinML(pin));
            HeliosTiming *HeliosTimingPtr = HeliosTiming::GetInstance();
            const Core::Resource res(ipins.GetFilteredTesterBusResource());
            //SitesContext site_cxt(LOADED_SITES_TYPE);            
            //cout << "pin = " << pin.GetName() << " dataRate = " << dataRate << endl;          
            if (HeliosTimingPtr->ValidDataRate(res, dataRate))
                hsi2xDriver->SetDataRate (ipins, GetPropertyValueFloatM1D(SERDES_GDT_PR_DATA_RATE, pin));
            else {
                stringstream msg;
                msg << "HSI2x: Unable to set data rate. "
                    << "Data rate = " << dataRate << "Gbps is out of range (" << HELIOS_MIN_DATA_RATE
                    << ", " << HELIOS_MAX_DATA_RATE << ").";
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str());            
            }
        }
    }       

    class HSI2x_RX_GDT_Instrument: public UTL_SERDES_GDT_Instrument {
    public:
        HSI2x_RX_GDT_Instrument(int hw_type): UTL_SERDES_GDT_Instrument(hw_type) { }

        ~HSI2x_RX_GDT_Instrument() { }
        void InitializeSpecific() {
            HELIOS_DRIVER *heliosDriver(HeliosDriverMrg::getInstance()->getHeliosDriver(Hsi2xDriver));
            int HwTypeRx(heliosDriver->GetRxHWType());

            std::string tabName = heliosDriver->GetDriverName();
            RegisterProperty (SERDES_GDT_PR_DATA_RATE,             new UTL_GDT_PROPERTY ("DataRate",         GDT_PROPERTY_TYPE_FLOAT,    "Hz",      WRITEABLE,  "DataRate",             true));
            RegisterProperty (SERDES_GDT_PR_AC_COUP_RELAY_P_TXRX,  new UTL_GDT_PROPERTY ("TXRX_AcCoupRelP",  GDT_PROPERTY_TYPE_BOOLEAN,  NO_UNITS,  READ_ONLY,  "AC Coupling Relay P",  true));
            RegisterProperty (SERDES_GDT_PR_AC_COUP_RELAY_N_TXRX,  new UTL_GDT_PROPERTY ("TXRX_AcCoupRelN",  GDT_PROPERTY_TYPE_BOOLEAN,  NO_UNITS,  READ_ONLY,  "AC Coupling Relay N",  true));
            RegisterProperty (SERDES_GDT_PR_DC_COUP_RELAY_P_TXRX,  new UTL_GDT_PROPERTY ("TXRX_DcCoupRelP",  GDT_PROPERTY_TYPE_BOOLEAN,  NO_UNITS,  READ_ONLY,  "DC Coupling Relay P",  true));
            RegisterProperty (SERDES_GDT_PR_DC_COUP_RELAY_N_TXRX,  new UTL_GDT_PROPERTY ("TXRX_DcCoupRelN",  GDT_PROPERTY_TYPE_BOOLEAN,  NO_UNITS,  READ_ONLY,  "DC Coupling Relay N",  true));
            RegisterProperty (SERDES_GDT_PR_PPMU_RELAY_P_TXRX,  new UTL_GDT_PROPERTY ("TXRX_RelPpmuP",  GDT_PROPERTY_TYPE_BOOLEAN,   NO_UNITS,   READ_ONLY,  "PPMU Relay P",  true));
            RegisterProperty (SERDES_GDT_PR_PPMU_RELAY_N_TXRX,  new UTL_GDT_PROPERTY ("TXRX_RelPpmuN",  GDT_PROPERTY_TYPE_BOOLEAN,   NO_UNITS,   READ_ONLY,  "PPMU Relay N",  true));

            //CONNECT_STATE
            RegisterProperty(SERDES_GDT_PR_CONNECT_STATE_TXRX_P, new UTL_GDT_PROPERTY("TXRX_ConnectState_P", GDT_PROPERTY_TYPE_ENUM, NO_UNITS, WRITEABLE, "CONNECT STATE P"));
            LoadEnum (SERDES_GDT_PR_CONNECT_STATE_TXRX_P,     0,  "CONNECT_OFF",  CONNECT_OFF);
            LoadEnum (SERDES_GDT_PR_CONNECT_STATE_TXRX_P,     1,  "DCL_AC_TO_DUT", SERDES_DCL_AC_TO_DUT );
            LoadEnum (SERDES_GDT_PR_CONNECT_STATE_TXRX_P,     2,  "DCL_DC_TO_DUT", SERDES_DCL_DC_TO_DUT );
            RegisterProperty(SERDES_GDT_PR_CONNECT_STATE_TXRX_N, new UTL_GDT_PROPERTY("TXRX_ConnectState_N", GDT_PROPERTY_TYPE_ENUM, NO_UNITS, WRITEABLE, "CONNECT STATE N"));
            LoadEnum (SERDES_GDT_PR_CONNECT_STATE_TXRX_N,     0,  "CONNECT_OFF",  CONNECT_OFF);
            LoadEnum (SERDES_GDT_PR_CONNECT_STATE_TXRX_N,     1,  "DCL_AC_TO_DUT", SERDES_DCL_AC_TO_DUT );
            LoadEnum (SERDES_GDT_PR_CONNECT_STATE_TXRX_N,     2,  "DCL_DC_TO_DUT", SERDES_DCL_DC_TO_DUT );

            //LOAD
            LoadEnum (SERDES_GDT_PR_LOAD_RX,     0,  "OFF",  SERDES_RX_LOAD_OFF);
            LoadEnum (SERDES_GDT_PR_LOAD_RX,     1,  "VTT",  SERDES_RX_LOAD_VTT);

            //CMP_MODE
            LoadEnum (SERDES_GDT_PR_CMP_MODE_RX,     0,  "PATTERN",  SERDES_CMP_MODE_PATTERN);
            LoadEnum (SERDES_GDT_PR_CMP_MODE_RX,     1,  "OFF",  SERDES_CMP_MODE_OFF);
            
            RegisterPanel(heliosDriver->GetDriverName(), 0, new UTL_GDT_PANEL("GDT_HSI2x_RX_Link", "HSI2x_RX.xml", (tabName + "_RX").c_str(), HwTypeRx));
            RegisterPanel(heliosDriver->GetDriverName(), 1, new UTL_GDT_PANEL("GDT_HSI2x_SEQ_WAVE_RX_Link", "HSI2x_SEQ_WAVE_RX.xml", (tabName + "_SEQ_WAVE_RX").c_str(), HwTypeRx));
            RegisterPanel(heliosDriver->GetDriverName(), 2, new UTL_GDT_PANEL("GDT_HSI2x_EYEMEASURE_Link", "HSI2x_EYEMEASURE.xml", (tabName + "_EYEMEASURE").c_str(), HwTypeRx));
        }
    protected:
        void GetProperties(const PinML& pins);
        void CheckProperties (const PinM& pin);
        void ApplyProperties(const PinM& pin);
        IntM1D GetConnectPath(const PinML& pins, IntM1D &valueN, IntM1D &viValueP, IntM1D &viValueN);
    };
    
    IntM1D HSI2x_RX_GDT_Instrument::GetConnectPath(const PinML& pins, IntM1D &valueN, IntM1D &viValueP, IntM1D &viValueN)
    {
        dname << pins.GetName() << endl;
        int const numPins(pins.GetNumPins());
        IntM1D valueP(numPins, CONNECT_OFF);
#if 0        
        for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
        {
            SITE siteNo = siter.GetValue();
            dname << "SITE = " << *siter << std::endl;
            for (int pinNo = 0; pinNo < numPins; pinNo++) {
               std::cout << " pinNo = " << pinNo << " pinName = " << pins[pinNo].GetName() << " rscId = " << (pins[pinNo].GetResourceInstance())[*siter] << std::endl;
            }
        }
#endif        
        ConnectStateM1D acConnectState = SERDES.GetConnectState(pins, SERDES_DCL_AC_TO_DUT);
        ConnectStateM1D dcConnectState = SERDES.GetConnectState(pins, SERDES_DCL_DC_TO_DUT);
        VIConnectPathM1D viConnectState = VI.GetConnectPath(pins);
    
        for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
        {
            SITE siteNo = siter.GetValue();
            for (int pinNo = 0; pinNo < numPins; pinNo++)
            {
                PinML diffPin;
                bool isPrimary;

                if(GetDifferentialPair(UTL_GetPgidFromPinML(pins[pinNo]), siteNo, diffPin, isPrimary)) 
                {
                    ConnectStateM1D acTiedConnectState = SERDES.GetConnectState(diffPin, SERDES_DCL_AC_TO_DUT);
                    ConnectStateM1D dcTiedConnectState = SERDES.GetConnectState(diffPin, SERDES_DCL_DC_TO_DUT);
                    VIConnectPathM1D viTiedConnectState = VI.GetConnectPath(diffPin);
                    int i_ResInst = (pins[pinNo].GetResourceInstance())[*siter];
                    if (i_ResInst & 1) // P 
                    {
                        if (acConnectState[siteNo][pinNo] == CONNECT_ON) valueP[siteNo][pinNo] = SERDES_DCL_AC_TO_DUT;
                        else if (dcConnectState[siteNo][pinNo] == CONNECT_ON) valueP[siteNo][pinNo] = SERDES_DCL_DC_TO_DUT;
                        if (acTiedConnectState[siteNo][0] == CONNECT_ON) valueN[siteNo][pinNo] = SERDES_DCL_AC_TO_DUT;
                        else if (dcTiedConnectState[siteNo][0] == CONNECT_ON) valueN[siteNo][pinNo] = SERDES_DCL_DC_TO_DUT;
                        if (viConnectState[siteNo][0] == VI_TO_DUT) viValueP[siteNo][pinNo] = VI_TO_DUT;
                        if (viTiedConnectState[siteNo][0] == VI_TO_DUT) viValueN[siteNo][pinNo] = VI_TO_DUT;
                    } else { // N
                        if (acConnectState[siteNo][pinNo] == CONNECT_ON) valueN[siteNo][pinNo] = SERDES_DCL_AC_TO_DUT;
                        else if (dcConnectState[siteNo][pinNo] == CONNECT_ON) valueN[siteNo][pinNo] = SERDES_DCL_DC_TO_DUT;
                        if (acTiedConnectState[siteNo][0] == CONNECT_ON) valueP[siteNo][pinNo] = SERDES_DCL_AC_TO_DUT;
                        else if (dcTiedConnectState[siteNo][0] == CONNECT_ON) valueP[siteNo][pinNo] = SERDES_DCL_DC_TO_DUT;
                        if (viConnectState[siteNo][0] == VI_TO_DUT) viValueN[siteNo][pinNo] = VI_TO_DUT;
                        if (viTiedConnectState[siteNo][0] == VI_TO_DUT) viValueP[siteNo][pinNo] = VI_TO_DUT;
                    }
                }
            }
        }
        return valueP;
    }
    

    void HSI2x_RX_GDT_Instrument::GetProperties(PinML const &pins)
    {    
        dname << pins.GetName() << endl;
        int const numPins(pins.GetNumPins());
        utl_IPinML ipins = UTL_GetInternalPinML(pins);
        UTL_SERDES_GDT_Instrument::GetProperties(pins);

        FloatM1D dataRate(pins.GetNumPins(), 0);
        HSI2x_DRIVER * hsi2xDriver(HSI2x_DRIVER::getInstance());
        hsi2xDriver->GetDataRate (ipins, dataRate);
        
        SetPropertyValueFloatM1D(SERDES_GDT_PR_DATA_RATE, pins, dataRate);

        IntM1D connectPathN(pins.GetNumPins(), CONNECT_OFF);
        IntM1D viConnectPathP(pins.GetNumPins(), VI_DISCONNECTED);
        IntM1D viConnectPathN(pins.GetNumPins(), VI_DISCONNECTED);
        IntM1D connectPathP = GetConnectPath(pins, connectPathN, viConnectPathP, viConnectPathN);
        
        SetPropertyValueIntM1D (SERDES_GDT_PR_CONNECT_STATE_TXRX_P, pins, connectPathP);
        SetPropertyValueIntM1D (SERDES_GDT_PR_CONNECT_STATE_TXRX_N, pins, connectPathN);
        for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
        {
            SITE siteNo = siter.GetValue();    
            for (int pinNo = 0; pinNo < numPins; pinNo++)
            {                    
                SetPropertyValueBoolS(SERDES_GDT_PR_AC_COUP_RELAY_P_TXRX, pinNo, siteNo, (connectPathP[siteNo][pinNo] == SERDES_DCL_AC_TO_DUT)); 
                SetPropertyValueBoolS(SERDES_GDT_PR_DC_COUP_RELAY_P_TXRX, pinNo, siteNo, (connectPathP[siteNo][pinNo] == SERDES_DCL_DC_TO_DUT)); 
                SetPropertyValueBoolS(SERDES_GDT_PR_PPMU_RELAY_P_TXRX, pinNo, siteNo, (viConnectPathP[siteNo][pinNo] == VI_TO_DUT)); 
                SetPropertyValueBoolS(SERDES_GDT_PR_AC_COUP_RELAY_N_TXRX, pinNo, siteNo, (connectPathN[siteNo][pinNo] == SERDES_DCL_AC_TO_DUT)); 
                SetPropertyValueBoolS(SERDES_GDT_PR_DC_COUP_RELAY_N_TXRX, pinNo, siteNo, (connectPathN[siteNo][pinNo] == SERDES_DCL_DC_TO_DUT)); 
                SetPropertyValueBoolS(SERDES_GDT_PR_PPMU_RELAY_N_TXRX, pinNo, siteNo, (viConnectPathN[siteNo][pinNo] == VI_TO_DUT)); 
            }
        }
    }

    void HSI2x_RX_GDT_Instrument::CheckProperties (const PinM& pin)
    {
        dname << pin.GetName() << std::endl;
        FloatM1D fValue;
        PinML diffPin;
        bool isPrimary;
        UTL_SERDES_GDT_Instrument::CheckProperties(pin);       
        if (GetDifferentialPair(UTL_GetPgidFromPinML(pin), ActiveSites.Begin().GetValue(), diffPin, isPrimary)) {
            if ( PropertyExists (SERDES_GDT_PR_CONNECT_STATE_TXRX_P) && PropertyHasNewValue (SERDES_GDT_PR_CONNECT_STATE_TXRX_P, pin) )
            {
                if (!isPrimary) {
                    IntM1D connectStateP = (IntM1D)GetPropertyValueIntM1D (SERDES_GDT_PR_CONNECT_STATE_TXRX_P, pin);
                    SetPropertyValueIntM1D ( SERDES_GDT_PR_CONNECT_STATE_TXRX_P, diffPin, connectStateP);
                }
            }
            
            if ( PropertyExists (SERDES_GDT_PR_CONNECT_STATE_TXRX_N) && PropertyHasNewValue (SERDES_GDT_PR_CONNECT_STATE_TXRX_N, pin) )
            {
                if (isPrimary) {
                    IntM1D connectStateN = (IntM1D)GetPropertyValueIntM1D (SERDES_GDT_PR_CONNECT_STATE_TXRX_N, pin);
                    SetPropertyValueIntM1D ( SERDES_GDT_PR_CONNECT_STATE_TXRX_N, diffPin, connectStateN);
                }
            }
        }
    }
    
    void HSI2x_RX_GDT_Instrument::ApplyProperties (const PinM& pin)
    {
        dname << pin.GetName() << endl;
        PinML diffPin;
        bool isPrimary;
        UTL_SERDES_GDT_Instrument::ApplyProperties(pin);
        if(GetDifferentialPair(UTL_GetPgidFromPinML(pin), ActiveSites.Begin().GetValue(), diffPin, isPrimary)) {
            if ( PropertyExists (SERDES_GDT_PR_CONNECT_STATE_TXRX_P) && PropertyHasNewValue (SERDES_GDT_PR_CONNECT_STATE_TXRX_P, pin ) )
            {
                int connectStateP = (CONNECT_STATE)GetPropertyValueIntS (SERDES_GDT_PR_CONNECT_STATE_TXRX_P, pin);
                if (connectStateP == CONNECT_OFF)
                    SERDES.Disconnect(isPrimary ? pin : diffPin, SERDES_DCL_TO_DUT);
                else
                    SERDES.Connect (isPrimary ? pin : diffPin, static_cast<SerdesConnectPathS>(connectStateP));
            }
            if ( PropertyExists (SERDES_GDT_PR_CONNECT_STATE_TXRX_N) && PropertyHasNewValue (SERDES_GDT_PR_CONNECT_STATE_TXRX_N, pin) )
            {
                int connectStateN = (CONNECT_STATE)GetPropertyValueIntS (SERDES_GDT_PR_CONNECT_STATE_TXRX_N, pin);
                if (connectStateN == CONNECT_OFF)
                    SERDES.Disconnect(isPrimary ? diffPin : pin, SERDES_DCL_TO_DUT);
                else
                    SERDES.Connect (isPrimary ? diffPin : pin, static_cast<SerdesConnectPathS>(connectStateN));
            }
        }
        if (PropertyHasNewValue(SERDES_GDT_PR_DATA_RATE, pin)) {
            HSI2x_DRIVER * hsi2xDriver(HSI2x_DRIVER::getInstance());
            FloatS dataRate = GetPropertyValueFloatS(SERDES_GDT_PR_DATA_RATE, pin);
            utl_IPinML ipins(UTL_GetInternalPinML(pin));
            HeliosTiming *HeliosTimingPtr = HeliosTiming::GetInstance();
            const Core::Resource res(ipins.GetFilteredTesterBusResource());
            //SitesContext site_cxt(LOADED_SITES_TYPE);            
            //cout << "pin = " << pin.GetName() << " dataRate = " << dataRate << endl;          
            if (HeliosTimingPtr->ValidDataRate(res, dataRate))
                hsi2xDriver->SetDataRate (ipins, GetPropertyValueFloatM1D(SERDES_GDT_PR_DATA_RATE, pin));
            else {
                stringstream msg;
                msg << "HSI2x: Unable to set data rate. "
                    << "Data rate = " << dataRate << "Gbps is out of range (" << HELIOS_MIN_DATA_RATE
                    << ", " << HELIOS_MAX_DATA_RATE << ").";
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str());            
            }
        }        
    }       

    
////////////////////////////////////////////////////////////////////////////////
//   
    // ------------------------------------------------------------------------------
    // Private space:
    // ------------------------------------------------------------------------------
    HSI2x_DRIVER *_hsi2xDriver(NULL);

    const UTL_PROPERTY_PINBASE_INDEXER *_instIndexer(&UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer());
    const UTL_PROPERTY_PINBASE_INDEXER *_laneIndexer(&UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer());
    const UTL_PROPERTY_PINBASE_INDEXER *_txrxIndexer(&UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer());
    const UTL_PROPERTY_PINBASE_INDEXER *_PNIndexer(&UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer());
    const UTL_PROPERTY_PINBASE_INDEXER *_txrxInstIndexer(&UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer());

    // ------------------------------------------------------------------------------
    // Special ResourceDescriptor needed to support separate HWTypes for the unique TX/RX DutChannels.
    class HSI2x_RESOURCE_DESCRIPTOR : public UTL_RESOURCE_DESCRIPTOR {
    public:
        HSI2x_RESOURCE_DESCRIPTOR(const std::string &typeName, int lanesPerBrd, int itemsPerLane, int instOffs, evC_PinResourceType rsrcType):
            UTL_RESOURCE_DESCRIPTOR(typeName, lanesPerBrd, itemsPerLane, instOffs, rsrcType, UTL::PINTYPE_SERDES_PIN) { }
        ~HSI2x_RESOURCE_DESCRIPTOR() { }
       
        bool isValidRxLane(const int lane) const {
            static int validRxLanes[Helios::MAX_SERDES_LANES_PER_BOARD] = { 1,1,1,0,0,1,1,1,1,1,1,1,0,1,1,0,1,1,0,1,1,0,1,1,1,1,1,1,1,0,1,0 };
            if (lane < Helios::MAX_SERDES_LANES_PER_BOARD)
                return validRxLanes[lane];
            else
                return false;               
        }

        void Initialize(int the_res_type_id, int the_first_instance_id) {
            // Call the base class Initialize(), then fix the HWType reference.
            UTL_RESOURCE_DESCRIPTOR::Initialize(the_res_type_id, the_first_instance_id);
            HSI2x_DRIVER * hsi2xDriver(HSI2x_DRIVER::getInstance());
            for(int idx(0); idx < my_ResourceNum; ++idx) { // Point the HWType properly
                if (idx & 2) // 2,3 = HSI1x_RX
                    my_Instances[idx].SetType (my_InitialLegacyResourceType, 
                                               (isValidRxLane((idx/GetNumResourcesPerChannel()) % GetNumChannelsPerBoard())
                                                ? hsi2xDriver->GetRxHWType() : UTL_INVALID_HARDWARE_TYPE)); 
                else // 0,1 = HSI1x_TX
                    my_Instances[idx].SetType (my_InitialLegacyResourceType, hsi2xDriver->GetTxHWType()); 
            }
        }

    }; // class HSI2x_RESOURCE_DESCRIPTOR
    //------------------------------------------------------------------------------
    // Helios-Serdes is a plugin idriver.  It is loaded by our instrument ConfigDriver.
    //  This eliminates the "extern C get_<>_driver_instance() method.
    class HeliosSdFactory : public UTL_DRIVER_MANAGER::PluginFactory<HSI2x_DRIVER>
    {
    public:
        HeliosSdFactory() : UTL_DRIVER_MANAGER::UTL_DRIVER_MANAGER::PluginFactory<HSI2x_DRIVER>(HELIOS_PHYSICAL_NAME) {
            _hsi2xDriver = static_cast<HSI2x_DRIVER*>(getDriver());
        }
        ~HeliosSdFactory() {}
    };
    HeliosSdFactory myFac; // Our load-time instantiator.  Replaces the extern C get_driver interface.
} // End of private namespace global section.

//-------------------------------------------------------------------------------
//-------------------------------------------------------------------------------
// Static method to return the HELIOS driver and instument hardware types
HSI2x_DRIVER *HSI2x_DRIVER::getInstance() { return _hsi2xDriver; }

const UTL_PROPERTY_PINBASE_INDEXER &HELIOS_DRIVER::GetPNIndexer()   { return *_PNIndexer; }
//const UTL_PROPERTY_PINBASE_INDEXER &HELIOS_DRIVER::GetInstIndexer() { return *_instIndexer; }
const UTL_PROPERTY_PINBASE_INDEXER &HELIOS_DRIVER::GetLaneIndexer() { return *_laneIndexer; }
const UTL_PROPERTY_PINBASE_INDEXER &HELIOS_DRIVER::GetTxRxIndexer() { return *_txrxIndexer; }
const UTL_PROPERTY_PINBASE_INDEXER &HELIOS_DRIVER::GetTxRxInstIndexer() { return *_txrxInstIndexer; }

//-------------------------------------------------------------------------------
// HSI2x_DRIVER::HSI2x_DRIVER()
//-------------------------------------------------------------------------------
HSI2x_DRIVER::HSI2x_DRIVER() :
    HELIOS_DRIVER(HELIOS_PHYSICAL_NAME, HELIOS_GENERIC_NAME, HELIOS_VERSION, UTL_DRIVER_TYPE_PHYSICAL)
{
    // register all supported hardware types
    Core::Resource hsi2xAllTxRsrc(Helios::UTL_HWTYPE_HSI2x_TX);
    if (hsi2xAllTxRsrc.any()) { // complete board with all modules
        _txHWType = RegisterHardwareType(Helios::UTL_HWTYPE_HSI2x_TX);
    } else {
        Core::Resource hsi2xPgenTxRsrc(Helios::UTL_HWTYPE_HSI2x_PGEN_TX);
        if (hsi2xPgenTxRsrc.any()) { // board with SV3D module only
            _txHWType = RegisterHardwareType(Helios::UTL_HWTYPE_HSI2x_PGEN_TX);
        } else {
            Core::Resource hsi2xPmuTxRsrc(Helios::UTL_HWTYPE_HSI2x_PMU_TX);
           if (hsi2xPmuTxRsrc.any()) { // board with PMU module only
               _txHWType = RegisterHardwareType(Helios::UTL_HWTYPE_HSI2x_PMU_TX);
           } else { // board without SV3D and PMU modules
               _txHWType = RegisterHardwareType(Helios::UTL_HWTYPE_HSI2x_MBD_TX);
           }
        }
    }
    Core::Resource hsi2xAllRxRsrc(Helios::UTL_HWTYPE_HSI2x_RX);
    if (hsi2xAllRxRsrc.any()) { // complete board with all modules
        _rxHWType = RegisterHardwareType(Helios::UTL_HWTYPE_HSI2x_RX);
    } else {
        Core::Resource hsi2xPgenRxRsrc(Helios::UTL_HWTYPE_HSI2x_PGEN_RX);
        if (hsi2xPgenRxRsrc.any()) { // board with SV3D module only
            _rxHWType = RegisterHardwareType(Helios::UTL_HWTYPE_HSI2x_PGEN_RX);
        } else {
            Core::Resource hsi2xPmuRxRsrc(Helios::UTL_HWTYPE_HSI2x_PMU_RX);
            if (hsi2xPmuRxRsrc.any()) { // board with PMU module only
                _rxHWType = RegisterHardwareType(Helios::UTL_HWTYPE_HSI2x_PMU_RX);
            } else { // board without SV3D and PMU modules
                _rxHWType = RegisterHardwareType(Helios::UTL_HWTYPE_HSI2x_MBD_RX);
            }
        }
    }
    _heliosDriverType = Hsi2xDriver;
    HeliosDriverMrg::getInstance()->setHeliosDriver(Hsi2xDriver, this);
}

HSI2x_DRIVER::~HSI2x_DRIVER()
{
}

//-------------------------------------------------------------------------------
// We are only loaded if the PHX_HSI2X configDriver exists, so simply set our 
//  board name for the DriverManager to see what instrument we are associated with.
void HSI2x_DRIVER::SetBoardIDs (UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload)
{
    OkayToUnload = true;
    UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, Helios::UTL_PHX_BOARD_NAME_HSI2x);
}

//-------------------------------------------------------------------------------
// HSI2x_DRIVER::Initialize()
//-------------------------------------------------------------------------------
void HSI2x_DRIVER::Initialize (UTL_DRIVER_MODE driver_mode)
{
    propMgr = GetPropertyManager();
    if (UTL_DRIVER_MODE_RUNTIME == driver_mode) {

        UTL_RESOURCE_BOARD_INFO boardInfo;
        boardInfo.Revision      = "";
        boardInfo.MinVariation  = 0;
        boardInfo.MaxVariation  = 255;
        boardInfo.BoardName  = Helios::UTL_PHX_BOARD_NAME_HSI2x;
        boardInfo.PartNumber = "979-1760";

        UTL_RESOURCE_DESCRIPTOR *rsrcs(new HSI2x_RESOURCE_DESCRIPTOR(
            Helios::UTL_INSTR_NAME_HSI2x, Helios::MAX_SERDES_LANES_PER_BOARD, 
            Helios::NUM_DUTCHANNELS_PER_LANE, 1, EVc_SerDesLoopBack));
        std::vector< std::string > typePrefix;
        typePrefix.push_back( "TX" ); // TX first, then RX
        typePrefix.push_back( "RX" );
        std::vector< std::string > diffSuffix;
        diffSuffix.push_back( "P" ); // Pos first, then Neg
        diffSuffix.push_back( "N" );
        rsrcs->SetPrefixes(typePrefix);
        rsrcs->SetSuffixes(diffSuffix);
        
        boardInfo.HardwareType = _txHWType;
        rsrcs->AddHardwareType( _txHWType, boardInfo );
        boardInfo.HardwareType = _rxHWType;
        rsrcs->AddHardwareType( _rxHWType, boardInfo );

        RegisterResource (rsrcs);

        _instIndexer = new HeliosInstrIndexer(*rsrcs);
        _laneIndexer = new HeliosLaneIndexer(*rsrcs);
        _txrxIndexer = new HeliosTxRxIndexer(*rsrcs);
        _PNIndexer   = new HeliosPNIndexer(*rsrcs);
        _txrxInstIndexer = new HeliosTxRxInstIndexer(*rsrcs);

        _hwAttr_TX   = _txHWType; // Trigger HWAttr's to init after Resource assignment.
        _hwAttr_All  = _txHWType;
        _hwAttr_RX   = _rxHWType;
        _hwAttr_All += _rxHWType;

    } // if (UTL_DRIVER_MODE_RUNTIME == driver_mode)

    RegisterGDTInstrument(new HSI2x_TX_GDT_Instrument(_txHWType));
    RegisterGDTInstrument(new HSI2x_RX_GDT_Instrument(_rxHWType));

    // Separate files used for each area.
    InitializeConnect();
    InitializePinModes();
    InitializeLevels();
    InitializeTiming();
    InitializeTrigger();
    InitializeJitter();
    InitializeEyeMeasure();
    InitializeMisc();
    InitializeDefineData();
    InitializeCaptureAccess(); // All errors for current firmware.
    InitializeRuntimeControl();

} // HSI2x_DRIVER::Initialize ()

// ***************************************************************************** 
void HSI2x_DRIVER::PreInitialize()
{
    static bool InstrModesReported = false;
    if (InstrModesReported)
        return;

    // register the digital type name, initially it is uninstalled.
    UTLPatternSupport::RegisterDigitalTypeName("HSI2", false);
    std::vector<int> hwtypes;
    hwtypes.push_back(_txHWType);
    std::string pmtooltip = "HSI2x Ext_Pin control";
    std::vector<std::string> pmvals(2);
    pmvals[0] = "DIFF";
    pmvals[1] = "C_PHY";
    std::vector<std::string> pmvaltooltips(2);
    pmvaltooltips[0] = "Default pins to Differential Mode";
    pmvaltooltips[1] = "Enable pins to C-PHY Mode";

    std::set<int> hwtypes1;
    for (int ii = 0; ii < (int) hwtypes.size(); ii++)
        hwtypes1.insert(hwtypes[ii]);


    UTLInstrumentModes::AddInstrumentMode("HSI2", hwtypes1, "EXT_PIN", XPinModeFieldId, pmtooltip, "DIFF", pmvals, pmvaltooltips);
    InstrModesReported = true;
}

//-------------------------------------------------------------------------------

void HSI2x_DRIVER::InitializePinModes()
{
    LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
    int const maxResourcesPerBucket(translator.getMaxPhysicalSlotsPerCage());
    int maxChannels = maxResourcesPerBucket * Helios::MAX_DUTCHANNELS_PER_BOARD;

    RegisterProperty(new HSI2xDrvMode(this, GetLaneIndexer()));
    RegisterProperty(new HSI2xCmpMode(this, GetLaneIndexer()));
    RegisterProperty(new HSI2xLoadMode(GetLaneIndexer()));
    RegisterProperty(hsi2x_VcomMode = new HSI2xCommonMode(GetPNIndexer()));
    HSI2xJitterControlOnly *pJitterControlOnly(new HSI2xJitterControlOnly(GetLaneIndexer()));
    HSI2xJitterMode *pJitterMode(new HSI2xJitterMode(this, GetLaneIndexer(), pJitterControlOnly));
    RegisterProperty(pJitterMode);
    RegisterProperty(new HSI2xJitterWithControl(this, pJitterMode, pJitterControlOnly));
    RegisterProperty(new HSI2xInstrMode(maxChannels, GetLaneIndexer()));
}


//-------------------------------------------------------------------------------
void HSI2x_DRIVER::InitializeLevels()
{
    // I.  Structure Proporties
    RegisterProperty(new HSI2x_VIHVIL_SETUP());

    // II.  Individual Properties.
    // Tx
    RegisterProperty(hsi2x_vih = new HSI2x_VIH (GetLaneIndexer()) );
    RegisterProperty(hsi2x_vil = new HSI2x_VIL (GetLaneIndexer()) ); 
    RegisterProperty(hsi2x_vob = new HSI2x_VOB (GetLaneIndexer()) );
    RegisterProperty(hsi2x_vcom = new HSI2x_VCOM (GetPNIndexer()) );
    RegisterProperty(hsi2x_vswing = new HSI2x_VSWING (GetLaneIndexer()) );
    RegisterProperty(hsi2x_emphasis = new HSI2x_EMPHASIS (GetLaneIndexer()) );
    RegisterProperty(hsi2x_emphasis_post_tap1 = new HSI2x_EMPHASIS_POST_TAP1 (GetLaneIndexer()) );
    RegisterProperty(hsi2x_emphasis_post_tap2 = new HSI2x_EMPHASIS_POST_TAP2 (GetLaneIndexer()) );
    RegisterProperty(hsi2x_emphasis_with_control = new HSI2x_EMPHASIS_WITH_CONTROL() );

    // Rx
    RegisterProperty(hsi2x_vref = new HSI2x_VREF (GetLaneIndexer()) ); 
    RegisterProperty(hsi2x_equalization = new HSI2x_EQUALIZATION (GetLaneIndexer()) );
    RegisterProperty(hsi2x_equalization_dcgain = new HSI2x_EQUALIZATION_DCGAIN (GetLaneIndexer()) );
    RegisterProperty(hsi2x_equalization_setup = new HSI2x_EQUALIZATION_SETUP () );
    RegisterProperty(hsi2x_vod = new HSI2x_VOD (GetLaneIndexer()) );   

    // Mcl
    RegisterProperty(new HSI2x_LVL_INTR ());
}

//-------------------------------------------------------------------------------
void HSI2x_DRIVER::InitializeConnect()
{   
    LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
    int const maxResourcesPerBucket(translator.getMaxPhysicalSlotsPerCage());
    int maxChannels = maxResourcesPerBucket * Helios::MAX_DUTCHANNELS_PER_BOARD;

    RegisterProperty(hsi2x_ConnectPath = new HSI2x_ConnectPath(maxChannels));
    RegisterProperty(hsi2x_Connect = new HSI2x_Connect());    
}

void HSI2x_DRIVER::SetDUTSafeMode(bool value)
{
    UTL::Adapterboard ab = UTL::TestProg.GetActiveAdapterboard();
    const UTL::PinML &allPins = ab.GetPinList();
    if (allPins.Valid()) {
        LTXC::Core::HWContext &hwc(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext());
        LTXC::Core::Register &reg(hwc.getRegister());
        SitesContext site_cxt(LOADED_SITES_TYPE); // will cause LoadedSites to be enforced for the duration of this scope
        utl_IPinML iPins = UTL_GetInternalPinML(allPins);
        iPins.SetFilter(getHWAttrAll());
        const LTXC::Core::Resource& allRsrcs = iPins.GetFilteredTesterBusResource();
        unsigned int data = LTXC::PHX_HSI2x::SEG1::HS2::DUT_CONNECT_DUT_SAFE_WE;
        if (value) {
            data |= LTXC::PHX_HSI2x::SEG1::HS2::DUT_CONNECT_DUT_SAFE;
        }
        for (LTXC::Core::SegmentRsrcIter segItr(allRsrcs); !segItr.atEnd(); ++segItr) {
            reg.setResource(*segItr);
            reg.write(LTXC::PHX_HSI2x::SEG1::HS2::DUT_CONNECT, data);
        }
    }
}

//-------------------------------------------------------------------------------
void HSI2x_DRIVER::ProcessEvent (UTL_DRIVER_EVENT driver_event)
{
    switch (driver_event) {
        case UTL_DRIVER_EVENT_PROGRAM_PINMAP: {
            InitializeEntirePropertyCache();
            Helios::RuntimeManager &rMngr(Helios::RuntimeManager::Reference());

            UTL::Adapterboard ab = UTL::TestProg.GetActiveAdapterboard();
            const UTL::PinML &allPins = ab.GetPinList();
            if (allPins.Valid()) {
                CheckLaneLicense(allPins);
                SitesContext site_cxt(LOADED_SITES_TYPE); // will cause LoadedSites to be enforced for the duration of this scope
                utl_IPinML iPins = UTL_GetInternalPinML(allPins);
                iPins.SetFilter(getHWAttrAll());
                if (iPins.GetFilteredTesterBusResource().any()) {
                    // Since PropertyManager not in context 
                    // Need to stuff the PropertyManager in context before using it.
                    UTL_PROPERTY_MANAGER::StuffContext stuffer(propMgr, this, &allPins);
                    propMgr->WriteProperty(UTL_SERDES_PR_INITIALIZE, iPins, 1);
                    HSI2x_DRIVER::ClearDriveOffsetUsage();
                    rMngr.adapterboardChange();
                }
            }
            rMngr.setConnectState(getHWAttrAll().getTesterBusResource(), 0);
        }
        break;

        case UTL_DRIVER_EVENT_PROGRAM_POST_LOAD: {
            InitializeEntirePropertyCache();
            Helios::RuntimeManager &rMngr(Helios::RuntimeManager::Reference());
            rMngr.setConnectState(getHWAttrAll().getTesterBusResource(), 0);
            UTL::Adapterboard ab = UTL::TestProg.GetActiveAdapterboard();
            const UTL::PinML &allPins = ab.GetPinList();
            if (allPins.Valid()) {
                CheckLaneLicense(allPins);
                SitesContext site_cxt(LOADED_SITES_TYPE); // will cause LoadedSites to be enforced for the duration of this scope
                utl_IPinML iPins = UTL_GetInternalPinML(allPins);
                iPins.SetFilter(getHWAttrAll());
                if (iPins.GetFilteredTesterBusResource().any()) { 
                    // Since PropertyManager not in context 
                    // Need to stuff the PropertyManager in context before using it.
                    UTL_PROPERTY_MANAGER::StuffContext stuffer(propMgr, this, &allPins);
                    propMgr->WriteProperty(UTL_SERDES_PR_INITIALIZE, iPins, 1);
                }
            }
        }
        break;

        case UTL_DRIVER_EVENT_PROGRAM_START: {
            SetDUTSafeMode(false);
        }
        break;

        case UTL_DRIVER_EVENT_END_OF_TEST: {
        
            // clear EyeMeasure setup for all pins. 
            UTL::Adapterboard ab = UTL::TestProg.GetActiveAdapterboard();
            const UTL::PinML &allPins = ab.GetPinList();
            if (allPins.Valid()) {
                SitesContext site_cxt(LOADED_SITES_TYPE); // will cause LoadedSites to be enforced for the duration of this scope
                utl_IPinML iPins = UTL_GetInternalPinML(allPins);
                iPins.SetFilter(getHWAttrAll());
                if (iPins.GetFilteredTesterBusResource().any()) { 
                    Helios::RuntimeManager &rMngr(Helios::RuntimeManager::Reference());
                    rMngr.clearEyeMeasureSetup(iPins);
                }
            }
            SetDUTSafeMode(false);
        }
        break;
            
        case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD:
            // Help - need to set the data rate to the min rate
        break;

        default:
        break;
    }
}

