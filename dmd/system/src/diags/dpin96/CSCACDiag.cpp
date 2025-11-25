/**********************************************************************
 * Module:  ACDiag.cpp
 *
 * Author:  Ben White
 *          Copyright 2004, Credence Systems Corporation
 *
 * Purpose: DPIN96 AC (runtime) Diagnostics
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
#include "UtilImpl.h"

#include "CSCACDiag.h"

#include "PhxUtils.h"
///<SPR_128061>	- redefinition problem
#ifdef H
#undef H
#endif
///</SPR_128061>

#define max(a,b)  (((a) > (b)) ? (a) : (b))
#define min(a,b)  (((a) < (b)) ? (a) : (b))


using namespace std;
using LTXC::Cosmos::MicroSecDelay;

#if defined(DPIN96_REV_B)
   const unsigned int NUM_WORDS_PER_VECT    = 6;
#endif
   const unsigned int NUM_WORDS_PER_VECT    = 7;
   const int NUM_WORDS_PER_CAPTURE = 3;


//  The "alt" address is used to work-around a bug in the BI firmware.
#define A_VMC_VLC_DIRECT_ACCESS_ALT  A_VMC_VLC_DIRECT_ACCESS_0
#define A_VMC_CLC_DIRECT_ACCESS_ALT  A_VMC_CLC_DIRECT_ACCESS_0

// Choose one of the above two incr values, depending on which
// access port we are using.
#if 1
#define VLC_CACHE_ADDR        A_VMC_VLC_DIRECT_ACCESS_ALT
#define CLC_CACHE_ADDR        A_VMC_CLC_DIRECT_ACCESS_ALT
#define VMC_CACHE_INCREMENT   (8)
#else
#define VLC_CACHE_ADDR        A_VMC_VLC_DIRECT_ACCESS
#define CLC_CACHE_ADDR        A_VMC_CLC_DIRECT_ACCESS
#define VMC_CACHE_INCREMENT   (4)
#endif



#if 0 && defined(CORRUPT_CHANNEL_36)
#define DRIVER_SOURCE_SELECTION
#endif


// offical xtor for SPE controller
CSCACDiag::CSCACDiag(unsigned int slot, CTaskBase *DCInterface) :
   m_firmwareLevel (keDpin96_unknown)
{
   m_slot   = slot;
   m_DCInterface = DCInterface;
   m_pMiniCal = NULL;

   setSlot(slot);
}

CSCACDiag::~CSCACDiag()
{
    delete [] m_pMiniCal;
};


// Parse / interpret environment variables pertaining to MC diags.
//##ModelId=41FA8A26036E
void CSCACDiag::UpdateCharParams()
{

	const char *chTemp = 0;
	///<SPR_128061> Does not exist in the "dcParams.xml" file
    if(!DiagSupportLib::GetCharParameter("NUM_VECTORS",  chTemp )){
		chTemp = "";
	}
    m_s_num_vectors = chTemp;
	///</SPR_128061>
   if ((m_s_num_vectors.c_str() == 0) || (m_s_num_vectors == ""))  {
      m_num_vectors = 8192;
   }
   else  {
      // convert num vectors string to integer, and assume the value is
      // decimal.
      m_num_vectors = strtol(m_s_num_vectors.c_str(), 0, 10) + 2;
   }

   if(!DiagSupportLib::GetCharParameter("START_ADDR",  chTemp )){
	   chTemp = "";
   }
   m_s_start_addr = chTemp;
   if ((m_s_start_addr.c_str() == 0) || (m_s_start_addr == ""))  {
      m_start_address = 0;
   }
   else  {
      // convert address string to integer, and assume the value is hex.
      m_start_address = strtol(m_s_start_addr.c_str(), 0, 16);
   }

   if(!DiagSupportLib::GetCharParameter("ADDR_INC",  chTemp )){
	   chTemp = "";
   }
   m_s_addr_inc = chTemp;
   if ((m_s_addr_inc.c_str() == 0) || (m_s_addr_inc == ""))  {
      m_address_increment = 0;
   }
   else  {
      m_address_increment = strtol(m_s_addr_inc.c_str(), 0, 16);
   }

   if(!DiagSupportLib::GetCharParameter("MAX_FAIL",  chTemp )){
	   chTemp = "";
   }
   m_s_max_fail = chTemp;
   if ((m_s_max_fail.c_str() == 0) || (m_s_max_fail == ""))  {
      m_max_fail = 16;
   }
   else  {
      // convert maxfail string to integer, and assume the value is decimal.
      m_max_fail = strtol(m_s_max_fail.c_str(), 0, 10);
   }

   if(!DiagSupportLib::GetCharParameter("INIT",  chTemp )){
	   chTemp = "";
   }
   m_s_mc_init = chTemp;
   if ((m_s_mc_init.c_str() == 0) || (m_s_mc_init == ""))  {
      m_enable_init = true;
   }
   else  {
      if (strcmp(m_s_mc_init.c_str(), "0") == 0)  {
         m_enable_init = false;
      }
      else  {
         m_enable_init = true;
      }
   }

   const unsigned int default_period = 0x8000;  // 0x8000 = ~~ 640 nsec
   if(!DiagSupportLib::GetCharParameter("PERIOD",  chTemp )){
	   chTemp = "";
   }
   m_s_period = chTemp;
   if ((m_s_period.c_str() == 0) || (m_s_period == ""))  {
      m_period = default_period;
   }
   else  {
      // convert period string to integer, and assume the value is hex.
      m_period = strtol(m_s_period.c_str(), 0, 16);
   }

   if(!DiagSupportLib::GetCharParameter("PERIOD_DECR",  chTemp )){
	   chTemp = "";
   }
   m_s_period_decr = chTemp;
   if ((m_s_period_decr.c_str() == 0) || (m_s_period_decr == ""))  {
      // default is not to do any auto-decrement.
      m_period_decr = 0;
   }
   else  {
      // convert auto-decr string to integer, and assume the value is hex.
      m_period_decr = strtol(m_s_period_decr.c_str(), 0, 16);
   }

	///<SPR_128061> Does not exist in the "dcParams.xml" file
   if(!DiagSupportLib::GetCharParameter("RELOAD_COUNT",  chTemp )){
	   chTemp = "";
   }
   m_s_reload_count = chTemp;
   ///</SPR_128061>
   if ((m_s_reload_count.c_str() == 0) || (m_s_reload_count == ""))  {
      // 0 means reload does not stop.
      m_reload_count = 0;
   }
   else  {
      // convert reload count string to integer, and assume the value is
      // decimal.
      m_reload_count = strtol(m_s_reload_count.c_str(), 0, 10) ;
   }

   // Calculate default sleep interval for use in simulation runs.
   // It depends on the number of channels being simulated.
   m_sleep_interval = ((n_board_chnl / 8) + 1) * 2;


   // Edge time T2
   if(!DiagSupportLib::GetCharParameter("T2",  chTemp )){
	   chTemp = "";
   }
   m_s_t2 = chTemp;
   if ((m_s_t2.c_str() == 0) || (m_s_t2 == ""))  {
      m_t2 = 0;
   }
   else  {
      // convert string to integer, and assume the value is decimal.
      m_t2 = strtol(m_s_t2.c_str(), 0, 10) ;
   }

   // Edge time T3
   if(!DiagSupportLib::GetCharParameter("T3",  chTemp )){
	   chTemp = "";
   }
   m_s_t3 = chTemp;
   if ((m_s_t3.c_str() == 0) || (m_s_t3 == ""))  {
      m_t3 = 60000;
   }
   else  {
      // convert string to integer, and assume the value is
      // decimal.
      m_t3 = strtol(m_s_t3.c_str(), 0, 10) ;
   }

   // Edge time T4
   if(!DiagSupportLib::GetCharParameter("T4",  chTemp )){
	   chTemp = "";
   }
   m_s_t4 = chTemp;
   if ((m_s_t4.c_str() == 0) || (m_s_t4 == ""))  {
      m_t4 = 60000;
   }
   else  {
      // convert string to integer, and assume the value is
      // decimal.
      m_t4 = strtol(m_s_t4.c_str(), 0, 10) ;
   }

   // Double pulse period
   if(!DiagSupportLib::GetCharParameter("DBL_PULSE_PERIOD",  chTemp )){
	   chTemp = "";
   }
   m_s_dbl_pulse_period = chTemp;
   if ((m_s_dbl_pulse_period.c_str() == 0) || (m_s_dbl_pulse_period == ""))  {
      m_dbl_pulse_period = 0x2000;
   }
   else  {
      // convert string to integer, and assume the value is
      // decimal.
      m_dbl_pulse_period = strtol(m_s_dbl_pulse_period.c_str(), 0, 16) ;
   }


   // Double pulse t1
   if(!DiagSupportLib::GetCharParameter("DBL_PULSE_T1",  chTemp )){
	   chTemp = "";
   }
   m_s_dbl_pulse_t1 = chTemp;
   if ((m_s_dbl_pulse_t1.c_str() == 0) || (m_s_dbl_pulse_t1 == ""))  {
      m_dbl_pulse_t1 = 10000;
   }
   else  {
      // convert string to integer, and assume the value is
      // decimal.
      m_dbl_pulse_t1 = strtol(m_s_dbl_pulse_t1.c_str(), 0, 10) ;
   }

   // Double pulse widt
   if(!DiagSupportLib::GetCharParameter("DBL_PULSE_T2",  chTemp )){
	   chTemp = "";
   }
   m_s_dbl_pulse_t2 = chTemp;
   if ((m_s_dbl_pulse_t2.c_str() == 0) || (m_s_dbl_pulse_t2 == ""))  {
      m_dbl_pulse_t2 = 40000;
   }
   else  {
      // convert string to integer, and assume the value is
      // decimal.
      m_dbl_pulse_t2 = strtol(m_s_dbl_pulse_t2.c_str(), 0, 10) ;
   }

   // Double pulse t3
   if(!DiagSupportLib::GetCharParameter("DBL_PULSE_T3",  chTemp )){
	   chTemp = "";
   }
   m_s_dbl_pulse_t3 = chTemp;
   if ((m_s_dbl_pulse_t3.c_str() == 0) || (m_s_dbl_pulse_t3 == ""))  {
      m_dbl_pulse_t3 = 80000;
   }
   else  {
      // convert string to integer, and assume the value is
      // decimal.
      m_dbl_pulse_t3 = strtol(m_s_dbl_pulse_t3.c_str(), 0, 10) ;
   }

   // Double pulse t4
   if(!DiagSupportLib::GetCharParameter("DBL_PULSE_T4",  chTemp )){
	   chTemp = "";
   }
   m_s_dbl_pulse_t4 = chTemp;
   if ((m_s_dbl_pulse_t4.c_str() == 0) || (m_s_dbl_pulse_t4 == ""))  {
      m_dbl_pulse_t4 = 130000;
   }
   else  {
      // convert string to integer, and assume the value is
      // decimal.
      m_dbl_pulse_t4 = strtol(m_s_dbl_pulse_t4.c_str(), 0, 10) ;
   }

   // Double pulse strobe offset
   if(!DiagSupportLib::GetCharParameter("DBL_PULSE_STROBE_OFF",  chTemp )){
	   chTemp = "";
   }
   m_s_dbl_pulse_strobe_off = chTemp;
   if ((m_s_dbl_pulse_strobe_off.c_str() == 0) || (m_s_dbl_pulse_strobe_off == ""))  {
      m_dbl_pulse_strobe_off = 20000;
   }
   else  {
      // convert string to integer, and assume the value is
      // decimal.
      m_dbl_pulse_strobe_off = strtol(m_s_dbl_pulse_strobe_off.c_str(), 0, 10) ;
   }

   // Slew rate pulse period
   ///<SPR_128061> Does not exist in the "dcParams.xml"
   if(!DiagSupportLib::GetCharParameter("SLEW_RATE_PERIOD",  chTemp )){
	   chTemp = "";
   }
   m_s_slew_rate_period = chTemp;
   if ((m_s_slew_rate_period.c_str() == 0) || (m_s_slew_rate_period == ""))  {
      m_slew_rate_pulse_period = 0x1000;
   }
   else  {
      // convert string to integer, and assume the value is
      // decimal.
      m_slew_rate_pulse_period = strtol(m_s_slew_rate_period.c_str(), 0, 16) ;
   }


   //Slew rate pulse t1
   if(!DiagSupportLib::GetCharParameter("SLEW_RATE_T1",  chTemp )){
	   chTemp = "";
   }
   m_s_slew_rate_t1 = chTemp;
   if ((m_s_slew_rate_t1.c_str() == 0) || (m_s_slew_rate_t1 == ""))  {
      m_slew_rate_pulse_t1 = 20000;
   }
   else  {
      // convert string to integer, and assume the value is
      // decimal.
      m_slew_rate_pulse_t1 = strtol(m_s_slew_rate_t1.c_str(), 0, 10) ;
   }

   // Slew rate pulse t2
   if(!DiagSupportLib::GetCharParameter("SLEW_RATE_T2",  chTemp )){
	   chTemp = "";
   }
   m_s_slew_rate_t2 = chTemp;
   if ((m_s_slew_rate_t2.c_str() == 0) || (m_s_slew_rate_t2 == ""))  {
      m_slew_rate_pulse_t2 = 60000;
   }
   else  {
      // convert string to integer, and assume the value is
      // decimal.
      m_slew_rate_pulse_t2 = strtol(m_s_slew_rate_t2.c_str(), 0, 10) ;
   }

   // Slew rate VIH
   if(!DiagSupportLib::GetCharParameter("SLEW_RATE_VIH",  chTemp )){
	   chTemp = "";
   }
   m_s_slew_rate_vih = chTemp;
   if ((m_s_slew_rate_vih.c_str() == 0) || (m_s_slew_rate_vih == ""))  {
      m_slew_rate_vih = 5.0;
   }
   else  {
      // convert string to integer, and assume the value is
      // decimal.
      m_slew_rate_vih = strtod(m_s_slew_rate_vih.c_str(), 0) ;
   }


   // Slew rate VIL
   if(!DiagSupportLib::GetCharParameter("SLEW_RATE_VIL",  chTemp )){
	   chTemp = "";
   }
   m_s_slew_rate_vil = chTemp;
   if ((m_s_slew_rate_vil.c_str() == 0) || (m_s_slew_rate_vil == ""))  {
      m_slew_rate_vil = 0.0;
   }
   else  {
      // convert string to integer, and assume the value is
      // decimal.
      m_slew_rate_vil = strtod(m_s_slew_rate_vil.c_str(), 0) ;
   }


   // Slew rate voh_incid
	///<SPR_128061> Does not exist in the "dcParams.xml" file
   if(!DiagSupportLib::GetCharParameter("SLEW_RATE_VOH_INCID",  chTemp )){
	   chTemp = "";
   }
   m_s_slew_rate_voh_incid = chTemp;
   ///</SPR_128061>
   if ((m_s_slew_rate_voh_incid.c_str() == 0) || (m_s_slew_rate_voh_incid == ""))  {
      m_slew_rate_voh_incid = 1.35;
   }
   else  {
      // convert string to integer, and assume the value is
      // decimal.
      m_slew_rate_voh_incid = strtod(m_s_slew_rate_voh_incid.c_str(), 0) ;
   }

   // Slew rate vol_incid
	///<SPR_128061> Does not exist in the "dcParams.xml" file
   if(!DiagSupportLib::GetCharParameter("SLEW_RATE_VOL_INCID",  chTemp )){
	   chTemp = "";
   }
   m_s_slew_rate_vol_incid = chTemp;
   ///</SPR_128061>
   if ((m_s_slew_rate_vol_incid.c_str() == 0) || (m_s_slew_rate_vol_incid == ""))  {
      m_slew_rate_vol_incid = 0.3;
   }
   else  {
      // convert string to integer, and assume the value is
      // decimal.
      m_slew_rate_vol_incid = strtod(m_s_slew_rate_vol_incid.c_str(), 0) ;
   }


   // Slew rate voh_refl
	///<SPR_128061> Does not exist in the "dcParams.xml" file
   if(!DiagSupportLib::GetCharParameter("SLEW_RATE_VOH_REFL",  chTemp )){
	   chTemp = "";
   }
   m_s_slew_rate_voh_refl = chTemp;
   ///</SPR_128061>
   if ((m_s_slew_rate_voh_refl.c_str() == 0) || (m_s_slew_rate_voh_refl == ""))  {
      m_slew_rate_voh_refl = 2.7;
   }
   else  {
      // convert string to integer, and assume the value is
      // decimal.
      m_slew_rate_voh_refl = strtod(m_s_slew_rate_voh_refl.c_str(), 0) ;
   }


   // Slew rate vol_refl
   if(!DiagSupportLib::GetCharParameter("SLEW_RATE_VOL_REFL",  chTemp )){
	   chTemp = "";
   }
   m_s_slew_rate_vol_refl = chTemp;
   if ((m_s_slew_rate_vol_refl.c_str() == 0) || (m_s_slew_rate_vol_refl == ""))  {
      m_slew_rate_vol_refl = 1.45;
   }
   else  {
      // convert string to integer, and assume the value is
      // decimal.
      m_slew_rate_vol_refl = strtod(m_s_slew_rate_vol_refl.c_str(), 0) ;
   }

   if(!DiagSupportLib::GetCharParameter("SLEW_RATE_TIME",  chTemp )){
	   chTemp = "";
   }
   m_s_slew_rate_time = chTemp;
   if ((m_s_slew_rate_time.c_str() == 0) || (m_s_slew_rate_time == ""))  {
      m_slew_rate_time = 1.5;
   }
   else  {
      // convert string to integer, and assume the value is
      // decimal.
      m_slew_rate_time = strtod(m_s_slew_rate_time.c_str(), 0) ;
   }

}


void CSCACDiag::setFirmwareLevel(teFirmwareLevel level)
{
   // Set the flag indicating if the hardware is VMC firmware or other.
   m_firmwareLevel = level;
}

CSCACDiag::teFirmwareLevel CSCACDiag::getFirmwareLevel(void)
{
   // Return a flag indicating if the hardware is VMC firmware or other.
   return(m_firmwareLevel);
}

// Use the same rules for determining firmware revision as used in the
// CSCDPIN96VecBlkTrnsp_RevC class.  That's where this function was copied
// from.
void CSCACDiag::checkFirmware( )
{
    setFirmwareLevel(keDpin96_unknown);
    CSCFPGAVersion m_fpga0( "MC0", 0, 0, 0 );
    CSCFPGAVersion m_fpga1( "MC1", 0, 0, 0 );
    csc::UINT32  mcPage;

    CSCTHConfigMap    *pTHConfig   = CSCTHConfigMap::getInstance();
    csc::teOnlineMode testerMode   = pTHConfig->get_THConfigMode();


    CSCFPGAVersion vmcFPGA ( "MC0", 4, 0, 0 );

    if ( testerMode == csc::keOnline ) {

      csc::UINT32 uiMajor = 0;
      csc::UINT32 uiMinor = 0;
      csc::UINT32 uiBuild = 0;
      for (csc::UINT32 mc_num =0; mc_num < 2; mc_num++ ) {
         switch (mc_num) {
         case 0:
            mcPage      = dpin96::Page_MemCtrl_0;
            break;
         case 1:
            mcPage      = dpin96::Page_MemCtrl_1;
            break;
         default:
            cerr << "Unknown MC num selected in " << __func__ << endl;
            break;
         }

        if ( getFirmwareRev( mcPage, uiMajor, uiMinor, uiBuild ) == false) {
          return;
        }

        if( mc_num == 0 ) {
          m_fpga0.setMajorVer( uiMajor );
          m_fpga0.setMinorVer( uiMinor );
          m_fpga0.setBuildVer( uiBuild );
        } else if( mc_num == 1) {
          m_fpga1.setMajorVer( uiMajor );
          m_fpga1.setMinorVer( uiMinor );
          m_fpga1.setBuildVer( uiBuild );
        }
      }

      if( m_fpga0 > vmcFPGA ) {
         setFirmwareLevel(keDpin96_VMC);
      }
      else {
         setFirmwareLevel(keDpin96_Rev_C);
      }
    }

    if (getenv("DMD_DPIN96_VMC") != NULL){
       setFirmwareLevel(keDpin96_VMC);
    }


}

bool CSCACDiag::getFirmwareRev( csc::UINT32 mcPage, csc::UINT32 &major,
         csc::UINT32 &minor, csc::UINT32 &build )
{
   csc::UINT32 regData = 0;

   if ( pDPIN96->readPageDPIN96Reg( mcPage, A_VMC_FW_REV, regData ) == false ) {
      return false;
   }

   if ((regData == 0xFFFFFFFF) || (regData == 0xFFFFFF )) {
      return false;
   }
   major = (regData >> 16) & 0xFF;
   minor = (regData >> 8 ) & 0xFF;
   build =  regData & 0xFF;
   return true;
}


//##ModelId=41FA8A2702D1
void CSCACDiag::setBoardOffset(unsigned int offset)
{
   m_boardOffset = offset;
}

//##ModelId=41FA8A2702DA
unsigned int CSCACDiag::getBoardOffset(void)
{
   return(m_boardOffset);
}

int CSCACDiag::ACDiag_init(unsigned int slot, unsigned int slice)
{
   csc::UINT32  mcRev;

   UpdateCharParams();


   // if (chk_pg_file_open() == ERROR)  {
   //   return 1;
   // }


   // Which instrument (device) to test?  Loop through all boards
   // in the testhead, and test those which are Dpin96 type.
   CSCTHConfigMap *pTHConfig = CSCTHConfigMap::getInstance();
   CSCTHConfigMap::SlotConfigTable const &slotConfigMaps(pTHConfig->getConfigTable());
   for (CSCTHConfigMap::SlotConfigTable::const_iterator itr(slotConfigMaps.begin()), iEnd(slotConfigMaps.end()); itr != iEnd; ++itr) {
      if (itr->second.get_m_instrumentType() == csc::keInstrumentType_DPin96) {
        if (slot == itr->second.get_m_slot())  {
           pDPIN96 = new CSCDPIN96CardImp(itr->second.get_m_instInfoPtr(), slot, "");
           pDPIN96->disableMultiSite();   // 2005-12-08  BJW
           pRT = pDPIN96->getKalosRT();
           setSlot(slot);
           setSlice(slice);
           setBoardOffset(itr->second.get_m_sequence());

           /*sout << "Running MCFPGA diags for DPIN96 (slot) (" << slot << ")" << endl;
           m_DCInterface->LogMessage(1,sout);*/

           pRT->w_rt_init_vars();
           /*sout << "n_board_chnl=" << n_board_chnl << " n_omni=" << n_omni << endl;
           m_DCInterface->LogMessage(1,sout);*/

           chk_pg_1brd_offset_cd_vplist_init(getBoardOffset());

           pDPIN96->readPageDPIN96Reg(dpin96::Page_MemCtrl_0, A_MC_REV, mcRev);

			/*sprintf(m_speBuf, "--     Firmware Rev 0x%08x", mcRev);
			m_DCInterface->m_dlog->DLogSubtitle( m_speBuf );*/

           checkFirmware();

           break;
        }
      }
   }

   m_pMiniCal = new unsigned int[n_board_chnl];
   memset(m_pMiniCal, 0, n_board_chnl * sizeof(int));

   return 0;
}

