/**
 *  Copyright(C) Credence Systems Corporation 2004
 *  All rights reserved.
 *  
 *  DPIN96MiscServicesRT - low level RT library methods.
 *
 *  @author Gary L. Schaps
 *  @version 29Nov04
 *
 *  **********************************************************************
 *   Revision History
 *
 *   Date       Revision	Author		Description
 *   --------------------------------------------------------------------
 *   8/11/04	0.1		gschaps		created	
 *
 *  **********************************************************************
 */
//##ModelId=418ACA3A03D9
#include <CSCRT_DPIN96MiscServicesRT.h>
#include "system/include/CSCGenericException.h"
#include <cmath>
#include "CDPIN96RegDef.h"

unsigned int DPIN96MiscServicesRT::g_rwi_chnls_active=0;
//##ModelId=418ACA3B000F
//32_to_64_porting
unsigned int DPIN96MiscServicesRT::g_hist_stop_cyc_cnt=0;

int  DPIN96MiscServicesRT::m_iNChnl=0;
int  DPIN96MiscServicesRT::m_iNUtchnl=0;
int  DPIN96MiscServicesRT::m_iNOmni=0;
int  DPIN96MiscServicesRT::m_iNEmu=0;
int  DPIN96MiscServicesRT::m_iNBoardChnl=0;
int  DPIN96MiscServicesRT::m_iNBoardUtchnl=0;
int  DPIN96MiscServicesRT::m_iNPschnl=0;
int  DPIN96MiscServicesRT::m_iNElcchnl=0;
int  DPIN96MiscServicesRT::m_iNBoards=0;
bool DPIN96MiscServicesRT::m_bTesterMapped=false;


