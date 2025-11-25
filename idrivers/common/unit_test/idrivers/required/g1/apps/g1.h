#include "UnisonDriver.h"

struct STRUCT_S : public UTL_GENERIC_STRUCT { int i; float f; bool b; };
enum ENUM_M1D { ENUM_VOID, ENUM1, ENUM2, ENUM3, ENUM4, ENUM5, ENUM6, ENUM7, ENUM8 };

struct RESULTS_STRUCT {int Res1, Res2;};
struct READ_RESULTS_STRUCT: public UTL_GENERIC_STRUCT_PER_DRIVER<RESULTS_STRUCT>
{
	int SetupPar1, SetupPar2;
	READ_RESULTS_STRUCT (int setup_par1, int setup_par2):     
    	SetupPar1(setup_par1), SetupPar2(setup_par2) {}
};

enum G1_PROPERY_ENUM {
    G1_PR_FS,
    G1_PR_FS1D,
    G1_PR_FS2D,
    G1_PR_FM,
    G1_PR_FM1D,
    G1_PR_FM2D,
    G1_PR_FPM1D,
    G1_PR_FPM2D,
    G1_PR_EFS,
    G1_PR_EFM,
    G1_PR_EFM1D,
    G1_PR_EFM2D,
    G1_PR_SS,
    G1_PR_SM,
    G1_PR_SM1D,
    G1_PR_SM2D,
    G1_PR_EM1D,
    G1_PR_PML,
    G1_PR_BS,
    G1_PR_ST,
    G1_PR_STP,
    G1_PR_FSE,
    G1_PR_FME,
    G1_PR_FM1DE,
    G1_PR_FM2DE,
    G1_PR_MTREPORT_ALL,
    G1_PR_MTREPORT_ONE,
    G1_PR_MT_ALL,
    G1_PR_RESULTS_PER_DRIVER,
    G1_PR_MUX_FPM1D,
    G1_PR_MUX_IPM1D,
    G1_PR_MUX_UPM1D,
    G1_PR_MUX_EPM1D,
    G1_PR_MUX_BPM1D,
    G1_PR_MUX_SPM1D
};

enum G1_GDT_PROPERTY_ENUM {
    G1_GDT_PR_FM,
    G1_GDT_PR_FPM1D,
    G1_GDT_PR_SM,
    G1_GDT_PR_SM1D
};

class UTL_G1
{
  public:
	UTL_G1();

    // READ
    UTL::FloatS            ReadS (); 
    UTL::FloatS1D          ReadS1D (); 
    UTL::FloatS2D          ReadS2D (); 
    UTL::FloatM            ReadM (); 
    UTL::FloatM1D          ReadM1D (); 
    UTL::FloatM2D          ReadM2D (); 
    UTL::FloatM1D          ReadPM1D (const UTL::PinML& p);                              
    UTL::FloatM1D          ReadPM1DSIM (const UTL::PinML& p, const FloatM1D& s);                              
    UTL::FloatM2D          ReadPM2D (const UTL::PinML& p);                              
    UTL::StringS           ReadSS (); 
    UTL::StringM           ReadSM (); 
    UTL::StringM1D         ReadSPM1D (const UTL::PinML& p);


    EnumM1D<ENUM_M1D> ReadEPM1D (const UTL::PinML& p); 
    UTL::BasicVar          ReadBS (); 
    void              ReadST (int& i, float& f, bool& b);
    void              ReadST (const UTL::PinML& p, int& i, float& f, bool& b);
    
    // GET
    UTL::FloatS            GetS (); 
    UTL::FloatS1D          GetS1D (); 
    UTL::FloatS2D          GetS2D (); 
    UTL::FloatM            GetM (); 
    UTL::FloatM1D          GetM1D (); 
    UTL::FloatM2D          GetM2D (); 
    UTL::FloatM1D          GetPM1D (const UTL::PinML& p);                              
    UTL::FloatM2D          GetPM2D (const UTL::PinML& p);                              
    UTL::StringS           GetSS ();


    UTL::StringM1D         GetSPM1D (const UTL::PinML& p);


    EnumM1D<ENUM_M1D> GetEPM1D (const UTL::PinML& p);

    UTL::IntM1D            GetIPM1D (const UTL::PinML& p);                              
    UTL::UnsignedM1D       GetUPM1D (const UTL::PinML& p);                              
    UTL::BoolM1D           GetBPM1D (const UTL::PinML& p);                              


