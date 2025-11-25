/**********************************************************************
 * Module:  CSCDmaLoadingDiag.cpp                                              
 *                                                                    
 * Author:  Cheng-Wei Lee
 *          Copyright 2007, Credence Systems Corporation              
 *                                                                    
 * Purpose: Diagnostic of DMA Transferring for DPIN96 Vector Pattern
 *                                                                    
 * Notes:
 *
 **********************************************************************/
#include <iostream>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include "cd_pg.h"
#include "system/include/diags/dpin96/temp_datalog.h"

#include "climits"
#include <vector>
#include <string>
#include "DibuTriggerRouter.h"
#include <map>
#include "UtilImpl.h"

#include "CSCDmaLoadingDiag.h"
#include "CDPin96BoardDiag.h"         // DP96_MAX_PINS

#include <sys/time.h>

#define CSC_BENCHMARK_EN
#include <cstdio>
#include <stdexcept>
#include<iostream>
#include <sstream>
#include "PhxUtils.h"
///<SPR_128061>	- redefinition problem
#ifdef H
#undef H
#endif
///</SPR_128061>

//*********************************************************************
//* Constructor
//*********************************************************************
CSCDmaLoadingDiag::CSCDmaLoadingDiag(int slot, CTaskBase *DCInterface)
{
   m_slot   = slot;
   m_DCInterface = DCInterface;

//   setSlot(slot);
   sout.clear();

} // end CSCDmaLoadingDiag::CSCDmaLoadingDiag

//*********************************************************************
//* Desstructor
//*********************************************************************
CSCDmaLoadingDiag::~CSCDmaLoadingDiag()
{

} // end CSCDmaLoadingDiag::~CSCDmaLoadingDiag

//*********************************************************************
//* Set board offset
//*********************************************************************
void 
CSCDmaLoadingDiag::setBoardOffset(unsigned int offset)
{

   m_boardOffset = offset;

} // end CSCDmaLoadingDiag::setBoardOffset

//*********************************************************************
//* Get board offset
//*********************************************************************
unsigned int 
CSCDmaLoadingDiag::getBoardOffset(void)
{

   return(m_boardOffset);

} // end CSCDmaLoadingDiag::getBoardOffset

void CSCDmaLoadingDiag::UpdateCharParams()
{
	const char *chTemp = 0;
	if(!DiagSupportLib::GetCharParameter( "RANDOM_NUMBER_SEED", chTemp ))
		m_s_random_seed = "0";
	else
		m_s_random_seed = chTemp;
	
	if(!DiagSupportLib::GetCharParameter( "IMAGE_SIZE", chTemp ))
		m_s_memory_size = "0x0";
	else
		m_s_memory_size = chTemp;
		
	if(!DiagSupportLib::GetCharParameter( "REPEAT_TEST_COUNT", chTemp ))
		m_s_repeat_count = "200";
	else
		m_s_repeat_count = chTemp;
		
	if(!DiagSupportLib::GetCharParameter( "START_LOADING_ADDRESS", chTemp ))
		m_s_start_loading_address = "0x0";
	else
		m_s_start_loading_address = chTemp;
		
	if(!DiagSupportLib::GetCharParameter( "LOADING_ADDRESS_STEP", chTemp ))
		m_s_loading_address_step = "0";
	else
		m_s_loading_address_step = chTemp;
}
//*********************************************************************
//* Test initialization  
//*********************************************************************
int CSCDmaLoadingDiag::dmaLoadingDiag_init(unsigned int slot, unsigned int slice)
{
   csc::UINT32  mcRev;

   switch (PhxUtils::whatTrigger()) // KRB SPR 133928
   {
    case PhxUtils::trig_phoenix  : break;
    case PhxUtils::trig_d10_bus  : // same call in both cases
    case PhxUtils::trig_d10_star : 
        DibuTriggerRouter::routeOneInstTrigger(slot, slot);
        break;
   }
   // Which instrument (device) to test?  Loop through all boards
   // in the testhead, and test those which are Dpin96 type.

   if ((m_s_random_seed.c_str() == 0) || (m_s_random_seed == ""))  {
      m_random_seed = 0;
   }
   else  {
      // convert num vectors string to integer, and assume the value is
      // decimal.
      m_random_seed = strtol(m_s_random_seed.c_str(), 0, 10) + 0;
   }
   if ((m_s_memory_size.c_str() == 0) || (m_s_memory_size == ""))  {
      m_memory_size = 0;
   }
   else  {
      // convert num vectors string to integer, and assume the value is
      // hexdecimal.
      m_memory_size = strtol(m_s_memory_size.c_str(), 0, 16) + 0;
   }
   if ((m_s_repeat_count.c_str() == 0) || (m_s_repeat_count == ""))  {
      m_repeat_count = 1;
   }
   else  {
      // convert repeat test count to integer, and assume the value is
      // decimal.
      m_repeat_count = strtol(m_s_repeat_count.c_str(), 0, 10) + 0;
   }
   if ((m_s_start_loading_address.c_str() == 0)||(m_s_start_loading_address == "")){
      m_start_loading_address = 0;
   }
   else  {
      // convert num vectors string to integer, and assume the value is
      // hexdecimal.
      m_start_loading_address= strtol(m_s_start_loading_address.c_str(), 0, 16)+0;
   }
   if ((m_s_loading_address_step.c_str() == 0)||(m_s_loading_address_step == "")){
      m_loading_address_step = 0;
   }
   else  {
      // convert num vectors string to integer, and assume the value is
      // hexdecimal.
      m_loading_address_step = strtol(m_s_loading_address_step.c_str(), 0, 10)+0;
   }

   CSCTHConfigMap *pTHConfig = CSCTHConfigMap::getInstance();
   CSCTHConfigMap::SlotConfigTable const &slotConfigMaps(pTHConfig->getConfigTable());
   for (CSCTHConfigMap::SlotConfigTable::const_iterator itr(slotConfigMaps.begin()), iEnd(slotConfigMaps.end()); itr != iEnd; ++itr) {
      if (itr->second.get_m_instrumentType() == csc::keInstrumentType_DPin96)  {
        if (slot == itr->second.get_m_slot()) {
           pDPIN96 = new CSCDPIN96CardImp(itr->second.get_m_instInfoPtr(), slot, "");
           pDPIN96->disableMultiSite();   // 2005-12-08  BJW
           pRT = pDPIN96->getKalosRT();
           setSlot(slot);
           setSlice(slice);
           setBoardOffset(itr->second.get_m_sequence());

           /*sout << "Running MCFPGA diags for DPIN96 (slot) (" << slot << ")" << endl;
		   m_DCInterface->LogMessage(1,sout);*/

           pRT->w_rt_init_vars();
           /*sout << "n_board_chnl=" << n_board_chnl << " n_omni=" << n_omni
                << endl;
		   m_DCInterface->LogMessage(1,sout);*/

           chk_pg_1brd_offset_cd_vplist_init(getBoardOffset());

           pDPIN96->readPageDPIN96Reg(dpin96::Page_MemCtrl_0, A_MC_REV, mcRev);
  			sprintf(m_speBuf, "--     Firmware Rev 0x%08x", mcRev); 
			//m_DCInterface->m_dlog->DLogSubtitle( m_speBuf );			

           break;
        }
      }
   }

   UpdateCharParams();//Updateing Parameters

   return 0;

} // end CSCDmaLoadingDiag::dmaLoadingDiag_init

