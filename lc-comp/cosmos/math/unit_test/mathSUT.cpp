/*************************************************************************\
* (c) Copyright 2020-2021, Cohu Corporation                               *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                All Rights Reserved. *
\*************************************************************************/
#include "mathSUT.h"
#include "cosmlib/numeric/EngValue.h"
#include "cosmlib/silo/Silo.h"
#include "cosmlib/time/CpuTickTime.h"
#include "math/FftPlugin.h"
#include "math/Math.h"
#include <algorithm>
#include <climits>
#include <sys/utsname.h>
#include <thread>
#include <unistd.h>

using namespace LTXC;
using namespace LTXC::Cosmos::Math;
using PluginItf  = LTXC::Cosmos::FftManager::PluginItf;
using FftHandle  = LTXC::Cosmos::FftHandle;

///////////////////////////////////////////////////////////////////////////////
//
namespace {
  /* verbose levels:
     0 - test names
     1 - fail + all of above
     2 - subtest names + all of above
     3 - subtest3 names + cout objects + all of above
     4 - all calls + P/F + all of above
     5 - expected vs actual + all of above
  */

  // false = skip test      true = run test
  bool const IsTestCompatibility(true);
  bool const IsTestPowerFftOfLargeRandomData(true);
  bool const IsTestBenchmarkComplexFft(true);
  bool const IsTestBenchmarkComplexFftStride(true);
  bool const IsTestBenchmarkComplexFftHowMany(true);
  bool const IsTestBenchmarkComplexFftStrideHowMany(true);
  bool const IsTestBenchmarkRealFft(true);
  //TODO bool const IsTestBenchmarkRealFftStride(true);
  //TODO bool const IsTestBenchmarkComplexInverseFft(true);
  //TODO bool const IsTestBenchmarkRealInverseFft(true);
  //TODO bool const IsTestBenchmarkRealInverseFftStride(true);
  bool const IsTestBenchmarkComplexScaledFft(true);
  bool const IsTestBenchmarkComplexScaledFftStride(true);
  bool const IsTestBenchmarkComplexScaledFftHowMany(true);
  bool const IsTestBenchmarkComplexScaledFftStrideHowMany(true);
  //TODO bool const IsTestBenchmarkRealScaledFft(true);
  //TODO bool const IsTestBenchmarkRealScaledFftStride(true);
  bool const IsTestBenchmarkFftMagnitude(true);
  bool const IsTestBenchmarkFftPower(true);
  bool const IsTestBenchmarkComplexPower(true);
  //TODO bool const IsTestBenchmarkDftHarmonics(true);
  //TODO bool const IsTestBenchmarkFvm(true);

  double const tol(1e-8);
  Cplx const cplxDef(0.1212, 0.1212);
  Cplx const cplx1(1.0, 0.0);

  template <typename T>
  std::vector<T> rand(int num) {
    std::vector<T> data(num);
    for (int i =0; i<num; ++i)
      data[i] = drand48();
    return data;
  }

  std::map<std::string, FftHandle *> plugins;
  int const num(20);
  typedef std::vector<int> IntList;
  IntList const sizes = {
    32, 80, 64, 160, 256, 384, 512, 640, 768, 1024, 1152, 1280, 1536, 1920, 2048, 2304, 2560,
    3072, 3200, 3456, 3840, 4096, 4608, 5120, 5760, 6144, 6400, 6912, 7680, 8192, 9216, 9600,
    10240, 10368, 11520, 12288, 12800, 13824, 15360, 16000, 16384, 17280, 18432, 19200, 20480,
    20736, 23040, 24576, 25600, 27648, 28800, 30720, 31104, 32000, 32768, 34560, 36864, 38400,
    40960, 41472, 46080, 48000, 49152, 51200, 51840,
  };
  IntList const lsizes(sizes.begin() + 14, sizes.begin() + 33); // 2048-10240
  int const swidth(std::to_string(sizes.back()).size()+1);

  struct Strides {
    unsigned const istride;
    unsigned const ostride;
    unsigned const howMany;
    unsigned const idist;
    unsigned const odist;

    Strides(unsigned istride, unsigned ostride, unsigned howMany=1, unsigned idist=0, unsigned odist=0) :
      istride(istride), ostride(ostride), howMany(howMany), idist(idist), odist(odist) {
    }
  };
  typedef std::vector<Strides> StridesList;

  void printBenchmarkHeader(StridesList const &strides = StridesList()) {
    std::ostringstream hline3;
    std::cout << std::setw(swidth) << "DFT";
    hline3    << std::setw(swidth) << std::string(swidth-1, '-');
    if (strides.empty()) {
      std::string hl3(std::string(9, '-') + '-' + std::string(9, '-'));
      int pwidth(17);
      for (auto const &plugin : plugins) {
        std::cout << ',' << std::setw(pwidth ) << plugin.first << "    ";
        int pwidth2(pwidth+4);
        hline3    << ',' << std::setw(pwidth2) << hl3;
        pwidth = 16;
      }
      std::cout << "\n" << hline3.str() << std::endl;
    }
    else {
      std::string hl3(std::string(9, '-') + ',' + std::string(9, '-'));
      std::ostringstream hline2;
      hline2 << std::setw(swidth) << "size";
      for (auto const &arg : strides) {
        int pwidth(17);
        std::string hl2("dwnSmp," + std::to_string(arg.istride) + '_' + std::to_string(arg.ostride));
        if (arg.howMany <= 1)
          hl2 += "      ";
        else {
          hl2 += '-' + std::to_string(arg.howMany);
          hl2 += '_' + ((arg.istride == 1 && arg.idist) ? "s" : std::to_string(arg.idist));
          hl2 += '_' + ((arg.ostride == 1 && arg.odist) ? "s" : std::to_string(arg.odist));
        }

        for (auto const &plugin : plugins) {
          std::cout << ',' << std::setw(pwidth ) << plugin.first << "    ";
          int pwidth2(pwidth+4);
          hline2    << ',' << std::setw(pwidth2) << hl2;
          hline3    << ',' << std::setw(pwidth2) << hl3;
          pwidth = 16;
        }
      }
      std::cout << "\n" << hline2.str() << "\n" << hline3.str() << std::endl;
    }
  }
}

