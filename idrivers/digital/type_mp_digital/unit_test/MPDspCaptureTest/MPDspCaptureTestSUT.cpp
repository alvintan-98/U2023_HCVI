////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2012
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2012
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

#include <unit_test/LtxSutMacros.h>
#include "MP_DSPCAPT_CaptMgr.h"
#include <XDB/Phoenix/derived/registers/PHX_MP1.h>
#include <stdint.h>
#include <iostream>
#include <bitset>
using namespace MP_DSPCAPT;
using namespace LTXC::PHX_MP1::SEG1::PAT;

const size_t num_words = 16;
const size_t num_segments = 6;
const size_t num_channels_per_segment = 72;
static const size_t bits_per_int = 8 * sizeof(uint32_t);
const size_t size_per_segment = (num_channels_per_segment + bits_per_int - 1) / bits_per_int;
const size_t load_data_size = num_words * size_per_segment;
const size_t size_per_word = 3;
const size_t cache_data_size = num_words * size_per_word;
const size_t num_sites = 4;
const size_t num_pins_per_site = 108;
const size_t max_pins_per_cache = 128;
const size_t total_num_pins = num_sites * num_pins_per_site;
const size_t size_per_vector = (num_pins_per_site + bits_per_int - 1) / bits_per_int;
const size_t result_data_size = size_per_vector * num_words;

const size_t bad_num_words = 5;
const size_t bad_num_pins = 10;

uint32_t site_index_to_segment[num_sites][num_pins_per_site] = {
//SITE_1
    {
         74,  74,  74,  74,  74,  74,  74,  74,  74,  74,  74,  74,                                                                // [ 0, ...,  11]
         80,  80,  80,  80,  80,  80,  80,  80,  80,  80,  80,  80,  80,  80,  80,  80,                                            // [12, ...,  27]
         86,  86,  86,  86,  86,  86,  86,  86,  86,  86,  86,  86,  86,  86,  86,  86,  86,  86,  86,  86,                        // [28, ...,  47]
         92,  92,  92,  92,  92,  92,  92,  92,  92,  92,  92,  92,  92,  92,  92,  92,  92,  92,  92,  92,  92,  92,  92,  92,    // [48, ...,  71]
         98,  98,  98,  98,  98,  98,  98,  98,  98,  98,  98,  98,                                                                // [72, ...,  83]
         104,  104,  104,  104,  104,  104,  104,  104,  104,  104,  104,  104,  104,  104,  104,  104,  104,  104,  104,  104,  104,  104,  104,  104     // [84, ..., 107]
    },
//SITE_2
    {
         74,  74,  74,  74,  74,  74,  74,  74,  74,  74,  74,  74,  74,  74,  74,  74,  74,  74,  74,  74,  74,  74,  74,  74,    // [ 0, ...,  23]
         80,  80,  80,  80,  80,  80,  80,  80,  80,  80,  80,  80,  80,  80,  80,  80,  80,  80,  80,  80,                        // [24, ...,  43]
         86,  86,  86,  86,  86,  86,  86,  86,  86,  86,  86,  86,  86,  86,  86,  86,                                            // [44, ...,  59]
         92,  92,  92,  92,  92,  92,  92,  92,  92,  92,  92,  92,                                                                // [60, ...,  71]
         98,  98,  98,  98,  98,  98,  98,  98,  98,  98,  98,  98,  98,  98,  98,  98,  98,  98,  98,  98,                        // [72, ...,  91]
         104,  104,  104,  104,  104,  104,  104,  104,  104,  104,  104,  104,  104,  104,  104,  104                                             // [92, ..., 107]
    },
//SITE_3
    {
         74,  74,  74,  74,  74,  74,  74,  74,  74,  74,  74,  74,                                                                // [ 0, ...,  11]
         80,  80,  80,  80,  80,  80,  80,  80,  80,  80,  80,  80,  80,  80,  80,  80,                                            // [12, ...,  27]
         86,  86,  86,  86,  86,  86,  86,  86,  86,  86,  86,  86,  86,  86,  86,  86,  86,  86,  86,  86,                        // [28, ...,  47]
         92,  92,  92,  92,  92,  92,  92,  92,  92,  92,  92,  92,  92,  92,  92,  92,  92,  92,  92,  92,  92,  92,  92,  92,    // [48, ...,  71]
         98,  98,  98,  98,  98,  98,  98,  98,  98,  98,  98,  98,  98,  98,  98,  98,  98,  98,  98,  98,  98,  98,  98,  98,    // [72, ...,  95]
         104,  104,  104,  104,  104,  104,  104,  104,  104,  104,  104,  104                                                                 // [96, ..., 107]
    },
//SITE_4
    {
         74,  74,  74,  74,  74,  74,  74,  74,  74,  74,  74,  74,  74,  74,  74,  74,  74,  74,  74,  74,  74,  74,  74,  74,    // [ 0, ...,  23]
         80,  80,  80,  80,  80,  80,  80,  80,  80,  80,  80,  80,  80,  80,  80,  80,  80,  80,  80,  80,                        // [24, ...,  43]
         86,  86,  86,  86,  86,  86,  86,  86,  86,  86,  86,  86,  86,  86,  86,  86,                                            // [44, ...,  59]
         92,  92,  92,  92,  92,  92,  92,  92,  92,  92,  92,  92,                                                                // [60, ...,  71]
         98,  98,  98,  98,  98,  98,  98,  98,  98,  98,  98,  98,  98,  98,  98,  98,                                            // [72, ...,  87]
         104,  104,  104,  104,  104,  104,  104,  104,  104,  104,  104,  104,  104,  104,  104,  104,  104,  104,  104,  104                         // [88, ..., 107]
    }
};



uint32_t site_index_to_channel[num_sites][num_pins_per_site] = {
//SITE_1
    {
         24,  25,  26,  27,  28,  29,  30,  31,  32,  33,  34,  35,                                                                // Segment 0
         20,  21,  22,  23,  24,  25,  26,  27,  28,  29,  30,  31,  32,  33,  34,  35,                                            // Segment 1
         16,  17,  18,  19,  20,  21,  22,  23,  24,  25,  26,  27,  28,  29,  30,  31,  32,  33,  34,  35,                        // Segment 2
         12,  13,  14,  15,  16,  17,  18,  19,  20,  21,  22,  23,  24,  25,  26,  27,  28,  29,  30,  31,  32,  33,  34,  35,    // Segment 3
         20,  21,  22,  23,  24,  25,  26,  27,  28,  29,  30,  31,                                                                // Segment 4
         16,  17,  18,  19,  20,  21,  22,  23,  24,  25,  26,  27,  28,  29,  30,  31,  32,  33,  34,  35,  36,  37,  38,  39     // Segment 5
    },
//SITE_2
    {
          0,   1,   2,   3,   4,   5,   6,   7,   8,   9,  10,  11,  12,  13,  14,  15,  16,  17,  18,  19,  20,  21,  22,  23,    // Segment 0
          0,   1,   2,   3,   4,   5,   6,   7,   8,   9,  10,  11,  12,  13,  14,  15,  16,  17,  18,  19,                        // Segment 1
          0,   1,   2,   3,   4,   5,   6,   7,   8,   9,  10,  11,  12,  13,  14,  15,                                            // Segment 2
          0,   1,   2,   3,   4,   5,   6,   7,   8,   9,  10,  11,                                                                // Segment 3
          0,   1,   2,   3,   4,   5,   6,   7,   8,   9,  10,  11,  12,  13,  14,  15,  16,  17,  18,  19,                        // Segment 4
          0,   1,   2,   3,   4,   5,   6,   7,   8,   9,  10,  11,  12,  13,  14,  15                                             // Segment 5
    },
//SITE_3
    {
         60,  61,  62,  63,  64,  65,  66,  67,  68,  69,  70,  71,                                                                // Segment 0
         56,  57,  58,  59,  60,  61,  62,  63,  64,  65,  66,  67,  68,  69,  70,  71,                                            // Segment 1
         52,  53,  54,  55,  56,  57,  58,  59,  60,  61,  62,  63,  64,  65,  66,  67,  68,  69,  70,  71,                        // Segment 2
         48,  49,  50,  51,  52,  53,  54,  55,  56,  57,  58,  59,  60,  61,  62,  63,  64,  65,  66,  67,  68,  69,  70,  71,    // Segment 3
         48,  49,  50,  51,  52,  53,  54,  55,  56,  57,  58,  59,  60,  61,  62,  63,  64,  65,  66,  67,  68,  69,  70,  71,    // Segment 4
         60,  61,  62,  63,  64,  65,  66,  67,  68,  69,  70,  71                                                                 // Segment 5
    },
//SITE_4
    {
         36,  37,  38,  39,  40,  41,  42,  43,  44,  45,  46,  47,  48,  49,  50,  51,  52,  53,  54,  55,  56,  57,  58,  59,    // Segment 0
         36,  37,  38,  39,  40,  41,  42,  43,  44,  45,  46,  47,  48,  49,  50,  51, 52,  53,  54,  55,                         // Segment 1
         36,  37,  38,  39,  40,  41,  42,  43,  44,  45,  46,  47,  48,  49,  50,  51,                                            // Segment 2
         36,  37,  38,  39,  40,  41,  42,  43,  44,  45,  46,  47,                                                                // Segment 3
         32,  33,  34,  35,  36,  37,  38,  39,  40,  41,  42,  43,  44,  45,  46,  47,                                            // Segment 4
         40,  41,  42,  43,  44,  45,  46,  47,  48,  49,  50,  51,  52,  53,  54,  55,  56,  57,  58,  59                         // Segment 5
    }
};

ChannelDescriptorVector channelDescriptorVector;
SegmentSet segmentSet;
SiteSet siteSet;
SegmentToSiteSetMap segmentToSiteSetMap;
SegmentToNumChannelsMap segmentToNumChannelsMap;
CaptureInfo captureInfo(MP_DSPCAPT::PARALLEL, num_words);

namespace MP_DSPCAPT
{
    extern void Dump(const UTL::UnsignedM1D& resultData, size_t sizePerVector);
    extern void Dump(const SortMapEntryVector& sortMapEntryVector);
}

//-----------------------------------------------------------------------------
TEST(COMMON_TEST)
{
  std::cout << std::endl << "COMMON_TEST" << std::endl;

  for (size_t site_no = 1; site_no <= num_sites; site_no++)
  {
      for (uint32_t pinIndexNo = 0; pinIndexNo < num_pins_per_site; pinIndexNo++)
      {
          ChannelDescriptor descriptor;

          descriptor.siteNo = static_cast<UTL::SITE>(site_no);
          descriptor.pinIndexNo = pinIndexNo;
          descriptor.segmentNo = site_index_to_segment[site_no-1][pinIndexNo];
          descriptor.memChannelNo = site_index_to_channel[site_no-1][pinIndexNo];
          descriptor.bitIndex = (num_pins_per_site - 1 - descriptor.pinIndexNo);
          descriptor.wordIndex = (descriptor.bitIndex) / bits_per_int;

//          uint32_t mask = ( 1 << ((descriptor.bitIndex) % bits_per_int) );
//          std::cout << "KK: siteNo=" << descriptor.siteNo << ", pinIndexNo=" << descriptor.pinIndexNo << ", segmentNo="
//                    << descriptor.segmentNo << ", memChannelNo=" << descriptor.memChannelNo << ", bitIndex=" << descriptor.bitIndex
//                    << ", wordIndex=" << descriptor.wordIndex << ", mask=" << hex << mask << dec << std::endl;

          channelDescriptorVector.push_back(descriptor);
          siteSet.insert(static_cast<UTL::SITE>(site_no));
          segmentSet.insert(descriptor.segmentNo);
          segmentToSiteSetMap[descriptor.segmentNo].insert(descriptor.siteNo);
          if (segmentToNumChannelsMap.count(descriptor.segmentNo) <= 0) {                   
              segmentToNumChannelsMap[descriptor.segmentNo]=0;
          }
          segmentToNumChannelsMap[descriptor.segmentNo]++;
      }
  }

  CHECK_EQUAL(num_sites, siteSet.size());
  CHECK_EQUAL(num_pins_per_site, (channelDescriptorVector.size() / siteSet.size()));
  CHECK_EQUAL(num_segments, segmentSet.size());
}

//-----------------------------------------------------------------------------
TEST(CAPTURE_INFO_TEST)
{
  std::cout << std::endl << "CAPTURE_INFO_TEST" << std::endl;

  captureInfo.SetChannelDescriptorVector(channelDescriptorVector);
  CHECK(channelDescriptorVector == captureInfo.GetChannelDescriptorVector());
  captureInfo.SetSegmentSet(segmentSet);
  CHECK(segmentSet == captureInfo.GetSegmentSet());
  captureInfo.SetSiteSet(siteSet);
  CHECK(siteSet == captureInfo.GetSiteSet());
  captureInfo.SetSegmentToSiteSetMap(segmentToSiteSetMap);
  CHECK(segmentToSiteSetMap == captureInfo.GetSegmentToSiteSetMap());
  captureInfo.SetSegmentToNumChannelsMap(segmentToNumChannelsMap);
  CHECK(segmentToNumChannelsMap == captureInfo.GetSegmentToNumChannelsMap());

  captureInfo.Dump();

  CHECK_EQUAL(num_sites, captureInfo.GetNumSites());
  CHECK_EQUAL(num_pins_per_site, captureInfo.GetNumPins());
  CHECK_EQUAL(num_segments, captureInfo.GetNumSegments());
  CHECK_EQUAL(num_words, captureInfo.GetNumWords());

  CaptureInfo copyOfCaptureInfo(captureInfo);

  CHECK_EQUAL(num_sites, copyOfCaptureInfo.GetNumSites());
  CHECK_EQUAL(num_pins_per_site, copyOfCaptureInfo.GetNumPins());
  CHECK_EQUAL(num_segments, copyOfCaptureInfo.GetNumSegments());
  CHECK_EQUAL(num_words, copyOfCaptureInfo.GetNumWords());

  CaptureInfo copy2OfCaptureInfo = captureInfo;
  CHECK(copy2OfCaptureInfo == captureInfo);
  copy2OfCaptureInfo = copyOfCaptureInfo;
}


