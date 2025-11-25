#include <evBoardStuff.hxx>
#include <DPROInterrupt.h>
#include <taskLib.h>
#include <stdio.h>
#include <timers.h>
#include <evAMCC.hxx>
#include <evClk.hxx>
#include <usrConfig.h>
#include <loadLib.h>

typedef int boolean;

//#define DBGpr(a)   if (evDproVerbose) a
#define DBGpr(a)   /* a */

extern evAMCC5933 *evAMCC;
static volatile double local_evTimeStart = 0.0;
static volatile double local_evTimeEnd = 0.1;
int evDproBoardRev = 0;

//int evDproVerbose = 1;
int evDproVerbose = 0;
const char *evDprovxRev = "evDPROVXREV.008";

boolean dspRcvMode=FALSE;       // are we in 3gl+ mode?
boolean DPRO4EmuMode=FALSE;       // are we in DPRO4 emulation mode?

extern boolean dsp_rcv_fault;    // Is there a fault to report
extern int dsp_rcv_fault_code;   // the fault code we wish to return to ev_exec
extern char fault_msg[256];      // string fault message
extern unsigned long dpro4_debug_flag;  // debug flag for dpro4 mode

#define VX_DBG_CAPT     0x4  // from dpro_lite/dpro4_emu_setup.hxx

extern char *DPROReleaseName(void);


void
evClrCPM()
{
    volatile unsigned long *ptr1 = (unsigned long *) 0x26000000;
    volatile unsigned long *ptr2 = (unsigned long *) 0x27000000;
    for(int cnt = 0; cnt < 0x7FFFF/sizeof(long); cnt++) {
        *ptr1++ = 0ul;
        *ptr2++ = 0ul;
    }
}

int
evHugoGetBoardRev()
{ // use the serial number as the last 8 bits of the ip address if one is not found in the network
    int val = *evHUGOADDR(0x18);
    val = (val >> 19) & 0x1F;
    return (val);
}

extern "C"
{
    int evHugoGetDefaultIP ();
    extern int DPROMain (int); //defined in DPROMain.cxx under dpro_lite
    extern int TwoHeadedCapable; //same as above
}

int
evHugoGetDefaultIP()
{ // use the serial number as the last 8 bits of the ip address if one is not found in the network
    int val = *evHUGOADDR(0x18);
    /*if (val == 0) val =  0xFC;
    if (val == 1) val =  0xFE;
    if (val == 0xFF) val =  0x2;
    if (val > 0xFF) {
        val = val & 0xFF;
        if (val == 0) val =  0xFC;
        if (val == 1) val =  0xFE;
        if (val == 0xFF) val =  0x2;
    }*/
    return (val % 253 + 2);
}


void
evHugoReset()
{
    volatile UINT32 *ptr =  evHUGOADDR(0);
    *ptr = 0x400BAA44ul;
    *ptr = 0x400AAA44ul;
}

void
evResetHugoDMA(UINT32 adrc)
{
    volatile UINT32 *ptr = evADRCADDR(adrc, 0x7Cul);
    *ptr = 0xA00000;
    ptr = evHUGOADDR(0);
    *ptr = 0x40000000ul;
}

void
evSetHugoDMA(UINT32 adrc, UINT32 datc, UINT32 start, UINT32 count)
{
    volatile UINT32 *controlreg = evADRCADDR(adrc, 0x7Cul);
    volatile UINT32 *start_location = evADRCADDR(adrc, 0x108ul);
    volatile UINT32 *end_location = evADRCADDR(adrc, 0x10cul);
    start = start/ sizeof(UINT32);

    *start_location = start;
    *end_location = start + count;
    *controlreg = (datc == 0  ? 0x300000 : 0xc00000);
    volatile UINT32 *ptr = evHUGOADDR(0);
    *ptr = (0x40000000 | (1 << ((adrc * 2 + datc) + 22)));
}


void
evHugoWStatus(UINT32 val)
{
    volatile UINT32 *statusreg = evHUGOADDR( 0x14 );
    *statusreg = val;
}


void
evHugoRMWStatus(UINT32 val)
{
    volatile UINT32 *statusreg = evHUGOADDR( 0x14 );
    UINT32 value = *statusreg;
    value |= val;
    *statusreg = value;
}

