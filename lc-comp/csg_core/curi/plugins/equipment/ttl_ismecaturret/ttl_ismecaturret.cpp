// Copyright (c) 2008, Credence Systems Corporation, Integration Software Group
//
//   ttl_mxCtrl.cpp :
//
 /*!
 * \addtogroup ttl_mxCtrlDriver ttl_mxCtrl
 * \ingroup curiEquipModules
 *
 * This driver is used to implement the signals used with a TTL PCI card
 * for prober and handler control. For full information, see
 * \ref curiTTLProtocol.
 */

#include <cmos_curi_platform.h>
#include <cmos_curi_types.h>
#include <cmos_curi_equipment.h>
#include <cmos_PrecisionTimer.h>
#include <sstream>

#define DEBUG_OUTPUT_  0

#if DEBUG_OUTPUT_
	#include "logdbg.h"
#endif

/*
#if (defined(WIN32) || defined(_WINDOWS))
	#define _SLEEP_MSEC_(a) Sleep(a)
#else
	#define _SLEEP_MSEC_(a) usleep(a*1000)
#endif
*/
enum TTL_clearSot {
	NO_CLEAR = 0,
	BEFORE_EOT,
	AFTER_EOT
};

static const int32_t NOT_READY = 0;
static const int32_t FINAL_TEST = 1;
static const int32_t RETEST = 2;
static const int32_t QA_RETEST = 3;


class SSitesState
{
public:
	i2iMap     mapSites;
	char	   testTypes[8];

	SSitesState()
	{
		memset(testTypes, 0, 8);
	}

	SSitesState(SSitesState& src)
	{
		mapSites.swap(src.mapSites);
		memcpy(testTypes, src.testTypes, 8);
	}

	void Clear()
	{
		memset(testTypes, 0, 8);
		mapSites.clear();
	}

	void SetType(unsigned int ndx, char type)
	{
		if(ndx < 8)
			testTypes[ndx] = type;
	}

	char GetType(unsigned int ndx)
	{
		if(ndx >= 8)
			ndx = 0;

		return testTypes[ndx];
	}

	char GetType()
	{
		char type = static_cast<char>(NOT_READY);
		int ndx = 8;
		while(ndx--)
		{
			if(type < testTypes[ndx])
				type = testTypes[ndx];
		}

		return type;
	}

	SSitesState& operator=(SSitesState& src)
	{
		mapSites.swap(src.mapSites);
		memcpy(testTypes, src.testTypes, 8);

		return *this;
	}
};


class sitesFiFoStack
{
public:
	sitesFiFoStack() 
		: m_pBuffer(0)
		, m_nTotal(0)
		, m_start(0)
		, m_count(0)
	{
	}

	sitesFiFoStack(int numSites) 
		: m_pBuffer(0)
		, m_nTotal(0)
		, m_start(0)
		, m_count(0)
	{
		if(numSites >= 0)
		{
			Init(numSites);
		}
	}

	virtual ~sitesFiFoStack()
	{
		ClearBuffer();
	}

	void ClearBuffer()
	{
		if(m_pBuffer)
		{
			delete[] m_pBuffer;
			m_pBuffer = 0;
		}
	}

	void Init(int size)
	{
		ClearBuffer();
		m_nTotal = size;
		m_pBuffer = new SSitesState[m_nTotal];
	}

	bool IsEmpty()
	{
		return (0 == m_count);
	}

	bool Push(SSitesState& devices)
	{
		if(m_count >= m_nTotal)
			return false;

		int ndx = (m_start + m_count) % m_nTotal;
		m_pBuffer[ndx] = devices;
		++m_count;

		return true;
	}

	bool Pop(SSitesState& devices)
	{
		if(m_count == 0)
			return false;

		devices = m_pBuffer[m_start];
		m_pBuffer[m_start].Clear();

		m_start = ++m_start % m_nTotal;
		--m_count;

		return true;
	}

protected:
	SSitesState*    m_pBuffer;
	int				m_nTotal;
	int				m_start;
	int				m_count;
};


class ttl_IsmecaTurret : public curi::plugins::equipment
{
private:
    uint32_t m_maxSites;
    uint32_t m_activeSites;
	bool m_sendPassFailStatus;
	TTL_clearSot m_clearSOT;
	uint32_t m_wait_active_sites;
	cmos_PrecisionTimer m_waitForSitesTimer;
	std::map <int, bool> m_currentReviewSites;
    bool m_primeTimer;
//	bool m_bTurretShifted;
	int  m_cntRetests;

