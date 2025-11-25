//--------------------------------------------------------------------------------------------------------------------
// extm_awghr_inventory.c
//--------------------------------------------------------------------------------------------------------------------
// 
// 2004-12-13 jvf   SPR 95573      - fixed num_boards increment 
// 2004-05-05 jvf   SPR 81994      - update channel mapping for CXe
// 2003-12-05 jvf   SPR 80512      - provide support for both part numbers 
// 2003-09-12 jvf   SPR 77890      - change status display handling 
// 2003-02-26 jvf   SPR LTXun25827 - fix inventory implementation
//--------------------------------------------------------------------------------------------------------------------



//--------------------------------------------------------------------------------------------------------------------
// INCLUDES
//--------------------------------------------------------------------------------------------------------------------
// C library
#include <stdlib.h>

// wrapper
#include "extm_awghr_driver.h"
#include "extm_tm_types.h"

// driver
#include "StepBusIo.h"
#include "SystemInit.h"
#include "InitTester.h"
#include "DspHr/AwgHr.h"

//--------------------------------------------------------------------------------------------------------------------
// GLOBAL
//--------------------------------------------------------------------------------------------------------------------
CHANNEL_MAP awghr_map[AWGHR_MAX_CHANS];
CHANNEL_MAP *map = NULL;

unsigned short MaxAwgHrChannels;


//--------------------------------------------------------------------------------------------------------------------
// EXTERNAL REFERENCES 
//--------------------------------------------------------------------------------------------------------------------
extern bool           ConfigDriver(unsigned short tm);
extern unsigned short LoadBoardList(const char *driverId, CHANNEL_MAP **map);



//--------------------------------------------------------------------------------------------------------------------
// INVENTORY CALLS 
//--------------------------------------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------------------------------------
// LOCAL_EXTM_SEND_USER_CONFIG
//--------------------------------------------------------------------------------------------------------------------
// This routine is called once during restart (before local_extm_get_inventory) for both tester or simulator
// It contains the boards information from user_config file
//--------------------------------------------------------------------------------------------------------------------
int local_extm_send_user_config(unsigned long *num_boards, EXTM_BOARD_ENTRY *board_info_array)
{
  // local variables
  short board, chan, max_chans;

  // load channel map
  if ( ( MaxAwgHrChannels = LoadBoardList("awghr", &map) ) == 0)
  {
    StiTraceForEnvision("ERROR LoadBoardList()");
    return true;
  }

  // clear map
  for (chan = 1 ; chan <= MaxAwgHrChannels ; chan++)
  {
    awghr_map[chan-1].slot = 0;
    awghr_map[chan-1].pin = 0;
  }

  // check if we are in simulator mode
  if (EXTM_SIM == 1)
  {
    // mark boards as present 
    for (board = 0 ; board < *num_boards ; board++)
      if (((board_info_array[board].pfx == 974) && (board_info_array[board].id == 239)) ||
          ((board_info_array[board].pfx == 865) && (board_info_array[board].id == 2287)))
        for (chan = 1 ; chan <= MaxAwgHrChannels ; chan++)
          if (map[chan-1].slot == board_info_array[board].slot)
          {
            awghr_map[chan-1].slot = map[chan-1].slot;
            awghr_map[chan-1].pin = map[chan-1].pin;
          }

    // configure driver
    LoadEmulationList (*num_boards, board_info_array);
    ConfigDriver(TM_EXTM_15);
  }

  return EXTM_PASS;
}


//--------------------------------------------------------------------------------------------------------------------
// LOCAL_EXTM_GET_INVENTORY
//--------------------------------------------------------------------------------------------------------------------
// This routine is called once during restart (after local_extm_send_user_config) only for tester
// The board info array should be populated
//--------------------------------------------------------------------------------------------------------------------
int local_extm_get_inventory(unsigned long *num_boards, EXTM_BOARD_ENTRY *board_info_array)
{
  // local variables
  StiAwgHRBoard *awghr_board;
  short         slot, chan;

  *num_boards = 0;
  for (slot = 0 ; slot < OEM_TOTAL_SLOTS ; slot++)
  {
    awghr_board = (StiAwgHRBoard *)GetTestHeadBoard(slot, TH_SLOT_AWGHR);
    if (awghr_board)
    {
      // fill the board_info_array structure
      board_info_array[*num_boards].crate = 101;
      board_info_array[*num_boards].slot  = slot;
      board_info_array[*num_boards].pfx   = atoi(awghr_board->GetEEProm().GetPartNumber());
      board_info_array[*num_boards].id    = atoi(&(awghr_board->GetEEProm().GetPartNumber()[4]));
      board_info_array[*num_boards].var   = atoi(awghr_board->GetEEProm().GetBoardVersion());
      board_info_array[*num_boards].rev   = awghr_board->GetEEProm().GetBoardRevision()[0]*256+
                                            awghr_board->GetEEProm().GetBoardRevision()[1];

      // increment number of boards
      (*num_boards)++;

      // mark board as present
      for (chan = 1 ; chan <= MaxAwgHrChannels ; chan++)
        if (map[chan-1].slot == slot)
        {
          awghr_map[chan-1].slot = map[chan-1].slot;
          awghr_map[chan-1].pin = map[chan-1].pin;
        }
    }
  }

  return EXTM_PASS;
}

int awghr_load_program()
{
    AwgHR* awghr = (AwgHR*) GetIDriverPointer (TH_SLOT_AWGHR);
    if(awghr)
    {
        awghr->StoreChannelMap(awghr_map, MaxAwgHrChannels, TH_SLOT_AWGHR);
        return EXTM_PASS;
    }
    return EXTM_FAULT;
}