    void              GetST (int& i, float& f, bool& b);
    void              GetST (const UTL::PinML& p, int& i, float& f, bool& b);
    
    // WRITE
    void Write (const UTL::FloatS& v); 
    void Write (const UTL::FloatS1D& v); 
    void Write (const UTL::FloatS2D& v); 
    void Write (const UTL::FloatM1D& v); 
    void Write (const UTL::FloatM2D& v); 
    void Write (const UTL::FloatM& v); 
    void Write (const UTL::PinML& p, const UTL::FloatM& v);
    void Write (const UTL::PinML& p, const UTL::FloatM1D& v);    
    void Write (const UTL::PinML& p, const UTL::FloatM2D& v);    
    void Write (const UTL::IntS& v);


    void Write (const UTL::StringS& v); 
    void Write (const UTL::StringM& v); 
    void Write (const UTL::PinML& p, const UTL::StringM1D& v);


    void Write (const UTL::PinML& p, const EnumM1D<ENUM_M1D>& v);

    void Write (const UTL::PinML& p, const UTL::IntM1D& v);    
    void Write (const UTL::PinML& p, const UTL::UnsignedM1D& v);    
    void Write (const UTL::PinML& p, const UTL::BoolM1D& v);    


    void Write (int i, float f, bool b); 
    void Write (const UTL::PinML& p, int i, float f, bool b); 
    
    // VALIDATE
    void Validate (const UTL::FloatS& v); 
    void Validate (const UTL::FloatS1D& v); 
    void Validate (const UTL::FloatS2D& v); 
    void Validate (const UTL::FloatM& v); 
    void Validate (const UTL::FloatM1D& v); 
    void Validate (const UTL::FloatM2D& v); 
    void Validate (const UTL::PinML& p, const UTL::FloatM1D& v);           
    void Validate (const UTL::PinML& p, const UTL::FloatM2D& v);


    void Validate (const UTL::PinML& p, const EnumM1D<ENUM_M1D>& v);


    
    // GET CONSTRAINTS
    void GetConstraints (UTL::FloatS& v1, UTL::FloatS& v2); 
    void GetConstraints (const UTL::PinML& p, UTL::FloatS1D& v1, UTL::FloatS1D& v2);
    void GetConstraints (int hardware_type, double& v1, double& v2);

	// Multithreading test APIs. 
    // MTAll - all drivers support MT. MTOne - one driver supports MT, the otherd don't.
    // The Report versions report the resource instances into the MTReport 
    // member, each thread in a new row. 
    // That relies on the use of the Lock/UnlockMTReport methods in the 
    // physical drivers.
    // The non-Report versions don't lock and should run concurrently, thus 
    // increasing the chance of detecting thread safety issues. 
    // The Write methods save the resource instances in the property cache and
    // that can be read with the Get methods.
    // The Read methods return the resource instances into the result value.
    // 3 properties are used in total: 
    // G1_PR_MTREPORT_ALL for write/read report where all drivers are MT,
    // G1_PR_MTREPORT_ONE for write/read report where one driver is MT,
    // G1_PR_MT_ALL for write/read without blocking to report and get where all 
    // drivers are MT.
    void WriteReportMTAll (const UTL::PinML& p, const UTL::IntM1D& v);
    void WriteReportMTOne (const UTL::PinML& p, const UTL::IntM1D& v);
    void ReadReportMTAll  (const UTL::PinML& p, UTL::IntM1D& v, const UTL::IntM1D& simv);
    void ReadReportMTOne  (const UTL::PinML& p, UTL::IntM1D& v, const UTL::IntM1D& simv);
    void WriteMTAll       (const UTL::PinML& p, const UTL::IntM1D& v);
    void ReadMTAll		  (const UTL::PinML& p, UTL::IntM1D& v, const UTL::IntM1D& simv);
    UTL::IntM1D GetMTAll  (const UTL::PinML& p);

    // DUMP
    void Dump(const UTL::PinML& p);

    void PID(int pid);
	IntS2D& GetMTReport () {return MTReport;}

	LTXC::Cosmos::Mutex MTReportMutex;

  private:
    int PropID;
    IntS2D MTReport;
};

extern UTL_G1 G1;

