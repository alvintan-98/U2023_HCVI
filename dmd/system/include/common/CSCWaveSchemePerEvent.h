#ifndef _CSC_WAVE_SCHEME_PER_EVENT_
#define _CSC_WAVE_SCHEME_PER_EVENT_

#include <iostream>
#include "CSCBasicTypes.h"
#include "CSCWaveScheme.h"
#include <string>

// this class is per event information

class CSCWaveSchemePerEvent{
 public:

  CSCWaveSchemePerEvent();
  CSCWaveSchemePerEvent( CSCWaveSchemePerEvent &src);
  ~CSCWaveSchemePerEvent();

  CSCWaveSchemePerEvent & operator = (CSCWaveSchemePerEvent & src );

  csc::keEvent getEvent();

  void setForce( csc::UINT08 bitData );
  csc::UINT08 getForce();
  void setInhibit( csc::UINT08 bitData );
  csc::UINT08 getInhibit();
  void setCompare( csc::UINT08 bitData  );
  csc::UINT08 getCompare();

  csc::UINT08 getCmpWindow();

  void setMask( csc::UINT08 bitData );
  csc::UINT08 getMask();

  void setTrans( csc::UINT08 bitData );
  csc::UINT08 getTrans();
  void setTsetTime( csc::UINT32 tsetTime );

  csc::UINT32 getTsetTime();

  void setTG_Edge( csc::UINT32 edge);

  bool setZero();

  friend std::ostream& operator << (std::ostream&os, CSCWaveSchemePerEvent &obj);
 private:

  csc::UINT08  *m_pData;   // bit 0:1 Force
                           // bit 2:3 Inhibit
                           // bit 4:5 Compare (hi/lo/z/valid)
                           // bit 6:7 Window (open/close)
                           // bit 8:9 Mask   (on/off)
                           // bit 10:11       Trans_L(0,0), Trans_M(0,1 ),
                           //                 Trans_Unkown(1,0), Trans_H(1,1)
                           // bit 12         (transition level applied )

  const static csc::UINT32 m_uiDataSize  = 2;

  const static csc::UINT08 m_uiForceMask  = 0x3;
  const static csc::UINT08 m_uiInhibitMask= 0xC;
  const static csc::UINT08 m_uiCmpareMask = 0x30;
  const static csc::UINT08 m_uiCmpWndMask = 0xC0;
  csc::UINT32  m_uiTsetTime;
  csc::UINT32  m_uiTgEdge;

};


#endif
