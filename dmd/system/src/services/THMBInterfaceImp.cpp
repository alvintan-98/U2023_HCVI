//
//*******************************************************************
//
//	$Workfile: THMBInterfaceImp.cpp $
//
//-------------------------------------------------------------------
//
// Copyright (C) 2006 Credence Systems Corporation
//
// Version: 1.0.33
//
// Date: 02.08.2007
//
// Author: Schröder Stefan
//
//-------------------------------------------------------------------
//

#include "THMBInterfaceImp.h"
#include <map>
#include <math.h>
#include <sstream>
#include <vector>
#include <string>
#include <iostream>
#include <algorithm>
//#include "OutputImpl.h"
#include "DIBURegDef.h"
#include "UtilImpl.h"

#include "instrument_generic/generic/Instrument.h"       // LTXC::Core::Resource::Instrument
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"       // for Core::ThreadInfo

using namespace csc;
using namespace std;
using namespace CSC::Services::Dibu;
using namespace CSC::Services::THMB;
using namespace LTXC;

// constant Byte read/write delay
const double EEPROM_Delay = 4000.0e-6;

const THMBEvent_t THMBInterfaceImp::m_event[] =
{ //               THMB address                           Mask  #1     #2     #3     #4     #5     #6     #7     #8     size in blocks
  // +---------------------------------------------------+------------------------------------------------------------+---------------
    //          Event logic and start address
    { CSC::Services::THMB::THMBEventLogic_And_En0_Adrs,      {0xFFFF,0xFFFF,0xFFFF,0xFFF3,0x0000,0x0000,0x0000,0x00C0}, 8 }, //  0 -
    { CSC::Services::THMB::THMBEventLogic_And_En1_Adrs,      {0xFFFF,0xFFFF,0xFFFF,0xFFF3,0x0000,0x0000,0x0000,0x00C0}, 8 }, //  1
    { CSC::Services::THMB::THMBEventLogic_And_En2_Adrs,      {0xFFFF,0xFFFF,0xFFFF,0xFFF3,0x0000,0x0000,0x0000,0x00C0}, 8 }, //  2
    { CSC::Services::THMB::THMBEventLogic_And_En3_Adrs,      {0xFFFF,0xFFFF,0xFFFF,0xFFF3,0x0000,0x0000,0x0000,0x00C0}, 8 }, //  3
    { CSC::Services::THMB::THMBEventLogic_And_En4_Adrs,      {0xFFFF,0xFFFF,0xFFFF,0xFFF3,0x0000,0x0000,0x0000,0x00C0}, 8 }, //  4
    { CSC::Services::THMB::THMBEventLogic_And_En5_Adrs,      {0xFFFF,0xFFFF,0xFFFF,0xFFF3,0x0000,0x0000,0x0000,0x00C0}, 8 }, //  5
    { CSC::Services::THMB::THMBEventLogic_And_En6_Adrs,      {0xFFFF,0xFFFF,0xFFFF,0xFFF3,0x0000,0x0000,0x0000,0x00C0}, 8 }, //  6
    { CSC::Services::THMB::THMBEventLogic_And_En7_Adrs,      {0xFFFF,0xFFFF,0xFFFF,0xFFF3,0x0000,0x0000,0x0000,0x00C0}, 8 }, //  7
    { CSC::Services::THMB::THMBEventLogic_And_En8_Adrs,      {0xFFFF,0xFFFF,0xFFFF,0xFFF3,0x0000,0x0000,0x0000,0x00C0}, 8 }, //  8
    { CSC::Services::THMB::THMBEventLogic_And_En9_Adrs,      {0xFFFF,0xFFFF,0xFFFF,0xFFF3,0x0000,0x0000,0x0000,0x00C0}, 8 }, //  9
    { CSC::Services::THMB::THMBEventLogic_And_En10_Adrs,     {0xFFFF,0xFFFF,0xFFFF,0xFFF3,0x0000,0x0000,0x0000,0x00C0}, 8 }, // 10 -
    { CSC::Services::THMB::THMBEventLogic_And_En11_Adrs,     {0xFFFF,0xFFFF,0xFFFF,0xFFF3,0x0000,0x0000,0x0000,0x00C0}, 8 }, // 11
    { CSC::Services::THMB::THMBEventLogic_And_En12_Adrs,     {0xFFFF,0xFFFF,0xFFFF,0xFFF3,0x0000,0x0000,0x0000,0x00C0}, 8 }, // 12
    { CSC::Services::THMB::THMBEventLogic_And_En13_Adrs,     {0xFFFF,0xFFFF,0xFFFF,0xFFF3,0x0000,0x0000,0x0000,0x00C0}, 8 }, // 13
    { CSC::Services::THMB::THMBEventLogic_And_En14_Adrs,     {0xFFFF,0xFFFF,0xFFFF,0xFFF3,0x0000,0x0000,0x0000,0x00C0}, 8 }, // 14
    { CSC::Services::THMB::THMBEventLogic_And_En15_Adrs,     {0xFFFF,0xFFFF,0xFFFF,0xFFF3,0x0000,0x0000,0x0000,0x00C0}, 8 }, // 15
    //          Event logic or start address
    { CSC::Services::THMB::THMBEventLogic_Or_En0_Adrs,       {0xFFFF,0xFFFF,0xFFFF,0xFFF3,0x0000,0x0000,0x0000,0x0000}, 4 }, // 16
    { CSC::Services::THMB::THMBEventLogic_Or_En1_Adrs,       {0xFFFF,0xFFFF,0xFFFF,0xFFF3,0x0000,0x0000,0x0000,0x0000}, 4 }, // 17
    { CSC::Services::THMB::THMBEventLogic_Or_En2_Adrs,       {0xFFFF,0xFFFF,0xFFFF,0xFFF3,0x0000,0x0000,0x0000,0x0000}, 4 }, // 18
    { CSC::Services::THMB::THMBEventLogic_Or_En3_Adrs,       {0xFFFF,0xFFFF,0xFFFF,0xFFF3,0x0000,0x0000,0x0000,0x0000}, 4 }, // 19
    { CSC::Services::THMB::THMBEventLogic_Or_En4_Adrs,       {0xFFFF,0xFFFF,0xFFFF,0xFFF3,0x0000,0x0000,0x0000,0x0000}, 4 }, // 20 -
    { CSC::Services::THMB::THMBEventLogic_Or_En5_Adrs,       {0xFFFF,0xFFFF,0xFFFF,0xFFF3,0x0000,0x0000,0x0000,0x0000}, 4 }, // 21
    { CSC::Services::THMB::THMBEventLogic_Or_En6_Adrs,       {0xFFFF,0xFFFF,0xFFFF,0xFFF3,0x0000,0x0000,0x0000,0x0000}, 4 }, // 22
    { CSC::Services::THMB::THMBEventLogic_Or_En7_Adrs,       {0xFFFF,0xFFFF,0xFFFF,0xFFF3,0x0000,0x0000,0x0000,0x0000}, 4 }, // 23
    { CSC::Services::THMB::THMBEventLogic_Or_En8_Adrs,       {0xFFFF,0xFFFF,0xFFFF,0xFFF3,0x0000,0x0000,0x0000,0x0000}, 4 }, // 24
    { CSC::Services::THMB::THMBEventLogic_Or_En9_Adrs,       {0xFFFF,0xFFFF,0xFFFF,0xFFF3,0x0000,0x0000,0x0000,0x0000}, 4 }, // 25
    { CSC::Services::THMB::THMBEventLogic_Or_En10_Adrs,      {0xFFFF,0xFFFF,0xFFFF,0xFFF3,0x0000,0x0000,0x0000,0x0000}, 4 }, // 26
    { CSC::Services::THMB::THMBEventLogic_Or_En11_Adrs,      {0xFFFF,0xFFFF,0xFFFF,0xFFF3,0x0000,0x0000,0x0000,0x0000}, 4 }, // 27
    { CSC::Services::THMB::THMBEventLogic_Or_En12_Adrs,      {0xFFFF,0xFFFF,0xFFFF,0xFFF3,0x0000,0x0000,0x0000,0x0000}, 4 }, // 28
    { CSC::Services::THMB::THMBEventLogic_Or_En13_Adrs,      {0xFFFF,0xFFFF,0xFFFF,0xFFF3,0x0000,0x0000,0x0000,0x0000}, 4 }, // 29
    { CSC::Services::THMB::THMBEventLogic_Or_En14_Adrs,      {0xFFFF,0xFFFF,0xFFFF,0xFFF3,0x0000,0x0000,0x0000,0x0000}, 4 }, // 30 -
    { CSC::Services::THMB::THMBEventLogic_Or_En15_Adrs,      {0xFFFF,0xFFFF,0xFFFF,0xFFF3,0x0000,0x0000,0x0000,0x0000}, 4 }, // 31

    { CSC::Services::THMB::THMB_EVENT_OUT_RB_Adrs,           {0x7FFF,0x7FFF,0x7FFF,0x7FFF,0x003F,0x0000,0x0000,0x0000}, 5 }, // 32
    { CSC::Services::THMB::THMB_EVENT_ROUTING_SEL_Adrs,      {0x1FFF,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000}, 1 }, // 33
    { CSC::Services::THMB::THMB_EVENT_SER_LOGIC_OR_EN0_Adrs, {0xFFFF,0x1FFF,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000}, 2 }, // 34
    { CSC::Services::THMB::THMB_EVENT_SER_LOGIC_OR_EN1_Adrs, {0xFFFF,0x1FFF,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000}, 2 }, // 35
    { CSC::Services::THMB::THMB_EVENT_SER_LOGIC_OR_EN2_Adrs, {0xFFFF,0x1FFF,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000}, 2 }, // 36
    { CSC::Services::THMB::THMB_EVENT_SER_LOGIC_OR_EN3_Adrs, {0xFFFF,0x1FFF,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000}, 2 }, // 37
    // System
    { CSC::Services::THMB::THMB_ADC_IF_Adrs,                 {0xFFFF,0x3800,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000}, 1 }, // 38  00aa a000 0000 0000 0000 dddd dddd dddd
    { CSC::Services::THMB::THMB_BKT_FAULTS_Adrs,             {0x01FF,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000}, 1 }, // 39
    { CSC::Services::THMB::THMB_BKT_PWR_EN_Adrs,             {0x000F,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000}, 1 }, // 40 -
    { CSC::Services::THMB::THMB_BRD_PRES_Adrs,               {0x003F,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000}, 1 }, // 41
    { CSC::Services::THMB::THMB_CAL_RLY0_Adrs,               {0xFFFF,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000}, 1 }, // 42
    { CSC::Services::THMB::THMB_CAL_RLY1_Adrs,               {0xFFFF,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000}, 1 }, // 43
    { CSC::Services::THMB::THMB_CLK_CSR_Adrs,                {0x003F,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000}, 1 }, // 44
    { CSC::Services::THMB::THMB_EEPROM_I2C_CSR_Adrs,         {0x00FF,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000}, 1 }, // 45
    { CSC::Services::THMB::THMB_EEPROM_I2C_CTRL_Adrs,        {0x00FF,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000}, 1 }, // 46
    { CSC::Services::THMB::THMB_EEPROM_I2C_PRESCALE_HI_Adrs, {0x00FF,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000}, 1 }, // 47
    { CSC::Services::THMB::THMB_EEPROM_I2C_PRESCALE_LO_Adrs, {0x00FF,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000}, 1 }, // 48
    { CSC::Services::THMB::THMB_EEPROM_I2C_TX_RX_Adrs,       {0x00FF,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000}, 1 }, // 49
    { CSC::Services::THMB::THMB_FAN_CTRL_Adrs,               {0x00FF,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000}, 1 }, // 50 -
    { CSC::Services::THMB::THMB_FAN_PWM_Adrs,                {0x07FF,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000}, 1 }, // 51
    { CSC::Services::THMB::THMB_FAN_RATE_Adrs,               {0x007F,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000}, 1 }, // 52
    { CSC::Services::THMB::THMB_JTAG_CSR_Adrs,               {0x003F,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000}, 1 }, // 53
    { CSC::Services::THMB::THMB_RST_Adrs,                    {0x0001,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000}, 1 }, // 54
    { CSC::Services::THMB::THMB_STAT_BRD_CSR_Adrs,           {0x01FF,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000}, 1 }, // 55
    { CSC::Services::THMB::THMB_SYS_CSR_Adrs,                {0x001F,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000}, 1 }, // 56
    { CSC::Services::THMB::THMB_UTIL_PWR_EN_Adrs,            {0x000F,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000}, 1 }, // 57
    { CSC::Services::THMB::THMB_VERSION_Adrs,                {0xFFFF,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000}, 1 }, // 58
    { CSC::Services::THMB::THMB_EVENT_IN_RB_Adrs,            {0x7FFF,0x7FFF,0x7FFF,0x7FFF,0x003F,0x0000,0x0000,0x0000}, 5 }  // 59
};


