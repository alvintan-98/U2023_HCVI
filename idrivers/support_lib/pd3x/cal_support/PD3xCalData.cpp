//
// PD3CalData.cpp
//
// The classes declared here provide access to the calibration data
// for one PD3 board through the Unison XML infrastructure
//

// TODO:  Replace nullProgrammers with HwProgrammers

//#define CHARACTERIZER_DEBUG
//#define GEN_UNIQUE_CAL_VALUES

#include "PD3xCalData.h"
#include "XDB/Phoenix/derived/registers/PHX_PD3x.h"
#include "core/testerbus/resource/RsrcItemIter.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"            // for getHWContext()
#include "instrument_generic/generic/Instrument.h"
#include "core/testerbus/hwaccess/HWContext.h"
#include "SPIutil.h"

#include <iomanip>
#include <mutex>
#include <cmath>

using namespace LTXC;
using namespace LTXC::PHX_PD3x;
using namespace std;
using namespace LTXC::PHX_PD3x::SEG1::PD3;

namespace {
    // Singleton pattern for thread safety and destruction safety:
    std::recursive_mutex &mtx() {
    static std::recursive_mutex *instance(new std::recursive_mutex);
    return *instance;
    }

    // This limits the tester to config to all PD3x, no mixing
    // allowed.  If you need mixed board types, put maxChannels in the
    // PD3xCalData class, and make it accessible to nested classes.
    unsigned const maxChannels = MAX_CHANNELS_PER_BOARD;

    // CalData revision id. Attached to calFile, along with the SW release ID used for calibration.
    double const calDataRevision(0.1);

    Core::CalData::Attribute const aFmtPerPin       (Core::InstrCal::getFormatAttrName(), "per pin");
    Core::CalData::Attribute const aFmtPer8Pin      (Core::InstrCal::getFormatAttrName(), "per 8 pins");
    Core::CalData::Attribute const aFmtPerBoard     (Core::InstrCal::getFormatAttrName(), "per Board");
    Core::CalData::Attribute const aFmtPerVrangeAdc (Core::InstrCal::getFormatAttrName(), "per adc vrange");
    Core::CalData::Attribute const aFmtPerVrange    (Core::InstrCal::getFormatAttrName(), "per vrange");
    Core::CalData::Attribute const aFmtPerIrange    (Core::InstrCal::getFormatAttrName(), "per irange");
    Core::CalData::Attribute const aFmtPerLoad      (Core::InstrCal::getFormatAttrName(), "per load");
    Core::CalData::Attribute const aFmtPerResistor  (Core::InstrCal::getFormatAttrName(), "per resistor");
    // ADC has 4 voltage ranges (with LP = low-precision).  All other cal
    // elements have 2 voltage ranges.
    Cosmos::PooledString const vrangeNamesAdcRail0("r12p5V,r6p25V");
    Cosmos::PooledString const vrangeNamesAdcRail1("rLP,r25V");
    Cosmos::PooledString const vrangeNames("r12p5V,r25V");
    Cosmos::PooledString const irangeNames("r4uA,r40uA,r400uA,r4mA");
    Cosmos::PooledString const resistorNames("r953k,r200k,r47p5k,r10p2k,r2p37k,r499,r100,r200");

    double const C2CalCoeffDefaultl[2] = {0.0, 1.0};
    Cosmos::ConstArrayOfDouble const C2CalCoeffDefault(C2CalCoeffDefaultl, 2, false);
    double const C4CalCoeffDefaultl[Core::InstrCal::COEFF_MAX] = {0.0, 1.0, 0.0, 0.0};
    Cosmos::ConstArrayOfDouble const C4CalCoeffDefault(C4CalCoeffDefaultl, Core::InstrCal::COEFF_MAX, false);
    double const CmrrCalCoeffDefaultl[Core::InstrCal::COEFF_MAX] = {0.0, 0.0, 0.0, 0.0};
    Cosmos::ConstArrayOfDouble const CmrrCalCoeffDefault(CmrrCalCoeffDefaultl, Core::InstrCal::COEFF_MAX, false);
    // See tables 32-36 in the Triton/Mt Evans data sheet.  Zero is the
    // default value for all 5 calibrated DAC bits.
    int const MdacCalCoeffDefaultl[5] = {0, 0, 0, 0, 0};
    Cosmos::ConstArrayOfInt const MdacCalCoeffDefault(MdacCalCoeffDefaultl, 5, false);
    int const MdacLSBCalCoeffDefaultl[2] = {23, 23}; //default values specified by Mt. Evans specs typcial value
    Cosmos::ConstArrayOfInt const MdacLSBCalCoeffDefault(MdacLSBCalCoeffDefaultl, 2, false);
    int const MDacLUTCoeffNum(2048);

    double const ResistorDefault[] = {
        953000.0,
        200000.0,
        47500.0,
        10200.0,
        2370.0,
         499.0,
         100.0,
         200.0,
    };
    unsigned const LOAD_MAX = sizeof(ResistorDefault) / sizeof(ResistorDefault[0]);


    double const rail0MvLsbs[]   = {ADC_CAL_CALDAT_LSB_arr[0], ADC_CAL_CALDAT_LSB_arr[1]};
    double const rail0MiLsbs[]   = {ADC_CAL_CALDAT_LSB_arr[2], ADC_CAL_CALDAT_LSB_arr[3], ADC_CAL_CALDAT_LSB_arr[4], ADC_CAL_CALDAT_LSB_arr[5]};
    double const rail0CmrrLsbs[] = {ADC_CAL_CALDAT_LSB_arr[6], ADC_CAL_CALDAT_LSB_arr[7], ADC_CAL_CALDAT_LSB_arr[8], ADC_CAL_CALDAT_LSB_arr[9]};

    double const rail1MvLsbs[]   = {ADC_CAL_CALDAT_LSB_arr[0] * 2.0, ADC_CAL_CALDAT_LSB_arr[0]};
    double const rail1MiLsbs[]   = {ADC_CAL_CALDAT_LSB_arr[2], ADC_CAL_CALDAT_LSB_arr[3], ADC_CAL_CALDAT_LSB_arr[4], ADC_CAL_CALDAT_LSB_arr[5]};
    double const rail1CmrrLsbs[] = {ADC_CAL_CALDAT_LSB_arr[6], ADC_CAL_CALDAT_LSB_arr[7], ADC_CAL_CALDAT_LSB_arr[8], ADC_CAL_CALDAT_LSB_arr[9]};

    double const FvLsbs[]   = {PE_CAL_VAL_LSB_arr[1], PE_CAL_VAL_LSB_arr[1]};
    double const VrefLsbs[] = {PE_CAL_VAL_LSB_arr[1], PE_CAL_VAL_LSB_arr[1]};
    double const VchLsbs[]  = {PE_CAL_VAL_LSB_arr[1], PE_CAL_VAL_LSB_arr[1]};
    double const VclLsbs[]  = {PE_CAL_VAL_LSB_arr[1], PE_CAL_VAL_LSB_arr[1]};
    double const IsnkLsbs[] = {PE_CAL_VAL_LSB_arr[0], PE_CAL_VAL_LSB_arr[0]};
    double const IsrcLsbs[] = {PE_CAL_VAL_LSB_arr[0], PE_CAL_VAL_LSB_arr[0]};
    double const IcpLsbs[]  = {PE_CAL_VAL_LSB_arr[0], PE_CAL_VAL_LSB_arr[0]};
    double const IcnLsbs[]  = {PE_CAL_VAL_LSB_arr[0], PE_CAL_VAL_LSB_arr[0]};
    double const VohLsbs[]  = {PE_CAL_VAL_LSB_arr[1], PE_CAL_VAL_LSB_arr[1]};
    double const VolLsbs[]  = {PE_CAL_VAL_LSB_arr[1], PE_CAL_VAL_LSB_arr[1]};

    double const maxPmuCalRegIntCoeff =   32767;
    double const minPmuCalRegIntCoeff =  -32768;
    double const maxPmuCalRegIntGain =    65535;
    double const maxAdcCalRegIntCoeff =  262143;
    double const minAdcCalRegIntCoeff = -262144;
    double const maxAdcCalRegIntGain =   524287;

/* How to scale the coefficients, adapted from an explanation by Howard
 * Maassen.
 * C0, C1, C2, C3 are coefficients for a 3rd order polynomial cal.
 * Val_corrected = C0 + val_measured * C1 + val_measured^2 * C2 + val_measured^3 * C3
 * (and in the case of measure current cal only, also add (FV * CMRR)
 *
 * This formula is easy when everything is in direct floating point numbers
 * and that is how the cal routine will process the cal data and generate the
 * coefficients for the cal file.  However eventually you have to load them
 * into fpga registers, typically 18 bit, so you have to scale each floating
 * point number by some LSB.
 *
 * C0 is the basic LSB of the ADC.  Technically 25V/((2^18)-1) although we often
 * simplify this to 25V/2^18  were 25V is the full scale range which gets us
 * LSB = 95.367uV.
 *
 * C1 is an 18 bit gain number where
 *   0x00000 = gain 0.00000
 *   0x20000 = gain 1.00000
 *   0x3FFFF = gain 2 (actually 1.99999)
 * So we can say the gain LSB is 1 divided by 1^17 or 7.62939 e-6  ( no units)
 *
 * C2 and C3 are typically small numbers so both the cal loader and the FPGA have
 * to do similar processing (scaling/shifting)  to get them into the internal
 * math registers properly.
 *
 * The general idea is that first you deal with the HW LSB (eg C0 LSB)  and then
 * you shift it (scale it) by the appropriate factor so is fits in the 18 bit.
 *
 * C2 is first multiplied by C0_LSB and then multiplied by 2^34.
 * C3 is first multiplied by C0_LSB^2 and then multiplied by 2^51.
 *
 * So in effect:
 * C0_LSB= FS/2^18      ( Units are Volts or Amps)
 * C1_LSB=1/2^17   ( No units, just gain)
 * C2_LSB=1/(2^34*C0_LSB)  ( units are ?? )
 * C3_LSB=1/(2^51*C0_LSB^2)  ( units are ??)
 *
 * Note that the scaling factors 2^34 and 2^51 are chosen to avoid losing
 * significant bits in the FPGA math.   These scaling factors may change if
 * the FPGA math changes.
 */

    // Convert floating-point coefficients to interger.
    // Clamps the result based on the min and max values passed as args
    // and return resulting interger.
    int convertFpToIntCoeffs(double fpCoeff, double clsb, int minIntVal, int maxIntVal)
    {
        int result(0);
        int intCoeff(0);

        intCoeff = lround(fpCoeff / clsb);
        
        if (intCoeff < minIntVal)
            result = minIntVal;
        else if (intCoeff > maxIntVal)
            result = maxIntVal;
        else
            result = intCoeff;


#ifdef CHARACTERIZER_DEBUG

        if (intCoeff < minIntVal || intCoeff > maxIntVal) {
            std::cout << "ERROR::Interger coefficient overflows calibration register ==>"
                      << " Coeff = " << fpCoeff << std::hex << " intCoeff = 0x" << intCoeff << std::dec
                      << std::endl;
        }
#endif

        return result;
    }

