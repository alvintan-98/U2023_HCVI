/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

// Date     Revision Label    Engineers Name    Description of Change
// ======   ================  =================  =====================================================================
// 092805   R14.0.0           McFarland          SPR #100684 - Added FX1 so SSBA checker can test 48 v supply.

#include "../IDriversRes.h"
#include "../Sequencer.h"
#include "SbaIDriver.h"
#include "../MeterMan/MeterManIDriver.h"

#include "TraceMessage.h"
#include "Dtt.h"

#define SBA_PART_NUMBER     0x0079
#define SSBA_PART_NUMBER    0x00FF

#define SSBI_BD_PROM            0x0002
#define SSBI_BD_CTRL            0x0010
#define SSBI_CXE_RLY1           0x4002

struct MeasureSelect
{
    POWER_SUPPLY supply;
    STEPREG      selectBits;
    int          us_delay;  // Delay for attenuators to settle
    double       gain;
    double       expected;
};

static struct MeasureSelect MeasureXlat [POWER_SUPPLY_P48V + 1] =
{
    POWER_SUPPLY_3P3V,     0x0008,     5, 20.0  / 65536,   3.3,
    POWER_SUPPLY_P5V,      0x0010,     5, 20.0  / 65536,   5.0,
    POWER_SUPPLY_M5V,      0x0018,     5, 20.0  / 65536,  -5.0,
    POWER_SUPPLY_M20V,     0x0000, 20000, 62.64 / 65536, -20.0,
    POWER_SUPPLY_P20V,     0x0001, 20000, 62.64 / 65536,  20.0,
    POWER_SUPPLY_M15V,     0x0002, 10000, 41.32 / 65536, -15.0,
    POWER_SUPPLY_P15V,     0x0003, 10000, 41.32 / 65536,  15.0,
    POWER_SUPPLY_P12V,     0x0004, 10000, 41.32 / 65536,  12.0,
    POWER_SUPPLY_SV,       0x0005,     5, 20.0  / 65536,   0.0,
    POWER_SUPPLY_ABI,      0x0006,     5, 20.0  / 65536,   0.0,
    POWER_SUPPLY_P1V_PLX,  0x0009,     5, 20.0  / 65536,   1.0,
    POWER_SUPPLY_1P1V,     0x000A,     5, 20.0  / 65536,   1.1,
    POWER_SUPPLY_1P2V_PLX, 0x000B,     5, 20.0  / 65536,   1.2,
    POWER_SUPPLY_1P5V,     0x000C,     5, 20.0  / 65536,   1.5,
    POWER_SUPPLY_2P5V,     0x000D,     5, 20.0  / 65536,   2.5,
    POWER_SUPPLY_P15V_RF,  0x000E, 10000, 41.32 / 65536,  15.0,
    POWER_SUPPLY_M15V_RF,  0x000F, 10000, 41.32 / 65536, -15.0,
    POWER_SUPPLY_P48V,     0x0007, 20000, 390.0 / 65536,   0.0,   // SPR #100684 - Renamed from POWER_SUPPLY_SPARE to POWER_SUPPLY_P48V.
};

StiSbaBoard* SbaGetTestHeadBoard (UINT slot)
{
    StiSbaBoard* board = (StiSbaBoard*) GetTestHeadBoard (slot, TH_SLOT_SBA);
    if (board == NULL)
        board = (StiSbaBoard*) GetTestHeadBoard (slot, TH_SLOT_SSBA);
    return board;
}

StiSsbaBoard* SsbaGetTestHeadBoard (UINT slot)
{
    return (StiSsbaBoard*) GetTestHeadBoard (slot, TH_SLOT_SSBA);
}

StiTestHeadBoard* SbcGetTestHeadBoard (UINT slot)
{
    return GetTestHeadBoard (slot, TH_SLOT_SBC);
}

StiTesterBoard* SbbGetTestHeadBoard (UINT slot)
{
    return (StiTesterBoard*) GetTestHeadBoard (slot, TH_SLOT_SBB);
}

StiSequencerBoard* SeqGetTestHeadBoard (UINT slot)
{
    return (StiSequencerBoard*) GetTestHeadBoard (slot, TH_SLOT_SBB);
}

static void TracePower (const char * messageText)
{
#ifdef WIN32
    StiMessageList* messageList = GetMessageList();
    if (messageList)
    {
        if (messageList->GetTransportFilter() & MESSAGE_FILTER_INFO)
        {
            StiTraceMessage message;
            message.SetMessage(messageText);
            message.SetModule("Sba Instrument Driver");
            message.SetObjectId("Power Supply Monitor");
            message.SetType(MESSAGE_TYPE_INFO);
            messageList->AddMessage(message);
        }
    }
#else
    StiTraceForEnvision ( messageText, STITRACE_DRIVER_SBA, STITRACE_STATUS_INFO );
#endif
}

static STEPREG ReadSbaControlRegister (UINT slot)
{
    STEPREG reg;
    ReadRegister(SBASLOT, SBA_CONTROL_STATUS, &reg);
    reg &= 0x0087;
    return reg;
}

void SbaSetTIPLed (BOOL on) //I assume only one TIP
{
    STEPREG reg = ReadSbaControlRegister(SBASLOT);
    if (on)
        reg |= 0x0001;
    else
        reg &= 0xFFFE;
    WriteRegister (SBASLOT, SBA_CONTROL_STATUS, reg);
}

#define SBA_RETRIES 10

void SbaSystemInit ()
{
    int i;
    for (i = 0 ; i < OEM_CAGES ; i++)
        SbaSystemInit (i * OEM_TESTHEAD_SLOTS + 1);
}

void SbaSystemInit (UINT slot)
{   // This is a pre-inventory function.
    STEPREG reg;
    STEPREG id = GetTestHeadBoardId(slot);
    if (id == SBA_PART_NUMBER || id == SSBA_PART_NUMBER)
    {
        BOOL failed = TRUE;
        WriteRegister (slot-1,0x20,0); //writing to slot 0 is needed before enabling Slot 0 Control Register
        WriteRegister (slot, SBA_CONTROL_STATUS, 0x0084);    // Enable Slot0 Control Register, Dut Site Init.
        if (id == SBA_PART_NUMBER)
            for (int i = 0 ; i < SBA_RETRIES ; i++)
            {
                ReadRegister  (slot+1, 0, &reg); //writing to slot 2
                ReadRegister  (slot, SBA_CONTROL_STATUS, &reg);
                BOOL failed = (reg & 0x8000) >> 15;
                if (failed)
                {
                    WaituSec  (500000);
                    WriteRegister (slot, SBA_CONTROL_STATUS, 0x8084);    // Clear Overrun error.
                }
                else
                    i = SBA_RETRIES;
            }
    }
}

static void SbaShadowSyncBus (UINT slot, SYNCBUS_LINE line, BOOL master, BOOL slave, int usage)
{   // Within the cage.
    StiSbaBoard* board = SbaGetTestHeadBoard(slot);
    if (board)
    {
        board->ShadowMaster(line, master);
        board->ShadowSlave (line, slave);
        SyncBusConnectionState connection;
        connection.channel = 0;
        connection.slot    = slot;
        connection.channelType = TH_SLOT_SBA;
        connection.master = master;
        connection.slave  = slave;
        connection.usageMode = usage;
        connection.pinName[0] = '\0';
        if (usage == 0)
            sprintf (connection.pinName, "Cage %d", CageForSlot (slot) - 1);
        if (usage == 1)
            sprintf (connection.pinName, "System Sync %d", line + 1);
        board->AddSyncBusConnection (line, connection);
    }
}

static STISTATUS SbaISyncBusInit (UINT slot)
{
    int i;
    WriteRegister (slot, SYNCBUS_LVDS_DRIVE,    0x00FF);    // Set external syncbus tranceivers to drive    
    WriteRegister (slot, SYNCBUS_CONTROL,       0x00FF);    // Sync bus/tmu initialization  
    WriteRegister (slot, SYNCBUS_DRIVE_SELECT,  0x0000);
    for (i = 0 ; i <= SYNCBUS_LINE_8 ; i++)
        SbaShadowSyncBus (slot, (SYNCBUS_LINE) i, TRUE, FALSE, 0);
    WriteRegister (slot, SYNCBUS_CPU_TRIGGER,   0x0000);
    WriteRegister (slot, SYNCBUS_TMU_TRIGGER,   0x0000);
    WriteRegister (slot, SYNCBUS_TRIGGER_SELECT,0x0000);
    WriteRegister (slot, SYNCBUS_TRIGGER_DETECT,0x00FF);
    return STISTATUS_OK;
}

static void SbaShadowSysSyncBus (UINT slot, SYNCBUS_LINE line, BOOL master, BOOL slave, SYNCBUS_LINE toLine, SYNCBUS_CONNECTION_SOURCE source)
{   // Within the cage.
    StiTesterBoard* board = SbbGetTestHeadBoard(0);
    if (board)
    {
        SyncBusConnectionState connection;
        connection.interCageSyncBusLine = toLine;
        connection.slot                 = slot;
        connection.interCageSource      = source;
        connection.master               = master;
        connection.slave                = slave;
        board->AddSyncBusConnection (line, connection);
    }
}

static STISTATUS SsbiSyncBusInit ()
{
    int i;
    STISTATUS status = STISTATUS_ERROR;
    if (SbaIsSsba(SBASLOT))
    {
        WriteSsbiRegister (SSBI_SYN_DIR,    0x00FF);
        WriteSsbiRegister (SSBI_SYN_CTRL,   0x00FF);
        WriteSsbiRegister (SSBI_SYN_DRV_SEL,0x0000);
        WriteSsbiRegister (SSBI_SYN_TRG_DET,0x00FF);
        WriteSsbiRegister (SSBI_SYN_TRG_DET,0x0000);
        for (i = 0 ; i <= SYNCBUS_LINE_8 ; i++)
            SbaShadowSysSyncBus (SBASLOT, (SYNCBUS_LINE) i, FALSE, FALSE, SYNCBUS_LINE_DISABLED, SYNC_SOURCE_SSBI);
        status = STISTATUS_OK;
    }
    return status;
}

static STISTATUS SsbaISyncBusInit (UINT slot)
{
    int i;
    WriteRegister (BackPlaneSlotForCageSlot(slot), DUT_SYN_CTRL, 0x0000);    // Dut Site syncbus setup
    WriteRegister (slot, SSBA_BP_SYN_DIR,   0x00FF);    // Set external syncbus tranceivers to drive
    WriteRegister (slot, SSBA_BP_SYN_CTRL,  0x00FF);
    WriteRegister (slot, SSBA_SYS_SYN_DIR,  0x0000);
    WriteRegister (slot, SSBA_SYS_SYN_CTRL, 0xFF00);
    WriteRegister (slot, SSBA_SYS_SYN_SEL,  0x0000);
    for (i = 0 ; i <= SYNCBUS_LINE_8 ; i++)
    {
        SbaShadowSyncBus    (slot, (SYNCBUS_LINE) i, TRUE, FALSE, 0);
        SbaShadowSysSyncBus (slot, (SYNCBUS_LINE) i, FALSE, FALSE, SYNCBUS_LINE_DISABLED, SYNC_SOURCE_LINE);
        SbaShadowSysSyncBus (slot, (SYNCBUS_LINE) i, FALSE, FALSE, SYNCBUS_LINE_DISABLED, SYNC_SOURCE_DUT);
        SbaShadowSysSyncBus (slot, (SYNCBUS_LINE) i, FALSE, FALSE, SYNCBUS_LINE_DISABLED, SYNC_SOURCE_DUT_WITH_CLOCK);
        SbaShadowSysSyncBus (slot, (SYNCBUS_LINE) i, FALSE, FALSE, SYNCBUS_LINE_DISABLED, SYNC_SOURCE_CAGE);
        WriteRegister (slot, SSBA_SYS1_BP_SEL + i, i);
    }

    return STISTATUS_OK;
}

