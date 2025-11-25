//************************************************************************
//
//   Revision Information:
//
//   $Revision: 1 $
//   $Date: $
//   $Author: raimund $
//
//************************************************************************
//
//   $Workfile: CSimpleDiagUtil.h $
//
//------------------------------------------------------------------------
//
//   Copyright(c) Credence-SZ Systems GmbH, 2004
//
//   Version:       1.0
//
//   Date:          May, 07, 2004
//
//   Author:        Raimund Baltin
//
//   Description:   Utilities for simple diag or advanced unit test.
//
//
//
//************************************************************************
#ifndef _UT_SIMPLEDIAGUTIL_H_
#define _UT_SIMPLEDIAGUTIL_H_

#include <string>
#include <ostream>
#include <fstream>
#include <vector>
#include <map>
#include <CSCRM_ResMap.h>                    //    CSCRM_ResMap class
#include <CSCRM_SigSiteMap.h>                //    CSCRM_SigSiteMap class
#include <CSCRM_ResourceInfo.h>              //    CSCRM_ResourceInfo clas
#include <CSCRM_ServicesResMapInterfaceImpl.h> //   CSCRM_ServicesResMapIn
#include <CInstrumentManager.h>              //    CSCInstrumentManager cl
#include <CInstrumentType.h>
#include <idTranslations.h>
#include <OutputImpl.h>
#include <Util.h>
//#include <CSCEnvLexer.hpp>
//#include <CSCEnvParser.hpp>

#include "DspWaveform.h"
#include "UT_ServicesUtil_def.h"


class CSCRM_ServicesResMapInterfaceImpl;

/**
\brief Provide general information like command line parameters and
       some environment variables

*/

/**
\brief Output stream that writes to a logfile.
\ingroup UTDocs
************************************************************/
#define LOGFILE (*(UTEnvironment::env()->logfile()))
/**
\brief Output stream of type CSCOutputImpl*. (obsolete)
\ingroup UTDocs
This output method should not be used anymore.
************************************************************/
#define MSG  (UTEnvironment::env()->msg())
#define BREAK  (UTEnvironment::env()->brk())
#define ENV    (UTEnvironment::env())
#define VM     (UTEnvironment::env()->vm())
#define USBVM     (UTEnvironment::env()->usbVm())
#define PLOTTER (UTEnvironment::env()->plotter())
#define MODULE  (UTEnvironment::env()->module())
#define SLOT    (UTEnvironment::env()->slot())
#define DISPLAY (UTEnvironment::env()->display())
#define REPEAT  (UTEnvironment::env()->repeat())
#define BOOLVAR (UTEnvironment::env()->boolVars)

#define ML_BEGIN    do {                     // start of a measurement loop
#define ML_END(x)   } while(loopMsmnt(x));   // end of measurement loop, loops if x == false

//TODO: dlam: need to remove duplicates: CSCInstrumentResourcePatch, CSCInstrumentResource, CSCInstrumentInformation and CSCInstrumentInformations are duplicated in src/services/UT_CSimpleDiagUtil.h, src/multiWaveEight/flash/CSCInstrumentInformations.h and /tools/ISPTool/CSCInstrumentInformations.h
//TODO: dlam: need rework: instrument creation code seems to duplicate already existing codes in src/services/UT_InstCollect.cpp
class CSCInstrumentResourcePatch
{
	public:	CSCInstrumentResourcePatch()
			{
			}
			
			virtual ~CSCInstrumentResourcePatch()
			{
			}
			
			virtual void patch(csc::UINT32 mod, csc::UINT32 slot, csc::UINT32 resourceID, csc::UINT32 site,CSCRM_ServicesResMapInterfaceImpl *resMap, csc::InstrumentTypeID ) = 0;
};

class CSCInstrumentResource
{
	public:		CSCInstrumentResource(csc::UINT32 mod, csc::UINT32 slot)
				{
					m_mod			=	mod;
					m_slot			=	slot;
				}
				
				csc::UINT32 getMod()
				{
					return m_mod;
				}
				
				csc::UINT32 getSlot()
				{
					return m_slot;
				}
	
	private:	csc::UINT32 			m_mod;
				csc::UINT32 			m_slot;
};

class CSCInstrumentInformation
{
	public:		CSCInstrumentInformation(csc::teInstrumentType type,csc::UINT32 groupCount,csc::UINT32 channels)
				{
					m_type 			= type;
					m_groupCount 	= groupCount;
					m_channels		= channels;
					
					setUsed( false );
					setInstrument( NULL );
					setInstrumentResourcePatch( NULL );
				}
				
