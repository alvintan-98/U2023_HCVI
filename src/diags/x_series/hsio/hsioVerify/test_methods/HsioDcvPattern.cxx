//
// HsioHsioDcvPattern.cxx
// Ovi Chitayat
// Jan. 11, 10
// 
// Pattern Loading primitives for DCV
// 


#include "HsioDcvPattern.hxx"
#include "include/tm_globals.h"
#include "HsioLapisFreq.hxx"
#include "HSIO_diagPatternLdr.hxx"
#include "diagFindFile.hxx"

#define DISPLAY_SIZE	500
#define TIMEOUT_LOOP	100000000 // empirically found for max segment length/repeat count
static const int baseAllPins = UTL_GetFirstHsioResource();
static const int DEBUG_INFO = 1 ;
static char message[1000] ;
static const int MAX_LOG_LOCS = 64 ;
static unsigned int symbol01[MAX_HSIO_SYS_LANE_QTY][MAX_LOG_LOCS] ;
static unsigned int symbol23[MAX_HSIO_SYS_LANE_QTY][MAX_LOG_LOCS] ;
static unsigned int lanes[MAX_HSIO_SYS_LANE_QTY] ;

HsioDcvPattern::~HsioDcvPattern()
{
	ev_PG_Deallocate((int) tx_m_pg);
	ev_PG_Deallocate((int) rx_m_pg);
	ev_PG_Deallocate((int) m_pg);
}
HsioDcvPattern::HsioDcvPattern(bool setFreq)
{
	tx_m_pg = ev_PG_Allocate(BASE_SHMINFO);
	rx_m_pg = ev_PG_Allocate(BASE_SHMINFO);
	m_pg = ev_PG_Allocate(BASE_SHMINFO);
	setFreqAfterStop = setFreq ;
	dataInit();
}
static void
outputDlog( evPinIterator rxiter )
{
	evPinIterator rxIter = rxiter ;
	evPinIterator rxIter1 = rxiter ;
	bool skip = true ;
	int laneCount = 0 ;
	int fcnt ;
	int i ;
	rxIter1.Start();
	for ( EV_Pgid lane = rxIter1.Next(); !rxIter1.Done() ; lane = rxIter1.Next() ) {
		int Fcnt = tr_read_int(TPA_0, SFLCOUNT, lane, 0 ) ; 
		if ( !Fcnt ) continue ; //no fail no glory
		skip = false ;
		fcnt = Fcnt ;
	}
	if ( skip ) return ;
	rxIter.Start();
	for ( EV_Pgid lane = rxIter.Next(); !rxIter.Done() ; lane = rxIter.Next() ) {
		// int fcnt = tr_read_int(TPA_0, SFLCOUNT, lane, 0 ) ; 
		// if ( !fcnt ) continue ; //no fail no glory
		int iLane = lane.GetTCResource() - baseAllPins + 2 ;
		sprintf(message,"DLOG Lane %d",  iLane  ) ;
		tester->DLogTestMessage(1, message);
		tr_write_int(SDLOGIX, lane, 0 , 0 ) ;
		sprintf(message, "DLOG\tlane\texphi\tfailhi\texplo\tfaillo\tso_addr\t   rpt\tsym cnt\tmod8");
		tester->DLogTestMessage(1, message);
		for ( i = 0 ; i < fcnt ; i++ ) { //all dlog memory
			if ( i == MAX_LOG_LOCS ) {
				sprintf(message,"Too many fails, DLOG ram overflow");
				tester->DLogTestMessage(1, message);
				break;
			}
			unsigned int d0 = tr_read_int(TPA_0, SDLOGDA0, lane, 0 ) ;
			unsigned int d1 = tr_read_int(TPA_0, SDLOGDA1, lane, 0 ) ;
			unsigned int d2 = tr_read_int(TPA_0, SDLOGDA2, lane, 0 ) ;
			unsigned int d3 = tr_read_int(TPA_0, SDLOGDA3, lane, 0 ) ;
			unsigned int symcnt = tr_read_int(TPA_0, SDLOGDA4, lane, 0 ) ;
			unsigned int so_addr = d3 & 0x3ff ;
			unsigned int exp_lo = ( d1 >> 8 ) & 0xfffff ;
			unsigned int exp_hi = ( ( d1 >> 28 ) & 0xf ) | ( ( d2 & 0xffff ) << 4 )  ;
			unsigned int fail_lo = d0 & 0xfffff ;
			unsigned int fail_hi = ( ( d0 >> 20 ) & 0xfff ) | ( (d1 & 0xff) << 12 ) ;
			unsigned int rptCntr = ( d2 >> 16 ) & 0xffff ;
			sprintf(message, "DLOG\t%d\t0x%05x\t0x%05x\t0x%05x\t0x%05x\t%5d\t%5d\t%5d\t%d\t%x",
				iLane,exp_hi, fail_hi, exp_lo, fail_lo, so_addr, rptCntr, symcnt,symcnt%8, symcnt);
			tester->DLogTestMessage(1, message);
		}
		laneCount++ ;
	}
}

static void
outputPlog( evPinIterator txIter )
{
	int laneCount = 0 ;
	txIter.Start();
	for ( EV_Pgid lane = txIter.Next(); !txIter.Done() ; lane = txIter.Next() ) {
		tr_write_int(SPLOGIX, lane, 0, 0 ) ;
		lanes[laneCount] = lane.GetTCResource() - baseAllPins + 2 ;
		//SPLOGDA0,1,2
		for ( int plogMemLocs = 0 ;  plogMemLocs < MAX_LOG_LOCS ; plogMemLocs++ ) {
			unsigned int da0 = tr_read_int(TPA_0, SPLOGDA0, lane, 0 ) ;
			unsigned int da1 = tr_read_int(TPA_0, SPLOGDA1, lane, 0 ) ;
			unsigned int da2 = tr_read_int(TPA_0, SPLOGDA2, lane, 0 ) ;
			symbol01[laneCount][plogMemLocs] = 0xfffff & da0 ;
			symbol23[laneCount][plogMemLocs] = ( ( da0 >> 20 ) & 0xfff ) | ( ( da1 & 0xff ) << 12 ) ;
		}
		laneCount++ ;
	}
	printf("\nPLOG Low Symbols\n");
	printf("address lanes ");
	for ( int i = 0 ; i < laneCount ; i++ ) printf("%d\t", lanes[i] ) ;
	printf("\n");
	unsigned int mismatch, value ;
	for ( int plogMemLocs = 0 ;  plogMemLocs < MAX_LOG_LOCS ; plogMemLocs++ ) {
		sprintf(message,"%d\t\t",plogMemLocs );
		printf(message);
		mismatch = 0 ;
		for ( int i = 0 ; i < laneCount ; i++ ) {
			if ( i == 0 ) value = symbol23[i][plogMemLocs] ;
			else if ( value != symbol23[i][plogMemLocs] ) mismatch = 1 ;
			sprintf(message,"0x%x\t",symbol01[i][plogMemLocs]) ;
			printf(message);
		}
		printf("%c\n",mismatch?'*':' ');
	}
	printf("\nPLOG High Symbols\n");
	printf("address lanes ");
	for ( int i = 0 ; i < laneCount ; i++ ) printf("%d\t", lanes[i] ) ;
	printf("\n");
	for ( int plogMemLocs = 0 ;  plogMemLocs < MAX_LOG_LOCS ; plogMemLocs++ ) {
		sprintf(message,"%d\t\t",plogMemLocs );
		printf(message);
		mismatch = 0 ;
		for ( int i = 0 ; i < laneCount ; i++ ) {
			if ( i == 0 ) value = symbol23[i][plogMemLocs] ;
			else if ( value != symbol23[i][plogMemLocs] ) mismatch = 1 ;
			sprintf(message,"0x%x\t",symbol23[i][plogMemLocs]) ;
			printf(message);
		}
		printf("%c\n",mismatch?'*':' ');
	}
}

