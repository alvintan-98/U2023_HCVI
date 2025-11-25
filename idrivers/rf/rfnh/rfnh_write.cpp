/*************************************************************************\
* (c) Copyright 2013-2013 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/********************************************
 * NightHawk RF Physical driver
 * 2011-12-21 rnardi
 ******************************************/

#include "rfnh.h"
#include "rfnh_driver.h"
#include "rfnh_properties.h"
#include "nh_synth_io.h"
#include <cmath>
#include "rfnh_data.h"
#include "nh_dig_io.h"
#include "nh_awg_io.h"

#include "dev/UTLFocusFrequencySupport.h"
#include <stdio.h>
#include <string>
#include "testerbus/manager/TesterBusIf.h"

extern NightHawkCalTable  * RFNHCAL[];
extern RFNH_HARDWARE *       RFNHHW;
extern UTL_RF_SETUP_MANAGER* RFNHSM;
extern UTL_WAVEFORM_MANAGER* RFNHWM;
extern UTL_PROPERTY_MANAGER* RFNHDSPPM;
extern RFNH_DRIVER*          RFNHDRV;
extern UTL_PROPERTY_MANAGER* RFNHPM;
extern FILE * drvLogFD;
extern bool StartTest;
StringS headType = "";

unsigned int         RFNHCaptureAverages = 1;
unsigned int    	  RFNHCaptureSize = 0;


RFNH_MEASURE_TYPE     RFNHMeasureType = RFNH_MEASURE_TYPE_SCALAR;

/******************************************
 * UTL_RFNH_PR_INITIALIZE::Write
 *
 * initialize the rf/dig/awg hardware
 *********************************************/
void UTL_RFNH_PR_INITIALIZE::Write(const int& value)
{
  logStatus("IN: UTL_RFNH_PR_INITIALIZE::Write");
  //Do In this order so HW initialuize can set cache to init state
  RFNHDRV->InitializeEntirePropertyCache();
  RFNHHW->Initialize();


  //if(sts.size()>0)
  //UTL_ReportError(UTL_ERR_INVALID_PARAMETER, sts.c_str(), UTL_VOID, NO_SITES, "Property", this->GetName(),  __FILE__, __LINE__);
}

/******************************************
 * UTL_RFNH_PR_SOURCE_SETUP::Write
 ********************************************/
