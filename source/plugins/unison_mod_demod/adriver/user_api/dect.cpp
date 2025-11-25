// Copyright: 2022 Cohu

#include "dect.h"

#include <algorithm>
#include <numeric>
#include <cstdint>
#include <cstring>
#include <iostream>
#include <limits>
#include <map>
#include <memory>
#include <string>
#include <utility>

#include "FftwImpl.h"

// #define USE_UNISON_FOR_DECT

#define DEBUGFLAG if (false)
#define DEBUG_BURST_DETECT if (false)
#define DEBUG_SYNC if (false)
#define DEBUG_FREQ_ERR if (false)
#define DEBUG_FRAME if (false)
#define DEBUG_EQUALIZER if (false)
#define DEBUG_EVM if (false)
#define DEBUG_TIME if (false)

#ifdef USE_UNISON_FOR_DECT
#include "UTL_ModDemod.h"
#endif
namespace UTL
{
  namespace APPS
  {
    namespace dect
    {
#ifdef USE_UNISON_FOR_DECT
      void PlotComplexMag(StringS workspace, StringS plot, StringS tag, std::vector<std::complex<double>> data)
      {
        std::vector<double> mag;
        for (auto &i : data)
        {
          mag.push_back(std::abs(i));
        }
        VSAPlotter::PLOT.BasicLine(workspace + "_mag", plot, tag, mag);
      }

      void PlotComplexPhase(StringS workspace, StringS plot, StringS tag, std::vector<std::complex<double>> data)
      {
        std::vector<double> phase;
        for (auto &i : data)
        {
          phase.push_back(std::arg(i) * 180.0 / M_PI);
        }

        VSAPlotter::PLOT.BasicLine(workspace + "_phase", plot, tag, phase);
      }

      void PlotComplex(StringS workspace, StringS plot, StringS tag, std::vector<std::complex<double>> data)
      {
        PlotComplexMag(workspace, plot, tag, data);
        PlotComplexPhase(workspace, plot, tag, data);
      }
#endif

      void Timer::StartTime()
      {
#ifdef USE_UNISON_FOR_DECT
        TIME.StartTimer();
#else
        LTXC::Cosmos::CpuTickTime startTick;
        m_ticker = startTick;
#endif
      }

      void Timer::GetTimer(std::string tag)
      {
#ifdef USE_UNISON_FOR_DECT
        auto time = TIME.GetTimer();
        m_times.push_back(std::make_pair(tag, static_cast<double>(time)));
#else
        LTXC::Cosmos::CpuTickTime tick;
        m_times.push_back(std::make_pair(tag, tick.time(m_ticker) * 1000));
#endif
      }

      double Timer::StopTimer()
      {
#ifdef USE_UNISON_FOR_DECT
        return static_cast<double>(TIME.StopTimer());
#else
        LTXC::Cosmos::CpuTickTime tick;
        return tick.time(m_ticker);
#endif

        return 0.0;
      }

      void Timer::PrintTimes()
      {
        double elapsedTime = 0.0;
        std::vector<std::pair<std::string, double>> segTimes;

        for (auto &time : m_times)
        {
          auto segmentTime = time.second - elapsedTime;
          segTimes.push_back(std::make_pair(time.first, segmentTime));

          elapsedTime += segmentTime;
        }

        std::sort(
            segTimes.begin(), segTimes.end(),
            [](std::pair<std::string, double> a, std::pair<std::string, double> b)
            {
              return a.second < b.second;
            });
        for (auto &time : segTimes)
        {
          std::cout << time.second << " = " << time.first << std::endl;
        }
      }

      void WriteDebugFile(std::string fileName, const complex_vec &debugData)
      {
        std::string name = "/tmp/" + fileName;
        FILE *thefile = fopen(name.c_str(), "w");
        if (!thefile)
        {
          fprintf(stderr, "ERROR! Unable To Open File \n");
          return;
        }

        for (size_t i = 0; i < debugData.size(); ++i)
          fprintf(thefile, "%f    %f    %f    %f\n", std::real(debugData[i]),
                  std::imag(debugData[i]),
                  20.0 * log10(std::abs(debugData[i]) + 1e-20),
                  std::arg(debugData[i]));

        fclose(thefile);
      }

      void DumpDebug(std::string workspace, std::string tabname, std::string tag, const complex_vec &data)
      {
#ifdef USE_UNISON_FOR_DECT
        PlotComplex(workspace.c_str(), tabname.c_str(), tag.c_str(), data);
#endif
      }

      void DumpDebugRaw(std::string workspace, std::string tabname, std::string tag, const complex_vec &data)
      {
#ifdef USE_UNISON_FOR_DECT
        VSAPlotter::PLOT.BasicLine(workspace.c_str(), tabname.c_str(), tag.c_str(), data);
#endif
      }

      void DumpDebug(std::string workspace, std::string tabname, std::string tag, const std::vector<double> &data)
      {
#ifdef USE_UNISON_FOR_DECT
        VSAPlotter::PLOT.BasicLine(workspace.c_str(), tabname.c_str(), tag.c_str(), data);
#endif
      }

      void DumpDebugConstellation(std::string workspace, std::string tabname, std::string tag, complex_vec &data)
      {
#ifdef USE_UNISON_FOR_DECT
        VSAPlotter::PLOT.Constellation(workspace.c_str(), tabname.c_str(), tag.c_str(), data, false);
#endif
      }

      OfdmSymbol::OfdmSymbol(std::vector<std::complex<double>> &samples, Domain dataInType)
          : m_scaleFactor(1.0)
      {
        if (dataInType == Domain::freq)
        {
          m_data = IFFT(samples);
        }
        else
        {
          m_data = samples;
        }
      }

      OfdmSymbol::OfdmSymbol(std::vector<std::complex<double>> &samples, Domain dataInType, double scaleFactor)
          : m_scaleFactor(scaleFactor)
      {
        if (dataInType == Domain::freq)
        {
          m_data = IFFT(samples);
        }
        else
        {
          m_data = samples;
        }

        for (auto &sample : m_data)
        {
          sample *= scaleFactor;
        }
      }

      size_t OfdmSymbol::size() { return m_data.size(); }

      std::vector<std::complex<double>> OfdmSymbol::samples() const { return m_data; }

      std::vector<std::complex<double>> FFT(std::vector<std::complex<double>> &input)
      {
        std::vector<std::complex<double>> freqDomain(input.size());
        wFft fourierTrans;
        fourierTrans.ScaledFft(&input[0], &freqDomain[0], input.size());
        return freqDomain;
      }

      std::vector<std::complex<double>> FFT(complex_span &input)
      {
        std::vector<std::complex<double>> freqDomain(input.size());
        wFft fourierTrans;
        fourierTrans.ScaledFft(&input[0], &freqDomain[0], input.size());
        return freqDomain;
      }

      std::vector<std::complex<double>> FFT(const_complex_span input)
      {
        std::vector<std::complex<double>> freqDomain(input.size());
        wFft fourierTrans;
        fourierTrans.ScaledFft(&input[0], &freqDomain[0], input.size());
        return freqDomain;
      }

      std::vector<double> FFT(std::vector<double> &input)
      {
        std::vector<double> freqDomain(input.size());
        wFft fourierTrans;
        fourierTrans.ScaledFft(&input[0], &freqDomain[0], input.size());
        return freqDomain;
      }

      std::vector<std::complex<double>> FFT(std::vector<std::complex<double>> &input, double scaleFactor)
      {
        std::vector<std::complex<double>> freqDomain(input.size());
        wFft fourierTrans;
        fourierTrans.ScaledFft(&input[0], &freqDomain[0], input.size());

        for (auto &sample : freqDomain)
        {
          sample *= scaleFactor;
        }
        return freqDomain;
      }

      std::vector<std::complex<double>> IFFT(std::vector<std::complex<double>> &input)
      {
        std::vector<std::complex<double>> output(input.size());
        wFft invFourierTrans;
        invFourierTrans.InverseFft(&input[0], &output[0], input.size());
        return output;
      }

      std::vector<double> IFFT(std::vector<double> &input)
      {
        std::vector<double> output(input.size());
        wFft invFourierTrans;
        invFourierTrans.InverseFft(&input[0], &output[0], input.size());
        return output;
      }

      // old stf
      const std::array<std::complex<double>, 14> y_beta_old = {{{0., -1.0},
                                                                {0., -1.0},
                                                                {-1., 0.0},
                                                                {-1, 0.0},
                                                                {0., 1.0},
                                                                {0., -1.0},
                                                                {0., 1.0},
                                                                {0., -1.0},
                                                                {0., -1.0},
                                                                {0., 1.0},
                                                                {0., 1.0},
                                                                {-1., -0.0},
                                                                {0., -1.0},
                                                                {-1., 0.0}}};

      // new stf
      constexpr double rms = 1.0 / sqrt(2.0);
      const std::array<std::complex<double>, 14> y_beta_new = {{{rms, rms},
                                                                {-rms, -rms},
                                                                {rms, rms},
                                                                {rms, rms},
                                                                {-rms, -rms},
                                                                {rms, rms},
                                                                {rms, rms},
                                                                {-rms, -rms},
                                                                {rms, rms},
                                                                {rms, rms},
                                                                {rms, rms},
                                                                {-rms, -rms},
                                                                {-rms, -rms},
                                                                {-rms, -rms}}};

      // std::array<std::complex<double>, 14> y_beta_1 = y_beta_new;

      std::array<std::complex<double>, 28> y_beta_2 = {
          {-1, -1, 1, 1, 1, -1, 1, 1, 1, 1, -1, -1, 1, -1,
           1, 1, 1, -1, 1, 1, -1, 1, 1, 1, 1, -1, 1, -1}};

      // parameters dependent on fourier scale factor
      const std::array<unsigned, 6> cp_length = {{8, 16, 32, 64, 96, 128}};
      const std::array<unsigned, 6> dft_length = {{64, 128, 256, 512, 768, 1024}};
      const std::array<unsigned, 6> sc_occupied = {{56, 112, 224, 448, 672, 896}};

      // parameters dependent on subcarrier scale factor
      const std::array<double, 4> sc_spacing = {{27e3, 54e3, 108e3, 216e3}};

      const std::array<std::complex<double>, 56> drs_beta_1 = {
          {1, 1, 1, 1, -1, 1, 1, -1, -1, 1, 1, 1, 1, -1, 1, -1, 1, 1, -1,
           1, -1, 1, -1, 1, 1, 1, 1, 1, -1, 1, -1, -1, 1, 1, -1, -1, -1, -1,
           1, -1, -1, -1, -1, -1, 1, 1, 1, -1, 1, 1, -1, -1, 1, -1, -1, -1}};

      double GetValidSampleRate(double sampleRate, unsigned fourierScaleFactor, unsigned scScaleFactor)
      {
        double dftLength = dft_length[fourierScaleFactor - 1];
        double subcarrierSpacing = sc_spacing[scScaleFactor - 1];
        double baseRate = dftLength * subcarrierSpacing;

        if (sampleRate < baseRate)
        {
          return baseRate;
        }

        double requestedOsr = sampleRate / baseRate;
        double cpLength = cp_length[fourierScaleFactor - 1];
        auto achievableCpSamples = ceil(static_cast<double>(cpLength) * requestedOsr);
        double actualOsr = achievableCpSamples / cpLength;
        return baseRate * actualOsr;
      }

      template <class T>
      void fftShift(T &array)
      {
        std::rotate(array.begin(), array.begin() + array.size() / 2, array.end());
      }

      template <class T>
      void Multiply(std::vector<T> &first_array, std::vector<T> &second_array)
      {
        std::transform(first_array.begin(), first_array.end(), second_array.begin(),
                       first_array.begin(),
                       [](T first, T second)
                       { return first * second; });
      }

      template <class T>
      void Divide(std::vector<T> &first_array, std::vector<T> &second_array)
      {
        std::transform(first_array.begin(), first_array.end(), second_array.begin(),
                       first_array.begin(),
                       [](T &first, T &second)
                       { return first / second; });
      }

      void PhaseShiftRad(complex_vec &array, double phaseOffset, double phaseSlope)
      {
        std::transform(array.begin(), array.end(), array.begin(),
                       [&phaseOffset, &phaseSlope](std::complex<double> in)
                       {
                         phaseOffset += phaseSlope;
                         return in * std::polar(1.0, phaseOffset);
                       });
      }

      void PhaseShiftRad(complex_span &array, double phaseOffset, double phaseSlope)
      {
        std::transform(array.begin(), array.end(), array.begin(),
                       [&phaseOffset, &phaseSlope](std::complex<double> in)
                       {
                         phaseOffset += phaseSlope;
                         return in * std::polar(1.0, phaseOffset);
                       });
      }

      void Least_squares_fit(std::vector<double> &y_values,
                             std::vector<double> &x_values, double &slope,
                             double &offset)
      {
        int64_t i;
        double sum_x = 0;
        double sum_x_squared = 0;
        double sum_xy = 0;
        double sum_y = 0;

        double D;

        for (i = 0; i < y_values.size(); i++)
        {
          sum_x += x_values[i];
          sum_y += y_values[i];
          sum_xy += (x_values[i] * y_values[i]);
          sum_x_squared += (x_values[i] * x_values[i]);
        }

        D = static_cast<double>(y_values.size()) * sum_x_squared - sum_x * sum_x;

        slope = (static_cast<double>(y_values.size()) * sum_xy - sum_x * sum_y) / D;
        offset = (sum_y * sum_x_squared - sum_x * sum_xy) / D;
      }

      OfdmSymbol AddCyclicPrefix(unsigned numSamples, const OfdmSymbol &symbolIn)
      {
        auto samples = symbolIn.samples();
        std::vector<std::complex<double>> samplesOut(samples.size() + numSamples);

        for (unsigned i = 0; i < numSamples; ++i)
        {
          samplesOut[i] = samples[samples.size() - numSamples + i];
        }
        for (unsigned i = numSamples; i < samplesOut.size(); ++i)
        {
          samplesOut[i] = samples[i - numSamples];
        }
        return OfdmSymbol(samplesOut, Domain::time);
      }

      std::vector<double> CorrelateComplex(complex_vec &pattern,
                                           const_complex_span search)
      {
        auto patternLength = pattern.size();
        if (patternLength < search.size())
        {
          pattern.resize(search.size());
        }
        auto inputSpec = FFT(pattern);
        auto searchSpec = FFT(search);

        complex_vec correlation(pattern.size());
        std::transform(searchSpec.begin(), searchSpec.end(), inputSpec.begin(), correlation.begin(),
                       [](std::complex<double> &arg1, std::complex<double> &arg2)
                       {
                         return arg1 * std::conj(arg2);
                       });

        auto corrArray = IFFT(correlation);
        std::vector<double> output(corrArray.size());
        std::transform(corrArray.begin(), corrArray.end(), output.begin(),
                       [](std::complex<double> &arg1)
                       { return sqrt(std::norm(arg1)); });

        if (patternLength < pattern.size())
        {
          pattern.resize(patternLength);
        }
        return output;
      }

