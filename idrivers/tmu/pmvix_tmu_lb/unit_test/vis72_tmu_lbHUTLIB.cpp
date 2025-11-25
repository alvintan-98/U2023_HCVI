/**
 * @file vis72_tmu_lbEUTLIB.cpp
 * @brief Contains the unit tests for the vis72 tmu lb driver.
 * @author Niek Colijn
 */

#include "UnisonDriver.h"
#include "vis72_lang.h"
#include "core/instrument_generic/generic/Instrument.h"
#include "dev/unit_test/UTL_UnitTestUtso.h"
#include "dev/unit_test/UTL_UnitTestUtilities.h"
#include <stdlib.h>
#include <iomanip>

#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "dev/UTLDriverSupport.h" // for serializer in RegWrite

#include "PHX_VIS72.h"
#include <map>
#include "unit_test/UnitTestDebug.h"

using namespace LTXC;
using namespace LTXC::PHX_VIS72;
using namespace LTXC::PHX_VIS72::SEG1::HAWK;

#define ENABLE_LOADBOARD_CHECK 1
#define ENABLE_INSTRUMENT_INFO 1
#define ENABLE_CONNECTIONS 1
#define ENABLE_CONSTRAINTS 1
#define ENABLE_VOLTAGE_COMPARATORS 1
#define ENABLE_CURRENT_COMPARATORS 1
#define ENABLE_DEFAULTS 1
#define ENABLE_DELAY 1
#define ENABLE_DIGITIZE 1
#define ENABLE_DUTYCYCLE 1
#define ENABLE_FALLTIME_V 1
#define ENABLE_FALLTIME_I 1
#define ENABLE_FREQUENCY 1
#define ENABLE_FREQUENCY_BY_COUNT 1
#define ENABLE_LEVELS 1
#define ENABLE_PERIOD 1
#define ENABLE_PULSEWIDTH 1
#define ENABLE_READSTATUS 1
#define ENABLE_RISETIME_V 1
#define ENABLE_RISETIME_I 1
#define ENABLE_TRIGGER 1
#define ENABLE_TRIGGER_ON_PIN 1
#define ENABLE_TRIGGER_ON_PIN_SELF_START 1
#define ENABLE_TRIGGER_ON_SYNCREF 1

//-----------------------------------------------------------------------------
// Support functions
//-----------------------------------------------------------------------------
namespace
{
    UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();

    #define USE_DECORATOR 1

    // minimum number of samples required before checking the read status
    // this to avoid false negatives when the hardware is done before the software has a change to check
    const int minsamples_readstatus = 5;    

    // return true is on simulator
    bool isSim()
    {
        static bool isSim = dvrMgr->isSimulator();
        return isSim;
    }

    /** @class OutputDecorator
     *  @brief Simple helper to generate entry- and exit debug statements
    */
    class OutputDecorator
    {
    public:
        #ifdef USE_DECORATOR
        OutputDecorator(const char* label)
        {
            std::cout << std::endl << "TEST(" << label << ")" << std::endl << "[" << std::endl;
        }
        ~OutputDecorator()
        {
            std::cout << "]" <<std::endl;
        }
        void Print(const char* msg) const
        {
            std::cout << "   " << msg << std::endl;
        }
        template<typename T> void Print(const char* label, const T& value) const
        {
            std::cout << "   " << label << " ; " << value << std::endl;
        }
        void PrintOutlined(const char* msg, int width) const
        {
            std::ostringstream buffer;
            buffer << "***     " << std::left << std::setw(width) << msg << "***";
            Print(buffer.str().c_str());
        }
        void PrintOutlined(const char* msg) const
        {
            PrintOutlined(msg,40);
        }
        #else
        OutputDecorator(const char*) {}
        void Print(const char*) const {}
        template<typename T> void Print(const char*, const T&) const {}
        void PrintOutlined(const char*, int width) const {}
        void PrintOutlined(const char* msg) const {}
        #endif
    };

    UTL_SERIALIZE_CRITERIA Criteria;    //Criteria object
    // Criteria IDs in the scope of the diag interface class:
    enum CRITERIA_ID
    {
        CRITERIA_ID_ALLWAYS
    //    CRITERIA_ID_NUM_SLAVES
    };

    void RegWrite(const utl_IPinML& pins, const UTL::IntS& address, const UTL::IntS& data)
    {
    #ifdef DEBUG_VIS72_VI
        std::cout << "RegWrite" << std::endl;
    #endif //DEBUG_VIS72_VI

        if(1 != Criteria.GetNumCriteria())
        {
            Criteria.AddInt((int)CRITERIA_ID_ALLWAYS, UTL_CRITERION_CONSTANT, NULL);
        }

        UTL_SERIALIZER serializer (pins, Criteria);
        IntM1D addressM1D(pins.GetNumPins(), address.GetScalarValue());

        serializer.SetInt(CRITERIA_ID_ALLWAYS, addressM1D);

        UTL_SERIALIZER_PHX_ITER iter(serializer);
        for (iter.Begin(); !iter.End(); ++iter)
        {
            // Get values from the serializer iterator. The New values are the input
            // parameters and the Old values are the previous settings from the
            // property cache.
            int addressNew      = iter.GetNewIntValue(CRITERIA_ID_ALLWAYS);

            LTXC::Core::Register& HWregister    = iter.GetRegister();  // Get a Register with the HWContext and Resource factored in

    #ifdef DEBUG_VIS72_VI
            std::cout << "RegWrite  Register:"<< HWregister.getRegisterBusName()<< std::endl;
            std::cout << "RegWrite  Register:"<< addressNew << " Data:" << data << std::endl;
    #endif //DEBUG_VIS72_VI

            HWregister.write (addressNew, data.GetScalarValue());
        }
    }

    void RegWrite(const UTL::PinML& pins, const UTL::IntS& address, const UTL::IntS& data)
    {
        RegWrite(UTL_GetInternalPinML(pins), address, data);
    }
}
       
#ifdef ENABLE_LOADBOARD_CHECK
//----------------------------------------------------------------------------
// This must be the first test
TEST (LoadBoardCheck)
{
    OutputDecorator decorator("LoadBoardCheck");
    bool isVtap(false);
    if (Core::TesterBusIf().getSystemTypeName() == "VTAP")
    {
        CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(979, 2014, 0, 100))); // SQA DxV Fixture #2
        isVtap = true;
    }
    else
    {
        CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(979, 1574, 0, 100))); // Osprey
    }
    int numImas(SYS.GetNumberOfIMAModules());
    std::string adapterName((numImas > 1) ? (isVtap ? "my_lb_Mima_DxV" : "my_lb_Mima") : "my_lb");
    BaseSymbol *lbrdSym(TR_FindSymbol(adapterName.c_str(), EV_LOADBOARD)); 
    if (lbrdSym) {
        std::cout << "Selecting Loadboard: "<< adapterName << std::endl;
        EV_CURTP->SetActiveLoadboard(lbrdSym);
    }        
    Adapterboard active_ab = TestProg.GetActiveAdapterboard ();
    PinML all_ab_pins = active_ab.GetPinList();
    UT_DEBUG::displayPins(all_ab_pins);    
}
#endif // ENABLE_LOADBOARD_CHECK

#ifdef ENABLE_INSTRUMENT_INFO
//------------------------------------------------------------------------------
// Display Slot info
//------------------------------------------------------------------------------
TEST(InstrumentBoardInfo)
{
    OutputDecorator decorator("InstrumentBoardInfo");
    class FpgaRev
    {
    private:
        std::string Name;
        int Major, Minor, Rev;

    public:
        FpgaRev(const std::string Name, int Major, int Minor, int Rev)
        :Name(Name),  Major(Major), Minor(Minor), Rev(Rev)
        {}

        void Display() const
        {
            std::cout << "  " << Name << ": " << Major << "." << Minor << "." << Rev << std::endl;
        }
    };

    PinML pins("allPins");
    utl_IPinML ipins = UTL_GetInternalPinML(pins);    
    const LTXC::Core::Resource rsrc(ipins.GetFilteredTesterBusResource());
    Core::Register& reg(Core::HWContext::getCurrentThreadHWContext().getRegister());
    Core::Instrument &instr(rsrc.getInstrument());

    for (LTXC::Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr) {
        int slot = slotItr.getSlotId();
        BoolS SlotValid(false);
        // Test SYS.GetHardwareType
        StringS1D hwtype = SYS.GetHardwareType(slot, SlotValid);
        std::cout << "HardwareType: " << hwtype << std::endl;

        // Test SYS.TesterBoardInfo
        std::string _hwtype1(hwtype[0]);
        if ((_hwtype1.compare("PMVIxCBIT") == 0) || (_hwtype1.compare("PMVIx") == 0))  {
            BoardInfoStruct brdInfo = SYS.TesterBoardInfo(TESTHEAD_CRATE, slot, SlotValid);
            if ( SlotValid ) {
                std::cout << "Slot: " << std::setw(2) << std::setfill(' ') << slot << ", Instrument: " << brdInfo.PartName
                << " " << std::setw(3) << brdInfo.Prefix << "-" << std::setw(4) << brdInfo.PartNumber
                << "-" << std::setw(2) << std::setfill('0') << brdInfo.Variation << " Rev(" << brdInfo.Revision
                << "), Serial# : " << std::setw(8) << brdInfo.SerialNumber << ", EEPROM Last Updated : \'" << brdInfo.Date << "\'"
                << std::endl;
            }
        }
        
        Core::RegisterBus &cpinRegBus(instr.getRegisterBusByName("Seg0"));
        reg.setRegisterBus(cpinRegBus);
        const uint32_t cpinFpgaRev(reg.read(SEG0::CPIN::FPGA_REV));

        // Display the CPIn FPGA Rev info
        FpgaRev CPIn_FpgaRev("Seg0 CPIn FPGA Revision",
                            ((cpinFpgaRev & SEG0::CPIN::FPGA_REV_MAJOR) >> SEG0::CPIN::FPGA_REV_MAJOR_OFFSET),
                            ((cpinFpgaRev & SEG0::CPIN::FPGA_REV_MINOR) >> SEG0::CPIN::FPGA_REV_MINOR_OFFSET),
                            ((cpinFpgaRev & SEG0::CPIN::FPGA_REV_REV)   >> SEG0::CPIN::FPGA_REV_REV_OFFSET));

        CPIn_FpgaRev.Display();
                
        Core::RegisterBus &seg1RegBus(instr.getRegisterBusByName("Seg1"));
        reg.setRegisterBus(seg1RegBus);
        const uint32_t seg1FpgaRev(reg.read(SEG1::CPIN::FPGA_REV));

        // Display the CPIn FPGA Rev info
        FpgaRev Seg1_FpgaRev("PMVI_LO FPGA Revision",
                            ((seg1FpgaRev & SEG1::CPIN::FPGA_REV_MAJOR) >> SEG1::CPIN::FPGA_REV_MAJOR_OFFSET),
                            ((seg1FpgaRev & SEG1::CPIN::FPGA_REV_MINOR) >> SEG1::CPIN::FPGA_REV_MINOR_OFFSET),
                            ((seg1FpgaRev & SEG1::CPIN::FPGA_REV_REV)   >> SEG1::CPIN::FPGA_REV_REV_OFFSET));

        Seg1_FpgaRev.Display();        

        Core::RegisterBus &seg2RegBus(instr.getRegisterBusByName("Seg2"));
        reg.setRegisterBus(seg2RegBus);
        const uint32_t seg2FpgaRev(reg.read(SEG1::CPIN::FPGA_REV));

        // Display the CPIn FPGA Rev info
        FpgaRev Seg2_FpgaRev("PMVI_HI FPGA Revision",
                            ((seg2FpgaRev & SEG1::CPIN::FPGA_REV_MAJOR) >> SEG1::CPIN::FPGA_REV_MAJOR_OFFSET),
                            ((seg2FpgaRev & SEG1::CPIN::FPGA_REV_MINOR) >> SEG1::CPIN::FPGA_REV_MINOR_OFFSET),
                            ((seg2FpgaRev & SEG1::CPIN::FPGA_REV_REV)   >> SEG1::CPIN::FPGA_REV_REV_OFFSET));

        Seg2_FpgaRev.Display();    
    }        
}
#endif // ENABLE_INSTRUMENT_INFO

/** @brief Tests the default values after initialisation.*/
static bool first_run = true;
#ifdef ENABLE_DEFAULTS
TEST( Defaults )
{
    OutputDecorator decorator("Defaults");
    
    // only check the defaults on the first run
    // every consecutive run should keep working regardless of the settings
    if(!first_run)
    {
        return;
    }
    first_run = false;

    // test using pinlist
    PinML pins("pinGroup1");
    CHECK( pins.Valid() );

    // ---------------------------------------------- Connect ----------------------------------------------
    CHECK_EQUAL( VIS72::TMU_LB::CONNECT_PATH_DFLT, TMU.GetConnectPath(pins) );

    CHECK_CLOSE( VIS72::TMU_LB::RANGE_IMAX_DFLT, TMU.GetRangeMax( pins, UTL::TMU_MEASURE_CURRENT ), VIS72::TMU_LB::DATA_TOLERANCE );
    CHECK_CLOSE( VIS72::TMU_LB::RANGE_IMIN_DFLT, TMU.GetRangeMin( pins, UTL::TMU_MEASURE_CURRENT ), VIS72::TMU_LB::DATA_TOLERANCE );

    CHECK_CLOSE( VIS72::TMU_LB::RANGE_VMAX_DFLT, TMU.GetRangeMax( pins, UTL::TMU_MEASURE_VOLTAGE ), VIS72::TMU_LB::DATA_TOLERANCE );
    CHECK_CLOSE( VIS72::TMU_LB::RANGE_VMIN_DFLT, TMU.GetRangeMin( pins, UTL::TMU_MEASURE_VOLTAGE ), VIS72::TMU_LB::DATA_TOLERANCE );

    // ---------------------------------------------- Levels ----------------------------------------------=
    CHECK_CLOSE( VIS72::TMU_LB::VOH_DFLT, TMU.GetVoh( pins ), VIS72::TMU_LB::DATA_TOLERANCE );
    CHECK_CLOSE( VIS72::TMU_LB::VOH_HYST_DFLT, TMU.GetVohHysteresis( pins ), VIS72::TMU_LB::DATA_TOLERANCE );
    CHECK_CLOSE( VIS72::TMU_LB::VOL_DFLT, TMU.GetVol( pins ), VIS72::TMU_LB::DATA_TOLERANCE );
    CHECK_CLOSE( VIS72::TMU_LB::VOL_HYST_DFLT, TMU.GetVolHysteresis( pins ), VIS72::TMU_LB::DATA_TOLERANCE );
    CHECK_CLOSE( VIS72::TMU_LB::IOH_DFLT, TMU.GetIoh( pins ), VIS72::TMU_LB::DATA_TOLERANCE );
    CHECK_CLOSE( VIS72::TMU_LB::IOL_DFLT, TMU.GetIol( pins ), VIS72::TMU_LB::DATA_TOLERANCE );

    // ---------------------------------------------- Trigger ----------------------------------------------
    CHECK_EQUAL( VIS72::TMU_LB::TRIGGER_TYPE_DFLT, TMU.GetTriggerType( pins ) );
    CHECK_EQUAL( VIS72::TMU_LB::EDGE_TYPE_DFLT, TMU.GetTriggerEdge( pins ) );
    CHECK_EQUAL( VIS72::TMU_LB::TRIGGER_TIME_DELAY_DFLT, TMU.GetTriggerTimeDelay( pins ) );
    CHECK_EQUAL( VIS72::TMU_LB::TRIGGER_SYNC_DFLT, TMU.GetTriggerSyncRef( pins ) );
    CHECK_EQUAL( VIS72::TMU_LB::TRIGGER_EVENT_DELAY_DFLT, TMU.GetTriggerEventDelay( pins ) );


    // ---------------------------------------------- Measure ----------------------------------------------
    CHECK_CLOSE( UTL_FAIL_VALUE, TMU.GetInvalidMeasureValue( pins ), VIS72::TMU_LB::DATA_TOLERANCE );
    CHECK_EQUAL( VIS72::TMU_LB::DIGITIZE_MODE_DFLT, TMU.GetDigitizeMode( pins ) );
    CHECK_EQUAL( VIS72::TMU_LB::MEASURE_TYPE_DFLT, TMU.GetMeasurementType( pins ) );
    CHECK_EQUAL( VIS72::TMU_LB::MEASURE_MODE_DFLT, TMU.GetMeasureMode( pins ) );
    CHECK_EQUAL( VIS72::TMU_LB::START_COMPARATOR_DFLT, TMU.GetStartComparator( pins ) );
    CHECK_EQUAL( VIS72::TMU_LB::STOP_COMPARATOR_DFLT, TMU.GetStopComparator( pins ) );
    CHECK_EQUAL( VIS72::TMU_LB::START_EDGE_DFLT, TMU.GetStartEdge( pins ) );
    CHECK_EQUAL( VIS72::TMU_LB::STOP_EDGE_DFLT, TMU.GetStopEdge( pins ) );
    CHECK_EQUAL( VIS72::TMU_LB::MEASURE_TRIGGER_MODE_DFLT, TMU.GetTriggerMode( pins ) );

    // ------------------------------------------- Miscellaneous -------------------------------------------
    CHECK_CLOSE( VIS72::TMU_LB::TIMEOUT_DFLT, TMU.GetTimeout(), VIS72::TMU_LB::DATA_TOLERANCE );
    CHECK_EQUAL( VIS72::TMU_LB::MUX_MODE_DFLT, TMU.GetMuxMode( pins ));
}
#endif //ENABLE_DEFAULTS

