// Copyright 2022 Cohu

#include "DectExec.h"

#include <cmath>
#include <limits>
#include <set>

#include "UTL_ModDemodMath.h"
#include "dect.h"

namespace UTL
{
  namespace APPS
  {

    DectExec::DectExec(std::string calcIdString, const PinM &MeasurePin)
        : GenericCalcBuffered(calcIdString, MeasurePin),
          m_execName(calcIdString),
          m_evmResultBufferName(calcIdString + "_RESULTEVM"),
          m_demodStatus(calcIdString + "_DEMODSTATUS"),
          m_constellationResultBuffer(calcIdString + "_RESULTCONSTEL"),
          m_pilotConstellationResultBuffer(calcIdString + "_PILOTCONSTEL"),
          m_enableConstellation(false),
          m_debug(0),
          m_fourierScaleFactor(1),
          m_subCarrScaleFactor(1),
          m_training(dect::EqualizerTraining::STF),
          m_numAntenna(1),
          m_numSlots(0),
          m_mcs(0),
          m_correctFreqError(false),
          m_correctTimingError(false),
          m_phaseTracking(true),
          m_magTracking(true),
          m_findNumSymbols(false),
          m_freeRun(false),
          m_expectedNumComplexSamples(0),
          m_stfCoverSequence(true) {}

    void DectExec::DemodSetExpectedNumComplexSamples(
        const unsigned expectedNumComplexSamples)
    {
      CalcGuard();
      LTXC::Cosmos::Mutex::Lock lock(m_mu);
      m_expectedNumComplexSamples = expectedNumComplexSamples;
    }
    void DectExec::SetEnableConstellation(bool value)
    {
      CalcGuard();
      m_enableConstellation = value;
    }
    void DectExec::SetFourierScaleFactor(unsigned value)
    {
      CalcGuard();
      m_fourierScaleFactor = value;
    }
    void DectExec::SetSubcarrScaleFactor(unsigned value)
    {
      CalcGuard();
      m_subCarrScaleFactor = value;
    }
    void DectExec::SetEqualization(dect::EqualizerTraining value)
    {
      CalcGuard();
      m_training = value;
    }
    void DectExec::EnableTrigger(bool value)
    {
      CalcGuard();
      m_freeRun = !value;
    }
    void DectExec::SetMcs(unsigned value)
    {
      CalcGuard();
      m_mcs = value;
    }
    void DectExec::SetNumSlots(unsigned value)
    {
      CalcGuard();
      m_numSlots = value;
    }
    void DectExec::SetDebug(int value)
    {
      CalcGuard();
      m_debug = value;
    }
    void DectExec::EnableFrequencyCorrection(bool value)
    {
      CalcGuard();
      m_correctFreqError = value;
    }
    void DectExec::EnablePhaseTracking(bool value)
    {
      CalcGuard();
      m_phaseTracking = value;
    }
    void DectExec::EnableMagTracking(bool value)
    {
      CalcGuard();
      m_magTracking = value;
    }
    void DectExec::SetStfCoverSequence(bool value)
    {
      CalcGuard();
      m_stfCoverSequence = value;
    }

    // GETS related to the buffer name
    std::string DectExec::GetDemodStatusBuffName() const
    {
      return (m_demodStatus);
    }
    std::string DectExec::GetEvmResultsBuffName() const
    {
      return (m_evmResultBufferName);
    }
    std::string DectExec::GetConstellationResultBuffName() const
    {
      return (m_constellationResultBuffer);
    }
    std::string DectExec::GetPilotConstellationBuffName() const
    {
      return (m_pilotConstellationResultBuffer);
    }
    bool DectExec::GetEnableConstellation() const { return m_enableConstellation; }
    std::string DectExec::GetExecName() const { return (m_execName); }
    unsigned DectExec::DemodGetExpectedNumComplexSamples() const
    {
      return (m_expectedNumComplexSamples);
    }
    unsigned DectExec::GetFourierScaleFactor() const
    {
      return m_fourierScaleFactor;
    }
    unsigned DectExec::GetSubcarrScaleFactor() const
    {
      return m_subCarrScaleFactor;
    }
    dect::EqualizerTraining DectExec::GetEqualization() const
    {
      return m_training;
    }
    int DectExec::GetDebug() const
    {
        return m_debug;
    }
    bool DectExec::GetEnableTrigger() const { return !m_freeRun; }
    unsigned DectExec::GetMcs() const { return m_mcs; }
    unsigned DectExec::GetNumSlots() const { return m_numSlots; }
    bool DectExec::GetEnableFrequencyCorrection() const
    {
      return m_correctFreqError;
    }
    bool DectExec::GetEnablePhaseTracking() const { return m_phaseTracking; }
    bool DectExec::GetEnableMagTracking() const { return m_magTracking; }
    bool DectExec::GetStfCoverSequence() const { return m_stfCoverSequence; }

