#include "CSimpleDiagTools.h"
#include "system/include/API/Util.h"
#include "include/UDSDiagSupport.h"
#include "DCVDatalog/genericDlog.h"
#include "system/include/common/CSCBasicTypes.h"
#include "system/include/common/CSCInstrumentTypes.h"
#include "system/include/dsp/cpp/DspChanged.h"
#include "CSCRM_ServicesResMapInterfaceImpl.h"
#include <map>                               //    STL map class
#include "CException.h"                      //    CSCException class
#include <iostream>
#include <math.h>
#include <errno.h>
#include <sys/wait.h>
#include <iomanip>

using namespace std;
/**
* inst
*
* \return instrument pointer 
*
*/

template<class ITYPE> ITYPE* CSimpleTaskBase<ITYPE>::inst() 
{
	return m_inst;
}

/**
* allChannelsList
*
* \return all channels list 
*
*/

template<class ITYPE> const std::vector<int> CSimpleTaskBase<ITYPE>::allChannelsList()
{
	static std::vector<int> channelList;
	//Khang changed ch to channelList to pass compilation
	//if(ch.size() == 0) 
	if(channelList.size() == 0) 
	{
		for(int i = 0;i < allChannels();i++) 
		{
			channelList.push_back(i);
		}
	}
	return channelList;
}

/**
* readParameters
*
*/

template<class ITYPE> void CSimpleTaskBase<ITYPE>::readParameters() 
{
}

/**
* channels
*
* \return all channels 
*
*/

template<class ITYPE> const std::vector<int>& CSimpleTaskBase<ITYPE>::channels() 
{
	return m_channels;
}

/**
* log
*
* \param s message
* \param l loglevel
*
*/

template<class ITYPE> void CSimpleTaskBase<ITYPE>::log(const std::stringstream& s, LogLevel l )
{

	LogMessage(s.str().c_str(), getLogLevel(l), 0);
	newMsg();
}

/**
* log
*
* \param s message
* \param l loglevel
*
*/

template<class ITYPE> void CSimpleTaskBase<ITYPE>::log(const std::string& str, LogLevel l)
{

	LogMessage(str.c_str(), getLogLevel(l), 0);
 	newMsg();
}

/**
* trace
*
* \param s message
* \param l loglevel
*
*/

template<class ITYPE> void CSimpleTaskBase<ITYPE>::trace(const std::stringstream& s, TraceLevel t)
{
	Trace(s.str().c_str(), getTraceLevel(t), 0);
}  

/**
* trace
*
* \param s message
* \param l loglevel
*
*/

template<class ITYPE> void CSimpleTaskBase<ITYPE>::trace(const std::string& s, TraceLevel t)
{
		Trace(s.c_str(), getTraceLevel(t), 0);
}

/**
* msg
*
* \return message as stream
*
*/

template<class ITYPE> std::stringstream& CSimpleTaskBase<ITYPE>::msg() 
{
	return m_msgStream;
}

/**
* newMsg clear message
*
*/

template<class ITYPE> void CSimpleTaskBase<ITYPE>::newMsg() 
{
	m_msgStream.clear(),
	m_msgStream.str("");
}
	
/**
* msg
*
* \param newStr message to print
* \return message as stream
*
*/

template<class ITYPE> std::stringstream& CSimpleTaskBase<ITYPE>::msg(const std::string& newStr) 
{
	m_msgStream.clear();
	m_msgStream.str("");
	m_msgStream << newStr;return m_msgStream;
}

/**
* measDMM
*
* \return value
*
*/

template<class ITYPE> double CSimpleTaskBase<ITYPE>::measDMM()
{
	double result=0.0;

	if(vm() != 0)
	{
		result = vm()->measRes();
	}
	return (result);
}

/**
* setDMMVoltMode
*
* \param vRange range v
* \param mode  0..3 (standard, high precision, fast, very fast)
* \param sample count of samples
* \param measTime return meastime
*
*/

