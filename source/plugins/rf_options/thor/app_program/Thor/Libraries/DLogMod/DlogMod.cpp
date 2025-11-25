//
/********************************************************************************************************

rev 1.0 20131018    jj
rev 1.1 20131212    jj  added fast binning

Rev 2.0 03/27/2015  added 'FloatM localTestValue(TestValue.GetFloatM()); at line 131
                    added 'if ( m_useGUcorrection ) { localTestValue   =
                               GU.Apply_GU_Offset( localTestValue, TestNum ); }     at line 133 // MG-03/27/15
Rev 2.1 04/09/2015  added  struct LS_2 for DownGrade Binning monitor (MJY - 04/09/2015)


rev 2.2     20150622    jj  added average with mode6, checkGUcal
            20150723    jj  added GetDloggedData to recall datalogged value for stucked part

rev 2.3     20151112    jj  made adjustments for GUcal3.4
                        changed TestValue collection to be always on

Rev 2.31   11/25/2015   jj multiple GUcal check runs with GUcal3.41
           12/02/2015   jj fixed bug in dlog int values

Rev 2.4    02/17/2016   jj fixed remaining GU 3.5 issues

Rev 2.5    09/12/2017   dw added failure exit ability during GU Cal


*********************************************************************************************************/

#include "DlogMod.h"

#include <vector>
#include <map>

#include <iostream>
#include <iomanip>
#include <string>

#include <fstream>

#include <istream>
#include <ostream>
#include <iterator>
#include <sstream>
#include <algorithm>
#include <utility>


//#define USE_GU_CAL     0            // uncomment to enable GU cal usage
#ifdef  USE_GU_CAL
#include <Golden_Units_transform.h>   // add gu cal headder if USE_GU_CAL macro is defined
#endif



using std::cout;
using std::endl;
using std::ifstream;
using std::istream_iterator;
using std::istringstream;
using std::string;
using std::vector;
using std::map;

using namespace std;


//******************************************************************************************************
//******************************************************************************************************
//******************************************************************************************************
const StringS DLOGMOD_Program_Rev = "2.31"; // DLOGMOD Program Revision

DlogMod DLOGMOD;  // global DLOGMOD object

void        DlogMod::DlogUpdateVtChar(IntS Vapply_Value, FloatS TotalNumVs_Value)
{

    Dlog_Vapply = Vapply_Value;
    Dlog_NumberOfV = TotalNumVs_Value;

}

#ifndef  USE_GU_CAL
FloatS          getScaleFactor(StringS   &UNIT)
{
    // get scale factor
    FloatS      scale   = 1. ;
    if(UNIT==UTL_VOID)
    {
        UNIT="";  // no need to print UTL_VOID
    }
    else
    {
        StringS     uSTR    = UNIT.Substring(0,1);

        if(uSTR =="G") {  scale = 1./1000000000.;}
        else if(uSTR =="M") {  scale = 1./1000000.; }
        else if(uSTR =="k") {  scale = 1./1000.; }
        else if(uSTR =="K") {  scale = 1./1000.; }
        else if(uSTR =="m") {  scale = 1000.; }
        else if(uSTR =="u") {  scale = 1000000.; }
        else if(uSTR =="n") {  scale = 1000000000.; }
        else if(uSTR =="p") {  scale = 1000000000000.; }
    }
    return(scale);
}
#endif

FloatM      DlogMod::calcMean(IntS tnum, FloatM measuredMS)
{
    FloatM meanMS(0.0);

    // check if test is defined
    if(tnumToIndex_statsDataMap.find(tnum) != tnumToIndex_statsDataMap.end())
    {

        int         tnumI       = tnumToIndex_statsDataMap [tnum];
        statsData   statsDataT  = statsDataV[tnumI];

        FloatM      mean0       = statsDataT.measuredMean.GetFloatM();
        UnsignedM   nRuns       = statsDataT.nRuns.GetUnsignedM() + 1;

        meanMS  = mean0 + (measuredMS-mean0)/nRuns;     // calc mean

        statsDataT.measuredMean = meanMS;
        statsDataT.nRuns        = nRuns ;

        statsDataV[tnumI]       = statsDataT;  //save

        //cout
        //    <<"tnumI " << tnumI
        //    <<" tnum " << tnum
        //    <<" nRuns " << nRuns
        //    <<" mean0 " << mean0
        //    <<" meanMS " << meanMS
        //    <<endl;


    }
    else
    {
        // new test
        meanMS  = measuredMS;

        statsData   statsDataT;
        statsDataT.tnum          = tnum;
        statsDataT.nRuns         = 1;
        statsDataT.measuredMean  = meanMS;

        statsDataV.push_back(statsDataT);                       // save first stat
        tnumToIndex_statsDataMap [tnum] = statsDataV.size()-1;  // set map
    }

    return(meanMS);

}

