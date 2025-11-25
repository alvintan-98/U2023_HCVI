#ifndef UNITTEST
#define UNITTEST

#include "RFToolsLibrary.h"     // Place before all other Credence header files!

#include "CSString.h"
#include "CSAbstractWaveGenerator.h"
#include "CSFIR.h"
#include <stdio.h>
#include <stdlib.h>

class CSDataTree;
class CSCorrection;
class CSComplex32;

enum Report
{
    ERRORS,
    EACH_CLASS,
    EACH_TEST,
    DETAILED = 4,
    FULL = 7
};

enum
{
    CSDEBUG,
    CSCHAR,
    CSFINDFILE,
    CSPHASE,
    CSPROCESS,
    CSREFCOUNT,
    CSREGISTRATION,
    CSREGISTRY,
    CSSET,
    CSTIMER,
    CSTOKENIZERSOCKET,
    CSPOWER,
    CSFREQUENCY,
    CSSTRING,
    CSLINK,
    CSLINKT,
    CSLIST,
    CSLISTT,
    CSMODEL,
    CSOBSERVER,
    CSTOKENIZER,
    CSDATATREE,
    CSSTATUS,
    CSFILE,
    CSFILEPOINTER,
    CSPOINTERLIST,
    CSSERVICE,
    CSSERVICEMGR,
    CSSOCKET,
    CSSOCKETCLIENT,
    CSSOCKETSERVER,
    CSVECTOR,
    CSWINDOW,
    CSS2P_,
    CSCACHE,
    CSCORRECTION,
    CSCHIRPZ,
    CSTHREAD,
    CSLOCK,
    CSSCOPEREADLOCK,
    CSSCOPEWRITELOCK,
    ENTRYSTRUCT,
    CSTABLEBASE,
    TKZSTANDARD,
    CSTOKENIZERFILE,
    CSRESAMPLE,
    CSUSERMGR,
    CSREFPTR,
    CSREFERENCED,
    CSERROR,
    CSSTATISTICS,
    CSSCOPESTAT,
    CSEVMMATH,
    CSSINUSOIDWAVEGENERATOR,
    CSSQUAREWAVEGENERATOR,
    CSTRIANGLEWAVEGENERATOR,
    CSCOMBINEDWAVEGENERATOR,
    CSMULTIPLYWAVEGENERATOR,
    CSWAVEGEN,
    CSWHITENOISEGENERATOR,
    CSCOMPLEX32,
    CSCOMPLEX64,
    CSDECIMATE,
    CSDFT_,
    CSFFT_,
    CSFIR_,
    CSHISIDELO,
    CSIQDEMOD,
    CSNOISEFIGUREINTERNALS,
    CSRANDOM,
    CSTIMETOFREQMATH,
    CSMAP,
    CSBITSET32,
    CSFILESYSTEM,
    CSLIBRARYREGISTRATION,

//add CSCLASS before this line
    TESTED_CLASS_NUMBER
};

#define ALL -1

//%%%%%%%%%%%%%%%%%%%%%%%%%%% class UTStatus %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

