#pragma once
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DIGHBInstrument.h
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
/*************************************************************************\
* (c) Copyright 2012-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/*! @file
 *	DIGHB Instrument 
 */
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// core
#include "instrument_generic/generic/Instrument.h"

// config
#include "config/infrastructures/PhxInfrastruc/databus/CPInModule.h"
#include "DIGHBFPGA.h"
#include "DIGHBCPLD.h"


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DIGHBInstrument class
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
namespace LTXC
{
	namespace Phoenix
	{
		class DIGHBInstrument : public Core::Instrument
		{
			public:
				DIGHBInstrument(const Core::InstrumentId&, InstrumentPciFabric&);
				const std::string& getFactoryName() const;
				const std::string& getInstallDir() const;
				int getResourceSpaceSize() const;
				void initialize(Core::HWContext&);
				bool checkAndClearStatus(Core::TesterBus::ErrorStatus&);
				void fastReset(Core::HWContext&);
				void fullReset(Core::HWContext&);
				void getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable&);
				static void identifyUnisonIDrivers();

			protected:
				void configFinalize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);
				void createSpecialGroups();
				void hwProbe(Core::HWContext&);
				void instantiateDrivers();
				void powerOnReset(Core::HWContext&);

			private:
				DIGHBInstrument(const DIGHBInstrument&);
				DIGHBInstrument&operator = (const DIGHBInstrument&);

                Phoenix::CPInModule _cpin;
				DIGHBFPGA	 _seg1;
				DIGHBFPGA	 _seg2;
				DIGHBCPLD	 _cpld;
		};
	}
}

