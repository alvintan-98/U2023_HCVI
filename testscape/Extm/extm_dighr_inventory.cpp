//--------------------------------------------------------------------------------------------------------------------
// extm_dighr_inventory.c
//--------------------------------------------------------------------------------------------------------------------
// 
// 2004-12-13 jvf   SPR 95573      - fixed num_boards increment 
// 2004-05-05 jvf   SPR 81994      - update channel mapping for CXe
// 2003-12-05 jvf   SPR 80512      - provide support for both part numbers
// 2003-09-12 jvf   SPR 77890      - change status display handling
// 2003-02-24 jvf   SPR LTXun25827 - fix inventory implementation
//--------------------------------------------------------------------------------------------------------------------


                                               
//--------------------------------------------------------------------------------------------------------------------
// INCLUDES
//--------------------------------------------------------------------------------------------------------------------
// C library
#include <stdlib.h>

// wrapper
#include "extm_dighr_driver.h"
#include "extm_tm_types.h"
// driver
#include "StepBusIo.h"
#include "SystemInit.h"

#include "DspHr/DigHr.h"
#include "InitTester.h"

                                               
//--------------------------------------------------------------------------------------------------------------------
// GLOBAL
//--------------------------------------------------------------------------------------------------------------------
CHANNEL_MAP dighr_map[DIGHR_MAX_CHANS];
CHANNEL_MAP *map = NULL;

unsigned short MaxDigHrChannels;


//--------------------------------------------------------------------------------------------------------------------
// EXTERNAL REFERENCES 
//--------------------------------------------------------------------------------------------------------------------
extern bool           ConfigDriver (unsigned short tm);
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
  short board, chan;

  // load channel map
  if ( ( MaxDigHrChannels = LoadBoardList("dighr", &map) ) == 0)
  {
    StiTraceForEnvision("ERROR LoadBoardList()");
    return true;
  }

  // clear aux map
  for (chan = 1 ; chan <= MaxDigHrChannels ; chan++)
  {
    dighr_map[chan-1].slot = 0;
    dighr_map[chan-1].pin = 0;
  }

  // check if we are in simulator mode
  if (EXTM_SIM == 1) 
  {
    // get inventory information
    for (board = 0 ; board < *num_boards ; board++)
      if (((board_info_array[board].pfx == 974) && (board_info_array[board].id = 240)) ||
          ((board_info_array[board].pfx == 865) && (board_info_array[board].id = 2288)))
        for (chan = 1 ; chan <= MaxDigHrChannels ; chan++)
          if (map[chan-1].slot == board_info_array[board].slot)
          {
            dighr_map[chan-1].slot = map[chan-1].slot;
            dighr_map[chan-1].pin = map[chan-1].pin;
          }

    // configure driver
    LoadEmulationList(*num_boards, board_info_array);
    ConfigDriver(TM_EXTM_14);
  }

  return EXTM_PASS;
}


//--------------------------------------------------------------------------------------------------------------------
// LOCAL_EXTM_GET_INVENTORY
//--------------------------------------------------------------------------------------------------------------------
// This routine is called once during restart (after local_extm_send_user_config) for tester only
// The board info array has to be filled with found hardware
//--------------------------------------------------------------------------------------------------------------------
int local_extm_get_inventory(unsigned long *num_boards, EXTM_BOARD_ENTRY *board_info_array)
{
  // local variables
  StiDigHRBoard *dighr_board;
  short         slot, chan;

  *num_boards = 0;
  for (slot = 0 ; slot < OEM_TOTAL_SLOTS ; slot++)
  {
    dighr_board = (StiDigHRBoard *)GetTestHeadBoard(slot, TH_SLOT_DIGHR);
    if (dighr_board)
    {
      // fill the board_info_array structure
      board_info_array[*num_boards].crate = 101;
      board_info_array[*num_boards].slot  = slot; 
      board_info_array[*num_boards].pfx   = atoi(dighr_board->GetEEProm().GetPartNumber());
      board_info_array[*num_boards].id    = atoi(&(dighr_board->GetEEProm().GetPartNumber()[4]));
      board_info_array[*num_boards].var   = atoi(dighr_board->GetEEProm().GetBoardVersion());
      board_info_array[*num_boards].rev   = dighr_board->GetEEProm().GetBoardRevision()[0]*256+
                                            dighr_board->GetEEProm().GetBoardRevision()[1];

      // increment number of boards
      (*num_boards)++;

      // mark board as present
      for (chan = 1 ; chan <= MaxDigHrChannels ; chan++)
        if (map[chan-1].slot == slot)
        {
          dighr_map[chan-1].slot = map[chan-1].slot;
          dighr_map[chan-1].pin = map[chan-1].pin;
        }
    }
  }

  return EXTM_PASS;
}

int dighr_load_program()
{
    DigHR* dighr = (DigHR*) GetIDriverPointer (TH_SLOT_DIGHR);
    if(dighr)
    {
        dighr->StoreChannelMap(dighr_map, MaxDigHrChannels, TH_SLOT_DIGHR);
        return EXTM_PASS;
    }
    return EXTM_FAULT;
}
