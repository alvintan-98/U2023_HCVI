/*
 * @file RFMUX_MSBConfigHelper.cpp
 * @par  Package: RFMUX
 * @par  Project: RFMUX
 * @par  Copyright (c) 2022, Cohu,  Inc.
 *
 *        Author                    Date                Description of change
 *===========================================================================
 *@author Venkat Kandasamy          12/13/2022           Created skeleton config driver based on HMM.
 *
 */

#include "RFMUX_MSBConfigHelper.h"

using namespace LTXC;
using namespace LTXC::Xseries;

namespace
{
    struct MonitorItem
    {
        int adcChannelNum;
        std::string description;

        double gain;
        double offset;
        
        double expectedVoltage;
    } 
    PORTEXP_MSB_ADC_MONITORS[9] =
   // ADC#        Description            Gain       Offset        Expected Voltage/Temp
    {{0x00,    "RF_BRICK_P3_3V",          1.0,        0.0,              3.3         },
     {0x01,    "RF_BRICK_P2_5V_FPGA",     1.0,        0.0,              2.5         },
     {0x02,    "RF_BRICK_P1_2V_FPGA",     1.0,        0.0,              1.25        },
     {0x03,    "RF_BRICK_P6V",            2.0,        0.0,              6.0         },
     {0x04,    "RF_BRICK_PN7_5V_M1",    4.333,     -3.846154,          -7.5         },
     {0x05,    "RF_BRICK_PN7_5V_M2",    4.333,     -3.846154,          -7.5         },
     {0x06,    "RF_BRICK_PN7_5V_M3",    4.333,     -3.846154,          -7.5         },
     {0x07,    "RF_BRICK_PN7_5V_M4",    4.333,     -3.846154,          -7.5         },
     {0xFF,    "ADC TEMP",              1113.3,     -257.5,            25.0         }};
   
   
   class MonitorInfo {
        Cosmos::TokenCodeSet _monTSet;
        Cosmos::TokenCode _monCode00;
        Cosmos::TokenCode _monCode01;
        Cosmos::TokenCode _monCode02;
        Cosmos::TokenCode _monCode03;
        Cosmos::TokenCode _monCode04;
        Cosmos::TokenCode _monCode05;
        Cosmos::TokenCode _monCode06;
        Cosmos::TokenCode _monCode07;
        
        Cosmos::TokenCode _monAdcTmp;
        Cosmos::TokenCode _monBrdTmp;

        MonitorInfo():
            _monCode00( "RF_BRICK_P3_3V",       0x00, _monTSet, "ADC-In0"),
            _monCode01( "RF_BRICK_P2_5V_FPGA",  0x01, _monTSet, "ADC-In1"),
            _monCode02( "RF_BRICK_P1_2V_FPGA",  0x02, _monTSet, "ADC-In2"),
            _monCode03( "RF_BRICK_P6V",         0x03, _monTSet, "ADC-In3"),
            _monCode04( "RF_BRICK_PN7_5V_M1",   0x04, _monTSet, "ADC-In4"),
            _monCode05( "RF_BRICK_PN7_5V_M2",   0x05, _monTSet, "ADC-In5"),
            _monCode06( "RF_BRICK_PN7_5V_M3",   0x06, _monTSet, "ADC-In6"),
            _monCode07( "RF_BRICK_PN7_5V_M4",   0x07, _monTSet, "ADC-In7"),
            
            _monAdcTmp( "ADC_Temp",             0x08, _monTSet, "ADC-InternalTemp"),
            _monBrdTmp( "Brd_Temp",             0x09, _monTSet, "BrdI2c_TempSense" )

        { /* Intentionally left blank */ }

        ~MonitorInfo() { /* Intentionally left blank */ }
    public:
        static const Cosmos::TokenCodeSet &get() {
            static MonitorInfo *self(new MonitorInfo);
            return self->_monTSet;
        }
        static const char *monName(int id) {
            const Cosmos::TokenCode *tcode(get().find(id));
            if (tcode) return tcode->name();
            return "unknown";
        }
    };
}

MSBConfigHelper::MSBConfigHelper(RF_ModuleSupportBoard &par) : ConfigHelper(&par)
{
}

MSBConfigHelper::~MSBConfigHelper()
{
}

void MSBConfigHelper::checkPower(Core::HWContext &hwc)
{
    // TODO
}

void MSBConfigHelper::selfReset(Core::HWContext &hwc)
{
    // TODO
}


double MSBConfigHelper::readMonitor(Core::HWContext &hwc, int modId, int monId)
{
    double result = -200.0;

    if (monId < 0 || monId > 9)
    {
        std::cout << "Invalid monitor ID used for PORTEXP MSB readMonitor! monId = " << monId << std::endl;
        return result;
    }

    // MSB DS1621 temp sensor
    if (monId == 9)
    {
        result = parent().getInstrInfo().getInstr().getBus().getTemp(hwc, true);
    }   
    // ADC temp, multiply gain first
    else if (monId == 8)
    {    
        // read from ADC, moduleId of -1 = MSB
        result = readAdcV(hwc, -1, monId);
        result = (result * PORTEXP_MSB_ADC_MONITORS[monId].gain) + PORTEXP_MSB_ADC_MONITORS[monId].offset;
    }   
    else
    {
        // read from ADC, moduleId of -1 = MSB
        result = readAdcV(hwc, -1, monId);
        //then apply gain and offset based on table above
        result = (result + PORTEXP_MSB_ADC_MONITORS[monId].offset) * PORTEXP_MSB_ADC_MONITORS[monId].gain;
    }

    return result;
}


unsigned int MSBConfigHelper::readFpgaRev(Core::HWContext &hwc)
{
    // TODO
    return 0;
}

void MSBConfigHelper::addTestRegisters(Core::TestSupport::RegisterSet &rset)
{
    // TODO
}
