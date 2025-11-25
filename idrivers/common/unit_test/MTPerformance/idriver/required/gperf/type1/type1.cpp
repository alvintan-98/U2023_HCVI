#include "../apps/gperf.h"
#include "target_name.h"
#include "UTLDriverSupport.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "instrument_generic/generic/Instrument.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiRegisterBus.h"

using namespace LTXC;

//#define CheckSV_Swap 1

namespace {
	UTL_PROPERTY_MANAGER *propMgr(0);

	// ***************************************************************************** 
	class PrintLoad {
	public:
		PrintLoad() {
			std::cout<<"DLL Loaded: "<<__FILE__<<std::endl;
		}
		~PrintLoad() { 
			std::cout<<"DLL Unloaded: "<<__FILE__<<std::endl;
		}
	};
	PrintLoad _doit;

	// ***************************************************************************** 
	const	char *Type1_NAME         =	"type1";
	const	char *Type1_GENERIC_NAME =	"gperf";
	const	char *Type1_VERSION  	 =	BUILD_ID;

	class Type1_DRIVER : public UTL_DRIVER {
		const Core::InstrumentTypeInfo *_typeInfo;
		int HWType;
	public:
		Type1_DRIVER();
		void Initialize(UTL_DRIVER_MODE driver_mode );
		void SetBoardIDs(UTL_BOARD_ENTRY_LIST&, bool&);
	};

    int calcNumRsrcs(const Core::InstrumentTypeInfo &tInfo) {
        const Core::ResourceId &tRsrc(tInfo.getInstrRsrcId());
        return tRsrc.getMask().last() - tRsrc.getMask().first() +1;
    }

	// ***************************************************************************** 
    class TYPE1_CACHE_INDEXER : public UTL_PROPERTY_PINBASE_INDEXER {
		const Core::InstrumentTypeInfo &_typeInfo;
        const unsigned int _perSlot;
        const unsigned int _maxNum;
    public:
        TYPE1_CACHE_INDEXER(const Core::InstrumentTypeInfo &typI): 
            _typeInfo(typI), 
            _perSlot(typI.getInstrumentList()[0]->getResourceSpaceSize()),
            _maxNum (_perSlot * typI.getInstrumentList().size()) {
        }
        ~TYPE1_CACHE_INDEXER() {}

        int GetPinInstance(const utl_PinSRec &ps) const {
            const Core::ResourceItem &ritem(ps.GetTesterBusResourceItem());
            int instance (ritem.getInstrRelativeId());
            instance += (ritem.getInstrInfo().getInstanceIndex() * _perSlot);
            return instance;
        }
        int GetNumInstances(int numInstances) const { 
            return _maxNum;
        }
    private: // Disallow copies of any kind;
        TYPE1_CACHE_INDEXER(const TYPE1_CACHE_INDEXER&);
        TYPE1_CACHE_INDEXER &operator=(const TYPE1_CACHE_INDEXER&);
    };

    class Type1_PR_CACHE_STATE: public UTL_PROPERTY_ENUM_PM1D<UTL_GPerf::CACHE_STATES> {
		const Core::InstrumentTypeInfo &_typeInfo;
    public:
        Type1_PR_CACHE_STATE(const Core::InstrumentTypeInfo &typI, UTL_PROPERTY_PINBASE_INDEXER &indexer) :
            UTL_PROPERTY_ENUM_PM1D<UTL_GPerf::CACHE_STATES> 
            (UTL_GPerf::PR_CACHE_STATE, UTL_PROPERTY_WRITE_ONLY, 
             0, UTL_GPerf::CACHE_STATE0, indexer),
            _typeInfo(typI)
        {
            AddConstraint(UTL_GPerf::CACHE_STATE0);
            AddConstraint(UTL_GPerf::CACHE_STATE1);
            AddConstraint(UTL_GPerf::CACHE_STATE2);
        }   

        void Write (const utl_IPinML& pins, const UTL_GPerf::CacheStateM1D& value) {
            SetCache(pins, value);
        }
    };

	// ***************************************************************************** 

	// ##### FLOAT PM1D Noop #####   Noop, no pinloop, no value access
	class Type1_PR_FLOAT_PM1D_Noop : public UTL_PROPERTY_FLOAT_PM1D {
		const Core::InstrumentTypeInfo &_typeInfo;
	public:
		Type1_PR_FLOAT_PM1D_Noop (const Core::InstrumentTypeInfo &typI, int id, int desc) : 
			UTL_PROPERTY_FLOAT_PM1D(id, (UTL_PROPERTY_DESCRIPTION)desc, calcNumRsrcs(typI), 0),
			_typeInfo(typI) {
		}

		void Write (const utl_IPinML &ipins, const FloatM1D& sv) { 
		}

		void Read (const utl_IPinML &ipins, FloatM1D& sv) { 
		}