    bool DectExec::GetDemodStatus() const
    {
      std::string dStatusBuff = this->GetDemodStatusBuffName();
      UnsignedM resultSize(DATABUFF.WaitForData(
          StringS(dStatusBuff.c_str()), this->CapturePin(), this->DataTimeout()));
      if (resultSize.AnyEqual(0))
      {
        UTL_ReportError(
            UTL_ERR_GENERIC_WARNING,
            "DectResults::GetDemodStatus()->ERROR->Timeout while reading demod "
            "status. Attempt to read results before calculation has finished!",
            this->CapturePin(), NO_SITES, StringS((this->CalcName()).c_str()),
            __FILE__, __LINE__);
        return (false);
      }

      IntM1D demodStatus;
      DATABUFF.Read(StringS(dStatusBuff.c_str()), this->CapturePin(), demodStatus);

      BoolM demodStatusBoolM(true);

      // check for DEMOD_OK first. All demodulators on all sites finished in OK
      // state.
      if (!demodStatus[0].AllNotEqual(DEMOD_OK))
      {
        //        std::cout<< "All are DEMOD_OK !" <<std::endl;
        return (true);
      }

      // DEMOD is NOT ENABLED
      for (SiteIter siterator = ActiveSites.Begin(); !siterator.End();
           ++siterator)
      {
        if (demodStatus[*siterator][0] == DEMOD_NOT_ENABLED)
        {
          demodStatusBoolM[*siterator] = false;
          UTL_ReportError(
              UTL_ERR_GENERIC_WARNING,
              "DectExec::GetDemodStatus()->ERROR->Dect Demodulator not enabled!",
              this->CapturePin(), *siterator, StringS((this->CalcName()).c_str()),
              __FILE__, __LINE__);
        }
      }
      if (demodStatusBoolM.AnyEqual(false))
      {
        return (false);
      }

      // DEMOD timed out !!!
      for (SiteIter siterator = ActiveSites.Begin(); !siterator.End();
           ++siterator)
      {
        if (demodStatus[*siterator][0] == DEMOD_TIMED_OUT)
        {
          demodStatusBoolM[*siterator] = false;
          UTL_ReportError(UTL_ERR_GENERIC_WARNING,
                          "DectExec::GetDemodStatus()->ERROR->Analyzed time domain "
                          "did not finish writing to the buffer! \n Increase time "
                          "out by using SetDataTimeout!",
                          this->CapturePin(), *siterator,
                          StringS((this->CalcName()).c_str()), __FILE__, __LINE__);
        }
      }
      if (demodStatusBoolM.AnyEqual(false))
      {
        return (false);
      }

      // errors from the demodulator
      for (SiteIter siterator = ActiveSites.Begin(); !siterator.End();
           ++siterator)
      {
        switch (demodStatus[*siterator][0])
        {
        case (DEMOD_ERROR_BAD_ALLOC):
        {
          demodStatusBoolM[*siterator] = false;
          UTL_ReportError(
              UTL_ERR_GENERIC_WARNING,
              "DectExec::GetDemodStatus()->ERROR->Bad alloc in the demodulator!",
              this->CapturePin(), *siterator, StringS((this->CalcName()).c_str()),
              __FILE__, __LINE__);
          break;
        }
        case (DEMOD_BAD_PARAMETER):
        {
          demodStatusBoolM[*siterator] = false;
          UTL_ReportError(UTL_ERR_GENERIC_WARNING,
                          "DectExec::GetDemodStatus()->ERROR->Bad parameter in "
                          "the demodulator!",
                          this->CapturePin(), *siterator,
                          StringS((this->CalcName()).c_str()), __FILE__,
                          __LINE__);
          break;
        }
        case (DEMOD_BAD_ARRAY_SIZE):
        {
          demodStatusBoolM[*siterator] = false;
          UTL_ReportError(UTL_ERR_GENERIC_WARNING,
                          "DectExec::GetDemodStatus()->ERROR->Bad array size in "
                          "the demodulator!",
                          this->CapturePin(), *siterator,
                          StringS((this->CalcName()).c_str()), __FILE__,
                          __LINE__);
          break;
        }
        case (DEMOD_GENERIC_PROBLEM):
        {
          demodStatusBoolM[*siterator] = false;
          UTL_ReportError(UTL_ERR_GENERIC_WARNING,
                          "DectExec::GetDemodStatus()->ERROR->Generic problem in "
                          "the demodulator!",
                          this->CapturePin(), *siterator,
                          StringS((this->CalcName()).c_str()), __FILE__,
                          __LINE__);
          break;
        }
        default:
          break;
        }
      }
      if (demodStatusBoolM.AnyEqual(false))
      {
        return (false);
      }

      // any other errors  not specifically caught
      if (demodStatus[0].AnyGreater(DEMOD_OK))
      {
        UTL_ReportError(UTL_ERR_GENERIC_WARNING,
                        "DectExec::GetDemodStatus()->ERROR->Demodulator exited in "
                        "error, did not finish the calculation!",
                        this->CapturePin(), NO_SITES,
                        StringS((this->CalcName()).c_str()), __FILE__, __LINE__);
        return (false);
      }

      return (false);
    }

