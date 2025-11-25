
/*************************************************************************\
* (c) Copyright 2016-2016, LTX-Credence Corporation
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in
*   writing by LTX-Credence, you have no license to use or exploit this
*   program, and all use, disclosure, and/or reproduction is prohibited
*   unless authorized in writing by an officer of LTX-Credence.
*   All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: DPS1_DataMemTest.cpp
//
// Purpose: Do the test for the data memory
//
// History:
//  02/05/2016 Cheng-Wei Lee
//      Created
//
//////////////////////////////////////////////////////////////////////////
#include "DPS1_Checker.h"										// Class definition (must be first #include)
#include "vector"
#include "string"
#include "DcvApiDiagSupport.h"
#include "XDB/Phoenix/derived/registers/PHX_DPS1.h"				// DPS1 registers
#include "config/phx_dps1/DPS1Globals.h"
#include "dev/PinGroupFilter.h"									// PinGroupFilter
#include "core/testerbus/manager/InstrumentTable.h"				// for InstrumentTable
#include "core/instrument_generic/generic/Instrument.h"			// LTXC::Core::Resource::Instrument
#include "core/testerbus/manager/TesterBusIf.h"					// TesterBusIf
#include "core/testerbus/manager/ThreadInfo.h"
#include "genericDlog.h"										// for GenericDlog::
#include "DPS1_Check_TestID_Registry.h"

#include <string.h>

using namespace LTXC;
using namespace DCV;
using namespace Core;
using namespace LTXC::PHX_DPS1;
using namespace LTXC::PHX_DPS1::SEG1::HHOG;
using namespace LTXC::PHX_DPS1::SEG0::CPIN;
using namespace LTXC::PHX_DPS1::SEG1::CPIN;
using namespace LTXC::DCVAPI;
using namespace UTL;

static const int	MEM_SIZE								= 65536;	// In 4-byte word
static const int	TOTAL_FAIL_DATA							= 20;		// Max fail datalog lines
static const int	LINEAR_WRITE_COUNT						= 6;
static const int	LINEAR_START_ADDR[LINEAR_WRITE_COUNT]	= {200,  5000, 10000, 30000, 50000, 65530};
static const int	LINEAR_DATA_SIZE[LINEAR_WRITE_COUNT]	= {1000, 2000, 5000,  8000,  10000, 100  };

void
DPS1_DataMemTest::InitParams(const utl_IPinML& /*iPins*/)
{
   DCVAPI::DiagSupportAPI::GetCharParameter("Verbose",	verbose);
}

void
DPS1_DataMemTest::GetParams()
{
   DCVAPI::DiagSupportAPI::GetCharParameter("Verbose",	verbose);
}

