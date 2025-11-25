// --------------------------------------------------------------------------------------------------------------------
//  Revision History
//    Date     Author      Description
//   031004   McFarland    New file.
//   102306   Kasiecki     Working test with large change
//   012108   Kasiecki     New test for firmware V40 and later; use rest in Factory Test Mode only
// --------------------------------------------------------------------------------------------------------------------
//
// Hardware Details: DIGHSB needs 16 MB x 18bit of RAM for storage of digitized input waveforms.  This RAM 
// is a RLDRAM II device made by Micron Technology Inc.  The 16 MB x 18 bit is stored in a 8 MB x 36 bit RAM device.
// The device datasheet is available on the DIGHSB Project website.
//
// Implementation:  
// The short memory test generates walking ones and walking zeros patterns across the address and data lines to
// confirm that all interconnects are present and functional.
// First, it writes all the addresses in order from first (0x000000) to last (0x400000).
// Then it reads all the locations and verifies that the data read is the data written.
// Second, it writes all the addresses in reverse order from last to first.
// Then it reads all the locations and verifies that the data read is the data written.
//
// For the data lines, it writes all zeros, walks a one through the data bits, then reads back to verify
// Then it writes all ones, walks a zero through the data bits, then reads back to verify
// 
// Both tests target bits stuck at 1, stuck at 0 or shorted together
//
// The long memory test exercises each memory location using selected data patterns to confirm each memory cell.
//
// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

#include <string.h> 
#include <stdlib.h>
#include <math.h>
#include <stdio.h>
#include "TestExecApi.h"
#include "DigHsbChecker.h"
#include <time.h>                     // Using time to seed the random number generator

#ifdef OLD_DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#define MEMORY_SIZE 2^23-1
#define DIGHSB_MEMSIZE    (1024 * 1024 * 16)
#define DIGHSB_MEMSIZE_1K (1024)

USHORT getData(UINT index);		// Combine later into getAddressOrData()
ULONG get32Data(UINT index);		// Combine later into getAddressOrData()
ULONG getAddress(UINT index);

//----------------------------------------------------------------------------------------------------
//
// DIGHSB_MemoryTest -- Test the memory.  See above for detail.
//
//----------------------------------------------------------------------------------------------------

