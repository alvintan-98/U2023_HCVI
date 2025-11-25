////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2016
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
//
// Module:      MPTimingSmasher_1066Mb_BUTLIB.cpp
//
// Description:
//      Unit Test to validate / stress the timing architecture of the MP1 instrument
//
////////////////////////////////////////////////////////////////////////////////

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

// Unison includes
#include <Unison.h>                // This has to be below PatSetup.hxx and evision's header file
#include <dev/UTLDigitalSupport.h>
#include <UTLErrorHandlerSA.hxx>
#include "mtplib/ev_iostream.hxx"
#include "include/UTLErrorHandlerEnum.hxx"
#include "include/statement_id.h"

//#include <CSCRM_ResMap.h>
#include <unit_test/LtxUtso.h>
#include "XDB/Phoenix/derived/registers/PHX_MP1.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/InstrumentTable.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "core/instrument_generic/generic/Instrument.h"
#include "config/phx_mp1/MP1Globals.h"

using namespace LTXC;
using namespace LTXC::PHX_MP1::SEG1::PAT;

static int period_walk_start_step = -1;
static int period_walk_stop_step = -1;
static int strobe_marker_start_step = -1;
static int strobe_marker_stop_step = -1;
static int drive_marker_start_step = -1;
static int drive_marker_stop_step = -1;
static int enable_strobe_sweep_13 = true;
static int enable_drive_sweep_13 = true;
static int enable_data_capture_sweep_13 = true;
static int enable_strobe_sweep_02 = true;
static int enable_drive_sweep_02 = true;
static int enable_data_capture_sweep_02 = true;
static int enable_ports_mask = false;
static bool combine_ports = false;
static bool datalog_all = false;
static int long_pattern_frequency_index = 190;
static int data_capture_log_limit = 512;
static int eye_width_limit = 35;


// *****************************************************************************

static unsigned int hut_debug_code = 1;


static unsigned int htoi(const char* s)
{
    unsigned int code;
    std::istringstream(s) >> std::hex >> code;

    return (code);
}

//----------------------------------------------------------------------------

static StringS ActiveBurst;
static TMResultM ExecBurst ()
{
    return DIGITAL.TestPattern (ActiveBurst);
}

//----------------------------------------------------------------------------

bool CheckSerdes(const PinML& pins, bool init, int stage)
{
    bool status = true;
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    const LTXC::Core::Resource rsrc(ipins.GetFilteredTesterBusResource());
    LTXC::Core::Register &reg(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext().getRegister());

    if (init == true) {
        for (LTXC::Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
            reg.setResource(*segItr);
            reg.write(LTXC::PHX_MP1::SEG1::PAT::MPAT_SERDES_DAT, 0x12340000);
            reg.write(LTXC::PHX_MP1::SEG1::PAT::XPAT_SERDES_DAT, 0x12340000);
        }
    }
    for (LTXC::Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
        reg.setResource(*segItr);
        int mpat_dat = reg.read(LTXC::PHX_MP1::SEG1::PAT::MPAT_SERDES_DAT);
        int xpat_dat = reg.read(LTXC::PHX_MP1::SEG1::PAT::XPAT_SERDES_DAT);
        int mpat_csr = reg.read(LTXC::PHX_MP1::SEG1::PAT::MPAT_SERDES_CSR);
        int xpat_csr = reg.read(LTXC::PHX_MP1::SEG1::PAT::XPAT_SERDES_CSR);
        if ((mpat_dat != xpat_dat) || (mpat_csr != xpat_csr)) {
            status = false;
            fprintf (stdout, "CheckSerdes failure - stage: %2d, slot: %d, mpat_dat: 0x%08X, xpat_dat: 0x%08X, mpat_csr: 0x%08X, xpat_csr: 0x%08X\n",
                     stage, (*segItr).getSlotId(), mpat_dat, xpat_dat, mpat_csr, xpat_csr);
        }
    }
    return status;
}

//-----------------------------------------------------------------

void GetBoardInfo(const PinML& pins)
{
    int  regAddr=0x0;
    int  xpatReadRev = 0x0, mpatReadRev = 0x0;
    int  xpatMajorRev = 0x0, xpatMinorRev = 0x0;
    int  mpatMajorRev = 0x0, mpatMinorRev = 0x0;
    int  xpatRev  = 0x0;
    int  mpatRev  = 0x0;

    // 23:16 major &0xff0000, 15:8 minor &0xff00, 7:0 REV  &0xff 
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    Core::HWContext &hwc(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext());
    const LTXC::Core::Resource rsrc(ipins.GetFilteredTesterBusResource());
    LTXC::Core::Register &reg(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext().getRegister());
    
    // Loop on all slots
    for(Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr) {
        int slot = slotItr.getSlotId();
        Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
        string partNum    = instr->getId().partNum();
        string serialNum  = instr->getId().serialNum();
        string boardRev   = instr->getId().getFullVRev();
        string boardName  = instr->getId().partName();

        Core::RegisterBus &regBus(instr->getRegisterBusByIndex(1));
        reg.setRegisterBus(regBus);

        regAddr = LTXC::PHX_MP1::SEG1::CPIN::FPGA_REV;
        xpatReadRev = reg.read(regAddr);
        xpatRev = xpatReadRev & LTXC::PHX_MP1::SEG1::CPIN::FPGA_REV_REV;
        xpatMajorRev = (xpatReadRev & LTXC::PHX_MP1::SEG1::CPIN::FPGA_REV_MAJOR) >> 16;
        xpatMinorRev = (xpatReadRev & LTXC::PHX_MP1::SEG1::CPIN::FPGA_REV_MINOR) >> 8;
  
        regAddr = LTXC::PHX_MP1::SEG1::PAT::MPAT_FPGA_REV;
        mpatReadRev = reg.read(regAddr);
        mpatRev = mpatReadRev & LTXC::PHX_MP1::SEG1::PAT::MPAT_FPGA_REV_REV;
        mpatMajorRev = (mpatReadRev & LTXC::PHX_MP1::SEG1::PAT::MPAT_FPGA_REV_MAJOR) >> 16;
        mpatMinorRev = (mpatReadRev & LTXC::PHX_MP1::SEG1::PAT::MPAT_FPGA_REV_MINOR) >> 8;
    
        fprintf (stdout, "Slot: %2d, S/N:%9s, XPAT:%d.%d.%d(0x%x), MPAT:%d.%d.%d(0x%x), P/N: %-9s, Rev: %-6s, Type: %s\n", 
                slot, serialNum.c_str(), xpatMajorRev, xpatMinorRev, xpatRev, xpatReadRev, mpatMajorRev, mpatMinorRev, mpatRev, mpatReadRev, partNum.c_str(), boardRev.c_str(), boardName.c_str());
    }
}

//----------------------------------------------------------------------------