      std::vector<double> CorrelateComplex(complex_vec &pattern,
                                           const_complex_span::iterator start,
                                           const_complex_span::iterator stop)
      {
        const_complex_span search(start, stop);
        auto patternLength = pattern.size();
        if (patternLength < search.size())
        {
          pattern.resize(search.size());
        }

        auto inputSpec = FFT(pattern);
        auto searchSpec = FFT(search);

        complex_vec correlation(pattern.size());
        std::transform(searchSpec.begin(), searchSpec.end(), inputSpec.begin(),
                       correlation.begin(),
                       [](std::complex<double> &arg1, std::complex<double> &arg2)
                       {
                         return arg1 * std::conj(arg2);
                       });

        auto corrArray = IFFT(correlation);
        std::vector<double> output(corrArray.size());
        std::transform(corrArray.begin(), corrArray.end(), output.begin(),
                       [](std::complex<double> &arg1)
                       { return sqrt(std::norm(arg1)); });

        if (patternLength < pattern.size())
        {
          pattern.resize(patternLength);
        }
        return output;
      }

      std::vector<double> CorrelateReal(std::vector<double> &pattern, std::vector<double> &search)
      {
        if (pattern.size() < search.size())
        {
          pattern.resize(search.size());
        }

        auto inputSpec = FFT(pattern);
        auto searchSpec = FFT(search);

        std::vector<double> correlation;
        correlation.reserve(searchSpec.size());

        for (std::vector<double>::iterator it = searchSpec.begin(), it_s = inputSpec.begin(); it != searchSpec.end(); ++it, ++it_s)
        {
          std::complex<double> a(*it, *std::next(it));
          std::complex<double> b(*it_s, *std::next(it_s));
          auto c = a * std::conj(b);
          correlation.push_back(std::real(c));
          correlation.push_back(std::imag(c));
          std::advance(it, 1);
          std::advance(it_s, 1);
        }

        auto corrArray = IFFT(correlation);
        std::vector<double> output(corrArray.size());
        std::transform(corrArray.begin(), corrArray.end(), output.begin(),
                       [](double &arg)
                       { return std::abs(arg); });
        return output;
      }

      void IntegerSampleAlignment(int delay, complex_vec &input)
      {
        if (delay > input.size() - 1)
        {
          std::cout << "SampleAlignment::Error delay exceeds input size "
                    << std::endl;
          return;
        }
        std::rotate(input.begin(), input.begin() + delay, input.end());
      }

      std::map<int, unsigned> SubCarrToDftIndexMap(int dftSize)
      {
        std::map<int, unsigned> dftMap;

        for (int i = 0, index = 0; i < dftSize / 2; ++i, ++index)
        {
          dftMap[i] = index;
        }
        for (int i = -dftSize / 2, index = dftSize / 2; i < 0; ++i, ++index)
        {
          dftMap[i] = index;
        }

        return dftMap;
      }

      std::map<unsigned, int> DftToSubCarrIndexMap(int dftSize)
      {
        std::map<unsigned, int> dftMap;

        for (int i = 0, index = 0; i < dftSize / 2; ++i, ++index)
        {
          dftMap[index] = i;
        }
        for (int i = -dftSize / 2, index = dftSize / 2; i < 0; ++i, ++index)
        {
          dftMap[index] = i;
        }

        return dftMap;
      }

      std::vector<unsigned> GetFftIndexMap(int fftSize)
      {
        std::vector<unsigned> out;
        out.reserve(fftSize);

        for (unsigned i = 0; i < fftSize / 2; ++i)
        {
          out.emplace_back(fftSize / 2 + i);
        }
        for (unsigned i = 0; i < fftSize / 2; ++i)
        {
          out.emplace_back(i);
        }

        return out;
      }

      void PhaseUnwrapRad(const std::vector<double> &in_ary, const double &limit, std::vector<double> &out_ary)
      {
        // This version ported from rf_math updated April2008
        // Changed to do intermediate calculation as doubles on Mar182009
        //    Helps errors on large array sizes with large accumulated phase
        //    If calculations done as single precision...results match vp_phase_unwrap
        //    bif

        double present_v, last_v;
        int i; //  which_unit;
        double scale;
        double y;
        double delta;
        int in_size = in_ary.size();

        int out_size = out_ary.size();
        if (out_size < in_size)
        {
          out_ary.resize(in_size);
          out_size = in_size;
        }

        scale = M_PI * 2.0; // 2*M_PI/180;

        y = 0.0;

        for (i = 0; i < in_size; i++)
        {
          if (i == 0)
          {
            present_v = static_cast<double>(in_ary[i]);
            last_v = 0.0;
          }
          else
          {
            present_v = static_cast<double>(in_ary[i]);
            last_v = static_cast<double>(in_ary[i - 1]);
          }
          delta = present_v - last_v;
          if (delta > static_cast<double>(limit))
            y -= static_cast<double>(scale);
          else if (delta < static_cast<double>(-limit))
            y += static_cast<double>(scale);

          out_ary[i] = (static_cast<double>(in_ary[i]) + y);
        }
      }

      std::vector<int> IndexToSubCarrMap(int numOccupiedSubCarr)
      {
        std::vector<int> k_Occ;
        for (int i = -numOccupiedSubCarr / 2; i < numOccupiedSubCarr / 2 + 1; ++i)
        {
          if (i != 0)
            k_Occ.push_back(i);
        }
        return k_Occ;
      }

    void InterpolateEqualizerSubcarriers(uint64_t startSc, uint64_t numSc, const std::vector<unsigned> &hasData, complex_vec &subcarriers)
    {
        // first need to unwrap phases
        std::vector<double> dataPhase;

        // only unwrapping phases with data
        for (int i = startSc; i < startSc + numSc; ++i)
        {
            if (hasData[i])
            {
                dataPhase.push_back(std::arg(subcarriers[i]));
            }
        }

        std::vector<double> unwrappedPhase(dataPhase.size());
        PhaseUnwrapRad(dataPhase, M_PI, unwrappedPhase);

        DEBUG_EQUALIZER DumpDebug("Unwrapped phase", "radians", "tag", unwrappedPhase);

        // put back unwrapped phases into full dft size array
        std::vector<double> phase(subcarriers.size(), 0);
        auto phaseIter = unwrappedPhase.begin();

        for (int i = startSc; i < startSc + numSc; ++i)
        {
            if (hasData[i])
            {
                phase[i] = *phaseIter;
                ++phaseIter;
            }
        }

        for (int i = startSc; i < startSc + numSc; ++i)
        {
            if (!hasData[i])
            {
                std::complex<double> upperSc(0), lowerSc(0);
                double upperPhase(0), lowerPhase(0);
                int lowerIndex(-1), upperIndex(-1);
                unsigned lowerSearchBoundary(0);
                unsigned upperSearchBoundary(hasData.size());

                for (int j = i; j < upperSearchBoundary; ++j)
                {
                    if (hasData[j])
                    {
                        upperSc = subcarriers[j];
                        upperPhase = phase[j];
                        upperIndex = j;
                        break;
                    }
                }

                for (int j = i; j > lowerSearchBoundary; j -= 1)
                {
                    if (hasData[j])
                    {
                        lowerSc = subcarriers[j];
                        lowerPhase = phase[j];
                        lowerIndex = j;
                        break;
                    }
                }

                if(lowerIndex < 0 && upperIndex >= 0) // need to extrapolate down
                {
                    DEBUGFLAG std::cout << "Extrapolation [" << i << "] >>>>>>>>>> DOWN" << std::endl;
                    lowerIndex = upperIndex;
                    lowerSc = upperSc;
                    lowerPhase = upperPhase;

                    for (int j = lowerIndex + 1; j < upperSearchBoundary; ++j)
                    {
                        if (hasData[j])
                        {
                            upperSc = subcarriers[j];
                            upperPhase = phase[j];
                            upperIndex = j;
                            break;
                        }
                    }
                }

                if(lowerIndex >= 0 && upperIndex < 0) // need to extrapolate up
                {
                    DEBUGFLAG std::cout << "Extrapolation [" << i << "] >>>>>>>>>> UP" << std::endl;
                    upperIndex = lowerIndex;
                    upperSc = lowerSc;
                    upperPhase = lowerPhase;

                    for (int j = upperIndex - 1; j > lowerSearchBoundary; j -= 1)
                    {
                        if (hasData[j])
                        {
                            lowerSc = subcarriers[j];
                            lowerPhase = phase[j];
                            lowerIndex = j;
                            break;
                        }
                    }
                }

                auto phaseSlope = (upperPhase - lowerPhase) / (static_cast<double>(upperIndex - lowerIndex));
                auto magSlope = (std::abs(upperSc) - std::abs(lowerSc)) / (static_cast<double>(upperIndex - lowerIndex));

                auto interpolatedPhase = phaseSlope * static_cast<double>(i - lowerIndex) + lowerPhase;
                auto interpolatedMag = magSlope * static_cast<double>(i - lowerIndex) + std::abs(lowerSc);

                DEBUGFLAG std::cout << "Interpolation sc[" << i << "] theta = " <<interpolatedPhase << " lower phase = " << lowerPhase << "upper phase = "<< upperPhase << std::endl;

                subcarriers[i] = std::polar(interpolatedMag, interpolatedPhase);
                
            }
        }
    }

      std::vector<unsigned> BuildTrainingSignalMapping(unsigned fourierScaleFactor, unsigned dftLength)
      {
        int occupiedSubCarrs = sc_occupied[fourierScaleFactor - 1];
        int dftSubCarrs = dftLength;

        auto resourceToDft = SubCarrToDftIndexMap(dftSubCarrs);
        auto k_Occ = IndexToSubCarrMap(occupiedSubCarrs);

        std::vector<unsigned> indices;
        // create mapping
        for (int i = 0; i < occupiedSubCarrs / 4; ++i)
        {
          if (i <= occupiedSubCarrs / 8 - 1)
          {
            indices.push_back(resourceToDft[k_Occ[i * 4]]);
          }
          else
          {
            indices.push_back(resourceToDft[k_Occ[occupiedSubCarrs / 2 + 3 +
                                                  (i - occupiedSubCarrs / 8) * 4]]);
          }
        }

        return indices;
      }

      void BuildDemodRefSignalMapping(
          unsigned fourierScaleFactor,
          unsigned dftLength,
          unsigned numAntennas,
          unsigned numSymbols,
          std::vector<unsigned> &drsSlotMap,
          std::map<unsigned, std::vector<unsigned>> &drsScMap)
      {
        int occupiedSubCarrs = sc_occupied[fourierScaleFactor - 1];
        int dftSubCarrs = dftLength;

        auto dftMap = SubCarrToDftIndexMap(dftSubCarrs);
        auto k_Occ = IndexToSubCarrMap(occupiedSubCarrs);

        int antennaIndex(0); // only support one stream for now

        int nStep = (numAntennas <= 2) ? 5 : 10;
        int drsSymbols = floor(numSymbols / nStep);

        drsSlotMap.clear();
        drsScMap.clear();

        for (int n = 0; n < drsSymbols; ++n)
        {
          auto slotIndex = 1 + floor(antennaIndex / 4) + nStep * n;
          drsSlotMap.push_back(slotIndex);

          drsScMap.insert(std::make_pair(
              slotIndex, std::vector<unsigned>(dftSubCarrs, 0)));

          for (int i = 0; i < occupiedSubCarrs / 4; ++i)
          {
            auto scIndex = i * 4 + (antennaIndex + (n % 2) * 2) % 4;

            drsScMap[slotIndex][dftMap[k_Occ[scIndex]]] = 1;

            DEBUG_FRAME std::cout << "DRS Resource map Slot [" << slotIndex
                                  << "] Subcarrier [" << k_Occ[scIndex] << "]"
                                  << std::endl;
          }
        }
      }

      void BuildPCCMapping(const unsigned fourierScaleFactor,
                           const unsigned dftLength,
                           const unsigned numSymbols,
                           const std::map<unsigned, std::vector<unsigned>> &drsScMap,
                           std::map<unsigned, std::vector<unsigned>> &pccScMap)
      {
        int pccNumSc = 98;
        auto scLeftToAllocate = pccNumSc;
        int occupiedSubCarrs = sc_occupied[fourierScaleFactor - 1];

        auto dftMap = SubCarrToDftIndexMap(dftLength);
        auto k_Occ = IndexToSubCarrMap(occupiedSubCarrs);

        pccScMap.clear();

        for (unsigned i = 1; i < numSymbols; ++i)
        {
          std::vector<unsigned> pccScIndices(dftLength, 0);

          if (drsScMap.find(i) != drsScMap.end())
          {
            auto drsScIndices = drsScMap.at(i);
            auto unfilledSc = occupiedSubCarrs - occupiedSubCarrs / 4;

            if (unfilledSc <= scLeftToAllocate)
            {
              for (int sc = 0; sc < occupiedSubCarrs; ++sc)
              {
                auto dftIndex = dftMap[k_Occ[sc]];

                auto alreadyFilled = false;

                if (drsScIndices.at(dftIndex) == 1)
                  alreadyFilled = true;

                if (!alreadyFilled)
                {
                  pccScIndices[dftIndex] = 1;
                  // std::cout << "Shared PCC #" << scLeftToAllocate << " >> Slot " <<
                  // i << " index = "<< dftIndex << std::endl;
                  --scLeftToAllocate;
                }
              }
            }
            else
            {
              // TODO(lzakrajs) if we have more empty subcarriers
              // in the symbol than pcc subcarriers left to
              // allocate, then we need to spread the pcc subcarriers across
              // the rest of the bandwidth.. see TS 103 636 5.2.4
              std::cout << "Error this case is not yet supported for Physical "
                           "channel allocation."
                        << std::endl;
            }
          }
          else
          { // no drs subcarriers in this slot
            auto unfilledSc = occupiedSubCarrs;

            if (unfilledSc <= scLeftToAllocate)
            {
              for (int sc = 0; sc < occupiedSubCarrs; ++sc)
              {
                auto dftIndex = dftMap[k_Occ[sc]];
                pccScIndices[dftIndex] = 1;
                // std::cout << "PCC #" << scLeftToAllocate << " >> Slot " << i << "
                // index = "<< dftIndex << std::endl;
                --scLeftToAllocate;
              }
            }
            else
            {
              // TODO(lzakrajs): if we have more empty subcarriers
              // in the symbol than pcc subcarriers left to
              // allocate, then we need to spread the pcc subcarriers across
              // the rest of the bandwidth.. see TS 103 636 5.2.4
              std::cout << "Error this case is not yet supported for Physical "
                           "channel allocation."
                        << std::endl;
            }
          }

          pccScMap.insert({i, pccScIndices});

          // no need to continue after we allocate all the pcc symbols
          if (scLeftToAllocate < 1)
            break;
        }
      }

      double ModTypeToScale(const ModType &modType)
      {
        double scale = 1.0;
        switch (modType)
        {
        case (ModType::MOD_BPSK):
          // scale = 1/sqrt(2.0);
          scale = 1.0;
          break;
        case (ModType::MOD_QPSK):
          scale = 1 / sqrt(2.0);
          break;
        case (ModType::MOD_16QAM):
          scale = 1 / sqrt(10.0);
          break;
        case (ModType::MOD_64QAM):
          scale = 1 / sqrt(42.0);
          break;
        case (ModType::MOD_256QAM):
          scale = 1 / sqrt(170.0);
          break;
        default:

          break;
        }

        return (scale);
      }

      int ModTypeToBps(const ModType &modType)
      {
        int bps = 1;
        switch (modType)
        {
        case (ModType::MOD_BPSK):
          bps = 1;
          break;
        case (ModType::MOD_QPSK):
          bps = 2;
          break;
        case (ModType::MOD_16QAM):
          bps = 4;
          break;
        case (ModType::MOD_64QAM):
          bps = 6;
          break;
        case (ModType::MOD_256QAM):
          bps = 8;
          break;
        default:

          break;
        }

        return (bps);
      }