	unsigned int    m_maskEmptyStations;
	unsigned int    m_maskLastSites;
	unsigned int    m_maskLastQaRetestSites;
	bool			m_bQaMaskUpdated;
	int			    m_cntShifts;
	sitesFiFoStack  m_stackSites;

	#if DEBUG_OUTPUT_
		CLogToFile	m_Log;
	#endif
	uint32_t   m_maskValidSites;
	int				m_nDelayShiftAck;
	bool			m_bClearLatchAfterShiftAck;
	int				m_nDelayAtGetSitesReady;

public:
	ttl_IsmecaTurret(curi::plugins::equipment_controller& ctrl) : curi::plugins::equipment(ctrl)
    {
        driverID("Ismeca Turret TTL");
        driverRevision("1.0") ;
        m_maxSites = 4; 
		m_activeSites = 1;
        m_wait_active_sites = 0;
		m_sendPassFailStatus = false;
		m_clearSOT = NO_CLEAR;
		m_primeTimer = true;
//		m_bTurretShifted = false;
		m_cntRetests = 0;
		m_currentReviewSites.clear();
		m_maskLastSites = 0;
		m_maskEmptyStations = 0;
		m_maskLastQaRetestSites = 0;
		m_bQaMaskUpdated = false;
		m_cntShifts = 0;
		m_maskValidSites = 0;
		m_nDelayShiftAck = 0;
		m_bClearLatchAfterShiftAck = false;
		m_nDelayAtGetSitesReady = 0;
    }

    bool InitEquipment(void)
	{
        CURI_LONG value;
		m_primeTimer = true;
        m_wait_active_sites = 0;

		#if DEBUG_OUTPUT_
			std::string strLogFile("");
			ctrl().getS("Log To File", strLogFile);

			// m_Log will get disabled if strLogFile is empty
			if(m_Log.Init(strLogFile.c_str()))
			{
				m_Log << "Starting Ismeca Turret driver v.1.0 ..." << g_szEndline;
			}
		#endif

		if (ctrl().getL("Wait For Active Sites", value))
		{
            m_wait_active_sites = value;
        }

		m_currentReviewSites.clear();
        if (ctrl().getL("Sites Supported", value))
		{
			#if DEBUG_OUTPUT_
				m_Log << "Total number of stations: " << (int)value << g_szEndline;
			#endif

            m_maxSites = value;
        }
        ctrl().sitesSupported(m_maxSites);

		m_stackSites.Init((int)m_maxSites);

		std::string strV("");
        m_clearSOT = NO_CLEAR;
		if (ctrl().getS("Clear SOT Latches", strV))
		{
			if (_STRNICMP_("Before EOT", strV.c_str()) == 0) 
				m_clearSOT = BEFORE_EOT;
			else if (_STRNICMP_("After EOT",  strV.c_str()) == 0)
				m_clearSOT = AFTER_EOT;
		}

		bool b = false;
		if (ctrl().getB("Use Pass Fail Status Lines", b)) 
			m_sendPassFailStatus = b;

        if (ctrl().getL("Shift Acknowledge Delay", value))
		{
			#if DEBUG_OUTPUT_
				m_Log << "Shift acknowledge delay: " << (int)value << g_szEndline;
			#endif

            m_nDelayShiftAck = value;
        }

        if (ctrl().getL("SOT Pause Length", value))
		{
			#if DEBUG_OUTPUT_
				m_Log << "Additional delay between getSitesReady: " << (int)value << g_szEndline;
			#endif

            m_nDelayAtGetSitesReady = value;
        }

		m_bClearLatchAfterShiftAck = false;
		if (ctrl().getB("Clear After Shift", b)) 
		{
			m_bClearLatchAfterShiftAck = b;
			#if DEBUG_OUTPUT_
			m_Log << "Clear After Shift: " << (b ? "true" : "false") << g_szEndline;
			#endif

		}

		InitEmptyStations();

		// Filter out pins for extra stations for not to get noise if they are not grounded
		m_maskValidSites = 0;
	    uint32_t numDuts = ctrl().sitesSupported();

		for(unsigned int i=0;  i < numDuts;   ++i)
		{
			m_maskValidSites = (m_maskValidSites << 1) | 1;
		}
		m_maskValidSites &= ~m_maskEmptyStations;

		#if DEBUG_OUTPUT_
			m_Log << g_szEndline << LocalOutput::endl;
		#endif
        
		return true;
    }

