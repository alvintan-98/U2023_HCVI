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
#include "SampleBoardCalData.h" // 1st include to assure can compile standalone.
#include "SampleCPI_Instrument.h"
#include "testerbus/resource/RsrcItemIter.h"
#include <iomanip>
#include <mutex>

//#include "registers/BoardRegisterDefinitions.h"  

using namespace LTXC;
using Phoenix::SampleInstr::SampleBoardCalData;

namespace {
	// Singleton pattern for thread safety and destruction safety:
	std::recursive_mutex &mtx() {
		static std::recursive_mutex *instance(new std::recursive_mutex);
		return *instance;
	}

	// CalData revision id. Attached to calFile, along with the SW release ID used for calibration.
	const double _CalDataRevision (0.1);

	// File-global pointer to an instance of this class, MP1BoardCalData.
	// The pointer is used by the GetCalObject() function, as part of the singleton pattern.
	//enum { MAX_CHANNELS_PER_BOARD = 72, MAX_PORT_PER_BOARD = 9, CHANNELS_PER_PORT=8 };
	enum { MAX_CHANNELS_PER_BOARD = Phoenix::SampleInstr::SampleCPI::MAX_BOARD_RSRCS,
		   CHANNELS_PER_PORT=4, MAX_PORT_PER_BOARD = MAX_CHANNELS_PER_BOARD / CHANNELS_PER_PORT };

	// Cal table attribute embellishments.  These are required items to make the cal file readable.
	//  The system provides a Core::InstrCal::nullFormatAttr() if this is not wanted.
	const Core::CalData::Attribute &nullFmtAttr (Core::InstrCal::nullFormatAttr());
	const Core::CalData::Attribute aFmtPerPin   (Core::InstrCal::getFormatAttrName(), "per pin");
	const Core::CalData::Attribute aFmtPerIrange(Core::InstrCal::getFormatAttrName(), "per irange");
	const Core::CalData::Attribute aFmtPerDelay (Core::InstrCal::getFormatAttrName(), "per delay");
	const Core::CalData::Attribute aFmtPerPort  (Core::InstrCal::getFormatAttrName(), "per port");
	const Cosmos::PooledString irangeNames("r4uA,r40uA,r400uA,r4mA,r40mA");
	const Cosmos::PooledString delayNames("fd,fea");
}

//--------------------------------------
//- Factory cal handler section:
namespace {
	// Factory Cal HW default values.
	const int FaCalDacOverlapDefaultl[SampleBoardCalData::FactoryCal::DAC_MAX] = {0,0x49,0x94};
	Cosmos::ConstArrayOfInt FaCalDacOverlapDefault(FaCalDacOverlapDefaultl,
												   SampleBoardCalData::FactoryCal::DAC_MAX, false);
	const double FaCalImpedanceDefault(0.0);
	const double FaCalVrefTempDefault(100e-6);