class RFTOOLS_LINKSPEC UTStatus
//class UTStatus
{

public:

/*============================================================*
    Constructor
 *============================================================*/
    UTStatus();
    
/*============================================================*
    Copy constructor
 *============================================================*/
    UTStatus
    (
        const UTStatus& ut_status       // [in] object to copy
    );

/*============================================================*
    Parameterized constructor
 *============================================================*/
    UTStatus
    (
        int TestCase,           //
        char* message,...       //
    );

/*============================================================*
 *============================================================*/
    UTStatus
    (
        int ErrorCode,          //
        int TestCase,           //
        char* message,...       //
    );

/*============================================================*
 *============================================================*/
    UTStatus
    (
        int ErrorCode, 
        int TestCase, 
        int TestedClass, 
        char* message,...
    );
/*============================================================*
 *============================================================*/
    ~UTStatus();

public:
    void Reset();
    int GetErrorsCount();
    void AddStatus(UTStatus &utStatus);
    void SetTestedClass(int TestedClass);
    void SetTestCase(int TestCase);
    int GetTestedClass();
    int GetTestCase();

/*============================================================*
 *============================================================*/
    int GetErrorCode()
    {
        return m_iErrorCode;
    }

/*============================================================*
 *============================================================*/
    char* GetErrorMessage() {return m_pErrorMessage;}

/*============================================================*
 *============================================================*/
    void SetMessage
    (
        char* message,...       //
    );

/*============================================================*
 *============================================================*/
    void AddMessage
    (
        char* message,...       //
    );

/*============================================================*
 *============================================================*/
    void AddErrorMessage
    (
        int ErrorCode,
        char* message,...       //
    );

/*============================================================*
 *============================================================*/
    void InsertMessage
    (
        char* message,...       //
    );

/*============================================================*
    Addition operator
 *============================================================*/

private:
    int m_ErrorsCount;
    int m_TestedClass;
    int m_TestCase;

    int     m_iErrorCode;
    char    *m_pErrorMessage;

};



