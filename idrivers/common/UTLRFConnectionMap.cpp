//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTLRFConnectionMap.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2011-09-06	aday
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// unison
//
#include "dev/UTLRFConnectionMap.h" // First include to assure can compile standalone.
#include "config/infrastructures/InfrastrucSupport/configuration/ConfigParser.h"
#include "cosmlib/exception/BaseException.h"
#include "cosmlib/string_util/EnvAccess.h"
#include "cosmlib/thread_support/Mutex.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/ResourceManager.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "support_lib/rf_config/RFConfigManager.h"

using namespace LTXC;
using UTL::UTL_RF_CONNECTION_MAP;

// Our global pointer.
namespace UTL {
    UTL_RF_CONNECTION_MAP *rfConnMap = NULL;
}

//--------------------------------------------------------------------------
// Internal private stuff.
namespace {
	int _dbgFlags(Cosmos::EnvAccess::getInt("UTL_RFConfigDebug",0));

    class InternalGuts {
		Cosmos::Mutex _mu;
		typedef std::map<int, std::vector<int> > RsrcMap; // Vector of UtlRsrcs
		RsrcMap _tbusRsrcToUtlRsrcMap; // TesterBus RsrcNum is Map Index.
		int _maxUtlResource;
		UTL_RESOURCE_MANAGER &_utlRM;
		const Cosmos::PooledString _unknwConType;
		const Cosmos::PooledString _psUser; // For User/System coax connection types.
		int _hwCfgUCnt;

        InternalGuts();
        ~InternalGuts() {}

		bool initRsrcMap();
		bool typeMatch(const char* typeName, const char *conName);
		int  findUtlRsrc(const RFSystem::RfConnection&, bool isSrc, Cosmos::PooledString&);

    public:
        static InternalGuts &access() {
            static InternalGuts *self(new InternalGuts);
            return *self;
        }
        static const InternalGuts &get() {
            return access();
        }

        int RsrcInstance(int utlRsrcNum) const {
            return _utlRM.GetInstance(utlRsrcNum);
        }
		int getHwCfgUpdCount() const { return _hwCfgUCnt; }

        void UpdateConfig();

        class HsbConnection {
			friend std::ostream &operator <<(std::ostream &ostr, const HsbConnection &rhs) {
				ostr<<"UTLRsrc="<<rhs._uRsrc<<" "<<*rhs._rfCon;
				return ostr;
			}
			const RFSystem::RfConnection *_rfCon;
            bool _uCoax;
			int  _uRsrc;
		public:
			~HsbConnection() {
			}
			HsbConnection(): 
				_rfCon(&RFSystem::RfConnection::getNullConnection()), _uCoax(false), _uRsrc(-1) {
			}
			HsbConnection(const RFSystem::RfConnection &c, bool x, int r): 
				_rfCon(&c), _uCoax(x), _uRsrc(r) {
			}
			HsbConnection(const HsbConnection &rhs): 
				_rfCon(rhs._rfCon), _uCoax(rhs._uCoax), _uRsrc(rhs._uRsrc) {
			}
			HsbConnection &operator=(const HsbConnection &rhs) {
				if (&rhs != this) {
					_rfCon = rhs._rfCon;
					_uCoax = rhs._uCoax;
					_uRsrc = rhs._uRsrc;
				}
				return *this;
			}
			bool                                  isValid() const { return _rfCon != 0; }
			const RFSystem::RfConnection &getRfConnection() const { return *_rfCon; }
            bool                               isUserCoax() const { return _uCoax; }
			int                         getUnisonResource() const { return _uRsrc; }
        };
		typedef std::vector<HsbConnection> HsbConnectionTable;
		
		// AWG Connection map supports 2 awgs per generator.
		enum { AwgsPerGen = 2 };
		const HsbConnection *awgConnection(int idx) const { 
			if ((idx >= 0) && (idx < _awgConnections.size()) && _awgConnections[idx].isValid())
				return &_awgConnections[idx];
			return 0;
		}
		const HsbConnection *digConnection(int idx) const { 
			if ((idx >= 0) && (idx < _digConnections.size()) && _digConnections[idx].isValid())
				return &_digConnections[idx];
			return 0;
		}
		const HsbConnection *awgCalConnection(int idx) const {
			if ((idx >= 0) && (idx < _awgCalConnections.size()) && _awgCalConnections[idx].isValid())
				return &_awgCalConnections[idx];
			return 0;
		}