void CSCACDiag::ACDiag_cleanup()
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


   // chk_pg_file_close();

}


// Reset the memory controller, and init DRAM.
// Gerald says we need to do this once per process,
// or perhaps once per power-up.
//##ModelId=41FA8A260329
void CSCACDiag::mc_init(csc::UINT32 pageData)
{
   static bool first_time  = true;

   // There are two "first-time" flags:  one for MCFPGA0,
   // and other for MCFPGA1.
   /*static bool dm_init_first_time[MAX_BOARDS*2] = {
      true, true, true, true, true, true, true, true,
      true, true, true, true, true, true, true, true,
      true, true, true, true, true, true, true, true,
      true, true, true, true, true, true, true, true,
      true, true, true, true, true, true, true, true
      };*/

   if (first_time == true)  {
      first_time = false;
      switch (m_enable_init)  {
      case true:
         /*sout << "MC_INIT is enabled." << endl;
         m_DCInterface->LogMessage(1,sout);*/
         break;
      case false:
         /*sout << "MC_INIT is disabled." << endl;
         m_DCInterface->LogMessage(1,sout);*/
         break;
      }
   }

   if (m_enable_init == false)  {
      return;
   }

   // convert the MC pageData (a 5-bit field) into a
   // 1-bit number used to index the "first_time" array.
   int pageDataModulo2 = pageData - dpin96::Page_MemCtrl_0;

   // if (dm_init_first_time[pageDataModulo2] == true)
   {
      switch (getFirmwareLevel()) {
         case keDpin96_Rev_C:
            /*sout << "Now doing MC init for rev C " << endl;
            m_DCInterface->LogMessage(1,sout);*/
            pDPIN96->writePageDPIN96Reg(pageData, A_MC_RST, 1);
            pDPIN96->writePageDPIN96Reg(pageData, A_MC_DM_INIT, 1);
            break;
         case keDpin96_VMC:
            /*sout << "Now doing MC init for VMC " << endl;
            m_DCInterface->LogMessage(1,sout);*/
            // Andy says that VMC_RST is currently a no-op.  2006-FEB-03.
         pDPIN96->writePageDPIN96Reg(pageData, A_VMC_RST, 1);
         break;
      default:
         /*sout << "Unknown firmware - not doing any MC reset " << endl;
         m_DCInterface->LogMessage(1,sout);*/
         break;
      }
      //dm_init_first_time[pageDataModulo2] = false;

      // do not poll MC_DM_STAT, just wait 10 usec, per Dennis Meyer, 2005-04-27
      CSCUtilImpl::DMD_wait(10.0E-06);
   }
}

// This function will wait until MC_DM_STAT (the Dram
// busy flag) goes low, or until the specified number
// of loop iterations has timed out.  This routine
// assumes that MC_DM_STAT is already high (1) upon
// entry.  If you don't want to blindly assume that,
// then call wait_for_dram_busy().
//##ModelId=41FA8A260332
int CSCACDiag::check_dram_busy(unsigned int pageData, unsigned int timeout)
{
   csc::UINT32  dramStatus;
   const unsigned int    DRAM_BUSY = 1;
   CSCTesterMode  *tmode = CSCTesterMode::getInstance();

   if (tmode->getTesterMode() == csc::keSimulation)  {
      // This is a work-around for a timing problem in simulation:
      // the reset/init firmware logic takes too long to complete.
      // In hardware, it's faster than the CPU, but in simulation,
      // it's much slower.
      sleep(10);
   }

   dramStatus = DRAM_BUSY;
   while ((dramStatus == DRAM_BUSY) && (timeout > 0))  {
      pDPIN96->readPageDPIN96Reg(pageData, A_MC_DM_STAT, dramStatus);
      if (tmode->getTesterMode() == csc::keSimulation)  {
         sleep(m_sleep_interval);
      }
      else  {
         PhxUtils::DmdBus_waitMicroSecDly(DiagSupportLib::GetSlotNumber(), 1000);
      }
      timeout--;
   }

   if (timeout == 0)  {
      cerr << "Warning:  timeout occurred in check_dram_busy()!" << endl;
      return (-1);
   }

   return(0);
}


// Check to see if a pattern is running in Omni.
// This checks a single omni only!
//##ModelId=41FA8A260347
int CSCACDiag::check_pg_busy(unsigned int pageData, unsigned int timeout)
{
   csc::UINT32  pgStatus;
   const unsigned int    PG_BUSY = 1;

   if ((n_board_chnl <= 48)  && (pageData == dpin96::Page_Omni_1))  {
      return(0);
   }

   CSCTesterMode  *tmode = CSCTesterMode::getInstance();

   pgStatus = PG_BUSY;
   while ((pgStatus == PG_BUSY) && (timeout > 0))  {
      pDPIN96->readPageDPIN96Reg(pageData, A_PG_STAT, pgStatus);
      if (tmode->getTesterMode() == csc::keSimulation)  {
         // This is a work-around for a timing problem in simulation:
         // the reset/init firmware logic takes too long to complete.
         // In hardware, it's faster than the CPU, but in simulation,
         // it's much slower.
         sleep(m_sleep_interval);
      }
      else {
         PhxUtils::DmdBus_waitMicroSecDly(DiagSupportLib::GetSlotNumber(), 1000);
      }
      timeout--;
   }

   if (timeout == 0)  {
      m_DCInterface->m_dlog->DLogFailMessage(DiagSupportLib::GetSlotNumber(), 0, 0, "", "Warning:  timeout occurred in check_PG_busy()!");
      //cerr << "Warning:  timeout occurred in check_PG_busy()!" << endl;
      return (1);
   }

   return(0);
}


// Check the status of the main DPIN96 instruction FIFO.
// It is 512 words (instructions) deep, but here we will
// pause if the (current) depth exceeds 8 words.
//##ModelId=41FA8A260351
int CSCACDiag::check_bi_fifo_busy(unsigned int timeout)
{
   csc::UINT32  fifoDepth;
   const unsigned int    MAX_DEPTH = 8;

   CSCMessageDriverInterface *p_msgDvr = CSCMessageDriverInterface::getInstance();
   CSCTesterMode  *tmode = CSCTesterMode::getInstance();

   if (tmode->getTesterMode() == csc::keSimulation)  {
      // BI registers not available in simulation --
      // I guess we'll just assume that the FIFO is not full.
      return(0);
   }

   fifoDepth = 9999;
   while ((fifoDepth > MAX_DEPTH) && (timeout > 0))  {
      //pDPIN96->readPageDPIN96Reg(pageData, A_BI_FF_DPTH, fifoDepth);
      int slot = pDPIN96->getSlot();
      fifoDepth = p_msgDvr->readData(slot, A_BI_FF_DPTH);
      PhxUtils::DmdBus_waitMicroSecDly(DiagSupportLib::GetSlotNumber(), 1000);
      timeout--;
   }

   if (timeout == 0)  {
      cerr << "Warning:  timeout occurred in check_bi_fifo_busy()!" << endl;
      return (-1);
   }

   return(0);
}







// Set up the minimum necessities in history RAM for purposes
// of running the MC to OMNI transfer test:
//     - Clear history RAM
//     - Log all vectors / cycles

//##ModelId=41FA8A2700A1
void CSCACDiag::setup_history_ram(csc::UINT32 pageData, int brdOffset)
{
   const int  HISTORY_RAM_DEPTH = S_PG_HST_RAM_ALL;
   unsigned int section = pDPIN96->convertPageToSection(pageData);
   UINT64 arm_val[1] = {0xFFFFFFFF};

   // clear history RAM data.  The PG_HST_RAM_ALL register will write
   // to the full width of history RAM at a given address.
   for (int i=0; i<HISTORY_RAM_DEPTH; i++) {
      m_histCycCnt[i] = 0;
   }
   pRT->w_rt_hist_clear(section);

#if 0 & defined(DEBUG_MODE)
   sout << " setup_history_ram " << endl;
   m_DCInterface->LogMessage(1,sout);
#endif

   // Disable all triggers, and arm on refresh counter (the least
   // likely to occur).
   pRT->w_rt_hist_set_arm_en( section, RT_HIST_ARM_REF, RT_HIST_ARM_REF);
   pRT->w_rt_hist_set_arm_val(section, RT_HIST_ARM_REF, arm_val);
   pRT->w_rt_hist_set_trig_en(section, RT_HIST_TRIG_ALL, 0);

   // Capture first 64 (actually, 63) cycles.
   pRT->w_K2write(section, R_PG_ARM_MOD,  1);
   pRT->w_K2write(section, R_PG_TRIG_MOD, 1);

   // Disable static stop on fail
   pRT->w_rt_pg_set_stop_on_fail(section, FALSE);

   // Log fails only.
   pRT->w_K2write(section, R_PG_HST_MOD_SOF, 1);

   // Log according to ignore URAM STV bit.
   pRT->w_K2write(section, R_PG_HST_MOD_STV, 1);

   // Store up to 63 records in history RAM (the max?).
   pRT->w_rt_hist_set_cyc_ctr(OMNI, 63);

   // set starting location for capture.
   pRT->w_K2write(section, R_PG_HST_ADD, 0);

   // Use glitch registers to store expect data, for all 4 edges.
   for (int i=0+(brdOffset*96); i<(n_board_chnl+(brdOffset*96)); i++)  {
      // The given section (omni) only contains 48 registers, but
      // if VP RAM is initialized properly, the other 48 iterations
      // of this loop will be ignored (i.e. write to NULL channels).
      pRT->w_rt_vp_set_vp(i);
      pRT->w_K2write(section, R_TG_HST_MOD, 0xF);
      pRT->w_rt_vp_set_vp(RT_VP_NULL);
   }
}



// Program Omni timeset ram (TG_TS_RAM) -- this version uses RTlib functions
void CSCACDiag::setup_double_pulse_tset(csc::UINT32 pageData, csc_rt::UINT *vplist, int startChnl)
{
   const int numChannels = vplist[0];
   csc_rt::UINT  *t1 = new csc_rt::UINT[numChannels];
   csc_rt::UINT  *t2 = new csc_rt::UINT[numChannels];
   csc_rt::UINT  *t3 = new csc_rt::UINT[numChannels];
   csc_rt::UINT  *t4 = new csc_rt::UINT[numChannels];
   int  i;


   /*sout << " setup_tset_rt " << endl;
   m_DCInterface->LogMessage(1,sout);*/

   // We want the same timing on all channels.
   // Timing is expressed in Kalos units of 1 picosec.
   // Tip from Emil:  Until we have working AC cal,
   // use edge times that are multiples of 2.5 nsec.

   for (i=startChnl; i<numChannels; i=i+2)  {
      t1[i] = m_dbl_pulse_t1;   // DH/DL
      t2[i] = m_dbl_pulse_t2;	// DL
      t3[i] = m_dbl_pulse_t3;   // DH/DL
      t4[i] = m_dbl_pulse_t4;   // DL
   }
   for (i=!startChnl; i<numChannels; i=i+2)  {
      t1[i] = m_dbl_pulse_t1 + m_dbl_pulse_strobe_off;
      t2[i] = m_dbl_pulse_t2 + m_dbl_pulse_strobe_off;
      t3[i] = m_dbl_pulse_t3 + m_dbl_pulse_strobe_off;
      t4[i] = m_dbl_pulse_t4 + m_dbl_pulse_strobe_off;
   }

   for (i=0; i<NUM_EDGE_SET; i++)  {
      pRT->w_rt_tg_set_t1(vplist, i, t1);
      pRT->w_rt_tg_set_t2(vplist, i, t2);
      pRT->w_rt_tg_set_t3(vplist, i, t3);
      pRT->w_rt_tg_set_t4(vplist, i, t4);
   }

   delete [] t1;
   delete [] t2;
   delete [] t3;
   delete [] t4;
}

// Program Omni timeset ram (TG_TS_RAM) -- this version uses RTlib functions
//##ModelId=41FA8A2700AB
void CSCACDiag::setup_tset(csc::UINT32 pageData, csc_rt::UINT *vplist)
{
//
   const int numChannels = vplist[0];
   csc_rt::UINT  *t1 = new csc_rt::UINT[numChannels];
   csc_rt::UINT  *t2 = new csc_rt::UINT[numChannels];
   csc_rt::UINT  *t3 = new csc_rt::UINT[numChannels];
   csc_rt::UINT  *t4 = new csc_rt::UINT[numChannels];
   int  i;


   /*sout << " setup_tset_rt " << endl;
   m_DCInterface->LogMessage(1,sout);*/

   // Initialize the Cal RAM to all the same value (20 nsec).
   // For Omni loopback mode, this works okay.  For open loop
   // (signal path to DUT), the system default cal vals work better.
   {
      pRT->w_rt_vp_set_vp(RT_VP_ALL_CH);
      for (int i=0; i<512; i++)  {
         // pRT->w_K2writeOffset(section, R_TG_CAL_RAM, i, 0x400);
      }
      pRT->w_rt_vp_set_vp(RT_VP_NULL);
   }

   // We want the same timing on all channels.
   // Timing is expressed in Kalos units of 1 picosec.
   // Tip from Emil:  Until we have working AC cal,
   // use edge times that are multiples of 2.5 nsec.
   for (i=0; i<numChannels; i++)  {
      t1[i] = 0;
      t2[i] = m_t2;     // DH/DL at 0 nsec
      t3[i] = m_t3;     // DL at xxx nsec
      t4[i] = m_t4;     // strobe at yyy nsec
   }

   for (i=0; i<NUM_EDGE_SET; i++)  {
      pRT->w_rt_tg_set_t1(vplist, i, t1);
      pRT->w_rt_tg_set_t2(vplist, i, t2);  // Drive hi/lo edge
      pRT->w_rt_tg_set_t3(vplist, i, t3);
      pRT->w_rt_tg_set_t4(vplist, i, t4);  // compare edge
   }

   delete [] t1;
   delete [] t2;
   delete [] t3;
   delete [] t4;
}


// Program PATE V100 pin electronics
//##ModelId=41FA8A2700BD
void CSCACDiag::setup_pe(csc::UINT32 pageData, csc::UINT32 channels)
{
   const double  range = 8.0;
   const double   vih = 5.0;
   const double   vil = 0.0;
   const double   voh = 3.5;
   const double   vol = 1.5;
   int nullPins = dpin96::IC_VPM_SYS_NULL;

   unsigned int section = pDPIN96->convertPageToSection(pageData);

   /*sout << " setup_pe " << endl;
   m_DCInterface->LogMessage(1,sout);*/

   // Set channel reg to point to all channels entry of VPM.
   //pDPIN96->writePageDPIN96Reg(pageData, A_IC_CH_REG, channels);
   check_bi_fifo_busy(10);
   pRT->w_rt_vp_set_vp(RT_VP_ALL_CH);
   pRT->w_K2write(section, R_IC_CH_REG, channels);

   pDPIN96->setVIH( channels, range, vih );
   pDPIN96->setVIL( channels, range, vil );
   pDPIN96->setVOH( channels, range, voh );
   pDPIN96->setVOL( channels, range, vol );
   pDPIN96->disableVClamp( channels );
   for(int ch=0; ch<n_board_chnl; ch++){
      pDPIN96->loadPateDataByPin( ch, A_PE_DRV_CNTL, 0xF );
   }

   pDPIN96->driverEnable(channels);

   pRT->w_rt_vp_set_vp(RT_VP_NULL);
   pRT->w_K2write(section, R_IC_CH_REG, nullPins);

}

void CSCACDiag::setup_double_pulse_pe(csc::UINT32 pageData, csc::UINT32 channels, int startChnl)
{
   const double  range = 8.0;
   const double   vih = 5.0;
   const double   vil = 0.0;
   const double   voh = 3.5;
   const double   vol = 1.5;
   int nullPins = dpin96::IC_VPM_SYS_NULL;

   unsigned int section = pDPIN96->convertPageToSection(pageData);

   /*sout << " setup_pe " << endl;
   m_DCInterface->LogMessage(1,sout);*/

   // Set channel reg to point to all channels entry of VPM.
   //pDPIN96->writePageDPIN96Reg(pageData, A_IC_CH_REG, channels);
   check_bi_fifo_busy(10);
   pRT->w_rt_vp_set_vp(RT_VP_ALL_CH);
   pRT->w_K2write(section, R_IC_CH_REG, channels);

   pDPIN96->setVIH( channels, range, vih );
   pDPIN96->setVIL( channels, range, vil );
   pDPIN96->setVOH( channels, range, voh );
   pDPIN96->setVOL( channels, range, vol );
   pDPIN96->disableVClamp( channels );

   for(int ch=0; ch<n_board_chnl; ch++){
      pDPIN96->loadPateDataByPin( ch, A_PE_DRV_CNTL, 0xF );
   }

#if 0 & defined(DEBUG_MODE)
#ifdef DRIVER_SOURCE_SELECTION
   sout << "Driver Source Selection" << endl;
#else
   sout << "Comparator Source Selection" << endl;
#endif
   m_DCInterface->LogMessage(1,sout);
#endif

   for(int ch=!startChnl; ch<n_board_chnl; ch=ch+2){
#ifdef DRIVER_SOURCE_SELECTION
//Driver Source Selection: DATA_(1-#)
       pDPIN96->loadPateDataByPin( ch, A_PE_DRV_DIN_T, 0x80 ); // Sel_D_BP = 0
       pDPIN96->loadPateDataByPin( ch, A_PE_DRV_CFG, 0x9 );  //Sel-D0-OR=0, Sel-En0=0, Sel-D0=1
#else
//Comparator Source Selection:  Ch(1-#)
       pDPIN96->loadPateDataByPin( ch, A_PE_COMP_CFG, 0x1030 ); // Sel_C_BP = 0 && Sel-Ch1-Mux=1
#endif
   }
      pDPIN96->driverEnable(channels);

   pRT->w_rt_vp_set_vp(RT_VP_NULL);
   pRT->w_K2write(section, R_IC_CH_REG, nullPins);

}

// Program Omni format ram (TG_FS_RAM) -- this version uses RTlib functions
//##ModelId=41FA8A2700C7
void CSCACDiag::setup_fset(csc::UINT32 pageData, csc_rt::UINT *vplist)
{

   int i;

   const int numChannels = vplist[0];
   RtTgFmt  *f1 = new RtTgFmt[numChannels];
   RtTgFmt  *f2 = new RtTgFmt[numChannels];
   RtTgFmt  *f3 = new RtTgFmt[numChannels];
   RtTgFmt  *f4 = new RtTgFmt[numChannels];

   /*sout << " setup_fset_rt " << endl;
   m_DCInterface->LogMessage(1,sout);*/

   // Using examples from Table 2 of the DPIN96 timing SRS, program
   // edges 1 to DIS_EDGE.
   // Program edge 2 and 3 to G2L  (drv low unconditional, in RZ format)
   // Program edge 4 to ELVN_MLVO  (expect data = dataport N, mask bit =
   //     dataport O)

   for (i=0; i<numChannels; i++)  {
      f1[i] = (RtTgFmt) RT_FMT_DIS_EDGE;
      f2[i] = RT_FMT_DL;
      f3[i] = RT_FMT_DL;
      f4[i] = RT_FMT_ELVN_MLO;

#if 0
     // BJW, 2004-08-24:  disable IGNF in format logic RAM for the ELVN_MLO
     // format.  Change TG_FMT_IGNF (bits 16-20) from 1 to 0 (hi to low).
      pRT->w_rt_vp_set_vp(i);
     pRT->w_K2writeOffset(pageData, R_TG_FMT_LOG_RAM1,
        (csc_rt::UINT) (RT_FMT_ELVN_MLO & 0x3F), 0x01200040);
        // (csc_rt::UINT) RT_FMT_ELVN_MLO, 0x01210040);  // original value
      pRT->w_rt_vp_set_vp(RT_VP_NULL);
#endif
   }

   // FSET 0
   for (int i=0; i<1; i++)  {
      pRT->w_rt_tg_set_f1(vplist, i, f1);
      pRT->w_rt_tg_set_f2(vplist, i, f2);
      pRT->w_rt_tg_set_f3(vplist, i, f3);
      pRT->w_rt_tg_set_f4(vplist, i, f4);
   }

   // FSET 1
   for (i=0; i<numChannels; i++)  {
      // For this format set, change edge 2 to DH.  In effect,
      // it's drive high unconditional, in RZ format.
      f2[i] = RT_FMT_DH;
      f3[i] = RT_FMT_DL;
   }
   for (int i=1; i<NUM_EDGE_SET; i++)  {
      pRT->w_rt_tg_set_f1(vplist, i, f1);
      pRT->w_rt_tg_set_f2(vplist, i, f2);
      pRT->w_rt_tg_set_f3(vplist, i, f3);
      pRT->w_rt_tg_set_f4(vplist, i, f4);
   }

   //pDPIN96->enableComparator(channels);

   delete [] f1;
   delete [] f2;
   delete [] f3;
   delete [] f4;
}


// Program Omni format ram (TG_FS_RAM) -- this version uses RTlib functions
void CSCACDiag::setup_double_pulse_fset(csc::UINT32 pageData, csc_rt::UINT *vplist, int startChnl)
{
   int i;

   const int numChannels = vplist[0];
   RtTgFmt  *f1 = new RtTgFmt[numChannels];
   RtTgFmt  *f2 = new RtTgFmt[numChannels];
   RtTgFmt  *f3 = new RtTgFmt[numChannels];
   RtTgFmt  *f4 = new RtTgFmt[numChannels];

   /*sout << " setup_fset_rt " << endl;
   m_DCInterface->LogMessage(1,sout);*/

   // Using examples from Table 2 of the DPIN96 timing SRS, program
   // edges 1 to DIS_EDGE.
   // Program edge 2 and 3 to G2L  (drv low unconditional, in RZ format)
   // Program edge 4 to ELVN_MLVO  (expect data = dataport N, mask bit =
   //     dataport O)

   // FSET 0
   for (i=startChnl; i<numChannels; i=i+2)  {
      f1[i] = RT_FMT_DL;
      f2[i] = RT_FMT_DL;
      f3[i] = RT_FMT_DL;
      f4[i] = RT_FMT_DL;
   }

   for (i=!startChnl; i<numChannels; i=i+2)  {
      f1[i] = RT_FMT_ELVN_MLO;
      f2[i] = RT_FMT_ELVN_MLO;
      f3[i] = RT_FMT_ELVN_MLO;
      f4[i] = RT_FMT_ELVN_MLO;
   }

   pRT->w_rt_tg_set_f1(vplist, 0, f1);
    pRT->w_rt_tg_set_f2(vplist, 0, f2);
    pRT->w_rt_tg_set_f3(vplist, 0, f3);
    pRT->w_rt_tg_set_f4(vplist, 0, f4);

   // FSET 1
   for (i=startChnl; i<numChannels; i=i+2)  {
      // For this format set, change edge B and D to DH.
      f1[i] = RT_FMT_DH;
      f3[i] = RT_FMT_DH;
   }

   pRT->w_rt_tg_set_f1(vplist, 1, f1);
	pRT->w_rt_tg_set_f2(vplist, 1, f2);
	pRT->w_rt_tg_set_f3(vplist, 1, f3);
	pRT->w_rt_tg_set_f4(vplist, 1, f4);

   //pDPIN96->enableComparator(channels);

   delete [] f1;
   delete [] f2;
   delete [] f3;
   delete [] f4;
}