template<class ITYPE> void  CSimpleTaskBase<ITYPE>::setDMMVoltMode(double vRange, signed int mode, signed int sample, double &measTime)
{
	signed int value = 0;
	double vRng = fabs(vRange);

	if(vm() == 0)
	{
		return;
	}
	
	vm()->setInputImpedance(10.0E+9);
	vm()->setTrigDel(0.0);				// no delay after trigger			
	vm()->setVoltRng(vRng);
	
	switch(mode)
	{
		case 0:		// standard
					value = vm()->setNPLC(Volt, 10);
					measTime = 0.2;
					break;
		case 1:		// high presision
					measTime = 2.0;
					break;
		case 2:		// fast   5,5 digits 1 period
					value = vm()->setNPLC(Volt, 1);	
					measTime = 0.02;
					break;
		case 3:		// very fast
					value = vm()->setNPLC(Volt, 0.2);	
					measTime = 0.002;
					break;
	
		default:  //incorrect;
			
					break;
	}
	
	return;
}

/**
* normToUnit
*
* \param unitStr string
* \param inValue value
* \return multiplier
*
*/

template<class ITYPE> double  CSimpleTaskBase<ITYPE>::normToUnit(const std::string& unitStr,double inValue)
{
	double returnValue = inValue;

	if(unitStr.size())
	{
		std::map< std::string,double >	m_conversionMap;
		
		m_conversionMap["m"] = 1e3;
		m_conversionMap["u"] = 1e6;
		m_conversionMap["n"] = 1e9;
		m_conversionMap["p"] = 1e12;
		m_conversionMap["k"] = 1e-3;
		m_conversionMap["M"] = 1e-6;
		m_conversionMap["G"] = 1e-9;

		signed int r = unitStr.find_first_not_of(" ");
		char unit[2] = {0,0};
		unit[0] = (r == -1)?unitStr[0]:unitStr[r];
				
		std::map< std::string,double >::iterator it = m_conversionMap.find( std::string(unit) );
		
		if(it != m_conversionMap.end())
		{
			returnValue *= it->second;
		} 
	}
	
	return returnValue;
}

template<class ITYPE> void CSimpleTaskBase<ITYPE>::UpdateCharParams()
{
   DiagSupportLib::GetCharParameter("General Parameters/MULTI_WAVE_DIAGS/CHANNEL", m_channel);
}


/**
* runTask
*
* \return result
*
*/

namespace {
	// adapted from TR_NO_INT in evx_typedefs.hxx
	int const MW_TR_NO_INT = (INT_MAX - 17);
}