		RFSystem::PooledStringList _brkConnIdToName;
		typedef std::map<Cosmos::PooledString, int> RfBrickConIdMap; 
		RfBrickConIdMap _brkConnNameToId;

	private:
		HsbConnectionTable _awgConnections; // Awg to RF Generator connections. Index=(Gen#-1)*4 + I(0)|Q(1)
		HsbConnectionTable _digConnections; // Dig to Brick connections. Index= RFBRICK_CONNECTION enum.
		HsbConnectionTable _awgCalConnections; // Awg to Dig Cal connections. Index=(Gen#-1)
    };
}

namespace U1909_RFSystemOldTpraSupport {
    class OldU1909_RFConnMap : public UTL_RF_CONNECTION_MAP {
    public :
        static	const	int		MaxAWGBoards = 4;
        static	const	int		MaxDIGBoards = 4;
        static	const	int		MaxHSBBoards = MaxAWGBoards;

        bool	   RF_HSB_Map_Exists;
        bool unusedZeroBasedSlots;
        bool	   FoundUnisonConfig;
        unsigned char spaceOffs[760];

        int		CM_AWGSlots[ MaxAWGBoards ];
        int		CM_DIGSlots[ MaxDIGBoards ];

        typedef	struct {
            bool		unused_IsSwgHSB;					//	AWG info
            int			unused_AwgHsbSlotNum;
            int			unused_AwgHsbResource;
            std::string	unused_AwgHsbCalCoaxName;
            int			DigHsbSlotNum;				//	DIG info
            int			unused_DigHsbOffset;
            int			DigHsbInstance;
            std::string	unused_DigHsbCalCoaxName;
        }	HSB_CAL_COAX_CONNECTIONS;
        HSB_CAL_COAX_CONNECTIONS AwgToDigCalConnection[ MaxHSBBoards ];

        char configPath[ 1024 ];
        bool unused_isHB;

        static OldU1909_RFConnMap &get() {
            static OldU1909_RFConnMap *self(new OldU1909_RFConnMap); // Compiler assures onetime thread safe construction.
            return *self;
        }

    private:
        OldU1909_RFConnMap():
            RF_HSB_Map_Exists(false), unusedZeroBasedSlots(false), FoundUnisonConfig(false), unused_isHB(false) {
            memset(&spaceOffs[0],0,sizeof(spaceOffs));
            for(int i(0); i<MaxAWGBoards; ++i) CM_AWGSlots[i] = -1;
            for(int i(0); i<MaxDIGBoards; ++i) CM_DIGSlots[i] = -1;
            memset(reinterpret_cast<void*>(&AwgToDigCalConnection[0]),0,sizeof(AwgToDigCalConnection));
            memset(&configPath[0],0,sizeof(configPath));
        }
        ~OldU1909_RFConnMap() { }
	};
    /*inline   bool	RFConnectionMapExists( void )   ALL
inline RF_GENERATOR	GetRfGenNum( int slot )
inline int		GetDigNum( int slot )
inline int		GetAWGLoopbackConnectionSlot( RF_GENERATOR num, bool Qinput = false )
inline int		GetAWGLoopbackConnectionInstance( RF_GENERATOR num, bool Qinput = false )
    */
}

//------------------------------------------------------------------------------------------
// Main global interface:
UTL_RF_CONNECTION_MAP &UTL_RF_CONNECTION_MAP::get() 
{
    return U1909_RFSystemOldTpraSupport::OldU1909_RFConnMap::get(); // FIXME Remove OldU1909_RFConnMap in U2109 first build.
}

// Helper to add output cerr message to maintain compatibility.
bool UTL_RF_CONNECTION_MAP::RFConnectionMapExists( void ) 
{ 
	if (!RFSystem::HwConfigTable::get().getConfiguredInstrumentTypes().empty())
		return true; // We have an RF Config.

	// No RF Config.  See if we had an unison_config file.
	const char* configPath(CommonSys::ConfigParser::getConfigFile().cString());
	if (configPath != 0) 
		std::cerr<<"    [RFConnectionMap] not found in file "<<configPath<<"\n"<<std::endl;
	else
		std::cerr<<"    Could not find an unison_config file\n"<<std::endl;

	return false;
}

// Fill internal tables.
void UTL_RF_CONNECTION_MAP::UpdateHSBResources( void )
{
    InternalGuts::access().UpdateConfig();
}