				CSCInstrumentInformation()
				{
				}
				
				~CSCInstrumentInformation()
				{
				}
								
				csc::teInstrumentType getType()
				{
					return m_type;
				}
				
				csc::UINT32 getGroupCount()
				{
					return m_groupCount;
				}
				
				csc::UINT32 getChannels()
				{
					return m_channels;
				}
				
				void appenInstrumentResource(const CSCInstrumentResource & id)
				{
					m_instrumentDataVector.push_back( id );
				}
				
				void patchInstrumentResource(CSCInstrumentResource id, csc::UINT32 resourceID, csc::UINT32 site,CSCRM_ServicesResMapInterfaceImpl *resMap,csc::InstrumentTypeID iid)
				{
					if( m_instrumentResourcePatch )
					{
						m_instrumentResourcePatch->patch( id.getMod(), id.getSlot(), resourceID, site, resMap , iid);
					}
				}
				
				unsigned long intrumentResourceCount()
				{
					return m_instrumentDataVector.size();
				}
				
				CSCInstrumentResource *intrumentResource( unsigned long pos = 0)
				{
					if(pos >= intrumentResourceCount())
					{
						return NULL;
					}
					
					return &m_instrumentDataVector[ pos ];
				}
				
				bool isUsed()
				{
					return m_used;
				}
				
				void setUsed( bool used)
				{
					m_used = used;
				}
				
				CSCInstrumentType *getInstrument()
				{
					return m_instrument;
				}
				
				void setInstrument( CSCInstrumentType *instrument)
				{
					m_instrument = instrument;
				}
				
				void setInstrumentResourcePatch( CSCInstrumentResourcePatch *patch )
				{
					m_instrumentResourcePatch = patch;
				}
				 
	
	private:	csc::teInstrumentType			m_type;
				csc::UINT32						m_groupCount;
				csc::UINT32						m_channels;
				bool							m_used;
				CSCInstrumentType				*m_instrument;
				CSCInstrumentResourcePatch		*m_instrumentResourcePatch;
				
				std::vector<CSCInstrumentResource>	m_instrumentDataVector;
};

class CSCInstrumentInformations
{
	public:	CSCInstrumentInformations()
			{
				init();
			}
			
			~CSCInstrumentInformations()
			{
			}
			
			void init()
			{
				insertInstrumentInformation( CSCInstrumentInformation(csc::keInstrumentType_MULTI_WAVE,		256,	8)		);
				insertInstrumentInformation( CSCInstrumentInformation(csc::keInstrumentType_VIS16,			32+1,	24)		);
				insertInstrumentInformation( CSCInstrumentInformation(csc::keInstrumentType_DMSDIG,			16+1,	16)		);
				insertInstrumentInformation( CSCInstrumentInformation(csc::keInstrumentType_DMSAWG,			16+1,	16)		);
				insertInstrumentInformation( CSCInstrumentInformation(csc::keInstrumentType_DPin96,			96+1,	96)		);
				insertInstrumentInformation( CSCInstrumentInformation(csc::keInstrumentType_DIBU,			256+1,	256)	);
				insertInstrumentInformation( CSCInstrumentInformation(csc::keInstrumentType_RFI,			36+1,	36)		);
				insertInstrumentInformation( CSCInstrumentInformation(csc::keInstrumentType_DPS16,			30+1,	30)		);
				insertInstrumentInformation( CSCInstrumentInformation(csc::keInstrumentType_LDIS,			1+1,	1)		);
				insertInstrumentInformation( CSCInstrumentInformation(csc::keInstrumentType_HDVI, 135+1, 135) );
			}
			
			void insertInstrumentInformation(CSCInstrumentInformation ii)
			{
				m_instrumentInformationMap[ getInstrumentName( ii.getType() ) ] = ii; 
			}
			
			CSCInstrumentInformation *getInstrumentInformation(std::string name)
			{
				instrumentInformationMapIt_t it = m_instrumentInformationMap.find(name);
				if(it == m_instrumentInformationMap.end())
				{
					return NULL;
				}
				
				return &it->second;
			}
			
			CSCInstrumentInformation *getInstrumentInformation(csc::teInstrumentType type)
			{
				return getInstrumentInformation( getInstrumentName( type ) ) ;
			}
			