STISTATUS SbaSyncBusInit (UINT slot)
{
    STISTATUS status = STISTATUS_ERROR;
    if (SbaIsNotSsba(slot))
        status = SbaISyncBusInit(slot);
    else if (SbaIsSba(slot))
    {
        SsbiSyncBusInit();
        status = SsbaISyncBusInit(slot);
    }
    return status;
}

BOOL SbaIsSba (UINT slot)
{
    return (SbaGetTestHeadBoard(slot) != NULL);
}

BOOL SbaIsSsba (UINT slot)
{
    return (SsbaGetTestHeadBoard(slot) != NULL);
}

BOOL SbaIsNotSsba (UINT slot)
{   // But is SBA.
    return (SsbaGetTestHeadBoard(slot) == NULL &&
            SbaGetTestHeadBoard (slot) != NULL);
}

BOOL SbaIsSbc (UINT slot)
{
    return (SbcGetTestHeadBoard(slot) != NULL);
}


BOOL SbaPowerCycled (void)
{
    STEPREG reg;
    int i;
    for (i = 0 ; i < OEM_CAGES ; i++)
    {
        UINT slot = i * OEM_TESTHEAD_SLOTS + 1;
        if (SbaIsSsba(slot))
        {
            ReadRegister(slot, SBA_CONTROL_STATUS, &reg);
            ReadRegister(slot, SBA_CONTROL_STATUS, &reg);
            if (reg == 0xDEAD)
            {
                TraceIDriver("Tester Bus Fault. Bus returns oxDEAD. Tester halted.", TH_SLOT_SSBA);
                TraceIDriver("Cycle TH power, then restart tester.", TH_SLOT_SSBA);
                return TRUE;
            }
            if ((reg & 0x0004) != 0x0004)
                return TRUE;
        }
        else if (SbaIsSba(slot))
        {
            ReadRegister(slot, SBA_CONTROL_STATUS, &reg);
            if ((reg & 0x0004) != 0x0004)
                return TRUE;
        }
    }
    return FALSE;
}

BOOL SbaDutSitePowerCycled (void)
{
    STEPREG reg;
    int i;
    for (i = 0 ; i < OEM_CAGES ; i++)
    {
        UINT slot = i * OEM_TESTHEAD_SLOTS + 1;
        if (SbaIsSsba(slot))
        {
            ReadRegister(slot, SBA_CONTROL_STATUS, &reg);
            if ((reg & 0x0080) != 0x0080)
                return TRUE;
        }
        else if (SbaIsSba(slot))
        {
            StiTestHeadBoard* testHeadBoard = SbaGetTestHeadBoard(i*OEM_TESTHEAD_SLOTS+1);
            if (testHeadBoard)
            {
                int rev = atoi(testHeadBoard->GetEEProm().GetBoardRevision());
                if (rev >= 5)
                {
                    ReadRegister(slot, SBA_CONTROL_STATUS, &reg);
                    if ((reg & 0x0080) != 0x0080)
                        return TRUE;
                }
            }
        }
    }
    return FALSE;
}

void SbaInitDutSite (void)
{
    int i;
    for (i = 0 ; i < OEM_CAGES ; i++)
    {
        UINT slot = i * OEM_TESTHEAD_SLOTS + 1;
        if (SbaIsSba (slot))
        {
            STEPREG reg = ReadSbaControlRegister (slot);
            WriteRegister (slot, SBA_CONTROL_STATUS, reg | 0x0080);
        }
    }
}

STEPREG GetTestHeadBoardId (UINT slot)
{
    STEPREG id;
    ReadRegister (slot, BOARD_ID, &id);
    return id;
}

BOOL SbaPowerUpFailed()
{
    STEPREG status;
    int i;
    BOOL failed = FALSE;
    for (i = 0 ; i < OEM_CAGES ; i++)
    {
        UINT slot = i * OEM_TESTHEAD_SLOTS + 1;
        if (SbaIsNotSsba (slot))
        {
            ReadRegister(i*OEM_TESTHEAD_SLOTS+1, SBA_CONTROL_STATUS, &status);
            failed = failed | ((status & 0x8000) >> 15);
        }
    }
    return failed;
}


struct acRef      
{   // Translate analog bus / cal bus into relay enums
    ABUS_LINE           aLine;
    CAL_BUS_LINE        cLine;
    SBA_CAL_RELAY_SET   relay1;
    SBA_CAL_RELAY_SET   relay2;
};

static acRef calReference[] =
{
    ABUS_LINE_1, CAL_FORCE_HIGH, SBA_RELAY_HI_FORCE_CAL, SBA_RELAY_HI_FORCE_ANA1,
    ABUS_LINE_1, CAL_FORCE_LOW,  SBA_RELAY_LO_FORCE_CAL, SBA_RELAY_LO_FORCE_ANA1,
    ABUS_LINE_2, CAL_SENSE_HIGH, SBA_RELAY_HI_SENSE_CAL, SBA_RELAY_HI_SENSE_ANA2,
    ABUS_LINE_2, CAL_SENSE_LOW,  SBA_RELAY_LO_SENSE_CAL, SBA_RELAY_LO_SENSE_ANA2,
    ABUS_LINE_3, CAL_FORCE_HIGH, SBA_RELAY_HI_FORCE_CAL, SBA_RELAY_HI_FORCE_ANA3,
    ABUS_LINE_4, CAL_SENSE_HIGH, SBA_RELAY_HI_SENSE_CAL, SBA_RELAY_HI_SENSE_ANA4,
};

STISTATUS SbaSetAnalogToCalRelayState (UINT slot, ABUS_LINE abusLine, CAL_BUS_LINE calLine, SBA_RELAY_STATE state)
{
    int i;
    STISTATUS status = STISTATUS_ERROR;
    UINT sbaSlot = SbaSlotForCageSlot(slot);
    for (i = 0 ; i < 6 ; i++)
        if (calReference[i].aLine == abusLine && calReference[i].cLine == calLine)
        {
            SbaSetCalBusRelay (slot, calReference[i].relay1, state);
            SbaSetCalBusRelay (slot, calReference[i].relay2, state);
            status = STISTATUS_OK;
        }
    if (status == STISTATUS_ERROR) 
        TraceIDriver ("Invalid analog bus / cal bus relay combination.", TH_SLOT_SBA);
    return status;
}


static STEPREG calBusRelayMask[SBA_RELAY_LO_SENSE_GND + 1] = 
{   // Order dependent on relay set enum.
    0x0004,     // SBA_RELAY_LO_SENSE_CAL,
    0x0008,     // SBA_RELAY_LO_FORCE_CAL,
    0x0010,     // SBA_RELAY_HI_FORCE_CAL,
    0x0020,     // SBA_RELAY_HI_SENSE_CAL,
    0x0040,     // SBA_RELAY_GUARD_CAL,
    0x0080,     // SBA_RELAY_GUARD_GND,
    0x0100,     // SBA_RELAY_LO_FORCE_ANA1,
    0x0200,     // SBA_RELAY_LO_SENSE_ANA2,
    0x0400,     // SBA_RELAY_HI_FORCE_ANA1,
    0x0800,     // SBA_RELAY_HI_SENSE_ANA2,
    0x1000,     // SBA_RELAY_LO_FORCE_ANA3,
    0x2000,     // SBA_RELAY_LO_SENSE_ANA4,
    0x4000,     // SBA_RELAY_HI_FORCE_GND,
    0x8000,     // SBA_RELAY_HI_SENSE_GND,
};

static void ShadowBoardTemperature (UINT slot, double temperature)
{
    StiSbaBoard* testHeadBoard = SbaGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowBoardTemperature (temperature);
}

static const char* calLine[6] = 
{
    "LF",
    "LS",
    "HF",
    "HS",
    "HF",
    "HS"
};

static void CalAnalogBusConnection (UINT slot, UINT abusRelay, SBA_RELAY_STATE command)
{
    if (abusRelay < 6)
    {
        ABUS_LINE line = (ABUS_LINE) abusRelay;
        if (abusRelay >= 2)
            line = (ABUS_LINE) (abusRelay - 2);
        char text[64];
        AnalogBusConnectionState connection;
        connection.channel = abusRelay;
        connection.slot    = slot;
        connection.channelType = TH_SLOT_SBA;
        sprintf (text, "Cal bus %s, Cage %d", calLine[abusRelay], CageForSlot (slot) - 1);
        connection.pinName[0] = '\0';
        strncpy (connection.pinName, text, PIN_NAME_LENGTH);
        if (command == SBA_RELAY_OPEN)
            SbaRemoveAnalogBusConnection (slot, line, connection);
        else
            SbaAddAnalogBusConnection    (slot, line, connection);
    }
}

static void ShadowCalRelay (UINT slot, SBA_CAL_RELAY_SET set, SBA_RELAY_STATE command)
{
    StiSbaBoard* testHeadBoard = SbaGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowCalRelay (set, command);
    CalAnalogBusConnection (slot, set - SBA_RELAY_LO_FORCE_ANA1, command);
}

STISTATUS SbaSetCalBusRelay (UINT slot, SBA_CAL_RELAY_SET set, SBA_RELAY_STATE command)
{
    STISTATUS status = STISTATUS_ERROR;
    slot = SbaSlotForCageSlot(slot);
    if (SbaIsSba(slot))
    {
        STEPREG mask = calBusRelayMask[set];;
        if (command == SBA_RELAY_OPEN)
            SetBits  (slot, BUS_RELAY_CONTROL, mask);
        else
            ClearBits(slot, BUS_RELAY_CONTROL, mask);
        ShadowCalRelay(slot, set, command);
        status = STISTATUS_OK;
    }
    else
    {
        char msg[128];
        sprintf (msg, "Cage %d not present for cal bus relay.", CageForSlot (slot) - 1);
        TraceIDriver(msg, TH_SLOT_SBA);
    }
    return status;
}

static STEPREG sbaDvmRelayMask[SSBA_RELAY_LS_DVM + 1] = 
{   // Order dependent on relay set enum.
    0x0001,     // SBA_RELAY_VMEASURE_DVM
    0x0002,     // SBA_RELAY_IMEASURE_DVM
};

static void ShadowDVMRelay (UINT slot, SBA_DVM_RELAY_SET set, SBA_RELAY_STATE command)
{
    StiSbaBoard* testHeadBoard = SbaGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowDVMRelay (set, command);
}

STISTATUS SbaSetDVMRelay (UINT slot, SBA_DVM_RELAY_SET set, SBA_RELAY_STATE command)
{
    STISTATUS status = STISTATUS_ERROR;
    slot = SbaSlotForCageSlot(slot);
    if (SbaIsNotSsba(slot))
    {
        STEPREG mask = sbaDvmRelayMask[set];;
        if (command == SBA_RELAY_OPEN)
            SetBits  (slot, BUS_RELAY_CONTROL, mask);
        else
            ClearBits(slot, BUS_RELAY_CONTROL, mask);
        ShadowDVMRelay(slot, set, command);
        status = STISTATUS_OK;
    }
    else
    {
        char msg[128];
        sprintf (msg, "SbaSetDVMRelay: called with non-Sba board, slot %d.", slot);
        TraceIDriver(msg, TH_SLOT_SBA);
    }
    return status;
}