    void DectExec::Prepare()
    {
      //    std::cout<< "DectExec::Prepare :: We are in prepare ! " << std::endl;
      CalcGuard();
      //    std::cout<< "DectExec::Prepare :: after Calc Guard ! " << std::endl;
      StringS resName = StringS(GetEvmResultsBuffName().c_str());
      StringS constName = StringS(GetConstellationResultBuffName().c_str());
      StringS pilotConstName = StringS(GetPilotConstellationBuffName().c_str());
      StringS demodStatusName = StringS(GetDemodStatusBuffName().c_str());

      // Create the results and constellation buffer
      if (!DATABUFF.IsInContext(
              resName))
      { // std::cout<< "Databuff results is not in context!!
        // Create Buffer!!\n" <<std::endl;
        DATABUFF.Create(resName, DATABUFF_DOUBLE_DATA);
      }
      else
      { // std::cout<< "Databuff results is in context!!! Just Release
        // storage!\n"<<std::endl;
        DATABUFF.ReleaseStorage(resName);
      }

      if (!DATABUFF.IsInContext(
              constName))
      { // std::cout<< "Databuff results is not in context!!
        // Create Buffer!!\n" <<std::endl;
        DATABUFF.Create(constName, DATABUFF_DOUBLE_DATA);
      }
      else
      { // std::cout<< "Databuff results is in context!!! Just Release
        // storage!\n"<<std::endl;
        DATABUFF.ReleaseStorage(constName);
      }

      if (!DATABUFF.IsInContext(pilotConstName))
      { // std::cout<< "Databuff results is not in context!!
        // Create Buffer!!\n" <<std::endl;
        DATABUFF.Create(pilotConstName, DATABUFF_DOUBLE_DATA);
      }
      else
      { // std::cout<< "Databuff results is in context!!! Just Release
        // storage!\n"<<std::endl;
        DATABUFF.ReleaseStorage(pilotConstName);
      }

      if (!DATABUFF.IsInContext(
              demodStatusName))
      { // std::cout<< "Databuff results is not in
        // context!! Create Buffer!!\n" <<std::endl;
        DATABUFF.Create(demodStatusName, DATABUFF_INT_32_DATA);
      }
      else
      { // std::cout<< "Databuff results is in context!!! Just Release
        // storage!\n"<<std::endl;
        DATABUFF.ReleaseStorage(demodStatusName);
      }

      // check to see if the sample rates are >0, SITELESS, sample rates are the
      // same for each site
      if (!(SampleRate() > 0))
      {
        UTL_ReportError(UTL_ERR_INVALID_SETUP,
                        "DectExec::Prepare()->ERROR->Invalid signal sample rate. "
                        "Signal sample rate should be greater than 0!",
                        this->CapturePin(), NO_SITES,
                        StringS((this->CalcName()).c_str()), __FILE__, __LINE__);
      }

      double goodRate = dect::GetValidSampleRate(SampleRate(), m_fourierScaleFactor,
                                                 m_subCarrScaleFactor);
      if (goodRate != SampleRate())
      {
        UTL_ErrorValueList errInfo = {{"Requested Rate", FloatS(SampleRate())},
                                      {"Closest Good Rate", FloatS(goodRate)}};
        UTL_ReportError(UTL_ERR_GENERIC_WARNING,
                        "Dect Demod Error: Not a valid Sample Rate", NO_SITES,
                        errInfo, __FILE__, __LINE__);
      }

      //    std::cout<< "DectExec::Prepare :: end of prepare ! " << std::endl;
    }

