#pragma once
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// derived from rf_lb_enr.h 2019-01-03 tpetrov
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#include "rf_lb_main.h"

namespace RFS
{
    /// Loads and stores noise source ENR calfactors
    /// It's a vector of frequency/enr pairs
    class RF32AutoCal_ENR : public LB_ENR {
        typedef std::pair<double, double> FreqEnr;
        std::vector<FreqEnr> _table;
        std::string _SN;
        void _forceCompileErrorIfNotDefined() {}
    public:
        RF32AutoCal_ENR();
        ~RF32AutoCal_ENR();

        /// Load the noise source cal factors file from the given path
        bool Load(const std::string&);
        /// Return the ENR for a given frequency as a ratio (not dB)
        double GetENR(double freq) const;
        
        /// Return the noise source serial number
        const std::string& GetSN() const { return _SN;}

        RF32AutoCal_ENR(const RF32AutoCal_ENR&) = delete; // No copies
        RF32AutoCal_ENR &operator=(const RF32AutoCal_ENR&) = delete; // No assignment
    };
}