      std::vector<double> ModulationSymbolAxisGenerator(const ModType &modType)
      {
        // MOD_PI2_BPSK, MOD_BPSK, MOD_QPSK, MOD_16QAM, MOD_64QAM, MOD_256QAM
        double scale = ModTypeToScale(modType);
        int numAxisSymbols(1);
        double maxValue(1);

        switch (modType)
        {
        case (ModType::MOD_BPSK):
          numAxisSymbols = 2;
          maxValue = 1.0 * scale;
          break;
        case (ModType::MOD_QPSK):
          numAxisSymbols = 2;
          maxValue = 1.0 * scale;
          break;
        case (ModType::MOD_16QAM):
          numAxisSymbols = 4;
          maxValue = 3.0 * scale;
          break;
        case (ModType::MOD_64QAM):
          numAxisSymbols = 8;
          maxValue = 7.0 * scale;
          break;
        case (ModType::MOD_256QAM):
          numAxisSymbols = 16;
          maxValue = 15.0 * scale;
          break;
        default:

          break;
        }

        std::vector<double> axisValues;
        double spacing = (2.0 * maxValue) / (numAxisSymbols - 1);

        for (int i = 0; i < numAxisSymbols; ++i)
        {
          axisValues.push_back(-maxValue + spacing * i);
        }

        return (axisValues);
      }

      void dec2binArray(const int &value, const int &numBits, std::vector<int> &binSequence)
      {
        binSequence.clear();
        binSequence.reserve(numBits);
        for (int i = 0; i < numBits; ++i)
        {
          binSequence.push_back((value >> i) & 0x1);
        }
      }

      complex_vec ModulationBuilder(const ModType &modType)
      {
        complex_vec idealSymbols;
        auto axis = ModulationSymbolAxisGenerator(modType);

        for (int i = 0; i < axis.size(); ++i)
        {
          for (int j = 0; j < axis.size(); ++j)
          {
            idealSymbols.push_back({axis[i], axis[j]});
          }
        }

        return idealSymbols;
      }

      std::vector<std::complex<double>> ModulationMapper(const ModType &modType, std::vector<int> &bits)
      {
        // MOD_PI2_BPSK, MOD_BPSK, MOD_QPSK, MOD_16QAM, MOD_64QAM, MOD_256QAM
        size_t numBits = bits.size();

        int bps = ModTypeToBps(modType);
        double scale = ModTypeToScale(modType);
        int numState = floor(static_cast<double>(numBits) / static_cast<double>(bps));

        std::vector<std::complex<double>> outputSymbols(numState);
        for (int i = 0; i < numState; ++i)
        {
          switch (modType)
          {
          case (ModType::MOD_BPSK):
            outputSymbols[i] =
                scale * (std::complex<double>(1 - 2 * bits[i], 1 - 2 * bits[i]));
            break;
          case (ModType::MOD_QPSK):
            outputSymbols[i] =
                scale * (std::complex<double>(1 - 2 * bits[2 * i],
                                              1 - 2 * bits[2 * i + 1]));
            break;
          case (ModType::MOD_16QAM):
            outputSymbols[i] =
                scale *
                (std::complex<double>(
                    (1 - 2 * bits[4 * i]) * (2 - (1 - 2 * bits[4 * i + 2])),
                    (1 - 2 * bits[4 * i + 1]) * (2 - (1 - 2 * bits[4 * i + 3]))));
            break;
          case (ModType::MOD_64QAM):
            outputSymbols[i] =
                scale * (std::complex<double>(
                            (1 - 2 * bits[6 * i]) *
                                (4 - (1 - 2 * bits[6 * i + 2]) *
                                         (2 - (1 - 2 * bits[6 * i + 4]))),
                            (1 - 2 * bits[6 * i + 1]) *
                                (4 - (1 - 2 * bits[6 * i + 3]) *
                                         (2 - (1 - 2 * bits[6 * i + 5])))));
            break;
          case (ModType::MOD_256QAM):
            outputSymbols[i] =
                scale *
                std::complex<double>(
                    (1 - 2 * bits[8 * i]) *
                        (8 - (1 - 2 * bits[8 * i + 2]) *
                                 (4 - (1 - 2 * bits[8 * i + 4]) *
                                          (2 - (1 - 2 * bits[8 * i + 6])))),
                    (1 - 2 * bits[8 * i + 1]) *
                        (8 - (1 - 2 * bits[8 * i + 3]) *
                                 (4 - (1 - 2 * bits[8 * i + 5]) *
                                          (2 - (1 - 2 * bits[8 * i + 7])))));
            break;
          default:

            break;
          }
        }

        return (outputSymbols);
      }

      complex_vec BuildTrainingSignal(unsigned fourierScaleFactor,
                                      unsigned numStfSymbols, 
                                      unsigned numAntenna,
                                      std::array<std::complex<double>, 14> &y_beta)
      {
        int occupiedSubCarrs = sc_occupied[fourierScaleFactor - 1];

        // build root sequence
        complex_vec y_0(numStfSymbols);
        if (fourierScaleFactor == 1)
        {
          auto rootSeqSize = y_beta.size();
          for (unsigned i = 0; i < numStfSymbols; ++i)
          {
            y_0[i] = y_beta[i % rootSeqSize];
          }
        }
        else
        {
          auto rootSeqSize = y_beta_2.size();
          for (unsigned i = 0; i < numStfSymbols; ++i)
          {
            y_0[i] = y_beta_2[i % rootSeqSize];
          }
        }

        DEBUG_FRAME
        {
          for (auto &sample : y_0)
          {
            std::cout << "y_0: " << std::real(sample) << "," << std::imag(sample)
                      << std::endl;
          }
        }

        complex_vec stf;
        for (int sc = 0; sc < occupiedSubCarrs / 4; ++sc)
        {
          stf.push_back(
              y_0[(static_cast<int>(sc + 2 * log2(numAntenna)) % (occupiedSubCarrs / 4))]);
        }

        DEBUG_FRAME
        {
          for (auto &sample : stf)
          {
            std::cout << "stf: " << std::real(sample) << "," << std::imag(sample)
                      << std::endl;
          }
        }

        return stf;
      }

      std::map<unsigned, std::vector<std::complex<double>>> BuildDemodRefSignal(unsigned fourierScaleFactor, unsigned numTimeSymbols)
      {
        int antennaIndex(0);

        int occupiedSubCarrs = sc_occupied[fourierScaleFactor - 1];

        auto rootSeqSize = drs_beta_1.size();
        std::vector<std::complex<double>> y_beta(occupiedSubCarrs);

        // DBG_PRINTOUT qDebug() << " Y beta";

        for (int i = 0; i < occupiedSubCarrs; ++i)
        {
          y_beta[i] = drs_beta_1[i % rootSeqSize];

          // DBG_PRINTOUT qDebug() << std::real(y_beta[i]) << ","<<
          // std::imag(y_beta[i]);
        }

        std::map<unsigned, std::vector<std::complex<double>>> drs;

        for (unsigned l = 0; l < numTimeSymbols; ++l)
        {
          std::vector<std::complex<double>> drsSymbol;
          if (antennaIndex <= 4)
          {
            for (int i = 0; i < occupiedSubCarrs / 4; ++i)
            {
              // DBG_PRINTOUT qDebug() << "drs index = " << 4 * i + antennaIndex % 4;
              drsSymbol.push_back(y_beta[4 * i + antennaIndex % 4]);
            }

            drs.insert(std::make_pair(l, drsSymbol));
          }
          else
          {
            for (int i = 0; i < occupiedSubCarrs / 4; ++i)
            {
              drsSymbol.push_back(-1.0 * y_beta[4 * i + antennaIndex % 4]);
            }
            drs.insert(std::make_pair(l, drsSymbol));
          }
        }

        return drs;
      }

      void Least_squares_fit(double *y_values, double *x_values, double *res, int64_t nelm)
      {
        int64_t i;
        double sum_x = 0;
        double sum_x_squared = 0;
        double sum_xy = 0;
        double sum_y = 0;

        double D;

        for (i = 0; i < nelm; i++)
        {
          sum_x += x_values[i];
          sum_y += y_values[i];
          sum_xy += (x_values[i] * y_values[i]);
          sum_x_squared += (x_values[i] * x_values[i]);
        }

        D = static_cast<double>(nelm) * sum_x_squared - sum_x * sum_x;
        res[1] = (static_cast<double>(nelm) * sum_xy - sum_x * sum_y) / D;
        res[0] = (sum_y * sum_x_squared - sum_x * sum_xy) / D;
      }

      void CarrierRotation(complex_vec &data, double phase)
      {
        for (auto &point : data)
        {
          point = point * std::polar(1.0, phase);
        }
      }

      void CarrierRotation(qam_vec &data, double phase)
      {
        for (auto &point : data)
        {
          point.value = point.value * std::polar(1.0, phase);
        }
      }

      void ApplyPhaseTracking(qam_vec& input, const qam_vec& idealData)
      {
          double avgPhase = 0;
          for(size_t i = 0; i < input.size(); ++i)
          {
              auto rotatedInput = input[i].value * std::polar(1.0, -std::arg(input[i].value));
              auto rotatedRef = idealData[i].value * std::polar(1.0, -std::arg(input[i].value)); 
              
              avgPhase += std::arg(rotatedInput) - std::arg(rotatedRef);
          }
          avgPhase /= input.size();
          CarrierRotation(input, -avgPhase);
      }

      void ApplyPhaseTracking(std::vector<qam_vec>& inputGrid, const std::vector<qam_vec>& idealGrid)
      {
          
          for(size_t i = 0; i < inputGrid.size(); ++i)
          {
              ApplyPhaseTracking(inputGrid[i], idealGrid[i]);
          }
          
      }

      void ApplyMagTracking(qam_vec& input, const qam_vec& idealData)
      {
          std::vector<double> iar, qar, ia, qa;
          double avgMag(0), avgMagRef(0);
          for (int i = 0; i < input.size(); ++i)
          {
            avgMag += std::abs(input[i].value);
            avgMagRef += std::abs(idealData[i].value);
          }
          avgMag /= input.size();
          avgMagRef /= input.size();

          double scale =  avgMagRef / avgMag;

          for (size_t xx = 0; xx < input.size(); xx++)
          {
            input[xx].value *= scale;
          }
      }

      void ApplyMagTracking(std::vector<qam_vec>& inputGrid, const std::vector<qam_vec>& idealGrid)
      {
         
          for(size_t i = 0; i < inputGrid.size(); ++i)
          {
              ApplyMagTracking(inputGrid[i], idealGrid[i]);
          }
          
      }

      double CalculateEvm(qam_vec &measuredData,
                          const qam_vec &idealData)
      {
        double numerator(0);
        double denominator(0);

        for (int i = 0; i < measuredData.size(); ++i)
        {
          numerator += std::norm(measuredData[i].value - idealData[i].value);
          denominator += std::norm(idealData[i].value);
        }

        double evm = numerator / denominator;

        return evm;
      }

      double CalculateEvm(std::vector<qam_vec> &measuredData,
                          const std::vector<qam_vec> &idealData)
      {
        double totalSymbols = 0;
        std::vector<double> numSym(measuredData.size());
        std::vector<double> evms(measuredData.size());

        for (unsigned i = 0; i < measuredData.size(); ++i)
        {
          if (measuredData[i].size() > 0)
          {
            auto evm = CalculateEvm(measuredData[i], idealData[i]);
            evms[i] = evm;
            numSym[i] = measuredData[i].size();
            totalSymbols += measuredData[i].size();
          }
        }

        double avgEvm(0);
        for (int sym = 0; sym < measuredData.size(); ++sym)
        {
          if (measuredData[sym].size() > 0)
          {
            double weight = numSym[sym] / totalSymbols;
            avgEvm += evms[sym] * weight;
          }
        }
        return avgEvm;
      }

      double CalculateEvm(const complex_vec &measuredData,
                          const complex_vec &idealData)
      {
        double numerator(0);
        double denominator(0);

        for (int i = 0; i < measuredData.size(); ++i)
        {
          numerator += std::norm(measuredData[i] - idealData[i]);
          denominator += std::norm(idealData[i]);
        }

        double evm = numerator / denominator;

        return evm;
      }

      double CalculateEvm(const std::complex<double> &measuredData,
                          const std::complex<double> &idealData)
      {
        return std::abs(measuredData - idealData) / std::abs(idealData) * 100.0;
      }

      /////////////////////////////////////////////////////////////////////////////
      // DectFrameConfig
      /////////////////////////////////////////////////////////////////////////////
      DectFrameConfig::DectFrameConfig(const unsigned fourierScaleFactor,
                                       const unsigned dftLength, const unsigned OSR,
                                       const unsigned numSymbols)
          : m_fourierScaleFactor(fourierScaleFactor),
            m_dftLength(dftLength),
            m_overSampleRatio(OSR),
            m_numAntennas(1),
            m_occupiedSubcarriers(sc_occupied[m_fourierScaleFactor - 1]),
            m_numSymbols(numSymbols),
            m_cpLength(cp_length[m_fourierScaleFactor - 1] * m_overSampleRatio),
            m_symbolLength(m_dftLength + m_cpLength)
      {
        BuildDemodRefSignalMapping(m_fourierScaleFactor, m_dftLength, m_numAntennas,
                                   m_numSymbols, m_drsSymbols, m_drsScMap);
        m_drs = BuildDemodRefSignal(m_fourierScaleFactor, m_numSymbols);

        BuildPCCMapping(m_fourierScaleFactor, m_dftLength, m_numSymbols, m_drsScMap,
                        m_pccScMap);
      }

      bool DectFrameConfig::isDrsSymbol(unsigned symbol) const
      {
        return (std::find(m_drsSymbols.begin(), m_drsSymbols.end(), symbol) !=
                m_drsSymbols.end());
      }

      bool DectFrameConfig::isPccSymbol(unsigned symbol) const
      {
        return (m_pccScMap.find(symbol) != m_pccScMap.end());
      }

      const std::vector<unsigned> &DectFrameConfig::GetDrsScIndices(
          unsigned symbol) const
      {
        return m_drsScMap.at(symbol);
      }

      const std::vector<unsigned> &DectFrameConfig::GetPccScIndices(
          unsigned symbol) const
      {
        return m_pccScMap.at(symbol);
      }

      qam_vec DectFrameConfig::ExtractDectSymbols( const unsigned symbol, 
                                              const ModType &pdcMcs, 
                                              const complex_vec &subcarrier
                                            ) const
      {
          qam_vec data;
          data.reserve(subcarrier.size());

          auto isDrs = isDrsSymbol(symbol);
          auto isPcc = isPccSymbol(symbol);

          // second half of fft (negative bins)
          // push into subcarrier list low freq -> high freq
          for (int i = subcarrier.size() - m_occupiedSubcarriers / 2; i < subcarrier.size(); ++i)
          {
              bool isData = true;
              if (isDrs)
              {
                  if (m_drsScMap.at(symbol)[i])
                  {
                      data.push_back({ModType::MOD_BPSK, subcarrier[i], SymbolType::DRS});
                      isData = false; 
                  }
              }
              if (isPcc)
              {
                  if (m_pccScMap.at(symbol)[i])
                  {
                      data.push_back({ModType::MOD_QPSK, subcarrier[i], SymbolType::PCC});
                      isData = false;
                  }
              }
              if(isData)
              {
                  data.push_back({pdcMcs, subcarrier[i], SymbolType::PDC});
              }
          }

          // first half of fft (positive bins)
          // push into subcarrier list low freq -> high freq
          for (int i = 1; i < m_occupiedSubcarriers / 2 + 1; ++i)
          {
              bool isData = true;
              if (isDrs)
              {
                  if (m_drsScMap.at(symbol)[i])
                  {
                      data.push_back({ModType::MOD_BPSK, subcarrier[i], SymbolType::DRS});
                      isData = false; 
                  }
              }
              if (isPcc)
              {
                  if (m_pccScMap.at(symbol)[i])
                  {
                      data.push_back({ModType::MOD_QPSK, subcarrier[i], SymbolType::PCC});
                      isData = false;
                  }
              }
              if(isData)
              {
                  data.push_back({pdcMcs, subcarrier[i], SymbolType::PDC});
              }
          }

          return data;
      }