    void DectExec::ClearCalcBuffers()
    {
      CalcGuard();
      RemoveResultsDataBuffers();
    }

    void DectExec::RemoveResultsDataBuffers()
    {
      CalcGuard();
      std::set<StringS> buffNames;
      StringS resName = StringS(GetEvmResultsBuffName().c_str());
      DATABUFF.ReleaseStorage(resName);
      buffNames.insert(resName);

      resName = StringS(GetDemodStatusBuffName().c_str());
      DATABUFF.ReleaseStorage(resName);
      buffNames.insert(resName);

      for (auto it = buffNames.begin(); it != buffNames.end(); ++it)
      {
        if (DATABUFF.GetDataSize(*it) != 0)
        {
          std::string msg =
              "In DectExec::RemoveResultsDataBuffers(), results buffer " +
              std::string(*it) + " not cleared properly, Size = " +
              std::to_string(DATABUFF.GetDataSize(*it));
          //            UTL_ReportError( UTL_ERR_GENERIC_WARNING, msg.c_str());
          //            //TODO: UTL_ReportError( UTL_ERR_GENERIC_WARNING,
          //            msg.c_str(), PIN, SITE, StringS(CalcName), __FILE__,
          //            __LINE__);
          UTL_ReportError(UTL_ERR_GENERIC_WARNING, msg.c_str(), this->CapturePin(),
                          NO_SITES, StringS((this->CalcName()).c_str()), __FILE__,
                          __LINE__);
        }
      }
    }

    void DectExec::UpdateCaptureParams()
    {
      if (CalcSamples() > 0)
        DemodSetExpectedNumComplexSamples(CalcSamples());
      else
        DemodSetExpectedNumComplexSamples(CaptureSamples());

      DATABUFF.AssignExecObject(CaptureName().c_str(), getName().c_str(),
                                DATABUFF_PER_PIN);
    }

