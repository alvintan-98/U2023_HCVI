/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

#include "../StepBusIo.h"
//#ifdef WIN32
#include <stdarg.h>
//#else
// varargs.h is the most portable Unix macro, according to 'man page'
//#include <varargs.h>
//#endif
#include <stdlib.h>

// Please note that the 'module' argument has been usurped to reference
// an I2C bus addresible device.
//
// StepBus module is not used for testHead instruments.  SLM 03/26/2003


#define READ_TEMP       0x00AA  /* read last converted temp */
#define READ_COUNTER    0x00A8  /* read value of count remaining in counter */
#define READ_SLOPE      0x00A9  /* read slope of accumulator */
#define START_CONVERT_T 0x00EE  /* initiate temperature conversion */
#define STOP_CONVERT_T  0x0022  /* stop temperature conversion */
#define ACCESS_TH       0x00A1  /* read/write high temp value register */
#define ACCESS_TL       0x00A2  /* read/write low temp value register */
#define ACCESS_CFG      0x00AC  /* read/write configuration register */
#define CONTROL_BYTE_R  0x0091  /* 1001xxx1 read address 0..7 */
#define CONTROL_BYTE_W  0x0090  /* 1001xxx0 write address 0..7 */

#define DEFAULT_CFG 	0x2   /* default configuration word */
#define TESTHEAD_MODULE 0x0
#define T_MAX			70.0
#define T_MIN			0.0

#define DS1621_NO_ACK   0
#define DS1621_CFG_ERR  1

const char *SBA_ERR_STR[2] = 
{
    "Digital Thermometer: No ACK Signal, slot %d, device %d, register 0x%04X.",
    "Digital Thermometer: Configuration Error, slot %d, device %d, register 0x%04X."
};
/*
static void TraceError(const char * messageText)
{
#ifdef WIN32
	StiMessageList* messageList = GetMessageList();
    if (messageList)
    {
        if (messageList->GetTransportFilter() & MESSAGE_FILTER_INFO)
        {
            StiTraceMessage message;
            message.SetMessage(messageText);
            message.SetModule("Sba Instrument Driver");
            message.SetObjectId("Temperature Sensor");
            message.SetType(MESSAGE_TYPE_ERROR);
            messageList->AddMessage(message);
        }
    }
#else
	StiTraceForEnvision ( messageText, STITRACE_DRIVER_GENERAL, STITRACE_STATUS_ERROR );
#endif //WIN32
}

static void TraceDtt (int message, UINT slot, UINT device, UINT offset)
{
    char msg[128];
    sprintf (msg, SBA_ERR_STR[message], slot, device, offset);
	TraceError(msg);
}


*/


static void WriteDttRegister (UINT slot, UINT address, STEPREG data)
{
    WriteRegister (0, address, data);
    WaitWithSlotWrite(1, slot);
}

static void ReadDttRegister (UINT slot, UINT address, STEPREG *data, BOOL doPreRead)
{
    ReadRegister (0, address, data, doPreRead);
    WaitWithSlotWrite(1, slot);
}

static int WriteBytes(unsigned int slot, 
                short module,
                unsigned int address,
                char *args,
                ...)
{
    va_list v;
    int i,retVal=0;
    unsigned int dblRead=0;
    unsigned int numBytes=1,j;
    short outBytes[4];
    short outWord;
    unsigned short reg;
	unsigned short device;

	// change nomenclature to device from module, preserve original module definition.
	device = (module<<1);
	module = TESTHEAD_MODULE;

//#ifdef WIN32
    va_start(v,args);
//#else
//	va_start(v, args);
//#endif
    /* command word c is first in list */
    if (args[0]=='c')
    {
        outBytes[0] = (CONTROL_BYTE_W | device);
        outBytes[numBytes++] = (short) va_arg(v,int);
    }
    /* else clean up and leave */
    else
    {
    	va_end(v);
        return -1;
    }
    /* get subsequent words to be written */
    for (i=1;args[i] != '\0';i++)
    {
       if (args[i]=='b')
       {
          outBytes[numBytes] = (short) va_arg(v,int);
          numBytes+=1;
       }
       if (args[i]=='d')
       {
       	  dblRead=1;
       }
    }
    va_end(v);

    /* set start */
    /* set SCL low */
    WriteDttRegister (slot, address, 0x1);

	/* set_scl(high); */
    WriteDttRegister (slot, address, 0x3);
	
	/* set_sda(low); */
    WriteDttRegister (slot, address, 0x2);
	
	/* set_scl(low); */
    WriteDttRegister (slot, address, 0x0);

	/* write out all bytes in list */
	for (j=0;j<numBytes;j++)
	{
		/* write out all bits in current byte */
		for (i=7;i>=0;i--)
		{
            /* get the bit (MSB-->LSB) and place in bit0, set SCL low */ 
            outWord = ((outBytes[j]>>i)&0x1);
            WriteDttRegister (slot, address,  outWord);
            
            /* set SCL high */
            outWord |= 0x2;
            WriteDttRegister (slot, address,  outWord);
            
            /* set SCL low again */
            outWord &=0xFD;
            WriteDttRegister (slot, address,  outWord);
		}
		
		/* clock the Acknowledge bit out of the device */
        WriteDttRegister (slot, address, 0x3);
		if (dblRead==1)
		{
            ReadDttRegister (slot, address, &reg, FALSE);
		}
        ReadDttRegister (slot, address, &reg, FALSE);
        WriteDttRegister (slot, address, 0x1);
		
		/* test for ACK */
		if ((reg&0x80))
		    retVal = -2;
	}
	
    /* set stop */
    /* set SCL hi, data low */
    WriteDttRegister (slot, address, 0x2);
    
	/* set SDA hi */
    WriteDttRegister (slot, address, 0x3);
	return retVal;
}


