/**
 *  Copyright(C) Credence Systems Corporation 2006
 *  All rights reserved.
 *  
 *  DPIN96PGChanMuxRT- low level RT library functions.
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

#ifndef CSCRT_PG_CHAN_MUX_DPIN96_H
#define CSCRT_PG_CHAN_MUX_DPIN96_H


#include "CSCRT_DPIN96HistoryRamRT.h"

#include <iostream>

class DPIN96PGChanMuxRT : public DPIN96MiscServicesRT {

public:                 

    DPIN96PGChanMuxRT( DPIN96ReaderWriterRT* pReaderWriter,
                       DPIN96VirtualPinmapRT* pVPRT);
                        

    ~DPIN96PGChanMuxRT();  


private:

    // cpy constructor
    DPIN96PGChanMuxRT( DPIN96PGChanMuxRT & src);

    // assignment operator
    DPIN96PGChanMuxRT& operator = (DPIN96PGChanMuxRT & src);

    DPIN96ReaderWriterRT* m_pReaderWriter;

    DPIN96VirtualPinmapRT* m_pVPRT;


};

#endif
