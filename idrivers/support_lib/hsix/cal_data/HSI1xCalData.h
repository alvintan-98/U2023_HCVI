#pragma once

#include <math.h>
#include "config/phx_hsi1x/HeliosGlobals.h"
#include "instrument_generic/caldata/CalDataCharacterizer.h"
#include "XDB/Phoenix/derived/registers/PHX_HSI2x.h"

namespace LTXC {
  namespace Helios  {

    enum RangeType {
      NO_RANGES = 0,
      PPMUI_RANGES,
      PPMUCV_REGIONS
    };
    // The enum constants are used as array indexes.
    // Do not change their values.
    enum {DAC_F0 = 0, DAC_F1, DAC_F2, DAC_MAX};
    enum { // PPMU ADC ranges.
      ADC_GAIN_V = 0,
      ///ADC_GAIN_I,
      ADC_GAIN_MAX
    };  
    enum { // PPMU force current ranges.  Measure ranges use the same enum, but are 20% higher
      RANGEI_4_uA = 0,
      RANGEI_40_uA,
      RANGEI_400_uA,
      RANGEI_4_mA,
      RANGEI_25_mA,
      RANGEI_MAX
    };
    enum CvRegion {
      CV_UPPER = 0,
      CV_LOWER,
      CV_REGION_MAX
    };

    enum HSI2xPreCalBlocksID {
        // PreCal select
        SERDES_CM,
    };

    double const norangeValues[]           = {1.0};
    double const rangeIValues[RANGEI_MAX] = {4.0960e-6, 40.960e-6, 409.60e-6, 4.0960e-3, 40.960e-3};//this is used along the COEFF_LSB_PPMUFI/MI to get LSB
    double const regionCvValues[CV_REGION_MAX] = {1.0};

    double const MIFI_RATIO = LTXC::PHX_HSI2x::SEG1::HS2::ADC_CAL_CALDAT_LSB_arr[1] / LTXC::PHX_HSI2x::SEG1::HS2::PMU_CAL_CALDAT_LSB_arr[1];
    double const PMU_CAL_COEFF_LSB [] = {LTXC::PHX_HSI2x::SEG1::HS2::PMU_CAL_CALDAT_LSB, 1.0/pow(2,15), 1.0/pow(2,30), 1.0/pow(2,45)};
    double const ADC_CAL_COEFF_LSB [] = {LTXC::PHX_HSI2x::SEG1::HS2::ADC_CAL_CALDAT_LSB, 1.0/pow(2,17), 1.0/pow(2,34), 1.0/pow(2,51)};
    ///double const COEFF_GO_LSB[Core::InstrCal::COEFF_GO_MAX] = {5e-9, 1.0 / 0x8000};
    double const COEFF_LSB       [Core::InstrCal::COEFF_MAX] = {PMU_CAL_COEFF_LSB[0], PMU_CAL_COEFF_LSB[1], PMU_CAL_COEFF_LSB[2], PMU_CAL_COEFF_LSB[3]};
    double const COEFF_LSB_PPMUMV[Core::InstrCal::COEFF_MAX] = {ADC_CAL_COEFF_LSB[0], ADC_CAL_COEFF_LSB[1], ADC_CAL_COEFF_LSB[2], ADC_CAL_COEFF_LSB[3]};
    double const COEFF_LSB_PPMUMI[Core::InstrCal::COEFF_MAX] = {MIFI_RATIO/0x8000, ADC_CAL_COEFF_LSB[1], ADC_CAL_COEFF_LSB[2], ADC_CAL_COEFF_LSB[3]};
    double const COEFF_LSB_PPMUFI[Core::InstrCal::COEFF_MAX] = {1.0/0x8000, PMU_CAL_COEFF_LSB[1], PMU_CAL_COEFF_LSB[2], PMU_CAL_COEFF_LSB[3]};
    double const COEFF_LSB_PPMUCV[Core::InstrCal::COEFF_MAX] = {LTXC::PHX_HSI2x::SEG1::HS2::PMU_CAL_CALDAT_LSB_arr[6],  PMU_CAL_COEFF_LSB[1], PMU_CAL_COEFF_LSB[2], PMU_CAL_COEFF_LSB[3]};//gain lsb includes lsb conversion

    double const CM_DEFAULT_OFFSET = -0.675;
    double const CM_DEFAULT_GAIN = 2.0;

    double const SWING_CM_DEFAULT_GAIN = 2.0;

    // This class contains a Cosmos::ArrayOfInt, and also an integer indicating
    // the number of coefficients present for the cal data item 
    class PPMUArrayOfInt {
      public:
        PPMUArrayOfInt() : _numCoeffs(0) {};
        ~PPMUArrayOfInt() {};
        void setNumCoefficients(unsigned const n) { _numCoeffs = n; }
        unsigned getNumCoefficients() { return _numCoeffs; }
        void setArray(Cosmos::ArrayOfInt a) { _array = a; }
        Cosmos::ArrayOfInt getArray() {return _array;};

      private:
        Cosmos::ArrayOfInt _array;
        unsigned _numCoeffs;
    };



