#include "ModDemodBluetoothResultsImpl.h"
#include "UTL_ModDemodBluetoothResults.h"
#include "UTL_ModDemodMath.h"
#include "UTL_ModDemodPlotter.h"
#include "CalcManager.h"
#include "cosmlib/exception/Exceptions.h"

#include <algorithm>
#include <ostream>

#include <limits>

namespace UTL {
    namespace APPS {
    
BluetoothResults::BluetoothResults(const StringS &SetupName, const PinM &MeasurePin) 
: BaseResults(std::move(std::unique_ptr<BluetoothResultsImpl>(new BluetoothResultsImpl(SetupName, MeasurePin))))
{

}
 
BluetoothResults::~BluetoothResults()
{}


auto BluetoothResults::result() -> BluetoothResultsImpl*
{  return static_cast<BluetoothResultsImpl*>(BaseResults::result()); }

auto BluetoothResults::result() const -> BluetoothResultsImpl const*
{  return static_cast<BluetoothResultsImpl const*>(BaseResults::result()); }


void BluetoothResults::Print()
{
    // Payload type 0xF0 does not have F2, Fn, DiftPer50us results
    // Payload type 0xAA does not have F1 results

    std::cout << *this;
}

std::ostream& operator<<(std::ostream& os, BluetoothResults& bluetoothResult)
{
    unsigned tempPrecision = std::cout.precision();
    std::cout.precision(7);

    if(!bluetoothResult.result()->setup()->IsCalcEnabled())
    {
        os << "##############  Warning: Bluetooth LE demod is not enabled! ##############"          <<std::endl;
    }
    else
    {
        os << " ##############  BLUETOOTH LE RESULTS  ############## "                              <<std::endl; 
        os << "BLUETOOTH LE Calc name:: "       << bluetoothResult.result()->setup()->CalcName()    <<std::endl;
        os << " -- Results -- "                                                                     <<std::endl; 

        os << "Bursts Detected = "              << bluetoothResult.DemodGetNumBurstsAnalyzed()      <<std::endl; 
        os << "Max Bursts Analyzed = "          << bluetoothResult.DemodGetMaxNumBurstsAnalyzed()   <<std::endl; 

        BoolM  ismix = bluetoothResult.DemodGetIsMixedPacketAnalysis();
        UnsignedM1D PacketType = bluetoothResult.DemodGetPacketType();
        os << "PDU Type [SITE:type] = ";              
        for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
        {
            os << *iter<< ": ";
            if (ismix[*iter])
            {
                os << "mixed, ";
            }
            else
            {
                if (PacketType[*iter].GetSize() > 0)
                    os << (unsigned)PacketType[*iter][0]<< ", "; 
                else
                    os << "unknown, ";
            }
        }
        os << std::endl;

        os << "Oversampling Ratio = "           << bluetoothResult.DemodGetOversamplingRatio()      <<std::endl; 
        os << "Peak Burst Power = "             << bluetoothResult.DemodGetPeakBurstPower()         <<std::endl;
        os << "Avg. Burst Power = "             << bluetoothResult.DemodGetAverageBurstPower()      <<std::endl;
        os << "F0 Avg. = "                      << bluetoothResult.DemodGetF0Average()              <<std::endl;

        if(PacketType.AnyEqual(1) || PacketType.AnyEqual(2))
        {
            os << " -- BLE Modulation Characteristics -- "                                                <<std::endl;
            if(PacketType.AnyEqual(1))
            {
                os << "Delta F1 Average [kHz] = "       << bluetoothResult.DemodGetDeltaF1Average() / 1e3      <<std::endl; 
                os << "Maximum Delta F1 Max = "         << bluetoothResult.DemodGetMaximumDeltaF1Max()   <<std::endl; 
                os << "Minimum Delta F1 Max = "         << bluetoothResult.DemodGetMinimumDeltaF1Max()   <<std::endl; 
            }
            if(PacketType.AnyEqual(2))
            {
                os << "Delta F2 Average [kHz] = "       << bluetoothResult.DemodGetDeltaF2Average() / 1e3      <<std::endl;     
                os << "Maximum Delta F2 Max = "         << bluetoothResult.DemodGetMaximumDeltaF2Max()   <<std::endl; 
                os << "Minimum Delta F2 Max = "         << bluetoothResult.DemodGetMinimumDeltaF2Max()  <<std::endl; 
                os << "Delta F2 Max 99p9 Pct = "        << bluetoothResult.DemodGetDeltaF2Max99p9Pct()   <<std::endl;
                for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
                {
                    if (ismix[*siterator])
                        os << "    Warning! SITE["<<*siterator<<"]: DeltaF2Max99p9Pct not supported for Mixed packet analysis. Mixed PDU types found in the capture"  <<std::endl;
                }
            
                os << " -- BLE Drift -- "                                                                       <<std::endl;
                os << "Max |F1-F0| [kHz/55us] = "       << bluetoothResult.DemodGetMaximumF1F0Delta() / 1e3      <<std::endl;
                os << "Max Drift Rate [kHz/50us] = "    << bluetoothResult.DemodGetMaximumDriftRate() / 1e3     <<std::endl; 
                os << "Max |F0 - Fn| [kHz] = "          << bluetoothResult.DemodGetMaximumDriftFromF0() / 1e3   <<std::endl;
                os << "Max Fn [kHz] = "                 << bluetoothResult.DemodGetMaximumFn() / 1e3             <<std::endl; 
                os << "Min Fn [kHz] = "                 << bluetoothResult.DemodGetMinimumFn() / 1e3             <<std::endl;
            }
        }
        
        os << " ############  END BLUETOOTH LE RESULTS  ############ "                                      <<std::endl; 
    }
    std::cout.precision(tempPrecision);
    return os;
}

void BluetoothResults::BluetoothResultsImpl::checkCalcSync()
{
    int calcSerialNumber = setup()->DemodGetCalcSerialNumber();
    if(calcSerialNumber > 0)
    {
        //clean temp variables
        m_dFxMaxValuesTempBool = false;
        m_dFxMaxNumValuesPerBurstTempBool = false;
        m_PacketTypeTempBool = false;
        m_calcIsDoneTempBool = false;
        m_FnTempBool = false;
        m_numBurstsAnalyzedTempBool = false;

        setup()->DemodResetCalcSerialNumber();        
    }
}

FloatM1D BluetoothResults::DemodGetMeasuredTimeDomain() const
{
    FloatM1D tempArray(2,0);
    const UnsignedM NumBurstsAnalyzedM = DemodGetNumBurstsAnalyzed();
    if(result()->setup()->DemodIsEnabledMeasuredTimeDomainResult() && result()->setup()->IsCalcEnabled() && NumBurstsAnalyzedM.AnyGreater(0))
    {
        if(result()->setup()->IsWrongDeviceId()) {
            return tempArray;
        }
        
        const StringS resultsBufferName = StringS((result()->setup()->GetBufferNameMeasuredTimeDomain()).c_str());

        UnsignedM resultSize(DATABUFF.WaitForData(resultsBufferName, result()->setup()->CapturePin(),result()->setup()->DataTimeout()));

        BoolM calcIsDone = DemodGetIsCalcDone();

        bool timeoutSiteBurst = false;
        for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
        {
            if(resultSize[*siterator] == 0 && calcIsDone[*siterator])
            {
                timeoutSiteBurst = true;
                break;
            }
        }

        if(timeoutSiteBurst)
        {
            UTL_ReportError(UTL_ERR_GENERIC_WARNING, "BluetoothResults::DemodResultsGetMeasuredTimeDomain()->ERROR->Timeout while reading results!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
            return tempArray;
        }
            
        DATABUFF.Read(resultsBufferName, result()->setup()->CapturePin(), tempArray);
    }

    return(tempArray);
}


FloatM BluetoothResults::DemodGetF0Average() const
{
    FloatM avgf = 0;
    const UnsignedM NumBurstsAnalyzedM = DemodGetNumBurstsAnalyzed();
    if(result()->setup()->IsCalcEnabled())
    {
        if(result()->setup()->IsWrongDeviceId()) {
            return avgf;
        }

        BoolM calcIsDone = DemodGetIsCalcDone();
        FloatM1D F0 = DemodGetF0();
        for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
        {
            if((NumBurstsAnalyzedM[*siterator] > 0) && calcIsDone[*siterator])
                avgf[*siterator] = MATH.Average(F0[*siterator].Slice(0, NumBurstsAnalyzedM[*siterator] - 1));
        }
    }
    return (avgf);
}

FloatM BluetoothResults::DemodGetAverageBurstPower() const 
{
    FloatM avgpow = -99.999;
    const UnsignedM NumBurstsAnalyzedM = DemodGetNumBurstsAnalyzed();
    if(result()->setup()->IsCalcEnabled() && NumBurstsAnalyzedM.AnyGreater(0))
    {
        if(result()->setup()->IsWrongDeviceId()) {
            return avgpow;
        }

        FloatM1D BurstPower = DemodGetBurstPower();
        FloatM1D powerval(BurstPower);
        FloatM1D sc(BurstPower.GetSize(), 10.0);
        powerval = MATH.Pow(sc, BurstPower / 10.0);
        // FloatM avgpow = MATH.Average(powerval);

        BoolM calcIsDone = DemodGetIsCalcDone();

        FloatS tempPwr = 0;
        for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
        {
            if ((NumBurstsAnalyzedM[*siterator] > 0) && calcIsDone[*siterator])
            {
                tempPwr = MATH.Average(powerval[*siterator].Slice(0, NumBurstsAnalyzedM[*siterator] - 1));
                avgpow[*siterator] = MATH.Log(tempPwr + 1e-18) * 10.0;
            }
        }
        // avgpow = MATH.Log(avgpow + 1e-18) * 10.0;
    }
    return (avgpow);
}
FloatM BluetoothResults::DemodGetPeakBurstPower() const
{
    FloatM peakpow = -99.999;
    const UnsignedM NumBurstsAnalyzedM = DemodGetNumBurstsAnalyzed();
    if(result()->setup()->IsCalcEnabled() && NumBurstsAnalyzedM.AnyGreater(0))
    {
        if(result()->setup()->IsWrongDeviceId()) {
            return peakpow;
        }

        BoolM calcIsDone = DemodGetIsCalcDone();
        
        FloatM1D BurstPeakPower = DemodGetBurstPeakPower();
        FloatM1D powerval(BurstPeakPower);

        for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
        {
            if((NumBurstsAnalyzedM[*siterator] > 0) && calcIsDone[*siterator])
                peakpow[*siterator] = MATH.Max(powerval[*siterator].Slice(0, NumBurstsAnalyzedM[*siterator] - 1));
        }
    }
    return (peakpow);
}

FloatM BluetoothResults::DemodGetMaximumDriftRate() const
{ 
    FloatM maxDriftRate(0.0);
    const UnsignedM NumBurstsAnalyzedM = DemodGetNumBurstsAnalyzed();
    if(result()->setup()->IsCalcEnabled() && NumBurstsAnalyzedM.AnyGreater(0))
    {
        if(result()->setup()->IsWrongDeviceId()) {
            return maxDriftRate;
        }
        
        maxDriftRate = (MATH.Max(MATH.Abs(DemodGetMaxDriftPer50us()))); 

        BoolM calcIsDone = DemodGetIsCalcDone();
        
        for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
        {
            if(!calcIsDone[*siterator])
                maxDriftRate[*siterator] = 0;
        }
    }
    return (maxDriftRate);
}

FloatM BluetoothResults::DemodGetMaximumDriftFromF0() const
{ 
    FloatM maxDriftFromF0(0.0);
    const UnsignedM NumBurstsAnalyzedM = DemodGetNumBurstsAnalyzed();
    if(result()->setup()->IsCalcEnabled() && NumBurstsAnalyzedM.AnyGreater(0))
    {
        if(result()->setup()->IsWrongDeviceId()) {
            return maxDriftFromF0;
        }
        
        maxDriftFromF0 = (MATH.Max(MATH.Abs(DemodGetMaxDriftFromPreamble())));

        BoolM calcIsDone = DemodGetIsCalcDone();

        for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
        {
            if(!calcIsDone[*siterator])
                maxDriftFromF0[*siterator] = 0;
        }
    }
    return (maxDriftFromF0);
}

FloatM BluetoothResults::DemodGetMaximumFn()
{
    FloatM maxFn(0.0);
    const UnsignedM NumBurstsAnalyzedM = DemodGetNumBurstsAnalyzed();
    if(result()->setup()->IsCalcEnabled() && NumBurstsAnalyzedM.AnyGreater(0))
    {
        if(result()->setup()->IsWrongDeviceId()) {
            return maxFn;
        }

        FloatM2D Fn = DemodGetFn();
        
        if (Fn.GetSize() == 0)
            return (0);
        maxFn = (MATH.Max(Fn));

        BoolM calcIsDone = DemodGetIsCalcDone();

        for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
        {
            if(!calcIsDone[*siterator])
                maxFn[*siterator] = 0;
        }
    }
    return (maxFn);
}

FloatM BluetoothResults::DemodGetMinimumFn()
{
    FloatM minFn(0.0);
    const UnsignedM NumBurstsAnalyzedM = DemodGetNumBurstsAnalyzed();
    if(result()->setup()->IsCalcEnabled() && NumBurstsAnalyzedM.AnyGreater(0))
    {
        if(result()->setup()->IsWrongDeviceId()) {
            return minFn;
        }

        FloatM2D Fn = DemodGetFn();
        
        if (Fn.GetSize() == 0)
            return (0);
        minFn = (MATH.Min(Fn));

        BoolM calcIsDone = DemodGetIsCalcDone();

        for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
        {
            if(!calcIsDone[*siterator])
                minFn[*siterator] = 0;
        }
    }
    return (minFn);
}

FloatM BluetoothResults::DemodGetDeltaF1Average() 
{
    FloatM Df1a  = 0.0;
    const UnsignedM NumBurstsAnalyzedM = DemodGetNumBurstsAnalyzed();
    if(result()->setup()->IsCalcEnabled() && NumBurstsAnalyzedM.AnyGreater(0))
    {
        if(result()->setup()->IsWrongDeviceId()) {
            return Df1a;
        }

        UnsignedM1D PacketType = DemodGetPacketType();
        
        FloatM2D dFxMaxValues = DemodGetdFxMaxValues();

        UnsignedM1D dFxMaxNumValuesPerBurst = DemodGetdFxMaxNumValuesPerBurst();
       
        BoolM  mixed = DemodGetIsMixedPacketAnalysis();

        BoolM calcIsDone = DemodGetIsCalcDone();

        FloatM avgval = 0.0;
        for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
        {
            avgval[*siterator] = 0.0;
            if(calcIsDone[*siterator])
            {
                int numburst = NumBurstsAnalyzedM[*siterator];
                int counter = 0;
                for (int i = 0; i < numburst; i++)
                {
                    if (PacketType[*siterator][i] == 1)
                    {
                        if (dFxMaxNumValuesPerBurst[*siterator][i] > 0)
                            avgval[*siterator] +=
                                MATH.Sum(dFxMaxValues[*siterator][i].Slice(0, dFxMaxNumValuesPerBurst[*siterator][i] - 1));

                        counter += dFxMaxNumValuesPerBurst[*siterator][i];
                    }
                }
                if (counter > 0)
                    avgval[*siterator] /= counter;
            }
        }
        Df1a = avgval;
    }
    return (Df1a);
}

FloatM BluetoothResults::BluetoothResultsImpl::DemodGetMaxdFx(int pduType, const BluetoothResults& bluetoothResult) 
{
    FloatM maxval = 0.0;
    const UnsignedM NumBurstsAnalyzedM = bluetoothResult.DemodGetNumBurstsAnalyzed();
    if(bluetoothResult.result()->setup()->IsCalcEnabled() && NumBurstsAnalyzedM.AnyGreater(0))
    {
        if(bluetoothResult.result()->setup()->IsWrongDeviceId()) {
            return maxval;
        }

        BoolM calcIsDone;
        checkCalcSync();
        if(getcalcIsDoneTempBool())
            calcIsDone = getcalcIsDoneTemp();
        else
        {
            calcIsDone = bluetoothResult.DemodGetIsCalcDone();
            setcalcIsDoneTemp(calcIsDone);
            setcalcIsDoneTempBool(true);
        }
        
        UnsignedM1D PacketType = bluetoothResult.DemodGetPacketType();

        FloatM2D dFxMaxValues = bluetoothResult.DemodGetdFxMaxValues();

        UnsignedM1D dFxMaxNumValuesPerBurst = bluetoothResult.DemodGetdFxMaxNumValuesPerBurst();

        for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
        {
            maxval[*siterator] = 0;
            if(calcIsDone[*siterator])
            {
                int numburst = NumBurstsAnalyzedM[*siterator];

                for (int i = 0; i < numburst; i++)
                {
                    if (PacketType[*siterator][i] == pduType)
                    {
                        double localmax = 0.0;
                        if (dFxMaxNumValuesPerBurst[*siterator][i] > 0)
                        {
                            localmax =
                                MATH.Max(dFxMaxValues[*siterator][i].Slice(0, dFxMaxNumValuesPerBurst[*siterator][i] - 1));
                            if (localmax > maxval[*siterator])
                                maxval[*siterator] = localmax;
                        }
                    }
                }
            }
        }
    }
    return (maxval);
}

FloatM BluetoothResults::BluetoothResultsImpl::DemodGetMindFx(int pduType, const BluetoothResults& bluetoothResult)
{
    FloatM minval = 0.0;
    const UnsignedM NumBurstsAnalyzedM = bluetoothResult.DemodGetNumBurstsAnalyzed();
    UnsignedM1D PacketType = bluetoothResult.DemodGetPacketType();
    if( bluetoothResult.result()->setup()->IsCalcEnabled() && NumBurstsAnalyzedM.AnyGreater(0))
    {
        if(bluetoothResult.result()->setup()->IsWrongDeviceId()) {
            return minval;
        }

        BoolM calcIsDone;
        checkCalcSync();
        if(getcalcIsDoneTempBool())
            calcIsDone = getcalcIsDoneTemp();
        else
        {
            calcIsDone = bluetoothResult.DemodGetIsCalcDone();
            setcalcIsDoneTemp(calcIsDone);
            setcalcIsDoneTempBool(true);
        }
        
        UnsignedM1D PacketType = bluetoothResult.DemodGetPacketType();

        FloatM2D dFxMaxValues = bluetoothResult.DemodGetdFxMaxValues();

        UnsignedM1D dFxMaxNumValuesPerBurst = bluetoothResult.DemodGetdFxMaxNumValuesPerBurst();

        for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
        {
            minval[*siterator] = 0;
            if(calcIsDone[*siterator])
            {
                int numburst = NumBurstsAnalyzedM[*siterator];

                for (int i = 0; i < numburst; i++)
                {
                    if (PacketType[*siterator][i] == pduType)
                    {
                        double localmax = 0.0;
                        if (dFxMaxNumValuesPerBurst[*siterator][i] > 0)
                        {
                            localmax =
                                MATH.Min(dFxMaxValues[*siterator][i].Slice(0, dFxMaxNumValuesPerBurst[*siterator][i] - 1));
                            if (minval[*siterator] == 0.0)
                                minval[*siterator] = localmax;
                            if (localmax < minval[*siterator])
                                minval[*siterator] = localmax;
                        }
                    }
                }
            }
        }
    }
    return (minval);
}

FloatM BluetoothResults::DemodGetMaximumDeltaF1Max()  { return (result()->DemodGetMaxdFx(1, *this)); } 
FloatM BluetoothResults::DemodGetMinimumDeltaF1Max()  { return (result()->DemodGetMindFx(1, *this)); } 
FloatM BluetoothResults::DemodGetDeltaF2Max99p9Pct() 
{
    FloatM val   = 0.0;
    const UnsignedM NumBurstsAnalyzedM = DemodGetNumBurstsAnalyzed();
    if(result()->setup()->IsCalcEnabled() && NumBurstsAnalyzedM.AnyGreater(0))
    {
        if(result()->setup()->IsWrongDeviceId()) {
            return val;
        }

        BoolM calcIsDone = DemodGetIsCalcDone();
        
        UnsignedM1D PacketType = DemodGetPacketType();

        FloatM2D dFxMaxValues = DemodGetdFxMaxValues();
        
        UnsignedM1D dFxMaxNumValuesPerBurst = DemodGetdFxMaxNumValuesPerBurst();

        BoolM  ismix = DemodGetIsMixedPacketAnalysis();
        for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
        {
            val[*siterator] = 0;
            if(calcIsDone[*siterator])
            {
                if (ismix[*siterator])
                {
                    continue;
                }

                int numburst    = NumBurstsAnalyzedM[*siterator];
                int totalNumber = 0;
                for (int i = 0; i < numburst; i++)
                {
                    if (PacketType[*siterator][i] == 2)
                    {
                        totalNumber += dFxMaxNumValuesPerBurst[*siterator][i];
                    }
                }
                // printf("TotalNumber Of elements = %i\n", totalNumber);
                int excludes = (int)ceil(0.001 * (double)totalNumber);
                //  printf("Exclude for 99.9pct = %i\n", excludes);

                std::vector<double> dfxvals;
                dfxvals.reserve(totalNumber);

                for (int i = 0; i < numburst; i++)
                {
                    if (PacketType[*siterator][i] == 2)
                    {
                        if (dFxMaxNumValuesPerBurst[*siterator][i] > 0)
                        {
                            for (int j = 0; j < dFxMaxNumValuesPerBurst[*siterator][i]; j++)
                            {

                                dfxvals.push_back(dFxMaxValues[*siterator][i][j]);
                            }
                        }
                    }
                }
                std::sort(dfxvals.begin(), dfxvals.end());

                int exindex = excludes;
                if (exindex < dfxvals.size())
                    val[*siterator] = dfxvals[exindex];
            }
        }
    }
    return (val);
}

FloatM BluetoothResults::DemodGetMaximumDeltaF2Max()  { return (result()->DemodGetMaxdFx(2, *this)); } 
FloatM BluetoothResults::DemodGetMinimumDeltaF2Max()  { return (result()->DemodGetMindFx(2, *this)); } 

void BluetoothResults::PlotEyeDiagram(const int &burstNum, const StringS &plotTag) 
{
    UnsignedM NumBurstsAnalyzedM = DemodGetNumBurstsAnalyzed();
    UnsignedM oversamplingRatioM = DemodGetOversamplingRatio();
    UnsignedM1D PduStartIndex = DemodGetPduStartIndex();
    UnsignedM1D PduLengthOctets = DemodGetPduLengthOctets();
    FloatM2D DemodSignal = DemodGetDemodSignal();
    UnsignedS OversamplingRatio;
    int offs = 16;

    UnsignedM1D PacketType = DemodGetPacketType();

    for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
    {

        int i = burstNum % NumBurstsAnalyzedM[*siterator];

        OversamplingRatio = oversamplingRatioM[*siterator];

        int del = 0;

        if (PacketType[*siterator][i] == 2)
        {
            offs = OversamplingRatio;
            del  = (int)OversamplingRatio / 2;
        }
        else
        {
            offs = OversamplingRatio * 4;
            del  = OversamplingRatio * 3 + OversamplingRatio / 2;
        }

        int samples = (PduLengthOctets[*siterator][i]) * 8 * OversamplingRatio;

        int slices = (int)floor((samples - (PduStartIndex[*siterator][i] + del)) / (offs));

        FloatS1D eyeArray(slices * samples * 2);

        for (int j = 0; j < slices; j++)
        {
            VSAPlotter::PLOT.BasicLine(
                "PlotEyeDiagram", "testing", "demodSignal_" + CONV.IntToString(j) + CONV.IntToString(i),
                DemodSignal[*siterator][i].Slice(j * offs + (PduStartIndex[*siterator][i] + del + 0),
                                                 offs * j + offs + (PduStartIndex[*siterator][i] + del) + 0));
        }
    }
}

FloatM BluetoothResults::DemodGetDeltaF2Average()
{
    FloatM Df2a  = 0.0;
    const UnsignedM NumBurstsAnalyzedM = DemodGetNumBurstsAnalyzed();
    
    UnsignedM1D PacketType = DemodGetPacketType();

    if(result()->setup()->IsCalcEnabled() && NumBurstsAnalyzedM.AnyGreater(0))
    {
        if(result()->setup()->IsWrongDeviceId()) {
            return Df2a;
        }

        BoolM  mixed = DemodGetIsMixedPacketAnalysis();

        FloatM2D dFxMaxValues = DemodGetdFxMaxValues();

        UnsignedM1D dFxMaxNumValuesPerBurst = DemodGetdFxMaxNumValuesPerBurst();

        BoolM calcIsDone = DemodGetIsCalcDone();

        FloatM avgval = 0.0;
        for(SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
        {
            avgval[*siterator] = 0.0;
            if(calcIsDone[*siterator])
            {
                int numburst       = NumBurstsAnalyzedM[*siterator];
                int counter        = 0;
                for(int i = 0; i < numburst; i++)
                {
                    if(PacketType[*siterator][i] == 2)
                    {

                        if(dFxMaxNumValuesPerBurst[*siterator][i] > 0)
                            avgval[*siterator] +=
                                MATH.Sum(dFxMaxValues[*siterator][i].Slice(0, dFxMaxNumValuesPerBurst[*siterator][i] - 1));

                        counter += dFxMaxNumValuesPerBurst[*siterator][i];
                    }
                }
                if(counter > 0)
                    avgval[*siterator] /= counter;
            }
        }
        Df2a = avgval;
    }
    return (Df2a);
}

FloatM BluetoothResults::DemodGetMaximumF1F0Delta() 
{
    FloatM maxF1F0Delta(0.0);
    const UnsignedM NumBurstsAnalyzedM = DemodGetNumBurstsAnalyzed();
    if(result()->setup()->IsCalcEnabled() && NumBurstsAnalyzedM.AnyGreater(0))
    {
        if(result()->setup()->IsWrongDeviceId()) {
            return maxF1F0Delta;
        }

        FloatM2D Fn = DemodGetFn();

        UnsignedS sz = Fn.GetSize(2);
        FloatM1D  deltaz(sz, 0.0);
        if (sz != 0)
        {
            for (int i = 0; i < sz; i++)
            {
                if (Fn[i].GetSize() > 1)
                {
                    FloatM value = 0.0;

                    value = Fn[i][1] - Fn[i][0];

                    deltaz.SetValue(i, value);
                }
            }
            maxF1F0Delta = (MATH.Max(MATH.Abs(deltaz)));
        }

        BoolM calcIsDone = DemodGetIsCalcDone();

        for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
        {
            if(!calcIsDone[*siterator])
                maxF1F0Delta[*siterator] = 0;
        }

    }
    return (maxF1F0Delta);
}

BoolM BluetoothResults::DemodGetIsMixedPacketAnalysis() const
{
    BoolM returnVal = false;
    UnsignedM NumBurstsAnalyzedM = DemodGetNumBurstsAnalyzed();
    if(result()->setup()->IsCalcEnabled() && NumBurstsAnalyzedM.AnyGreater(0))
    {
        if(result()->setup()->IsWrongDeviceId()) {
            return returnVal;
        }

        UnsignedM1D PacketType = DemodGetPacketType();

        BoolM calcIsDone = DemodGetIsCalcDone();

        IntS  delta     = 0;
        for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
        {
            if(calcIsDone[*siterator])
            {
                if (NumBurstsAnalyzedM[*siterator] > 1)
                {
                    delta = IntS((int)MATH.Max(PacketType[*siterator].Slice(0, NumBurstsAnalyzedM[*siterator] - 1)) -
                                (int)MATH.Min(PacketType[*siterator].Slice(0, NumBurstsAnalyzedM[*siterator] - 1)));
                    if (delta > 0)
                    returnVal[*siterator] = true;
                }
                else
                    returnVal[*siterator] = false;   
            }
        }
    }
    return (returnVal);
}

BoolM BluetoothResults::DemodGetIsCalcDone() const
{
    BoolM res = 0;

    if(!result()->setup()->IsCalcEnabled()){
        return res;
    }

    if(result()->setup()->IsWrongDeviceId()) {
        return res;
    }

    BluetoothResults *rp = const_cast<BluetoothResults *> (this);
    rp->result()->checkCalcSync();
    if(result()->getcalcIsDoneTempBool()){
        res = result()->getcalcIsDoneTemp();
    }
    else
    {
        const StringS resultsBufferName = StringS((result()->setup()->GetRsltBufferName()).c_str());      

        DATABUFF.WaitForData(resultsBufferName, result()->setup()->CapturePin(), result()->setup()->DataTimeout());                                  
        
        FloatM1D datas;
        DATABUFF.Read(resultsBufferName, result()->setup()->CapturePin(), datas);

        if(datas.GetSize()>0)
        {
            for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
            {
                res[*siterator] = (bool)datas[*siterator][BluetoothExec::BLUETOOTH_CALC_DONE];
            }
        }

        rp->result()->setcalcIsDoneTemp(res);
        rp->result()->setcalcIsDoneTempBool(true);
    }
    return(res);
}
UnsignedM BluetoothResults::DemodGetNumBurstsAnalyzed() const
{
    UnsignedM res = 0;

    if(!result()->setup()->IsCalcEnabled())
    {
        return res;
    }

    if(result()->setup()->IsWrongDeviceId()) {
            return res;
    }

    BluetoothResults *rp = const_cast<BluetoothResults *> (this);
    rp->result()->checkCalcSync();
    if(result()->getNumBurstsAnalyzedTempBool()){
        res = result()->getNumBurstsAnalyzedTemp();
    }
    else
    {
        FloatM1D datas;

        const StringS resultsBufferName = StringS((result()->setup()->GetRsltBufferName()).c_str());      

        DATABUFF.WaitForData(resultsBufferName, result()->setup()->CapturePin(), result()->setup()->DataTimeout());                                  
        
        DATABUFF.Read(resultsBufferName, result()->setup()->CapturePin(), datas);
        res = datas[BluetoothExec::BLUETOOTH_BURSTS_ANALYZED];

        rp->result()->setNumBurstsAnalyzedTemp(res);
        rp->result()->setNumBurstsAnalyzedTempBool(true);
    }
    
    return(res);
}
UnsignedM BluetoothResults::DemodGetOversamplingRatio() const
{
    const UnsignedM NumBurstsAnalyzedM = DemodGetNumBurstsAnalyzed();
    if(!result()->setup()->IsCalcEnabled() && NumBurstsAnalyzedM.AnyGreater(0))
    {
        UnsignedM defaultRes = 0;
        return defaultRes;
    }

    UnsignedM res = 0;
    FloatM1D datas;

    if(result()->setup()->IsWrongDeviceId()) {
        return res;
    }

    BoolM calcIsDone = DemodGetIsCalcDone();

    const StringS resultsBufferName = StringS((result()->setup()->GetRsltBufferName()).c_str());                                        
    
    UnsignedM resultSize(DATABUFF.WaitForData(resultsBufferName, result()->setup()->CapturePin(), result()->setup()->DataTimeout()));

    bool timeoutSiteBurst = false;
    for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
    {
        if((resultSize[*siterator] == 0) && calcIsDone[*siterator])
        {
            timeoutSiteBurst = true;
            break;
        }
    }

    if(timeoutSiteBurst)
    {
        UTL_ReportError(UTL_ERR_GENERIC_WARNING, "BluetoothResults::DemodGetNumBurstsAnalyzed->ERROR->Timeout while reading results!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
    DATABUFF.Read(resultsBufferName, result()->setup()->CapturePin(), datas);
    res = datas[BluetoothExec::BLUETOOTH_OVERSAMPLING_RATIO];

    return(res);
}


FloatM1D BluetoothResults::DemodGetBurstPower() const
{
    FloatM1D bufferArray(1,0);
    const UnsignedM NumBurstsAnalyzedM = DemodGetNumBurstsAnalyzed();
    if(result()->setup()->IsCalcEnabled() && NumBurstsAnalyzedM.AnyGreater(0))
    {
        if(result()->setup()->IsWrongDeviceId()) {
            return bufferArray;
        }

        BoolM calcIsDone = DemodGetIsCalcDone();
        
        const StringS resultsBufferName = StringS((result()->setup()->GetBurstPowerBufferName()).c_str());
        
        UnsignedM resultSize(DATABUFF.WaitForData(resultsBufferName, result()->setup()->CapturePin(),result()->setup()->DataTimeout()));

        bool timeoutSiteBurst = false;
        for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
        {
            if((resultSize[*siterator] == 0) && calcIsDone[*siterator])
            {
                timeoutSiteBurst = true;
                break;
            }
        }

        if(timeoutSiteBurst)
        {
            UTL_ReportError(UTL_ERR_GENERIC_WARNING, "BluetoothResults::DemodGetBurstPower()->ERROR->Timeout while reading results!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
            return bufferArray;
        }
        
        DATABUFF.Read(resultsBufferName, result()->setup()->CapturePin(), bufferArray);

        //no need to check for packet types here
        for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
        {
            if(!calcIsDone[*siterator])
            {
                for(int i=0; i<bufferArray.GetSize(); i++)
                {
                    bufferArray[*siterator][i] = -99.999;
                }
            }
            else
            {
                for(int i=NumBurstsAnalyzedM[*siterator]; i<bufferArray.GetSize(); i++)
                {
                    bufferArray[*siterator][i] = -99.999;
                }
            }
        }

    }
    return bufferArray;
}

FloatM1D BluetoothResults::DemodGetBurstPeakPower() const
{
    FloatM1D bufferArray(1,0);
    const UnsignedM NumBurstsAnalyzedM = DemodGetNumBurstsAnalyzed();
    if(result()->setup()->IsCalcEnabled() && NumBurstsAnalyzedM.AnyGreater(0))
    {
        if(result()->setup()->IsWrongDeviceId()) {
            return bufferArray;
        }
        
        const StringS resultsBufferName = StringS((result()->setup()->GetBurstPeakPowerBufferName()).c_str());
        
        UnsignedM resultSize(DATABUFF.WaitForData(resultsBufferName, result()->setup()->CapturePin(),result()->setup()->DataTimeout()));

        BoolM calcIsDone = DemodGetIsCalcDone();

        bool timeoutSiteBurst = false;
        for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
        {
            if((resultSize[*siterator] == 0) && calcIsDone[*siterator])
            {
                timeoutSiteBurst = true;
                break;
            }
        }

        if(timeoutSiteBurst)
        {
            UTL_ReportError(UTL_ERR_GENERIC_WARNING, "BluetoothResults::DemodGetBurstPeakPower()->ERROR->Timeout while reading results!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
            return bufferArray;
        }
        
        DATABUFF.Read(resultsBufferName, result()->setup()->CapturePin(), bufferArray);

        //no need to check for packet types here
        for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
        {
            if(!calcIsDone[*siterator])
            {
                for(int i=0; i<bufferArray.GetSize(); i++) //bufferArray must come in already resized to maxNumBurstsAnalyzed from Exec.cpp
                {
                    bufferArray[*siterator][i] = -99.999;
                }
            }
            else
            {
                for(int i=NumBurstsAnalyzedM[*siterator]; i<bufferArray.GetSize(); i++)
                {
                    bufferArray[*siterator][i] = -99.999;
                }
            }
            
        }
    }
    return bufferArray;
}

FloatM1D BluetoothResults::DemodGetF0() const
{
    FloatM1D bufferArray(1,0);
    const UnsignedM NumBurstsAnalyzedM = DemodGetNumBurstsAnalyzed();
    if(result()->setup()->IsCalcEnabled() && NumBurstsAnalyzedM.AnyGreater(0))
    {
        if(result()->setup()->IsWrongDeviceId()) {
            return bufferArray;
        }
        
        const StringS resultsBufferName = StringS((result()->setup()->GetF0BufferName()).c_str());

        BoolM calcIsDone = DemodGetIsCalcDone();

        const UnsignedM resultSize(DATABUFF.WaitForData(resultsBufferName, result()->setup()->CapturePin(),result()->setup()->DataTimeout()));
        bool timeoutSiteBurst = false;
        for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
        {
            if(resultSize[*siterator] == 0 && calcIsDone[*siterator])
            {
                timeoutSiteBurst = true;
                break;
            }
        }

        if(timeoutSiteBurst)
        {
            UTL_ReportError(UTL_ERR_GENERIC_WARNING, "BluetoothResults::DemodGetF0()->ERROR->Timeout while reading results!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
            return bufferArray;
        }
        
        DATABUFF.Read(resultsBufferName, result()->setup()->CapturePin(), bufferArray);

        //no need to check for packet types here
        for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
        {
            if(!calcIsDone[*siterator])
            {
                for(int i=0; i<bufferArray.GetSize(); i++)
                {
                    bufferArray[*siterator][i] = 0;
                }
            }
            else
            {
                for(int i=NumBurstsAnalyzedM[*siterator]; i<bufferArray.GetSize(); i++)
                {
                    bufferArray[*siterator][i] = 0;
                }
            }
            
        }
    }
    return bufferArray;
}

FloatM1D BluetoothResults::DemodGetdFxAverage() const
{
    FloatM1D bufferArray(1,0);
    const UnsignedM NumBurstsAnalyzedM = DemodGetNumBurstsAnalyzed();

    UnsignedM1D PacketType = DemodGetPacketType();
    
    if(result()->setup()->IsCalcEnabled() && NumBurstsAnalyzedM.AnyGreater(0))
    {
        if(result()->setup()->IsWrongDeviceId()) {
            return bufferArray;
        }
        
        const StringS resultsBufferName = StringS((result()->setup()->GetdFxAverageBufferName()).c_str());

        BoolM calcIsDone = DemodGetIsCalcDone();

        
        UnsignedM resultSize(DATABUFF.WaitForData(resultsBufferName, result()->setup()->CapturePin(),result()->setup()->DataTimeout()));

        for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
        {
            if((resultSize[*siterator] == 0) && calcIsDone[*siterator])
            {
                for(int i=0; i<NumBurstsAnalyzedM[*siterator]; i++)
                {
                    if(PacketType[*siterator][i] == 1 || PacketType[*siterator][i] == 2)
                    {
                        UTL_ReportError(UTL_ERR_GENERIC_WARNING, "BluetoothResults::DemodGetdFxAverage()->ERROR->Timeout while reading results!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
                        return bufferArray;
                    }
                }
            }
        }
        
        DATABUFF.Read(resultsBufferName, result()->setup()->CapturePin(), bufferArray);

        for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
        {
            if(!calcIsDone[*siterator])
            {
                for(int i=0; i<bufferArray.GetSize(); i++)
                {
                    bufferArray[*siterator][i] = 0;
                }
            }
            else
            {
                unsigned bufferArrayMinIterator = (int)NumBurstsAnalyzedM[*siterator] <= bufferArray.GetSize() ? (int)NumBurstsAnalyzedM[*siterator] : bufferArray.GetSize();
                for(int i=0; i<bufferArrayMinIterator; i++)
                {
                    if(PacketType[*siterator][i] != 1 && PacketType[*siterator][i] != 2 && bufferArray.GetSize() > 0)
                        bufferArray[*siterator][i] = 0;
                }
                for(int i=bufferArrayMinIterator; i<bufferArray.GetSize(); i++)
                {
                    bufferArray[*siterator][i] = 0;
                }
            }
        }

    }
    return bufferArray;
}

FloatM1D BluetoothResults::DemodGetMaxDriftPer50us() const
{
    FloatM1D bufferArray(1,0);
    const UnsignedM NumBurstsAnalyzedM = DemodGetNumBurstsAnalyzed();
    
    UnsignedM1D PacketType = DemodGetPacketType();
    
    if(result()->setup()->IsCalcEnabled() && NumBurstsAnalyzedM.AnyGreater(0))
    {
        if(result()->setup()->IsWrongDeviceId()) {
            return bufferArray;
        }
        
        const StringS resultsBufferName = StringS((result()->setup()->GetMaxDriftPer50usBufferName()).c_str());
        
        UnsignedM resultSize(DATABUFF.WaitForData(resultsBufferName, result()->setup()->CapturePin(),result()->setup()->DataTimeout()));

        BoolM calcIsDone = DemodGetIsCalcDone();

        for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
        {
            if((resultSize[*siterator] == 0) && calcIsDone[*siterator])
            {
                for(int i=0; i<NumBurstsAnalyzedM[*siterator]; i++)
                {
                    if(PacketType[*siterator][i] == 2)
                    {
                        UTL_ReportError(UTL_ERR_GENERIC_WARNING, "BluetoothResults::DemodGetMaxDriftPer50us()->ERROR->Timeout while reading results!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
                        return bufferArray;
                    }
                }
            }
        }

        DATABUFF.Read(resultsBufferName, result()->setup()->CapturePin(), bufferArray);

        for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
        {
            if(!calcIsDone[*siterator])
            {
                for(int i=0; i<bufferArray.GetSize(); i++)
                {
                    bufferArray[*siterator][i] = 0;
                }
            }
            else
            {
                unsigned bufferArrayMinIterator = (int)NumBurstsAnalyzedM[*siterator] <= bufferArray.GetSize() ? (int)NumBurstsAnalyzedM[*siterator] : bufferArray.GetSize();
                for(int i=0; i<bufferArrayMinIterator; i++)
                {
                    if(PacketType[*siterator][i] != 2 && bufferArray.GetSize() > 0)
                        bufferArray[*siterator][i] = 0;
                }
                for(int i=bufferArrayMinIterator; i<bufferArray.GetSize(); i++)
                {
                    bufferArray[*siterator][i] = 0;
                }
            }
        }

    }
    return bufferArray;
}

FloatM1D BluetoothResults::DemodGetMaxDriftFromPreamble() const
{
    FloatM1D bufferArray(1,0);
    const UnsignedM NumBurstsAnalyzedM = DemodGetNumBurstsAnalyzed();
    
    UnsignedM1D PacketType = DemodGetPacketType();
    
    if(result()->setup()->IsCalcEnabled() && NumBurstsAnalyzedM.AnyGreater(0))
    {
        if(result()->setup()->IsWrongDeviceId()) {
            return bufferArray;
        }
        
        const StringS resultsBufferName = StringS((result()->setup()->GetMaxDriftFromPreambleBufferName()).c_str());
        
        UnsignedM resultSize(DATABUFF.WaitForData(resultsBufferName, result()->setup()->CapturePin(),result()->setup()->DataTimeout()));

        BoolM calcIsDone = DemodGetIsCalcDone();


        for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
        {
            if((resultSize[*siterator] == 0) && calcIsDone[*siterator])
            {
                for(int i=0; i<NumBurstsAnalyzedM[*siterator]; i++)
                {
                    if(PacketType[*siterator][i] == 2)
                    {
                        UTL_ReportError(UTL_ERR_GENERIC_WARNING, "BluetoothResults::DemodGetMaxDriftFromPreamble()->ERROR->Timeout while reading results!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
                        return bufferArray;
                    }
                }
            }
        }
        
        DATABUFF.Read(resultsBufferName, result()->setup()->CapturePin(), bufferArray);

        for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
        {
            if(!calcIsDone[*siterator])
            {
                for(int i=0; i<bufferArray.GetSize(); i++)
                {
                    bufferArray[*siterator][i] = 0;
                }
            }
            else
            {
                unsigned bufferArrayMinIterator = (int)NumBurstsAnalyzedM[*siterator] <= bufferArray.GetSize() ? (int)NumBurstsAnalyzedM[*siterator] : bufferArray.GetSize();
                for(int i=0; i<bufferArrayMinIterator; i++)
                {
                    if(PacketType[*siterator][i] != 2 && bufferArray.GetSize() > 0)
                        bufferArray[*siterator][i] = 0;
                }
                for(int i=bufferArrayMinIterator; i<bufferArray.GetSize(); i++)
                {
                    bufferArray[*siterator][i] = 0;
                }
            }
        }

    }
    return bufferArray;
}

UnsignedM1D BluetoothResults::DemodGetBurstDuration() const
{
    UnsignedM1D bufferArray(1,0);
    const UnsignedM NumBurstsAnalyzedM = DemodGetNumBurstsAnalyzed();
    if(result()->setup()->IsCalcEnabled() && NumBurstsAnalyzedM.AnyGreater(0))
    {
        if(result()->setup()->IsWrongDeviceId()) {
            return bufferArray;
        }
        
        BoolM calcIsDone = DemodGetIsCalcDone();

        const StringS resultsBufferName = StringS((result()->setup()->GetBurstDurationBufferName()).c_str());
        
        UnsignedM resultSize(DATABUFF.WaitForData(resultsBufferName, result()->setup()->CapturePin(),result()->setup()->DataTimeout()));

        bool timeoutSiteBurst = false;
        for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
        {
            if(resultSize[*siterator] == 0 && calcIsDone[*siterator])
            {
                timeoutSiteBurst = true;
                break;
            }
        }

        if(timeoutSiteBurst)
        {
            UTL_ReportError(UTL_ERR_GENERIC_WARNING, "BluetoothResults::DemodGetBurstDuration()->ERROR->Timeout while reading results!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
            return bufferArray;
        }
        FloatM1D bufferArrayTemp;
        DATABUFF.Read(resultsBufferName, result()->setup()->CapturePin(), bufferArrayTemp);
        bufferArray = bufferArrayTemp;

        //no need to check for packet types here
        for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
        {
            if(!calcIsDone[*siterator])
            {
                for(int i=0; i<bufferArray.GetSize(); i++)
                {
                    bufferArray[*siterator][i] = 0;
                }
            }
            else
            {
                for(int i=NumBurstsAnalyzedM[*siterator]; i<bufferArray.GetSize(); i++)
                {
                    bufferArray[*siterator][i] = 0;
                }
            }    
        }

    }
    return bufferArray;
}

UnsignedM1D BluetoothResults::DemodGetBurstStartIndices() const
{
    UnsignedM1D bufferArray(1,0);
    const UnsignedM NumBurstsAnalyzedM = DemodGetNumBurstsAnalyzed();
    if(result()->setup()->IsCalcEnabled() && NumBurstsAnalyzedM.AnyGreater(0)) 
    {
        if(result()->setup()->IsWrongDeviceId()) {
            return bufferArray;
        }
        
        BoolM calcIsDone = DemodGetIsCalcDone();

        const StringS resultsBufferName = StringS((result()->setup()->GetBurstStartIndicesBufferName()).c_str());
        
        UnsignedM resultSize(DATABUFF.WaitForData(resultsBufferName, result()->setup()->CapturePin(),result()->setup()->DataTimeout()));

        bool timeoutSiteBurst = false;
        for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
        {
            if(resultSize[*siterator] == 0 && calcIsDone[*siterator])
            {
                timeoutSiteBurst = true;
                break;
            }
        }

        if(timeoutSiteBurst)
        {
            UTL_ReportError(UTL_ERR_GENERIC_WARNING, "BluetoothResults::DemodGetBurstStartIndices()->ERROR->Timeout while reading results!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
            return bufferArray;
        }
        FloatM1D bufferArrayTemp;
        DATABUFF.Read(resultsBufferName, result()->setup()->CapturePin(), bufferArrayTemp);
        bufferArray = bufferArrayTemp;

        //no need to check for packet types here
        for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
        {
            if(!calcIsDone[*siterator])
            {
                for(int i=0; i<bufferArray.GetSize(); i++)
                {
                    bufferArray[*siterator][i] = 0;
                }
            }
            else
            {
                for(int i=NumBurstsAnalyzedM[*siterator]; i<bufferArray.GetSize(); i++)
                {
                    bufferArray[*siterator][i] = 0;
                }
            }    
        }
    }
    return bufferArray;
}

FloatM1D BluetoothResults::DemodGetNumSlots() const
{
    FloatM1D bufferArray(1,0);
    const UnsignedM NumBurstsAnalyzedM = DemodGetNumBurstsAnalyzed();
    if(result()->setup()->IsCalcEnabled() && NumBurstsAnalyzedM.AnyGreater(0))
    {
        if(result()->setup()->IsWrongDeviceId()) {
            return bufferArray;
        }
        
        BoolM calcIsDone = DemodGetIsCalcDone();

        const StringS resultsBufferName = StringS((result()->setup()->GetNumSlotsBufferName()).c_str());
        
        UnsignedM resultSize(DATABUFF.WaitForData(resultsBufferName, result()->setup()->CapturePin(),result()->setup()->DataTimeout()));

        bool timeoutSiteBurst = false;
        for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
        {
            if(resultSize[*siterator] == 0 && calcIsDone[*siterator])
            {
                timeoutSiteBurst = true;
                break;
            }
        }

        if(timeoutSiteBurst) 
        {
            UTL_ReportError(UTL_ERR_GENERIC_WARNING, "BluetoothResults::DemodGetNumSlots()->ERROR->Timeout while reading results!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
            return bufferArray;
        }
        
        DATABUFF.Read(resultsBufferName, result()->setup()->CapturePin(), bufferArray);

        //no need to check for packet types here
        for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
        {
            if(!calcIsDone[*siterator])
            {
                for(int i=0; i<bufferArray.GetSize(); i++)
                {
                    bufferArray[*siterator][i] = 0;
                }
            }
            else
            {
                for(int i=NumBurstsAnalyzedM[*siterator]; i<bufferArray.GetSize(); i++)
                {
                    bufferArray[*siterator][i] = 0;
                }
            }    
        }

    }
    return bufferArray;
}

FloatM1D BluetoothResults::DemodGetSyncStartIndices() const
{
    FloatM1D bufferArray(1,0);
    const UnsignedM NumBurstsAnalyzedM = DemodGetNumBurstsAnalyzed();
    if(result()->setup()->IsCalcEnabled() && NumBurstsAnalyzedM.AnyGreater(0))
    {
        if(result()->setup()->IsWrongDeviceId()) {
            return bufferArray;
        }
        
        BoolM calcIsDone = DemodGetIsCalcDone();

        const StringS resultsBufferName = StringS((result()->setup()->GetSyncStartIndicesBufferName()).c_str());
        
        UnsignedM resultSize(DATABUFF.WaitForData(resultsBufferName, result()->setup()->CapturePin(),result()->setup()->DataTimeout()));

        bool timeoutSiteBurst = false;
        for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
        {
            if(resultSize[*siterator] == 0 && calcIsDone[*siterator])
            {
                timeoutSiteBurst = true;
                break;
            }
        }

        if(timeoutSiteBurst) 
        {
            UTL_ReportError(UTL_ERR_GENERIC_WARNING, "BluetoothResults::DemodGetSyncStartIndices()->ERROR->Timeout while reading results!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
            return bufferArray;
        }
        
        DATABUFF.Read(resultsBufferName, result()->setup()->CapturePin(), bufferArray);

        //no need to check for packet types here
        for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
        {
            if(!calcIsDone[*siterator])
            {
                for(int i=0; i<bufferArray.GetSize(); i++)
                {
                    bufferArray[*siterator][i] = 0;
                }
            }
            else
            {
                for(int i=NumBurstsAnalyzedM[*siterator]; i<bufferArray.GetSize(); i++)
                {
                    bufferArray[*siterator][i] = 0;
                }
            }    
        }
    }
    return bufferArray;
}

UnsignedM1D BluetoothResults::DemodGetPduStartIndex() const
{
    UnsignedM1D bufferArray(1,0);
    const UnsignedM NumBurstsAnalyzedM = DemodGetNumBurstsAnalyzed();
    if(result()->setup()->IsCalcEnabled() && NumBurstsAnalyzedM.AnyGreater(0))
    {
        if(result()->setup()->IsWrongDeviceId()) {
            return bufferArray;
        }
        
        BoolM calcIsDone = DemodGetIsCalcDone();

        const StringS resultsBufferName = StringS((result()->setup()->GetPduStartIndexBufferName()).c_str());
        
        UnsignedM resultSize(DATABUFF.WaitForData(resultsBufferName, result()->setup()->CapturePin(),result()->setup()->DataTimeout()));

        bool timeoutSiteBurst = false;
        for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
        {
            if(resultSize[*siterator] == 0 && calcIsDone[*siterator])
            {
                timeoutSiteBurst = true;
                break;
            }
        }

        if(timeoutSiteBurst) 
        {
            UTL_ReportError(UTL_ERR_GENERIC_WARNING, "BluetoothResults::DemodGetPduStartIndex()->ERROR->Timeout while reading results!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
            return bufferArray;
        }
        FloatM1D bufferArrayTemp;
        DATABUFF.Read(resultsBufferName, result()->setup()->CapturePin(), bufferArrayTemp);
        bufferArray = bufferArrayTemp;

        //no need to check for packet types here
        for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
        {
            if(!calcIsDone[*siterator])
            {
                for(int i=0; i<bufferArray.GetSize(); i++)
                {
                    bufferArray[*siterator][i] = 0;
                }
            }
            else
            {
                for(int i=NumBurstsAnalyzedM[*siterator]; i<bufferArray.GetSize(); i++)
                {
                    bufferArray[*siterator][i] = 0;
                }
            }    
        }
    }
    return bufferArray;
}

UnsignedM1D BluetoothResults::DemodGetPacketType() const
{
    UnsignedM1D bufferArray(1,0);

    BluetoothResults *rp = const_cast<BluetoothResults *> (this);
    rp->result()->checkCalcSync();
    if(result()->getPacketTypeTempBool())
        bufferArray = result()->getPacketTypeTemp();
    else
    {
        const UnsignedM NumBurstsAnalyzedM = DemodGetNumBurstsAnalyzed();
        if(result()->setup()->IsCalcEnabled() && NumBurstsAnalyzedM.AnyGreater(0))
        {
            if(result()->setup()->IsWrongDeviceId()) {
                return bufferArray;
            }
            
            BoolM calcIsDone = DemodGetIsCalcDone();

            const StringS resultsBufferName = StringS((result()->setup()->GetPacketTypeBufferName()).c_str());
            
            UnsignedM resultSize(DATABUFF.WaitForData(resultsBufferName, result()->setup()->CapturePin(),result()->setup()->DataTimeout()));

            bool timeoutSiteBurst = false;
            for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
            {
                if(resultSize[*siterator] == 0 && calcIsDone[*siterator])
                {
                    timeoutSiteBurst = true;
                    break;
                }
            }

            if(timeoutSiteBurst) 
            {
                UTL_ReportError(UTL_ERR_GENERIC_WARNING, "BluetoothResults::DemodGetPacketType()->ERROR->Timeout while reading results!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
                return bufferArray;
            }
            FloatM1D bufferArrayTemp;
            DATABUFF.Read(resultsBufferName, result()->setup()->CapturePin(), bufferArrayTemp);

            bufferArray.Resize(bufferArrayTemp.GetSize(), SV_CONTENT_KEEP);

            //no need to check for packet types here
            for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
            {
                if(!calcIsDone[*siterator])
                {
                    for(int i=0; i<bufferArrayTemp.GetSize(); i++)
                    {
                        bufferArray[*siterator][i] = 0;
                    }
                }
                else
                {
                    unsigned bufferArrayMinIterator = (int)NumBurstsAnalyzedM[*siterator] <= bufferArrayTemp.GetSize() ? (int)NumBurstsAnalyzedM[*siterator] : bufferArrayTemp.GetSize();
                    for(int i=0; i<bufferArrayMinIterator; i++)
                    {
                        if(bufferArrayTemp.GetSize() > 0)
                            bufferArray[*siterator][i] = (unsigned)bufferArrayTemp[*siterator][i];
                    }
                    for(int i=bufferArrayMinIterator; i<bufferArrayTemp.GetSize(); i++)
                    {
                        bufferArray[*siterator][i] = 0;
                    }
                }    
            }
        }
        
        rp->result()->setPacketTypeTemp(bufferArray);
        rp->result()->setPacketTypeTempBool(true);
    }
    return bufferArray;
}

UnsignedM1D BluetoothResults::DemodGetPduLengthOctets() const
{
    UnsignedM1D bufferArray(1,0);
    const UnsignedM NumBurstsAnalyzedM = DemodGetNumBurstsAnalyzed();
    if(result()->setup()->IsCalcEnabled() && NumBurstsAnalyzedM.AnyGreater(0)) 
    {
        if(result()->setup()->IsWrongDeviceId()) {
            return bufferArray;
        }
        
        BoolM calcIsDone = DemodGetIsCalcDone();
        const StringS resultsBufferName = StringS((result()->setup()->GetPduLengthOctetsBufferName()).c_str());
        
        UnsignedM resultSize(DATABUFF.WaitForData(resultsBufferName, result()->setup()->CapturePin(),result()->setup()->DataTimeout()));

        bool timeoutSiteBurst = false;
        for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
        {
            if(resultSize[*siterator] == 0 && calcIsDone[*siterator])
            {
                timeoutSiteBurst = true;
                break;
            }
        }

        if(timeoutSiteBurst) 
        {
            UTL_ReportError(UTL_ERR_GENERIC_WARNING, "BluetoothResults::DemodGetPduLengthOctets()->ERROR->Timeout while reading results!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
            return bufferArray;
        }
        FloatM1D bufferArrayTemp;
        DATABUFF.Read(resultsBufferName, result()->setup()->CapturePin(), bufferArrayTemp);
        bufferArray = bufferArrayTemp;

        //no need to check for packet types here
        for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
        {
            if(!calcIsDone[*siterator])
            {
                for(int i=0; i<bufferArrayTemp.GetSize(); i++)
                {
                    bufferArray[*siterator][i] = 0;
                }
            }
            else
            {
                for(int i=NumBurstsAnalyzedM[*siterator]; i<bufferArrayTemp.GetSize(); i++)
                {
                    bufferArray[*siterator][i] = 0;
                }
            }    
        }
    }
    return bufferArray;
}

BoolM1D BluetoothResults::DemodGetValidSync() const
{
    FloatM1D bufferArray(1,0);
    BoolM1D bufferArrayBool(1,false);
    const UnsignedM NumBurstsAnalyzedM = DemodGetNumBurstsAnalyzed();
    if(result()->setup()->IsCalcEnabled() && NumBurstsAnalyzedM.AnyGreater(0)) 
    {
        if(result()->setup()->IsWrongDeviceId()) {
            return bufferArrayBool;
        }
        
        BoolM calcIsDone = DemodGetIsCalcDone();

        const StringS resultsBufferName = StringS((result()->setup()->GetValidSyncBufferName()).c_str());
        
        UnsignedM resultSize(DATABUFF.WaitForData(resultsBufferName, result()->setup()->CapturePin(),result()->setup()->DataTimeout()));

        bool timeoutSiteBurst = false;
        for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
        {
            if(resultSize[*siterator] == 0 && calcIsDone[*siterator])
            {
                timeoutSiteBurst = true;
                break;
            }
        }

        if(timeoutSiteBurst) 
        {
            UTL_ReportError(UTL_ERR_GENERIC_WARNING, "BluetoothResults::DemodGetValidSync()->ERROR->Timeout while reading results!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
            return bufferArrayBool;
        }
        
        DATABUFF.Read(resultsBufferName, result()->setup()->CapturePin(), bufferArray);

        int maxNumBurstsAnalyzed = DemodGetMaxNumBurstsAnalyzed();
        bufferArrayBool.Resize(maxNumBurstsAnalyzed, SV_CONTENT_KEEP);

        //no need to check for packet types here
        for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
        {
            if(!calcIsDone[*siterator])
            {
                for(int i=0; i<maxNumBurstsAnalyzed; i++)
                    bufferArrayBool[*siterator][i] = false;
            }
            else
            {
                unsigned bufferArrayMinIterator = (int)NumBurstsAnalyzedM[*siterator] <= bufferArray.GetSize() ? (int)NumBurstsAnalyzedM[*siterator] : bufferArray.GetSize();
                for(int i=0; i<bufferArrayMinIterator; i++)
                {
                    bufferArrayBool[*siterator][i] = (bool)bufferArray[*siterator][i];
                }
                for(int i=bufferArrayMinIterator; i<maxNumBurstsAnalyzed; i++)
                {
                    bufferArrayBool[*siterator][i] = false;
                }
            }
        }
    }
    return bufferArrayBool;
}

FloatM1D BluetoothResults::BluetoothResultsImpl::DemodGetDemodSignalImpl(const BluetoothResults& bluetoothResult) 
{
    FloatM1D bufferArray(1,0);

    const UnsignedM NumBurstsAnalyzedM = bluetoothResult.DemodGetNumBurstsAnalyzed();
    if(bluetoothResult.result()->setup()->IsCalcEnabled() && NumBurstsAnalyzedM.AnyGreater(0)) 
    {
        if(bluetoothResult.result()->setup()->IsWrongDeviceId()) {
            return bufferArray;
        }
        BoolM calcIsDone = bluetoothResult.DemodGetIsCalcDone();
        const StringS resultsBufferName = StringS((bluetoothResult.result()->setup()->GetDemodSignalBufferName()).c_str());
        
        UnsignedM resultSize(DATABUFF.WaitForData(resultsBufferName, bluetoothResult.result()->setup()->CapturePin(),bluetoothResult.result()->setup()->DataTimeout()));

        bool timeoutSiteBurst = false;
        for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
        {
            if(resultSize[*siterator] == 0 && calcIsDone[*siterator])
            {
                timeoutSiteBurst = true;
                break;
            }
        }

        if(timeoutSiteBurst) 
        {
            UTL_ReportError(UTL_ERR_GENERIC_WARNING, "BluetoothResults::DemodGetDemodSignalImpl()->ERROR->Timeout while reading results!", bluetoothResult.result()->setup()->CapturePin(), NO_SITES, StringS( (bluetoothResult.result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
            return bufferArray;
        }
        
        DATABUFF.Read(resultsBufferName, bluetoothResult.result()->setup()->CapturePin(), bufferArray);
    }
    return bufferArray;
}
FloatM1D BluetoothResults::BluetoothResultsImpl::DemodGetDemodSignalDataStruc(const BluetoothResults& bluetoothResult) 
{
    FloatM1D bufferArray(1,0);
    
    UnsignedM1D PacketType = bluetoothResult.DemodGetPacketType();
    const UnsignedM NumBurstsAnalyzedM = bluetoothResult.DemodGetNumBurstsAnalyzed();
    if(bluetoothResult.result()->setup()->IsCalcEnabled() && NumBurstsAnalyzedM.AnyGreater(0)) 
    {
        if(bluetoothResult.result()->setup()->IsWrongDeviceId()) {
            return bufferArray;
        }
        BoolM calcIsDone = bluetoothResult.DemodGetIsCalcDone();
        const StringS resultsBufferName = StringS((bluetoothResult.result()->setup()->GetDemodSignalDataStrucBufferName()).c_str());
        
        UnsignedM resultSize(DATABUFF.WaitForData(resultsBufferName, bluetoothResult.result()->setup()->CapturePin(),bluetoothResult.result()->setup()->DataTimeout()));

        bool timeoutSiteBurst = false;
        for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
        {
            if(resultSize[*siterator] == 0 && calcIsDone[*siterator])
            {
                timeoutSiteBurst = true;
                break;
            }
        }

        if(timeoutSiteBurst) 
        {
            UTL_ReportError(UTL_ERR_GENERIC_WARNING, "BluetoothResults::DemodGetDemodSignalDataStruc()->ERROR->Timeout while reading results!", bluetoothResult.result()->setup()->CapturePin(), NO_SITES, StringS( (bluetoothResult.result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
            return bufferArray;
        }
        
        DATABUFF.Read(resultsBufferName, bluetoothResult.result()->setup()->CapturePin(), bufferArray);

        for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
        {
            if(!calcIsDone[*siterator])
            {
                for(int i=0; i<bufferArray.GetSize(); i++)
                {
                    bufferArray[*siterator][i] = 0;
                }
            }
            else
            {
                unsigned bufferArrayMinIterator = (int)NumBurstsAnalyzedM[*siterator] <= bufferArray.GetSize() ? (int)NumBurstsAnalyzedM[*siterator] : bufferArray.GetSize();
                for(int i=0; i<bufferArrayMinIterator; i++)
                {
                    if(PacketType[*siterator][i] != 1 && PacketType[*siterator][i] != 2 && bufferArray.GetSize() > 0)
                        bufferArray[*siterator][i] = 0;
                }
                for(int i=bufferArrayMinIterator; i<bufferArray.GetSize(); i++)
                {
                    bufferArray[*siterator][i] = 0;
                }
            }
        }
        
    }
    return bufferArray;
}

FloatM1D BluetoothResults::BluetoothResultsImpl::DemodGetFxCcfImpl(const BluetoothResults& bluetoothResult)
{
    FloatM1D bufferArray(1,0);
    
    const UnsignedM NumBurstsAnalyzedM = bluetoothResult.DemodGetNumBurstsAnalyzed();
    if(bluetoothResult.result()->setup()->IsCalcEnabled() && NumBurstsAnalyzedM.AnyGreater(0))
    {
        if(bluetoothResult.result()->setup()->IsWrongDeviceId()) {
            return bufferArray;
        }
        BoolM calcIsDone = bluetoothResult.DemodGetIsCalcDone();
        const StringS resultsBufferName = StringS((bluetoothResult.result()->setup()->GetFxCcfBufferName()).c_str());
        
        UnsignedM resultSize(DATABUFF.WaitForData(resultsBufferName, bluetoothResult.result()->setup()->CapturePin(),bluetoothResult.result()->setup()->DataTimeout()));

        for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
        {
            if((resultSize[*siterator] == 0) && calcIsDone[*siterator])
            {
                UnsignedM1D PacketType = bluetoothResult.DemodGetPacketType();
                for(int i=0; i<NumBurstsAnalyzedM[*siterator]; i++)
                {
                    if(PacketType[*siterator][i] == 1 || PacketType[*siterator][i] == 2)
                    {
                        UTL_ReportError(UTL_ERR_GENERIC_WARNING, "BluetoothResults::DemodGetFxCcfImpl()->ERROR->Timeout while reading results!", bluetoothResult.result()->setup()->CapturePin(), NO_SITES, StringS( (bluetoothResult.result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
                        return bufferArray;
                    }
                }
            }
        }
        
        DATABUFF.Read(resultsBufferName, bluetoothResult.result()->setup()->CapturePin(), bufferArray);
    }
    return bufferArray;
}
FloatM1D BluetoothResults::BluetoothResultsImpl::DemodGetFxCcfDataStruc(const BluetoothResults& bluetoothResult)
{
    FloatM1D bufferArray(1,0);
    
    UnsignedM1D PacketType = bluetoothResult.DemodGetPacketType();
    const UnsignedM NumBurstsAnalyzedM = bluetoothResult.DemodGetNumBurstsAnalyzed();
    if(bluetoothResult.result()->setup()->IsCalcEnabled() && NumBurstsAnalyzedM.AnyGreater(0))
    {
        if(bluetoothResult.result()->setup()->IsWrongDeviceId()) {
            return bufferArray;
        }
        BoolM calcIsDone = bluetoothResult.DemodGetIsCalcDone();
        const StringS resultsBufferName = StringS((bluetoothResult.result()->setup()->GetFxCcfDataStrucBufferName()).c_str());
        
        UnsignedM resultSize(DATABUFF.WaitForData(resultsBufferName, bluetoothResult.result()->setup()->CapturePin(),bluetoothResult.result()->setup()->DataTimeout()));

        for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
        {
            if((resultSize[*siterator] == 0) && calcIsDone[*siterator])
            {
                for(int i=0; i<NumBurstsAnalyzedM[*siterator]; i++)
                {
                    if(PacketType[*siterator][i] == 1 || PacketType[*siterator][i] == 2)
                    {
                        UTL_ReportError(UTL_ERR_GENERIC_WARNING, "BluetoothResults::DemodGetFxCcfDataStruc()->ERROR->Timeout while reading results!", bluetoothResult.result()->setup()->CapturePin(), NO_SITES, StringS( (bluetoothResult.result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
                        return bufferArray;
                    }
                }
            }
        }
        
        DATABUFF.Read(resultsBufferName, bluetoothResult.result()->setup()->CapturePin(), bufferArray);

        for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
        {
            if(!calcIsDone[*siterator])
            {
                for(int i=0; i<bufferArray.GetSize(); i++)
                {
                    bufferArray[*siterator][i] = 0;
                }
            }
            else
            {
                unsigned bufferArrayMinIterator = (int)NumBurstsAnalyzedM[*siterator] <= bufferArray.GetSize() ? (int)NumBurstsAnalyzedM[*siterator] : bufferArray.GetSize();
                for(int i=0; i<bufferArrayMinIterator; i++)
                {
                    if(PacketType[*siterator][i] != 1 && PacketType[*siterator][i] != 2 && bufferArray.GetSize() > 0)
                        bufferArray[*siterator][i] = 0;
                }
                for(int i=bufferArrayMinIterator; i<bufferArray.GetSize(); i++)
                {
                    bufferArray[*siterator][i] = 0;
                }
            }
        }
    }
    return bufferArray;
}

FloatM1D BluetoothResults::BluetoothResultsImpl::DemodGetdFxMaxValuesImpl(const BluetoothResults& bluetoothResult) const
{
    FloatM1D bufferArray(1,0);

    const UnsignedM NumBurstsAnalyzedM = bluetoothResult.DemodGetNumBurstsAnalyzed();

    BoolM calcIsDone = bluetoothResult.DemodGetIsCalcDone();
    if(bluetoothResult.result()->setup()->IsCalcEnabled() && NumBurstsAnalyzedM.AnyGreater(0))
    {
        if(bluetoothResult.result()->setup()->IsWrongDeviceId()) {
            return bufferArray;
        }
        
        const StringS resultsBufferName = StringS((bluetoothResult.result()->setup()->GetdFxMaxValuesBufferName()).c_str());
        
        UnsignedM resultSize(DATABUFF.WaitForData(resultsBufferName, bluetoothResult.result()->setup()->CapturePin(),bluetoothResult.result()->setup()->DataTimeout()));

        for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
        {
            if((resultSize[*siterator] == 0) && calcIsDone[*siterator])
            {
                UnsignedM1D PacketType = bluetoothResult.DemodGetPacketType();
                for(int i=0; i<NumBurstsAnalyzedM[*siterator]; i++)
                {
                    if(PacketType[*siterator][i] == 1 || PacketType[*siterator][i] == 2)
                    {
                        UTL_ReportError(UTL_ERR_GENERIC_WARNING, "BluetoothResults::DemodGetdFxMaxValuesImpl()->ERROR->Timeout while reading results!", bluetoothResult.result()->setup()->CapturePin(), NO_SITES, StringS( (bluetoothResult.result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
                        return bufferArray;
                    }
                }
            }
        }
        
        DATABUFF.Read(resultsBufferName, bluetoothResult.result()->setup()->CapturePin(), bufferArray);
    }
    return bufferArray;
}
FloatM1D BluetoothResults::BluetoothResultsImpl::DemodGetdFxMaxValuesDataStruc(const BluetoothResults& bluetoothResult) const
{
    FloatM1D bufferArray(1,0);
    
    UnsignedM1D PacketType = bluetoothResult.DemodGetPacketType();
    const UnsignedM NumBurstsAnalyzedM = bluetoothResult.DemodGetNumBurstsAnalyzed();
    BoolM calcIsDone = bluetoothResult.DemodGetIsCalcDone();
    if(bluetoothResult.result()->setup()->IsCalcEnabled() && NumBurstsAnalyzedM.AnyGreater(0))
    {
        if(bluetoothResult.result()->setup()->IsWrongDeviceId()) {
            return bufferArray;
        }
        
        const StringS resultsBufferName = StringS((bluetoothResult.result()->setup()->GetdFxMaxValuesDataStrucBufferName()).c_str());
        
        UnsignedM resultSize(DATABUFF.WaitForData(resultsBufferName, bluetoothResult.result()->setup()->CapturePin(),bluetoothResult.result()->setup()->DataTimeout()));

        for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
        {
            if((resultSize[*siterator] == 0) && calcIsDone[*siterator])
            {
                for(int i=0; i<NumBurstsAnalyzedM[*siterator]; i++)
                {
                    if(PacketType[*siterator][i] == 1 || PacketType[*siterator][i] == 2)
                    {
                        UTL_ReportError(UTL_ERR_GENERIC_WARNING, "BluetoothResults::DemodGetdFxMaxValuesDataStruc()->ERROR->Timeout while reading results!", bluetoothResult.result()->setup()->CapturePin(), NO_SITES, StringS( (bluetoothResult.result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
                        return bufferArray;
                    }
                }
            }
        }
        
        DATABUFF.Read(resultsBufferName, bluetoothResult.result()->setup()->CapturePin(), bufferArray);

        for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
        {
            if(!calcIsDone[*siterator])
            {
                for(int i=0; i<bufferArray.GetSize(); i++)
                {
                    bufferArray[*siterator][i] = 0;
                }
            }
            else
            {
                unsigned bufferArrayMinIterator = (int)NumBurstsAnalyzedM[*siterator] <= bufferArray.GetSize() ? (int)NumBurstsAnalyzedM[*siterator] : bufferArray.GetSize();
                for(int i=0; i<bufferArrayMinIterator; i++)
                {
                    if(PacketType[*siterator][i] != 1 && PacketType[*siterator][i] != 2 && bufferArray.GetSize() > 0)
                        bufferArray[*siterator][i] = 0;
                }
                for(int i=bufferArrayMinIterator; i<bufferArray.GetSize(); i++)
                {
                    bufferArray[*siterator][i] = 0;
                }
            }
        }
    }
    return bufferArray;
}

FloatM1D BluetoothResults::BluetoothResultsImpl::DemodGetFnImpl(const BluetoothResults& bluetoothResult) 
{
    FloatM1D bufferArray(1,0);

    const UnsignedM NumBurstsAnalyzedM = bluetoothResult.DemodGetNumBurstsAnalyzed();
    if(bluetoothResult.result()->setup()->IsCalcEnabled() && NumBurstsAnalyzedM.AnyGreater(0))
    {
        if(bluetoothResult.result()->setup()->IsWrongDeviceId()) {
            return bufferArray;
        }
        
        const StringS resultsBufferName = StringS((bluetoothResult.result()->setup()->GetFnBufferName()).c_str());
        
        UnsignedM resultSize(DATABUFF.WaitForData(resultsBufferName, bluetoothResult.result()->setup()->CapturePin(),bluetoothResult.result()->setup()->DataTimeout()));

        BoolM calcIsDone = bluetoothResult.DemodGetIsCalcDone();

        // bool timeoutSiteBurst = false;
        for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
        {
            if((resultSize[*siterator] == 0) && calcIsDone[*siterator])
            {
                UnsignedM1D PacketType = bluetoothResult.DemodGetPacketType();
                for(int i=0; i<NumBurstsAnalyzedM[*siterator]; i++)
                {
                    if(PacketType[*siterator][i] == 2)
                    {
                        UTL_ReportError(UTL_ERR_GENERIC_WARNING, "BluetoothResults::DemodGetFnImpl()->ERROR->Timeout while reading results!", bluetoothResult.result()->setup()->CapturePin(), NO_SITES, StringS( (bluetoothResult.result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
                        return bufferArray;
                    }
                }
            }
        }
        
        DATABUFF.Read(resultsBufferName, bluetoothResult.result()->setup()->CapturePin(), bufferArray);
    }
    return bufferArray;
}
FloatM1D BluetoothResults::BluetoothResultsImpl::DemodGetFnDataStruc(const BluetoothResults& bluetoothResult) 
{
    FloatM1D bufferArray(1,0);

    const UnsignedM NumBurstsAnalyzedM = bluetoothResult.DemodGetNumBurstsAnalyzed();
    UnsignedM1D PacketType = bluetoothResult.DemodGetPacketType();
    if(bluetoothResult.result()->setup()->IsCalcEnabled() && NumBurstsAnalyzedM.AnyGreater(0))
    {
        if(bluetoothResult.result()->setup()->IsWrongDeviceId()) {
            return bufferArray;
        }
        
        const StringS resultsBufferName = StringS((bluetoothResult.result()->setup()->GetFnDataStrucBufferName()).c_str());
        
        UnsignedM resultSize(DATABUFF.WaitForData(resultsBufferName, bluetoothResult.result()->setup()->CapturePin(),bluetoothResult.result()->setup()->DataTimeout()));

        BoolM calcIsDone = bluetoothResult.DemodGetIsCalcDone();

        for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
        {
            if((resultSize[*siterator] == 0) && calcIsDone[*siterator])
            {
                for(int i=0; i<NumBurstsAnalyzedM[*siterator]; i++)
                {
                    if(PacketType[*siterator][i] == 2)
                    {
                        UTL_ReportError(UTL_ERR_GENERIC_WARNING, "BluetoothResults::DemodGetFnDataStruc()->ERROR->Timeout while reading results!", bluetoothResult.result()->setup()->CapturePin(), NO_SITES, StringS( (bluetoothResult.result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
                        return bufferArray;
                    }
                }
            }
        }
        
        DATABUFF.Read(resultsBufferName, bluetoothResult.result()->setup()->CapturePin(), bufferArray);

        for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
        {
            if(!calcIsDone[*siterator])
            {
                for(int i=0; i<bufferArray.GetSize(); i++)
                {
                    bufferArray[*siterator][i] = 0;
                }
            }
            else
            {
                unsigned bufferArrayMinIterator = (int)NumBurstsAnalyzedM[*siterator] <= bufferArray.GetSize() ? (int)NumBurstsAnalyzedM[*siterator] : bufferArray.GetSize();
                for(int i=0; i<bufferArrayMinIterator; i++)
                {
                    if(PacketType[*siterator][i] != 2 && bufferArray.GetSize()>0)
                        bufferArray[*siterator][i] = 0;
                }
                for(int i=bufferArrayMinIterator; i<bufferArray.GetSize(); i++)
                {
                    bufferArray[*siterator][i] = 0;
                }
            }
        }
    }
    return bufferArray;
}

FloatM1D BluetoothResults::BluetoothResultsImpl::DemodGetDriftPer50usImpl(const BluetoothResults& bluetoothResult)
{
    FloatM1D bufferArray(1,0);

    const UnsignedM NumBurstsAnalyzedM = bluetoothResult.DemodGetNumBurstsAnalyzed();
    if(bluetoothResult.result()->setup()->IsCalcEnabled() && NumBurstsAnalyzedM.AnyGreater(0))
    {
        if(bluetoothResult.result()->setup()->IsWrongDeviceId()) {
            return bufferArray;
        }
        BoolM calcIsDone = bluetoothResult.DemodGetIsCalcDone();
        const StringS resultsBufferName = StringS((bluetoothResult.result()->setup()->GetDriftPer50usBufferName()).c_str());
        
        UnsignedM resultSize(DATABUFF.WaitForData(resultsBufferName, bluetoothResult.result()->setup()->CapturePin(),bluetoothResult.result()->setup()->DataTimeout()));

        for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
        {
            if((resultSize[*siterator] == 0) && calcIsDone[*siterator])
            {
                UnsignedM1D PacketType = bluetoothResult.DemodGetPacketType();
                for(int i=0; i<NumBurstsAnalyzedM[*siterator]; i++)
                {
                    if(PacketType[*siterator][i] == 2)
                    {
                        UTL_ReportError(UTL_ERR_GENERIC_WARNING, "BluetoothResults::DemodGetDriftPer50usImpl()->ERROR->Timeout while reading results!", bluetoothResult.result()->setup()->CapturePin(), NO_SITES, StringS( (bluetoothResult.result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
                        return bufferArray;
                    }
                }
            }
        }
        
        DATABUFF.Read(resultsBufferName, bluetoothResult.result()->setup()->CapturePin(), bufferArray);
    }
    return bufferArray;
}
FloatM1D BluetoothResults::BluetoothResultsImpl::DemodGetDriftPer50usDataStruc(const BluetoothResults& bluetoothResult)
{
    FloatM1D bufferArray(1,0);

    const UnsignedM NumBurstsAnalyzedM = bluetoothResult.DemodGetNumBurstsAnalyzed();
    UnsignedM1D PacketType = bluetoothResult.DemodGetPacketType();
    if(bluetoothResult.result()->setup()->IsCalcEnabled() && NumBurstsAnalyzedM.AnyGreater(0))
    {
        if(bluetoothResult.result()->setup()->IsWrongDeviceId()) {
            return bufferArray;
        }
        BoolM calcIsDone = bluetoothResult.DemodGetIsCalcDone();
        const StringS resultsBufferName = StringS((bluetoothResult.result()->setup()->GetDriftPer50usDataStrucBufferName()).c_str());
        
        UnsignedM resultSize(DATABUFF.WaitForData(resultsBufferName, bluetoothResult.result()->setup()->CapturePin(),bluetoothResult.result()->setup()->DataTimeout()));

        for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
        {
            if((resultSize[*siterator] == 0) && calcIsDone[*siterator])
            {
                for(int i=0; i<NumBurstsAnalyzedM[*siterator]; i++)
                {
                    if(PacketType[*siterator][i] == 2)
                    {
                        UTL_ReportError(UTL_ERR_GENERIC_WARNING, "BluetoothResults::DemodGetDriftPer50usDataStruc()->ERROR->Timeout while reading results!", bluetoothResult.result()->setup()->CapturePin(), NO_SITES, StringS( (bluetoothResult.result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
                        return bufferArray;
                    }
                }
            }
        }
        
        DATABUFF.Read(resultsBufferName, bluetoothResult.result()->setup()->CapturePin(), bufferArray);

        for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
        {
            if(!calcIsDone[*siterator])
            {
                for(int i=0; i<bufferArray.GetSize(); i++)
                {
                    bufferArray[*siterator][i] = 0;
                }
            }
            else
            {
                unsigned bufferArrayMinIterator = (int)NumBurstsAnalyzedM[*siterator] <= bufferArray.GetSize() ? (int)NumBurstsAnalyzedM[*siterator] : bufferArray.GetSize();
                for(int i=0; i<bufferArrayMinIterator; i++)
                {
                    if(PacketType[*siterator][i] != 2 && bufferArray.GetSize() > 0)
                        bufferArray[*siterator][i] = 0;
                }
                for(int i=bufferArrayMinIterator; i<bufferArray.GetSize(); i++)
                {
                    bufferArray[*siterator][i] = 0;
                }
            }
        }
    }
    return bufferArray;
}

IntS BluetoothResults::DemodGetMaxNumBurstsAnalyzed() const
{   
    IntS maxNumBurstsAnalyzed = 0;
    UnsignedM NumBurstsAnalyzedM = DemodGetNumBurstsAnalyzed();
    if(result()->setup()->IsCalcEnabled() && NumBurstsAnalyzedM.AnyGreater(0))
    {
        if(result()->setup()->IsWrongDeviceId()) {
            return maxNumBurstsAnalyzed;
        }

        BoolM calcIsDone = DemodGetIsCalcDone();

        int numBurstsAnalyzed = 0;
        for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
        {
            if(calcIsDone[*siterator])
            {
                numBurstsAnalyzed = (int)NumBurstsAnalyzedM[*siterator];
                if (numBurstsAnalyzed > maxNumBurstsAnalyzed)
                    maxNumBurstsAnalyzed = numBurstsAnalyzed;
            }
        }
    }
    return maxNumBurstsAnalyzed;
}

FloatM2D BluetoothResults::DemodGetdFxMaxValues() const
{
    FloatM2D dFxMaxValues;
    dFxMaxValues.Resize(1,0);

    UnsignedM NumBurstsAnalyzedM = DemodGetNumBurstsAnalyzed();

    if(result()->setup()->IsCalcEnabled() && NumBurstsAnalyzedM.AnyGreater(0))
    {
        if(result()->setup()->IsWrongDeviceId()) {
            return dFxMaxValues;
        }

        BluetoothResults *rp = const_cast<BluetoothResults *> (this);
        rp->result()->checkCalcSync();
        if(result()->getdFxMaxValuesTempBool()){
            dFxMaxValues = result()->getdFxMaxValuesTemp();
        }
        else
        {
            UnsignedM1D PacketType = DemodGetPacketType();

            unsigned maxNumBurstsAnalyzed = (unsigned)DemodGetMaxNumBurstsAnalyzed();
            unsigned maxNumdFx = 0;
            int numBurstsAnalyzed = 0;
            int startIndexdFxMaxValues = 0;
            int burstSize  = 0;
            double tmpValue = 0;
            double *tp, *jp;

            FloatM1D dFxMaxValuesBufferArray = result()->DemodGetdFxMaxValuesImpl(*this);

            FloatM1D dFxMaxValuesBufferDataStrucArray = result()->DemodGetdFxMaxValuesDataStruc(*this);

            BoolM calcIsDone = DemodGetIsCalcDone();


            for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
            {
                if(calcIsDone[*siterator])
                {
                    numBurstsAnalyzed = (int)NumBurstsAnalyzedM[*siterator];
                    for (int i = 0; i < numBurstsAnalyzed; i++)
                    {
                        if((PacketType[*siterator][i]==1 || PacketType[*siterator][i]==2) && dFxMaxValuesBufferDataStrucArray[*siterator].GetSize()>0)
                        {
                            tmpValue = dFxMaxValuesBufferDataStrucArray[*siterator][i];
                            if ((unsigned)tmpValue > maxNumdFx)
                                maxNumdFx = tmpValue;
                        }
                    }
                }
            }
            dFxMaxValues.Resize(maxNumBurstsAnalyzed, maxNumdFx, 0);
            for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
            {
                if(calcIsDone[*siterator] && (dFxMaxValues[*siterator].GetSize() > 0))
                {
                    numBurstsAnalyzed = (int)NumBurstsAnalyzedM[*siterator];
                    startIndexdFxMaxValues = 0;
                    for (int bnum = 0; bnum < numBurstsAnalyzed; bnum++)
                    {
                        if ((PacketType[*siterator][bnum]==1 || PacketType[*siterator][bnum]==2) && dFxMaxValuesBufferDataStrucArray[*siterator].GetSize()>0)
                        {
                            dFxMaxValues[*siterator][bnum].GetPointers(tp, jp); 
                            burstSize = dFxMaxValuesBufferDataStrucArray[*siterator][bnum];
                            for (int i = 0; i < burstSize; i++)
                                tp[i] = dFxMaxValuesBufferArray[*siterator][startIndexdFxMaxValues + i];
                            startIndexdFxMaxValues += burstSize;
                        }
                    }
                }
            }
            rp->result()->setdFxMaxValuesTemp(dFxMaxValues);
            rp->result()->setdFxMaxValuesTempBool(true);
        }
    }
    return dFxMaxValues;
} // DemodGetdFxMaxNumValuesFinal()

UnsignedM1D BluetoothResults::DemodGetdFxMaxNumValuesPerBurst() const
{
    UnsignedM1D dFxMaxNumValuesPerBurst(1,0);
    UnsignedM NumBurstsAnalyzedM = DemodGetNumBurstsAnalyzed();
    UnsignedM1D PacketType = DemodGetPacketType();

    if(result()->setup()->IsCalcEnabled() && NumBurstsAnalyzedM.AnyGreater(0))
    {
        if(result()->setup()->IsWrongDeviceId()) {
            return dFxMaxNumValuesPerBurst;
        }

        BluetoothResults *rp = const_cast<BluetoothResults *> (this);
        rp->result()->checkCalcSync();
        if(result()->getdFxMaxNumValuesPerBurstTempBool()){
            dFxMaxNumValuesPerBurst = result()->getdFxMaxNumValuesPerBurstTemp();
        }
        else
        {
            int maxNumBurstsAnalyzed = DemodGetMaxNumBurstsAnalyzed();
            int numBurstsAnalyzed = 0;

            FloatM1D dFxMaxValuesBufferDataStrucArray = result()->DemodGetdFxMaxValuesDataStruc(*this);

            BoolM calcIsDone = DemodGetIsCalcDone();

            if (dFxMaxNumValuesPerBurst.GetSize() < maxNumBurstsAnalyzed)
                dFxMaxNumValuesPerBurst.Resize(maxNumBurstsAnalyzed, 0);
            
            for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
            {
                if(calcIsDone[*siterator])
                {
                    numBurstsAnalyzed = (int)NumBurstsAnalyzedM[*siterator];
                    for (int i = 0; i < numBurstsAnalyzed; i++)
                    {
                        if(PacketType[*siterator][i]==1 || PacketType[*siterator][i]==2)
                            dFxMaxNumValuesPerBurst[*siterator][i] = dFxMaxValuesBufferDataStrucArray[*siterator][i];
                    }
                }
            }

            rp->result()->setdFxMaxNumValuesPerBurstTemp(dFxMaxNumValuesPerBurst);
            rp->result()->setdFxMaxNumValuesPerBurstTempBool(true);
        }
    }
    return dFxMaxNumValuesPerBurst;
} // DemodGetdFxMaxNumValuesPerBurstFinal()

FloatM2D BluetoothResults::DemodGetFxCcfNumValues()
{
    FloatM2D FxCcf;
    FxCcf.Resize(1, 0);
    UnsignedM NumBurstsAnalyzedM = DemodGetNumBurstsAnalyzed();
    UnsignedM1D PacketType = DemodGetPacketType();
    
    if(result()->setup()->IsCalcEnabled() && NumBurstsAnalyzedM.AnyGreater(0))
    {
        if(result()->setup()->IsWrongDeviceId()) {
            return FxCcf;
        }

        unsigned maxNumBurstsAnalyzed = (unsigned)DemodGetMaxNumBurstsAnalyzed();
        unsigned maxNumCcf = 0;
        int numBurstsAnalyzed = 0;
        int startIndexFxCcf = 0;
        int burstSize  = 0;
        double tmpValue = 0;
        double *tp, *jp;

        FloatM1D FxCcfBufferArray = result()->DemodGetFxCcfImpl(*this);
        FloatM1D FxCcfBufferDataStrucArray = result()->DemodGetFxCcfDataStruc(*this);
        
        BoolM calcIsDone = DemodGetIsCalcDone();

        for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
        {
            if(calcIsDone[*siterator])
            {
                numBurstsAnalyzed = (int)NumBurstsAnalyzedM[*siterator];

                for (int i = 0; i < numBurstsAnalyzed; i++)
                {
                    if(PacketType[*siterator][i] == 1 || PacketType[*siterator][i] == 2)
                    tmpValue = FxCcfBufferDataStrucArray[*siterator][i];
                    if (tmpValue > maxNumCcf)
                        maxNumCcf = tmpValue;
                }
            }
        }
        
        FxCcf.Resize(maxNumBurstsAnalyzed, maxNumCcf, 0); // 2D array //SV_CONTENT_LOSE
        for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
        {
            if(calcIsDone[*siterator] && FxCcf[*siterator].GetSize() > 0)
            {
                numBurstsAnalyzed = (int)NumBurstsAnalyzedM[*siterator];
                startIndexFxCcf = 0;
                for (int bnum = 0; bnum < numBurstsAnalyzed; bnum++)
                {
                    if(PacketType[*siterator][bnum] == 1 || PacketType[*siterator][bnum] == 2)
                    {
                        FxCcf[*siterator][bnum].GetPointers(tp, jp);
                        burstSize = FxCcfBufferDataStrucArray[*siterator][bnum];
                        for (int i = 0; i < burstSize; i++)
                            tp[i] = FxCcfBufferArray[*siterator][startIndexFxCcf + i];
                        startIndexFxCcf += burstSize;
                    }
                }
            }
        }

    }
    return FxCcf;
} // DemodGetFxCcfNumValuesFinal()

UnsignedM1D BluetoothResults::DemodGetFxCcfNumValuesPerBurst()
{
    UnsignedM1D FxCcfNumValuesPerBurst(1,0);
    UnsignedM NumBurstsAnalyzedM = DemodGetNumBurstsAnalyzed();

    UnsignedM1D PacketType = DemodGetPacketType();
    
    if(result()->setup()->IsCalcEnabled() && NumBurstsAnalyzedM.AnyGreater(0))
    {
        if(result()->setup()->IsWrongDeviceId()) {
            return FxCcfNumValuesPerBurst;
        }

        unsigned maxNumBurstsAnalyzed = (unsigned)DemodGetMaxNumBurstsAnalyzed();
        int numBurstsAnalyzed = 0;

        FloatM1D FxCcfBufferDataStrucArray = result()->DemodGetFxCcfDataStruc(*this);
        
        BoolM calcIsDone = DemodGetIsCalcDone();

        if (FxCcfNumValuesPerBurst.GetSize() < maxNumBurstsAnalyzed)
            FxCcfNumValuesPerBurst.Resize(maxNumBurstsAnalyzed, 0);

        for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
        {
            if(calcIsDone[*siterator])
            {
                numBurstsAnalyzed = (int)NumBurstsAnalyzedM[*siterator];

                for (int i = 0; i < numBurstsAnalyzed; i++)
                {
                    if(PacketType[*siterator][i] == 1 || PacketType[*siterator][i] == 2)
                        FxCcfNumValuesPerBurst[*siterator][i] = FxCcfBufferDataStrucArray[*siterator][i];
                }
            }
        }
    }
    return FxCcfNumValuesPerBurst;
} // DemodGetFxCcfNumValuesPerBurstFinal()


FloatM2D BluetoothResults::DemodGetFn()
{
    FloatM2D Fn;
    Fn.Resize(1, 0);

    UnsignedM NumBurstsAnalyzedM = DemodGetNumBurstsAnalyzed();

    if(result()->setup()->IsCalcEnabled() && NumBurstsAnalyzedM.AnyGreater(0))
    {
        if(result()->setup()->IsWrongDeviceId()) {
            return Fn;
        }

        BluetoothResults *rp = const_cast<BluetoothResults *> (this);
        rp->result()->checkCalcSync();
        if(result()->getFnTempBool()){
            Fn = result()->getFnTemp();
        }
        else
        {
            UnsignedM1D PacketType = DemodGetPacketType();

            unsigned maxNumBurstsAnalyzed = (unsigned)DemodGetMaxNumBurstsAnalyzed();
            unsigned maxnumFn = 0;
            int numBurstsAnalyzed = 0;
            int startIndexFn = 0;
            int burstSize  = 0;
            double tmpValue = 0;
            double *tp, *jp;

            FloatM1D FnBufferArray = result()->DemodGetFnImpl(*this);
            FloatM1D FnBufferDataStrucArray = result()->DemodGetFnDataStruc(*this);
            
            BoolM calcIsDone = DemodGetIsCalcDone();

            for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
            {
                if(calcIsDone[*siterator])
                {
                    numBurstsAnalyzed = (int)NumBurstsAnalyzedM[*siterator];

                    for (int i = 0; i < numBurstsAnalyzed; i++)
                    {
                        if(PacketType[*siterator][i] == 2)
                        {
                            tmpValue = FnBufferDataStrucArray[*siterator][i];
                            if (tmpValue > maxnumFn)
                                maxnumFn = tmpValue;
                        }
                    }
                }
            }
            Fn.Resize(maxNumBurstsAnalyzed, maxnumFn, 0); // 2D array
        
            for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
            {
                if((Fn[*siterator].GetSize() > 0) && calcIsDone[*siterator])
                {
                    numBurstsAnalyzed = (int)NumBurstsAnalyzedM[*siterator];
                    startIndexFn = 0;
                    for (int bnum = 0; bnum < numBurstsAnalyzed; bnum++)
                    {
                        if (PacketType[*siterator][bnum] == 2)
                        {
                            Fn[*siterator][bnum].GetPointers(tp, jp);
                            burstSize = FnBufferDataStrucArray[*siterator][bnum];
                            for (int i = 0; i < burstSize; i++)
                                tp[i] = FnBufferArray[*siterator][startIndexFn + i]; 
                            startIndexFn += burstSize;
                        }
                    }
                }
            }

            result()->setFnTemp(Fn);
            result()->setFnTempBool(true);
        }
    }
    return Fn;
} // DemodGetFnNumValuesFinal()

UnsignedM1D BluetoothResults::DemodGetFnNumValuesPerBurst()
{
    UnsignedM1D FnNumValuesPerBurst(1,0);
    UnsignedM NumBurstsAnalyzedM = DemodGetNumBurstsAnalyzed();
    
    UnsignedM1D PacketType = DemodGetPacketType();
    
    if(result()->setup()->IsCalcEnabled() && NumBurstsAnalyzedM.AnyGreater(0))
    {
        if(result()->setup()->IsWrongDeviceId()) {
            return FnNumValuesPerBurst;
        }

        unsigned maxNumBurstsAnalyzed = (unsigned)DemodGetMaxNumBurstsAnalyzed();
        int numBurstsAnalyzed = 0;
        
        BoolM calcIsDone = DemodGetIsCalcDone();

        FloatM1D FnBufferDataStrucArray = result()->DemodGetFnDataStruc(*this);
        
         if (FnNumValuesPerBurst.GetSize() < maxNumBurstsAnalyzed)
            FnNumValuesPerBurst.Resize(maxNumBurstsAnalyzed, 0); 

        for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
        {
            numBurstsAnalyzed = (int)NumBurstsAnalyzedM[*siterator];
             
            if(calcIsDone[*siterator])
            {
                for (int i = 0; i < numBurstsAnalyzed; i++)
                {
                    if(PacketType[*siterator][i] == 2)
                        FnNumValuesPerBurst[*siterator][i] = FnBufferDataStrucArray[*siterator][i];
                }
            }
        }
    }
    return FnNumValuesPerBurst;
} // DemodGetFnNumValuesPerBurstFinal()


FloatM2D BluetoothResults::DemodGetDriftPer50usNumValues()
{
    FloatM2D DriftPer50us;
    DriftPer50us.Resize(1, 0);
    UnsignedM NumBurstsAnalyzedM = DemodGetNumBurstsAnalyzed();

    UnsignedM1D PacketType = DemodGetPacketType();
    
    if(result()->setup()->IsCalcEnabled() && NumBurstsAnalyzedM.AnyGreater(0))
    {
        if(result()->setup()->IsWrongDeviceId()) {
            return DriftPer50us;
        }

        unsigned maxNumBurstsAnalyzed = (unsigned)DemodGetMaxNumBurstsAnalyzed();
        unsigned maxnumDriftPer50us = 0;
        int numBurstsAnalyzed = 0 ;
        int startIndexDriftPer50us = 0;
        int burstSize  = 0;
        double tmpValue = 0;
        double *tp, *jp;

        FloatM1D DriftPer50usBufferArray = result()->DemodGetDriftPer50usImpl(*this);
        FloatM1D DriftPer50usBufferDataStrucArray = result()->DemodGetDriftPer50usDataStruc(*this);
        
        BoolM calcIsDone = DemodGetIsCalcDone();

        for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
        {
            if(calcIsDone[*siterator])
            {
                numBurstsAnalyzed = (int)NumBurstsAnalyzedM[*siterator];

                for (int i = 0; i < numBurstsAnalyzed; i++)
                {
                    if(PacketType[*siterator][i] == 2)
                    {
                        tmpValue = DriftPer50usBufferDataStrucArray[*siterator][i];
                        if (tmpValue > maxnumDriftPer50us)
                            maxnumDriftPer50us = tmpValue;
                    }
                }
            }
            
        }

        DriftPer50us.Resize(maxNumBurstsAnalyzed, maxnumDriftPer50us, 0); // 2D array
        for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
        {
            if(calcIsDone[*siterator] && (DriftPer50us[*siterator].GetSize() > 0))
            {
                numBurstsAnalyzed = (int)NumBurstsAnalyzedM[*siterator];
                startIndexDriftPer50us = 0;
                for (int bnum = 0; bnum < numBurstsAnalyzed; bnum++)
                {
                    if(PacketType[*siterator][bnum] == 2)
                    {
                        DriftPer50us[*siterator][bnum].GetPointers(tp, jp);
                        burstSize = DriftPer50usBufferDataStrucArray[*siterator][bnum];
                        for (int i = 0; i < burstSize; i++)
                            tp[i] = DriftPer50usBufferArray[*siterator][startIndexDriftPer50us + i];
                        startIndexDriftPer50us += burstSize;
                    }
                    
                }
            }
        }

    }
    return DriftPer50us;
} // DemodGetDriftPer50usNumValuesFinal()

UnsignedM1D BluetoothResults::DemodGeDriftPer50usNumValuesPerBurst()
{
    UnsignedM1D DriftPer50usNumValuesPerBurst(1,0);
    UnsignedM NumBurstsAnalyzedM = DemodGetNumBurstsAnalyzed();

    UnsignedM1D PacketType = DemodGetPacketType();
    
    if(result()->setup()->IsCalcEnabled() && NumBurstsAnalyzedM.AnyGreater(0))
    {
        if(result()->setup()->IsWrongDeviceId()) {
            return DriftPer50usNumValuesPerBurst;
        }

        unsigned maxNumBurstsAnalyzed = (unsigned)DemodGetMaxNumBurstsAnalyzed();
        int numBurstsAnalyzed = 0 ;

        FloatM1D DriftPer50usBufferDataStrucArray = result()->DemodGetDriftPer50usDataStruc(*this);
        
        BoolM calcIsDone = DemodGetIsCalcDone();

        if (DriftPer50usNumValuesPerBurst.GetSize() < maxNumBurstsAnalyzed)
            DriftPer50usNumValuesPerBurst.Resize(maxNumBurstsAnalyzed, 0); 

        for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
        {
            if(calcIsDone[*siterator])
            {
                numBurstsAnalyzed = (int)NumBurstsAnalyzedM[*siterator];

                for (int i = 0; i < numBurstsAnalyzed; i++)
                {
                    if(PacketType[*siterator][i] == 2)
                        DriftPer50usNumValuesPerBurst[*siterator][i] = DriftPer50usBufferDataStrucArray[*siterator][i];
                }
            }
        }
    }
    return DriftPer50usNumValuesPerBurst;
} // DemodGeDriftPer50usNumValuesPerBurstFinal()


FloatM2D BluetoothResults::DemodGetDemodSignal()
{
    FloatM2D DemodSignal(1,0);
    UnsignedM NumBurstsAnalyzedM = DemodGetNumBurstsAnalyzed();
    
    UnsignedM1D PacketType = DemodGetPacketType();
    
    if(result()->setup()->IsCalcEnabled() && NumBurstsAnalyzedM.AnyGreater(0))
    {
        if(result()->setup()->IsWrongDeviceId()) {
            return DemodSignal;
        }

        unsigned maxNumBurstsAnalyzed = (unsigned)DemodGetMaxNumBurstsAnalyzed();
        unsigned maxDemodFskSz = 0;
        int numBurstsAnalyzed = 0;
        int startIndexDemodSignal = 0;
        int burstSize  = 0;
        double tmpValue = 0;
        double *tp, *jp;

        FloatM1D DemodSignalBufferArray = result()->DemodGetDemodSignalImpl(*this);
        FloatM1D DemodSignalBufferDataStrucArray = result()->DemodGetDemodSignalDataStruc(*this);
        
        BoolM calcIsDone = DemodGetIsCalcDone();

        for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
        {
            if(calcIsDone[*siterator])
            {
                numBurstsAnalyzed = (int)NumBurstsAnalyzedM[*siterator];

                for (int i = 0; i < numBurstsAnalyzed; i++)
                {
                    if(PacketType[*siterator][i] == 1 || PacketType[*siterator][i] == 2)
                    {
                        tmpValue = DemodSignalBufferDataStrucArray[*siterator][i];
                        if (tmpValue > maxDemodFskSz)
                            maxDemodFskSz = tmpValue;
                    }
                }
            }
        }

        DemodSignal.Resize(maxNumBurstsAnalyzed, maxDemodFskSz, 0); // 2D array 
        for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
        {
            if(calcIsDone[*siterator] && (DemodSignal[*siterator].GetSize() > 0))
            {
                numBurstsAnalyzed = (int)NumBurstsAnalyzedM[*siterator];
                startIndexDemodSignal = 0;
                for (int bnum = 0; bnum < numBurstsAnalyzed; bnum++)
                {
                    if(PacketType[*siterator][bnum] == 1 || PacketType[*siterator][bnum] == 2)
                    {
                        DemodSignal[*siterator][bnum].GetPointers(tp, jp);
                        burstSize = (int)DemodSignalBufferDataStrucArray[*siterator][bnum];
                        for (int i = 0; i < burstSize; i++)
                            tp[i] = DemodSignalBufferArray[*siterator][startIndexDemodSignal + i];
                        startIndexDemodSignal += burstSize;
                    }
                }
            }
        }

    }

    return DemodSignal;
} // DemodGetDemodSignalFinal()



/*
 *  INTERNAL USE - Plotting function called by the EVM method
 */
void BluetoothResults::Plot()
{
    this->Plot(StringS(result()->setup()->CalcName().c_str()));
}

void BluetoothResults::Plot(StringS workspaceName)
{
    UnsignedM NumBurstsAnalyzedM = DemodGetNumBurstsAnalyzed();
    if(!result()->setup()->IsCalcEnabled() || NumBurstsAnalyzedM<1)
        return;

    workspaceName = "BtLeDemod_" + workspaceName; //update this tag with BT type (EDR, LE, CodedLE)

    FloatM1D F0 = DemodGetF0();
F0[SITE_1][0] +=5*std::numeric_limits<float>::epsilon();
    FloatM1D BurstPower = DemodGetBurstPower();    

    FloatM2D FxCcf = DemodGetFxCcfNumValues();
    
    FloatM2D dFxMaxValues = DemodGetdFxMaxValues(); 

    FloatM2D Fn = DemodGetFn();

    FloatM2D DriftPer50us = DemodGetDriftPer50usNumValues();
    FloatM2D DemodSignal = DemodGetDemodSignal();

    UnsignedM1D PacketType = DemodGetPacketType();

    FloatM1D BurstStartIndices = DemodGetBurstStartIndices();
    FloatM1D BurstDuration = DemodGetBurstDuration();

    FloatM1D dFxAverage = DemodGetdFxAverage();
    FloatM1D MaxDriftPer50us = DemodGetMaxDriftPer50us();
    FloatM1D MaxDriftFromPreamble = DemodGetMaxDriftFromPreamble(); 
    BoolM mix = DemodGetIsMixedPacketAnalysis();

    VSAPlotter::PLOT.SetGlobalBackgroundColor(16); // Black
    VSAPlotter::PlotConfiguration pconfigx = VSAPlotter::PLOT.GetConfigLine();
    int offsetx = 50;
    
    //Burst Power
    pconfigx.plotconfig.Title    = ""; 
    pconfigx.plotconfig.SubTitle = "";
    if(!(result()->setup()->IsCalcEnabled())){
        pconfigx.plotconfig.SubTitle           = "Bluetooth Demod must be enabled in BluetoothCalc for display";
        pconfigx.plotconfig.Title              = "Burst Power is disabled!";
    }
    pconfigx.yaxisconfig.Label             = "Burst Power [dBm]";
    pconfigx.xaxisconfig.Label             = "Burst Number";
    VSAPlotter::PLOT.LockedLine(workspaceName, "BurstPower", "power", BurstPower, offsetx, 0, 25, 25, pconfigx);

    //F0
    pconfigx.plotconfig.Title    = ""; 
    pconfigx.plotconfig.SubTitle = "";
    if(!(result()->setup()->IsCalcEnabled())){
        pconfigx.plotconfig.SubTitle           = "Bluetooth Demod must be enabled in BluetoothCalc for display";
        pconfigx.plotconfig.Title              = "F0 is disabled!";
    }
    pconfigx.yaxisconfig.Label = "F0 [Hz]";
    VSAPlotter::PLOT.LockedLine(workspaceName, "F0", "F0000", F0, offsetx, 25, 25, 25, pconfigx);

    //Drift
    pconfigx.plotconfig.Title    = ""; 
    pconfigx.plotconfig.SubTitle = "";
    if(!(PacketType.AnyEqual(2))){
        pconfigx.plotconfig.SubTitle           = "Bluetooth Demod and Drift must be enabled in BluetoothCalc for display";
        pconfigx.plotconfig.Title              = "MaxDrift is disabled!";
    
    }
    pconfigx.yaxisconfig.Label = "Drift [Hz]";
    pconfigx.plotconfig.Legend = PLOT_LEGEND_TOP;
    VSAPlotter::PLOT.LockedLine(workspaceName, "Drift", "MAX|F(n)-F(n-5)|", MaxDriftPer50us, offsetx, 50, 25, 25, pconfigx);
    VSAPlotter::PLOT.LockedLine(workspaceName, "Drift", "MAX|F0-Fn|", MaxDriftFromPreamble, offsetx, 50, 25, 25, pconfigx);

    //Delta F1/2
    pconfigx.plotconfig.Title    = ""; 
    pconfigx.plotconfig.SubTitle = "";
    if(!(PacketType.AnyEqual(1) || PacketType.AnyEqual(2))){
        pconfigx.plotconfig.SubTitle           = "Bluetooth Demod and Modulation Characteristics must be enabled in BluetoothCalc for display";
        pconfigx.plotconfig.Title              = "Delta F1/2 Average is disabled!";
    
    }
    pconfigx.yaxisconfig.Label = "Delta F1/2 Average [Hz]";
    VSAPlotter::PLOT.LockedLine(workspaceName, "dFxAverage", "dFx Average", dFxAverage, offsetx, 75, 25, 25, pconfigx);

    //Power Envelope & burst location markers
    pconfigx.plotconfig.Title    = ""; 
    pconfigx.plotconfig.SubTitle = "";
    if(!(result()->setup()->DemodIsEnabledMeasuredTimeDomainResult())){
        pconfigx.plotconfig.SubTitle           = "Bluetooth Demod and Measured Time Domain Result must be enabled in BluetoothCalc for display";
        pconfigx.plotconfig.Title              = "Power Envelope is disabled!";
    }
    FloatM1D envelope(1, 0);
    FloatM1D burstLocations(1, 0);
    FloatM1D measuredTimeDomain = DemodGetMeasuredTimeDomain();
    if(measuredTimeDomain.GetSize()>2)  //need 2 elements for the envelope
    {
        MD_MATH.PowerEnvelope(measuredTimeDomain, envelope);
        envelope                   = MATH.Log(envelope * 10 + 1e-18) * 10;

        burstLocations.Resize(envelope.GetSize(), NAN);
        for (int i = 0; i < BurstStartIndices.GetSize(); i++)
        {
            for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
            {
                UnsignedS st  = BurstStartIndices[*siterator][i];
                UnsignedS dur = BurstDuration[*siterator][i];

                burstLocations[*siterator].Slice(st, st + dur) = -100.0;
            }
        }
    }
    
    pconfigx.yaxisconfig.Label = "Power Envelope [dBm]";
    pconfigx.xaxisconfig.Label = "Sample";
    pconfigx.plotconfig.Legend = PLOT_NO_LEGEND;
    VSAPlotter::PLOT.LockedLine(workspaceName, "powerEnvelope", "envelope", envelope, 0, 75, 49, 25, pconfigx);
    
    pconfigx.dataconfig.Type = LINE_PLOT;
    VSAPlotter::PLOT.LockedLine(workspaceName, "powerEnvelope", "marker", burstLocations, 0, 75, 49, 25, pconfigx);

    // F1/2CCF....linearize the data
    pconfigx.plotconfig.Title    = ""; 
    pconfigx.plotconfig.SubTitle = "";
    if(!(PacketType.AnyEqual(1) || PacketType.AnyEqual(2))){
        pconfigx.plotconfig.SubTitle           = "Bluetooth Demod and Modulation Characteristics must be enabled in BluetoothCalc for display";
        pconfigx.plotconfig.Title              = "FxCCF is disabled!";
    }
    
    FloatM1D linearzM1D(FxCcf.GetSize(1)*FxCcf.GetSize(2));
    FloatM1D markM1D(FxCcf.GetSize(1)*FxCcf.GetSize(2));
    int     cnt = 0;
    for (int i = 0; i < FxCcf.GetSize(2); i++)
    {
        for (int j = 0; j < FxCcf.GetSize(1); j++)
        {
            if (j == 0)
            {
                markM1D.SetValue(cnt, FxCcf[i][j]);
            }
            else
                markM1D.SetValue(cnt, NAN);
            
            linearzM1D.SetValue(cnt, FxCcf[i][j]);
            
            cnt++;
        }
    }
    if(FxCcf.GetSize()==0 && linearzM1D.GetSize()==0 && markM1D.GetSize()==0)
    {
        linearzM1D.Resize(1, 0);
        markM1D.Resize(1, 0);
    }
    
    pconfigx.yaxisconfig.Label = "Frequency [Hz]";
    VSAPlotter::PLOT.LockedLine(workspaceName, "FxCCF", "CCF", linearzM1D, 0, 50, 49, 25, pconfigx);

    pconfigx.dataconfig.Type = SCATTER_PLOT;
    VSAPlotter::PLOT.LockedLine(workspaceName, "FxCCF", "marker", markM1D, 0, 50, 49, 25, pconfigx);
    
    pconfigx.dataconfig.Type = LINE_PLOT;

    // DeltaF1/F2max
    pconfigx.plotconfig.Title    = ""; 
    pconfigx.plotconfig.SubTitle = "";
    StringS dFxMaxPlotTitle = "";
    StringS dFxMaxPlotSubTitle = "Bluetooth Demod";
    if(!(PacketType.AnyEqual(1) || PacketType.AnyEqual(2))){
        dFxMaxPlotSubTitle += " + Modulation Characteristics";
        dFxMaxPlotTitle += " dFxMax is disabled ";
        pconfigx.plotconfig.Title = dFxMaxPlotTitle;
    }
    
    linearzM1D.Resize(dFxMaxValues.GetSize(1)*dFxMaxValues.GetSize(2));
    markM1D.Resize(dFxMaxValues.GetSize(1)*dFxMaxValues.GetSize(2));
    cnt = 0;
    for (int i = 0; i < dFxMaxValues.GetSize(2); i++)
    {
        for (int j = 0; j < dFxMaxValues.GetSize(1); j++)
        {
            if (j == 0)
            {
                markM1D.SetValue(cnt, dFxMaxValues[i][j]);
            }
            else
                markM1D.SetValue(cnt, NAN);
            
            linearzM1D.SetValue(cnt, dFxMaxValues[i][j]);
            
            cnt++;
        }
    }
    if(dFxMaxValues.GetSize()==0 && linearzM1D.GetSize()==0 && markM1D.GetSize()==0)
    {
        linearzM1D.Resize(1);
        markM1D.Resize(1);
    }
    VSAPlotter::PLOT.LockedLine(workspaceName, "dFxMax", "dFxMax", linearzM1D, 0, 25, 49, 25, pconfigx);

    pconfigx.dataconfig.Type = SCATTER_PLOT;
    VSAPlotter::PLOT.LockedLine(workspaceName, "dFxMax", "marker", markM1D, 0, 25, 49, 25, pconfigx);
    
    pconfigx.dataconfig.Type = LINE_PLOT;

    // Fn
    if(!(PacketType.AnyEqual(2))){
        dFxMaxPlotSubTitle += " + Drift";
        dFxMaxPlotTitle +=  " Fn is disabled ";
        pconfigx.plotconfig.Title = dFxMaxPlotTitle;
    }
    
    linearzM1D.Resize(Fn.GetSize(1)*Fn.GetSize(2));
    markM1D.Resize(Fn.GetSize(1)*Fn.GetSize(2));
    cnt = 0;
    for (int i = 0; i < Fn.GetSize(2); i++)
    {
        for (int j = 0; j < Fn.GetSize(1); j++)
        {
            if (j == 0)
            {
                markM1D.SetValue(cnt, Fn[i][j]);
            }
            else
                markM1D.SetValue(cnt, NAN);
            
            linearzM1D.SetValue(cnt, Fn[i][j]);
            
            cnt++;
        }
    }
    if(Fn.GetSize()==0 && linearzM1D.GetSize()==0 && markM1D.GetSize()==0)
    {
        linearzM1D.Resize(1);
        markM1D.Resize(1);
    }
    VSAPlotter::PLOT.LockedLine(workspaceName, "dFxMax", "Fn", linearzM1D, 0, 25, 49, 25, pconfigx);
    
    pconfigx.dataconfig.Type = SCATTER_PLOT;
    VSAPlotter::PLOT.LockedLine(workspaceName, "dFxMax", "marker2", markM1D, 0, 25, 49, 25, pconfigx);
    
    pconfigx.dataconfig.Type = LINE_PLOT;

    //DriftPer50us
    if(!(PacketType.AnyEqual(2))){
        dFxMaxPlotTitle +=  " DriftPer50us is disabled ";
        pconfigx.plotconfig.Title = dFxMaxPlotTitle;
    }
    
    linearzM1D.Resize(DriftPer50us.GetSize(1)*DriftPer50us.GetSize(2));
    markM1D.Resize(DriftPer50us.GetSize(1)*DriftPer50us.GetSize(2));
    cnt = 0;
    for (int i = 0; i < DriftPer50us.GetSize(2); i++)
    {
        for (int j = 0; j < DriftPer50us.GetSize(1); j++)
        {
            if (j == 0)
            {
                markM1D.SetValue(cnt, DriftPer50us[i][j]);
            }
            else
                markM1D.SetValue(cnt, NAN);
            
            linearzM1D.SetValue(cnt, DriftPer50us[i][j]);
            
            cnt++;
        }
    }
    if(DriftPer50us.GetSize()==0 && linearzM1D.GetSize()==0 && markM1D.GetSize()==0)
    {
        linearzM1D.Resize(1);
        markM1D.Resize(1);
    }
    if(!(PacketType.AnyEqual(1) || PacketType.AnyEqual(2))) 
    {
        pconfigx.plotconfig.SubTitle = "Bluetooth Demod + Modulation characteristics and/or Drift must be enabled in BluetoothCalc for display";
    }
    else
    {
        pconfigx.plotconfig.SubTitle = "";   
    }
    
    VSAPlotter::PLOT.LockedLine(workspaceName, "dFxMax", "DriftPer50us", linearzM1D, 0, 25, 49, 25, pconfigx);

    pconfigx.dataconfig.Type = SCATTER_PLOT;
    VSAPlotter::PLOT.LockedLine(workspaceName, "dFxMax", "marker3", markM1D, 0, 25, 49, 25, pconfigx);

    pconfigx.dataconfig.Type = LINE_PLOT;

    // DemodSignal
    pconfigx.plotconfig.Title    = ""; 
    pconfigx.plotconfig.SubTitle = "";
    if(!(result()->setup()->IsCalcEnabled())){
        pconfigx.plotconfig.SubTitle           = "Bluetooth Demod must be enabled in BluetoothCalc for display";
        pconfigx.plotconfig.Title              = "Demod Signal is disabled!";
    }
    FloatML linearz;
    int j;
    linearz.Clear(); 
    FloatM1D linearData(DemodSignal.GetSize(2) * DemodSignal.GetSize(1));

    for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
    {
        cnt = 0;
        j   = 0;
        for (int i = 0; i < DemodSignal[*siterator].GetSize(2); i++)
        {
            double *tp, *jp;
            double *xp;
            DemodSignal[*siterator][i].GetPointers(tp, jp);
            linearData[*siterator].GetPointers(xp, jp);
            for (j = 0; j < DemodSignal[*siterator].GetSize(1); j++)
            {
                xp[cnt] = tp[j];
                cnt++;
            }
        }
    }
    if(DemodSignal.GetSize()==0 && linearData.GetSize()==0)
    {
        linearData.Resize(1);
    }
    VSAPlotter::PLOT.LockedLine(workspaceName, "DemodSignal", "DemodSignal", linearData, 0, 0, 49, 25, pconfigx);

    pconfigx.dataconfig.Type = LINE_PLOT;

    ////Do the text

    StringS htmlText;
    char    buff[1000];

    htmlText = "<html><head></head><body bgcolor=\"black\">";
    htmlText += "<font color=\"#FFFDC1\"><h4 style=\"color:white;\">Summary</h4></font>";
    htmlText += "<table border=\"0\" cellspacing=\"2\" cellpadding=\"2\" "
                "align=\"left\">";

    // Site column text
    htmlText += "<tbody><tr><td>&nbsp;</td><font color=\"yellow\">";
    for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {
        snprintf(buff, 1000, "<td nowrap=\"nowrap\">Site %d&nbsp;&nbsp;&nbsp;&nbsp;</td>", iter.GetValue());
        htmlText += buff;
    }
    htmlText += "</font></tr>";

    htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\">Bursts Detected</td>";
    for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {
        snprintf(buff, 1000, "<td nowrap=\"nowrap\">%u</td>",
                NumBurstsAnalyzedM[*iter].GetScalarValue());
        htmlText += buff;
    }
    htmlText += "</tr></font>";

    htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\">PDU Type</td>";

    for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {

        if (mix[*iter])
            snprintf(buff, 1000, "<td nowrap=\"nowrap\">mixed</td>");
        else
        {
            if (PacketType[*iter].GetSize() > 0)
                snprintf(buff, 1000, "<td nowrap=\"nowrap\">%u</td>", (unsigned)PacketType[*iter][0]);
            else
                snprintf(buff, 1000, "<td nowrap=\"nowrap\">unknown</td>");
        }
        htmlText += buff;
    }
    htmlText += "</tr></font>";

    htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\">Avg Burst "
                "Power [dBm] </td>";
    FloatM bp = DemodGetAverageBurstPower();
    for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {
        snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>", bp[*iter].GetScalarValue());
        htmlText += buff;
    }
    htmlText += "</tr></font>";

    htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\">------</td>";

    for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {
        snprintf(buff, 1000, "<td nowrap=\"nowrap\">------</td>");
        htmlText += buff;
    }
    htmlText += "</tr></font>";

    htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\"> Delta F1 "
                "Average [kHz] </td>";
    FloatM f1avg = DemodGetDeltaF1Average() / 1e3;
    for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {
        if (f1avg[*iter] == 0.0)
            snprintf(buff, 1000, "<td nowrap=\"nowrap\">N/A</td>");
        else
            snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>", f1avg[*iter].GetScalarValue());
        htmlText += buff;
    }
    htmlText += "</tr></font>";

    htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\"> Delta F2 "
                "Average [kHz] </td>";
    FloatM f2avg = DemodGetDeltaF2Average() / 1e3;
    for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {
        if (f2avg[*iter] == 0.0)
            snprintf(buff, 1000, "<td nowrap=\"nowrap\">N/A</td>");
        else
            snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>", f2avg[*iter].GetScalarValue());
        htmlText += buff;
    }
    htmlText += "</tr></font>";

    htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\">------</td>";
    for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {
        snprintf(buff, 1000, "<td nowrap=\"nowrap\">------</td>");
        htmlText += buff;
    }
    htmlText += "</tr></font>";

    htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\"> Max |F1-F0| "
                "[kHz/55us] </td>";
    FloatM f1f0 = DemodGetMaximumF1F0Delta() / 1e3;
    for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {
        snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>", f1f0[*iter].GetScalarValue());
        htmlText += buff;
    }
    htmlText += "</tr></font>";

    htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\"> Max Drift "
                "Rate [kHz/50us] </td>";
    FloatM drift = DemodGetMaximumDriftRate() / 1e3;
    for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {
        snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>", drift[*iter].GetScalarValue());
        htmlText += buff;
    }
    htmlText += "</tr></font>";

    htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\"> Max |F0-Fn| "
                "[kHz] </td>";
    FloatM driftf0 = DemodGetMaximumDriftFromF0() / 1e3;
    for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {
        snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>", driftf0[*iter].GetScalarValue());
        htmlText += buff;
    }
    htmlText += "</tr></font>";

    htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\"> Max Fn [kHz] </td>";
    FloatM maxfn = DemodGetMaximumFn() / 1e3;
    for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {
        snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>", maxfn[*iter].GetScalarValue());
        htmlText += buff;
    }
    htmlText += "</tr></font>";

    htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\"> Min Fn [kHz] </td>";
    FloatM minfn = DemodGetMinimumFn() / 1e3;
    for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {
        snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>", minfn[*iter].GetScalarValue());
        htmlText += buff;
    }
    htmlText += "</tr></font>";

    htmlText += "</tr>";
    htmlText += "</font></tbody></table></body></html>";

    VSAPlotter::PLOT.LockedHTML(workspaceName, "Results", htmlText, 76, 0, 24, 100);

    
}// Plot()


    void BluetoothResults::SetDataTimeOut(const FloatS &timeout) //non-virtual override
    {
        BaseResults::SetDataTimeOut(timeout);
    }
    
} // APPS
} // UTL
