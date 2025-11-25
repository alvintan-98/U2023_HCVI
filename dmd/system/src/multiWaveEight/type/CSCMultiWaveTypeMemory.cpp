#include "CSCMultiWaveType.h"
#include "CSCMultiWaveEightCard.h"
#include "CSCMultiWaveTypeMemory.h"
#include "CSCMultiWaveEightMemory.h"
#include "CSCMultiWaveDLog.h"
#include "CSCMultiWaveEightDigitizer.h"
#include "system/include/API/DspWaveform.h"

//std

using namespace std;
using namespace LTXC;
using namespace multiwave;
using namespace CSC::DMD;

/**
******************************************************************************

@brief CSCMultiWaveTypeMemory

@param CSCMultiWaveType *type

@return

*****************************************************************************/
CSCMultiWaveTypeMemory::CSCMultiWaveTypeMemory(CSCMultiWaveType *type) :
 m_type(type)
{
	MW_LOG << "CSCMultiWaveTypeMemory::CSCMultiWaveTypeMemory" << (void*)type << MW_LOG_END;
}

/**
******************************************************************************

@brief ~CSCMultiWaveTypeMemory

@param

@return

*****************************************************************************/
CSCMultiWaveTypeMemory::~CSCMultiWaveTypeMemory()
{
	MW_LOG << "CSCMultiWaveTypeMemory::~CSCMultiWaveTypeMemory" << MW_LOG_END;
}

void CSCMultiWaveTypeMemory::blockUpload(csc::UINT32 signalId,csc::UINT32 *data,unsigned char *sync,unsigned int count,unsigned int address)
{
	MW_LOG << "CSCMultiWaveTypeMemory::blockUpload(...)" << MW_LOG_END;

	// find card

	int			 	boardIndex;
	csc::Channel	channel;

	m_type->sigToBrdChan(signalId, "getWaveform()", boardIndex, channel);
	CSCMultiWaveEightCard *card = m_type->getCardFormBoardIndex(boardIndex);

	card->memory()->upload(channel,data,sync,"no wavename",count,address);
}

void CSCMultiWaveTypeMemory::blockDownload(csc::UINT32 signalId,csc::UINT32 *data,unsigned char *sync,unsigned int count,unsigned int address)
{
	MW_LOG << "CSCMultiWaveTypeMemory::blockDownload(...)" << MW_LOG_END;

	// download

	multiWaveCards_t	cards		= m_type->getCards();
	csc::UINT32		    cardCount	= m_type->getCardCount();

	for (csc::UINT32 i = 0; i < cardCount; ++i)
	{
		cards[i]->memory()->download(signalId,data,sync,"no wavename",count,address);
	}
}

