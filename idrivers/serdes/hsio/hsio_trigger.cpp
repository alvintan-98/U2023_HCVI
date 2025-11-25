// *****************************************************************************
// hsio_trigger.cpp
// This is the physical driver trigger syntax of the HSIO.
// *****************************************************************************
#include "hsio.h"
#include "include/primitives.h"
#include "hsio_trigger.h"
#include "serdes/hsio/hsio_consts.h"
#include <HsioIterator.h>
#include <HsioSupport.h>
#include <reg_arrays.h>   // Needed for evReg.Read/Write().  This includes <RegHandler.hxx>
#include <Hsio/Hsio.h>  // for StiHsio - write to big register
#include <InitTester.h> // for GetIDriverPointer - write to big register
#include "EV_String.hxx"

// hsio trigger PR_TRIGGER_CONNECT object pointer initialized in trigger
HSIO_PR_TRIGGER_CONNECT *TriggerConnectPropertyPtr = NULL;
// hsio trigger PR_RD_TRIGGER_SYNCREF object pointer initialized in trigger
HSIO_PR_TRIGGER_SYNCREF *TriggerSyncRefPropertyPtr = NULL;
// hsio trigger PR_RD_TRIGGER_STATUS object pointer initialized in trigger
HSIO_PR_TRIGGER_STATUS *TriggerStatusPropertyPtr = NULL;

static UTL_PROPERTY_MANAGER* propMgr;

#define HSIO_MAX_SYNC_LINES 8
#define HSIO_MAX_TRIGGER_INPUT 2
#define HSIO_RX_CHANNEL 0x02
#define HSIO_TX_SYNCBUS_LINES 0x00FF
#define HSIO_RX_SYNCBUS_LINES 0xFF00
#define HSIO_RX_SYNCBUS_OFFSET 8
#define HSIO_SD_SYNCBUS_LINES 0xFFFF
#define ENABLE_TX_TRIGGER_1 0x05
#define ENABLE_TX_TRIGGER_2 0x06
#define ENABLE_RX_TRIGGER_1 (ENABLE_TX_TRIGGER_1 << 3)
#define ENABLE_RX_TRIGGER_2 (ENABLE_TX_TRIGGER_2 << 3)
#define DISABLE_TX_TRIGGER 0x04
#define DISABLE_RX_TRIGGER (DISABLE_TX_TRIGGER << 3)

// Big Register defines
#define SYNCBUS_ENABLE                          0x0000000C
#define SYNCBUS_ENABLE_RCV_OFFSET                 8  // HSIO only listens to sync lines.
#define SYNCBUS_RECEIVE_CONFIG                  0x00000011
#define SYNCBUS_RECEIVE_CONFIG_EN                 0x00000008
#define SYNCBUS_RECEIVE_CONFIG_SEL_1_OFFSET       4


HSIO_PR_TRIGGER_CONNECT::HSIO_PR_TRIGGER_CONNECT (int /* maxResourcesPerModule */)
  : UTL_PROPERTY_STRUCT_PINML(UTL_SERDES_PR_TRIGGER_CONNECT,
                              (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY |
                                                          UTL_PROPERTY_WITHOUT_VALIDATE |
                                                          UTL_PROPERTY_WITHOUT_CACHE |
                                                          UTL_PROPERTY_WITHOUT_GLOBAL_SS |
                                                          UTL_PROPERTY_WITHOUT_LOCAL_SS ))

{
    m_MaxSdPerSystem = HSIOSupport::GetHardwareConstraint("HSIO_MAX_SD_PER_SYSTEM");

    _SDSyncLine = new int[m_MaxSdPerSystem];
    memset ((void *)_SDSyncLine, 0, sizeof(int) * m_MaxSdPerSystem);
}

HSIO_PR_TRIGGER_CONNECT::~HSIO_PR_TRIGGER_CONNECT()
{
    if( _SDSyncLine ) {
        delete []_SDSyncLine;
        _SDSyncLine = NULL;
    }
}


//-------------------------------------------------------------------------------
// HSIO_PR_TRIGGER_CONNECT()
void HSIO_PR_TRIGGER_CONNECT::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    const UTL_SERDES_TRIGGER_CONNECT_STRUCT& st = (const UTL_SERDES_TRIGGER_CONNECT_STRUCT&) value;

    switch (st.Task) {
    case UTL_SERDES_TRIGGER_CONNECT_TASK:
        connect_serdes_trigger(pins, st.SyncRef, st.SyncLine);
        break;
    case UTL_SERDES_TRIGGER_DISCONNECT_TASK:
        disconnect_serdes_trigger(pins);
        break;
    default:
        break; // should never reach here thanks to Validate
    }
}//end Write