    // Convert floating-point coefficients as saved in the cal file to the
    // fixed point integer coefficients used by the PD3x FPGA.
    // Algorithm as explained above.
    // Args
    //   valAddr        - MV0, MI0, etc.  Determines which LSB value to use.
    //   rangeIdx       - 0 or 1 for MV, 0 - 3 for MI and CMRR
    //   rail           - 0 or 1 (low or high Voltage rail)
    //   c0, c1, c2, c3 - the four floating-point coefficients (input)
    //   c0int, etc.    - the four integer coefficients (output)
    //
    // Note: for CMRR, there is a single coefficient, and the value is
    // assigned to c0 here, although it is applied as c1 (gain correction)
    // when used in the FPGA.
    // Note:  this currently works only for ADC_CAL hydrant.
    //
    // Return
    //   true for success, false for arithmetic error
    // TODO:  move this inside class AdcHwAccess
    bool convertAdcFpToIntCoeffs(int valAddr, int numCoeff,
         unsigned rangeIdx, unsigned rail,
         double c0, double c1, double c2, double c3,
         int &c0int, int &c1int, int &c2int, int &c3int)
    {
        double c0lsb = 0.0;
        double c1lsb = 0.0;
        double c2lsb = 0.0;
        double c3lsb = 0.0;

        unsigned offset = 0;
        unsigned multiplier = 4;
        if (numCoeff == 1)
            multiplier = 1; // CMRR 
        offset = valAddr + (rangeIdx * multiplier);
        switch (offset) {
        case 0:   // Rail0MV0
            c0lsb = rail0MvLsbs[0]; break;
        case 4:   // Rail0MV1
            c0lsb = rail0MvLsbs[1]; break;
        case 8:   // Rail0MI4uA
            c0lsb = rail0MiLsbs[0]; break;
        case 12:  // Rail0MI40uA
            c0lsb = rail0MiLsbs[1]; break;
        case 16:  // Rail0MI400uA
            c0lsb = rail0MiLsbs[2]; break;
        case 20:  // Rail0MI4mA
            c0lsb = rail0MiLsbs[3]; break;
        case 24:  // Rail0MICMRR4uA
            c0lsb = rail0CmrrLsbs[0]; break;
        case 25:  // Rail0MICMRR40uA
            c0lsb = rail0CmrrLsbs[1]; break;
        case 26:  // Rail0MICMRR400uA
            c0lsb = rail0CmrrLsbs[2]; break;
        case 27:  // Rail0MICMRR4mA
            c0lsb = rail0CmrrLsbs[3]; break;
        case 28:   // Rail1MV0
            c0lsb = rail1MvLsbs[0]; break;
        case 32:   // Rail1MV1
            c0lsb = rail1MvLsbs[1]; break;
        case 36:   // Rail1MI4uA
            c0lsb = rail1MiLsbs[0]; break;
        case 40:  // Rail1MI40uA
            c0lsb = rail1MiLsbs[1]; break;
        case 44:  // Rail1MI400uA
            c0lsb = rail1MiLsbs[2]; break;
        case 48:  // Rail1MI4mA
            c0lsb = rail1MiLsbs[3]; break;
        case 52:  // Rail1MICMRR4uA
            c0lsb = rail1CmrrLsbs[0]; break;
        case 53:  // Rail1MICMRR40uA
            c0lsb = rail1CmrrLsbs[1]; break;
        case 54:  // Rail1MICMRR400uA
            c0lsb = rail1CmrrLsbs[2]; break;
        case 55:  // Rail1MICMRR4mA
            c0lsb = rail1CmrrLsbs[3]; break;
        default:
#ifdef DEBUG
            cout << "Warning:  unhandled case in file "
                 << __FILE__ << " line " << __LINE__ << endl;
#endif
            break;
        }
        if ((c0lsb == 0) || (fabs(c0lsb < 1e-99))) {
            // Avoid divide by zero, and display the message only in debug
            // builds.
            cout << "Avoiding divide by zero in " << __FILE__ << " line " << __LINE__ << ".  ";
            cout << "Possible incorrect coefficients?" << endl;
            return false;
        }
        if (numCoeff > 1) {
            c1lsb = 1.0 / ((pow(2.0, 18)));
            c2lsb = 1.0 / ((pow(2.0, 36) * c0lsb));
            c3lsb = 1.0 / ((pow(2.0, 54) * (c0lsb*c0lsb)));
        }
#ifdef CHARACTERIZER_DEBUG
        cout << __func__ << endl;
        cout << "c0lsb = " << c0lsb ;
        if (numCoeff > 1) {
            cout << " c1lsb = " << c1lsb ;
            cout << " c2lsb = " << c2lsb ;
            cout << " c3lsb = " << c3lsb ;
        }
        cout << endl;
        cout << "c0lsb scaled = " << c0lsb ;
        if (numCoeff > 1) {
            cout << " c1lsb scaled = " << c1lsb ;
            cout << " c2lsb scaled = " << c2lsb ;
            cout << " c3lsb scaled = " << c3lsb ;
        }
        cout << endl;
#endif

        c0int = convertFpToIntCoeffs(c0, c0lsb, minAdcCalRegIntCoeff, maxAdcCalRegIntCoeff);
        if (numCoeff > 1) {
            c1int = convertFpToIntCoeffs(c1, c1lsb, 0, maxAdcCalRegIntGain);
            c2int = convertFpToIntCoeffs(c2, c2lsb, minAdcCalRegIntCoeff, maxAdcCalRegIntCoeff);
            c3int = convertFpToIntCoeffs(c3, c3lsb, minAdcCalRegIntCoeff, maxAdcCalRegIntCoeff);
        }
#ifdef CHARACTERIZER_DEBUG
        cout << "c0int = " << c0int ;
        if (numCoeff > 1) {
            cout << " c1int = " << c1int ;
            cout << " c2int = " << c2int ;
            cout << " c3int = " << c3int ;
        }
        cout << endl;
#endif

        return true;
    }  // convertAdcFpToIntCoeffs

    // Hardware Programmer class definitions.  The Hardware Programmer classes
    // are responsible for writing the cal values to the correct hardware
    // registers, and converting floating point numbers to the format expected
    // by the FPGA.
    //
    // The following class is to program the ADC_CAL hydrant with the data from
    // the cal data structure
    class AdcHwAccess : public Core::InstrCal::HwProgrammer
    {
        public:
            AdcHwAccess(char const *name,            // unique string name
                        unsigned int funcAddr,       // funcAddr - pointer register
                        unsigned int funcData,       // funcData - data register (hydrant)
                        unsigned int valAddr,        // valAddr  - offset within hydrant
                        unsigned int valDataMask,    // data mask (e.g. 0x3FF)
                        unsigned int valDataOffset,  // offset (# bits to shift left)
                        unsigned int nCoeff,         // number of coefficients
                        unsigned int rail,           // power rail 0 or 1
                        double const * lsb) :        // bit weights (gain and offset)
                HwProgrammer(name), funcAddr(funcAddr), funcData(funcData), valAddr(valAddr),
                valDataMask(valDataMask), valDataOffset(valDataOffset), numCoeff(nCoeff),
                lsb(lsb) {}
            virtual ~AdcHwAccess() {}

            unsigned const getMaxRange(int rail) const
            {
                unsigned maxRange = ADC_VRANGE_MAX_RAIL0;
                switch (valAddr) {
                case 0:
                case 4:
                    // MV rail0 has 2 voltage ranges
                    maxRange = ADC_VRANGE_MAX_RAIL0; break;
                case 8:
                case 12:
                case 16:
                case 20:
                case 24:
                case 25:
                case 26:
                case 27:
                    // Measure current and CMRR has 4 ranges on rail0
                    maxRange = MI_RANGE_MAX; break;
                case 28:
                case 32:
                    maxRange = ADC_VRANGE_MAX_RAIL1; break;
                case 36:
                case 40:
                case 44:
                case 48:
                case 52:
                case 53:
                case 54:
                case 55:
                    // Measure current and CMRR has 4 ranges on rail1
                    maxRange = MI_RANGE_MAX; break;
                default:
#ifdef DEBUG
                    cout << "Warning:  unhandled case in file "
                         << __FILE__ << " line " << __LINE__ << endl;
#endif
                    break;
                };
                return maxRange;
            }


            // Per request from Hossein and Howard, explicitly write default
            // cal values to the appropriate hardware registers.  "The inhibit
            // bits affect too many cal coeff functions at once, cannot be
            // used effectively during diag Cal, and create uncertainty since
            // they allow actual cal to stay on the firmware register." The
            // writeDefaultsToHw method does not explicitly set the inhibit
            // bits in ADC_CAL_MODE, so unless modified using the debug tools,
            // they should always stay in their reset state, which is "cal
            // enabled."
            void writeDefaultsToHw(Core::HWContext &hwc)  // AdcHwAccess::
            {
#ifdef CHARACTERIZER_DEBUG
                cout.precision(5);
                cout << __func__ << " " <<  getName() << endl;
#endif
                Core::Register &reg(hwc.getRegister());
                bool isMiCmrr = false;
                if (numCoeff == 1)
                    isMiCmrr = true;
                for(Core::RsrcItemIter rItr(hwc.getResource()); !rItr.atEnd(); ++rItr) {
                    reg.setResource(rItr.getFirstResourceItem());
                    Core::Register &reg(hwc.getRegister());
                    reg.write(funcAddr, valAddr);//auto-increment
                    for (unsigned rngIdx(0); rngIdx < getMaxRange(rail); ++rngIdx) {
                        for (int idx(0); idx < Core::InstrCal::COEFF_MAX; ++idx) {
                            double coeffs[5] = {0, 0, 0, 0, 0};
                            int   iCoeffs[5] = {0, 0, 0, 0, 0};
                            if (isMiCmrr && (idx > 0))
                                break;
#ifdef GEN_UNIQUE_CAL_VALUES
                            int chan = rItr.getInstrRelativeId();
                            coeffs[0] = (rail * 100) * (rngIdx * 10) * (chan * 1e-6);   // 1 uV (or uA) per channel
                            if (!isMiCmrr) {
                                coeffs[1] = C4CalCoeffDefault[1];
                                coeffs[2] = (rail * 100) * (rngIdx * 10) * (chan * 1e-9);   // 1 nV  per channel
                                coeffs[3] = (rail * 100) * (rngIdx * 10) * (chan * 1e-12);   // 1 pV  per channel
                            }
#else
                            coeffs[0] = C4CalCoeffDefault[0];
                            if (!isMiCmrr) {
                                coeffs[1] = C4CalCoeffDefault[1];
                                coeffs[2] = C4CalCoeffDefault[2];
                                coeffs[3] = C4CalCoeffDefault[3];
                            }
#endif
                            convertAdcFpToIntCoeffs(valAddr, numCoeff, rngIdx, rail,
                                 coeffs[0],   coeffs[1],  coeffs[2],  coeffs[3],
                                 iCoeffs[0], iCoeffs[1], iCoeffs[2], iCoeffs[3]);
                            reg.write(funcData, iCoeffs[idx]);
#ifdef CHARACTERIZER_DEBUG
                            cout << "  wr 0x" << hex << funcData << ", value: 0x" << iCoeffs[idx] << dec << ", Pointer: "
                                      << reg.read(funcAddr) - 1 << " Rng[" << rngIdx << "] Idx[" << idx << "]"
                                      << ", AdcHwAccess[" << setw(2) << (*rItr) << "]" << endl;
#endif
                        }
                    }  // rngIdx
                }  // rItr
#ifdef CHARACTERIZER_DEBUG
                Core::Resource rsrc("PD3x");
                for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr)
                {
                    Core::Resource const &chanRsrc(*rItr);
                    reg.setResource(chanRsrc);
                    cout << "rd: 0x" << hex << funcData << " Addr:" << valAddr << dec
                              << ", " << "Read[" << setw(2) << chanRsrc << "]:" << endl;
                    reg.write(funcAddr, valAddr);//auto-increment
                    for (unsigned rng = 0; rng < getMaxRange(rail); rng++) {
                        for (int idx(0); idx < Core::InstrCal::COEFF_MAX; ++idx) {
                            unsigned int const value(reg.read(funcData) & valDataMask);
                            cout << "Rng[" << rng << "][" << idx << "]=0x" << hex << value << dec << endl;
                        }
                    }
                }
#endif
           }  // writeDefaultsToHw

            void writeDataToHw(Core::HWContext &hwc, Core::CalData::Element const &element)  // AdcHwAccess::
            {
#ifdef CHARACTERIZER_DEBUG
                cout.precision(5);
                cout << __func__ << " " << getName() << endl;
#endif
                Core::Register &reg(hwc.getRegister());
                bool isMiCmrr = false;
                if (numCoeff == 1)
                    isMiCmrr = true;
                for(Core::RsrcItemIter rItr(hwc.getResource()); !rItr.atEnd(); ++rItr) {
                    reg.setResource(rItr.getFirstResourceItem());
                    Core::Register &reg(hwc.getRegister());
                    //TODO: Disable Adc cal inhibit code commented out until ADC_CAL register problem is resolved.
                    //unsigned int enableBits;
                    // Enable Vmeas, Imeas, and Imeas CMRR.
                    //enableBits = ADC_CAL_MODE_ADC_CAL_INH_WE    | 0 |
                                 //ADC_CAL_MODE_ADC_CAL_CM_INH_WE | 0 ;

                    unsigned chan = rItr.getInstrRelativeId();
                    reg.write(funcAddr, valAddr);  //auto-increment
#ifdef CHARACTERIZER_DEBUG
                    cout << "  wr " << hex << "funcAddr = 0x" << funcAddr << ", valAddr = 0x" << valAddr << endl;
#endif
                    for (unsigned rngIdx(0); rngIdx < getMaxRange(rail); ++rngIdx) {
                        Core::CalData::Element const &dataElem(element[rngIdx][chan]);
                        for (int idx(0); idx < Core::InstrCal::COEFF_MAX; ++idx) {
                            double coeffs[5] = {0, 0, 0, 0, 0};
                            int   iCoeffs[5] = {0, 0, 0, 0, 0};
                            if (isMiCmrr && (idx > 0))
                                break;
                            coeffs[0] = dataElem.getD(0);
                            if (!isMiCmrr) {
                                coeffs[1] = dataElem.getD(1);
                                coeffs[2] = dataElem.getD(2);
                                coeffs[3] = dataElem.getD(3);
                            }
                            convertAdcFpToIntCoeffs(valAddr, numCoeff, rngIdx, rail,
                                 coeffs[0],   coeffs[1],  coeffs[2],  coeffs[3],
                                 iCoeffs[0], iCoeffs[1], iCoeffs[2], iCoeffs[3]);
                            reg.write(funcData, iCoeffs[idx]);
#ifdef CHARACTERIZER_DEBUG
                            cout << "  wr 0x" << hex << funcData << ", value: 0x" << iCoeffs[idx] << dec << ", Pointer: "
                                      << reg.read(funcAddr) - 1 << " Rng[" << rngIdx << "] Idx[" << idx << "]"
                                      << ", AdcHwAccess[" << setw(2) << (*rItr) << "]" << endl;
#endif
                        }
                    }
                    //reg.write(ADC_CAL_MODE, enableBits); // Enable Cal per Channel
                }
#ifdef CHARACTERIZER_DEBUG
                Core::Resource rsrc("PD3x");
                for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr)
                {
                    Core::Resource const &chanRsrc(*rItr);
                    reg.setResource(chanRsrc);
                    cout << "rd: 0x" << hex << funcData << " Addr:" << valAddr << dec
                              << ", " << "Read[" << setw(2) << chanRsrc << "]:" << endl;
                    reg.write(funcAddr, valAddr);//auto-increment
                    for (unsigned rng = 0; rng < getMaxRange(rail); rng++) {
                        for (int idx(0); idx < Core::InstrCal::COEFF_MAX; ++idx) {
                            unsigned int const value(reg.read(funcData) & valDataMask);
                            cout << "Rng[" << rng << "][" << idx << "]=0x" << hex << value << dec << endl;
                        }
                    }
                }
#endif
           } // writeDataToHw


        private:
            unsigned int const funcAddr, funcData;
            unsigned int const valAddr, valDataMask, valDataOffset;
            unsigned int numCoeff;
            unsigned int rail;  // 0 or 1, AKA mode0 or mode1
            double const * const lsb;
    };