//*********************************************************************
//* Test cleanup to exit  
//*********************************************************************
void
CSCDmaLoadingDiag::dmaLoadingDiag_cleanup()
{
   // copied from PateDiag.h
   const csc::UINT32  PATE_DR_MODE_0_1                    = 0xC0;
   const csc::UINT32  PATE_SEL_RT_EN_1_CPU_MODE           = 0x8;   
   const csc::UINT32  PATE_CPU_EN_0_ENABLE                = 0xC; 
   const csc::UINT32  PATE_FAST_HIZ_EN_1                  = 0xC0; 

   chk_pg_cd_vplist_free();

   // Enable Venus driver outputs, and drive 0.0V via VTT.  We need to leave
   // the drivers in this state when diags & cal exit, to help protect against
   // ESD.
   {
      // 1.  Set Driver mode to 1 (3-level driver with no HiZ).
      pDPIN96->loadPateDataByBrdAll( A_PE_DRV_CNTL, PATE_DR_MODE_0_1);
      // 2.  Select CPU control of driver enable / disable.
      pDPIN96->loadPateDataByBrdAll( A_PE_DRV_CNTL, PATE_SEL_RT_EN_1_CPU_MODE);
      // 3.  Set CPU control value to "enable".
      pDPIN96->loadPateDataByBrdAll( A_PE_CPU_FORCE, PATE_CPU_EN_0_ENABLE);
      // 0x2000 = 0V on the VR1 range.  -1.0 <= V <= +8.0 
      pDPIN96->loadPateDataByBrdAll( A_PE_LVL_VTT, 0x2000);
      // 4.  Enable fast HiZ mode.
      pDPIN96->loadPateDataByBrdAll( A_PE_DRV_CFG, PATE_FAST_HIZ_EN_1);
   }

   delete pDPIN96;
   pDPIN96 = 0;
   pRT = 0;

} // end CSCDmaLoadingDiag::dmaLoadingDiag_cleanup

#if (DMA_LOADING_TEST_ENABLE)
//******************************************************************
//* This array is used for CRC32 calculation
//******************************************************************
static unsigned char dma_loading_byte_mirror[256] = {
	0x00, 0x80, 0x40, 0xc0, 0x20, 0xa0, 0x60, 0xe0,
	0x10, 0x90, 0x50, 0xd0, 0x30, 0xb0, 0x70, 0xf0,
	0x08, 0x88, 0x48, 0xc8, 0x28, 0xa8, 0x68, 0xe8,
	0x18, 0x98, 0x58, 0xd8, 0x38, 0xb8, 0x78, 0xf8,
	0x04, 0x84, 0x44, 0xc4, 0x24, 0xa4, 0x64, 0xe4,
	0x14, 0x94, 0x54, 0xd4, 0x34, 0xb4, 0x74, 0xf4,
	0x0c, 0x8c, 0x4c, 0xcc, 0x2c, 0xac, 0x6c, 0xec,
	0x1c, 0x9c, 0x5c, 0xdc, 0x3c, 0xbc, 0x7c, 0xfc,
	0x02, 0x82, 0x42, 0xc2, 0x22, 0xa2, 0x62, 0xe2,
	0x12, 0x92, 0x52, 0xd2, 0x32, 0xb2, 0x72, 0xf2,
	0x0a, 0x8a, 0x4a, 0xca, 0x2a, 0xaa, 0x6a, 0xea,
	0x1a, 0x9a, 0x5a, 0xda, 0x3a, 0xba, 0x7a, 0xfa,
	0x06, 0x86, 0x46, 0xc6, 0x26, 0xa6, 0x66, 0xe6,
	0x16, 0x96, 0x56, 0xd6, 0x36, 0xb6, 0x76, 0xf6,
	0x0e, 0x8e, 0x4e, 0xce, 0x2e, 0xae, 0x6e, 0xee,
	0x1e, 0x9e, 0x5e, 0xde, 0x3e, 0xbe, 0x7e, 0xfe,
	0x01, 0x81, 0x41, 0xc1, 0x21, 0xa1, 0x61, 0xe1,
	0x11, 0x91, 0x51, 0xd1, 0x31, 0xb1, 0x71, 0xf1,
	0x09, 0x89, 0x49, 0xc9, 0x29, 0xa9, 0x69, 0xe9,
	0x19, 0x99, 0x59, 0xd9, 0x39, 0xb9, 0x79, 0xf9,
	0x05, 0x85, 0x45, 0xc5, 0x25, 0xa5, 0x65, 0xe5,
	0x15, 0x95, 0x55, 0xd5, 0x35, 0xb5, 0x75, 0xf5,
	0x0d, 0x8d, 0x4d, 0xcd, 0x2d, 0xad, 0x6d, 0xed,
	0x1d, 0x9d, 0x5d, 0xdd, 0x3d, 0xbd, 0x7d, 0xfd,
	0x03, 0x83, 0x43, 0xc3, 0x23, 0xa3, 0x63, 0xe3,
	0x13, 0x93, 0x53, 0xd3, 0x33, 0xb3, 0x73, 0xf3,
	0x0b, 0x8b, 0x4b, 0xcb, 0x2b, 0xab, 0x6b, 0xeb,
	0x1b, 0x9b, 0x5b, 0xdb, 0x3b, 0xbb, 0x7b, 0xfb,
	0x07, 0x87, 0x47, 0xc7, 0x27, 0xa7, 0x67, 0xe7,
	0x17, 0x97, 0x57, 0xd7, 0x37, 0xb7, 0x77, 0xf7,
	0x0f, 0x8f, 0x4f, 0xcf, 0x2f, 0xaf, 0x6f, 0xef,
	0x1f, 0x9f, 0x5f, 0xdf, 0x3f, 0xbf, 0x7f, 0xff
};