void HSIO_PR_TRIGGER_CONNECT::ResetTriggers()
{
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_0, 0, "Enter HSIO_PR_TRIGGER_CONNECT::ResetTriggers (...)" );

    StiHsio *hsioBigRegister = (StiHsio *) GetIDriverPointer (TH_SLOT_HSIO);

    int maxPhysicalInstrumentsPerSystem = HSIOSupport::GetHardwareConstraint("HSIO_MAX_PHYSICAL_INSTRUMENTS_PER_SYSTEM");
    for ( int installedBoardIndex = 0; installedBoardIndex < maxPhysicalInstrumentsPerSystem; installedBoardIndex++ ) {
        int hsio_board_first_normalized_resource = HSIOSupport::ConvertBoardIndexToBoardFirstResource(installedBoardIndex, true);
        int hsio_board_sd_index = hsio_board_first_normalized_resource / HSIO_NUM_RESOURCES_PER_SD;
        int hsio_slot = HSIOSupport::ConvertHsioBoardIndexToPhysicalSlot(hsio_board_first_normalized_resource / HSIO_NUM_RESOURCE_PER_INSTRUMENT );
        bool board_sync_disabled = false;
        for (int board_sd_index = 0; board_sd_index < HSIO_NUM_SD_PER_INSTRUMENT; board_sd_index++) {
            int hsio_board_sd_first_normalized_resource = hsio_board_first_normalized_resource + (board_sd_index * HSIO_NUM_RESOURCES_PER_SD);
            int hsio_sd_index = hsio_board_sd_index + board_sd_index;
            int cached_sd_syncline = getSDSyncLine(hsio_sd_index);
            int sync_line = cached_sd_syncline & HSIO_SD_SYNCBUS_LINES;
            // Reset all resources if either the RX or TX resources are triggered off of a sync bus.
            if (sync_line != 0) {
                if (board_sync_disabled == false) {
                    // Disable the triggers input
                    hsioBigRegister -> WriteRegister (hsio_slot, SYNCBUS_ENABLE, 0);
                    TR_DEBUG3 (EV_HSIO_DEBUG, BIT_24, 0, "        HSIO_PR_TRIGGER_CONNECT::ResetTriggers (...): Write (slot=%d, reg=%d, value=%d)", hsio_slot, SYNCBUS_ENABLE, 0);
                    board_sync_disabled = true;
                } // if (board_sync_disabled == false)
                // check sync_line
                // Disable the Triggers
                evReg.Write (STRIGCTRL, hsio_board_sd_first_normalized_resource, (DISABLE_TX_TRIGGER | DISABLE_RX_TRIGGER));
                TR_DEBUG3 (EV_HSIO_DEBUG, BIT_24, 0, "        HSIO_PR_TRIGGER_CONNECT::ResetTriggers (): Write (reg=%d, tch=%d, value=0x%08x)", STRIGCTRL, hsio_board_sd_first_normalized_resource, (DISABLE_TX_TRIGGER | DISABLE_RX_TRIGGER));
            } // if (sync_line != 0)
        } // for (int board_sd_index = 0; ...)
    } // for ( int installedBoardIndex = 0; ...)
    // Now initialize the cache
    memset ((void *)_SDSyncLine, 0, sizeof(int) * m_MaxSdPerSystem);
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_PR_TRIGGER_CONNECT::ResetTriggers (...)" );
} // HSIO_PR_TRIGGER_CONNECT::ResetTriggers()