/**
******************************************************************************

@brief getWaveform

@param csc::SignalID signalId,CSCMultiWaveArbitraryWave *aWave

@return

*****************************************************************************/
void CSCMultiWaveTypeMemory::getWaveform(csc::SignalID signalId,CSCMultiWaveArbitraryWave *aWave)
{
	MW_LOG << "CSCMultiWaveTypeMemory::getWaveform" << signalId << (void*)aWave << MW_LOG_END;

	if (!aWave)
	{
		char const message[] = "getWaveform: ArbitraryWave Pointer is Null!";
		CSCErrorMultiWaveException e(message);
		e.setFormattedMessage(e.getFormat(), message);
		THROW_FORMAT(e);
	}

	// find card

	int			 	boardIndex;
	csc::Channel	channel;

	m_type->sigToBrdChan(signalId, "getWaveform()", boardIndex, channel);
	CSCMultiWaveEightCard *card = m_type->getCardFormBoardIndex(boardIndex);

	// is acp or awg

	bool isAcp = card->isChannelAdc(channel);

	// get memory object names

	std::string waveName 			= aWave->getName();
	CSCSignalPath path 				= aWave->getPath();

	// get length from data in memory und segment count

	csc::UINT32 length = card->memory()->getLengthOfWave(channel,waveName);

    if(path == HIGH_FREQUENCY)
	{
            length <<= 1;
    }

    // allocate memory for data and sync

	int *data = static_cast<int*>(malloc(length * sizeof(unsigned int)));

	if(!data)
	{
		char const message[] = "getWaveform: Cant Allocate Memory!";
		CSCErrorMultiWaveException e(message);
		e.setFormattedMessage(e.getFormat(), message);
		THROW_FORMAT(e);
	}

	unsigned char *sync = (unsigned char *) malloc(length * sizeof(unsigned char) / 2);

	if(!sync)
	{
		::free(data);
		char const message[] = "getWaveform: Cant Allocate Memory!";
		CSCErrorMultiWaveException e(message);
		e.setFormattedMessage(e.getFormat(), message);
		THROW_FORMAT(e);
	}

	// get Range from Hardware (return 1.0 if it is not acp)

	double range = 1.0;

	if(isAcp == true)
	{
		range = card->acp()->getApplyRange(channel,path);		// get Range from acp
	}

	// upload data from hardware

	if(path == HIGH_FREQUENCY)
	{
		card->memory()->upload(channel, reinterpret_cast<uint32_t *>(data), sync, aWave->getName(), length >> 1); // only half length because there a 2 datas per word
	}
	else
	{
		card->memory()->upload(channel, reinterpret_cast<uint32_t *>(data),sync,aWave->getName(),length);
	}

	// create dspWaveform with size size

	DspWaveform *dspWave = new DspWaveform(length,DspWaveform::wftRRect,waveName);
	double *dspData = dspWave->getDoubleDataPtr();

	// convert sync

	// ---- TBD ----

	// convert data

	if(path == HIGH_FREQUENCY)
	{
		const double m16Bit = 0x7FFF; // (1 << 15) - 1 changed by FX

		// the hf data format is at ACP $AAAA BBBB for every Long vale (so every value is 16 bit)
		// the hf data format is at AWG $BBBB AAAA for every Long vale (so every value is 16 bit)

		signed int value;

//		if (isAcp)
//		{
		  for (unsigned int i = 0; i < length; ++i)
		  {
			if (!(i & 1))
			{
				value = data[i >> 1] << 16; // get data
				value >>= 16; // sign extended
			}
			else
			{
				value = data[i >> 1] >> 16; // sign extended
			}

			dspData[i] = static_cast<double>(value) / m16Bit * range;
		  }
//		}
//		else
//		{
//		  for (unsigned int i = 0; i < length; ++i)
//		  {
//			if ((i & 1))
//			{
//				value = data[i >> 1] << 16; // get data
//				value >>= 16; // sign extended
//			}
//			else
//			{
//				value = data[i >> 1] >> 16; // sign extended
//			}
//
//			   dspData[i] = static_cast<double>(value) / m16Bit * range;
//		   }
//		}
	}
	else if(path == LOW_FREQUENCY)
	{
		const double m23Bit = 0x7FFFFF; // (1 << 23) - 1 changed by FX

		for (unsigned int i = 0; i < length; ++i)
		{
			signed int value = data[i];

			if(isAcp == true)	// acp
			{
                              // if( !(value & 0x80000000) ) cout << "upload invalid date @pos "<<i << endl;

				value <<= 8; // sign extended 24 bits
				value >>= 8;
			}
			else 				// awg
			{
				signed int valuet = value;

				// 0xxx0xxx

				valuet &= 0x0fff0000; // 0xxx 0000
				valuet <<= 4;         // xxx0 0000
				valuet >>= 8;         // zzxx x000

				value  &= 0x00000fff; // 0000 0xxx
				value  |= valuet;     // zzxx xxxx
			}

			dspData[i] = ((double) value) / m23Bit * range;   	// -1.0 <= data <= 1.0	(is not a normalize its a zoom)
		}
	}
	else
	{
		char const message[] = "getWaveform: Wrong or no path set";
		CSCErrorMultiWaveException e(message);
		e.setFormattedMessage(e.getFormat(), message);
		THROW_FORMAT(e);
	}

	// get SegmentCount

	csc::UINT32 segmentCount = 1; // per default

	if(isAcp == true)	// acp
	{
		card->acp()->getSegmentCount(channel,segmentCount);
	}

	// set datas to wave form object

	aWave->setDspWaveform(dspWave); 				// set wavform
	aWave->setRange(range);							// set Range to this WAVE
	aWave->setLength(length);	        			// Length
	aWave->setSegmentCount(segmentCount);			// segmentCount

	// free memory
	::free(data);
	::free(sync);
}