#ifdef ENABLE_CONSTRAINTS
TEST( Constraints )
{
    OutputDecorator decorator("Constraints");

    PinML pins("pinGroup1");
    CHECK(pins.Valid());

    FloatS1D minFloat, maxFloat;
    UnsignedS1D minUnsigned, maxUnsigned;
    UnsignedS1D minInt, maxInt;

    // ---------------------------------------------- Connection --------------------------------------------
    TMU.GetConstraints( pins, TMU_CONSTR_RANGE_VMAX, maxFloat, minFloat);
    CHECK( maxFloat == VIS72::TMU_LB::RANGE_VMAX_MAX );
    CHECK( minFloat == VIS72::TMU_LB::RANGE_VMAX_MIN );

    TMU.GetConstraints( pins, TMU_CONSTR_RANGE_VMIN, maxFloat, minFloat);
    CHECK( maxFloat == VIS72::TMU_LB::RANGE_VMIN_MAX );
    CHECK( minFloat == VIS72::TMU_LB::RANGE_VMIN_MIN );

    TMU.GetConstraints( pins, TMU_CONSTR_RANGE_IMAX, maxFloat, minFloat);
    CHECK( maxFloat == VIS72::TMU_LB::RANGE_IMAX_MAX );
    CHECK( minFloat == VIS72::TMU_LB::RANGE_IMAX_MIN );

    TMU.GetConstraints( pins, TMU_CONSTR_RANGE_IMIN, maxFloat, minFloat);
    CHECK( maxFloat == VIS72::TMU_LB::RANGE_IMIN_MAX );
    CHECK( minFloat == VIS72::TMU_LB::RANGE_IMIN_MIN );

    // ---------------------------------------------- Levels ----------------------------------------------
    TMU.GetConstraints( pins, TMU_CONSTR_VOH, maxFloat, minFloat);
    CHECK( maxFloat == VIS72::TMU_LB::VOH_MAX );
    CHECK( minFloat == VIS72::TMU_LB::VOH_MIN );

    TMU.GetConstraints( pins, TMU_CONSTR_VOH_HYST, maxFloat, minFloat);
    CHECK( maxFloat == VIS72::TMU_LB::VOH_HYST_MAX );
    CHECK( minFloat == VIS72::TMU_LB::VOH_HYST_MIN );

    TMU.GetConstraints( pins, TMU_CONSTR_VOL, maxFloat, minFloat);
    CHECK( maxFloat == VIS72::TMU_LB::VOL_MAX );
    CHECK( minFloat == VIS72::TMU_LB::VOL_MIN );

    TMU.GetConstraints( pins, TMU_CONSTR_VOL_HYST, maxFloat, minFloat);
    CHECK( maxFloat == VIS72::TMU_LB::VOL_HYST_MAX );
    CHECK( minFloat == VIS72::TMU_LB::VOL_HYST_MIN );


    TMU.GetConstraints( pins, TMU_CONSTR_IOH, maxFloat, minFloat);
    CHECK( maxFloat == VIS72::TMU_LB::IOH_MAX );
    CHECK( minFloat == VIS72::TMU_LB::IOH_MIN );

    TMU.GetConstraints( pins, TMU_CONSTR_IOH_HYST, maxFloat, minFloat);
    CHECK( maxFloat == VIS72::TMU_LB::IOH_HYST_MAX );
    CHECK( minFloat == VIS72::TMU_LB::IOH_HYST_MIN );

    TMU.GetConstraints( pins, TMU_CONSTR_IOL, maxFloat, minFloat);
    CHECK( maxFloat == VIS72::TMU_LB::IOL_MAX );
    CHECK( minFloat == VIS72::TMU_LB::IOL_MIN );

    TMU.GetConstraints( pins, TMU_CONSTR_IOL_HYST, maxFloat, minFloat);
    CHECK( maxFloat == VIS72::TMU_LB::IOL_HYST_MAX );
    CHECK( minFloat == VIS72::TMU_LB::IOL_HYST_MIN );
}
#endif // ENABLE_CONSTRAINTS

#ifdef ENABLE_CONNECTIONS
TEST(Connections)
{
    OutputDecorator decorator("Connections");

    PinML pins("pinGroup1");
    CHECK(pins.Valid());

    TMU.Disconnect(pins);

    CHECK_EQUAL(TMU_DIRECT_TO_DUT, TMU.GetConnectPath(pins));
}
#endif //ENABLE_CONNECTIONS

#ifdef ENABLE_LEVELS
TEST( Levels )
{
    OutputDecorator decorator("Levels");

    PinML pins("allPins");
    //PinML pins("pin1");
    CHECK(pins.Valid());

    const int TMUVLevels = 4;
    double voh[ TMUVLevels ] = { -1.0,  3.5, -1.5, 4.9 };
    double vol[ TMUVLevels ] = { -1.5, -2.0,  1.5, 1.9 };
    for( int i = 0, j = TMUVLevels - 1; i < TMUVLevels; ++i, j-- )
    {
        TMU.SetVoh( pins, voh[i]);
        CHECK_CLOSE( voh[i], TMU.GetVoh( pins ), VIS72::TMU_LB::DATA_TOLERANCE );

        TMU.SetVol( pins, vol[i]);
        CHECK_CLOSE( vol[i], TMU.GetVol( pins ), VIS72::TMU_LB::DATA_TOLERANCE );

        TMU.SetVohVol( pins, voh[j], vol[j] );
        CHECK_CLOSE( voh[j], TMU.GetVoh( pins ), VIS72::TMU_LB::DATA_TOLERANCE );
        CHECK_CLOSE( vol[j], TMU.GetVol( pins ), VIS72::TMU_LB::DATA_TOLERANCE );
    }

    const int num_ranges = 7;
    double arr_irange[num_ranges] = {5e-6, 25e-6, 250e-6, 2.5e-3, 25e-3, 500e-3, 1000e-3};
    for(int range_index = 0; range_index < num_ranges; ++range_index)
    {
        double irange = arr_irange[range_index];
        int num_steps = 9;
        double step_size = (2 * irange) / (num_steps-1);
        
        VI.SetMeasureIRange(pins, irange);
        
        for( int i = 0; i < num_steps; ++i)
        {
            double iol = (i * step_size) - irange;
            double ioh = -iol;
            
            if(irange > 25e-3)
            {
                if(ioh < -100e-3) { ioh = -100e-3; }
                if(iol < -100e-3) { iol = -100e-3; }
            }
            
            TMU.SetIoh( pins, ioh );
            CHECK_CLOSE( ioh, TMU.GetIoh( pins ), VIS72::TMU_LB::DATA_TOLERANCE );

            TMU.SetIol( pins, iol );
            CHECK_CLOSE( iol, TMU.GetIol( pins ), VIS72::TMU_LB::DATA_TOLERANCE );

            TMU.SetIohIol( pins, ioh, iol );
            CHECK_CLOSE( ioh, TMU.GetIoh( pins ), VIS72::TMU_LB::DATA_TOLERANCE );
            CHECK_CLOSE( iol, TMU.GetIol( pins ), VIS72::TMU_LB::DATA_TOLERANCE );
        }
    }

    TMResultM stateRes;
    TMUCMPStateM1D cmpState( pins.GetNumPins() );
    
    VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.ConnectDZ(pins, VI_MODE_REMOTE);
    VI.Gate(pins, VI_GATE_ON);
    VI.ForceV(pins, 1.0, 20.0);
    VI.SetMeasureIRange(pins, 2.5e-3);
    VI.SetSamplesAverageCount(pins, 128);

    TMU.SetMeasureMode(pins, TMU_MEASURE_VOLTAGE);
    TMU.SetVohVol( pins, 0.0, -1.0 );

    for(int combined_i = 0; combined_i < 2; ++combined_i)
    {
        for( int i = 0; i < TMUVLevels; ++i )
        {
            const double v_high = voh[i];
            const double v_low = vol[i];
            const double v_offset = 0.050; //set v_force using a 50mV offset of the cpov level

            if(0 == combined_i)
            {
                TMU.SetVoh( pins, voh[i]);
                CHECK_CLOSE( voh[i], TMU.GetVoh( pins ), VIS72::TMU_LB::DATA_TOLERANCE );
                TMU.SetVol( pins, vol[i]);
                CHECK_CLOSE( vol[i], TMU.GetVol( pins ), VIS72::TMU_LB::DATA_TOLERANCE );
            }
            else
            {
                TMU.SetVohVol( pins, voh[i], vol[i]);
                CHECK_CLOSE( voh[i], TMU.GetVoh( pins ), VIS72::TMU_LB::DATA_TOLERANCE );
                CHECK_CLOSE( vol[i], TMU.GetVol( pins ), VIS72::TMU_LB::DATA_TOLERANCE );
            }
            
            for (int v_index = 0; v_index < 4; ++v_index)
            {
                double v_force;
                TMUCMPStateS    exp_testState;

                switch(v_index)
                {
                    default:
                        /*FALL THROUGH*/
                    case 0: // test target: LOW
                        v_force = v_low - v_offset;
                        if(v_high > v_low)  {   exp_testState = TMU_CMP_STATE_LOW;      }
                        else                {   exp_testState = TMU_CMP_STATE_FLOAT;    }   // v_low > v_high so expected state differs
                        break;
                    case 1: // test target: FLOAT, just above vol
                        v_force = v_low + v_offset;
                        if(v_high > v_low)  {   exp_testState = TMU_CMP_STATE_FLOAT;    }
                        else                {   exp_testState = TMU_CMP_STATE_HIGH;     }   // v_low > v_high so expected state differs
                        break;
                    case 2: // test target: FLOAT, just below voh
                        v_force = v_high - v_offset;
                        if(v_high > v_low)  {   exp_testState = TMU_CMP_STATE_FLOAT;    }
                        else                {   exp_testState = TMU_CMP_STATE_LOW;      }   // v_low > v_high so expected state differs
                        break;
                    case 3: // test target: HIGH
                        v_force = v_high + v_offset;
                        if(v_high > v_low)  {   exp_testState = TMU_CMP_STATE_HIGH;     }
                        else                {   exp_testState = TMU_CMP_STATE_FLOAT;    }   // v_low > v_high so expected state differs
                        break;
                }

                VI.ForceV(pins, v_force, 20.0);
                TIME.Wait(0.01);
                
                TMU.ReadCompareState( pins, TMU_CMP_VOLTAGE, cmpState, exp_testState);
                CHECK_EQUAL( exp_testState, cmpState );

                for(int state_i = TMU_CMP_STATE_LOW; state_i <= TMU_CMP_STATE_FLOAT; ++state_i)
                {
                    UTL::TMU_CMP_STATE state_test = static_cast<UTL::TMU_CMP_STATE>(state_i);
                    TMU.TestCompareState ( pins, state_test, TMU_CMP_VOLTAGE, stateRes);
                    CHECK_EQUAL( 
                            ((state_test == exp_testState) ? UTL::TM_PASS : UTL::TM_FAIL)
                            , stateRes );
                }
            }

            VI.ForceV(pins, 0.0, 20.0);
            TIME.Wait(0.01);
        }
    }
    
    VI.Gate(pins, VI_GATE_OFF_HIZ);
    VI.Disconnect(pins);
}
#endif //ENABLE_LEVELS

#ifdef ENABLE_TRIGGER
TEST( Trigger )
{
    OutputDecorator decorator("Trigger");

    PinML pins("pinGroup1");
    CHECK(pins.Valid());
    
    TMU.SetRiseTimeMeasure(pins);

    TMU.SetTrigger( pins, pins, UTL::TMU_TRIGGER_IMMEDIATE );
    CHECK_EQUAL( UTL::TMU_TRIGGER_IMMEDIATE, TMU.GetTriggerType( pins ) );
    CHECK_EQUAL( UTL::TMU_RISING_EDGE, TMU.GetTriggerEdge( pins ) );
    
    TMU.SetTrigger( pins, pins, UTL::TMU_TRIGGER_IMMEDIATE, UTL::TMU_FALLING_EDGE );
    CHECK_EQUAL( UTL::TMU_TRIGGER_IMMEDIATE, TMU.GetTriggerType( pins ) );
    CHECK_EQUAL( UTL::TMU_FALLING_EDGE, TMU.GetTriggerEdge( pins ) );
    
    TMU.SetTrigger( pins, pins, UTL::TMU_TRIGGER_ON_PIN );
    CHECK_EQUAL( UTL::TMU_TRIGGER_ON_PIN, TMU.GetTriggerType( pins ) );
    CHECK_EQUAL( UTL::TMU_RISING_EDGE, TMU.GetTriggerEdge( pins ) );
    
    TMU.SetTrigger( pins, pins, UTL::TMU_TRIGGER_ON_PIN, UTL::TMU_FALLING_EDGE );
    CHECK_EQUAL( UTL::TMU_TRIGGER_ON_PIN, TMU.GetTriggerType( pins ) );
    CHECK_EQUAL( UTL::TMU_FALLING_EDGE, TMU.GetTriggerEdge( pins ) );


    //decorator.Print("todo : test UTL::TMU_TRIGGER_ON_SYNCREF");
    //TMU.SetTrigger( pins, UTL::TMU_TRIGGER_ON_SYNCREF,StringS("") );
    //CHECK_EQUAL( UTL::TMU_TRIGGER_ON_SYNCREF, TMU.GetTriggerType( pins ) );


    TMU.SetTriggerTimeDelay( pins, 1e-6 );
    CHECK_CLOSE( 1e-6, TMU.GetTriggerTimeDelay( pins ), VIS72::TMU_LB::DATA_TOLERANCE );

    TMU.SetTriggerEventDelay( pins, 50 );
    CHECK_EQUAL( 50, TMU.GetTriggerEventDelay(pins));
    
    TMU.SetTriggerEventDelay( pins, 0 );
    CHECK_EQUAL( 0, TMU.GetTriggerEventDelay(pins));
}
#endif //ENABLE_TRIGGER

#ifdef ENABLE_VOLTAGE_COMPARATORS
TEST( VoltageComparators )
{
    OutputDecorator decorator("VoltageComparators");

    PinML pins("pinGroup2");
    CHECK(pins.Valid());

    TMU.Initialize( pins );
    const int TMUVLevels = 3;
    double vol[ TMUVLevels ]    = {-1.5, -2.0,  1.5};
    double voh[ TMUVLevels ]    = { 1.5, -1.5,  2.0};
    double range[ TMUVLevels ]  = {20.0, 20.0, 20.0};
    double vLow[ TMUVLevels ]   = {-2.0, -2.1,  1.4};
    double vFloat[ TMUVLevels ] = { 0.0, -1.8,  1.8};
    double vHigh[ TMUVLevels ]  = { 2.0, -1.4,  2.1};

    for( int i = 0; i < TMUVLevels; ++i )
    {
        VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
        VI.Gate(pins, VI_GATE_ON);
        VI.ForceV(pins, vLow[i], range[i]);

        TMU.SetMeasureMode(pins, TMU_MEASURE_VOLTAGE);

        TMU.SetVoh(pins, voh[i]);
        TMU.SetVol(pins, vol[i]);
        TMU.SetRiseTimeMeasure(pins);
        CHECK_CLOSE( voh[i], TMU.GetVoh( pins ), VIS72::TMU_LB::DATA_TOLERANCE );
        CHECK_CLOSE( vol[i], TMU.GetVol( pins ), VIS72::TMU_LB::DATA_TOLERANCE );

        TMUCMPStateM1D cmpState( pins.GetNumPins() );
        TIME.Wait(0.005);
        TMU.ReadCompareState( pins, TMU_CMP_VOLTAGE, cmpState, TMU_CMP_STATE_LOW );
        CHECK_EQUAL(UTL::TMU_CMP_STATE_LOW, cmpState);
        TMResultM stateRes;
        TMU.TestCompareState ( pins, TMU_CMP_STATE_LOW, TMU_CMP_VOLTAGE, stateRes);
        if( isSim() )
        {
            CHECK_EQUAL( UTL::TM_FAIL, stateRes );
        }
        else
        {
            CHECK_EQUAL( UTL::TM_PASS, stateRes );
        }

        VI.ForceV(pins, vFloat[i], range[i]);
        TIME.Wait(0.005);
        TMU.ReadCompareState( pins, TMU_CMP_VOLTAGE, cmpState, TMU_CMP_STATE_FLOAT );
        CHECK_EQUAL(UTL::TMU_CMP_STATE_FLOAT, cmpState);
        TMU.TestCompareState ( pins, TMU_CMP_STATE_FLOAT, TMU_CMP_VOLTAGE, stateRes);
        if( isSim() )
        {
            CHECK_EQUAL( UTL::TM_FAIL, stateRes );
        }
        else
        {
            CHECK_EQUAL( UTL::TM_PASS, stateRes );
        }

        VI.ForceV(pins, vHigh[i], range[i]);
        TIME.Wait(0.005);
        TMU.ReadCompareState( pins, TMU_CMP_VOLTAGE, cmpState, TMU_CMP_STATE_HIGH );
        CHECK_EQUAL(UTL::TMU_CMP_STATE_HIGH, cmpState);
        TMU.TestCompareState ( pins, TMU_CMP_STATE_HIGH, TMU_CMP_VOLTAGE, stateRes);
        if( isSim() )
        {

            CHECK_EQUAL( UTL::TM_FAIL, stateRes );
        }
        else
        {
            CHECK_EQUAL( UTL::TM_PASS, stateRes );
        }

        VI.ForceV(pins, 0.0);
        VI.Gate(pins, VI_GATE_OFF_LOZ);
        VI.Disconnect(pins);
    }
}
#endif //ENABLE_VOLTAGE_COMPARATORS

