#ifndef  _CSC_SC_FUNCS_H_

#include <stdarg.h>
#include "CscDmd.h"

inline void bin(CSCControlFlags result, const std::string& passBin,
  const std::string& failBin, bool ignoreFail = false)
{
	if (result == PASS) {
		if (passBin.empty() == false) {
			cscExec->Bin()->set(passBin, CONTINUE);
		}
	} else {
		if (failBin.empty() == false) {
			cscExec->Bin()->set(failBin, ignoreFail == true ? CONTINUE : STOP);
		}
	}
}

inline void bin(const std::string& passBin, const std::string& failBin,
  bool ignoreFail = false)
{
	CSC_SERIAL_BLOCK_BEGIN
	bin(cscExec->Test()->getResult(), passBin, failBin, ignoreFail);
	CSC_SERIAL_BLOCK_END
}

inline void funcInit(const std::string& signal)
{
	cscTester->DCLevels()->Signal(signal)->enableComparator();
	cscTester->DCLevels()->Signal(signal)->setDriveModeHiZ();
	cscTester->DCLevels()->Signal(signal)->setForcePattern();
}

inline void funcTest(const std::string& testName, unsigned int testNumber,
  const std::string& patternExecName, const std::string& passBin,
  const std::string& failBin, const std::string& startAddr,
  const std::string& stopAddr = "",
  bool ignoreFail = false)
{
	if (testName.empty() == false) {
		cscExec->Test()->setCurrentName(testName);
	}
	if (testNumber > 0) {
		cscExec->Test()->setCurrentNumber(testNumber);
	}
	// Apply the PatternExec block (Note: Does not run the test)
	cscExec->PatternExec(patternExecName)->update(false);
	unsigned long long vectorStopAddr = 0;
	bool stopInserted = false;
	if (stopAddr.empty() == false) {
		vectorStopAddr = cscTester->PatternMemory()->getLabelAddress(
		  stopAddr);
		if ((cscTester->PatternMemory()->getSeqInstructionAtAddress(
		  vectorStopAddr) & SEQ_HALT) == 0) {
			cscTester->Seq()->insertStop(vectorStopAddr);
			stopInserted = true;
		}
	}
	try {
		cscTester->Seq()->setStartAddress(startAddr);
		cscExec->Test()->func();
	} catch (...) {
		if (stopInserted) {
			cscTester->Seq()->removeStop(vectorStopAddr);
		}
		throw;
	}
	if (stopInserted) {
		cscTester->Seq()->removeStop(vectorStopAddr);
	}
	bin(passBin, failBin, ignoreFail);
}

inline void maskOn(const char *signal, ...)
{
	cscTester->DCLevels()->Signal(signal)->disableComparator();
	va_list ap;
	va_start(ap, signal);
	while ((signal = va_arg(ap, const char *)) != 0) {
		cscTester->DCLevels()->Signal(signal)->disableComparator();
	}
	va_end(ap);
}

inline void openPERelays(const char *signal, ...)
{
	cscTester->DCLevels()->Signal(signal)->disableDriver();
	va_list ap;
	va_start(ap, signal);
	while ((signal = va_arg(ap, const char *)) != 0) {
		cscTester->DCLevels()->Signal(signal)->disableDriver();
	}
	va_end(ap);
}

inline void pinPmuSetupIFVM(const std::string& signal, double iForce,
  double vLimitLo, double vLimitHi)
{
	cscTester->PinPMU()->Signal(signal)->setForceMode(IFVM);
	double iRange = DPIN96_IRANGE_32MA;
	if (iForce >= DPIN96_IRANGE_2UA_MIN
	  && iForce <= DPIN96_IRANGE_2UA_MAX) {
		iRange = DPIN96_IRANGE_2UA;
	} else if (iForce >= DPIN96_IRANGE_8UA_MIN
	  && iForce <= DPIN96_IRANGE_8UA_MAX) {
		iRange = DPIN96_IRANGE_8UA;
	} else if (iForce >= DPIN96_IRANGE_32UA_MIN
	  && iForce <= DPIN96_IRANGE_32UA_MAX) {
		iRange = DPIN96_IRANGE_32UA;
	} else if (iForce >= DPIN96_IRANGE_128UA_MIN
	  && iForce <= DPIN96_IRANGE_128UA_MAX) {
		iRange = DPIN96_IRANGE_128UA;
	} else if (iForce >= DPIN96_IRANGE_512UA_MIN
	  && iForce <= DPIN96_IRANGE_512UA_MAX) {
		iRange = DPIN96_IRANGE_512UA;
	} else if (iForce >= DPIN96_IRANGE_2MA_MIN
	  && iForce <= DPIN96_IRANGE_2MA_MAX) {
		iRange = DPIN96_IRANGE_2MA;
	} else if (iForce >= DPIN96_IRANGE_8MA_MIN
	  && iForce <= DPIN96_IRANGE_8MA_MAX) {
		iRange = DPIN96_IRANGE_8MA;
	}
	cscTester->PinPMU()->Signal(signal)->setIForce(iForce, iRange);

	double vRange = DPIN96_VRANGE_16V;
	if ((vLimitLo >= DPIN96_VRANGE_4V_MIN
	  && vLimitLo <= DPIN96_VRANGE_4V_MAX)
	  && (vLimitHi >= DPIN96_VRANGE_4V_MIN
	  && vLimitHi <= DPIN96_VRANGE_4V_MAX)) {
		vRange = DPIN96_VRANGE_4V;
	} else if ((vLimitLo >= DPIN96_VRANGE_8V_MIN
	  && vLimitLo <= DPIN96_VRANGE_8V_PPMU_MAX)
	  && (vLimitHi >= DPIN96_VRANGE_8V_MIN
	  && vLimitHi <= DPIN96_VRANGE_8V_PPMU_MAX)) {
		vRange = DPIN96_VRANGE_8V;
	}
	cscTester->PinPMU()->Signal(signal)->setVLimitLo(vLimitLo, vRange);
	cscTester->PinPMU()->Signal(signal)->setVLimitHi(vLimitHi, vRange);

	cscTester->PinPMU()->Signal(signal)->connect();
	cscTester->PinPMU()->Signal(signal)->turnOn();
}