/**------------------------------------------------------------------------------
\brief Constructor
//------------------------------------------------------------------------------*/
THMBInterfaceImp::THMBInterfaceImp ( Core::InstrumentInfo const * instInfo,
                                     csc::UINT32       module,
				     bool resetThmb) :
   m_dmdBus(instInfo->getInstr().getBus().getRegisterBus("DmdBus"))
{
   m_module     = module;
   // init member variables for setInOutConnection
   m_InAsynchronous_B  = false;
   m_OutAsynchronous_B = false;
   m_IOtime = defaultDelay;

   if(resetThmb)
      resetTHMB();

   // set the fun to a low rate for now. so that it does not scream
   // this has to be checked
   //  writeReg ( module, BpmFanCtrlAdrs, FAN_CTRL_WRT_ENABLE | 0  );

   m_bpmAccessAble = getVersionInfo ( m_versionInfo );

} // THMBInterfaceImp


/**------------------------------------------------------------------------------
\brief Destructor
//------------------------------------------------------------------------------*/
THMBInterfaceImp::~THMBInterfaceImp ( )
{

} // ~THMBInterfaceImp

//------------------------------------------------------------------------------
//
//------------------------------------------------------------------------------
void THMBInterfaceImp::init( csc::UINT32 BaseAddress)
{
   // inform the clock module what module it is serving;
   // writeReg ( 0x70EC, BaseAddress);
}  // init