void
evHugoCLRStatus(UINT32 val)
{
    volatile UINT32 *statusreg = evHUGOADDR( 0x14 );
    UINT32 value = *statusreg;
    value &= ~val;
    *statusreg = value;
}

void
evHugoUpdateIP()
    {
    /* this code is now in bootConfig.c */
    /*int num[4];
    sscanf(sysBootParams.ead, "%d.%d.%d.%d", &num[0], &num[1],&num[2],&num[3]);
    unsigned long val = 0;
    for(int cnt = 0; cnt < sizeof(num)/sizeof(int); cnt++) {
        val = (val << 8 | (num[cnt] & 0xFF));
    }
    *evHUGOADDR( 0x3C ) = val; */
    routeAdd("0.0.0.0","192.168.1.1"); // add default gateway to outside world    
    evDproBoardRev = evHugoGetBoardRev();
}

void
evHugoStatus()
{
    volatile UINT32 *ptr = evHUGOADDR(0);
    printf("HUGO registers : \n");
    for(int cnt = 0; cnt < 15; cnt++) {
        printf("\t0x%08X = 0x%08X", (UINT32) ptr, *ptr);
        ptr++;
        if ((cnt & 0x3) == 0x3) printf("\n");
    }
    printf("\n");
        
}


void
evClrHugoInterrupt()
{
    volatile UINT32 *ptr = evHUGOADDR(0x08);
    *ptr = 0x10;
}

UINT32
evGetHugoInterrupt()
{
    volatile UINT32 *ptr = evHUGOADDR(0x08);
    return(*ptr);
}

#include <iv.h>
#include <intLib.h>

static volatile UINT32 evInterPID = 0;
static volatile UINT32 evInterVal = 0;
static volatile UINT32 evInterHugoVal = 0;
volatile UINT32 evInterCount = 0;
volatile UINT32 evWInterCount = 0;
volatile UINT32 evRInterCount = 0;
volatile UINT32 evInterBusy = 0;


extern void evHugoProcessDMA(UINT32 val);


//// This is a function pointer, set by dpro driver to point to the routine to use
//// within the driver.  We can't reference dpro driver code directly here because
//// then we are unable to link because of the unresolved symbol.
//void (*dspHugoProcessDMA)(UINT32 val);


void
evProcessCommand(UINT32 command)
{
    int cmd = (command >> 24 ) & 0xFF;
}


