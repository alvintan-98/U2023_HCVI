#include <stdio.h>
#include "SystemInit.h"

DRIVER_API int PerfomanceTest();

main (int argc , char *argv[])
{
 
	char tester_name[128];
	char dir_name[128];

  if (argc<2)
  {
		printf("Not enough arguments.Aborting.\n");
		return -1;
  }
  strcpy (tester_name, argv[1]);



  sprintf(dir_name,"/ltx/testers/%s/calfiles/",tester_name);
  EnvisionSetInventoryDir(dir_name);

  sprintf(dir_name,"/ltx/testers/%s/calfiles/cx_data/",tester_name);
  EnvisionSetCalibrationDir(dir_name);
  
  EnvisionSetPatternDir("/ltx/extm/cx/bin/patterns/");

  
  SystemStartup();
  PerfomanceTest();

}
