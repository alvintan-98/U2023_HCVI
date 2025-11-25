#include "TestExec.h"
#include <stdio.h>
#include "Sba.h"
#include "StepDll.h"

extern ULONG WriteSbaRegister(UINT slot, UINT offset, STEPREG data);

main (int argc , char *argv[])
{
	int slot;
	int offset;
	STEPREG data;
	StiSba sba;

	SbiOpen();
	sba.InitializeStepBus(STEPBUS_1,0);
	if (argc==3)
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

	sba.ReadRegister(slot, offset, &data);
	printf("data: %4x\n",data);
	}
	else
		printf("Usage: peek slot offset \n");
  SbiClose ();
  return 0;
}