bool CheckData(const PinML& pins, int stage)
{
    bool status = true;
    return status;        // FW MPAT 1.9.127 and XPAT 1.9.55 do not support any of the following snoopers.

    std::cout << "Calling CheckData for pins: " << pins << ", stage: " << stage << std::endl;
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    Core::HWContext &hwc(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext());
    const LTXC::Core::Resource rsrc(ipins.GetFilteredTesterBusResource());
    LTXC::Core::Register &reg(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext().getRegister());

    switch (stage) {
        case 0:
            // check current image againt golden image
            for (LTXC::Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
	        std::cout << "Inside CheckData check for case 0 " << std::endl;
                reg.setResource(*segItr);
                // Check PE <--> MPAT
                for (int ii=0; ii<3; ++ii) {
                    int value = reg.read(0x1788); // int value = reg.read(MPAT_SNOOP);
                    if (value & 0xC0000000) {     // if (value & (MPAT_SNOOP_FAIL_DAT | MPAT_SNOOP_FAIL_LEN)) {
                        // error condition is found
                        status = false;
                        switch (ii) {
                            case 0:
                                fprintf (stdout, "PE_MPAT CheckData error on slot: %d, index: 0, Mem Ch: [71:48], value: 0x%08X\n", segItr.getSlotId(), value);
                                break;
                            case 1:
                                fprintf (stdout, "PE_MPAT CheckData error on slot: %d, index: 1, Mem Ch: [47:24], value: 0x%08X\n", segItr.getSlotId(), value);
                                break;
                            case 2:
                                fprintf (stdout, "PE_MPAT CheckData error on slot: %d, index: 2, Mem Ch: [23:00], value: 0x%08X\n", segItr.getSlotId(), value);
                                break;
                            default:
                                fprintf (stdout, "PE_MPAT CheckData error - incorrect index: %d\n", ii);
                                break;
                        }
                    }
                }
#if 0
                // Current firmware doesn't support the following 3 snoopers.
                // Check MPAT <--> XPAT DC
                for (int ii=0; ii<3; ++ii) {
                    int value = reg.read(0x0788); // int value = reg.read(XPAT_SNOOP_DC);
                    if (value & 0xC0000000) {     // if (value & (XPAT_SNOOP_DC_FAIL_DAT | XPAT_SNOOP_DC_FAIL_LEN)) {
                        // error condition is found
                        status = false;
                        switch (ii) {
                            case 0:
                                fprintf (stdout, "MPAT_XPAT CheckData error on slot: %d, index: 0, Mem Ch: [71:48], value: 0x%08X\n", segItr.getSlotId(), value);
                                break;
                            case 1:
                                fprintf (stdout, "MPAT_XPAT CheckData error on slot: %d, index: 1, Mem Ch: [47:24], value: 0x%08X\n", segItr.getSlotId(), value);
                                break;
                            case 2:
                                fprintf (stdout, "MPAT_XPAT CheckData error on slot: %d, index: 2, Mem Ch: [23:00], value: 0x%08X\n", segItr.getSlotId(), value);
                                break;
                            default:
                                fprintf (stdout, "MPAT_XPAT CheckData error - incorrect index: %d\n", ii);
                                break;
                        }
                    }
                }
                // Check MPAT <--> XPAT Serdes
                for (int ii=0; ii<3; ++ii) {
                    int value = reg.read(0x0790); // int value = reg.read(XPAT_SNOOP_SER);
                    if (value & 0xC0000000) {     // if (value & (XPAT_SNOOP_SER_FAIL_DAT | XPAT_SNOOP_SER_FAIL_LEN)) {
                        // error condition is found
                        status = false;
                        switch (ii) {
                            case 0:
                                fprintf (stdout, "XPAT_SER CheckData error on slot: %d, index: 0, Mem Ch: [71:48], value: 0x%08X\n", segItr.getSlotId(), value);
                                break;
                            case 1:
                                fprintf (stdout, "XPAT_SER CheckData error on slot: %d, index: 1, Mem Ch: [47:24], value: 0x%08X\n", segItr.getSlotId(), value);
                                break;
                            case 2:
                                fprintf (stdout, "XPAT_SER CheckData error on slot: %d, index: 2, Mem Ch: [23:00], value: 0x%08X\n", segItr.getSlotId(), value);
                                break;
                            default:
                                fprintf (stdout, "XPAT_SER CheckData error - incorrect index: %d\n", ii);
                                break;
                        }
                    }
                }
                // Check XPAT <--> DDR DC
                for (int ii=0; ii<3; ++ii) {
                    int value = reg.read(0x0794); // int value = reg.read(XPAT_SNOOP_DDRDC);
                    if (value & 0xC0000000) {     // if (value & (XPAT_SNOOP_DDRDC_FAIL_DAT | XPAT_SNOOP_DDRDC_FAIL_LEN)) {
                        // error condition is found
                        status = false;
                        switch (ii) {
                            case 0:
                                fprintf (stdout, "XPAT_DDRDC CheckData error on slot: %d, index: 0, Mem Ch: [71:48], value: 0x%08X\n", segItr.getSlotId(), value);
                                break;
                            case 1:
                                fprintf (stdout, "XPAT_DDRDC CheckData error on slot: %d, index: 1, Mem Ch: [47:24], value: 0x%08X\n", segItr.getSlotId(), value);
                                break;
                            case 2:
                                fprintf (stdout, "XPAT_DDRDC CheckData error on slot: %d, index: 2, Mem Ch: [23:00], value: 0x%08X\n", segItr.getSlotId(), value);
                                break;
                            default:
                                fprintf (stdout, "XPAT_DDRDC CheckData error - incorrect index: %d\n", ii);
                                break;
                        }
                    }
                }
#endif
            }
            break;
        case 13:
            // User channels: PG_X_P13_DSP:   P3D0 P3D1 P3D2 P3D3 P3D4 P3D5 P3D6 P3D7 P3D8 P3CP P1D0 P1D1 P1D2 P1D3 P1D4 P1D5 P1D6 P1D7 P1D8 P1CP
            //                 0-83 Dut Pin:    36   37   38   39   40   41   42   43   44   46   12   13   14   15   16   17   18   19   20   22
            //                  0-71 Mem ch:    30   31   32   33   34   35   36   37   38   39   10   11   12   13   14   15   16   17   18   19
            //
            //  Mask for 13 (0,2,4,5,6 are masked)
            // +-----------+-----------+-----------+-----------+-----------+-----------+-----------+-----------+
            // |                       |71 70 69 68 67 66 65 64 63 62 61 60 59 58 57 56 55 54 53 52 51 50 49 48|
            // |                       | x  x  x  x  x  x  x  x  x  x  x  x  x  x  x  x  x  x  x  x  x  x  x  x| 0x10 FFFFFF
            // +-----------+-----------+-----------+-----------+-----------+-----------+-----------+-----------+
            // |                       |47 46 45 44 43 42 41 40 39 38 37 36 35 34 33 32 31 30 29 28 27 26 25 24|
            // |                       | x  x  x  x  x  x  x  x                                x  x  x  x  x  x| 0x20 FF003F
            // +-----------+-----------+-----------+-----------+-----------+-----------+-----------+-----------+
            // |                       |23 22 21 20 19 18 17 16 15 14 13 12 11 10  9  8  7  6  5  4  3  2  1  0|
            // |                       | x  x  x  x                                x  x  x  x  x  x  x  x  x  x| 0x30 F003FF
            // +-----------+-----------+-----------+-----------+-----------+-----------+-----------+-----------+
            //  31 30 29 28 27 26 25 24 23 22 21 20 19 18 17 16 15 14 13 12 11 10  9  8  7  6  5  4  3  2  1  0
            for (LTXC::Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
	        std::cout << "Inside CheckData setup for case 13 " << std::endl;
                reg.setResource(*segItr);
                // Setup PE <--> MPAT
                reg.write(0x1788, 0x18FFFFFF);   // reg.write(MPAT_SNOOP,       0x10FFFFFF);
                reg.write(0x1788, 0x28FF003F);   // reg.write(MPAT_SNOOP,       0x20FF003F);
                reg.write(0x1788, 0x38F003FF);   // reg.write(MPAT_SNOOP,       0x30F003FF);
                reg.write(0x1788, 0x08000000);   // reg.write(MPAT_SNOOP,       MPAT_SNOOP_LEARN);   
                //reg.write(MPAT_SNOOP,       0x10FFFFFF);
                //reg.write(MPAT_SNOOP,       0x20FF003F);
                //reg.write(MPAT_SNOOP,       0x30F003FF);
                //reg.write(MPAT_SNOOP,       MPAT_SNOOP_LEARN);   
#if 0
                // Current firmware doesn't support the following 3 snoopers.
                // Setup MPAT <--> XPAT DC
                reg.write(XPAT_SNOOP_DC,    0x10FFFFFF);         
                reg.write(XPAT_SNOOP_DC,    0x20FF003F);         
                reg.write(XPAT_SNOOP_DC,    0x30F003FF);         
                reg.write(XPAT_SNOOP_DC,    XPAT_SNOOP_DC_LEARN);
                // Setup MPAT <--> XPAT Serdes
                reg.write(XPAT_SNOOP_SER,   0x10FFFFFF);
                reg.write(XPAT_SNOOP_SER,   0x20FF003F);
                reg.write(XPAT_SNOOP_SER,   0x30F003FF);
                reg.write(XPAT_SNOOP_SER,   XPAT_SNOOP_SER_LEARN);
                // Setup XPAT <--> DDR DC
                reg.write(XPAT_SNOOP_DDRDC, 0x10FFFFFF);
                reg.write(XPAT_SNOOP_DDRDC, 0x20FF003F);
                reg.write(XPAT_SNOOP_DDRDC, 0x30F003FF);
                reg.write(XPAT_SNOOP_DDRDC, XPAT_SNOOP_DDRDC_LEARN);
#endif
                hwc.usDelay() |= reg.getTag(10).get(); 
            }
            hwc.usDelay().wait();                 
            break;
        case 02:
            // User channels:  PG_Y_P02_DSP:  P2D0 P2D1 P2D2 P2D3 P2D4 P2D5 P2D6 P2D7 P2D8 P2CP P0D0 P0D1 P0D2 P0D3 P0D4 P0D5 P0D6 P0D7 P0D8 P0CP
            //                 0-83 Dut Pin:    24   25   26   27   28   29   30   31   32   34    0    1    2    3    4    5    6    7    8   10
            //                  0-71 Mem ch:    20   21   22   23   24   25   26   27   29   29    0    1    2    3    4    5    6    7    8    9
            //
            //  Mask for 02 (1,3,4,5,6 are masked)
            // +-----------+-----------+-----------+-----------+-----------+-----------+-----------+-----------+
            // |                       |71 70 69 68 67 66 65 64 63 62 61 60 59 58 57 56 55 54 53 52 51 50 49 48|
            // |                       | x  x  x  x  x  x  x  x  x  x  x  x  x  x  x  x  x  x  x  x  x  x  x  x| 0x10 FFFFFC
            // +-----------+-----------+-----------+-----------+-----------+-----------+-----------+-----------+
            // |                       |47 46 45 44 43 42 41 40 39 38 37 36 35 34 33 32 31 30 29 28 27 26 25 24|
            // |                       | x  x  x  x  x  x  x  x  x  x  x  x  x  x  x  x  x  x                  | 0x20 FFFFC0
            // +-----------+-----------+-----------+-----------+-----------+-----------+-----------+-----------+
            // |                       |23 22 21 20 19 18 17 16 15 14 13 12 11 10  9  8  7  6  5  4  3  2  1  0|
            // |                       |             x  x  x  x  x  x  x  x  x  x                              | 0x30 0FFC00
            // +-----------+-----------+-----------+-----------+-----------+-----------+-----------+-----------+
            //  31 30 29 28 27 26 25 24 23 22 21 20 19 18 17 16 15 14 13 12 11 10  9  8  7  6  5  4  3  2  1  0
            for (LTXC::Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
                reg.setResource(*segItr);
                // Setup PE <--> MPAT
                reg.write(0x1788, 0x10FFFFFC);    // reg.write(MPAT_SNOOP,       0x10FFFFFC);
                reg.write(0x1788, 0x20FFFFC0);    // reg.write(MPAT_SNOOP,       0x20FFFFC0);
                reg.write(0x1788, 0x300FFC00);    // reg.write(MPAT_SNOOP,       0x300FFC00);
                reg.write(0x1788, 0x08000000);    // reg.write(MPAT_SNOOP,       MPAT_SNOOP_LEARN);
                //reg.write(MPAT_SNOOP,       0x10FFFFFC);
                //reg.write(MPAT_SNOOP,       0x20FFFFC0);
                //reg.write(MPAT_SNOOP,       0x300FFC00);
                //reg.write(MPAT_SNOOP,       MPAT_SNOOP_LEARN);
#if 0
                // Current firmware doesn't support the following 3 snoopers.
                // Setup MPAT <--> XPAT DC                                                            
                reg.write(XPAT_SNOOP_DC,    0x10FFFFFC);
                reg.write(XPAT_SNOOP_DC,    0x20FFFFC0);
                reg.write(XPAT_SNOOP_DC,    0x300FFC00);
                reg.write(XPAT_SNOOP_DC,    XPAT_SNOOP_DC_LEARN);
                // Setup MPAT <--> XPAT Serdes
                reg.write(XPAT_SNOOP_SER,   0x10FFFFFC);
                reg.write(XPAT_SNOOP_SER,   0x20FFFFC0);
                reg.write(XPAT_SNOOP_SER,   0x300FFC00);
                reg.write(XPAT_SNOOP_SER,   XPAT_SNOOP_SER_LEARN);
                // Setup XPAT <--> DDR DC
                reg.write(XPAT_SNOOP_DDRDC, 0x10FFFFFC);
                reg.write(XPAT_SNOOP_DDRDC, 0x20FFFFC0);
                reg.write(XPAT_SNOOP_DDRDC, 0x300FFC00);
                reg.write(XPAT_SNOOP_DDRDC, XPAT_SNOOP_DDRDC_LEARN);
#endif
                hwc.usDelay() |= reg.getTag(10).get(); 
            }
            hwc.usDelay().wait();                 
            break;
        default:
            fprintf (stdout, "CheckData error - invalid stage: %d\n", stage);
            break;
    }
    return status;
}

