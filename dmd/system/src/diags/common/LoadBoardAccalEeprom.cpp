/*******************************************************************************
 *
 * Module:  LoadBoardAccalEeprom.cpp
 *
 * Author:  Copyright 2008, LTX-Credence
 *          Jim Atkinson (?) -- original work
 *          Mark Dahl, Nov 2008, added slot path delay delta support
 *
 * Purpose: This module contains the implemetation code of a class providing
 *          load board ID prom access for Diamond cal & diag programs.
 *
 * Notes:   Originally copied from src/diags/dpin96/accal_eeprom.cpp this code
 *          was apparently duplicated here for use by cal & diag tasks.  The
 *          eeprom file structure was defined in both places, a really bad idea.
 *          accal_eeprom was re-writen to use this class so now there is a
 *          single body of code for loadboard ID prom write & read access.
 *
 *          It's ridiculously complex given the simple functions provided.
 *          It should have been as simple as just writing or reading the class
 *          data structure to the ID prom.  Instead, small pieces of data
 *          (part number, cal date, etc.) have individual write / read methods.
 *          This might have made sense if performance were an issue but this
 *          data is only written by accal_eeprom and in human terms the full
 *          structure can be written in the blink of an eye. Reads are much
 *          faster than writes.  The new slot path delay data access methods
 *          are implemented as a simple transfer of bytes between the eeprom
 *          and the ID prom data structure.  I considered making all eeprom
 *          access work this way but the byte ordering in the original code
 *          is reversed from how multibyte values are organized in the data
 *          structure.  Maintaining backward compatibiltiy with previous SW
 *          releases is required.  It would have been too big a mess to
 *          justify the change so the kludgy existing code remains.
 *
 *                                                       Mark Dahl, Nov 2008
 *
 ******************************************************************************/

#include <iostream>
#include <sstream>
#include <iomanip>
#include <string>
#include <unistd.h>
#include "UtilImpl.h"

#define __FROM_LOAD_BOARD_ACCAL_EEPROM__

#include "LoadBoardAccalEeprom.h"
#include "PhxUtils.h"

//------------------------------------------------------------------------------
//
using namespace std;
using namespace CSC::Services::Dibu;
using namespace LTXC;
using LTXC::Cosmos::MicroSecDelay;

//------------------------------------------------------------------------------
//
LoadBoardAccalEeprom::LoadBoardAccalEeprom ( )
    : m_DIBUCardImp ( 0 )
{
    if (PhxUtils::isPhoenixSystem()) // KRB SPR 133928
        return;

    try {
      int slot(-1);
      CSCTHConfigMap::SlotConfigTable const &slotConfigMaps(CSCTHConfigMap::getInstance()->getConfigTable());
      for (CSCTHConfigMap::SlotConfigTable::const_iterator itr(slotConfigMaps.begin()), iEnd(slotConfigMaps.end()); itr != iEnd && slot < 0; ++itr) {
        if (csc::keInstrumentType_DIBU == itr->second.get_m_instrumentType())
          slot = itr->first; // found first dibu
      }
      if (slot < 0) return;

      Core::InstrumentInfo const *instInfo(CSCMessageDriverInterface::getInstance()->getInstInfoObj(slot));
        if (instInfo) m_DIBUCardImp = new DIBUCardImp(instInfo, slot, "");
    } catch ( ... ) {
    }
}

//------------------------------------------------------------------------------
//
LoadBoardAccalEeprom::~LoadBoardAccalEeprom ( )
{
    if (m_DIBUCardImp) // KRB SPR 133928 in a Phoenix system the contstructor left it NULL
        i2cOff();
    delete m_DIBUCardImp;
    m_DIBUCardImp = 0;
}


