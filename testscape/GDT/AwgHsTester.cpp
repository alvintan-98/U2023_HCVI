#include <dlfcn.h>
#include <stdio.h>
#include <stdlib.h>
#include "SystemInit.h"
#include "AwgHsDemo.h"
#include <pthread.h>
#include "InitTester.h"

#define SIZE 1024
bool TesterInitFlag=false;

extern "C" void extm_write_dlog (double val, double hiVal, double loVal,
                                       const char * pUnits, const char * pInstrument, const char * pComment,
                                       unsigned long pTestID)
{
}
extern "C" void read_from_tester(char *buff)
{
}
//int tc_debug_flag                = 0;
//unsigned short driver_debug_flag = 0; 
//int head        
//                 = 1; /* For now always use head 1 */

char ta_buff[SIZE];
char ltx_path[SIZE]="/opt/ltx/ltx_os";
char tester_dir[SIZE];
int tester_init();

unsigned long * extm_abort_flag;


/* Tester Access Stuff */
void      *ta_handle = NULL;
int        ta_connected;
int        (*ta_connect_to_tester)(char *, int);
void       (*ta_write_to_tester)(char *buff);
void       (*ta_read_from_tester)(char *buff);
//void  write_to_tester(char *buff);
//void  read_from_tester(char *buff);
extern "C" void write_to_tester(char *);
extern "C" void read_from_tester(char *);


int tester_init()
{
  char buff[SIZE];
  char dir[512];
  char * ltx_extmlib;
  
    if (ta_handle == NULL)
      {
	sprintf(buff, "%s%s", ltx_path, "/sys/extm_ta.lib");
	ta_handle = dlopen(buff, RTLD_NOW);
	if(ta_handle == NULL)
	  {
	    printf("Unable to open extm_ta_lib\n");
	    (void) printf("     dlopen: %s\n", dlerror());
            return -1;
	  }
	else
	  {
	    printf("Opened extm_ta_lib\n");
	    
	    /* find the address of function and data objects */
	    ta_connect_to_tester = (int (*)(char *, int))dlsym(ta_handle, "connect_to_tester");
	    if (ta_connect_to_tester == NULL)
	      {
		printf("Unable to get symbol for ta_connect_to_tester\n");
		printf("    dlsym: %s\n", dlerror());
                return -1;
	      }
	    else
	      printf("Have symbol for ta_connect_to_tester\n");
	    
	    ta_write_to_tester = (void (*)(char *))dlsym(ta_handle, "write_to_tester");
	    if (ta_write_to_tester == NULL)
	      {
		printf("Unable to get symbol for ta_write_to_tester\n");
		printf("    dlsym: %s\n", dlerror());
                return -1;
	      }
	    else
	      printf("Have symbol for ta_write_to_tester\n");
	    
	    ta_read_from_tester = (void (*)(char *))dlsym(ta_handle, "read_from_tester");
	    if (ta_read_from_tester == NULL)
	      {
		printf("Unable to get symbol for ta_read_from_tester\n");
		printf("    dlsym: %s\n", dlerror());
                return -1;
	      }
	    else
	      printf("Have symbol for ta_read_from_tester\n");
	  }
      }


    if (ta_handle != NULL)
    	ta_connected = (*ta_connect_to_tester)(tester_name, 33);    
    if (ta_connected == true)
    {
        /* This is how we write to the dataviewer */
        sprintf(ta_buff, "GDT now connected to tester=%s\n",tester_name);
        write_to_tester(ta_buff);

	if ( !TesterInitFlag )
	{

	  ltx_extmlib=getenv ("LTX_EXTMLIB");// if LTX_EXTMLIB exists - use it to load pattertn files
	  if (ltx_extmlib == 0)
		sprintf(dir,"%s/extm/cx/bin/patterns/",ltx_path);
	  else
		sprintf(dir,"%s/cx/bin/patterns/",ltx_extmlib);

	  EnvisionSetPatternDir (dir);

	  if (ltx_extmlib == 0)
		sprintf(dir,"%s/extm/cx/cx_data/",ltx_path);
	  else
		sprintf(dir,"%s/cx/cx_data/",ltx_extmlib);

	  EnvisionSetVarDir (dir);


	  sprintf(dir,"%s/calfiles/cx_data/",tester_dir);
	  EnvisionSetCalibrationDir (dir);

	  sprintf(dir,"%s/calfiles/cx_var/",tester_dir);
	  EnvisionSetLocalVarDir (dir);

	  sprintf(dir,"%s/calfiles/",tester_dir);
	  EnvisionSetInventoryDir (dir);

	  sprintf(dir,"%s/dlog/",tester_dir);
	  EnvisionSetDlogDir (dir);

	  if (ltx_extmlib == 0)
		sprintf(dir,"%s/extm",ltx_path);
	  else
		sprintf(dir,"%s",ltx_extmlib);

	  EnvisionSetLtxDir (dir);



	  TesterInitFlag = true;
          return 0;
	}
    }
    else 
        return -1;
}


extern "C" void write_to_tester(char *buff)
{
  char * ptr=NULL, **ptrptr;
  unsigned long pTestID;
  unsigned long len;

	pthread_setcanceltype(PTHREAD_CANCEL_DEFERRED, NULL);
    if ((ta_write_to_tester == NULL) || (ta_connected == false))
        printf("Unable to get symbol for ta_write_to_tester\n");
    else 
        (*ta_write_to_tester)(buff);
}
/***************************************************************************
 ***                                                                     ***
 ***                  General Diagnostics Dispatcher                     ***
 ***                                                                     ***
 ***************************************************************************/



int wrapper_init (char *extm_path,  char *tester)
{

  strcpy(ltx_path, extm_path);

  strcpy(tester_name, tester);
  sprintf(tester_dir, "%s%s%s", ltx_path, "/testers/", tester_name);
  if(tester_init() ==-1)
    return -1;
  ConnectIDriversStandAlone();
  IsSystemStarted(); 
  return 0;

}
