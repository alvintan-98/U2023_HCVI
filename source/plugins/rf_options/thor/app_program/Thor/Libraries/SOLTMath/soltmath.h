//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//        SOLT Library
//        Author: Ricky Setiawan
//        Release: 20200129
//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------

#pragma once

#include <Unison.h>
#include <cmath>

class Standard {
    public:
        FloatS delay, loss; 
};

class ShortStandard : public Standard {
    public:
        FloatS1D inductances;
};

class OpenStandard : public Standard {
    public:
        FloatS1D capacitances;
};

class OnePortErrorTerms {
    public:
        FloatM1D e00, e11, e10e01; 
        
        OnePortErrorTerms();
};

class TwoPortsErrorTerms {
    public:
        FloatM1D e30, e_03, e22, e10e32, e_23e_01, e_11; 
        
        TwoPortsErrorTerms();
};

class SoltMath {
    private:
        ShortStandard shortStandard;
        OpenStandard openStandard;
        Standard throughStandard;
        
        FloatS1D CalculateShortReflCoef(const FloatS &rfFreq) const;
        FloatS1D CalculateOpenReflCoef(const FloatS &rfFreq) const;
        FloatS1D CalculateThroughTransCoef(const FloatS &rfFreq) const;
        void AddOffsetLossDelay(FloatS1D & reflCoef, const FloatS &frequency, const FloatS &offsetLoss, const FloatS &offsetDelay) const;
        FloatM1D DeterminantComplexMatrixThreeByThree(FloatM3D &matrix) const;
        FloatM3D InverseComplexMatrixThreeByThree(FloatM3D &inputMatrix) const;
        FloatM3D ComplexMatrixMultiplication(FloatM3D &firstMatrix, FloatM3D &secondMatrix) const;
    public:
        void SetShortStandard(const FloatS &L0, const FloatS &L1, const FloatS &L2, const FloatS &L3, const FloatS &delay, const FloatS &loss);
        void GetShortStandard(FloatS1D& inductances, FloatS& delay, FloatS& loss) const;
        void SetOpenStandard(const FloatS &C0, const FloatS &C1, const FloatS &C2, const FloatS &C3, const FloatS &delay, const FloatS &loss);
        void GetOpenStandard(FloatS1D& capacitances, FloatS& delay, FloatS& loss) const;
        void SetThroughStandard(const FloatS& delay, const FloatS& loss);
        void GetThroughStandard(FloatS& delay, FloatS& loss) const;
        OnePortErrorTerms CalculateOnePortErrorTerms(const FloatS1D &shortReflCoef, const FloatS1D &openReflCoef, const FloatM1D &shortMeas, const FloatM1D &openMeas, \
            const FloatM1D &loadMeas) const;
        OnePortErrorTerms CalculateOnePortErrorTerms(const FloatS &rfFreq, const FloatM1D &shortMeas, const FloatM1D &openMeas, const FloatM1D &loadMeas) const;
        TwoPortsErrorTerms CalculateTwoPortsErrorTerms(const FloatS1D &shortReflCoef, const FloatS1D &openReflCoef, const FloatS1D &throughStandardSParam, \
            const FloatM1D &leakage21, const FloatM1D &leakage12, const FloatM1D &sParamThrough, const OnePortErrorTerms &port1ErrorTerms, const OnePortErrorTerms &port2ErrorTerms) const;
        TwoPortsErrorTerms CalculateTwoPortsErrorTerms(const FloatS &rfFreq, const FloatS1D &throughTransCoef, const FloatM1D &leakage21, \
            const FloatM1D &leakage12, const FloatM1D &sParamThrough, const OnePortErrorTerms &port1ErrorTerms, const OnePortErrorTerms &port2ErrorTerms) const;
        TwoPortsErrorTerms CalculateTwoPortsErrorTerms(const FloatS &rfFreq, const FloatM1D &leakage21, const FloatM1D &leakage12, const FloatM1D &sParamThrough, \
            const OnePortErrorTerms &port1ErrorTerms, const OnePortErrorTerms &port2ErrorTerms) const;
        FloatM1D DeembedOnePortMeasurement(const FloatM1D &s11Raw, OnePortErrorTerms &onePortErrorTerms) const;
        FloatM1D DeembedTwoPortsMeasurement(const FloatM1D &sParamRaw, OnePortErrorTerms &port1ErrorTerms, OnePortErrorTerms &port2ErrorTerms, \
            TwoPortsErrorTerms twoPortsErrorTerms) const; 
};

extern SoltMath SOLTMATH;
