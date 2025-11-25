/**
 *  Copyright(C) Credence Systems Corporation 2004
 *  All rights reserved.
 *  
 *  DPIN9VirtualPinmapRT - virtual pinmap RT library functions.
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
//##ModelId=418ACA3A01BD
#ifndef CSCRT_DPIN96VIRTUALPINMAP_RT_H
#define CSCRT_DPIN96VIRTUALPINMAP_RT_H

#include "CSCRT_DPIN96ReaderWriterRT.h"

#define RT_VP_RAM0_WDTH  24

class DPIN96VirtualPinmapRT : public DPIN96MiscServicesRT{

    public:

    // methods
    //##ModelId=418ACA3E03E0
   DPIN96VirtualPinmapRT(DPIN96ReaderWriterRT* pReaderWriter); 
   //##ModelId=418ACA3F000B
    ~DPIN96VirtualPinmapRT();

   //##ModelId=418ACA3F0015
    STATUS vp_set_vp(unsigned int vp);
   //##ModelId=418ACA3F0017
    STATUS pg_set_null_vp();
   //##ModelId=418ACA3F001F
    bool   is_valid_set_vp_map(unsigned int vp, unsigned int *pinlist, const char *funcName);
   //##ModelId=418ACA3F0033
    STATUS vp_set_vp_map(unsigned int vp, unsigned int *pinlist);
   //##ModelId=418ACA3F003D
    void   set_omni_vp_map(unsigned int vp, unsigned int *pinlist);
   //##ModelId=418ACA3F0048
    STATUS vp_init(unsigned int board_offset);
   //##ModelId=418ACA3F0052
    STATUS vp_clear(unsigned int first_vp, unsigned int last_vp);

    // members
   //##ModelId=418ACA3E03CC
    DPIN96ReaderWriterRT* m_pReaderWriter;

   //##ModelId=4191649D0030
    int m_in_chnl;
};
#endif