		void GetConstraints (double& mini, double& maxi) const {
			mini = -10.0; 
			maxi = 10.0; 
		}
	};

	// ##### FLOAT PM1D TOnly #####   TagOnly, no pinloop, no value access
	class Type1_PR_FLOAT_PM1D_TOnly : public UTL_PROPERTY_FLOAT_PM1D {
		const Core::InstrumentTypeInfo &_typeInfo;
	public:
		Type1_PR_FLOAT_PM1D_TOnly (const Core::InstrumentTypeInfo &typI, int id, int desc) : 
			UTL_PROPERTY_FLOAT_PM1D(id, (UTL_PROPERTY_DESCRIPTION)desc, calcNumRsrcs(typI),0),
			_typeInfo(typI) {
		}

		void Write (const utl_IPinML &ipins, const FloatM1D& sv) { 
            GPerf.tag();
		}

		void Read (const utl_IPinML &ipins, FloatM1D& sv) { 
            GPerf.tag();
		}

		void GetConstraints (double& mini, double& maxi) const {
			mini = -10.0; 
			maxi = 10.0; 
		}
	};

	// ##### EnumA PM1D TOnly #####   TagOnly, no pinloop, no value access
	class Type1_PR_EnumA_PM1D_TOnly : public UTL_PROPERTY_ENUM_PM1D<UTL_GPerf::GPerf_EnumA_STATE> {
		const Core::InstrumentTypeInfo &_typeInfo;
	public:
		Type1_PR_EnumA_PM1D_TOnly (const Core::InstrumentTypeInfo &typI, int id, int desc) : 
			UTL_PROPERTY_ENUM_PM1D<UTL_GPerf::GPerf_EnumA_STATE>(id, (UTL_PROPERTY_DESCRIPTION)desc, calcNumRsrcs(typI), UTL_GPerf::GPerf_EnumA_OFF),
			_typeInfo(typI) {
        }

		void Write (const utl_IPinML &ipins, const UTL_GPerf::GPerfEnumAM1D& sv) { 
            GPerf.tag();
		}

		void Read (const utl_IPinML &ipins, UTL_GPerf::GPerfEnumAM1D& sv) { 
            GPerf.tag();
		}
	};

	// ##### FLOAT PM1D RIt #####   Rsrc iter, no value access
	class Type1_PR_FLOAT_PM1D_RIt : public UTL_PROPERTY_FLOAT_PM1D {
		const Core::InstrumentTypeInfo &_typeInfo;
	public:
		Type1_PR_FLOAT_PM1D_RIt (const Core::InstrumentTypeInfo &typI, int id, int desc) : 
			UTL_PROPERTY_FLOAT_PM1D(id, (UTL_PROPERTY_DESCRIPTION)desc, calcNumRsrcs(typI),0),
			_typeInfo(typI) {
		}

		void Write (const utl_IPinML &ipins, const FloatM1D& sv) { 
			for(Core::RsrcItemIter rItr(ipins.GetFilteredTesterBusResource()); !rItr.atEnd(); ++rItr) {
				// No sv access, simply test ResourceIter iteration speed.
				int hwval = rItr.getIterId();
				GPerf.testDataTbl[hwval] = hwval;
				GPerf.tag();
			}
		}

		void Read (const utl_IPinML &ipins, FloatM1D& sv) { 
			for(Core::RsrcItemIter rItr(ipins.GetFilteredTesterBusResource()); !rItr.atEnd(); ++rItr) {
				// No sv access, simply test ResourceIter iteration speed.
				/*int hwval =*/ GPerf.testDataTbl[rItr.getIterId()];
				GPerf.tag();
			}
		}

		void GetConstraints (double& mini, double& maxi) const {
			mini = -10.0; 
			maxi = 10.0; 
		}
	};

	// ##### FLOAT PM1D IPIt #####  IPinML iter, no value access.
	class Type1_PR_FLOAT_PM1D_IPIt : public UTL_PROPERTY_FLOAT_PM1D {
		const Core::InstrumentTypeInfo &_typeInfo;
	public:
		Type1_PR_FLOAT_PM1D_IPIt (const Core::InstrumentTypeInfo &typI, int id, int desc) : 
			UTL_PROPERTY_FLOAT_PM1D (id, (UTL_PROPERTY_DESCRIPTION)desc, calcNumRsrcs(typI),0),
			_typeInfo(typI) {
		}

		void Write (const utl_IPinML &ipins, const FloatM1D& sv) { 
			for(utl_IPinMLIter ip(ipins.Begin()); !ip.End(); ++ip) {
				// No sv access, simply test IPinML iteration speed.
				int hwval = ip->GetTesterBusResourceItem().getRsrcNum();
				GPerf.testDataTbl[hwval] = hwval;
				GPerf.tag();
			}
		}