static void 
evProcessHugoInterrupt()
    {
    int tid = evInterPID;
    int Started = 0;
    tid = evInterPID;
    if (evInterPID == 0)
        {
        tid = taskIdSelf();
        }
    taskSuspend(tid);
    while (1)
        {
        //printf("int handler called!\n");
        evInterCount = evWInterCount;
        int GotIt = 0;
        if (evWInterCount != 0)
            {
            if ((evInterVal & 0xF) != 0)
                {
                if (evInterVal & 0x1)
                    {
                    evInterHugoVal = *(evHUGOADDR(0x20));
                    GotIt++;
                    }
                if (evInterVal & 0x2)
                    {
                    evInterHugoVal = *(evHUGOADDR(0x24));
                    GotIt++;
                    }
                if (evInterVal & 0x4)
                    {
                    evInterHugoVal = *(evHUGOADDR(0x28));
                    GotIt++;
                    }
                if (evInterVal & 0x8)
                    {
                    evInterHugoVal = *(evHUGOADDR(0x2C));
                    GotIt++;
                    }
                if (GotIt > 1)
                    {
                    if (DPRO4EmuMode)
                        {
                        sprintf(fault_msg, "ERROR: multiple end_location interrupts encountered while"
                                " still processing previous captures\n");
                        printf("%s", fault_msg);
                        dsp_rcv_fault = TRUE;
                        dsp_rcv_fault_code = 4;  // EV_DSP_RCV_BAD_CAPTURE
                        }
                    else if (dspRcvMode)
                        {
                        sprintf(fault_msg, "ERROR: multiple end_location interrupts encountered while"
                                " still processing previous captures\n");
                        printf("%s", fault_msg);
                        dsp_rcv_fault = TRUE;
                        dsp_rcv_fault_code = 4;  // EV_DSP_RCV_BAD_CAPTURE
                        }
                    else 
                        {
                        printf("ERROR: More than one value found 0x%04X\n", evInterVal);
                        }
                    }
                evInterBusy = 1;
                //printf("evInterVal = 0x%lx\n", evInterVal);
                if (DPRO4EmuMode)
                    {
                    dpro4HugoProcessDMA(evInterHugoVal);  // dpro4 emu version
                    }
                else if (dspRcvMode)
                    {
                    dspHugoProcessDMA(evInterHugoVal);  // 3GL+ version
                    }
                else
                    {
                    evHugoProcessDMA(evInterHugoVal);  // orig dpro verison
                    }
                evInterBusy = 0;
                }
            else
                { // Got Command interrupt
                UINT32 command = *(evHUGOADDR(0x10));
                evProcessCommand(command);
                }
            }
        if (evWInterCount != evInterCount)
            {
            if (DPRO4EmuMode)
                {
                sprintf(fault_msg, "ERROR: end location interrupt encountered while"
                        " still processing previous captures\n");
                printf("%s", fault_msg);
                dsp_rcv_fault = TRUE;
                dsp_rcv_fault_code = 4;  // EV_DSP_RCV_BAD_CAPTURE
                }
            else if (dspRcvMode)
                {
                sprintf(fault_msg, "ERROR: end location interrupt encountered while"
                        " still processing previous captures\n");
                printf("%s", fault_msg);
                dsp_rcv_fault = TRUE;
                dsp_rcv_fault_code = 4;  // EV_DSP_RCV_BAD_CAPTURE
                }
            else
                {
                printf("\n**** An Interrupt got here before I am done ***\n");
                }
            evHugoRMWStatus(evHUGO_STATUS_OVR_ERROR);
            }
        evRInterCount++;
        if (evDproVerbose || (dpro4_debug_flag & VX_DBG_CAPT))
            {
            printf("INTR = 0x%08X  %08X %08X %08X %08X\n", evInterVal, *(evHUGOADDR(0x20)), 
                   *(evHUGOADDR(0x24)), *(evHUGOADDR(0x28)), *(evHUGOADDR(0x2C)));
            }
        // printf("%e\n", local_evTimeEnd - local_evTimeStart);
        taskSuspend(tid);
        // local_evTimeStart = evGetClk();

        if (evDproBoardRev < 4)
            {
            double TimeToStop = evGetClk() + 1000.0e-6 - 20.0e-6; // delay 1ms
            for(volatile int cnt = 0; cnt < 0x1000000; cnt++)
                {
                if (evGetClk() > TimeToStop)
                    break;
                }
            }
        }
    }
 
UINT32 HUGO_INTER_CNT = 0;
UINT32 HUGO_INTER_LAST_SEC = 0;
UINT32 HUGO_INTER_LAST_NSEC = 0;
int evBadResume = 0;

static void 
evGotHugoInterrupt(...)
{
    volatile UINT32 val = evAMCC->Read(evAMCC->INTCSR);
    if ((val & 0x40000)) {
        evAMCC->GetFIFOInterrupt();
    } 
    if ((val & 0x30000)){
        val = evAMCC->Read(evAMCC->INTCSR);
        val = evAMCC->GetMailBoxInterrupt();
        evInterVal = evGetHugoInterrupt();
        evClrHugoInterrupt();
        evWInterCount++;
        if (HUGO_INTER_CNT < 20) {
            evAMCC->MailBoxInterrupt(1);
        }
        if (taskIdVerify(evInterPID) != ERROR && taskIsSuspended(evInterPID)) {
            taskResume(evInterPID); 
        } else evBadResume++;
    }

    UINT32 sec;
    UINT32 nsec;
    evGetClk(&sec, &nsec);
    if (sec == HUGO_INTER_LAST_SEC) {
        if ((nsec - HUGO_INTER_LAST_NSEC) < 1000) {
            HUGO_INTER_CNT++; // if interrupts will not go away
        } else {
            HUGO_INTER_CNT = 0;
        }
    }
    if (HUGO_INTER_CNT > 20) {
        evAMCC->MailBoxInterrupt(0);
        printf("*** Disabling Hugo Interrupt !!! *** \n");
        evHugoRMWStatus(evHUGO_STATUS_INT_ERROR);
    }
}

