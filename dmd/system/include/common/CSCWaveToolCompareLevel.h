#ifndef _CSCWaveToolCompareLevel_h_
#define _CSCWaveToolCompareLevel_h_

#include <string>
#include "CSCBasicTypes.h"

class CSCWaveToolCompareLevel {
public:
    CSCWaveToolCompareLevel(const std::string &signal, double hi, double lo, double range) :m_signal (signal), 
            m_hi(hi), m_lo(lo), m_range(range) {}
    CSCWaveToolCompareLevel(csc::SignalID signal, double hi, double lo, double range) :m_sigId (signal),
                        m_hi(hi), m_lo(lo), m_range(range) {}
    CSCWaveToolCompareLevel() {}
    ~CSCWaveToolCompareLevel() {}
    void setSignal(const std::string &signal) { m_signal = signal; }
    void setSignalID(csc::SignalID sigId) { m_sigId = sigId; }
    std::string getSignalName() const { return m_signal; }
    csc::SignalID getSignalID() { return m_sigId; }
    void setCompareLevels(double hi, double lo, double range) { m_hi = hi; m_lo = lo; m_range = range; }
    void getCompareLevels(double &hi, double &lo, double &range) const { hi = m_hi; lo = m_lo;range = m_range; }

private:
    std::string m_signal;
    csc::SignalID m_sigId;
    double m_hi;
    double m_lo;
    double m_range;
};
#endif