	bool InitEmptyStations()
	{
		std::string strEmptStations;
        m_maskEmptyStations = 0;
		if (ctrl().getS("Empty Stations", strEmptStations))
		{
			// Parse m_maskEmptyStations from "Empty Stations" value from syntax like "2", or "2,4,7"
			// Spaces ignored, order is not important.
			const char* ptr = strEmptStations.c_str();

			#if DEBUG_OUTPUT_
				if(ptr  &&  *ptr)
					m_Log << "List of empty stations: " << ptr << LocalOutput::endl;
			#endif

			int ndxSite = 0;
			while(*ptr)
			{
				while(*ptr  &&  *ptr == ' ')
					ptr++;

				while(*ptr  &&  !isdigit(*ptr))
					ptr++;

				while(*ptr  &&  isdigit(*ptr))
				{
					ndxSite = (ndxSite * 10) + (*ptr - '0');
					++ptr;
				}

				if(ndxSite > 0)
				{
					m_maskEmptyStations |= 1 << (ndxSite - 1); // Conversion from 1-based "Empty Stations" value to 0-based site mask
					ndxSite = 0;
				}

				while(*ptr  &&  *ptr == ' ')
					ptr++;

				if(*ptr == ',')
					ptr++;
			}

			return true;
		}

		return false;
	}


    bool ShutdownEquipment(void) 
	{
		#if DEBUG_OUTPUT_
			m_Log << g_szEndline << "END OF WORK (Driver stopped)" << LocalOutput::endl;
		#endif

		return true;
	}


    bool StartAutoTest(void) 
	{
		std::string l_ClearRead("START TEST");
		ctrl().directCommand("Clear Read" , l_ClearRead);    		
		// The active sites will be used for the inter-site timer, we must check against the tester sites also.
        m_activeSites = ctrl().testerAsyncGroupSize() * ctrl().testerSyncGroupSize();
		if (m_activeSites > (uint32_t) ctrl().sitesSupported()) 
			m_activeSites = ctrl().sitesSupported();
		m_currentReviewSites.clear();
		m_primeTimer = true;
        return true;
    }

	bool waitForMoreSites(void) 
	{
		if ((m_activeSites == 1) || (m_currentReviewSites.size() >= m_activeSites)) 
			return false;
		if (!m_wait_active_sites) 
			return false;
		if ((m_currentReviewSites.size() == 0) || m_primeTimer) 
		{ // No sites, or eot primed the timer, so reset the inter-site timer.
			m_waitForSitesTimer.reStart();
			m_primeTimer = false;
			return true;
		}
		m_waitForSitesTimer.mark();
		bool needWait = (m_wait_active_sites > ((uint32_t)((m_waitForSitesTimer.getRunTime().tv_sec * 1000) + (uint32_t)(m_waitForSitesTimer.getRunTime().tv_usec / 1000))));
		if (!needWait) 
			m_primeTimer = true;
		
		return needWait;
	}

//	bool writeTTL(unsigned long port, unsigned long data);

	bool onLotEnd(const std::string& ID, CURI_LONG num);
	// bool onLotStart(std::string& lotID, long& lotNumber); // onLotStart comes AFTER first non-empty GetSitesReady. No use.
    bool GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt);
    bool BinOut(const binInfoArray& binMap);
	bool CheckEmptyStations(uint32_t activeSites, uint32_t qaRetestSites, i2iMap &activeDuts, 
							InterfaceControlEvent & evt, SSitesState& devicesFromRobot);
	bool SubmitSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt, SSitesState& devicesFromRobot);
};


CMOS_CURI_REGISTER_EQUIPMENT curi_register_equipment(curi::plugins::equipment_controller& ctrl)
{
    ttl_IsmecaTurret *theHandler = new ttl_IsmecaTurret(ctrl);
    return theHandler;
}


CMOS_CURI_CLEAR_EQUIPMENT curi_clear_equipment(curi::plugins::equipment* thisRobot)
{
    if (NULL == thisRobot) 
		return false;
    delete (ttl_IsmecaTurret *) thisRobot;

    return true;
}