      void DectFrameConfig::SortSubcarriers( const unsigned symbol, 
                                              const qam_vec& inputSymbol, 
                                              qam_vec& dataSymbols, 
                                              qam_vec &drsSymbols
                                            ) const
      {
          for (auto &elem : inputSymbol)
          {
              if (elem.type == SymbolType::DRS)
                  drsSymbols.push_back(elem);
              else
                  dataSymbols.push_back(elem);
          }
      }

      complex_vec DectFrameConfig::GetDataSubcarriers(
          const unsigned symbol, const complex_vec &subcarrier,
          std::vector<int> &dataScIndices) const
      {
        auto dftToSc = DftToSubCarrIndexMap(subcarrier.size());

        complex_vec data;

        auto isDrs = isDrsSymbol(symbol);
        auto isPcc = isPccSymbol(symbol);

        // second half of fft (negative bins)
        // push into subcarrier list low freq -> high freq
        for (int i = subcarrier.size() - m_occupiedSubcarriers / 2;
             i < subcarrier.size(); ++i)
        {
          bool isData = true;
          // logic-> if it is not a drs sc AND it's not a pcc sc
          // then must be a data sc so plug it into the list
          if (isDrs)
          {
            if (m_drsScMap.at(symbol)[i])
              isData = false;
          }
          if (isPcc)
          {
            if (m_pccScMap.at(symbol)[i])
              isData = false;
          }
          if (isData)
          {
            data.push_back(subcarrier[i]);
            dataScIndices.push_back(dftToSc[i]);
          }
        }

        // first half of fft (positive bins)
        // push into subcarrier list low freq -> high freq
        for (int i = 1; i < m_occupiedSubcarriers / 2 + 1; ++i)
        {
          bool isData = true;
          // logic-> if it is not a drs sc AND it's not a pcc sc
          // then must be a data sc so plug it into the list
          if (isDrs)
          {
            if (m_drsScMap.at(symbol)[i])
              isData = false;
          }
          if (isPcc)
          {
            if (m_pccScMap.at(symbol)[i])
              isData = false;
          }
          if (isData)
          {
            data.push_back(subcarrier[i]);
            dataScIndices.push_back(dftToSc[i]);
          }
        }

        return data;
      }

      complex_vec DectFrameConfig::GetDrsSubcarriers(const unsigned symbol, const complex_vec &subcarrier) const
      {
        complex_vec data;
        for (int i = subcarrier.size() - m_occupiedSubcarriers / 2;
             i < subcarrier.size(); ++i)
        {
          if (m_drsScMap.at(symbol)[i])
          {
            data.push_back(subcarrier[i]);
          }
        }
        for (int i = 1; i < m_occupiedSubcarriers / 2; ++i)
        {
          if (m_drsScMap.at(symbol)[i])
          {
            data.push_back(subcarrier[i]);
          }
        }

        return data;
      }

      std::complex<double> DectFrameConfig::DrsRef(unsigned symbol, unsigned subcarrier) const
      {
        return m_drs.at(symbol)[subcarrier];
      }
      /////////////////////////////////////////////////////////////////////////////////////////////////
      ////////////////////////////////////////////////////////////////////////////////////////////////

      ////////////////////////////////////////////////////////////////////////////////////////////////
      // Detector
      ////////////////////////////////////////////////////////////////////////////////////////////////
      std::complex<double> Detector::detect(const std::complex<double> &inputSymbol) const
      {
        if (m_mcs == ModType::MOD_BPSK_PI)
        {
          std::complex<double> rotator(std::polar(1.0, -M_PI / 4));
          auto symbol = inputSymbol;
          auto ideal = inputSymbol * rotator;
          if (std::real(ideal) > 0)
            return {1 / sqrt(2), 1 / sqrt(2)};
          else
            return {-1 / sqrt(2), -1 / sqrt(2)};
        }

        auto diffI = std::numeric_limits<double>::max();
        auto diffQ = std::numeric_limits<double>::max();

        double idealI = 0;
        double idealQ = 0;

        for (std::vector<double>::const_iterator it = m_iAxis.begin();
             it != m_iAxis.end(); ++it)
        {
          auto diff = fabs(std::real(inputSymbol) - *it);
          if (diff < diffI)
          {
            diffI = diff;
            idealI = *it;
          }
        }

        for (std::vector<double>::const_iterator it = m_qAxis.begin();
             it != m_qAxis.end(); ++it)
        {
          auto diff = fabs(std::imag(inputSymbol) - *it);
          if (diff < diffQ)
          {
            diffQ = diff;
            idealQ = *it;
          }
        }

        return std::complex<double>(idealI, idealQ);
      }

      void GenerateIdealReference(const complex_vec &inputData, complex_vec &idealData, const Detector &detector)
      {
        idealData.clear();
        for (auto &symbol : inputData)
        {
          idealData.push_back(detector.detect(symbol));
        }
      }

      void GenerateIdealReference(const qam_vec &inputData, 
                                  complex_vec &idealData,
                                  const std::map<ModType, Detector> &multiDetector)
      {
        idealData.clear();
        for (auto &symbol : inputData)
        {
          idealData.push_back(multiDetector.at(symbol.mcs).detect(symbol.value));
        }
      }

      void GenerateIdealReferenceGrid(const std::vector<qam_vec>& inputGrid, 
                                        std::vector<qam_vec>& idealGrid, 
                                        const std::map<ModType, Detector> &multiDetector)
      {
          idealGrid.clear();
          idealGrid.reserve(inputGrid.size());
          for(auto &ofdmSymbol : inputGrid)
          {
              qam_vec idealOfdmSymbol;
              idealOfdmSymbol.reserve(ofdmSymbol.size());

              for(auto &symbol : ofdmSymbol)
              {
                  std::complex<double> idealVal = multiDetector.at(symbol.mcs).detect(symbol.value);
                  idealOfdmSymbol.push_back({symbol.mcs, idealVal, symbol.type});
              }

              idealGrid.push_back(std::move(idealOfdmSymbol));
          }
      }

      void GenerateIdealReference(
          const std::map<std::pair<int, int>, std::complex<double>> &inputData,
          std::map<std::pair<int, int>, std::complex<double>> &idealData,
          const Detector &detector)
      {
        idealData.clear();
        for (auto &symbol : inputData)
        {
          // std::cout << "symbol " << symbol.first.first << ", " <<
          // symbol.first.second << " ideal = " << std::abs(detect(symbol.second)) << "
          // : " << std::arg(detect(symbol.second))*180.0/M_PI << "  measure = "  <<
          // std::abs(symbol.second) << " : " << std::arg(symbol.second)*180.0/M_PI <<
          // std::endl;
          idealData.insert({symbol.first, detector.detect(symbol.second)});
        }
      }

      ///////////////////////////////////////////////////////////////////////////////////////////////
      // Timing Corrector
      ////////////////////////////////////////////////////////////////////////////////////////////////
      double TimingCorrector::measurePhaseSlope(unsigned symbolNum,
                                                const DectFrameConfig &frame,
                                                const complex_vec &subcarriers)
      {
        std::vector<double> y_phases;
        std::vector<double> x_sc;
        y_phases.reserve(frame.OccupiedSubcarriers());
        x_sc.reserve(frame.OccupiedSubcarriers());

        // start at second half of dft to grab neg bins
        double xNegDftOffset = subcarriers.size() - frame.OccupiedSubcarriers() / 2;
        double xScOffset = frame.OccupiedSubcarriers() / 2;

        std::vector<unsigned> drsMapping = frame.GetDrsScIndices(symbolNum);
        complex_vec error(frame.DftLength());

        unsigned drsIndex(0); // go from 0 to num of drs symbols, -neg sc --> +pos sc
        // compute symbol phase slope
        for (int i = xNegDftOffset; i < subcarriers.size(); ++i)
        {
          if (drsMapping[i])
          {
            x_sc.push_back(static_cast<double>(i) - xNegDftOffset - xScOffset);
            y_phases.push_back(std::arg((subcarriers[i] * subcarriers[i])));
            error[i] = std::arg((subcarriers[i] * subcarriers[i])) -
                       std::arg((frame.DrsRef(symbolNum, drsIndex) *
                                 frame.DrsRef(symbolNum, drsIndex)));
            ++drsIndex;
          }
        }

        for (int i = 1; i < frame.OccupiedSubcarriers() / 2; ++i)
        {
          if (drsMapping[i])
          {
            x_sc.push_back(i);
            y_phases.push_back(std::arg((subcarriers[i] * subcarriers[i])));
            error[i] = std::arg((subcarriers[i] * subcarriers[i])) -
                       std::arg((frame.DrsRef(symbolNum, drsIndex) *
                                 frame.DrsRef(symbolNum, drsIndex)));
            ++drsIndex;
          }
        }

        std::vector<double> unwrappedPhases(y_phases.size());
        PhaseUnwrapRad(y_phases, M_PI, unwrappedPhases);

        double slope, intercept;
        Least_squares_fit(unwrappedPhases, x_sc, slope, intercept);
        // DumpDebugPhase("drs Timing", "phases", CONV.IntToString(symbolNum), error);
        // DumpDebug("drs Timing", "phases", CONV.IntToString(symbolNum), error);
        return slope / 2; // squaring of symbols gives*2 phase shift
      }

      void TimingCorrector::MeasureTimingError(
          const DectFrameConfig &frame,
          const std::vector<complex_vec> &subcarrierList)
      {
        std::vector<double> y_slopes;
        std::vector<double> x_symbols;

        for (unsigned i = 0; i < subcarrierList.size(); ++i)
        {
          if (frame.isDrsSymbol(i + 1))
          {
            auto slope = measurePhaseSlope(i + 1, frame, subcarrierList[i]);
            y_slopes.push_back(slope);
            x_symbols.push_back(i + 1);
          }
        }

        if (y_slopes.size() > 1)
        {
          double offset(0.0);
          Least_squares_fit(y_slopes, x_symbols, m_slopeOfSlopes, offset);
        }
        DEBUG_FREQ_ERR std::cout << "Symbol Timing Measure::Phase shift per symbol = "
                                 << m_slopeOfSlopes * 180.0 / M_PI *
                                        frame.OccupiedSubcarriers()
                                 << std::endl;
      }

      void TimingCorrector::CorrectTimingError(
          const DectFrameConfig &frame,
          std::vector<complex_vec> &subcarrierList) const
      {
        for (int i = 0; i < subcarrierList.size(); ++i)
        {
          double slope = -1.0 * GetAveragePhaseSlope() * (i + 1);
          complex_vec slopeCorrection;

          int dftLength = subcarrierList[0].size();

        //   double tilt = 2 * M_PI / (180.0 * frame.OccupiedSubcarriers());
          for (int j = 0; j < dftLength / 2; ++j)
          {
            slopeCorrection.push_back(std::polar(1.0, slope * j));
          }
          for (int j = dftLength / 2; j < dftLength; ++j)
          {
            slopeCorrection.push_back(
                std::polar(1.0, slope * (static_cast<double>(j) - dftLength)));
          }
          Multiply<std::complex<double>>(subcarrierList[i], slopeCorrection);
        }
      }

      double TimingCorrector::GetAveragePhaseSlope() const { return m_slopeOfSlopes; }

      double GetFreqErrFromDrs(DectFrameConfig &frame, unsigned dataStartSample,
                               unsigned cpBackoff, complex_vec &equalizerTaps,
                               complex_vec &vecData)
      {
        auto numDataSymbols = frame.NumDataSymbols();
        std::vector<double> drsPhases;

        for (unsigned i = 0; i < numDataSymbols; ++i)
        {
          if (frame.isDrsSymbol(i + 1))
          {
            auto symbolStart = dataStartSample + frame.SymbolLength() * i;
            complex_vec symbol(frame.DftLength());

            std::copy(vecData.begin() + symbolStart,
                      vecData.begin() + symbolStart + frame.DftLength(),
                      symbol.begin());

            std::rotate(symbol.begin(), symbol.begin() + cpBackoff, symbol.end());

            auto dataSubcarriers = FFT(symbol, 2);

            Multiply<std::complex<double>>(dataSubcarriers, equalizerTaps);

            auto drsSymbols = frame.GetDrsSubcarriers(i + 1, dataSubcarriers);

            double drsSymbolPhaseErr = 0.0;
            unsigned numSymbols = 0;
            std::vector<double> phases;
            DEBUG_FREQ_ERR std::cout << " >>>>>>>>>>>> sc phase err symbol " << i + 1
                                     << " <<<<<<<<<<<<<" << std::endl;
            for (int j = 0; j < drsSymbols.size(); ++j)
            {
              auto phaseDiff = std::arg(frame.DrsRef(i + 1, j) / drsSymbols[j]);
              phases.push_back(phaseDiff);
              if (!std::isnan(phaseDiff))
              {
                drsSymbolPhaseErr += phaseDiff;
                ++numSymbols;
              }
              DEBUG_FREQ_ERR std::cout
                  << "sc phase err = "
                  << std::arg(frame.DrsRef(i + 1, j) / drsSymbols[j]) * 180.0 / M_PI
                  << std::endl;
            }
            if (i == 0)
            {
              DEBUG_FREQ_ERR DumpDebug("sc phase error", "sc phase err", "tag",
                                       phases);
            }
            auto avgPhase = drsSymbolPhaseErr / numSymbols;
            if (!std::isnan(avgPhase))
              drsPhases.push_back(avgPhase);
          }
        }

        std::vector<double> xval(drsPhases.size());
        for (int sym = 0; sym < drsPhases.size(); ++sym)
        {
          xval[sym] = sym * 5;
        }
        double slope, intercept;
        // TODO(lzakrajs) replace with non VSA function
        for (int i = 0; i < drsPhases.size(); ++i)
        {
          DEBUG_FREQ_ERR std::cout << "drs[" << i << "] x :" << xval[i]
                                   << " phase : " << drsPhases[i] * 180.0 / M_PI
                                   << std::endl;
        }
        Least_squares_fit(drsPhases, xval, slope, intercept);
        DEBUG_FREQ_ERR std::cout << "Slope = " << slope * 180.0 / M_PI
                                 << " slope per symbol = "
                                 << slope / static_cast<double>(frame.SymbolLength()) * 180.0 /
                                        M_PI
                                 << std::endl;
        return slope / static_cast<double>(frame.SymbolLength());
      }