//                                                                                       valAddr
//                                           name            func_addr       func_data     PTR     valDataMask            valDataOffset       #Coeff rail            lsb
//                                  --------------------   -------------    -----------   ----   ----------------   -----------------------   ------ ----  --------------------
    AdcHwAccess rail0MvHwProgr       ("ADC_CAL{0-7}",        ADC_CAL_P,       ADC_CAL,        0,   ADC_CAL_CALDAT,   ADC_CAL_CALDAT_OFFSET,     4,     0,   rail0MvLsbs);
    AdcHwAccess rail0MiHwProgr       ("ADC_CAL{8-23}",       ADC_CAL_P,       ADC_CAL,        8,   ADC_CAL_CALDAT,   ADC_CAL_CALDAT_OFFSET,     4,     0,   rail0MiLsbs);
    AdcHwAccess rail0CmrrHwProgr     ("ADC_CAL{24-27}",      ADC_CAL_P,       ADC_CAL,       24,   ADC_CAL_CALDAT,   ADC_CAL_CALDAT_OFFSET,     1,     0,   rail0CmrrLsbs);

    AdcHwAccess rail1MvHwProgr       ("ADC_CAL{28-35}",      ADC_CAL_P,       ADC_CAL,       28,   ADC_CAL_CALDAT,   ADC_CAL_CALDAT_OFFSET,     4,     1,   rail1MvLsbs);
    AdcHwAccess rail1MiHwProgr       ("ADC_CAL{36-51}",      ADC_CAL_P,       ADC_CAL,       36,   ADC_CAL_CALDAT,   ADC_CAL_CALDAT_OFFSET,     4,     1,   rail1MiLsbs);
    AdcHwAccess rail1CmrrHwProgr     ("ADC_CAL{52-55}",      ADC_CAL_P,       ADC_CAL,       52,   ADC_CAL_CALDAT,   ADC_CAL_CALDAT_OFFSET,     1,     1,   rail1CmrrLsbs);


// TODO:  move to SPIutil.h
enum PD3xPmuCmdRsrcAddr {

    PMU_CH_CONFIG_RA          = 0x0, //Reg = 1, Cent = 0,  
    PMU_MON_SCALE_SHIFT_RA    = 0x3, //Reg = 1, Cent = 0,
    PMU_MON_SRC_SEL_RA        = 0x4, //Reg = 1, Cent = 0,
    PMU_EXT_FORCE_SENSE_RA    = 0x5, //Reg = 1, Cent = 0,
    PMU_UPPER_DAC_BIT_CAL_RA  = 0x5, //Reg = 1, Cent = 1,
    PMU_MID_DAC_BIT_CAL_RA    = 0x6, //Reg = 1, Cent = 1,
};

// Build a register value field for the Master DAC bits in the PEIC.
// Args
//   selDacBit - which of the 5 DAC MSBs to build (11-15)
//   data      - 2s-comp integer cal value to convert
// Return - cal value shifted, masked and converted to sign-magnitude
// representation for the appropriate PEIC register.
unsigned setPmuDacBitCal(int const selDacBit, int const dacBitCalData)
{
    using namespace LTXC::PHX_PD3x::SEG1::PD3;

    //int cmdDacBitCal(0);
    int dacBitCalMask(0);
    int dacBitCalOffset(0);
    int dacBitCalWE(0);
    int maxLsbValue(0);
    int smrSignBit(0);


    switch (selDacBit) {
        case 15:
            //cmdDacBitCal = SPIutil::buildPmuCmd(PMU_WRITE, PMU_PARALLEL, PMU_REGISTER, PMU_CENTRAL, 0, PMU_UPPER_DAC_BIT_CAL_RA);
            dacBitCalWE = 1 << 6 ;
            dacBitCalOffset = 0;
            dacBitCalMask = 0x3F;
            maxLsbValue = 93;
            smrSignBit = 0x20;  // SMR = sign-magnitude representation
            break;
        case 14:
            //cmdDacBitCal = PD3xDcvUtil::buildPmuCmd(PMU_WRITE, PMU_PARALLEL, PMU_REGISTER, PMU_CENTRAL, 0, PMU_UPPER_DAC_BIT_CAL_RA);
            dacBitCalWE = 1 << 12;
            dacBitCalOffset = 7;
            dacBitCalMask = 0x1F;
            maxLsbValue = 45;
            smrSignBit = 0x10;
            break;
        case 13:
            //cmdDacBitCal = PD3xDcvUtil::buildPmuCmd(PMU_WRITE, PMU_PARALLEL, PMU_REGISTER, PMU_CENTRAL, 0, PMU_MID_DAC_BIT_CAL_RA);
            dacBitCalWE = 1 << 4;
            dacBitCalOffset = 0;
            dacBitCalMask = 0xF;
            maxLsbValue = 21;
            smrSignBit = 0x8;
            break;
        case 12:
            //cmdDacBitCal = PD3xDcvUtil::buildPmuCmd(PMU_WRITE, PMU_PARALLEL, PMU_REGISTER, PMU_CENTRAL, 0, PMU_MID_DAC_BIT_CAL_RA);
            dacBitCalWE = 1 << 8;
            dacBitCalOffset = 5;
            dacBitCalMask = 0x7;
            maxLsbValue = 9;
            smrSignBit = 0x4;
            break;
        case 11:
            //cmdDacBitCal = PD3xDcvUtil::buildPmuCmd(PMU_WRITE, PMU_PARALLEL, PMU_REGISTER, PMU_CENTRAL, 0, PMU_MID_DAC_BIT_CAL_RA);
            dacBitCalWE = 1 << 11;
            dacBitCalOffset = 9;
            dacBitCalMask = 0x3;
            maxLsbValue = 3;
            smrSignBit = 0x2;
            break;
        default:
            cout << "Warning:  Unexpected DAC bit specified, " << __FILE__ << ", " << __LINE__ << endl;
            break;
    }

    unsigned dacBitCalWrite(0);
    int tmp = dacBitCalData;

    // Master DAC cal bits in the PEIC have a bit weight of 3 LSB (relative to
    // the DAC Vforce value).  Values from the cal file are expressed relative
    // to 1 LSB, so the rounding used here re-scales them to the closest 3 LSB
    // integer.
    if (tmp < 0) {
        tmp *= -1;
        if (tmp > maxLsbValue)
            tmp = maxLsbValue;
        dacBitCalWrite = ((tmp + 1)/3); //make values resulting in .66666 to move to the next whole number
        dacBitCalWrite |= smrSignBit; //add negative sign
    } else {
        if (tmp > maxLsbValue)
            tmp = maxLsbValue;
        dacBitCalWrite = (tmp + 1)/3; //make values resulting in .66666 to move to the next whole number
    }
    unsigned cmdDacBitCalData = dacBitCalWE | ((dacBitCalWrite & dacBitCalMask) << dacBitCalOffset);

#if 0
    std::cout << "Slot: " << slot
        << " chan: " << chan
        << " DAC Bit: " << selDacBit
        << " raw cal value: " << ((defaultCal) ? 0 : dacBitCalData[slot][chan])
        << " cal value: " << std::hex << dacBitCalWrite << std::dec
        << std::endl;

#endif
    return cmdDacBitCalData;
}


