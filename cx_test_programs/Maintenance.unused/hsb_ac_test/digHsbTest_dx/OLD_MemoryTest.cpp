// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

#include "StdAfx.h"
#include "TestExecApi.h"
#include "digHsbTest.h"
#include "DspHsbCommon.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern void DigHsbReadFromBus (UINT ,UINT ,ULONG ,ULONG ,USHORT *);
extern "C" TESTAPP_API void MemoryTest() 
{   // 
//{ TestScape Parameters Auto Generated
    int maxFailCount = GetParmInt ("FAIL COUNT");
    BOOL  doubleRead = GetParmBool ("Double Read");
//} TestScape Parameters

// Start writing your test function here.
	//int slot = tester->GetModeVarInt("SLOT");
	//int slot = tester->GetParmInt("SLOT");
	int slot = GetSlotNumber(DIGHSB);
	//if ( !(slot && g_initialized) )
    //return;
	int chan = tester->GetParmInt("CHANNEL");
	bool DlogAll = tester->GetParmBool("DLOG_ALL");
	bool sixteenBits = tester->GetParmBool("Sixteen_Bits");
	bool complexData = tester->GetParmBool("Complex_Data");
	bool inc = tester->GetParmBool("INC");;
	int failCount = 0;

	CString chStr;
	CString str;
	CString dStr;
	chStr = "Channel 1 ";
	dStr  = "Single Read";

   	int N = 8*1024*1024;
	//ULONG N = 10;
	UINT StartAddr = 0;
	UINT ErrCount  = 0;
	unsigned short *waveArray		= new unsigned short[N];
	unsigned short *ReadwaveArray	= new unsigned short[N];
	unsigned short *CompwaveArray	= new unsigned short[N];
	
	unsigned long *waveArray32		= new unsigned long[N];
	unsigned long *ReadwaveArray32	= new unsigned long[N];
	unsigned long *CompwaveArray32	= new unsigned long[N];
	
	if (chan == 2)
	{
		chStr = "Channel 2 ";
	}

	dighsb->WriteRegister(slot, DIGHSB_MEM_ADDR_H ,  0);
	dighsb->WriteRegister(slot, DIGHSB_MEM_ADDR_L ,  0);

	unsigned int k = 0;
	N	= 10;
	int readN = N;
	for(k = 0; k< N; k++)
	{
		if(sixteenBits == true)
		{
			if(k % 2 == 0)
			{
				waveArray[k] = 0x3AAA & 0x3FFF;//0x3555;  
			}
			else
			{
				waveArray[k] = 0x3555 & 0x3FFF;  //
			}
		}	
		else
		{
			if(k % 2 == 0)
			{
				waveArray32[k] = 0x3AAAA; //0xAAAA4000  ;//0x0003FFFF;//0x3555;  
			}
			else
			{
				waveArray32[k] = 0x35555; //;0x55558000 ;//& 0x0003FFFF;  //
			}
		}
	}
//while(true)
//{
//	dighsb->Load16BitData(slot, chan, StartAddr, 8, complexData, waveArray,  1); 
//	//dighsb->Load32BitData(slot, chan, StartAddr, 16, complexData, waveArray32, 1); 
//}
//while(true)
//{
//	//dighsb->ReadBinary32BitDataByAddress(slot, chan, StartAddr, 16, ReadwaveArray32,complexData);
//	dighsb->ReadBinary16BitDataByAddress(slot, chan, StartAddr, 8, ReadwaveArray,complexData);
//}

	if(sixteenBits == true)
	{
		dighsb->Load16BitData(slot, chan, StartAddr, N, complexData, waveArray,  inc); 
		// Does this api need to change?
		dighsb->ReadBinary16BitDataByAddress(slot, chan, StartAddr, readN, ReadwaveArray,complexData);
		for(k = 0; k<N; k++)
		{
			CompwaveArray[k] = waveArray[k] - ReadwaveArray[k];
			if(DlogAll == true)
			{
				str.Format("%s%s0x%x ",chStr,"Memory Test - @ Addr: ", k);
				tester->DLog(AUTONUM,str,ReadwaveArray[k],waveArray[k],waveArray[k],U_HEX16);
				//tester->DLog(AUTONUM,str,readDataMem,0x1234,0x1234,U_HEX16);
				tester->DLog(AUTONUM,str,CompwaveArray[k],0x0000,0x0000,U_HEX16);
				if(CompwaveArray[k] != 0)
				{
					ErrCount++;
				}
				else;
			}
			else
			{
				if(CompwaveArray[k] != 0)
				{
					str.Format("%s%s0x%x ",chStr,"Memory Test - @ Addr: ", k);
					tester->DLog(AUTONUM,str,ReadwaveArray[k],waveArray[k] & 0xF,waveArray[k] & 0xF,U_HEX16);
					tester->DLog(AUTONUM,str,CompwaveArray[k],0x0000,0x0000,U_HEX16);
					ErrCount++;
				}
			}
		}
	}
	else
	{
		dighsb->Load32BitData(slot, chan, StartAddr, N, complexData, waveArray32, inc); 
		dighsb->ReadBinary32BitDataByAddress(slot, chan, StartAddr, readN, ReadwaveArray32,complexData);
		for(k = 0; k<N; k++)
		{
			CompwaveArray32[k] = waveArray32[k] - ReadwaveArray32[k];
			if(DlogAll == true)
			{
				str.Format("%s%s0x%x ",chStr,"Memory Test - @ Addr: ", k);
				tester->DLog(AUTONUM,str,ReadwaveArray32[k],waveArray32[k],waveArray32[k],U_HEX16);
				//tester->DLog(AUTONUM,str,readDataMem,0x1234,0x1234,U_HEX16);
				tester->DLog(AUTONUM,str,CompwaveArray32[k],0x00000,0x00000,U_HEX16);
				if(CompwaveArray32[k] != 0)
				{
					ErrCount++;
				}
				else;
			}
			else
			{
				if(CompwaveArray32[k] != 0)
				{
					str.Format("%s%s0x%x ",chStr,"Memory Test - @ Addr: ", k);
					tester->DLog(AUTONUM,str,ReadwaveArray32[k],waveArray[k] & 0xF,waveArray32[k] & 0xF,U_HEX16);
					tester->DLog(AUTONUM,str,CompwaveArray32[k],0x00000,0x00000,U_HEX16);
					ErrCount++;
				}
			}
		}
	}
	delete [] waveArray;
	delete [] ReadwaveArray;
	delete [] CompwaveArray;
	delete [] waveArray32;
	delete [] ReadwaveArray32;
	delete [] CompwaveArray32;
	str.Format("%s Fail Count", chStr);
	tester->DLog(AUTONUM,str,ErrCount,0,0,U_INT);
}
/*

///--------Read memory using peak poke
        
        //-- Read wave data from memory:
        

        //-- Select mem to bif flow
        set dighsb dig_chan ltx_internal_use_only reg (HSB_MEM_FLOW + dig_mem_offset) to 0

        //-- Set starting address:
        set dighsb dig_chan ltx_internal_use_only reg (HSB_MEM_ADDR_H + dig_mem_offset) to dig_addr_h
        set dighsb dig_chan ltx_internal_use_only reg (HSB_MEM_ADDR_L + dig_mem_offset) to dig_addr_l

        if use_avg then

            i_samples = 0   
            l_samples = 0
            for i = 1 to unsigned (dig_N) do
                read dighsb dig_chan ltx_internal_use_only reg (HSB_MEM_DATA_IH + dig_mem_offset) into ih_data
                read dighsb dig_chan ltx_internal_use_only reg (HSB_MEM_DATA_IL + dig_mem_offset) into il_data
                read dighsb dig_chan ltx_internal_use_only reg (HSB_MEM_DATA_QH + dig_mem_offset) into qh_data
                read dighsb dig_chan ltx_internal_use_only reg (HSB_MEM_DATA_QL + dig_mem_offset) into ql_data
                l_sample = 0
                l_sample = (((lword (ih_data)) << 20) & 0xfff0_0000)             -- 16 bits
                l_sample = (((lword (il_data)) <<  4) & 0x000c_0000) | l_sample  --  2 bits
                l_sample = (((lword (qh_data)) <<  2) & 0x0003_fffc) | l_sample  -- 16 bits
                l_sample = (((lword (ql_data)) >> 14) & 0x0000_0003) | l_sample  --  2 bits
                l_samples[i] = l_sample
            endfor
            i_samples = integer (l_samples)
            f_samples = (float (i_samples) / (2.^17)) / float (num_avg)  -- note: the sum is Fix_27_18
 
           wait (1us) --<-- break here

        else

            w_samples = 0
            for i = 0 to (dig_leng - 1) do
                read dighsb dig_chan ltx_internal_use_only reg (HSB_MEM_DATA_IH + dig_mem_offset) into w_samples[i+1]
                -- 16 bit signed, i.e. "short"
            endfor

            -- cast word array to short array:
            s_samples = short (w_samples[1:N])

            -- convert short array to float array:
            f_samples = float (s_samples) / 32768.0

        endif

    endi*/