template<class ITYPE> int CSimpleTaskBase<ITYPE>::runTask()
{
	int 			iSlot;
	unsigned int 	resultPass = 0;
	unsigned int 	resultFail = 0;
	
	char 			attr_string[256];
	char 			attr_upper[256];
	
	std::vector<int> vSlot;

	const char* attr = DiagSupportLib::GetAttributes();  //get attribute value
	
	int size =0;
	while (attr[size]!='\0') size++;
	strncpy(attr_string,attr,size);
	for( int i =0; i < size; i++)
	{
	  attr_upper[i] = toupper(attr_string[i]); // convert attribute to upper case
	}

	const static char* util="UTILITY";

	if(strstr (attr_upper,util)) // check it attribute contains "UTILITY" word
	{
		int res2 = DiagSupportLib::GetCharParameter("UTIL_SLOT",	m_slot);

  		if (res2) // if the slot is valid 
		{
			vSlot.push_back(m_slot); 
		}
		else 
		{
			vSlot.push_back(0);  // push arbitrary slot #
		}
	}
	else
	{
		DiagSupportLib::GetTargetLocation(vSlot);
	}

    if ((vSlot.size() < 1))
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check"); // See diagRegistry.hxx
		m_dlog->DLogFailMessage( TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided." );
		return keTR_ABORTED;
	}

    for(unsigned int n=0; n<vSlot.size(); n++) {
       iSlot   = vSlot[n];
	m_slot 		= iSlot;
        DiagSupportLib::SetSlotNumber(iSlot);
	

	// get Channel from Parameters
	// see call for UpdateCharParams
    //m_channel = 0;

	// get Channels
	
	m_channels.clear(); 	// clear old channel list
/***ks	int id = GetFirstSelectedChannelID();
	
	while((id != -1) && (id < allChannels()))	// for all channels 
	{
		m_channels.push_back(id);
		id = GetNextSelectedChannelID(id);
	}
*/
	for (int id = 0; id< 8; id++) 
	{
		m_channels.push_back(id);
	}

	
	setChannel( allChannels() );
	

	//
	
	CSCInstrumentManager *pIManager = 0;
	
	try
	{
	
		pIManager = CSCInstrumentManager::getIMInstance();
		loadDiagonalResMap(iSlot); // make signals
		pIManager->initInstruments();
		
		// get Tester mode
		
		m_testerMode = (CSCTesterMode::getInstance())->getTesterMode();   
		

		
		pIManager->loadInit();
		pIManager->sot();
		
		// get ServiceMap Interface
		
		CSCRM_ServicesResMapInterfaceImpl* pResMapIfImpl = CSCRM_ServicesResMapInterfaceImpl::getInterface();

		// get MultiWaveType
	
		m_inst = (ITYPE *) pResMapIfImpl->getInstrumentTypePtr( m_intrumentType );
								
		//
		
		if (!m_inst) 
		{
 		    m_dlog->DLogFailMessage(iSlot,0/*channel*/,0/*testID*/, DiagSupportLib::GetExternalName(),"No matching board available.");
			return keTR_ABORTED;
		}
			
		m_signal = channelToSignal(m_channel);
		
		setPass();
		
		try
		{
			bool ret = test();  // lets go (call test)

			if (ret == true)
			{
				resultPass++;
			}
			else
			{
				resultFail++;
			}
		} 
		catch (AbortTestException &e)
		{
			msg("Aborting measurement: ") << e.measurement() << "  test=" << e.testName();
			msg() << "..." << endl;
			m_dlog->DLogFailMessage(iSlot, MW_TR_NO_INT /*channel*/,0/*testID*/,e.testName().c_str(),msg().str().c_str());
			pIManager->eot();
			delete m_vm;
			m_vm = 0;
			pIManager->initCleanup();
			return keTR_ABORTED;

		}
		pIManager->eot();
		delete m_vm;
		m_vm = 0;
		delete m_vm;
		m_vm = 0;
		pIManager->initCleanup();
	
	}
	catch (CSCErrorException &e )
	{
				msg("Error:") << e.getMessage() << " Message:" <<  "Instrument Fail\n";
				m_dlog->DLogFailMessage(iSlot, MW_TR_NO_INT /*channel*/,0/*testID*/,"",msg().str().c_str());
				delete m_vm;
				m_vm = 0;
				
				if(pIManager) 
				{
					pIManager->eot();
					pIManager->initCleanup();
				}
				throw;
	}
	catch (std::domain_error &ex) 
	{
			//    output error description
			msg("") << ex.what() << endl;
			msg() << "Instrument Fail\n";
			m_dlog->DLogFailMessage(iSlot, MW_TR_NO_INT /*channel*/,0/*testID*/,"",msg().str().c_str());
			delete m_vm;
			m_vm = 0;   
			if(pIManager) pIManager->initCleanup();
			m_inst = NULL;
			throw;
	}

	m_title = 1;	// flag to datalog test title

	} 	// end of for(unsigned int n=0; ...
	
	m_inst = NULL;

	m_title = 0;	// reset datalog test title

    if( resultPass == vSlot.size() )
        return keTR_PASSED;
    else if( resultFail )
        return keTR_FAILED;
    else 
        return keTR_ABORTED;
}

/**
* slot
*
* \return slot
*
*/

