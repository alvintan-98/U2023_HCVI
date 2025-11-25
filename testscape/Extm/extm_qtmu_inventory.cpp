/************************************************************************************************
	extm_inventory.c	-	Inventory code to be implemented
	Copyright 2001-2010, LTX Corporation, Westwood, MA

*************************************************************************************************/

//--------------------------------------------------------------------------------------------------------------------
// INCLUDES
//--------------------------------------------------------------------------------------------------------------------
#include "qtmu/extm_wrapper_auto.h"
#include "extm_qtmu_driver.h"
#include "extm_tm_types.h"
#include "IDrivers.h"
#include "SystemInit.h"
#include "InitTester.h"
#include "StepBusIo.h"
#include "Qtmu/Qtmu.h"

//--------------------------------------------------------------------------------------------------------------------
// GLOBAL
//--------------------------------------------------------------------------------------------------------------------
CHANNEL_MAP qtmu_map[QTMU_MAX_INPUTS];
CHANNEL_MAP *cmap = NULL;

unsigned short MaxQtmuChannels;

//--------------------------------------------------------------------------------------------------------------------
// EXTERNAL REFERENCES 
//--------------------------------------------------------------------------------------------------------------------
extern bool           ConfigDriver (unsigned short tm);


//--------------------------------------------------------------------------------------------------------------------
// LoadBoardList
// This is a unique LoasBoardList to accomdate the qtmu resources
//--------------------------------------------------------------------------------------------------------------------
unsigned short LoadBoardList(const char *driverId, CHANNEL_MAP **cmap)
{
  // local variables
  FILE            *pf = NULL;
  unsigned short  bp;
  unsigned short  pnpb;
  unsigned short  board[128];
  unsigned short  bnum;
  unsigned short  b,p,l;
  char            driverID[10];
  char            string[1024];
  char            buffer[64];
  char            dir[1024];
  char            cfgname[2048];
  char            *ltx_extmlib;

	
  EnvisionGetLtxDir (dir);

  // define config file based on tester type
  SYS_TYPE sys_type = StiIDriver::GetSysType();
  switch (sys_type)
  {
    case SYS_DMX:   sprintf (cfgname, "%s/cx/bin/ExtmStiDMX.cfg", dir); break;
    case SYS_COBRA: sprintf (cfgname, "%s/cx/bin/ExtmStiCXE.cfg", dir); break;
    case SYS_AMX:   sprintf (cfgname, "%s/cx/bin/ExtmStiAMX.cfg", dir); break;
    case SYS_MX:    sprintf (cfgname, "%s/cx/bin/ExtmStiMX.cfg", dir); break;
    case SYS_MX20C: sprintf (cfgname, "%s/cx/bin/ExtmStiMX20C.cfg", dir); break;
    default:        sprintf (cfgname, "%s/cx/bin/ExtmSti.cfg", dir);    break;
  }

  // check for file
  if (( pf = fopen (cfgname, "r") ) == NULL)
  {
    printf ("EXTM FATAL ERROR: Unable to open config file (%s).\n", cfgname);
    return 0;
  }

  // parses file
  while (!feof(pf))
  {
    if (fgets (string, 1024, pf) == NULL)
    {
      printf ("EXTM FATAL ERROR: Unable to read config file.\n");
      fclose (pf);
      return 0;
    }

    bp = 0;
    while (driverId[bp] != '\0')
    {
      if (toupper(string[bp]) != toupper(driverId[bp]))
        break;
      bp++;
    }
    if (driverId[bp] != '\0')
      continue;

    /* Driver configuration found... */
    while (! isdigit(string[bp]))
      bp++;

    pnpb = 0;
    //I think this is the channels per board...the QTMU has 12 not 4 (4 is in the cfg file).
    while (isdigit(string[bp]))
    {
      pnpb *= 10; pnpb += (string[bp] - '0');
      bp++;
    }

      //pnpb *= 3;    //4 channels per board seen in cfg file * 3 resources per channel = 12 signals per board. 
    //this is not true  since for each channel  local_extm_get_inventory allocates start stop and trigger 
    // but we need to change the qtmu_map size to work for all 384 current channels
    
    if (pnpb == 0 || pnpb > 64)
    {
      printf ("EXTM FATAL ERROR: Unable to load \"pins per board\" value for \"%s\".\n", driverId);
      fclose (pf);
      return 0;
    }

     // printf ("DEBUG: Got PNPB Number for %s - %d.\n", driverId, pnpb);

    /* Load board list */
    bnum = 0;
    while (true)
    {
      while (! isdigit(string[bp]))
      {
        if (string[bp] == '\0')
        {
          /* Ok, let's finish this one... */

          (*cmap) = (CHANNEL_MAP *) malloc (sizeof(CHANNEL_MAP) * bnum * pnpb );

          l = 0;

          for (b = 0; b < bnum; b++)
            for (p = 0; p < pnpb; p++)
            {
              (*cmap)[l].slot = board[b];
              (*cmap)[l].pin = p+1;
              l++;
            }
      fclose (pf);
          return(l);
        }

        bp++;
      }

      board[bnum] = 0;

      while (isdigit(string[bp]))
      {
        board[bnum] *= 10; board[bnum] += (string[bp] - '0');
        bp++;
      }

      if (board[bnum] == 0 || board[bnum] > 128)
      {
        printf ("EXTM FATAL ERROR: Invalid board number (%d) found for \"%s\".\n", board[bnum], driverId);
        fclose (pf);
        return 0;
      }

     // printf ("DEBUG: Got board number %d for %s.\n", board[bnum], driverId );

      bnum++;
    }

    printf ("***************** YOU SHOULD NOT BE HERE!!!! ***************************\n");
    fclose (pf);
    return 0;
  }

  printf ("EXTM FATAL ERROR: Unable to locate configuration for \"%s\".\n", driverId);
  fclose (pf);

  return 0;
}