			std::vector< std::string > getInstrumentInformationNames()
			{
				std::vector< std::string > rNames;
				
				for( instrumentInformationMapIt_t it = m_instrumentInformationMap.begin(); it != m_instrumentInformationMap.end(); ++it)
				{
					rNames.push_back( it->first );
				}
				
				return rNames;
			}
			
	private:	
	
			typedef std::map<std::string,CSCInstrumentInformation>	instrumentInformationMap_t;
			typedef instrumentInformationMap_t::iterator			instrumentInformationMapIt_t;
			
			instrumentInformationMap_t m_instrumentInformationMap;
};

class  CSCHP34401AMeter;
class  CSC34410AMeter;
class UTPlotter;

/***************************************************************************/
class UTEnvironment
{
   public:
   enum Repeat {None, Pass, Fail, All};
   // construct singleton CDiagEnvironment object
   static UTEnvironment* init(const int argc, const char* argv[]);
   // access to singleton object
   static UTEnvironment* env();
   virtual ~UTEnvironment();
   static void cleanup();

   csc::UINT32 test();
   int channel();
   void setChannel(int channel);
   std::vector<int>channels() {return m_channels;}; // if empty, this means all channels
   std::ofstream* logfile() {return m_logFile;};
   const std::string& logName() {return m_logName;};
   const std::string& goldenName() {return m_goldenName;};
   CSCOutputImpl* msg() {return m_msg;};
   int brk() {return m_break;};
   void setBrk(int b) {m_break = b;};
   CSCHP34401AMeter* vm();
   UTPlotter* plotter();
   int module() {return m_module;};
   int slot() {return m_slot;};
   int display() {return m_display;};
   CSC34410AMeter* usbVm();
   
   bool isUsbVm() {  
                     usbVm();
                     return m_usbVm?true:false; 
                  }
   double gbh() {return m_gbh;};
   double gbl() {return m_gbl;};
   Repeat repeat() {return m_repeat;};
   std::map<std::string,bool> boolVars;
   std::map<std::string,int> intVars;
   std::map<std::string,double> doubleVars;

   protected:
   UTEnvironment(const int argc, const char* argv[]);

   private:
   void initDMDEnv();
   static UTEnvironment* m_instance;
   csc::UINT32 m_testID;
   int m_channel;
   std::string m_logName;
   std::string m_goldenName;
   std::ofstream* m_logFile;
   static CSCOutputImpl *m_msg;
   int m_break;
   CSCHP34401AMeter* m_vm;
   CSC34410AMeter* m_usbVm;
   UTPlotter* m_plotter;
   csc::teOnlineMode m_testerMode;
   int m_module;
   int m_slot;
   int m_display;
   std::vector<int> m_channels;
   double m_gbh;
   double m_gbl;
   Repeat m_repeat;
   
};

class AbortTestException: public std::exception
{
   public:
      AbortTestException(csc::UINT32 k = 0, const std::string& desc = "") :
         m_key(k), m_description(desc) {};
      virtual ~AbortTestException() throw() {};
      csc::UINT32 key() const {return m_key;};
      const std::string& description() const {return m_description;};
      
   private:
      csc::UINT32 m_key;
      std::string m_description;
};

class UTTestBase
{
   public:
   enum LogLevel {LOG_NONE = 0, LOG_PASS = 1, LOG_FAIL = 2, LOG_ALL = 255};
   enum TraceLevel {TRACE_NONE, TRACE_VERBOSE = 1, TRACE_EXPANDED=2, TRACE_MODERATE=4,
                     TRACE_TERSE=8, TRACE_ALL=255};
   UTTestBase(csc::UINT32 key, const std::string description);
   virtual ~UTTestBase();

   virtual bool run(unsigned int channel) = 0;
   virtual bool run(const std::vector<int>& channels) = 0;
   csc::UINT32 key() const {return m_key;};
   const std::string& description() const {return m_description;};
   
      
   protected:
   virtual bool test() = 0;
   virtual csc::SignalID channelToSignal(csc::UINT32 channel) = 0;
   virtual csc::UINT32 allChannels() = 0;
   void breakpoint(const std::string& message, int stoplevel=0);
   void waitms(double waitTime);
   void wait(double waitTime);
   void dispString(const std::string& str);
   void dispChannel(int channel, const std::string& str);
   bool loopMsmnt(bool passed);
   void setFail() {m_result = false;};
   bool result() {return m_result;};
   void setResult(bool res) {m_result = res;};
   void log(const std::stringstream& s, LogLevel l = LOG_ALL);
   void log(const std::string& str, LogLevel l = LOG_ALL);
   void trace(const std::stringstream& s, TraceLevel l = TRACE_ALL);
   void trace(const std::string& s, TraceLevel l = TRACE_ALL);
   std::stringstream& msg() {return m_msgStream;};
   void newMsg() {m_msgStream.clear();}; 
   std::stringstream& msg(const std::string& newStr) {m_msgStream.clear();m_msgStream << newStr;return m_msgStream;};

