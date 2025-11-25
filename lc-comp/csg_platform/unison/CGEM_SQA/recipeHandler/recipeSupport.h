#ifndef _RECIPE_SUPPORT_HEADER_INCLUDED_
#define _RECIPE_SUPPORT_HEADER_INCLUDED_

#include <string>

class CRecipeConfig
{
 public:
    CRecipeConfig();
    CRecipeConfig(const CRecipeConfig& ot);
    CRecipeConfig& operator=(const CRecipeConfig& ot);
    ~CRecipeConfig();

    bool clearConfigParams();
    bool checkConfigParams();
    bool printConfigParams();
		     
    std::string RemoteLocation;  // Remote Location of package to be downloaded.
    std::string LocalLocation;   // Local Location of package to be downloaded to.
    std::string ProgLocation;   // Local Location of test program be downloaded extracted to.
    std::string PackageType;     // package type of download.  Supported values: tar.
    std::string ConfigurationName;
};

class CTestProgArgs
{
public:
    CTestProgArgs();
    CTestProgArgs(const CTestProgArgs& ot);
    CTestProgArgs& operator=(const CTestProgArgs& ot);
    ~CTestProgArgs();

    bool clearParams();

    std::string ReloadStrategy; // testPrgmLoader and testPrgmCopierLoaderScript
    std::string DownloadStrategy; // testPrgmLoader and testPrgmCopierLoaderScript
    std::string TPName;		// testPrgmLoader and testPrgmCopierLoaderScript
    std::string TPPath;		// testPrgmLoader and testPrgmCopierLoaderScript
    std::string TPFile;		// testPrgmLoader and testPrgmCopierLoaderScript
    std::string RcpFileSupport; // testPrgmCopierLoaderScript
    std::string Flow;		// testPrgmLoader and testPrgmCopierLoaderScript
    std::string Salestype;	// testPrgmCopierLoaderScript
    std::string Temperature;	// testPrgmLoader and testPrgmCopierLoaderScript
    std::string Product;	// testPrgmLoader and testPrgmCopierLoaderScript
    std::string Parallelism;	// testPrgmLoader and testPrgmCopierLoaderScript
    std::string DieCode;	// testPrgmLoader 
    std::string CmodCode;	// testPrgmLoader 
    std::string LotId;		// testPrgmLoader
    std::string FlowId;		// testPrgmLoader
    std::string GrossDie;	// testPrgmLoader
    std::string ActiveController; // testPrgmLoader
    std::string CurrentProgName;  // Current Program name that is loaded if there is one.  
    std::string FullTPName;       // full name of Test Program to load including path.
    std::string EndLotEnable;	  // Added as example as attribute to testPrgmLoader and testPrgmCopierLoaderScript
    std::string EndWaferEnable;	  // Added as example as attribute to testPrgmLoader and testPrgmCopierLoaderScript
    std::string StartLotEnable;	  // Added as example as attribute to testPrgmLoader and testPrgmCopierLoaderScript
    std::string StartWaferEnable;	  // Added as example as attribute to testPrgmLoader and testPrgmCopierLoaderScript
   // std::string ConfigurationName;
};

class CMIRArgs
{
public:
    CMIRArgs();
    CMIRArgs(const CMIRArgs& ot);
    CMIRArgs& operator=(const CMIRArgs& ot);
    ~CMIRArgs();

    bool clearParams();

    std::string LotId;		// TestProgData.LotId
    std::string CmodCod;	// TestProgData.CommandMode
    std::string FlowId;		// TestProgData.ActiveFlowName
    std::string DsgnRev;	// TestProgData.DesignRev
    std::string DateCod;	// TestProgData.DateCode
    std::string OperFrq;	// TestProgData.OperFreq
    std::string OperNam;	// TestProgData.Operator
    std::string NodeNam;	// TestProgData.TcName
    std::string PartTyp;	// TestProgData.Device
    std::string EngId;		// TestProgData.EngrLotId
    std::string TestTmp;	// TestProgData.TestTemp
    std::string FacilId;	// TestProgData.TestFacility
    std::string FloorId;	// TestProgData.TestFloor
    std::string StatNum;	// TestProgData.Head (int)	
    std::string ProcId;		// TestProgData.FabId
    std::string ModCod;		// TestProgData.TestMode
    std::string FamilyId;	// TestProgData.ProdId
    std::string PkgTyp;		// TestProgData.Package
    std::string SblotId;	// TestProgData.SublotId
};

class CSDRArgs
{
public:
    CSDRArgs();
    CSDRArgs(const CSDRArgs& ot);
    CSDRArgs& operator=(const CSDRArgs& ot);
    ~CSDRArgs();

    bool clearParams();
    
    std::string HandTyp;   	// TestProgData.HandlerType
    std::string CardId;		// TestProgData.CardId
    std::string LoadId;		// TestProgData.LoadboardId
    std::string PHId;		// TestProgData.PHID

};

#endif // _RECIPE_SUPPORT_HEADER_INCLUDED_
