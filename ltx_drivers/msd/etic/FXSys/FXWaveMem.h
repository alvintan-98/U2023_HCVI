//
// Copyright (C) LTX 2004
//               ALL RIGHTS RESERVED
//
// Author: Jack Shafirovich
// Module: WaveformMem.h
// Created: Mar 30, 2004
// Description:
//
// History:
//    09-26-04  jshafiro  Initial version

#ifndef FX_WAVEMEM_H
#define FX_WAVEMEM_H

#include <EVm_Include.h>
#include <RunTimeData.hxx>
#include "FXWaveMemManager.h"

#define MSB_FIRST TRUE
#define LSB_FIRST FALSE
     
// Mode constants
enum
{
	FXWAVE_SERIAL_LSB	= 0x0001,
	FXWAVE_SERIAL_MSB	= 0x0002,
	FXWAVE_SERIAL		= (FXWAVE_SERIAL_LSB | FXWAVE_SERIAL_MSB),
	FXWAVE_DUAL		= 0x0004,
	FXWAVE_PARALLEL		= 0x0008,
	FXWAVE_DATATYPE		= (FXWAVE_SERIAL | FXWAVE_DUAL | FXWAVE_PARALLEL),
	FXWAVE_SEND		= 0x0010,
	FXWAVE_CAPTURE		= 0x0020,
	FXWAVE_HISTOGRAM        = 0X0040,
	FXWAVE_DIGRF3G          = 0x0080,
	FXWAVE_MEMTYPE		= (FXWAVE_SEND | FXWAVE_CAPTURE | FXWAVE_HISTOGRAM | FXWAVE_DIGRF3G),
	FXWAVE_SINGLE_PARA      = 0X0100,  // Single parallel histogram
	FXWAVE_MULTI_PARA       = 0X0200,  // Multiple (interleaved) parallel histograms
	FXWAVE_SINGLE_SERIAL    = 0X0400,  // Single serial histogram
	FXWAVE_MULTI_SERIAL     = 0X0800,  // Multiple serial (multiple serial streams or interleaved serial) histogram
	FXWAVE_HIST_DATATYPE    = (FXWAVE_SINGLE_PARA | FXWAVE_MULTI_PARA | FXWAVE_SINGLE_SERIAL | FXWAVE_MULTI_SERIAL),
	FXWAVE_32BIT_MODE      	= 0x1000,  // PinPgid has channels which is greater than 512.
	FXWAVE_BDCACHE_DIRTY    = 0x2000,
	FXWAVE_WAVECACHE_DIRTY  = 0x4000,
	FXWAVE_HW_FIX_SWONSZ    = 0x8000
};

#define BITTOBYTE(a) (((a)-1)/16+1)
#define BITTOWORD(a)  ((((a)-1) / 16) + 1)
#define BITTOLWORD(a) ((((a)-1) / 32) + 1)

extern boolean IsFx2Board(int board);
extern boolean IsHSBoard(int board);
extern boolean IsFx2Board32Ch(int board);

struct FxWaveformSiteSlotMap16 {
    int numSlots;
    int virtSlot[Num_MSD_PECs];
    int physSlot[Num_MSD_PECs];
    int mask; // to be used only if numSlots == 1
    bool naturalOrder;
    unsigned short bitMap[16];
    unsigned int slotOffset[16];
    unsigned int bitVSlot[16];
};

struct FxWaveformSlotMap16 {
    FxWaveformSiteSlotMap16 siteMap[ev_MaxSite + 1]; // ev_MaxSite + 1 as site index starts from 1.
};

//------
struct FxWaveformSerialRegSendSlotMap {
    bool present; // any serial send channels on this board?
    bool is_fx2; // 2 serial streams are allowed if it is FX2 board. Otherwise, only 1 stream is allowed
    unsigned int lower_stream1_channel_mask; // which ones of the 32 channels on the board are mapped to lower stream1
    unsigned int upper_stream1_channel_mask; // which ones of the 32 channels on the board are mapped to upper stream1
};

struct FxWaveformSerialRegSendSlotMapArray {
    FxWaveformSerialRegSendSlotMap serial_regsend_slot_map[Num_MSD_PECs]; /* totally 32 pin cards, one FX2 is counted as one pin card */
};

//------
struct FxWaveformSerialCaptureSlotMap {
    bool present; // any serial capture channels on this board?
    bool is_fx2; // 2 serial streams are allowed if it is FX2 board. Otherwise, only 1 stream is allowed
    unsigned int stream1_channel; // serial data from this channel(0-1023) is connected to stream 1; It's invalid when it is TR_NULL_PIN
    unsigned int stream2_channel; // serial data from this channel(0-1023) is connected to stream 2; It's invalid when it is TR_NULL_PIN
};

