#pragma once
// InstDpin96.h: interface for the CSCInstDpin96 class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_INSTDPIN96_H__5DCC4F9E_99FA_4DA7_82A8_7613ACE002D5__INCLUDED_)
#define AFX_INSTDPIN96_H__5DCC4F9E_99FA_4DA7_82A8_7613ACE002D5__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

//#define DPIN96_REV_B

#if defined(DPIN96_REV_B)
   const int NUM_WORDS_PER_VECT    = 6;
#else
   const int NUM_WORDS_PER_VECT    = 7;
   const int NUM_WORDS_PER_CAPTURE = 3;
#endif


#include "Instrument.h"
#include "wx/string.h"

class CSCRegisterMap;
class CSCDpin96RegCmd;
class CSCDPIN96CardImp;
class BuDPIN96CardImp;
class CSCDpin96Pins;

#define CHIP_TYPES      5
#define CHIP_TYPES_1	4
#define CHIP_TYPES_2	3

#define OMNI_ASICS      2

#define OMNI_IO_CHANNELS   48
#define UTIL_CHNLS         2
#define OMNI_CHANNELS      50

#define UTIL_CHNL_0     48
#define UTIL_CHNL_1     49


#define MCFPGA_ASICS 2
#define MCFPGA_CHANNELS 0

#define IC_ASICS     1
#define IC_CHANNELS     96

#define BIF_ASICS    1
#define BIF_CHANNELS 0

#define CHIPS OMNI_ASICS + MCFPGA_ASICS + IC_ASICS + BIF_ASICS

#define DRAM_3BIT_DATA_WIDTH  6
#define DRAM_4BIT_DATA_WIDTH  8

#if defined(DPIN96_REV_B)
#define DRAM_3BIT_FAIL_CAPTURE_WIDTH   2
#else
#define DRAM_3BIT_FAIL_CAPTURE_WIDTH   3
#endif


#define MC_STATE_CHK       1000

#define SRAM_3BIT_DATA_WIDTH  8

#if !defined( SRAM_SIZE )
#define SRAM_SIZE          2048 // 4 //
#endif

#define SRAM_BYTE_SIZE        SRAM_SIZE * SRAM_3BIT_DATA_WIDTH

#define URAM_SIZE          2048

#define HISTORY_RAM_SIZE      64


typedef struct
{
    unsigned int *puiRegMem;
    unsigned int *puiChnlRegMem;
} SLocalCache;

typedef struct
{
    unsigned char nChips;
    unsigned char nChannels;
} SChip;

#define RegInd CSCInstDpin96::SRegs

class CSCInstDpin96:public CSCInstrument
{
    DECLARE_DYNAMIC_CLASS(CSCInstDpin96)

  public:
    static int InstDpin96Count()
    {
        return m_iInstDpin96s;
    }

  private:
    static int m_iInstDpin96s;

  public:
    CSCInstDpin96();
    CSCInstDpin96(unsigned int uiBoardIndex, int iBoardInd, int iSlot);
    virtual ~ CSCInstDpin96();


    enum EPartNum
    {
        PART_NULL  = 0,
        PART_5450  = 5450,
        PART_7419  = 7419,
    };

	virtual const char* InstrumentTypeName(); 

    unsigned int GetPartNum(){return m_uiPartNum;};

    int GetPart7419Ver();

private:
    EPartNum m_uiPartNum;
    const char* m_pchInstName;

#ifdef STATUS_MAILBOX

// StatusMailbox
  public:
    virtual bool HasStatusMailbox();

    virtual bool getBusMasteringState();
    virtual void setBusMasteringState(bool bEnable);

    virtual void FaultNamesArr(const char **&pchFaultNames, int &iFaults);

    virtual void GenFault(int iFault);

  private:
    static const char *sm_chFaultNames[];
    bool m_bBusMasteringState;

////////////////////////////////////////////////////////////////////////////
#endif //STATUS_MAILBOX
	
  public:


    class ChannelReg {
      public:

        ChannelReg(unsigned int uiAddr, unsigned char ucVpin,
                   unsigned int uiData)
        : m_uiAddr(uiAddr), m_ucVpin(ucVpin), m_uiData(uiData)
        {
        };

      public:
        unsigned int m_uiAddr;
        unsigned char m_ucVpin;
        unsigned int m_uiData;
    };
    typedef std::list < ChannelReg > ChannelRegList;

    enum ESectionType
    {
        OMNI0 = 0,
        OMNI1 = 1,
        MCFPGA0 = 18,
        MCFPGA1 = 19,
        IC0 = 36,

        OMNI = 72,
        EMU = 73,               // lisa: keep it here in order to compile
        MCFPGA = 73,
        ANC = 74,               // lisa: keep it here in order to compile
        IC = 74,
        BIF = 75,
        BI = 75,
        ASICS = 76,
    };

    enum EChipType
    {
        ASIC_OMNI = 0x0,
        ASIC_IC = 0x1,
        ASIC_MCFPGA = 0x2,
        ASIC_BIF = 0x3,
        ASIC_ALL = 0x7,
    };

