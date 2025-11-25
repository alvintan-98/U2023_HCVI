//
//------------------------------------------------------------------------------
//
//
//
//
//------------------------------------------------------------------------------
//

#if !defined ( __LOAD_BOARD_ACCAL_EEPROM_H__ )
#define __LOAD_BOARD_ACCAL_EEPROM_H__

#if defined ( __FROM_LOAD_BOARD_ACCAL_EEPROM__ )
#include "DIBUCardImp.h"
#include "core/testerbus/instrument/InstrumentInfo.h"
#include "system/include/common/CSCBasicTypes.h"
#include "CardImpBase.h"
#include "BPMInterface.h"
#include <vector>
#include "BPMI2cInterfaceImp.h"
#include "testerbus/instrument/InstrumentInfo.h"
#include "CSCBasicTypes.h"
#include "DIBURegDef.h"
#include <map>
#endif

#include "AcCalLBTypes.h"

// EEPROM PAGE map
const int PnSnPage      = 0;
const int RevDatePage   = 1;
const int PwPage        = 2;
const int SlotPage      = 5;  // MWD, 11/19/2008 -- was 3 which was incorrect
const int PathDeltaPage = 8;

const int MaxModules   =  4; // MWD, 11/19/2008 -- these should come from the "offical" value
const int MaxSlots     = 10;
const int BytesPerPage = 16;

// ******************
//    LDBD EEPROM
// ******************
const csc::UINT32 I2cPwrAddr =     0x1c0260;
const csc::UINT32 I2cEnblAddr =    0x1c0248;
const csc::UINT32 PromLoadAddr =   0x1c024c;
const csc::UINT32 PromCmdAddr =    0x1c0250;

const csc::UINT32 I2cPwrFlt =         0x3;
const csc::UINT32 I2cPwrOn =          0x1;
const csc::UINT32 I2cPwrOff =         0x0;
const csc::UINT32 I2cEnblOn =         0x80;
const csc::UINT32 LoadSelWr =         0xa0;
const csc::UINT32 LoadSelRd =         0xa1;
const csc::UINT32 CmdStart =          0x90;
const csc::UINT32 CmdWrite =          0x10;
const csc::UINT32 CmdReadAck =        0x20;
const csc::UINT32 CmdReadNack=        0x28;
const csc::UINT32 CmdStop =           0x40;
const csc::UINT32 CmdBusy  =          0x2;
const csc::UINT32 CmdDone  =          0x0;
const csc::UINT32 CmdStopDone  =      0x1;
const csc::UINT32 CmdStopBusy  =      0x41;
const csc::UINT32 CmdLastStopBusy =   0xC1;
const csc::UINT32 CmdRdStopBusy =     0x81;
const csc::UINT32 CmdStopNotDone =    0x3;

const unsigned int AcCal3Rev = 1;
const unsigned int AcCal4Rev = 2;

//------------------------------------------------------------------------------
//

// 128 pages, 16 bytes per page = 2k bytes
// accal ldbd info stored in EEprom
class LdbdEeprom{
public:
    csc::UINT32 partNumber;  // page 0; addr 0,1,2,3 xxx-xxxx-xx
    csc::UINT32 brdRev;  // page 0; addr 4,5, xxxx
    csc::UINT32 serialNumber;  // page 0; addr 6,7,8,9 xxxxxx
    csc::UINT32 revision; // page 1; addr 0,1
    signed int          calDate;   // cal date addr 12,13,14,15
    csc::UINT32 pulseCal_target[MaxSlots]; // page 2,3,4; 4 bytes X 10 = 40Bytes/48B - units is mV
    csc::UINT32 slotCal_target[MaxSlots];  // page 5,6,7; 2 1/2 pages - units is mV
    float         pathDelayDelta[MaxModules][MaxSlots]; // pages 8-17, 4 bytes * 4 modules * 10 slots
    csc::UINT32 crc;
};

// need to add i2c disable
// support functions to write data to accal eeprom
class LoadBoardAccalEeprom {
 public:
    LoadBoardAccalEeprom ( );
    ~LoadBoardAccalEeprom ( );

private:
   void i2cOn();
   void i2cOff();
   void i2cEnable();//enable the I2C core
   void i2cDevSelWr(unsigned int byteAddress);//load data reg w/ dev sel & wr cmd
   void i2cDevSelRd();//load data reg w/ dev sel & wr cmd

public:
   enum DataType{PnSn, RevDate, PwTargets, SlotTargets, PathDeltas, All};
   void readPnSn(int page, LdbdEeprom &);
   void readRevDate(int page, LdbdEeprom &);
   void readSlotData(DataType,int page, LdbdEeprom &);
   void readPathDeltaData(int page, LdbdEeprom &);
   void load_DIBU_Eeprom( csc::UINT32, //cmd
                          csc::UINT32, // data
                          csc::UINT32);// status

   void unload_DIBU_Eeprom( csc::UINT32,   // cmd
                            csc::UINT32&,   // data
                            csc::UINT32); // status

   void read_Accal_Eeprom(DataType, LdbdEeprom &ldbd_eeprom);

   void write_cmd(csc::UINT32, //addr
                  csc::UINT32, // data
                  csc::UINT32);// status

 private:
   void read_DIBU(csc::UINT32 address, csc::UINT32 &data);

   void write_DIBU(csc::UINT32 address, csc::UINT32 data);

 private:

#if defined ( __FROM_LOAD_BOARD_ACCAL_EEPROM__ )
   CSC::Services::Dibu::DIBUCardImp*    m_DIBUCardImp;
#else
   void*                                m_DIBUCardImp;
#endif
};

#endif //  __LOAD_BOARD_ACCAL_EEPROM_H__
