#pragma	once
/*************************************************************************\
 * (c) Copyright 2013-2016 Ltx-Credence Inc, unpublished work.             *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Credence.  All use, disclosure, and/or       *
 *   reproduction is prohibited unless authorized in writing by an officer *
 *   of Ltx-Credence.  All Rights Reserved.                                *
 \*************************************************************************/
/*! @file
 *
 *  Phoenix implementation of X-Series QTMP FRU
 *
 */
#include "instrument_generic/generic/Instrument.h"
#include "config/infrastructures/PhxAdaptXInfra/AdapterCPIx.h"
#include "config/infrastructures/XseriesInfrastruc/databus/BusSM.h"
#include "config/xseries_qtmp/QTMPBoard.h"
#include "config/xseries_qtmp/TmuRider.h"
#include "QtmpBurstReader.h"
#include "QTMPSmartMatrix.h"

namespace LTXC
{
    namespace Phoenix {

        class QTMPInstrument : public Core::Instrument {
            public:
        	QTMPInstrument(const Core::InstrumentId&, InstrumentPciFabric&);
            ~QTMPInstrument();

                static void identifyUnisonIDrivers();
                const std::string &getInstallDir() const;
                const std::string &getFactoryName() const;
                const std::string &getMarketingName() const;

                int getResourceSpaceSize() const;
                void getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable&);

                bool checkAndClearStatus(Core::TesterBus::ErrorStatus&);

                // Instrument runtime init/reset.
                void initialize(Core::HWContext&);
                void fullReset (Core::HWContext&);
                void fastReset (Core::HWContext&);

            protected:
                // Instrument one-time configuration per-type:
                void instantiateDrivers();

                // Instrument one-time configuration per-slot:
                //  hwProbe,     find modules and create resources
                //  createSpecialGroups, create special ResourceGroups for the instrument
                //  configFinal, post FPGA loading cleanup
                void hwProbe(Core::HWContext&);
                void createSpecialGroups();
                void configFinalize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);

            private:
				QtmpRegisterBus   _bigBus;  // Dma burst reader.
    			NativeCPIx         _myBus;  // PhxQTMP uses a CPIx natively (new FRU PCB).
    			CPIxJTag        _jtag1_E0;  // Extension jtag bus's used for matrix and QTMP fpga's.
                Xseries::BusSM     _xBus;
                Xseries::QTMPBoard _board;
                Xseries::TmuRider  _tmuA;
                Xseries::TmuRider  _tmuB;
    			QTMPSmartMatrix    _matrix;

                // Disallow copies of any kind.
    			QTMPInstrument(const QTMPInstrument&);
    			QTMPInstrument &operator=(const QTMPInstrument&);
        };
    }
}