//******************************************************************
//* crcposix -- compute posix.2 compatable 32 bit CRC
//*
//* The POSIX.2 (draft 10) CRC algorithm.
//* This is a 32 bit CRC with polynomial
//*	x**32 + x**26 + x**23 + x**22 + x**16 + x**12 + x**11 + x**10 +
//*	x**8 + x**7 + x**5 + x**4 + x**2 + x**1 + x**0
//*
//* layout is from the POSIX.2 Rationale 
//******************************************************************
static csc::UINT32 dma_loading_crctab_posix[256] = {
	0x00000000,
	0x04C11DB7, 0x09823B6E, 0x0D4326D9, 0x130476DC, 0x17C56B6B,
	0x1A864DB2, 0x1E475005, 0x2608EDB8, 0x22C9F00F, 0x2F8AD6D6,
	0x2B4BCB61, 0x350C9B64, 0x31CD86D3, 0x3C8EA00A, 0x384FBDBD,
	0x4C11DB70, 0x48D0C6C7, 0x4593E01E, 0x4152FDA9, 0x5F15ADAC,
	0x5BD4B01B, 0x569796C2, 0x52568B75, 0x6A1936C8, 0x6ED82B7F,
	0x639B0DA6, 0x675A1011, 0x791D4014, 0x7DDC5DA3, 0x709F7B7A,
	0x745E66CD, 0x9823B6E0, 0x9CE2AB57, 0x91A18D8E, 0x95609039,
	0x8B27C03C, 0x8FE6DD8B, 0x82A5FB52, 0x8664E6E5, 0xBE2B5B58,
	0xBAEA46EF, 0xB7A96036, 0xB3687D81, 0xAD2F2D84, 0xA9EE3033,
	0xA4AD16EA, 0xA06C0B5D, 0xD4326D90, 0xD0F37027, 0xDDB056FE,
	0xD9714B49, 0xC7361B4C, 0xC3F706FB, 0xCEB42022, 0xCA753D95,
	0xF23A8028, 0xF6FB9D9F, 0xFBB8BB46, 0xFF79A6F1, 0xE13EF6F4,
	0xE5FFEB43, 0xE8BCCD9A, 0xEC7DD02D, 0x34867077, 0x30476DC0,
	0x3D044B19, 0x39C556AE, 0x278206AB, 0x23431B1C, 0x2E003DC5,
	0x2AC12072, 0x128E9DCF, 0x164F8078, 0x1B0CA6A1, 0x1FCDBB16,
	0x018AEB13, 0x054BF6A4, 0x0808D07D, 0x0CC9CDCA, 0x7897AB07,
	0x7C56B6B0, 0x71159069, 0x75D48DDE, 0x6B93DDDB, 0x6F52C06C,
	0x6211E6B5, 0x66D0FB02, 0x5E9F46BF, 0x5A5E5B08, 0x571D7DD1,
	0x53DC6066, 0x4D9B3063, 0x495A2DD4, 0x44190B0D, 0x40D816BA,
	0xACA5C697, 0xA864DB20, 0xA527FDF9, 0xA1E6E04E, 0xBFA1B04B,
	0xBB60ADFC, 0xB6238B25, 0xB2E29692, 0x8AAD2B2F, 0x8E6C3698,
	0x832F1041, 0x87EE0DF6, 0x99A95DF3, 0x9D684044, 0x902B669D,
	0x94EA7B2A, 0xE0B41DE7, 0xE4750050, 0xE9362689, 0xEDF73B3E,
	0xF3B06B3B, 0xF771768C, 0xFA325055, 0xFEF34DE2, 0xC6BCF05F,
	0xC27DEDE8, 0xCF3ECB31, 0xCBFFD686, 0xD5B88683, 0xD1799B34,
	0xDC3ABDED, 0xD8FBA05A, 0x690CE0EE, 0x6DCDFD59, 0x608EDB80,
	0x644FC637, 0x7A089632, 0x7EC98B85, 0x738AAD5C, 0x774BB0EB,
	0x4F040D56, 0x4BC510E1, 0x46863638, 0x42472B8F, 0x5C007B8A,
	0x58C1663D, 0x558240E4, 0x51435D53, 0x251D3B9E, 0x21DC2629,
	0x2C9F00F0, 0x285E1D47, 0x36194D42, 0x32D850F5, 0x3F9B762C,
	0x3B5A6B9B, 0x0315D626, 0x07D4CB91, 0x0A97ED48, 0x0E56F0FF,
	0x1011A0FA, 0x14D0BD4D, 0x19939B94, 0x1D528623, 0xF12F560E,
	0xF5EE4BB9, 0xF8AD6D60, 0xFC6C70D7, 0xE22B20D2, 0xE6EA3D65,
	0xEBA91BBC, 0xEF68060B, 0xD727BBB6, 0xD3E6A601, 0xDEA580D8,
	0xDA649D6F, 0xC423CD6A, 0xC0E2D0DD, 0xCDA1F604, 0xC960EBB3,
	0xBD3E8D7E, 0xB9FF90C9, 0xB4BCB610, 0xB07DABA7, 0xAE3AFBA2,
	0xAAFBE615, 0xA7B8C0CC, 0xA379DD7B, 0x9B3660C6, 0x9FF77D71,
	0x92B45BA8, 0x9675461F, 0x8832161A, 0x8CF30BAD, 0x81B02D74,
	0x857130C3, 0x5D8A9099, 0x594B8D2E, 0x5408ABF7, 0x50C9B640,
	0x4E8EE645, 0x4A4FFBF2, 0x470CDD2B, 0x43CDC09C, 0x7B827D21,
	0x7F436096, 0x7200464F, 0x76C15BF8, 0x68860BFD, 0x6C47164A,
	0x61043093, 0x65C52D24, 0x119B4BE9, 0x155A565E, 0x18197087,
	0x1CD86D30, 0x029F3D35, 0x065E2082, 0x0B1D065B, 0x0FDC1BEC,
	0x3793A651, 0x3352BBE6, 0x3E119D3F, 0x3AD08088, 0x2497D08D,
	0x2056CD3A, 0x2D15EBE3, 0x29D4F654, 0xC5A92679, 0xC1683BCE,
	0xCC2B1D17, 0xC8EA00A0, 0xD6AD50A5, 0xD26C4D12, 0xDF2F6BCB,
	0xDBEE767C, 0xE3A1CBC1, 0xE760D676, 0xEA23F0AF, 0xEEE2ED18,
	0xF0A5BD1D, 0xF464A0AA, 0xF9278673, 0xFDE69BC4, 0x89B8FD09,
	0x8D79E0BE, 0x803AC667, 0x84FBDBD0, 0x9ABC8BD5, 0x9E7D9662,
	0x933EB0BB, 0x97FFAD0C, 0xAFB010B1, 0xAB710D06, 0xA6322BDF,
	0xA2F33668, 0xBCB4666D, 0xB8757BDA, 0xB5365D03, 0xB1F740B4
};

