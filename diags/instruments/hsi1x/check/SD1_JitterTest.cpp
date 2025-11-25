//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2017 by Xcerra, Milpitas, California.                               //
//                                                                                  //
//    Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                                                                                  //
//    Xcerra reserves all rights, title and interest with respect to copying,       //
//    modification or the distribution of such software programs and associated     //
//    documentation.                                                                //
//                                                                                  //
//////////////////////////////////////////////////////////////////////////////////////
//
// Module: SD1_JitterTest.cpp
// Created: August 23, 2017
// Description:
//              Implementation of SD1 jitter validation
//
//////////////////////////////////////////////////////////////////////////////////////

#include <iomanip>
#include "SD1_JitterTest.h"
#include "SD1_Check_TestID_Registry.h"
#include "UDSDiagSupport.h"

#include "genericDlog.h"                             // for GenericDlog

#include "testerbus/manager/ThreadInfo.h"            // for getHWContext()
#include "core/testerbus/resource/RsrcItemIter.h"
#include "dev/PinGroupFilter.h"



#include "config/phx_hsi1x/SV3D_RegDefinition.h"

#include "cosmlib/numeric/EngValue.h"
#include "support_lib/helios_sv3/helios.h"
#include "support_lib/hsix/resource_converter/sv3dResourceConverter.h"


#include "../common/SD1_DiagUtil.h"

using namespace	LTXC;
using namespace DCV;
using namespace	LTXC::Core;
using Helios::SV3DResourceConverter;

#define USING_PRBS                      0
#define HI_RESOL_ENABLE                 1
#define NOT_ZERO_ENABLE                 0
#define DISPLAY_EYE_CHK_IN_HI_RESOL     1
#define DISPLAY_EYE_WIDTH_IN_FAC_MODE   1
#define POINT_C_D_CHECK                 0

#define EYE_MEAS_DBG                    0
#define CONTINUE_POINTS_OF_EYE_LEFT     10

#include "libdiags/phx_DcvUtil/phx_digitalUtils.h"      // for MainStreet access.

#include "config/infrastructures/PhxInfrastruc/loadboard/LoadBoardHandler.h"

#include <iostream>
#include "instrument_generic/i2c/I2cGpio.h"             // for GPIO device (supports PCA9501 GPIO section).

namespace
{
    int     _verbose(0);
    int     v_count(0);
    bool    displayEye(false);
    bool    is_sim(false);
    bool    cdrtest(false);

    double eye_diff_expect_value[4] = { 0.0, 0.0, 0.0, 0.0};
    double eye_diff_lo_limit[4]     = { 0.0, 0.0, 0.0, 0.0};
    double eye_diff_hi_limit[4]     = { 0.0, 0.0, 0.0, 0.0};

    // 400Mbps 00 00 00
    // 4.0Gbps 00 04 00
    // 8.0Gbps F1 1F 0F
    double emphasis_800mv_pre[4]    = { 0.0,    0.0,   -1.0,   0.0 };
    double emphasis_800mv_post1[4]  = { 0.0,   -0.125, -1.0,   0.0 };
    double emphasis_800mv_post2[4]  = { 0.0,    0.0,    0.95,  0.0 };

    int map00_count = 24;
    int map01_count = 4;
    int map02_count = 4;
    int tx0_map0[]  = {1,  2,  3,  6, 7, 8, 9, 10, 11, 12, 14, 15, 17, 18, 20, 21, 23, 24, 25, 26, 27, 28, 29, 31};
    int rx0_map0[]  = {1,  2,  3,  6, 7, 8, 9, 10, 11, 12, 14, 15, 17, 18, 20, 21, 23, 24, 25, 26, 27, 28, 29, 31};
    int tx0_map1[]  = {4, 13, 19, 30};
    int rx0_map1[]  = {6, 11, 23, 27};
    int tx0_map2[]  = {5, 16, 22, 32};
    int rx0_map2[]  = {6, 11, 23, 27};

    int tx_map0[32];
    int rx_map0[32];
    int tx_map1[32];
    int rx_map1[32];
    int tx_map2[32];
    int rx_map2[32];
    int map0_count = 0;
    int map1_count = 0;
    int map2_count = 0;

    //**************************************************************
    // The limits for Eye Opening Vrf
    //**************************************************************
    double eye_phs_vrf_expect[4] = { 2250.0e-12, 200.0e-12,  87.5e-12, 48.0e-12};
    double eye_phs_vrf_hi_lim[4] = { 2500.0e-12, 250.0e-12, 125.0e-12, 80.0e-12};
    double eye_phs_vrf_lo_lim[4] = { 2000.0e-12, 150.0e-12,  55.0e-12, 40.0e-12};

    typedef Cosmos::ManagedObjectVector<Core::HwRegisterStatus> BusyFlagTable; 

    int hi_freq     = SD1DcvUtil::hi_freq;

    int start_index = 0;
    int end_index   = hi_freq;

    int freq(-1);

    double jfrequency[4] = {1000000.0, 1000000.0, 1000000.0, 1000000.0};
    double jamplitude[4] = {0.4, 0.4, 0.2, 0.2};
    double jamplitude_cdr[4] = {0.075, 0.1, 0.1, 0.2};

    struct freqInfo
    {
        std::string     freqName;
        double          freqVal; // unit in Mbps
    };

    struct freqInfo flist[4] =
    {
        { "400 Mbps",    400.0},
        { "4.0 Gbps",    4000.0},
        { "8.0 Gbps",   8000.0},
        { "12.8 Gbps", 12800.0}
    };

    UiScanControl scanControl;
    PhaseECountMap uiWalkResults;

    static Core::HwStatus::TagPtr getBusyTag(Core::Register &reg, unsigned int udly)
    {
        Core::HwStatus::TagPtr tag(reg.getTag(0)); // 20ms time-out for this level of delay.
        tag->append(Core::HwStatus::Event(reg.getStatusItem("SV3D_BUSY"), Core::HwStatus::IsClear), 20000);
        return tag;
    }

    // lanes must be pushed into hwc by a caller
    static void progReg(Core::HWContext &hwc, unsigned int rAddr, int rVal)
    {
        Core::Register &reg(hwc.getRegister()); 
        for(Core::SegmentRsrcIter segLaneItr(hwc.getResource()); !segLaneItr.atEnd(); ++segLaneItr)
        {
            reg.setResource(*segLaneItr);
            reg.write(rAddr, rVal);
            hwc.usDelay() |= getBusyTag(reg, 0).get();
        }
    }

