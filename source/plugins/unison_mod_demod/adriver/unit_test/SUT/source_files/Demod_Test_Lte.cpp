#include <Demod_Test_Lte.h>
#include <iostream>
#include <ctime>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string>

const double timeoutLTE = (IsLongRunEnvBuild() ? (5000) : 10); //seconds //? (60 * 8) : 10

TMResultM LteSitelessTest()
{

    TMResultM  localTMResult(TM_NOTEST);
 
    LteWaveformData theDataz;
    theDataz.LoadFromFile("lteWave", "./waveforms/lteUplink_bw_10MHz_CP_NCP_RB_1_RBOffset_0_SF_4_TDD_UDC1_qpsk_SourceFs_184320000_RefFs_11520000_ref1stBurst.urf");
    theDataz.Plot();

    FloatS1D marray = theDataz.refArray[SITE_1];
    FloatS1D rarray = marray;
    
    LteBandwidth BW = theDataz.channelBandwidth;
    LteCpType cp = theDataz.cyclicPrefixType;
    FloatS sampleRate = theDataz.refSampleRate;
    LteTrigger trig = LTE_FREE_RUN;
    LteDemodOptions opts;
    FloatS1D results;
 

     VSA.LTE.UplinkEvm  (marray, rarray,BW,cp,trig,0.0,sampleRate, opts,results);


     // printf("rms evm = %f\n", results[0]);

     if(results[0]>0.01)localTMResult=TM_FAIL;
     else localTMResult = TM_PASS;

    return(localTMResult);

}



void result()
{
BoolS tmresult(true);

}

IntS getTnum(LTEWAVE LteWave)
{
 IntS Tnum;

switch(LteWave)
	{
		case (lteUplink_bw_5MHz_CP_NCP_RB_1_RBOffset_0_SF_1_FDD) :
			{ 
      Tnum = 1000001;
			 break; 
			}
		case (lteUplink_bw_5MHz_CP_NCP_RB_1_RBOffset_24_SF_1_FDD) :
			{ 
       Tnum = 1000101;
				break; 
			}
		case (lteUplink_bw_5MHz_CP_NCP_RB_8_RBOffset_0_SF_1_FDD) : 							
			{ 
				Tnum = 1000201;
       break; 
			}
		case (lteUplink_bw_5MHz_CP_NCP_RB_8_RBOffset_17_SF_1_FDD ) :
			{ 
       Tnum = 1000301;
				break; 
			}
		case (lteUplink_bw_10MHz_CP_NCP_RB_1_RBOffset_0_SF_4_TDD_UDC1) :
			{ 		
       Tnum = 1000401;
				break; 
			}
		case (lteUplink_bw_10MHz_CP_NCP_RB_1_RBOffset_24_SF_1_FDD) :
			{ 
       Tnum = 1000501;
				break; 
			}
		case (lteUplink_bw_10MHz_CP_NCP_RB_1_RBOffset_24_SF_4_TDD) : 							
			{ 
       Tnum = 1000601;
				break; 
			}
		case (lteUplink_bw_10MHz_CP_NCP_RB_1_RBOffset_25_SF_1_FDD) :
			{ 
       Tnum = 1000701;
				break; 
			}
		case (lteUplink_bw_10MHz_CP_NCP_RB_1_RBOffset_49_SF_4_TDD_UDC1) :
			{ 
       Tnum = 1000801;
				break;
			}
		case (lteUplink_bw_10MHz_CP_NCP_RB_8_RBOffset_0_SF_1_FDD) : 							
			{ 
       Tnum = 1000901;
				break; 
			}
		case (lteUplink_bw_10MHz_CP_NCP_RB_8_RBOffset_42_SF_1_FDD) :
			{ 
       Tnum = 1001001;
				break; 
			}
		case (lteUplink_bw_10MHz_CP_NCP_RB_12_RBOffset_19_SF_1_FDD ) :
			{ 			
       Tnum = 1001101;
				break; 
			}
		case (lteUplink_bw_10MHz_CP_NCP_RB_12_RBOffset_19_SF_4_TDD ) :
			{ 			
       Tnum = 1001201;
				break; 
			}
		case (LTE_1p4Mhz_UL_ECP_QPSK_FRB_2SLOT) :
			{ 
       Tnum = 1001301;		
				break; 
			}
		case (LTE_1p4Mhz_UL_ECP_QPSK_L1RB_2SLOT) :
			{ 
       Tnum = 1001401;
				break; 
			}
		case (LTE_1p4Mhz_UL_ECP_QPSK_R1RB_2SLOT) :
			{ 
       Tnum = 1001501;		
				break; 
			}            
		case (LTE_CA40MHz_2x20MHz_9p9MHzOffs_NCP_20Slot_qpsk_FDD_CC0Ref_HiSilicon) :
			{ 
       Tnum = 1001601;	
				break; 
			}
		case (lte_fdd_15MHz_UL_NCP_75rb_2slot_122p88MHzSrc_23p04MHzMsr) :
			{ 
       Tnum = 1001701;		
				break; 
			}
		case (lteUplink_bw_15MHz_CP_NCP_RB_75_RBOffset_0_SF_4_TDD) :
			{ 
       Tnum = 1001801;		
				break; 
			}            
    }
    return Tnum;    

 
 
}

LTE_CP_TYPE getCpType(LTEWAVE LteWave)
{
    LTE_CP_TYPE cpType;
    
switch(LteWave)
	{
		case (lteUplink_bw_5MHz_CP_NCP_RB_1_RBOffset_0_SF_1_FDD) :
        { 
            cpType = LTE_NCP;
            break; 
        }
		case (lteUplink_bw_5MHz_CP_NCP_RB_1_RBOffset_24_SF_1_FDD) :
        { 
            cpType = LTE_NCP;
            break; 
        }
		case (lteUplink_bw_5MHz_CP_NCP_RB_8_RBOffset_0_SF_1_FDD) : 							
        { 
            cpType = LTE_NCP;
            break; 
        }
		case (lteUplink_bw_5MHz_CP_NCP_RB_8_RBOffset_17_SF_1_FDD ) :
        { 
            cpType = LTE_NCP;
            break; 
        }
		case (lteUplink_bw_10MHz_CP_NCP_RB_1_RBOffset_0_SF_4_TDD_UDC1) :
        {       
            cpType = LTE_NCP;
            break; 
        }
		case (lteUplink_bw_10MHz_CP_NCP_RB_1_RBOffset_24_SF_1_FDD) :
        { 
            cpType = LTE_NCP;
            break; 
        }
		case (lteUplink_bw_10MHz_CP_NCP_RB_1_RBOffset_24_SF_4_TDD) : 							
        { 
            cpType = LTE_NCP;
            break; 
        }
		case (lteUplink_bw_10MHz_CP_NCP_RB_1_RBOffset_25_SF_1_FDD) :
        { 
            cpType = LTE_NCP;
            break; 
        }
		case (lteUplink_bw_10MHz_CP_NCP_RB_1_RBOffset_49_SF_4_TDD_UDC1) :
        { 
            cpType = LTE_NCP;
            break;
        }
		case (lteUplink_bw_10MHz_CP_NCP_RB_8_RBOffset_0_SF_1_FDD) : 							
        { 
            cpType = LTE_NCP;
            break; 
        }
		case (lteUplink_bw_10MHz_CP_NCP_RB_8_RBOffset_42_SF_1_FDD) :
        { 
            cpType = LTE_NCP;
            break; 
        }
		case (lteUplink_bw_10MHz_CP_NCP_RB_12_RBOffset_19_SF_1_FDD ) :
        {           
            cpType = LTE_NCP;
            break; 
        }
		case (lteUplink_bw_10MHz_CP_NCP_RB_12_RBOffset_19_SF_4_TDD ) :
        {           
            cpType = LTE_NCP;
            break; 
        }
		case (LTE_1p4Mhz_UL_ECP_QPSK_FRB_2SLOT) :
        { 
            cpType = LTE_ECP;   
            break; 
        }
		case (LTE_1p4Mhz_UL_ECP_QPSK_L1RB_2SLOT) :
        { 
            cpType = LTE_ECP;   
            break; 
        }
		case (LTE_1p4Mhz_UL_ECP_QPSK_R1RB_2SLOT) :
        { 
            cpType = LTE_ECP;   
            break; 
        }            
		case (LTE_CA40MHz_2x20MHz_9p9MHzOffs_NCP_20Slot_qpsk_FDD_CC0Ref_HiSilicon) :
        { 
            cpType = LTE_NCP;  
            break; 
        }
		case (lte_fdd_15MHz_UL_NCP_75rb_2slot_122p88MHzSrc_23p04MHzMsr) :
        { 
            cpType = LTE_NCP;   
            break; 
        }
        case (lteUplink_bw_15MHz_CP_NCP_RB_75_RBOffset_0_SF_4_TDD) :
        { 
            cpType = LTE_NCP;   
            break; 
        }
        case (lteUplink_fdd_1p4MHz_rb6_rboff0_ncp_fs21p12MHz_ref21p12MHz) :
        { 
            cpType = LTE_NCP;   
            break; 
        }
        case (lteUplink_fdd_20MHz_rb100_rboff0_ncp_fs59p52MHz_ref59p52MHz) :
        { 
            cpType = LTE_NCP;   
            break; 
        }
        
    }
    return cpType;    


}

LTE_BANDWIDTH getWaveformBandwidth(LTEWAVE LteWave)
{
  LTE_BANDWIDTH waveformBW ;

  switch(LteWave)
	{
		case (lteUplink_bw_5MHz_CP_NCP_RB_1_RBOffset_0_SF_1_FDD) :
			{ 
      waveformBW = LTE_BW_5MHZ;
			 break; 
			}
		case (lteUplink_bw_5MHz_CP_NCP_RB_1_RBOffset_24_SF_1_FDD) :
			{ 
       waveformBW = LTE_BW_5MHZ;
				break; 
			}
		case (lteUplink_bw_5MHz_CP_NCP_RB_8_RBOffset_0_SF_1_FDD) : 							
			{ 
				waveformBW = LTE_BW_5MHZ;
       break; 
			}
		case (lteUplink_bw_5MHz_CP_NCP_RB_8_RBOffset_17_SF_1_FDD ) :
			{ 
       waveformBW = LTE_BW_5MHZ;
				break; 
			}
		case (lteUplink_bw_10MHz_CP_NCP_RB_1_RBOffset_0_SF_4_TDD_UDC1) :
			{ 		
       waveformBW = LTE_BW_10MHZ;
				break; 
			}
		case (lteUplink_bw_10MHz_CP_NCP_RB_1_RBOffset_24_SF_1_FDD) :
			{ 
       waveformBW = LTE_BW_10MHZ;
				break; 
			}
		case (lteUplink_bw_10MHz_CP_NCP_RB_1_RBOffset_24_SF_4_TDD) : 							
			{ 
       waveformBW = LTE_BW_10MHZ;
				break; 
			}
		case (lteUplink_bw_10MHz_CP_NCP_RB_1_RBOffset_25_SF_1_FDD) :
			{ 
       waveformBW = LTE_BW_10MHZ;
				break; 
			}
		case (lteUplink_bw_10MHz_CP_NCP_RB_1_RBOffset_49_SF_4_TDD_UDC1) :
			{ 
       waveformBW = LTE_BW_10MHZ;
				break;
			}
		case (lteUplink_bw_10MHz_CP_NCP_RB_8_RBOffset_0_SF_1_FDD) : 							
			{ 
       waveformBW = LTE_BW_10MHZ;
				break; 
			}
		case (lteUplink_bw_10MHz_CP_NCP_RB_8_RBOffset_42_SF_1_FDD) :
			{ 
       waveformBW = LTE_BW_10MHZ;
				break; 
			}
		case (lteUplink_bw_10MHz_CP_NCP_RB_12_RBOffset_19_SF_1_FDD ) :
			{ 			
       waveformBW = LTE_BW_10MHZ;
				break; 
			}
		case (lteUplink_bw_10MHz_CP_NCP_RB_12_RBOffset_19_SF_4_TDD ) :
			{ 			
       waveformBW = LTE_BW_10MHZ;
				break; 
			}
		case (LTE_1p4Mhz_UL_ECP_QPSK_FRB_2SLOT) :
			{ 
				waveformBW = LTE_BW_1p4MHZ;			
				break; 
			}
		case (LTE_1p4Mhz_UL_ECP_QPSK_L1RB_2SLOT) :
			{ 
				waveformBW = LTE_BW_1p4MHZ;			
				break; 
			}
		case (LTE_1p4Mhz_UL_ECP_QPSK_R1RB_2SLOT) :
			{ 
				waveformBW = LTE_BW_1p4MHZ;			
				break; 
			}            
		case (LTE_CA40MHz_2x20MHz_9p9MHzOffs_NCP_20Slot_qpsk_FDD_CC0Ref_HiSilicon) :
			{ 
				waveformBW = LTE_BW_20MHZ;			
				break; 
			}
		case (lte_fdd_15MHz_UL_NCP_75rb_2slot_122p88MHzSrc_23p04MHzMsr) :
			{ 
				waveformBW = LTE_BW_15MHZ;			
				break; 
			}
		case (lteUplink_bw_15MHz_CP_NCP_RB_75_RBOffset_0_SF_4_TDD) :
			{ 
				waveformBW = LTE_BW_15MHZ;			
				break; 
			}
        case (lteUplink_fdd_1p4MHz_rb6_rboff0_ncp_fs21p12MHz_ref21p12MHz) :
			{ 
				waveformBW = LTE_BW_1p4MHZ;			
				break; 
			}
        case (lteUplink_fdd_20MHz_rb100_rboff0_ncp_fs59p52MHz_ref59p52MHz) :
			{ 
				waveformBW = LTE_BW_20MHZ;			
				break; 
			}
    }
    return waveformBW;

}


StringS getWaveformLte(LTEWAVE LteWave, StringS &waveformName)
{
	waveformName	= "";

	switch(LteWave)
	{
		case (lteUplink_bw_5MHz_CP_NCP_RB_1_RBOffset_0_SF_1_FDD) :
			{ 
		     waveformName="lteUplink_bw_5MHz_CP_NCP_RB_1_RBOffset_0_SF_1_FDD_qpsk_SourceFs_184320000_RefFs_5760000_carrier0";
			   break; 
			}
		case (lteUplink_bw_5MHz_CP_NCP_RB_1_RBOffset_24_SF_1_FDD) :
			{ 
				waveformName ="lteUplink_bw_5MHz_CP_NCP_RB_1_RBOffset_24_SF_1_FDD_qpsk_SourceFs_184320000_RefFs_5760000_carrier0";
				break; 
			}
		case (lteUplink_bw_5MHz_CP_NCP_RB_8_RBOffset_0_SF_1_FDD) : 							
			{ 
				waveformName = "lteUplink_bw_5MHz_CP_NCP_RB_8_RBOffset_0_SF_1_FDD_qpsk_SourceFs_184320000_RefFs_5760000_carrier0";
       break; 
			}
		case (lteUplink_bw_5MHz_CP_NCP_RB_8_RBOffset_17_SF_1_FDD ) :
			{ 
				waveformName = "lteUplink_bw_5MHz_CP_NCP_RB_8_RBOffset_17_SF_1_FDD_qpsk_SourceFs_184320000_RefFs_5760000_carrier0";
				break; 
			}
		case (lteUplink_bw_10MHz_CP_NCP_RB_1_RBOffset_0_SF_4_TDD_UDC1) :
			{ 
				waveformName = "lteUplink_bw_10MHz_CP_NCP_RB_1_RBOffset_0_SF_4_TDD_UDC1_qpsk_SourceFs_184320000_RefFs_11520000_ref1stBurst";					
				break; 
			}
		case (lteUplink_bw_10MHz_CP_NCP_RB_1_RBOffset_24_SF_1_FDD) :
			{ 
				waveformName = "lteUplink_bw_10MHz_CP_NCP_RB_1_RBOffset_24_SF_1_FDD_qpsk_SourceFs_184320000_RefFs_11520000_carrier0";
				break; 
			}
		case (lteUplink_bw_10MHz_CP_NCP_RB_1_RBOffset_24_SF_4_TDD) : 							
			{ 
				waveformName = "lteUplink_bw_10MHz_CP_NCP_RB_1_RBOffset_24_SF_4_TDD_qpsk_SourceFs_184320000_RefFs_11520000_carrier0_Fixed";
       break; 
			}
		case (lteUplink_bw_10MHz_CP_NCP_RB_1_RBOffset_25_SF_1_FDD) :
			{ 
				waveformName = "lteUplink_bw_10MHz_CP_NCP_RB_1_RBOffset_25_SF_1_FDD_qpsk_SourceFs_184320000_RefFs_11520000_carrier0";			
				break; 
			}
		case (lteUplink_bw_10MHz_CP_NCP_RB_1_RBOffset_49_SF_4_TDD_UDC1) :
			{ 
				waveformName = "lteUplink_bw_10MHz_CP_NCP_RB_1_RBOffset_49_SF_4_TDD_UDC1_qpsk_SourceFs_184320000_RefFs_11520000_ref1stBurst";
				break;
			}
		case (lteUplink_bw_10MHz_CP_NCP_RB_8_RBOffset_0_SF_1_FDD) : 							
			{ 
				waveformName = "lteUplink_bw_10MHz_CP_NCP_RB_8_RBOffset_0_SF_1_FDD_qpsk_SourceFs_184320000_RefFs_11520000_carrier0";
				break; 
			}
		case (lteUplink_bw_10MHz_CP_NCP_RB_8_RBOffset_42_SF_1_FDD) :
			{ 
				waveformName = "lteUplink_bw_10MHz_CP_NCP_RB_8_RBOffset_42_SF_1_FDD_qpsk_SourceFs_184320000_RefFs_11520000_carrier0";			
				break; 
			}
		case (lteUplink_bw_10MHz_CP_NCP_RB_12_RBOffset_19_SF_1_FDD ) :
			{ 
				waveformName = "lteUplink_bw_10MHz_CP_NCP_RB_12_RBOffset_19_SF_1_FDD_qpsk_SourceFs_184320000_RefFs_11520000_carrier0";			
				break; 
			}
		case (lteUplink_bw_10MHz_CP_NCP_RB_12_RBOffset_19_SF_4_TDD ) :
			{ 
				waveformName = "lteUplink_bw_10MHz_CP_NCP_RB_12_RBOffset_19_SF_4_TDD_qpsk_SourceFs_184320000_RefFs_11520000_carrier0_Fixed";			
				break; 
			}
		case (LTE_1p4Mhz_UL_ECP_QPSK_FRB_2SLOT) :
			{ 
				waveformName = "LTE_1p4Mhz_UL_ECP_QPSK_FRB_2SLOT";		
				break; 
			}
		case (LTE_1p4Mhz_UL_ECP_QPSK_L1RB_2SLOT) :
			{ 
				waveformName = "LTE_1p4Mhz_UL_ECP_QPSK_L1RB_2SLOT";
				break; 
			}
		case (LTE_1p4Mhz_UL_ECP_QPSK_R1RB_2SLOT) :
			{ 
				waveformName = "LTE_1p4Mhz_UL_ECP_QPSK_R1RB_2SLOT";			               
				break; 
			}            
		case (LTE_CA40MHz_2x20MHz_9p9MHzOffs_NCP_20Slot_qpsk_FDD_CC0Ref_HiSilicon) :
			{ 
				waveformName = "LTE_CA40MHz_2x20MHz_9p9MHzOffs_NCP_20Slot_qpsk_FDD_CC0Ref_HiSilicon";
				break; 
			}
		case (lte_fdd_15MHz_UL_NCP_75rb_2slot_122p88MHzSrc_23p04MHzMsr) :
			{ 
				waveformName = "lte_fdd_15MHz_UL_NCP_75rb_2slot_122p88MHzSrc_23p04MHzMsr";
				break; 
			}
		case (lteUplink_bw_15MHz_CP_NCP_RB_75_RBOffset_0_SF_4_TDD) :
			{ 
				waveformName = "lteUplink_bw_15MHz_CP_NCP_RB_75_RBOffset_0_SF_4_TDD_16qm_SourceFs_184320000_RefFs_23040000_RefBurst1";
				break; 
			}
        case (lteUplink_fdd_1p4MHz_rb6_rboff0_ncp_fs21p12MHz_ref21p12MHz) :
            {
				waveformName = "lte-ul_fdd_1.4MHz_cell0_rb6_rboff0_seed1_ncp_filt-wide_fs21.12MHz_ref21.12MHz";
				break;                 
            }
        case (lteUplink_fdd_20MHz_rb100_rboff0_ncp_fs59p52MHz_ref59p52MHz) :
            {
				waveformName = "lte-ul_fdd_20MHz_cell0_rb100_rboff0_seed1_ncp_filt-wide_fs59.52MHz_ref59.52MHz";
				break;                 
            }
    }	    
	
	StringS		waveformPath		(StringS("./waveforms/") + waveformName+".urf");
	waveformName	= LteWave.GetEnumName()+CONV.FloatToString(LteWave.GetScalarValue());
  //waveformPath.Print();
  //waveformName.Print();
	return waveformPath;

  }


