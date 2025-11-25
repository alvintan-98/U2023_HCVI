/*********************************************************************************
    Module:  FX1_EVe_Utilities.cxx

    Created: Rajshri Kumar

    Description: This file holds any kind of support routines for the etics.
    This includes routines that call old rtls etc.

    History:
***********************************************************************************/


#include <sched.h>
#include <tpa_stage3.h>
#include <FX1_tester_specific.hxx>
#if !defined(TPA)
#endif
#if defined(TPA)
#include <ev_TM_vi.hxx>
#include <tpa_test_context.h>
#include <vector>
#include <evHsioIterators.hxx>
#include <ev_hsio_support.h>
#endif
#ifndef True
#define True TRUE
#endif

#ifndef False
#define False FALSE
#endif

/*-h- lwalign (num) 
 * 
 *      LWORD       num     - number to lword align
 * 
 *      lwalign lword aligns num.  This simply implies returning
 *      the next multiple-of-4 number if num is not a multiple of 4 yet.
 */ 

#define lwalign(num)     (((num) + 3) & ~3)

#ifdef TPA
// HARD_RESET_TEST():
//   1 = No Reset
//   0 = Reset
#define HARD_RESET_TEST() ( !ev_tpa_pause_flag )
#else

// HARD_RESET_TEST():
//   1 = No Reset
//   0 = Reset
#define HARD_RESET_TEST() ( tr_sp->reset_flag == EVs_RUN_MODE )
#endif


/*################################################################
  ##### Handshake routine with TPA.  Data is transfered back and
  ##### forth, as needed.
  ################################################################*/

#if !TPA   

evc_Pgid EVt_next_pin(evc_Pgid, int );



reg_names get_ppmu_clamp_register(boolean high)
{

   if(high)
       return (reg_names) PEPPCH;
    else
	return (reg_names) PEPPCL;
}




#include<evx_commands.hxx>
#include<evIterator.hxx>
#include<rtts_stubs.h>
#include<Device.hxx>
#include<TestProg_TRIL.hxx>
#define EV_MAX_ERROR_PINS 4
#define MAX_PE_BOARDS (MAX_TESTER_PINS_ARRAYSIZE/PINS_PER_PE)

/* Struct used to store the error message info on the pins that caused the termination clamp fault */
   
struct EVe_PinErrorInfo {
    int TestChan;
    int Site;
    const char *PinName;
    EVe_PinErrorInfo () : TestChan (-1), Site (-1), PinName (NULL) {}
};
#endif


#if defined(TPA)


extern void eve_connect(const EV_Pgid& pin_def, ev_RTLS_relays relay_cntl, float delay);
extern void eve_disconnect(const EV_Pgid& pin_def, ev_RTLS_relays relay_cntl, float);

// Temp. Hack, Niraj : DCV / Calibration group needs to identify what they needs to do
extern int UTL_GetFirstHsioResource ();
#define HSIOTX1P (UTL_GetFirstHsioResource ())

struct EVe_SerdesADCBuff {

    EVe_SerdesADCBuff();
    EVe_SerdesADCBuff( int32 buff, int cnt );
    EVe_SerdesADCBuff( const EVe_SerdesADCBuff & );
 
    int32 getBuff() { return buff; }
    bool operator < (const EVe_SerdesADCBuff &rhs ) { return (cnt < rhs.cnt); }
    EVe_SerdesADCBuff &operator = (const EVe_SerdesADCBuff &rhs )
    {
	if( this == &rhs )
	    return *this;
	else {
	    buff = rhs.buff;
	    cnt  = rhs.cnt;
	}
	return *this;
    }

    static bool grpSortAlgo( EVe_SerdesADCBuff &lhs, EVe_SerdesADCBuff &rhs ) 
    {
	return ( lhs.cnt < rhs.cnt );
    }

    int32 buff;
    int   cnt;
};

EVe_SerdesADCBuff::EVe_SerdesADCBuff():
    buff(0),
    cnt(0)
{

}

EVe_SerdesADCBuff::EVe_SerdesADCBuff( int32 iBuff,
				      int   iCnt  )		       
    : buff( iBuff),
      cnt(   iCnt)
{

}

EVe_SerdesADCBuff::EVe_SerdesADCBuff( const EVe_SerdesADCBuff &src )
{
    buff  = src.buff;
    cnt   = src.cnt;
}



struct EVe_SerdesADC {
    EVe_SerdesADC(const EV_Pgid &pgId);
    ~EVe_SerdesADC();
    int32 getADCBuff( int idx ) { return m_ADCBuff[idx].buff ;}

    EVe_SerdesADCBuff m_ADCBuff[EV_NUM_HSIO_PINS/EV_NUM_HSIO_PINS_PER_BRD];
};

EVe_SerdesADC::EVe_SerdesADC(const EV_Pgid &pgId )
{
    TPAPinIterator pin_iter (pgId);    
    int           Pin;
    evPin         TempPin;
    
    //memset( m_uiBuff, 0, sizeof(EVe_SerdesADCBuff) * (EV_NUM_HSIO_PIN/8) );
    while((Pin = pin_iter.Next ()) != TR_NULL_PIN) {
	TempPin.Set (Pin);
	ev_SiteIterator site_iter (cxt ->ActiveSites );
	for( ev_SiteNumber site = site_iter.Start(); site_iter.Done() == FALSE; site = site_iter.Next() ) {
	    int32 tChan   = TempPin.MapToTestCh(site);
	    int   tIdx    = (tChan - HSIOTX1P) / EV_NUM_HSIO_PINS_PER_BRD;
	    int   tOffset = (tChan - HSIOTX1P) % EV_NUM_HSIO_PINS_PER_BRD;
	    m_ADCBuff[tIdx].buff |=  BIT0 << tOffset;
	    m_ADCBuff[tIdx].cnt++;
	}
    }
}

EVe_SerdesADC::~EVe_SerdesADC()
{

}

class EVe_SerdesADCIterator {

public:
    EVe_SerdesADCIterator( const EVe_SerdesADC & );
    ~EVe_SerdesADCIterator();
    void Start();
    void Next();
    boolean           Done();
    int               GetCurPos() { return m_CurPosition; }
    int               GetCurTCh() { return (m_CurPosition * EV_NUM_HSIO_PINS_PER_BRD + HSIOTX1P ); }
    int32             GetCurBuf() { return m_serdesADC.getADCBuff( m_CurPosition ); }
private:
    int           m_CurPosition;
    int           m_MaxPosition;
    EVe_SerdesADC m_serdesADC;
};

EVe_SerdesADCIterator::EVe_SerdesADCIterator(const EVe_SerdesADC &serdesADC ):
    m_CurPosition(0),
    m_MaxPosition(EV_NUM_HSIO_PINS/EV_NUM_HSIO_PINS_PER_BRD),
    m_serdesADC(serdesADC)
{
    int ii = 0;
    for( ii = m_MaxPosition; ii > 0; ii-- ) {
	if( m_serdesADC.m_ADCBuff[ii].cnt != 0 ){
	    m_MaxPosition = ii;
	    break;
	}
    }
}

EVe_SerdesADCIterator::~EVe_SerdesADCIterator()
{

}

void
EVe_SerdesADCIterator::Start()
{
    int ii =0;
    for( ii =0; ii < m_MaxPosition; ii++ ) {
	if( m_serdesADC.m_ADCBuff[ii].cnt != 0 ){
	    m_CurPosition = ii;
	    break;
	}
    }
}

void
EVe_SerdesADCIterator::Next()
{
    int ii = 0;
    m_CurPosition++;
    for( ii =m_CurPosition; ii < m_MaxPosition; ii++ ) {
	if( m_serdesADC.m_ADCBuff[ii].cnt != 0 ){
	    break;
	}
    }
    m_CurPosition = ii;
}

boolean
EVe_SerdesADCIterator::Done()
{
    return((boolean) (m_CurPosition >= m_MaxPosition));
}


void EV_ARRAY_WRITE (reg_names reg, PinStruct pin_array, int32 val)
{
    for (int ii = 0; ii < pin_array.NumPinData; ii++)
    {           
        evWrite (reg, (EV_Pgid)pin_array.PinData[ii], val);
    }                           
}                               

void EV_ARRAY_WRITE_F (reg_names reg, PinStruct pin_array, ev_multi_float *val)
{
    ev_multi_int32 dummy_multi_rng = 0;
    for (int ii = 0; ii < pin_array.NumPinData; ii++)
    {           
        if (val[ii] != ev_multi_float(TR_NO_FLOAT))
        {
            if (val[ii].GetState () != ev_multi_float::GT_NO_CHANGE)
            {
                evWrite (reg, (EV_Pgid)pin_array.PinData[ii], val[ii], dummy_multi_rng);
            }
        }
    }                           
}                               

int32 EV_ARRAY_READ (reg_names reg, PinStruct pin_array)
{       
    int first = 1;
    int32 ret_val = 0;
    for (int ii = 0; ii < pin_array.NumPinData; ii++)
    {                           
        int32 tmp_read = evRead (reg, (EV_Pgid)pin_array.PinData[ii], tmp_read);
        if (first)                                                                                                                                    {                                           
            first = tmp_read;                                       
        }                                                                   
        else if (tmp_read != ret_val)                                               
        {                                                                                       
            ret_val = TR_MULTI_INT;                                                                             
            return ret_val;                                                                                                 
        }                                                                                                                           
    }                                                                                                                                   
    return TR_MULTI_INT;     //Added for Insure++
			     //TR_MULTI_INT is saftest return
			     //Function use by EVe_VoltagePmu.cxx, EVe_Utilites.cxx, and EVe_CurrentPmu.cxx only.
}        

bool ev_HSIO_PPmuNotBusy_ch(const evTestCh &evChan, int32 busyMask ) 
{
    for (int zz = 0; zz < 60000; zz++){ //max 11 sec for max 32K averages
	bool Done = true;
#if defined(PHASE_TPA)	
	int32 tempVal =evReg.Read( BPEST, evChan);
        TR_DEBUG2(EV_TEST_VOLTAGE_PMU, BIT_0,0, "BPEST = %x, busyMask= %x ", tempVal, busyMask );
                  
	if (tempVal & busyMask) {
	    Done = false;
	}
#else
	Done = TRUE;
#endif
	
	if (Done)
	    return true;
	sched_yield();
    }
    return false;
}

