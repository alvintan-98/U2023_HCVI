/*******************************************************************\
* (c) Copyright 2012-2014, LTX-Credence Corporation                *
*   This computer program includes Confidential, Proprietary       *
*   Information and is a trade secret of LTX-Credence.             *
*   LTX-Credence grants you a license to modify, copy, and use the *
*   code for your internal purposes only.  All other use,          *
*   exploitation, disclosure, and/or reproduction is prohibited    *
*   unless authorized in writing by an officer of LTX-Credence.    *
*   All Rights Reserved.                                           *
*   LTX-Credence Corporation provides no warranty and assumes no   *
*   liability for any defects that may be included in this code,   *
*   your use of the code, or the results of your use of this code, *
*   either direct or indirect.  In no event will LTX-Credence be   *
*   liable to you for any loss, claim, or damages arising out of   *
*   or relating in any way to your use of the code.                *
\*******************************************************************/

#include <iostream>
#include <fstream>
#include <string>

#include "testerbus/hwaccess/HWContext.h"
#include "VIS72CalRelay.h"
#include "vis72.h"


using namespace LTXC;
using namespace LTXC::Core;
using namespace LTXC::PHX_VIS72;
using namespace VIS72::VI;

namespace
{
    const int VIRTUAL_EEPROM_SIZE = 128;
    const unsigned int SPI_CHARS_WRITE = 2;
    
    /* This class mimics an I2C Eeprom object. Instead of controllign an I2C device, it controls an SPI device.
     * The reason for this is that Eeprom object can be accessed through Unison by the other drivers. 
     * For SPI devices there is no such mechanism.
     * On the HAWK instrument the MAX7301 SPI shift register is controlled through the CPIn.
     */
    const unsigned char spi_access[][2][SPI_CHARS_WRITE] =
    {
        //open          close
        {{0x24, 0x00} , {0x24, 0x01}}, //P4,  I_CALREL_CON_CAP
        {{0x25, 0x00} , {0x25, 0x01}}, //P5,  I_CALREL_CON_RES_5UA
        {{0x26, 0x00} , {0x26, 0x01}}, //P6,  I_CALREL_CON_RES_2p5MA
        {{0x27, 0x00} , {0x27, 0x01}}, //P7,  I_CALREL_CON_RES_500MA
        {{0x28, 0x00} , {0x28, 0x01}}, //P8,  I_CALREL_CON_RES_0A_LO
        {{0x29, 0x00} , {0x29, 0x01}}, //P9,  I_CALREL_CON_CAL_SNS_B0
        {{0x2A, 0x00} , {0x2A, 0x01}}, //P10, I_CALREL_CON_GRP1_SNS_B0
        {{0x2B, 0x00} , {0x2B, 0x01}}, //P11, I_CALREL_CON_GRP3_SNS_B0
        {{0x2C, 0x00} , {0x2C, 0x01}}, //P12, I_CALREL_CON_GRD_GND_B0
        {{0x2D, 0x00} , {0x2D, 0x01}}, //P13, I_CALREL_CON_GRP2_SNS_B0
        {{0x2E, 0x00} , {0x2E, 0x01}}, //P14, I_CALREL_CON_CAL_FRC_B1
        {{0x2F, 0x00} , {0x2F, 0x01}}, //P15, I_CALREL_CON_GRP3_SNS_B1
        {{0x30, 0x00} , {0x30, 0x01}}, //P16, I_CALREL_CON_CAL_FRC_B0
        {{0x31, 0x00} , {0x31, 0x01}}, //P17, I_CALREL_CON_GRP1_SNS_B1
        {{0x32, 0x00} , {0x32, 0x01}}, //P18, I_CALREL_CON_CAL_SNS_B1
        {{0x33, 0x00} , {0x33, 0x01}}, //P19, I_CALREL_CON_GRP2_SNS_B1
        {{0x34, 0x00} , {0x34, 0x01}}, //P20, I_CALREL_CON_RES_0A_HI
        {{0x35, 0x00} , {0x35, 0x01}}, //P21, I_CALREL_CON_GRD_GND_B1
        {{0x36, 0x00} , {0x36, 0x01}}, //P22, I_CALREL_CON_CAL_FRC_B2
        {{0x37, 0x00} , {0x37, 0x01}}, //P23, I_CALREL_CON_CAL_SNS_B2
        {{0x38, 0x00} , {0x38, 0x01}}, //P24, I_CALREL_CON_GRP3_SNS_B2
        {{0x39, 0x00} , {0x39, 0x01}}, //P25, I_CALREL_CON_GRD_GND_B2
        {{0x3A, 0x00} , {0x3A, 0x01}}, //P26, I_CALREL_CON_GRP2_SNS_B2
        {{0x3B, 0x00} , {0x3B, 0x01}}, //P27, I_CALREL_CON_GRP1_SNS_B2
        {{0x3C, 0x00} , {0x3C, 0x01}}, //P28, I_CALREL_CON_RES_1A
        {{0x3D, 0x00} , {0x3D, 0x01}}, //P29, I_CALREL_CON_RES_25MA
        {{0x3E, 0x00} , {0x3E, 0x01}}, //P30, I_CALREL_CON_RES_250UA
        {{0x3F, 0x00} , {0x3F, 0x01}}  //P31, I_CALREL_CON_RES_25UA
    };
    const int num_spi_access = sizeof(spi_access) / sizeof(char[SPI_CHARS_WRITE]);
    