TMResultM LteBaseBandTest(LTEWAVE LteWave, StringS TestID, BoolS Debug)
{       
    TMResultM      localTMResult(TM_NOTEST);
    FloatM         measureEvm;
    FloatM         measureOtherParam;
    StringS        dataName;
    IntS tnum      =getTnum(LteWave);
    IntS           tnum2(2000000);

    
    std::map<IntS, FloatM>  functionalResult;
    
    LTE_BANDWIDTH WaveformBandwidth = getWaveformBandwidth(LteWave);    
    LTE_CP_TYPE CpType = getCpType(LteWave);
    
    EVMPARAMS.TestData.clear();
    EVMPARAMS.limitTest.clear();
    LteTest waveformUnderTest;   
    waveformUnderTest.prepareTimeDomainWaveData(LteWave);
    measureEvm=waveformUnderTest.LteEvmTest(WaveformBandwidth, CpType, LTE_FREE_RUN);
    dataName = TestID + "_evm_no_noise";
    EVMPARAMS.limitTest[tnum] = measureEvm;
   
    waveformUnderTest.addNoise(0.004, 42);
    measureEvm=waveformUnderTest.LteEvmTest(WaveformBandwidth, CpType, LTE_FREE_RUN);
    dataName = TestID + "_evm_noise_001";
    ++tnum;
    EVMPARAMS.limitTest[tnum] = measureEvm;

    
    waveformUnderTest.addNoise(0.008, 42);
    measureEvm=waveformUnderTest.LteEvmTest(WaveformBandwidth, CpType, LTE_FREE_RUN);
    dataName = TestID + "_evm_noise_002";
    ++tnum;
    EVMPARAMS.limitTest[tnum] = measureEvm;

    
    waveformUnderTest.setOptions(false, false,  true);
    measureEvm=waveformUnderTest.LteEvmTest(WaveformBandwidth, CpType, LTE_FREE_RUN);
    measureOtherParam=waveformUnderTest.Ltegainimbalancedata(WaveformBandwidth, CpType, LTE_FREE_RUN);
    dataName = TestID + "_evm_option001N";
    ++tnum;
    EVMPARAMS.limitTest[tnum] = measureEvm;
    functionalResult[tnum2] =measureOtherParam;
    ++tnum2;
    measureOtherParam=waveformUnderTest.LtequadratureErrordegdata(WaveformBandwidth, CpType, LTE_FREE_RUN);
    functionalResult[tnum2] =measureOtherParam;
    

    
    waveformUnderTest.setOptions(false, true,  false);
    measureEvm=waveformUnderTest.LteEvmTest(WaveformBandwidth, CpType, LTE_FREE_RUN);
    dataName = TestID + "_evm_option010N";
    ++tnum;
    EVMPARAMS.limitTest[tnum] = measureEvm;

    
     
    waveformUnderTest.setOptions(false, true, true);
    measureEvm=waveformUnderTest.LteEvmTest(WaveformBandwidth, CpType, LTE_FREE_RUN);
    measureOtherParam=waveformUnderTest.Ltegainimbalancedata(WaveformBandwidth, CpType, LTE_FREE_RUN);
    dataName = TestID + "_evm_option011N";
    ++tnum;
    ++tnum2;
    EVMPARAMS.limitTest[tnum] = measureEvm;
    functionalResult[tnum2] =measureOtherParam;
    ++tnum2;
    measureOtherParam=waveformUnderTest.LtequadratureErrordegdata(WaveformBandwidth, CpType, LTE_FREE_RUN);
    functionalResult[tnum2] =measureOtherParam;
    
    waveformUnderTest.setOptions(true,  false, false);
    measureEvm=waveformUnderTest.LteEvmTest(WaveformBandwidth, CpType, LTE_FREE_RUN);
    measureOtherParam=waveformUnderTest.LteiqOffsetdata(WaveformBandwidth, CpType, LTE_FREE_RUN);
    dataName = TestID + "_evm_option100N";
    ++tnum;
    ++tnum2;
    EVMPARAMS.limitTest[tnum] = measureEvm;
    functionalResult[tnum2] =measureOtherParam;
    
    waveformUnderTest.setOptions(true,  false,  true);
    measureEvm=waveformUnderTest.LteEvmTest(WaveformBandwidth, CpType, LTE_FREE_RUN);
    measureOtherParam=waveformUnderTest.Ltegainimbalancedata(WaveformBandwidth, CpType, LTE_FREE_RUN);
    dataName = TestID + "_evm_option101N";
    ++tnum;
    ++tnum2;
    EVMPARAMS.limitTest[tnum] = measureEvm;
    functionalResult[tnum2] =measureOtherParam;
    ++tnum2;
    measureOtherParam=waveformUnderTest.LtequadratureErrordegdata(WaveformBandwidth, CpType, LTE_FREE_RUN);
    functionalResult[tnum2] =measureOtherParam;
    ++tnum2;
    measureOtherParam=waveformUnderTest.LteiqOffsetdata(WaveformBandwidth, CpType, LTE_FREE_RUN);
    functionalResult[tnum2] =measureOtherParam;    
    
    waveformUnderTest.setOptions(true,  true,  false);
    measureEvm=waveformUnderTest.LteEvmTest(WaveformBandwidth, CpType, LTE_FREE_RUN);
    measureOtherParam=waveformUnderTest.LteiqOffsetdata(WaveformBandwidth, CpType, LTE_FREE_RUN);
    dataName = TestID + "_evm_option110N";
    ++tnum;
    EVMPARAMS.limitTest[tnum] = measureEvm;
    ++tnum2;
    functionalResult[tnum2] =measureOtherParam;

    waveformUnderTest.setOptions(true,  true,  true);
    measureEvm=waveformUnderTest.LteEvmTest(WaveformBandwidth, CpType, LTE_FREE_RUN);
    measureOtherParam=waveformUnderTest.Ltegainimbalancedata(WaveformBandwidth, CpType, LTE_FREE_RUN);
    dataName = TestID + "_evm_option111N";
    ++tnum;
    ++tnum2;
    EVMPARAMS.limitTest[tnum] = measureEvm; 
    functionalResult[tnum2] =measureOtherParam;
    ++tnum2;
    measureOtherParam=waveformUnderTest.LtequadratureErrordegdata(WaveformBandwidth, CpType, LTE_FREE_RUN);
    functionalResult[tnum2] =measureOtherParam;
    ++tnum2;
    measureOtherParam=waveformUnderTest.LteiqOffsetdata(WaveformBandwidth, CpType, LTE_FREE_RUN);
    functionalResult[tnum2] =measureOtherParam;  
    

    waveformUnderTest.prepareTimeDomainWaveData(LteWave);
    waveformUnderTest.addOffset(0.01);
    
    waveformUnderTest.setOptions(false, false, false);
    measureEvm=waveformUnderTest.LteEvmTest(WaveformBandwidth, CpType, LTE_FREE_RUN);
    dataName = TestID + "_evm_option000oN";
    ++tnum;
    EVMPARAMS.limitTest[tnum] = measureEvm;
 
    
    waveformUnderTest.setOptions(false, false,  true);
    measureEvm=waveformUnderTest.LteEvmTest(WaveformBandwidth, CpType, LTE_FREE_RUN);
    dataName = TestID + "_evm_option001oN";
    ++tnum;
    EVMPARAMS.limitTest[tnum] = measureEvm;

    
    waveformUnderTest.setOptions(false, true,  false);
    measureEvm=waveformUnderTest.LteEvmTest(WaveformBandwidth, CpType, LTE_FREE_RUN);
    dataName = TestID + "_evm_option010oN";
    ++tnum;
    EVMPARAMS.limitTest[tnum] = measureEvm;

    
    
    waveformUnderTest.setOptions(false, true,  true);
    measureEvm=waveformUnderTest.LteEvmTest(WaveformBandwidth, CpType, LTE_FREE_RUN);
    dataName = TestID + "_evm_option011oN";
    ++tnum;
    EVMPARAMS.limitTest[tnum] = measureEvm;

    
    waveformUnderTest.setOptions(true,  false, false);
    measureEvm=waveformUnderTest.LteEvmTest(WaveformBandwidth, CpType, LTE_FREE_RUN);
    dataName = TestID + "_evm_option100oN";
    ++tnum;
    EVMPARAMS.limitTest[tnum] = measureEvm;

    
    waveformUnderTest.setOptions(true,  false,  true);
    measureEvm=waveformUnderTest.LteEvmTest(WaveformBandwidth, CpType, LTE_FREE_RUN);
    dataName = TestID + "_evm_option101oN";
    ++tnum;
    EVMPARAMS.limitTest[tnum] = measureEvm;

    
    waveformUnderTest.setOptions(true,  true,  false);
    measureEvm=waveformUnderTest.LteEvmTest(WaveformBandwidth, CpType, LTE_FREE_RUN);
    dataName = TestID + "_evm_option110oN";
    ++tnum;
    EVMPARAMS.limitTest[tnum] = measureEvm;


    waveformUnderTest.setOptions(true,  true,  true);
    measureEvm=waveformUnderTest.LteEvmTest(WaveformBandwidth, CpType, LTE_FREE_RUN);
    dataName = TestID + "_evm_option111oN";
    ++tnum;
    EVMPARAMS.limitTest[tnum] = measureEvm; 

    
    waveformUnderTest.prepareTimeDomainWaveData(LteWave);
    waveformUnderTest.addIqimbalance(true);
    
    waveformUnderTest.setOptions(false, false, false);
    measureEvm=waveformUnderTest.LteEvmTest(WaveformBandwidth, CpType, LTE_FREE_RUN);
    dataName = TestID + "_evm_option000ioN";
    ++tnum;
    EVMPARAMS.limitTest[tnum] = measureEvm; 
 
 
    
    waveformUnderTest.setOptions(false, false,  true);
    measureEvm=waveformUnderTest.LteEvmTest(WaveformBandwidth, CpType, LTE_FREE_RUN);
    dataName = TestID + "_evm_option001ioN";
    ++tnum;
    EVMPARAMS.limitTest[tnum] = measureEvm; 
 

    
    waveformUnderTest.setOptions(false, true,  false);
    measureEvm=waveformUnderTest.LteEvmTest(WaveformBandwidth, CpType, LTE_FREE_RUN);
    dataName = TestID + "_evm_option010ioN";
    ++tnum;
    EVMPARAMS.limitTest[tnum] = measureEvm; 


    
    
    waveformUnderTest.setOptions(false, true,  true);
    measureEvm=waveformUnderTest.LteEvmTest(WaveformBandwidth, CpType, LTE_FREE_RUN);
    dataName = TestID + "_evm_option011ioN";
    ++tnum;
    EVMPARAMS.limitTest[tnum] = measureEvm; 


    
    waveformUnderTest.setOptions(true,  false, false);
    measureEvm=waveformUnderTest.LteEvmTest(WaveformBandwidth, CpType, LTE_FREE_RUN);
    dataName = TestID + "_evm_option100ioN";
    ++tnum;
    EVMPARAMS.limitTest[tnum] = measureEvm; 
 
 
    
    waveformUnderTest.setOptions(true,  false,  true);
    measureEvm=waveformUnderTest.LteEvmTest(WaveformBandwidth, CpType, LTE_FREE_RUN);
    dataName = TestID + "_evm_option101ioN";
    ++tnum;
    EVMPARAMS.limitTest[tnum] = measureEvm; 

   
    waveformUnderTest.setOptions(true,  true,  false);
    measureEvm=waveformUnderTest.LteEvmTest(WaveformBandwidth, CpType, LTE_FREE_RUN);
    dataName = TestID + "_evm_option110ioN";
    ++tnum;
    EVMPARAMS.limitTest[tnum] = measureEvm; 



    waveformUnderTest.setOptions(true,  true,  true);
    measureEvm=waveformUnderTest.LteEvmTest(WaveformBandwidth, CpType, LTE_FREE_RUN);
    dataName = TestID + "_evm_option111ioN";
    ++tnum;
    EVMPARAMS.limitTest[tnum] = measureEvm; 


    waveformUnderTest.prepareTimeDomainWaveData(LteWave);
    waveformUnderTest.setOptions(true,  true,  true);
    measureEvm=waveformUnderTest.LteEvmTest(WaveformBandwidth, CpType, LTE_FREE_RUN);
    dataName = TestID + "_evm_option00_111";
    ++tnum;
    EVMPARAMS.limitTest[tnum] = measureEvm; 
    
    waveformUnderTest.addCarrierRotationError(90);    
    measureEvm=waveformUnderTest.LteEvmTest(WaveformBandwidth, CpType, LTE_FREE_RUN);
    dataName = TestID + "_evm_option90_111";
    ++tnum;
    EVMPARAMS.limitTest[tnum] = measureEvm; 
    
    waveformUnderTest.addCarrierRotationError(90); 
    measureEvm=waveformUnderTest.LteEvmTest(WaveformBandwidth, CpType, LTE_FREE_RUN);
    dataName = TestID + "_evm_option180_111";
    ++tnum;
    EVMPARAMS.limitTest[tnum] = measureEvm; 
    
    waveformUnderTest.addCarrierRotationError(90);     
    measureEvm=waveformUnderTest.LteEvmTest(WaveformBandwidth, CpType, LTE_FREE_RUN);
    dataName = TestID + "_evm_option270_111";
    ++tnum;
    EVMPARAMS.limitTest[tnum] = measureEvm; 
    
    waveformUnderTest.addCarrierRotationError(90);     
    measureEvm=waveformUnderTest.LteEvmTest(WaveformBandwidth, CpType, LTE_FREE_RUN);
    dataName = TestID + "_evm_option360_111";
    ++tnum;
    EVMPARAMS.limitTest[tnum] = measureEvm; 
    
    waveformUnderTest.addPhaseError(20.0);
    measureEvm=waveformUnderTest.LteEvmTest(WaveformBandwidth, CpType, LTE_FREE_RUN);
    dataName = TestID + "_evm_phaseError20Hz_111";
    ++tnum;
    EVMPARAMS.limitTest[tnum] = measureEvm; 
    
    waveformUnderTest.setOptions(false,  false,  false);
    measureEvm=waveformUnderTest.LteEvmTest(WaveformBandwidth, CpType, LTE_FREE_RUN);
    dataName = TestID + "_evm_option00_000";
    ++tnum;
    EVMPARAMS.limitTest[tnum] = measureEvm; 
    
    waveformUnderTest.addCarrierRotationError(90);    
    measureEvm=waveformUnderTest.LteEvmTest(WaveformBandwidth, CpType, LTE_FREE_RUN);
    dataName = TestID + "_evm_option90_000";
    ++tnum;
    EVMPARAMS.limitTest[tnum] = measureEvm; 
    
    waveformUnderTest.addCarrierRotationError(90); 
    measureEvm=waveformUnderTest.LteEvmTest(WaveformBandwidth, CpType, LTE_FREE_RUN);
    dataName = TestID + "_evm_option180_000";
    ++tnum;
    EVMPARAMS.limitTest[tnum] = measureEvm; 
    
    waveformUnderTest.addCarrierRotationError(90);     
    measureEvm=waveformUnderTest.LteEvmTest(WaveformBandwidth, CpType, LTE_FREE_RUN);
    dataName = TestID + "_evm_option270_000";
    ++tnum;
    EVMPARAMS.limitTest[tnum] = measureEvm; 
    
    waveformUnderTest.addCarrierRotationError(90);     
    measureEvm=waveformUnderTest.LteEvmTest(WaveformBandwidth, CpType, LTE_FREE_RUN);
    dataName = TestID + "_evm_option360_000";
    ++tnum;
    EVMPARAMS.limitTest[tnum] = measureEvm; 
    
    waveformUnderTest.addPhaseError(20.0);
    measureEvm=waveformUnderTest.LteEvmTest(WaveformBandwidth, CpType, LTE_FREE_RUN);
    dataName = TestID + "_evm_phaseError20Hz_000";
    ++tnum;
    EVMPARAMS.limitTest[tnum] = measureEvm; 
 
 
    tnum=getTnum(LteWave);
    
    for(std::map<IntS, FloatM>::iterator it = EVMPARAMS.limitTest.begin(); it != EVMPARAMS.limitTest.end(); it++)
    {   

            DLOGMOD.ValueLS(it->second, it->first, localTMResult);
            //(it->second).Print();
            
    }
    ProfileTT::SnapProfileTTime(TestID);

        for(std::map<IntS, FloatM>::iterator it = functionalResult.begin(); it != functionalResult.end(); it++)
    {       
        DLOGMOD.ValueLS(it->second, it->first, localTMResult);
        //(it->second).Print();
        
    }



    return localTMResult;
}


TMResultM LteCarrierRotationandPhaseErrorTest(LTEWAVE LteWave, StringS TestID, BoolS Debug)
{       
    TMResultM      localTMResult(TM_NOTEST);
    FloatM         measureEvm;
    StringS        dataName;
    IntS           tnum(LTE_TESTS);
    LTE_BANDWIDTH WaveformBandwidth = getWaveformBandwidth(LteWave);
    LTE_CP_TYPE CpType = getCpType(LteWave);
    
    LteTest waveformUnderTest;
    waveformUnderTest.prepareTimeDomainWaveData(LteWave);
    waveformUnderTest.setOptions(true,  true,  true);
    measureEvm=waveformUnderTest.LteEvmTest(WaveformBandwidth, LTE_NCP, LTE_FREE_RUN);
    dataName = TestID + "_evm_option00";

    
    waveformUnderTest.addCarrierRotationError(90);    
    measureEvm=waveformUnderTest.LteEvmTest(WaveformBandwidth, LTE_NCP, LTE_FREE_RUN);
    dataName = TestID + "_evm_option90";

    
    waveformUnderTest.addCarrierRotationError(90); 
    measureEvm=waveformUnderTest.LteEvmTest(WaveformBandwidth, LTE_NCP, LTE_FREE_RUN);
    dataName = TestID + "_evm_option180";

    
    waveformUnderTest.addCarrierRotationError(90);     
    measureEvm=waveformUnderTest.LteEvmTest(WaveformBandwidth, LTE_NCP, LTE_FREE_RUN);
    dataName = TestID + "_evm_option270";

    
    waveformUnderTest.addCarrierRotationError(90);     
    measureEvm=waveformUnderTest.LteEvmTest(WaveformBandwidth, LTE_NCP, LTE_FREE_RUN);
    dataName = TestID + "_evm_option360";

    
    waveformUnderTest.setOptions(false,  false,  false);
    measureEvm=waveformUnderTest.LteEvmTest(WaveformBandwidth, LTE_NCP, LTE_FREE_RUN);
    dataName = TestID + "_evm_option00";

    
    waveformUnderTest.addCarrierRotationError(90);    
    measureEvm=waveformUnderTest.LteEvmTest(WaveformBandwidth, LTE_NCP, LTE_FREE_RUN);
    dataName = TestID + "_evm_option90";

    
    waveformUnderTest.addCarrierRotationError(90); 
    measureEvm=waveformUnderTest.LteEvmTest(WaveformBandwidth, LTE_NCP, LTE_FREE_RUN);
    dataName = TestID + "_evm_option180";

    
    waveformUnderTest.addCarrierRotationError(90);     
    measureEvm=waveformUnderTest.LteEvmTest(WaveformBandwidth, LTE_NCP, LTE_FREE_RUN);
    dataName = TestID + "_evm_option270";

    
    waveformUnderTest.addCarrierRotationError(90);     
    measureEvm=waveformUnderTest.LteEvmTest(WaveformBandwidth, LTE_NCP, LTE_FREE_RUN);
    dataName = TestID + "_evm_option360";

    
    waveformUnderTest.addPhaseError(20.0);
    measureEvm=waveformUnderTest.LteEvmTest(WaveformBandwidth, LTE_NCP, LTE_FREE_RUN);
    dataName = TestID + "_evm_phaseError20Hz";

       
    return localTMResult;
}


void LteTest::addOffset(FloatS amount)
{
    MeasuredTimeDomainWaveform       = (BBTimeDomainWaveform/myWaveform.bbSamples) + amount;
}

#if 0
void LteTest::addNoise(FloatS sigma)
{
    FloatS1D whiteNoise                (BBTimeDomainWaveform.GetSize());
    //VSA.Math.GaussianNoise             (0.0, sigma, whiteNoise);
    unsigned index;
    double uniform1, uniform2, gauss, powr;
    srand((unsigned)42);
    double *start, *end;

    whiteNoise.GetPointers(start,end);
    for(index=0; index< whiteNoise; index)
   {
       do {
		uniform1 =2.0 * ((double)rand()/(double)RAND_MAX);
		uniform2 =2.0 * ((double)rand()/(double)RAND_MAX);

		uniform1 -= 1.0;
		uniform2 -= 1.0;
		powr = uniform1*uniform1 + uniform2*uniform2;
       } while (powr>=1.0);
       powr = MATH.Sqrt((-2.0*MATH.Ln(FloatS(powr)))/FloatS(powr));
       gauss = uniform1*powr;
       start[index] = gauss*sigma;
   }

    MeasuredTimeDomainWaveform       = (BBTimeDomainWaveform/myWaveform.bbSamples) + whiteNoise;
}
#endif

void LteTest::addNoise(FloatS sigma, unsigned Seed)
{
    FloatS1D whiteNoise                (BBTimeDomainWaveform.GetSize());
    //VSA.Math.GaussianNoise             (0.0, sigma, whiteNoise);
    UnsignedS noiseSize= whiteNoise.GetSize(); 
    int index;
    double uniform1, uniform2, gauss, powr;
    srand((unsigned)Seed);
    double *start, *end;

    whiteNoise.GetPointers(start,end);
    for(index=0; index< noiseSize; index++)
   {
       do {
		uniform1 =2.0 * ((double)rand()/(double)RAND_MAX);
		uniform2 =2.0 * ((double)rand()/(double)RAND_MAX);

		uniform1 -= 1.0;
		uniform2 -= 1.0;
		powr = uniform1*uniform1 + uniform2*uniform2;
       } while (powr>=1.0);
       powr = MATH.Sqrt((-2.0*MATH.Ln(FloatS(powr)))/FloatS(powr));
       gauss = uniform1*powr;
       start[index] = gauss*sigma;
   }

    MeasuredTimeDomainWaveform       = (BBTimeDomainWaveform/myWaveform.bbSamples) + whiteNoise;
}