bool ev_HSIO_PPmuNotBusy( const EV_Pgid &Pgid, int32 busyMask )
{
    for (int zz = 0; zz < 60000; zz++){ //max 11 sec for max 32K averages
	bool Done = true;
#if defined(PHASE_TPA)
	
	int tch = TR_NULL_PIN;
	evHsioIterator HsioChanIter(Pgid.GetGroupIndex(), evHsioIterator::ev_hsio_chan_grp_32);
	while( (tch = HsioChanIter.Next()) != TR_NULL_PIN ) {
	    
	    int32 tempVal =evReg.Read( BPEST, tch);
	    TR_DEBUG2(EV_TEST_VOLTAGE_PMU, BIT_0,0, "BPEST = %x, busyMask= %x ", tempVal, busyMask );
	    
	    if (tempVal & busyMask) {
		Done = false;
	    }
	}
#else
	Done = TRUE;
#endif
	
	if (Done)
	    return true;
	sched_yield();
    }
    return false;
}
/* Check the status of the GLINK between the TLBD and THBD.  If the link
   is up then the test head is powered up, if down powered down */


static bool PPMUNotBusy(int32 *PollChans, int NumPollChans, tr_float_t /* PollWait */ = 200e-6)
{
    for (int zz = 0; zz < 60000; zz++){ //max 11 sec for max 32K averages
	bool Done = true;
	for (int ii = 0; ii < NumPollChans; ii++) {
	    if (evReg.Read(PPBUG, PollChans[ii]) & 0x3) {
		Done = false;
		break;
	    }
	}
	if (Done)
	    return true;
	sched_yield();
    }
    return false;
}

int ev_PpmuMakeMeasurement(EV_Pgid &PinDef, int Average) { // returns 0 when test head ready, 1 if measure failed (timed out)

  if (tr_sp -> hwp_to_hw) {
    int Pin;
    evTestCh Channel;
    int FirstChan = -1;
    if (Average == TR_NO_INT)
	Average = 1;

    unsigned32 BdFlag[(FX1_MAX_TESTER_PINS/PINS_PER_PE)/32];
    memset(BdFlag, char(0), sizeof(BdFlag));
    int PollChans[FX1_MAX_TESTER_PINS/PINS_PER_PE];
    int NumPollChans = 0;
    int InhMask[(FX1_MAX_TESTER_PINS*2)/PINS_PER_PE]; // SPR125632, Big enough for 32 pins on FX2
    memset(InhMask, char(0), sizeof(InhMask)); // SPR125632, only measure pins being used
    TPAPinIterator PinLoop(PinDef);
    while ((Pin = PinLoop.Next()) != TR_NULL_PIN) {
	TPASinglePinIterator SLoop(Pin);
	while(( Channel = SLoop.Next()) != TR_NULL_PIN) {    
	    int inh_bd = Channel / PINS_PER_PE;	    // For the PEM inhibit mask, need to handle upper reg on FX2
	    int bd = (Channel & FX1_512PIN_MASK) / PINS_PER_PE;		// only poll lower pins on FX2
	    InhMask[inh_bd] |= (1 << (Channel % PINS_PER_PE)); // SPR125632, Set the pins in the board array
	    if (bd < 32) {
		if ((BdFlag[bd >> 5] & (0x1 << (bd & 0x1F))) == 0) {
		    PollChans[NumPollChans++] = bd * PINS_PER_PE;
		    BdFlag[bd >> 5] |= (0x1 << (bd & 0x1F));
		}
	    }
	}
    }

    ev_conf.SyncToFirmware();		// verify no firmware state machine is active
    ev_conf.ResolveDACLevelsBusy();	// verify that all DAC round robin tasks are complete

   // throw away the first measurement for PECFX only
    if( ev_conf.HasPinAttr(PinDef, evAttr_PECFX) ) {

      evTestChAttrFilter FX_Filter (evAttr_PECFX);
      evReg.Write( CBALL, 0, 0x3 );
      evReg.Write( PPAV,  0, EVr_PPMU_AVG_WP );
      evReg.Write( CBALL, 0, 0x2 );

      ev_delay (400e-6);
      for (int jj = 0; jj < NumPollChans; jj++)
	evReg.Write (PPBUG, PollChans[jj], EVr_PPMU_MEASURE_CMD);

      ev_delay (400e-6);
      if( !PPMUNotBusy(PollChans, NumPollChans) ) {
	return 1;
      }
    }

    int prog_avg = 0;
    /* Rolled into common code below
    if (Average < 2) {			// single average value
	evReg.Write (CBALL,  0, 0x3);
	evReg.Write(PPAV, 0, EVr_PPMU_AVG_WP);
	evReg.Write (CBALL,  0, 0x2);
	for (int ii = 0; ii < NumPollChans; ii++)
	    evReg.Write (PPBUG, PollChans[ii], EVr_PPMU_MEASURE_CMD);
	return (PPMUNotBusy(PollChans, NumPollChans) ? 0 : 1);
    }
    */

    if(Average > 128) // The maximum number of samples that the ppmu can handle is 128.
        Average = 128;
    if (Average >= 2) {
        //write number of averages to PPAV 2^AC where AC is the register value.
        int32 jj = 0, num_avg = Average;
   
	while(num_avg){num_avg>>=1;jj++;}
	if(jj > EVr_PPMU_AVG_MAX_REG)  jj = EVr_PPMU_AVG_MAX_REG;
	prog_avg |= ((Average == 1<<(jj-1)?jj-1:jj)<<EVr_PPMU_AVG_START_BIT);
    }
    evReg.Write (CBALL,  0, 0x3);
    evReg.Write (PEMINH, 0, 0x1FFFF); // Inhibit all pins from measurement to start
    evReg.Write (PPAV, 0, prog_avg | EVr_PPMU_AVG_WP);
    evReg.Write (CBALL,  0, 0x2);
    
    for (int ii = 0; ii < (FX1_MAX_TESTER_PINS*2)/PINS_PER_PE;ii++) {
        if (InhMask[ii]) {
	    if (InhMask[ii] == 1 || InhMask[ii] == 256) // Workaround for SPR125925, remove when FPGA fixed
	      InhMask[ii] = 257; // Workaround for SPR125925, remove when FPGA fixed
	    evReg.Write(PEMINH, ii * PINS_PER_PE, (~InhMask[ii] & 0xFFFF) | 0x10000);
	}
    }
    for (int ii = 0; ii < NumPollChans; ii++)
	 evReg.Write (PPBUG, PollChans[ii], EVr_PPMU_MEASURE_CMD);
    int BusyRet = PPMUNotBusy(PollChans, NumPollChans) ? 0 : 1;
    evReg.Write (CBALL,  0, 0x3);
    evReg.Write (PEMINH, 0, 0x10000); // Restore PEM inhibit
    evReg.Write (CBALL,  0, 0x2);

    return (BusyRet);
  }
   return 0;
}

int ev_PpmuMakeMeasurement(evTestCh &Channel/*channel*/, int Average) { // returns 0 when test head ready, 1 if measure failed (timed out)

  if (tr_sp -> hwp_to_hw) {
    // throw away the first measurement for PECFX
    if(ev_conf.GetFXBoardChanMap (Channel) == EVb_PECFX ) {

	int32 ppbugMastChan = Channel.Get();
	ppbugMastChan = ppbugMastChan & 0x3f0; // PPBUG FMT16 upto 1024 channel 

	if( !PPMUNotBusy(&ppbugMastChan, 1) ) {
	    return 1;
	}

	evReg.Write (PPAV, Channel, EVr_PPMU_AVG_WP );
	evReg.Write (PEMINH, Channel, 0x10000);

	ev_delay (400e-6);
	evReg.Write (PPBUG, Channel, EVr_PPMU_MEASURE_CMD);
	ev_delay (400e-6);
    }


    if(evReg.Read(PPBUG, Channel) & 0x3){		// If it is busy, wait for it to come back
	for (int zz = 0; zz < 60000; zz++){ //max 11 sec for max 32K averages
	    if(!(evReg.Read(PPBUG, Channel) & 0x3))
		break;
	   sched_yield();
	}
    }
	// First inhibit the measurements on all the channels and then 
	// issue the measure command on the desired channel.
    evReg.Write (CBALL,  0, 0x3);
    evReg.Write (PEMINH, 0, 0x1FFFF);
    evReg.Write (CBALL,  0, 0x2);
    evReg.Write (PEMINH, Channel, (0x10000 | ~(1 << (Channel & 0xf))));
    if (Average < 2) {
	evReg.Write(PPAV, Channel, EVr_PPMU_AVG_WP);
	evReg.Write (PPBUG, Channel, EVr_PPMU_MEASURE_CMD); //first measurement to throw away
    	ev_delay (100e-6);				// changed to 100uS since it is followed by the busy poll
	
	for (int zz = 0; zz < 60000; zz++){ 		//max 11 sec for max 32K averages
	    if(!(evReg.Read(PPBUG, Channel) & 0x3))
		break;
	    sched_yield();
	}
	evReg.Write (CBALL,  0, 0x3);			// restore inhibit
	evReg.Write (PEMINH, 0, 0x10000);
	evReg.Write (CBALL,  0, 0x2);
	return 0;					// done with single, get out
    }

    if(Average > 128) // The maximum number of samples that the ppmu can handle is 128.
	Average = 128;
    
    //write number of averages to PPAV 2^AC where AC is the register value.
    int32 jj = 0, num_avg = Average;
    while(num_avg){num_avg>>=1;jj++;}
    if(jj > EVr_PPMU_AVG_MAX_REG)  jj = EVr_PPMU_AVG_MAX_REG;
    
    evReg.Write (CBALL,  0, 0x3);
    evReg.Write(PPAV, 0, ((Average == 1<<(jj-1)?jj-1:jj) << EVr_PPMU_AVG_START_BIT) | EVr_PPMU_AVG_WP);
    evReg.Write (CBALL,  0, 0x2);
    
    evReg.Write (PPBUG, Channel, EVr_PPMU_MEASURE_CMD);
    
    ev_delay (100e-6);		// changed to 100uS since it is followed by the busy poll

    for (int ii = 0; ii < 60000; ii++) { //max 11 sec for max 32K averages
	if(!(evReg.Read(PPBUG, Channel) & 0x3)) {
	    evReg.Write (CBALL,  0, 0x3);
	    evReg.Write (PEMINH, 0, 0x10000);
	    evReg.Write (CBALL,  0, 0x2);
	    return 0;
	}
	sched_yield();
    }
    
    return 1;
  }
  else { // simulate mode
    return 0;
  }
}

