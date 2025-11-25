//
// Copyright (C) LTX 2004
//               ALL RIGHTS RESERVED
//
// Author: Jack Shafirovich
// Module: WaveformMem.h
// Created: Sep 30, 2004
// Description:
//
// History:
//    09-30-04  jshafiro  Initial version

#ifndef FX_CAPTURE_H
#define FX_CAPTURE_H

#include "FXWaveMem.h"

#define CAPTURE_SIZE (16*1024*1024)

// Non muxed version of capture memory
class CaptureMemory : public FxWaveformMemory
{
public:
    CaptureMemory ();

	MSD_STATUS DefineParallel ( const char * wavename, const EV_Pgid&, 
				    const unsigned int, boolean IsMuxUsed = false );
	MSD_STATUS DefineSerial   ( const char * wavename, const EV_Pgid&, 
				    const unsigned int, const unsigned short, 
				    const boolean, boolean IsMuxUsed = false );
	MSD_STATUS GetMuxMode(const char * wavename, int & MuxMode);
	MSD_STATUS SetMuxMode(const char * wavename, int MuxMode);

    MSD_STATUS Clear ( const char * wavename );


    MSD_STATUS EnhRead32 ( const char * wavename, EnhancedCaptureSetup * ecapSetup, 
			   const unsigned int offset, const unsigned int length, 
			   unsigned32* data, unsigned32* data2, 
			   const unsigned int dataLength );

    MSD_STATUS ReadMemSize ( const char * wavename, unsigned int offset, unsigned int length, 
                             unsigned int* memSize, unsigned int* totalBufferSize, 
                             unsigned int* memStartAddr, unsigned int* adjustedMemStartAddr);

    MSD_STATUS ReadStartAddr ( const char * wavename, unsigned int* startAddr);

    MSD_STATUS Enable ( const char * wavename, const unsigned int offset, const unsigned int length );

    MSD_STATUS Wait   ( const char * wavename, const double timeout, ev_multi_boolean &stopped);

    MSD_STATUS BurstReadOneBoard (unsigned int slot, unsigned int addr, unsigned int size, 
                                            unsigned16* data);

protected:
    MSD_STATUS LoadDirect ( const EV_Pgid&, const unsigned int,
                            const unsigned int, const unsigned short *  );
    MSD_STATUS ReadDirect ( const EV_Pgid&, const unsigned int,
                            const unsigned int, int32 * );

    MSD_STATUS BurstReadDirect ( const EV_Pgid& boards, const unsigned int address,
                                 const unsigned int size, int32 * data);

    MSD_STATUS Arm        ( FxWaveform *wave, const EV_Pgid&, const EV_Pgid&, const unsigned int,
                            const unsigned int, const unsigned int,
                            const unsigned int, const unsigned short,
                            const unsigned short, const unsigned short);
    // Use this version for all derivations except class CaptureMemoryHistogram
    MSD_STATUS Arm        ( const EV_Pgid& pins, FxWaveform * wave, int site)            { return MSD_ERROR; }
    MSD_STATUS Arm        (FxWaveform * wave)                                            { return MSD_ERROR; }
    MSD_STATUS Arm        (EnhancedCaptureSetup * encapptr, 
			   const int bidx, 
			   const unsigned int address, 
			   const unsigned int size,
			   const unsigned short width);

    MSD_STATUS InProgress ( ev_multi_boolean &status, EV_Pgid &board);

	const unsigned int MemoryMask () const;
	const unsigned int MemoryDepth () const;
};


// Dual Pin Mux mode version of CaptureMemory
class CaptureMemoryMux2 : public FxWaveformMemory
{
public:
    CaptureMemoryMux2 ();

	MSD_STATUS DefineParallel ( const char * wavename, const EV_Pgid&, 
				    const unsigned int );
	MSD_STATUS DefineSerial   ( const char * wavename, const EV_Pgid&, 
				    const unsigned int, const unsigned short, 
				    const boolean );
	MSD_STATUS DefineDual     ( const char * wavename, const EV_Pgid&, 
				    const EV_Pgid&, const unsigned int,
				    const unsigned short, const boolean );

    MSD_STATUS Clear ( const char * wavename );

    MSD_STATUS ReadMemSize ( const char * wavename, unsigned int offset, unsigned int length, 
                             unsigned int* memSize, unsigned int* totalBufferSize, 
                             unsigned int* memStartAddr, unsigned int* adjustedMemStartAddr);