    enum ESectInd
    {
        SCT_OMNI0,
        SCT_OMNI1,
        SCT_OMNI,
        SCT_MCFPGA0,
        SCT_MCFPGA1,
        SCT_MCFPGA,
        SCT_IC0,
        SCT_IC,
        SCT_BI0,
        SCT_BI,
        SCT_ASICS,
    };

    bool IsOmniSect(int iSectInd)
    {
        return iSectInd <= SCT_OMNI;
    };

//{ Save - Restore BI Page reg

  public:

    void SavePageReg();
    void RestorePageReg();

    wxString SavedBiPage();
    wxString CurrentBiPage();

    void SaveBiPage();
    void RestoreBiPage();

  private:
    // BI_PAGE reg value being saved manualy 
    // by CSCBiPageDlg.
    unsigned int m_uiBiPageData;

    // BI_PAGE reg value saved automaticly 
    // before read/write transaction (except script rd/wr). 
    unsigned int m_uiBiPage;

//} 

  public:
    int Dpin96OrdinalIndex()
    {
        return m_iDpin96OrdinalInd;
    };

    // 
  private:
    int m_iDpin96OrdinalInd;

  public:
    void ChnlRegWrRealData(unsigned int &uiWrData, int iSectInd, int iRegInd);


    bool InitInstrument();

	virtual int RegIndex(const char *pchName);

	virtual wxString SectionName(int iSectInd);

	virtual int  FindSectInd(const char *chSectionName);

    virtual bool RegAddrByName(int iSecInd, char *psRegName, int &riRegInd,
                               unsigned int &ruiRegAddr);
    
	virtual unsigned int GetRegMaxValue(int iRegInd);
    
	virtual unsigned int GetRegSize(int iRegInd);

    virtual void MemRead(unsigned int& uiRdData, int iSectInd, int iRegInd, unsigned int uiOffset=0);

    virtual unsigned int MemWrite(unsigned int uiWrData, int iSectInd, int iRegInd, unsigned int uiOffset=0);

    virtual unsigned int ChnlRegRd(int iSectInd);

    virtual void ChnlRegWr(unsigned int uiData, int iSectInd);

    static const char *RegName(int iRegInd);
    static unsigned int RegAddress(int riRegInd);
    static unsigned int RegMask(int iRegInd);
    static unsigned int RegSize(int iRegInd);
    static unsigned char RegLsb(int iRegInd);

    virtual bool RegRdOnly(int iRegInd);
    static unsigned char RegSection(int iRegInd);
    static int FindRegInd(const char *pchName);
  
    virtual bool RegBitfield(int iRegInd);
    virtual unsigned int BitfieldData(unsigned int uiRegData, int iRegInd);

    bool RegChannel(int iRegInd);

    unsigned int RegLastData(int iSectInd, int iRegInd, unsigned int uiOffset,
                             unsigned char ucVpin);


    bool ScriptRead(CSCDpin96RegCmd * pCmd);
    bool ScriptWrite(CSCDpin96RegCmd * pCmd);

    virtual bool ScriptRL(CSCRegCommand * pCmd);

    virtual bool CmdWriteL(unsigned int uiAddr, unsigned int uiOffset,
                           unsigned int uiData);

    void LoadChannelReg(unsigned int iChannel, int iSectInd,
                        unsigned int iChnlRegInd);

    unsigned int ReadChnlMem(int iSectInd, int iRegInd, unsigned int uiOffset,
                             unsigned char ucVpin);

    unsigned int ReadChnlReg(int iSectInd, int iRegInd, unsigned char ucVpin);

    void BurstReadChnlMem(csc::UINT32 *&puiMemory, int iSectInd,
                          int iRegInd, unsigned int uiOffset,
                          unsigned int uiSize, unsigned char ucVpin = 0xFF);
    unsigned int WriteChnlMem(unsigned int uiWrData, int iSectInd,
                              int iRegInd, unsigned int uiOffset,
                              unsigned char ucVpin);
    unsigned int WriteChnlReg(unsigned int uiWrData, int iSectInd,
                              int iRegInd, unsigned char ucVpin);

    unsigned int ChnlRegInd(int iRegInd);

    void BrdRead(unsigned int &uiRdData, int iSectInd, int iRegInd,
                 unsigned int uiOffset, unsigned char ucVpin = 0xFF);
    unsigned int BrdWrite(unsigned int uiWrData, int iSectInd, int iRegInd,
                          unsigned int uiOffset = 0, unsigned char ucVpin =
                          0xFF);

    void BurstReadReg(csc::UINT32 *&puiBurstRdData, int iSectInd,
                      int iRegInd, unsigned int uiOffset,
                      unsigned int uiSize);
    void ReadReg(unsigned int &uiRdData, int iSectInd, int iRegInd,
                 unsigned int uiOffset, unsigned int &uiPrevData,
                 unsigned char ucVpin = 0xFF);

    void ReadMaskReg(unsigned int &uiRdData, int iSectInd, int iRegInd,
                 unsigned int uiOffset, unsigned int &uiPrevData,
                 unsigned char ucVpin = 0xFF);

