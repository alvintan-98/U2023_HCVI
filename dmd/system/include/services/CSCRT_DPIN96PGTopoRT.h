
/**
 *  Copyright(C) Credence Systems Corporation 2006
 *  All rights reserved.
 *  
 *  DPIN96PGScramRT- low level RT library functions.
 *
 *  @author Charles Ko
 *  @version 
 *
 *  **********************************************************************
 *   Revision History
 *
 *   Date       Revision	Author		Description
 *   --------------------------------------------------------------------
 *   5/15/2006	0.1		    cko		    created	
 *
 *  **********************************************************************
 */

#ifndef CSCRT_PG_TOPO_DPIN96_H
#define CSCRT_PG_TOPO_DPIN96_H


#include "CSCRT_DPIN96ReaderWriterRT.h"
#include "CSCAPGTopoRamBase.h"

#include <iostream>

class DPIN96PGTopoRT : public DPIN96MiscServicesRT {

public:                 

    DPIN96PGTopoRT( DPIN96ReaderWriterRT* pReaderWriter );
                        

    ~DPIN96PGTopoRT();  

    STATUS loadAPGTopoRAM(CSCAPGTopoRamGroupBase& topoRam);


    STATUS rt_pg_set_topo_ram(unsigned int omni, 
                              unsigned int topo, 
                              unsigned int startaddr, 
                              unsigned int endaddr, 
                              unsigned int *b35_18, 
                              unsigned int *b17_0);



private:

    STATUS rt_pg_set_topo_ram(unsigned int omni, 
                              unsigned int startaddr, 
                              unsigned int endaddr, 
                              unsigned int *datalist, 
                              RtAddress rtAddr);


    // cpy constructor
    DPIN96PGTopoRT( DPIN96PGTopoRT & src);

    // assignment operator
    DPIN96PGTopoRT& operator = (DPIN96PGTopoRT & src);

    DPIN96ReaderWriterRT* m_pReaderWriter;


};


#endif
