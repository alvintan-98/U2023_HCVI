
#include "RFCommon.h"

// SGS Generator
#include "rssgs.h"
#include "rf_generator.h"
#include "UTLRFUserCal.h"

RFS::GENERATOR* RFGen;
BoolS AutoCalLoadboardOpened = false;
BoolS RFGeneratorOpened = false;
StringS NHSerialNumbersStr;

static bool  				  rfCableS2ParamFilesLoaded = false;
static RFUserCal*			  rfCableCalObj = NULL;
static RFUserCal*	  		  ljcCableCalObj = NULL;

BoolS OpenRFGen() 
{
   BoolS rtnBool = true;

   if( !RFGeneratorOpened )
   {
       if( !SYS.TesterSimulated())
       {
            printf("Looking for SGS GEN \n");

            int sgsSerialNum = 102866;
            FILE * snfile = fopen("/opt/ltx_nic/pwrup/nh_autocal_config", "r");
            if (snfile)
            {
                char SgsSerialNumStr[16];
                rewind(snfile);
                fgets(SgsSerialNumStr, 16, snfile);
                sgsSerialNum = atoi(SgsSerialNumStr);
                fclose(snfile);
            }
            else
            {
                printf("Failed to open /opt/ltx_nic/pwrup/nh_autocal_config. Check File location and contents");
            }
            printf("SGS Serial number parsed as %d", sgsSerialNum);

            char name[100];
            sprintf(name, "PCIE::0x162F::0x132E::%d::INSTR", sgsSerialNum );

            // probe generator (status = 0 is good)
            ViSession handle = 0;
            ViStatus status = rssgs_init(name, 1, 0, &handle);
            if( status==0 ) // found
            {
                printf("SGT_6G_ATN Generator Found; serial %d\n", sgsSerialNum);
                RFGen = new RFS::SGS100A_6G_ATN_MOD(handle, sgsSerialNum);

                if( RFGen != NULL )
                {
                    RFGeneratorOpened = true;
                    printf("SGS_6G_ATN Calibration Generator Opened\n");
                    rtnBool = true;
                }
            }
            else // not found
            {
                //printf("---- ERROR --- Cannot find SGS_6G_ATN Generator\n");
                ERR.ReportError(ERR_INTERNAL, "Cannot find SGS_6G_ATN Generator ", 0, SITE_1, UTL_VOID);

                rtnBool = false;
            }
        }
        else // simulating
        {
            RFGeneratorOpened = true;
            rtnBool = true;
        }
   }
   else
   {
       printf("SGS_6G_ATN Calibration Generator Already Opened\n");
       rtnBool = true;
   }
   
   return( rtnBool);
	
} // OpenRFGen

BoolS CloseRFGen()
{
    BoolS rtnBool = true;

    if( !SYS.TesterSimulated() )
    {
        if( RFGeneratorOpened )
        {
            if( RFGen )
            {
                delete RFGen;
                RFGeneratorOpened = false;
                printf("SGS_6G_ATN Calibration Generator Closed\n");
                rtnBool = true;
            }
            rtnBool = true;
        }
        else // not found
        {
            printf("SGS_6G_ATN Calibration Generator Already Closed\n");

            rtnBool = false;
        }
    }
    else // simulating
    {
        printf("SGS_6G_ATN Calibration Generator Closed\n");
        rtnBool = true;
    }

    return (rtnBool);

} // RFInitializeRFGen

BoolS RFInitializeRFGen(const bool full)
{
    BoolS rtnBool = true;

    if( !SYS.TesterSimulated() )
    {
        if( RFGeneratorOpened )
        {
            // Initialize generator
            RFGen->Initialize(full);
            TIME.Wait(5e-3);
            rtnBool = true;
        }
        else // not found
        {
            ERR.ReportError(ERR_INTERNAL, "Cannot initialize SGS_6G_ATN Generator -- RFGen = NULL", 0, SITE_1, UTL_VOID);

            rtnBool = false;
        }
    }
    else // simulating
    {
        rtnBool = true;
    }

    return (rtnBool);

} // RFInitializeRFGen


// ReadCableS2PFile attempts to load all .s2p files for the RF cables from the /opt/ltx_nic/calfiles/Nighthawk_Cables/RF_CABLES/ directory
// and all all .s2p files for the LJC cables from the /opt/ltx_nic/calfiles/Nighthawk_Cables/LJC_CABLES/ directory
// cable s2p files are expected to be named rf_1.s2p, rf_2.s2p, ...
void ReadCableS2PFiles()
{
	if (NULL != rfCableCalObj)
	{
		//printf("Reading rfCableCal files\n");
		rfCableCalObj->Load("/opt/ltx_nic/calfiles/Nighthawk_Cables/RF_CABLES/");
	}

	if(NULL != ljcCableCalObj)
	{
		//printf("Reading ljcCableCal files\n");
		ljcCableCalObj->Load("/opt/ltx_nic/calfiles/Nighthawk_Cables/LJC_CABLES/");
	}
}