bool ttl_IsmecaTurret::onLotEnd(const std::string& lotID, CURI_LONG lotNumber)
{

	m_cntRetests = 0;
	m_maskLastSites = 0;
	m_maskLastQaRetestSites = 0;
	m_bQaMaskUpdated = false;
	m_cntShifts = 0;

	#if DEBUG_OUTPUT_
		m_Log << g_szEndline << "                          CURI: onLotEnd(\"" << lotID.c_str() << "\", " << lotNumber << ") received " << LocalOutput::endl; ;
	#endif

	return curi::plugins::equipment::onLotEnd(lotID, lotNumber);
}

bool ttl_IsmecaTurret::GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt)
{
	SSitesState devicesFromRobot;

	// See if we have cashed devices for empty sites and return it
	if(m_stackSites.Pop(devicesFromRobot))
	{
		// m_cntShifts -s suppposed to be 0 here (Reset after cashing sites)
		return SubmitSitesReady(activeDuts, evt, devicesFromRobot);
	}

	if(m_nDelayAtGetSitesReady > 0)
		_SLEEP_MSEC_(m_nDelayAtGetSitesReady);

	std::string sSignalSotQaRetestShift("START TEST");

    if (!ctrl().curiRead(sSignalSotQaRetestShift)) 
		return false;

    uint32_t gotSignal = (unsigned int) strtoul(sSignalSotQaRetestShift.c_str(), NULL, 16);


	// See if shift occured
	if(gotSignal & 0x010000)
	{
		#if DEBUG_OUTPUT_
			m_Log << m_Log.GenerateOutpItemID() << ":  --> SHIFT  (full signal: " << LocalOutput::hex << (int)gotSignal << LocalOutput::dec << ")" << LocalOutput::endl; 
		#endif

		try
		{
			#if DEBUG_OUTPUT_
				m_Log << m_Log.GenerateOutpItemID() << ":  <-- SHIFT ACK (0x0F - always for all sites)" << LocalOutput::endl; 
			#endif

			if(m_nDelayShiftAck > 0)
				_SLEEP_MSEC_(m_nDelayShiftAck);

			// Send acknowledge
			ctrl().curiWrite("SHIFT_ACK:0xF");
//			m_bTurretShifted = true;
			m_cntRetests = 0;
			++m_cntShifts;
			m_bQaMaskUpdated = false;

			// Clear latch
			if(m_bClearLatchAfterShiftAck)
			{
				std::string l_ClearRead("START TEST");
				ctrl().directCommand("Clear Read" , l_ClearRead);
			}
		}
		catch(...)
		{
			// What to do if acknowledge failed?
		}

		return false;
	}

	uint32_t numDuts = ctrl().sitesSupported();
    if (numDuts > m_maxSites) 
	{
		numDuts = m_maxSites; // Local numDuts modification, does not affect value outside this function.
	}

	uint32_t activeSites = (gotSignal & m_maskValidSites);  //(gotSignal & 0x0F);
//	unsigned long qaRetestSites = ((gotSignal & maskValidBits) >> 8); //((gotSignal & 0x0FF00) >> 8);
	uint32_t qaRetestSites = ((gotSignal >> 8) & m_maskValidSites);

    if (0 == activeSites   &&   0 == m_currentReviewSites.size()) 
	{
//		// See if we have cashed devices for empty sites and return it
//		if(m_stackSites.Pop(devicesFromRobot))
//		{
//			// m_cntShifts -s suppposed to be 0 here (Reset after cashing sites)
//			return SubmitSitesReady(activeDuts, evt, devicesFromRobot);
//		}

		#if DEBUG_OUTPUT_
			if(gotSignal)
			{
				m_Log << "                      >>> Signal received: " << LocalOutput::hex << (int)gotSignal << LocalOutput::dec ;
				m_Log << "  - (No valid pins. Ignoring...)" << LocalOutput::endl;
			}
		#endif

		if(gotSignal)
		{
			// Clear latch
			std::string l_ClearRead("START TEST");
			ctrl().directCommand("Clear Read" , l_ClearRead);
		}

		return false;
	}

	#if DEBUG_OUTPUT_
	////////////////////// DEBUG LOG ////////////////////////////////
		m_Log << m_Log.GenerateOutpItemID() << ":  --> SOT  " << LocalOutput::hex;

		if(activeSites != 0)
		{
			m_Log << (int)activeSites;
			if(qaRetestSites != 0)
				m_Log << ",  ";
		}

		if(qaRetestSites != 0)
		{
			m_Log << "( " << qaRetestSites << "  QA retest )"; 
		}

		m_Log <<  "   (pure signal: " << LocalOutput::hex << (int)gotSignal << LocalOutput::dec << ")" << LocalOutput::dec;
	/////////////////////////////////////////////////////////////////
	#endif

    unsigned int i;
	uint32_t bitMask = 1;
	int32_t siteTestType = NOT_READY;
	int32_t allSitesTestType = NOT_READY;

    for (i = 0;   i < numDuts;   ++i)
	{
		siteTestType = NOT_READY;
        if (activeSites & bitMask)
		{
            m_currentReviewSites[i] = true;

			siteTestType = (m_cntShifts > 0   ?   FINAL_TEST : RETEST);

			if (qaRetestSites & bitMask)
			{
			   siteTestType = QA_RETEST;
			}
        }

		devicesFromRobot.SetType(i, (char)siteTestType);
//		ctrl().setL(i, sSiteToken,  siteTestType);

//		if(allSitesTestType < siteTestType)
//			allSitesTestType = siteTestType;

		bitMask <<= 1;
    }

//	ctrl().setL(sAllSitesToken, allSitesTestType);

	if (waitForMoreSites())  // right now do not understand well what this is for. Counting that it is always false
	{
		#if DEBUG_OUTPUT_
			m_Log << "           waiting for more sites..." << LocalOutput::endl;
		#endif

		return false;
	}

	std::map <int, bool>::iterator iter;
	++m_cntRetests;

	for (iter = m_currentReviewSites.begin(); iter != m_currentReviewSites.end(); iter++)
	{
		if (true == iter->second)
		{
			devicesFromRobot.mapSites[iter->first] = m_cntRetests;
//			activeDuts[iter->first] = m_cntRetests;
//			evt = START_DEVICE;
        }
	}

//	if (activeDuts.size() > 0)
	if (devicesFromRobot.mapSites.size() > 0)
	{
        m_currentReviewSites.clear(); // just to be sure.
	}


	// Look if we have to process empty stations
	bool bResult = CheckEmptyStations(activeSites, qaRetestSites, activeDuts, evt, devicesFromRobot);

	// Reset shift counter
	// m_cntShifts = 0;  // Better do it at EOT

	return bResult;

//    return (START_DEVICE == evt);
}