////////////////////////////////////////////////////////////////////////////////
//
TEST(Init)
{
    static int loopNo = 1;
    if (loopNo == 1)
    {
        time_t tm = time(NULL);
        struct utsname uts;
        uname(&uts);
        char hostName[HOST_NAME_MAX] = "Unknown";
        char userName[LOGIN_NAME_MAX] = "Unknown";
        gethostname(hostName, HOST_NAME_MAX);
        getlogin_r(userName, LOGIN_NAME_MAX);

        printf("\n");
        printf("Date           = %s", asctime(localtime(&tm)));
        printf("Build          = %s\n", getenv("TARGET_NAME"));
        printf("System         = %s %s\n", uts.sysname, uts.release);
        printf("Host           = %s\n", hostName);
        printf("User           = %s\n", userName);
        printf("Verbose Level  = %d\n", (int) verboseLevel());
        printf("\n");

        PluginItf::installPluginLibrary(Cosmos::FileUtil::getArchPath() + "/lib64/libltxcmklmath.so", true);

        printf("Math plugins   = ");
        auto& silo(PluginItf::getSilo());
        for (auto plugin = silo.begin(); plugin!=silo.end(); ++plugin)
        {
            printf("%s, ", plugin->first.cString());
            plugins[plugin->first.cString()] = (FftHandle*) ( static_cast<PluginItf*> (plugin->second))->getFftHandle();
        }
        printf("\n\n");
    }
    ++loopNo;
}