int ev_PpmuMakeMeasurement(unsigned short *InhibitMask, int NumBoards, int Average) { // returns 0 when test head ready, 1 if measure failed (timed out)

  if (tr_sp -> hwp_to_hw) {
   tr_assert(InhibitMask != NULL);
   int ii = 0, zz = 0;

   evReg.Write(CBALL, 0, 0x3);
   evReg.Write(PEMINH, 0, 0x1FFFF);			// inhibit all channels to start
   evReg.Write(CBALL, 0, 0x2);
   for (ii = 0; ii < NumBoards; ii++) {
	if (InhibitMask[ii])
	    evReg.Write(PEMINH, ii * PINS_PER_PE, 0x10000 | (~(InhibitMask[ii])));
   }

   ev_conf.SyncToFirmware();		// verify no firmware state machine is active
   ev_conf.ResolveDACLevelsBusy();	// verify that all DAC round robin tasks are complete

   unsigned32 BdFlag[(MAX_TESTER_PINS_ARRAYSIZE/PINS_PER_PE)/32];//64 cards total;need 1 flag for each card to indicate done(2 x 32bit)

   evReg.Write (PPAV, 0, EVr_PPMU_AVG_WP);
   // throw away the first measurement
   for (int jj = 0; jj < NumBoards; jj++) {
       if (InhibitMask[jj]) {

	   int ppbugMastCh = jj * PINS_PER_PE;
	   if(ev_conf.GetFXBoardChanMap (ppbugMastCh) == EVb_PECFX ) {
	       if( !PPMUNotBusy( &ppbugMastCh, 1) ) 
		   return 1;

	       ev_delay( 400e-6);
	       evReg.Write( PPBUG, ppbugMastCh, EVr_PPMU_MEASURE_CMD );
	       ev_delay( 400e-6);
	       if( !PPMUNotBusy( &ppbugMastCh, 1) ) {
		   return 1;
	       }
	   }
       }
   }


   if (Average < 2) {
       evReg.Write (CBALL,  0, 0x3);
       evReg.Write(PPAV, 0, EVr_PPMU_AVG_WP);
       evReg.Write (PPBUG, 0, EVr_PPMU_MEASURE_CMD);
       evReg.Write (CBALL,  0, 0x2);

       memset(BdFlag, char(0), sizeof(BdFlag));
       ev_delay(100e-6);
       for (zz = 0; zz < 60000; zz++) { //max 11 sec for max 32K averages
           bool NotDone = false;
           for (ii = 0; ii < NumBoards; ii++) {
              if ((InhibitMask[ii] != 0) && !(BdFlag[ii >> 5] & (1 << (ii & 0x1F)))) {//if channels on board are enabled and the card has not reported done
		if (!(evReg.Read(PPBUG, ii * PINS_PER_PE) & 0x3))//if board done
		   BdFlag[ii >> 5] |= (1 << (ii & 0x1F));//set board flag indicating done
                else
                   NotDone = true;
              }
           }
           if (NotDone == false)//if done then exit loop
              break;
           sched_yield();
       }
       evReg.Write(CBALL, 0, 0x3);
       evReg.Write(PEMINH, 0, 0x10000);			// enable all channels again
       evReg.Write(CBALL, 0, 0x2);
       return 0;
   } else {

   if(Average > 128) // The maximum number of samples that the ppmu can handle is 128.
       Average = 128;

   //write number of averages to PPAV 2^AC where AC is the register value.
   int32 jj = 0, num_avg = Average;
   while (num_avg){num_avg>>=1;jj++;}
   if (jj > EVr_PPMU_AVG_MAX_REG)  jj = EVr_PPMU_AVG_MAX_REG;
   
   evReg.Write (CBALL,  0, 0x3);
   evReg.Write(PPAV, 0, ((Average == (1<<jj-1)?jj-1:jj) << EVr_PPMU_AVG_START_BIT) | EVr_PPMU_AVG_WP);
   evReg.Write (PPBUG, 0, EVr_PPMU_MEASURE_CMD);
   evReg.Write (CBALL,  0, 0x2);
      
   ev_delay (100e-6);
   memset(BdFlag, char(0), sizeof(BdFlag));
   for (zz = 0; zz < 60000; zz++) { //max 11 sec for max 32K averages
       bool NotDone = false;
       for (ii = 0; ii < NumBoards; ii++) {
          if ((InhibitMask[ii] != 0) && !(BdFlag[ii >> 5] & (1 << (ii & 0x1F)))) {//if channels on board are enabled and the card has not reported done
            if (!(evReg.Read(PPBUG, ii * PINS_PER_PE) & 0x3))//if board done
               BdFlag[ii >> 5] |= (1 << (ii & 0x1F));//set board flag indicating done
            else
               NotDone = true;
          }
       }
       if (NotDone == false)//if done then exit loop
          break;
       sched_yield();
   }
   evReg.Write(CBALL, 0, 0x3);
   evReg.Write(PEMINH, 0, 0x10000);			// enable all channels again
   evReg.Write(PPAV, 0, EVr_PPMU_AVG_WP);		// insure averaging is off
   evReg.Write(CBALL, 0, 0x2);
   }
  }
   return 0;
}

static void ev_PpmuPreConnectInternal(const EV_Pgid& pin_def, ev_RTLS_on_off state, enum evAttrFlags pinAttr)
{
/* The measurements are made in parallel so all the relays have to be */
/* set for a measurement once in the beginning and reset at the end.  */

    // If the pin group has PECFX attributes
    if (ev_conf.HasPinAttr(pin_def, pinAttr)){
	
 	evTestChAttrFilter FX_Filter (pinAttr); // Set the PECFX filter
	
	if (state == RSEQ_SWAP_FROM) {
	    eve_disconnect (pin_def, DCL_RELAY, EVr_PIN_RELAY_DELAY);
	    int perly_val = evRead (PERLY, pin_def, perly_val);// perly_val will be returned as TR_MULTI_INT (0x7ffffff1) 
	                                                              // if all the pins in the given pgid donot have same value 
	                                                              // i.e. different relays might be closed for different pins
	                                                              // see SPR id # 84430 for details.
	    
	    if ( ((perly_val & EVr_MEAS_RELAY_MASK) == 0) || (perly_val == TR_MULTI_INT)){// Pins may have different relay positions, 
		// so switch ON the relay for remaining pins
		evWrite (PERLY, pin_def, EVr_MEAS_RELAY_ON);
		ev_delay (250e-6);
	    }
	    if ( ((perly_val & EVr_PPMU_RELAY_MASK) != EVr_PPMU_RELAY_MASK) || (perly_val == TR_MULTI_INT)) {
		evWrite (PERLY, pin_def, EVr_PPMU_RELAY_ON);
		ev_delay (500e-6);
	    }
	}
	else if (state == RSEQ_SWAP) {
	    int perly_val = evRead (PERLY, pin_def, perly_val);
	    if ( ((perly_val & EVr_MEAS_RELAY_MASK) == 0) || (perly_val == TR_MULTI_INT)) {
		evWrite (PERLY, pin_def, EVr_MEAS_RELAY_ON);
		ev_delay (250e-6);
	    }
	    if ( ((perly_val & EVr_PPMU_RELAY_MASK) != EVr_PPMU_RELAY_MASK) || (perly_val == TR_MULTI_INT)) {
		evWrite (PERLY, pin_def, EVr_PPMU_RELAY_ON);
		ev_delay (500e-6);
	    }
	    eve_disconnect (pin_def, DCL_RELAY, EVr_PIN_RELAY_DELAY);
	}
	else if (state == RSEQ) {
	    int perly_val = evRead (PERLY, pin_def, perly_val);
	    if ( ((perly_val & EVr_MEAS_RELAY_MASK) != EVr_MEAS_RELAY_MASK) || (perly_val == TR_MULTI_INT)) {
		evWrite (PERLY, pin_def, EVr_MEAS_RELAY_ON);
		ev_delay (250e-6);
	    }
	    if ( ((perly_val & EVr_PPMU_RELAY_MASK) != EVr_PPMU_RELAY_MASK) || (perly_val == TR_MULTI_INT)) {
		evWrite (PERLY, pin_def, EVr_PPMU_RELAY_ON);
		ev_delay (500e-6);
	    }
	}
    }
}

void ev_PpmuPreConnect(const EV_Pgid& pin_def, ev_RTLS_on_off state)
{
    ev_PpmuPreConnectInternal(pin_def, state, evAttr_PECFX);
    ev_PpmuPreConnectInternal(pin_def, state, evAttr_PECHV);
    ev_PpmuPreConnectInternal(pin_def, state, evAttr_PECHS);
    ev_PpmuPreConnectInternal(pin_def, state, evAttr_PECHD);
}

