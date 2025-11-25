// aseco_ttl.cpp : Defines the initialization routines for the DLL.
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
    i16 iStateMask = 0;
    i16 iModeNonLatched = 0; // No Handshaking
    i16 iModeLatched = 1;   // Handshaking
    i16 iDirIn = 0;         // Input
    i16 iDirOut = 1;        // Output

#define ASECO_TS        0x08
#define ASECO_EOT        7      // EOT is PB7
#define DELAY_1ms        1      // time delay in milliseconds
#define DELAY_5ms        5      // time delay in milliseconds
#define DELAY_10ms      10      // time delay in milliseconds
#define DELAY_20ms      20      // time delay in milliseconds
#define DELAY_50ms      50      // time delay in milliseconds


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

bool use_pulse = false;

// ****************************************************************
//                      REQUIRED Device Library Exported Routines
// ****************************************************************



/******************************************************************************\
*
*   FUNCTION:   kph_initialize
*
*   PURPOSE:    Called once at dll load time.
*               As there is no way to read back the number of sites, set to max 4
*
*   INPUTS:     None
*
*   RETURNS:    Status, 1 = Good, 0 = Bad
*
*   REMARKS:
*
*   EXAMPLE:
*
\******************************************************************************/

kph_return kph_initialize(void)
{
    char buf[512];

    //  Configure Port A as output, no handshaking.
    //  Port A will be used for site 1 category info (Bin7 - Bin0)
    //  Port A7 = Bin7
    //  Port A6 = Bin6
    //  Port A5 = Bin5
    //  Port A4 = Bin4
    //  Port A3 = Bin3
    //  Port A2 = Bin2
    //  Port A1 = Bin1
    //  Port A0 = Bin0
    iStatus = DIG_Prt_Config(iDevice, portA, iModeNonLatched, iDirOut);

    //  Configure Port B as output, no handshaking.
    //  Port B will be used for site 1 EOT (PB7) and site 1 category info (Bin8, Bin9)
    //  Port B7 = EOT
    //  Port B1 = Bin9
    //  Port B0 = Bin8

    iStatus = DIG_Prt_Config(iDevice, portB, iModeNonLatched, iDirOut);

    //  Configure Port C as input, no handshaking.
    //  Port C is used for TS (PC3)
    //  Port C3 = TS
    iStatus = DIG_Prt_Config(iDevice, portC, iModeNonLatched, iDirIn);

    // Make sure all Bin & EOT lines are high (1).
    // Note: should we send EOT to clear any device already in handler (?)
    iStatus = DIG_Out_Prt(iDevice, portA, 0xFF);
    iStatus = DIG_Out_Prt(iDevice, portB, 0xFF);
    // Make sure the SOT line is reset
    //  This is done by sending EOT which will clear the 74HC74 latch
    //  Note: This will also cycle any device already in the handler. Therefore
    //  the tester should be started prior to the handler.
    // iStatus = DIG_Out_Line(iDevice, portB, MT_EOT, 0);
    // Sleep(DELAY_1ms);
    // iStatus = DIG_Out_Prt(iDevice, portB, 0xFF);

    ph_set_numSites(1);


    if (ph_get_kpi_string("USE_PULSE", buf)) {
        if (_STRNICMP_("FALSE", buf) == 0) use_pulse = false;
        else if (_STRNICMP_("0", buf) == 0) use_pulse = false;
        else if (_STRNICMP_("TRUE", buf) == 0) use_pulse = true;
        else if (_STRNICMP_("1", buf) == 0) use_pulse = true;
    }


    return true;
}

/******************************************************************************\
*
*   FUNCTION:   kph_start
*
*   PURPOSE:    Called each time the start button is pressed.
*
*   INPUTS:     None
*
*   RETURNS:    Status, 1 = Good, 0 = Bad
*
*   REMARKS:
*
*   EXAMPLE:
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
*   FUNCTION:   ia_DevReady
*
*   PURPOSE:    wait for device to be ready for testing
*
*   INPUTS:     numDuts:
*               activeDuts;
*
*   RETURNS:    Device status code
*
*   REMARKS:
*
*   EXAMPLE:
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
    if (!(iState & ASECO_TS)) {
        activeDuts[0] = 1;


        // Clear SOT if pulse needed
        if(use_pulse == true)
        {
            iStatus = DIG_Out_Line(iDevice, portB, ASECO_EOT, 0);
            Sleep(DELAY_1ms);
            iStatus = DIG_Out_Line(iDevice, portB, ASECO_EOT, 1);
        }

        ret = DEV_READY;
    }
    return ret;
} // end DLDevReady



/******************************************************************************\
*
*   FUNCTION:   DLSendBinInfo
*
*   PURPOSE:    Bin device:
*
*   INPUTS:     nDuts:
*               activeDuts:
*               isPass:
*               hardBin:
*               softBin:
*
*   RETURNS:    K_OKAY or knet error
*
*   REMARKS:
*
*   EXAMPLE:
*
\******************************************************************************/
kph_return kph_SendBinInfo(int nDuts, int *activeDuts, int *isPass, int *hardBin, int *softBin)
{

    iStatus = DIG_Out_Prt(iDevice, portA, 0xFF);
    iStatus = DIG_Out_Prt(iDevice, portB, 0xFF);

    // Set bin for site tested.
    // Note: bin number is one based, sort[] is zero based.
    // set bin for category 0-7
    i16 sort = 0xFF;
    sort &= ~(1<<(hardBin[0]-1));
    iStatus = DIG_Out_Prt(iDevice, portA, sort);

    // set bin for category 8-9
    sort = 0xFF;
    sort &= (~(1<<(hardBin[0]-1)) >>8) ;
    iStatus = DIG_Out_Prt(iDevice, portB, sort);

    //ensure bin data present before EOT
    Sleep(DELAY_1ms);

    // Issue EOT on PB7 (Port B)
    iStatus = DIG_Out_Line(iDevice, portB, ASECO_EOT, 0);

    Sleep(DELAY_5ms); //reduced from 50
    iStatus = DIG_Out_Line(iDevice, portB, ASECO_EOT, 1);


    //reset all lines to HI for Ports A & B
    iStatus = DIG_Out_Prt(iDevice, portB, 0xFF);
    iStatus = DIG_Out_Prt(iDevice, portA, 0xFF);

    //Sleep(DELAY_10ms); //Make sure there is time for TS to clear

    return K_OKAY;

} // SendBinInfo