//##ModelId=41FA8A2700D2
void CSCACDiag::setup_period_ram(csc::UINT32 pageData)
{
   unsigned int section = pDPIN96->convertPageToSection(pageData);

   /*sout << " setup_period_ram " << endl;
   m_DCInterface->LogMessage(1,sout);*/

   // First clear all period RAM data.
   //for (int i=0; i<PERIOD_RAM_DEPTH; i++)
   for (int i=0; i < S_TG_PER_RAM; i++) {
      pRT->w_K2writeOffset(section, R_TG_PER_RAM, i, 0);
      check_bi_fifo_busy(10);
   }

   // Now set periods 0 and 1 to the user-specified value (or the default,
   // if not specified).
   // Present fail (PF) capture mode requires a period > 380 nsec for one
   // omni, or 680 nsec for two omni operation.
   cd_period = m_period * RtActivePeriod::Instance()->getActivePeriodLSB();
   /*sout << " period value = " << cd_period << " seconds." << endl;
   m_DCInterface->LogMessage(1,sout);*/
   for(int i=0; i < S_TG_PER_RAM; i++ )
   {
       pRT->w_K2writeOffset(section, R_TG_PER_RAM, i, m_period);
   }

   // Auto-decrement for the next run (i.e. for next pattern burst).
   // We decrement (rather than increment), so our diagnostics can
   // start with the easier (slower) periods first, and then gradually
   // run faster.
   m_period -= m_period_decr;

}


// Set up the minimum necessities in URAM for purposes
// of running the MC to OMNI transfer test:
//     - DRAM or SRAM start address
//     - LVM Cycle Count


// Load the URAM program for diags -- using RT lib functions.
//##ModelId=41FA8A2700DB
void CSCACDiag::setup_uram(csc::UINT32 pageData, int startAddr,
      csc::UINT32 cycCount, csc::UINT32 stopAddr )
{
   char buf[1024];
   const int loadAddr = 0;               // URAM data load address

   /*sout << " setup_uram_rt " << endl;
   m_DCInterface->LogMessage(1,sout);*/

   pRT->w_rt_asm_init(TRUE);

   sprintf(buf, "0:   lrp=1 ld@boc rpt no_cyc fca_rst fcb_rst");
   pRT->w_rt_asm_uram(buf);

   // Starting with MCFPGA rev "C" firmware, bit D31 of PG_URAM9 tells
   // the MCFPGA to jump to the specified vec mem address.
   // D31 == 0 means continue (increment)
   // D31 == 1 means branch to the address specified in D0:23.
   startAddr |= 0x80000000;

   sprintf(buf, "1:   next if [lv]  lvmstart=%u lvmcount=%u ", (unsigned int) startAddr, cycCount);  // 32_to_64_porting 
   strcat(buf,  "eset=0  stv lcnt lvm fca_en fcb_en ecr ");
   pRT->w_rt_asm_uram(buf);

   sprintf(buf, "2:   lrp=1 rpt no_cyc stop " );
   pRT->w_rt_asm_uram(buf);

   unsigned int section = pDPIN96->convertPageToSection(pageData);
   int status = pRT->w_rt_asm_load(section, loadAddr);
   if (status == ERROR)  {
      sout << endl << "Error:  URAM assemble/load error," << __FILE__ << ", "
      << __LINE__ << endl << endl;
      m_DCInterface->LogMessage(1,sout);
   }

   // Set pattern starting location
   pRT->w_K2write(section, R_PG_URAM_ADD, loadAddr);

}



// See the vector bit assignments in CSCMCDramDiag.cpp.
// They are lengthy; no sense in repeating them here.

// Pattern2 is a "do nothing" or background pattern that can be
// loaded repeatedly.
#if defined(DPIN96_REV_B)
static const csc::UINT32 test_pattern2[] = {
   // STV=0 on all vectors
   // Same STIL tag on each vector
   // Drive Lo, Compare Lo, no repeats.
   0x10000000, 0x00000002, 0x00000000, 0x00000000, 0x00000000, 0x00000000, // 0
   };
#endif
static const csc::UINT32 test_pattern2_rev_c[] = {
   // STV=0 on all vectors
   // Same STIL tag on each vector
   // Drive Lo, Compare Lo, no repeats.
   // Opcode = 0 (increment / continue)
   0x00010000, 0x00000000, 0x00000001, 0x00000000, 0x00000000, 0x00000000, 0x00000000, // 0
   };
// Vector format for DPIN96 MC Rev C firmware.
static const csc::UINT32 test_pattern2_vmc[] = {
   // STV=0 on all vectors
   // Same STIL tag on each vector
   // Drive Lo, Compare Lo, no repeats.
   // Opcode = 0 (increment / continue)
   //   w0          w1         w2          w3          w4          w5          w6
#ifdef CORRUPT_CHANNEL_36
   0x00030000, 0x00000000, 0x00000001, 0x00000000, 0x00000000, 0x00000000, 0x00180000, // 0
#else
   0x00030000, 0x00000000, 0x00000001, 0x00000000, 0x00000000, 0x00000000, 0x00000000, // 0
#endif
   //                      0x00000001   D64-64 = STV
   //                      0x00001F00   D72-76 = opcode
   };


// Pattern3 is a vector containing a force fail condition that can be
// loaded at selected locations in DRAM.
#if defined(DPIN96_REV_B)
static const csc::UINT32 test_pattern3[] = {
   // STV=0 on all vectors
   // Same STIL tag on each vector
   // Drive Hi (using data-independent format), Compare Lo, no repeat.
   0x10000001, 0x000000FE, 0x00000000, 0x00000000, 0x00000000, 0x00000000, // 0
   };
#endif
static const csc::UINT32 test_pattern3_rev_c[] = {
   // STV=0 on all vectors
   // Same STIL tag on each vector
   // Drive Hi (using data-independent format), Compare Lo, no repeat.
   // Opcode = 0 (increment / continue)
   0x007F0001, 0x00000000, 0x00000001, 0x00000000, 0x00000000, 0x00000000, 0x00000000, // 0
   };
static const csc::UINT32 test_pattern3_vmc[] = {
   // STV=0 on all vectors
   // Same STIL tag on each vector
   // Drive Hi (using data-independent format), Compare Lo, no repeat.
   0xDBDB0001, 0x00000000, 0x00000001, 0x00000000, 0x00000000, 0x00000000, 0x00000000, // 0
   //                      0x00000001   D64-64 = STV
   //                      0x00001F00   D72-76 = opcode
   };

#ifdef CORRUPT_CHANNEL_36
static const csc::UINT32 test_pattern4_rev_c[] = {
   // STV=0 on all vectors
   // Same STIL tag on each vector
   // Drive Hi (using data-independent format), Compare Lo, no repeat.
   // Opcode = 0 (increment / continue)
   0x007F0001, 0x00000000, 0x00000001, 0x00000000, 0x00000000, 0x00000000, 0x00000000, // 0
   };
static const csc::UINT32 test_pattern4_vmc[] = {
   // STV=0 on all vectors
   // Same STIL tag on each vector
   // Drive Hi (using data-independent format), Compare Lo, no repeat.
//   0xDEAD0001, 0x00000000, 0x00000001, 0x00000000, 0x00000000, 0x00000000, 0x00000000, // 0
//   0xDEAD0001, 0x00000000, 0x00000001, 0x00000000, 0x00010001, 0x00010000, 0x00000000, // 0 O=1, N=1, M=1
//   0xDEAD0001, 0x00000000, 0x00000001, 0x00000000, 0x00000001, 0x00010000, 0x00000000, // 0 O=1, N=0, M=1
     0xDBDB0001, 0x00000000, 0x00000001, 0x00000000, 0x00000000, 0x00000000, 0x00180000, // 0

   //                      0x00000001   D64-64 = STV
   //                      0x00001F00   D72-76 = opcode
   };
#endif


static const csc::UINT32 test_pattern5_rev_c[] = {
   // STV=0 on all vectors
   // Same STIL tag on each vector
   // Drive Hi (using data-independent format), Compare Lo, no repeat.
   // Opcode = 0 (increment / continue)
   0x007F0001, 0x00000000, 0x00000001, 0x00000000, 0x00000000, 0x00000000, 0x00000000, // 0
   };
static const csc::UINT32 test_pattern5_vmc[] = {
   // STV=0 on all vectors
   // Same STIL tag on each vector
   // Drive Hi (using data-independent format), Compare Lo, no repeat.
   0xDEAD0001, 0x00000000, 0x00000001, 0x00000000, 0x00000000, 0x00000000, 0x00000000, // 0
   //                      0x00000001   D64-64 = STV
   //                      0x00001F00   D72-76 = opcode
   };



static const csc::UINT32 test_pattern5_1_rev_c[] = {
   // STV=0 on all vectors
   // Same STIL tag on each vector
   // Drive Hi (using data-independent format), Compare Lo, no repeat.
   // Opcode = 0 (increment / continue)
   0x007F0001, 0x00000064, 0x00000001, 0x00000000, 0x00000000, 0x00000000, 0x00000000, // 0
   };
static const csc::UINT32 test_pattern5_1_vmc[] = {
   // STV=0 on all vectors
   // Same STIL tag on each vector
   // Drive Hi (using data-independent format), Compare Lo, no repeat.
   0xDEAD0001, 0x00000062, 0x00000101, 0x00000000, 0x00000000, 0x00000000, 0x00000000, // 0
   //                      0x00000001   D64-64 = STV
   //                      0x00001F00   D72-76 = opcode
   };


static const csc::UINT32 test_pattern6_rev_c[] = {
   // STV=0 on all vectors
   // Same STIL tag on each vector
   // Drive Hi (using data-independent format), Compare Lo, repeat 100.
   // Opcode = 0 (increment / continue)
   0x007F0001, 0x00000064, 0x00000001, 0x00000000, 0x00000000, 0x00000000, 0x00000000, // 0
   };
static const csc::UINT32 test_pattern6_vmc[] = {
   // STV=0 on all vectors
   // Same STIL tag on each vector
   // Drive Hi (using data-independent format), Compare Lo, repeat 100.
   0xDEAD0001, 0x00000062, 0x00000101, 0x00000000, 0x00000000, 0x00000000, 0x00000000, // 0
   //                      0x00000001   D64-64 = STV
   //                      0x00001F00   D72-76 = opcode
   };


static const csc::UINT32 test_pattern7_rev_c[] = {
   // STV=0 on all vectors
   // Same STIL tag on each vector
   // Drive Hi (using data-independent format), Compare Lo, repeat 100.
   // Opcode = 0 (increment / continue)
   0x007F0001, 0x00000064, 0x00000001, 0x00000000, 0xFFFFFFFF, 0x0000FFFF, 0x00000000, // 0
   };
static const csc::UINT32 test_pattern7_vmc[] = {
   // STV=0 on all vectors
   // Same STIL tag on each vector
   // Drive Hi (using data-independent format), Compare Hi, repeat 100.
   0xDEAD0001, 0x00000062, 0x00000101, 0x00000000, 0xFFFFFFFF, 0x0000FFFF, 0x00000000, // 0
   //                      0x00000001   D64-64 = STV
   //                      0x00001F00   D72-76 = opcode
   };



static const csc::UINT32 test_pattern_vfv_rev_c[] = {
   // STV=0 on all vectors
   // Same STIL tag on each vector
   // Drive Hi (using data-independent format), Compare Lo, no repeat.
   // Opcode = 0 (increment / continue)
   0x007F0000, 0x00000000, 0x00000001, 0x00000000, 0x00000000, 0x00000000, 0x00000000, // 0
   };
static const csc::UINT32 test_pattern_vfv_vmc[] = {
   // STV=0 on all vectors
   // Same STIL tag on each vector
   // Drive Hi (using data-independent format), Compare Lo, no repeat.
   0xDEAD0000, 0x00000000, 0x00000001, 0x00000000, 0x00000000, 0x00000000, 0x00000000, // 0
   //                      0x00000001   D64-64 = STV
   //                      0x00001F00   D72-76 = opcode
   };

// This function loads a binary test pattern (i.e. vector data)
// into DRAM in the specified DPIN96 board and memory controller.
// It uses a very low-level approach.
// This func always uses DRAM macro 0 (SABC) and 3-bit vector
// width mode.
// Count must be an integer multiple of 6.

//##ModelId=41FA8A270105
void CSCACDiag::load_test_pattern2(csc::UINT32 pageData, csc::UINT32 start_addr,
      csc::UINT32 count, unsigned int& expectFailCount,
      csc::UINT32& expectLFSR )
{
   unsigned int i;
   // bitStream is used to calculate the LFSR expect value.
   csc_rt::RT_BIT *bitStream = new csc_rt::RT_BIT[count];
   int failCycle = 0;

   /*sout << " Loading " << dec << count << " vectors to DRAM at addr "
        << hex << start_addr << endl;
   m_DCInterface->LogMessage(1,sout);*/

   mc_init(pageData);

   // The following steps come from the MC FPGA overview slides.

   setVectorAddress(pageData, start_addr);

   // Load 1 extra vector at the end, to hopefully fix an
   // "X" data problem observed in the DSIM signal scan.
   const int extra=1;

   // Write data to DRAM.
   // First, initialize the entire DRAM area (as specified by count)
   // to the zero (background) pattern.
   for (i=0; i<(count+extra)*NUM_WORDS_PER_VECT; i++)  {
      if ((i%NUM_WORDS_PER_VECT)<NUM_WORDS_PER_VECT)  {
         switch (getFirmwareLevel())  {
         case CSCACDiag::keDpin96_Rev_C:
            writeDramWord(pageData,
               (i%NUM_WORDS_PER_VECT),
               test_pattern2_rev_c[ i%NUM_WORDS_PER_VECT ]);
            break;
         case CSCACDiag::keDpin96_VMC:
            writeDramWord(pageData,
               (i%NUM_WORDS_PER_VECT), test_pattern2_vmc[ i%NUM_WORDS_PER_VECT ]);
            break;
         default:
            break;
         }
      }
   }
   flushVLCtoDram(pageData);
   /*sout << "Loading " << dec << extra
        << " extra vector(s) at end of pattern." << endl;
   m_DCInterface->LogMessage(1,sout);*/

   // Tag all vectors as pass initially.
   for (i=0; i<count; i++)  {
      bitStream[i] = 0;
   }

   // Now, store the "failing" vector at selected locations,
   // namely, at every (2**n) + 1 vector.
   //sout << showbase << hex ;
   for (i=1; i<24; i++)  {
      unsigned int foffset = ((1<<i) + 1);    // offset of fail vector from pat start
      unsigned int faddr   = foffset + start_addr;   // absolute addr of fail vector
      if (foffset > count)  {
         break;
      }
      bitStream[foffset] = 1;
      m_histCycCnt[failCycle] = foffset;
      failCycle++;

      check_dram_busy(pageData, 10);

      /*sout << "Loading fail vector at address " << faddr << endl;
      m_DCInterface->LogMessage(1,sout);*/
      // Set DRAM start address & flush to DRAM
      setVectorAddress(pageData, faddr);

      for (unsigned int j=0; j<NUM_WORDS_PER_VECT; j++)  {
         switch (getFirmwareLevel())  {
         case CSCACDiag::keDpin96_Rev_C:
            writeDramWord(pageData,
               (j%NUM_WORDS_PER_VECT),
               test_pattern3_rev_c[ j%NUM_WORDS_PER_VECT ]);
            break;
         case CSCACDiag::keDpin96_VMC:
            writeDramWord(pageData,
#ifdef CORRUPT_CHANNEL_36
               (j%NUM_WORDS_PER_VECT), test_pattern4_vmc[ j%NUM_WORDS_PER_VECT ]);
#else
               (j%NUM_WORDS_PER_VECT), test_pattern3_vmc[ j%NUM_WORDS_PER_VECT ]);
#endif
            break;
         default:
            break;
         }
      }
      flushVLCtoDram(pageData);
   }
   // And, another fail at 'num_vectors - 10' (at Gerald's request).
   // But, only do this if there are > 20 vectors.
   if (count > 20)  {
      check_dram_busy(pageData, 10);
      unsigned int faddr = (start_addr + count) - 10;
      /*sout << "Loading fail vector at address " << faddr << endl;
      m_DCInterface->LogMessage(1,sout);*/
      bitStream[faddr - start_addr] = 1;
      m_histCycCnt[failCycle] = faddr - start_addr;
      failCycle++;
      setVectorAddress(pageData, faddr);
      for (unsigned int j=0; j<NUM_WORDS_PER_VECT; j++)  {
         switch (getFirmwareLevel())  {
         case CSCACDiag::keDpin96_Rev_C:
            writeDramWord(pageData,
               (j%NUM_WORDS_PER_VECT),
               test_pattern3_rev_c[ j%NUM_WORDS_PER_VECT ]);
            break;
         case CSCACDiag::keDpin96_VMC:
            writeDramWord(pageData,
#ifdef CORRUPT_CHANNEL_36
               (j%NUM_WORDS_PER_VECT), test_pattern4_vmc[ j%NUM_WORDS_PER_VECT ]);
#else
               (j%NUM_WORDS_PER_VECT), test_pattern3_vmc[ j%NUM_WORDS_PER_VECT ]);
#endif
            break;
         default:
            break;
         }
      }
      flushVLCtoDram(pageData);
      i++;
   }

   // Swap the last two cycle count expect data, since the fails were
   // planted "out of order."
   if ((failCycle > 1) && (m_histCycCnt[failCycle-2] > m_histCycCnt[failCycle-1]) ) {
      int temp1 = m_histCycCnt[failCycle-1];
      m_histCycCnt[failCycle-1] = m_histCycCnt[failCycle-2];
      m_histCycCnt[failCycle-2] = temp1;
   }

   expectLFSR = pRT->w_rt_LFSR_calc((csc_rt::UINT) count, bitStream);

   //out << dec ;
   expectFailCount = i-1;
   /*sout << "Planted " <<  expectFailCount << " failing vectors at addr (2**n)+1 .";
   sout << endl;
   sout << "Expect LFSR value =  " << hex << expectLFSR << dec << endl;
   m_DCInterface->LogMessage(1,sout);*/

   delete [] bitStream;
}


void CSCACDiag::increment_VLC_addr(csc::UINT32 pageData, csc::UINT32 offset)
{
   if (getFirmwareLevel() == CSCACDiag::keDpin96_VMC) {
      //double delay = 20.0E-06;    // wait interval, in seconds
      //int    timeout = 10;        // BI timeout interval, in units of loop count.

      if ((offset % NUM_WORDS_PER_VECT) == (NUM_WORDS_PER_VECT - 1))  {
         // Increment the vector memory pointer.
         pDPIN96->writePageDPIN96Reg(pageData, A_VMC_VLC_CSR, 0x400);
         //CSCUtilImpl::DMD_wait(delay);
         //check_bi_fifo_busy(timeout);
      }
   }
}


// Return value:  true = busy or timeout occurred.
//                false = not busy.
bool CSCACDiag::check_VLD_busy(unsigned int page, unsigned int csr_timeout)
{
   if (getFirmwareLevel() == CSCACDiag::keDpin96_VMC) {
      csc::UINT32 csr_busy = 0xffffffff;

      if ((page & 0x3) == 0x03) {
         // broadcast read not allowed.
         page = (page & 0xC) | 0;
      }
      while (((csr_busy & 0x3000000) != 0) && (csr_timeout > 0)) {
         pDPIN96->readPageDPIN96Reg(page, A_VMC_VLC_CSR, csr_busy);
         csr_timeout--;
      }
      if (csr_timeout == 0) {
         sout << "Warning:  timeout while setting VMC_VLD_PTR!" << endl;
         m_DCInterface->LogMessage(1,sout);
         // Page 0x4 = IC0
         // Reset all functions except global -- we don't want to reset MCFPGA.
         return(true);
      }
   }
   return(false);
}


// DRAM utility function to set the starting address.
void CSCACDiag::setVectorAddress(unsigned int pageData,
   unsigned int startAddr)
{
#if defined(DPIN96_REV_B)
   pDPIN96->writePageDPIN96Reg(pageData, A_MC_VEC_WDTH, MC_VEC_WIDTH_3BIT);
   // Specify DRAM macro
   pDPIN96->writePageDPIN96Reg(pageData, A_MC_DM_MCRO, MC_DRAM_MACRO_SABC);
   // Specify data compression mode
   pDPIN96->writePageDPIN96Reg(pageData, A_MC_VEC_XOR_MOD, MC_VEC_XOR_OFF);
   // Set DRAM start address
   pDPIN96->writePageDPIN96Reg(pageData, A_MC_DM_ADD_MIN, start_addr);
   // flush address to DRAM
   pDPIN96->writePageDPIN96Reg(pageData, A_MC_DM_ADD_MIN_LD, 1);
#endif

   switch (getFirmwareLevel())  {
   case CSCACDiag::keDpin96_Rev_C:
      pDPIN96->writePageDPIN96Reg(pageData, A_MC_CACHE_PIPE_CONTROL, 0x4);
      CSCUtilImpl::DMD_wait(1.0e-06);
      pDPIN96->writePageDPIN96Reg(pageData, A_MC_DM_MCRO, MC_DRAM_MACRO_SOURCE_DATA);
      pDPIN96->writePageDPIN96Reg(pageData, A_MC_DM_ADD_START_MAIN, startAddr);
      pDPIN96->writePageDPIN96Reg(pageData, A_MC_DM_ADD_START_LD, 1);
      break;
   case CSCACDiag::keDpin96_VMC:
      // set auto-fetch & flush
      pDPIN96->writePageDPIN96Reg(pageData, A_VMC_VLC_CSR, 0x0083);
      // set vector start addr
      pDPIN96->writePageDPIN96Reg(pageData, A_VMC_VLD_PTR, startAddr);
      check_VLD_busy(pageData);
      break;
   default:
      break;
   }

}


