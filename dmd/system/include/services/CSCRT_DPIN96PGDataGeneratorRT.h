/**
 *  Copyright(C) Credence Systems Corporation 2006
 *  All rights reserved.
 *  
 *  DPIN96PGDataGenerator- low level RT library functions.
 *
 *  @author Charles Ko
 *  @version 
 *
 *  **********************************************************************
 *   Revision History
 *
 *   Date       Revision	Author		Description
 *   --------------------------------------------------------------------
 *   5/8/2006	0.1		    cko		    created	
 *
 *  **********************************************************************
 */
#ifndef CSCRT_DPIN96_PG_DATA_GENERATOR_H
#define CSCRT_DPIN96_PG_DATA_GENERATOR_H
#include "CSCBasicTypes.h"
#include "CSCRT_DPIN96ReaderWriterRT.h"
#include "CSCAPGDataGenInMuxBase.h"
#include "CSCAPGDataGenRamBase.h"

#include <iostream>

class DPIN96PGDataGeneratorRT : public DPIN96MiscServicesRT {

public:                 

    DPIN96PGDataGeneratorRT(DPIN96ReaderWriterRT* pReaderWriter );

    ~DPIN96PGDataGeneratorRT();

    STATUS loadAPGDataGenInMuxes( CSCAPGDataGenInMuxGroupBase &apgInMuxGroupBase );


    STATUS loadAPGDataSetRAM( CSCAPGDataGenRamBlockBase &apgGenRamBlockBase );

    STATUS set_DG_inJ_mux(csc::UINT32 omni_id, 
                          csc::UINT32 dg_id, 
                          csc::UINT *bitlist, 
                          csc::UINT *datalist);



    STATUS set_DG_inK_mux(csc::UINT32 omni_id, 
                          csc::UINT32 dg_id, 
                          csc::UINT *bitlist, 
                          csc::UINT *datalist);


    STATUS set_DG_incoinX_mux( csc::UINT32 omni_id, 
                               csc::UINT32 dg_id, 
                               csc::UINT *bitlist, 
                               csc::UINT *datalist);


    STATUS set_DG_incoinY_mux( csc::UINT32 omni_id, 
                               csc::UINT32 dg_id, 
                               csc::UINT *bitlist, 
                               csc::UINT *datalist);


    STATUS set_dg_mixA_mux(csc::UINT32 omni_id, 
                           csc::UINT32 dg_id, 
                           csc::UINT32 data);


    STATUS rt_pg_set_dgram(unsigned int omni, 
                           unsigned int dg, 
                           unsigned int startaddr, 
                           unsigned int endaddr, 
                           unsigned int word, 
                           unsigned int *datalist);

    STATUS rt_pg_get_dgram(unsigned int omni, 
                           unsigned int dg, 
                           unsigned int startaddr, 
                           unsigned int endaddr, 
                           unsigned int word, 
                           unsigned int *datalist);

private:


    void rt_pg_set_dgram_oneDg(unsigned int omni,
                                 unsigned int src,
                                 unsigned int startaddr, 
                                 unsigned int endaddr, 
                                 unsigned int word, 
                                 unsigned int *datalist);

    void rt_pg_get_dgram_oneDg(unsigned int omni, 
                                 unsigned int src,
                                 unsigned int startaddr, 
                                 unsigned int endaddr, 
                                 unsigned int word, 
                                 unsigned int *datalist);


    // cpy constructor
    DPIN96PGDataGeneratorRT( DPIN96PGDataGeneratorRT & src);

    // assignment operator
    DPIN96PGDataGeneratorRT& operator = (DPIN96PGDataGeneratorRT & src);

    DPIN96ReaderWriterRT* m_pReaderWriter;

};
#endif