	// Factory Cal HW Programmers.
	class FaCalDacOverlapHwProgr : public Core::InstrCal::HwProgrammer {
		// Test-case register values.  Should come from register.h header file.
		enum {        // Addr,                      Mask,                           Offset
			Reg_OvDac1 = 0x200, Reg_OvDac1_OVERLAP = 0xff, Reg_OvDac1_OVERLAP_OFFSET = 0,
			Reg_OvDac2 = 0x200, Reg_OvDac2_OVERLAP = 0xff, Reg_OvDac2_OVERLAP_OFFSET = 0,
			Reg_OvDac3 = 0x200, Reg_OvDac3_OVERLAP = 0xff, Reg_OvDac3_OVERLAP_OFFSET = 0 };
	public:
		FaCalDacOverlapHwProgr(): HwProgrammer("DAC_F[0-2]_OVERLAP") {}
		virtual ~FaCalDacOverlapHwProgr() {}
		void progData(Core::Register &reg, const Cosmos::ConstArrayOfInt &ctbl) {
			reg.write(Reg_OvDac1, (Reg_OvDac1_OVERLAP & (ctbl[SampleBoardCalData::FactoryCal::DAC_F1] << Reg_OvDac1_OVERLAP_OFFSET)));
			reg.write(Reg_OvDac2, (Reg_OvDac2_OVERLAP & (ctbl[SampleBoardCalData::FactoryCal::DAC_F2] << Reg_OvDac2_OVERLAP_OFFSET)));
			reg.write(Reg_OvDac3, (Reg_OvDac3_OVERLAP & (ctbl[SampleBoardCalData::FactoryCal::DAC_F3] << Reg_OvDac1_OVERLAP_OFFSET)));
		}
		void writeDefaultsToHw(Core::HWContext &hwc) {
			Core::Register &reg(hwc.getRegister()); // PerPin cal.
			for(Core::RsrcItemIter itr(hwc.getResource()); !itr.atEnd(); ++itr) {
				reg.setResource(*itr); // Set pin resource.
				progData(reg, FaCalDacOverlapDefault);
			}
		}
		void writeDataToHw(Core::HWContext &hwc, const Core::CalData::Element &element) {
			Core::Register &reg(hwc.getRegister());
			for(Core::RsrcItemIter itr(hwc.getResource()); !itr.atEnd(); ++itr) {
				reg.setResource(*itr); // Set pin resource.
				progData(reg, element[itr.getInstrRelativeId()].getIArray());
			}
		}
	};
	FaCalDacOverlapHwProgr fCalDacOvlapHwProgr;

	class FaCalImpedanceHwProgr : public Core::InstrCal::HwProgrammer {
		// Test-case register values.  Should come from register.h header file.
		enum {
			Reg_Imp = 0x200, //Addr
			Reg_Imp_DATACAL = 0xff0, Reg_Imp_DATACAL_WE = 0x1000, // Field Mask, Field WriteEnable
			Reg_Imp_DATACAL_OFFSET = 4, Reg_Imp_DATACAL_RESET = 0x19 }; // Field Offset, Field_ResetVal
	public:
		FaCalImpedanceHwProgr(): HwProgrammer("Impedance") {}
		virtual ~FaCalImpedanceHwProgr() {}
		void progData(Core::Register &reg, unsigned int regVal) {
			reg.write(Reg_Imp, (Reg_Imp_DATACAL_WE | 
								(Reg_Imp_DATACAL & (regVal << Reg_Imp_DATACAL_OFFSET))));
		}
		void writeDefaultsToHw(Core::HWContext &hwc) {
			Core::Register &reg(hwc.getRegister()); // PerPin cal.
			for(Core::RsrcItemIter itr(hwc.getResource()); !itr.atEnd(); ++itr) {
				reg.setResource(*itr); // Set pin resource.
				progData(reg, Reg_Imp_DATACAL_RESET);
			}
		}
		void writeDataToHw(Core::HWContext &hwc, const Core::CalData::Element &element) {
			const double LSB(0.2);
			Core::Register &reg(hwc.getRegister());
			for(Core::RsrcItemIter itr(hwc.getResource()); !itr.atEnd(); ++itr) { // PerPin values.
				reg.setResource(*itr);
				progData(reg, static_cast<unsigned int>(static_cast<int>(element[itr.getInstrRelativeId()].getD() / LSB + 0.5)));
			}
		}
	};
	FaCalImpedanceHwProgr fCalImpedHwProgr;