DPIN96MiscServicesRT::ConvTbl convTbl[] = 
{
/***********************************************************
 *    type            rLsb     offset    fLsb       foffset*
 **********************************************************/
  {BIT32 | TWO_COMP, 19.53125, 0.0,    19.53125e-12, 0.0}, /* 0:  RT_CONV_TG_TSET        = 19.53125pS */
  {BIT32 | TWO_COMP, 19.53125, 0.0,    19.53125e-12, 0.0}, /* 1:  RT_CONV_TG_PER         = 19.53125pS */
  {BIT32 | TWO_COMP, 19.53125, 0.0,    19.53125e-12, 0.0}, /* 2:  RT_CONV_TG_CAL         = 19.53125pS */
  {BIT16 | OFF_BINY, 183.1055, 2.0e+6, 183.1055e-6,  2.0}, /* 3:  RT_CONV_PE_VIH         = 183.1055uV */
  {BIT16 | OFF_BINY, 183.1055, 2.0e+6, 183.1055e-6,  2.0}, /* 4:  RT_CONV_PE_VIL         = 183.1055uV */
  {BIT16 | OFF_BINY, 183.1055, 2.0e+6, 183.1055e-6,  2.0}, /* 5:  RT_CONV_PE_VOH         = 183.1055uV */
  {BIT16 | OFF_BINY, 183.1055, 2.0e+6, 183.1055e-6,  2.0}, /* 6:  RT_CONV_PE_VOL         = 183.1055uV */
  {BIT16 | OFF_BINY, 183.1055, 2.0e+6, 183.1055e-6,  2.0}, /* 7:  RT_CONV_PE_IOH         = 183.1055uV */
  {BIT16 | OFF_BINY, 183.1055, 2.0e+6, 183.1055e-6,  2.0}, /* 8:  RT_CONV_PE_IOL         = 183.1055uV */
  {BIT16 | OFF_BINY, 183.1055, 2.0e+6, 183.1055e-6,  2.0}, /* 9:  RT_CONV_PE_VTH         = 183.1055uV */
  {BIT16 | OFF_BINY, 366.2109, 4.0e+6, 366.2109e-6,  4.0}, /* 10: RT_CONV_PE_VHH         = 366.2109uV */
  {BIT16 | OFF_BINY, 305.176,  5.0e+6, 305.176e-6,   5.0}, /* 11: RT_CONV_PMU_FV         = 305uV      */
  {BIT16 | TWO_COMP, 305.176,  5.0e+6, 305.176e-6,   5.0}, /* 12: RT_CONV_PMU_MV         = 305uV      */
  {BIT16 | OFF_BINY, 152.588,  0.0,    152.588e-6,   0.0}, /* 13: RT_CONV_PMU_FFV        = 153uV      */
  {BIT16 | OFF_BINY, 0.076295, 0.0,    76.295e-12,   0.0}, /* 14: RT_CONV_PMU_FI_2D5UA   = 0.076295nA */
  {BIT16 | OFF_BINY, 0.76295,  0.0,    762.95e-12,   0.0}, /* 15: RT_CONV_PMU_FI_25UA    = 0.76295nA  */
  {BIT16 | OFF_BINY, 7.6295,   0.0,    7.6295e-9,    0.0}, /* 16: RT_CONV_PMU_FI_250UA   = 7.6295nA   */
  {BIT16 | OFF_BINY, 76.295,   0.0,    76.295e-9,    0.0}, /* 17: RT_CONV_PMU_FI_2D5MA   = 76.295nA   */
  {BIT16 | OFF_BINY, 762.95,   0.0,    762.95e-9,    0.0}, /* 18: RT_CONV_PMU_FI_25MA    = 762.95nA   */
  {BIT16 | TWO_COMP, 0.076295, 0.0,    76.295e-12,   0.0}, /* 19: RT_CONV_PMU_MI_2D5UA   = 0.076295nA */
  {BIT16 | TWO_COMP, 0.76295,  0.0,    762.95e-12,   0.0}, /* 20: RT_CONV_PMU_MI_25UA    = 0.76295nA  */
  {BIT16 | TWO_COMP, 7.6295,   0.0,    7.6295e-9,    0.0}, /* 21: RT_CONV_PMU_MI_250UA   = 7.6295nA   */
  {BIT16 | TWO_COMP, 76.295,   0.0,    76.295e-9,    0.0}, /* 22: RT_CONV_PMU_MI_2D5MA   = 76.295nA   */
  {BIT16 | TWO_COMP, 762.95,   0.0,    762.95e-9,    0.0}, /* 23: RT_CONV_PMU_MI_25MA    = 762.95nA   */
  {BIT16 | TWO_COMP, 152.588,  0.0,    152.588e-6,   0.0}, /* 24: RT_CONV_ADC_X1         = 153uV      */
  {BIT16 | TWO_COMP, 15.2588,  0.0,    15.2588e-6,   0.0}, /* 25: RT_CONV_ADC_X10        = 15.3uV     */
  {BIT16 | TWO_COMP, 305.176,  5.0e+6, 305.176e-6,   5.0}, /* 26: RT_CONV_PMU_VLIM       = 305uV      */
  {BIT16 | TWO_COMP, 0.076295, 0.0,    76.295e-12,   0.0}, /* 27: RT_CONV_PMU_ILIM_2D5UA = 0.076295nA */
  {BIT16 | TWO_COMP, 0.76295,  0.0,    762.95e-12,   0.0}, /* 28: RT_CONV_PMU_ILIM_25UA  = 0.76295nA  */
  {BIT16 | TWO_COMP, 7.6295,   0.0,    7.6295e-9,    0.0}, /* 29: RT_CONV_PMU_ILIM_250UA = 7.6295nA   */
  {BIT16 | TWO_COMP, 76.295,   0.0,    76.295e-9,    0.0}, /* 30: RT_CONV_PMU_ILIM_2D5MA = 76.295nA   */
  {BIT16 | TWO_COMP, 762.95,   0.0,    762.95e-9,    0.0}, /* 31: RT_CONV_PMU_ILIM_25MA  = 762.95nA   */
  {BIT16 | OFF_BINY, 183.1055, 2.0e+6, 183.1055e-6,  2.0}, /* 32: RT_CONV_VCC_VOLT       = 183.1055uV */
  {BIT16 | OFF_BINY, 366.2109, 4.0e+6, 366.2109e-6,  4.0}, /* 33: RT_CONV_VPP_VOLT       = 366.2109uV */
  {BIT16 | OFF_BINY, 18310.55, 2.0e+8, 18310.55e-9,  0.2}, /* 34: RT_CONV_VCC_ILIMIT     = 18310.55nA */
  {BIT16 | OFF_BINY, 1831.055, 2.0e+7, 1831.055e-9, 0.02}, /* 35: RT_CONV_VPP_ILIMIT     = 1831.055nA */
  /*the following factor is adjusted for the 100 mA DPS*/
  {BIT16 | OFF_BINY, 36621.09, 4.0e+8, 36621.09e-9,  0.4}, /* 36:  RT_CONV_VCC_ICOMP   = 36621.09nA   */
  /*the following factor is adjusted for the 100 mA DPS*/
  {BIT16 | OFF_BINY, 3662.109, 4.0e+7, 3662.109e-9, 0.04}, /* 37:  RT_CONV_VPP_ICOMP   = 3662.109nA   */
  {BIT16 | OFF_BINY, 183.1055, 2.0e+6, 183.1055e-6,  2.0}, /* 38:  RT_CONV_CLAMP_VOLT  = 183.1055uV   */
  {BIT16 | OFF_BINY, 36621.09, 4.0e+8, 36621.09e-9,  0.4}, /* 39:  RT_CONV_CLAMP_ALRM  = 36621.09nA   */
  {BIT16 | TWO_COMP, 15258.8,  0.0,    15.2588e-6,   0.0}, /* 40:  RT_CONV_VCC_MON = 15258.8nA        */
  /*the following factor is adjusted for the 100 mA DPS*/
  {BIT16 | TWO_COMP, 1525.88,  0.0,    1.52588e-6,   0.0}, /* 41:  RT_CONV_VPP_MON = 1525.88nA        */
  {BIT16 | TWO_COMP, 15258.8,  0.0,    15.2588e-6,   0.0}, /* 42:  RT_CONV_CLAMP_MON = 15258.8nA      */
  {BIT32 | TWO_COMP, 10000.0,  0.0,    10.0e-9,      0.0}, /* 43:  RT_CONV_TIMER = 10ns (10000ps)     */
  {BIT32 | TWO_COMP, 0.002328, 0.0,    2.32831e-9,   0.0}, /* 43:  RT_CONV_ADC_HIRES     = 2.328 nV   */
};

