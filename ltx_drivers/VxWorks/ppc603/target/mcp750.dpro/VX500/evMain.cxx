
#include <evAMCC.hxx>
#include <evBoardStuff.hxx>
#include <evClk.hxx>
#include <DPROInterrupt.h>
#include <shellLib.h>

extern "C" { void   evMainSystem (); }
int evBoardTest(int flag);

evAMCC5933 *evAMCC = NULL;

extern const char *evDprovxRev;

void
evMainStatus()
{
	printf("\n********************************************************************************\n");
	printf("********************************************************************************\n");
	printf("   enVision DPRO System [%s] built %s using BSP %s\n", evDprovxRev, __DATE__, sysBspRev());
	printf("		sysClock rate = %d\n", sysClkRateGet());
        int ipval = *evHUGOADDR(0x3C); //get ip register value
	printf("		IP address 		= %d.%d.%d.%d \n",
               (ipval >> 24) & 0xFF, (ipval >> 16) & 0xFF, (ipval >> 8) & 0xFF, ipval & 0xFF);
	printf("		Server IP address 	= %s \n", sysBootParams.had);
	printf("********************************************************************************\n");
	printf("********************************************************************************\n");
	printf("\n\n");
}
void
evMainSystem()
{
        evMainStatus();

	shellPromptSet("DPRO_LITE++>");

	evAMCC = new evAMCC5933(evCPCI_BUS_NUMBER,evHUGO_DEVICE_NUMER); // create the AMCC object
	if (evAMCC == NULL) {
		printf("ERROR : unable to init AMCC5933 at %d , %d\n", evCPCI_BUS_NUMBER,evHUGO_DEVICE_NUMER); 
	} else {
		evHugoSetPBreset();
		evInitClk();
		evAMCC->Reset();
		evHugoReset();
		evHugoWStatus(evHUGO_STATUS_START);
		evHugoSetInterrupt();

	}

	evHugoRMWStatus(evHUGO_STATUS_ALIVE);
	evUpdateATA();
	evHugoUpdateIP();
	int rev = 0;
	if (evDprovxRev != NULL) sscanf(evDprovxRev,"evDPROVXREV.%03d", &rev);
	evHugoRMWStatus(rev & 0xFF);
	//evCreateRamDrive("/RAM/", 1024 /* 0.5Meg */);

}