    // set input and output ports
    const unsigned char spi_init[][SPI_CHARS_WRITE] =
    {
        {0x04, 0x01}, // power up device
        // configuration
        {0x09, 0x55}, // config port 4-7, output
        {0x0A, 0x55}, // config port 8-11, output
        {0x0B, 0x55}, // config port 12-15, output
        {0x0C, 0x55}, // config port 16-19, output
        {0x0D, 0x55}, // config port 20-23, output
        {0x0E, 0x55}, // config port 24-27, output
        {0x0F, 0x55}, // config port 28-31, output
        // defaults
        {0x44, 0x00}, // set port 4-11 at 0
        {0x4C, 0x00}, // set port 12-19 at 0
        {0x54, 0x00}, // set port 20-27 at 0
        {0x5C, 0x00}, // set port 28-31 at 0
    };
    const int num_spi_init = sizeof(spi_init) / sizeof(char[SPI_CHARS_WRITE]);
}

/**
 *  \brief Brief
 *  
 *  \param [in] iInfo   Parameter_Description
 *  \param [in] name    Parameter_Description
 *  \param [in] spibus  Parameter_Description
 *  \param [in] cpinbus Parameter_Description
 *  \return Return_Description
 *  
 *  \details Details
 */
VIS72CalRelay::VIS72CalRelay(const Core::InstrumentInfo &iInfo, const std::string &name, SPI_Bus &spibus, RegisterBus &cpinbus):
    Core::HwEeprom(iInfo, name, VIRTUAL_EEPROM_SIZE),
    _SPI_CalRelay(spibus),
    _CPIN_Bus(cpinbus)
{
}

/**
 *  \brief Resets the SPIn and SPI relays
 *  
 *  \param [in] hwc Hardware context
 */