void ev_PpmuPreConnect(evTestCh *test_pins, int num_chans, ev_RTLS_on_off state)
{
    if ((test_pins != NULL) && (num_chans > 0)) {
	int ii = 0;
	bool delay_needed = false;
	int perly_vals[PINS_PER_TPA * 4];
	if (state == RSEQ_SWAP_FROM) {
	    for (ii = 0; ii < num_chans; ii++)
	    	evReg.Write (PERLY, test_pins[ii], EVr_DUT_RELAY_OFF);
	    ev_set_delay(250e-6);

	    for (ii = 0; ii < num_chans; ii++)
	    	perly_vals[ii] = evRead (PERLY, test_pins[ii], perly_vals[ii]);
	    ev_delay_wait();
	    
	    delay_needed = false;
	    for (ii = 0; ii < num_chans; ii++) {
	    	if ((perly_vals[ii] & EVr_MEAS_RELAY_MASK) == 0) {
		    evReg.Write (PERLY, test_pins[ii], EVr_MEAS_RELAY_ON);
		    delay_needed = true;
		}
	    }
	    if (delay_needed)
	    	ev_delay(250e-6);

	    delay_needed = false;
	    for (ii = 0; ii < num_chans; ii++) {
	    	if (((perly_vals[ii] & EVr_PPMU_RELAY_MASK) != EVr_PPMU_RELAY_MASK) || (perly_vals[ii] == TR_MULTI_INT)) {
		    evReg.Write (PERLY, test_pins[ii], EVr_PPMU_RELAY_ON);
		    delay_needed = true;
		}
	    }
	    if (delay_needed)
	    	ev_delay(250e-6);
	}
	else if (state == RSEQ_SWAP) {
	    for (ii = 0; ii < num_chans; ii++)
	    	perly_vals[ii] = evRead (PERLY, test_pins[ii], perly_vals[ii]);
	    delay_needed = false;
	    for (ii = 0; ii < num_chans; ii++) {
	    	if (((perly_vals[ii] & EVr_MEAS_RELAY_MASK) == 0) || (perly_vals[ii] == TR_MULTI_INT)) {
		    evReg.Write (PERLY, test_pins[ii], EVr_MEAS_RELAY_ON);
		    delay_needed = true;
		}
	    }
	    if (delay_needed)
	    	ev_delay(250e-6);

	    delay_needed = false;
	    for (ii = 0; ii < num_chans; ii++) {
	    	if (((perly_vals[ii] & EVr_PPMU_RELAY_MASK) != EVr_PPMU_RELAY_MASK) || (perly_vals[ii] == TR_MULTI_INT)) {
		    evReg.Write (PERLY, test_pins[ii], EVr_PPMU_RELAY_ON);
		    delay_needed = true;
		}
	    }
	    if (delay_needed)
	    	ev_delay(250e-6);

	    for (ii = 0; ii < num_chans; ii++)
	    	evReg.Write (PERLY, test_pins[ii], EVr_DUT_RELAY_OFF);
	    ev_delay(250e-6);
	}
	else if (state == RSEQ) {
	    for (ii = 0; ii < num_chans; ii++)
	    	perly_vals[ii] = evRead (PERLY, test_pins[ii], perly_vals[ii]);

	    delay_needed = false;
	    for (ii = 0; ii < num_chans; ii++) {
	    	if (((perly_vals[ii] & EVr_MEAS_RELAY_MASK) != EVr_MEAS_RELAY_MASK) || (perly_vals[ii] == TR_MULTI_INT)) {
		    evReg.Write (PERLY, test_pins[ii], EVr_MEAS_RELAY_ON);
		    delay_needed = true;
		}
	    }
	    if (delay_needed)
	    	ev_delay(250e-6);

	    delay_needed = false;
	    for (ii = 0; ii < num_chans; ii++) {
	    	if (((perly_vals[ii] & EVr_PPMU_RELAY_MASK) != EVr_PPMU_RELAY_MASK) || (perly_vals[ii] == TR_MULTI_INT)) {
		    evReg.Write (PERLY, test_pins[ii], EVr_PPMU_RELAY_ON);
		    delay_needed = true;
		}
	    }
	    if (delay_needed)
	    	ev_delay(250e-6);
	}
    }
}
void ev_PpmuPreConnectArray(PinStruct pin_array, ev_RTLS_on_off state)
{
/* The measurements are made in parallel so all the relays have to be */
/* set for a measurement once in the beginning and reset at the end.  */

    boolean HasFXPins = FALSE;
    
    for (int ii = 0; ii < pin_array.NumPinData; ii++){
	
        if(ev_conf.HasPinAttr((EV_Pgid)pin_array.PinData[ii], evAttr_PECFX) ||
	   ev_conf.HasPinAttr((EV_Pgid)pin_array.PinData[ii], evAttr_PECHV) ||
	   ev_conf.HasPinAttr((EV_Pgid)pin_array.PinData[ii], evAttr_PECHS) ||
	   ev_conf.HasPinAttr((EV_Pgid)pin_array.PinData[ii], evAttr_PECHD)) {
	    HasFXPins = TRUE;
	}
    }
    if (HasFXPins){
        if (state == RSEQ_SWAP_FROM) {
	    EV_ARRAY_WRITE (PERLY, pin_array, EVr_DUT_RELAY_OFF);
	    int perly_val = EV_ARRAY_READ (PERLY, pin_array);
	    if (((perly_val & EVr_MEAS_RELAY_MASK) == 0) || (perly_val == TR_MULTI_INT)) {
		EV_ARRAY_WRITE (PERLY, pin_array, EVr_MEAS_RELAY_ON);
		ev_delay (250e-6);
	    }
	    if (((perly_val & EVr_PPMU_RELAY_MASK) != EVr_PPMU_RELAY_MASK) || (perly_val == TR_MULTI_INT)) {
		EV_ARRAY_WRITE (PERLY, pin_array, EVr_PPMU_RELAY_ON);
		ev_delay (500e-6);
	    }
	}
	else if (state == RSEQ_SWAP) {
	    int perly_val = EV_ARRAY_READ (PERLY, pin_array);
	    if (((perly_val & EVr_MEAS_RELAY_MASK) == 0) || (perly_val == TR_MULTI_INT)) {
		EV_ARRAY_WRITE (PERLY, pin_array, EVr_MEAS_RELAY_ON);
		ev_delay (250e-6);
	    }
	    if (((perly_val & EVr_PPMU_RELAY_MASK) != EVr_PPMU_RELAY_MASK) || (perly_val == TR_MULTI_INT)) {
		EV_ARRAY_WRITE (PERLY, pin_array, EVr_PPMU_RELAY_ON);
		ev_delay (500e-6);
	    }
	    EV_ARRAY_WRITE (PERLY, pin_array, EVr_DUT_RELAY_OFF);
	    ev_delay (EVr_PIN_RELAY_DELAY);
	}
	else if (state == RSEQ) {
	    int perly_val = EV_ARRAY_READ (PERLY, pin_array);
	    if (((perly_val & EVr_MEAS_RELAY_MASK) == 0) || (perly_val == TR_MULTI_INT)) {
		EV_ARRAY_WRITE (PERLY, pin_array, EVr_MEAS_RELAY_ON);
		ev_delay (250e-6);
	    }
	    if (((perly_val & EVr_PPMU_RELAY_MASK) != EVr_PPMU_RELAY_MASK) || (perly_val == TR_MULTI_INT)) {
		EV_ARRAY_WRITE (PERLY, pin_array, EVr_PPMU_RELAY_ON);
		ev_delay (500e-6);
	    }
	}
    }
}

static void ev_PpmuPostConnectInternal(const EV_Pgid& pin_def, ev_RTLS_on_off state, enum evAttrFlags pinAttr)
{
    if (ev_conf.HasPinAttr(pin_def, pinAttr)){
        evTestChAttrFilter FX_Filter (pinAttr); // Set the PEC filter
	if (state == RSEQ_SWAP_FROM) {
	    evWrite (PERLY, pin_def, EVr_MEAS_RELAY_OFF);
	    evWrite (PERLY, pin_def, EVr_DUT_RELAY_ON);
	    ev_delay (250e-6);
	}
	else if (state == RSEQ_SWAP) {
	    evWrite (PERLY, pin_def, EVr_DUT_RELAY_ON);
	    evWrite (PERLY, pin_def, EVr_MEAS_RELAY_OFF);
	    ev_delay (250e-6);
	}
	else if (state == RSEQ) {
	    evWrite (PERLY, pin_def, EVr_MEAS_RELAY_OFF);
	    ev_delay (50e-6);
	}
    }
}

void ev_PpmuPostConnect(const EV_Pgid& pin_def, ev_RTLS_on_off state)
{
   // If the pin group has PECFX attributes
    ev_PpmuPostConnectInternal(pin_def, state, evAttr_PECFX);
    ev_PpmuPostConnectInternal(pin_def, state, evAttr_PECHV);
    ev_PpmuPostConnectInternal(pin_def, state, evAttr_PECHS);
    ev_PpmuPostConnectInternal(pin_def, state, evAttr_PECHD);
}

void ev_PpmuPostConnect(evTestCh *test_pins, int num_chans, ev_RTLS_on_off state)
{
    if ((test_pins != NULL) && (num_chans > 0)) {
	int ii = 0;
	if (state == RSEQ_SWAP_FROM) {
	    for (ii = 0; ii < num_chans; ii++)
		evReg.Write (PERLY, test_pins[ii], EVr_MEAS_RELAY_OFF);
	    ev_delay(250e-6);

	    for (ii = 0; ii < num_chans; ii++)
		evReg.Write (PERLY, test_pins[ii], EVr_DUT_RELAY_ON);
	    ev_delay(250e-6);
	}
	else if (state == RSEQ_SWAP) {
	    for (ii = 0; ii < num_chans; ii++)
		evReg.Write (PERLY, test_pins[ii], EVr_DUT_RELAY_ON);
	    ev_delay(250e-6);

	    for (ii = 0; ii < num_chans; ii++)
		evReg.Write (PERLY, test_pins[ii], EVr_MEAS_RELAY_OFF);
	    ev_delay(250e-6);
	}
	else if (state == RSEQ) {
	    for (ii = 0; ii < num_chans; ii++)
		evReg.Write (PERLY, test_pins[ii], EVr_MEAS_RELAY_OFF);
	    ev_delay(250e-6);
	}
    }
}

void ev_PpmuPostConnectArray(PinStruct pin_array, ev_RTLS_on_off state)
{

    boolean HasFXPins = FALSE;
    
    for (int ii = 0; ii < pin_array.NumPinData; ii++){
	
        if(ev_conf.HasPinAttr((EV_Pgid)pin_array.PinData[ii], evAttr_PECFX) ||
	   ev_conf.HasPinAttr((EV_Pgid)pin_array.PinData[ii], evAttr_PECHV) ||
	   ev_conf.HasPinAttr((EV_Pgid)pin_array.PinData[ii], evAttr_PECHS) ||
	   ev_conf.HasPinAttr((EV_Pgid)pin_array.PinData[ii], evAttr_PECHD)) {
	    HasFXPins = TRUE;
	}
    }
    // If the pin group has PECFX attributes
    if(HasFXPins) {
        if (state == RSEQ_SWAP_FROM) {
	    EV_ARRAY_WRITE (PERLY, pin_array, EVr_MEAS_RELAY_OFF);
	    EV_ARRAY_WRITE (PERLY, pin_array, EVr_DUT_RELAY_ON);
	    ev_delay (250e-6);
	}
	else if (state == RSEQ_SWAP) {
	    EV_ARRAY_WRITE (PERLY, pin_array, EVr_DUT_RELAY_ON);
	    EV_ARRAY_WRITE (PERLY, pin_array, EVr_MEAS_RELAY_OFF);
	    ev_delay (250e-6);
	}
	else if (state == RSEQ) {
	    EV_ARRAY_WRITE (PERLY, pin_array, EVr_MEAS_RELAY_OFF);
	    ev_delay (50e-6);
	}
    }
}

