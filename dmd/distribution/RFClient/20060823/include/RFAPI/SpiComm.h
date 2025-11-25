
#ifndef SPI_COMM_H
#define SPI_COMM_H

/*======================================================================*
 |                                                                      |
 | Copyright (C) 2003, Credence Systems Corp.                           |
 | 7899 Lexington Drive, Suite 201                                      |
 | Colorado Springs, CO 80920                                           |
 |                                                                      |
 | All rights reserved.                                                 |
 | The source code contained in this file is a proprietary trade secret |
 | of Credence Systems Corp. No part of this program may be copied,     |
 | transmitted, or duplicated by any means without prior written        |
 | approval of Credence Systems Corp.                                   |
 |                                                                      |
 *======================================================================*/

#include "RFAPILibrary.h"           // Place before all other Credence header files!
#include "RFTools/CSTypes.h"

const unsigned EEPROM_ON_MOTHERBOARD = 0;
const unsigned EEPROM_ON_CAL_BOARD   = 1;
const unsigned EEPROM_ON_DUT_BOARD   = 2;

INTERNAL_USE_FILE

class RFMeasurementHost;

/*======================================================================*
    SPI Signals
 *======================================================================*/
class RFAPI_LINKSPEC SpiSigs
{

public:

    SpiSigs()
    {
        m_dataToChip    = 0;
        m_dataFromChip  = 0;
        m_serialClock   = 0;
        m_chipSelectn   = 1; // not selected
        m_writeProtectn = 0; // protected
    }

    unsigned m_dataToChip    : 1;
    unsigned m_dataFromChip  : 1;
    unsigned m_serialClock   : 1;
    unsigned m_chipSelectn   : 1; // Active low
    unsigned m_writeProtectn : 1; // Active low
};



struct SpiLookAlike
{
    CSUInt32 m_dataToChip    : 1;
    CSUInt32 m_dataFromChip  : 1;
    CSUInt32 m_serialClock   : 1;
    CSUInt32 m_chipSelectn   : 1;
    CSUInt32 m_writeProtectn : 1;
};
union SpiUnion
{
    SpiLookAlike theBits;
    CSUInt32 theInt;
};



/*======================================================================*
    interface for all spiComm implementations:
 *======================================================================*/
class RFAPI_LINKSPEC SpiComm
{

public:

/*======================================================================*
    Constructor
 *======================================================================*/
    SpiComm(){}

/*======================================================================*
    Destructor
 *======================================================================*/
    virtual ~SpiComm() = 0;

/*======================================================================*
    Read on the SpiComm
 *======================================================================*/
    virtual void ReadSpiComm
    (
        SpiSigs &sigs                   // [out] read data
    ) = 0;
    
/*======================================================================*
    Write on the SpiComm
 *======================================================================*/
    virtual void WriteSpiComm
    (
        const SpiSigs &sigs             // [in] write data
    ) = 0;
};



/*======================================================================*
    This can talk to spi devices on the
    rf motherboard, cal boards, and user dut boards.
 *======================================================================*/
class RFAPI_LINKSPEC SpiCommClient : public SpiComm
{

public:

/*======================================================================*
    Constructor
 *======================================================================*/
    SpiCommClient
    (
        RFMeasurementHost* pHost,       // [in] host to talk through
        CSUInt32 whichBoard,
        CSUInt32 channel
    );

/*======================================================================*
    Destructor
 *======================================================================*/
    virtual ~SpiCommClient();

/*======================================================================*
    Read on the SpiComm
 *======================================================================*/
    virtual void ReadSpiComm
    (   
        SpiSigs &sigs                   // [out] read data
    );

/*======================================================================*
    Write on the SpiComm
 *======================================================================*/
    virtual void WriteSpiComm
    (
        const SpiSigs &sigs             // [in] write data
    );

private:

    RFMeasurementHost*  m_pHost;
    CSUInt32            m_whichBoard;
    CSUInt32            m_channel;
};



/*======================================================================*
  ======================================================================
    APPS         ENGINEERS PLEASE USE THIS FOR EEPROMS ON YOUR DUT BOARDS
    APPLICATIONS ENGINEERS PLEASE USE THIS FOR EEPROMS ON YOUR DUT BOARDS
    APPS         ENGINEERS PLEASE USE THIS FOR EEPROMS ON YOUR DUT BOARDS
    APPLICATIONS ENGINEERS PLEASE USE THIS FOR EEPROMS ON YOUR DUT BOARDS

    Use this to connect to an SPI device on a user DUT board using
    dut trigger 2 as the serial clock and dut data 0..3 for the
    dataToDut, dataFromDut, chipEnablen, and writeProtectn.
    PB11_E2  to chipSelectn   pin on eeprom
    PB11_E3  to writeProtectn pin on eeprom (or just tie low via 10k resistor)
    PB11_E4  to SI            pin on eeprom
    PB11_E5  to writeProtectn pin on eeprom via 1k resistor (this is a readback of pin)
    PB11_E6  to SO            pin on eeprom
    PB11_F17 to sClk          pin on eeprom
  ======================================================================
 *======================================================================*/
class RFAPI_LINKSPEC SpiCommDutBoardClient : public SpiCommClient
{

public:

/*======================================================================*
    Constructor
 *======================================================================*/
    SpiCommDutBoardClient
    (
        RFMeasurementHost* pHost        // [in] host to talk through
    );

/*======================================================================*
    Read from the SpiComm
 *======================================================================*/
    virtual void ReadSpiComm
    (
        SpiSigs &sigs                   // [out] read data
    );

/*======================================================================*
    Write to the SpiComm
 *======================================================================*/
    virtual void WriteSpiComm
    (
        const SpiSigs &sigs             // [in] write data
    );
};

#endif   // ifndef SPI_COMM_H

