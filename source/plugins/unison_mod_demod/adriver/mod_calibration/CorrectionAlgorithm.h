#pragma once

#include <Unison.h>
#include "RfSubsystem.h"
#include "SignalInfo.h"

namespace UTL {
    namespace APPS {

class CorrectionAlgorithm
{

public:
CorrectionAlgorithm();
virtual ~CorrectionAlgorithm();


CorrectionAlgorithm(const CorrectionAlgorithm& other) = default;
CorrectionAlgorithm& operator=(CorrectionAlgorithm const& other) = default;

CorrectionAlgorithm(CorrectionAlgorithm&& other) = default;
CorrectionAlgorithm& operator=(CorrectionAlgorithm&& other) = default;

virtual std::unique_ptr<CorrectionAlgorithm> Clone() = 0;

virtual FloatM CorrectWaveform(RfSubsystem &hardware, FloatM1D &iArray, FloatM1D &qArray, SignalInfo &WaveformInfo, int debug) = 0;

private:


};

    };
};