	class FaCalVrefTempHwProgr : public Core::InstrCal::HwProgrammer {
		enum { TmpRegY = 0x204, TmpRegY_FieldA_WE = 0x800000, TmpRegY_FieldA= 0x7ff000, TmpRegY_FieldA_OFFSET = 12 };
		const double LSB;
	public:
		FaCalVrefTempHwProgr(): HwProgrammer("PE_TempRef"), LSB(2.5e-6) {}
		virtual ~FaCalVrefTempHwProgr() {}
		void progPortData(Core::Register &reg, int rsrcNum, unsigned int regVal) {
			reg.setResource(Core::ResourceManager::Reference().getResourceItem(rsrcNum));
			reg.write(TmpRegY, (TmpRegY_FieldA_WE | (TmpRegY_FieldA & (regVal << TmpRegY_FieldA_OFFSET))));
		}
		void writeDefaultsToHw(Core::HWContext &hwc) {
			unsigned int regValue(static_cast<unsigned int>(static_cast<int>(FaCalVrefTempDefault / LSB + 0.5)));
			Core::Register &reg(hwc.getRegister());
			int baseRsrc(hwc.getResource().getFirstResourceItem().getInstrInfo().getBaseRsrc());
			for(int i(0); i < MAX_PORT_PER_BOARD; ++i) 
				progPortData(reg, baseRsrc+(i*CHANNELS_PER_PORT), regValue);
		}
		void writeDataToHw(Core::HWContext &hwc, const Core::CalData::Element &element) {
			Core::Register &reg(hwc.getRegister());
			int baseRsrc(hwc.getResource().getFirstResourceItem().getInstrInfo().getBaseRsrc());
			for(int i(0); i < MAX_PORT_PER_BOARD; ++i)
				progPortData(reg,  baseRsrc+(i*CHANNELS_PER_PORT), static_cast<unsigned int>(static_cast<int>(element[i].getD() / LSB + 0.5)));
		}
	};
	FaCalVrefTempHwProgr fCalVrefTempHwProgr;
}

SampleBoardCalData::FactoryCal::FactoryCal(Core::InstrCal::Characterizer::List &parent):
	Core::InstrCal::Branch(parent, "FactoryCal"),
	dacOverlap     (branchList(), "DacOverlap",      FaCalDacOverlapDefault,aFmtPerPin, MAX_CHANNELS_PER_BOARD, fCalDacOvlapHwProgr),
	impedance      (branchList(), "Impedance",       FaCalImpedanceDefault, aFmtPerPin, MAX_CHANNELS_PER_BOARD, fCalImpedHwProgr),
	vrefTemperature(branchList(), "VrefTemperature", FaCalVrefTempDefault, aFmtPerPort, MAX_PORT_PER_BOARD,     fCalVrefTempHwProgr)
{
}

//--------------------------------------
//- ADCTransfer cal handler section:
namespace {
	// Resistor
	const double ADCTransferResistorDefault[SampleBoardCalData::Ppmu::RANGEI_MAX] = {100e3, 10e3, 1e3, 100.0, 10.0};
	const double Adc_LSB[SampleBoardCalData::COEFF_MAX] = {6.0 / 0x8000, 1.0 / 0x8000, 1.0 / 0x8000, 1.0 / 0x8000};
	const double AdcCoeffDefaultl[SampleBoardCalData::COEFF_MAX] = {0.0, 1.0, 0.0, 0.0};
	const Cosmos::ConstArrayOfDouble AdcCoeffDefault(AdcCoeffDefaultl, SampleBoardCalData::COEFF_MAX, false);
	enum { BRDADC_CAL_P= 0x500, BRDADC_CAL= 0x504 };  // Hydrants for Board ADC cal.

	//  A common method provides the calWriter using a register control structure
	class BoardAdcHwProgr : public Core::InstrCal::HwProgrammer {
	public:
		BoardAdcHwProgr():
			HwProgrammer("BoardAdcCal") { }
		~BoardAdcHwProgr() {}
		void progData(Core::HWContext &hwc, const Cosmos::ConstArrayOfDouble &ctbl) {
			Core::Register &reg(hwc.getRegister());
			reg.setResource(hwc.getResource()); // Point to our board.
			reg.write(BRDADC_CAL_P, 0); // Set the Cal Coeff Hydrant pointer start value.
			for(int idx(0); idx < SampleBoardCalData::COEFF_MAX; ++idx) {
				double coeff(ctbl[idx]);
				unsigned int regValue(static_cast<unsigned int>(static_cast<int>(coeff / Adc_LSB[idx] + 0.5)));
				reg.write(BRDADC_CAL, regValue);
			}
		}
		void writeDefaultsToHw(Core::HWContext &hwc) {
			progData(hwc, AdcCoeffDefault);
		}
		void writeDataToHw(Core::HWContext &hwc, const Core::CalData::Element &element) {
			progData(hwc, element.getDArray());
		}
	};
	BoardAdcHwProgr brdAdcHwProgr;
}

