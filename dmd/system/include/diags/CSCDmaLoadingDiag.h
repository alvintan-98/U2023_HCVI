#if !defined(_CSCDMALOADINGDIAG_H_)
#define  _CSCDMALOADINGDIAG_H_

#include <string>
#include <sstream>
#include <vector>
#include <iostream>
#include "DPIN96CardImp.h"


#include <set>
#include <map>
#include "DiagDisplayUtil.h"
#include<iostream>

#define DMA_LOADING_TEST_ENABLE         1

class CSCDmaLoadingDiag {

public:

   std::stringstream    sout;

   CSCDmaLoadingDiag(void) {} ;

   CSCDmaLoadingDiag(int slot, CTaskBase *DCInterface);
   virtual ~CSCDmaLoadingDiag() ;

   CSC::Diag::teDiagResult mc_basic_dma_load(csc::UINT32 section, 
                                                int brdOffset);
   CSC::Diag::teDiagResult mc_stress_dma_load(csc::UINT32 section, 
                                                int brdOffset);
   int                  dmaLoadingDiag_init(unsigned int slot, unsigned int slice);
   void                 dmaLoadingDiag_cleanup(void);

   void                 setBoardOffset(unsigned int offset);
   unsigned int         getBoardOffset(void);

   void UpdateCharParams(void);

private:
	std::string m_s_random_seed;
	std::string m_s_memory_size;
	std::string m_s_repeat_count;
	std::string m_s_start_loading_address;
	std::string m_s_loading_address_step;

	char m_speBuf[256];

   enum teDatalogLevel {
        keDatalogNone,
        keDatalogFail,
        keDatalogPass,
        keDatalogAll,
   };

   unsigned int            m_slot;
   teDatalogLevel          m_datalog_level;
   unsigned int            m_boardOffset;
   unsigned int            m_random_seed;
   unsigned int            m_memory_size;
   unsigned int            m_repeat_count;
   unsigned int            m_start_loading_address;
   unsigned int            m_loading_address_step;

   CSCDPIN96CardImp *      pDPIN96;
   CSCKalosRT *            pRT;
   CTaskBase *             m_DCInterface;

#  if (DMA_LOADING_TEST_ENABLE)
   void mc_init(csc::UINT32 pageData);
   void dmaLoadingCalcCRC32(csc::UINT32 &crc, unsigned char* buf,
                                csc::UINT32 bufSize);
   void dmaLoadingFinalCRC32(csc::UINT32 &crc);
   void initDpin96Board(int brdOffset);
   bool dmaLoadingVecPattern(csc::UINT32 pageData, csc::UINT32 start_addr);
   bool dmaLoadingVecPatternStress(csc::UINT32 pageData,csc::UINT32 start_addr);
   bool dmaLoadingVerification(int section,
        CSCDPIN96VecBlkTrnsp_RevC *vec_bulk, unsigned char *buff,
        csc::UINT32 length, csc::UINT32 start_addr, unsigned int &testID, const char* comment);
   int  dmaLoadingFormDMAImage(csc::UINT32 *pattern_space, int memsize,
                        int big_or_small);
#  endif  // DMA_LOADING_TEST_ENABLE

};

#endif  // _CSCDMALOADINGDIAG_H_
