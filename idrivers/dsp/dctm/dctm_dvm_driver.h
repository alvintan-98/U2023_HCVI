//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// dctm_dvm_driver.h
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2012-07-09 jfulco 
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#pragma once


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// sti drivers
#include "StepBusIo.h"


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DEFINES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#define REG_BIT(n)   ((unsigned short)(1<<n))

enum DVM_CHCD_CPLD_REG_ADDR
{
	DVM_CHCD_SYSTEM_0_REG            = 0x00,
	DVM_CHCD_SYSTEM_1_REG            = 0x01,
	DVM_CHCD_CARD_ID_VERSION_REG     = 0x08,
	DVM_CHCD_SW_INSTR_RESET_REG      = 0x09,
	DVM_CHCD_CARD_STATUS_REG         = 0x0C,
	DVM_CHCD_BUS_RELAY_CONTROL_REG   = 0x0D
};


// connection mask
#define DVM_CHCD_BOARDID_MASK        0x000F

// SW Instrument reset
#define DVM_CHCD_SW_INSTR_RESET_BIT  0x0001

enum DVM_CHCD_DEBUG
{
	DVM_CHCD_DEBUG_OFF,
	DVM_CHCD_DEBUG_ON
};

enum DVM_CHCD_RELAY
{
	DVM_CHCD_RELAY_AUX_FH,
	DVM_CHCD_RELAY_AUX_FL,
	DVM_CHCD_RELAY_AUX_GUARD,
	DVM_CHCD_RELAY_FL_AB3_SL_AB4,
	DVM_CHCD_RELAY_GUARD_AB3,
	DVM_CHCD_RELAY_IMEAS_AB1,
	DVM_CHCD_RELAY_FH_AB1_SH_AB2,
	DVM_CHCD_RELAY_EXTTRG_AB3_EXTOUT_AB1,
	DVM_CHCD_RELAY_3458_FH,
	DVM_CHCD_RELAY_3458_SH,
	DVM_CHCD_RELAY_3458_FL,
	DVM_CHCD_RELAY_3458_SL,
	DVM_CHCD_RELAY_3458_GUARD,
	DVM_CHCD_RELAY_3458_IMEAS,
	DVM_CHCD_RELAY_3458_FH_REED,
	DVM_CHCD_RELAY_3458_FL_REED,
	DVM_CHCD_RELAY_NUM
};

// connection mask
#define DVM_CHCD_CONN_MASK             ((1 << DVM_CHCD_RELAY_NUM) - 1)


// Relay connections
#define DVM_CHCD_CONN_RELAY_AUX_FH                   REG_BIT(DVM_CHCD_RELAY_AUX_FH)
#define DVM_CHCD_CONN_RELAY_AUX_FL                   REG_BIT(DVM_CHCD_RELAY_AUX_FL)
#define DVM_CHCD_CONN_RELAY_AUX_GUARD                REG_BIT(DVM_CHCD_RELAY_AUX_GUARD)
#define DVM_CHCD_CONN_RELAY_FL_AB3_SL_AB4            REG_BIT(DVM_CHCD_RELAY_FL_AB3_SL_AB4)
#define DVM_CHCD_CONN_RELAY_GUARD_AB3                REG_BIT(DVM_CHCD_RELAY_GUARD_AB3)
#define DVM_CHCD_CONN_RELAY_IMEAS_AB1                REG_BIT(DVM_CHCD_RELAY_IMEAS_AB1)
#define DVM_CHCD_CONN_RELAY_FH_AB1_SH_AB2            REG_BIT(DVM_CHCD_RELAY_FH_AB1_SH_AB2)
#define DVM_CHCD_CONN_RELAY_EXTTRG_AB3_EXTOUT_AB1    REG_BIT(DVM_CHCD_RELAY_EXTTRG_AB3_EXTOUT_AB1)
#define DVM_CHCD_CONN_RELAY_3458_FH                  REG_BIT(DVM_CHCD_RELAY_3458_FH)
#define DVM_CHCD_CONN_RELAY_3458_SH                  REG_BIT(DVM_CHCD_RELAY_3458_SH)
#define DVM_CHCD_CONN_RELAY_3458_FL                  REG_BIT(DVM_CHCD_RELAY_3458_FL)
#define DVM_CHCD_CONN_RELAY_3458_SL                  REG_BIT(DVM_CHCD_RELAY_3458_SL)
#define DVM_CHCD_CONN_RELAY_3458_GUARD               REG_BIT(DVM_CHCD_RELAY_3458_GUARD)
#define DVM_CHCD_CONN_RELAY_3458_IMEAS               REG_BIT(DVM_CHCD_RELAY_3458_IMEAS)
#define DVM_CHCD_CONN_RELAY_3458_FH_REED             REG_BIT(DVM_CHCD_RELAY_3458_FH_REED)
#define DVM_CHCD_CONN_RELAY_3458_FL_REED             REG_BIT(DVM_CHCD_RELAY_3458_FL_REED)