void
ev_PmuPreConnect(evTestCh test_pin, ev_RTLS_on_off state, evTestCh vi_chan)
{
      ev_VISettings vi_gate;
      vi_gate.Gate = ev_VISettings::GATE_ON;

      switch (state) {
        case RSEQ:                                            
	    evWrite (PERLY, test_pin, EVr_CAL_RELAY_ON);          // Connect BUS_RLY_0
	    evWrite (PERLY, test_pin, EVr_MEAS_RELAY_ON);         // Connect Measure
	    ev_delay(EVr_PIN_RELAY_DELAY);
            
            ev_vi_action_execute(&vi_chan, 1, VI_SET, &vi_gate, NULL, FALSE);
            ev_delay(500e-6);                                    
	    break;

        case RSEQ_SWAP:
	    evWrite (PERLY, test_pin, EVr_CAL_RELAY_ON);         // Connect BUS_RLY_0
	    evWrite (PERLY, test_pin, EVr_MEAS_RELAY_ON);        // Connect Measure
	    ev_delay(EVr_PIN_RELAY_DELAY);                                     
                    
	    ev_vi_action_execute(&vi_chan, 1, VI_SET, &vi_gate, NULL, FALSE);
            ev_delay(500e-6);

	    evWrite (PERLY, test_pin, EVr_DUT_RELAY_OFF);
	    ev_delay(EVr_PIN_RELAY_DELAY);
	    break;

        case RSEQ_SWAP_FROM:
	    evWrite (PERLY, test_pin, EVr_DUT_RELAY_OFF);
	    evWrite (PERLY, test_pin, EVr_CAL_RELAY_ON);         // Connect BUS_RLY_0
	    evWrite (PERLY, test_pin, EVr_MEAS_RELAY_ON);        // connect Measure
	    ev_delay(EVr_PIN_RELAY_DELAY);                                      

            ev_vi_action_execute(&vi_chan, 1, VI_SET, &vi_gate, NULL, FALSE);
            ev_delay(500e-6);
	    break;
    }

}

void
ev_PmuPostConnect(evTestCh test_pin, ev_RTLS_on_off state, evTestCh vi_chan)
{
    ev_VISettings vi_gate;
    vi_gate.Gate = ev_VISettings::GATE_OFF;
    
      switch (state) {
          case RSEQ:
	      evWrite (PERLY, test_pin, EVr_MEAS_RELAY_OFF);      // Disconnect Measure
	      evWrite (PERLY, test_pin, EVr_CAL_RELAY_OFF);       // Disconnect BUS_RLY_0
	      ev_delay(EVr_PIN_RELAY_DELAY);

              ev_vi_action_execute(&vi_chan, 1, VI_SET, &vi_gate, NULL, FALSE);
	      
	      break;

          case RSEQ_SWAP:
	      evWrite (PERLY, test_pin, EVr_DUT_RELAY_ON);
	      evWrite (PERLY, test_pin, EVr_MEAS_RELAY_OFF);      // Disconnect Measure
	      evWrite (PERLY, test_pin, EVr_CAL_RELAY_OFF);       // Disconnect BUS_RLY_0
	      ev_delay(EVr_PIN_RELAY_DELAY);

              ev_vi_action_execute(&vi_chan, 1, VI_SET, &vi_gate, NULL, FALSE);
              break;

          case RSEQ_SWAP_FROM:
	      evWrite (PERLY, test_pin, EVr_MEAS_RELAY_OFF);      // Disconnect Measure
	      evWrite (PERLY, test_pin, EVr_CAL_RELAY_OFF);       // Disconnect BUS_RLY_0
	      ev_delay(EVr_PIN_RELAY_DELAY);

              ev_vi_action_execute(&vi_chan, 1, VI_SET, &vi_gate, NULL, FALSE);

              evWrite (PERLY, test_pin, EVr_DUT_RELAY_ON);
	      ev_delay(EVr_PIN_RELAY_DELAY);
	      break;
    }
}

///////////////////////////////////////
//Will take the following functions out once the FX1_EVe_DCTest.cxx is modified
//to use the new versions of ev_PmuPreConnect and ev_PmuPostConnect


void ev_MakeChannelArrayUnique(evTestCh *chan_list, int &chan_num)
{
    static evTestCh chan_list_cached[OVI640-OVI1+1+VI16_1216-VI16_1+1+HCOVI640-HCOVI1+1];
    int chan_num_cached = chan_num;
    chan_num = 0;
    int ch;
    for (ch = 0; ch < chan_num_cached; ch++) chan_list_cached[ch] = chan_list[ch];   // save input channels
  
    int vi_used[VI16_1216-VI16_1+1];
    int hcovi_used[HCOVI640-HCOVI1+1];
    int ovi_used[OVI640-OVI1+1];
    
    memset( vi_used, 0, sizeof(vi_used));
    memset( hcovi_used, 0, sizeof(hcovi_used));
    memset( ovi_used, 0, sizeof(ovi_used));
    
    if(chan_list != NULL){
      for (ch = 0; ch < chan_num_cached; ch++) {
	int32 chan = chan_list_cached[ch];
	  
	if ((chan >= OVI1) && (chan <= OVI640) && (ovi_used[chan-OVI1] == 0)) {
	  ovi_used[chan-OVI1]= 1;
	  chan_list[chan_num++] = chan;
	}
	  
	else if ((chan >= VI16_1) && (chan <= VI16_1216) && (vi_used[chan-VI16_1] == 0)) {
	  vi_used[chan-VI16_1]= 1;
	  chan_list[chan_num++] = chan;
	}
        else if ((chan >= VI16B1) && (chan <= VI16B1216) && (vi_used[chan-VI16B1] == 0)) {
	  vi_used[chan-VI16B1]= 1;      //VI16B  and VI16 can't have the same channel, they
	  chan_list[chan_num++] = chan; //can coexist in a system with the max combined number of
	}                               //chans can not be greater than 896.
	else if ((chan >= HCOVI1) && (chan <= HCOVI640) && (hcovi_used[chan-HCOVI1] == 0)) {
	  hcovi_used[chan-HCOVI1]= 1;
	  chan_list[chan_num++] = chan;
	}
	  
      }  //for
    }  //if
}

boolean within_ppmu_voltage_clamp_spec(int mode, tr_float_t minVClamp, tr_float_t maxVClamp, int channel)
{
    tr_float_t min_v_clamplo = 0.0,max_v_clamplo = 0.0, min_v_clamphi = 0.0, max_v_clamphi = 0.0;
    tr_float_t min_v_clamp_separation = 0.0;

    if(ev_conf.GetPPMUFIValidFlag()) { // PPMU can force current - JPEC and VX4 above baseline 7
	switch (mode)
	    {
	     case FORCE_MODE:
  		break;
	     case MEASURE_MODE:
		    switch (ev_conf.GetFXBoardChanMap (channel)) {
		           case  EVb_PECFX: 
			       min_v_clamplo = reg_info[EVp_PPMU_CL].min_limit;
			       max_v_clamplo = reg_info[EVp_PPMU_CL].max_limit;
			       min_v_clamphi = reg_info[EVp_PPMU_CH].min_limit;
			       max_v_clamphi = reg_info[EVp_PPMU_CH].max_limit;
			       min_v_clamp_separation =  EVr_PPMU_V_CLAMP_DIFF;
			       break;
		           case EVb_PECFXHV:
			       min_v_clamplo = reg_info[EVp_PPMU_CL_HV].min_limit;
			       max_v_clamplo = reg_info[EVp_PPMU_CL_HV].max_limit;
			       min_v_clamphi = reg_info[EVp_PPMU_CH_HV].min_limit;
			       max_v_clamphi = reg_info[EVp_PPMU_CH_HV].max_limit;
			       min_v_clamp_separation =  EVr_PPMU_V_CLAMP_DIFF_HV;
			       break;
		           case EVb_PECHS:
		           case EVb_PECFX2:
			       min_v_clamplo = reg_info[EVp_PPMU_CL_HS].min_limit;
			       max_v_clamplo = reg_info[EVp_PPMU_CL_HS].max_limit;
			       min_v_clamphi = reg_info[EVp_PPMU_CH_HS].min_limit;
			       max_v_clamphi = reg_info[EVp_PPMU_CH_HS].max_limit;
			       min_v_clamp_separation =  EVr_PPMU_V_CLAMP_DIFF_HS;
			       break;
		           default:
			       min_v_clamplo = reg_info[EVp_PPMU_CL].min_limit;
			       max_v_clamplo = reg_info[EVp_PPMU_CL].max_limit;
			       min_v_clamphi = reg_info[EVp_PPMU_CH].min_limit;
			       max_v_clamphi = reg_info[EVp_PPMU_CH].max_limit;
			       min_v_clamp_separation =  EVr_PPMU_V_CLAMP_DIFF;
			       break;
		    }
	    }
	
#define MINVCLAMP_GOOD ((minVClamp >= min_v_clamplo) && (minVClamp <= max_v_clamplo))
#define MAXVCLAMP_GOOD ((maxVClamp >= min_v_clamphi) && (maxVClamp <= max_v_clamphi))
    
	if ((maxVClamp != TR_NO_FLOAT) && (minVClamp != TR_NO_FLOAT )){ // if both the clamps are specified
	    if( MINVCLAMP_GOOD && MAXVCLAMP_GOOD && ((maxVClamp - minVClamp) >= min_v_clamp_separation)){
		return TRUE;
	    }
	}
	else if((maxVClamp == TR_NO_FLOAT) && (minVClamp == TR_NO_FLOAT )){ // if none of the clamps are specefied
	    return TRUE;
	}
	else{ // if one of the clamps is specified
	    if(maxVClamp != TR_NO_FLOAT){ // if only Max clamp is specified
		if(minVClamp == TR_NO_FLOAT){
		    if( MAXVCLAMP_GOOD ) 
			return TRUE;
		}
	    }
	    else{ // if only Min clamp is specified
		if( maxVClamp == TR_NO_FLOAT ){
		    if( MINVCLAMP_GOOD ) 
			return TRUE;
		}
	    }
	}
	return FALSE;
    }
    else  
	return TRUE;
}