//------------------------------------------------------------------------------
//
void LoadBoardAccalEeprom::readPnSn(int page, LdbdEeprom &ldbd_eeprom)
{
    csc::UINT32 data;
    string date_str;

    i2cOn(); // turn on the I2C IDPROM power
    i2cEnable(); //enable the I2C core
    i2cDevSelWr(page * BytesPerPage); //load data reg w/ dev sel & wr cmd

    //load data reg w/ start address
    load_DIBU_Eeprom(CmdWrite, page*16, CmdStopBusy);

    i2cDevSelRd(); // load data reg w/ dev sel & rd cmd

    // read pn adr 0x0, 0x1, 0x2, 0x3
    unload_DIBU_Eeprom(CmdReadAck,data,CmdStopBusy);
    ldbd_eeprom.partNumber = data;
    unload_DIBU_Eeprom(CmdReadAck,data,CmdStopBusy);
    ldbd_eeprom.partNumber = ldbd_eeprom.partNumber | (data << 8);
    unload_DIBU_Eeprom(CmdReadAck,data,CmdStopBusy);
    ldbd_eeprom.partNumber = ldbd_eeprom.partNumber | (data << 16);
    unload_DIBU_Eeprom(CmdReadAck,data,CmdStopBusy);
    ldbd_eeprom.partNumber = ldbd_eeprom.partNumber | (data << 24);

    // read brd Rev adr 0x4, 0x5,
    unload_DIBU_Eeprom(CmdReadAck,data,CmdStopBusy);
    ldbd_eeprom.brdRev = data;
    unload_DIBU_Eeprom(CmdReadAck,data,CmdStopBusy);
    ldbd_eeprom.brdRev = ldbd_eeprom.brdRev | (data << 8);

    // read pn adr 0x6, 0x7, 0x8, 0x9
    unload_DIBU_Eeprom(CmdReadAck,data,CmdStopBusy);
    ldbd_eeprom.serialNumber = data;
    unload_DIBU_Eeprom(CmdReadAck,data,CmdStopBusy);
    ldbd_eeprom.serialNumber = ldbd_eeprom.serialNumber | (data << 8);
    unload_DIBU_Eeprom(CmdReadAck,data,CmdStopBusy);
    ldbd_eeprom.serialNumber = ldbd_eeprom.serialNumber | (data << 16);
    unload_DIBU_Eeprom(CmdReadAck,data,CmdStopBusy);
    ldbd_eeprom.serialNumber = ldbd_eeprom.serialNumber | (data << 24);

    //  empty bytes for future expansion
    unload_DIBU_Eeprom(CmdReadAck,data,CmdStopBusy);//adr 0xa
    unload_DIBU_Eeprom(CmdReadAck,data,CmdStopBusy);//adr 0xb
    unload_DIBU_Eeprom(CmdReadAck,data,CmdStopBusy);//adr 0xc
    unload_DIBU_Eeprom(CmdReadAck,data,CmdStopBusy);//adr 0xd
    unload_DIBU_Eeprom(CmdReadAck,data,CmdStopBusy);//adr 0xe
    unload_DIBU_Eeprom(CmdReadNack,data,CmdLastStopBusy);//adr 0xf no Ack
    // stop
    write_cmd(PromCmdAddr,CmdWrite|CmdStop,CmdRdStopBusy);
}