double GetCableS2PFactor(RFUserCal* cableCalObj, bool real, UnsignedS pin_index, FloatS test_freq, RF_SPARAMETER parameter, bool interpolate = true )
{
	// The RFUserCal class does not provide interpolation for the requested frequency.
	// If the requested frequency does not exactly match a freqency in the RFUserCal object
	// it will throw errors and, then return 0. We want to avoid the errors being thown.

	if (NULL == cableCalObj)
	{
		return 0;
	}

	// Request a list of frequencies from the RFUserCal Object

	FloatS1D frequencyList = cableCalObj->GetFrequencyList(SITE_1, pin_index);
	int freqListSize = frequencyList.GetSize();
	//printf("GetCableS2PFactor: Pin_Index: %d, cal file number of freqs : %d \n", pin_index.GetScalarValue(), freqListSize);

	double s2p1, s2p2, freq1, freq2;
	double interpS2P = 0;

	// If the requested frequency is outside of the frequencies in the RFUserCal Obj then return 0
	if (test_freq < frequencyList[0] || test_freq > frequencyList[freqListSize-1])
	{
		//printf("GetCableS2PFactor: test freq is outside of freq list range.\n");
		//return 0;
		if (test_freq < frequencyList[0])
		{
			test_freq = frequencyList[0];
		}
		else
		{
			test_freq = frequencyList[freqListSize-1];
		}
	}

	// try to find the test_freq in the freq_list
	for (int freqIndex = 0; freqIndex < freqListSize; ++freqIndex)
	{
		if (test_freq == frequencyList[freqIndex])
		{
			//We have an exact match. Return the s2p value
			//printf("GetCableS2PFactor found exact match for freq %0.2f\n", (double)test_freq);
			if (real)
			{
				return cableCalObj->GetReal(SITE_1, pin_index, test_freq, parameter);
			}
			else
			{
				return cableCalObj->GetImaginary(SITE_1, pin_index, test_freq, parameter);
			}
		}

		if (test_freq < frequencyList[freqIndex])
		{
			// We went beyond the freq we are looking for.
			// If we are not interpolating, then return 0
			if (!interpolate)
			{
				printf("GetCableS2PFactor: no exact match found for freq %0.2f, and interpolation disabled. Returning 0\n", (double)test_freq);
				return 0;
			}
			else
			{
				//Get values for this freq and prior
				freq1 = frequencyList[freqIndex-1];
				freq2 = frequencyList[freqIndex];
				if (real)
				{
					s2p1 = cableCalObj->GetReal(SITE_1, pin_index, freq1, parameter);
					s2p2 = cableCalObj->GetReal(SITE_1, pin_index, freq2, parameter);
				}
				else
				{
					s2p1 = cableCalObj->GetImaginary(SITE_1, pin_index, freq1, parameter);
					s2p2 = cableCalObj->GetImaginary(SITE_1, pin_index, freq2, parameter);
				}
			}

			interpS2P = s2p1 + ((test_freq - freq1) * (s2p2 - s2p1)/(freq2 - freq1));

			//printf("GetCableS2PFactor: no exact match found for test_freq %0.2f. Interpolation enabled\n", (double)test_freq);
			//printf("GetCableS2PFactor: freq1: %0.2f, freq2: %0.2f, s2p1: %0.2f, s2p2: %0.2f; interp s2p; %0.2f\n", freq1, freq2, s2p1, s2p2, interpS2P);

			return interpS2P;
		}
	} // end for

	// We should never get here, but if we do, return 0
	printf("GetCableS2PFactor: Error: Unexpectedly cycled through all frequencies. Returning 0\n");

	return 0;
}

double GetCableLoss(const unsigned &port, const double &freq)
{
	double sparm; 
	FloatS fileS2PReal = 0.0;
	FloatS fileS2PImag = 0.0;
	double loss = 0.0;

	//printf("GetCableLoss: port = %d, freq = %0.2f\n", port, freq);

	// If the cable cal files haven't been loaded, then do that now
	if (false == rfCableS2ParamFilesLoaded)
	{
		if (NULL == rfCableCalObj)
		{
			//printf("Creating rfCableCalObj\n");
			rfCableCalObj = new RFUserCal("Slot216_RF_1+Slot216_RF_2+Slot216_RF_3+Slot216_RF_4");
		}
		if (NULL == ljcCableCalObj)
		{
			//printf("Creating ljcCableCalObj\n");
			ljcCableCalObj = new RFUserCal("Slot216_CLK_1");
		}

		ReadCableS2PFiles();
		rfCableS2ParamFilesLoaded = true;
	}

	// For the autocal interconnect cables, we only care about the S21 parameters
	// request the data from the cable cal objects
	if (port == 5 || port ==9)
	{
		//LJC port
		fileS2PReal = GetCableS2PFactor(ljcCableCalObj, true, port==5?0:1, freq, RF_S21 );
		fileS2PImag = GetCableS2PFactor(ljcCableCalObj, false, port==5?0:1, freq, RF_S21 );
	}
	else
	{
		// RF Port
		fileS2PReal = GetCableS2PFactor(rfCableCalObj, true, port<5?port-1:port-6, freq, RF_S21 );
		fileS2PImag = GetCableS2PFactor(rfCableCalObj, false, port<5?port-1:port-6, freq, RF_S21 );
	}

	if (0 == fileS2PReal) // a return value of 0 from the file indicates an error
	{
		// return nominal loss from driver
		char err_string[256];
		sprintf(err_string, "GetCableLoss for port: %d, freq: %0.2f. read invalid real s2P value of 0.0. Returning cable loss of %0.0\n", port, freq);
		ERR.ReportError(ERR_INTERNAL, err_string, 0, SITE_1, UTL_VOID);
		return 0.0;

	}
	else
	{
		double result = MATH.Log(FloatS(fileS2PReal*fileS2PReal + fileS2PImag*fileS2PImag + 1e-21)) * 10.0;
		//printf("GetCableLoss for port: %d, freq: %0.2f: %0.2fdB\n", port, freq, result);

	    return result;
	}
}