bool ttl_IsmecaTurret::SubmitSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt, SSitesState& devicesFromRobot)
{
	static std::string sSiteToken("SiteTestType");
	static std::string sAllSitesToken = ("TestType");

	activeDuts.swap(devicesFromRobot.mapSites);

	int32_t type = NOT_READY;
	int ndx = 8;
	while(ndx--)
	{
		type = static_cast<int32_t>(devicesFromRobot.GetType(ndx));
		if(type != NOT_READY)
		{
			// Set "SiteTestType" value
			ctrl().setL(ndx, sSiteToken,  type);
			evt = START_DEVICE;
		}
	}

	// Set "TestType" value
	ctrl().setL(sAllSitesToken, static_cast<int32_t>(devicesFromRobot.GetType()));

	#if DEBUG_OUTPUT_
	///////////////// DEBUG LOGS ////////////////////////////////
		int site = 0;
		i2iMap::const_iterator iter;

		m_Log << g_szEndline << "                          CURI: getSitesReady() returns sites ";
		for(iter = activeDuts.begin();    iter != activeDuts.end();    iter++)
		{
			site = (*iter).first;
			m_Log << site << ", ";
		}
		m_Log << "  (type = ";
		switch(static_cast<int32_t>(devicesFromRobot.GetType()))
		{
			case FINAL_TEST:	m_Log << "Final Test";
								break;

			case RETEST:		m_Log << "Retest";
								break;

			case QA_RETEST:		m_Log << "QA Retest";
								break;

			default:			m_Log << "<unknown?>";
		}
		m_Log << " )" << LocalOutput::endl;
	//////////////////////////////////////////////////////////////////////
	#endif

	return true;
}