uint32_t expected_hw_sort_map_per_segment[num_segments][96] =
{
    {
        DCM_MAP_EN |   24, //  0
        DCM_MAP_EN |   25, //  1
        DCM_MAP_EN |   26, //  2
        DCM_MAP_EN |   27, //  3
        DCM_MAP_EN |   28, //  4
        DCM_MAP_EN |   29, //  5
        DCM_MAP_EN |   30, //  6
        DCM_MAP_EN |   31, //  7
        DCM_MAP_EN |   32, //  8
        DCM_MAP_EN |   33, //  9
        DCM_MAP_EN |   34, // 10
        DCM_MAP_EN |   35, // 11
        DCM_MAP_EN |    0, // 12
        DCM_MAP_EN |    1, // 13
        DCM_MAP_EN |    2, // 14
        DCM_MAP_EN |    3, // 15
        DCM_MAP_EN |    4, // 16
        DCM_MAP_EN |    5, // 17
        DCM_MAP_EN |    6, // 18
        DCM_MAP_EN |    7, // 19
        DCM_MAP_EN |    8, // 20
        DCM_MAP_EN |    9, // 21
        DCM_MAP_EN |   10, // 22
        DCM_MAP_EN |   11, // 23
        DCM_MAP_EN |   12,  // 24
        DCM_MAP_EN |   13, // 25
        DCM_MAP_EN |   14, // 26
        DCM_MAP_EN |   15, // 27
        DCM_MAP_EN |   16, // 28
        DCM_MAP_EN |   17, // 29
        DCM_MAP_EN |   18, // 30
        DCM_MAP_EN |   19, // 31
        DCM_MAP_EN |   20,  // 32
        DCM_MAP_EN |   21, // 33
        DCM_MAP_EN |   22, // 34
        DCM_MAP_EN |   23, // 35
        DCM_MAP_EN |   60, // 36
        DCM_MAP_EN |   61, // 37
        DCM_MAP_EN |   62, // 38
        DCM_MAP_EN |   63, // 39
        DCM_MAP_EN |   64,  // 40
        DCM_MAP_EN |   65, // 41
        DCM_MAP_EN |   66, // 42
        DCM_MAP_EN |   67, // 43
        DCM_MAP_EN |   68, // 44
        DCM_MAP_EN |   69, // 45
        DCM_MAP_EN |   70, // 46
        DCM_MAP_EN |   71, // 47
        DCM_MAP_EN |   36,  // 48
        DCM_MAP_EN |   37, // 49
        DCM_MAP_EN |   38, // 50
        DCM_MAP_EN |   39, // 51
        DCM_MAP_EN |   40, // 52
        DCM_MAP_EN |   41, // 53
        DCM_MAP_EN |   42, // 54
        DCM_MAP_EN |   43, // 55
        DCM_MAP_EN |   44,  // 56
        DCM_MAP_EN |   45, // 57
        DCM_MAP_EN |   46, // 58
        DCM_MAP_EN |   47, // 59
        DCM_MAP_EN |   48, // 60
        DCM_MAP_EN |   49, // 61
        DCM_MAP_EN |   50, // 62
        DCM_MAP_EN |   51, // 63
        DCM_MAP_EN |   52,  // 64
        DCM_MAP_EN |   53, // 65
        DCM_MAP_EN |   54, // 66
        DCM_MAP_EN |   55, // 67
        DCM_MAP_EN |   56, // 68
        DCM_MAP_EN |   57, // 69
        DCM_MAP_EN |   58, // 70
        DCM_MAP_EN |   59, // 71
    },
    {
        DCM_MAP_EN |   20, //  0
        DCM_MAP_EN |   21, //  1
        DCM_MAP_EN |   22, //  2
        DCM_MAP_EN |   23, //  3
        DCM_MAP_EN |   24, //  4
        DCM_MAP_EN |   25, //  5
        DCM_MAP_EN |   26, //  6
        DCM_MAP_EN |   27, //  7
        DCM_MAP_EN |   28, //  8
        DCM_MAP_EN |   29, //  9
        DCM_MAP_EN |   30, // 10
        DCM_MAP_EN |   31, // 11
        DCM_MAP_EN |   32, // 12
        DCM_MAP_EN |   33, // 13
        DCM_MAP_EN |   34, // 14
        DCM_MAP_EN |   35, // 15
        DCM_MAP_EN |    0, // 16
        DCM_MAP_EN |    1, // 17
        DCM_MAP_EN |    2, // 18
        DCM_MAP_EN |    3, // 19
        DCM_MAP_EN |    4, // 20
        DCM_MAP_EN |    5, // 21
        DCM_MAP_EN |    6, // 22
        DCM_MAP_EN |    7, // 23
        DCM_MAP_EN |    8, // 24
        DCM_MAP_EN |    9, // 25
        DCM_MAP_EN |   10, // 26
        DCM_MAP_EN |   11, // 27
        DCM_MAP_EN |   12, // 28
        DCM_MAP_EN |   13, // 29
        DCM_MAP_EN |   14, // 30
        DCM_MAP_EN |   15, // 31
        DCM_MAP_EN |   16, // 32
        DCM_MAP_EN |   17, // 33
        DCM_MAP_EN |   18, // 34
        DCM_MAP_EN |   19, // 35
        DCM_MAP_EN |   56, // 36
        DCM_MAP_EN |   57, // 37
        DCM_MAP_EN |   58, // 38
        DCM_MAP_EN |   59, // 39
        DCM_MAP_EN |   60, // 40
        DCM_MAP_EN |   61, // 41
        DCM_MAP_EN |   62, // 42
        DCM_MAP_EN |   63, // 43
        DCM_MAP_EN |   64, // 44
        DCM_MAP_EN |   65, // 45
        DCM_MAP_EN |   66, // 46
        DCM_MAP_EN |   67, // 47
        DCM_MAP_EN |   68, // 48
        DCM_MAP_EN |   69, // 49
        DCM_MAP_EN |   70, // 50
        DCM_MAP_EN |   71, // 51
        DCM_MAP_EN |   36, // 52
        DCM_MAP_EN |   37, // 53
        DCM_MAP_EN |   38, // 54
        DCM_MAP_EN |   39, // 55
        DCM_MAP_EN |   40, // 56
        DCM_MAP_EN |   41, // 57
        DCM_MAP_EN |   42, // 58
        DCM_MAP_EN |   43, // 59
        DCM_MAP_EN |   44, // 60
        DCM_MAP_EN |   45, // 61
        DCM_MAP_EN |   46, // 62
        DCM_MAP_EN |   47, // 63
        DCM_MAP_EN |   48, // 64
        DCM_MAP_EN |   49, // 65
        DCM_MAP_EN |   50, // 66
        DCM_MAP_EN |   51, // 67
        DCM_MAP_EN |   52, // 68
        DCM_MAP_EN |   53, // 69
        DCM_MAP_EN |   54, // 70
        DCM_MAP_EN |   55, // 71
    },
    {
        DCM_MAP_EN |   16, //  0
        DCM_MAP_EN |   17, //  1
        DCM_MAP_EN |   18, //  2
        DCM_MAP_EN |   19, //  3
        DCM_MAP_EN |   20, //  4
        DCM_MAP_EN |   21, //  5
        DCM_MAP_EN |   22, //  6
        DCM_MAP_EN |   23, //  7
        DCM_MAP_EN |   24, //  8
        DCM_MAP_EN |   25, //  9
        DCM_MAP_EN |   26, // 10
        DCM_MAP_EN |   27, // 11
        DCM_MAP_EN |   28, // 12
        DCM_MAP_EN |   29, // 13
        DCM_MAP_EN |   30, // 14
        DCM_MAP_EN |   31, // 15
        DCM_MAP_EN |   32, // 16
        DCM_MAP_EN |   33, // 17
        DCM_MAP_EN |   34, // 18
        DCM_MAP_EN |   35, // 19
        DCM_MAP_EN |    0, // 20
        DCM_MAP_EN |    1, // 21
        DCM_MAP_EN |    2, // 22
        DCM_MAP_EN |    3, // 23
        DCM_MAP_EN |    4, // 24
        DCM_MAP_EN |    5, // 25
        DCM_MAP_EN |    6, // 26
        DCM_MAP_EN |    7, // 27
        DCM_MAP_EN |    8, // 28
        DCM_MAP_EN |    9, // 29
        DCM_MAP_EN |   10, // 30
        DCM_MAP_EN |   11, // 31
        DCM_MAP_EN |   12, // 32
        DCM_MAP_EN |   13, // 33
        DCM_MAP_EN |   14, // 34
        DCM_MAP_EN |   15, // 35
        DCM_MAP_EN |   52, // 36
        DCM_MAP_EN |   53, // 37
        DCM_MAP_EN |   54, // 38
        DCM_MAP_EN |   55, // 39
        DCM_MAP_EN |   56, // 40
        DCM_MAP_EN |   57, // 41
        DCM_MAP_EN |   58, // 42
        DCM_MAP_EN |   59, // 43
        DCM_MAP_EN |   60, // 44
        DCM_MAP_EN |   61, // 45
        DCM_MAP_EN |   62, // 46
        DCM_MAP_EN |   63, // 47
        DCM_MAP_EN |   64, // 48
        DCM_MAP_EN |   65, // 49
        DCM_MAP_EN |   66, // 50
        DCM_MAP_EN |   67, // 51
        DCM_MAP_EN |   68, // 52
        DCM_MAP_EN |   69, // 53
        DCM_MAP_EN |   70, // 54
        DCM_MAP_EN |   71, // 55
        DCM_MAP_EN |   36, // 56
        DCM_MAP_EN |   37, // 57
        DCM_MAP_EN |   38, // 58
        DCM_MAP_EN |   39, // 59
        DCM_MAP_EN |   40, // 60
        DCM_MAP_EN |   41, // 61
        DCM_MAP_EN |   42, // 62
        DCM_MAP_EN |   43, // 63
        DCM_MAP_EN |   44, // 64
        DCM_MAP_EN |   45, // 65
        DCM_MAP_EN |   46, // 66
        DCM_MAP_EN |   47, // 67
        DCM_MAP_EN |   48, // 68
        DCM_MAP_EN |   49, // 69
        DCM_MAP_EN |   50, // 70
        DCM_MAP_EN |   51, // 71
    },
    {
        DCM_MAP_EN |   12, //  0
        DCM_MAP_EN |   13, //  1
        DCM_MAP_EN |   14, //  2
        DCM_MAP_EN |   15, //  3
        DCM_MAP_EN |   16, //  4
        DCM_MAP_EN |   17, //  5
        DCM_MAP_EN |   18, //  6
        DCM_MAP_EN |   19, //  7
        DCM_MAP_EN |   20, //  8
        DCM_MAP_EN |   21, //  9
        DCM_MAP_EN |   22, // 10
        DCM_MAP_EN |   23, // 11
        DCM_MAP_EN |   24, // 12
        DCM_MAP_EN |   25, // 13
        DCM_MAP_EN |   26, // 14
        DCM_MAP_EN |   27, // 15
        DCM_MAP_EN |   28, // 16
        DCM_MAP_EN |   29, // 17
        DCM_MAP_EN |   30, // 18
        DCM_MAP_EN |   31, // 19
        DCM_MAP_EN |   32, // 20
        DCM_MAP_EN |   33, // 21
        DCM_MAP_EN |   34, // 22
        DCM_MAP_EN |   35, // 23
        DCM_MAP_EN |    0, // 24
        DCM_MAP_EN |    1, // 25
        DCM_MAP_EN |    2, // 26
        DCM_MAP_EN |    3, // 27
        DCM_MAP_EN |    4, // 28
        DCM_MAP_EN |    5, // 29
        DCM_MAP_EN |    6, // 30
        DCM_MAP_EN |    7, // 31
        DCM_MAP_EN |    8, // 32
        DCM_MAP_EN |    9, // 33
        DCM_MAP_EN |   10, // 34
        DCM_MAP_EN |   11, // 35
        DCM_MAP_EN |   48, // 36
        DCM_MAP_EN |   49, // 37
        DCM_MAP_EN |   50, // 38
        DCM_MAP_EN |   51, // 39
        DCM_MAP_EN |   52, // 40
        DCM_MAP_EN |   53, // 41
        DCM_MAP_EN |   54, // 42
        DCM_MAP_EN |   55, // 43
        DCM_MAP_EN |   56, // 44
        DCM_MAP_EN |   57, // 45
        DCM_MAP_EN |   58, // 46
        DCM_MAP_EN |   59, // 47
        DCM_MAP_EN |   60, // 48
        DCM_MAP_EN |   61, // 49
        DCM_MAP_EN |   62, // 50
        DCM_MAP_EN |   63, // 51
        DCM_MAP_EN |   64, // 52
        DCM_MAP_EN |   65, // 53
        DCM_MAP_EN |   66, // 54
        DCM_MAP_EN |   67, // 55
        DCM_MAP_EN |   68, // 56
        DCM_MAP_EN |   69, // 57
        DCM_MAP_EN |   70, // 58
        DCM_MAP_EN |   71, // 59
        DCM_MAP_EN |   36, // 60
        DCM_MAP_EN |   37, // 61
        DCM_MAP_EN |   38, // 62
        DCM_MAP_EN |   39, // 63
        DCM_MAP_EN |   40, // 64
        DCM_MAP_EN |   41, // 65
        DCM_MAP_EN |   42, // 66
        DCM_MAP_EN |   43, // 67
        DCM_MAP_EN |   44, // 68
        DCM_MAP_EN |   45, // 69
        DCM_MAP_EN |   46, // 70
        DCM_MAP_EN |   47, // 71

    },
    {
        DCM_MAP_EN |   20, //  0
        DCM_MAP_EN |   21, //  1
        DCM_MAP_EN |   22, //  2
        DCM_MAP_EN |   23, //  3
        DCM_MAP_EN |   24, //  4
        DCM_MAP_EN |   25, //  5
        DCM_MAP_EN |   26, //  6
        DCM_MAP_EN |   27, //  7
        DCM_MAP_EN |   28, //  8
        DCM_MAP_EN |   29, //  9
        DCM_MAP_EN |   30, // 10
        DCM_MAP_EN |   31, // 11
        DCM_MAP_EN |    0, // 12
        DCM_MAP_EN |    1, // 13
        DCM_MAP_EN |    2, // 14
        DCM_MAP_EN |    3, // 15
        DCM_MAP_EN |    4, // 16
        DCM_MAP_EN |    5, // 17
        DCM_MAP_EN |    6, // 18
        DCM_MAP_EN |    7, // 19
        DCM_MAP_EN |    8, // 20
        DCM_MAP_EN |    9, // 21
        DCM_MAP_EN |   10, // 22
        DCM_MAP_EN |   11, // 23
        DCM_MAP_EN |   12, // 24
        DCM_MAP_EN |   13, // 25
        DCM_MAP_EN |   14, // 26
        DCM_MAP_EN |   15, // 27
        DCM_MAP_EN |   16, // 28
        DCM_MAP_EN |   17, // 29
        DCM_MAP_EN |   18, // 30
        DCM_MAP_EN |   19, // 31
        DCM_MAP_EN |   48, // 32
        DCM_MAP_EN |   49, // 33
        DCM_MAP_EN |   50, // 34
        DCM_MAP_EN |   51, // 35
        DCM_MAP_EN |   52, // 36
        DCM_MAP_EN |   53, // 37
        DCM_MAP_EN |   54, // 38
        DCM_MAP_EN |   55, // 39
        DCM_MAP_EN |   56, // 40
        DCM_MAP_EN |   57, // 41
        DCM_MAP_EN |   58, // 42
        DCM_MAP_EN |   59, // 43
        DCM_MAP_EN |   60, // 44
        DCM_MAP_EN |   61, // 45
        DCM_MAP_EN |   62, // 46
        DCM_MAP_EN |   63, // 47
        DCM_MAP_EN |   64, // 48
        DCM_MAP_EN |   65, // 49
        DCM_MAP_EN |   66, // 50
        DCM_MAP_EN |   67, // 51
        DCM_MAP_EN |   68, // 52
        DCM_MAP_EN |   69, // 53
        DCM_MAP_EN |   70, // 54
        DCM_MAP_EN |   71, // 55
        DCM_MAP_EN |   32, // 56
        DCM_MAP_EN |   33, // 57
        DCM_MAP_EN |   34, // 58
        DCM_MAP_EN |   35, // 59
        DCM_MAP_EN |   36, // 60
        DCM_MAP_EN |   37, // 61
        DCM_MAP_EN |   38, // 62
        DCM_MAP_EN |   39, // 63
        DCM_MAP_EN |   40, // 64
        DCM_MAP_EN |   41, // 65
        DCM_MAP_EN |   42, // 66
        DCM_MAP_EN |   43, // 67
        DCM_MAP_EN |   44, // 68
        DCM_MAP_EN |   45, // 69
        DCM_MAP_EN |   46, // 70
        DCM_MAP_EN |   47, // 71
    },
    {
        DCM_MAP_EN |   16, //  0
        DCM_MAP_EN |   17, //  1
        DCM_MAP_EN |   18, //  2
        DCM_MAP_EN |   19, //  3
        DCM_MAP_EN |   20, //  4
        DCM_MAP_EN |   21, //  5
        DCM_MAP_EN |   22, //  6
        DCM_MAP_EN |   23, //  7
        DCM_MAP_EN |   24, //  8
        DCM_MAP_EN |   25, //  9
        DCM_MAP_EN |   26, // 10
        DCM_MAP_EN |   27, // 11
        DCM_MAP_EN |   28, // 12
        DCM_MAP_EN |   29, // 13
        DCM_MAP_EN |   30, // 14
        DCM_MAP_EN |   31, // 15
        DCM_MAP_EN |   32, // 16
        DCM_MAP_EN |   33, // 17
        DCM_MAP_EN |   34, // 18
        DCM_MAP_EN |   35, // 19
        DCM_MAP_EN |   36, // 20
        DCM_MAP_EN |   37, // 21
        DCM_MAP_EN |   38, // 22
        DCM_MAP_EN |   39, // 23
        DCM_MAP_EN |    0, // 24
        DCM_MAP_EN |    1, // 25
        DCM_MAP_EN |    2, // 26
        DCM_MAP_EN |    3, // 27
        DCM_MAP_EN |    4, // 28
        DCM_MAP_EN |    5, // 29
        DCM_MAP_EN |    6, // 30
        DCM_MAP_EN |    7, // 31
        DCM_MAP_EN |    8, // 32
        DCM_MAP_EN |    9, // 33
        DCM_MAP_EN |   10, // 34
        DCM_MAP_EN |   11, // 35
        DCM_MAP_EN |   12, // 36
        DCM_MAP_EN |   13, // 37
        DCM_MAP_EN |   14, // 38
        DCM_MAP_EN |   15, // 39
        DCM_MAP_EN |   60, // 40
        DCM_MAP_EN |   61, // 41
        DCM_MAP_EN |   62, // 42
        DCM_MAP_EN |   63, // 43
        DCM_MAP_EN |   64, // 44
        DCM_MAP_EN |   65, // 45
        DCM_MAP_EN |   66, // 46
        DCM_MAP_EN |   67, // 47
        DCM_MAP_EN |   68, // 48
        DCM_MAP_EN |   69, // 49
        DCM_MAP_EN |   70, // 50
        DCM_MAP_EN |   71, // 51
        DCM_MAP_EN |   40, // 52
        DCM_MAP_EN |   41, // 53
        DCM_MAP_EN |   42, // 54
        DCM_MAP_EN |   43, // 55
        DCM_MAP_EN |   44, // 56
        DCM_MAP_EN |   45, // 57
        DCM_MAP_EN |   46, // 58
        DCM_MAP_EN |   47, // 59
        DCM_MAP_EN |   48, // 60
        DCM_MAP_EN |   49, // 61
        DCM_MAP_EN |   50, // 62
        DCM_MAP_EN |   51, // 63
        DCM_MAP_EN |   52, // 64
        DCM_MAP_EN |   53, // 65
        DCM_MAP_EN |   54, // 66
        DCM_MAP_EN |   55, // 67
        DCM_MAP_EN |   56, // 68
        DCM_MAP_EN |   57, // 69
        DCM_MAP_EN |   58, // 70
        DCM_MAP_EN |   59, // 71
    }
};

typedef std::vector<HWSortMap> HwSortMapVector;
HwSortMapVector hwSortMapVector(num_segments);


TEST(HW_SORT_MAP)
{
    std::cout << std::endl << "HW_SORT_MAP_TEST" << std::endl;

    ChannelDescriptorVector& channelDescriptorVector = const_cast<ChannelDescriptorVector&>(captureInfo.GetChannelDescriptorVector());
    const SegmentSet& segmentSet = captureInfo.GetSegmentSet();
    SegmentSet::iterator segmentItr(segmentSet.begin());
    size_t segment_idx = 0;

    for (HwSortMapVector::iterator it = hwSortMapVector.begin(); it != hwSortMapVector.end(); ++it, ++segmentItr, segment_idx++)
    {
        uint32_t segmentNo = *segmentItr;
        HWSortMap& hwSortMap = *it;
        size_t num_pins_for_segment = 0;

        const SiteSet& siteSet = captureInfo.GetSegmentToSiteSet(segmentNo);
        size_t numChannelsInUse = captureInfo.GetSegmentToNumChannels(segmentNo);
        hwSortMap.resize(numChannelsInUse);

        const ChannelDescriptor* descriptor = channelDescriptorVector.data();


        if ( captureInfo.GetNumPins() == numChannelsInUse  && siteSet.size() == 1 )
        {
            //SetupSortMaps_optimized();

            for (size_t ii = 0; ii < channelDescriptorVector.size(); ii++, descriptor++)
            {
                if (segmentNo == descriptor->segmentNo)
                {
                    hwSortMap[descriptor->bitIndex] = DCM_MAP_EN | (descriptor->memChannelNo & DCM_MAP_SEL);
                }
            }

        }
        else 
        {
            //SetupSortMaps();

            size_t map_idx = 0;
            for (size_t ii = 0; ii < channelDescriptorVector.size(); ii++, descriptor++)
            {
                if (segmentNo == descriptor->segmentNo)
                {
                    hwSortMap[map_idx] = DCM_MAP_EN | (descriptor->memChannelNo & DCM_MAP_SEL);
                    map_idx++;
                }
            }

        }

        hwSortMap.Dump();

        for (size_t hw_sort_map_idx = 0; hw_sort_map_idx < hwSortMap.size(); hw_sort_map_idx++)
        {
            CHECK_EQUAL(expected_hw_sort_map_per_segment[segment_idx][hw_sort_map_idx], hwSortMap[hw_sort_map_idx]);
        }


    }

}