//------------------------------------------------------------------------------
//
void LoadBoardAccalEeprom::readRevDate(int page, LdbdEeprom &ldbd_eeprom)
{
    csc::UINT32 data;
    csc::UINT32 fdate;
    string date_str;

    i2cOn(); // turn on the I2C IDPROM power
    i2cEnable(); //enable the I2C core
    i2cDevSelWr(page * BytesPerPage); //load data reg w/ dev sel & wr cmd

    //load data reg w/ start address
    load_DIBU_Eeprom(CmdWrite, page*16, CmdStopBusy);

    i2cDevSelRd(); // load data reg w/ dev sel & rd cmd

    // read rev adr 0x0, 0x1
    unload_DIBU_Eeprom(CmdReadAck,data,CmdStopBusy);
    ldbd_eeprom.revision = data;
    unload_DIBU_Eeprom(CmdReadAck,data,CmdStopBusy);
    ldbd_eeprom.revision = ldbd_eeprom.revision | (data << 8);
    // 10 empty words for future expansion
    unload_DIBU_Eeprom(CmdReadAck,data,CmdStopBusy);//adr 0x2
    unload_DIBU_Eeprom(CmdReadAck,data,CmdStopBusy);//adr 0x3
    unload_DIBU_Eeprom(CmdReadAck,data,CmdStopBusy);//adr 0x4
    unload_DIBU_Eeprom(CmdReadAck,data,CmdStopBusy);//adr 0x5
    unload_DIBU_Eeprom(CmdReadAck,data,CmdStopBusy);//adr 0x6
    unload_DIBU_Eeprom(CmdReadAck,data,CmdStopBusy);//adr 0x7
    unload_DIBU_Eeprom(CmdReadAck,data,CmdStopBusy);//adr 0x8
    unload_DIBU_Eeprom(CmdReadAck,data,CmdStopBusy);//adr 0x9
    unload_DIBU_Eeprom(CmdReadAck,data,CmdStopBusy);//adr 0xa
    unload_DIBU_Eeprom(CmdReadAck,data,CmdStopBusy);//adr 0xb

    // read date
    unload_DIBU_Eeprom(CmdReadAck,data,CmdStopBusy);
    fdate = data;
    unload_DIBU_Eeprom(CmdReadAck,data,CmdStopBusy);
    fdate = fdate | (data << 8);
    unload_DIBU_Eeprom(CmdReadAck,data,CmdStopBusy);
    fdate = fdate | (data << 16);
    unload_DIBU_Eeprom(CmdReadNack,data,CmdLastStopBusy);  //no Ack
    fdate = fdate | (data << 24);
    // stop
    write_cmd(PromCmdAddr,CmdWrite|CmdStop,CmdRdStopBusy);

    ldbd_eeprom.calDate = fdate;
}

// read per slot data i.e pw targets or slot cal targets
void LoadBoardAccalEeprom::readSlotData(DataType type, int startPage, LdbdEeprom &ldbd_eeprom)
{
    int i;
    csc::UINT32 data;
    csc::UINT32 byte;

    csc::UINT32 *p_target;

    if (type == PwTargets)
        p_target = ldbd_eeprom.pulseCal_target;
    else // (type == SlotTargets)
        p_target = ldbd_eeprom.slotCal_target;

    i2cOn(); // turn on the I2C IDPROM power
    i2cEnable(); //enable the I2C core
    i2cDevSelWr(startPage * BytesPerPage); //load data reg w/ dev sel & wr cmd

    //load data reg w/ start address
    load_DIBU_Eeprom(CmdWrite, startPage*16, CmdStopBusy);

    i2cDevSelRd(); // load data reg w/ dev sel & rd cmd

    // 10 slots is 2 1/2 pages
    for (i = 0; i <= MaxSlots-1; i++){ // 4 long words/page
        // read 4 bytes
        unload_DIBU_Eeprom(CmdReadAck,byte,CmdStopBusy);
        data = byte;
        unload_DIBU_Eeprom(CmdReadAck,byte,CmdStopBusy);
        data = data | (byte << 8);
        unload_DIBU_Eeprom(CmdReadAck,byte,CmdStopBusy);
        data = data | (byte << 16);
        if (i != MaxSlots-1){ // not last slot
            unload_DIBU_Eeprom(CmdReadAck,byte,CmdStopBusy);
        }else{ // last word gets a no Ack
            unload_DIBU_Eeprom(CmdReadNack,byte,CmdLastStopBusy);  //no Ack
        }
        data = data | (byte << 24);
//cout << "data[" << i << "]= " << data << endl;
        p_target[i] = data; // store data in slot array
    }
        // stop
    write_cmd(PromCmdAddr,CmdWrite|CmdStop,CmdRdStopBusy);

}


