
#ifndef DESKEW_WAVEFORM
#define DESKEW_WAVEFORM

#include <Unison.h>



/////////////////////////////////////////////////////////////
class   DeskewWave {
public:

    //---------------------------------------------------------------------------------
     DeskewWave();
    ~DeskewWave();


    //---------------------------------------------------------------------------------
    // read cal file once
    int     ReadCalFile             (StringS calFileName);
    int     PrintCalData            ();                 // optionaly print cal file contents

    // select what cal factors to uses    
    int     SelectDeskewCalfactor   (PinM SRC, BoolS useSplitMode, FloatS rfFreq, FloatS waveformFS, FloatS awgFilterFreq);

    // apply cal factors to awg waveforms  
    void    ApplyDeskew             (PinM SRC, FloatS1D &IaryRef, FloatS1D &QaryRef, FloatM1D   &IaryMS, FloatM1D   &QaryMS, BoolS  DebugPrint=false );
    void    ApplyDeskew             (PinM SRC, BoolS useSplitMode, FloatS rfFreq, FloatS waveformFS, FloatS awgFilterFreq, FloatS1D &IaryRef, FloatS1D &QaryRef, FloatM1D   &IaryMS, FloatM1D   &QaryMS, BoolS  DebugPrint=false );

    // read back the current cal factors 
    int     GetDeskewCalfactor      (FloatS &waveformFS, FloatM &timeSkewPs ,FloatM &phaseSkewDeg, FloatM &ampDb );

    // force cal factor values
    int     SetDeskewCalfactor      (FloatS  waveformFS, FloatM  timeSkewPs ,FloatM  phaseSkewDeg, FloatM  ampDb );
    int     SetDeskewCalfactors     (PinM SRC, FloatS1D    &deskewCalfactorA );
    //---------------------------------------------------------------------------------


    int     ReadCsvFile             (StringS calFileName);

private:
    BoolS       m_calFileLoaded;
    FloatS      m_calFreqStep; 

    BoolS       m_useSplitMode;
    FloatS      m_FS;
    FloatM      m_timeSkewPs;
    FloatM      m_phaseSkewDeg;
    FloatM      m_ampDb;
    

};  // needs ";" at end of class

extern DeskewWave DESKEW_WAVE;  // create global SEARCHM

#endif // DESKEW_WAVEFORM