//----------------------------------------------------------------------------

TMResultM CheckCaptureData (StringS &cap_ref, UnsignedM &expected_word_count, UnsignedM1D &expected_data)
{
    TMResultM capture_result = TM_PASS;
    DatalogFilterS dlog_filter = TestProg.GetDatalogFilter();
    BoolM expected_time_out (false);
    BoolM actual_time_out = DIGITAL.WaitForCapture(cap_ref);
    unsigned int max_datalog_length = ( datalog_all )?((data_capture_log_limit==-1)?expected_data.GetSize():data_capture_log_limit):data_capture_log_limit;
    if (actual_time_out != expected_time_out) {
        StringS DlogComment = "Testing timeout for: ";
        DlogComment += cap_ref;
        IntS MinorId (100);
        TMResultM local_result = DLOG.Value (actual_time_out, expected_time_out, expected_time_out, UTL_VOID, DlogComment, UTL_VOID, UTL_VOID, MinorId);
        DLOG.AccumulateResults (capture_result, local_result);
    }

    UnsignedM actual_word_count;
    DIGITAL.ReadCaptureWordCount(cap_ref, actual_word_count, expected_word_count);
    if (actual_word_count != expected_word_count) {
        StringS DlogComment = "Testing word count for: ";
        DlogComment += cap_ref;
        IntS MinorId (101);
        TMResultM local_result = DLOG.Value (actual_word_count, expected_word_count, expected_word_count, UTL_VOID, DlogComment, UTL_VOID, UTL_VOID, MinorId);
        DLOG.AccumulateResults (capture_result, local_result);
    }

    unsigned int num_words = expected_word_count[*(ActiveSites.Begin())];
    UnsignedM1D actual_data(num_words);
    DIGITAL.ReadCapture(cap_ref, actual_data, expected_data);
    if (actual_data != expected_data) {
        StringS DlogComment = "Testing capture data for: ";
        DlogComment += cap_ref;
        IntS MinorId (102);
        for (int kk=0; kk<max_datalog_length; ++kk) {
            TMResultM local_result = DLOG.Value (actual_data[kk], expected_data[kk], expected_data[kk], UTL_VOID, (IntS)kk+","+DlogComment, UTL_VOID, UTL_VOID, MinorId);
            DLOG.AccumulateResults (capture_result, local_result);
        }
    }
    TestProg.SetDatalogFilter(dlog_filter);
    return capture_result;
}

//----------------------------------------------------------------------------

void smasherDlog ( char* buff1, char* buff2, Axis axis_tsd, const char* portc, const char* fcanddc, const char* dsStr, int num_steps, 
                   int ii, double tper_value, int start_step, int stop_step)
{
    DatalogFilterS dlog_filter = TestProg.GetDatalogFilter();
    double start_point = 300 + (tper_value*start_step)*1e12/100;
    double stop_point = 300 + (tper_value*stop_step)*1e12/100;
    double mid_point = 300 + (tper_value*(stop_step-start_step)/2)*1e12/100;

    if ( true ) {
        sprintf (buff1, "%d:%d", ii, num_steps);
        if ( strcmp(fcanddc, "data capture") == 0 )
            sprintf (buff2, "  Timing smasher and %s on ports %s, step: %7s, period value: %6.3fns, frequency: %6.3fMHz strobe: %6.2fps", fcanddc, portc, buff1, tper_value * 1e9, 1e-6 / tper_value, 
                              ((start_step==stop_step)?start_point:mid_point) );
        else if ( strcmp(fcanddc, "base_func") == 0 )
            sprintf (buff2, "  Timing smasher base function test on ports %s, step: %7s, period value: %6.3fns, frequency: %6.3fMHz strobe: %6.2fps", portc, buff1, tper_value * 1e9, 1e-6 / tper_value, 
                              ((start_step==stop_step)?start_point:mid_point) );
        else
            sprintf (buff2, "  Timing smasher and %s on ports %s, step: %7s, period value: %6.3fns, frequency: %6.3fMHz, %s: %6.2fps-%6.2fps", fcanddc, portc, buff1, tper_value * 1e9, 1e-6 / tper_value, dsStr, start_point, stop_point);
        TestProg.SetDatalogFilter(DATALOG_FILTER_ON);
        DLOG.Text (buff2);
        TestProg.SetDatalogFilter(dlog_filter);
    }
}

//----------------------------------------------------------------------------

TMResultM PostProcessPlot(TMResultM &local_50result, FloatM2D sdArrayPort1, FloatM2D sdArrayPort2, int port_idx, Axis axis_tper, StringS srchStr, 
                          const char* portStr, int start_step, int stop_step, int start_sd_step, int stop_sd_step)
{
    TMResultM local_result =  TM_PASS;
    FloatM2D sdArray;
    char portstr;

    // Port - port_idx =  0 or 1,  2 ( last )
    for(int pp=0; pp < ((port_idx>1)?2:1); pp++) {
	if ( port_idx > 1 )  {
            switch (pp) {
                case 1:
                    sdArray = sdArrayPort2;
                    portstr = portStr[pp];
                    break;
                default:
                    sdArray = sdArrayPort1;
                    portstr = portStr[pp];
            }
        }
        else {
            if ( combine_ports )
                sdArray = sdArrayPort1;
            else {
		switch (port_idx) {
                    case 1:
			sdArray = sdArrayPort2;
			portstr = portStr[port_idx];
			break;
                    default:
			sdArray = sdArrayPort1;
			portstr = portStr[port_idx];
		}
	    }
        }

	for(SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
	    SITE site = s1.GetValue();    
	    StringS failStr = "";
	    for(int ii=start_step; ii<=stop_step; ii++) {
		if ( combine_ports )
		    cout << "  Port " << portStr;
		else cout << "  Port  " << portstr;
		cout  << " " << srchStr << " Site=" << site << " |";
		int passIdx = 0;
		for(int jj=start_sd_step; jj <=stop_sd_step; jj++) {
		    // Inside Eye
                    if (( jj >= stop_sd_step*(50-eye_width_limit/2)/100 ) && ( jj <= stop_sd_step*(50+eye_width_limit/2)/100 ) ) {
			if ( sdArray[site][ii][jj]==0 ) {
			    cout << "P"; passIdx++;
			}
			else {
                            cout << "-"; failStr = CONV.IntToString(eye_width_limit) + "% Eye, "; 
			}
		    }
		    else { // Outside eye
			if (sdArray[site][ii][jj]==0)  { passIdx++; cout << "P"; }
			else  cout << "-";
		    }
		}
		StringS tempFailStr = ""; 
		if ( passIdx == 0 ) {
		    failStr = "All";
		}
		else {
		    if ((stop_sd_step - start_sd_step) >= 16 ) {
			// forward 1st
			int idx =0;
			for(int x=start_sd_step; x<=stop_sd_step; x++) {
			    if ( sdArray[site][ii][x] == 0)   // 1st transition or PASS
				break;
			    idx++;
			}
			if ( idx <= stop_sd_step/2 ) { // till 1/2
			    if ( (sdArray[site][ii][idx] == sdArray[site][ii][idx+1] ) &&  (sdArray[site][ii][idx] != sdArray[site][ii][idx+2]) )  // FFPPF Hole 
				tempFailStr += "Hole front, ";
			    else if ( (sdArray[site][ii][idx] != sdArray[site][ii][idx+1] ) &&  (sdArray[site][ii][idx] == sdArray[site][ii][idx+2] )) {  // FFPFP  ok
			    }
			    for(int x=idx+3; x<stop_sd_step/2; x++) {
				if ( sdArray[site][ii][x] == 1) {   // If F between P to 1/2 region
				    tempFailStr += "Hole front-mid, ";
				    break;
				}             
			    }
			}
			// backward 1st 
			idx =0;
			for(int x=stop_sd_step-1; x>=start_sd_step; x--) {
			    if ( sdArray[site][ii][x] == 0)   // backward 1st transition or PASS
				break;
			    idx++;
			}
			if ( idx <= stop_sd_step/2 ) { // till 1/2
			    if ( (sdArray[site][ii][stop_sd_step-1-idx] == sdArray[site][ii][stop_sd_step-2-idx] ) &&  (sdArray[site][ii][stop_sd_step-1-idx] != sdArray[site][ii][stop_sd_step-3-idx]) )  // FPPFF Hole 
				tempFailStr += "Hole back, ";
			    else if ( (sdArray[site][ii][stop_sd_step-1-idx] != sdArray[site][ii][stop_sd_step-2-idx] ) &&  (sdArray[site][ii][stop_sd_step-1-idx] == sdArray[site][ii][stop_sd_step-3-idx] )) {  // PFPFF  ok
			    }
			    for(int x=stop_sd_step-4-idx; x>stop_sd_step/2; x--) {
				if ( sdArray[site][ii][x] == 1) {   // If F between P to 1/2 region
				    tempFailStr += "Hole back-mid, ";
				    break;
				}
			    }              
			}
		    } // find if steps are greater than 16.
		} // at least one PASS
		failStr += tempFailStr;
		// Finding holes
		cout << "|" << " " << ii << "-" << 1*1e-6/axis_tper.GetValue(ii)[site] << " MHz, " << ((failStr.Length()>0)?("Fail "+failStr):"") << endl;
		if ( failStr.Find("Hole") >= 0 ) local_result[site] = TM_FAIL;
                if ( failStr.Find(CONV.IntToString(eye_width_limit)) >= 0 ) local_50result[site] = TM_FAIL;
		failStr = "";
	    } // Freq
	} // Site
	
    } // port
    
    return local_result;
}