//******************************************************************************************************

DlogMod::DlogMod()
{

    DSTR            = " ";
    TNUM_FW         =  6;
    VAL_FW          = 10;
    UNIT_FW         =  6;
    TEST_NAME_FW    = 30;
    LIM_SPACE_FW    =  3;

    m_useGUcorrection       = true;
    ignoreFails             = false;

    m_DlogModMode           = 0;
    m_previousDlogModMode   = 0;
}
DlogMod::~DlogMod()
{

}

//******************************************************************************************************

void        DlogMod::UseGU(BoolS  useGUcorrection)
{
    m_useGUcorrection = useGUcorrection;
    //cout<<m_useGUcorrection<<m_useGUcorrection <<endl;
}

void        DlogMod::DlogOnStart(UnsignedS DlogModMode)
{
    //-----------------------------------------------------------------------------------
    m_DlogModMode = DlogModMode;
    dlogDataV.clear();                  // clear run data vector
    tnumToIndex_dlogDataMap.clear();    // clear map

    //cout<<"DlogMod::DlogOnStart m_DlogModMode " <<m_DlogModMode<<endl;

    if((m_DlogModMode == 6) & (m_previousDlogModMode != m_DlogModMode))
    {
        //cout<<" clearingAVG" <<endl;
        statsDataV.clear(); // clear vector containing stats data
        tnumToIndex_statsDataMap.clear();
    }

    m_previousDlogModMode = m_DlogModMode;
}


void        DlogMod::ValueLS(const BasicVar &TestValue, const IntS &TestNum, TMResultM &localTMResult, int base)
{
    //-----------------------------------------------------------------------------------
    FloatM      localTestValue(TestValue.GetFloatM());

#ifdef  USE_GU_CAL
    //    if ( m_useGUcorrection ) { TestValue   = GU.Apply_GU_Offset( TestValue.GetFloatM() , TestNum ); }
    if(m_useGUcorrection) { localTestValue   = GU.Apply_GU_Offset(localTestValue, TestNum); }      // MG-03/27/15
#endif
    DLOG.AccumulateResults(localTMResult, DLOG.ValueLS(localTestValue  , TestNum));




    //    if ( (m_DlogModMode>0) | (GU.runningGUcheck) ){
    // save values for dlist at end of run
    DlogData            testData;
    testData.tnum       = TestNum;
    testData.measured   = localTestValue;
    testData.dlogFormat = base;     // can be float or hex

    dlogDataV.push_back(testData);                              // save structure
    tnumToIndex_dlogDataMap  [TestNum] = dlogDataV.size()-1;    // set map
    //    }
}

void        DlogMod::ValueLS(const int       &TestValue, const IntS &TestNum, TMResultM &localTMResult, int base)
{
    // allows int TestValue to be datalogged

    DlogMod::ValueLS(FloatM(TestValue),  TestNum,  localTMResult,   base);

}

void        DlogMod::Text(const StringS   &Text)
{
    //-----------------------------------------------------------------------------------

    DLOG.Text(Text);

    //    if ( (m_DlogModMode>0) | (GU.runningGUcheck) ){

    DlogData testData;

    testData.tnum       = 0;
    testData.measured   = Text;
    testData.dlogFormat = 0;

    dlogDataV.push_back(testData);
    //    }

}