#define IF_DEBUG if ( debugOutput ) printf
static unsigned int cmnCtrl1[MAX_HSIO_SYS_LANE_QTY] ;
static unsigned int syncFnd[MAX_HSIO_SYS_LANE_QTY] ;
static unsigned int mchFnd[MAX_HSIO_SYS_LANE_QTY] ;
static unsigned int mchCnt[MAX_HSIO_SYS_LANE_QTY] ;
static unsigned int failFnd[MAX_HSIO_SYS_LANE_QTY] ;
static unsigned int fail1stSegOrd[MAX_HSIO_SYS_LANE_QTY] ;
static unsigned int fail1stInSeg[MAX_HSIO_SYS_LANE_QTY] ;
static unsigned int fail1stRept[MAX_HSIO_SYS_LANE_QTY] ;
static unsigned int sErrorSt[MAX_HSIO_SYS_LANE_QTY] ;
static unsigned int LnPiCtrl[MAX_HSIO_SYS_LANE_QTY] ;
static unsigned int rxChans[MAX_HSIO_SYS_LANE_QTY] ;
bool
HsioDcvPattern::displayData(EV_Pgid rx, EV_Pgid tx, bool debugOutput)
{
	bool status = true ;
	EV_Pgid lane ;
	evPinIterator rxIter(rx);
	evPinIterator txIter(tx);
	//All possible MAX_HSIO_SYS_LANE_QTY lanes
	rxIter.Start();
	int i = 0 ; int j = 0 ;
	int firstHsioRes = UTL_GetFirstHsioResource();
	for ( lane = rxIter.Next() ; ! rxIter.Done() ; lane = rxIter.Next() ){
		fail1stSegOrd[j%MAX_HSIO_SYS_LANE_QTY] = tr_read_int(TPA_0, SFIRSTFL1, lane, 0 ) & 0x3ff ;
		fail1stRept[j%MAX_HSIO_SYS_LANE_QTY] = ( tr_read_int(TPA_0, SFIRSTFL1, lane, 0 ) >> 10 )  & 0xffff ;
		fail1stInSeg[j%MAX_HSIO_SYS_LANE_QTY]= ( tr_read_int(TPA_0, SFIRSTFL0, lane, 0 ) >> 4 ) & 0xfffffff ;
		syncFnd[j%MAX_HSIO_SYS_LANE_QTY]=tr_read_int(TPA_0, SSYNCFND, lane, 0 ) ;
		if ( syncFnd[j%MAX_HSIO_SYS_LANE_QTY] == 0 ) {
			// printf("found 0 on tester channel %d\n", lane.GetTCResource() - firstHsioRes ) ;
			// status = false ;
			rxLaneStatus[j%MAX_HSIO_SYS_LANE_QTY] = false ; //patterns that do not run a sync segments will
										 //will generate a fail, those apps should ignore fails
										 //returned from pattern launch routine...
		}
		tr_write_int(SMCHFNDCTL, lane, 0x20, 0) ; //only report match status of first match segment.
		mchFnd[j%MAX_HSIO_SYS_LANE_QTY]= 0x1 & tr_read_int(TPA_0, SMCHFNDD1, lane, 0 ) ;
		mchCnt[j%MAX_HSIO_SYS_LANE_QTY]= tr_read_int(TPA_0, SMCHFNDD0, lane, 0 ) ;
		cmnCtrl1[j%MAX_HSIO_SYS_LANE_QTY]=tr_read_int(TPA_0, CMNCTL1, lane, 0 ) ;
		failFnd[j%MAX_HSIO_SYS_LANE_QTY]=tr_read_int(TPA_0, SFLCOUNT, lane, 0 ) ;
		sErrorSt[j%MAX_HSIO_SYS_LANE_QTY]=tr_read_int(TPA_0, SERRORST, lane, 0 ) ;
		rxChans[j] = ( lane.GetTCResource() - baseAllPins + 2 )  ; 
		j++;
	}
	int rxlanes = j ;
	IF_DEBUG("\n\nLanes\t");
	for ( i = 0 ; i < rxlanes ; i++ )
		IF_DEBUG("    %d\t\t",rxChans[i]);
	IF_DEBUG("\n");
	IF_DEBUG("SNCFND\t");
	for ( i = 0 ; i < rxlanes ; i++ ) {
		IF_DEBUG("    %d\t\t",  syncFnd[i] & 0x1                 ) ; 
		if  ( ( syncFnd[i] & 0x1 ) == 0 ) { 
				rxLaneStatus[i] = false ; status = false ; } ;  
	}
	IF_DEBUG("\n");
	IF_DEBUG("SNCOFF\t");
	for ( i = 0 ; i < rxlanes ; i++ ) 
		IF_DEBUG("    %d\t\t", ( syncFnd[i] >> 0x1 ) & 0xf       ) ; 
	IF_DEBUG("\n");
	IF_DEBUG("SNCCNT\t");
	for ( i = 0 ; i < rxlanes ; i++ ) {
		IF_DEBUG("    %4d\t", ( syncFnd[i] >> 0x5 ) & 0x7ffffff ) ; 
		// if ( rxlanes > 4 ) {
			// int syncSd0 = ( syncFnd[i] >> 0x5 ) & 0x7ffffff ;
			// int syncSd1 = ( syncFnd[(i+4)%8] >> 0x5 ) & 0x7ffffff ;
			// if ( abs(syncSd0-syncSd1) > 28 ) { rxLaneStatus[i] = false ; status = false ; } ;
		// }
	}
	IF_DEBUG("\n");
	IF_DEBUG("MCHFND\t");
	for ( i = 0 ; i < rxlanes ; i++ ) {
		IF_DEBUG("    %d\t\t",  mchFnd[i]) ;
		if ( mchFnd[i] == 0 ) { 
				rxLaneStatus[i] = false ; status = false ; } ;
	}
	IF_DEBUG("\n");
	IF_DEBUG("MCHCNT\t");
	for ( i = 0 ; i < rxlanes ; i++ ) 
		IF_DEBUG("    %d\t\t",  mchCnt[i]                        ) ; 
	IF_DEBUG("\n");
	IF_DEBUG("CMNCTL1\t");
	for ( i = 0 ; i < rxlanes ; i++ ){ 
		if ( cmnCtrl1[i] & 0x1800 ) { 
				rxLaneStatus[i] = false ; status = false ; } ;
		IF_DEBUG("    %x\t",  cmnCtrl1[i]                        ) ; 
	}
	IF_DEBUG("\n");
	IF_DEBUG("FAILCNT\t"); 
	for ( i = 0 ; i < rxlanes ; i++ ) {
		if ( failFnd[i] != 0 ) { 
				rxLaneStatus[i] = false ; status = false ; } ; 
		IF_DEBUG("    %4u\t",  failFnd[i]                       ) ; 
	}
	IF_DEBUG("\n");
	IF_DEBUG("SERRST\t");
	for ( i = 0 ; i < rxlanes ; i++ ) {
		if ((( sErrorSt[i] & 0xf0000) != 0x30000 ) ||( sErrorSt[i] & (0x201111<<(i%4)))) { // decode to the failing lane
				rxLaneStatus[i] = false ; status = false ; } ; 
		IF_DEBUG("    0x%x\t",  sErrorSt[i]                    ) ; 
	}
	IF_DEBUG("\n");

	IF_DEBUG("1FlSgOrd    ");
	for ( i = 0 ; i < rxlanes ; i++ ) 
		IF_DEBUG("0x%08x\t",  fail1stSegOrd[i]                    ) ; 
	IF_DEBUG("\n");
	IF_DEBUG("1stFlRpt    ");
	for ( i = 0 ; i < rxlanes ; i++ ) {
		IF_DEBUG("0x%08x\t",  fail1stRept[i]                    ) ; 
	}
	IF_DEBUG("\n");
	IF_DEBUG("1stFlLoc    ");
	for ( i = 0 ; i < rxlanes ; i++ ) {
		IF_DEBUG("0x%08x\t",  fail1stInSeg[i]                    ) ; 
	}
	IF_DEBUG("\n\n");
	if ( dlogEn ) {
		outputDlog(rxIter);
		if ( status == false ) outputPlog(txIter);
	}
	return (debugOutput)?status:true ;
}