//siteNo, destWordIdx, srcWordIdx, mask, leftShift, rightShift
SortMapEntry expected_software_sort_map_entry_list[num_segments][72] =
{
//44
  {
       { SITE_1,   3,   0,  0x000001,    11,    0 }, // 0
       { SITE_1,   3,   0,  0x000002,     9,    0 }, // 1 
       { SITE_1,   3,   0,  0x000004,     7,    0 }, // 2
       { SITE_1,   3,   0,  0x000008,     5,    0 }, // 3 
       { SITE_1,   3,   0,  0x000010,     3,    0 }, // 4
       { SITE_1,   3,   0,  0x000020,     1,    0 }, // 5
       { SITE_1,   3,   0,  0x000040,     0,    1 }, // 6
       { SITE_1,   3,   0,  0x000080,     0,    3 }, // 7
       { SITE_1,   3,   0,  0x000100,     0,    5 }, // 8
       { SITE_1,   3,   0,  0x000200,     0,    7 }, // 9
       { SITE_1,   3,   0,  0x000400,     0,    9 }, // 10
       { SITE_1,   3,   0,  0x000800,     0,   11 }, // 11
       { SITE_2,   3,   0,  0x001000,     0,    1 }, // 12
       { SITE_2,   3,   0,  0x002000,     0,    3 }, // 13
       { SITE_2,   3,   0,  0x004000,     0,    5 }, // 14
       { SITE_2,   3,   0,  0x008000,     0,    7 }, // 15
       { SITE_2,   3,   0,  0x010000,     0,    9 }, // 16
       { SITE_2,   3,   0,  0x020000,     0,   11 }, // 17
       { SITE_2,   3,   0,  0x040000,     0,   13 }, // 18
       { SITE_2,   3,   0,  0x080000,     0,   15 }, // 19
       { SITE_2,   3,   0,  0x100000,     0,   17 }, // 20
       { SITE_2,   3,   0,  0x200000,     0,   19 }, // 21
       { SITE_2,   3,   0,  0x400000,     0,   21 }, // 22
       { SITE_2,   3,   0,  0x800000,     0,   23 }, // 23
       { SITE_2,   2,   0,  0x1000000,    7,    0 }, // 24
       { SITE_2,   2,   0,  0x2000000,    5,    0 }, // 25
       { SITE_2,   2,   0,  0x4000000,    3,    0 }, // 26
       { SITE_2,   2,   0,  0x8000000,    1,    0 }, // 27
       { SITE_2,   2,   0,  0x10000000,   0,    1 }, // 28
       { SITE_2,   2,   0,  0x20000000,   0,    3 }, // 29
       { SITE_2,   2,   0,  0x40000000,   0,    5 }, // 30
       { SITE_2,   2,   0,  0x80000000,   0,    7 }, // 31
       { SITE_2,   2,   1,  0x000001,    23,    0 }, // 32
       { SITE_2,   2,   1,  0x000002,    21,    0 }, // 33
       { SITE_2,   2,   1,  0x000004,    19,    0 }, // 34
       { SITE_2,   2,   1,  0x000008,    17,    0 }, // 35
       { SITE_3,   3,   1,  0x000010,     7,    0 }, // 36
       { SITE_3,   3,   1,  0x000020,     5,    0 }, // 37
       { SITE_3,   3,   1,  0x000040,     3,    0 }, // 38
       { SITE_3,   3,   1,  0x000080,     1,    0 }, // 39
       { SITE_3,   3,   1,  0x000100,     0,    1 }, // 40
       { SITE_3,   3,   1,  0x000200,     0,    3 }, // 41
       { SITE_3,   3,   1,  0x000400,     0,    5 }, // 42
       { SITE_3,   3,   1,  0x000800,     0,    7 }, // 43
       { SITE_3,   3,   1,  0x001000,     0,    9 }, // 44
       { SITE_3,   3,   1,  0x002000,     0,   11 }, // 45
       { SITE_3,   3,   1,  0x004000,     0,   13 }, // 46
       { SITE_3,   3,   1,  0x008000,     0,   15 }, // 47
       { SITE_4,   3,   1,  0x010000,     0,    5 }, // 48
       { SITE_4,   3,   1,  0x020000,     0,    7 }, // 49
       { SITE_4,   3,   1,  0x040000,     0,    9 }, // 50
       { SITE_4,   3,   1,  0x080000,     0,   11 }, // 51
       { SITE_4,   3,   1,  0x100000,     0,   13 }, // 52
       { SITE_4,   3,   1,  0x200000,     0,   15 }, // 53
       { SITE_4,   3,   1,  0x400000,     0,   17 }, // 54
       { SITE_4,   3,   1,  0x800000,     0,   19 }, // 55
       { SITE_4,   3,   1,  0x1000000,    0,   21 }, // 56
       { SITE_4,   3,   1,  0x2000000,    0,   23 }, // 57
       { SITE_4,   3,   1,  0x4000000,    0,   25 }, // 58
       { SITE_4,   3,   1,  0x8000000,    0,   27 }, // 59
       { SITE_4,   2,   1,  0x10000000,   3,    0 }, // 60
       { SITE_4,   2,   1,  0x20000000,   1,    0 }, // 61
       { SITE_4,   2,   1,  0x40000000,   0,    1 }, // 62
       { SITE_4,   2,   1,  0x80000000,   0,    3 }, // 63
       { SITE_4,   2,   2,  0x000001,    27,    0 } ,// 64
       { SITE_4,   2,   2,  0x000002,    25,    0 } ,// 65
       { SITE_4,   2,   2,  0x000004,    23,    0 } ,// 66 
       { SITE_4,   2,   2,  0x000008,    21,    0 } ,// 67
       { SITE_4,   2,   2,  0x000010,    19,    0 } ,// 68
       { SITE_4,   2,   2,  0x000020,    17,    0 } ,// 69
       { SITE_4,   2,   2,  0x000040,    15,    0 } ,// 70
       { SITE_4,   2,   2,  0x000080,    13,    0 } // 71
  },                                              
                                                  
//50
  {
       { SITE_1,   2,   0,  0x000001,    31,    0 },
       { SITE_1,   2,   0,  0x000002,    29,    0 },
       { SITE_1,   2,   0,  0x000004,    27,    0 },
       { SITE_1,   2,   0,  0x000008,    25,    0 },
       { SITE_1,   2,   0,  0x000010,    23,    0 },
       { SITE_1,   2,   0,  0x000020,    21,    0 },
       { SITE_1,   2,   0,  0x000040,    19,    0 },
       { SITE_1,   2,   0,  0x000080,    17,    0 },
       { SITE_1,   2,   0,  0x000100,    15,    0 },
       { SITE_1,   2,   0,  0x000200,    13,    0 },
       { SITE_1,   2,   0,  0x000400,    11,    0 },
       { SITE_1,   2,   0,  0x000800,     9,    0 },
       { SITE_1,   2,   0,  0x001000,     7,    0 },
       { SITE_1,   2,   0,  0x002000,     5,    0 },
       { SITE_1,   2,   0,  0x004000,     3,    0 },
       { SITE_1,   2,   0,  0x008000,     1,    0 },
       { SITE_2,   2,   0,  0x010000,     3,    0 },
       { SITE_2,   2,   0,  0x020000,     1,    0 },
       { SITE_2,   2,   0,  0x040000,     0,    1 },
       { SITE_2,   2,   0,  0x080000,     0,    3 },
       { SITE_2,   2,   0,  0x100000,     0,    5 },
       { SITE_2,   2,   0,  0x200000,     0,    7 },
       { SITE_2,   2,   0,  0x400000,     0,    9 },
       { SITE_2,   2,   0,  0x800000,     0,   11 },
       { SITE_2,   2,   0,  0x1000000,    0,   13 },
       { SITE_2,   2,   0,  0x2000000,    0,   15 },
       { SITE_2,   2,   0,  0x4000000,    0,   17 },
       { SITE_2,   2,   0,  0x8000000,    0,   19 },
       { SITE_2,   2,   0,  0x10000000,   0,   21 },
       { SITE_2,   2,   0,  0x20000000,   0,   23 },
       { SITE_2,   2,   0,  0x40000000,   0,   25 },
       { SITE_2,   2,   0,  0x80000000,   0,   27 },
       { SITE_2,   2,   1,  0x000001,     3,    0 },
       { SITE_2,   2,   1,  0x000002,     1,    0 },
       { SITE_2,   2,   1,  0x000004,     0,    1 },
       { SITE_2,   2,   1,  0x000008,     0,    3 },
       { SITE_3,   2,   1,  0x000010,    27,    0 },
       { SITE_3,   2,   1,  0x000020,    25,    0 },
       { SITE_3,   2,   1,  0x000040,    23,    0 },
       { SITE_3,   2,   1,  0x000080,    21,    0 },
       { SITE_3,   2,   1,  0x000100,    19,    0 },
       { SITE_3,   2,   1,  0x000200,    17,    0 },
       { SITE_3,   2,   1,  0x000400,    15,    0 },
       { SITE_3,   2,   1,  0x000800,    13,    0 },
       { SITE_3,   2,   1,  0x001000,    11,    0 },
       { SITE_3,   2,   1,  0x002000,     9,    0 },
       { SITE_3,   2,   1,  0x004000,     7,    0 },
       { SITE_3,   2,   1,  0x008000,     5,    0 },
       { SITE_3,   2,   1,  0x010000,     3,    0 },
       { SITE_3,   2,   1,  0x020000,     1,    0 },
       { SITE_3,   2,   1,  0x040000,     0,    1 },
       { SITE_3,   2,   1,  0x080000,     0,    3 },
       { SITE_4,   2,   1,  0x100000,     0,    1 },
       { SITE_4,   2,   1,  0x200000,     0,    3 },
       { SITE_4,   2,   1,  0x400000,     0,    5 },
       { SITE_4,   2,   1,  0x800000,     0,    7 },
       { SITE_4,   2,   1,  0x1000000,    0,    9 },
       { SITE_4,   2,   1,  0x2000000,    0,   11 },
       { SITE_4,   2,   1,  0x4000000,    0,   13 },
       { SITE_4,   2,   1,  0x8000000,    0,   15 },
       { SITE_4,   2,   1,  0x10000000,   0,   17 },
       { SITE_4,   2,   1,  0x20000000,   0,   19 },
       { SITE_4,   2,   1,  0x40000000,   0,   21 },
       { SITE_4,   2,   1,  0x80000000,   0,   23 },
       { SITE_4,   2,   2,  0x000001,     7,    0 },
       { SITE_4,   2,   2,  0x000002,     5,    0 },
       { SITE_4,   2,   2,  0x000004,     3,    0 },
       { SITE_4,   2,   2,  0x000008,     1,    0 },
       { SITE_4,   2,   2,  0x000010,     0,    1 },
       { SITE_4,   2,   2,  0x000020,     0,    3 },
       { SITE_4,   2,   2,  0x000040,     0,    5 },
       { SITE_4,   2,   2,  0x000080,     0,    7 }
  },

//56
  {
       { SITE_1,   2,   0,  0x000001,    15,    0 },
       { SITE_1,   2,   0,  0x000002,    13,    0 },
       { SITE_1,   2,   0,  0x000004,    11,    0 },
       { SITE_1,   2,   0,  0x000008,     9,    0 },
       { SITE_1,   2,   0,  0x000010,     7,    0 },
       { SITE_1,   2,   0,  0x000020,     5,    0 },
       { SITE_1,   2,   0,  0x000040,     3,    0 },
       { SITE_1,   2,   0,  0x000080,     1,    0 },
       { SITE_1,   2,   0,  0x000100,     0,    1 },
       { SITE_1,   2,   0,  0x000200,     0,    3 },
       { SITE_1,   2,   0,  0x000400,     0,    5 },
       { SITE_1,   2,   0,  0x000800,     0,    7 },
       { SITE_1,   2,   0,  0x001000,     0,    9 },
       { SITE_1,   2,   0,  0x002000,     0,   11 },
       { SITE_1,   2,   0,  0x004000,     0,   13 },
       { SITE_1,   2,   0,  0x008000,     0,   15 },
       { SITE_1,   1,   0,  0x010000,    15,    0 },
       { SITE_1,   1,   0,  0x020000,    13,    0 },
       { SITE_1,   1,   0,  0x040000,    11,    0 },
       { SITE_1,   1,   0,  0x080000,     9,    0 },
       { SITE_2,   1,   0,  0x100000,    11,    0 },
       { SITE_2,   1,   0,  0x200000,     9,    0 },
       { SITE_2,   1,   0,  0x400000,     7,    0 },
       { SITE_2,   1,   0,  0x800000,     5,    0 },
       { SITE_2,   1,   0,  0x1000000,    3,    0 },
       { SITE_2,   1,   0,  0x2000000,    1,    0 },
       { SITE_2,   1,   0,  0x4000000,    0,    1 },
       { SITE_2,   1,   0,  0x8000000,    0,    3 },
       { SITE_2,   1,   0,  0x10000000,   0,    5 },
       { SITE_2,   1,   0,  0x20000000,   0,    7 },
       { SITE_2,   1,   0,  0x40000000,   0,    9 },
       { SITE_2,   1,   0,  0x80000000,   0,   11 },
       { SITE_2,   1,   1,  0x000001,    19,    0 },
       { SITE_2,   1,   1,  0x000002,    17,    0 },
       { SITE_2,   1,   1,  0x000004,    15,    0 },
       { SITE_2,   1,   1,  0x000008,    13,    0 },
       { SITE_3,   2,   1,  0x000010,    11,    0 },
       { SITE_3,   2,   1,  0x000020,     9,    0 },
       { SITE_3,   2,   1,  0x000040,     7,    0 },
       { SITE_3,   2,   1,  0x000080,     5,    0 },
       { SITE_3,   2,   1,  0x000100,     3,    0 },
       { SITE_3,   2,   1,  0x000200,     1,    0 },
       { SITE_3,   2,   1,  0x000400,     0,    1 },
       { SITE_3,   2,   1,  0x000800,     0,    3 },
       { SITE_3,   2,   1,  0x001000,     0,    5 },
       { SITE_3,   2,   1,  0x002000,     0,    7 },
       { SITE_3,   2,   1,  0x004000,     0,    9 },
       { SITE_3,   2,   1,  0x008000,     0,   11 },
       { SITE_3,   2,   1,  0x010000,     0,   13 },
       { SITE_3,   2,   1,  0x020000,     0,   15 },
       { SITE_3,   2,   1,  0x040000,     0,   17 },
       { SITE_3,   2,   1,  0x080000,     0,   19 },
       { SITE_3,   1,   1,  0x100000,    11,    0 },
       { SITE_3,   1,   1,  0x200000,     9,    0 },
       { SITE_3,   1,   1,  0x400000,     7,    0 },
       { SITE_3,   1,   1,  0x800000,     5,    0 },
       { SITE_4,   1,   1,  0x1000000,    7,    0 },
       { SITE_4,   1,   1,  0x2000000,    5,    0 },
       { SITE_4,   1,   1,  0x4000000,    3,    0 },
       { SITE_4,   1,   1,  0x8000000,    1,    0 },
       { SITE_4,   1,   1,  0x10000000,   0,    1 },
       { SITE_4,   1,   1,  0x20000000,   0,    3 },
       { SITE_4,   1,   1,  0x40000000,   0,    5 },
       { SITE_4,   1,   1,  0x80000000,   0,    7 },
       { SITE_4,   1,   2,  0x000001,    23,    0 },
       { SITE_4,   1,   2,  0x000002,    21,    0 },
       { SITE_4,   1,   2,  0x000004,    19,    0 },
       { SITE_4,   1,   2,  0x000008,    17,    0 },
       { SITE_4,   1,   2,  0x000010,    15,    0 },
       { SITE_4,   1,   2,  0x000020,    13,    0 },
       { SITE_4,   1,   2,  0x000040,    11,    0 },
       { SITE_4,   1,   2,  0x000080,     9,    0 }
  },

//62
  {
       { SITE_1,   1,   0,  0x000001,    27,    0 },
       { SITE_1,   1,   0,  0x000002,    25,    0 },
       { SITE_1,   1,   0,  0x000004,    23,    0 },
       { SITE_1,   1,   0,  0x000008,    21,    0 },
       { SITE_1,   1,   0,  0x000010,    19,    0 },
       { SITE_1,   1,   0,  0x000020,    17,    0 },
       { SITE_1,   1,   0,  0x000040,    15,    0 },
       { SITE_1,   1,   0,  0x000080,    13,    0 },
       { SITE_1,   1,   0,  0x000100,    11,    0 },
       { SITE_1,   1,   0,  0x000200,     9,    0 },
       { SITE_1,   1,   0,  0x000400,     7,    0 },
       { SITE_1,   1,   0,  0x000800,     5,    0 },
       { SITE_1,   1,   0,  0x001000,     3,    0 },
       { SITE_1,   1,   0,  0x002000,     1,    0 },
       { SITE_1,   1,   0,  0x004000,     0,    1 },
       { SITE_1,   1,   0,  0x008000,     0,    3 },
       { SITE_1,   1,   0,  0x010000,     0,    5 },
       { SITE_1,   1,   0,  0x020000,     0,    7 },
       { SITE_1,   1,   0,  0x040000,     0,    9 },
       { SITE_1,   1,   0,  0x080000,     0,   11 },
       { SITE_1,   1,   0,  0x100000,     0,   13 },
       { SITE_1,   1,   0,  0x200000,     0,   15 },
       { SITE_1,   1,   0,  0x400000,     0,   17 },
       { SITE_1,   1,   0,  0x800000,     0,   19 },
       { SITE_2,   1,   0,  0x1000000,    0,    9 },
       { SITE_2,   1,   0,  0x2000000,    0,   11 },
       { SITE_2,   1,   0,  0x4000000,    0,   13 },
       { SITE_2,   1,   0,  0x8000000,    0,   15 },
       { SITE_2,   1,   0,  0x10000000,   0,   17 },
       { SITE_2,   1,   0,  0x20000000,   0,   19 },
       { SITE_2,   1,   0,  0x40000000,   0,   21 },
       { SITE_2,   1,   0,  0x80000000,   0,   23 },
       { SITE_2,   1,   1,  0x000001,     7,    0 },
       { SITE_2,   1,   1,  0x000002,     5,    0 },
       { SITE_2,   1,   1,  0x000004,     3,    0 },
       { SITE_2,   1,   1,  0x000008,     1,    0 },
       { SITE_3,   1,   1,  0x000010,    23,    0 },
       { SITE_3,   1,   1,  0x000020,    21,    0 },
       { SITE_3,   1,   1,  0x000040,    19,    0 },
       { SITE_3,   1,   1,  0x000080,    17,    0 },
       { SITE_3,   1,   1,  0x000100,    15,    0 },
       { SITE_3,   1,   1,  0x000200,    13,    0 },
       { SITE_3,   1,   1,  0x000400,    11,    0 },
       { SITE_3,   1,   1,  0x000800,     9,    0 },
       { SITE_3,   1,   1,  0x001000,     7,    0 },
       { SITE_3,   1,   1,  0x002000,     5,    0 },
       { SITE_3,   1,   1,  0x004000,     3,    0 },
       { SITE_3,   1,   1,  0x008000,     1,    0 },
       { SITE_3,   1,   1,  0x010000,     0,    1 },
       { SITE_3,   1,   1,  0x020000,     0,    3 },
       { SITE_3,   1,   1,  0x040000,     0,    5 },
       { SITE_3,   1,   1,  0x080000,     0,    7 },
       { SITE_3,   1,   1,  0x100000,     0,    9 },
       { SITE_3,   1,   1,  0x200000,     0,   11 },
       { SITE_3,   1,   1,  0x400000,     0,   13 },
       { SITE_3,   1,   1,  0x800000,     0,   15 },
       { SITE_3,   1,   1,  0x1000000,    0,   17 },
       { SITE_3,   1,   1,  0x2000000,    0,   19 },
       { SITE_3,   1,   1,  0x4000000,    0,   21 },
       { SITE_3,   1,   1,  0x8000000,    0,   23 },
       { SITE_4,   1,   1,  0x10000000,   0,   13 },
       { SITE_4,   1,   1,  0x20000000,   0,   15 },
       { SITE_4,   1,   1,  0x40000000,   0,   17 },
       { SITE_4,   1,   1,  0x80000000,   0,   19 },
       { SITE_4,   1,   2,  0x000001,    11,    0 },
       { SITE_4,   1,   2,  0x000002,     9,    0 },
       { SITE_4,   1,   2,  0x000004,     7,    0 },
       { SITE_4,   1,   2,  0x000008,     5,    0 },
       { SITE_4,   1,   2,  0x000010,     3,    0 },
       { SITE_4,   1,   2,  0x000020,     1,    0 },
       { SITE_4,   1,   2,  0x000040,     0,    1 },
       { SITE_4,   1,   2,  0x000080,     0,    3 },

  },
//68
  {
      { SITE_1,   1,   0,  0x000001,     3,    0 },
      { SITE_1,   1,   0,  0x000002,     1,    0 },
      { SITE_1,   1,   0,  0x000004,     0,    1 },
      { SITE_1,   1,   0,  0x000008,     0,    3 },
      { SITE_1,   0,   0,  0x000010,    27,    0 },
      { SITE_1,   0,   0,  0x000020,    25,    0 },
      { SITE_1,   0,   0,  0x000040,    23,    0 },
      { SITE_1,   0,   0,  0x000080,    21,    0 },
      { SITE_1,   0,   0,  0x000100,    19,    0 },
      { SITE_1,   0,   0,  0x000200,    17,    0 },
      { SITE_1,   0,   0,  0x000400,    15,    0 },
      { SITE_1,   0,   0,  0x000800,    13,    0 },
      { SITE_2,   1,   0,  0x001000,     0,    9 },
      { SITE_2,   1,   0,  0x002000,     0,   11 },
      { SITE_2,   1,   0,  0x004000,     0,   13 },
      { SITE_2,   1,   0,  0x008000,     0,   15 },
      { SITE_2,   0,   0,  0x010000,    15,    0 },
      { SITE_2,   0,   0,  0x020000,    13,    0 },
      { SITE_2,   0,   0,  0x040000,    11,    0 },
      { SITE_2,   0,   0,  0x080000,     9,    0 },
      { SITE_2,   0,   0,  0x100000,     7,    0 },
      { SITE_2,   0,   0,  0x200000,     5,    0 },
      { SITE_2,   0,   0,  0x400000,     3,    0 },
      { SITE_2,   0,   0,  0x800000,     1,    0 },
      { SITE_2,   0,   0,  0x1000000,    0,    1 },
      { SITE_2,   0,   0,  0x2000000,    0,    3 },
      { SITE_2,   0,   0,  0x4000000,    0,    5 },
      { SITE_2,   0,   0,  0x8000000,    0,    7 },
      { SITE_2,   0,   0,  0x10000000,   0,    9 },
      { SITE_2,   0,   0,  0x20000000,   0,   11 },
      { SITE_2,   0,   0,  0x40000000,   0,   13 },
      { SITE_2,   0,   0,  0x80000000,   0,   15 },
      { SITE_3,   1,   1,  0x000001,     3,    0 },
      { SITE_3,   1,   1,  0x000002,     1,    0 },
      { SITE_3,   1,   1,  0x000004,     0,    1 },
      { SITE_3,   1,   1,  0x000008,     0,    3 },
      { SITE_3,   0,   1,  0x000010,    27,    0 },
      { SITE_3,   0,   1,  0x000020,    25,    0 },
      { SITE_3,   0,   1,  0x000040,    23,    0 },
      { SITE_3,   0,   1,  0x000080,    21,    0 },
      { SITE_3,   0,   1,  0x000100,    19,    0 },
      { SITE_3,   0,   1,  0x000200,    17,    0 },
      { SITE_3,   0,   1,  0x000400,    15,    0 },
      { SITE_3,   0,   1,  0x000800,    13,    0 },
      { SITE_3,   0,   1,  0x001000,    11,    0 },
      { SITE_3,   0,   1,  0x002000,     9,    0 },
      { SITE_3,   0,   1,  0x004000,     7,    0 },
      { SITE_3,   0,   1,  0x008000,     5,    0 },
      { SITE_3,   0,   1,  0x010000,     3,    0 },
      { SITE_3,   0,   1,  0x020000,     1,    0 },
      { SITE_3,   0,   1,  0x040000,     0,    1 },
      { SITE_3,   0,   1,  0x080000,     0,    3 },
      { SITE_3,   0,   1,  0x100000,     0,    5 },
      { SITE_3,   0,   1,  0x200000,     0,    7 },
      { SITE_3,   0,   1,  0x400000,     0,    9 },
      { SITE_3,   0,   1,  0x800000,     0,   11 },
      { SITE_4,   1,   1,  0x1000000,    0,   21 },
      { SITE_4,   1,   1,  0x2000000,    0,   23 },
      { SITE_4,   1,   1,  0x4000000,    0,   25 },
      { SITE_4,   1,   1,  0x8000000,    0,   27 },
      { SITE_4,   0,   1,  0x10000000,   3,    0 },
      { SITE_4,   0,   1,  0x20000000,   1,    0 },
      { SITE_4,   0,   1,  0x40000000,   0,    1 },
      { SITE_4,   0,   1,  0x80000000,   0,    3 },
      { SITE_4,   0,   2,  0x000001,    27,    0 },
      { SITE_4,   0,   2,  0x000002,    25,    0 },
      { SITE_4,   0,   2,  0x000004,    23,    0 },
      { SITE_4,   0,   2,  0x000008,    21,    0 },
      { SITE_4,   0,   2,  0x000010,    19,    0 },
      { SITE_4,   0,   2,  0x000020,    17,    0 },
      { SITE_4,   0,   2,  0x000040,    15,    0 },
      { SITE_4,   0,   2,  0x000080,    13,    0 }
  },

//74
  {
       { SITE_1,   0,   0,  0x000001,    23,    0 },
       { SITE_1,   0,   0,  0x000002,    21,    0 },
       { SITE_1,   0,   0,  0x000004,    19,    0 },
       { SITE_1,   0,   0,  0x000008,    17,    0 },
       { SITE_1,   0,   0,  0x000010,    15,    0 },
       { SITE_1,   0,   0,  0x000020,    13,    0 },
       { SITE_1,   0,   0,  0x000040,    11,    0 },
       { SITE_1,   0,   0,  0x000080,     9,    0 },
       { SITE_1,   0,   0,  0x000100,     7,    0 },
       { SITE_1,   0,   0,  0x000200,     5,    0 },
       { SITE_1,   0,   0,  0x000400,     3,    0 },
       { SITE_1,   0,   0,  0x000800,     1,    0 },
       { SITE_1,   0,   0,  0x001000,     0,    1 },
       { SITE_1,   0,   0,  0x002000,     0,    3 },
       { SITE_1,   0,   0,  0x004000,     0,    5 },
       { SITE_1,   0,   0,  0x008000,     0,    7 },
       { SITE_1,   0,   0,  0x010000,     0,    9 },
       { SITE_1,   0,   0,  0x020000,     0,   11 },
       { SITE_1,   0,   0,  0x040000,     0,   13 },
       { SITE_1,   0,   0,  0x080000,     0,   15 },
       { SITE_1,   0,   0,  0x100000,     0,   17 },
       { SITE_1,   0,   0,  0x200000,     0,   19 },
       { SITE_1,   0,   0,  0x400000,     0,   21 },
       { SITE_1,   0,   0,  0x800000,     0,   23 },
       { SITE_2,   0,   0,  0x1000000,    0,    9 },
       { SITE_2,   0,   0,  0x2000000,    0,   11 },
       { SITE_2,   0,   0,  0x4000000,    0,   13 },
       { SITE_2,   0,   0,  0x8000000,    0,   15 },
       { SITE_2,   0,   0,  0x10000000,   0,   17 },
       { SITE_2,   0,   0,  0x20000000,   0,   19 },
       { SITE_2,   0,   0,  0x40000000,   0,   21 },
       { SITE_2,   0,   0,  0x80000000,   0,   23 },
       { SITE_2,   0,   1,  0x000001,     7,    0 },
       { SITE_2,   0,   1,  0x000002,     5,    0 },
       { SITE_2,   0,   1,  0x000004,     3,    0 },
       { SITE_2,   0,   1,  0x000008,     1,    0 },
       { SITE_2,   0,   1,  0x000010,     0,    1 },
       { SITE_2,   0,   1,  0x000020,     0,    3 },
       { SITE_2,   0,   1,  0x000040,     0,    5 },
       { SITE_2,   0,   1,  0x000080,     0,    7 },
       { SITE_3,   0,   1,  0x000100,     3,    0 },
       { SITE_3,   0,   1,  0x000200,     1,    0 },
       { SITE_3,   0,   1,  0x000400,     0,    1 },
       { SITE_3,   0,   1,  0x000800,     0,    3 },
       { SITE_3,   0,   1,  0x001000,     0,    5 },
       { SITE_3,   0,   1,  0x002000,     0,    7 },
       { SITE_3,   0,   1,  0x004000,     0,    9 },
       { SITE_3,   0,   1,  0x008000,     0,   11 },
       { SITE_3,   0,   1,  0x010000,     0,   13 },
       { SITE_3,   0,   1,  0x020000,     0,   15 },
       { SITE_3,   0,   1,  0x040000,     0,   17 },
       { SITE_3,   0,   1,  0x080000,     0,   19 },
       { SITE_4,   0,   1,  0x100000,     0,    1 },
       { SITE_4,   0,   1,  0x200000,     0,    3 },
       { SITE_4,   0,   1,  0x400000,     0,    5 },
       { SITE_4,   0,   1,  0x800000,     0,    7 },
       { SITE_4,   0,   1,  0x1000000,    0,    9 },
       { SITE_4,   0,   1,  0x2000000,    0,   11 },
       { SITE_4,   0,   1,  0x4000000,    0,   13 },
       { SITE_4,   0,   1,  0x8000000,    0,   15 },
       { SITE_4,   0,   1,  0x10000000,   0,   17 },
       { SITE_4,   0,   1,  0x20000000,   0,   19 },
       { SITE_4,   0,   1,  0x40000000,   0,   21 },
       { SITE_4,   0,   1,  0x80000000,   0,   23 },
       { SITE_4,   0,   2,  0x000001,     7,    0 },
       { SITE_4,   0,   2,  0x000002,     5,    0 },
       { SITE_4,   0,   2,  0x000004,     3,    0 },
       { SITE_4,   0,   2,  0x000008,     1,    0 },
       { SITE_4,   0,   2,  0x000010,     0,    1 },
       { SITE_4,   0,   2,  0x000020,     0,    3 },
       { SITE_4,   0,   2,  0x000040,     0,    5 },
       { SITE_4,   0,   2,  0x000080,     0,    7 }
  }
};