static STEPREG ssbaDvmRelayMask[SSBA_RELAY_LS_DVM + 1] = 
{   // Order dependent on relay set enum.
    0x8000,     // SBA_RELAY_HIGUARD_DVM
    0x0010,     // SBA_RELAY_IMEASURE_DVM
    0x0008,     // SBA_RELAY_HS_DVM
    0x0004,     // SBA_RELAY_HF_DVM
    0x0002,     // SBA_RELAY_LF_DVM
    0x0001,     // SBA_RELAY_LS_DVM
};

static void ShadowDVMRelay (UINT slot, SSBA_DVM_RELAY_SET set, SBA_RELAY_STATE command)
{
    StiSbaBoard* testHeadBoard = SbaGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowDVMRelay (set, command);
}

STISTATUS SsbaSetDVMRelay (UINT slot, SSBA_DVM_RELAY_SET set, SBA_RELAY_STATE command)
{
    STISTATUS status = STISTATUS_ERROR;
    slot = SbaSlotForCageSlot(slot);
    if (SbaIsSsba(slot))
    {
        STEPREG mask = ssbaDvmRelayMask[set];;
        if (command == SBA_RELAY_OPEN)
            SetBits  (slot, DVM_RELAY_CONTROL, mask);
        else
            ClearBits(slot, DVM_RELAY_CONTROL, mask);
        ShadowDVMRelay(slot, set, command);
        status = STISTATUS_OK;
    }
    else
    {
        char msg[128];
        sprintf (msg, "SsbaSetDVMRelay: called with non-Ssba board, slot %d.", slot);
        TraceIDriver(msg, TH_SLOT_SBA);
    }
    return status;
}

static STEPREG analogBusRelayMask[SBA_RELAY_DUT_ANALOGOUT4 + 1] = 
{   // Order dependent on relay set enum.
    0x0400,     //    SBA_RELAY_ANALOGOUT1 = 0,
    0x0200,     //    SBA_RELAY_ANALOGOUT2,
    0x0100,     //    SBA_RELAY_ANALOGOUT3,
    0x0080,     //    SBA_RELAY_ANALOGOUT4,
    0x4000,     //    SBA_RELAY_DUT_ANALOGOUT1,
    0x2000,     //    SBA_RELAY_DUT_ANALOGOUT2,
    0x1000,     //    SBA_RELAY_DUT_ANALOGOUT3,
    0x0800,     //    SBA_RELAY_DUT_ANALOGOUT4,
};

static void AnalogBusConnection (UINT slot, UINT abusRelay, SBA_RELAY_STATE command)
{
    if (abusRelay < 8)
    {
        ABUS_LINE line = (ABUS_LINE) abusRelay;
        if (abusRelay >= 4)
            line = (ABUS_LINE) (abusRelay - 4);
        char text[64];
        int cage = CageForSlot (slot) - 1;
        AnalogBusConnectionState connection;
        connection.channel = abusRelay + 10;
        connection.slot    = slot;
        connection.channelType = TH_SLOT_SSBA;
        if (abusRelay < 4)
            sprintf (text, "Cage %d", cage);
        else
            sprintf (text, "DUT from Cage %d", cage);
        connection.pinName[0] = '\0';
        strncpy (connection.pinName, text, PIN_NAME_LENGTH);
        if (command == SBA_RELAY_OPEN)
            SbaRemoveAnalogBusConnection (slot, line, connection);
        else
            SbaAddAnalogBusConnection    (slot, line, connection);
    }
}

static void ShadowAnalogBusRelay (UINT slot, SBA_ANALOG_RELAY_SET set, SBA_RELAY_STATE command)
{
    StiSbaBoard* testHeadBoard = SbaGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowAnalogBusRelay (set, command);
    AnalogBusConnection (slot, set, command);
}

static void ShadowInterCageABusConnection (int cage, ABUS_LINE line, SBA_RELAY_STATE command)
{
    StiTesterBoard* testHeadBoard = SbbGetTestHeadBoard (SBBSLOT);
    if (testHeadBoard)
        testHeadBoard->ShadowInterCageABusConnection (cage, line, command);
}

STISTATUS SbaSetAnalogBusRelay (UINT slot, SBA_ANALOG_RELAY_SET set, SBA_RELAY_STATE command)
{
    STISTATUS status = STISTATUS_ERROR;
    slot = SbaSlotForCageSlot(slot);
    if (SbaIsSsba(slot))
    {
        STEPREG mask = analogBusRelayMask[set];;
        if (command == SBA_RELAY_OPEN)
		{
            SetBits  (slot, DVM_RELAY_CONTROL, mask);
		}
        else
		{
            ClearBits(slot, DVM_RELAY_CONTROL, mask);
		}
        ShadowAnalogBusRelay(slot, set, command);
        if (set <= SBA_RELAY_ANALOGOUT4)
            ShadowInterCageABusConnection ((slot / OEM_TESTHEAD_SLOTS), (ABUS_LINE) set, command);
        status = STISTATUS_OK;
    }
    return status;
}

void SbaAddSyncBusConnection (UINT slot, SYNCBUS_LINE line, SyncBusConnectionState& connection)
{
    StiSbaBoard*    sbaBoard = SbaGetTestHeadBoard (SbaSlotForCageSlot (slot));
    StiTesterBoard* sbbBoard = SbbGetTestHeadBoard (SBBSLOT);
    if (sbaBoard)
        sbaBoard->AddSyncBusConnection(line, connection);
    if (sbbBoard)
        sbbBoard->AddSyncBusConnection(line, connection);
}

void SbaRemoveSyncBusConnection (UINT slot, SYNCBUS_LINE line, SyncBusConnectionState& connection)
{
    StiSbaBoard*    sbaBoard = SbaGetTestHeadBoard (SbaSlotForCageSlot (slot));
    StiTesterBoard* sbbBoard = SbbGetTestHeadBoard (SBBSLOT);
    if (sbaBoard)
        sbaBoard->RemoveSyncBusConnection(line, connection);
    if (sbbBoard)
        sbbBoard->RemoveSyncBusConnection(line, connection);
}

void SbaAddAnalogBusConnection (UINT slot, ABUS_LINE line, AnalogBusConnectionState& connection)
{
    StiTesterBoard* sbbBoard = SbbGetTestHeadBoard (SBBSLOT);
    int cage = CageForSlot (slot) - 1;
    if (sbbBoard)
        sbbBoard->AddAnalogBusConnection(cage, line, connection);
}

void SbaRemoveAnalogBusConnection (UINT slot, ABUS_LINE line, AnalogBusConnectionState& connection)
{
    StiTesterBoard* sbbBoard = SbbGetTestHeadBoard (SBBSLOT);
    int cage = CageForSlot (slot) - 1;
    if (sbbBoard)
        sbbBoard->RemoveAnalogBusConnection(cage, line, connection);
}

static STEPREG analogMeasureRelayMask[SBA_RELAY_ANALOG4_IN + 1] = 
{   // Order dependent on relay set enum.
    0x0001,     //    SBA_RELAY_ANALOG1_OUT = 0,
    0x0002,     //    SBA_RELAY_ANALOG2_OUT,
    0x0004,     //    SBA_RELAY_ANALOG3_IN,
    0x0008,     //    SBA_RELAY_ANALOG4_IN,
};

static void AnalogBusMeasureConnection (UINT slot, UINT abusRelay, SBA_RELAY_STATE command)
{
    if (abusRelay < 4)
    {
        ABUS_LINE line = (ABUS_LINE) abusRelay;
        char text[64];
        AnalogBusConnectionState connection;
        connection.channel = abusRelay + 20;
        connection.slot    = slot;
        connection.channelType = TH_SLOT_SBA;
        sprintf (text, "Measure from Cage %d", CageForSlot (slot) - 1);
        connection.pinName[0] = '\0';
        strncpy (connection.pinName, text, PIN_NAME_LENGTH);
        if (command == SBA_RELAY_OPEN)
            SbaRemoveAnalogBusConnection (slot, line, connection);
        else
            SbaAddAnalogBusConnection    (slot, line, connection);
    }
}

static void ShadowAnalogBusMeasureRelay (UINT slot, SBA_ANALOG_MEASURE_RELAY_SET set, SBA_RELAY_STATE command)
{
    StiSbaBoard* testHeadBoard = SbaGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowAnalogBusMeasureRelay (set, command);
    AnalogBusMeasureConnection (slot, set, command);
}

STISTATUS SbaSetAnalogBusMeasureRelay(UINT slot, SBA_ANALOG_MEASURE_RELAY_SET set, SBA_RELAY_STATE command)
{
    STISTATUS status = STISTATUS_ERROR;
    slot = SbaSlotForCageSlot(slot);
    if (SbaIsSba(slot))
    {
        STEPREG mask = analogMeasureRelayMask[set];;
        if (command == SBA_RELAY_OPEN)
            SetBits  (slot, MEASURE_RELAY_CONTROL, mask);
        else
            ClearBits(slot, MEASURE_RELAY_CONTROL, mask);
        ShadowAnalogBusMeasureRelay(slot, set, command);
        status = STISTATUS_OK;
    }
    return status;
}

static STEPREG pmuCalRelayMask[SBA_RELAY_PMU_LO + 1] = 
{   // Order dependent on relay set enum.
    0x0020,     //    SBA_RELAY_PMU_HI = 0,
    0x0040,     //    SBA_RELAY_PMU_LO,
};

static void ShadowPmuCalRelay (UINT slot, SBA_PMU_CAL_RELAY_SET set, SBA_RELAY_STATE command)
{
    StiSbaBoard* testHeadBoard = SbaGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowPmuCalRelay (set, command);
}

STISTATUS SbaSetPmuCalRelay (UINT slot, SBA_PMU_CAL_RELAY_SET set, SBA_RELAY_STATE command)
{
    STISTATUS status = STISTATUS_ERROR;
    slot = SbaSlotForCageSlot(slot);
    if (SbaIsSsba(slot))
    {
        STEPREG mask = pmuCalRelayMask[set];;
        if (command == SBA_RELAY_OPEN)
            SetBits  (slot, DVM_RELAY_CONTROL, mask);
        else
            ClearBits(slot, DVM_RELAY_CONTROL, mask);
        ShadowPmuCalRelay(slot, set, command);
        status = STISTATUS_OK;
    }
    return status;
}

static STEPREG kelvinRelayMask[SBA_KELVIN_LO + 1] = 
{   // Order dependent on relay set enum.
    0x0002,     //    SBA_KELVIN_HI = 0,
    0x0001,     //    SBA_KELVIN_LO,
};

static void ShadowKelvinRelay (UINT slot, SBA_KELVIN_SET set, SBA_RELAY_STATE command)
{
    StiSbaBoard* testHeadBoard = SbaGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowKelvinRelay (set, command);
}

