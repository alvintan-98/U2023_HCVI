#pragma once
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DIGHBCPLD.h
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
/*************************************************************************\
* (c) Copyright 2010-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/*! @file
 *   DIUGHB CPLD Module
*/
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// core
#include "config/infrastructures/PhxInfrastruc/databus/SpiCpiRegBus.h"
#include "instrument_generic/fpga/CpldFpga.h"


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DIGHBCPLD class
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
namespace LTXC 
{
	namespace Phoenix
	{
		class DIGHBCPLD : public Core::InstrumentModule 
		{
			public:

		    DIGHBCPLD(Core::InstrumentInfo&, Core::SPI_Bus&, Core::RegisterBus&, const XDB::RegisterTable&);
				bool isAlive(Core::HWContext&, std::ostream *str=0);
				void finalizeConstruction(Core::JTagDevice*);

			private:
				void configFinalize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);

				Phoenix::SpiCpiRegBus	_spi_bus;
				Core::RegisterBus& _bus;
				Core::CpldFpga _cpld;
				Core::HwStatus::ItemPtr _status_error;
				Core::HwStatus::ItemPtr _status_busy;

				// Disallow copies of any kind.
				DIGHBCPLD(DIGHBCPLD const &);
				DIGHBCPLD &operator=(DIGHBCPLD const &);
		};
	}
}

