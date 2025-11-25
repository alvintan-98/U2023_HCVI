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
#include "SampleCalData.h"
#include "RsrcItemIter.h"

using DeveloperXyz::SampleBoardCalData;

// For simplicity of the example this is in global namespace within this DLL package.

extern void VendorX_ABC_updateFactoryCal(const LTXC::Core::InstrumentInfo &iInfo, LTXC::Core::HWContext &hwc)
{
	// Get calTable with FactoryCal update capability.
	// *** This triggers calData to initialize to default values.
	// *** Existing calfile is deleted to assure full cal clean-out.
	SampleBoardCalData &calTbl(SampleBoardCalData::reference(iInfo, SampleBoardCalData::FACTORY_CAL));

    LTXC::Core::Resource rsrc;
	rsrc = hwc.getResource();
	calTbl.factoryCal.dacOverlap.maskToValidResources(rsrc);
	for(LTXC::Core::RsrcItemIter ritr(rsrc); !ritr.atEnd(); ++ritr) { // DacOverlap is per resource.
		LTXC::Core::HWContext::ResourcePusher push(hwc, *ritr);

		LTXC::Cosmos::ArrayOfInt dacValue;  
		// ** Figure out the calibration value here.
		dacValue = calTbl.factoryCal.dacOverlap.getElement()[ritr.getInstrRelativeId()].getIArray();
		// ** Replace with actual cal code.
		// ** This simply uses the pre-existing (default) value.
		// Update caltable with lastest calibrated value.
		calTbl.factoryCal.dacOverlap.accessElement()[ritr.getInstrRelativeId()].setIArray(dacValue);
	}

	rsrc = hwc.getResource();
	calTbl.factoryCal.impedance.maskToValidResources(rsrc);
	for(LTXC::Core::RsrcItemIter ritr(rsrc); !ritr.atEnd(); ++ritr) { // Impedance is per resource.
		LTXC::Core::HWContext::ResourcePusher push(hwc, *ritr);

		double impValue;  
		// ** Figure out the calibration value here.
		impValue = calTbl.factoryCal.impedance.getElement()[ritr.getInstrRelativeId()].getD();
		// ** Replace with actual cal code.
		// ** This simply uses the pre-existing (default) value.
		// Update caltable with lastest calibrated value.
		calTbl.factoryCal.impedance.accessElement()[ritr.getInstrRelativeId()].setD(impValue);
	}

	int numItems(calTbl.factoryCal.vrefTemperature.getElement().numItems());
	for(int i(0); i < numItems; ++i) { // vrefTemp is per board section (as defined by board topology).

		double vrefValue;  
		// ** Figure out the calibration value here.
		vrefValue = calTbl.factoryCal.vrefTemperature.getElement()[i].getD();
		// ** Replace with actual cal code.
		// ** This simply uses the pre-existing (default) value.
		// Update caltable with lastest calibrated value.
		calTbl.factoryCal.vrefTemperature.accessElement()[i].setD(vrefValue);
	}

	calTbl.save(); // Save updated data.  FactoryCal section is written to instrument EEprom.
}

namespace {

	void updateCalSupport(SampleBoardCalData::ADCTransfer &calSupport, LTXC::Core::HWContext &hwc)
	{
		// This code is simply show how to access and update the cal data.
		//  Adjust sequence as needed to optimially match the 
		//  HW capability for calibration accuracy and speed.

		int numItems(calSupport.resistorTree.getElement().numItems());
		for(int resistorId(0); resistorId < numItems; ++resistorId) {

			double resValue;  
			// ** Figure out the calibration value here.
			resValue = calSupport.resistorTree.getElement()[resistorId].getD();
			// ** Replace with actual cal code.
			// ** This simply uses the pre-existing (default) value.
			// Update caltable with lastest calibrated value.
			calSupport.resistorTree.accessElement()[resistorId].setD(resValue);
		}

		LTXC::Cosmos::ArrayOfDouble adcValue;  
		// ** Figure out the calibration value here.
		adcValue = calSupport.adc.getElement().getDArray();
		// ** Replace with actual cal code.
		// ** This simply uses the pre-existing (default) value.
		// Update caltable with lastest calibrated value.
		calSupport.adc.accessElement().setDArray(adcValue);
	}