/* mms  */
void /* mms */
evPBInterrupt()/* mms */
{ /* mms */
        volatile UINT32 *ptr = (UINT32 *)(RAVEN_BASE_ADRS + RAVEN_MPC_WDT2CNTL);
        volatile char *cptr = (char *)(RAVEN_BASE_ADRS + RAVEN_MPC_WDT2CNTL);

        printf("Got here?? ptr is %d, cptr is %d\n", *ptr, *cptr);
        *cptr = (char) 0x55;
        *ptr = 0xAA810001;
} /* mms */

void
evHugoSetInterrupt()
{
    if (evAMCC == NULL ) evAMCC = new evAMCC5933(evCPCI_BUS_NUMBER, evHUGO_DEVICE_NUMER);
    if (evInterPID == 0 || taskIdVerify(evInterPID) == ERROR) {
        int tid = taskSpawn("evProcessHugoInterrupt", 10, VX_FP_TASK, 20000, (FUNCPTR) evProcessHugoInterrupt,0,0,0,0,0,0,0,0,0,0);
        if (taskIdVerify(tid) != ERROR) {
            evInterPID = tid;
        } else {
            printf("Could not spawn evProcessHugoInterrupt in Init\n");
        }
    }

    intConnect(INUM_TO_IVEC(5 + EXT_INTERRUPT_BASE), evPBInterrupt, 0); /* mms */
    intEnable(5 + EXT_INTERRUPT_BASE); /* mms */
    
    intConnect (INUM_TO_IVEC(11 + EXT_INTERRUPT_BASE), evGotHugoInterrupt, 0);
    intEnable(11 + EXT_INTERRUPT_BASE);
    evAMCC->MailBoxInterrupt(1);
    evClrCPM();
    evClrHugoInterrupt();
}

void
evSetWatchDogTimer()
{
        volatile UINT32 *ptr = (UINT32 *)(RAVEN_BASE_ADRS + RAVEN_MPC_WDT2CNTL);
        volatile char *cptr = (char *)(RAVEN_BASE_ADRS + RAVEN_MPC_WDT2CNTL);
 
        *cptr = (char) 0x55;
        *ptr = 0xAA810001;
}

void
evReboot()
{
    printf("Telling DPRO to Reboot... in 5 seconds\n");
    evHugoReset();
    evHugoWStatus(0);
    evSetWatchDogTimer();
}


void
evDproReboot()
{
    evReboot();
}

void
evHugoPBInterrupt(...)
{
    evHugoReset();
    evHugoWStatus(0);
    evSetWatchDogTimer();
    // reboot(BOOT_QUICK_AUTOBOOT);
}

void
evHugoSetPBreset()
{
        intConnect (INUM_TO_IVEC(5 + EXT_INTERRUPT_BASE), evHugoPBInterrupt, 0);
    intEnable(5 + EXT_INTERRUPT_BASE);
}


#include "DPROInterrupt.h"

static UINT32
evCheckSum(UINT32 *ptr, int cnt)
{       /* cnt is the number of unsigned long pointed to */
 
        volatile UINT32 Sum;
        Sum = 0;
        for(; cnt > 0 && ptr != (UINT32 *) 0; cnt-- ) {
                Sum = Sum + *(ptr++);
        }
        Sum = ~Sum;
        if (!Sum) {
                Sum = (UINT32) &ptr;
        }
        return(Sum);
}
 
int
evHugoDMA_HACK(int Adrc, int datc, UINT32 offset, UINT32 size, UINT32 *data)
{
    if(data == NULL) return(0);
    evHugoRMWStatus(evHUGO_STATUS_IN_FIFO);
    if (evDproVerbose) printf("\nevHugoDMA adrc=%d datc=%d offset=%x size=%x data=%x\n", Adrc, datc, offset, size, data);

    evResetHugoDMA(Adrc);
    evAMCC->SetReadFIFO((UINT32 *) data, size);
    evSetHugoDMA(Adrc, datc, offset, size);
    int remaincnt = evAMCC->WaitOnFIFO(size);
    if (remaincnt) printf("*** ERROR *** Fifo not empty \n \tevHugoDMA adrc=%d datc=%d offset=%x size=%x data=%x\n", Adrc, datc, offset, size, data);
    *data = *data & 0xFFFFF; // hack out the first location
    evHugoCLRStatus(evHUGO_STATUS_IN_FIFO);
    if (evDproVerbose) printf("DMA transfer size = %d to buffer 0x%08X [gcntrl = 0x%08X]\n", size, data, *(evHUGOADDR(0)));
    evResetHugoDMA(Adrc);
    return(size);
}