inline void pinPmuSetupVFIM(const std::string& signal, double vForce,
  double iLimitLo, double iLimitHi)
{
	cscTester->PinPMU()->Signal(signal)->setForceMode(VFIM);
	double vRange = DPIN96_VRANGE_16V;
	if (vForce >= DPIN96_VRANGE_4V_MIN && vForce <= DPIN96_VRANGE_4V_MAX) {
		vRange = DPIN96_VRANGE_4V;
	} else if (vForce >= DPIN96_VRANGE_8V_MIN
	  && vForce <= DPIN96_VRANGE_8V_PPMU_MAX) {
		vRange = DPIN96_VRANGE_8V;
	}
	cscTester->PinPMU()->Signal(signal)->setVForce(vForce, vRange);

	double iRange = DPIN96_IRANGE_32MA;
	if ((iLimitLo >= DPIN96_IRANGE_2UA_MIN
	  && iLimitLo <= DPIN96_IRANGE_2UA_MAX) 
	  && (iLimitHi >= DPIN96_IRANGE_2UA_MIN
	  && iLimitHi <= DPIN96_IRANGE_2UA_MAX)) {
		iRange = DPIN96_IRANGE_2UA;
	} else if ((iLimitLo >= DPIN96_IRANGE_8UA_MIN
	  && iLimitLo <= DPIN96_IRANGE_8UA_MAX)
	  && (iLimitHi >= DPIN96_IRANGE_8UA_MIN
	  && iLimitHi <= DPIN96_IRANGE_8UA_MAX)) {
		iRange = DPIN96_IRANGE_8UA;
	} else if ((iLimitLo >= DPIN96_IRANGE_32UA_MIN
	  && iLimitLo <= DPIN96_IRANGE_32UA_MAX)
	  && (iLimitHi >= DPIN96_IRANGE_32UA_MIN
	  && iLimitHi <= DPIN96_IRANGE_32UA_MAX)) {
		iRange = DPIN96_IRANGE_32UA;
	} else if ((iLimitLo >= DPIN96_IRANGE_128UA_MIN
	  && iLimitLo <= DPIN96_IRANGE_128UA_MAX)
	  && (iLimitHi >= DPIN96_IRANGE_128UA_MIN
	  && iLimitHi <= DPIN96_IRANGE_128UA_MAX)) {
		iRange = DPIN96_IRANGE_128UA;
	} else if ((iLimitLo >= DPIN96_IRANGE_512UA_MIN
	  && iLimitLo <= DPIN96_IRANGE_512UA_MAX)
	  && (iLimitHi >= DPIN96_IRANGE_512UA_MIN
	  && iLimitHi <= DPIN96_IRANGE_512UA_MAX)) {
		iRange = DPIN96_IRANGE_512UA;
	} else if ((iLimitLo >= DPIN96_IRANGE_2MA_MIN
	  && iLimitLo <= DPIN96_IRANGE_2MA_MAX)
	  && (iLimitHi >= DPIN96_IRANGE_2MA_MIN
	  && iLimitHi <= DPIN96_IRANGE_2MA_MAX)) {
		iRange = DPIN96_IRANGE_2MA;
	} else if ((iLimitLo >= DPIN96_IRANGE_8MA_MIN
	  && iLimitLo <= DPIN96_IRANGE_8MA_MAX)
	  && (iLimitHi >= DPIN96_IRANGE_8MA_MIN
	  && iLimitHi <= DPIN96_IRANGE_8MA_MAX)) {
		iRange = DPIN96_IRANGE_8MA;
	}
	cscTester->PinPMU()->Signal(signal)->setILimitLo(iLimitLo, iRange);
	cscTester->PinPMU()->Signal(signal)->setILimitHi(iLimitHi, iRange);

	cscTester->PinPMU()->Signal(signal)->connect();
	cscTester->PinPMU()->Signal(signal)->turnOn();
}

inline void pinPmuTest(const std::string& testName, unsigned int testNumber,
  const std::string& passBin, const std::string& failBin,
  const std::string& signal, CSCPinPmuTestType testType,
  bool ignoreFail = false)
{
	if (testName.empty() == false) {
		cscExec->Test()->setCurrentName(testName);
	}
	if (testNumber > 0) {
		cscExec->Test()->setCurrentNumber(testNumber);
	}
	cscExec->Test()->pinPmu(signal, testType);
	bin(passBin, failBin, ignoreFail);
}

inline void pinPmuOff(const std::string& signal)
{
	cscTester->PinPMU()->Signal(signal)->turnOff();
	cscTester->PinPMU()->Signal(signal)->disconnect();
}

inline void setDps(const std::string& signal, double vForce, double iRange,
  double iClamp)
{
	cscTester->DPS()->Signal(signal)->setVForce(vForce, DPS16_VFORCE_RANGE);
	cscTester->DPS()->Signal(signal)->setIRange(iRange);
	cscTester->DPS()->Signal(signal)->setIClamp(iClamp, DPS16_IRANGE_2A);
	cscTester->DPS()->Signal(signal)->connect();
}

#define  _CSC_SC_FUNCS_H_
#endif //_CSC_SC_FUNCS_H_