    void DectExec::userCode(LTXC::DataBuffer::BufferHandle &buff)
    {
      // setting the DEMOD STATUS buffer !
      LTXC::DataBuffer::BufferHandle demodStatusBuffer(
          LTXC::DataBuffer::get().getDataBuffer(GetDemodStatusBuffName().c_str(),
                                                buff.getPinId(), true,
                                                LTXC::DataBuffer::I32Data));
      demodStatusBuffer.setArraySize(2, 1);
      int *demodStatus(demodStatusBuffer.getI32Array()); // getI32Array());
      demodStatus[0] = DEMOD_GENERIC_PROBLEM;            // Presume the demod failed !
      demodStatus[1] = 2;

      //       read the buffer for the measArray
      // ======================================================================================================
      // reading offset samples
      LTXC::DataBuffer::BufferHandle offsetBuff(
          LTXC::DataBuffer::get().getDataBuffer(OffsetName().c_str(),
                                                buff.getPinId(), false,
                                                LTXC::DataBuffer::DblData));
      auto const *offsetArray = offsetBuff.getConstDblArray();
      auto offset = static_cast<unsigned>(offsetArray[0]) *
                    2; // x2 because sample is complex

      //   std::cout<<"About to wait for complete"<<std::endl;
      unsigned dataSize(
          buff.waitForCompletion(10)); // 10 seconds timeout! // size of the array
                                       // that was read from buffer
      if (dataSize <
          m_expectedNumComplexSamples * 2 +
              offset)
      {                                   // std::cout<< "DectExec::userCode()->ERROR->Timeout while
                                          // reading the digitizer timedomain. Attempt to read data
                                          // before retrieving it from the digitizer!"<<std::endl;
        demodStatus[0] = DEMOD_TIMED_OUT; // Data did not finish !
        demodStatusBuffer.setDataComplete(true);

        // NOTE:  ReleaseGuard() must be the last call before return
        // (COSMOS_USER_THROW() acts as a return but does not show up as a popup to
        // the user)
        ReleaseGuard(buff);
        COSMOS_USER_THROW(LTXC::Cosmos::RuntimeError,
                          "DectExec::userCode()->ERROR->Timeout while reading the "
                          "digitizer timedomain. Attempt to read data before "
                          "retrieving it from the digitizer! \n",
                          "");
        return;
      }
      // Get the time domain data from the buffer
      const double *msr_ary(buff.getConstDblArray());
      msr_ary = msr_ary + offset;
      size_t msr_sz = m_expectedNumComplexSamples;

      dect::const_complex_span bufferView(
          reinterpret_cast<const std::complex<double> *>(msr_ary), msr_sz);

      dect::Demodulator demod;
      demod.SetDftScaleFactor(m_fourierScaleFactor);
      demod.SetSubCarrierScaleFactor(m_subCarrScaleFactor);
      demod.SetSampleRate(CaptureSampleRate());
      demod.SetEqualization(m_training);
      demod.SetMcs(dect::convertUnsignedToMcs(m_mcs));
      demod.EnableFreeRun(m_freeRun);
      demod.EnableFreqCorrection(m_correctFreqError);
      demod.EnablePhaseTracking(m_phaseTracking);
      demod.EnableMagTracking(m_magTracking);
      demod.SetDebug(m_debug);
      demod.SetStfCoverSequence(m_stfCoverSequence);

      demodStatus[0] = demod.Demodulate(bufferView);

      LTXC::DataBuffer::BufferHandle rsltBuffer(
          LTXC::DataBuffer::get().getDataBuffer(m_evmResultBufferName.c_str(),
                                                buff.getPinId(), true,
                                                LTXC::DataBuffer::DblData));
      rsltBuffer.setArraySize(Dect_RESULT_MAX + 1, 1);
      double *rsltDat(rsltBuffer.getDblArray());

      rsltDat[Dect_RMS_EVM_PCT] = demod.GetEvmPercent();
      rsltDat[Dect_RMS_EVM_DB] = demod.GetEvmDb();
      rsltDat[Dect_FREQ_ERR] = demod.GetFrequencyError();
      rsltDat[Dect_PILOT_EVM_PCT] = demod.GetPilotEvmPercent();
      rsltDat[Dect_PILOT_EVM_DB] = demod.GetPilotEvmDb();
      rsltDat[Dect_TOTAL_EVM_PCT] = demod.GetTotalEvmPercent();
      rsltDat[Dect_TOTAL_EVM_DB] = demod.GetTotalEvmDb();
      // send signal that the results are done!
      rsltBuffer.setDataComplete(true);

      // the buffer for the constellation and the corresponding pointers
      LTXC::DataBuffer::BufferHandle constellationBuffer(
          LTXC::DataBuffer::get().getDataBuffer(m_constellationResultBuffer.c_str(),
                                                buff.getPinId(), true,
                                                LTXC::DataBuffer::DblData));

      LTXC::DataBuffer::BufferHandle pilotConstellationBuffer( LTXC::DataBuffer::get().getDataBuffer(m_pilotConstellationResultBuffer.c_str(), 
                                                                                                  buff.getPinId(), 
                                                                                                  true, 
                                                                                                  LTXC::DataBuffer::DblData)
                                                        );


      if (m_enableConstellation)
      {
        ///////////////////  Data Constellation ///////////////////////////
        int constellationSize = demod.GetConstellationSize() * 2; // complex to double *2
        int requiredBufferSize = constellationSize;

        if( requiredBufferSize < 2){
            requiredBufferSize = 2;
        }
        constellationBuffer.setArraySize(requiredBufferSize);

        tcb::span<double> constellation(constellationBuffer.getDblArray(),
                                        constellationSize);
        demod.CopyConstellation(constellation);
        constellationBuffer.setDataComplete(true);
        /////////////////////////////////////////////////////////////////////

        //////////////////// Pilot Constellation /////////////////////////////
        constellationSize = demod.GetPilotConstellationSize() * 2; // complex to double *2
        requiredBufferSize = constellationSize;

        if( requiredBufferSize < 2){
            requiredBufferSize = 2;
        }
        pilotConstellationBuffer.setArraySize(requiredBufferSize);

        tcb::span<double> pilotConstellation(pilotConstellationBuffer.getDblArray(),
                                        constellationSize);
        demod.CopyDrsConstellation(pilotConstellation);
        pilotConstellationBuffer.setDataComplete(true);
        /////////////////////////////////////////////////////////////////////////
      }


      demodStatusBuffer.setDataComplete(true);

      // NOTE:  ReleaseGuard() must be the last call before return!
      ReleaseGuard(buff);
    } // end for userCode

  } // namespace APPS
} // namespace UTL