STISTATUS SbaSetKelvinRelay (UINT slot, SBA_KELVIN_SET set, SBA_RELAY_STATE command)
{
    STISTATUS status = STISTATUS_ERROR;
    slot = SbaSlotForCageSlot(slot);
    if (SbaIsSsba(slot))
    {
        STEPREG mask = kelvinRelayMask[set];;
        if (command == SBA_RELAY_OPEN)
            SetBits  (slot, BUS_RELAY_CONTROL, mask);
        else
            ClearBits(slot, BUS_RELAY_CONTROL, mask);
        ShadowKelvinRelay(slot, set, command);
        status = STISTATUS_OK;
    }
    return status;
}

static void ShadowDVMConnection (SBA_DVM_CONNECTION mode, UINT slot)
{
    StiTesterBoard* board = SbbGetTestHeadBoard(SBBSLOT);
    SINGLE_CAGE cage = CageForSlot(slot);
    if (board)
        board->ShadowDVMConnection (mode, cage);
}

static void ShadowDVMRemote (BOOL remote)
{
    StiTesterBoard* board = SbbGetTestHeadBoard(SBBSLOT);
    if (board)
        board->ShadowDVMRemote (remote);
}

STISTATUS SbaDisconnectDVM ()
{
    for (int i = CAGE_1 ; i <= CAGE_4 ; i ++)
    {
        UINT slot = SbaSlotFromCage((SINGLE_CAGE) i);
        if (SbaIsSba(slot))
        {
            SbaSetCalBusRelay (slot, SBA_RELAY_LO_FORCE_CAL, SBA_RELAY_OPEN);
            SbaSetCalBusRelay (slot, SBA_RELAY_HI_FORCE_CAL, SBA_RELAY_OPEN);
            if (SbaIsSsba(slot))
            {
                SsbaSetDVMRelay(slot, SSBA_RELAY_HF_DVM,       SBA_RELAY_OPEN); 
                SsbaSetDVMRelay(slot, SSBA_RELAY_LF_DVM,       SBA_RELAY_OPEN); 
                SsbaSetDVMRelay(slot, SSBA_RELAY_IMEASURE_DVM, SBA_RELAY_OPEN); 
            }
            else
            {
                SbaSetDVMRelay (slot, SBA_RELAY_VMEASURE_DVM, SBA_RELAY_OPEN); 
                SbaSetDVMRelay (slot, SBA_RELAY_IMEASURE_DVM, SBA_RELAY_OPEN); 
            }
            ShadowDVMConnection (SBA_DVM_DISCONNECTED, slot);
        }
    }
    return STISTATUS_OK;
}

STISTATUS SbaConnectDVMVoltage (UINT slot)
{
    STISTATUS status = STISTATUS_ERROR;
    SbaDisconnectDVM ();
    slot = SbaSlotForCageSlot(slot);
    if (SbaIsSba(slot))
    {
        SbaSetCalBusRelay (slot, SBA_RELAY_LO_FORCE_CAL, SBA_RELAY_CLOSE);
        SbaSetCalBusRelay (slot, SBA_RELAY_HI_FORCE_CAL, SBA_RELAY_CLOSE);
        if (SbaIsSsba(slot))
        {
            SsbaSetDVMRelay(slot, SSBA_RELAY_HF_DVM, SBA_RELAY_CLOSE); 
            SsbaSetDVMRelay(slot, SSBA_RELAY_LF_DVM, SBA_RELAY_CLOSE); 
        }
        else
            SbaSetDVMRelay (slot, SBA_RELAY_VMEASURE_DVM, SBA_RELAY_CLOSE); 
        ShadowDVMConnection (SBA_DVM_CONN_VOLTAGE, slot);
        status = STISTATUS_OK;
    }
    else
    {
        char msg[128];
        sprintf (msg, "Cage %d not present for connect DVM Voltage.", CageForSlot (slot) - 1);
        TraceIDriver(msg, TH_SLOT_SBA);
    }
    return status;
}

STISTATUS SbaConnectDVMCurrent (UINT slot)
{
    STISTATUS status = STISTATUS_ERROR;
    SbaDisconnectDVM ();
    slot = SbaSlotForCageSlot(slot);
    if (SbaIsSba(slot))
    {
        SbaSetCalBusRelay (slot, SBA_RELAY_LO_FORCE_CAL, SBA_RELAY_CLOSE);
        SbaSetCalBusRelay (slot, SBA_RELAY_HI_FORCE_CAL, SBA_RELAY_CLOSE);
        if (SbaIsSsba(slot))
        {
            SsbaSetDVMRelay(slot, SSBA_RELAY_IMEASURE_DVM, SBA_RELAY_CLOSE); 
            SsbaSetDVMRelay(slot, SSBA_RELAY_LF_DVM,       SBA_RELAY_CLOSE); 
        }
        else
            SbaSetDVMRelay (slot, SBA_RELAY_IMEASURE_DVM, SBA_RELAY_CLOSE); 
        ShadowDVMConnection (SBA_DVM_CONN_CURRENT, slot);
        status = STISTATUS_OK;
    }
    else
    {
        char msg[128];
        sprintf (msg, "Cage %d not present for connect DVM Current.", CageForSlot (slot) - 1);
        TraceIDriver(msg, TH_SLOT_SBA);
    }
    return status;
}

static SBA_ANALOG_RELAY_SET sysRelays[ABUS_LINE_4 + 1] =
{
    SBA_RELAY_ANALOGOUT1,
    SBA_RELAY_ANALOGOUT2,
    SBA_RELAY_ANALOGOUT3,
    SBA_RELAY_ANALOGOUT4
};

STISTATUS SbaDisconnectSysAnalog (ABUS_LINE line)
{
    for (int i = CAGE_1 ; i <= CAGE_4 ; i ++)
    {
        UINT slot = SbaSlotFromCage((SINGLE_CAGE) i);
        if (SbaIsSsba(slot))
        {
            SbaSetAnalogBusRelay (slot, sysRelays[line], SBA_RELAY_OPEN);
        }
    }
    return STISTATUS_OK;
}

STISTATUS SbaDisconnectSysAnalog (MULTI_CAGE cage, ABUS_LINE line)
{
    UINT mask = 0x0001;
    for (int i = CAGE_1 ; i <= CAGE_4 ; i ++)
    {
        if (cage & mask)
        {
            UINT slot = SbaSlotFromCage((SINGLE_CAGE) i);
            if (SbaIsSsba(slot))
            {
                SbaSetAnalogBusRelay (slot, sysRelays[line], SBA_RELAY_OPEN);
            }
        }
        mask <<= 1;
    }
    return STISTATUS_OK;
}

STISTATUS SbaConnectSysAnalog (MULTI_CAGE cage, ABUS_LINE line)
{
    STISTATUS status = STISTATUS_ERROR;
    UINT mask = 0x0001;
    for (int i = CAGE_1 ; i <= CAGE_4 ; i ++)
    {
        if (cage & mask)
        {
            UINT slot = SbaSlotFromCage((SINGLE_CAGE) i);
            if (SbaIsSsba(slot))
            {
                SbaSetAnalogBusRelay (slot, sysRelays[line], SBA_RELAY_CLOSE);
                status = STISTATUS_OK;
            }
            else if (SbaIsSba(slot))
            {
                char msg[128];
                sprintf (msg, "Inter cage (sys) Analog connections not available on cage %d (step bus 1)", i - 1);
                TraceIDriver(msg, TH_SLOT_SBA);
            }
            else
            {
                char msg[128];
                sprintf (msg, "Cage %d does not exist for inter cage (sys) analog connections", i - 1);
                TraceIDriver(msg, TH_SLOT_SBA);
            }
        }
        mask <<= 1;
    }
    return status;
}

// Closes analog bus relay on CXE BaseBoard thus connecting SBC(RF16) to analog bus.
// Refer to SSBI functional specification:
// \\ww-fileserver/public/ENG/Projects_Systems/Enhanced_StepBus_II/SSBI/Doc/924H0035-00_SSBIspec.doc
// This function has nothing to do with SSBA, let alone SBA. The only reason it's here is that current IDrivers
// architecture has no dedicated place for baseboard drivers.
STISTATUS SbaConnectRF16Analog( ABUS_LINE line )
{
    if ( line < 0  ||  line > 3 )
        return STISTATUS_ERROR;

    STEPREG reg = 0,
            mask = 1 << line;

    if ( SsbaDetectEXBaseBoard(SbaSlotFromCage(CAGE_1)) )
    {
        ReadSsbiRegister( SSBI_CXE_RLY1, &reg );

        if ( reg & mask )   // bit is set - relay is open
        {
            WriteSsbiRegister( SSBI_CXE_RLY1, reg & (~mask) ); // reset the bit to close the relay
            ReadSsbiRegister( SSBI_CXE_RLY1, &reg );
    
            if ( reg & mask )   // bit is set - relay is still open
                return STISTATUS_ERROR;
        }
    }

    return STISTATUS_OK;
}

// Opposite to SbaConnectRF16Analog (see its description).
STISTATUS SbaDisconnectRF16Analog( ABUS_LINE line )
{
    if ( line < 0  ||  line > 3 )
        return STISTATUS_ERROR;

    STEPREG reg = 0,
            mask = 1 << line;

    if ( SsbaDetectEXBaseBoard(SbaSlotFromCage(CAGE_1)) )
    {
        ReadSsbiRegister( SSBI_CXE_RLY1, &reg );

        if ( !(reg & mask) )    // bit is reset - relay is closed
        {
            WriteSsbiRegister( SSBI_CXE_RLY1, reg | mask ); // set the bit to open the relay
            ReadSsbiRegister( SSBI_CXE_RLY1, &reg );
    
            if ( !(reg & mask) )    // bit is reset - relay is still closed
                return STISTATUS_ERROR;
        }
    }

    return STISTATUS_OK;
}

static SBA_ANALOG_RELAY_SET dutRelays[ABUS_LINE_4 + 1] =
{
    SBA_RELAY_DUT_ANALOGOUT1,
    SBA_RELAY_DUT_ANALOGOUT2,
    SBA_RELAY_DUT_ANALOGOUT3,
    SBA_RELAY_DUT_ANALOGOUT4
};

STISTATUS SbaDisconnectDutAnalog (ABUS_LINE line)
{
    for (int i = CAGE_1 ; i <= CAGE_4 ; i ++)
    {
        UINT slot = SbaSlotFromCage((SINGLE_CAGE) i);
        if (SbaIsSsba(slot))
        {
            SbaSetAnalogBusRelay (slot, dutRelays[line], SBA_RELAY_OPEN);
        }
    }
    return STISTATUS_OK;
}

STISTATUS SbaConnectDutAnalog (MULTI_CAGE cages, ABUS_LINE line)
{
    STISTATUS status = STISTATUS_ERROR;
    UINT mask = 0x0001;
    for (int i = CAGE_1 ; i <= CAGE_4 ; i ++)
    {
        if (cages & mask)
        {
            UINT slot = SbaSlotFromCage((SINGLE_CAGE) i);
            if (SbaIsSsba(slot))
            {
                SbaSetAnalogBusRelay (slot, dutRelays[line], SBA_RELAY_CLOSE);
                status = STISTATUS_OK;
            }
            else if (SbaIsSba(slot))
            {
                char msg[128];
                sprintf (msg, "Analog Dut connections not available on cage %d (step bus 1)", i - 1);
                TraceIDriver(msg, TH_SLOT_SBA);
            }
            else
            {
                char msg[128];
                sprintf (msg, "Cage %d does not exist for analog dut connections", i - 1);
                TraceIDriver(msg, TH_SLOT_SBA);
            }
        }
        mask <<= 1;
    }
    return status;
}