//class RFTOOLS_LINKSPEC UnitTest 
class UnitTest 
{

public:

/*============================================================*
    Constructor
 *============================================================*/
    UnitTest();

/*============================================================*
    Destructor
 *============================================================*/
    ~UnitTest();

// Operations
public:
    void Test_ReportToConsole(int report = FULL);
    void Test_ErrorsToConsole(int TestedClass = ALL);
    void Test_FailedClassesToConsole();
    void TestAll(int TestedClass = 0, int TestCase = 0);
    void SetOutToConsole(bool OutToConsole = true);
    void CloseLogFile();
    FILE *SetLogFile(char *FileName = NULL);
    void SetReportTestClass(bool bReport = 1);
    void SetTestClassContinueOnFail(bool bContinue = 1);
    void SetTestCaseContinueOnFail(bool bContinue = 1);
    void SetReportTestCase(bool bReport = 1);
    UTStatus* GetUTStatus();

/*============================================================*
 *============================================================*/
    void SetContinueOnFail
    (
        bool bContinue = 1      //
    );

/*============================================================*
 *============================================================*/

//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%% Utils testing functions
/*============================================================*

*============================================================*/
// CSDebug Test Functions 
   void TestCSDebug(int TestCase);

/*============================================================*

*============================================================*/
// CSChar Test Functions 
   void TestCSChar(int TestCase);

/*============================================================*

*============================================================*/
// CSFindFile Test Functions 
   void TestCSFindFile(int TestCase);

/*============================================================*

 *============================================================*/
// CSProcess Test Functions 
   void TestCSPhase(int TestCase);

/*============================================================*

 *============================================================*/
// CSProcess Test Functions 
   void TestCSProcess(int TestCase);

/*============================================================*

*============================================================*/
// CSRefCount Test Functions 
   void TestCSRefCount(int TestCase);

/*============================================================*

*============================================================*/
// CSRegistraton Test Functions 
   void TestCSRegistration(int TestCase);

/*============================================================*

*============================================================*/
// CSRegistry Test Functions 
   void TestCSRegistry(int TestCase);

/*============================================================*

 *============================================================*/
// CSSet Test Functions 
   void TestCSSet(int TestCase);

/*============================================================*

 *============================================================*/
// CSTimer Test Functions 
   void TestCSTimer(int TestCase);

/*============================================================*
 *============================================================*/
// CSTokenizerSocket Test Functions 
   void TestCSTokenizerSocket(int TestCase);

/*============================================================*
 *============================================================*/
// CSLink Test Functions
    void TestCSLink(int TestCase = 0);

/*============================================================*
 *============================================================*/
// CSLinkT Test Functions
    void TestCSLinkT(int TestCase = 0);

/*============================================================*
 *============================================================*/
// CSList Test Functions
    void TestCSList(int TestCase = 0);

/*============================================================*
 *============================================================*/
// CSList Test Functions
    void TestCSListT(int TestCase = 0);

/*============================================================*
 *============================================================*/
// CSPower Test Functions
    void TestCSPower(int TestCase = 0);

/*============================================================*
 *============================================================*/
// CSFrequency Test Functions
    void TestCSFrequency(int TestCase = 0);

/*============================================================*
 *============================================================*/
// CSString Test Functions
    void TestCSString(int TestCase = 0);
    //additional functions
    int CheckSum(CSString& str);

/*============================================================*
 *============================================================*/
// CSModel Test Functions
    void TestCSModel(int TestCase = 0);

/*============================================================*
 *============================================================*/
// CSObserver Test Functions
    void TestCSObserver(int TestCase = 0);

/*============================================================*
 *============================================================*/
// CSTokenizer Test Functions
    void TestCSTokenizer(int TestCase = 0);

/*============================================================*
 *============================================================*/
// CSDataTree Test Functions
    void TestCSDataTree(int TestCase = 0);

/*============================================================*
 *============================================================*/
// CSStatus Test Functions
    void TestCSStatus(int TestCase = 0);

/*============================================================*
 *============================================================*/
// CSFile Test Functions
    void TestCSFile(int TestCase = 0);
    //additional functions
    bool RemoveTestDirsAndFiles();
    void CreateTestDirsAndFiles();

/*============================================================*
 *============================================================*/
// CSFilePointer Test Functions
    void TestCSFilePointer(int TestCase = 0);

/*============================================================*
 *============================================================*/
// CSPointerList Test Functions
    void TestCSPointerList(int TestCase = 0);

/*============================================================*
 *============================================================*/
// CSService Test Functions
    void TestCSService(int TestCase = 0);
    char* GetSysErrMessage();

/*============================================================*
 *============================================================*/
// CSServiceMgr Test Functions
    void TestCSServiceMgr(int TestCase = 0);

/*============================================================*
 *============================================================*/
// CSSocket Test Functions
    void TestCSSocket(int TestCase = 0);

/*============================================================*
 *============================================================*/
// CSSocketClient Test Functions
    void TestCSSocketClient(int TestCase = 0);

/*============================================================*
 *============================================================*/
// CSSocketServer Test Functions
    void TestCSSocketServer(int TestCase = 0);

/*============================================================*
 *============================================================*/
// CSVector Test Functions
    void TestCSVector(int TestCase = 0);

/*============================================================*
 *============================================================*/
// CSWindow Test Functions
    void TestCSWindow(int TestCase = 0);

/*============================================================*
 *============================================================*/
// CSWindow Test Functions
    void TestCSS2P(int TestCase = 0);
    void UnitTest::GetS2PTestDataAndMagnitude(
                                            CSFloat32* pFloatTable, //in
                                            int  lower,         //in
                                            int  upper,         //in
                                            int  index1,        //in
                                            int  index2,        //in
                                            CSFloat64 frequency,//in
                                            float &real,        //out
                                            float &imag,        //out
                                            float &magnitude    //out
                                          );

/*============================================================*
 *============================================================*/
// CSCache Test Functions
    void TestCSCache(int TestCase = 0);

/*============================================================*
 *============================================================*/
// CSCorrection Test Functions
    void TestCSCorrection(int TestCase = 0);
    void CreateCorrectionDataTree(CSDataTree* pDataTree, int param=0);
    bool TestCSCorrection_CorrectFD
    (
        CSCorrection* pCorrection,  // [in] Correction to be tested
        CSUInt32   correctMask,     // [in] mask of desired corrections
        CSUInt32   nElements,       // [in] number of elements in the FD vector
        CSFloat64  startFrequency,  // [in] starting frequency of the input data
        CSFloat64  deltaFrequency,  // [in] delta frequency
        CSFloat32  overallGain,     // [in] additional gain to apply to all elements
        CSBoolean  dataIsComplex    // [in] true if pFDData is real,imag,real,imag
    );
    bool TestCSCorrection_CorrectTD
    (
        CSCorrection* pCorrection,     // [in] Correction to be tested
        CSUInt32      dir,             // [in] going to DUT or from DUT
        CSUInt32      correctMask,     // [in] mask of desired corrections
        CSUInt32      nSamples,        // [in] number of points in the TD waveform
        CSFloat64     inputSampleRate, // [in] sample rate of the TD data (Hz)
        CSFloat32     overallGain      // [in] additional gain to apply to all elements
    );
/*============================================================*
 *============================================================*/
// CSchirpZ Test Functions
    void TestCSChirpZ(int TestCase = 0);