//	return a S/AWG Unison Resource with system (false) or user (true) coax for a generator's I or Q
//
int	UTL_RF_CONNECTION_MAP::GetAWGConnectionResource( UTL::RF_GENERATOR gen, bool Qinput, bool &user_coax, int muxIn )
{
	int awgRsrc(-1);
    int	idx(( gen - RF_GENERATOR_1 ) * 2 * InternalGuts::AwgsPerGen);
	if (muxIn >= 2) idx += 2;
	if (Qinput) idx++; // Inc to Q input.
	const InternalGuts::HsbConnection *awgCon(InternalGuts::get().awgConnection(idx));
	if (awgCon) {
        user_coax = awgCon->isUserCoax();
		awgRsrc   = awgCon->getUnisonResource();
    }
	else 
		user_coax = false;

	if (_dbgFlags) {
		std::cout<< "UTLRFConnectionMap:GetAWGConnectionRsrc("<<gen<<","<<Qinput<<","<<muxIn
				 <<") == "<<awgRsrc<<","<<user_coax;
		if (awgCon) std::cout<<"  "<<*awgCon;
		std::cout<<std::endl;
	}
	return awgRsrc;
}

int	UTL_RF_CONNECTION_MAP::GetDIGConnectionResource(RFBRICK_CONNECTION connId, bool &user_coax )
{
	int digRsrc(-1);
	const InternalGuts::HsbConnection *digCon(InternalGuts::get().digConnection(connId));
	if (digCon) {
        user_coax = digCon->isUserCoax();
        digRsrc   = digCon->getUnisonResource();
    }
    else
		user_coax = false;

	if (_dbgFlags) {
		std::cout<< "UTLRFConnectionMap:GetDIGConnectionRsrc("<<connId
				 <<") == "<<digRsrc<<","<<user_coax;
		if (digCon) std::cout<<"  "<<*digCon;
		std::cout<<std::endl;
	}
    return digRsrc;
}

int UTL_RF_CONNECTION_MAP::GetDIGMSBNum( int  digNum )
{
	switch(digNum) {
	case RF32MSB1_J7: 
	case RF32MSB1_J12:
	case RF32MSB1_J9:
	case RF32MSB1_J8:
	case RF32MSB1_J1:
	case RF32MSB1_J13:
	case RF32MSB1_J14:
	case RF32MSB1_J2:  return 1;

	case RF32MSB2_J7:
	case RF32MSB2_J12:
	case RF32MSB2_J9:
	case RF32MSB2_J8:
	case RF32MSB2_J1:
	case RF32MSB2_J13:
	case RF32MSB2_J14:
	case RF32MSB2_J2: return 2;

	default: return 0;
	}
}

//	return a DIG resource with system (false) or user (true) coax for a brick's connection
//
int	UTL_RF_CONNECTION_MAP::GetRF32DIGConnectionResource( int  digNum, bool &user_coax )
{
	return GetDIGConnectionResource((RFBRICK_CONNECTION) digNum, user_coax);
}
	
//	return a DIG resource with system (false) or user (true) coax for a brick's connection
//
int	UTL_RF_CONNECTION_MAP::GetRAVENDIGConnectionResource( int  digNum, bool &user_coax )
{
    //               RF32MSB1_J7   RF32MSB1_J12   RF32MSB1_J2  RF32MSB1_J14   RF32MSB2_J7  RF32MSB2_J12 RF32MSB2_J2  RF32MSB2_J14
    static int table[] = {0,          2,             12,          14,            1,           3,            13,         15};        //the offsets to RF32MSB1_J7 in enum RFBRICK_CONNECTION;         
    if ((digNum >= 0) && (digNum < 8))
		return GetDIGConnectionResource((RFBRICK_CONNECTION)table[digNum], user_coax);

    user_coax = false;
    return -1;
}

//  return a DIG instance with system (false) or user (true) coax for a brick's connection
//
int	UTL_RF_CONNECTION_MAP::GetRDDIGConnectionResource( int  digNum, bool &user_coax )
{
	//                 RF32MSB1_J7   RF32MSB1_J12   RF32MSB1_J2  RF32MSB1_J14   RF32MSB2_J7  RF32MSB2_J12 RF32MSB2_J2  RF32MSB2_J14
	static int table[] = {0,          2,             12,          14,            1,           3,            13,         15};        //the offsets to RF32MSB1_J7 in enum RFBRICK_CONNECTION;         
    if ((digNum >= 0) && (digNum < 8))
		return GetDIGConnectionResource((RFBRICK_CONNECTION)table[digNum], user_coax);

	user_coax = false;
	return -1;
}