/**
******************************************************************************

@brief getWaveformDataArray

** Must be thread safe!!!!!!!
** Executed on separate threads for parallel instrument, when the system databus supports it.

@param CSCMultiWaveCard*, channel, const std::string &waveName, CSCSignalPath, Cosmos::ArrayOfDouble &data)

@return

*****************************************************************************/
void CSCMultiWaveTypeMemory::getWaveformDataArray(CSCMultiWaveEightCard &card, csc::Channel channel,
												  const std::string &waveName, CSC::DMD::CSCSignalPath path,
												  Cosmos::ArrayOfDouble &dspData, Cosmos::ArrayOfInt &rawData)
{
	MW_LOG << "CSCMultiWaveTypeMemory::getWaveformDataArray" << (void*)&card<<" "<<channel<<" "<<waveName << MW_LOG_END;

	// is acp or awg
	bool isAcp = card.isChannelAdc(channel);

	// get length from data in memory und segment count

	csc::UINT32 length = card.memory()->getLengthOfWave(channel,waveName);

    if(path == HIGH_FREQUENCY)
		length <<= 1;

    // allocate memory for data and sync
	// Use raw data buffer passed in to minimize malloc/free when possible.
	int rawsize = (length * sizeof(unsigned int)); // Main data.
	rawsize += (length * sizeof(unsigned char) / 2); // Sync data.
	rawData.resize((rawsize + 3) / sizeof(int));
	int *data = reinterpret_cast<int*>(rawData.getBuffer());
	unsigned char *sync = (unsigned char*) &data[length];

	// get Range from Hardware (return 1.0 if it is not acp)
	double range = 1.0;
	if(isAcp == true) {
		range = card.acp()->getApplyRange(channel,path);		// get Range from acp
	}

	// upload data from hardware
	if(path == HIGH_FREQUENCY) {
		card.memory()->upload(channel, reinterpret_cast<uint32_t*>(data), sync, waveName, length >> 1); // only half length because there a 2 datas per word
	}
	else {
		card.memory()->upload(channel,reinterpret_cast<uint32_t*>(data),sync,waveName,length);
	}

	// size the return array.
	dspData.resize(length);

	// convert data
	if(path == HIGH_FREQUENCY)
	{
		const double m16Bit = 0x7FFF; // (1 << 15) - 1 changed by FX

		// the hf data format is at ACP $AAAA BBBB for every Long vale (so every value is 16 bit)
		// the hf data format is at AWG $BBBB AAAA for every Long vale (so every value is 16 bit)

		signed int value;

//		if (isAcp)
//		{
		  for (unsigned int i = 0; i < length; ++i)
		  {
			if (!(i & 1))
			{
				value = data[i >> 1] << 16; // get data
				value >>= 16; // sign extended
			}
			else
			{
				value = data[i >> 1] >> 16; // sign extended
			}

			dspData[i] = static_cast<double>(value) / m16Bit * range;
		  }
//		}
//		else
//		{
//		  for (unsigned int i = 0; i < length; ++i)
//		  {
//			if ((i & 1))
//			{
//				value = data[i >> 1] << 16; // get data
//				value >>= 16; // sign extended
//			}
//			else
//			{
//				value = data[i >> 1] >> 16; // sign extended
//			}
//
//			   dspData[i] = static_cast<double>(value) / m16Bit * range;
//		   }
//		}
	}
	else if(path == LOW_FREQUENCY)
	{
		const double m23Bit = 0x7FFFFF; // (1 << 23) - 1 changed by FX

		for (unsigned int i = 0; i < length; ++i)
		{
			signed int value = data[i];

			if(isAcp == true)	// acp
			{
                              // if( !(value & 0x80000000) ) cout << "upload invalid date @pos "<<i << endl;

				value <<= 8; // sign extended 24 bits
				value >>= 8;
			}
			else 				// awg
			{
				signed int valuet = value;

				// 0xxx0xxx

				valuet &= 0x0fff0000; // 0xxx 0000
				valuet <<= 4;         // xxx0 0000
				valuet >>= 8;         // zzxx x000

				value  &= 0x00000fff; // 0000 0xxx
				value  |= valuet;     // zzxx xxxx
			}

			dspData[i] = ((double) value) / m23Bit * range;   	// -1.0 <= data <= 1.0	(is not a normalize its a zoom)
		}
	}
	else {
		char const message[] = "getWaveform: Wrong or no path set";
		CSCErrorMultiWaveException e(message);
		e.setFormattedMessage(e.getFormat(), message);
		THROW_FORMAT(e);
	}
}

