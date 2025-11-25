#include "PowerVsTimeExec.h"
#include "cosmlib/thread_support/ThreadedCOut.h"
#include "dev/UnisonErrors.h"
#include "CalcManager.h"
#include <numeric>

namespace UTL { 
    namespace APPS {
    
    
 const char* PVT_TAG = "_PVT";
 const char* PVT_RESULTS_TAG = "_PVT_RESULTS"; 
 const char* PVT_AVG_POW = "PVT_AVG";
 const char* PVT_PEAK_POW = "PVT_PEAK";
 
 //average, peak, burst indices
 const int ENV_BUFF_SIZE = 4; 
 
 constexpr double voltsToDbm(double volts)
 {
    return 10*log10((volts+1e-19)*10);
 }
     
PowerVsTimeExec::PowerVsTimeExec(std::string calcIdString, const PinM &MeasurePin)
: GenericCalcBuffered(calcIdString, MeasurePin),
m_pvt(LoadPowerVsTime()),
m_coreMeasurements(LoadCoreCalcs()),
m_sampleRate(0),
m_samples(0),
m_pvtName(calcIdString + PVT_TAG),
m_resultsName(calcIdString + PVT_RESULTS_TAG),
m_peakPowName(calcIdString + PVT_PEAK_POW),
m_avgPowName(calcIdString + PVT_AVG_POW),
m_numSegments(1),
m_segmentSize(0) 
{
    DATABUFF.ReleaseStorage(GetPvTBufferName().c_str());
    DATABUFF.ReleaseStorage(GetResultBufferName().c_str());
    DATABUFF.ReleaseStorage(m_peakPowName.c_str());
    DATABUFF.ReleaseStorage(m_avgPowName.c_str());
}


void PowerVsTimeExec::Prepare()
{
    CalcGuard();
    DATABUFF.ReenableExecution(GetPvTBufferName().c_str());
    DATABUFF.ReenableExecution(GetResultBufferName().c_str());
    DATABUFF.ReenableExecution(m_peakPowName.c_str());
    DATABUFF.ReenableExecution(m_avgPowName.c_str());
    
    if(CalcSamples() > 0)
        m_segmentSize = CalcSamples();
    else
        m_segmentSize = RF.GetMeasureSamples(CapturePin())[*ActiveSites.Begin()];
        
    m_numSegments = GetNumLoops();
}

void PowerVsTimeExec::UpdateCaptureParams()
{
    DATABUFF.AssignExecObject(CaptureName().c_str(), getName().c_str(), DATABUFF_PER_PIN);
    
    
}



void PowerVsTimeExec::ClearCalcBuffers()
{
    CalcGuard();    
    StringS PvTBufferName = StringS (GetPvTBufferName().c_str());
    DATABUFF.ReleaseStorage(PvTBufferName);
    if (DATABUFF.GetDataSize(PvTBufferName) != 0)
        UTL_ReportError(UTL_ERR_GENERIC_WARNING, ("In PowerVsTimeExec::ClearCalcBuffers() buffer " + std::string(PvTBufferName) + " not cleared, Size = " + std::to_string(DATABUFF.GetDataSize(PvTBufferName))).c_str());
        
    RemoveResultsDataBuffers();

    //No other buffers to clear as no buffers created in PowerVsTimeCalc class ModDemodPowerVsTimeCalc.cpp and ModDemodPowerVsTimeCalcImpl.h
}

void PowerVsTimeExec::RemoveResultsDataBuffers()
{
    CalcGuard();
    std::set<StringS> buffNames;
    StringS resName = StringS (GetResultBufferName().c_str()); // TODO: Check if results buffers need to be deleted?
    DATABUFF.ReleaseStorage(resName);
    buffNames.insert(resName);

    resName = StringS (m_peakPowName.c_str());
    DATABUFF.ReleaseStorage(resName);
    buffNames.insert(resName);

    resName = StringS (m_avgPowName.c_str());
    DATABUFF.ReleaseStorage(resName);
    buffNames.insert(resName);

    for (auto it = buffNames.begin(); it != buffNames.end(); ++it)
    {
        if (DATABUFF.GetDataSize(*it) != 0){
            std::string msg = "In PoweSamplesrVsTimeExec::RemoveResultsDataBuffers(), results buffer " + std::string(*it) + " not cleared, Size = " + std::to_string(DATABUFF.GetDataSize(*it));
            UTL_ReportError( UTL_ERR_GENERIC_WARNING, msg.c_str()); //TODO: UTL_ReportError( UTL_ERR_GENERIC_WARNING, msg.c_str(), PIN, SITE, StringS(CalcName), __FILE__, __LINE__);
        }
    }
}


FloatM PowerVsTimeExec::GetAveragePower()
{
    return GetResult(0, m_avgPowName);
}

FloatM PowerVsTimeExec::GetAveragePower(const unsigned CaptureNum)
{
    return GetResult(CaptureNum, m_avgPowName);
}


FloatM PowerVsTimeExec::GetPeakPower()
{
    return GetResult(0, m_peakPowName);
}

FloatM PowerVsTimeExec::GetPeakPower(const unsigned CaptureNum)
{
    return GetResult(CaptureNum, m_peakPowName);
}

FloatM PowerVsTimeExec::GetResult(int index, const std::string &buffName)
{
    UnsignedM resultSize(DATABUFF.WaitForData(buffName.c_str(), CapturePin(), DataTimeout()));
    FloatM1D Results(resultSize[*ActiveSites.Begin()], -999);
    
    if ( resultSize.AnyLess(index) ) { 
        UTL_ReportError( UTL_ERR_INVALID_SETUP,
                        "PowerVsTime::Measurement does not exist", 
                        CapturePin(), 
                        NO_SITES, 
                        StringS(CalcName().c_str()),  
                        __FILE__, __LINE__);
    }
    
    if(resultSize.AnyEqual(0)) { //if(DATABUFF.IsDataComplete(localResultName, CapturePin()).AnyEqual(false)) {
        UTL_ReportError( UTL_ERR_GENERIC_WARNING, 
                         "PowerVsTime::Measurement timed out while waiting for results", 
                         CapturePin(), 
                         NO_SITES, 
                         StringS(CalcName().c_str()),  
                         __FILE__, __LINE__);
        return Results[index]; //should be -999
    }

    DATABUFF.Read(buffName.c_str(), CapturePin(), Results);

    return Results[index];
}

void PowerVsTimeExec::ReadAveragePower(FloatM1D &power)
{
    ReadPower(power, m_avgPowName.c_str());
}

void PowerVsTimeExec::ReadPeakPower(FloatM1D &power)
{
    ReadPower(power, m_peakPowName.c_str());
}

void PowerVsTimeExec::ReadPower(FloatM1D &power, const std::string buffName)
{

    PinM capturePin = CapturePin();
    UnsignedM resultSize(DATABUFF.WaitForData(buffName.c_str(), capturePin, DataTimeout()));
    
    if ( resultSize.AnyLess(m_numSegments) ) { 
        UTL_ReportError( UTL_ERR_INVALID_SETUP,
                        "PowerVsTime::Measurement does not exist", 
                        capturePin, 
                        NO_SITES, 
                        StringS(CalcName().c_str()),  
                        __FILE__, __LINE__);
    }
    
    if(resultSize.AnyEqual(0)) { //if(DATABUFF.IsDataComplete(localResultName, CapturePin()).AnyEqual(false)) {
        UTL_ReportError( UTL_ERR_GENERIC_WARNING, 
                         "PowerVsTime::Measurement timed out while waiting for results", 
                         capturePin, 
                         NO_SITES, 
                         StringS(CalcName().c_str()),  
                         __FILE__, __LINE__);
    }

    DATABUFF.Read(buffName.c_str(), capturePin, power);
}


void PowerVsTimeExec::GetPowerVsTimeArray(FloatM1D &array)
{
    StringS localResultName = GetPvTBufferName().c_str();
    UnsignedM resultSize(DATABUFF.WaitForData(localResultName, CapturePin(), DataTimeout()));
    
    if(resultSize.AnyEqual(0)) { //if(DATABUFF.IsDataComplete(localResultName, CapturePin()).AnyEqual(false)) {
        UTL_ReportError( UTL_ERR_GENERIC_WARNING,       
                         "PowerVsTime::Measurement timed out while waiting for results", 
                         CapturePin(), 
                         NO_SITES, 
                         StringS(CalcName().c_str()),  
                         __FILE__, __LINE__);
        array.Resize(resultSize[*ActiveSites.Begin()], -999);
        return;
    }
    
    array.Resize(resultSize[*ActiveSites.Begin()]);
    DATABUFF.Read(localResultName, CapturePin(), array);
}
        
//#######################################################################################################################        
Calc<ConstBuffView, BuffView> PowerVsTimeExec::LoadPowerVsTime()
{
    Calc<ConstBuffView, BuffView> pvt([](ConstBuffView capture, BuffView result) {

        auto it = capture.begin();
        auto rt = result.begin();
        for(; it != capture.end(); ++it, rt++) {
            (*rt) = sqrt((*it)*(*it) + (*(it+1))*(*(it+1)));
            ++it;
            }
            
        });
        
    return pvt;
}

Calc<BuffView, BuffView> PowerVsTimeExec::LoadCoreCalcs()
{
    Calc<BuffView, BuffView> coreCalc([](BuffView envelope, BuffView results) {

        std::transform(envelope.sliceStart(), envelope.sliceStop() , envelope.sliceStart(), [](double x) {return x*x; });
         
        auto sum = std::accumulate(envelope.sliceStart(), envelope.sliceStop(), 0.0);
        auto average = sum/( envelope.sliceStop()- envelope.sliceStart());
        results[0] = voltsToDbm(average);
        
        auto peakLoc = std::max_element(envelope.sliceStart(),  envelope.sliceStop());
        results[1] = voltsToDbm(*peakLoc);

        //TODO burst start and stop
    });
    
   return coreCalc;
}



void PowerVsTimeExec::userCode(LTXC::DataBuffer::BufferHandle &buff) {
    
    if(!IsCalcEnabled()) {
            // NOTE:  ReleaseGuard() must be the last call before return!
            ReleaseGuard(buff);
            return;
    }
    
    int capSize(buff.waitForCompletion(10));
    
    //reading offset samples
    LTXC::DataBuffer::BufferHandle offsetBuff(LTXC::DataBuffer::get().getDataBuffer(OffsetName().c_str(), buff.getPinId(), false, LTXC::DataBuffer::DblData ));
    auto const *offsetArray = offsetBuff.getConstDblArray();
    auto offset = static_cast<unsigned>(offsetArray[0]) * 2; //x2 because sample is complex
    
    int calcSize = (m_segmentSize*m_numSegments)*2;
    
    if (capSize < calcSize + offset) 
    {   
        // NOTE:  ReleaseGuard() must be the last call before return (COSMOS_USER_THROW() acts as a return but does not show up as a popup to the user)
        ReleaseGuard(buff);
        COSMOS_USER_THROW(LTXC::Cosmos::RuntimeError,"PowerVsTime::userCode()->ERROR->Timeout while reading the digitizer timedomain. Not enough capture samples for the setup! \n","");
        return;
    }
    

    const double* capBuff = buff.getConstDblArray();
    ConstBuffView cap(capBuff+offset, calcSize);
    
    LTXC::DataBuffer::BufferHandle envelopeBuff(LTXC::DataBuffer::get().getDataBuffer(m_pvtName.c_str(), buff.getPinId(), true, LTXC::DataBuffer::DblData));
    LTXC::DataBuffer::PinId  id = buff.getPinId();
    
    int envelopeSize = calcSize/2;
    
    envelopeBuff.setArraySize(envelopeSize);
    double* envelope = envelopeBuff.getDblArray();
    
    LTXC::DataBuffer::BufferHandle avgResultsBuff(LTXC::DataBuffer::get().getDataBuffer(m_avgPowName.c_str(), buff.getPinId(), true, LTXC::DataBuffer::DblData));
    avgResultsBuff.setArraySize(m_numSegments); 
    double* avgResults = avgResultsBuff.getDblArray();

    LTXC::DataBuffer::BufferHandle peakResultsBuff(LTXC::DataBuffer::get().getDataBuffer(m_peakPowName.c_str(), buff.getPinId(), true, LTXC::DataBuffer::DblData));
    peakResultsBuff.setArraySize(m_numSegments*ENV_BUFF_SIZE); 
    double* peakResults = peakResultsBuff.getDblArray();
    
    
    BuffView env(envelope, envelopeSize);
    m_pvt.DoCalc(cap, env);

    // using a buffview to array to use
    // existing core measurement interface
    std::array<double, 2> power;
    BuffView powerView(power.begin(), 2);

    for(int segment = 0; segment < m_numSegments; ++segment){
        
        BuffView envSegment(&env[0]+segment*m_segmentSize, m_segmentSize);
        m_coreMeasurements.DoCalc(envSegment, powerView);
        avgResults[segment] = powerView[0];
        peakResults[segment] = powerView[1];
    }
    
    
    envelopeBuff.setDataComplete(true);
    avgResultsBuff.setDataComplete(true);
    peakResultsBuff.setDataComplete(true);
    
    // NOTE:  ReleaseGuard() must be the last call before return!
    ReleaseGuard(buff);
    
}
        


}

}