// read per slot path delay delta values
void LoadBoardAccalEeprom::readPathDeltaData(int startPage, LdbdEeprom &ldbd_eeprom)
{
    csc::UINT32 data;
    unsigned int  byteCount = 0;
    unsigned char *byte;
    unsigned      bytesToRead = 0;
    int           startAddress = 0;
    csc::UINT32 crc = 0;

    i2cOn();       // turn on the I2C IDPROM power
    i2cEnable();   // enable the I2C core

    // load data reg with start address
    startAddress = (startPage * BytesPerPage);
    i2cDevSelWr(startAddress);
    load_DIBU_Eeprom(CmdWrite, startAddress, CmdStopBusy);

    i2cDevSelRd(); // load data reg with dev sel & rd cmd

    byte = (unsigned char*)ldbd_eeprom.pathDelayDelta;
    bytesToRead = sizeof(ldbd_eeprom.pathDelayDelta) + sizeof(ldbd_eeprom.crc);

    for(byteCount = 0; byteCount < bytesToRead; byteCount++) {

        // final byte must be read with no Ack
        if (byteCount == (bytesToRead - 1)) {
            unload_DIBU_Eeprom(CmdReadNack, data, CmdLastStopBusy);
        }
        else {
            unload_DIBU_Eeprom(CmdReadAck, data, CmdStopBusy);
        }
        *byte++ = data;

        // don't include crc value in calculation
        if(byteCount < sizeof(ldbd_eeprom.pathDelayDelta)) {
           crc += data;
        }
    }

    write_cmd(PromCmdAddr, CmdWrite|CmdStop, CmdRdStopBusy); // stop

    // if crc indicates data is faulty default all values to 0
    if(ldbd_eeprom.crc != crc) {
        cerr << endl << "ERROR:  bad CRC when reading path delta data from loadboard ID prom" << endl << endl;
        for(int module = 0; module < MaxModules; module++) {
            for(int slot = 0; slot < MaxSlots; slot++) {
                ldbd_eeprom.pathDelayDelta[module][slot] = 0.0;
            }
        }
    }
}


//------------------------------------------------------------------------------
//
void LoadBoardAccalEeprom::read_Accal_Eeprom(DataType type, LdbdEeprom &ldbd_eeprom)
{
    int startPage;

    switch (type) {

        case PnSn:
            startPage = PnSnPage;
            LoadBoardAccalEeprom::readPnSn(startPage, ldbd_eeprom);
        break;

        case RevDate:
            startPage = RevDatePage;
            LoadBoardAccalEeprom::readRevDate(startPage, ldbd_eeprom);
        break;

        case PwTargets:
            startPage = PwPage;
            LoadBoardAccalEeprom::readSlotData(type, startPage, ldbd_eeprom);
        break;

        case SlotTargets:
            startPage = SlotPage;
            LoadBoardAccalEeprom::readSlotData(type, startPage, ldbd_eeprom);
        break;

        case PathDeltas:
            startPage = PathDeltaPage;
            LoadBoardAccalEeprom::readPathDeltaData(startPage, ldbd_eeprom);
        break;

        default:
            cout << "LoadBoardAccalEeprom::read_Accal_Eeprom() error" << endl;
        break;
    }
    MicroSecDelay::wait(1); //read time probably dont need this??
}

//------------------------------------------------------------------------------
//
void LoadBoardAccalEeprom::load_DIBU_Eeprom(csc::UINT32 cmd,
                                            csc::UINT32 data,
                                            csc::UINT32 p_status)
{
    int i = 0;
    csc::UINT32 status;

    write_DIBU(PromLoadAddr,data); // load
    write_DIBU(PromCmdAddr, cmd);
    do {
        read_DIBU(PromCmdAddr,status); //STATUS: IF bit 2 =1 still xfer; = 0 xfer complete
        if((i++) > 10) {
            cout << "write DIBU: write eeprom timeout!" << endl;
            break;
        }
    } while (status != p_status);
}

//------------------------------------------------------------------------------
//
void LoadBoardAccalEeprom::unload_DIBU_Eeprom(csc::UINT32 cmd,
                                              csc::UINT32 &data,
                                              csc::UINT32 p_status)
{
    int i = 0;
    csc::UINT32 status;

    write_DIBU(PromCmdAddr, cmd);
    do {
        read_DIBU(PromCmdAddr,status); //STATUS: IF bit 2 =1 still xfer; = 0 xfer complete
        if((i++) > 10) {
            cout << "read DIBU: write cmd timeout!" << endl;
            break;
        }
    } while (status != p_status);
    read_DIBU(PromLoadAddr, data);
}