///////////////////////////////////////////////////////////////////////////////
// This test checks only that data layouts of different implementations of FFT are identical.
// The test is supposed to be simple with small amount of data. Please do not complicate it.
TEST(TestCompatibility)
{
    PrintTestName(IsTestCompatibility);

    std::size_t sizeTests[] { 8, 9 };
    for (auto const &size : sizeTests) {
        std::string samplesStr("complex[" + std::to_string(size) +']');
        CplxList samples(((size+1)>>1)<<1, cplxDef);
        int idx(0);
        for (auto &sample : samples) {
          sample.real(++idx);
          sample.imag(++idx);
        }

        CplxList result1(size, cplxDef);
        CplxList result2(size, cplxDef);

        subTestHeader("Fft("+samplesStr+')');
        VERBOSE(PluginItf::installFftHandle(plugins["FFTw_V2.1.5"]));
        VERBOSE(Fft(samples.data(), result1.data(), size));
        VERBOSE(PluginItf::installFftHandle(plugins["MKL_V2019.5"]));
        VERBOSE(Fft(samples.data(), result2.data(), size));
        VERBOSE_CHECK_CLOSE(result1, result2, tol);

        subTestHeader("Fft("+samplesStr+", stridesDefault)");
        CplxList result0(result1);
        VERBOSE(PluginItf::installFftHandle(plugins["FFTw_V2.1.5"]));
        VERBOSE(Fft(samples.data(), result1.data(), size, 1, 1));
        VERBOSE_CHECK_CLOSE(result0, result1, tol);
        VERBOSE(PluginItf::installFftHandle(plugins["MKL_V2019.5"]));
        VERBOSE(Fft(samples.data(), result2.data(), size, 1, 1));
        VERBOSE_CHECK_CLOSE(result1, result2, tol);

        subTestHeader("Fft("+samplesStr+", stridesDefault, howManyDefault)");
        VERBOSE(PluginItf::installFftHandle(plugins["FFTw_V2.1.5"]));
        VERBOSE(Fft(samples.data(), result1.data(), size, 1, 1, 1, 1, 1));
        VERBOSE_CHECK_CLOSE(result0, result1, tol);
        VERBOSE(PluginItf::installFftHandle(plugins["MKL_V2019.5"]));
        VERBOSE(Fft(samples.data(), result2.data(), size, 1, 1, 1, 1, 1));
        VERBOSE_CHECK_CLOSE(result1, result2, tol);

        std::size_t const size2((size+1)>>1);
        CplxList result2_2(result0);
        { subTestHeader("Fft(complex[" + std::to_string(size2) +"], strides2_1)");
          CplxList samplesDownSampled(size2);
          for (std::size_t idx(0), ddx(0); idx < samples.size(); idx +=2, ++ddx)
            samplesDownSampled[ddx] = samples[idx];
          CplxList result0(size2, cplxDef);
          CplxList result1(size2, cplxDef);
          CplxList result2(size2, cplxDef);
          VERBOSE(PluginItf::installFftHandle(plugins["FFTw_V2.1.5"]));
          VERBOSE(Fft(samplesDownSampled.data(), result0.data(), size2));
          VERBOSE(Fft(samples.data(), result1.data(), size2, 2, 1));
          VERBOSE_CHECK_CLOSE(result0, result1, tol);
          VERBOSE(PluginItf::installFftHandle(plugins["MKL_V2019.5"]));
          VERBOSE(Fft(samples.data(), result2.data(), size2, 2, 1));
          VERBOSE_CHECK_CLOSE(result1, result2, tol);
          for (std::size_t idx(0), ddx(0); ddx < result1.size(); idx +=2, ++ddx)
            result2_2[idx] = result1[ddx];
        }
        { subTestHeader("Fft("+samplesStr+", strides1_2)");
          CplxList result0(size<<1, cplxDef);
          for (std::size_t idx(0), ddx(0); ddx < result1.size(); idx +=2, ++ddx)
            result0[idx] = result1[ddx];
          CplxList result1(size<<1, cplxDef);
          CplxList result2(size<<1, cplxDef);
          VERBOSE(PluginItf::installFftHandle(plugins["FFTw_V2.1.5"]));
          VERBOSE(Fft(samples.data(), result1.data(), size, 1, 2));
          VERBOSE_CHECK_CLOSE(result0, result1, tol);
          VERBOSE(PluginItf::installFftHandle(plugins["MKL_V2019.5"]));
          VERBOSE(Fft(samples.data(), result2.data(), size, 1, 2));
          VERBOSE_CHECK_CLOSE(result0, result2, tol);
        }
        { subTestHeader("Fft("+samplesStr+", strides2_2)");
          VERBOSE(PluginItf::installFftHandle(plugins["FFTw_V2.1.5"]));
          VERBOSE(Fft(samples.data(), result1.data(), size2, 2, 2));
          VERBOSE_CHECK_CLOSE(result2_2, result1, tol);
          VERBOSE(PluginItf::installFftHandle(plugins["MKL_V2019.5"]));
          VERBOSE(Fft(samples.data(), result2.data(), size2, 2, 2));
          VERBOSE_CHECK_CLOSE(result2_2, result2, tol);
        }

        std::size_t const size3(size + 3 /*offset*/);
        CplxList sampleMult(size3<<1, cplxDef); // size3*howMany
        for (std::size_t idx(0); idx < (size3<<1); idx+=size3)
          std::copy_n(samples.begin(), size, sampleMult.begin()+idx);
        { subTestHeader("Fft("+samplesStr+", howMany2_size3_size3)");
          CplxList resultMult(size3<<1, cplxDef); // size3*howMany
          for (std::size_t idx(0); idx < (size3<<1); idx+=size3)
            std::copy_n(result0.begin(), size, resultMult.begin()+idx);
          CplxList result1(size3<<1, cplxDef);
          CplxList result2(size3<<1, cplxDef);
          VERBOSE(PluginItf::installFftHandle(plugins["FFTw_V2.1.5"]));
          VERBOSE(Fft(sampleMult.data(), result1.data(), size, 1, 1, 2, size3, size3));
          VERBOSE_CHECK_CLOSE(resultMult, result1, tol);
          VERBOSE(PluginItf::installFftHandle(plugins["MKL_V2019.5"]));
          VERBOSE(Fft(sampleMult.data(), result2.data(), size, 1, 1, 2, size3, size3));
          VERBOSE_CHECK_CLOSE(resultMult, result2, tol);
        }

        CplxList resultMult(result2_2);
        { subTestHeader("Fft("+samplesStr+", strides2_2, howMany2_1_1)");
          CplxList samplesDownSampled(size2);
          for (std::size_t idx(1), ddx(0); idx < samples.size(); idx +=2, ++ddx)
            samplesDownSampled[ddx] = samples[idx];
          resultMult.resize(size2<<1, cplxDef);
          CplxList result1(size2<<1, cplxDef);
          CplxList result2(size2<<1, cplxDef);
          VERBOSE(PluginItf::installFftHandle(plugins["FFTw_V2.1.5"]));
          VERBOSE(Fft(samplesDownSampled.data(), &resultMult.data()[1], size2, 1, 2));
          VERBOSE(Fft(samples.data(), result1.data(), size2, 2, 2, 2, 1, 1));
          VERBOSE_CHECK_CLOSE(resultMult, result1, tol);
          VERBOSE(PluginItf::installFftHandle(plugins["MKL_V2019.5"]));
          VERBOSE(Fft(samples.data(), result2.data(), size2, 2, 2, 2, 1, 1));
          VERBOSE_CHECK_CLOSE(resultMult, result2, tol);
        }

        subTestHeader("InverseFft("+samplesStr+')');
        VERBOSE(PluginItf::installFftHandle(plugins["FFTw_V2.1.5"]));
        VERBOSE(InverseFft(samples.data(), result1.data(), size));
        VERBOSE(PluginItf::installFftHandle(plugins["MKL_V2019.5"]));
        VERBOSE(InverseFft(samples.data(), result2.data(), size));
        VERBOSE_CHECK_CLOSE(result1, result2, 1e-8);

        double scale(1.0 / size), scale2(1.0 / size2);
        for (std::size_t idx(0); idx < size; ++idx) {
          result0  [idx] *= scale;
          result2_2[idx] *= (idx % 2) ? scale : scale2;
        }
        subTestHeader("ScaledFft("+samplesStr+')');
        VERBOSE(PluginItf::installFftHandle(plugins["FFTw_V2.1.5"]));
        VERBOSE(ScaledFft(samples.data(), result1.data(), size));
        VERBOSE_CHECK_CLOSE(result0, result1, tol);
        VERBOSE(PluginItf::installFftHandle(plugins["MKL_V2019.5"]));
        VERBOSE(ScaledFft(samples.data(), result2.data(), size));
        VERBOSE_CHECK_CLOSE(result0, result2, tol);

        // ScaledFft delegates to Fft thus no need to retest simple cases, only test most complex testcases
        { subTestHeader("ScaledFft("+samplesStr+", strides2_2)");
          VERBOSE(PluginItf::installFftHandle(plugins["FFTw_V2.1.5"]));
          VERBOSE(ScaledFft(samples.data(), result1.data(), size2, 2, 2));
          VERBOSE_CHECK_CLOSE(result2_2, result1, tol);
          VERBOSE(PluginItf::installFftHandle(plugins["MKL_V2019.5"]));
          VERBOSE(ScaledFft(samples.data(), result2.data(), size2, 2, 2));
          VERBOSE_CHECK_CLOSE(result2_2, result2, tol);
        }
        { subTestHeader("ScaledFft("+samplesStr+", howMany2_size3_size3)");
          CplxList resultMult(size3<<1, cplxDef); // size3*howMany
          for (std::size_t idx(0); idx < (size3<<1); idx+=size3)
            std::copy_n(result0.begin(), size, resultMult.begin()+idx);
          CplxList result1(size3<<1, cplxDef);
          CplxList result2(size3<<1, cplxDef);
          VERBOSE(PluginItf::installFftHandle(plugins["FFTw_V2.1.5"]));
          VERBOSE(ScaledFft(sampleMult.data(), result1.data(), size, 1, 1, 2, size3, size3));
          VERBOSE_CHECK_CLOSE(resultMult, result1, tol);
          VERBOSE(PluginItf::installFftHandle(plugins["MKL_V2019.5"]));
          VERBOSE(ScaledFft(sampleMult.data(), result2.data(), size, 1, 1, 2, size3, size3));
          VERBOSE_CHECK_CLOSE(resultMult, result2, tol);
        }

        for (auto &res : resultMult)
          res *= scale2;
        { subTestHeader("ScaledFft("+samplesStr+", strides2_2, howMany2_1_1)");
          CplxList result1(size2<<1, cplxDef);
          CplxList result2(size2<<1, cplxDef);
          VERBOSE(PluginItf::installFftHandle(plugins["FFTw_V2.1.5"]));
          VERBOSE(ScaledFft(samples.data(), result1.data(), size2, 2, 2, 2, 1, 1));
          VERBOSE_CHECK_CLOSE(resultMult, result1, tol);
          VERBOSE(PluginItf::installFftHandle(plugins["MKL_V2019.5"]));
          VERBOSE(ScaledFft(samples.data(), result2.data(), size2, 2, 2, 2, 1, 1));
          VERBOSE_CHECK_CLOSE(resultMult, result2, tol);
        }

        subTestHeader("FftComplexPower(double[" + std::to_string(size<<1) +"])");
        VERBOSE(PluginItf::installFftHandle(plugins["FFTw_V2.1.5"]));
        VERBOSE(FftComplexPower((double*)samples.data(), (double*)result1.data(), size<<1));
        VERBOSE(PluginItf::installFftHandle(plugins["MKL_V2019.5"]));
        VERBOSE(FftComplexPower((double*)samples.data(), (double*)result2.data(), size<<1));
        VERBOSE_CHECK_CLOSE(result1, result2, 1e-8);
    }

    std::vector<DoubleList> dblTests = {
        DoubleList { 1.0, 2.0, 3.0, 4.0, 5.0, 6.0 },
        DoubleList { 1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0 },
    };
    for (auto &samples : dblTests) {
        std::size_t const size(samples.size());
        std::string samplesStr("double[" + std::to_string(size) +']');
        DoubleList result1(size, 0);
        DoubleList result2(size, 0);

        subTestHeader("Fft("+samplesStr+')');
        VERBOSE(PluginItf::installFftHandle(plugins["FFTw_V2.1.5"]));
        VERBOSE(Fft(samples.data(), result1.data(), size));
        VERBOSE(PluginItf::installFftHandle(plugins["MKL_V2019.5"]));
        VERBOSE(Fft(samples.data(), result2.data(), size));
        VERBOSE_CHECK_CLOSE(result1, result2, 1e-8);

        //TODO subTestHeader("Fft("+samplesStr+", strides)");

        subTestHeader("InverseFft("+samplesStr+')');
        VERBOSE(PluginItf::installFftHandle(plugins["FFTw_V2.1.5"]));
        VERBOSE(InverseFft(samples.data(), result1.data(), size));
        VERBOSE(PluginItf::installFftHandle(plugins["MKL_V2019.5"]));
        VERBOSE(InverseFft(samples.data(), result2.data(), size));
        VERBOSE_CHECK_CLOSE(result1, result2, 1e-8);

        //TODO subTestHeader("InverseFft("+samplesStr+", strides)");

        subTestHeader("ScaledFft("+samplesStr+')');
        VERBOSE(PluginItf::installFftHandle(plugins["FFTw_V2.1.5"]));
        VERBOSE(ScaledFft(samples.data(), result1.data(), size));
        VERBOSE(PluginItf::installFftHandle(plugins["MKL_V2019.5"]));
        VERBOSE(ScaledFft(samples.data(), result2.data(), size));
        VERBOSE_CHECK_CLOSE(result1, result2, 1e-8);

        subTestHeader("FftMagnitude("+samplesStr+')');
        VERBOSE(PluginItf::installFftHandle(plugins["FFTw_V2.1.5"]));
        VERBOSE(FftMagnitude(samples.data(), result1.data(), size));
        VERBOSE(PluginItf::installFftHandle(plugins["MKL_V2019.5"]));
        VERBOSE(FftMagnitude(samples.data(), result2.data(), size));
        VERBOSE_CHECK_CLOSE(result1, result2, 1e-8);

        subTestHeader("FftPower("+samplesStr+')');
        VERBOSE(PluginItf::installFftHandle(plugins["FFTw_V2.1.5"]));
        VERBOSE(FftPower(samples.data(), result1.data(), size));
        VERBOSE(PluginItf::installFftHandle(plugins["MKL_V2019.5"]));
        VERBOSE(FftPower(samples.data(), result2.data(), size));
        VERBOSE_CHECK_CLOSE(result1, result2, 1e-8);

        //TODO subTestHeader("DftHarmonics("+samplesStr+", strides)");
        //TODO subTestHeader("Fvm("+samplesStr+", strides)");
    }
}


