
#include "SystemInit.h"
#include "InitTester.h"

#include <stdio.h>
#include <dlfcn.h>

int main (int argc , char *argv[])

{
  char tester_name[128];

  char dir_name[2048];
  char filename[2048];
  char boardName[2048];  
  int slot;
  CStdioFile file;

  if ( (argc < 2) || (strstr( argv[ 1 ], "-h" ) != NULL) ) 
  {
      printf("Format: caldump <tester-name> <slot-number> <board-name>\n");
      printf("                    or\n");
      printf("Format: caldump <tester-name> <slot-number> <board-name> <file-name>\n\n");
      return 0;
  }

  if (argc < 4)
  {
      printf("\nNot enough arguments. Aborting....\n\n");
      printf("Format: caldump <tester-name> <slot-number> <board-name>\n\n");
      return -1;
  }

  strcpy (tester_name, argv[1]);

  if (sscanf(argv[2],"%d",&slot) == 0)
  {
      printf("Cannot read slot number. Aborting.\n");
      return 0;
  }

  strcpy (boardName, argv[3]);

  if (argc > 4) 
  {
      strcpy (filename, argv[4]);
  }
  else
  {
      sprintf(filename,"cal-%d.txt",slot);
  }

  file.open(filename, std::ios::out | std::ios::binary);

  sprintf(dir_name,"/ltx/testers/%s/calfiles/",tester_name);
  EnvisionSetInventoryDir(dir_name);

  sprintf(dir_name,"/ltx/testers/%s/calfiles/cx_data/",tester_name);
  EnvisionSetCalibrationDir(dir_name);

  sprintf(dir_name,"/ltx/testers/%s/calfiles/cx_var/",tester_name);
  EnvisionSetLocalVarDir(dir_name);

  sprintf(dir_name,"/ltx/testers/%s/dlog/",tester_name);
  EnvisionSetDlogDir(dir_name);

  StiInstrumentConfig testerConfig;
  ReadTesterConfigFile  (testerConfig);

  TESTHEAD_SLOT_TYPE slotType = testerConfig.BoardStringToType(boardName);

  if (slotType == TH_SLOT_EMPTY)
  {
      printf("Cannot recognize slot type. Aborting.\n");
      return 0; 
  }
  testerConfig.MakeTHBoard(slot, slotType);
//         testerConfiguration.SetTHBoardBoardId(i, boardId);


  CArchive ar; 
  ar.SetStoring(FALSE);
  testerConfig.SerializeTHBoard(slot, ar);


  if (testerConfig.GetTHBoardPtr(slot))
  {
      (testerConfig.GetTHBoardPtr(slot))->SerializeCalTextOut(file);
  }
  else
  {
      printf("Slot %d is empty.\n",slot);
  }

  file.close();
  
  return 0;
}
