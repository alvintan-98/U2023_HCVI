//--------------------------------------------------------------------------------------------------------------------
// extm_awghr_inventory.c
//--------------------------------------------------------------------------------------------------------------------
// 
//--------------------------------------------------------------------------------------------------------------------



//--------------------------------------------------------------------------------------------------------------------
// INCLUDES
//--------------------------------------------------------------------------------------------------------------------
// C library
#include <stdlib.h>

// wrapper
#include "awghsb/extm_wrapper_auto.h"
/*	add files to be included here if needed	*/

#include "IDrivers.h"
#include "InitTester.h"
#include "extm_awghsb.h"
#include "extm_tm_types.h"
#include "SystemInit.h"

//--------------------------------------------------------------------------------------------------------------------
// GLOBAL
//--------------------------------------------------------------------------------------------------------------------
CHANNEL_MAP awghsb_map[AWGHSB_MAX_CHANS];
CHANNEL_MAP *cmap = NULL;

unsigned short MaxAwgHsbChannels;


//--------------------------------------------------------------------------------------------------------------------
// EXTERNAL REFERENCES 
//--------------------------------------------------------------------------------------------------------------------
extern bool           ConfigDriver(unsigned short tm);

//--------------------------------------------------------------------------------------------------------------------
// DUPLICATED FUNCTION extm_dsphr_common.cpp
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
//  ltx_extmlib=getenv ("LTX_EXTMLIB");
//  if (ltx_extmlib == 0)
    //sprintf(dir,"%s/extm/cx/bin/",ltx_path);
    //sprintf(dir,"/ltx/extm/cx/bin/");
//  else
//    sprintf(dir,"%s/cx/bin/",ltx_extmlib);

  // define config file based on tester type
  SYS_TYPE sys_type = StiIDriver::GetSysType();
  switch (sys_type)
  {
    case SYS_DMX:   sprintf (cfgname, "%s/cx/bin/ExtmStiDMX.cfg", dir); break;
    case SYS_COBRA: sprintf (cfgname, "%s/cx/bin/ExtmStiCXE.cfg", dir); break;
    case SYS_AMX:   sprintf (cfgname, "%s/cx/bin/ExtmStiAMX.cfg", dir); break;
    case SYS_MX:    sprintf (cfgname, "%s/cx/bin/ExtmStiMX.cfg", dir); break;
	case SYS_MX20C:    sprintf (cfgname, "%s/cx/bin/ExtmStiMX20C.cfg", dir); break;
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
    while (isdigit(string[bp]))
    {
      pnpb *= 10; pnpb += (string[bp] - '0');
      bp++;
    }

    if (pnpb == 0 || pnpb > 64)
    {
      printf ("EXTM FATAL ERROR: Unable to load \"pins per board\" value for \"%s\".\n", driverId);
      fclose (pf);
      return 0;
    }

	// 6/15/2006 Chuck Brooks Commented out debug message.  SPR 108100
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

          (*cmap) = (CHANNEL_MAP *) malloc (sizeof(CHANNEL_MAP) * bnum * pnpb);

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

	  // 6/15/2006 Chuck Brooks Commented out debug message.  SPR 108100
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
  if ( ( MaxAwgHsbChannels = LoadBoardList("awghsb", &cmap) ) == 0)
  {
    StiTraceForEnvision("ERROR LoadBoardList()");
    return true;
  }

  // clear map
  for (chan = 1 ; chan <= MaxAwgHsbChannels ; chan++)
  {
    awghsb_map[chan-1].slot = 0;
    awghsb_map[chan-1].pin = 0;
  }

  // check if we are in simulator mode
  if (EXTM_SIM == 1)
  {
    // mark boards as present 
    for (board = 0 ; board < *num_boards ; board++)
      if (((board_info_array[board].pfx == 974) && (board_info_array[board].id == 1005)) ||
          ((board_info_array[board].pfx == 974) && (board_info_array[board].id == 1157)))
        for (chan = 1 ; chan <= MaxAwgHsbChannels ; chan++)
          if (cmap[chan-1].slot == board_info_array[board].slot)
          {
            awghsb_map[chan-1].slot = cmap[chan-1].slot;
            awghsb_map[chan-1].pin = cmap[chan-1].pin;
          }

    // configure driver
    LoadEmulationList (*num_boards, board_info_array);
    ConfigDriver(TM_EXTM_27);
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
  StiAwgHsbBoard *awghsb_board;
  short         slot, chan;

  *num_boards = 0;
  StiAwgHsb* awghsb = (StiAwgHsb*) GetIDriverPointer (TH_SLOT_AWGHSB);
  if(awghsb == NULL)
      return EXTM_FAULT;
  for (slot = 0 ; slot < OEM_TOTAL_SLOTS ; slot++)
  {
    awghsb_board = (StiAwgHsbBoard *)awghsb->GetBoard(slot);
    if (awghsb_board)
    {
      // fill the board_info_array structure
      board_info_array[*num_boards].crate = 101;
      board_info_array[*num_boards].slot  = slot;
      board_info_array[*num_boards].pfx   = atoi(awghsb_board->GetEEProm().GetPartNumber());
      board_info_array[*num_boards].id    = atoi(&(awghsb_board->GetEEProm().GetPartNumber()[4]));
      board_info_array[*num_boards].var   = atoi(awghsb_board->GetEEProm().GetBoardVersion());
      board_info_array[*num_boards].rev   = awghsb_board->GetEEProm().GetBoardRevision()[0]*256+
                                            awghsb_board->GetEEProm().GetBoardRevision()[1];

      // increment number of boards
      (*num_boards)++;

      // mark board as present
      for (chan = 1 ; chan <= MaxAwgHsbChannels ; chan++)
        if (cmap[chan-1].slot == slot)
        {
          awghsb_map[chan-1].slot = cmap[chan-1].slot;
          awghsb_map[chan-1].pin = cmap[chan-1].pin;
        }
    }
  }
  return EXTM_PASS;
}

int awghsb_load_program()
{
    StiAwgHsb* awghsb = (StiAwgHsb*) GetIDriverPointer (TH_SLOT_AWGHSB);
    if(awghsb)
    {
        awghsb->StoreChannelMap(awghsb_map, MaxAwgHsbChannels, TH_SLOT_AWGHSB);
        return EXTM_PASS;
    }
    return EXTM_FAULT;
}