//##ModelId=41DDCAAB0351
DPIN96MiscServicesRT::DPIN96MiscServicesRT()
{
  //int m_iNChnl=0;
    //int m_iNUtchnl=0;
    //int m_iNOmni=0;
    //int m_iNEmu=0;
    //int m_iNBoardChnl=0;
    //int m_iNBoardUtchnl=0;
    //int m_iNPschnl=0;
    //int m_iNElcchnl=0;
    //int m_iNBoards=0;
    //bool m_bTesterMapped=false;
}

//##ModelId=41DDCAAB0365
DPIN96MiscServicesRT::~DPIN96MiscServicesRT()
{
}

//##ModelId=418ACA3B0019
STATUS
DPIN96MiscServicesRT::conv_int_to_kalos(RtConvKey key, int val, unsigned int *data)// 32_to_64_porting
{
    double fval ;
    int counts;

    ASSERT(data);

    switch ( key ) {
        default:
            counts = (int) floor /* Offset binary */
            (0x8000 + 0.5 + ((REAL)val - convTbl[key].offset) / convTbl[key].rLsb);

            if (counts & 0xffff0000)        /* eliminate rollover */
                counts = counts > 0 ? 0xffff : 0;

            /*   All the levels and PMU force DAC take offset binary value.
                 Everything else wants twos complement. */
            if (!(convTbl[key].type & OFF_BINY))
                counts ^= 0x8000;
            *data = (unsigned int) counts;
            break;

        case RT_CONV_TG_TSET : /* actual lsb is 19.53125ps */
        case RT_CONV_TG_PER :
        case RT_CONV_TG_CAL :
            fval = (double) val ;
            fval /= (RtActivePeriod::Instance()->getActivePeriodLSB() * 1e12) ;
            *data = (int)(fval + .5) ;
            break;
    }
    return OK;
}


