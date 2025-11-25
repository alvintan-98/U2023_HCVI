#include "../Core/SolarisPort/TestExec.h"
//#include "../IDrivers/Sba/SbaStepBusIo.h"
#include <stdio.h>
#include "../IDrivers/Sba/Sba.h"
#include "../IDrivers/DynamicDigital/Include/DsqSys.h"
#include "../IDrivers/DynamicDigital/Include/DsqSys.h"
#include "StepDll.h"

extern ULONG WriteSbaRegister(UINT slot, UINT offset, STEPREG data);

typedef enum
{
    SVM_MEM = 0,
    LVM_MEM
} MEM_TYPE;


int dsq_dump(int slot, MEM_TYPE mem_type, address_t addr, int count)
{
    register_t *data = NULL;
	int mod;
    DsqSys dsq_sys(slot);
    

	if (mem_type == SVM_MEM )
		mod=4;
	else
		mod=2;

    data = (register_t *) malloc (sizeof(register_t) * count * mod);

    if (mem_type == SVM_MEM)
      dsq_sys.SVM()->UnLoad (addr, count, data);
    else
      dsq_sys.LVM()->UnLoad (addr, count, data);

    //mem->UnLoad (addr, count, data);
    
    for (int i = 0; i < count*mod; i++)
    {
       	if ((i % mod) == 0)
			printf ("\n%04X",int (i / mod));
		
		printf ("\t%04X", data[i]);
    }

    free (data);
    printf ("\n");

    return 0;
}

main (int argc , char *argv[])
{
	//int slot;
	//int offset;
	
	int slot;
	MEM_TYPE mem_type;
	address_t addr;
	int count;

	int ret = 0;
	//STEPREG data;
	//Sba sba;

	SbiOpen();
	if (argc==5)
	{
	  if (sscanf(argv[1],"%d",&slot)==0)
	  {
		  printf("Cannot read slot number. Aborting.\n");
		  return 0;
	  }

	  if (strcmp(argv[2], "SVM")==0)
	    mem_type = SVM_MEM;
	  else
	  {
	    if (strcmp(argv[2], "LVM")==0)
	      mem_type = LVM_MEM;
	    else
	      {
		printf("Cannot read memory type (SVM, LVM). Aborting\n");
		return 1;
	      }
	  }

  	  if (sscanf(argv[3],"%x",&addr)==0)
	  {
		  printf("Cannot read start address. Aborting.\n");
		  return 1;
	  }

  	  if (sscanf(argv[4],"%d",&count)==0)
	  {
		  printf("Cannot read count. Aborting.\n");
		  return 1;
	  }

	  ret = dsq_dump(slot, mem_type, addr, count);

//	sba.ReadRegister(slot, offset, &data);
//	printf("data: %4x\n",data);
	}
	else
		printf("Usage: dsq_dump <slot> <mem_type> <address> <count> \n");
  SbiClose ();
  return ret;
}