#define DVM_CHCD_CONN_RELAY_ALL											(	DVM_CHCD_CONN_RELAY_AUX_FH |								\
																											DVM_CHCD_CONN_RELAY_AUX_FL |								\
																											DVM_CHCD_CONN_RELAY_AUX_GUARD |							\
																											DVM_CHCD_CONN_RELAY_FL_AB3_SL_AB4 |					\
																											DVM_CHCD_CONN_RELAY_GUARD_AB3 |							\
																											DVM_CHCD_CONN_RELAY_IMEAS_AB1 |							\
																											DVM_CHCD_CONN_RELAY_FH_AB1_SH_AB2 |					\
																											DVM_CHCD_CONN_RELAY_EXTTRG_AB3_EXTOUT_AB1 |	\
																											DVM_CHCD_CONN_RELAY_3458_FH |								\
																											DVM_CHCD_CONN_RELAY_3458_SH |								\
																											DVM_CHCD_CONN_RELAY_3458_FL |								\
																											DVM_CHCD_CONN_RELAY_3458_SL |								\
																											DVM_CHCD_CONN_RELAY_3458_GUARD |						\
																											DVM_CHCD_CONN_RELAY_3458_IMEAS |						\
																											DVM_CHCD_CONN_RELAY_3458_FH_REED |					\
																											DVM_CHCD_CONN_RELAY_3458_FL_REED)

#define DVM_CHCD_CONN_3458_FS_DB25_TO_DUT						(	DVM_CHCD_CONN_RELAY_3458_FH |	\
																											DVM_CHCD_CONN_RELAY_3458_SH |	\
																											DVM_CHCD_CONN_RELAY_3458_FL |	\
																											DVM_CHCD_CONN_RELAY_3458_SL)

#define DVM_CHCD_CONN_3458_FS_AUX_TO_DUT						(	DVM_CHCD_CONN_RELAY_AUX_FH |	\
																											DVM_CHCD_CONN_RELAY_AUX_FL)


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// CLASS DVM_CHCD_DRIVER
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class DVM_CHCD_DRIVER
{
	public:

		// constructor
		DVM_CHCD_DRIVER() : m_slot(0), m_initialized(false), m_CPLDVersionNumber(0) {}

		// destructor
		~DVM_CHCD_DRIVER() 																													{}
	
		// Full board initialization - resets CPLD, reads the eeprom
		STISTATUS BoardInit(unsigned int Dvm_ChcdSlot = 0);
	
		// Resets CPLD to the default state
		STISTATUS SetDefault();
	
		// DVM relay bus control to close relays
		STISTATUS Connect(unsigned short relays_close);
	
		// DVM relay bus control to open relays
		STISTATUS Disconnect(unsigned short relays_open);
	
		// DVM relay bus control to open relays
		STISTATUS DisconnectAll();
	
		// Set Debug Mode
		void SetDebug(DVM_CHCD_DEBUG mode);
	
		// Get channel card slot number
		unsigned int GetBoardSlotNum()          																		{ return m_slot; }
	
		// Get Board Part Number read from CPLD on BoardInit
		unsigned short GetBoardPartNumber()     																		{ return m_BoardPartNumber; }
	
		// Get Board Part Number read from CPLD on BoardInit
		unsigned short GetBoardId()             																		{ return m_BoardId; }
	
		// Get Board Part Number read from CPLD on BoardInit
		unsigned short GetBoardVersion()        																		{ return m_BoardVersionNumber; }
	
		// Get CPLD Version Number read from CPLD on BoardInit
		unsigned short GetCPLDVersion()         																		{ return m_CPLDVersionNumber; }
	
		// Get initialization status
		bool IsInitialized()                    																		{ return m_initialized; }
	
	
	private:
	
		unsigned int        m_slot;
		bool                m_initialized;
		unsigned short      m_BoardPartNumber;
		unsigned short      m_BoardId;
		unsigned short      m_BoardVersionNumber;
		unsigned short      m_CPLDVersionNumber;
};


//---------------------------------------------------------------------------------------------------------------------
// CLASS DVM_CHCD_INFO
//---------------------------------------------------------------------------------------------------------------------
class DVM_CHCD_INFO
{
	public:
	