      double GetFreqErrFromDrs(const DectFrameConfig &frame,
                               const std::vector<complex_vec> &subcarrierList)
      {
        auto numDataSymbols = frame.NumDataSymbols();
        std::vector<double> drsPhases;
        bool correctedCarrier = false;
        double carrierPhase(0.0);

        for (unsigned i = 0; i < numDataSymbols; ++i)
        {
          if (frame.isDrsSymbol(i + 1))
          {
            auto drsSymbols = frame.GetDrsSubcarriers(i + 1, subcarrierList[i]);

            if (!correctedCarrier)
            {
              std::vector<double> drsPhases;
              std::vector<double> unwrapedDrs(drsSymbols.size());

              for (int j = 0; j < drsSymbols.size(); ++j)
              {
                drsPhases.push_back(std::arg(frame.DrsRef(i + 1, j) * drsSymbols[j]));
              }
              PhaseUnwrapRad(drsPhases, M_PI, unwrapedDrs);

              carrierPhase =
                  std::accumulate(unwrapedDrs.begin(), unwrapedDrs.end(), 0.0);
              carrierPhase /= drsSymbols.size();
              correctedCarrier = true;
            }
            CarrierRotation(drsSymbols, -carrierPhase);

            double drsSymbolPhaseErr = 0.0;
            unsigned numSymbols = 0;
            std::vector<double> phases;
            DEBUG_FREQ_ERR std::cout << " >>>>>>>>>>>> sc phase err symbol " << i + 1
                                     << " <<<<<<<<<<<<<" << std::endl;
            for (int j = 0; j < drsSymbols.size(); ++j)
            {
              auto phaseDiff = std::arg(frame.DrsRef(i + 1, j) *
                                        std::conj(drsSymbols[j]) /**drsSymbols[j])*/);
              phases.push_back(phaseDiff);
              if (!std::isnan(phaseDiff))
              {
                drsSymbolPhaseErr += phaseDiff;
                ++numSymbols;
              }
              DEBUG_FREQ_ERR std::cout
                  << "sc phase err = "
                  << std::arg(/*frame.DrsRef(i+1, j)/*/ drsSymbols[j] *
                              drsSymbols[j]) /
                         2 * 180.0 / M_PI
                  << std::endl;
            }
            if (i == 0)
            {
              DEBUG_FREQ_ERR DumpDebug("sc phase error", "sc phase err", "tag",
                                       phases);
            }
            auto avgPhase = drsSymbolPhaseErr / numSymbols;
            if (!std::isnan(avgPhase))
              drsPhases.push_back(avgPhase);
          }
        }

        std::vector<double> xval(drsPhases.size());
        for (int sym = 0; sym < drsPhases.size(); ++sym)
        {
          xval[sym] = sym * 5;
        }
        double slope, intercept;
        // TODO(lzakrajs) replace with non VSA function
        DEBUG_FREQ_ERR
        {
          for (int i = 0; i < drsPhases.size(); ++i)
          {
            std::cout << "drs[" << i << "] x :" << xval[i]
                      << " phase : " << drsPhases[i] * 180.0 / M_PI << std::endl;
          }
          // VSAPlotter::PLOT.BasicXY("Drs to Drs Phase Slope" , "Avg Phase Radians
          // per symbol", "tag", MakeUnison(xval), MakeUnison(drsPhases));
        }
        Least_squares_fit(drsPhases, xval, slope, intercept);
        DEBUG_FREQ_ERR std::cout << "Slope = " << slope * 180.0 / M_PI
                                 << " slope per symbol = "
                                 << slope / static_cast<double>(frame.SymbolLength()) * 180.0 /
                                        M_PI
                                 << std::endl;
        return slope / static_cast<double>(frame.SymbolLength());
      }

      complex_vec GenerateIdealReference(const unsigned symbol,
                                         const complex_vec &dataSubcarriers,
                                         const DectFrameConfig &frame,
                                         const ModType &mcs)
      {
        complex_vec idealData(frame.DftLength());
        bool isDrs = frame.isDrsSymbol(symbol);
        bool isPcc = frame.isPccSymbol(symbol);

        Detector drsDetector(ModType::MOD_BPSK);
        Detector pccDetector(ModType::MOD_QPSK);

        std::vector<int> scIndices;
        auto dftMap = SubCarrToDftIndexMap(frame.DftLength());
        auto scMap = DftToSubCarrIndexMap(frame.DftLength());

        if (isDrs)
        {
          auto drsIndices = frame.GetDrsScIndices(symbol);
          unsigned index = 0;

          for (int i = drsIndices.size() - frame.OccupiedSubcarriers() / 2;
               i < drsIndices.size(); ++i)
          {
            if (drsIndices[i] == 1)
            {
              // std::cout << "Found drs at index " << i << std::endl;;
              idealData[i] = drsDetector.detect(dataSubcarriers[i]);
              index++;
            }
          }
          for (int i = 1; i < frame.OccupiedSubcarriers() / 2 + 1; ++i)
          {
            if (drsIndices[i] == 1)
            {
              // std::cout << "Found drs at index " << i << std::endl;
              idealData[i] = drsDetector.detect(dataSubcarriers[i]);
              // std::cout << "ideal drs symbol = " << idealData[i].real() << ", "
              // <<idealData[i].imag() << std::endl;
              index++;
            }
          }
        }

        if (isPcc)
        {
          auto pccIndices = frame.GetPccScIndices(symbol);

          for (int i = 0; i < frame.DftLength(); ++i)
          {
            if (pccIndices[i] == 1)
            {
              idealData[i] = pccDetector.detect(dataSubcarriers[i]);
              // std::cout << "Pcc index = " << i << std::endl;
            }
          }
        }

        auto data = frame.GetDataSubcarriers(symbol, dataSubcarriers, scIndices);

        Detector dataDetector(mcs);
        for (int i = 0; i < data.size(); ++i)
        {
          idealData[dftMap.at(scIndices[i])] = dataDetector.detect(data[i]);
        }

        return idealData;
      }

      complex_vec GenerateEqualizer(const unsigned symbol,
                                    const complex_vec &dataSubcarriers,
                                    const DectFrameConfig &frame, const ModType &mcs,
                                    complex_vec &equalizerTaps)
      {
        complex_vec equalizedData = dataSubcarriers;
        Multiply<std::complex<double>>(equalizedData, equalizerTaps);
        // std::cout << "Ref Generate Symbol " << symbol<< std::endl;
        auto idealData = GenerateIdealReference(symbol, equalizedData, frame, mcs);

        // for occupied subcarriers only
        // compute equalizer
        auto k_Occ = IndexToSubCarrMap(frame.OccupiedSubcarriers());
        auto dftMap = SubCarrToDftIndexMap(frame.DftLength());

        complex_vec updatedEqualizer(frame.DftLength());
        for (int i = 0; i < frame.OccupiedSubcarriers(); ++i)
        {
          unsigned dftIndex = dftMap[k_Occ[i]];
          updatedEqualizer[dftIndex] =
              idealData[dftIndex] / dataSubcarriers[dftIndex];
        }

        return updatedEqualizer;
      }

    complex_vec GenerateEqualizer(const complex_vec &subcarriers,
                                const std::vector<unsigned> hasData,
                                const ModType &mcs,
                                complex_vec &equalizerTaps)
    {
        complex_vec equalizedData = subcarriers;
        Multiply<std::complex<double>>(equalizedData, equalizerTaps);

        Detector detector(mcs);

        complex_vec updatedEqualizer(subcarriers.size());
        for (int i = 0; i < subcarriers.size(); ++i)
        {
            if(hasData[i])
            {
                auto idealData = detector.detect(equalizedData[i]);
                updatedEqualizer[i] = idealData / subcarriers[i];
            }
            
        }

        return updatedEqualizer;
    }

      complex_vec GenerateEqualizer(const unsigned symbol,
                                    const complex_vec &dataSubcarriers,
                                    const DectFrameConfig &frame,
                                    const ModType &mcs)
      {
        auto idealData = GenerateIdealReference(symbol, dataSubcarriers, frame, mcs);

        // for occupied subcarriers only
        // compute equalizer
        auto k_Occ = IndexToSubCarrMap(frame.OccupiedSubcarriers());
        auto dftMap = SubCarrToDftIndexMap(frame.DftLength());

        complex_vec updatedEqualizer(frame.DftLength());
        for (int i = 0; i < frame.OccupiedSubcarriers(); ++i)
        {
          unsigned dftIndex = dftMap[k_Occ[i]];
          // std::cout << "DFT index = "<< dftIndex << std::endl;
          updatedEqualizer[dftIndex] =
              idealData[dftIndex] / dataSubcarriers[dftIndex];
        }

        return updatedEqualizer;
      }

    void UpdateEqualizerDrs(const DectFrameConfig &frame, const ModType &mcs, complex_vec &equalizer, std::vector<complex_vec> &data)
    {
        std::vector<complex_vec> allEqualizers;
        allEqualizers.reserve(frame.NumSymbols());
        unsigned equalizerStop = frame.NumDataSymbols();

        for (unsigned i = 0; i < equalizerStop; ++i)
        {
            if(frame.isDrsSymbol(i+1))
            {
                const auto& drsMap = frame.GetDrsScIndices(i + 1);

                std::vector<unsigned> isDrsSymbol = drsMap;

                auto drsEqualizer = GenerateEqualizer(data[i], isDrsSymbol, ModType::MOD_BPSK, equalizer);

                DEBUG_EQUALIZER DumpDebug("Channel response", "1/H", "equalizer" + std::string(CONV.IntToString(i)), drsEqualizer);

                fftShift<std::vector<unsigned>>(isDrsSymbol);
                fftShift<complex_vec>(drsEqualizer);
                
                uint64_t startSc = (frame.DftLength() - frame.OccupiedSubcarriers()) / 2;

                // need to include the dc bin in the count
                InterpolateEqualizerSubcarriers(startSc, frame.OccupiedSubcarriers()+1, isDrsSymbol, drsEqualizer);
                fftShift<complex_vec>(drsEqualizer);

                DEBUG_EQUALIZER DumpDebug("Channel response", "1/H", "interp equalizer" + std::string(CONV.IntToString(i)), drsEqualizer);
                
                allEqualizers.push_back(std::move(drsEqualizer));
            }
            
        }

        complex_vec averageEqualizer(frame.DftLength());
        for (int i = 0; i < allEqualizers.size(); ++i)
        {
            for (int j = frame.DftLength() - frame.OccupiedSubcarriers() / 2; j < frame.DftLength(); ++j)
            {
                averageEqualizer[j] += allEqualizers[i][j];
            }
            for (int j = 1; j < frame.OccupiedSubcarriers() / 2 + 1; ++j)
            {
                averageEqualizer[j] += allEqualizers[i][j];
            }
        }
        complex_vec avgScale(frame.DftLength(), std::polar(static_cast<double>(allEqualizers.size()), 0.0));
        Divide<std::complex<double>>(averageEqualizer, avgScale);
        DEBUG_EQUALIZER DumpDebug("Channel response", "1/H", "average", averageEqualizer);

        equalizer = averageEqualizer;
    }

    void UpdateEqualizerAllData(const DectFrameConfig &frame, const ModType &mcs, complex_vec &equalizer, std::vector<complex_vec> &data)
    {

        std::vector<complex_vec> allEqualizers;
        allEqualizers.reserve(frame.NumSymbols());
        unsigned equalizerStop = frame.NumDataSymbols();

        for (unsigned i = 0; i < equalizerStop; ++i)
        {

            allEqualizers.push_back(GenerateEqualizer(i + 1, data[i], frame, mcs, equalizer));

            DEBUG_EQUALIZER DumpDebug("Channel response", "1/H", "equalizer" + std::string(CONV.IntToString(i)), 
                                            GenerateEqualizer(i+1, data[i], frame, mcs, equalizer));
            
        }

        complex_vec averageEqualizer(frame.DftLength());
        for (int i = 0; i < allEqualizers.size(); ++i)
        {
            for (int j = frame.DftLength() - frame.OccupiedSubcarriers() / 2; j < frame.DftLength(); ++j)
            {
                averageEqualizer[j] += allEqualizers[i][j];
            }
            for (int j = 1; j < frame.OccupiedSubcarriers() / 2 + 1; ++j)
            {
                averageEqualizer[j] += allEqualizers[i][j];
            }
        }
        complex_vec avgScale(frame.DftLength(), std::polar(static_cast<double>(allEqualizers.size()), 0.0));
        Divide<std::complex<double>>(averageEqualizer, avgScale);
        DEBUG_EQUALIZER DumpDebug("Channel response", "1/H", "average", averageEqualizer);

        equalizer = averageEqualizer;
        
    }

    void UpdateEqualizer(const DectFrameConfig &frame, const EqualizerTraining &type, const ModType &mcs, complex_vec &equalizer, std::vector<complex_vec> &data)
    {
        if(type == EqualizerTraining::ALL_SYMBOLS)
        {
            UpdateEqualizerAllData(frame, mcs, equalizer, data);
        }
        if(type == EqualizerTraining::STF_AND_DRS)
        {
            UpdateEqualizerDrs(frame, mcs, equalizer, data);
        }
    }

      std::vector<complex_vec> GenerateSubcarriers(const unsigned numSymbols,
                                                   const unsigned startSample,
                                                   const unsigned dftLength,
                                                   const unsigned sampleLength,
                                                   const unsigned symbolOffset,
                                                   const_complex_span inputData)
      {
        std::vector<complex_vec> outputData;
        outputData.reserve(numSymbols);

        for (unsigned i = 0; i < numSymbols; ++i)
        {
          auto symbolStart = startSample + sampleLength * i;
          complex_vec symbol(dftLength);

          std::rotate_copy(inputData.begin() + symbolStart,
                           inputData.begin() + symbolStart + symbolOffset,
                           inputData.begin() + symbolStart + dftLength,
                           symbol.begin());

          auto dataSubcarriers = FFT(symbol, 2);
          outputData.push_back(dataSubcarriers);
        }

        return outputData;
      }

      std::pair<unsigned, bool> SlotDetector(const_complex_span dataIn,
                                             unsigned searchStart,
                                             unsigned prefixLength,
                                             unsigned symbolLength,
                                             unsigned symPerSlot)
      {
        unsigned numSlots(0);
        if (searchStart + prefixLength > dataIn.size())
        {
          return std::make_pair(0, 1);
        }
        unsigned sliceLength = symbolLength / 4;
        int numPotentialDataSymbols =
            (dataIn.size() - searchStart - prefixLength) / sliceLength;

        if (numPotentialDataSymbols < 1)
        {
          return std::make_pair(0, 1);
        }

        // loop from end of prefix to numPotentialDatasymbols in chunks
        // of sliceLength. If average power of current symbol drops 10dB
        // call stop and calculate number of slots
        auto dataStart = searchStart + prefixLength;
        auto previousPower = std::accumulate(
            dataIn.begin() + dataStart, dataIn.begin() + dataStart + sliceLength, 0.0,
            [](double sum, const std::complex<double> &in)
            {
              return std::abs(in) + sum;
            });

        previousPower = previousPower / sliceLength;
        unsigned numSymbols = 1;

        for (int i = 1; i < numPotentialDataSymbols; ++i)
        {
          auto power =
              std::accumulate(dataIn.begin() + dataStart + i * sliceLength,
                              dataIn.begin() + dataStart + (i + 1) * sliceLength, 0.0,
                              [](double sum, const std::complex<double> &in)
                              {
                                return std::abs(in) + sum;
                              });
          power = power / sliceLength;

          if (power < 0.1 * previousPower)
          {
            break;
          }

          previousPower = power;
          ++numSymbols;
        }

        numSlots = (numSymbols / 4 + 2) / symPerSlot;

        return std::make_pair(numSlots, 0);
      }

      void Demodulator::CopyConstellation(complex_span &constellationOut)
      {
        if (constellationOut.size() < m_constellation.size())
        {
          std::cout << "Error::not enough memory allocated for constellation"
                    << std::endl;
        }

        std::copy(m_constellation.begin(), m_constellation.end(),
                  constellationOut.begin());
      }