#ifdef ENABLE_CURRENT_COMPARATORS
TEST( CurrentComparators )
{
    OutputDecorator decorator("CurrentComparators");

    const int TMULevels = 2;
    double iol[ TMULevels ]    = { 0.5,  1.0};
    double ioh[ TMULevels ]    = { 1.5,  2.0};
    double vLow[ TMULevels ]   = { 0.0,  0.5};
    double vFloat[ TMULevels ] = { 1.0,  1.5};
    double vHigh[ TMULevels ]  = { 2.0,  2.5};
    
    const int numselections = 7;
    const char* selection[numselections] = { "pin_IR5uA","pin_IR25uA","pin_IR250uA","pin_IR2m5A","pin_IR25mA","pin_IR500mA","pin_IR1A"};
    const double iranges[numselections]  = { 5.0e-6, 25.0e-6, 250.0e-6, 2.5e-3, 25.0e-3, 500.0e-3,  1.0 };
    const double vranges[numselections]  = {   20.0,   20.0,      20.0,   20.0,    20.0,      6.0,  2.5 };
    const double loadRes[numselections]  = { 1.0e+6,200.0e+3,  20.0e+3, 2.0e+3,   200.0,     16.0,  8.0 };
    
    for(int pinselect = 0; pinselect < numselections; ++pinselect)
    {
        PinML pins(selection[pinselect]);
        CHECK(pins.Valid());
        
        VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
        VI.Gate(pins, VI_GATE_ON);
            
        VI.ForceV(pins, 0.0, vranges[pinselect]);
        VI.SetMeasureIRange(pins, iranges[pinselect]);
        
        if(iranges[pinselect] < 50.0e-3)
        {
            VI.SetClampsI(pins, iranges[pinselect], -iranges[pinselect]);
        }
        else
        {
            VI.SetClampsI(pins, iranges[pinselect], -100.0e-3);
        }
        
        double settletime = 0.01;
        if(iranges[pinselect] < 20e-3)
        {
            settletime = 0.2;
        }
        
        for( int i = 0; i < TMULevels; ++i )
        {
            FloatM1D iolM1D(pins.GetNumPins(), iol[i]/loadRes[pinselect]);
            FloatM1D iohM1D(pins.GetNumPins(), ioh[i]/loadRes[pinselect]);

            TMU.SetMeasureMode(pins, TMU_MEASURE_CURRENT);
            TMU.SetIoh(pins, iohM1D);
            TMU.SetIol(pins, iolM1D);

            CHECK_CLOSE( iohM1D, TMU.GetIoh( pins ), VIS72::TMU_LB::DATA_TOLERANCE );
            CHECK_CLOSE( iolM1D, TMU.GetIol( pins ), VIS72::TMU_LB::DATA_TOLERANCE );

            VI.ForceV(pins, vLow[i], vranges[pinselect]);
            TIME.Wait(settletime);

            TMUCMPStateM1D cmpState( pins.GetNumPins() );
            TMU.ReadCompareState( pins, TMU_CMP_CURRENT, cmpState, TMU_CMP_STATE_LOW );
            CHECK_EQUAL(UTL::TMU_CMP_STATE_LOW, cmpState);
            TMResultM stateRes;

            TMU.TestCompareState ( pins, TMU_CMP_STATE_LOW, TMU_CMP_CURRENT, stateRes);
            if( isSim() )
            {
                CHECK_EQUAL( UTL::TM_FAIL, stateRes );
            }
            else
            {
                CHECK_EQUAL( UTL::TM_PASS, stateRes );
            }

            VI.ForceV(pins, vFloat[i], vranges[pinselect]);
            TIME.Wait(settletime);
            
            TMU.ReadCompareState( pins, TMU_CMP_CURRENT, cmpState, TMU_CMP_STATE_FLOAT );
            CHECK_EQUAL(UTL::TMU_CMP_STATE_FLOAT, cmpState);

            TMU.TestCompareState ( pins, TMU_CMP_STATE_FLOAT, TMU_CMP_CURRENT, stateRes);
            if( isSim() )
            {
                CHECK_EQUAL( UTL::TM_FAIL, stateRes );
            }
            else
            {
                CHECK_EQUAL( UTL::TM_PASS, stateRes );
            }

            VI.ForceV(pins, vHigh[i], vranges[pinselect]);
            TIME.Wait(settletime);
            
            TMU.ReadCompareState( pins, TMU_CMP_CURRENT, cmpState, TMU_CMP_STATE_HIGH );
            CHECK_EQUAL(UTL::TMU_CMP_STATE_HIGH, cmpState);

            TMU.TestCompareState ( pins, TMU_CMP_STATE_HIGH, TMU_CMP_CURRENT, stateRes);
            if( isSim() )
            {
                CHECK_EQUAL( UTL::TM_FAIL, stateRes );
            }
            else
            {
                CHECK_EQUAL( UTL::TM_PASS, stateRes );
            }
        }
        
        VI.ForceV(pins, 0.0);
        VI.Gate(pins, VI_GATE_OFF_LOZ);
        VI.Disconnect(pins);
    }
}
#endif //ENABLE_CURRENT_COMPARATORS

#ifdef ENABLE_RISETIME_V
TEST(Risetime_Voltage)
{
    OutputDecorator decorator("Risetime_Voltage");

    PinML pins("allPins");
    CHECK(pins.Valid());
    
    VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.ConnectDZ(pins, VI_MODE_REMOTE);
    VI.Gate(pins, VI_GATE_ON);
    VI.ForceV(pins, 0.0, 20.0);

    TMU.SetMeasureMode(pins, TMU_MEASURE_VOLTAGE);
    TMU.SetVohVol( pins, 2.4, 0.4);

//------------------- Arbitrary Waveform --------------------    
    unsigned int wfSamples = 40;
    double       wfSampleRate = 4000;
    unsigned int wfLoopCount = 0;
    double       wfRange = 20.0;

    VI.DeleteAllWaveforms();
    VI.DefineWaveform( "MyArbWave", pins, VI_FORCE_V );
    VI.SetWaveformRange( "MyArbWave", wfRange );
    VI.SetWaveformSampleRate( "MyArbWave", wfSampleRate );
    VI.SetWaveformLoopCount( "MyArbWave", wfLoopCount );

    FloatS1D dataS1D(wfSamples);
    RWFloatS1DIter dataS1DItr(dataS1D.Begin());
    for( int ii =0; ii < wfSamples; ++ii, ++dataS1DItr )
    {
        if( (ii & 1) == 0)
        {
            (*dataS1DItr) = 0.0;
        }
        else
        {
            (*dataS1DItr) = 3.0;
        }
    }

    FloatM1D dataM1D(dataS1D);
    VI.LoadWaveform( "MyArbWave", dataM1D);
    VI.SelectWaveform("MyArbWave", pins);
    VI.PrepareWaveform();
    
    FloatM2D results_samples (pins.GetNumPins());
    FloatM1D results_average (pins.GetNumPins());

    TMU.SetTimeout(5.0);
    TMU.SetTrigger(pins, pins, TMU_TRIGGER_IMMEDIATE);

    //Test SetInvalidMeasureValue 
    TMU.SetInvalidMeasureValue(pins, 10000.0);

    const int num_tests = 4;
    int num_args[num_tests]     = {1, 2,    2,  4};
    int num_samples[num_tests]  = {1, 10,  50, 8};
    const double exp_risetime   = 6.5e-6;
    const double exp_tolerance  = 1.0e-6; //500.0e-9;
    SITE firstSite = ActiveSites.Begin().GetValue();        
    double invalid = TMU.GetInvalidMeasureValue(pins)[firstSite][0];
    
    TMUStatusM1D status;
    TMU.ReadStatus(pins, status, TMU_STATUS_IDLE);
    CHECK_EQUAL(TMU_STATUS_IDLE, status);
    
    for(int i_test = 0; i_test < num_tests; ++i_test)
    {
        // resize the results array to the expected number of samples
        results_samples.Resize(pins.GetNumPins(), num_samples[i_test], SV_CONTENT_LOSE);
        
        switch(num_args[i_test])
        {
            case 1:
                TMU.SetRiseTimeMeasure(pins);
                break;
            case 2:
                TMU.SetRiseTimeMeasure(pins, num_samples[i_test]);
                break;
            case 4:
                VI.ForceV(pins, 0.0, wfRange);
                TIME.Wait(1.0e-3);
                VI.StartWaveform(pins);
                TMU.MeasureRiseTime(pins, num_samples[i_test], results_samples, 0.0);
                TMU.ReadStatus(pins, status, TMU_STATUS_IDLE);
                CHECK_EQUAL(TMU_STATUS_IDLE, status);
                VI.StopWaveform(pins);
                CHECK_CLOSE(exp_risetime, results_samples, exp_tolerance);
                CHECK_EQUAL(num_samples[i_test], results_samples.GetSize(1));
                break;
        }
        CHECK_EQUAL(TMU_MEASURE_RISE_TIME, TMU.GetMeasurementType(pins));
        CHECK_EQUAL(num_samples[i_test], TMU.GetMeasureSamples(pins));
        
        TMU.ReadStatus(pins, status, TMU_STATUS_IDLE);
        CHECK_EQUAL(TMU_STATUS_IDLE, status);
        
        VI.ForceV(pins, 3.0, wfRange);
        TIME.Wait(1.0e-3);
        
        TMU.Start(pins);
        VI.StartWaveform(pins);
        
        if(minsamples_readstatus < num_samples[i_test]) 
        {
            // only when multiple samples are capture
            // capture is sometimes already finished on low sample counts
            TMU.ReadStatus(pins, status, TMU_STATUS_MEASURING);
            CHECK_EQUAL(TMU_STATUS_MEASURING, status);
        }
        CHECK_EQUAL(false, TMU.Wait(pins));
        VI.StopWaveform(pins);
        VI.ForceV(pins, 0.0, wfRange);
        TIME.Wait(10.0e-3);
        
        TMU.ReadStatus(pins, status, TMU_STATUS_IDLE);
        CHECK_EQUAL(TMU_STATUS_IDLE, status);
        
        TMU.ReadMeasureSamples(pins, results_samples, exp_risetime);
        CHECK_CLOSE(exp_risetime, results_samples, exp_tolerance);
        CHECK_EQUAL(num_samples[i_test], results_samples.GetSize(1));
                
        TMU.ReadMeasureAverage(pins, results_average, exp_risetime);
        CHECK_CLOSE(exp_risetime, results_average, exp_tolerance);
        
        TMU.SetTimeout(0.1);
        TMU.Start(pins);
        // check reading samples when no samples are available
        TMU.ReadMeasureAverage(pins, results_average, 0.0);
        CHECK_EQUAL(invalid, results_average);
        CHECK_CLOSE(10000.0, results_average, VIS72::TMU_LB::DATA_TOLERANCE);
        TMU.ReadMeasureSamples(pins, results_samples, 0.0);
        CHECK_EQUAL(invalid, results_samples);
        CHECK_CLOSE(10000.0, results_samples, VIS72::TMU_LB::DATA_TOLERANCE);
        TMU.SetTimeout(2.0);
    }
    
    // resize the results array to the expected number of samples
    results_samples.Resize(pins.GetNumPins(), 1, SV_CONTENT_LOSE);
        
    // Set for a single slope
    TMU.SetRiseTimeMeasure(pins);
    VI.ForceV(pins, 0.0, wfRange);
    TIME.Wait(1.0e-3);
    
    TMU.ReadStatus(pins, status, TMU_STATUS_IDLE);
    TMU.Start(pins);
    TMU.ReadStatus(pins, status, TMU_STATUS_MEASURING);
    VI.ForceV(pins, 3.0, wfRange);
    
    TMU.ReadMeasureSamples(pins, results_samples, exp_risetime);
    CHECK_CLOSE(exp_risetime, results_samples, exp_tolerance);
    CHECK_EQUAL(1, results_samples.GetSize(1));

    TMU.ReadMeasureAverage(pins, results_average, exp_risetime);
    CHECK_CLOSE(exp_risetime, results_average, exp_tolerance);

    VI.Gate(pins, VI_GATE_OFF_HIZ);
    VI.Disconnect(pins);
}
#endif //ENABLE_RISETIME_V

#ifdef ENABLE_RISETIME_I
TEST(Risetime_Current)
{
    OutputDecorator decorator("Risetime_Current");

    const int sel_num = 8;
    const char* sel_pins[sel_num]       = {"pin_IR5uA",  "pin_IR25uA", "pin_IR25uA","pin_IR250uA", "pin_IR2m5A", "pin_IR25mA" , "pin_IR500mA",   "pin_IR1A" };
    const double sel_vrange[sel_num]    = {      20.0 ,         20.0 ,        20.0 ,        20.0 ,        20.0 ,        20.0  ,         6.0  ,         2.5  };
    const double sel_irange[sel_num]    = {    5.0e-6 ,       5.0e-6 ,     25.0e-6 ,    250.0e-6 ,      2.5e-3 ,     25.0e-3  ,         0.5  ,         1.0  };
    const double sel_vhigh[sel_num]     = {       3.0 ,          0.6 ,         3.0 ,         3.0 ,         3.0 ,         3.0  ,         2.4  ,         1.6  };
    const double sel_cmp_i_hi[sel_num]  = {    2.4e-6 ,       2.4e-6 ,     12.0e-6 ,    120.0e-6 ,      1.2e-3 ,     12.0e-3  ,     80.0e-3  ,    150.0e-3  };
    const double sel_cmp_i_lo[sel_num]  = {    0.4e-6 ,       0.4e-6 ,      2.0e-6 ,     20.0e-6 ,      0.2e-3 ,      2.0e-3  ,     15.0e-3  ,     50.0e-3  };
    const double sel_exp_val[sel_num]   = {    1.0e-6 ,       3.0e-3 ,    500.0e-6 ,     75.0e-6 ,      6.5e-6 ,      6.5e-6  ,     3.75e-6  ,      6.5e-6  };
    const double sel_exp_tol[sel_num]   = {    1.4e-6 ,       1.4e-3 ,    267.0e-6 ,     27.0e-6 ,      1.4e-6 ,      1.4e-6  ,      1.4e-6  ,      1.4e-6  };
    
    for(int sel_index = 0; sel_index < sel_num; ++sel_index)
    {
        PinML pins(sel_pins[sel_index]);
        CHECK(pins.Valid());

        VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
        VI.ConnectDZ(pins, VI_MODE_REMOTE);
        VI.Gate(pins, VI_GATE_ON);
        VI.ForceV(pins, 1.0, sel_vrange[sel_index]);
        VI.SetMeasureIRange(pins, sel_irange[sel_index]);

        if(50.0e-3 > sel_irange[sel_index])
        {
            VI.SetClampsI(pins, sel_irange[sel_index]);
        }
        else
        {
            VI.SetClampsI(pins, sel_irange[sel_index], -0.1);
        }
        
        TMU.SetMeasureMode(pins, TMU_MEASURE_CURRENT);
        TMU.SetIohIol( pins, sel_cmp_i_hi[sel_index], sel_cmp_i_lo[sel_index]);

    //------------------- Arbitrary Waveform --------------------    
        unsigned int wfSamples = 40;
        double       wfSampleRate = 4000;
        unsigned int wfLoopCount = 0;
        double       wfRange = sel_vrange[sel_index];
        double       vhigh = sel_vhigh[sel_index];

        if(10.0e-6 > sel_irange[sel_index])
        {
            wfSampleRate = 50;
        }
        else if(500.0e-6 > sel_irange[sel_index])
        {
            wfSampleRate = 500;
        }
        
        VI.DeleteAllWaveforms();
        VI.DefineWaveform( "MyArbWave", pins, VI_FORCE_V );
        VI.SetWaveformRange( "MyArbWave", wfRange );
        VI.SetWaveformSampleRate( "MyArbWave", wfSampleRate );
        VI.SetWaveformLoopCount( "MyArbWave", wfLoopCount );

        FloatS1D dataS1D(wfSamples);
        RWFloatS1DIter dataS1DItr(dataS1D.Begin());
        for( int ii =0; ii < wfSamples; ++ii, ++dataS1DItr )
        {
            if( (ii & 1) == 0)
            {
                (*dataS1DItr) = 0.0;
            }
            else
            {
                (*dataS1DItr) = vhigh;
            }
        }

        FloatM1D dataM1D(dataS1D);
        VI.LoadWaveform( "MyArbWave", dataM1D);
        VI.SelectWaveform("MyArbWave", pins);
        VI.PrepareWaveform();

        FloatM2D results_samples (pins.GetNumPins());
        FloatM1D results_average (pins.GetNumPins());

        TMU.SetTimeout(5.0);
        TMU.SetTrigger(pins, pins, TMU_TRIGGER_IMMEDIATE);

        const int num_tests = 4;
        int num_args[num_tests]     = {1, 2,    2,  4};
        int num_samples[num_tests]  = {1, 10,  50, 8};
        const double exp_risetime   = sel_exp_val[sel_index];
        const double exp_tolerance  = sel_exp_tol[sel_index];
        SITE firstSite = ActiveSites.Begin().GetValue();    
        
        double invalid = TMU.GetInvalidMeasureValue(pins)[firstSite][0];

        TMUStatusM1D status;
        TMU.ReadStatus(pins, status, TMU_STATUS_IDLE);
        CHECK_EQUAL(TMU_STATUS_IDLE, status);

        for(int i_test = 0; i_test < num_tests; ++i_test)
        {
            // resize the results array to the expected number of samples
            results_samples.Resize(pins.GetNumPins(), num_samples[i_test], SV_CONTENT_LOSE);
            
            switch(num_args[i_test])
            {
                case 1:
                    TMU.SetRiseTimeMeasure(pins);
                    break;
                case 2:
                    TMU.SetRiseTimeMeasure(pins, num_samples[i_test]);
                    break;
                case 4:
                    VI.ForceV(pins, 0.0, wfRange);
                    TIME.Wait(10.0e-3);
                    VI.StartWaveform(pins);
                    TMU.MeasureRiseTime(pins, num_samples[i_test], results_samples, 0.0);
                    TMU.ReadStatus(pins, status, TMU_STATUS_IDLE);
                    CHECK_EQUAL(TMU_STATUS_IDLE, status);
                    VI.StopWaveform(pins);
                    CHECK_CLOSE(exp_risetime, results_samples, exp_tolerance);
                    CHECK_EQUAL(num_samples[i_test], results_samples.GetSize(1));
                    break;
            }
            CHECK_EQUAL(TMU_MEASURE_RISE_TIME, TMU.GetMeasurementType(pins));
            CHECK_EQUAL(num_samples[i_test], TMU.GetMeasureSamples(pins));

            TMU.ReadStatus(pins, status, TMU_STATUS_IDLE);
            CHECK_EQUAL(TMU_STATUS_IDLE, status);

            VI.ForceV(pins, 0.0, wfRange);
            TIME.Wait(10.0e-3);

            TMU.Start(pins);
            VI.StartWaveform(pins);
            if(minsamples_readstatus < num_samples[i_test]) 
            {
                // only when multiple samples are capture
                // capture is sometimes already finished on low sample counts
                TMU.ReadStatus(pins, status, TMU_STATUS_MEASURING);
                CHECK_EQUAL(TMU_STATUS_MEASURING, status);
            }
            TIME.Wait(100.0e-3);
            CHECK_EQUAL(false, TMU.Wait(pins));
            VI.StopWaveform(pins);
            VI.ForceV(pins, 0.0, wfRange);
            TIME.Wait(10.0e-3);

            TMU.ReadStatus(pins, status, TMU_STATUS_IDLE);
            CHECK_EQUAL(TMU_STATUS_IDLE, status);

            TMU.ReadMeasureSamples(pins, results_samples, exp_risetime);
            CHECK_CLOSE(exp_risetime, results_samples, exp_tolerance);
            CHECK_EQUAL(num_samples[i_test], results_samples.GetSize(1));
	    
            TMU.ReadMeasureAverage(pins, results_average, exp_risetime);
            CHECK_CLOSE(exp_risetime, results_average, exp_tolerance);

            TMU.SetTimeout(0.1);
            TMU.Start(pins);
            // check reading samples when no samples are available
            TMU.ReadMeasureAverage(pins, results_average, 0.0);
            CHECK_EQUAL(invalid, results_average);
            TMU.ReadMeasureSamples(pins, results_samples, 0.0);
            CHECK_EQUAL(invalid, results_samples);
            TMU.SetTimeout(2.0);
        }

        // resize the results array to the expected number of samples
        results_samples.Resize(pins.GetNumPins(), 1, SV_CONTENT_LOSE);
    
        // Set for a single slope
        TMU.SetRiseTimeMeasure(pins);
        VI.ForceV(pins, 0.0, wfRange);
        
        if(500.0e-6 > sel_irange[sel_index])
        {
            TIME.Wait(100.0e-3);
        }
        else
        {
            TIME.Wait(1.0e-3);
        }

        TMU.ReadStatus(pins, status, TMU_STATUS_IDLE);
        TMU.Start(pins);
        TMU.ReadStatus(pins, status, TMU_STATUS_MEASURING);

        VI.ForceV(pins, vhigh, wfRange);

        TMU.ReadMeasureSamples(pins, results_samples, exp_risetime);
        CHECK_CLOSE(exp_risetime, results_samples, exp_tolerance);
        CHECK_EQUAL(1, results_samples.GetSize(1));

        TMU.ReadMeasureAverage(pins, results_average, exp_risetime);
        CHECK_CLOSE(exp_risetime, results_average, exp_tolerance);

        VI.ForceV(pins, 0.0, wfRange);
        VI.Gate(pins, VI_GATE_OFF_HIZ);
        VI.Disconnect(pins);
        
        VI.Initialize(pins);
    }
}