TEST(SW_SORT_MAP)
{
    std::cout << std::endl << "SW_SORT_MAP_TEST" << std::endl;

    SortMapEntry* sortMapEntry = 0;

    const ChannelDescriptorVector& channelDescriptorVector = captureInfo.GetChannelDescriptorVector();
    const SegmentSet& segmentSet = captureInfo.GetSegmentSet();
    size_t segment_idx = 0;

    for (SegmentSet::iterator itr(segmentSet.begin()), etr(segmentSet.end()); itr != etr; ++itr, ++segment_idx)
    {
        uint32_t segmentNo = *itr;
        SortMapEntryVector sortMapEntryVector;
        SiteSet   siteSet;
        SortMapEntry currSortMapEntry;
        SortMapEntry* sortMapEntry = NULL;

        const ChannelDescriptor* descriptor = channelDescriptorVector.data();

        size_t map_idx = 0;
        for (size_t ii = 0; ii < channelDescriptorVector.size(); ii++, descriptor++)
        {
            if (segmentNo == descriptor->segmentNo)
            {
                currSortMapEntry.siteNo = descriptor->siteNo;
                currSortMapEntry.destWordIdx =  descriptor->wordIndex; 
                currSortMapEntry.srcWordIdx = map_idx / bits_per_int;


                size_t src_bit = map_idx % bits_per_int;
                currSortMapEntry.mask = 1 << src_bit;

                size_t dest_bit = descriptor->bitIndex % bits_per_int;
                if (src_bit > dest_bit) {
                    currSortMapEntry.leftShift = 0;
                    currSortMapEntry.rightShift = src_bit - dest_bit;
                }
                else {
                    currSortMapEntry.leftShift = dest_bit - src_bit;
                    currSortMapEntry.rightShift = 0;
                }

                sortMapEntry = new SortMapEntry(currSortMapEntry);
                sortMapEntryVector.push_back(sortMapEntry);
                siteSet.insert(static_cast<UTL::SITE>(descriptor->siteNo)); 
                map_idx++;
               
            }
        }
        MP_DSPCAPT::Dump(sortMapEntryVector);

        for (size_t sort_map_idx = 0; sort_map_idx < sortMapEntryVector.size(); sort_map_idx++)
        {
            CHECK_EQUAL(expected_software_sort_map_entry_list[segment_idx][sort_map_idx].siteNo, sortMapEntryVector[sort_map_idx]->siteNo);
            CHECK_EQUAL(expected_software_sort_map_entry_list[segment_idx][sort_map_idx].destWordIdx, sortMapEntryVector[sort_map_idx]->destWordIdx);
            CHECK_EQUAL(expected_software_sort_map_entry_list[segment_idx][sort_map_idx].srcWordIdx, sortMapEntryVector[sort_map_idx]->srcWordIdx);
            CHECK_EQUAL(expected_software_sort_map_entry_list[segment_idx][sort_map_idx].mask, sortMapEntryVector[sort_map_idx]->mask);
            CHECK_EQUAL(expected_software_sort_map_entry_list[segment_idx][sort_map_idx].leftShift, sortMapEntryVector[sort_map_idx]->leftShift);
            CHECK_EQUAL(expected_software_sort_map_entry_list[segment_idx][sort_map_idx].rightShift, sortMapEntryVector[sort_map_idx]->rightShift);
        }

        for (SortMapEntryVector::iterator swSortMapItr = sortMapEntryVector.begin(); swSortMapItr != sortMapEntryVector.end(); ++swSortMapItr)
        {
            delete *swSortMapItr;
        }
    }
}

uint32_t raw_data[] = {
        0x76543210, 0xFEDCBA98, 0x10, // 00   Ch[31:0], Ch[63:32], Ch[71:64]
        0x87654321, 0x0FEDCBA9, 0x31, // 01
        0x98765432, 0x10FEDCBA, 0x32, // 02
        0xA9876543, 0x210FEDCB, 0x43, // 03
        0xBA987654, 0x3210FEDC, 0x54, // 04
        0xCBA98765, 0x43210FED, 0x65, // 05
        0xDCBA9876, 0x543210FE, 0x76, // 06
        0xEDCBA987, 0x6543210F, 0x87, // 07
        0xFEDCBA98, 0x76543210, 0x98, // 08
        0x0FEDCBA9, 0x87654321, 0xA9, // 09
        0x10FEDCBA, 0x98765432, 0xBA, // 10
        0x210FEDCB, 0xA9876543, 0xCB, // 11
        0x3210FEDC, 0xBA987654, 0xDC, // 12
        0x43210FED, 0xCBA98765, 0xED, // 13
        0x543210FE, 0xDCBA9876, 0xFE, // 14
        0x6543210F, 0xEDCBA987, 0x0F, // 15
};

uint32_t cache_data_expect_data_list[num_segments][cache_data_size] =
{

   // SEGMENT 0
   {
       0x43210876, 0xcba910f5, 0x000000ed,  //    0   Ch[31:0], Ch[63:32], Ch[71:64]
       0x54321987, 0xdcba3106, 0x000000fe,  //    1
       0x65432a98, 0xedcb3217, 0x0000000f,  //    2
       0x76543ba9, 0xfedc4328, 0x00000010,  //    3
       0x87654cba, 0x0fed5439, 0x00000021,  //    4
       0x98765dcb, 0x10fe654a, 0x00000032,  //    5
       0xa9876edc, 0x210f765b, 0x00000043,  //    6
       0xba987fed, 0x3210876c, 0x00000054,  //    7
       0xcba980fe, 0x4321987d, 0x00000065,  //    8
       0xdcba910f, 0x5432a98e, 0x00000076,  //    9
       0xedcba210, 0x6543ba9f, 0x00000087,  //   10
       0xfedcb321, 0x7654cba0, 0x00000098,  //   11
       0x0fedc432, 0x8765dcb1, 0x000000a9,  //   12
       0x10fed543, 0x9876edc2, 0x000000ba,  //   13
       0x210fe654, 0xa987fed3, 0x000000cb,  //   14
       0x3210f765, 0xba980fe4, 0x000000dc   //   15
   },
   // SEGMENT 1
   {
       0x32108765, 0xba910fe4, 0x000000dc,  //    0
       0x43219876, 0xcba310f5, 0x000000ed,  //    1
       0x5432a987, 0xdcb32106, 0x000000fe,  //    2
       0x6543ba98, 0xedc43217, 0x0000000f,  //    3
       0x7654cba9, 0xfed54328, 0x00000010,  //    4
       0x8765dcba, 0x0fe65439, 0x00000021,  //    5
       0x9876edcb, 0x10f7654a, 0x00000032,  //    6
       0xa987fedc, 0x2108765b, 0x00000043,  //    7
       0xba980fed, 0x3219876c, 0x00000054,  //    8
       0xcba910fe, 0x432a987d, 0x00000065,  //    9
       0xdcba210f, 0x543ba98e, 0x00000076,  //   10
       0xedcb3210, 0x654cba9f, 0x00000087,  //   11
       0xfedc4321, 0x765dcba0, 0x00000098,  //   12
       0x0fed5432, 0x876edcb1, 0x000000a9,  //   13
       0x10fe6543, 0x987fedc2, 0x000000ba,  //   14
       0x210f7654, 0xa980fed3, 0x000000cb   //   15
   },
   // SEGMENT 2
   {
       0x21087654, 0xa910fed3, 0x000000cb,  //    0
       0x32198765, 0xba310fe4, 0x000000dc,  //    1
       0x432a9876, 0xcb3210f5, 0x000000ed,  //    2
       0x543ba987, 0xdc432106, 0x000000fe,  //    3
       0x654cba98, 0xed543217, 0x0000000f,  //    4
       0x765dcba9, 0xfe654328, 0x00000010,  //    5
       0x876edcba, 0x0f765439, 0x00000021,  //    6
       0x987fedcb, 0x1087654a, 0x00000032,  //    7
       0xa980fedc, 0x2198765b, 0x00000043,  //    8
       0xba910fed, 0x32a9876c, 0x00000054,  //    9
       0xcba210fe, 0x43ba987d, 0x00000065,  //   10
       0xdcb3210f, 0x54cba98e, 0x00000076,  //   11
       0xedc43210, 0x65dcba9f, 0x00000087,  //   12
       0xfed54321, 0x76edcba0, 0x00000098,  //   13
       0x0fe65432, 0x87fedcb1, 0x000000a9,  //   14
       0x10f76543, 0x980fedc2, 0x000000ba   //   15
   },
   // SEGMENT 3
   {
       0x10876543, 0x910fedc2, 0x000000ba,  //    0
       0x21987654, 0xa310fed3, 0x000000cb,  //    1
       0x32a98765, 0xb3210fe4, 0x000000dc,  //    2
       0x43ba9876, 0xc43210f5, 0x000000ed,  //    3
       0x54cba987, 0xd5432106, 0x000000fe,  //    4
       0x65dcba98, 0xe6543217, 0x0000000f,  //    5
       0x76edcba9, 0xf7654328, 0x00000010,  //    6
       0x87fedcba, 0x08765439, 0x00000021,  //    7
       0x980fedcb, 0x1987654a, 0x00000032,  //    8
       0xa910fedc, 0x2a98765b, 0x00000043,  //    9
       0xba210fed, 0x3ba9876c, 0x00000054,  //   10
       0xcb3210fe, 0x4cba987d, 0x00000065,  //   11
       0xdc43210f, 0x5dcba98e, 0x00000076,  //   12
       0xed543210, 0x6edcba9f, 0x00000087,  //   13
       0xfe654321, 0x7fedcba0, 0x00000098,  //   14
       0x0f765432, 0x80fedcb1, 0x000000a9   //   15
    },
   // SEGMENT 4
    {
       0x43210765, 0x9810fedc, 0x000000ba,  //    0
       0x54321876, 0xa9310fed, 0x000000cb,  //    1
       0x65432987, 0xba3210fe, 0x000000dc,  //    2
       0x76543a98, 0xcb43210f, 0x000000ed,  //    3
       0x87654ba9, 0xdc543210, 0x000000fe,  //    4
       0x98765cba, 0xed654321, 0x0000000f,  //    5
       0xa9876dcb, 0xfe765432, 0x00000010,  //    6
       0xba987edc, 0x0f876543, 0x00000021,  //    7
       0xcba98fed, 0x10987654, 0x00000032,  //    8
       0xdcba90fe, 0x21a98765, 0x00000043,  //    9
       0xedcba10f, 0x32ba9876, 0x00000054,  //   10
       0xfedcb210, 0x43cba987, 0x00000065,  //   11
       0x0fedc321, 0x54dcba98, 0x00000076,  //   12
       0x10fed432, 0x65edcba9, 0x00000087,  //   13
       0x210fe543, 0x76fedcba, 0x00000098,  //   14
       0x3210f654, 0x870fedcb, 0x000000a9   //   15
    },
   // SEGMENT 5
    {
       0x10987654, 0xcba10f32, 0x000000ed,  //    0
       0x21a98765, 0xdcb31043, 0x000000fe,  //    1
       0x32ba9876, 0xedc32154, 0x0000000f,  //    2
       0x43cba987, 0xfed43265, 0x00000010,  //    3
       0x54dcba98, 0x0fe54376, 0x00000021,  //    4
       0x65edcba9, 0x10f65487, 0x00000032,  //    5
       0x76fedcba, 0x21076598, 0x00000043,  //    6
       0x870fedcb, 0x321876a9, 0x00000054,  //    7
       0x9810fedc, 0x432987ba, 0x00000065,  //    8
       0xa9210fed, 0x543a98cb, 0x00000076,  //    9
       0xba3210fe, 0x654ba9dc, 0x00000087,  //   10
       0xcb43210f, 0x765cbaed, 0x00000098,  //   11
       0xdc543210, 0x876dcbfe, 0x000000a9,  //   12
       0xed654321, 0x987edc0f, 0x000000ba,  //   13
       0xfe765432, 0xa98fed10, 0x000000cb,  //   14
       0x0f876543, 0xba90fe21, 0x000000dc   //   15
    }
};

LoadCaptureData loadCaptureData(bad_num_words);