void VIS72CalRelay::reset(HWContext &hwc)
{
    Cosmos::Mutex::Lock isolateBus(_SPI_CalRelay.getMutex());
    std::string err;
    // Initialize the SPI bus
    // init the SPI bus, but ignore the errors
    _SPI_CalRelay.init(hwc, 12/*MHz*/, Core::SPI_Bus::SPIMode0);

    for(int i = 0; i < num_spi_init; ++i)
    {
        _SPI_CalRelay.write(hwc, spi_init[i], SPI_CHARS_WRITE);
    }
    
    // check the SPI init
    for(int i = 0; i < num_spi_init; ++i)
    {
        unsigned char readcmd[SPI_CHARS_WRITE];
        readcmd[0] = spi_init[i][0] | 0x80;
        readcmd[1] = 0;
        _SPI_CalRelay.write(hwc, &readcmd[0], SPI_CHARS_WRITE);

        if(!LTXC::Core::TesterBus::TesterItf::isSimMode())
        {
        unsigned char readval[SPI_CHARS_WRITE];
        _SPI_CalRelay.read(hwc, &readval[0], SPI_CHARS_WRITE);

            if(((readval[0] & 0x7F) != spi_init[i][0]) ||
                    (readval[1] != spi_init[i][1]))
        {
            std::ostringstream cmd;
            cmd << "expected [0x" << (int)spi_init[i][0] << " 0x" << (int)spi_init[i][1]
                << "] read [0x" << (int)(readval[0] & 0x7F) << " 0x" << (int)readval[1] << "]"; 
            COSMOS_THROW(Cosmos::RuntimeError, "VIS72CalRelay::reset",
                    std::string("Internal error: SPI bus read error: ").append(cmd.str())); 
        }
    }
    }
    
    _SPI_CalRelay.disable(hwc);
    
    // Open all CPIN cal relays (parallel)
    setCPINRelay(
            hwc, 
                I_CALREL_CPIN_CON_BHF_SHF |
                I_CALREL_CPIN_CON_BHS_SHS |
                I_CALREL_CPIN_CON_BLF_SLF |
                I_CALREL_CPIN_CON_BLS_SLS |
                I_CALREL_CPIN_CON_BHG_SHG,
            I_CALREL_OPEN);
}

/**
 *  \brief Open or close an SPI relay
 *  
 *  \param [in] hwc    Hardware context
 *  \param [in] _relay Relay selection
 *  \param [in] _close close=1, open=0
 */
void VIS72CalRelay::setSPIRelay(HWContext &hwc, int _relay, int _close)
{
    Cosmos::Mutex::Lock isolateBus(_SPI_CalRelay.getMutex()); 
    std::string err;
    
    if((num_spi_access <= _relay) || (0 > _relay))
    {
        COSMOS_THROW(Cosmos::RuntimeError, "VIS72CalRelay::setSPIRelay", 
                    "Internal error: Relay index out of range"); 
    }
    
    // init the SPI bus, but ignore the errors
    _SPI_CalRelay.init(hwc, 12/*MHz*/, Core::SPI_Bus::SPIMode0);
    _SPI_CalRelay.write(hwc, &spi_access[_relay][_close][0], SPI_CHARS_WRITE);
    
    unsigned char readcmd[SPI_CHARS_WRITE];
    readcmd[0] = spi_access[_relay][_close][0] | 0x80;
    readcmd[1] = 0;    
    
    _SPI_CalRelay.write(hwc, &readcmd[0], SPI_CHARS_WRITE);

    if( !LTXC::Core::TesterBus::TesterItf::isSimMode() )
    {
    unsigned char readval[SPI_CHARS_WRITE];
    _SPI_CalRelay.read(hwc, &readval[0], SPI_CHARS_WRITE);

        if( ((readval[0] & 0x7F) != spi_access[_relay][_close][0]) ||
            (readval[1] != spi_access[_relay][_close][1]))
    {
        std::ostringstream cmd;
        cmd << "SPI Read failed: expected [0x" << (int)spi_access[_relay][_close][0] << " 0x" << (int)spi_access[_relay][_close][1]
            << "] read [0x" << (int)(readval[0] & 0x7F) << " 0x" << (int)readval[1] << "]"; 
        COSMOS_THROW(Cosmos::RuntimeError, "VIS72CalRelay::setSPIRelay",
                    std::string("Internal error: SPI bus read error: ").append(cmd.str()));
        }
    }
    
    _SPI_CalRelay.disable(hwc);
}

/**
 *  \brief Open or close a CPIn relay
 *  
 *  \param [in] hwc    Hardware context
 *  \param [in] _relay Relay selection
 *  \param [in] _close close=1, open=0
 */