bool HSIO_PR_TRIGGER_CONNECT::connect_serdes_trigger(const utl_IPinML& pins, const StringS& syncRefName, const IntM1D& syncLine)
{
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_0, 0, "Enter HSIO_PR_TRIGGER_CONNECT::connect_serdes_trigger (syncRefName = %s)", (const char *)(syncRefName));

    StiHsio *hsioBigRegister = (StiHsio *) GetIDriverPointer (TH_SLOT_HSIO);

    bool status = true;
    if (syncRefName == NULL) {
        EV_String errorStr;
        errorStr.sprintf ("Invalid sync reference name: %s", (const char *)(syncRefName));
        UTL_ReportError (UTL_ERR_INTERNAL, errorStr.getString (), NO_SITES, UTL_VOID, __FILE__, __LINE__);
        status = false;
        TR_DEBUG1 (EV_HSIO_DEBUG, BIT_0, 0, "Exit HSIO_PR_TRIGGER_CONNECT::connect_serdes_trigger (...) = %d", status);
        return (status);
    } // if (syncRefName == NULL)

    // Set up an array of integers for each SD in the whole system, 2 SD's per instrument.
    //   Each integer will be divided into 8 bits for the RX resources and 8 bits for the TX resources.
    //   The bit position in each byte is the sync line that the resources are triggering from.
    //   The bits 0 - 7 will be the TX and bits 8 - 15 will be the RX.  Bit 0/8 represents sync line 0
    int *sync_line_per_sd = new int[m_MaxSdPerSystem];
    memset((void *) sync_line_per_sd, 0, sizeof(int) * m_MaxSdPerSystem);
    // Step 1 : Identify the sync line connection per HSIO/SD/resource type (rx or tx)
    //            Resources on each SD can be triggered off of 1 of 2 triggers.  All
    //            resources of type Rx or Tx per SD will be triggered off of the same trigger.
    //            The last resource for the SD Rx/Tx will define which trigger the other 3 resouces
    //            will trigger from.
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_1, 0, "        HSIO_PR_TRIGGER_CONNECT::connect_serdes_trigger (...) Begin Step 1" );
    utl_IPinMLIter    pinIter;
    utl_IRIntM1DIter  syncLineIter (syncLine, pinIter);
    for (pinIter = pins.Begin (); !pinIter.End (); pinIter++) {
        int sync_line = (*syncLineIter);
        TR_DEBUG1 (EV_HSIO_DEBUG, BIT_1, 0, "        HSIO_PR_TRIGGER_CONNECT::connect_serdes_trigger (...) Step 1 : Assigned Sync Line (zero based) = %d", sync_line);
        if ((sync_line < 0) || (sync_line > 7)) {
            EV_String errorStr;
            errorStr.sprintf("GetDestinationLines() returned unexpected sync line number '%d' for sync reference name '%s'. Sync line number should be between '0' to '7'.", sync_line, (const char *) (syncRefName));
            UTL_ReportError(UTL_ERR_INTERNAL, errorStr.getString(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
            status = false;
            break; // out of for (pinIter = pins.Begin (); !pinIter.End (); pinIter++) loop
        } // if ((sync_line < 0) || (sync_line > 7))
        int hsio_normalized_resource = (*pinIter).GetInstance();
        int hsio_sd_index = hsio_normalized_resource / HSIO_NUM_RESOURCES_PER_SD;
        if ((hsio_sd_index >= 0) && (hsio_sd_index < m_MaxSdPerSystem)) {
            if (hsio_normalized_resource & HSIO_RX_CHANNEL) {
                // Last resource for the SD RX decides which sync line they are connecting to.
                // Preserve the TX value.  Bits 8 - 15 is the RX sync line
                int sd_sync_line = sync_line_per_sd[hsio_sd_index] & HSIO_TX_SYNCBUS_LINES;
                sync_line_per_sd[hsio_sd_index] = (1 << (sync_line + HSIO_RX_SYNCBUS_OFFSET)) | sd_sync_line;
                TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "        HSIO_PR_TRIGGER_CONNECT::connect_serdes_trigger (...) Step 1 (RX): sync_line_per_sd[%d] = 0x%08x", hsio_sd_index, sync_line_per_sd[hsio_sd_index]);
            } // if (hsio_normalized_resource & HSIO_RX_CHANNEL)
            else {
                // Last resource for the SD TX decides which sync line they are connecting to.
                // Preserve the RX value.  Bits 0 - 7 is the TX sync line
                int sd_sync_line = sync_line_per_sd[hsio_sd_index] & HSIO_RX_SYNCBUS_LINES;
                sync_line_per_sd[hsio_sd_index] = (1 << sync_line) | sd_sync_line;
                TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "        HSIO_PR_TRIGGER_CONNECT::connect_serdes_trigger (...) Step 1 (TX): sync_line_per_sd[%d] = 0x%08x", hsio_sd_index, sync_line_per_sd[hsio_sd_index]);
            } // else
        } // if ((hsio_sd_index >= 0) && (hsio_sd_index < m_MaxSdPerSystem))
    } // for (pinIter = pins.Begin (); !pinIter.End (); pinIter++)
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_1, 0, "        HSIO_PR_TRIGGER_CONNECT::connect_serdes_trigger (...) Done  Step 1" );

    if (status == true) {
        // Step 2 : Update the SD sync_line information with pairing SD sync_line information from cache
        TR_DEBUG0 (EV_HSIO_DEBUG, BIT_1, 0, "        HSIO_PR_TRIGGER_CONNECT::connect_serdes_trigger (...) Begin Step 2" );
        for (int hsio_sd_index = 0; hsio_sd_index < m_MaxSdPerSystem; hsio_sd_index += 2) {
            // Do the update from cache only, if either SD0 or SD1 is getting connected
            if ((sync_line_per_sd[hsio_sd_index] != 0) || (sync_line_per_sd[hsio_sd_index + 1] != 0)) {
                // Check if SD needs to be connected
                if (sync_line_per_sd[hsio_sd_index] == 0) {
                    // If SD0 is not to be connected, get its TX sync_line information from cache
                    if ((sync_line_per_sd[hsio_sd_index] & HSIO_TX_SYNCBUS_LINES) == 0) {
                        int cached_sd_syncline = getSDSyncLine(hsio_sd_index) & HSIO_TX_SYNCBUS_LINES;
                        sync_line_per_sd[hsio_sd_index] |= cached_sd_syncline & HSIO_SD_SYNCBUS_LINES;
                    } // if ((sync_line_per_sd[hsio_sd_index] & HSIO_TX_SYNCBUS_LINES) == 0)
                    // If SD0 is not to be connected, get its RX sync_line information from cache
                    if ((sync_line_per_sd[hsio_sd_index] & HSIO_RX_SYNCBUS_LINES) == 0) {
                        int cached_sd_syncline = getSDSyncLine(hsio_sd_index) & HSIO_RX_SYNCBUS_LINES;
                        sync_line_per_sd[hsio_sd_index] |= cached_sd_syncline & HSIO_SD_SYNCBUS_LINES;
                    } // if ((sync_line_per_sd[hsio_sd_index] & HSIO_RX_SYNCBUS_LINES) == 0)
                    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "        HSIO_PR_TRIGGER_CONNECT::connect_serdes_trigger (...) Step 2: sync_line_per_sd[%d] = 0x%08x (from SD0 cache)", hsio_sd_index, sync_line_per_sd[hsio_sd_index]);
                } // if (sync_line_per_sd[hsio_sd0_index] == 0)
                // Check if SD needs to be connected
                if (sync_line_per_sd[hsio_sd_index + 1] == 0) {
                    // If SD1 is not to be connected, get its TX sync_line information from cache
                    if ((sync_line_per_sd[hsio_sd_index + 1] & HSIO_TX_SYNCBUS_LINES) == 0) {
                        int cached_sd_syncline = getSDSyncLine(hsio_sd_index + 1) & HSIO_TX_SYNCBUS_LINES;
                        sync_line_per_sd[hsio_sd_index + 1] |= cached_sd_syncline & HSIO_SD_SYNCBUS_LINES;
                    } // if ((sync_line_per_sd[hsio_sd_index + 1] & HSIO_TX_SYNCBUS_LINES) == 0)
                    // If SD1 is not to be connected, get its RX sync_line information from cache
                    if ((sync_line_per_sd[hsio_sd_index + 1] & HSIO_RX_SYNCBUS_LINES) == 0) {
                        int cached_sd_syncline = getSDSyncLine(hsio_sd_index + 1) & HSIO_RX_SYNCBUS_LINES;
                        sync_line_per_sd[hsio_sd_index + 1] |= cached_sd_syncline & HSIO_SD_SYNCBUS_LINES;
                    } // if ((sync_line_per_sd[hsio_sd_index + 1] & HSIO_RX_SYNCBUS_LINES) == 0)
                    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "        HSIO_PR_TRIGGER_CONNECT::connect_serdes_trigger (...) Step 2: sync_line_per_sd[%d] = 0x%08x (from SD1 cache)", (hsio_sd_index + 1), sync_line_per_sd[hsio_sd_index + 1]);
                } // if (sync_line_per_sd[hsio_sd0_index] == 0)
            } // if ((sync_line_per_sd[hsio_sd_index] != 0) || ...)
            // Now that we have all the cached sync lines and potential sync lines, let's do some
            //   error checking here to see if too many sync lines are being requested
            int trigger[2];
            // Get the Trigger selects and put out an error message if any.
            status = getTriggerSelects(trigger, sync_line_per_sd[hsio_sd_index], sync_line_per_sd[hsio_sd_index + 1]);
        } // for (int hsio_sd_index = 0; ...
        TR_DEBUG0 (EV_HSIO_DEBUG, BIT_1, 0, "        HSIO_PR_TRIGGER_CONNECT::connect_serdes_trigger (...) Done  Step 2" );
    } // if (status == true)

    if (status == true) {
        // Step 3 : Compute the BI_BD_SB_EN (SYNCBUS_ENABLE), BI_BD_SB_RCV_CNFG (SYNCBUS_RECEIVE_CONFIG) and SD_TRIGGER_CTRL (STRIGCTRL, FMT016) for each HSIO board
        TR_DEBUG0 (EV_HSIO_DEBUG, BIT_1, 0, "        HSIO_PR_TRIGGER_CONNECT::connect_serdes_trigger (...) Begin Step 3" );
        int maxPhysicalInstrumentsPerSystem = HSIOSupport::GetHardwareConstraint("HSIO_MAX_PHYSICAL_INSTRUMENTS_PER_SYSTEM");
        for ( int installedBoardIndex = 0; installedBoardIndex < maxPhysicalInstrumentsPerSystem; installedBoardIndex++ ) {
            int hsio_first_normalized_resource = HSIOSupport::ConvertBoardIndexToBoardFirstResource (installedBoardIndex , true);
            int hsio_sd0_index = hsio_first_normalized_resource / HSIO_NUM_RESOURCES_PER_SD;
            int hsio_sd1_index = hsio_sd0_index + 1;
            unsigned32 reg_SYNCBUS_ENABLE_value = 0;
            unsigned32 reg_SYNCBUS_RECEIVE_CONFIG_value = 0;
            if ((sync_line_per_sd[hsio_sd0_index] != 0) || (sync_line_per_sd[hsio_sd1_index] != 0)) {
                int hsio_slot = HSIOSupport::ConvertHsioBoardIndexToPhysicalSlot(hsio_first_normalized_resource / HSIO_NUM_RESOURCE_PER_INSTRUMENT );
                int hsio_sd0_first_resource = hsio_first_normalized_resource;
                int hsio_sd1_first_resource = hsio_first_normalized_resource + HSIO_NUM_RESOURCES_PER_SD;
                // Disable the triggers input before making the mux selection
                hsioBigRegister -> WriteRegister (hsio_slot, SYNCBUS_ENABLE, 0);
                TR_DEBUG3 (EV_HSIO_DEBUG, BIT_24, 0, "        HSIO_PR_TRIGGER_CONNECT::connect_serdes_trigger (...): Write hsioBigRegister (slot=%d, reg=%d, value=%d)", hsio_slot, SYNCBUS_ENABLE, 0);
                if (sync_line_per_sd[hsio_sd0_index] != 0) {
                    // Combine the RX sync lines and the TX sync lines
                    reg_SYNCBUS_ENABLE_value |= (sync_line_per_sd[hsio_sd0_index] & HSIO_TX_SYNCBUS_LINES) << SYNCBUS_ENABLE_RCV_OFFSET;
                    reg_SYNCBUS_ENABLE_value |= (sync_line_per_sd[hsio_sd0_index] & HSIO_RX_SYNCBUS_LINES);
                } // if (sync_line_per_sd[hsio_sd0_index] != 0)
                if (sync_line_per_sd[hsio_sd1_index] != 0) {
                    // Combine the RX sync lines and the TX sync lines
                    reg_SYNCBUS_ENABLE_value |= (sync_line_per_sd[hsio_sd1_index] & HSIO_TX_SYNCBUS_LINES) << SYNCBUS_ENABLE_RCV_OFFSET;
                    reg_SYNCBUS_ENABLE_value |= (sync_line_per_sd[hsio_sd1_index] & HSIO_RX_SYNCBUS_LINES);
                } // if (sync_line_per_sd[hsio_sd1_index] != 0)
                // Get the Trigger inputs.  Already checked for errors.
                int trigger[2];
                getTriggerSelects(trigger, sync_line_per_sd[hsio_sd0_index], sync_line_per_sd[hsio_sd1_index], false);
                if (trigger[0] != -1) {
                    // The trigger[] is a value of 0 - 7.  Not a bit wise value
                    reg_SYNCBUS_RECEIVE_CONFIG_value |= (SYNCBUS_RECEIVE_CONFIG_EN | trigger[0]);
                } // if (trigger[0] != -1)
                if (trigger[1] != -1) {
                    reg_SYNCBUS_RECEIVE_CONFIG_value |= (SYNCBUS_RECEIVE_CONFIG_EN | trigger[1]) << SYNCBUS_RECEIVE_CONFIG_SEL_1_OFFSET;
                } // if (trigger[1] != -1)
                // Now write the BI_BD_SB_EN (SYNCBUS_ENABLE), BI_BD_SB_RCV_CNFG (SYNCBUS_RECEIVE_CONFIG) for the current HSIO board
                hsioBigRegister -> WriteRegister (hsio_slot, SYNCBUS_RECEIVE_CONFIG, reg_SYNCBUS_RECEIVE_CONFIG_value);
                TR_DEBUG3 (EV_HSIO_DEBUG, BIT_24, 0, "        HSIO_PR_TRIGGER_CONNECT::connect_serdes_trigger (...): Write hsioBigRegister (slot=%d, reg=%d, value=0x%08x)", hsio_slot, SYNCBUS_RECEIVE_CONFIG, reg_SYNCBUS_RECEIVE_CONFIG_value);
                hsioBigRegister -> WriteRegister (hsio_slot, SYNCBUS_ENABLE, reg_SYNCBUS_ENABLE_value);
                TR_DEBUG3 (EV_HSIO_DEBUG, BIT_24, 0, "        HSIO_PR_TRIGGER_CONNECT::connect_serdes_trigger (...): Write hsioBigRegister (slot=%d, reg=%d, value=0x%08x)", hsio_slot, SYNCBUS_ENABLE, reg_SYNCBUS_ENABLE_value);
                // Now write the SD_TRIGGER_CTRL (STRIGCTRL) (FMT016) for each SD
                if (sync_line_per_sd[hsio_sd0_index] != 0) {
                    unsigned32 reg_SD_TRIGGER_CTRL_value = 0;
                    int rx_sync_line = 0;
                    int tx_sync_line = 0;
                    // Get the TX Trigger input selection
                    // The trigger[] value is a value of 0 - 7.  Not a bit wise value
                    tx_sync_line = sync_line_per_sd[hsio_sd0_index] & HSIO_TX_SYNCBUS_LINES;
                    if (tx_sync_line != 0) {
                        if (tx_sync_line == (1 << trigger[0])) {
                            reg_SD_TRIGGER_CTRL_value |= ENABLE_TX_TRIGGER_1;
                        } // if (tx_sync_line == (1 << trigger[0]))
                        else if (tx_sync_line == (1 << trigger[1])) {
                            reg_SD_TRIGGER_CTRL_value |= ENABLE_TX_TRIGGER_2;
                        } // else if (tx_sync_line == (1 << trigger[1]))
                    } // if (tx_sync_line != 0)
                    // Get the RX Trigger input selection
                    rx_sync_line = (sync_line_per_sd[hsio_sd0_index] & HSIO_RX_SYNCBUS_LINES) >> HSIO_RX_SYNCBUS_OFFSET;
                    if (rx_sync_line != 0) {
                        if (rx_sync_line == (1 << trigger[0])) {
                            reg_SD_TRIGGER_CTRL_value |= ENABLE_RX_TRIGGER_1;
                        } // if (rx_sync_line == (1 << trigger[0]))
                        else if (rx_sync_line == (1 << trigger[1])) {
                            reg_SD_TRIGGER_CTRL_value |= ENABLE_RX_TRIGGER_2;
                        } // else if (rx_sync_line == (1 << trigger[1]))
                    } // if (rx_sync_line != 0)
                    evReg.Write(STRIGCTRL, hsio_sd0_first_resource, reg_SD_TRIGGER_CTRL_value);
                    TR_DEBUG3 (EV_HSIO_DEBUG, BIT_24, 0, "        HSIO_PR_TRIGGER_CONNECT::connect_serdes_trigger (...): Write (reg=%d, tch=%d, value=0x%08x)", STRIGCTRL, hsio_sd0_first_resource, reg_SD_TRIGGER_CTRL_value);
                    // Update the cache to mark SD0 connected to sync_bus
                    setSDSyncLine(hsio_sd0_index, sync_line_per_sd[hsio_sd0_index]);
                } // if (sync_line_per_sd[hsio_sd0_index] != 0)
                if (sync_line_per_sd[hsio_sd1_index] != 0) {
                    unsigned32 reg_SD_TRIGGER_CTRL_value = 0;
                    int rx_sync_line = 0;
                    int tx_sync_line = 0;
                    // Get the TX Trigger input selection
                    tx_sync_line = sync_line_per_sd[hsio_sd1_index] & HSIO_TX_SYNCBUS_LINES;
                    if (tx_sync_line != 0) {
                        if (tx_sync_line == (1 << trigger[0])) {
                            reg_SD_TRIGGER_CTRL_value |= ENABLE_TX_TRIGGER_1;
                        } // if (tx_sync_line == (1 << trigger[0]))
                        else if (tx_sync_line == (1 << trigger[1])) {
                            reg_SD_TRIGGER_CTRL_value |= ENABLE_TX_TRIGGER_2;
                        } // else if (tx_sync_line == (1 << trigger[1]))
                    } // if (tx_sync_line != 0)
                    // Get the RX Trigger input selection
                    rx_sync_line = (sync_line_per_sd[hsio_sd1_index] & HSIO_RX_SYNCBUS_LINES) >> HSIO_RX_SYNCBUS_OFFSET;
                    if (rx_sync_line != 0) {
                        if (rx_sync_line == (1 << trigger[0])) {
                            reg_SD_TRIGGER_CTRL_value |= ENABLE_RX_TRIGGER_1;
                        } // if (rx_sync_line == (1 << trigger[0]))
                        else if (rx_sync_line == (1 << trigger[1])) {
                            reg_SD_TRIGGER_CTRL_value |= ENABLE_RX_TRIGGER_2;
                        } // else if (rx_sync_line == (1 << trigger[1]))
                    } // if (rx_sync_line != 0)
                    evReg.Write(STRIGCTRL, hsio_sd1_first_resource, reg_SD_TRIGGER_CTRL_value);
                    TR_DEBUG3 (EV_HSIO_DEBUG, BIT_24, 0, "        HSIO_PR_TRIGGER_CONNECT::connect_serdes_trigger (...): Write (reg=%d, tch=%d, value=0x%08x)", STRIGCTRL, hsio_sd1_first_resource, reg_SD_TRIGGER_CTRL_value);
                    // Update the cache to mark SD0 connected to sync_bus
                    setSDSyncLine(hsio_sd1_index, sync_line_per_sd[hsio_sd1_index]);
                } // if (sync_line_per_sd[hsio_sd1_index] != 0)

                if (TR_DEBUG (EV_HSIO_DEBUG, BIT_24, FALSE)) {
                    unsigned16 reg_SYNCBUS_ENABLE_rdValue;
                    unsigned16 reg_SYNCBUS_RECEIVE_CONFIG_rdValue;
                    hsioBigRegister -> ReadRegister (hsio_slot, SYNCBUS_ENABLE, &reg_SYNCBUS_ENABLE_rdValue);
                    TR_DEBUG3 (EV_HSIO_DEBUG, BIT_24, 0, "        HSIO_PR_TRIGGER_CONNECT::connect_serdes_trigger (...): Read hsioBigRegister (slot=%d, reg=%d, value=0x%08x)", hsio_slot, SYNCBUS_ENABLE, reg_SYNCBUS_ENABLE_rdValue);
                    hsioBigRegister -> ReadRegister (hsio_slot, SYNCBUS_RECEIVE_CONFIG, &reg_SYNCBUS_RECEIVE_CONFIG_rdValue);
                    TR_DEBUG3 (EV_HSIO_DEBUG, BIT_24, 0, "        HSIO_PR_TRIGGER_CONNECT::connect_serdes_trigger (...): Read hsioBigRegister (slot=%d, reg=%d, value=0x%08x)", hsio_slot, SYNCBUS_RECEIVE_CONFIG, reg_SYNCBUS_RECEIVE_CONFIG_rdValue);
                }
            } // if ((sync_line_per_sd[hsio_sd0_index] != 0) || (sync_line_per_sd[hsio_sd1_index] != 0))
        } // for (int hsio_index = 0 ...
        TR_DEBUG0 (EV_HSIO_DEBUG, BIT_1, 0, "        HSIO_PR_TRIGGER_CONNECT::connect_serdes_trigger (...) Done  Step 3" );
    } // if (status == true)
    // Update the syncRef property cache
    utl_IPinMLIter    pinIter2;
    for (pinIter2 = pins.Begin (); !pinIter2.End (); pinIter2++) {
        int hsio_normalized_resource = (*pinIter2).GetInstance();
        int hsio_normalized_resource_mate = hsio_normalized_resource ^ 0x01;
        TriggerStatusPropertyPtr -> SetCache (hsio_normalized_resource, CONNECT_ON);
        TriggerStatusPropertyPtr -> SetCache (hsio_normalized_resource_mate, CONNECT_ON);
        TriggerSyncRefPropertyPtr -> SetCache (hsio_normalized_resource, syncRefName);
        TriggerSyncRefPropertyPtr -> SetCache (hsio_normalized_resource_mate, syncRefName);
    }
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_0, 0, "Exit HSIO_PR_TRIGGER_CONNECT::connect_serdes_trigger (...) = %d", status);

    if( sync_line_per_sd )
        delete []sync_line_per_sd;
    return (status);
} // HSIO_PR_TRIGGER_CONNECT::connect_serdes_trigger()