bool
HsioDcvPattern::doneWaitForIdle() 
{
	int w4DoneLoopMax = TIMEOUT_LOOP ;
	HsioPinGroupFilter Slot(m_pg, 5); //each slot
	evPinIterator slots(Slot.DlogGroup() ) ;

	HsioPinGroupFilter TxSDs(tx_m_pg, 4);
	evPinIterator txSds(TxSDs.DlogGroup() ) ;

	HsioPinGroupFilter RxSDs(rx_m_pg, 4);
	evPinIterator rxSds(RxSDs.DlogGroup() ) ;

	int unsigned tmp ;
	char* tmpS = getenv("DCV_HSIO_W4DONE_LOOP") ;
	if ( tmpS ) {
		if (sscanf(tmpS,"%u",&tmp) == 1 ) w4DoneLoopMax = tmp ;
	}

	EV_Pgid curSd, curLane, curSlot ;
	txSds.Start();
	int i ; 
	int sd = 0 ;
	for ( curSd = txSds.Next() ; !txSds.Done() ; curSd = txSds.Next() ) {
		for ( i = 0 ; i < w4DoneLoopMax ; i++ ) {
			unsigned int sdonest = tr_read_int(TPA_0, SDONEST, curSd, 0 ) ;
			int done = sdonest & 0x1 ;
			unsigned int txlnchst ;
			if ( !done ) {
				txlnchst =  tr_read_int(TPA_0, STXLNCHST, curSd, 0 ) ;
				if ( bool txLnchSt = ( 0x7 == ( 0x7 & ( txlnchst >> 1 ) ) )  ) done = 1 ;
				else EVt_delay(1.0e-3,"",__FILE__,__LINE__);
			}
			if ( done ) break ;
			if ( i && ( ( i % 5000 ) == 0 ) ) { //should come to about 1 per second or two.
				sprintf(message, "In Tx w4done loop on lane %d sdone 0x%x txlnchst 0x%x", 
					(curSd.GetTCResource()- UTL_GetFirstHsioResource() )/4 , sdonest, txlnchst );
				tester->DLogTestMessage(1, message );
			}
			if ( tr_sp->reset_flag != EVs_RUN_MODE ){ return false ; }
		}
		if ( i >= w4DoneLoopMax ) {
			return false ;
		}
		sd++ ;
	}
	rxSds.Start();
	sd = 0 ;
	for ( curSd = rxSds.Next() ; !rxSds.Done() ; curSd = rxSds.Next() ) {
		for ( i = 0 ; i < w4DoneLoopMax ; i++ ) {
			unsigned int sdonest, rxlnchst ;
			sdonest = tr_read_int(TPA_0, SDONEST, curSd, 0 ) ;
			int done = 0x2 & sdonest ;
			if ( !done ) {
				rxlnchst = tr_read_int(TPA_0, SRXLNCHST, curSd, 0 ) ;
				if ( bool rxLnchSt = ( 0x7 == ( 0x7 & ( rxlnchst >> 1 ) ) ) ) done = 1 ;
				else EVt_delay(1.0e-3,"",__FILE__,__LINE__);
			}
			if ( done ) break ;
			if ( i && ( ( i % 5000 ) == 0 ) ) { //comes to about once per second or two
				sprintf(message, "In Rx w4done loop on lane %d sdonest 0x%x rxlnchst 0x%x", 
					(curSd.GetTCResource()- UTL_GetFirstHsioResource() )/4, sdonest, rxlnchst );
				tester->DLogTestMessage(1, message );
			}
			if ( tr_sp->reset_flag != EVs_RUN_MODE ){ return false ; }
		}
		if ( i >= w4DoneLoopMax ) {
			printf("in Rx sd %d wait for idle timed out\n", sd ) ;
			return false ;
		}
		sd++ ;
	}
	slots.Start();
	int slotCount = 1 ;
	for ( curSlot = slots.Next() ; !slots.Done() ; curSlot = slots.Next() ) {
		for ( i = 0 ; i < w4DoneLoopMax ; i++ ) {
			bool sys_busy ;
			int rd = 0x80000000 & tr_read_int(TPA_0, BPEST, curSlot, 0 ) ;
			if ( rd ) {
				sprintf(message, "in wait for BPEST slot %d found sys_busy\n", slotCount );
				tester->DLogTestMessage(1,message );
				sys_busy = true ; 
			}
			else{
				sys_busy = false ; 
			}
			if ( sys_busy == false ) break ;
			EVt_delay(1.0e-6,"",__FILE__,__LINE__); 
			if ( i && ( ( i % 50000 ) == 0 ) ) { //show life every 5 seconds or so
				sprintf(message, "In BPEST w4done loop on lane %d", (curSd.GetTCResource()- UTL_GetFirstHsioResource() )/4 );
				tester->DLogTestMessage(1, message );
			}
			if ( tr_sp->reset_flag != EVs_RUN_MODE ){ return false ; }
		}
		if ( i >= w4DoneLoopMax ) {
			sprintf(message, "in BPEST loop slot %d wait for idle timed out\n", slotCount ) ;
			tester->DLogTestMessage(1,message );
			return false ;
		}
		slotCount++ ;
	}
	return true ;
}
//void setLnPiCtrl()
//{
//	EV_Pgid AllPins(dcvGetPinList());
//
//	HsioPinGroupFilter lanes(AllPins, 2); //each slot
//	evPinIterator laneIter(lanes.DlogGroup() ) ;
//
//	laneIter.Start();
//	for ( EV_Pgid curLane = laneIter.Next(); !laneIter.Done() ; curLane = laneIter.Next() ) {
//		tr_write_int(LNPICTRL1, ~(curLane.GetTCResource()-baseAllPins+2), 0xa, 0 ) ;
//		waitForBpestBusy(curLane, BPEST_ANY_BUSY);
//		tr_write_int(LNPICTRL1, curLane, 0x8, 0 ) ;
//		waitForBpestBusy(curLane, BPEST_ANY_BUSY);
//	}
//}
bool 
HsioDcvPattern::dcvPatLaunch(bool block, uInt timeoutMs, bool debugOutput, bool applyStartAddr, int startAddr)
{
	bool status = true ;
	int delay_count ;
	HsioPinGroupFilter llanes(m_pg, 2); //each lane
	HsioPinGroupFilter SDs(m_pg, 4); //each SD
	HsioPinGroupFilter Slot(m_pg, 5); //each slot
	EV_Pgid curLane, curSlot, curSD ;
	evPinIterator laneIter(llanes.DlogGroup());
	evPinIterator slotIter(Slot.DlogGroup());
	evPinIterator sdIter(SDs.DlogGroup());

	//modify pattern start address, we still support only identical Tx and Rx atart addresses...
	if ( applyStartAddr ) {
		tr_write_int(STXSOSTADR, SDs.DlogGroup(), startAddr  , 0 ) ;
		tr_write_int(SRXSOSTADR, SDs.DlogGroup(), startAddr  , 0 ) ;
	}
	//assume period driver does the following, at any rate, no failure was generated
	//by removing this, and this code ran for many iterations on 4 instruments... 
	// tr_write_int(SIGDETMSK, SDs.DlogGroup(), 0x8100 , 0 ) ; //detect sig on all
	// tr_write_int(CDRLOCKMSK, SDs.DlogGroup(), 0x8100 , 0 ) ; //disable lapis' ch 9.
#ifndef OLD_LAUNCH_REG
	tr_write_int(SLNCHCTL, SDs.DlogGroup(), 0x0AA00AA0  , 0 ) ;
#endif
	primeChannels();
	if ( false == waitForPrime() ) {
		if ( DEBUG_INFO ) printf("time out in wait for launch status register\n");
		return false ; 
	}

	if ( primeFromSdram == true && got_tx_seq ) { //prime from sdram and wait for sdram prime done
		HsioPinGroupFilter TxSDs(tx_m_pg, 4); //each SD
		evPinIterator TxSDsIter(TxSDs.DlogGroup());
		int sdCount = 0 ; //for debug only
		TxSDsIter.Start();
		for ( EV_Pgid curSD = TxSDsIter.Next(); !TxSDsIter.Done() ; curSD = TxSDsIter.Next() ) {
			if ( checkSdramBusy(curSD) ) printf("Tx before prime\n");
		}
		tr_write_int(SSDRCSR, TxSDs.DlogGroup(), 0x10, 0 ) ;
		TxSDsIter.Start();
		for ( EV_Pgid curSD = TxSDsIter.Next(); !TxSDsIter.Done() ; curSD = TxSDsIter.Next() ) {
			if ( checkSdramBusy(curSD) ) printf("Tx after prime\n");
			sdCount++ ;
		}
	}
	if ( primeFromSdram == true && got_rx_seq ) { //prime sdram and wait for sdram prime done
		HsioPinGroupFilter RxSDs(rx_m_pg, 4); //each SD
		evPinIterator RxSDsIter(RxSDs.DlogGroup());
		int sdCount = 0 ; //for debug only
		RxSDsIter.Start();
		for ( EV_Pgid curSD = RxSDsIter.Next(); !RxSDsIter.Done() ; curSD = RxSDsIter.Next() ) {
			if ( checkSdramBusy(curSD) ) printf("in launch Rx\n");
		}
		tr_write_int(SSDRCSR, RxSDs.DlogGroup(), 0x10, 0 ) ;
		RxSDsIter.Start();
		for ( EV_Pgid curSD = RxSDsIter.Next(); !RxSDsIter.Done() ; curSD = RxSDsIter.Next() ) {
			if ( checkSdramBusy(curSD) ) printf("in launch Rx\n");
			sdCount++ ;
		}
	}
	char* tmpS = getenv("DCV_HSIO_PATTERN_BREAK_PTS") ;
	if ( tmpS && !strcmp(tmpS, "1" ) ) EV_BreakPoint("Before Launch Launch");
// 	setLnPiCtrl();

	slotIter.Start();
	for ( int i = 0 ; i < MAX_HSIO_SYS_LANE_QTY ; i++ ) rxLaneStatus[i] = true ; //init to all pass
	int slotCount = 0 ;
	for ( curSlot = slotIter.Next(); !slotIter.Done(); curSlot = slotIter.Next() ) {
		tr_write_int(BCHCTL, curSlot, 0x3, 0 );
		tr_write_int(BCHSEL, curSlot, 0x10001, 0 ) ;
		tr_write_int(SLNCHCTL, curSlot, 0x1 | 0x10000, 0 ) ; //launch
		tr_write_int(BCHCTL, curSlot, 0x2, 0 );
		slotCount++ ;
	}
	//prevent action before SD is done
	if ( !doneWaitForIdle() ) return false ;
	// if ( primeFromSdram ) checkSdramBusy(SDs.DlogGroup()) ;

	status = displayData(rx_m_pg, tx_m_pg, debugOutput );
	if ( status == false && debugOutput == true )
		if ( tmpS && !strcmp(tmpS, "3" ) ) EV_BreakPoint("Fail detected");
	if ( tmpS && !strcmp(tmpS, "2" ) ) EV_BreakPoint("After Launch");
	if ( block ) {
		//at this time all calls are blocking and this condition/input is ignored
	}
	return status ;
}