//----------------------------------------------------------------------------

void testlogAnd50test(TMResultM burst_result, int i, int j, UnsignedM2D &sdArray, int portno, int stop_sd_step)
{
    // Log P or F data
    for(SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
        SITE site = s1.GetValue();    
        sdArray[site][i][j] = ((burst_result[site] == TM_FAIL )?1:0); 
    }
}

//----------------------------------------------------------------------------

void checkGoldenFiles(const char* filename, const char* &newPath)
{
    const char* dirName = "MPTimingSmasher_1066Mb_BUT";
    StringS curDir = TestProg.GetDirectory();
    StringS bPathS = "/opt/ltx/releases/", fPathS = "/working/x86_64_linux_2.6.32/Stage3.TRIL.VX6/trillium/unit_test/BUT/MPTimingSmasherTestBUT/MPTimingSmasher_1066Mb_BUT/", newPathS = "";
    const char *tgt = getenv("TARGET_NAME");
    if ( curDir.Find(dirName) <= 0 ) {
        if ( access(filename,F_OK) != -1 )  {
            newPathS = curDir;
        }
        else newPathS = bPathS + StringS(tgt) + fPathS;
    }
    else {
        if ( curDir.Find(dirName) > 0 ) 
            newPathS = curDir;
        else newPathS = curDir+dirName;
    }
    newPath = newPathS + StringS(filename);
}

//----------------------------------------------------------------------------

TEST(PHXTestBurstInit)
{
    // This must be the first test

    const char *HUT_DEBUG_STRING = getenv("HUT_DEBUG");

    if (HUT_DEBUG_STRING != NULL) {
        hut_debug_code = htoi(HUT_DEBUG_STRING);
        cout << "HUT_DEBUG (input string) : " << HUT_DEBUG_STRING << " - hut_debug_code : " << hut_debug_code << " (0x" << hex << hut_debug_code << dec << ")" << endl;
    }

    OpVar op_var = OpVar::Find("PeriodWalkStartStep");
    if (op_var.Valid()) {
        const Expression expr = op_var.GetContent();
        period_walk_start_step = (expr.GetValue()).GetIntS();
    }

    op_var = OpVar::Find("PeriodWalkStopStep");
    if (op_var.Valid()) {
        const Expression expr = op_var.GetContent();
        period_walk_stop_step = (expr.GetValue()).GetIntS();
    }

    op_var = OpVar::Find("StrobeMarkerStartStep");
    if (op_var.Valid()) {
        const Expression expr = op_var.GetContent();
        strobe_marker_start_step = (expr.GetValue()).GetIntS();
    }

    op_var = OpVar::Find("StrobeMarkerStopStep");
    if (op_var.Valid()) {
        const Expression expr = op_var.GetContent();
        strobe_marker_stop_step = (expr.GetValue()).GetIntS();
    }

    op_var = OpVar::Find("DriveMarkerStartStep");
    if (op_var.Valid()) {
        const Expression expr = op_var.GetContent();
        drive_marker_start_step = (expr.GetValue()).GetIntS();
    }

    op_var = OpVar::Find("DriveMarkerStopStep");
    if (op_var.Valid()) {
        const Expression expr = op_var.GetContent();
        drive_marker_stop_step = (expr.GetValue()).GetIntS();
    }

    op_var = OpVar::Find("EnableStrobeSweep_13");
    if (op_var.Valid()) {
        const Expression expr = op_var.GetContent();
        enable_strobe_sweep_13 = (expr.GetValue()).GetBoolS();
    }

    op_var = OpVar::Find("EnableDriveSweep_13");
    if (op_var.Valid()) {
        const Expression expr = op_var.GetContent();
        enable_drive_sweep_13 = (expr.GetValue()).GetBoolS();
    }

    op_var = OpVar::Find("EnableDataCaptureSweep_13");
    if (op_var.Valid()) {
        const Expression expr = op_var.GetContent();
        enable_data_capture_sweep_13 = (expr.GetValue()).GetBoolS();
    }

    op_var = OpVar::Find("EnableStrobeSweep_02");
    if (op_var.Valid()) {
        const Expression expr = op_var.GetContent();
        enable_strobe_sweep_02 = (expr.GetValue()).GetBoolS();
    }

    op_var = OpVar::Find("EnableDriveSweep_02");
    if (op_var.Valid()) {
        const Expression expr = op_var.GetContent();
        enable_drive_sweep_02 = (expr.GetValue()).GetBoolS();
    }

    op_var = OpVar::Find("EnableDataCaptureSweep_02");
    if (op_var.Valid()) {
        const Expression expr = op_var.GetContent();
        enable_data_capture_sweep_02 = (expr.GetValue()).GetBoolS();
    }

    op_var = OpVar::Find("EnablePortsMask");
    if (op_var.Valid()) {
        const Expression expr = op_var.GetContent();
        enable_ports_mask = (expr.GetValue()).GetBoolS();
    }

    op_var = OpVar::Find("CombinePorts");
    if (op_var.Valid()) {
        const Expression expr = op_var.GetContent();
        combine_ports = expr.GetValue().GetBoolS();
    }

    op_var = OpVar::Find("DataLogAll");
    if (op_var.Valid()) {
        const Expression expr = op_var.GetContent();
        datalog_all = expr.GetValue().GetBoolS();
    }

    op_var = OpVar::Find("LongPatternFrequencyIndex");
    if (op_var.Valid()) {
        const Expression expr = op_var.GetContent();
        long_pattern_frequency_index = (expr.GetValue()).GetIntS();
    }

    op_var = OpVar::Find("DataCaptureLogLimit");
    if (op_var.Valid()) {
        const Expression expr = op_var.GetContent();
        data_capture_log_limit = (expr.GetValue()).GetIntS();
    }

    op_var = OpVar::Find("EyeWidthLimit");
    if (op_var.Valid()) {
        const Expression expr = op_var.GetContent();
        eye_width_limit = (expr.GetValue()).GetIntS();
    }
}

//----------------------------------------------------------------------------

TEST(DisplayBoardInfo)
{
    PinML TestPins("AllPins");
    cout << "------------------------- Board Info ------------------------------------------------" << endl;
    GetBoardInfo(TestPins[0]);
    cout << "-------------------------------------------------------------------------------------" << endl;
}

//----------------------------------------------------------------------------

TEST(RunFocusCal)
{
    cout << "----------------------------------------------------" << endl;
    cout << "  Running Focus Calibration                         " << endl;
    cout << "----------------------------------------------------" << endl;

    PinML TestPins("AllPins");
    StringS CalibrationFile ("MP1066ModeTestsHUT");
    BoolS LoadFromFile (false);
    TMResultM resultM = DIGITAL.CalibrateFixture(TestPins, CalibrationFile, LoadFromFile);
    CHECK(resultM == TM_PASS);
}

//----------------------------------------------------------------------------