bool ttl_IsmecaTurret::CheckEmptyStations(uint32_t activeSites, uint32_t qaRetestSites, 
										  i2iMap &activeDuts, InterfaceControlEvent & evt, 
										  SSitesState& devicesFromRobot)
{
	if(0 == m_maskEmptyStations)
	{
		// QA retest flag is supposed to have already been covered and cashed in devicesFromRobot::testTypes in this case
		m_maskLastSites = static_cast<unsigned int>(activeSites);
		m_maskLastQaRetestSites = static_cast<unsigned int>(qaRetestSites);

		return SubmitSitesReady(activeDuts, evt, devicesFromRobot);
	}

	// We have empty stations set
	if(m_cntShifts == 0)
	{
		uint32_t maskQAretestsToAdd = 0;
//		if(!m_bQaMaskUpdated)
//		{
//			// In this case m_maskLastQaRetestSites corresponds to position before last shift,
//			// while m_maskLastSites corresponds to current position
//			m_maskLastQaRetestSites = (m_maskLastQaRetestSites << 1) & m_maskLastSites & 0xFF;
//			m_bQaMaskUpdated = true;
//		}

		maskQAretestsToAdd = (m_maskLastSites & m_maskEmptyStations & m_maskLastQaRetestSites);

		if(0 != maskQAretestsToAdd)
		{
			int ndx = 8;
			uint32_t mask = 0x10;
			while(ndx--)
			{
				if(maskQAretestsToAdd & mask)
				{
					devicesFromRobot.SetType(ndx, (char)QA_RETEST);
				}
			}
		}

		m_maskLastQaRetestSites = qaRetestSites | maskQAretestsToAdd;
		m_bQaMaskUpdated = true;

		return SubmitSitesReady(activeDuts, evt, devicesFromRobot);
	}

	// Here we have at least one shift

	uint32_t maskFTstateToFake = 0;
//	unsigned long maskNewQAState = m_maskLastQaRetestSites;
//	unsigned long maskNewState = m_maskLastSites;

	int nShifts = m_cntShifts;
	while(nShifts--)
	{
		if(!m_bQaMaskUpdated)
		{
			// We may have missed QAretest on empty stations for the position before this shift(s)
			// At this point m_maskLastSites shows positions before shift(s)
			uint32_t maskQAretestsToAdd = (m_maskLastSites & m_maskLastQaRetestSites & m_maskEmptyStations);
			m_bQaMaskUpdated = true;

			if(maskQAretestsToAdd)
			{
				SSitesState missedQaRetestOnLastPosition;

				int ndx = 8;
				uint32_t mask = 0x80;
				while(ndx--)
				{
					if(maskQAretestsToAdd & mask)
					{
						missedQaRetestOnLastPosition.SetType(ndx, (char)QA_RETEST);
						missedQaRetestOnLastPosition.mapSites[ndx] = 2;
					}
					mask >>= 1;
				}

				m_stackSites.Push(missedQaRetestOnLastPosition);
			}
		}

		// Make virtual shift
		m_bQaMaskUpdated = false;
		m_maskLastSites = (m_maskLastSites << 1) & 0xFF;
		m_maskLastQaRetestSites = (m_maskLastQaRetestSites << 1) & 0xFF;

		maskFTstateToFake = m_maskLastSites & m_maskEmptyStations;

		if(0 != maskFTstateToFake)
		{
			SSitesState newFTstateToFake;

			if(0 == nShifts)
			{
				newFTstateToFake = devicesFromRobot;
			}

			int ndx = 8;
			uint32_t mask = 0x80;
			while(ndx--)
			{
				if(maskFTstateToFake & mask)
				{
					newFTstateToFake.SetType(ndx, (char)FINAL_TEST);
					newFTstateToFake.mapSites[ndx] = 1;
				}
				mask >>= 1;
			}

			m_stackSites.Push(newFTstateToFake);
		}
		else if(0 == nShifts)  // Last shift
		{
			m_stackSites.Push(devicesFromRobot);
		}
	}

	if(!m_stackSites.IsEmpty())
	{
		m_stackSites.Pop(devicesFromRobot);  // FIFO first
	}

	m_maskLastSites = maskFTstateToFake | activeSites;
	
	return SubmitSitesReady(activeDuts, evt, devicesFromRobot);
}

#define USE_SEPARATE_EOT_AND_END_TEST    0