STISTATUS SbaDisconnectDutAnalog (MULTI_CAGE cages, ABUS_LINE line)
{
    STISTATUS status = STISTATUS_OK;
    UINT mask = 0x0001;
    for (int i = CAGE_1 ; i <= CAGE_4 ; i ++)
    {
        if (cages & mask)
        {
            UINT slot = SbaSlotFromCage((SINGLE_CAGE) i);
            if (SbaIsSsba(slot))
            {
                SbaSetAnalogBusRelay (slot, dutRelays[line], SBA_RELAY_OPEN);
                status = STISTATUS_OK;
            }
        }
        mask <<= 1;
    }
    return status;
}


static const char * PowerPerformance (int index, double expected, double powerLevel)
{
    static char message[512];
    int performance;
    double delta;
    if (powerLevel > expected)
        delta = powerLevel - expected;
    else
        delta = expected - powerLevel;
    // prevent division by 0
    if (expected == 0.0)
        performance = 0;
    else
        performance = (int) ((delta / expected) * 100.0);
    performance = abs(performance);

    sprintf (message, LoadIDriverString(IDS_POWERPERFORMANCE), LoadIDriverString(IDS_SUPPLIES + index),
                   powerLevel, performance);
    return message;
}

double SbaPowerSupplyLevel (UINT slot, POWER_SUPPLY powerSupply)
{
    MeasureSelect* xlate = MeasureXlat;
    STEPREG powerRead;
    int i;

    slot = SbaSlotForCageSlot(slot);
    for (i = 0 ; i < POWER_SUPPLY_P48V && xlate->supply != powerSupply ; i++)
        xlate++;
    WriteRegister(slot, MEASURE_SELECT, xlate->selectBits);
    WaituSec(xlate->us_delay);  // Wait for attenuator to settle
    STEPREG reg = ReadSbaControlRegister (slot);
    WriteRegister   (slot, SBA_CONTROL_STATUS, reg | 0x4000);
    WaitWithSlotWrite(5, slot);
    ReadRegister (slot, ADC, &powerRead);

    double powerLevel = (short) powerRead * xlate->gain;
    const char * message = PowerPerformance (i, xlate->expected, powerLevel);
    TracePower (message);
    return powerLevel;
}

BOOL SbaIsDutSiteOff ()
{
    STEPREG status;
    BOOL result = FALSE;
    int i;
    for (i = 0 ; i < OEM_CAGES ; i++)
    {
        UINT slot = i * OEM_TESTHEAD_SLOTS + 1;
        if (SbaIsSba(slot))
        {
            ReadRegister (slot, SBA_CONTROL_STATUS, &status);
            result = result | (status & DUT_SITE_OFF);
        }
    }
    return result;
}

BOOL SbaIsPowerFault ()
{
    STEPREG status;
    BOOL result = FALSE;
    int i;
    for (i = 0 ; i < OEM_CAGES ; i++)
    {
        UINT slot = i * OEM_TESTHEAD_SLOTS + 1;
        if (SbaIsSba(slot))
        {
            ReadRegister (slot, SBA_CONTROL_STATUS, &status);
            result = result | (status & POWER_FAULT);
        }
    }
    return result;
}

BOOL SbaIsExternalReferencePresent ()
{
    BOOL status = TRUE;
    if (SbaIsNotSsba (SBASLOT))
    {
        STEPREG reg;
        ReadRegister (SBASLOT, SBA_CONTROL_STATUS, &reg);
        status = reg & EXTERNAL_REFERENCE;
    }
    return status;
}
//  this should be in StepBusIO and use shadows???

ULONG SsbiSetBits(UINT offset, STEPREG data)
{
    STEPREG shadowReg(0);
    ReadSsbiRegister(offset, &shadowReg);
    shadowReg |= data;
    WriteSsbiRegister(offset, shadowReg);
    return 0;
}

ULONG SsbiClearBits(UINT offset, STEPREG data)
{
    STEPREG shadowReg(0);
    data = ~ data;
    ReadSsbiRegister(offset, &shadowReg);
    shadowReg &= data;
    WriteSsbiRegister(offset, shadowReg);
    return 0;
}

STISTATUS SbaSsbiSysSyncBusMasterEnable (UINT slot, SYNCBUS_LINE sysLine, SBA_SYNC_SOURCE source)
{   // SSba only
    // SSBI becomes master of the System Sync Bus Line
    //  SBA_SYNC_SOURCE can be either SBA_SS_CPU or SBA_SS_TRIGGER
// do we have to disable the SSBA System Sync Bus Masters here?????

    slot = SbaSlotForCageSlot(slot);
    if (SbaIsNotSsba(slot))
        STISTATUS status = STISTATUS_ERROR; 
    
    STEPREG bitMask = 1;
    bitMask <<= sysLine;

    // need a SsbiSetBits routine with shadow!!!!
    SsbiSetBits(SSBI_SYN_DIR, bitMask);
    SsbiSetBits(SSBI_SYN_CTRL, bitMask);
    bitMask = 0x0100;
    bitMask <<= sysLine;
    // need a SsbiClearBits routine with shadow!!!!
    SsbiClearBits(SSBI_SYN_CTRL, bitMask);
    bitMask = 1;
    bitMask <<= sysLine;
    if (source == SBA_SS_CPU)
        SsbiClearBits(SSBI_SYN_DRV_SEL, bitMask);       
    else if (source == SBA_SS_TRIGGER)
        SsbiSetBits(SSBI_SYN_DRV_SEL, bitMask);     
    SbaShadowSysSyncBus (slot, sysLine, TRUE, FALSE, SYNCBUS_LINE_DISABLED, SYNC_SOURCE_SSBI);
    return STISTATUS_OK;
}

STISTATUS SbaSsbiSysSyncBusMasterDisable (UINT slot, SYNCBUS_LINE sysLine)
{   // SSba only

    // SSBI disables being the master of the System Sync Bus Line
    // disables both Drive & Receive  use SlaveEnable 
    slot = SbaSlotForCageSlot(slot);
    if (SbaIsNotSsba(slot))
        STISTATUS status = STISTATUS_ERROR;
    
    STEPREG bitMask = 0x0101;
    bitMask <<= sysLine;
    SsbiClearBits(SSBI_SYN_CTRL, bitMask);
    bitMask = 1;
    bitMask <<= sysLine;
    SsbiClearBits(SSBI_SYN_DIR, bitMask);
    SbaShadowSysSyncBus (slot, sysLine, FALSE, FALSE, SYNCBUS_LINE_DISABLED, SYNC_SOURCE_SSBI);
    return STISTATUS_OK;
}

STISTATUS SbaSsbiSysSyncBusSlaveEnable (UINT slot, SYNCBUS_LINE sysLine)
{   // SSba only
    // SSBI becomes a slave of the System Sync Bus Line
    slot = SbaSlotForCageSlot(slot);
    if (SbaIsNotSsba(slot))
        STISTATUS status = STISTATUS_ERROR;

    STEPREG bitMask = 1;
    bitMask <<= sysLine;
    SsbiClearBits(SSBI_SYN_DIR, bitMask);
    SsbiClearBits(SSBI_SYN_CTRL, bitMask);
    bitMask = 0x0100;
    bitMask <<= sysLine;
    SsbiSetBits(SSBI_SYN_CTRL, bitMask);
    SbaShadowSysSyncBus (slot, sysLine, FALSE, FALSE, SYNCBUS_LINE_DISABLED, SYNC_SOURCE_SSBI);
    return STISTATUS_OK;
}


STISTATUS SbaSysSyncBusMasterEnable (UINT slot, SYNCBUS_LINE sysLine, SYNCBUS_LINE bpLine)
{   // SSba only
    // SSBA becomes master of the System Sync Bus Line
    // Routing the 1 of 8 BP Sync Bus Lines to any 1 of 8 System Sync Bus Lines
    
    // do we have to disable the SSBA System Sync Bus Masters here?????
    // The Receive Enable in the SSBA_SYS_SYN_CTRL is not cleared
    // use MasterDisable to disable both Drive & Receive
    slot = SbaSlotForCageSlot(slot);
    if (SbaIsNotSsba(slot))
        STISTATUS status = STISTATUS_ERROR;

    STEPREG bitMask = 1;
    bitMask <<= sysLine;
    SetBits(slot, SSBA_SYS_SYN_DIR, bitMask);  // Drive line out of SSBA board
    SetBits(slot, SSBA_SYS_SYN_CTRL, bitMask); // Drive line out of FPGA
//  bitMask = 0x0100;
 //   bitMask <<= sysLine;
 //   ClearBits(slot, SSBA_SYS_SYN_CTRL, bitMask);
    WriteRegister(slot, SSBA_SYS1_BP_SEL + sysLine , bpLine); 
    bitMask = 1;
    bitMask <<= sysLine;
    ClearBits(slot, SSBA_SYS_SYN_SEL, bitMask);
    SbaShadowSysSyncBus (slot, sysLine, TRUE, FALSE, bpLine, SYNC_SOURCE_LINE);
    return STISTATUS_OK;
}