void UTL_RFNH_PR_SOURCE_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
{
    
    logStatus("IN: UTL_RFNH_PR_SOURCE_SETUP::Write");
    // get reference to struct
    const UTL_RF_SOURCE_STRUCT& st =(const UTL_RF_SOURCE_STRUCT&) value;
    
    // get # of tones
    unsigned short tones = RFNHSM->GetTones();
    RF_TONE last_tone = RFNHSM->GetLastTone();;
    
    if ( st.Task==UTL_RF_SOURCE_PATH_TASK ) // BOB this is RF32 diag task lets get out of here
        return;

    utl_IPinMLIter i_pin;
    utl_IRFloatM1DIter i_frequency(st.Frequency1, i_pin);

    if ( st.Task==UTL_RF_SOURCE_DSA_TASK ) // This gives the user independant DSA control
    {
        utl_IRFloatM1DIter i_dsa1(st.DSA1, i_pin);
        utl_IRFloatM1DIter i_dsa2(st.DSA2, i_pin);
        utl_IRFloatM1DIter i_dsa3(st.DSA3, i_pin);
       // utl_IRFloatM1DIter i_path(st.Path, i_pin);
        
        for ( i_pin = pins.Begin(); !i_pin.End(); i_pin++ )
        {
		    int	 	inst = (*i_pin).GetInstance();

			// Freq, Path, DSA1, DSA2, DSA3
            // path=frequency[brick] > 4.4e9 ? SRC_THRU_GAIN_HF : SRC_THRU_GAIN_LF ;

             RFNH_SOURCE_PATH srcPath = SRC_ISOL;
             switch(st.usrPath)
             {
             case (RF_THRU_THRU) :
                 srcPath = SRC_THRU_THRU;
                 break;
             case (RF_GAIN_THRU) :
                 //REPORT ERROR
                 UTL_ReportError (UTL_ERR_GENERIC_WARNING, "Uncalibrated Source Path", UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                 break;
             case (RF_THRU_GAIN) :
                 srcPath = (*i_frequency > 4.4e9) ? SRC_THRU_GAIN_HF : SRC_THRU_GAIN_LF ;
                 break;
             case (RF_GAIN_GAIN) :
                 srcPath = (*i_frequency > 4.4e9) ? SRC_GAIN_GAIN_HF : SRC_GAIN_GAIN_LF;
                 break;
             } //switch

            SetSource(inst+1, *i_frequency, round(*i_dsa1), round(*i_dsa2), round(*i_dsa3), srcPath, true/*needToSetupSrcModule*/);
        } //piter
        // need properties for the DSA settings for the GDT Panel and redundancy checks
        RFNHDSA1Tone1->SetCache(pins, st.DSA1);
        RFNHDSA2Tone1->SetCache(pins, st.DSA2);
        RFNHDSA3Tone1->SetCache(pins, st.DSA3);
        return;
    } // UTL_RF_SOURCE_DSA_TASK

   utl_IRFloatM1DIter i_level1(st.Level1, i_pin);

    // temporary storage (per port)
    double expected_level;
    double port_level[RFNH_MAX_PORTS];
    bool   setupPort[RFNH_MAX_PORTS];
    double user_offset[RFNH_MAX_PORTS];
    double maxLevel[RFNH_BRICKS];
    double frequency[RFNH_BRICKS];
    bool   setupBrickSource[RFNH_BRICKS];
    
    for ( int i=0; i<RFNH_MAX_PORTS; i++ )
        setupPort[i]=false;
    for ( int i=0; i<RFNH_BRICKS; i++ )
    {
        maxLevel[i]=-200;
        frequency[i]=0.0;
        setupBrickSource[i]=false;
    }

    //Get max level & frequency for each brick
    for ( i_pin = pins.Begin(); !i_pin.End(); i_pin++ )
    {
        // get pin info
        SITE site = (*i_pin).GetSite();
	    int	 	inst = (*i_pin).GetInstance();
        unsigned slot=(*i_pin).GetBoardSlot();
        unsigned short i_port = inst;
        logStatus("       slot=%d",slot);
    
        int  hwType   = (*i_pin).GetHardwareType();
        if ( hwType != RFNHDRV->HWTypeRFNH )
            continue;
    
        if ( (SRC_IO::isCalFileLoaded(slot)==false) && !using_sim )
        {
            UTL_ReportError (UTL_ERR_GENERIC_WARNING, "Source Calibration File was not loaded", UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return;
        }
    
        // get user offset
        user_offset[i_port] = RFNHSourceLevelOffset->GetCache(inst);
    
        unsigned brick = inst < 4 ? 0 : 1;
        float cableLoss=0.0;
    
        frequency[brick]=*i_frequency; //If different frequencies per port, set the brick to the last one

        if(headType == "")
			headType = SYS.GetTestHeadType();
        std::string const &systemType(LTXC::Core::TesterBusIf().getSystemConfiguratorName()); 
        
//        printf("UTL_RFNH_PR_SOURCE_SETUP got headType: %s, and systemType: %s \n", (const char *)headType, systemType.c_str());
           
        if((headType == "DMD") || ( systemType.compare("DMD") == 0 ))
        {
            //printf("RFNH Source Setup Applying Diamond Cableloss \n");
            cableLoss=RFNH_DATA::GetDiamondCableLoss(*i_frequency);
        }
        else if((headType == "DMDx") || ( systemType.compare("PHX") == 0 ))
        {
//            printf("RFNH Source Setup Applying DiamondX Cableloss \n");
            cableLoss=RFNH_DATA::GetDiamondXCableLoss(*i_frequency);
        }
            
//        if ( systemType.compare("DMD") == 0 )
//	        cableLoss = RFNH_DATA::GetDiamondCableLoss(*i_frequency);
//        else if ( systemType.compare("DMDx") == 0 ) 
//	        cableLoss = RFNH_DATA::GetDiamondXCableLoss(*i_frequency);
    
        port_level[i_port]= *i_level1 - user_offset[i_port]- cableLoss;
        expected_level= *i_level1 - user_offset[i_port];  // we do not want the cable loss here
        setupPort[i_port]=true;
        setupBrickSource[brick]=true;
        maxLevel[brick]= expected_level > maxLevel[brick] ? expected_level : maxLevel[brick]; //Use maxLevel to select SRC path
        SET_CACHE_4(RFNHLevelTone1 , inst, maxLevel[brick]);
    
    }   
    
    double dsa1ValueArray[RFNH_BRICKS];
    double dsa2ValueArray[RFNH_BRICKS];
    double dsa3ValueArray[RFNH_BRICKS];
    double maxpoutdsa;
    double thruThruSwitchPoint;
    double thruGainSwitchPoint;
    double freq;
    
    RFNH_SOURCE_PATH path;
    GainPath gPath;
    
    FloatM1D dsa1Values(RFNH_BRICKS);
    FloatM1D dsa2Values(RFNH_BRICKS);
    FloatM1D dsa3Values(RFNH_BRICKS);
    
    //Rev4 Cal provides a DSA table and switch points in Cal file.
    //If a Rev4 Cal file is present, then we must load these values from the CAL table
    //otherwise we will compute them.
    unsigned calRev;
    
    for ( int brick=0; brick<RFNH_BRICKS; brick++ )
    {
        calRev = RFNHCAL[brick]->GetCalFileVersion();
        freq=frequency[brick];

        if ( setupBrickSource[brick]==true )
        {
            if(calRev <=3)
            {
              if(RF_PERFORMANCE_HIGH_SNR == st.Performance)
              {
                //Select path
                path=freq > 4.4e9 ? SRC_GAIN_GAIN_HF : SRC_GAIN_GAIN_LF ;
                gPath=NH_GAIN_GAIN;

                if ( maxLevel[brick] <= -20 )
                {
                    path=freq > 4.4e9 ? SRC_THRU_GAIN_HF : SRC_THRU_GAIN_LF ;
                    gPath=NH_THRU_GAIN;
                }
                if ( maxLevel[brick] <= -50 )
                {
                    path=SRC_THRU_THRU;
                    gPath=NH_THRU_THRU;
                }

                if ( gPath ==NH_GAIN_GAIN )
                {
                    if ( freq<3.7e9 )
                    {
                        maxpoutdsa =   round((pow(freq/1e6, 5.0)*1.8948e-16) + (powf(freq/1e6, 4.0)*-2.69697e-12)+(powf(freq/1e6, 3.0)*1.31706e-8)+
                                             (powf(freq/1e6, 2.0)*-2.63757e-5)+((freq/1e6)*0.014890935)+17.57245736);
                    }
                    else
                    {
                        if ( freq>5.2e9 )
                            maxpoutdsa = 4.0;
                        else
                            maxpoutdsa = 0.0;            
                    }
                }
                else
                    maxpoutdsa=0.0;
              } //end RF_PERFORMANCE_HIGH_SNR mode
              else
              {
                //RF_PERFORMANCE_HIGH_LINEARITY Mode
                path=freq > 4.4e9 ? SRC_THRU_GAIN_HF : SRC_GAIN_GAIN_LF ;
                gPath=freq > 4.4e9 ? NH_THRU_GAIN :NH_GAIN_GAIN;
                maxpoutdsa = 0.0;

                thruThruSwitchPoint = freq > 4.4e9 ? -45.0 : -35.0;
                thruGainSwitchPoint = -20.0;

                if (freq < 4.4e9)
                 thruGainSwitchPoint = -17.0;
                if (freq < 2.0e9)
                 thruGainSwitchPoint = -10.0;
                if (freq < 1.0e9)
                 thruGainSwitchPoint = -8.0;

                if ( maxLevel[brick] <= thruGainSwitchPoint)
                {
                    path=freq > 4.4e9 ? SRC_THRU_GAIN_HF : SRC_THRU_GAIN_LF ;
                    gPath=NH_THRU_GAIN;
                }

                if ( maxLevel[brick] <= thruThruSwitchPoint)
                {
                    path=SRC_THRU_THRU;
                    gPath=NH_THRU_THRU;
                }

                if(freq > 4.4e9)
                {
                    if(gPath == NH_THRU_GAIN)
                    {
                        maxpoutdsa = 2.0;
                        if(freq<5.95e9)
                            maxpoutdsa = 2.0;
                        if(freq<5.85e9)
                            maxpoutdsa = 3.0;
                        if(freq<5.75e9)
                            maxpoutdsa = 4.0;
                        if(freq<5.65e9)
                            maxpoutdsa = 5.0;
                        if(freq<5.3e9)
                            maxpoutdsa = 4.0;
                        if(freq<5.1e9)
                            maxpoutdsa = 3.0;
                        if(freq<4.9e9)
                            maxpoutdsa = 2.0;
                        if(freq<4.7e9)
                            maxpoutdsa = 1.0;
                        if(freq<4.5e9)
                            maxpoutdsa = 0.0;
                    }
                }else {
                    if (gPath == NH_GAIN_GAIN )
                    {
                        if ( freq<3.7e9 )
                        {
                            maxpoutdsa =   round((pow(freq/1e6, 5.0)*1.8948e-16) + (powf(freq/1e6, 4.0)*-2.69697e-12)+(powf(freq/1e6, 3.0)*1.31706e-8)+
                                       (powf(freq/1e6, 2.0)*-2.63757e-5)+((freq/1e6)*0.014890935)+17.57245736+3.0); //NOTE THE +3
                        }
                    }
                }
              } //End High Linearity Performance Mode
            } //end rev 3 cal
            else //use Rev 4 Cal table
            {
                if(RF_PERFORMANCE_HIGH_SNR == st.Performance)
                {
                    //Select paths
                    path=freq > 4.4e9 ? SRC_GAIN_GAIN_HF : SRC_GAIN_GAIN_LF ;
                    gPath=NH_GAIN_GAIN;
                    
                    if ( maxLevel[brick] <= -20 )
                    {
                        path=freq > 4.4e9 ? SRC_THRU_GAIN_HF : SRC_THRU_GAIN_LF ;
                        gPath=NH_THRU_GAIN;
                    }
                    if ( maxLevel[brick] <= -50 )
                    {
                        path=SRC_THRU_THRU;
                        gPath=NH_THRU_THRU;
                    }

                    //for GAIN_GAIN Get maxpoutdsa from Source caltable
                    if ( gPath ==NH_GAIN_GAIN )
                        maxpoutdsa=RFNHCAL[brick]->Source.GetMinDsa1Value(freq);
                    else
                        maxpoutdsa = 0.0;

                    } //end RF_PERFORMANCE_HIGH_SNR mode
                else
                {
                    //RF_PERFORMANCE_HIGH_LINEARITY Mode
                    path=freq > 4.4e9 ? SRC_THRU_GAIN_HF : SRC_GAIN_GAIN_LF ;
                    gPath=freq > 4.4e9 ? NH_THRU_GAIN :NH_GAIN_GAIN;
                    
                    thruThruSwitchPoint = freq > 4.4e9 ? -45.0 : -35.0;
                    thruGainSwitchPoint = -20.0;

                    if (freq < 4.4e9)
                        thruGainSwitchPoint = -17.0;
                    if (freq < 2.0e9)
                        thruGainSwitchPoint = -10.0;
                    if (freq < 1.0e9)
                        thruGainSwitchPoint = -8.0;
                        
                    if ( maxLevel[brick] <= thruGainSwitchPoint)
                    {
                        path=freq > 4.4e9 ? SRC_THRU_GAIN_HF : SRC_THRU_GAIN_LF ;
                        gPath=NH_THRU_GAIN;
                    }
                    if ( maxLevel[brick] <= thruThruSwitchPoint)
                    {
                        path=SRC_THRU_THRU;
                        gPath=NH_THRU_THRU;
                    }
                        
                    maxpoutdsa = 0.0;
                    if ( gPath ==NH_GAIN_GAIN )
                        maxpoutdsa=RFNHCAL[brick]->Source.GetMinDsa1Value(freq)+3.0;
                    else
                    {
                        if(freq > 4.4e9)
                        {
                            if(gPath == NH_THRU_GAIN)
                            {
                                maxpoutdsa = 2.0;
                                if(freq<5.95e9)
                                    maxpoutdsa = 2.0;
                                if(freq<5.85e9)
                                    maxpoutdsa = 3.0;
                                if(freq<5.75e9)
                                    maxpoutdsa = 4.0;
                                if(freq<5.65e9)
                                    maxpoutdsa = 5.0;
                                if(freq<5.3e9)
                                    maxpoutdsa = 4.0;
                                if(freq<5.1e9)
                                    maxpoutdsa = 3.0;
                                if(freq<4.9e9)
                                    maxpoutdsa = 2.0;
                                if(freq<4.7e9)
                                    maxpoutdsa = 1.0;
                                if(freq<4.5e9)
                                    maxpoutdsa = 0.0;
                            }
                        }
                    }

                } //End High Linearity Performance Mode
             } //end rev 4 cal

    #ifdef BOB
            FILE * SrcLogFD=SRC_IO::IsCalLogOn();
            if ( StartTest && SrcLogFD )
            {
                fprintf(SrcLogFD,"SOURCE SETUP\n");
                fprintf(SrcLogFD,"Port    Freq               Level   MaxPout    calf    totalAtten attenToUse attenToUse2 maxpoutdsa outputdsa      dsa1    dsa1    dsa3\n");
                StartTest=false;
            }
    #endif
            //CalculateA settings
            double maxpoutdsa1=maxpoutdsa;
            double maxpoutdsa2=maxpoutdsa;
            unsigned int key=SRC_IO::MakeRangeKey(GetNHBrickSlot(brick+1),gPath,maxpoutdsa,0.0);
            if ( key == NH_BAD_KEY )
            {
                UTL_ReportError (UTL_ERR_GENERIC_WARNING, "ERROR: Bad Source Key", UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return;
            }
            int statusCode = 0;
            double maxPout= SRC_IO::GetCalfactor(GetNHBrickSlot(brick+1),frequency[brick],key, statusCode);//getMaxPout( brick, frequency[brick], path, maxpoutdsa1, maxpoutdsa2); 
            if ( maxPout == NH_BAD_CAL_FACTOR_D )
            {
                UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, "ERROR: Bad Source Calfactor", UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__); 
                return;
            }
            if ( statusCode == NH_INVALID_CAL_FACTOR_FREQ )
            {
                // UTL_ReportError (UTL_ERR_GENERIC_WARNING, "Src Frequency is outside calibrated bands" , UTL_VOID, NO_SITES, FLOATS(frequency[brick]), __FILE__, __LINE__); 
                UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Src Frequency is outside calibrated bands", UTL_VOID, NO_SITES, "Frequency:", FloatS(frequency[brick]), __FILE__, __LINE__); 
            }
    
            double totalAtten = maxPout -maxLevel[brick] ; // - cableLoss; moved KL
    
            double dsa1val = 0.0;
            double dsa2val = 0.0;
            double attenToUse1 =0.0;
            double attenToUse2=0.0;
            if ( totalAtten < 0.0 )
            {
                dsa1val = maxpoutdsa1;
                dsa2val= 0.0;
            }
            else
            {
                attenToUse1 = round(totalAtten)+maxpoutdsa;  //we are using 1dB steps
                dsa1val = attenToUse1;
                dsa2val = 0.0;
    
                if ( attenToUse1 > 31 )
                {
                    attenToUse2 =floor(attenToUse1-31);
                    dsa1val = 31.0;
                    dsa2val = attenToUse2;
                }
                if ( attenToUse2 > 31 )
                    dsa2val = 31.0;
    
            }
            bool needToSetupSrcModule=true;
            //Use port 1 for brick 1 and port 5 for brick 2
            unsigned cachePort= brick == 0 ? 1 :5;
            //Calculate DSA 3 setting
            for(int j=brick*4; j<(brick*4)+4; j++)
            //for ( int j = 0; j<RFNH_MAX_PORTS;j++ )
            {
                if ( setupPort[j]==false )
                    continue;
                unsigned port=j+1;
                unsigned int key = SRC_IO::MakeRangeKey(GetNHBrickSlot(brick+1),gPath,dsa1val,dsa2val);
                if ( key == NH_BAD_KEY )
                {
                    UTL_ReportError (UTL_ERR_GENERIC_WARNING, "Source Calibration ERROR:  bad Key", UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    return;
                }
                int statusCode = 0;
                double calf=SRC_IO::GetCalfactor(GetNHBrickSlot(brick+1),frequency[brick], key, statusCode);
                if ( statusCode == NH_INVALID_CAL_FACTOR_FREQ )
                {
                    //UTL_ReportError (UTL_ERR_GENERIC_WARNING, "Src Frequency is outside calibrated bands", UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);  
                    UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Src Frequency is outside calibrated bands", UTL_VOID, NO_SITES, "Frequency:", FloatS(frequency[brick]), __FILE__, __LINE__);
                }
                double outputdsa;
                //	  if(calf <0)
                outputdsa = port_level[j] - calf;
                //else
                //outputdsa = port_level[j] - calf;
                statusCode = 0;
                double dsa3valuetouse=SRC_IO::GetFeDsaCalfactor(GetNHBrickSlot(brick+1),j+1,frequency[brick],outputdsa, statusCode);
                if ( statusCode == NH_INVALID_CAL_FACTOR_FREQ )
                {
                    //UTL_ReportError (UTL_ERR_GENERIC_WARNING, "Src Frequency is outside calibrated bands", UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);  
                    UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Src Frequency is outside calibrated bands", UTL_VOID, NO_SITES, "Frequency:", FloatS(frequency[brick]), __FILE__, __LINE__);
                }
                double dsa3val = dsa3valuetouse * 0.25;
    #ifdef BOB
                if ( SrcLogFD )
                    fprintf(SrcLogFD,"%d       %7.2fMhz      %7.2f  %7.2f    %7.2f    %7.2f    %7.2f   %7.2f   %7.2f    %7.2f       %7.2f %7.2f %7.2f \n",
                            j+1, gPath, frequency[brick]/1000000, port_level[j], maxPout, calf, totalAtten, attenToUse, maxpoutdsa, attenToUse2,outputdsa,dsa1val, dsa2val, dsa3val);
                //}
    #endif
                SRC_IO::LogCalFactors(j+1, gPath,frequency[brick]/1000000, port_level[j], maxPout, calf, 
                                      totalAtten,maxpoutdsa, attenToUse1, attenToUse2, outputdsa,dsa1val, dsa2val, dsa3val);
    
                SetSource(port,frequency[brick],dsa1val, dsa2val, dsa3val, path, needToSetupSrcModule);

                dsa1ValueArray[brick] =  dsa1val;
                dsa2ValueArray[brick] = dsa2val;
                dsa3ValueArray[brick] = dsa3val;
                
                //needToSetupSrcModule=false;
            } //for ( int j = 0; j<RFNH_MAX_PORTS;j++ )
        } //if ( setupBrickSource[brick]==true )
    } // brick loop   

    utl_IRWFloatM1DIter i_dsaVal1(dsa1Values, i_pin);
    utl_IRWFloatM1DIter i_dsaVal2(dsa2Values, i_pin);
    utl_IRWFloatM1DIter i_dsaVal3(dsa3Values, i_pin);
    for ( i_pin = pins.Begin(); !i_pin.End(); i_pin++ )
      {
          // get pin info
          SITE site = (*i_pin).GetSite();
	      int	 	inst = (*i_pin).GetInstance();
          unsigned brickNum  =(inst <4 ? 0 : 1);

          *i_dsaVal1 = dsa1ValueArray[brickNum];
          *i_dsaVal2 = dsa2ValueArray[brickNum];
          *i_dsaVal3 = dsa3ValueArray[brickNum];
    } // piter
    RFNHDSA1Tone1->SetCache(pins, dsa1Values);
    RFNHDSA2Tone1->SetCache(pins, dsa2Values);
    RFNHDSA3Tone1->SetCache(pins, dsa3Values);
}
/**************************************************
 * UTL_RFNH_PR_MODULATION::Write
 *************************************************/
void UTL_RFNH_PR_MODULATION::Write(const utl_IPinML& pins, const BoolM1D& modulation)
{

  logStatus("IN: UTL_RFNH_PR_MODULATION::Write");
  utl_IPinMLIter i_pin;
  utl_IRBoolM1DIter i_modulation(modulation, i_pin);
  for (i_pin = pins.Begin(); !i_pin.End(); i_pin++)
  {
    // get pin info
    int	 	inst = (*i_pin).GetInstance();
    unsigned chan=(*i_pin).GetBoardChannel();
    SetCache(inst, *i_modulation);
    unsigned brick= inst < 4 ? 1: 2;
    logStatus("    brick = %d chan=%d modulation=%d",brick,chan,*i_modulation);

    RFNHDSPPM->WriteProperty(UTL_DSP_PR_RF_SETUP,UTL_DSP_RF_SETUP_STRUCT(UTL_DSP_RF_SETUP_MODULATION_TASK,brick,*i_modulation));
#ifdef BOB //Don't think this needs to be here

    // setup modulation for each tone (if modulated)
    for (RF_TONE tone = RF_TONE_1 ; tone <= RF32SM->GetLastTone() ; ++tone)
			if (RF32SM->IsModulated(tone))
				RF32HW->GetGenerator(RF32SM->GetGenerator(port, tone))->SetModulation(*i_modulation);

		// cache it
		SetCache(inst, *i_modulation);
#endif
  }

}

/**************************************************
 * UTL_RFNH_PR_PREPARE::Write
 *************************************************/
void UTL_RFNH_PR_PREPARE::Write(const int& value)
{
  logStatus("UTL_RFNH_PR_PREPARE::Write");

  //BOB Waiting for cal factors:  if (!(RF32NominalCalFactor->GetCache() & RF_NOMINAL_CAL_FACTOR_ALL_MSR))
  {
    PinML allAwgPinML;

    PinML rfPinML;
    UTL_RF_SETUP_PIN* p_pin = RFNHSM->FirstPin();

    do 
      {
	rfPinML = p_pin->GetPins();
	
	bool  calSuccess = false;//BOB changed 04.23 true;;

	FloatM1D           iCalGain  ;
	FloatM1D           iCalOffset;
	FloatM1D           qCalGain  ;
	FloatM1D           qCalOffset;

	// get internal version of the pin (and filter it by hardware type)
	utl_IPinML rfPins = UTL_GetInternalPinML(rfPinML);
	utl_IPinMLIter i_pin;
	for (i_pin = rfPins.Begin() ; !i_pin.End() ; i_pin++)
	  {
	    // get pin info
		int	 	inst = (*i_pin).GetInstance();
	    SITE    rfPinSite = (*i_pin).GetSite();
	    unsigned pinIndex = (*i_pin).GetPinIndex();
		unsigned slot= (*i_pin).GetBoardSlot();

		// skip applying calfactors, if modulation is NOT enabled
	    if (RFNHModulation->GetCache(inst) == false)
	      {
		calSuccess = false;
		continue;
	      }

	    for ( RF_MODULATION_MODE modulationMode = RF_MODULATION_I; modulationMode <= RF_MODULATION_Q; ++modulationMode)
	      {
		for (RF_TONE tone = RF_TONE_1; tone <= p_pin->GetLastTone(); ++tone)
		  {
		    PinML              awgPinML = p_pin->GetAWGPins(modulationMode, tone);
		    int                numAwgPins = awgPinML.GetNumPins();
	    
		    // if no awg pins in the setup, skip to next tone and mode
		    if ( 0 == numAwgPins )
		      {
			continue;
		      }
		    
		    iCalGain.Resize     (numAwgPins, UTL::SV_CONTENT_KEEP);
		    iCalOffset.Resize   (numAwgPins, UTL::SV_CONTENT_KEEP);
		    qCalGain.Resize     (numAwgPins, UTL::SV_CONTENT_KEEP);
		    qCalOffset.Resize   (numAwgPins, UTL::SV_CONTENT_KEEP);
		    
		    utl_IPinML         awgPins  = UTL_GetInternalPinML(awgPinML);

		    FloatM1D filterFrequency (awgPinML.GetNumPins());
            
		    // if the filter frequency was changed after the define (SetWaveformFilterFreq) then we need to get
		    // current filterFrequency and setup caches
		    RFNHDSPPM->GetProperty(UTL_DSP_PR_FILTER_FREQUENCY, awgPinML, filterFrequency);
		    RFNHSrcFilterFrequency->SetCache(inst,filterFrequency[rfPinSite][pinIndex]);

// if the filter frequency was changed after the define (SetWaveformFilterFreq) then we need to call SPR147678
        // the setup of the AWG again.
        // if(filterFrequency == RFNHSrcFilterFrequency->GetCache(rfPinML))  // need to convert this to the filter type bypass
        // loop through rf pins and call set source
        // SetSource(port, *i_frequency, round(*i_dsa1), round(*i_dsa2), round(*i_dsa3), srcPath, true/*needToSetupSrcModule*/);        
        
		    utl_IPinMLIter     pinItr;
		    utl_IRFloatM1DIter i_filterFrequency(filterFrequency, pinItr);
		    for (utl_IPinMLIter pinItr = awgPins.Begin(); !pinItr.End(); ++pinItr)
		      {
			SITE            site         = (*pinItr).GetSite();
			unsigned        pinIndex     = (*pinItr).GetPinIndex();
			//FloatS          sigFreq      = (tone == RF_TONE_1) ? RFNHFrequencyTone1->GetCache(inst) : RFNHFrequencyTone2->GetCache(inst);
			FloatS          sigFreq      = RFNHFrequencyTone1->GetCache(inst);

			if ( rfPinSite == site )
			  {
			    //BOB Not needed:  RF_GENERATOR    generatorNum = p_pin->GetGenerator(port, tone);
			    PinML           singlePinML  = awgPinML[pinIndex];

			    // convert filter frequency to RF_AWG_FILTER_x
			    RFAwgFilterS awghsbFilter;
			    if ( (filterFrequency[site][pinIndex] <= 10e6) )  //&& (hwType == AWGHSBDriver->HWTypeSWGHSB) )
			      awghsbFilter = RFAwgFilterS(RF_AWG_FILTER_1);
			    else if ( filterFrequency[site][pinIndex] <= 50e6 )
			      awghsbFilter = RFAwgFilterS(RF_AWG_FILTER_2);
			    //else if ( (*i_filterFrequency <= 70e6) && (hwType != AWGHSBDriver->HWTypeSWGHSB) )
			    //awghsbFilter = AWGHSB_FILTER_70MHZ;
			    else if ( filterFrequency[site][pinIndex] <= 100e6)
			      awghsbFilter = RFAwgFilterS(RF_AWG_FILTER_3);
			    else
			      awghsbFilter = RFAwgFilterS(RF_AWG_FILTER_4);

			    // read the calfile and retrieve AWG modulation calfactors
			    /*BOB Temp till cal factors: double* awgCalFactors  = RF32CAL->Get(RFFactorTypeS(RF32_AWG_MODULATION), (1 == ((int)inst%2) == 0)?1:2, 
							     (int)generatorNum, (int)awghsbFilter, 0, 0, 0, (double)sigFreq);*/

          
    int statusCode = 0;
    bool bypass = RFNHSrcFilterFrequency->GetCache(inst) > 50e6 ?true:false;
    DcNull AwgOffset = SRC_IO::GetAwgDcNullValue(slot, sigFreq, bypass, statusCode);
    if( (AwgOffset.inull == NH_BAD_CAL_FACTOR_D) || (AwgOffset.qnull == NH_BAD_CAL_FACTOR_D)){
      UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, "ERROR: Bad Source Awg DCNull Calfactor", UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
      return;
    }
    if(statusCode == NH_INVALID_CAL_FACTOR_FREQ){
      //UTL_ReportError (UTL_ERR_GENERIC_WARNING, "Src Frequency is outside calibrated bands", UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__); 
      UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Src Frequency is outside calibrated bands", UTL_VOID, NO_SITES, "Frequency:", FloatS(sigFreq), __FILE__, __LINE__); 
    }     
 
    ModCalfactor ModCals = SRC_IO::GetModCalfactors(slot, sigFreq, statusCode);      
    if(ModCals.gainImbalance ==NH_BAD_CAL_FACTOR_D){
      UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, "ERROR: Bad Source Modulation Calfactor", UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
      return;
    }            
    if(statusCode == NH_INVALID_CAL_FACTOR_FREQ){
      //UTL_ReportError (UTL_ERR_GENERIC_WARNING, "Src Frequency is outside calibrated bands", UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);  
      UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Src Frequency is outside calibrated bands", UTL_VOID, NO_SITES, "Frequency:", FloatS(sigFreq), __FILE__, __LINE__);
    }     
                    		  
			    if(1)//BOB Temp till cal factors: if (awgCalFactors)
			      {
				if ( RF_MODULATION_I == modulationMode )
				  {
				    iCalGain  [site][pinIndex] = .5; // constant that will stay
				    iCalOffset[site][pinIndex] = AwgOffset.inull;          
     
				  }
				else if ( RF_MODULATION_Q == modulationMode )
				  {
				    qCalGain  [site][pinIndex] = .5; // constant that will stay
				    qCalOffset[site][pinIndex] = AwgOffset.qnull;  
				  }
			      }
			    else
			      {
				calSuccess = false;
				if ( !(UTL_PROPERTY_MANAGER::GetSimulation()) )
				  {
#ifdef PRODUCE_CALFACTOR_ERROR_MESSAGE        
				    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Missing/Invalid Calibration Data for AWG Modulation", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
#endif
				  }
			      }
			  }    //	      if ( rfPinSite == site )
			
		      }  // loop thru awghsbPins
		    
		  }  // loop thru tone
		
	      }  // loop thru mode
	    
	  } //loop thru pins
	
	

   
    // if calfactors are successfully read in, write them to AWG
    	
	for ( RF_MODULATION_MODE modulationMode = RF_MODULATION_I; modulationMode <= RF_MODULATION_Q; ++modulationMode)
	  {
	    for (RF_TONE tone = RF_TONE_1; tone <= p_pin->GetLastTone(); ++tone)
	      {
		PinML              awgPinML   = p_pin->GetAWGPins(modulationMode, tone);
		
		if (awgPinML.GetNumPins())
		  {
		    // set gain using calfactors
		    if ( calSuccess )
		      {
			RFNHDSPPM->WriteProperty(UTL_DSP_PR_GAIN, awgPinML, UTL_DSP_GAIN_STRUCT(UTL_DSP_GAIN_ANALOG_TASK, 
												( RF_MODULATION_I == modulationMode ) ? iCalGain : qCalGain));
              
			// set offset mode
			RFNHDSPPM->WriteProperty(UTL_DSP_PR_OFFSET_MODE, awgPinML, DSPOffsetModeM1D(awgPinML.GetNumPins(), DSPOffsetModeM(DSP_OFFSET_INTERNAL)));
			

      
      			// set offset using calfactors
			RFNHDSPPM->WriteProperty(UTL_DSP_PR_OFFSET, awgPinML, ( RF_MODULATION_I == modulationMode ) ? iCalOffset : qCalOffset);

		      }
		    else {
		      //BOB Don't think I want to do this for now because I always force calSuccess (unless modulation is not enabled
		      //in which case why do I want to do anything with gain/offset).
		      //When we get cal files, I need to do this and set default offset also
		      //
		      //RFNHDSPPM->WriteProperty(UTL_DSP_PR_GAIN, awgPinML, UTL_DSP_GAIN_STRUCT(UTL_DSP_GAIN_ANALOG_TASK, FloatM1D(awgPinML.GetNumPins(), 0.5)));
		    }
		  }
	      }
	  }
	
      }  // loop thru rfpinsn
    while (p_pin = RFNHSM->NextPin());
    //RF32SM->SelectPin( (const PinML)currPin );		//	restore the current pin
  }

  logStatus("        DONE");
}

/*******************************************************
 * UTL_RFNH_PR_DIG_MEASURE_SETUP::Write
 ********************************************************/
void UTL_RFNH_PR_DIG_MEASURE_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
{
  std::string me("IN: UTL_RFNH_PR_DIG_MEASURE_SETUP::Write");
  logStatus("%s",me.c_str());


	// get reference to struct
	const UTL_RF_DIG_MEASURE_STRUCT& st =(const UTL_RF_DIG_MEASURE_STRUCT&) value;

	// get digs pins
	PinML dig_pins = RFNHSM->GetDIGPins();
	unsigned short num_pins = dig_pins.GetNumPins();

	// check for down conversion
	bool bcomplex = (st.Task == UTL_RF_DIG_MEASURE_DOWN_CONVERTED_TASK);

	// calculate actual sample rate
	FloatM rate = st.SampleRate;

	// loop pins
	StringM1D waves(num_pins);

	// delete all previously defined DIG waveforms
	//Need to do this for the case where RF.SetDigitizer is called twice with the same pins
	//Really should check to see if the waveform exists with same pins to prevent
	//the problem where user does:
	//   RF.SetDigitizer(Pin1.......)
	//   RF.SetDigitizer(Pin2.......)
	//But I don't have time before I get laid off...... BOB
	for (unsigned short pin_index = 0 ; pin_index < num_pins ; pin_index++)
	{
	  UTL_CONST_WAVEFORM_MAP_ITERATOR iwave;
	  UTL_DSP_ARBITRARY_WAVEFORM* oldWaveform = dynamic_cast<UTL_DSP_ARBITRARY_WAVEFORM*>(RFNHWM->GetFirstWaveform(iwave));

	  // loop all waveforms
	  while( oldWaveform )
	  {
	      std::string waveName =oldWaveform->GetName();
	      std::size_t found = waveName.find("__RFNH_");
	      if(found != std::string::npos){
		    found=waveName.find("_DIG_");
		    if(found != std::string::npos)
            {
		        //printf("UTL_RFNH_PR_DIG_MEASURE_SETUP::Write calling RFNHWM->Delete(%s)\n", waveName.c_str());
                RFNHWM->Delete(oldWaveform);
		        oldWaveform = dynamic_cast<UTL_DSP_ARBITRARY_WAVEFORM*>(RFNHWM->GetNextWaveform(iwave));
            }
		    else
		        oldWaveform = dynamic_cast<UTL_DSP_ARBITRARY_WAVEFORM*>(RFNHWM->GetNextWaveform(iwave));
	      }else
		    oldWaveform = dynamic_cast<UTL_DSP_ARBITRARY_WAVEFORM*>(RFNHWM->GetNextWaveform(iwave));
	   }
	}

	for (unsigned short pin_index = 0 ; pin_index < num_pins ; pin_index++)
	{
	  StringS wave = "__RFNH_" + dig_pins[pin_index].GetName();
	  //printf("UTL_RFNH_PR_DIG_MEASURE_SETUP::Write REQUESTED waveform="); wave.Print();
	  UTL_DSP_ARBITRARY_WAVEFORM* waveform ; 

	  waveform = new UTL_DSP_ARBITRARY_WAVEFORM(wave, dig_pins[pin_index], bcomplex ? UTL_COMPLEX : UTL_REAL);
	  RFNHWM->Add(waveform);
	  
	  // set waveform parameters
	  waveform->SetSampleRate(rate);   
	  waveform->SetPoints(st.Samples);
	  if(st.DecimationRatio==UTL_VOID)
	    waveform->SetDecimationRatio(1);
	  else
	    waveform->SetDecimationRatio(st.DecimationRatio);
	  waveform->SetUTPAverages(st.AverageMode == RF_AVERAGE_UTP ? st.Averages : UnsignedM(1));
	  waveform->SetLoopCount(st.Loops);
	  waveform->SetRange(0.0); //Range parameter not used for rf measurement. Need to make sure within constraints
	  waveform->SetFilter(st.FilterFrequency > 40e6 ? DSP_FILTER_BYPASS : DSP_FILTER_LOW_PASS);
	  waveform->SetFilterFrequency(st.FilterFrequency);
	  
	  // select waveform
	  StringS sw=waveform->GetName();
	  //printf("Selected waveform="); sw.Print();
	  //printf("  digPins=");dig_pins[pin_index].Print();
	  PinML createdPins = waveform->GetPins();
	  //printf("   createdPins=");createdPins.Print();
	  PinML selPins = waveform->GetSelectedPins();
	  //printf("    selectedPins=");selPins.Print();
	  RFNHWM->Select(waveform, dig_pins[pin_index]);
	  waveform->SetSelection(0, 0);
	  
	  // save waveform name
	  waves.SetValue(pin_index, wave);
	}

	// send selected waveform names to the physical driver
	RFNHDSPPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, dig_pins, waves);

	// set precision
	RFNHDSPPM->WriteProperty(UTL_DSP_PR_LOW_PRECISION_MODE, dig_pins, BoolM1D(num_pins, st.Precision == RF_LOW_PRECISION));

	// set under sampling
	RFNHDSPPM->WriteProperty(UTL_DSP_PR_LOW_SAMPLING_MODE, dig_pins, BoolM1D(num_pins, BoolM(st.LowSampling)));

	// set down conversion
	FloatM if_frequency = (bcomplex ? (st.FrequencyType == RF_IF_FREQUENCY ? st.Frequency : st.Carrier - st.Frequency) : FloatM(0.0));
	FloatM lo_frequency = (bcomplex ? (st.FrequencyType == RF_LO_FREQUENCY ? st.Frequency : st.Carrier - st.Frequency) : FloatM(0.0));
	RFNHDSPPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, dig_pins, 
				 UTL_DSP_DOWNCONVERSION_STRUCT(bcomplex ? UTL_DSP_DOWNCONVERSION_ENABLE_TASK : UTL_DSP_DOWNCONVERSION_DISABLE_TASK,
							       FloatM1D(num_pins, FloatM(st.Carrier)), FloatM1D(num_pins, FloatM(if_frequency))));
	// set decimation ratio
	//	if (st.DecimationRatio > 1)
	//RFNHDSPPM->WriteProperty(UTL_DSP_PR_DECIMATION_RATIO, dig_pins, UnsignedM1D(num_pins, UnsignedM(st.DecimationRatio)));

	// set UTP sync mode
	//BOB ??Property error??	RFNHDSPPM->WriteProperty(UTL_DSP_PR_ENABLE_UTP_SYNC, dig_pins, BoolM1D(num_pins, BoolM(st.UTPSync)));

	// set DDC sync mode
	//BOB ??Property error??	RFNHDSPPM->WriteProperty(UTL_DSP_PR_SYNCHRONIZE_DDC, dig_pins, BoolM1D(num_pins, BoolM(st.SyncDDC)));

	// set internal trigger
#ifdef BOB //Don't think we want to do this. ConnectTrigger takes care of DIG triggering
	UTL_DSP_TRIGGER_CONNECT_TASK_ENUM task = (st.UseInternalTrigger && st.Loops > 1 ? UTL_DSP_TRIGGER_CONNECT_INTERNAL_TASK : UTL_DSP_TRIGGER_DISCONNECT_TASK);
	RFNHDSPPM->WriteProperty(UTL_DSP_PR_TRIGGER_CONNECT, dig_pins, UTL_DSP_TRIGGER_CONNECT_STRUCT(task, DSP_TRIGGER_START, DSP_TRIGGER_RISING, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID));
#endif
	// set sample rate on hardware
	//BOB Don't do here unless we figure out low rate RFNHDSPPM->WriteProperty(UTL_DSP_PR_SAMPLE_RATE, dig_pins, FloatM1D(dig_pins.GetNumPins(), rate));

	// connect to coax
	BoolM1D system_coax = RFNHSM->GetDIGSystemCoax();
	utl_IPinMLIter i_pin;
	utl_IPinML idig_pins = UTL_GetInternalPinML(dig_pins); 
	DSPConnectPathM1D connect_path(dig_pins.GetNumPins());
	utl_IRWEnumM1DIter i_connect_path(connect_path, i_pin);
	utl_IRBoolM1DIter i_system_coax(system_coax, i_pin);
	for (i_pin = idig_pins.Begin(); !i_pin.End(); i_pin++)
		*i_connect_path = (*i_system_coax ? DSP_TO_IF : DSP_TO_COAX1);
	RFNHDSPPM->WriteProperty(UTL_DSP_PR_CONNECT, dig_pins, UTL_DSP_CONNECT_STRUCT (UTL_DSP_CONNECT_TASK, connect_path, DSPConnectModeS(DSP_MODE_SE),ConnectMethodS(CONNECT_REPLACE)));

	// loop pins
	for (i_pin = pins.Begin(); !i_pin.End(); i_pin++)
	{
		// get pin info
		SITE site = (*i_pin).GetSite();
        int	 	inst = (*i_pin).GetInstance();
		unsigned pinIndex = (*i_pin).GetPinIndex();

		// cache data
		RFNHSampleRate->SetCache(inst, st.SampleRate * (st.DecimationRatio == UTL_VOID ? 1 : (int)st.DecimationRatio));
		RFNHSamples->SetCache(inst, st.Samples);
		RFNHResolutionBandwidth->SetCache(inst, st.SampleRate / st.Samples);
		RFNHDigFilterFrequency->SetCache(inst, st.FilterFrequency);
		RFNHAverages->SetCache(inst, st.Averages);
		RFNHAverageMode->SetCache(inst, st.AverageMode);
		RFNHPrecision->SetCache(inst, st.Precision);
		RFNHDownConversion->SetCache(inst, bcomplex);
		RFNHLowSampling->SetCache(inst, st.LowSampling);
		RFNHCarrier->SetCache(inst, bcomplex ? (double)st.Carrier[site] : 0.0);
		RFNHLoops->SetCache(inst, st.Loops);
		RFNHDigLOFrequency->SetCache(inst, lo_frequency[site]);
		RFNHDigIFFrequency->SetCache(inst, if_frequency[site]);
		RFNHConverterRate->SetCache(inst, st.SampleRate);
		RFNHDecimationRatio->SetCache(inst, st.DecimationRatio == UTL_VOID ? 1 : (int)st.DecimationRatio);
		RFNHBin->SetCache(inst, bcomplex ? 0 : RFNH_MATH::Bin(st.Samples, st.SampleRate, RFNHIFFrequency->GetCache(inst), lo_frequency[site]));
        
    
	}

	// save local data
	RFNHCaptureAverages = st.Averages;
	RFNHCaptureSize = st.Samples * st.Loops * (bcomplex ? 2 : 1);


}


/******************************************
 * UTL_RFNH_PR_MEASURE_SETUP::Write
 ****************************************/
void UTL_RFNH_PR_MEASURE_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
{
  logStatus("IN: UTL_RFNH_PR_MEASURE_SETUP::Write");
	// debug

	// get reference to struct
	const UTL_RF_MEASURE_STRUCT& st =(const UTL_RF_MEASURE_STRUCT&) value;

	// save resolution bandwidth and frequency (scalar values)
	double band = st.ResolutionBandwidth.GetScalarValue();
	
	SiteIter si = ActiveSites.Begin();
	double frequency = st.Frequency[*si][0];

	// get measure setup based on resolution bandwidth
	RFNH_MEASURE_DATA msr_data = RFNH_DATA::GetMeasureData(band);

	// get number of pins
	unsigned short num_pins = pins.GetNumPins();

	// setup measure

//	RFNHUserMeasureSetup->Write(pins, UTL_RF_USER_MEASURE_STRUCT (UTL_RF_MEASURE_SETUP_TASK, st.Mode, 
	RFNHUserMeasureSetup->Write(pins, UTL_RF_USER_MEASURE_STRUCT (UTL_RF_USER_MEASURE_SETUP_TASK, st.Mode, 
								      st.Level, st.Frequency, UnsignedM1D(num_pins, UnsignedM(st.Harmonic)), 
                                      FloatM1D(num_pins, msr_data.if_frequency), 
								      RF_FILTER_BAND_PASS, FloatM1D(num_pins, 1e6), FloatM1D(num_pins, 7e6), 
								      UTL_VOID, RF_PERFORMANCE_HIGH_LINEARITY, st.SyncMode, 
								      RF_IF_PATH_AUTO, RF_RCV_PATH_UNKNOWN,true));

	// setup digitizer (if not log amp measure)
	if (RFNHSM->UseDigitizer())
	{
		UTL_RF_DIG_MEASURE_TASK_ENUM task = (band == 0.0 ? UTL_RF_DIG_MEASURE_DOWN_CONVERTED_TASK : UTL_RF_DIG_MEASURE_TASK);
		RFNHDigMeasureSetup->Write(pins, UTL_RF_DIG_MEASURE_STRUCT(task, msr_data.samples, msr_data.sample_rate, UTL_VOID, DSP_FILTER_LOW_PASS, 41e6, 
									   st.Averages, st.AverageMode, RF_HIGH_PRECISION, 1, false, 
									   msr_data.if_frequency, RF_IF_FREQUENCY, 0.0, false, false, true, DSP_CONVERTER_AUTO));
	}

	// set measure type
	RFNHMeasureType = (st.Harmonic == 1 ? RFNH_MEASURE_TYPE_SCALAR : RFNH_MEASURE_TYPE_HARMONICS);
}
/**********************************************************
 * UTL_RFNH_PR_USER_MEASURE_SETUP::Write
 ***********************************************************/
void UTL_RFNH_PR_USER_MEASURE_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
{
 
  logStatus("IN: UTL_RF32_PR_USER_MEASURE_SETUP::Write()");

  // get reference to struct
  const UTL_RF_USER_MEASURE_STRUCT& st =(const UTL_RF_USER_MEASURE_STRUCT&) value;
  // get number of pins
  unsigned short num_pins = pins.GetNumPins();
  
  if(UTL_RF_USER_MEASURE_SETUP_TASK == st.Task || UTL_RF_MEASURE_DSA_TASK == st.Task)
  {
  
  SiteIter si = ActiveSites.Begin();
  double RFfrequency = st.Frequency[*si][0];

  // create dig pin iterator if not log amp measure
  utl_IPinML dig_pins;
  utl_IPinMLIter i_dig_pin;
  if (RFNHSM->UseDigitizer())
    {
      dig_pins = UTL_GetInternalPinML(RFNHSM->GetDIGPins());
      i_dig_pin = dig_pins.Begin();
    }
    
    // loop pins
    utl_IPinMLIter i_pin;
//    utl_IRFloatM1DIter i_level(st.Level, i_pin);
    for (i_pin = pins.Begin(); !i_pin.End(); i_pin++)
    {
      // get pin info
      SITE site = (*i_pin).GetSite();
	  int	instance = (*i_pin).GetInstance();
      unsigned short pin_index = (*i_pin).GetPinIndex();
      int slot = (*i_pin).GetBoardSlot();
      const char *nm = (*i_pin).GetPinName();
      logStatus("     %s: instance = %d, slot=%d", nm, instance, slot);

      // setup LO generator
      unsigned short harmonic = st.Harmonic[*(ActiveSites.Begin())][0];
      //BOB Need to figure out:  How to cache this stuff so it doesn't get done for every pin
      SYN_FREQ::RFNH_LO_DATA lo_data = SYN_FREQ::SetMsrFrequency(slot, st.LOOffset.GetScalarValue(), RFfrequency * harmonic);

      // get digitizer index or 0 if log amp
      short dig_det = -1;
      if (RFNHSM->UseDigitizer())
      {
        //BOB Not sure what To DO (for now set to 0):  dig_det = RF32_DIG_INDEX((*i_dig_pin).GetInstance());
        dig_det = 0;
        i_dig_pin++;
      }

      // calculate filter frequencies based on occupied bandwidth if applicable
      double filter_frequency = 0;
      double diplexer_frequency =0;
      double occupied_bandwidth =0;
      RF_FILTER_TYPE filter_type;
      if (!(st.OccupiedBandwidth == UTL_VOID))
      {
        // if LO offset is < occupied bandwidth / 2.0 there would be spectral foldover in the IF (can be used for IMD3 testing to compress IF bandwidth)
        occupied_bandwidth = st.OccupiedBandwidth[site][pin_index];;
        double highest_signal_frequency = fabs(st.LOOffset.GetScalarValue()) + occupied_bandwidth / 2.0;
        filter_frequency = diplexer_frequency = (highest_signal_frequency < 1.25e6 ? 1.0e6 : highest_signal_frequency);
        filter_type = (highest_signal_frequency < 1.25e6 ? RF_FILTER_BAND_PASS : RF_FILTER_LOW_PASS);
      } else
      {
        if (st.FilterFrequency == UTL_VOID) filter_frequency = 0;
        else
        {
          filter_frequency = st.FilterFrequency[site][pin_index];
          filter_type = st.FilterType;
        }
      }

      // consider level offset
      //BOB Need to verify this is correct that we add offset to programmed level.
      double offset = 0.0;

      if(UTL_RF_USER_MEASURE_SETUP_TASK == st.Task)
      {
        if (st.Scalar) offset = RFNHMeasureLevelOffset->GetCache(instance);        
        // setup rf hardware
		RFNH_RECV_GAIN path = RFNHUserMeasureSetup->Setup((RF_PORT)(instance+1), st.Mode, st.Level[site][pin_index] + offset, RFfrequency, harmonic, lo_data.lo_frequency,
														dig_det, filter_type, filter_frequency, st.Performance, st.IFPath);
        SET_CACHE_4(RFNHMeasureLevel, instance, st.Level[site][pin_index]);
        
      }
      else
      {
        // setup rf hardware
		RFNH_RECV_GAIN path = RFNHUserMeasureSetup->Setup((RF_PORT)(instance+1), st.Mode, RFfrequency, harmonic, lo_data.lo_frequency,
														dig_det, st.PathRF, st.RXDSA[site][pin_index], st.IFDSA[site][pin_index], filter_type, filter_frequency, st.Performance, st.IFPath);        

      }

      // cache data
      

      SET_CACHE_4(RFNHMeasureMode, instance, st.Mode);
      SET_CACHE_4(RFNHMeasureFrequency, instance, RFfrequency);
      SET_CACHE_4(RFNHHarmonic, instance, harmonic);
      SET_CACHE_4(RFNHLOOffset, instance, lo_data.offset);
      SET_CACHE_4(RFNHIFFrequency, instance, lo_data.if_frequency);
      SET_CACHE_4(RFNHLOFrequency, instance, lo_data.lo_frequency);
      SET_CACHE_4(RFNHFilterType, instance, filter_type);
      SET_CACHE_4(RFNHFilterFrequency, instance, filter_frequency);
      SET_CACHE_4(RFNHDiplexerFrequency, instance, diplexer_frequency);
      SET_CACHE_4(RFNHOccupiedBandwidth, instance, occupied_bandwidth);
      //BOB Need To figure out how to deal with this:  SET_CACHE_4(RFNHReceivePath,instance, path);
      SET_CACHE_4(RFNHBin, instance, RFNHDownConversion->GetCache(instance) ? 0 : RFNH_MATH::Bin(RFNHSamples->GetCache(instance), RFNHSampleRate->GetCache(instance),
                                                                                         lo_data.if_frequency, RFNHDigLOFrequency->GetCache(instance)));
    } //end for

    // cache no pin based properties
    if(UTL_RF_USER_MEASURE_SETUP_TASK == st.Task) RFNHMeasurePerformance->SetCache(st.Performance); //BOB Not sure if this is needed:
    RFNHSyncMode->SetCache(st.SyncMode);

    // save measure type
    RFNHMeasureType = RFNH_MEASURE_TYPE_SCALAR;
  } //end UTL_RF_USER_MEASURE_SETUP_TASK

  
}

/*******************************************************
 * UTL_RFNH_PR_LO_FREQUENCY::Write
 *      Sets the lo frequency
 ******************************************************/
void UTL_RFNH_PR_LO_FREQUENCY::Write(const utl_IPinML& pins, const FloatM1D& frequency)
{
	utl_IPinMLIter i_pin;
	utl_IRFloatM1DIter i_frequency(frequency, i_pin);
	for (i_pin = pins.Begin(); !i_pin.End(); i_pin++)
	{
		// get pin info
        int	 	inst = (*i_pin).GetInstance();
		unsigned slot=(*i_pin).GetBoardSlot();

		// setup generator
		SYN_FREQ::SetMsrFrequency(slot,*i_frequency);

		// cache it
		SET_CACHE_4(RFNHLOFrequency, inst < 4 ? 1 : 5, *i_frequency);
	}
}
/********************************************************
 * UTL_RFNH_PR_MEASURE_START::Write
 *********************************************************/
void UTL_RFNH_PR_MEASURE_START::Write (const utl_IPinML& pins, const int& value) 
{
  logStatus("IN: UTL_RFNH_PR_MEASURE_START::Write");
  // check measure type
  switch (RFNHMeasureType)
    {
    case RFNH_MEASURE_TYPE_SCALAR:            StartScalar(pins);       break;
    case RFNH_MEASURE_TYPE_HARMONICS:         StartScalar(pins);       break;
    default:
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Measurement type", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
      break;
    }
  
}
/*******************************************************
 * UTL_RFNH_PR_QUIET_MODE::Write
 *
 *     BOB Temporary use of this function to display RFNH status
 *     for now only supports brick 1
 *
 *******************************************************/
void UTL_RFNH_PR_QUIET_MODE::Write(const BoolS& QuietMode)
{
#ifdef BOB//See RFNH_PR_DRIVER::WriteStatus
  unsigned slot=GetNHBrickSlot(1);
  if(slot == -1)
    return;
  
  RECV_IO::DumpRecvSetup(slot);
  printf("\n");
  printf("          MSR FREQ:   %9.4f Mhz \n",RFNHMeasureFrequency->GetCache(1)/1000000);
  printf("          LO OFFSET:  %9.4f Mhz\n",RFNHLOOffset->GetCache(1)/1000000);
  printf("          LO FREQ:    %9.4f Mhz\n",RFNHLOFrequency->GetCache(1)/1000000);
  printf("          IF FREQ:    %9.4f Mhz\n",fabs(RFNHIFFrequency->GetCache(1))/1000000);
  printf("\n");
  SRC_IO::DumpSrcState(slot);

  for (int i=1; i<5; i++)
    printf("                                                                                    chan %d:    %5.2f db\n",i,RFNHRecvSrcDsa->GetCache(i - 1));

  printf("          SRC_Freq : %9.4f Mhz\n",RFNHFrequencyTone1->GetCache(1)/1000000);
  printf("          SRC_Level: %5.2f db\n",RFNHLevelTone1->GetCache(1));
  printf("\n");


  unsigned temp[2];
  double d[2];
  AWG_IO::DumpStatus();
  temp[0]=AWG_IO::GetAdc((unsigned)slot,AWG_IO::AWG_I_DAC_DC_OUT,1);
  temp[1]=AWG_IO::GetAdc((unsigned)slot,AWG_IO::AWG_Q_DAC_DC_OUT,1);
  d[0]=(double)temp[0];
  d[0]*=(2048/16384);
  d[0]=2.0499*d[0]-2.148;
  d[1]=(double)temp[1];
  d[1]*=(2048/16384);
  d[1]=2.0499*d[1]-2.148;
  printf("\nReadback from ADC\n     I_DAC=%4.2f \n     Q_DAC=%4.2f\n",d[0],d[1]);

  printf("\n");

#endif
}


#define     SYNTH_DRC_PWR_OFFSET    17.0
/******************************************
 * UTL_RFNH_PR_DUT_CLK_SETUP::Write
 ****************************************/
void UTL_RFNH_PR_DUT_CLK_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
{
  logStatus("IN: UTL_RFNH_PR_DUT_CLK_SETUP::Write");
	// debug

	// get reference to struct
  const UTL_RF_DUT_CLK_STRUCT& st =(const UTL_RF_DUT_CLK_STRUCT&) value;
  switch (st.Task)
  {
    case UTL_RF_DUT_CLK_TASK:
    {
      utl_IPinMLIter i_pin;
      utl_IRFloatM1DIter i_level(st.Level, i_pin);
      utl_IRFloatM1DIter i_freq(st.Frequency, i_pin);    
      for (i_pin = pins.Begin() ; !i_pin.End(); i_pin++)
      {
        // get pin info
        SITE site = (*i_pin).GetSite();
        int	 	inst = (*i_pin).GetInstance();
        unsigned short pin_index = (*i_pin).GetPinIndex();
        int slot = (*i_pin).GetBoardSlot();    
        logStatus("     slot=%d",slot);
  
        LjcCalfactor calf;
        calf = SRC_IO::GetLjcCalfactors(slot, *i_freq);
        double dsaValue = *i_level*calf.slope + calf.intercept;
        if (0.0 > dsaValue) dsaValue = 0.0;   // if the calculated DSA attenuation value after applying calfactors is <0 then force the atten value to 0
        SYN_IO::SetDDSFreq(slot,SYN_IO::DUT_REF_DDS, *i_freq );
        SYN_IO::SetDutDsa(slot, (unsigned) round(dsaValue * 4.0)); 
      }//for
    }//case
    break; 
    case UTL_RF_DUT_CLK_OFF_TASK:
    {
      // turn LJC off

      utl_IPinMLIter i_pin;
      utl_IRFloatM1DIter i_level(st.Level, i_pin);
      utl_IRFloatM1DIter i_freq(st.Frequency, i_pin);    
      for (i_pin = pins.Begin() ; !i_pin.End(); i_pin++)
      {
        int slot = (*i_pin).GetBoardSlot();  
        SYN_FREQ::DisableLjcOutput(slot);
      } //for
    }// case
    break;
    case UTL_RF_DUT_CLK_ON_TASK:
    {
      // turn LJC off

      utl_IPinMLIter i_pin;
      utl_IRFloatM1DIter i_level(st.Level, i_pin);
      utl_IRFloatM1DIter i_freq(st.Frequency, i_pin);    
      for (i_pin = pins.Begin() ; !i_pin.End(); i_pin++)
      {
        int slot = (*i_pin).GetBoardSlot();    
        SYN_FREQ::EnableLjcOutput(slot);
      } //for
    }// case
    break;

  } //switch

}

/*******************************************************
 * UTL_RFNH_PR_INVALID_MEASURE_VALUE::Write
 *******************************************************/
void UTL_RFNH_PR_INVALID_MEASURE_VALUE::Write (const utl_IPinML& pins, const FloatM1D& values)
{
  if(isLogOn())
    logStatus("UTL_RFNH_PR_INVALID_MEASURE_VALUE::Write()");

    UTL_RF_SETUP_PIN*  p_pin;
    PinML              digPins;
    
    p_pin       = RFNHSM->FirstPin();
    digPins     = p_pin->GetDIGPins();

	RFNHInvalidMeasureValue->SetCache(pins, values);
    RFNHDSPPM->WriteProperty(UTL_DSP_PR_INVALID_MEASURE_VALUE, digPins, values);
}

/*******************************************************
 * UTL_RFNH_PR_SELECT_MEASURE::Write
 *******************************************************/
void UTL_RFNH_PR_SELECT_MEASURE::Write (const StringS& value)
{
  if(isLogOn())
    logStatus("UTL_RFNH_PR_SELECT_MEASURE::Write()");

  // get measure waveform
  StringS c=this->GetCache();
  UTL_DSP_WAVEFORM* waveform = dynamic_cast<UTL_DSP_WAVEFORM*>(RFNHWM->FindWaveform(this->GetCache()));
  if(waveform ==NULL){
    if(isLogOn())
      logStatus("       WAVEFORM is NULL\n");
    return;
  }

  PinML dig_pins=waveform->GetPins();
 
  // do a selct for measure
  if (waveform && (dig_pins.GetNumPins()))
  {
    RFNHWM->Select(waveform, dig_pins);
  }

}


/*******************************************************
 *UTL_RFNH_PR_DRIVER::WriteStatus
 *
 *     BOB Temporary use of this function to display RFNH status
 *     for now only supports brick 1
 *
 *******************************************************/
void UTL_RFNH_PR_DRIVER::WriteStatus(void){
  unsigned slot=GetNHBrickSlot(1);
  if(slot == -1)
    return;
  
  RECV_IO::DumpRecvSetup(slot);
  printf("\n");
  printf("          MSR FREQ:   %9.4f Mhz \n",RFNHMeasureFrequency->GetCache(1)/1000000);
  printf("          LO OFFSET:  %9.4f Mhz\n",RFNHLOOffset->GetCache(1)/1000000);
  printf("          LO FREQ:    %9.4f Mhz\n",RFNHLOFrequency->GetCache(1)/1000000);
  printf("          IF FREQ:    %9.4f Mhz\n",fabs(RFNHIFFrequency->GetCache(1))/1000000);
  printf("\n");
  SRC_IO::DumpSrcState(slot);
  
  for (int i=1; i<5; i++)
    printf("                                                                                    chan %d:    %5.2f db\n",i,RFNHRecvSrcDsa->GetCache(i - 1));
  
  printf("          SRC_Freq : %9.4f Mhz\n",RFNHFrequencyTone1->GetCache(1)/1000000);
  printf("          SRC_Level: %5.2f db\n",RFNHLevelTone1->GetCache(1));
}

/*******************************************************
 *UTL_RFNH_PR_DRIVER::WriteHelp
 *
 *     BOB Temporary use of this function to display RFNH status
 *     for now only supports brick 1
 *
 *******************************************************/
void UTL_RFNH_PR_DRIVER::WriteHelp(void){

  std::cout<<"RFNH: Valid commands are:"<<std::endl;
  std::cout<<"    HELP              :  displays this message"<<std::endl;
  std::cout<<"                      :* indicates default driver state"<<std::endl;
  std::cout<<"    LOG_ON            :* Enables All Log files "<<std::endl;
  std::cout<<"    LOG_OFF           :  Disables All Log files"<<std::endl<<std::endl;
  std::cout<<"    IO_LOG_ON         :  Enables IO Log files "<<std::endl;
  std::cout<<"    IO_LOG_OFF        :* Disables IO Log files"<<std::endl<<std::endl;
  std::cout<<"    DATAVIEWER_ON     :  Enables printf messages to dataviewer"<<std::endl;
  std::cout<<"    DATAVIEWER_OFF    :* Disables printf messages to dataviewer (DEFAULT)"<<std::endl<<std::endl;
  std::cout<<"    DUMP_STATUS       :  Dump Digitizer status to dataviewer"<<std::endl;
  std::cout<<"    IO_DELAY_ON       :  Enables delay after each IO Read/Write "<<std::endl;
  std::cout<<"    IO_DELAY_OFF      :  DISABLES delay after each IO Read/Write "<<std::endl;
  std::cout<<"    IO_DELAY_1USEC    :  Sets IO Delay value "<<std::endl;
  std::cout<<"    IO_DELAY_10USEC   :  Sets IO Delay value "<<std::endl;
  std::cout<<"    IO_DELAY_100USEC  :  Sets IO Delay value "<<std::endl;
  std::cout<<"    SYN_DEBUG_ON      :  Enable Synth Printf msgs to dataviewer "<<std::endl;
  std::cout<<"    SYN_DEBUG_OFF     :  Disable Synth Printf msgs"<<std::endl;
  std::cout<<"    SRC_DEBUG_ON      :  Enable SourcePrintf msgs to dataviewer "<<std::endl;
  std::cout<<"    SRC_DEBUG_OFF     :  Disable Source Printf msgs"<<std::endl;
  std::cout<<"    SRC_DELAY_ON      :  Enable IO delay on SRC writes"<<std::endl;
  std::cout<<"    RECV_DELAY_ON     :  Enable IO delay on RECV writes"<<std::endl;
  std::cout<<"    SYN_DELAY_ON      :  Enable IO delay on SYN writes"<<std::endl;
  std::cout<<"    AWG_DEBUG_ON      :  Enable AWG Printf msgs"<<std::endl;
  std::cout<<"    AWG_DEBUG_OFF     :  Disable AWG Printf msgs"<<std::endl;
  std::cout<<"    DIG_DEBUG_ON      :  Enable DIG Printf msgs"<<std::endl;
  std::cout<<"    DIG_DEBUG_OFF     :  Disable DIG Printf msgs"<<std::endl;
  std::cout<<"    DUMP_SETUP        :  Print Setup State"<<std::endl;
  std::cout<<"    CAL_LOG_ON        :  Enable Print Calls to get Calfactors"<<std::endl;
  std::cout<<"    CAL_LOG_OFF       :  Disable Print Calls to get Calfactors"<<std::endl;
  std::cout<<std::endl;
}


void UTL_RFNH_PR_DRIVER::Write(const UTL_GENERIC_STRUCT& value) {
  const UTL_DSP_DRIVER_STRUCT& st = (const UTL_DSP_DRIVER_STRUCT&) value;
  if(st.Task == UTL_DSP_DRIVER_EX_COMMAND){
    std::cout<<std::endl<<"RFNH: GOT DRIVER COMMAND: "<<st.Command<<std::endl;
    if(st.Command == "HELP")
      WriteHelp();
    else if(st.Command == "LOG_ON")
      turnLogOn();
    else if(st.Command == "LOG_OFF")
      turnLogOff();
    else if(st.Command == "IO_LOG_ON")
      turnIOLogOn();
    else if(st.Command == "IO_LOG_OFF")
      turnIOLogOff();
    else if(st.Command == "DATAVIEWER_ON")
      turnDataviewerOn();
    else if(st.Command == "DATAVIEWER_OFF")
      turnDataviewerOff();
    else if(st.Command == "DUMP_STATUS")
      WriteStatus();
    else if(st.Command == "IO_DELAY_ON")
      NHIODelay(true);
    else if(st.Command == "IO_DELAY_OFF"){
      NHIODelay(false);
      SRC_IO::EnableDelay(false);
      RECV_IO::EnableDelay(false);
      SYN_IO::EnableDelay(false);
    }else if(st.Command == "IO_DELAY_1USEC")
      NHIODelayTime(1);
    else if(st.Command == "IO_DELAY_10USEC")
      NHIODelayTime(10);
    else if(st.Command == "IO_DELAY_100USEC")
      NHIODelayTime(100);
    else if(st.Command == "SYN_LOG_ON")
      SYN_IO::EnableLog(true);
    else if(st.Command == "SYN_LOG_OFF")
      SYN_IO::EnableLog(false);
    else if(st.Command == "SRC_DEBUG_ON")
      SRC_IO::EnableLog(true);
    else if(st.Command == "SRC_DEBUG_OFF")
      SRC_IO::EnableLog(false);
    else if(st.Command == "SRC_DELAY_ON")
      SRC_IO::EnableDelay(true);
    else if(st.Command == "RECV_DELAY_ON")
      RECV_IO::EnableDelay(true);
    else if(st.Command == "SYN_DELAY_ON")
      SYN_IO::EnableDelay(true);
    else if(st.Command == "AWG_DEBUG_ON")
      AWG_IO::EnableLog(true);
    else if(st.Command == "AWG_DEBUG_OFF")
      AWG_IO::EnableLog(false);
    else if(st.Command == "DIG_DEBUG_ON")
      DIG_IO::EnableLog(true);
    else if(st.Command == "DIG_DEBUG_OFF")
      DIG_IO::EnableLog(false);
    else if(st.Command == "DUMP_SETUP")
      RFNHSM->Dump();
    else if(st.Command == "CAL_LOG_ON"){
      RECV_IO::EnableLogCalData(true);
      SRC_IO::EnableLogCalData(true);
    }else if(st.Command == "CAL_LOG_OFF"){
      RECV_IO::EnableLogCalData(false);
      SRC_IO::EnableLogCalData(false);
    }else if(st.Command == "DUMP_GDT"){
      FloatS dsa;
      StringS text;
      unsigned slot=GetNHBrickSlot(1);
      unsigned instance=0;
      printf("DSA1=%f\n",RFNHSrcDsa1->GetCache(instance));
      printf("DSA2=%f\n",RFNHSrcDsa2->GetCache(instance));
      printf("DSA3_1=%f\n",RFNHRecvSrcDsa->GetCache(instance ));
      printf("DSA3_2=%f\n",RFNHRecvSrcDsa->GetCache(instance + 1));
      printf("DSA3_3=%f\n",RFNHRecvSrcDsa->GetCache(instance + 2));
      printf("DSA3_4=%f\n",RFNHRecvSrcDsa->GetCache(instance + 3));
      printf("Gain1=%s\n",(const char *)SRC_IO::GetSrcPath(slot,1));
      printf("Gain2=%s\n",(const char *)SRC_IO::GetSrcPath(slot,1));
      printf("LP Filter=%s\n",(const char *)SRC_IO::GetSrcFilterMux(slot));
      printf("BB I Filter=%s\n",(const char *)SRC_IO::GetSrcBB_I_Filter(slot));
      printf("BB Q Filter=%s\n",(const char *)SRC_IO::GetSrcBB_Q_Filter(slot));

      FloatS temp=RFNHFrequencyTone1->GetCache(instance);
      printf("Source Freq =");temp.Print();
      temp=RFNHMeasureLevel->GetCache(instance);
      printf("Source Level =");temp.Print();
      temp=RFNHMeasureLevelOffset->GetCache(instance);
      printf("Source Level Offset=");temp.Print();
    }
  }
}
/*******************************************************
 * UTL_RFNH_PR_TERMINATION::Write
 *********************************************************/
void UTL_RFNH_PR_TERMINATION::Write (const utl_IPinML& pins, const int& value) 
{
  // loop pins
  utl_IPinMLIter i_pin;
  for (i_pin = pins.Begin(); !i_pin.End(); i_pin++)
  {
    unsigned slot=(*i_pin).GetBoardSlot();
    unsigned channel = (*i_pin).GetBoardChannel();

    RECV_IO::SetTermination(slot, channel);
    //SRC_IO::SetTermination(slot, channel);
  }


}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFNH_TO_DSP_PR_GAIN_OFFSET::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFNH_PR_TO_DSP_GAIN_OFFSET::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
{
  // get reference to struct
  const UTL_RF_TO_DSP_GAIN_OFFSET_STRUCT& st = (const UTL_RF_TO_DSP_GAIN_OFFSET_STRUCT&) value;

  if(st.Type == UTL_VOID) // call from the Common Mode offset
  {
    UTL_ReportError (UTL_ERR_GENERIC_WARNING, "SetAWGCommonModeOffset not supported in Nighthawk", UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);   
  }
  else
    UTL_ReportError (UTL_ERR_GENERIC_WARNING, "SetAWGGain not supported in Nighthawk", UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);

}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFNH_PR_READ_CALFACTORS::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFNH_PR_READ_CALFACTORS::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
	// get reference to struct
	const UTL_RF_READ_CALFACTOR_STRUCT& st = (const UTL_RF_READ_CALFACTOR_STRUCT&) value;    

	// save frequency
	m_frequencies = st.Frequencies;
	m_bandwidths = st.Bandwidths;
}
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFNH_PR_IF_OUTPUT_SETUP::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFNH_PR_IF_OUTPUT_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
	// get reference to struct
	const UTL_RF_CONNECT_IF_OUTPUT_STRUCT& st = (const UTL_RF_CONNECT_IF_OUTPUT_STRUCT&) value;    

	utl_IPinMLIter i_pin;
	for (i_pin = pins.Begin(); !i_pin.End(); i_pin++)
	{
		// get channel #
		unsigned channel  = (*i_pin).GetBoardChannel();
		unsigned instance = (*i_pin).GetInstance();
		unsigned brickNum = PORT_TO_BRICK(instance+1);

		// GetNHBrickSlot() will return -1 if the brick is not present in the system
		int slot=GetNHBrickSlot(brickNum);
        //printf("UTL_RFNH_PR_IF_OUTPUT_SETUP: channel %d, instance %d, brickNum %d, slot %d\n", channel, instance, brickNum, slot);
        
		if (slot > 0)
		{  
			if (UTL_RF_CONNECT_TASK == st.Task && (st.Output == RF_IF_EXTERNAL || st.Output == RF_IF_TO_ANALOG_MONITOR))
			{
                //printf(" Connecting slot %d, channel %d\n", slot, channel);
				DIG_CONNECT::ConnectIFOutput(slot, channel);
				RFNHIFOutput->SetCache(instance, CONNECT_ON);
			}   
			else 
			{
                //printf(" Disonnecting slot %d, channel %d\n", slot, channel);
				DIG_CONNECT::DisconnectIFOutput(slot, channel);
				RFNHIFOutput->SetCache(instance, CONNECT_OFF);
			}
		}
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFNH_PR_PHASE_NOISE_OPTIMIZATION::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFNH_PR_PHASE_NOISE_OPTIMIZATION::Write (const utl_IPinML& pins, const RFPhaseNoiseOptimizationModeM1D& mode)
{
	//Set the synth with the desired mode
	utl_IPinMLIter i_pin;
	utl_IREnumM1DIter i_mode(mode, i_pin);
	for (i_pin = pins.Begin(); !i_pin.End(); i_pin++)
	{
		RF_PORT port = (RF_PORT)(*i_pin).GetInstance();
		unsigned brick= port<5 ? 0 : 1;
		SYN_IO::EnablePhaseNoiseWideOffset(brick, RF_PHASE_NOISE_BEST_WIDE_OFFSET == *i_mode);
	}
	RFNHPhaseNoiseOpt->SetCache(pins, mode);
}


