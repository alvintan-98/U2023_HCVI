#include "SbaBoard.h"
#include "ViBoard.h"
#include "SystemInit.h"
#include <stdio.h>
#include <dlfcn.h>
#include "diag.h"

main (int argc , char *argv[])
{
	char tester_name[128];
	char diag_name[128];


	char check_name[128];
	char slot_name[128];
	char dlog_name[128];

	char dir_name[256];

	int slot;

	char entry_name[128];
	
	TESTHEAD_SLOT_TYPE board;
	VERIFY_TYPE check;

  int i,j,offset4;
  FILE * fp=NULL;
  char buf[2048];

  if (argc<3)
  {
    printf("\n\ncxdiag:   Argument List Is Empty.\n");
    printf("\nUsage:    cxdiag <tester_name> <Application_Name> <|check|cal|verify|> |slot_number|");
    printf("\nExample:  cxdiag fusion-cx-6 DigChecker check 6\n\n");
    return -1;
  }
  strcpy (tester_name, argv[1]);
  strcpy (diag_name, argv[2]);

  if (argc>3)
  {
	strcpy (check_name, argv[3]);
	
	j=0;
	while (strcmp(argv[3],checkTable[j].checkId) && strcmp("none",checkTable[j].checkId))
			j++;
	check=checkTable[j].checkType;
  }
  else
	  check=CCV_CHECKER;


  if (check==CCV_NC)
  {
	  strcpy(entry_name,argv[3]);
	  offset4=1;

	if (argc > 4)
	{
		j=0;
		while (strcmp(argv[4],checkTable[j].checkId) && strcmp("none",checkTable[j].checkId))
			j++;
		check=checkTable[j].checkType;
	}
	else
		check=CCV_CHECKER;
  }
  else 
  {
	  strcpy(entry_name,argv[2]);
	  offset4=0;
  }


   
  if (argc>offset4+4)
  {
	  if (strcmp(argv[offset4+4],"all")==0)
	  {
		  slot=0;
	  }
	  else
	  if (sscanf(argv[offset4+4],"%d",&slot)==0)
	  {
		  printf("Cannot read slot number. Aborting.\n");
		  return 0;
	  }
  }
  else
	  slot=0;
  if (argc>offset4+5)
  {
	  fp=fopen(argv[offset4+5],"w");
	  if (fp==NULL)
		printf("ERROR:Cannot open file %s for writing DLog\n",argv[2]);
	  else
		  SetDLogFile(fp);
  }


  sprintf(dir_name,"/ltx/testers/%s/calfiles/",tester_name);
  EnvisionSetInventoryDir(dir_name);

  sprintf(dir_name,"/ltx/testers/%s/calfiles/cx_data/",tester_name);
  EnvisionSetCalibrationDir(dir_name);

  sprintf(dir_name,"/ltx/testers/%s/calfiles/cx_var/",tester_name);
  EnvisionSetLocalVarDir(dir_name);

  sprintf(dir_name,"/ltx/testers/%s/dlog/",tester_name);
  EnvisionSetDlogDir(dir_name);

	char * extm_dir;  
	char pattern_file[256];

    extm_dir = getenv ("LTX_EXTMLIB");
    if (extm_dir == 0)
    {
        extm_dir = "/ltx/extm";
    }
    sprintf(pattern_file, "%s/cx/bin/patterns/", extm_dir);

  EnvisionSetPatternDir(pattern_file);
  
  sprintf(dir_name,"%s/cx/cx_data/", extm_dir);
  EnvisionSetVarDir(dir_name);

  SystemStartup();

  StartDiag(diag_name,slot,check);
  //ExecDiagEntry(diag_name,entry_name,slot,check);

  SystemShutdown();
  if (fp)
	  fclose(fp);
  return 0;
}