struct FxWaveformSerialCaptureSlotMapArray {
    FxWaveformSerialCaptureSlotMap serial_capture_slot_map[Num_MSD_PECs]; /* totally 32 pin cards, one FX2 is counted as one pin card */
};

//------

#define CH_NUM_CARDS (32)
#define CH_NUM_SITES (256)
#define CH_NUM_CHAN_PER_PEC      (16)
#define CH_NUM_FX2_CHAN_PER_PEC  (32)
#define CH_NUM_PATGEN_PER_PEC    ( 4)

#define MAX_FX1_CH_NUM           (512)
#define MAX_FX1_PATGEN           (MAX_FX1_CH_NUM / CH_NUM_PATGEN_PER_PEC)
#define MAX_FX2_CH_NUM           (1024)
#define MAX_FX2_PATGEN           (MAX_FX2_CH_NUM / CH_NUM_PATGEN_PER_PEC)

/*
 * CapSetupModes
 * A capture is categorized by one of the following modes.  Captures not requiring bit twizzling
 * (a per bit manipulation from capture memory to user memory) will be processed much faster than
 * those that do require this manipulation
 * C_SITE_PER_BD_SETUP       - All channels for each site are contained on a singel board
 * C_SITE_PER_BD_SET_SETUP   - All channels for each site are contained on a set of boards with each
 *                             site's set of boards being unique
 *                             This mode has 3 sub-modes that are dependent on user requirements.
 *                             C_SITE_PER_BD_SET_SETUP_16B16P - the capture can be performed in 16 bit mode 
 *                                                              and the dut width is <= 16 pins
 *                             C_SITE_PER_BD_SET_SETUP_16B32P - the capture can be performed in 16 bit mode 
 *                                                              but the dut width is > 16 pins
 *                             C_SITE_PER_BD_SET_SETUP_32B    - the capture requres 32 bit mode for dut 
 *                                                              widths > or < 16 pins
 * C_MULTI_SITE_PER_BD_SETUP - Similar to C_SITE_PER_BD_SETUP, but with each board containing one
 *                             or more sites
 * C_BIT_TWIZZLE_SETUP       - None of the above apply, what is left is the per bit manipulation method
 * C_NO_SETUP                - No setup type was derived.  The "old" capture method will be employed instead
 */
enum CapSetupModes
{
  C_SITE_PER_BD_SETUP,
  C_SITE_PER_BD_SET_SETUP_16B16P,
  C_SITE_PER_BD_SET_SETUP_16B32P,
  C_SITE_PER_BD_SET_SETUP_32B,
  C_MULTI_SITE_PER_BD_SETUP,
  C_BIT_TWIZZLE_SETUP,
  C_NO_SETUP
};

#define ENH_MAX_SITES_PER_BD (4)

/*
 * Fx2ChannelMapper
 * Map channels (obtained from a pinlist) to their required pmdp code and to their
 * board channel. Also, determine whether each PEC used for a capture needs to be
 * in 32 bit mode or not.
 */
class Fx2ChannelMapper
{
 public:
  Fx2ChannelMapper(void);
  ~ Fx2ChannelMapper();
  void Init(const EV_Pgid& pins, int MuxMode);      // Init for non-mux capture
 private:
  unsigned32 Bit32ModeReqMask;
  short * PmdpCode;
  short * CapChannel;
 public:
  boolean Bit32ModeRequired(int card);
  boolean Bit32ModeRequired(void)      { return (Bit32ModeReqMask != 0); }
  int GetPmdpCode(int chan)            { return (int)PmdpCode[chan];     }
  // data from "chan" is routed to "after pdmp channel" with PMDP setting
  int GetAfterPmdpChannel(int chan)       { return (int)((chan & 0xc) + (PmdpCode[chan] % 4) + ((PmdpCode[chan] >= 4) ? 16 : 0)); }
  // data from "after pmdp channel" is routed to "capture channel", with CapDatSel setting
  int GetCaptureChannel(int chan)      { return (int)CapChannel[chan];   }
};


/*
 * CapPerBoardSetup
 * At capture waveform definition time, an instance of this structure will be created for each board 
 * that is part of the capture.
 */