#define NUM_OUT 3 /* CONTROL_BYTE_W,command,CONTROL_BYTE_R */

static int ReadBytes(unsigned int slot, 
                short module,
                unsigned int address,
                char *args,
                ...)
{
    va_list v;
    int i,retVal=0;
    unsigned int j,dblRead=0;
    unsigned int numInBytes=0;
    short outBytes[NUM_OUT];
    short *inBytes[2] = {NULL,NULL};
    short outWord;
    unsigned short inWord;
    unsigned short reg;
	unsigned short device;

	// change nomenclature to device from module, preserve original module definition.
	device = module<<1;
	module = TESTHEAD_MODULE;

//#ifdef WIN32
    va_start(v,args);
//#else
//	va_start(v);
//#endif
    /* command word c is first in list */
    if (args[0]=='c')
    {
        outBytes[0] = (CONTROL_BYTE_W | device);
        outBytes[1] = (short) va_arg(v,int);
        outBytes[2] = (CONTROL_BYTE_R | device);
    }
    /* if not, clean up and leave */
    else
    {
    	va_end(v);
        return -1;       
    }

    /* get addresses of read-back words on stack */
    for (i=1;args[i] != '\0';i++)
    {

        if (args[i]=='b')
       {
          inBytes[numInBytes] = va_arg(v,short *);
          numInBytes+=1;
       }
       if (args[i]=='d')
       {
       	  dblRead = 1;
       }
    }
    va_end(v);

    /* set start */
    /* set SCL low, data high */
    WriteDttRegister (slot, address, 0x1);
    
	/* set SCL low */
    WriteDttRegister (slot, address, 0x3);
	
	/* set SDA low */
    WriteDttRegister (slot, address, 0x2);
	
	/* set SCL low */
    WriteDttRegister (slot, address, 0x0);

	/* write out command bytes to start read process */
	for (j=0;j<NUM_OUT;j++)
	{
		/* write out the bits for the current command byte */
		for (i=7;i>=0;i--)
		{
            /* get the bit (MSB-->LSB) and place in bit0, set SCL low */ 
            outWord = ((outBytes[j]>>i)&0x1);
            WriteDttRegister (slot, address,  outWord);
            
            /* set SCL high */
            outWord |= 0x2;
            WriteDttRegister (slot, address,  outWord);
            
            /* set SCL low again */
            outWord &=0xFD;
            WriteDttRegister (slot, address,  outWord);
		}
		/* clock the Acknowledge bit out of the device */
        WriteDttRegister (slot, address, 0x3);
		if (dblRead==1)
		{
            ReadDttRegister (slot, address, &reg, FALSE);
		}
        ReadDttRegister (slot, address, &reg, FALSE);
        WriteDttRegister (slot, address, 0x1);
		
		/* ACK bit should be low */
		if ((reg&0x80))
		{
		    retVal = -2;
		}
		/* perform a repeated start */
		if (j==1)
		{
			/* set SDA high */
            WriteDttRegister (slot, address, 0x1);
			
	        /* set SCL high */
            WriteDttRegister (slot, address, 0x3);
			
	        /* set SDA low */
            WriteDttRegister (slot, address, 0x2);
			
	        /* set SCL low */
            WriteDttRegister (slot, address, 0x0);
		}
	}
	/* read back words */
	for (j=0;j<numInBytes;)
	{
	    *inBytes[j] = 0;
		for (i=7;i>=0;i--)
		{
            /* set SDA and SCL high */ 
            WriteDttRegister (slot, address,  0x3);
            
            if (dblRead==1)
            {
                ReadDttRegister (slot, address, &inWord, FALSE);
            }
            ReadDttRegister (slot, address, &inWord, FALSE);
            /* data from DTT is in bit 7 */
            inWord = (inWord&0x80)>>7;
            
            /* shift in new found bit */
            *inBytes[j] |= (inWord<<i);
            
            /* set SCL low again */;
            WriteDttRegister (slot, address,  0x1);
		}
		/* if this is the last byte, send NACK (SDA=1)*/
	    if ((++j)==numInBytes)
	    {
            WriteDttRegister (slot, address,  0x1);
            WriteDttRegister (slot, address,  0x3);
            WriteDttRegister (slot, address,  0x1);
	    }
	    /* else send ACK (SDA=0)*/
	    else
	    {
            WriteDttRegister (slot, address,  0x0);
            WriteDttRegister (slot, address,  0x2);
            WriteDttRegister (slot, address,  0x0);
	    }
	}
	
    /* set stop */
    /* set SCL hi, data low */
    WriteDttRegister (slot, address, 0x2);
	
	/* set SDA hi */
    WriteDttRegister (slot, address, 0x3);
	return retVal;
}


