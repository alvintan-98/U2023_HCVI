/**
 *  Copyright(C) Credence Systems Corporation 2004
 *  All rights reserved.
 *  
 *  DPIN96ReaderWriterRT - low level RT library functions.
 *
 *  @author Gary L. Schaps
 *  @version 29Nov04
 *
 *  **********************************************************************
 *   Revision History
 *
 *   Date       Revision	Author		Description
 *   --------------------------------------------------------------------
 *   8/10/04	0.1		gschaps		created	
 *
 *  **********************************************************************
 */
//##ModelId=418ACA3902B6
#ifndef DPIN96_READERWRITER_RT_H
#define DPIN96_READERWRITER_RT_H

#include "CSCGenericException.h"
#include "CSCRT_DPIN96MiscServicesRT.h"

#include "testerbus/instrument/InstrumentInfo.h"
#include "testerbus/hwaccess/RegisterBus.h"

#define N_SLICES_x18    18
#define TG_FMT_IN_SIZE  7
#define RtSectionCheck(s) ((unsigned int)(s)<=K_MAXSECTION)

class DPIN96ReaderWriterRT : public DPIN96MiscServicesRT {

    public:

   //##ModelId=418ACA39031A
    typedef struct {
        char*    name;
        unsigned int spe_sect;
        unsigned int vlg_slice;
        unsigned int vlg_type;
        unsigned int vlg_id;
    } s_ksim_map;

    //##ModelId=418ACA39034C
   typedef struct {
        unsigned int* pBuf;
        unsigned int  size;   /* in UINTs (not bytes */
    } t_simbufDesc;

   //##ModelId=418ACA390374
    typedef struct {
        int      fmt_lgc_mem_indx;
        unsigned int fmt_lgc0;
        unsigned int fmt_lgc1;
        char*    fmt_nmemonic;
        char*    fmt_desc;
    } FmtLgcData;

   //##ModelId=418ACA3903A6
    typedef struct {
        int short val:15;
        WORD valid:1;
    } CalTlsbTime;

    // methods
    //##ModelId=418ACA3C038D
   DPIN96ReaderWriterRT(LTXC::Core::InstrumentInfo const * instInfo);
   //##ModelId=418ACA3C0397
    ~DPIN96ReaderWriterRT();

   //##ModelId=418ACA3C0398
    void K2write(unsigned int section, RtAddress reg, unsigned int data);  
   //##ModelId=418ACA3C03AA
    void K2writeOffset(unsigned int section, RtAddress reg, unsigned int offset, unsigned int data); 
   //##ModelId=418ACA3C03BF
    void Kwrite(unsigned int section, unsigned int offset, unsigned int data); 
   //##ModelId=418ACA3C03D2
    void KmodifyWrite(unsigned int section, unsigned int offset, unsigned int mask, unsigned int data); 
   //##ModelId=418ACA3C03E6
    void K2burstwrite(unsigned int section, RtAddress reg, unsigned int offset, unsigned int nElements, unsigned int* pData);
   //##ModelId=418ACA3D0013
    unsigned int Kread(unsigned int section, unsigned int offset); 
   //##ModelId=418ACA3D0026
    unsigned int K2read(unsigned int section, RtAddress reg);
   //##ModelId=418ACA3D0030
    void KdummyRead(unsigned int section, unsigned int offset);
   //##ModelId=418ACA3D003B
    void K2dummyReadOffset(unsigned int section, RtAddress reg, unsigned int offset);
   //##ModelId=418ACA3D004E
    void K2burstread(unsigned int section, RtAddress reg, unsigned int offset, unsigned int nElements,
        unsigned int* pResult);
   //##ModelId=418ACA3D0063
    unsigned int K2readOffset(unsigned int section, RtAddress reg, unsigned int offset); 
   //##ModelId=41DDCAAE028D
    unsigned int K2maskRead(unsigned int section, RtAddress Reg, unsigned int data);
   //##ModelId=418ACA3D0077
   // 32_to_64_porting
    unsigned int Cmd_BurstRead(unsigned int section, unsigned int address, unsigned int nElements,
       unsigned int* pData);
   //##ModelId=418ACA3D008B
    unsigned int Cmd_RMWrite(unsigned int section, unsigned int address, 
      unsigned int mask, unsigned int* pData) ;  
   //##ModelId=418ACA3D00A8
   //##ModelId=418ACA3D00BC
    unsigned int Cmd_Read(unsigned int section, unsigned int address, 
      unsigned int* Data, char size) ;
   //##ModelId=418ACA3D00D1
    unsigned int Cmd_BurstWrite(unsigned int section, unsigned int address, unsigned int nElements,
      unsigned int* pData) ;
   //##ModelId=418ACA3D00EE
    unsigned int RtIsOmniSection(unsigned int section);