/**------------------------------------------------------------------------------
\brief Gets version info of THMB-FPGA software
\retval versionInfo
\return true = functioned, false = went wrong
//------------------------------------------------------------------------------*/
bool THMBInterfaceImp::getVersionInfo( unsigned int& versionInfo )
{
    unsigned short vdata;
    //______________________________________

    try
    {
       readReg( THMB_VERSION, vdata );

       versionInfo = vdata;

       return true;
    }
    catch(...) // catch all possible errors
    {
       return false;
    }
} // getVersionInfo


/**------------------------------------------------------------------------------
\ brief waits until acknowledge is reseived
//------------------------------------------------------------------------------* /
bool THMBInterfaceImp::eepromGetAcknowledge()
{
   const int MAXZ = 60000;
   int i;
   // THMB_EEPROM_I2C_Command_t EEPROM_I2C_Command;
   THMB_EEPROM_I2C_Status_t  THMB_EEPROM_I2C_Status;
   //___________________________________________________

   // get acknowledge
   THMB_EEPROM_I2C_Status.ACK = true;
   i=0;
   while ((THMB_EEPROM_I2C_Status.TIP == true) and (i < MAXZ))
   {
      getEEPROM_I2C_Command(THMB_EEPROM_I2C_Status);
      i++;
   }

   if (i==MAXZ)
   {  // no acknowledge
      return false;
   }
   else
   {  // find acknowledge
      return true;
   }

} // eepromGetAcknowledge
*/