struct CapPerBoardSetup
{
  CapPerBoardSetup(void);
  ~CapPerBoardSetup();
  unsigned int   SerSel_0;                    // CapSerSel for 16 LSB on FX2 or the only CapSerSel on other card types
  unsigned int   SerSel_512;                  // CapSerSel for 16 MSB on FX2 if in 32 pin mode
  unsigned int   DatSel[CH_NUM_FX2_CHAN_PER_PEC];     // CapDatSel values, one for each capture channel
  int            NumDatSel;                   // The # of DatSel values used for this card (16 or 32)
  unsigned32     SiteChMask[CH_NUM_SITES+1];  // index by site contains a mask of bits for that site
  int            SiteLsbOfs[CH_NUM_SITES+1];  // index by site contains the shift value to put data at lsb
  unsigned int   SiteList[ENH_MAX_SITES_PER_BD+1]; // A list of sites on this board
  int            SiteListSz;                       // # of elements in Site List
  boolean        BdUsed;                      // Is this card used by this waveform?
  boolean        DataShifted;                 // Is the data for this board the upper 16 bits of a 32 bit capture?
                                              // (or any capture > 16 bits)
  unsigned16     CapBitUsed0;
  unsigned16     CapBitUsed512;
  
  void FixupDatSel(void);
};

class FxWaveformMemory;
class FxWaveform;

/*
 * EnhancedCaptureSetup
 * An EnhancedCaptureSetup will be created for each capture waveform defined. After creation, the CapSetupMode
 * will contain a value that deefines the type of capture setup that was made.  If C_NO_SETUP then no
 * determination of capture type was made and the old capture setup method will be employed.
 */
class EnhancedCaptureSetup
{
 public:
    EnhancedCaptureSetup(const FxWaveformMemory & caller, 
			 const FxWaveform * wave,
			 const EV_Pgid& pins, 
			 const int MuxMode, 
			 const unsigned int capsize);
  ~EnhancedCaptureSetup();
 protected:
  boolean SitePerBoardSetup(const EV_Pgid& pins, unsigned int capsize);
  boolean SitePerBoardSetSetup32PinMode(const EV_Pgid& pins, Fx2ChannelMapper & cmap);
  boolean SitePerBoardSetSetup16Bit32Pin(const EV_Pgid& pins, Fx2ChannelMapper & cmap);
  boolean SitePerBoardSetSetup16Bit16Pin(const EV_Pgid& pins, Fx2ChannelMapper & cmap);
  boolean SitePerBoardSetSetup(const EV_Pgid& pins, unsigned int capsize);
  boolean MultiSitePerBoardSetup(const EV_Pgid& pins, unsigned int capsize);
 private:
  const FxWaveform * Wave;
  CapSetupModes    CapSetupMode;                // Tells the read function what capture mode was used
  CapPerBoardSetup BdSetup[CH_NUM_CARDS];       // Pointer to array of CapPerBoardSetup structs
  int              NumSites;                    // Total Number of sites (may move to FxMuxCaptureDef *)
  boolean          Is32PinCaptureMode;          // True if PECS must be in 32 pin capture mode
  unsigned int     BdList[CH_NUM_CARDS];        // List of all boards used in this capture
  int              NumBds;                      // Number of boards used in this capture
  unsigned int     SiteBdList[CH_NUM_SITES+1][CH_NUM_CARDS];  // A list of boards used by each site
  int              SiteNumBds[CH_NUM_SITES+1];  // Number of boards used on each site
  int              CapMemBase[CH_NUM_CARDS];    // Capture Memory Base address for each board
  int              CapMemWordSz[CH_NUM_CARDS];  // Capture element size for each board
  int              SiteBdLoc[CH_NUM_SITES+1];   // Specifies the Bd each site resides on (for multi-site/bd)
  int              CapStartAddr;                // Capture memory start address for this capture
  int              SapSize;                     // Size of this capture
  int              CapWidth;                    // Width of the capture in bits
  MSD_STATUS       DefStatus;                   // Definition status.  Was a valid definition found?
  const FxWaveformMemory & Caller;              // The caller's instance
 public:
  CapSetupModes          GetCapSetupMode(void)             { return CapSetupMode;                 }
  unsigned int           GetNumSites(void)                 { return NumSites;                     }
  boolean                GetIs32PinCaptureMode(void)       {  return Is32PinCaptureMode;          }
  MSD_STATUS             GetDefStatus(void)                { return DefStatus;                    }
  unsigned int         * GetBdList(void)                   { return BdList;                       }
  int                    GetNumBoards(void)                { return NumBds;                       }
  unsigned int           GetNumSitesOnBd(int bd)           { return BdSetup[bd].SiteListSz;       }
  unsigned32             GetSiteChanMask(int bd, int site) { return BdSetup[bd].SiteChMask[site]; }
  int                    GetSiteLsbOfs(int bd, int site)   { return BdSetup[bd].SiteLsbOfs[site]; }
  int                    GetSiteNumBds(int site)           { return SiteNumBds[site];             }
  const FxWaveform      * GetWaveForm(void)                  { return Wave;                       }
  boolean                GetIsDataShifted(int bd)          { return BdSetup[bd].DataShifted;      }
  const CapPerBoardSetup & GetPerBdSetup(int idx);
  unsigned int         * GetSiteList(int idx);
  unsigned int         * GetSiteBdList(int idx);
};

