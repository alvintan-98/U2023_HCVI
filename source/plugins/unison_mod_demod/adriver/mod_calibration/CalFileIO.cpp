#include "CalFileIO.h"
#include "UTL_ModDemod.h"

#include "UTLRFSetupManager.h"


#include <map>
#include <limits>

namespace UTL {
    namespace APPS {

CalFileIO::CalFileIO( const PinM &srcPort,
                        const StringS &wfmName, 
                        const BoolS &splitMode , 
                        const FloatS &rfFreq ,  
                        const FloatS &srcFiltFreq, 
                        const CalOptions &opts)
{
    int intRfFreq = int (rfFreq * 1.0e-6 );
    int intFilt = int ( srcFiltFreq * 1.0e-6 );
    
    m_splitMode = splitMode;
    
    m_pathName = "/ltx/testers/" 
                    + SYS.GetTesterName() 
                    + "/calfiles/WaveCorrection/" 
                    + SYS.GetProgramFileName();
                    
    UnsignedM genNums = GetGenNumsInternal(srcPort, splitMode, opts);
                        
    for(SiteIter it = ActiveSites.Begin(); !it.End(); ++it){
    
        unsigned genNumber = genNums[*it];
        if(m_genMap.count(genNumber) == 0){
            m_genMap.insert({genNumber, *it});
        }
        else {
            Sites sitesAssignedToGen  = m_genMap[genNumber];
            m_genMap[genNumber] = sitesAssignedToGen + *it;
        }
        
        m_waveFileName[*it] = m_pathName 
                            + "/IqCorr_" 
                            + wfmName 
                            + "_" + CONV.IntToString ( intRfFreq ) 
                            + "_" + CONV.IntToString ( intFilt ) 
                            + "_" + CONV.UnsignedToString ( genNums [ *it ] ) 
                            + "_" + CONV.UnsignedToString (splitMode) ;
    }
}

CalFileIO::~CalFileIO()
{
}


bool CalFileIO::DoesFileExist()
{
    BoolM doAllFilesExist(false);
    
    for(SiteIter si = ActiveSites.Begin(); !si.End(); ++si){
    
        if( IO.Exist(m_waveFileName[*si])){
            doAllFilesExist[*si] = true;
        }
    }
    
    if(doAllFilesExist.AllNotEqual(false))
        return true;
    else
        return false;
}

void CalFileIO::ReadFile(FloatM1D &iArray, FloatM1D &qArray)
{
    if ( (IO.Exist ( m_pathName )) == false );
    {
        SYS.Command( "mkdir -p " + m_pathName );
        SYS.Command ( "chmod 777 --silent " + m_pathName );
    }
                 
    for ( SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
    { 

        std::cout << "IQ Correction Factors read from:" << std::endl;
        std::cout << m_waveFileName[*si] << std::endl;
        
        FloatS1D waveData, iArrayS, qArrayS;
        VSA.Math.GetFloatArray(m_waveFileName[*si], waveData);
        VSA.Math.DeInterleaveComplex(waveData, iArrayS, qArrayS);
        
        //error array is what is saved, so now error is added to the original wave
        iArray[*si] = iArray[*si] - iArrayS;
        qArray[*si] = qArray[*si] - qArrayS;
            
    } 
}

void CalFileIO::WriteFile(FloatM1D &iArray, FloatM1D &qArray, FloatM &error)
{
    if ( !IO.Exist ( m_pathName ) );
    {
        SYS.Command( "mkdir -p " + m_pathName );
        SYS.Command ( "chmod 777 --silent " + m_pathName );
    }
    
    //assuming we only have one brick
    if(m_splitMode)
    {   
        Sites savedSites = ActiveSites;
        
        for(auto &generator : m_genMap){
            RunTime.SetActiveSites(generator.second);
            
            FloatS smallestError = std::numeric_limits<double>::max();
            SiteIter bestSite;
            for ( SiteIter si = ActiveSites.Begin(); !si.End(); ++si){
                if(error[*si] < smallestError){
                    smallestError = error[*si];
                    bestSite = si;
                }
            }
            
            for ( SiteIter si = ActiveSites.Begin(); !si.End(); ++si){
                iArray[*si] = iArray[*bestSite];
                qArray[*si] = qArray[*bestSite];
            }
        }
        RunTime.SetActiveSites(savedSites);
            
    }

    std::set<StringS> fileNames;
    for ( SiteIter si = ActiveSites.Begin(); !si.End(); ++si){
        fileNames.insert(m_waveFileName[*si]);
    }
    
    FloatM1D complexData;
    VSA.Math.InterleaveComplex(iArray, qArray, complexData);
    for ( SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
    {
        if(fileNames.find(m_waveFileName[*si]) != fileNames.end()) {
            VSA.Math.WriteFloatArray(m_waveFileName[*si], complexData[*si]);
            fileNames.erase(m_waveFileName[*si]);
        }
    }

}


UnsignedM GetGenNumsInternal (const PinM  &srcPort , const BoolS &splitMode, const CalOptions &opts )
{
   if(opts.diag == false){
       if(splitMode)
            RF.DefineSetup("FindGens", srcPort, RF_SOURCE_MOD,  RF_GEN_SPLIT);
       else
            RF.DefineSetup("FindGens", srcPort, RF_SOURCE_MOD,  RF_GEN_PER_PORT);
        
       RF.ResolveSetup("FindGens");
       RF.SelectSetup("FindGens");
   }
   else {
        RF.SelectSetup(opts.setupName);
   }
   
   UTL_RF_SETUP_MANAGER*  setups = UTL_RF_SETUP_MANAGER::GetRFSetupManager();
   IntM channelNum = srcPort.GetResourceInstance();
   
   UnsignedM gens;
   for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
   {
        int chanNum = channelNum[*si];
        RF_PORT port = static_cast<RF_PORT>(chanNum);
        int genNum = setups->GetGenerator(port, RF_TONE_1);
        gens[*si] = genNum;
   }
   if(opts.diag == false)
        RF.DeleteSetup("FindGens");
   
   return gens;
}



};

};