void LteTest::addIqimbalance(BoolS idata)
{

    FloatM1D Iarray;
    FloatM1D Qarray;    
    VSA.Math.DeInterleaveComplex(BBTimeDomainWaveform,Iarray,Qarray);


    if (idata==true)
    {
    Iarray=0.99*Iarray;
    VSA.Math.InterleaveComplex(Iarray,Qarray,MeasuredTimeDomainWaveform);
    }
    else
    {
    Qarray=0.99*Qarray;
    VSA.Math.InterleaveComplex(Iarray,Qarray,MeasuredTimeDomainWaveform);
    }
}

void LteTest::addCarrierRotationError(FloatS phaseShift)
{

    FloatM1D Iarray;
    FloatM1D Qarray;    
    VSA.Math.DeInterleaveComplex(MeasuredTimeDomainWaveform,Iarray,Qarray);
    VSA.Math.CarrierRotation(Iarray, Qarray, phaseShift);
    VSA.Math.InterleaveComplex(Iarray,Qarray,MeasuredTimeDomainWaveform);
}

void LteTest::addPhaseError(FloatS phaseShift)
{    
    MeasuredTimeDomainWaveform = BBTimeDomainWaveform;
    VSA.Math.FrequencyCorrect(MeasuredTimeDomainWaveform, myWaveform.refSampleRate, phaseShift);
}


void LteTest::setOptions(BoolS DcOffsetCorrection, BoolS DataEqualizer, BoolS IqImbalanceCalc )
{
    
    options.enableDcOffsetCorrection                     = DcOffsetCorrection; //default is false
       
    options.enableDataEqualizer                          = DataEqualizer;     //default is false
    
    options.enableIqImbalanceCalc                        = IqImbalanceCalc;      //default is false

}

FloatM LteTest::LteEvmTest(LTE_BANDWIDTH Bw, LTE_CP_TYPE CPtype, LTE_TRIGGER Trigger)
{
    
    //VSAPlotter::PLOT.BasicLine(name, "abc", "def",myWaveform.refArray);
    VSA.LTE.UplinkEvm(MeasuredTimeDomainWaveform, myWaveform.refArray, Bw, CPtype, Trigger, 0, myWaveform.refSampleRate, options, results, false);
    //DLOG.Value(UTL_VOID, results.evm, 0.0, 1.0);

    
    return results.evm;
}


FloatM LteTest::LteiqOffsetdata(LTE_BANDWIDTH Bw, LTE_CP_TYPE CPtype, LTE_TRIGGER Trigger)
{
    VSA.LTE.UplinkEvm(MeasuredTimeDomainWaveform, myWaveform.refArray, Bw, CPtype, Trigger, 0, myWaveform.refSampleRate, options, results, false);
    return results.iqOffsetdB;
}

FloatM LteTest::Ltegainimbalancedata(LTE_BANDWIDTH Bw, LTE_CP_TYPE CPtype, LTE_TRIGGER Trigger)
{
    VSA.LTE.UplinkEvm(MeasuredTimeDomainWaveform, myWaveform.refArray, Bw, CPtype, Trigger, 0, myWaveform.refSampleRate, options, results, false);
    return results.gainImbalancedB;
}

FloatM LteTest::LtequadratureErrordegdata(LTE_BANDWIDTH Bw, LTE_CP_TYPE CPtype, LTE_TRIGGER Trigger)
{
    VSA.LTE.UplinkEvm(MeasuredTimeDomainWaveform, myWaveform.refArray, Bw, CPtype, Trigger, 0, myWaveform.refSampleRate, options, results, false);
    return results.quadratureErrorDeg;
}

TMResultM LteBaseBandBackgroundCalcsTest(LTEWAVE LteWave, StringS TestID, BoolS Debug)
{
    TMResultM  localTMResult(TM_NOTEST);
    
    LteTest waveformUnderTest;   
    waveformUnderTest.prepareTimeDomainWaveData(LteWave);
    
    LTE_BANDWIDTH Bw = getWaveformBandwidth(LteWave);    
    LTE_CP_TYPE CpType = getCpType(LteWave);
    LtemDemodOptions opts;
    opts.enableDcOffsetCorrection = false;
    opts.enableDataEqualizer      = false;
    opts.enableIqImbalanceCalc    = true;   
    opts.enableCfoCorrection      = false; 
    opts.enableEvmWindow          = true;
    
    BoolS result(true);
    UnsignedS measOverSamplingRatio = 1;
    result &= waveformUnderTest.LteBackgroundCalcsTest(Bw, CpType, LTE_FREE_RUN, opts, measOverSamplingRatio);
    
    measOverSamplingRatio = 2;
    result &= waveformUnderTest.LteBackgroundCalcsTest(Bw, CpType, LTE_FREE_RUN, opts, measOverSamplingRatio);

    measOverSamplingRatio = 4;
    result &= waveformUnderTest.LteBackgroundCalcsTest(Bw, CpType, LTE_FREE_RUN, opts, measOverSamplingRatio);
     
    if (result == BoolS(true))
       localTMResult = TM_PASS;
    else
       localTMResult = TM_FAIL; 
    
    return localTMResult;
}

TMResultM LteBaseBandBackgroundCalcsAclrTest(StringS captureFilePath, LTEWAVE LteWave, StringS TestID, BoolS Debug)
{
    TMResultM  localTMResult(TM_NOTEST);
    
    LteTest waveformUnderTest;   
    waveformUnderTest.prepareTimeDomainWaveData(LteWave);
    
    LTE_BANDWIDTH Bw = getWaveformBandwidth(LteWave);    
    LTE_CP_TYPE CpType = getCpType(LteWave);
    LtemDemodOptions opts;
    opts.enableDcOffsetCorrection = false;
    opts.enableDataEqualizer      = false;
    opts.enableIqImbalanceCalc    = true;   
    opts.enableCfoCorrection      = false; 
    opts.enableEvmWindow          = true;
    
    BoolS result(true);
    FloatS1D aclrRefData;
    
    /*
    ACLR EUTRA  Upper Channel : -47.6727
    ACLR EUTRA  Lower Channel : -51.4823
    ACLR UTRA1  Upper Channel : -62.2725
    ACLR UTRA1  Lower Channel : -63.2694
    
    ACLR EUTRA  Upper Channel : -54.1752
    ACLR EUTRA  Lower Channel : -53.3247
    ACLR UTRA1  Upper Channel : -57.7735
    ACLR UTRA1  Lower Channel : -57.1548
    ACLR UTRA2  Upper Channel : -60.0459
    ACLR UTRA2  Lower Channel : -59.2352 
    */
    
    
    if (LteWave == lteUplink_fdd_1p4MHz_rb6_rboff0_ncp_fs21p12MHz_ref21p12MHz){
        aclrRefData.Resize(4); 
        aclrRefData[0] = -47.6727;  //ACLR EUTRA  Upper Channel
        aclrRefData[1] = -51.4823;  //ACLR EUTRA  Lower Channel
        aclrRefData[2] = -62.2725;  //ACLR UTRA1  Upper Channel
        aclrRefData[3] = -63.2694;  //ACLR UTRA1  Lower Channel
    }    
    else if (LteWave == lteUplink_fdd_20MHz_rb100_rboff0_ncp_fs59p52MHz_ref59p52MHz){
        aclrRefData.Resize(6); 
        aclrRefData[0] = -54.1752;  //ACLR EUTRA  Upper Channel
        aclrRefData[1] = -53.3247;  //ACLR EUTRA  Lower Channel
        aclrRefData[2] = -57.7735;   //ACLR UTRA1  Upper Channel
        aclrRefData[3] = -57.1548;   //ACLR UTRA1  Lower Channel
        aclrRefData[4] = -60.0459;  //ACLR UTRA2  Upper Channel
        aclrRefData[5] = -59.2352;  //ACLR UTRA2  Lower Channel   
    }
    FloatM1D aclrRefDataM(aclrRefData);
        
    result &= waveformUnderTest.LteBackgroundCalcsAclrTest(captureFilePath, Bw, CpType, LTE_FREE_RUN, opts, aclrRefDataM);
    
    if (result == BoolS(true))
       localTMResult = TM_PASS;
    else
       localTMResult = TM_FAIL; 
    
    return localTMResult;
        
}

// running 3 calculations in parallel
TMResultM LteEvmTestBckgrndCalc3x(LTEWAVE waveNameEnum1, FloatS minEvm1, FloatS maxEvm1,
                LTEWAVE waveNameEnum2, FloatS minEvm2, FloatS maxEvm2,
                LTEWAVE waveNameEnum3, FloatS minEvm3, FloatS maxEvm3,
                BoolS dcOffset, 
                IntS  demodSyncMode)
{
    TMResultM  localTMResult(TM_PASS);    

    LteWaveformData waveform1, waveform2, waveform3;
    StringS     pathWave;
    StringS     nameWave;
    StringS     waveformPath;
    StringS     waveformName1, waveformName2, waveformName3;
    static bool firstRun = true;
    
    waveformPath = getWaveformLte(waveNameEnum1, waveformName1);
    //waveformPath.Print();
    waveform1.LoadFromFile("myWvf1",waveformPath);
        
    // load 2nd waveform
    waveformPath = getWaveformLte(waveNameEnum2, waveformName2);
    //waveformPath.Print();
    waveform2.LoadFromFile("myWvf2",waveformPath);
        
    // load 3rd waveform
    waveformPath = getWaveformLte(waveNameEnum3, waveformName3);
    //waveformPath.Print();
    waveform3.LoadFromFile("myWvf3",waveformPath);
    
    FloatM1D simDataM1, simDataM2, simDataM3;
    FloatM1D resampledSimDataM1, resampledSimDataM2, resampledSimDataM3;
    
    VSA.Math.InterleaveComplex(waveform1.iArray, waveform1.qArray, simDataM1);
    VSA.Math.InterleaveComplex(waveform2.iArray, waveform2.qArray, simDataM2);
    VSA.Math.InterleaveComplex(waveform3.iArray, waveform3.qArray, simDataM3);
    
    if (true)
    {    
        Channelizer chan(waveform1.bbSampleRate, true);
        IntS chanNum = chan.AddChannel(0, waveform1.refSampleRate, waveform1.refSampleRate);
        chan.Channelize(simDataM1);
        chan.RetrieveTimeDomain(chanNum, resampledSimDataM1);
        
        Channelizer chan2(waveform2.bbSampleRate, true);
        IntS chanNum2 = chan2.AddChannel(0, waveform2.refSampleRate, waveform2.refSampleRate);
        chan2.Channelize(simDataM2);
        chan2.RetrieveTimeDomain(chanNum2, resampledSimDataM2);
        
        Channelizer chan3(waveform3.bbSampleRate, true);
        IntS chanNum3 = chan3.AddChannel(0, waveform3.refSampleRate, waveform3.refSampleRate);
        chan3.Channelize(simDataM3);
        chan3.RetrieveTimeDomain(chanNum3, resampledSimDataM3);
        
        //FloatM1D noise(simDataM.GetSize());
        //VSA.Math.GaussianNoise(0, 100, noise);
        //simDataM = simDataM + noise;
    }
    else
    {
        resampledSimDataM1 = simDataM1;
        resampledSimDataM2 = simDataM2;
        resampledSimDataM3 = simDataM3;
    }
    
    
    ////////////////////////////////////////////////////
    //                  Source Setup                //
    /////////////////////////////////////////////////  
    //PinM   SourcePin        ("RfMeasure");
    FloatS frequency        (3.6e9);
    FloatS level            (0.0);
    //VSA.HW.SetSourcePowerMode(RF_POWER_PEAK);
    //VSA.HW.SourceWaveform(SourcePin, "wave" , frequency, level, waveform1.iArray, waveform1.qArray, waveform1.bbSampleRate, 100MHz, true);
    
    //std::cout<< "before PIN measure" << std::endl;
    ////////////////////////////////////////////////////
    //                   Measure Setup                //
    ///////////////////////////////////////////////////
    PinM MeasurePin1("RfMeasure"); 
    PinM MeasurePin2("RfMeasure");  
    PinM MeasurePin3("RfMeasure");  
    
    //std::cout<< "after PIN measure" << std::endl;
    
    FloatS measSampleRate   = waveform1.bbSampleRate; 
    FloatS period           = waveform1.bbSamples/waveform1.bbSampleRate;
    FloatS samples;
    if(true) //SYS.TesterSimulated()) 
        { samples = resampledSimDataM1.GetSize()/2; }
    else 
        { samples = MATH.Round(period*measSampleRate); }
        
    FloatS LOOffset         = -250e6;
    FloatS utpAverages      (1);
    FloatS digFilter        (900e6);
    FloatS ifFilter         (1000e6);
    FloatS digLO            (MATH.Abs(LOOffset));
    StringS setup("rfSetup");
    RF.DefineSetup(setup, MeasurePin1, RF_MEASURE);
    RF.ResolveSetup(setup);
    RF.SelectSetup(setup); 
    RF.SetDigitizer(MeasurePin1, measSampleRate, samples, digFilter, RF_HIGH_PRECISION, utpAverages,
                                RF_AVERAGE_UTP, 1, MATH.Abs(digLO), RF_LO_FREQUENCY, digLO);                             
    RF.SetMeasureUser(MeasurePin1, RF_SCALAR, level, frequency, LOOffset, RF_FILTER_LOW_PASS,
                      1e9, 400e6, RF_PERFORMANCE_HIGH_SNR);
    RF.Prepare();
    FloatS bandwidth        = measSampleRate;
    RF.StartMeasure(MeasurePin1);
    RF.Wait(MeasurePin1);
    
    
    ////////////////////////////////////////////////////
    //Buffered Demod
    ///////////////////////////////////////////////////
    LteCalc calcObj ("lteCalc1", MeasurePin1 );
    LteCalc calcObj2("lteCalc2", MeasurePin2 );
    LteCalc calcObj3("lteCalc3", MeasurePin3 );
    
    // =============== Set Signal Options =====================================================
    calcObj.DemodLoadReferenceData(waveform1, true);
    calcObj2.DemodLoadReferenceData(waveform2, true);
    calcObj3.DemodLoadReferenceData(waveform3, true);
    
    calcObj.SignalDescribeFromWaveform(waveform1);
    calcObj2.SignalDescribeFromWaveform(waveform2);
    calcObj3.SignalDescribeFromWaveform(waveform3);
    
    // =============== Set Demod Options =====================================================
    calcObj.DemodEnableDcOffsetCorrection(dcOffset);
    calcObj.DemodSetDebugFlag(false);
    calcObj.SignalSetSampleRate(waveform1.refSampleRate);
    calcObj.DemodEnableConstellationResult(false);
    calcObj.DemodEnableEvmResult(true);
    calcObj.DemodEnableTimeDomainResult(false);
    calcObj.DemodEnable(true);  
    
    calcObj2.DemodEnableDcOffsetCorrection(dcOffset);
    calcObj2.DemodSetDebugFlag(false);
    calcObj2.SignalSetSampleRate(waveform2.refSampleRate);
    calcObj2.DemodEnableConstellationResult(false);
    calcObj2.DemodEnableEvmResult(true);
    calcObj2.DemodEnableTimeDomainResult(false);
    calcObj2.DemodEnable(true);  
    
    calcObj3.DemodEnableDcOffsetCorrection(dcOffset);
    calcObj3.DemodSetDebugFlag(false);
    calcObj3.SignalSetSampleRate(waveform3.refSampleRate);
    calcObj3.DemodEnableConstellationResult(false);
    calcObj3.DemodEnableEvmResult(true);
    calcObj3.DemodEnableTimeDomainResult(false);
    calcObj3.DemodEnable(true);  
    
    switch (demodSyncMode)
    {
        case 0:
        {   calcObj.DemodSetSyncMode(LTE_FREE_RUN);
            calcObj2.DemodSetSyncMode(LTE_FREE_RUN);
            calcObj3.DemodSetSyncMode(LTE_FREE_RUN);
            break;}
        case 1:
        {   calcObj.DemodSetSyncMode(LTE_TRIGGERED);
            calcObj2.DemodSetSyncMode(LTE_TRIGGERED);
            calcObj3.DemodSetSyncMode(LTE_TRIGGERED);
            break;}
        default:
        {   std::cout<< "Error! This LTE demodulator synchronization mode does not exist! " <<std::endl;
            break;}  
    }
    
    calcObj.DemodSetCalcSamples(resampledSimDataM1.GetSize()/2);
    calcObj2.DemodSetCalcSamples(resampledSimDataM2.GetSize()/2);
    calcObj3.DemodSetCalcSamples(resampledSimDataM3.GetSize()/2);
    
    //    calcObj.Print();
    // ============== Set results options  ===================================================
    
    //std::cout<< "before startCalcs" << std::endl;
    // ============== Start the calculations =================================================
    VSA.HW.StartCalcs(  calcObj, RF_DATA_RAW, resampledSimDataM1);
    VSA.HW.StartCalcs( calcObj2, RF_DATA_RAW, resampledSimDataM2);
    VSA.HW.StartCalcs( calcObj3, RF_DATA_RAW, resampledSimDataM3);
    
    
    //    // ============== Retrieve the results ===================================================
    LteResults lteRes1("lteCalc1", MeasurePin1 );
    LteResults lteRes2("lteCalc2", MeasurePin2 );
    LteResults lteRes3("lteCalc3", MeasurePin3 );
    
    lteRes1.SetDataTimeOut(timeoutLTE);
    lteRes2.SetDataTimeOut(timeoutLTE);
    lteRes3.SetDataTimeOut(timeoutLTE);
    
    
    auto it = ActiveSites.Begin();
    localTMResult |= DLOG.Value(UTL_VOID, lteRes1.DemodGetRmsEvmPercent()[*it], minEvm1, maxEvm1);
    localTMResult |= DLOG.Value(UTL_VOID, lteRes2.DemodGetRmsEvmPercent()[*it], minEvm2, maxEvm2);
    localTMResult |= DLOG.Value(UTL_VOID, lteRes3.DemodGetRmsEvmPercent()[*it], minEvm3, maxEvm3);
    
    /*
    std::cout << "measSampleRate = " << measSampleRate << std::endl;
    std::cout << "waveform1.bbSampleRate = " << waveform1.bbSampleRate << std::endl;
    std::cout << "waveform2.bbSampleRate = " << waveform2.bbSampleRate << std::endl;
    std::cout << "waveform3.bbSampleRate = " << waveform3.bbSampleRate << std::endl;
    calcObj.Print();
    lteRes1.Print();
    calcObj2.Print();
    lteRes2.Print();
    calcObj3.Print();
    lteRes3.Print();
    */
    
    if (localTMResult == TM_FAIL)
    {
        std::cout<<"LteEvmTestBckgrndCalc3x::"<< waveNameEnum1 <<"::DemodSyncMode::"<<demodSyncMode<<"::Evm :"<<lteRes1.DemodGetRmsEvmPercent()[*it]<<std::endl;
        std::cout<<"LteEvmTestBckgrndCalc3x::"<< waveNameEnum2 <<"::DemodSyncMode::"<<demodSyncMode<<"::Evm :"<<lteRes2.DemodGetRmsEvmPercent()[*it]<<std::endl;
        std::cout<<"LteEvmTestBckgrndCalc3x::"<< waveNameEnum3 <<"::DemodSyncMode::"<<demodSyncMode<<"::Evm :"<<lteRes3.DemodGetRmsEvmPercent()[*it]<<std::endl; 
    }
    
    VSA.HW.ClearCalcs();
                                                  
    return(localTMResult);
}