		void Read (const utl_IPinML &ipins, FloatM1D& sv) { 
			for(utl_IPinMLIter ip(ipins.Begin()); !ip.End(); ++ip) {
				// No sv access, simply test IPinML iteration speed.
				/*int hwval =*/ GPerf.testDataTbl[ip->GetTesterBusResourceItem().getRsrcNum()];
				GPerf.tag();
			}
		}

		void GetConstraints (double& mini, double& maxi) const {
			mini = -10.0; 
			maxi = 10.0; 
		}
	};

	// ##### FLOAT PM1D IPVIt #####  IPinML iter, Value direct access 
	class Type1_PR_FLOAT_PM1D_IPVIt : public UTL_PROPERTY_FLOAT_PM1D {
		const Core::InstrumentTypeInfo &_typeInfo;
	public:
		Type1_PR_FLOAT_PM1D_IPVIt (const Core::InstrumentTypeInfo &typI, int id, int desc) : 
			UTL_PROPERTY_FLOAT_PM1D (id, (UTL_PROPERTY_DESCRIPTION)desc, calcNumRsrcs(typI),0),
			_typeInfo(typI) {
		}

		void Write (const utl_IPinML &ipins, const FloatM1D& sv) { 
			for(utl_IPinMLIter ip(ipins.Begin()); !ip.End(); ++ip) {
				GPerf.testDataTbl[ip->GetTesterBusResourceItem().getRsrcNum()] = sv[ip->GetSite()][ip->GetPinIndex()];
				GPerf.tag();
			}
		}

		void Read (const utl_IPinML &ipins, FloatM1D& sv) { 
			for(utl_IPinMLIter ip(ipins.Begin()); !ip.End(); ++ip) {
				sv[ip->GetSite()][ip->GetPinIndex()] = GPerf.testDataTbl[ip->GetTesterBusResourceItem().getRsrcNum()];
				GPerf.tag();
			}
		}

		void GetConstraints (double& mini, double& maxi) const {
			mini = -10.0; 
			maxi = 10.0; 
		}
	};

	// ##### FLOAT PM1D SVIt #####  IPinML iter, SV iter access 
	class Type1_PR_FLOAT_PM1D_SVIt : public UTL_PROPERTY_FLOAT_PM1D {
		const Core::InstrumentTypeInfo &_typeInfo;
	public:
		Type1_PR_FLOAT_PM1D_SVIt (const Core::InstrumentTypeInfo &typI, int id, int desc) : 
			UTL_PROPERTY_FLOAT_PM1D (id, (UTL_PROPERTY_DESCRIPTION)desc, calcNumRsrcs(typI),0),
			_typeInfo(typI) {
		}

		void Write (const utl_IPinML &ipins, const FloatM1D& sv) { 
			utl_IPinMLIter ip;
			utl_IRFloatM1DIter iv(sv, ip);
			for(ip = ipins.Begin(); !ip.End(); ip++) { 
				GPerf.testDataTbl[ip->GetTesterBusResourceItem().getRsrcNum()] = *iv;
				GPerf.tag();
			}
		}

		void Read (const utl_IPinML &ipins, FloatM1D& sv) { 
			Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
			utl_IPinMLIter ip;
			utl_IRWFloatM1DIter iv(sv, ip);
			for(ip = ipins.Begin(); !ip.End(); ip++) { 
				*iv = GPerf.testDataTbl[ip->GetTesterBusResourceItem().getRsrcNum()];
				if (UTL_GPerf::svReadDlyTime > 0)
					hwc.usDelay().wait(UTL_GPerf::svReadDlyTime); // Do a small delay to assure threads overlay one another.
				GPerf.tag();
			}
		}

		void GetConstraints (double& mini, double& maxi) const {
			mini = -10.0; 
			maxi = 10.0; 
		}
	};

	// ##### FLOAT PM1D SVCIt #####  IPinML iter, SV iter and Cache access 
	class Type1_PR_FLOAT_PM1D_SVCIt : public UTL_PROPERTY_FLOAT_PM1D {
		const Core::InstrumentTypeInfo &_typeInfo;
	public:
		Type1_PR_FLOAT_PM1D_SVCIt (const Core::InstrumentTypeInfo &typI, int id, int desc) : 
			UTL_PROPERTY_FLOAT_PM1D (id, (UTL_PROPERTY_DESCRIPTION)desc, calcNumRsrcs(typI), 0),
			_typeInfo(typI) {
		}

		void Write (const utl_IPinML &ipins, const FloatM1D& sv) { 
			utl_IPinMLIter ip;
			utl_IRFloatM1DIter iv(sv, ip);
			for(ip = ipins.Begin(); !ip.End() ; ip++) { 
				GPerf.testDataTbl[ip->GetTesterBusResourceItem().getRsrcNum()] = *iv;
				SetCache((*ip).GetInstance(), *iv); 
				GPerf.tag();
			} 
		}