STISTATUS SbaSysSyncBusMasterDisable (UINT slot, SYNCBUS_LINE sysLine)
{   // SSba only
    // SSBA disables being the master of the System Sync Bus Line
    // disables both Drive & Receive  
    STEPREG bitMask = 0x0101;
    bitMask <<= sysLine;
    ClearBits(slot, SSBA_SYS_SYN_CTRL, bitMask);  // Disable Drive & Receive of FPGA
    bitMask = 1;
    bitMask <<= sysLine;
    ClearBits(slot, SSBA_SYS_SYN_DIR, bitMask); // Disable Drive & Receive of Board
    SbaShadowSysSyncBus (slot, sysLine, FALSE, FALSE, SYNCBUS_LINE_DISABLED, SYNC_SOURCE_LINE);
    SbaShadowSysSyncBus (slot, sysLine, FALSE, FALSE, SYNCBUS_LINE_DISABLED, SYNC_SOURCE_CAGE);
    SbaShadowSyncBus    (slot, sysLine,  TRUE, FALSE, 0);
    return STISTATUS_OK;
}
STISTATUS SbaDutSiteSysSyncBusMasterEnable (UINT slot, SYNCBUS_LINE sysLine, SBA_DUT_RECEIVE_MODE mode)
{   // SSba only
    // SSBA DUT Site becomes master of the System Sync Bus Line
    // Routing the DUT site to any 1 of 8 System Sync Bus Lines

    // do we have to disable the SSBA System Sync Bus Masters here?????

    slot = SbaSlotForCageSlot(slot);
    if (SbaIsNotSsba(slot))
        STISTATUS status = STISTATUS_ERROR;
    STEPREG bitMask = 1;
    bitMask <<= sysLine;
    SetBits(slot, SSBA_SYS_SYN_DIR, bitMask); // Drive line out of SSBA Board
    SetBits(slot, SSBA_SYS_SYN_CTRL, bitMask); // Drive line out of FPGA
    //bitMask = 0x0100;
    //bitMask <<= sysLine;
    //ClearBits(slot, SSBA_SYS_SYN_CTRL, bitMask);
    //WriteRegister(slot, SSBA_SYS1_BP_SEL + sysLine , 0); 
    bitMask = 1;
    bitMask <<= sysLine;
    SetBits(slot, SSBA_SYS_SYN_SEL, bitMask); //Select DUT Site 
    if (mode == SBA_DUT_TRIGGER_ONLY)
    {
        bitMask = 0x40;
        SbaShadowSysSyncBus (slot, sysLine,  TRUE, FALSE, SYNCBUS_LINE_DISABLED, SYNC_SOURCE_DUT);
        SbaShadowSysSyncBus (slot, sysLine, FALSE, FALSE, SYNCBUS_LINE_DISABLED, SYNC_SOURCE_DUT_WITH_CLOCK);
    }
    else if (mode == SBA_DUT_TRIGGER_CLK)
    {
        SbaShadowSysSyncBus (slot, sysLine, FALSE, FALSE, SYNCBUS_LINE_DISABLED, SYNC_SOURCE_DUT);
        SbaShadowSysSyncBus (slot, sysLine,  TRUE, FALSE, SYNCBUS_LINE_DISABLED, SYNC_SOURCE_DUT_WITH_CLOCK);
        bitMask = 0x0;
    }
    bitMask = bitMask | (sysLine << 2) | 0x20;
    WriteRegister(BackPlaneSlotForCageSlot(slot),DUT_SYN_CTRL,bitMask);
    return STISTATUS_OK;
}
STISTATUS SbaDutSiteSysSyncBusMasterDisable (UINT slot, SYNCBUS_LINE sysLine)
{   // SSba only
    // DUT site disables being the master of the System Sync Bus Line
    // disables Drive   use SlaveEnable
    STEPREG bitMask = 0x0001;
    bitMask <<= sysLine;
    ClearBits(slot, SSBA_SYS_SYN_CTRL, bitMask); // Disable Drive & Receive of FPGA

    bitMask = 1;
    bitMask <<= sysLine;
    ClearBits(slot, SSBA_SYS_SYN_DIR, bitMask); // Disable Drive & Receive of SSBA Board
    
    bitMask = 1;
    bitMask <<= sysLine;
    ClearBits(slot, SSBA_SYS_SYN_SEL, bitMask);

    WriteRegister(BackPlaneSlotForCageSlot(slot),DUT_SYN_CTRL,0x0);
    SbaShadowSysSyncBus (slot, sysLine, FALSE, FALSE, SYNCBUS_LINE_DISABLED, SYNC_SOURCE_DUT);
    SbaShadowSysSyncBus (slot, sysLine, FALSE, FALSE, SYNCBUS_LINE_DISABLED, SYNC_SOURCE_DUT_WITH_CLOCK);

    return STISTATUS_OK;
}

STISTATUS SbaDutSiteSysSyncBusSlaveEnable (UINT slot, SYNCBUS_LINE sysLine)
{   // SSba Only
    // Dut site becomes slave of the System Sync Bus Line
    // Makes a connection from System Sync Bus Lines to Dut site
    // System SyncBus Drives Dut site line
    
    
    //STEPREG bitMask = 1;
//  bitMask <<= sysLine;
//  ClearBits(slot, SSBA_SYS_SYN_CTRL, bitMask); 
    STEPREG bitMask = 1;
    bitMask <<= sysLine;
    ClearBits(slot, SSBA_SYS_SYN_DIR, bitMask); // Enable Receive of line into SSBA Board
    bitMask = 0x0100;
    bitMask <<= sysLine;
    SetBits(slot, SSBA_SYS_SYN_CTRL, bitMask);// Enable Receive of line into FPGA
    
    bitMask = sysLine << 2;
    bitMask = bitMask | 0x3;
    WriteRegister(BackPlaneSlotForCageSlot(slot),DUT_SYN_CTRL,bitMask);
    SbaShadowSysSyncBus (slot, sysLine, FALSE, TRUE, SYNCBUS_LINE_DISABLED, SYNC_SOURCE_DUT);
    return STISTATUS_OK;
}

static STISTATUS SbaISyncBusMasterEnable (UINT slot, SYNCBUS_LINE line, SBA_SYNC_SOURCE source)
{   // Sba
    STEPREG bitMask = 1;
    bitMask <<= line;
    SetBits(slot, SYNCBUS_LVDS_DRIVE, bitMask);
    SetBits(slot, SYNCBUS_CONTROL, bitMask);
    bitMask = 0x0100;
    bitMask <<= line;
    ClearBits(slot, SYNCBUS_CONTROL, bitMask);

    bitMask = source;
    bitMask <<= (line * 2);
    STEPREG driveSource = GetShadowedRegister(slot, SYNCBUS_DRIVE_SELECT);
    driveSource &= ~(3 << (line *2));
    driveSource |= bitMask;
    WriteRegister(slot, SYNCBUS_DRIVE_SELECT, driveSource);
    return STISTATUS_OK;
}

static STISTATUS SsbaISyncBusMasterEnable (UINT slot, SYNCBUS_LINE line)
{   // SSba
    STEPREG bitMask = 1;
    bitMask <<= line;
    SetBits(slot, SSBA_BP_SYN_DIR, bitMask);
    SetBits(slot, SSBA_BP_SYN_CTRL, bitMask);

 //   bitMask = 0x0100;
  //  bitMask <<= line;
 //   ClearBits(slot, SSBA_BP_SYN_CTRL, bitMask);

    // enable FPGA Receive of BP syncBus line for case
    // where driving same line to sys SyncBus

    bitMask = 0x0100;
    bitMask <<= line;
    //SetBits(slot, SSBA_BP_SYN_CTRL, bitMask); //Receive line onto FPGA
    ClearBits(slot, SSBA_BP_SYN_CTRL, bitMask); //Receive line onto FPGA

//    bitMask = source;
//    bitMask <<= (line * 2);
//    STEPREG driveSource = GetShadowedRegister(slot, SYNCBUS_DRIVE_SELECT);
//    driveSource &= ~(3 << (line *2));
//    driveSource |= bitMask;
//    WriteRegister(slot, SYNCBUS_DRIVE_SELECT, driveSource);
    return STISTATUS_OK; 
}
 
STISTATUS SbaSyncBusMasterEnable (UINT slot, SYNCBUS_LINE line, SBA_SYNC_SOURCE source)
{   // Ssba and Sba
    STISTATUS status = STISTATUS_ERROR;
    slot = SbaSlotForCageSlot(slot);
    if (SbaIsNotSsba(slot))
        status = SbaISyncBusMasterEnable(slot, line, source);
    else if (SbaIsSba(slot))
        status = SsbaISyncBusMasterEnable(slot, line);
    SbaShadowSyncBus (slot, line, TRUE, FALSE, 0);
    return status;
}

static STISTATUS SbaISyncBusMasterDisable (UINT slot, SYNCBUS_LINE line)
{   // SSba
    STEPREG bitMask = 0x0101;
    bitMask <<= line;
    ClearBits(slot, SYNCBUS_CONTROL, bitMask);
    bitMask = 1;
    bitMask <<= line;
    ClearBits(slot, SYNCBUS_LVDS_DRIVE, bitMask);
    return STISTATUS_OK;
}

static STISTATUS SsbaISyncBusMasterDisable (UINT slot, SYNCBUS_LINE line)
{   // Sba
    STEPREG bitMask = 0x0101;
    bitMask <<= line;
    ClearBits(slot, SSBA_BP_SYN_CTRL, bitMask);
    bitMask = 1;
    bitMask <<= line;
    ClearBits(slot, SSBA_BP_SYN_DIR, bitMask);
    return STISTATUS_OK;
}

STISTATUS SbaSyncBusMasterDisable (UINT slot, SYNCBUS_LINE line)
{   // SSba and Sba
    STISTATUS status = STISTATUS_ERROR;
    slot = SbaSlotForCageSlot(slot);
    if (SbaIsNotSsba(slot))
        status = SbaISyncBusMasterDisable(slot, line);
    else if (SbaIsSba(slot))
        status = SsbaISyncBusMasterDisable(slot, line);
    SbaShadowSyncBus (slot, line, FALSE, FALSE, 0);
    return status;
}
STISTATUS SbaSysSyncBusSlaveEnable (UINT slot, SYNCBUS_LINE sysLine)
{   // SSba Only
    // SSBA becomes slave of the System Sync Bus Line
    // Makes a  1 to 1 connection System Sync Bus Lines to BP Sync Bus Lines
    // Does not disable Drive of syncbus line out of FPGA

    slot = SbaSlotForCageSlot(slot);
    if (SbaIsNotSsba(slot))
        STISTATUS status = STISTATUS_ERROR;

    //STEPREG bitMask = 1;
    //bitMask <<= sysLine;
    //ClearBits(slot, SSBA_SYS_SYN_CTRL, bitMask);
    STEPREG bitMask = 1;
    bitMask <<= sysLine;
    ClearBits(slot, SSBA_SYS_SYN_DIR, bitMask); // Receive line onto SSBA Board
    ClearBits(slot, SSBA_SYS_SYN_CTRL, bitMask); //Drive line onto FPGA 
    
    bitMask = 0x0100;
    bitMask <<= sysLine;
    SetBits(slot, SSBA_SYS_SYN_CTRL, bitMask); //Receive line onto FPGA
    SbaShadowSysSyncBus (slot, sysLine, FALSE,  TRUE, SYNCBUS_LINE_DISABLED, SYNC_SOURCE_CAGE);
    SbaShadowSyncBus    (slot, sysLine,  TRUE, FALSE, 1);
    
    return STISTATUS_OK;
}

static STISTATUS SbaISyncBusSlaveEnable (UINT slot, SYNCBUS_LINE line)
{   // Sba
    STEPREG bitMask = 1;
    bitMask <<= line;
    ClearBits(slot, SYNCBUS_CONTROL, bitMask);
    bitMask = 1;
    bitMask <<= line;
    ClearBits(slot, SYNCBUS_LVDS_DRIVE, bitMask);
    bitMask = 0x0100;
    bitMask <<= line;
    SetBits(slot, SYNCBUS_CONTROL, bitMask);
    return STISTATUS_OK;
}

static STISTATUS SsbaISyncBusSlaveEnable (UINT slot, SYNCBUS_LINE line)
{   // SSba
    STEPREG bitMask = 1;
    bitMask <<= line;
    ClearBits(slot, SSBA_BP_SYN_CTRL, bitMask);
    bitMask = 1;
    bitMask <<= line;
    ClearBits(slot, SSBA_BP_SYN_DIR, bitMask);
    bitMask = 0x0100;
    bitMask <<= line;
    SetBits(slot, SSBA_BP_SYN_CTRL, bitMask);
    return STISTATUS_OK;
}

STISTATUS SbaSyncBusSlaveEnable (UINT slot, SYNCBUS_LINE line)
{   // SSba and Sba
    STISTATUS status = STISTATUS_ERROR;
    slot = SbaSlotForCageSlot(slot);
    if (SbaIsNotSsba(slot))
        status = SbaISyncBusSlaveEnable(slot, line);
    else if (SbaIsSba(slot))
        status = SsbaISyncBusSlaveEnable(slot, line);
    SbaShadowSyncBus (slot, line, FALSE, TRUE, 0);
    return status;
}

static STISTATUS SbaISyncBusCPUTrigger (UINT slot, SYNCBUS_LINE line)
{   // Sba
    STEPREG bitMask = 1;
    bitMask <<= line;
    WriteRegister(slot, SYNCBUS_CPU_TRIGGER, bitMask);
    WriteRegister(slot, SYNCBUS_CPU_TRIGGER, 0);
    return STISTATUS_OK;
}