    MSD_STATUS ReadStartAddr ( const char * wavename, unsigned int* startAddr);

    MSD_STATUS Enable ( const char * wavename, const unsigned int offset, const unsigned int length );
    MSD_STATUS BurstReadOneBoard (unsigned int slot, unsigned int addr, unsigned int size, 
                                            unsigned16* data);

protected:
    MSD_STATUS LoadDirect ( const EV_Pgid&, const unsigned int,
                            const unsigned int, const unsigned short *  );
    MSD_STATUS ReadDirect ( const EV_Pgid&, const unsigned int,
                            const unsigned int, int32 * );

    MSD_STATUS BurstReadDirect ( const EV_Pgid& boards, const unsigned int address,
                                 const unsigned int size, int32 * data);

    MSD_STATUS Arm        ( FxWaveform *wave, const EV_Pgid&, const EV_Pgid&, const unsigned int,
                            const unsigned int, const unsigned int,
                            const unsigned int, const unsigned short,
                            const unsigned short, const unsigned short);
    // Use this version for all derivations except class CaptureMemoryHistogram
    MSD_STATUS Arm        ( const EV_Pgid& pins, FxWaveform * wave, int site)            { return MSD_ERROR; }
    MSD_STATUS Arm        (EnhancedCaptureSetup * encapptr, 
			   const int bidx, 
			   const unsigned int address, 
			   const unsigned int size,
			   const unsigned short width)                    { return MSD_ERROR; }
    MSD_STATUS Arm        (FxWaveform * wave)                             { return MSD_ERROR; }

	const unsigned int MemoryMask () const;
	const unsigned int MemoryDepth () const;
};


// Quad Pin Mux mode version of CaptureMemory
class CaptureMemoryMux4 : public FxWaveformMemory
{
public:
    CaptureMemoryMux4 ();

	MSD_STATUS DefineParallel ( const char * wavename,
								const EV_Pgid&, const unsigned int );
	MSD_STATUS DefineSerial   ( const char * wavename,
								const EV_Pgid&, const unsigned int,
								const unsigned short, const boolean );
	MSD_STATUS DefineDual     ( const char * wavename,
								const EV_Pgid&, const EV_Pgid&, const unsigned int,
								const unsigned short, const boolean );

    MSD_STATUS Clear ( const char * wavename );
    
    MSD_STATUS ReadMemSize ( const char * wavename, unsigned int offset, unsigned int length, 
                             unsigned int* memSize, unsigned int* totalBufferSize, 
                             unsigned int* memStartAddr, unsigned int* adjustedMemStartAddr);

    MSD_STATUS ReadStartAddr ( const char * wavename, unsigned int* startAddr);

    MSD_STATUS Enable ( const char * wavename, const unsigned int offset, const unsigned int length );

    MSD_STATUS BurstReadOneBoard (unsigned int slot, unsigned int addr, unsigned int size, 
                                            unsigned16* data);

protected:

    MSD_STATUS LoadDirect ( const EV_Pgid&, const unsigned int,
                            const unsigned int, const unsigned short *  );
    MSD_STATUS ReadDirect ( const EV_Pgid&, const unsigned int,
                            const unsigned int, int32 * );

    MSD_STATUS BurstReadDirect ( const EV_Pgid& boards, const unsigned int address,
                                 const unsigned int size, int32 * data);

    MSD_STATUS Arm        ( FxWaveform *wave, const EV_Pgid&, const EV_Pgid&, const unsigned int,
                            const unsigned int, const unsigned int,
                            const unsigned int, const unsigned short,
                            const unsigned short, const unsigned short);
    // Use this version for all derivations except class CaptureMemoryHistogram
    MSD_STATUS Arm        ( const EV_Pgid& pins, FxWaveform * wave, int site)            { return MSD_ERROR; }
    MSD_STATUS Arm        (EnhancedCaptureSetup * encapptr, 
			   const int bidx, 
			   const unsigned int address, 
			   const unsigned int size,
			   const unsigned short width)                    { return MSD_ERROR; }
    MSD_STATUS Arm        (FxWaveform * wave)                             { return MSD_ERROR; }

	const unsigned int MemoryMask () const;
	const unsigned int MemoryDepth () const;
};


