#include "MeasurementSupport.h"
#include "Unison.h"
#include "UTL_ModDemodModulatedWaveformInfo.h"
#include "UTL_ModDemodChannelizer.h"
#include "UTL_ModDemodPlotter.h"


namespace UTL{
namespace APPS{
 

namespace RfSupportUtility{
        
        
        
        //This function will extract the IQ data from a RF waveform and resample that data to the specified
        //sample rate. It also adds a level of noise and distortion to simulate a real-world signal. 
        void CreateSimData(const StringS &waveformName, const double sampleRate, const double desiredPeriod, FloatM1D &simData, FloatM &simPower)
        {
        
            if(SYS.TesterSimulated())
            {
                
             
                RfModulation::RfWaveformInfo simWave(waveformName);
                FloatM1D iarray = simWave.GetIArray();
                FloatM1D qarray = simWave.GetQArray();
                FloatM1D cplxM;
                MD_MATH.InterleaveComplex(iarray, qarray, cplxM);
 
                
                double waveSampleRate = simWave.GetSampleRate();
                
                Channelizer myChan(waveSampleRate, true, 0.0);
                
                double outputBandwidth = sampleRate;
                if(sampleRate>waveSampleRate)
                    outputBandwidth = waveSampleRate;
                
                myChan.AddChannel(0.0, outputBandwidth, sampleRate);

                myChan.Channelize(cplxM);
                
                myChan.RetrieveTimeDomain(0, simData);
                simData/=cplxM.GetSize();
              
                MD_MATH.DeInterleaveComplex(simData, iarray, qarray);
                MD_MATH.NoiseImpairment(40.0, iarray, qarray);
                MD_MATH.InterleaveComplex(iarray, qarray, simData);
                
                FloatM1D f2(simData.GetSize());
                FloatM1D f3(simData.GetSize());
                VP.ComplexMultiply(simData, 1, simData, 1, f2, 1, simData.GetSize()/2);
                VP.ComplexMultiply(f2, 1, simData, 1, f3, 1, simData.GetSize()/2);
 
                simData+=0.1*f2;
                simData+=0.3*f3;
 
               
                double period = (double)(simData.GetSize()/2)/sampleRate;
                if(desiredPeriod<period)
                {
 
                    simData.Resize(ceil(desiredPeriod*sampleRate)*2);
                }
                if(desiredPeriod>period)
                {
                    MD_MATH.AppendCopy(simData, ceil(desiredPeriod/period)-1);
                    simData.Resize(ceil(desiredPeriod*sampleRate)*2);
                }
 
                
                RfEnvelope envelope;
                envelope.CreateFromCplxTime(simData, sampleRate);
                simPower = envelope.GetAveragePower(); //TODO putdata start and stop gate here for accurate simpower
             

            }
        
        
        
        
        }

        //This function will create a tone with the specified period and 
        //sample rate. It also adds a level of noise and distortion to simulate a real-world signal. 
        // This can be used in case the measurement is used without a waveform setup
        void CreateSimData(const double sampleRate, const double desiredPeriod, FloatM1D &simData, FloatM &simPower)
        {
            UnsignedS samples = MATH.Round(sampleRate * desiredPeriod);
            
            if(!SYS.TesterSimulated())
            {
                if(simData.GetSize() != samples)
                    simData.Resize(samples);
                    
                return;
            }

            
            FloatM1D iarray(samples, 1);
            FloatM1D qarray(samples, 0);
            
            MD_MATH.NoiseImpairment(40.0, iarray, qarray);
            MD_MATH.InterleaveComplex(iarray, qarray, simData);
            
            FloatM1D f2(simData.GetSize());
            FloatM1D f3(simData.GetSize());
            VP.ComplexMultiply(simData, 1, simData, 1, f2, 1, simData.GetSize()/2);
            VP.ComplexMultiply(f2, 1, simData, 1, f3, 1, simData.GetSize()/2);

            simData+=0.1*f2;
            simData+=0.3*f3;

            double period = sampleRate * samples;
            if(desiredPeriod<period)
            {

                simData.Resize(ceil(desiredPeriod*sampleRate)*2);
            }
            if(desiredPeriod>period)
            {
                MD_MATH.AppendCopy(simData, ceil(desiredPeriod/period)-1);
                simData.Resize(ceil(desiredPeriod*sampleRate)*2);
            }

            
            RfEnvelope envelope;
            envelope.CreateFromCplxTime(simData, sampleRate);
            simPower = envelope.GetAveragePower(); //TODO putdata start and stop gate here for accurate simpower
        }
        
        StringS BoolToYesNo(BoolS val)
        {
            if(val)
                return("Yes");
            return("No");
        
        }
        StringS CalModeToString(RF_DATA_MODE calMode)
        {
             if(calMode==RF_DATA_RAW)
                 return("Uncalibrated");
             return("Calibrated");
        
        }
        StringS PackMultisiteFloatIntoString(const FloatM &val)
        {
            StringS strVal("");
            for(SiteIter iter=ActiveSites.Begin();!iter.End();++iter)
            {
 
                strVal+="S"+CONV.IntToString((*iter))+":"+CONV.FloatToString(val[*iter]);
                strVal+=",";

            }
           
            if(strVal.Length())strVal.Erase(strVal.Length()-1, 1);//remove the last comma
        
            return(strVal);
        }
        
        
 
        HtmlTable3Column::HtmlTable3Column(StringS workspaceName, StringS subWindowName, StringS title, StringS col1Name, StringS col2Name, StringS col3Name)
        {
        
   
                m_workspaceName = workspaceName;
                m_subWindowName = subWindowName;
 
                m_htmlText = "<html><body>";
                m_htmlText+="<h2>"+title+"</h2>";
                m_htmlText+="<table border=\"2\" cellspacing=\"2\" cellpadding=\"2\" ""align=\"right\"><tr><th>"+col1Name+"</th><th>"+col2Name+"</th><th>"+col3Name+"</th></tr>";
 
        }
        HtmlTable3Column::~HtmlTable3Column()
        {
            

        }
                    
        void HtmlTable3Column::AddRow(StringS col1Val, StringS col2Val, StringS col3Val)
        {
            if(col1Val == UTL_VOID ) col1Val ="";
            if(col2Val == UTL_VOID ) col2Val ="";
            if(col3Val == UTL_VOID ) col3Val ="";

        
        
            m_htmlText+="<tr><td>"+col1Val+"</td><td>"+col2Val+"</td><td>"+col3Val+"</td></tr>";
 
        }
        void HtmlTable3Column::Display()
        {
        
             m_htmlText+="</table>";  
             m_htmlText += "</body></html>";       
 
            VSAPlotter::PLOT.BasicHTML(m_workspaceName, m_subWindowName, m_htmlText);
        }
            
   
        
        
        
        
        
        
        
} //namespace RfSupportUtility




}//namespace APPS
}//namespace UTL