//-----------------------------------------------------------------------------
TEST(SEGMENT_ACCESS_TEST)
{
  std::cout << std::endl << "SEGMENT_ACCESS_TEST" << std::endl;

  uint32_t raw_data_idx = 0;
  CHECK_EQUAL(bad_num_words, loadCaptureData.GetNumWords());

  loadCaptureData.Resize(num_words);
  CHECK_EQUAL(num_words, loadCaptureData.GetNumWords());
        
  for (LoadCaptureData::iterator it = loadCaptureData.begin(); it != loadCaptureData.end(); ++it)
  {
      *it = raw_data[raw_data_idx++];
  }

  loadCaptureData.Dump();

  LoadCaptureData copyOfloadCaptureData(loadCaptureData);

  SegmentAccessMgr* segmentAccessMgr = SegmentAccessMgr::GetInstance();
  const ChannelDescriptorVector& channelDescriptorVector = captureInfo.GetChannelDescriptorVector();
  const SegmentSet& segmentSet = captureInfo.GetSegmentSet();

  for (SegmentSet::iterator itr(segmentSet.begin()), etr(segmentSet.end()); itr != etr; ++itr)
  {
      uint32_t segmentNo = *itr;
      SegmentAccess* segmentAccess = segmentAccessMgr->GetSegmentAccess(segmentNo);
      CHECK_EQUAL(segmentNo, segmentAccess->GetSegmentNo());
  }

  size_t segment_idx = 0;
  for (SegmentAccessMgr::iterator it = segmentAccessMgr->begin(); it != segmentAccessMgr->end(); ++it, ++segment_idx)
  {
      SegmentAccess* segmentAccess = it->second;
      uint32_t num_words = captureInfo.GetNumWords();
      uint32_t num_pins = hwSortMapVector[segment_idx].size();
      segmentAccess->Reset();
      segmentAccess->Start(num_words);
      segmentAccess->LoadData(loadCaptureData);

      uint32_t word_count = segmentAccess->ReadCaptureWordCount();
      segmentAccess->LoadMap(hwSortMapVector[segment_idx]);
      segmentAccess->Dump();

      CaptureCache captureCache(bad_num_words, bad_num_pins);  // Size to the wrong size.

      CHECK_EQUAL(bad_num_pins, captureCache.GetNumPins());
      CHECK_EQUAL(bad_num_words, captureCache.GetNumWords());

      captureCache.Resize(num_words, num_pins);  // Resize to the correct size.
      CHECK_EQUAL(num_pins, captureCache.GetNumPins());
      CHECK_EQUAL(num_words, captureCache.GetNumWords());

      CaptureCache CopyOfcaptureCache(captureCache);

      segmentAccess->Read(captureCache);
      captureCache.Dump();

      for (uint32_t cache_idx = 0; cache_idx < captureCache.size(); cache_idx++)
      {
          CHECK_EQUAL(cache_data_expect_data_list[segment_idx][cache_idx], captureCache[cache_idx]);
      }
  }
}
uint32_t expected_per_segment_result_data[num_segments][num_sites][result_data_size] =
{
    // SEGMENT 0
    {
      // SITE1
      {
        0x00000000, 0x00000000, 0x00000000, 0x000006e1,  //    0       Bit[31:0], Bit[63:32], Bit[95:64], Bit[127:96] 
        0x00000000, 0x00000000, 0x00000000, 0x00000e19,  //    1
        0x00000000, 0x00000000, 0x00000000, 0x00000195,  //    2
        0x00000000, 0x00000000, 0x00000000, 0x0000095d,  //    3
        0x00000000, 0x00000000, 0x00000000, 0x000005d3,  //    4
        0x00000000, 0x00000000, 0x00000000, 0x00000d3b,  //    5
        0x00000000, 0x00000000, 0x00000000, 0x000003b7,  //    6
        0x00000000, 0x00000000, 0x00000000, 0x00000b7f,  //    7
        0x00000000, 0x00000000, 0x00000000, 0x000007f0,  //    8
        0x00000000, 0x00000000, 0x00000000, 0x00000f08,  //    9
        0x00000000, 0x00000000, 0x00000000, 0x00000084,  //   10
        0x00000000, 0x00000000, 0x00000000, 0x0000084c,  //   11
        0x00000000, 0x00000000, 0x00000000, 0x000004c2,  //   12
        0x00000000, 0x00000000, 0x00000000, 0x00000c2a,  //   13
        0x00000000, 0x00000000, 0x00000000, 0x000002a6,  //   14
        0x00000000, 0x00000000, 0x00000000, 0x00000a6e   //   15
      },
      // SITE2
      {
        0x00000000, 0x00000000, 0xc2a00000, 0x00000084,  //    0
        0x00000000, 0x00000000, 0x2a600000, 0x0000084c,  //    1
        0x00000000, 0x00000000, 0xa6e00000, 0x000004c2,  //    2
        0x00000000, 0x00000000, 0x6e100000, 0x00000c2a,  //    3
        0x00000000, 0x00000000, 0xe1900000, 0x000002a6,  //    4
        0x00000000, 0x00000000, 0x19500000, 0x00000a6e,  //    5
        0x00000000, 0x00000000, 0x95d00000, 0x000006e1,  //    6
        0x00000000, 0x00000000, 0x5d300000, 0x00000e19,  //    7
        0x00000000, 0x00000000, 0xd3b00000, 0x00000195,  //    8
        0x00000000, 0x00000000, 0x3b700000, 0x0000095d,  //    9
        0x00000000, 0x00000000, 0xb7f00000, 0x000005d3,  //   10
        0x00000000, 0x00000000, 0x7f000000, 0x00000d3b,  //   11
        0x00000000, 0x00000000, 0xf0800000, 0x000003b7,  //   12
        0x00000000, 0x00000000, 0x08400000, 0x00000b7f,  //   13
        0x00000000, 0x00000000, 0x84c00000, 0x000007f0,  //   14
        0x00000000, 0x00000000, 0x4c200000, 0x00000f08   //   15
      },
      // SITE3
      {
        0x00000000, 0x00000000, 0x00000000, 0x00000f08,  //    0
        0x00000000, 0x00000000, 0x00000000, 0x0000008c,  //    1
        0x00000000, 0x00000000, 0x00000000, 0x0000084c,  //    2
        0x00000000, 0x00000000, 0x00000000, 0x000004c2,  //    3
        0x00000000, 0x00000000, 0x00000000, 0x00000c2a,  //    4
        0x00000000, 0x00000000, 0x00000000, 0x000002a6,  //    5
        0x00000000, 0x00000000, 0x00000000, 0x00000a6e,  //    6
        0x00000000, 0x00000000, 0x00000000, 0x000006e1,  //    7
        0x00000000, 0x00000000, 0x00000000, 0x00000e19,  //    8
        0x00000000, 0x00000000, 0x00000000, 0x00000195,  //    9
        0x00000000, 0x00000000, 0x00000000, 0x0000095d,  //   10
        0x00000000, 0x00000000, 0x00000000, 0x000005d3,  //   11
        0x00000000, 0x00000000, 0x00000000, 0x00000d3b,  //   12
        0x00000000, 0x00000000, 0x00000000, 0x000003b7,  //   13
        0x00000000, 0x00000000, 0x00000000, 0x00000b7f,  //   14
        0x00000000, 0x00000000, 0x00000000, 0x000007f0   //   15
      },
      // SITE4
      {
        0x00000000, 0x00000000, 0x3b700000, 0x0000095d,  //    0
        0x00000000, 0x00000000, 0xb7f00000, 0x000005d3,  //    1
        0x00000000, 0x00000000, 0x7f000000, 0x00000d3b,  //    2
        0x00000000, 0x00000000, 0xf0800000, 0x000003b7,  //    3
        0x00000000, 0x00000000, 0x08400000, 0x00000b7f,  //    4
        0x00000000, 0x00000000, 0x84c00000, 0x000007f0,  //    5
        0x00000000, 0x00000000, 0x4c200000, 0x00000f08,  //    6
        0x00000000, 0x00000000, 0xc2a00000, 0x00000084,  //    7
        0x00000000, 0x00000000, 0x2a600000, 0x0000084c,  //    8
        0x00000000, 0x00000000, 0xa6e00000, 0x000004c2,  //    9
        0x00000000, 0x00000000, 0x6e100000, 0x00000c2a,  //   10
        0x00000000, 0x00000000, 0xe1900000, 0x000002a6,  //   11
        0x00000000, 0x00000000, 0x19500000, 0x00000a6e,  //   12
        0x00000000, 0x00000000, 0x95d00000, 0x000006e1,  //   13
        0x00000000, 0x00000000, 0x5d300000, 0x00000e19,  //   14
        0x00000000, 0x00000000, 0xd3b00000, 0x00000195   //   15
      }
    },
    // SEGMENT 1
    {
      // SITE1
      {
        0x00000000, 0x00000000, 0xa6e10000, 0x00000000,  //    0         Bit[31:0], Bit[63:32], Bit[95:64], Bit[127:96]
        0x00000000, 0x00000000, 0x6e190000, 0x00000000,  //    1
        0x00000000, 0x00000000, 0xe1950000, 0x00000000,  //    2
        0x00000000, 0x00000000, 0x195d0000, 0x00000000,  //    3
        0x00000000, 0x00000000, 0x95d30000, 0x00000000,  //    4
        0x00000000, 0x00000000, 0x5d3b0000, 0x00000000,  //    5
        0x00000000, 0x00000000, 0xd3b70000, 0x00000000,  //    6
        0x00000000, 0x00000000, 0x3b7f0000, 0x00000000,  //    7
        0x00000000, 0x00000000, 0xb7f00000, 0x00000000,  //    8
        0x00000000, 0x00000000, 0x7f080000, 0x00000000,  //    9
        0x00000000, 0x00000000, 0xf0840000, 0x00000000,  //   10
        0x00000000, 0x00000000, 0x084c0000, 0x00000000,  //   11
        0x00000000, 0x00000000, 0x84c20000, 0x00000000,  //   12
        0x00000000, 0x00000000, 0x4c2a0000, 0x00000000,  //   13
        0x00000000, 0x00000000, 0xc2a60000, 0x00000000,  //   14
        0x00000000, 0x00000000, 0x2a6e0000, 0x00000000   //   15
      },
      // SITE2
      {
        0x00000000, 0x00000000, 0x000084c2, 0x00000000,  //    0
        0x00000000, 0x00000000, 0x00084c2a, 0x00000000,  //    1
        0x00000000, 0x00000000, 0x0004c2a6, 0x00000000,  //    2
        0x00000000, 0x00000000, 0x000c2a6e, 0x00000000,  //    3
        0x00000000, 0x00000000, 0x0002a6e1, 0x00000000,  //    4
        0x00000000, 0x00000000, 0x000a6e19, 0x00000000,  //    5
        0x00000000, 0x00000000, 0x0006e195, 0x00000000,  //    6
        0x00000000, 0x00000000, 0x000e195d, 0x00000000,  //    7
        0x00000000, 0x00000000, 0x000195d3, 0x00000000,  //    8
        0x00000000, 0x00000000, 0x00095d3b, 0x00000000,  //    9
        0x00000000, 0x00000000, 0x0005d3b7, 0x00000000,  //   10
        0x00000000, 0x00000000, 0x000d3b7f, 0x00000000,  //   11
        0x00000000, 0x00000000, 0x0003b7f0, 0x00000000,  //   12
        0x00000000, 0x00000000, 0x000b7f08, 0x00000000,  //   13
        0x00000000, 0x00000000, 0x0007f084, 0x00000000,  //   14
        0x00000000, 0x00000000, 0x000f084c, 0x00000000   //   15
      },
      // SITE3
      {
        0x00000000, 0x00000000, 0x7f080000, 0x00000000,  //    0
        0x00000000, 0x00000000, 0xf08c0000, 0x00000000,  //    1
        0x00000000, 0x00000000, 0x084c0000, 0x00000000,  //    2
        0x00000000, 0x00000000, 0x84c20000, 0x00000000,  //    3
        0x00000000, 0x00000000, 0x4c2a0000, 0x00000000,  //    4
        0x00000000, 0x00000000, 0xc2a60000, 0x00000000,  //    5
        0x00000000, 0x00000000, 0x2a6e0000, 0x00000000,  //    6
        0x00000000, 0x00000000, 0xa6e10000, 0x00000000,  //    7
        0x00000000, 0x00000000, 0x6e190000, 0x00000000,  //    8
        0x00000000, 0x00000000, 0xe1950000, 0x00000000,  //    9
        0x00000000, 0x00000000, 0x195d0000, 0x00000000,  //   10
        0x00000000, 0x00000000, 0x95d30000, 0x00000000,  //   11
        0x00000000, 0x00000000, 0x5d3b0000, 0x00000000,  //   12
        0x00000000, 0x00000000, 0xd3b70000, 0x00000000,  //   13
        0x00000000, 0x00000000, 0x3b7f0000, 0x00000000,  //   14
        0x00000000, 0x00000000, 0xb7f00000, 0x00000000   //   15
      },
      // SITE4
      {
        0x00000000, 0x00000000, 0x00095d3b, 0x00000000,  //    0
        0x00000000, 0x00000000, 0x0005d3b7, 0x00000000,  //    1
        0x00000000, 0x00000000, 0x000d3b7f, 0x00000000,  //    2
        0x00000000, 0x00000000, 0x0003b7f0, 0x00000000,  //    3
        0x00000000, 0x00000000, 0x000b7f08, 0x00000000,  //    4
        0x00000000, 0x00000000, 0x0007f084, 0x00000000,  //    5
        0x00000000, 0x00000000, 0x000f084c, 0x00000000,  //    6
        0x00000000, 0x00000000, 0x000084c2, 0x00000000,  //    7
        0x00000000, 0x00000000, 0x00084c2a, 0x00000000,  //    8
        0x00000000, 0x00000000, 0x0004c2a6, 0x00000000,  //    9
        0x00000000, 0x00000000, 0x000c2a6e, 0x00000000,  //   10
        0x00000000, 0x00000000, 0x0002a6e1, 0x00000000,  //   11
        0x00000000, 0x00000000, 0x000a6e19, 0x00000000,  //   12
        0x00000000, 0x00000000, 0x0006e195, 0x00000000,  //   13
        0x00000000, 0x00000000, 0x000e195d, 0x00000000,  //   14
        0x00000000, 0x00000000, 0x000195d3, 0x00000000   //   15
      }

    },
    // SEGMENT 2
    {
      // SITE1
      {
        0x00000000, 0x10000000, 0x00002a6e, 0x00000000,  //    0         Bit[31:0], Bit[63:32], Bit[95:64], Bit[127:96]
        0x00000000, 0x90000000, 0x0000a6e1, 0x00000000,  //    1
        0x00000000, 0x50000000, 0x00006e19, 0x00000000,  //    2
        0x00000000, 0xd0000000, 0x0000e195, 0x00000000,  //    3
        0x00000000, 0x30000000, 0x0000195d, 0x00000000,  //    4
        0x00000000, 0xb0000000, 0x000095d3, 0x00000000,  //    5
        0x00000000, 0x70000000, 0x00005d3b, 0x00000000,  //    6
        0x00000000, 0xf0000000, 0x0000d3b7, 0x00000000,  //    7
        0x00000000, 0x00000000, 0x00003b7f, 0x00000000,  //    8
        0x00000000, 0x80000000, 0x0000b7f0, 0x00000000,  //    9
        0x00000000, 0x40000000, 0x00007f08, 0x00000000,  //   10
        0x00000000, 0xc0000000, 0x0000f084, 0x00000000,  //   11
        0x00000000, 0x20000000, 0x0000084c, 0x00000000,  //   12
        0x00000000, 0xa0000000, 0x000084c2, 0x00000000,  //   13
        0x00000000, 0x60000000, 0x00004c2a, 0x00000000,  //   14
        0x00000000, 0xe0000000, 0x0000c2a6, 0x00000000   //   15
      },
      // SITE2
      {
        0x00000000, 0x084c0000, 0x00000000, 0x00000000,  //    0
        0x00000000, 0x84c20000, 0x00000000, 0x00000000,  //    1
        0x00000000, 0x4c2a0000, 0x00000000, 0x00000000,  //    2
        0x00000000, 0xc2a60000, 0x00000000, 0x00000000,  //    3
        0x00000000, 0x2a6e0000, 0x00000000, 0x00000000,  //    4
        0x00000000, 0xa6e10000, 0x00000000, 0x00000000,  //    5
        0x00000000, 0x6e190000, 0x00000000, 0x00000000,  //    6
        0x00000000, 0xe1950000, 0x00000000, 0x00000000,  //    7
        0x00000000, 0x195d0000, 0x00000000, 0x00000000,  //    8
        0x00000000, 0x95d30000, 0x00000000, 0x00000000,  //    9
        0x00000000, 0x5d3b0000, 0x00000000, 0x00000000,  //   10
        0x00000000, 0xd3b70000, 0x00000000, 0x00000000,  //   11
        0x00000000, 0x3b7f0000, 0x00000000, 0x00000000,  //   12
        0x00000000, 0xb7f00000, 0x00000000, 0x00000000,  //   13
        0x00000000, 0x7f080000, 0x00000000, 0x00000000,  //   14
        0x00000000, 0xf0840000, 0x00000000, 0x00000000   //   15
      },
      // SITE3
      {
        0x00000000, 0x80000000, 0x0000b7f0, 0x00000000,  //    0
        0x00000000, 0xc0000000, 0x00007f08, 0x00000000,  //    1
        0x00000000, 0xc0000000, 0x0000f084, 0x00000000,  //    2
        0x00000000, 0x20000000, 0x0000084c, 0x00000000,  //    3
        0x00000000, 0xa0000000, 0x000084c2, 0x00000000,  //    4
        0x00000000, 0x60000000, 0x00004c2a, 0x00000000,  //    5
        0x00000000, 0xe0000000, 0x0000c2a6, 0x00000000,  //    6
        0x00000000, 0x10000000, 0x00002a6e, 0x00000000,  //    7
        0x00000000, 0x90000000, 0x0000a6e1, 0x00000000,  //    8
        0x00000000, 0x50000000, 0x00006e19, 0x00000000,  //    9
        0x00000000, 0xd0000000, 0x0000e195, 0x00000000,  //   10
        0x00000000, 0x30000000, 0x0000195d, 0x00000000,  //   11
        0x00000000, 0xb0000000, 0x000095d3, 0x00000000,  //   12
        0x00000000, 0x70000000, 0x00005d3b, 0x00000000,  //   13
        0x00000000, 0xf0000000, 0x0000d3b7, 0x00000000,  //   14
        0x00000000, 0x00000000, 0x00003b7f, 0x00000000   //   15
      },
      // SITE4
      {
        0x00000000, 0x95d30000, 0x00000000, 0x00000000,  //    0
        0x00000000, 0x5d3b0000, 0x00000000, 0x00000000,  //    1
        0x00000000, 0xd3b70000, 0x00000000, 0x00000000,  //    2
        0x00000000, 0x3b7f0000, 0x00000000, 0x00000000,  //    3
        0x00000000, 0xb7f00000, 0x00000000, 0x00000000,  //    4
        0x00000000, 0x7f080000, 0x00000000, 0x00000000,  //    5
        0x00000000, 0xf0840000, 0x00000000, 0x00000000,  //    6
        0x00000000, 0x084c0000, 0x00000000, 0x00000000,  //    7
        0x00000000, 0x84c20000, 0x00000000, 0x00000000,  //    8
        0x00000000, 0x4c2a0000, 0x00000000, 0x00000000,  //    9
        0x00000000, 0xc2a60000, 0x00000000, 0x00000000,  //   10
        0x00000000, 0x2a6e0000, 0x00000000, 0x00000000,  //   11
        0x00000000, 0xa6e10000, 0x00000000, 0x00000000,  //   12
        0x00000000, 0x6e190000, 0x00000000, 0x00000000,  //   13
        0x00000000, 0xe1950000, 0x00000000, 0x00000000,  //   14
        0x00000000, 0x195d0000, 0x00000000, 0x00000000   //   15
      }

    },
    // SEGMENT 3
    {
      // SITE1
      {
        0x00000000, 0x0c2a6e10, 0x00000000, 0x00000000,  //    0        Bit[31:0], Bit[63:32], Bit[95:64], Bit[127:96]
        0x00000000, 0x02a6e190, 0x00000000, 0x00000000,  //    1
        0x00000000, 0x0a6e1950, 0x00000000, 0x00000000,  //    2
        0x00000000, 0x06e195d0, 0x00000000, 0x00000000,  //    3
        0x00000000, 0x0e195d30, 0x00000000, 0x00000000,  //    4
        0x00000000, 0x0195d3b0, 0x00000000, 0x00000000,  //    5
        0x00000000, 0x095d3b70, 0x00000000, 0x00000000,  //    6
        0x00000000, 0x05d3b7f0, 0x00000000, 0x00000000,  //    7
        0x00000000, 0x0d3b7f00, 0x00000000, 0x00000000,  //    8
        0x00000000, 0x03b7f080, 0x00000000, 0x00000000,  //    9
        0x00000000, 0x0b7f0840, 0x00000000, 0x00000000,  //   10
        0x00000000, 0x07f084c0, 0x00000000, 0x00000000,  //   11
        0x00000000, 0x0f084c20, 0x00000000, 0x00000000,  //   12
        0x00000000, 0x0084c2a0, 0x00000000, 0x00000000,  //   13
        0x00000000, 0x084c2a60, 0x00000000, 0x00000000,  //   14
        0x00000000, 0x04c2a6e0, 0x00000000, 0x00000000   //   15
      },
      // SITE2
      {
        0x00000000, 0x00000840, 0x00000000, 0x00000000,  //    0
        0x00000000, 0x000084c0, 0x00000000, 0x00000000,  //    1
        0x00000000, 0x00004c20, 0x00000000, 0x00000000,  //    2
        0x00000000, 0x0000c2a0, 0x00000000, 0x00000000,  //    3
        0x00000000, 0x00002a60, 0x00000000, 0x00000000,  //    4
        0x00000000, 0x0000a6e0, 0x00000000, 0x00000000,  //    5
        0x00000000, 0x00006e10, 0x00000000, 0x00000000,  //    6
        0x00000000, 0x0000e190, 0x00000000, 0x00000000,  //    7
        0x00000000, 0x00001950, 0x00000000, 0x00000000,  //    8
        0x00000000, 0x000095d0, 0x00000000, 0x00000000,  //    9
        0x00000000, 0x00005d30, 0x00000000, 0x00000000,  //   10
        0x00000000, 0x0000d3b0, 0x00000000, 0x00000000,  //   11
        0x00000000, 0x00003b70, 0x00000000, 0x00000000,  //   12
        0x00000000, 0x0000b7f0, 0x00000000, 0x00000000,  //   13
        0x00000000, 0x00007f00, 0x00000000, 0x00000000,  //   14
        0x00000000, 0x0000f080, 0x00000000, 0x00000000   //   15
      },
      // SITE3
      {
        0x00000000, 0x03b7f080, 0x00000000, 0x00000000,  //    0
        0x00000000, 0x0b7f08c0, 0x00000000, 0x00000000,  //    1
        0x00000000, 0x07f084c0, 0x00000000, 0x00000000,  //    2
        0x00000000, 0x0f084c20, 0x00000000, 0x00000000,  //    3
        0x00000000, 0x0084c2a0, 0x00000000, 0x00000000,  //    4
        0x00000000, 0x084c2a60, 0x00000000, 0x00000000,  //    5
        0x00000000, 0x04c2a6e0, 0x00000000, 0x00000000,  //    6
        0x00000000, 0x0c2a6e10, 0x00000000, 0x00000000,  //    7
        0x00000000, 0x02a6e190, 0x00000000, 0x00000000,  //    8
        0x00000000, 0x0a6e1950, 0x00000000, 0x00000000,  //    9
        0x00000000, 0x06e195d0, 0x00000000, 0x00000000,  //   10
        0x00000000, 0x0e195d30, 0x00000000, 0x00000000,  //   11
        0x00000000, 0x0195d3b0, 0x00000000, 0x00000000,  //   12
        0x00000000, 0x095d3b70, 0x00000000, 0x00000000,  //   13
        0x00000000, 0x05d3b7f0, 0x00000000, 0x00000000,  //   14
        0x00000000, 0x0d3b7f00, 0x00000000, 0x00000000   //   15
      },
      // SITE4
      {
        0x00000000, 0x000095d0, 0x00000000, 0x00000000,  //    0
        0x00000000, 0x00005d30, 0x00000000, 0x00000000,  //    1
        0x00000000, 0x0000d3b0, 0x00000000, 0x00000000,  //    2
        0x00000000, 0x00003b70, 0x00000000, 0x00000000,  //    3
        0x00000000, 0x0000b7f0, 0x00000000, 0x00000000,  //    4
        0x00000000, 0x00007f00, 0x00000000, 0x00000000,  //    5
        0x00000000, 0x0000f080, 0x00000000, 0x00000000,  //    6
        0x00000000, 0x00000840, 0x00000000, 0x00000000,  //    7
        0x00000000, 0x000084c0, 0x00000000, 0x00000000,  //    8
        0x00000000, 0x00004c20, 0x00000000, 0x00000000,  //    9
        0x00000000, 0x0000c2a0, 0x00000000, 0x00000000,  //   10
        0x00000000, 0x00002a60, 0x00000000, 0x00000000,  //   11
        0x00000000, 0x0000a6e0, 0x00000000, 0x00000000,  //   12
        0x00000000, 0x00006e10, 0x00000000, 0x00000000,  //   13
        0x00000000, 0x0000e190, 0x00000000, 0x00000000,  //   14
        0x00000000, 0x00001950, 0x00000000, 0x00000000   //   15
      }

    },
    // SEGMENT 4
    {
      // SITE1
      {
        0x6e000000, 0x0000000a, 0x00000000, 0x00000000,  //    0        Bit[31:0], Bit[63:32], Bit[95:64], Bit[127:96]
        0xe1000000, 0x00000006, 0x00000000, 0x00000000,  //    1
        0x19000000, 0x0000000e, 0x00000000, 0x00000000,  //    2
        0x95000000, 0x00000001, 0x00000000, 0x00000000,  //    3
        0x5d000000, 0x00000009, 0x00000000, 0x00000000,  //    4
        0xd3000000, 0x00000005, 0x00000000, 0x00000000,  //    5
        0x3b000000, 0x0000000d, 0x00000000, 0x00000000,  //    6
        0xb7000000, 0x00000003, 0x00000000, 0x00000000,  //    7
        0x7f000000, 0x0000000b, 0x00000000, 0x00000000,  //    8
        0xf0000000, 0x00000007, 0x00000000, 0x00000000,  //    9
        0x08000000, 0x0000000f, 0x00000000, 0x00000000,  //   10
        0x84000000, 0x00000000, 0x00000000, 0x00000000,  //   11
        0x4c000000, 0x00000008, 0x00000000, 0x00000000,  //   12
        0xc2000000, 0x00000004, 0x00000000, 0x00000000,  //   13
        0x2a000000, 0x0000000c, 0x00000000, 0x00000000,  //   14
        0xa6000000, 0x00000002, 0x00000000, 0x00000000   //   15
      },
      // SITE2
      {
        0x84c20000, 0x00000000, 0x00000000, 0x00000000,  //    0
        0x4c2a0000, 0x00000008, 0x00000000, 0x00000000,  //    1
        0xc2a60000, 0x00000004, 0x00000000, 0x00000000,  //    2
        0x2a6e0000, 0x0000000c, 0x00000000, 0x00000000,  //    3
        0xa6e10000, 0x00000002, 0x00000000, 0x00000000,  //    4
        0x6e190000, 0x0000000a, 0x00000000, 0x00000000,  //    5
        0xe1950000, 0x00000006, 0x00000000, 0x00000000,  //    6
        0x195d0000, 0x0000000e, 0x00000000, 0x00000000,  //    7
        0x95d30000, 0x00000001, 0x00000000, 0x00000000,  //    8
        0x5d3b0000, 0x00000009, 0x00000000, 0x00000000,  //    9
        0xd3b70000, 0x00000005, 0x00000000, 0x00000000,  //   10
        0x3b7f0000, 0x0000000d, 0x00000000, 0x00000000,  //   11
        0xb7f00000, 0x00000003, 0x00000000, 0x00000000,  //   12
        0x7f080000, 0x0000000b, 0x00000000, 0x00000000,  //   13
        0xf0840000, 0x00000007, 0x00000000, 0x00000000,  //   14
        0x084c0000, 0x0000000f, 0x00000000, 0x00000000   //   15
      },
      // SITE3
      {
        0xb7f08000, 0x00000003, 0x00000000, 0x00000000,  //    0
        0x7f08c000, 0x0000000b, 0x00000000, 0x00000000,  //    1
        0xf084c000, 0x00000007, 0x00000000, 0x00000000,  //    2
        0x084c2000, 0x0000000f, 0x00000000, 0x00000000,  //    3
        0x84c2a000, 0x00000000, 0x00000000, 0x00000000,  //    4
        0x4c2a6000, 0x00000008, 0x00000000, 0x00000000,  //    5
        0xc2a6e000, 0x00000004, 0x00000000, 0x00000000,  //    6
        0x2a6e1000, 0x0000000c, 0x00000000, 0x00000000,  //    7
        0xa6e19000, 0x00000002, 0x00000000, 0x00000000,  //    8
        0x6e195000, 0x0000000a, 0x00000000, 0x00000000,  //    9
        0xe195d000, 0x00000006, 0x00000000, 0x00000000,  //   10
        0x195d3000, 0x0000000e, 0x00000000, 0x00000000,  //   11
        0x95d3b000, 0x00000001, 0x00000000, 0x00000000,  //   12
        0x5d3b7000, 0x00000009, 0x00000000, 0x00000000,  //   13
        0xd3b7f000, 0x00000005, 0x00000000, 0x00000000,  //   14
        0x3b7f0000, 0x0000000d, 0x00000000, 0x00000000   //   15
      },
      // SITE4
      {
        0x95d00000, 0x00000001, 0x00000000, 0x00000000,  //    0
        0x5d300000, 0x00000009, 0x00000000, 0x00000000,  //    1
        0xd3b00000, 0x00000005, 0x00000000, 0x00000000,  //    2
        0x3b700000, 0x0000000d, 0x00000000, 0x00000000,  //    3
        0xb7f00000, 0x00000003, 0x00000000, 0x00000000,  //    4
        0x7f000000, 0x0000000b, 0x00000000, 0x00000000,  //    5
        0xf0800000, 0x00000007, 0x00000000, 0x00000000,  //    6
        0x08400000, 0x0000000f, 0x00000000, 0x00000000,  //    7
        0x84c00000, 0x00000000, 0x00000000, 0x00000000,  //    8
        0x4c200000, 0x00000008, 0x00000000, 0x00000000,  //    9
        0xc2a00000, 0x00000004, 0x00000000, 0x00000000,  //   10
        0x2a600000, 0x0000000c, 0x00000000, 0x00000000,  //   11
        0xa6e00000, 0x00000002, 0x00000000, 0x00000000,  //   12
        0x6e100000, 0x0000000a, 0x00000000, 0x00000000,  //   13
        0xe1900000, 0x00000006, 0x00000000, 0x00000000,  //   14
        0x19500000, 0x0000000e, 0x00000000, 0x00000000   //   15
      }

    },
    // SEGMENT 5
    {
      // SITE1
      {
        0x002a6e19, 0x00000000, 0x00000000, 0x00000000,  //    0        Bit[31:0], Bit[63:32], Bit[95:64], Bit[127:96]
        0x00a6e195, 0x00000000, 0x00000000, 0x00000000,  //    1
        0x006e195d, 0x00000000, 0x00000000, 0x00000000,  //    2
        0x00e195d3, 0x00000000, 0x00000000, 0x00000000,  //    3
        0x00195d3b, 0x00000000, 0x00000000, 0x00000000,  //    4
        0x0095d3b7, 0x00000000, 0x00000000, 0x00000000,  //    5
        0x005d3b7f, 0x00000000, 0x00000000, 0x00000000,  //    6
        0x00d3b7f0, 0x00000000, 0x00000000, 0x00000000,  //    7
        0x003b7f08, 0x00000000, 0x00000000, 0x00000000,  //    8
        0x00b7f084, 0x00000000, 0x00000000, 0x00000000,  //    9
        0x007f084c, 0x00000000, 0x00000000, 0x00000000,  //   10
        0x00f084c2, 0x00000000, 0x00000000, 0x00000000,  //   11
        0x00084c2a, 0x00000000, 0x00000000, 0x00000000,  //   12
        0x0084c2a6, 0x00000000, 0x00000000, 0x00000000,  //   13
        0x004c2a6e, 0x00000000, 0x00000000, 0x00000000,  //   14
        0x00c2a6e1, 0x00000000, 0x00000000, 0x00000000   //   15
      },
      // SITE2
      {
        0x0000084c, 0x00000000, 0x00000000, 0x00000000,  //    0
        0x000084c2, 0x00000000, 0x00000000, 0x00000000,  //    1
        0x00004c2a, 0x00000000, 0x00000000, 0x00000000,  //    2
        0x0000c2a6, 0x00000000, 0x00000000, 0x00000000,  //    3
        0x00002a6e, 0x00000000, 0x00000000, 0x00000000,  //    4
        0x0000a6e1, 0x00000000, 0x00000000, 0x00000000,  //    5
        0x00006e19, 0x00000000, 0x00000000, 0x00000000,  //    6
        0x0000e195, 0x00000000, 0x00000000, 0x00000000,  //    7
        0x0000195d, 0x00000000, 0x00000000, 0x00000000,  //    8
        0x000095d3, 0x00000000, 0x00000000, 0x00000000,  //    9
        0x00005d3b, 0x00000000, 0x00000000, 0x00000000,  //   10
        0x0000d3b7, 0x00000000, 0x00000000, 0x00000000,  //   11
        0x00003b7f, 0x00000000, 0x00000000, 0x00000000,  //   12
        0x0000b7f0, 0x00000000, 0x00000000, 0x00000000,  //   13
        0x00007f08, 0x00000000, 0x00000000, 0x00000000,  //   14
        0x0000f084, 0x00000000, 0x00000000, 0x00000000   //   15
      },
      // SITE3
      {
        0x00000f08, 0x00000000, 0x00000000, 0x00000000,  //    0
        0x0000008c, 0x00000000, 0x00000000, 0x00000000,  //    1
        0x0000084c, 0x00000000, 0x00000000, 0x00000000,  //    2
        0x000004c2, 0x00000000, 0x00000000, 0x00000000,  //    3
        0x00000c2a, 0x00000000, 0x00000000, 0x00000000,  //    4
        0x000002a6, 0x00000000, 0x00000000, 0x00000000,  //    5
        0x00000a6e, 0x00000000, 0x00000000, 0x00000000,  //    6
        0x000006e1, 0x00000000, 0x00000000, 0x00000000,  //    7
        0x00000e19, 0x00000000, 0x00000000, 0x00000000,  //    8
        0x00000195, 0x00000000, 0x00000000, 0x00000000,  //    9
        0x0000095d, 0x00000000, 0x00000000, 0x00000000,  //   10
        0x000005d3, 0x00000000, 0x00000000, 0x00000000,  //   11
        0x00000d3b, 0x00000000, 0x00000000, 0x00000000,  //   12
        0x000003b7, 0x00000000, 0x00000000, 0x00000000,  //   13
        0x00000b7f, 0x00000000, 0x00000000, 0x00000000,  //   14
        0x000007f0, 0x00000000, 0x00000000, 0x00000000   //   15
      },
      // SITE4
      {
        0x0005d3b7, 0x00000000, 0x00000000, 0x00000000,  //    0
        0x000d3b7f, 0x00000000, 0x00000000, 0x00000000,  //    1
        0x0003b7f0, 0x00000000, 0x00000000, 0x00000000,  //    2
        0x000b7f08, 0x00000000, 0x00000000, 0x00000000,  //    3
        0x0007f084, 0x00000000, 0x00000000, 0x00000000,  //    4
        0x000f084c, 0x00000000, 0x00000000, 0x00000000,  //    5
        0x000084c2, 0x00000000, 0x00000000, 0x00000000,  //    6
        0x00084c2a, 0x00000000, 0x00000000, 0x00000000,  //    7
        0x0004c2a6, 0x00000000, 0x00000000, 0x00000000,  //    8
        0x000c2a6e, 0x00000000, 0x00000000, 0x00000000,  //    9
        0x0002a6e1, 0x00000000, 0x00000000, 0x00000000,  //   10
        0x000a6e19, 0x00000000, 0x00000000, 0x00000000,  //   11
        0x0006e195, 0x00000000, 0x00000000, 0x00000000,  //   12
        0x000e195d, 0x00000000, 0x00000000, 0x00000000,  //   13
        0x000195d3, 0x00000000, 0x00000000, 0x00000000,  //   14
        0x00095d3b, 0x00000000, 0x00000000, 0x00000000   //   15
      }
    }
};

