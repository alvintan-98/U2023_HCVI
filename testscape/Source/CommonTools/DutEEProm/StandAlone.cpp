#include <stdio.h>

extern "C" void write_to_tester(char *buff)

{
	printf(buff);
}

extern "C" void read_from_tester(char *buff)

{
	printf(buff);
	scanf("%s",buff);
}

extern "C" void extm_write_dlog (double pVal, double pHiVal, double pLoVal,
                                       const char * pUnits, const char * pInstrument, const char * pComment,
                                       unsigned long pTestID)
{
	printf("ERROR: External DLog is not supported");
}