///////////////////////////////////////////////////////////////////////////////
//
TEST(TestPowerFftOfLargeRandomData)
{
    PrintTestName(IsTestPowerFftOfLargeRandomData);
    if (getenv("DO_VALGRIND"))
        return;

    if (1)
    {
        DoubleList samples = rand<double>(655360);
        DoubleList result1(samples.size() / 2 + 1, 0);
        DoubleList result2(samples.size() / 2 + 1, 0);

        VERBOSE(PluginItf::installFftHandle(plugins["FFTw_V2.1.5"]));
        VERBOSE(FftPower(samples.data(), result1.data(), samples.size()));
        VERBOSE(PluginItf::installFftHandle(plugins["MKL_V2019.5"]));
        VERBOSE(FftPower(samples.data(), result2.data(), samples.size()));
        VERBOSE_CHECK_CLOSE(result1, result2, 1e-16);

        VERBOSE(PluginItf::installFftHandle(plugins["FFTw_V2.1.5"]));
        VERBOSE(FftComplexPower(samples.data(), result1.data(), samples.size()));
        VERBOSE(PluginItf::installFftHandle(plugins["MKL_V2019.5"]));
        VERBOSE(FftComplexPower(samples.data(), result2.data(), samples.size()));
        VERBOSE_CHECK_CLOSE(result1, result2, 1e-16);

    }
}