	void updatePpmuCal(SampleBoardCalData::Ppmu &ppmu, LTXC::Core::HWContext &hwc)
	{
		// This code is simply show how to access and update the cal data.
		//  Adjust sequence as needed to optimially match the 
		//  HW capability for calibration accuracy and speed.

		LTXC::Core::Resource rsrc(hwc.getResource());
		ppmu.maskToValidResources(rsrc);
		for(LTXC::Core::RsrcItemIter ritr(rsrc); !ritr.atEnd(); ++ritr) { // Ppmu is per resource.

			// --- PPmu - Measure V ----------------------
			LTXC::Cosmos::ArrayOfDouble mvValue;  
			// ** Figure out the calibration value here.
			mvValue = ppmu.mv.getElement()[ritr.getInstrRelativeId()].getDArray();
			// ** Replace with actual cal code.
			// ** This simply uses the pre-existing (default) value.
			// Update caltable with lastest calibrated value.
			ppmu.mv.accessElement()[ritr.getInstrRelativeId()].setDArray(mvValue);

			// --- PPmu - Force V ----------------------
			LTXC::Cosmos::ArrayOfDouble fvValue;  
			// ** Figure out the calibration value here.
			fvValue = ppmu.fv.getElement()[ritr.getInstrRelativeId()].getDArray();
			// ** Replace with actual cal code.
			// ** This simply uses the pre-existing (default) value.
			// Update caltable with lastest calibrated value.
			ppmu.fv.accessElement()[ritr.getInstrRelativeId()].setDArray(fvValue);

			// --- PPmu - IRange loop ----------------------
			for(int i(0); i < SampleBoardCalData::Ppmu::RANGEI_MAX; ++i) {

				// --- PPmu - Measure I ----------------------
				LTXC::Cosmos::ArrayOfDouble miValue;  
				// ** Figure out the calibration value here.
				miValue = ppmu.mi.getElement()[i][ritr.getInstrRelativeId()].getDArray();
				// ** Replace with actual cal code.
				// ** This simply uses the pre-existing (default) value.
				// Update caltable with lastest calibrated value.
				ppmu.mi.accessElement()[i][ritr.getInstrRelativeId()].setDArray(miValue);
				
				// --- PPmu - Force I ----------------------
				LTXC::Cosmos::ArrayOfDouble fiValue;  
				// ** Figure out the calibration value here.
				fiValue = ppmu.fi.getElement()[i][ritr.getInstrRelativeId()].getDArray();
				// ** Replace with actual cal code.
				// ** This simply uses the pre-existing (default) value.
				// Update caltable with lastest calibrated value.
				ppmu.fi.accessElement()[i][ritr.getInstrRelativeId()].setDArray(fiValue);
			}
		}
	}

	void updateLevelsCal(SampleBoardCalData::Levels &levels, LTXC::Core::HWContext &hwc)
	{
		// This code is simply show how to access and update the cal data.
		//  Adjust sequence as needed to optimially match the 
		//  HW capability for calibration accuracy and speed.

		LTXC::Core::Resource rsrc(hwc.getResource());
		levels.maskToValidResources(rsrc);		
		for(LTXC::Core::RsrcItemIter ritr(rsrc); !ritr.atEnd(); ++ritr) { // Levels is per resource.

			// --- Levels - DriveHi  ----------------------
			LTXC::Cosmos::ArrayOfDouble dhValue;  
			// ** Figure out the calibration value here.
			dhValue = levels.dvh.getElement()[ritr.getInstrRelativeId()].getDArray();
			// ** Replace with actual cal code.
			// ** This simply uses the pre-existing (default) value.
			// Update caltable with lastest calibrated value.
			levels.dvh.accessElement()[ritr.getInstrRelativeId()].setDArray(dhValue);

			// --- Levels - DriveLo  ----------------------
			LTXC::Cosmos::ArrayOfDouble dlValue;  
			// ** Figure out the calibration value here.
			dlValue = levels.dvl.getElement()[ritr.getInstrRelativeId()].getDArray();
			// ** Replace with actual cal code.
			// ** This simply uses the pre-existing (default) value.
			// Update caltable with lastest calibrated value.
			levels.dvl.accessElement()[ritr.getInstrRelativeId()].setDArray(dlValue);

			// --- Levels - Compare  ----------------------
			LTXC::Cosmos::ArrayOfDouble cvValue;  
			// ** Figure out the calibration value here.
			cvValue = levels.cv.getElement()[ritr.getInstrRelativeId()].getDArray();
			// ** Replace with actual cal code.
			// ** This simply uses the pre-existing (default) value.
			// Update caltable with lastest calibrated value.
			levels.cv.accessElement()[ritr.getInstrRelativeId()].setDArray(cvValue);

			// --- Levels - VTerm  ----------------------
			LTXC::Cosmos::ArrayOfDouble vtValue;  
			// ** Figure out the calibration value here.
			vtValue = levels.vtt.getElement()[ritr.getInstrRelativeId()].getDArray();
			// ** Replace with actual cal code.
			// ** This simply uses the pre-existing (default) value.
			// Update caltable with lastest calibrated value.
			levels.vtt.accessElement()[ritr.getInstrRelativeId()].setDArray(vtValue);
		}
	}