extern "C" TESTAPP_API CCV_STATE DIGHSB_MemoryTest(void)
{
  char       buff[128];
  UINT       addressIndex,dataIndex;
  const UINT numAddressBits = 23;
  const UINT numDataBusBits = 16;	// Memory has 36 data bits, DIGHSB has 16-bit bus
  ULONG      address;			// data variable may become a ULONG later
  USHORT     data, readData;
  const char*      MemoryTestName = "DIGHSB Memory Test";

  UINT       slot = GetSlotNumber();
  if (!g_initialized)
    return CCV_NOT_RUN;

  tester->DLogTestTitle(MemoryTestName);

  //addition variable for new firmware--------------------
  USHORT *dataPattern    = new USHORT[DIGHSB_MEMSIZE];
  USHORT *readPattern    = new USHORT[DIGHSB_MEMSIZE];
  USHORT *readNewData    = new USHORT[4];
  int stepAddress	 = 256*1024; //256k
  int startCount         = 0;
  int stopCount          = 0;
  int n                  = 0;
  //-----------------------------------------------------

  // UINT maxFails = tester->GetModeVarInt("MaxFailures");
  // BOOL stopOnError = tester->GetGParmBool("StopOnError");
  BOOL extendedMode = tester->GetGParmBool("FactoryTestMode");
  BOOL testChan1, testChan2;

  testChan1 = tester->GetGParmBool("TestChannel1");
  testChan2 = tester->GetGParmBool("TestChannel2");

  dighsb->BoardInit(slot);
  dighsb->SetClock(slot,DIGHSB_CLKSEL_DDS, 50e6);
  dighsb->SelectClock(slot,DIGHSB_CLKSEL_DDS);

  bool testPassed = true;
  for (int channel = 1; channel <= 2; channel++)
  {
    UINT channelPassed = 1;
    if (((channel == 1) && testChan1) || ((channel == 2) && testChan2))
    {
        if (dighsb->ReadInterfaceFpgaRev(slot) < 40) //old firmware 30 or before
        {
                DigHsbDisableBurstRead(slot,channel);
		// Verify address lines
		// Write unique data
		for(addressIndex = 0; addressIndex <= numAddressBits; addressIndex++)
		{
			address = getAddress(addressIndex);
			data = addressIndex;
			dighsb->Load16BitData(slot, channel, address, 1, FALSE, &data, 0);
		}
		// Read back to verify
		for(addressIndex = 0; addressIndex <= numAddressBits; addressIndex++)
		{
			address = getAddress(addressIndex);
                        dighsb->ReadBinary16BitDataByAddress(slot, channel, address, 1, &readData, FALSE);
			sprintf(buff,"  Testing address bit %d",addressIndex);
			channelPassed &= tester->DLog(addressIndex ? DIGHSBCK_AUTONUM : abs(DIGHSBCK_AUTONUM), buff, readData, addressIndex, addressIndex, U_HEX16, NULL, slot, channel);
		}//endfor loop

		// Now reverse the address bit order
		for(addressIndex = numAddressBits; addressIndex >= 0; addressIndex--)
		{
			address = getAddress(addressIndex);
			data = addressIndex;
			dighsb->Load16BitData(slot, channel, address, 1, FALSE, &data, 0);
			if(addressIndex == 0)	// Doesn't exit naturally - 0 gets decremented to 0xFFFFFFFF and goes on
				break;		// infinitely since addressIndex is always at least 0 (as a UINT)
		}
		// Read back to verify
		for(addressIndex = numAddressBits; addressIndex >= 0; addressIndex--)
		{
			address = getAddress(addressIndex);
			dighsb->ReadBinary16BitDataByAddress(slot, channel, address, 1, &readData,FALSE);
			sprintf(buff,"  Testing address bit %d",addressIndex);
			channelPassed &= tester->DLog(DIGHSBCK_AUTONUM, buff, readData, addressIndex, addressIndex, U_HEX16, NULL, slot, channel);
			if(addressIndex == 0)	// Doesn't exit naturally - 0 gets decremented to 0xFFFFFFFF and goes on
				break;		// infinitely since addressIndex is always at least 0 (as a UINT)
		}//endfor loop addressIndex

		// Verify data lines
		// Write all zeros, then walk a one through the data bits at a given address, read back to verify
		if (dighsb->ReadInterfaceFpgaRev(slot) < 30)
		{
			for(dataIndex = 0; dataIndex <= numDataBusBits; dataIndex++)
			{
				address = 0;
				data = 0x0000;
				dighsb->Load16BitData(slot, channel, address, 1, FALSE,&data, 0);

				data = getData(dataIndex);
				dighsb->Load16BitData(slot, channel, address, 1, FALSE, &data, 0);
				dighsb->ReadBinary16BitDataByAddress(slot, channel, address, 1, &readData,FALSE);
				sprintf(buff,"  Testing data bit %d, walking ones", dataIndex);
				channelPassed &= tester->DLog(DIGHSBCK_AUTONUM, buff, readData, data, data, U_HEX16, NULL, slot, channel);
			}//endfor

			// Write all ones, then walk a zero through the data bits at a given address, read back to verify
			for(dataIndex = 0; dataIndex <= numDataBusBits; dataIndex++)
			{
				address = 0;
				data = 0xFFFF;
				dighsb->Load16BitData(slot, channel, address, 1, FALSE, &data, 0);

				// Determine data - walk a zero
				if(dataIndex)
					data &= ~(1 << (dataIndex - 1));
				dighsb->Load16BitData(slot, channel, address, 1, FALSE, &data, 0);
				dighsb->ReadBinary16BitDataByAddress(slot, channel, address, 1, &readData,FALSE);
				sprintf(buff,"  Testing data bit %d, walking zeros", dataIndex);
				channelPassed &= tester->DLog(DIGHSBCK_AUTONUM, buff, readData, data, data, U_HEX16, NULL, slot, channel);
			}//endfor
		}//endif 

		else  // Complex verification of all bits - for firmware V30 and on
		{
			ULONG data32, readData32[2];
			// Write all zeros, then walk a one through the data bits at a given address, read back to verify
			// The driver uses a 32-bit register for an 18-bit bus, and the data is in the 18 MSBs
			for(int dataIndex32 = 0; dataIndex32 < 18; dataIndex32++)
			{
				address = 0;
				data32 = 0x00000000;
				dighsb->Load32BitData(slot, channel, address, 2, TRUE, &data32, 0);

				data32 = get32Data(dataIndex32);
				dighsb->Load32BitData(slot, channel, address, 2, TRUE, &data32, 0);
				dighsb->ReadBinary32BitDataByAddress(slot, channel, address, 2, readData32, TRUE);
				sprintf(buff,"  Testing complex data bit %d, walking ones",addressIndex);
				channelPassed &= tester->DLog(DIGHSBCK_AUTONUM, buff, (double)readData32[0], (double)data32, (double)data32, U_HEX32, NULL, slot, channel);
			}//endfor

			// Write all ones, then walk a zero through the data bits at a given address, read back to verify
			// The driver uses a 32-bit register for an 18-bit bus, and the data is in the 18 MSBs
			for(int dataIndex32 = 0; dataIndex32 < 18; dataIndex32++)
			{
				address = 0;
				data32 = 0x0003FFFF;
				dighsb->Load32BitData(slot, channel, address, 2, TRUE, &data32, 0);

				// Determine data - walk a zero
				if(dataIndex32)
					data32 &= ~(1 << (dataIndex32 - 1));
				dighsb->Load32BitData(slot, channel, address, 2, TRUE, &data32, 0);
				dighsb->ReadBinary32BitDataByAddress(slot, channel, address, 2, readData32, TRUE);
				sprintf(buff,"  Testing complex data bit %d, walking zeros",addressIndex);
				channelPassed &= tester->DLog(DIGHSBCK_AUTONUM, buff, (double)(readData32[0] & 0x0003FFFF), (double)data32, (double)data32, U_HEX32, NULL, slot, channel);
			}//endfor
		}//endelse
                DigHsbEnableBurstRead(slot,channel);
	  }//enif firmware old version

	//-----NEW FIRMWARE START HERE-------------------------------------------------
	else  //new firmware V40 or above
	{
		int failCount = 0;
		//NewFirmware memTest will be insert here
		// Verify address lines
		// Write unique data
		for(addressIndex = 0; addressIndex <= numAddressBits; addressIndex++)
		{
			if((addressIndex == 1) || (addressIndex == 2))		// Address must be multiple of 4
				continue;
			address = getAddress(addressIndex);
			data = addressIndex;
			dighsb->Load16BitData(slot, channel, address, 4, FALSE, &data, 1);
		}
		// Read back to verify
		for(addressIndex = 0; addressIndex <= numAddressBits; addressIndex++)
		{
			if((addressIndex == 1) || (addressIndex == 2))		// Address must be multiple of 4
				continue;
			address = getAddress(addressIndex);
                        dighsb->ReadBinary16BitDataByAddress(slot, channel, address, 4, readNewData, FALSE);
			sprintf(buff,"Testing address bit %d",addressIndex);
			bool testPassed = tester->DLog(addressIndex ? DIGHSBCK_AUTONUM : abs(DIGHSBCK_AUTONUM), buff, readNewData[0], addressIndex, addressIndex, U_HEX16, NULL, slot, channel);
			channelPassed &= testPassed;
			if (!testPassed) {
				failCount++;
			}
		}

		// Now reverse the address bit order
		for(addressIndex = numAddressBits; addressIndex >= 0; addressIndex--)
		{
			if((addressIndex == 1) || (addressIndex == 2))		// Address must be multiple of 4
				continue;
			address = getAddress(addressIndex);
			data = addressIndex;
			dighsb->Load16BitData(slot, channel, address, 4, FALSE, &data, 1);
			if(addressIndex == 0)	// Doesn't exit naturally - 0 gets decremented to 0xFFFFFFFF and goes on
				break;		// infinitely since addressIndex is always at least 0 (as a UINT)
		}
		// Read back to verify
		for(addressIndex = numAddressBits; addressIndex >= 0; addressIndex--)
		{
			if((addressIndex == 1) || (addressIndex == 2))		// Address must be multiple of 4
				continue;
			address = getAddress(addressIndex);
                        dighsb->ReadBinary16BitDataByAddress(slot, channel, address, 4, readNewData, FALSE);
			sprintf(buff,"  Testing address bit %d",addressIndex);
			bool testPassed = tester->DLog(DIGHSBCK_AUTONUM, buff, readNewData[0], addressIndex, addressIndex, U_HEX16, NULL, slot, channel);
			channelPassed &= testPassed;
			if (!testPassed) {
				failCount++;
			}
			if(addressIndex == 0)	// Doesn't exit naturally - 0 gets decremented to 0xFFFFFFFF and goes on
				break;		// infinitely since addressIndex is always at least 0 (as a UINT)
		}

		// Verify data lines
		// Write all zeros, then walk a one through the data bits at a given address, read back to verify
		for(dataIndex = 0; dataIndex <= numDataBusBits; dataIndex++)
		{
			address = 0;
			data = 0x0000;
			dighsb->Load16BitData(slot, channel, address, 4, FALSE, &data, 0);

			data = getData(dataIndex);
			dighsb->Load16BitData(slot, channel, address, 4, FALSE, &data, 0);
                        dighsb->ReadBinary16BitDataByAddress(slot, channel, address, 4, readNewData, FALSE);
			sprintf(buff,"  Testing data bit %d, walking ones", dataIndex);
			bool testPassed = tester->DLog(DIGHSBCK_AUTONUM, buff, readNewData[0], data, data, U_HEX16, NULL, slot, channel);
			channelPassed &= testPassed;
			if (!testPassed) {
				failCount++;
			}
		}

		// Write all ones, then walk a zero through the data bits at a given address, read back to verify
		for(dataIndex = 0; dataIndex <= numDataBusBits; dataIndex++)
		{
			address = 0;
			data = 0xFFFF;
			dighsb->Load16BitData(slot, channel, address, 4, FALSE,&data, 0);

			// Determine data - walk a zero
			if(dataIndex)
				data &= ~(1 << (dataIndex - 1));
			dighsb->Load16BitData(slot, channel, address, 4, FALSE, &data, 0);
                        dighsb->ReadBinary16BitDataByAddress(slot, channel, address, 4, readNewData, FALSE);
			sprintf(buff,"Data bit %d, walking zeros", dataIndex);
			bool testPassed = tester->DLog(DIGHSBCK_AUTONUM, buff, readNewData[0], data, data, U_HEX16, NULL, slot, channel);
			channelPassed &= testPassed;
			if (!testPassed) {
				failCount++;
			}
		}

		// Run this portion of the test in factory test mode only
		if(extendedMode)
		{
			//Load alternate pattern
			for(addressIndex = 0; addressIndex <(int)(DIGHSB_MEMSIZE/4); addressIndex++)
			{
				address = addressIndex * 4 ;
				dataPattern[address +0] = 0xFFFF;						
				dataPattern[address +1] = 0xAAAA;  
				dataPattern[address +2] = 0x5555; 
				dataPattern[address +3] = 0x0000;
			}
			//Load 8M pattern to memory
			stepAddress = 256*1024;
			dighsb->Load16BitData(slot, channel, 0, (DIGHSB_MEMSIZE / 2), FALSE, dataPattern, 1);
			for(addressIndex = 0; addressIndex <(DIGHSB_MEMSIZE / 2); addressIndex+=stepAddress)
			{
   				//Read back to verify, increase address location and decrease length read back
				dighsb->ReadBinary16BitDataByAddress(slot, channel, addressIndex, (DIGHSB_MEMSIZE-  addressIndex), readPattern, FALSE);   
				stopCount = (DIGHSB_MEMSIZE / 2) - addressIndex; 
				for(n = startCount; n<stopCount; n++)
				{
					sprintf(buff," DIGHSB Ch.%d WROTE= 0x%x READ= 0x%x ReadCount=%d",channel,dataPattern[n],readPattern[n],n );
					if(dataPattern[n+addressIndex] != readPattern[n])
					{
						failCount++;
						sprintf(buff, "ReadCount=%d",n );
						channelPassed &= tester->DLog(TR_NO_INT, "Alternate pattern", readPattern[n],
							dataPattern[n+addressIndex], dataPattern[n+addressIndex], U_HEX16, buff, slot,channel);
					}//enif fail condition
				}//endfor read compare
			}//endfor each addressIndex Read

			//Load diff pattern
 			for(addressIndex = 0; addressIndex <(int)(DIGHSB_MEMSIZE/4); addressIndex++)
			{
				address = addressIndex * 4 ;
				dataPattern[address +0] = 0x5555;						
				dataPattern[address +1] = 0xFFFF;  
				dataPattern[address +2] = 0x0000; 
				dataPattern[address +3] = 0xAAAA;
			}
			//Load 8M pattern to memory
			dighsb->Load16BitData(slot, channel, 0, (DIGHSB_MEMSIZE / 2), FALSE, dataPattern, 1);
			for(addressIndex = 0; addressIndex < (DIGHSB_MEMSIZE / 2); addressIndex+=stepAddress)
			{
   				//Read back to verify, increase address location and decrease length read back
				dighsb->ReadBinary16BitDataByAddress(slot, channel, addressIndex, (DIGHSB_MEMSIZE - addressIndex), readPattern, FALSE);   
				stopCount = (DIGHSB_MEMSIZE / 2) - addressIndex; 
				for(n = startCount; n<stopCount; n++)
				{
					sprintf(buff," DIGHSB Ch.%d WROTE= 0x%x READ= 0x%x ReadCount=%d",channel,dataPattern[n],readPattern[n],n );
					if(dataPattern[n+addressIndex] != readPattern[n])
					{
						failCount++;
						sprintf(buff, "ReadCount=%d",n );
						channelPassed &= tester->DLog(TR_NO_INT, "Diff pattern", readPattern[n],
							dataPattern[n+addressIndex], dataPattern[n+addressIndex], U_HEX16, buff, slot,channel);
					}//enif fail condition
				}//endfor read compare
			}//endfor each addressIndex Read	

			//Read back with small adress index
			stepAddress = 4 ;//4 address index
			for(addressIndex = 0; addressIndex <(int)(DIGHSB_MEMSIZE_1K/4); addressIndex+=stepAddress)
			{
   				//Read back to verify, increase address location and decrease length read back
				dighsb->ReadBinary16BitDataByAddress(slot, channel, addressIndex, (((int)DIGHSB_MEMSIZE_1K/4) - addressIndex), readPattern, FALSE);   
				stopCount = (int)(DIGHSB_MEMSIZE_1K/4) - addressIndex; 
				for(n = startCount; n<stopCount; n++)
				{
					sprintf(buff," DIGHSB Ch.%d WROTE= 0x%x READ= 0x%x ReadCount=%d",channel,dataPattern[n],readPattern[n],n );
					if(dataPattern[n+addressIndex] != readPattern[n])
					{
						failCount++;
						sprintf(buff, "ReadCount=%d",n );
						channelPassed &= tester->DLog(TR_NO_INT, "Readback", readPattern[n],
							dataPattern[n+addressIndex], dataPattern[n+addressIndex], U_HEX16, buff, slot,channel);
					}//enif fail condition
				}//endfor read compare
			}//endfor each addressIndex Read
		}//endif extended mode
		channelPassed &= tester->DLog(DIGHSBCK_AUTONUM, "DIGHSB Memory Test", failCount, 0, 0, U_INT, "fail count", slot, channel);

	}//endelse new firmware
    }//endif channel condition

    testPassed &= channelPassed;

  }//endfor loop channel

  delete []dataPattern;
  delete []readPattern;
  delete []readNewData;
  g_testPassed &= testPassed;
  return testPassed ? CCV_PASSED : CCV_FAILED;
}
//====OLD firmware function=====================================
USHORT getData(UINT index)
{
  USHORT result;

  if(!index)
    return 0;
  else
  {
    result = (USHORT)pow(2.0, (double)(index - 1));
    return result;
  }
}
//--------------------------
ULONG get32Data(UINT index)
{
  ULONG result;

  if(!index)
    return 0;
  else
  {
    result = (ULONG)pow(2.0, (double)(index - 1));
    return result;
  }
}
//--------------------------
ULONG getAddress(UINT index)
{
  ULONG result;

  if(!index)
    return 0;
  else
  {
    result = (ULONG)pow(2.0, (double)(index - 1));
    return result;
  }
}

//ULONG getAddressOrData(UINT index)
//{
//  if(!index)
//    return 0;
//  else
//    return(pow(2, index - 1));
//}
//=====End of old firmware function==================================
