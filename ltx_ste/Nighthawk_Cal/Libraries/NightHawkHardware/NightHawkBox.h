#ifndef NIGHTHAWK_BOX_H
#define NIGHTHAWK_BOX_H

#include "UnisonDiag.h"
#include "AWG.h"
#include "SRC.h"
#include "FEM.h"
#include "SYNTH.h"
#include "DIG.h"
#include "NomRxGain.h"
#include "DetectorCalfactor.h"

#include <vector>
#include <map>
#include <algorithm>

#define RFNH_PORTS 4



class RfNh
{
public:
    RfNh();
    ~RfNh();
    void Initialize();

    void SetSource(NhPort port, double CarrierFreq, float dsa1, float dsa2, float dsa3,GainPath path );
  
    double SetSourceLevel(std::vector<unsigned> ports, double frequency, std::vector<double> levels);

  
     
    void SetupReceiver(NhPort port, double CarrierFreq, double IfFreq, GainPath path, double rxdsa, double ifdsa, bool iffilter=true);
    
    //Returns a nominal calfactor for the selected path
    float SetupReceiver(NhPort port, double CarrierFreq, double IfFreq, double expectedLevelDbm, bool iffilter = true,   bool returnCalibrated = false);
    
    void  LoadCalfactors();

    NhAwg AWG;
    NhSrc SRC;
    NhMsr FEM;
    NhSynth SYNTH;
    NhDig  DIG;

//80-110
//300-440
//470-920
//1.2-1.6
//2.1-2.5
//4.2-6

    //unsigned long  MakeRxKey(GainPath path, double rxdsavalue);
   // unsigned long  MakeIfKey(  double ifdsavalue);
   // unsigned long  MakeRangeKey( GainPath path,double dsa1value, double dsa2value); //This is for the source
 
    //void SetSourceOld(NhPort port, double CarrierFreq, float dsa1, float dsa2, float dsa3,GainPath path );


    private:
        
        double rxDsaCache;
        double ifDsaCache;
        
       
        std::vector<ReceiveCalTable> rxcaltable;
        std::vector<bool>useNominalRxCalfactors;
        
        
        unsigned long MakeKey(GainPath path, double  dsavalue, bool ifcalfactor);


        SourceCaltable srccaltable;
        
        
        bool srcCalfactorsLoaded;
        
        NightHawkCalTable caltable;
        
        //Cache
        double srcFreqCache;
        
        GainPath srcGainPathCache;
        double dsa1Cache, dsa2Cache, dsa3Cache;


};
extern RfNh RFNH;


#endif