// Convert floating-point coefficients as saved in the cal file to the
// fixed point integer coefficients used by the PD3x FPGA.
// Algorithm as explained in convertAdcFpToIntCoeffs.
// Args
//   valAddr        - MV0, MI0, etc.  Determines which LSB value to use.
//   rangeIdx       - 0 or 1 (rail select)
//   c0, c1, c2, c3 - the four floating-point coefficients (input)
//   c0int, etc.    - the four integer coefficients (output)
//
// Note:  this currently works only for PE_CAL hydrant.
//
// Return
//   true for success, false for arithmetic error
// TODO:  move this inside class PmuHwAccess
bool convertPmuFpToIntCoeffs(int valAddr, int numCoeff,
     unsigned rangeIdx,
     double c0, double c1, double c2, double c3,
     int &c0int, int &c1int, int &c2int, int &c3int)
{
    double c0lsb = 0.0;
    double c1lsb = 0.0;
    double c2lsb = 0.0;
    double c3lsb = 0.0;
    bool voltage = true;

    unsigned offset = 0;
    unsigned modeRangeOffset = pmuCalRailModeOffset/2;
    // range 1 starts at offset 80 in PE_CAL hydrant
    offset = valAddr%modeRangeOffset + (rangeIdx * pmuCalRailModeOffset);

    switch (offset) {
    case 0:
        c0lsb = FvLsbs[0]; break;
    case 4:
        c0lsb = VrefLsbs[0]; break;
    case 8:
        c0lsb = VchLsbs[0]; break;
    case 12:
        c0lsb = VclLsbs[0]; break;
    case 16:
        c0lsb = IsnkLsbs[0]; voltage = false; break;
    case 20:
        c0lsb = IsrcLsbs[0]; voltage = false; break;
    case 24:
        c0lsb = IcpLsbs[0]; voltage = false; break;
    case 28:
        c0lsb = IcnLsbs[0]; voltage = false; break;
    case 32:
        c0lsb = VohLsbs[0]; break;
    case 36:
        c0lsb = VolLsbs[0]; break;
    case 80:
        c0lsb = FvLsbs[1]; break;
    case 84:
        c0lsb = VrefLsbs[1]; break;
    case 88:
        c0lsb = VchLsbs[1]; break;
    case 92:
        c0lsb = VclLsbs[1]; break;
    case 96:
        c0lsb = IsnkLsbs[1]; voltage = false; break;
    case 100:
        c0lsb = IsrcLsbs[1]; voltage = false; break;
    case 104:
        c0lsb = IcpLsbs[1]; voltage = false; break;
    case 108:
        c0lsb = IcnLsbs[1]; voltage = false; break;
    case 112:
        c0lsb = VohLsbs[1]; break;
    case 116:
        c0lsb = VolLsbs[1]; break;
    default:
#ifdef DEBUG
        cout << "Warning:  unhandled case " << offset<< " in file "
             << __FILE__ << " line " << __LINE__ << endl;
#endif
        break;
    }
    if ((c0lsb == 0) || (fabs(c0lsb < 1e-99))) {
        // Avoid divide by zero, and display the message only in debug
        // builds.
        cout << "Avoiding divide by zero in " << __FILE__ << " line " << __LINE__ << ".  ";
        cout << "Possible incorrect coefficients?" << endl;
        return false;
    }
    c1lsb = 1.0 / ((pow(2.0, 15)));
    if (voltage) {
        c2lsb = 1.0 / ((pow(2.0, 31) * c0lsb));
        c3lsb = 1.0 / ((pow(2.0, 47) * (c0lsb*c0lsb)));
    }
    else {
        // TODO: rewrite this line when FS is updated to remove Triton
        c0lsb = PE_CAL_VAL_LSB_arr[2];
        c2lsb = 1.0 / ((pow(2.0, 30) * c0lsb));
        c3lsb = 1.0 / ((pow(2.0, 45) * (c0lsb*c0lsb)));
    }
#ifdef CHARACTERIZER_DEBUG
    cout << __func__ << endl;
    cout << "c0lsb = " << c0lsb ;
    if (numCoeff > 1) {
        cout << " c1lsb = " << c1lsb ;
        cout << " c2lsb = " << c2lsb ;
        cout << " c3lsb = " << c3lsb ;
    }
    cout << endl;
    cout << "c0lsb scaled = " << c0lsb ;
    if (numCoeff > 1) {
        cout << " c1lsb scaled = " << c1lsb ;
        cout << " c2lsb scaled = " << c2lsb ;
        cout << " c3lsb scaled = " << c3lsb ;
    }
    cout << endl;
#endif

    c0int = convertFpToIntCoeffs(c0, c0lsb, minPmuCalRegIntCoeff, maxPmuCalRegIntCoeff);
    if (numCoeff > 1) {
        c1int = convertFpToIntCoeffs(c1, c1lsb, 0, maxPmuCalRegIntGain);
        c2int = convertFpToIntCoeffs(c2, c2lsb, minPmuCalRegIntCoeff, maxPmuCalRegIntCoeff);
        c3int = convertFpToIntCoeffs(c3, c3lsb, minPmuCalRegIntCoeff, maxPmuCalRegIntCoeff);
    }
#ifdef CHARACTERIZER_DEBUG
    cout << "c0int = " << c0int ;
    if (numCoeff > 1) {
        cout << " c1int = " << c1int ;
        cout << " c2int = " << c2int ;
        cout << " c3int = " << c3int ;
    }
    cout << endl;
#endif
    return true;
}  // convertPmuFpToIntCoeffs


    // The following class is to program the PE_MSTR_DAC_LOOKUP hydrant with the data from
    // the cal data structure
    class MDacLUTHwAccess : public Core::InstrCal::HwProgrammer
    {
        public:
            MDacLUTHwAccess(char const *name,            // unique string name
                            unsigned int funcAddr,       // funcAddr - pointer register
                            unsigned int funcData,       // funcData - data register (hydrant)
                            unsigned int valAddr,        // valAddr  - offset within hydrant
                            unsigned int valDataMask,    // data mask (e.g. 0x3FF)
                            unsigned int valDataOffset,  // offset (# bits to shift left)
                            unsigned int nCoeff) :       // number of coefficients
                HwProgrammer(name), funcAddr(funcAddr), funcData(funcData), valAddr(valAddr),
                valDataMask(valDataMask), valDataOffset(valDataOffset), numCoeff(nCoeff) {}
            virtual ~MDacLUTHwAccess() {}

            void writeDefaultsToHw(Core::HWContext &hwc)
            {
                Core::Register &reg(hwc.getRegister());
                for(Core::RsrcItemIter rItr(hwc.getResource()); !rItr.atEnd(); ++rItr) {
                    unsigned int chan = rItr.getInstrRelativeId();
                    if ((chan % 8) != 0)
                        continue;

                    reg.setResource(rItr.getFirstResourceItem());
                    Core::Register &reg(hwc.getRegister());

                    //Enable the Lookup Table functionality and the set the starting address for the table entries.
                    unsigned int setFuncAddr = (PE_MSTR_DAC_LOOKUP_P_LU_EN_WE | PE_MSTR_DAC_LOOKUP_P_LU_EN) | (PE_MSTR_DAC_LOOKUP_P_ADR_WE | (valAddr << PE_MSTR_DAC_LOOKUP_P_ADR_OFFSET));
                    reg.write(funcAddr, setFuncAddr);

#ifdef CHARACTERIZER_DEBUG
                    cout << "  wr " << hex << "funcAddr = 0x" << funcAddr << ", valAddr = 0x" << valAddr << endl;
#endif

                    for (unsigned int idx(0); idx < numCoeff; ++idx) {
                        reg.write(funcData, idx);

#ifdef CHARACTERIZER_DEBUG
                        cout << "  wr 0x" << hex << funcData << ", value: 0x" << idx << ", Pointer: " << idx << ", MDacLUTHwAccess[" << setw(2) << (*rItr) << "]" << endl;
#endif
                    }
                }  // rItr
#ifdef CHARACTERIZER_DEBUG
                Core::Resource rsrc("PD3x");
                for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr) {
                    unsigned int chan = rItr.getInstrRelativeId();
                    if ((chan % 8) != 0)
                        continue;

                    Core::Resource const &chanRsrc(*rItr);
                    reg.setResource(chanRsrc);
                    cout << "rd: 0x" << hex << funcData << " Addr:" << valAddr << dec
                              << ", " << "Read[" << setw(2) << chanRsrc << "]:" << endl;

                    unsigned int setFuncAddr = PE_MSTR_DAC_LOOKUP_P_ADR_WE | (valAddr << PE_MSTR_DAC_LOOKUP_P_ADR_OFFSET);
                    reg.write(funcAddr, setFuncAddr);//auto-increment

                    for (unsigned int idx(0); idx < numCoeff; ++idx) {
                        unsigned int const value(reg.read(funcData) & valDataMask);

                        cout << hex << "[" << idx << "]=0x" << value << dec << endl;
                    }
                }
#endif
           }  // writeDefaultsToHw

           void writeDataToHw(Core::HWContext &hwc, Core::CalData::Element const &element)
           {
                Core::Resource rsrc(hwc.getResource());
                //int slotId = rsrc.getFirstResourceItem().getSlotId();
                Core::Instrument &instr = rsrc.getFirstResourceItem().getInstrument();
                Core::Register  &reg(hwc.getRegister());
                Core::RegisterBus &regBus(instr.getRegisterBusByIndex(1 /*seg1*/));
                reg.setRegisterBus(regBus);

                // Read the compliance mode
                unsigned int rail = (reg.read(CONTROL) & CONTROL_MODE) >> CONTROL_MODE_OFFSET;

                for(Core::RsrcItemIter rItr(hwc.getResource()); !rItr.atEnd(); ++rItr) {
                    unsigned int chan = rItr.getInstrRelativeId();
                    if ((chan % 8) != 0)
                        continue;

                    chan = chan / 8;
                    for (unsigned rngIdx(0); rngIdx < VRANGE_MAX; ++rngIdx) {
                        // Vrange.  Skip the inactive range.
                        if ((rail == 0 /*12.5V*/) && (rngIdx != 0))
                            continue;
                        if ((rail == 1 /*25V*/) && (rngIdx != 1))
                            continue;

                        Core::CalData::Element const &dataElem(element[rngIdx][chan]);

                        reg.setResource(rItr.getFirstResourceItem());
                        Core::Register &reg(hwc.getRegister());

                        //Enable the Lookup Table functionality and the set the starting address for the table entries.
                        unsigned int setFuncAddr = (PE_MSTR_DAC_LOOKUP_P_LU_EN_WE | PE_MSTR_DAC_LOOKUP_P_LU_EN) | (PE_MSTR_DAC_LOOKUP_P_ADR_WE | (valAddr << PE_MSTR_DAC_LOOKUP_P_ADR_OFFSET));
                        reg.write(funcAddr, setFuncAddr);

#ifdef CHARACTERIZER_DEBUG
                        cout << "  wr " << hex << "funcAddr = 0x" << funcAddr << ", valAddr = 0x" << valAddr << endl;
#endif

                        for (unsigned int idx(0); idx < numCoeff; ++idx) {
                            unsigned int mDacLUTVal (dataElem.getI(idx));
                            reg.write(funcData, mDacLUTVal);

#ifdef CHARACTERIZER_DEBUG
                            cout << "  wr 0x" << hex << funcData << ", value: 0x" << mDacLUTVal << ", Pointer: " << idx << ", MDacLUTHwAccess[" << setw(2) << (*rItr) << "]" << endl;
#endif
                        }
                    }
                }  // rItr
#ifdef CHARACTERIZER_DEBUG
                Core::Resource rsrc("PD3x");
                for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr) {
                    unsigned int chan = rItr.getInstrRelativeId();
                    if ((chan % 8) != 0)
                        continue;

                    Core::Resource const &chanRsrc(*rItr);
                    reg.setResource(chanRsrc);
                    cout << "rd: 0x" << hex << funcData << " Addr:" << valAddr << dec << " Rail Mode: " << rail
                              << ", " << "Read[" << setw(2) << chanRsrc << "]:" << endl;

                    unsigned int setFuncAddr = PE_MSTR_DAC_LOOKUP_P_ADR_WE | (valAddr << PE_MSTR_DAC_LOOKUP_P_ADR_OFFSET);
                    reg.write(funcAddr, setFuncAddr);//auto-increment

                    for (unsigned int idx(0); idx < numCoeff; ++idx) {
                        unsigned int const value(reg.read(funcData) & valDataMask);

                        cout << hex << "[" << idx << "]=0x" << value << dec << endl;
                    }
                }
#endif
           } // writeDataToHw

        private:
            unsigned int const funcAddr, funcData;
            unsigned int const valAddr, valDataMask, valDataOffset;
            unsigned int numCoeff;
    };  // MDacLUTHwAccess 