bool UTL_RF_CONNECTION_MAP::IsAwgHSBSlotInMap( int slot )
{
    bool inMap(RFSystem::HwConfigTable::get().isInConfig(slot));

	if (_dbgFlags)
		std::cout<< "UTLRFConnectionMap:IsAwgHSBSlotInMap("<<slot
				 <<") == "<<inMap<<std::endl;

    return inMap;
}

bool UTL_RF_CONNECTION_MAP::IsDigHSBSlotInMap( int slot )
{
    bool inMap(RFSystem::HwConfigTable::get().isInConfig(slot));

	if (_dbgFlags)
		std::cout<< "UTLRFConnectionMap:IsDigHSBSlotInMap("<<slot
				 <<") == "<<inMap<<std::endl;

    return inMap;
}

int UTL_RF_CONNECTION_MAP::GetAWGLoopbackConnectionResource( UTL::RF_GENERATOR gen, bool Qinput  )
{
	int digRsrc(-1);
    int	idx( gen - RF_GENERATOR_1 );
	const InternalGuts::HsbConnection *calCon(InternalGuts::get().awgCalConnection(idx));
	if (calCon) 
        digRsrc = calCon->getUnisonResource();

	if (_dbgFlags) {
		std::cout<< "UTLRFConnectionMap:GetAWGLoopbackConnectionResource("<<gen<<","<<Qinput
				 <<") == "<<digRsrc;
		if (calCon) std::cout<<"  "<<*calCon;
		std::cout<<std::endl;
	}
	return digRsrc;
}

//------------------------------------------------------------------------
// Legacy interfaces to satisfy U1909TPRA. ** FIXME Remove entire section in 2109 first build

bool UTL_RF_CONNECTION_MAP::ReadRFConnectionMap() {	
    static bool tpraInit(false);  // FIXME Remove OldU1909_RFConnMap in U2109 first build.
    U1909_RFSystemOldTpraSupport::OldU1909_RFConnMap &tpraRfConMap(U1909_RFSystemOldTpraSupport::OldU1909_RFConnMap::get());
    RFSystem::HwConfigTable &rfTbl(RFSystem::HwConfigTable::get());
    if (!tpraInit && rfTbl.isConfigValid()) {
        tpraInit = true; // Need to fill tpraRfConMap data.
        const RFSystem::RfConnectionMap &genAwgMap(rfTbl.getGenAwgMap());
        for(RFSystem::RfConnectionMap::const_iterator mitr(genAwgMap.begin()), 
                metr(genAwgMap.end()); mitr != metr; ++mitr) 
            for(RFSystem::RfConnectionList::const_iterator litr(mitr->second.begin()),
                    letr(mitr->second.end()); litr != letr; ++litr) {
                const RFSystem::RfConnection *rfCon(*litr);
                if (!rfCon) continue;
                RFSystem::HwConfigTable::InstrHelper *awgHelper(rfTbl.getHelper(rfCon->getSrc()));
                RFSystem::HwConfigTable::InstrHelper *genHelper(rfTbl.getHelper(rfCon->getDest()));
                if (!awgHelper || !genHelper) continue; // Should never happen, but crash protect.
                int genId(genHelper->getConfigTypeId()-1);
                if ((genId>=0) && (genId < 4)) tpraRfConMap.CM_AWGSlots[genId] = awgHelper->getInstrInfo().getSlotId();
            }
        const RFSystem::RfConnectionMap &brkDigMap(rfTbl.getBrickDigMap()); // Brick to Dig connections.
        std::set<int> dsptbl;
        for(RFSystem::RfConnectionMap::const_iterator mitr(brkDigMap.begin()), 
                metr(brkDigMap.end()); mitr != metr; ++mitr) 
            for(RFSystem::RfConnectionList::const_iterator litr(mitr->second.begin()),
                    letr(mitr->second.end()); litr != letr; ++litr) {
                const RFSystem::RfConnection *rfCon(*litr);
                if (!rfCon) continue;
                RFSystem::HwConfigTable::InstrHelper *brkHelper(rfTbl.getHelper(rfCon->getSrc()));
                RFSystem::HwConfigTable::InstrHelper *digHelper(rfTbl.getHelper(rfCon->getDest()));
                if (!brkHelper || !digHelper) continue; // Should never happen, but crash protect.
                dsptbl.insert(digHelper->getInstrInfo().getSlotId());
            }
        int digId(0);
        for(auto itr(dsptbl.begin()); itr != dsptbl.end(); ++itr, ++digId)
            tpraRfConMap.CM_DIGSlots[digId] = (*itr);
    }
	if (_dbgFlags) {
        int upCnt(rfTbl.getUpdCount());
        std::cout<<"RFConnectionMap:ReadRFConnectionMap: tpraSetup:rfUpdCount="<<upCnt<<" "<<tpraInit
                 <<" awgSlots["<<tpraRfConMap.CM_AWGSlots[0]
                 <<","<<tpraRfConMap.CM_AWGSlots[1]
                 <<","<<tpraRfConMap.CM_AWGSlots[2]
                 <<","<<tpraRfConMap.CM_AWGSlots[3]<<"]"
                 <<" digSlots["<<((void*)&tpraRfConMap.CM_DIGSlots[0])
                 <<")["<<tpraRfConMap.CM_DIGSlots[0]
                 <<","<<tpraRfConMap.CM_DIGSlots[1]
                 <<","<<tpraRfConMap.CM_DIGSlots[2]
                 <<","<<tpraRfConMap.CM_DIGSlots[3]<<"]"
                 <<std::endl;
    }
    return tpraInit;
}