int
evHugoDMA(int Adrc, int datc, UINT32 offset, UINT32 size, UINT32 *data)
{
    if(data == NULL) return(0);
    evHugoRMWStatus(evHUGO_STATUS_IN_FIFO);
    if (evDproVerbose) printf("\nevHugoDMA adrc=%d datc=%d offset=%x size=%x data=%x\n", Adrc, datc, offset, size, data);
    evAMCC->ResetFIFO();
    evResetHugoDMA(Adrc);
    evAMCC->SetReadFIFO((UINT32 *) data, size);
    evSetHugoDMA(Adrc, datc, offset, size);
    for(int cnt = 0; evAMCC->WaitOnFIFO(100) && cnt < size; cnt++);
    evHugoCLRStatus(evHUGO_STATUS_IN_FIFO);
    if (evDproVerbose) printf("DMA transfer size = %d to buffer 0x%08X\n", size, data);
    return(size);
}


void 
evHugoDownLoad(int Adrc, int datac, unsigned long offset[2], UINT32 dsize,
               dpro_download_st *dlptr, dpro_variable_st *varptr)
    {
    UINT32 *destptr, *endptr;
    UINT32 amount_to_copy;
    UINT32 capture_size;
    UINT32 *srcptr;
    //double start_time, stop_time;

    if (varptr == NULL)
        {
        return;
        }

    varptr->write_in_progress = 1;

    if (!(Adrc < 4))
        {
        varptr->write_in_progress = 0;
        return;
        }

    if (!dlptr->is_histogram)  // if not a histogram
        {
        UINT32 BusyStatus = *(evADRCADDR(Adrc, 0x104));
        // local_evTimeEnd = evGetClk();
        UINT32 IsBusy = BusyStatus & (datac ? 0x040000 : 0x020000);

        //printf("IsBusy = 0x%x Adrc = %d (%x) datac = %d offset = 0x%x size = 0x%x\n"
        //       "Busy Status = 0x%x other Busy Status = 0x%x\n", IsBusy, Adrc,
        //       evADRCADDR(Adrc, 0x104), datac, offset[(IsBusy ? 1 : 0)], dsize,
        //       BusyStatus, *(evADRCADDR(Adrc + 1, 0x104)));
        int adrc = Adrc + (IsBusy ? 1 : 0);
        srcptr = evMMEMADDR(adrc, datac, offset[(IsBusy ? 1 : 0)]);
            
        capture_size = (IsBusy ? *(evADRCADDR(Adrc, 0xc8)) : *(evADRCADDR(Adrc, 0xc4)));
        }
    else    // if it is a histogram
        {
        // Is data in the main or alternate bank?   (ie: A0 or A1)
        int adrc = Adrc + ((dlptr->alt_bank) ? 1 : 0);
        //printf("old Adrc 0x%x   new adrc 0x%x   (alt_bank = %d)\n", Adrc, adrc,
        //       dlptr->alt_bank);

        //UINT32 MainBusyStatus = *(evADRCADDR(Adrc, 0x104));
        //UINT32 AltBusyStatus = *(evADRCADDR(Adrc+1, 0x104));
        // local_evTimeEnd = evGetClk();
        //UINT32 MainIsBusy = MainBusyStatus & (datac ? 0x040000 : 0x020000);
        //UINT32 AltIsBusy = AltBusyStatus & (datac ? 0x040000 : 0x020000);
        //printf("MBStat 0x%x   ABStat 0x%d   MIB 0x%x   AIB 0x%x\n",
        //       MainBusyStatus, AltBusyStatus, MainIsBusy, AltIsBusy);
        //printf("adrc = %d  datac = %d  moffset = 0x%x   aoffset = 0x%x  size = 0x%x\n",
        //       adrc, datac, offset[0], offset[1], dsize);

        // Source is based on current adrc (0-3), datac (0-1), and offset[0-1]
        srcptr = evMMEMADDR(adrc, datac, offset[(dlptr->alt_bank)]);  

        // read capture size from either DATAC00 or DATAC1 on current adrc (0-3)
        capture_size = *(evADRCADDR(adrc, ((datac) ? 0xc8 : 0xc4)));

        // set us to use other bank on next pass
        dlptr->alt_bank = !dlptr->alt_bank;
        //printf("switching banks: alt_bank = %d\n", dlptr->alt_bank);
        }

    //printf("masked Adrc(%d)     c8: 0x%x   c4: 0x%x\n", Adrc,
    //       *(evADRCADDR(Adrc, 0xc8))&0x1FFFF, *(evADRCADDR(Adrc, 0xc4))&0x1FFFF);
    //printf("masked Adrc+1(%d)   c8: 0x%x   c4: 0x%x\n", Adrc+1,
    //       *(evADRCADDR(Adrc+1, 0xc8))&0x1FFFF, *(evADRCADDR(Adrc+1, 0xc4))&0x1FFFF);
    //printf("capture_size = 0x%x  (rem = 0x%x)\n", capture_size, capture_size>>17);
    capture_size &= 0x1FFFF;

    if (dlptr->is_histogram)
        {
        //printf("**** DPRO Histogram: \n");
        destptr = varptr->data_ptr;  // put histogram directly into data ptr

        if (dlptr->histogram_complete == FALSE)
            {
            // if new samp total will be less than total desired samps
            if ((varptr->cur_total_samples + capture_size) <= dsize) 
                {
                //printf("    old cur_total_samples = %d\n", varptr->cur_total_samples);
                amount_to_copy = capture_size;

                // histogram can do many downloads for one histo capture,
                //   so sum up all samples taken
                varptr->cur_total_samples += amount_to_copy;

                // set flag if we've gotten all the samps we need for this histo
                if (varptr->cur_total_samples == dsize)
                    {
                    dlptr->histogram_complete = TRUE;
                    //printf("    all histogram samples completed, reseting cur_total_samples\n");
                    varptr->cur_total_samples = 0;
                    }
                else
                    {
                    //printf("    new cur_total_samples = %d\n", varptr->cur_total_samples);
                    }
                }
            else  // else we've taken more samples than were asked for
                {
                //printf("    b)old cur_total_samples = %d\n", varptr->cur_total_samples);
                // copy only enough samps to fill requested amount
                amount_to_copy = (dsize - varptr->cur_total_samples);
                // set flag if we've gotten all the samps we need for this histo
                dlptr->histogram_complete = TRUE;
                varptr->cur_total_samples = 0;
                //printf("    all histogram samples completed, reseting cur_total_samples\n");
                }
            }
        else
            {
            // we're already done
            amount_to_copy = 0;
            varptr->cur_total_samples = 0;
            //printf("    histogram already completed\n");
            }
        }
    else  // else a regular capture
        {
        //printf("**** DPRO Capture: \n");

        // There's a design flaw that is we capture exactly 128K points,
        // (ie: filling the memory completely, the counter wraps to 0,
        // which is indistinguishable from having captured 0 data.
        // the old driver code ignored this count and just grabbed
        // however much data the sample size specified, so users
        // often set 128K as their sample size and it worked, so we
        // must support this for back compatibility.
        if (capture_size == 0)
            capture_size = 0x20000;

        destptr = varptr->data_ptr;  // copy data to variable location

        // XXXX copy lesser of requested sample size and actual num of samples captured
        // Not any more: some apps are buggy and use "old" data and this would break them,
        // so stick with just copying out all that was requested for now
        //amount_to_copy = (capture_size < dsize) ? capture_size : dsize;
        amount_to_copy = dsize;

        // no ruuning total for regular captures
        varptr->cur_total_samples = amount_to_copy;
        }

    // read size indicates number of samples copied on this download only
    varptr->read_size = amount_to_copy;

    // optimize a bit and set endptr instead of using a loop counter AND incrementing ptrs
    endptr = srcptr + amount_to_copy;

    //printf("Reading %d words from src 0x%08X to dst 0x%08X  (endptr 0x%08x)  (running total %d)\n",
    //       amount_to_copy, (UINT32)srcptr, (UINT32)destptr, (UINT32)endptr,
    //       varptr->cur_total_samples);

    if (dlptr->is_histogram)
        {
        // do on-the-fly histogram instead of copying data to a buffer first
        if ((srcptr != NULL) && (destptr != NULL))
            {
            //int ct=1;
            //UINT32 *dbgptr = srcptr;
            //printf("hist data:\n");
            //start_time = evGetClk();
            for(; srcptr < endptr;)
                {
                //dbgptr = srcptr;
                destptr[(*srcptr++&0x3FFFF)]++;  // increment dest count for value in src 
                        
                /*
                **    if (ct <= 20)
                **    {
                **    printf("%04x:%d  ", *dbgptr&0x3FFFF, destptr[(*dbgptr&0x3FFFF)]);
                **    if (!(ct % 8))
                **    printf("\n");
                **   *dbgptr = 0;  // clear out data so we can make sure not re-reading it next pass 
                **    ct++;
                **    }
                */
                }
            //stop_time = evGetClk();
            //printf("\n");
            //printf("histo time = %g\n", stop_time - start_time);
            }
        else
            {
            printf("!!!! Warning!  No data copied due to null ptrs: 0x%08x  0x%08x\n",
                   srcptr, destptr);
            }
        }
    else
        {
        if ((srcptr != NULL) && (destptr != NULL))
            {
            //int ct=0;
            //printf("data:\n");
            //start_time = evGetClk();
            for(srcptr; srcptr < endptr;)
                {
                //if (ct++ < 20) printf("%08x ", *srcptr); 
                *destptr++ = *srcptr++;
                }
            //stop_time = evGetClk();
            //printf("capture time = %g\n", stop_time - start_time);
            //printf("\n");
            }
        else
            {
            printf("!!!! Warning!  No data copied due to null ptrs: 0x%08x  0x%08x\n",
                   srcptr, destptr);
            }
        }

    varptr->write_tcount++;
    varptr->write_in_progress = 0;
    }