// A utility function that writes just one word (out of a 7 word vector) to
// DRAM.  The input arg wordOffset indicates which of the 7 words is to be
// written.
void CSCACDiag::writeDramWord(unsigned int pageData,
   unsigned int wordOffset, unsigned int data)
{
   assert(wordOffset < static_cast<unsigned int>(NUM_WORDS_PER_VECT));

   unsigned int vlcAddr ;
   switch (getFirmwareLevel())  {
   case CSCACDiag::keDpin96_VMC:
      vlcAddr =
         VLC_CACHE_ADDR + (((wordOffset%NUM_WORDS_PER_VECT)) * VMC_CACHE_INCREMENT);
      pDPIN96->writePageDPIN96Reg(pageData, vlcAddr, data);
      increment_VLC_addr(pageData, wordOffset);
      break;
   case CSCACDiag::keDpin96_Rev_C:
   default:  // also rev B
      pDPIN96->writePageDPIN96Reg(pageData, A_MC_DM_WR_DAT, data);
      break;
   }
}

// Flush the vector load cache out to DRAM.  This is only necessary after the
// last write in a contiguous block of vectors, but it doesn't hurt to do it
// more frequently.
void CSCACDiag::flushVLCtoDram(unsigned int pageData)
{
   switch (getFirmwareLevel())  {
   case CSCACDiag::keDpin96_Rev_C:
      // no action needed for REV C.
      break;
   case CSCACDiag::keDpin96_VMC:
      // Flush once after last write.
      pDPIN96->writePageDPIN96Reg(pageData, A_VMC_VLC_CSR, 0x200);
      check_VLD_busy(pageData);
      break;
   default:
      break;
   }
}



// This function is used to manually prime the SRAM.
// This is necessary to make sure vector data is present in SRAM 0
// when a pattern burst starts.
//##ModelId=41FA8A270213
void CSCACDiag::prime_from_dram(csc::UINT32 pageData,
      csc::UINT32 addr, csc::UINT32 count )
{
   assert(pDPIN96 != 0);

#if defined(DPIN96_REV_B)
   const int MC_DMA_DRAM_TO_SRAM   = 0x0;
   // For 3-bit vector width mode, repeat count must be a multiple
   // of 6.  For 4-bit mode, it must be a multiple of 8.


   // 5/25/04:  must wait for 'not busy' status before starting DMA transfer.
   check_dram_busy(pageData, 10);

   /*sout << "Programming register " << hex << A_MC_RELOAD_COUNT << dec <<
           " to " << m_reload_count << endl;
   m_DCInterface->LogMessage(1,sout);*/
   pDPIN96->writePageDPIN96Reg(pageData, A_MC_RELOAD_COUNT, m_reload_count);
   csc::UINT32 checkData;
   pDPIN96->readPageDPIN96Reg(pageData, A_MC_RELOAD_COUNT, checkData);
   if (checkData != m_reload_count)  {
      sout << "Reload Count readback failed:  " << checkData << endl;
      m_DCInterface->LogMessage(1,sout);
   }


   // Set DRAM start address
   pDPIN96->writePageDPIN96Reg(pageData, A_MC_DM_ADD_MIN, addr);
   // flush address to DRAM
   pDPIN96->writePageDPIN96Reg(pageData, A_MC_DM_ADD_MIN_LD, 1);
   // Specify DMA length (size) -- number of vectors, not # words
   // pDPIN96->writePageDPIN96Reg(pageData, A_MC_DMA_LNTH, max(count, 128));
   pDPIN96->writePageDPIN96Reg(pageData, A_MC_DMA_LNTH, 2048);
   // Specify DMA direction  (dram to sram)
   pDPIN96->writePageDPIN96Reg(pageData, A_MC_DMA_DIR, MC_DMA_DRAM_TO_SRAM);
   // start
   int block_addr = (addr >> 11) & 0xFFF;
   /*sout << "Priming from block addr " << hex << block_addr << dec << endl;
   m_DCInterface->LogMessage(1,sout);*/
   pDPIN96->writePageDPIN96Reg(pageData, A_MC_PRIM_SM, block_addr);

   // check status again
   wait_for_dram_busy(pageData, 100);
   check_dram_busy(pageData, 10);

   // Priming is always done on 2K block addr boundaries.
   // In case the pattern start addr in DRAM is not on a 2K block
   // boundary, we'll set the SRAM starting address to the appropriate
   // offset from the start of block -- the lower 11 bits of addr.
   pDPIN96->writePageDPIN96Reg(pageData, A_MC_SM_ADD_MIN, addr & 0x7FF);
   pDPIN96->writePageDPIN96Reg(pageData, A_MC_SM_ADD_MIN_LD, 1);
#endif

   switch (getFirmwareLevel())  {
   case CSCACDiag::keDpin96_Rev_C:
      // 5/25/04:  must wait for 'not busy' status before starting DMA transfer.
      check_dram_busy(pageData, 10);

      pDPIN96->writePageDPIN96Reg(pageData, A_MC_CACHE_PIPE_CONTROL, 0x4);
      CSCUtilImpl::DMD_wait(1.0e-06);
      // Set DRAM start address
      pDPIN96->writePageDPIN96Reg(pageData, A_MC_DM_ADD_START_MAIN, addr);
      // flush address to DRAM
      pDPIN96->writePageDPIN96Reg(pageData, A_MC_DM_ADD_START_LD, 1);
      // start
      /*sout << "Priming from dram addr " << hex << addr << dec << endl;
      m_DCInterface->LogMessage(1,sout);*/
      // Write bit D0 to prime the cache / start the pipe.
      // But first, make sure the pipe has been shut down (bit D2).
      pDPIN96->writePageDPIN96Reg(pageData, A_MC_CACHE_PIPE_CONTROL, 0x4);
      CSCUtilImpl::DMD_wait(1.0e-06);
      pDPIN96->writePageDPIN96Reg(pageData, A_MC_CACHE_PIPE_CONTROL, 0x1);
      CSCUtilImpl::DMD_wait(4.0e-06);

      // check status again
      //wait_for_dram_busy(pageData, 100);
      check_dram_busy(pageData, 10);
      break;
   case CSCACDiag::keDpin96_VMC:
      // set auto-fetch & flush
      //pDPIN96->writePageDPIN96Reg(pageData, A_VMC_VLC_CSR, 0x0083);
      // set vector start addr
      //pDPIN96->writePageDPIN96Reg(pageData, A_VMC_VLD_PTR, addr);
      //check_VLD_busy(pageData);

      // start
      /*sout << "Priming from dram addr " << hex << addr << dec << endl;
      m_DCInterface->LogMessage(1,sout);*/
      // Disable run mode, in order to write to other VGEN ctrl bits.
      pDPIN96->writePageDPIN96Reg(pageData, A_VMC_VGEN_CSR, 0x0080);

      // Reset the VMC sequencer
      pDPIN96->writePageDPIN96Reg(pageData, A_VMC_VGEN_CSR, 0x8000);
      // Set vector start addr pointer
      pDPIN96->writePageDPIN96Reg(pageData, A_VMC_PVC_RUN_PTR, addr);
      // Init the VMC sequencer.  How does this differ from a reset?
      pDPIN96->writePageDPIN96Reg(pageData, A_VMC_VGEN_CSR, 0x0400);
      CSCUtilImpl::DMD_wait(10.0E-06);
      // set run mode #1 (MCFPGA compatible)
      pDPIN96->writePageDPIN96Reg(pageData, A_VMC_VGEN_CSR, 0x0081);
      CSCUtilImpl::DMD_wait(10.0E-06);
      break;

   default:
      break;
   }
}

//##ModelId=41FA8A270225
int CSCACDiag::dumpHistoryRAM(csc::UINT32 omniPage, int brdOffset, int startTestID)
{
   csc::UINT32  channelIndex;
   //csc::UINT32  lastChannel;
   bool         pass;
   string       pf_string;
   csc::UINT32  numFail = 0;
   int testID = startTestID;

   if ((n_board_chnl <= 48)  && (omniPage == dpin96::Page_Omni_1))  {
      return(0);
   }

   channelIndex = brdOffset * 96;
   switch (omniPage)  {
   case dpin96::Page_Omni_0:
      channelIndex += 0;
      /*if (n_board_chnl < 48)  {
         // special case needed for DSIM
         lastChannel = channelIndex + n_board_chnl;
      }
      else  {
         lastChannel = channelIndex + 48;
      }*/
      break;
   case dpin96::Page_Omni_1:
      channelIndex += 48;
      /*if (n_board_chnl < 96)  {
         // special case needed for DSIM
         lastChannel = channelIndex + n_board_chnl;
      }
      else  {
         lastChannel = channelIndex + 48;
      }*/
      break;
   default:
      cerr << "Unknown omni/page selected in dumpHistoryRAM." << endl;
      break;
   }

   stringstream so;
   so << "History RAM central data - Omni " << omniPage << " ";

   unsigned int section = pDPIN96->convertPageToSection(omniPage);

   //sout << showbase << dec;

   //sout << setw(4) << " " << setw(14) << " HST_DAT4";
   //sout << setw(14) <<  " HST_CYC_CNTR" << setw(14) << " Expect";
   //sout << setw(14) << " HST_LVM_ADD" << setw(14) << " HST_LVM_CYC" << endl;
   //m_DCInterface->LogMessage(1,sout);
   unsigned int end_addr = pRT->w_K2read(section, R_PG_HST_ADD);
   for (unsigned int i=0; i<end_addr; i++)  {
      int dat4   = pRT->w_K2readOffset(section, R_PG_HST_DAT4, i);
      int cycCnt = pRT->w_K2readOffset(section, R_PG_HST_CYC_CNTR, i);
      int lvmaddr   = pRT->w_K2readOffset(section, R_PG_HST_LVM_ADD, i);
      int lvmcyc    = pRT->w_K2readOffset(section, R_PG_HST_LVM_CYC, i);

	  char buff[255] = "";
	  sprintf(buff,"DAT4 : %x, LVM_ADD : %x,LVM_CYC : %x", dat4, lvmaddr, lvmcyc);

	  bool pass = m_DCInterface->m_dlog->DLog(testID,
											  so.str().c_str(),
											  cycCnt,
											  m_histCycCnt[i],
											  m_histCycCnt[i],
											  U_INT,
											  buff,
											  DiagSupportLib::GetSlotNumber(),
											  TR_NO_INT);
	  testID += 10;

      if (!pass){numFail++;}


      /*{
         sout << dec << setw(4) << i << hex ;
         sout << setw(14) << dat4 ;
         sout << setw(14) << cycCnt ;
         sout << setw(14) << m_histCycCnt[i] ;
         sout << setw(14) << lvmaddr ;
         sout << setw(14) << lvmcyc  ;
         sout << setw(8)  << pf_string;

         sout << endl;
         m_DCInterface->LogMessage(1,sout);
		 sout.str("");
      }*/

/*      int ret = m_DCInterface->ReportMsrmntResult((pass == true) ? keTR_PASSED : keTR_FAILED);
      if (ret == keCMD_REPEAT_MEASUREMENT) {
          // A meaningful 'repeat' feature would require running the
          // PG burst again, which is rather complicated.
          m_DCInterface->m_dlog->DLogTestMessage(1, "Repeat Measurement is not possible in this diag.\n");

          continue;
      }
      else if (ret == keCMD_STOP || ret == keCMD_MAX_FAIL) {
                throw keTR_ABORTED;
      }
*/
		bool reset_pushed = DiagSupportLib::DiagUserReset();   // see 5.1.2
		if (reset_pushed)
		{
			string str ( DiagSupportLib::GetExternalName() );   // base class member func
			str += " Interrupted by User\n";
			m_DCInterface->m_dlog->DLogTestMessage(1,  str.c_str());
			///<SPR_128061> In the original source (see above) "throw" statement is used
			return keTR_ABORTED;
			///</SPR_128061>
		}

   }

   int overflow    = pRT->w_K2read(section, R_PG_HST_OVER);
   if (overflow != 0)  {
      sout << "PG_HST_OVER indicates history RAM overflow occurred." << endl;
      m_DCInterface->LogMessage(1,sout);

   }

#if 0 & defined(DEBUG)
   sout << "History RAM channel data" << endl;
   m_DCInterface->LogMessage(1,sout);

   for (int i=0; i<end_addr; i++)  {
      sout << "HRAM[" << dec << setw(2) << i << "]  " ;
      for (int ch=channelIndex; (ch<lastChannel) ; ch++)  {
         pRT->w_rt_vp_set_vp(ch);
         unsigned int hst_ram = pRT->w_K2readOffset(section, R_TG_HST_RAM, i);
         pRT->w_rt_vp_set_vp(RT_VP_NULL);
         sout << hex << setw(10) << hst_ram;
         if ((((ch+1)%6) == 0))  {
            sout << endl ;
            sout << "HRAM[" << dec << setw(2) << i << "]  " ;
         }
      }
      m_DCInterface->LogMessage(1,sout);
      // Utility Channels

      if (tmode->getTesterMode() != csc::keSimulation)  {
         int utilChan = pDPIN96->getVPM()->getBoardUtil();
         for (int ch=utilChan; (ch<utilChan+2) ; ch++)  {
            pRT->w_rt_vp_set_vp(ch);
            unsigned int hst_ram = pRT->w_K2readOffset(section, R_TG_HST_RAM, i);
            pRT->w_rt_vp_set_vp(RT_VP_NULL);
            sout << hex << setw(10) << hst_ram;
            if ((((ch+1)%6) == 0))  {
               sout << endl ;
               sout << "HRAM[" << dec << setw(2) << i << "]  " ;
            }
         }
      }
      //sout << endl;
      m_DCInterface->LogMessage(1,sout);
   }
#endif // (DEBUG)

   return(numFail);
}


// Display the fail signature from LFSR.
// Display for just a few channels, not all 48, for now.
//##ModelId=41FA8A27022F
int CSCACDiag::displayFailSignature(csc::UINT32 page, int brdOffset,
									int expectCycCount, int expectFailCount, unsigned int expectLFSR, int startTestID, unsigned int uiInc, int startChnl)
{
   csc::UINT32  sig;
   csc::UINT32  *failCountA, *failCountB;
   csc::UINT32  channelIndex;
   csc::UINT32  lastChannel(0);
   csc::UINT32  numFail = 0;
   teDcLogLevel   logLevel = keDCLOG_PASS;
   int testID = startTestID;

   if ((n_board_chnl <= 48)  && (page == dpin96::Page_Omni_1))  {
      return(0);
   }

   channelIndex = brdOffset * 96;
   switch (page)  {
   case dpin96::Page_Omni_0:
      channelIndex += 0;
      if (n_board_chnl < 48)  {
         // special case needed for DSIM
         lastChannel = channelIndex + n_board_chnl;
      }
      else  {
         lastChannel = channelIndex + 48;
      }
      break;
   case dpin96::Page_Omni_1:
      channelIndex += 48;
      if (n_board_chnl < 96)  {
         // special case needed for DSIM
         lastChannel = channelIndex + n_board_chnl;
      }
      else  {
         lastChannel = channelIndex + 48;
      }
      break;
   default:
      cerr << "Unknown omni/page selected in displayFailSignature." << endl;
      break;
   }

   stringstream so;
   so << "Fail Signature & post-run data - Omni " << page << " ";
   //m_DCInterface->LogMessage(1,sout);

   unsigned int section = pDPIN96->convertPageToSection(page);

   csc_rt::UINT numChannels = cd_vplist.get()[0];
   failCountA = new csc_rt::UINT[numChannels];
   failCountB = new csc_rt::UINT[numChannels];

   bool pass = true;

   int cycCnt = pRT->w_K2read(section, R_PG_CYC_CNTR);

   pass = m_DCInterface->m_dlog->DLog(testID,
									  so.str().c_str(),
									  cycCnt,
									  expectCycCount,
									  expectCycCount,
									  U_INT,
									  " PG_CYC_CNTR",
									  DiagSupportLib::GetSlotNumber(),
									  TR_NO_INT);
   testID += 10;
   if(!pass){numFail++;}

   int sof = pRT->w_K2read(section, R_PG_HST_MOD_SOF);
   pass = m_DCInterface->m_dlog->DLog(testID,
									  so.str().c_str(),
									  sof,
									  1,
									  1,
									  U_INT,
									  " PG_HST_MOD_SOF",
									  DiagSupportLib::GetSlotNumber(),
									  TR_NO_INT);
   testID += 10;
   if(!pass){numFail++;}

   int stv = pRT->w_K2read(section, R_PG_HST_MOD_STV);
   pass = m_DCInterface->m_dlog->DLog(testID,
									  so.str().c_str(),
									  stv,
									  1,
									  1,
									  U_INT,
									  " PG_HST_MOD_STV",
									  DiagSupportLib::GetSlotNumber(),
									  TR_NO_INT);
   testID += 10;
   if(!pass){numFail++;}

   pRT->w_rt_tg_get_fcnt(RT_TG_CNT_B, cd_vplist.get(), failCountA, failCountB);


   //int previous_sig = -1;
   char  buff[256];
   for (unsigned int chan = uiInc==1 ? channelIndex : channelIndex + (!startChnl);
         chan<lastChannel ; chan+=uiInc)  {
      pRT->w_rt_vp_set_vp(chan);
      sig       = pRT->w_K2read(section, R_TG_FP_LF_SHFT);
      int rawfailCount = pRT->w_K2read(section, R_TG_FP_FC_B);
      // Omni fail counters are effectively only 16 bits wide.
      // The 17th bit is an overflow flag??
      rawfailCount = rawfailCount & 0xFFFF;


      int hstMod = pRT->w_K2read(section, R_TG_D_HST_MOD );
      if (hstMod != 1) {
         /*stringstream so;
         so << "TG_D_HST_MOD exp 1, = " << hstMod ;
         m_DCInterface->LogMessage(1,so);*/
      }
      pRT->w_rt_vp_set_vp(RT_VP_NULL);

	  pass = m_DCInterface->m_dlog->DLog(testID + 10,
										 so.str().c_str(),
										 rawfailCount,
										 expectFailCount,
										 expectFailCount,
										 U_INT,
										 " Fail Count",
										 DiagSupportLib::GetSlotNumber(),
										 chan);

	  pass &= m_DCInterface->m_dlog->DLog(testID + 15,
										 so.str().c_str(),
										 sig,
										 expectLFSR,
										 expectLFSR,
										 U_HEX32,
										 " LFSR",
										 DiagSupportLib::GetSlotNumber(),
										 chan);
	  if(!pass){numFail++;}

/*      int ret = m_DCInterface->ReportMsrmntResult((logLevel == keDCLOG_PASS) ? keTR_PASSED : keTR_FAILED);
      if (ret == keCMD_REPEAT_MEASUREMENT) {
          // A meaningful 'repeat' feature would require running the
          // PG burst again, which is rather complicated.
          m_DCInterface->m_dlog->DLogTestMessage(1, "Repeat Measurement is not possible in this diag.\n");

          continue;
      }
      else if (ret == keCMD_STOP || ret == keCMD_MAX_FAIL) {
          // Put the tester in a safe state and...
          delete [] failCountA;
          delete [] failCountB;
          throw keTR_ABORTED;
      }
*/
		bool reset_pushed = DiagSupportLib::DiagUserReset();   // see 5.1.2
		if (reset_pushed)
		{
			string str ( DiagSupportLib::GetExternalName() );   // base class member func
			str += " Interrupted by User\n";
			m_DCInterface->m_dlog->DLogTestMessage(1,  str.c_str());
			///<SPR_128061> In the original source (see above) "throw" statement is used
			return keTR_ABORTED;
			///</SPR_128061>
		}

      //previous_sig = sig;
   }

   delete [] failCountA;
   delete [] failCountB;

   return(numFail);
}


//##ModelId=41FA8A27026C
void CSCACDiag::initDpin96Board(int brdOffset)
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

   // if (board_initialized[brdOffset] == false)  { }

   // Need to init every time, because other diagnostics can
   // fudge up the state of the DPIN96.
   {
      /*sout << " begin DPIN96 init " << endl;
      sout << " init this brd as board offset " << brdOffset << endl;
      m_DCInterface->LogMessage(1,sout);*/
      pDPIN96->init(brdOffset);
      pRT->w_rt_vp_init(brdOffset);
      pDPIN96->enableComparator(dpin96::SIG_SysAll);
      // The next line is not needed when Omni internal loopback is used.
      //pDPIN96->driverEnable(dpin96::SIG_SysAll);


      //board_initialized[brdOffset] = true;
      /*sout << " end DPIN96 init " << endl;
      m_DCInterface->LogMessage(1,sout);*/
   };

}

//##ModelId=41FA8A27026E
void CSCACDiag::setOmniLoopback(RtTgErrLoop mode)
{

   CSCTesterMode  *tmode = CSCTesterMode::getInstance();
   if (tmode->getTesterMode() == csc::keSimulation || tmode->getTesterMode() == csc::keOffline)  {
      return;
   }

   // Set loopback mode.
   const int numChannels = cd_vplist.get()[0];
   RtTgErrLoop  *mask = new RtTgErrLoop[numChannels];

   for (int i=0; i<numChannels; i++)  {
      mask[i] = (RtTgErrLoop) mode;
   }

   // Open the Omni internal loopback, allow data to/from the PE.
   //RtTgErrLoop mask = (RtTgErrLoop) RT_TG_ERR_LOOP_DD_TO_COMP_LO_HI;
   // csc_rt::UINT my_vplist[2] = {1, RT_VP_SYS_CH};
   // pRT->w_rt_set_err_loop(my_vplist, &mask);

   pRT->w_rt_set_err_loop(cd_vplist.get(), mask);

   delete [] mask;
}


