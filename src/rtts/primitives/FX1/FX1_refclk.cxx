//
// Copyright (C) LTX Corporation, Westwood, MA 2004
//               ALL RIGHTS RESERVED
//
// Author: Todor Petrov
// Module: FX1_refclk.cxx
// Created: February 23, 2005
// Description: FX1 ref clock primitives.
//
// History:
//    02-23-2005  tkp   Initial version
//

#include <hwp.h>
#include <rtts_stubs.h>

int32 ev_write_refclk_dds (const unsigned32 instruction, 
                           const unsigned32 data_lsw,
                           const unsigned32 data_msw)
// Writes an instruction and data to a REFCLK card DDS. See the RCDDSINST,
// RCDDSDAT1, and RCDDSDAT0 registers for what can be passed as arguments.
// The REFCLK bus has to be enabled for this to work. See the TMBUSENB
// register.
// Basically, this function writes one or two data words based on the instruction
// and then the instruction itself and then waits for the data to be shifted out.
// The possible return codes are 0 (okay) and 1 (timeout).
{
    // Write the LSW first:
    evReg.Write (RCDDSDAT0, 0, data_lsw);
    
    // Write the MSW if the instruction requires it:
    unsigned32 ddsinst = instruction & EVr_RCDDSINST_INST_MASK;
    if (ddsinst == 1 || ddsinst > 5)
        evReg.Write (RCDDSDAT1, 0, data_msw);
	
    // Write the instruction, which will trigger the shifting process:	
    evReg.Write (RCDDSINST, 0, instruction); 
    
    // Poll the status until ready or a timeout (60ms).
    // The actual time should be less than 4us, but I'm not sure how the
    // ev_GetTime function will be ported to Windows, so give it some slack.
    double endtime = ev_GetTime() + 0.06;
    int timeout_flag = 0;
    while (evReg.Read(RCDDSSTAT, 0) & EVr_RCDDSSTAT_BUSY)
        if (ev_GetTime() > endtime)
	{
	    timeout_flag = 1;
	    break;
	}    
	
    TR_DEBUG4 (CLOCK, BIT_13, 0, "evm_write_refclk_dds: instruction %x, msw %x, lsw %x, timeout %d", 
               instruction, data_msw, data_lsw, timeout_flag);
    return timeout_flag;
}

int32 ev_set_refclk_freq (const unsigned32 clk_num, const int64 steps)
// Sets the frequency for the specified reference clock (0 or 1). 
// The frequency is specified in frequency steps away from PTS_CLOCK_DEFAULT.
// The possible return codes are 0 (okay) and 1 (timeout).
{
    // Compute the DDS tuning word (see the AD9956 datasheet).
    // The formula for the DDS itself is fo = (FTW x fs) / 2**48 or
    // FTW = (fo x 2**48) / fs
    // fs comes from the reference DDS and it is 2**28. Therefore
    // FTW = fo x 2**20
    // fo is 1/2 of the master clock frequency so
    // FTW = fmclk x 2**19
    long double freq = (long double)(50.0e6 - (long double)steps / HR_BASE_PER_STEPS);
    unsigned64 ftw = (unsigned64)(freq * (1024 * 512) + 0.5);
    unsigned32 lsw = (unsigned32)ftw;    
    unsigned32 msw = (unsigned32)(ftw >> 32);

    // Enable the REFCLK bus.
    evReg.Write (TMBUSENB, 0, EVr_TMBUSENB_REFCLK_ENABLE);

    int32 rc = ev_write_refclk_dds (((clk_num) ? EVr_RCDDSINST_SEL_DDS1 :  
                                             EVr_RCDDSINST_SEL_DDS0) | 
	                                     EVr_RCDDSINST_WRITE_PCR0,
			   	             lsw, msw);
					     
    // Disable the REFCLK bus to keep it quiet at the rider card:
    evReg.Write (TMBUSENB, 0, EVr_TMBUSENB_REFCLK_DISABLE);

    // Wait for the frequency to stabilize:
    ev_delay (0.02);

    return rc;					     
}