		void Read (const utl_IPinML &ipins, FloatM1D& sv) { 
			utl_IPinMLIter ip;
			utl_IRWFloatM1DIter iv(sv, ip);
			for(ip = ipins.Begin(); !ip.End(); ip++) {
				*iv = GetCache((*ip).GetInstance()); 
				GPerf.tag();
			}
		}

		void GetConstraints (const utl_IPinML &ipins, FloatM1D& mini, FloatM1D& maxi) const { 
			double v = 10.0;
			utl_IPinMLIter ip;
			utl_IRWFloatM1DIter imini (mini, ip);
			utl_IRWFloatM1DIter imaxi (maxi, ip);
			for(ip = ipins.Begin(); !ip.End(); ip++) {
				*imini = -v; 
				*imaxi = v; 
				v += 1.0;
			}
		}

		void GetConstraints (int hardware_type, double& mini, double& maxi) const
		{
			mini = -14.0;
			maxi = 14.0;
		}
	};

	// ##### FLOAT PM2D SVIt #####  IPinML iter, SV iter access with 2D SV
	class Type1_PR_FLOAT_PM2D_SVIt : public UTL_PROPERTY_FLOAT_PM2D {
		const Core::InstrumentTypeInfo &_typeInfo;
	public:
		Type1_PR_FLOAT_PM2D_SVIt (const Core::InstrumentTypeInfo &typI, int id, int desc) : 
			UTL_PROPERTY_FLOAT_PM2D (id, (UTL_PROPERTY_DESCRIPTION)desc),
			_typeInfo(typI) {
		}

		void Write (const utl_IPinML &ipins, const FloatM2D& sv) { 
			for(utl_IPinMLIter ip(ipins.Begin()); !ip.End(); ++ip) {
				// TODO: FloatS2D11[(*i).GetInstance()-1] = sv[(*i).GetSite()][(*i).GetPinIndex()]; 
				GPerf.tag();
			}
		}

		void Read (const utl_IPinML &ipins, FloatM2D& sv) { 
			for(utl_IPinMLIter ip(ipins.Begin()); !ip.End(); ++ip) {
				// TODO: sv[(*i).GetSite()][(*i).GetPinIndex()] = FloatS2D11[(*i).GetInstance()-1]; 
				GPerf.tag();
			}
		}

		void GetConstraints (double& mini, double& maxi) const {
			mini = -10.0; 
			maxi = 10.0; 
		}
	};

	// ***************************************************************************** 
	const double t1_hwlsb(8.0/16384);
	class Type1_PR_FLOAT_PM1D_HWVal : public UTL_PROPERTY_FLOAT_PM1D {
		const Core::InstrumentTypeInfo &_typeInfo;
		const int funcNum;
	    const double minLimit;
	    const double maxLimit;
	    UTL_SERIALIZE_CRITERIA ValueCriteria;

		unsigned int convertVoltToHex(double vval) {
			return (unsigned int)(vval/t1_hwlsb); 
		}
		double convertHexToVolt(unsigned int hwval) {
			return hwval * t1_hwlsb; 
		}

	public:
		enum Type1_FloatCriteriaId {
			CRITERIA_ID_FLOAT_VALUE
		};

		Type1_PR_FLOAT_PM1D_HWVal (const Core::InstrumentTypeInfo &typI, int id, int fn, int desc) : 
			UTL_PROPERTY_FLOAT_PM1D (id, (UTL_PROPERTY_DESCRIPTION)desc, calcNumRsrcs(typI), 0),
			_typeInfo(typI), funcNum(fn), minLimit(-1.1), maxLimit(5.6) {
			ValueCriteria.AddDouble(CRITERIA_ID_FLOAT_VALUE, UTL_CRITERION_SCALAR);
		}

		void Write(const utl_IPinML& pins, const FloatM1D& value) {
			UTL_SERIALIZER serializer (pins, ValueCriteria);
			serializer.SetDouble(CRITERIA_ID_FLOAT_VALUE, value);
			UTL_SERIALIZER_PHX_ITER iter(serializer, true);
			for (iter.Begin(); !iter.End(); ++iter) {
				Core::Register &reg(iter.GetRegister());
				double val(iter.GetNewDoubleValue(CRITERIA_ID_FLOAT_VALUE));
				reg.write(funcNum, convertVoltToHex(val));
				GPerf.tag();
			}
		}

