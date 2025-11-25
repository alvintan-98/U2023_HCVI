#include "UnisonDriver.h"

class UTL_GPerf
{
  public:
    enum CACHE_STATES {
        CACHE_STATE0,
        CACHE_STATE1,
        CACHE_STATE2
    };
    typedef EnumM1D<CACHE_STATES> CacheStateM1D;
	
	enum GPerf_PROPERY_ENUM {

        PR_CACHE_STATE,   // Cache state enum data type

		// Non-thread access
		PR_PM1D_Noop ,   // Noop write/read
		PR_PM1D_TOnly,   // Tag only, No pinloop, Noop write/read
		PR_PM1D_TOval,   // Tag only, with validation, No pinloop, Noop write/read
		PR_PM1D_RIt  ,   // Rsrc iter only
		PR_PM1D_IPIt ,   // IPinML iter only
		PR_PM1D_IPVIt,   // IPinML iter + SV value access (no SViter)
		PR_PM1D_SVIt ,   // SVIter+IPinML iter
		PR_PM1D_SVCIt,   // SVIter+IPinML iter + Cache access
		PR_PM2D_SVIt ,   // Same ase SVIt but with 2D SV.

		PR_PM1D_HV1  ,   // Same ase SVIt with HWVal1 access.
		PR_PM1D_HV2  ,   // Same ase SVIt with HWVal2 access.
		PR_PM1D_HV3  ,   // Same ase SVIt with HWVal3 access.
		PR_PM2D_HV   ,   // Same ase SVIt-2D with HWVal access.

		// Threaded access
		PR_TPM1D_Noop ,  // Noop write/read
		PR_TPM1D_TOnly,  // Tag only, No pinloop, Noop write/read
		PR_TPM1D_TOval,  // Tag only, with validation, No pinloop, Noop write/read
		PR_TPM1D_RIt,    // Rsrc iter only
		PR_TPM1D_IPIt,   // IPinML iter only
		PR_TPM1D_IPVIt,  // IPinML iter + SV value access (no SViter)
		PR_TPM1D_SVIt,   // SVIter+IPinML iter
		PR_TPM1D_SVCIt,  // SVIter+IPinML iter + Cache access
		PR_TPM2D_SVIt,   // Same ase SVIt but with 2D SV.
		PR_TPM1D_HV1 ,   // Same ase SVIt with HWVal1 access.
		PR_TPM1D_HV2 ,   // Same ase SVIt with HWVal2 access.
		PR_TPM1D_HV3 ,   // Same ase SVIt with HWVal3 access.
		PR_TPM2D_HV  ,   // Same ase SVIt-2D with HWVal access.
		PR_TPM1D_UTErr,  // Same ase SVIt with HWVal3 access, and throws an exception in each thread.

		PR_TPM1D_HVCache,  // Same ase SVIt with HWVal1 access, normal caching.
		PR_TPM1D_HVNCach,  // Same ase SVIt with HWVal1 access, no caching.
		PR_TPM1D_HVNC_BW,  // Same ase SVIt with HWVal1 access, no caching, background Write
		PR_TPM1D_HVNC_BR,  // Same ase SVIt with HWVal1 access, no caching, background Read
		PR_TPM1D_HVNC_BT,  // Same ase SVIt with HWVal1 access, no caching, background Task

		PR_PM1D_EnumA ,   // Enum type interface.
		PR_TPM1D_EnumA ,  // Enum type interface.

		LAST_PROP
	};
	enum { svReadDlyTime = 10 };

	UTL_GPerf();
	~UTL_GPerf();

	//*****************************************************
	std::vector<double> testDataTbl; // Indexed by Core::ResourceItem.getRsrcNum()

	class PerfResults {
	protected:
		int _count;
		std::vector<int> _tbl;
	public: 
		friend std::ostream &operator<<(std::ostream&, const PerfResults&);
		virtual ~PerfResults() {}
		PerfResults();
		PerfResults(const PerfResults&);
		PerfResults &operator=(const PerfResults&);

		int getCount(int i=-1) const { return ((i<0) ? _count : (i>=_tbl.size()) ? 0 : _tbl[i]); }
		int getNumThreads() const { return _tbl.size(); }
	};

    enum GPerf_EnumA_STATE
    {
        GPerf_EnumA_OFF,
        GPerf_EnumA_LOW,
        GPerf_EnumA_HIGH,
    };
    typedef EnumS<GPerf_EnumA_STATE>   GPerfEnumAS;
    typedef EnumM<GPerf_EnumA_STATE>   GPerfEnumAM;
    typedef EnumM1D<GPerf_EnumA_STATE> GPerfEnumAM1D;

	void init();
	void tag(bool thrd=false);
	const PerfResults &getResults() const;
	//*****************************************************

    void Dump (const PinML&);

    // READ

