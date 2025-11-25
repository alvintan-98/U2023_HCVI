//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// dighb_read.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2013-03-04 jfulco
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// dighb
#include "dighb_properties.h"
#include "dighb_driver.h"

// core
#include <boost/multiprecision/cpp_int.hpp>

// lc-comp
#include "cosmlib/numeric/EngValue.h"
#include "testerbus/manager/TesterBusIf.h"

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// NAMESPACES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
using namespace LTXC;
using namespace DIGHB;
using namespace XDB;
using namespace LTXC::HBDIG::SEG1::HBDIG;

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// CLASS DigHbThreadableReader
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
namespace
{
	double cumulativeTime = 0.0;
	int testMode = 0; // 0 = do normal, 1 = force serial, 2 = force threaded.
										// Threadable reader for DigHB capture data.
										//  contains a table based on cards (instrument instances)
										//   each card contains a list of pins to read.
										//    card / pinInfo contains reference to:
										//      . pin info to determine Capture data location in HW.
										//           pointers to utl result buffer where to put data.
										//
										//   data is read from hw per-card / per-pin.
										//    if multi-threading is enabled each card runs in its own thread
										//    otherwise readback / conversion occurs in calling thread.
										//

	class DigHbThreadableReader {
    public:

        // Pin info captured in read setup loop.
        typedef struct {
            const utl_PinSRec* pin;
            double* utlDRef;            // Reference to the Utl structured variable data.
            unsigned long arrSize;            // Raw size of the array.
            unsigned long readSize;
            unsigned long offset;
            double factor;
            double fillVal;
            bool lowPrecision;
            bool goodRead;
        } PinInfo;

        DigHbThreadableReader(const char* wName) : _waveName(wName) {}
        ~DigHbThreadableReader() {}

        void addPin(const PinInfo& pInfo) {
            int busId(pInfo.pin->GetTesterBusResourceItem().getRegisterBus().getUid());
            CardReader* cRdr(_threads[busId]);
            if (!cRdr) 
                _threads.insert(busId, cRdr = new CardReader(*this));
            
            cRdr->addPin(pInfo);
        }

        void waitForDone();

        DigHbThreadableReader(const DigHbThreadableReader&) = delete; // No copies.
        DigHbThreadableReader&operator = (const DigHbThreadableReader&) = delete; // No assignment.

    private:
        // CardReader for each instrument instance, contains pin list for instrument.
        // This object will run the readCapture and processing in a separate thread.
        // This is a managed object.
        class CardReader : public LTXC::Cosmos::FutureData {
            const DigHbThreadableReader& _parent;
            std::vector<PinInfo> _pins;
            const utl_PinSRec* _curPin;
            const utl_PinSRec* _timeoutPin;

            // Only deleteable by base-class destroy method.
            virtual ~CardReader() {}

        public:

            CardReader(const DigHbThreadableReader& p) : _parent(p), _curPin(0), _timeoutPin(0) {}

            void addPin(const PinInfo& pInfo) {
                _pins.push_back(pInfo);
                _pins.back().goodRead = false; // Init goodRead to false.
            }

            // Pin loop from main thread. Must manually setDone state.
            void serialPinLoop() {
                for (unsigned i = 0; i < _pins.size(); ++i)
                    _pins[i].goodRead = doPinCapture(_pins[i]);
                setDone();
            }

            // Method called by FutureData when assigned an active thread.
            void UserCode() {
                for (unsigned i = 0; i < _pins.size(); ++i)
                    _pins[i].goodRead = doPinCapture(_pins[i]);
            }

            bool clearStartedHW();
            void logErrors();

            CardReader(const CardReader&) = delete; // No copies
            CardReader&operator = (const CardReader&) = delete; // No assignment

        private:
            // Code here is running in a thread and MUST BE THREAD_SAFE for everything called.
            bool doPinCapture(const PinInfo& pInfo);
        };

        typedef LTXC::Cosmos::ManagedObjectMap<int, CardReader> ThreadTable;
        ThreadTable _threads; // One thread per segment registerBus. 2 per each digHB