/**
******************************************************************************

@brief loadWaveform

@param csc::SignalID signalId,CSCMultiWaveArbitraryWave *aWave

@return

*****************************************************************************/
void CSCMultiWaveTypeMemory::loadWaveform(csc::SignalID signalId,CSCMultiWaveArbitraryWave *aWave)
{
	MW_LOG << "CSCMultiWaveTypeMemory::loadWaveform" << signalId << (void*)aWave << MW_LOG_END;

	if (!aWave)
	{
		char const message[] = "loadWaveform: ArbitraryWave Pointer is Null!";
		CSCErrorMultiWaveException e(message);
		e.setFormattedMessage(e.getFormat(), message);
		THROW_FORMAT(e);
	}

	CSCSignalPath path 	= aWave->getPath();

	// get awav datas
	DspWaveform *dspWave = aWave->getDspWaveform();
	// check datas
	if(!dspWave)
	{
		char const message[] = "loadWaveform: No DspWaveform set!";
		CSCErrorMultiWaveException e(message);
		e.setFormattedMessage(e.getFormat(), message);
		THROW_FORMAT(e);
	}

	// normalize (create new DspWaveform)
	DspWaveform *normalizedDspWaveform = NULL;
	dspWave->norm(&normalizedDspWaveform);

	// get normalized datas
	double *dspWaveData = normalizedDspWaveform->getDoubleDataPtr();
	signed int	dspWaveLen	= normalizedDspWaveform->getElementCount();
	if (!dspWaveData || !dspWaveLen)
	{
		char const message[] = "loadWaveform: Normalize fail!";
		CSCErrorMultiWaveException e(message);
		e.setFormattedMessage(e.getFormat(), message);
		THROW_FORMAT(e);
	}

	aWave->setLength(dspWaveLen);

	// convert datas
	csc::UINT32 *downloadData;
	unsigned int len = 0;

	if(path == HIGH_FREQUENCY)	// lf convert to 16 bit
	{
		short* rData = (short*) malloc(dspWaveLen * sizeof(short));
		len = dspWaveLen;
		double mulBy = 0xFFFF; // (1 << 16) - 1

		for (unsigned int i = 0; i < len; i += 2)  // convert to 16 bit
		{
			short dataWordB = static_cast<short>((dspWaveData[i    ] - 0.5) *  mulBy); // FX : daten im Speicher doch anderst angeordnet !
			short dataWordA = static_cast<short>((dspWaveData[i + 1] - 0.5) *  mulBy);
//			short dataWordA = static_cast<short>((dspWaveData[i    ] - 0.5) *  mulBy); // FX : daten im Speicher anderst angeordnet
//			short dataWordB = static_cast<short>((dspWaveData[i + 1] - 0.5) *  mulBy);

//			short dataWordB = static_cast<short>((dspWaveData[i    ] - 0.5) * -mulBy); // FX speicher anordnung geaendert und invertiert
//			short dataWordA = static_cast<short>((dspWaveData[i + 1] - 0.5) * -mulBy);
			// endian

			rData[i    ] = dataWordB;
			rData[i + 1] = dataWordA;
		}

		len >>= 1;	// half data length
		downloadData = reinterpret_cast<csc::UINT32*>(rData);
	}
	else if(path == LOW_FREQUENCY)	// lf convert to 24 bit
	{
		int *rData = (int*) malloc(dspWaveLen * sizeof(int));
		len = dspWaveLen;
		const double m24Bit = 0xFFFFFF; // (1 << 24) - 1

		for (unsigned int i = 0; i < len; ++i)  // convert to 24 bit
		{
			csc::UINT32 dataWord = static_cast<csc::UINT32>((dspWaveData[i] - 0.5) * m24Bit);
			rData[i] = ((dataWord << 4) & 0xffff0000) | (dataWord & 0x0fff);	// 0aaa0bbbb  FX changed to  saaa0bbbb
		}

		downloadData = reinterpret_cast<csc::UINT32*>(rData);
	}
	else
	{
		char const message[] = "loadWaveform: Wrong path";
		CSCErrorMultiWaveException e(message);
		e.setFormattedMessage(e.getFormat(), message);
		THROW_FORMAT(e);
	}

	// generate sync

	unsigned char *rSync = (unsigned char *) malloc((len+1) / 2); // 2 syncs per byte
	memset(rSync,0,(len+1) / 2);    // not implemented

	// download

	multiWaveCards_t	cards		= m_type->getCards();
	csc::UINT32		    cardCount	= m_type->getCardCount();

	for (csc::UINT32 i = 0; i < cardCount; ++i)
	{
		cards[i]->memory()->alloc(signalId,len,aWave->getName());
		cards[i]->memory()->download(signalId, downloadData,rSync,aWave->getName(),(csc::UINT32)len);
	}

	// cleanup

	::free(downloadData);
	::free(rSync);
	delete normalizedDspWaveform;
}

