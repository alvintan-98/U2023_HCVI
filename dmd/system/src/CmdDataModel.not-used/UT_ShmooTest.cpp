#include "CmdIntCollection.h"
#include <vector>
#include <string>
#include "iostream"
#include "CSCTstExecException.h"
#if !defined(_MSC_VER)
#include <sys/time.h>
#endif
#include "ShmooParamPeriod.h"
#include "ShmooParamTime.h"
#include "ShmooParamDpsVForce.h"
#include "ShmooParamLevel.h"
#include <xercesc/util/PlatformUtils.hpp>
#include "ShmooPlot.h"
#include "ShmooSetupCollection.h"
#include "ShmooTestMethodFunc.h"
#include "ShmooTestMethodDps.h"
#include "ShmooParamDpsIlimit.h"
#include "ShmooSummary.h"
#include "ShmooPlotCollection.h"
#include "ShmooParamPinPmu.h"
#include "ShmooTestMethodPinPmu.h"
#include "ShmooTestMethodADCMeas.h"
#include "ShmooTestMethodUserDefined.h"
#include "ShmooParamUserDefined.h"
#include "ShmooParamVis.h"
#include "ShmooTestMethodVis.h"
#include "ShmooParamSpec.h"

#ifdef CSC_BENCHMARK_EN
#include "CSCTracer.h"
CSCTracer shmooData("Shmoo_data");
#endif

using namespace std;
using namespace cscCmdData;
using namespace CSC::DMD;

void setPeriodParam(CSCShmooParamData *param)
{
	param->setParamName("myPeriodSetup");
    param->setParamType(Period);
	param->setStart(10.0e-9);
	param->setStop(70.0e-9);
	param->setResolution(10.0e-9);
    ((CSCShmooParamPeriod*)param)->setTimingName("myTiming");
    ((CSCShmooParamPeriod*)param)->setWftName("myWft");
}
void setTimeParam(CSCShmooParamData *param)
{
	param->setParamName("myTimingSetup");
    param->setParamType(Time);
    ((CSCShmooParamTime *)param)->setTimingName("myTiming");
    ((CSCShmooParamTime *)param)->setWftName("myWft");
    ((CSCShmooParamTime *)param)->setWfcName("1");
    ((CSCShmooParamTime *)param)->setSignalName("mySig");
    ((CSCShmooParamTime *)param)->setEventNum(1);
}

void setSpecParam(CSCShmooParamSpec *param)
{
    param->setParamName("ShmooSpec");
    param->setParamType(ShmooSpec);
    param->setStart(10.0e-9);
    param->setStop(100.0e-9);
    param->setResolution(10e-9);
    param->setCatName("tmode");
    param->setVarName("sp");
}
void setDPSVForceParam(CSCShmooParamData *param)
{
        param->setParamName("myDPSVForceSetup");
        param->setParamType(DpsVForce);
        ((CSCShmooParamDpsVForce *)param)->setSignalName("mySig");
        param->setStart(10.0);
        param->setStop(20.0);
	((CSCShmooParamDpsVForce *)param)->setRange(6.0);
}

void setDPSIlimitHiParam(CSCShmooParamData *param)
{
        param->setParamName("myDPSIlimitHiSetup");
        param->setParamType(DpsIlimitHi);
        ((CSCShmooParamDpsIlimit *)param)->setSignalName("mySig");
        param->setStart(10.0);
        param->setStop(20.0);
	((CSCShmooParamDpsIlimit *)param)->setRange(6.0);
}

void setDPSIlimitLoParam(CSCShmooParamData *param)
{
        param->setParamName("myDPSIlimitLoSetup");
        param->setParamType(DpsIlimitLo);
        ((CSCShmooParamDpsIlimit *)param)->setSignalName("mySig");
        param->setStart(10.0);
        param->setStop(20.0);
	((CSCShmooParamDpsIlimit *)param)->setRange(6.0);
}