SampleBoardCalData::ADCTransfer::ADCTransfer(Core::InstrCal::Characterizer::List &parent):
	InstrCal::Branch(parent, "AdcTransfer"),
	resistorTree(branchList()),
	adc         (branchList(), "Adc", AdcCoeffDefault, brdAdcHwProgr)
{
}

SampleBoardCalData::ADCTransfer::Resistor::Resistor(Core::InstrCal::Characterizer::List &parent):
	InstrCal::Double(parent, "RLoads", 0, aFmtPerIrange, Ppmu::RANGEI_MAX, nullProgrammer(), irangeNames)
{
}

const double &SampleBoardCalData::ADCTransfer::Resistor::getDefault(int idx) const {
	if (idx >= Ppmu::RANGEI_MAX) idx = Ppmu::RANGEI_MAX-1;
	else if (idx < 0)      idx = 0; 
	return ADCTransferResistorDefault[idx];
}

//--------------------------------------
//- PmuPP cal handler section:
namespace {
	// PPMU cal uses standard coefficent register interface.
	const double COEFF_LSB[SampleBoardCalData::COEFF_MAX] = {6.0 / 0x8000, 1.0 / 0x8000, 1.0 / 0x8000, 1.0 / 0x8000};
	const double CalCoeffDefaultl[SampleBoardCalData::COEFF_MAX] = {0.0, 1.0, 0.0, 0.0};
	const Cosmos::ConstArrayOfDouble CalCoeffDefault(CalCoeffDefaultl, SampleBoardCalData::COEFF_MAX, false);

	//  A common method provides the calWriter using a register control structure
	class CoeffHwProgr : public Core::InstrCal::HwProgrammer {
		unsigned int ptrAddr, ptrData0, valAddr, valMask;
		unsigned int dim2size, dim1size;
		const double *lsb;
		const Cosmos::ConstArrayOfDouble &dflt;
	public:
		CoeffHwProgr(const char *n, unsigned int pa, unsigned int pd, unsigned int va, unsigned int vm, 
					 unsigned int d2=0, unsigned int d1= SampleBoardCalData::COEFF_MAX, 
					 const double *lb= COEFF_LSB, const Cosmos::ConstArrayOfDouble &df=CalCoeffDefault) :
			HwProgrammer(n), ptrAddr(pa), ptrData0(pd), valAddr(va), valMask(vm), dim2size(d2), dim1size(d1), lsb(lb), dflt(df) { }
		~CoeffHwProgr() {}
		void progData(Core::Register &reg, const Cosmos::ConstArrayOfDouble &ctbl) {
			for(int idx(0); idx < dim1size; ++idx) {
				double coeff(ctbl[idx]);
				unsigned int regValue((static_cast<unsigned int>(static_cast<int>(coeff / lsb[idx] + 0.5))) & valMask);
				reg.write(valAddr, regValue);
			}
		}
		void writeDefaultsToHw(Core::HWContext &hwc) {
			Core::Register &reg(hwc.getRegister());
			for(Core::RsrcItemIter itr(hwc.getResource()); !itr.atEnd(); ++itr) { // PerPin coeff values.
				reg.setResource(*itr); // Point to our resource.
				reg.write(ptrAddr, ptrData0); // Set the Cal Coeff Hydrant pointer start value.
				for(int jdx(0); jdx < dim2size; ++jdx) // Sequence through each range.
					progData(reg, dflt);
			}
		}
		void writeDataToHw(Core::HWContext &hwc, const Core::CalData::Element &element) {
			Core::Register &reg(hwc.getRegister());
			for(Core::RsrcItemIter itr(hwc.getResource()); !itr.atEnd(); ++itr) { // PerPin coeff values.
				reg.setResource(*itr); // Point to our resource.
				reg.write(ptrAddr, ptrData0); // Set the Cal Coeff Hydrant pointer start value.
				for(int jdx(0); jdx < dim2size; ++jdx) // Sequence through each range.
					progData(reg, (dim2size? element[jdx]:element)[itr.getInstrRelativeId()].getDArray());
			}
		}
	};
	enum { DAC_CAL_P= 0x300, DAC_CAL= 0x304,  // Hydrants for DAC and ADC cal.
		   ADC_CAL_P= 0x308, ADC_CAL= 0x30C };