    static int searchRxChannel(int rx_chan, int relay_state)
    {
        int *tx_p    = 0;
        int *rx_p    = 0;
        int  count   = 0;
        int  tx_chan = -1;

        if (relay_state == 0)
        {
            tx_p  = tx_map0; 
            rx_p  = rx_map0;
            count = sizeof(tx_map0) / sizeof(int);
        }
        else if (relay_state == 1) 
        {
            tx_p  = tx_map1; 
            rx_p  = rx_map1;
            count = sizeof(tx_map1) / sizeof(int);
        }
        else if (relay_state == 2) 
        {
            tx_p  = tx_map2; 
            rx_p  = rx_map2;
            count = sizeof(tx_map2) / sizeof(int);
        }

        for (int n = 0; n < count; n++)
        {
            if (*(rx_p + n) == rx_chan)
            {
                tx_chan = *(tx_p + n);
                break;
            }
        }
        return(tx_chan);
    }

#ifdef UNUSED_CODE
    static void calcPhaseWalk(Core::HWContext &hwc, UiScanControl &sCtrl, int freq_select, int relay_state)
    {
        Core::Register &reg(hwc.getRegister()); 
        reg.setResource(hwc.getResource().getFirstResourceItem());
        sCtrl.dataRate = 1000000.0 * flist[freq_select].freqVal;
        int minStep = 512;
        if (!is_sim)
        {
            minStep = reg.read(HELIOS::SV3D::RX_PHS_STEP);
        }

#       if (!HI_RESOL_ENABLE)
		if (minStep < 500) minStep = 512;
#       else
        minStep = 256;
#       endif

		sCtrl.uiSize = 1.0 / sCtrl.dataRate;

        // Original code set scan limit to sCtrl.uiSize * 1.9.
		int scanLim((int)((sCtrl.uiSize * 1.5) / 1e-15));

        // int dstep = (int)((sCtrl.uiSize / 21.0) / 1e-15);
        int dstep = (int)((sCtrl.uiSize / 84.0) / 1e-15);

        int xstep(minStep);
		while (xstep < dstep) xstep += minStep;
        if (_verbose) printf("Debug: calcPhaseWalk called, minStep=%d dstep=%d xstep=%d\n", minStep, dstep, xstep);
		int endVal(0);
		while (endVal < scanLim) endVal += xstep;
        if (_verbose) printf("Debug: calcPhaseWalk called, xstep=%d scanLim=%d endVal=%d\n", xstep, scanLim, endVal);
		int npoints(((endVal / xstep) *2) +1);

        sCtrl.posPhs  =  endVal;
        sCtrl.negPhs  = -endVal;
        sCtrl.phsStep =   xstep;

        if (_verbose) printf("Debug: calcPhaseWalk called, npoints=(endVal/xstep)*2+1=%d\n", npoints);
        if (relay_state == 0)
        {
            std::cout<<std::endl
                     <<" DataRate="<<Cosmos::RealValue(sCtrl.dataRate, "bps")
                     <<",  UiSize="<<Cosmos::SecondsValue(sCtrl.uiSize)
                     <<",  MinStep="<<Cosmos::SecondsValue(minStep*1e-15)
                     <<",  StepSize= "<<Cosmos::SecondsValue(sCtrl.phsStep*1e-15)
                     <<",  numPoints="<<npoints
                     <<std::endl;
        }
        if (_verbose) printf("Debug: calcPhaseWalk called, start=%d end=%d step=%d\n", -endVal, endVal, xstep);
    }
#endif // UNUSED_CODE
  static void getEyeWidth(const Core::Resource measPinRsrc,  double eye_width[], int phsPoint,
              int levelPoint, int freq_select, int relay_state, UnsignedM2D  eyeData, PinML rxpins )
    {

	if (displayEye)
	{
		int pin = 0;
        	for(Core::RsrcItemIter rItr(measPinRsrc); !rItr.atEnd(); ++rItr)   // channel loops
        	{	
				int     chan_id     = rItr->getInstrRelativeId();

				printf("(%s : TX%d/RX%d)", flist[freq_select].freqName.c_str(),
					searchRxChannel(chan_id - 32 + 1, relay_state), chan_id - 32 + 1);

				int index = 0;
				printf("\n");
				for (int v = 0; v < levelPoint; v++)
				{
					printf("%5dmV |", (scanControl.eyeStep * (levelPoint - v) + scanControl.negEye - scanControl.eyeStep) / 1000); 

					for (int t = 0; t < phsPoint; t++)
					{
						unsigned int const eyeVal(eyeData[SITE_1][pin][index]);
#                       if EYE_MEAS_DBG
						std::cout << "1. begin"
								<< ": PinDataSize=" << eyeData.GetSize(2)
								<< ", pin=" << pin
								<< ", MeasDataSize=" << eyeData.GetSize(1)
								<< ", phsPoint=" << phsPoint
								<< ", levelPoint=" << levelPoint
								<< ", v=" << v
								<< ", t=" << t
								<< ", index=" << index
								<< ", eyeVal=" << eyeVal
								<< std::endl;
#                       endif
						if      (eyeVal ==  0) printf("*");
						else if (eyeVal <= 20) printf(".");	
						else if (eyeVal <= 80) printf("#");	
						else		  			    printf(" ");
						index++;
#                       if EYE_MEAS_DBG
						std::cout << "1. end" << std::endl;
#                       endif
					}
					printf("\n");
					if (v == (levelPoint - 1))
					{
						printf("        +");
						for (int t = 0; t < phsPoint; t++)
						{
                            if ((t == 0) || (t %10))
							printf("-");
                            else
                                printf("+");
						}
						printf("\n");
					}
				}
				printf("\n\n\n\n");
				pin++;
			}
		}

        Cosmos::CpuTickTime tv5;
        SERDES.SetVod   (rxpins, 0.00);    // VThresh = 0.0V
        

	int pindex = 0;
        for(Core::RsrcItemIter rItr(measPinRsrc); !rItr.atEnd(); ++rItr)   // channel loops
        {
	        int     slot_id     = rItr->getSlotId();
		int     chan_id     = rItr->getInstrRelativeId();

		int search    = 0;
		int eye_start = -1; 
		int eye_end   = -1;
		bool valid    = true;

		// Find proper searching starting point
		for (int t = search; t < phsPoint; t++)
		{
			valid = true;
			for (int v = 0; v < levelPoint; v++)
			{
                                int const dataIdx(phsPoint * v + t);
                                unsigned int eyeVal(eyeData[SITE_1][pindex][dataIdx]);
#                   if EYE_MEAS_DBG
                                std::cout << "2. begin"
                                    << ": PinDataSize=" << eyeData.GetSize(2)
                                    << ", pindex=" << pindex
                                    << ", MeasDataSize=" << eyeData.GetSize(1)
                                    << ", phsPoint=" << phsPoint
                                    << ", levelPoint=" << levelPoint
                                    << ", search=" << search
                                    << ", v=" << v
                                    << ", t=" << t
                                    << ", (phsPoint * v + t)=" << dataIdx
                                    << ", eyeVal=" << eyeVal
                                    << std::endl;
#                   endif
				if (valid && (eyeVal == 0))
				{
					valid = false;
					break;
				}
#                   if EYE_MEAS_DBG
                                std::cout << "2. end" << std::endl;
#                   endif
			}
			if (valid)
			{
				search = t + 1;
				break;
			}
		}

            if ((!valid) || (search >= phsPoint))
		{
			if (!is_sim)
                    GenericDlog::DLogFailMessage(slot_id, searchRxChannel(chan_id - 32 + 1, relay_state),
                                    0,"There is no eye found.","");
                pindex++;
			continue;
		}

		// Search for the eye start point
		for (int t = search; t < phsPoint; t++)
		{
			valid = false;
			for (int v = 0; v < levelPoint; v++)
			{
                                int const dataIdx(phsPoint * v + t);
                                unsigned int const eyeVal(eyeData[SITE_1][pindex][dataIdx]);
#                   if EYE_MEAS_DBG
                                std::cout << "3. begin"
                                    << ": PinDataSize=" << eyeData.GetSize(2)
                                    << ", pindex=" << pindex
                                    << ", MeasDataSize=" << eyeData.GetSize(1)
                                    << ", phsPoint=" << phsPoint
                                    << ", levelPoint=" << levelPoint
                                    << ", search=" << search
                                    << ", v=" << v
                                    << ", t=" << t
                                    << ", (phsPoint * v + t)=" << dataIdx
                                    << ", eyeVal=" << eyeVal
                                    << std::endl;
#                   endif
				if (eyeVal == 0)
				{
#                       if EYE_MEAS_DBG
                                        int const dataIdx1(phsPoint * v + (t + 1));
                                        int const dataIdx2(phsPoint * v + (t + 2));
                                        int const dataIdx3(phsPoint * v + (t + 3));
                                        int const dataIdx4(phsPoint * v + (t + 4));

                                        std::cout << "3.1. begin:"
                                            << ": PinDataSize=" << eyeData.GetSize(2)
                                            << ", pindex=" << pindex
                                            << ", MeasDataSize=" << eyeData.GetSize(1)
                                            << ", v=" << v
                                            << ", t=" << t
                                            << ", (phsPoint * v + (t + 1))=" << dataIdx1
                                            << ", (phsPoint * v + (t + 2))=" << dataIdx2
                                            << ", (phsPoint * v + (t + 3))=" << dataIdx3
                                            << ", (phsPoint * v + (t + 4))=" << dataIdx4;
                                        if (dataIdx1 < eyeData.GetSize(1))
                                            std::cout << ", eyeVal1=" << eyeData[SITE_1][pindex][dataIdx1];
                                        if (dataIdx2 < eyeData.GetSize(1))
                                            std::cout << ", eyeVal2=" << eyeData[SITE_1][pindex][dataIdx2];
                                        if (dataIdx3 < eyeData.GetSize(1))
                                            std::cout << ", eyeVal3=" << eyeData[SITE_1][pindex][dataIdx3];
                                        if (dataIdx4 < eyeData.GetSize(1))
                                            std::cout << ", eyeVal4=" << eyeData[SITE_1][pindex][dataIdx4];
                                        std::cout << std::endl;
#                       endif

                        valid = true;
                        for (int mp = 1; mp < CONTINUE_POINTS_OF_EYE_LEFT; mp++)
                        {
                            int dataIdx = phsPoint * v + (t + mp);
                            if (dataIdx >= eyeData.GetSize(1) || eyeData[SITE_1][pindex][dataIdx] != 0)
                            {
                                valid = false;
                                break;
                            }
                        }
                        if (valid == true)
                        {
                            break;
                        }

#                       if EYE_MEAS_DBG
                        out << "3.1. end" << std::endl;
#                       endif
                    }
#                   if EYE_MEAS_DBG
                                std::cout << "3. end" << std::endl;
#                   endif
			}
			if (valid)
			{
				eye_start = t;
				search = t + 1;
				break;
			}
		}
		
            if (eye_start == -1)
		{
                if (!is_sim)
                    GenericDlog::DLogFailMessage(slot_id, searchRxChannel(chan_id - 32 + 1, relay_state),
                                                0,"There is no eye start found.","");

                pindex++;
			continue;
		}

		// Search for the eye end point
		for (int t = search; t < phsPoint; t++)
		{
			valid = false;
			for (int v = 0; v < levelPoint; v++)
			{
                               int const dataIdx(phsPoint * v + t);
                               unsigned int const eyeVal(eyeData[SITE_1][pindex][dataIdx]);
#                   if EYE_MEAS_DBG
                                std::cout << "4. begin"
                                    << ": PinDataSize=" << eyeData.GetSize(2)
                                    << ", pindex=" << pindex
                                    << ", MeasDataSize=" << eyeData.GetSize(1)
                                    << ", phsPoint=" << phsPoint
                                    << ", levelPoint=" << levelPoint
                                    << ", search=" << search
                                    << ", v=" << v
                                    << ", t=" << t
                                    << ", (phsPoint * v + t)=" << dataIdx
                                    << ", eyeVal=" << eyeVal
                                    << std::endl;
#                   endif
				if (eyeVal == 0)
				{
					valid = true;
					break;
				}
				else
				{
                                        int const dataIdx1(phsPoint * v + (t + 1));
                                        int const dataIdx2(phsPoint * v + (t + 2));
#                       if EYE_MEAS_DBG
                                        std::cout << "4.1. begin:"
                                            << ": PinDataSize=" << eyeData.GetSize(2)
                                            << ", pindex=" << pindex
                                            << ", MeasDataSize=" << eyeData.GetSize(1)
                                            << ", v=" << v
                                            << ", t=" << t
                                            << ", (phsPoint * v + (t + 1))=" << dataIdx1
                                            << ", (phsPoint * v + (t + 2))=" << dataIdx2;
                                        if (dataIdx1 < eyeData.GetSize(1))
                                            std::cout << ", eyeVal1=" << eyeData[SITE_1][pindex][dataIdx1];
                                        if (dataIdx2 < eyeData.GetSize(1))
                                            std::cout << ", eyeVal2=" << eyeData[SITE_1][pindex][dataIdx2];
                                        std::cout << std::endl;
#                       endif
					if ((dataIdx1 < eyeData.GetSize(1) && eyeData[SITE_1][pindex][dataIdx1] == 0) ||
					    (dataIdx2 < eyeData.GetSize(1) && eyeData[SITE_1][pindex][dataIdx2] == 0))
					{
						valid = true;
						break;
					}
#                       if EYE_MEAS_DBG
                                        std::cout << "4.1. end" << std::endl;
#                       endif
				}
#                   if EYE_MEAS_DBG
                                std::cout << "4. end" << std::endl;
#                   endif
			}
			if (!valid)
			{
				eye_end = t - 1;
				break;
			}
		}

		if (eye_end == -1)
		{
			eye_end = eye_start;
			if (!is_sim)
                    GenericDlog::DLogFailMessage(slot_id, searchRxChannel(chan_id - 32 + 1, relay_state),
                                                0,"There is no eye end found.","");
                pindex++;
                continue;
            }

        	eye_width[pindex] = (scanControl.phsStep * (eye_end - eye_start)) * 1.0e-15;

		pindex++;
	}
  }

};  // end of namespace