/*	Get inventory information	*/

int local_extm_get_inventory(unsigned long *num_boards, EXTM_BOARD_ENTRY *board_info_array)
{
  // local variables
  QtmuBoard *qtmu_board;
  short     slot, chan;

  *num_boards = 0;
  for (slot = 0 ; slot < OEM_TOTAL_SLOTS ; slot++) {
    qtmu_board = (QtmuBoard *)GetTestHeadBoard(slot, TH_SLOT_QTMU);
    
    if (qtmu_board)  {
      // fill the board_info_array structure
      board_info_array[*num_boards].crate = 101;
      board_info_array[*num_boards].slot  = slot; 
      board_info_array[*num_boards].pfx   = atoi(qtmu_board->GetEEProm().GetPartNumber());
      board_info_array[*num_boards].id    = atoi(&(qtmu_board->GetEEProm().GetPartNumber()[4]));
      board_info_array[*num_boards].var   = atoi(qtmu_board->GetEEProm().GetBoardVersion());
      board_info_array[*num_boards].rev   = qtmu_board->GetEEProm().GetBoardRevision()[0]*256+
                                            qtmu_board->GetEEProm().GetBoardRevision()[1];
      // mark board as present
        for (chan = 0 ; chan < MaxQtmuChannels ; chan++) {
          if (cmap[chan].slot == board_info_array[*num_boards].slot) {
            for (int sig = 0; sig < QTMU_SIGNAL_INPUTS_PER_CHANNEL; sig++) {
              int qtmu_channel = ((chan/QTMU_CHANNELS_PER_BOARD)*QTMU_SIGNAL_INPUTS_PER_BOARD)+(chan%QTMU_CHANNELS_PER_BOARD)*QTMU_SIGNAL_INPUTS_PER_CHANNEL+sig;
              qtmu_map[qtmu_channel].slot = cmap[chan].slot;
              qtmu_map[qtmu_channel].pin  = (chan%QTMU_CHANNELS_PER_BOARD)*QTMU_SIGNAL_INPUTS_PER_CHANNEL+sig+1;
            }   
            for (int trg = 0; trg < QTMU_TRIGGER_INPUTS_PER_CHANNEL; trg++) {
              int qtmu_channel = QTMU_MAX_SIGNAL_INPUTS + chan + trg;
              qtmu_map[qtmu_channel].slot = cmap[chan].slot;
              qtmu_map[qtmu_channel].pin  = (chan%QTMU_CHANNELS_PER_BOARD)+QTMU_SIGNAL_INPUTS_PER_BOARD+trg+1;
              
            }   
          }
        }
        // increment number of boards
        (*num_boards)++;   
    }   
  }

  return EXTM_PASS;
}

