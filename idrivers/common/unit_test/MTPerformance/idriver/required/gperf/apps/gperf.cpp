#include "gperf.h"
#include "target_name.h"

UTL_GPerf GPerf; // Global instance of the gperf interface.

using namespace LTXC;

namespace {  // The GPerf generic driver is private.

	int _propId(-1);
	const	char *GPerf_NAME	 =	"gperf";
	const	char *GPerf_VERSION = 	BUILD_ID;

	class LclResults : public UTL_GPerf::PerfResults {
		Cosmos::Mutex _mutex;
		Cosmos::AtomicCounter _counter;
		typedef std::map<pthread_t,Cosmos::AutoInt> ThreadCounter;
		ThreadCounter _ctbl;

	public:
		LclResults(): _mutex(__FILE__) {}
		~LclResults() {}

		void init() {
			Cosmos::Mutex::Lock lock(_mutex);
			_counter = 0;  // 32_to_64_porting
			//_counter = Cosmos::AtomicCounter(0);
			_ctbl.clear();
			_count = 0;
			_tbl.clear();
		}

		void tag(bool thrd) {
			_counter.inc();
			Cosmos::Mutex::Lock lock(_mutex);
			_ctbl[pthread_self()]++;
		}

		const PerfResults &rollupResults() {
			Cosmos::Mutex::Lock lock(_mutex);
			_count = _counter.get();
			_tbl.resize(_ctbl.size());
			int i(0);
			for(ThreadCounter::const_iterator itr(_ctbl.begin()), etr(_ctbl.end()); itr != etr; ++itr, ++i)
				_tbl[i] = itr->second;

			return *this;
		}

	private:
		LclResults(const LclResults&);
		LclResults &operator=(const LclResults&);
	};
	LclResults _lclResults;

	class GPerf_DRIVER : public UTL_DRIVER {
	public:
		// constructor creates single object 
		GPerf_DRIVER() : UTL_DRIVER( GPerf_NAME, GPerf_VERSION, UTL_DRIVER_TYPE_GENERIC_APPS ) {}
  
		// create and register resource and properties
		void Initialize( UTL_DRIVER_MODE driver_mode );
	};

	GPerf_DRIVER* GPerfDriver(0);
	UTL_PROPERTY_MANAGER* perfPM(NULL);