int32 ev_init_refclk ()
// Initializes the reference clock. Checks if the REFCLK rider board is
// installed and configures the internal clock, otherwise selects the
// external source. The possible return codes are 0 (okay), 1 (timeout), 
// -1 (external source selected).
{
    int32 rc = 0;

    // Enable the REFCLK bus.
    evReg.Write (TMBUSENB, 0, EVr_TMBUSENB_REFCLK_ENABLE);
    
    // Check if the REFCLK board is installed. Use the test register for now.
    // FIXME: It should be changed to use the inventory when an IU is provided.
    evReg.Write (RCTEST, 0, 0xaa55aa55);
    if (evReg.Read(RCTEST, 0) == 0xaa55aa55)
    {
        // Procede with the initialization of the REFCLK board.

        // Set the PLL dividers to divide by 9.
    	// Select profile 0 for all DDS chips
    	// Select the external 10MHz REFCLK input to be the reference for the
    	// REFCLK card.
    	// Reset the DDSes.
    	evReg.Write (RCDDSCTRL, 0, EVr_RCDDSCTRL_RESET);

    	// Following are instructions for the AD9956 DDS chips. Refer to the
    	// datasheet for details.

    	// Program the control function 1 registers for all DDSes
    	// (SDI/O input only, SYNC_CLK disable):
    	if ((rc = ev_write_refclk_dds (EVr_RCDDSINST_SEL_DDSR |
    				       EVr_RCDDSINST_WRITE_CFR1,
    				       EVr_RCDDSDATA_CFR1, 0)) != 0)
    				       return rc;
    	if ((rc = ev_write_refclk_dds (EVr_RCDDSINST_SEL_DDS0 |
    				       EVr_RCDDSINST_SEL_DDS1 |
    				       EVr_RCDDSINST_WRITE_CFR1,
    				       EVr_RCDDSDATA_CFR1, 0)) != 0)
    				       return rc;

    	// Program the control function register 2 for all DDSes
    	// (RF divider bypassed):
    	if ((rc = ev_write_refclk_dds (EVr_RCDDSINST_SEL_DDSR |
    				       EVr_RCDDSINST_WRITE_CFR2,
    				       EVr_RCDDSDATA_CFR2_LSW,
    				       EVr_RCDDSDATA_CFR2_MSW)) != 0)
    				       return rc;
    	if ((rc = ev_write_refclk_dds (EVr_RCDDSINST_SEL_DDS0 |
    				       EVr_RCDDSINST_SEL_DDS1 |
    				       EVr_RCDDSINST_WRITE_CFR2,
    				       EVr_RCDDSDATA_CFR2_LSW,
    				       EVr_RCDDSDATA_CFR2_MSW)) != 0)
    				       return rc;

    	// Program the reference DDS to make the first loop put out 2**28Hz:
    	if ((rc = ev_write_refclk_dds (EVr_RCDDSINST_SEL_DDSR |
    				       EVr_RCDDSINST_WRITE_PCR0,
    				       EVr_RCDDSDATA_DDSR_PCR0_LSW,
    				       EVr_RCDDSDATA_DDSR_PCR0_MSW)) != 0)
    				       return rc;

    	// Wait for the reference DDS to stabilize:
    	ev_delay (0.02);

    	// Program the DDS0 and DDS1 to produce 50MHz at the ref clock outputs:
    	if ((rc = ev_write_refclk_dds (EVr_RCDDSINST_SEL_DDS0 |
    				       EVr_RCDDSINST_SEL_DDS1 |
    				       EVr_RCDDSINST_WRITE_PCR0,
    				       EVr_RCDDSDATA_DDS_PCR0_LSW,
    				       EVr_RCDDSDATA_DDS_PCR0_MSW)) != 0)
    				       return rc;

    	// Enable the DDS0 and DDS1 outputs first:
    	evReg.Write (RCENABLE, 0, EVr_RCENABLE_DDS0_ENABLE |
    				  EVr_RCENABLE_DDS1_ENABLE);

    	// Enable the ref clock 0 and disable the ref clock 1 outputs:
    	evReg.Write (RCENABLE, 0, EVr_RCENABLE_CLK0_ENABLE |
    				  EVr_RCENABLE_CLK1_DISABLE);

    	// Disable the REFCLK bus to keep it quiet at the rider card:
    	evReg.Write (TMBUSENB, 0, EVr_TMBUSENB_REFCLK_DISABLE);
        
	// Select the internal clocks:
    	evReg.Write (TMMUXSEL, 0, EVr_TMMUXSEL_BACKPLANE_10MHZ |
    				  EVr_TMMUXSEL_PTS0_DISABLE |
    				  EVr_TMMUXSEL_PTS1_DISABLE |
    				  EVr_TMMUXSEL_CLK0_LOCAL |
    				  EVr_TMMUXSEL_CLK1_LOCAL |
    				  EVr_TMMUXSEL_TEST_CLK0_DISABLE |
    				  EVr_TMMUXSEL_TEST_CLK1_DISABLE);

    	// Wait for clock0 to stabilize:
    	ev_delay (0.02);
    }
    else
    {
        // Enable the external source:
        evReg.Write (TMMUXSEL, 0, EVr_TMMUXSEL_BACKPLANE_10MHZ |
	                          EVr_TMMUXSEL_PTS0_ENABLE |
				  EVr_TMMUXSEL_PTS1_DISABLE |
				  EVr_TMMUXSEL_CLK0_PTS |
				  EVr_TMMUXSEL_CLK1_PTS |
				  EVr_TMMUXSEL_TEST_CLK0_DISABLE |
				  EVr_TMMUXSEL_TEST_CLK1_DISABLE);
        rc = -1;
    }				  

    // Select clock 0:
    evReg.Write (_TMCLKSEL, 0, EVr_TMCLKSEL_CLK0);        

    return rc;
}