///////////////////////////////////////////////////////////////////////////////
//
TEST(TestBenchmarkComplexFft)
{
  PrintTestName(IsTestBenchmarkComplexFft);
  if (getenv("DO_VALGRIND"))
    return;

  printBenchmarkHeader();

  for (auto const size : sizes) {
    std::cout << std::setw(swidth) << size;
    int pwidth(21);
    CplxList data(size, cplx1);
    CplxList spectrum(size);

    for (auto const &plugin : plugins) {
      PluginItf::installFftHandle(plugin.second);
      Fft(data.data(), spectrum.data(), size); // dummy run to exclude FFT planning from test time
      Cosmos::CpuTickTime tagStart;
      for (int idx(0); idx < num; ++idx)
        Fft(data.data(), spectrum.data(), size);
      Cosmos::CpuTickTime tagEnd;
      std::cout<<','<<std::setw(pwidth)<<Cosmos::SecondsValue(tagEnd.time(tagStart) / num);
      pwidth = 20;
    }
    std::cout << std::endl;
  }
}

TEST(TestBenchmarkComplexFftStride)
{
  PrintTestName(IsTestBenchmarkComplexFftStride);
  if (getenv("DO_VALGRIND"))
    return;

  StridesList strides = { // (istride, ostride)
    Strides(1,1),
    Strides(2,1), Strides(1,2), Strides(2,2),
    Strides(5,1), Strides(1,5), Strides(5,5),
  };
  printBenchmarkHeader(strides);

  for (auto const size : lsizes) {
    std::cout << std::setw(swidth) << size;
    for (auto const &arg : strides) {
      int pwidth(11);
      CplxList data(size * arg.istride, cplx1);
      CplxList spectrum(size * arg.ostride);
      for (auto const &plugin : plugins) {
        PluginItf::installFftHandle(plugin.second);

        { // fft(downsampled)
          CplxList dataDownSampled(size, cplx1);
          CplxList spectrumDownSampled(size, cplx1);
          Fft(dataDownSampled.data(), spectrumDownSampled.data(), size);  //dummy run to exclude FFT planning from test time
          Cosmos::CpuTickTime tagStart;
          for (int idx(0); idx < num; ++idx) {
            if (arg.istride > 1) {
              CplxList dataDownSampled(size, cplx1); // here just to take ctor time into account
              for (std::size_t idx(0), ddx(0); idx < size; idx += arg.istride, ++ddx)
                dataDownSampled[ddx] = data[idx];
            }
            Fft(dataDownSampled.data(), spectrumDownSampled.data(), size);
            if (arg.ostride > 1) {
              CplxList spectrumDownSampled(size); // here just to take ctor time into account
              for (std::size_t idx(0), ddx(0); idx < size; idx += arg.ostride, ++ddx)
                spectrum[idx] = spectrumDownSampled[ddx];
            }
          }
          Cosmos::CpuTickTime tagEnd;
          std::cout<<','<<std::setw(pwidth)<<Cosmos::SecondsValue(tagEnd.time(tagStart) / num);
          pwidth = 9;
        }

        // fft(strides)
        Fft(data.data(), spectrum.data(), size, arg.istride, arg.ostride); // dummy run to exclude FFT planning from test time
        Cosmos::CpuTickTime tagStart;
        for (int idx(0); idx < num; ++idx)
          Fft(data.data(), spectrum.data(), size, arg.istride, arg.ostride);
        Cosmos::CpuTickTime tagEnd;
        std::cout<<','<<std::setw(pwidth)<<Cosmos::SecondsValue(tagEnd.time(tagStart) / num);
        pwidth = 10;
      }
    }
    std::cout << std::endl;
  }
}

