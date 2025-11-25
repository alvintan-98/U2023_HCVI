#include "../Core/SolarisPort/TestExec.h"
//#include "../IDrivers/Sba/SbaStepBusIo.h"
#include <stdio.h>
#include "../IDrivers/Sba/Sba.h"
#include "StepDll.h"


main (int argc , char *argv[])
{
	int slot;
	int offset;
	STEPREG data;
	StiSba sba;

	SbiOpen();
	sba.InitializeStepBus(STEPBUS_1,0);
	if (argc==4)
	{
	  if (sscanf(argv[1],"%d",&slot)==0)
	  {
		  printf("Cannot read slot number. Aborting.");
		  return 0;
	  }
  	  if (sscanf(argv[2],"%x",&offset)==0)
	  {
		  printf("Cannot read offset. Aborting.");
		  return 0;
	  }
  	  if (sscanf(argv[3],"%hx",&data)==0)
	  {
		  printf("Cannot read data. Aborting.");
		  return 0;
	  }
		sba.WriteRegister(slot, offset, data);
		printf("slot:%d offset:%x data: %4x\n",slot, offset, data);
	}
	else
		printf("Usage: poke slot offset data\n");
  SbiClose ();
  return 0;
}