struct EnhancedCaptureBdDef
{
  int bdnum;
  boolean Is32PinCaptureMode;
  unsigned16 * data;

  EnhancedCaptureBdDef(void) {
    bdnum              = -1;
    Is32PinCaptureMode = false;
    data               = NULL;
  }
  ~EnhancedCaptureBdDef() {
    if(NULL != data) delete [] data;
  }
};

struct MuxPinDefInfo
{
  int             SrcElementOffset;    // Word offset within an element for bit of interest
  unsigned int    SrcMask;             // Bit mask for bit in regcap memory
  int             CapMemOffset;        // Offset of each board in read back regcap buffer, in terms of 16 bits per location
  int             DstElementOffset16;  // Word offset within an element for bit of interest  (16 bit read)
  int             DstElementOffset32;  // Word offset within an element for bit of interest  (32 bit read)
  unsigned short  DstMask16;           // Bitmask for bit in destination array               (16 bit read)
  unsigned int    DstMask32;           // Bitmask for bit in destination array               (32 bit read
  int             DstSite;             // The site of this pin
  int             Channel;             // channel number, 0 - 1023, of this pin
};



// FX2 compatible macros
// FX1_512PIN_MASK found in tester_config.h
// returns a base chan # (0..511) given an extended channel # (0..1023)
#define PEC_BASE_CHAN(c) ((c) & FX1_512PIN_MASK)
// returns a pec index given a tester channel (pec board index 0..31)
#define PEC_IDX_FROM_CHAN(c) (((c) & FX1_512PIN_MASK) / CH_NUM_CHAN_PER_PEC)
// returns the PECs base tester channel given a tester channel (0, 16, 32, 48...)
#define PEC_BASE_FROM_CHAN(c) ((((c) & FX1_512PIN_MASK) / CH_NUM_CHAN_PER_PEC) * CH_NUM_CHAN_PER_PEC)
// returns PEC Base (0, 16, 32, 48...) given a PEC index
#define PEC_BASE_FROM_IDX(i)  ((i) * CH_NUM_CHAN_PER_PEC)
// return a board channel index (0..31) given a tester channel
#define CHIDX_FROM_TCH(c) (((c) % CH_NUM_CHAN_PER_PEC) + (((c) >= 512) ? 16 : 0))
// return the PatGen idx (0..127) given a tester channel
#define PGIDX_FROM_TCH(c) ((((c) >= 512) ? ((c) - 512) : (c)) / CH_NUM_PATGEN_PER_PEC)


// Defines the steering of data bits between capture memory and user array in 
// dual or quad mux mode.  Data steering is done by a different method in
// non-mux mode.
class FxMuxCaptureDef
{
 public:
  FxMuxCaptureDef(void);
  ~FxMuxCaptureDef(void);
  MSD_STATUS Init(const FxWaveformMemory & caller, const EV_Pgid& pins, const unsigned int length, int muxmode);  // Init for parallel
  MSD_STATUS Init(const FxWaveformMemory & caller, const EV_Pgid& pins, const unsigned int length, const unsigned short width, const boolean msb, int muxmode);  // Init for serial

 private:
  boolean          IsParallel;
  boolean          Is32PinCaptureMode;
  int              NumberOfBoards;      // The number of boards in the capture memory array
  unsigned short   ListOfBoards[CH_NUM_CARDS];
  EV_Pgid          ListOfPins;
  int              MuxMode;
  int              CaptureSize;         // Capture memory size for one board
  int              DstSize;             // Destination memory size for one site
  int              DstSize32;           // Destination memory size for one site using the 32-bit read interface
  int              NumberOfChannels;    // In parallel mode
  int              CaptureWidth;        // In serial mode;
  int              SrcElementSz;        // # 16 bit values to make up one element of capture memory
  int              DstElementSz;        // # 16 bit values to make up one element of user array
  unsigned short * CD_Array;            // Capture data array pointer
  int              CDSize;
  unsigned short * UD_Array;            // User data array pointer (points to cadence user array)
  int              UDSize;
  MuxPinDefInfo  * PerPinInfo;

