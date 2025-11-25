#include "MP_DSPCAPT_CaptureReader.h"

using namespace std;
using namespace UTL;
using namespace LTXC::Cosmos;

namespace MP_DSPCAPT
{
    static const size_t channels_per_int = 8 * sizeof(uint32_t);

    /////////////////////////////////////////////////////////////////////////////////////////
    // Class: CaptureReader
    /////////////////////////////////////////////////////////////////////////////////////////

    // Constructor
    CaptureReader::CaptureReader(const CaptureInfo& captureInfo):
        segmentReaderMap(),
        captureInfo(captureInfo),
        forceSerial(false),
        fail(false)
     {
         forceSerial = (getenv("DSPCapSINGLETHREAD") != NULL);
     }

    // Destructor
    CaptureReader::~CaptureReader()
     {
     }


     /////////////////////////////////////////////////////////////////////////////////////////
     // Class: ParallelCaptureReader
     /////////////////////////////////////////////////////////////////////////////////////////

     // Constructor
     ParallelCaptureReader::ParallelCaptureReader(const CaptureInfo& captureInfo): CaptureReader(captureInfo)
     {
         const ChannelDescriptorVector& channelDescriptorVector = captureInfo.GetChannelDescriptorVector();
         const SegmentSet& segmentSet = captureInfo.GetSegmentSet();

         for (SegmentSet::const_iterator itr(segmentSet.begin()), etr(segmentSet.end()); itr != etr; ++itr)
         {
             uint32_t segmentNo = *itr;
             ParallelSegmentReader* segmentReader = static_cast<ParallelSegmentReader*>(segmentReaderMap.find(segmentNo));

             if (!segmentReader)
             {
                 segmentReader = new ParallelSegmentReader(segmentNo, &(this->captureInfo));
                 segmentReaderMap.insert(segmentNo, segmentReader);
             }
         }
     }

     // Destructor
     ParallelCaptureReader::~ParallelCaptureReader()
     {
     }

     // ParallelCaptureReader::Reset
     void ParallelCaptureReader::Reset()
     {
         for (SegmentReaderMap::const_iterator itr(segmentReaderMap.begin()), etr(segmentReaderMap.end()); itr != etr; ++itr)
         {
             SegmentReader* segmentReader = itr->second;
             segmentReader->Reset();
         }
     }

     // ParallelCaptureReader::Start
     void ParallelCaptureReader::Start()
     {
         for (SegmentReaderMap::const_iterator itr(segmentReaderMap.begin()), etr(segmentReaderMap.end()); itr != etr; ++itr)
         {
             SegmentReader* segmentReader = itr->second;
             segmentReader->Start();
         }
     }

     // ParallelCaptureReader::LoadData
     bool ParallelCaptureReader::LoadData(uint32_t segmentNo, const LoadCaptureData& loadData)
     {
         SegmentReader* segmentReader = segmentReaderMap.find(segmentNo);
         if (segmentReader == 0)
             return false;

         segmentReader->LoadData(loadData);
         return true;
     }

     //  ParallelCaptureReader::WaitForCapture
     void ParallelCaptureReader::WaitForCapture(BoolM& isTimeOut) const
     {
         isTimeOut = false;

         for (SegmentReaderMap::const_iterator itr(segmentReaderMap.begin()), etr(segmentReaderMap.end()); itr != etr; ++itr)
         {
             itr->second->WaitForCapture(isTimeOut);
         }
     }