/**------------------------------------------------------------------------------
\brief resets THMB, to set all affected regsiters and interfaces back to a default
\brief state within the THMB FPGA
//------------------------------------------------------------------------------*/
void THMBInterfaceImp::resetTHMB()
{
   // do this twice because the spi bus has a problem
   // with the first time it is written to
   writeReg(THMB_RST,0.5);
   writeReg(THMB_RST,0.5);
}


/**------------------------------------------------------------------------------
\brief This routine reads a register and returns the value
\brief in the argument data struct. Unsigned short blocks in data.
\param  eventNr  Event address
\retval data     Array of hex data
\param  time     delay time, leave out possible
//------------------------------------------------------------------------------*/
void THMBInterfaceImp::readReg ( EventSystemType   eventNr, // Event address
                                 Blocks_t&         data,    // Array of hex data
                                 double            time )   // delay time, leave out possible
{
   THMBEvent_t       event = {0,{0xFFFF,0xFFFF,0xFFFF,0xFFFF,0xFFFF,0xFFFF,0xFFFF,0xFFFF},0};
   unsigned int      address;  // present address
   //_________________________________________________

   // if event is defined
   if (eventNr != THMB_ELSE)
   {
      // get evemt number
      event = m_event[eventNr];

      // set block length
      data.length = event.LengthInBlocks;

      // read blocks start address
      address = event.EventAdr + THMB_OFFSET_Adrs; // offset THMB_SpiRegAdrs
   }
   else // direct address access. THMB_OFFSET_Adrs has to be added outside this rioutine!
   {
      address = data.Address;
      event.LengthInBlocks = data.length;
      event.EventAdr = data.Address;
   }

   Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
   Core::Register &reg(hwc.getRegister());
   reg.setRegisterBus( m_dmdBus );

   for (unsigned int i = 0; i < event.LengthInBlocks && i < MAX_NUMBER_OF_BLOCKS; ++i) {
      data.Blocks[i] = reg.read(address + i*4) & event.Mask[i];

      // if time is 0, no wait
      if (time > 0)
         CSCUtilImpl::DMD_wait( time * 1.0e-6 );
      else if (time < 0)
         CSCUtilImpl::DMD_wait( defaultDelay * 1.0e-6);
   }
} // readReg