bool
HsioDcvPattern::waitForPrime()
{
	unsigned int i, stat ;
	EV_Pgid curLane ;
	HsioPinGroupFilter txLanes(tx_m_pg, 2); //each tx lane
	evPinIterator txLaneIter(txLanes.DlogGroup());
	txLaneIter.Start(); //restart
	for (curLane = txLaneIter.Next(); !txLaneIter.Done(); curLane = txLaneIter.Next()) { 
		i = 0 ;
		while ( i++ < 1000 ) {
			if ( ( tr_read_int(TPA_0, SCPUCSR, curLane, 0) & 0x100 ) == 0 ) continue ;
			stat = tr_read_int(TPA_0, STXLNCHST, curLane, 0 );
			if ( stat & 0x1 )  break; 
		}
		if ( i >= 1000 ) 
			return false ;
	}
	HsioPinGroupFilter rxLanes(rx_m_pg, 2); //each rx lane
	evPinIterator rxLaneIter(rxLanes.DlogGroup());
	rxLaneIter.Start(); //restart
	for (curLane = rxLaneIter.Next(); !rxLaneIter.Done(); curLane = rxLaneIter.Next()) { 
		i = 0 ;
		while ( i++ < 1000 ) {
			if ( ( tr_read_int(TPA_0, SCPUCSR, curLane, 0) & 0x100 ) == 0 ) continue ;
			stat = tr_read_int(TPA_0, SRXLNCHST, curLane, 0 );
			if ( stat & 0x1 )  break; 
		}
		if ( i >= 1000 ) 
			return false ;
	}
	return true ;
}
//in preperation of setting tx and rx channel
//disable all, set rx, set tx chans sequence results
//in unused channels being disabled...
void
HsioDcvPattern::primeChannels() 
{
	EV_Pgid curPin;
	unsigned int shift ;
	EV_Pgid AllPins(dcvGetPinList());

	HsioPinGroupFilter SDs(AllPins, 4); //1 per sd
	evPinIterator sdIter(SDs.DlogGroup());
	uInt SD0ControlMask = SD0LaneControlMask << 4 ;
	uInt SD1ControlMask = SD1LaneControlMask << 4 ;
#ifdef OLD_LAUNCH_REG
	SD0ControlMask |= 0x802 ;
	SD1ControlMask |= 0x802 ;
#elif SD_3A_N_OLDER
	SD0ControlMask |= 0x80000 ; // 0x80002 ;
	SD1ControlMask |= 0x80000 ; // 0x80002 ;
#else
#endif
	sdIter.Start();
	int pins = 0 ;
	for (curPin = sdIter.Next(); !sdIter.Done(); curPin = sdIter.Next()) { 
		tr_write_int(SLNCHCTL, curPin,  (pins%2)?SD1ControlMask:SD0ControlMask, 0 ) ; //set lanes, prime
		pins++ ; 
	}
}
int 
HsioDcvPattern::dcvPatStop()
{
	HsioLapisFreq freq ;
	EV_Pgid AllPins(dcvGetPinList());

	HsioPinGroupFilter sds(m_pg, 4); //2 per board
	tr_write_int(SLNCHCTL, sds.DlogGroup(), 0x4 | 0x40000, 0 ) ;
	if ( setFreqAfterStop == true )
		if ( false == freq.setFreq(m_pg, 500.0e6 ) ) 
			printf("in HsioDcvPattern::dcvPatStop failed to set frequency") ;

	return(0);  //Added to satisfy compiler
}
void
HsioDcvPattern::dataInit()
{
	for ( int i = 0 ; i < MAX_HSIO_SYS_LANE_QTY ; i++ ) rxLaneStatus[i] = true ; //init to all pass
	dlogEn = false ;
	clearLaneControlMasks();
	RxLaneFlexArray[0] = 0;
	TxLaneFlexArray[0] = 0;
	got_tx_seq = got_rx_seq = false ;
	tx_freq = rx_freq = 0.0 ;
	SD0LaneControlMask =  SD1LaneControlMask = 0x0 ; //register is mask-in
	Lap0SigDetMaskIn = Lap1SigDetMaskIn = 0x0 ;		 //register is mask out
	primeFromSdram = false ;
	ev_PG_Clear (tx_m_pg);
	ev_PG_Clear (rx_m_pg);
	ev_PG_Clear (m_pg);
}
bool
HsioDcvPattern::dcvPatReload(const char* filename, bool useDcvSeqLoad )
{
	dataInit();
	return dcvPatLoad( filename, useDcvSeqLoad );
}
bool 
HsioDcvPattern::dcvPatLoad( const char* filename, bool useDcvSeqLoad )
{
	NewString fname ;
	dataInit();
	dcvPatStop() ; //halt all
	if (  getenv("DIAGENGR") || diagFindFile(filename, fname) == false ) { //look for pattern file in diags' FX1 pattern depository
													 //this routine looks for the file in an override direcotry
													 //possibly pointed to by the optional setenv "DIAGENGR"
													 //if both locations fail to produce the file, well, desperately,
													 //we look into /tmp
		fname = "/tmp/" ; fname += filename ;
		printf("\nin HsioDcvPattern::dcvPatLoad attempting to load %s\n", *fname ) ;
	}
	if ( ERR_SUCCESS != HsioDiagPatternLoader::getInstance()->load(fname) ) { //call dcv loader to load up pattern block
		printf("pattern block load failed for %s\n", *fname ) ;
		return false ;
	}
	if ( useDcvSeqLoad == true ){
		if ( dcvPatParseSeq( fname ) == false ){ 
			printf("dcv sequence block load failed for %s\n", *fname ) ;
			return false ; //call local parser to load sequence block and period
		}
	}
	return true ;
}
void 
HsioDcvPattern::setLaneControlMasks(bool txDir, int* lanes, int laneCount)
{
#ifdef OLD_LAUNCH_REG
	int i ;
	if ( txDir ) {
		for ( i = 0 ; i < laneCount ; i++ ) {
			if ( lanes[i] < 4 ) SD0LaneControlMask |=  ( 0x1 << ( 2*lanes[i] ) ) | 0x100  ;
			else SD1LaneControlMask |= ( 0x1 << (2*(lanes[i]%4) ) | 0x100 ) ;
		}
		for ( i = 0 ; i < laneCount ; i++ ) 	TxLaneFlexArray[i+1]=lanes[i];
		TxLaneFlexArray[0] = laneCount ;
	}
	else{	
		for ( i = 0 ; i < laneCount ; i++ ) {
			if ( lanes[i] < 4 ) {
				SD0LaneControlMask |=  ( 0x1 << (2*lanes[i]+1) ) | 0x100  ;
				Lap0SigDetMaskIn |= 0x1 << ( lanes[i] + 4 ) ;
			}
			else {
				SD1LaneControlMask |= ( ( 0x1 << (2*(lanes[i]%4)+1) ) | 0x100 ) ;
				Lap1SigDetMaskIn |= 0x1 << ( (lanes[i]%4) + 4 ) ;
			}
		}
		for ( i = 0 ; i < laneCount ; i++ ) RxLaneFlexArray[i+1]=lanes[i];
		RxLaneFlexArray[0] = laneCount ;
	}
#elif SD_3A_N_OLDER
	int i ;
	if ( txDir ) {
		for ( i = 0 ; i < laneCount ; i++ ) {
			if ( lanes[i] < 4 ) SD0LaneControlMask |=  ( 0x3 << ( 4*lanes[i] ) ) ;
			else SD1LaneControlMask |= ( 0x3 << (4*(lanes[i]%4) ) ) ;
		}
		for ( i = 0 ; i < laneCount ; i++ ) 	TxLaneFlexArray[i+1]=lanes[i];
		TxLaneFlexArray[0] = laneCount ;
	}
	else{	
		for ( i = 0 ; i < laneCount ; i++ ) {
			if ( lanes[i] < 4 ) {
				SD0LaneControlMask |=  ( 0x3 << (4*lanes[i]+2) ) ;
				Lap0SigDetMaskIn |= 0x1 << ( lanes[i] + 4 ) ;
			}
			else {
				SD1LaneControlMask |= ( ( 0x3 << (4*(lanes[i]%4)+2) ) ) ;
				Lap1SigDetMaskIn |= 0x1 << ( (lanes[i]%4) + 4 ) ;
			}
		}
		for ( i = 0 ; i < laneCount ; i++ ) RxLaneFlexArray[i+1]=lanes[i];
		RxLaneFlexArray[0] = laneCount ;
	}
#else
	int i ;
	if ( txDir ) {
		for ( i = 0 ; i < laneCount ; i++ ) {
			if ( lanes[i] < 4 ) SD0LaneControlMask |=  ( 0x3 << ( 2*lanes[i] ) ) ;
			else SD1LaneControlMask |= ( 0x3 << (2*(lanes[i]%4) ) ) ;
		}
		for ( i = 0 ; i < laneCount ; i++ ) 	TxLaneFlexArray[i+1]=lanes[i];
		TxLaneFlexArray[0] = laneCount ;
	}
	else{	
		for ( i = 0 ; i < laneCount ; i++ ) {
			if ( lanes[i] < 4 ) {
				SD0LaneControlMask |=  ( 0x3 << (2*lanes[i]+16) ) ;
				Lap0SigDetMaskIn |= 0x1 << ( lanes[i] + 4 ) ;
			}
			else {
				SD1LaneControlMask |= ( ( 0x3 << (2*(lanes[i]%4)+16) ) ) ;
				Lap1SigDetMaskIn |= 0x1 << ( (lanes[i]%4) + 4 ) ;
			}
		}
		for ( i = 0 ; i < laneCount ; i++ ) RxLaneFlexArray[i+1]=lanes[i];
		RxLaneFlexArray[0] = laneCount ;
	}
#endif
}
#if 0
EV_Pgid 
getSeqLanes(int* lanes, int laneCount )
{
	EV_Pgid AllPins(EV_Pgid::NameToPin("ALL_serdes")) ;
	EV_Pgid pin, m_pg;
	evPinIterator pinInfo(m_pg);
	m_pg = EV_CURTP->ev_GetCachedPgid();
	int firstHsioRes = UTL_GetFirstHsioResource();

	pinInfo.Start();
	for (pin = pinInfo.Next(); !pinInfo.Done(); pin = pinInfo.Next()) {
		int chan = pin.GetTCResource();
		if ( ( ( chan - firstHsioRes ) % 4 ) != 0 ) continue ; //operate on TXnPs only
			{
			int chan_TX_Ps = chan - firstHsioRes ;
			int lane = chan_TX_Ps / 4 ;
			int lane_in_board = lane % 8 ;
			for ( int i = 0 ; i < laneCount ; i++ )
				if ( lane_in_board == lanes[i] ) m_pg+=pin;
		}
	}
	// EVe_VerifyPinGroup(m_pg);
	return m_pg ;
}
#endif
EV_Pgid 
HsioDcvPattern::getSeqLanes(bool txDir, int* lanes, int laneCount )
{
	EV_Pgid AllPins(dcvGetPinList());

	EV_Pgid pin;
	int pinCount = 1 ;
	evPinIterator pinInfo(AllPins);
	int firstHsioRes = UTL_GetFirstHsioResource();

	pinInfo.Start();
	for (pin = pinInfo.Next(); !pinInfo.Done(); pin = pinInfo.Next()) {
		int chan = pin.GetTCResource();
		if ( ( ( chan - firstHsioRes ) % 4 ) != 0 ) continue ; //operate on TXnPs only
		{
			int chan_TX_Ps = chan - firstHsioRes ;
			int lane = chan_TX_Ps / 4 ;
			int lane_in_board = lane % 8 ;
			for ( int i = 0 ; i < laneCount ; i++ )
				if ( lane_in_board == lanes[i] ) {
					pinCount++ ;
					m_pg+=pin;
					if (txDir)	tx_m_pg+=pin;
					else rx_m_pg += pin ;
				}
		}
	}

	XS_N_EVe_VerifyPinGroup((txDir)?tx_m_pg:rx_m_pg);
	return (txDir)?tx_m_pg:rx_m_pg ;
}