template<class ITYPE> int CSimpleTaskBase<ITYPE>::slot() 
{
	return m_slot;
}
  
/**
* sig
*
* \return signal
*
*/

template<class ITYPE> csc::SignalID CSimpleTaskBase<ITYPE>::sig() 
{
	return m_signal;
}

/**
* sig
*
* \param channel channel
* \return signal  
*
*/

template<class ITYPE> csc::SignalID CSimpleTaskBase<ITYPE>::sig(csc::UINT32 channel) 
{
	return channelToSignal(channel);
}  

/**
* channel
*
* \return channel  
*
*/

template<class ITYPE> int CSimpleTaskBase<ITYPE>::channel() 
{
	return m_channel;
}  

/**
* setChannel
*
* \param channel  
*
*/

template<class ITYPE> void CSimpleTaskBase<ITYPE>::setChannel(int channel) 
{
	m_channel 	= channel; 
	m_signal 	= channelToSignal(m_channel);
}

/**
* result
*
* \return result  
*
*/

template<class ITYPE> bool CSimpleTaskBase<ITYPE>::result() 
{
	return m_result;
}

/**
* setResult
*
* \param result  
*
*/

template<class ITYPE> void CSimpleTaskBase<ITYPE>::setResult(bool result) 
{
	m_result = result;
}

/**
* setPass
*/

template<class ITYPE> void CSimpleTaskBase<ITYPE>::setPass() 
{
	setResult( true );
}

/**
* setFail
*/

template<class ITYPE> void CSimpleTaskBase<ITYPE>::setFail() 
{
	setResult( false );
}

/**
* vm
*
* \return CSCHP34401AMeter*  
*
*/

template<class ITYPE> CSCHP34401AMeter* CSimpleTaskBase<ITYPE>::vm()
{
		if((m_vm == 0)) 
		{
		m_vm = new CSCHP34401AMeter();
		
		char strRst[100] = "Unable to read Voltmeter ID!";
		int imax = 100;
		
		m_vm->getMeterID(strRst,imax);
		// m_dlog->DLogFailMessage(m_slot,0,0,"CSimpleTaskBase<ITYPE>",strRst);
		m_vm->dmdInit();

        // This line is used for Diamond D40 system.
        // m_vm->connectToBucket(module());
	}
	return m_vm;
}	 

/**
* loopMsmnt
*
* \param passed 
* \return result 
*
*/

template<class ITYPE> bool CSimpleTaskBase<ITYPE>::loopMsmnt(bool passed)
{
	int res = ReportMsrmntResult(passed?keTR_PASSED:keTR_FAILED);
	
	if((res == keCMD_STOP) || (res == keCMD_MAX_FAIL)) 
	{
		throw AbortTestException(GetName());
	} 
	else if(res == keCMD_REPEAT_MEASUREMENT) 
	{
		return true;
	} 
	else 
	{
		return false;
	}
}

/**
* check
*
*/

template<class ITYPE> void CSimpleTaskBase<ITYPE>::check()
{
	if(CheckState() == keCMD_STOP) 
	{
		throw AbortTestException(GetName());
	}
}

/**
* graphRes
*
* \param result result
* \param lowLimit
* \param highLimit
* \return result 
*
*/

template<class ITYPE> std::string CSimpleTaskBase<ITYPE>::graphRes(double result, double lowLimit, double highLimit)
{
	std::string res = "--|-------------|--";
	double limLow = min(lowLimit, highLimit);
	double limHigh = max(lowLimit, highLimit);
	double limDiff = fabs(limHigh - limLow);
	double lowLimMax = limLow - limDiff * 0.1;
	double highLimMax = limHigh + limDiff * 0.1;
	
	if(result <= limLow) {
		if(result <= lowLimMax) {
			res[0] = '<';
		} else {
			int idx1 = static_cast<int>((3.0 / (limLow - lowLimMax)) * (result - lowLimMax));
			idx1 = min(idx1, 2);
			res[idx1] = '*';
		}
	} else if(result >= limHigh) {
		if(result >= highLimMax) {
			res[18] = '>';
		} else {
			int idx1 = static_cast<int>((3.0 / (highLimMax - limHigh)) * (result - limHigh));
			idx1 = min(2, idx1);
			res[idx1+16] = '*';
		}
	} else {
		int idx1 = static_cast<int>((13.0 / limDiff) * (result - limLow));
		idx1 = min(13, idx1);
		res[idx1+3] = '*';
	}
	return res;
}