bool HSIO_PR_TRIGGER_CONNECT::disconnect_serdes_trigger(const utl_IPinML& pins)
{
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_0, 0, "Enter HSIO_PR_TRIGGER_CONNECT::disconnect_serdes_trigger ()");
    bool status = true;
    int hsio_resource = NO_MORE_RESOURCES;
    // Step 1 : Identify the SD to be disconnected
    // Note   : No need to write the BI_BD_SB_EN (SYNCBUS_ENABLE), BI_BD_SB_RCV_CNFG (SYNCBUS_RECEIVE_CONFIG).
    //          Simply disable the SD from listening to the trigger signal.
    // Iterate thru the TX test channels
    HsioIterator TxHsioSDIter (pins, HsioIterator::hsio_resource_grp_16_tx, UTL::ACTIVE_SITES);
    while ((hsio_resource = TxHsioSDIter.Next()) != NO_MORE_RESOURCES) {
        int hsio_slot = TxHsioSDIter.GetBoardSlot();
        int hsio_sd_index = HSIOSupport::ConvertResourceToSdIndex (hsio_resource);
        int cached_sd_syncline = getSDSyncLine(hsio_sd_index);
        int tx_sync_line = cached_sd_syncline & HSIO_TX_SYNCBUS_LINES;
        // check sync_line
        if (tx_sync_line == 0) {
            continue; // This Tx SD is not connected to SyncBus
        } // if (tx_sync_line == 0)
        // Update the cache to mark Tx SD no longer connected to sync_bus
        setSDSyncLine(hsio_sd_index, (cached_sd_syncline & HSIO_RX_SYNCBUS_LINES));
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "        HSIO_PR_TRIGGER_CONNECT::disconnect_serdes_trigger (SetSDSyncLine-TX): (sd_index=%d, value=0x%08x)", hsio_sd_index, (cached_sd_syncline & HSIO_RX_SYNCBUS_LINES));
        evReg.Write(STRIGCTRL, hsio_resource, DISABLE_TX_TRIGGER);
        TR_DEBUG3 (EV_HSIO_DEBUG, BIT_24, 0, "        HSIO_PR_TRIGGER_CONNECT::disconnect_serdes_trigger (TX): Write (reg=%d, tch=%d, value=0x%08x)", STRIGCTRL, hsio_resource, DISABLE_TX_TRIGGER);
    } // while ((hsio_resource = TxHsioSDIter.Next ()) != NO_MORE_RESOURCES)
    // Iterate thru the RX test channels
    HsioIterator RxHsioSDIter (pins, HsioIterator::hsio_resource_grp_16_rx, UTL::ACTIVE_SITES);
    while ((hsio_resource = RxHsioSDIter.Next()) != NO_MORE_RESOURCES) {
        int hsio_slot = RxHsioSDIter.GetBoardSlot();
        int hsio_sd_index = HSIOSupport::ConvertResourceToSdIndex (hsio_resource);
        int cached_sd_syncline = getSDSyncLine(hsio_sd_index);
        int rx_sync_line = (cached_sd_syncline & HSIO_RX_SYNCBUS_LINES) >> HSIO_RX_SYNCBUS_OFFSET;
        // check sync_line
        if (rx_sync_line == 0) {
            continue; // This Rx SD is not connected to SyncBus
        } // if (rx_sync_line == 0)
        // Update the cache to mark Rx SD no longer connected to sync_bus
        setSDSyncLine(hsio_sd_index, (cached_sd_syncline & HSIO_TX_SYNCBUS_LINES));
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "        HSIO_PR_TRIGGER_CONNECT::disconnect_serdes_trigger (SetSDSyncLine-RX): (sd_index=%d, value=0x%08x)", hsio_sd_index, (cached_sd_syncline & HSIO_TX_SYNCBUS_LINES));
        evReg.Write(STRIGCTRL, hsio_resource, DISABLE_RX_TRIGGER);
        TR_DEBUG3 (EV_HSIO_DEBUG, BIT_24, 0, "        HSIO_PR_TRIGGER_CONNECT::disconnect_serdes_trigger (RX): Write (reg=%d, tch=%d, value=0x%08x)", STRIGCTRL, hsio_resource, DISABLE_RX_TRIGGER);
    } // while ((hsio_resource = RxHsioSDIter.Next ()) != NO_MORE_RESOURCES)
    // Update the syncRef property cache
    utl_IPinMLIter    pinIter2;
    for (pinIter2 = pins.Begin (); !pinIter2.End (); pinIter2++) {
        int hsio_normalized_resource = (*pinIter2).GetInstance();
        int hsio_normalized_resource_mate = hsio_normalized_resource ^ 0x01;
        TriggerStatusPropertyPtr -> SetCache (hsio_normalized_resource, CONNECT_OFF);
        TriggerStatusPropertyPtr -> SetCache (hsio_normalized_resource_mate, CONNECT_OFF);
        TriggerSyncRefPropertyPtr -> SetCache (hsio_normalized_resource, "");
        TriggerSyncRefPropertyPtr -> SetCache (hsio_normalized_resource_mate, "");
   }

    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_0, 0, "Exit HSIO_PR_TRIGGER_CONNECT::disconnect_serdes_trigger (...) = %d", status);
    return (status);
} // HSIO_PR_TRIGGER_CONNECT::disconnect_serdes_trigger()