//##ModelId=418ACA3B002D
STATUS
DPIN96MiscServicesRT::conv_kalos_to_int(RtConvKey key, unsigned int data, int *val) 
{
    double fval ;
    REAL lsb, realval;
    lsb = convTbl[key].rLsb;

    ASSERT(val);

     switch ( key ) {
        default:
          if (convTbl[key].type == BIT16_OFF_BINY) {
                data = (unsigned short) data ^ 0x8000;
                realval = (short) data * lsb;
                }
          else if (convTbl[key].type == BIT16_TWO_COMP)
                realval = (short) data * lsb;
          else
                realval = data * lsb;

          if (convTbl[key].offset != 0.0)
                realval += convTbl[key].offset;

          /* redirect the -61uV value to 0V (hardware value 0x5555) to let the
            ShowBiz level view to display 0V. This problem is caused by 0V DOES
                NOT corresponding to any hardware values in K2 level systems (-61uV
                is the cloest one). Right now this change will be only in this 
                conversion function: rt_conv_kalos_to_int()  */
          
          *val=(fabs(realval)<(lsb*0.5))? 0 : (INT) realval;
          break;
        case RT_CONV_TG_TSET :
        case RT_CONV_TG_PER :
        case RT_CONV_TG_CAL :
                fval = data * RtActivePeriod::Instance()->getActivePeriodLSB() * 1e12 + .5 ;
                *val = (int)(fval) ;
                break;
    }
    return OK;
}

//##ModelId=418ACA3B0041
bool 
DPIN96MiscServicesRT::is_valid_ram_offsets(unsigned int startaddr, unsigned int endaddr, unsigned int size, const char *funcName) 
{
    if (endaddr >= size) {
      CSCWarningOutOfRangeException e;
      e.setFormattedMessage(e.getFormat(),
                            "RAM offset",
                            0,
                            size);
      CSCOutputImpl *msg = CSCOutputImpl::getInstance();
      msg->output(csc::Warning_T, e.getMessage().c_str());
      return (false);
    }
    if (startaddr > endaddr) {
      CSCWarningOutOfRangeException e;
      e.setFormattedMessage(e.getFormat(),
                            "RAM Ending address given",
                            0,
                            endaddr);
      CSCOutputImpl *msg = CSCOutputImpl::getInstance();
      msg->output(csc::Warning_T, e.getMessage().c_str());
      return (false);
    }
    return (true);
}

//##ModelId=418ACA3B0055
bool
DPIN96MiscServicesRT::is_valid_vplist(bool isSetFunc, const unsigned int *vplist, const char *funcName)
{
    unsigned int i;

    if (vplist == 0)
        return (false);

    if (vplist[0] == 0) {
        CSCWarningOutOfRangeException e;
        e.setFormattedMessage(e.getFormat(),
                              "VP List",
                              1,
                              dpin96::IC_VPM_GRP_MAX);
        CSCOutputImpl *msg = CSCOutputImpl::getInstance();
        msg->output(csc::Warning_T, e.getMessage().c_str());
        return (false);
    }

    if (isSetFunc)
    {
        // Verify all elements are valid virtual pins
        for (i = 1; i <= vplist[0]; i++)
            if (!is_valid_list_elem(vplist, "vplist", i, S_VPRAM-1, funcName))
                return (false);
    }else{
        // Verify all elements are valid channels
        for (i = 1; i <= vplist[0]; i++)
            if (!is_valid_chnl(vplist[i], "vplist", funcName))
                return (false);
    }
    return (true);
}