static int DS1621Config(UINT slot, unsigned int box, unsigned short module, unsigned int addr, double THi, double TLow, int pipeline, int readOnly)
{
    short sTHi, sTLow;
    short hi, low, cfg, lsb;
    int retVal=0;
    
    	
    if (THi > 127.0)
        THi = 127.0;
    if (TLow < -127.0)
        TLow = -127.0;
    
    sTHi = (short) THi;
    sTLow = (short) TLow;
    
	// if user wants to program device and then verify
	if (readOnly==0)
	{
		retVal = WriteBytes(slot,module,addr,(char*)"cbd",ACCESS_CFG,DEFAULT_CFG);
		WaitWithSlotWrite(60000, slot);
	}

	retVal |= ReadBytes(slot,module,addr,(char*)"cbd",ACCESS_CFG,&cfg);    

	// if user wants to program device and then verify
    if (readOnly==0)
	{
		retVal |= WriteBytes(slot, module, addr,(char*)"cbbd",ACCESS_TH,sTHi,0);
		WaitWithSlotWrite(60000, slot);
	}

    retVal |= ReadBytes(slot, module, addr,(char*)"cbbd",ACCESS_TH,&hi,&lsb);

	// if user wants to program device and then verify
	if (readOnly==0)
	{
		retVal |= WriteBytes(slot, module, addr,(char*)"cbbd",ACCESS_TL,sTLow,0);
		WaitWithSlotWrite(60000, slot);
	}

    retVal |= ReadBytes(slot, module, addr,(char*)"cbbd",ACCESS_TL,&low,&lsb);

    retVal |= WriteBytes(slot, module, addr,(char*)"cd",START_CONVERT_T);
    
	if (retVal==-2)
        retVal = (1<<DS1621_NO_ACK);
    else if ((0==(cfg&DEFAULT_CFG)) ||
             (hi != sTHi)||
             (low != sTLow))
        retVal = (1<<DS1621_CFG_ERR);
    
    return retVal;
}



static int DS1621ReadTemp(unsigned int slot, unsigned short module, unsigned int addr, double *temp, int pipeline)
{
	unsigned short upper, lower;
	short tempVal;
	int retVal;
	
	retVal=ReadBytes(slot, module, addr,(char*)"cbbd",READ_TEMP, &upper, &lower);
	if (retVal == 0)
	{
	   tempVal = (upper<<8);
	   *temp = (double) (tempVal>>8);
	}
	else
	   retVal = (1<<DS1621_NO_ACK);
	
	return retVal;
}

static UINT GetDTTAddress(UINT slot, STEPREG offset)
{
//-----------------------------------------------------------------------------
// Calculates a slot address with an encoded cage number.
//-----------------------------------------------------------------------------
    // Slot also includes the cage.
    return (((slot & 0x000000FF) << 9) + offset);
//    return (((slot & 0x0000007F) << 9)+ INVENTORY_EEPROM);
}

//
// exported functions
//