//******************************************************************
//* Constant definitions
//******************************************************************
const csc::UINT32 VMC_VLD_CSR_BUSY            = 0x010000;
const csc::UINT32 VMC_VLD_CSR_BAD_HEADERS     = 0x020000;
const csc::UINT32 VMC_VLD_CSR_BAD_CRC16       = 0x040000;
const csc::UINT32 VMC_VLD_CSR_BAD_CRC32       = 0x080000;
const csc::UINT32 VMC_VLD_CSR_SIG_MISMATCH    = 0x100000;
const csc::UINT32 VMC_VLD_CSR_COUNT_MISMATCH  = 0x200000;
const csc::UINT32 PARA_VEC_BLK_SIZE           = 13;
const csc::UINT32 PARA_VEC_BLK_SAMPLE_COUNT   = 10;
const csc::UINT32 MAX_BOARDS                  = 40;
const csc::UINT32 LOADING_START_ADDRESS       = 0x200;

//******************************************************************
//* Typical records for PVS image
//******************************************************************
static csc::UINT32 dma_loading_pvs_header  = 0xc5c05F14;
static csc::UINT32 dma_loading_pvs_tail    = 0x00000005;

//******************************************************************
//* Ten different parallel vector blocks(PVB) will be used to form 
//* a PVS(Parallel Vector Set).
//******************************************************************
static csc::UINT32 
dma_loading_pvb[PARA_VEC_BLK_SAMPLE_COUNT][PARA_VEC_BLK_SIZE] = {
       {
        0x00010216, 0x00000000, 0x00010000, 0x00000000, 0x00000000, 0x00000000,
        0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
        0x704f0007, 
       },
       {
        0x00010216, 0x00000000, 0x00010000, 0x00000000, 0x00000000, 0x00000000,
        0xffff0000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
        0x46b60007, 
       },
       {
        0x00010216, 0x00000000, 0x00010000, 0x00000000, 0x00000000, 0x00000000,
        0x0000ffff, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
        0x88d20007, 
       },
       {
        0x00010216, 0x00000000, 0x00010000, 0x00000000, 0x00000000, 0x00000000,
        0x00000000, 0xffff0000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
        0xe9d50007, 
       },
       {
        0x00010216, 0x00000000, 0x00010000, 0x00000000, 0x00000000, 0x00000000,
        0x00000000, 0x0000ffff, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
        0x358b0007, 
       },
       {
        0x00010216, 0x00000000, 0x00010000, 0x00000000, 0x00000000, 0x00000000,
        0x00000000, 0x00000000, 0xffff0000, 0x00000000, 0x00000000, 0x00000000,
        0xaf980007, 
       },
       {
        0x00010216, 0x00000000, 0x00010000, 0x00000000, 0x00000000, 0x00000000,
        0x00000000, 0x00000000, 0x0000ffff, 0x00000000, 0x00000000, 0x00000000,
        0x63c40007, 
       },
       {
        0x00010216, 0x00000000, 0x00010000, 0x00000000, 0x00000000, 0x00000000,
        0x00000000, 0x00000000, 0x00000000, 0xffff0000, 0x00000000, 0x00000000,
        0x1fa20007, 
       },
       {
        0x00010216, 0x00000000, 0x00010000, 0x00000000, 0x00000000, 0x00000000,
        0x00000000, 0x00000000, 0x00000000, 0x0000ffff, 0x00000000, 0x00000000,
        0x3ff10007, 
       },
       {
        0x00010216, 0x00000000, 0x00010000, 0x00000000, 0x00000000, 0x00000000,
        0x00000000, 0x00000000, 0x00000000, 0x00000000, 0xffff0000, 0x00000000,
        0x8f200007, 
       },
   };   // end dma_loading_pvb