TEST(SEGMENT_READER_TEST)
{
    std::cout << std::endl << "SEGMENT_READER_TEST" << std::endl;

    captureInfo.Dump();

    const ChannelDescriptorVector& channelDescriptorVector = captureInfo.GetChannelDescriptorVector();
    const SegmentSet& segmentSet = captureInfo.GetSegmentSet();

    size_t segment_idx = 0;
    for (SegmentSet::iterator segmentItr(segmentSet.begin()), endSegmentItr(segmentSet.end()); segmentItr != endSegmentItr; ++segmentItr, ++segment_idx)
    {
        uint32_t segmentNo = *segmentItr;
        UTL::UnsignedM1D resultData(size_per_vector * num_words);
        SegmentReader* segmentReader = new ParallelSegmentReader(segmentNo, &captureInfo);
        CHECK_EQUAL(segmentNo, segmentReader->GetSegmentNo());
        segmentReader->Reset();
        segmentReader->Start();
        segmentReader->LoadData(loadCaptureData);
        UnsignedM wordCount = 0;
        segmentReader->ReadCaptureWordCount(wordCount);
        BoolM isTimeOut = false;
        segmentReader->WaitForCapture(isTimeOut);
        segmentReader->SetResultData(&resultData);
        segmentReader->Read();

        UTL::UnsignedM1D* rtnResultData = segmentReader->GetResultData();
        CHECK(rtnResultData != NULL);

        if (rtnResultData != NULL)
        {
            MP_DSPCAPT::Dump(*rtnResultData, size_per_vector);

            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
            {
                UTL::SITE site_no = *siteItr;
                CHECK_EQUAL(false, isTimeOut);
                CHECK_EQUAL(num_words, wordCount[site_no]);

                for (size_t result_idx = 0; result_idx < rtnResultData->GetSize(); result_idx++)
                {
/*
                    cout << "expected_per_segment_result_data[SEGMENT_" << segment_idx << "][SITE_" << site_no << "][" << result_idx << "]=" 
                         << expected_per_segment_result_data[segment_idx][site_no - 1][result_idx] << endl;
                    cout << "*rtnResultData[SITE_" << site_no << "][" << result_idx << "]=" << (*rtnResultData)[site_no][result_idx] << "\n" << endl;
*/
                    CHECK_EQUAL(expected_per_segment_result_data[segment_idx][site_no - 1][result_idx], (*rtnResultData)[site_no][result_idx]);
                }
            }
        }
        segmentReader->Dump();
        segmentReader->destroy();
    }
}

uint32_t expected_result_data[num_sites][result_data_size] =
{
  // SITE1
  {
    0x6e2a6e19, 0x1c2a6e1a, 0xa6e12a6e, 0x000006e1,  //    0
    0xe1a6e195, 0x92a6e196, 0x6e19a6e1, 0x00000e19,  //    1
    0x196e195d, 0x5a6e195e, 0xe1956e19, 0x00000195,  //    2
    0x95e195d3, 0xd6e195d1, 0x195de195, 0x0000095d,  //    3
    0x5d195d3b, 0x3e195d39, 0x95d3195d, 0x000005d3,  //    4
    0xd395d3b7, 0xb195d3b5, 0x5d3b95d3, 0x00000d3b,  //    5
    0x3b5d3b7f, 0x795d3b7d, 0xd3b75d3b, 0x000003b7,  //    6
    0xb7d3b7f0, 0xf5d3b7f3, 0x3b7fd3b7, 0x00000b7f,  //    7
    0x7f3b7f08, 0x0d3b7f0b, 0xb7f03b7f, 0x000007f0,  //    8
    0xf0b7f084, 0x83b7f087, 0x7f08b7f0, 0x00000f08,  //    9
    0x087f084c, 0x4b7f084f, 0xf0847f08, 0x00000084,  //   10
    0x84f084c2, 0xc7f084c0, 0x084cf084, 0x0000084c,  //   11
    0x4c084c2a, 0x2f084c28, 0x84c2084c, 0x000004c2,  //   12
    0xc284c2a6, 0xa084c2a4, 0x4c2a84c2, 0x00000c2a,  //   13
    0x2a4c2a6e, 0x684c2a6c, 0xc2a64c2a, 0x000002a6,  //   14
    0xa6c2a6e1, 0xe4c2a6e2, 0x2a6ec2a6, 0x00000a6e   //   15
  },
  // SITE2
  {
    0x84c2084c, 0x084c0840, 0xc2a084c2, 0x00000084,  //    0
    0x4c2a84c2, 0x84c284c8, 0x2a684c2a, 0x0000084c,  //    1
    0xc2a64c2a, 0x4c2a4c24, 0xa6e4c2a6, 0x000004c2,  //    2
    0x2a6ec2a6, 0xc2a6c2ac, 0x6e1c2a6e, 0x00000c2a,  //    3
    0xa6e12a6e, 0x2a6e2a62, 0xe192a6e1, 0x000002a6,  //    4
    0x6e19a6e1, 0xa6e1a6ea, 0x195a6e19, 0x00000a6e,  //    5
    0xe1956e19, 0x6e196e16, 0x95d6e195, 0x000006e1,  //    6
    0x195de195, 0xe195e19e, 0x5d3e195d, 0x00000e19,  //    7
    0x95d3195d, 0x195d1951, 0xd3b195d3, 0x00000195,  //    8
    0x5d3b95d3, 0x95d395d9, 0x3b795d3b, 0x0000095d,  //    9
    0xd3b75d3b, 0x5d3b5d35, 0xb7f5d3b7, 0x000005d3,  //   10
    0x3b7fd3b7, 0xd3b7d3bd, 0x7f0d3b7f, 0x00000d3b,  //   11
    0xb7f03b7f, 0x3b7f3b73, 0xf083b7f0, 0x000003b7,  //   12
    0x7f08b7f0, 0xb7f0b7fb, 0x084b7f08, 0x00000b7f,  //   13
    0xf0847f08, 0x7f087f07, 0x84c7f084, 0x000007f0,  //   14
    0x084cf084, 0xf084f08f, 0x4c2f084c, 0x00000f08   //   15
  },
  // SITE3
  {
    0xb7f08f08, 0x83b7f083, 0x7f08b7f0, 0x00000f08,  //    0
    0x7f08c08c, 0xcb7f08cb, 0xf08c7f08, 0x0000008c,  //    1
    0xf084c84c, 0xc7f084c7, 0x084cf084, 0x0000084c,  //    2
    0x084c24c2, 0x2f084c2f, 0x84c2084c, 0x000004c2,  //    3
    0x84c2ac2a, 0xa084c2a0, 0x4c2a84c2, 0x00000c2a,  //    4
    0x4c2a62a6, 0x684c2a68, 0xc2a64c2a, 0x000002a6,  //    5
    0xc2a6ea6e, 0xe4c2a6e4, 0x2a6ec2a6, 0x00000a6e,  //    6
    0x2a6e16e1, 0x1c2a6e1c, 0xa6e12a6e, 0x000006e1,  //    7
    0xa6e19e19, 0x92a6e192, 0x6e19a6e1, 0x00000e19,  //    8
    0x6e195195, 0x5a6e195a, 0xe1956e19, 0x00000195,  //    9
    0xe195d95d, 0xd6e195d6, 0x195de195, 0x0000095d,  //   10
    0x195d35d3, 0x3e195d3e, 0x95d3195d, 0x000005d3,  //   11
    0x95d3bd3b, 0xb195d3b1, 0x5d3b95d3, 0x00000d3b,  //   12
    0x5d3b73b7, 0x795d3b79, 0xd3b75d3b, 0x000003b7,  //   13
    0xd3b7fb7f, 0xf5d3b7f5, 0x3b7fd3b7, 0x00000b7f,  //   14
    0x3b7f07f0, 0x0d3b7f0d, 0xb7f03b7f, 0x000007f0   //   15
  },
  // SITE4
  {
    0x95d5d3b7, 0x95d395d1, 0x3b795d3b, 0x0000095d,  //    0
    0x5d3d3b7f, 0x5d3b5d39, 0xb7f5d3b7, 0x000005d3,  //    1
    0xd3b3b7f0, 0xd3b7d3b5, 0x7f0d3b7f, 0x00000d3b,  //    2
    0x3b7b7f08, 0x3b7f3b7d, 0xf083b7f0, 0x000003b7,  //    3
    0xb7f7f084, 0xb7f0b7f3, 0x084b7f08, 0x00000b7f,  //    4
    0x7f0f084c, 0x7f087f0b, 0x84c7f084, 0x000007f0,  //    5
    0xf08084c2, 0xf084f087, 0x4c2f084c, 0x00000f08,  //    6
    0x08484c2a, 0x084c084f, 0xc2a084c2, 0x00000084,  //    7
    0x84c4c2a6, 0x84c284c0, 0x2a684c2a, 0x0000084c,  //    8
    0x4c2c2a6e, 0x4c2a4c28, 0xa6e4c2a6, 0x000004c2,  //    9
    0xc2a2a6e1, 0xc2a6c2a4, 0x6e1c2a6e, 0x00000c2a,  //   10
    0x2a6a6e19, 0x2a6e2a6c, 0xe192a6e1, 0x000002a6,  //   11
    0xa6e6e195, 0xa6e1a6e2, 0x195a6e19, 0x00000a6e,  //   12
    0x6e1e195d, 0x6e196e1a, 0x95d6e195, 0x000006e1,  //   13
    0xe19195d3, 0xe195e196, 0x5d3e195d, 0x00000e19,  //   14
    0x19595d3b, 0x195d195e, 0xd3b195d3, 0x00000195   //   15
  }

};


TEST(CAPTURE_READER_SERIAL_TEST)
{
    std::cout << std::endl << "CAPTURE_READER_SERIAL_TEST" << std::endl;

    CaptureInfo captureInfo_tmp(captureInfo);
    ParallelCaptureReader parallelCaptureReader(captureInfo_tmp);
    CaptureReader* captureReader = &parallelCaptureReader;
    captureReader->SetForceSerial(true);
    captureReader->Reset();
    captureReader->Start();

    const ChannelDescriptorVector& channelDescriptorVector = captureInfo_tmp.GetChannelDescriptorVector();
    const SegmentSet& segmentSet = captureInfo_tmp.GetSegmentSet();

    for (SegmentSet::iterator itr(segmentSet.begin()), etr(segmentSet.end()); itr != etr; ++itr)
    {
        uint32_t segmentNo = *itr;
        CHECK_EQUAL(true, captureReader->LoadData(segmentNo, loadCaptureData));
    }

    UnsignedM wordCount;
    captureReader->ReadCaptureWordCount(wordCount);
    BoolM isTimeOut = false;
    captureReader->WaitForCapture(isTimeOut);
    UTL::UnsignedM1D resultData(captureInfo.GetNumWords() * 4, 0);
    captureReader->Read(resultData);

    MP_DSPCAPT::Dump(resultData, size_per_vector);

    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
    {
        UTL::SITE site_no = *siteItr;
        CHECK_EQUAL(false, isTimeOut[site_no]);
        CHECK_EQUAL(num_words, wordCount[site_no]);

        for (size_t result_idx = 0; result_idx < resultData.GetSize(); result_idx++)
        {
            //cout << "resultData[SITE_" << site_no << "][" << result_idx << "]" << endl;
            CHECK_EQUAL(expected_result_data[site_no - 1][result_idx], resultData[site_no][result_idx]);
        }
    }
    captureReader->Dump();
}

TEST(CAPTURE_READER_MULTITHREAD_TEST)
{
    std::cout << std::endl << "CAPTURE_READER_MULTITREAD_TEST" << std::endl;
/*
    CaptureInfo captureInfo(MP_DSPCAPT::PARALLEL, num_words);
    captureInfo.SetChannelDescriptorVector(channelDescriptorVector);
    captureInfo.SetSegmentSet(segmentSet);
    captureInfo.SetSiteSet(siteSet);
    captureInfo.SetSegmentToSiteSetMap(segmentToSiteSetMap);
    captureInfo.SetSegmentToNumChannelsMap(segmentToNumChannelsMap);
*/
    CaptureInfo captureInfo_tmp(captureInfo);

    ParallelCaptureReader parallelCaptureReader(captureInfo_tmp);
    CaptureReader* captureReader = &parallelCaptureReader;
    captureReader->SetForceSerial(false);
    captureReader->Reset();
    captureReader->Start();

    const ChannelDescriptorVector& channelDescriptorVector = captureInfo_tmp.GetChannelDescriptorVector();
    const SegmentSet& segmentSet = captureInfo_tmp.GetSegmentSet();

    for (SegmentSet::iterator itr(segmentSet.begin()), etr(segmentSet.end()); itr != etr; ++itr)
    {
        uint32_t segmentNo = *itr;
        CHECK_EQUAL(true, captureReader->LoadData(segmentNo, loadCaptureData));
    }

    UnsignedM wordCount;
    captureReader->ReadCaptureWordCount(wordCount);

    BoolM isTimeOut = false;
    captureReader->WaitForCapture(isTimeOut);

    UTL::UnsignedM1D resultData(captureInfo.GetNumWords() * 4, 0);
    captureReader->Read(resultData);

    MP_DSPCAPT::Dump(resultData, size_per_vector);

    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
    {
        UTL::SITE site_no = *siteItr;
        CHECK_EQUAL(false, isTimeOut[site_no]);
        CHECK_EQUAL(num_words, wordCount[site_no]);

        for (size_t result_idx = 0; result_idx < resultData.GetSize(); result_idx++)
        {
            CHECK_EQUAL(expected_result_data[site_no - 1][result_idx], resultData[site_no][result_idx]);
        }
    }
}

TEST(CAPT_MGR_MAP_TEST)
{
    std::cout << std::endl << "CAPT_MGR_MAP_TEST" << std::endl;
    const char* captureNameStr = "myCapture1";
    const UTL::StringS captureName = captureNameStr;
    StringSVector captureNameList(1, captureNameStr);
    CaptMgr* const captureMgr = MP_DSPCAPT::GetInstance();
    CaptureInfo captureInfo_tmp(captureInfo);
    captureMgr->AddCapture(captureName, captureInfo_tmp, num_words);
    captureMgr->StartCapture(captureNameList);

    UnsignedM wordCount = 0;
    captureMgr->ReadCaptureWordCount(captureName, wordCount);
    LTXC::Cosmos::MicroSecDelay timeout = 0;
    BoolM isTimeOut;
    captureMgr->WaitForCapture(captureName, isTimeOut);


    UTL::UnsignedM1D resultData(captureInfo.GetNumWords() * 4, 0);
    captureMgr->ReadCapture(captureName, resultData);

    MP_DSPCAPT::Dump(resultData, size_per_vector);

    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
    {
        UTL::SITE site_no = *siteItr;
        CHECK_EQUAL(false, isTimeOut[site_no]);
        CHECK_EQUAL(num_words, wordCount[site_no]);

        for (size_t result_idx = 0; result_idx < resultData.GetSize(); result_idx++)
        {
            CHECK_EQUAL(expected_result_data[site_no - 1][result_idx], resultData[site_no][result_idx]);
        }
    }
    captureMgr->Dump();
}


