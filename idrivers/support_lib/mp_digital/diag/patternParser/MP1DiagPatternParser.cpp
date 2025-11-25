/*************************************************************************\
* (c) Copyright 2013-2015, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

// MP1 Diagnostic Pattern parser

#include <iomanip>
#include <iterator>
// Yacc++
#include "yy_errst.h"
#include "yy_inpfi.h"
// Yacc++ derived
#include "MP1DiagPaterr.tbl"
#include "yy_ansi.h"
#include "yy_myref.h"
#include "yy_psrrd.h"

//#define MP1_DEBUG

using namespace LTXC;
using namespace LTXC::MP1DiagPatPsr;

namespace {
  enum { PatIOSUnknown = -1, PatIOSAuto = 0, PatIOSUser = 1 }; // use for patternIOSUsage
  int const SizePar40IofOffset(72 - 40);
  int const ChannelMax72(72), ChannelMax40(40);
  int const clockChannel[MAX_PORT_PER_BOARD_MP1] = { 9, 19, 29, 39, 49, 60, 71};

  int getPort(int channel) { // channel is the memory channel [0..71]
    for (int idx(0); idx < MAX_PORT_PER_BOARD_MP1; ++idx)
      if (channel <= clockChannel[idx])
        return idx;
    // error
    return -1;
  }
}

//                                         iof,off, msk
int const Segment::VecPageStartAddress[] = { 0,  0, 0x3FFFFFFF};
int const Segment::VecPageStartOffset [] = { 1,  0, 0x7F};
int const Segment::ScanVecStartAddress[] = { 0,  0, static_cast<int>(0xFFFFFFFF)};
int const Segment::ScanChainNum       [] = { 1,  0, 0x1F};
//int const Segment::ParJumpCacheOffset [] = { 1,  8, 0x3F};
int const Segment::ParAttrFC          [] = { 1, 16, 0x3};
int const Segment::ParAttrDC          [] = { 1, 18, 0x3};
int const Segment::ParAttrIF          [] = { 1, 20, 0x3};
int const Segment::ParAttrSR          [] = { 1, 22, 0x3};
int const Segment::Type               [] = { 1, 24, 0xFF};
int const Segment::VecPageStopAddress [] = { 2,  0, 0x3FFFFFFF};
int const Segment::VecPageStopOffset  [] = { 3,  0, 0x7F};
int const Segment::ScanSegmentLength  [] = { 2,  0, static_cast<int>(0xFFFFFFFF)};
int const Segment::ScanChainLength    [] = { 3,  0, 0xFFFFFF};
int const Segment::ParRepeat          [] = { 3,  8, 0xFFFF};
int const Segment::Last               [] = { 3, 24, 0xFF};
int const Vector::Datum               [] = { 0,  0, static_cast<int>(0xFFFFFFFF)};
int const Vector::Ios                 [] = {72,  8, 0xFF};
int const Vector::Operand             [] = {80,  0, 0xFFFFF};
int const Vector::OperandJmpOffset    [] = {80,  0, 0x7F};
int const Vector::OperandJmpIndex     [] = {80,  8, 0x1F};
int const Vector::FC                  [] = {80, 20, 0x3}; // FC/DC mutually exclusive
int const Vector::DC                  [] = {80, 22, 0x3};
int const Vector::Opcode              [] = {80, 24, 0x1F};
int const Vector::Condition           [] = {80, 29, 0x7};
int const IOSet::DriveEnable          [] = { 0,  0, 0x1};
int const IOSet::DriveAltEnable       [] = { 0,  1, 0x1};
int const IOSet::ChannelMask15_00     [] = { 0, 16, 0xFFFF};
int const IOSet::ChannelMask47_16     [] = { 1,-16, static_cast<int>(0xFFFFFFFF)};
int const IOSet::ChannelMask71_48     [] = { 2,-48, 0xFFFFFF};

MP1DiagPatternParser *MP1DiagPatternParser::current(0);
int MP1DiagPatternParser::LabelAddress::jmpCacheIndexCurrent(MP1DiagPatternParser::LabelAddress::JmpCacheIndexFirst - 1);
std::string const MP1DiagPatternParser::LabelAddress::KAPLabelName("_LTXC_KAP_");
std::string const MP1DiagPatternParser::LabelAddress::JMPLabelName("_LTXC_JMP_a0x");

Segment::Segment(int &attributesFlags) :
  attributesFlags(attributesFlags), refCount(0)
{
  memset(data, 0, sizeof(data)); // sizeof(data) is size of array
  // init repeat to 1
  data[ParRepeat[iof]] = 1 << ParRepeat[off];
}

Vector::Vector(int const size) :
  size(size), data(new int[size]()), numUserVectors(0),
  iof40((size == SizePar40) ? SizePar40IofOffset : 0), channelMax((size == SizePar40) ? ChannelMax40 : ChannelMax72),
  refCount(0)
{
#ifdef MP1_DEBUG
  std::cout << "  new vecpacket(" << size << ")\n";
  if (size == SizePar40)
    std::cout << "     : C         C         C         C" << std::endl;
  else
    std::cout << "     : C*         C*         C         C         C         C         C" << std::endl;
#endif
}

Vector::~Vector()
{
  delete [] data;
}

Vector::Vector(Vector const &rhs) :
  size(rhs.size), data(new int[rhs.size]), numUserVectors(rhs.numUserVectors),
  iof40(rhs.iof40), channelMax(rhs.channelMax),
  refCount(0)
{
  memcpy(data, rhs.data, sizeof(data) * size);
}

Vector &Vector::operator=(Vector const &rhs)
{
  if (this == &rhs)
    return *this;

  delete [] data;
  size = rhs.size;
  data = new int[size];
  memcpy(data, rhs.data, sizeof(*data));
  numUserVectors = rhs.numUserVectors;
  iof40 = rhs.iof40;
  channelMax = rhs.channelMax;
  return *this;
}

int const Vector::adjustIof(int iof) const
{
  return iof - iof40;
}

void Vector::parsePinDataPar(std::string const &datum, int iosetIdx0, int iosetIdx1, int iosetOffset)
{
//std::cout << datum << std::endl;
  int const channelMax_1(channelMax-1);
  int channel(0);
  char vecDatum0[channelMax+1], vecDatum1[channelMax+1];
  char *vecDatum(vecDatum0);

  memset(vecDatum0, '0', sizeof(vecDatum0));
  memset(vecDatum1, '0', sizeof(vecDatum1));
  vecDatum0[channelMax] = '\0';
  vecDatum1[channelMax] = '\0';
  int vecDatumSubChanBegin(-1);
  int vecDatumSubChanEnd(-1);

  MP1DiagPatternParser *mp1Parser(MP1DiagPatternParser::currentParser());
  Cosmos::BitMask const &patChannels(pat->channels);
  bool isSdrDdr((size == SizePar || size == SizePar40) && patChannels.any());

  char const *pc(datum.data());
  char const *pcEnd(pc + datum.size());
  for (; pc < pcEnd; ++pc) {
    while (isspace(*pc) && pc < pcEnd)
      ++pc;
    if (pc >= pcEnd)
      break;
    if (channelMax == ChannelMax40 && channel >= channelMax) // Par40: ignore rest
      break;

    if ((channel > channelMax_1 && vecDatumSubChanBegin == -1) ||
        (channel > channelMax   && vecDatumSubChanBegin != -1)) {
      std::ostringstream detail;
      detail << "Counted " << channel << " in pinData \"" << datum << "\" but " << channelMax << " is required";
      COSMOS_THROW(Cosmos::ValueSyntax, "Invalid number of aliases", detail.str());
    }

    bool isAlias(true);
    switch (*pc) {
    case '0': vecDatum[channelMax_1 - channel] = '0'; break;
    case '1': vecDatum[channelMax_1 - channel] = '1'; break;
    case 'L':
    case 'l': vecDatum[channelMax_1 - channel] = 'L'; break;
    case 'H':
    case 'h': vecDatum[channelMax_1 - channel] = 'H'; break;
    case 'X':
    case 'x':
    case '.': vecDatum[channelMax_1 - channel] = '.'; break;

    case '[':
      isAlias = false;
      --channel;
      if (vecDatum == vecDatum1) {
        std::ostringstream detail;
        detail << "at channel " << channel << ", alias multiplicity cannot begin between DDR channels in pinData \"" << datum << "\"";
        COSMOS_THROW(Cosmos::ValueSyntax, "Invalid multiplicity syntax in SDR/DDR mode", detail.str());
      }
      vecDatumSubChanBegin = channel;
//std::cout << "[" << vecDatumSubChanBegin << ": ";
      break;
    case ']': {
      isAlias = false;
      --channel;
      if (isSdrDdr && vecDatum == vecDatum1) {
        std::ostringstream detail;
        detail << "at channel " << channel << ", alias multiplicity cannot end between DDR channels in pinData \"" << datum << "\"";
        COSMOS_THROW(Cosmos::ValueSyntax, "Invalid multiplicity syntax in SDR/DDR mode", detail.str());
      }
      vecDatumSubChanEnd = channel;
//std::cout << " :" << vecDatumSubChanEnd << ']';
      int cnt(atoi(++pc));
      while (isspace(*pc) && pc < pcEnd)
        ++pc;
      while (isdigit(*pc) && pc < pcEnd)
        ++pc;
      --pc;
      if (!cnt) {
        std::ostringstream detail;
        detail << "cnt = " << cnt << " cannot be null in pinData \"" << datum << "\"";
        COSMOS_THROW(Cosmos::ValueSyntax, "Invalid count cnt in [...]cnt", detail.str());
      }

      int vecDatumSubChanDelta(vecDatumSubChanEnd - vecDatumSubChanBegin);
      for (int idx(cnt - 1); idx > 0 && channel < channelMax_1; --idx) {
        channel += vecDatumSubChanDelta;
        if (channelMax == ChannelMax40 && channel > channelMax_1) { // Par40: ignore rest
          vecDatumSubChanEnd -=  channel - channelMax_1;
          vecDatumSubChanDelta = vecDatumSubChanEnd - vecDatumSubChanBegin;
          channel = channelMax_1;
        }
//std::cout << idx << ":" << channel << ",";
        memcpy(vecDatum0 + channelMax_1 - channel, vecDatum0 + channelMax_1 - vecDatumSubChanEnd, vecDatumSubChanDelta);
        if (isSdrDdr)
          memcpy(vecDatum1 + channelMax_1 - channel, vecDatum1 + channelMax_1 - vecDatumSubChanEnd, vecDatumSubChanDelta);
      }
      vecDatumSubChanEnd = vecDatumSubChanBegin = -1;
////std::cout << std::setw(2) << channel << ':' << std::setw(2) << cnt << ' ';
//std::cout << std::setw(2) << cnt << ' ';
      break;
    }

    default:
      COSMOS_THROW(Cosmos::ValueSyntax, "Invalid vector data syntax", "Value = \"" + datum + "\". Valid syntaxes are [01lLhHxX][01lLhHxX]? or multiplicity with [xxx]cnt ");
      break;
    };

    if (isSdrDdr && isAlias) {
      if (vecDatum == vecDatum1) {
        vecDatum = vecDatum0;
        //std::cout << ":" << channel << "ba";
        ++channel;
      }
      else if (patChannels[channel]) {
        vecDatum1[channelMax_1 - channel] = vecDatum0[channelMax_1 - channel]; // SDR channel: duplicate alias
//std::cout << ":" << channel << "aa";
        ++channel;
      }
      else {
        vecDatum = vecDatum1; // DDR channel: process 2nd channel's alias
//std::cout << ":" << channel << "ab";
      }
    }
    else
      ++channel;
  }
  if (channel != channelMax) {
    std::ostringstream detail;
    detail << "Counted " << channel << " in pinData \"" << datum << "\" but " << channelMax << " is required";
    COSMOS_THROW(Cosmos::ValueSyntax, "Invalid number of aliases", detail.str());
  }

  int patternIOSUsage(mp1Parser->getPatternIOSUsage());
  if (iosetIdx0 < 0) {
    if (patternIOSUsage == PatIOSUnknown)
      mp1Parser->setPatternIOSUsage(PatIOSAuto);
    else if (patternIOSUsage == PatIOSUser)
      COSMOS_THROW(Cosmos::ValueSyntax, "Invalid Pattern Vectors and IOSet Index usage", "All Vectors must either each specify IOSet indexes associated with an IOSet block; or no IOSet indexes (using IOS auto-generated from all Patterns). Intermixed usage is invalid.");
  }
  else if (patternIOSUsage == PatIOSUnknown)
      mp1Parser->setPatternIOSUsage(PatIOSUser);

  for (int channel(0), datum(1 << (vecIdx % 32)); channel < channelMax; ++channel) {
    char const &vdatum0(vecDatum0[channelMax_1 - channel]);
    if (vdatum0 == '1' || vdatum0 == 'H')
      data[Datum[iof] + channel] |= datum;
  }

  if (mp1Parser->isStoreVecDatum())
    pat->vecDatums.push_back(vecDatum0);

  // fill autogen ios from pattern
  IOSet *ioset0(new IOSet());
  ioset0->fill(vecDatum0);
  int iosetIdx0Gen(mp1Parser->iosGenerated.insert(ioset0, -1, iosetOffset));
  if (iosetIdx0 < 0)
    iosetIdx0 = iosetIdx0Gen;

  data[adjustIof(Ios[iof]) + ((vecIdx % 32) >> 2)] |= (iosetIdx0 & Ios[msk]) << (Ios[off] * (vecIdx % 4));
#ifdef MP1_DEBUG
  std::cout << "       " << vecDatum0;
  //std::cout << "vec[" << std::setw(3) << (adjustIof(Ios[iof]) + ((vecIdx % 32) >> 2)) << "]=" << std::setw(3) << iosetIdx0 << "<<" << std::setw(3) << (Ios[off] * (vecIdx % 4));
  std::cout << "  ioset" << std::setw(3) << iosetIdx0<<std::endl;
#endif

  if (isSdrDdr) { // fill 2nd user vector
    for (int channel(0), datum(1 << (++vecIdx % 32)); channel < channelMax; ++channel) {
      char const &vdatum1(vecDatum1[channelMax_1 - channel]);
      if (vdatum1 == '1' || vdatum1 == 'H')
        data[Datum[iof] + channel] |= datum;
    }

    if (mp1Parser->isStoreVecDatum())
      pat->vecDatums.push_back(vecDatum1);

    // fill autogen ios from pattern
    IOSet *ioset1(new IOSet());
    ioset1->fill(vecDatum1);
    int iosetIdx1Gen(mp1Parser->iosGenerated.insert(ioset1, -1, iosetOffset));
    if (iosetIdx1 < 0)
      iosetIdx1 = iosetIdx1Gen;

    data[adjustIof(Ios[iof]) + ((vecIdx % 32) >> 2)] |= (iosetIdx1 & Ios[msk]) << (Ios[off] * (vecIdx % 4));
#ifdef MP1_DEBUG
    std::cout << "       " << vecDatum1;
    //std::cout << "vec[" << std::setw(3) << (adjustIof(Ios[iof]) + ((vecIdx % 32) >> 2)) << "]=" << std::setw(3) << iosetIdx0 << "<<" << std::setw(3) << (Ios[off] * (vecIdx % 4));
    std::cout << "  ioset" << std::setw(3) << iosetIdx1<<std::endl;
#endif
  }

  if (iosetOffset == IOS::KAPOffset && vecIdx > 0x800)
    COSMOS_THROW(Cosmos::OutOfBounds, "Invalid KAP Pattern size", "KAP Pattern size must contain at most 2048 user vectors (= 256 sequencer vector sets).");

  numUserVectors = vecIdx + 1;
}

Playlist::Playlist() :
  loadAddress(0), type(Playlist::TypePAR),
  tciPar(false), stopOnfailPar(false), stopOnCountPar(0), ignoreFailCountPar(0),
  attributesFlags(0), refCount(0)
{
  segments.clear();
}

void Playlist::getIArray(Cosmos::ArrayOfInt &array, int offset, int length) const
{
  int len(segments.size());
  if (offset < 0 || (len && offset >= len)) {
    std::ostringstream detail;
    detail << "offset=" << offset << ", must be within [0, " << len << "[";
    COSMOS_THROW(Cosmos::OutOfBounds, "Segment Packet offset out of bound", detail.str());
  }
  if (length < 0 || length > len) {
    std::ostringstream detail;
    detail << "length=" << length << ", must be within [0, " << len << "]";
    COSMOS_THROW(Cosmos::OutOfBounds, "Segment Number of packets out of bound", detail.str());
  }

  if (!length)
    length = len;
  array.resize(length * Segment::Size);

  for (int idx(offset), kdx(0); idx < length; ++idx) {
    Segment const *const seg(segments[idx]);
    for (int jdx(0); jdx < Segment::Size; ++jdx, ++kdx)
      array[kdx] = seg->data[jdx];
  }
}

Sequence::Sequence() :
  refCount(0)
{
}

Playlist const &Sequence::getPlaylist(std::string const &playlistName) const
{
  Playlist const *playlist(MP1DiagPatternParser::currentParser()->playlists.find(playlistName));
  if (!playlist)
    COSMOS_THROW(Cosmos::ValueSyntax, "MP1 Sequencer SegmentList not found.", "Cannot find SeqmentList " + playlistName + " referred in Sequence " + name);
  return *playlist;
}

Timing::Timing() :
  period(0.0), repDecRate(1), refCount(0)
{
  for (int idx(0); idx < MAX_PORT_PER_BOARD_MP1; ++idx)
    tx[idx] = atx[idx] = rx[idx] = -1.0;
}

Pattern::Pattern(int loadAddress, std::string const &name) :
  loadAddress(loadAddress), pageAddress(-1), pageOffset(-1), name(name), iosetOffset(0), refCount(0)
{
}

void Pattern::getIArray(Cosmos::ArrayOfInt &array, int offset, int length) const
{
  int len(vectors.size());
  if (offset < 0 || (len && offset >= len)) {
    std::ostringstream detail;
    detail << "offset=" << offset << ", must be within [0, " << len << "[";
    COSMOS_THROW(Cosmos::OutOfBounds, "Vector Packet offset out of bound", detail.str());
  }
  if (length < 0 || length > len) {
    std::ostringstream detail;
    detail << "length=" << length << ", must be within [0, " << len << "]";
    COSMOS_THROW(Cosmos::OutOfBounds, "Vector Number of packets out of bound", detail.str());
  }

  if (!length)
    length = len;
  len = 0;
  for (int idx(offset); idx < length; ++idx)
    len += vectors[idx]->size;
  array.resize(len);

  for (int idx(offset), kdx(0); idx < length; ++idx) {
    Vector const *const vec(vectors[idx]);
    for (int jdx(0); jdx < vec->size; ++jdx, ++kdx)
      array[kdx] = vec->data[jdx];
  }
}

IOSet::IOSet()
{
  memset(data, 0, sizeof(data));
}

void IOSet::fill(std::string const &vecDatum)
{
  enum {Unknown, Drive, Compare} direction(Unknown);
  for (int channel(0), len(vecDatum.size()); channel < len; ++channel) {
    int const port(getPort(channel));
    bool const isclockChannel(channel == clockChannel[port]);
    if (isclockChannel)
      direction = Unknown;
    switch (vecDatum[len - 1 - channel]) {
    case '0':
    case '1': {
      if (direction == Unknown)
        direction = Drive;
      else if (direction == Compare) {
        std::ostringstream detail;
        detail << "All Data of Port " << port << " must have the same direction, valued=" << vecDatum;
        COSMOS_THROW(Cosmos::ValueSyntax, "Invalid mixed vector data direction", detail.str());
      }

      // Drive: set channelMask to 1 (mask on), to prevent false fails due to
      // reflections.
      int const chanMaskIdx((channel < 16) ? IOSet::ChannelMask15_00[iof] :
                            (channel < 48) ? IOSet::ChannelMask47_16[iof] :
                                             IOSet::ChannelMask71_48[iof]);
      int offset((channel < 16) ? channel + IOSet::ChannelMask15_00[off] :
                       (channel < 48) ? channel + IOSet::ChannelMask47_16[off] : channel + IOSet::ChannelMask71_48[off]);
      data[chanMaskIdx] |= 1 << offset;
      // Set enable / alt-enable
      offset = ((isclockChannel) ? IOSet::DriveAltEnable[off] : IOSet::DriveEnable[off]);
      offset += IOSet::DrivePortOffset * port;
      data[IOSet::DriveEnable[iof]] |= 1 << offset;
      break;
    }
    case 'L':;
    case 'H':
      if (direction == Unknown)
        direction = Compare;
      else if (direction == Drive) {
        std::ostringstream detail;
        detail << "All Data of Port " << port << " must have the same direction, valuec=" << vecDatum;
        COSMOS_THROW(Cosmos::ValueSyntax, "Invalid mixed vector data direction", detail.str());
      }
      break;
    case '.': {
      if (direction == Unknown)
        direction = Compare;
      else if (direction == Drive) {
        std::ostringstream detail;
        detail << "All Data of Port " << port << " must have the same direction, valuem=" << vecDatum;
        COSMOS_THROW(Cosmos::ValueSyntax, "Invalid mixed vector data direction", detail.str());
      }

      int const chanMaskIdx((channel < 16) ? IOSet::ChannelMask15_00[iof] :
                            (channel < 48) ? IOSet::ChannelMask47_16[iof] :
                                             IOSet::ChannelMask71_48[iof]);
      int const offset((channel < 16) ? channel + IOSet::ChannelMask15_00[off] :
                       (channel < 48) ? channel + IOSet::ChannelMask47_16[off] : channel + IOSet::ChannelMask71_48[off]);
      data[chanMaskIdx] |= 1 << offset;
      break;
    }
    default:
      COSMOS_THROW(Cosmos::ValueSyntax, "Invalid flattened vector data syntax", std::string("Value = ") + vecDatum[channel] + ". Valid syntaxes are [01LH.][01LH.]?");
      break;
    };
    if (isclockChannel) // only one clock channel, reset after processing
      direction = Unknown;
  }
}

void IOSet::parseData(std::string const &datum)
{
  //std::cout << datum << std::endl;
  int bdx(0);
  char iosDatum[87];
  memset(iosDatum, '0', sizeof(iosDatum));
  iosDatum[86] = '\0';
  int datumSubBegin(-1);
  int datumSubEnd(-1);

  char const *pc(datum.data());
  char const *pcEnd(pc + datum.size());
  for (; pc < pcEnd; ++pc) {
    while (isspace(*pc) && pc < pcEnd)
      ++pc;
    if (pc >= pcEnd)
      break;

    // 72 masks bits + 7 Port * 2 enable bits = 86 bits total
    if ((bdx > 85 && datumSubBegin == -1) || (bdx > 86 && datumSubBegin != -1)) {
      std::ostringstream detail;
      detail << "Counted " << bdx << " in iosData \"" << datum << "\" but 86 is required";
      COSMOS_THROW(Cosmos::ValueSyntax, "Invalid number of aliases", detail.str());
    }

    switch (*pc) {
    case '0': ++bdx; break;
    case '1': iosDatum[bdx++] = '1'; break;

    case '[':
      datumSubBegin = bdx;
      //std::cout << "[" << datumSubBegin << ": ";
      break;
    case ']': {
      datumSubEnd = bdx;
      //std::cout << " :" << datumSubEnd << ']';
      int cnt(atoi(++pc));
      while (isspace(*pc) && pc < pcEnd)
        ++pc;
      while (isdigit(*pc) && pc < pcEnd)
        ++pc;
      --pc;
      if (!cnt) {
        std::ostringstream detail;
        detail << "cnt = " << cnt << " cannot be null in pinData \"" << datum << "\"";
        COSMOS_THROW(Cosmos::ValueSyntax, "Invalid count cnt in [...]cnt", detail.str());
      }

      int const datumSubDelta(datumSubEnd - datumSubBegin);
      for (int idx(cnt - 1); idx > 0; --idx) {
        //std::cout << idx << ":" << bdx << ",";
        memcpy(iosDatum + bdx, iosDatum + datumSubBegin, datumSubDelta);
        bdx += datumSubDelta;
      }
      datumSubEnd = datumSubBegin = -1;
      ////std::cout << std::setw(2) << bdx << ':' << std::setw(2) << cnt << ' ';
      //std::cout << std::setw(2) << cnt << ' ';
      break;
    }

    default:
      COSMOS_THROW(Cosmos::ValueSyntax, "Invalid vector data syntax", "Value = \"" + datum + "\". Valid syntaxes are [01][01]? or multiplicity with [xxx]cnt ");
      break;
    };
  }
#ifdef MP1_DEBUG
  std::cout << iosDatum;
#endif

  memset(data, 0, sizeof(data));
  for (int bdx(0); bdx < 86; ++bdx) {
    char const &idatum(iosDatum[bdx]);
    if (idatum == '1') {
      int idx(bdx);
      if (bdx >= IOSet::ChannelMask15_00[off] - 2)
        idx += 2;
      data[idx / 32] |= 1 << (idx % 32);
    }
  }
#ifdef MP1_DEBUG
  std::cout << " =" << *this << std::endl;
#endif
}

IOS::IOS(std::string const &name) :
  name(name),
  refCount(0)
{
  // no need to init iosets since control via indexes
  //memset(iosets, 0, sizeof(iosets) * Size); // sizeof(iosets) is size of pointer
  // warning: iosets[PipeAlignIndex] is not controlled by indexes thus must be managed separately
  // iosets[PipeAlignIndex] is constant and persistent thus should be created/allocated only once and deleted only when object goes out of scope
  iosets[PipeAlignIndex] = 0;
}

IOS::~IOS()
{
  clear();
  // SPR 155376:  the pipe align Ioset is a static object, and should not be
	// deleted.
}

void IOS::clear()
{
  for (Cosmos::BitMask::iterator itr(indexes.begin()); !itr.atEnd(); ++itr)
    delete iosets[*itr];
  for (Cosmos::BitMask::iterator itr(indexesKap.begin()); !itr.atEnd(); ++itr)
    delete iosets[*itr];
  indexes.clear();
  indexesKap.clear();
}

int IOS::insert(IOSet *const ioset, int index, int offset)
{
  if (!ioset)
    COSMOS_THROW(Cosmos::NULLPtrArg, "IOS::insert ioset null", "Null ioset");
  if (offset < 0 || offset >= Size) {
    std::ostringstream detail;
    detail << "offset=" << offset << ", must be within [0, " << Size << "[";
    COSMOS_THROW(Cosmos::OutOfBounds, "IOS::insert index offset out of bound", detail.str());
  }

  if (index == PipeAlignIndex) {
    // No error checking for the Pipe Align IOSet:  it's an internal use case,
    // and this IOSet should always be loaded.  This IOSet is reserved
    // exclusively for Pipe stage alignment (part of MP1SetPeriod).
    // iosets[PipeAlignIndex] is constant and persistent thus should be
    // created/allocated only once and not deleted.
    if (!iosets[index])
      iosets[index] = ioset;
    return index;
  }

  if (index >= KAPOffset)
    offset = KAPOffset;

  if (offset >= KAPOffset && index != -1 && (index < KAPOffset || index > Size)) {
    std::ostringstream detail;
    detail << "index=" << index << ", must be within [" << KAPOffset << ", " << Size << "[";
    COSMOS_THROW(Cosmos::OutOfBounds, "IOS::insert KAP index out of bound", detail.str());
  }
  if (offset < KAPOffset && (index < -1 || index > KAPOffset)) {
    std::ostringstream detail;
    detail << "index=" << index << ", must be within [0, " << KAPOffset << "[";
    COSMOS_THROW(Cosmos::OutOfBounds, "IOS::insert index out of bound", detail.str());
  }

  Cosmos::BitMask &idxs((offset >= KAPOffset) ? indexesKap : indexes);
  if (index == -1) { // search same ioset or insert in next avail index
    for (Cosmos::BitMask::iterator itr(idxs.begin()); index == -1 && !itr.atEnd(); ++itr) {
      IOSet const *ios(iosets[*itr]);
      if (!ios) {
        std::ostringstream detail;
        detail << "null iosets at index=" << (*itr) << " with bitmask " << idxs;
        COSMOS_THROW(Cosmos::RuntimeError, "IOS::insert mismatch bitmask vs iosets", detail.str());
      }
      if (*ios == *ioset)
        index = *itr;
    }
    if (index == -1) // not get next avail index
      index = (offset >= KAPOffset && idxs.empty()) ? offset : idxs.last() + 1;
    if (offset >= KAPOffset && (index < KAPOffset || index > Size)) {
      std::ostringstream detail;
      detail << "index=" << index << ", must be within [" << KAPOffset << ", " << Size << "[";
      COSMOS_THROW(Cosmos::OutOfBounds, "IOS::insert no more KAP index available", detail.str());
    }
    if (offset < KAPOffset && (index < 0 || index > KAPOffset)) {
      std::ostringstream detail;
      detail << "index=" << index << ", must be within [0, " << KAPOffset << "[";
      COSMOS_THROW(Cosmos::OutOfBounds, "IOS::insert no more index available", detail.str());
    }
  }

  if (idxs[index]) {
    IOSet *ios(iosets[index]);
    if (*ios != *ioset)
      std::cout << "Warning: IOS::insert overwriting IOSet at index " << index
                << ": old=" << *ios << ", new=" << *ioset << std::endl;
    delete ios;
  }
  else
    idxs += index;
  iosets[index] = ioset; // always replace even if same to avoid mem leak
  return index;
}


void IOS::getIArray(Cosmos::ArrayOfInt &array, int offset, int length) const
{
  if (offset < 0 || offset >= Size) {
    std::ostringstream detail;
    detail << "offset=" << offset << ", must be within [0, " << Size << "[";
    COSMOS_THROW(Cosmos::OutOfBounds, "IOS::getIArray IOSet Index offset out of bound", detail.str());
  }
  if (length < 0 || length > Size) {
    std::ostringstream detail;
    detail << "length=" << length << ", must be within [0, " << Size << "]";
    COSMOS_THROW(Cosmos::OutOfBounds, "IOS::getIArray Number of IOSet out of bound", detail.str());
  }

  // Set length = the greater of:
  //   - Pipe align IoSet index (if defined)
  //   - last KAP IoSet index
  //   - last regular IoSet index
  // in all cases, size = index + 1
  if (!length)
    length =  ((iosets[PipeAlignIndex] != 0) ? PipeAlignIndex : (indexesKap.empty()) ? indexes.last() : indexesKap.last() ) + 1;
  array.resize(length * IOSet::Size); // should have initialized all to 0

  if (offset < KAPOffset)
    for (Cosmos::BitMask::iterator itr(indexes.begin()); !itr.atEnd(); ++itr)
      if (*itr >= offset) {
        IOSet const *ioset(iosets[*itr]);
        for (int jdx(0), kdx(*itr * IOSet::Size); jdx < IOSet::Size; ++jdx, ++kdx)
          array[kdx] = ioset->data[jdx];
      }
  for (Cosmos::BitMask::iterator itr(indexesKap.begin()); !itr.atEnd(); ++itr) {
    IOSet const *ioset(iosets[*itr]);
    for (int jdx(0), kdx(*itr * IOSet::Size); jdx < IOSet::Size; ++jdx, ++kdx)
      array[kdx] = ioset->data[jdx];
  }
  IOSet const *iosetPipeAlign(iosets[PipeAlignIndex]);
  if (iosetPipeAlign != 0) {
    for (int jdx(0), kdx(+PipeAlignIndex * IOSet::Size); jdx < IOSet::Size; ++jdx, ++kdx)
      array[kdx] = iosetPipeAlign->data[jdx];
  }
}

MP1DiagPatternParser *MP1DiagPatternParser::currentParser()
{
  if (!current)
    COSMOS_THROW(Cosmos::NULLPtrArg, "current MP1DiagPatternParser not set", "Null current MP1DiagPatternParser");
  return current;
}

MP1DiagPatternParser::MP1DiagPatternParser() :
  iosCurrent(0), iosGenerated("IOS auto-generated from all Patterns"),
  patternIOSUsage(PatIOSUnknown), _isStoreVecDatum(false), _isParallel40(false)

{
  current = this;
  iosCurrent = &iosGenerated;
}

// Parse the diag pattern file
// Args:
//   filename - diag pattern file
//   clear    - true to clear any previous pattern data,
//              false to merge / accumulate
void MP1DiagPatternParser::parse(char const *filename, bool clear, bool isParallel40)
{
  if (!filename || *filename == '\0')
    COSMOS_THROW(Cosmos::AssertionFailure, "MP1 empty filename", "empty filename");

#ifdef MP1_DEBUG
  std::cout << "parse filename=\"" << filename << "\", isStorevecDatums=" << isStoreVecDatum() << std::endl;
#endif
  yy_err_stream_obj yerrObj(MP1DiagPaterr_tbl, MP1DiagPaterr_tbl_max_);
  //yy_err_dflt_obj yerrObj(MP1DiagPaterr_tbl, MP1DiagPaterr_tbl_max_);
  yy_inp_file_obj yfile(&yerrObj);
  if (!yfile.yy_inp_is_file(filename, 0)) {
    std::string detail("Fail opening file ");
    detail += filename;
    COSMOS_THROW(Cosmos::RuntimeError, "MP1 open file failure", detail);
  }

  yy_symtab_dflt_obj ysymtbl;
  yy_lex_dflt_obj ylex(&yfile, &ysymtbl); // create a lexer
  yy_psr_dflt_obj ypsr(&ylex); // create a parser

  // clear all internals for new file parse, unless the caller explicitly
	// requests "do not clear."  This allows multiple pattern files to be
	// overlaid into vector memory.
  if (clear) {
    labels.clear();
    indirectCounts.clear();
    sequences.clear();
    playlists.clear();
    timings.clear();
    patterns.clear();
    ioss.clear();
    iosCurrent = &iosGenerated;
    iosGenerated.clear();
    patternIOSUsage = PatIOSUnknown;
    LabelAddress::jmpCacheIndexCurrent = LabelAddress::JmpCacheIndexFirst - 1;
  }

  _isParallel40 = isParallel40;
  yy_psr(&ypsr); // lex and parse the input file

  // TODO:  This error check needs improvement.  It covers only the file just
  // parsed above.  When merging multiple pattern files, it is possible to
  // introduce IOS inconsistencies not detected here.
#if 0
  if ((getPatternIOSUsage() == PatIOSUser) && ioss.empty())
    COSMOS_THROW(Cosmos::ValueSyntax, "Invalid IOset and Vectors IOSet Index usage\n",
    "Valid usage are: either IOSet block and IOSet indexes on each of every Vectors are specified;\n"
    "or no IOSet block and no Vector IOSet index are specified.");
#endif

  //yy_err_exit(); // never call as we do not want to kill the process
  yfile.yy_inp_close(false);

  // validate
  // if any labeladdress address is -1, label not found in any pattern.
  for (LabelAddressMap::const_iterator ltr(labels.begin()), lEnd(labels.end()); ltr != lEnd; ++ltr) {
    LabelAddress const &labelAddress(ltr->second);
    if (labelAddress.address == -1)
      COSMOS_THROW(Cosmos::ValueSyntax, "Unknown Label ", "Label \""+ltr->first+"\" is not declared in any Pattern.");
// TODO how to check jmp is within the segment?
//    if (labelAddress.isJmp && labelAddress.svecLen != LabelAddress::JmpCacheIndexDef)
//      COSMOS_THROW(Cosmos::ValueSyntax, "Invalid JMP Label ", "JMP Label \""+ltr->first+"\" must be a vector packet address in Pattern.");
  }

  // TODO check no empty patterns?

  for (SequenceMap::const_iterator str(sequences.begin()), sEnd(sequences.end()); str != sEnd; ++str) {
    Sequence *const seq(str->second);

    // Main Parallel Segment order tables
    Playlist const &mainPlaylist(seq->getPlaylist(seq->mainPlaylistName));
    if (mainPlaylist.segments.empty())
      COSMOS_THROW(Cosmos::ValueSyntax, "Empty Main SegmentList ", "In Sequence \""+seq->name+"\", Main SegmentList \""+seq->mainPlaylistName+"\" cannot be empty.");

    Cosmos::BitMask channelsSdrMem;
    enum {DR_UNSET = -1, DR_DDR = 0, DR_MDR = 1}; // -1=unset, 0=ddr, 1=sdrddr
    int sdrDdrMode(DR_UNSET);
    int const packetSize((Playlist::TypePAR40 == mainPlaylist.type) ? Vector::SizePar40 :  Vector::SizePar);
    //std::cout<<"seq="<<seq->name<<", mainSeqL="<<seq->mainPlaylistName<<", psize="<<packetSize<<std::endl;
    for (SegmentList::const_iterator str(mainPlaylist.segments.begin()), sEnd(mainPlaylist.segments.end()); str != sEnd; ++str) {
      int startAddress((((*str)->data[Segment::VecPageStartAddress[iof]] >> Segment::VecPageStartAddress[off]) & Segment::VecPageStartAddress[msk]) +
                       ((((*str)->data[Segment::VecPageStartOffset[iof]] >> Segment::VecPageStartOffset[off]) & Segment::VecPageStartOffset[msk]) * (packetSize >> 2)));
      //std::cout<<std::hex<<" startAddress=0x"<<startAddress<<std::dec<<std::endl;
      PatternMap::const_iterator ptr(patterns.lower_bound(startAddress));
      if (ptr == patterns.end() && patterns.empty())
        COSMOS_THROW(Cosmos::ValueSyntax, "Invalid Main Sequencer Vector StartAddress", "In Sequence \""+seq->name+"\", Main SegmentList \""+seq->mainPlaylistName+"\", No Pattern.");
      if (ptr != patterns.begin() && ptr->first != startAddress)
        --ptr;
      while (ptr != patterns.begin() && (ptr->second->vectors.empty() || ptr->second->vectors.front()->size != packetSize)) {
        --ptr;
      }
      Pattern const *const pat(ptr->second);
      //std::cout<<" [0x"<<std::hex<<ptr->first<<std::dec<<"]="<<*pat;
      if (ptr == patterns.begin() && pat->vectors.front()->size != packetSize)
        COSMOS_THROW(Cosmos::ValueSyntax, "Invalid Main Sequencer Vector StartAddress", "In Sequence \""+seq->name+"\", Main SegmentList \""+seq->mainPlaylistName+"\", No Pattern of the same type.");
      
      //std::cout<<std::hex<<" loadAddress=0x"<<pat->loadAddress<<", endPat=0x"<<(pat->loadAddress+pat->vectors.size()*packetSize)<<std::dec<<", packets="<<pat->vectors.size()<<std::endl;
      if (startAddress > pat->loadAddress + pat->vectors.size() * packetSize) // start address not pointing within pattern
        COSMOS_THROW(Cosmos::ValueSyntax, "Invalid Main Sequencer Vector StartAddress", "In Sequence \""+seq->name+"\", Main SegmentList \""+seq->mainPlaylistName+"\", Vector Start Address not found in any Parallel Pattern of the same type.");

      if (sdrDdrMode == DR_UNSET)
        sdrDdrMode = pat->channels.any();
      else if (sdrDdrMode != pat->channels.any())
        COSMOS_THROW(Cosmos::ValueSyntax, "Invalid mixed data rate modes Patterns for Main Sequencer", "In Sequence \""+seq->name+"\", Main SegmentList \""+seq->mainPlaylistName+"\", Parallel Patterns must all be in the same data rate mode.");
      if (sdrDdrMode == DR_MDR)
        if (channelsSdrMem.empty())
          channelsSdrMem |= pat->channels;
        else if (channelsSdrMem != pat->channels)
          COSMOS_THROW(Cosmos::ValueSyntax, "Invalid SDR channels", "In Sequence \""+seq->name+"\", Main SegmentList \""+seq->mainPlaylistName+"\", using Pattern \""+pat->name+"\", all Patterns in burst must define the same DataRate1Channels.");

      // TODO check all patterns (++itr) till end address
    }

    // create all slots SDR pins
    if (sdrDdrMode == DR_MDR) {
      // convert mem channels to pin channels in slot
      int mdx(0), pdx(0);
      for (int idx(0); idx < 5; ++idx) {
        while ((mdx%10) < clockChannel[0]) {
          if (channelsSdrMem[mdx]) seq->channelsSdrPin += pdx;
          //std::cout << mdx << "->"<<pdx<<std::endl;
          ++mdx; ++pdx;
        }
        if (channelsSdrMem[--mdx]) seq->channelsSdrPin += pdx;
        //std::cout << mdx << "->"<<pdx<<std::endl;
        ++pdx;
        if (channelsSdrMem[++mdx]) seq->channelsSdrPin += pdx;
        //std::cout << mdx << "->"<<pdx<<std::endl;
        ++pdx;
        if (channelsSdrMem[  mdx]) seq->channelsSdrPin += pdx;
        //std::cout << mdx << "->"<<pdx<<std::endl;
        ++mdx; ++pdx;
        //std::cout << idx << ":channelsSdrPin="<<seq->channelsSdrPin<<std::endl;
      }
      for (int idx(5); idx < 7; ++idx) {
        for (int jdx(0); jdx < 11; ++jdx) {
          if (channelsSdrMem[mdx]) seq->channelsSdrPin += pdx;
          //std::cout << mdx << "->"<<pdx<<std::endl;
          ++mdx; ++pdx;
        }
        if (channelsSdrMem[--mdx]) seq->channelsSdrPin += pdx;
        //std::cout << mdx << "->"<<pdx<<std::endl;
        ++mdx; ++pdx;
        //std::cout << idx << ":channelsSdrPin="<<seq->channelsSdrPin<<std::endl;
      }
      // resource created later in loader (no hwcontext in parser)
#ifdef MP1_DEBUG
      std::cout << "channelsSdrMem="<<channelsSdrMem << ", channelsSdrPin="<<seq->channelsSdrPin<<std::endl;
#endif
    }

    // Scan Segment order tables
    if (!seq->scanPlaylistName.empty()) {
      if (seq->getPlaylist(seq->scanPlaylistName).segments.empty())
        COSMOS_THROW(Cosmos::ValueSyntax, "Empty Scan SegmentList ", "In Sequence \""+seq->name+"\", Scan SegmentList \""+seq->scanPlaylistName+"\" cannot be empty.");
    }
  }
}

int MP1DiagPatternParser::LabelAddress::insertJmpCacheIndex()
{
  if (jmpCacheIdx == JmpCacheIndexDef) {
    if (++jmpCacheIndexCurrent > JmpCacheIndexLast) {
      std::ostringstream detail;
      detail << "Too many JMP cache opcode used in Pattern blocks. Maximum allowed Jump caches is " << (JmpCacheIndexKAP - JmpCacheIndexFirst);
      COSMOS_THROW(Cosmos::OutOfBounds, "Number of Jump cache indexes out of bound", detail.str());
    }
    jmpCacheIdx = jmpCacheIndexCurrent;
  }
  return jmpCacheIdx;
}

void MP1DiagPatternParser::getIndirectCountIArray(Cosmos::ArrayOfInt &array) const
{
  array.setBuffer(const_cast<int *>(&indirectCounts.front()), indirectCounts.size(), false);
}

namespace {
  int address(-1); // for printout debug
}

namespace LTXC {
  namespace MP1DiagPatPsr {
    std::ostream &operator<<(std::ostream &out, Segment const &self) {
      out << std::hex;
      for (int idx(0); idx < self.Size; idx += 2, address += 2) {
        out << "  0x" << std::setw(8) << address << ": 0x" << std::setw(8) << self.data[idx + 1] << " 0x" << std::setw(8) << self.data[idx];
        if (idx + 2 >= self.Size)
          out << " ___";
        out << std::endl;
      }
      return out << std::dec;
    }

    std::ostream &operator<<(std::ostream &out, Vector const &self) {
      out << std::hex;
      for (int idx(0); idx < self.size; idx += 2, address += 2) {
        out << "  0x" << std::setw(8) << address << ": 0x" << std::setw(8) << self.data[idx + 1] << " 0x" << std::setw(8) << self.data[idx];
        if (idx + 2 >= self.size)
          out << " ___";
        else if ((Vector::SizePar == self.size || Vector::SizePar40 == self.size) && (idx + 2 == self.adjustIof(Vector::Ios[iof]) || idx + 2 == self.adjustIof(Vector::Operand[iof])))
          out << " _ _";
        out << std::endl;
      }
      return out << std::dec;
    }

    std::ostream &operator<<(std::ostream &out, Sequence const &self) {
      Playlist const &mainPlaylist(self.getPlaylist(self.mainPlaylistName));
      out << "Sequence \"" << self.name << "\", mainType="<< mainPlaylist.type << ", MainSegmentList=\"" << self.mainPlaylistName << "\", ScanSegmentList=\"" << self.scanPlaylistName << "\"";
      if (self.channelsSdrPin.any())
        out << ", channelsSdrPin=" << self.channelsSdrPin;
      out << "\n  MainSegments packets=" << mainPlaylist.segments.size()
          << ", loadAddress=0x" << std::hex << mainPlaylist.loadAddress << std::dec
          << ", tci=" << mainPlaylist.tciPar << ", stopOnfail=" << mainPlaylist.stopOnfailPar << ", stopOnCountPar=" << mainPlaylist.stopOnCountPar
          << ", ignoreFailCount=" << mainPlaylist.ignoreFailCountPar
          << ", attributesFlags=" << mainPlaylist.attributesFlags << std::endl;
      address = mainPlaylist.loadAddress;
      for (SegmentList::const_iterator str(mainPlaylist.segments.begin()), sEnd(mainPlaylist.segments.end()); str != sEnd; ++str)
        out << **str;
      if (!self.scanPlaylistName.empty()) {
        Playlist const &scanPlaylist(self.getPlaylist(self.scanPlaylistName));
        out << "  ScanSegments packets=" << scanPlaylist.segments.size()
            << ", loadAddress=0x" << std::hex << scanPlaylist.loadAddress << std::dec << std::endl;
        address = scanPlaylist.loadAddress;
        for (SegmentList::const_iterator str(scanPlaylist.segments.begin()), sEnd(scanPlaylist.segments.end()); str != sEnd; ++str)
          out << **str;
      }
      return out;
    }

    std::ostream &operator<<(std::ostream &out, Timing const &self) {
      out << " Timing \"" << self.name << "\""
          << ", period=" << self.period
          << ", repDecRate=" << self.repDecRate << std::endl;
      for (int idx(0); idx < MAX_PORT_PER_BOARD_MP1; ++idx)
        out << "  tx" << idx << "=" << setw(6) << self.tx[idx] << ", atx" << idx << "=" << setw(6) << self.atx[idx] << ", rx" << idx << "=" << setw(6) << self.rx[idx] << std::endl;
      return out;
    }

    std::ostream &operator<<(std::ostream &out, Pattern const &self) {
      out << " Pattern \"" << self.name << "\", packets=" << self.vectors.size();
      if (self.vectors.size())
        out << ", packetsize="<<self.vectors.front()->size;
      out << ", loadAddress=0x" << std::hex << self.loadAddress
          << " (a=0x" << self.pageAddress << std::dec << " o=" << self.pageOffset << ")";
      if (self.channels.any())
        out << ", channels=" << self.channels;
      out << ", vecDatums=" << self.vecDatums.size() << std::endl;
      address = self.loadAddress;
      for (VectorList::const_iterator str(self.vectors.begin()), sEnd(self.vectors.end()); str != sEnd; ++str)
        out << **str;
      return out;
    }

    std::ostream &operator<<(std::ostream &out, IOSet const &self) {
      return out << "0x" << std::hex << std::setfill('0')
                 << std::setw(6) << self.data[2]
                 << '_'<< std::setw(8) << self.data[1]
                 << '_'<< std::setw(8) << self.data[0] << std::setfill(' ') << std::dec;
    }

    bool operator==(IOSet const &lhs, IOSet const &rhs) {
      return !operator!=(lhs, rhs);
    }

    bool operator!=(IOSet const &lhs, IOSet const &rhs) {
      return memcmp(lhs.data, rhs.data, sizeof(lhs.data));
    }

    std::ostream &operator<<(std::ostream &out, IOS const &self) {
      out << " IOSet \"" << self.name << "\", usersets=" << self.indexes << ", kapsets=" << self.indexesKap << std::endl;
      for (Cosmos::BitMask::iterator itr(self.indexes.begin()); !itr.atEnd(); ++itr)
        out << "  " << std::setw(3) << *itr << ": " << *(self.iosets[*itr]) << std::endl;
      for (Cosmos::BitMask::iterator itr(self.indexesKap.begin()); !itr.atEnd(); ++itr)
        out << "  " << std::setw(3) << *itr << ": " << *(self.iosets[*itr]) << std::endl;
			// Print the single Pipe Align IO set.  It is not in the user or KAP
			// index set.
			if (self.iosets[IOS::PipeAlignIndex])
				out << "  " << std::setw(3) << IOS::PipeAlignIndex << ": " << *(self.iosets[IOS::PipeAlignIndex]) << std::endl;
      return out;
    }
  }

  std::ostream &operator<<(std::ostream &out, MP1DiagPatternParser::LabelAddress const &self) {
    return out << "LabelAddress (a=0x" << std::hex << std::setw(8) << self.address << std::dec
               << " o=" << std::setw(3) << self.offset
               << "), jmpIdx=" << std::setw(2) << self.jmpCacheIdx /*<< ", isJmp=" << self.isJmp*/;
  }

  std::ostream &operator<<(std::ostream &out, MP1DiagPatternParser const &self) {
    out << "MP1DiagPatternParser, isStoreVecDatums="
        << ((self._isStoreVecDatum) ? "true" : "false")
        << ", mode=" << ((self._isParallel40) ? "Paralle40" : "Paralle72")
        << "\n Label->Address\n";
    for (MP1DiagPatternParser::LabelAddressMap::const_iterator ltr(self.labels.begin()), lEnd(self.labels.end()); ltr != lEnd; ++ltr)
      out << "  [" << std::setw(25) << ltr->first << "]=" << ltr->second << std::endl;
    out << std::endl;

    for (MP1DiagPatPsr::SequenceMap::const_iterator str(self.sequences.begin()), sEnd(self.sequences.end()); str != sEnd; ++str)
      out << " [" << str->first << "]=" << *(str->second);

    for (MP1DiagPatPsr::PatternMap::const_iterator str(self.patterns.begin()), sEnd(self.patterns.end()); str != sEnd; ++str)
      out << *(str->second);

    for (MP1DiagPatPsr::TimingList::const_iterator str(self.timings.begin()), sEnd(self.timings.end()); str != sEnd; ++str)
      out << **str;

    for (MP1DiagPatPsr::IOSMap::const_iterator str(self.ioss.begin()), sEnd(self.ioss.end()); str != sEnd; ++str)
      out << " [" << str->first << "]=" << *(str->second);
    out << self.iosGenerated;
    out << " currentIOSet=\"" << self.iosCurrent->name << "\"" << std::endl;

    if (self.indirectCounts.size()) {
      out << " indirectCounts=" << std::endl;
      int idx(0);
      for (MP1DiagPatternParser::CountList::const_iterator itr(self.indirectCounts.begin()), iEnd(self.indirectCounts.end()); itr != iEnd; ++itr, ++idx)
        out << "  [" << idx << "]=" << *itr << std::endl;
    }
    return out;
  }
}