//                                                                                                   valAddr
//                                           name                func_addr             func_data       PTR        valDataMask               valDataOffset                #Coeff
//                                  --------------------   ---------------------   ------------------  ---  ----------------------   -----------------------------  ---------------- 
    MDacLUTHwAccess MDacLUTHwProgr  ("PE_MSTR_DAC_LOOKUP",  PE_MSTR_DAC_LOOKUP_P,  PE_MSTR_DAC_LOOKUP,  0,  PE_MSTR_DAC_LOOKUP_VAL,  PE_MSTR_DAC_LOOKUP_VAL_OFFSET,  MDacLUTCoeffNum);


    // The following class is to program the PE ASIC SPI registers for Master
    // DAC (1 per PE) with the integer data from the cal data structure
    class MDacHwAccess : public Core::InstrCal::HwProgrammer
    {
        public:
            MDacHwAccess(char const *name,            // unique string name
                        int par,                     // See buildPmuCmd for info
                        int reg,
                        int cent,
                        int chan,
                        int func,
                        int rsrc,
                        unsigned int mask,           // data mask (e.g. 0x3FF)
                        unsigned int shift,          // # bits to shift left
                        unsigned int nCoeff,         // number of coefficients
                        unsigned int rl,             // power rail 0 or 1, unused
                        double const * lsb) :        // bit weights (gain and offset)
                HwProgrammer(name), parallel(par), regBit(reg), central(cent),
                channel(chan), dacFunc(func), rsrcAddr(rsrc),
                valDataMask(mask), valDataOffset(shift), numCoeff(nCoeff),
                rail(rl), lsb(lsb) {}
            virtual ~MDacHwAccess() {}

            void writeDefaultsToHw(Core::HWContext &hwc)  // MDacHwAccess::
            {
#ifdef CHARACTERIZER_DEBUG
                cout.precision(5);
                cout << __func__ << " " <<  getName() << endl;
#endif
                for(Core::RsrcItemIter rItr(hwc.getResource()); !rItr.atEnd(); ++rItr) {
                    unsigned chan = rItr.getInstrRelativeId();
                    if ((chan % 8) != 0)
                        continue;
                    // Defaults are the same for all ranges, so skip the range
                    // loop.  Cannot do that for writeDataToHw, however.
                    {
                        int coeffs[5] = {0, 0, 0, 0, 0};
                        unsigned udata[5] = {0, 0, 0, 0, 0};
                        // Per agreement with Howard and Hossein,
                        // coeffs[0] = DAC D11, coeffs[1] = DAC D12, etc.
                        coeffs[0] = MdacCalCoeffDefault[0];
                        coeffs[1] = MdacCalCoeffDefault[1];
                        coeffs[2] = MdacCalCoeffDefault[2];
                        coeffs[3] = MdacCalCoeffDefault[3];
                        coeffs[4] = MdacCalCoeffDefault[4];

                        // There are 2 registers in the PEIC that control the master DAC cal,
                        // therefore 2 writes to the SPI bus.  member data 'rsrcAddr' specifies
                        // the first register, we increment +1 to address the second reg.  To
                        // understand the bit masks used here, see page 40 (Central Resource
                        // registers) in the data sheet.
                        unsigned spiCmd = SPIutil::buildPmuCmd(1/*write*/, parallel, regBit, central, channel, dacFunc, rsrcAddr);
                        udata[3] = setPmuDacBitCal(14, coeffs[3]);  // write C3 to cal table D14
                        udata[4] = setPmuDacBitCal(15, coeffs[4]);  // write C4 to cal table D15
                        unsigned data = (udata[3] | udata[4]);
                        SPIutil::setPmuCmdWrite(*rItr, spiCmd, data);
#ifdef CHARACTERIZER_DEBUG
                        cout << "  wr spiCmd 0x" << hex << spiCmd << " data = 0x" << data
                             << dec << " rsrc " << (*rItr) << endl;
#endif
                        spiCmd = SPIutil::buildPmuCmd(1/*write*/, parallel, regBit, central, channel, dacFunc, rsrcAddr+1);
                        udata[0] = setPmuDacBitCal(11, coeffs[0]);  // write C0 to cal table D11
                        udata[1] = setPmuDacBitCal(12, coeffs[1]);  // write C1 to cal table D12
                        udata[2] = setPmuDacBitCal(13, coeffs[2]);  // write C2 to cal table D13
                        data = (udata[0] | udata[1] | udata[2]);
                        SPIutil::setPmuCmdWrite(*rItr, spiCmd, data);
#ifdef CHARACTERIZER_DEBUG
                        cout << "  wr spiCmd 0x" << hex << spiCmd << " data = 0x" << data
                             << dec << " rsrc " << (*rItr) << endl;
#endif
                    }  // rngIdx
                }  // rItr
#ifdef CHARACTERIZER_DEBUG
                for (Core::RsrcItemIter rItr(hwc.getResource()); !rItr.atEnd(); ++rItr) {
                    Core::Resource const &chanRsrc(*rItr);
                    Core::Register &reg(hwc.getRegister());
                    unsigned chan = rItr.getInstrRelativeId();
                    if ((chan % 8) != 0)
                        continue;
                    unsigned spiCmd = SPIutil::buildPmuCmd(0/*read*/, 0/*parallel*/, regBit, central, channel, dacFunc, rsrcAddr);
                    reg.setResource(chanRsrc);
                    unsigned spiData = SPIutil::setPmuCmdRead(*rItr, spiCmd);
                    cout << " rd spiCmd 0x" << hex << spiCmd << " data = 0x" << spiData << dec << endl;
                    spiCmd = SPIutil::buildPmuCmd(0, 0, regBit, central, channel, dacFunc, rsrcAddr+1);
                    spiData = SPIutil::setPmuCmdRead(*rItr, spiCmd);
                    cout << " rd spiCmd 0x" << hex << spiCmd << " data = 0x" << spiData << dec << endl;
                }
#endif
           }  // writeDefaultsToHw

            void writeDataToHw(Core::HWContext &hwc, Core::CalData::Element const &element)  // MDacHwAccess::
            {
#ifdef CHARACTERIZER_DEBUG
                cout.precision(5);
                cout << __func__ << " " << getName() << endl;
#endif
                Core::Resource rsrc(hwc.getResource());
                //int slotId = rsrc.getFirstResourceItem().getSlotId();
                Core::Instrument &instr = rsrc.getFirstResourceItem().getInstrument();
                Core::Register  &reg(hwc.getRegister());
                Core::RegisterBus &regBus(instr.getRegisterBusByIndex(1 /*seg1*/));
                reg.setRegisterBus(regBus);
                const unsigned rail((reg.read(CONTROL) & CONTROL_MODE) >> CONTROL_MODE_OFFSET);

                for(Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr) {
                    unsigned chan = rItr.getInstrRelativeId();
                    if ((chan % 8) != 0)
                        continue;
                    chan = chan / 8;
                    for (unsigned rngIdx(0); rngIdx < VRANGE_MAX; ++rngIdx) {
                        // PEIC has hardware registers only for the active rail /
                        // Vrange.  Skip the inactive range.
                        if ((rail == 0 /*12.5V*/) && (rngIdx != 0))
                            continue;
                        if ((rail == 1 /*25V*/) && (rngIdx != 1))
                            continue;

                        Core::CalData::Element const &dataElem(element[rngIdx][chan]);
                        int   coeffs[5] = {0, 0, 0, 0, 0};
                        int   udata[5] = {0, 0, 0, 0, 0};
                        coeffs[0] = dataElem.getI(0);
                        coeffs[1] = dataElem.getI(1);
                        coeffs[2] = dataElem.getI(2);
                        coeffs[3] = dataElem.getI(3);
                        coeffs[4] = dataElem.getI(4);

                        // There are 2 registers in the PEIC that control the master DAC cal,
                        // therefore 2 writes to the SPI bus.  member data 'rsrcAddr' specifies
                        // the first register, we increment +1 to address the second reg.  To
                        // understand the bit masks used here, see page 40 (Central Resource
                        // registers) in the data sheet.
                        unsigned spiCmd = SPIutil::buildPmuCmd(1/*write*/, parallel, regBit, central, channel, dacFunc, rsrcAddr);
                        udata[3] = setPmuDacBitCal(14, coeffs[3]);  // write C3 to cal table D14
                        udata[4] = setPmuDacBitCal(15, coeffs[4]);  // write C4 to cal table D15
                        unsigned data = (udata[3] | udata[4]);
                        SPIutil::setPmuCmdWrite(*rItr, spiCmd, data);
#ifdef CHARACTERIZER_DEBUG
                        cout << "  wr spiCmd 0x" << hex << spiCmd << " data = 0x" << data
                             << dec << " rngIdx " << rngIdx << " rsrc " << (*rItr) << " rail = " << rail << endl;
#endif
                        spiCmd = SPIutil::buildPmuCmd(1/*write*/, parallel, regBit, central, channel, dacFunc, rsrcAddr+1);
                        udata[0] = setPmuDacBitCal(11, coeffs[0]);  // write C0 to cal table D11
                        udata[1] = setPmuDacBitCal(12, coeffs[1]);  // write C1 to cal table D12
                        udata[2] = setPmuDacBitCal(13, coeffs[2]);  // write C2 to cal table D13
                        data = (udata[0] | udata[1] | udata[2]);
                        SPIutil::setPmuCmdWrite(*rItr, spiCmd, data);
#ifdef CHARACTERIZER_DEBUG
                        cout << "  wr spiCmd 0x" << hex << spiCmd << " data = 0x" << data
                             << dec << " rngIdx " << rngIdx << " rsrc " << (*rItr) << endl;
#endif
                    }  // for rngIdx
                }  // for rsrcItemIter
#ifdef CHARACTERIZER_DEBUG
                for (Core::RsrcItemIter rItr(hwc.getResource()); !rItr.atEnd(); ++rItr) {
                    Core::Resource const &chanRsrc(*rItr);
                    Core::Register &reg(hwc.getRegister());
                    unsigned chan = rItr.getInstrRelativeId();
                    if ((chan % 8) != 0)
                        continue;
                    unsigned spiCmd = SPIutil::buildPmuCmd(0/*read*/, 0/*parallel*/, regBit, central, channel, dacFunc, rsrcAddr);
                    reg.setResource(chanRsrc);
                    unsigned spiData = SPIutil::setPmuCmdRead(*rItr, spiCmd);
                    cout << " rd spiCmd 0x" << hex << spiCmd << " data = 0x" << spiData << dec << endl;
                    spiCmd = SPIutil::buildPmuCmd(0, 0, regBit, central, channel, dacFunc, rsrcAddr+1);
                    spiData = SPIutil::setPmuCmdRead(*rItr, spiCmd);
                    cout << " rd spiCmd 0x" << hex << spiCmd << " data = 0x" << spiData << dec << endl;
                }
#endif
           } // writeDataToHw

        private:
            int const parallel;
            int const regBit, central;
            int const channel, dacFunc, rsrcAddr;
            unsigned int const valDataMask, valDataOffset;
            unsigned int numCoeff;
            unsigned int rail;  // 0 or 1, AKA mode0 or mode1
            double const * const lsb;
    };

//                                    name          par reg cent chan func rsrc      mask    shift   #Coeff  rail        lsb[]
//                             ------------------   --- --- ---- ---- ---- ----    -------   -------  ------  ----   ---------------
    //TODO:  rail is invalid here, need to use dynamic range selection.
    MDacHwAccess masterDacProgr  ("PEIC{1105}",      0,   1,   1,   0,   0,   5,    0x00FF,  0x0000,      5,    0,        NULL);


    // The following class is to program the PE ASIC SPI registers for Master
    // DAC (1 per PE) with the integer data from the cal data structure
    class MDacLSBHwAccess : public Core::InstrCal::HwProgrammer
    {
        public:
            MDacLSBHwAccess(char const *name,            // unique string name
                        int par,                     // See buildPmuCmd for info
                        int reg,
                        int cent,
                        int chan,
                        int func,
                        int rsrc,
                        unsigned int mask,           // data mask (e.g. 0x3FF)
                        unsigned int shift,          // # bits to shift left
                        unsigned int nCoeff,         // number of coefficients
                        unsigned int rl,             // power rail 0 or 1, unused
                        double const * lsb) :        // bit weights (gain and offset)
                HwProgrammer(name), parallel(par), regBit(reg), central(cent),
                channel(chan), dacFunc(func), rsrcAddr(rsrc),
                valDataMask(mask), valDataOffset(shift), numCoeff(nCoeff),
                rail(rl), lsb(lsb) {}
            virtual ~MDacLSBHwAccess() {}

            void writeDefaultsToHw(Core::HWContext &hwc)  // MDacHwAccess::
            {
#ifdef CHARACTERIZER_DEBUG
                cout.precision(5);
                cout << __func__ << " " <<  getName() << endl;
#endif
                const int shiftN = 8;
                const int shiftP = 0;
                const int wrEnaN = 1 << 15;
                const int wrEnaP = 1 << 7;

                for(Core::RsrcItemIter rItr(hwc.getResource()); !rItr.atEnd(); ++rItr) {
                    unsigned chan = rItr.getInstrRelativeId();
                    if ((chan % 8) != 0)
                        continue;
                    // Defaults are the same for all ranges, so skip the range
                    // loop.  Cannot do that for writeDataToHw, however.
                    {
                        // There is 1 register and two bitfields in the PEIC that control the master DAC LSB cal,
                        unsigned spiCmd = SPIutil::buildPmuCmd(1/*write*/, parallel, regBit, central, channel, dacFunc, rsrcAddr);
                        unsigned data = (wrEnaN | wrEnaP) | ((MdacLSBCalCoeffDefault[MDAC_LSB_DAC_N] & valDataMask) << shiftN) | ((MdacLSBCalCoeffDefault[MDAC_LSB_DAC_P] & valDataMask) << shiftP);
                        SPIutil::setPmuCmdWrite(*rItr, spiCmd, data);
#ifdef CHARACTERIZER_DEBUG
                        cout << "  wr spiCmd 0x" << hex << spiCmd << " data = 0x" << data
                             << dec << " rsrc " << (*rItr) << endl;
#endif
                    }  // rngIdx
                }  // rItr
#ifdef CHARACTERIZER_DEBUG
                for (Core::RsrcItemIter rItr(hwc.getResource()); !rItr.atEnd(); ++rItr) {
                    Core::Resource const &chanRsrc(*rItr);
                    Core::Register &reg(hwc.getRegister());
                    unsigned chan = rItr.getInstrRelativeId();
                    if ((chan % 8) != 0)
                        continue;
                    unsigned spiCmd = SPIutil::buildPmuCmd(0/*read*/, 0/*parallel*/, regBit, central, channel, dacFunc, rsrcAddr);
                    reg.setResource(chanRsrc);
                    unsigned spiData = SPIutil::setPmuCmdRead(*rItr, spiCmd);
                    cout << " rd spiCmd 0x" << hex << spiCmd << " data = 0x" << spiData << dec << endl;
                }
#endif
            }  // writeDefaultsToHw

            void writeDataToHw(Core::HWContext &hwc, Core::CalData::Element const &element)  // MDacHwAccess::
            {
#ifdef CHARACTERIZER_DEBUG
                cout.precision(5);
                cout << __func__ << " " << getName() << endl;
#endif
                const int shiftN = 8;
                const int shiftP = 0;
                const int wrEnaN = 1 << 15;
                const int wrEnaP = 1 << 7;

                Core::Resource rsrc(hwc.getResource());
                //int slotId = rsrc.getFirstResourceItem().getSlotId();
                Core::Instrument &instr = rsrc.getFirstResourceItem().getInstrument();
                Core::Register  &reg(hwc.getRegister());
                Core::RegisterBus &regBus(instr.getRegisterBusByIndex(1 /*seg1*/));
                reg.setRegisterBus(regBus);

                unsigned rail = (reg.read(CONTROL) & CONTROL_MODE) >> CONTROL_MODE_OFFSET;

                for(Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr) {
                    unsigned chan = rItr.getInstrRelativeId();
                    if ((chan % 8) != 0)
                        continue;
                    chan = chan / 8;
                    for (unsigned rngIdx(0); rngIdx < VRANGE_MAX; ++rngIdx) {
                        // PEIC has hardware registers only for the active rail /
                        // Vrange.  Skip the inactive range.
                        if ((rail == 0 /*12.5V*/) && (rngIdx != 0))
                            continue;
                        if ((rail == 1 /*25V*/) && (rngIdx != 1))
                            continue;

                        Core::CalData::Element const &dataElem(element[rngIdx][chan]);

                        int   coeffs[2] = {0, 0};
                        coeffs[MDAC_LSB_DAC_N] = dataElem.getI(MDAC_LSB_DAC_N);
                        coeffs[MDAC_LSB_DAC_P] = dataElem.getI(MDAC_LSB_DAC_P);

                        // There is 1 register and two bitfields in the PEIC that control the master DAC LSB cal,
                        unsigned spiCmd = SPIutil::buildPmuCmd(1/*write*/, parallel, regBit, central, channel, dacFunc, rsrcAddr);
                        unsigned data = (wrEnaN | wrEnaP) | ((coeffs[MDAC_LSB_DAC_N] & valDataMask) << shiftN) | ((coeffs[MDAC_LSB_DAC_P] & valDataMask) << shiftP);
                        SPIutil::setPmuCmdWrite(*rItr, spiCmd, data);
#ifdef CHARACTERIZER_DEBUG
                        cout << "  wr spiCmd 0x" << hex << spiCmd << " data = 0x" << data
                             << dec << " rngIdx " << rngIdx << " rsrc " << (*rItr) << " rail = " << rail << endl;
#endif
                    }  // for rngIdx
                }  // for rsrcItemIter
#ifdef CHARACTERIZER_DEBUG
                for (Core::RsrcItemIter rItr(hwc.getResource()); !rItr.atEnd(); ++rItr) {
                    Core::Resource const &chanRsrc(*rItr);
                    Core::Register &reg(hwc.getRegister());
                    unsigned chan = rItr.getInstrRelativeId();
                    if ((chan % 8) != 0)
                        continue;
                    unsigned spiCmd = SPIutil::buildPmuCmd(0/*read*/, 0/*parallel*/, regBit, central, channel, dacFunc, rsrcAddr);
                    reg.setResource(chanRsrc);
                    unsigned spiData = SPIutil::setPmuCmdRead(*rItr, spiCmd);
                    cout << " rd spiCmd 0x" << hex << spiCmd << " data = 0x" << spiData << dec << endl;
                }
#endif
            } // writeDataToHw

        private:
            int const parallel;
            int const regBit, central;
            int const channel, dacFunc, rsrcAddr;
            unsigned int const valDataMask, valDataOffset;
            unsigned int numCoeff;
            unsigned int rail;  // 0 or 1, AKA mode0 or mode1
            double const * const lsb;
    };