//****************************************************************************
//* Calculate CRC32 of parallel vector set
//****************************************************************************
void
CSCDmaLoadingDiag::dmaLoadingCalcCRC32(csc::UINT32 &crc, unsigned char* buf,
                                csc::UINT32 bufSize)
{

    unsigned char mirror;

    while (bufSize-- > 0) {
	mirror = dma_loading_byte_mirror[*buf];
        crc = (crc << 8) ^
                dma_loading_crctab_posix[(unsigned char)((crc >> 24) ^ mirror)];
        buf++;
    }
}

//****************************************************************************
//* Finalize CRC32 value
//****************************************************************************
void
CSCDmaLoadingDiag::dmaLoadingFinalCRC32(csc::UINT32 &crc)
{
        
    csc::UINT32 result = dma_loading_byte_mirror[(crc & 0xff)];

    result |= (dma_loading_byte_mirror[((crc >> 8) & 0xff)] << 8);
    result |= (dma_loading_byte_mirror[((crc >> 16) & 0xff)] << 16);
    result |= (dma_loading_byte_mirror[((crc >> 24) & 0xff)] << 24);
    crc     = ~result;
}

//****************************************************************************
//* Initialize selected DPIN card
//****************************************************************************
void
CSCDmaLoadingDiag::initDpin96Board(int brdOffset)
{
   // init the channel map (VPM)
   // Arg '0' indicates this is the first DPIN96 board in the testhead.
   // '1' would indicate the 2nd board, etc.
   // Initialize each board just once, not once per omni.

   /*static bool board_initialized[MAX_BOARDS] = {
      false, false, false, false, false, false, false, false,
      false, false, false, false, false, false, false, false,
      false, false, false, false, false, false, false, false,
      false, false, false, false, false, false, false, false,
      false, false, false, false, false, false, false, false
      };*/

   {
      /*sout << " begin DPIN96 init " << endl;
      sout << " init this brd as board offset " << brdOffset << endl;
	  m_DCInterface->LogMessage(1,sout);*/
      pDPIN96->init(brdOffset);
      pRT->w_rt_vp_init(brdOffset);
      pDPIN96->enableComparator(dpin96::SIG_SysAll);
      // The next line is not needed when Omni internal loopback is used.
      //pDPIN96->driverEnable(dpin96::SIG_SysAll);

      CSCTesterMode  *tmode = CSCTesterMode::getInstance();

      if (tmode->getTesterMode() == csc::keSimulation)  {
         // supplemental_init(dpin96::Page_Omni_0, brdOffset);
      }

      //board_initialized[brdOffset] = true;
      /*sout << " end DPIN96 init " << endl;
	  m_DCInterface->LogMessage(1,sout);*/
   };

}  // end CSCDmaLoadingDiag::initDpin96Board

//****************************************************************************
//* Initialize VMC
//****************************************************************************
void
CSCDmaLoadingDiag::mc_init(csc::UINT32 pageData)
{

   // There are two "first-time" flags:  one for MCFPGA0,
   // and other for MCFPGA1.
   /*static bool dm_init_first_time[MAX_BOARDS*2] = {
      true, true, true, true, true, true, true, true,
      true, true, true, true, true, true, true, true,
      true, true, true, true, true, true, true, true,
      true, true, true, true, true, true, true, true,
      true, true, true, true, true, true, true, true
      };*/

   // convert the MC pageData (a 5-bit field) into a
   // 1-bit number used to index the "first_time" array.
   int pageDataModulo2 = pageData - dpin96::Page_MemCtrl_0;

   /*sout << "Now doing MC init for VMC " << endl;
   m_DCInterface->LogMessage(1,sout);*/
   // Andy says that VMC_RST is currently a no-op.  2006-FEB-03.
   pDPIN96->writePageDPIN96Reg(pageData, A_VMC_RST, 1);
   //dm_init_first_time[pageDataModulo2] = false;

   for (int n = 0; n < 48; n++) {
      pDPIN96->writePageDPIN96Reg(pageData, A_VMC_SIGNAL_ID + 4*n, 0x1000 | n);
   }

   // do not poll MC_DM_STAT, just wait 10 usec, per Dennis Meyer, 2005-04-27
   CSCUtilImpl::DMD_wait(10.0E-06);

} // end CSCDmaLoadingDiag::mc_init

