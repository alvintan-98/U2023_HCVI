#pragma once

#include "CorrectionAlgorithm.h"

namespace UTL {
    namespace APPS {

class CoreAlgorithm : public CorrectionAlgorithm
{

public:
CoreAlgorithm();
virtual ~CoreAlgorithm();


CoreAlgorithm(const CoreAlgorithm& other) = default;
CoreAlgorithm& operator=(CoreAlgorithm const& other) = default;

CoreAlgorithm(CoreAlgorithm&& other) = default;
CoreAlgorithm& operator=(CoreAlgorithm&& other) = default;

virtual std::unique_ptr<CorrectionAlgorithm> Clone() override;

virtual FloatM CorrectWaveform(RfSubsystem &hardware, FloatM1D &iArray, FloatM1D &qArray, SignalInfo &WaveformInfo, int debug) override;


private:


};

    };
};