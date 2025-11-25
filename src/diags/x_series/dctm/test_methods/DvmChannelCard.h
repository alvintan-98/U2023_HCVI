#ifndef INCLUDE_DVMCHANNELCARD_H
#define INCLUDE_DVMCHANNELCARD_H

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DvmChannelCard.h Begin
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
// INCLUDES
//---------------------------------------------------------------------------------------------------------------------
#include "TestExecApi.h"
//---------------------------------------------------------------------------------------------------------------------
// DEFINES
//---------------------------------------------------------------------------------------------------------------------
#define REG_BIT(n)   ((unsigned short)(1<<n))

//---------------------------------------------------------------------------------------------------------------------
// BOARD DEFINITIONS
//---------------------------------------------------------------------------------------------------------------------
enum DVMCHCD_CPLD_REG_ADDR
{
    DVMCHCD_SYSTEM_0_REG            = 0x00,
    DVMCHCD_SYSTEM_1_REG            = 0x01,
    DVMCHCD_CARD_ID_VERSION_REG     = 0x08,
    DVMCHCD_SW_INSTR_RESET_REG      = 0x09,
    DVMCHCD_CARD_STATUS_REG         = 0x0C,
    DVMCHCD_BUS_RELAY_CONTROL_REG   = 0x0D
};


// connection mask
#define DVMCHCD_BOARDID_MASK        0x000F

// SW Instrument reset
#define DVMCHCD_SW_INSTR_RESET_BIT  0x0001

enum DVMCHCD_DEBUG
{
  DVMCHCD_DEBUG_OFF,
  DVMCHCD_DEBUG_ON
};

enum DVMCHCD_RELAY
{
    DVMCHCD_RELAY_AUX_FH,
    DVMCHCD_RELAY_AUX_FL,
    DVMCHCD_RELAY_AUX_GUARD,
    DVMCHCD_RELAY_FL_AB3_SL_AB4,
    DVMCHCD_RELAY_GUARD_AB3,
    DVMCHCD_RELAY_IMEAS_AB1,
    DVMCHCD_RELAY_FH_AB1_SH_AB2,
    DVMCHCD_RELAY_EXTTRG_AB3_EXTOUT_AB1,
    DVMCHCD_RELAY_3458_FH,
    DVMCHCD_RELAY_3458_SH,
    DVMCHCD_RELAY_3458_FL,
    DVMCHCD_RELAY_3458_SL,
    DVMCHCD_RELAY_3458_GUARD,
    DVMCHCD_RELAY_3458_IMEAS,
    DVMCHCD_RELAY_3458_FH_REED,
    DVMCHCD_RELAY_3458_FL_REED,
    DVMCHCD_RELAY_NUM
};

// connection mask
#define DVMCHCD_CONN_MASK             ((1 << DVMCHCD_RELAY_NUM) - 1)


// Relay connections
#define DVMCHCD_CONN_RELAY_AUX_FH                   REG_BIT(DVMCHCD_RELAY_AUX_FH)
#define DVMCHCD_CONN_RELAY_AUX_FL                   REG_BIT(DVMCHCD_RELAY_AUX_FL)
#define DVMCHCD_CONN_RELAY_AUX_GUARD                REG_BIT(DVMCHCD_RELAY_AUX_GUARD)
#define DVMCHCD_CONN_RELAY_FL_AB3_SL_AB4            REG_BIT(DVMCHCD_RELAY_FL_AB3_SL_AB4)
#define DVMCHCD_CONN_RELAY_GUARD_AB3                REG_BIT(DVMCHCD_RELAY_GUARD_AB3)
#define DVMCHCD_CONN_RELAY_IMEAS_AB1                REG_BIT(DVMCHCD_RELAY_IMEAS_AB1)
#define DVMCHCD_CONN_RELAY_FH_AB1_SH_AB2            REG_BIT(DVMCHCD_RELAY_FH_AB1_SH_AB2)
#define DVMCHCD_CONN_RELAY_EXTTRG_AB3_EXTOUT_AB1    REG_BIT(DVMCHCD_RELAY_EXTTRG_AB3_EXTOUT_AB1)
#define DVMCHCD_CONN_RELAY_3458_FH                  REG_BIT(DVMCHCD_RELAY_3458_FH)
#define DVMCHCD_CONN_RELAY_3458_SH                  REG_BIT(DVMCHCD_RELAY_3458_SH)
#define DVMCHCD_CONN_RELAY_3458_FL                  REG_BIT(DVMCHCD_RELAY_3458_FL)
#define DVMCHCD_CONN_RELAY_3458_SL                  REG_BIT(DVMCHCD_RELAY_3458_SL)
#define DVMCHCD_CONN_RELAY_3458_GUARD               REG_BIT(DVMCHCD_RELAY_3458_GUARD)
#define DVMCHCD_CONN_RELAY_3458_IMEAS               REG_BIT(DVMCHCD_RELAY_3458_IMEAS)
#define DVMCHCD_CONN_RELAY_3458_FH_REED             REG_BIT(DVMCHCD_RELAY_3458_FH_REED)
#define DVMCHCD_CONN_RELAY_3458_FL_REED             REG_BIT(DVMCHCD_RELAY_3458_FL_REED)