		//  Get Relay info                                                                                  
		const char*     GetRelayLabel ( DVM_CHCD_RELAY relay)       { return GetRelay(relay).label;}
		unsigned short  GetRelayAddress ( DVM_CHCD_RELAY relay)     { return GetRelay(relay).address;}
		bool            GetRelayLogic ( DVM_CHCD_RELAY relay)       { return GetRelay(relay).logic;}
		unsigned short  GetRelayBit   ( DVM_CHCD_RELAY relay)       { return GetRelay(relay).relay_bit;}
	
	
	private:
	
		//-----------------------------------------------------------------------------------------------------------------
		// RELAYS
		//-----------------------------------------------------------------------------------------------------------------
		struct DVM_CHCD_RELAY_INFO        
		{
			const char*     label;				// relay name
			const char*     description;	// connection description
			unsigned short  address;			// write register address
			bool            logic;				// relay logic - TRUE means a '1' closes relay and '0' opens relay
			unsigned short  relay_bit;		// relay bus control bit
		};                            
	
		DVM_CHCD_RELAY_INFO GetRelay( DVM_CHCD_RELAY relay)
		{
			// same order as DVM_CHCD_RELAY
			DVM_CHCD_RELAY_INFO info[DVM_CHCD_RELAY_NUM] =
			{
				// board based relays                                                
				{ "DB9_FH to AUX_FH (K6)",                       "AUX_FH to DUT IO 29",              0x0D,   false,  DVM_CHCD_CONN_RELAY_AUX_FH},
				{ "DB9_FL to AUX_FL (K7)",                       "AUX_FL to DUT IO 27",              0x0D,   false,  DVM_CHCD_CONN_RELAY_AUX_FL},
				{ "DB9_GRD to AUX_GRD (K8)",                     "AUX_GRD to DUT IO 28 & 30",        0x0D,   false,  DVM_CHCD_CONN_RELAY_AUX_GUARD},
				{ "DB25_FL to AB3 & DB25_SL to AB4 (K15 & K13)", "FL to AB3 & SL to AB4",            0x0D,   false,  DVM_CHCD_CONN_RELAY_FL_AB3_SL_AB4},
				{ "DB25_GRD to AB3 (K12)",                       "Guard to AB3",                     0x0D,   false,  DVM_CHCD_CONN_RELAY_GUARD_AB3},
				{ "DB25_I_MEAS to AB1 (K16)",                    "I Meas to AB1",                    0x0D,   false,  DVM_CHCD_CONN_RELAY_IMEAS_AB1},
				{ "DB25_FH to AB1 & DB25_SH to AB2 (K17 & K14)", "FH to AB1 & SH to AB2",            0x0D,   false,  DVM_CHCD_CONN_RELAY_FH_AB1_SH_AB2},
				{ "EXT_TRG to AB3 & EXT_OUT to AB1 (K19 & K18)", "Ext TRG to AB3 & Ext OUT to AB1",  0x0D,   false,  DVM_CHCD_CONN_RELAY_EXTTRG_AB3_EXTOUT_AB1},
				{ "DB25_FH to 3458_FH (K3)",                     "3458 FH to DUT IO 25",             0x0D,   false,  DVM_CHCD_CONN_RELAY_3458_FH},
				{ "DB25_SH to 3458_SH (K9)",                     "3458 SH to DUT IO 24",             0x0D,   false,  DVM_CHCD_CONN_RELAY_3458_SH},
				{ "DB25_FL to 3458_FL (K4)",                     "3458 FL to DUT IO 22",             0x0D,   false,  DVM_CHCD_CONN_RELAY_3458_FL},
				{ "DB25_SL to 3458_SL (K10)",                    "3458 SL to DUT IO 21",             0x0D,   false,  DVM_CHCD_CONN_RELAY_3458_SL},
				{ "DB25_GRD to 3458_GRD (K5)",                   "3458 Guard to DUT IO 23 & 26",     0x0D,   false,  DVM_CHCD_CONN_RELAY_3458_GUARD},
				{ "DB25_I_MEAS to 3458_I_MEAS Reed (K11)",       "3458 I Meas to DUT IO 20",         0x0D,   true,   DVM_CHCD_CONN_RELAY_3458_IMEAS},
				{ "DB25_FH to 3458_FH Reed (K2)",                "3458 FH Reed relay to DUT IO 25",  0x0D,   true,   DVM_CHCD_CONN_RELAY_3458_FH_REED},
				{ "DB25_FL to 3458_FL Reed (K1)",                "3458 FL Reed relay to DUT IO 22",  0x0D,   true,   DVM_CHCD_CONN_RELAY_3458_FL_REED},
			};
	
			return info[relay];
		}
};