      void Demodulator::CopyDrsConstellation(complex_span &constellationOut)
      {
        if (constellationOut.size() < m_drsConstellation.size())
        {
          std::cout << "Error::not enough memory allocated for constellation" << std::endl;
        }

        std::copy(m_drsConstellation.begin(), m_drsConstellation.end(), constellationOut.begin());
      }

      void Demodulator::CopyConstellation(tcb::span<double> &constellationOut)
      {
        if (constellationOut.size() < m_constellation.size() * 2)
        {
          std::cout << "Error::not enough memory allocated for constellation"
                    << std::endl;
        }

        std::memcpy(&constellationOut[0], &m_constellation[0],
                    constellationOut.size() * sizeof(double));
      }

      void Demodulator::CopyDrsConstellation(tcb::span<double> &constellationOut)
      {
        if (constellationOut.size() < m_drsConstellation.size() * 2)
        {
          std::cout << "Error::not enough memory allocated for constellation" << std::endl;
        }

        std::memcpy(&constellationOut[0], &m_drsConstellation[0], constellationOut.size() * sizeof(double));
      }

void saveRealDoubleArray(std::string filenamel, std::vector<double> &arrayToSave){
    FILE* thelfile = fopen (filenamel.c_str(), "w");
    if(!thelfile) {
        fprintf ( stderr, "ERROR! Unable To Open File \n");
        return;
    }
    for(size_t i = 0; i<arrayToSave.size(); i++)
    {
        fprintf(thelfile, "%f \n", arrayToSave[i] );
    }
    fclose(thelfile);
}
void saveComplexDoubleArray(std::string filenamel, const std::vector< std::complex<double> > &arrayToSave){
    FILE* thelfile = fopen (filenamel.c_str(), "w");
    if(!thelfile) {
        fprintf ( stderr, "ERROR! Unable To Open File \n");
        return;
    }
    for(size_t i = 0; i<arrayToSave.size(); i++)
    {
        fprintf(thelfile, "%f	%f \n",std::real(arrayToSave[i]), std::imag(arrayToSave[i]) );
    }
    fclose(thelfile);
}
void saveComplexDoubleArray(std::string filenamel, complex_span &arrayToSave){
    FILE* thelfile = fopen (filenamel.c_str(), "w");
    if(!thelfile) {
        fprintf ( stderr, "ERROR! Unable To Open File \n");
        return;
    }
    for(size_t i = 0; i<arrayToSave.size(); i++)
    {
        fprintf(thelfile, "%f	%f \n",std::real(arrayToSave[i]), std::imag(arrayToSave[i]) );
    }
    fclose(thelfile);
}

void Demodulator::detectBurstStart(const_complex_span &inputData)
{
    //Look for an edge!
    unsigned inArraySize = inputData.size()+inputData.size();
    unsigned szReal = inputData.size();
    double symbolPeriodSeconds = (m_subCarrScaleFactor == 1) ? ((14.0/9.0)*(41.667e-6)) : 2*(20.833e-6);
    double sampleInterval = 1.0/m_sampleRate;
    int OSR = (int)round(symbolPeriodSeconds/(sampleInterval));
    int windowWidth = OSR ;
    double preWindowValue = 0.0;
    double postWindowValue = 0.0;

    if(m_fourierScaleFactor - 1 >= sc_spacing.size() || m_fourierScaleFactor - 1 >= dft_length.size()){
      DEBUGFLAG std::cout << "DECT Demod::ERROR Array out of bounds! Aborting. Checked [detectBurstStart()]"<< std::endl;
      return;
    }

    double baseSampleRate = sc_spacing[m_fourierScaleFactor - 1] * dft_length[m_fourierScaleFactor - 1];
    double analysisFs =  baseSampleRate;
    double deciRatio = floor(m_sampleRate/analysisFs);
    unsigned decimate;
    if(deciRatio < 1)
        decimate = 1;
    else
        decimate = (unsigned) deciRatio;
    DEBUG_BURST_DETECT printf("windowWidth %i baseSampleRate %f deciRatio %f m_sampleRate %f OSR %i ", windowWidth, baseSampleRate, deciRatio, m_sampleRate, OSR);
    
    unsigned szDeciReal = szReal/decimate;
    if(inputData.size() < szDeciReal*decimate)
        szDeciReal--;
    windowWidth /=decimate;
    int windowWidthHalf = windowWidth/2;
    DEBUG_BURST_DETECT printf(" szDeciReal %u new windowWidth %i \n", szDeciReal, windowWidth);
    double threshold = 15.0;
    double thresholdNeg = -15.0;
    bool burstStartOk = false;
    bool burstStopOk = false;
    double deltaLog;
    std::vector<int> startIndices;
    std::vector<int> stopIndices;

    std::vector<double> envelope(szDeciReal, 0.0);
    std::vector<double> prewindow(szDeciReal), postwindow(szDeciReal), diffwindow(szDeciReal);
    std::vector<double> thresholdval;
    std::vector<double> thresholdvalNeg;
    std::vector<double> thresholdvalPos;

    std::vector<double> envelopeDebug;
    DEBUG_BURST_DETECT envelopeDebug.resize(inputData.size(), 0.0);

    int i = 0;
    int j = 0;
    int k = 0;
    int startIdx = 0;
    double peppos = 0.0;
    double pepneg = 0.0;
    bool diffCrossing = false; //detects burst rising edge
    
    for(std::vector<double>::iterator it = envelope.begin(); it!=envelope.end(); ++it){
        if(k>=inputData.size()){
          DEBUGFLAG std::cout << "DECT Demod::ERROR Array out of bounds! Aborting. Checked [inputData.size()]"<< std::endl;
          return;
        }
        *(it) = std::norm(inputData[k]);
        
        DEBUG_BURST_DETECT{
          if(k<envelopeDebug.size()){
            envelopeDebug[k] = *(it);
          }
        }

        if(i>=(windowWidth+windowWidth)){
            if(j ==0  )                                                                                                 
            {
                preWindowValue = std::accumulate(it-windowWidth-windowWidth, it-windowWidth, 0.0) ;
                postWindowValue = std::accumulate(it-windowWidth, it, 0.0);
            } else
            {
                preWindowValue+=(*(it-windowWidth-1));
                postWindowValue+=(*(it-1));
            }

            if(j >= diffwindow.size() || j >= prewindow.size() || j >= postwindow.size()){
              DEBUGFLAG std::cout << "DECT Demod::ERROR Array out of bounds! Aborting. Checked [diffwindow.size()]"<< std::endl;
              return;
            }

            diffwindow[j] = postWindowValue-preWindowValue;
            prewindow[j] = preWindowValue;
            postwindow[j] = postWindowValue;

            //detects burst rising edge (diff crossing) for any burst in the time domain capture
            if(!diffCrossing && (diffwindow[j] > prewindow[j]))
              diffCrossing = true;

            if( fabs(diffwindow[j])> peppos)
            {
                if(diffwindow[j]<0)
                {
                    peppos = -diffwindow[j] ;// preWindowValue;
                    pepneg = diffwindow[j];

                } else
                {
                    peppos = diffwindow[j] ;// preWindowValue;
                    pepneg = -diffwindow[j];
                }
            }

            postWindowValue-=(*(it-windowWidth));
            preWindowValue-=(*(it-windowWidth-windowWidth));
            j++;
        }
        i++;
        k+=decimate;
    }
    DEBUG_BURST_DETECT saveRealDoubleArray("/tmp/dect_envelope.txt", envelopeDebug);

    i = 0;
    j=0;
    threshold = peppos*0.75;
    thresholdNeg = pepneg*0.75;
    double accumulate = 0;
    double sumPower = 0.0;

    m_burstStartIdx = 0;
    if(diffCrossing){
      for(std::vector<double>::iterator it = envelope.begin(); it!=envelope.end(); ++it)
      {
          if(i>=(windowWidth+windowWidth))
          {

            if(j >= prewindow.size() ||  j>= postwindow.size() || j>= diffwindow.size()){
              DEBUGFLAG std::cout << "DECT Demod::ERROR Array out of bounds! Aborting. Checked [postwindow.size()]"<< std::endl;
              return;
            }
              preWindowValue = prewindow[j];
              postWindowValue = postwindow[j];
              deltaLog = diffwindow[j];

              thresholdval.push_back((threshold));

              if(deltaLog < thresholdNeg)
              {
                  thresholdvalNeg.push_back(-0.25);
                  thresholdvalPos.push_back(0);

              } else{
                  thresholdvalNeg.push_back(0);
                  thresholdvalPos.push_back(-0.25);
              }

              //Burst Start
              if(deltaLog > threshold && !burstStopOk && !burstStartOk  )
              {
                  accumulate = 0;
                  for(int x = thresholdvalNeg.size()-1,  y = 0; y<16 && x>0; y++, x--){

                      if(x >= thresholdvalNeg.size()){
                        DEBUGFLAG std::cout << "DECT Demod::ERROR Array out of bounds! Aborting. Checked [thresholdvalNeg.size()]"<< std::endl;
                        return;
                      }

                      accumulate+=thresholdvalNeg[x];
                  }                
                  if(accumulate == 0.0)
                  {
                      burstStartOk = true;

                      startIdx = j+windowWidth + windowWidthHalf;
                      //Compute envelope power going forward from startIdx and for a period of one half the window width
                      sumPower = 0.0;
                      for(int j = startIdx; j>startIdx-windowWidthHalf; j--)
                      {
                        if(j>= envelope.size()){
                          DEBUGFLAG std::cout << "DECT Demod::ERROR Array out of bounds! Aborting. Checked [envelope.size()]"<< std::endl;
                          return;
                        }
                          sumPower+=envelope[j];
                      }
                      sumPower/=windowWidthHalf;

                      //Now see where the power drops 6dB from the above calculated envelope power
                      for(int j = startIdx; j>startIdx-(windowWidth+windowWidth); j--)
                      {
                        if(j>= envelope.size()){
                          DEBUGFLAG std::cout << "DECT Demod::ERROR Array out of bounds! Aborting. Checked [envelope.size()]"<< std::endl;
                          return;
                        }
                          if(envelope[j]<(sumPower/8))     //search back for the point where the power drops 6dB. This is the burst start point
                          {
                              startIdx = j;                              
                              break;
                          }
                      }
                      threshold = pepneg*0.75;
                  }
              }
              
              if(burstStartOk)
                  break;
              j++;
          }
          if(burstStartOk)
                  break;
          i++;
      }
    } // if diffCrossing
    
    if(burstStartOk)
      m_burstStartIdx=startIdx*decimate;

    DEBUG_SYNC printf("m_burstStartIdx %i burstStartOk %i decimate %u diffCrossing %i \n", m_burstStartIdx, burstStartOk, decimate, diffCrossing);

    DEBUG_BURST_DETECT saveRealDoubleArray("/tmp/dect_thresholdval.txt", thresholdval);
    DEBUG_BURST_DETECT saveRealDoubleArray("/tmp/dect_thresholdvalNeg.txt", thresholdvalNeg);
    DEBUG_BURST_DETECT saveRealDoubleArray("/tmp/dect_thresholdvalPos.txt", thresholdvalPos);
    DEBUG_BURST_DETECT saveRealDoubleArray("/tmp/dect_prewindow.txt", prewindow);
    DEBUG_BURST_DETECT saveRealDoubleArray("/tmp/dect_postwindow.txt", postwindow);
    DEBUG_BURST_DETECT saveRealDoubleArray("/tmp/dect_diffwindow.txt", diffwindow);
}