     // ParallelCaptureReader::Read
     void ParallelCaptureReader::Read(UTL::UnsignedM1D& resultData)
     {
#if ENABLE_DEBUG
        StopWatch sw;
        sw.start();
#endif

        UTL_PROPERTY_MANAGER *PM = NULL;
        UTL_DRIVER_MANAGER *DM = UTL_DRIVER_MANAGER::GetDriverManager();
        if (DM) {
            PM = DM -> GetPropertyManager(DIGITAL_NAME);
        }
        if (!DM || !PM) {
             std::stringstream txt;
             txt << "Unable to get Driver/Property Manager!";
             UTL_ReportError(UTL_ERR_INTERNAL, txt.str().c_str());
         }

         DigitalPatternStatusM patStatus(DIGITAL_PATTERN_IDLE);
         PM->ReadProperty(DIGITAL_PR_PB_PAT_STAT, patStatus, (DigitalPatternStatusM)UTL_VOID);
         if (patStatus != DIGITAL_PATTERN_IDLE) {
             std::stringstream txt;
             txt << "Reading Capture data is not supported while pattern is busy on a MP1 instrument";
             UTL_ReportError(UTL_ERR_INTERNAL, txt.str().c_str());
         }

         size_t num_words = captureInfo.GetNumWords();

         UnsignedM wordCount;
         size_t maxWwordCount = 0;
         ReadCaptureWordCount(wordCount);

         for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
         {
             SITE site = it.GetValue();
             maxWwordCount = max(maxWwordCount, (size_t) wordCount[site]);
         }

         num_words = min(num_words, maxWwordCount);

         size_t numPins = captureInfo.GetNumPins();
         size_t size_per_vector = (numPins + channels_per_int - 1) / channels_per_int;
         size_t result_data_size = num_words * size_per_vector;

		 // Sanity check. Array is pre-sized on generic layer. resultData.GetSize(0) should be always >= result_data_size
         if (resultData.GetSize(0) < result_data_size)
         {
             std::stringstream txt;
             txt << "ReadCapture" << " \"" << GetName()
                     << "\" " << "requires " << result_data_size
                     << "words. Supplied size of data array is "
                     << resultData.GetSize() << "words";
             UTL_ReportError(UTL_ERR_INTERNAL, txt.str().c_str());
         }

         if (!forceSerial)
         {
             //std::cout << "ParallelCaptureReader::Read() - MT" << std::endl;
             FutureData::ThreadPool::Reserve(segmentReaderMap.size());

             for (SegmentReaderMap::const_iterator itr(segmentReaderMap.begin()), etr(segmentReaderMap.end()); itr != etr; ++itr)
             {
                 SegmentReader* segmentReader = itr->second;
                 segmentReader->SetResultData(&resultData);
                 segmentReader->reinitialize();
                 segmentReader->triggerExecution();
             }

             // Wait 5sec for each card as an arbitrary timeout value.
             MicroSecDelay timeOut(5000000);

             for (SegmentReaderMap::const_iterator itr(segmentReaderMap.begin()), etr(segmentReaderMap.end()); itr != etr; ++itr)
             {
                 itr->second->waitForDone(timeOut);
             }

             // Check each segment for errors and process it.
             //  An exception has precidence over a timeout.
             int timeOutSegment = -1;
             SegmentReader *exceptionSegmentReader = NULL;

             for (SegmentReaderMap::const_iterator itr(segmentReaderMap.begin()), etr(segmentReaderMap.end()); itr != etr; ++itr)
             {
                 if (!itr->second->isDone())
                 {
                     itr->second->kill(); // Timeout, kill thread to trigger shutdown.
                 }
             }
         }
         else
         {
             //std::cout << "ParallelCaptureReader::Read()" << std::endl;
             for (SegmentReaderMap::const_iterator itr(segmentReaderMap.begin()), etr(segmentReaderMap.end()); itr != etr; ++itr)
             {
                 SegmentReader* segmentReader = itr->second;
                 segmentReader->SetResultData(&resultData);
                 segmentReader->Read();
                 //segmentReader->Read_RawData();  // for debug_only
             }
         }

 #if ENABLE_DEBUG
         sw.stop();
         if (!forceSerial)
         printf("Multi-threaded version time% g\n", sw.time());
         else
         printf("Single-threaded version time% g\n", sw.time());
 #endif
     }

     //  ParallelCaptureReader::ReadCaptureWordCount
     void ParallelCaptureReader::ReadCaptureWordCount(UnsignedM& wordCount) const
     {
         wordCount = 0;

         for (SegmentReaderMap::const_iterator itr(segmentReaderMap.begin()), etr(segmentReaderMap.end()); itr != etr; ++itr)
         {
             itr->second->ReadCaptureWordCount(wordCount);
         }
     }

     // ParallelCaptureReader::Dump
     void ParallelCaptureReader::Dump() const
     {
         for (SegmentReaderMap::const_iterator itr(segmentReaderMap.begin()), etr(segmentReaderMap.end()); itr != etr; ++itr)
         {
             itr->second->Dump();
         }
     }
}