   private:
   csc::UINT32 m_key;
   std::string m_description;
   bool m_result;
   std::stringstream m_msgStream;
};


template <class T> class UTTest : public UTTestBase
{
   public:
      UTTest(csc::UINT32 key, const std::string description, csc::teInstrumentType instID);
      virtual ~UTTest() {};
      virtual bool run(unsigned int channel);
      virtual bool run(const std::vector<int>& channels);

      virtual bool test() = 0;
	  
	  typedef std::map<std::string, CSCInstrumentResourcePatch *> 	patchMap_t;
	  typedef patchMap_t::iterator									patchMapIt_t;
	  
	static void loadResMap(patchMap_t *patches = NULL)
	{
		// init instruments
	
		CSCInstrumentManager 				*pIManager 			= NULL;
		CSCRM_ServicesResMapInterfaceImpl	*pResourceMap 		= CSCRM_ServicesResMapInterfaceImpl::getInterface();
		CSCMessageDriverInterface 			*pMsgDriver		 	= CSCMessageDriverInterface::getInstance();
		CSCTHConfigMap 			 			*pTestHeadConfig	= CSCTHConfigMap::getInstance();	
	
		std::vector<csc::UINT32> failModVec;
		std::vector<csc::UINT32> failSlotVec;
		std::vector<csc::UINT32> failInstVec;
	
		pIManager = CSCInstrumentManager::getIMInstance();
	
		// init testhead
		
		typedef std::vector<CSCTHConfigMap::SlotConfigMap> 	slotConfigMapVec_t;
		typedef slotConfigMapVec_t::iterator			slotConfigMapVecIt_t;
		
		slotConfigMapVec_t slotConfigMapVec;
		
		pMsgDriver->getTestHeadConfig( slotConfigMapVec );
		
		// get Resource count
		
		csc::UINT32 resourceCount = pTestHeadConfig->get_m_configMapSize();
				
		// init Resource Map
		
		csc::UINT32 siteCount  	= 1; //  assumption for unit test
		csc::UINT32 moduleCount	= 4; 
		csc::UINT32 slotCount  	= 10; //  Max of Slot 
		
		pResourceMap->init(resourceCount, siteCount, moduleCount, slotCount);
	
		// add instrumentes
		
		csc::UINT32 boardNumber = 0;
				
		// define valid instruments
		
		CSCInstrumentInformations	instrumentInformations;
		
		// add patch
		
		if( patches )
		{
			for(patchMapIt_t it = patches->begin(); it != patches->end(); ++it)
			{
				std::string 				instrumentName 	= it->first;
				CSCInstrumentResourcePatch  *resourcePatch	= it->second;
				
				if( resourcePatch )
				{
					CSCInstrumentInformation *ii = instrumentInformations.getInstrumentInformation( instrumentName );
					
					if( ii )
					{
						ii->setInstrumentResourcePatch( resourcePatch );
					}
				}
			}
		}
		
		// add instrumentes
	
		for(slotConfigMapVecIt_t cmIt = slotConfigMapVec.begin(); cmIt != slotConfigMapVec.end() ; ++cmIt, boardNumber++)
		{
			csc::InstrumentTypeID instrumentType_ID = createInstrumentTypeID(cmIt->get_m_instrumentType(), 0);
			csc::UINT32 resModule					= cmIt->get_m_module();
			csc::UINT32 resSlot						= cmIt->get_m_slot();
			csc::teInstrumentType type 				= getInstrumentType(instrumentType_ID);
			
			// encode resource id
			
			csc::UINT32 resourceID = ((instrumentType_ID &0xffff) << 16) | ((resModule & 0xf ) << 12) | ((resSlot & 0xf ) << 8) | (boardNumber & 0xff);
			
			// add instrumentes (only possible)

			
			CSCInstrumentInformation *instInfo = instrumentInformations.getInstrumentInformation( type );
			if(instInfo)
			{
	
				if(instInfo->isUsed() == false)
				{
					pResourceMap->getResMap()->addInstrumentType( type , instInfo->getGroupCount() , 0, instInfo->getChannels() ); 
					instInfo->setUsed( true );
					
					std::cout << "UTTest: add Instrument '" << getInstrumentName( type ) << "'" << std::endl;
				}
								
				
				
				std::cout << "UTTest: add Instrumentresource '" << getInstrumentName( type ) << "' mod = " << resModule << " slot = " << resSlot << std::endl;
				pResourceMap->getResMap()->addResource(resourceID, getInstrumentType(instrumentType_ID), resModule, resSlot);
				
				CSCInstrumentResource instResource( resModule, resSlot); 
				
				instInfo->appenInstrumentResource( instResource );
				
				/* patch instrument */
				
				instInfo->patchInstrumentResource( instResource, resourceID, 0 , pResourceMap, instrumentType_ID ); 
				
			}
			else
			{
				std::cerr << "UTTest: Cant init Instrument Named '" << getInstrumentName( type ) << "'" << std::endl;
			}
		}
		
		//  set qualified sites
		pResourceMap->getResMapInterface()->setQualifiedSite(SITE, true);
		
		//  introduce Resource Map to Instrument Manager
		
		pIManager->initResourceMap(pResourceMap,failModVec,failSlotVec,failInstVec);
		
		//  generate signal/site map memory images
			
		pResourceMap->generateTables();
		pIManager->loadResource();
				
		// set qualified sites, only site 0 is qualified
		
		csc::UINT32 siteBits[8] = {0, 0, 0, 0, 0, 0, 0, 0};  
		siteBits[0] = 0x1;
			
		pIManager->setQualifySite(siteCount, siteBits);
	}


   protected:
      bool initModSlot();
      csc::UINT32 channel() {return m_channel;};
      std::vector<int> channels() {return m_channels;};
      T* inst() {return m_inst;};
      CSCHP34401AMeter* vm() {return UTEnvironment::env()->vm();};
      csc::UINT32 module() {return m_module;};
      csc::UINT32 slot() {return m_slot;};
      csc::SignalID sig() {return m_signal;};
      csc::SignalID sig(csc::UINT32 ch) {return channelToSignal(ch);};
      CSC34410AMeter* usbVm() {return UTEnvironment::env()->usbVm();};
      bool isUsbVm() {return UTEnvironment::env()->isUsbVm();};
      double gbl() {return m_gbl;};
      double gbh() {return m_gbh;};
      
   private:
      T* m_inst;
      csc::teInstrumentType m_instTypeID;
      csc::UINT32 m_channel;
      csc::UINT32 m_module;
      csc::UINT32 m_slot;
      csc::SignalID m_signal;
      double m_gbl;
      double m_gbh;
      std::vector<int> m_channels;
};