#endif //ENABLE_RISETIME_I

#ifdef ENABLE_FALLTIME_V
TEST(Falltime_Voltage)
{
    OutputDecorator decorator("Falltime_Voltage");

    PinML pins("allPins");
    CHECK(pins.Valid());
    
    VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.ConnectDZ(pins, VI_MODE_REMOTE);
    VI.Gate(pins, VI_GATE_ON);
    VI.ForceV(pins, 1.0, 20.0);

    TMU.SetMeasureMode(pins, TMU_MEASURE_VOLTAGE);
    TMU.SetVohVol( pins, 2.4, 0.4);

//------------------- Arbitrary Waveform --------------------    
    unsigned int wfSamples = 40;
    double       wfSampleRate = 4000;
    unsigned int wfLoopCount = 0;
    double       wfRange = 20.0;

    VI.DeleteAllWaveforms();
    VI.DefineWaveform( "MyArbWave", pins, VI_FORCE_V );
    VI.SetWaveformRange( "MyArbWave", wfRange );
    VI.SetWaveformSampleRate( "MyArbWave", wfSampleRate );
    VI.SetWaveformLoopCount( "MyArbWave", wfLoopCount );

    FloatS1D dataS1D(wfSamples);
    RWFloatS1DIter dataS1DItr(dataS1D.Begin());
    for( int ii =0; ii < wfSamples; ++ii, ++dataS1DItr )
    {
        if( (ii & 1) == 0)
        {
            (*dataS1DItr) = 3.0;
        }
        else
        {
            (*dataS1DItr) = 0.0;
        }
    }

    FloatM1D dataM1D(dataS1D);
    VI.LoadWaveform( "MyArbWave", dataM1D);
    VI.SelectWaveform("MyArbWave", pins);
    VI.PrepareWaveform();
    
    FloatM2D results_samples (pins.GetNumPins());
    FloatM1D results_average (pins.GetNumPins());

    TMU.SetTimeout(2.0);
    TMU.SetTrigger(pins, pins, TMU_TRIGGER_IMMEDIATE);

    const int num_tests = 4;
    int num_args[num_tests]     = {1, 2,    2,  4};
    int num_samples[num_tests]  = {1, 100,  50, 8};
    const double exp_falltime   = 6.5e-6;
    const double exp_tolerance  = 1.5e-6; //500.0e-9;
    SITE firstSite = ActiveSites.Begin().GetValue();    
    
    double invalid = TMU.GetInvalidMeasureValue(pins)[firstSite][0];
    
    TMUStatusM1D status;
    TMU.ReadStatus(pins, status, TMU_STATUS_IDLE);
    CHECK_EQUAL(TMU_STATUS_IDLE, status);
    
    for(int i_test = 0; i_test < num_tests; ++i_test)
    {
        // resize the results array to the expected number of samples
        results_samples.Resize(pins.GetNumPins(), num_samples[i_test], SV_CONTENT_LOSE);
        
        switch(num_args[i_test])
        {
            case 1:
                TMU.SetFallTimeMeasure(pins);
                break;
            case 2:
                TMU.SetFallTimeMeasure(pins, num_samples[i_test]);
                break;
            case 4:
                VI.ForceV(pins, 3.0, wfRange);
                TIME.Wait(1.0e-3);
                VI.StartWaveform(pins);
                TMU.MeasureFallTime(pins, num_samples[i_test], results_samples, 0.0);
                TMU.ReadStatus(pins, status, TMU_STATUS_IDLE);
                CHECK_EQUAL(TMU_STATUS_IDLE, status);
                VI.StopWaveform(pins);
                CHECK_CLOSE(exp_falltime, results_samples, exp_tolerance);
                CHECK_EQUAL(num_samples[i_test], results_samples.GetSize(1));
                break;
        }
        CHECK_EQUAL(TMU_MEASURE_FALL_TIME, TMU.GetMeasurementType(pins));
        CHECK_EQUAL(num_samples[i_test], TMU.GetMeasureSamples(pins));
        
        TMU.ReadStatus(pins, status, TMU_STATUS_IDLE);
        CHECK_EQUAL(TMU_STATUS_IDLE, status);
        
        VI.ForceV(pins, 3.0, wfRange);
        TIME.Wait(1.0e-3);
        
        TMU.Start(pins);
        VI.StartWaveform(pins);
        if(minsamples_readstatus < num_samples[i_test]) 
        {
            // only when multiple samples are capture
            // capture is sometimes already finished on low sample counts
            TMU.ReadStatus(pins, status, TMU_STATUS_MEASURING);
            CHECK_EQUAL(TMU_STATUS_MEASURING, status);
        }
        CHECK_EQUAL(false, TMU.Wait(pins));
        VI.StopWaveform(pins);    

        TMU.ReadStatus(pins, status, TMU_STATUS_IDLE);
        CHECK_EQUAL(TMU_STATUS_IDLE, status);
    
        TMU.ReadMeasureSamples(pins, results_samples, exp_falltime);
        CHECK_CLOSE(exp_falltime, results_samples, exp_tolerance);
        CHECK_EQUAL(num_samples[i_test], results_samples.GetSize(1));

        TMU.ReadMeasureAverage(pins, results_average, exp_falltime);
        CHECK_CLOSE(exp_falltime, results_average, exp_tolerance);
        
        TMU.SetTimeout(0.1);
        TMU.Start(pins);
        // check reading samples when no samples are available
        TMU.ReadMeasureAverage(pins, results_average, 0.0);
        CHECK_EQUAL(invalid, results_average);
        TMU.ReadMeasureSamples(pins, results_samples, 0.0);
        CHECK_EQUAL(invalid, results_samples);
        TMU.SetTimeout(2.0);
    }
    
    // resize the results array to the expected number of samples
    results_samples.Resize(pins.GetNumPins(), 1, SV_CONTENT_LOSE);
    
    // Set for a single slope
    TMU.SetFallTimeMeasure(pins);
    VI.ForceV(pins, 3.0, wfRange);
    TIME.Wait(1.0e-3);
    
    TMU.ReadStatus(pins, status, TMU_STATUS_IDLE);
    TMU.Start(pins);
    TMU.ReadStatus(pins, status, TMU_STATUS_MEASURING);
    VI.ForceV(pins, 0.0, wfRange);
    
    TMU.ReadMeasureSamples(pins, results_samples, exp_falltime);
    CHECK_CLOSE(exp_falltime, results_samples, exp_tolerance);
    CHECK_EQUAL(1, results_samples.GetSize(1));

    TMU.ReadMeasureAverage(pins, results_average, exp_falltime);
    CHECK_CLOSE(exp_falltime, results_average, exp_tolerance);

    VI.Gate(pins, VI_GATE_OFF_HIZ);
    VI.Disconnect(pins);
}
#endif //ENABLE_FALLTIME_V

#ifdef ENABLE_FALLTIME_I
TEST(Falltime_Current)
{
    OutputDecorator decorator("Falltime_Current");
    
    const int sel_num = 8;
    const char* sel_pins[sel_num]       = {  "pin_IR5uA",  "pin_IR25uA", "pin_IR25uA","pin_IR250uA", "pin_IR2m5A", "pin_IR25mA" , "pin_IR500mA",   "pin_IR1A" };
    const double sel_vrange[sel_num]    = {        20.0 ,         20.0 ,        20.0 ,        20.0 ,        20.0 ,        20.0  ,         6.0  ,         2.5  };
    const double sel_irange[sel_num]    = {      5.0e-6 ,       5.0e-6 ,     25.0e-6 ,    250.0e-6 ,      2.5e-3 ,     25.0e-3  ,         0.5  ,         1.0  };
    const double sel_vhigh[sel_num]     = {         3.0 ,          0.6 ,         3.0 ,         3.0 ,         3.0 ,         3.0  ,         2.4  ,         1.6  };
    const double sel_cmp_i_hi[sel_num]  = {      2.4e-6 ,       2.4e-6 ,     12.0e-6 ,    120.0e-6 ,      1.2e-3 ,     12.0e-3  ,     80.0e-3  ,    150.0e-3  };
    const double sel_cmp_i_lo[sel_num]  = {      0.4e-6 ,       0.4e-6 ,      2.0e-6 ,     20.0e-6 ,      0.2e-3 ,      2.0e-3  ,     15.0e-3  ,     50.0e-3  };
    const double sel_exp_val[sel_num]   = {      1.0e-6 ,       3.0e-3 ,    550.0e-6 ,     80.0e-6 ,      6.5e-6 ,      6.5e-6  ,      4.0e-6  ,      6.5e-6  };
    const double sel_exp_tol[sel_num]   = {    1.4e-6 ,       1.4e-3 ,    267.0e-6 ,     27.0e-6 ,      1.4e-6 ,      1.4e-6  ,      1.4e-6  ,      1.4e-6  };
    
    for(int sel_index = 0; sel_index < sel_num; ++sel_index)
    {
        PinML pins(sel_pins[sel_index]);
        CHECK(pins.Valid());
        
        VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
        VI.ConnectDZ(pins, VI_MODE_REMOTE);
        VI.Gate(pins, VI_GATE_ON);
        VI.ForceV(pins, 1.0, sel_vrange[sel_index]);
        VI.SetMeasureIRange(pins, sel_irange[sel_index]);
        
        if(50.0e-3 > sel_irange[sel_index])
        {
            VI.SetClampsI(pins, sel_irange[sel_index]);
        }
        else
        {
            VI.SetClampsI(pins, sel_irange[sel_index], -0.1);
        }

        TMU.SetMeasureMode(pins, TMU_MEASURE_CURRENT);
        TMU.SetIohIol( pins, sel_cmp_i_hi[sel_index], sel_cmp_i_lo[sel_index]);

    //------------------- Arbitrary Waveform --------------------    
        unsigned int wfSamples = 40;
        double       wfSampleRate = 4000;
        unsigned int wfLoopCount = 0;
        double       wfRange = sel_vrange[sel_index];
        double       vhigh = sel_vhigh[sel_index];

        if(10.0e-6 > sel_irange[sel_index])
        {
            wfSampleRate = 50;
        }
        else if(500.0e-6 > sel_irange[sel_index])
        {
            wfSampleRate = 500;
        }
        
        VI.DeleteAllWaveforms();
        VI.DefineWaveform( "MyArbWave", pins, VI_FORCE_V );
        VI.SetWaveformRange( "MyArbWave", wfRange );
        VI.SetWaveformSampleRate( "MyArbWave", wfSampleRate );
        VI.SetWaveformLoopCount( "MyArbWave", wfLoopCount );

        FloatS1D dataS1D(wfSamples);
        RWFloatS1DIter dataS1DItr(dataS1D.Begin());
        for( int ii =0; ii < wfSamples; ++ii, ++dataS1DItr )
        {
            if( (ii & 1) == 0)
            {
                (*dataS1DItr) = vhigh;
            }
            else
            {
                (*dataS1DItr) = 0.0;
            }
        }

        FloatM1D dataM1D(dataS1D);
        VI.LoadWaveform( "MyArbWave", dataM1D);
        VI.SelectWaveform("MyArbWave", pins);
        VI.PrepareWaveform();

        FloatM2D results_samples (pins.GetNumPins());
        FloatM1D results_average (pins.GetNumPins());

        TMU.SetTimeout(20.0);
        TMU.SetTrigger(pins, pins, TMU_TRIGGER_IMMEDIATE);

        const int num_tests = 4;
        int num_args[num_tests]     = {1, 2,    2,  4};
        int num_samples[num_tests]  = {1, 10,  50, 8};
        const double exp_falltime   = sel_exp_val[sel_index];
        const double exp_tolerance  = sel_exp_tol[sel_index];
        SITE firstSite = ActiveSites.Begin().GetValue();    
        
        double invalid = TMU.GetInvalidMeasureValue(pins)[firstSite][0];

        TMUStatusM1D status;
        TMU.ReadStatus(pins, status, TMU_STATUS_IDLE);
        CHECK_EQUAL(TMU_STATUS_IDLE, status);

        for(int i_test = 0; i_test < num_tests; ++i_test)
        {
            // resize the results array to the expected number of samples
            results_samples.Resize(pins.GetNumPins(), num_samples[i_test], SV_CONTENT_LOSE);
        
            switch(num_args[i_test])
            {
                case 1:
                    TMU.SetFallTimeMeasure(pins);
                    break;
                case 2:
                    TMU.SetFallTimeMeasure(pins, num_samples[i_test]);
                    break;
                case 4:
                    VI.ForceV(pins, vhigh, wfRange);
                    TIME.Wait(10.0e-3);
                    VI.StartWaveform(pins);
                    TMU.MeasureFallTime(pins, num_samples[i_test], results_samples, 0.0);
                    TMU.ReadStatus(pins, status, TMU_STATUS_IDLE);
                    CHECK_EQUAL(TMU_STATUS_IDLE, status);
                    VI.StopWaveform(pins);
                    CHECK_CLOSE(exp_falltime, results_samples, exp_tolerance);
                    CHECK_EQUAL(num_samples[i_test], results_samples.GetSize(1));
                    break;
            }
            CHECK_EQUAL(TMU_MEASURE_FALL_TIME, TMU.GetMeasurementType(pins));
            CHECK_EQUAL(num_samples[i_test], TMU.GetMeasureSamples(pins));

            TMU.ReadStatus(pins, status, TMU_STATUS_IDLE);
            CHECK_EQUAL(TMU_STATUS_IDLE, status);

            VI.ForceV(pins, vhigh, wfRange);
            TIME.Wait(10.0e-3);

            TMU.Start(pins);
            VI.StartWaveform(pins);
            if(minsamples_readstatus < num_samples[i_test]) 
            {
                // only when multiple samples are capture
                // capture is sometimes already finished on low sample counts
                TMU.ReadStatus(pins, status, TMU_STATUS_MEASURING);
                CHECK_EQUAL(TMU_STATUS_MEASURING, status);
            }
            TIME.Wait(100.0e-3);
            CHECK_EQUAL(false, TMU.Wait(pins));
            VI.StopWaveform(pins);    
            VI.ForceV(pins, 0.0, wfRange);
            TIME.Wait(10.0e-3);

            TMU.ReadStatus(pins, status, TMU_STATUS_IDLE);
            CHECK_EQUAL(TMU_STATUS_IDLE, status);

            TMU.ReadMeasureSamples(pins, results_samples, exp_falltime);
            CHECK_CLOSE(exp_falltime, results_samples, exp_tolerance);
            CHECK_EQUAL(num_samples[i_test], results_samples.GetSize(1));

            TMU.ReadMeasureAverage(pins, results_average, exp_falltime);
            CHECK_CLOSE(exp_falltime, results_average, exp_tolerance);

            TMU.SetTimeout(0.1);
            TMU.Start(pins);
            // check reading samples when no samples are available
            TMU.ReadMeasureAverage(pins, results_average, 0.0);
            CHECK_EQUAL(invalid, results_average);
            TMU.ReadMeasureSamples(pins, results_samples, 0.0);
            CHECK_EQUAL(invalid, results_samples);
            TMU.SetTimeout(2.0);
        }
        
        // resize the results array to the expected number of samples
        results_samples.Resize(pins.GetNumPins(), 1, SV_CONTENT_LOSE);

        // Set for a single slope
        TMU.SetFallTimeMeasure(pins);
        VI.ForceV(pins, vhigh, wfRange);
        
        if(500.0e-6 > sel_irange[sel_index])
        {
            TIME.Wait(100.0e-3);
        }
        else
        {
            TIME.Wait(1.0e-3);
        }

        TMU.ReadStatus(pins, status, TMU_STATUS_IDLE);
        TMU.Start(pins);
        TMU.ReadStatus(pins, status, TMU_STATUS_MEASURING);
        VI.ForceV(pins, 0.0, wfRange);

        TMU.ReadMeasureSamples(pins, results_samples, exp_falltime);
        CHECK_CLOSE(exp_falltime, results_samples, exp_tolerance);
        CHECK_EQUAL(1, results_samples.GetSize(1));

        TMU.ReadMeasureAverage(pins, results_average, exp_falltime);
        CHECK_CLOSE(exp_falltime, results_average, exp_tolerance);

        VI.Gate(pins, VI_GATE_OFF_HIZ);
        VI.Disconnect(pins);
        
        VI.Initialize(pins);
    }
}
#endif //ENABLE_FALLTIME_I