    // member data
   LTXC::Core::InstrumentInfo const *m_pInstInfo;
   LTXC::Core::RegisterBus & m_dmdBus;
   //##ModelId=418ACA3C0378
    struct RegisterDesc* m_pReg;
   //##ModelId=418ACA3C0382
    bool                 m_bDummyRead;
   //##ModelId=418ACA3C038C
    unsigned int        m_iRwiChnlsActive;

    //##ModelId=418ACA3C020F
   enum {
        /* individual asic enables */
        OMNI0	   =  0,
        OMNI1	   =  1,
        OMNI2	   =  2,
        OMNI3	   =  3,
        OMNI4	   =  4,
        OMNI5	   =  5,
        OMNI6	   =  6,
        OMNI7	   =  7,
        OMNI8	   =  8,
        OMNI9	   =  9,
        OMNI10	   = 10,
        OMNI11	   = 11,
        OMNI12	   = 12,
        OMNI13	   = 13,
        OMNI14	   = 14,
        OMNI15	   = 15,
	OMNI16     = 16,
	OMNI17     = 17,

        MCFPGA0    = 18,
        MCFPGA1    = 19,
        MCFPGA2    = 20,
        MCFPGA3    = 21,
        MCFPGA4    = 22,
        MCFPGA5    = 23,
        MCFPGA6    = 24,
        MCFPGA7    = 25,
        MCFPGA8    = 26,
        MCFPGA9    = 27,
        MCFPGA10   = 28,
        MCFPGA11   = 29,
        MCFPGA12   = 30,
        MCFPGA13   = 31,
        MCFPGA14   = 32,
        MCFPGA15   = 33,
	MCFPGA16   = 34,
	MCFPGA17   = 35,

	IC0        = 36,
	IC1        = 37,
	IC2        = 38,
	IC3        = 39,
	IC4        = 40,
	IC5        = 41,
	IC6        = 42,
	IC7        = 43,
	IC8        = 44,
	IC9        = 45,
	IC10       = 46,
	IC11       = 47,
	IC12       = 48,
	IC13       = 49,
	IC14       = 50,
	IC15       = 51,
	IC16       = 52,
	IC17       = 53,

    /* BIF */
	BIF0       = 54,
	BIF1       = 55,
	BIF2       = 56,
	BIF3       = 57,
	BIF4       = 58,
	BIF5       = 59,
	BIF6       = 60,
	BIF7       = 61,
	BIF8       = 62,
	BIF9       = 63,
	BIF10      = 64,
	BIF11      = 65,
	BIF12      = 66,
	BIF13      = 67,
	BIF14      = 68,
	BIF15      = 69,
	BIF16      = 70,
	BIF17      = 71,

	/* combined asic enables */
        OMNI       = 72,
        EMU        = 73,
        MCFPGA     = 73,
        ANC	   = 74,
        IC	   = 74,
        BIF        = 75,
        BI         = 75,
        ASICS      = 76,

	/* multicast */
	OMNI_MCAST = 77,
	MCFPGA_MCAST  = 78,
	IC_MCAST   = 79,
	BIF_MCAST  = 80,

	/* Kalos 96 Compatibility */
	K_IC_M     = 81,
	K_IC_S     = 82,

	/* system monitor */
	K_SYSMON   = 83,

	/* CPU Address Space */
	K_GLOBAL   = 84,

	/* boundaries for error checking */
	K_MINSECTION    = 0,
	K_MAXSECTION    = 84,
	K_NUMSECTIONS   = 85
    };

};

#endif