template <class T> bool UTTest<T>::run(unsigned int ch)
{
   std::vector<int> chList;
   // an empty set of channels means "use all channels"
   // so do not insert the selected channel if all channels should be tested
   if(ch != allChannels()) {
      chList.push_back(ch);
   }
   return run(chList);
}


template <class T> bool UTTest<T>::run(const std::vector<int>& ch)
{
   CSCInstrumentType *pInstrumentType = 0;
   m_inst = 0;
   CSCRM_ServicesResMapInterfaceImpl* pResMapIfImpl = CSCRM_ServicesResMapInterfaceImpl::getInterface();
   //CSCRM_ResMapInterface *pRsMap      = pResMapIfImpl->getResMapInterface();

   pInstrumentType = pResMapIfImpl->getInstrumentTypePtr( m_instTypeID );
   m_inst = dynamic_cast<T *>(pInstrumentType);
   setResult(true);

   if (!m_inst) {
       std::cout << "No matching board available!!" << std::endl;
       setFail();
       return false;
   }
   if(!initModSlot()) {
      std::cout << "No matching board found at module " << MODULE << "  slot " 
                << SLOT << " !!" << std::endl;
      setFail();
      return false;
   }
   // The channels may contain not only single channels, but when they com frem environment, thay may also
   // contain ALL_CHANNELS.
   // Since in the test an empty channel list represents ALL_CHANNELS this is corrected here.
   // Since ALL_CHANNELS has a different value for different instruments this correction must be done
   // here and can not be made in environment class.
   m_channels = ch;
   if(m_channels.size()) {
      m_channel = *(ch.begin());
   } else {
      m_channel = allChannels();
   }
   if(m_channel == allChannels()) {
      m_channels.clear();
   }
   m_signal = channelToSignal(m_channel);
   m_gbl = UTEnvironment::env()->gbl();
   m_gbh = UTEnvironment::env()->gbh();
   
   test();
   return result();
}