// return results of PPMU spec evaluation for the given parameters
// check for withing current spec
boolean within_ppmu_current_spec(int mode, tr_float_t minI, tr_float_t maxI, int channel)
{
	// get the I constraints on the PPMU
   
    tr_float_t min_i = 0;
    tr_float_t max_i = 0;
	switch (mode)
	{
		case FORCE_MODE:
		    switch (ev_conf.GetFXBoardChanMap (channel)) {
			case  EVb_PECFX: 
			    min_i = reg_info[EVp_PEPPMUFI].min_limit;
			    max_i = reg_info[EVp_PEPPMUFI].max_limit;
			    break;
		        case EVb_PECFXHV:
			    min_i = reg_info[EVp_PEPPMUFI_HV].min_limit;
			    max_i = reg_info[EVp_PEPPMUFI_HV].max_limit;
			    break;
		        case EVb_PECHS:
		        case EVb_PECFX2:
			    min_i = reg_info[EVp_PEPPMUFI_HS].min_limit;
			    max_i = reg_info[EVp_PEPPMUFI_HS].max_limit;
			    break;
		        default:
			    min_i = reg_info[EVp_PEPPMUFI].min_limit;
			    max_i = reg_info[EVp_PEPPMUFI].max_limit;
			    break;
		    }
		break;
		case MEASURE_MODE:
		    switch (ev_conf.GetFXBoardChanMap (channel)) {
			case  EVb_PECFX: 
			    min_i = reg_info[EVp_PEPPMUFI].min_limit;
			    max_i = reg_info[EVp_PEPPMUFI].max_limit;
			    break;
		        case EVb_PECFXHV:
			    min_i = reg_info[EVp_PEPPMUFI_HV].min_limit;
			    max_i = reg_info[EVp_PEPPMUFI_HV].max_limit;
			    break;
		        case EVb_PECHS:
		        case EVb_PECFX2:
			    min_i = reg_info[EVp_PEPPMUFI_HS].min_limit;
			    max_i = reg_info[EVp_PEPPMUFI_HS].max_limit;
			    break;
		        default:
			    min_i = reg_info[EVp_PEPPMUFI].min_limit;
			    max_i = reg_info[EVp_PEPPMUFI].max_limit;
			    break;
		    }
		break;
	}

#define MINI_GOOD ((minI >= min_i) && (minI <= max_i))
#define MAXI_GOOD ((maxI >= min_i) && (maxI <= max_i))
    
    if( maxI != TR_NO_FLOAT ){
	if( minI != TR_NO_FLOAT ){
	    if( MINI_GOOD && MAXI_GOOD ) return TRUE;
	}
	else{
	    if( MAXI_GOOD ) return TRUE;
	}
    }
    else{
	if( minI != TR_NO_FLOAT ){
	    if( MINI_GOOD) return TRUE;
	}
	else{
	    return TRUE;
	}
    }
    return FALSE;
}

// check for withing voltage spec
boolean within_ppmu_voltage_spec(int mode, tr_float_t minV, tr_float_t maxV, int channel)
{
    // get the V constraints on the PPMU
	tr_float_t min_v = 0;
	tr_float_t max_v = 0;
	switch (mode)
	{
		case FORCE_MODE:
		    switch (ev_conf.GetFXBoardChanMap (channel)) {
			case  EVb_PECFX: 
			    min_v = reg_info[EVp_PEPPMUFV].min_limit;
			    max_v = reg_info[EVp_PEPPMUFV].max_limit;
			    break;
		        case EVb_PECFXHV:
			    min_v = reg_info[EVp_PEPPMUFV_HV].min_limit;
			    max_v = reg_info[EVp_PEPPMUFV_HV].max_limit;
			    break;
		        case EVb_PECHS:
		        case EVb_PECFX2:
			    min_v = reg_info[EVp_PEPPMUFV_HS].min_limit;
			    max_v = reg_info[EVp_PEPPMUFV_HS].max_limit;
			    break;
		        default:
			    min_v = reg_info[EVp_PEPPMUFV].min_limit;
			    max_v = reg_info[EVp_PEPPMUFV].max_limit;
			    break;
		    }
		break;
		case MEASURE_MODE:
		    switch (ev_conf.GetFXBoardChanMap (channel)) {
			case  EVb_PECFX: 
			    min_v = reg_info[EVp_PEPPMUFV].min_limit;
			    max_v = reg_info[EVp_PEPPMUFV].max_limit;
			    break;
		        case EVb_PECFXHV:
			    min_v = reg_info[EVp_PEPPMUFV_HV].min_limit;
			    max_v = reg_info[EVp_PEPPMUFV_HV].max_limit;
			    break;
		        case EVb_PECHS:
		        case EVb_PECFX2:
			    min_v = reg_info[EVp_PEPPMUFV_HS].min_limit;
			    max_v = reg_info[EVp_PEPPMUFV_HS].max_limit;
			    break;
		        default:
			    min_v = reg_info[EVp_PEPPMUFV].min_limit;
			    max_v = reg_info[EVp_PEPPMUFV].max_limit;
			    break;
		    }
		break;
	}
    
#define MINV_GOOD ((minV >= min_v) && (minV <= max_v))
#define MAXV_GOOD ((maxV >= min_v) && (maxV <= max_v))
    
    if(maxV != TR_NO_FLOAT){
	if(minV != TR_NO_FLOAT){
	    if( MINV_GOOD && MAXV_GOOD ) return TRUE;
	}
	else{
	    if( MAXV_GOOD ) return TRUE;
	}
    }
    else{
	if( minV != TR_NO_FLOAT ){
	    if( MINV_GOOD ) return TRUE;
	}
	else{
	    return TRUE;
	}
    }
    return FALSE;
}

#define BUSY_TIMEOUT_LOOP_COUNT 100
#define MAX_BDS_TO_POLL 32
#define EVr_REG_BUSY_POLL_BIT 0x80000000

void CheckBusyBit (reg_names reg_name, const EV_Pgid& pin_def) 
{
  if( ev_conf.HasPinAttr(pin_def, evAttr_PECFX) ){
    int32 time_out = 0;
    int32 value = -1;
    int Pin = 0, NumOfBoards = 0;
    int32 BoardsToPoll[MAX_BDS_TO_POLL];
    int32 Channel = 0;

    for(int ii = 0; ii < MAX_BDS_TO_POLL; ii++) {
	BoardsToPoll[ii] = -1;
    }

    TPAPinIterator PinLoop(pin_def);
    while((Pin = PinLoop.Next()) != TR_NULL_PIN){
	TPASinglePinIterator SLoop(Pin);
	while((Channel = SLoop.Next()) != TR_NULL_PIN){
	    (Channel > FX1_MAX_TESTER_PINS) ? Channel -= FX1_MAX_TESTER_PINS : Channel;
	    BoardsToPoll[Channel >> 4] = (Channel >> 4) * PINS_PER_PE;
	}
    }
    
    for(int ii = 0; ii < MAX_BDS_TO_POLL; ii++) {
// 	fprintf(stdout," The read back for channel = %d, is 0x%X.\n", BoardsToPoll[ii], evReg.Read(reg_name, BoardsToPoll[ii]));
        if (BoardsToPoll[ii] == -1)
	    continue;
	while((evReg.Read(reg_name, BoardsToPoll[ii]) & EVr_REG_BUSY_POLL_BIT)) {
	    if(time_out <= BUSY_TIMEOUT_LOOP_COUNT) {
		if(ev_tpa_pause_flag || (time_out == BUSY_TIMEOUT_LOOP_COUNT)) {
		    break;
		}
		sched_yield();
		time_out++;
	    }
	}
    }
  }
}

void CheckBusyBit (reg_names reg_name, PinStruct pin_array) 
{
   boolean doCheck = FALSE;
    
   for (int ii = 0; ii < pin_array.NumPinData; ii++){	
      // If the pin group has PECFX attributes
      if( ev_conf.HasPinAttr((EV_Pgid)pin_array.PinData[ii], evAttr_PECFX)){
	 doCheck = TRUE;
	 break;
      }
   }	

  if(doCheck){
    int32 time_out = 0;
    int32 value = -1;
    int Pin = 0, NumOfBoards = 0;
    int32 BoardsToPoll[MAX_BDS_TO_POLL];
    int32 Channel = 0;

    for(int ii = 0; ii < MAX_BDS_TO_POLL; ii++) {
	BoardsToPoll[ii] = -1;
    }

    for (int ii = 0; ii < pin_array.NumPinData; ii++) {
	TPAPinIterator PinLoop((EV_Pgid)pin_array.PinData[ii]);
	while((Pin = PinLoop.Next()) != TR_NULL_PIN){
	    TPASinglePinIterator SLoop(Pin);
	    while((Channel = SLoop.Next()) != TR_NULL_PIN){
		(Channel > FX1_MAX_TESTER_PINS) ? Channel -= FX1_MAX_TESTER_PINS : Channel;
		BoardsToPoll[Channel >> 4] = (Channel >> 4) * PINS_PER_PE;
	    }
	}
    }

    for(int ii = 0; ii < MAX_BDS_TO_POLL; ii++) {
        if (BoardsToPoll[ii] == -1)
	    continue;
	while((evReg.Read(reg_name, BoardsToPoll[ii]) & EVr_REG_BUSY_POLL_BIT)) {
	    if(time_out <= BUSY_TIMEOUT_LOOP_COUNT) {
		if(ev_tpa_pause_flag || (time_out == BUSY_TIMEOUT_LOOP_COUNT)) {
		    break;
		}
		ev_delay (5e-6);
		time_out++;
	    }
	}
    }
  }
}
 

float get_HSIO_irange( int32 iRangeRawBits ) {

    bool     flag = false;
    int       idx = ev_HSIO_MaxIRangeIndex;
    iRangeRawBits = iRangeRawBits & EVr_HSIO_PPMU_IRANGE_MASK;
    for( idx = ev_HSIO_MaxIRangeIndex; idx >= 0;  idx-- ) {
	if( (iRangeRawBits & ev_HSIO_IRangeBits[idx]) == ev_HSIO_IRangeBits[idx] ) {
	    flag = true;
	    break;
	}
    }

    if( flag )
	return ev_HSIO_IRangeVals[idx];
    return TR_NO_FLOAT;
}

 
 const int32 EVr_HSIO_VOLT_MEA_CFG = 0x208; //sense enble , no buff sel, MV
 const int32 EVr_HSIO_VOLT_DFT_GND = 0x180;  // HiZ
 const int32 EVr_HSIO_VOLT_MEA_GND = 0x1C0;  // DUT Gnd
 const int32 EVr_HSIO_VOLT_MEA_SET = 0x342;  // default volt measure settle time 25 uSec

 const int32 EVr_HSIO_CURR_MEA_CFG = 0x20C; // sense enable, no buf sel, MI
 const int32 EVr_HSIO_CURR_DFT_GND = 0x100;  // HiZ
 const int32 EVr_HSIO_CURR_MEA_GND = 0x140;  // Chip Gnd
 const int32 EVr_HSIO_CURR_MEA_SET = 0x5000; // default current measure settle time 150 uSec