    bool ReadSectAddr(unsigned int &uiRdData, int iSectInd,
                      unsigned int uiAddr, unsigned int &uiPrevData,
                      unsigned char ucVpin = 0xFF);
    virtual bool ReadL(unsigned int uiAddr, unsigned int &uiRdData,
                       unsigned int &uiPrevData);

    unsigned int WriteReg(unsigned int uiUserData, int iSectInd, int iRegInd,
                          unsigned int uiOffset = 0, unsigned char ucVpin =
                          0xFF);
    bool WriteSectAddr(unsigned int uiUserData, int iSectInd,
                       unsigned int uiAddr, unsigned int mask,
                       unsigned char lsb, unsigned char bitfield,
                       unsigned char ucVpin = 0xFF);

    bool WriteInstAddr(unsigned int uiWrData, unsigned int uiAddr);

    static bool ChipIdChnlRange(int iSectInd, int &iFrom, int &iTo);

    enum EBusTurnaround
    {
        Bus_Read,
        Bus_Write
    };


///// DRAM {   /////////////////////////////////////////////////////////////

  public:

    void ReadDram(int iSectInd, unsigned int addr,
                  unsigned int *pRdData, unsigned int count,
                  unsigned int macro, unsigned int vecWidth);

    void WriteDram(int iSectInd, unsigned int addr,
                   unsigned int *pattern, unsigned int count,
                   unsigned int macro, unsigned int vecWidth);

    void EnableDramAccess(int iSectInd);

	bool check_VLD_busy(int iSectInd, unsigned int csr_timeout = 10);

	bool check_CLC_busy(int iSectInd, unsigned int csr_timeout = 10);

	void increment_VLC_addr(int iSectInd, unsigned int offset);

	void increment_CLC_addr(int iSectInd, unsigned int offset);

	void VmcCaptureRd(int iSectInd, unsigned int addr, unsigned int *pRdData, unsigned int count);
	
	void VmcCaptureWr(int iSectInd, unsigned int addr, unsigned int *pWrData, unsigned int count);

  private:
    void Init();
    void InitDram();
    void ChkDramStat(int iSectInd);

    EBusTurnaround m_eDramBusTurn[2];


#ifdef EMULATOR
  private:
    unsigned int *m_pDramData;
#endif //EMULATOR

  public:

    enum teFirmwareLevel {
       keDpin96_unknown,
       keDpin96_Rev_C,
       keDpin96_VMC,
    };

    void setFirmwareLevel(teFirmwareLevel isVmc);

    teFirmwareLevel getFirmwareLevel(void);

  private:
   teFirmwareLevel m_firmwareLevel;  // Is hardware running with VMC firmware or not?
   unsigned int m_DramSize;

#ifndef EMULATOR

  public:
	void checkFirmware(void);
	bool getFirmwareRev( csc::UINT32 mc_num, csc::UINT32 &major, csc::UINT32 &minor, csc::UINT32 &build );
#endif

  private:
    void setDramSize();

  public:
    unsigned int getDramSize(){return m_DramSize;};

///// } DRAM /////////////////////////////////////////////////////////////

///// SRAM {   /////////////////////////////////////////////////////////////
  public:

    void ReadSram(int iSectInd, unsigned int addr,
                  unsigned int *pRdData, unsigned int count, int iSramInd);

    void WriteSram(int iSectInd, unsigned int addr,
                   unsigned int *pWrData, unsigned int count, int iSramInd);

  private:
    void ChkSramStat(int iSectInd);

    EBusTurnaround m_eSramBusTurn[2];

#ifdef EMULATOR
  private:
    unsigned int (*m_pSramData)[2][SRAM_BYTE_SIZE];
#endif //EMULATOR


///// } SRAM /////////////////////////////////////////////////////////////

  public:
    static void InitRegInd();

  public:
    struct SRegs
    {
        static int m_NULL;

        static int m_TG_TS_RAM_A;
        static int m_TG_FS_RAM_A;

        static int m_MC_RST;    // 0x800000
        static int m_MC_VEC_WDTH;       // 0x801060
        static int m_MC_VEC_XOR_MOD;    // 0x802008

        static int m_MC_DM_INIT;        // 0x803000
        static int m_MC_DM_STAT;        // 0x803018
        static int m_MC_DM_MCRO;        // 0x803048

#if defined(DPIN96_REV_B)
        static int m_MC_DM_ADD_MIN;     // 0x80301C
        static int m_MC_DM_ADD_MIN_LD;  // 0x80301D
#else
        static int sm_MC_DM_ADD_START_MAIN;     // 0x800044
        static int sm_MC_DM_ADD_START_LD;       // 0x800048

        static int sm_MC_CACHE_PIPE_CONTROL;
        static int sm_MC_STOP;
#endif
        static int m_MC_DM_RD_DAT;      // 0xB80000
        static int m_MC_DM_WR_DAT;      // 0xB00000

        static int m_MC_SM_STAT;        // 0x804034
        static int m_MC_SM_ADD_MIN;     // 0x804014
        static int m_MC_SM_ADD_MIN_LD;  // 0x804020
        static int m_MC_SM_SEL; // 0x804000
        static int m_MC_SM_RD_DAT;      // 0xA80000
        static int m_MC_SM_WR_DAT;      // 0xA00000

