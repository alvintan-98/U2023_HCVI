#pragma once
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// rf32AutoCal loadboard calfactors.
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2018-05-03 jfulco
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#include "rf_lb_main.h"

namespace RFS
{
    class AutoCal_Factors : public LB_FACTORS {
        void _forceCompileErrorIfNotDefined() {}
    public:
        AutoCal_Factors();
        ~AutoCal_Factors();
      
        static int factorsPerMode(UTL::RF_AUTOCAL_CONNECT_MODE);
        static bool isEdvt(const std::string&, UTL::RF_AUTOCAL_CONNECT_MODE, const std::vector< std::pair<int,int> >&, int, int);

        bool Init(const std::string &path, const std::vector<UTL::RF_AUTOCAL_CONNECT_MODE>&, const std::vector< std::pair<int,int> >&, int, int);
        SPFrequencies GetCharacterization(UTL::RF_AUTOCAL_CONNECT_MODE, int* numCharFactors, int port1, int port2, double f1, double f2);
        int GetCharacterizationNumPoints(UTL::RF_AUTOCAL_CONNECT_MODE, int* num_factors, int port1, int port2, double f1, double f2);

        AutoCal_Factors(const AutoCal_Factors&) = delete; // No copies
        AutoCal_Factors &operator=(const AutoCal_Factors&) = delete; // No assignment

    private:
        SPData _factors[11];
    };
}