bool ttl_IsmecaTurret::BinOut(const binInfoArray& binMap)
{
	#if DEBUG_OUTPUT_
		m_Log << "                          CURI: BinOut() received - ";

		binInfoArray::const_iterator it;
		for (it = binMap.begin(); it != binMap.end(); it++) 
		{
			m_Log << it->second.siteNumber << ":" << LocalOutput::hex << it->second.hardBin << LocalOutput::dec << ", ";
		}
		m_Log << "Total " << binMap.size() << " sites)";

		m_Log << "   Soft bins: ";
		for (it = binMap.begin(); it != binMap.end(); it++) 
		{
			m_Log << it->second.siteNumber << ":" << LocalOutput::hex << it->second.softBin << LocalOutput::dec << "id='" << it->second.softBinID << "', ";
		}
	#endif

	m_currentReviewSites.clear(); // just to be sure.
	m_primeTimer = true;

    uint32_t numDuts = ctrl().sitesSupported();
    if (numDuts > m_maxSites) 
	{
		numDuts = m_maxSites; // Local numDuts modification, does not affect value outside this function.
	}

	if(binMap.size() < 1) 
	{
		#if DEBUG_OUTPUT_
			m_Log << "(no bins given)" << LocalOutput::endl;
		#endif

		return false;
	}

    std::ostringstream writeBuffer;

    // Now sequence through the binning

    binInfoArray::const_iterator iter;

	uint32_t l_pass = 0x00;
	uint32_t l_fail = 0x00;
	uint32_t maskSite = 0;

	#if USE_SEPARATE_EOT_AND_END_TEST 
		uint32_t maskEOT = 0x00;
	#endif

	writeBuffer << "END TEST: ";
    uint32_t hBin = 0xFF, curSite = 0;

    for (iter = binMap.begin(); iter != binMap.end(); iter++) 
	{
        curSite = iter->second.siteNumber;
		maskSite = (0x01 << curSite);
		if (TEST_PASS == iter->second.status) 
			l_pass |= maskSite;
		else                                  
			l_fail |= maskSite;

		// Write bin data for only the last bin
		#if USE_SEPARATE_EOT_AND_END_TEST
			if(curSite == numDuts - 1)
			{
				hBin = iter->second.hardBin;
				writeBuffer << " " << curSite << ",0x" << std::hex << hBin << std::dec;
			}
			else
			{
				maskEOT |= maskSite;
			}
		#else
				hBin = iter->second.hardBin;
				writeBuffer << " " << curSite << ",0x" << std::hex << hBin << std::dec;
		#endif
    }

	bool ok = true;
	if (m_sendPassFailStatus)
	{
		char pfStatus[1024];
		sprintf(pfStatus, "PASS FAIL: 0x%lX 0x%lX", l_pass, l_fail);

		ok = ctrl().curiWrite(pfStatus);
		#if DEBUG_OUTPUT_
			m_Log << g_szEndline << m_Log.GenerateOutpItemID() << ":  <-- EOT (" << pfStatus << ")";
		#endif
	}

//	"EOT: 0x7"
//	"END TEST: 2,0xAA" -> END TEST" = "WRITE [CAT SITE 4]"



    std::string l_clearRead("START TEST");

	if (BEFORE_EOT == m_clearSOT) 
		ctrl().directCommand("Clear Read" , l_clearRead);

	#if USE_SEPARATE_EOT_AND_END_TEST
		// Write EOT for all received sites but last station
		if (ok  &&  maskEOT != 0)
		{
			char bufferEOT[100];
			sprintf(bufferEOT, "EOT: 0x%lX", maskEOT);
			ok = ctrl().curiWrite(bufferEOT);
		}
	#endif

	// Write binning data for last station if was given
    if (ok  &&  hBin != 0xFF)
	{
		#if DEBUG_OUTPUT_
			m_Log << g_szEndline << m_Log.GenerateOutpItemID() << ":  <-- EOT (" << writeBuffer.str() << ")";
		#endif

		ok = ctrl().curiWrite(writeBuffer.str());
	}

	#if DEBUG_OUTPUT_
		m_Log << LocalOutput::endl;
	#endif

	if (AFTER_EOT == m_clearSOT) 
		ctrl().directCommand("Clear Read" , l_clearRead);

	//m_bTurretShifted = false;
	m_cntShifts = 0;

	return ok;
}