#ifdef ENABLE_PULSEWIDTH
TEST(PulseWidth)
{
    OutputDecorator decorator("PulseWidth");

    PinML pins("allPins");
    CHECK(pins.Valid());
    
    VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.ConnectDZ(pins, VI_MODE_REMOTE);
    VI.Gate(pins, VI_GATE_ON);
    VI.ForceV(pins, 1.0, 20.0);

    TMU.SetMeasureMode(pins, TMU_MEASURE_VOLTAGE);
    TMU.SetVohVol( pins, 2.4, 0.4);

//------------------- Arbitrary Waveform --------------------    
    unsigned int wfSamples = 40;
    double       wfSampleRate = 4000;
    unsigned int wfLoopCount = 0;
    double       wfRange = 20.0;

    VI.DeleteAllWaveforms();
    VI.DefineWaveform( "MyArbWave", pins, VI_FORCE_V );
    VI.SetWaveformRange( "MyArbWave", wfRange );
    VI.SetWaveformSampleRate( "MyArbWave", wfSampleRate );
    VI.SetWaveformLoopCount( "MyArbWave", wfLoopCount );

    FloatS1D dataS1D(wfSamples);
    RWFloatS1DIter dataS1DItr(dataS1D.Begin());
    for( int ii =0; ii < wfSamples; ++ii, ++dataS1DItr )
    {
        if( (ii & 1) == 0)
        {
            (*dataS1DItr) = 0.0;
        }
        else
        {
            (*dataS1DItr) = 3.0;
        }
    }

    FloatM1D dataM1D(dataS1D);
    VI.LoadWaveform( "MyArbWave", dataM1D);
    VI.SelectWaveform("MyArbWave", pins);
    VI.PrepareWaveform();
    
    FloatM2D results_samples (pins.GetNumPins());
    FloatM1D results_average (pins.GetNumPins());

    TMU.SetTimeout(2.0);
    TMU.SetTrigger(pins, pins, TMU_TRIGGER_IMMEDIATE);

    const int num_tests = 5;
    const int num_edges = 2;
    const int num_comp = 2;
    int num_args[num_tests]     = {1, 2,    2,  4, 5};
    int num_samples[num_tests]  = {1, 100,  50, 1, 20};
    TMUEdgeTypeS edges[num_edges]       = { TMU_RISING_EDGE, TMU_FALLING_EDGE };
    TMUComparatorS cmp_start[num_comp]  = { TMU_CMP_HIGH, TMU_CMP_LOW };
    TMUComparatorS cmp_stop[num_comp]   = { TMU_CMP_HIGH, TMU_CMP_LOW };
    
    TMUStatusM1D status;
    TMU.ReadStatus(pins, status, TMU_STATUS_IDLE);
    CHECK_EQUAL(TMU_STATUS_IDLE, status);
    
    const double exp_pulsewidth = 250.0e-6;
    const double exp_tolerance  = 25.0e-6;
    SITE firstSite = ActiveSites.Begin().GetValue();    
    
    double invalid = TMU.GetInvalidMeasureValue(pins)[firstSite][0];

    for(int i_edge = 0; i_edge < num_edges; ++i_edge)
    {
        for(int i_cmp_start = 0; i_cmp_start < num_comp; ++i_cmp_start)
        {
            for(int i_cmp_stop = 0; i_cmp_stop < num_comp; ++i_cmp_stop)
            {
                for(int i_test = 0; i_test < num_tests; ++i_test)
                {
                    // resize the results array to the expected number of samples
                    results_samples.Resize(pins.GetNumPins(), num_samples[i_test], SV_CONTENT_LOSE);
        
                    switch(num_args[i_test])
                    {
                        case 1:
                            TMU.SetPulseWidthMeasure(pins, edges[i_edge], cmp_start[i_cmp_start], cmp_stop[i_cmp_stop]);
                            break;
                        case 2:
                            TMU.SetPulseWidthMeasure(pins, edges[i_edge], cmp_start[i_cmp_start], cmp_stop[i_cmp_stop], num_samples[i_test]);
                            break;
                        case 4:
                            VI.StartWaveform(pins);
                            TMU.MeasurePulseWidth(pins, edges[i_edge], cmp_start[i_cmp_start], cmp_stop[i_cmp_stop], results_average, 0.0);
                            TMU.ReadStatus(pins, status, TMU_STATUS_IDLE);
                            CHECK_EQUAL(TMU_STATUS_IDLE, status);
                            VI.StopWaveform(pins);
                            CHECK_CLOSE(exp_pulsewidth, results_average, exp_tolerance);
                            break;
                        case 5:
                            VI.StartWaveform(pins);
                            TMU.MeasurePulseWidth(pins, edges[i_edge], cmp_start[i_cmp_start], cmp_stop[i_cmp_stop], num_samples[i_test], results_samples, 0.0);
                            TMU.ReadStatus(pins, status, TMU_STATUS_IDLE);
                            CHECK_EQUAL(TMU_STATUS_IDLE, status);
                            VI.StopWaveform(pins);
                            CHECK_CLOSE(exp_pulsewidth, results_samples, exp_tolerance);
                            CHECK_EQUAL(num_samples[i_test], results_samples.GetSize(1));
                            break;
                    }
                    CHECK_EQUAL(TMU_MEASURE_PULSE_WIDTH, TMU.GetMeasurementType(pins));
                    CHECK_EQUAL(edges[i_edge], TMU.GetStartEdge(pins));
                    CHECK_EQUAL(cmp_start[i_cmp_start], TMU.GetStartComparator(pins));
                    CHECK_EQUAL(cmp_stop[i_cmp_stop], TMU.GetStopComparator(pins));
                    CHECK_EQUAL(num_samples[i_test], TMU.GetMeasureSamples(pins));

                    TMU.ReadStatus(pins, status, TMU_STATUS_IDLE);
                    CHECK_EQUAL(TMU_STATUS_IDLE, status);
    
                    VI.StartWaveform(pins);
                    TMU.Start(pins);
                    if(minsamples_readstatus < num_samples[i_test]) 
                    {
                        // only when multiple samples are capture
                        // capture is sometimes already finished on low sample counts
                        TMU.ReadStatus(pins, status, TMU_STATUS_MEASURING);
                        CHECK_EQUAL(TMU_STATUS_MEASURING, status);
                    }
                    CHECK_EQUAL(false, TMU.Wait(pins));
                    VI.StopWaveform(pins);   
                    VI.ForceV(pins, 0.0, wfRange);
                    TIME.Wait(10.0e-3);

                    TMU.ReadStatus(pins, status, TMU_STATUS_IDLE);
                    CHECK_EQUAL(TMU_STATUS_IDLE, status);
    
                    TMU.ReadMeasureSamples(pins, results_samples, exp_pulsewidth);
                    CHECK_CLOSE(exp_pulsewidth, results_samples, exp_tolerance);
                    CHECK_EQUAL(num_samples[i_test], results_samples.GetSize(1));

                    TMU.ReadMeasureAverage(pins, results_average, exp_pulsewidth);
                    CHECK_CLOSE(exp_pulsewidth, results_average, exp_tolerance);
                    
                    TMU.SetTimeout(0.1);
                    TMU.Start(pins);
                    // check reading samples when no samples are available
                    TMU.ReadMeasureAverage(pins, results_average, 0.0);
                    CHECK_EQUAL(invalid, results_average);
                    TMU.ReadMeasureSamples(pins, results_samples, 0.0);
                    CHECK_EQUAL(invalid, results_samples);
                    TMU.SetTimeout(2.0);                    
                }
            }
        }
    }
    
    // resize the results array to the expected number of samples
    results_samples.Resize(pins.GetNumPins(), 1, SV_CONTENT_LOSE);
    
    // Set for a single pulse
    TMU.SetPulseWidthMeasure(pins, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_CMP_LOW);
    FloatS1D dataS1Dsingle(3);
    dataS1Dsingle[0] = 0.0;
    dataS1Dsingle[1] = 3.0;
    dataS1Dsingle[2] = 0.0;
    VI.SetWaveformLoopCount( "MyArbWave", 1 );
    VI.SetWaveformSampleRate( "MyArbWave", 2000 );
    VI.LoadWaveform( "MyArbWave", dataS1Dsingle);
    VI.SelectWaveform("MyArbWave", pins);
    VI.PrepareWaveform();
    const double exp_pulsewidth_single = 500.0e-6;
    
    VI.ForceV(pins, 0.0, wfRange);
    
    TMU.ReadStatus(pins, status, TMU_STATUS_IDLE);
    TMU.Start(pins);
    VI.StartWaveform(pins);
    TMU.ReadStatus(pins, status, TMU_STATUS_MEASURING);
    
    TMU.ReadMeasureSamples(pins, results_samples, exp_pulsewidth_single);
    CHECK_CLOSE(exp_pulsewidth_single, results_samples, exp_tolerance);
    CHECK_EQUAL(1, results_samples.GetSize(1));

    TMU.ReadMeasureAverage(pins, results_average, exp_pulsewidth_single);
    CHECK_CLOSE(exp_pulsewidth_single, results_average, exp_tolerance);

    VI.Gate(pins, VI_GATE_OFF_HIZ);
    VI.Disconnect(pins);
}
#endif //ENABLE_PULSEWIDTH

#ifdef ENABLE_DUTYCYCLE
TEST(DutyCycle)
{
    OutputDecorator decorator("DutyCycle");

    PinML pins("allPins");
    CHECK(pins.Valid());
    
    VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.ConnectDZ(pins, VI_MODE_REMOTE);
    VI.Gate(pins, VI_GATE_ON);
    VI.ForceV(pins, 1.0, 20.0);

    TMU.SetMeasureMode(pins, TMU_MEASURE_VOLTAGE);
    TMU.SetVohVol( pins, 2.4, 0.4);

//------------------- Arbitrary Waveform --------------------    
    unsigned int wfSamples = 40;
    double       wfSampleRate = 4000;
    unsigned int wfLoopCount = 0;
    double       wfRange = 20.0;

    VI.DeleteAllWaveforms();
    VI.DefineWaveform( "MyArbWave", pins, VI_FORCE_V );
    VI.SetWaveformRange( "MyArbWave", wfRange );
    VI.SetWaveformSampleRate( "MyArbWave", wfSampleRate );
    VI.SetWaveformLoopCount( "MyArbWave", wfLoopCount );

    FloatS1D dataS1D(wfSamples);
    RWFloatS1DIter dataS1DItr(dataS1D.Begin());
    for( int ii =0; ii < wfSamples; ++ii, ++dataS1DItr )
    {
        if( (ii & 1) == 0)
        {
            (*dataS1DItr) = 0.0;
        }
        else
        {
            (*dataS1DItr) = 3.0;
        }
    }

    FloatM1D dataM1D(dataS1D);
    VI.LoadWaveform( "MyArbWave", dataM1D);
    VI.SelectWaveform("MyArbWave", pins);
    VI.PrepareWaveform();
    
    FloatM2D results_samples (pins.GetNumPins());
    FloatM1D results_average (pins.GetNumPins());

    TMU.SetTimeout(2.0);
    TMU.SetTrigger(pins, pins, TMU_TRIGGER_IMMEDIATE);

    const int num_tests = 4;
    const int num_edges = 2;
    int num_args[num_tests]     = {1, 2,   3,  4};
    int num_samples[num_tests]  = {1, 1, 100, 50};
    TMUEdgeTypeS edges[num_edges]       = { TMU_RISING_EDGE, TMU_FALLING_EDGE };
    TMUEdgeTypeS exp_edge;
    const double exp_dutycycle  = 0.5;
    const double exp_tolerance  = 0.05;
    SITE firstSite = ActiveSites.Begin().GetValue();    
    
    double invalid = TMU.GetInvalidMeasureValue(pins)[firstSite][0];
    
    TMUStatusM1D status;
    TMU.ReadStatus(pins, status, TMU_STATUS_IDLE);
    CHECK_EQUAL(TMU_STATUS_IDLE, status);
    
    for(int i_edge = 0; i_edge < num_edges; ++i_edge)
    {
        for(int i_test = 0; i_test < num_tests; ++i_test)
        {
            // resize the results array to the expected number of samples
            results_samples.Resize(pins.GetNumPins(), num_samples[i_test], SV_CONTENT_LOSE);
        
            switch(num_args[i_test])
            {
                case 1:
                    TMU.SetDutyCycleMeasure(pins, 1.0);
                    exp_edge = TMU_RISING_EDGE;
                    break;
                case 2:
                    TMU.SetDutyCycleMeasure(pins, 1.0, edges[i_edge]);
                    exp_edge = edges[i_edge];
                    break;
                case 3:
                    TMU.SetDutyCycleMeasure(pins, 1.0, edges[i_edge], num_samples[i_test]);
                    exp_edge = edges[i_edge];
                case 4:
                    VI.StartWaveform(pins);
                    TMU.MeasureDutyCycle(pins, 1.0, edges[i_edge], num_samples[i_test], results_average, 0.0);
                    TMU.ReadStatus(pins, status, TMU_STATUS_IDLE);
                    CHECK_EQUAL(TMU_STATUS_IDLE, status);
                    VI.StopWaveform(pins);
                    exp_edge = edges[i_edge];
                    CHECK_CLOSE(exp_dutycycle, results_average, exp_tolerance);
                    break;
            }
            CHECK_EQUAL(TMU_MEASURE_DUTY_CYCLE, TMU.GetMeasurementType(pins));
            CHECK_EQUAL(exp_edge, TMU.GetStartEdge(pins));
            CHECK_EQUAL(num_samples[i_test], TMU.GetMeasureSamples(pins));

            TMU.ReadStatus(pins, status, TMU_STATUS_IDLE);
            CHECK_EQUAL(TMU_STATUS_IDLE, status);
    
            VI.StartWaveform(pins);
            TMU.Start(pins);
            if(minsamples_readstatus < num_samples[i_test]) 
            {
                // only when multiple samples are capture
                // capture is sometimes already finished on low sample counts
                TMU.ReadStatus(pins, status, TMU_STATUS_MEASURING);
                CHECK_EQUAL(TMU_STATUS_MEASURING, status);
            }
            CHECK_EQUAL(false, TMU.Wait(pins));
            VI.StopWaveform(pins);    
            VI.ForceV(pins, 0.0, wfRange);
            TIME.Wait(10.0e-3);
            
            TMU.ReadStatus(pins, status, TMU_STATUS_IDLE);
            CHECK_EQUAL(TMU_STATUS_IDLE, status);

            TMU.ReadMeasureSamples(pins, results_samples, exp_dutycycle);
            CHECK_CLOSE(exp_dutycycle, results_samples, exp_tolerance);
            CHECK_EQUAL(num_samples[i_test], results_samples.GetSize(1));

            TMU.ReadMeasureAverage(pins, results_average, exp_dutycycle);
            CHECK_CLOSE(exp_dutycycle, results_average, exp_tolerance);
            
            TMU.SetTimeout(0.1);
            TMU.Start(pins);
            // check reading samples when no samples are available
            TMU.ReadMeasureAverage(pins, results_average, 0.0);
            CHECK_EQUAL(invalid, results_average);
            TMU.ReadMeasureSamples(pins, results_samples, 0.0);
            CHECK_EQUAL(invalid, results_samples);
            TMU.SetTimeout(2.0);
        }
    }
    
    // resize the results array to the expected number of samples
    results_samples.Resize(pins.GetNumPins(), 1, SV_CONTENT_LOSE);
    
    // Set for a single duty cycle
    TMU.SetDutyCycleMeasure(pins, 1.0);
    FloatS1D dataS1Dsingle(2);
    dataS1Dsingle[0] = 0.0;
    dataS1Dsingle[1] = 3.0;
    VI.SetWaveformLoopCount( "MyArbWave", 2 );
    VI.SetWaveformSampleRate( "MyArbWave", 2000 );
    VI.LoadWaveform( "MyArbWave", dataS1Dsingle);
    VI.SelectWaveform("MyArbWave", pins);
    VI.PrepareWaveform();
    
    VI.ForceV(pins, 0.0, wfRange);
    
    TMU.ReadStatus(pins, status, TMU_STATUS_IDLE);
    TMU.Start(pins);
    VI.StartWaveform(pins);
    TMU.ReadStatus(pins, status, TMU_STATUS_MEASURING);
    
    TMU.ReadMeasureSamples(pins, results_samples, exp_dutycycle);
    CHECK_CLOSE(exp_dutycycle, results_samples, exp_tolerance);
    CHECK_EQUAL(1, results_samples.GetSize(1));

    TMU.ReadMeasureAverage(pins, results_average, exp_dutycycle);
    CHECK_CLOSE(exp_dutycycle, results_average, exp_tolerance);

    VI.Gate(pins, VI_GATE_OFF_HIZ);
    VI.Disconnect(pins);
}
#endif //ENABLE_DUTYCYCLE

