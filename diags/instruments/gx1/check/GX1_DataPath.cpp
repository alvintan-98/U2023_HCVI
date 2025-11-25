/*************************************************************************\
* (c) Copyright 2013-2013, LTX-Credence Corporation
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in
*   writing by LTX-Credence, you have no license to use or exploit this
*   program, and all use, disclosure, and/or reproduction is prohibited
*   unless authorized in writing by an officer of LTX-Credence.
*   All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: GX1_DataPath.cpp
//
// Purpose: Check the data bus connectivity between PE and FPGA
//
// History:
//  11/25/2013 Cheng-Wei Lee
//      Created
//
//////////////////////////////////////////////////////////////////////////

#include "GX1_Checker.h"                                        // Class definition (must be first #include)
#include "UnisonDiag.h"                                         // For utl_IPinML, FloatS1D
#include "UDSDiagSupport.h"                                     // DiagSupportLib::GetTaskLimits
#include "dev/PinGroupFilter.h"                                 // PinGroupFilter
#include "core/testerbus/manager/TesterBusIf.h"                 // TesterBusIf
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/resource/RsrcItemIter.h"
#include "genericDlog.h"                                        // for GenericDlog::
#include "GX1_Check_TestID_Registry.h"
#include "../common/GX1_DiagUtil.h"
#include "libdiags/DcvUtils/DcvUtils.h"
#include "config/phx_gx1/GX1Globals.h"


using namespace LTXC;
using namespace DCV;
using namespace DCV::GX1;
using namespace LTXC::DCVAPI;
using namespace LTXC::PHX_GX1::SEG1::PE;
using namespace LTXC::PHX_GX1::SEG1::STG;
#if (1)	// CWLEE: Need to be changed when the final product is available
using namespace LTXC::PHX_GX1_SPEARLET;
#else
using namespace LTXC::PHX_GX1;
#endif

LTXC::DCVAPI::DiagStatus GX1_DataPathTest::Execute(const utl_IPinML& iPins)
{
	int	 test_id = 0;
	int  verbose = 0;
	bool status  = true;
	bool testPassed(true);
	char message1[128];
	char message2[128];
	unsigned int allChanNumber = iPins.GetNumPins();

	// CWLEE
	UnsignedS1D	pe_tx_frc(allChanNumber, 0);
	UnsignedS1D	pe_tx_frc_mode(allChanNumber, 0);
	UnsignedS1D	txrx_align(allChanNumber, 0);

	// CWLEE

	GenericDlog::useRegistry(GX1_ck_Registry);
	GenericDlog::DLogTestTitle("GX1 Data Path Chk"); 

    // Get task parameters
    DiagSupportLib::GetCharParameter("Verbose", verbose);

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());

	int	drvPinFrcData[6] =	{	PE_TX_FRC_DAT_ST_OFFSET,  PE_TX_FRC_DAT_IO_OFFSET,  PE_TX_FRC_DAT_TSA_OFFSET,
								PE_TX_FRC_DAT_DAT_OFFSET, PE_TX_FRC_DAT_IOE_OFFSET, PE_TX_FRC_DAT_DR_OFFSET
							};

	// Preserve the register contents
	DcvUtils::RegRead(iPins, PE_TX_FRC,      pe_tx_frc,      0);
	DcvUtils::RegRead(iPins, PE_TX_FRC_MODE, pe_tx_frc_mode, 0);
	DcvUtils::RegRead(iPins, TXRX_ALIGN, txrx_align, 0);
	for (int n = 0; n < allChanNumber; n++)
	{
		pe_tx_frc_mode[n] = pe_tx_frc_mode[n] | PE_TX_FRC_MODE_EXP_WE | PE_TX_FRC_MODE_DAT_WE | PE_TX_FRC_MODE_SEL_WE;
    txrx_align[n] = txrx_align[n] | TXRX_ALIGN_ALGN_WE | TXRX_ALIGN_LPBK_WE | TXRX_ALIGN_LPBK_EN_WE;
	}

	DcvUtils::RegWrite(iPins, PE_TX_FRC_MODE,
					PE_TX_FRC_MODE_SEL_WE | (PE_TX_FRC_MODE_SEL << PE_TX_FRC_MODE_SEL_OFFSET),
					verbose, 100);

	for (int ch = 0; ch < MAX_CHANNELS_PER_SECTION; ch++)
	{
		// Pick one channel per segment
	   	PinGroupFilter pin_group_per_seg(iPins, 64, ch);
		utl_IPinML     chan_per_seg(pin_group_per_seg.PinMLGroup());
		unsigned int   totalPins = chan_per_seg.GetNumPins();

		const Core::Resource rsrc(chan_per_seg.GetFilteredTesterBusResource());

		// 0:CL0, 1:CH0, 2:CL1, 3:CH1
		for (int cmpPin = 0; cmpPin < 4; cmpPin++)
		{
			// For each PE:
			// When cmpPin = 0 or 1 ==> channel tested are 0 through 3.
			// When cmpPin = 2 or 3 ==> channel tested are 4 through 7.
			if ((cmpPin <  2) && ((ch % 8) >  3)) continue;
			if ((cmpPin >= 2) && ((ch % 8) <= 3)) continue;

			switch (cmpPin)
			{
				case 0: sprintf(message1, "CL0 ");
						break;
				case 1: sprintf(message1, "CH0 ");
						break;
				case 2: sprintf(message1, "CL1 ");
						break;
				case 3: sprintf(message1, "CH1 ");
						break;
			}

			// Detail group information can be found from the register TXRX_ALIGN definitions
			for (int group = 0; group < 3; group++)	
			{
				char temp[64];
				switch (group)
				{
					case 0: sprintf(temp, "Group 0 ");
							break;
					case 1: sprintf(temp, "Group 1 ");
							break;
					case 2: sprintf(temp, "Group 2 ");
							break;
				}
			
				// Two kinds of pat: High(1) & Low(0)
				for (int pat = 0; pat < 2; pat++)
				{
					unsigned int ipat;
					unsigned int expPat;
					//unsigned int bkPat;
					RdDataMap    dummy;
					RdDataMap 	 results;

					DcvUtils::RegWrite(iPins, TXRX_ALIGN,
										TXRX_ALIGN_ALGN_WE    | (0x03        << TXRX_ALIGN_ALGN_OFFSET)    |
										TXRX_ALIGN_LPBK_WE    | ((group + 1) << TXRX_ALIGN_LPBK_OFFSET)    |
										TXRX_ALIGN_LPBK_EN_WE | (0x01        << TXRX_ALIGN_LPBK_EN_OFFSET),
										verbose);

					// pat = 0 ==> High; pat = 1 ==> Low
					if (pat)
					{
						sprintf(message2, "%s Drive Low", temp);
						ipat   = 0;
						expPat = 0x0f << (8 * cmpPin);
						//bkPat  = 0;
					}
					else
					{
						sprintf(message2, "%s Drive High", temp);
						ipat = 1;
						expPat = (0x0f << (8 * cmpPin)) ^ 0x0f0f0f0f;
						//bkPat  = 0x0f0f0f0f;
					}
					
					unsigned  inv_pat =	(ipat << PE_TX_FRC_DAT_DAT_OFFSET) |
										(ipat << PE_TX_FRC_DAT_IOE_OFFSET) |
										(ipat << PE_TX_FRC_DAT_DR_OFFSET)  |
										(ipat << PE_TX_FRC_DAT_IO_OFFSET)  |
										(ipat << PE_TX_FRC_DAT_ST_OFFSET)  |
										(ipat << PE_TX_FRC_DAT_TSA_OFFSET);

					DcvUtils::RegWrite(iPins, PE_TX_FRC, inv_pat, verbose);

					DcvUtils::RegWrite(chan_per_seg, PE_TX_FRC, 
										inv_pat ^ (1 << drvPinFrcData[group + (3 * (cmpPin & 1))]), verbose);

					// Dummy read to clean the register read/write request queue
					DcvUtils::RegRead(chan_per_seg, TXRX_ALIGN, dummy, verbose);

					DcvUtils::RegRead(chan_per_seg, PE_RX_RB, results, verbose);

					int index = 0;
					for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr)
					{
						bool check;
						int  pinNum = rItr.getIterId();
						int	 chan = rItr.getInstrRelativeId();
						int	 slot = rItr.getSlotId();
						int	 data = results[pinNum];

						check = GenericDlog::DLog(test_id + cmpPin * 40 + group * 10 + pat * 2,
												message1, data, expPat, expPat, U_HEX32,
												message2, slot, chan);
						index++;
						status &= check;
					}
				}
			}
		}
	}

	// Restore registers
	DcvUtils::RegWriteVector(iPins, PE_TX_FRC,      pe_tx_frc,      100.0); 
	DcvUtils::RegWriteVector(iPins, PE_TX_FRC_MODE, pe_tx_frc_mode,	100.0); 
	DcvUtils::RegWriteVector(iPins, TXRX_ALIGN, txrx_align,	100.0); 

	return status ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;

}; // end GX1_DataPathTest::Execute()