TMResultM LteBaseBandBackgroundCalcCaptureTest(const StringS captureWaveformPath, const StringS refWaveformPath, const FloatS bbBw, const FloatS sampleRate, 
                                        const LTE_BANDWIDTH Bw, const LTE_CP_TYPE CPtype, const LTE_LINK_DIRECTION ld, const LTE_FRAME_STRUCTURE frameType,
                                        const LTE_UD_CONFIG udCfg = LTE_TDD_UD_CONFIG_NONE, FloatS1D aclrRefData = FloatS1D(0))
{
    TMResultM  localTMResult(TM_NOTEST);
    
    UnsignedS osr(2);
    LTE_TRIGGER SyncMode(LTE_FREE_RUN);
    LtemDemodOptions demodOpts;
    demodOpts.enableDcOffsetCorrection = false;
    demodOpts.enableDataEqualizer = false;
    demodOpts.enableIqImbalanceCalc = true;
    demodOpts.enableCfoCorrection = false;
    demodOpts.enableEvmWindow = true;
    demodOpts.dbg = false;
    
    // =============== Create LteWaveformData object from Reference Waveform =================
    
    FloatM1D refArray;
    FloatS refSampleRate;
    if (captureWaveformPath != refWaveformPath)
    {
        if (refWaveformPath.Find(".urf"))
        {
           LteWaveformData refWaveform;
           refWaveform.LoadFromFile("refWvf",refWaveformPath);
           refArray = refWaveform.refArray;
           refSampleRate = refWaveform.refSampleRate;
        }
        else
        {
            FloatS1D refArrayS;
            VSA.Math.GetFloatArray(refWaveformPath, refArrayS, Ascii);
            refArray[*ActiveSites.Begin()] = refArrayS;
        }
    }
    
    // =============== Create LteWaveformData object from Nordic Waveform File ===============
    LteWaveformData captureWaveform;
    FloatS1D cxArray;
    VSA.Math.GetFloatArray(captureWaveformPath, cxArray, Ascii);
    FloatS1D iArray(cxArray.GetSize()/2), qArray(cxArray.GetSize());
    VSA.Math.DeInterleaveComplex(cxArray, iArray, qArray);
    FloatM1D iArrayM(iArray), qArrayM(qArray);
    FloatM nordPAR;
    VSA.Math.PeakToAverage(iArrayM, qArrayM, nordPAR);
    captureWaveform.waveIdString = "nordWvf";
    captureWaveform.channelBandwidth = Bw; //LTE_BANDWIDTH::LTE_BW_1p4MHZ
    captureWaveform.cyclicPrefixType = CPtype; //LTE_CP_TYPE::LTE_NCP
    captureWaveform.linkDirection = ld;
    captureWaveform.frameStructure = frameType;
    captureWaveform.udConfig = udCfg;
    captureWaveform.refArray = refArray;

    captureWaveform.SetBaseBandArrays(iArrayM, qArrayM, sampleRate, bbBw, nordPAR[SITE_1]);
    
    // =============== Resample Nordic Waveform for Calcs ====================================  
    FloatM1D timeDomainM(cxArray);    
    FloatS1D timeDomainMresampled;
    FloatS desiredSampleRate = sampleRate*osr;

    VSA.LTE.ResampleReference(cxArray, sampleRate, captureWaveform.cyclicPrefixType, captureWaveform.channelBandwidth, desiredSampleRate, timeDomainMresampled);   
    timeDomainM.Resize(timeDomainMresampled.GetSize(),0,SV_CONTENT_LOSE);
    timeDomainM[*ActiveSites.Begin()] = timeDomainMresampled;
    
    if (captureWaveformPath == refWaveformPath)
    {
        refArray = timeDomainM;
        refSampleRate = desiredSampleRate;
        captureWaveform.refSampleRate = refSampleRate;
        captureWaveform.refArray = refArray;
    }
    
    // =============== Old (Unbuffered/Non-Background) LTE Demodulator =======================
    
    FloatS F_IF(0.0); // 0.0 for Baseband    
    LtemEvmData resultsNonBg;
    BoolS enablePlots(false);
    StringS plotTag("OldCalcs(LTEM.UplinkEvm)");
        
    VSA.LTEM.UplinkEvm(timeDomainM, captureWaveform.refArray, captureWaveform.channelBandwidth, captureWaveform.cyclicPrefixType,
                        SyncMode, F_IF, captureWaveform.refSampleRate, demodOpts, resultsNonBg, enablePlots, plotTag); 
                        
    //================================================================================
    //                  Source Setup                
    //============================================  ====================================
    //PinM   SourcePin        = "RfSource";                     // ADD YOUR OWN source PIN name and make sure  that it exists in your adapter board
    FloatS frequency        = 3.6e9;
    FloatM level            = 0.0;
    //VSA.LTE.SetSourcePowerMode(RF_POWER_AVERAGE);
    //VSA.LTE.SetSourceSplitMode(true);
      
    VSA.LTE.EnableSourceIqCorrection();   // Enable the IQ correction of the waveform. It can be disabled in the program using VSA.LTE.DisableSourceIqCorrection().
    //VSA.LTE.DisableSourceIqCorrection();
    
    //VSA.LTE.SourceWaveform(SourcePin, captureWaveform.waveIdString , captureWaveform,  frequency, level, true);     // load the waveform only once   
    
    //================================================================================
    //                   Measure Setup                
    //================================================================================   
    PinM   MeasurePin = "RfMeasure";                     // ADD YOUR OWN measure PIN name and make sure that it exists in your adapter board
    FloatS  measSampleRate  = captureWaveform.refSampleRate;                 
    FloatS  period          = captureWaveform.bbSamples/captureWaveform.bbSampleRate; 
    FloatS  samples         = MATH.Round(period*measSampleRate); 
    FloatS  LOOffset        = -250e6;
    FloatS  utpAverages     = 1;
    FloatS  digFilter       = 900e6;
    FloatS  ifFilter        = 1000e6;
    FloatS  digLO           = MATH.Abs(LOOffset);
    VSA.LTE.MeasureSetup(PinM("RfMeasure"), level+captureWaveform.bbPeakToAverage, frequency, LOOffset, measSampleRate, samples,  utpAverages, digFilter, ifFilter, -LOOffset);
    
    VSA.LTE.StartMeasure();
    
    // =============== Buffered Demodulator ===================================================
    LteCalc calcObj ("LteCalc", PinM("RfMeasure") );            // Create a calculation object named LteCalc1 for the Lte measurement
    
    // =============== Set Signal Options =====================================================
    //calcObj.DemodLoadReferenceData(refWaveform, true);     // Load the reference data only once on the firs run.
    calcObj.DemodLoadReferenceData(refArray, refSampleRate, true);
    calcObj.SignalSetChannelBandwidth(captureWaveform.channelBandwidth);
    calcObj.SignalSetCyclicPrefixType(captureWaveform.cyclicPrefixType);
    calcObj.SignalSetLinkDirection(captureWaveform.linkDirection);
    calcObj.SignalSetUdConfiguration(captureWaveform.udConfig); // TODO: CHECK
    calcObj.SignalSetFrameStructure(captureWaveform.frameStructure);   
    calcObj.SignalSetSampleRate(measSampleRate);       // Set the sample rate of the measure | refSampleRate*2 | captureWaveform.refSampleRate
     
    // =============== Demod Options =========================================================
    calcObj.DemodEnableDcOffsetCorrection(demodOpts.enableDcOffsetCorrection); //Default false
    calcObj.DemodEnableDataEqualizer(demodOpts.enableDataEqualizer); //Default false
    calcObj.DemodEnableIqImbalanceCalc(demodOpts.enableIqImbalanceCalc); // Default true
    calcObj.DemodEnableCfoCorrection(demodOpts.enableCfoCorrection); // Default false
    calcObj.DemodEnableEvmWindow(demodOpts.enableEvmWindow);  // Default true
    calcObj.DemodSetDebugFlag(demodOpts.dbg);   // Default false
    calcObj.DemodEnableConstellationResult(true);
    calcObj.DemodEnableEvmResult(true);
    calcObj.DemodEnableTimeDomainResult(true);
    calcObj.DemodSetSyncMode(SyncMode);                // Other options: LTE_TRIGGERED
    calcObj.DemodEnable(true);  
    
    // =============== ACLR Options =========================================================
    if (aclrRefData.GetSize())
        calcObj.AclrEnable(true);
                        
    // ============== Start the calculations =================================================
    VSA.LTE.StartCalcs( calcObj, RF_DATA_CALIBRATED, timeDomainM); // Start the calculation from the calcObj. It can have up to two calc objects
    
    // ============== Retrieve the results ===================================================
    LteResults LteRes("LteCalc", PinM("RfMeasure") );       // Create an object to retrieve and store the EVM results for the calculation object called "LteCalc1".
                                                            // The result object can be created anywhere in the program after the LteCalc object has been created and StartCalcs has been called.

    LteRes.SetDataTimeOut(timeoutLTE);                      // Extend the time to wait for the results if needed. 

    BoolS isApproxEqual(true);
    UnsignedS SiteIdx(0);
    FloatS Diff(0.0);
    FloatS Tol(0.001);
    BoolS displayAll(false), isNotMatch(false);
    FloatM1D aclrRefDataM(aclrRefData);
    std::string isNotMatchStr(displayAll?"":"mismatch!");

    for (auto it = ActiveSites.Begin(); !it.End(); ++it)
    {
        Diff = resultsNonBg.evm[*it] - LteRes.DemodGetRmsEvmPercent()[*it]; isNotMatch = (Diff < -Tol || Diff > Tol); 
        if (isNotMatch || displayAll) { isApproxEqual &= false; std::cout << "Site# " << SiteIdx << ", Evm% " << isNotMatchStr << "(oldCalcs = " << resultsNonBg.evm[*it] << ", newCalcs = " << LteRes.DemodGetRmsEvmPercent()[*it] << std::endl;}
        if (!(LteRes.DemodGetRmsEvmPercent()[*it] >=0.0 && LteRes.DemodGetRmsEvmPercent()[*it] <= 2.0))
        {
            if (it == ActiveSites.Begin()){
                isApproxEqual &= false;
                std::cout << "Site# " << SiteIdx << ", Evm% of " << LteRes.DemodGetRmsEvmPercent()[*it] << " is outside expected range [0, 2]"<< std::endl;
            }
        }
        
        Diff = resultsNonBg.dataEvm[*it] - LteRes.DemodGetDataEvm()[*it]; isNotMatch = (Diff < -Tol || Diff > Tol); 
        if (isNotMatch || displayAll) { isApproxEqual &= false; std::cout << "Site# " << SiteIdx << ", Data Evm " << isNotMatchStr << "(oldCalcs = " << resultsNonBg.dataEvm[*it] << ", newCalcs = " << LteRes.DemodGetDataEvm()[*it] << std::endl;}
        Diff = resultsNonBg.iqOffsetdB[*it] - LteRes.DemodGetIQOffset()[*it]; isNotMatch = (Diff < -Tol || Diff > Tol); 
        if (isNotMatch || displayAll) { isApproxEqual &= false; std::cout << "Site# " << SiteIdx << " , IQ Offset " << isNotMatchStr << "(oldCalcs = " << resultsNonBg.iqOffsetdB[*it] << ", newCalcs = " << LteRes.DemodGetIQOffset()[*it] << std::endl;}
        Diff = resultsNonBg.gainImbalancedB[*it] - LteRes.DemodGetGainImbalance()[*it]; isNotMatch = (Diff < -Tol || Diff > Tol); 
        if (isNotMatch || displayAll) { isApproxEqual &= false; std::cout << "Site# " << SiteIdx << ", Gain imbalance " << isNotMatchStr << "(oldCalcs = " << resultsNonBg.gainImbalancedB[*it] << ", newCalcs = " << LteRes.DemodGetGainImbalance()[*it] << std::endl;}
        Diff = resultsNonBg.quadratureErrorDeg[*it] - LteRes.DemodGetQuadratureError()[*it]; isNotMatch = (Diff < -Tol || Diff > Tol); 
        if (isNotMatch || displayAll) { isApproxEqual &= false; std::cout << "Site# " << SiteIdx << ", Quadrature error " << isNotMatchStr << "(oldCalcs = " << resultsNonBg.quadratureErrorDeg[*it] << ", newCalcs = " << LteRes.DemodGetQuadratureError()[*it] << std::endl;}    
        Diff = resultsNonBg.frequencyError[*it] - LteRes.DemodGetCarrierFrequencyOffset()[*it];
        if (isNotMatch || displayAll) { isApproxEqual &= false; std::cout << "Site# " << SiteIdx << ", Carrier freq offset " << isNotMatchStr << "(oldCalcs = " << resultsNonBg.frequencyError[*it] << ", newCalcs = " << LteRes.DemodGetCarrierFrequencyOffset()[*it] << std::endl;}
        Diff = resultsNonBg.phaseErrorRmsDeg[*it] - LteRes.DemodGetRmsPhaseError()[*it]; isNotMatch = (Diff < -Tol || Diff > Tol); 
        if (isNotMatch || displayAll) { isApproxEqual &= false; std::cout << "Site# " << SiteIdx << ", RMS Constellation Phase error " << isNotMatchStr << "(oldCalcs = " << resultsNonBg.phaseErrorRmsDeg[*it] << ", newCalcs = " << LteRes.DemodGetRmsPhaseError()[*it] << std::endl;}
        Diff = resultsNonBg.magErrorRmsPct[*it] - LteRes.DemodGetRmsMagError()[*it]; isNotMatch = (Diff < -Tol || Diff > Tol);  
        if (isNotMatch || displayAll) { isApproxEqual &= false; std::cout << "Site# " << SiteIdx << ", RMS Constellation Magnitude error " << isNotMatchStr << "(oldCalcs = " << resultsNonBg.magErrorRmsPct[*it] << ", newCalcs = " << LteRes.DemodGetRmsMagError()[*it] << std::endl;}
    
        Diff = resultsNonBg.maxDataEvm[*it] - LteRes.DemodGetMaxDataEvm()[*it]; isNotMatch = (Diff < -Tol || Diff > Tol);   
        if (isNotMatch || displayAll) { isApproxEqual &= false; std::cout << "Site# " << SiteIdx << ", RMS Constellation Max Data EVM " << isNotMatchStr << "(oldCalcs = " << resultsNonBg.maxDataEvm[*it] << ", newCalcs = " << LteRes.DemodGetMaxDataEvm()[*it] << std::endl;}
        Diff = resultsNonBg.maxDataEvmSymbol[*it] - LteRes.DemodGetMaxDataEvmLocation()[*it];
        if (isNotMatch || displayAll) { isApproxEqual &= false; std::cout << "Site# " << SiteIdx << ", RMS Constellation Max Data EVM location " << isNotMatchStr << "(oldCalcs = " << resultsNonBg.magErrorRmsPct[*it] << ", newCalcs = " << LteRes.DemodGetMaxDataEvmLocation()[*it] << std::endl;}

        /* Check EVM window related results */
        if (demodOpts.enableEvmWindow)
        {
            Diff = resultsNonBg.evmRmsHi[*it] - LteRes.DemodGetRmsEvmHiWindow()[*it]; isNotMatch = (Diff < -Tol || Diff > Tol); 
            if (isNotMatch || displayAll) { isApproxEqual &= false; std::cout << "Site# " << SiteIdx << ", RMS EVM Hi Window " << isNotMatchStr << "(oldCalcs = " << resultsNonBg.evmRmsHi[*it] << ", newCalcs = " << LteRes.DemodGetRmsEvmHiWindow()[*it] << std::endl;}
            Diff = resultsNonBg.evmRmsLo[*it] - LteRes.DemodGetRmsEvmLoWindow()[*it]; isNotMatch = (Diff < -Tol || Diff > Tol); 
            if (isNotMatch || displayAll) { isApproxEqual &= false; std::cout << "Site# " << SiteIdx << ", RMS EVM Lo Window " << isNotMatchStr << "(oldCalcs = " << resultsNonBg.evmRmsLo[*it] << ", newCalcs = " << LteRes.DemodGetRmsEvmLoWindow()[*it] << std::endl;}
            Diff = resultsNonBg.phaseErrorRmsDegHi[*it] - LteRes.DemodGetPhaseErrorHiWindow()[*it]; isNotMatch = (Diff < -Tol || Diff > Tol); 
            if (isNotMatch || displayAll) { isApproxEqual &= false; std::cout << "Site# " << SiteIdx << ", RMS Phase Error Hi Window " << isNotMatchStr << "(oldCalcs = " << resultsNonBg.phaseErrorRmsDegHi[*it] << ", newCalcs = " << LteRes.DemodGetPhaseErrorHiWindow()[*it] << std::endl;}
            Diff = resultsNonBg.phaseErrorRmsDegLo[*it] - LteRes.DemodGetPhaseErrorLoWindow()[*it]; isNotMatch = (Diff < -Tol || Diff > Tol); 
            if (isNotMatch || displayAll) { isApproxEqual &= false; std::cout << "Site# " << SiteIdx << ", RMS Phase Error Lo Window " << isNotMatchStr << "(oldCalcs = " << resultsNonBg.phaseErrorRmsDegLo[*it] << ", newCalcs = " << LteRes.DemodGetPhaseErrorLoWindow()[*it] << std::endl;}
            Diff = resultsNonBg.magErrorRmsPctHi[*it] - LteRes.DemodGetMagErrorHiWindow()[*it]; isNotMatch = (Diff < -Tol || Diff > Tol); 
            if (isNotMatch || displayAll) { isApproxEqual &= false; std::cout << "Site# " << SiteIdx << ", RMS Magnitude Error Hi Window " << isNotMatchStr << "(oldCalcs = " << resultsNonBg.magErrorRmsPctHi[*it] << ", newCalcs = " << LteRes.DemodGetMagErrorHiWindow()[*it] << std::endl;}
            Diff = resultsNonBg.magErrorRmsPctLo[*it] - LteRes.DemodGetMagErrorLoWindow()[*it]; isNotMatch = (Diff < -Tol || Diff > Tol); 
            if (isNotMatch || displayAll) { isApproxEqual &= false; std::cout << "Site# " << SiteIdx << ", RMS Magnitude Error Lo Window " << isNotMatchStr << "(oldCalcs = " << resultsNonBg.magErrorRmsPctLo[*it] << ", newCalcs = " << LteRes.DemodGetMagErrorLoWindow()[*it] << std::endl;}
        }
        
        if (calcObj.AclrIsEnabled())
        {
            Diff = aclrRefDataM[*it][0] - LteRes.GetAclrResult(LTE_ACLR_EUTRA, UPPER_CHANNEL)[*it]; isNotMatch = (Diff < -Tol || Diff > Tol); 
            if (isNotMatch || displayAll) { isApproxEqual &= false; std::cout << "Site# " << SiteIdx << ", ACLR EUTRA Upper Channel " << isNotMatchStr << "(Tester = " << aclrRefDataM[*it][0] << ", newCalcs = " << LteRes.GetAclrResult(LTE_ACLR_EUTRA, UPPER_CHANNEL)[*it] << std::endl;}
            Diff = aclrRefDataM[*it][1] - LteRes.GetAclrResult(LTE_ACLR_EUTRA, LOWER_CHANNEL)[*it]; isNotMatch = (Diff < -Tol || Diff > Tol); 
            if (isNotMatch || displayAll) { isApproxEqual &= false; std::cout << "Site# " << SiteIdx << ", ACLR EUTRA Lower Channel " << isNotMatchStr << "(Tester = " << aclrRefDataM[*it][1] << ", newCalcs = " << LteRes.GetAclrResult(LTE_ACLR_EUTRA, LOWER_CHANNEL)[*it] << std::endl;}        
            Diff = aclrRefDataM[*it][2] - LteRes.GetAclrResult(LTE_ACLR_UTRA_1, UPPER_CHANNEL)[*it]; isNotMatch = (Diff < -Tol || Diff > Tol); 
            if (isNotMatch || displayAll) { isApproxEqual &= false; std::cout << "Site# " << SiteIdx << ", ACLR UTRA 1 Upper Channel " << isNotMatchStr << "(Tester = " << aclrRefDataM[*it][2] << ", newCalcs = " << LteRes.GetAclrResult(LTE_ACLR_UTRA_1, UPPER_CHANNEL)[*it] << std::endl;}        
            Diff = aclrRefDataM[*it][3] - LteRes.GetAclrResult(LTE_ACLR_UTRA_1, LOWER_CHANNEL)[*it]; isNotMatch = (Diff < -Tol || Diff > Tol); 
            if (isNotMatch || displayAll) { isApproxEqual &= false; std::cout << "Site# " << SiteIdx << ", ACLR UTRA 1 Lower Channel " << isNotMatchStr << "(Tester = " << aclrRefDataM[*it][3] << ", newCalcs = " << LteRes.GetAclrResult(LTE_ACLR_UTRA_1, LOWER_CHANNEL)[*it] << std::endl;}          
            if (Bw != LTE_BW_1p4MHZ && Bw != LTE_BW_3MHZ)
            {
                Diff = aclrRefDataM[*it][4] - LteRes.GetAclrResult(LTE_ACLR_UTRA_2, UPPER_CHANNEL)[*it]; isNotMatch = (Diff < -Tol || Diff > Tol); 
                if (isNotMatch || displayAll) { isApproxEqual &= false; std::cout << "Site# " << SiteIdx << ", ACLR UTRA 2 Upper Channel " << isNotMatchStr << "(Tester = " << aclrRefDataM[*it][4] << ", newCalcs = " << LteRes.GetAclrResult(LTE_ACLR_UTRA_2, UPPER_CHANNEL)[*it] << std::endl;}        
                Diff = aclrRefDataM[*it][5] - LteRes.GetAclrResult(LTE_ACLR_UTRA_2, LOWER_CHANNEL)[*it]; isNotMatch = (Diff < -Tol || Diff > Tol); 
                if (isNotMatch || displayAll) { isApproxEqual &= false; std::cout << "Site# " << SiteIdx << ", ACLR UTRA 2 Lower Channel " << isNotMatchStr << "(Tester = " << aclrRefDataM[*it][5] << ", newCalcs = " << LteRes.GetAclrResult(LTE_ACLR_UTRA_2, LOWER_CHANNEL)[*it] << std::endl;}                      
            }
        } 
        ++SiteIdx;
    }
    
    VSA.HW.ClearCalcs();
    VSA.HW.ClearCalcsResults();
    
    if (isApproxEqual == BoolS(true))
       localTMResult = TM_PASS;
    else
       localTMResult = TM_FAIL; 
    
    return localTMResult;
    
}

TMResultM LteBackgroundCalcsRefResamplerTest(const LTE_BANDWIDTH Bw, const LTE_CP_TYPE CPtype, const StringS noResampleCapturePath, const StringS resampleCapturePath,
          const FloatS noResampleCaptureSampleRate, const FloatS  resampleCaptureSampleRate, const StringS refWvfPath, const BoolS loadRefFromArray = false)
{
    TMResultM  localTMResult(TM_NOTEST);
    
    BoolS result(true);
    
    result &= LteReferenceResamplerTest(noResampleCapturePath, resampleCapturePath, noResampleCaptureSampleRate, resampleCaptureSampleRate,
                              refWvfPath, Bw, CPtype, LTE_FREE_RUN, loadRefFromArray);
    
    if (result == BoolS(true))
       localTMResult = TM_PASS;
    else
       localTMResult = TM_FAIL; 
    
    return localTMResult;
}

