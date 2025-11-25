/**
 *  Copyright(C) Credence Systems Corporation 2004
 *  All rights reserved.
 *  
 *  CSCRT_DPIN96MiscServicesRT - low level RT library functions.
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
//##ModelId=418ACA39005D
#ifndef DPIN96_MISCSERVICESRT_H
#define DPIN96_MISCSERVICESRT_H

#include <iostream>
#include <string>
//#include <dmd_addr.h>
#include "rt_common.h"
#include "OutputImpl.h"

#define N_VPINS 8192
#define S_VPRAM N_VPINS

/* analog sub-system having different of hardware encoding */
#define BIT8        (1<<0)      /* 8 bit wide entity      */
#define BIT16       (1<<1)      /* 16 bit wide entity     */
#define BIT32       (1<<2)      /* 32 bit wide entity     */
#define TWO_COMP    (1<<3)      /* two's compliment       */
#define OFF_BINY    (1<<4)      /* offset binary          */

/* composite type */
#define BIT16_TWO_COMP     (BIT16 | TWO_COMP)
#define BIT32_TWO_COMP     (BIT32 | TWO_COMP)
#define BIT16_OFF_BINY     (BIT16 | OFF_BINY)

#define N_A     0

class DPIN96MiscServicesRT {

    public:

   //##ModelId=418ACA3900C1
    typedef struct {
      int type;
      double rLsb;
      double offset;
      double fLsb;
      double foffset;
    } ConvTbl;

   //##ModelId=41DDCAAB0351
    DPIN96MiscServicesRT();
   //##ModelId=41DDCAAB0365
    ~DPIN96MiscServicesRT();
    // 32_to_64_porting
   //##ModelId=418ACA3B0019
    STATUS conv_int_to_kalos(RtConvKey key, int val, unsigned int *data);
    
   //##ModelId=418ACA3B002D
    STATUS conv_kalos_to_int(RtConvKey key, unsigned int data, int *val);

   //##ModelId=418ACA3B0041
    bool is_valid_ram_offsets(unsigned int startaddr, unsigned int endaddr,
        unsigned int size, const char *funcName);

   //##ModelId=418ACA3B0055
    bool is_valid_vplist(bool isSetFunc, const unsigned int *vplist,
        const char *funcName);  

   //##ModelId=418ACA3B0069
    bool is_null_pointer(const unsigned int *ptr, const char *ptrName,
        const char *funcName);
                       
   //##ModelId=418ACA3B007E
    bool is_valid_resource(bool isSetFunc, unsigned int rsrc, 
	const char *rsrcName, unsigned int maxRsrcVal, const char *funcName); 

   //##ModelId=418ACA3B009C
    bool is_valid_value(unsigned int val, unsigned int maxVal,
        const char *valName, const char *funcName);
			
   //##ModelId=418ACA3B00B0
    bool is_valid_list_elem(const unsigned int *list, const char *listName,  
        unsigned int n, unsigned int maxVal, const char *funcName);

   //##ModelId=418ACA3B00CE
    bool is_valid_chnl(unsigned int val, const char *listName, const char *funcName);

   //##ModelId=418ACA3B00E2
    unsigned int get_omni_section(unsigned int);

   //##ModelId=418ACA3B00E4
    unsigned int SetupPageSel(unsigned int section);

   //##ModelId=418ACA3B00ED
    bool is_valid_omni(bool isSetFunc, unsigned int omni, const char* funcname);

   //##ModelId=4191649B0204
    static void setNumberOfChannels(int nChannels);
   //##ModelId=4191649B0236
    static void setNumberOfUtilityChannels(int nChannels);
   //##ModelId=4191649B0272
    static void setNumberOfOmni(int nOmni);
   //##ModelId=4191649B02A4
    static void setNumberOfEmu(int nEmu);
   //##ModelId=4191649B02D6
    static void setNumberOfBoardChannels(int nChannels);
   //##ModelId=4191649B0312
    static void setNumberOfBoardUtilityChannels(int nChannels);
   //##ModelId=4191649B0344
    static void setNumberOfPSChannels(int nChannels);
   //##ModelId=4191649B0380
    static void setNumberOfElcChannels(int nChannels);
   //##ModelId=4191649B03B3
    static void setNumberOfBoards(int nBoards);


   //##ModelId=4191649C00BB
    void setTesterMapped(bool state);

