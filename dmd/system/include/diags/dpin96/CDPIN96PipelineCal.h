#pragma once
// file: CDPIN96PipelineCal.h

#ifndef __CDPIN96PipelineCal_h__
#define __CDPIN96PipelineCal_h__



#include <sstream>                      // ostream
#include <iosfwd>                       // stream classes
#include <iostream>                     // stream classes
#include <string>
#include <iomanip>                      // stream manipulators
#include <time.h>
#include <fstream>                      // ofstream, ifsream
#include <vector>
#include "CDCCalCommon.h"
#include "CDCCalUtil.h"

class CSCDPIN96CardImp;


class CSCDPIN96PipelineCal
{
public:

    CSCDPIN96PipelineCal(TDpinCard * dpin, CTaskBase *task, unsigned int slot);
     // constructor implementation (executable code) has been moved
     // to the .cpp file.    BJW, 2005-AUG-25

   virtual  ~CSCDPIN96PipelineCal();


    bool  RunCal(bool f_disp);
    bool  RunVerify(bool f_disp);
    bool  calibrate(bool f_disp);
    int  store(bool pass);
   //##ModelId=407C8D6702B8
    int  load(void);
#if 0
   //##ModelId=407C8D6702CC
    int  dump(void);
#endif
    void log_hardware(int TestId);
private:
#if 0
   //##ModelId=407C8D6702D6
    void rt_cal_10_2p5_init(csc_rt::UINT omni);
#endif
   //##ModelId=407C8D6702EA
    void pat_2p5(csc_rt::UINT omni);
    bool  cal_2p5(csc_rt::UINT omni, bool f_disp);
   //##ModelId=407C8D67016E
    TDpinCard * m_dpin;
   //##ModelId=407C8D670183
    CSCKalosRT * rt;
   //##ModelId=407D72A200F3
    CSCSDPIN96Nvm * nvm;
   //##ModelId=407C8D670240
    int chans;
   //##ModelId=407C8D67024A
    csc_rt::UINT vp[N_DPIN96_OMNI*(N_OMNI_CHNL+N_OMNI_UTCHNL) + 1] ;
   //##ModelId=41FAB6080048
    T_CLK10_CLK2P5 cal[N_DPIN96_OMNI*(N_OMNI_CHNL+N_OMNI_UTCHNL)];
    csc_rt::UINT m_data[N_DPIN96_OMNI*(N_OMNI_CHNL+N_OMNI_UTCHNL)][62];

    CTaskBase     *m_DCInterface;
    CSCDCCalUtil  *m_calUtil;
    unsigned int   m_slot;
    bool data_log(int testID, int chan, int value, const char * comment);
    int eye_opening_width(int cval, int chan, std::string &v);
    csc::UINT chan2Omni (int chan);

};

#endif
