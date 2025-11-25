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


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DIGHBCPLD class
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
namespace LTXC 
{
	namespace DIGHB
	{
		class DIGHBCPLD : public Core::InstrumentModule 
		{
			public:

			    DIGHBCPLD(Core::InstrumentInfo&, Core::SPI_Bus&, Core::RegisterBus&, const XDB::RegisterTable&);
				bool isAlive(Core::HWContext&, std::ostream *str=0);
				//bool checkAndClearStatus(Core::TesterBus::ErrorStatus&);
				void finalizeConstruction(Core::JTagDevice*);
				static const Core::JTagDevice::DevControl &getJTagDevControl();
				int getSlotId() const { return _detectedSlot; }
				bool determinePhxSlot();

			private:
				void configFinalize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);
				//void selfReset(Core::HWContext&);

				Phoenix::SpiCpiRegBus	_spi_bus;
				Core::RegisterBus& _bus;
				Core::Fpga _cpld;
				Core::HwStatus::ItemPtr _status_error;
				Core::HwStatus::ItemPtr _status_busy;
				int _detectedSlot;

				// Disallow copies of any kind.
				DIGHBCPLD(DIGHBCPLD const &);
				DIGHBCPLD &operator=(DIGHBCPLD const &);
		};
	}
}