LTXC::DCVAPI::DiagStatus SD1_JitterTest::testJitterPerBoard(const utl_IPinML& iPins)
{
    bool    internalFbrd        = false;
    int     tmpInt              = 0;
    int     start_relay_state   = 0;
    int     end_relay_state     = 3;
    double  jit_ampl            = 0.0;
    double  jit_freq            = 0.0;

    is_sim      = LTXC::Core::TesterBusIf().isSimMode();

    bool isHsi1x = SD1DcvUtil::IsHSI1x(iPins);

    SD1DcvUtil::buildTestSlot(iPins);

    if (!DiagSupportLib::GetCharParameter("JITTER_FREQ", jit_freq))
    {
        jit_freq = 0.0;
    }
    if (!DiagSupportLib::GetCharParameter("JITTER_AMPL", jit_ampl))
    {
        jit_ampl = 0.0;
    }

    if (!DiagSupportLib::GetCharParameter("FreqSel", freq))
    {
        freq = -1;
    }

    bool    enableTool = true;
    DiagSupportLib::GetCharParameter("EnableTool", enableTool);
    if (freq == -1)
    {
        start_index = 0;
         if (cdrtest)
	    end_index   = 0; // CDR only tests 400M
         else
	    end_index   = 1;    // Jitter only tests 400M and 4G
    }
    else
    {
         if (cdrtest)
        {
            if (freq > SD1DcvUtil::hi_freq) freq = 0;
        }
        else
        {
            if (freq > 1) freq = 1;
        }
        start_index = freq;
        end_index   = freq;
    }

    DiagSupportLib::GetCharParameter("InternalFbrd", internalFbrd);
    if (internalFbrd == true)
    {
        end_relay_state = 1;
    }
    DiagSupportLib::GetCharParameter("DisplayEye", displayEye);
    if (DiagSupportLib::GetCharParameter("Verbose", tmpInt))
    {
        _verbose = tmpInt;
    }
    else
    {
        _verbose = 0;
    }

    // Check all needed finger boards
    if ((!internalFbrd)&&(!is_sim))
    {
        if (!SD1DcvUtil::FingerBoardCheck(iPins))
    {
        return DCVAPI::DIAGSTATUS_DONE;
    }
}

    //*************************************************************
    // Maps to handle 32x24 loopback
    //*************************************************************
    for (int n = 0; n < map00_count; n++)
    {
        tx_map0[n] = tx0_map0[n];
        rx_map0[n] = rx0_map0[n];
    }
    for (int n = 0; n < map01_count; n++)
    {
        tx_map1[n] = tx0_map1[n];
        rx_map1[n] = rx0_map1[n];
    }
    for (int n = 0; n < map02_count; n++)
    {
        tx_map2[n] = tx0_map2[n];
        rx_map2[n] = rx0_map2[n];
    }

    map0_count = map00_count;
    map1_count = map01_count;
    map2_count = map02_count;

    DiagSupportLib::GetTaskLimits("400MPHLIMITS",
        /* outputs  */ eye_phs_vrf_expect[0], eye_phs_vrf_lo_lim[0], eye_phs_vrf_hi_lim[0],
        /* defaults */ eye_phs_vrf_expect[0], eye_phs_vrf_lo_lim[0], eye_phs_vrf_hi_lim[0]);
    DiagSupportLib::GetTaskLimits("4GPHLIMITS",
        /* outputs  */ eye_phs_vrf_expect[1], eye_phs_vrf_lo_lim[1], eye_phs_vrf_hi_lim[1],
        /* defaults */ eye_phs_vrf_expect[1], eye_phs_vrf_lo_lim[1], eye_phs_vrf_hi_lim[1]);
    DiagSupportLib::GetTaskLimits("8GPHLIMITS",
        /* outputs  */ eye_phs_vrf_expect[2], eye_phs_vrf_lo_lim[2], eye_phs_vrf_hi_lim[2],
        /* defaults */ eye_phs_vrf_expect[2], eye_phs_vrf_lo_lim[2], eye_phs_vrf_hi_lim[2]);
    DiagSupportLib::GetTaskLimits("12P8GPHLIMITS",
        /* outputs  */ eye_phs_vrf_expect[3], eye_phs_vrf_lo_lim[3], eye_phs_vrf_hi_lim[3],
        /* defaults */ eye_phs_vrf_expect[3], eye_phs_vrf_lo_lim[3], eye_phs_vrf_hi_lim[3]);
    
	DiagSupportLib::GetTaskLimits("400MDIFFLIMITS",
		/* outputs  */ eye_diff_expect_value[0], eye_diff_lo_limit[0], eye_diff_hi_limit[0],
		/* defaults */ eye_diff_expect_value[0], eye_diff_lo_limit[0], eye_diff_hi_limit[0]);
	DiagSupportLib::GetTaskLimits("4GDIFFLIMITS",
		/* outputs  */ eye_diff_expect_value[1], eye_diff_lo_limit[1], eye_diff_hi_limit[1],
		/* defaults */ eye_diff_expect_value[1], eye_diff_lo_limit[1], eye_diff_hi_limit[1]);
	DiagSupportLib::GetTaskLimits("8GDIFFLIMITS",
		/* outputs  */ eye_diff_expect_value[2], eye_diff_lo_limit[2], eye_diff_hi_limit[2],
		/* defaults */ eye_diff_expect_value[2], eye_diff_lo_limit[2], eye_diff_hi_limit[2]);
	DiagSupportLib::GetTaskLimits("12P8GDIFFLIMITS",
		/* outputs  */ eye_diff_expect_value[3], eye_diff_lo_limit[3], eye_diff_hi_limit[3],
		/* defaults */ eye_diff_expect_value[3], eye_diff_lo_limit[3], eye_diff_hi_limit[3]);

    Core::HWContext &hwc = Core::TesterBusIf().getThreadInfo().getHWContext();
    Core::Register &reg(hwc.getRegister());  //Used for register access
    const SV3DResourceConverter allLanes(iPins.GetFilteredTesterBusResource());

    UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();
    Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
    Core::Resource allHsi1xRsrc(Helios::UTL_INSTR_NAME_HSI1x);
    allHsi1xRsrc &= rsrc;
    if (allHsi1xRsrc.any())
    dvrMgr->GetDriver("HSI1x")->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_POST_LOAD);
    Core::Resource allHsi2xRsrc(Helios::UTL_INSTR_NAME_HSI2x);
    allHsi2xRsrc &= rsrc;
    if (allHsi2xRsrc.any())
        dvrMgr->GetDriver("HSI2x")->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_POST_LOAD);

    //***************************************************************************
    // Loop on different frequencies
    //***************************************************************************
    for (int freq_select = start_index; freq_select <= end_index; freq_select++)
    {
        double  freq_val = 0.0;
        
        freq_val = flist[freq_select].freqVal;

        PinML txppins;
        PinML txnpins;
        PinML rxppins;
        PinML rxnpins;

   
        for (int relay_state = start_relay_state; relay_state < end_relay_state; relay_state++)
        {
        int map_count;
        switch (relay_state)
        {
            case 0:
                map_count = map0_count;
                break;
            case 1:
                map_count = map1_count;
                break;
            case 2:
                map_count = map2_count;
                break;
        }

        if (map_count == 0) 
        {
            continue;
        }

        switch (relay_state)
        {
            case 0:
                SD1DcvUtil::buildChannelGroups(iPins, freq_select, txppins, txnpins, rxppins, rxnpins, tx_map0, rx_map0, map_count);
                if (!is_sim) SD1DcvUtil::SetupSwitchKF(iPins, 1);
                 break;
            case 1:
                SD1DcvUtil::buildChannelGroups(iPins, freq_select, txppins, txnpins, rxppins, rxnpins, tx_map1, rx_map1, map_count);
                if (!is_sim) SD1DcvUtil::SetupSwitchKF(iPins, 2);

                break;
            case 2:
            default:
                SD1DcvUtil::buildChannelGroups(iPins, freq_select, txppins, txnpins, rxppins, rxnpins, tx_map2, rx_map2, map_count);
                if (!is_sim) SD1DcvUtil::SetupSwitchKF(iPins, 3);
                break;
        }

        PinML txpins(txppins + txnpins);
        PinML rxpins(rxppins + rxnpins);
        PinML allpins(txpins+rxpins);

	    if ((txpins.GetNumPins() == 0) || (rxpins.GetNumPins() == 0))
        {
            continue;
        }

  	    utl_IPinML iTxpins   = UTL_GetInternalPinML(txpins);
  	    utl_IPinML iRxpins   = UTL_GetInternalPinML(rxpins);
  	    utl_IPinML iRxppins  = UTL_GetInternalPinML(rxppins);
  	    utl_IPinML itestpins = UTL_GetInternalPinML(allpins);

        FloatM1D equal(iRxpins.GetNumPins(), 0.0);
        FloatM1D gain(iRxpins.GetNumPins(), 2.0);

        if (freq_select == 1)       // 4 Gbps
        {
            int rx_idx = 0;
    	    for (utl_IPinMLIter pinIter(iRxpins.Begin()); !pinIter.End(); ++pinIter)
		    {
			    int	chan_id = pinIter->GetBoardChannel();

                switch (chan_id)
                {
                    case 6:
                    case 7:
                    case 9:
                    case 11:
                    case 12:
                    case 23:
                    case 27:
                        equal[SITE_1][rx_idx] = 2.0 / 15.0;
                        break;
                    default:
                        break;
                }

                rx_idx++;
            }
        }
        else if (freq_select == 2)       // 8 Gbps
        {
            int rx_idx = 0;
    	    for (utl_IPinMLIter pinIter(iRxpins.Begin()); !pinIter.End(); ++pinIter)
		    {
			    int	chan_id = pinIter->GetBoardChannel();

                switch (chan_id)
                {
                    case 11:
                        if (relay_state == 2)
                            equal[SITE_1][rx_idx] = 4.0 / 15.0;
                        else
                            equal[SITE_1][rx_idx] = 2.0 / 15.0;
                        break;
                    case 3:
                    case 4:
                    case 5:
                    case 6:
                    case 12:
                    case 13:
                    case 15:
                    case 19:
                    case 20:
                    case 22:
                    case 23:
                    case 27:
                    case 28:
                    case 30:
                    case 32:
                        equal[SITE_1][rx_idx] = 2.0 / 15.0;
                        break;
                    case 8:
                    case 16:
                    case 18:
                    case 31:
                        equal[SITE_1][rx_idx] = 4.0 / 15.0;
                        break;
                    default:
                        break;
                }
                rx_idx++;
            }
        }
        else if (freq_select == 3)       // 12.8 Gbps
        {
            int rx_idx = 0;
    	    for (utl_IPinMLIter pinIter(iRxpins.Begin()); !pinIter.End(); ++pinIter)
		    {
                equal[SITE_1][rx_idx] = 1.0;
                rx_idx++;
            }
        }

        const Core::Resource measPinRsrc(iRxppins.GetFilteredTesterBusResource());
        const SV3DResourceConverter measLanes(measPinRsrc);

        SERDES.Initialize(allpins);

        enum { BitSize32 = 32 };
        SerdesAlarmsM1D expAlarms(allpins.GetNumPins(), SERDES_ALARM_NONE);
        SerdesAlarmsM1D initAlarms = SERDES.ReadAlarms(allpins);

        SD1DcvUtil::setBaseFreq(iPins, freq_val);

        if (!isHsi1x) {
            SD1DcvUtil::writeSwingDefaultCaltoHwTempRegs(iPins, false);
            SD1DcvUtil::setSV3DCalModeState(iPins, SV3D_SWING, 1);
            SD1DcvUtil::writeVodDefaultCaltoHwTempRegs(iPins, false);
            SD1DcvUtil::setSV3DCalModeState(iPins, SV3D_VOD, 1);
        }

        SERDES.SetVswing(txpins, 0.8);   // VSwing  = 800mV

        SERDES.SetVod   (rxpins, 0.00);    // VThresh = 0.0V
        SERDES.Connect(allpins, SERDES_DCL_TO_DUT);

        // Setup the compensation of the transmitting lane
        SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_PRE_TAP),   emphasis_800mv_pre[freq_select]);
        SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP1), emphasis_800mv_post1[freq_select]);
        SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP2), emphasis_800mv_post2[freq_select]);

        // Setup the compensation of the receiving lane
        SERDES.SetEqualization(rxpins, equal, gain);   // Equalization & gain
        // Cosmos::CpuTickTime tagSetup1;

        SERDES.DeleteAllWaveforms();
        SERDES.DeleteAllSequences();

        // Cosmos::CpuTickTime tagSeq0;
