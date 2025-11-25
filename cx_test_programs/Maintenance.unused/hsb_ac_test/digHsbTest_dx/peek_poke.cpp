#include "StdAfx.h"
#include "digHsbTest.h"
	#define HSB_MEM_ADDR_H  0x02  //-- starting address
	#define HSB_MEM_ADDR_L  0x03
	#define HSB_MEM_LENG_H  0x04  //-- pattern length
	#define HSB_MEM_LENG_L  0x05
	
	#define	HSB_MEM_DATA_IH  0x06
	#define	HSB_MEM_DATA_IL  0x07
	#define HSB_MEM_DATA_QH  0x08
	#define	HSB_MEM_DATA_QL  0x09

	#define HSB_MEM_ARM      0x0a  //-- arm
	#define HSB_MEM_ECHO     0x0c  //-- echo clock capture
	#define HSB_MEM_DELAY    0x0d  //-- data delay line
	#define HSB_MEM_FLOW     0x0f  //-- flow switch (BIF<->MEM vs. DSP<->MEM)
	#define HSB_MEM_LOOP     0x14  //-- loop count (0 means infinite)
	#define HSB_MEM_START    0x1a  //-- start
	#define HSB_MEM_STOP     0x1b  //-- stop
	#define HSB_MEM_FIFORST  0x1d  //-- fifo reset
	#define HSB_MEM_FFLRST   0x1e  //-- fifo flags reset
	#define HSB_MEM_FFLREG   0x1f  //-- fifo flags register (sticky)

	#define HSB_MEM_CH1_OFFSET 0x0180
    #define HSB_MEM_CH2_OFFSET 0x01c0
	#define HSB_DSP_CH1_OFFSET 0x100
    #define HSB_DSP_CH2_OFFSET 0x140


	STEPREG dig_mem_offset = 0x0;
	STEPREG dig_dsp_offset = 0x0;

	dig_mem_offset = HSB_MEM_CH1_OFFSET;
    dig_dsp_offset = HSB_DSP_CH1_OFFSET;

	STEPREG readData    = 0x0;

	unsigned int dig_addr	= 0;
	STEPREG dig_addr_h		= 0x0000;
	STEPREG dig_addr_l		= 0x0000;
	unsigned int dig_leng 	= 0;
	unsigned int N			= 0;
	STEPREG  dig_leng_h		= 0x0000;
	STEPREG  dig_leng_l 	= 0x0000;

void readMem_peek_poke(int slot, int dig_N)
{
	dig_addr   = 0x000000;
	dig_addr_h = (STEPREG)(dig_addr >> 16);      //-- a dig_addr_h!h
	dig_addr_l = (STEPREG)(dig_addr & 0xffff) ; //-- a dig_addr_l!h

	dig_leng   = unsigned (dig_N);
	dig_leng_h = (STEPREG)(dig_leng >> 16);      //-- a dig_leng_h!h
	dig_leng_l = (STEPREG)(dig_leng & 0xffff);  //-- a dig_leng_l!h
		   
	//-- Read wave data from memory:
	// --

	// -- Select mem to bif flow
		dighsb->WriteRegister(slot, HSB_MEM_FLOW + dig_mem_offset, 0);
		//dighsb->WriteRegister(slot, DIGHSB_MEM_DATA_L + chanAdrOffset, writeData);
	// -- Set starting address:
		dighsb->WriteRegister(slot, HSB_MEM_ADDR_H + dig_mem_offset, dig_addr_h);
		dighsb->WriteRegister(slot, HSB_MEM_ADDR_L + dig_mem_offset, dig_addr_l);
		bool image = true;
		short *r_samples = new short[dig_N];
		short *i_samples = new short[dig_N];
		float *r_float   = new float[dig_N];
		float *i_float   = new float[dig_N];
		for(int i = 0; i<dig_N; i++)
		{
			dighsb->ReadRegister (slot,HSB_MEM_DATA_IH + dig_mem_offset, &readData);
			r_samples[i] = readData ; //-- 16 bit signed, i.e. "short"
        	r_float[i] = (float)((float)(r_samples[i]) / 32768.0);
			if(image ==true)
			{
				dighsb->ReadRegister (slot,HSB_MEM_DATA_QH + dig_mem_offset, &readData);
 				i_samples[i] = readData ; //-- 16 bit signed, i.e. "short"
  				i_float[i] = (float)((float)(i_samples[i]) / 32768.0);
			}
		}
		float *MagTemp  = new float[(int)(dig_N/2)];
		LogdBm(dig_N,50, r_float ,MagTemp);
		if(image ==true)
		{
			LogdBm(dig_N,50, i_float ,MagTemp);
		}

		delete [] MagTemp;
		delete []r_samples;
		delete []r_float;
		delete []i_samples;
		delete []i_float;
}	

void start_peek_poke(int slot, int N)
{
	       // -- Select mem to dsp flow
        //set dighsb dig_chan ltx_internal_use_only reg (HSB_MEM_FLOW + dig_mem_offset) to 1

        //-- Set starting address:
        //set dighsb dig_chan ltx_internal_use_only reg (HSB_MEM_ADDR_H + dig_mem_offset) to dig_addr_h
        //set dighsb dig_chan ltx_internal_use_only reg (HSB_MEM_ADDR_L + dig_mem_offset) to dig_addr_l

        //-- Set length:
        //set dighsb dig_chan ltx_internal_use_only reg (HSB_MEM_LENG_H + dig_mem_offset) to dig_leng_h
        //set dighsb dig_chan ltx_internal_use_only reg (HSB_MEM_LENG_L + dig_mem_offset) to dig_leng_l

}