#ifdef ENABLE_DIGITIZE
TEST(Digitize)
{
    OutputDecorator decorator("Digitize");

    PinML pins("allPins");
    CHECK(pins.Valid());
    
    VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.ConnectDZ(pins, VI_MODE_REMOTE);
    VI.Gate(pins, VI_GATE_ON);
    VI.ForceV(pins, 1.0, 20.0);

    TMU.SetMeasureMode(pins, TMU_MEASURE_VOLTAGE);
    TMU.SetVohVol( pins, 2.4, 0.4);

//------------------- Arbitrary Waveform --------------------    
    unsigned int wfSamples = 40;
    double       wfSampleRate = 4000;
    unsigned int wfLoopCount = 0;
    double       wfRange = 20.0;

    VI.DeleteAllWaveforms();
    VI.DefineWaveform( "MyArbWave", pins, VI_FORCE_V );
    VI.SetWaveformRange( "MyArbWave", wfRange );
    VI.SetWaveformSampleRate( "MyArbWave", wfSampleRate );
    VI.SetWaveformLoopCount( "MyArbWave", wfLoopCount );

    FloatS1D dataS1D(wfSamples);
    RWFloatS1DIter dataS1DItr(dataS1D.Begin());
    for( int ii =0; ii < wfSamples; ++ii, ++dataS1DItr )
    {
        if( (ii & 1) == 0)
        {
            (*dataS1DItr) = 0.0;
        }
        else
        {
            (*dataS1DItr) = 3.0;
        }
    }

    FloatM1D dataM1D(dataS1D);
    VI.LoadWaveform( "MyArbWave", dataM1D);
    VI.SelectWaveform("MyArbWave", pins);
    VI.PrepareWaveform();
        
    FloatM2D results_samples (pins.GetNumPins());
    FloatM1D results_average (pins.GetNumPins());

    TMU.SetTimeout(2.0);
    TMU.SetTrigger(pins, pins, TMU_TRIGGER_IMMEDIATE);

    const int num_tests = 4;
    const int num_edges = 2;
    const int num_modes = 2;
    int num_args[num_tests]     = {1, 2,    3,  4};
    int num_samples[num_tests]  = {1, 100,  50, 1};
    TMUEdgeTypeS edges[num_edges]       = { TMU_RISING_EDGE, TMU_FALLING_EDGE };
    TMUDigitizeModeS digmode[num_modes] = { TMU_DIGITIZE_ABSOLUTE, TMU_DIGITIZE_RELATIVE };
    
    TMUEdgeTypeS exp_edge;
    const double exp_digitize = 250.0e-6;
    const double exp_tolerance = 25.0e-6;
    SITE firstSite = ActiveSites.Begin().GetValue();    
    
    double invalid = TMU.GetInvalidMeasureValue(pins)[firstSite][0];

    TMUStatusM1D status;
    TMU.ReadStatus(pins, status, TMU_STATUS_IDLE);
    CHECK_EQUAL(TMU_STATUS_IDLE, status);
    
    for(int i_edge = 0; i_edge < num_edges; ++i_edge)
    {
        for(int i_mode = 0; i_mode < num_modes; ++i_mode)
        {
            for(int i_test = 0; i_test < num_tests; ++i_test)
            {
                // resize the results array to the expected number of samples
                results_samples.Resize(pins.GetNumPins(), num_samples[i_test], SV_CONTENT_LOSE);
        
                switch(num_args[i_test])
                {
                    case 1:
                        TMU.SetDigitizeMeasure(pins, 1.0, digmode[i_mode]);
                        exp_edge = TMU_RISING_EDGE;
                        break;
                    case 2:
                        TMU.SetDigitizeMeasure(pins, 1.0, num_samples[i_test], digmode[i_mode]);
                        exp_edge = TMU_RISING_EDGE;
                        break;
                    case 3:
                        TMU.SetDigitizeMeasure(pins, 1.0, num_samples[i_test], edges[i_edge], digmode[i_mode]);
                        exp_edge = edges[i_edge];
                        break;
                    case 4:
                        VI.StartWaveform(pins);
                        TMU.MeasureDigitize(pins, 1.0, num_samples[i_test], edges[i_edge], digmode[i_mode], results_samples, 0.0);
                        TMU.ReadStatus(pins, status, TMU_STATUS_IDLE);
                        CHECK_EQUAL(TMU_STATUS_IDLE, status);
                        VI.StopWaveform(pins);
                        exp_edge = edges[i_edge];
                        
                        if(1 < num_samples[i_test])
                        {
                            for( SiteIter sp = ActiveSites.Begin(); !sp.End(); ++sp)
                            {
                                for(int ipins = 0; ipins < pins.GetNumPins(); ++ipins)
                                {
                                    double prev_result = 0.0;
                                    
                                    if(TMU_DIGITIZE_ABSOLUTE == digmode[i_mode])
                                    {
                                        prev_result = results_samples[*sp][ipins][0];
                                    }
                                    
                                    for(int i = 1; i < results_samples.GetSize(1); ++i)
                                    {
                                        CHECK_CLOSE(exp_digitize, results_samples[*sp][ipins][i] - prev_result, exp_tolerance);
                                        if(TMU_DIGITIZE_ABSOLUTE == digmode[i_mode])
                                        {
                                            prev_result = results_samples[*sp][ipins][i];
                                        }
                                    }
                                }
                            }
                        }
                        else
                        {
                            CHECK_CLOSE(0.0, results_samples, 2.7 * exp_digitize);
                        }
                        break;
                }
                CHECK_EQUAL(TMU_MEASURE_DIGITIZED, TMU.GetMeasurementType(pins));
                CHECK_EQUAL(digmode[i_mode], TMU.GetDigitizeMode(pins));
                CHECK_EQUAL(exp_edge, TMU.GetStartEdge(pins));
                CHECK_EQUAL(num_samples[i_test], TMU.GetMeasureSamples(pins));

                TMU.ReadStatus(pins, status, TMU_STATUS_IDLE);
                CHECK_EQUAL(TMU_STATUS_IDLE, status);
    
                VI.StartWaveform(pins);
                TMU.Start(pins);
                if(minsamples_readstatus < num_samples[i_test]) 
                {
                    // only when multiple samples are capture
                    // capture is sometimes already finished on low sample counts
                    TMU.ReadStatus(pins, status, TMU_STATUS_MEASURING);
                    CHECK_EQUAL(TMU_STATUS_MEASURING, status);
                }
                CHECK_EQUAL(false, TMU.Wait(pins));
                VI.StopWaveform(pins);
                VI.ForceV(pins, 0.0, wfRange);
                TIME.Wait(10.0e-3);
                
                TMU.ReadStatus(pins, status, TMU_STATUS_IDLE);
                CHECK_EQUAL(TMU_STATUS_IDLE, status);

                TMU.ReadMeasureSamples(pins, results_samples, exp_digitize);
                CHECK_EQUAL(num_samples[i_test], results_samples.GetSize(1));
                
                if(1 < num_samples[i_test])
                {
                    for( SiteIter sp = ActiveSites.Begin(); !sp.End(); ++sp)
                    {
                        for(int ipins = 0; ipins < pins.GetNumPins(); ++ipins)
                        {
                            double prev_result = 0.0;
                                    
                            if(TMU_DIGITIZE_ABSOLUTE == digmode[i_mode])
                            {
                                prev_result = results_samples[*sp][ipins][0];
                            }

                            for(int i = 1; i < results_samples.GetSize(1); ++i)
                            {
                                CHECK_CLOSE(exp_digitize, results_samples[*sp][ipins][i] - prev_result, exp_tolerance);
                                if(TMU_DIGITIZE_ABSOLUTE == digmode[i_mode])
                                {
                                    prev_result = results_samples[*sp][ipins][i];
                                }
                            }
                        }
                    }
                }
                else
                {  
                    CHECK_CLOSE(0.0, results_samples, 2.7* exp_digitize);
                }
                
                TMU.SetTimeout(0.1);
                TMU.Start(pins);
                // check reading samples when no samples are available
                TMU.ReadMeasureAverage(pins, results_average, 0.0);
                CHECK_EQUAL(invalid, results_average);
                TMU.ReadMeasureSamples(pins, results_samples, 0.0);
                CHECK_EQUAL(invalid, results_samples);
                TMU.SetTimeout(2.0);
            }
        }
    }

    VI.Gate(pins, VI_GATE_OFF_HIZ);
    VI.Disconnect(pins);
}
#endif //ENABLE_DIGITIZE