// Run a pattern burst of at least 8K vectors, to test out
// background reload of SRAM, as well as DRAM refresh.
// load_dram argument indicates whether to load the pattern data into DRAM,
// or simply run the pattern burst repeatedly, allowing us to check the
// data retention capability of DRAM.
//##ModelId=41FA8A270277
CSC::Diag::teDiagResult
CSCACDiag::ac_pattern_burst_8K(csc::UINT32 section, int brdOffset, bool load_dram)
{
   //csc::UINT32 omniPage;
   //csc::UINT32 omniSection;
   csc::UINT32 ICsection;
   //csc::UINT32 mcPage;
   csc::UINT32 mcSection(0);
   csc::UINT32 ICpage;
   const int omniAllPage    = dpin96::Page_Omni_All;
   const int omniAllSection = OMNI;
   const int mcAllPage      = dpin96::Page_MemCtrl_All;
   // num_cycles should be the sum of the # of vectors, plus the sum total of
   // all repeat counts in the pattern.
   int allPins = pDPIN96->getVPM()->getBoardAll();
   static unsigned int expectFailCount;
   static csc::UINT32 expectLFSR;
   CSC::Diag::teDiagResult result = CSC::Diag::keCalDiagPass;
   csc::UINT32  numFail = 0;

	sprintf(m_speBuf, "AC Basic pattern burst test, Asic %u", section); // 32_to_64_porting 
	//m_DCInterface->m_dlog->DLogSubtitle( m_speBuf );

   int num_cycles_to_run = m_num_vectors - 1;

   static int pattern_start_address = m_start_address;

   if (m_address_increment != 0)  {
      // If we are changing the start address, then we must
      // load DRAM on every loop iteration (pattern burst).
      load_dram = true;
   }

   switch (section)  {
   case MCFPGA0:
   case OMNI0:
      //omniPage    = dpin96::Page_Omni_0;
      //omniSection = OMNI0;
      //mcPage      = dpin96::Page_MemCtrl_0;
      mcSection   = section;
      ICpage      = dpin96::Page_IC_0;
      ICsection   = IC0;
      break;
   case MCFPGA1:
   case OMNI1:
      //omniPage    = dpin96::Page_Omni_1;
      //omniSection = OMNI1;
      //mcPage      = dpin96::Page_MemCtrl_1;
      mcSection   = section;
      ICpage      = dpin96::Page_IC_0;
      ICsection   = IC0;
      break;
   default:
      cerr << "Unknown MC section selected in ac_pattern_burst_8K." << endl;
      break;
   }

   try
   {
   initDpin96Board(brdOffset);

   // setOmniLoopback(RT_TG_ERR_LOOP_DD_TO_COMP_LO_HI);
   // Set SF fail loopback from IC to Omni.
   pRT->w_K2write(ICsection, R_IC_SF_BRD_LOOP_EN, 0);

   // Then do my setups, although some of these may be redundant.
   setup_uram(omniAllPage, pattern_start_address, num_cycles_to_run+1,
      pattern_start_address+(m_num_vectors - 1) );
   setup_history_ram(omniAllPage, brdOffset);
   // Log fails only.
   pRT->w_K2write(omniAllSection, R_PG_HST_MOD_SOF, 1);
   // Log only when URAM says to log.
   pRT->w_K2write(omniAllSection, R_PG_HST_MOD_STV, 1);

   setup_period_ram(omniAllPage);

   setup_tset(omniAllPage, cd_vplist.get());
   setup_fset(omniAllPage, cd_vplist.get());


   // TO DO:
   // Set pin electronics (PATE) driver & comparator levels.
   setup_pe(ICpage, 0);
   setup_pe(ICpage, allPins);

   // Seed the Linear Feedback Shift Reg (LFSR).
   // It contains the post-run fail signature.
   // Be sure to set the VP list first.
   // Init the LFSR _before loading the pattern!  BJW, 2005-03-28
   pRT->w_rt_vp_set_vp(RT_VP_ALL_CH);
   pRT->w_rt_LFSR_init(0);
   pRT->w_rt_vp_set_vp(RT_VP_NULL);

   // load vector memory -- 8K+1 vectors, with occasional fails planted.
   if (load_dram == true)  {
      load_test_pattern2(mcAllPage, pattern_start_address,
         m_num_vectors, expectFailCount, expectLFSR );
   }

   // transfer dram to sram (prime)
   prime_from_dram(dpin96::Page_MemCtrl_0, pattern_start_address, min(m_num_vectors, 2048));
   prime_from_dram(dpin96::Page_MemCtrl_1, pattern_start_address, min(m_num_vectors, 2048));

   // Display Omni configuration immediately prior to pattern start.

   // PG reset -- write to 1, then write back to zero.
   pRT->w_K2write(omniAllSection, R_OM_RST, 0x6);
   PhxUtils::DmdBus_waitMicroSecDly(DiagSupportLib::GetSlotNumber(), 1);
   pRT->w_K2write(omniAllSection, R_OM_RST, 0x0);

   // trigger pattern burst
   // pRT->w_K2write(omniAllSection, R_OM_PG_STRT, 0x1);
   pRT->w_rt_pg_start(omniAllSection, 0, (RT_RST_PG|RT_RST_FP), -1.0);
   // alternate trigger possibilities
   //pDPIN96->writePageDPIN96Reg(pageData, A_SYS_PG_START, 1);
   //pDPIN96->writePageDPIN96Reg(pageData, A_IC_PG_STRT, 1);

   // Wait for pattern run to finish before exiting the
   // program:  this is important if you want to capture
   // a complete signal scan in DSIM.
   numFail += check_pg_busy(dpin96::Page_Omni_0, num_cycles_to_run);
   if (n_board_chnl > 48)  {
      numFail += check_pg_busy(dpin96::Page_Omni_1, 10);
   }
   pRT->w_K2write(omniAllSection, R_OM_PG_STOP, 0x1);
   switch (getFirmwareLevel())  {
   case CSCACDiag::keDpin96_Rev_C:
      pRT->w_K2write(mcSection, R_MC_CACHE_PIPE_CONTROL, 0x4);
      break;
   case CSCACDiag::keDpin96_VMC:
      // disable run mode
      pDPIN96->writePageDPIN96Reg(dpin96::Page_MemCtrl_0, A_VMC_VGEN_CSR, 0x0080);
      pDPIN96->writePageDPIN96Reg(dpin96::Page_MemCtrl_1, A_VMC_VGEN_CSR, 0x0080);
      break;
   default:
      break;
   }
   CSCUtilImpl::DMD_wait(1.0e-06);

   int testID = 0;
   numFail += dumpHistoryRAM(dpin96::Page_Omni_0, brdOffset, testID);
   if (n_board_chnl > 48)  {
	   testID = m_DCInterface->m_dlog->getTestID() + 10;
      numFail += dumpHistoryRAM(dpin96::Page_Omni_1, brdOffset, testID);
   }

   testID = (m_DCInterface->m_dlog->getTestID() / 10000 + 1) * 10000;

   numFail += displayFailSignature(dpin96::Page_Omni_0, brdOffset,
         num_cycles_to_run+1, expectFailCount, expectLFSR, testID);
   if (n_board_chnl > 48)  {
      numFail += displayFailSignature(dpin96::Page_Omni_1, brdOffset,
            num_cycles_to_run+1, expectFailCount, expectLFSR, testID);
   }

   // read history ram and compare important fields vs. expect data.

   pattern_start_address += m_address_increment;
   }
   catch(teTaskResult taskResul)
   {
   		result = CSC::Diag::keCalDiagFail;
		string str ( DiagSupportLib::GetExternalName() );
    	str += " : Aborted by User\n";
        m_DCInterface->m_dlog->DLogTestMessage(1,  str.c_str());
   }
   if (numFail > 0)  {
      result = CSC::Diag::keCalDiagFail;
   }
   return(result);
}


CSC::Diag::teDiagResult
CSCACDiag::ac_double_pulse(csc::UINT32 section, int brdOffset, bool load_dram)
{
   //csc::UINT32 omniPage;
   //csc::UINT32 omniSection;
   csc::UINT32 ICsection;
   //csc::UINT32 mcPage;
   csc::UINT32 mcSection(0);
   csc::UINT32 ICpage;
   const int omniAllPage    = dpin96::Page_Omni_All;
   const int omniAllSection = OMNI;
   const int mcAllPage      = dpin96::Page_MemCtrl_All;
   // num_cycles should be the sum of the # of vectors, plus the sum total of
   // all repeat counts in the pattern.
   int allPins = pDPIN96->getVPM()->getBoardAll();
   static unsigned int expectFailCount;
   static csc::UINT32 expectLFSR;
   CSC::Diag::teDiagResult result = CSC::Diag::keCalDiagPass;
   csc::UINT32  numFail = 0;

  	sprintf(m_speBuf, "AC Basic pattern burst test, Asic %u", section); // 32_to_64_porting 
	m_DCInterface->m_dlog->DLogSubtitle( m_speBuf );

   int num_cycles_to_run = m_num_vectors - 1;

   static int pattern_start_address = m_start_address;

   if (m_address_increment != 0)  {
      // If we are changing the start address, then we must
      // load DRAM on every loop iteration (pattern burst).
      load_dram = true;
   }

   switch (section)  {
   case MCFPGA0:
   case OMNI0:
      //omniPage    = dpin96::Page_Omni_0;
      //omniSection = OMNI0;
      //mcPage      = dpin96::Page_MemCtrl_0;
      mcSection   = section;
      ICpage      = dpin96::Page_IC_0;
      ICsection   = IC0;
      break;
   case MCFPGA1:
   case OMNI1:
      //omniPage    = dpin96::Page_Omni_1;
      //omniSection = OMNI1;
      //mcPage      = dpin96::Page_MemCtrl_1;
      mcSection   = section;
      ICpage      = dpin96::Page_IC_0;
      ICsection   = IC0;
      break;
   default:
      cerr << "Unknown MC section selected in ac_double_pulse." << endl;
      break;
   }

    try
    {

	// two burst:
	// first for even channels
	// second for odd
	for(int b=1; b < 2; b++)
	{
		//sout << endl;
		//sout <<  "####### Pattern burst for " << (b ? "odd" : "even") << " channels #######" << endl;
		//sout << endl;
		//m_DCInterface->LogMessage(1,sout);

		initDpin96Board(brdOffset);

		// setOmniLoopback(RT_TG_ERR_LOOP_DD_TO_COMP_LO_HI);
		// Set SF fail loopback from IC to Omni.
		pRT->w_K2write(ICsection, R_IC_SF_BRD_LOOP_EN, 0);

		// Then do my setups, although some of these may be redundant.
		setup_uram(omniAllPage, pattern_start_address, num_cycles_to_run+1,
			pattern_start_address+(m_num_vectors - 1) );

		setup_history_ram(omniAllPage, brdOffset);

		//double period
		m_period = m_dbl_pulse_period;
		setup_period_ram(omniAllPage);

		setup_double_pulse_tset(omniAllPage, cd_vplist.get(), b);
		setup_double_pulse_fset(omniAllPage, cd_vplist.get(), b);

		// Set pin electronics (PATE) driver & comparator levels.
		setup_double_pulse_pe(ICpage, allPins, b);

		// Seed the Linear Feedback Shift Reg (LFSR).
		// It contains the post-run fail signature.
		// Be sure to set the VP list first.
		// Init the LFSR _before loading the pattern!  BJW, 2005-03-28
		pRT->w_rt_vp_set_vp(RT_VP_ALL_CH);
		pRT->w_rt_LFSR_init(0);
		pRT->w_rt_vp_set_vp(RT_VP_NULL);


		// load vector memory -- 8K+1 vectors, with occasional fails planted.
		load_test_pattern2(mcAllPage, pattern_start_address,
					m_num_vectors, expectFailCount, expectLFSR );


        setup_deep_capture(mcAllPage, pattern_start_address,
           m_num_vectors);

		// transfer dram to sram (prime)
		prime_from_dram(dpin96::Page_MemCtrl_0, pattern_start_address, min(m_num_vectors, 2048));
		prime_from_dram(dpin96::Page_MemCtrl_1, pattern_start_address, min(m_num_vectors, 2048));


		// Display Omni configuration immediately prior to pattern start.

		// PG reset -- write to 1, then write back to zero.
		pRT->w_K2write(omniAllSection, R_OM_RST, 0x6);
        PhxUtils::DmdBus_waitMicroSecDly(DiagSupportLib::GetSlotNumber(), 1);
		pRT->w_K2write(omniAllSection, R_OM_RST, 0x0);

		// trigger pattern burst
		// pRT->w_K2write(omniAllSection, R_OM_PG_STRT, 0x1);
		pRT->w_rt_pg_start(omniAllSection, 0, (RT_RST_PG|RT_RST_FP), -1.0);
		// alternate trigger possibilities
		//pDPIN96->writePageDPIN96Reg(pageData, A_SYS_PG_START, 1);
		//pDPIN96->writePageDPIN96Reg(pageData, A_IC_PG_STRT, 1);

		// Wait for pattern run to finish before exiting the
		// program:  this is important if you want to capture
		// a complete signal scan in DSIM.
		numFail += check_pg_busy(dpin96::Page_Omni_0, num_cycles_to_run);
		if (n_board_chnl > 48)  {
			numFail += check_pg_busy(dpin96::Page_Omni_1, 10);
		}
		pRT->w_K2write(omniAllSection, R_OM_PG_STOP, 0x1);
		switch (getFirmwareLevel())  {
		case CSCACDiag::keDpin96_Rev_C:
			pRT->w_K2write(mcSection, R_MC_CACHE_PIPE_CONTROL, 0x4);
			break;
		case CSCACDiag::keDpin96_VMC:
			// disable run mode
			pDPIN96->writePageDPIN96Reg(dpin96::Page_MemCtrl_0, A_VMC_VGEN_CSR, 0x0080);
			pDPIN96->writePageDPIN96Reg(dpin96::Page_MemCtrl_1, A_VMC_VGEN_CSR, 0x0080);
			break;
		default:
			break;
		}
		CSCUtilImpl::DMD_wait(1.0e-06);

		int testID = 0;

		numFail += dumpHistoryRAM(dpin96::Page_Omni_0, brdOffset, testID);
		if (n_board_chnl > 48)  {
			numFail += dumpHistoryRAM(dpin96::Page_Omni_1, brdOffset, testID);
		}

		testID = 10000;

		numFail += dumpTgHistoryRAM(dpin96::Page_Omni_0, brdOffset, 0xA, (teChannelSel)b, testID);
		if (n_board_chnl > 48)  {
			numFail += dumpTgHistoryRAM(dpin96::Page_Omni_1, brdOffset, 0xA, (teChannelSel)b, testID);
		}

		testID = 20000;

		numFail += displayFailSignature(dpin96::Page_Omni_0, brdOffset,
				num_cycles_to_run+1, expectFailCount, expectLFSR, testID, 2, b);
		if (n_board_chnl > 48)  {
			numFail += displayFailSignature(dpin96::Page_Omni_1, brdOffset,
				num_cycles_to_run+1, expectFailCount, expectLFSR, testID, 2, b);
		}
	}
   }
   catch(teTaskResult taskResul)
   {
   		result = CSC::Diag::keCalDiagFail;
		string str ( DiagSupportLib::GetExternalName() );
    	str += " : Aborted by User\n";
        m_DCInterface->m_dlog->DLogTestMessage(1,  str.c_str());
   }

   if (numFail > 0)  {
      result = CSC::Diag::keCalDiagFail;
   }
   return(result);
}

int CSCACDiag::dumpTgHistoryRAM(csc::UINT32 omniPage, int brdOffset, csc::UINT32 expectFail, CSCACDiag::teChannelSel startChnl, int startTestID)
{
	csc::UINT32  numFail = 0;
	bool         pass;
	string       pf_string;
	csc::UINT32  channelIndex;
	csc::UINT32  lastChannel(0);
	csc::UINT32  tgHstRam = 0;
	char expABCD[] = "0000";
	int testID = startTestID;

	for(int tg = 0; tg < 4; tg++)
		expABCD[3-tg] += (expectFail >> tg) & 1;

	if ((n_board_chnl <= 48)  && (omniPage == dpin96::Page_Omni_1))  {
		return(0);
	}

	channelIndex = brdOffset * 96;
	switch (omniPage)  {
	case dpin96::Page_Omni_0:
		channelIndex += 0;
		if (n_board_chnl < 48)  {
			// special case needed for DSIM
			lastChannel = channelIndex + n_board_chnl;
		}
		else  {
			lastChannel = channelIndex + 48;
		}
		break;
	case dpin96::Page_Omni_1:
		channelIndex += 48;
		if (n_board_chnl < 96)  {
			// special case needed for DSIM
			lastChannel = channelIndex + n_board_chnl;
		}
		else  {
			lastChannel = channelIndex + 48;
		}
		break;
	default:
		cerr << "Unknown omni/page selected in displayFailSignature." << endl;
		break;
	}

	//sout << "TG Hisroty RAM data - Omni " << omniPage << endl;
	//m_DCInterface->LogMessage(1,sout);

	unsigned int section = pDPIN96->convertPageToSection(omniPage);

	char  buff[256];
    unsigned int uiChOffset= startChnl==2 ? 0 : (!startChnl);
    unsigned int uiChInc= startChnl==2 ? 1 : 2;
    unsigned int end_addr = pRT->w_K2read(section, R_PG_HST_ADD);

    for (unsigned int chan = channelIndex + uiChOffset; chan<lastChannel ; chan+=uiChInc)
    {
        //sprintf(buff, "%s Ch %2d Fail:", getSlotSlice(), chan);
        //sout << buff << endl;

		//sout << showbase << dec;
		//sout << setw(4) << " " ;
        //sout << setw(14) <<  " HST_CYC_CNTR";
		//sout << setw(14) <<  " Actual ABCD" << setw(14) << " Expect ABCD" << endl;

		pRT->w_rt_vp_set_vp(chan);
		for (unsigned int i=0; i<end_addr; i++)
        {
            int cycCnt = pRT->w_K2readOffset(section, R_PG_HST_CYC_CNTR, i);
			tgHstRam  = pRT->w_K2readOffset(section, R_TG_HST_RAM, i);

            unsigned int abcd = 0;
            char chABCD[] = "0000";

            for(int tg = 0; tg < 4; tg++)
            {
                abcd <<= 1;
                abcd |= (tgHstRam >> (4 + tg*6)) & 1;
                chABCD[tg] += (tgHstRam >> (4 + tg*6)) & 1;
            }

			char buff[60] = "";

			sprintf(buff,"Address : 0x%x, chABCD : %s",i,chABCD);

			bool pass = m_DCInterface->m_dlog->DLog(testID,
													buff,
													cycCnt,
													expectFail,
													expectFail,
													U_INT,
													"",
													DiagSupportLib::GetSlotNumber(),
													TR_NO_INT);
			if (!pass){numFail++;}

			/*sout << dec << setw(4) << i ;
            sout << setw(14) << cycCnt ;
			sout << setw(14) << chABCD ;
			sout << setw(14) << expABCD;
			sout << setw(8)  << pf_string;

			sout << endl;
			m_DCInterface->LogMessage(1,sout);*/

/*			int ret = m_DCInterface->ReportMsrmntResult((pass == true) ? keTR_PASSED : keTR_FAILED);
			if (ret == keCMD_REPEAT_MEASUREMENT) {
				// A meaningful 'repeat' feature would require running the
				// PG burst again, which is rather complicated.
				m_DCInterface->m_dlog->DLogTestMessage(1, "Repeat Measurement is not possible in this diag.\n");

				continue;
			}
			else if (ret == keCMD_STOP || ret == keCMD_MAX_FAIL) {
                throw keTR_ABORTED;
*/
			bool reset_pushed = DiagSupportLib::DiagUserReset();   // see 5.1.2
			if (reset_pushed)
			{
				string str ( DiagSupportLib::GetExternalName() );   // base class member func
				str += " Interrupted by User\n";
				m_DCInterface->m_dlog->DLogTestMessage(1,  str.c_str());
				///<SPR_128061> In the original source (see above) "throw" statement is used
				return keTR_ABORTED;
				///</SPR_128061>
			}
		}
        pRT->w_rt_vp_set_vp(RT_VP_NULL);
	}
	return(numFail);
}

#define MINI_SPE 1
#undef MINI_SPE

#if defined(MINI_SPE)
main()
{

   string config = "DUMMY" ;
   int slot;
   CSC::Diag::teDiagResult  result1, result2;

   // Get the 0 based slot numbers
   slot = 0;

   try  {
      //
      // Create diag class instance here.
      //
      CSCACDiag *myDiag = new CSCACDiag(config, slot);

      sout << "Calling ACDiag_init for slot (" << slot << ")" << endl;
      m_DCInterface->LogMessage(1,sout);
	  sout.str("");
      myDiag->ACDiag_init(slot, 0);    // 0 = slice



      //
      // Run the test (task) here.
      //
      int brdOffset = myDiag->getBoardOffset();
      //result1 = myDiag->ac_pattern_burst_8K(MCFPGA0, brdOffset, true);
      //result1 = myDiag->mc_repeat_test(MCFPGA0, brdOffset, true);
      //result1 = myDiag->mc_mult_repeat_test(MCFPGA0, brdOffset, true);
      //result1 = myDiag->mc_progressive_repeat(MCFPGA0, brdOffset, true);
      //result1 = myDiag->mc_progressive2(MCFPGA0, brdOffset, true);
      result1 = myDiag->mc_branch_test(MCFPGA0, brdOffset, true);

      //
      // Delete the diag class instance here.
      //
      myDiag->ACDiag_cleanup();
      delete myDiag;

   }  // try
   catch (CSCErrorException  &e)  {
     cerr << e.getMessage().c_str();
     cerr << e.getInternalMessage().c_str();
   }
   catch (exception  &e)  {
     cerr << e.what() << endl;
   }


   if (result1 == CSC::Diag::keCalDiagFail)  {
      sout << endl << " *FAIL* " << endl;
   }
   else  {
      sout << endl << "  PASS  " << endl;
   }
   m_DCInterface->LogMessage(1,sout);



   config.clear();


}

#endif

#define MULTI_SAMPLE

#define SLEW_RATE_ALL_CHANNEL

#define SLEW_RATE_SAMPLES     100

#if defined(COMPLETE_SLEW_RATE)
#define SLEW 2
#define WAVES 2
#define COMP_THRES 4
#else

#define SLEW 1
#define WAVES 1
#define COMP_THRES 2
#endif