		void Read(const utl_IPinML& pins, FloatM1D& value) {
			std::map <int, unsigned> resultmap;
			Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
			Core::DmaAccessBuffer dmabuff(hwc.getRegister(), pins.GetNumSRecs());
			for (Core::SegmentRsrcIter segiter(pins.GetFilteredTesterBusResource()); !segiter.atEnd(); ++segiter) {
				for (Core::RsrcItemIter rsrciter(*segiter); !rsrciter.atEnd(); ++rsrciter) {
					dmabuff.setResource(*rsrciter);
					dmabuff.postRead(funcNum, resultmap[rsrciter.getIterId()]);
				}
				dmabuff.doDma();
				dmabuff.clear();
			}

			utl_IPinMLIter pinIter;
			utl_IRWFloatM1DIter valueIter(value, pinIter);
			unsigned rawresult;
			for (pinIter = pins.Begin(); !pinIter.End(); ++pinIter) {
				rawresult = resultmap[(*pinIter).GetTesterBusResourceItem().getRsrcNum()];
				if (rawresult == UTL_VOID_VALUE)
					*valueIter = UTL_VOID_VALUE;
				else
					*valueIter = convertHexToVolt(rawresult & 0xFFFF);
				GPerf.tag();
			}
		}

		void GetConstraints (const utl_IPinML& p, FloatM1D& min, FloatM1D& max) const {
			UTL::SITE site = UTL_SiteInfo::GetFirstActiveSite();
			GetConstraints(min[site][0], max[site][0]);
		}

		void GetConstraints(int hardware_type_id, FloatS& min, FloatS& max) const {
			GetConstraints((double&)min,(double&)max);
		}
		void GetConstraints(double &min, double &max) const {
			max = maxLimit;
			min = minLimit;
		}
	};

	// ##### FLOAT PM2D_HW #####  IPinML iter, HW type access with 2D SV
	class Type1_PR_FLOAT_PM2D_HW : public UTL_PROPERTY_FLOAT_PM2D {
		const Core::InstrumentTypeInfo &_typeInfo;
	public:
		Type1_PR_FLOAT_PM2D_HW (const Core::InstrumentTypeInfo &typI, int id, int desc) : 
			UTL_PROPERTY_FLOAT_PM2D (id, (UTL_PROPERTY_DESCRIPTION)desc),
			_typeInfo(typI) {
		}

		void Write (const utl_IPinML &ipins, const FloatM2D& sv) { 
			for(utl_IPinMLIter ip(ipins.Begin()); !ip.End(); ++ip) {
				// xxxx
				GPerf.tag();
			}
		}

		void Read (const utl_IPinML &ipins, FloatM2D& sv) { 
#ifdef CheckSV_Swap            
            double *iPtr(0), *oPtr(0), *pDmy(0);
            {
                FloatS2DRef dataRef(sv[SITE_1]); // Site 1 always exists.
                dataRef.GetPointers(iPtr, pDmy);
            }
#endif
            utl_IPinMLIter piter;
            double *stptr, *spptr, *s1Ptr(0);
            int points = sv.GetSize(1);

            for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter) {
                // Get the pointers to the S2D result for the current site:
                FloatS2DRef dataRef(sv[*siter]);
                dataRef.GetPointers(stptr, spptr);
                if (*siter == SITE_1) s1Ptr = stptr;

                // Freeze here momentarily to help assure we have some thread overlap in the FloatS2DRef 
                Cosmos::MicroSecDelay::wait(500);

                // Fill in the channel data for the current site:
                for(piter = ipins.Begin(*siter); !piter.End(); piter++) {
                    double *dest = stptr + points * piter->GetPinIndex();
                    unsigned long long basePat(pthread_self());
                    basePat <<= 32;
                    basePat |= piter->GetBoardSlot()    << 24;
                    basePat |= piter->GetBoardChannel() << 16;
                    basePat |= *siter << 10;
                    for(int i(0); i < points; ++i, ++dest) 
                        *dest = (double) ((basePat + i) & 0x000fffffffffffffLL);

                    GPerf.tag();
                }
            }
#ifdef CheckSV_Swap            
            {
                FloatS2DRef dataRef(sv[SITE_1]); // Site 1 always exists.
                dataRef.GetPointers(oPtr, pDmy);
            }
            if (iPtr != oPtr || iPtr != s1Ptr)  // Use HWContext COut to assure each thread prints on separate lines.
                Core::HWContext::getCurrentThreadHWContext().getCOut()
                    <<pthread_self()<<" Structured variable data moved during thread execution."
                    <<" InPtr="<<iPtr<<" S1Dat="<<s1Ptr<<" OutPtr="<<oPtr
                    <<" Rsrcs:"<<ipins.GetFilteredTesterBusResource()
                    <<std::endl;
#endif
        }