// Histogram Capture version of CaptureMemory
class CaptureMemoryHistogram : public FxWaveformMemory
{
public:
      CaptureMemoryHistogram ();

    MSD_STATUS Wait   ( FxWaveform * wfp, const double timeout, ev_multi_boolean & stopped);


    MSD_STATUS LoadDirect ( const EV_Pgid&, const unsigned int,
                            const unsigned int, const unsigned short *  );

    MSD_STATUS BurstReadOneBoard (unsigned int slot, unsigned int addr, unsigned int size, 
                                            unsigned16 * data);

protected:
    MSD_STATUS Arm        ( const EV_Pgid& pins, FxWaveform * wave, int site) { return MSD_OK; }
    MSD_STATUS Arm        (FxWaveform * wave);
    MSD_STATUS Arm        (EnhancedCaptureSetup * encapptr, 
			   const int bidx, 
			   const unsigned int address, 
			   const unsigned int size,
			   const unsigned short width)              { return MSD_ERROR; }



    const unsigned int MemoryMask () const;
    const unsigned int MemoryDepth () const;

    // Not used by this class
    MSD_STATUS ReadDirect ( const EV_Pgid&, const unsigned int,
                            const unsigned int, int32 * );
    MSD_STATUS Arm        ( FxWaveform *wave, const EV_Pgid&, const EV_Pgid&, const unsigned int,
                            const unsigned int, const unsigned int,
                            const unsigned int, const unsigned short,
                            const unsigned short, const unsigned short);
};

class CaptureMemoryDigRF3G : public FxWaveformMemory
{
 public:
    CaptureMemoryDigRF3G();
 protected:
    MSD_STATUS          Arm        (FxWaveform * wave);
    const unsigned int MemoryMask () const;
    const unsigned int MemoryDepth () const;
    MSD_STATUS VerifyPins(FxWaveform * wave);
    MSD_STATUS ResolveWaveFormCache(FxWaveform * wave);     // Re-defining virtual from base class
    // Pure virtuals from the base class that we won't be using
    inline MSD_STATUS LoadDirect(const EV_Pgid&, const unsigned int, const unsigned int, const unsigned short *) { return MSD_OK; }
    inline MSD_STATUS ReadDirect(const EV_Pgid&, const unsigned int, const unsigned int, int32 *) { return MSD_OK; }
    inline MSD_STATUS Arm(FxWaveform *wave, const EV_Pgid&, const EV_Pgid&, const unsigned int, const unsigned int, const unsigned int, const unsigned int, const unsigned short, const unsigned short, const unsigned short) { return MSD_OK; }
    inline MSD_STATUS Arm(const EV_Pgid& pins, FxWaveform * wave, int site) { return MSD_OK; }
    inline MSD_STATUS Arm(EnhancedCaptureSetup * encapptr, const int bidx, const unsigned int address, const unsigned int size, const unsigned short width) { return MSD_OK; }
    virtual void CacheUpdateClear(FxWaveform * wave);

};

#define DIGRF3G_NUM_CACHE_PER_BD     (4)
#define DIGRF3G_LANES_PER_PEC        (4)
// return the DigRF3G lane base channel given a tester channel 
#define DIGRF_LANE_CH_FROM_TCH(c) ((((c) & FX1_512PIN_MASK) / DIGRF3G_LANES_PER_PEC) * DIGRF3G_LANES_PER_PEC)
// return the DigRF3G lane (0..127) given the tester channel
#define DIGRF_LANE_FROM_TCH(c) (((c) & FX1_512PIN_MASK) / DIGRF3G_LANES_PER_PEC)
// return the DifRF3G board lane index (0..3) given a tester channel
#define DIGRF_BD_LANE_FROM_TCH(c) (((c) / DIGRF3G_LANES_PER_PEC) % DIGRF3G_LANES_PER_PEC)
// return a DigRF3G lane given a Regcap header word (from LTX header)
#define LTX_BD_LANE_FROM_RC_HDR(c) ((c) & 0x3)
// return a DigRF3G payload size given a Regcap header word (from LTX header)
#define LTX_PAYLOAD_SZ_FROM_RC_HDR(c) (((c) & 0xfc) >> 2)
// return a DigRF3G payload size given a Regcap header word (from DigRF header)
#define DIGRF_PAYLOAD_SZ_FROM_RC_HDR(c) (((c) & 0xe000) >> 13)
// return a DigRF3G logical channel given a Regcap header word (from DigRF header)
#define DIGRF_LOGICAL_CH_FROM_RC_HDR(c) (((c) & 0x1e00) >> 9)
enum DigRF3GReadStatus
{
    DIGRF3G_RD_OK,
    DIGRF3G_RD_CAP_TOO_BIG,
    DIGRF3G_RD_INDEX_NOT_FOUND,
    DIGRF3G_RD_CACHE_NOT_FOUND,
    DIGRF3G_RD_NO_DATA_FOUND,
    DIGRF3G_RD_INVALID_IQ_PACKET
};