TEST(TimingSmasher1066M_Ports_13)
{
    cout << "----------------------------------------------------" << endl;
    cout << "  Timing smasher 533M ~ 1066M Ports 02 - 13         " << endl;
    cout << "----------------------------------------------------" << endl;

    OpVar op_var = OpVar::Find("En_TimingSmasher1066M_Ports_13");
    CHECK (op_var.Valid());
    if (op_var.Valid()) {
        const Expression expr = op_var.GetContent();
        if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == false)) {
            cout << " ** TimingSmasher1066M_Ports_13 Test is bypassed **" << endl;
            return;
        }
        else {
            cout << "Start of timing smasher 1066M Ports 1 and 3" << endl;
        }
    }

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setupObjects("SubFlow_OnStart_0_0__0", "MaskTiming", "MaskLevels", "Levels0", "SetupCapPorts13");
    CHECK(setupObjects.Valid());

    DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);
    DIGITAL.SetTimeout(2);

    CallbackFunction CB(ExecBurst);
    ActiveBurst = "PatCapPorts13";

    FILE *pFile;
    const char *filename = "CaptureDataGoldFile_13.txt";
    const char *newFilePath;
    checkGoldenFiles(filename, newFilePath);
    if ( access(newFilePath,F_OK) != -1 ) pFile = fopen(newFilePath, "r");
    else  cout << "No golden file(s) exist... Or path is wrong ...." << newFilePath << endl; 

    int num_words = 32768*20;  // 655360
    UnsignedM1D expected_data(num_words);
    UnsignedM expected_word_count(num_words);
    UnsignedM1D captureData;
    UTL::PinML dsp_pins("PG_X_P13_DSP");
    StringS cap_ref ("CREF13");
    DIGITAL.DefineParallelCapture(dsp_pins, cap_ref, num_words);
    DIGITAL.StartCapture(cap_ref);

    StringS DlogComment(ActiveBurst);
    TMResultM resultM = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
    // Function test PASS/FAIL
    if ( datalog_all )
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, DlogComment, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);
    if (RunTime.BreakpointActive("AfterBurst13")) RunTime.Breakpoint("AfterBurst13", "AfterBurst13 PatCapPorts13");

    // Setup stuff for DSP-Capture
    unsigned int valued = 0;
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        UTL::SITE site_no = *siteItr;
        for (int ii=0; ii<expected_data.GetSize(); ++ii) {
            //expected_data[site_no][ii] = captureData[site_no][ii];  // max 0xfffff  = 20 bits
            //fprintf(pFile, "%d,\n",captureData[site_no][ii]);
            fscanf(pFile,"%d,", &valued); 
            expected_data[site_no][ii] = valued;  // max 0xfffff  = 20 bits
        }
        rewind(pFile);
    }
    fclose(pFile);

    // Check DSP capture results
    TMResultM capture_result = CheckCaptureData (cap_ref, expected_word_count, expected_data);
    CHECK(capture_result == TM_PASS);

    int max_port_number = ( combine_ports )?1:2;
    // Walk period
    Search walk_periods;
    Axis axis_tper = Axis::Find("Axis_per");
    walk_periods.SetAxis(axis_tper);
    int num_steps = walk_periods.GetNumberOfSteps();
    // Sweep Strobe
    Search sweep_strobes;
    Axis axis_tstb = Axis::Find("Axis_tcmp1");
    sweep_strobes.SetAxis(axis_tstb);
    int num_stb_steps = sweep_strobes.GetNumberOfSteps();
    // Sweep Drive
    Search sweep_drives;
    Axis axis_tdrv = Axis::Find("Axis_tdrv1");
    sweep_drives.SetAxis(axis_tdrv);
    int num_drv_steps = sweep_drives.GetNumberOfSteps();
    SiteIter site_iter = ActiveSites.Begin();
    SITE first_active_site = *site_iter;

    char buff1[1024];
    char buff2[1024];
    const char* stb = "strobe";
    const char* drv = "drive";
    const char* dcs = "data capture";
    const char* fcs = "period walk";
    int start_step = 0;
    int stop_step = num_steps;
    int start_stb_step = 0;
    int stop_stb_step = num_stb_steps;
    int start_drv_step = 0;
    int stop_drv_step = num_drv_steps;


    if (period_walk_start_step != -1)
        if ((period_walk_start_step >= start_step) && (period_walk_start_step <= stop_step))
            start_step = period_walk_start_step;
        else
            CHECK(false);
    if (period_walk_stop_step != -1)
        if ((period_walk_stop_step >= start_step) && (period_walk_stop_step <= stop_step))
            stop_step = period_walk_stop_step;
        else
            CHECK(false);
    if (strobe_marker_start_step != -1)
        if ((strobe_marker_start_step >= start_stb_step) && (strobe_marker_start_step <= stop_stb_step))
            start_stb_step = strobe_marker_start_step;
        else
            CHECK(false);
    if (strobe_marker_stop_step != -1)
        if ((strobe_marker_stop_step >= start_stb_step) && (strobe_marker_stop_step <= stop_stb_step))
            stop_stb_step = strobe_marker_stop_step;
        else
            CHECK(false);
    if (drive_marker_start_step != -1)
        if ((drive_marker_start_step >= start_drv_step) && (drive_marker_start_step <= stop_drv_step))
            start_drv_step = drive_marker_start_step;
        else
            CHECK(false);
    if (drive_marker_stop_step != -1)
        if ((drive_marker_stop_step >= start_drv_step) && (drive_marker_stop_step <= stop_drv_step))
            stop_drv_step = drive_marker_stop_step;
        else
            CHECK(false);


    UnsignedM2D stbArray(stop_step+1, stop_stb_step+1);   // frequency step , strobe step
    UnsignedM2D drvArray(stop_step+1, stop_drv_step+1);   // frequency step , drive step
    UnsignedM2D stbArray1(stop_step+1, stop_stb_step+1);   // frequency step , strobe step
    UnsignedM2D drvArray1(stop_step+1, stop_drv_step+1);   // frequency step , drive step
    // Period/Frequency
    for (int ii=start_step; ii<=stop_step; ++ii) {   
        SearchErrorsS execute_result = walk_periods.ExecuteStep(ii);
        CHECK(execute_result == SEARCH_NO_ERRORS);
        // Display current period/frequency setting
        FloatM tper_floatM = axis_tper.GetValue(ii);
        double tper_value = double(tper_floatM[first_active_site]);

        if (RunTime.BreakpointActive("BfBaseFunc13")) RunTime.Breakpoint("BfBaseFunc13", "BfBaseFunc13");
        TMResultM rslt_mfrequency = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
        smasherDlog( buff1, buff2, axis_tdrv, "13", "base_func", drv, num_steps, ii, tper_value, start_stb_step, stop_stb_step);
        CHECK(rslt_mfrequency == TM_PASS);
        if ((rslt_mfrequency != TM_PASS) && (datalog_all))
            DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), rslt_mfrequency, DlogComment, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        if (RunTime.BreakpointActive("AfBaseFunc13")) RunTime.Breakpoint("AfBaseFunc13", "AfBaseFunc13");

        // strobe sweep - tcmp1
        if ( enable_strobe_sweep_13 ) {

            smasherDlog( buff1, buff2, axis_tstb, "13", fcs, stb, num_steps, ii, tper_value, start_stb_step, stop_stb_step);
            for(int p=0; p<max_port_number; p++) {  // Port
                StringS axis_strobe_string = "Axis_tcmp1";
                if ( !combine_ports ) {
                    if ( enable_ports_mask ) {
                        DIGITAL.SetCompareMode("AllPins", DIGITAL_CMP_MODE_MASK);   // Mask All
                        if ( p == 0 )
                            DIGITAL.SetCompareMode("PG_X_Port1_Data+P1CP", DIGITAL_CMP_MODE_PATTERN);   // Mask 2-3
                        else
                            DIGITAL.SetCompareMode("PG_X_Port3_Data+P3CP", DIGITAL_CMP_MODE_PATTERN);   // Mask 0-1
                    }
                    else {
                        axis_strobe_string = (p==0)?"Axis_tcmp01":"Axis_tcmp23";
                    }
                }
                axis_tstb = Axis::Find(axis_strobe_string);
                sweep_strobes.SetAxis(axis_tstb);

                for (int jj=start_stb_step; jj<=stop_stb_step; ++jj) {   
                    SearchErrorsS execute_result = sweep_strobes.ExecuteStep(jj);
                    CHECK(execute_result == SEARCH_NO_ERRORS);

                    // Initialize the FW serdes link
                    bool firmware_status = CheckSerdes(RunTime.GetActivePatternSetup().GetPatternPins(), true, 10);
                    CHECK(firmware_status == true);

                    if (RunTime.BreakpointActive("BfStbSweep13"))   RunTime.Breakpoint("BfStbSweep13", "BfStbSweep13");
                    TMResultM burst_result = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
                    if ((burst_result != TM_PASS) && (datalog_all)) {
                        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), burst_result, DlogComment, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
                    }
                    testlogAnd50test(burst_result, ii, jj, (p==0)?stbArray:stbArray1, p, stop_stb_step);

                    // Check FW serdes status after pattern burst
                    firmware_status = CheckSerdes(RunTime.GetActivePatternSetup().GetPatternPins(), false, 11);
                    CHECK(firmware_status == true);

                    // Breakpoint handling
                    if (RunTime.BreakpointActive("AfStbSweep13"))   RunTime.Breakpoint("AfStbSweep13", "AfStbSweep13");
                } // strobe
                sweep_strobes.Restore(false);
                if ( (enable_ports_mask) && (!combine_ports) ) DIGITAL.SetCompareMode("AllPins", DIGITAL_CMP_MODE_PATTERN);   // Enable All
                TMResultM eye_width_status = TM_PASS;
                TMResultM strobe_status = PostProcessPlot(eye_width_status, stbArray, stbArray1, p, axis_tper, "Stb", "13", ii, ii, start_stb_step, stop_stb_step);       
                CHECK(eye_width_status == TM_PASS);
                CHECK(strobe_status == TM_PASS);
            }  // ports
        }  // 13 strobe

       
        if ( enable_drive_sweep_13 ) {
            // drive sweep - tdrv1
            smasherDlog( buff1, buff2, axis_tdrv, "13", fcs, drv, num_steps, ii, tper_value, start_drv_step, stop_drv_step);
            for(int p=0; p<max_port_number; p++) {  // Port
                // Initialize each ports' compare ports
                StringS axis_drive_string = "Axis_tdrv1";
                if ( !combine_ports ) {
                    if ( enable_ports_mask ) {
                        DIGITAL.SetCompareMode("AllPins", DIGITAL_CMP_MODE_MASK);   // Mask All
                        if ( p == 0 )
                            DIGITAL.SetCompareMode("PG_X_Port1_Data+P1CP", DIGITAL_CMP_MODE_PATTERN);   // Mask 2-3
                        else
                            DIGITAL.SetCompareMode("PG_X_Port3_Data+P3CP", DIGITAL_CMP_MODE_PATTERN);   // Mask 0-1
                    }
                    else {
                        switch (p) { 
                            case 1:
                                axis_tstb = Axis::Find("Axis_tcmp23");
                                sweep_strobes.SetAxis(axis_tstb);
                                axis_drive_string = "Axis_tdrv23";
                                break;
                            default: 
                                axis_tstb = Axis::Find("Axis_tcmp01");
                                sweep_strobes.SetAxis(axis_tstb);
                                axis_drive_string = "Axis_tdrv01";
                        }
                    }
                }
                axis_tdrv = Axis::Find(axis_drive_string);
                sweep_drives.SetAxis(axis_tdrv);

                for (int jj=stop_drv_step; jj>=start_drv_step; --jj) {   
                    SearchErrorsS execute_result = sweep_drives.ExecuteStep(jj);
                    CHECK(execute_result == SEARCH_NO_ERRORS);
                    FloatM tdrv_floatM = axis_tdrv.GetValue(jj);
                    double tdrv_value = double(tdrv_floatM[first_active_site]);

                    // Strobe should be end of drv location
                    sweep_strobes.ExecuteStep(num_drv_steps);

                    // Initialize the FW serdes link
                    bool firmware_status = CheckSerdes(RunTime.GetActivePatternSetup().GetPatternPins(), true, 10);
                    CHECK(firmware_status == true);
        
                    if (RunTime.BreakpointActive("BfDrvSweep13"))   RunTime.Breakpoint("BfDrvSweep13", "BfDrvSweep13");
                    TMResultM burst_result = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
                    if ((burst_result != TM_PASS) && (datalog_all)) {
                        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), burst_result, DlogComment, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
                    }
                    testlogAnd50test(burst_result, ii, jj, (p==0)?drvArray:drvArray1, p, stop_drv_step);

                    // Check FW serdes status after pattern burst
                    firmware_status = CheckSerdes(RunTime.GetActivePatternSetup().GetPatternPins(), false, 11);
                    CHECK(firmware_status == true);

                    // Breakpoint handling
                    if (RunTime.BreakpointActive("AfDrvSweep13"))   RunTime.Breakpoint("AfDrvSweep13", "AfDrvSweep13");
                } // drive
                sweep_strobes.Restore(false);
                sweep_drives.Restore(false);
                if ( (enable_ports_mask) && (!combine_ports) ) DIGITAL.SetCompareMode("AllPins", DIGITAL_CMP_MODE_PATTERN);   // Enable All
                TMResultM eye_width_status = TM_PASS;
                TMResultM drive_status = PostProcessPlot(eye_width_status, drvArray, drvArray1, p, axis_tper, "Drv", "13", ii, ii, start_drv_step, stop_drv_step);       
                CHECK(eye_width_status == TM_PASS);
                CHECK(drive_status == TM_PASS);
            }  // Ports
        }  // drive 

        if ( enable_data_capture_sweep_13 ) {
            // Display current period/frequency setting
            smasherDlog( buff1, buff2, axis_tdrv, "13", dcs, drv, num_steps, ii, tper_value, start_stb_step, stop_stb_step);

            // Initialize the FW serdes link
            bool firmware_status = CheckSerdes(RunTime.GetActivePatternSetup().GetPatternPins(), true, 10);
            CHECK(firmware_status == true);
        
            if (ii == start_step) {
                firmware_status = CheckData (RunTime.GetActivePatternSetup().GetPatternPins(), 13);
                CHECK(firmware_status == true);
            }

            if (RunTime.BreakpointActive("BfDCapture13"))   RunTime.Breakpoint("BfDCapture13", "BfDCapture13");
            DIGITAL.StartCapture (cap_ref);
            TMResultM burst_result = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
            if ((burst_result != TM_PASS)  && (datalog_all)) {
                DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), burst_result, DlogComment, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
            }
            CHECK(burst_result == TM_PASS);

            //// Check FW serdes status after pattern burst
            firmware_status = CheckSerdes(RunTime.GetActivePatternSetup().GetPatternPins(), false, 11);
            CHECK(firmware_status == true);

            // Check FW snoopers
            if (ii != start_step) {
                firmware_status = CheckData (RunTime.GetActivePatternSetup().GetPatternPins(), 0);
                CHECK(firmware_status == true);
            }

            // Check DSP capture results 
            TMResultM capture_result = CheckCaptureData (cap_ref, expected_word_count, expected_data);
            CHECK(capture_result == TM_PASS);

            // Check FW serdes status after reading data capture
            firmware_status = CheckSerdes(RunTime.GetActivePatternSetup().GetPatternPins(), false, 12);
            CHECK(firmware_status == true);

            // Breakpoint handling
            if (RunTime.BreakpointActive("AfDCapture13"))   RunTime.Breakpoint("AfDCapture13", "AfDCapture13");
        } // d-capture
    } // Freq

    DIGITAL.ClearAllCaptures();
    walk_periods.Restore(false);

    TMResultM eye_width_status;
    if ( enable_strobe_sweep_13 ) {
	//stb
	cout << endl << endl << "  Timing smasher Ports 02 - 13  Comparator Marker Shmoo Summary----------------" << endl;
	TMResultM strobe_status = PostProcessPlot(eye_width_status, stbArray, stbArray1, max_port_number, axis_tper, "Stb", "13", start_step, stop_step, start_stb_step, stop_stb_step);       
    } 
    if ( enable_drive_sweep_13 ) {
        // drv
        cout << endl << endl << "  Timing smasher Ports 02 - 13  Driver Marker Shmoo Summary ---------------" << endl;
	TMResultM drive_status = PostProcessPlot(eye_width_status, drvArray, drvArray1, max_port_number, axis_tper, "Drv", "13", start_step, stop_step, start_drv_step, stop_drv_step);       
    }
}