/*	Send user config information to the instrument	*/

int local_extm_send_user_config(unsigned long *num_boards, EXTM_BOARD_ENTRY *board_info_array)
{
  // local variables
  unsigned short board;
  unsigned short chan;
  
  // clear aux map
  for (chan = 0 ; chan < QTMU_MAX_INPUTS; chan++) {
    qtmu_map[chan].slot = 0;
    qtmu_map[chan].pin = 0;
  }

  // load channel map
  if ( ( MaxQtmuChannels = LoadBoardList("qtmu", &cmap) ) == 0)
  {
    StiTraceForEnvision("ERROR LoadBoardList()");
    return true;
  }
  
  // check if we are in simulator mode
  if (EXTM_SIM) {
    // get inventory information
    for (board = 0 ; board < *num_boards ; board++) {
      if ((board_info_array[board].pfx == 974) && (board_info_array[board].id == 1045 ||  board_info_array[board].id == 1111 )) {
        for (chan = 0 ; chan < MaxQtmuChannels ; chan++) {
          if (cmap[chan].slot == board_info_array[board].slot) {
            for (int sig = 0; sig < QTMU_SIGNAL_INPUTS_PER_CHANNEL; sig++) {
              int qtmu_channel = ((chan/QTMU_CHANNELS_PER_BOARD)*QTMU_SIGNAL_INPUTS_PER_BOARD)+(chan%QTMU_CHANNELS_PER_BOARD)*QTMU_SIGNAL_INPUTS_PER_CHANNEL+sig;
              qtmu_map[qtmu_channel].slot = cmap[chan].slot;
              qtmu_map[qtmu_channel].pin  = (chan%QTMU_CHANNELS_PER_BOARD)*QTMU_SIGNAL_INPUTS_PER_CHANNEL+sig+1;
            }// for (int sig = 0; sig < QTMU_SIGNAL_INPUTS_PER_CHANNEL; sig++)
            for (int trg = 0; trg < QTMU_TRIGGER_INPUTS_PER_CHANNEL; trg++) {
              int qtmu_channel = QTMU_MAX_SIGNAL_INPUTS + chan + trg;  
              qtmu_map[qtmu_channel].slot = cmap[chan].slot;
              qtmu_map[qtmu_channel].pin  = (chan%QTMU_CHANNELS_PER_BOARD)+QTMU_SIGNAL_INPUTS_PER_BOARD+trg+1;
            }//for (int trg = 0; trg < QTMU_TRIGGER_INPUTS_PER_CHANNEL; trg++)
          }//if (cmap[chan].slot == board_info_array[board].slot) {
        }//for (chan = 0 ; chan < MaxQtmuChannels ; chan++) {
      }//if ((board_info_array[board].pfx == 974) && (board_info_array[board].id == 1045 ||  board_info_array[board].id == 1111 )) {
    }//for (board = 0 ; board < *num_boards ; board++) {
    
    
    // configure driver
    LoadEmulationList(*num_boards, board_info_array);
    ConfigDriver(TM_EXTM_21);
  }

  return EXTM_PASS;
}

int qtmu_load_program()
{

    Qtmu *qtmu = (Qtmu *) GetIDriverPointer(TH_SLOT_QTMU);
  
    if (qtmu) 
    {
         qtmu->StoreChannelMap(qtmu_map, QTMU_MAX_INPUTS, TH_SLOT_QTMU);   
	}
    return EXTM_PASS;


  return EXTM_FAULT;    
}