int HSIO_PR_TRIGGER_CONNECT::getSDSyncLine (int hsio_sd_index) const
{
    int sync_line = 0;
    if ((hsio_sd_index >= 0) && (hsio_sd_index < m_MaxSdPerSystem)) {
        sync_line = _SDSyncLine [hsio_sd_index];
    } // if ((hsio_sd_index >= 0) && (hsio_sd_index < m_MaxSdPerSystem))
    return (sync_line);
} // HSIO_PR_TRIGGER_CONNECT::getSDSyncLine()

void HSIO_PR_TRIGGER_CONNECT::setSDSyncLine (int hsio_sd_index, int sync_line)
{
    if ((hsio_sd_index >= 0) && (hsio_sd_index < m_MaxSdPerSystem)) {
        _SDSyncLine [hsio_sd_index] = sync_line;
    } // if ((hsio_sd_index >= 0) && (hsio_sd_index < m_MaxSdPerSystem))
} // HSIO_PR_TRIGGER_CONNECT::setSDSyncLine()

bool HSIO_PR_TRIGGER_CONNECT::getTriggerSelects (int *trigger, int sd_sync_line0, int sd_sync_line1, bool displayError)
// getTriggerSelects () - Consolidate the trigger sync lines to use.
{
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_2, 0, "Enter     HSIO_PR_TRIGGER_CONNECT::getTriggerSelects ()");
    bool status = true;
    int allSyncLines = 0;

    *trigger = -1;
    *(trigger + 1) = -1;

    // Consolidate the sync lines
    allSyncLines  = sd_sync_line0 & HSIO_TX_SYNCBUS_LINES;
    allSyncLines |= sd_sync_line1 & HSIO_TX_SYNCBUS_LINES;
    allSyncLines |= (sd_sync_line0 & HSIO_RX_SYNCBUS_LINES) >> HSIO_RX_SYNCBUS_OFFSET;
    allSyncLines |= (sd_sync_line1 & HSIO_RX_SYNCBUS_LINES) >> HSIO_RX_SYNCBUS_OFFSET;
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_2, 0, "          HSIO_PR_TRIGGER_CONNECT::getTriggerSelects () - allSyncLines 0x%08x", allSyncLines);

    // Determine how many sync lines we are listening to.
    int syncCount = 0;
    for (int i = 0; i < HSIO_MAX_SYNC_LINES; i++) {
        if ((allSyncLines & (1 << i)) != 0) {
            if (syncCount < HSIO_MAX_TRIGGER_INPUT) {
                // Fill in the Trigger line we are listening to.
                TR_DEBUG1 (EV_HSIO_DEBUG, BIT_2, 0, "          HSIO_PR_TRIGGER_CONNECT::getTriggerSelects () - triggerSyncLine %d", (i));
                *trigger++ = (i);
                syncCount++;
            } else {
                // Put out an error message
                EV_String errorStr;
                errorStr.sprintf ("Too many trigger sync lines to listen for (%d).  The maximum number of trigger sync lines is %d", syncCount, HSIO_MAX_TRIGGER_INPUT);
                UTL_ReportError (UTL_ERR_INTERNAL, errorStr.getString (), NO_SITES, UTL_VOID, __FILE__, __LINE__);
                status = false;
            }
        }
    }
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_2, 0, "          HSIO_PR_TRIGGER_CONNECT::getTriggerSelects () - syncCount %d", syncCount);
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_2, 0, "Exit      HSIO_PR_TRIGGER_CONNECT::getTriggerSelects () = %d", status);
    return (status);
}