//----------------------------------------------------------------------------

TEST(TimingSmasher1066M_Ports_02)
{
    cout << "----------------------------------------------------" << endl;
    cout << "  Timing smasher 533M ~ 1066M Ports 13 - 02         " << endl;
    cout << "----------------------------------------------------" << endl;

    OpVar op_var = OpVar::Find("En_TimingSmasher1066M_Ports_02");
    CHECK (op_var.Valid());
    if (op_var.Valid()) {
        const Expression expr = op_var.GetContent();
        if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == false)) {
            cout << " ** TimingSmasher1066M_Ports_02 Test is bypassed **" << endl;
            return;
        }
        else {
            cout << "Start of timing smasher 1066M on Ports 0 and 2" << endl;
        }
    }

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setupObjects("SubFlow_OnStart_0_0__0", "MaskTiming", "MaskLevels", "Levels0", "SetupCapPorts02");
    CHECK(setupObjects.Valid());

    DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);
    DIGITAL.SetTimeout(2);

    CallbackFunction CB(ExecBurst);
    ActiveBurst = "PatCapPorts02";

    FILE *pFile;
    const char *filename = "CaptureDataGoldFile_02.txt";
    const char *newFilePath;
    checkGoldenFiles(filename, newFilePath);
    if ( access(newFilePath,F_OK) != -1 ) pFile = fopen(newFilePath, "r");
    else  cout << "No golden file(s) exist... Or path is wrong ...." << newFilePath << endl; 

    int num_words = 32768*20;  // 655360 
    UnsignedM1D expected_data(num_words);
    UnsignedM expected_word_count(num_words);
    UnsignedM1D captureData;

    UTL::PinML dsp_pins("PG_Y_P02_DSP");
    StringS cap_ref ("CREF02");
    DIGITAL.DefineParallelCapture(dsp_pins, cap_ref, num_words);
    DIGITAL.StartCapture(cap_ref);

    StringS DlogComment(ActiveBurst);
    TMResultM resultM = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
    if ( datalog_all )
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, DlogComment, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);
    if (RunTime.BreakpointActive("AfterBurst02")) RunTime.Breakpoint("AfterBurst02", "AfterBurst02 PatCapPorts02");

    // Setup stuff for DSP-Capture
    unsigned int valued = 0;
    // Load golden data from file.
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        UTL::SITE site_no = *siteItr;
        for (int ii=0; ii<expected_data.GetSize(); ++ii) {
            //expected_data[site_no][ii] = captureData[site_no][ii];  // max 0xfffff  = 20 bits
            //fprintf(pFile, "%d,\n",captureData[site_no][ii]);
            fscanf(pFile,"%d,", &valued); 
            expected_data[site_no][ii] = valued;  // max 0xfffff  = 20 bits
        }
        rewind(pFile);
    }
    fclose(pFile);

    // Check DSP capture results
    TMResultM capture_result = CheckCaptureData (cap_ref, expected_word_count, expected_data);
    CHECK(capture_result == TM_PASS);

    int max_port_number = ( combine_ports )?1:2;
    Search walk_periods;
    Axis axis_tper = Axis::Find("Axis_per");
    walk_periods.SetAxis(axis_tper);
    int num_steps = walk_periods.GetNumberOfSteps();
    // Sweep Strobe
    Search sweep_strobes;
    Axis axis_tstb = Axis::Find("Axis_tcmp1");
    sweep_strobes.SetAxis(axis_tstb);
    int num_stb_steps = sweep_strobes.GetNumberOfSteps();
    // Sweep Drive
    Search sweep_drives;
    Axis axis_tdrv = Axis::Find("Axis_tdrv1");
    sweep_drives.SetAxis(axis_tdrv);
    int num_drv_steps = sweep_drives.GetNumberOfSteps();
    SiteIter site_iter = ActiveSites.Begin();
    SITE first_active_site = *site_iter;

    char buff1[1024];
    char buff2[1024];
    const char* stb = "strobe";
    const char* drv = "drive";
    const char* dcs = "data capture";
    const char* fcs = "period walk";
    int start_step = 0;
    int stop_step = num_steps;
    // stb
    int start_stb_step = 0;
    int stop_stb_step = num_stb_steps;
    // drv
    int start_drv_step = 0;
    int stop_drv_step = num_drv_steps;


    if (period_walk_start_step != -1)
        if ((period_walk_start_step >= start_step) && (period_walk_start_step <= stop_step))
            start_step = period_walk_start_step;
        else
            CHECK(false);
    if (period_walk_stop_step != -1)
        if ((period_walk_stop_step >= start_step) && (period_walk_stop_step <= stop_step))
            stop_step = period_walk_stop_step;
        else
            CHECK(false);
    if (strobe_marker_start_step != -1)
        if ((strobe_marker_start_step >= start_stb_step) && (strobe_marker_start_step <= stop_stb_step))
            start_stb_step = strobe_marker_start_step;
        else
            CHECK(false);
    if (strobe_marker_stop_step != -1)
        if ((strobe_marker_stop_step >= start_stb_step) && (strobe_marker_stop_step <= stop_stb_step))
            stop_stb_step = strobe_marker_stop_step;
        else
            CHECK(false);
    if (drive_marker_start_step != -1)
        if ((drive_marker_start_step >= start_drv_step) && (drive_marker_start_step <= stop_drv_step))
            start_drv_step = drive_marker_start_step;
        else
            CHECK(false);
    if (drive_marker_stop_step != -1)
        if ((drive_marker_stop_step >= start_drv_step) && (drive_marker_stop_step <= stop_drv_step))
            stop_drv_step = drive_marker_stop_step;
        else
            CHECK(false);

    UnsignedM2D stbArray(stop_step+1, stop_stb_step+1);   // frequency step , strobe step
    UnsignedM2D drvArray(stop_step+1, stop_drv_step+1);   // frequency step , drive step
    UnsignedM2D stbArray1(stop_step+1, stop_stb_step+1);   // frequency step , strobe step
    UnsignedM2D drvArray1(stop_step+1, stop_drv_step+1);   // frequency step , drive step

    for (int ii=start_step; ii<=stop_step; ++ii) {   
        SearchErrorsS execute_result = walk_periods.ExecuteStep(ii);
        CHECK(execute_result == SEARCH_NO_ERRORS);
        // Display current period/frequency setting
        FloatM tper_floatM = axis_tper.GetValue(ii);
        double tper_value = double(tper_floatM[first_active_site]);
        
        if (RunTime.BreakpointActive("BfBaseFunc02")) RunTime.Breakpoint("BfBaseFunc02", "BfBaseFunc02");
        TMResultM rslt_mfrequency = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
        smasherDlog( buff1, buff2, axis_tdrv, "02", "base_func", drv, num_steps, ii, tper_value, start_stb_step, stop_stb_step);
        CHECK(rslt_mfrequency == TM_PASS);
        if ((rslt_mfrequency != TM_PASS) && (datalog_all))
            DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), rslt_mfrequency, DlogComment, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        if (RunTime.BreakpointActive("AfBaseFunc02")) RunTime.Breakpoint("AfBaseFunc02", "AfBaseFunc02");

        if ( enable_strobe_sweep_02 ) {
            // strobe sweep - tcmp1
            smasherDlog( buff1, buff2, axis_tstb, "02", fcs, stb, num_steps, ii, tper_value, start_stb_step, stop_stb_step);
            for(int p=0; p<max_port_number; p++) {  // Port
                StringS axis_strobe_string = "Axis_tcmp1";
                if ( !combine_ports ) {
                    if ( enable_ports_mask ) {
                        DIGITAL.SetCompareMode("AllPins", DIGITAL_CMP_MODE_MASK);   // Mask All
                        if ( p == 0 ) 
                            DIGITAL.SetCompareMode("PG_X_Port0_Data+P0CP", DIGITAL_CMP_MODE_PATTERN);   // Mask 2-3
                        else 
                            DIGITAL.SetCompareMode("PG_X_Port2_Data+P2CP", DIGITAL_CMP_MODE_PATTERN);   // Mask 0-1
                    }
                    else {
                        axis_strobe_string = (p==0)?"Axis_tcmp01":"Axis_tcmp23";
                    }
                }
                axis_tstb = Axis::Find(axis_strobe_string);
                sweep_strobes.SetAxis(axis_tstb);

                for (int jj=start_stb_step; jj<=stop_stb_step; ++jj) {   
                    SearchErrorsS execute_result = sweep_strobes.ExecuteStep(jj);
                    CHECK(execute_result == SEARCH_NO_ERRORS);

                    // Initialize the FW serdes link
                    bool firmware_status = CheckSerdes(RunTime.GetActivePatternSetup().GetPatternPins(), true, 20);
                    CHECK(firmware_status == true);

                    if (RunTime.BreakpointActive("BfStbSweep02"))   RunTime.Breakpoint("BfStbSweep02", "BfStbSweep02");
                    TMResultM burst_result = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
                    if ((burst_result != TM_PASS)  && (datalog_all)) {
                        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), burst_result, DlogComment, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
                    }            
                    testlogAnd50test(burst_result, ii, jj, (p==0)?stbArray:stbArray1, p, stop_stb_step);

                    // Check FW serdes status after pattern burst
                    firmware_status = CheckSerdes(RunTime.GetActivePatternSetup().GetPatternPins(), false, 21);
                    CHECK (firmware_status == true);

                    // Breakpoint handling
                    if (RunTime.BreakpointActive("AfStbSweep02"))   RunTime.Breakpoint("AfStbSweep02", "AfStbSweep02");

                } // strobe
                sweep_strobes.Restore(false);
                if ( (enable_ports_mask) && (!combine_ports) ) DIGITAL.SetCompareMode("AllPins", DIGITAL_CMP_MODE_PATTERN);   // Enable All
                TMResultM eye_width_status = TM_PASS;
                TMResultM strobe_status = PostProcessPlot(eye_width_status, stbArray, stbArray1, p, axis_tper, "Stb", "02", ii, ii, start_stb_step, stop_stb_step);       
                CHECK(eye_width_status == TM_PASS );
                CHECK(strobe_status == TM_PASS );
            } // Ports
        } // strobe

        if ( enable_drive_sweep_02 ) {
            // drive sweep - tdrv1
            smasherDlog( buff1, buff2, axis_tdrv, "02", fcs, drv, num_steps, ii, tper_value, start_drv_step, stop_drv_step);
            for(int p=0; p<max_port_number; p++) {  // Port
                // Initialize each ports' compare ports
                StringS axis_drive_string = "Axis_tdrv1";
                if ( !combine_ports ) {
                    if ( enable_ports_mask ) {
                        DIGITAL.SetCompareMode("AllPins", DIGITAL_CMP_MODE_MASK);   // Mask All
                        if ( p == 0 ) 
                            DIGITAL.SetCompareMode("PG_X_Port0_Data+P0CP", DIGITAL_CMP_MODE_PATTERN);   // Mask 2-3
                        else 
                            DIGITAL.SetCompareMode("PG_X_Port2_Data+P2CP", DIGITAL_CMP_MODE_PATTERN);   // Mask 0-1
                    }
                    else {
                        switch (p) { 
                            case 1:
                                axis_tstb = Axis::Find("Axis_tcmp23");
                                sweep_strobes.SetAxis(axis_tstb);
                                axis_drive_string = "Axis_tdrv23";
                                break;
                            default: 
                                axis_tstb = Axis::Find("Axis_tcmp01");
                                sweep_strobes.SetAxis(axis_tstb);
                                axis_drive_string = "Axis_tdrv01";
                        }
                    }
                }
                axis_tdrv = Axis::Find(axis_drive_string);
                sweep_drives.SetAxis(axis_tdrv);

                for (int jj=stop_drv_step; jj>=start_drv_step; --jj) {   
                    SearchErrorsS execute_result = sweep_drives.ExecuteStep(jj);
                    CHECK(execute_result == SEARCH_NO_ERRORS);
                    FloatM tdrv_floatM = axis_tdrv.GetValue(jj);
                    double tdrv_value = double(tdrv_floatM[first_active_site]);

                    // Strobe should be end of drv location
                    sweep_strobes.ExecuteStep(num_drv_steps);

                    // Initialize the FW serdes link
                    bool firmware_status = CheckSerdes(RunTime.GetActivePatternSetup().GetPatternPins(), true, 20);
                    CHECK(firmware_status == true);

                    if (RunTime.BreakpointActive("BfDrvSweep02"))   RunTime.Breakpoint("BfDrvSweep02", "BfDrvSweep02");
                    TMResultM burst_result = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
                    if ((burst_result != TM_PASS)  && (datalog_all)) {
                        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), burst_result, DlogComment, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
                    }

                    testlogAnd50test(burst_result, ii, jj, (p==0)?drvArray:drvArray1, p, stop_drv_step);

                    // Check FW serdes status after pattern burst
                    firmware_status = CheckSerdes(RunTime.GetActivePatternSetup().GetPatternPins(), false, 21);
                    CHECK (firmware_status == true);

                    // Breakpoint handling
                    if (RunTime.BreakpointActive("AfDrvSweep02"))   RunTime.Breakpoint("AfDrvSweep02", "AfDrvSweep02");
                } // drive
                sweep_strobes.Restore(false);
                sweep_drives.Restore(false);
                if ( (enable_ports_mask) && (!combine_ports) ) DIGITAL.SetCompareMode("AllPins", DIGITAL_CMP_MODE_PATTERN);   // Enable All
                TMResultM eye_width_status = TM_PASS;
                TMResultM drive_status = PostProcessPlot(eye_width_status, drvArray, drvArray1, p, axis_tper, "Drv", "02", ii, ii, start_drv_step, stop_drv_step);       
                CHECK(eye_width_status == TM_PASS);
                CHECK(drive_status == TM_PASS);
            } // Ports
        } // drive


        if ( enable_data_capture_sweep_02 ) {
            // Data Capture
            smasherDlog( buff1, buff2, axis_tdrv, "02", dcs, drv, num_steps, ii, tper_value, start_stb_step, stop_stb_step);

            // Initialize the FW serdes link
            bool firmware_status = CheckSerdes(RunTime.GetActivePatternSetup().GetPatternPins(), true, 10);
            CHECK(firmware_status == true);
        
            if (ii == start_step) {
                    firmware_status = CheckData (RunTime.GetActivePatternSetup().GetPatternPins(), 02);
                    CHECK(firmware_status == true);
            }

            if (RunTime.BreakpointActive("BfDCapture02"))   RunTime.Breakpoint("BfDCapture02", "BfDCapture02");
            DIGITAL.StartCapture (cap_ref);
            TMResultM burst_result = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
            if ((burst_result != TM_PASS)  && (datalog_all)) {
                    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), burst_result, DlogComment, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
            }
            CHECK(burst_result == TM_PASS);

            // Check FW serdes status after pattern burst
            firmware_status = CheckSerdes(RunTime.GetActivePatternSetup().GetPatternPins(), false, 11);
            CHECK(firmware_status == true);

            // Check FW snoopers
            if (ii != start_step) {
                    firmware_status = CheckData (RunTime.GetActivePatternSetup().GetPatternPins(), 0);
                    CHECK(firmware_status == true);
            }

            // Check DSP capture results
            TMResultM capture_result = CheckCaptureData (cap_ref, expected_word_count, expected_data);
            CHECK(capture_result == TM_PASS);

            // Check FW serdes status after reading data capture
            firmware_status = CheckSerdes(RunTime.GetActivePatternSetup().GetPatternPins(), false, 12);
            CHECK(firmware_status == true);

            // Breakpoint handling
            if (RunTime.BreakpointActive("AfDCapture02"))   RunTime.Breakpoint("AfDCapture02", "AfDCapture02");
        }
    } // freq

    DIGITAL.ClearAllCaptures();
    walk_periods.Restore(false);
    
    TMResultM eye_width_status;
    if ( enable_strobe_sweep_02 ) {
        //stb
        cout << endl << endl << "  Timing smasher Ports 13 - 02  Comparator Marker Shmoo Summary ---------------" << endl;
        TMResultM strobe_status = PostProcessPlot(eye_width_status, stbArray, stbArray1, max_port_number, axis_tper, "Stb", "02", start_step, stop_step, start_stb_step, stop_stb_step);
    }
    if ( enable_drive_sweep_02 ) {
        // drv
        cout << endl << endl << "  Timing smasher Ports 13 - 02  Driver Marker Shmoo Summary ---------------" << endl;
        TMResultM drive_status = PostProcessPlot(eye_width_status, drvArray, drvArray1, max_port_number, axis_tper, "Drv", "02", start_step, stop_step, start_drv_step, stop_drv_step);
    }
}

