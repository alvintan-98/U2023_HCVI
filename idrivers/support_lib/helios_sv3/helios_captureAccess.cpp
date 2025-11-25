/****************************************************************************\
* (c) Copyright 2017-2017, LTX-Credence Corporation                          *
*   This computer program includes Confidential, Proprietary Information and *
*   is a trade secret of LTX-Credence. Unless otherwise agreed to in writing *
*   by LTX-Credence, you have no license to use or exploit this program, and *
*   all use, disclosure, and/or reproduction is prohibited unless authorized *
*   in writing by an officer of LTX-Credence. All Rights Reserved.           *
\****************************************************************************/
// helios_waveform.cpp
// This is the physical driver waveform syntax of the HELIOS.
// *****************************************************************************
#include "helios.h"
#include "stdlib.h"
#include "EV_StrBase.hxx"
#include "string_typedefs.hxx"
#include "support_lib/helios_sv3/manageHwRuntime.h"
#include "cosmlib/numeric/EngValue.h"
using namespace LTXC;
//-------------------------------------------------------------------------------
namespace {
    class HELIOS_PR_DEFINE_CAPTURE_WF : public UTL_PROPERTY_STRUCT_PINML {
    public:
        HELIOS_PR_DEFINE_CAPTURE_WF (HELIOS_DRIVER * heliosDrv) :
            UTL_PROPERTY_STRUCT_PINML (UTL_SERDES_PR_DEFINE_CAPTURE_WF,
                                       (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY |
                                                                   UTL_PROPERTY_WITHOUT_CACHE |
                                                                   UTL_PROPERTY_WITHOUT_GLOBAL_SS |
                                                                   UTL_PROPERTY_WITHOUT_LOCAL_SS)),
            heliosDriver(heliosDrv)
        {
        }
        bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
        void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) { };
    private:
        HELIOS_DRIVER *heliosDriver;
    };

    class HELIOS_PR_READ_CAPTURE_WF : public  UTL_PROPERTY_STRUCT_PINML {
    public:
        HELIOS_PR_READ_CAPTURE_WF (HELIOS_DRIVER * heliosDrv) :
            UTL_PROPERTY_STRUCT_PINML (UTL_SERDES_PR_READ_CAPTURE_WF,
                                       (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY |
                                                                   UTL_PROPERTY_WITHOUT_CACHE |
                                                                   UTL_PROPERTY_WITHOUT_GLOBAL_SS |
                                                                   UTL_PROPERTY_WITHOUT_LOCAL_SS)),
            heliosDriver(heliosDrv)
        {
        }
        bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
        void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT & value) { };
    private:
        HELIOS_DRIVER *heliosDriver;
    };

    class HELIOS_PR_READ_CAPTURE_DATA : public  UTL_PROPERTY_UNSIGNED_M2D {
    public:
        HELIOS_PR_READ_CAPTURE_DATA (HELIOS_DRIVER * heliosDrv) :
            UTL_PROPERTY_UNSIGNED_M2D (UTL_SERDES_PR_READ_CAPTURE_WF_DATA,
                                       (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY  |
                                                                   UTL_PROPERTY_WITHOUT_CACHE |
                                                                   UTL_PROPERTY_WITHOUT_VALIDATE |
                                                                   UTL_PROPERTY_WITHOUT_GLOBAL_SS |
                                                                   UTL_PROPERTY_WITHOUT_LOCAL_SS)),
            heliosDriver(heliosDrv)
        {
        }
        void Read (UnsignedM2D& value) { };
    private:
        HELIOS_DRIVER *heliosDriver;
    };

    // Structure retained between read and subsequent data collection

    // BitStream capture
    class HELIOS_PR_BITSTREAM_CAPTURE : public UTL_PROPERTY_STRUCT_PINML {
    public:
        HELIOS_PR_BITSTREAM_CAPTURE (HELIOS_DRIVER * heliosDrv) :
            UTL_PROPERTY_STRUCT_PINML (UTL_SERDES_PR_BITSTREAM_CAPTURE,
                                       (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_GLOBAL_SS |
                                                                   UTL_PROPERTY_WITHOUT_LOCAL_SS)),
            heliosDriver(heliosDrv)
        {
            /* Intentionally left blank */
        }
        bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
        void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
        void Read (const utl_IPinML& pins, UTL_GENERIC_STRUCT& value);
    private:
        HELIOS_DRIVER *heliosDriver;
    };

    // Analog capture
    class HELIOS_PR_ANALOG_CAPTURE : public UTL_PROPERTY_STRUCT_PINML {
    public:
        HELIOS_PR_ANALOG_CAPTURE (HELIOS_DRIVER * heliosDrv) :
            UTL_PROPERTY_STRUCT_PINML (UTL_SERDES_PR_ANALOG_CAPTURE,
                                       (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_GLOBAL_SS |
                                                                   UTL_PROPERTY_WITHOUT_LOCAL_SS)),
            heliosDriver(heliosDrv)
        {
            /* Intentionally left blank */
        }
        bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
        void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
        void Read (const utl_IPinML& pins, UTL_GENERIC_STRUCT& value);
    private:
        HELIOS_DRIVER *heliosDriver;
    };
}