        // Waveform references used to fill in exception messages where needed.
        const char* _waveName;
	};
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DigHbThreadableReader
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void DigHbThreadableReader::waitForDone()
{
    // Multi-thread usable on all system types.  DigHB is PCIe / CPI based, not dependent on StepBus.
    bool forceSerial = false;
    forceSerial |= (_threads.size() < 2); // If only 1 threadable entry, use serial mode.
    forceSerial |= (testMode == 1);

#if 0
    if (testMode == 2) forceSerial = false;
    std::cout<<"DigHb capture readback set to read mode:"
             <<(forceSerial?"Serial":"Threaded")
             <<": threads "<<_threads.size()<< " : mode "<< testMode 
             <<":"<<pthread_self()<<std::endl;
#endif
    
    /*	if (!_threads.empty() && testMode)
        std::cout<<"DigHb capture readback forced to read mode:"
        <<(forceSerial?"Serial":"Threaded") <<":"<<pthread_self()<<std::endl;
    */
	if (forceSerial) {
		for (ThreadTable::const_iterator itr(_threads.begin()), etr(_threads.end()); itr != etr; ++itr)
            itr->second->serialPinLoop();
    }
	else {
        // For threading, assure we have a thread for each item.
        Cosmos::FutureData::ThreadPool::Reserve(_threads.size());

        // For each card (threadable item) trigger execution.
		for (ThreadTable::const_iterator itr(_threads.begin()), etr(_threads.end()); itr != etr; ++itr)
            itr->second->triggerExecution();

        // For each card wait for done, using 5sec as an arbitrary timeout value.
        //  NOTE this is read data so is only dependent on data size, 5 sec is way overkill.
        Cosmos::MicroSecDelay timOut(5000000);
		for (ThreadTable::const_iterator itr(_threads.begin()), etr(_threads.end()); itr != etr; ++itr)
            itr->second->waitForDone(timOut);
    }

    bool hadErr(false); // Remove good pins from startedList to prevent HW lockup.
	for (ThreadTable::const_iterator itr(_threads.begin()), etr(_threads.end()); itr != etr; ++itr)
        hadErr |= itr->second->clearStartedHW();

    if (hadErr) // Log errors ** First error may issue exception.
		for (ThreadTable::const_iterator itr(_threads.begin()), etr(_threads.end()); itr != etr; ++itr)
            itr->second->logErrors();
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DigHbThreadableReader::CardReader
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool DigHbThreadableReader::CardReader::clearStartedHW()
{
	if (!isDone()) {
		_timeoutPin = _curPin; // For timeout, last pin info is fine.
		kill(); // Timeout, kill thread to trigger shutdown.
		return true;
	}
	for (unsigned i = 0; i < _pins.size(); ++i) 
		if (!_pins[i].goodRead)
            return true;

	return hasException();
}

bool DigHbThreadableReader::CardReader::doPinCapture(const PinInfo& pInfo)
{
    // *** This runs in a thread.  Everything used must be thread safe.
    //  printf and digDbg methods are not threadsafe.

    Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
#ifdef DIGHB_DEBUG_TIME
    Cosmos::CpuTickTime startTime;
#endif

	_curPin = pInfo.pin;
	double* dataPtr = pInfo.utlDRef;

#if 0
    hwc.getCOut()<<"\t  #####  Threaded\n"
               //<<"\t  #####  Pin info instance "<<instance<<"\n"
                 <<"\t  #####           site     "<<pInfo.pin->GetSite()<<"\n"
                 <<"\t  #####           slot     "<<pInfo.pin->GetBoardSlot()<<"\n"
                 <<"\t  #####           chan     "<<pInfo.pin->GetBoardChannel()<<"\n"
                 <<"\t  #####           size     "<<pInfo.readSize<<"\n"
		       //<<"\t  #####           offset   "<<offset<<"\n"
                 <<"\t  #####           factor   "<<pInfo.factor<<"\n"
                 <<"\t  #####           dataPtr  "<<dataPtr<<"\n"
                 <<"\t"<<std::endl;
#endif

	Core::Register& reg(hwc.getRegister());
	//const utl_PinSRec& pin = *i_pins;

    int memSize(pInfo.readSize / (pInfo.lowPrecision ? 2 : 1)); 
    Cosmos::ArrayOfInt dataArray((int*) dataPtr, memSize, false); // Use result buffer for DMA so no allocation needed.
        
    // loop to recover from dma interrupt
    long long TryLimit = 3;
    for (int tryCount(TryLimit); tryCount > 0; ) {
        try {
            reg.setResource(_curPin->GetTesterBusResourceItem());

            // start address
            reg.write(DSPDAT_P, (((pInfo.pin->GetInstance() % 2)==0) ? 0x00000000 : 0x04000000) + pInfo.offset);
            // enable read
            reg.write(DSPDAT_ENA, DSPDAT_ENA_ENA_WE | DSPDAT_ENA_ENA);
                
            // burst read
            reg.dmaRead(DSPDAT, dataArray);
            tryCount = 0; // Good dma, terminate try loop.
        }
        catch (LTXC::Cosmos::DmaInterrupt &err) {
            if (--tryCount <= 0) {
                err.prependDetail("DmaInterupt retried "+std::to_string(TryLimit)+" times", true);
                throw err;
            }
        }
        Cosmos::BaseException::clearException();
    }
	// disable read
	reg.write(DSPDAT_ENA, DSPDAT_ENA_ENA_WE);

	// process low/high precision data
	double const calFactor(pInfo.lowPrecision ? (pInfo.factor * 0.5) : (pInfo.factor / 128.0));
	if (pInfo.lowPrecision) {
		short *rawData((short*)dataArray.getBuffer());
		for (int idx(memSize*2); --idx >= 0; ) // Array indexing must walk top down so we do not overwrite HwRead data.
			dataPtr[idx] = ((((int)rawData[idx]) << 1) + 1) * calFactor;
	}
	else {
		for (int idx(memSize); --idx >= 0; ) // Array indexing must walk top down so we do not overwrite HwRead data.
			dataPtr[idx] = (dataArray[idx] + 64) * calFactor;
	}
	// not threadSafe: if (DIGHBDBG) DIGHBDRV->Debug(DEBUG_TRACE, "  LENGTH: SAMPLES=%ld MEM=%ld ARRAY=%ld PRECISION=%s", pInfo.readSize, memSize, pInfo.arrSize, pInfo.lowPrecision ? "LOW" : "HIGH");

	// fill any extra memory in return value with the invalid measure value
	for (unsigned long idx(pInfo.readSize); idx < pInfo.arrSize; idx++)
		pInfo.utlDRef[idx] = pInfo.fillVal;

	// debug time
#ifdef DIGHB_DEBUG_TIME
    Cosmos::CpuTickTime endTime;
    cumulativeTime += Cosmos::SecondsValue(endTime.time(startTime));
    hwc.getCOut() << "  Thread:: MWaveCapture: " << _curPin->GetBoardSlot() << "." << _curPin->GetBoardChannel()
                  << " Thread:"   << pthread_self() << " Size:" << pInfo.arrSize
                  << " ExecTime:" << Cosmos::SecondsValue(endTime.time(startTime))
                  << " CumulativeTime:" << Cosmos::SecondsValue(cumulativeTime) << std::endl;
#endif

	// Pin data is good.
	return true; 
}

void DigHbThreadableReader::CardReader::logErrors()
{
	if (hasException()) { // Exceptions take precidence for errors.
		if (!_curPin)
			_curPin = _pins[0].pin; // Default to first pin if not set.

		if (getBaseException() != 0)
			UTL_ReportError(UTL_ERR_INTERNAL, getBaseException()->what(), *_curPin, "Waveform Name", StringS(_parent._waveName), __FILE__, __LINE__);
		else if (!getStdExceptionString().empty())
			UTL_ReportError(UTL_ERR_INTERNAL, getStdExceptionString().c_str(), *_curPin, "Waveform Name", StringS(_parent._waveName), __FILE__, __LINE__);
		else
			UTL_ReportError(UTL_ERR_INTERNAL, "Requested read of waveform data encountered an unknown exception", *_curPin, "Waveform Name", StringS(_parent._waveName), __FILE__, __LINE__);
	}
	else if (_timeoutPin)
		UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to ReadWaveform in legacy driver timed-out", *_timeoutPin, "Waveform Name", StringS(_parent._waveName), __FILE__, __LINE__);
	else
		for (unsigned i = 0; i < _pins.size(); ++i)
			if (!_pins[i].goodRead)
				UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to ReadWaveform in legacy driver failed", *_pins[i].pin, "Waveform Name", StringS(_parent._waveName), __FILE__, __LINE__);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// READ METHODS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHB_PR_ENVELOPE_POWER
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_DIGHB_PR_ENVELOPE_POWER::Read(const utl_IPinML& pins, FloatM1D& power)
{
	// trace
	if (DIGHBDBG) DIGHBDRV->Debug(DEBUG_TRACE, "UTL_DIGHB_PR_ENVELOPE_POWER::Read()");

	// get register object
	Core::Register &reg(Core::HWContext::getCurrentThreadHWContext().getRegister());

	// loop pins
	utl_IPinMLIter i_pins;
	utl_IRWFloatM1DIter i_power(power, i_pins);
	for (i_pins = pins.Begin(); !i_pins.End(); i_pins++)
	{
		// get pin info
		int instance = (*i_pins).GetInstance();
		DIGHBDRV->SetResource(reg, (*i_pins).GetTesterBusResourceItem(), (*i_pins).GetBoardChannel());

		// save return value
		DIGHBDRV->Write(reg, PWRDAT_P, 0);
		boost::multiprecision::cpp_int pwr1 = DIGHBDRV->Read(reg, PWRDAT);
		boost::multiprecision::cpp_int pwr2 = DIGHBDRV->Read(reg, PWRDAT);
		boost::multiprecision::cpp_int pwr3 = DIGHBDRV->Read(reg, PWRDAT);
		boost::multiprecision::cpp_int pwr = (pwr3 << 64) | (pwr2 << 32) | pwr1;
		*i_power = pwr.convert_to<double>() / (1073709056.25 / (DIGHBDownconversionStatus->GetCache(instance) ? 4.0 : 1.0));
		*i_power /= DIGHBEnvelopePowerWindow->GetCache(instance);
		if (DIGHBDBG) DIGHBDRV->Debug(DEBUG_TRACE, "  POWER=%f", *i_power);  
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHB_PR_OVERRANGE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_DIGHB_PR_OVERRANGE::Read(const utl_IPinML& pins, BoolM1D& overrange)
{
	// trace
	if (DIGHBDBG) DIGHBDRV->Debug(DEBUG_TRACE, "UTL_DIGHB_PR_OVERRANGE::Read()");

	// get register object
	Core::Register &reg(Core::HWContext::getCurrentThreadHWContext().getRegister());

	// loop pins
	utl_IPinMLIter i_pins;
	utl_IRWBoolM1DIter i_overrange(overrange, i_pins);
	for (i_pins = pins.Begin(); !i_pins.End(); i_pins++)
	{
		// get pin info
		DIGHBDRV->SetResource(reg, (*i_pins).GetTesterBusResourceItem(), (*i_pins).GetBoardChannel());

		// save return value
		*i_overrange = DIGHBDRV->Read(reg, DSP_CSR) & DSP_CSR_OVR;
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHB_PR_WAIT
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_DIGHB_PR_WAIT::Read(const utl_IPinML& pins, BoolM1D& wait)
{
	// trace
	if (DIGHBDBG) DIGHBDRV->Debug(DEBUG_TRACE, "UTL_DIGHB_PR_WAIT::Read()");

	// get register object
	Core::Register &reg(Core::HWContext::getCurrentThreadHWContext().getRegister());

	// loop pins
	utl_IPinMLIter i_pins;
	utl_IRWBoolM1DIter i_wait(wait, i_pins);
	for (i_pins = pins.Begin(); !i_pins.End(); i_pins++)
	{
		// get pin info
		DIGHBDRV->SetResource(reg, (*i_pins).GetTesterBusResourceItem(), (*i_pins).GetBoardChannel());

		// read status
		DIGHBDRV->Read(reg, STAT);

		// check if capture is done
		bool timeout = false;
		bool done = using_sim || !(DIGHBDRV->Read(reg, DSP_CSR) & DSP_CSR_CUR);
		if (!done)
		{
			timeval t0, t1;
			gettimeofday(&t0, NULL);
			double wait_time = DIGHBTimeout->GetCache();
			while (!done && !timeout)
			{
				done = !(DIGHBDRV->Read(reg, DSP_CSR) & DSP_CSR_CUR);
				gettimeofday(&t1, NULL); 
				timeout = ((t1.tv_sec + t1.tv_usec / 1e6) - (t0.tv_sec + t0.tv_usec / 1e6)) > wait_time;
			}
		}
		
		// read status
		DIGHBDRV->Read(reg, STAT);

		// save return value
		*i_wait = timeout || !done;
	}
}

// enable/disable threaded reads
#define THREADED_READ
#ifdef THREADED_READ
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHB_PR_WAVEFORM_DATA
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// reads existing data previously captured and currentlly residing in digitizer buffers. Should be used only after the UTL_DIGHB_PR_WAVEFORM_READ property's Write() method was invoked. That method 
// saves a pointer to UTL_DSP_WAVEFORM_READ_STRUCT sent by generic DSP driver and is used here in the UTL_DIGHB_PR_WAVEFORM_DATA::Read() method to control how data is read.
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_DIGHB_PR_WAVEFORM_DATA::Read(const utl_IPinML& pins, FloatM2D& data)
{
	// trace
	if (DIGHBDBG) DIGHBDRV->Debug(DEBUG_TRACE, "UTL_DIGHB_PR_WAVEFORM_DATA::Read(%ld) (threaded)", data.GetSize(1));
		
	// check waveform
	if (_settings == NULL)
	{
		UTL_ReportError(UTL_ERR_INTERNAL, "UTL_DIGHB_PR_WAVEFORM_DATA::Read() was invoked without prior invocation of UTL_DIGHB_PR_WAVEFORM_READ", UTL_VOID, NO_SITES, "Marker", IntS(1),
										__FILE__, __LINE__);
		return;
	}
	else if (!(UTLWM->Contains(_settings->Waveform)))
	{
		UTL_ReportError(UTL_ERR_INTERNAL, "Attempted to read waveform data for an undefined waveform", _settings->Waveform->GetPins(), NO_SITES, "Waveform Name",
										StringS(_settings->Waveform->GetName()), __FILE__, __LINE__);
		_settings = NULL;
		return;
	}

	// get waveform
	//UTL_DSP_WAVEFORM* waveform = _settings->Waveform;

	// simulation
	if (DIGHBDRV->GetPropertyManager()->GetSimulation())
	{
		_overrange.Resize(pins.GetNumPins());

	  // Walk though data checking for overrange.  If any value exceeds the current range, then set simulated overrange flag.
		for (utl_IPinMLIter iter = pins.Begin(); !iter.End(); iter++)
	  {
	    int     instance = (*iter).GetInstance();
	    int     pinIndex = (*iter).GetPinIndex();
	    SITE    site = (*iter).GetSite();
	    unsigned int loop = DIGHBLoopCount->GetCache(instance); 
			unsigned int dataSize = _settings->Waveform->GetPoints()[site] / DIGHBDecimationRatioRead->GetCache(instance);
			bool ddc = DIGHBDownconversionStatus->GetCache(instance);
	    
#if 0
		printf( "\t  #####  HB sim : instance %d\n", instance );
		printf( "\t  #####           pinIndex %d\n", pinIndex );
		printf( "\t  #####           site     %d\n", (int)site );
		printf( "\t  #####           loop     %d\n", loop );
		printf( "\t  #####           dataSize %d\n", dataSize );
				printf( "\t  #####           downConv %d\n", ddc );
#endif

		// double the dataSize if complexWaveform
			if (ddc)
			dataSize *= 2;

	    // if looped measure, adjust dataSize accordingly
			if (loop)
				dataSize = dataSize * loop;

		// assume requested size if applicable
			if (dataSize != _settings->CountM1D[site][pinIndex])
				dataSize = _settings->CountM1D[site][pinIndex];
			if ((unsigned)data.GetSize(1) >= dataSize)
			{
				_overrange[site][pinIndex] = false;
				for (int i = 0; i < data.GetSize(); i++)
					if (data[site][pinIndex][i] > 1.0) 
					{
						_overrange[site][pinIndex] = true;
			  break;
			}
		  }
	  } 

	  // Return the simulation data as the "read" data
		data = _settings->DataM2D;
    }

	// read from hardware
	else 
	{
		UTL_DSP_WAVEFORM* waveform(_settings->Waveform);
		DigHbThreadableReader threadReader(waveform->GetName());
		utl_IPinMLIter iter;
        utl_IRFloatM1DIter    multFacItr(_settings->MultFactor, iter);

	  // Read the waveform data for each pin/site combination	
		for (iter = pins.Begin(); !iter.End(); iter++)
	    {
			// pin info
            DigHbThreadableReader::PinInfo pInfo;
            pInfo.pin      = &(*iter);
            int  instance = pInfo.pin->GetInstance();
            int  pinIndex = pInfo.pin->GetPinIndex();
            SITE site     = pInfo.pin->GetSite();

			// calculate data conversion factor (considering DDC and UTP averaging)
			bool low = DIGHBLowPrecisionMode->GetCache(instance);
			unsigned short read_dec = DIGHBDecimationRatioRead->GetCache(instance);
			bool read_ddc = (DIGHBCarrierRead->GetCache(instance) != 0.0 || DIGHBIFRead->GetCache(instance) != 0.0);
			bool utp_divide = !(_settings->EnableFIR || read_dec > 1 || read_ddc || low);
			bool capt_ddc = DIGHBDownconversionStatus->GetCache(instance);
			unsigned short averages = DIGHBUTPAverages->GetCache(instance);
			double factor = (capt_ddc || read_ddc ? 2.0 : 1.0) / ((double)(utp_divide ? averages : 1) * 32767.5);
			if (_settings->MultFactor != UTL_VOID)
			    factor *= *multFacItr; // multiplied in user factors
			if (DIGHBDBG) DIGHBDRV->Debug(DEBUG_TRACE, "  FACTOR=%f LOW=%c DDC=%c FIR=%c UTP=%d", factor, (low ? 'T' : 'F'), (capt_ddc || read_ddc ? 'T' : 'F'), _settings->EnableFIR ? 'T' : 'F', averages);

			// calculate data size (considering DDC, decimation and loops)
			int loops = DIGHBLoopCount->GetCache(instance);
			unsigned int read_size = waveform->GetPoints()[site] * (capt_ddc || read_ddc ? 2 : 1) * (loops ? loops : 1) / read_dec;
			unsigned int user_size = _settings->CountM1D[site][pinIndex];
			int user_offset = _settings->OffsetM1D[site][pinIndex];// * (capt_ddc || read_ddc ? 2 : 1);
			if (read_size != user_size)
				read_size = user_size;
			unsigned int array_size = data.GetSize(1);
			
			if (DIGHBDBG) 
				DIGHBDRV->Debug(DEBUG_TRACE, "  SIZE: READ=%lu USER=%lu ARRAY=%lu OFFSET=%d LOOPS=%d DDC=%c DEC=%d", read_size, user_size, array_size, user_offset, loops, 
												(capt_ddc || read_ddc ? 'T' : 'F'), read_dec);
			if (array_size < read_size)
			{
				_settings = NULL;
				UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Data variable not large enough to hold waveform data", *pInfo.pin, UTL_VOID, __FILE__, __LINE__);
				return;
			}

			// build structure for read
		    pInfo.fillVal      = DIGHBInvalidMeasureValue->GetCache(instance);
			pInfo.lowPrecision = low;
			pInfo.factor = factor;
			pInfo.readSize = read_size;
			pInfo.arrSize = array_size;
			pInfo.offset = user_offset;
            	
		    // get the data_ptr (pointer to double) to FloatM2D data
			double* data_ptr, *dummy;
			FloatS2DRef tmpRref = data[site];
		    tmpRref.GetPointers(data_ptr, dummy);
			data_ptr += (pinIndex * pInfo.readSize);
		    pInfo.utlDRef = data_ptr; // PinInfo references the UTL array for stuffing the data.

			// register object
			Core::Register& reg(Core::HWContext::getCurrentThreadHWContext().getRegister());
			DIGHBDRV->SetResource(reg, (*(pInfo.pin)).GetTesterBusResourceItem(), (*(pInfo.pin)).GetBoardChannel());

			// HB PAX
			DIGHBDRV->Write(reg, HBDIG_P2, HBDIG_P2_HBP_WE | HBDIG_P2_HBP);

			// FIR filter
			DIGHBDRV->Write(reg, DSPDAT_CSR, DSPDAT_CSR_FILT_ENA_WE | (_settings->EnableFIR ? DSPDAT_CSR_FILT_ENA : 0));
			if (DIGHBDBG) DIGHBDRV->Debug(DEBUG_TRACE, "  FIR FILTER: %s", _settings->EnableFIR ? "ENABLED" : "DISABLED");

			// # of samples
			unsigned int data_size = waveform->GetPoints()[site] * (loops ? loops : 1) * (capt_ddc ? 2 : 1);
			DIGHBDRV->Write(reg, DSPDAT_LEN, (data_size << DSPDAT_LEN_LEN_OFFSET) & DSPDAT_LEN_LEN);
			if (DIGHBDBG) DIGHBDRV->Debug(DEBUG_TRACE, "  LEN=%d [%08X]", data_size, (data_size << DSPDAT_LEN_LEN_OFFSET) & DSPDAT_LEN_LEN);

			// add pin to reader.
            threadReader.addPin(pInfo);
		}

		// do the read of the hw in a thread if possible
		threadReader.waitForDone();
	}

	// reset the pointer to most recent waveform read settings
	_settings = NULL;
		
#ifdef TRACE_DIGHB
    printf("TRACE[DIGHB]=> Leaving UTL_DIGHB_PR_WAVEFORM_DATA::Read\n");
#endif

    return;
}
#endif

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHB_PR_WAVEFORM_SETUP_READ
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_DIGHB_PR_WAVEFORM_SETUP_READ::Read(const utl_IPinML& pins, UTL_GENERIC_STRUCT& value)
{
	// trace
	if (DIGHBDBG) DIGHBDRV->Debug(DEBUG_TRACE, "UTL_DIGHB_PR_WAVEFORM_SETUP_READ::Read()");

	// get reference to structure
	UTL_DSP_WAVEFORM_SETUP_READ_STRUCT& st = (UTL_DSP_WAVEFORM_SETUP_READ_STRUCT&)value;

	// band reject task
	utl_IPinMLIter i_pins;
	if (st.Task == UTL_DSP_WAVEFORM_SETUP_READ_BAND_REJECT_TASK)
		st.BandRejectFilter = DSPFilterTypeM1D(pins.GetNumPins(), DSP_FILTER_BYPASS);

	// filter task
	else if (st.Task == UTL_DSP_WAVEFORM_SETUP_READ_FILTER_TASK)
	{
		utl_IRWEnumM1DIter i_filter(st.Filter, i_pins);
		for (i_pins = pins.Begin(); !i_pins.End(); i_pins++)
			*i_filter = DIGHBFilter->GetCache((*i_pins).GetInstance());
	}

	// filter frequency task
	else if (st.Task == UTL_DSP_WAVEFORM_SETUP_READ_FILTER_FREQUENCY_TASK)
	{
		utl_IRWFloatM1DIter i_frequency(st.FilterFrequency, i_pins);
		for (i_pins = pins.Begin(); !i_pins.End(); i_pins++)
			*i_frequency = DIGHBFilterFrequency->GetCache((*i_pins).GetInstance());
	}

	// range task
	else if (st.Task == UTL_DSP_WAVEFORM_SETUP_READ_RANGE_TASK)
	{
		utl_IRWFloatM1DIter i_range(st.Range, i_pins);
		for (i_pins = pins.Begin(); !i_pins.End(); i_pins++)
			*i_range = 1.0;
	}

	// sample rate task
	else if (st.Task == UTL_DSP_WAVEFORM_SETUP_READ_SAMPLE_RATE_TASK)
	{
		utl_IRWFloatM1DIter i_sample_rate(st.SampleRate, i_pins);
		for (i_pins = pins.Begin(); !i_pins.End(); i_pins++)
			*i_sample_rate = DIGHBSampleRate->GetCache((*i_pins).GetInstance());
	}
}

#ifndef THREADED_READ
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SUPPORT METHODS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHB_PR_WAVEFORM_DATA
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_DIGHB_PR_WAVEFORM_DATA::Read(const utl_IPinML& pins, FloatM2D& data)
{
	// trace
	if (DIGHBDBG) DIGHBDRV->Debug(DEBUG_TRACE, "\t ####### UTL_DIGHB_PR_WAVEFORM_DATA::Read() - non-threaded");

	// register object
	Core::Register &reg(Core::HWContext::getCurrentThreadHWContext().getRegister());

	// save user's container size
	unsigned array_size = data.GetSize(1);

	for (utl_IPinMLIter i_pins = pins.Begin(); !i_pins.End(); ++i_pins)
	{
#ifdef DIGHB_DEBUG_TIME
				Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
				Cosmos::CpuTickTime startTime;
#endif

		// get pin info
		SITE site = (*i_pins).GetSite();
		unsigned short instance = (*i_pins).GetInstance();
		unsigned short pin_index = (*i_pins).GetPinIndex();

		// calculate size and offset
		unsigned int size, offset = 0;
		if (DIGHBWaveformRead->_count == UTL_VOID)
			size = DIGHBPoints->GetCache(instance) * DIGHBLoopCount->GetCache(instance) * (DIGHBDownconversionStatus->GetCache(instance) ? 2 : 1);
		else
		{
			size = DIGHBWaveformRead->_count[site][pin_index];
			offset = DIGHBWaveformRead->_offset[site][pin_index];
		}

		// error if container to big enough
		if (array_size < size)
		{
			UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, "Data variable not large enough to hold waveform data", DIGHBDRV->GetHardwareType(), "Property", GetName(), __FILE__, __LINE__);
			return;
		}

		// prepare data pointer
		double* data_ptr, *dummy;
		FloatS1DRef data_ref = data[site][pin_index];
		data_ref.GetPointers(data_ptr, dummy);

#if 0
		printf( "\t  #####  Non-Threaded\n" );
		printf( "\t  #####  Pin info instance %d\n", instance );
		printf( "\t  #####           index    %d\n", pin_index );
		printf( "\t  #####           site     %d\n", (*i_pins).GetSite() );
		printf( "\t  #####           slot     %d\n", (*i_pins).GetBoardSlot() );
		printf( "\t  #####           chan     %d\n", (*i_pins).GetBoardChannel() );
		printf( "\t  #####           size     %d\n", size );
		printf( "\t  #####           offset   %d\n", offset );
		printf( "\t  #####           factor   %8.4f\n", factor   );
		printf( "\t  #####           dataPtr  %p\n", data_ptr );
		printf( "\t" );
#endif
                Cosmos::ArrayOfInt dataArray( size );

                // loop to recover from dma interrupt
                long long TryLimit = 3;
                for (int tryCount(TryLimit); tryCount > 0; ) {
                    try {
                        // program start address (based on offset) and perform read
                        DIGHBDRV->SetResource(reg, UTLTBT->getTesterBusResource(*i_pins));
                        DIGHBDRV->Write(reg, MEMDAT_P, (((instance % 2) == 0) ? 0x00000000 : 0x04000000) + offset);
                        reg.dmaRead(MEMDAT, dataArray);
                        tryCount = 0; // Good dma, terminate try loop.
                    }
                    catch (LTXC::Cosmos::DmaInterrupt &err) {
                        if (--tryCount <= 0) {
                            err.prependDetail("DmaInterupt retried "+std::to_string(TryLimit)+" times", true);
                            throw err;
                        }
                    }
                    Cosmos::BaseException::clearException();
                }



		// convert data to volts
		double factor = (DIGHBDownconversionStatus->GetCache(instance) ? 2.0 : 1.0) * (DIGHBConverterRate->GetCache(instance) > SWITCH_CONVERTER_RATE ? 4.0 : 1.0) / 
			              ((double)DIGHBUTPAverages->GetCache(instance) * 32767.5);
		for (unsigned int idx = 0 ; idx < dataArray.size(); idx++)
		{
			double voltage = ((double)(dataArray[ idx ]) / 128.0 + 0.5) * factor;
			*data_ptr++ = voltage;
			if (DIGHBDBG) DIGHBDRV->Debug(DEBUG_MEMORY, "  [%08X] %08X %12.9f", idx, dataArray[idx], voltage);
#if 0
			if ( idx < 100 )
			{
				printf ( "\t  Non-threaded Instance %4d : idx %4d  ==>> %10.8f\n", instance, idx, voltage ); 
			}
#endif
		}

#ifdef DIGHB_DEBUG_TIME
			Cosmos::CpuTickTime endTime;
				cumulativeTime += Cosmos::SecondsValue(endTime.time(startTime));
			hwc.getCOut() <<"  Non-Thread:: MWaveCapture: "<< (*i_pins).GetBoardSlot()<<"."<< (*i_pins).GetBoardChannel()
							 <<" Thread:"<<pthread_self()<<" Size:"<< size
							 <<" ExecTime:"<<Cosmos::SecondsValue(endTime.time(startTime))
							 <<" CumulativeTime:"<<Cosmos::SecondsValue(cumulativeTime)
										<< std::endl;
#endif
	}
}
#endif

