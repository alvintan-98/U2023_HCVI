#include "../../Core/OemTester/SbaBoard.h"
#include "../../Core/SolarisPort/TestExec.h"
#include "../../Maintenance/MeterChecker/CheckMeter.h"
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

  if (!MeterCheck(0,0))
	printf("MeterCheck failed.\n");
  else
	printf("MeterCheck passed.\n");

  if (fp)
	  fclose(fp);

  return 0;
}

