//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// dctm_dvm_driver.cpp
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2012-07-09 jfulco
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// dctm
#include "dctm_dvm_driver.h"

// IDrivers

// lc-comp/core/testerbus
#include "manager/TesterBusIf.h"
#include "manager/InstrumentTable.h"
#include "instrument/InstrumentBase.h"


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DVM_CHCD_DRIVER
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DVM_CHCD_DRIVER::BoardInit
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Method: 			BoardInit
// Description:		Board initialization
// Preconditions:	
// Inputs:			slot number of board (dvmChcdSlot)
// Postconditions:	if successful initialization:
//                  m_slot = slot number of board
// 					m_initialized = true
// 					m_BoardPartNumber = read from tester bus
// Return:			STISTATUS_OK        - successful initialization
//                  STISTATUS_WARNING   - board not found
//                  STISTATUS_ERROR     - board found but failed to initialize
// Notes:           BoardInit with no parameters passed uses dvmChcdSlot=0.
//                  If dvmChcdSlot==0, iterates through all the tester slots to find dvm channel card,
//                  otherwise, uses slot number passed.
//
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DVM_CHCD_DRIVER::BoardInit( UINT dvmChcdSlot )
{
	//	determine tester type
	//	must be done only after board inventory in UTLDriverManager::bootTP()
	//
	LTXC::Core::TesterBusIf testerBusIf;
	LTXC::Core::TesterBus::InstrumentTable              &instTable = LTXC::Core::TesterBus::InstrumentTable::getInstrumentTable();
	LTXC::Core::TesterBus::UserSystemTranslator       const &translator ( testerBusIf.getUserSystemTranslator() );
	LTXC::Core::TesterBus::InstrumentTable::InstrBaseList const &instruments( instTable.getInstruments() );

	std::string const &testerType( LTXC::Core::TesterBusIf().getSystemConfiguratorName() );
	if ( testerType.compare("Xseries") == 0 )	// Xseries tester
	{
		LTXC::Cosmos::BitMask const &xseriesSlots(instTable.getLabeledSlots("Xseries"));
		for (LTXC::Core::TesterBus::InstrumentTable::InstrBaseList::const_iterator itrInstr(instruments.begin()), iEnd(instruments.end()); itrInstr != iEnd; ++itrInstr)
		{
			LTXC::Core::InstrumentBase *const instBase( *itrInstr );

			int slotTB ( instBase->getSlotId() );						//	1 based
			short slotUTL( translator.system2userSlot( slotTB ) );		//	1 based

			LTXC::Core::InstrumentId const &instID(instBase->getId());

			std::string const   &boardName  ( instID.getName() );

			if ( boardName.compare( "DVM_CHCD" ) == 0 )
			{
				//	unsigned long			serial      ( atol( instID.serialNum().c_str() ) );
				std::string const   &partNumber ( instID.partNum());
                                // SPR188783 and SPR188785
                                unsigned short PNnumber(0); // Default to 0 if exception translating part number
                                try {
                                    std::string::size_type sz(partNumber.find('-'));
                                    if (sz != std::string::npos)
                                        PNnumber = std::stoi(partNumber.substr(sz+1,std::string::npos));
                                }
                                catch (...) {}

				m_slot        = slotTB;
				m_BoardPartNumber   = PNnumber;
				m_BoardVersionNumber  = 0;
				m_CPLDVersionNumber   = 0;
				m_BoardId       = 0;

                                std::string const& revision(instID.revisionId());
                                char revNum[3] = {'\0', '\0', '\0' };
                                strncpy(revNum, revision.c_str(), 2);
				unsigned short const  PNrevision  ( ( (revNum[ 0 ] << 8) & 0xFF00 ) + ( revNum[ 1 ] & 0x00FF ) );

				// reset board
				if (SetDefault() != STISTATUS_OK)
				{
					// board initialized
					m_initialized = true;
				}
			}
		}
	}
	return STISTATUS_OK;
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DVM_CHCD_DRIVER::SetDefault
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Method: 			SetDefault
// Description:		Resets CPLD to the default state
// Preconditions:	BoardInit
// Inputs:			none
// Postconditions:	HP meter FH, FS, FL, SL, IMEAS, & GUARD connected to DUT through DB25
// Return:			STISTATUS_OK        - successful
//                  STISTATUS_ERROR     - BoardInit must be run first
// Notes:           Software reset of CPLD closes DB25 relays (connects FH, FS, FL, SL, IMEAS, & GUARD to DUT),
//                  opens DB9 relays (disconnects FH, FL, & GUARD from DUT)
//
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
STISTATUS DVM_CHCD_DRIVER::SetDefault()
{
	// if board is not initialized return error
	if (!m_slot)
		return STISTATUS_ERROR;

	// ?
	if (WriteRegister(m_slot, DVM_CHCD_SW_INSTR_RESET_REG, DVM_CHCD_SW_INSTR_RESET_BIT))
		return STISTATUS_ERROR;

	// if we got here all is fine
	return STISTATUS_OK;
}