    void GetDeltaTimeAndFreq(
        CSFloat64  SampleRate, //[in]
        CSFloat64& deltaTime,  //[out]
        CSFloat64& deltaFreq   //[out]
    );
    bool TestCSChirpZ_Inline(
        int function,           //test related flag
        CSUInt32 direction,
//      CSComplex32* pData,
        CSFloat32 start_time,
        CSFloat32 delta_time,
        CSFloat64 start_freq,
        CSFloat64 delta_freq,
        CSInt32 n_in,
        CSInt32 n_out,
        CSFloat32 gain
    );

/*============================================================*
 *============================================================*/
// CSThread Test Functions
    void TestCSThread(int TestCase = 0);

/*============================================================*
 *============================================================*/
// CSLock Test Functions
    void TestCSLock(int TestCase = 0);

/*============================================================*
 *============================================================*/
// CSScopeReadLock Test Functions
    void TestCSScopeReadLock(int TestCase = 0);

/*============================================================*
 *============================================================*/
// CSScopeWriteLock Test Functions
    void TestCSScopeWriteLock(int TestCase = 0);

/*============================================================*
 *============================================================*/
// entryStruct Test Functions
    void TestEntryStruct(int TestCase = 0);

/*============================================================*
 *============================================================*/
// CSTableBase Test Functions
    void TestCSTableBase(int TestCase = 0);

/*============================================================*
 *============================================================*/
// TkzStandard Test Functions
    void TestTkzStandard(int TestCase = 0);

/*============================================================*
 *============================================================*/
// CSTokenizerFile Test Functions
    void TestCSTokenizerFile(int TestCase = 0);

/*============================================================*
 *============================================================*/
// CSResample Test Functions
    void TestCSResample(int TestCase = 0);