		void GetConstraints (double& mini, double& maxi) const {
			mini = -10.0; 
			maxi = 10.0; 
		}
	};

	// ***************************************************************************** 
	class Type1_PR_FLOAT_PM1D_UTErr : public UTL_PROPERTY_FLOAT_PM1D {
		const Core::InstrumentTypeInfo &_typeInfo;
		double errCode;

	public:
		Type1_PR_FLOAT_PM1D_UTErr (const Core::InstrumentTypeInfo &typI, int id, int desc) : 
			UTL_PROPERTY_FLOAT_PM1D (id, (UTL_PROPERTY_DESCRIPTION)desc, calcNumRsrcs(typI), 0),
			_typeInfo(typI), errCode(-5) {
		}

		void Write(const utl_IPinML& pins, const FloatM1D& value) {
			utl_IPinMLIter pinIter;
			utl_IRFloatM1DIter valueIter(value, pinIter);
			for (pinIter = pins.Begin(); !pinIter.End(); ++pinIter) {
				double val(*valueIter);
				errCode = val;
				if (errCode < -1.0) //Working signature.
					UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Type1:Triggering err in threaded pin write loop",
									*((const utl_PinSRec*)pinIter),
									"ThreadId", IntS(pthread_self()),
									"Value", FloatS(val),
									__FILE__, __LINE__);

				else if (errCode > 1.0) //Working signature.
					UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "Type1:Triggering err in threaded pin write loop",
									UTL_GetPinMLFromPgid((*pinIter).GetPgid()), SITE_1,
									"ThreadId", IntS(pthread_self()),
									__FILE__, __LINE__);
			}
		}

		void Read(const utl_IPinML& pins, FloatM1D& value) {
			utl_IPinMLIter pinIter;
			utl_IRWFloatM1DIter valueIter(value, pinIter);

			for (pinIter = pins.Begin(); !pinIter.End(); ++pinIter) {
				*valueIter = errCode;

				if (errCode < -1.0) //Working signature.
					UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Type1:Triggering err in threaded pin read loop",
									*((const utl_PinSRec*)pinIter),
									"ThreadId", IntS(pthread_self()),
									__FILE__, __LINE__);

				else if (errCode > 1.0) //Working signature.
					UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "Type1:Triggering err in threaded pin read loop",
									*propMgr->GetCurrentPins(), NO_SITES,
									"ThreadId", IntS(pthread_self()),
									__FILE__, __LINE__);

				else //Trigger crash.
					UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "Type1:Triggering err in threaded pin read loop",
									*propMgr->GetCurrentPins(), NO_SITES,
									VIConnectPathS((VI_CONNECT_PATH) VI_DISCONNECTED),
									__FILE__, __LINE__);
			}
		}

		void GetConstraints (const utl_IPinML& p, FloatM1D& min, FloatM1D& max) const {
			UTL::SITE site = UTL_SiteInfo::GetFirstActiveSite();
			GetConstraints(min[site][0], max[site][0]);
		}
		void GetConstraints(int hardware_type_id, FloatS& min, FloatS& max) const {
			GetConstraints((double&)min,(double&)max);
		}
		void GetConstraints(double &min, double &max) const {
			max = +40.0;
			min = -40.0;
		}
	};

	// ***************************************************************************** 
	// ***************************************************************************** 
    std::string instrName("PD1");
	Type1_DRIVER::Type1_DRIVER(): 
		UTL_DRIVER(Type1_NAME, Type1_GENERIC_NAME, Type1_VERSION, UTL_DRIVER_TYPE_PHYSICAL), _typeInfo(0) {
		HWType	= RegisterHardwareType(instrName.c_str());
		std::cout<<"Type1 Driver: instanciated.  HWType id="<<HWType<<" overloading: "<<instrName<<std::endl;
	}

	void Type1_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload) {

		Core::Resource myRsrcs(instrName);
		if (myRsrcs.empty()) {
			std::cout<<" **** Type1 GPerf driver: Did not find any "<<instrName<<" resources: "<<myRsrcs<<std::endl;
			return;
		}
		if (!myRsrcs.isSimMode()) {
			std::cout<<" **** Type1 GPerf driver: On readHW testHarness not usable: "<<myRsrcs<<std::endl;
			return;
		}

		// Piggyback with Pixel driver setup, DMDx system.
		const Core::InstrumentInfo &firstBrd(myRsrcs.getFirstResourceItem().getInstrInfo());
		_typeInfo = &firstBrd.getTypeInfo();

		UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, _typeInfo->getTypeName().c_str());
	}

	void Type1_DRIVER::Initialize(UTL_DRIVER_MODE driver_mode ) {
		std::cout<<"Type1 Driver: Initialized, Mode="<<driver_mode
				 <<" TypeInfo="<<_typeInfo->getTypeName()
				 <<" active on "<<_typeInfo->getInstrumentList().size()<<" boards."
				 <<std::endl;

        // Create dummy registers for simulation access.
        enum { PERF_REG0 = 0x1ff0, PERF_REG1 = 0x1ff4, PERF_REG2 = 0x1ff8, PERF_REG3 = 0x1ffC };
		Core::Resource myRsrcs(instrName);
        if (myRsrcs.any()) {
            Phoenix::CpiRegBus *rbus(dynamic_cast<Phoenix::CpiRegBus*>(&myRsrcs.getFirstResourceItem().getRegisterBus()));
            if (rbus) {
                std::stringstream rlist;
                rlist<<"0-"<<(rbus->getRsrcId().getMask().last()-rbus->getRsrcId().getMask().first());
                XDB::RegisterTable *tmpRegs(new XDB::RegisterTable("MTPerf_Regs"));
                tmpRegs->add(new LTXC::XDB::RegisterInfo("PERF_TST0", PERF_REG0, rlist.str().c_str(), 0xffffffffL));
                tmpRegs->add(new LTXC::XDB::RegisterInfo("PERF_TST1", PERF_REG1, rlist.str().c_str(), 0xffffffffL));
                tmpRegs->add(new LTXC::XDB::RegisterInfo("PERF_TST2", PERF_REG2, rlist.str().c_str(), 0xffffffffL));
                tmpRegs->add(new LTXC::XDB::RegisterInfo("PERF_TST3", PERF_REG3, rlist.str().c_str(), 0xffffffffL));
                for(Core::SegmentRsrcIter sItr(myRsrcs); !sItr.atEnd(); ++sItr) {
                    rbus = dynamic_cast<Phoenix::CpiRegBus*>(&sItr.getRegisterBus());
                    if (rbus) {
                        rbus->mergeRegTable(*tmpRegs); // This sets up simulation support.
                        std::cout<<"appended register to bus:"<<rbus->getName()<<std::endl;
                    }
                }
            }
        }

        //RegisterProperty(new Type1_PR_CACHE_STATE (*_typeInfo, *new TYPE1_CACHE_INDEXER(*_typeInfo)));

		// Non-threaded interfaces
		RegisterProperty(new Type1_PR_FLOAT_PM1D_Noop (*_typeInfo, UTL_GPerf::PR_PM1D_Noop,  UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE));
		RegisterProperty(new Type1_PR_FLOAT_PM1D_TOnly(*_typeInfo, UTL_GPerf::PR_PM1D_TOnly, UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE));
		RegisterProperty(new Type1_PR_FLOAT_PM1D_TOnly(*_typeInfo, UTL_GPerf::PR_PM1D_TOval, UTL_PROPERTY_WITHOUT_CACHE));
		RegisterProperty(new Type1_PR_FLOAT_PM1D_RIt  (*_typeInfo, UTL_GPerf::PR_PM1D_RIt,   UTL_PROPERTY_NORMAL));
		RegisterProperty(new Type1_PR_FLOAT_PM1D_IPIt (*_typeInfo, UTL_GPerf::PR_PM1D_IPIt,  UTL_PROPERTY_NORMAL));
		RegisterProperty(new Type1_PR_FLOAT_PM1D_IPVIt(*_typeInfo, UTL_GPerf::PR_PM1D_IPVIt, UTL_PROPERTY_NORMAL));
		RegisterProperty(new Type1_PR_FLOAT_PM1D_SVIt (*_typeInfo, UTL_GPerf::PR_PM1D_SVIt,  UTL_PROPERTY_NORMAL));
		RegisterProperty(new Type1_PR_FLOAT_PM1D_SVCIt(*_typeInfo, UTL_GPerf::PR_PM1D_SVCIt, UTL_PROPERTY_NORMAL));
		RegisterProperty(new Type1_PR_FLOAT_PM2D_SVIt (*_typeInfo, UTL_GPerf::PR_PM2D_SVIt,  UTL_PROPERTY_NORMAL));
		RegisterProperty(new Type1_PR_FLOAT_PM1D_HWVal(*_typeInfo, UTL_GPerf::PR_PM1D_HV1, PERF_REG0, UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE));
		RegisterProperty(new Type1_PR_FLOAT_PM1D_HWVal(*_typeInfo, UTL_GPerf::PR_PM1D_HV2, PERF_REG1, UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE));
		RegisterProperty(new Type1_PR_FLOAT_PM1D_HWVal(*_typeInfo, UTL_GPerf::PR_PM1D_HV3, PERF_REG2, UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE));
		RegisterProperty(new Type1_PR_FLOAT_PM2D_HW   (*_typeInfo, UTL_GPerf::PR_PM2D_HV , UTL_PROPERTY_WITHOUT_CACHE));

		// Threaded interfaces
		RegisterProperty(new Type1_PR_FLOAT_PM1D_Noop (*_typeInfo, UTL_GPerf::PR_TPM1D_Noop,  UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_THREAD_BACKGROUND));
		RegisterProperty(new Type1_PR_FLOAT_PM1D_TOnly(*_typeInfo, UTL_GPerf::PR_TPM1D_TOnly, UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_THREAD_BACKGROUND));
		RegisterProperty(new Type1_PR_FLOAT_PM1D_TOnly(*_typeInfo, UTL_GPerf::PR_TPM1D_TOval, UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_THREAD_BACKGROUND));
		RegisterProperty(new Type1_PR_FLOAT_PM1D_RIt  (*_typeInfo, UTL_GPerf::PR_TPM1D_RIt,   UTL_PROPERTY_NORMAL | UTL_PROPERTY_THREAD_SAFE));
		RegisterProperty(new Type1_PR_FLOAT_PM1D_IPIt (*_typeInfo, UTL_GPerf::PR_TPM1D_IPIt,  UTL_PROPERTY_NORMAL | UTL_PROPERTY_THREAD_SAFE));
		RegisterProperty(new Type1_PR_FLOAT_PM1D_IPVIt(*_typeInfo, UTL_GPerf::PR_TPM1D_IPVIt, UTL_PROPERTY_NORMAL | UTL_PROPERTY_THREAD_SAFE));
		RegisterProperty(new Type1_PR_FLOAT_PM1D_SVIt (*_typeInfo, UTL_GPerf::PR_TPM1D_SVIt,  UTL_PROPERTY_NORMAL | UTL_PROPERTY_THREAD_SAFE));
		RegisterProperty(new Type1_PR_FLOAT_PM1D_SVCIt(*_typeInfo, UTL_GPerf::PR_TPM1D_SVCIt, UTL_PROPERTY_NORMAL | UTL_PROPERTY_THREAD_SAFE));
		RegisterProperty(new Type1_PR_FLOAT_PM2D_SVIt (*_typeInfo, UTL_GPerf::PR_TPM2D_SVIt,  UTL_PROPERTY_NORMAL | UTL_PROPERTY_THREAD_SAFE));
		RegisterProperty(new Type1_PR_FLOAT_PM1D_HWVal(*_typeInfo, UTL_GPerf::PR_TPM1D_HV1, PERF_REG0, UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_THREAD_SAFE));
		RegisterProperty(new Type1_PR_FLOAT_PM1D_HWVal(*_typeInfo, UTL_GPerf::PR_TPM1D_HV2, PERF_REG1, UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_THREAD_SAFE));
		RegisterProperty(new Type1_PR_FLOAT_PM1D_HWVal(*_typeInfo, UTL_GPerf::PR_TPM1D_HV3, PERF_REG2, UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_THREAD_SAFE));
		RegisterProperty(new Type1_PR_FLOAT_PM1D_UTErr(*_typeInfo, UTL_GPerf::PR_TPM1D_UTErr, UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_THREAD_SAFE));

        // Register as Thread-safe Background to trigger as many threads as possible for worst-case SV access.
		// FIXME: RegisterProperty(new Type1_PR_FLOAT_PM2D_HW   (*_typeInfo, UTL_GPerf::PR_TPM2D_HV , UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_THREAD_READ_BACKGROUND));

        // FIXME: Background mode is worst-case but with current SV bug this can trigger crashes / process aborts.
        // Do normal thread-safe so will stay inCPU bound limit.  NOTE: On 16 core system this may crash anyway.
        RegisterProperty(new Type1_PR_FLOAT_PM2D_HW   (*_typeInfo, UTL_GPerf::PR_TPM2D_HV , UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_THREAD_SAFE));

		RegisterProperty(new Type1_PR_FLOAT_PM1D_HWVal(*_typeInfo, UTL_GPerf::PR_TPM1D_HVCache, PERF_REG0, UTL_PROPERTY_NORMAL | UTL_PROPERTY_THREAD_SAFE));
		RegisterProperty(new Type1_PR_FLOAT_PM1D_HWVal(*_typeInfo, UTL_GPerf::PR_TPM1D_HVNCach, PERF_REG0, UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_THREAD_SAFE));
		RegisterProperty(new Type1_PR_FLOAT_PM1D_HWVal(*_typeInfo, UTL_GPerf::PR_TPM1D_HVNC_BW, PERF_REG0, UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_THREAD_WRITE_BACKGROUND));
		RegisterProperty(new Type1_PR_FLOAT_PM1D_HWVal(*_typeInfo, UTL_GPerf::PR_TPM1D_HVNC_BR, PERF_REG0, UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_THREAD_READ_BACKGROUND));
		RegisterProperty(new Type1_PR_FLOAT_PM1D_HWVal(*_typeInfo, UTL_GPerf::PR_TPM1D_HVNC_BT, PERF_REG0, UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_THREAD_BACKGROUND));

		RegisterProperty(new Type1_PR_EnumA_PM1D_TOnly(*_typeInfo, UTL_GPerf::PR_PM1D_EnumA,  UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE));
		RegisterProperty(new Type1_PR_EnumA_PM1D_TOnly(*_typeInfo, UTL_GPerf::PR_TPM1D_EnumA, UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_THREAD_BACKGROUND));
	}
};

extern "C" UTL_DRIVER* get_type1_driver_instance()
{
	static Type1_DRIVER* Type1Driver = new Type1_DRIVER(); // Compiler will make this a thread safe 1-time execution.
	propMgr = Type1Driver->GetPropertyManager();
	return Type1Driver;
}

