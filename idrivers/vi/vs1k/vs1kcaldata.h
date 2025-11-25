#pragma once
////////////////////////////////////////////////////////////////////////////////
// LTX-Credence 2012, Henry Benson
// VS1K calibration data interface
////////////////////////////////////////////////////////////////////////////////


////////////////////////////////////////////////////////////////////////////////
#include "vs1khdw.h"

namespace UTL
{

    // Driver class:
    class VS1K_CALDATA
    {
    public:

        VS1K_CALDATA ();

        void SetFV(const UINT slot, const double* gains, const double* offsets);
        void SetMV(const UINT slot, const double* gainsp, const double* offsetsp, const double* gainsm, const double* offsetsm);
        void SetMI(const UINT slot, const double* gains, const double* offsets);

        bool GetValidFV(const UINT slot);
        bool GetValidMV(const UINT slot);
        bool GetValidMI(const UINT slot);

        void SetValidFV(const UINT slot, const bool valid);
        void SetValidMV(const UINT slot, const bool valid);
        void SetValidMI(const UINT slot, const bool valid);

        std::string GetPartNumber(const UINT slot);
        void SetPartNumber(const UINT slot, std::string pn);

        std::string GetSerialNumber(const UINT slot);
        void SetSerialNumber(const UINT, std::string pn);

        double ApplyCalFactorsFV(const UINT slot, const UINT channel, const double voltage, const double range);
        double ApplyCalFactorsMV(const UINT slot, const UINT channel, const bool sensep, const double voltage, const double range);
        double ApplyCalFactorsMI(const UINT slot, const UINT channel, const double current, const double range);

        bool WriteCalFile (const UINT slot);
        bool ReadCalFile (const UINT slot);
        void SetBoardTemperature(const UINT slot, const double temperature);
        double GetBoardTemperature(const UINT slot);

        void SetChannelTemperature(const UINT slot, const UINT channel, const double temperature);
        double GetChannelTemperature(const UINT slot, const UINT channel);

        // Returns a pointer to the vs1k cal object singleton.
        static VS1K_CALDATA* GetVS1KCalObject (void);

    private:

        // vs1k cal object instance pointer
        static VS1K_CALDATA* pInstance;

        struct CALDATA
        {
            double fvgain[VS1K_NUM_CHANNELS][VS1K_NUM_FV_RANGES];
            double fvoffset[VS1K_NUM_CHANNELS][VS1K_NUM_FV_RANGES];
            double mvgainp[VS1K_NUM_CHANNELS][VS1K_NUM_MV_RANGES];
            double mvoffsetp[VS1K_NUM_CHANNELS][VS1K_NUM_MV_RANGES];
            double mvgainm[VS1K_NUM_CHANNELS][VS1K_NUM_MV_RANGES];
            double mvoffsetm[VS1K_NUM_CHANNELS][VS1K_NUM_MV_RANGES];
            double migain[VS1K_NUM_CHANNELS][VS1K_NUM_MI_RANGES];
            double mioffset[VS1K_NUM_CHANNELS][VS1K_NUM_MI_RANGES];
            double boardTemperature;
            double channelTemperatures[VS1K_NUM_CHANNELS];
            char partNumber[50];
            char serialNumber[50];
            bool validfv;
            bool validmv;
            bool validmi;
        };

        // FROG Somewhat wasteful, should use an index instead.
        CALDATA caldata[OEM_TOTAL_SLOTS];
    };

}