CSC::Diag::teDiagResult
CSCACDiag::ac_slew_rate(csc::UINT32 section, int brdOffset, bool load_dram)
{
   int edgeInc = 137;

   //csc::UINT32 omniPage;
   //csc::UINT32 omniSection;
   csc::UINT32 ICsection;
   //csc::UINT32 mcPage;
   csc::UINT32 mcSection(0);
   csc::UINT32 ICpage;
   const int omniAllPage    = dpin96::Page_Omni_All;
   const int omniAllSection = OMNI;
   const int mcAllPage      = dpin96::Page_MemCtrl_All;
   // num_cycles should be the sum of the # of vectors, plus the sum total of
   // all repeat counts in the pattern.
   int allPins = pDPIN96->getVPM()->getBoardAll();
   static unsigned int expectFailCount;
   static csc::UINT32 expectLFSR;
   CSC::Diag::teDiagResult result = CSC::Diag::keCalDiagPass;
   csc::UINT32  numFail = 0;
   csc::UINT32  slew[SLEW][COMP_THRES][n_board_chnl];

   memset(slew, 0xFF, sizeof(slew));

	sprintf(m_speBuf, "AC Slew Rate test, Asic %u", section); // 32_to_64_porting 
	//m_DCInterface->m_dlog->DLogSubtitle( m_speBuf );

#ifdef   MULTI_SAMPLE
   m_num_vectors = 64 * SLEW_RATE_SAMPLES;
#else
   m_num_vectors = 64;
#endif

   int num_cycles_to_run = m_num_vectors;

   static int pattern_start_address = m_start_address;

   if (m_address_increment != 0)  {
      // If we are changing the start address, then we must
      // load DRAM on every loop iteration (pattern burst).
      load_dram = true;
   }

   switch (section)  {
   case MCFPGA0:
   case OMNI0:
      //omniPage    = dpin96::Page_Omni_0;
      //omniSection = OMNI0;
      //mcPage      = dpin96::Page_MemCtrl_0;
      mcSection   = section;
      ICpage      = dpin96::Page_IC_0;
      ICsection   = IC0;
      break;
   case MCFPGA1:
   case OMNI1:
      //omniPage    = dpin96::Page_Omni_1;
      //omniSection = OMNI1;
      //mcPage      = dpin96::Page_MemCtrl_1;
      mcSection   = section;
      ICpage      = dpin96::Page_IC_0;
      ICsection   = IC0;
      break;
   default:
      cerr << "Unknown MC section selected in ac_slew_rate." << endl;
      break;
   }

   try
   {
   // two burst:
   // first for even channels
   // second for odd
    initDpin96Board(brdOffset);

    // setOmniLoopback(RT_TG_ERR_LOOP_DD_TO_COMP_LO_HI);
    // Set SF fail loopback from IC to Omni.
    pRT->w_K2write(ICsection, R_IC_SF_BRD_LOOP_EN, 0);

    // Then do my setups, although some of these may be redundant.
    setup_uram(omniAllPage, pattern_start_address, num_cycles_to_run,
       pattern_start_address+(m_num_vectors - 1) );

    m_period = m_slew_rate_pulse_period;
    setup_period_ram(omniAllPage);


    // load vector memory -- 8K+1 vectors, with occasional fails planted.
    if (load_dram == true)  {
       load_slew_rate_test_pattern(mcAllPage, pattern_start_address,
          m_num_vectors, expectFailCount, expectLFSR );
    }

    const double  vo[COMP_THRES]= { m_slew_rate_vol_incid, m_slew_rate_voh_incid
#if defined(COMPLETE_SLEW_RATE)
        , m_slew_rate_vol_refl, m_slew_rate_voh_refl
#endif
        };

    for(int s=0; s < SLEW; s++ )
    {
        int b = keAllChnl;
       //for(int b=0; b < 2; b++)
       //{
           for(int lev=0; lev < COMP_THRES; lev++ )
           {
               setup_history_ram(omniAllPage, brdOffset);
               // Log fails only.
               pRT->w_K2write(omniAllSection, R_PG_HST_MOD_SOF, 1);
               // Log only when URAM says to log.
               pRT->w_K2write(omniAllSection, R_PG_HST_MOD_STV, 1);

               setup_slew_rate_tset(omniAllPage, cd_vplist.get(), keAllChnl, s ? -edgeInc : edgeInc);
               setup_slew_rate_fset(omniAllPage, cd_vplist.get(), keAllChnl);

               // TO DO:
               // Set pin electronics (PATE) driver & comparator levels.
               //setup_pe(ICpage, 0);
               setup_slew_rate_pe(ICpage, allPins, vo[lev], keAllChnl);

               // transfer dram to sram (prime)
               prime_from_dram(dpin96::Page_MemCtrl_0, pattern_start_address, min(m_num_vectors, 2048));
               prime_from_dram(dpin96::Page_MemCtrl_1, pattern_start_address, min(m_num_vectors, 2048));

               // Display Omni configuration immediately prior to pattern start.

               // PG reset -- write to 1, then write back to zero.
               pRT->w_K2write(omniAllSection, R_OM_RST, 0x6);
               PhxUtils::DmdBus_waitMicroSecDly(DiagSupportLib::GetSlotNumber(), 1);
               pRT->w_K2write(omniAllSection, R_OM_RST, 0x0);

               // trigger pattern burst
               // pRT->w_K2write(omniAllSection, R_OM_PG_STRT, 0x1);
               pRT->w_rt_pg_start(omniAllSection, 0, (RT_RST_PG|RT_RST_FP), -1.0);
               // alternate trigger possibilities
               //pDPIN96->writePageDPIN96Reg(pageData, A_SYS_PG_START, 1);
               //pDPIN96->writePageDPIN96Reg(pageData, A_IC_PG_STRT, 1);

               // Wait for pattern run to finish before exiting the
               // program:  this is important if you want to capture
               // a complete signal scan in DSIM.
               numFail += check_pg_busy(dpin96::Page_Omni_0, num_cycles_to_run-1);
               if (n_board_chnl > 48)  {
                  numFail += check_pg_busy(dpin96::Page_Omni_1, 10);
               }
               pRT->w_K2write(omniAllSection, R_OM_PG_STOP, 0x1);
               switch (getFirmwareLevel())  {
               case CSCACDiag::keDpin96_Rev_C:
                  pRT->w_K2write(mcSection, R_MC_CACHE_PIPE_CONTROL, 0x4);
                  break;
               case CSCACDiag::keDpin96_VMC:
                  // disable run mode
                  pDPIN96->writePageDPIN96Reg(dpin96::Page_MemCtrl_0, A_VMC_VGEN_CSR, 0x0080);
                  pDPIN96->writePageDPIN96Reg(dpin96::Page_MemCtrl_1, A_VMC_VGEN_CSR, 0x0080);
                  break;
               default:
                  break;
               }
               CSCUtilImpl::DMD_wait(1.0e-06);


               SlewRateHistoryRAM(dpin96::Page_Omni_0, brdOffset, (csc::UINT32*)&slew[s][lev], (teChannelSel)b);
               if (n_board_chnl > 48)  {
                   SlewRateHistoryRAM(dpin96::Page_Omni_1, brdOffset, (csc::UINT32*)&slew[s][lev], (teChannelSel)b);
               }
           }
       //}
   }

   /*sout << endl;
   sout << setw(5)  << "Chnl";
   sout << setw(5)  << "Slew";
   sout << setw(9)  << "Wave";
   sout << setw(15) << "Measure(nsec)";
   sout << setw(15) << "Expect(nsec)";
   sout << setw(15) << "Err(nsec)";
   sout << endl;
   sout << endl;*/
//   m_DCInterface->LogMessage(sout, keDCLOG_ALL);

   const char* chSlew[2]={"Rise", "Fall"};
   const char* chWave[2]={"Incident", "Reflect"};
   bool  pass;

#ifdef DEBUG_MODE
   double dMinRise = 1e+99;
   double dMaxRise = 1e-99;

   double dMinFall = 1e+99;
   double dMaxFall = 1e-99;
#endif //DEBUG_MODE

    for(int chnl=0; chnl < n_board_chnl; chnl++)
    {
        for(int sl=0; sl < SLEW; sl++)
        {
            for (int w=0; w < WAVES; w++)
            {
                int wav = w << 1;

				double value	= - 1.0;
				double LoLimit	= 0.0;
				double HiLimit	= 0.0;
				STI_UNITS unit	= U_NULL;
				char comment1[60] = "";
				sprintf(comment1,"%-5s %-9s ",chSlew[sl],chWave[w]);
				char comment2[60] = "";

				int error_code = 0;
				pass = true;

                /*sout << setw(5) << chnl;
                sout << setw(5) << chSlew[sl];
                sout << setw(9) << chWave[w];*/

#if 0
                sout << setw(15) << slew[sl][1+wav][chnl];
                sout << setw(15) << slew[sl][0+wav][chnl];
                sout << setw(15) << slew[sl][1+wav][chnl] - slew[sl][0+wav][chnl];

                sout << endl;
                m_DCInterface->LogMessage(1,sout);
				sout.str("");

#else
                if(slew[sl][1+wav][chnl] == ~0U ||  slew[sl][0+wav][chnl] == ~0U || slew[sl][0+wav][chnl] == 0)
                {
                    //sout << "     Warning:  Edge not found.                *FAIL*";
					strcpy(comment2," Warning edge not found");
					error_code = 1;
                    //pass = false;
                }
                else if(slew[sl][1+wav][chnl] != slew[sl][0+wav][chnl])
                {
#ifdef MULTI_SAMPLE

                    csc::UINT32  thres0 = slew[sl][0+wav][chnl] / SLEW_RATE_SAMPLES + !!(slew[sl][0+wav][chnl] % SLEW_RATE_SAMPLES);
                    csc::UINT32  thres1 = slew[sl][1+wav][chnl] / SLEW_RATE_SAMPLES + !!(slew[sl][1+wav][chnl] % SLEW_RATE_SAMPLES);

                    double dTime = ((double)(thres0 - thres1)) * ((double)edgeInc) * 1e-3;
#else
                    double dTime = ((double)(slew[sl][1+wav][chnl] - slew[sl][0+wav][chnl])) * ((double)edgeInc) * 1e-3;
#endif
                    double dExpectTime = m_slew_rate_time;

    #if 1
					value = dTime;
					HiLimit = dExpectTime;
					LoLimit = 0.0;
					//unit = U_ns;

                    /*sout << setw(15) << dTime;
                    sout << setw(15) << dExpectTime;
                    sout << setw(15) << dTime - dExpectTime;
                    sout << setw(14) << ((dTime - dExpectTime) <= 0 ? " PASS " : "*FAIL*");
                    if((dTime - dExpectTime) > 0)
                        pass = false;*/
    #else
                    double msrRate = (m_slew_rate_vih - m_slew_rate_vil) / dTime;
                    double dExpectRate = 1.0;

					value = msrRate;
					HiLimit = dExpectRate;
					LoLimit = 0.0;
					unit = U_ns;

                    /*sout << setw(15) << msrRate;
                    sout << setw(15) << dExpectRate;
                    sout << setw(15) << msrRate - dExpectRate;
                    sout << setw(14) << ((msrRate - dExpectRate) >= 0 ? " PASS " : "*FAIL*");
                    if((msrRate - dExpectRate) < 0)
                        pass = false;*/
    #endif

#ifdef DEBUG_MODE
if(sl==0)
{
   dMinRise = dTime < dMinRise ? dTime : dMinRise;
   dMaxRise = dTime > dMaxRise ? dTime : dMaxRise;
}
else
{
   dMinFall = dTime < dMinFall ? dTime : dMinFall;
   dMaxFall = dTime > dMaxFall ? dTime : dMaxFall;
}
#endif //DEBUG_MODE

                }
                else
                {
                    //sout << "     Warning:  divide by zero.                *FAIL*";
					strcpy(comment2," Warning divide by zero");
					error_code = 2;
                    //pass = false;
                }

				pass = m_DCInterface->m_dlog->DLog(
					sl*20 + w*10 + error_code,
					comment1,
					value,
					LoLimit,
					HiLimit,
					unit,
					comment2,
					DiagSupportLib::GetSlotNumber(),
					chnl);

			   if (!pass)
                   numFail++;

                //sout << endl;
                //m_DCInterface->LogMessage(1,sout);

/*                int ret = m_DCInterface->ReportMsrmntResult((pass == true) ? keTR_PASSED : keTR_FAILED);
                if (ret == keCMD_REPEAT_MEASUREMENT) {
                    // A meaningful 'repeat' feature would require running the
                    // PG burst again, which is rather complicated.
                    m_DCInterface->m_dlog->DLogTestMessage(1, "Repeat Measurement is not possible in this diag.\n");

                    continue;
                }
                else if (ret == keCMD_STOP || ret == keCMD_MAX_FAIL) {
                          throw keTR_ABORTED;
                }
*/
				bool reset_pushed = DiagSupportLib::DiagUserReset();   // see 5.1.2
				if (reset_pushed)
				{
					string str ( DiagSupportLib::GetExternalName() );   // base class member func
					str += " Interrupted by User\n";
					m_DCInterface->m_dlog->DLogTestMessage(1,  str.c_str());
					///<SPR_128061> In the original source (see above) "throw" statement is used
					return CSC::Diag::keCalDiagAborted;
					///</SPR_128061>
				}
#endif
           }
        }
      }

#if 0 & defined(DEBUG_MODE )

      sout << endl;
      sout << "Min Rise = " << dMinRise << endl;
      sout << "Max Rise = " << dMaxRise << endl;
      sout << "Min Fall = " << dMinFall << endl;
      sout << "Max Fall = " << dMaxFall << endl;
      sout << endl;
      m_DCInterface->LogMessage(1,sout);
#endif

   }
   catch(teTaskResult taskResul)
   {
        result = CSC::Diag::keCalDiagFail;
		string str ( DiagSupportLib::GetExternalName() );
    	str += " : Aborted by User\n";
        m_DCInterface->m_dlog->DLogTestMessage(1,  str.c_str());
   }
   if (numFail > 0)  {
      result = CSC::Diag::keCalDiagFail;
   }
   return(result);
}

void CSCACDiag::setup_slew_rate_pe(csc::UINT32 pageData, csc::UINT32 channels, double vo, int startChnl)
{

    const double  range = 8.0;
    const double   vih = m_slew_rate_vih;
    const double   vil = m_slew_rate_vil;
    int nullPins = dpin96::IC_VPM_SYS_NULL;

    unsigned int section = pDPIN96->convertPageToSection(pageData);

    /*sout << " setup_pe " << endl;
#ifdef DEBUG_MODE
    sout << " VIH = " << vih << " V" << endl;
    sout << " VIL = " << vil << " V" << endl;
    sout << " VOH = " << vo << " V" << endl;
    sout << " VOL = " << vo << " V" << endl;
#endif
    m_DCInterface->LogMessage(1,sout);*/

    // Set channel reg to point to all channels entry of VPM.
    //pDPIN96->writePageDPIN96Reg(pageData, A_IC_CH_REG, channels);
    check_bi_fifo_busy(10);
    pRT->w_rt_vp_set_vp(RT_VP_ALL_CH);
    pRT->w_K2write(section, R_IC_CH_REG, channels);

    pDPIN96->setVIH( channels, range, vih );
    pDPIN96->setVIL( channels, range, vil );
    pDPIN96->setVOH( channels, range, vo );
    pDPIN96->setVOL( channels, range, vo );
    pDPIN96->disableVClamp( channels );

    for(int ch=0; ch<n_board_chnl; ch++){
       pDPIN96->loadPateDataByPin( ch, A_PE_DRV_CNTL, 0xF );
    }

#if !defined(SLEW_RATE_ALL_CHANNEL)

 #if 0 & defined(DEBUG_MODE)
 #ifdef DRIVER_SOURCE_SELECTION
    sout << "Driver Source Selection" << endl;
 #else
    sout << "Comparator Source Selection" << endl;
 #endif
    m_DCInterface->LogMessage(1,sout);
 #endif

    for(int ch=!startChnl; ch<n_board_chnl; ch=ch+2){
 #ifdef DRIVER_SOURCE_SELECTION
 //Driver Source Selection: DATA_(1-#)
        pDPIN96->loadPateDataByPin( ch, A_PE_DRV_DIN_T, 0x80 ); // Sel_D_BP = 0
        pDPIN96->loadPateDataByPin( ch, A_PE_DRV_CFG, 0x9 );  //Sel-D0-OR=0, Sel-En0=0, Sel-D0=1
 #else
 //Comparator Source Selection:  Ch(1-#)
        pDPIN96->loadPateDataByPin( ch, A_PE_COMP_CFG, 0x1030 ); // Sel_C_BP = 0 && Sel-Ch1-Mux=1
 #endif
    }

#endif

    pDPIN96->driverEnable(channels);

    pRT->w_rt_vp_set_vp(RT_VP_NULL);
    pRT->w_K2write(section, R_IC_CH_REG, nullPins);
}

void CSCACDiag::load_slew_rate_test_pattern(csc::UINT32 pageData, csc::UINT32 start_addr,
      csc::UINT32 count, unsigned int& expectFailCount,
      csc::UINT32& expectLFSR )
{
   unsigned int i;
   // bitStream is used to calculate the LFSR expect value.
   csc_rt::RT_BIT *bitStream = new csc_rt::RT_BIT[count];

   /*sout << " Loading " << dec << count << " vectors to DRAM at addr "
        << hex << start_addr << endl;
   m_DCInterface->LogMessage(1,sout);*/

   mc_init(pageData);

   // The following steps come from the MC FPGA overview slides.

   setVectorAddress(pageData, start_addr);

   // Load 1 extra vector at the end, to hopefully fix an
   // "X" data problem observed in the DSIM signal scan.
   const int extra=1;

   // Write data to DRAM.
   // First, initialize the entire DRAM area (as specified by count)
   // to the zero (background) pattern.
   for (i=0; i<(count+extra)*NUM_WORDS_PER_VECT; i++)  {
      if ((i%NUM_WORDS_PER_VECT)<NUM_WORDS_PER_VECT)  {
         switch (getFirmwareLevel())  {
         case CSCACDiag::keDpin96_Rev_C:

#ifdef MULTI_SAMPLE
             writeDramWord(pageData,
                (i%NUM_WORDS_PER_VECT),
                test_pattern5_1_rev_c[ i%NUM_WORDS_PER_VECT ]);
#else
            writeDramWord(pageData,
               (i%NUM_WORDS_PER_VECT),
               test_pattern5_rev_c[ i%NUM_WORDS_PER_VECT ]);
#endif
            break;
         case CSCACDiag::keDpin96_VMC:

#ifdef MULTI_SAMPLE

             writeDramWord(pageData,
                 (i%NUM_WORDS_PER_VECT), (i%NUM_WORDS_PER_VECT) ? test_pattern5_1_vmc[ i%NUM_WORDS_PER_VECT ] :
                     ((test_pattern5_1_vmc[ i%NUM_WORDS_PER_VECT ]) & 0xFFFF00FF) | ((i/NUM_WORDS_PER_VECT) << 8) );
#else
            writeDramWord(pageData,
				(i%NUM_WORDS_PER_VECT), (i%NUM_WORDS_PER_VECT) ? test_pattern5_vmc[ i%NUM_WORDS_PER_VECT ] :
					((test_pattern5_vmc[ i%NUM_WORDS_PER_VECT ]) & 0xFFFF00FF) | ((i/NUM_WORDS_PER_VECT) << 8) );
#endif
            break;
         default:
            break;
         }
      }
   }
   flushVLCtoDram(pageData);


#ifndef MULTI_SAMPLE

   /*sout << "Loading " << dec << extra
        << " extra vector(s) at end of pattern." << endl;
   m_DCInterface->LogMessage(1,sout);*/

   // Tag all vectors as pass initially.
   for (i=0; i<count; i++)  {
      bitStream[i] = 0;
   }

   expectLFSR = pRT->w_rt_LFSR_calc((csc_rt::UINT) count, bitStream);

   /*sout << dec ;
   expectFailCount = i-1;
   sout << "Planted " <<  expectFailCount << " failing vectors at addr (2**n)+1 .";
   sout << endl;
   sout << "Expect LFSR value =  " << hex << expectLFSR << dec << endl;
   m_DCInterface->LogMessage(1,sout);*/
#endif

   delete [] bitStream;
}

void CSCACDiag::setup_slew_rate_tset(csc::UINT32 pageData, csc_rt::UINT *vplist, int startChnl, int edgeInc)
{
   const int numChannels = vplist[0];
   csc_rt::UINT  *t1 = new csc_rt::UINT[numChannels];
   csc_rt::UINT  *t2 = new csc_rt::UINT[numChannels];
   csc_rt::UINT  *t3 = new csc_rt::UINT[numChannels];
   csc_rt::UINT  *t4 = new csc_rt::UINT[numChannels];
   int  i;


   /*sout << " setup_tset_rt " << endl;
   m_DCInterface->LogMessage(1,sout);*/

   // We want the same timing on all channels.
   // Timing is expressed in Kalos units of 1 picosec.
   // Tip from Emil:  Until we have working AC cal,
   // use edge times that are multiples of 2.5 nsec.
  for (int e=0; e<64; e++)
  {
      int uiRiseOffset;
      int uiFallOffset;

#if defined(SLEW_RATE_ALL_CHANNEL)

      uiRiseOffset= -5500;
      uiFallOffset=  2500;

      for (i=0; i<numChannels; i++)  {
         t1[i] = m_slew_rate_pulse_t1;   // DH/DL
         t2[i] = m_slew_rate_pulse_t2;	// DL
         t3[i] = edgeInc > 0 ? (m_slew_rate_pulse_t1 + uiRiseOffset + e*edgeInc) :
                               (m_slew_rate_pulse_t2 + uiFallOffset + e*edgeInc) ;
         t4[i] = 0;
      }
#else
       for (i=startChnl; i<numChannels; i=i+2)  {
          t1[i] = m_slew_rate_pulse_t1;   // DH/DL 20000
          t2[i] = m_slew_rate_pulse_t2;	  // DL    60000
          t3[i] = 0;
          t4[i] = 0;
       }

#ifdef DRIVER_SOURCE_SELECTION
         uiRiseOffset=4500;
         uiFallOffset=11500;
#else
         uiRiseOffset=1500;
         uiFallOffset=9500;
#endif

       for (i=!startChnl; i<numChannels; i=i+2)  {
          t1[i] = edgeInc > 0 ? (m_slew_rate_pulse_t1 + uiRiseOffset + e*edgeInc) :
                                (m_slew_rate_pulse_t2 + uiFallOffset + e*edgeInc) ;
          t2[i] = 0;
          t3[i] = 0;
          t4[i] = 0;
       }
#endif

      pRT->w_rt_tg_set_t1(vplist, e, t1);
      pRT->w_rt_tg_set_t2(vplist, e, t2);
      pRT->w_rt_tg_set_t3(vplist, e, t3);
      pRT->w_rt_tg_set_t4(vplist, e, t4);
  }
   delete [] t1;
   delete [] t2;
   delete [] t3;
   delete [] t4;
}