	CoeffHwProgr ppmuVfHwProgr("PMU_CAL_P,PMU_CAL{0-3}:VF",  DAC_CAL_P, 0, DAC_CAL, 0xfff);
	CoeffHwProgr ppmuVmHwProgr("ADC_CAL_P,ADC_CAL{0-3}:VM",  ADC_CAL_P, 0, ADC_CAL, 0xfff);
	CoeffHwProgr ppmuIfHwProgr("PMU_CAL_P,PMU_CAL{4-23}:IF", DAC_CAL_P, 4, DAC_CAL, 0xfff, SampleBoardCalData::Ppmu::RANGEI_MAX);
	CoeffHwProgr ppmuImHwProgr("ADC_CAL_P,ADC_CAL{4-23}:IM", ADC_CAL_P, 4, ADC_CAL, 0xfff, SampleBoardCalData::Ppmu::RANGEI_MAX);
}

SampleBoardCalData::Ppmu::Ppmu(Core::InstrCal::Characterizer::List &parent):
	Core::InstrCal::Branch(parent, "Ppmu"),
	mv(branchList(), "MV", CalCoeffDefault, aFmtPerPin, MAX_CHANNELS_PER_BOARD, ppmuVmHwProgr),
	fv(branchList(), "FV", CalCoeffDefault, aFmtPerPin, MAX_CHANNELS_PER_BOARD, ppmuVfHwProgr),
	mi(branchList(), "MI", CalCoeffDefault, aFmtPerPin, MAX_CHANNELS_PER_BOARD, aFmtPerIrange, RANGEI_MAX, ppmuImHwProgr, irangeNames),
	fi(branchList(), "FI", CalCoeffDefault, aFmtPerPin, MAX_CHANNELS_PER_BOARD, aFmtPerIrange, RANGEI_MAX, ppmuIfHwProgr, irangeNames)
{
}

//--------------------------------------
//- Levels cal handler section:
namespace {
	// Levels cal uses standard Gain-Offset register interface.
	const double CalGODefaultl[SampleBoardCalData::COEFF_GO_MAX] = {1.0, 0.0};
	const Cosmos::ConstArrayOfDouble CalGODefault(CalGODefaultl, SampleBoardCalData::COEFF_GO_MAX, false);
	const double CalGOLSB[SampleBoardCalData::COEFF_GO_MAX] = {1.0, 0.0};

	//  A common method provides the calWriter using a register control structure
	class GainOffsHwProgr : public Core::InstrCal::HwProgrammer {
		unsigned int calAddr;
		const double *lsb;
		const Cosmos::ConstArrayOfDouble &dflt;
	public:
		GainOffsHwProgr(const char *n, unsigned int a, const double *lb= CalGOLSB, 
						const Cosmos::ConstArrayOfDouble &df=CalGODefault):
			HwProgrammer(n), calAddr(a), lsb(lb), dflt(df) { }
		~GainOffsHwProgr() {}
		virtual void progData(Core::Register &reg, const Cosmos::ConstArrayOfDouble &ctbl) {
			unsigned int gainValue((static_cast<unsigned int>(static_cast<int>(ctbl[0] / lsb[0] + 0.5))) & 0xffff);       // Gain is lower 16
			unsigned int offsValue(((static_cast<unsigned int>(static_cast<int>(ctbl[1] / lsb[1] + 0.5))) & 0xffff) << 16); // Offs is upper 16.
			reg.write(calAddr, gainValue | offsValue);
		}
		void writeDefaultsToHw(Core::HWContext &hwc) {
			Core::Register &reg(hwc.getRegister());
			for(Core::RsrcItemIter itr(hwc.getResource()); !itr.atEnd(); ++itr) { // PerPin gainOffs values.
				reg.setResource(*itr); // Point to our resource.
				progData(reg, dflt);
			}
		}
		void writeDataToHw(Core::HWContext &hwc, const Core::CalData::Element &element) {
			Core::Register &reg(hwc.getRegister());
			for(Core::RsrcItemIter itr(hwc.getResource()); !itr.atEnd(); ++itr) { // PerPin gainOffs values.
				reg.setResource(*itr); // Point to our resource.
				progData(reg, element[itr.getInstrRelativeId()].getDArray());
			}
		}
	};
	enum { DRH_CAL = 0x340, DRL_CAL= 0x344,  // Levels GainOffs cal registers.
		   COMP_CAL= 0x348, VTT_CAL= 0x34C };