TMResultM LteBackgroundCalcsRefResamplerNegTest(const LTE_BANDWIDTH Bw, const LTE_CP_TYPE CPtype, const StringS noResampleCapturePath, const StringS resampleCapturePath,
          const FloatS noResampleCaptureSampleRate, const FloatS  resampleCaptureSampleRate, const StringS refWvfPath)
{
    TMResultM  localTMResult(TM_NOTEST);
    
    BoolS result(true);
    
    result &= LteReferenceResamplerTest(noResampleCapturePath, resampleCapturePath, noResampleCaptureSampleRate, resampleCaptureSampleRate,
                              refWvfPath, Bw, CPtype, LTE_FREE_RUN, false, true);
    
    if (result == BoolS(true))
       localTMResult = TM_PASS;
    else
       localTMResult = TM_FAIL; 
    
    return localTMResult;

}

TMResultM LteBackgroundCalcsMeasureSetupTest(const StringS capturePath, const FloatS captureSampleRate, const UnsignedS captureNumSamples, 
										 const LTE_BANDWIDTH Bw, const LTE_CP_TYPE CPtype, const LTE_LINK_DIRECTION linkDir, const LTE_UD_CONFIG udConfig, 
										 const LTE_FRAME_STRUCTURE frameStr, const BoolS enableAclr, const BoolS isNegTest = false)
{
    TMResultM  localTMResult(TM_NOTEST);
    
    FloatS1D CaptureArraySite;
    VSA.Math.GetFloatArray(capturePath, CaptureArraySite);
    FloatM1D CaptureArray(CaptureArraySite);

    //================================================================================
    //                  Source Setup                
    //================================================================================
    PinM   SourcePin        = "RfSource";                     // ADD YOUR OWN source PIN name and make sure  that it exists in your adapter board
    FloatS frequency        = 3.6GHz;
    FloatS level            = 0.0;
    //VSA.LTE.SetSourcePowerMode(RF_POWER_AVERAGE);
    //VSA.LTE.SetSourceSplitMode(true);      
    //VSA.LTE.EnableSourceIqCorrection();   // Enable the IQ correction of the waveform. It can be disabled in the program using VSA.LTE.DisableSourceIqCorrection().
    //VSA.LTE.SourceWaveform(SourcePin, waveID , waveformLTE,  frequency, level, false);     // load the waveform only once
    //FloatM1D iArray, qArray;
    //VSA.Math.DeInterleaveComplex(CaptureArray, iArray, qArray);
    //VSA.LTE.SourceWaveform(SourcePin, waveID,  frequency, level, iArray, qArray, sourceSampleRate, false); 

    //================================================================================
    //                   Measure Setup                
    //================================================================================
    PinM    MeasurePin      = "RfMeasure";                     // ADD YOUR OWN measure PIN name and make sure that it exists in your adapter board
    FloatS  measSampleRate  = captureSampleRate; 
    UnsignedS  samples      = captureNumSamples;//MATH.Round(period*measSampleRate); 

    FloatS  LOOffset        = -250MHz;
    FloatS  utpAverages     = 1;
    FloatS  digFilter       = 900MHz;
    FloatS  ifFilter        = 1000MHz;
    FloatS  digLO           = MATH.Abs(LOOffset);
    FloatS  PAPR(0.0);
    VSA.Math.PeakToAverage(CaptureArray[SITE_1], PAPR);
    VSA.LTE.MeasureSetup(MeasurePin, level+PAPR, frequency, LOOffset, measSampleRate, samples,  utpAverages, digFilter, ifFilter, -LOOffset);
    VSA.LTE.StartMeasure();
    
    // =============== Buffered Demodulator ===================================================
    LteCalc calcObj ("LteCalc1", MeasurePin );                 // Create a calculation object named LteCalc1 for the Lte measurement

    // =============== Set Signal Options =====================================================
    //calcObj.DemodLoadReferenceData(waveformLTE, firstRun);     // Load the reference data only once on the first run. 
    calcObj.DemodLoadReferenceData(CaptureArray, measSampleRate, true);
    
    calcObj.SignalSetSampleRate(measSampleRate);               // Set the sample rate of the measure    
    //calcObj.DemodSetCalcSamples(samples);

    calcObj.SignalSetChannelBandwidth(Bw);      
    calcObj.SignalSetCyclicPrefixType(CPtype); 
    calcObj.SignalSetLinkDirection(linkDir);    
    calcObj.SignalSetUdConfiguration(udConfig); 
    calcObj.SignalSetFrameStructure(frameStr);  
    
    // =============== Demod Options =========================================================
    calcObj.DemodEnableDcOffsetCorrection(false); //Default false
    calcObj.DemodEnableDataEqualizer(true); //Default true
    calcObj.DemodEnableIqImbalanceCalc(false); // Default false
    calcObj.DemodEnableCfoCorrection(false); // Default false
    calcObj.DemodEnableEvmWindow(false);  // Default false    
    calcObj.DemodEnableConstellationResult(true);
    calcObj.DemodEnableEvmResult(true);
    calcObj.DemodEnableTimeDomainResult(true);
    calcObj.DemodSetSyncMode(LTE_FREE_RUN);                    // Other options: LTE_TRIGGERED
    calcObj.DemodEnable(true);   
    //calcObj.DemodSetResamplingMode(LTE_RESAMPLE_REF);
    
    // =============== ACLR Options =========================================================
    calcObj.AclrEnable(enableAclr);
    
    // ============== Start the calculations =================================================
    
    VSA.LTE.StartCalcs( calcObj, RF_DATA_CALIBRATED, CaptureArray); // Start the calculation from the calcObj. It can have up to two calc objects
    
    // =======================================================================================
    // 
    //  
    // User code for other measurements and tasks.
    // Calculations are running in the background.
    // 
    // 
    // =======================================================================================

    // ============== Retrieve the results ===================================================
    LteResults LteRes1("LteCalc1", MeasurePin );              // Create an object to retrieve and store the EVM results for the calculation object called "LteCalc1".
                                                              // The result object can be created anywhere in the program after the LteCalc object has been created and StartCalcs has been called.

    LteRes1.SetDataTimeOut(timeoutLTE);                       // Extend the time to wait for the results if needed. 
    
    // Individual EVM results
    if (isNegTest)
    {
        NEGATIVE(LteRes1.DemodGetRmsEvmPercent());
        localTMResult = TM_PASS;
    }
    else
    {
        UnsignedS SiteIdx(0);
        FloatS evmLimit(1.0);
        BoolS result(true), displayAll(false), highEvm(false);
        std::string isNotMatchStr(displayAll?"":"mismatch!");
    
        for (auto it = ActiveSites.Begin(); !it.End(); ++it)
        {
            highEvm = (LteRes1.DemodGetRmsEvmPercent()[*it] > evmLimit); 
            if (highEvm || displayAll) { result &= false; } //std::cout << "Site# " << SiteIdx << ", high Evm " << "(EVM limit = " << evmLimit << ", Result EVM = " << LteRes1.DemodGetRmsEvmPercent()[*it] << std::endl;
        
            ++SiteIdx;
        }
        
        VSA.HW.ClearCalcs();
        VSA.HW.ClearCalcsResults();
        
        if (result == BoolS(true))
           localTMResult = TM_PASS;
        else
           localTMResult = TM_FAIL;
    }
    
    return localTMResult;
}

BoolS LteTest::LteBackgroundCalcsTest(const LTE_BANDWIDTH Bw, const LTE_CP_TYPE CPtype, const LTE_TRIGGER Trigger, const LtemDemodOptions& opts,
                                      const UnsignedS measOverSamplingRatio)
{
    BoolS  isApproxEqual(true);
    
    LtemEvmData resultsNonBg;
    FloatM1D TimeDomainWaveform = MeasuredTimeDomainWaveform;
    VSA.LTEM.UplinkEvm(MeasuredTimeDomainWaveform, myWaveform.refArray, Bw, CPtype, Trigger, 0, myWaveform.refSampleRate, opts, resultsNonBg, false);
    
    FloatM1D TimeDomainWaveformUpsampled;
    
    TimeDomainWaveformUpsampled.Resize(TimeDomainWaveform.GetSize()*measOverSamplingRatio);
    VP.Pick(TimeDomainWaveform, 0, 2, TimeDomainWaveformUpsampled, 0, measOverSamplingRatio*2, TimeDomainWaveform.GetSize()/2);
    VP.Pick(TimeDomainWaveform, 1, 2, TimeDomainWaveformUpsampled, 1, measOverSamplingRatio*2, TimeDomainWaveform.GetSize()/2);
    
    PinM    MeasurePin      = "RfMeasure";
    // =============== Buffered Demodulator ===================================================
    LteCalc calcObj ("LteCalc", MeasurePin );            // Create a calculation object named LteCalc for the Lte measurement

    // =============== Set Signal Options =====================================================
    LteWaveformData    waveformDataLte = myWaveform;
    
    calcObj.DemodLoadReferenceData(waveformDataLte, true);     // Load the reference data only once on the firs run. 
    calcObj.SignalDescribeFromWaveform(waveformDataLte);           // Load the information about the waveform from the .urf object directly
    calcObj.SignalSetChannelBandwidth(waveformDataLte.channelBandwidth);
    calcObj.SignalSetCyclicPrefixType(waveformDataLte.cyclicPrefixType);
    calcObj.SignalSetLinkDirection(waveformDataLte.linkDirection);
    calcObj.SignalSetUdConfiguration(waveformDataLte.udConfig);
    calcObj.SignalSetFrameStructure(waveformDataLte.frameStructure);
    
    calcObj.SignalSetSampleRate(waveformDataLte.refSampleRate * measOverSamplingRatio); // Set the sample rate of the measure         
    // =============== Demod Options =========================================================
    calcObj.DemodEnableDcOffsetCorrection(opts.enableDcOffsetCorrection); //Default false
    calcObj.DemodEnableDataEqualizer(opts.enableDataEqualizer); //Default false
    calcObj.DemodEnableIqImbalanceCalc(opts.enableIqImbalanceCalc); // Default true
    calcObj.DemodEnableCfoCorrection(opts.enableCfoCorrection); // Default false
    calcObj.DemodEnableEvmWindow(opts.enableEvmWindow);  // Default true
    calcObj.DemodSetDebugFlag(false);   // Default false
    calcObj.DemodEnableConstellationResult(true);
    calcObj.DemodEnableEvmResult(true);
    calcObj.DemodEnableTimeDomainResult(true);
    calcObj.DemodSetSyncMode(Trigger);                // Other options: LTE_TRIGGERED
    calcObj.DemodEnable(true);                              // Enable the Lte demodulator.
    
    
    if (measOverSamplingRatio >= 1){
        UnsignedS calcSamples(TimeDomainWaveformUpsampled.GetSize()/2);
        UnsignedS calcOffsetSamples(0);
        calcObj.DemodSetCalcSamples(calcSamples); 
        calcObj.DemodSetOffsetSamples(calcOffsetSamples);
    }
    
    // ============== Start the calculations =================================================
    VSA.HW.StartCalcs( calcObj, RF_DATA_RAW, TimeDomainWaveformUpsampled); // Start the calculation from the calcObj. It can have up to two calc objects //RF_DATA_CALIBRATED
    
    // ============== Retrieve the results ===================================================
    LteResults LteRes("LteCalc", MeasurePin );         // Create an object to retrieve and store the EVM results for the calculation object called "LteCalc1".
                                                            // The result object can be created anywhere in the program after the LteCalc object has been created and StartCalcs has been called.
    LteRes.SetDataTimeOut(timeoutLTE);                            // Extend the time to wait for the results if needed.
    UnsignedS SiteIdx(0);
    FloatS Diff(0.0);
    FloatS Tol(0.001);
    BoolS displayAll(false), isNotMatch(false);
    std::string isNotMatchStr(displayAll?"":"mismatch!");

    for (auto it = ActiveSites.Begin(); !it.End(); ++it)
    {
        Diff = resultsNonBg.evm[*it] - LteRes.DemodGetRmsEvmPercent()[*it]; isNotMatch = (Diff < -Tol || Diff > Tol); 
        if (isNotMatch || displayAll) { isApproxEqual &= false; std::cout << "Site# " << SiteIdx << ", Evm " << isNotMatchStr << "(oldCalcs = " << resultsNonBg.evm[*it] << ", newCalcs = " << LteRes.DemodGetRmsEvmPercent()[*it] << std::endl;}
        Diff = resultsNonBg.dataEvm[*it] - LteRes.DemodGetDataEvm()[*it]; isNotMatch = (Diff < -Tol || Diff > Tol); 
        if (isNotMatch || displayAll) { isApproxEqual &= false; std::cout << "Site# " << SiteIdx << ", Data Evm " << isNotMatchStr << "(oldCalcs = " << resultsNonBg.dataEvm[*it] << ", newCalcs = " << LteRes.DemodGetDataEvm()[*it] << std::endl;}
        Diff = resultsNonBg.iqOffsetdB[*it] - LteRes.DemodGetIQOffset()[*it]; isNotMatch = (Diff < -Tol || Diff > Tol); 
        if (isNotMatch || displayAll) { isApproxEqual &= false; std::cout << "Site# " << SiteIdx << " , IQ Offset " << isNotMatchStr << "(oldCalcs = " << resultsNonBg.iqOffsetdB[*it] << ", newCalcs = " << LteRes.DemodGetIQOffset()[*it] << std::endl;}
        Diff = resultsNonBg.gainImbalancedB[*it] - LteRes.DemodGetGainImbalance()[*it]; isNotMatch = (Diff < -Tol || Diff > Tol); 
        if (isNotMatch || displayAll) { isApproxEqual &= false; std::cout << "Site# " << SiteIdx << ", Gain imbalance " << isNotMatchStr << "(oldCalcs = " << resultsNonBg.gainImbalancedB[*it] << ", newCalcs = " << LteRes.DemodGetGainImbalance()[*it] << std::endl;}
        Diff = resultsNonBg.quadratureErrorDeg[*it] - LteRes.DemodGetQuadratureError()[*it]; isNotMatch = (Diff < -Tol || Diff > Tol); 
        if (isNotMatch || displayAll) { isApproxEqual &= false; std::cout << "Site# " << SiteIdx << ", Quadrature error " << isNotMatchStr << "(oldCalcs = " << resultsNonBg.quadratureErrorDeg[*it] << ", newCalcs = " << LteRes.DemodGetQuadratureError()[*it] << std::endl;}    
        Diff = resultsNonBg.frequencyError[*it] - LteRes.DemodGetCarrierFrequencyOffset()[*it];
        if (isNotMatch || displayAll) { isApproxEqual &= false; std::cout << "Site# " << SiteIdx << ", Carrier freq offset " << isNotMatchStr << "(oldCalcs = " << resultsNonBg.frequencyError[*it] << ", newCalcs = " << LteRes.DemodGetCarrierFrequencyOffset()[*it] << std::endl;}
        Diff = resultsNonBg.phaseErrorRmsDeg[*it] - LteRes.DemodGetRmsPhaseError()[*it]; isNotMatch = (Diff < -Tol || Diff > Tol); 
        if (isNotMatch || displayAll) { isApproxEqual &= false; std::cout << "Site# " << SiteIdx << ", RMS Constellation Phase error " << isNotMatchStr << "(oldCalcs = " << resultsNonBg.phaseErrorRmsDeg[*it] << ", newCalcs = " << LteRes.DemodGetRmsPhaseError()[*it] << std::endl;}
        Diff = resultsNonBg.magErrorRmsPct[*it] - LteRes.DemodGetRmsMagError()[*it]; isNotMatch = (Diff < -Tol || Diff > Tol);  
        if (isNotMatch || displayAll) { isApproxEqual &= false; std::cout << "Site# " << SiteIdx << ", RMS Constellation Magnitude error " << isNotMatchStr << "(oldCalcs = " << resultsNonBg.magErrorRmsPct[*it] << ", newCalcs = " << LteRes.DemodGetRmsMagError()[*it] << std::endl;}
    
        Diff = resultsNonBg.maxDataEvm[*it] - LteRes.DemodGetMaxDataEvm()[*it]; isNotMatch = (Diff < -Tol || Diff > Tol);   
        if (isNotMatch || displayAll) { isApproxEqual &= false; std::cout << "Site# " << SiteIdx << ", RMS Constellation Max Data EVM " << isNotMatchStr << "(oldCalcs = " << resultsNonBg.maxDataEvm[*it] << ", newCalcs = " << LteRes.DemodGetMaxDataEvm()[*it] << std::endl;}
        Diff = resultsNonBg.maxDataEvmSymbol[*it] - LteRes.DemodGetMaxDataEvmLocation()[*it];
        if (isNotMatch || displayAll) { isApproxEqual &= false; std::cout << "Site# " << SiteIdx << ", RMS Constellation Max Data EVM location " << isNotMatchStr << "(oldCalcs = " << resultsNonBg.magErrorRmsPct[*it] << ", newCalcs = " << LteRes.DemodGetMaxDataEvmLocation()[*it] << std::endl;}

        /* Check EVM window related results */
        if (opts.enableEvmWindow)
        {
            Diff = resultsNonBg.evmRmsHi[*it] - LteRes.DemodGetRmsEvmHiWindow()[*it]; isNotMatch = (Diff < -Tol || Diff > Tol); 
            if (isNotMatch || displayAll) { isApproxEqual &= false; std::cout << "Site# " << SiteIdx << ", RMS EVM Hi Window " << isNotMatchStr << "(oldCalcs = " << resultsNonBg.evmRmsHi[*it] << ", newCalcs = " << LteRes.DemodGetRmsEvmHiWindow()[*it] << std::endl;}
            Diff = resultsNonBg.evmRmsLo[*it] - LteRes.DemodGetRmsEvmLoWindow()[*it]; isNotMatch = (Diff < -Tol || Diff > Tol); 
            if (isNotMatch || displayAll) { isApproxEqual &= false; std::cout << "Site# " << SiteIdx << ", RMS EVM Lo Window " << isNotMatchStr << "(oldCalcs = " << resultsNonBg.evmRmsLo[*it] << ", newCalcs = " << LteRes.DemodGetRmsEvmLoWindow()[*it] << std::endl;}
            Diff = resultsNonBg.phaseErrorRmsDegHi[*it] - LteRes.DemodGetPhaseErrorHiWindow()[*it]; isNotMatch = (Diff < -Tol || Diff > Tol); 
            if (isNotMatch || displayAll) { isApproxEqual &= false; std::cout << "Site# " << SiteIdx << ", RMS Phase Error Hi Window " << isNotMatchStr << "(oldCalcs = " << resultsNonBg.phaseErrorRmsDegHi[*it] << ", newCalcs = " << LteRes.DemodGetPhaseErrorHiWindow()[*it] << std::endl;}
            Diff = resultsNonBg.phaseErrorRmsDegLo[*it] - LteRes.DemodGetPhaseErrorLoWindow()[*it]; isNotMatch = (Diff < -Tol || Diff > Tol); 
            if (isNotMatch || displayAll) { isApproxEqual &= false; std::cout << "Site# " << SiteIdx << ", RMS Phase Error Lo Window " << isNotMatchStr << "(oldCalcs = " << resultsNonBg.phaseErrorRmsDegLo[*it] << ", newCalcs = " << LteRes.DemodGetPhaseErrorLoWindow()[*it] << std::endl;}
            Diff = resultsNonBg.magErrorRmsPctHi[*it] - LteRes.DemodGetMagErrorHiWindow()[*it]; isNotMatch = (Diff < -Tol || Diff > Tol); 
            if (isNotMatch || displayAll) { isApproxEqual &= false; std::cout << "Site# " << SiteIdx << ", RMS Magnitude Error Hi Window " << isNotMatchStr << "(oldCalcs = " << resultsNonBg.magErrorRmsPctHi[*it] << ", newCalcs = " << LteRes.DemodGetMagErrorHiWindow()[*it] << std::endl;}
            Diff = resultsNonBg.magErrorRmsPctLo[*it] - LteRes.DemodGetMagErrorLoWindow()[*it]; isNotMatch = (Diff < -Tol || Diff > Tol); 
            if (isNotMatch || displayAll) { isApproxEqual &= false; std::cout << "Site# " << SiteIdx << ", RMS Magnitude Error Lo Window " << isNotMatchStr << "(oldCalcs = " << resultsNonBg.magErrorRmsPctLo[*it] << ", newCalcs = " << LteRes.DemodGetMagErrorLoWindow()[*it] << std::endl;}
        }
        ++SiteIdx;
    }
    
    VSA.HW.ClearCalcs();
    VSA.HW.ClearCalcsResults();
    
    return isApproxEqual;
}