    struct FactoryCalHSI1X : public Core::InstrCal::Branch {
      FactoryCalHSI1X(Core::InstrCal::Characterizer::List&, bool loadXml); 
        
             Core::InstrCal::IArray FineAdjust;
             Core::InstrCal::IArray CoarseAdjust;
	     bool LoadXml;
	     
	     // This branch is factory cal only.
	     virtual bool isFactoryCal() const;
            };


    struct FactoryCalHSI2X : FactoryCalHSI1X {
      FactoryCalHSI2X(Core::InstrCal::Characterizer::List&, bool loadXml); 
        
      //TX Only cal blocks
      Core::InstrCal::IArray FineAdjust2;
      Core::InstrCal::IArray CoarseAdjust2;

      Core::InstrCal::DArray preCal;

      //serdes cal
      Core::InstrCal::DArray cm;
      Core::InstrCal::DArray cmcphy;
      Core::InstrCal::DArray preCalcmcphy;
      Core::InstrCal::DArray swing;
      Core::InstrCal::DArray vod;

      //ppmu cal
      Core::InstrCal::IArray dacOverlap;
      Core::InstrCal::DArray adc;
      Core::InstrCal::DArray mv;
      Core::InstrCal::DArray fv;
      Core::InstrCal::DArray mi;
      Core::InstrCal::DArray fisrc;
      Core::InstrCal::DArray fisnk;
      Core::InstrCal::DArray cv;

      // These functions return the cal coefficients as integers, without
      // loading the data into hardware.
      PPMUArrayOfInt getMvCoefficients(Core::Resource &rsrc);
      PPMUArrayOfInt getFvCoefficients(Core::Resource &rsrc);
      PPMUArrayOfInt getMiCoefficients(Core::Resource &rsrc, int iRange);
      PPMUArrayOfInt getFisrcCoefficients(Core::Resource &rsrc, int iRange);
      PPMUArrayOfInt getFisnkCoefficients(Core::Resource &rsrc, int iRange);
      PPMUArrayOfInt getCvCoefficients(Core::Resource &rsrc);

      class Resistor : public Core::InstrCal::Double {
        public:
          Resistor(Core::InstrCal::Characterizer::List &parent);
          ~Resistor() {}

          const double &getDefault(int idx = 0) const;

        private: // Disallow copies of any kind.
          Resistor(const Resistor&);
          Resistor &operator=(const Resistor&);
      };
      Resistor resistor;

    };

    class HSI1xCalData : public Core::InstrCal
    {
      public:
        static HSI1xCalData &reference(
          Core::InstrumentInfo const &info,
          int calMode = Core::InstrCal::PREVIOUS_CALMODE,
          bool isForceReload = false,
          bool loadXml = false,
          bool rstCalStruct = false,
          std::string const & loadFromFileName = "");

        double getCalDataRevision() const;


        FactoryCalHSI1X factoryCal;

         private:
    	     HSI1xCalData(const Core::InstrumentInfo&, bool loadXml);
    	     ~HSI1xCalData();

    	     //Disallow copies of any kind
    	     HSI1xCalData(HSI1xCalData const &);
    	     HSI1xCalData &operator=(HSI1xCalData const &);
    };

    class HSI2xCalData : public Core::InstrCal
    {
      public:
        static HSI2xCalData &reference(
          Core::InstrumentInfo const &info,
          int calMode = Core::InstrCal::PREVIOUS_CALMODE,
          bool isForceReload = false,
          bool loadXml = false,
          bool rstCalStruct = false,
          std::string const & loadFromFileName = "");
        double getCalDataRevision() const;
        void savePatGenModuleData(Core::InstrumentInfo const &info);

        // Function to write software cal file data to hw for precal purposes.
        void writePreCalDatatoHw(Core::HWContext &hwc, Core::CalData::Element const &element, HSI2xPreCalBlocksID calId);

        FactoryCalHSI2X factoryCal;

      private:
        HSI2xCalData(const Core::InstrumentInfo&, bool loadXml);
        ~HSI2xCalData();

        //Disallow copies of any kind
        HSI2xCalData(HSI2xCalData const &);
        HSI2xCalData &operator=(HSI2xCalData const &);
    };

    class HSIxCalDataUtil {
      public:
        unsigned int convertTwosComplement(double coeff, double lsb, unsigned int usedBits);

        virtual ~HSIxCalDataUtil();
        static HSIxCalDataUtil *getInstance();

      private:
        // Disallow copies, and allow only the getInstance member function to
        // create the singleton instance.
        HSIxCalDataUtil()  {};
        HSIxCalDataUtil(const HSIxCalDataUtil&);
        HSIxCalDataUtil & operator=(const HSIxCalDataUtil&);
    };

    // The map(s) indicates whether the warning message has been printed for the
    // given HSI2x slot.
    typedef std::map<int, bool> coeffWarningPrinted;

    class InitCoeffWarning 
    {
      public:
        static coeffWarningPrinted& x0();
        static coeffWarningPrinted& x1();
        static coeffWarningPrinted& x2();
        static coeffWarningPrinted& x3();
     };
   } //Helios
} //LTXC