const size_t pinml_num_sites = 6;
const size_t pinml_size_per_vector = 2;
const size_t pinml_result_data_size = num_words * pinml_size_per_vector;
uint32_t expected_pinml_result_data[pinml_num_sites][pinml_result_data_size] =
{
  // SITE1
  {
    0x8657e13e, 0x02130a9b,  //    0
    0x657413b4, 0x2130a9b8,  //    1
    0x574e0b7e, 0x130a9b86,  //    2
    0x74ed9bc4, 0x30a9b865,  //    3
    0x4edf870a, 0x0a9b8657,  //    4
    0xedfc5480, 0x29b86574,  //    5
    0xdfc24c4a, 0x1b86574e,  //    6
    0xfc21dce1, 0x386574ed,  //    7
    0xc213c02f, 0x06574edf,  //    8
    0x213032a5, 0x2574edfc,  //    9
    0x130a2a6f, 0x174edfc2,  //   10
    0x30a9bad5, 0x34edfc21,  //   11
    0x0a9ba61b, 0x0edfc213,  //   12
    0xa9b87591, 0x2dfc2130,  //   13
    0x9b866d5b, 0x1fc2130a,  //   14
    0xb865fdf0, 0x3c2130a9   //   15
  },
  // SITE2
  {
    0x8657e13e, 0x02130a9b,  //    0
    0x657413b4, 0x2130a9b8,  //    1
    0x574e0b7e, 0x130a9b86,  //    2
    0x74ed9bc4, 0x30a9b865,  //    3
    0x4edf870a, 0x0a9b8657,  //    4
    0xedfc5480, 0x29b86574,  //    5
    0xdfc24c4a, 0x1b86574e,  //    6
    0xfc21dce1, 0x386574ed,  //    7
    0xc213c02f, 0x06574edf,  //    8
    0x213032a5, 0x2574edfc,  //    9
    0x130a2a6f, 0x174edfc2,  //   10
    0x30a9bad5, 0x34edfc21,  //   11
    0x0a9ba61b, 0x0edfc213,  //   12
    0xa9b87591, 0x2dfc2130,  //   13
    0x9b866d5b, 0x1fc2130a,  //   14
    0xb865fdf0, 0x3c2130a9   //   15
  },
  // SITE3
  {
    0x8657e13e, 0x02130a9b,  //    0
    0x657413b4, 0x2130a9b8,  //    1
    0x574e0b7e, 0x130a9b86,  //    2
    0x74ed9bc4, 0x30a9b865,  //    3
    0x4edf870a, 0x0a9b8657,  //    4
    0xedfc5480, 0x29b86574,  //    5
    0xdfc24c4a, 0x1b86574e,  //    6
    0xfc21dce1, 0x386574ed,  //    7
    0xc213c02f, 0x06574edf,  //    8
    0x213032a5, 0x2574edfc,  //    9
    0x130a2a6f, 0x174edfc2,  //   10
    0x30a9bad5, 0x34edfc21,  //   11
    0x0a9ba61b, 0x0edfc213,  //   12
    0xa9b87591, 0x2dfc2130,  //   13
    0x9b866d5b, 0x1fc2130a,  //   14
    0xb865fdf0, 0x3c2130a9   //   15
  },
  // SITE4
  {
    0x8657e13e, 0x02130a9b,  //    0
    0x657413b4, 0x2130a9b8,  //    1
    0x574e0b7e, 0x130a9b86,  //    2
    0x74ed9bc4, 0x30a9b865,  //    3
    0x4edf870a, 0x0a9b8657,  //    4
    0xedfc5480, 0x29b86574,  //    5
    0xdfc24c4a, 0x1b86574e,  //    6
    0xfc21dce1, 0x386574ed,  //    7
    0xc213c02f, 0x06574edf,  //    8
    0x213032a5, 0x2574edfc,  //    9
    0x130a2a6f, 0x174edfc2,  //   10
    0x30a9bad5, 0x34edfc21,  //   11
    0x0a9ba61b, 0x0edfc213,  //   12
    0xa9b87591, 0x2dfc2130,  //   13
    0x9b866d5b, 0x1fc2130a,  //   14
    0xb865fdf0, 0x3c2130a9   //   15
  }
};


TEST(CAPT_MGR_PINML_TEST)
{
    std::cout << std::endl << "CAPT_MGR_PINML_TEST" << std::endl;
    const char* captureNameStr = "myCapture2";
    const UTL::StringS captureName = captureNameStr;
    StringSVector captureNameList(1, captureNameStr);
    CaptMgr* const captureMgr = MP_DSPCAPT::GetInstance();

    const PinML pins("PG_A_SE");
    captureMgr->AddCapture(captureName, pins, num_words);

    SegmentAccessMgr* segmentAccessMgr = SegmentAccessMgr::GetInstance();

    for (SegmentAccessMgr::iterator it = segmentAccessMgr->begin(); it != segmentAccessMgr->end(); ++it)
    {
        SegmentAccess* segmentAccess = it->second;
        segmentAccess->LoadData(loadCaptureData);
    }

    captureMgr->StartCapture(captureNameList);

    UnsignedM wordCount = 0;
    captureMgr->ReadCaptureWordCount(captureName, wordCount);
    LTXC::Cosmos::MicroSecDelay timeout = 0;
    BoolM isTimeOut;
    captureMgr->WaitForCapture(captureName, isTimeOut);


    UTL::UnsignedM1D resultData(num_words * 2, 0);
    captureMgr->ReadCapture(captureName, resultData);
    MP_DSPCAPT::Dump(resultData, pinml_size_per_vector);

    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
    {
        UTL::SITE site_no = *siteItr;
        CHECK_EQUAL(false, isTimeOut[site_no]);
        CHECK_EQUAL(num_words, wordCount[site_no]);

        for (size_t result_idx = 0; result_idx < resultData.GetSize(); result_idx++)
        {
            CHECK_EQUAL(expected_pinml_result_data[site_no - 1][result_idx], resultData[site_no][result_idx]);
        }
    }
}



// Data to test 8 pins, 4 sites. This should use the new code which uses the
// Hardware swizzling algorithim if the number of sites * numPins <= 32;

const size_t num_fast_words = 16;
const size_t pinml_fast_num_sites = 4;
const size_t pinml_fast_size_per_vector = 1;
const size_t pinml_fast_result_data_size = num_fast_words * pinml_fast_size_per_vector;


//  expected data for 8 pins per site
uint32_t expected_pinml_fast_8pins_result_data[pinml_fast_num_sites][pinml_fast_result_data_size] =
{
  // SITE1
  {
    //        PPPPPPPP
    //        00000000
    //        DDDDDDDD
    //        76543210              

    0x00000001,  //  00090001  [0]
    0x00000002,  //  00000010  [1]
    0x00000004,  //  00000100  [2]
    0x00000008,  //  00001000  [3]
    0x00000010,  //  00010000  [4]
    0x00000020,  //  00100000  [5]
    0x00000040,  //  01000000  [6]
    0x00000080,  //  10000000  [7]
    0x000000C0,  //  11000000  [8]
    0x000000E0,  //  11100000  [9]
    0x000000F0,  //  11110000  [10]
    0x000000F8,  //  11111000  [11]
    0x000000FC,  //  11111100  [12]
    0x000000FE,  //  11111110  [13]
    0x000000FF,  //  11111111  [14]
    0x00000000,  //  00000000  [15]
  },
  // SITE2
  {
    0x00000001,  //  00090001  [0]
    0x00000002,  //  00000010  [1]
    0x00000004,  //  00000100  [2]
    0x00000008,  //  00001000  [3]
    0x00000010,  //  00010000  [4]
    0x00000020,  //  00100000  [5]
    0x00000040,  //  01000000  [6]
    0x00000080,  //  10000000  [7]
    0x000000C0,  //  11000000  [8]
    0x000000E0,  //  11100000  [9]
    0x000000F0,  //  11110000  [10]
    0x000000F8,  //  11111000  [11]
    0x000000FC,  //  11111100  [12]
    0x000000FE,  //  11111110  [13]
    0x000000FF,  //  11111111  [14]
    0x00000000,  //  00000000  [15]
  },
  // SITE3
  {
    0x00000001,  //  00090001  [0]
    0x00000002,  //  00000010  [1]
    0x00000004,  //  00000100  [2]
    0x00000008,  //  00001000  [3]
    0x00000010,  //  00010000  [4]
    0x00000020,  //  00100000  [5]
    0x00000040,  //  01000000  [6]
    0x00000080,  //  10000000  [7]
    0x000000C0,  //  11000000  [8]
    0x000000E0,  //  11100000  [9]
    0x000000F0,  //  11110000  [10]
    0x000000F8,  //  11111000  [11]
    0x000000FC,  //  11111100  [12]
    0x000000FE,  //  11111110  [13]
    0x000000FF,  //  11111111  [14]
    0x00000000,  //  00000000  [15]
  },
  // SITE4
  {
    0x00000001,  //  00000001  [0]
    0x00000002,  //  00000010  [1]
    0x00000004,  //  00000100  [2]
    0x00000008,  //  00001000  [3]
    0x00000010,  //  00010000  [4]
    0x00000020,  //  00100000  [5]
    0x00000040,  //  01000000  [6]
    0x00000080,  //  10000000  [7]
    0x000000C0,  //  11000000  [8]
    0x000000E0,  //  11100000  [9]
    0x000000F0,  //  11110000  [10]
    0x000000F8,  //  11111000  [11]
    0x000000FC,  //  11111100  [12]
    0x000000FE,  //  11111110  [13]
    0x000000FF,  //  11111111  [14]
    0x00000000,  //  00000000  [15]
  }
};

uint32_t raw_32bit8PinsData[] = {
        0x40100401, 0x00000000, 0x00000000,  // 00   
        0x80200802, 0x00000000, 0x00000000,  // 01
        0x00401004, 0x00000001, 0x00000000,  // 02
        0x00802008, 0x00000002, 0x00000000,  // 03
        0x01004010, 0x00000004, 0x00000000,  // 04
        0x02008020, 0x00000008, 0x00000000,  // 05
        0x04010040, 0x00000010, 0x00000000,  // 06
        0x08020080, 0x00000020, 0x00000000,  // 07
        0x0C0300C0, 0x00000030, 0x00000000,  // 08
        0x0E0380E0, 0x00000038, 0x00000000,  // 09
        0x0F03C0F0, 0x0000003C, 0x00000000,  // 10
        0x0F83E0F8, 0x0000003E, 0x00000000,  // 11
        0x0FC3F0FC, 0x0000003F, 0x00000000,  // 12
        0x8FE3F8FE, 0x0000003F, 0x00000000,  // 13
        0xCFF3FCFF, 0x0000003F, 0x00000000,  // 14
        0x00000000, 0x00000000, 0x00000000,  // 15
};


TEST(CAPT_MGR_PINML_FAST_8Pins4Sites_TEST)
{
    std::cout << std::endl << "CAPT_MGR_PINML_FAST_8Pins4Sites_TEST" << std::endl;

    Loadboard* lb = (Loadboard *)TR_FindSymbol("lb_MP1_1slot", EV_LOADBOARD);
    assert(lb != NULL);
    EV_CURTP->SetActiveLoadboard(( BaseSymbol* )lb );

    uint32_t raw_data_idx = 0;
    LoadCaptureData captureData8pins(num_words);
    for (LoadCaptureData::iterator it = captureData8pins.begin(); it != captureData8pins.end(); ++it)
        {
            *it = raw_32bit8PinsData[raw_data_idx++];
        }
    
    captureData8pins.Dump();

    const char* captureNameStr = "myCaptureFast";
    const UTL::StringS captureName = captureNameStr;
    StringSVector captureNameList(1, captureNameStr);
    CaptMgr* const captureMgr = MP_DSPCAPT::GetInstance();

    const PinML pins("PG_Port0Data8Pins");
    captureMgr->AddCapture(captureName, pins, num_words);

    SegmentAccessMgr* segmentAccessMgr = SegmentAccessMgr::GetInstance();

    for (SegmentAccessMgr::iterator it = segmentAccessMgr->begin(); it != segmentAccessMgr->end(); ++it)
    {
        SegmentAccess* segmentAccess = it->second;
        segmentAccess->LoadData(captureData8pins);
    }

    captureMgr->StartCapture(captureNameList);

    UnsignedM wordCount = 0;
    captureMgr->ReadCaptureWordCount(captureName, wordCount);
    LTXC::Cosmos::MicroSecDelay timeout = 0;
    BoolM isTimeOut;
    captureMgr->WaitForCapture(captureName, isTimeOut);


    UTL::UnsignedM1D resultData(num_words, 0);
    captureMgr->ReadCapture(captureName, resultData);
    MP_DSPCAPT::Dump(resultData, pinml_fast_size_per_vector);

    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
    {
        UTL::SITE site_no = *siteItr;
        CHECK_EQUAL(false, isTimeOut[site_no]);
        CHECK_EQUAL(num_words, wordCount[site_no]);

        for (size_t result_idx = 0; result_idx < resultData.GetSize(); result_idx++)
        {
            CHECK_EQUAL(expected_pinml_fast_8pins_result_data[site_no - 1][result_idx], resultData[site_no][result_idx]);
        }
    }
}


// Data to test 1 pin, 4 sites. This should use the new code which uses the
// Hardware swizzling algorithim if the number of sites * numPins <= 32;

//  expected data for 1 pin per site
uint32_t expected_pinml_fast_1pin_result_data[pinml_fast_num_sites][pinml_fast_result_data_size] =
{
  // SITE1
  {
    //        PPPPPPPP
    //        00000000
    //        DDDDDDDD
    //        76543210              

    0x00000001,  //  00090001  [0]
    0x00000000,  //  00000000  [1]
    0x00000000,  //  00000000  [2]
    0x00000001,  //  00000001  [3]
    0x00000000,  //  00000000  [4]
    0x00000001,  //  00000001  [5]
    0x00000000,  //  00000000  [6]
    0x00000000,  //  00000000  [7]
    0x00000000,  //  00000000  [8]
    0x00000001,  //  00000001  [9]
    0x00000001,  //  00000001  [10]
    0x00000000,  //  00001000  [11]
    0x00000001,  //  00000001  [12]
    0x00000000,  //  00000000  [13]
    0x00000001,  //  00000001  [14]
    0x00000001,  //  00000001  [15]
  },
  // SITE2
  {
    0x00000001,  //  00090001  [0]
    0x00000000,  //  00000000  [1]
    0x00000000,  //  00000000  [2]
    0x00000001,  //  00000001  [3]
    0x00000000,  //  00000000  [4]
    0x00000001,  //  00000001  [5]
    0x00000000,  //  00000000  [6]
    0x00000000,  //  00000000  [7]
    0x00000000,  //  00000000  [8]
    0x00000001,  //  00000001  [9]
    0x00000001,  //  00000001  [10]
    0x00000000,  //  00001000  [11]
    0x00000001,  //  00000001  [12]
    0x00000000,  //  00000000  [13]
    0x00000001,  //  00000001  [14]
    0x00000001,  //  00000001  [15]
  },
  // SITE3
  {
    0x00000001,  //  00090001  [0]
    0x00000000,  //  00000000  [1]
    0x00000000,  //  00000000  [2]
    0x00000001,  //  00000001  [3]
    0x00000000,  //  00000000  [4]
    0x00000001,  //  00000001  [5]
    0x00000000,  //  00000000  [6]
    0x00000000,  //  00000000  [7]
    0x00000000,  //  00000000  [8]
    0x00000001,  //  00000001  [9]
    0x00000001,  //  00000001  [10]
    0x00000000,  //  00001000  [11]
    0x00000001,  //  00000001  [12]
    0x00000000,  //  00000000  [13]
    0x00000001,  //  00000001  [14]
    0x00000001,  //  00000001  [15]
  },
  // SITE4
  {
    0x00000001,  //  00090001  [0]
    0x00000000,  //  00000000  [1]
    0x00000000,  //  00000000  [2]
    0x00000001,  //  00000001  [3]
    0x00000000,  //  00000000  [4]
    0x00000001,  //  00000001  [5]
    0x00000000,  //  00000000  [6]
    0x00000000,  //  00000000  [7]
    0x00000000,  //  00000000  [8]
    0x00000001,  //  00000001  [9]
    0x00000001,  //  00000001  [10]
    0x00000000,  //  00001000  [11]
    0x00000001,  //  00000001  [12]
    0x00000000,  //  00000000  [13]
    0x00000001,  //  00000001  [14]
    0x00000001,  //  00000001  [15]
  }
};



uint32_t raw_32bit1PinData[] = {
        0x40100401, 0x00000000, 0x00000000,  // 00   
        0x00000000, 0x00000000, 0x00000000,  // 01
        0x00000000, 0x00000000, 0x00000000,  // 02
        0x40100401, 0x00000000, 0x00000000,  // 03
        0x00000000, 0x00000000, 0x00000000,  // 04
        0x40100401, 0x00000000, 0x00000000,  // 05
        0x00000000, 0x00000000, 0x00000000,  // 06
        0x00000000, 0x00000000, 0x00000000,  // 07
        0x00000000, 0x00000000, 0x00000000,  // 08
        0x40100401, 0x00000000, 0x00000000,  // 09
        0x40100401, 0x00000000, 0x00000000,  // 10
        0x00000000, 0x00000000, 0x00000000,  // 11
        0x40100401, 0x00000000, 0x00000000,  // 12
        0x00000000, 0x00000000, 0x00000000,  // 13
        0x40100401, 0x00000000, 0x00000000,  // 14
        0x40100401, 0x00000000, 0x00000000,  // 15
};

TEST(CAPT_MGR_PINML_FAST_1Pin4Sites_TEST)
{
    std::cout << std::endl << "CAPT_MGR_PINML_FAST_1Pin4Sites_TEST" << std::endl;

    Loadboard* lb = (Loadboard *)TR_FindSymbol("lb_MP1_1slot", EV_LOADBOARD);
    assert(lb != NULL);
    EV_CURTP->SetActiveLoadboard(( BaseSymbol* )lb );

    uint32_t raw_data_idx = 0;
    LoadCaptureData captureData1pin(num_words);
    for (LoadCaptureData::iterator it = captureData1pin.begin(); it != captureData1pin.end(); ++it)
        {
            *it = raw_32bit1PinData[raw_data_idx++];
        }
    
    captureData1pin.Dump();

    const char* captureNameStr = "myCaptureFast";
    const UTL::StringS captureName = captureNameStr;
    StringSVector captureNameList(1, captureNameStr);
    CaptMgr* const captureMgr = MP_DSPCAPT::GetInstance();

    const PinML pins("P0D0");
    captureMgr->AddCapture(captureName, pins, num_words);

    SegmentAccessMgr* segmentAccessMgr = SegmentAccessMgr::GetInstance();

    for (SegmentAccessMgr::iterator it = segmentAccessMgr->begin(); it != segmentAccessMgr->end(); ++it)
    {
        SegmentAccess* segmentAccess = it->second;
        segmentAccess->LoadData(captureData1pin);
    }

    captureMgr->StartCapture(captureNameList);

    UnsignedM wordCount = 0;
    captureMgr->ReadCaptureWordCount(captureName, wordCount);
    LTXC::Cosmos::MicroSecDelay timeout = 0;
    BoolM isTimeOut;
    captureMgr->WaitForCapture(captureName, isTimeOut);


    UTL::UnsignedM1D resultData(num_words, 0);
    captureMgr->ReadCapture(captureName, resultData);
    MP_DSPCAPT::Dump(resultData, pinml_fast_size_per_vector);

    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
    {
        UTL::SITE site_no = *siteItr;
        CHECK_EQUAL(false, isTimeOut[site_no]);
        CHECK_EQUAL(num_words, wordCount[site_no]);

        for (size_t result_idx = 0; result_idx < resultData.GetSize(); result_idx++)
        {
            CHECK_EQUAL(expected_pinml_fast_1pin_result_data[site_no - 1][result_idx], resultData[site_no][result_idx]);
        }
    }
}


// Data to test 1 pin, 8 sites. This should use the new code which uses the
// Hardware swizzling algorithim if the number of sites * numPins <= 32;

const size_t pinml_fast_8_sites = 8;