void
HsioDcvPattern::initIndecies(EV_Pgid lanes, bool txDir, unsigned int loadAddress )
{
	HsioPinGroupFilter filtBySD(lanes, 4); //2 per board
	EV_Pgid SDs = filtBySD.DlogGroup();
	if ( txDir ) {
		tr_write_int ( STXSOSTADR, SDs, loadAddress, 0);
		tr_write_int ( STXSOIX, SDs, loadAddress, 0);
		tr_write_int ( STXSLIX, SDs, loadAddress, 0); //auto incr on rd of SD_TX_SL_DATA_RAM
		tr_write_int ( STXSAIX, SDs, loadAddress, 0); //auto incr on rd of SD_TX_SA_DATA_RAM
		tr_write_int ( STXSPIX, lanes, loadAddress, 0); //auto incr on rd of SD_TX_SP_DATA_RAM
		tr_write_int ( STXDSRCIX, lanes, 0 , 0); //always start indexing from 0.
	}
	else{
		tr_write_int ( SRXSOSTADR, SDs, loadAddress, 0);
		tr_write_int ( SRXSOIX, lanes, loadAddress, 0);
		tr_write_int ( SRXSLIX, lanes, loadAddress, 0); //auto incr on rd of SD_RX_SL_DATA_RAM
		tr_write_int ( SRXSAIX, lanes, loadAddress, 0); //auto incr on rd of SD_RX_SA_DATA_RAM
		tr_write_int ( SRXSPIX, lanes, loadAddress, 0); //auto incr on rd of SD_RX_SP_DATA_RAM
	}
}

bool
HsioDcvPattern::decimateReplicateRate(EV_Pgid lanes, bool txDir, int rate)
{
	//assume tester in either HKA or halted.
	unsigned int rt ;
	switch ( rate ) {
		case 0 :
		case 1 :
			rt = rate ;
			break;
		default:
			if ( rate % 2 || rate > 64 ) {
				printf("\nillegal decimate/replicate rate in DCV pattern loader\n");
				return false ;
			}
			rt = rate ;
	}
	tr_write_int((txDir)?STREPDECRT:SRREPDECRT, lanes, rt , 0 ) ;
	return true ;
}
void
HsioDcvPattern::initSSmemory(EV_Pgid lanes, bool txDir)
{
	if ( txDir ) {
		tr_write_int(STXDSRCIX, lanes, 0, 0 );
		for ( int i = 0 ; i < 16 ; i++ ) //1 to 1 from attr
			tr_write_int(STXDSRCDA, lanes, i, 0 );
	}
	else{
	}
}
static void
write_int_pins(uInt address, EV_Pgid pg, uInt value, uInt)
{
	evPinIterator pinIter(pg) ;
	pinIter.Start();
	for ( EV_Pgid pin = pinIter.Next(); !pinIter.Done() ;  pin = pinIter.Next() ){
		tr_write_int(address, pin, value, 0 ) ; 
	}
}
void
HsioDcvPattern::setSS(EV_Pgid lanes, bool txDir, HsioPatAttributes::Sel sel, uInt & attr_word)
{
	if ( txDir ) {
		switch ( sel ) {
			case HsioPatAttributes::SR :	//select small (SRAM) memory as source / destination (default)
				attr_word |= ( 0x10 << 2 ) ;
				break;
			case HsioPatAttributes::DM :	//select deep memory as source / destination                  
				attr_word |= ( 0x16 << 2 ) ;
				primeFromSdram = true ;		//flag to prime from sdram just before launch
				break;
			case HsioPatAttributes::P7 :	//select PRBS7 counter as source / destination                
				attr_word |= ( 0x11 << 2 ) ;
				write_int_pins(STXDPCTL, lanes, 0x4 | 0, 0);
				break;
			case HsioPatAttributes::P15 :	//select PRBS15 counter as source / destination               
				attr_word |= ( 0x11 << 2 ) ;
				write_int_pins(STXDPCTL, lanes, 0x4 | 1, 0);
				break;
			case HsioPatAttributes::P23 : 	//select PRBS23 counter as source / destination               
				attr_word |= ( 0x11 << 2 ) ;
				write_int_pins(STXDPCTL, lanes, 0x4 | 2, 0);
				break;
			case HsioPatAttributes::P31 : 	//select PRBS31 counter as source / destination               
				attr_word |= ( 0x11 << 2 ) ;
				write_int_pins(STXDPCTL, lanes, 0x4 | 3, 0);
				break;
			case HsioPatAttributes::TGL : 	//select toggle as source / destination                       
				attr_word |= ( 0x12 << 2 ) ;
				break;
			case HsioPatAttributes::A1 :	//select all ones as source / destination                     
				attr_word |= ( 0x13 << 2 ) ;
				break;
			case HsioPatAttributes::A0 :	//select all zeros as source / destination                    
				attr_word |= ( 0x14 << 2 ) ;
				break;
			case HsioPatAttributes::ID :	//select K28.5
				attr_word |= ( 0x15 << 2 ) ;
				break;
			default:
				printf("bad news, Tx source select invalid value");
				attr_word |= ( 0x10 << 2 ) ; 
				break;
		}
	}
	else{
		switch ( sel ) {
			case HsioPatAttributes::SR :	//select small (SRAM) memory as source / destination (default)
				attr_word |= ( 0x10 << 2 ) ;
				break;
			case HsioPatAttributes::DM :	//select deep memory as source / destination                  
				attr_word |= ( 0x16 << 2 ) ;
				primeFromSdram = true ;		//flag to prime from sdram just before launch
				break;
			case HsioPatAttributes::P7 :	//select PRBS7 counter as source / destination                
				attr_word |= ( 0x11 << 2 ) ;
				tr_write_int(SRXDPCTL, lanes, 0x4 | 0, 0);
				break;
			case HsioPatAttributes::P15 :	//select PRBS15 counter as source / destination               
				attr_word |= ( 0x11 << 2 ) ;
				tr_write_int(SRXDPCTL, lanes, 0x4 | 1, 0);
				break;
			case HsioPatAttributes::P23 : 	//select PRBS23 counter as source / destination               
				attr_word |= ( 0x11 << 2 ) ;
				tr_write_int(SRXDPCTL, lanes, 0x4 | 2, 0);
				break;
			case HsioPatAttributes::P31 : 	//select PRBS31 counter as source / destination               
				attr_word |= ( 0x11 << 2 ) ;
				tr_write_int(SRXDPCTL, lanes, 0x4 | 3, 0);
				break;
			case HsioPatAttributes::TGL : 	//select toggle as source / destination                       
				attr_word |= ( 0x12 << 2 ) ;
				break;
			case HsioPatAttributes::A1 :	//select all ones as source / destination                     
				attr_word |= ( 0x13 << 2 ) ;
				break;
			case HsioPatAttributes::A0 :	//select all zeros as source / destination                    
				attr_word |= ( 0x14 << 2 ) ;
				break;
			case HsioPatAttributes::ID :	//select K28.5
				attr_word |= ( 0x15 << 2 ) ;
				break;
			default:
				printf("bad news, Rx source select invalid value");
				attr_word |= ( 0x10 << 2 ) ; 
				break;
		}
	}
}