static STISTATUS SsbaISyncBusCPUTrigger (UINT slot, SYNCBUS_LINE line)
{   // SSba
    STEPREG bitMask = 1;
    bitMask <<= line;
    if (IsSeqRecording())
    {
        SeqSetExternalTrigger(line);
    }
    else
    {
        WriteSsbiRegister(SSBI_SYN_TRG, bitMask);
        WriteSsbiRegister(SSBI_SYN_TRG, 0);
    }
    return STISTATUS_OK;
}

STISTATUS SbaSyncBusCPUTrigger (UINT slot, SYNCBUS_LINE line)
{   // SSba and Sba
    STISTATUS status = STISTATUS_ERROR;
    slot = SbaSlotForCageSlot(slot);
    if (SbaIsNotSsba(slot))
        status = SbaISyncBusCPUTrigger (slot, line);
    else if (SbaIsSba(slot))
        status = SsbaISyncBusCPUTrigger (slot, line);

    WaituSec(10);       // SPR 99618
    return status;
}

BOOL SbaIIsSyncBusTriggered (UINT slot,SYNCBUS_LINE line)
{   // Sba only
    slot = SbaSlotForCageSlot(slot);
    STEPREG bitMask = 1;
    bitMask <<= line;
    STEPREG  trigReg;
    ReadRegister(slot, SYNCBUS_TRIGGER_DETECT, &trigReg);
    return ((bitMask & trigReg) == bitMask);
}
BOOL SsbaIIsSyncBusTriggered (UINT slot,SYNCBUS_LINE line)
{   // Ssba 
    STEPREG bitMask = 1;
    bitMask <<= line;
    STEPREG  trigReg;
    ReadSsbiRegister(SSBI_SYN_TRG_DET, &trigReg);
    return ((bitMask & trigReg) == bitMask);
}

BOOL SbaIsSyncBusTriggered (UINT slot,SYNCBUS_LINE line)
{   // SSba and Sba
    BOOL status = false;
    slot = SbaSlotForCageSlot(slot);
    if (SbaIsNotSsba(slot))
        status = SbaIIsSyncBusTriggered (slot, line);
    else if (SbaIsSba(slot))
        status = SsbaIIsSyncBusTriggered (slot, line);
    return status;
}

STISTATUS SbaIResetSyncBusTriggerDetect (UINT slot,SYNCBUS_LINE line)
{   // Sba only
    slot = SbaSlotForCageSlot(slot);
    STEPREG bitMask = 1;
    bitMask <<= line;
    WriteRegister(slot, SYNCBUS_TRIGGER_DETECT, bitMask);
    WriteRegister(slot, SYNCBUS_TRIGGER_DETECT, 0);
    return STISTATUS_OK;
}

STISTATUS SsbaIResetSyncBusTriggerDetect (UINT slot,SYNCBUS_LINE line)
{   // Ssba only
    STEPREG bitMask = 1;
    bitMask <<= line;
    WriteSsbiRegister(SSBI_SYN_TRG_DET, bitMask);
    WriteSsbiRegister(SSBI_SYN_TRG_DET, 0);
    return STISTATUS_OK;
}

STISTATUS SbaResetSyncBusTriggerDetect (UINT slot,SYNCBUS_LINE line)
{    // SSba and Sba
    STISTATUS status = STISTATUS_ERROR;
    slot = SbaSlotForCageSlot(slot);
    if (SbaIsNotSsba(slot))
        status = SbaIResetSyncBusTriggerDetect (slot, line);
    else if (SbaIsSba(slot))
        status = SsbaIResetSyncBusTriggerDetect (slot, line);
    return status;
}
STISTATUS SbaSyncBusTriggerSelect (UINT slot, SYNCBUS_LINE line, SBA_TRIGGER trigger)
{    // SSba and Sba
    STISTATUS status = STISTATUS_ERROR;
    slot = SbaSlotForCageSlot(slot);
    if (SbaIsNotSsba(slot))
        status = SbaISyncBusTriggerSelect (slot, line, trigger);
    else if (SbaIsSba(slot))
        status = SsbaISyncBusTriggerSelect (slot, line);
    return status;
}

STISTATUS SbaISyncBusTriggerSelect (UINT slot, SYNCBUS_LINE line, SBA_TRIGGER trigger)
{   // Sba only
    slot = SbaSlotForCageSlot(slot);
    STEPREG currentTrigger = GetShadowedRegister(slot, SYNCBUS_TRIGGER_SELECT);
    currentTrigger &= ~(3 << (line*2) );
    STEPREG triggerBits = currentTrigger | (trigger<< (line*2) );
    WriteRegister(slot, SYNCBUS_TRIGGER_SELECT, triggerBits);
    return STISTATUS_OK;
}
STISTATUS SsbaISyncBusTriggerSelect (UINT slot, SYNCBUS_LINE line)
{   // Ssba only .. Trigger out of seq onto system syncbus
    STISTATUS status = STISTATUS_ERROR;
    status = SbaSsbiSysSyncBusMasterEnable ( slot, line, SBA_SS_TRIGGER);
    return status;
}

STISTATUS SbaSeqTriggerDriveSelect (UINT slot, SBA_TRIGGER trigger, SYNCBUS_LINE line)
{    // SSba and Sba
    STISTATUS status = STISTATUS_ERROR;
    slot = SbaSlotForCageSlot(slot);
    if (SbaIsNotSsba(slot))
        status = SbaISeqTriggerDriveSelect (slot, trigger, line);
    else if (SbaIsSba(slot))
        status = SsbaISeqTriggerDriveSelect (slot, line);
    return status;
}


STISTATUS SbaISeqTriggerDriveSelect (UINT slot, SBA_TRIGGER trigger, SYNCBUS_LINE line)
{   // Sba only
    slot = SbaSlotForCageSlot(slot);
    STEPREG currentTrigger = GetShadowedRegister(slot, SYNCBUS_TRIGGER_CONTROL);
    currentTrigger &= ~(7 << (trigger * 3) );
    currentTrigger &= 0x0fff; // this function should not reset triggers
    STEPREG triggerBits = currentTrigger | (line << (trigger*3));
    WriteRegister(slot, SYNCBUS_TRIGGER_CONTROL, triggerBits);
    return STISTATUS_OK;
}

STISTATUS SsbaISeqTriggerDriveSelect (UINT slot, SYNCBUS_LINE sysLine)
{   // Ssba only .. Trigger into seq from system syncbus
    SbaSsbiSysSyncBusSlaveEnable ( slot,  sysLine);
    return STISTATUS_OK;
}

STISTATUS SbaResetSeqTrigger( UINT slot,  SBA_TRIGGER trigger)
{   // Sba only 
    slot = SbaSlotForCageSlot(slot);
    STEPREG currentTrigger = GetShadowedRegister(slot, SYNCBUS_TRIGGER_CONTROL);
    currentTrigger &= 0xFFF;
    STEPREG triggerBits = currentTrigger | (1 << (12+trigger));
    WriteRegister(slot, SYNCBUS_TRIGGER_CONTROL, triggerBits);
    WriteRegister(slot, SYNCBUS_TRIGGER_CONTROL, currentTrigger);
    return STISTATUS_OK;
}
STISTATUS SsbaResetSeqTrigger( UINT slot,  SYNCBUS_LINE sysline)
{   // Ssba only    
    slot = SbaSlotForCageSlot(slot);
    STEPREG bitMask = 0x1 << sysline;
    SsbiSetBits(SSBI_SYN_TRG_DET, bitMask);
    SsbiClearBits(SSBI_SYN_TRG_DET, bitMask);
    return STISTATUS_OK;
}


BOOL SsbaDetectEXBaseBoard (UINT slot)
{   // Ssba Only
    STEPREG reg;
    BOOL found = FALSE;
    slot = SbaSlotForCageSlot(slot);
    ReadRegister (slot, BOARD_ID, &reg);    // SbaIsSsba(slot) pre - inventory
    if (reg == SSBA_PART_NUMBER)
    {
        ReadSsbiRegister(SSBI_BD_CTRL, &reg);
        if ((reg & 0x0008) == 0x0008)
            found = TRUE;
    }
    return found;
}

STEPREG SsbaReadSsbiFpgaRev (UINT slot)
{   // Ssba Only
    STEPREG fpgaRev = 0;
    slot = SbaSlotForCageSlot(slot);
    ReadRegister (slot, BOARD_ID, &fpgaRev);    // SbaIsSsba(slot) pre - inventory
    if (fpgaRev == SSBA_PART_NUMBER)
    {
        ReadSsbiRegister (SSBI_BD_PROM, &fpgaRev);
        fpgaRev >>= 8;
    }
    return fpgaRev;
}

STEPREG ReadInterfaceFpgaRev (UINT slot)
{
//------------------------------------------------------------------------------
// Get FPGA rev from register.
//------------------------------------------------------------------------------
    STEPREG rev;
    ReadRegister(slot, 1, &rev);
    rev >>= 8;
    return rev;
}

// Enables SSBI CXE BaseBoard relay drivers. Refer to SSBI functional specification:
// \\ww-fileserver/public/ENG/Projects_Systems/Enhanced_StepBus_II/SSBI/Doc/924H0035-00_SSBIspec.doc
static bool SsbiCXERelaysEnable()
{
    STEPREG reg = 0,
            RlyEnblMask = 0x0004;   // bit 2

    ReadSsbiRegister( SSBI_BD_CTRL, &reg );

    if ( !(reg & RlyEnblMask) )
    {
        WriteSsbiRegister( SSBI_CXE_RLY1, 0xFFFF );
        WriteSsbiRegister( SSBI_BD_CTRL, reg | RlyEnblMask );
        ReadSsbiRegister( SSBI_BD_CTRL, &reg );

        if ( !(reg & RlyEnblMask) )
            return false;
    }

    return true;
}