    bool Test_ResampleTD
    (
        CSFloat64 sampleRateIn,     
        CSFloat32 *pIn,             
        CSUInt32 numIn,             
        CSFloat64 sampleRateOut,    
        CSFloat32*& pOut,           
        CSUInt32& numOut,           
        CSFloat32 timeDelay=0.0f    
    );
    bool UnitTest::Test_ResampleTDAlt
    (
        CSFloat64 sampleRateIn,
        CSFloat32 *pIn,
        CSUInt32 numIn,
        CSFloat64 sampleRateOut,
        CSFloat32*& pOut,
        CSUInt32& numOut,
        CSFloat32 timeDelay
    );
    CSInt32 UnitTest::Test_RecommendResampler
    (
        int& decimationRate_mismatch,
        CSFloat64 sampleRateIn,
        CSFloat64 sampleRateOut,
        CSUInt32 &decimationRate1,
        CSUInt32 &decimationRate2,
        CSUInt32 &decimationRate3,
        CSFloat64 maxOutputFreq_Hz
    );
    bool UnitTest::Test_DoRecommendedResampler
    (
        CSFloat64 sampleRateIn,
        CSFloat64 sampleRateOut,
        CSInt32 recommendedScheme,
        CSUInt32 decimationRate1,
        CSUInt32 decimationRate2,
        CSUInt32 decimationRate3,
        CSFloat32 *pIn,
        CSUInt32 numIn,
        CSFloat32 *&pOut,
        CSUInt32 &numOut
    );

/*============================================================*
 *============================================================*/
// CSUserMgr Test Functions
    void TestCSUserMgr(int TestCase = 0);

/*============================================================*
 *============================================================*/
// CSRefPtr Test Functions
    void TestCSRefPtr(int TestCase = 0);

/*============================================================*
 *============================================================*/
// CSReferenced Test Functions
    void TestCSReferenced(int TestCase = 0);

/*============================================================*
 *============================================================*/
// CSError Test Functions
    void TestCSError(int TestCase = 0);

/*============================================================*
 *============================================================*/
// CSStatistics Test Functions
    void TestCSStatistics(int TestCase = 0);

/*============================================================*
 *============================================================*/
// CSScopeStat Test Functions
    void TestCSScopeStat(int TestCase = 0);

/*============================================================*
 *============================================================*/
// CSEVMMath Test Functions
    void TestCSEVMMath(int TestCase = 0);

/*============================================================*
 *============================================================*/

//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%% Math testing functions


/*============================================================*
 *============================================================*/
// CSSinusoidWaveGenerator Test Functions
    void TestCSSinusoidWaveGenerator
    (
        int TestCase = 0        // [in]
    );

/*============================================================*
 *============================================================*/
    CSFloat64* SinusoidEtalons
    (
        CSFloat64   frequency    = 15.0E+6,
        CSFloat64   samplingRate = 60.0E+6,
        CSFloat64   amplitude    =  1.0f,
        CSFloat64   phase        =  0.0f,
        CSUInt16    samples      = 32
    );

/*============================================================*
 *============================================================*/
    void SinusoidTest
    (
        CSFloat64   frequency    = 15.0E+6,
        CSFloat64   samplingRate = 60.0E+6,
        CSFloat64   amplitude    =  1.0f,
        CSFloat64   mean         =  0.0f,
        CSFloat64   phase        =  0.0f,
        CSUInt16    samples      = 32
    );


/*============================================================*
 *============================================================*/
// CSSquareWaveGenerator Test Functions
    void TestCSSquareWaveGenerator
    (
        int TestCase = 0        // [in]
    );

/*============================================================*
 *============================================================*/
    CSFloat64* SquareEtalons
    (
        CSFloat64   frequency    = 15.0E+6,
        CSFloat64   samplingRate = 60.0E+6,
        CSFloat64   amplitude    =  1.0f,
        CSFloat64   phase        =  0.0f,
        CSUInt16    samples      = 32
    );

/*============================================================*
 *============================================================*/
    void SquareTest
    (
        CSFloat64   frequency    = 15.0E+6,
        CSFloat64   samplingRate = 60.0E+6,
        CSFloat64   amplitude    =  1.0f,
        CSFloat64   mean         =  0.0f,
        CSFloat64   phase        =  0.0f,
        CSUInt16    samples      = 32
    );

/*============================================================*
 *============================================================*/
// CSTriangleWaveGenerator Test Functions
    void TestCSTriangleWaveGenerator
    (
        int TestCase = 0        // [in]
    );

/*============================================================*
 *============================================================*/
    CSFloat64* TriangleEtalons
    (
        CSFloat64   frequency    = 15.0E+6,
        CSFloat64   samplingRate = 60.0E+6,
        CSFloat64   amplitude    =  1.0f,
        CSFloat64   phase        =  0.0f,
        CSUInt16    samples      = 32
    );

/*============================================================*
 *============================================================*/
    void TriangleTest
    (
        CSFloat64   frequency    = 15.0E+6,
        CSFloat64   samplingRate = 60.0E+6,
        CSFloat64   amplitude    =  1.0f,
        CSFloat64   mean         =  0.0f,
        CSFloat64   phase        =  0.0f,
        CSUInt16    samples      = 32
    );

/*============================================================*
 *============================================================*/
// CSCombinedWaveGenerator Test Functions
    void TestCSCombinedWaveGenerator
    (
        int TestCase = 0        // [in]
    );

/*============================================================*
 *============================================================*/
    CSFloat32* CombinedSamples
    (
        CSAbstractWaveGenerator& WaveGenerator1,
        CSAbstractWaveGenerator& WaveGenerator2,
        CSUInt16  samples = 32
    );

/*============================================================*
 *============================================================*/
// CSMultiplyWaveGenerator Test Functions
    void TestCSMultiplyWaveGenerator
    (
        int TestCase = 0        // [in]
    );

/*============================================================*
 *============================================================*/
    CSFloat32* MultiplySamples
    (
        CSAbstractWaveGenerator& WaveGenerator1,
        CSAbstractWaveGenerator& WaveGenerator2,
        CSUInt16  samples = 32
    );

/*============================================================*
 *============================================================*/
// CSWaveGen Test Functions
    void TestCSWaveGen
    (
        int TestCase = 0        // [in]
    );

/*============================================================*
 *============================================================*/
// CSWhiteNoiseGenerator Test Functions
    void TestCSWhiteNoiseGenerator
    (
        int TestCase = 0        // [in]
    );

/*============================================================*
 *============================================================*/
    void WhiteNoiseTest
    (
        CSFloat32 mean,
        CSFloat32 standardDeviation,
        CSInt32   seed,
        CSUInt32  samples
    );

/*============================================================*
 *============================================================*/
    void TestWhiteNoise
    (
        CSFloat32  mean,
        CSFloat32  standardDeviation,
        CSFloat32* pSamples,
        CSUInt32   samples
    );

/*============================================================*
 *============================================================*/
// CSComplex32 Test Functions
    void TestCSComplex32
    (
        int TestCase = 0        // [in]
    );

/*============================================================*
 *============================================================*/
// CSComplex64 Test Functions
    void TestCSComplex64
    (
        int TestCase = 0        // [in]
    );

/*============================================================*
 *============================================================*/
// CSDecimate Test Functions
    typedef void (*decFunc)(CSFloat32*, CSUInt32, CSFloat32*,
                    CSUInt32, const CSFloat32*, CSUInt32, CSUInt32);