dpro_cpm_table_st *dpro_cpm_table = NULL;


#define END_LOC   1
#define BS_LOC    2

void
evHugoProcessDMA(UINT32 val)
    {
    int intr_type = END_LOC;

    //printf("evHugoProcessDMA:\ndpro_cpm_table = 0x%08x *** New structure *** \n", dpro_cpm_table);
    //printf("    Interrupt hugo value = 0x%x  (& 0x1FFFF = 0x%x)\n", val, (val&0x1FFFF));

    val &= 0x1FFFF;  // mask off undesired bits

    //printf("val = 0x%x\n", val);

    if (dpro_cpm_table != NULL)
        {
        UINT32 sum = evCheckSum((UINT32 *)dpro_cpm_table, sizeof(dpro_cpm_table_st)/sizeof(UINT32));
        //DBGpr(printf("  checksum = %x %x\n", sum, dpro_cpm_table->check_sum));

        if (dpro_cpm_table->cpmexd_table != NULL)
            {
            UINT32 sitemap = dpro_cpm_table->current_site_map;
            cpmexd_record_st *tableptr = dpro_cpm_table->cpmexd_table;

            // loop through all cpmexd_table_st tables in dpro_cpm_table->cpmexd_table list
            for (int cnt = 0; cnt < dpro_cpm_table->table_length; cnt++)
                {
                //printf("searching: el_value = 0x%x  bs_value = 0x%x\n", tableptr[cnt].el_value,
                //       tableptr[cnt].bs_value);
                // if non-null dpro_download_st* and cpmexd_table_st end loc or bank switch
                //        value matches val from hw interrupt
                if (tableptr[cnt].downloads != NULL &&
                    (tableptr[cnt].el_value == val || tableptr[cnt].bs_value == val))
                    {
                    //printf("found!: val = 0x%x  el_value = 0x%x  bs_value = 0x%x\n",
                    //       val, tableptr[cnt].el_value, tableptr[cnt].bs_value);
                    if (tableptr[cnt].bs_value == val)
                        {
                        //printf("bank switch location matched!: 0x%x\n", val);
                        intr_type = BS_LOC;
                        }
                    else
                        {
                        //printf("end location matched: 0x%x!\n", val);
                        intr_type = END_LOC;
                        }

                    dpro_download_st *ptr = tableptr[cnt].downloads;

                    // loop through all dpro_download_st's in
                    //     dpro_cpm_table->cpmexd_table->downloads list 
                    for (int znt = 0; ptr != NULL && znt < tableptr[cnt].table_length; znt++)
                        {
                        // if matching sitemaps and destination variable exists
                        if ((ptr[znt].site_map & sitemap) && ptr[znt].variable != NULL)
                            {
                            dpro_variable_st *varptr = ptr[znt].variable;

                            if (ptr[znt].is_histogram && ptr[znt].do_hist_reset == 1)
                                {
                                //printf("resetting histogram data for new capture\n");
                                // clear out the histogram data so new histo doesn't sum into it
                                memset(varptr->data_ptr, 0, varptr->var_els*sizeof(int));

                                varptr->cur_total_samples = 0;
                                varptr->read_size = 0;
                                ptr[znt].do_hist_reset = 0; 
                                ptr[znt].alt_bank = 0; 
                                ptr[znt].histogram_complete = FALSE;
                                }

                            // move data from cap mem to ppc variable mem
                            evHugoDownLoad(ptr[znt].address_cont,  ptr[znt].data_cont,
                                           ptr[znt].memory_address, ptr[znt].download_length,
                                           &(ptr[znt]), varptr);

                            // if this was a histogram end capture
                            if (ptr[znt].is_histogram && (intr_type == END_LOC))  
                                {
                                //printf("this was a histo end_capture: setting do_hist_reset = 1\n");
                                ptr[znt].do_hist_reset = 1;
                                }
                            }
                        }

                    if (ptr != NULL)
                        {        // process data as necessary
                        if (ptr->is_histogram)
                            {
                            // if necessary, run associated calc
                            //if ((ptr->histogram_complete) && !(ptr->calc_complete))
                            if (intr_type == END_LOC)
                                {
                                if (ptr->task_id > 0)
                                    {
                                    //printf("hist complete: resuming task : %d\n", ptr->task_id);
                                    taskResume(ptr->task_id);
                                    //ptr->calc_complete = TRUE;
                                    }
                                }
                            }
                        else  // else a regular capture
                            {
                            if (ptr->task_id > 0)
                                {
                                //printf("capture complete: resuming task : %d\n", ptr->task_id);
                                taskResume(ptr->task_id);
                                }
                            }
                        }
                    }
                }
            }
        }
    }