void UTL_RF_CONNECTION_MAP::UpdateHSBInstances()  { 
    UpdateHSBResources(); 
}

int UTL_RF_CONNECTION_MAP::GetAWGConnectionResource(UTL::RF_GENERATOR gen, bool Qinput, bool &user_coax) {
    return GetAWGConnectionResource(gen, Qinput, user_coax, 0);
}

int UTL_RF_CONNECTION_MAP::GetAWGConnectionInstance(UTL::RF_GENERATOR gen, bool Qinput, bool &user_coax) {
    return InternalGuts::get().RsrcInstance(GetAWGConnectionResource(gen, Qinput, user_coax, 0));
}

int UTL_RF_CONNECTION_MAP::GetRF32DIGConnectionInstance(int digNum, bool &user_coax) {
    return InternalGuts::get().RsrcInstance(GetRF32DIGConnectionResource(digNum, user_coax));
}

int UTL_RF_CONNECTION_MAP::GetRAVENDIGConnectionInstance(int digNum, bool &user_coax) {
    return InternalGuts::get().RsrcInstance(GetRAVENDIGConnectionResource(digNum, user_coax));
}

//------------------------------------------------------------------------
// private- constructor / destructor.
UTL_RF_CONNECTION_MAP::UTL_RF_CONNECTION_MAP() 
{
    InternalGuts::get(); // Force internal creation.
}

UTL_RF_CONNECTION_MAP::~UTL_RF_CONNECTION_MAP()
{
}

//------------------------------------------------------------------------
//------------------------------------------------------------------------
// private- Internal GUTs.
InternalGuts::InternalGuts():
	_maxUtlResource(1024), _utlRM(*UTL_RESOURCE_MANAGER::instance()), 
	_unknwConType("UnknownConnectionType"), _psUser("USER"), _hwCfgUCnt(-1)
{
	// Create RFBRICK_CONNECTION name table.
	//  Must be constructed in same order as enum definition.
	_brkConnIdToName.push_back(Cosmos::PooledString("RF32MSB1_J7"));
	_brkConnIdToName.push_back(Cosmos::PooledString("RF32MSB2_J7"));
	_brkConnIdToName.push_back(Cosmos::PooledString("RF32MSB1_J12"));
	_brkConnIdToName.push_back(Cosmos::PooledString("RF32MSB2_J12"));
	_brkConnIdToName.push_back(Cosmos::PooledString("RF32MSB2_J9"));
	_brkConnIdToName.push_back(Cosmos::PooledString("RF32MSB1_J9"));
	_brkConnIdToName.push_back(Cosmos::PooledString("RF32MSB2_J8"));
	_brkConnIdToName.push_back(Cosmos::PooledString("RF32MSB1_J8"));

	_brkConnIdToName.push_back(Cosmos::PooledString("RF32MSB2_J1"));
	_brkConnIdToName.push_back(Cosmos::PooledString("RF32MSB1_J1"));
	_brkConnIdToName.push_back(Cosmos::PooledString("RF32MSB2_J13"));
	_brkConnIdToName.push_back(Cosmos::PooledString("RF32MSB1_J13"));
	_brkConnIdToName.push_back(Cosmos::PooledString("RF32MSB1_J2"));
	_brkConnIdToName.push_back(Cosmos::PooledString("RF32MSB2_J2"));
	_brkConnIdToName.push_back(Cosmos::PooledString("RF32MSB1_J14"));
	_brkConnIdToName.push_back(Cosmos::PooledString("RF32MSB2_J14"));

	if (_brkConnIdToName.size() != UTL_RF_CONNECTION_MAP::NUM_RFBRICK_CONNECTIONS)
		std::cerr<<"UTLRFConnectionMap:ConfigError: RFBrickConnections nametable size mismatch."
				 <<" Expected="<<UTL_RF_CONNECTION_MAP::NUM_RFBRICK_CONNECTIONS
				 <<", Actual="<<_brkConnIdToName.size()
				 <<std::endl;

	// Create reverse lookup Name->Id.
	for(int i(0); i < _brkConnIdToName.size(); ++i)
		_brkConnNameToId[_brkConnIdToName[i]] = i;
}

