#include "SbaBoard.h"
#include "DpcBoard.h"
#include "../../Core/SolarisPort/TestExec.h"
#include "../../Maintenance/DutSiteChecker/dutSiteChecker.h"
#include "dir.h"
#include <stdio.h>

main (int argc , char *argv[])
{
  int sbaslot;
  int slot;
  int i;
  FILE * fp=NULL;
  char buf[2048];

  EnvisionSetCalibrationDir(STI_CAL_DIR);
  EnvisionSetPatternDir(STI_PATTERN_DIR);

  sbaslot=1;
  slot=0;
  if (argc==2)
  {
	  fp=fopen(argv[1],"w");
	  if (fp==NULL)
		printf("ERROR:Can't open file %s for writing DLog",argv[2]);
	  else
		  SetDLogFile(fp);
  }
  SystemStartup();

  sprintf(buf,"\n");

  if (!DutSiteCheck(0,0))
	printf("DutSiteCheck failed.\n");
  else
	printf("DutSiteCheck passed.\n");

  if (fp)
	  fclose(fp);

  return 0;
}