/**
* gbl
*
* \return gbl 
*
*/

template<class ITYPE> double CSimpleTaskBase<ITYPE>::gbl() 
{
	return m_gbl;
}

/**
* gbh
*
* \return gbh 
*
*/

template<class ITYPE> double CSimpleTaskBase<ITYPE>::gbh() 
{
	return m_gbh;
}

/**
* display
*
* \param data data
* \param caption caption
* \param x x
* \param y y
* \param logX logX
* \param logY logY
*
*/

template<class ITYPE> void CSimpleTaskBase<ITYPE>::display(const std::vector<double>& data, const std::string& caption ,const std::string& x , const std::string& y,bool logX , bool logY )
{
	pid_t id;
	//int count;
	int fildes[2];
	
	pipe(fildes);
	
	if ((id = fork()) == 0) {
	/* we are in the child */
		dup2(fildes[0], 0); /* put read end of pipe into stdin index */
		close(fildes[1]); /* close "write" end of pipe */
		if(execv("/usr/bin/graph", setupGraph("X", caption, x, y, logX, logY,
												true, 0.0, 1.0))) {
			m_dlog->DLogTestMessage(0,"CSimpleTaskBase::display: Unable to execute graph tool.");
			exit(1);
		}
	} else {
		if(id < 0) {
            char szError[1024];
			m_dlog->DLogTestMessage(0,"CSimpleTaskBase::display: Unable to create graph process");
			m_dlog->DLogTestMessage(0,strerror_r(errno, szError, 1024));
			return;
		}
		/* we are in the parent */
		/* close "read" end of pipe */
		close(fildes[0]);
		/* send some data to sort */
		std::stringstream dataStream;
		for(unsigned int i = 0;i < data.size();++i) {
			dataStream << data[i] << endl;
		}
		// cout << "Graph Data:" << endl;
		// cout << dataStream.str();
		write(fildes[1], dataStream.str().c_str(), dataStream.str().size() );
		/* close write end to tell sort we are done */
		close(fildes[1]);
		id = waitpid(-1, NULL, 0); /* wait for child */
	}
	return;
}

/**
* display
*
* \param dspWave dspWave
*
*/

template<class ITYPE> void CSimpleTaskBase<ITYPE>::display(DspWaveform *dspWave)
{
	if(!dspWave)
	{
		m_dlog->DLogTestMessage(0,"CSimpleTaskBase::display: Error, get NULL Pointer as Wave!");
		return;
	}
	
	if(dspWave->getType() != DspWaveform::wftRRect)
	{
		m_dlog->DLogTestMessage(0,"CSimpleTaskBase::display: Error, only wftRRect supported");
		return;
	}
	
	signed int dspLength  		= dspWave->getElementCount();	// element count
	double *dspData 		= dspWave->getDoubleDataPtr();	// double data
		
	std::string dspName 	= dspWave->getName();			// name	
	std::string xUnitName	= dspWave->getXUnits();			// x unit name
	std::string yUnitName	= dspWave->getYUnits();			// y unit name

	if(dspLength && dspData)
	{
		std::vector<double> plotterData;									// data
		plotterData.resize(dspLength);						        // resize
		memcpy(&plotterData[0],dspData,sizeof(double) * dspLength);	// copy
			
		display(plotterData,  dspName.c_str()?dspName.c_str():"NO NAME" , xUnitName.c_str()?xUnitName.c_str():"x" , yUnitName.c_str()?yUnitName.c_str():"y");	// display
	}
	else
	{
		m_dlog->DLogTestMessage(0,"CSimpleTaskBase::display: Error, no Data and/or Zero-Length Wave!");
	}
}