BoolS LteTest::LteBackgroundCalcsAclrTest(StringS captureFilePath, const LTE_BANDWIDTH Bw, const LTE_CP_TYPE CPtype, const LTE_TRIGGER Trigger, const LtemDemodOptions& opts,
                                          const FloatM1D &aclrRefData)
{
    BoolS  isApproxEqual(true);
        
    //================================================================================
    //                  Source Setup                
    //================================================================================
    //PinM   SourcePin        = "RF_SRC";                     // ADD YOUR OWN source PIN name and make sure  that it exists in your adapter board
    FloatS frequency        = 3.6e9;
    FloatS level            = 0.0;
    //VSA.LTE.SetSourcePowerMode(RF_POWER_AVERAGE);
    //VSA.LTE.SetSourceSplitMode(true);
      
    VSA.LTE.EnableSourceIqCorrection();                // Enable the IQ correction of the waveform. It can be disabled in the program using VSA.LTE.DisableSourceIqCorrection().
                                                        
    //VSA.LTE.SourceWaveform(SourcePin, "waveTag1" , myWaveform,  frequency, level, false);     // load the waveform only once
    //================================================================================
    //                   Measure Setup                
    //================================================================================
    PinM    MeasurePin      = "RfMeasure";                     // ADD YOUR OWN measure PIN name and make sure that it exists in your adapter board
    FloatS  measSampleRate  = myWaveform.bbSampleRate; //myWaveform.refSampleRate; 
    FloatS  period          = myWaveform.bbSamples/myWaveform.bbSampleRate;
    FloatS  samples         = MATH.Round(period*measSampleRate); 
    FloatS  LOOffset        = -250e6;
    FloatS  utpAverages     = 1;
    FloatS  digFilter       = 900e6;
    FloatS  ifFilter        = 1000e6;
    FloatS  digLO           = MATH.Abs(LOOffset);


    VSA.LTE.MeasureSetup(MeasurePin, level+myWaveform.bbPeakToAverage, frequency, LOOffset, measSampleRate, samples,  utpAverages, digFilter, ifFilter, -LOOffset);
    //VSA.LTE.StartMeasure();
    
    FloatM1D timeDomainM(UTL_VOID);  
    if(SYS.TesterSimulated())     // If on a simulator use the reference time domain as the input to the demodulator
    {
        FloatS1D timeDomainMsite;
        VSA.Math.GetFloatArray(captureFilePath, timeDomainMsite, Ascii);
        timeDomainM.Resize(timeDomainMsite.GetSize());
        timeDomainM[*ActiveSites.Begin()] = timeDomainMsite;
    }
    
    //PinM    MeasurePin      = "RfMeasure";
    // =============== Buffered Demodulator ===================================================
    LteCalc calcObj ("LteCalc", MeasurePin );            // Create a calculation object named LteCalc for the Lte measurement

    // =============== Set Signal Options =====================================================
    LteWaveformData    waveformDataLte = myWaveform;
    
    calcObj.DemodLoadReferenceData(waveformDataLte, true);     // Load the reference data only once on the firs run. 
    calcObj.SignalDescribeFromWaveform(waveformDataLte);           // Load the information about the waveform from the .urf object directly
    calcObj.SignalSetChannelBandwidth(waveformDataLte.channelBandwidth);
    calcObj.SignalSetCyclicPrefixType(waveformDataLte.cyclicPrefixType);
    calcObj.SignalSetLinkDirection(waveformDataLte.linkDirection);
    calcObj.SignalSetUdConfiguration(waveformDataLte.udConfig);
    calcObj.SignalSetFrameStructure(waveformDataLte.frameStructure);
    
    calcObj.SignalSetSampleRate(waveformDataLte.refSampleRate); // Set the sample rate of the measure    
     
    // =============== Demod Options =========================================================
    calcObj.DemodEnableDcOffsetCorrection(opts.enableDcOffsetCorrection); //Default false
    calcObj.DemodEnableDataEqualizer(opts.enableDataEqualizer); //Default false
    calcObj.DemodEnableIqImbalanceCalc(opts.enableIqImbalanceCalc); // Default true
    calcObj.DemodEnableCfoCorrection(opts.enableCfoCorrection); // Default false
    calcObj.DemodEnableEvmWindow(opts.enableEvmWindow);  // Default true
    calcObj.DemodSetDebugFlag(false);   // Default false
    calcObj.DemodEnableConstellationResult(true);
    calcObj.DemodEnableEvmResult(true);
    calcObj.DemodEnableTimeDomainResult(true);
    calcObj.DemodSetSyncMode(Trigger);                // Other options: LTE_TRIGGERED
    calcObj.DemodEnable(true);                              // Enable the Lte demodulator.
    
    
    /*
    if (1){
        UnsignedS calcSamples(timeDomainM.GetSize()/2);
        UnsignedS calcOffsetSamples(0);
        calcObj.DemodSetCalcSamples(calcSamples); 
        calcObj.DemodSetOffsetSamples(calcOffsetSamples);
    }
    */
    
    // =============== ACLR Options ==========================================================
    calcObj.AclrEnable(true);
    //calcObj.AclrSetCalcSamples(calcObj.DemodGetCalcSamples()); 
    //calcObj.AclrSetOffsetSamples(calcObj.DemodGetOffsetSamples());
    
    // ============== Start the calculations =================================================
    VSA.HW.StartCalcs( calcObj, RF_DATA_RAW, timeDomainM); // Start the calculation from the calcObj. It can have up to two calc objects //RF_DATA_CALIBRATED
    
    // ============== Retrieve the results ===================================================
    LteResults LteRes("LteCalc", MeasurePin );         // Create an object to retrieve and store the EVM results for the calculation object called "LteCalc1".
                                                            // The result object can be created anywhere in the program after the LteCalc object has been created and StartCalcs has been called.
    LteRes.SetDataTimeOut(timeoutLTE);                            // Extend the time to wait for the results if needed.
    UnsignedS SiteIdx(0);
    FloatS Diff(0.0);
    FloatS Tol(0.05);
    BoolS displayAll(false), isNotMatch(false);
    std::string isNotMatchStr(displayAll?"":"mismatch!");

    auto it = ActiveSites.Begin();      
    if (calcObj.AclrIsEnabled())
    {
        Diff = aclrRefData[*it][0] - LteRes.GetAclrResult(LTE_ACLR_EUTRA, UPPER_CHANNEL)[*it]; isNotMatch = (Diff < -Tol || Diff > Tol); 
        if (isNotMatch || displayAll) { isApproxEqual &= false; std::cout << "Site# " << SiteIdx << ", ACLR EUTRA Upper Channel " << isNotMatchStr << "(Tester = " << aclrRefData[*it][0] << ", newCalcs = " << LteRes.GetAclrResult(LTE_ACLR_EUTRA, UPPER_CHANNEL)[*it] << std::endl;}
        Diff = aclrRefData[*it][1] - LteRes.GetAclrResult(LTE_ACLR_EUTRA, LOWER_CHANNEL)[*it]; isNotMatch = (Diff < -Tol || Diff > Tol); 
        if (isNotMatch || displayAll) { isApproxEqual &= false; std::cout << "Site# " << SiteIdx << ", ACLR EUTRA Lower Channel " << isNotMatchStr << "(Tester = " << aclrRefData[*it][1] << ", newCalcs = " << LteRes.GetAclrResult(LTE_ACLR_EUTRA, LOWER_CHANNEL)[*it] << std::endl;}        
        Diff = aclrRefData[*it][2] - LteRes.GetAclrResult(LTE_ACLR_UTRA_1, UPPER_CHANNEL)[*it]; isNotMatch = (Diff < -Tol || Diff > Tol); 
        if (isNotMatch || displayAll) { isApproxEqual &= false; std::cout << "Site# " << SiteIdx << ", ACLR UTRA 1 Upper Channel " << isNotMatchStr << "(Tester = " << aclrRefData[*it][2] << ", newCalcs = " << LteRes.GetAclrResult(LTE_ACLR_UTRA_1, UPPER_CHANNEL)[*it] << std::endl;}        
        Diff = aclrRefData[*it][3] - LteRes.GetAclrResult(LTE_ACLR_UTRA_1, LOWER_CHANNEL)[*it]; isNotMatch = (Diff < -Tol || Diff > Tol); 
        if (isNotMatch || displayAll) { isApproxEqual &= false; std::cout << "Site# " << SiteIdx << ", ACLR UTRA 1 Lower Channel " << isNotMatchStr << "(Tester = " << aclrRefData[*it][3] << ", newCalcs = " << LteRes.GetAclrResult(LTE_ACLR_UTRA_1, LOWER_CHANNEL)[*it] << std::endl;}          
        if (Bw != LTE_BW_1p4MHZ && Bw != LTE_BW_3MHZ)
        {
            Diff = aclrRefData[*it][4] - LteRes.GetAclrResult(LTE_ACLR_UTRA_2, UPPER_CHANNEL)[*it]; isNotMatch = (Diff < -Tol || Diff > Tol); 
            if (isNotMatch || displayAll) { isApproxEqual &= false; std::cout << "Site# " << SiteIdx << ", ACLR UTRA 2 Upper Channel " << isNotMatchStr << "(Tester = " << aclrRefData[*it][4] << ", newCalcs = " << LteRes.GetAclrResult(LTE_ACLR_UTRA_2, UPPER_CHANNEL)[*it] << std::endl;}        
            Diff = aclrRefData[*it][5] - LteRes.GetAclrResult(LTE_ACLR_UTRA_2, LOWER_CHANNEL)[*it]; isNotMatch = (Diff < -Tol || Diff > Tol); 
            if (isNotMatch || displayAll) { isApproxEqual &= false; std::cout << "Site# " << SiteIdx << ", ACLR UTRA 2 Lower Channel " << isNotMatchStr << "(Tester = " << aclrRefData[*it][5] << ", newCalcs = " << LteRes.GetAclrResult(LTE_ACLR_UTRA_2, LOWER_CHANNEL)[*it] << std::endl;}                      
        }
    }   
    
    VSA.HW.ClearCalcs();
    VSA.HW.ClearCalcsResults();
    
    return isApproxEqual;
}


FloatM LteTest::corruptWaveform(LteCorruption errType, LTEWAVE LteWave) //Need LteWave parameter for bandwidth
{  
    LTE_BANDWIDTH WaveformBandwidth = getWaveformBandwidth(LteWave);
    LTE_CP_TYPE CpType = getCpType(LteWave);
    
    switch (errType)
    {

        case LteTest::ZEROS:
            {
                MeasuredTimeDomainWaveform = 0*BBTimeDomainWaveform;
                IntS answer = VSA.LTE.UplinkEvm(MeasuredTimeDomainWaveform, myWaveform.refArray, WaveformBandwidth , CpType, LTE_FREE_RUN, 0, myWaveform.refSampleRate, results, false);
                
                return results.evm;
            }
            break;
         case LteTest::TRIGGER_FAILURE:
            {               
                MeasuredTimeDomainWaveform = BBTimeDomainWaveform;           
                FloatS waveLength = myWaveform.bbSamples/myWaveform.bbSampleRate;              
                VSA.Math.TimeDelay(MeasuredTimeDomainWaveform, myWaveform.refSampleRate, waveLength/2);
                IntS answer = VSA.LTE.UplinkEvm(MeasuredTimeDomainWaveform, myWaveform.refArray, WaveformBandwidth , CpType, LTE_TRIGGERED, 0, myWaveform.refSampleRate, results, false);
                
                return results.evm;
            }
            break;
         case LteTest::NO_BURST: 
            {
                FloatM1D singleBurstWaveform = BBTimeDomainWaveform;
               // VSAPlotter::PLOT.BasicLine("Time Domain","time_domain", "full", singleBurstWaveform);
                FloatS dutyCycle = VSA.Math.ComputeWaveformDutyCycle(singleBurstWaveform[SITE_1], myWaveform.refSampleRate);
                
                IntS burstLength = myWaveform.refArray.GetSize()*dutyCycle;
               
                singleBurstWaveform.Resize(burstLength);
                FloatM1D refBurst= myWaveform.refArray;
                refBurst.Resize(burstLength);
                IntS answer = VSA.LTE.UplinkEvm(singleBurstWaveform, refBurst, WaveformBandwidth , CpType, LTE_FREE_RUN, 0, myWaveform.refSampleRate, results, false);
                return results.evm;
            }
            break;
         case LteTest::EVM_ARRAY_MATCH_ERR:
            {
                MeasuredTimeDomainWaveform = BBTimeDomainWaveform;
                MeasuredTimeDomainWaveform.Resize(1);
                IntS answer = VSA.LTE.UplinkEvm(MeasuredTimeDomainWaveform, myWaveform.refArray, WaveformBandwidth , CpType, LTE_FREE_RUN, 0, myWaveform.refSampleRate, results, false);
                if (answer == -1) return -1.0;
                else return results.evm;
            }
            break;
        case LteTest::SAMPLE_RATE:
            {
                MeasuredTimeDomainWaveform = BBTimeDomainWaveform;
                FloatS failSampleRate = 1e6;
                IntS answer = VSA.LTE.UplinkEvm(MeasuredTimeDomainWaveform, myWaveform.refArray, WaveformBandwidth , CpType, LTE_FREE_RUN, 0, myWaveform.refSampleRate, results, false);
                if (answer == -1) return -1.0;
                else return results.evm;
            }
            break;
        case LteTest::GAUSS_NOISE_TEST:
            {
                FloatS1D whiteNoise(1000,0);
                VSA.Math.GaussianNoise(0.0, .008, whiteNoise);
                
                FloatS binSize = 0.001;
                FloatS totalSize = .1;
                FloatS1D histogram(totalSize/binSize, 0);

                for (int i = 0; i < totalSize/binSize; ++i)
                {
                    for (int j = 0; j < whiteNoise.GetSize(); ++j)
                    {
                        if ((whiteNoise[j] > (binSize*i-0.05)) && (whiteNoise[j] < (binSize*(i+1)-0.05)))
                        {
                        histogram[i] = histogram[i] + 1;
                        }
                    }
                }
                histogram = histogram/whiteNoise.GetSize();
                
                //create real probability density curve to compare with noise distribution generated by Demod
                FloatS sigmaReal = 0.008;
                FloatS mean = 0.0;
                FloatS increment;

                FloatS1D pDensity(100,0);
                for (int i = 0; i < 100; ++i)
                {
                    increment = i;
                    pDensity[i] = 1/(sqrt(2*3.14*sigmaReal*sigmaReal))*exp(-((increment*binSize-0.05)*(increment*binSize-0.05))/(2.0*sigmaReal*sigmaReal));
                }
                pDensity = pDensity/1000;
              //  VSAPlotter::PLOT.BasicLine("Noise Added", "TimeDomain", "True Distribution", pDensity);
                
                FloatS dif(0.0);
                FloatS rootMeanSquared(0.0);
                
                for (int i = 0; i < 100; i++)
                {
                    dif = pDensity[i] - histogram[i];
                    dif = dif*dif;
                    rootMeanSquared = rootMeanSquared + dif;
                }
                
                rootMeanSquared = sqrt(rootMeanSquared/pDensity.GetSize());
                return rootMeanSquared;
             }
             break;
             
         case LteTest::CARRIER_ROTATION_CHECK:
             {
                FloatS dif(0.0);
                FloatS rootMeanSquared(0.0);
                FloatS1D errorPlot(360);
                FloatS1D measureEvm(360);
                
                for (IntS i = 0; i < 360; ++i)
                {
                
                    LteTest::addCarrierRotationError(1.0);
                    IntS answer = VSA.LTE.UplinkEvm(MeasuredTimeDomainWaveform, myWaveform.refArray, WaveformBandwidth, CpType, LTE_FREE_RUN, 0, myWaveform.refSampleRate, options, results, false);
                    FloatS singleS= results.evm[SITE_1];
                    dif = 0.0 - singleS;
                    dif = dif*dif;
                    errorPlot[i] = dif;
                    rootMeanSquared = rootMeanSquared + dif;
                }
                
                rootMeanSquared = sqrt(rootMeanSquared/360);
                //VSAPlotter::PLOT.BasicLine("Time Domain", "Measure Noise Error", "Mean Squared Error", errorPlot);
                //VSAPlotter::PLOT.BasicLine("Time Domain", "Measure Noise Error", "Evm", measureEvm);
                
                return rootMeanSquared;
             }
             break;
         default:
            break;
    }
    return -1.0;
  
}


TMResultM LteCorruptionTest(LTEWAVE LteWave, StringS TestID)
{

    TMResultM  localTMResult(TM_NOTEST);
    FloatM       measureEvm;
    IntS         tnum(2999999);
    
    std::map<IntS, FloatM>  functionalResult;
    
    
    
    LteTest waveformUnderTest;   
    waveformUnderTest.prepareTimeDomainWaveData(LteWave);
    
    measureEvm =waveformUnderTest.corruptWaveform(LteTest::ZEROS,LteWave);
    FloatS singlemeasureEvm = measureEvm[SITE_1];
    double dmeasureEvm= singlemeasureEvm;
    
    if (std::isnan(dmeasureEvm)== true)
    {
        measureEvm=1; //when it is -nan
    }
    else
    {
        measureEvm=0; //when it is not -nan
    }
    ++tnum;  functionalResult[tnum] = measureEvm;

    
    measureEvm =waveformUnderTest.corruptWaveform(LteTest::TRIGGER_FAILURE,LteWave);
    ++tnum;  functionalResult[tnum] = measureEvm;

    
    measureEvm =waveformUnderTest.corruptWaveform(LteTest::NO_BURST, LteWave);
    ++tnum;  functionalResult[tnum] = measureEvm;

    
    measureEvm =waveformUnderTest.corruptWaveform(LteTest::EVM_ARRAY_MATCH_ERR,LteWave);
    ++tnum;  functionalResult[tnum] = measureEvm;

    
    measureEvm =waveformUnderTest.corruptWaveform(LteTest::SAMPLE_RATE,LteWave);
    ++tnum;  functionalResult[tnum] = measureEvm;
    
   FloatM testGaussianNoise = waveformUnderTest.corruptWaveform(LteTest::GAUSS_NOISE_TEST,LteWave);
    ++tnum; functionalResult[tnum] = testGaussianNoise;


    measureEvm =waveformUnderTest.corruptWaveform(LteTest::CARRIER_ROTATION_CHECK,LteWave);
    ++tnum;  functionalResult[tnum] = measureEvm; 

    
        for(std::map<IntS, FloatM>::iterator it = functionalResult.begin(); it != functionalResult.end(); it++)
    {       
        DLOGMOD.ValueLS(it->second, it->first, localTMResult);

        
    }
    ProfileTT::SnapProfileTTime(TestID);
    return localTMResult;
}



void LteTest::prepareTimeDomainWaveData(LTEWAVE LteWave)
{
    FloatM1D     TimeDomainWaveform;
    StringS      waveForTest;
    StringS      fullPath;
    
    fullPath = getWaveformLte                   (LteWave, waveForTest);
    name = waveForTest;
    
    myWaveform.LoadFromFile                     (waveForTest, fullPath);
   // myWaveform.Plot(waveForTest);
    VSA.Math.InterleaveComplex                  (myWaveform.iArray, myWaveform.qArray, TimeDomainWaveform);
       

    
    switch(LteWave)
    {
    
          
		case (LTE_CA40MHz_2x20MHz_9p9MHzOffs_NCP_20Slot_qpsk_FDD_CC0Ref_HiSilicon) :
			{ 
      Channelizer LteChannelizer                  (myWaveform.bbSampleRate, true, 9.9e6);
      IntS channelId = LteChannelizer.AddChannel  (0.0, myWaveform.refSampleRate , myWaveform.refSampleRate);
      LteChannelizer.Channelize                   (TimeDomainWaveform);
      LteChannelizer.RetrieveTimeDomain           (channelId, BBTimeDomainWaveform);
      MeasuredTimeDomainWaveform                  =  BBTimeDomainWaveform;
				break; 
			}   
    
    default:
    {
    Channelizer LteChannelizer                  (myWaveform.bbSampleRate, true);
    IntS channelId = LteChannelizer.AddChannel  (0.0, myWaveform.refSampleRate , myWaveform.refSampleRate);
    LteChannelizer.Channelize                   (TimeDomainWaveform);
    LteChannelizer.RetrieveTimeDomain           (channelId, BBTimeDomainWaveform);
    MeasuredTimeDomainWaveform                  =  BBTimeDomainWaveform;
        break;
    }
    
    }
    
    
}


void LteTest::urffixer(LTEWAVE LteWave)
{
   
    StringS      waveForTest;
    StringS      fullPath;
    
    fullPath = getWaveformLte                   (LteWave, waveForTest);
    name = waveForTest;
    
    myWaveform.LoadFromFile                     (waveForTest, fullPath);
    IntS index;
    IntS nonzeros;
    IntS start;
    while (index< 92161){
    
    
        if (myWaveform.refArray[index] !=0.1)
        {
            myWaveform.refArray[index].Print();
        
           if (nonzeros == 0)
           {
           start=index;
           }
           ++nonzeros;
        }
    
    ++index;
    }
    
    nonzeros.Print();
    start.Print();
    
    
    IntS index2;
    FloatM1D    NewRefArray(200000);
    index=0;
    FloatM filler;
    
    
    while (index< nonzeros){
    
        index2= index + start;
        filler = myWaveform.refArray[index2];
        NewRefArray.SetValue( index ,filler);

        index=index+1;

        }
    
       
    StringS		waveformPath(StringS("./waveforms/") + "10Mhz_1_24_4_TDDfixed");
    VSA.Math.WriteFloatArray( waveformPath, NewRefArray[*ActiveSites.Begin()], BigEndianSingle );

}

TMResultM fixurf(LTEWAVE LteWave)
{       
    TMResultM      localTMResult(TM_NOTEST);
    
    LteTest waveformUnderTest;
    waveformUnderTest.urffixer(LteWave);
    
    return localTMResult;
}    
    