//                                          name          par reg cent chan func rsrc      mask    shift   #Coeff  rail        lsb[]
//                                   ------------------   --- --- ---- ---- ---- ----    -------   -------  ------  ----   ---------------
    MDacLSBHwAccess masterDacLSBProgr  ("PEIC{1103}",      0,   1,   1,   0,   0,   3,    0x007F,  0x0000,      2,    0,        NULL);


    // The following class is to program the PEIC SPI registers for the
    // Channel DACs.  There is one {FV0, FV1, ISRC, ISNK, VOL, VOH} per
    // channel.
    class ChanDacHwAccess : public Core::InstrCal::HwProgrammer
    {
        public:
            ChanDacHwAccess(char const *name,            // unique string name
                        int par,                     // See buildPmuCmd for info
                        int reg,
                        int cent,
                        int chan,
                        int ofs,
                        int gn,
                        int rsrc,
                        unsigned int mask,           // data mask (e.g. 0x3FF)
                        unsigned int shift,          // # bits to shift left
                        unsigned int nCoeff,         // number of coefficients
                        double const * lsb) :        // bit weights (gain and offset)
                HwProgrammer(name), parallel(par), regBit(reg), central(cent),
                channel(chan), offsetFunc(ofs), gainFunc(gn), rsrcAddr(rsrc),
                valDataMask(mask), valDataOffset(shift), numCoeff(nCoeff),
                lsb(lsb) {}
            virtual ~ChanDacHwAccess() {}

            void writeDefaultsToHw(Core::HWContext &hwc)  // ChanDacHwAccess::
            {
#ifdef CHARACTERIZER_DEBUG
                cout.precision(5);
                cout << __func__ << " " <<  getName() << endl;
#endif
                for(Core::RsrcItemIter rItr(hwc.getResource()); !rItr.atEnd(); ++rItr) {
                    unsigned chan = rItr.getInstrRelativeId();
                    unsigned peicChan = chan % 8;
                    // Defaults are the same for all ranges, so skip the range loop for
                    // writeDefaultsToHw.  Cannot do that for writeDataToHw, however.
                    {
                        double coeffs[2] = {0, 0};
                        int    data[2] = {0, 0};


                        coeffs[0] = C2CalCoeffDefault[0];
                        coeffs[1] = C2CalCoeffDefault[1];

                        // There are 2 registers in the PEIC that control offset and gain.
                        // therefore 2 writes to the SPI bus.  To understand the bit masks used
                        // here, see page 40 (Central Resource registers) in the data sheet.
                        unsigned spiCmd = SPIutil::buildPmuCmd(1/*write*/, parallel, regBit, central, peicChan, offsetFunc, rsrcAddr);
                        // Limit data to 16 bit register size, and preserve two's complement.
                        data[0] = static_cast<int>(round(32767 + (coeffs[0] / lsb[0])));
                        if (data[0] > maxChanDacRegCode)
                            data[0] = maxChanDacRegCode;
                        else if (data[0] < minChanDacRegCode)
                            data[0] = minChanDacRegCode;
                        SPIutil::setPmuCmdWrite(*rItr, spiCmd, data[0]);
#ifdef CHARACTERIZER_DEBUG
                        cout << "  wr def spiCmd 0x" << hex << spiCmd << " data = 0x" << data[0]
                             << dec << " rsrc " << (*rItr) << endl;
#endif

                        if (coeffs[1] > maxChanDacRegGain)
                            coeffs[1] = maxChanDacRegGain;
                        else if (coeffs[1] < minChanDacRegGain)
                            coeffs[1] = minChanDacRegGain;
                        spiCmd = SPIutil::buildPmuCmd(1/*write*/, parallel, regBit, central, peicChan, gainFunc, rsrcAddr);
                        data[1] = static_cast<int>(round((32767 + (coeffs[1] - 1.0) / lsb[1])));
                        SPIutil::setPmuCmdWrite(*rItr, spiCmd, data[1]);

#ifdef CHARACTERIZER_DEBUG
                        cout << "  wr def spiCmd 0x" << hex << spiCmd << " data = 0x" << data[1]
                             << dec << " rsrc " << (*rItr) << endl;
#endif
                    }  // rngIdx
                }  // rItr
#ifdef CHARACTERIZER_DEBUG
                for (Core::RsrcItemIter rItr(hwc.getResource()); !rItr.atEnd(); ++rItr) {
                    Core::Resource const &chanRsrc(*rItr);
                    Core::Register &reg(hwc.getRegister());
                    unsigned chan = rItr.getInstrRelativeId();
                    unsigned peicChan = chan % 8;
                    unsigned spiCmd = SPIutil::buildPmuCmd(0/*read*/, 0/*parallel*/, regBit, central, peicChan, offsetFunc, rsrcAddr);
                    reg.setResource(chanRsrc);
                    unsigned spiData = SPIutil::setPmuCmdRead(*rItr, spiCmd);
                    cout << " rd def offset spiCmd 0x" << hex << spiCmd << " data = 0x" << spiData << dec << endl;
                    spiCmd = SPIutil::buildPmuCmd(0, 0, regBit, central, peicChan, gainFunc, rsrcAddr);
                    spiData = SPIutil::setPmuCmdRead(*rItr, spiCmd);
                    cout << " rd def gain   spiCmd 0x" << hex << spiCmd << " data = 0x" << spiData << dec << endl;
                }
#endif
           }  // writeDefaultsToHw

            void writeDataToHw(Core::HWContext &hwc, Core::CalData::Element const &element)  // ChanDacHwAccess::
            {
#ifdef CHARACTERIZER_DEBUG
                cout.precision(5);
                cout << __func__ << " " << getName() << endl;
#endif
                Core::Resource rsrc(hwc.getResource());
                //int slotId = rsrc.getFirstResourceItem().getSlotId();
                Core::Instrument &instr = rsrc.getFirstResourceItem().getInstrument();
                Core::Register  &reg(hwc.getRegister());
                Core::RegisterBus &regBus(instr.getRegisterBusByIndex(1 /*seg1*/));
                reg.setRegisterBus(regBus);
                const unsigned rail((reg.read(CONTROL) & CONTROL_MODE) >> CONTROL_MODE_OFFSET);

                for(Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr) {
                    unsigned chan = rItr.getInstrRelativeId();
                    unsigned peicChan = chan % 8;
                    for (unsigned rngIdx(0); rngIdx < VRANGE_MAX; ++rngIdx) {
                        // PEIC has hardware registers only for the active rail /
                        // Vrange.  Skip the inactive range.
                        if ((rail == 0 /*12.5V*/) && (rngIdx != 0))
                            continue;
                        if ((rail == 1 /*25V*/) && (rngIdx != 1))
                            continue;

                        Core::CalData::Element const &dataElem(element[rngIdx][chan]);
                        double coeffs[2] = {0, 0};
                        int    data[2] = {0, 0};  // offset, gain
                        coeffs[0] = dataElem.getD(0);
                        coeffs[1] = dataElem.getD(1);

                        // There are 2 registers in the PEIC that control offset and gain.
                        // therefore 2 writes to the SPI bus.  To understand the bit masks used
                        // here, see page 40 (Central Resource registers) in the data sheet.
                        unsigned spiCmd = SPIutil::buildPmuCmd(1/*write*/, parallel, regBit, central, peicChan, offsetFunc, rsrcAddr);
                        // Limit data to 16 bit register size, and preserve two's complement.
                        data[0] = static_cast<int>(round(32767 + (coeffs[0] / lsb[0])));
                        if (data[0] > maxChanDacRegCode)
                            data[0] = maxChanDacRegCode;
                        else if (data[0] < minChanDacRegCode)
                            data[0] = minChanDacRegCode;
                        SPIutil::setPmuCmdWrite(*rItr, spiCmd, data[0]);

#ifdef CHARACTERIZER_DEBUG
                        cout << "  wr spiCmd 0x" << hex << spiCmd << " data = 0x" << data[0]
                             << dec << " rngIdx " << rngIdx << " rsrc " << (*rItr) << endl;
#endif
                        if (coeffs[1] > maxChanDacRegGain)
                            coeffs[1] = maxChanDacRegGain;
                        else if (coeffs[1] < minChanDacRegGain)
                            coeffs[1] = minChanDacRegGain;
                        spiCmd = SPIutil::buildPmuCmd(1/*write*/, parallel, regBit, central, peicChan, gainFunc, rsrcAddr);
                        data[1] = static_cast<int>(round((32767 + (coeffs[1] - 1.0) / lsb[1])));
                        SPIutil::setPmuCmdWrite(*rItr, spiCmd, data[1]);
#ifdef CHARACTERIZER_DEBUG
                        cout << "  wr spiCmd 0x" << hex << spiCmd << " data = 0x" << data[1]
                             << dec << " rngIdx " << rngIdx << " rsrc " << (*rItr) << endl;
#endif
                    }  // for rngIdx
                }  // for rsrcItemIter
#ifdef CHARACTERIZER_DEBUG
                for (Core::RsrcItemIter rItr(hwc.getResource()); !rItr.atEnd(); ++rItr) {
                    Core::Resource const &chanRsrc(*rItr);
                    Core::Register &reg(hwc.getRegister());
                    unsigned chan = rItr.getInstrRelativeId();
                    unsigned peicChan = chan % 8;
                    unsigned spiCmd = SPIutil::buildPmuCmd(0/*read*/, 0/*parallel*/, regBit, central, peicChan, offsetFunc, rsrcAddr);
                    reg.setResource(chanRsrc);
                    unsigned spiData = SPIutil::setPmuCmdRead(*rItr, spiCmd);
                    cout << " rd offset spiCmd 0x" << hex << spiCmd << " data = 0x" << spiData << dec << endl;
                    spiCmd = SPIutil::buildPmuCmd(0, 0, regBit, central, peicChan, gainFunc, rsrcAddr);
                    spiData = SPIutil::setPmuCmdRead(*rItr, spiCmd);
                    cout << " rd gain   spiCmd 0x" << hex << spiCmd << " data = 0x" << spiData << dec << endl;
                }
#endif
           } // writeDataToHw

        private:
            int const parallel;
            int const regBit, central;
            int const channel, offsetFunc, gainFunc, rsrcAddr;
            unsigned int const valDataMask, valDataOffset;
            unsigned int numCoeff;
            double const * const lsb;
    };  // class ChanDacHwAccess