        static int sm_VMC_RST;	
		
        static int sm_VMC_VLC_CSR;	
        static int sm_VMC_VLD_PTR;	
		static int sm_VMC_VLC_DIRECT_ACCESS;

        static int sm_VMC_CLC_CSR;	
        static int sm_VMC_CLC_PTR;	
		static int sm_VMC_CLC_DIRECT_ACCESS;
        static int sm_VMC_CGEN_INPUT_FILTER_CSR;
        static int m_OM_CH_REG;
        static int m_IC_CH_REG;
        static int m_PG_FLG0;
        static int m_PG_FLG1;
        static int m_PG_FLG_EN0;
        static int m_PG_FLG_EN1;
        static int m_PG_LC0;
        static int m_PG_LC1;
        static int m_PG_LC2;
        static int m_PG_LC3;

        static int m_PG_URAM0;
        static int m_UR_BRA_CG_S0;
        static int m_UR_BRA_CG_S1;
        static int m_UR_BRA_ADD;
        static int m_UR_BRA_FLG;
        static int m_UR_BRA_LC0;
        static int m_UR_BRA_LC1;
        static int m_UR_BRA_LC2;
        static int m_UR_BRA_LC3;
        static int m_UR_OPC;
        static int m_PG_URAM1;
        static int m_UR_CGAX_INV;
        static int m_UR_CGAX_MAIN;
        static int m_UR_CGAX_ALT;
        static int m_UR_CGAY_INV;
        static int m_UR_CGAY_MAIN;
        static int m_UR_CGAY_ALT;
        static int m_UR_CGAZ_INV;
        static int m_UR_CGAZ_MAIN;
        static int m_UR_CGAZ_ALT;
        static int m_UR_CGA_LK;
        static int m_UR_CGBX_INV;
        static int m_UR_CGBX_MAIN;
        static int m_UR_CGBX_ALT;
        static int m_PG_URAM2;
        static int m_UR_CGBY_INV;
        static int m_UR_CGBY_MAIN;
        static int m_UR_CGBY_ALT;
        static int m_UR_CGBZ_INV;
        static int m_UR_CGBZ_MAIN;
        static int m_UR_CGBZ_ALT;
        static int m_UR_CGB_LK;
        static int m_UR_CGCX_INV;
        static int m_UR_CGCX_MAIN;
        static int m_UR_CGCX_ALT;
        static int m_UR_CGCY_INV;
        static int m_UR_CGCY_MAIN;
        static int m_UR_CGCY_ALT;
        static int m_PG_URAM3;
        static int m_UR_CGCZ_INV;
        static int m_UR_CGCZ_MAIN;
        static int m_UR_CGCZ_ALT;
        static int m_UR_CGC_LK;
        static int m_UR_CGDX_INV;
        static int m_UR_CGDX_MAIN;
        static int m_UR_CGDX_ALT;
        static int m_UR_CGDY_INV;
        static int m_UR_CGDY_MAIN;
        static int m_UR_CGDY_ALT;
        static int m_UR_CGDZ_INV;
        static int m_UR_CGDZ_MAIN;
        static int m_UR_CGDZ_ALT;
        static int m_PG_URAM4;
        static int m_UR_CGD_LK;
        static int m_UR_CGEX_INV;
        static int m_UR_CGEX_MAIN;
        static int m_UR_CGEX_ALT;
        static int m_UR_CGEY_INV;
        static int m_UR_CGEY_MAIN;
        static int m_UR_CGEY_ALT;
        static int m_UR_CGEZ_INV;
        static int m_UR_CGEZ_MAIN;
        static int m_UR_CGEZ_ALT;
        static int m_UR_CGE_LK;
        static int m_UR_CGFX_MAIN;
        static int m_PG_URAM5;
        static int m_UR_CGFX_INV;
        static int m_UR_CGFX_ALT;
        static int m_UR_CGFY_INV;
        static int m_UR_CGFY_MAIN;
        static int m_UR_CGFY_ALT;
        static int m_UR_CGFZ_INV;
        static int m_UR_CGFZ_MAIN;
        static int m_UR_CGFZ_ALT;
        static int m_UR_CGF_LK;
        static int m_UR_LD_CGA;
        static int m_UR_LD_CGB;
        static int m_UR_LD_CGC;
        static int m_UR_LD_CGD;
        static int m_UR_LD_CGE;
        static int m_UR_LD_CGF;
        static int m_UR_LD_CG_X;
        static int m_UR_LD_CG_Y;
        static int m_UR_LD_CG_Z;
        static int m_UR_LD_LC3;
        static int m_PG_URAM6;
        static int m_UR_LD_DAT0;
        static int m_PG_URAM7;
        static int m_UR_LD_DAT1;
        static int m_UR_LD_EN;
        static int m_UR_LD_EOC;
        static int m_UR_REF_BRA_EN;
        static int m_UR_RPT;
        static int m_UR_STOP;
        static int m_UR_CG_CMPX;
        static int m_UR_CG_CMPY;
        static int m_UR_CG_CMPZ;
        static int m_UR_TS;
        static int m_UR_SS;
        static int m_PG_URAM8;
        static int m_UR_STOP_FAIL;
        static int m_UR_STOP_MAT;
        static int m_UR_BRA_MAT;
        static int m_UR_BRA_NO_MAT;
        static int m_UR_PF_EN;
        static int m_UR_SCOP;
        static int m_UR_STV;
        static int m_UR_IGNF;
        static int m_UR_LVM_EN;
        static int m_UR_DS_M;
        static int m_UR_STOP_BRA;
        static int m_UR_HLD;
        static int m_UR_BRA_HLD;
        static int m_UR_BRA_NO_CG;
        static int m_UR_BRA_NO_FLG;
        static int m_UR_BRA_NO_LC3;
        static int m_UR_BRA_NO_LC2;
        static int m_UR_BRA_NO_LC1;
        static int m_UR_BRA_NO_LC0;
        static int m_UR_BRA_NO_PF;
        static int m_UR_BRA_NO_SF;
        static int m_UR_FC_A_EN;
        static int m_UR_FC_A_RST;
        static int m_UR_FC_B_EN;
        static int m_UR_FC_B_RST;
        static int m_PG_URAM9;
        static int m_PG_URAM10;
        static int m_PG_URAM11;
        static int m_UR_DS_N;
        static int m_UR_ADD_M;
        static int m_UR_ADD_N;
        static int m_UR_DAT_M;
        static int m_UR_DAT_N;
        static int m_UR_CG_INV_EOC;
        static int m_UR_BRA_PF;
        static int m_UR_BRA_SF;
        static int m_UR_STOP_NO_BRA;
        static int m_UR_BRA_ANC_BZ;
        static int m_UR_BRA_NO_ANC_BZ;
        static int m_UR_BRA_LVM;
        static int m_UR_BRA_NO_LVM;
        static int m_UR_BRA_INV;
        static int m_UR_LVM_CNTR_EN;
        static int m_UR_DBM_EN;
        static int m_UR_ECR_EN;
        static int m_PG_URAM12;
        static int m_UR_MAT;
        static int m_UR_BRA_CG;
        static int m_UR_LD_OPC;
        static int m_UR_EM_CFG_SEL;
        static int m_UR_BRA_DRAM_BZ;
        static int m_UR_BRA_NO_DRAM_BZ;
        static int m_UR_REF_LD_EN;
        static int m_UR_REF_CNT_EN;
        static int m_UR_BRA_EM0_ECR;
        static int m_UR_BRA_NO_EM0_ECR;
        static int m_UR_BRA_EM1_ECR;
        static int m_UR_BRA_NO_EM1_ECR;
        static int m_PG_URAM13;
        static int m_UR_RST_LC0;
        static int m_UR_RST_LC1;
        static int m_UR_RST_LC2;
        static int m_UR_RST_LC3;
        static int m_UR_RST_MAT;
        static int m_UR_BRA_BLK0;
        static int m_UR_BRA_NO_BLK0;
        static int m_UR_EMU_MEM_SEL;
        static int m_UR_BRA_BLK1;
        static int m_UR_BRA_NO_BLK1;
        static int m_UR_BRA_MDF;
        static int m_UR_BRA_NO_MDF;
        static int m_UR_MD_MDF_SEL;
        static int m_UR_MD_SET_SEL;
        static int m_UR_MD_SET_EN;
        static int m_UR_CYC_CNT_EN;
        static int m_UR_FS;
		static int m_PG_URAM_ADD;