 public:
  boolean          GetIsParallel(void)        { return IsParallel;       }
  boolean          GetIs32PinCaptureMode(void) {  return Is32PinCaptureMode; }
  int              GetNumberOfBoards(void)    { return NumberOfBoards;   }
  unsigned short * GetListOfBoards(void)      { return ListOfBoards;     }
  EV_Pgid          GetListOfPins(void)        { return ListOfPins;       }
  int              GetMuxMode(void)           { return MuxMode;          }
  int              GetCaptureSize(void)       { return CaptureSize;      }
  int              GetDstSize(void)           { return DstSize;          }
  int              GetDstSize32(void)         { return DstSize32;        }
  int              GetNumberOfChannels(void)  { return NumberOfChannels; }
  int              GetCaptureWidth(void)      { return CaptureWidth;     }
  int              GetSrcElementSz(void)      { return SrcElementSz;     }
  int              GetDstElementSz(void)      { return DstElementSz;     }
  unsigned short * GetCD_Array(void)          { return CD_Array;         }
  int              GetCDSize(void)            { return CDSize;           }
  unsigned short * GetUD_Array(void)          { return UD_Array;         }
  int              GetUDSize(void)            { return UDSize;           }
  MuxPinDefInfo *  GetPerPinInfo(void)        { return PerPinInfo;       }
  void             SetMuxMode(int mode)       { MuxMode = mode;          }
};

class FxHistogramDef
{
 public:
  // Parallel version
  FxHistogramDef(
		 const EV_Pgid pgid, 
		 unsigned int  conversions,
		 unsigned int  numconverters, 
		 boolean       is2comp, 
		 short       * table, 
		 unsigned int  tsize
		 );
  // Serial version
  FxHistogramDef(
		 const EV_Pgid pgid, 
		 unsigned int  numadcbits,
		 unsigned int  conversions, 
		 unsigned int  numconverters,
		 boolean       is2comp,
		 boolean       msb
		 );     
  ~FxHistogramDef();

 private:
  const EV_Pgid  Pgid;
  unsigned int   NumPins;
  unsigned int   NumADCBits;      // Width of one adc
  unsigned int   NumConversions;
  unsigned int   NumConverters;   // Default is 1
  unsigned int   ParWords;        // Number of parallel words for 1 adc conversion (max 4)
  boolean        Is2Comp;
  boolean        IsParallel;
  short        * WeightTable;
  int            WTSize;
  boolean        IsMsb;
  boolean        IsInterleavedSerial;
  int            PeCardSite[CH_NUM_CARDS];
  int            SitePinCount[CH_NUM_SITES];
  int            HistSiteCard[CH_NUM_SITES];
  int          * SiteADCMap[CH_NUM_SITES];
  int          * PECChanMap[CH_NUM_CARDS];
  // For concurrent serial adcs.  We need a per PEC map beteen site/adc and adc 
  // offset on the card. A maximum of 8 streams are allowed on a PEC
  int            SiteADCOfsMap[CH_NUM_CARDS][CH_NUM_SITES][8];
  MSD_STATUS     DefStatus;
  void InitArrays(boolean IsParallel);
  int * GetNewADCChans(int NumPins);
  int * GetNewPECChans(void);
 public:
  // Accessor functions
  unsigned int GetNumADCBits(void)      { return NumADCBits;               }
  unsigned int GetNumConversions(void)  { return NumConversions;           }
  unsigned int GetNumConverters(void)   { return NumConverters;            }
  unsigned int GetNumParWords(void)     { return ParWords;                 }
  boolean GetIs2Comp(void)              { return (true == Is2Comp);        }
  boolean GetIsParallel(void)           { return (true == IsParallel);     }
  short * GetWeightTable(void)          { return WeightTable;              }
  int GetWTSize(void)                   { return WTSize;                   }
  boolean GetIsMsb(void)                { return (true == IsMsb);          }
  MSD_STATUS GetStatus(void)            { return DefStatus;                }
  int * GetSiteADCMap(int site)         { return SiteADCMap[site];         }
  int * GetPECChanMap(int card)         { return PECChanMap[card];         }
  int GetSerialCardChans(int card)      { return PeCardSite[card];         }
  int GetSitePinCount(int site)         { return SitePinCount[site];       }
  int GetCardOfHistogramSite(int site)  { return HistSiteCard[site];       }
  boolean GetIsInterleavedSerial(void)  { return IsInterleavedSerial;      }
};

class FxHistogramReadCache
{
 public:
    FxHistogramReadCache(int numADCBits, int numADC, FxHistogramDef * hdef);   // Parallel Mode Constructor
    FxHistogramReadCache(int numADCBits, FxHistogramDef * hdef);               // Serial Mode Constructor
    ~FxHistogramReadCache();
 private:
    FxHistogramDef * HistDef;
    int NumADCBits;
    int NumADC;
    int StoreSize;      // Memory for 1 adc (1 << NumADCBits)
    boolean IsParallel;
    unsigned int * CacheMem[CH_NUM_CARDS];
    int CacheSize[CH_NUM_CARDS];
    boolean CacheSet[CH_NUM_CARDS];
 public:
    void Clear(void);
    void    CacheIsSet(int card)   { CacheSet[card] = true;  }
    boolean IsCacheSet(int card)   { return CacheSet[card];  }
    int     GetCacheSize(int card) { return CacheSize[card]; }
};