TEST(TestBenchmarkComplexFftHowMany)
{
  PrintTestName(IsTestBenchmarkComplexFftHowMany);
  if (getenv("DO_VALGRIND"))
    return;

  // strides=1 & howMany>1 -> dist=n means dist=size
  StridesList strides = { // (istride, ostride, howMany, idist, odist)
    Strides(1,1, 20,1,0), Strides(1,1, 20,0,1), Strides(1,1, 20,1,1),
    Strides(1,1,100,1,0), Strides(1,1,100,0,1), Strides(1,1,100,1,1),
  };
  printBenchmarkHeader(strides);

  for (auto const size : lsizes) {
    std::cout << std::setw(swidth) << size;
    for (auto const &arg : strides) {
      int pwidth(11);
      // assuming strides=1
      CplxList data((arg.idist) ? size * arg.howMany : size, cplx1);
      CplxList spectrum((arg.odist) ? size * arg.howMany : size);
      for (auto const &plugin : plugins) {
        PluginItf::installFftHandle(plugin.second);

        { // fft()*
          Fft(data.data(), spectrum.data(), size);  //dummy run to exclude FFT planning from test time
          Cosmos::CpuTickTime tagStart;
          int const fdxo((arg.idist) ? size : 0), tdxo((arg.odist) ? size : 0);
          for (int idx(0); idx < num; ++idx)
            for (int hdx(0), fdx(0), tdx(0); hdx < arg.howMany; ++hdx, fdx+=fdxo, tdx+=tdxo)
              Fft(&data.data()[fdx], &spectrum.data()[tdx], size);
          Cosmos::CpuTickTime tagEnd;
          std::cout<<','<<std::setw(pwidth)<<Cosmos::SecondsValue(tagEnd.time(tagStart) / num);
          pwidth = 9;
        }

        // fft(howMany)
        Fft(data.data(), spectrum.data(), size, arg.istride, arg.ostride, arg.howMany, arg.idist, arg.odist); // dummy run to exclude FFT planning from test time
        Cosmos::CpuTickTime tagStart;
        for (int idx(0); idx < num; ++idx)
          Fft(data.data(), spectrum.data(), size, arg.istride, arg.ostride, arg.howMany, arg.idist, arg.odist);
        Cosmos::CpuTickTime tagEnd;
        std::cout<<','<<std::setw(pwidth)<<Cosmos::SecondsValue(tagEnd.time(tagStart) / num);
        pwidth = 10;
      }
    }
    std::cout << std::endl;
  }
}

TEST(TestBenchmarkComplexFftStrideHowMany)
{
  PrintTestName(IsTestBenchmarkComplexFftStrideHowMany);
  if (getenv("DO_VALGRIND"))
    return;

  StridesList strides = { // (istride, ostride, howMany, idist, odist)
    Strides(20,20,10,2,2),
    Strides(20,20,20,1,1),
  };
  printBenchmarkHeader(strides);

  for (auto const size : lsizes) {
    std::cout << std::setw(swidth) << size;
    for (auto const &arg : strides) {
      int pwidth(11);
      CplxList data(size * arg.istride, cplx1);
      CplxList spectrum(size * arg.ostride);
      for (auto const &plugin : plugins) {
        PluginItf::installFftHandle(plugin.second);

        { // fft(downsampled)
          CplxList dataDownSampled(size, cplx1);
          CplxList spectrumDownSampled(size, cplx1);
          Fft(dataDownSampled.data(), spectrumDownSampled.data(), size);  //dummy run to exclude FFT planning from test time
          Cosmos::CpuTickTime tagStart;
          for (int idx(0); idx < num; ++idx)
            for (int hdx(0); hdx < arg.howMany; ++hdx) {
              if (arg.istride > 1) {
                CplxList dataDownSampled(size, cplx1); // here just to take ctor time into account
                for (std::size_t idx(hdx * arg.idist), ddx(0); idx < size; idx += arg.istride, ++ddx)
                  dataDownSampled[ddx] = data[idx];
              }
              Fft(dataDownSampled.data(), spectrumDownSampled.data(), size);
              if (arg.ostride > 1) {
                CplxList spectrumDownSampled(size); // here just to take ctor time into account
                for (std::size_t idx(hdx * arg.odist), ddx(0); idx < size; idx += arg.ostride, ++ddx)
                  spectrum[idx] = spectrumDownSampled[ddx];
              }
            }
          Cosmos::CpuTickTime tagEnd;
          std::cout<<','<<std::setw(pwidth)<<Cosmos::SecondsValue(tagEnd.time(tagStart) / num);
          pwidth = 9;
        }

        // fft(strides, howMany)
        Fft(data.data(), spectrum.data(), size, arg.istride, arg.ostride, arg.howMany, arg.idist, arg.odist); // dummy run to exclude FFT planning from test time
        Cosmos::CpuTickTime tagStart;
        for (int idx(0); idx < num; ++idx)
          Fft(data.data(), spectrum.data(), size, arg.istride, arg.ostride, arg.howMany, arg.idist, arg.odist);
        Cosmos::CpuTickTime tagEnd;
        std::cout<<','<<std::setw(pwidth)<<Cosmos::SecondsValue(tagEnd.time(tagStart) / num);
        pwidth = 10;
      }
    }
    std::cout << std::endl;
  }
}

///////////////////////////////////////////////////////////////////////////////
//
TEST(TestBenchmarkRealFft)
{
    PrintTestName(IsTestBenchmarkRealFft);
    if (getenv("DO_VALGRIND"))
        return;

    printBenchmarkHeader();

    for (auto const size : sizes) {
        std::cout << std::setw(swidth) << size;
        int pwidth(21);
        DoubleList data(size, 1);
        DoubleList spectrum(size);

        for (auto const &plugin : plugins) {
            PluginItf::installFftHandle(plugin.second);
            Fft(data.data(), spectrum.data(), size); // dummy run to exclude FFT planning from test time
            Cosmos::CpuTickTime tagStart;
            for (int idx(0); idx < num; ++idx)
                Fft(data.data(), spectrum.data(), size);
            Cosmos::CpuTickTime tagEnd;
            std::cout<<','<<std::setw(pwidth)<<Cosmos::SecondsValue(tagEnd.time(tagStart) / num);
            pwidth = 20;
        }
        std::cout << std::endl;
    }
}

TEST(TestBenchmarkComplexScaledFft)
{
  PrintTestName(IsTestBenchmarkComplexScaledFft);
  if (getenv("DO_VALGRIND"))
    return;

  printBenchmarkHeader();

  for (auto const size : sizes) {
    std::cout << std::setw(swidth) << size;
    int pwidth(21);
    CplxList data(size, cplx1);
    CplxList spectrum(size);

    for (auto const &plugin : plugins) {
      PluginItf::installFftHandle(plugin.second);
      ScaledFft(data.data(), spectrum.data(), size); // dummy run to exclude FFT planning from test time
      Cosmos::CpuTickTime tagStart;
      for (int idx(0); idx < num; ++idx)
        ScaledFft(data.data(), spectrum.data(), size);
      Cosmos::CpuTickTime tagEnd;
      std::cout<<','<<std::setw(pwidth)<<Cosmos::SecondsValue(tagEnd.time(tagStart) / num);
      pwidth = 20;
    }
    std::cout << std::endl;
  }
}