void 
HsioDcvPattern::setSync(EV_Pgid lanes, HsioSequence* hsioSeq )
{
	if ( hsioSeq->syncBoth == true ) { //sync search searches for either sync symbol
		tr_write_int(SSYNCKEY, lanes, ( hsioSeq->syncSym & 0x3ff ) | 0x400 ,0);
		tr_write_int(SSYNCKEY, lanes, ( ( hsioSeq->nSyncSym & 0x3ff ) | 0x400 ) << 11 ,0);
		tr_write_int(SSYNCKEY, lanes, 0xf << 22 ,0); //enable both
	}
	else{ // positive disparity
		tr_write_int(SSYNCKEY, lanes, ( hsioSeq->syncSym & 0x3ff ) | 0x400 ,0);
		tr_write_int(SSYNCKEY, lanes, 0xb << 22 ,0); //do pos., dont do neg
	}
	tr_write_int(SSYNCMSK, lanes, 0x20400,0); //no sync mask, need class member method to do this
	tr_write_int(SSYNCCTL, lanes, 0x0,0); //regen and use 'fresh' sync offset every run.
}

void
HsioDcvPattern::setMatch(uInt match, EV_Pgid lanes )
{
	unsigned int key, mask ;
	switch ( match ) {
		case 0:
			key=(hsioSeq->hsioMatch0A & 0xfff) | ((hsioSeq->hsioMatch0A & 0x0fff000)>>2);
			tr_write_int(SMCHKEY0A,lanes, key , 0);
			key=(hsioSeq->hsioMatch0B & 0xfff)|((hsioSeq->hsioMatch0B & 0x0fff000)>>2);
			tr_write_int(SMCHKEY0B,lanes, key, 0);
			mask=(hsioSeq->hsioMaskMatch0A & 0xfff)|((hsioSeq->hsioMaskMatch0A & 0x0fff000)>>2);
			tr_write_int(SMCHMSK0A,lanes, mask, 0);
			mask=(hsioSeq->hsioMaskMatch0B & 0xfff)|((hsioSeq->hsioMaskMatch0B & 0x0fff000)>>2);
			tr_write_int(SMCHMSK0B,lanes, mask, 0);
			break;
		case 1:
			key=(hsioSeq->hsioMatch1A & 0xfff)|((hsioSeq->hsioMatch1A & 0x0fff000)>>2);
			tr_write_int(SMCHKEY1A,lanes, key , 0);
			key=(hsioSeq->hsioMatch1B & 0xfff)|((hsioSeq->hsioMatch1B & 0x0fff000)>>2);
			tr_write_int(SMCHKEY1B,lanes, key, 0);
			mask=(hsioSeq->hsioMaskMatch1A & 0xfff)|((hsioSeq->hsioMaskMatch1A & 0x0fff000)>>2);
			tr_write_int(SMCHMSK1A,lanes, mask, 0);
			mask=(hsioSeq->hsioMaskMatch1B & 0xfff)|((hsioSeq->hsioMaskMatch1B & 0x0fff000)>>2);
			tr_write_int(SMCHMSK1B,lanes, mask, 0);
			break;
		case 2:
			key=(hsioSeq->hsioMatch2A & 0xfff)|((hsioSeq->hsioMatch2A & 0x0fff000)>>2);
			tr_write_int(SMCHKEY2A,lanes, key , 0);
			key=(hsioSeq->hsioMatch2B & 0xfff)|((hsioSeq->hsioMatch2B & 0x0fff000)>>2);
			tr_write_int(SMCHKEY2B,lanes, key, 0);
			mask=(hsioSeq->hsioMaskMatch2A & 0xfff)|((hsioSeq->hsioMaskMatch2A & 0x0fff000)>>2);
			tr_write_int(SMCHMSK2A,lanes, mask, 0);
			mask=(hsioSeq->hsioMaskMatch2B & 0xfff)|((hsioSeq->hsioMaskMatch2B & 0x0fff000)>>2);
			tr_write_int(SMCHMSK2B,lanes, mask, 0);
			break;
		case 3:
			key=(hsioSeq->hsioMatch3A & 0xfff)|((hsioSeq->hsioMatch3A & 0x0fff000)>>2);
			tr_write_int(SMCHKEY3A,lanes, key , 0);
			key=(hsioSeq->hsioMatch3B & 0xfff)|((hsioSeq->hsioMatch3B & 0x0fff000)>>2);
			tr_write_int(SMCHKEY3B,lanes, key, 0);
			mask=(hsioSeq->hsioMaskMatch3A & 0xfff)|((hsioSeq->hsioMaskMatch3A & 0x0fff000)>>2);
			tr_write_int(SMCHMSK3A,lanes, mask, 0);
			mask=(hsioSeq->hsioMaskMatch3B & 0xfff)|((hsioSeq->hsioMaskMatch3B & 0x0fff000)>>2);
			tr_write_int(SMCHMSK3B,lanes, mask, 0);
			break;
	}
}
const char* regName[] = { "SODA", "SADA", "SPDA", "SLDA" };
void
HsioDcvPattern::showSegRegs(bool txDir, int segmentLines, int loadAddress)
{
	int laneNum, i, reg ;
	// EV_Pgid AllPins(EV_Pgid::NameToPin("ALL_serdes")) ;
	HsioPinGroupFilter lanes(m_pg, 2); //each lane
	evPinIterator laneIter(lanes.DlogGroup()) ;
	unsigned int regs[5][MAX_HSIO_SYS_LANE_QTY][4] ; //seg. lines, lanes, registers
	memset(regs, '\0', 160*sizeof(unsigned int));
	for ( i= 0 ; i < segmentLines ; i++ ) {
		EV_Pgid lane ;
		laneIter.Start();
		laneNum = 0 ;
		for ( lane = laneIter.Next() ; !laneIter.Done(); lane = laneIter.Next() ) {
			tr_write_int((txDir)?STXSOIX:SRXSOIX, lane, loadAddress + i, 0 ) ;
			regs[i%5][laneNum%MAX_HSIO_SYS_LANE_QTY][0] = tr_read_int(TPA_0, (txDir)?STXSODA:SRXSODA, lane, 0 );
			tr_write_int((txDir)?STXSAIX:SRXSAIX, lane, loadAddress + i, 0 ) ;
			regs[i%5][laneNum%MAX_HSIO_SYS_LANE_QTY][1] = tr_read_int(TPA_0, (txDir)?STXSADA:SRXSADA, lane, 0 );
			tr_write_int((txDir)?STXSPIX:SRXSPIX, lane, loadAddress + i, 0 ) ;
			regs[i%5][laneNum%MAX_HSIO_SYS_LANE_QTY][2] = tr_read_int(TPA_0, (txDir)?STXSPDA:SRXSPDA, lane, 0 );
			tr_write_int((txDir)?STXSLIX:SRXSLIX, lane, loadAddress + i, 0 ) ;
			regs[i%5][laneNum%MAX_HSIO_SYS_LANE_QTY][3] = tr_read_int(TPA_0, (txDir)?STXSLDA:SRXSLDA, lane, 0 );
			laneNum++;
		}
	}
	printf ("\nLane:\t"); for (i = 0 ; i < MAX_HSIO_SYS_LANE_QTY ; i++ ) printf("    %d\t\t", i ) ;
	printf("\n");
	for ( i= 0 ; i < segmentLines ; i++ ) {
		printf("SEG %d\n", i );
		for ( reg = 0 ; reg < 4 ; reg++ ) {
			printf("%s%s\t",(txDir)?"TX":"RX",regName[reg]);
			for ( laneNum = 0 ; laneNum < MAX_HSIO_SYS_LANE_QTY ; laneNum++ ) {
				printf("0x%08u \t", regs[i%5][laneNum][reg] ) ;
			}
			printf("\n" );
		}
		printf("\n" );
	}
}


bool
HsioDcvPattern::checkSdramBusy(EV_Pgid SDs)
{
	evPinIterator SdIter(SDs);
	SdIter.Start();
	for ( EV_Pgid curSD = SdIter.Next(); !SdIter.Done(); curSD = SdIter.Next() ) {
		int i = 0 ;
		while ( ( i++ <= 100000 )  && ( 0x1 & tr_read_int(TPA_0, SSDRCSR,curSD,0))) {
			// tr_write_int(SRESET, curSD, 0x10, 0 ) ;
			EVt_delay(1e-6,"",__FILE__,__LINE__);
		}
		if ( i >= 100000 ) {
			printf("sdram stuck busy\n");
			// tr_write_int(SRESET, curSD, 0x10, 0 ) ;
			EVt_delay(1,"",__FILE__,__LINE__);
		    return true ;  
		}
		else if ( i > 1 ) printf("sdram read busy for %d times\n", i);
		
	}
	return false ;
}