#       if (USING_PRBS)
        DatasetStruct TxDStruct("Drive",   "", "PRBS7", "COUNT 64, RPT INF");
        DatasetStruct RxDStruct("Compare", "", "PRBS7", "COUNT 4124 TRACK OFF");
#       else
        ///DatasetStruct TxDStruct("Drive",   "", "TOGGLE", "COUNT 64, RPT INF");
        ///DatasetStruct RxDStruct("Compare", "", "TOGGLE", "COUNT 4124 TRACK OFF");
        DatasetStruct TxDStruct("Drive",   "", "TOGGLE", "COUNT 64, RPT INF");
        DatasetStruct RxDStruct_cdr("Compare", "", "TOGGLE", "COUNT 4124 TRACK ON");
        DatasetStruct RxDStruct_sys("Compare", "", "TOGGLE", "COUNT 4124 TRACK OFF");
#       endif

        utl_IPinML txipins(UTL_GetInternalPinML(txpins));
        UTL::PinML hsi1xTxPins;
        UTL::PinML hsi2xTxPins;
        SD1DcvUtil::getPinMLFromIPinMLForHsix(txipins, hsi1xTxPins, hsi2xTxPins);

        utl_IPinML rxipins(UTL_GetInternalPinML(rxpins));
        UTL::PinML hsi1xRxPins;
        UTL::PinML hsi2xRxPins;
        SD1DcvUtil::getPinMLFromIPinMLForHsix(rxipins, hsi1xRxPins, hsi2xRxPins);

        if (hsi1xTxPins.GetNumPins() > 0) {
            SERDES.DefineDataset("TX_DataSetHsi1x", hsi1xTxPins, TxDStruct);
            SERDES.DefineSequence("TX_Sequence", hsi1xTxPins, SERDES_DISPARITY_NONE, BitSize32); 
            SERDES.AddDataset("TX_Sequence", "TX_DataSetHsi1x"); 
            SERDES.EndSequence("TX_Sequence");
        }
        if (hsi2xTxPins.GetNumPins() > 0) {
            SERDES.DefineDataset("TX_DataSetHsi2x", hsi2xTxPins, TxDStruct);
            SERDES.DefineSequence("TX_Sequence", hsi2xTxPins, SERDES_DISPARITY_NONE, BitSize32); 
            SERDES.AddDataset("TX_Sequence", "TX_DataSetHsi2x"); 
            SERDES.EndSequence("TX_Sequence");
        }

        if (hsi1xRxPins.GetNumPins() > 0) {
            SERDES.DefineDataset("RX_DataSetHsi1x", hsi1xRxPins, RxDStruct_sys);
            SERDES.DefineSequence("RX_Sequence", hsi1xRxPins, SERDES_DISPARITY_NONE, BitSize32);
            SERDES.AddDataset("RX_Sequence", "RX_DataSetHsi1x"); 
            SERDES.EndSequence("RX_Sequence");
        }
        if (hsi2xRxPins.GetNumPins() > 0) {
            SERDES.DefineDataset("RX_DataSetHsi2x", hsi2xRxPins, RxDStruct_sys);
            SERDES.DefineSequence("RX_Sequence", hsi2xRxPins, SERDES_DISPARITY_NONE, BitSize32);
            SERDES.AddDataset("RX_Sequence", "RX_DataSetHsi2x"); 
            SERDES.EndSequence("RX_Sequence");
        }
        
	SERDES.Select("TX_Sequence");
	SERDES.Select("RX_Sequence");

	SERDES.Prepare();

        SERDES.Stop("TX_Sequence");
        SERDES.Stop("RX_Sequence");

        SERDES.Start("TX_Sequence", false); // Start transmitter (immediate).
        TMResultM ttxstat = SERDES.WaitForSequenceResult("TX_Sequence", TM_PASS); // Assure started before moving on.

        // ========= LoadBoard Setup =========
        Cosmos::ArrayOfInt invSet(4);

        //****************************************************
        // This section will be used for old finger card only.
        //****************************************************
