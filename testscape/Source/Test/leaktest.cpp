#include "SystemInit.h"
#include <stdio.h>
#include <dlfcn.h>


main (int argc , char *argv[])
{
	char tester_name[128];
	char dir_name[256];
	char t;

	int i;
    unsigned long abort_flag = 0;
     void       *handle;
     int        (*fptr)(int,int,unsigned long *);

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

  sprintf(dir_name,"/ltx/extm/cx/bin/patterns/");
  EnvisionSetPatternDir (dir_name);

	scanf("%c",&t);
	for (i=0;i<10000;i++)
	{
	  SystemStartup();
    handle = dlopen("DsqChecker", RTLD_NOW);

    if( handle == NULL )
    {
        printf("dlopen failed to open file, error: %s\n", dlerror());
        return (1);
    }
	fptr = (int (*)(int,int,unsigned long *))dlsym(handle, "UnixEntry");
     if (fptr == NULL)
        {
                printf("did not find fptr %s \n", "UnixEntry");
                dlclose(handle);
                return (1);
        }

     /* invoke function, passing args ... */
     (*fptr)(0, CCV_CHECKER, &abort_flag);
     dlclose (handle);
	  SystemShutdown();
	  
	  printf("\n Loop run %d \n",i+1);
	  if (i>=5)
		scanf("%c",&t);
	}
  
  return 0;
}