   protected:
   //##ModelId=4191649A03BB
    static int m_iNChnl;
   //##ModelId=4191649B0069
    static int m_iNUtchnl;
   //##ModelId=4191649B0091
    static int m_iNOmni;
   //##ModelId=4191649B00B9
    static int m_iNEmu;
   //##ModelId=4191649B00E2
    static int m_iNBoardChnl;
   //##ModelId=4191649B010A
    static int m_iNBoardUtchnl;
   //##ModelId=4191649B013C
    static int m_iNPschnl;
   //##ModelId=4191649B0164
    static int m_iNElcchnl;
   //##ModelId=4191649B018C
    static int m_iNBoards;
   //##ModelId=4191649B01BE
    static bool m_bTesterMapped;

    //##ModelId=418ACA3A03C7
   ConvTbl convTbl[45];

    //##ModelId=418ACA390111
   enum RtVp {
      RT_VP_SYS_CH  = (S_OM_VP_RAM0-1),
      RT_VP_ALL_CH  = (RT_VP_SYS_CH-1),
      RT_VP_ODD_CH  = (RT_VP_ALL_CH-1),
      RT_VP_EVEN_CH = (RT_VP_ODD_CH-1),
      RT_VP_CD0     = (RT_VP_EVEN_CH-1),
      RT_VP_CD1     = (RT_VP_CD0-1),
      RT_VP_CD2     = (RT_VP_CD1-1),
      RT_VP_USER0	= (RT_VP_CD2-1),
      RT_VP_USER1	= (RT_VP_USER0-1),
      RT_VP_USER2	= (RT_VP_USER1-1),
      RT_VP_NULL    = (RT_VP_USER2-1), // null vpin (no chnls enabled) 
      //insert new definitions above this line and equate to the last below
      RT_VP_END_GLBL= RT_VP_NULL,
      RT_VP_UTIL_0	= N_CHNL,
      RT_VP_UTIL_1	= (RT_VP_UTIL_0+1),
      RT_VP_UTIL_2	= (RT_VP_UTIL_1+1),
      RT_VP_UTIL_3	= (RT_VP_UTIL_2+1),
      RT_VP_UTIL_4	= (RT_VP_UTIL_3+1),
      RT_VP_UTIL_5	= (RT_VP_UTIL_4+1),
      RT_VP_UTIL_6	= (RT_VP_UTIL_5+1),
      RT_VP_UTIL_7	= (RT_VP_UTIL_6+1),
      RT_VP_UTIL_8	= (RT_VP_UTIL_7+1),
      RT_VP_UTIL_9	= (RT_VP_UTIL_8+1),
      RT_VP_UTIL_10	= (RT_VP_UTIL_9+1),
      RT_VP_UTIL_11	= (RT_VP_UTIL_10+1),
      RT_VP_UTIL_12	= (RT_VP_UTIL_11+1),
      RT_VP_UTIL_13	= (RT_VP_UTIL_12+1),
      RT_VP_UTIL_14	= (RT_VP_UTIL_13+1),
      RT_VP_UTIL_15	= (RT_VP_UTIL_14+1),
      RT_VP_UTIL_16	= (RT_VP_UTIL_15+1),
      RT_VP_UTIL_17	= (RT_VP_UTIL_16+1),
      RT_VP_UTIL_18	= (RT_VP_UTIL_17+1),
      RT_VP_UTIL_19	= (RT_VP_UTIL_18+1),
      RT_VP_UTIL_20	= (RT_VP_UTIL_19+1),
      RT_VP_UTIL_21	= (RT_VP_UTIL_20+1),
      RT_VP_UTIL_22	= (RT_VP_UTIL_21+1),
      RT_VP_UTIL_23	= (RT_VP_UTIL_22+1),
      RT_VP_UTIL_24	= (RT_VP_UTIL_23+1),
      RT_VP_UTIL_25	= (RT_VP_UTIL_24+1),
      RT_VP_UTIL_26	= (RT_VP_UTIL_25+1),
      RT_VP_UTIL_27	= (RT_VP_UTIL_26+1),
      RT_VP_UTIL_28	= (RT_VP_UTIL_27+1),
      RT_VP_UTIL_29	= (RT_VP_UTIL_28+1),
      RT_VP_UTIL_30	= (RT_VP_UTIL_29+1),
      RT_VP_UTIL_31	= (RT_VP_UTIL_30+1),
      RT_VP_UTIL_ALL= (RT_VP_UTIL_31+1),
  
      // aliases 
      RT_VP_ADC   = RT_VP_UTIL_1,
      RT_VP_CAL   = RT_VP_UTIL_0,
      RT_VP_SYNC  = RT_VP_UTIL_0,
      RT_VP_VRLD  = RT_VP_UTIL_0,      // VRload VP 
    };

   //##ModelId=418ACA3A03D9
    static unsigned int g_rwi_chnls_active;
    //32_to_64_porting    
   //##ModelId=418ACA3B000F
    static unsigned int g_hist_stop_cyc_cnt;
};

#endif
