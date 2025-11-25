/**
 *  Copyright(C) Credence Systems Corporation 2004
 *  All rights reserved.
 *  
 *  CSCRT_DPIN96HistoryRamRT - low level RT library functions.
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
#ifndef CSCRT_DPIN96HISTORYRAM_RT_H
#define CSCRT_DPIN96HISTORYRAM_RT_H

#include "CSCRT_DPIN96VirtualPinmapRT.h"

class DPIN96ReaderWriterRT;

//##ModelId=418ACA380340
class DPIN96HistoryRamRT : public DPIN96MiscServicesRT {

    public:

    // methods
    //##ModelId=418ACA3A02CB
   DPIN96HistoryRamRT(DPIN96ReaderWriterRT* pReaderWriter, DPIN96VirtualPinmapRT* pVPRT); 
   //##ModelId=418ACA3A02DF
    ~DPIN96HistoryRamRT();

   //##ModelId=418ACA3A02E0
    STATUS hist_get_tg(unsigned int *vplist, unsigned int startaddr, unsigned int endaddr,
        unsigned int *datalist, DPIN96VirtualPinmapRT* pVPRT); 
   //##ModelId=418ACA3A02F3
    STATUS hist_get_pg(unsigned int omni, unsigned int histPg, unsigned int startaddr, unsigned int endaddr,
        unsigned int *datalist);
   //##ModelId=418ACA3A0309
    STATUS hist_clear(unsigned int omni);
   //##ModelId=418ACA3A0312
    STATUS hist_set_arm_first_cyc(unsigned int omni, bool first_cyc);
   //##ModelId=418ACA3A031C
    STATUS hist_set_trig_first_cyc(unsigned int omni, bool first_cyc);
   //##ModelId=418ACA3A0326
    STATUS hist_set_cyc_ctr(unsigned int omni, unsigned int cyc_cnt);
   //##ModelId=418ACA3A032F
    void   tg_clr_tg_hist_ram();
    STATUS hist_set_arm_en(unsigned int omni, unsigned int arm, unsigned int arm_en);


    STATUS hist_set_arm_val(unsigned int omni, unsigned int arm,unsigned long long *arm_val);


    STATUS hist_set_trig_en(unsigned int omni, unsigned int trig, unsigned int trig_en);


    STATUS hist_set_trig_val(unsigned int omni, unsigned int trig, unsigned long long *trig_val);


    private:

   //##ModelId=418ACA3A02AE
    DPIN96ReaderWriterRT*   m_pReaderWriter;
   //##ModelId=418ACA3A02C2
    DPIN96VirtualPinmapRT*  m_pVPRT;
};
#endif