// Initialize the DS1621 Digital Thermometer.
// Function will initialize the temperatures necessary to trip alarm bits to
// default values, if the configuration differs from current reading.
// This serves to:
//  1.  Program the device when it has not been programmed before.
//  2.  Verify communications by writing and reading back.
//  3.  Start the temperature conversion on the device, 
//      Part documentation states this byte-write requires 10msec to take effect.

BOOL SbaInitDtt(UINT slot, USHORT device, STEPREG slotOffset)
{
	ULONG	dttAddress;
	int		status/*,
			i*/;

	dttAddress = GetDTTAddress(slot, slotOffset);
	status = DS1621Config(slot, TESTHEAD_BOX, device, dttAddress,T_MAX, T_MIN, TRUE, 1);
	
	// if this device is not configured according to our specifications
	if (status & (1<<DS1621_CFG_ERR))
		status = DS1621Config(slot, TESTHEAD_BOX, device, dttAddress,T_MAX, T_MIN, TRUE, 0);
	
	if (status != 0)
	{
		// put trace messages here
/*
        for (i=0;i<2;i++)
		{
			if (status & (0x1<<i))
				if (!IsHWEmulating())
                    TraceDtt(i, slot, device, slotOffset);
		}
*/
    }
	else
		// wait 60 milliseconds necessary for START_CONVERT_T command 
		// to take effect.  This value is 10msec more than
		// the MAX published by the manufacturer
		WaitWithSlotWrite(60000, slot);


	return (status==0?TRUE:FALSE);

}


// Read temperature from a board.
//
// Added mechanism to acquire valid temperature in cases where
// START_CONVERT_T has been sent and the first conversion has
// not completed.  Thermometer will send 0.0 if first conversion
// has not been completed.
//
// Returns -127.0 in case of NO_ACK
double SbaReadTemperature(UINT slot, USHORT device, STEPREG slotOffset)
{
	double	temp;
	ULONG	dttAddress;
	int		status,
			attempts;

	dttAddress = GetDTTAddress(slot, slotOffset);

	temp = 0.0;
	attempts = 0;
	do
	{
		status = DS1621ReadTemp(slot, device, dttAddress, &temp, TRUE);
		if (status != 0)
		{
			temp = -127.0;
			attempts = 10;
          //  TraceDtt (DS1621_NO_ACK, slot, device, slotOffset);
		}
		if (temp != 0.0)
			attempts = 10;
		else
			// wait 60 msec for possible conversion completion
			WaitWithSlotWrite(60000, slot);

		attempts++;
	} while (attempts < 10);

	return temp;
}


//added by mike Collins 06/13/08
//get count remaining from DS1621
unsigned short DS1621ReadCount(unsigned int slot, unsigned short module, unsigned int addr, int pipeline)
{
	unsigned short ds1621_Counter;

	ReadBytes(slot, module, addr,(char*)"cbd",READ_COUNTER, &ds1621_Counter);
	
	return ds1621_Counter;
}

//added by mike Collins 06/13/08
//get count remaining from DS1621
unsigned short DS1621ReadSlope(unsigned int slot, unsigned short module, unsigned int addr, int pipeline)
{
	unsigned short ds1621_Counter;

	ReadBytes(slot, module, addr,(char*)"cbd",READ_SLOPE, &ds1621_Counter);
	
	return ds1621_Counter;
}

double DCTMReadAccurateTemperature(UINT slot, USHORT device, STEPREG slotOffset)
{
	double	temp;
	ULONG	dttAddress;
	int		status,
			attempts;

    unsigned short  ds1621Slope;
    unsigned short  ds1621Count;


	dttAddress = GetDTTAddress(slot, slotOffset);

	temp = 0.0;
	attempts = 0;
	do
	{
		status = DS1621ReadTemp(slot, device, dttAddress, &temp, TRUE);
		if (status != 0)
		{
			temp = -127.0;
			attempts = 10;
          //  TraceDtt (DS1621_NO_ACK, slot, device, slotOffset);
		}
		if (temp != 0.0)
			attempts = 10;
		else
			// wait 60 msec for possible conversion completion
			WaitWithSlotWrite(60000, slot);

		attempts++;
	} while (attempts < 10);

    

    ds1621Slope = DS1621ReadSlope(slot, device, dttAddress, true);
    ds1621Count = DS1621ReadCount(slot, device, dttAddress, true);


    temp = temp-0.25+ ( double(ds1621Slope) - double(ds1621Count))/double(ds1621Slope);


	return temp;
}