/**
******************************************************************************

@brief createWave

@param csc::SignalID signalId,CSCMultiWaveArbitraryWave *aWave

@return

*****************************************************************************/
void CSCMultiWaveTypeMemory::createWaveform(csc::SignalID signalId,CSCMultiWaveArbitraryWave *aWave)
{
	MW_LOG << "CSCMultiWaveTypeMemory::createWaveform" << signalId << (void*)aWave << MW_LOG_END;

	if (!aWave)
	{
		char const message[] = "createWaveform: CSCMultiWaveType::ArbitraryWave Pointer is Null!";
		CSCErrorMultiWaveException e(message);
		e.setFormattedMessage(e.getFormat(), message);
		THROW_FORMAT(e);
	}

	csc::UINT32 len;
	CSCSignalPath path = aWave->getPath();
	if(path == HIGH_FREQUENCY)	// 16 bit
	{
		len = aWave->getLength() >> 1;
	}
	else if(path == LOW_FREQUENCY)	// 24 bit (stored in 32 bit)
	{
	    len = aWave->getLength();
	}
	else
	{
		char const message[] = "createWaveform: Wrong path!";
		CSCErrorMultiWaveException e(message);
		e.setFormattedMessage(e.getFormat(), message);
		THROW_FORMAT(e);
	}

	len *= aWave->getSegmentCount();	// multiplay with segment count

	multiWaveCards_t	cards		= m_type->getCards();
	csc::UINT32		    cardCount	= m_type->getCardCount();

	for (csc::UINT32 i = 0; i < cardCount; ++i)
	{
		cards[i]->memory()->alloc(signalId,len,aWave->getName());
	}
}

/**
******************************************************************************

@brief removeWaveform

@param csc::SignalID signalId,CSCMultiWaveArbitraryWave *aWave

@return

*****************************************************************************/
void CSCMultiWaveTypeMemory::removeWaveform(csc::SignalID signalId,CSCMultiWaveArbitraryWave *aWave)
{
	MW_LOG << "CSCMultiWaveTypeMemory::removeWaveform" << signalId << (void*)aWave << MW_LOG_END;

	if (!aWave)
	{
		char const message[] = "removeWaveform: ArbitraryWave Pointer is Null";
		CSCErrorMultiWaveException e(message);
		e.setFormattedMessage(e.getFormat(), message);
		THROW_FORMAT(e);
	}

	multiWaveCards_t	cards		= m_type->getCards();
	csc::UINT32		    cardCount	= m_type->getCardCount();

	for (csc::UINT32 i = 0; i < cardCount; ++i)
	{
		cards[i]->memory()->free(signalId,aWave->getName());
	}
}
/**
 * return size of memory in addresses
 *
 * @param signalId	signalId
 *
 * @return size of memory (all)
 *
 */
unsigned int  CSCMultiWaveTypeMemory::getSizeOfMemory(csc::UINT32 signalId)
{
	MW_LOG << "CSCMultiWaveTypeMemory::getSizeOfMemory" << signalId << MW_LOG_END;

	int			 	boardIndex;
	csc::Channel	channel;

	m_type->sigToBrdChan(signalId, "getSizeOfMemory()", boardIndex, channel);
	CSCMultiWaveEightCard *card = m_type->getCardFormBoardIndex(boardIndex);
	return card->memory()->getSizeOfMemory(channel);
}

/**
******************************************************************************

@brief measRamDataClk

@param csc::UINT32 signalId,double &f

@return

*****************************************************************************/
void CSCMultiWaveTypeMemory::measRamDataClk(csc::SignalID signalId,double &f)
{
	MW_LOG << "CSCMultiWaveTypeMemory::measRamDataClk" << signalId << MW_LOG_END;

	int			 	boardIndex;
	csc::Channel	channel;

	m_type->sigToBrdChan(signalId, "measRamDataClk()", boardIndex, channel);
	CSCMultiWaveEightCard *card = m_type->getCardFormBoardIndex(boardIndex);

    card->memory()->measRamDataClk(channel,f);
}

/**
 * setMeasRamDataClk
 *
 * @param signalId	signalId
 * @param t			t
 *
 */
void CSCMultiWaveTypeMemory::setMeasRamDataClk(csc::UINT32 signalId,double t)
{
	MW_LOG << "CSCMultiWaveTypeMemory::setMeasRamDataClk" << signalId << t << MW_LOG_END;

	multiWaveCards_t	cards		= m_type->getCards();
	csc::UINT32		    cardCount	= m_type->getCardCount();

	for (csc::UINT32 i = 0; i < cardCount; ++i)
	{
		cards[i]->memory()->setMeasRamDataClk(signalId,t);
	}
}
