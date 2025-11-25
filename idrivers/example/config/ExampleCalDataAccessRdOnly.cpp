/*******************************************************************\
* (c) Copyright 2011-2012, LTX-Credence Corporation                *
*   This Example Driver Reference Code includes Confidential,      *
*   Proprietary Information and is a trade secret of LTX-Credence. *
*   LTX-Credence grants you a license to modify, copy, and use the *
*   code for your internal purposes only.  All other use,          *
*   exploitation, disclosure, and/or reproduction is prohibited    *
*   unless authorized in writing by an officer of LTX-Credence.    *
*   All Rights Reserved.                                           *
*   LTX-Credence Corporation provides no warranty and assumes no   *
*   liability for any defects that may be included in this code,   *
*   your use of the code, or the results of your use of this code, *
*   either direct or indirect.  In no event will LTX-Credence be   *
*   liable to you for any loss, claim, or damages arising out of   *
*   or relating in any way to your use of the code.                *
\*******************************************************************/
#include "SampleBoardCalData.h"
#include "testerbus/resource/RsrcItemIter.h"

using namespace LTXC;
using namespace VENDORX::DMDX_INSTR_ABC;

// For simplicity of the example this is in global namespace within this DLL package.

extern void VendorX_ABC_accessFactoryCal(const Core::InstrumentInfo &iInfo, Core::HWContext &hwc)
{
	// Get calTable with readonly access.
	const SampleBoardCalData &calTbl(SampleBoardCalData::reference(iInfo));

	// This code is simply show how to access the cal data.
	//  Adjust sequence as needed by system runtime access.
	//  NOTE: If HW supports calData, it should not need runtime access.
	//   It will be loaded to HW by the defined InstrCal::HwProgrammer at instrument reset time.

	Core::Resource rsrc;
	rsrc = hwc.getResource();
	calTbl.factoryCal.dacOverlap.maskToValidResources(rsrc);
	for(Core::RsrcItemIter ritr(rsrc); !ritr.atEnd(); ++ritr) { // DacOverlap is per resource.
		Core::HWContext::ResourcePusher push(hwc, *ritr);

		//const Cosmos::ConstArrayOfInt &dacValue
		//	(calTbl.factoryCal.dacOverlap.getElement()[ritr.getInstrRelativeId()].getIArray());
		// ** Access cal data as needed.
	}

	rsrc = hwc.getResource();
	calTbl.factoryCal.impedance.maskToValidResources(rsrc);
	for(Core::RsrcItemIter ritr(rsrc); !ritr.atEnd(); ++ritr) { // Impedance is per resource.
		Core::HWContext::ResourcePusher push(hwc, *ritr);

		//const double impValue(calTbl.factoryCal.impedance.getElement()[ritr.getInstrRelativeId()].getD());
		// ** Access cal data as needed.
	}

	int numItems(calTbl.factoryCal.vrefTemperature.getElement().numItems());
	for(int i(0); i < numItems; ++i) { // vrefTemp is per board section (as defined by board topology).

		//const double vrefValue(calTbl.factoryCal.vrefTemperature.getElement()[i].getD());
		// ** Access cal data as needed.
	}
}

namespace {

	void accessCalSupport(const SampleBoardCalData &calTbl, Core::HWContext &hwc)
	{
		// This code is simply show how to access the cal data.
		//  Adjust sequence as needed by system runtime access.

		int numItems(calTbl.calSupport.resistorTree.getElement().numItems());
		for(int resistorId(0); resistorId < numItems; ++resistorId) {

			//const double resValue(calTbl.calSupport.resistorTree.getElement()[resistorId].getD());
			// ** Access cal data as needed.
		}

		//const Cosmos::ConstArrayOfDouble &adcValue(calTbl.calSupport.adc.getElement().getDArray());
		// ** Access cal data as needed.
	}