// In order to implement waveform updates after an adaptorboard change it is necessary
// to have access to all parameters used in the original define available to the waveform
// after the define statement has returned.
//
// The following structs are the representation of those parameters.  There is one struct
// per waveform type, RegSend, Capture (non-mux), Capture2xMux, Capture4xMux, Histogram,
// and DigRF3g. All param structs will be grouped together in a union for simplicity.
struct DigRF3G_Params
{
 public:
    unsigned short   chan_list[CH_NUM_SITES];    // The list of channels derived from Pgid
    unsigned short   site_list[CH_NUM_SITES];    // The sites associated with channels from chan list
    unsigned short     chlist_size;              // The size of the channel list
    unsigned short   * lchan_list;               // Logical channel list
    unsigned short     lchan_sz;                 // Size of channel list
    unsigned short     lchan_mask;               // Logical channel mask
    unsigned int      max_frames;               // Maximum # of frames to capture
    unsigned int      max_payload;              // Maximum payload size to expect
    unsigned short     iq_width;                 // Width (in bits) of I & Q data
    unsigned short     payload_sz;               // Payload size for payload profile
    unsigned short     mux_mode;                 // Mux mode, x1, x2, or x4
};

union FxWaveformParams
{
 public:
    DigRF3G_Params DigRF3g;
};

class FxWaveform
{
public:
	FxWaveform();
	~FxWaveform() { Unload (); }

	FxWaveform (FxWaveform&);

	MSD_STATUS Define (const char *, const EV_Pgid&, const unsigned short mode, const unsigned short width, const unsigned int length);

	MSD_STATUS Emulate (const ev_multi_int32 *, const unsigned int offset = 0, const unsigned int length = 0);

	const unsigned short  GetWidth	    () const { return width; }
	const unsigned short  GetMode		() const { return mode; }
        const unsigned int   GetSize	() const;
	const unsigned int   GetLength	    () const { return length; }
	const unsigned int   GetAddress    () const { return start; }
	void SetAddress (const unsigned int address) { start = address; }
	const EV_Pgid	      GetPins		() const { return pgid; }
        const unsigned short  GetVectorSize () const;

    void       SetMode (int wave_mode) { mode |= wave_mode; }
    void       ClrMode (int wave_mode) { mode &= ~wave_mode; }
    MSD_STATUS ResolveBoardCache ();

	const char      * GetName(void) const               { return name; };
	const int         GetMuxMode(void)                  { return (MuxCaptureDef) ? MuxCaptureDef->GetMuxMode()  : 1;  }
	void              SetMuxMode(int mMode)             { if(MuxCaptureDef) MuxCaptureDef->SetMuxMode(mMode);         }
	FxMuxCaptureDef * GetMuxCaptureDef(void)            { return MuxCaptureDef;   }
	FxHistogramDef  * GetHistogramDef(void)             { return HistogramDef;    }
	FxHistogramReadCache * GetHistogramRCache(void)     { return HistogramRCache; }
    EnhancedCaptureSetup * GetEnhCapSetup(void)             { return EnhCapSetup;     }
    Fx2ChannelMapper * GetFx2ChannelMapper(void)            { return FX2ChanMap;      }
    FxWaveformParams * GetFxWaveParams(void)                { return FxWaveParams;    }
    void SetMuxCaptureDef(FxMuxCaptureDef *ptr)             { if (MuxCaptureDef   != NULL) delete MuxCaptureDef;   MuxCaptureDef   = ptr; }
    void SetHistogramDef(FxHistogramDef * ptr)              { if (HistogramDef    != NULL) delete HistogramDef;    HistogramDef    = ptr; }
    void SetHistogramRCache(FxHistogramReadCache * ptr)     { if (HistogramRCache != NULL) delete HistogramRCache; HistogramRCache = ptr; }
    void SetEnhCapSetup(EnhancedCaptureSetup * ptr)         { if (EnhCapSetup     != NULL) delete EnhCapSetup;     EnhCapSetup     = ptr; }
    void SetFx2ChannelMapper(Fx2ChannelMapper * ptr)        { if (FX2ChanMap      != NULL) delete FX2ChanMap;      FX2ChanMap      = ptr; }
    void SetFxWaveParams(FxWaveformParams * ptr)            { if (FxWaveParams    != NULL) delete FxWaveParams;    FxWaveParams    = ptr; }