bool InternalGuts::initRsrcMap()
{
	Cosmos::Mutex::Lock lock(_mu);
	if (_utlRM.GetMaxResource() == _maxUtlResource)
		return false;

    RFSystem::HwConfigTable &rfCfg(RFSystem::HwConfigTable::get());
	int prevMax(_maxUtlResource);
	_maxUtlResource = _utlRM.GetMaxResource();
	int prevSize(_tbusRsrcToUtlRsrcMap.size());
	int nonMapped(0);
	for(int rIdx(prevMax); rIdx < _maxUtlResource; ++rIdx) {
		Core::Resource tbusRsrc(_utlRM.GetResourceName(rIdx));
		if (tbusRsrc.any()) 
			_tbusRsrcToUtlRsrcMap[tbusRsrc.getFirstResourceItem().getRsrcNum()].push_back(rIdx);
		else ++nonMapped;
	}
	if (_dbgFlags != 0) {
		std::cout<<"UTLRFConnectioMap:initRsrcMap: "<<prevMax<<" to "<<_maxUtlResource
				 <<" TblSize= "<<_tbusRsrcToUtlRsrcMap.size()<<" prev="<<prevSize;
		if (nonMapped) std::cout<<" nonMappedRsrcs: "<<nonMapped;
		std::cout<<" UnisonResourceManager: NumDescriptors="<<_utlRM.GetDescriptorNum();
		std::cout<<std::endl;
		if (_dbgFlags & 2) {
			for(int rIdx(prevMax); rIdx < _maxUtlResource; ++rIdx) {
				const char *rName(_utlRM.GetResourceName(rIdx));
				if ((rName==0) || (rName[0]==0))
					continue;
				Core::Resource tbusRsrc(rName);
				int rLup(_utlRM.GetResource(rName));
				int slot(-1), chan(-1);
				_utlRM.GetSlotAndChannel(rIdx, slot, chan);
				bool notInRfCfg(!rfCfg.isInConfig(tbusRsrc.getFirstResourceItem()));
				int rtype(_utlRM.GetResourceType(rIdx));
				if (notInRfCfg && (rLup == rIdx))
					continue;
				std::cout<<" Rsrc["<<rIdx<<"]= Slot/Chan="<<slot<<"/"<<chan
						 <<" Type="<<rtype<<" "<<_utlRM.GetResourceTypeName(rtype)
						 <<" Name="<<rName
						 <<" Instance="<<_utlRM.GetInstance(rIdx)
						 <<" AdapterInstance="<<_utlRM.GetAdapterInstance(rIdx);
				if (!tbusRsrc.any()) std::cout<<" **NonMapped";
				if (rLup != rIdx) std::cout<<" **ReverseLookup="<<rLup;
				std::cout<<std::endl;
			}
		}
	}
	return true;
}

bool InternalGuts::typeMatch(const char* typeName, const char *conName) {
	const char *s1(typeName), *s2(conName);
	if (!s1 || !s2) return false;
	char c1, c2;
	while (((c1 = *s1++) != 0) && ((c2 = *s2++) != 0) && (c1 == c2));
	if (c2 == 0) return false;
	return (c1 == 0); // If typeName fully consumed, we have a type match.
}