	GainOffsHwProgr lvlDhHwProgr("DRH_CAL",  DRH_CAL);
	GainOffsHwProgr lvlDlHwProgr("DRL_CAL",  DRL_CAL);
	GainOffsHwProgr lvlCvHwProgr("CV_CAL",   COMP_CAL);
	GainOffsHwProgr lvlVtHwProgr("VTT_CAL",  VTT_CAL);
}

SampleBoardCalData::Levels::Levels(Core::InstrCal::Characterizer::List &parent):
	Core::InstrCal::Branch(parent, "Levels"),
	dvh(branchList(), "DRH", CalGODefault, aFmtPerPin, MAX_CHANNELS_PER_BOARD, lvlDhHwProgr),
	dvl(branchList(), "DRL", CalGODefault, aFmtPerPin, MAX_CHANNELS_PER_BOARD, lvlDlHwProgr),
	cv (branchList(), "CV",  CalGODefault, aFmtPerPin, MAX_CHANNELS_PER_BOARD, lvlCvHwProgr),
	vtt(branchList(), "VTT", CalGODefault, aFmtPerPin, MAX_CHANNELS_PER_BOARD, lvlVtHwProgr)
{
}

//--------------------------------------
//- Timing:PinVernier cal handler section:
namespace {
	class PinVernHwProgr : public Core::InstrCal::HwProgrammer {
		unsigned int fdAddr, feAddr;
		const double *lsb;
		const Cosmos::ConstArrayOfDouble &dflt;
	public:
		PinVernHwProgr(const char *n, unsigned int da, unsigned int ea, const double *lb= CalGOLSB, 
					   const Cosmos::ConstArrayOfDouble &df=CalGODefault):
			HwProgrammer(n), fdAddr(da), feAddr(ea), lsb(lb), dflt(df) { }
		~PinVernHwProgr() {}
		void progData(Core::Register &reg, unsigned int addr, const Cosmos::ConstArrayOfDouble &ctbl) {
			unsigned int gainValue ((static_cast<unsigned int>(static_cast<int>(ctbl[0] / lsb[0] + 0.5))) & 0xffff);       // Gain is lower 16
			unsigned int offsValue(((static_cast<unsigned int>(static_cast<int>(ctbl[1] / lsb[1] + 0.5))) & 0xffff) << 16); // Offs is upper 16.
			reg.write(addr, gainValue | offsValue);
		}
		void writeDefaultsToHw(Core::HWContext &hwc) {
			Core::Register &reg(hwc.getRegister());
			for(Core::RsrcItemIter itr(hwc.getResource()); !itr.atEnd(); ++itr) { // PerPin gainOffs values.
				reg.setResource(*itr); // Point to our resource.
				progData(reg, fdAddr, dflt); // Program FD  vernier
				progData(reg, feAddr, dflt); // Program FEA vernier
			}
		}
		void writeDataToHw(Core::HWContext &hwc, const Core::CalData::Element &element) {
			Core::Register &reg(hwc.getRegister());
			for(Core::RsrcItemIter itr(hwc.getResource()); !itr.atEnd(); ++itr) { // PerPin gainOffs values.
				reg.setResource(*itr); // Point to our resource.
				progData(reg, fdAddr, element[SampleBoardCalData::Timing::PinVernier::DELAY_FD] [itr.getInstrRelativeId()].getDArray());
				progData(reg, fdAddr, element[SampleBoardCalData::Timing::PinVernier::DELAY_FEA][itr.getInstrRelativeId()].getDArray());
			}
		}
	};
	enum { DFD_CAL= 0x380, DFEA_CAL= 0x384,  // TimingPinVern GainOffs cal registers.
		   EFD_CAL= 0x388, EFEA_CAL= 0x38C,
		   CFD_CAL= 0x390, CFEA_CAL= 0x394 };

