//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DvmChannelCard.cpp Begin
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

#include "DvmChannelCard.h"

// global info object 
DvmChcdInfo iDvmChcd;

// debug flag
static DVMCHCD_DEBUG DvmChcdDebug = DVMCHCD_DEBUG_OFF;

//---------------------------------------------------------------------------------------------------------------------
// DvmChcdPrint
//---------------------------------------------------------------------------------------------------------------------
static STISTATUS DvmChcdPrint(const char *format, ...)
{
    // format message
    va_list args;
    va_start(args, format);
    char str[1000];
    vsprintf(str, format, args);
    va_end(args);

    // show message
    StiTraceForEnvision(str);

    // return error
    return STISTATUS_ERROR;
}

// class implementation

DvmChcd::DvmChcd()
{
    m_slot = 0;
    m_initialized = false;
    m_CPLDVersionNumber = 0;
}

DvmChcd::~DvmChcd()
{
}

//---------------------------------------------------------------------------------------------------------------------
// Method: 			BoardInit
// Description:		Full board initialization - resets CPLD, reads info from CPLD and eeprom, updates class variables
// Preconditions:	
// Inputs:			slot number of board (dvmChcdSlot)
// Postconditions:	if successful initialization:
//                  m_slot = slot number of board
// 					m_initialized = true
// 					m_BoardPartNumber = read from CPLD
// 					m_BoardId = read from CPLD
// 					m_BoardVersionNumber = read from CPLD
// 					m_CPLDVersionNumber = read from CPLD
// Return:			STISTATUS_OK        - successful initialization
//                  STISTATUS_WARNING   - board not found
//                  STISTATUS_ERROR     - board found but failed to initialize
// Notes:           BoardInit with no parameters passed uses dvmChcdSlot=0.
//                  If dvmChcdSlot==0, iterates through all the tester slots to find dvm channel card,
//                  otherwise, uses slot number passed.
//---------------------------------------------------------------------------------------------------------------------
STISTATUS DvmChcd::BoardInit( UINT dvmChcdSlot)
{
    // display data
    if (DvmChcdDebug != DVMCHCD_DEBUG_OFF)
        DvmChcdPrint("DvmChcd::BoardInit()\n");

    // skip if board is initialized or slot specified
    if ( dvmChcdSlot==0)
    {
        // Iterate through all the tester slots to find dvm channel card
        for (dvmChcdSlot = 1; dvmChcdSlot < OEM_TOTAL_SLOTS; dvmChcdSlot++)
        {
            // Skip Slots without the correct Board Type
            if (StiIDriver::GetBoardType(dvmChcdSlot) != TH_SLOT_DVM_CHCD)
                continue;
            else
            {
                printf( "\t3458 DUT Site Interconnect Board found in slot %i\n", dvmChcdSlot);
                break;
            }
        } // for (dvmChcdSlot
    } // if (!m_initialized || dvmChcdSlot==0)

    // check slot
    if ( dvmChcdSlot == 0 || dvmChcdSlot > OEM_TOTAL_SLOTS)
    {
        printf( "\t3458 DUT Site Interconnect Board not installed\n");
        return STISTATUS_WARNING;
    }

    // eeprom data 
    if (!StiIDriver::IsEmulating())
    {
        StiFlashHeader eeprom;
        if (ReadEEPromHeader(dvmChcdSlot, eeprom) != STISTATUS_OK)
        {
            DvmChcdPrint( "Error reading EEPROM\n");
            return STISTATUS_ERROR;
        }
        m_slot = dvmChcdSlot;

        printf( "\t3458 DUTIO Board: %s, ", eeprom.GetPartNumber() );
        printf( "Version: %s, ", eeprom.GetBoardVersion() );
        printf( "Revision: %s, ", eeprom.GetBoardRevision() );
        printf( "Serial#: %s\n", eeprom.GetSerialNumber() );

        // Read CPLD version from Interconnect Card ID/Version register
        unsigned short reg_data;
        ReadRegister( m_slot, DVMCHCD_SYSTEM_1_REG, &reg_data );
        m_CPLDVersionNumber = (reg_data >> 8);
        printf( "\tCPLD Version: %d\n", m_CPLDVersionNumber );

        // Read Board Part Number from CPLD
        ReadRegister( m_slot, DVMCHCD_SYSTEM_0_REG, &reg_data );
        m_BoardPartNumber = reg_data;
        //printf( "\tBoard Part#: %d\n", m_BoardPartNumber );

        // Read Board Version Number from CPLD
        ReadRegister( m_slot, DVMCHCD_SYSTEM_0_REG, &reg_data );
        m_BoardVersionNumber = (reg_data >> 8);
        //printf( "\tBoard Version#: %d\n", m_BoardVersionNumber );

        // Read Board ID from CPLD
        ReadRegister( m_slot, DVMCHCD_CARD_ID_VERSION_REG, &reg_data );
        m_BoardId = reg_data & DVMCHCD_BOARDID_MASK;
        //printf( "\tBoard Id: %d\n", m_BoardId );
    }
    else
    {
        // Emulating assign default values to m_slot, m_CPLDVersionNumber, mBoardPartNumber, mBoardVersion Number, and m_BoardID
        m_slot = 999;
        m_CPLDVersionNumber = 0;
        m_BoardPartNumber = 1302;
        m_BoardVersionNumber = 0;
        m_BoardId = 0;

        printf( "\t3458 DUTIO Board: 974-1302, " );
        printf( "Version: 00, ");
        printf( "Revision: BA, " );
        printf( "Serial#: 00000000\n" );

        printf( "\tCPLD Version: %d\n", m_CPLDVersionNumber );

    }


    // reset board
    if (SetDefault() != STISTATUS_OK)
        return STISTATUS_ERROR;

    // board initialized
    m_initialized = true;

    return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------
// Method: 			SetDefault
// Description:		Resets CPLD to the default state
// Preconditions:	BoardInit
// Inputs:			none
// Postconditions:	HP meter FH, FS, FL, SL, IMEAS, & GUARD connected to DUT through DB25
// Return:			STISTATUS_OK        - successful
//                  STISTATUS_ERROR     - BoardInit must be run first
// Notes:           Software reset of CPLD closes DB25 relays (connects FH, FS, FL, SL, IMEAS, & GUARD to DUT),
//                  opens DB9 relays (disconnects FH, FL, & GUARD from DUT)
//---------------------------------------------------------------------------------------------------------------------
STISTATUS DvmChcd::SetDefault()
{
    // display data
    if (DvmChcdDebug != DVMCHCD_DEBUG_OFF)
        DvmChcdPrint( "DvmChcd::SetDefault( slot=%d, Addr=%04X, Reg=%04X)", m_slot, DVMCHCD_SW_INSTR_RESET_REG, DVMCHCD_SW_INSTR_RESET_BIT );

    // If board is not initialized return Status Error
    if ( m_slot==0 )
        return DvmChcdPrint( "DvmChcd::SetDefault( slot=%d) - Board not initialized", m_slot );

    if (WriteRegister(m_slot, DVMCHCD_SW_INSTR_RESET_REG, DVMCHCD_SW_INSTR_RESET_BIT) == 0 )
        return STISTATUS_OK;
    else
        return STISTATUS_ERROR;
}


//---------------------------------------------------------------------------------------------------------------------
// Method: 			Disconnect
// Description:		DVM relay bus control to open relays
// Preconditions:	BoardInit
// Inputs:			relays to open
// Postconditions:	relays requested are opened
// Return:			STISTATUS_OK        - successful
//                  STISTATUS_ERROR     - BoardInit() must be run first
// Notes:           Opens requested relays only.
//---------------------------------------------------------------------------------------------------------------------
STISTATUS  DvmChcd::Disconnect( unsigned short relays_open)
{
    unsigned short reg_data;

    // display data
    if (DvmChcdDebug != DVMCHCD_DEBUG_OFF)
	{
        DvmChcdPrint( "DvmChcd::Disonnect( slot=%d, relays=%04X)", m_slot, relays_open);
	}

    // If board is not initialized return Status Error
    if ( m_slot==0 )
	{
        return DvmChcdPrint( "DvmChcd::Disonnect( slot=%d) - Board not initialized", m_slot );
	}

    // check relays against mask
    if (relays_open & ~(DVMCHCD_CONN_MASK))
	{
        return DvmChcdPrint( "DVMCHCD SLOT=%d Invalid relays %04X requested to be connected", m_slot, relays_open & ~(DVMCHCD_CONN_MASK));
	}

    // Read data from relay register
    if ( ReadRegister( m_slot, DVMCHCD_BUS_RELAY_CONTROL_REG, &reg_data ) != 0 )
	{
        return DvmChcdPrint( "DvmChcd::Disonnect( slot=%d) - ReadRegister error", m_slot );
	}

    // open relays if requested
    for (unsigned short relay = 0 ; relay < DVMCHCD_RELAY_NUM ; relay++)
    {
        if (relays_open & iDvmChcd.GetRelayBit((DVMCHCD_RELAY)relay) )
		{
            if (iDvmChcd.GetRelayLogic((DVMCHCD_RELAY)relay)==true)
			{
				reg_data &= ~(iDvmChcd.GetRelayBit((DVMCHCD_RELAY)relay));
			}

            else
            {
                reg_data |= iDvmChcd.GetRelayBit((DVMCHCD_RELAY)relay);
            }
		}
	}
    if( WriteRegister(m_slot, DVMCHCD_BUS_RELAY_CONTROL_REG, reg_data) != 0 )
	{
        return DvmChcdPrint( "DvmChcd::Disonnect( slot=%d) - WriteRegister error", m_slot );
	}


    // display data
    if (DvmChcdDebug != DVMCHCD_DEBUG_OFF)
	{
        for (unsigned short relay = 0 ; relay < DVMCHCD_RELAY_NUM ; relay++)
		{
			if( (reg_data & (1 << relay)) && (iDvmChcd.GetRelayLogic((DVMCHCD_RELAY)relay)==true) )
			{
				DvmChcdPrint( "  %s", iDvmChcd.GetRelayLabel((DVMCHCD_RELAY)relay));
			}
            else if( (~reg_data & (1 << relay)) && (iDvmChcd.GetRelayLogic((DVMCHCD_RELAY)relay)==false) )
			{
                DvmChcdPrint( "  %s", iDvmChcd.GetRelayLabel((DVMCHCD_RELAY)relay));
			}
		}
	}
    return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------
// Method: 			Disconnect
// Description:		DVM relay bus control to open all relays
// Preconditions:	BoardInit
// Inputs:			relays to open
// Postconditions:	All relays are opened
// Return:			STISTATUS_OK        - successful
//                  STISTATUS_ERROR     - BoardInit must be run first
// Notes:           Calls Disconnect() to open all relays.
//---------------------------------------------------------------------------------------------------------------------
 STISTATUS  DvmChcd::DisconnectAll()
{
    STISTATUS stiStatus = Disconnect( DVMCHCD_CONN_RELAY_ALL);
    return stiStatus;
}



// Set Debug Mode
void DvmChcd::SetDebug( DVMCHCD_DEBUG mode)
{
    // set debug mode
    DvmChcdDebug = mode;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DvmChannelCard.cpp End
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