//---------------------------------------------------------------------------
bool HELIOS_PR_DEFINE_CAPTURE_WF::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    EV_String errorStr;
    errorStr.sprintf ("%s does not support Capture.", 
                      heliosDriver->GetDriverName());
    UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString());
    return false;
}

//---------------------------------------------------------------------------
bool HELIOS_PR_READ_CAPTURE_WF::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    EV_String errorStr;
    errorStr.sprintf ("%s does not support Capture.", 
                      heliosDriver->GetDriverName());
    UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString());
    return false;
}

//---------------------------------------------------------------------------
bool HELIOS_PR_BITSTREAM_CAPTURE::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    const UTL_SERDES_BITSTREAM_CAPTURE_STRUCT& st = (const UTL_SERDES_BITSTREAM_CAPTURE_STRUCT&) value;

    std::stringstream errDetail;
    int errNum(0);
    if (pins.GetHWTypes().Contains(heliosDriver->GetTxHWType())) {
        errDetail << "Unable to setup BitStreamCapture, only valid for SERDES RX Lanes in " << (heliosDriver->GetDriverName()) << " instrument.";
        errNum=1;
    }
    else if ( st.NumUI<=0 || st.NumUI>512 ) {
        errDetail << "Unable to setup BitStreamCapture. The number of UIs must be between 1 and 512 in " << (heliosDriver->GetDriverName()) << " instrument.";
        errNum=2;
    }
    if (errNum) {
        std::string pinName(UTL_GetPinMLFromPgid(pins.GetPgid()).GetName());
        if (pinName.empty()) {
            int firstSite = 0;
            utl_IPinMLIter pinItr(pins.Begin());
            for (int errCount(0); !pinItr.End() && errCount < 6; ++pinItr) {
                if (pinItr ==  pins.Begin()) {
                    firstSite = pinItr->GetSite();
                }
                if (firstSite ==  pinItr->GetSite()) {
                    errCount++;
                    if (pinItr != pins.Begin()) {
                        pinName.append(", ");
                    }
                    pinName.append(pinItr->GetPinName());
                }
            }
            if (!pinItr.atEnd()) pinName.append("  ...\n");
        }
        errDetail<<" Pins: " << pinName;
        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errDetail.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return false;
    }
    return true;
}

void HELIOS_PR_BITSTREAM_CAPTURE::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    utl_IPinML rxPins(pins);
    rxPins.SetFilter(heliosDriver->GetRxHWType());
    if (rxPins.GetFilteredTesterBusResource().any()) {
        const UTL_SERDES_BITSTREAM_CAPTURE_STRUCT& st = (UTL_SERDES_BITSTREAM_CAPTURE_STRUCT&) value;
        Helios::RuntimeManager &rMngr(Helios::RuntimeManager::Reference());       
        switch (st.Task) {
            case UTL_SERDES_BITSTREAM_CAPTURE_SETUP_TASK:
                rMngr.setupBitStreamCapture(rxPins, st);
                break;
            case UTL_SERDES_BITSTREAM_CAPTURE_CLEAR_TASK:
                rMngr.clearBitStreamCapture(rxPins);
                break;
            default:
                break;
        }
    }
}

void HELIOS_PR_BITSTREAM_CAPTURE::Read(const utl_IPinML& pins, UTL_GENERIC_STRUCT& value)
{
    utl_IPinML rxPins(pins);
    rxPins.SetFilter(heliosDriver->GetRxHWType());
    if (rxPins.GetFilteredTesterBusResource().any()) {
        UTL_SERDES_BITSTREAM_CAPTURE_STRUCT& st = (UTL_SERDES_BITSTREAM_CAPTURE_STRUCT&) value;
        UnsignedM2D& captureData    = st.CaptureData;
        Helios::RuntimeManager &rMngr(Helios::RuntimeManager::Reference());
        rMngr.readBitStreamCapture(rxPins, captureData);
    }
}