//----------------------------------------------------------------------------

TEST(LongPattern_63320Mb_02_13)
{
    cout << "------------------------------------------------------" << endl;
    cout << "  Timing smasher Long Pattern at 65,536Mb Ports 02-13 " << endl;
    cout << "------------------------------------------------------" << endl;

    OpVar op_var = OpVar::Find("En_LongPattern_65536Mb_Ports_02_13");
    CHECK (op_var.Valid());
    if (op_var.Valid()) {
        const Expression expr = op_var.GetContent();
        if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == false)) {
            cout << " ** En_LongPattern_63320Mb_Ports_02_13 is bypassed **" << endl;
            return;
        }
        else {
            cout << "Start of timing smasher Long Pattern 65,536Mb Port 02-13" << endl;
        }
    }

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setupObjects("SubFlow_OnStart_0_0__0", "MaskTiming", "MaskLevels", "Levels0", "SetupCapPorts13");
    CHECK(setupObjects.Valid());

    DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);
    DIGITAL.SetTimeout(100);

    CallbackFunction CB(ExecBurst);
    ActiveBurst = "PatCapPorts13";

    Search walk_periods;
    Axis axis_tper = Axis::Find("Axis_per");
    walk_periods.SetAxis(axis_tper);
    int num_steps = walk_periods.GetNumberOfSteps();
    SiteIter site_iter = ActiveSites.Begin();
    SITE first_active_site = *site_iter;

    char buff1[1024];
    char buff2[1024];

    FloatM tper_floatM = axis_tper.GetValue(0);
    double tper_value = double(tper_floatM[first_active_site]);
    StringS DlogComment(ActiveBurst);
    sprintf (buff2, "  Normal Pattern on ports 02-13, period value: %fns, frequency: %fMHz", tper_value * 1e9, 1e-6 / tper_value );
    DLOG.Text (buff2);
    TMResultM resultM = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, DlogComment, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);
    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", "Executing PatCapPorts13");
    StringS PatternLabel = "PatCapPorts13.Start_FC";
    UnsignedM Counts(2000000);   // 4096(vectors)*8(data ratio)=32768(Cycles)
                                 // 32768(Cycles)*20(loop count)=655360(Cycles) Normal pattern length
                                 // 32768(Cycles)*2000000(loop count) = 65,536,000,000(Cycles).  long pattern cycle count
                                 // 65,536,000,000(Cycles) * 0.947266ns(Period) = 62.080024576 sec.
    DIGITAL.ModifyLoopCounter( PatternLabel, Counts);

    SearchErrorsS execute_result = walk_periods.ExecuteStep(long_pattern_frequency_index);
    CHECK(execute_result == SEARCH_NO_ERRORS);

    // Display current period/frequency setting
    tper_floatM = axis_tper.GetValue(long_pattern_frequency_index);
    tper_value = double(tper_floatM[first_active_site]);
    snprintf (buff1, sizeof(buff1), "%d:%d", long_pattern_frequency_index, num_steps);
    snprintf (buff2, sizeof(buff2), "  Long Pattern on ports 02-13, step: %7s, period value: %fns, frequency: %fMHz", buff1, tper_value * 1e9, 1e-6 / tper_value );
    DLOG.Text (buff2);

    DlogComment += " AfterLoopModify";
    TMResultM burst_result = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), burst_result, DlogComment, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(burst_result == TM_PASS);
    if (RunTime.BreakpointActive("LongPattern13")) RunTime.Breakpoint("LongPattern13", ActiveBurst);

    DIGITAL.ModifyLoopCounter( PatternLabel, 20);
    walk_periods.Restore(false);
}