//  expected data for 1 pin per site
uint32_t expected_pinml_fast_1pin8sites_result_data[pinml_fast_8_sites][pinml_fast_result_data_size] =
{
  // SITE1
  {
    //        PPPPPPPP
    //        00000000
    //        DDDDDDDD
    //        76543210              

    0x00000001,  //  00090001  [0]
    0x00000000,  //  00000000  [1]
    0x00000000,  //  00000000  [2]
    0x00000001,  //  00000001  [3]
    0x00000000,  //  00000000  [4]
    0x00000001,  //  00000001  [5]
    0x00000000,  //  00000000  [6]
    0x00000000,  //  00000000  [7]
    0x00000000,  //  00000000  [8]
    0x00000001,  //  00000001  [9]
    0x00000001,  //  00000001  [10]
    0x00000000,  //  00001000  [11]
    0x00000001,  //  00000001  [12]
    0x00000000,  //  00000000  [13]
    0x00000001,  //  00000001  [14]
    0x00000001,  //  00000001  [15]
  },
  // SITE2
  {
    0x00000001,  //  00090001  [0]
    0x00000000,  //  00000000  [1]
    0x00000000,  //  00000000  [2]
    0x00000001,  //  00000001  [3]
    0x00000000,  //  00000000  [4]
    0x00000001,  //  00000001  [5]
    0x00000000,  //  00000000  [6]
    0x00000000,  //  00000000  [7]
    0x00000000,  //  00000000  [8]
    0x00000001,  //  00000001  [9]
    0x00000001,  //  00000001  [10]
    0x00000000,  //  00001000  [11]
    0x00000001,  //  00000001  [12]
    0x00000000,  //  00000000  [13]
    0x00000001,  //  00000001  [14]
    0x00000001,  //  00000001  [15]
  },
  // SITE3
  {
    0x00000001,  //  00090001  [0]
    0x00000000,  //  00000000  [1]
    0x00000000,  //  00000000  [2]
    0x00000001,  //  00000001  [3]
    0x00000000,  //  00000000  [4]
    0x00000001,  //  00000001  [5]
    0x00000000,  //  00000000  [6]
    0x00000000,  //  00000000  [7]
    0x00000000,  //  00000000  [8]
    0x00000001,  //  00000001  [9]
    0x00000001,  //  00000001  [10]
    0x00000000,  //  00001000  [11]
    0x00000001,  //  00000001  [12]
    0x00000000,  //  00000000  [13]
    0x00000001,  //  00000001  [14]
    0x00000001,  //  00000001  [15]
  },
  // SITE4
  {
    0x00000001,  //  00090001  [0]
    0x00000000,  //  00000000  [1]
    0x00000000,  //  00000000  [2]
    0x00000001,  //  00000001  [3]
    0x00000000,  //  00000000  [4]
    0x00000001,  //  00000001  [5]
    0x00000000,  //  00000000  [6]
    0x00000000,  //  00000000  [7]
    0x00000000,  //  00000000  [8]
    0x00000001,  //  00000001  [9]
    0x00000001,  //  00000001  [10]
    0x00000000,  //  00001000  [11]
    0x00000001,  //  00000001  [12]
    0x00000000,  //  00000000  [13]
    0x00000001,  //  00000001  [14]
    0x00000001,  //  00000001  [15]
  },
  // SITE5
  {
    0x00000001,  //  00090001  [0]
    0x00000000,  //  00000000  [1]
    0x00000000,  //  00000000  [2]
    0x00000001,  //  00000001  [3]
    0x00000000,  //  00000000  [4]
    0x00000001,  //  00000001  [5]
    0x00000000,  //  00000000  [6]
    0x00000000,  //  00000000  [7]
    0x00000000,  //  00000000  [8]
    0x00000001,  //  00000001  [9]
    0x00000001,  //  00000001  [10]
    0x00000000,  //  00001000  [11]
    0x00000001,  //  00000001  [12]
    0x00000000,  //  00000000  [13]
    0x00000001,  //  00000001  [14]
    0x00000001,  //  00000001  [15]
  },
  // SITE6
  {
    0x00000001,  //  00090001  [0]
    0x00000000,  //  00000000  [1]
    0x00000000,  //  00000000  [2]
    0x00000001,  //  00000001  [3]
    0x00000000,  //  00000000  [4]
    0x00000001,  //  00000001  [5]
    0x00000000,  //  00000000  [6]
    0x00000000,  //  00000000  [7]
    0x00000000,  //  00000000  [8]
    0x00000001,  //  00000001  [9]
    0x00000001,  //  00000001  [10]
    0x00000000,  //  00001000  [11]
    0x00000001,  //  00000001  [12]
    0x00000000,  //  00000000  [13]
    0x00000001,  //  00000001  [14]
    0x00000001,  //  00000001  [15]
  },
  // SITE7
  {
    0x00000001,  //  00090001  [0]
    0x00000000,  //  00000000  [1]
    0x00000000,  //  00000000  [2]
    0x00000001,  //  00000001  [3]
    0x00000000,  //  00000000  [4]
    0x00000001,  //  00000001  [5]
    0x00000000,  //  00000000  [6]
    0x00000000,  //  00000000  [7]
    0x00000000,  //  00000000  [8]
    0x00000001,  //  00000001  [9]
    0x00000001,  //  00000001  [10]
    0x00000000,  //  00001000  [11]
    0x00000001,  //  00000001  [12]
    0x00000000,  //  00000000  [13]
    0x00000001,  //  00000001  [14]
    0x00000001,  //  00000001  [15]
  },
  // SITE8
  {
    0x00000001,  //  00090001  [0]
    0x00000000,  //  00000000  [1]
    0x00000000,  //  00000000  [2]
    0x00000001,  //  00000001  [3]
    0x00000000,  //  00000000  [4]
    0x00000001,  //  00000001  [5]
    0x00000000,  //  00000000  [6]
    0x00000000,  //  00000000  [7]
    0x00000000,  //  00000000  [8]
    0x00000001,  //  00000001  [9]
    0x00000001,  //  00000001  [10]
    0x00000000,  //  00001000  [11]
    0x00000001,  //  00000001  [12]
    0x00000000,  //  00000000  [13]
    0x00000001,  //  00000001  [14]
    0x00000001,  //  00000001  [15]
  }
};



uint32_t raw_32bit1Pin8sitesData[] = {
        0x40100431, 0x00040100, 0x00000000,  // 00   
        0x00000000, 0x00000000, 0x00000000,  // 01
        0x00000000, 0x00000000, 0x00000000,  // 02
        0x40100431, 0x00040100, 0x00000000,  // 03
        0x00000000, 0x00000000, 0x00000000,  // 04
        0x40100431, 0x00040100, 0x00000000,  // 05
        0x00000000, 0x00000000, 0x00000000,  // 06
        0x00000000, 0x00000000, 0x00000000,  // 07
        0x00000000, 0x00000000, 0x00000000,  // 08
        0x40100431, 0x00040100, 0x00000000,  // 09
        0x40100431, 0x00040100, 0x00000000,  // 10
        0x00000000, 0x00000000, 0x00000000,  // 11
        0x40100431, 0x00040100, 0x00000000,  // 12
        0x00000000, 0x00000000, 0x00000000,  // 13
        0x40100431, 0x00040100, 0x00000000,  // 14
        0x40100431, 0x00040100, 0x00000000,  // 15
};

TEST(CAPT_MGR_PINML_FAST_1Pin8Sites_TEST)
{
    std::cout << std::endl << "CAPT_MGR_PINML_FAST_1Pin8Sites_TEST" << std::endl;

    Loadboard* lb = (Loadboard *)TR_FindSymbol("lb_MP1_8Sites_1slot", EV_LOADBOARD);
    assert(lb != NULL);
    EV_CURTP->SetActiveLoadboard(( BaseSymbol* )lb );

    uint32_t raw_data_idx = 0;
    LoadCaptureData captureData1pin8sites(num_words);
    for (LoadCaptureData::iterator it = captureData1pin8sites.begin(); it != captureData1pin8sites.end(); ++it)
        {
            *it = raw_32bit1Pin8sitesData[raw_data_idx++];
        }
    
    captureData1pin8sites.Dump();

    const char* captureNameStr = "myCaptureFast3";
    const UTL::StringS captureName = captureNameStr;
    StringSVector captureNameList(1, captureNameStr);
    CaptMgr* const captureMgr = MP_DSPCAPT::GetInstance();

    const PinML pins("P0D0");
    captureMgr->AddCapture(captureName, pins, num_words);

    SegmentAccessMgr* segmentAccessMgr = SegmentAccessMgr::GetInstance();

    for (SegmentAccessMgr::iterator it = segmentAccessMgr->begin(); it != segmentAccessMgr->end(); ++it)
    {
        SegmentAccess* segmentAccess = it->second;
        segmentAccess->LoadData(captureData1pin8sites);
    }

    captureMgr->StartCapture(captureNameList);

    UnsignedM wordCount = 0;
    captureMgr->ReadCaptureWordCount(captureName, wordCount);
    LTXC::Cosmos::MicroSecDelay timeout = 0;
    BoolM isTimeOut;
    captureMgr->WaitForCapture(captureName, isTimeOut);


    UTL::UnsignedM1D resultData(num_words, 0);
    captureMgr->ReadCapture(captureName, resultData);
    MP_DSPCAPT::Dump(resultData, pinml_fast_size_per_vector);

    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
    {
        UTL::SITE site_no = *siteItr;
        CHECK_EQUAL(false, isTimeOut[site_no]);
        CHECK_EQUAL(num_words, wordCount[site_no]);

        for (size_t result_idx = 0; result_idx < resultData.GetSize(); result_idx++)
        {
            CHECK_EQUAL(expected_pinml_fast_1pin8sites_result_data[site_no - 1][result_idx], resultData[site_no][result_idx]);
        }
    }
}





// Data to test 3 pins, 10 sites. This should use the new code which uses the
// Hardware swizzling algorithim if the number of sites * numPins <= 32;

const size_t num_fast2_words = 16;
const size_t pinml_fast2_num_sites = 10;
const size_t pinml_fast2_size_per_vector = 1;
const size_t pinml_fast2_result_data_size = num_fast2_words * pinml_fast2_size_per_vector;


//  expected data for 3 pins per site
uint32_t expected_pinml_fast2_result_data[pinml_fast2_num_sites][pinml_fast2_result_data_size] =
{
  // SITE1
  {
    //               PPPPPPPP
    //               00000000
    //               DDDDDDDD
    //               76543210              

    0x00000001,  //  00090001  [0]
    0x00000002,  //  00000010  [1]
    0x00000004,  //  00000100  [2]
    0x00000002,  //  00000010  [3]
    0x00000001,  //  00000001  [4]
    0x00000002,  //  00000010  [5]
    0x00000003,  //  00000011  [6]
    0x00000004,  //  00000100  [7]
    0x00000005,  //  00000101  [8]
    0x00000006,  //  00000110  [9]
    0x00000007,  //  00010111  [10]
    0x00000006,  //  00000110  [11]
    0x00000005,  //  00000101  [12]
    0x00000004,  //  00000100  [13]
    0x00000003,  //  00000011  [14]
    0x00000002,  //  00000010  [15]
  },
  // SITE2
  {
    //               PPPPPPPP
    //               00000000
    //               DDDDDDDD
    //               76543210              
    0x00000001,  //  00090001  [0]
    0x00000002,  //  00000010  [1]
    0x00000004,  //  00000100  [2]
    0x00000002,  //  00000010  [3]
    0x00000001,  //  00000001  [4]
    0x00000002,  //  00000010  [5]
    0x00000003,  //  00000011  [6]
    0x00000004,  //  00000100  [7]
    0x00000005,  //  00000101  [8]
    0x00000006,  //  00000110  [9]
    0x00000007,  //  00010111  [10]
    0x00000006,  //  00000110  [11]
    0x00000005,  //  00000101  [12]
    0x00000004,  //  00000100  [13]
    0x00000003,  //  00000011  [14]
    0x00000002,  //  00000010  [15]

  },
  // SITE3
  {
    //               PPPPPPPP
    //               00000000
    //               DDDDDDDD
    //               76543210              

    0x00000001,  //  00090001  [0]
    0x00000002,  //  00000010  [1]
    0x00000004,  //  00000100  [2]
    0x00000002,  //  00000010  [3]
    0x00000001,  //  00000001  [4]
    0x00000002,  //  00000010  [5]
    0x00000003,  //  00000011  [6]
    0x00000004,  //  00000100  [7]
    0x00000005,  //  00000101  [8]
    0x00000006,  //  00000110  [9]
    0x00000007,  //  00010111  [10]
    0x00000006,  //  00000110  [11]
    0x00000005,  //  00000101  [12]
    0x00000004,  //  00000100  [13]
    0x00000003,  //  00000011  [14]
    0x00000002,  //  00000010  [15]
  },
  // SITE4
  {
    //               PPPPPPPP
    //               00000000
    //               DDDDDDDD
    //               76543210              

    0x00000001,  //  00090001  [0]
    0x00000002,  //  00000010  [1]
    0x00000004,  //  00000100  [2]
    0x00000002,  //  00000010  [3]
    0x00000001,  //  00000001  [4]
    0x00000002,  //  00000010  [5]
    0x00000003,  //  00000011  [6]
    0x00000004,  //  00000100  [7]
    0x00000005,  //  00000101  [8]
    0x00000006,  //  00000110  [9]
    0x00000007,  //  00010111  [10]
    0x00000006,  //  00000110  [11]
    0x00000005,  //  00000101  [12]
    0x00000004,  //  00000100  [13]
    0x00000003,  //  00000011  [14]
    0x00000002,  //  00000010  [15]
  },
  // SITE5
  {
    //               PPPPPPPP
    //               00000000
    //               DDDDDDDD
    //               76543210              

    0x00000001,  //  00090001  [0]
    0x00000002,  //  00000010  [1]
    0x00000004,  //  00000100  [2]
    0x00000002,  //  00000010  [3]
    0x00000001,  //  00000001  [4]
    0x00000002,  //  00000010  [5]
    0x00000003,  //  00000011  [6]
    0x00000004,  //  00000100  [7]
    0x00000005,  //  00000101  [8]
    0x00000006,  //  00000110  [9]
    0x00000007,  //  00010111  [10]
    0x00000006,  //  00000110  [11]
    0x00000005,  //  00000101  [12]
    0x00000004,  //  00000100  [13]
    0x00000003,  //  00000011  [14]
    0x00000002,  //  00000010  [15]
  },
  // SITE6
  {
    //               PPPPPPPP
    //               00000000
    //               DDDDDDDD
    //               76543210              

    0x00000001,  //  00090001  [0]
    0x00000002,  //  00000010  [1]
    0x00000004,  //  00000100  [2]
    0x00000002,  //  00000010  [3]
    0x00000001,  //  00000001  [4]
    0x00000002,  //  00000010  [5]
    0x00000003,  //  00000011  [6]
    0x00000004,  //  00000100  [7]
    0x00000005,  //  00000101  [8]
    0x00000006,  //  00000110  [9]
    0x00000007,  //  00010111  [10]
    0x00000006,  //  00000110  [11]
    0x00000005,  //  00000101  [12]
    0x00000004,  //  00000100  [13]
    0x00000003,  //  00000011  [14]
    0x00000002,  //  00000010  [15]
  },
  // SITE7
  {
    //               PPPPPPPP
    //               00000000
    //               DDDDDDDD
    //               76543210              

    0x00000001,  //  00090001  [0]
    0x00000002,  //  00000010  [1]
    0x00000004,  //  00000100  [2]
    0x00000002,  //  00000010  [3]
    0x00000001,  //  00000001  [4]
    0x00000002,  //  00000010  [5]
    0x00000003,  //  00000011  [6]
    0x00000004,  //  00000100  [7]
    0x00000005,  //  00000101  [8]
    0x00000006,  //  00000110  [9]
    0x00000007,  //  00010111  [10]
    0x00000006,  //  00000110  [11]
    0x00000005,  //  00000101  [12]
    0x00000004,  //  00000100  [13]
    0x00000003,  //  00000011  [14]
    0x00000002,  //  00000010  [15]
  },
  // SITE8
  {
    //               PPPPPPPP
    //               00000000
    //               DDDDDDDD
    //               76543210              

    0x00000001,  //  00090001  [0]
    0x00000002,  //  00000010  [1]
    0x00000004,  //  00000100  [2]
    0x00000002,  //  00000010  [3]
    0x00000001,  //  00000001  [4]
    0x00000002,  //  00000010  [5]
    0x00000003,  //  00000011  [6]
    0x00000004,  //  00000100  [7]
    0x00000005,  //  00000101  [8]
    0x00000006,  //  00000110  [9]
    0x00000007,  //  00010111  [10]
    0x00000006,  //  00000110  [11]
    0x00000005,  //  00000101  [12]
    0x00000004,  //  00000100  [13]
    0x00000003,  //  00000011  [14]
    0x00000002,  //  00000010  [15]
  },
  // SITE9
  {
    //               PPPPPPPP
    //               00000000
    //               DDDDDDDD
    //               76543210              

    0x00000001,  //  00090001  [0]
    0x00000002,  //  00000010  [1]
    0x00000004,  //  00000100  [2]
    0x00000002,  //  00000010  [3]
    0x00000001,  //  00000001  [4]
    0x00000002,  //  00000010  [5]
    0x00000003,  //  00000011  [6]
    0x00000004,  //  00000100  [7]
    0x00000005,  //  00000101  [8]
    0x00000006,  //  00000110  [9]
    0x00000007,  //  00010111  [10]
    0x00000006,  //  00000110  [11]
    0x00000005,  //  00000101  [12]
    0x00000004,  //  00000100  [13]
    0x00000003,  //  00000011  [14]
    0x00000002,  //  00000010  [15]
  },
  // SITE10
  {
    //               PPPPPPPP
    //               00000000
    //               DDDDDDDD
    //               76543210              

    0x00000001,  //  00090001  [0]
    0x00000002,  //  00000010  [1]
    0x00000004,  //  00000100  [2]
    0x00000002,  //  00000010  [3]
    0x00000001,  //  00000001  [4]
    0x00000002,  //  00000010  [5]
    0x00000003,  //  00000011  [6]
    0x00000004,  //  00000100  [7]
    0x00000005,  //  00000101  [8]
    0x00000006,  //  00000110  [9]
    0x00000007,  //  00010111  [10]
    0x00000006,  //  00000110  [11]
    0x00000005,  //  00000101  [12]
    0x00000004,  //  00000100  [13]
    0x00000003,  //  00000011  [14]
    0x00000002,  //  00000010  [15]
  },
};



uint32_t raw_32bitData2[] = {
        0x401004F1, 0x00040100, 0x00000000,  // 00   
        0x8023C802, 0x00080200, 0x00000000,  // 01
        0x0F401004, 0x00100401, 0x00000000,  // 02
        0x8023C802, 0x00080200, 0x00000000,  // 03
        0x401004F1, 0x00040100, 0x00000000,  // 04
        0x8023C802, 0x00080200, 0x00000000,  // 05
        0xC033CCF3, 0x000C0300, 0x00000000,  // 06
        0x0F401004, 0x00100401, 0x00000000,  // 07
        0x4F5014F5, 0x00140501, 0x00000000,  // 08
        0x8F63D806, 0x00180601, 0x00000000,  // 09
        0xCF73DCF7, 0x001C0701, 0x00000000,  // 10
        0x8F63D806, 0x00180601, 0x00000000,  // 11
        0x4F5014F5, 0x00140501, 0x00000000,  // 12
        0x0F401004, 0x00100401, 0x00000000,  // 13
        0xC033CCF3, 0x000C0300, 0x00000000,  // 14
        0x8023C802, 0x00080200, 0x00000000,  // 15
};

TEST(CAPT_MGR_PINML_FAST2_TEST)
{
    std::cout << std::endl << "CAPT_MGR_PINML_FAST2_TEST" << std::endl;

    Loadboard* lb = (Loadboard *)TR_FindSymbol("lb_MP1_10Sites_1slot", EV_LOADBOARD);
    assert(lb != NULL);
    EV_CURTP->SetActiveLoadboard(( BaseSymbol* )lb );

    uint32_t raw_data_idx = 0;
    LoadCaptureData captureData2(num_words);
    for (LoadCaptureData::iterator it = captureData2.begin(); it != captureData2.end(); ++it)
        {
            *it = raw_32bitData2[raw_data_idx++];
        }
    
    captureData2.Dump();

    const char* captureNameStr = "myCaptureFast2";
    const UTL::StringS captureName = captureNameStr;
    StringSVector captureNameList(1, captureNameStr);
    CaptMgr* const captureMgr = MP_DSPCAPT::GetInstance();

    const PinML pins("PG_Data3Pins");
    captureMgr->AddCapture(captureName, pins, num_words);

    SegmentAccessMgr* segmentAccessMgr = SegmentAccessMgr::GetInstance();

    for (SegmentAccessMgr::iterator it = segmentAccessMgr->begin(); it != segmentAccessMgr->end(); ++it)
    {
        SegmentAccess* segmentAccess = it->second;
        segmentAccess->LoadData(captureData2);
    }

    captureMgr->StartCapture(captureNameList);

    UnsignedM wordCount = 0;
    captureMgr->ReadCaptureWordCount(captureName, wordCount);
    LTXC::Cosmos::MicroSecDelay timeout = 0;
    BoolM isTimeOut;
    captureMgr->WaitForCapture(captureName, isTimeOut);


    UTL::UnsignedM1D resultData(num_words, 0);
    captureMgr->ReadCapture(captureName, resultData);
    MP_DSPCAPT::Dump(resultData, pinml_fast2_size_per_vector);

    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
    {
        UTL::SITE site_no = *siteItr;
        CHECK_EQUAL(false, isTimeOut[site_no]);
        CHECK_EQUAL(num_words, wordCount[site_no]);

        for (size_t result_idx = 0; result_idx < resultData.GetSize(); result_idx++)
        {
            CHECK_EQUAL(expected_pinml_fast2_result_data[site_no - 1][result_idx], resultData[site_no][result_idx]);
        }
    }
}


TEST(CLEAN_UP_TEST)
{
    std::cout << std::endl << "CLEAN_UP_TEST" << std::endl;
    SegmentAccessMgr* segmentAccessMgr = SegmentAccessMgr::GetInstance(SIMULATOR);
    segmentAccessMgr->Clear();
    CHECK_EQUAL(0, segmentAccessMgr->size());
}

bool PreSetup(void)
{
  SegmentAccessMgr* segmentAccessMgr = SegmentAccessMgr::GetInstance(SIMULATOR);
  return true;
}

bool PostSetup(void)
{
  { // load adapter board
    SharedMemory::lock shmLock; // get semaphore to access shared memory

    //UTL_GateModelDriverCalls(true);
    Loadboard* lb = (Loadboard *)TR_FindSymbol("lb_MP1_slot13_slot14_slot15_slot16", EV_LOADBOARD);
    if (lb != NULL)
        EV_CURTP->SetActiveLoadboard(( BaseSymbol* )lb );
  } // release semaphore

  return true;
}

LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP("MPDspCaptureTestSUT.uno", PreSetup, PostSetup);