void PlotAll()
{
    VSA.WAVE.LoadWaveformFile("testwave10_1_24_4",  StringS("./waveforms/")+"lteUplink_bw_10MHz_CP_NCP_RB_1_RBOffset_24_SF_4_TDD_qpsk_SourceFs_184320000_RefFs_11520000_carrier0.urf");
    FloatS WaveSampleRate   = VSA.WAVE.GetBasebandSampleRate("testwave10_1_24_4");
    FloatS WavePeriod       = VSA.WAVE.GetBasebandPeriod("testwave10_1_24_4");
 
    printf("@Wave Sample Rate = %f\n", WaveSampleRate.GetScalarValue());
    printf("@Wave Period      = %f\n", WavePeriod.GetScalarValue());
    //VSAPlotter::PLOT.BasicLine("testwave10_1_24_4", "abc", "def",myWaveform.refArray);
    //FloatS1D itest, qtest;
    //VSA.WAVE.GetBasebandArrays("testwave10_1_24_4", itest, qtest);
    //VSA.WAVE.PrintWaveformParameters("testwave10_1_24_4"); 
    //VSA.WAVE.PlotRfWaveform("testwave10_1_24_4");
    
    
    VSA.WAVE.LoadWaveformFile("testwave10_1_25_1",  StringS("./waveforms/")+"lteUplink_bw_10MHz_CP_NCP_RB_1_RBOffset_25_SF_1_FDD_qpsk_SourceFs_184320000_RefFs_11520000_carrier0.urf");
    FloatS WaveSampleRate2   = VSA.WAVE.GetBasebandSampleRate("testwave10_1_25_1");
    FloatS WavePeriod2       = VSA.WAVE.GetBasebandPeriod("testwave10_1_25_1");
 
    printf("@Wave Sample Rate = %f\n", WaveSampleRate2.GetScalarValue());
    printf("@Wave Period      = %f\n", WavePeriod2.GetScalarValue());
    //VSAPlotter::PLOT.BasicLine("testwave10_1_25_1", "abc", "def",myWaveform.refArray);
    /*FloatS1D itest2, qtest2;
    VSA.WAVE.GetBasebandArrays("testwave10_1_25_1", itest2, qtest2);
    VSA.WAVE.PrintWaveformParameters("testwave10_1_25_1"); 
    VSA.WAVE.PlotRfWaveform("testwave10_1_25_1");
    */
    
    VSA.WAVE.LoadWaveformFile("testwave10_12_19_4",  StringS("./waveforms/")+"lteUplink_bw_10MHz_CP_NCP_RB_12_RBOffset_19_SF_4_TDD_qpsk_SourceFs_184320000_RefFs_11520000_carrier0.urf");
    FloatS WaveSampleRate3   = VSA.WAVE.GetBasebandSampleRate("testwave10_12_19_4");
    FloatS WavePeriod3       = VSA.WAVE.GetBasebandPeriod("testwave10_12_19_4");
 
    printf("@Wave Sample Rate = %f\n", WaveSampleRate3.GetScalarValue());
    printf("@Wave Period      = %f\n", WavePeriod3.GetScalarValue());
    //VSAPlotter::PLOT.BasicLine("testwave10_12_19_4", "abc", "def",myWaveform.refArray);
    /*FloatS1D itest3, qtest3;
    VSA.WAVE.GetBasebandArrays("testwave10_12_19_4", itest3, qtest3);
    VSA.WAVE.PrintWaveformParameters("testwave10_12_19_4"); 
    VSA.WAVE.PlotRfWaveform("testwave10_12_19_4");
    */
}

BoolS LteReferenceResamplerTest(const StringS noResampleCapturePath, const StringS resampleCapturePath, const FloatS noResampleCaptureSampleRate,
                                    const FloatS resampleCaptureSampleRate, const StringS refWaveformPath,
                                    const LTE_BANDWIDTH Bw, const LTE_CP_TYPE CPtype, const LTE_TRIGGER Trigger, 
                                    const BoolS loadRefFromArray, const BoolS isNegTest)
{
    BoolS  isApproxEqual(true);
    
    CalcResults LteResNoRS = LteResamplerTestSetup(noResampleCapturePath, noResampleCaptureSampleRate, refWaveformPath,
                     Bw, CPtype, Trigger, LTE_RESAMPLE_MODE::LTE_RESAMPLE_NONE);
                     
    CalcResults LteResRRS = LteResamplerTestSetup(resampleCapturePath, resampleCaptureSampleRate, refWaveformPath,
                     Bw, CPtype, Trigger, LTE_RESAMPLE_MODE::LTE_RESAMPLE_REF, loadRefFromArray, isNegTest);
    
    // Compare EVM and ACLR results
    if (!isNegTest)
    {
        if (LteResRRS.resampleMode != LTE_RESAMPLE_MODE::LTE_RESAMPLE_REF)
        {
            isApproxEqual &= false;
            std::cout << "Failure! Expected resampling mode " << LTE_RESAMPLE_MODE::LTE_RESAMPLE_REF << ", but set in calc settings is " << LteResRRS.resampleMode << std::endl;
        }
        
        UnsignedS SiteIdx(0);
        FloatS Diff(0.0);
        FloatS Tol(0.1);
        BoolS displayAll(false), isNotMatch(false), isDefaultVal(false);
        std::string isNotMatchStr(displayAll?"":"mismatch!");
        for (auto it = ActiveSites.Begin(); !it.End(); ++it)
        {
            Diff = LteResNoRS.evm[*it] - LteResRRS.evm[*it]; isNotMatch = (Diff < -Tol || Diff > Tol); isDefaultVal = (MATH.Abs(LteResNoRS.evm[*it] - 999.99) < Tol);
            if (isNotMatch || displayAll || isDefaultVal) { isApproxEqual &= false; std::cout << "Site# " << SiteIdx << ", Evm " << isNotMatchStr << "(reference = " << LteResNoRS.evm[*it]  << ", test = " << LteResRRS.evm[*it] << std::endl;}
            /*
            Diff = LteResNoRS.DemodGetDataEvm()[*it] - LteResRRS.DemodGetDataEvm()[*it]; isNotMatch = (Diff < -Tol || Diff > Tol); 
            if (isNotMatch || displayAll) { isApproxEqual &= false; std::cout << "Site# " << SiteIdx << ", Data Evm " << isNotMatchStr << "(reference = " << LteResNoRS.DemodGetDataEvm()[*it] << ", test = " << LteResRRS.DemodGetDataEvm()[*it] << std::endl;}
            Diff = LteResNoRS.DemodGetIQOffset()[*it] - LteResRRS.DemodGetIQOffset()[*it]; isNotMatch = (Diff < -Tol || Diff > Tol); 
            if (isNotMatch || displayAll) { isApproxEqual &= false; std::cout << "Site# " << SiteIdx << " , IQ Offset " << isNotMatchStr << "(reference = " << LteResNoRS.DemodGetIQOffset()[*it] << ", test = " << LteResRRS.DemodGetIQOffset()[*it] << std::endl;}
            Diff = LteResNoRS.DemodGetGainImbalance()[*it] - LteResRRS.DemodGetGainImbalance()[*it]; isNotMatch = (Diff < -Tol || Diff > Tol); 
            if (isNotMatch || displayAll) { isApproxEqual &= false; std::cout << "Site# " << SiteIdx << ", Gain imbalance " << isNotMatchStr << "(reference = " << LteResNoRS.DemodGetGainImbalance()[*it] << ", test = " << LteResRRS.DemodGetGainImbalance()[*it] << std::endl;}
            Diff = LteResNoRS.DemodGetQuadratureError()[*it] - LteResRRS.DemodGetQuadratureError()[*it]; isNotMatch = (Diff < -Tol || Diff > Tol); 
            if (isNotMatch || displayAll) { isApproxEqual &= false; std::cout << "Site# " << SiteIdx << ", Quadrature error " << isNotMatchStr << "(reference = " << LteResNoRS.DemodGetQuadratureError()[*it] << ", test = " << LteResRRS.DemodGetQuadratureError()[*it] << std::endl;}    
            Diff = LteResNoRS.DemodGetCarrierFrequencyOffset()[*it] - LteResRRS.DemodGetCarrierFrequencyOffset()[*it];
            if (isNotMatch || displayAll) { isApproxEqual &= false; std::cout << "Site# " << SiteIdx << ", Carrier freq offset " << isNotMatchStr << "(reference = " << LteResNoRS.DemodGetCarrierFrequencyOffset()[*it] << ", test = " << LteResRRS.DemodGetCarrierFrequencyOffset()[*it] << std::endl;}
            Diff = LteResNoRS.DemodGetRmsPhaseError()[*it] - LteResRRS.DemodGetRmsPhaseError()[*it]; isNotMatch = (Diff < -Tol || Diff > Tol); 
            if (isNotMatch || displayAll) { isApproxEqual &= false; std::cout << "Site# " << SiteIdx << ", RMS Constellation Phase error " << isNotMatchStr << "(reference = " << LteResNoRS.DemodGetRmsPhaseError()[*it] << ", test = " << LteResRRS.DemodGetRmsPhaseError()[*it] << std::endl;}
            Diff = LteResNoRS.DemodGetRmsMagError()[*it] - LteResRRS.DemodGetRmsMagError()[*it]; isNotMatch = (Diff < -Tol || Diff > Tol);  
            if (isNotMatch || displayAll) { isApproxEqual &= false; std::cout << "Site# " << SiteIdx << ", RMS Constellation Magnitude error " << isNotMatchStr << "(reference = " << LteResNoRS.DemodGetRmsMagError()[*it] << ", test = " << LteResRRS.DemodGetRmsMagError()[*it] << std::endl;}
        
            Diff = LteResNoRS.DemodGetMaxDataEvm()[*it] - LteResRRS.DemodGetMaxDataEvm()[*it]; isNotMatch = (Diff < -Tol || Diff > Tol);   
            if (isNotMatch || displayAll) { isApproxEqual &= false; std::cout << "Site# " << SiteIdx << ", RMS Constellation Max Data EVM " << isNotMatchStr << "(reference = " << LteResNoRS.DemodGetMaxDataEvm()[*it] << ", test = " << LteResRRS.DemodGetMaxDataEvm()[*it] << std::endl;}
            Diff = LteResNoRS.DemodGetMaxDataEvmLocation()[*it] - LteResRRS.DemodGetMaxDataEvmLocation()[*it];
            if (isNotMatch || displayAll) { isApproxEqual &= false; std::cout << "Site# " << SiteIdx << ", RMS Constellation Max Data EVM location " << isNotMatchStr << "(reference = " << LteResNoRS.DemodGetMaxDataEvmLocation()[*it] << ", test = " << LteResRRS.DemodGetMaxDataEvmLocation()[*it] << std::endl;}
        
            if (calcObjNoRS.AclrIsEnabled() && calcObjRRS.AclrIsEnabled())
            {
                Diff = LteResNoRS.GetAclrResult(LTE_ACLR_EUTRA, UPPER_CHANNEL)[*it] - LteResRRS.GetAclrResult(LTE_ACLR_EUTRA, UPPER_CHANNEL)[*it]; isNotMatch = (Diff < -Tol || Diff > Tol); 
                if (isNotMatch || displayAll) { isApproxEqual &= false; std::cout << "Site# " << SiteIdx << ", ACLR EUTRA Upper Channel " << isNotMatchStr << "(reference = " << LteResNoRS.GetAclrResult(LTE_ACLR_EUTRA, UPPER_CHANNEL)[*it] << ", test = " << LteResRRS.GetAclrResult(LTE_ACLR_EUTRA, UPPER_CHANNEL)[*it] << std::endl;}
                Diff = LteResNoRS.GetAclrResult(LTE_ACLR_EUTRA, LOWER_CHANNEL)[*it] - LteResRRS.GetAclrResult(LTE_ACLR_EUTRA, LOWER_CHANNEL)[*it]; isNotMatch = (Diff < -Tol || Diff > Tol); 
                if (isNotMatch || displayAll) { isApproxEqual &= false; std::cout << "Site# " << SiteIdx << ", ACLR EUTRA Lower Channel " << isNotMatchStr << "(reference = " << LteResNoRS.GetAclrResult(LTE_ACLR_EUTRA, LOWER_CHANNEL)[*it] << ", test = " << LteResRRS.GetAclrResult(LTE_ACLR_EUTRA, LOWER_CHANNEL)[*it] << std::endl;}        
                Diff = LteResNoRS.GetAclrResult(LTE_ACLR_UTRA_1, UPPER_CHANNEL)[*it] - LteResRRS.GetAclrResult(LTE_ACLR_UTRA_1, UPPER_CHANNEL)[*it]; isNotMatch = (Diff < -Tol || Diff > Tol); 
                if (isNotMatch || displayAll) { isApproxEqual &= false; std::cout << "Site# " << SiteIdx << ", ACLR UTRA 1 Upper Channel " << isNotMatchStr << "(reference = " << LteResNoRS.GetAclrResult(LTE_ACLR_UTRA_1, UPPER_CHANNEL)[*it] << ", test = " << LteResRRS.GetAclrResult(LTE_ACLR_UTRA_1, UPPER_CHANNEL)[*it] << std::endl;}        
                Diff = LteResNoRS.GetAclrResult(LTE_ACLR_UTRA_1, LOWER_CHANNEL)[*it] - LteResRRS.GetAclrResult(LTE_ACLR_UTRA_1, LOWER_CHANNEL)[*it]; isNotMatch = (Diff < -Tol || Diff > Tol); 
                if (isNotMatch || displayAll) { isApproxEqual &= false; std::cout << "Site# " << SiteIdx << ", ACLR UTRA 1 Lower Channel " << isNotMatchStr << "(reference = " << LteResNoRS.GetAclrResult(LTE_ACLR_UTRA_1, LOWER_CHANNEL)[*it] << ", test = " << LteResRRS.GetAclrResult(LTE_ACLR_UTRA_1, LOWER_CHANNEL)[*it] << std::endl;}          
                if (Bw != LTE_BW_1p4MHZ && Bw != LTE_BW_3MHZ)
                {
                    Diff = LteResNoRS.GetAclrResult(LTE_ACLR_UTRA_2, UPPER_CHANNEL)[*it] - LteResRRS.GetAclrResult(LTE_ACLR_UTRA_2, UPPER_CHANNEL)[*it]; isNotMatch = (Diff < -Tol || Diff > Tol); 
                    if (isNotMatch || displayAll) { isApproxEqual &= false; std::cout << "Site# " << SiteIdx << ", ACLR UTRA 2 Upper Channel " << isNotMatchStr << "(reference = " << LteResNoRS.GetAclrResult(LTE_ACLR_UTRA_2, UPPER_CHANNEL)[*it] << ", test = " << LteResRRS.GetAclrResult(LTE_ACLR_UTRA_2, UPPER_CHANNEL)[*it] << std::endl;}        
                    Diff = LteResNoRS.GetAclrResult(LTE_ACLR_UTRA_2, LOWER_CHANNEL)[*it] - LteResRRS.GetAclrResult(LTE_ACLR_UTRA_2, LOWER_CHANNEL)[*it]; isNotMatch = (Diff < -Tol || Diff > Tol); 
                    if (isNotMatch || displayAll) { isApproxEqual &= false; std::cout << "Site# " << SiteIdx << ", ACLR UTRA 2 Lower Channel " << isNotMatchStr << "(reference = " << LteResNoRS.GetAclrResult(LTE_ACLR_UTRA_2, LOWER_CHANNEL)[*it] << ", test = " << LteResRRS.GetAclrResult(LTE_ACLR_UTRA_2, LOWER_CHANNEL)[*it] << std::endl;}                      
                }
            }
            */
            ++SiteIdx;  
        }
    }
    
    VSA.LTE.ClearCalcs();
    VSA.LTE.ClearCalcsResults();
    
    return isApproxEqual;
}

const CalcResults LteResamplerTestSetup(const StringS capturePath, const FloatS captureSampleRate, const StringS refWaveformPath,
                     const LTE_BANDWIDTH Bw, const LTE_CP_TYPE CPtype, const LTE_TRIGGER Trigger, const LTE_RESAMPLE_MODE ResampleMode, 
                     const BoolS loadRefFromArray, const BoolS isNegTest)
{
    LteWaveformData    refWaveform; 
    
    StringS waveformPath = refWaveformPath;
    StringS waveID = "refWvfBw" + CONV.IntToString(Bw) + "CP" + CONV.IntToString(CPtype) + "RSmode" + CONV.IntToString(ResampleMode);
    StringS CalcName = "LteCalcBw" + CONV.IntToString(Bw) + "CP" + CONV.IntToString(CPtype) + "RSmode" + CONV.IntToString(ResampleMode);
        
    // load the waveform
    refWaveform.LoadFromFile(waveID, waveformPath);   
    //================================================================================
    //                  Source Setup                
    //============================================  ====================================
    //PinM   SourcePin        = "RfSource";                     // ADD YOUR OWN source PIN name and make sure  that it exists in your adapter board
    FloatS frequency        = 3.6e9; // 1.784GHz, 914MHz, and 2.569GHz, 3.6GHz
    FloatS level            = 0.0;
    //VSA.LTE.SetSourcePowerMode(RF_POWER_AVERAGE);
    //VSA.LTE.SetSourceSplitMode(true);
      
    VSA.LTE.EnableSourceIqCorrection();   // Enable the IQ correction of the waveform. It can be disabled in the program using VSA.LTE.DisableSourceIqCorrection().
    //VSA.LTE.DisableSourceIqCorrection();
    //VSA.LTE.SourceWaveform(SourcePin, waveID , refWaveform,  frequency, level, true);     // load the waveform only once

    //================================================================================
    //                   Measure Setup                
    //================================================================================
    PinM    MeasurePin      = "RfMeasure";                     // ADD YOUR OWN measure PIN name and make sure that it exists in your adapter board
    FloatS  measSampleRate  = captureSampleRate; 
    FloatS  period          = refWaveform.bbSamples/refWaveform.bbSampleRate;
    FloatS  samples         = MATH.Round(period*measSampleRate); 

    FloatS  LOOffset        = -250e6;
    FloatS  utpAverages     = 1;
    FloatS  digFilter       = 900e6;
    FloatS  ifFilter        = 1000e6;
    FloatS  digLO           = MATH.Abs(LOOffset);
    VSA.LTE.MeasureSetup(MeasurePin, level+refWaveform.bbPeakToAverage, frequency, LOOffset, measSampleRate, samples,  utpAverages, digFilter, ifFilter, -LOOffset);
    // =============== Buffered Demodulator ===================================================
    LteCalc calcObj (CalcName, MeasurePin );            // Create a calculation object named LteCalc1 for the Lte measurement
    
    // =============== Set Signal Options =====================================================
    if (!loadRefFromArray)
        calcObj.DemodLoadReferenceData(refWaveform, true);     // Load the reference data only once on the firs run. 
    else
        calcObj.DemodLoadReferenceData(refWaveform.refArray, refWaveform.refSampleRate, true);
    
    calcObj.SignalDescribeFromWaveform(refWaveform);           // Load the information about the waveform from the .urf object directly  
    calcObj.SignalSetSampleRate(measSampleRate);            // Set the sample rate of the measure   //measSampleRate 
    calcObj.DemodSetResamplingMode(ResampleMode);       // LTE_RESAMPLE_REF , LTE_DOWNSAMPLE_ONLY
     
    // =============== Demod Options =========================================================
    calcObj.DemodEnableConstellationResult(true);
    calcObj.DemodEnableEvmResult(true);
    calcObj.DemodEnableTimeDomainResult(true);
    calcObj.DemodSetSyncMode(Trigger);                // Other options: LTE_TRIGGERED
    calcObj.DemodEnable(true);
                   
    // =============== ACLR Options =========================================================
    calcObj.AclrEnable(true);
    //calcObj.AclrSetCalcSamples(samples);
    
    // ============== Start the calculations =================================================
    //TIME.StartTimer();
    FloatM1D captureTimeDomainM(UTL_VOID);  
    FloatS1D captureTimeDomainSite(samples*2);
    VSA.Math.GetFloatArray(capturePath, captureTimeDomainSite);
    captureTimeDomainM.Resize(captureTimeDomainSite.GetSize());    
    captureTimeDomainM[*ActiveSites.Begin()] = captureTimeDomainSite;
    
    if (!isNegTest)
        VSA.LTE.StartCalcs( calcObj, RF_DATA_CALIBRATED, captureTimeDomainM); // Start the calculation from the calcObj. It can have up to two calc objects
    else
        NEGATIVE(VSA.LTE.StartCalcs( calcObj, RF_DATA_CALIBRATED, captureTimeDomainM));
    

    // ============== Retrieve the results ===================================================
    LteResults LteRes(CalcName, MeasurePin );         // Create an object to retrieve and store the EVM results for the calculation object called "LteCalc1".
                                                         // The result object can be created anywhere in the program after the LteCalc object has been created and StartCalcs has been called.

    LteRes.SetDataTimeOut(isNegTest ? 1.0 : timeoutLTE);                        // Extend the time to wait for the results if needed. 
    
    //FloatS timeElapsed = TIME.StopTimer();
    //FloatS evmPercent = LteRes.DemodGetRmsEvmPercent()[*ActiveSites.Begin()];
    //unsigned upsampleRatio, downsampleRatio;
    //ResamplingRatio(tstWaveform.refSampleRate, VSA.LTE.GetMeasureSampleRateCache(), upsampleRatio, downsampleRatio);
    //std::cout << "Resampling U/D = " << upsampleRatio << "/" << downsampleRatio << std::endl;
    
    // Copy results to structure that will be returned
    CalcResults resStruct;
    if (calcObj.DemodIsEnabled())
    {
        resStruct.resampleMode = calcObj.DemodGetResamplingMode();
        resStruct.evm     = LteRes.DemodGetRmsEvmPercent();
        resStruct.dataEvm = LteRes.DemodGetDataEvm();
        resStruct.iqOffsetdB = LteRes.DemodGetIQOffset();
        resStruct.gainImbalancedB = LteRes.DemodGetGainImbalance();
        resStruct.quadratureErrorDeg = LteRes.DemodGetQuadratureError();
        resStruct.frequencyError = LteRes.DemodGetCarrierFrequencyOffset();
        if (calcObj.DemodIsEnabledEvmWindow())
        {
            resStruct.phaseErrorRmsDeg = LteRes.DemodGetRmsPhaseError();
            resStruct.magErrorRmsPct = LteRes.DemodGetRmsMagError();
            resStruct.evmRmsHi = LteRes.DemodGetRmsEvmHiWindow();
            resStruct.evmRmsLo = LteRes.DemodGetRmsEvmLoWindow();
            resStruct.phaseErrorRmsDegHi = LteRes.DemodGetPhaseErrorHiWindow();
            resStruct.phaseErrorRmsDegLo = LteRes.DemodGetPhaseErrorLoWindow();
            resStruct.magErrorRmsPctHi = LteRes.DemodGetMagErrorHiWindow();
            resStruct.magErrorRmsPctLo = LteRes.DemodGetMagErrorLoWindow();
        }
        resStruct.maxDataEvm = LteRes.DemodGetMaxDataEvm();
        resStruct.maxDataEvmSymbol = LteRes.DemodGetMaxDataEvmLocation();
    }
    if (calcObj.AclrIsEnabled())
    {
        resStruct.UpperEutraAclr1 = LteRes.GetAclrResult(LTE_ACLR_EUTRA, UPPER_CHANNEL);
        resStruct.LowerEutraAclr1 = LteRes.GetAclrResult(LTE_ACLR_EUTRA, LOWER_CHANNEL);
        resStruct.UpperUtraAclr1  = LteRes.GetAclrResult(LTE_ACLR_UTRA_1, UPPER_CHANNEL);
        resStruct.LowerUtraAclr1  = LteRes.GetAclrResult(LTE_ACLR_UTRA_1, LOWER_CHANNEL);
        if (calcObj.SignalGetChannelBandwidth() != LTE_BW_1p4MHZ && calcObj.SignalGetChannelBandwidth() != LTE_BW_3MHZ)
        {
            resStruct.UpperUtraAclr2  = LteRes.GetAclrResult(LTE_ACLR_UTRA_2, UPPER_CHANNEL);
            resStruct.LowerUtraAclr2  = LteRes.GetAclrResult(LTE_ACLR_UTRA_2, LOWER_CHANNEL);
        }
    }    
    
    VSA.LTE.ClearCalcs();
    VSA.LTE.ClearCalcsResults();
    
    return resStruct;
    
}