TEST(LongPattern_623320Mb_13_02)
{
    cout << "------------------------------------------------------" << endl;
    cout << "  Timing smasher Long Pattern at 65,536Mb Ports 13-02 " << endl;
    cout << "------------------------------------------------------" << endl;

    OpVar op_var = OpVar::Find("En_LongPattern_65536Mb_Ports_13_02");
    CHECK (op_var.Valid());
    if (op_var.Valid()) {
        const Expression expr = op_var.GetContent();
        if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == false)) {
            cout << " ** En_LongPattern_63320Mb_Ports_13_02 is bypassed **" << endl;
            return;
        }
        else {
            cout << "Start of timing smasher Long Pattern 65,536Mb Port 13-02" << endl;
        }
    }

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setupObjects("SubFlow_OnStart_0_0__0", "MaskTiming", "MaskLevels", "Levels0", "SetupCapPorts02");
    CHECK(setupObjects.Valid());

    DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);
    DIGITAL.SetTimeout(100);

    CallbackFunction CB(ExecBurst);
    ActiveBurst = "PatCapPorts02";

    Search walk_periods;
    Axis axis_tper = Axis::Find("Axis_per");
    walk_periods.SetAxis(axis_tper);
    int num_steps = walk_periods.GetNumberOfSteps();
    SiteIter site_iter = ActiveSites.Begin();
    SITE first_active_site = *site_iter;

    char buff1[1024];
    char buff2[1024];

    FloatM tper_floatM = axis_tper.GetValue(0);
    double tper_value = double(tper_floatM[first_active_site]);
    StringS DlogComment(ActiveBurst);
    sprintf (buff2, "  Normal Pattern on ports 13-02, period value: %fns, frequency: %fMHz", tper_value * 1e9, 1e-6 / tper_value );
    DLOG.Text (buff2);
    TMResultM resultM = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, DlogComment, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);

    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", "Executing PatCapPorts02");
    StringS PatternLabel = "PatCapPorts02.Start_FC";
    UnsignedM Counts(2000000);   // 4096(vectors)*8(data ratio)=32768(Cycles)
                                 // 32768(Cycles)*20(loop count)=655360(Cycles) Normal pattern length
                                 // 32768(Cycles)*2000000(loop count) = 65,536,000,000(Cycles).  long pattern cycle count
                                 // 65,536,000,000(Cycles) * 0.947266ns(Period) = 62.080024576 sec.
    DIGITAL.ModifyLoopCounter( PatternLabel, Counts);

    SearchErrorsS execute_result = walk_periods.ExecuteStep(long_pattern_frequency_index);
    CHECK(execute_result == SEARCH_NO_ERRORS);

    // Display current period/frequency setting
    tper_floatM = axis_tper.GetValue(long_pattern_frequency_index);
    tper_value = double(tper_floatM[first_active_site]);
    snprintf (buff1, sizeof(buff1), "%d:%d", long_pattern_frequency_index, num_steps);
    snprintf (buff2, sizeof(buff2), "  Long Pattern on ports 13-02, step: %7s, period value: %fns, frequency: %fMHz", buff1, tper_value * 1e9, 1e-6 / tper_value );
    DLOG.Text (buff2);

    TMResultM burst_result = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), burst_result, DlogComment, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(burst_result == TM_PASS);
    if (RunTime.BreakpointActive("LongPattern02")) RunTime.Breakpoint("LongPattern02", ActiveBurst);

    DIGITAL.ModifyLoopCounter( PatternLabel, 20);
    walk_periods.Restore(false);
}

//----------------------------------------------------------------------------


