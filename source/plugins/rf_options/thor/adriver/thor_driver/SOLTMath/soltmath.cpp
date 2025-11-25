/*************************************************************************\
* (c) Copyright 2019-2019, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu.                   *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "soltmath.h"
#include "Source/IDrivers/Multipliers.h"  // should be last

using namespace LTXC;

double zr[2] = {50, 0};
FloatS1D Zr(zr);

double unity[2] = {1, 0};
FloatS1D Unity(unity);

OnePortErrorTerms::OnePortErrorTerms()
{
    e00.Resize(2);
    e11.Resize(2);
    e10e01.Resize(2);
}

TwoPortsErrorTerms::TwoPortsErrorTerms()
{
    e30.Resize(2);
    e_03.Resize(2);
    e22.Resize(2);
    e10e32.Resize(2);
    e_11.Resize(2);
    e_23e_01.Resize(2);
}

SoltMath *SoltMath::getInstance()
{
    static SoltMath *instance = 0;
    if (instance == 0)
        instance = new SoltMath();
    return instance;
}

SoltMath::SoltMath()
{
}

void SoltMath::SetShortStandard(const FloatS &L0, const FloatS &L1, const FloatS &L2, const FloatS &L3, const FloatS &delay, const FloatS &loss)
{
    double inductances[4] = {L0, L1, L2, L3};
    shortStandard.inductances = inductances;
    shortStandard.delay = delay;
    shortStandard.loss = loss;
}

void SoltMath::GetShortStandard(FloatS1D& inductances, FloatS& delay, FloatS& loss) const
{
    inductances = shortStandard.inductances;
    delay = shortStandard.delay;
    loss = shortStandard.loss;
}

void SoltMath::SetOpenStandard(const FloatS &C0, const FloatS &C1, const FloatS &C2, const FloatS &C3, const FloatS &delay, const FloatS &loss)
{
    double capacitances[4] = {C0, C1, C2, C3};
    openStandard.capacitances = capacitances;
    openStandard.delay = delay;
    openStandard.loss = loss;
}

void SoltMath::GetOpenStandard(FloatS1D& capacitances, FloatS& delay, FloatS& loss) const
{
    capacitances = openStandard.capacitances;
    delay = openStandard.delay;
    loss = openStandard.loss;
}

void SoltMath::SetThroughStandard(const FloatS& delay, const FloatS& loss)
{
    throughStandard.delay = delay;
    throughStandard.loss = loss;
}

void SoltMath::GetThroughStandard(FloatS& delay, FloatS& loss) const
{
    delay = throughStandard.delay;
    loss = throughStandard.loss;
}

void SoltMath::AddOffsetLossDelay(FloatS1D & reflCoef, const FloatS &frequency, const FloatS &offsetLoss, const FloatS &offsetDelay) const
{
    FloatS alphaLength = ((offsetLoss * offsetDelay) / (2 * 50)) * MATH.Sqrt(frequency/1e9);
    FloatS betaLength = 2 * M_PI * frequency * offsetDelay + alphaLength;
    double gammalength[2] = {alphaLength, betaLength};
    FloatS1D gammaLength(gammalength);
    
    double temp[2] = {1, -1};
    FloatS1D Temp(temp);
    FloatS1D Zc = Zr + Temp * (offsetLoss / (4 * M_PI * frequency)) * MATH.Sqrt(frequency/1e9);
    FloatS1D refl1(MATH.ComplexDivide((Zc - Zr), (Zc + Zr)));
    
    double expalphalength[2] = {MATH.Pow(M_E, -2.0 * alphaLength), 0};
    FloatS1D expAlphaLength(expalphalength);
    double expbetalength[2] = {MATH.Cos(2.0 * betaLength), -1.0 * MATH.Sin(2.0 * betaLength)};
    FloatS1D expBetaLength(expbetalength);
    FloatS1D expGammaLength(MATH.ComplexMultiply(expAlphaLength, expBetaLength));
    
    FloatS1D numerator(MATH.ComplexMultiply(refl1, (Unity - expGammaLength - MATH.ComplexMultiply(refl1, reflCoef))) + \
        MATH.ComplexMultiply(expGammaLength, reflCoef));
    FloatS1D denumerator(Unity - MATH.ComplexMultiply(refl1, (MATH.ComplexMultiply(expGammaLength, refl1) + \
        MATH.ComplexMultiply(reflCoef, (Unity - expGammaLength)))));
    reflCoef = MATH.ComplexDivide(numerator, denumerator);
}

FloatS1D SoltMath::CalculateShortReflCoef(const FloatS &rfFreq) const
{
    double Ls = shortStandard.inductances[0] + (shortStandard.inductances[1] * rfFreq) + (shortStandard.inductances[2] * MATH.Pow(rfFreq, 2.0)) + \
        (shortStandard.inductances[3] * MATH.Pow(rfFreq, 3.0));
    double zs[2] = {0, 2 * M_PI * rfFreq * Ls};
    FloatS1D Zs(zs);
    FloatS1D shortRefl = MATH.ComplexDivide((Zs - Zr), (Zs + Zr));
    AddOffsetLossDelay(shortRefl, rfFreq, shortStandard.loss, shortStandard.delay);
  
    return shortRefl;
}

FloatS1D SoltMath::CalculateOpenReflCoef(const FloatS &rfFreq) const
{
    double Co = openStandard.capacitances[0] + (openStandard.capacitances[1] * rfFreq) + (openStandard.capacitances[2] * MATH.Pow(rfFreq, 2.0)) + \
        (openStandard.capacitances[3] * MATH.Pow(rfFreq, 3.0));
    double zo[2] = {0, -1.0 / (2 * M_PI * rfFreq * Co)};
    FloatS1D Zo(zo);
    FloatS1D openRefl = MATH.ComplexDivide((Zo - Zr), (Zo + Zr));
    AddOffsetLossDelay(openRefl, rfFreq, openStandard.loss, openStandard.delay);
   
    return openRefl;
}

FloatS1D SoltMath::CalculateThroughTransCoef(const FloatS &rfFreq) const
{
    FloatS1D throughTransCoef(2);
    FloatS alphaLength = ((throughStandard.loss * throughStandard.delay) / (2 * 50)) * MATH.Sqrt(rfFreq / 1 GHz);
    FloatS betaLength = (throughStandard.delay * rfFreq) * (2 * M_PI) ;
    double expalphalength[2] = {MATH.Pow(M_E, -1.0 * alphaLength), 0};
    FloatS1D expAlphaLength(expalphalength);
    double expbetalength[2] = {MATH.Cos(betaLength), -1.0 * MATH.Sin(betaLength)};
    FloatS1D expBetaLength(expbetalength);
    FloatS1D expGammaLength(MATH.ComplexMultiply(expAlphaLength, expBetaLength));
    throughTransCoef = expGammaLength;
    
    return throughTransCoef;
}

FloatM1D SoltMath::DeterminantComplexMatrixThreeByThree(FloatM3D &matrix) const
{
   FloatM1D determinant = 
      MATH.ComplexMultiply(matrix[0][0], MATH.ComplexMultiply(matrix[1][1], matrix[2][2]) - MATH.ComplexMultiply(matrix[1][2], matrix[2][1])) + 
      MATH.ComplexMultiply(matrix[0][1], MATH.ComplexMultiply(matrix[1][2], matrix[2][0]) - MATH.ComplexMultiply(matrix[1][0], matrix[2][2])) + 
      MATH.ComplexMultiply(matrix[0][2], MATH.ComplexMultiply(matrix[1][0], matrix[2][1]) - MATH.ComplexMultiply(matrix[1][1], matrix[2][0]));
   
   return determinant;
}

FloatM3D SoltMath::InverseComplexMatrixThreeByThree(FloatM3D &inputMatrix) const
{
    FloatM1D determinant = DeterminantComplexMatrixThreeByThree(inputMatrix);  
    if (SYS.TesterSimulated()) {
        determinant = -1.0;
    }

    FloatM3D outputMatrix(3, 3, 2);
    outputMatrix.SetValue(0, 0, MATH.ComplexDivide(MATH.ComplexMultiply(inputMatrix[1][1], inputMatrix[2][2]) - MATH.ComplexMultiply(inputMatrix[1][2], inputMatrix[2][1]), determinant));
    outputMatrix.SetValue(0, 1, MATH.ComplexDivide(MATH.ComplexMultiply(inputMatrix[0][2], inputMatrix[2][1]) - MATH.ComplexMultiply(inputMatrix[0][1], inputMatrix[2][2]), determinant));
    outputMatrix.SetValue(0, 2, MATH.ComplexDivide(MATH.ComplexMultiply(inputMatrix[0][1], inputMatrix[1][2]) - MATH.ComplexMultiply(inputMatrix[0][2], inputMatrix[1][1]), determinant));
    outputMatrix.SetValue(1, 0, MATH.ComplexDivide(MATH.ComplexMultiply(inputMatrix[1][2], inputMatrix[2][0]) - MATH.ComplexMultiply(inputMatrix[1][0], inputMatrix[2][2]), determinant));
    outputMatrix.SetValue(1, 1, MATH.ComplexDivide(MATH.ComplexMultiply(inputMatrix[0][0], inputMatrix[2][2]) - MATH.ComplexMultiply(inputMatrix[0][2], inputMatrix[2][0]), determinant));
    outputMatrix.SetValue(1, 2, MATH.ComplexDivide(MATH.ComplexMultiply(inputMatrix[0][2], inputMatrix[1][0]) - MATH.ComplexMultiply(inputMatrix[0][0], inputMatrix[1][2]), determinant));
    outputMatrix.SetValue(2, 0, MATH.ComplexDivide(MATH.ComplexMultiply(inputMatrix[1][0], inputMatrix[2][1]) - MATH.ComplexMultiply(inputMatrix[1][1], inputMatrix[2][0]), determinant));
    outputMatrix.SetValue(2, 1, MATH.ComplexDivide(MATH.ComplexMultiply(inputMatrix[0][1], inputMatrix[2][0]) - MATH.ComplexMultiply(inputMatrix[0][0], inputMatrix[2][1]), determinant));
    outputMatrix.SetValue(2, 2, MATH.ComplexDivide(MATH.ComplexMultiply(inputMatrix[0][0], inputMatrix[1][1]) - MATH.ComplexMultiply(inputMatrix[0][1], inputMatrix[1][0]), determinant));
    
    return outputMatrix;
}

FloatM3D SoltMath::ComplexMatrixMultiplication(FloatM3D &firstMatrix, FloatM3D &secondMatrix) const
{
    IntS rowSize = firstMatrix.GetSize(3);
    IntS columnSize = secondMatrix.GetSize(2);
    FloatM3D outputMatrix(rowSize, columnSize, 2);
    for (IntS rowIndex = 0; rowIndex < rowSize; ++rowIndex) {
        for (IntS columnIndex = 0; columnIndex < columnSize; ++columnIndex) {
            FloatM1D tempResult(2, 0);
            for (IntS varIndex = 0; varIndex < firstMatrix.GetSize(2); ++varIndex) {
                tempResult += MATH.ComplexMultiply(firstMatrix[rowIndex][varIndex], secondMatrix[varIndex][columnIndex]);
            }
            outputMatrix.SetValue(rowIndex, columnIndex, tempResult);
        }
    }   
    return outputMatrix;
}

OnePortErrorTerms SoltMath::CalculateOnePortErrorTerms(const FloatS1D &shortReflCoef, const FloatS1D &openReflCoef, const FloatM1D &shortMeas, const FloatM1D &openMeas, \
const FloatM1D &loadMeas) const
{
    OnePortErrorTerms onePortErrorTerms;

    FloatS1D loadReflCoef(2, 0);
    
    FloatM3D firstMatrix(3, 3, 2, 0);
    firstMatrix.SetValue(0, 0, Unity);
    firstMatrix.SetValue(0, 1, MATH.ComplexMultiply(shortReflCoef, shortMeas));
    firstMatrix.SetValue(0, 2, -1.0 * shortReflCoef);
    firstMatrix.SetValue(1, 0, Unity);
    firstMatrix.SetValue(1, 1, MATH.ComplexMultiply(openReflCoef, openMeas));
    firstMatrix.SetValue(1, 2, -1.0 * openReflCoef);
    firstMatrix.SetValue(2, 0, Unity);
    firstMatrix.SetValue(2, 1, MATH.ComplexMultiply(loadReflCoef, loadMeas));
    firstMatrix.SetValue(2, 2, loadReflCoef);
    
    FloatM3D secondMatrix(3, 1, 2);
    secondMatrix.SetValue(0, 0, shortMeas);
    secondMatrix.SetValue(1, 0, openMeas);
    secondMatrix.SetValue(2, 0, loadMeas);

    FloatM3D firstMatrixInversed = InverseComplexMatrixThreeByThree(firstMatrix);
    
    FloatM3D onePortErrorFactorsMatrix = ComplexMatrixMultiplication(firstMatrixInversed, secondMatrix);
    
    onePortErrorTerms.e00 = onePortErrorFactorsMatrix[0][0];
    onePortErrorTerms.e11 = onePortErrorFactorsMatrix[1][0];
    onePortErrorTerms.e10e01 = MATH.ComplexMultiply(onePortErrorTerms.e00, onePortErrorTerms.e11) - onePortErrorFactorsMatrix[2][0];
    
    return onePortErrorTerms;
}

OnePortErrorTerms SoltMath::CalculateOnePortErrorTerms(const FloatS1D &shortReflCoef, const FloatS1D &openReflCoef, const FloatS1D &loadReflCoef, const FloatM1D &shortMeas, const FloatM1D &openMeas, \
const FloatM1D &loadMeas) const
{
    OnePortErrorTerms onePortErrorTerms;
    
    FloatM3D firstMatrix(3, 3, 2, 0);
    firstMatrix.SetValue(0, 0, Unity);
    firstMatrix.SetValue(0, 1, MATH.ComplexMultiply(shortReflCoef, shortMeas));
    firstMatrix.SetValue(0, 2, -1.0 * shortReflCoef);
    firstMatrix.SetValue(1, 0, Unity);
    firstMatrix.SetValue(1, 1, MATH.ComplexMultiply(openReflCoef, openMeas));
    firstMatrix.SetValue(1, 2, -1.0 * openReflCoef);
    firstMatrix.SetValue(2, 0, Unity);
    firstMatrix.SetValue(2, 1, MATH.ComplexMultiply(loadReflCoef, loadMeas));
    firstMatrix.SetValue(2, 2, -1*loadReflCoef);
    
    FloatM3D secondMatrix(3, 1, 2);
    secondMatrix.SetValue(0, 0, shortMeas);
    secondMatrix.SetValue(1, 0, openMeas);
    secondMatrix.SetValue(2, 0, loadMeas);

    FloatM3D firstMatrixInversed = InverseComplexMatrixThreeByThree(firstMatrix);
    
    FloatM3D onePortErrorFactorsMatrix = ComplexMatrixMultiplication(firstMatrixInversed, secondMatrix);
    
    onePortErrorTerms.e00 = onePortErrorFactorsMatrix[0][0];
    onePortErrorTerms.e11 = onePortErrorFactorsMatrix[1][0];
    onePortErrorTerms.e10e01 = MATH.ComplexMultiply(onePortErrorTerms.e00, onePortErrorTerms.e11) - onePortErrorFactorsMatrix[2][0];
    
    return onePortErrorTerms;
}

OnePortErrorTerms SoltMath::CalculateOnePortErrorTerms(const FloatS &rfFreq, const FloatM1D &shortMeas, const FloatM1D &openMeas, const FloatM1D &loadMeas) const
{
    OnePortErrorTerms onePortErrorTerms;

    FloatS1D shortReflCoef = CalculateShortReflCoef(rfFreq);
    FloatS1D openReflCoef = CalculateOpenReflCoef(rfFreq);
    FloatS1D loadReflCoef(2, 0);
    
    FloatM3D firstMatrix(3, 3, 2, 0);
    firstMatrix.SetValue(0, 0, Unity);
    firstMatrix.SetValue(0, 1, MATH.ComplexMultiply(shortReflCoef, shortMeas));
    firstMatrix.SetValue(0, 2, -1.0 * shortReflCoef);
    firstMatrix.SetValue(1, 0, Unity);
    firstMatrix.SetValue(1, 1, MATH.ComplexMultiply(openReflCoef, openMeas));
    firstMatrix.SetValue(1, 2, -1.0 * openReflCoef);
    firstMatrix.SetValue(2, 0, Unity);
    firstMatrix.SetValue(2, 1, MATH.ComplexMultiply(loadReflCoef, loadMeas));
    firstMatrix.SetValue(2, 2, loadReflCoef);
    
    FloatM3D secondMatrix(3, 1, 2);
    secondMatrix.SetValue(0, 0, shortMeas);
    secondMatrix.SetValue(1, 0, openMeas);
    secondMatrix.SetValue(2, 0, loadMeas);

    FloatM3D firstMatrixInversed = InverseComplexMatrixThreeByThree(firstMatrix);
    
    FloatM3D onePortErrorFactorsMatrix = ComplexMatrixMultiplication(firstMatrixInversed, secondMatrix);
    
    onePortErrorTerms.e00 = onePortErrorFactorsMatrix[0][0];
    onePortErrorTerms.e11 = onePortErrorFactorsMatrix[1][0];
    onePortErrorTerms.e10e01 = MATH.ComplexMultiply(onePortErrorTerms.e00, onePortErrorTerms.e11) - onePortErrorFactorsMatrix[2][0];
    
    return onePortErrorTerms;
}

TwoPortsErrorTerms SoltMath::CalculateTwoPortsErrorTerms(const FloatS1D &shortReflCoef, const FloatS1D &openReflCoef, const FloatS1D &throughStandardSParam, \
    const FloatM1D &leakage21, const FloatM1D &leakage12, const FloatM1D &sParamThrough, const OnePortErrorTerms &port1ErrorTerms, const OnePortErrorTerms &port2ErrorTerms) const
{
    TwoPortsErrorTerms twoPortsErrorTerms;
    
    FloatM1D S11M = sParamThrough.Slice(0, 1);
    FloatM1D S21M = sParamThrough.Slice(2, 3);
    FloatM1D S12M = sParamThrough.Slice(4, 5);
    FloatM1D S22M = sParamThrough.Slice(6, 7);
    
    FloatM1D S11 = throughStandardSParam.Slice(0, 1);
    FloatM1D S21 = throughStandardSParam.Slice(2, 3);
    FloatM1D S12 = throughStandardSParam.Slice(4, 5);
    FloatM1D S22 = throughStandardSParam.Slice(6, 7);
    FloatM1D SDeterminant = MATH.ComplexMultiply(S11, S22) - MATH.ComplexMultiply(S21, S12);
   
    FloatS1D loadReflCoef(2, 0);
    
    twoPortsErrorTerms.e30 = leakage21;
    twoPortsErrorTerms.e_03 = leakage12;
    if (!SYS.TesterSimulated()) {
        twoPortsErrorTerms.e22 = MATH.ComplexDivide((S11M - MATH.ComplexMultiply(MATH.ComplexMultiply(S11M, port1ErrorTerms.e11), S11) - port1ErrorTerms.e00 + \
            MATH.ComplexMultiply(MATH.ComplexMultiply(port1ErrorTerms.e00, port1ErrorTerms.e11), S11) - MATH.ComplexMultiply(S11, port1ErrorTerms.e10e01)), \
            (MATH.ComplexMultiply(S11M, S22) + MATH.ComplexMultiply(MATH.ComplexMultiply(port1ErrorTerms.e00, port1ErrorTerms.e11), SDeterminant) - \
            MATH.ComplexMultiply(SDeterminant, port1ErrorTerms.e10e01) - MATH.ComplexMultiply(MATH.ComplexMultiply(S11M, port1ErrorTerms.e11), SDeterminant) - \
            MATH.ComplexMultiply(port1ErrorTerms.e00, S22)));
        twoPortsErrorTerms.e10e32 = MATH.ComplexDivide(MATH.ComplexMultiply((S21M - twoPortsErrorTerms.e30), (Unity - MATH.ComplexMultiply(port1ErrorTerms.e11, S11) - \
            MATH.ComplexMultiply(twoPortsErrorTerms.e22, S22) + MATH.ComplexMultiply(MATH.ComplexMultiply(port1ErrorTerms.e11, twoPortsErrorTerms.e22), SDeterminant))), S21);
        twoPortsErrorTerms.e_11 = MATH.ComplexDivide((S22M - MATH.ComplexMultiply(MATH.ComplexMultiply(S22M, port2ErrorTerms.e11), S22) - port2ErrorTerms.e00 + \
            MATH.ComplexMultiply(MATH.ComplexMultiply(port2ErrorTerms.e00, port2ErrorTerms.e11), S22) - MATH.ComplexMultiply(S22, port2ErrorTerms.e10e01)), \
            (MATH.ComplexMultiply(S22M, S11) + MATH.ComplexMultiply(MATH.ComplexMultiply(port2ErrorTerms.e00, port2ErrorTerms.e11), SDeterminant) - \
            MATH.ComplexMultiply(SDeterminant, port2ErrorTerms.e10e01) - MATH.ComplexMultiply(MATH.ComplexMultiply(S22M, port2ErrorTerms.e11), SDeterminant) - \
            MATH.ComplexMultiply(port2ErrorTerms.e00, S11)));
        twoPortsErrorTerms.e_23e_01 = MATH.ComplexDivide(MATH.ComplexMultiply((S12M - twoPortsErrorTerms.e_03), (Unity - MATH.ComplexMultiply(port2ErrorTerms.e11, S22) - \
            MATH.ComplexMultiply(twoPortsErrorTerms.e_11, S11) + MATH.ComplexMultiply(MATH.ComplexMultiply(port2ErrorTerms.e11, twoPortsErrorTerms.e_11), SDeterminant))) , S12);
    }

    return twoPortsErrorTerms;
}

TwoPortsErrorTerms SoltMath::CalculateTwoPortsErrorTerms(const FloatS &rfFreq, const FloatS1D &throughTransCoef, const FloatM1D &leakage21, \
    const FloatM1D &leakage12, const FloatM1D &sParamThrough, const OnePortErrorTerms &port1ErrorTerms, const OnePortErrorTerms &port2ErrorTerms) const
{
    TwoPortsErrorTerms twoPortsErrorTerms;
    
    FloatM1D S11M = sParamThrough.Slice(0, 1);
    FloatM1D S21M = sParamThrough.Slice(2, 3);
    FloatM1D S12M = sParamThrough.Slice(4, 5);
    FloatM1D S22M = sParamThrough.Slice(6, 7);
    
    FloatS1D shortReflCoef = CalculateShortReflCoef(rfFreq);
    FloatS1D openReflCoef = CalculateOpenReflCoef(rfFreq);
    FloatS1D loadReflCoef(2, 0);
    
    twoPortsErrorTerms.e30 = leakage21;
    twoPortsErrorTerms.e_03 = leakage12;
    if (!SYS.TesterSimulated()) {
        twoPortsErrorTerms.e22 = MATH.ComplexDivide((S11M - port1ErrorTerms.e00), MATH.ComplexMultiply(MATH.ComplexMultiply(throughTransCoef, throughTransCoef), \
            (port1ErrorTerms.e10e01 + MATH.ComplexMultiply(S11M, port1ErrorTerms.e11) - MATH.ComplexMultiply(port1ErrorTerms.e00, port1ErrorTerms.e11))));
        twoPortsErrorTerms.e10e32 = MATH.ComplexDivide(MATH.ComplexMultiply((S21M - twoPortsErrorTerms.e30), (Unity - \
            MATH.ComplexMultiply(MATH.ComplexMultiply(port1ErrorTerms.e11, twoPortsErrorTerms.e22), MATH.ComplexMultiply(throughTransCoef, throughTransCoef)))), \
            throughTransCoef);
        twoPortsErrorTerms.e_11 = MATH.ComplexDivide((S22M - port2ErrorTerms.e00), MATH.ComplexMultiply(MATH.ComplexMultiply(throughTransCoef, throughTransCoef), \
            (port2ErrorTerms.e10e01 + MATH.ComplexMultiply(S22M, port2ErrorTerms.e11) - MATH.ComplexMultiply(port2ErrorTerms.e00, port2ErrorTerms.e11))));
        twoPortsErrorTerms.e_23e_01 = MATH.ComplexDivide(MATH.ComplexMultiply((S12M - twoPortsErrorTerms.e_03), (Unity - \
            MATH.ComplexMultiply(MATH.ComplexMultiply(port2ErrorTerms.e11, twoPortsErrorTerms.e_11), MATH.ComplexMultiply(throughTransCoef, throughTransCoef)))), \
            throughTransCoef);
    }

    return twoPortsErrorTerms;
}

TwoPortsErrorTerms SoltMath::CalculateTwoPortsErrorTerms(const FloatS &rfFreq, const FloatM1D &leakage21, const FloatM1D &leakage12, const FloatM1D &sParamThrough, \
    const OnePortErrorTerms &port1ErrorTerms, const OnePortErrorTerms &port2ErrorTerms) const
{
    TwoPortsErrorTerms twoPortsErrorTerms;
    
    FloatM1D S11M = sParamThrough.Slice(0, 1);
    FloatM1D S21M = sParamThrough.Slice(2, 3);
    FloatM1D S12M = sParamThrough.Slice(4, 5);
    FloatM1D S22M = sParamThrough.Slice(6, 7);
    
    FloatS1D shortReflCoef = CalculateShortReflCoef(rfFreq);
    FloatS1D openReflCoef = CalculateOpenReflCoef(rfFreq);
    FloatS1D loadReflCoef(2, 0);
    FloatS1D throughTransCoef = CalculateThroughTransCoef(rfFreq);
    
    twoPortsErrorTerms.e30 = leakage21;
    twoPortsErrorTerms.e_03 = leakage12;
    if (!SYS.TesterSimulated()) {
        twoPortsErrorTerms.e22 = MATH.ComplexDivide((S11M - port1ErrorTerms.e00), MATH.ComplexMultiply(MATH.ComplexMultiply(throughTransCoef, throughTransCoef), \
            (port1ErrorTerms.e10e01 + MATH.ComplexMultiply(S11M, port1ErrorTerms.e11) - MATH.ComplexMultiply(port1ErrorTerms.e00, port1ErrorTerms.e11))));
        twoPortsErrorTerms.e10e32 = MATH.ComplexDivide(MATH.ComplexMultiply((S21M - twoPortsErrorTerms.e30), (Unity - \
            MATH.ComplexMultiply(MATH.ComplexMultiply(port1ErrorTerms.e11, twoPortsErrorTerms.e22), MATH.ComplexMultiply(throughTransCoef, throughTransCoef)))), \
            throughTransCoef);
        twoPortsErrorTerms.e_11 = MATH.ComplexDivide((S22M - port2ErrorTerms.e00), MATH.ComplexMultiply(MATH.ComplexMultiply(throughTransCoef, throughTransCoef), \
            (port2ErrorTerms.e10e01 + MATH.ComplexMultiply(S22M, port2ErrorTerms.e11) - MATH.ComplexMultiply(port2ErrorTerms.e00, port2ErrorTerms.e11))));
        twoPortsErrorTerms.e_23e_01 = MATH.ComplexDivide(MATH.ComplexMultiply((S12M - twoPortsErrorTerms.e_03), (Unity - \
            MATH.ComplexMultiply(MATH.ComplexMultiply(port2ErrorTerms.e11, twoPortsErrorTerms.e_11), MATH.ComplexMultiply(throughTransCoef, throughTransCoef)))), \
            throughTransCoef);
    }

    return twoPortsErrorTerms;
}

FloatM1D SoltMath::DeembedOnePortMeasurement(const FloatM1D &s11Raw, OnePortErrorTerms &onePortErrorTerms) const
{
    FloatM1D errorDeterminant = MATH.ComplexMultiply(onePortErrorTerms.e00, onePortErrorTerms.e11) - onePortErrorTerms.e10e01;
    FloatM1D numerator = s11Raw - onePortErrorTerms.e00;
    FloatM1D denumerator = MATH.ComplexMultiply(s11Raw, onePortErrorTerms.e11) - errorDeterminant;
    FloatM1D s11Calibrated(2);
    if (!SYS.TesterSimulated()) {
        s11Calibrated = MATH.ComplexDivide(numerator, denumerator);
    }
    
    return s11Calibrated;
}

FloatM1D SoltMath::DeembedTwoPortsMeasurement(const FloatM1D &sParamRaw, OnePortErrorTerms &port1ErrorTerms, OnePortErrorTerms &port2ErrorTerms, \
    TwoPortsErrorTerms twoPortsErrorTerms) const
{
    FloatM1D sParamCalibrated(8);
    FloatM1D s11Raw = sParamRaw.Slice(0, 1);
    FloatM1D s21Raw = sParamRaw.Slice(2, 3);
    FloatM1D s12Raw = sParamRaw.Slice(4, 5);
    FloatM1D s22Raw = sParamRaw.Slice(6, 7);
    FloatM1D e00 = port1ErrorTerms.e00;
    FloatM1D e11 = port1ErrorTerms.e11;
    FloatM1D e10e01 = port1ErrorTerms.e10e01;
    FloatM1D e_33 = port2ErrorTerms.e00;
    FloatM1D e_22 = port2ErrorTerms.e11;
    FloatM1D e_23e_32 = port2ErrorTerms.e10e01;
    FloatM1D e30 = twoPortsErrorTerms.e30;
    FloatM1D e_03 = twoPortsErrorTerms.e_03;
    FloatM1D e22 = twoPortsErrorTerms.e22;
    FloatM1D e10e32 = twoPortsErrorTerms.e10e32;
    FloatM1D e_23e_01 = twoPortsErrorTerms.e_23e_01;
    FloatM1D e_11 = twoPortsErrorTerms.e_11;
    
    FloatM1D denominator(2), s11Calibrated(2), s21Calibrated(2), s12Calibrated(2), s22Calibrated(2);
    if (!SYS.TesterSimulated()) {
        denominator = MATH.ComplexMultiply((Unity + MATH.ComplexMultiply(MATH.ComplexDivide((s11Raw - e00), e10e01), e11)), \
            (Unity + MATH.ComplexMultiply(MATH.ComplexDivide((s22Raw - e_33), e_23e_32), e_22))) - \
            MATH.ComplexMultiply(MATH.ComplexMultiply(MATH.ComplexDivide((s21Raw - e30), e10e32), MATH.ComplexDivide((s12Raw - e_03), e_23e_01)), \
            MATH.ComplexMultiply(e22, e_11));
        s11Calibrated = MATH.ComplexDivide((MATH.ComplexMultiply(MATH.ComplexDivide((s11Raw - e00), e10e01), \
            (Unity + MATH.ComplexMultiply(MATH.ComplexDivide((s22Raw - e_33), e_23e_32), e_22))) - 
            MATH.ComplexMultiply(MATH.ComplexMultiply(e22, MATH.ComplexDivide((s21Raw - e30), e10e32)), 
            MATH.ComplexDivide((s12Raw - e_03), e_23e_01))), denominator); 
        s21Calibrated = MATH.ComplexDivide(MATH.ComplexMultiply(MATH.ComplexDivide((s21Raw - e30), e10e32), \
            (Unity + MATH.ComplexMultiply(MATH.ComplexDivide((s22Raw - e_33), e_23e_32), (e_22 - e22)))), denominator);
        s12Calibrated = MATH.ComplexDivide(MATH.ComplexMultiply(MATH.ComplexDivide((s12Raw - e_03), e_23e_01), \
            (Unity + MATH.ComplexMultiply(MATH.ComplexDivide((s11Raw - e00), e10e01), (e11 - e_11)))), denominator);
        s22Calibrated = MATH.ComplexDivide((MATH.ComplexMultiply(MATH.ComplexDivide((s22Raw - e_33), e_23e_32), \
            (Unity + MATH.ComplexMultiply(MATH.ComplexDivide((s11Raw - e00), e10e01), e11))) - \
            MATH.ComplexMultiply(MATH.ComplexMultiply(e_11, MATH.ComplexDivide((s21Raw - e30), e10e32)), \
            MATH.ComplexDivide((s12Raw - e_03), e_23e_01))), denominator);
    }
        
    sParamCalibrated.Slice(0, 1) = s11Calibrated;
    sParamCalibrated.Slice(2, 3) = s21Calibrated;
    sParamCalibrated.Slice(4, 5) = s12Calibrated;
    sParamCalibrated.Slice(6, 7) = s22Calibrated;
    
    return sParamCalibrated;
}