bool 
HsioDcvPattern::dcvPatParseSeq( const char* filename )
{
	EV_Pgid AllPins(dcvGetPinList());

	uInt segSize ;
	bool txDir, firstSdramSeg, setFreq ;
	double hsioFrequency ;
	char fname[200] ;
	List seqlist;
	EV_Pgid lanes ;
	uInt startSeqAddr = 2 ;
	bool status = true ;
	HsioLapisFreq Freq ;
	strcpy(fname, filename );
	setFreq = true ;
	DiagPatternParser* parser = DiagPatternParser::create(seqlist);
	if ( setFreqAfterStop == true ) //if not in UKA...
		tr_write_int(SRESET, AllPins, 0xf, 0);
	tr_write_int(EXECMODE,~0, 0x30000, 0);// enable a delay of 2us in HSIO for every tr_write
	EVt_delay(1.0e-6,"",__FILE__,__LINE__);
	//parse
	if (parser->ParseFile( fname ) ) {
		HsioSequenceListIterator hsioSeqIt(*parser->hsioSeqList);
		//for each sequence block in the pattern file, single block for now
		for (hsioSeq = hsioSeqIt.startLoop(); hsioSeq; hsioSeq = hsioSeqIt.nextNode()) {
			txDir = ( hsioSeq->direction == HsioSequence::Input ) ? true : false ;
			if ( hsioSeq->frequency <= 0.0 )  setFreq = false ; //if any of the 2 seq blocks is missing timing...
			// if ( txDir && got_tx_seq ) continue ; 
			// if ( ( txDir == false )  && got_rx_seq ) continue ; 
			firstSdramSeg = false ;
			lanes = getSeqLanes(txDir, hsioSeq->lines, hsioSeq->lineCount ) ;
			tr_write_int((txDir==true)?STXPRBSSD:SRXPRBSSD, lanes, hsioSeq->prbsSeed, 0);
			HsioPinGroupFilter filtBySD(lanes, 4); //2 per board
			EV_Pgid SDs = filtBySD.DlogGroup();
			tr_write_int(SERRORST, SDs, 0x100000,0 ) ; //clear sdram access violation
			tr_write_int(SMCHSCHTO, lanes, hsioSeq->matchTO, 0 ) ; //match timeout
			tr_write_int(SRXDPCTL, lanes, (hsioSeq->disparity==TRUE)? 0x3<<15 :0x2<<15 , 0 ) ; //rx disparity
			tr_write_int(SRXDPCTL, lanes, 0x2<<13 , 0 ) ; //toggle starts with 0.
			tr_write_int(SRXDPCTL, lanes, 0x1<<12 , 0 ) ; //static shift 0
			tr_write_int(SMCHFNDCTL, lanes, 0xc0 , 0 ); //store status of 1st 32 match segment, pass or fail
			setLaneControlMasks(txDir, hsioSeq->lines, hsioSeq->lineCount);
			initSSmemory(lanes, txDir);			//this precedes indecies init since it is using and index reg.
			initIndecies(lanes, txDir, hsioSeq->loadAddress ) ;
			int idleSym = hsioSeq->idleSymbol ;
			const char* idleSymp = getenv("HSIO_DCV_PATTERN_IDLE_SYMBOL") ;
			if (  idleSymp && 0 == sscanf(idleSymp,"%d",&idleSym) ) idleSym = 0 ;
			if ( txDir ) tr_write_int(STXIDSYM, lanes, idleSym, 0 ); //HSIO ID_SYM
			HsioPatSegmentListIterator hsioPatSegIt(hsioSeq->hsioPatSegment);
			int segmentLine = 0 ;
			for (hsioPatSeg = hsioPatSegIt.startLoop(); hsioPatSeg; hsioPatSeg = hsioPatSegIt.nextNode())
				segmentLine++ ; //just count the segments, need to know which one is last before we get there...
			segmentLine-- ; //back to last
			int segmentLine1 = 0 ;
			//for each segment line in the pattern block
			for (hsioPatSeg = hsioPatSegIt.startLoop(); hsioPatSeg; hsioPatSeg = hsioPatSegIt.nextNode()) {
				startSeqAddr = (hsioPatSeg->startAddress); segSize = hsioPatSeg->length ; 
				HsioPatAttributesIterator hsioPatAttrIt(hsioPatSeg->hsioPatAttr);
				hsioPatAttr = hsioPatAttrIt.startLoop(); 
				uInt tx_attr_word = 0 ; uInt rx_attr_word = 0 ;
				bool lastSeg =  ( segmentLine == segmentLine1 ) ; 
				unsigned int soda_word = 0x400 | ( ( hsioSeq->loadAddress + segmentLine1 ) & 0x3ff) ;
				//repeat and last seg
				soda_word|= ( (lastSeg)?0x3 << 11:0x2 << 11 )|( 0x1 << 29 )|( ( hsioPatAttr->repeat&0x0ffff ) << 13 ) ;
				//REPDEC
				if ( false == decimateReplicateRate(SDs, txDir, hsioPatAttr->subPeriod ) ) 
					status = false ;
				//Source Select
				setSS(lanes, txDir, hsioPatAttr->sel , (txDir==true)?tx_attr_word:rx_attr_word ) ;
				if ( txDir ) {
					tr_write_int(STXDPCTL, lanes, (hsioSeq->disparity==TRUE)? 0x18 : 0x10 , 0 ) ;
					tr_write_int(STXDPCTL, lanes, 0xAA800 , 0 ) ; //disable diag,shift=0
					//oob
					tx_attr_word |= ( hsioPatAttr->outOfBand == TRUE ) ? 0x3 : 0x2 ; 
					//Jitter
					tx_attr_word |= ( hsioPatAttr->jitterInj == TRUE ) ? 0x3 << 7 : 0x2 << 7;
					//plog
					tx_attr_word |= ( hsioPatAttr->plog == TRUE ) ? 0x3 << 11 : 0x2 << 11 ;
					//rep/dec
					tx_attr_word |= ( hsioPatAttr->subPeriod != 1 ) ? 0x3 << 9 : 0x2 << 9 ;
				}
				else { //Rx section
					if (hsioPatAttr->track == TRUE ){
						rx_attr_word |= ( 0x8 | (hsioPatAttr->nTrack) ) << 20 ;
					}
					switch (  hsioPatAttr->cmode ) {
						case HsioPatAttributes::ACQ :
							tr_write_int(SACQSA, SDs, hsioSeq->acquireStartAddr , 0 );
							tr_write_int(SACQSZE, SDs, hsioSeq->acquireSize, 0 );
							rx_attr_word |= 0x3 ;
							tr_write_int(SRXDPCTL, lanes,
								( hsioPatAttr->sel == HsioPatAttributes::DM )? 0x6 << 3 : 0x5 << 3, 0 ); //acq into sdram/bram
							break;
						case HsioPatAttributes::CMP :
							tr_write_int(SRXDPCTL, lanes, 0x1<<5 , 0 ) ; //CMP expect data comes from SS
							tr_write_int(SRXDPCTL, lanes, 0x4<<3 , 0 ) ; //real time cmp
							rx_attr_word |= 0x3 ;
							break;
						case HsioPatAttributes::NOCMPACQ :
							rx_attr_word |= 0x2 ;
							break;
					}
					switch ( hsioPatAttr->match ) { //default - no match search
						case 0: case 1 : case 2: case 3 :
							rx_attr_word |= ( hsioPatAttr->match  | 0x4 ) << 11  ; 
							rx_attr_word |= 0x3 << 7 ;
							setMatch(0x3 & hsioPatAttr->match, lanes); 
						break;
						default:
							rx_attr_word |= ( 0x2 << 7 ) | ( 0x4 << 11 ) ; 
					}
					rx_attr_word |= 0x2 << 14 ;  //rx's oob, hw does nothing
					if ( hsioPatAttr->plog == TRUE ) dlogEn = true ;
					rx_attr_word |=  ( hsioPatAttr->plog == TRUE ) ? 0x3 << 16 : 0x2 << 16 ;
					rx_attr_word |=  ( hsioPatAttr->eyeMask == TRUE ) ? 0x3 << 24 : 0x2 << 24 ;
					// tr_write_int(SDLOGCTL, lanes, 0xb, 0 ) ;
					rx_attr_word |=  ( hsioPatAttr->syncSeg ) ? 0x3<<9 : 0x2<<9 ;
					rx_attr_word |=  ( hsioPatAttr->subPeriod  != 1 ) ? 0x3<<18 : 0x2<<18 ;
					if ( hsioPatAttr->syncSeg ) setSync(lanes, hsioSeq );
				}
				if ( firstSdramSeg == false && hsioPatAttr->sel == HsioPatAttributes::DM ) {
					//write to sdram, but check that it isn't busy first
					if ( checkSdramBusy(SDs)) {
						DiagPatternParser::kill(); 
						printf("before write to SA\n");
						return false; 
					}
					tr_write_int((txDir)?SSDRTXSA:SSDRCMPSA, SDs, hsioSeq->acquireStartAddr, 0 );
					if ( !txDir ) tr_write_int(SACQSA, SDs, hsioSeq->acquireStartAddr , 0 );
					if ( checkSdramBusy(SDs)) {
						printf("before write to SDRCSR\n");
						DiagPatternParser::kill(); 
						return false; 
					}
					tr_write_int(SSDRCSR, SDs, (txDir)?0x8:(hsioPatAttr->cmode==HsioPatAttributes::ACQ)?0xC:0xA, 0 );
					firstSdramSeg = true ;
				}
				tr_write_int ( (txDir)?STXSODA:SRXSODA, (txDir)?SDs:lanes, soda_word, 0);
				tr_write_int ( (txDir)?STXSLDA:SRXSLDA, (txDir)?SDs:lanes, segSize, 0);
				tr_write_int ( (txDir)?STXSPDA:SRXSPDA, lanes, startSeqAddr, 0);
				tr_write_int ( (txDir)?STXSADA:SRXSADA, (txDir)?SDs:lanes, (txDir)?tx_attr_word:rx_attr_word, 0);
				segmentLine1++ ;
			}
			if ( getenv("DCV_HSIO_SHOW_DEBUG_DATA") )
				showSegRegs(txDir, segmentLine1, hsioSeq->loadAddress );
			if ( txDir ) {tx_freq = hsioSeq->frequency ; got_tx_seq = true ; }
			else { rx_freq = hsioSeq->frequency ; got_rx_seq = true ; }
			hsioFrequency = hsioSeq->frequency ;
		}
		if ( setFreq == true ) { //for bypassing repeated bitlock and sync segments, need to stay with same clock
			if ( got_tx_seq && got_rx_seq ){ //Lapis are halted for replicate/decimate programming, setFreq to be called last
				if ( false == Freq.setDualFreq(tx_m_pg, tx_freq, rx_m_pg, rx_freq) ) {
					printf("\nsetDualFreq returned false - bailing out may need to Tester->Control->Restart\n");
					status = false ;
				}
			}
			else { 
				if ( false == Freq.setFreq(lanes, hsioFrequency) ){
					printf("\nsetFreq returned false - bailing out, may need to Tester->Control->Restart\n");
					status = false ;
				}
			}
		}
	}
	else status = false ;
	DiagPatternParser::kill();
	return status ;
}