#       if (USING_PRBS)
        invSet[0] = 0x01000000;
        invSet[1] = 0x00000000;
        invSet[2] = 0x00000000;
        invSet[3] = 0x00000000;
#       else
        invSet[0] = 0x00010101;
        invSet[1] = 0x01010101;
        invSet[2] = 0x01010101;
        invSet[3] = 0x01010101;
#       endif
        //****************************************************
        // End of the old finger card section
        //****************************************************

        // setup loopback after starting TX.  Tx setup could clear out prior settings.
        for(Core::SegmentRsrcIter segLaneItr(allLanes); !segLaneItr.atEnd(); ++segLaneItr) {
            reg.setResource(*segLaneItr);
            reg.write(HELIOS::SV3D::DCV_LPBK_EN, 0);
            if (!internalFbrd)
            {
                reg.write(HELIOS::SV3D::RX_POL_INV, 0);   // DIsable invert
            }
            else
            {
                reg.dmaWrite(HELIOS::SV3D::TX_POL_INV, invSet); // Manually set Tx invert to match screwed up loadboard after SERDES.Start(TX)
            }
        }

        // ========= LoadBoard Setup =========

        SV3DResourceConverter mLanes(UTL_GetInternalPinML(rxpins).GetFilteredTesterBusResource());
        Core::HWContext::ResourcePusher pushIt(hwc, mLanes);

        progReg(hwc, HELIOS::SV3D::RX_PHS_DELAY, 0); //Write the PhaseDelay value.
        progReg(hwc, HELIOS::SV3D::RX_CDR_PATH,  1); // RX-Clock Path: rxEye = Measure path
        hwc.usDelay().wait(); // Wait to settle.

        int pin_count = measPinRsrc.getNumResourceItems();
        double  width_no_jitter[pin_count];
        double  width_with_jitter[pin_count];

        scanControl.posEye  =  150000;
        scanControl.negEye  = -150000;
        scanControl.eyeStep =   25000;

        v_count = (scanControl.posEye - scanControl.negEye) / scanControl.eyeStep + 1;
        Cosmos::CpuTickTime tv4;

        const double    time_hi    = PHASE_HIGH_HSI1;
        const double    time_lo    = PHASE_LOW_HSI1;
        int             time_point = PHASE_COUNT_HSI1;

        double  levelHigh   	= scanControl.posEye /1000000.0;
        double  levelLow    	= scanControl.negEye /1000000.0;
	int	levelPoint  	= (scanControl.posEye - scanControl.negEye) / (scanControl.eyeStep) + 1 ;

        scanControl.dataRate    = 1000000.0 * flist[freq_select].freqVal;
	scanControl.uiSize 	= 1.0 / scanControl.dataRate;

	double  phsHigh     	= scanControl.uiSize * time_hi;
	double  phsLow      	= scanControl.uiSize * time_lo;
	int	phsPoint    	= time_point;

	scanControl.posPhs 	= phsHigh / 1.0e-15;	
	scanControl.negPhs 	= phsLow  / 1.0e-15;	
        scanControl.phsStep 	= (phsHigh - phsLow) / 1.0e-15 / time_point;

	if (relay_state == start_relay_state)
        {
            std::cout<<std::endl
                     <<" DataRate="<<Cosmos::RealValue(scanControl.dataRate, "bps")
                     <<",  UiSize="<<Cosmos::SecondsValue(scanControl.uiSize)
                     <<",  StepSize= "<<Cosmos::SecondsValue(scanControl.phsStep*1e-15)
                     <<",  numPoints="<<time_point
                     <<std::endl;
        }

	// printf("Volt_start=%e volt_stop=%e points=%d\n", levelLow, levelHigh, levelPoint);
	// printf("phs_start=%e phs_stop=%e points=%d\n", phsLow, phsHigh, phsPoint);

        FloatM1D 	timeStart(rxppins.GetNumPins(), time_lo);
        FloatM1D 	timeStop(rxppins.GetNumPins(),  time_hi);
	UnsignedM1D	timePoint(rxppins.GetNumPins(), phsPoint);
        FloatM1D 	voltStart(rxppins.GetNumPins(), levelLow);
        FloatM1D 	voltStop(rxppins.GetNumPins(),  levelHigh);
	UnsignedM1D	voltPoint(rxppins.GetNumPins(), levelPoint);

	SERDES.SetupEyeMeasure(rxppins, timeStart, timeStop, timePoint, voltStart, voltStop, voltPoint);

        SERDES.Start("RX_Sequence", false); // Start reciever checking (immediate).
        TMResultM trxstat = SERDES.WaitForSequenceResult("RX_Sequence", TM_FAIL); // Start reciever checking (immediate).

 	UnsignedM2D	eyeData;
	TMResultM result = SERDES.ReadEyeMeasureResult(rxppins, eyeData);

        SERDES.Stop("TX_Sequence");
        ttxstat = SERDES.WaitForSequenceResult("TX_Sequence", TM_PASS); // Assure started before moving on.
        SERDES.Stop("RX_Sequence");
        trxstat = SERDES.WaitForSequenceResult("RX_Sequence", TM_FAIL); // Start reciever checking (immediate).

        SerdesStatusM1D expReadStatus(rxppins.GetNumPins(), SERDES_STATUS_IDLE);
        SerdesStatusM1D readStatus = SERDES.ReadStatus(rxppins, expReadStatus);

	// printf("Num of Points=%d\n", eyeData.GetSize(1));
	// printf("Num of Pins=%d\n", eyeData.GetSize(2));
         if (rxppins.GetNumPins() != eyeData.GetSize(2) || levelPoint * phsPoint != eyeData.GetSize(1)) {
            std::cout << "Error: incorrect eye measure data"
                << ": NumPins=" << rxppins.GetNumPins()
                << ", EyeDataPinSize=" << eyeData.GetSize(2)
                << ", levelPoint=" << levelPoint
                << ", phsPoint=" << phsPoint
                << ", EyeMeasDataSize=" << eyeData.GetSize(1)
                << std::endl;
        }	
     
	 getEyeWidth( measPinRsrc,  width_no_jitter, phsPoint, levelPoint, freq_select, relay_state, eyeData, rxpins);

       //*********************************************
        // Start jitter
        //*********************************************
        // GenericDlog::DLogPassMessage(TR_NO_INT, TR_NO_INT, 0, "Going to Stop transmit", "");
        SERDES.Stop("TX_Sequence");                      
        SERDES.Stop("RX_Sequence");                     
        hwc.usDelay().wait(reg.getTag(40000).get());     // Wait 40 ms

        if (cdrtest)
        {
            SERDES.DeleteSequence("RX_Sequence");
            if (hsi1xRxPins.GetNumPins() > 0)
            {
                SERDES.DefineDataset("RX_DataSetHsi1x", hsi1xRxPins, RxDStruct_cdr);
                SERDES.DefineSequence("RX_Sequence", hsi1xRxPins, SERDES_DISPARITY_NONE, BitSize32);
                SERDES.AddDataset("RX_Sequence", "RX_DataSetHsi1x"); 
                SERDES.EndSequence("RX_Sequence");
            }
            if (hsi2xRxPins.GetNumPins() > 0)
            {
                SERDES.DefineDataset("RX_DataSetHsi2x", hsi2xRxPins, RxDStruct_cdr);
                SERDES.DefineSequence("RX_Sequence", hsi2xRxPins, SERDES_DISPARITY_NONE, BitSize32);
                SERDES.AddDataset("RX_Sequence", "RX_DataSetHsi2x"); 
                SERDES.EndSequence("RX_Sequence");
            }
        }

        if (jit_freq == 0.0)
            SERDES.SetJitterFrequency(txpins, jfrequency[freq_select]);
        else
            SERDES.SetJitterFrequency(txpins, jit_freq);

        if (jit_ampl == 0.0)
        {
            if (cdrtest)
                SERDES.SetJitterAmplitude(txpins, jamplitude_cdr[freq_select]);
            else
                SERDES.SetJitterAmplitude(txpins, jamplitude[freq_select]);
        }
        else
        {
            SERDES.SetJitterAmplitude(txpins, jit_ampl);
        }

        SERDES.SetJitterMode(txpins, SERDES_JT_MODE_ON, "DJ");

        SERDES.Start("TX_Sequence", false); // Start transmitter (immediate).
        SERDES.WaitForSequenceResult("TX_Sequence", TM_PASS);  
        hwc.usDelay().wait(reg.getTag(40000).get());     // Wait 40 ms

        SERDES.Start("RX_Sequence", false); // Start reciever checking (immediate).
        SERDES.WaitForSequenceResult("RX_Sequence", TM_FAIL); // Start reciever checking (immediate).
        hwc.usDelay().wait(reg.getTag(40000).get());     // Wait 40 ms

 	UnsignedM2D	eyeData1;
	result = SERDES.ReadEyeMeasureResult(rxppins, eyeData1);

        progReg(hwc, HELIOS::SV3D::RX_CDR_PATH,  1); // RX-Clock Path: rxEye = Measure path
        hwc.usDelay().wait(); // Wait to settle.

	getEyeWidth( measPinRsrc,  width_with_jitter, phsPoint, levelPoint, freq_select, relay_state, eyeData1, rxpins);
  
        int width_idx = 0;
        for(Core::RsrcItemIter rItr(measPinRsrc); !rItr.atEnd(); ++rItr)   // channel loops
        {
            int     slot_id     = rItr->getSlotId();
            int     chan_id     = rItr->getInstrRelativeId();
            char    comments[128];

            if ((width_no_jitter[width_idx] == 0.0) && (width_with_jitter[width_idx] == 0.0))
            {
                
    		    GenericDlog::DLogFailMessage(slot_id, searchRxChannel(chan_id - 32 + 1, relay_state),
                            30 + 100 * freq_select + 1, "No eyes are found", "");
            }
            else
            {
                sprintf(comments, "(TX%d/RX%d)Eye width change for %s(%e-%e)",
                                    searchRxChannel(chan_id - 32 + 1, relay_state),
                                    chan_id - 32 + 1,
                                    flist[freq_select].freqName.c_str(), 
                                    width_no_jitter[width_idx], width_with_jitter[width_idx]);
		int testId = 30 + 100 * freq_select +  searchRxChannel(chan_id - 32 + 1, relay_state);
		GenericDlog::DLog(testId,
                                    slot_id, 
                                    searchRxChannel(chan_id - 32 + 1, relay_state),
                                    is_sim ? eye_diff_expect_value[freq_select] : (width_no_jitter[width_idx] - width_with_jitter[width_idx]),
                                    eye_diff_expect_value[freq_select],
                                    eye_diff_lo_limit[freq_select],
                                    TR_NO_FLOAT,
                                    DCV::DLOG_SCALE_PICO,
                                    DCV::DLOG_UNIT_SEC, comments );
            }

            width_idx++;
        }

        SERDES.SetJitterAmplitude(txppins, 0);
        SERDES.SetRandomJitterAmplitude(txppins, 0);    // test high limit
        SERDES.SetJitterFrequency(txppins, 100);        // 100Hz Freq
        SERDES.SetJitterMode(txppins, SERDES_JT_MODE_OFF);

        // Restore time delay
        progReg(hwc, HELIOS::SV3D::RX_PHS_DELAY,  0);   //Write the PhaseDelay value.
        SERDES.Stop("TX_Sequence");
        SERDES.Stop("RX_Sequence");
        SERDES.Disconnect(allpins, SERDES_DCL_TO_DUT);

        if (!isHsi1x) {
            SD1DcvUtil::setSV3DCalModeState(iPins, SV3D_SWING, 0);
            SD1DcvUtil::setSV3DCalModeState(iPins, SV3D_VOD, 0);
        }

        hwc.usDelay().wait(reg.getTag(40000).get());    // Wait 40 ms      
        
        }   // end of relay_state  

    }   // end of Frequency loop

    return DCVAPI::DIAGSTATUS_DONE;
}