TMResultM nbiotLegacy(StringS wavePath, LteSubcarrierSpacing subEnum, FloatM expectedEVM)
{
    TMResultM  localTMResult(TM_PASS);

    FloatS frequency = 5e9;
    FloatS level = 0;
    FloatS avg = 1;
    StringS waveName = "waveTest";
    StringS fullwavePath = "./waveforms/" + wavePath;
    
    LtemWaveformData widebandWaveform;
    widebandWaveform.LoadFromFile(waveName, fullwavePath);
    FloatM1D dataFromFile;
    VSA.Math.InterleaveComplex(widebandWaveform.iArray, widebandWaveform.qArray, dataFromFile); 

    // Resmple waveform to Ref Fs [LEGACY demod does not have embedded resampler]
    FloatM1D dataFromFileResampled;
    Channelizer myChan(widebandWaveform.bbSampleRate, true);//input sample rate
    myChan.AddChannel(0.0,  widebandWaveform.refSampleRate,  widebandWaveform.refSampleRate);//output sample rate
    myChan.Channelize(dataFromFile);//resample waveform
    myChan.RetrieveTimeDomain(0, dataFromFileResampled); //retrieve resampled waveform
    
    PinM Measure("RfMeasure");  
    FloatS measSampleRate      = widebandWaveform.refSampleRate; 
    FloatS period              = widebandWaveform.bbSamples/widebandWaveform.bbSampleRate;
    FloatS samples             = MATH.Round(measSampleRate*period);
    FloatS LOOffset            = -250e6;
    FloatS utpAverages         (avg);
    FloatS digFilter           (900e6);
    FloatS ifFilter            (1000e6);
    FloatS digLO               (MATH.Abs(LOOffset));
    
    VSA.HW.MeasureSetup(Measure, level, frequency, LOOffset, measSampleRate, samples, utpAverages, digFilter, DSPFilterTypeS(DSP_FILTER_LOW_PASS), ifFilter, digLO);
    VSA.HW.Measure(timeoutLTE);
    FloatM1D timeDomain = VSA.HW.GetMeasureTimeDomain(false);

    LtemEvmData results;
    LtemDemodOptions demodOptions;
    demodOptions.enableDataEqualizer = true;
    demodOptions.enableEvmWindow = false;
    demodOptions.enableCfoCorrection = false;
    demodOptions.enableIqImbalanceCalc = false;
    demodOptions.enableDcOffsetCorrection = false;

    //using the overloaded call
    VSA.LTEM.UplinkEvm(dataFromFileResampled, widebandWaveform.refArray, widebandWaveform.channelBandwidth, widebandWaveform.cyclicPrefixType, LTE_TRIGGERED, 0.0, widebandWaveform.refSampleRate, subEnum, demodOptions, results, false);

    FloatM resultsEVM = results.evm;

    localTMResult = DLOG.Value(UTL_VOID, resultsEVM, expectedEVM - 1e-3, expectedEVM + 1e-3);
    if (localTMResult == TM_FAIL)
        std::cout << "TEST(nbiotTest) Legacy: FAILED! Expected expectedEVM: "     << expectedEVM    << " Result "<<  resultsEVM       << std::endl;
    
    return(localTMResult);
}

TMResultM nbiotBackgrounded(StringS wavePath, LteSubcarrierSpacing subEnum, FloatM expectedEVM)
{ 
    TMResultM  localTMResult(TM_PASS);
    StringS fullwavePath = "./waveforms/" + wavePath;
    VSA.HW.ClearCalcs();
    
    LtemWaveformData    waveformLTE;
    waveformLTE.LoadFromFile("myWvf", fullwavePath);
    FloatM1D dataFromFile;
    VSA.Math.InterleaveComplex(waveformLTE.iArray, waveformLTE.qArray, dataFromFile); 
    
    FloatS frequency        = 3.6e9;
    FloatS level            = 0.0;
    
    //================================================================================
    //                   Measure Setup                
    //================================================================================
    PinM    MeasurePin      = "RfMeasure";                     
    UnsignedS measOverSamplingRatio = 1;
    FloatS  measSampleRate  = waveformLTE.bbSampleRate;
    FloatS  period          = waveformLTE.bbSamples/waveformLTE.bbSampleRate;
    UnsignedS  samples      = MATH.Round(period*measSampleRate); 
    FloatS  LOOffset        = -250e6;
    FloatS  utpAverages     = 1;
    FloatS  digFilter       = 900e6;
    FloatS  ifFilter        = 1000e6;
    FloatS  digLO           = MATH.Abs(LOOffset);
    VSA.LTE.MeasureSetup(MeasurePin, level+waveformLTE.bbPeakToAverage, frequency, LOOffset, measSampleRate, samples,  utpAverages, digFilter, ifFilter, -LOOffset);
    VSA.LTE.StartMeasure();
    
    // =============== Buffered Demodulator ===================================================
    LteCalc calcObj ("LteCalc1", MeasurePin );                
    // =============== Set Signal Options =====================================================
    calcObj.DemodLoadReferenceData(waveformLTE, true);     
    calcObj.SignalDescribeFromWaveform(waveformLTE);           
    calcObj.SignalSetSampleRate(measSampleRate);               
    calcObj.SignalSetChannelBandwidth(waveformLTE.channelBandwidth);
    calcObj.SignalSetCyclicPrefixType(waveformLTE.cyclicPrefixType);
    calcObj.SignalSetLinkDirection(waveformLTE.linkDirection);
    calcObj.SignalSetUdConfiguration(waveformLTE.udConfig);
    calcObj.SignalSetFrameStructure(waveformLTE.frameStructure);   
    calcObj.SignalSetSubcarrierSpacing(subEnum); // LTE_SUBCARRIER_SPACING_3p75kHz // LTE_SUBCARRIER_SPACING_15kHz
     
    // =============== Demod Options =========================================================
    calcObj.DemodEnableDcOffsetCorrection(false); 
    calcObj.DemodEnableDataEqualizer(true); 
    calcObj.DemodEnableIqImbalanceCalc(false); 
    calcObj.DemodEnableCfoCorrection(false); 
    calcObj.DemodEnableEvmWindow(false);  
    calcObj.DemodEnableConstellationResult(true);
    calcObj.DemodEnableEvmResult(true);
    calcObj.DemodEnableTimeDomainResult(true);
    calcObj.DemodSetSyncMode(LTE_TRIGGERED);                    
    calcObj.DemodEnable(true); 
    calcObj.DemodSetResamplingMode(LTE_RESAMPLE_REF);  
    
    // =============== ACLR Options =========================================================
    calcObj.AclrEnable(false);
    calcObj.AclrEnable(false);
        
    FloatM1D timeDomainM(UTL_VOID);
    timeDomainM = dataFromFile; 
    timeDomainM.Resize(samples*2); // complex measurement retrieved as real
    
    // ============== Start the calculations =================================================    
    VSA.LTE.StartCalcs(calcObj, RF_DATA_CALIBRATED, timeDomainM); 
    
    // ============== Retrieve the results ===================================================
    LteResults LteRes1("LteCalc1", MeasurePin );              
    LteRes1.SetDataTimeOut(timeoutLTE);                           
    
    // Individual EVM results
    FloatM  evmValue = LteRes1.DemodGetRmsEvmPercent();

    localTMResult = DLOG.Value(UTL_VOID, evmValue, expectedEVM - 1e-3, expectedEVM + 1e-3);
    if (localTMResult == TM_FAIL)
        std::cout << "TEST(nbiotTest) Backgrounded: FAILED! Expected expectedEVM: "     << expectedEVM    << " Result "<<  evmValue       << std::endl;
    
    VSA.HW.ClearCalcs();
    return(localTMResult);
}

TMResultM nbiotBackgroundedDescribeWaveform(StringS wavePath, FloatM expectedEVM)
{
    TMResultM  localTMResult(TM_PASS);
    StringS fullwavePath = "./waveforms/" + wavePath;
    VSA.HW.ClearCalcs();
    
    RfModulation::RfWaveformInfo waveformLTE("waveName");
    waveformLTE.LoadWaveform(fullwavePath);
    FloatM1D           ia = waveformLTE.GetIArray();
    FloatM1D           qa = waveformLTE.GetQArray();
    FloatM1D dataFromFile;
    VSA.Math.InterleaveComplex(ia, qa, dataFromFile); 
    FloatS  measSampleRate = waveformLTE.GetSampleRate();
    FloatS  period          = waveformLTE.GetSamples()/measSampleRate;
    FloatM par = waveformLTE.GetPeakToAverage();
    
    FloatS frequency        = 3.6e9;
    FloatS level            = 0.0;

    //================================================================================
    //                   Measure Setup                
    //================================================================================
    PinM    MeasurePin      = "RfMeasure";                     
    UnsignedS measOverSamplingRatio = 1;
    UnsignedS  samples      = MATH.Round(period*measSampleRate); 
    FloatS  LOOffset        = -250e6;
    FloatS  utpAverages     = 1;
    FloatS  digFilter       = 900e6;
    FloatS  ifFilter        = 1000e6;
    FloatS  digLO           = MATH.Abs(LOOffset);
    VSA.LTE.MeasureSetup(MeasurePin, level+par, frequency, LOOffset, measSampleRate, samples,  utpAverages, digFilter, ifFilter, -LOOffset);
    VSA.LTE.StartMeasure();
    
    // =============== Buffered Demodulator ===================================================
    LteCalc calcObj ("LteCalc1", MeasurePin );                 
    // =============== Set Signal Options =====================================================
    calcObj.DemodLoadReferenceData(waveformLTE);     
    calcObj.SignalDescribeFromWaveform(waveformLTE);  // using RfModulation::RfWaveformInfo object, thus no need to set the subcarrier spacing          
    calcObj.SignalSetSampleRate(measSampleRate);               
    
    // =============== Demod Options =========================================================
    calcObj.DemodEnableDcOffsetCorrection(false); 
    calcObj.DemodEnableDataEqualizer(true); 
    calcObj.DemodEnableIqImbalanceCalc(false); 
    calcObj.DemodEnableCfoCorrection(false); 
    calcObj.DemodEnableEvmWindow(false);  
    calcObj.DemodEnableConstellationResult(true);
    calcObj.DemodEnableEvmResult(true);
    calcObj.DemodEnableTimeDomainResult(true);
    calcObj.DemodSetSyncMode(LTE_FREE_RUN);                    
    calcObj.DemodEnable(true);   
    calcObj.DemodSetResamplingMode(LTE_RESAMPLE_REF);   
    
    // =============== ACLR Options =========================================================
    calcObj.AclrEnable(false);
        
    FloatM1D timeDomainM(UTL_VOID);
    timeDomainM = dataFromFile;
    timeDomainM.Resize(samples*2);  // *2 retrieving a complex measurement
    
    // ============== Start the calculations =================================================    
    VSA.LTE.StartCalcs( calcObj, RF_DATA_CALIBRATED, timeDomainM);
    
    // ============== Retrieve the results ===================================================
    LteResults LteRes1("LteCalc1", MeasurePin );
    LteRes1.SetDataTimeOut(timeoutLTE);
    FloatM  evmValue = LteRes1.DemodGetRmsEvmPercent();

    VSA.HW.ClearCalcs();
    return(localTMResult);
}

TMResultM nbiotTest(){
    TMResultM  localTMResult(TM_PASS);
    TMResultM  tmpTMResult(TM_PASS);
    FloatM expectedEVM = 0;
    StringS waveName;

    //Legacy
    expectedEVM = 0;
    waveName = "nbiot_15khz_mcs0_isc0_irep0_fs7.68MHz_seed12345_ref7.68mhz.urf";
    tmpTMResult = nbiotLegacy(waveName, LTE_SUBCARRIER_SPACING_15kHz, expectedEVM); 
    if(tmpTMResult == TM_FAIL) std::cout<<"nbiotTest FAILED - Legacy calc - waveName: "<< waveName << std::endl;
    localTMResult |= tmpTMResult;
    
    waveName = "nbiot_15khz_mcs2_isc0_irep0_fs7.68MHz_seed12345_ref7.68mhz.urf";
    tmpTMResult = nbiotLegacy(waveName, LTE_SUBCARRIER_SPACING_15kHz, expectedEVM); 
    if(tmpTMResult == TM_FAIL) std::cout<<"nbiotTest FAILED - Legacy calc - waveName: "<< waveName << std::endl;
    localTMResult |= tmpTMResult;
    
    waveName = "nbiot_15khz_mcs2_isc12_irep0_fs7.68MHz_seed12345_ref7.68mhz.urf";
    tmpTMResult = nbiotLegacy(waveName, LTE_SUBCARRIER_SPACING_15kHz, expectedEVM);
    if(tmpTMResult == TM_FAIL) std::cout<<"nbiotTest FAILED - Legacy calc - waveName: "<< waveName << std::endl;
    localTMResult |= tmpTMResult;
    
    waveName = "nbiot_15khz_mcs2_isc16_irep0_fs7.68MHz_seed12345_ref7.68mhz.urf";
    tmpTMResult = nbiotLegacy(waveName, LTE_SUBCARRIER_SPACING_15kHz, expectedEVM);
    if(tmpTMResult == TM_FAIL) std::cout<<"nbiotTest FAILED - Legacy calc - waveName: "<< waveName << std::endl;
    localTMResult |= tmpTMResult;

    waveName = "nbiot_15khz_mcs2_isc18_irep0_fs11.52MHz_seed12345_ref7.68mhz.urf";
    tmpTMResult = nbiotLegacy(waveName, LTE_SUBCARRIER_SPACING_15kHz, expectedEVM);
    if(tmpTMResult == TM_FAIL) std::cout<<"nbiotTest FAILED - Legacy calc - waveName: "<< waveName << std::endl;
    localTMResult |= tmpTMResult;
    
    waveName = "nbiot_3.75khz_mcs0_isc0_irep0_fs7.68MHz_seed12345_ref7.68mhz.urf";
    tmpTMResult = nbiotLegacy(waveName, LTE_SUBCARRIER_SPACING_3p75kHz, expectedEVM);
    if(tmpTMResult == TM_FAIL) std::cout<<"nbiotTest FAILED - Legacy calc - waveName: "<< waveName << std::endl;
    localTMResult |= tmpTMResult;

    waveName = "nbiot_3.75khz_mcs2_isc0_irep0_fs7.68MHz_seed12345_ref11.52mhz.urf";
    if(tmpTMResult == TM_FAIL) std::cout<<"nbiotTest FAILED - Legacy calc - waveName: "<< waveName << std::endl;
    tmpTMResult = nbiotLegacy(waveName, LTE_SUBCARRIER_SPACING_3p75kHz, expectedEVM);
    localTMResult |= tmpTMResult;
    
    //Backgrounded
    expectedEVM = 0;
    waveName = "nbiot_15khz_mcs0_isc0_irep0_fs7.68MHz_seed12345_ref7.68mhz.urf";
    tmpTMResult = nbiotBackgrounded(waveName, LTE_SUBCARRIER_SPACING_15kHz, expectedEVM); 
    if(tmpTMResult == TM_FAIL) std::cout<<"nbiotTest FAILED - Backgrounded calc - waveName: "<< waveName << std::endl;
    localTMResult |= tmpTMResult;

    waveName = "nbiot_15khz_mcs2_isc0_irep0_fs7.68MHz_seed12345_ref7.68mhz.urf";
    tmpTMResult = nbiotBackgrounded(waveName, LTE_SUBCARRIER_SPACING_15kHz, expectedEVM); 
    if(tmpTMResult == TM_FAIL) std::cout<<"nbiotTest FAILED - Backgrounded calc - waveName: "<< waveName << std::endl;
    localTMResult |= tmpTMResult;
    
    waveName = "nbiot_15khz_mcs2_isc12_irep0_fs7.68MHz_seed12345_ref7.68mhz.urf";
    tmpTMResult = nbiotBackgrounded(waveName, LTE_SUBCARRIER_SPACING_15kHz, expectedEVM);
    if(tmpTMResult == TM_FAIL) std::cout<<"nbiotTest FAILED - Backgrounded calc - waveName: "<< waveName << std::endl;
    localTMResult |= tmpTMResult;

    waveName = "nbiot_15khz_mcs2_isc16_irep0_fs7.68MHz_seed12345_ref7.68mhz.urf";
    tmpTMResult = nbiotBackgrounded(waveName, LTE_SUBCARRIER_SPACING_15kHz, expectedEVM);
    if(tmpTMResult == TM_FAIL) std::cout<<"nbiotTest FAILED - Backgrounded calc - waveName: "<< waveName << std::endl;
    localTMResult |= tmpTMResult;

    waveName = "nbiot_15khz_mcs2_isc18_irep0_fs11.52MHz_seed12345_ref7.68mhz.urf";
    tmpTMResult = nbiotBackgrounded(waveName, LTE_SUBCARRIER_SPACING_15kHz, expectedEVM);
    if(tmpTMResult == TM_FAIL) std::cout<<"nbiotTest FAILED - Backgrounded calc - waveName: "<< waveName << std::endl;
    localTMResult |= tmpTMResult;

    waveName = "nbiot_3.75khz_mcs0_isc0_irep0_fs7.68MHz_seed12345_ref7.68mhz.urf";
    tmpTMResult = nbiotBackgrounded(waveName, LTE_SUBCARRIER_SPACING_3p75kHz, expectedEVM);
    if(tmpTMResult == TM_FAIL) std::cout<<"nbiotTest FAILED - Backgrounded calc - waveName: "<< waveName << std::endl;
    localTMResult |= tmpTMResult;

    waveName = "nbiot_3.75khz_mcs2_isc0_irep0_fs7.68MHz_seed12345_ref11.52mhz.urf";
    tmpTMResult = nbiotBackgrounded(waveName, LTE_SUBCARRIER_SPACING_3p75kHz, expectedEVM);
    if(tmpTMResult == TM_FAIL) std::cout<<"nbiotTest FAILED - Backgrounded calc - waveName: "<< waveName << std::endl;
    localTMResult |= tmpTMResult;

    //Describe waveform API
    waveName = "nbiot_3.75khz_mcs2_isc0_irep0_fs7.68MHz_seed12345_ref11.52mhz.urf";
    tmpTMResult = nbiotBackgroundedDescribeWaveform(waveName, expectedEVM);
    if(tmpTMResult == TM_FAIL) std::cout<<"nbiotTest FAILED - Backgrounded DescribeWaveform API calc - waveName: "<< waveName << std::endl;
    localTMResult |= tmpTMResult;
    
    waveName = "nbiot_15khz_mcs2_isc12_irep0_fs7.68MHz_seed12345_ref7.68mhz.urf";
    tmpTMResult = nbiotBackgroundedDescribeWaveform(waveName, expectedEVM);
    if(tmpTMResult == TM_FAIL) std::cout<<"nbiotTest FAILED - Backgrounded DescribeWaveform API calc - waveName: "<< waveName << std::endl;
    localTMResult |= tmpTMResult;

    if (localTMResult == TM_FAIL){
        std::cout<<"nbiotTest FAILED "<< localTMResult << std::endl;
    }

    return(localTMResult);
}