class DigRF3GCacheLookupEntry
{
 public:
    int          Index;
    int          Lane;
    int          LogicalChan;
    int          EntrySize;
    unsigned16 * Entry;
    DigRF3GCacheLookupEntry(void) { Index = Lane = LogicalChan = EntrySize = -1; Entry = NULL; }
    ~DigRF3GCacheLookupEntry() { }
};

class DigRF3GCacheLookup
{
 private:
    DigRF3GCacheLookupEntry * LookupTable;
    int                       LookupTablePtr;
    int                       TotalEntries;
    //int                      WordCounter[DIGRF3G_LANES_PER_PEC];
    //int                      MaxWordCount[DIGRF3G_LANES_PER_PEC];
    //int                      PacketCounter[DIGRF3G_LANES_PER_PEC];
    int                      MaxEntries;
    int                      IterLane;
    int                      IterLChanMask;
 public:
    DigRF3GCacheLookup(int num_entries);
    ~DigRF3GCacheLookup();

    boolean AddLookup(int index, int lane, int lchan, int size, unsigned16 * entry);  
    //Access functions
    int GetMaxEntries(void) { return MaxEntries; }
};


class DigRF3GBdCache
{
 private:
    FxWaveform         * Wave;                                      // Valid for the current read
    unsigned16         * PcRegCapBuffer[DIGRF3G_NUM_CACHE_PER_BD];  // Per cache regcap buffer
    DigRF3GCacheLookup * PcLookups[DIGRF3G_NUM_CACHE_PER_BD];       // Per cache lookup
    int                  PcRegCapSize[DIGRF3G_NUM_CACHE_PER_BD];    // Per cache regcap size
    int                  PlWordCount[DIGRF3G_LANES_PER_PEC];        // Per lane captured word count
    int                  PlHeaderCount[DIGRF3G_LANES_PER_PEC];      // Per lane captured header count
    unsigned16           PcLaneValid[DIGRF3G_NUM_CACHE_PER_BD];     // Per cache lane valid mask
    unsigned16           LaneValid;
    unsigned16           LaneArmed;
    int                  BdNum;
    int                  Site;
    int CacheUpdateRead(unsigned short lane_mask, DigRF3GReadStatus & final_status);
    int FindCacheSlot(void);
    boolean ParseCache(int idx, DigRF3GReadStatus & final_status);
    void GetPerLaneCounts(void);
 public:
    DigRF3GBdCache(int bd);
    ~DigRF3GBdCache();
    // Perform the actions that need to take place when a waveform is enabled, cleared.
    MSD_STATUS CacheUpdateEnable(unsigned short lane_mask);
    void CacheUpdateClear(unsigned short lane_mask);


    MSD_STATUS BurstReadOneBoard(unsigned int   slot, 
				 unsigned int   addr, 
				 unsigned int   size, 
				 unsigned16    * data
				 );
};

class DigRF3GReadCache
{
 private:
    DigRF3GBdCache * BdCache[CH_NUM_CARDS];
 protected:
    ///////////////////////////////////////////////////////
    // Protect against unexpected instances of this class
    DigRF3GReadCache(void);
    ~DigRF3GReadCache();
    DigRF3GReadCache(const DigRF3GReadCache &);
    DigRF3GReadCache & operator=(const DigRF3GReadCache &);
    ///////////////////////////////////////////////////////
 public:
    static DigRF3GReadCache * GetInstance(void);    // Global access to the single instance of this object
    // Perform the actions that need to take place when a waveform is enabled, cleared,
    // or when an adaptor borad is changed
    MSD_STATUS CacheUpdateEnable(unsigned short * ch_list, unsigned short list_sz);
    void CacheUpdateClear(unsigned short * ch_list, unsigned short list_sz);
};


#endif