void VIS72CalRelay::setCPINRelay(HWContext &hwc, int _relay, int _close)
{
    unsigned int write_cpin = 0;
    bool do_write = false;
    
    // connect the instrument to to board (CPIN)
    if((0 != (_relay & I_CALREL_CPIN_CON_BHG_SHG)))
    {
        write_cpin |= _close ? VIS72::CPIN_CALBUS_RELAYS_GS : 0;
        write_cpin |= VIS72::CPIN_CALBUS_RELAYS_GS_WE;
        do_write = true;
    }
    if((0 != (_relay & I_CALREL_CPIN_CON_BLS_SLS)))
    {
        write_cpin |= _close ? VIS72::CPIN_CALBUS_RELAYS_LS : 0;
        write_cpin |= VIS72::CPIN_CALBUS_RELAYS_LS_WE;
        do_write = true;
    }
    if((0 != (_relay & I_CALREL_CPIN_CON_BLF_SLF)))
    {
        write_cpin |= _close ? VIS72::CPIN_CALBUS_RELAYS_LF : 0;
        write_cpin |= VIS72::CPIN_CALBUS_RELAYS_LF_WE;
        do_write = true;
    }
    if((0 != (_relay & I_CALREL_CPIN_CON_BHS_SHS)))
    {
        write_cpin |= _close ? VIS72::CPIN_CALBUS_RELAYS_HS : 0;
        write_cpin |= VIS72::CPIN_CALBUS_RELAYS_HS_WE;
        do_write = true;
    }
    if((0 != (_relay & I_CALREL_CPIN_CON_BHF_SHF)))
    {
        write_cpin |= _close ? VIS72::CPIN_CALBUS_RELAYS_HF : 0;
        write_cpin |= VIS72::CPIN_CALBUS_RELAYS_HF_WE;
        do_write = true;
    }
    
    if(do_write)
    {
        _CPIN_Bus.write(VIS72::CPIN_CALBUS_RELAYS, write_cpin);
    }
    else
    {
        COSMOS_THROW(Cosmos::RuntimeError, "VIS72CalRelay::setCPINRelay", 
                    "Internal error: No CPIN relays set to write"); 
    }
}

/**
 *  \brief Eeprom interface, write function implementation.
 *  
 *  \param [in] hwc      Hardware context
 *  \param [in] addr     Address, see description
 *  \param [in] data     Data, see description
 *  \param [in] size     Size of data, must be 2
 *  \param [in] preClear ignored
 *  \param [in] byPage   ignored
 *  \return 2 or an exception.
 *  
 *  \details Details
 *  The Address specifies what function the class needs to do:
 *  0 : reset all relays to open
 *  1 : write SPI relay
 *  2 : write CPIN relay
 *  
 *  Data needs to be of size 2. index 0 determines which relay needs to be written.
 *  index 1 need to be 1 to close the relay, 0 to open the relay.
 */
int VIS72CalRelay::write(HWContext& hwc, int addr, const unsigned char data[], int size, bool preClear, bool byPage)
{
    if(2 != size)
    {
        COSMOS_THROW(Cosmos::RuntimeError, "VIS72CalRelay::eWrite", 
                    "Internal error: Expected data size 2");        
    }
    
    switch(addr)
    {
        case 0:
        {
            reset(hwc);
            break;
        }   
        case 1:
        {
            setSPIRelay(hwc, data[0], (data[1] ? I_CALREL_CLOSE:  I_CALREL_OPEN));
            break;
        }
        case 2:
        {
            setCPINRelay(hwc, data[0], (data[1] ? I_CALREL_CLOSE:  I_CALREL_OPEN));
            break;
        }
        default:
        {
            COSMOS_THROW(Cosmos::RuntimeError, "VIS72CalRelay::eWrite", 
                    "Internal error: Unknown address");
        }
    }
    
    // pretend we wrote the number of bytes given
    return size;     
}