//##ModelId=418ACA3B0069
bool
DPIN96MiscServicesRT::is_null_pointer(const unsigned int *ptr, const char *ptrName, const char *funcName) 
{
    if (ptr == NULL) {
        return (true);
    }
    return (false);
}

//##ModelId=418ACA3B007E
bool
DPIN96MiscServicesRT::is_valid_resource(bool isSetFunc, unsigned int rsrc, 
     const char *rsrcName, unsigned int maxRsrcVal, const char *funcName) 
{
    unsigned int nth;
    bool valid = false;

    if (isSetFunc)
        valid = (rsrc > 0) && (rsrc <= maxRsrcVal);
    else {
        for (nth = 1; (nth <= maxRsrcVal) && (nth != 0); nth <<= 1)
            valid |= (rsrc == nth);
    }

    if (!valid) {
        return false;
    }
    return true;
}

//##ModelId=418ACA3B009C
bool
DPIN96MiscServicesRT::is_valid_value(unsigned int val, unsigned int maxVal, const char *valName, const char *funcName) 
{
    if (val > maxVal) {
        return (false);
    }
    return (true);
}

//##ModelId=418ACA3B00B0
bool
DPIN96MiscServicesRT::is_valid_list_elem(const unsigned int *list, const char *listName, 
    unsigned int n, unsigned int maxVal, const char *funcName)
{
    if (list[n] > maxVal) {

        char tempBuff[128];
        sprintf(tempBuff, "%s[%d]", listName, (int)n);
        std::string errString = tempBuff;
        CSCWarningOutOfRangeException e;
        e.setFormattedMessage(e.getFormat(),
                              errString.c_str(),
                              0,
                              maxVal);
        CSCOutputImpl *msg = CSCOutputImpl::getInstance();
        msg->output(csc::Warning_T, e.getMessage().c_str());

        return (false);
    }
    return (true);
}

//##ModelId=418ACA3B00CE
bool
DPIN96MiscServicesRT::is_valid_chnl(unsigned int val, const char *listName, const char *funcName)
{
  unsigned int min, max;  // for warning displaying
  if ((signed int)val<m_iNChnl || (val>=RT_VP_UTIL_0 && ((signed int)val<RT_VP_UTIL_0 + m_iNUtchnl)))
    return true;
  
  CSCWarningOutOfRangeException e;
  if(val>=RT_VP_UTIL_0){
    min = RT_VP_UTIL_0;
    max = RT_VP_UTIL_0 + m_iNUtchnl;
  }else{
    min = 0;
    max = m_iNChnl;
  }
  e.setFormattedMessage(e.getFormat(),
                        "Channel number",
                        min,
                        max);
  CSCOutputImpl *msg = CSCOutputImpl::getInstance();
  msg->output(csc::Warning_T, e.getMessage().c_str());
  return false;
}

//##ModelId=418ACA3B00E2
unsigned int
DPIN96MiscServicesRT::get_omni_section(unsigned int channel)
{
    if ((int)channel<m_iNChnl)
        /* Lisa: 7/15/2004 */
        return OMNI0 + ((OMNI0 + channel/N_OMNI_CHNL) % N_OMNI);

    if (channel>=RT_VP_UTIL_0 && (int)channel< RT_VP_UTIL_0+m_iNUtchnl)
        /* Lisa: 7/15/2004 */
        return OMNI0 + ((OMNI0 + (channel-RT_VP_UTIL_0)/N_OMNI_UTCHNL) % N_OMNI);
    ASSERT(FALSE);
    return OMNI0;
}

