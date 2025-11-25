//-------------------------------------------------------------------
//
// Copyright (C) 2003 Credence Systems Corporation
//
//
// Description: Contains cal related types.
//
//
//
//------------------------------------------------------------------------

#ifndef __DPIN96_FIXTURE_CAL_LOADER__
#define __DPIN96_FIXTURE_CAL_LOADER__

#include <map>
#include <string>


#include <vector>

#include "CSCFormatLogicRAM.h"
#include "system/include/services/CalManager/OmniTgCalToFormatAdrsMap.h"
#include "system/include/services/CalManager/OmniTgEventTypes.h"

#include "xercesc/parsers/XercesDOMParser.hpp"
#include <iostream>

#include <sstream>                      // ostream
#include <iosfwd>                       // stream classes
#include <iostream>                     // stream classes
#include <iomanip>                      // stream manipulators
#include <time.h>
#include <fstream>                      // ofstream, ifsream


class DPIN96FixtureCalLoader {
    static const unsigned int CAL_RAM_SIZE = S_TG_CAL_RAM / 4;

    static const unsigned int DEF_VAL_DRV_CAL_RAM  = 0x400;
    static const unsigned int DEF_VAL_CMP_CAL_RAM  = 0xC00;

 public:
    DPIN96FixtureCalLoader ( LTXC::Core::InstrumentInfo const * instInfo );

    void loadFixtureCal ( PerInstrumentFixtureCalMap&  perInstrumentCal,
			  unsigned int                 virtualChnlStart,
			  CSCSDPIN96Nvm*               nvm,
			  const CSC::DMD::VenusDieId&  venusDieIdArg,
                          bool incidentCorrection=true,
                          bool interslotCorrection=true);

    void init_cal_ram( CSC::DMD::VenusDieId venusDieId,
		       unsigned int startChnl,
		       unsigned int endChnl);

    void initUtilChannelsCalRam( const CSC::DMD::VenusDieId venusDieId );

    void init_vernier_cal_ram( unsigned int startChannel, unsigned int endChannel );
    void init_vernier_cal_ram_wBestFit( unsigned int startChannel, unsigned int endChannel);

    void initUtilChannelsVernierCalRam( );

    unsigned int defaultCalValue ( CSC::DMD::teVenusType venusType,
				   const std::string&    evtType );

    static unsigned int secondToTgCalRegValue ( double delay );

    static double tgCalRegValueToSecond ( unsigned int regValue );

    //Set or reset the m_acTempCompCal flag
    void setAcTempCompCal() { m_acTempCompCal = true; }
    void resetAcTempCompCal() { m_acTempCompCal = false; }

    //Set or reset the m_tdrMeas flag used by loadFixtureCal
    void setTdrMeasFlag() { m_tdrMeas = true; }
    void resetTdrMeasFlag() { m_tdrMeas = false; }

 private:

    void Delay ( );

    double getInterSlotCal ( const CSCSFWVersion& acCalVersion  );

    void genDefaultCalRamValue( );

    void loadOneTgCalRam( int chnlNum ,
			  csc::UINT32 tg0_CalRamVals[ CAL_RAM_SIZE ],
			  csc::UINT32 tg1_CalRamVals[ CAL_RAM_SIZE ],
			  csc::UINT32 tg2_CalRamVals[ CAL_RAM_SIZE ],
			  csc::UINT32 tg3_CalRamVals[ CAL_RAM_SIZE ] );

    void getOneChnlCalValue( CSC::DMD::CalManager::AutoDpin96AcCalReader&  calReader,
			     CSCFormatLogicRAM*                            formatLogicRAM,
			     CSC::DMD::VenusDieId                          venusDieId,
			     int                                           chnlNum,
			     double                                        interModuleCal,
			     double                                        fixtureCal,
			     double                                        interConnectCal,
			     double                                        avgDelTincident,
			     csc::UINT32                                 calRamVals[4][CAL_RAM_SIZE],
			     bool&                                         fail);

    void getOneChnlCalValue( CSC::DMD::CalManager::AutoDpin96AcCalReader&  calReader,
			     CSC::DMD::VenusDieId                          venusDieId,
			     int                                           chnlNum,
			     double                                        interModuleCal,
			     double                                        fixtureCal,
			     double                                        interConnectCal,
			     double                                        avgDelTincident,
			     const csc::UINT32                           dfltCalRamVals[CAL_RAM_SIZE],
			     csc::UINT32                                 calRamVals[4][CAL_RAM_SIZE],
			     bool&                                         fail);

    unsigned int calculateCalValue ( const std::string&                            edgeName,
				      CSC::DMD::CalManager::AutoDpin96AcCalReader&  calReader,
				      CSC::DMD::VenusDieId                          venusDieId,
				      int                                           chnlNum,
				      int                                           tgNum,
				      double                                        interModuleCal,
				      double                                        fixtureCal,
				      double                                        interConnectCal,
				      double                                        avgDelTincident ,
				      bool&                                         fail );

    void burstWrite(csc::UINT32 page,
		    csc::UINT32  address,
		    csc::UINT32  nElements,
		    csc::UINT32 * pData);

    void writeRegister( csc::UINT32 pageSelect, csc::UINT32 address, csc::UINT32 data);

    void assertValidVenusType ( CSC::DMD::VenusDieId& venusDieId );


  private:
    LTXC::Core::InstrumentInfo const *m_pInstInfo;
    LTXC::Core::RegisterBus & m_dmdBus;

    CSC::DMD::CalManager::OmniTgEventTypes*         m_omniTgEvtTypes;

    CSC::DMD::CalManager::OmniTgCalToFormatAdrsMap* m_tgCalToFormatAdrsMap;

    int                                             m_module;

    int                                             m_slot;

    bool                                            m_venusWarningDisplayed;

    static csc::UINT32 m_dfltVenus1CalRamVals[ CAL_RAM_SIZE ];

    static csc::UINT32  m_dfltVenus2CalRamVals[ CAL_RAM_SIZE ];

    static csc::UINT32  m_dfltVenus2R3CalRamVals[ CAL_RAM_SIZE ];

    static csc::UINT32  m_dfltVenus3R7CalRamVals[ CAL_RAM_SIZE ];

    static csc::UINT32  m_dfltVenus3R8CalRamVals[ CAL_RAM_SIZE ];

    typedef std::map<CSC::DMD::teVenusType, csc::UINT32*> VenusDefaultCalMapType;

    static VenusDefaultCalMapType   m_mapOfVenusDefaultCalValues;
    bool m_incidentCorrection;
    static double m_incidentDrvCmpRatio;
    bool m_interslotCorrection;
    int m_blank_tcal;
    bool m_acTempCompCal;  //Are we running AC temperature compensation?
    bool m_tdrMeas;  //Are we running TDR in fixtureCal?
};

#endif // __DPIN96_FIXTURE_CAL_LOADER__