bool 
HsioDcvPattern::pollLaLoReady(EV_Pgid pins, uInt mask)
{
		uInt val, i = 0 ;
		HsioPinGroupFilter filtBySD(pins, 4); //2 per board
		evPinIterator SdIter(filtBySD.DlogGroup());
		SdIter.Start();
		for (EV_Pgid sd = SdIter.Next(); !SdIter.Done(); sd = SdIter.Next()) {
			while ( i++ < 1000 ) {
				if ( mask & ( val = tr_read_int(TPA_0, SCPUCSR, sd, 0 ) ) ) break ;
				else i++ ;
				EVt_delay(1.0e-6,"",__FILE__,__LINE__); 
			}
			if ( i >= 1000 ) {
				printf(" mask 0x%0x val 0x%x\n", mask, val ) ;
				return false ;
			}
		}
		return true ;
}
void
HsioDcvPattern::forceStartBist(EV_Pgid pins1, EV_Pgid pins2)
{

			//-------------------------------------------------------------------------
			// SD to Lapis TX BIST - don't insert errors, should pass
			//-------------------------------------------------------------------------
		
				// ... After you get clocks going...

			// $display("\n%m: Testing SD to Lapis TX BIST");
			
			// Define unique seed values on all TX channels
			// `SET_PINLIST(TX_CH0);
			// `WR(`HSIO_SD_TXBST_CTRL, 1		<< `SD_TX_BIST_SEED_WE |
			//						 10'h123 << `SD_TX_BIST_SEED_LO);
			tr_write_int(STXBSTCTL, pins1, (0x1 << 10 ) | 123,0);
			//`WR(`HSIO_LANE_CDM_BIST, 1		<< 10 |
			//						 10'h123 << 0);
			tr_write_int(LNCDMBIST, pins1, (0x1 << 10 ) | 123,0);

			//`SET_PINLIST(TX_CH1);
			//`WR(`HSIO_SD_TXBST_CTRL, 1		<< `SD_TX_BIST_SEED_WE |
			//						 10'h456 << `SD_TX_BIST_SEED_LO);
			tr_write_int(STXBSTCTL, pins2, (0x1 << 10 ) | 456,0);
			// `WR(`HSIO_LANE_CDM_BIST, 1		<< 10 |
			//							 10'h456 << 0);
			tr_write_int(LNCDMBIST, pins2, (0x1 << 10 ) | 456,0);
			
			
			// `SET_PINLIST(TX_CH2);
			// `WR(`HSIO_SD_TXBST_CTRL, 1		<< `SD_TX_BIST_SEED_WE |
			//						 10'h789 << `SD_TX_BIST_SEED_LO);
			// `WR(`HSIO_LANE_CDM_BIST, 1		<< 10 |
										// 10'h789 << 0);
			
			
			// `SET_PINLIST(TX_CH3);
			// `WR(`HSIO_SD_TXBST_CTRL, 1		<< `SD_TX_BIST_SEED_WE |
			//						 10'habc << `SD_TX_BIST_SEED_LO);
			// `WR(`HSIO_LANE_CDM_BIST, 1		<< 10 |
			//							 10'habc << 0);
			

			// Enable TX BIST
			//`SET_PINLIST(ALL_TX_CHANS);
			EV_Pgid AllPins(dcvGetPinList());

			//`WR(`HSIO_SD_TXBST_CTRL, 1 << `SD_TX_BIST_GEN_WE |
			//						 1 << `SD_TX_BIST_GEN);
			tr_write_int(STXBSTCTL, AllPins, (0x3 << 11 ) ,0);
			//`WR(`HSIO_LANE_CDM_BIST, 1		<< 14 |
			//							3'b010 << 11);
			//use SD genrator as bist source to Lapis 0xa<<11 gets Lapis to receive bist from SD 
			tr_write_int(LNCDMBIST, AllPins, (0xa << 11 ) ,0);

			// Poll that writes to Lapis are finished SCPUCSR
			// `POLL_FOR_BIT(`HSIO_SD_CPU_CSR,
			// `SD_LALO_RD_RDY,
			// 1,
						 // "Checking that all Lapis writes have finished");
			pollLaLoReady(AllPins, 0x100 ); //??? have to make sure each channel is polled for...
			
			// Start TX BIST
			// $display("%m: Starting SD to Lapis TX BIST");
			// `WR(`HSIO_SD_TXBST_CTRL, 1 << `SD_TX_BIST_START_WE |
			//						 1 << `SD_TX_BIST_START);
			tr_write_int(STXBSTCTL, AllPins, (0x3 << 13 ) ,0);
			
			// #2000;	 // Give some time for bist to run
			EVt_delay(10.0e-3,"",__FILE__,__LINE__); 

			// Stop TX Bist
			// `WR(`HSIO_LANE_CDM_BIST, 1		<< 14 |
			//							 3'b000 << 11);
			tr_write_int(LNCDMBIST, AllPins, (0x8 << 11 ) ,0);
			
			// Poll that writes to Lapis are finished
			// `POLL_FOR_BIT(`HSIO_SD_CPU_CSR,
			//				`SD_LAPIS_BUSY,
			//				0,
			//				"Checking that Lapis IFC is not busy");
			pollLaLoReady(AllPins, 0x40 ); //??? have to make sure each channel is polled for...

			// `WR(`HSIO_SD_TXBST_CTRL, 1 << `SD_TX_BIST_START_WE |
			//						 0 << `SD_TX_BIST_START);
			tr_write_int(STXBSTCTL, AllPins, (0x2 << 11 ) ,0);
#if 0
			// Check for any errors
			// $display("%m: Stopping SD to Lapis TX BIST and checking for errors");
			// `SET_PINLIST(TX_CH0);
			// `RD(`HSIO_LANE_CDM_BIST, rb_data);

			// if (rb_data[15] !== 1'b0) begin
			 // utils.ERROR;
			 // $display("%m: CH0 TX CDM BIST Error, was %0d, exp 0", rb_data[15]);
			// end

			// `SET_PINLIST(TX_CH1);
			// `RD(`HSIO_LANE_CDM_BIST, rb_data);

			// if (rb_data[15] !== 1'b0) begin
			 // utils.ERROR;
			 //// $display("%m: CH1 TX CDM BIST Error, was %0d, exp 0", rb_data[15]);
			// end

			// `SET_PINLIST(TX_CH2);
			// `RD(`HSIO_LANE_CDM_BIST, rb_data);

			// if (rb_data[15] !== 1'b0) begin
			 // utils.ERROR;
			 // $display("%m: CH2 TX CDM BIST Error, was %0d, exp 0", rb_data[15]);
			// end

			// `SET_PINLIST(TX_CH3);
			// `RD(`HSIO_LANE_CDM_BIST, rb_data);

			// if (rb_data[15] !== 1'b0) begin
			 // utils.ERROR;
			 // $display("%m: CH3 TX CDM BIST Error, was %0d, exp 0", rb_data[15]);
			// end
#endif
}
