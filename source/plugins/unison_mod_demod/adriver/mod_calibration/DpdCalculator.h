#pragma once 

#include <complex> 
#include <vector>

namespace UTL {
    namespace APPS {
    struct DpdInfo
    {
        std::vector<std::complex<double>> coefficients;
        int polyOrder;
        int memoryOrder;
        int crossTermDegree;
        int crossTermMemory;
    };
    
    using vectComplex = std::vector<std::complex<double>>;
    using matrixComplex = std::vector<vectComplex>;
    
    DpdInfo MemoryPolynomialFit(const vectComplex &xvals, const vectComplex &yvals, const int trainingLength, const int degree, const int memorylength, const int crossTermDegree, const int crossTermMemory, const int offsetSamples);      
                                    
    void DpdApplyPredistortion(vectComplex &xvals, DpdInfo &settings);
    
    
    };
};
