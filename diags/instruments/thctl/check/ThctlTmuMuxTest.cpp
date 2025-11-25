//*************************************************************************************
//*                                                           
//*          Confidential and Proprietary.  Copyright 2010 by LTXC,
//*                         Milpitas, California.                 
//*  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States.
//*                         All Rights Reserved.                                 
//*                                                                              
//*    LTXC reserves all rights, title and interest with respect to copying,      
//*    modification or the distribution of such software programs and associated 
//*    documentation.                                                            
//*                                                                              
//*************************************************************************************
//*
//* Module:  ThctlTmuMuxTest.cxx
//*
//* Purpose: Test the connectivity of Tmu mux on THCTL
//*
//* History:
//*          07/28/2010 - Created.
//*
//*************************************************************************************

#include "ThctlTmuMuxTest.h"
#include "SYSTEMDiag.h"
#include "XDB/Phoenix/derived/registers/THCTL.h"
#include "TestIDRegistry.h"			// for localRegistry[]

using namespace UTL; // For Unison data type
using namespace LTXC::THCTL::SEG2::THC;

static const int	AUTO_INCREMENT	= 100;
static const int	TH_CHAN			= 1;
static const int	REG_SEGMENT		= 2;

static int          test_id;

//***************************************************************************************
//* The following code is the temporary statements, they should be removed or replaced
// *in the future.
//***************************************************************************************
//****************************************************************************************
//* These are the definitions of registers and bit information
//****************************************************************************************
const	UnsignedS	TH_TMU_MUX_SEL_DIAG 	= 21;
//***************************************************************************************
//* End of temp code
//***************************************************************************************

//**********************************************************************************
//* The function is used to verify the connectivity for specified setting
//* flag = 1	---> TMU_START_MUX
//* flag = 2	---> TMU_STOP_MUX
//* flag = 4	---> TMU_TRIG_MUX
//**********************************************************************************
void	
ThTmuMuxTask::CheckTmuDiagIn(int thctl_slot, unsigned int flag)
{
    size_t buflen=256;
	char		comment[buflen];
	unsigned	temp;
	UnsignedS	setting_data = TH_TMU_CSR_ARMO_WE | TH_TMU_CSR_STOPO_WE | TH_TMU_CSR_STRTO_WE;
    UnsignedS	expect_data  = 0;
    UnsignedS	reading;

	sprintf(comment, "Settings: ");
    if (flag & 0x01)
	{
		setting_data |= TH_TMU_CSR_STRTO;
		expect_data  |= TH_TMU_CSR_STRTI;
        strncat(comment, "START=1;", buflen);
	}
	else
	{
        strncat(comment, "START=0;", buflen);
	}

    if (flag & 0x02)
	{
		setting_data |= TH_TMU_CSR_STOPO;
		expect_data  |= TH_TMU_CSR_STOPI;
        strncat(comment, "STOP=1;", buflen);
	}
	else
	{
        strncat(comment, "STOP=0;", buflen);
	}

    if (flag & 0x04)
	{
		setting_data |= TH_TMU_CSR_ARMO;
		expect_data  |= TH_TMU_CSR_ARMI;
        strncat(comment, "TRIG=1;", buflen);
	}
	else
	{
        strncat(comment, "TRIG=0;", buflen);
	}

	// Set start, stop and trigger to low for all three blocks
	UTL_SYSTEMDIAG::WriteRegister(TH_TMU_CSR, thctl_slot, REG_SEGMENT, setting_data);

	reading = UTL_SYSTEMDIAG::ReadRegister(TH_TMU_CSR, thctl_slot, REG_SEGMENT, expect_data);//dummy read
	reading = UTL_SYSTEMDIAG::ReadRegister(TH_TMU_CSR, thctl_slot, REG_SEGMENT, expect_data);
	temp = reading.GetScalarValue();
	temp &= (TH_TMU_CSR_STRTI | TH_TMU_CSR_STOPI | TH_TMU_CSR_ARMI);
		
	m_dlog->DLog(test_id, thctl_slot, TH_CHAN, temp, expect_data, expect_data,
					expect_data, DLOG_SCALE_NONE, DLOG_UNIT_HEX32, comment, 0); 
    test_id += AUTO_INCREMENT;

}

//***************************************************************************************
//* The test will check the connectivities of TMU Mux .
//***************************************************************************************
void 
ThTmuMuxTask:: DCVTaskExecute()        // Used to execute a Task
{
	int				error;
	int				thctl_slot;
    StringS         name;
	int				pin				= 0;

	m_dlog->useRegistry(localRegistry);
	m_dlog->DLogTestTitle("TMU Mux Test");

	//Get all pins that match the Hardware Type Attribute in Task Description
	const utl_IPinML taskConfiguredIPinML = GetTaskConfiguredPins();

	SetSlotsToTest(taskConfiguredIPinML);  //Get slots to test from input pins.

	for (int thctl_slot = 0; thctl_slot < MAX_PHX_SLOTS; thctl_slot++)
	{
            if (!TestSlot(thctl_slot)) continue;

            test_id = 0;
            if ( LTXC::Core::Resource("_PHX_THCTL3").constructMask(false)[thctl_slot]) {
                m_dlog->DLog(test_id, thctl_slot, 0, true, 1, 1, 1,
                             DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX32,
                             "Skipping unsupported test");
                continue;
            }

            if (! LTXC::Core::Resource("_PHX_THCTL").constructMask(false)[thctl_slot]) continue;
            // Select FPGA_DIAG_IN as the input for block START_MUX, STOP_MUX and TRIG_MUX.
            UTL_SYSTEMDIAG::WriteRegister(TH_TMU_MXCTL, thctl_slot, REG_SEGMENT, 
                                          TH_TMU_MXCTL_ARM_WE  | (TH_TMU_MUX_SEL_DIAG << 16) | 
                                          TH_TMU_MXCTL_STOP_WE | (TH_TMU_MUX_SEL_DIAG << 8)  |
                                          TH_TMU_MXCTL_STRT_WE | (TH_TMU_MUX_SEL_DIAG << 0)); 

            CheckTmuDiagIn(thctl_slot, 0);	// check all low on three blocks
            CheckTmuDiagIn(thctl_slot, 1);	// check start block
            CheckTmuDiagIn(thctl_slot, 0);	// check all low on three blocks
            CheckTmuDiagIn(thctl_slot, 2);	// check stop block
            CheckTmuDiagIn(thctl_slot, 0);	// check all low on three blocks
            CheckTmuDiagIn(thctl_slot, 4);	// check trig block

		// Reset the input for block START_MUX, STOP_MUX and TRIG_MUX.
		UTL_SYSTEMDIAG::WriteRegister(TH_TMU_MXCTL, thctl_slot, REG_SEGMENT, 
					TH_TMU_MXCTL_ARM_WE  | TH_TMU_MXCTL_STOP_WE | TH_TMU_MXCTL_STRT_WE);
	}
	
} // end ThTmuMuxTask::DCVTaskExecute()