int InternalGuts::findUtlRsrc(const RFSystem::RfConnection &rfCon, bool isSrc, Cosmos::PooledString &conType)
{
	const Cosmos::PooledString &conName(isSrc ? rfCon.getConnectionSequence()[0] : rfCon.getConnectionSequence()[1]);
	const Core::ResourceItem *ritm(isSrc ? &rfCon.getSrc() : &rfCon.getDest());
	RFSystem::HwConfigTable::InstrHelper *iHlp(RFSystem::HwConfigTable::get().getHelper(*ritm));
	if (iHlp) {
		ritm    = &iHlp->getIDriverRsrcItem(rfCon, isSrc);
		conType = iHlp->getConnectionType (rfCon, isSrc);
	} else
		conType = _unknwConType;

	RsrcMap::const_iterator fitr(_tbusRsrcToUtlRsrcMap.find(ritm->getRsrcNum()));
	if (fitr == _tbusRsrcToUtlRsrcMap.end()) return -1;
	if (fitr->second.size() == 1) return fitr->second[0];
	
	for(int i(0); i < fitr->second.size(); ++i) {
		int typeId(_utlRM.GetResourceType(fitr->second[i]));
		if (typeId != UTL_INVALID_RESOURCE_TYPE) 
			if (typeMatch(_utlRM.GetResourceTypeName(typeId), conName))
				return fitr->second[i];
	}
	return -1;
}