void setDCParam(CSCShmooParamData *param)
{
	param->setParamName("myVih");
        param->setParamType(Vih);
        param->setStart(1.0);
        param->setStop(5.0);
        //((CSCShmooParamLevel*)param)->setDCName("myDC");
        ((CSCShmooParamLevel*)param)->setSignalName("mySig");
	((CSCShmooParamLevel*)param)->setRange(4.0);
}

void setPinPmuParam(CSCShmooParamData *param)
{
	param->setParamName("myVLimitHi");
	//param->setParamType(PPmuVLimitHi);
        param->setParamType(PPmuVClampHi);
	param->setStart(1.0);
	param->setStop(5.0);
	param->setSignalName("myPinPmuSig");
	((CSCShmooParamPinPmu *)param)->setRange(4.0);
}

void setVisParam(CSCShmooParamData *param)
{
	param->setParamName("myVISVForce");
	param->setParamType(VisVForce);
	param->setStart(1.0);
	param->setStop(5.0);
	param->setSignalName("myVisSig");
	((CSCShmooParamPinPmu *)param)->setRange(6.0);
}


void setShmooTestResult(CSCShmooTestResult *result, int x, int y, SHMOO_RESULT status, unsigned long loc, unsigned long cycle, double value )
{
	result->setX(x);
        result->setY(y);
        result->setStatus(status);
        result->setFailLoc(loc);
        result->setFailCycle(cycle);
        result->setMeasValue(value);
}
void outputTimeParam(CSCShmooParamData *rparam)
{
	cout<<"YParam name:"<<(rparam)->getParamName()<<endl;
        cout<<"YParam Type:"<<(int)((rparam)->getParamType())<<endl;
        cout<<"Timing:"<<((CSCShmooParamTime *)rparam)->getTimingName()<<endl;
        cout<<"Wft:"<<((CSCShmooParamTime *)rparam)->getWftName()<<endl;
        cout<<"Wfc:"<<((CSCShmooParamTime *)rparam)->getWfcName()<<endl;
        cout<<"Signal:"<<((CSCShmooParamTime *)rparam)->getSignalName()<<endl;
        cout<<"Event:"<<((CSCShmooParamTime *)rparam)->getEventNum()<<endl;
}
void outputPeriodParam(CSCShmooParamData *rparam)
{
	cout<<"XParam name:"<<rparam->getParamName()<<endl;
        cout<<"XParam Type:"<<(int)(rparam->getParamType())<<endl;
        cout<<"Timing:"<<((CSCShmooParamPeriod *)rparam)->getTimingName()<<endl;
        cout<<"Wft:"<<((CSCShmooParamPeriod *)rparam)->getWftName()<<endl;
}
void outputDPSParam(CSCShmooParamData *rparam)
{
	cout<<"XParam name:"<<rparam->getParamName()<<endl;
        cout<<"XParam Type:"<<(int)(rparam->getParamType())<<endl;
        cout<<"start:"<<((CSCShmooParamDpsVForce *)rparam)->getStart()<<endl;
        cout<<"Stop:"<<((CSCShmooParamDpsVForce *)rparam)->getStop()<<endl;
        cout<<"DPS VForce Signal:"<<((CSCShmooParamDpsVForce *)rparam)->getSignalName()<<endl;
	cout<<"DPS Range:"<<((CSCShmooParamDpsVForce *)rparam)->getRange()<<endl;

}
void outputDPSIlimitParam(CSCShmooParamData *rparam)
{
        cout<<"XParam name:"<<rparam->getParamName()<<endl;
        cout<<"XParam Type:"<<(int)(rparam->getParamType())<<endl;
        cout<<"start:"<<((CSCShmooParamDpsVForce *)rparam)->getStart()<<endl;
        cout<<"Stop:"<<((CSCShmooParamDpsVForce *)rparam)->getStop()<<endl;
        cout<<"DPS Ilimit Signal:"<<((CSCShmooParamDpsIlimit *)rparam)->getSignalName()<<endl;
	cout<<"DPS Limit Range:"<<((CSCShmooParamDpsIlimit *)rparam)->getRange()<<endl;
}


