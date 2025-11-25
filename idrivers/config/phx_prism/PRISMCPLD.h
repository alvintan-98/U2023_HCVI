#pragma once
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// PRISMCPLD.h
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
/*************************************************************************\
* (c) Copyright 2010-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/*! @file
 *   PRISM CPLD Module
*/
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#include "config/infrastructures/PhxInfrastruc/databus/SpiCpiRegBus.h"

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// PRISMCPLD class
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
namespace LTXC {
    namespace PHX_PRISM {
        class PRISMCPLD : public Core::InstrumentModule {
        public:

            PRISMCPLD(Core::InstrumentInfo&, Core::SPI_Bus&, Core::RegisterBus&, const XDB::RegisterTable&);
            bool isAlive(Core::HWContext&, std::ostream *str=0);
            bool checkAndClearStatus(Core::TesterBus::ErrorStatus&);
            void finalizeConstruction(Core::JTagDevice*);

            // Disallow copies of any kind.
            PRISMCPLD(PRISMCPLD const &) = delete;
            PRISMCPLD &operator=(PRISMCPLD const &) = delete;
        private:
            void configFinalize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);

            Phoenix::SpiCpiRegBus   _spi_bus;
            Core::RegisterBus&      _bus;
            Core::Fpga              _cpld;
        };
    }
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
