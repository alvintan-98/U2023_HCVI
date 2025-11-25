
#ifndef EEPROM_AT25P1024_H
#define EEPROM_AT25P1024_H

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

/*======================================================================*
 |
 | Purpose:
 |     This class supports the ATMEL AT25P1024 SPI Serial
 |     Memory, located on a variety of boards including
 |     user DUT boards, cal boards, rf motherboard.
 |
 *======================================================================*/

#include "RFAPILibrary.h"     // Place before all other Credence header files!
#include "RFTools/CSTypes.h"
#include "SpiComm.h"

INTERNAL_USE_FILE

static const CSFloat64 WRITE_TIMEOUT_SEC = 10;

class RFAPI_LINKSPEC EepromAt25p1024StatusReg
{
public:
    EepromAt25p1024StatusReg()
    {
        m_rdyN = 0;         // 0 when ready
        m_writeEnabled = 0; // 1 when write enabled
        m_bp0 = 0; // ls bit   00 => no protection, 01 => 0x18000..0x01ffff protected
        m_bp1 = 0; // ms bit   10 => 0x10000..0x1ffff protected, 11 => all protected
        m_unused = 0;
        m_wpPinEnabled = 0; // 1 to enable use of wp pin
    }
    int operator == (const EepromAt25p1024StatusReg& rhs) const
    {
        if
        (
            (rhs.m_rdyN == m_rdyN) &&
            (rhs.m_writeEnabled == m_writeEnabled) &&
            (rhs.m_bp0 == m_bp0) &&
            (rhs.m_bp1 == m_bp1) &&
            (rhs.m_wpPinEnabled == m_wpPinEnabled)
        )
        {
            return 1;
        }
        return 0;
    }
    CSUInt32 m_rdyN         : 1;
    CSUInt32 m_writeEnabled : 1;
    CSUInt32 m_bp0          : 1;
    CSUInt32 m_bp1          : 1;
    CSUInt32 m_unused       : 3;
    CSUInt32 m_wpPinEnabled : 1;
};



typedef enum protectionEnum
{
    none, quarter, half, all
};



class RFAPI_LINKSPEC EepromAt25p1024
{

public:

/*============================================================*
    Default Constructor
 *============================================================*/
    EepromAt25p1024(SpiComm* pComm);


/*============================================================*
    Destructor
 *============================================================*/
   ~EepromAt25p1024();



/*============================================================*
    drive the write protect pin
 *============================================================*/
void DriveWriteProtectPin(CSBoolean enableWriting);



/*============================================================*
    check the write protect pin
 *============================================================*/
CSBoolean WriteProtectPinProtecting();



/*============================================================*
    enable the write protect pin
 *============================================================*/
void EnableTheWriteProtectPin();



/*============================================================*
    disable the write protect pin
 *============================================================*/
void DisableTheWriteProtectPin();



/*============================================================*
    write enable command
 *============================================================*/
void EnableWrites();



/*============================================================*
    write disable command
 *============================================================*/
void DisableWrites();



/*============================================================*
    are writes enabled?
 *============================================================*/
CSBoolean WritesAreEnabled();



/*============================================================*
    protect a chunk of eeprom
 *============================================================*/
void ProtectBlock(protectionEnum howMuch);



/*============================================================*
    is the eeprom ready for action?
 *============================================================*/
CSBoolean Ready();

/*============================================================*
    ReadStatusRegister
    Returns the contents of the status register in the lowest
    byte of the return value.
 *============================================================*/
    void ReadStatusRegister(EepromAt25p1024StatusReg& reg);


/*============================================================*
    WriteStatusRegister
 *============================================================*/
    void WriteStatusRegister(const EepromAt25p1024StatusReg& reg);


/*============================================================*
    read command
 *============================================================*/
    void Read
    (
        CSUInt32 startByteAddress,  // [Input]
        CSUInt32 length,            // [Input] in bytes
        CSUInt8* data               // [Output] one byte per array entry
    );


/*============================================================*
    write command
 *============================================================*/
    void Write
    (
        CSUInt32 startByteAddress,  // [Input]
        CSUInt32 length,            // [Input] in bytes
        CSUInt8* data               // [Input]
    );


/*============================================================*
    compares the contents of the eeprom, starting at address,
    with the desired contents in expected[]
 *============================================================*/
    CSBoolean Compare128
    (
        CSUInt32 address,
        CSUInt8 *expected
    );


/*============================================================*
    Spins for 10 seconds or until the eeprom is ready,
    whichever comes first
 *============================================================*/
    void SpinUntilReady();


/*============================================================*
    Enable writes, using the write enable instruction.
    Then reads the status register to ensure writes are enabled.
 *============================================================*/
    void EnableWritesAndCheck();







private: // -------------------------------------------------------------------


void EnableTheWriteProtectPin(CSBoolean enable);
void ThrowIfReadyTimesOut();
void WriteBlock
(
    CSUInt32 startByteAddress,  // [Input]
    CSUInt8* data               // [Input] 128 bytes of data
);
void WriteBits
(
    CSUInt32 data,
    CSUInt32 numberOfBits
);
void ReadBits
(
    CSUInt32& data, // user should zero this
    CSUInt32 numberOfBits
);
void SelectChip(CSBoolean yesSelect);







// -------------------------------------------------------------------
// -------------------------------------------------------------------
// -------------------------------------------------------------------
// ---------- private vars -------------------------------------------
// -------------------------------------------------------------------
// -------------------------------------------------------------------
// -------------------------------------------------------------------

    SpiComm*  m_pComm;
    CSUInt32  m_dataVal;
    SpiSigs   m_sigs;

};



#endif   // ifndef EEPROM_AT25P1024_H

