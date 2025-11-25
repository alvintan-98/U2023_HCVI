/*************************************************************************\    
* (c) Copyright 2015-2015 XCerra Inc, unpublished work.                   *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of XCerra.  All use, disclosure, and/or         *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of XCerra.  All Rights Reserved.                                      *
\*************************************************************************/    
#include "tailor/config/infrastructure/TailorInstrument.h"
#include "config/infrastructures/PhxInfrastruc/databus/InstrumentFactory.h"

using namespace LTXC;

namespace {

    // The Tailor environment is a standard library, but is only loaded when needed.
    // This standalone .cpp is here to trigger the load.

    Phoenix::InstrumentFactory<Tailor::TailorInstrument> 
        tuxedoFac(Tailor::TailorInstrument::simTuxedoId().getFullName().c_str(),
                  Phoenix::InstrumentPciFabric::TuxedoIfc);
}