    const boolean IsWaveformCacheDirty(void) { return FXWAVE_WAVECACHE_DIRTY == (mode & FXWAVE_WAVECACHE_DIRTY); }

    const bool IsValid ( void ) const;

	const boolean operator == ( const FxWaveform& ) const;
	const boolean operator != ( const FxWaveform& cmp) const { return !operator == (cmp); }
    
    MSD_STATUS CreateSlotMap16();
    const FxWaveformSlotMap16* GetSlotMap16();


    MSD_STATUS InitSerialRegSendSlotMapArray();
    FxWaveformSerialRegSendSlotMapArray* GetSerialRegSendSlotMapArray();

    MSD_STATUS CreateSerialCaptureSlotMapArray();
    const FxWaveformSerialCaptureSlotMapArray* GetSerialCaptureSlotMapArray();

    static FxWaveform NIL;

    // Method for RunTime Cache BitMode (16-bit/32-bit mode)
    void UpdateRunTimeCache ();
    void ClearRunTimeCache ();

private:
    void Unload ();
    bool Check_HW_fix_of_switch_on_size ();

    char                 * name;
    unsigned int          start;
    unsigned int          length;
    unsigned short         width;
    unsigned short         mode;
    EV_Pgid                pgid, dpgid;
    ev_multi_int32       * data;
    FxWaveformSlotMap16  * slotMap16;
    FxWaveformSerialRegSendSlotMapArray  * serialRegSendSlotMap;
    FxWaveformSerialCaptureSlotMapArray  * serialCaptureSlotMap;
    FxMuxCaptureDef      * MuxCaptureDef;
    FxHistogramDef       * HistogramDef;
    FxHistogramReadCache * HistogramRCache;
    EnhancedCaptureSetup * EnhCapSetup;
    Fx2ChannelMapper     * FX2ChanMap;
    // Waveform parameters used when rebuilding the waveform cache after a loadboard change
    FxWaveformParams     * FxWaveParams; 

    // FX2 16-bit/32-bit mode of RegSend/Cap data members
    int16 NumOfBdForBitMode;                       // Number of boards that are used for regsend or capture.
    int16 RegSendCapBdArr        [MAX_CPM_BOARDS]; // This array contains the board number that is used for RegSend/Cap. The number starts from 0 to 31.
    bool  RegSendCap32BitModeArr [MAX_CPM_BOARDS]; // This array contains the 16-bit mode(false) or 32-bit mode(true) info that each board that are used for regsend/cap.
};

class FxWaveformMemory
{
public:
	FxWaveformMemory ();
	~FxWaveformMemory ();

	// Wavememory class object stores only the pointer to the wave object.
	// Do NOT alter wave object (except for emulation, if needed) after
	// supplying it to Define function.
	virtual MSD_STATUS Define ( FxWaveform * wavename );
	virtual MSD_STATUS ResolveWaveFormCache(FxWaveform * wave);
	// Free function returns pointer to waveform object, that was stored.
	// It is user respocibility to free and destroy this object.
	virtual FxWaveform * Free   ( const char * wavename );
	MSD_STATUS ClearAll ( void );

	MSD_STATUS Load   (       FxWaveform * wave, const unsigned int offset, const unsigned int length, 
				  const ev_multi_int32 *, const boolean longword, const boolean = FALSE );
	MSD_STATUS Enable (       FxWaveform * wave, const unsigned int offset, const unsigned int length, const unsigned short trigger);

    MSD_STATUS GetWaveformData (const char * wavename, unsigned short &mode,
                                EV_Pgid &pgid1, unsigned int &vectors,
                                unsigned short &width, unsigned int &address );

    static const EV_Pgid GetBaseBoards (const EV_Pgid &, bool loaded_site = false);
    static const EV_Pgid GetParallelRegSendBaseBoards (const EV_Pgid &);

    void SetBoardCacheDirty ();
    void SetWaveCacheDirty ();

    MSD_STATUS EnhRead32 ( const char * wavename, EnhancedCaptureSetup * ecapSetup, 
			   const unsigned int offset, const unsigned int length, 
			   unsigned32* data, unsigned32* data2, 
			   const unsigned int dataLength );

    MSD_STATUS Read32(const char * wavename, 
		      const unsigned int offset, 
		      const unsigned int length, 
		      unsigned32* data, 
		      const unsigned int dataLength, 
		      unsigned int* firstWordOffset,
		      int mux_mode);

protected:
	virtual void InitMemory ( void );