LTXC::DCVAPI::DiagStatus SD1_JitterTest::Execute(const utl_IPinML& iPins)
{

  if (!DiagSupportLib::GetCharParameter("CdrTest", cdrtest))
    {
      printf("No CdrTest\n");
      cdrtest = false;
    }

  DCV::GenericDlog::useRegistry(SD1_ck_Registry);
  
  if (cdrtest)
    {
      DCV::GenericDlog::DLogTestTitle("CDR Chk");
    }
  else
    {
      DCV::GenericDlog::DLogTestTitle("Jitter Chk");
    }


  PinGroupFilter filterAllPinPerSlot(iPins, 1);		 // Select all channels on the slot
  SlotIPinMLMap allPinPerSlotMap(filterAllPinPerSlot.SlotPinMLGroupMap());
  for (SlotIPinMLMap::iterator slotItr = allPinPerSlotMap.begin(); slotItr!= allPinPerSlotMap.end(); slotItr++ )
    {
      testJitterPerBoard ( slotItr->second);
    }

    return DCVAPI::DIAGSTATUS_DONE;

}


void SD1_JitterTest::TaskCleanup(const utl_IPinML& iPins)
{
    PinML hsi1xPins;
    PinML hsi2xPins;
    SD1DcvUtil::getPinMLFromIPinMLForHsix(iPins, hsi1xPins, hsi2xPins);
    utl_IPinML iPinsHsi2x(UTL_GetInternalPinML(hsi2xPins));
    SD1DcvUtil::setSV3DCalModeState(iPinsHsi2x, SV3D_SWING, 0);
    SD1DcvUtil::setSV3DCalModeState(iPinsHsi2x, SV3D_VOD, 0);
}