TEST(TestBenchmarkComplexScaledFftStride)
{
  PrintTestName(IsTestBenchmarkComplexScaledFftStride);
  if (getenv("DO_VALGRIND"))
    return;

  StridesList strides = { // (istride, ostride)
    Strides(1,1),
    Strides(2,1), Strides(1,2), Strides(2,2),
    Strides(5,1), Strides(1,5), Strides(5,5),
  };
  printBenchmarkHeader(strides);

  for (auto const size : lsizes) {
    std::cout << std::setw(swidth) << size;
    for (auto const &arg : strides) {
      int pwidth(11);
      CplxList data(size * arg.istride, cplx1);
      CplxList spectrum(size * arg.ostride);
      for (auto const &plugin : plugins) {
        PluginItf::installFftHandle(plugin.second);

        { // fft(downsampled)
          CplxList dataDownSampled(size, cplx1);
          CplxList spectrumDownSampled(size, cplx1);
          ScaledFft(dataDownSampled.data(), spectrumDownSampled.data(), size);  //dummy run to exclude FFT planning from test time
          Cosmos::CpuTickTime tagStart;
          for (int idx(0); idx < num; ++idx) {
            if (arg.istride > 1) {
              CplxList dataDownSampled(size, cplx1); // here just to take ctor time into account
              for (std::size_t idx(0), ddx(0); idx < size; idx += arg.istride, ++ddx)
                dataDownSampled[ddx] = data[idx];
            }
            ScaledFft(dataDownSampled.data(), spectrumDownSampled.data(), size);
            if (arg.ostride > 1) {
              CplxList spectrumDownSampled(size); // here just to take ctor time into account
              for (std::size_t idx(0), ddx(0); idx < size; idx += arg.ostride, ++ddx)
                spectrum[idx] = spectrumDownSampled[ddx];
            }
          }
          Cosmos::CpuTickTime tagEnd;
          std::cout<<','<<std::setw(pwidth)<<Cosmos::SecondsValue(tagEnd.time(tagStart) / num);
          pwidth = 9;
        }

        // fft(strides)
        ScaledFft(data.data(), spectrum.data(), size, arg.istride, arg.ostride); // dummy run to exclude FFT planning from test time
        Cosmos::CpuTickTime tagStart;
        for (int idx(0); idx < num; ++idx)
          ScaledFft(data.data(), spectrum.data(), size, arg.istride, arg.ostride);
        Cosmos::CpuTickTime tagEnd;
        std::cout<<','<<std::setw(pwidth)<<Cosmos::SecondsValue(tagEnd.time(tagStart) / num);
        pwidth = 10;
      }
    }
    std::cout << std::endl;
  }
}

TEST(TestBenchmarkComplexScaledFftHowMany)
{
  PrintTestName(IsTestBenchmarkComplexScaledFftHowMany);
  if (getenv("DO_VALGRIND"))
    return;

  // strides=1 & howMany>1 -> dist=n means dist=size
  StridesList strides = { // (istride, ostride, howMany, idist, odist)
    Strides(1,1, 20,1,0), Strides(1,1, 20,0,1), Strides(1,1, 20,1,1),
    Strides(1,1,100,1,0), Strides(1,1,100,0,1), Strides(1,1,100,1,1),
  };
  printBenchmarkHeader(strides);

  for (auto const size : lsizes) {
    std::cout << std::setw(swidth) << size;
    for (auto const &arg : strides) {
      int pwidth(11);
      // assuming strides=1
      CplxList data((arg.idist) ? size * arg.howMany : size, cplx1);
      CplxList spectrum((arg.odist) ? size * arg.howMany : size);
      for (auto const &plugin : plugins) {
        PluginItf::installFftHandle(plugin.second);

        { // fft()*
          ScaledFft(data.data(), spectrum.data(), size);  //dummy run to exclude FFT planning from test time
          Cosmos::CpuTickTime tagStart;
          int const fdxo((arg.idist) ? size : 0), tdxo((arg.odist) ? size : 0);
          for (int idx(0); idx < num; ++idx)
            for (int hdx(0), fdx(0), tdx(0); hdx < arg.howMany; ++hdx, fdx+=fdxo, tdx+=tdxo)
              ScaledFft(&data.data()[fdx], &spectrum.data()[tdx], size);
          Cosmos::CpuTickTime tagEnd;
          std::cout<<','<<std::setw(pwidth)<<Cosmos::SecondsValue(tagEnd.time(tagStart) / num);
          pwidth = 9;
        }

        // fft(howMany)
        ScaledFft(data.data(), spectrum.data(), size, arg.istride, arg.ostride, arg.howMany, arg.idist, arg.odist); // dummy run to exclude FFT planning from test time
        Cosmos::CpuTickTime tagStart;
        for (int idx(0); idx < num; ++idx)
          ScaledFft(data.data(), spectrum.data(), size, arg.istride, arg.ostride, arg.howMany, arg.idist, arg.odist);
        Cosmos::CpuTickTime tagEnd;
        std::cout<<','<<std::setw(pwidth)<<Cosmos::SecondsValue(tagEnd.time(tagStart) / num);
        pwidth = 10;
      }
    }
    std::cout << std::endl;
  }
}

