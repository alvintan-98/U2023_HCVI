// MT_ttl.cpp : Defines the initialization routines for the DLL.
//

#define _ENABLE_DIRECT_NIDAQ_SUPPORT_ 1
#include <kph.h>


// MT8704 iHF Global definitions
// Local Variable Declarations: 
// NI Card DIO-24 only supports 16 bit integers

	i16 iStatus = 0;
	i16 iDevice = 1;
	i16 portA = 0;
	i16 portB = 1;
	i16 portC = 2;
	i16 iState;
	i16	iStateMask = 0;
    i16 iModeNonLatched = 0; // No Handshaking
    i16 iModeLatched = 1;	// Handshaking
    i16 iDirIn = 0;			// Input
    i16 iDirOut = 1;		// Output
	
#define	MT_TS			0x08
#define	MT_EOT			 7		// EOT is PB7
#define	DELAY_1ms		 1		// time delay in milliseconds
#define	DELAY_5ms		 5		// time delay in milliseconds
#define	DELAY_10ms		10		// time delay in milliseconds
#define	DELAY_20ms		20		// time delay in milliseconds
#define	DELAY_50ms		50		// time delay in milliseconds

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


static AFX_EXTENSION_MODULE MT_ttlDLL = { NULL, NULL };

extern "C" int APIENTRY
DllMain(HINSTANCE hInstance, DWORD dwReason, LPVOID lpReserved)
{
	// Remove this if you use lpReserved
	UNREFERENCED_PARAMETER(lpReserved);

	if (dwReason == DLL_PROCESS_ATTACH)
	{
		TRACE0("MTTTL.DLL Initializing!\n");
		
		// Extension DLL one-time initialization
		if (!AfxInitExtensionModule(MT_ttlDLL, hInstance))
			return 0;

		// Insert this DLL into the resource chain
		// NOTE: If this Extension DLL is being implicitly linked to by
		//  an MFC Regular DLL (such as an ActiveX Control)
		//  instead of an MFC application, then you will want to
		//  remove this line from DllMain and put it in a separate
		//  function exported from this Extension DLL.  The Regular DLL
		//  that uses this Extension DLL should then explicitly call that
		//  function to initialize this Extension DLL.  Otherwise,
		//  the CDynLinkLibrary object will not be attached to the
		//  Regular DLL's resource chain, and serious problems will
		//  result.

		new CDynLinkLibrary(MT_ttlDLL);

        kph_set_handle(hInstance);
	}
	else if (dwReason == DLL_PROCESS_DETACH)
	{
		TRACE0("MTTTL.DLL Terminating!\n");
		// Terminate the library before destructors are called
		AfxTermExtensionModule(MT_ttlDLL);
	}
	return 1;   // ok
}

// ****************************************************************
//						REQUIRED Device Library Exported Routines
// ****************************************************************



/******************************************************************************\
*
*	FUNCTION:	kph_initialize
*
*	PURPOSE:	Called once at dll load time.
*               As there is no way to read back the number of sites, set to max 4
*	
*	INPUTS:		None
*
*	RETURNS:	Status, 1 = Good, 0 = Bad
*
*	REMARKS:
*
*	EXAMPLE:	
*
\******************************************************************************/

kph_return kph_initialize(void)
{


	//	Configure Port A as output, no handshaking.
	//	Port A will be used for site 1 category info (Bin8 - Bin1)
	//	Port A7 = Bin8
	//	Port A6 = Bin7
	//	Port A5 = Bin6
	//	Port A4 = Bin5
	//	Port A3 = Bin4
	//	Port A2 = Bin3
	//	Port A1 = Bin2
	//	Port A0 = Bin1
    iStatus = DIG_Prt_Config(iDevice, portA, iModeNonLatched, iDirOut);

	//	Configure Port B as output, no handshaking.
	//	Port B will be used for site 1 EOT (PB7)
	//	Port B7 = EOT
    iStatus = DIG_Prt_Config(iDevice, portB, iModeNonLatched, iDirOut);

	//	Configure Port C as input, no handshaking.
	//	Port C is used for TS (PC3)
	//	Port C3 = TS
    iStatus = DIG_Prt_Config(iDevice, portC, iModeNonLatched, iDirIn);

	// Make sure all Bin & EOT lines are high (1).
	// Note: should we send EOT to clear any device already in handler (?)
	iStatus = DIG_Out_Prt(iDevice, portA, 0xFF);
	iStatus = DIG_Out_Prt(iDevice, portB, 0xFF);
	// Make sure the SOT line is reset
	//	This is done by sending EOT which will clear the 74HC74 latch
	//	Note: This will also cycle any device already in the handler. Therefore
	//	the tester should be started prior to the handler.
	// iStatus = DIG_Out_Line(iDevice, portB, MT_EOT, 0);
	// Sleep(DELAY_1ms); 
	// iStatus = DIG_Out_Prt(iDevice, portB, 0xFF);

    ph_set_numSites(1);
	return true;
}