void        DlogMod::DlogOnStop()
{
    //-----------------------------------------------------------------------------------

    if((m_DlogModMode==6))
    {
        //cout<<  "calculatingAvg" <<endl;

        // calc mean of measured data
        for(UnsignedS tnumI=0; tnumI<dlogDataV.size(); ++tnumI)
        {
            DlogData    testData    = dlogDataV [tnumI];  // get data for the test
            //            cout<<  testData.tnum <<endl;

            if(testData.tnum==0) { continue; }    // skip text data

            // get limit structure from limits file
            LimitStruct LS_1;
            LS_1    = (testData.tnum);

            IntS        TNUM        = LS_1.GetTestNumber();
            StringS     UNIT        = LS_1.GetUnits();

            FloatS      scale       = getScaleFactor(UNIT);
            FloatM      measuredMS  = testData.measured.GetFloatM()  *scale;
            FloatM      meanMS      = calcMean(TNUM, measuredMS);
        }
    }





    ////////////////////////////////////////////////////////////////////////////////////////

    if(m_DlogModMode>0)
    {
        Expression      FastBinning("TestProgData.evFastBinning");
        Expression      Override("CheckOverride()");
        BoolS           FastBinning_ON(FastBinning.GetBoolValue().GetScalarValue());
        BoolS           Override_ON(Override.GetBoolValue().GetScalarValue());

        BoolS   printHeader(false);
        BoolS   printData(false);
        BoolS   failsOnly(false);
        BoolS   GUoffset(false);
        BoolS   GUreference(false);
        BoolS   printMean(false);

        switch(m_DlogModMode)
        {
            case(1)    : printHeader = true; printData = true;                                                      break ;  // header, LL, Measured, HL
            case(2)    : printHeader = true;                   failsOnly = true;                                    break ;  // fails only header, LL, Measured, HL
            case(3)    :                                                                                            break ;  // pass/fail only
            case(4)    : printHeader = true; printData = true;                   GUoffset = true;                   break ;  // header, LL, Measured, guCalFactor, HL
            case(5)    : printHeader = true; printData = true;                   GUoffset = true; GUreference=true; break ;  // header, LL, Measured, benchGU, guCalFactor, HL
            case(6)    : printHeader = true; printData = true; printMean=true;   GUoffset = true; GUreference=true; break ;  // header, LL, Measured, benchGU, guCalFactor, HL

            default     : printHeader = true; printData = true;                                                      break ; // header, LL, Measured, HL
        }



        string      extraSpace(LIM_SPACE_FW ,' ');

        if(printHeader)
        {
            // print header
            //---------------------------------------
            unsigned    nSites = SelectedSites.GetNumSites();
            unsigned    dashN = TNUM_FW
                                + 2      *(VAL_FW + LIM_SPACE_FW)
                                + nSites *(VAL_FW + 1)
                                + UNIT_FW
                                + TEST_NAME_FW
                                + DSTR.Length() * (5+nSites) +2;

            if(GUoffset)       {dashN +=    nSites * (VAL_FW + DSTR.Length())+3;}
            if(GUreference)    {dashN +=    nSites * (VAL_FW + DSTR.Length())+3;}
            if(printMean)      {dashN +=  2*nSites * (VAL_FW + DSTR.Length())+3;}




            string      dash(dashN,'-');          // create "--" string

            cout<<endl;
            cout<<dash<<endl;
            //----------------------------------------------------------------------
            cout
                    <<right <<setw(TNUM_FW)  <<"TNUM"      <<DSTR
                    <<right <<setw(VAL_FW)   <<"LLIM"      <<DSTR
                    <<extraSpace;                                       // extra space for looks

            for(SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
            {
                IntS  sI = si.GetValue()  ;
                cout<<                  " "                   <<DSTR;  // fail
                cout<<setw(VAL_FW)    <<"SITE" + sI.GetText() <<DSTR;
            }
            cout<<extraSpace;                                        // extra space for looks

            cout
                    <<right << setw(VAL_FW)         <<"HLIM"        <<DSTR
                    <<left  << setw(UNIT_FW)        <<"UNIT"        <<DSTR
                    <<left  << setw(TEST_NAME_FW)   <<"TEST_NAME"   <<DSTR;



            if(printMean)
            {
                for(SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
                {
                    IntS  sI = si.GetValue()  ;
                    cout<<right<<setw(VAL_FW)    <<"MeanS" + sI.GetText() <<DSTR;
                }
                cout<<extraSpace;                                        // extra space for looks
            }



#ifdef  USE_GU_CAL

            if(GUreference)
            {
                IntM    usingGU  = GU.GetUsingGUnumber();
                for(SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
                {
                    IntS  sI = si.GetValue()  ;
                    cout<<right<<setw(VAL_FW)    <<"GU" + usingGU[*si].GetText() + "_S" + sI.GetText()<<DSTR;
                }
                cout<<extraSpace;                                        // extra space for looks
            }

            if(printMean)
            {
                for(SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
                {
                    IntS  sI = si.GetValue()  ;
                    cout<<right<<setw(VAL_FW)    <<"DiffS" + sI.GetText()          <<DSTR;     // mean difference
                }
                cout<<extraSpace;                                        // extra space for looks
            }


            if(GUoffset)
            {
                if(m_useGUcorrection)
                {
                    for(SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
                    {
                        IntS  sI = si.GetValue()  ;
                        cout<<right<<setw(VAL_FW)    <<"guCF_S" + sI.GetText() <<DSTR;
                    }
                    cout<<extraSpace;                                        // extra space for looks
                }
            }
#endif

            cout<<endl; // end of heder
            cout<< dash<<endl;
        }



        //---------------------------------------
        // print data
        //---------------------------------------
        BoolM       runRSLT = false;
        GUrunRSLT = false;
        LimitStruct LS_1;
        DlogData    testData;
        //TIME.WaitForAllDelays ();
        //TIME.Wait(1s);

        for(UnsignedS tnumI=0; tnumI<dlogDataV.size(); ++tnumI)
        {
            DlogData    testData;
            testData = dlogDataV [tnumI];  // get data for next test
            //            cout<<  testData.tnum <<endl;

            if(testData.tnum==0)
            {
                if(printData) { cout << testData.measured <<endl; } // dlog text
                continue;                                           // skip the rest
            }

            // get limit structure from limits file
            LS_1 = (testData.tnum);

            IntS        TNUM        = LS_1.GetTestNumber();
            StringS     DTEXT       = LS_1.GetDlogText();
            StringS     UNIT        = LS_1.GetUnits();

            FloatS      scale       = getScaleFactor(UNIT);

            FloatM      measuredMS  = testData.measured.GetFloatM()  *scale;
            FloatM      LLIM        = LS_1.GetLowLimit().GetFloatM()*scale;   // who needs FloatM limits ltxSW ????
            FloatM      HLIM        = LS_1.GetHighLimit().GetFloatM()*scale;

            FloatM      meanMS(0.0);
            if(printMean)
            {
                int         tnumI1      = tnumToIndex_statsDataMap [TNUM];
                meanMS      = statsDataV [tnumI1].measuredMean.GetFloatM();  // get mean it is already scaled
            }



            // get test result
            //            TMResultM   testRSLT    = LS_1.GetResult();  // not working in "overide fails" !!!!
            BoolM   testRSLT  = false;
            for(SiteIter si = SelectedSites.Begin(); !si.End(); ++si)
            {
                if(LLIM!=UTL_VOID && measuredMS!=UTL_VOID) // added && measuredMS!=UTL_VOID:: jd 2019/08/31
                {
                    if(measuredMS[*si]<LLIM.GetScalarValue())   {testRSLT [*si] |= 1;}      // fail
                }
                if(HLIM!=UTL_VOID && measuredMS!=UTL_VOID) // added && measuredMS!=UTL_VOID:: jd 2019/08/31
                {
                    if(measuredMS[*si]>HLIM.GetScalarValue())   {testRSLT [*si] |= 1;}      // fail
                }
            }





            cout << dec << fixed << setprecision(3) << right;// globaly set fixed floating mode, precision and right justify

            if(FastBinning_ON && runRSLT.AllNotEqual(0)) {continue;} //skip rest of tests

            if(failsOnly && FastBinning_ON)
            {
                BoolM   tRSLT  = false;
                tRSLT = !testRSLT;
                tRSLT |= runRSLT;

                if(tRSLT.AnyEqual(0)) {}
                else                   {continue;  }  //skip passing tests
            }



            if(printData || (failsOnly && testRSLT.AnyEqual(1)))
            {

                // print tnum
                cout << right <<setw(TNUM_FW)  <<TNUM      <<DSTR;

                // print llim
                if(LLIM==UTL_VOID)          {cout<<right<<setw(VAL_FW)       <<" "                                       <<DSTR;}
                else if(testData.dlogFormat==1)  {cout<<right<<setw(VAL_FW)<<hex  << (long long int)(LLIM.GetScalarValue())  <<DSTR;}
                else                              {cout<<right<<setw(VAL_FW)<<dec  <<                  LLIM.GetScalarValue()   <<DSTR;}
                cout<<extraSpace;  // extra space for looks

                // print measured
                for(SiteIter si = SelectedSites.Begin(); !si.End(); ++si)
                {

                    // skip site data if fastBinning is on and site failed in previous test
                    if(FastBinning_ON && runRSLT [*si])
                    {

                        cout << " "<<DSTR;                          // skip P/F
                        cout<<right<<setw(VAL_FW)<<    "" <<DSTR;   // skip data
                        continue;
                    }

                    // print site fail or pass
                    else if(testRSLT [*si])          {cout << "F"<<DSTR;}             // fail
                    else                               {cout << " "<<DSTR;}

                    // print site data
                    FloatS  measuredV (0.0);
                    if(measuredMS!=UTL_VOID) // added measuredMS!=UTL_VOID:: jd 2019/08/31
                        measuredV = measuredMS [*si];
                    if(failsOnly && !testRSLT [*si]) {cout<<right<<setw(VAL_FW)<<                                        "" <<DSTR;}      // skip data if failsOnly is on and test passed
                    else if(testData.dlogFormat==0)    {cout<<right<<setw(VAL_FW)<<dec  <<                  measuredV  <<DSTR;}    // data float
                    else if(testData.dlogFormat==1)    {cout<<right<<setw(VAL_FW)<<hex  << (long long int)(measuredV) <<DSTR;}     // data hex
                    else                                {cout<<"error" <<DSTR;}

                }
                cout<<extraSpace;  // extra space for looks

                // print hlim
                if(HLIM==UTL_VOID)          {cout<<right<<setw(VAL_FW)       <<" "                                      <<DSTR;}
                else if(testData.dlogFormat==1)  {cout<<right<<setw(VAL_FW)<<hex  << (long long int)(HLIM.GetScalarValue())  <<DSTR;}
                else                              {cout<<right<<setw(VAL_FW)<<dec  <<                 HLIM.GetScalarValue()   <<DSTR;}


                // print units, dlog text
                cout
                        <<left<<setw(6)  <<UNIT    <<DSTR
                        <<left<<setw(30)  <<DTEXT   <<DSTR;


                //******************************************
                if(printMean)
                {
                    // print measuredAvg
                    for(SiteIter si = SelectedSites.Begin(); !si.End(); ++si)
                    {

                        // print site avg data
                        if(failsOnly && !testRSLT [*si]) {cout<<right<<setw(VAL_FW)<<                                    "" <<DSTR;}      // skip data if failsOnly is on and test passed
                        else if(testData.dlogFormat==0)    {cout<<right<<setw(VAL_FW)<<dec  <<                  meanMS [*si]  <<DSTR;}    // data float
                        else if(testData.dlogFormat==1)    {cout<<right<<setw(VAL_FW)<<hex  << (long long int)(meanMS [*si]) <<DSTR;}     // data hex
                        else                                {cout<<"error" <<DSTR;}

                    }
                    cout<<extraSpace;  // extra space for looks
                }
                //******************************************





#ifdef  USE_GU_CAL
                if(GUreference)
                {
                    // print GU bench data
                    FloatM  benchData = GU.Lookup_Bench_Data(TNUM);
                    for(SiteIter si = SelectedSites.Begin(); !si.End(); ++si)
                    {
                        if(GU.isValidBenchData(TNUM))          {cout<<right<<setw(VAL_FW)<<dec  << benchData [*si] *scale   <<DSTR;}
                        else                                       {cout<<right<<setw(VAL_FW)<<" "                              <<DSTR;}
                    }

                    cout<<extraSpace;  // extra space for looks

                    if(printMean)
                    {
                        for(SiteIter si = SelectedSites.Begin(); !si.End(); ++si)
                        {
                            if(GU.isValidBenchData(TNUM))          {cout<<right<<setw(VAL_FW)<<dec  <<  meanMS[*si] - benchData [*si] *scale   <<DSTR;}
                            else                                       {cout<<right<<setw(VAL_FW)<<" "                                             <<DSTR;}
                        }
                        cout<<extraSpace;  // extra space for looks

                    }
                }



                if(GUoffset)
                {
                    // print GU offset
                    if(m_useGUcorrection)
                    {
                        FloatM  guOffset = GU.Lookup_Correction_Factor(TNUM);
                        for(SiteIter si = SelectedSites.Begin(); !si.End(); ++si)
                        {
                            if(GU.isValidCorrFactor(TNUM))    {cout<<right<<setw(VAL_FW)<<dec  <<  guOffset  [*si] *scale    <<DSTR;}
                            else                                  {cout       <<setw(VAL_FW)       <<" "                         <<DSTR;}
                        }
                        cout<<extraSpace;  // extra space for looks
                    }
                }
#endif


                cout    <<endl; // end of data line

            } // print data loop

            runRSLT |= testRSLT; // set run result
            GUrunRSLT |= testRSLT;

        } // all tests loop


        // run result
        //---------------------
        if(m_DlogModMode != 3) { cout<<endl;}

        cout<<left <<setw(4)            <<"RUN"
            <<right<<setw(VAL_FW)       <<++runNumber  //++
            <<right<<setw(TNUM_FW+7-4)  <<"";


        for(SiteIter si = SelectedSites.Begin(); !si.End(); ++si)
        {
            IntS  sI = si.GetValue()  ;

            if(runRSLT [*si]) {cout<<right<<setw(VAL_FW) << "S" + sI.GetText()+ "_FAIL";}           // fail
            else                {cout<<right<<setw(VAL_FW) << "S" + sI.GetText()+ "_PASS";}
            cout<<DSTR<<"  ";
        }

        if(m_DlogModMode == 6)
        {
            // print avgN
            if(statsDataV.size() > 0)
            {
                SiteIter    si      = SelectedSites.Begin();
                UnsignedM   avgn    = statsDataV[0].nRuns;
                UnsignedS   avgn1   = avgn[*si];
                cout<<"     avgN = "<< avgn1;
            }
        }

        cout<<endl;
    }

#ifdef  USE_GU_CAL

    // added by dw to exit GU calibration if failures detected
    BoolS GUInProcess = GU.Cal_Is_Running();
    BoolS FailureDetected = false;
    if(GUInProcess)
    {

        int RunNumber = GU.GetGuCalRunNumber();
        if(RunNumber > 0)
        {
            for(SiteIter si = SelectedSites.Begin(); !si.End(); ++si)
            {
                IntS  sI = si.GetValue()  ;

                if(GUrunRSLT [*si] && !ignoreFails)
                {

                    FailureDetected = true;
                    cout<< endl<< endl;
                    cout<< "S" + sI.GetText()+ "_FAIL"<<endl;         // fail
                    cout<<endl;

                }
            }

            if(FailureDetected)
            {
                cout<<"==================================================================================================="<<endl;
                cout<<"Run failure.  Would you like to continue with GU Calibration (y/n)? "<< endl<< endl;


                bool YesNoResponse;
                YesNoResponse = Prompt_yes_no();

                if(YesNoResponse)
                {
                    cout<<endl;
                    cout<< "Continuing GU Calibration" << endl;
                    cout<<endl;
                    ignoreFails = true;
                }
                else
                {
                    cout << endl;
                    cout << "Aborting GU Calibration." << endl;
                    cout << "Replace Failing GU(s)." << endl;
                    cout << "GU Calibration Will Automatically Restart With Next Test Start" << endl;
                    cout << endl;

                    Expression                      Run_GU_Correlation_OperVar("GuCorrelation");
                    ExprAttributeInfo   opVarInfo = Run_GU_Correlation_OperVar.GetAttributes();
                    if(opVarInfo.IsOutput)
                    {
                        Run_GU_Correlation_OperVar.SetValue("true"); // force restart of GU cal
                    }

                    cout.setstate(ios_base::failbit);
                }
            }
        }
    }

#endif

}

FloatM      DlogMod::GetDloggedData(const IntS &tnum)
{

    FloatM  TestValue;

    if(tnumToIndex_dlogDataMap.find(tnum) != tnumToIndex_dlogDataMap.end())
    {

        int         tnumI       = tnumToIndex_dlogDataMap [tnum];
        DlogData    testData    = dlogDataV[tnumI];

        TestValue               = testData.measured.GetFloatM();
    }
    else
    {
        TestValue = UTL_VOID;
    }

    return(TestValue);
}

bool    DlogMod::Prompt_yes_no()
{
    StringS     user_yes_no;

    while(true)
    {

        TIME.Wait(10e-3);   // WAIT for I/O flush.
        IO.Scan(IO.Stdin, "%s\n", user_yes_no);

        string      yes_or_no   = string(user_yes_no);
        string      firstLetter = yes_or_no.substr(0,1);

        if((firstLetter == "y") || (firstLetter == "Y"))
        {
            return (true);
        }
        else if((firstLetter == "n") || (firstLetter == "N"))
        {
            return (false);
        }
        else
        {

            IO.Print(IO.Stdout,"Answer NOT VALID, Please Enter [y/n] : ");
        }
    }
}
////////////////////////////////////////////////////////////////////