void outputDCParam(CSCShmooParamData *rparam)
{
	cout<<"YParam name:"<<(rparam)->getParamName()<<endl;
        cout<<"YParam Type:"<<(int)(rparam->getParamType())<<endl;
        cout<<"start:"<<((CSCShmooParamLevel *)rparam)->getStart()<<endl;
        cout<<"Stop:"<<((CSCShmooParamLevel *)rparam)->getStop()<<endl;
       // cout<<"DC name:"<<((CSCShmooParamLevel *)rparam)->getDCName()<<endl;
        cout<<"Signal:"<<((CSCShmooParamLevel *)rparam)->getSignalName()<<endl;
	cout<<"Range:"<<((CSCShmooParamLevel *)rparam)->getRange()<<endl;
}

void outputPinPmuParam(CSCShmooParamData *rparam)
{
	cout<<"PinPmu param:"<<(rparam)->getParamName()<<endl;
	cout<<"PinPmu Type:"<<(int)(rparam->getParamType())<<endl;
	cout<<"start:"<<((CSCShmooParamPinPmu *)rparam)->getStart()<<endl;
	cout<<"Stop:"<<((CSCShmooParamPinPmu *)rparam)->getStop()<<endl;
	cout<<"Signal:"<<((CSCShmooParamPinPmu *)rparam)->getSignalName()<<endl;
	cout<<"Range:"<<((CSCShmooParamPinPmu *)rparam)->getRange()<<endl;
}

void outputVisParam(CSCShmooParamData *rparam)
{
	cout<<"Vis param:"<<(rparam)->getParamName()<<endl;
	cout<<"Vis Type:"<<(int)(rparam->getParamType())<<endl;
	cout<<"start:"<<((CSCShmooParamVis *)rparam)->getStart()<<endl;
	cout<<"Stop:"<<((CSCShmooParamVis *)rparam)->getStop()<<endl;
	cout<<"Signal:"<<((CSCShmooParamVis *)rparam)->getSignalName()<<endl;
	cout<<"Range:"<<((CSCShmooParamVis *)rparam)->getRange()<<endl;
}

void outputShmooTestResult(CSCShmooTestResult *pos) 
{
	if ( pos == 0 ) {
		cout<<"shmoo result: empty"<<endl;
		return;
	}
	cout<<"shmoo X:"<<(pos)->getX()<<endl;
        cout<<"shmoo Y:"<<(pos)->getY()<<endl;
        cout<<"shmoo status:"<<(pos)->getStatus()<<endl;
        cout<<"shmoo failLoc:"<<(pos)->getFailLoc()<<endl;
        cout<<"shmoo failCycle:"<<(pos)->getFailCycle()<<endl;
        cout<<"shmoo measValue:"<<(pos)->getMeasValue()<<endl;
	pos->displayResult();
}
void outputShmooSetups(vector <CSCShmooSetup *> setup){
    vector <CSCShmooSetup *>::iterator pos1;
	for ( pos1 = setup.begin(); pos1 != setup.end(); ++pos1) {
            cout<<"SetupName:"<<(*pos1)->getSetupName()<<endl;
	    cout<<"Axis:"<<(*pos1)->getAxis()<<endl;
	    std::vector <CSCShmooParamData *> myparam = (*pos1)->getParam();
	    std::vector <CSCShmooParamData *>::iterator iter;
	    for (iter = myparam.begin(); iter!= myparam.end(); ++iter) {
			switch ((*iter)->getParamType()){
				case Time: 
			  		outputTimeParam(*iter);
					break;
				case DpsVForce:
			 		outputDPSParam(*iter);
		  			break;
				case DpsIlimitHi:
			   		outputDPSIlimitParam(*iter);
		   			break;
				case DpsIlimitLo:
			   		outputDPSIlimitParam(*iter);
		   			break;
				case Period:
			 		outputPeriodParam(*iter);
		 			break;
		 		case Vih:
				case Vil:
				case Vihh:
				case Vol:
				case Voh:
				case VclampHi:
				case VclampLo:
			 		outputDCParam(*iter);
		 			break;
				case PPmuVLimitHi:
				case PPmuVLimitLo:
				case PPmuILimitHi:
				case PPmuILimitLo:
				case PPmuVForce:
				case PPmuIForce:
					outputPinPmuParam(*iter);
					break;
                case VisLimitHi:
                case VisLimitLo:
                case VisVForce:
                case VisIForce:
                    outputVisParam(*iter);
                    break;
				default:
					break;
			}
	    }
	}

}
void outputPlot(CSCShmooPlot *myPlot)
{
    CSCShmooSetupCollection *setups = myPlot->getShmooSetupCol();
    vector <CSCShmooSetup *>mySetup = setups->getSetup();
    CSCShmooSummary *sumData = myPlot->getSumData();
    cout<<"Summary Signal:"<<sumData->getSignalName()<<endl;

	cout<<"XprogVal:"<<sumData->getXprogVal()<<endl;
    
    CSCDynamicArray2D <CSCShmooTestResult *> shmooResults = myPlot->getShmooTestResultCol()->getShmooTestResults();
    int x = shmooResults.getRowSize();
    int y = shmooResults.getColSize();
    for ( int i = 0; i < x; i++) {
        for ( int j = 0; j <y; j++ ) {
           outputShmooTestResult(shmooResults[i][j]);
        }
    }
	
    outputShmooSetups(mySetup);
    shmooResults = myPlot->getShmooTestResultCol()->getShmooTestResults();
    x = shmooResults.getRowSize();
    y = shmooResults.getColSize();
    for ( int i = 0; i < x; i++) {
        for ( int j = 0; j <y; j++ ) {
           outputShmooTestResult(shmooResults[i][j]);
        }
    }
}