#ifdef ENABLE_DELAY
TEST(Delay)
{
    OutputDecorator decorator("Delay");

    PinML allPins = "allPins";
    CHECK(allPins.Valid());
    
    VI.Connect(allPins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.ConnectDZ(allPins, VI_MODE_REMOTE);
    VI.Gate(allPins, VI_GATE_ON);
    VI.ForceV(allPins, 0.0, 20.0);

    TMU.SetMeasureMode(allPins, TMU_MEASURE_VOLTAGE);
    TMU.SetVohVol( allPins, 2.4, 0.4);

//------------------- Arbitrary Waveform --------------------    
    unsigned int wfSamples = 80;
    double       wfSampleRate = 4000;
    unsigned int wfLoopCount = 0;
    double       wfRange = 20.0;

    VI.DeleteAllWaveforms();
    VI.DefineWaveform( "MyArbWave", allPins, VI_FORCE_V );
    VI.SetWaveformRange( "MyArbWave", wfRange );
    VI.SetWaveformSampleRate( "MyArbWave", wfSampleRate );
    VI.SetWaveformLoopCount( "MyArbWave", wfLoopCount );
    
    VI.DefineWaveform( "MyArbWaveInv", allPins, VI_FORCE_V );
    VI.SetWaveformRange( "MyArbWaveInv", wfRange );
    VI.SetWaveformSampleRate( "MyArbWaveInv", wfSampleRate );
    VI.SetWaveformLoopCount( "MyArbWaveInv", wfLoopCount );

    TMU.SetTimeout(2.0);
    TMU.SetTrigger(allPins, allPins, TMU_TRIGGER_IMMEDIATE);
    
    const int num_tests = 5;
    const int num_edges = 2;
    const int num_comp = 2;
    std::string sel_pins[num_tests]     = {"pin1","pin1","pin1","pin1","pin1"};
    std::string sel_refPins[num_tests]  = {"pin2","pin2","pin2","pin2","pin2"};
    int num_args[num_tests]             = {1, 2,    2,  4, 5};
    int num_samples[num_tests]          = {1, 100,  50, 1, 20};
    TMUEdgeTypeS start_edges[num_edges] = { TMU_RISING_EDGE, TMU_FALLING_EDGE };
    TMUEdgeTypeS stop_edges[num_edges]  = { TMU_RISING_EDGE, TMU_FALLING_EDGE };
    TMUComparatorS cmp_start[num_comp]  = { TMU_CMP_HIGH, TMU_CMP_LOW };
    TMUComparatorS cmp_stop[num_comp]   = { TMU_CMP_HIGH, TMU_CMP_LOW };
    
    double slew_correction[4][4] = 
    {
        { 0.0,-5.0,-5.0, 0.0},
        {+5.0, 0.0, 0.0,+7.0},
        {+5.0, 0.0, 0.0,+7.5},
        { 0.0,-7.0,-7.5, 0.0},
    };
    
    int period_correction[4][4] = 
    {
        { 0, 0,+1,+1},
        { 0, 0,+1,+1},
        {-1,-1, 0, 0},
        {-1,-1, 0, 0},
    };
    
    const int frame_size = 8;
    int pulses_pin[num_tests]           = { 3, 4, 5, 5, 7};
    int pulses_refpin[num_tests]        = { 1, 1, 1, 3, 2};
        
    const double exp_tolerance  = 5.0e-6; // allow for some variation in instruments
    const double wf_period = 250.0e-6; // TODO: calculate of the waveform settings when waveforms are fully fixed
    SITE firstSite = ActiveSites.Begin().GetValue();    
    
    double invalid = TMU.GetInvalidMeasureValue(allPins)[firstSite][0];

    for(int i_start_edge = 0; i_start_edge < num_edges; ++i_start_edge)
    {
        for(int i_stop_edge = 0; i_stop_edge < num_edges; ++i_stop_edge)
        {
            for(int i_cmp_start = 0; i_cmp_start < num_comp; ++i_cmp_start)
            {
                for(int i_cmp_stop = 0; i_cmp_stop < num_comp; ++i_cmp_stop)
                {
                    for(int i_test = 0; i_test < num_tests; ++i_test)
                    {
                        PinML pins = sel_pins[i_test].c_str();
                        PinML refPins = sel_refPins[i_test].c_str();
                        PinML currPins = pins;
                        currPins += refPins;
                        
                        FloatS1D dataS1D(wfSamples);
                        RWFloatS1DIter dataS1DItr(dataS1D.Begin());
                        FloatS1D dataS1DInv(wfSamples);
                        RWFloatS1DIter dataS1DInvItr(dataS1DInv.Begin());
                        for( int ptr =0; ptr < wfSamples; ++ptr, ++dataS1DItr, ++dataS1DInvItr)
                        {
                            if((ptr%frame_size) == pulses_pin[i_test])
                            {
                                (*dataS1DItr) = 3.0;
                            }
                            else
                            {
                                (*dataS1DItr) = 0.0;
                            }

                            if((ptr%frame_size) == pulses_refpin[i_test])
                            {
                                (*dataS1DInvItr) = 3.0;
                            }
                            else
                            {
                                (*dataS1DInvItr) = 0.0;
                            }
                        }
                        FloatM1D dataM1D(dataS1D);
                        FloatM1D dataM1DInv(dataS1DInv);
                        VI.LoadWaveform( "MyArbWave", dataM1D);
                        VI.LoadWaveform( "MyArbWaveInv", dataM1DInv);
                        
                        VI.SelectWaveform("MyArbWave", pins);
                        VI.SelectWaveform("MyArbWaveInv", refPins);
                        VI.PrepareWaveform();
                        
                        TMUStatusM1D status;
                        TMUStatusM1D statusAllPins;
                        TMU.ReadStatus(currPins, statusAllPins, TMU_STATUS_IDLE);
                        CHECK_EQUAL(TMU_STATUS_IDLE, statusAllPins);
                        
                        const int corr_i = (2 * i_start_edge) + i_cmp_start;
                        const int corr_j = (2 * i_stop_edge) + i_cmp_stop;
                        
                        double exp_results  = ((pulses_pin[i_test] - pulses_refpin[i_test]) * wf_period);   // base expected result based on the number of periods
                        exp_results        += (wf_period * period_correction[corr_i][corr_j]);              // correct period difference (start or end of a period)
                        exp_results        += (slew_correction[corr_i][corr_j] * 1.0e-6);                   // correct slew difference (rise/fall time)
                        
                        // reversed results when pin triggered before refpin
                        double exp_resultsN = ((frame_size - (pulses_pin[i_test] - pulses_refpin[i_test])) * -wf_period);  // base expected result based on the number of periods
                        exp_resultsN       += (wf_period * period_correction[corr_i][corr_j]);              // correct period difference (start or end of a period)
                        exp_resultsN       += (slew_correction[corr_i][corr_j] * 1.0e-6);                   // correct slew difference (rise/fall time)
                        
                        VI.ForceV(currPins, 0.0, 20.0);
                        
                        FloatM2D results_samples(pins.GetNumPins());
                        FloatM1D results_average(pins.GetNumPins());
                        
                        switch(num_args[i_test])
                        {
                            case 1:
                                TMU.SetDelayMeasure(pins, refPins, start_edges[i_start_edge], cmp_start[i_cmp_start], stop_edges[i_stop_edge], cmp_stop[i_cmp_stop]);
                                break;
                            case 2:
                                TMU.SetDelayMeasure(pins, refPins, start_edges[i_start_edge], cmp_start[i_cmp_start], stop_edges[i_stop_edge], cmp_stop[i_cmp_stop], num_samples[i_test]);
                                break;
                            case 4:
                                VI.StartWaveform(currPins);
                                TMU.MeasureDelay(pins, refPins, start_edges[i_start_edge], cmp_start[i_cmp_start], stop_edges[i_stop_edge], cmp_stop[i_cmp_stop], results_average, exp_results);
                                TMU.ReadStatus(pins, status, TMU_STATUS_IDLE);
                                CHECK_EQUAL(TMU_STATUS_IDLE, status);
                                CHECK_EQUAL(false, TMU.Wait(pins));
                                VI.StopWaveform(currPins);
                                
                                if(0 > results_average)
                                {
                                    CHECK_CLOSE(exp_resultsN, results_average, exp_tolerance);
                                }
                                else
                                {
                                    CHECK_CLOSE(exp_results, results_average, exp_tolerance);
                                }
                                break;
                            case 5:
                                VI.StartWaveform(currPins);
                                TMU.MeasureDelay(pins, refPins, start_edges[i_start_edge], cmp_start[i_cmp_start], stop_edges[i_stop_edge], cmp_stop[i_cmp_stop], num_samples[i_test], results_samples, exp_results);
                                TMU.ReadStatus(pins, status, TMU_STATUS_IDLE);
                                CHECK_EQUAL(TMU_STATUS_IDLE, status);
                                CHECK_EQUAL(false, TMU.Wait(pins));
                                VI.StopWaveform(currPins);
                                
                                if(0 > results_samples)
                                {
                                    CHECK_CLOSE(exp_resultsN, results_samples, exp_tolerance);
                                }
                                else
                                {
                                    CHECK_CLOSE(exp_results, results_samples, exp_tolerance);
                                }
                                break;
                        }
                        CHECK_EQUAL(TMU_MEASURE_DELAY, TMU.GetMeasurementType(pins));
                        CHECK_EQUAL(num_samples[i_test], TMU.GetMeasureSamples(pins));
                        CHECK_EQUAL(start_edges[i_start_edge], TMU.GetStartEdge(pins));
                        CHECK_EQUAL(stop_edges[i_stop_edge], TMU.GetStopEdge(pins));
                        CHECK_EQUAL(cmp_start[i_cmp_start], TMU.GetStartComparator(pins));
                        CHECK_EQUAL(cmp_stop[i_cmp_stop], TMU.GetStopComparator(pins));
                        
                        CHECK_EQUAL(TMU_MEASURE_DELAY, TMU.GetMeasurementType(refPins));
                        CHECK_EQUAL(num_samples[i_test], TMU.GetMeasureSamples(refPins));
                        CHECK_EQUAL(start_edges[i_start_edge], TMU.GetStartEdge(refPins));
                        CHECK_EQUAL(stop_edges[i_stop_edge], TMU.GetStopEdge(refPins));
                        CHECK_EQUAL(cmp_start[i_cmp_start], TMU.GetStartComparator(refPins));
                        CHECK_EQUAL(cmp_stop[i_cmp_stop], TMU.GetStopComparator(refPins));
                        
                        TMU.ReadStatus(pins, status, TMU_STATUS_IDLE);
                        CHECK_EQUAL(TMU_STATUS_IDLE, status);
    
                        VI.ForceV(pins, 0.0, wfRange);
                        VI.ForceV(refPins, 0.0, wfRange);
                        TIME.Wait(1.0e-3);
                        
                        TMU.Start(pins);
                        VI.StartWaveform(currPins);
                        
                        if(minsamples_readstatus < num_samples[i_test]) 
                        {
                            // only when multiple samples are capture
                            // capture is sometimes already finished on low sample counts
                            TMU.ReadStatus(pins, status, TMU_STATUS_MEASURING);
                            CHECK_EQUAL(TMU_STATUS_MEASURING, status);
                        }
                        CHECK_EQUAL(false, TMU.Wait(pins));
                        VI.StopWaveform(currPins);
                        VI.ForceV(currPins, 0.0, wfRange);
                        TIME.Wait(10.0e-3);
                        
                        TMU.ReadStatus(pins, status, TMU_STATUS_IDLE);
                        CHECK_EQUAL(TMU_STATUS_IDLE, status);

                        TMU.ReadMeasureSamples(pins, results_samples, exp_results);
                        CHECK_EQUAL(num_samples[i_test], results_samples.GetSize(1));
                        
                        TMU.ReadMeasureAverage(pins, results_average, exp_results);
                        if(0 > results_average)
                        {
                            CHECK_CLOSE(exp_resultsN, results_samples, exp_tolerance);
                            CHECK_CLOSE(exp_resultsN, results_average, exp_tolerance);
                        }
                        else
                        {
                            CHECK_CLOSE(exp_results, results_samples, exp_tolerance);
                            CHECK_CLOSE(exp_results, results_average, exp_tolerance);
                        }
                        
                        TMU.SetTimeout(0.1);
                        TMU.Start(pins);
                        // check reading samples when no samples are available
                        TMU.ReadMeasureAverage(pins, results_average, 0.0);
                        CHECK_EQUAL(invalid, results_average);
                        TMU.ReadMeasureSamples(pins, results_samples, 0.0);
                        CHECK_EQUAL(invalid, results_samples);
                        TMU.SetTimeout(2.0);
                    }
                }
            }
        }
    }
    
    // Set for a single pulse
    PinML pins = "pin1";
    PinML refPins = "pin2";
    FloatM2D results_samples(pins.GetNumPins());
    FloatM1D results_average(pins.GetNumPins());
    TMUStatusM1D status;
    double exp_results  = ((pulses_pin[0] - pulses_refpin[0]) * wf_period);
                        
    TMU.SetDelayMeasure(pins, refPins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_HIGH);
    
    VI.ForceV(pins, 0.0, wfRange);
    VI.ForceV(refPins, 0.0, wfRange);
    
    FloatS1D dataS1D(wfSamples);
    RWFloatS1DIter dataS1DItr(dataS1D.Begin());
    FloatS1D dataS1DInv(wfSamples);
    RWFloatS1DIter dataS1DInvItr(dataS1DInv.Begin());
    for( int ptr =0; ptr < wfSamples; ++ptr, ++dataS1DItr, ++dataS1DInvItr)
    {
        if((ptr%frame_size) == pulses_pin[0])
        {
            (*dataS1DItr) = 3.0;
        }
        else
        {
            (*dataS1DItr) = 0.0;
        }

        if((ptr%frame_size) == pulses_refpin[0])
        {
            (*dataS1DInvItr) = 3.0;
        }
        else
        {
            (*dataS1DInvItr) = 0.0;
        }
    }
    FloatM1D dataM1D(dataS1D);
    FloatM1D dataM1DInv(dataS1DInv);
    VI.SetWaveformLoopCount( "MyArbWave", 1 );
    VI.SetWaveformLoopCount( "MyArbWaveInv", 1 );
    VI.LoadWaveform( "MyArbWave", dataM1D);
    VI.LoadWaveform( "MyArbWaveInv", dataM1DInv);
    VI.SelectWaveform("MyArbWave", pins);
    VI.SelectWaveform("MyArbWaveInv", refPins);
    VI.PrepareWaveform();
    
    TMU.ReadStatus(pins, status, TMU_STATUS_IDLE);
    TMU.Start(pins);
    VI.StartWaveform(pins + refPins);

    TMU.ReadStatus(pins, status, TMU_STATUS_MEASURING);
    
    TMU.ReadMeasureSamples(pins, results_samples, exp_results);
    CHECK_CLOSE(exp_results, results_samples, exp_tolerance);
    CHECK_EQUAL(1, results_samples.GetSize(1));

    TMU.ReadMeasureAverage(pins, results_average, exp_results);
    CHECK_CLOSE(exp_results, results_average, exp_tolerance);

    VI.StopWaveform(pins + refPins);
    VI.Gate(allPins, VI_GATE_OFF_HIZ);
    VI.Disconnect(allPins);
}
#endif //ENABLE_DELAY

#ifdef ENABLE_FREQUENCY
TEST(Frequency)
{
    OutputDecorator decorator("Frequency");

    PinML pins("allPins");
    CHECK(pins.Valid());
    
    VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.ConnectDZ(pins, VI_MODE_REMOTE);
    VI.Gate(pins, VI_GATE_ON);
    VI.ForceV(pins, 1.0, 20.0);

    TMU.SetMeasureMode(pins, TMU_MEASURE_VOLTAGE);
    TMU.SetVohVol( pins, 2.4, 0.4);

//------------------- Arbitrary Waveform --------------------    
    unsigned int wfSamples = 40;
    double       wfSampleRate = 4000;
    unsigned int wfLoopCount = 0;
    double       wfRange = 20.0;

    VI.DeleteAllWaveforms();
    VI.DefineWaveform( "MyArbWave", pins, VI_FORCE_V );
    VI.SetWaveformRange( "MyArbWave", wfRange );
    VI.SetWaveformSampleRate( "MyArbWave", wfSampleRate );
    VI.SetWaveformLoopCount( "MyArbWave", wfLoopCount );

    FloatS1D dataS1D(wfSamples);
    RWFloatS1DIter dataS1DItr(dataS1D.Begin());
    for( int ii =0; ii < wfSamples; ++ii, ++dataS1DItr )
    {
        if( (ii & 1) == 0)
        {
            (*dataS1DItr) = 0.0;
        }
        else
        {
            (*dataS1DItr) = 3.0;
        }
    }

    FloatM1D dataM1D(dataS1D);
    VI.LoadWaveform( "MyArbWave", dataM1D);
    VI.SelectWaveform("MyArbWave", pins);
    VI.PrepareWaveform();
    
    FloatM2D results_samples (pins.GetNumPins());
    FloatM1D results_average (pins.GetNumPins());

    TMU.SetTimeout(2.0);
    TMU.SetTrigger(pins, pins, TMU_TRIGGER_IMMEDIATE);

    const int num_tests = 4;
    const int num_edges = 2;
    int num_args[num_tests]     = {1, 2,   3,  4};
    int num_samples[num_tests]  = {1, 1, 100, 50};
    TMUEdgeTypeS edges[num_edges]       = { TMU_RISING_EDGE, TMU_FALLING_EDGE };
    TMUEdgeTypeS exp_edge;
    const double exp_frequency  = 2000;
    const double exp_tolerance  = 20.0;
    SITE firstSite = ActiveSites.Begin().GetValue();    
    
    double invalid = TMU.GetInvalidMeasureValue(pins)[firstSite][0];
    
    TMUStatusM1D status;
    TMU.ReadStatus(pins, status, TMU_STATUS_IDLE);
    CHECK_EQUAL(TMU_STATUS_IDLE, status);
    
    for(int i_edge = 0; i_edge < num_edges; ++i_edge)
    {
        for(int i_test = 0; i_test < num_tests; ++i_test)
        {
            // resize the results array to the expected number of samples
            results_samples.Resize(pins.GetNumPins(), num_samples[i_test], SV_CONTENT_LOSE);
        
            switch(num_args[i_test])
            {
                case 1:
                    TMU.SetFrequencyMeasure(pins, exp_frequency);
                    exp_edge = TMU_RISING_EDGE;
                    break;
                case 2:
                    TMU.SetFrequencyMeasure(pins, exp_frequency, edges[i_edge]);
                    exp_edge = edges[i_edge];
                    break;
                case 3:
                    TMU.SetFrequencyMeasure(pins, exp_frequency, edges[i_edge], num_samples[i_test]);
                    exp_edge = edges[i_edge];
                case 4:
                    VI.StartWaveform(pins);
                    TMU.MeasureFrequency(pins, exp_frequency, edges[i_edge], num_samples[i_test], results_average, 0.0);
                    TMU.ReadStatus(pins, status, TMU_STATUS_IDLE);
                    CHECK_EQUAL(TMU_STATUS_IDLE, status);
                    VI.StopWaveform(pins);
                    exp_edge = edges[i_edge];
                    CHECK_CLOSE(exp_frequency, results_average, exp_tolerance);
                    break;
            }
            CHECK_EQUAL(TMU_MEASURE_FREQUENCY, TMU.GetMeasurementType(pins));
            CHECK_EQUAL(exp_edge, TMU.GetStartEdge(pins));
            CHECK_EQUAL(num_samples[i_test], TMU.GetMeasureSamples(pins));

            TMU.ReadStatus(pins, status, TMU_STATUS_IDLE);
            CHECK_EQUAL(TMU_STATUS_IDLE, status);
            
            VI.StartWaveform(pins);
            TMU.Start(pins);
            if(minsamples_readstatus < num_samples[i_test]) 
            {
                // only when multiple samples are capture
                // capture is sometimes already finished on low sample counts
                TMU.ReadStatus(pins, status, TMU_STATUS_MEASURING);
                CHECK_EQUAL(TMU_STATUS_MEASURING, status);
            }
            CHECK_EQUAL(false, TMU.Wait(pins));
            VI.StopWaveform(pins);    
            VI.ForceV(pins, 0.0, wfRange);
            TIME.Wait(10.0e-3);
            
            TMU.ReadStatus(pins, status, TMU_STATUS_IDLE);
            CHECK_EQUAL(TMU_STATUS_IDLE, status);

            TMU.ReadMeasureSamples(pins, results_samples, exp_frequency);
            CHECK_CLOSE(exp_frequency, results_samples, exp_tolerance);
            CHECK_EQUAL(num_samples[i_test], results_samples.GetSize(1));

            TMU.ReadMeasureAverage(pins, results_average, exp_frequency);
            CHECK_CLOSE(exp_frequency, results_average, exp_tolerance);
            
            TMU.SetTimeout(0.1);
            TMU.Start(pins);
            // check reading samples when no samples are available
            TMU.ReadMeasureAverage(pins, results_average, 0.0);
            CHECK_EQUAL(invalid, results_average);
            TMU.ReadMeasureSamples(pins, results_samples, 0.0);
            CHECK_EQUAL(invalid, results_samples);
            TMU.SetTimeout(2.0);
        }
    }
    
    // resize the results array to the expected number of samples
    results_samples.Resize(pins.GetNumPins(), 1, SV_CONTENT_LOSE);
    
    // Set for a single pulse
    TMU.SetFrequencyMeasure(pins, 1.0);
    FloatS1D dataS1Dsingle(2);
    dataS1Dsingle[0] = 0.0;
    dataS1Dsingle[1] = 3.0;
    VI.SetWaveformLoopCount( "MyArbWave", 2 );
    VI.SetWaveformSampleRate( "MyArbWave", 2000 );
    VI.LoadWaveform( "MyArbWave", dataS1Dsingle);
    VI.SelectWaveform("MyArbWave", pins);
    VI.PrepareWaveform();
    const double exp_frequency_single = 1.0e3;
    
    VI.ForceV(pins, 0.0, wfRange);
    
    TMU.ReadStatus(pins, status, TMU_STATUS_IDLE);
    TMU.Start(pins);
    VI.StartWaveform(pins);
    TMU.ReadStatus(pins, status, TMU_STATUS_MEASURING);
    
    TMU.ReadMeasureSamples(pins, results_samples, exp_frequency_single);
    CHECK_CLOSE(exp_frequency_single, results_samples, exp_tolerance);
    CHECK_EQUAL(1, results_samples.GetSize(1));

    TMU.ReadMeasureAverage(pins, results_average, exp_frequency_single);
    CHECK_CLOSE(exp_frequency_single, results_average, exp_tolerance);

    VI.Gate(pins, VI_GATE_OFF_HIZ);
    VI.Disconnect(pins);
}
#endif //ENABLE_FREQUENCY

#ifdef ENABLE_PERIOD
TEST(Period)
{
    OutputDecorator decorator("Period");

    PinML pins("allPins");
    CHECK(pins.Valid());
    
    VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.ConnectDZ(pins, VI_MODE_REMOTE);
    VI.Gate(pins, VI_GATE_ON);
    VI.ForceV(pins, 1.0, 20.0);

    TMU.SetMeasureMode(pins, TMU_MEASURE_VOLTAGE);
    TMU.SetVohVol( pins, 2.4, 0.4);

//------------------- Arbitrary Waveform --------------------    
    unsigned int wfSamples = 40;
    double       wfSampleRate = 4000;
    unsigned int wfLoopCount = 0;
    double       wfRange = 20.0;

    VI.DeleteAllWaveforms();
    VI.DefineWaveform( "MyArbWave", pins, VI_FORCE_V );
    VI.SetWaveformRange( "MyArbWave", wfRange );
    VI.SetWaveformSampleRate( "MyArbWave", wfSampleRate );
    VI.SetWaveformLoopCount( "MyArbWave", wfLoopCount );

    FloatS1D dataS1D(wfSamples);
    RWFloatS1DIter dataS1DItr(dataS1D.Begin());
    for( int ii =0; ii < wfSamples; ++ii, ++dataS1DItr )
    {
        if( (ii & 1) == 0)
        {
            (*dataS1DItr) = 0.0;
        }
        else
        {
            (*dataS1DItr) = 3.0;
        }
    }

    FloatM1D dataM1D(dataS1D);
    VI.LoadWaveform( "MyArbWave", dataM1D);
    VI.SelectWaveform("MyArbWave", pins);
    VI.PrepareWaveform();
    
    FloatM2D results_samples (pins.GetNumPins());
    FloatM1D results_average (pins.GetNumPins());

    TMU.SetTimeout(2.0);
    TMU.SetTrigger(pins, pins, TMU_TRIGGER_IMMEDIATE);

    const int num_tests = 4;
    const int num_edges = 2;
    int num_args[num_tests]     = {1, 2,   3,  4};
    int num_samples[num_tests]  = {1, 1, 100, 50};
    TMUEdgeTypeS edges[num_edges]       = { TMU_RISING_EDGE, TMU_FALLING_EDGE };
    TMUEdgeTypeS exp_edge;
    const double exp_period  = 500.0e-6;
    const double exp_tolerance  = 10.0e-6;
    SITE firstSite = ActiveSites.Begin().GetValue();    
    
    double invalid = TMU.GetInvalidMeasureValue(pins)[firstSite][0];
    
    TMUStatusM1D status;
    TMU.ReadStatus(pins, status, TMU_STATUS_IDLE);
    CHECK_EQUAL(TMU_STATUS_IDLE, status);
    
    for(int i_edge = 0; i_edge < num_edges; ++i_edge)
    {
        for(int i_test = 0; i_test < num_tests; ++i_test)
        {
            // resize the results array to the expected number of samples
            results_samples.Resize(pins.GetNumPins(), num_samples[i_test], SV_CONTENT_LOSE);
        
            switch(num_args[i_test])
            {
                case 1:
                    TMU.SetPeriodMeasure(pins, (1.0/exp_period));
                    exp_edge = TMU_RISING_EDGE;
                    break;
                case 2:
                    TMU.SetPeriodMeasure(pins, (1.0/exp_period), edges[i_edge]);
                    exp_edge = edges[i_edge];
                    break;
                case 3:
                    TMU.SetPeriodMeasure(pins, (1.0/exp_period), edges[i_edge], num_samples[i_test]);
                    exp_edge = edges[i_edge];
                case 4:
                    VI.StartWaveform(pins);
                    TMU.MeasurePeriod(pins, (1.0/exp_period), edges[i_edge], num_samples[i_test], results_average, 0.0);
                    TMU.ReadStatus(pins, status, TMU_STATUS_IDLE);
                    CHECK_EQUAL(TMU_STATUS_IDLE, status);
                    VI.StopWaveform(pins);
                    exp_edge = edges[i_edge];
                    CHECK_CLOSE(exp_period, results_average, exp_tolerance);
                    break;
            }
            CHECK_EQUAL(TMU_MEASURE_PERIOD, TMU.GetMeasurementType(pins));
            CHECK_EQUAL(exp_edge, TMU.GetStartEdge(pins));
            CHECK_EQUAL(num_samples[i_test], TMU.GetMeasureSamples(pins));

            TMU.ReadStatus(pins, status, TMU_STATUS_IDLE);
            CHECK_EQUAL(TMU_STATUS_IDLE, status);
    
            VI.StartWaveform(pins);
            TMU.Start(pins);
            if(minsamples_readstatus < num_samples[i_test]) 
            {
                // only when multiple samples are capture
                // capture is sometimes already finished on low sample counts
                TMU.ReadStatus(pins, status, TMU_STATUS_MEASURING);
                CHECK_EQUAL(TMU_STATUS_MEASURING, status);
            }
            CHECK_EQUAL(false, TMU.Wait(pins));
            VI.StopWaveform(pins);    
            VI.ForceV(pins, 0.0, wfRange);
            TIME.Wait(10.0e-3);
            
            TMU.ReadStatus(pins, status, TMU_STATUS_IDLE);
            CHECK_EQUAL(TMU_STATUS_IDLE, status);

            TMU.ReadMeasureSamples(pins, results_samples, exp_period);
            CHECK_CLOSE(exp_period, results_samples, exp_tolerance);
            CHECK_EQUAL(num_samples[i_test], results_samples.GetSize(1));

            TMU.ReadMeasureAverage(pins, results_average, exp_period);
            CHECK_CLOSE(exp_period, results_average, exp_tolerance);
            
            TMU.SetTimeout(0.1);
            TMU.Start(pins);
            // check reading samples when no samples are available
            TMU.ReadMeasureAverage(pins, results_average, 0.0);
            CHECK_EQUAL(invalid, results_average);
            TMU.ReadMeasureSamples(pins, results_samples, 0.0);
            CHECK_EQUAL(invalid, results_samples);
            TMU.SetTimeout(2.0);
        }
    }
    
    // resize the results array to the expected number of samples
    results_samples.Resize(pins.GetNumPins(), 1, SV_CONTENT_LOSE);
        
    // Set for a single pulse
    TMU.SetPeriodMeasure(pins, 1.0);
    FloatS1D dataS1Dsingle(2);
    dataS1Dsingle[0] = 0.0;
    dataS1Dsingle[1] = 3.0;
    VI.SetWaveformLoopCount( "MyArbWave", 2 );
    VI.SetWaveformSampleRate( "MyArbWave", 2000 );
    VI.LoadWaveform( "MyArbWave", dataS1Dsingle);
    VI.SelectWaveform("MyArbWave", pins);
    VI.PrepareWaveform();
    const double exp_period_single = 1.0e-3;
    
    VI.ForceV(pins, 0.0, wfRange);
    
    TMU.ReadStatus(pins, status, TMU_STATUS_IDLE);
    TMU.Start(pins);
    VI.StartWaveform(pins);
    TMU.ReadStatus(pins, status, TMU_STATUS_MEASURING);
    
    TMU.ReadMeasureSamples(pins, results_samples, exp_period_single);
    CHECK_CLOSE(exp_period_single, results_samples, exp_tolerance);
    CHECK_EQUAL(1, results_samples.GetSize(1));

    TMU.ReadMeasureAverage(pins, results_average, exp_period_single);
    CHECK_CLOSE(exp_period_single, results_average, exp_tolerance);

    VI.Gate(pins, VI_GATE_OFF_HIZ);
    VI.Disconnect(pins);
}
#endif //ENABLE_PERIOD

#ifdef ENABLE_FREQUENCY_BY_COUNT
TEST(FrequencyByCount)
{
    OutputDecorator decorator("FrequencyByCount");

    PinML pins("allPins");
    CHECK(pins.Valid());
    
    VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.ConnectDZ(pins, VI_MODE_REMOTE);
    VI.Gate(pins, VI_GATE_ON);
    VI.ForceV(pins, 1.0, 20.0);

    TMU.SetMeasureMode(pins, TMU_MEASURE_VOLTAGE);
    TMU.SetVohVol( pins, 2.4, 0.4);

//------------------- Arbitrary Waveform --------------------    
    unsigned int wfSamples = 40;
    double       wfSampleRate = 4000;
    unsigned int wfLoopCount = 0;
    double       wfRange = 20.0;

    VI.DeleteAllWaveforms();
    VI.DefineWaveform( "MyArbWave", pins, VI_FORCE_V );
    VI.SetWaveformRange( "MyArbWave", wfRange );
    VI.SetWaveformSampleRate( "MyArbWave", wfSampleRate );
    VI.SetWaveformLoopCount( "MyArbWave", wfLoopCount );

    FloatS1D dataS1D(wfSamples);
    RWFloatS1DIter dataS1DItr(dataS1D.Begin());
    for( int ii =0; ii < wfSamples; ++ii, ++dataS1DItr )
    {
        if( (ii & 1) == 0)
        {
            (*dataS1DItr) = 0.0;
        }
        else
        {
            (*dataS1DItr) = 3.0;
        }
    }

    FloatM1D dataM1D(dataS1D);
    VI.LoadWaveform( "MyArbWave", dataM1D);
    VI.SelectWaveform("MyArbWave", pins);
    VI.PrepareWaveform();
    
    FloatM1D results_average (pins.GetNumPins());

    TMU.SetTimeout(2.0);
    TMU.SetTrigger(pins, pins, TMU_TRIGGER_IMMEDIATE);

    const int num_tests = 6;
    int num_pulses[num_tests]  = {10, 50, 100, 1000, 0, 1000};
    const double exp_frequency  = 2000;
    FloatM1D exp_tolerance(pins.GetNumPins());
    
    TMUStatusM1D status;
    TMU.ReadStatus(pins, status, TMU_STATUS_IDLE);
    CHECK_EQUAL(TMU_STATUS_IDLE, status);
    
    for(int i_test = 0; i_test < num_tests; ++i_test)
    {
        FloatM1D gate_time(pins.GetNumPins());
        UnsignedM1D read_pulses(pins.GetNumPins());
        double exp_gatetime;

        VI.StartWaveform(pins);
        if((num_tests-1) > i_test)
        {
            TMU.MeasureFrequencyByCount(pins, num_pulses[i_test], exp_frequency, results_average, 0.0);
            
            if(0 < num_pulses[i_test])
            {
                exp_gatetime = ( num_pulses[i_test] / exp_frequency);
            }
            else
            {   
                exp_gatetime = ( 1000.00 / exp_frequency);
            }
        }
        else
        {
            // on the last test, force an automatic setup by setting the expected frequency to 0
            TMU.MeasureFrequencyByCount(pins, num_pulses[i_test], 0.0, results_average, 0.0);
            exp_gatetime = 0.1;
        }
        VI.StopWaveform(pins);
        VI.ForceV(pins, 0.0, wfRange);
        TIME.Wait(10.0e-3);
        TMU.ReadResolution(pins, exp_tolerance, (1.0 / exp_gatetime));
        CHECK_CLOSE((1.0 / exp_gatetime), exp_tolerance, 1);
        CHECK_CLOSE(exp_frequency, results_average, 200 * exp_tolerance);
        CHECK_EQUAL(TMU_MEASURE_FREQUENCY_COUNTER, TMU.GetMeasurementType(pins));

        TMU.ReadGateTime(pins, gate_time, 0.0);
        CHECK_CLOSE(exp_gatetime, gate_time, 0.0);

        TMU.ReadPulseCount(pins, read_pulses, 0.0);
        if((num_tests-1) == i_test)
        {   // when expected frequency is set to 0 gate time defaults to 100ms
            // this will give us 200 pulses with our current signal
            // this is done during the last test
            CHECK_CLOSE(200, read_pulses, 2);
        }
        else if(0 < num_pulses[i_test])
        {
            CHECK_CLOSE(num_pulses[i_test], read_pulses, 2);
        }
        else
        {   // when pulse count is set to 0, pulse count defaults to 1000
            CHECK_CLOSE(1000, read_pulses, 2);
        }

        TMU.ReadStatus(pins, status, TMU_STATUS_IDLE);
        CHECK_EQUAL(TMU_STATUS_IDLE, status);
    
        VI.StartWaveform(pins);
        TMU.Start(pins);
        if(minsamples_readstatus < num_pulses[i_test]) 
        {
            // only when multiple samples are capture
            // capture is sometimes already finished on low sample counts
            TMU.ReadStatus(pins, status, TMU_STATUS_MEASURING);
            CHECK_EQUAL(TMU_STATUS_MEASURING, status);
        }
        CHECK_EQUAL(false, TMU.Wait(pins));
        VI.StopWaveform(pins); 
        VI.ForceV(pins, 0.0, wfRange);
        TIME.Wait(10.0e-3);
        
        TMU.ReadStatus(pins, status, TMU_STATUS_IDLE);
        CHECK_EQUAL(TMU_STATUS_IDLE, status);

        TMU.ReadMeasureAverage(pins, results_average, exp_frequency);
        /*debug
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                     for (int i = 0; i < pins.GetNumPins(); ++i) {
                         std::cout << "exp_frequency:=" << exp_frequency << std::endl;
                         std::cout << "results_average:=" << results_average[siteItr.GetValue()][i] << std::endl;
                         std::cout << "low limit:=" << exp_frequency - exp_tolerance * 0.75 << "hight limit:="<<
                         exp_frequency + exp_tolerance * 0.75 << std::endl; 
                     }
        }
        */
        // results_average:=1998
        // low limit:=S1D[3] = 1998.5,1998.5,1998.5, S1D[3] = 1998.5,1998.5,1998.5hight limit:=S1D[3] = 2001.5,2001.5,2001.5, S1D[3] = 2001.5,2001.5,2001.5
        // vis72_tmu_lbHUTLIB.cpp:2999: error: Failure in FrequencyByCount: Expected 2000 +/- S1D[3] = 2,2,2, S1D[3] = 2,2,2 but was S1D[3] = 1.998KHz,1.998KHz,1.998KHz, S1D[3] = 1.998KHz,1.998KHz,1.998KHz
        // exp_frequency:=2000
        // results_average:=2000
        CHECK_CLOSE(exp_frequency, results_average, 200 * exp_tolerance);
        CHECK_EQUAL(TMU_MEASURE_FREQUENCY_COUNTER, TMU.GetMeasurementType(pins));
        
        TMU.ReadGateTime(pins, gate_time, 0.0);
        CHECK_CLOSE(exp_gatetime, gate_time, 0.0);
        
        TMU.ReadPulseCount(pins, read_pulses, 0.0);
        if((num_tests-1) == i_test)
        {   // when expected frequency is set to 0 gate time defaults to 100ms
            // this will give us 200 pulses with our current signal
            // this is done during the last test

            // TODO: sometimes it is one off
            CHECK_CLOSE(200, read_pulses, 2);
        }
        else if(0 < num_pulses[i_test])
        {
            // TODO: sometimes it is one off
            CHECK_CLOSE(num_pulses[i_test], read_pulses, 2);
        }
        else
        {   // when pulse count is set to 0, pulse count defaults to 1000
            // TODO: sometimes it is one off
            CHECK_CLOSE(1000, read_pulses, 2);
        }
    }

    VI.Gate(pins, VI_GATE_OFF_HIZ);
    VI.Disconnect(pins);
}
#endif //ENABLE_FREQUENCY_BY_COUNT

#ifdef ENABLE_TRIGGER_ON_PIN
TEST( TriggerOnPin )
{
    OutputDecorator decorator("TriggerOnPin");
    // Trigger on another pin within the same FPGA
    // Edges do not apply and only CPOH is used to trigger on

    PinML pin_trigger("pin_trigger");
    CHECK(pin_trigger.Valid());
    
    PinML pin_tmu("pin2");
    CHECK(pin_tmu.Valid());
    
    PinML pin_all("pin_trigger+pin2");
    CHECK(pin_all.Valid());
    
    VI.Connect(pin_all, VI_TO_DUT, VI_MODE_REMOTE);
    VI.ConnectDZ(pin_all, VI_MODE_REMOTE);
    VI.Gate(pin_all, VI_GATE_ON);
    VI.ForceV(pin_all, 0.0, 20.0);

    TMU.SetMeasureMode(pin_all, TMU_MEASURE_VOLTAGE);
    TMU.SetVohVol( pin_all, 2.4, 0.4);

//------------------- Arbitrary Waveform --------------------    
    unsigned int wfSamples = 40;
    double       wfSampleRate = 4000;
    unsigned int wfLoopCount = 0;
    double       wfRange = 20.0;

    VI.DeleteAllWaveforms();
    VI.DefineWaveform( "MyArbWave", pin_tmu, VI_FORCE_V );
    VI.SetWaveformRange( "MyArbWave", wfRange );
    VI.SetWaveformSampleRate( "MyArbWave", wfSampleRate );
    VI.SetWaveformLoopCount( "MyArbWave", wfLoopCount );

    FloatS1D dataS1D(wfSamples);
    RWFloatS1DIter dataS1DItr(dataS1D.Begin());
    for( int ii =0; ii < wfSamples; ++ii, ++dataS1DItr )
    {
        if( (ii & 1) == 0)
        {
            (*dataS1DItr) = 0.0;
        }
        else
        {
            (*dataS1DItr) = 3.0;
        }
    }

    FloatM1D dataM1D(dataS1D);
    VI.LoadWaveform( "MyArbWave", dataM1D);
    VI.SelectWaveform("MyArbWave", pin_tmu);
    VI.PrepareWaveform();
    
    FloatM2D results_samples (pin_tmu.GetNumPins());
    FloatM1D results_average (pin_tmu.GetNumPins());

    TMUStatusM1D status;
    TMU.ReadStatus(pin_tmu, status, TMU_STATUS_IDLE);
    CHECK_EQUAL(TMU_STATUS_IDLE, status);
    
    TMU.SetTimeout(2.0);
    
    TMU.SetRiseTimeMeasure(pin_all, 250);
    
    TMU.SetTrigger(pin_tmu, pin_trigger, TMU_TRIGGER_ON_PIN);
    
    VI.StartWaveform(pin_tmu);
    TMU.Start(pin_tmu);
    
    TMU.ReadStatus(pin_tmu, status, TMU_STATUS_BUSY);
    CHECK_EQUAL(TMU_STATUS_BUSY, status);
    
    TIME.Wait(10.0e-3); // let the TMU wait for a bit
    // Note: we cannot predict where in the waveform the trigger will occur
    // this means that inverted results can occur!
    VI.ForceV(pin_trigger, 4.0, 20.0);

    TMU.ReadStatus(pin_tmu, status, TMU_STATUS_MEASURING);
    CHECK_EQUAL(TMU_STATUS_MEASURING, status);
    CHECK_EQUAL(false, TMU.Wait(pin_tmu));
    VI.StopWaveform(pin_tmu); 
    
    TMU.ReadStatus(pin_tmu, status, TMU_STATUS_IDLE);
    CHECK_EQUAL(TMU_STATUS_IDLE, status);
    
    FloatM1D results_mv (pin_trigger.GetNumPins());
    VI.MeasureVAverage(pin_trigger, results_mv, 0.0);
    CHECK_CLOSE(4.0, results_mv, 100e-3);
        
    TMU.ReadMeasureAverage(pin_tmu, results_average, 0.0);
    double period_correction = 2 * (1 / wfSampleRate); //500us
    for( SiteIter sp = ActiveSites.Begin(); !sp.End(); ++sp)
    {
        for(int ipins = 0; ipins < pin_tmu.GetNumPins(); ++ipins)
        {
            double result = results_average[*sp][ipins];
            
            if(0.0 > result)
            {
                CHECK_CLOSE(6.5e-6 - period_correction, result, 1.0e-6);
            }
            else
            {
                CHECK_CLOSE(6.5e-6, result, 1.0e-6);
            }
        }
    }
    
    VI.ForceV(pin_all, 0.0);
    VI.Gate(pin_all, VI_GATE_OFF_HIZ);
    VI.Disconnect(pin_all);
}
#endif //ENABLE_TRIGGER_ON_PIN

#ifdef ENABLE_TRIGGER_ON_PIN_SELF_START
TEST( TriggerOnPin_SelfStart )
{
    OutputDecorator decorator("TriggerOnPin_SelfStart");

    PinML pin_tmu("allPins");
    CHECK(pin_tmu.Valid());
    
    VI.Initialize(pin_tmu);
    
    VI.Connect(pin_tmu, VI_TO_DUT, VI_MODE_REMOTE);
    VI.ConnectDZ(pin_tmu, VI_MODE_REMOTE);
    VI.Gate(pin_tmu, VI_GATE_ON);
    VI.ForceV(pin_tmu, 0.0, 20.0);

    TMU.SetMeasureMode(pin_tmu, TMU_MEASURE_VOLTAGE);
    TMU.SetVohVol( pin_tmu, 2.4, 0.4);

//------------------- Arbitrary Waveform --------------------    
    unsigned int wfSamples = 40;
    double       wfSampleRate = 4000;
    unsigned int wfLoopCount = 0;
    double       wfRange = 20.0;

    VI.DeleteAllWaveforms();
    VI.DefineWaveform( "MyArbWave", pin_tmu, VI_FORCE_V );
    VI.SetWaveformRange( "MyArbWave", wfRange );
    VI.SetWaveformSampleRate( "MyArbWave", wfSampleRate );
    VI.SetWaveformLoopCount( "MyArbWave", wfLoopCount );

    FloatS1D dataS1D(wfSamples);
    RWFloatS1DIter dataS1DItr(dataS1D.Begin());
    for( int ii =0; ii < wfSamples; ++ii, ++dataS1DItr )
    {
        if( (ii & 1) == 0)
        {
            (*dataS1DItr) = 0.0;
        }
        else
        {
            (*dataS1DItr) = 3.0;
        }
    }

    FloatM1D dataM1D(dataS1D);
    VI.LoadWaveform( "MyArbWave", dataM1D);
    VI.SelectWaveform("MyArbWave", pin_tmu);
    VI.PrepareWaveform();
    
    FloatM2D results_samples (pin_tmu.GetNumPins());
    FloatM1D results_average (pin_tmu.GetNumPins());

    TMUStatusM1D status;
    TMU.ReadStatus(pin_tmu, status, TMU_STATUS_IDLE);
    CHECK_EQUAL(TMU_STATUS_IDLE, status);
    
    TMU.SetTimeout(2.0);
    
    // Setup and start a tmu pin with a self start (selected pin == trigger pin)
    TMU.SetRiseTimeMeasure(pin_tmu, 250);
    TMU.SetTrigger(pin_tmu, pin_tmu, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE);
    TMU.Start(pin_tmu);
    
    // Check if the pin is busy
    // When a tmu pin is busy it is waiting for a trigger to start on
    TMU.ReadStatus(pin_tmu, status, TMU_STATUS_BUSY);
    CHECK_EQUAL(TMU_STATUS_BUSY, status);
    
    // Start the waveform which will trigger the TMU measurement
    VI.StartWaveform(pin_tmu);
    
    // Give the TMU time to see a flank
    TIME.Wait(2.0e-3);
    
    // The TMU should have gotten its start trigger by now and should be measuring
    TMU.ReadStatus(pin_tmu, status, TMU_STATUS_MEASURING);
    CHECK_EQUAL(TMU_STATUS_MEASURING, status);
    
    // Wait till the tmu is done measuring
    CHECK_EQUAL(false, TMU.Wait(pin_tmu));
    VI.StopWaveform(pin_tmu); 
    
    TMU.ReadStatus(pin_tmu, status, TMU_STATUS_IDLE);
    CHECK_EQUAL(TMU_STATUS_IDLE, status);
    
    TMU.ReadMeasureAverage(pin_tmu, results_average, 0.0);
    CHECK_CLOSE(6.5e-6, results_average, 1.0e-6);
    
    VI.ForceV(pin_tmu, 0.0);
    VI.Gate(pin_tmu, VI_GATE_OFF_HIZ);
    VI.Disconnect(pin_tmu);
}
#endif //ENABLE_TRIGGER_ON_PIN_SELF_START

#ifdef ENABLE_TRIGGER_ON_SYNCREF
TEST( TriggerOnSyncRef )
{
    OutputDecorator decorator("TriggerOnSyncRef");
    
    // check successful SyncTable sync line allocation
    UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "SyncTableCPU");
    CHECK(setupObjects.Valid());
    if(!setupObjects.Valid())
    {
        return;
    }

    PinML pins("pin1");
    CHECK(pins.Valid());
    
    VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.ConnectDZ(pins, VI_MODE_REMOTE);
    VI.Gate(pins, VI_GATE_ON);
    VI.ForceV(pins, 0.0, 20.0);

    TMU.SetMeasureMode(pins, TMU_MEASURE_VOLTAGE);
    TMU.SetVohVol( pins, 2.4, 0.4);

//------------------- Arbitrary Waveform --------------------    
    unsigned int wfSamples = 40;
    double       wfSampleRate = 1000;
    unsigned int wfLoopCount = 0;
    double       wfRange = 20.0;

    VI.DeleteAllWaveforms();
    VI.DefineWaveform( "MyArbWave", pins, VI_FORCE_V );
    VI.SetWaveformRange( "MyArbWave", wfRange );
    VI.SetWaveformSampleRate( "MyArbWave", wfSampleRate );
    VI.SetWaveformLoopCount( "MyArbWave", wfLoopCount );

    FloatS1D dataS1D(wfSamples);
    RWFloatS1DIter dataS1DItr(dataS1D.Begin());
    for( int ii =0; ii < wfSamples; ++ii, ++dataS1DItr )
    {
        if( (ii & 1) == 0)
        {
            (*dataS1DItr) = 0.0;
        }
        else
        {
            (*dataS1DItr) = 3.0;
        }
    }

    FloatM1D dataM1D(dataS1D);
    VI.LoadWaveform( "MyArbWave", dataM1D);
    VI.SelectWaveform("MyArbWave", pins);
    VI.PrepareWaveform();
    
    int ptr;
    
    //Write waveform samples lowlevel.
    // VI driver doesnt load waveform samples properly on multisite pins
    for (ptr=0; ptr<20; ptr++)
    {
        RegWrite(pins,SOURCE_MEMORY_DATA, 0x1C70);
        RegWrite(pins,SOURCE_MEMORY_DATA, 0x40D7);
    }
    
    //Clear Capture Memory (DEBUG!)
    RegWrite(pins,TSU_LB_ADDR, 0x00000000);
    for (int ptr=0; ptr<40; ptr++)
    {
        RegWrite(pins,TSU_LB_MEM, 0x0);
    }
    
    FloatM2D results_samples (pins.GetNumPins());
    FloatM1D results_average (pins.GetNumPins());

    TMU.SetTimeout(2.0);
    
    TMU.SetRiseTimeMeasure(pins, 50);
    
    SYS.ConnectSyncRef("CPUTrigger0", "mySyncVis72S");
    TMU.SetTrigger(pins, TMU_TRIGGER_ON_SYNCREF, "mySyncVis72S");
    CHECK_EQUAL(UTL::TMU_TRIGGER_ON_SYNCREF, TMU.GetTriggerType(pins));
    CHECK_EQUAL("mySyncVis72S", TMU.GetTriggerSyncRef( pins ) );
    
    VI.StartWaveform(pins);
    TMU.Start(pins);
    
    TIME.Wait(10.0e-3); // let the TMU wait for a bit
    SYS.GenerateTrigger("CPUTrigger0");
    
    CHECK_EQUAL(false, TMU.Wait(pins));
    VI.StopWaveform(pins); 
    
    SYS.DisconnectSyncRef("CPUTrigger0");
    
    VI.ForceV(pins, 0.0);
    VI.Gate(pins, VI_GATE_OFF_HIZ);
    VI.Disconnect(pins);
}
#endif //ENABLE_TRIGGER_ON_SYNCREF