//-------------------------------------------------------------------------------
//-------------------------------------------------------------------------------

void HSIO_DRIVER::InitializeTrigger()
{
    propMgr = GetPropertyManager();

    // I.  Structure Properties
    RegisterProperty (TriggerConnectPropertyPtr = new HSIO_PR_TRIGGER_CONNECT(maxResourcesPerModule));

    // II.  Individual Properties.
    RegisterProperty (TriggerStatusPropertyPtr  = new HSIO_PR_TRIGGER_STATUS(maxResourcesPerModule));
    RegisterProperty (TriggerSyncRefPropertyPtr = new HSIO_PR_TRIGGER_SYNCREF(maxResourcesPerModule));

    if (TriggerConnectPropertyPtr == NULL) {
        UTL_ReportError (UTL_ERR_INTERNAL, "Internal error : Invalid hsio trigger connect property.", UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return;
    } // if (StatusSyncRefPropertyPtr == NULL)
    if (TriggerSyncRefPropertyPtr == NULL) {
        UTL_ReportError (UTL_ERR_INTERNAL, "Internal error : Invalid hsio trigger syncref property.", UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return;
    } // if (StatusSyncRefPropertyPtr == NULL)
    if (TriggerStatusPropertyPtr == NULL) {
        UTL_ReportError (UTL_ERR_INTERNAL, "Internal error : Invalid hsio trigger status property.", UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return;
    } // if (StatusStatusPropertyPtr == NULL)

}