//---------------------------------------------------------------------------
bool HELIOS_PR_ANALOG_CAPTURE::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    const UTL_SERDES_ANALOG_CAPTURE_STRUCT& st = (const UTL_SERDES_ANALOG_CAPTURE_STRUCT&) value;

    std::stringstream errDetail;
    int errNum(0);
    if (pins.GetHWTypes().Contains(heliosDriver->GetTxHWType())) {
        errDetail << "Unable to setup AnalogCapture, only valid for SERDES RX Lanes in " << (heliosDriver->GetDriverName()) << " instrument.";
        errNum=1;
    }
    else if ( st.NumUI<=0 ) {
        errDetail << "Unable to setup AnalogCapture. The number of UIs must be greater than zero in " << (heliosDriver->GetDriverName()) << " instrument.";
        errNum=2;
    }
    else if ((st.MinVoltage < HELIOS_VOD_MIN) || (st.MinVoltage > HELIOS_VOD_MAX)) {
        errDetail << "Unable to setup AnalogCapture. The MinVoltage value " << Cosmos::VoltageValue(st.MinVoltage) << " is outside the limits of min: " << Cosmos::VoltageValue(HELIOS_VOD_MIN);
        errDetail << " max: " << Cosmos::VoltageValue(HELIOS_VOD_MAX) << " for the " << (heliosDriver->GetDriverName()) << " instrument.";
        errNum=3;
    }
    else if ((st.MaxVoltage < HELIOS_VOD_MIN) || (st.MaxVoltage > HELIOS_VOD_MAX)) {
        errDetail << "Unable to setup AnalogCapture. The MaxVoltage value " << Cosmos::VoltageValue(st.MaxVoltage) << " is outside the limits of min: " << Cosmos::VoltageValue(HELIOS_VOD_MIN); 
        errDetail << " max: " << Cosmos::VoltageValue(HELIOS_VOD_MAX) << " for the " << (heliosDriver->GetDriverName()) << " instrument.";
        errNum=4;
    }
    else if (st.MaxVoltage <= st.MinVoltage) {
        errDetail << "Unable to setup AnalogCapture. The MaxVoltage value " << Cosmos::VoltageValue(st.MaxVoltage) << " must be greater than MinVoltage value ";
        errDetail << Cosmos::VoltageValue(st.MinVoltage) << " in " << (heliosDriver->GetDriverName()) << " instrument.";
        errNum=5;
    }

    if (errNum) {
        std::string pinName(UTL_GetPinMLFromPgid(pins.GetPgid()).GetName());
        if (pinName.empty()) {
            int firstSite = 0;
            utl_IPinMLIter pinItr(pins.Begin());
            for (int errCount(0); !pinItr.End() && errCount < 6; ++pinItr) {
                if (pinItr ==  pins.Begin()) {
                    firstSite = pinItr->GetSite();
                }
                if (firstSite ==  pinItr->GetSite()) {
                    errCount++;
                    if (pinItr != pins.Begin()) {
                        pinName.append(", ");
                    }
                    pinName.append(pinItr->GetPinName());
                }
            }
            if (!pinItr.atEnd()) pinName.append("  ...\n");
        }
        errDetail<<" Pins: " << pinName;
        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errDetail.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return false;
    }
    return true;
}

void HELIOS_PR_ANALOG_CAPTURE::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    utl_IPinML rxPins(pins);
    rxPins.SetFilter(heliosDriver->GetRxHWType());
    if (rxPins.GetFilteredTesterBusResource().any()) {
        const UTL_SERDES_ANALOG_CAPTURE_STRUCT& st = (UTL_SERDES_ANALOG_CAPTURE_STRUCT&) value;
        Helios::RuntimeManager &rMngr(Helios::RuntimeManager::Reference());       
        switch (st.Task) {
            case UTL_SERDES_ANALOG_CAPTURE_SETUP_TASK:
                rMngr.setupAnalogCapture(rxPins, st);
                break;
            case UTL_SERDES_ANALOG_CAPTURE_CLEAR_TASK:
                rMngr.clearAnalogCapture(rxPins);
                break;
            default:
                break;
        }
    }
}

void HELIOS_PR_ANALOG_CAPTURE::Read(const utl_IPinML& pins, UTL_GENERIC_STRUCT& value)
{
    utl_IPinML rxPins(pins);
    rxPins.SetFilter(heliosDriver->GetRxHWType());
    if (rxPins.GetFilteredTesterBusResource().any()) {
        UTL_SERDES_ANALOG_CAPTURE_STRUCT& st = (UTL_SERDES_ANALOG_CAPTURE_STRUCT&) value;
        //if (!RunTime.ConnectedToTester()) { 
            //st.CaptureData = st.SimulatedData; 
            //st.SampleInterval = st.SimulatedInterval; 
            //return;
        //}
        FloatM2D& captureData    = st.CaptureData;
        FloatM1D& sampleInterval = st.SampleInterval;
        Helios::RuntimeManager &rMngr(Helios::RuntimeManager::Reference());
        rMngr.readAnalogCapture(rxPins, captureData, sampleInterval);
    }
}

//----------------------------------------------------------------------------
//----------------------------------------------------------------------------
void HELIOS_DRIVER::InitializeCaptureAccess()
{
    RegisterProperty (new HELIOS_PR_DEFINE_CAPTURE_WF(this));
    RegisterProperty (new HELIOS_PR_READ_CAPTURE_WF(this));
    RegisterProperty (new HELIOS_PR_READ_CAPTURE_DATA(this));
    RegisterProperty (new HELIOS_PR_BITSTREAM_CAPTURE(this));
    RegisterProperty (new HELIOS_PR_ANALOG_CAPTURE(this));
}

//-------------------------------------------------------------------------------