/**------------------------------------------------------------------------------
\brief reads a single block
\param  address Event address
\retval outData read hex data
\param  time    delay time, leave out possible
//------------------------------------------------------------------------------*/
void THMBInterfaceImp::readReg ( EventSystemType   address,
                                 unsigned short&   outData,
                                 double            time )
{
    Blocks_t  data = {0,{0,0,0,0,0,0,0,0},0x0000};
    //_________________________________________________

    readReg( address, data, time );
    // return single data from first block
    outData = data.Blocks[0];

} // readReg


/**------------------------------------------------------------------------------
\brief writeReg writes a register in single steps, unsigned short blocks in data.
\param  eventNr Event address
\retval data    Array of hex data
\param  time    delay time. Leave out possible
//------------------------------------------------------------------------------*/
void THMBInterfaceImp::writeReg( EventSystemType   eventNr, // Event address
                                 Blocks_t&         data,    // Array of hex data
                                 double            time )   // leave out possible
{
   THMBEvent_t  event = {0,{0xFFFF,0xFFFF,0xFFFF,0xFFFF,0xFFFF,0xFFFF,0xFFFF,0xFFFF},0};
   unsigned int address;   // present address
   //__________________________________________________

   // if event is defined
   if (eventNr != THMB_ELSE)
   {
      // get evemt from table
      event = m_event[eventNr];

      // set block length from table
      data.length = event.LengthInBlocks;

      // write blocks start address from table
      address = event.EventAdr + THMB_OFFSET_Adrs; // offset THMB_SpiRegAdrs

      // System Reset
      if(eventNr == THMB_RST)
      {
         // System Reset
         data.Blocks[0] = 0x0001;
      }
   }
   else // if event is not defined use data information
   {
      address = data.Address;
      event.LengthInBlocks = data.length;
      event.EventAdr = data.Address;
   }

   Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
   Core::Register &reg(hwc.getRegister());
   reg.setRegisterBus( m_dmdBus );

   // write block data in single steps
   for(unsigned int i = 0; i < event.LengthInBlocks && i < MAX_NUMBER_OF_BLOCKS; ++i) {
      // mask block, take only first 32 Bit!
      reg.write(address + i*4, 0x0000FFFF & (data.Blocks[i] & event.Mask[i]));

      // if time is 0, no wait
      if (time > 0) {
          CSCUtilImpl::DMD_wait( time * 1.0e-6);
      } else if (time < 0){
         CSCUtilImpl::DMD_wait(defaultDelay * 1.0e-6);
      }
   }

} // writeReg

/**------------------------------------------------------------------------------
\brief writeReg with only 2 parameters eventnumber and time. For write only events.
\param eventNr Event address
\param time    delay time. L.o.p.
//------------------------------------------------------------------------------*/
void THMBInterfaceImp::writeReg( EventSystemType   eventNr,
                                 double            time )

{
    Blocks_t  data = {0,{0,0,0,0,0,0,0,0},0x0000};
    //______________________________________

    writeReg( eventNr, data, time );
}