//****************************************************************************
//* The entry point for the test "MC DMA Stream Loading Verify"
//****************************************************************************
CSC::Diag::teDiagResult 
CSCDmaLoadingDiag::mc_basic_dma_load(csc::UINT32 section, int brdOffset)
{
   //csc::UINT32 omniPage;
   //csc::UINT32 omniSection;
   //csc::UINT32 ICsection;
   //csc::UINT32 mcPage;
   //csc::UINT32 mcSection;
   //csc::UINT32 ICpage;
   const int mcAllPage            = dpin96::Page_MemCtrl_All;
   CSC::Diag::teDiagResult result = CSC::Diag::keCalDiagPass;

	sprintf(m_speBuf, "MCFPGA basic DMA stream loading verify, Asic %u", section); // 32_to_64_porting 
	//m_DCInterface->m_dlog->DLogSubtitle( m_speBuf );
	

   setSlice(section - MCFPGA0);
   switch (section)  {
   case MCFPGA0:
   case OMNI0:
      //omniPage    = dpin96::Page_Omni_0;
      //omniSection = OMNI0;
      //mcPage      = dpin96::Page_MemCtrl_0;
      //mcSection   = section;
      //ICpage      = dpin96::Page_IC_0;
      //ICsection   = IC0;
      break;
   case MCFPGA1:
   case OMNI1:
      //omniPage    = dpin96::Page_Omni_1;
      //omniSection = OMNI1;
      //mcPage      = dpin96::Page_MemCtrl_1;
      //mcSection   = section;
      //ICpage      = dpin96::Page_IC_0;
      //ICsection   = IC0;
      break;
   default:
      cerr << "Unknown MC section selected in mc_basic_dma_load." << endl;
      return(CSC::Diag::keCalDiagFail);
      break;
   }

   initDpin96Board(brdOffset);

   if (dmaLoadingVecPattern(mcAllPage, LOADING_START_ADDRESS) == false) {
      result = CSC::Diag::keCalDiagFail;
   }

   return(result);

} // end CSCDmaLoadingDiag::mc_basic_dma_load

//****************************************************************************
//* The entry point for the test "MC DMA Stream Loading Stress Test"
//****************************************************************************
CSC::Diag::teDiagResult 
CSCDmaLoadingDiag::mc_stress_dma_load(csc::UINT32 section, int brdOffset)
{
   //csc::UINT32 omniPage;
   //csc::UINT32 omniSection;
   //csc::UINT32 ICsection;
   //csc::UINT32 mcPage;
   //csc::UINT32 mcSection;
   //csc::UINT32 ICpage;
   const int mcAllPage            = dpin96::Page_MemCtrl_All;
   CSC::Diag::teDiagResult result = CSC::Diag::keCalDiagPass;

	sprintf(m_speBuf, "MCFPGA basic DMA stream loading verify, Asic %u", section); 
	//m_DCInterface->m_dlog->DLogSubtitle( m_speBuf );
	

   setSlice(section - MCFPGA0);
   switch (section)  {
   case MCFPGA0:
   case OMNI0:
      //omniPage    = dpin96::Page_Omni_0;
      //omniSection = OMNI0;
      //mcPage      = dpin96::Page_MemCtrl_0;
      //mcSection   = section;
      //ICpage      = dpin96::Page_IC_0;
      //ICsection   = IC0;
      break;
   case MCFPGA1:
   case OMNI1:
      //omniPage    = dpin96::Page_Omni_1;
      //omniSection = OMNI1;
      //mcPage      = dpin96::Page_MemCtrl_1;
      //mcSection   = section;
      //ICpage      = dpin96::Page_IC_0;
      //ICsection   = IC0;
      break;
   default:
      cerr << "Unknown MC section selected in mc_basic_dma_load." << endl;
      return(CSC::Diag::keCalDiagFail);
      break;
   }

   initDpin96Board(brdOffset);

   if (dmaLoadingVecPatternStress( mcAllPage, m_start_loading_address)==false) {
      result = CSC::Diag::keCalDiagFail;
   }

   return(result);

} // end CSCDmaLoadingDiag::mc_stress_dma_load

//****************************************************************************
//* Prepare a pattern image for DMA transfer
//****************************************************************************
int
CSCDmaLoadingDiag::dmaLoadingFormDMAImage(csc::UINT32 *pattern_space, int memsize,
                                        int big_or_small)
{ 

   int                  index;
   int                  pvb_space;
   int                  pvb_counter;
   csc::UINT32          crc32;
   csc::UINT32 *        curr_ptr;

   if (big_or_small) {
      //**********************************************
      //* Make image bigger than specified size
      //**********************************************
      pvb_space   = memsize + 4;
      pvb_counter = pvb_space / 13;
      // To make the image bigger than specified size
      if ((pvb_space % 13) != 0) pvb_counter += 1;
   }
   else {
      //**********************************************
      //* Make image smaller than specified size
      //**********************************************
      pvb_space   = memsize - 4;
      pvb_counter = pvb_space / 13;
      // To make the image smaller than specified size
      if ((pvb_space % 13) == 0) pvb_counter -= 1;
   }

   //******************************************************************
   //* Use time as the seed to generate random number.
   //******************************************************************
   if (m_random_seed == 0) {
       time_t currTime;
       time(&currTime);
       struct tm tmBuf;
       struct tm *time_data = gmtime_r(&currTime, &tmBuf);
       m_random_seed = time_data->tm_year * 200 + (time_data->tm_mon + 1) * 100
				+ time_data->tm_mday * 50 
				+ time_data->tm_hour * 25
				+ time_data->tm_min  * 10 
				+ time_data->tm_sec;
   }

   curr_ptr    = pattern_space;
   *curr_ptr++ = dma_loading_pvs_header;   
   *curr_ptr++ = (csc::UINT32)(pvb_counter - 1); 
   for (int i = 0; i < pvb_counter; i++) {
       index = rand_r(&m_random_seed) % 10;
       for (int j = 0; j < 13; j++) {
           *curr_ptr++ = dma_loading_pvb[index][j];
       }
   }
   *curr_ptr++ = dma_loading_pvs_tail;

   crc32 = 0xFFFFFFFF;
   dmaLoadingCalcCRC32(crc32, (unsigned char*) pattern_space,
                                (curr_ptr - pattern_space) * 4);
   dmaLoadingFinalCRC32(crc32);
   *curr_ptr++ = crc32;

   return((curr_ptr - pattern_space) * 4);

} // end CSCDmaLoadingDiag::dmaLoadingFormDMAImage