#define DVMCHCD_CONN_RELAY_ALL                     (DVMCHCD_CONN_RELAY_AUX_FH |                 \
                                                    DVMCHCD_CONN_RELAY_AUX_FL |                 \
                                                    DVMCHCD_CONN_RELAY_AUX_GUARD |              \
                                                    DVMCHCD_CONN_RELAY_FL_AB3_SL_AB4 |          \
                                                    DVMCHCD_CONN_RELAY_GUARD_AB3 |              \
                                                    DVMCHCD_CONN_RELAY_IMEAS_AB1 |              \
                                                    DVMCHCD_CONN_RELAY_FH_AB1_SH_AB2 |          \
                                                    DVMCHCD_CONN_RELAY_EXTTRG_AB3_EXTOUT_AB1 |  \
                                                    DVMCHCD_CONN_RELAY_3458_FH |                \
                                                    DVMCHCD_CONN_RELAY_3458_SH |                \
                                                    DVMCHCD_CONN_RELAY_3458_FL |                \
                                                    DVMCHCD_CONN_RELAY_3458_SL |                \
                                                    DVMCHCD_CONN_RELAY_3458_GUARD |             \
                                                    DVMCHCD_CONN_RELAY_3458_IMEAS |             \
                                                    DVMCHCD_CONN_RELAY_3458_FH_REED |           \
                                                    DVMCHCD_CONN_RELAY_3458_FL_REED)

#define DVMCHCD_CONN_3458_FS_DB25_TO_DUT           (DVMCHCD_CONN_RELAY_3458_FH |                \
                                                    DVMCHCD_CONN_RELAY_3458_SH |                \
                                                    DVMCHCD_CONN_RELAY_3458_FL |                \
                                                    DVMCHCD_CONN_RELAY_3458_SL)

#define DVMCHCD_CONN_3458_FS_AUX_TO_DUT            (DVMCHCD_CONN_RELAY_AUX_FH |                 \
                                                    DVMCHCD_CONN_RELAY_AUX_FL)

//---------------------------------------------------------------------------------------------------------------------
//  CLASS DVM Channel Card 
//---------------------------------------------------------------------------------------------------------------------

class DvmChcd
{
public:
    DvmChcd();
    ~DvmChcd();

    // Full board initialization - resets CPLD, reads the eeprom
    STISTATUS BoardInit(UINT DvmChcdSlot = 0);

    // Resets CPLD to the default state
    STISTATUS SetDefault();

    // DVM relay bus control to open relays
    STISTATUS  Disconnect( unsigned short relays_open);

    // DVM relay bus control to open relays
    STISTATUS  DisconnectAll();

    // Get channel card slot number
    UINT  GetBoardSlotNum()                 { return m_slot; }
    
    // Get Board Part Number read from CPLD on BoardInit
    unsigned short  GetBoardPartNumber()    { return m_BoardPartNumber; }

    // Get Board Part Number read from CPLD on BoardInit
    unsigned short  GetBoardId()            { return m_BoardId; }

    // Get Board Part Number read from CPLD on BoardInit
    unsigned short  GetBoardVersion()       { return m_BoardVersionNumber; }

    // Get CPLD Version Number read from CPLD on BoardInit
    unsigned short  GetCPLDVersion()        { return m_CPLDVersionNumber; }

    // Get initialization status
    bool  IsInitialized()                   { return m_initialized; }


    // Set Debug Mode
    void SetDebug( DVMCHCD_DEBUG mode);


private:

    UINT                m_slot;
    bool                m_initialized;
    unsigned short      m_BoardPartNumber;
    unsigned short      m_BoardId;
    unsigned short      m_BoardVersionNumber;
    unsigned short      m_CPLDVersionNumber;

};


//---------------------------------------------------------------------------------------------------------------------
// CLASS DvmChcdInfo
//---------------------------------------------------------------------------------------------------------------------
class DvmChcdInfo
{
public:

    //  Get Relay info                                                                                  
    const char*     GetRelayLabel( DVMCHCD_RELAY relay)         { return GetRelay(relay).label; }
    unsigned short  GetRelayAddress( DVMCHCD_RELAY relay)       { return GetRelay(relay).address; }
    bool            GetRelayLogic( DVMCHCD_RELAY relay)         { return GetRelay(relay).logic; }
    unsigned short  GetRelayBit( DVMCHCD_RELAY relay)           { return GetRelay(relay).relay_bit; }


private:

    //-----------------------------------------------------------------------------------------------------------------
    // RELAYS
    //-----------------------------------------------------------------------------------------------------------------
    struct DVMCHCD_RELAY_INFO        
    {
        const char*     label;        // relay name
        const char*     description;  // connection description
        unsigned short  address;      // write register address
        bool            logic;        // relay logic - TRUE means a '1' closes relay and '0' opens relay
        unsigned short  relay_bit;    // relay bus control bit
    };                            

    DVMCHCD_RELAY_INFO GetRelay( DVMCHCD_RELAY relay)
    {
        // same order as DVMCHCD_RELAY
        DVMCHCD_RELAY_INFO info[DVMCHCD_RELAY_NUM] =
        {
            // board based relays                                                
            { "DB9_FH to AUX_FH (K6)",                       "AUX_FH to DUT IO 29",              0x0D,   false,  DVMCHCD_CONN_RELAY_AUX_FH                   },
            { "DB9_FL to AUX_FL (K7)",                       "AUX_FL to DUT IO 27",              0x0D,   false,  DVMCHCD_CONN_RELAY_AUX_FL                   },
            { "DB9_GRD to AUX_GRD (K8)",                     "AUX_GRD to DUT IO 28 & 30",        0x0D,   false,  DVMCHCD_CONN_RELAY_AUX_GUARD                },
            { "DB25_FL to AB3 & DB25_SL to AB4 (K15 & K13)", "FL to AB3 & SL to AB4",            0x0D,   false,  DVMCHCD_CONN_RELAY_FL_AB3_SL_AB4            },
            { "DB25_GRD to AB3 (K12)",                       "Guard to AB3",                     0x0D,   false,  DVMCHCD_CONN_RELAY_GUARD_AB3                },
            { "DB25_I_MEAS to AB1 (K16)",                    "I Meas to AB1",                    0x0D,   false,  DVMCHCD_CONN_RELAY_IMEAS_AB1                },
            { "DB25_FH to AB1 & DB25_SH to AB2 (K17 & K14)", "FH to AB1 & SH to AB2",            0x0D,   false,  DVMCHCD_CONN_RELAY_FH_AB1_SH_AB2            },
            { "EXT_TRG to AB3 & EXT_OUT to AB1 (K19 & K18)", "Ext TRG to AB3 & Ext OUT to AB1",  0x0D,   false,  DVMCHCD_CONN_RELAY_EXTTRG_AB3_EXTOUT_AB1    },
            { "DB25_FH to 3458_FH (K3)",                     "3458 FH to DUT IO 25",             0x0D,   false,  DVMCHCD_CONN_RELAY_3458_FH                  },
            { "DB25_SH to 3458_SH (K9)",                     "3458 SH to DUT IO 24",             0x0D,   false,  DVMCHCD_CONN_RELAY_3458_SH                  },
            { "DB25_FL to 3458_FL (K4)",                     "3458 FL to DUT IO 22",             0x0D,   false,  DVMCHCD_CONN_RELAY_3458_FL                  },
            { "DB25_SL to 3458_SL (K10)",                    "3458 SL to DUT IO 21",             0x0D,   false,  DVMCHCD_CONN_RELAY_3458_SL                  },
            { "DB25_GRD to 3458_GRD (K5)",                   "3458 Guard to DUT IO 23 & 26",     0x0D,   false,  DVMCHCD_CONN_RELAY_3458_GUARD               },
            { "DB25_I_MEAS to 3458_I_MEAS Reed (K11)",       "3458 I Meas to DUT IO 20",         0x0D,   true,   DVMCHCD_CONN_RELAY_3458_IMEAS               },
            { "DB25_FH to 3458_FH Reed (K2)",                "3458 FH Reed relay to DUT IO 25",  0x0D,   true,   DVMCHCD_CONN_RELAY_3458_FH_REED             },
            { "DB25_FL to 3458_FL Reed (K1)",                "3458 FL Reed relay to DUT IO 22",  0x0D,   true,   DVMCHCD_CONN_RELAY_3458_FL_REED             },
        };

        return info[relay];
    }
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DvmChannelCard.h End
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

#endif