/******************************************************************************\
*
*	FUNCTION:	kph_start
*
*	PURPOSE:	Called each time the start button is pressed.
*	
*	INPUTS:		None
*
*	RETURNS:	Status, 1 = Good, 0 = Bad
*
*	REMARKS:
*
*	EXAMPLE:	
*
\******************************************************************************/
kph_return kph_start(void)
{

    // As the tester is the master, and the Handler is the slave, the tester
    // must initiate the communications.
    return 1;
}


/******************************************************************************\
*
*	FUNCTION:	ia_DevReady
*
*	PURPOSE:	wait for device to be ready for testing
*	
*	INPUTS:		numDuts:
*               activeDuts;
*
*	RETURNS:	Device status code
*
*	REMARKS:
*
*	EXAMPLE:	
*
\******************************************************************************/
kph_DevEvent kph_DevReady (int numDuts, int *activeDuts)
{
    int spoll = 0x0;
	DEV_EVENT ret = DEV_NOT_READY;
	
	// poll portC to determine if any sites have sent TEST REQUEST
	iStatus = DIG_In_Port(iDevice, portC, &iState);
	
	//char msg[80];
	//sprintf (msg, "PortC: %x", iState);
	//MessageBox(NULL,msg,"MT Message",MB_OK);
	if (!(iState & MT_TS)) {
        activeDuts[0] = 1;

		// Clear SOT.
		iStatus = DIG_Out_Line(iDevice, portB, MT_EOT, 0);
		Sleep(DELAY_1ms);
		iStatus = DIG_Out_Line(iDevice, portB, MT_EOT, 1);

        ret = DEV_READY;
	}
	return ret;
} // end DLDevReady



/******************************************************************************\
*
*	FUNCTION:	DLSendBinInfo
*
*	PURPOSE:	Bin device:
*	
*	INPUTS:		nDuts:
*               activeDuts:
*               isPass:
*               hardBin:
*               softBin:
*
*	RETURNS:	K_OKAY or knet error
*
*	REMARKS:	
*
*	EXAMPLE:	
*
\******************************************************************************/
kph_return kph_SendBinInfo(int nDuts, int *activeDuts, int *isPass, int *hardBin, int *softBin)
{

	iStatus = DIG_Out_Prt(iDevice, portA, 0xFF);
	iStatus = DIG_Out_Prt(iDevice, portB, 0xFF);

	// Set bin for site tested.
	// Note: bin number is one based, sort[] is zero based.
	i16	sort = 0xFF;
	sort &= ~(1<<(hardBin[0]-1));
	iStatus = DIG_Out_Prt(iDevice, portA, sort);
	//Sleep(DELAY_1ms); 

	// turn on Port c bit for site tested
	//iStatus = DIG_Out_Line(iDevice, portB, MT_EOT, 0);

	//MessageBox(NULL,"Bin Out ","MT Message",MB_OK);
	Sleep(DELAY_10ms); //reduced from 50
	//Status = DIG_Out_Line(iDevice, portB, MT_EOT, 1);

	//iStatus = DIG_Out_Prt(iDevice, portB, 0xFF);
	iStatus = DIG_Out_Prt(iDevice, portA, 0xFF);
	//MessageBox(NULL,"EOT sent","MT Message",MB_OK);
	//Sleep(DELAY_10ms); //Make sure there is time for TS to clear

	return K_OKAY;

} // SendBinInfo