int ev_Serdes_PpmuMakeMeasurement(const EV_Pgid &pin_def, int iAverage, bool bParallel,float /* del_val */, bool isVoltMeas  ) 
{
    int32 EV_HSIO_PMU_CFG_SETUP = 0x0;
    int32 EV_HSIO_MON_DFT_SETUP = 0x0;
    int32 EV_HSIO_MON_MEA_SETUP = 0x0;
    int32 EV_HSIO_MUX_LOW       = 0x0;
    int32 EV_HSIO_MEAS_SETLE    = EVr_HSIO_VOLT_MEA_SET;

    if( isVoltMeas ) {
	EV_HSIO_PMU_CFG_SETUP = EVr_HSIO_VOLT_MEA_CFG;   // Sense enable, MV
	EV_HSIO_MON_DFT_SETUP = EVr_HSIO_VOLT_DFT_GND;
	EV_HSIO_MON_MEA_SETUP = EVr_HSIO_VOLT_MEA_GND;
	EV_HSIO_MUX_LOW       = 0x2;                     // DZ setup
	EV_HSIO_MEAS_SETLE    = EVr_HSIO_VOLT_MEA_SET;

    }
    else {
	EV_HSIO_PMU_CFG_SETUP = EVr_HSIO_CURR_MEA_CFG;   // Sense enable, MI
	EV_HSIO_MON_DFT_SETUP = EVr_HSIO_CURR_DFT_GND;
	EV_HSIO_MON_MEA_SETUP = EVr_HSIO_CURR_MEA_GND;
	EV_HSIO_MUX_LOW       = 0x4;                     // NEG_CAL_HIS
	EV_HSIO_MEAS_SETLE    = EVr_HSIO_CURR_MEA_SET;
    }

    evReg.Write( CBALL,     0x0,   0x3 );
    evReg.Write( BPMUMON,   0x0,   EV_HSIO_MON_DFT_SETUP );
    evReg.Write( BADCMUXHI, 0x0,   0x4                   );  // PMU_MON set 
    evReg.Write( BADCMUXLO, 0x0,   EV_HSIO_MUX_LOW       );
    evReg.Write( BADCMST,   0x0,   EV_HSIO_MEAS_SETLE    );
    evReg.Write( CBALL,     0x0,   0x2 );

    evWrite( BPMUCFG, pin_def, EV_HSIO_PMU_CFG_SETUP );
  
    TPAPinIterator pin_iter (pin_def);
    // ev_RTLS_on_off stateMode;
    int Pin;
    evPin TempPin;
    while((Pin = pin_iter.Next ()) != TR_NULL_PIN) {
	TempPin.Set (Pin);
	ev_SiteIterator site_iter (cxt ->ActiveSites );
	for( ev_SiteNumber site = site_iter.Start(); site_iter.Done() == FALSE; site = site_iter.Next() ) {
	    int32 tChan = TempPin.MapToTestCh(site);
	    if( ev_conf.HSIO_State.HSIOVComActState( tChan ) ) {
		// Internal Vsense
		evReg.Write( BPMUCFG,     tChan,  EVr_HSIO_PPMUCFG_SENSE_LOCAL );
		evReg.Write( BPMUCHDIAG,  tChan,  EVr_HSIO_CHDIAG_SENSE_LOCAL  );
	    }
	}	
    }

    if( (iAverage == TR_NO_INT) || (iAverage == 0 ) )
	iAverage = 1;

    iAverage --; // 0 base register

    if( iAverage > EV_HSIO_MAX_MEASURE_SAMPLE )
	iAverage =  EV_HSIO_MAX_MEASURE_SAMPLE;

    if( bParallel ) {
	EVe_SerdesADC serdADC( pin_def );
	EVe_SerdesADCIterator adcIter( serdADC );
	
	for( adcIter.Start(); !adcIter.Done(); adcIter.Next() ) {
	    int32 hsio_tChan( adcIter.GetCurTCh() ); 
	    ev_HSIO_PPmuNotBusy_ch( hsio_tChan, EVr_HSIO_CPU_FIFO_NOT_EMPTY |
				                EVr_HSIO_ANY_BUSY           |
                                                EVr_HSIO_DAC_BUSY             );  // check all the busy bit
	}
	
	for( adcIter.Start(); !adcIter.Done(); adcIter.Next() ) {
	    int32 hsio_tChan( adcIter.GetCurTCh() ); 
	    evReg.Write( BCHSEL, hsio_tChan, adcIter.GetCurBuf() );
	    evReg.Write( BCHCTL, hsio_tChan, 0x3        );
	}		
	
	// ADC measurement burst
	for( adcIter.Start(); !adcIter.Done(); adcIter.Next() ) {	   
	    int32 hsio_tChan( adcIter.GetCurTCh() ); 
	    evReg.Write( BPMUADC, hsio_tChan,  iAverage ); 
	}       
	
	
	for( adcIter.Start(); !adcIter.Done(); adcIter.Next() ) {	   
	    int32 hsio_tChan( adcIter.GetCurTCh()); 
	    ev_HSIO_PPmuNotBusy_ch( hsio_tChan, EVr_HSIO_CPU_FIFO_NOT_EMPTY |
				                EVr_HSIO_ANY_BUSY           |
                                                EVr_HSIO_ADC_BUSY             );
	    evReg.Write( BCHCTL,     hsio_tChan, 0x2 );
	}       

    } else {

	evHsioIterator HsioChanIter(pin_def.GetGroupIndex(), evHsioIterator::ev_hsio_chan_grp_1);
	int32 hsio_tChan= TR_NULL_PIN;
	
	while( (hsio_tChan =HsioChanIter.Next()) != TR_NULL_PIN ) {
	    
	    ev_HSIO_PPmuNotBusy_ch( hsio_tChan, EVr_HSIO_CPU_FIFO_NOT_EMPTY |
				                EVr_HSIO_ANY_BUSY           |
				                EVr_HSIO_DAC_BUSY              );   // check all the busy bit
	}
	
	for( hsio_tChan = HsioChanIter.Start();
	     hsio_tChan != TR_NULL_PIN;
	     hsio_tChan = HsioChanIter.Next() ) {	    
	    	
	    int   tOffset = (hsio_tChan - HSIOTX1P ) % EV_NUM_HSIO_PINS_PER_BRD;
	    int32 buf     = 0x1 << tOffset;
	    
	    evReg.Write( BPMUMON,    hsio_tChan,  EV_HSIO_MON_MEA_SETUP );
	    evReg.Write( BCHSEL,     hsio_tChan,  buf                   );
	    
	    ev_HSIO_PPmuNotBusy_ch( hsio_tChan,  EVr_HSIO_CPU_FIFO_NOT_EMPTY |
				              EVr_HSIO_ADC_BUSY           |
				              EVr_HSIO_ANY_BUSY             );  
	    
	    evReg.Write( BPMUADC,    hsio_tChan,  iAverage );
	    ev_HSIO_PPmuNotBusy_ch( hsio_tChan,  EVr_HSIO_CPU_FIFO_NOT_EMPTY |
				                 EVr_HSIO_ADC_BUSY           |
                                                 EVr_HSIO_ANY_BUSY             ); 

	    evReg.Write( BPMUMON,    hsio_tChan,  EV_HSIO_MON_DFT_SETUP );  // disconnect EXT_SENSE
	}
	
    }

    return 0;
}

void ev_Serdes_RestoreFromVoltMeaterMode(const EV_Pgid &pin_def )
{
    // restore back from volmeter mode
    ev_HSIO_PPmuNotBusy( pin_def, EVr_HSIO_CPU_FIFO_NOT_EMPTY | EVr_HSIO_ANY_BUSY );
    TPAPinIterator pin_iter(pin_def);
    int Pin;
    evPin TempPin;
    int32 reg_val = 0x0;
    while((Pin = pin_iter.Next ()) != TR_NULL_PIN) {
	TempPin.Set (Pin);
	ev_SiteIterator site_iter (cxt ->ActiveSites );
	for( ev_SiteNumber site = site_iter.Start(); site_iter.Done() == FALSE; site = site_iter.Next() ) {
	    int32 tChan = TempPin.MapToTestCh(site);	
	    reg_val =evReg.Read( BPMUCFG, tChan);	
	    if(!(reg_val & 0x40 ))
		evReg.Write( BPMUCFG, tChan, 0xC0 );		   
	}
    }

    ev_conf.HSIO_State.SetHSIOHiZStateByPgid( pin_def, false );

}


int32 ev_Serdes_GetBFaultRegStatus( const EV_Pgid &pin_def ) 
{
    ev_HSIO_PPmuNotBusy( pin_def, EVr_HSIO_CPU_FIFO_NOT_EMPTY );
    return (Ev_HSIO_Fmt_Read( BFAULT, pin_def, 32 ));
}

ev_hsio_vcom_mode ev_Serdes_get_vcom_mode( const EV_Pgid & pin_def )
{
    ev_hsio_vcom_mode rtn_vcom, curr_mode;
    TPAPinIterator pin_iter(pin_def);
    int ii, Pin;
    evPin TempPin;
    int32 reg_val = 0x0;
    ii =0;
    while((Pin = pin_iter.Next ()) != TR_NULL_PIN) {
	TempPin.Set (Pin);
	ev_SiteIterator site_iter (cxt ->ActiveSites );
	for( ev_SiteNumber site = site_iter.Start(); site_iter.Done() == FALSE; site = site_iter.Next() ) {
	    int32 tChan         = TempPin.MapToTestCh(site);
            curr_mode = ev_conf.HSIO_State.GetHSIOVComMode( tChan);
	    if( ii == 0 ) 
		rtn_vcom = curr_mode;
	    else {
		if( curr_mode != rtn_vcom ) {
		    rtn_vcom = EV_VCOM_MODE_LAST;
		    break;
		}
	    }		
	}
    }
    return rtn_vcom;
}

#endif /* TPA */

#if !TPA
#define FORCE_MODE 0
#define MEASURE_MODE 1

