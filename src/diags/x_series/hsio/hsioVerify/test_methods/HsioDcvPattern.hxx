//
// HsioDcvPattern.hxx
// Ovi Chitayat
// Jan. 11, 10
//
// Pattern Wrappers
//

#ifndef DCV_HSIO_PATTERN
#define DCV_HSIO_PATTERN

#include "HsioDcvLibrary.hxx" //for pin filters
#include "HSIO_diagSequence.hxx"
#include "HSIO_diagPatternParser.hxx"

typedef enum { SRC_BRAM, SRC_SDRAM, SRC_PRBS, SRC_TOGGLE, SRC_0S, SRC_1S } DATA_SRC_SELECT ;
typedef enum { TX, RX_CMP, RX_ACQ } SD_RAM_USE ;
typedef enum { P7=0x4, P15, P23, P31 } PRBS_SEL ; //includes en bit...
typedef enum { TRCK_FREEZE=0x0, TRCK_LD_OFFSET=0x1, TRCK_SELF=0x2 } cdrTracking ;
typedef enum { MATCH_KEY0, MATCH_KEY1, MATCH_KEY2, MATCH_KEY3 } matchKey ;

typedef unsigned int uInt ;

class HsioDcvPattern
{
public:
	HsioDcvPattern( bool setFreq = true );
    ~HsioDcvPattern(void);
	bool dcvPatLaunch(bool block, uInt timeoutInMilliseconds, bool debugOutput = false, bool applyStartAddr=false, int startAdr=10 );
	int dcvPatStop();
	bool dcvPatReload(const char* filename, bool useDcvSeqLoad = true );
	bool dcvPatLoad( const char* patternFileName, bool useDcvSeqLoad = true );
	void forceStartBist(EV_Pgid pins1, EV_Pgid pins2);//leaves wiggling in SD-Lapis bus
	bool dcvPatParseSeq( const char* filename );
	void getTxRxFreq(double& TxFreq, double&RxFreq ){TxFreq=tx_freq; RxFreq = rx_freq;};
	evPinIterator getRxLaneIter() { evPinIterator iter(rx_m_pg) ; return iter ; };
	evPinIterator getTxLaneIter() { evPinIterator iter(tx_m_pg) ; return iter ; };
	bool getDlogEn() { return dlogEn ; };
	bool getLaneStatus(int rxLane) { return rxLaneStatus[rxLane%MAX_HSIO_SYS_LANE_QTY] ; } ;
	bool displayData(bool outputDlogPlogInfo)
		{ return  displayData(rx_m_pg, tx_m_pg, outputDlogPlogInfo); } ;
	bool doneWaitForIdle();

private:
	bool				rxLaneStatus[MAX_HSIO_SYS_LANE_QTY] ;	//false == fail
	bool				setFreqAfterStop ; //by default stop resets the frequency to .5GHz.
	bool				dlogEn ;
	HsioSequence*		hsioSeq;
	HsioPatternSegment* hsioPatSeg, lastHsioPatSeg;
	HsioPatAttributes*	hsioPatAttr;
	HsioPattern*        hsioPattern;
	HsioPatternRow*     hsioRow;
	unsigned int		SD0LaneControlMask, SD1LaneControlMask ;
	unsigned int		Lap0SigDetMaskIn, Lap1SigDetMaskIn ;
	unsigned char*		blockRamDataPtr;
	unsigned int 		RxLaneFlexArray[65]; //8 instruments time 8 lanes + lane count
	unsigned int 		TxLaneFlexArray[65];
	bool 				got_tx_seq, got_rx_seq ;
	EV_Pgid 			tx_m_pg, rx_m_pg, m_pg;
	double 				tx_freq, rx_freq;
	bool 				primeFromSdram ;

	bool checkSdramBusy(EV_Pgid SDs);
	void showSegRegs(bool txDir, int segmentLines, int loadAddress);
	bool displayData(EV_Pgid rx, EV_Pgid tx, bool debugInfo);
	void dataInit();
	void setMatch(uInt match, EV_Pgid lanes );
	void setSync(EV_Pgid lanes, HsioSequence* hsioSeq);
	void initSSmemory(EV_Pgid lanes, bool txDir);
	void setSS(EV_Pgid lanes, bool txDir, HsioPatAttributes::Sel attr, uInt & attr_word);
	void clearLaneControlMasks(){SD0LaneControlMask=0;SD1LaneControlMask=0;};
	void setLaneControlMasks(bool txDir, int* lanes, int laneCount);
	bool decimateReplicateRate(EV_Pgid lanes, bool txDir, int rate);
	void initIndecies(EV_Pgid lanes, bool txDir, unsigned int loadAddress );
	EV_Pgid getSeqLanes(bool txDir, int* lanes, int laneCount );
	bool pollLaLoReady(EV_Pgid pins, uInt mask);
	bool waitForPrime();
	void primeChannels();
};

#endif // DCV_HSIO_PATTERN