	void updateTimingCal(SampleBoardCalData::Timing &timing, LTXC::Core::HWContext &hwc)
	{
		// This code is simply show how to access and update the cal data.
		//  Adjust sequence as needed to optimially match the 
		//  HW capability for calibration accuracy and speed.

		LTXC::Core::Resource rsrc(hwc.getResource());
		timing.maskToValidResources(rsrc);		
		for(LTXC::Core::RsrcItemIter ritr(rsrc); !ritr.atEnd(); ++ritr) { // Timing is per resource.

			// --- Vernier delayType loop ----------------------
			for(int i(0); i < SampleBoardCalData::Timing::PinVernier::DELAY_MAX; ++i) {

				// --- Vernier - Drive  ----------------------
				LTXC::Cosmos::ArrayOfDouble dValue;  
				// ** Figure out the calibration value here.
				dValue = timing.pinVernier.drive.getElement()[i][ritr.getInstrRelativeId()].getDArray();
				// ** Replace with actual cal code.
				// ** This simply uses the pre-existing (default) value.
				// Update caltable with lastest calibrated value.
				timing.pinVernier.drive.accessElement()[i][ritr.getInstrRelativeId()].setDArray(dValue);

				// --- Vernier - Enable ----------------------
				LTXC::Cosmos::ArrayOfDouble eValue;  
				// ** Figure out the calibration value here.
				eValue = timing.pinVernier.enable.getElement()[i][ritr.getInstrRelativeId()].getDArray();
				// ** Replace with actual cal code.
				// ** This simply uses the pre-existing (default) value.
				// Update caltable with lastest calibrated value.
				timing.pinVernier.enable.accessElement()[i][ritr.getInstrRelativeId()].setDArray(eValue);

				// --- Vernier - Strobe  ----------------------
				LTXC::Cosmos::ArrayOfDouble sValue;  
				// ** Figure out the calibration value here.
				sValue = timing.pinVernier.compare.getElement()[i][ritr.getInstrRelativeId()].getDArray();
				// ** Replace with actual cal code.
				// ** This simply uses the pre-existing (default) value.
				// Update caltable with lastest calibrated value.
				timing.pinVernier.compare.accessElement()[i][ritr.getInstrRelativeId()].setDArray(sValue);
			}

			// --- Deskew - Drive  ----------------------
			double dValue;  
			// ** Figure out the calibration value here.
			dValue = timing.deskew.drive.getElement()[ritr.getInstrRelativeId()].getD();
			// ** Replace with actual cal code.
			// ** This simply uses the pre-existing (default) value.
			// Update caltable with lastest calibrated value.
			timing.deskew.drive.accessElement()[ritr.getInstrRelativeId()].setD(dValue);

			// --- Deskew - Enable ----------------------
			double eValue;  
			// ** Figure out the calibration value here.
			eValue = timing.deskew.enable.getElement()[ritr.getInstrRelativeId()].getD();
			// ** Replace with actual cal code.
			// ** This simply uses the pre-existing (default) value.
			// Update caltable with lastest calibrated value.
			timing.deskew.enable.accessElement()[ritr.getInstrRelativeId()].setD(eValue);

			// --- Deskew - Strobe  ----------------------
			double sValue;  
			// ** Figure out the calibration value here.
			sValue = timing.deskew.compare.getElement()[ritr.getInstrRelativeId()].getD();
			// ** Replace with actual cal code.
			// ** This simply uses the pre-existing (default) value.
			// Update caltable with lastest calibrated value.
			timing.deskew.compare.accessElement()[ritr.getInstrRelativeId()].setD(sValue);
		}

		// --- Slot Deskew offset for board --------------
		double sValue;  
		// ** Figure out the calibration value here.
		sValue = timing.deskewSlotOffset.getElement().getD();
		// ** Replace with actual cal code.
		// ** This simply uses the pre-existing (default) value.
		// Update caltable with lastest calibrated value.
		timing.deskewSlotOffset.accessElement().setD(sValue);
	}
}


extern void VendorX_ABC_updateFieldCal(const LTXC::Core::InstrumentInfo &iInfo, LTXC::Core::HWContext &hwc)
{
	// Get calTable with FactoryCal update capability.
	// *** This triggers calData to initialize to default values.
	// *** Existing calfile is deleted to assure full cal clean-out.
	SampleBoardCalData &calTbl(SampleBoardCalData::reference(iInfo, SampleBoardCalData::FIELD_CAL));

	bool fullCal(false); // Re-cal all if needed.

	if (fullCal || !calTbl.calSupport.isValid()) // Do what is selected.
		updateCalSupport(calTbl.calSupport, hwc);

	if (fullCal || !calTbl.ppmu.isValid()) // Do what is selected.
		updatePpmuCal(calTbl.ppmu, hwc);

	if (fullCal || !calTbl.levels.isValid()) // Do what is selected.
		updateLevelsCal(calTbl.levels, hwc);

	if (fullCal || !calTbl.timing.isValid()) // Do what is selected.
		updateTimingCal(calTbl.timing, hwc);

	calTbl.save();
}