        static int m_PG_HST_RAM_ALL;
        static int m_PG_HST_ADD;
        static int m_PG_HST_CYC_CNTR;
        static int m_PG_HST_DAT0;
        static int m_PG_HST_ADD_M0;
        static int m_PG_HST_DAT1;
        static int m_PG_HST_ADD_M1;
        static int m_PG_HST_ADD_N0;
        static int m_PG_HST_DAT2;
        static int m_PG_HST_ADD_N1;
        static int m_PG_HST_DAT_M0;
        static int m_PG_HST_DAT3;
        static int m_PG_HST_DAT_M1;
        static int m_PG_HST_DAT_N0;
        static int m_PG_HST_DAT4;
        static int m_PG_HST_DAT_N1;
        static int m_PG_HST_STK;
        static int m_PG_HST_ARM_YES;
        static int m_PG_HST_TRIG_YES;
        static int m_PG_HST_SP0;
        static int m_PG_HST_SP1;
        static int m_PG_HST_LC0;
        static int m_PG_HST_LC1;
        static int m_PG_HST_LC2;
        static int m_PG_HST_LC3;
        static int m_PG_HST_LVM_ADD;
        static int m_PG_HST_LVM_CYC;
        static int m_PG_HST_MAT_URAM;
        static int m_PG_HST_URAM;
        static int m_PG_HST_MAT;
        static int m_PG_HST_OVER;
        static int m_PG_HST_REF;
        static int m_PG_HST_DUT_FAIL;
        static int m_PG_HST_DEAD_DUT;
        static int m_PG_HST_RPT;
        static int m_PG_HST_MOD_SOF;
        static int m_PG_HST_STOP_CNTR;
        static int m_PG_HST_MOD_STV;
        static int m_TG_HST_RAM;
        static int m_TG_HST_ADD;
        static int m_TG_FMT_LOG_RAM0;   //SB
        static int m_TG_FMT_LOG_RAM1;   //SB