    UTL::FloatM1D ReadPM1D_Noop (const UTL::PinML&);
    UTL::FloatM1D ReadPM1D_TOnly(const UTL::PinML&);
    UTL::FloatM1D ReadPM1D_IPVIt(const UTL::PinML&); 
    UTL::FloatM1D ReadPM1D_SVIt (const UTL::PinML&);
    UTL::FloatM1D ReadPM1D_HV1  (const UTL::PinML&);    
    void ReadPM2D_HV (const UTL::PinML&, UTL::FloatM2D&);    

    UTL::FloatM1D ReadTPM1D_Noop (const UTL::PinML&);
    UTL::FloatM1D ReadTPM1D_TOnly(const UTL::PinML&);
    UTL::FloatM1D ReadTPM1D_IPVIt(const UTL::PinML&); 
    UTL::FloatM1D ReadTPM1D_SVIt (const UTL::PinML&);
    UTL::FloatM1D ReadTPM1D_HV1  (const UTL::PinML&);    
    UTL::FloatM1D ReadTPM1D_UTErr(const UTL::PinML&);    
    void ReadTPM2D_HV (const UTL::PinML&, UTL::FloatM2D&);    

    UTL::FloatM1D ReadTPM1D_HVNC_BW(const UTL::PinML&);    
    UTL::FloatM1D ReadTPM1D_HVNC_BR(const UTL::PinML&);    
    UTL::FloatM1D ReadTPM1D_HVNC_BT(const UTL::PinML&);    

    GPerfEnumAM1D ReadPM1D_EnumA  (const UTL::PinML&, const GPerfEnumAM1D &simV);
    GPerfEnumAM1D ReadTPM1D_EnumA (const UTL::PinML&, const GPerfEnumAM1D &simV);

    // GET

    // WRITE
    void Write (const UTL::PinML&, const UTL::FloatM&);

    void WritePM1D_Noop (const UTL::PinML&, const UTL::FloatM1D&);    
    void WritePM1D_TOnly(const UTL::PinML&, const UTL::FloatM1D&);    
    void WritePM1D_TOval(const UTL::PinML&, const UTL::FloatM1D&);    
    void WritePM1D_RIt  (const UTL::PinML&, const UTL::FloatM1D&);    
    void WritePM1D_IPIt (const UTL::PinML&, const UTL::FloatM1D&);    
    void WritePM1D_IPVIt(const UTL::PinML&, const UTL::FloatM1D&);    
    void WritePM1D_SVIt (const UTL::PinML&, const UTL::FloatM1D&);


    void WritePM1D_HV1  (const UTL::PinML&, const UTL::FloatM1D&);    
    void WritePM1D_HV2  (const UTL::PinML&, const UTL::FloatM1D&);    
    void WritePM1D_HV3  (const UTL::PinML&, const UTL::FloatM1D&);    

    void WriteTPM1D_Noop (const UTL::PinML&, const UTL::FloatM1D&);    
    void WriteTPM1D_TOnly(const UTL::PinML&, const UTL::FloatM1D&);    
    void WriteTPM1D_TOval(const UTL::PinML&, const UTL::FloatM1D&);    
    void WriteTPM1D_RIt  (const UTL::PinML&, const UTL::FloatM1D&);    
    void WriteTPM1D_IPIt (const UTL::PinML&, const UTL::FloatM1D&);    
    void WriteTPM1D_IPVIt(const UTL::PinML&, const UTL::FloatM1D&);    
    void WriteTPM1D_SVIt (const UTL::PinML&, const UTL::FloatM1D&);


    void WriteTPM1D_HV1  (const UTL::PinML&, const UTL::FloatM1D&);    
    void WriteTPM1D_HV2  (const UTL::PinML&, const UTL::FloatM1D&);    
    void WriteTPM1D_HV3  (const UTL::PinML&, const UTL::FloatM1D&);    
    void WriteTPM1D_UTErr(const UTL::PinML&, const UTL::FloatM1D&);    

    void WriteTPM1D_HVNC_BW(const UTL::PinML&, const UTL::FloatM1D&);    
    void WriteTPM1D_HVNC_BR(const UTL::PinML&, const UTL::FloatM1D&);    
    void WriteTPM1D_HVNC_BT(const UTL::PinML&, const UTL::FloatM1D&);    

    void WritePM1D_EnumA  (const UTL::PinML&, const GPerfEnumAM&);    
    void WritePM1D_EnumA  (const UTL::PinML&, const GPerfEnumAM1D&);
    void WriteTPM1D_EnumA (const UTL::PinML&, const GPerfEnumAM&);
    void WriteTPM1D_EnumA (const UTL::PinML&, const GPerfEnumAM1D&);

    // VALIDATE

 private: // Disallow copies of any kind.
	UTL_GPerf(const UTL_GPerf&);
	UTL_GPerf &operator=(const UTL_GPerf&);
};

extern UTL_GPerf GPerf;

