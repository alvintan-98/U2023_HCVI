#pragma once
#include "UTL_ModDemodWaveCorrector.h"
#include <deque>

namespace UTL {
    namespace APPS {

enum class calObjectType
{
    user,
    internal
};

class CorrectionManager
{

public:
static CorrectionManager& get();

WaveCorrector* GetWaveCorrector(int correctorIndex);
IqCorrector* GetCorrector(int correctorIndex);

void SetUserObject(IqCorrector* iqPtr, int correctorIndex);

void Enable(calObjectType calType, int correctorIndex);
void Disable(int correctorIndex);

calObjectType GetCalType(int correctorIndex);

CorrectionManager(const CorrectionManager& other) = delete;
CorrectionManager& operator=(CorrectionManager const& other) = delete;

CorrectionManager(CorrectionManager&& other) = delete;
CorrectionManager& operator=(CorrectionManager&& other) = delete;


private:
    CorrectionManager();
    ~CorrectionManager();
    std::vector<calObjectType> m_enabled;
    std::vector<std::unique_ptr<WaveCorrector>> m_correctorList;
    std::vector<IqCorrector*> m_extCorrectorList;
};

    } //APPS
} //UTL