TEST(TestBenchmarkComplexScaledFftStrideHowMany)
{
  PrintTestName(IsTestBenchmarkComplexScaledFftStrideHowMany);
  if (getenv("DO_VALGRIND"))
    return;

  StridesList strides = { // (istride, ostride, howMany, idist, odist)
    Strides(20,20,10,2,2),
    Strides(20,20,20,1,1),
  };
  printBenchmarkHeader(strides);

  for (auto const size : lsizes) {
    std::cout << std::setw(swidth) << size;
    for (auto const &arg : strides) {
      int pwidth(11);
      CplxList data(size * arg.istride, cplx1);
      CplxList spectrum(size * arg.ostride);
      for (auto const &plugin : plugins) {
        PluginItf::installFftHandle(plugin.second);

        { // fft(downsampled)
          CplxList dataDownSampled(size, cplx1);
          CplxList spectrumDownSampled(size, cplx1);
          ScaledFft(dataDownSampled.data(), spectrumDownSampled.data(), size);  //dummy run to exclude FFT planning from test time
          Cosmos::CpuTickTime tagStart;
          for (int idx(0); idx < num; ++idx)
            for (int hdx(0); hdx < arg.howMany; ++hdx) {
              if (arg.istride > 1) {
                CplxList dataDownSampled(size, cplx1); // here just to take ctor time into account
                for (std::size_t idx(hdx * arg.idist), ddx(0); idx < size; idx += arg.istride, ++ddx)
                  dataDownSampled[ddx] = data[idx];
              }
              ScaledFft(dataDownSampled.data(), spectrumDownSampled.data(), size);
              if (arg.ostride > 1) {
                CplxList spectrumDownSampled(size); // here just to take ctor time into account
                for (std::size_t idx(hdx * arg.odist), ddx(0); idx < size; idx += arg.ostride, ++ddx)
                  spectrum[idx] = spectrumDownSampled[ddx];
              }
            }
          Cosmos::CpuTickTime tagEnd;
          std::cout<<','<<std::setw(pwidth)<<Cosmos::SecondsValue(tagEnd.time(tagStart) / num);
          pwidth = 9;
        }

        // fft(strides, howMany)
        ScaledFft(data.data(), spectrum.data(), size, arg.istride, arg.ostride, arg.howMany, arg.idist, arg.odist); // dummy run to exclude FFT planning from test time
        Cosmos::CpuTickTime tagStart;
        for (int idx(0); idx < num; ++idx)
          ScaledFft(data.data(), spectrum.data(), size, arg.istride, arg.ostride, arg.howMany, arg.idist, arg.odist);
        Cosmos::CpuTickTime tagEnd;
        std::cout<<','<<std::setw(pwidth)<<Cosmos::SecondsValue(tagEnd.time(tagStart) / num);
        pwidth = 10;
      }
    }
    std::cout << std::endl;
  }
}

TEST(TestBenchmarkFftMagnitude)
{
    PrintTestName(IsTestBenchmarkFftMagnitude);
    if (getenv("DO_VALGRIND"))
        return;

    printBenchmarkHeader();

    for (auto const size : sizes) {
        std::cout << std::setw(swidth) << size;
        int pwidth(21);
        DoubleList data(size, 1);
        DoubleList spectrum(size);

        for (auto const &plugin : plugins) {
            PluginItf::installFftHandle(plugin.second);
            FftMagnitude(data.data(), spectrum.data(), size); // dummy run to exclude FFT planning from test time
            Cosmos::CpuTickTime tagStart;
            for (int idx(0); idx < num; ++idx)
                FftMagnitude(data.data(), spectrum.data(), size);
            Cosmos::CpuTickTime tagEnd;
            std::cout<<','<<std::setw(pwidth)<<Cosmos::SecondsValue(tagEnd.time(tagStart) / num);
            pwidth = 20;
        }
        std::cout << std::endl;
    }
}

TEST(TestBenchmarkFftPower)
{
    PrintTestName(IsTestBenchmarkFftPower);
    if (getenv("DO_VALGRIND"))
        return;

    printBenchmarkHeader();

    for (auto const size : sizes) {
        std::cout << std::setw(swidth) << size;
        int pwidth(21);
        DoubleList data(size, 1);
        DoubleList spectrum(size);

        for (auto const &plugin : plugins) {
            PluginItf::installFftHandle(plugin.second);
            FftPower(data.data(), spectrum.data(), size); // dummy run to exclude FFT planning from test time
            Cosmos::CpuTickTime tagStart;
            for (int idx(0); idx < num; ++idx)
                FftPower(data.data(), spectrum.data(), size);
            Cosmos::CpuTickTime tagEnd;
            std::cout<<','<<std::setw(pwidth)<<Cosmos::SecondsValue(tagEnd.time(tagStart) / num);
            pwidth = 20;
        }
        std::cout << std::endl;
    }
}

///////////////////////////////////////////////////////////////////////////////
//
TEST(TestBenchmarkComplexPower)
{
    PrintTestName(IsTestBenchmarkComplexPower);
    if (getenv("DO_VALGRIND"))
        return;

    printBenchmarkHeader();

    for (auto const size : sizes) {
        std::cout << std::setw(swidth) << size;
        int pwidth(21);
        CplxList data(size, cplx1);
        CplxList spectrum(size);

        for (auto const &plugin : plugins) {
            PluginItf::installFftHandle(plugin.second);
            FftComplexPower((double*)data.data(), (double*)spectrum.data(), size*2); // dummy run to exclude FFT planning from test time
            Cosmos::CpuTickTime tagStart;
            for (int idx(0); idx < num; ++idx)
                FftComplexPower((double*)data.data(), (double*)spectrum.data(), size*2);
            Cosmos::CpuTickTime tagEnd;
            std::cout<<','<<std::setw(pwidth)<<Cosmos::SecondsValue(tagEnd.time(tagStart) / num);
            pwidth = 20;
        }
        std::cout << std::endl;
    }
}

///////////////////////////////////////////////////////////////////////////////
// main
int main(int argc, char **argv)
{
    int result;
    char *nullFile = NULL;
    result = UTSoftwareMainBody(argc, argv, nullFile);
    return result;
}