	void accessPpmuCal(const SampleBoardCalData::Ppmu &ppmu, Core::HWContext &hwc)
	{
		// This code is simply show how to access the cal data.
		//  Adjust sequence as needed by system runtime access.
		//  NOTE: If HW supports calData, it should not need runtime access.
		//   It will be loaded to HW by the defined InstrCal::HwProgrammer at instrument reset time.

		Core::Resource rsrc(hwc.getResource());
		ppmu.maskToValidResources(rsrc);
		for(Core::RsrcItemIter ritr(rsrc); !ritr.atEnd(); ++ritr) { // Ppmu is per resource.
            /*
			const Cosmos::ConstArrayOfDouble &mvValue(ppmu.mv.getElement()[ritr.getInstrRelativeId()].getDArray());
			const Cosmos::ConstArrayOfDouble &fvValue(ppmu.fv.getElement()[ritr.getInstrRelativeId()].getDArray());
            */
			// ** Access cal data as needed.

			// --- PPmu - IRange loop ----------------------
			for(int i(0); i < SampleBoardCalData::Ppmu::RANGEI_MAX; ++i) {
                /*
				const Cosmos::ConstArrayOfDouble &miValue(ppmu.mi.getElement()[i][ritr.getInstrRelativeId()].getDArray());
				const Cosmos::ConstArrayOfDouble &fiValue(ppmu.fi.getElement()[i][ritr.getInstrRelativeId()].getDArray());
                */
				// ** Access cal data as needed.				
			}
		}
	}

	void accessLevelsCal(const SampleBoardCalData::Levels &levels, Core::HWContext &hwc)
	{
		// This code is simply show how to access the cal data.
		//  Adjust sequence as needed by system runtime access.
		//  NOTE: If HW supports calData, it should not need runtime access.
		//   It will be loaded to HW by the defined InstrCal::HwProgrammer at instrument reset time.

		Core::Resource rsrc(hwc.getResource());
		levels.maskToValidResources(rsrc);		
		for(Core::RsrcItemIter ritr(rsrc); !ritr.atEnd(); ++ritr) { // Levels is per resource.
            /*
			const Cosmos::ConstArrayOfDouble &dhValue(levels.dvh.getElement()[ritr.getInstrRelativeId()].getDArray());
			const Cosmos::ConstArrayOfDouble &dlValue(levels.dvl.getElement()[ritr.getInstrRelativeId()].getDArray());
			const Cosmos::ConstArrayOfDouble &cvValue(levels.cv .getElement()[ritr.getInstrRelativeId()].getDArray());
			const Cosmos::ConstArrayOfDouble &vtValue(levels.vtt.getElement()[ritr.getInstrRelativeId()].getDArray());
            */
			// ** Access cal data as needed.				
		}
	}

	void accessTimingCal(const SampleBoardCalData::Timing &timing, Core::HWContext &hwc)
	{
		// This code is simply show how to access the cal data.
		//  Adjust sequence as needed by system runtime access.
		//  NOTE: If HW supports calData, it should not need runtime access.
		//   It will be loaded to HW by the defined InstrCal::HwProgrammer at instrument reset time.

		Core::Resource rsrc(hwc.getResource());
		timing.maskToValidResources(rsrc);		
		for(Core::RsrcItemIter ritr(rsrc); !ritr.atEnd(); ++ritr) { // Timing is per resource.

			// --- Vernier delayType loop ----------------------
			for(int i(0); i < SampleBoardCalData::Timing::PinVernier::DELAY_MAX; ++i) {
                /*
				const Cosmos::ConstArrayOfDouble &dValue(timing.pinVernier.drive.getElement()[i][ritr.getInstrRelativeId()].getDArray());
				const Cosmos::ConstArrayOfDouble &eValue(timing.pinVernier.enable.getElement()[i][ritr.getInstrRelativeId()].getDArray());
				const Cosmos::ConstArrayOfDouble &sValue(timing.pinVernier.compare.getElement()[i][ritr.getInstrRelativeId()].getDArray());
                */
				// ** Access cal data as needed.				
			}

			// --- Deskew  ----------------------
			/*
			double dValue(timing.deskew.drive.getElement()[ritr.getInstrRelativeId()].getD());
			double eValue(timing.deskew.enable.getElement()[ritr.getInstrRelativeId()].getD());
			double sValue(timing.deskew.compare.getElement()[ritr.getInstrRelativeId()].getD());
            */
			// ** Access cal data as needed.				
		}

		// --- Slot Deskew offset for board --------------
		//double slotOffset(timing.deskewSlotOffset.getElement().getD());
	}
}


extern void VendorX_ABC_accessFieldCal(const Core::InstrumentInfo &iInfo, Core::HWContext &hwc)
{
	// Get calTable with readonly access.
	const SampleBoardCalData &calTbl(SampleBoardCalData::reference(iInfo));

	accessCalSupport(calTbl,        hwc);
	accessPpmuCal   (calTbl.ppmu,   hwc);
	accessLevelsCal (calTbl.levels, hwc);
	accessTimingCal (calTbl.timing, hwc);
}