        static int m_PE_PPMU_EXT_F_S;
        static int m_EN_EXT_F;
        static int m_EN_EXT_SENSE;
        static int sm_SEL_EXT_SENSE;
        static int sm_SEL_EXT_DAC;

        static int sm_PE_PPMU_CFG;
        static int sm_PE_FI_FV;
        static int sm_PE_MI_MV;
        static int sm_PE_PPMU_LOOP;
        static int sm_PE_PPMU_SEL_MU;
        static int sm_PE_PPMU_SEL_MV;
        static int sm_PE_CL_EN;
        static int sm_PE_PPMU_EN;

        static int sm_PE_PPMU_DIAG;
        static int sm_SEL_MU_DIAG;

        static int sm_PE_SEL_RT_SV_CPU; //SB
        static int sm_PE_CPU_SV;        //SB

        static int sm_PE_CENT_MNTR;
        static int sm_PE_MON_OE;
        static int sm_PE_SEL_MON;

        static int sm_PE_PPMU_IR;

        static int sm_PE_LVL_V_FI;
        static int sm_PE_LVL_V_FV;
        static int sm_PE_LVL_V_CL_LO;
        static int sm_PE_LVL_V_CL_HI;

		static int sm_BI_SCOP_MUX_A;
		static int sm_BI_SCOP_MUX_B;

		static int sm_PG_ECR_ADD_MX;
		static int sm_IC_DCM_TRANSFER_CSR0;
		static int sm_IC_DCM_SCRAM_PSB_ENABLE;
		static int sm_IC_DCM_SCRAM_PSB_ENABLE2;
		static int sm_IC_DCM_SCRAM_REMAP_VALUE;
		static int sm_IC_DCM_SCRAM_REMAP_VALUE2;
		static int sm_IC_DCM_SCRAM_CSR1;

		static int sm_VMC_FW_REV;

    };

  public:
    static const int m_MC_DRAM_MACRO_SABC;
    static const int m_MC_DRAM_MACRO_D;
    static const int m_MC_VEC_XOR_OFF;
    static const int m_MC_VEC_WIDTH_3BIT;
    static const int m_MC_VEC_WIDTH_4BIT;

#if defined(EMULATOR) || defined(COLOR_PREVIOUS_MODE)
  private:
    void CreateMemLocalCache();
    void GetRegData(int iSectInd, int iRegInd, unsigned int uiOffset,
                    unsigned char ucVpin);
    void GetRegPrevData(unsigned int *&puiPrevData, int iSectInd, int iRegInd,
                        unsigned int uiOffset, unsigned char ucVpin = 0xFF);
    void GetInstAddrPrevData(unsigned int *&puiPrevData, unsigned int uiAddr,
                             unsigned int uiOffset, int iSectInd,
                             int iRegInd);
    int BiPageValue();
    int PrevSectInd();
    void WriteBiPage(unsigned int uiSectAddr);
    void RefreshLocCache(int iSectInd, unsigned int uiWrData);

  public:
    typedef unsigned int (*tpOmniRegMem)[OMNI_ASICS];
    typedef unsigned int (*tpOmniChnlRegMem)[OMNI_ASICS][OMNI_CHANNELS];
    typedef unsigned int (*tpMcfpgaRegMem)[MCFPGA_ASICS];
    typedef unsigned int (*tpAsicsRegMem)[CHIP_TYPES_1][OMNI_ASICS];
    typedef unsigned int (*tpIcChnlRegMem)[IC_CHANNELS];

  private:
    unsigned int **m_puiRegMemPtrArr;
    SLocalCache m_pChipLocCache[CHIP_TYPES];
    unsigned int *m_uiChipsRegLocData[CHIPS][2];
#endif //EMULATOR

  private:
    CSCRegisterMap * m_mapRegister;
    static SChip m_pChips[CHIP_TYPES];

  public:
    typedef bool(CSCDPIN96CardImp::*FuncVoidType) (void);
    typedef bool(CSCDPIN96CardImp::*FuncIntType) (const int);
    typedef bool(CSCDPIN96CardImp::*FuncLongType) (const long);
    typedef bool(CSCDPIN96CardImp::*FuncIntIntType) (const int, const int);
    typedef bool(CSCDPIN96CardImp::*FuncIntLongType) (const int, const long);
    typedef bool(CSCDPIN96CardImp::*FuncIntIntpType) (const int, int *);
    typedef bool(CSCDPIN96CardImp::*FuncChprIntIntType) (char *&, const int,
                                                         const int);
    typedef bool(CSCDPIN96CardImp::*FuncIntDblDblType) (const int,
                                                        const double,
                                                        const double);
    typedef bool(CSCDPIN96CardImp::*FuncIntIntIntIntType) (const int,
                                                           const int,
                                                           const int,
                                                           const int);

    typedef struct _SCardFunc
    {
        int iFuncTypeInd;
        const char *strFunc;
        FuncVoidType pFuncPtr;
    } SCardFunc;