	void GPerf_DRIVER::Initialize( UTL_DRIVER_MODE driver_mode ) 
	{
		// Grow test-data table to max resource size.  It is static once this occurs so can be accessed in a thread-safe way.
		GPerf.testDataTbl.resize(Core::ResourceManager::Reference().getAllSystemResourceGroup().getMask().last());

		RegisterPropertyName(UTL_GPerf::PR_PM1D_Noop ,  "GPerf_FLOAT_PM1D_Noop",   "V", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
		RegisterPropertyName(UTL_GPerf::PR_PM1D_TOnly,  "GPerf_FLOAT_PM1D_TOnly",  "V", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
		RegisterPropertyName(UTL_GPerf::PR_PM1D_TOval,  "GPerf_FLOAT_PM1D_TOval",  "V", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
		RegisterPropertyName(UTL_GPerf::PR_PM1D_EnumA,  "GPerf_ENUMA_PM1D_TOnly",  "V", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D);
		RegisterPropertyName(UTL_GPerf::PR_PM1D_RIt  ,  "GPerf_FLOAT_PM1D_RIt",    "V", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
		RegisterPropertyName(UTL_GPerf::PR_PM1D_IPIt ,  "GPerf_FLOAT_PM1D_IPIt",   "V", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
		RegisterPropertyName(UTL_GPerf::PR_PM1D_IPVIt,  "GPerf_FLOAT_PM1D_IPVIt",  "V", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
		RegisterPropertyName(UTL_GPerf::PR_PM1D_SVIt ,  "GPerf_FLOAT_PM1D_SVIt",   "V", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
		RegisterPropertyName(UTL_GPerf::PR_PM1D_SVCIt,  "GPerf_FLOAT_PM1D_SVCIt",  "V", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
		RegisterPropertyName(UTL_GPerf::PR_PM2D_SVIt ,  "GPerf_FLOAT_PM2D_SVIt",   "V", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM2D);
		RegisterPropertyName(UTL_GPerf::PR_PM1D_HV1  ,  "GPerf_FLOAT_PM1D_HV1",    "V", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
		RegisterPropertyName(UTL_GPerf::PR_PM1D_HV2  ,  "GPerf_FLOAT_PM1D_HV2",    "V", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
		RegisterPropertyName(UTL_GPerf::PR_PM1D_HV3  ,  "GPerf_FLOAT_PM1D_HV3",    "V", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
		RegisterPropertyName(UTL_GPerf::PR_PM2D_HV   ,  "GPerf_FLOAT_PM2D_HV" ,    "V", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM2D);

		RegisterPropertyName(UTL_GPerf::PR_TPM1D_Noop , "GPerf_FLOAT_TPM1D_Noop",  "V", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
		RegisterPropertyName(UTL_GPerf::PR_TPM1D_TOnly, "GPerf_FLOAT_TPM1D_TOnly", "V", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
		RegisterPropertyName(UTL_GPerf::PR_TPM1D_TOval, "GPerf_FLOAT_TPM1D_TOval", "V", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
		RegisterPropertyName(UTL_GPerf::PR_TPM1D_EnumA, "GPerf_ENUMA_TPM1D_TOnly", "V", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D);
		RegisterPropertyName(UTL_GPerf::PR_TPM1D_RIt  , "GPerf_FLOAT_TPM1D_RIt",   "V", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
		RegisterPropertyName(UTL_GPerf::PR_TPM1D_IPIt , "GPerf_FLOAT_TPM1D_IPIt",  "V", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
		RegisterPropertyName(UTL_GPerf::PR_TPM1D_IPVIt, "GPerf_FLOAT_TPM1D_IPVIt", "V", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
		RegisterPropertyName(UTL_GPerf::PR_TPM1D_SVIt , "GPerf_FLOAT_TPM1D_SVIt",  "V", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
		RegisterPropertyName(UTL_GPerf::PR_TPM1D_SVCIt, "GPerf_FLOAT_TPM1D_SVCIt", "V", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
		RegisterPropertyName(UTL_GPerf::PR_TPM2D_SVIt , "GPerf_FLOAT_TPM2D_SVIt",  "V", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM2D);
		RegisterPropertyName(UTL_GPerf::PR_TPM1D_HV1  , "GPerf_FLOAT_TPM1D_HV1",   "V", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
		RegisterPropertyName(UTL_GPerf::PR_TPM1D_HV2  , "GPerf_FLOAT_TPM1D_HV2",   "V", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
		RegisterPropertyName(UTL_GPerf::PR_TPM1D_HV3  , "GPerf_FLOAT_TPM1D_HV3",   "V", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
		RegisterPropertyName(UTL_GPerf::PR_TPM1D_UTErr, "GPerf_FLOAT_TPM1D_UTErr", "V", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
		RegisterPropertyName(UTL_GPerf::PR_TPM2D_HV   , "GPerf_FLOAT_TPM2D_HV" ,   "V", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM2D);

		RegisterPropertyName(UTL_GPerf::PR_TPM1D_HVCache, "GPerf_FLOAT_TPM1D_HVCACHE", "V", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
		RegisterPropertyName(UTL_GPerf::PR_TPM1D_HVNCach, "GPerf_FLOAT_TPM1D_HVNCACH", "V", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
		RegisterPropertyName(UTL_GPerf::PR_TPM1D_HVNC_BW, "GPerf_FLOAT_TPM1D_HVNC_BW", "V", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
		RegisterPropertyName(UTL_GPerf::PR_TPM1D_HVNC_BR, "GPerf_FLOAT_TPM1D_HVNC_BR", "V", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
		RegisterPropertyName(UTL_GPerf::PR_TPM1D_HVNC_BT, "GPerf_FLOAT_TPM1D_HVNC_BT", "V", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);

		std::cout<<"GPerf Generic driver Initialize"<<std::endl;
		perfPM = this->GetPropertyManager();
	}
}

// ***************************************************************************** 
extern "C"
UTL_DRIVER* get_gperf_driver_instance()
{
	if (!GPerfDriver) GPerfDriver = new GPerf_DRIVER();
	return GPerfDriver;
}

UTL_GPerf::UTL_GPerf()
{
	std::cout<<"GPerf Generic driver loaded"<<std::endl;
}

UTL_GPerf::~UTL_GPerf()
{
	std::cout<<"GPerf Generic driver Disposed"<<std::endl;
}

void UTL_GPerf::init() {
	_lclResults.init();
}

void UTL_GPerf::tag(bool thrd) {
	_lclResults.tag(thrd);
}

const UTL_GPerf::PerfResults &UTL_GPerf::getResults() const {
	return _lclResults.rollupResults();
}


void UTL_GPerf::Dump (const PinML& p)
{
	perfPM->DumpProperty(std::cout, UTL_PROPERTY_DUMP_ALL, p);
}

//********************************************************************************

// READ
FloatM1D  UTL_GPerf::ReadPM1D_Noop  (const PinML& p) { FloatM1D v(p.GetNumPins()); perfPM->ReadProperty(UTL_GPerf::PR_PM1D_Noop,  p, v, UTL_VOID); return v; }
FloatM1D  UTL_GPerf::ReadPM1D_TOnly (const PinML& p) { FloatM1D v(p.GetNumPins()); perfPM->ReadProperty(UTL_GPerf::PR_PM1D_TOnly, p, v, UTL_VOID); return v; }
FloatM1D  UTL_GPerf::ReadPM1D_IPVIt (const PinML& p) { FloatM1D v(p.GetNumPins()); perfPM->ReadProperty(UTL_GPerf::PR_PM1D_IPVIt, p, v, UTL_VOID); return v; }
FloatM1D  UTL_GPerf::ReadPM1D_SVIt  (const PinML& p) { FloatM1D v(p.GetNumPins()); perfPM->ReadProperty(UTL_GPerf::PR_PM1D_SVIt,  p, v, UTL_VOID); return v; }
FloatM1D  UTL_GPerf::ReadPM1D_HV1   (const PinML& p) { FloatM1D v(p.GetNumPins()); perfPM->ReadProperty(UTL_GPerf::PR_PM1D_HV1,   p, v, UTL_VOID); return v; }
void      UTL_GPerf::ReadPM2D_HV    (const PinML& p, FloatM2D &rslt) { perfPM->ReadProperty(UTL_GPerf::PR_PM2D_HV,   p, rslt, UTL_VOID); }

FloatM1D  UTL_GPerf::ReadTPM1D_Noop (const PinML& p) { FloatM1D v(p.GetNumPins()); perfPM->ReadProperty(UTL_GPerf::PR_TPM1D_Noop,  p, v, UTL_VOID); return v; }
FloatM1D  UTL_GPerf::ReadTPM1D_TOnly(const PinML& p) { FloatM1D v(p.GetNumPins()); perfPM->ReadProperty(UTL_GPerf::PR_TPM1D_TOnly, p, v, UTL_VOID); return v; }
FloatM1D  UTL_GPerf::ReadTPM1D_IPVIt(const PinML& p) { FloatM1D v(p.GetNumPins()); perfPM->ReadProperty(UTL_GPerf::PR_TPM1D_IPVIt, p, v, UTL_VOID); return v; }
FloatM1D  UTL_GPerf::ReadTPM1D_SVIt (const PinML& p) { FloatM1D v(p.GetNumPins()); perfPM->ReadProperty(UTL_GPerf::PR_TPM1D_SVIt,  p, v, UTL_VOID); return v; }
FloatM1D  UTL_GPerf::ReadTPM1D_HV1  (const PinML& p) { FloatM1D v(p.GetNumPins()); perfPM->ReadProperty(UTL_GPerf::PR_TPM1D_HV1,   p, v, UTL_VOID); return v; }
FloatM1D  UTL_GPerf::ReadTPM1D_UTErr(const PinML& p) { FloatM1D v(p.GetNumPins()); perfPM->ReadProperty(UTL_GPerf::PR_TPM1D_UTErr, p, v, UTL_VOID); return v; }
void      UTL_GPerf::ReadTPM2D_HV   (const PinML& p, FloatM2D &rslt) { perfPM->ReadProperty(UTL_GPerf::PR_TPM2D_HV,   p, rslt, UTL_VOID); }

FloatM1D  UTL_GPerf::ReadTPM1D_HVNC_BW(const PinML& p) { FloatM1D v(p.GetNumPins()); perfPM->ReadProperty(UTL_GPerf::PR_TPM1D_HVNC_BW, p, v, UTL_VOID); return v; }
FloatM1D  UTL_GPerf::ReadTPM1D_HVNC_BR(const PinML& p) { FloatM1D v(p.GetNumPins()); perfPM->ReadProperty(UTL_GPerf::PR_TPM1D_HVNC_BR, p, v, UTL_VOID); return v; }
FloatM1D  UTL_GPerf::ReadTPM1D_HVNC_BT(const PinML& p) { FloatM1D v(p.GetNumPins()); perfPM->ReadProperty(UTL_GPerf::PR_TPM1D_HVNC_BT, p, v, UTL_VOID); return v; }

UTL_GPerf::GPerfEnumAM1D UTL_GPerf::ReadPM1D_EnumA (const PinML& p, const UTL_GPerf::GPerfEnumAM1D &sim) {
    UTL_GPerf::GPerfEnumAM1D v(p.GetNumPins()); perfPM->ReadProperty(UTL_GPerf::PR_PM1D_EnumA,  p, v, sim); return v; }
UTL_GPerf::GPerfEnumAM1D UTL_GPerf::ReadTPM1D_EnumA(const PinML& p, const UTL_GPerf::GPerfEnumAM1D &sim) {
    UTL_GPerf::GPerfEnumAM1D v(p.GetNumPins()); perfPM->ReadProperty(UTL_GPerf::PR_TPM1D_EnumA, p, v, sim); return v; }


// WRITE                                                    
void UTL_GPerf::Write   (const PinML& p, const FloatM& v)   { WritePM1D_SVIt(p, FloatM1D(p.GetNumPins(), v));                                                                }

void UTL_GPerf::WritePM1D_Noop  (const PinML& p, const FloatM1D& v) { perfPM->WriteProperty(UTL_GPerf::PR_PM1D_Noop,  p, v);  }
void UTL_GPerf::WritePM1D_TOnly (const PinML& p, const FloatM1D& v) { perfPM->WriteProperty(UTL_GPerf::PR_PM1D_TOnly, p, v);  }
void UTL_GPerf::WritePM1D_TOval (const PinML& p, const FloatM1D& v) { perfPM->WriteProperty(UTL_GPerf::PR_PM1D_TOval, p, v);  }
void UTL_GPerf::WritePM1D_RIt   (const PinML& p, const FloatM1D& v) { perfPM->WriteProperty(UTL_GPerf::PR_PM1D_RIt  , p, v);  }
void UTL_GPerf::WritePM1D_IPIt  (const PinML& p, const FloatM1D& v) { perfPM->WriteProperty(UTL_GPerf::PR_PM1D_IPIt , p, v);  }
void UTL_GPerf::WritePM1D_IPVIt (const PinML& p, const FloatM1D& v) { perfPM->WriteProperty(UTL_GPerf::PR_PM1D_IPVIt, p, v);  }
void UTL_GPerf::WritePM1D_SVIt  (const PinML& p, const FloatM1D& v) { perfPM->WriteProperty(UTL_GPerf::PR_PM1D_SVIt , p, v);  }


void UTL_GPerf::WritePM1D_HV1   (const PinML& p, const FloatM1D& v) { perfPM->WriteProperty(UTL_GPerf::PR_PM1D_HV1  , p, v);  }
void UTL_GPerf::WritePM1D_HV2   (const PinML& p, const FloatM1D& v) { perfPM->WriteProperty(UTL_GPerf::PR_PM1D_HV2  , p, v);  }
void UTL_GPerf::WritePM1D_HV3   (const PinML& p, const FloatM1D& v) { perfPM->WriteProperty(UTL_GPerf::PR_PM1D_HV3  , p, v);  }

void UTL_GPerf::WriteTPM1D_Noop (const PinML& p, const FloatM1D& v) { perfPM->WriteProperty(UTL_GPerf::PR_TPM1D_Noop,  p, v);  }
void UTL_GPerf::WriteTPM1D_TOnly(const PinML& p, const FloatM1D& v) { perfPM->WriteProperty(UTL_GPerf::PR_TPM1D_TOnly, p, v);  }
void UTL_GPerf::WriteTPM1D_TOval(const PinML& p, const FloatM1D& v) { perfPM->WriteProperty(UTL_GPerf::PR_TPM1D_TOnly, p, v);  }
void UTL_GPerf::WriteTPM1D_RIt  (const PinML& p, const FloatM1D& v) { perfPM->WriteProperty(UTL_GPerf::PR_TPM1D_RIt  , p, v);  }
void UTL_GPerf::WriteTPM1D_IPIt (const PinML& p, const FloatM1D& v) { perfPM->WriteProperty(UTL_GPerf::PR_TPM1D_IPIt , p, v);  }
void UTL_GPerf::WriteTPM1D_IPVIt(const PinML& p, const FloatM1D& v) { perfPM->WriteProperty(UTL_GPerf::PR_TPM1D_IPVIt, p, v);  }
void UTL_GPerf::WriteTPM1D_SVIt (const PinML& p, const FloatM1D& v) { perfPM->WriteProperty(UTL_GPerf::PR_TPM1D_SVIt , p, v);  }


void UTL_GPerf::WriteTPM1D_HV1  (const PinML& p, const FloatM1D& v) { perfPM->WriteProperty(UTL_GPerf::PR_TPM1D_HV1  , p, v);  }
void UTL_GPerf::WriteTPM1D_HV2  (const PinML& p, const FloatM1D& v) { perfPM->WriteProperty(UTL_GPerf::PR_TPM1D_HV2  , p, v);  }
void UTL_GPerf::WriteTPM1D_HV3  (const PinML& p, const FloatM1D& v) { perfPM->WriteProperty(UTL_GPerf::PR_TPM1D_HV3  , p, v);  }
void UTL_GPerf::WriteTPM1D_UTErr(const PinML& p, const FloatM1D& v) { perfPM->WriteProperty(UTL_GPerf::PR_TPM1D_UTErr, p, v);  }

void UTL_GPerf::WriteTPM1D_HVNC_BW(const PinML& p, const FloatM1D& v) { perfPM->WriteProperty(UTL_GPerf::PR_TPM1D_HVNC_BW, p, v);  }
void UTL_GPerf::WriteTPM1D_HVNC_BR(const PinML& p, const FloatM1D& v) { perfPM->WriteProperty(UTL_GPerf::PR_TPM1D_HVNC_BR, p, v);  }
void UTL_GPerf::WriteTPM1D_HVNC_BT(const PinML& p, const FloatM1D& v) { perfPM->WriteProperty(UTL_GPerf::PR_TPM1D_HVNC_BT, p, v);  }

void UTL_GPerf::WritePM1D_EnumA (const PinML& p, const GPerfEnumAM& v) { GPerfEnumAM1D aV(p.GetNumPins(), v); WritePM1D_EnumA (p, aV); }
void UTL_GPerf::WriteTPM1D_EnumA(const PinML& p, const GPerfEnumAM& v) { GPerfEnumAM1D aV(p.GetNumPins(), v); WriteTPM1D_EnumA(p, aV); }
void UTL_GPerf::WritePM1D_EnumA (const PinML& p, const GPerfEnumAM1D& v) { perfPM->WriteProperty(UTL_GPerf::PR_PM1D_EnumA,  p, v);  }
void UTL_GPerf::WriteTPM1D_EnumA(const PinML& p, const GPerfEnumAM1D& v) { perfPM->WriteProperty(UTL_GPerf::PR_TPM1D_EnumA, p, v);  }

// VALIDATE

//********************************************************************************

std::ostream &operator<<(std::ostream &str, const UTL_GPerf::PerfResults &rhs) {
	str<<rhs._count<<" ("<<rhs._tbl.size()<<")";
	if (!rhs._tbl.empty()) {
		const char *sep="[";
		for(int i(0); i<rhs._tbl.size(); ++i, sep=",")
			str<<sep<<rhs._tbl[i];
		str<<"]";
	}
	return str;
}

UTL_GPerf::PerfResults::PerfResults():
	_count(0) 
{
}

UTL_GPerf::PerfResults::PerfResults(const UTL_GPerf::PerfResults &rhs):
	_count(rhs._count), _tbl(rhs._tbl)
{
}

UTL_GPerf::PerfResults &UTL_GPerf::PerfResults::operator=(const UTL_GPerf::PerfResults &rhs)
{
	if (this != &rhs) {
		_count = rhs._count;
		_tbl   = rhs._tbl;
	}
	return *this;
}