STISTATUS SbaBoardInit (UINT slot)
{
    int i;
    STEPREG reg;
    ReadRegister  (slot, BOARD_ID,           &reg);      // Initialize shadow.
    ReadRegister  (slot, INVENTORY_EEPROM,   &reg);
    reg = ReadSbaControlRegister  (slot);

    WriteRegister (slot, BUS_RELAY_CONTROL,     0xFFFF);
    for (i = 0 ; i <= SBA_RELAY_LO_SENSE_GND ; i++)
        ShadowCalRelay(slot, (SBA_CAL_RELAY_SET) i, SBA_RELAY_OPEN);
    for (i = 0 ; i <= SBA_RELAY_IMEASURE_DVM ; i++)
        ShadowDVMRelay(slot, (SBA_DVM_RELAY_SET) i, SBA_RELAY_OPEN);
    for (i = 0 ; i <= SBA_KELVIN_LO ; i++)
        ShadowKelvinRelay (slot, (SBA_KELVIN_SET) i, SBA_RELAY_OPEN);

    WriteRegister (slot, MEASURE_RELAY_CONTROL, 0x000F);
    for (i = 0 ; i <= SBA_RELAY_ANALOG4_IN ; i++)
        ShadowAnalogBusMeasureRelay (slot, (SBA_ANALOG_MEASURE_RELAY_SET) i, SBA_RELAY_OPEN);

    if (SbaIsSsba(slot))
    {
        WriteRegister (slot, DVM_RELAY_CONTROL, 0xFFFF);
        WriteRegister (slot, SSBA_H_VSLOT, (int)(slot / OEM_TESTHEAD_SLOTS));
        if ( SsbaDetectEXBaseBoard(slot) )
            SsbiCXERelaysEnable();
    }
    for (i = 0 ; i <= SSBA_RELAY_LS_DVM ; i++)
        ShadowDVMRelay(slot, (SSBA_DVM_RELAY_SET) i, SBA_RELAY_OPEN);
    for (i = 0 ; i <= SBA_RELAY_DUT_ANALOGOUT4 ; i++)
        ShadowAnalogBusRelay(slot, (SBA_ANALOG_RELAY_SET) i, SBA_RELAY_OPEN);
    for (i = 0 ; i <= SBA_RELAY_PMU_LO ; i++)
        ShadowPmuCalRelay (slot, (SBA_PMU_CAL_RELAY_SET) i, SBA_RELAY_OPEN);

    reg |= 0x0002;                                          // Enable Relays.
    WriteRegister (slot, SBA_CONTROL_STATUS, reg);
    SbaSyncBusInit(slot);
    if (SbaIsSsba(slot))
    {
        TesterStatus& testerState = *SbbGetTestHeadBoard(SBBSLOT)->GetHs();
        int cageNumber = (slot - 1) / 32;
        testerState.interCageId[cageNumber] = cageNumber + 1;
    }
    double boardTemperature = SbaReadTemperature (slot, 1, 1);
    ShadowBoardTemperature (slot, boardTemperature);
    return STISTATUS_OK;
}

static void GoToDVMConnect (const DVMState& storedState)
{
    const DVMState& dvmState = SbbGetTestHeadBoard(SBBSLOT)->GetHs()->dvmStatus;
    if (storedState.connection   != dvmState.connection ||
        storedState.cage         != dvmState.cage)
    {
        UINT slot = SbaSlotFromCage ((SINGLE_CAGE) storedState.cage);
        if (storedState.connection == 0)
            SbaConnectDVMVoltage (slot);
        else if (storedState.connection == 1)
            SbaConnectDVMCurrent (slot);
        else
            SbaDisconnectDVM ();
    }
}

#define METER_BOX 22
static void GoToDVM (const DVMState& storedState)
{
    const DVMState& dvmState = SbbGetTestHeadBoard(SBBSLOT)->GetHs()->dvmStatus;
    if (storedState.range != dvmState.range ||
        storedState.mode  != dvmState.mode)
    {
        if (storedState.mode == SBA_DVM_MODE_VOLTAGE)
            MeterManMeasureVoltage(METER_BOX, storedState.range);
        else if (storedState.mode == SBA_DVM_MODE_CURRENT)
            MeterManMeasureCurrent(METER_BOX, storedState.range);
    }
    if (storedState.remote == FALSE)
        MeterManBoxClear (METER_BOX);
    ShadowDVMRemote(storedState.remote);
}

static void GoToInterABusConnect (const TesterStatus& storedState)
{
    int i, j;
    const TesterStatus& testerState = *SbbGetTestHeadBoard(SBBSLOT)->GetHs();
    for (i = 0 ; i < CAGE_4 ; i++)
        for (j = 0 ; j <= SBA_RELAY_ANALOGOUT4 ; j++)
            if (storedState.interCageABusConnection[i][j] != testerState.interCageABusConnection[i][j])
            {
                UINT slot = i * OEM_TESTHEAD_SLOTS + 1;
                SbaSetAnalogBusRelay (slot, (SBA_ANALOG_RELAY_SET) j, storedState.interCageABusConnection[i][j]);
            }
}

STISTATUS TesterGotoStoredState (const TesterStatus& storedState)
{
    STISTATUS status = STISTATUS_OK;
    GoToDVMConnect      (storedState.dvmStatus);
    GoToDVM             (storedState.dvmStatus);
    GoToInterABusConnect(storedState);
    return status;
}

static void SetTestState (TesterStatus* testState)
{
    StiTesterBoard* board = SbbGetTestHeadBoard (SBBSLOT);
    if (board)
        board->GetShadowPtr()->SetTestState (testState);
}

STISTATUS TesterTestAndUpdateState (TesterStatus& testState)
{   // Remove comments to activate property check to intercage analog bus relays.
    STISTATUS status = STISTATUS_OK;
    {
        SuppressRegisterIO (TRUE);
        SetTestState (&testState);
        // DVM requires special treatment because there is no way to suppress GPIB.
        if (testState.dvmStatus.connection == SBA_DVM_CONN_VOLTAGE)
            testState.dvmStatus.mode = SBA_DVM_MODE_VOLTAGE;
        else if (testState.dvmStatus.connection == SBA_DVM_CONN_CURRENT)
            testState.dvmStatus.mode = SBA_DVM_MODE_CURRENT;

        if (testState.dvmStatus.mode == SBA_DVM_MODE_CURRENT && testState.dvmStatus.range > SBA_DVM_RANGE_1A)
            testState.dvmStatus.range = SBA_DVM_RANGE_1A;
        else if (testState.dvmStatus.range > SBA_DVM_RANGE_100V)
            testState.dvmStatus.range = SBA_DVM_RANGE_100V;
        // DVM requires special treatment because there is no way to suppress GPIB.
        int i, j;
        const TesterStatus& testerState = *SbbGetTestHeadBoard(SBBSLOT)->GetHs();
        for (i = 0 ; i < CAGE_4 ; i++)
            for (j = 0 ; j <= SBA_RELAY_ANALOGOUT4 ; j++)
            {
                UINT slot = i * OEM_TESTHEAD_SLOTS + 1;
                SbaSetAnalogBusRelay (slot, (SBA_ANALOG_RELAY_SET) j, testState.interCageABusConnection[i][j]);
            }
        SetTestState (NULL);
        SuppressRegisterIO (FALSE);
    }
    return status;
}

static void GoToAnalogPMURelays (UINT slot, const SbaHardwareStatus& storedState)
{
    int i;
    if (SbaIsSsba(slot))
    {
        SbaHardwareStatus& sbaState = *SbaGetTestHeadBoard(slot)->GetHs();
        for (i = 0 ; i <= SBA_RELAY_PMU_LO ; i++)
            if (storedState.pmuCalRelays[i] != sbaState.pmuCalRelays[i])
                SbaSetPmuCalRelay (slot, (SBA_PMU_CAL_RELAY_SET) i, storedState.pmuCalRelays[i]);
    }
}

static void GoToAnalogKelvinRelays (UINT slot, const SbaHardwareStatus& storedState)
{
    int i;
    if (SbaIsSsba(slot))
    {
        SbaHardwareStatus& sbaState = *SbaGetTestHeadBoard(slot)->GetHs();
        for (i = 0 ; i <= SBA_KELVIN_LO ; i++)
            if (storedState.kelvinRelays[i] != sbaState.kelvinRelays[i])
                SbaSetKelvinRelay (slot, (SBA_KELVIN_SET) i, storedState.kelvinRelays[i]);
    }
}

static void GoToAnalogMeasureRelays (UINT slot, const SbaHardwareStatus& storedState)
{
    int i;
    if (SbaIsSba(slot))
    {
        SbaHardwareStatus& sbaState = *SbaGetTestHeadBoard(slot)->GetHs();
        for (i = 0 ; i <= SBA_RELAY_ANALOG4_IN ; i++)
            if (storedState.analogMeasureRelays[i] != sbaState.analogMeasureRelays[i])
                SbaSetAnalogBusMeasureRelay (slot, (SBA_ANALOG_MEASURE_RELAY_SET) i, storedState.analogMeasureRelays[i]);
    }
}

static void GoToAnalogRelays (UINT slot, const SbaHardwareStatus& storedState)
{
    int i;
    if (SbaIsSsba(slot))
    {
        SbaHardwareStatus& sbaState = *SbaGetTestHeadBoard(slot)->GetHs();
        for (i = 0 ; i <= SBA_RELAY_DUT_ANALOGOUT4 ; i++)
            if (storedState.analogBusRelays[i] != sbaState.analogBusRelays[i])
                SbaSetAnalogBusRelay (slot, (SBA_ANALOG_RELAY_SET) i, storedState.analogBusRelays[i]);
    }
}

static void GoToDVMRelays (UINT slot, const SbaHardwareStatus& storedState)
{
    int i;
    if (SbaIsSsba(slot))
    {
        SbaHardwareStatus& sbaState = *SbaGetTestHeadBoard(slot)->GetHs();
        for (i = 0 ; i <= SSBA_RELAY_LS_DVM ; i++)
            if (storedState.ssbaDvmRelays[i] != sbaState.ssbaDvmRelays[i])
                SsbaSetDVMRelay (slot, (SSBA_DVM_RELAY_SET) i, storedState.ssbaDvmRelays[i]);
    }
    else if (SbaIsSba(slot))
    {
        SbaHardwareStatus& sbaState = *SbaGetTestHeadBoard(slot)->GetHs();
        for (i = 0 ; i <= SBA_RELAY_IMEASURE_DVM ; i++)
            if (storedState.sbaDvmRelays[i] != sbaState.sbaDvmRelays[i])
                SbaSetDVMRelay (slot, (SBA_DVM_RELAY_SET) i, storedState.sbaDvmRelays[i]);
    }
}

static void GoToCalBusRelays (UINT slot, const SbaHardwareStatus& storedState)
{
    int i;
    if (SbaIsSba(slot))
    {
        SbaHardwareStatus& sbaState = *SbaGetTestHeadBoard(slot)->GetHs();
        for (i = 0 ; i <= SBA_RELAY_LO_SENSE_GND ; i++)
            if (storedState.calBusRelays[i] != sbaState.calBusRelays[i])
                SbaSetCalBusRelay (slot, (SBA_CAL_RELAY_SET) i, storedState.calBusRelays[i]);
    }
}

STISTATUS SbaGotoStoredState (UINT slot, const SbaHardwareStatus& storedState)
{
    STISTATUS status = STISTATUS_OK;
    GoToCalBusRelays        (slot, storedState);
    GoToDVMRelays           (slot, storedState);
    GoToAnalogRelays        (slot, storedState);
    GoToAnalogMeasureRelays (slot, storedState);
    GoToAnalogKelvinRelays  (slot, storedState);
    GoToAnalogPMURelays     (slot, storedState);
    return status;
}

static void SetTestState (UINT slot, SbaHardwareStatus* testState)
{
    StiSbaBoard* board = SbaGetTestHeadBoard (slot);
    if (board)
        board->GetShadowPtr()->SetTestState (testState);
}

STISTATUS SbaTestAndUpdateState (UINT slot, SbaHardwareStatus& testState)
{   // Remove comments to activate property check to intercage analog bus relays.
    STISTATUS status = STISTATUS_OK;
    {
        SuppressRegisterIO (TRUE);
        SetTestState (slot, &testState);
//        SetCalBusRelays        (slot, storedState);
//        SetVMRelays            (slot, storedState);
//        SetAnalogRelays        (slot, storedState);
//        SetAnalogMeasureRelays (slot, storedState);
//        SetAnalogKelvinRelays  (slot, storedState);
//        SetAnalogPMURelays     (slot, storedState);
        SetTestState (slot, NULL);
        SuppressRegisterIO (FALSE);
    }
    return status;
}