    static const int m_iCardFuncs;
    static SCardFunc m_arrCardFuncs[];

    virtual int FindInstSrciptFunc(const char *strFuncName);
    virtual bool ScriptFuncCall(int iFuncInd, UArgType * parrFuncArgs);
    virtual int SrciptFuncType(int iFuncInd);



// { PG 

    bool PgStart(int iOmnis , unsigned int uiBurstStartAddr);
    bool PgStop();

    bool PgWait(int *busy);

    void setup_history_ram(unsigned int pageData);

    void setup_deep_capture();

    // This function is used to manually prime the vectors into the memory
    // controller.  This is necessary to make sure vector data is present when a
    // pattern burst starts.
    void prime_from_dram(unsigned int pageData);


    // This function will wait until MC_DM_STAT (the Dram
    // busy flag) goes low, or until the specified number
    // of loop iterations has timed out.  This routine
    // assumes that MC_DM_STAT is already high (1) upon
    // entry.  If you don't want to blindly assume that,
    // then call wait_for_dram_busy().
    int check_dram_busy(unsigned int pageData, unsigned int timeout);

       
//  PG }

    CSCDPIN96CardImp *Dpin96CardImpPtr()
    {
        return m_pDpin96CardImp;
    };
    BuDPIN96CardImp *BuDpin96CardImpPtr()
    {
        return m_pBuDPIN96CardImp;
    };

	CSCDpin96Pins* getDpin96Pins(); 

  private:
    CSCDPIN96CardImp * m_pDpin96CardImp;
    BuDPIN96CardImp *m_pBuDPIN96CardImp;

  private:
    void ReadSectReg(unsigned int &uiRdData, int iSectInd, int iRegInd,
                     unsigned int uiAddr, unsigned int uiPrevData = 0);
    void WriteSectReg(unsigned int &uiWrData, unsigned int uiAddr,
                      int iSectInd, int iRegInd);

    void WriteInstSect(unsigned int &uiWrData, unsigned int uiAddr);

#if defined(DEVICE_DRIVER)
    void DeviceRead(unsigned int &uiRdData, int iSectInd, int iRegInd,
                    unsigned int uiAddr, unsigned int uiPrevData = 0);
    void DeviceWrite(unsigned int uiWrData, unsigned int iSectAddr,
                     unsigned int uiAddr);

    void RtReadOmni(unsigned int &uiRdData, int iSectInd, int iRegInd,
                    unsigned int uiAddr);
    void RtWriteOmni(unsigned int uiWrData, unsigned int uiAddr, int iSectInd,
                     int iRegInd);

    void DeviceBurstRead(csc::UINT32 *&uiBusrtRdData,
                         unsigned int iSectAddr, unsigned int uiAddr,
                         unsigned int uiSize);

    void DeviceRMWrite(unsigned int uiWrData, unsigned int uiMask,
                       unsigned int uiAddr, int iSectInd, int iRegInd);

  public:
    CSCInstDpin96(unsigned int uiBoaedIndex,
                  const CSCTHConfigMap::SlotConfigMap & slotConfigMap,
                  int iBoardInd);
#else

#endif //DEVICE_DRIVER

  public:
	  virtual CSCBuCommon::EInstrumentType InstrumentType() {return CSCBuCommon::IT_DPin96;}; 

  private:
	  CSCDpin96Pins* m_pDpin96Pins;
};



//-------------------------------------------------------------------------------
//              CSCDPIN96CardImp 
//-------------------------------------------------------------------------------

#if defined(EMULATOR)
#define CSCDPIN96CardImpEmu CSCDPIN96CardImp
class CSCDPIN96CardImpEmu
{
  public:
    bool init(unsigned int);
    bool sot();
    bool eot();