LTXC::DCVAPI::DiagStatus DPS1_DataMemTest::Execute(const utl_IPinML& iPins)
{
   	PinML		allPins = UTL_GetPinMLFromPgid(iPins.GetPgid());

	GenericDlog::useRegistry(DPS1_ck_Registry);
	GenericDlog::DLogTestTitle("Data Memory Chk");

    bool status	=true;
    int  slot	=0;
	bool is_sim	= LTXC::Core::TesterBusIf().isSimMode();

	GetParams();

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());

   	PinGroupFilter filterPin(iPins, 16);
	SlotIPinMLMap PinMap(filterPin.SlotPinMLGroupMap());

	SlotIPinMLMap::iterator slotItr;
	for (slotItr = PinMap.begin(); slotItr!= PinMap.end(); slotItr++ )
	{
		int 		slot		= (*slotItr).first;
		utl_IPinML	slot_pins	= (*slotItr).second;
		char		message[128];

		sprintf(message, "Testing slot %d ...\n", slot);
		GenericDlog::DLogPassMessage(slot, 0, 0, message, "");

		Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));

		Core::RegisterBus &regBus(instr->getRegisterBusByIndex(/*segment*/1));
		reg.setRegisterBus(regBus);

		const Core::Resource rsrc(slot_pins.GetFilteredTesterBusResource());
		Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
		Core::Register &reg(hwc.getRegister());

		//********************************************************************
		// Initialize the data memory to 0
		//********************************************************************
		int zero_buff[MEM_SIZE] = {0};
		Cosmos::ArrayOfInt wrZeroData(zero_buff, MEM_SIZE, false);
		reg.write(MDAT_P, MDAT_P_SIZE_WE | MDAT_P_PTR_WE); 
		reg.dmaWrite(MDAT, wrZeroData);

		// Declare a memory space for data read back
		int	rd_buff[MEM_SIZE] = {0};
		Cosmos::ArrayOfInt readBackData(rd_buff, MEM_SIZE, false);

		//*******************************************************************
		// Start linear mode test
		//*******************************************************************

		// Write patterns to those assigned locations
		int		base_data = 0x00AA0000;
		for (int count = 0; count < LINEAR_WRITE_COUNT; count++)
		{
			int pattern_array[LINEAR_DATA_SIZE[count]];
			for (int n = 0; n < LINEAR_DATA_SIZE[count]; n++)
			{
				pattern_array[n] = base_data + n;
			}
			Cosmos::ArrayOfInt PatternData(pattern_array, LINEAR_DATA_SIZE[count], false);

			reg.write(MDAT_P, MDAT_P_SIZE_WE | MDAT_P_PTR_WE | LINEAR_START_ADDR[count]); 
			reg.dmaWrite(MDAT, PatternData);

			base_data += 0x00110000;
		}

		// Read back from data memory
		char	linear_str[128];

		base_data = 0x00AA0000;
		for (int count = 0; count < LINEAR_WRITE_COUNT; count++)
		{
#if (0)		// The wrapped around should happen on both read and write, it should not have addtional care.	- CWLEE
			if (LINEAR_START_ADDR[count] + LINEAR_DATA_SIZE[count] > MEM_SIZE)
			{
				int size = MEM_SIZE - LINEAR_START_ADDR[count];
				int linear_buff[size];
				Cosmos::ArrayOfInt LinearData(linear_buff, size, false);
				
				reg.write(MDAT_P, MDAT_P_SIZE_WE | MDAT_P_PTR_WE | LINEAR_START_ADDR[count]); 
				reg.dmaRead(MDAT, LinearData);

				int data_limit = TOTAL_FAIL_DATA;
				for (int n = 0; n < size; n++)
				{
					if (linear_buff[n] != (base_data + n))
					{
						sprintf(linear_str, "Linear read/write data mismatch at address=%d", LINEAR_START_ADDR[count] + n);	
						int  expect = base_data + n;
						GenericDlog::DLog(200 * (count + 1), slot, 0, linear_buff[n], expect, expect, expect, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX32, linear_str);
						data_limit--;
						if (data_limit == 0) break;
					}
				}

				start_size = LINEAR_DATA_SIZE[count] - size;
				int start_buff[start_size];
				Cosmos::ArrayOfInt StartData(start_buff, start_size, false);

				reg.write(MDAT_P, MDAT_P_SIZE_WE | MDAT_P_PTR_WE); 
				reg.dmaRead(MDAT, StartData);

				for (int n = 0; n < start_size; n++)
				{
					if (data_limit > 0)
					{
						if (start_buff[n] != (base_data + size + n))
						{
							sprintf(linear_str, "Linear read/write data mismatch at address=%d", n);	
							int  expect = base_data + size + n;
							GenericDlog::DLog(200 * count + 100, slot, 0, start_buff[n], expect, expect, expect, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX32, linear_str);
							data_limit--;
							if (data_limit == 0) break;
						}
					}
				}

			}
			else
#endif
			{
				int linear_buff[LINEAR_DATA_SIZE[count]];
				Cosmos::ArrayOfInt LinearData(linear_buff, LINEAR_DATA_SIZE[count], false);
					
				reg.write(MDAT_P, MDAT_P_SIZE_WE | MDAT_P_PTR_WE | LINEAR_START_ADDR[count]); 
				reg.dmaRead(MDAT, LinearData);

				int data_limit = TOTAL_FAIL_DATA;
				for (int n = 0; n < LINEAR_DATA_SIZE[count]; n++)
				{
					if ((linear_buff[n] & 0x0FFFFFF) != (base_data + n))
					{
						sprintf(linear_str, "Linear read/write data mismatch at address=%d", LINEAR_START_ADDR[count] + n);	
						int  expect = base_data + n;
						GenericDlog::DLog(200 * count + 100, slot, 0, (linear_buff[n] & 0x0FFFFFF), expect, expect, expect, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX32, linear_str);
						data_limit--;
						if (data_limit == 0) break;
					}
				}
			}
			base_data += 0x00110000;
		}
		//*******************************************************************
		// end of linear mode test
		//*******************************************************************


		//*******************************************************************
		// Start block mode test
		//*******************************************************************

		char block_str[128];

		//*************************************************
		// Case 1: Normal read/write
		//*************************************************
		reg.write(MDAT_P, 0);
		reg.write(MDAT_P, MDAT_P_SIZE_WE | MDAT_P_PTR_WE); 
		reg.dmaWrite(MDAT, wrZeroData);

		//**************************************************
		int start_chan  	= 0;
		int end_chan		= 15;
		int data_size		= 100;
		int start_address	= 250;
		int	memory_depth	= 4096;
		//**************************************************

		int block_size_1 = data_size * (end_chan - start_chan + 1);
		int block_buff_1[block_size_1];
		Cosmos::ArrayOfInt BlockData1(block_buff_1, block_size_1, false);
		for (int n = 0; n < block_size_1; n++)
		{
			block_buff_1[n] = 0x00AA0000 + n;
		}
				
		// Write data from address 250, and 100 data per channel
		reg.write(MDAT_P, MDAT_P_SIZE_WE | (data_size << MDAT_P_SIZE_OFFSET) |
						  MDAT_P_PTR_WE  | ((start_chan & 0xF) << 12) | (start_address & 0xFFF));
		reg.dmaWrite(MDAT, BlockData1);
		
		int	base = 0;
		for (int n = start_chan; n <= end_chan; n++)
		{
			int address = memory_depth * n + start_address;
			int read_buff[data_size];
			Cosmos::ArrayOfInt ReadData(read_buff, 100, false);
			
			reg.write(MDAT_P, MDAT_P_SIZE_WE | MDAT_P_PTR_WE | address);
			reg.dmaRead(MDAT, ReadData);

			int data_limit = TOTAL_FAIL_DATA;
			for (int m = 0; m < data_size; m++)
			{
				if ((read_buff[m] & 0x0FFFFFF) != (0x00AA0000 + base))
				{
					sprintf(block_str, "Block write & linear read back:case 1:address=%d", address + m);
					int  expect = 0x00AA0000 + base;
					GenericDlog::DLog(2000, slot, n, (read_buff[m] & 0x0FFFFFF), expect, expect, expect, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX32, block_str);
					data_limit--;
					if (data_limit == 0) break;
				}
				base++;
			}
		}

		int read_buff_1[block_size_1];
		Cosmos::ArrayOfInt ReadData1(read_buff_1, block_size_1, false);

		// read data from channel 3, address 250, and 100 data per channel
		reg.write(MDAT_P, MDAT_P_SIZE_WE | (data_size << MDAT_P_SIZE_OFFSET) | MDAT_P_PTR_WE | start_address);
		reg.dmaRead(MDAT, ReadData1);

		int data_limit = TOTAL_FAIL_DATA;
		for (int n = 0; n < block_size_1; n++)
		{
			if ((read_buff_1[n] & 0x0FFFFFF) != (0x00AA0000 + n))
			{
				sprintf(block_str, "Block write & block read back:case 1:address=%d", (n % data_size));
				int  expect = 0x00AA0000 + n;
				GenericDlog::DLog(2200, slot, start_chan + (n / data_size), (read_buff_1[n] & 0x0FFFFFF), expect, expect, expect, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX32, block_str);
				data_limit--;
				if (data_limit == 0) break;
			}
		}

		//***********************************************************************************************
		// Case 2: Write channel data over data memory depth(4096), expect wrapped around to address 0
		//***********************************************************************************************
		reg.write(MDAT_P, MDAT_P_SIZE_WE | MDAT_P_PTR_WE); 
		reg.dmaWrite(MDAT, wrZeroData);

		start_address = 4086;
		int block_size_2 = data_size * (end_chan - start_chan + 1);
		int block_buff_2[block_size_2];
		Cosmos::ArrayOfInt BlockData2(block_buff_2, block_size_2, false);
		for (int n = 0; n < block_size_2; n++)
		{
			block_buff_2[n] = 0x00BB0000 + n;
		}
				
		// Write to all the channels, start from adress 4086
		reg.write(MDAT_P, MDAT_P_SIZE_WE | (data_size << MDAT_P_SIZE_OFFSET) | MDAT_P_PTR_WE | start_address);
		reg.dmaWrite(MDAT, BlockData2);

		base = 0;
		for (int n = start_chan; n <= end_chan; n++)
		{
			int address = memory_depth * n;
			int read_buff[memory_depth];
			Cosmos::ArrayOfInt ReadData(read_buff, memory_depth, false);
			
			reg.write(MDAT_P, MDAT_P_SIZE_WE | MDAT_P_PTR_WE | address);
			reg.dmaRead(MDAT, ReadData);

			int data_limit = TOTAL_FAIL_DATA;

			for (int m = start_address; m < memory_depth; m++)
			{
				if ((read_buff[m] & 0x0FFFFFF) != (0x00BB0000 + base))
				{
					sprintf(block_str, "Block write & linear read back:case 2:address=%d", m);
					int  expect = 0x00BB0000 + base;
					GenericDlog::DLog(2400, slot, n, (read_buff[m] & 0x0FFFFFF), expect, expect, expect, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX32, block_str);
					data_limit--;
					if (data_limit == 0) break;
				}
				base++;
			}
			for (int m = 0; m < data_size - (memory_depth - start_address); m++)
			{
				if (read_buff[m] != (0x00BB0000 + base))
				{
					sprintf(block_str, "Block write & linear read back:case 2:address=%d", m);
					int  expect = 0x00BB0000 + base;
					GenericDlog::DLog(2400, slot, n, (read_buff[m] & 0x0FFFFFF), expect, expect, expect, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX32, block_str);
					data_limit--;
					if (data_limit == 0) break;
				}
				base++;
			}
		}

		int read_buff_2[block_size_2];
		Cosmos::ArrayOfInt ReadData2(read_buff_2, block_size_2, false);

		reg.write(MDAT_P, MDAT_P_SIZE_WE | (data_size << MDAT_P_SIZE_OFFSET) | MDAT_P_PTR_WE | start_address);
		reg.dmaRead(MDAT, ReadData2);

		data_limit = TOTAL_FAIL_DATA;
		for (int n = 0; n < block_size_2; n++)
		{
			if (read_buff_2[n] != (0x00BB0000 + n))
			{
				sprintf(block_str, "Block write & block read back:case 2:address=%d", (n % data_size));
				int  expect = 0x00BB0000 + n;
				GenericDlog::DLog(2600, slot, (n / data_size), (read_buff_2[n] & 0x0FFFFFF), expect, expect, expect, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX32, block_str);
				data_limit--;
				if (data_limit == 0) break;
			}
		}

		//*************************************************************************************
		// Case 3: Write data over the channel 15, expect wrapped around to channel 0
		//*************************************************************************************
		reg.write(MDAT_P, 0);
		reg.write(MDAT_P, MDAT_P_SIZE_WE | MDAT_P_PTR_WE); 
		reg.dmaWrite(MDAT, wrZeroData);

		start_address = 100;
		start_chan = 3;
		int block_size_3 = data_size * ((end_chan - start_chan + 1) + 1);
		int block_buff_3[block_size_3];
		Cosmos::ArrayOfInt BlockData3(block_buff_3, block_size_3, false);
		for (int n = 0; n < block_size_3; n++)
		{
			block_buff_3[n] = 0x00CC0000 + n;
		}
		reg.write(MDAT_P, MDAT_P_SIZE_WE | (data_size << MDAT_P_SIZE_OFFSET) |
						  MDAT_P_PTR_WE  | ((start_chan & 0xF) << 12) | (start_address & 0xFFF));
		reg.dmaWrite(MDAT, BlockData3);
		
		base = 0;
		for (int n = start_chan; n <= end_chan; n++)
		{
			int address = memory_depth * n + start_address;
			int read_buff[data_size];
			Cosmos::ArrayOfInt ReadData(read_buff, data_size, false);
			
			reg.write(MDAT_P, MDAT_P_SIZE_WE | MDAT_P_PTR_WE | address);
			reg.dmaRead(MDAT, ReadData);

			int data_limit = TOTAL_FAIL_DATA;
			for (int m = 0; m < data_size; m++)
			{
				if ((read_buff[m] & 0x0FFFFFF) != (0x00CC0000 + base))
				{
					sprintf(block_str, "Block write & linear read back:case 3:address=%d", m);
					int  expect = 0x00CC0000 + base;
					GenericDlog::DLog(2800, slot, n, (read_buff[m] & 0x0FFFFFF), expect, expect, expect, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX32, block_str);
					data_limit--;
					if (data_limit == 0) break;
				}
				base++;
			}
		}

		// Check the channel zero data
		{
			int address = start_address;
			int read_buff[data_size];
			Cosmos::ArrayOfInt ReadData(read_buff, data_size, false);
			
			reg.write(MDAT_P, MDAT_P_SIZE_WE | MDAT_P_PTR_WE | address);
			reg.dmaRead(MDAT, ReadData);

			int data_limit = TOTAL_FAIL_DATA;
			for (int m = 0; m < data_size; m++)
			{
				if ((read_buff[m] & 0x0FFFFFF) != (0x00CC0000 + base))
				{
					sprintf(block_str, "Block write & linear read back:case 3:address=%d", m);
					int  expect = 0x00CC0000 + base;
					GenericDlog::DLog(2800, slot, 0, (read_buff[m] & 0x0FFFFFF), expect, expect, expect, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX32, block_str);
					data_limit--;
					if (data_limit == 0) break;
				}
				base++;
			}
		}

		int read_buff_3[block_size_3];
		Cosmos::ArrayOfInt ReadData3(read_buff_3, block_size_3, false);

		reg.write(MDAT_P, MDAT_P_SIZE_WE | (data_size << MDAT_P_SIZE_OFFSET) |
						  MDAT_P_PTR_WE  | ((start_chan & 0xF) << 12) | (start_address & 0xFFF));
		reg.dmaRead(MDAT, ReadData3);

		data_limit = TOTAL_FAIL_DATA;
		for (int n = 0; n < block_size_3; n++)
		{
			if ((read_buff_3[n] & 0x0FFFFFF) != (0x00CC0000 + n))
			{
				sprintf(block_str, "Block write & block read back:case 3:address=%d", (n % data_size));
				int expect	= 0x00CC0000 + n;
				int	chan	= start_chan + n / data_size;
				if (chan > end_chan) chan = 0;
				GenericDlog::DLog(2600, slot, chan, (read_buff_3[n] & 0x0FFFFFF), expect, expect, expect, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX32, block_str);
				data_limit--;
				if (data_limit == 0) break;
			}
		}

		//*******************************************************************
		// end of block mode test
		//*******************************************************************
	}	// slotIter


	return  DCVAPI::DIAGSTATUS_PASS;

}; // end DPS1_DutIOTest::Execute()