#if defined(_MSC_VER)
#pragma warning(disable : 4100)
#endif
int main(int argc, char *argv[])
{
    string doc;
    vector <string> data;
    CSCShmooSetup *result, *myResult;
#if !defined(_MSC_VER)
    struct timeval  tp;
    struct timezone tzp;
    long   startTime, stopTime;
#endif
    CSCShmooParamData *param;
#ifdef CSC_BENCHMARK_EN
    double CPU_SPEED = 1977.421;
    CSCTRACER_SETCLKRATE( CPU_SPEED );
#endif
    XMLPlatformUtils::Initialize();
    try {
	CSCShmooPlot *plot = new CSCShmooPlot;
	CSCShmooSetupCollection *setupCol = new CSCShmooSetupCollection;
	plot->setDataName("Shmoo Plot");
	setupCol->setDataName("Shmoo Setup");
	setupCol->setFastMethod(YFAST);
	setupCol->setXstartEnd(RIGHT);
	setupCol->setYstartEnd(TOP);
	setupCol->setXsetupName("myXSetup");
	setupCol->setYsetupName("myYSetup");
	setupCol->setSrchType(INDIVIDUAL);
	setupCol->setSetToHw(true);
	setupCol->setSetToHwX(1);
	setupCol->setSetToHwY(1);
	//CSCShmooTestMethodData *test = new CSCShmooTestMethodADCMeas;
	//((CSCShmooTestMethodADCMeas *)test)->setMeasType(ADC_VOLATGE);
	// CSCShmooTestMethodData *test = new CSCShmooTestMethodDps;
	// CSCShmooTestMethodData *test = new CSCShmooTestMethodPinPmu;
	//test->setTestMethodName("DPSMeas");
	//test->setTestMethodType(DPS_MEAS);
	CSCShmooTestMethodData *test = new CSCShmooTestMethodUserDefined;
	test->setTestMethodType(USER_TEST);
	test->setSignalName("vdd");
	setupCol->setTestMethod(test);
	cout<<"**************Test Period, DPS and Time**********"<<endl;
        result = new CSCShmooSetup("mySetup");
	param = new CSCShmooParamPeriod;
	setPeriodParam(param);
	result->addParam(param);
	param = new CSCShmooParamDpsVForce;
	setDPSVForceParam(param);
	result->addParam(param);
	param = new CSCShmooParamDpsIlimit;
	setDPSIlimitHiParam(param);
	result->addParam(param);
	param = new CSCShmooParamDpsIlimit;
	setDPSIlimitLoParam(param);
	result->addParam(param);
	param = new CSCShmooParamTime;
	setTimeParam(param);
	result->addParam(param);
    param = new CSCShmooParamVis;
    setVisParam(param);
	result->addParam(param);
    param = new CSCShmooParamUserDefined;
    param->setParamName("myUserParam");
    result->addParam(param);
    param = new CSCShmooParamSpec;
    setSpecParam(static_cast<CSCShmooParamSpec*>(param));
    result->addParam(param);
	result->setStep(6);
	result->setAxis(SHMOO_X);
    result->setDelay(1.5e-6);
	

#if 1
	cout<<"to myXML1"<<endl;
#if !defined(_MSC_VER)
	gettimeofday(&tp, &tzp);
	startTime = tp.tv_sec * 1000000 +  tp.tv_usec;
#endif
	result->toXMLFile("myXML1");
#if !defined(_MSC_VER)
	gettimeofday(&tp, &tzp);
	stopTime = tp.tv_sec * 1000000 +  tp.tv_usec;
	cout<<"toXML time:"<<stopTime - startTime<<endl;
#endif
#endif
	// set the shmoo setup in the plot. It has period, DPS and Time.
	setupCol->addSetup(result);
#if 1
	myResult = new CSCShmooSetup;
#if !defined(_MSC_VER)
	gettimeofday(&tp, &tzp);
	startTime = tp.tv_sec * 1000000 +  tp.tv_usec;
#endif
	myResult->parseXMLFile("myXML1");
#if !defined(_MSC_VER)
	gettimeofday(&tp, &tzp);
	stopTime = tp.tv_sec * 1000000 +  tp.tv_usec;
	cout<<"parse XML time:"<<stopTime - startTime<<endl;
#endif
	cout<<"Shmoo setup:"<<myResult->getSetupName()<<endl;
	cout<<"Shmoo setup Step:"<<myResult->getStep()<<endl;
    cout<<"Shmoo setup Delay:"<<myResult->getDelay()<<endl;
	vector <CSCShmooParamData *> rparam = myResult->getParam();
	outputPeriodParam(rparam[0]);
	outputDPSParam(rparam[1]);
	outputDPSIlimitParam(rparam[2]);
	outputDPSIlimitParam(rparam[3]);
	outputTimeParam(rparam[4]);
	outputVisParam(rparam[5]);
	
	delete myResult;
#endif
	cout<<"***********Test DPS and DC ****************"<<endl;
	result = new CSCShmooSetup;
	result->setSetupName("mySetup1");
	param = new CSCShmooParamDpsVForce;
	setDPSVForceParam(param);
	result->addParam(param);
	param = new CSCShmooParamDpsIlimit;
        setDPSIlimitHiParam(param);
        result->addParam(param);
        param = new CSCShmooParamDpsIlimit;
        setDPSIlimitLoParam(param);
        result->addParam(param);
	param = new CSCShmooParamLevel;
	setDCParam(param);
	result->addParam(param);
	result->setStep(8);
	result->setAxis(SHMOO_Y);
    result->setDelay(1.7e-5);

	param = new CSCShmooParamPinPmu;
	setPinPmuParam(param);
	result->addParam(param);

	param = new CSCShmooParamVis;
	setPinPmuParam(param);
	result->addParam(param);

#if 1
	cout << "to myXML2"<<endl;
#if !defined(_MSC_VER)
	gettimeofday(&tp, &tzp);
	startTime = tp.tv_sec * 1000000 +  tp.tv_usec;
#endif
	result->toXMLFile("myXML2");
#if !defined(_MSC_VER)
	gettimeofday(&tp, &tzp);
	stopTime = tp.tv_sec * 1000000 +  tp.tv_usec;
	cout<<"toXML File time:"<<stopTime - startTime<<endl;
#endif
#endif
        setupCol->addSetup(result);
#if 1
        CSCShmooSetup *myResult1 = new CSCShmooSetup;
#if !defined(_MSC_VER)
        gettimeofday(&tp, &tzp);
        startTime = tp.tv_sec * 1000000 +  tp.tv_usec;
#endif
        myResult1->parseXMLFile("myXML2");
#if !defined(_MSC_VER)
        gettimeofday(&tp, &tzp);
        stopTime = tp.tv_sec * 1000000 +  tp.tv_usec;
        cout<<"parse XML File time:"<<stopTime - startTime<<endl;
#endif
        cout<<"Shmoo setup:"<<myResult1->getSetupName()<<endl;
	cout<<"Shmoo setup Step:"<<myResult1->getStep() <<endl;
    cout<<"Shmoo setup Delay:"<<myResult1->getDelay()<<endl;
	rparam = myResult1->getParam();
	outputDPSParam(rparam[0]);
	outputDPSIlimitParam(rparam[1]);
    outputDPSIlimitParam(rparam[2]);
	outputDCParam(rparam[3]);
	outputPinPmuParam(rparam[4]);
	outputVisParam(rparam[5]);

	delete myResult1;
#endif
	cout<<"*************Test setup file ****************"<<endl;
	setupCol->toXMLFile("mySetups");
	CSCShmooSetupCollection *mySetups = new CSCShmooSetupCollection;
	mySetups->parseXMLFile("mySetups");
	cout<<"Shmoo FAST :"<<mySetups->getFastMethod() << endl;
	cout<<"Shmoo XstartEnd:"<<mySetups->getXstartEnd()<<endl;
	cout<<"Shmoo YstartEnd:"<<mySetups->getYstartEnd()<<endl;
	cout<<"Xsetup name:"<<mySetups->getXsetupName()<<endl;
	cout<<"Ysetup name:"<<mySetups->getYsetupName()<<endl;
	cout<<"Search Type:"<<mySetups->getSrchType()<<endl;
	test = mySetups->getTestMethod();
	cout<<"Shmoo Test Method:"<<test->getTestMethodName()<<endl;
	cout<<"Shmoo Test Method Type:"<<test->getTestMethodType()<<endl;
	vector <CSCShmooSetup *> setup =  mySetups->getSetup();
	outputShmooSetups(setup);	
        CSCShmooSetup *setupX = mySetups->findSetupByName("mySetup");
        if ( setupX ) {	
	cout<<"setupX"<<setupX->getSetupName()<<endl;
	}
	delete mySetups;

	cout<<"**********Test Shmoo Result*************"<<endl;
	CSCShmooTestResult *result = new CSCShmooTestResult;
	setShmooTestResult(result, 1,2,SHMOO_PASS, 3,4,2.5);
	CSCShmooTestResultCollection *resultCol = new CSCShmooTestResultCollection(6,6);
	resultCol->addShmooTestResult(result);
#ifdef CSC_BENCHMARK_EN
	CSCTRACER_TMRSTART("TestResult-toXML");
#endif
	doc = result->toXML();
#ifdef CSC_BENCHMARK_EN
	CSCTRACER_TMREND("TestResult-toXML", "");
#endif
	CSCShmooTestResult *myShmooResult = new CSCShmooTestResult;
#ifdef CSC_BENCHMARK_EN
	CSCTRACER_TMRSTART("TestResult-parseXML");
#endif
        myShmooResult->parseXMLstring(doc);
#ifdef CSC_BENCHMARK_EN
	CSCTRACER_TMREND("TestResult-parseXML", "");
#endif
	outputShmooTestResult(myShmooResult);
	delete myShmooResult;
	
	cout<<"*************Test Shmoo Plot*****************"<<endl;
	result = new CSCShmooTestResult;
	setShmooTestResult(result,2,3, SHMOO_FAIL, 4,5,1.5);
	resultCol->addShmooTestResult(result);
    
	result = new CSCShmooTestResult;
	setShmooTestResult(result,3,4, SHMOO_NOT_RUN, 5,6,0.5);
        resultCol->addShmooTestResult(result);

	result = new CSCShmooTestResult;
	setShmooTestResult(result,4,5, SHMOO_VALUE, 6,7,3.5);
        resultCol->addShmooTestResult(result);

	plot->setShmooTestResultCol(resultCol);
	CSCShmooSummary *sum = new CSCShmooSummary;
	CSCShmooTestResultCollection *copyRstCol = new CSCShmooTestResultCollection;
	*copyRstCol = *resultCol;
	sum->setShmooTestResultCol(copyRstCol);
	sum->setSignalName("mySig");
	plot->setSumData(sum);
	CSCShmooSetupCollection *copyResult = new CSCShmooSetupCollection;
	*copyResult = *setupCol;
	plot->setShmooSetupCol(copyResult);
	CSCShmooPlotCollection *plotCol = new CSCShmooPlotCollection;
	CSCShmooPlot *cpPlot = new CSCShmooPlot;
	*cpPlot = *plot;
	plotCol->addPlot(cpPlot);
	plot->toXMLFile("myPlot");
	delete plot;
	plotCol->toXMLFile("myPlotCol");
	delete plotCol;
	CSCShmooPlotCollection *plotColRlt = new CSCShmooPlotCollection;
    plotColRlt->parseXMLFile("myPlotCol");
	vector <CSCShmooPlot*> plots = plotColRlt->getPlot();
	vector <CSCShmooPlot*>::iterator iplot;
	for ( iplot = plots.begin(); iplot != plots.end(); ++iplot) {
		outputPlot(*iplot);
	}
	delete plotColRlt;
	cout<<"Shmoo plot parsing File"<<endl;
	CSCShmooPlot *myPlot = new CSCShmooPlot;
	myPlot->parseXMLFile("myPlot");
	outputPlot(myPlot);
	/*************Test copy constructor ********************/
	cout<<"Copy setup collection constructor."<<endl;
	CSCShmooSetupCollection *copySetupCol = new CSCShmooSetupCollection;
	*copySetupCol = *setupCol;
	copySetupCol->toXMLFile("copySetup");
	CSCShmooSetupCollection *newSetupCol = new CSCShmooSetupCollection;
	newSetupCol->parseXMLFile("copySetup");
	setup = newSetupCol->getSetup();
	outputShmooSetups(setup);
	CSCShmooSetupCollection *copySetupCol1 = new CSCShmooSetupCollection(*setupCol);
	copySetupCol1->toXMLFile("copySetup1");
	CSCShmooSetupCollection *newSetupCol1 = new CSCShmooSetupCollection;
	newSetupCol1->parseXMLFile("copySetup1");
	setup = newSetupCol->getSetup();
	outputShmooSetups(setup);

	delete setupCol;
	delete copySetupCol;
	delete newSetupCol;
	delete myPlot;
	delete copySetupCol1;
        delete newSetupCol1;
#if 0
    vector <CSCShmooTestResult *> myShmoo = myPlot->getShmooTestResultCol()->getShmooTestResults();
    vector <CSCShmooTestResult *>::iterator pos;
    for (pos = myShmoo.begin(); pos != myShmoo.end(); ++pos) {
	    outputShmooTestResult(*pos);
    }
#endif
    CSCShmooSetupCollection *userSetup = new CSCShmooSetupCollection;
    string sDmdRoot = getenv("DMD");
    userSetup->parseXMLFile(sDmdRoot + "/tools/unitTestSupportFiles/userDefined.cts");
    delete userSetup;
    }
    catch (CSCErrorException &e) {
	    cout<<e.getMessage()<<endl;
	    cout<<"unit test failed"<<endl;
	    return 1;
    }
    cout<<"PASS"<<endl;
    CSCCmdResult::unsetXML();
    return 0;
}