      Dect_DEMOD_ERRORS Demodulator::Demodulate(const_complex_span vecData)
      {
        Timer timer;
        timer.StartTime();

        m_rawInputDataSize = vecData.size();
        
        if(m_stfCoverSequence){
          //Detect burst
          detectBurstStart(vecData);
          timer.GetTimer("Burst detection");
        }

        auto y_beta_1 = y_beta_new;

        if ((m_debug & int(2)))
        {
          y_beta_1 = y_beta_old;
        } // This is only for nordic evaluation

        std::unique_ptr<std::complex<double>[]> data_ptr(new std::complex<double>[vecData.size()]());
        complex_span data(data_ptr.get(), vecData.size());
        std::copy(vecData.begin(), vecData.end(), data.begin());
        timer.GetTimer("Local measurement data copy");

        if(m_fourierScaleFactor - 1 >= sc_spacing.size() ||
           m_fourierScaleFactor - 1 >= dft_length.size() ||
           m_fourierScaleFactor - 1 >= cp_length.size() || 
           m_fourierScaleFactor - 1 >= sc_occupied.size() ){
            DEBUGFLAG std::cout << "DECT Demod::ERROR Array out of bounds! Aborting. Checked [sc_spacing.size()]"<< std::endl;
            return DEMOD_OK;
           }
        
        double baseSampleRate = sc_spacing[m_fourierScaleFactor - 1] * dft_length[m_fourierScaleFactor - 1];
        double rateMultiplier = m_sampleRate / baseSampleRate;
        unsigned dftLength = dft_length[m_fourierScaleFactor - 1] * rateMultiplier;
        unsigned cpLength = cp_length[m_fourierScaleFactor - 1] * rateMultiplier;

        auto occupiedSubCarr = sc_occupied[m_fourierScaleFactor - 1];
        auto numSymbols = occupiedSubCarr / 4;
        DEBUGFLAG printf("baseSampleRate %f rateMultiplier %f dftLength %i cpLength %i \n", baseSampleRate, rateMultiplier, (int)dftLength, (int)cpLength);
        
        // build the ideal stf symbols, then map them
        // to the correct fft bins.
        auto stf = BuildTrainingSignal(m_fourierScaleFactor, numSymbols, m_numAntenna, y_beta_1);
        auto stfMap = BuildTrainingSignalMapping(m_fourierScaleFactor, dftLength);
        complex_vec stfSubcarriers(dftLength);
        for (int i = 0; i < stf.size(); ++i)
        {
          if(i>= stfMap.size() || i>= stf.size()){
            DEBUGFLAG std::cout << "DECT Demod::ERROR Array out of bounds! Aborting. Checked [stfMap.size()]"<< std::endl;
            return DEMOD_OK;
          }
          if(stfMap[i] >= stfSubcarriers.size()){
            DEBUGFLAG std::cout << "DECT Demod::ERROR Array out of bounds! Aborting. Checked [stfSubcarriers.size()]"<< std::endl;
            return DEMOD_OK;
          }

          stfSubcarriers[stfMap[i]] = stf[i];
        }

        // scale ideal stf and apply the cyclic prefix
        // according to DECT standard
        auto scaleFactor = 1.0 / sqrt(static_cast<double>(occupiedSubCarr) / 4);
        auto prefixLength = (m_subCarrScaleFactor == 1)
                                ? ((stfSubcarriers.size() * 3) / 4)
                                : ((stfSubcarriers.size() * 5) / 4);

        DEBUGFLAG std::cout << "Prefix Size = " << cpLength << std::endl;
        DEBUGFLAG std::cout << "Scale Factor = " << scaleFactor << std::endl;

        auto stfSymbol = AddCyclicPrefix(prefixLength, OfdmSymbol(stfSubcarriers, Domain::freq, scaleFactor));
        auto stfSamples = stfSymbol.samples();
        DEBUGFLAG printf("stf.size() %u stfMap.size() %lu stfSubcarriers.size() %lu prefixLength %lu stfSymbol.size() %lu \n", cpLength, stfMap.size(), stfSubcarriers.size(), prefixLength, stfSymbol.size());

        timer.GetTimer("Build Ideal STF");

        unsigned numRepeats = (m_subCarrScaleFactor == 1) ? 7 : 9;
        unsigned repeatLength = stfSamples.size() / numRepeats;
        DEBUGFLAG printf("numRepeats %u repeatLength %u \n", numRepeats, repeatLength);
        unsigned syncSize = data.size();
        if (!m_freeRun)
        {
          // this will cover stf + length of a guard symbol
          // any more than that and we would probably wind capture around
          unsigned numSyncSymbols = (m_subCarrScaleFactor == 1) ? 2 : 3;
          syncSize = numSyncSymbols * (dftLength + cpLength);
        }

        int peakSampleLocation = 0;
        bool foundPacket = false;

        //Applying cover sequence to ideal STF
        if(m_stfCoverSequence){
          DEBUGFLAG saveComplexDoubleArray("/tmp/stfSymbolBEFORE.txt", stfSamples);
          auto stfSamplesCoverageSequence = stfSamples;
          std::vector<double> coverSequence = {1, -1, 1, 1, -1, -1, -1}; // m_subCarrScaleFactor == {1}
          if(m_subCarrScaleFactor != 1)
              coverSequence = { 1, -1, 1, 1, -1, -1, -1, -1, -1 }; // m_subCarrScaleFactor == {2, 4, 8}
          if(coverSequence.size() != numRepeats){
              DEBUGFLAG std::cout << "DECT Demod::Error DECT packet search sequence unknown! Aborting."<< std::endl;
              return DEMOD_OK;
          }
          int tempIndex = 0;
          for(int i=0; i<numRepeats; i++){
              for(int j=0; j<repeatLength; j++){
                  if(tempIndex >= stfSymbol.size()){
                      DEBUGFLAG std::cout << "DECT Demod::Error Not enough samples in STF cover sequence! Aborting."<< std::endl;
                      return DEMOD_OK;
                  }

                  if(tempIndex >= stfSamplesCoverageSequence.size() || i>= coverSequence.size()){
                    DEBUGFLAG std::cout << "DECT Demod::ERROR Array out of bounds! Aborting. Checked [coverSequence.size()]"<< std::endl;
                    return DEMOD_OK;
                  }

                  stfSamplesCoverageSequence[tempIndex] *= coverSequence[i];
                  tempIndex++;
              }
          }
          DEBUGFLAG saveComplexDoubleArray("/tmp/stfSymbolAFTER.txt", stfSamplesCoverageSequence);

        //STF correlation using STF with cover sequence 
        int refStfSize = stfSamplesCoverageSequence.size();
        double refStfSizeDouble = (double)refStfSize;
        std::vector<double> corrArray;
        std::vector<double> corrArrayIndex;
        std::vector<double> corrPAR;
        int peakLoc = 0;
        double maxPeak = 0;
        const double burstDetectionThreshold = 0.6;
        const double burstPARDetectionThresholdHalfUP = 5;
        const double burstPARDetectionThresholdHalfDOWN = 4;
        const double burstDetectionThresholdHalf = burstDetectionThreshold/2;
        bool localSearch = false;
        double windowMaxPeak = 0;
        int windowMaxPeakLoc = 0;
        int corrIndex = 0;
        if(syncSize - m_burstStartIdx < refStfSize){
            DEBUGFLAG std::cout
                << "DECT Demod::Error Detected burst not long enough for correlation."
                << std::endl;
            return DEMOD_OK;
        }
        for (size_t i = m_burstStartIdx; i < syncSize; ++i){
            std::complex<double> avgCorr;
            std::complex<double> avgVar;

            for (size_t j = 0; j < refStfSize; ++j){
              if(i+j >= vecData.size() || j>= stfSamplesCoverageSequence.size()){
                break;
              }
                auto corr = vecData[i + j] * std::conj(stfSamplesCoverageSequence[j]);
                auto var = vecData[i + j] * std::conj(vecData[i + j]);
                avgCorr += corr;
                avgVar += var;
            }

            avgCorr /= repeatLength;
            avgVar /= repeatLength;

            auto sigMarker = std::abs(avgCorr / avgVar);
            corrArray.push_back(sigMarker);
            corrArrayIndex.push_back(i);
            corrIndex++;

            if(sigMarker > maxPeak){
                maxPeak = sigMarker;
                peakLoc = i;
            }

            //Compute correlation for at least STF length samples
            //  After these samples, keep track of Peak to average ratio between max peak and running average
            //Keep track of max peak loc
            //Keep track of running average
            //Stop when peak to average ratio is above 4 or 5
            if(corrArray.size() >= refStfSize &&  corrArray.size() < m_rawInputDataSize - m_burstStartIdx - refStfSize){
              double windowAverage = 0;
              double tempPar = 0;
              windowMaxPeak = 0;
              windowMaxPeakLoc = 0;
              for(int k=0; k<refStfSize; k++){
                windowAverage += corrArray[corrIndex -k -1];

                if(corrIndex -k -1 >= corrArray.size() || corrIndex -k -1 >= corrArrayIndex.size()){
                  DEBUGFLAG std::cout << "DECT Demod::ERROR Array out of bounds! Aborting. Checked [corrArray.size()]"<< std::endl;
                  return DEMOD_OK;
                }

                if(corrArray[corrIndex -k -1] > windowMaxPeak ){
                  windowMaxPeak = corrArray[corrIndex -k -1];
                  windowMaxPeakLoc = corrArrayIndex[corrIndex -k -1];
                }
              }
              windowAverage/=refStfSizeDouble;
              tempPar = windowAverage > 0 ? windowMaxPeak/windowAverage : 0;
              DEBUG_SYNC corrPAR.push_back(tempPar);
              
              //search stop condition... 
              if(windowMaxPeak >  maxPeak){
                maxPeak = windowMaxPeak;
                peakLoc = windowMaxPeakLoc;
              }

              if(localSearch && (tempPar < burstPARDetectionThresholdHalfDOWN) ){
                foundPacket = true;
                break; // we can leave with maxPeak found while in localSearch mode
              }
              // start tracking when it crosses threshold...
              if(!localSearch && (tempPar > burstPARDetectionThresholdHalfUP)){
                localSearch = true; 
                maxPeak = windowMaxPeak;
                peakLoc = windowMaxPeakLoc;
              }
            }

        
        }//loop over all measurement samples for correlation
        DEBUG_SYNC DumpDebug("Time Correlation (frame start) ", "Array", "tag", corrArray);
        DEBUG_SYNC saveRealDoubleArray("/tmp/corrArray.txt", corrArray);
        DEBUG_SYNC saveRealDoubleArray("/tmp/corrPAR.txt", corrPAR);

        if (!foundPacket)
        {
          DEBUGFLAG std::cout << "DECT Demod::Error DECT packet not found. Aborting"
                              << std::endl;
          return DEMOD_OK;
        }

        peakSampleLocation = peakLoc;

        DEBUG_SYNC printf("m_stfCoverSequence %i peakSampleLocation %i \n", m_stfCoverSequence, peakSampleLocation);

        }else{

        // OLD correlation method (relies on old STF WITHOUT cover sequence... had to be replaced when standard added cover sequence to STF)
        double threshold = 0.85;
        unsigned lengthThreshold = (stfSamples.size() - (repeatLength * 2));
        bool packetStartFlag = false;
        int startOfStf(0);
        int endOfStf(0);
        DEBUGFLAG printf("syncSize %u stfSamples.size() %lu \n", syncSize, stfSamples.size());
        if (syncSize < stfSamples.size())
        {
          DEBUGFLAG std::cout
              << "DECT Demod::Error capture not long enough for correlation"
              << std::endl;
          return DEMOD_OK;
        }

        std::vector<double> corrArray;
        for (int i = repeatLength * 2; i < syncSize; ++i)
        {
          std::complex<double> avgCorr;
          std::complex<double> avgVar;

          for (int j = 0; j < repeatLength; ++j)
          {
            if(i-j >= vecData.size() || i - j - repeatLength>= vecData.size()){
              break;
            }
            auto corr = vecData[i - j] * std::conj(vecData[i - j - repeatLength]);
            auto var = vecData[i - j] * std::conj(vecData[i - j]);
            avgCorr += corr;
            avgVar += var;
          }

          avgCorr /= repeatLength;
          avgVar /= repeatLength;

          auto sigMarker = std::abs(avgCorr / avgVar);
          if (sigMarker > threshold && !packetStartFlag)
          {
            packetStartFlag = true;
            startOfStf = i;
            DEBUG_SYNC printf("packetStartFlag %i startOfStf %i \n", packetStartFlag, startOfStf);
          }

          if (packetStartFlag == true && sigMarker < threshold && !foundPacket)
          {
            if (i - startOfStf > lengthThreshold)
            {
              endOfStf = i;
              foundPacket = true;
              break; // can artifially make longer by commenting out
            }
            else
            {
              packetStartFlag = false;
            }
          }

          DEBUG_SYNC corrArray.push_back(sigMarker);
        }
        DEBUG_SYNC DumpDebug("Time Correlation", "Array", "tag", corrArray);
        DEBUG_SYNC saveRealDoubleArray("/tmp/corrArray.txt", corrArray);
        if (!foundPacket)
        {
          DEBUGFLAG std::cout << "DECT Demod::Error DECT packet not found. Aborting"
                              << std::endl;
          return DEMOD_OK;
        }

        peakSampleLocation = endOfStf - static_cast<int>(stfSamples.size());

        DEBUG_SYNC printf("lengthThreshold %u foundPacket %i endOfStf %i corrArray.size() %lu peakSampleLocation %i \n", lengthThreshold, foundPacket, endOfStf, corrArray.size(), peakSampleLocation);
        DEBUG_SYNC std::cout << "Packet Start found from Time Domain at Sample "
                             << (endOfStf - static_cast<int>(stfSamples.size())) << std::endl;
        }// STF Coverage Sequence Disabled

    if(m_stfCoverSequence){
      //REVERT STF signal cover sequence
      DEBUG_SYNC printf("data.size() %lu \n", data.size());
      DEBUG_SYNC saveComplexDoubleArray("/tmp/dataBEFORE.txt", data);
      // Using indices of STF cover sequence which are -1
      std::vector<double> revertIndices = {1, 4, 5, 6};
      if(m_subCarrScaleFactor != 1) 
          revertIndices = {1, 4, 5, 6, 7, 8};
      int tempIndex = 0;
      for(int i=0; i<revertIndices.size(); i++){

          if(i >= revertIndices.size()){
            DEBUGFLAG std::cout << "DECT Demod::ERROR Array out of bounds! Aborting. Checked [revertIndices.size()]"<< std::endl;
            return DEMOD_OK;
          }

          tempIndex = peakSampleLocation + (revertIndices[i] * repeatLength);
          DEBUG_SYNC printf("tempIndex %i repeatLength %u \n", tempIndex, repeatLength);
          for(int j=0; j<repeatLength; j++){
              if(tempIndex+j >= data.size()){
                DEBUGFLAG std::cout << "DECT Demod::ERROR Array out of bounds! Aborting. Checked [data.size()]"<< std::endl;
                return DEMOD_OK;
              }
          
              data[tempIndex + j] *= -1;
          }
      }
      DEBUG_SYNC saveComplexDoubleArray("/tmp/dataAFTER.txt", data);
    }

        if (peakSampleLocation < 0)
        {
          // time domain correlation is typically few samples ahead
          // of where the sync actually is, so in burst mode
          // if the td correlation peak wraps back around
          // we will assume  this is eroneous and clamp it at 0
          // in free run we will wrap around, maybe we don't need to do here either,
          // tbd
          //            if(m_freeRun)
          //                peakSampleLocation = data.size() - peakSampleLocation;
          //            else
          peakSampleLocation = 0;
        }

        timer.GetTimer("Time Domain Correlation");

        // DEBUG_SYNC DumpDebug("Waveform synced", "iq data", "capture", data);
        DEBUG_SYNC DumpDebug("Waveform synced", "iq data", "stf", stfSamples);

        if (data.size() - peakSampleLocation < stfSamples.size())
        {
            // not enough samples for even the stf
            DEBUG_SYNC std::cout << "DECT Demod::Error SYNC Not enough samples for STF analysis."<<std::endl;
            return DEMOD_OK;
        }

        ////////////////////////////////////////////////////////////////////////////////////////
        // Frequency error calculation
        // ////////////////////////////////////////////////////////
        //////////////////////////////////////////////////////////////////////////////////////

        // use the stf to calculate a rough frequency offset
        // in the time domain, stf signal repeats either 7 or 9
        // times so compare samples from one segment to the next
        // over the whole stf time and average them all

        double freqResolution = (1.0 / (2.0 * M_PI)) / (repeatLength / m_sampleRate);
        DEBUG_FREQ_ERR std::cout << "Frequency Resolution = " << freqResolution / 2
                                 << std::endl;

        std::vector<double> freqOffset;
        std::vector<double> phaseOffset;
        unsigned sampleLocation = peakSampleLocation + repeatLength;

        for (int i = 0; i < repeatLength * (numRepeats - 3); ++i)
        {

          if(sampleLocation >= data.size() || sampleLocation + repeatLength >= data.size()){
            DEBUGFLAG std::cout << "DECT Demod::ERROR Array out of bounds! Aborting. Checked [data.size()]"<< std::endl;
            return DEMOD_OK;
          }

          auto complexDiff = data[sampleLocation] * std::conj(data[sampleLocation + repeatLength]);
          double phaseDiff = std::arg(complexDiff);
          double freqDiff = phaseDiff * freqResolution;

          DEBUG_FREQ_ERR
          {
            std::cout << "First Sample = " << sampleLocation
                      << " second Sample = " << sampleLocation + repeatLength
                      << " phase 1 = " << std::arg(data[sampleLocation]) * 180 / M_PI
                      << " phase 2 = "
                      << std::arg(data[sampleLocation + repeatLength]) * 180 / M_PI
                      << " phase diff = "
                      << std::arg(data[sampleLocation + repeatLength]) * 180 / M_PI -
                             std::arg(data[sampleLocation]) * 180 / M_PI
                      << " error = " << freqDiff << std::endl;
          }

          phaseOffset.push_back(phaseDiff);
          freqOffset.push_back(freqDiff);
          sampleLocation += 1;
        }
        DEBUG_FREQ_ERR saveRealDoubleArray("/tmp/dect_phaseOffset.txt", phaseOffset);
        DEBUG_FREQ_ERR saveRealDoubleArray("/tmp/dect_freqOffset.txt", freqOffset);

        auto sumPhaseDiff = std::accumulate(phaseOffset.begin(), phaseOffset.end(), 0.0);
        auto avgPhaseDiff = sumPhaseDiff / phaseOffset.size();
        auto stfFreqErr = avgPhaseDiff * freqResolution;
        m_frequencyError = -stfFreqErr;

        DEBUG_FREQ_ERR std::cout << "Average freq Error = " << stfFreqErr
                                 << std::endl;
        DEBUG_FREQ_ERR std::cout << "Average phase error per preamble cycle [rad] = "
        << avgPhaseDiff <<" [deg] "
                                 << avgPhaseDiff * 180.0 / M_PI << std::endl;

        auto phaseErrStep = avgPhaseDiff / (repeatLength);
        DEBUG_FREQ_ERR std::cout << "Average phase error per sample = "
                                 << phaseErrStep * 180.0 / M_PI << std::endl;

        // use the rough frequency error estimate to do
        // frequency correction over whole array
        if (m_correctFreqError)
        {
          PhaseShiftRad(data, 0, phaseErrStep);
        }

        timer.GetTimer("Frequency Correction");

        // do an fft correlation to find a peak
        // based on the ideal stf
        // peak is the max of the correlation array
        auto expandSearchSize = stfSamples.size();
        if (data.size() < expandSearchSize)
        {
          // std::cout << "Warning::Not enough samples for fine timing correlation" <<
          // std::endl;
          return DEMOD_OK;
        }

        int searchStart = peakSampleLocation - expandSearchSize;
        int searchStop = peakSampleLocation + expandSearchSize;
        if (searchStart < 0)
        {
          searchStart = 0;
          searchStop = expandSearchSize * 2;
        }

        if (searchStop > data.size())
        {
          searchStop = data.size() - 1;
          searchStart = searchStop - expandSearchSize * 2;
        }
        // std::cout << " search start = " << searchStart << "  stop = "<< searchStop
        // << std::endl;

        auto correlation = CorrelateComplex(stfSamples, data.begin() + searchStart,
                                            data.begin() + searchStop);
        DEBUG_SYNC DumpDebug("Correlation", "Corr array", "tag", correlation);

        auto maxIter = std::max_element(correlation.begin(), correlation.end());
        peakSampleLocation = std::distance(correlation.begin(), maxIter) + searchStart;
        DEBUG_SYNC std::cout << "waveform location found at sample " << peakSampleLocation << std::endl;

        timer.GetTimer("Frequency Correlation");

        auto numSlots = SlotDetector(vecData, peakSampleLocation, stfSamples.size(), dftLength + cpLength, 10);
        m_numSymbols = numSlots.first * 10; // todo this is not always 10
        DEBUGFLAG std::cout << "NUM SLOTS = " << numSlots.first << std::endl;

        if(numSlots.first < 1){
          DEBUG_SYNC std::cout << "DECT Demod::Error SLOTS not found. Aborting!"<<std::endl;
          return DEMOD_OK;
        }

        // DEBUG_SYNC DumpDebug("Waveform synced", "iq data", "final alignment",
        // data);

        timer.GetTimer("Second Time Alignment");

        auto symbolOffset = cpLength * 4 / 8;
        unsigned dataStartSample = peakSampleLocation + stfSamples.size() + cpLength - symbolOffset;
        unsigned sampleLength = cpLength + dftLength;

        // the frame config will have all the drs and pcc
        // mappings to symbol and subcarrier, and can be used
        // to extract the correct data symbols
        DectFrameConfig frame(m_fourierScaleFactor, dftLength, rateMultiplier, m_numSymbols);
        auto drs = BuildDemodRefSignal(m_fourierScaleFactor, m_numSymbols);
        double avgEvm = 0.0;

        timer.GetTimer("Build Dect Frame");

        m_numDataSymbols = m_numSymbols - 2; // always have stf symbol and guard symbol

        DEBUGFLAG std::cout<< "  m_numDataSymbols "<<m_numDataSymbols<<" dataStartSample "<<dataStartSample<<" dftLength "
          <<dftLength<<" sampleLength "<<sampleLength<<" symbolOffset "<<symbolOffset<< std::endl;
        ///////////////////////////////////////////////////////////////////////////////////////////
        // second freq correction from drs
        ///////////////////////////////////////////////////////////////////////////////////////////
        std::vector<complex_vec> allSymbols = GenerateSubcarriers(m_numDataSymbols, 
                                                                  dataStartSample, 
                                                                  dftLength, 
                                                                  sampleLength, 
                                                                  symbolOffset, 
                                                                  data);
        timer.GetTimer("Calculate Subcarriers");

        // calculate phase error
        if (m_correctFreqError)
        {
          auto drsPhaseError = GetFreqErrFromDrs(frame, allSymbols);
          PhaseShiftRad(data, 0, drsPhaseError);

          // correct phase in time and regenerate subcarriers
          allSymbols = GenerateSubcarriers(m_numDataSymbols, 
                                            dataStartSample, 
                                            dftLength,
                                            sampleLength, 
                                            symbolOffset, 
                                            data);

          auto resolution = (1.0 / (2.0 * M_PI)) / (1 / m_sampleRate);
          auto drsFreqError = drsPhaseError * resolution;
          m_frequencyError -= drsFreqError;
          DEBUG_SYNC std::cout << "Frequency Error from DRS = " << drsFreqError << std::endl;

          // std::cout << "ideal slope = " <<
          // (10.0/resolution)*frame.SymbolLength()*180.0/M_PI << std::endl;
        }
        timer.GetTimer("Drs Frequency Correction");

        // calculate timing error
        TimingCorrector symbolTime;
        if (m_correctTimingError)
        {
          symbolTime.MeasureTimingError(frame, allSymbols);
          symbolTime.CorrectTimingError(frame, allSymbols);
        }
        timer.GetTimer("Timing Error Correction");
        ////////////////////////////////////////////////////////////////////////////////////////////
        ////////////////////////////////////////////////////////////////////////////////////////////

        ////////////////////////////////////////////////////////////////////////////////////////
        // Channel equalization
        // ////////////////////////////////////////////////////////
        //////////////////////////////////////////////////////////////////////////////////////
        // create channel response

        auto responseStart = peakSampleLocation + prefixLength - symbolOffset;

        complex_vec stfCapture;
        for (int i = responseStart; i < responseStart + dftLength; ++i)
        {

          if(i>= data.size()){
            DEBUGFLAG std::cout << "DECT Demod::ERROR Array out of bounds! Aborting. Checked [EQ data.size()]"<< std::endl;
            return DEMOD_OK;
          }

          stfCapture.push_back(data[i]);
        }

        std::rotate(stfCapture.begin(), stfCapture.begin() + symbolOffset, stfCapture.end());

        auto stfCaptureFreq = FFT(stfCapture);
        std::vector<unsigned> isStfSymbol(dftLength, 0);

        for (auto &index : stfMap)
        {

          if(index >= isStfSymbol.size()){
            DEBUGFLAG std::cout << "DECT Demod::ERROR Array out of bounds! Aborting. Checked [isStfSymbol.size()]"<< std::endl;
            return DEMOD_OK;
          }

          isStfSymbol[index] = 1;
        }

        DEBUG_EQUALIZER
        {
          DumpDebug("symbols", "symbols", "stf", stfSubcarriers);
          DumpDebug("symbols", "symbols", "stf capture", stfCaptureFreq);

          DumpDebug("Stf", "IQ", "ideal", stfSubcarriers);
          DumpDebug("Stf", "IQ", "capture", stfCaptureFreq);

          DumpDebug("stf subcarriers", "ff", "stf", stfSubcarriers);
          DumpDebug("stf subcarriers", "ff", "capture", stfCaptureFreq);
        }

        // create equalizer from captured stf and ideal
        // only use occupied bins from stf
        complex_vec equalizerTaps(dftLength);
        for (int i = 0; i < dftLength; ++i)
        {

          if(i >= isStfSymbol.size() || i >= stfSubcarriers.size() || i >= stfCaptureFreq.size() || i >= equalizerTaps.size() ){
            DEBUGFLAG std::cout << "DECT Demod::ERROR Array out of bounds! Aborting. Checked [equalizerTaps.size()]"<< std::endl;
            return DEMOD_OK;
          }

          if (isStfSymbol[i])
          {
            equalizerTaps[i] = stfSubcarriers[i] / stfCaptureFreq[i];
          }
        }

        // DumpDebug("Channel response", "1/H", "before interp", equalizerTaps);
        // shift equalizer mask from fft format to centered around 0 format, and
        // linear interpolate to fill occupied bins that don't have stf symbols
        fftShift<std::vector<unsigned>>(isStfSymbol);
        fftShift<complex_vec>(equalizerTaps);
        uint64_t startSc = (frame.DftLength() - frame.OccupiedSubcarriers()) / 2;

        // need to include the dc bin in the count
        InterpolateEqualizerSubcarriers(startSc, frame.OccupiedSubcarriers()+1, isStfSymbol, equalizerTaps);
        fftShift<complex_vec>(equalizerTaps);

        DEBUG_EQUALIZER DumpDebug("Channel response", "1/H", "after interp", equalizerTaps);
        timer.GetTimer("Stf Equalization");

        // symbolMap will hold all the data symbols
        // along with a (time symbol, subcarrier) location
        std::map<std::pair<int, int>, std::complex<double>> symbolMap;

        UpdateEqualizer(frame, m_training, m_mcs, equalizerTaps, allSymbols);

        timer.GetTimer("Data Equalization");

        Detector blindDetect(m_mcs);

        // need a detector for dmrs, PDCC, and whatever mcs the data is
        std::map<ModType, Detector> qamDetectors = {{ModType::MOD_BPSK, ModType::MOD_BPSK}, {ModType::MOD_QPSK, ModType::MOD_QPSK}, {m_mcs, m_mcs}};

        std::vector<qam_vec> allQamSymbols;

        allQamSymbols.reserve(allSymbols.size());


        for (unsigned i = 0; i < m_numDataSymbols; ++i)
        {
          if(i >= allSymbols.size()){
            DEBUGFLAG std::cout << "DECT Demod::ERROR Array out of bounds! Aborting. Checked [allSymbols.size()]"<< std::endl;
            return DEMOD_OK;
          }

          Multiply<std::complex<double>>(allSymbols[i], equalizerTaps);
        }

        for (unsigned i = 0; i < m_numDataSymbols; ++i)
        {
          if(i >= allSymbols.size()){
            DEBUGFLAG std::cout << "DECT Demod::ERROR Array out of bounds! Aborting. Checked [allSymbols.size()]"<< std::endl;
            return DEMOD_OK;
          }

            auto dataSymbol = frame.ExtractDectSymbols(i+1, m_mcs, allSymbols[i]);
            allQamSymbols.push_back(std::move(dataSymbol));
        }

        std::vector<qam_vec> idealGrid;
        idealGrid.reserve(allSymbols.size());
        GenerateIdealReferenceGrid(allQamSymbols, idealGrid, qamDetectors);

        if(m_phaseTracking)
        {
            ApplyPhaseTracking(allQamSymbols, idealGrid);
        }

        if(m_magTracking)
        {
            ApplyMagTracking(allQamSymbols, idealGrid);
        }

        std::vector<qam_vec> dataGrid;
        std::vector<qam_vec> drsGrid;
        std::vector<qam_vec> idealDataGrid;
        std::vector<qam_vec> idealDrsGrid;

        dataGrid.reserve(m_numDataSymbols);
        drsGrid.reserve(m_numDataSymbols);
        idealDataGrid.reserve(m_numDataSymbols);
        idealDrsGrid.reserve(m_numDataSymbols);

        for (unsigned i = 0; i < m_numDataSymbols; ++i)
        {
            qam_vec dataSymbols;
            qam_vec drsSymbols;
            qam_vec idealDataSymbols;
            qam_vec idealDrsSymbols;

            dataSymbols.reserve(frame.OccupiedSubcarriers());
            drsSymbols.reserve(frame.OccupiedSubcarriers());
            idealDataSymbols.reserve(frame.OccupiedSubcarriers());
            idealDrsSymbols.reserve(frame.OccupiedSubcarriers());

            if(i >= allQamSymbols.size() || i >= idealGrid.size()){
              DEBUGFLAG std::cout << "DECT Demod::ERROR Array out of bounds! Aborting. Checked [allQamSymbols.size()]"<< std::endl;
              return DEMOD_OK;
            }

            frame.SortSubcarriers(i+1, allQamSymbols[i], dataSymbols, drsSymbols);
            frame.SortSubcarriers(i+1, idealGrid[i], idealDataSymbols, idealDrsSymbols);

            dataGrid.push_back(std::move(dataSymbols));
            drsGrid.push_back(std::move(drsSymbols));
            idealDataGrid.push_back(std::move(idealDataSymbols));
            idealDrsGrid.push_back(std::move(idealDrsSymbols));
        }

        timer.GetTimer("Extract Symbols");

        for (int i = 0; i < dataGrid.size(); ++i)
        {

          if(i >= dataGrid.size()){
            DEBUGFLAG std::cout << "DECT Demod::ERROR Array out of bounds! Aborting. Checked [dataGrid.size()]"<< std::endl;
            return DEMOD_OK;
          }

          for (auto &symbol : dataGrid[i])
          {
            m_constellation.emplace_back(symbol.value);
          }
        }

        for(int i = 0; i < drsGrid.size(); ++i)
        {

          if(i >= drsGrid.size()){
            DEBUGFLAG std::cout << "DECT Demod::ERROR Array out of bounds! Aborting. Checked [drsGrid.size()]"<< std::endl;
            return DEMOD_OK;
          }

            for (auto &symbol : drsGrid[i])
            {
              m_drsConstellation.emplace_back(symbol.value);
            }
        }

        auto dataEvm = CalculateEvm(dataGrid, idealDataGrid);
        auto drsEvm = CalculateEvm(drsGrid, idealDrsGrid);

        auto numDataSymbols = std::accumulate(dataGrid.begin(), 
                                              dataGrid.end(),
                                              0,
                                              [](int sum, qam_vec &symVec) { return sum + symVec.size();});

        auto numDrsSymbols = std::accumulate(drsGrid.begin(), 
                                              drsGrid.end(),
                                              0,
                                              [](int sum, qam_vec &symVec) { return sum + symVec.size();});

        auto totalEvm = (dataEvm * numDataSymbols + drsEvm * numDrsSymbols) / (numDataSymbols + numDrsSymbols);

        DEBUGFLAG std::cout << "Total Frequency Error = " << m_frequencyError << std::endl;
        timer.GetTimer("Calculate Evm");
        DEBUG_EVM
        {
          std::map<std::pair<int, int>, std::complex<double>> idealSymbolMap;
          GenerateIdealReference(symbolMap, idealSymbolMap, blindDetect);
          timer.GetTimer("Generate Reference");

          std::vector<double> evmPerSubcarrier;
          std::vector<double> evmPerSymbol;
          for (auto &entry : symbolMap)
          {
            auto evm = CalculateEvm(entry.second, idealSymbolMap.at(entry.first));
            evmPerSubcarrier.push_back(entry.first.second);
            evmPerSubcarrier.push_back(evm);

            evmPerSymbol.push_back(entry.first.first);
            evmPerSymbol.push_back(evm);
          }

          //            VSAPlotter::PLOT.BasicXY("Evm per subcarrier", "EVM %",
          //            MakeUnison(evmPerSubcarrier)); VSAPlotter::PLOT.BasicXY("Evm
          //            per Symbol", "EVM %", MakeUnison(evmPerSymbol));
        }
        auto totalTime = timer.StopTimer();

        DEBUG_EVM std::cout << "FINAL EVM = " << sqrt(dataEvm) * 100.0 << " %" << std::endl;
        DEBUG_EVM std::cout << "FINAL EVM = " << 20.0 * log10(sqrt(dataEvm)) << " dB" << std::endl;
        DEBUG_TIME timer.PrintTimes();
        DEBUG_TIME std::cout << "Total time = " << totalTime << std::endl;

        m_evmDb = 20.0 * log10(sqrt(dataEvm));
        m_evmPercent = sqrt(dataEvm) * 100.0;

        m_drsEvmDb = 20.0 * log10(sqrt(drsEvm));
        m_drsEvmPercent = sqrt(drsEvm) * 100.0;

        m_totalEvmDb = 20.0 * log10(sqrt(totalEvm));
        m_totalEvmPercent = sqrt(totalEvm) * 100.0;

        return DEMOD_OK;
      }

    }; // namespace dect

  } // namespace APPS
} // namespace UTL