//##ModelId=418ACA3B00E4
unsigned int
DPIN96MiscServicesRT::SetupPageSel(unsigned int section){

    unsigned int result = 0;

    switch (section) {
        case OMNI0:                      //  Omni Zero
	    break;
        case OMNI1:                      //  Omni One
	    result |= 0x1;
	    break;
	case MCFPGA0:                    //  VMEMC Zero
	    result |= 0x2<<2;
	    break;
	case MCFPGA1:                    //  VMEMC One
	    result |= 0x2<<2 | 0x1;
	    break;
	case IC0:                        //  IC Zero 
	    result |= 0x1<<2;
	    break;
	case OMNI:                       //  Omni ALL
	    result |= 0x3;
	    break;
	case MCFPGA:                     //  VMEMC ALL
	    result |= 0x2<<2 | 0x3;
	    break;
	case IC:                         //  IC ALL
	    result |= 0x1<<2 | 0x3;
	    break;
	case ASICS:                      //  ALL ASICS
	    result |= 0x7<<2 | 0x3;
	    break;
        // For BI, there is no need to write any value to the page register.
        // Thus we assign a dummy value 0x4<<2 (0x10) here for BI.
	case BI:  
	    result |= 0x4<<2;
	    break;
	default:
            CSCErrorInvalidParam e("DPIN96MiscServicesRT::SetupPageSel() - invalid section.");
            e.setFormattedMessage(e.getFormat(), " invalid section.");
            THROW_FORMAT(e);
    }
    return result;
}

//##ModelId=418ACA3B00ED
bool
DPIN96MiscServicesRT::is_valid_omni(bool isSetFunc, unsigned int omni, const char* funcname)
{
    bool valid;

    if (isSetFunc)
        valid = ((omni >= OMNI0) && ((signed int)omni <= OMNI_MAX)) || (omni == OMNI);
    else
        valid = (omni >= OMNI0) && ((signed int)omni <= OMNI_MAX);

    if (!valid) {
        CSCErrorInvalidParam e("DPIN96MiscServicesRT::is_valid_omni() - invalid omni.");
        e.setFormattedMessage(e.getFormat(), " invalid omni.");
        THROW_FORMAT(e);
    }
    return (TRUE);
}

//##ModelId=4191649B0204
void
DPIN96MiscServicesRT::setNumberOfChannels(int nChannels)
{
    m_iNChnl = nChannels;
}

//##ModelId=4191649B0236
void
DPIN96MiscServicesRT::setNumberOfUtilityChannels(int nChannels)
{
    m_iNUtchnl = nChannels;
}

//##ModelId=4191649B0272
void
DPIN96MiscServicesRT::setNumberOfOmni(int nOmni)
{
    m_iNOmni = nOmni;
}

//##ModelId=4191649B02A4
void
DPIN96MiscServicesRT::setNumberOfEmu(int nEmu)
{
    m_iNEmu = nEmu;
}

//##ModelId=4191649B02D6
void
DPIN96MiscServicesRT::setNumberOfBoardChannels(int nChannels)
{
    m_iNBoardChnl = nChannels;
}

//##ModelId=4191649B0312
void
DPIN96MiscServicesRT::setNumberOfBoardUtilityChannels(int nChannels)
{
    m_iNBoardUtchnl = nChannels;
}

//##ModelId=4191649B0344
void
DPIN96MiscServicesRT::setNumberOfPSChannels(int nChannels)
{
    m_iNPschnl = nChannels;
}

//##ModelId=4191649B0380
void
DPIN96MiscServicesRT::setNumberOfElcChannels(int nChannels)
{
    m_iNElcchnl = nChannels;
}

//##ModelId=4191649B03B3
void
DPIN96MiscServicesRT::setNumberOfBoards(int nBoards)
{
    m_iNBoards = nBoards;
}


//##ModelId=4191649C00BB
void
DPIN96MiscServicesRT::setTesterMapped(bool state)
{
    m_bTesterMapped = state;
}