void InternalGuts::UpdateConfig()
{
    UTL_RESOURCE_MANAGER *pRM(&_utlRM);
	static bool needToDo(true);
	needToDo |= initRsrcMap();
	if (!needToDo) return;

	RFSystem::HwConfigTable &rfTbl(RFSystem::HwConfigTable::get());
    U1909_RFSystemOldTpraSupport::OldU1909_RFConnMap &tpraRfConMap(U1909_RFSystemOldTpraSupport::OldU1909_RFConnMap::get());
    _hwCfgUCnt = rfTbl.getUpdCount();

	// Process the registered Generator to Awg connections into our fast lookup map.
	const RFSystem::RfConnectionMap &genAwgMap(rfTbl.getGenAwgMap());
	for(RFSystem::RfConnectionMap::const_iterator mitr(genAwgMap.begin()), 
			metr(genAwgMap.end()); mitr != metr; ++mitr) 
		for(RFSystem::RfConnectionList::const_iterator litr(mitr->second.begin()),
				letr(mitr->second.end()); litr != letr; ++litr) {
			const RFSystem::RfConnection *rfCon(*litr);
			if (!rfCon) continue;
			RFSystem::HwConfigTable::InstrHelper *awgHelper(rfTbl.getHelper(rfCon->getSrc()));
			RFSystem::HwConfigTable::InstrHelper *genHelper(rfTbl.getHelper(rfCon->getDest()));
			if (!awgHelper || !genHelper) { // Should never happen, but crash protect.
				std::cerr<<"UTLRFConnectionMap error extraction Awg/Gen connection for:"<<*rfCon<<std::endl;
				continue;
			}

			// Calc awgConnection index ID = Gen# *4 + I(0) / Q(1).
			int idx((genHelper->getConfigTypeId()-1)*2*InternalGuts::AwgsPerGen);
			std::string genConn(rfCon->getConnectionSequence().back().cString());
			// See if secondary input - using SlotId is somewhat of a kludge
			if (awgHelper->getInstrInfo().getSlotId() >= 128) idx += 2;
			if (tolower(genConn.back()) == 'q') idx++; // Inc to Q input.
			if (idx < 0) {
				std::cerr<<"UTLRFConnectionMap error on gen ConfigId:"<<*genHelper<<std::endl;
				continue;
			}
			// Grow connection table to needed size.
			while (_awgConnections.size() <= idx) _awgConnections.push_back(HsbConnection());
			Cosmos::PooledString conType;
			int utlRsrc(findUtlRsrc(*rfCon, true, conType));
			bool isUser(conType == _psUser);
			_awgConnections[idx] = HsbConnection(*rfCon, isUser, utlRsrc);

			if (_dbgFlags)
				std::cout<<"UTLRFConnectionMap:AwgConnection["<<idx
						 <<"] = "<<utlRsrc<<","<<isUser<<","<<*rfCon
						 <<std::endl;
		}

	// Process the registered Brick to Dig connections into our fast lookup map.
	const RFSystem::RfConnectionMap &brkDigMap(rfTbl.getBrickDigMap()); // Brick to Dig connections.
	for(RFSystem::RfConnectionMap::const_iterator mitr(brkDigMap.begin()), 
			metr(brkDigMap.end()); mitr != metr; ++mitr) 
		for(RFSystem::RfConnectionList::const_iterator litr(mitr->second.begin()),
				letr(mitr->second.end()); litr != letr; ++litr) {
			const RFSystem::RfConnection *rfCon(*litr);
			if (!rfCon) continue;
			RFSystem::HwConfigTable::InstrHelper *brkHelper(rfTbl.getHelper(rfCon->getSrc()));
			RFSystem::HwConfigTable::InstrHelper *digHelper(rfTbl.getHelper(rfCon->getDest()));
			if (!brkHelper || !digHelper) { // Should never happen, but crash protect.
				std::cerr<<"UTLRFConnectionMap error extraction Brick/Dig connection for:"<<*rfCon<<std::endl;
				continue;
			}

			// Calc digConnection index ID = RFBRICK_CONNECTION.
			RfBrickConIdMap::const_iterator fitr(_brkConnNameToId.find(rfCon->getConnectionSequence().front()));
			if (fitr == _brkConnNameToId.end())
				continue; // New instruments need to use RFConfigTable directly without legacy RFConnectionMap

			// Grow connection table to needed size.
			int idx(fitr->second);
			while (_digConnections.size() <= idx) _digConnections.push_back(HsbConnection());

			Cosmos::PooledString conType;
			int utlRsrc(findUtlRsrc(*rfCon, false, conType));
			bool isUser(conType == _psUser);
			_digConnections[idx] = HsbConnection(*rfCon, isUser, utlRsrc);

			if (_dbgFlags)
				std::cout<<"UTLRFConnectionMap:DigConnection["<<idx
						 <<"] = "<<utlRsrc<<","<<isUser<<","<<*rfCon
						 <<std::endl;
		}

	// Process the registered Awg to Dig cal connections into our fast lookup map.
	const RFSystem::RfConnectionMap &awgCalMap(rfTbl.getAwgCalMap());
	for(RFSystem::RfConnectionMap::const_iterator mitr(awgCalMap.begin()), 
			metr(awgCalMap.end()); mitr != metr; ++mitr) 
		for(RFSystem::RfConnectionList::const_iterator litr(mitr->second.begin()),
				letr(mitr->second.end()); litr != letr; ++litr) {
			const RFSystem::RfConnection *rfCon(*litr);
			if (!rfCon) continue;
			RFSystem::HwConfigTable::InstrHelper *awgHelper(rfTbl.getHelper(rfCon->getSrc()));
			RFSystem::HwConfigTable::InstrHelper *digHelper(rfTbl.getHelper(rfCon->getDest()));
			if (!awgHelper || !digHelper) { // Should never happen, but crash protect.
				std::cerr<<"UTLRFConnectionMap error extraction Awg/Dig cal connection for:"<<*rfCon<<std::endl;
				continue;
			}

			// Calc awgCalConnection index ID = AwgID.
			int idx(awgHelper->getConfigTypeId()-1);
			if (idx < 0) {
				std::cerr<<"UTLRFConnectionMap error on awg ConfigId:"<<*awgHelper<<std::endl;
				continue;
			}
			// Grow connection table to needed size.
			while (_awgCalConnections.size() <= idx) _awgCalConnections.push_back(HsbConnection());

			Cosmos::PooledString conType;
			int utlRsrc(findUtlRsrc(*rfCon, false, conType));
			bool isUser(conType == _psUser);
			_awgCalConnections[idx] = HsbConnection(*rfCon, isUser, utlRsrc);

            int awgId(awgHelper->getConfigTypeId()-1);
            if ((awgId>=0) && (awgId < 4)) {
                tpraRfConMap.AwgToDigCalConnection[awgId].DigHsbSlotNum  = digHelper->getInstrInfo().getSlotId();
                tpraRfConMap.AwgToDigCalConnection[awgId].DigHsbInstance = RsrcInstance(utlRsrc);
            }

			if (_dbgFlags)
				std::cout<<"UTLRFConnectionMap:AwgCalConnection["<<idx
						 <<"] = "<<utlRsrc<<","<<isUser<<","<<*rfCon
						 <<std::endl;
		}
	needToDo = false;
}