    bool loadSignalMap(char *&, unsigned int, unsigned int)
    {
        return true;
    };
    bool loadSiteMap(char *&, unsigned int, unsigned int)
    {
        return true;
    };
    bool setQualifySite(int, unsigned int *)
    {
        return true;
    };
    bool disableAllMasterMaskReg()
    {
        return true;
    };
    bool setTiming(const int, int, int, const unsigned int)
    {
        return true;
    };
    bool setPeriod(const int, const unsigned int)
    {
        return true;
    };
    bool setVIH(unsigned int, const double, const double)
    {
        return true;
    };
    bool setVIL(unsigned int, const double, const double)
    {
        return true;
    };
    bool setVOH(unsigned int, const double, const double)
    {
        return true;
    };
    bool setVOL(unsigned int, const double, const double)
    {
        return true;
    };
    bool setVForce(unsigned int, const double, const double)
    {
        return true;
    };
    bool setIForce(unsigned int, const double, const double)
    {
        return true;
    };
    bool setVClampHi(unsigned int, const double, const double)
    {
        return true;
    };
    bool setVClampLo(unsigned int, const double, const double)
    {
        return true;
    };
    bool driverDisable(unsigned int)
    {
        return true;
    };
    bool driverEnable(unsigned int)
    {
        return true;
    };
    bool setForceHi(unsigned int)
    {
        return true;
    };
    bool setForceLo(unsigned int)
    {
        return true;
    };
    bool setForcePattern(unsigned int)
    {
        return true;
    };
    bool enableVClamp(unsigned int)
    {
        return true;
    };
    bool disableVClamp(unsigned int)
    {
        return true;
    };
    bool setVIHH(unsigned int, const double, const double)
    {
        return true;
    };
    bool setDriveModeVIHH(unsigned int)
    {
        return true;
    };
    bool setDriveModeHiZ(unsigned int)
    {
        return true;
    };
    bool setPPmuForceMode(unsigned int, const unsigned int)
    {
        return true;
    };
    bool setPPmuVHighLimit(unsigned int, const double, const double)
    {
        return true;
    };
    bool setPPmuVLowLimit(unsigned int, const double, const double)
    {
        return true;
    };
    bool setPPmuIHighLimit(unsigned int, const double, const double)
    {
        return true;
    };
    bool setPPmuILowLimit(unsigned int, const double, const double)
    {
        return true;
    };
    bool connectPPmu(unsigned int)
    {
        return true;
    };
    bool disconnectPPmu(unsigned int)
    {
        return true;
    };
    bool turnOnPPmu(unsigned int)
    {
        return true;
    };
    bool turnOffPPmu(unsigned int)
    {
        return true;
    };
    bool connectADC(unsigned int)
    {
        return true;
    };
    bool disconnectADC(unsigned int)
    {
        return true;
    };
    bool startADCConversion()
    {
        return true;
    };
    bool enableMultiSite()
    {
        return true;
    };
    bool disableMultiSite()
    {
        return true;
    };
};
#endif // EMULATOR


#if !defined(EMULATOR)

//-------------------------------------------------------------------------------
//              BuDPIN96CardImp 
//-------------------------------------------------------------------------------
class BuDPIN96CardImp
{
  public:
    BuDPIN96CardImp(CSCDPIN96CardImp * pDpin96CardImpl);

    bool setPPmuBankRelay(const bool state, csc::UINT32 iRelay);
    bool setPPmuBankRelays(csc::UINT32 wPMUstate);
    bool getPPmuBankRelays(csc::UINT32 & wPMUstate);

    bool setADCRelay(const bool state, csc::UINT32 iRelay);
    bool setADCRelays(csc::UINT32 wADCstate);
    bool getADCRelays(csc::UINT32 & wADCstate);

    bool setCalResRelays(const bool state, csc::UINT32 whichRelays);
    bool setCalResRelays(csc::UINT32 wRESstate);
    bool getCalResRelays(csc::UINT32 & wRESstate);

    bool getBPCalBusRelay(bool & state);

    bool getADCMeasResult(csc::UINT32 & measResult);

    bool setVRefVolt(csc::UINT32 uiCalDac);
    bool getVRefVolt(csc::UINT32 & uiCalDac);

    bool convertVHexToValue(int rngType, csc::UINT16 hexValue, double &value);
      csc::UINT16 convertVoltToHex(int rngType, double voltage);

    bool setVIH(unsigned int grpNo, const double range, const double dVal);
    bool setVIL(unsigned int grpNo, const double range, const double dVal);
    bool setVIHH(unsigned int, const double, const double);
    bool setVOH(unsigned int grpNo, const double range, const double dVal);
    bool setVOL(unsigned int grpNo, const double range, const double dVal);
    bool setPPmuVHighLimit(unsigned int grpNo, const double range,
                           const double dVal);
    bool setPPmuVLowLimit(unsigned int grpNo, const double range,
                          const double dVal);
    bool setVClampHi(unsigned int grpNo, const double range,
                     const double dVal);
    bool setVClampLo(unsigned int grpNo, const double range,
                     const double dVal);
    bool setVForce(unsigned int grpNo, const double range, const double dVal);

    bool setVFI(unsigned int grpNo, const double range, const double dVal);

    bool getVIH(unsigned int pinNum, double &dVal);
    bool getVIL(unsigned int pinNum, double &dVal);
    bool getVIHH(unsigned int pinNum, double &dVal);
    bool getVOH(unsigned int pinNum, double &dVal);
    bool getVOL(unsigned int pinNum, double &dVal);
    bool getPPmuVHighLimit(unsigned int pinNum, double &dVal);
    bool getPPmuVLowLimit(unsigned int pinNum, double &dVal);
    bool getVClampHi(unsigned int pinNum, double &dVal);
    bool getVClampLo(unsigned int pinNum, double &dVal);
    bool getVForce(unsigned int pinNum, double &dVal);

    bool getVFI(unsigned int pinNum, double &dVal);

  private:
      CSCDPIN96CardImp * m_pDpin96CardImpl;

};
#endif // !EMULATOR

//-------------------------------------------------------------------------------
//              CSCBiPageSaver
//-------------------------------------------------------------------------------

class CSCBiPageSaver
{
  public:
    CSCBiPageSaver(CSCInstDpin96 & pInstDpin96);
    ~CSCBiPageSaver();

  private:
    CSCInstDpin96 & m_pInstDpin96;
};

#endif // !defined(AFX_INSTDPIN96_H__5DCC4F9E_99FA_4DA7_82A8_7613ACE002D5__INCLUDED_)