boolean within_ppmu_V_clamp_spec(int mode, tr_float_t minVClamp, tr_float_t maxVClamp, int channel)
{
    tr_float_t min_v_clamplo = 0.0,max_v_clamplo = 0.0, min_v_clamphi = 0.0, max_v_clamphi = 0.0;
    tr_float_t min_v_clamp_separation = 0.0;

    if(ev_ts->TesterHWConfig.tester_config.valid_baseline_for_ppmu_fi){
	switch (mode)
	    {
	    case FORCE_MODE: // No Current clamps as of now.
		break;
	    case MEASURE_MODE:
		    switch (ev_ts->UserConfig.FX_BoardChan_Map[channel]) {
		           case  EVb_PECFX: 			
			       min_v_clamplo = reg_limits[EVp_PPMU_CL].min_limit;
			       max_v_clamplo = reg_limits[EVp_PPMU_CL].max_limit;
			       min_v_clamphi = reg_limits[EVp_PPMU_CH].min_limit;
			       max_v_clamphi = reg_limits[EVp_PPMU_CH].max_limit;
			       min_v_clamp_separation =  EVr_PPMU_V_CLAMP_DIFF;
			       break;
		           case EVb_PECFXHV:
			       min_v_clamplo = reg_limits[EVp_PPMU_CL_HV].min_limit;
			       max_v_clamplo = reg_limits[EVp_PPMU_CL_HV].max_limit;
			       max_v_clamphi = reg_limits[EVp_PPMU_CH_HV].min_limit;
			       max_v_clamphi = reg_limits[EVp_PPMU_CH_HV].max_limit;
			       min_v_clamp_separation =  EVr_PPMU_V_CLAMP_DIFF_HV;
			       break;
		           case EVb_PECHS:
		           case EVb_PECFX2:
			       min_v_clamplo = reg_limits[EVp_PPMU_CL_HS].min_limit;
			       max_v_clamplo = reg_limits[EVp_PPMU_CL_HS].max_limit;
			       max_v_clamphi = reg_limits[EVp_PPMU_CH_HS].min_limit;
			       max_v_clamphi = reg_limits[EVp_PPMU_CH_HS].max_limit;
			       min_v_clamp_separation =  EVr_PPMU_V_CLAMP_DIFF_HS;
			       break;
		           default:
			       min_v_clamplo = reg_limits[EVp_PPMU_CL].min_limit;
			       max_v_clamplo = reg_limits[EVp_PPMU_CL].max_limit;
			       max_v_clamphi = reg_limits[EVp_PPMU_CH].min_limit;
			       max_v_clamphi = reg_limits[EVp_PPMU_CH].max_limit;
			       min_v_clamp_separation =  EVr_PPMU_V_CLAMP_DIFF;
			       break;
			
		
		    }
	    }
	
#define MINVCLAMP_GOOD ((minVClamp >= min_v_clamplo) && (minVClamp <= max_v_clamplo))
#define MAXVCLAMP_GOOD ((maxVClamp >= min_v_clamphi) && (maxVClamp <= max_v_clamphi))
	
	if ((maxVClamp != TR_NO_FLOAT) && (minVClamp != TR_NO_FLOAT )){ // if both the clamps are specified
	    if( MINVCLAMP_GOOD && MAXVCLAMP_GOOD && ((maxVClamp - minVClamp) >= min_v_clamp_separation)){
		return TRUE;
	    }
	}
	else if((maxVClamp == TR_NO_FLOAT) && (minVClamp == TR_NO_FLOAT )){ // if none of the clamps are specefied
	    return TRUE;
	}
	else{ // if one of the clamps is specified
	    if(maxVClamp != TR_NO_FLOAT){ // if only Max clamp is specified
		if(minVClamp == TR_NO_FLOAT){
		    if( MAXVCLAMP_GOOD ) 
			return TRUE;
		}
	    }
	    else{ // if only Min clamp is specified
		if( maxVClamp == TR_NO_FLOAT ){
		    if( MINVCLAMP_GOOD ) 
			return TRUE;
		}
	    }
	}
	return FALSE;
    }
    else  
	return TRUE;
}

// return results of PPMU spec evaluation for the given parameters
// check for withing current spec
boolean within_ppmu_I_spec(int mode, tr_float_t minI, tr_float_t maxI, int channel)
{
	// get the I constraints on the PPMU
	tr_float_t min_i = 0;
	tr_float_t max_i = 0;
	switch (mode)
	{
		case FORCE_MODE:
		    switch (ev_ts->UserConfig.FX_BoardChan_Map[channel]) {
			case  EVb_PECFX: 			
			    min_i = reg_limits[EVp_PEPPMUFI].min_limit;
			    max_i = reg_limits[EVp_PEPPMUFI].max_limit;
			    break;
		        case EVb_PECFXHV:
			    min_i = reg_limits[EVp_PEPPMUFI_HV].min_limit;
			    max_i = reg_limits[EVp_PEPPMUFI_HV].max_limit;
			    break;
		        case EVb_PECHS:
		        case EVb_PECFX2:
			    min_i = reg_limits[EVp_PEPPMUFI_HS].min_limit;
			    max_i = reg_limits[EVp_PEPPMUFI_HS].max_limit;
			    break;
		        default:
			    min_i = reg_limits[EVp_PEPPMUFI].min_limit;
			    max_i = reg_limits[EVp_PEPPMUFI].max_limit;
			    break;

		    }
		break;
		case MEASURE_MODE:
		    switch (ev_ts->UserConfig.FX_BoardChan_Map[channel]) {
			case  EVb_PECFX: 			
			    min_i = reg_limits[EVp_PEPPMUFI].min_limit;
			    max_i = reg_limits[EVp_PEPPMUFI].max_limit;
			    break;
		        case EVb_PECFXHV:
			    min_i = reg_limits[EVp_PEPPMUFI_HV].min_limit;
			    max_i = reg_limits[EVp_PEPPMUFI_HV].max_limit;
			    break;
		        case EVb_PECHS:
		        case EVb_PECFX2:
			    min_i = reg_limits[EVp_PEPPMUFI_HS].min_limit;
			    max_i = reg_limits[EVp_PEPPMUFI_HS].max_limit;
			    break;
		        default:
			    min_i = reg_limits[EVp_PEPPMUFI].min_limit;
			    max_i = reg_limits[EVp_PEPPMUFI].max_limit;
			    break;

		    }
		break;
	}

#define MINI_GOOD ((minI >= min_i) && (minI <= max_i))
#define MAXI_GOOD ((maxI >= min_i) && (maxI <= max_i))

	     if( maxI != TR_NO_FLOAT )
	     {
		if( minI != TR_NO_FLOAT )
		{
		   if( MINI_GOOD && MAXI_GOOD ) return True;
		}
		else
		{
		   if( MAXI_GOOD ) return True;
		}
	     }
	     else
	     {
		if( minI != TR_NO_FLOAT )
		{
		   if( MINI_GOOD) return True;
		}
		else
		{
		     return True;
		}
	     }
	     return False;

}

// check for withing voltage spec
boolean within_ppmu_V_spec(int mode, tr_float_t minV, tr_float_t maxV, int channel)
{
	// get the V constraints on the PPMU
	tr_float_t min_v = 0;
	tr_float_t max_v = 0;
	switch (mode)
	{
		case FORCE_MODE:
		    switch (ev_ts->UserConfig.FX_BoardChan_Map[channel]) {
			case  EVb_PECFX: 
			    min_v = reg_limits[EVp_PEPPMUFV].min_limit;
			    max_v = reg_limits[EVp_PEPPMUFV].max_limit;
			    break;
		        case EVb_PECFXHV:
			    min_v = reg_limits[EVp_PEPPMUFV_HV].min_limit;
			    max_v = reg_limits[EVp_PEPPMUFV_HV].max_limit;
			    break;
		        case EVb_PECHS:
		        case EVb_PECFX2:
			    min_v = reg_limits[EVp_PEPPMUFV_HS].min_limit;
			    max_v = reg_limits[EVp_PEPPMUFV_HS].max_limit;
			    break;
		        default:
			    min_v = reg_limits[EVp_PEPPMUFV].min_limit;
			    max_v = reg_limits[EVp_PEPPMUFV].max_limit;
			    break;
		    }
		break;
		case MEASURE_MODE:
		    switch (ev_ts->UserConfig.FX_BoardChan_Map[channel]) {
			case  EVb_PECFX: 
			    min_v = reg_limits[EVp_PEPPMUFV].min_limit;
			    max_v = reg_limits[EVp_PEPPMUFV].max_limit;
			    break;
		        case EVb_PECFXHV:
			    min_v = reg_limits[EVp_PEPPMUFV_HV].min_limit;
			    max_v = reg_limits[EVp_PEPPMUFV_HV].max_limit;
			    break;
		        case EVb_PECHS:
		        case EVb_PECFX2:
			    min_v = reg_limits[EVp_PEPPMUFV_HS].min_limit;
			    max_v = reg_limits[EVp_PEPPMUFV_HS].max_limit;
			    break;
		        default:
			    min_v = reg_limits[EVp_PEPPMUFV].min_limit;
			    max_v = reg_limits[EVp_PEPPMUFV].max_limit;
			    break;
		    }
		break;
	}

#define MINV_GOOD ((minV >= min_v) && (minV <= max_v))
#define MAXV_GOOD ((maxV >= min_v) && (maxV <= max_v))

	     if( maxV != TR_NO_FLOAT )
	     {
		if( minV != TR_NO_FLOAT )
		{
		   if( MINV_GOOD && MAXV_GOOD ) return True;
		}
		else
		{
		   if( MAXV_GOOD ) return True;
		}
	     }
	     else
	     {
		if( minV != TR_NO_FLOAT )
		{
		   if( MINV_GOOD ) return True;
		}
		else
		{
		   return True;
		}
	     }
	     return False;
}

tr_float_t Max_value (tr_float_t max_sepration[])
{
    tr_float_t max_value = max_sepration[0];
    for ( int ii = 1; ii < 5; ii++ ) {
        if ( max_sepration[ii] >  max_value ) {
	    max_value =  max_sepration[ii];
	}
    }
    return max_value;
}
tr_float_t GetMinDVHDVLseparation (const EV_Pgid &pin_def) {   //minium required PEDVH/PEVHL separation
 
    tr_float_t min_sepration_all[5];
    memset(min_sepration_all, 0, sizeof(min_sepration_all));
    tr_float_t min_sepration =  TR_NO_FLOAT;
    if (EV_CURTP -> HasPinAttr (pin_def, evAttr_PECFX))
        min_sepration_all[0] = EVr_DRIVE_SEPARATIION ;
    if (EV_CURTP -> HasPinAttr (pin_def, evAttr_PECHS) || EV_CURTP -> HasPinAttr (pin_def, evAttr_PECHD) ) 
        min_sepration_all[1] = EVr_DRIVE_SEPARATIION_HS ;
    if (EV_CURTP -> HasPinAttr (pin_def, evAttr_PECHV))
        min_sepration_all[2] = EVr_DRIVE_SEPARATIION_HV ;

       min_sepration = Max_value(min_sepration_all);
       return min_sepration;
}

tr_float_t GetMinTCHTCLClampseparation (const EV_Pgid &pin_def) {  //minium required PETCH/PETCL separtion

    tr_float_t min_sepration_all[5];
    memset(min_sepration_all, 0, sizeof(min_sepration_all));
    tr_float_t min_sepration =  TR_NO_FLOAT;
    if (EV_CURTP -> HasPinAttr (pin_def, evAttr_PECFX))
        min_sepration_all[0] = EVr_TRANSMISSION_CLAMP_DIFF_FX1;
    if (EV_CURTP -> HasPinAttr (pin_def, evAttr_PECHS) || EV_CURTP -> HasPinAttr (pin_def, evAttr_PECHD) ) 
        min_sepration_all[1] = EVr_TRANSMISSION_CLAMP_DIFF_HS;
    if (EV_CURTP -> HasPinAttr (pin_def, evAttr_PECHV))
        min_sepration_all[2] = EVr_TRANSMISSION_CLAMP_DIFF_HV;

       min_sepration = Max_value(min_sepration_all);
       return min_sepration;
}


#endif