	virtual MSD_STATUS LoadDirect ( const EV_Pgid&, const unsigned int,
                                    const unsigned int, const unsigned short *  ) = 0;
	virtual MSD_STATUS ReadDirect ( const EV_Pgid&, const unsigned int,
                                    const unsigned int, int32 * ) = 0;

	virtual MSD_STATUS Arm        ( FxWaveform * wave, const EV_Pgid&, const EV_Pgid&, const unsigned int,
                                    const unsigned int, const unsigned int,
                                    const unsigned int, const unsigned short,
                                    const unsigned short, const unsigned short) = 0;
    // Only used in class CaptureMemoryHistogram
    virtual MSD_STATUS Arm        (const EV_Pgid& pins, FxWaveform * wave, int site) = 0;
    virtual MSD_STATUS Arm        (FxWaveform * wave) { return MSD_OK; }
    // Only used for captures which have defined an Enhanced Capture Object
    virtual MSD_STATUS Arm        (EnhancedCaptureSetup * encapptr, 
				   const int bidx, 
				   const unsigned int address, 
				   const unsigned int size,
				   const unsigned short width) = 0;

	virtual const unsigned int MemoryMask () const = 0;
	virtual const unsigned int MemoryDepth () const = 0;

	virtual FxWaveform * GetWaveform ( const char * );
	//virtual FxWaveform * GetWaveform ( const unsigned int );

    virtual FxWaveform * IteratorStart ( void );	// Gets the snapshot of memory usage and returns first allocated waveform
    virtual FxWaveform * IteratorNext  ( void );	// Returns next allocated waveform
    virtual void IteratorFree ( void );				// Deletes snapshot of the memory usage

    //    static const EV_Pgid GetBaseBoards (const EV_Pgid &);

    static unsigned int GetChannelSet (const EV_Pgid &, const EV_Pgid &);


    MSD_STATUS UnZipParallelData ( const EV_Pgid&, unsigned short *, const unsigned int, const unsigned int,
                           const EV_Pgid&, const ev_multi_int32 *, const bool longword = false);

    MSD_STATUS ExpandSerialData   ( const EV_Pgid&, unsigned short *, const unsigned int,
                              const unsigned short, const EV_Pgid&, const ev_multi_int32 *, const bool longword = false, const bool msb_first = false);

    MSD_STATUS ExpandSerialDataForFX2   ( const EV_Pgid&, unsigned short *, unsigned short *, const unsigned int,
					  const unsigned short, const EV_Pgid&, const ev_multi_int32 *,FxWaveformSerialRegSendSlotMap &,
                                          const bool longword = false, const bool msb_first = false);
    virtual void CacheUpdateClear(FxWaveform * wave) {}  // Do nothing unless this is a DifRF3g object

    virtual MSD_STATUS ReadMemSize ( const char * wavename, unsigned int offset, unsigned int length, 
				     unsigned int* memSize, unsigned int* totalBufferSize, 
				     unsigned int* memStartAddr, unsigned int* adjustedMemStartAddr){ return MSD_OK; }

    virtual MSD_STATUS BurstReadOneBoard (unsigned int slot, unsigned int addr, unsigned int size, 
					  unsigned16* data){ return MSD_OK; }


    MSD_STATUS SerialCaptureRead32(const char * wavename,
				   const unsigned int offset, 
				   const unsigned int length, 
				   unsigned32* data,  
				   const unsigned int dataLength,
				   unsigned int* firstWordOffset,
				   int mux_mode);
private:
	FxWaveMemManager * heap;
	typedef std::map<UTL::StringS, FxWaveform *> FxWaveformMap;

	FxWaveformMap seeker;
	FxWaveformMap::iterator _waveformItr; // iterate through FxWaveforms in "seeker"

	//StrBinTree<FxWaveform *, &FxWaveform::NIL> seeker;

	//PMMDump * iteratorScan;
	//unsigned int iteratorIndex;
	//unsigned int iteratorSize;
};

class DigRF3GEnableTracker
{
 private:
    boolean IsLaneEnabled[4 * CH_NUM_CARDS];
 protected:
    ///////////////////////////////////////////////////////
    // Protect against unexpected instances of this class
     DigRF3GEnableTracker(void);
     ~DigRF3GEnableTracker();
    DigRF3GEnableTracker(const DigRF3GEnableTracker &);
    DigRF3GEnableTracker & operator=(const DigRF3GEnableTracker &);
    ///////////////////////////////////////////////////////
 public:
    static DigRF3GEnableTracker * GetInstance(void);    // Global access to the single instance of this object
    boolean UpdateEnable(const FxWaveform * wave);
    void    UpdateClear(const EV_Pgid  & pgid);
    void    UpdateClear();
    
};


#endif