	PinVernHwProgr pvDHwProgr("DPIN_VERN", DFD_CAL, DFEA_CAL);
	PinVernHwProgr pvEHwProgr("EPIN_VERN", EFD_CAL, EFEA_CAL);
	PinVernHwProgr pvCHwProgr("CPIN_VERN", CFD_CAL, CFEA_CAL);
}

SampleBoardCalData::Timing::PinVernier::PinVernier(Core::InstrCal::Characterizer::List &parent):
	Core::InstrCal::Branch(parent, "PinVernier"),
	drive  (branchList(), "Drive",   CalGODefault, aFmtPerPin, MAX_CHANNELS_PER_BOARD, aFmtPerDelay, DELAY_MAX, pvDHwProgr),
	enable (branchList(), "Enable",  CalGODefault, aFmtPerPin, MAX_CHANNELS_PER_BOARD, aFmtPerDelay, DELAY_MAX, pvEHwProgr),
	compare(branchList(), "Compare", CalGODefault, aFmtPerPin, MAX_CHANNELS_PER_BOARD, aFmtPerDelay, DELAY_MAX, pvCHwProgr)
{
}

//--------------------------------------
//- Timing:Deskew cal handler section:
namespace {
	const double TimingDeskewDriveDefault(0.0);
	const double TimingDeskewEnableDefault(0.0);
	const double TimingDeskewCompareDefault(0.0);
	const double TimingDeskewSlotOffsetDefault(0.0);
}

SampleBoardCalData::Timing::Deskew::Deskew(Core::InstrCal::Characterizer::List &parent):
	Core::InstrCal::Branch(parent, "Deskew"),
	drive  (branchList(), "Drive",   TimingDeskewDriveDefault,   aFmtPerPin, MAX_CHANNELS_PER_BOARD),
	enable (branchList(), "Enable",  TimingDeskewEnableDefault,  aFmtPerPin, MAX_CHANNELS_PER_BOARD),
	compare(branchList(), "Compare", TimingDeskewCompareDefault, aFmtPerPin, MAX_CHANNELS_PER_BOARD)
{
}

SampleBoardCalData::Timing::Timing(Core::InstrCal::Characterizer::List &parent):
	Core::InstrCal::Branch(parent, "Timing"),
	pinVernier      (branchList()),
	deskew          (branchList()),
	deskewSlotOffset(branchList(), "DeskewSlotOffset", TimingDeskewSlotOffsetDefault)
{
}

//--------------------------------------
// Toplevel board:
SampleBoardCalData::SampleBoardCalData(const Core::InstrumentInfo &info):
	InstrCal(info),
	factoryCal(branchList()),
	calSupport(branchList()),
	ppmu      (branchList()),
	levels    (branchList()),
	timing    (branchList())
{
	finalizeConstruction();
}

SampleBoardCalData::~SampleBoardCalData()
{
}

double SampleBoardCalData::getCalDataRevision() const
{
	return _CalDataRevision;
}

//------------------------------------------------------------------------------------------------
SampleBoardCalData &SampleBoardCalData::reference(const Core::InstrumentInfo &info, int calMode)
{
	if (!dynamic_cast<Phoenix::SampleInstr::SampleCPI*>(&info.getInstr()))
		COSMOS_THROW(Cosmos::RuntimeError, "SampleBoardCalData::instance() error", 
					 ("Instrument is not a SampleCPI instrument: "+info.getName()));

	std::lock_guard<std::recursive_mutex> lock(mtx());
	SampleBoardCalData *mycal(dynamic_cast<SampleBoardCalData*>(findCalTable(info.getSlotId())));
	bool changed(true);
	if (!mycal)
		mycal = new SampleBoardCalData(info);
	else 
		changed = (mycal->getCalMode() != calMode);

	if (changed) // <Re>load cal to enter selected calMode.
		mycal->load(calMode); // Read and fill calData structure.

	return *mycal;
}

//------------------------------------------------------------------------------------------------
