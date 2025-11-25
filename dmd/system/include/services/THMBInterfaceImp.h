//
//*******************************************************************
//
//	$Workfile: THMBinterfaceImp.h $
//
//-------------------------------------------------------------------
//
// Copyright (C) 2006 Credence Systems Corporation
//
// Version: 1.0.33
// 
// Date: 15.03.2007
//
// Author: Schröder Stefan
//
//-------------------------------------------------------------------

#if !defined( __THMB_INTERFACE_IMP_H__ )
#define __THMB_INTERFACE_IMP_H__ 

#include <string>
#include "THMBRegDef.h"
#include "THMBInterface.h"

#include "testerbus/instrument/InstrumentInfo.h"
#include "testerbus/hwaccess/RegisterBus.h"

using namespace std;

// constant maximum EEPROM buffer write length = 128 - 2 (address Byte)
const unsigned short EE_BUFF_WR_LENG = 126;

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
namespace CSC 
{
    namespace Services 
    {
        namespace THMB 
        {
            //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
            // THMBInterfaceImp class for THMB 
            //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
            class THMBInterfaceImp : public THMBInterface
            {
               public:
				     
                  THMBInterfaceImp ( LTXC::Core::InstrumentInfo const * instInfo,
                                     csc::UINT32 module, bool resetThmb = true);
				     

                  ~THMBInterfaceImp ();

                  void init (csc::UINT32 BaseAddress);

                  //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
                  // Routines for THMB events
                  //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
                 

                  // Event: THMB_VERSION
                  // gets Version information
                  bool getVersionInfo ( unsigned int& versionInfo );


                  //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
                  // EEPROM / I2C read and write routines
                  //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
                  
                  // waits until acknowledge is reseived
                  // bool eepromGetAcknowledge();
                 

                  // Event: THMB_RST
                  // resets THMB, to set all affected regsiters and interfaces back to a default state within the THMB FPGA
                  void resetTHMB();

                  // sets m_InAsynchronous_B = in_B for setInOutConnection, clearInOutConnections
                  void set_InAsynchronous_B(bool in_B = true) { m_InAsynchronous_B = in_B; }

                  // sets m_OutAsynchronous_B = in_B for setInOutConnection, clearInOutConnections
                  void set_OutAsynchronous_B(bool in_B = true) { m_OutAsynchronous_B = in_B; }
                  
                  // sets delay time m_IOtime for setInOutConnection
                  void setDelayTime(double in_D = 1.0) { m_IOtime = in_D; }


               private:

                  //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
                  // Read and write routines
                  //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
                  
                  // This routine reads a register and returns the value 
                  // in the argument data struct, blocks in unsigned short.
                  void readReg ( EventSystemType   eventNr,     // Event address 
                                 Blocks_t&         data,        // Array of hex data unsigned short
                                 double            time = -1.0);// delay time, leave out possible
                  
                  // reads a single block
                  void readReg ( EventSystemType   address,
                                 unsigned short&   outData,
                                 double            time = -1.0);
                 

                  // this routine writes the given data to the given register.
                  void writeReg( EventSystemType   eventNr,     // Event address
                                 Blocks_t&         data,        // Array of hex data 
                                 double            time = -1.0);// leave out possible
                 
                                 
                  // writeReg with only 2 parameters eventnumber and time. For write only events.
                  void writeReg( EventSystemType   eventNr,     // Event address
                                 double            time = -1.0);// leave out possible
                  

                  //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
                  // member variables 
                  //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

                  const static THMBEvent_t  m_event[];

                  bool                      m_bpmAccessAble;

                  // Event input asynchronous/synchronous select for setInOutConnection, clearInOutConnections
                  bool                      m_InAsynchronous_B;  

                  // Event output asynchronous/synchronous select for setInOutConnection, clearInOutConnections
                  bool                      m_OutAsynchronous_B;

                  LTXC::Core::InstrumentInfo const *m_pInstInfo;
                  LTXC::Core::RegisterBus &  m_dmdBus;

                  // write delay time for setInOutConnection, clearInOutConnections
                  double                    m_IOtime;

                  unsigned int              m_module;

                  unsigned int              m_versionInfo;

                  // Event And/Or vector 
                  std::vector<unsigned int> m_eventEnableVec[THMBEventLogic_Or_En15 + 1]; 

                  // Event IN/OUT list
                  std::vector<unsigned int> m_InOuteventEnableVec[MAX_THMB_BUCKET_EVENT_NUMBER + NUMBER_OF_DEBUG_IN + 1]; 

                  // Serial event logig enable Array
                  std::vector<unsigned int> m_SerEvtLogicEnableVec[THMB_NUMBER_OF_BUCKETS + 1];

            }; // THMBInterfaceImp
            
        } // namespace THMB
    } // namespace Services
} // namespace CSC


#endif // __THMB_INTERFACE_IMP_H__ 