template <class T> UTTest<T>::UTTest(csc::UINT32 k, const std::string desc, csc::teInstrumentType instID)
   : UTTestBase(k, desc), m_instTypeID(instID)
{
}



template <class T> bool UTTest<T>::initModSlot()
{
    // get first DPS16 module slot from test head config
    CSCMessageDriverInterface *pMsgDrvIf = CSCMessageDriverInterface::getInstance();
    //CSCTHConfigMap *pTHConfig            = CSCTHConfigMap::getInstance();
    std::vector<CSCTHConfigMap::SlotConfigMap> slotConfigMapVec;
    std::vector<CSCTHConfigMap::SlotConfigMap>::iterator  configIter;
    pMsgDrvIf->getTestHeadConfig( slotConfigMapVec );

    csc::InstrumentTypeID instrumentType_ID;

    bool found = false;
    
    for( configIter= slotConfigMapVec.begin();
         configIter != slotConfigMapVec.end();
         configIter++){
        instrumentType_ID   = createInstrumentTypeID(configIter->get_m_instrumentType(), 0);
        if (getInstrumentType(instrumentType_ID) == m_instTypeID){
 //           std::cout << "Found matching board at module " << configIter->get_m_module() << "  slot " 
//                << configIter->get_m_slot() << " !!" << std::endl;
            if( ((MODULE == -1) || (MODULE == static_cast<int>(configIter->get_m_module())))
                && ((SLOT == -1) || (SLOT == static_cast<int>(configIter->get_m_slot()))) ) {           
               m_module          = configIter->get_m_module();
               m_slot            = configIter->get_m_slot();
               found = true;
               break;
            }
        }
    }
    return found;
}


/**
\brief the controller holds references to all available tests and is able to
       execute certain tests with certain parameters.

The controller is a singleton class where all tests register when they are
created.
The class is automatically created when the first test connects and destroyed if
it disconnects.
*******************************************************************************/
class UTController
{
   public:
   static void registerTest(UTTestBase* t);
   static void unregisterTest(UTTestBase* t);
   static void runTest();

   private:
      static UTController* m_instance;
      std::map<csc::UINT32, UTTestBase*> m_tests;
};



class UTPoint
{
   public:
      UTPoint() : m_x(0.0), m_y(0.0) {};
      UTPoint(double xv, double yv) : m_x(xv), m_y(yv) {};
      double x() {return m_x;};
      double y() {return m_y;};
      void print(std::ostream& s) const {s << m_x << " " << m_y << std::endl;};
      UTPoint& operator+(const UTPoint& p) {m_x += p.m_x; m_y += p.m_y; return *this;};
      UTPoint& operator-(const UTPoint& p) {m_x -= p.m_x; m_y -= p.m_y; return *this;};
      UTPoint& operator*(double m){m_x *= m; m_y *= m; return *this;};
      UTPoint& operator/(double m){m_x *= m; m_y *= m; return *this;};

   private:
      double m_x;
      double m_y;
};

std::ostream& operator<<(std::ostream& os,const UTPoint& p);


typedef std::vector<UTPoint> UTGraphData;
typedef std::vector<double> UTValues;


/**
\brief Helper class for simple plotting data using the 'graph' program.

****************************************************************************/
class UTPlotter
{
   public:
      UTPlotter();
      ~UTPlotter();
	  
	  void display(DspWaveform *dspWave);
      void display(const UTGraphData& data, const std::string& caption = "",
                   const std::string& x = "x", const std::string& y = "y",
                   bool logX = false, bool logY = false);
      void display(const UTValues& data, const std::string& caption = "",
                   const std::string& x = "x", const std::string& y = "y",
                   bool logX = false, bool logY = false);
      void save(const std::string& filename, const UTGraphData& data,
                const std::string& caption = "",
                const std::string& x = "x", const std::string& y = "y",
                bool logX = false, bool logY = false);
      void save(const std::string& filename, const UTValues& data,
                const std::string& caption = "",
                const std::string& x = "x", const std::string& y = "y",
                bool logX = false, bool logY = false);

      private:
      char* const* setupGraph(const std::string& device,
                        const std::string& caption,
                        const std::string& x,
                        const std::string& y,
                        bool logX, bool logY,
                        bool autoIncrement,
                        double start,
                        double increment);

       char** m_args;
};


#endif