/**
* getNumberOfInstruments
*
* \return number of instruments
*
*/

template<class ITYPE> int CSimpleTaskBase<ITYPE>::getNumberOfInstruments()
{
	int numOfInst = 0;
	CSCTHConfigMap *pTHConfig = CSCTHConfigMap::getInstance();
	CSCTHConfigMap::SlotConfigTable const &slotConfigMaps(pTHConfig->getConfigTable());
	for (CSCTHConfigMap::SlotConfigTable::const_iterator itr(slotConfigMaps.begin()), iEnd(slotConfigMaps.end()); itr != iEnd; ++itr) {
		if (itr->second.get_m_instrumentType() == m_intrumentType) 
			++numOfInst;
	}
	return numOfInst;
}

/**
* getLogLevel
*
* \param l loglevel to check
* \return loglevel
*
*/

template<class ITYPE> int CSimpleTaskBase<ITYPE>::getLogLevel(LogLevel l)
{
	int lOut = keDCLOG_NONE;
	if(l & LOG_PASS) {
		lOut |= keDCLOG_PASS;
	}
	if(l & LOG_FAIL) {
		lOut |= keDCLOG_FAIL;
	}
	if(l == LOG_ALL) {
			lOut = keDCLOG_ALL;
	}
	return lOut;
}

/**
* getTraceLevel
*
* \param l tracelevel to check
* \return tracelevel
*
*/

template<class ITYPE> int CSimpleTaskBase<ITYPE>::getTraceLevel(TraceLevel t)
{
		int lOut;
	if(t & TRACE_VERBOSE) {
			lOut |= keDCTRACE_VERBOSE;
	}
	if(t & TRACE_EXPANDED) {
			lOut |= keDCTRACE_EXPANDED;
	}
	if(t & TRACE_MODERATE) {
			lOut |= keDCTRACE_MODERATE;
	}
	if(t & TRACE_TERSE) {
			lOut |= keDCTRACE_TERSE;
	}
	if(t == TRACE_ALL) {
			lOut = keDCTRACE_ALL;
	}
	return lOut;
}

/**
* setupGraph
*
* \param device device
* \param caption caption
* \param x x
* \param y y
* \param logX logX
* \param logY logY
* \param autoIncrement autoIncrement
* \param start start
* \param increment increment
* \return result
*
*/

template<class ITYPE> char* const* CSimpleTaskBase<ITYPE>::setupGraph(const std::string& device,const std::string& caption,const std::string& x,const std::string& y,bool logX, bool logY,bool autoIncrement,double start,double increment)
{
		static std::vector< std::string > args;
	args.clear();
	args.push_back("graph");
	args.push_back("-T");
	if(device.size() > 0) {
		args.push_back(device);
	} else {
		args.push_back("X");
	}
	if(caption.size() > 0) {
		args.push_back("-L");
		args.push_back(caption);
	}
	if(x.size() > 0) {
		args.push_back("-X");
		args.push_back(x);
	}
	if(x.size() > 0) {
		args.push_back("-Y");
		args.push_back(y);
	}
	if(logX) {
		args.push_back("-l");
		args.push_back("x");
	}
	if(logY) {
		args.push_back("-l");
		args.push_back("y");
	}
	if(autoIncrement) {
		args.push_back("-a");
		std::stringstream tmpStr;
		tmpStr << increment;
		args.push_back(tmpStr.str());
		tmpStr.str("");
		tmpStr << start;
		args.push_back(tmpStr.str());
	}
	delete [] m_args;
	m_args = new char*[args.size()+1];
	for(unsigned int i = 0;i < args.size();++i) {
		m_args[i] = const_cast<char*>(args[i].c_str());
	}
	m_args[args.size()] = 0;
	return m_args;
}