#include <unldLib.h>
#include <symLib.h>

static int evDPROMAINSpawn[2] = {0, 0};
static MODULE_ID  evDPROMAINMod = NULL;
static char *evDPROMAIN_FILE = NULL;
static char evDPROMAIN_FILE_ARRAY[1024];


int
evRunDPROMain()
{
    int spOK = 0;
    for(int head = 0; head < 2; head++) {
        spOK = 0;
        if (evDPROMAINSpawn[head]) {
            if (evDproVerbose) printf("Deleting evDPROMAIN %d\n", evDPROMAINSpawn[head]);
            taskDelete(evDPROMAINSpawn[head]);
            evDPROMAINSpawn[head] = 0;
        }
        if (1) {
            printf("Starting Head %d\n", head);
            char Name[20];
            //sprintf(Name,"evD.M.H%d",head);
            sprintf(Name,"DPMain.H%d",head);
            int tid = taskSpawn(Name, 50, VX_FP_TASK, 2000000, (FUNCPTR)DPROMain ,head,0,0,0,0,0,0,0,0,0);
            if (tid > 0) {
                evDPROMAINSpawn[head] = tid;
                evHugoRMWStatus(evHUGO_STATUS_DPROMAIN);
                spOK = 1;
                //printf("OK! Spawned task DPROMain %d\n", tid);
            }
	    else
                {
                perror("Error spawn task DPROMain: ");
                }
        }

        if (!TwoHeadedCapable)
            break; // do not go to head 2 if not supported.
    }
        
    return(spOK);
}

/* if somehow the old one is accidentally removed, copy from the backup - yux
 */
void
evUpdateATA()
    {
    /*struct stat pstat;
    if (stat("/ata0/vxWorks.st", &pstat) != OK )
        {
        if (stat("/ata0/vxWorks.bk", &pstat) == OK)
            {
            printf("Copy 'vxWorks.bk' to 'vxWorks.st' in local flash card\n");
            if (copy("/ata0/vxWorks.bk", "/ata0/vxWorks.st") != OK)
                printErr("Can't copy '/ata0/vxWorks.bk' to 'vxWorks.st'");
            }
        }*/
    }


void
evTestMenu()
{
    evAMCC->FIFOInterrupt(1);
}

void
DumpStatus()
{
    evAMCC->Status();
}

void
GetMailBoxInterrupt()
{
    evAMCC->GetMailBoxInterrupt();
}