//                                                                        ofs  gain
//                                        name          par reg cent chan func func rsrc      mask    shift   #Coeff         lsb[]
//                                 ------------------   --- --- ---- ---- ---- ---- ----    -------   -------  ------    ---------------
    ChanDacHwAccess chanDacFv0Progr ("PEIC{0000}",      0,   0,   0,   1,   1,  2,    0,    0xFFFF,  0x0000,      2,      FV_DAC_LSB_arr);
    ChanDacHwAccess chanDacFv1Progr ("PEIC{0001}",      0,   0,   0,   1,   1,  2,    1,    0xFFFF,  0x0000,      2,      FV_DAC_LSB_arr);
    // TODO:  LSB values for current DACs will probably be different.
    ChanDacHwAccess chanDacIolProgr ("PEIC{0002}",      0,   0,   0,   1,   1,  2,    2,    0xFFFF,  0x0000,      2,      FI_DAC_LSB_arr);
    ChanDacHwAccess chanDacIohProgr ("PEIC{0003}",      0,   0,   0,   1,   1,  2,    3,    0xFFFF,  0x0000,      2,      FI_DAC_LSB_arr);
    // Vol and Voh are available on the Mt. Evans PEIC only.
    ChanDacHwAccess chanDacVolProgr ("PEIC{0005}",      0,   0,   0,   1,   1,  2,    5,    0xFFFF,  0x0000,      2,      FV_DAC_LSB_arr);
    ChanDacHwAccess chanDacVohProgr ("PEIC{0004}",      0,   0,   0,   1,   1,  2,    4,    0xFFFF,  0x0000,      2,      FV_DAC_LSB_arr);

    // The following class is to program the ADC_CAL hydrant with the data from
    // the cal data structure
    class PmuHwAccess : public Core::InstrCal::HwProgrammer
    {
        public:
            PmuHwAccess(char const *name,            // unique string name
                        unsigned int funcAddr,       // funcAddr - pointer register
                        unsigned int funcData,       // funcData - data register (hydrant)
                        unsigned int valAddr,        // valAddr  - offset within hydrant
                        unsigned int valDataMask,    // data mask (e.g. 0x3FF)
                        unsigned int valDataOffset,  // offset (# bits to shift left)
                        unsigned int nCoeff,         // number of coefficients
                        unsigned int rail,           // power rail 0 or 1
                        double const * lsb) :        // bit weights (gain and offset)
                HwProgrammer(name), funcAddr(funcAddr), funcData(funcData), valAddr(valAddr),
                valDataMask(valDataMask), valDataOffset(valDataOffset), numCoeff(nCoeff),
                lsb(lsb) {}
            virtual ~PmuHwAccess() {}

            unsigned const getMaxRange(int rail) const
            {
                return VRANGE_MAX;
            }

            // Per request from Hossein and Howard, explicitly write default
            // cal values to the appropriate hardware registers.
            void writeDefaultsToHw(Core::HWContext &hwc)  // PmuHwAccess::
            {
#ifdef CHARACTERIZER_DEBUG
                cout.precision(5);
                cout << __func__ << " " <<  getName() << endl;
#endif
                Core::Register &reg(hwc.getRegister());
                for(Core::RsrcItemIter rItr(hwc.getResource()); !rItr.atEnd(); ++rItr) {
                    reg.setResource(rItr.getFirstResourceItem());
                    Core::Register &reg(hwc.getRegister());
                    for (unsigned rngIdx(0); rngIdx < getMaxRange(rail); ++rngIdx) {
                        unsigned offset = (valAddr + (rngIdx*pmuCalRailModeOffset));
                        reg.write(funcAddr, offset);//auto-increment
#ifdef CHARACTERIZER_DEBUG
                        cout << "  wr " << hex << "funcAddr = 0x" << funcAddr << ", valAddr = 0x" << valAddr << endl;
#endif
                        //for (int idx(0); idx < Core::InstrCal::COEFF_MAX; ++idx)
                        {
                            double coeffs[4] = {0, 0, 0, 0};
                            int   iCoeffs[4] = {0, 0, 0, 0};

                            //FV is a special case that does not have standard default values
                            coeffs[0] = (offset == 0) ? pmuFvM1DftlMtEvansC0 : C4CalCoeffDefault[0];
                            coeffs[1] = (offset == 0) ? pmuFvM1DftlMtEvansC1 : C4CalCoeffDefault[1];
                            coeffs[0] = (offset == pmuCalRailModeOffset) ? pmuFvM2DftlMtEvansC0 : coeffs[0];
                            coeffs[1] = (offset == pmuCalRailModeOffset) ? pmuFvM2DftlMtEvansC1 : coeffs[1];
                            coeffs[2] = C4CalCoeffDefault[2];
                            coeffs[3] = C4CalCoeffDefault[3];
                            convertPmuFpToIntCoeffs(valAddr, numCoeff, rngIdx,
                                 coeffs[0],   coeffs[1],  coeffs[2],  coeffs[3],
                                 iCoeffs[0], iCoeffs[1], iCoeffs[2], iCoeffs[3]);
                        for (int idx(0); idx < Core::InstrCal::COEFF_MAX; ++idx) {
                            reg.write(funcData, iCoeffs[idx]);
#ifdef CHARACTERIZER_DEBUG
                            cout << "  wr 0x" << hex << funcData << ", value: 0x" << iCoeffs[idx] << dec << ", Pointer: "
                                      << (offset) << " Rng[" << rngIdx << "] Idx[" << idx << "]"
                                      << ", PmuHwAccess[" << setw(2) << (*rItr) << "]" << endl;
#endif
                            ++offset;
                        }
                        }
                    }  // rngIdx
                }  // rItr
#ifdef CHARACTERIZER_DEBUG
                Core::Resource rsrc("PD3x");
                for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr)
                {
                    Core::Resource const &chanRsrc(*rItr);
                    reg.setResource(chanRsrc);
                    cout << "rd: 0x" << hex << funcData << " Addr:" << valAddr << dec
                              << ", " << "Read[" << setw(2) << chanRsrc << "]:" << endl;
                    for (unsigned rng = 0; rng < getMaxRange(rail); rng++) {
                        unsigned offset = (valAddr + (rng*pmuCalRailModeOffset));
                        reg.write(funcAddr, offset);//auto-increment
                        for (int idx(0); idx < Core::InstrCal::COEFF_MAX; ++idx) {
                            unsigned int const value(reg.read(funcData) & valDataMask);
                            ++offset;
                            cout << "Rng[" << rng << "][" << idx << "]=0x" << hex << value << dec << endl;
                        }
                    }
                }
#endif
           }  // writeDefaultsToHw

            void writeDataToHw(Core::HWContext &hwc, Core::CalData::Element const &element)  // PmuHwAccess::
            {
#ifdef CHARACTERIZER_DEBUG
                cout.precision(5);
                cout << __func__ << " " << getName() << endl;
#endif
                Core::Register &reg(hwc.getRegister());
                for(Core::RsrcItemIter rItr(hwc.getResource()); !rItr.atEnd(); ++rItr) {
                    reg.setResource(rItr.getFirstResourceItem());
                    Core::Register &reg(hwc.getRegister());

                    unsigned chan = rItr.getInstrRelativeId();
                    for (unsigned rngIdx(0); rngIdx < getMaxRange(rail); ++rngIdx) {
                        unsigned offset = (valAddr + (rngIdx*pmuCalRailModeOffset));
                        reg.write(funcAddr, offset);  //auto-increment
#ifdef CHARACTERIZER_DEBUG
                        cout << "  wr " << hex << "funcAddr = 0x" << funcAddr << ", valAddr = 0x" << valAddr << endl;
#endif
                        Core::CalData::Element const &dataElem(element[rngIdx][chan]);
                        //for (int idx(0); idx < Core::InstrCal::COEFF_MAX; ++idx)
                        {
                            double coeffs[4] = {0, 0, 0, 0};
                            int   iCoeffs[4] = {0, 0, 0, 0};
                            coeffs[0] = dataElem.getD(0);
                            coeffs[1] = dataElem.getD(1);
                            coeffs[2] = dataElem.getD(2);
                            coeffs[3] = dataElem.getD(3);
                            convertPmuFpToIntCoeffs(valAddr, numCoeff, rngIdx,
                                 coeffs[0],   coeffs[1],  coeffs[2],  coeffs[3],
                                iCoeffs[0], iCoeffs[1], iCoeffs[2], iCoeffs[3]);
                            for (int idx(0); idx < Core::InstrCal::COEFF_MAX; ++idx) {
                                reg.write(funcData, iCoeffs[idx]);

#ifdef CHARACTERIZER_DEBUG
#if 1
                                cout << "  wr 0x" << hex << funcData << ", value: 0x" << iCoeffs[idx] << dec << ", Pointer: "
                                          << (offset) << " Rng[" << rngIdx << "] Idx[" << idx << "]"
                                          << ", PmuHwAccess[" << setw(2) << (*rItr) << "]" << endl;
#else
                                cout << "  wr 0x" << hex << funcData << ", value: 0x" << iCoeffs[idx] << dec << ", Pointer: "
                                          << reg.read(funcAddr) - 1 << " Rng[" << rngIdx << "] Idx[" << idx << "]"
                                          << ", PmuHwAccess[" << setw(2) << (*rItr) << "]" << endl;
#endif
#endif
                                ++offset;
                            }
                        }
                    }
                }
#ifdef CHARACTERIZER_DEBUG
                for (Core::RsrcItemIter rItr(hwc.getResource()); !rItr.atEnd(); ++rItr) {
                    Core::Resource const &chanRsrc(*rItr);
                    reg.setResource(chanRsrc);
                    cout << "rd: 0x" << hex << funcData << " Addr:" << valAddr << dec
                              << ", " << "Read[" << setw(2) << chanRsrc << "]:" << endl;
                    for (unsigned rng = 0; rng < getMaxRange(rail); rng++) {
                        unsigned offset = (valAddr + (rng*pmuCalRailModeOffset));
                        reg.write(funcAddr, offset);
                        for (int idx(0); idx < Core::InstrCal::COEFF_MAX; ++idx) {
                            unsigned int const value(reg.read(funcData) & valDataMask);
                            cout << "Rng[" << rng << "][" << idx << "]=0x" << hex << value << dec << endl;
                            ++offset;
                        }
                    }
                }
#endif
           } // writeDataToHw

        private:
            unsigned int const funcAddr, funcData;
            unsigned int const valAddr, valDataMask, valDataOffset;
            unsigned int numCoeff;
            unsigned int rail;  // 0 or 1, AKA mode0 or mode1
            double const * const lsb;
    };  // PmuHwAccess 

    // The Pmu cal data are structured as arrays of 2 ranges X 320 channels,
    // where the 2 ranges are the rails.  This will work as long as the LSB
    // weights are the same for both ranges / rails.
//                                                                                   valAddr
//                                         name           func_addr       func_data    PTR   valDataMask     valDataOffset       #Coeff rail            lsb
//                                --------------------  -------------    -----------  ----   ------------   ------------------   ------ ----  --------------------
    PmuHwAccess FvHwProgr         ("PE_CAL{0-3}",        PE_CAL_P,       PE_CAL,        0,   PE_CAL_VAL,   PE_CAL_VAL_OFFSET,     4,     0,   FvLsbs);
    PmuHwAccess VrefHwProgr       ("PE_CAL{4-7}",        PE_CAL_P,       PE_CAL,        4,   PE_CAL_VAL,   PE_CAL_VAL_OFFSET,     4,     0,   VrefLsbs);
    PmuHwAccess VchHwProgr        ("PE_CAL{8-11}",       PE_CAL_P,       PE_CAL,        8,   PE_CAL_VAL,   PE_CAL_VAL_OFFSET,     4,     0,   VchLsbs);
    PmuHwAccess VclHwProgr        ("PE_CAL{12-15}",      PE_CAL_P,       PE_CAL,       12,   PE_CAL_VAL,   PE_CAL_VAL_OFFSET,     4,     0,   VclLsbs);
    PmuHwAccess IsrcHwProgr       ("PE_CAL{16-19}",      PE_CAL_P,       PE_CAL,       16,   PE_CAL_VAL,   PE_CAL_VAL_OFFSET,     4,     0,   IsrcLsbs);
    PmuHwAccess IsnkHwProgr       ("PE_CAL{20-23}",      PE_CAL_P,       PE_CAL,       20,   PE_CAL_VAL,   PE_CAL_VAL_OFFSET,     4,     0,   IsnkLsbs);
    PmuHwAccess IcpHwProgr        ("PE_CAL{24-27}",      PE_CAL_P,       PE_CAL,       24,   PE_CAL_VAL,   PE_CAL_VAL_OFFSET,     4,     0,   IcpLsbs);
    PmuHwAccess IcnHwProgr        ("PE_CAL{28-31}",      PE_CAL_P,       PE_CAL,       28,   PE_CAL_VAL,   PE_CAL_VAL_OFFSET,     4,     0,   IcnLsbs);
    PmuHwAccess VohHwProgr        ("PE_CAL{32-35}",      PE_CAL_P,       PE_CAL,       32,   PE_CAL_VAL,   PE_CAL_VAL_OFFSET,     4,     0,   VohLsbs);
    PmuHwAccess VolHwProgr        ("PE_CAL{36-39}",      PE_CAL_P,       PE_CAL,       36,   PE_CAL_VAL,   PE_CAL_VAL_OFFSET,     4,     0,   VolLsbs);
    PmuHwAccess IsrcSubRngHwProgr ("PE_CAL{56-59}",      PE_CAL_P,       PE_CAL,       56,   PE_CAL_VAL,   PE_CAL_VAL_OFFSET,     4,     0,   IsrcLsbs);
    PmuHwAccess IsnkSubRngHwProgr ("PE_CAL{60-63}",      PE_CAL_P,       PE_CAL,       60,   PE_CAL_VAL,   PE_CAL_VAL_OFFSET,     4,     0,   IsnkLsbs);
    PmuHwAccess IcpSubRngHwProgr  ("PE_CAL{64-67}",      PE_CAL_P,       PE_CAL,       64,   PE_CAL_VAL,   PE_CAL_VAL_OFFSET,     4,     0,   IcpLsbs);
    PmuHwAccess IcnSubRngHwProgr  ("PE_CAL{68-71}",      PE_CAL_P,       PE_CAL,       68,   PE_CAL_VAL,   PE_CAL_VAL_OFFSET,     4,     0,   IcnLsbs);


}  // namespace

