/*
 * @file rfmux_gdt.h
 * @par  Package: RFMUX
 * @par  Project: RFMUX
 * @par  Copyright (c) 2023, Cohu,  Inc.
 *
 *        Author                    Date                Description of change
 *===========================================================================
 *@author Venkat Kandasamy          03/20/2023           Created.
 *
 */

#pragma once
#include "dev/UnisonDriver.h"
#include "UTLXferProperty.h"

namespace RFMUX
{
    //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // classRFMUX_GDT_Instrument
    //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    class RFMUX_GDT_Instrument : public UTL_RF_GDT_Instrument
    {
    public:
        RFMUX_GDT_Instrument(int hw_type, int baseHwType, const char *driverName) : UTL_RF_GDT_Instrument(hw_type),
                                                                              _baseHwType(baseHwType),
                                                                              _pRF_GDT_Instrument(NULL),
                                                                              _driverName((char*)driverName){/* Intentionally left blank */};
        ~RFMUX_GDT_Instrument()
        { /* Intentionally left blank */
        }

        virtual void InitializeSpecific(void);
        void GetProperties(const PinML &Pins) override;
        void ApplyProperties (const PinM& pin) override;

        // these settings for REDDragon
        virtual void GetGeneratorSettings(const RF_GENERATOR genNum, double &frequency, double &level);
        void GetMeasure(const RF_PORT portNum, RF_PORT &msrPort, RF_PORT_RCV_MODE &msrMode, RF_PORT_GAIN &msrGain);
        void GetIFFilter(const RF_PORT portNum, FloatS &ifFilter, UnsignedS &filterType);
        void GetPortModuleDiscriminator(const RF_PORT portNum, RF_PORT_DISCRIMINATOR &discriminator);
        void GetPortModuleDiplexer(const RF_PORT portNum, RF_PORT_DIPLEXER &diplexer);
        PinML GetNoiseSourcePins(void);
        double GetDSA(int port, const unsigned short index);
        bool IsDigitizerHighGain(int port);
        virtual bool DigitizerSet(int side) { return true; }
        virtual bool ExternalSet(int side) { return false; }
        void SetEditable(bool editable);

    private:
        int _baseHwType;
        char *_driverName;
        UTL_RF_GDT_Instrument *_pRF_GDT_Instrument;
        UTL_RF_GDT_Instrument *GetRedDragonGDT()
        {
            if (_pRF_GDT_Instrument == NULL)
            {
                std::vector<UTL_GDT_INSTRUMENT *> gdtList;
                UTL_DRIVER_MANAGER::GetDriverManager()->GetGDTInstrument(_baseHwType, gdtList);
                _pRF_GDT_Instrument = dynamic_cast<UTL_RF_GDT_Instrument *>(gdtList[0]);
            }
            return _pRF_GDT_Instrument;
        }
    };
}