    void TestCSDecimate
    (
        int TestCase = 0        // [in]
    );

/*============================================================*
 *============================================================*/
    CSFloat32* mirroredInExtended
    (
        CSFloat32*&  pIn,
        CSUInt32     numIn
    );

/*============================================================*
 *============================================================*/
    void computeOutExtended
    (
        CSFloat32*        pInExtended,
        CSUInt32          numIn,
        CSFloat32*        pOutExtended,
        const CSFloat32*  pTaps,
        CSUInt32          numTaps
    );

/*============================================================*
 *============================================================*/
    void checkOutArray
    (
        CSFloat32*  pIn,
        CSUInt32    numIn,
        CSFloat32*  pInExtended,
        decFunc     decimateFunction
    );

/*============================================================*
 *============================================================*/
// CSDFT Test Functions
    void TestCSDFT
    (
        int TestCase = 0        // [in]
    );

    void FourierTransform
    (
        int           numPoints,
        const float*  pData,
        double        deltaPhase,
        float&        realResult,
        float&        imagResult
    );

    void complexFourierTransform
    (
        int           numPoints,
        const float*  pData,
        double        deltaPhase,
        float&        realResult,
        float&        imagResult
    );

/*============================================================*
 *============================================================*/
// CSFFT Test Functions
    void TestCSFFT
    (
        int TestCase = 0        // [in]
    );

/*============================================================*
 *============================================================*/
// CSFIR Test Functions
    void TestCSFIR
    (
        int TestCase = 0        // [in]
    );

/*============================================================*
 *============================================================*/
    CSFloat32* computeCoeffs
    (
        CSInt32    numTaps,
        CSFloat32  lambdaUpper,
        CSFloat32  lambdaLower
    );

/*============================================================*
 *============================================================*/
    void checkConstructor
    (
        FilterType  filterType,
        CSInt32     numTaps,
        CSFloat32   cutoffFreq,
        CSFloat32   centerFreq,
        CSFloat32   bandwidth,
        CSFloat32   sampleRate
    );

/*============================================================*
 *============================================================*/
    void checkWindowing
    (
        FilterType  filterType,
        CSInt32     numTaps,
        CSFloat32   cutoffFreq,
        CSFloat32   centerFreq,
        CSFloat32   bandwidth,
        CSFloat32   sampleRate
    );

/*============================================================*
 *============================================================*/
CSFloat32* applyFIRCircular
(
    CSFloat32* pIn,
    CSInt32 numIn,
    const CSFloat32* pTaps,
    CSInt32 numTaps
);

/*============================================================*
 *============================================================*/
// CSHiSideLO Test Functions
    void TestCSHiSideLO
    (
        int TestCase = 0        // [in]
    );

/*=================================================================*
 *=================================================================*/
    CSFloat32* correctTD
    (
        CSFloat32*&  pIn,
        CSUInt32     numIn
    );

/*============================================================*
 *============================================================*/
// CSIQDemod Test Functions
    void TestCSIQDemod
    (
        int TestCase = 0        // [in]
    );

/*=================================================================*
 *=================================================================*/
void IQDemodulation
(
    CSFloat32*&  pIn,
    CSUInt32     numIn,
    double       deltaPhase,
    CSFloat32*&  pIOut,
    CSFloat32*&  pQOut
);

/*============================================================*
 *============================================================*/
// CSNoiseFigureInternals Test Functions
    void TestCSNoiseFigureInternals
    (
        int TestCase = 0        // [in]
    );

/*============================================================*
 *============================================================*/
// CSRandom Test Functions
    void TestCSRandom
    (
        int TestCase = 0        // [in]
    );

/*============================================================*
 *============================================================*/
// CSTimeToFreqMath Test Functions
    void TestCSTimeToFreqMath
    (
        int TestCase = 0        // [in]
    );

/*============================================================*
 *============================================================*/
// CSMap Test Functions
    void TestCSMap
    (
        int TestCase = 0        // [in]
    );

/*============================================================*
 *============================================================*/
// CSBitSet32 Test Functions
    void TestCSBitSet32
    (
        int TestCase = 0        // [in]
    );

/*============================================================*
 *============================================================*/
// CSFileSystem Test Functions
    void TestCSFileSystem
    (
        int TestCase = 0        // [in]
    );

/*============================================================*
 *============================================================*/
// CSLibraryRegistration Test Functions
    void TestCSLibraryRegistration
    (
        int TestCase = 0        // [in]
    );


//Common attributes

//Common operations

/*============================================================*
 *============================================================*/
void TestWaveGenerator
(
    CSAbstractWaveGenerator &waveGenerator,
    CSFloat64               mean,
    CSFloat32               *pSamples,
    CSFloat64               *pEtalons,
    CSUInt16                samples = 32
);

/*============================================================*
 *============================================================*/
bool AreEqual
(
    CSFloat64 etalon,       //primary value
    CSFloat64 comparable    //compared value
);

/*============================================================*
 *============================================================*/
bool RelativeCompare
(
    CSFloat64 etalon,       //primary value
    CSFloat64 comparable    //compared value
);

CSUInt16 FindPoints
(
    CSFloat64 frequency,
    CSFloat64 samplingRate,
    CSFloat64 phase,
    CSUInt16  maxSamples
);

CSUInt16 FindSinePoints
(
    CSFloat64 frequency,
    CSFloat64 samplingRate,
    CSFloat64 phase,
    CSUInt16  maxSamples
);


private:
    void OutToConsole(int TestedClass = ALL, bool detailed = false);
    char* GetErrorHeader(int TestedClass, char* TestCase = 0);
    char* GetEndingMessage(int TestedClass, char* TestCase = 0);
    FILE * m_LogFile;
    bool m_OutToConsole;
    bool m_ReportTestClass;
    bool m_ReportTestCase;
    UTStatus m_UTStatus;
    int ExceptionHandler(UTStatus utStatus);
    bool m_TestCaseContinueOnFail;
    bool m_TestClassContinueOnFail;

    bool m_ContinueOnFail;      // if true - test of each class collects errors messages
                                // in UTStatus object and throws exception on TEST_END
                                // if false - throws UTStatus type exception on fail

//&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&
    char*  m_pClassName[TESTED_CLASS_NUMBER];
    void  (UnitTest::*m_pTestFuncs[TESTED_CLASS_NUMBER])(int);

    void InitArrayOfFuncsAndNames();
//&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&

};



#endif