// singleton instantiation method.
PD3xCalData &PD3xCalData::reference(Core::InstrumentInfo const &info, int calMode, bool isForceReload)
{
#if 0
    // This depends on the RTTI symbol from the config driver which causes a circular dependency issue
    Phoenix::PD3xInstr::PD3x* pd3xPtr(dynamic_cast<Phoenix::PD3xInstr::PD3x*>(&info.getInstr()));
    if (!pd3xPtr)
    COSMOS_THROW(Cosmos::RuntimeError, "PD3xCalData::reference error",
                 "Instrument is not a PD3x instrument: " + info.getName());
#endif

  // Mutex used here to avoid creating multiple instances of the same cal data
  // object.
  std::lock_guard<std::recursive_mutex> lock(mtx());
  PD3xCalData *mycal(dynamic_cast<PD3xCalData *>(findCalTable(info.getSlotId())));
  bool changed(true);
  if (!mycal)
    mycal = new PD3xCalData(info);
  else {
    if (PREVIOUS_CALMODE == calMode)
      calMode = mycal->getCalMode();
    changed = (mycal->getCalMode() != calMode);
  }

  if (changed || isForceReload) { // <Re>load cal to enter selected calMode.
    mycal->load(calMode); // Read and fill calData structure.
#ifdef CHARACTERIZER_DEBUG
    std::cout<<std::endl;
    mycal->displayInfo(std::cout);
    std::cout<<std::endl;
#endif
  }
  return *mycal;
}

double PD3xCalData::getCalDataRevision() const
{
  return calDataRevision;
}

// QUESTION:  what is the guideline for making an element a branch, as opposed
// to just a DArray within another branch?
PD3xCalData::PD3xCalData(Core::InstrumentInfo const &iInfo):
    InstrCal(iInfo),
    adc(branchList()),
    dac(branchList()),
    ppmu(branchList()),
    resistor(branchList()),
    pathRes(branchList())
{
  finalizeConstruction();
}

PD3xCalData::~PD3xCalData()
{
}

PD3xCalData::Adc::Adc(Core::InstrCal::Characterizer::List &parent) :
  Core::InstrCal::Branch(parent, "Adc"),
  mvRail0 (branchList(), "MVRail0",  C4CalCoeffDefault,
           aFmtPerPin, maxChannels,
           aFmtPerVrangeAdc, ADC_VRANGE_MAX_RAIL0,
           rail0MvHwProgr, vrangeNamesAdcRail0),
  mvRail1 (branchList(), "MVRail1",  C4CalCoeffDefault,
           aFmtPerPin, maxChannels,
           aFmtPerVrangeAdc, ADC_VRANGE_MAX_RAIL1,
           rail1MvHwProgr, vrangeNamesAdcRail1),
  miRail0 (branchList(), "MIrail0",  C4CalCoeffDefault,
           aFmtPerPin, maxChannels,
           aFmtPerIrange, MI_RANGE_MAX,
           rail0MiHwProgr, irangeNames),
  miRail1 (branchList(), "MIrail1",  C4CalCoeffDefault,
           aFmtPerPin, maxChannels,
           aFmtPerIrange, MI_RANGE_MAX,
           rail1MiHwProgr, irangeNames),
  miCmrrRail0 (branchList(), "MICmrrRail0",  CmrrCalCoeffDefault,
               aFmtPerPin, maxChannels,
               aFmtPerIrange, MI_RANGE_MAX,
               rail0CmrrHwProgr, irangeNames),
  miCmrrRail1 (branchList(), "MICmrrRail1",  CmrrCalCoeffDefault,
               aFmtPerPin, maxChannels,
               aFmtPerIrange, MI_RANGE_MAX,
               rail1CmrrHwProgr, irangeNames)
{
}

PD3xCalData::Dac::Dac(Core::InstrCal::Characterizer::List &parent) :
  Core::InstrCal::Branch(parent, "Dac"),
  masterDac   (branchList(), "MasterDac",    MdacCalCoeffDefault,
              aFmtPer8Pin, maxChannels/8,
              aFmtPerVrange, VRANGE_MAX,
              masterDacProgr, vrangeNames),
  masterDacLSB (branchList(), "MasterDacLSB",    MdacLSBCalCoeffDefault,
              aFmtPer8Pin, maxChannels/8,
              aFmtPerVrange, VRANGE_MAX,
              masterDacLSBProgr, vrangeNames),
  masterDacLUT (branchList()),
  chanDacFv0  (branchList(), "ChanDacFv0",       C2CalCoeffDefault,
              aFmtPerPin, maxChannels,
              aFmtPerVrange, VRANGE_MAX,
              chanDacFv0Progr, vrangeNames),
  chanDacFv1  (branchList(), "ChanDacFv1",       C2CalCoeffDefault,
              aFmtPerPin, maxChannels,
              aFmtPerVrange, VRANGE_MAX,
              chanDacFv1Progr, vrangeNames),
  chanDacIol  (branchList(), "ChanDacIol",       C2CalCoeffDefault,
              aFmtPerPin, maxChannels,
              aFmtPerVrange, VRANGE_MAX,
              chanDacIolProgr, vrangeNames),
  chanDacIoh  (branchList(), "ChanDacIoh",       C2CalCoeffDefault,
              aFmtPerPin, maxChannels,
              aFmtPerVrange, VRANGE_MAX,
              chanDacIohProgr, vrangeNames),
// Vol and Voh are available on the Mt. Evans PEIC only.
  chanDacVol  (branchList(), "ChanDacVol",       C2CalCoeffDefault,
              aFmtPerPin, maxChannels,
              aFmtPerVrange, VRANGE_MAX,
              chanDacVolProgr, vrangeNames),
  chanDacVoh  (branchList(), "ChanDacVoh",       C2CalCoeffDefault,
              aFmtPerPin, maxChannels,
              aFmtPerVrange, VRANGE_MAX,
              chanDacVohProgr, vrangeNames),
  calDac      (branchList(), "CalDac",    C4CalCoeffDefault,
              aFmtPerBoard, 1, // one instance per board
              aFmtPerVrange, VRANGE_MAX,
              Core::InstrCal::nullProgrammer(), vrangeNames)
{
}

// All programmers are null programmers for now, meaning software cal.
// Channel-oriented cal elements are sized for the 320-channel PD3x board.
// For the 32-channel proto board, extra channels in the cal struct are simply
// unused.
PD3xCalData::Ppmu::Ppmu(Core::InstrCal::Characterizer::List &parent) :
  Core::InstrCal::Branch(parent, "Ppmu"),
  fv      (branchList(), "FV",       C4CalCoeffDefault,
           aFmtPerPin, maxChannels,
           aFmtPerVrange, VRANGE_MAX,
           FvHwProgr, vrangeNames),
  vref     (branchList(), "VREF",      C4CalCoeffDefault,
            aFmtPerPin, maxChannels,
            aFmtPerVrange, VRANGE_MAX,
            VrefHwProgr, vrangeNames),
  fisrc   (branchList(), "FISrc",    C4CalCoeffDefault,
           aFmtPerPin, maxChannels,
           aFmtPerVrange, VRANGE_MAX,
           IsrcHwProgr, vrangeNames),
  fisnk   (branchList(), "FISnk",    C4CalCoeffDefault,
           aFmtPerPin, maxChannels,
           aFmtPerVrange, VRANGE_MAX,
           IsnkHwProgr, vrangeNames),
  vClampH (branchList(), "VClampH",  C4CalCoeffDefault,
           aFmtPerPin, maxChannels,
           aFmtPerVrange, VRANGE_MAX,
           VchHwProgr, vrangeNames),
  vClampL (branchList(), "VClampL",  C4CalCoeffDefault,
           aFmtPerPin, maxChannels,
           aFmtPerVrange, VRANGE_MAX,
           VclHwProgr, vrangeNames),
  iClampSrc (branchList(), "IClampSrc",  C4CalCoeffDefault,
             aFmtPerPin, maxChannels,
             aFmtPerVrange, VRANGE_MAX,
             IcpHwProgr, vrangeNames),
  iClampSnk (branchList(), "IClampSnk",  C4CalCoeffDefault,
             aFmtPerPin, maxChannels,
             aFmtPerVrange, VRANGE_MAX,
             IcnHwProgr, vrangeNames),
  vol      (branchList(), "VOL",       C4CalCoeffDefault,
            aFmtPerPin, maxChannels,
            aFmtPerVrange, VRANGE_MAX,
            VolHwProgr, vrangeNames),
  voh      (branchList(), "VOH",       C4CalCoeffDefault,
            aFmtPerPin, maxChannels,
            aFmtPerVrange, VRANGE_MAX,
            VohHwProgr, vrangeNames),
  preCalVol (branchList(), "PreCalVol", C4CalCoeffDefault,
            aFmtPerPin, maxChannels,
            aFmtPerVrange, VRANGE_MAX,
            Core::InstrCal::nullProgrammer(), vrangeNames),
  preCalVoh (branchList(), "PreCalVoh", C4CalCoeffDefault,
            aFmtPerPin, maxChannels,
            aFmtPerVrange, VRANGE_MAX,
            Core::InstrCal::nullProgrammer(), vrangeNames),
  fvCalMI  (branchList(), "FVCalMI",       C4CalCoeffDefault,
           aFmtPerPin, maxChannels,
           aFmtPerVrange, VRANGE_MAX,
           Core::InstrCal::nullProgrammer(), vrangeNames),
  fisrcSubRng     (branchList(), "FISrcSubRng",    C4CalCoeffDefault,
                   aFmtPerPin, maxChannels,
                   aFmtPerVrange, VRANGE_MAX,
                   IsrcSubRngHwProgr, vrangeNames),
  fisnkSubRng     (branchList(), "FISnkSubRng",    C4CalCoeffDefault,
                   aFmtPerPin, maxChannels,
                   aFmtPerVrange, VRANGE_MAX,
                   IsnkSubRngHwProgr, vrangeNames),
  iClampSrcSubRng (branchList(), "IClampSrcSubRng",  C4CalCoeffDefault,
                   aFmtPerPin, maxChannels,
                   aFmtPerVrange, VRANGE_MAX,
                   IcpSubRngHwProgr, vrangeNames),
  iClampSnkSubRng (branchList(), "IClampSnkSubRng",  C4CalCoeffDefault,
                   aFmtPerPin, maxChannels,
                   aFmtPerVrange, VRANGE_MAX,
                   IcnSubRngHwProgr, vrangeNames)
{
}

PD3xCalData::Resistor::Resistor(Core::InstrCal::Characterizer::List &parent) :
  Core::InstrCal::Double(parent, "Resistor", 0.0,
      aFmtPerResistor, RES_MAX,
      Core::InstrCal::nullProgrammer(), resistorNames)
{
}

const double &PD3xCalData::Resistor::getDefault(int idx) const
{
  static double val = 0.0;
  val = 0.0;
  if ((idx >=0) && (static_cast<unsigned>(idx) < sizeof(ResistorDefault)))
      val = ResistorDefault[idx];
  return (val);
}

PD3xCalData::PathResistance::PathResistance(Core::InstrCal::Characterizer::List &parent) :
  Core::InstrCal::Double(parent, "PathRes",    2.0,
      aFmtPerPin, maxChannels,
      Core::InstrCal::nullProgrammer())
{
}

PD3xCalData::MDacLookUpTable::MDacLookUpTable(Core::InstrCal::Characterizer::List &parent) :
  Core::InstrCal::IArray(parent, "MasterDacLUT", 0,
      aFmtPer8Pin, maxChannels/8,
      aFmtPerVrange, VRANGE_MAX,
      MDacLUTHwProgr, vrangeNames)
{
}

// Use a nominal path resistance value of 1 ohm for all channels, until actual
// path resistance values are available.
static double const pathResDefaults[] = {
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
  1.0,
};

const double &PD3xCalData::PathResistance::getDefault(int idx) const
{
  static double val = 0.0;
  val = 0.0;
  if ((idx >=0) && (static_cast<unsigned>(idx) < sizeof(pathResDefaults)))
      val = pathResDefaults[idx];
#ifdef CHARACTERIZER_DEBUG
  cout << "PD3x PathRes for chan " << idx << " = " << val << endl;
#endif
  return (val);
}

Cosmos::ConstArrayOfInt &PD3xCalData::MDacLookUpTable::getDefault(int idx) const
{
  static int array[MDacLUTCoeffNum];
  for (int valIdx=0; valIdx < MDacLUTCoeffNum; ++valIdx)
      array[valIdx]=valIdx;

  static Cosmos::ConstArrayOfInt MDacLookUpCalDefault(array, MDacLUTCoeffNum, false);
    
  return (MDacLookUpCalDefault);
}

void PD3xCalData::writePmuPreCalDatatoHw(Core::HWContext &hwc, Core::CalData::Element const &element, PD3xPreCalBlocksID calId)
{
    switch (calId)
    {
        case PMU_FV:
            FvHwProgr.writeDataToHw(hwc, element); break;
        case PMU_VOH:
            VohHwProgr.writeDataToHw(hwc, element); break;
        case PMU_VOL:
            VolHwProgr.writeDataToHw(hwc, element); break;
        default:
            break;
    }
}