void CSCACDiag::setup_slew_rate_fset(csc::UINT32 pageData, csc_rt::UINT *vplist, int startChnl)
{
   int i;

   const int numChannels = vplist[0];
   RtTgFmt  *f1 = new RtTgFmt[numChannels];
   RtTgFmt  *f2 = new RtTgFmt[numChannels];
   RtTgFmt  *f3 = new RtTgFmt[numChannels];
   RtTgFmt  *f4 = new RtTgFmt[numChannels];

   /*sout << " setup_fset_rt " << endl;
   m_DCInterface->LogMessage(1,sout);*/

   // Using examples from Table 2 of the DPIN96 timing SRS, program
   // edges 1 to DIS_EDGE.
   // Program edge 2 and 3 to G2L  (drv low unconditional, in RZ format)
   // Program edge 4 to ELVN_MLVO  (expect data = dataport N, mask bit =
   //     dataport O)

   // FSET 0
#if defined(SLEW_RATE_ALL_CHANNEL)
   for (i=0; i<numChannels; i++)  {
      f1[i] = RT_FMT_DL;
      f2[i] = RT_FMT_DL;
      f3[i] = RT_FMT_ELVN_MLO;
      f4[i] = (RtTgFmt) RT_FMT_DIS_EDGE;
   }
#else
   for (i=startChnl; i<numChannels; i=i+2)  {
      f1[i] = RT_FMT_DL;
      f2[i] = RT_FMT_DL;
      f3[i] = (RtTgFmt) RT_FMT_DIS_EDGE;
      f4[i] = (RtTgFmt) RT_FMT_DIS_EDGE;
   }

   for (i=!startChnl; i<numChannels; i=i+2)  {
      f1[i] = RT_FMT_ELVN_MLO;
      f2[i] = (RtTgFmt) RT_FMT_DIS_EDGE;
      f3[i] = (RtTgFmt) RT_FMT_DIS_EDGE;
      f4[i] = (RtTgFmt) RT_FMT_DIS_EDGE;
   }
#endif
    pRT->w_rt_tg_set_f1(vplist, 0, f1);
    pRT->w_rt_tg_set_f2(vplist, 0, f2);
    pRT->w_rt_tg_set_f3(vplist, 0, f3);
    pRT->w_rt_tg_set_f4(vplist, 0, f4);

   // FSET 1
#if defined(SLEW_RATE_ALL_CHANNEL)
   for (i=0; i<numChannels; i++)  {
#else
   for (i=startChnl; i<numChannels; i=i+2)  {
#endif
      // For this format set, change edge B to DH.
      f1[i] = RT_FMT_DH;
   }

    pRT->w_rt_tg_set_f1(vplist, 1, f1);
	pRT->w_rt_tg_set_f2(vplist, 1, f2);
	pRT->w_rt_tg_set_f3(vplist, 1, f3);
	pRT->w_rt_tg_set_f4(vplist, 1, f4);

   //pDPIN96->enableComparator(channels);
   delete [] f1;
   delete [] f2;
   delete [] f3;
   delete [] f4;
}



void CSCACDiag::SlewRateHistoryRAM(csc::UINT32 omniPage, int brdOffset, csc::UINT32* pChnlThreshCycl, teChannelSel startChnl)
{
   csc::UINT32  channelIndex;
   csc::UINT32  lastChannel(0);

   if ((n_board_chnl <= 48)  && (omniPage == dpin96::Page_Omni_1))  {
      return;
   }

   channelIndex = brdOffset * 96;
   switch (omniPage)  {
   case dpin96::Page_Omni_0:
      channelIndex += 0;
      if (n_board_chnl < 48)  {
         // special case needed for DSIM
         lastChannel = channelIndex + n_board_chnl;
      }
      else  {
         lastChannel = channelIndex + 48;
      }
      break;
   case dpin96::Page_Omni_1:
      channelIndex += 48;
      if (n_board_chnl < 96)  {
         // special case needed for DSIM
         lastChannel = channelIndex + n_board_chnl;
      }
      else  {
         lastChannel = channelIndex + 48;
      }
      break;
   default:
      cerr << "Unknown omni/page selected in dumpHistoryRAM." << endl;
      break;
   }

   unsigned int section = pDPIN96->convertPageToSection(omniPage);

   unsigned int uiChInc= startChnl==2 ? 1 : 2;

#ifndef MULTI_SAMPLE
   unsigned int end_addr = pRT->w_K2read(section, R_PG_HST_ADD);
#endif

   unsigned int uiChOffset= startChnl==2 ? 0 : (!startChnl);

   for (unsigned int chan = channelIndex + uiChOffset; chan<lastChannel ; chan+=uiChInc)
   {
#ifdef MULTI_SAMPLE

       pRT->w_rt_vp_set_vp(chan);
       int ind = chan - brdOffset * 96 + (startChnl==2 ? 0 : (startChnl ? 1 : -1));
       pChnlThreshCycl[ind] = pRT->w_K2read(section, R_TG_FP_FC_B);
       pRT->w_rt_vp_set_vp(RT_VP_NULL);

#else

       pRT->w_rt_vp_set_vp(chan);
       for (unsigned int i=0; i<end_addr; i++)
       {
          int cycCnt = pRT->w_K2readOffset(section, R_PG_HST_CYC_CNTR, i);

          int tgHstRam  = pRT->w_K2readOffset(section, R_TG_HST_RAM, i);
          int ind = chan - brdOffset * 96 + (startChnl==2 ? 0 : (startChnl ? 1 : -1));

          if(( ((tgHstRam >> 4) | (tgHstRam >> 10) | (tgHstRam >> 16) | (tgHstRam >> 22)) & 0x1) &&
             pChnlThreshCycl[ind]==~0U)
          {
              pChnlThreshCycl[ind] = cycCnt;
          }

          int ret = m_DCInterface->CheckState();
          if (ret == keCMD_STOP || ret == keCMD_MAX_FAIL) {
                    throw keTR_ABORTED;
          }
       }
       pRT->w_rt_vp_set_vp(RT_VP_NULL);

       int overflow    = pRT->w_K2read(section, R_PG_HST_OVER);
       if (overflow != 0)  {
          sout << "PG_HST_OVER indicates history RAM overflow occurred." << endl;
          m_DCInterface->LogMessage(1,sout);
       }
#endif
   }

   return;
}

#define MAX_MINI_CAL 2000
#define LEVELS 2
#define COMP_THRES 2

#define TG_CAL_VAL          0x200   // 10 ns

#define PERIOD  0x1000 // 0x200- 10ns, 0x1000- 80ns, 0x1800-120ns

#define DRV_FIRST_EDGE      0x400   // 0x400 - 20 ns,  0x33 - 1 ns
#define DRV_SECOND_EDGE     0xC00   // 0xC00 - 60 ns, 0x180 - 7.5 ns

#define TSET_STEP   19.53125      // 19 ps
#define DEVIATION   2
#define OMNI_INTERNAL_LOOPBACK
#define SAMPLES     100

#define FAIL_COUNT(x) ((x)/SAMPLES+!!((x)%SAMPLES))


CSC::Diag::teDiagResult
CSCACDiag::ac_mini_cal(csc::UINT32 section, int brdOffset, bool load_dram)
{
   double edgeInc = TSET_STEP;

   //csc::UINT32 omniPage;
   //csc::UINT32 omniSection;
   csc::UINT32 ICsection;
   //csc::UINT32 mcPage;
   csc::UINT32 mcSection(0);
   //csc::UINT32 ICpage;
   const int omniAllPage    = dpin96::Page_Omni_All;
   const int omniAllSection = OMNI;
   const int mcAllPage      = dpin96::Page_MemCtrl_All;
   CSC::Diag::teDiagResult result = CSC::Diag::keCalDiagPass;
   csc::UINT32  numFail = 0;
   const int numChannels = n_board_chnl;

   csc::UINT32 FailCounter[LEVELS][numChannels];

   memset(FailCounter, 0, sizeof(FailCounter));

	sprintf(m_speBuf, "AC Mini-Cal test, Asic %u", section); // 32_to_64_porting 
	//m_DCInterface->m_dlog->DLogSubtitle( m_speBuf );

   m_num_vectors = 128;
   int num_cycles_to_run = m_num_vectors * SAMPLES;

   static int pattern_start_address = 0;

   switch (section)  {
   case MCFPGA0:
   case OMNI0:
      //omniPage    = dpin96::Page_Omni_0;
      //omniSection = OMNI0;
      //mcPage      = dpin96::Page_MemCtrl_0;
      mcSection   = section;
      //ICpage      = dpin96::Page_IC_0;
      ICsection   = IC0;
      break;
   case MCFPGA1:
   case OMNI1:
      //omniPage    = dpin96::Page_Omni_1;
      //omniSection = OMNI1;
      //mcPage      = dpin96::Page_MemCtrl_1;
      mcSection   = section;
      //ICpage      = dpin96::Page_IC_0;
      ICsection   = IC0;
      break;
   default:
      cerr << "Unknown MC section selected in ac_mini_cal." << endl;
      break;
   }

   try
   {
    initDpin96Board(brdOffset);

#if defined(OMNI_INTERNAL_LOOPBACK)
    setOmniLoopback(RT_TG_ERR_LOOP_DD_TO_COMP_LO_HI);
#endif

    // Set SF fail loopback from IC to Omni.
    pRT->w_K2write(ICsection, R_IC_SF_BRD_LOOP_EN, 0);

    // Then do my setups, although some of these may be redundant.
    setup_uram(omniAllPage, pattern_start_address, num_cycles_to_run,
       pattern_start_address+(m_num_vectors - 1) );

    m_period = PERIOD;
    setup_period_ram(omniAllPage);


    pRT->w_rt_vp_set_vp(RT_VP_ALL_CH);
    for (int i=0; i<512; i++)  {
       pRT->w_K2writeOffset(ALL_OMNI, R_TG_CAL_RAM, i, TG_CAL_VAL);
    }
    pRT->w_rt_vp_set_vp(RT_VP_NULL);

    for(int exp=0; exp < LEVELS; exp++)
    {
        // load vector memory -- 8K+1 vectors, with occasional fails planted.
       load_mini_cal_pattern(mcAllPage, pattern_start_address,
            m_num_vectors, exp);

       setup_history_ram(omniAllPage, brdOffset);
       // Log fails only.
       pRT->w_K2write(omniAllSection, R_PG_HST_MOD_SOF, 1);
       // Log only when URAM says to log.
       pRT->w_K2write(omniAllSection, R_PG_HST_MOD_STV, 1);

       setup_mini_cal_tset();
       setup_mini_cal_fset(omniAllPage, cd_vplist.get(), exp);

#if !defined(OMNI_INTERNAL_LOOPBACK)
       // TO DO:
       // Set pin electronics (PATE) driver & comparator levels.
       //setup_pe(ICpage, 0);
       setup_pe(ICpage, pDPIN96->getVPM()->getBoardAll());
#endif

       // transfer dram to sram (prime)
       prime_from_dram(dpin96::Page_MemCtrl_0, pattern_start_address, min(m_num_vectors, 2048));
       prime_from_dram(dpin96::Page_MemCtrl_1, pattern_start_address, min(m_num_vectors, 2048));

       // Display Omni configuration immediately prior to pattern start.

       // PG reset -- write to 1, then write back to zero.
       pRT->w_K2write(omniAllSection, R_OM_RST, 0x6);
       PhxUtils::DmdBus_waitMicroSecDly(DiagSupportLib::GetSlotNumber(), 1);
       pRT->w_K2write(omniAllSection, R_OM_RST, 0x0);

       // trigger pattern burst
       // pRT->w_K2write(omniAllSection, R_OM_PG_STRT, 0x1);
       pRT->w_rt_pg_start(omniAllSection, 0, (RT_RST_PG|RT_RST_FP), -1.0);
       // alternate trigger possibilities
       //pDPIN96->writePageDPIN96Reg(pageData, A_SYS_PG_START, 1);
       //pDPIN96->writePageDPIN96Reg(pageData, A_IC_PG_STRT, 1);

       // Wait for pattern run to finish before exiting the
       // program:  this is important if you want to capture
       // a complete signal scan in DSIM.
       numFail += check_pg_busy(dpin96::Page_Omni_0, num_cycles_to_run);
       if (n_board_chnl > 48)  {
          numFail += check_pg_busy(dpin96::Page_Omni_1, 10);
       }
       pRT->w_K2write(omniAllSection, R_OM_PG_STOP, 0x1);
       switch (getFirmwareLevel())  {
       case CSCACDiag::keDpin96_Rev_C:
          pRT->w_K2write(mcSection, R_MC_CACHE_PIPE_CONTROL, 0x4);
          break;
       case CSCACDiag::keDpin96_VMC:
          // disable run mode
          pDPIN96->writePageDPIN96Reg(dpin96::Page_MemCtrl_0, A_VMC_VGEN_CSR, 0x0080);
          pDPIN96->writePageDPIN96Reg(dpin96::Page_MemCtrl_1, A_VMC_VGEN_CSR, 0x0080);
          break;
       default:
          break;
       }
       CSCUtilImpl::DMD_wait(1.0e-06);

#if 0
       if(exp)
           pRT->w_rt_tg_get_a_fcnt(&cd_vplist.get()[0], &FailCounter[exp][0]);
       else
           pRT->w_rt_tg_get_b_fcnt(&cd_vplist.get()[0], &FailCounter[exp][0]);

#else
       for(csc::UINT32 om=0; om < dpin96::OMNI_COUNT; om++)
       {
           for(csc::UINT32 ch=0; ch < dpin96::Num_Chans_On_Omni; ch++)
           {
               pRT->w_rt_vp_set_vp((brdOffset*dpin96::OMNI_COUNT + om)*dpin96::Num_Chans_On_Omni+ch);
               FailCounter[exp][om*dpin96::Num_Chans_On_Omni + ch] = pRT->w_K2read(om==0 ? OMNI0 : OMNI1,
                                                                            exp ? R_TG_FP_FC_A:R_TG_FP_FC_B);
           }
       }

       pRT->w_rt_vp_set_vp(RT_VP_NULL);
#endif
    }
		/*sout << endl << "   Max allowed mini-cal value = " <<  MAX_MINI_CAL << " ps" << endl << endl;
		m_DCInterface->LogMessage(1,sout);*/

        for(int ch=0; ch < n_board_chnl; ch++)
        {
            bool pass=true;
			char drv_l[60] = "";
			char drv_h[60] = "";

			sprintf(drv_l,"Drv Low %-6f ps",FAIL_COUNT(FailCounter[1][ch]) * edgeInc);
			sprintf(drv_h,"Drv High %-6f ps",FAIL_COUNT(FailCounter[0][ch]) * edgeInc);


            /*sout << "    Chnl " << setw(2) << ch ;

            for(int exp=0; exp < LEVELS; exp++)
            {
                sout << "   Drv " <<  (exp ? "Low" : "High");
                sout << " = " << setw(7) << FAIL_COUNT(FailCounter[exp][ch]) * edgeInc << " ps";
            }*/

            m_pMiniCal[ch] = (int)((FAIL_COUNT(max(FailCounter[0][ch], FailCounter[1][ch]))*edgeInc)+0.5);

            /*sout << "   Cal val = " <<  m_pMiniCal[ch] << " ps";

            if(m_pMiniCal[ch] > MAX_MINI_CAL)
            {
                pass = false;
                numFail++;
                sout << "   *FAIL*";
            }
            else
            {
                sout << "    PASS";
            }

            sout << endl;
            m_DCInterface->LogMessage(1,sout);
			sout.str("");*/

			pass = m_DCInterface->m_dlog->DLog(
				m_DCInterface->m_dlog->getTestID(),
				drv_h,
				m_pMiniCal[ch],
				0,//m_pMiniCal is unsigned int!!!
				MAX_MINI_CAL,
				U_INT,
				drv_l,
				DiagSupportLib::GetSlotNumber(),
				ch);

			if(!pass){
				numFail++;
			}

/*            int ret = m_DCInterface->ReportMsrmntResult((pass == true) ? keTR_PASSED : keTR_FAILED);
            if (ret == keCMD_REPEAT_MEASUREMENT) {
                // A meaningful 'repeat' feature would require running the
                // PG burst again, which is rather complicated.
                m_DCInterface->m_dlog->DLogTestMessage(1, "Repeat Measurement is not possible in this diag.\n");

                continue;
            }
            else if (ret == keCMD_STOP || ret == keCMD_MAX_FAIL) {
                      throw keTR_ABORTED;
            }
*/
			bool reset_pushed = DiagSupportLib::DiagUserReset();   // see 5.1.2
			if (reset_pushed)
			{
				string str ( DiagSupportLib::GetExternalName() );   // base class member func
				str += " Interrupted by User\n";
				m_DCInterface->m_dlog->DLogTestMessage(1,  str.c_str());
				///<SPR_128061> In the original source (see above) "throw" statement is used
				return CSC::Diag::keCalDiagAborted;
				///</SPR_128061>
			}
       }
   }
   catch(teTaskResult taskResul)
   {
        result = CSC::Diag::keCalDiagFail;
		string str ( DiagSupportLib::GetExternalName() );
        str += " : Aborted by User\n";
        m_DCInterface->m_dlog->DLogTestMessage(1,  str.c_str());
   }


   if (numFail > 0)  {
      result = CSC::Diag::keCalDiagFail;
   }
   return(result);
}

void CSCACDiag::load_mini_cal_pattern(csc::UINT32 pageData, csc::UINT32 start_addr,
      csc::UINT32 count, bool bExp)
{
   unsigned int i;

   /*sout << " Loading " << dec << count << " vectors to DRAM at addr "
        << hex << start_addr << endl;

   m_DCInterface->LogMessage(1,sout);*/

   mc_init(pageData);

   // The following steps come from the MC FPGA overview slides.

   setVectorAddress(pageData, start_addr);

   // Load 1 extra vector at the end, to hopefully fix an
   // "X" data problem observed in the DSIM signal scan.
   const int extra=1;

   // Write data to DRAM.
   // First, initialize the entire DRAM area (as specified by count)
   // to the zero (background) pattern.
   for (i=0; i<(count+extra)*NUM_WORDS_PER_VECT; i++)  {
      if ((i%NUM_WORDS_PER_VECT)<NUM_WORDS_PER_VECT)  {
         switch (getFirmwareLevel())  {
         case CSCACDiag::keDpin96_Rev_C:
            if(bExp)
                writeDramWord(pageData,
                              (i%NUM_WORDS_PER_VECT),
                              test_pattern5_rev_c[ i%NUM_WORDS_PER_VECT ]);
            else

                writeDramWord(pageData,
                              (i%NUM_WORDS_PER_VECT),
                              test_pattern6_rev_c[ i%NUM_WORDS_PER_VECT ]);
         break;
         case CSCACDiag::keDpin96_VMC:
             if(bExp)
                 writeDramWord(pageData,
                    (i%NUM_WORDS_PER_VECT), (i%NUM_WORDS_PER_VECT) ? test_pattern6_vmc[ i%NUM_WORDS_PER_VECT ] :
					((test_pattern6_vmc[ i%NUM_WORDS_PER_VECT ]) & 0xFFFF00FF) | ((i/NUM_WORDS_PER_VECT) << 8) );
             else
                 writeDramWord(pageData,
                    (i%NUM_WORDS_PER_VECT), (i%NUM_WORDS_PER_VECT) ? test_pattern7_vmc[ i%NUM_WORDS_PER_VECT ] :
					((test_pattern7_vmc[ i%NUM_WORDS_PER_VECT ]) & 0xFFFF00FF) | ((i/NUM_WORDS_PER_VECT) << 8) );
            break;
         default:
            break;
         }
      }
   }
   flushVLCtoDram(pageData);
   /*sout << "Loading " << dec << extra
        << " extra vector(s) at end of pattern." << endl;
   m_DCInterface->LogMessage(1,sout);

   sout << dec ;
   sout << endl;
   m_DCInterface->LogMessage(1,sout);*/
}

void CSCACDiag::setup_mini_cal_tset()
{
   /*sout << " setup_tset_rt " << endl;
   m_DCInterface->LogMessage(1,sout);*/

   pRT->w_rt_vp_set_vp(RT_VP_ALL_CH);
   for (int e=0; e < 128; e++)
   {
      pRT->w_K2writeOffset(ALL_OMNI, R_TG_TS_RAM_A, e, DRV_FIRST_EDGE);   // DH/DL 20 ns
      pRT->w_K2writeOffset(ALL_OMNI, R_TG_TS_RAM_B, e, DRV_SECOND_EDGE);  // DL    60 ns
      pRT->w_K2writeOffset(ALL_OMNI, R_TG_TS_RAM_C, e, DRV_FIRST_EDGE+e); // EXP   20 ns + e*LSB
      pRT->w_K2writeOffset(ALL_OMNI, R_TG_TS_RAM_D, e, 0);
   }
   pRT->w_rt_vp_set_vp(RT_VP_NULL);
}


void CSCACDiag::setup_mini_cal_fset(csc::UINT32 pageData, csc_rt::UINT *vplist, int exp)
{
   int i;

   const int numChannels = vplist[0];
   RtTgFmt  *f1 = new RtTgFmt[numChannels];
   RtTgFmt  *f2 = new RtTgFmt[numChannels];
   RtTgFmt  *f3 = new RtTgFmt[numChannels];
   RtTgFmt  *f4 = new RtTgFmt[numChannels];

   /*sout << " setup_fset_rt " << endl;
   m_DCInterface->LogMessage(1,sout);*/

   // Using examples from Table 2 of the DPIN96 timing SRS, program
   // edges 1 to DIS_EDGE.
   // Program edge 2 and 3 to G2L  (drv low unconditional, in RZ format)
   // Program edge 4 to ELVN_MLVO  (expect data = dataport N, mask bit =
   //     dataport O)

   // FSET 0
   for (i=0; i<numChannels; i++)  {
      f1[i] = exp ? RT_FMT_DH : RT_FMT_DL;
      f2[i] = exp ? RT_FMT_DH : RT_FMT_DL;
      f3[i] = RT_FMT_ELVN_MLO;
      f4[i] = (RtTgFmt) RT_FMT_DIS_EDGE;
   }
    pRT->w_rt_tg_set_f1(vplist, 0, f1);
    pRT->w_rt_tg_set_f2(vplist, 0, f2);
    pRT->w_rt_tg_set_f3(vplist, 0, f3);
    pRT->w_rt_tg_set_f4(vplist, 0, f4);

   // FSET 1
   for (i=0; i<numChannels; i++)  {
      // For this format set, change edge B to DH.
      f1[i] = exp ? RT_FMT_DL : RT_FMT_DH;
   }

    pRT->w_rt_tg_set_f1(vplist, 1, f1);
	pRT->w_rt_tg_set_f2(vplist, 1, f2);
	pRT->w_rt_tg_set_f3(vplist, 1, f3);
	pRT->w_rt_tg_set_f4(vplist, 1, f4);

   //pDPIN96->enableComparator(channels);
   delete [] f1;
   delete [] f2;
   delete [] f3;
   delete [] f4;
}


void CSCACDiag::getMiniCalValues(unsigned int* pMiniCalValues)
{
    for(int ch=0; ch < n_board_chnl; ch++)
        pMiniCalValues[ch] = m_pMiniCal[ch];
}


#define VFV_NUM_VECTORS 60

#define VFV_TG_CAL_VAL          0x0   // 10 ns

#define VFV_PERIOD  0x800 // 0x800 - 40ns, 0x400- 20ns

#define VFV_GROUPS 4

#define VFV_RANGE 36

#define VFV_PICO_RANGE 5

#if 0
#define DRV_HI 0x0      // 0ns
#define DRV_LO 0x200    // 0x200 - 10 ns

#define EXP_HI 0x100    // 0x100 -  5 ns
#define EXP_LO 0x300    // 0x300 - 15 ns

#else

#define DRV_HI 0x0      // 0ns
#define DRV_LO 0x400    // 0x400 - 20ns

#define EXP_HI 0x200    // 0x200 - 10ns
#define EXP_LO 0x600    // 0x600 - 30ns

#endif

CSC::Diag::teDiagResult
CSCACDiag::ac_vernier_func_verify(csc::UINT32 section, int brdOffset, bool load_dram)
{
   //csc::UINT32 omniPage;
   //csc::UINT32 omniSection;
   csc::UINT32 ICsection;
   //csc::UINT32 mcPage;
   csc::UINT32 mcSection(0);
   //csc::UINT32 ICpage;
   const int omniAllPage    = dpin96::Page_Omni_All;
   const int omniAllSection = OMNI;
   const int mcAllPage      = dpin96::Page_MemCtrl_All;
   CSC::Diag::teDiagResult result = CSC::Diag::keCalDiagPass;
   csc::UINT32  numFail = 0;

/*
    A B C D

    D e D e
    e D e D
    d E d E
    E d E d
*/

   void* RegGrp[4][2]=
   {
       {R_TG_A_DRV_VRN_CAL_RAM, R_TG_C_DRV_VRN_CAL_RAM},
       {R_TG_B_DRV_VRN_CAL_RAM, R_TG_D_DRV_VRN_CAL_RAM},
       {R_TG_B_EXP_VRN_CAL_RAM, R_TG_D_EXP_VRN_CAL_RAM},
       {R_TG_A_EXP_VRN_CAL_RAM, R_TG_C_EXP_VRN_CAL_RAM},
   };


   const char *RegGrpNames[4][2]=
   {
       {"TG_A_DRV_VRN_CAL_RAM", "TG_C_DRV_VRN_CAL_RAM"},
       {"TG_B_DRV_VRN_CAL_RAM", "TG_D_DRV_VRN_CAL_RAM"},
       {"TG_B_EXP_VRN_CAL_RAM", "TG_D_EXP_VRN_CAL_RAM"},
       {"TG_A_EXP_VRN_CAL_RAM", "TG_C_EXP_VRN_CAL_RAM"},
   };

	sprintf(m_speBuf, "AC Vernier functionality verify test, Asic %u", section);  // 32_to_64_porting 
	m_DCInterface->m_dlog->DLogSubtitle( m_speBuf );

   m_num_vectors = VFV_NUM_VECTORS;
   int num_cycles_to_run = m_num_vectors;

   static int pattern_start_address = 0;

   switch (section)  {
   case MCFPGA0:
   case OMNI0:
      //omniPage    = dpin96::Page_Omni_0;
      //omniSection = OMNI0;
      //mcPage      = dpin96::Page_MemCtrl_0;
      mcSection   = section;
      //ICpage      = dpin96::Page_IC_0;
      ICsection   = IC0;
      break;
   case MCFPGA1:
   case OMNI1:
      //omniPage    = dpin96::Page_Omni_1;
      //omniSection = OMNI1;
      //mcPage      = dpin96::Page_MemCtrl_1;
      mcSection   = section;
      //ICpage      = dpin96::Page_IC_0;
      ICsection   = IC0;
      break;
   default:
      cerr << "Unknown MC section selected in ac_mini_cal." << endl;
      break;
   }

   try
   {
    initDpin96Board(brdOffset);

    setOmniLoopback(RT_TG_ERR_LOOP_DD_TO_COMP_LO_HI);

    // Set SF fail loopback from IC to Omni.
    pRT->w_K2write(ICsection, R_IC_SF_BRD_LOOP_EN, 0);

    // Then do my setups, although some of these may be redundant.
    setup_uram(omniAllPage, pattern_start_address, num_cycles_to_run,
       pattern_start_address+(m_num_vectors - 1) );

    m_period = VFV_PERIOD;
    setup_period_ram(omniAllPage);


    pRT->w_rt_vp_set_vp(RT_VP_ALL_CH);
    for (int i=0; i<512; i++)  {
       pRT->w_K2writeOffset(ALL_OMNI, R_TG_CAL_RAM, i, VFV_TG_CAL_VAL);
    }
    pRT->w_rt_vp_set_vp(RT_VP_NULL);

    load_vernier_func_pattern(mcAllPage, pattern_start_address, m_num_vectors);

    for(int gr=0; gr < VFV_GROUPS; gr++)
    {
       setup_vernier_func_tset(gr&1);
       setup_vernier_func_fset(omniAllPage, cd_vplist.get(), gr&1);


       // transfer dram to sram (prime)
       prime_from_dram(dpin96::Page_MemCtrl_0, pattern_start_address, min(m_num_vectors, 2048));
       prime_from_dram(dpin96::Page_MemCtrl_1, pattern_start_address, min(m_num_vectors, 2048));

       // Display Omni configuration immediately prior to pattern start.

       // PG reset -- write to 1, then write back to zero.
       pRT->w_K2write(omniAllSection, R_OM_RST, 0x6);
       PhxUtils::DmdBus_waitMicroSecDly(DiagSupportLib::GetSlotNumber(), 1);
       pRT->w_K2write(omniAllSection, R_OM_RST, 0x0);

       void* reg1 = RegGrp[gr][0];
       void* reg2 = RegGrp[gr][1];


	   {
		   /*stringstream sout;
		   //sout << "verifying: " << RegGrpNames[gr][0] <<  " and " << RegGrpNames[gr][1] <<endl;
		   m_DCInterface->LogMessage(1,sout);*/
	   }


       for(int vcal=0; vcal < VFV_RANGE; vcal++)
       {
          setup_history_ram(omniAllPage, brdOffset);
          // Log fails only.
          pRT->w_K2write(omniAllSection, R_PG_HST_MOD_SOF, 1);
          // Log only when URAM says to log.
          pRT->w_K2write(omniAllSection, R_PG_HST_MOD_STV, 1);

           csc_rt::UINT regVal = vcal < VFV_PICO_RANGE ?
               (1<<vcal) :
               ((vcal-VFV_PICO_RANGE+1)<< VFV_PICO_RANGE);

            pRT->w_rt_vp_set_vp(RT_VP_ALL_CH);
            pRT->w_K2writeOffset(ALL_OMNI, reg1, 0, regVal);
            pRT->w_K2writeOffset(ALL_OMNI, reg2, 0, regVal);
            pRT->w_rt_vp_set_vp(RT_VP_NULL);


			/*sout << endl;
			sout << "Patern burst #" << vcal;
			sout << "    Vernier Cal RAM value = " << regVal
				<< " : Nano Range = " << (vcal < VFV_PICO_RANGE ? 0 : (vcal-VFV_PICO_RANGE+1))
				<< " : Pico Range = " << (vcal < VFV_PICO_RANGE ? (1<<vcal) : 0)
				<< endl;
			m_DCInterface->LogMessage(1,sout);*/

           // trigger pattern burst
           // pRT->w_K2write(omniAllSection, R_OM_PG_STRT, 0x1);
           pRT->w_rt_pg_start(omniAllSection, 0, (RT_RST_PG|RT_RST_FP), -1.0);
           // alternate trigger possibilities
           //pDPIN96->writePageDPIN96Reg(pageData, A_SYS_PG_START, 1);
           //pDPIN96->writePageDPIN96Reg(pageData, A_IC_PG_STRT, 1);

           // Wait for pattern run to finish before exiting the
           // program:  this is important if you want to capture
           // a complete signal scan in DSIM.
           numFail += check_pg_busy(dpin96::Page_Omni_0, num_cycles_to_run);
           if (n_board_chnl > 48)  {
              numFail += check_pg_busy(dpin96::Page_Omni_1, 10);
           }
           pRT->w_K2write(omniAllSection, R_OM_PG_STOP, 0x1);
           switch (getFirmwareLevel())  {
           case CSCACDiag::keDpin96_Rev_C:
              pRT->w_K2write(mcSection, R_MC_CACHE_PIPE_CONTROL, 0x4);
              break;
           case CSCACDiag::keDpin96_VMC:
              // disable run mode
              pDPIN96->writePageDPIN96Reg(dpin96::Page_MemCtrl_0, A_VMC_VGEN_CSR, 0x0080);
              pDPIN96->writePageDPIN96Reg(dpin96::Page_MemCtrl_1, A_VMC_VGEN_CSR, 0x0080);
              break;
           default:
              break;
           }
           CSCUtilImpl::DMD_wait(1.0e-06);

		   int testID = (gr+1)*vcal*1000;
           numFail += dumpVernierFuncData(dpin96::Page_Omni_0, brdOffset, gr, testID);
           if (n_board_chnl > 48)  {
               numFail += dumpVernierFuncData(dpin96::Page_Omni_1, brdOffset, gr, testID);
           }

/*           int ret = m_DCInterface->ReportMsrmntResult( numFail ? keTR_FAILED : keTR_PASSED );
           if (ret == keCMD_REPEAT_MEASUREMENT) {
               // A meaningful 'repeat' feature would require running the
               // PG burst again, which is rather complicated.
               m_DCInterface->m_dlog->DLogTestMessage(1, "Repeat Measurement is not possible in this diag.\n");

               continue;
           }
           else if (ret == keCMD_STOP || ret == keCMD_MAX_FAIL) {
                     throw keTR_ABORTED;
           }
*/
		bool reset_pushed = DiagSupportLib::DiagUserReset();   // see 5.1.2
		if (reset_pushed)
		{
			string str ( DiagSupportLib::GetExternalName() );   // base class member func
			str += " Interrupted by User\n";
			m_DCInterface->m_dlog->DLogTestMessage(1,  str.c_str());
			///<SPR_128061> In the original source (see above) "throw" statement is used
			return CSC::Diag::keCalDiagAborted;
			///</SPR_128061>
		}
           pRT->w_rt_vp_set_vp(RT_VP_ALL_CH);
           pRT->w_K2writeOffset(ALL_OMNI, reg1, 0, 0);
           pRT->w_K2writeOffset(ALL_OMNI, reg2, 0, 0);
           pRT->w_rt_vp_set_vp(RT_VP_NULL);
        }
     }
   }
   catch(teTaskResult taskResul)
   {
        result = CSC::Diag::keCalDiagFail;
		string str ( DiagSupportLib::GetExternalName() );
        str += " : Aborted by User\n";
        m_DCInterface->m_dlog->DLogTestMessage(1,  str.c_str());
   }


   if (numFail > 0)  {
      result = CSC::Diag::keCalDiagFail;
   }
   return(result);
}

void CSCACDiag::load_vernier_func_pattern(csc::UINT32 pageData, csc::UINT32 start_addr,
      csc::UINT32 count)
{
   unsigned int i;

   /*sout << " Loading " << dec << count << " vectors to DRAM at addr "
        << hex << start_addr << endl;

   m_DCInterface->LogMessage(1,sout);*/

   mc_init(pageData);

   // The following steps come from the MC FPGA overview slides.

   setVectorAddress(pageData, start_addr);

   // Load 1 extra vector at the end, to hopefully fix an
   // "X" data problem observed in the DSIM signal scan.
   const int extra=1;

   // Write data to DRAM.
   // First, initialize the entire DRAM area (as specified by count)
   // to the zero (background) pattern.
   for (i=0; i<(count+extra)*NUM_WORDS_PER_VECT; i++)  {
      if ((i%NUM_WORDS_PER_VECT)<NUM_WORDS_PER_VECT)  {
         switch (getFirmwareLevel())  {
         case CSCACDiag::keDpin96_Rev_C:
                writeDramWord(pageData,
                              (i%NUM_WORDS_PER_VECT),
                              test_pattern_vfv_rev_c[ i%NUM_WORDS_PER_VECT ]);
         break;
         case CSCACDiag::keDpin96_VMC:
                 writeDramWord(pageData, (i%NUM_WORDS_PER_VECT),
                               test_pattern_vfv_vmc[ i%NUM_WORDS_PER_VECT ]);
            break;
         default:
            break;
         }
      }
   }
   flushVLCtoDram(pageData);
}

void CSCACDiag::setup_vernier_func_tset(int iTs)
{
   /*sout << " setup_tset_rt " << endl;
   m_DCInterface->LogMessage(1,sout);*/

   pRT->w_rt_vp_set_vp(RT_VP_ALL_CH);
   pRT->w_K2writeOffset(ALL_OMNI, R_TG_TS_RAM_A, 0, iTs ? EXP_HI : DRV_HI); // DH/EH
   pRT->w_K2writeOffset(ALL_OMNI, R_TG_TS_RAM_B, 0, iTs ? DRV_HI : EXP_HI); // EH/DH
   pRT->w_K2writeOffset(ALL_OMNI, R_TG_TS_RAM_C, 0, iTs ? EXP_LO : DRV_LO); // DL/EL
   pRT->w_K2writeOffset(ALL_OMNI, R_TG_TS_RAM_D, 0, iTs ? DRV_LO : EXP_LO); // EL/DL
   pRT->w_rt_vp_set_vp(RT_VP_NULL);
}


void CSCACDiag::setup_vernier_func_fset(csc::UINT32 pageData, csc_rt::UINT *vplist, int iFs)
{
   int i;

   const int numChannels = vplist[0];
   RtTgFmt  *f1 = new RtTgFmt[numChannels];
   RtTgFmt  *f2 = new RtTgFmt[numChannels];
   RtTgFmt  *f3 = new RtTgFmt[numChannels];
   RtTgFmt  *f4 = new RtTgFmt[numChannels];

   /*sout << " setup_fset_rt " << endl;
   m_DCInterface->LogMessage(1,sout);*/


   // FSET 0
   for (i=0; i<numChannels; i++)  {
      f1[i] = iFs ? RT_FMT_EH : RT_FMT_DH;
      f2[i] = iFs ? RT_FMT_DH : RT_FMT_EH;
      f3[i] = iFs ? RT_FMT_EL : RT_FMT_DL;
      f4[i] = iFs ? RT_FMT_DL : RT_FMT_EL;
   }
    pRT->w_rt_tg_set_f1(vplist, 0, f1);
    pRT->w_rt_tg_set_f2(vplist, 0, f2);
    pRT->w_rt_tg_set_f3(vplist, 0, f3);
    pRT->w_rt_tg_set_f4(vplist, 0, f4);


   //pDPIN96->enableComparator(channels);
   delete [] f1;
   delete [] f2;
   delete [] f3;
   delete [] f4;
}

int CSCACDiag::dumpVernierFuncData(csc::UINT32 omniPage, int brdOffset, int gr, int startTestID)
{
    int numFail=0;
    bool         pass=true;
	csc::UINT32  channelIndex;
	csc::UINT32  lastChannel(0);
	csc::UINT32  tgHstRam = 0;
	int testID = startTestID;
	//int testID = m_DCInterface->m_dlog->getTestID();

	if ((n_board_chnl <= 48)  && (omniPage == dpin96::Page_Omni_1))  {
		return(0);
	}

	channelIndex = brdOffset * 96;
	switch (omniPage)  {
	case dpin96::Page_Omni_0:
		channelIndex += 0;
		if (n_board_chnl < 48)  {
			// special case needed for DSIM
			lastChannel = channelIndex + n_board_chnl;
		}
		else  {
			lastChannel = channelIndex + 48;
		}
		break;
	case dpin96::Page_Omni_1:
		channelIndex += 48;
		if (n_board_chnl < 96)  {
			// special case needed for DSIM
			lastChannel = channelIndex + n_board_chnl;
		}
		else  {
			lastChannel = channelIndex + 48;
		}
		break;
	default:
		cerr << "Unknown omni/page selected in displayFailSignature." << endl;
		break;
	}

	unsigned int section = pDPIN96->convertPageToSection(omniPage);

    unsigned int end_addr = pRT->w_K2read(section, R_PG_HST_ADD);

    for (unsigned int chan = channelIndex; chan<lastChannel ; chan++)
    {
        if(end_addr)
        {
            pass = true;
            int ObserHi = 1;
            int ObserLo = 0;
    		pRT->w_rt_vp_set_vp(chan);
    		for (unsigned int i=0; i<end_addr; i++)
            {
    			tgHstRam  = pRT->w_K2readOffset(section, R_TG_HST_RAM, i);

    			/*if (tgHstRam & ((gr&0x1) ? 0x10010 : 0x400400))
                {
    				pass &= false;
    				numFail++;
    			}*/

                ObserHi &= !(tgHstRam & ((gr&0x1) ? 0x00010 : 0x000400));
                ObserLo |= !!(tgHstRam & ((gr&0x1) ? 0x10000 : 0x400000));


				char buff[256] = "";
				sprintf(buff,"ObserHi(Exp. 1) %d, ObserLo(Exp. 0) %d",ObserHi,ObserLo);

				pass = m_DCInterface->m_dlog->DLog(
					-10,
					buff,
					tgHstRam & ((gr&0x1) ? 0x10010 : 0x400400) != 0,
					true,
					true,
					U_INT,
					"",
					DiagSupportLib::GetSlotNumber(),
					chan);

				if(!pass){
					numFail++;
				}

/*                int ret = m_DCInterface->ReportMsrmntResult((pass == true) ? keTR_PASSED : keTR_FAILED);
    			if (ret == keCMD_REPEAT_MEASUREMENT) {
    				// A meaningful 'repeat' feature would require running the
    				// PG burst again, which is rather complicated.
    				m_DCInterface->m_dlog->DLogTestMessage(1, "Repeat Measurement is not possible in this diag.\n");

    				continue;
    			}
    			else if (ret == keCMD_STOP || ret == keCMD_MAX_FAIL) {
                    throw keTR_ABORTED;
    			}
*/
				bool reset_pushed = DiagSupportLib::DiagUserReset();   // see 5.1.2
				if (reset_pushed)
				{
					string str ( DiagSupportLib::GetExternalName() );   // base class member func
					str += " Interrupted by User\n";
					m_DCInterface->m_dlog->DLogTestMessage(1,  str.c_str());
					///<SPR_128061> In the original source (see above) "throw" statement is used
					return keTR_ABORTED;
					///</SPR_128061>
				}
    		}
            pRT->w_rt_vp_set_vp(RT_VP_NULL);

            /*sout << buff ;
            sout << setw(14) <<"Expect 1";
            sout << setw(11) <<"Observed "<< ObserHi;
            sout << setw(14) <<"Expect 0";
            sout << setw(11) <<"Observed "<< ObserLo;
            sout << setw(8)  << (pass ?  "    PASS " : "   *FAIL*");
            sout << endl;
            m_DCInterface->LogMessage(1,sout);
			sout.str("");*/

        }
        else
        {

			pass = m_DCInterface->m_dlog->DLog(
				-10,
				"ObserHi(Exp. 1) 1, ObserLo(Exp. 0) 0",
				true,
				true,
				true,
				U_INT,
				"",
				DiagSupportLib::GetSlotNumber(),
				chan);

			if(!pass){
				numFail++;
			}
            /*sout << buff ;
            sout << setw(14) <<"Expect 1";
            sout << setw(12) <<"Observed 1";
            sout << setw(14) <<"Expect 0";
            sout << setw(12) <<"Observed 0";
            sout << setw(8)  << "PASS";
            sout << endl;
            m_DCInterface->LogMessage(1,sout);
			sout.str("");*/
        }
	}
	return(numFail);
}



void CSCACDiag::setup_deep_capture(csc::UINT32 pageData,
      csc::UINT32 addr, csc::UINT32 count)
{
   if (getFirmwareLevel() == keDpin96_VMC)  {

      // CGEN reset
      pDPIN96->writePageDPIN96Reg(pageData, A_VMC_CGEN_CSR, 0x8000);
      // set mode 2:  capture all vectors between FC_start and FC_end
      pDPIN96->writePageDPIN96Reg(pageData, A_VMC_CGEN_CSR, 0x0082);

      // Set capture load ptr to 0 (start of capture ram).
      pDPIN96->writePageDPIN96Reg(pageData, A_VMC_CSC_PTR, 0x0000);

      // Tag first vector with DC_start (D67, word 2 in the cache line).
      // DC = data capture, FC = fail capture.
      // set auto-fetch & flush
      pDPIN96->writePageDPIN96Reg(pageData, A_VMC_VLC_CSR, 0x0083);
      // set vector start addr
      pDPIN96->writePageDPIN96Reg(pageData, A_VMC_VLD_PTR, 0);
      check_VLD_busy(pageData);

      for (unsigned int i=2; i<3; i++)  {
         unsigned int data ;
         switch (getFirmwareLevel())  {
         case keDpin96_Rev_C:
            data = test_pattern2_rev_c[(i%NUM_WORDS_PER_VECT)];
            break;
         case keDpin96_VMC:
            data = test_pattern2_vmc[(i%NUM_WORDS_PER_VECT)];
            break;
         default:
            break;
         }
         unsigned int vlcAddr = VLC_CACHE_ADDR + (((i%NUM_WORDS_PER_VECT)) * VMC_CACHE_INCREMENT);
         data = data | 0x0008;//0x0028;   // (D67, DC_start)
         pDPIN96->writePageDPIN96Reg(pageData, vlcAddr, data);
      }
      // Flush once after last write.  Auto-flush applies when incrementing, not
      // when changing the VLD_PTR.
      pDPIN96->writePageDPIN96Reg(pageData, A_VMC_VLC_CSR, 0x200);

      // Tag last vector with DC_end (D70).
      // set vector start addr
      pDPIN96->writePageDPIN96Reg(pageData, A_VMC_VLD_PTR, (addr+count));
      check_VLD_busy(pageData);

      for (unsigned int i=2; i<3; i++)  {
         unsigned int data ;
         switch (getFirmwareLevel())  {
         case keDpin96_Rev_C:
            data = test_pattern2_rev_c[(i%NUM_WORDS_PER_VECT)];
            break;
         case keDpin96_VMC:
            data = test_pattern2_vmc[(i%NUM_WORDS_PER_VECT)];
            break;
         default:
            break;
         }
         unsigned int vlcAddr = VLC_CACHE_ADDR + (((i%NUM_WORDS_PER_VECT)) * VMC_CACHE_INCREMENT);
         data = data | 0x0010;//0x0050;   // (D68, FC_end)
         pDPIN96->writePageDPIN96Reg(pageData, vlcAddr, data);
      }

      // Flush once after last write.
      pDPIN96->writePageDPIN96Reg(pageData, A_VMC_VLC_CSR, 0x200);
   }

}