//****************************************************************************
//* Loading pattern through DMA and check the status of transferring 
//****************************************************************************
bool
CSCDmaLoadingDiag::dmaLoadingVerification(
   int                          section, 
   CSCDPIN96VecBlkTrnsp_RevC *  vec_bulk,
   unsigned char *              buff,
   csc::UINT32                  length, 
   csc::UINT32                  start_addr,
   unsigned int&                testID,
   const char *                 comment
)
{

   bool         ret;
   csc::UINT32  page;
   csc::UINT32  status = 0x003F0000;
   csc::UINT32  error1;
   csc::UINT32  error2;
   bool         dma_status = true;
   int          timeout = -1;
   char         comment2[50] = "";
   sprintf(comment2, "%s, Page_MemCtrl_ %d", comment, section);

   if (section == 0)    page = dpin96::Page_MemCtrl_0;
   else                 page = dpin96::Page_MemCtrl_1;

   ret = vec_bulk->loadDMADataParVector(section, start_addr, length, buff);
   
   dma_status &= m_DCInterface->m_dlog->DLog(
       testID + 6,
       comment2,
       ret,
       true,
       true,
       U_INT,
       " DMA process",
       DiagSupportLib::GetSlotNumber(),
       TR_NO_INT);
   
   if (ret == true) {
      //************************************************
      //* Check whether the loading process complete
      //************************************************
      timeout = 0;
      while (1) {
         pDPIN96->readPageDPIN96Reg(page, A_VMC_VLD_CSR, status);
         if (status & VMC_VLD_CSR_BUSY) {
            CSCUtilImpl::DMD_wait(1.0e-03);
            if (timeout > 10) {
                break;
            }
            timeout++; 
         }
         else {
            break;
         }
      }

      //sout << "Slot " << m_slot << "  Page_MemCtrl_" << section << ":" << endl;

      //********************************************
      //* Start to check the result of loading
      //********************************************
      if ((status & 0x003F0000) != 0) {
         sout << "Seed=" << m_random_seed << endl;
         if (status & VMC_VLD_CSR_BUSY) {
             sout << " - DMA timeout." << endl;
             m_DCInterface->LogMessage(1,sout);
         }
         else 
         if (timeout > 10) {
             sout << " - DMA no reponse and timeout." << endl;
             m_DCInterface->LogMessage(1,sout);
         }

         if (status & VMC_VLD_CSR_BAD_HEADERS) {
             pDPIN96->readPageDPIN96Reg(page, A_VMC_VLD_BAD_HDR_1ST_ERR, error1);
             pDPIN96->readPageDPIN96Reg(page, A_VMC_VLD_BAD_HDR_COUNT, error2);
             sout << " - First bad header at " << error1 << ", Total errors=" 
                  << error2 << "." << endl;
             m_DCInterface->LogMessage(1,sout);
         }
         if (status & VMC_VLD_CSR_BAD_CRC16) {
             pDPIN96->readPageDPIN96Reg(page, A_VMC_VLD_BAD_CRC16_1ST_ERR, error1);
             pDPIN96->readPageDPIN96Reg(page, A_VMC_VLD_BAD_CRC16_COUNT, error2);
             sout << " - First bad CRC16 at " << error1 << ", total errors="
                  << error2 << "." << endl;
             m_DCInterface->LogMessage(1,sout);
         }
         if (status & VMC_VLD_CSR_BAD_CRC32) {
             sout << " - Bad CRC32." << endl;
         }
         if (status & VMC_VLD_CSR_COUNT_MISMATCH) {
             pDPIN96->readPageDPIN96Reg(page, A_VMC_VLD_COUNT_ACTUAL, error1);
             pDPIN96->readPageDPIN96Reg(page, A_VMC_VLD_COUNT_EXPECT, error2);
             sout << " - Vector count mismatch, expect=" << error2 
                  << ", actual=" << error1  << "." << endl;
             m_DCInterface->LogMessage(1,sout);
         }
         if (status & VMC_VLD_CSR_SIG_MISMATCH) {
             sout << " - Signal count mismatch in PVB and PVS." << endl;
             m_DCInterface->LogMessage(1,sout);
         }

         //dma_status = false;
      }
      else {
         if (timeout > 10) {
             sout << " - DMA no reponse and timeout." << endl;
             m_DCInterface->LogMessage(1,sout);
             //dma_status = false;
         }
         else {
             //sout << " - Test pass." << endl;
         }
      }
      
   }
   
   dma_status &= m_DCInterface->m_dlog->DLog(
       testID,
       comment,
       status & 0x003F0000,
       0,
       0,
       U_INT,
       " Result Of Loading",
       DiagSupportLib::GetSlotNumber(),
       TR_NO_INT);
   dma_status &= m_DCInterface->m_dlog->DLog(
       testID + 5,
       comment,
       timeout,
       0,
       10,
       U_INT,
       " Timeout",
       DiagSupportLib::GetSlotNumber(),
       TR_NO_INT);
   
   //else {
       
      //sout << " - DMA process failed." << endl;
      //dma_status = false;
   //}
   
   testID += 10;

   return(dma_status);

} // end CSCDmaLoadingDiag::dmaLoadingVerification