//------------------------------------------------------------------------------
//
void LoadBoardAccalEeprom::write_cmd(csc::UINT32 cmd,
                                     csc::UINT32 data,
                                     csc::UINT32 p_status)
{
    int i = 0;
    csc::UINT32 status;

    write_DIBU(PromCmdAddr, data);
    do {
        read_DIBU(PromCmdAddr,status); //STATUS: IF bit 2 =1 still xfer; = 0 xfer complete
        if((i++) > 10) {
            cout << "write DIBU: write cmd timeout!" << endl;
            break;
        }
    } while (status != p_status);
}

//------------------------------------------------------------------------------
//
void LoadBoardAccalEeprom::i2cOn()
{
    csc::UINT32 status;

    write_DIBU(I2cPwrAddr,I2cPwrOn); //turn on the I2C IDPROM power
    read_DIBU(I2cPwrAddr,status); //STATUS: IF bit 2 =1 still xfer; =0 xfer complete
    if (status == 0x3) cout << "ACCALDIB2 IDPROM POWER FAULT" << endl;
}

//------------------------------------------------------------------------------
//
void LoadBoardAccalEeprom::i2cOff()
{
    csc::UINT32 status;

    write_DIBU(I2cPwrAddr,I2cPwrOff); //turn on the I2C IDPROM power
    read_DIBU(I2cPwrAddr,status); //STATUS: IF bit 2 =1 still xfer; =0 xfer complete
    if (status == 0x3) cout << "ACCALDIB2 IDPROM POWER FAULT" << endl;
}

//------------------------------------------------------------------------------
//
void LoadBoardAccalEeprom::i2cEnable()
{
    write_DIBU(I2cEnblAddr,I2cEnblOn); //enable the I2C core
}

//------------------------------------------------------------------------------
//
void LoadBoardAccalEeprom::i2cDevSelWr(unsigned int byteAddress)
{
    int i = 0;
    unsigned int extendedAddress;
    csc::UINT32 status;

    extendedAddress = (byteAddress & 0x700) >> 7;
    write_DIBU(PromLoadAddr, LoadSelWr | extendedAddress); //load data reg w/ dev sel & wr cmd
    write_DIBU(PromCmdAddr, CmdStart); //issue a start & write data reg contents to slave device
    do {
        read_DIBU(PromCmdAddr,status); //STATUS: IF bit 2 =1 still xfer; =0 xfer complete
        if((i++) > 10){
            cout << "write DIBU: write device select eeprom timeout!" << endl;
            break;
        }
    } while (status != CmdStopBusy);
}

//------------------------------------------------------------------------------
//
void LoadBoardAccalEeprom::i2cDevSelRd()
{
    int i = 0;
    csc::UINT32 status;

    write_DIBU(PromLoadAddr,LoadSelRd); //load data reg w/ dev sel & wr cmd
    write_DIBU(PromCmdAddr, CmdStart); //issue a start & write data reg contents to slave device

    do {
        read_DIBU(PromCmdAddr,status); //STATUS: IF bit 2 =1 still xfer; =0 xfer complete
        if((i++) > 10){
            cout << "write DIBU: write device select eeprom timeout!" << endl;
            break;
        }
    } while (status != CmdStopBusy);

}

//------------------------------------------------------------------------------
//
void LoadBoardAccalEeprom::read_DIBU(csc::UINT32 address, csc::UINT32 &data)
{
    if (! m_DIBUCardImp) // KRB SPR 133928
        return;
    m_DIBUCardImp->readReg (address, data);

    CSCUtilImpl::DMD_wait(1.0e-3);    // 1ms
}

//------------------------------------------------------------------------------
//
void LoadBoardAccalEeprom::write_DIBU(csc::UINT32 address, csc::UINT32 data)
{
    if (! m_DIBUCardImp) // KRB SPR 133928
        return;
    m_DIBUCardImp->writeReg (address, data);

    CSCUtilImpl::DMD_wait(1.0e-3);    // 1ms
}