//****************************************************************************
//* Form a specific size of pattern image to download through DMA.
//* The return status to tell whether the DMA transfer is pass.
//****************************************************************************
bool
CSCDmaLoadingDiag::dmaLoadingVecPattern(
   csc::UINT32          pageData, 
   csc::UINT32          start_addr
)
{

   const int      memsize              = 64 * 256; // unit: csc::UINT32
   const int      smaller_than_memsize = 0;
   const int      bigger_than_memsize  = 1;
   unsigned int   testID               = 0;

   bool           dma_status           = true;
   int            size;
   csc::UINT32 *  pattern_space;

   //m_DCInterface->m_dlog->DLogSubtitle( "MCFPGA basic pattern load in DMA mode" );

   mc_init(pageData);

   CSCDPIN96VecBlkTrnsp_RevC * vec_bulk = pDPIN96->getVecBlkTrnsp();

   pattern_space = new csc::UINT32[memsize + 100];

   /*sout << "Load pattern image in size of less than 64K bytes." << endl;
   m_DCInterface->LogMessage(1,sout);*/

   size = dmaLoadingFormDMAImage(pattern_space, (int)memsize,
                                                smaller_than_memsize);
   dma_status &= dmaLoadingVerification(0, vec_bulk,
                (unsigned char *)pattern_space, size, start_addr, testID, "Load pattern image in size of less than 64K bytes.");

   dma_status &= dmaLoadingVerification(1, vec_bulk,
                (unsigned char *)pattern_space, size, start_addr, testID, "Load pattern image in size of less than 64K bytes.");

   /*sout << "Load pattern image in size of bigger than 64K bytes." << endl;
   m_DCInterface->LogMessage(1,sout);*/

   size = dmaLoadingFormDMAImage(pattern_space, (int)memsize,
                                                bigger_than_memsize);
   dma_status &= dmaLoadingVerification(0, vec_bulk,
                (unsigned char *)pattern_space, size, start_addr, testID, "Load pattern image in size of bigger than 64K bytes.");

   dma_status &= dmaLoadingVerification(1, vec_bulk,
                (unsigned char *)pattern_space, size, start_addr, testID, "Load pattern image in size of bigger than 64K bytes.");

   delete [] pattern_space;

   return(dma_status);

} // end CSCDmaLoadingDiag::dmaLoadingVecPattern


//****************************************************************************
//* Form a specific size of pattern image to download through DMA repeatedly.
//* The return status to tell whether the DMA transfer is pass.
//****************************************************************************
bool
CSCDmaLoadingDiag::dmaLoadingVecPatternStress(
   csc::UINT32          pageData, 
   csc::UINT32          start_addr
)
{

   unsigned int            memsize              = m_memory_size;
   bool                    dma_status           = true;
   bool                    status               = true;
   int                     size;
   csc::UINT32 *           pattern_space;
   unsigned int	   	   vecsize;
   csc::UINT32 	   rev;
   csc::UINT32 	   ver;
   csc::UINT32 	   build;
   unsigned int        testID = 0;

   //m_DCInterface->m_dlog->DLogSubtitle( "MCFPGA basic pattern load in DMA mode" );

   mc_init(pageData);

   CSCDPIN96VecBlkTrnsp_RevC * vec_bulk = pDPIN96->getVecBlkTrnsp();

   if (m_memory_size == 0) {
      pDPIN96->getMCVersion ( 0, rev, ver, build );
      if (rev >= 5) {
         memsize = 0x19FFFFF0;
      }
      else {
         memsize = 0x0CFFFFF8;
      }
   }
   
   vecsize       = memsize / 13;
   pattern_space = new csc::UINT32[memsize + 100];
   sout.str("");

   /*sout << "Load pattern image in size of " << vecsize
	<< " vectors." << endl;*/
   //m_DCInterface->LogMessage(1,sout);

   size = dmaLoadingFormDMAImage(pattern_space, (int)memsize, 0);

   for (unsigned int count = 0; count < m_repeat_count; count++) {
      /*sout << endl << "Load counter = "  << count << endl;*/
	  //m_DCInterface->LogMessage(1,sout);
      sout.str("");
      sout << "Load pattern image in size of " << vecsize
           << " vectors, " << "Load counter = " << count << " ";
      status = dmaLoadingVerification(0, vec_bulk,
                   (unsigned char *)pattern_space, size,
		   start_addr + count * m_loading_address_step, testID, sout.str().c_str());
      if (status == true) {
         //sout << "DMA0 Status PASS" << endl << endl; 
      }
      else {
         dma_status = false;
         //sout << "DMA0 Status FAIL" << endl; 
      }
	  //m_DCInterface->LogMessage(1,sout);

      status = dmaLoadingVerification(1, vec_bulk,
                   (unsigned char *)pattern_space, size,
		   start_addr + count * m_loading_address_step, testID, sout.str().c_str());
      if (status == true) {
         //sout << "DMA1 Status PASS" << endl; 
      }
      else {
         dma_status = false;
         //sout << "DMA1 Status FAIL" << endl; 
      }
	  //m_DCInterface->LogMessage(1,sout);
      sout.str("");

   }

   delete [] pattern_space;

   return(dma_status);

} // end CSCDmaLoadingDiag::dmaLoadingVecPatternStress

#else   // DMA_LOADING_TEST_ENABLE
//****************************************************************************
//* The entry point for the test "MC DMA Stream Loading Verify"
//****************************************************************************
CSC::Diag::teDiagResult 
CSCDmaLoadingDiag::mc_basic_dma_load(csc::UINT32 section, int brdOffset)
{

   sout << "DMA Loading Test is disabled." << endl;
   m_DCInterface->LogMessage(1,sout);

   return(CSC::Diag::keCalDiagPass);

} // end CSCDmaLoadingDiag::mc_basic_dma_load

//****************************************************************************
//* The entry point for the test "MC DMA Stream Loading Stress Test"
//****************************************************************************
CSC::Diag::teDiagResult 
CSCDmaLoadingDiag::mc_stress_dma_load(csc::UINT32 section, int brdOffset)
{

   sout << "DMA Loading Test is disabled." << endl;
   m_DCInterface->LogMessage(1,sout);

   return(CSC::Diag::keCalDiagPass);

} // end CSCDmaLoadingDiag::mc_stress_dma_load

#endif  // DMA_LOADING_TEST_ENABLE

