/*************************************************************************\
* (c) Copyright 2014-2014, Xcerra Corporation                             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Xcerra.  Unless otherwise agreed to in       *
*   writing by Xcerra, you have no license to use or exploit this         *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Xcerra.                 *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "MP_WFCaptureSupport.h"
#include "config/phx_mp1/MP1Globals.h"
#include "dev/UTLDigitalSupport.h"
#include "support_lib/mp_digital/burst_support/MP_PatHwAccess.h"
#include "support_lib/mp_digital/waveform_compiler_support/MP_WFCompiler.h"
#include "support_lib/mp_digital/waveform_compiler_support/MP_ResourceAllocator.h"
#include "support_lib/port_support/PortRsrcIter.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "XDB/Phoenix/derived/registers/PHX_MP1.h"
#include <cmath>
#include <iomanip>

//#define MP1_WFC_DEBUG

using namespace std;
using namespace LTXC;
using namespace LTXC::MP;
using namespace LTXC::PHX_MP1::SEG1::PAT;

namespace {
  /* Notes:
     user inputs:
     - start/stop - in terms of highest data ratio rate of first MTD, already pre-converted to one domain at this code level
     - start - start cycles in terms of user vector cycle (not uinstruction grouping 8 user vectors)
      -> MPT capture by group of 8 vector data, thus need to adjust user cycles with real cycles
      -> New: no need to adjust, already adjusted by generic upper code since MPT must be data ratio 8
     - stop - not stop cycles but length to capture
      -> MPT capture by group of 8 vector data, thus need to adjust user cycles with real cycles
      -> New: no need to adjust, already adjusted by generic upper code since MPT must be data ratio 8
     - resolution - user stepping resolution (get from UTLWFCaptureGlobalParams)
      -> compute number of iteration/phases with period
     - voltageSteps, voltage steps to be used if row scope is selected, scope mode not supported by MPT yet

     Compare clock pins trigger is always 1/2 period offseted to Compare Data or Drive data/clock pins.
     This info may be useless here.
  */

  // 4GByte (2^32) DCM memory module but only half for data capture (2^31)
  // Data capture block = 8 bits vector data * 72 channels + 64 bits info (cycle count + address + type)
  //                    = 64 bits * 10 words (1 word = 64 bits)
  // Max number of full DCM blocks (64 bits addressing) = floor(2GByte / 10 words) = 214,748,364
  //unsigned int const DCM_MAX = 214748364;

  unsigned int const CAPTURE_START_ADDR(0); // no need to vary this since capture data are stored per iteration
  // Note: in fpga doc, step (LSB) is correct, range is always up to max - 1 LSB, ie. 0 to 80ns-LSB
  double const RX_T0_OFFSET_CM_VAL_LSB(80e-9 / 0x10000); // for RX_T0 offset common delay
  double const VREF_VAL_LSB(6.0 / 0x8000);
  unsigned int const WORD_PER_CYCLE(3); //5

  enum DCMArmMode {   // Register CGEN_INPUT_FILT_CSR
    DCM_ARM_DISABLED, // default
    DCM_ARM_ALWAYS,
    DCM_ARM_ON_VECTOR // see CGEN_ARM_ADR
  };

  enum DCMTrigMode {    // Register CGEN_INPUT_FILT_CSR
    DCM_TRIG_DISABLED,  // default
    DCM_TRIG_ALWAYS,    // ARM not required
    DCM_TRIG_IMMEDIATE, // trigger on ARM
    DCM_TRIG_DELAYED,   // trigger after ARM - see CGEN_TRIGGER_COUNT
    DCM_TRIG_FCC_TSTCB  // == CGEN_TRIGGER_COUNT (ARM not required)
  };
}

MP_WFCPContext::~MP_WFCPContext()
{
  paramPerSliceMap.clear();
  storeRxCm.clear();
  store.clear();
}


// save context for all (loaded?) sites because some context are stored per segment
void MP_WFCPContext::save(Core::HWContext &hwc)
{
  paramPerSliceMap.clear();
  storeRxCm.clear();
  store.clear();
  Core::Register &reg(hwc.getRegister());
  for (Core::SegmentRsrcIter segItr(hwc.getResource()); !segItr.atEnd(); ++segItr) {
    reg.setResource(*segItr);
    Core::ResourceId const &resId(segItr.getFirstResourceItem());
    // store register value in format ready for write at restore (with proper WE bits)
    store.push_back(new RegValByRsrc(resId, CGEN_ARM_ADR,
                                     reg.read(CGEN_ARM_ADR) & CGEN_ARM_ADR_ADR)); // capture arm address
    store.push_back(new RegValByRsrc(resId, CGEN_TRIG_CNT,
                                     reg.read(CGEN_TRIG_CNT) & CGEN_TRIG_CNT_VAL)); // capture start cycle
    store.push_back(new RegValByRsrc(resId, CGEN_DATA_LEN,
                                     reg.read(CGEN_DATA_LEN) & CGEN_DATA_LEN_VAL)); // capture cycle length
    store.push_back(new RegValByRsrc(resId, CGEN_INPUT_FILT_CSR,
                                     (reg.read(CGEN_INPUT_FILT_CSR) & (CGEN_INPUT_FILT_CSR_ARM_MD | CGEN_INPUT_FILT_CSR_TRIG_MD | CGEN_INPUT_FILT_CSR_DC_QUAL_MD | CGEN_INPUT_FILT_CSR_FC_QUAL_MD)) | CGEN_INPUT_FILT_CSR_ARM_TRIG_WE | CGEN_INPUT_FILT_CSR_QUAL_WE)); // capture modes
    store.push_back(new RegValByRsrc(resId, CSC_DATA_PTR,
                                     reg.read(CSC_DATA_PTR) & CSC_DATA_PTR_ADR)); // capture start address
    store.push_back(new RegValByRsrc(resId, DCM_MAP_P,
                                     (reg.read(DCM_MAP_P) & (DCM_MAP_P_WORDN | DCM_MAP_P_VEC_DATA_MD)) | DCM_MAP_P_WORDN_WE | DCM_MAP_P_VEC_DATA_MD_WE)); // load format

    unsigned int regVal(reg.read(RX_T0_OFFSET_CM) & RX_T0_OFFSET_CM_VAL); // CM RX_T0 offset delay
    storeRxCm.insert(RXByResIdMap::value_type(segItr.getIterId(), regVal));
    store.push_back(new RegValByRsrc(resId, RX_T0_OFFSET_CM, regVal));
    // perform last since setResource modifies hw resources
    for (PortRsrcIter portItr(*segItr); !portItr.atEnd(); ++portItr) {
      reg.setResource(*portItr);
      store.push_back(new RegValByRsrc(portItr.getFirstResourceItem(), RX_T0_OFFSET_PE,
                                       reg.read(RX_T0_OFFSET_PE) & RX_T0_OFFSET_PE_VAL)); // PE RX_T0 offset delay
    }
    for (Core::RsrcItemIter rsrcItr(*segItr); !rsrcItr.atEnd(); ++rsrcItr) {
      reg.setResource(*rsrcItr);
      store.push_back(new RegValByRsrc(rsrcItr.getFirstResourceItem(), CMP_TH_REF,
                                       reg.read(CMP_TH_REF) & CMP_TH_REF_VAL)); // Compare threshold voltage
    }
  }
}

void MP_WFCPContext::restore()
{
  paramPerSliceMap.clear();
  storeRxCm.clear();
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());
  for (RegValByRsrcList::const_iterator itr(store.begin()), iEnd(store.end()); itr != iEnd; ++itr) {
    RegValByRsrcList::value_type const &entry(*itr);
    reg.setResource(entry->resId);
    reg.write(entry->regAdr, entry->regVal);
  }
  store.clear();
}

unsigned int MP_WFCPContext::getRXT0CMvalue(int resId) const
{
  RXByResIdMap::const_iterator itr(storeRxCm.find(resId));
  return (itr == storeRxCm.end()) ? 0 : itr->second;
}

MP_WFCPManager::MP_WFCPManager():
  wfContext(0), simDataSetupCallback(NULL)
{
  wfContext = new MP_WFCPContext;
}

MP_WFCPManager::~MP_WFCPManager()
{
  removeContext();
}

MP_WFCPManager *MP_WFCPManager::getInstance()
{
    static MP_WFCPManager *instance = NULL;
    if (!instance)        
        instance = new MP_WFCPManager();
    return instance;
}

MP_WFCPContext *MP_WFCPManager::getContext()
{
  if (!wfContext)
    wfContext = new MP_WFCPContext();
  return wfContext;
}

void MP_WFCPManager::removeContext()
{
  if (wfContext)
    delete wfContext;
  wfContext = 0;
}

// return the user resolution supported by the hw (multiple of hw res lsb)
double ParamPerSlice::getResolution(double res) const
{
  return (res >= period) ? period : static_cast<signed int>(res / RX_T0_OFFSET_CM_VAL_LSB + 0.5) * RX_T0_OFFSET_CM_VAL_LSB;
}

// save hw period, resolution and numIterations and return the latter
unsigned int MP_WFCPManager::getNumIterations(UTLDigitalSlice const &slice, double resolution)
{
  if (!wfContext)
    COSMOS_THROW(Cosmos::RuntimeError, "Null MP1 waveform capture context", "MP1 waveform capture context must be saved first.");
  ParamPerSlice &params(wfContext->paramPerSliceMap[slice]);
  int activeDigitalId = UTLTestProgSupport::GetActiveDigitalID();
  MP::WFCompiler *wfc = WFCompilerManager::Instance() -> GetWFCompiler(activeDigitalId, false);
  params.period = wfc ? wfc->GetPeriodValue(slice) : 0.0;
  params.resolution = params.getResolution(resolution);
  params.nIterations = std::ceil(params.period / params.resolution);
#ifdef MP1_WFC_DEBUG
  std::cout << "MP_WFCPManager::getNumIterations slice=" << "(" << slice.GetDomainId() << "," << slice.GetDataRatio() 
            << ") res="<<params.resolution<<", period="<<params.period<<", hwres="<<params.resolution
            <<", numIterations="<<params.nIterations<< std::endl;
#endif
  return params.nIterations;
}

void MP_WFCPManager::setupCompareLevels(Core::HWContext &hwc, double voh)
{
  // voh pre-validated
  unsigned int regValVoh(static_cast<unsigned int>(static_cast<int>(voh / VREF_VAL_LSB + 0.5)) & CMP_TH_REF_VAL);
#ifdef MP1_WFC_DEBUG
  std::cout<<"setupCompareLevels rsrc="<<hwc.getResource()<<", voh="<<voh<<"=0x"<<std::hex<<regValVoh<<std::dec<<std::endl;
#endif
  Core::Register &reg(hwc.getRegister());
  for (Core::SegmentRsrcIter segItr(hwc.getResource()); !segItr.atEnd(); ++segItr)
    for (Core::RsrcItemIter rsrcItr(*segItr); !rsrcItr.atEnd(); ++rsrcItr) {
      reg.setResource(*rsrcItr);
      reg.write(CMP_TH_REF, regValVoh);
    }
}

void MP_WFCPManager::setSimDataCallbackFunction(SimDataSetupCallback callbackFunc)
{
    // callback that can be set in an EUT to setup some simulated data for the iteration
    simDataSetupCallback = callbackFunc;
}

void MP_WFCPManager::setupCompareLevelsByRatio(Core::HWContext &hwc, double ratio)
{
  // 0 <= ratio <= 1.0 pre-validated
#ifdef MP1_WFC_DEBUG
  std::cout<<"setupCompareLevelsByRatio(rsrc="<<hwc.getResource()<<", ratio="<<ratio<<")"<<std::endl;
#endif
  Core::Register &reg(hwc.getRegister());
  for (Core::SegmentRsrcIter segItr(hwc.getResource()); !segItr.atEnd(); ++segItr)
    for (Core::RsrcItemIter rsrcItr(*segItr); !rsrcItr.atEnd(); ++rsrcItr) {
      reg.setResource(*rsrcItr);
      unsigned int regValVih(reg.read(DRH_REF)), regValVil(reg.read(DRL_REF));
      double vohi(ratio * (regValVih - regValVil)); // Vix in 2's complement thus substraction ok; voh = vohi * VREF_VAL_LSB
      unsigned int regValVoh((regValVil + static_cast<unsigned int>(static_cast<int>(vohi + 0.5))) & CMP_TH_REF_VAL);
#ifdef MP1_WFC_DEBUG
      std::cout<<"  rsrc="<<(*rsrcItr)
               <<  " vih="<<(regValVih * VREF_VAL_LSB)<<"=0x"<<std::hex<<regValVih<<std::dec
               <<" - vil="<<(regValVil * VREF_VAL_LSB)<<"=0x"<<std::hex<<regValVil<<std::dec
               <<" * ratio + vil = voh="<<(regValVoh * VREF_VAL_LSB)<<"=0x"<<std::hex<<regValVoh<<std::dec<<std::endl;
#endif
      reg.write(CMP_TH_REF, regValVoh);
    }
}

// call at iteration = 0 to store startCycle/startLabelAddr and cycleLength and to setup HW
void MP_WFCPManager::setupCapture(int slice, Core::HWContext &hwc, int startAddr, int startCycle, int cycleLen, double offset)
{
  if (!wfContext)
    COSMOS_THROW(Cosmos::RuntimeError, "Null MP1 waveform capture context", "MP1 waveform capture context must be saved first.");

  // store startCycle/startLabelAddr and cycleLength
  // Note: upper code already sets proper cycle counts per slice, no need to adjust per mult 8
  ParamPerSlice &params(wfContext->paramPerSliceMap[slice]);
  if (startCycle >= 0) {
    params.cycleStart = startCycle;
    params.startAddr = -1;
  }
  else if (startAddr >= 0) {
    params.cycleStart = -1;
    params.startAddr = startAddr;
  }
  if (cycleLen >= 0)
    params.cycleLength = cycleLen; // cycles length per iteration
  params.duration = params.period * params.cycleLength;
  params.offset = offset;

  // setup HW for capture
  MP_PatCaptHwAccess pCapHWA;
  Core::Register &reg(hwc.getRegister());
  // prepare the HW for capture and set the initial values of the variables
  for (Core::SegmentRsrcIter segItr(hwc.getResource()); !segItr.atEnd(); ++segItr) {
    reg.setResource(*segItr);
    int resID(segItr.getIterId());
    //??? reg.write(CGEN_CSR, CGEN_CSR_HARD_RST); //pCapHWA.resetCaptStoreEngine(reg); ?????
    if (params.startAddr == -1) { // trigger on cycle count
      reg.write(CGEN_INPUT_FILT_CSR,
                CGEN_INPUT_FILT_CSR_QUAL_WE |
                (MP_CAPT_FC_OFF << CGEN_INPUT_FILT_CSR_FC_QUAL_MD_OFFSET) & CGEN_INPUT_FILT_CSR_FC_QUAL_MD |
                (MP_CAPT_DC_ON  << CGEN_INPUT_FILT_CSR_DC_QUAL_MD_OFFSET) & CGEN_INPUT_FILT_CSR_DC_QUAL_MD |
                CGEN_INPUT_FILT_CSR_ARM_TRIG_WE |
                (DCM_TRIG_FCC_TSTCB << CGEN_INPUT_FILT_CSR_TRIG_MD_OFFSET) & CGEN_INPUT_FILT_CSR_TRIG_MD);
      reg.write(CGEN_TRIG_CNT, params.cycleStart & CGEN_TRIG_CNT_VAL);
    }
    else { // trigger on start vector address
      reg.write(CGEN_INPUT_FILT_CSR,
                CGEN_INPUT_FILT_CSR_QUAL_WE |
                (MP_CAPT_FC_OFF << CGEN_INPUT_FILT_CSR_FC_QUAL_MD_OFFSET) & CGEN_INPUT_FILT_CSR_FC_QUAL_MD |
                (MP_CAPT_DC_ON  << CGEN_INPUT_FILT_CSR_DC_QUAL_MD_OFFSET) & CGEN_INPUT_FILT_CSR_DC_QUAL_MD |
                CGEN_INPUT_FILT_CSR_ARM_TRIG_WE |
                (DCM_TRIG_IMMEDIATE << CGEN_INPUT_FILT_CSR_TRIG_MD_OFFSET) & CGEN_INPUT_FILT_CSR_TRIG_MD |
                (DCM_ARM_ON_VECTOR  << CGEN_INPUT_FILT_CSR_ARM_MD_OFFSET ) & CGEN_INPUT_FILT_CSR_ARM_MD);
      reg.write(CGEN_ARM_ADR, params.startAddr & CGEN_ARM_ADR_ADR);
    }

    //reg.write(CLC_PTR, (CAPTURE_START_ADDR & CLC_PTR_ADR) | CLC_PTR_DATA_MD); // stops current fetch and resets the read pipe
    pCapHWA.setDataCaptMaxSampleCount(reg, params.cycleLength); // also checks cycleLength against hw max
    //reg.write(CGEN_DATA_LEN, params.cycleLength & CGEN_DATA_LEN_VAL);
    //~~ reg.write(RX_T0_OFFSET_CM, 0); // reset RX_T0 offset common delay value

    // 3 data words, with or without addr/cycle
    reg.write(DCM_MAP_P,
              ((2 << DCM_MAP_P_WORDN_OFFSET) & DCM_MAP_P_WORDN) | DCM_MAP_P_WORDN_WE |
              (((WORD_PER_CYCLE == 3) << DCM_MAP_P_VEC_DATA_MD_OFFSET) & DCM_MAP_P_VEC_DATA_MD) | DCM_MAP_P_VEC_DATA_MD_WE);

    // reset RX T0 offset port delay value
    for (PortRsrcIter portItr(*segItr); !portItr.atEnd(); ++portItr) {
      reg.setResource(*portItr);
      reg.write(RX_T0_OFFSET_PE, 0);
    }
  }
}

// prepare HW to capture
void MP_WFCPManager::setupNextIteration(int slice, Core::HWContext &hwc, int iteration)
{
  if (!wfContext)
    COSMOS_THROW(Cosmos::RuntimeError, "Null MP1 waveform capture context", "MP1 waveform capture context must be saved first.");

  double const resolution(wfContext->paramPerSliceMap.at(slice).resolution);
  Core::Register &reg(hwc.getRegister());
  // setup HW for next iteration
  for (Core::SegmentRsrcIter segItr(hwc.getResource()); !segItr.atEnd(); ++segItr) {
    reg.setResource(*segItr);

    // shift RX_TX0 after each iteration
    unsigned int phaseShift(static_cast<unsigned int>(static_cast<int>((iteration * resolution) / RX_T0_OFFSET_CM_VAL_LSB + 0.5)));
    unsigned int data((wfContext->getRXT0CMvalue(segItr.getIterId()) + phaseShift) & RX_T0_OFFSET_CM_VAL);
#ifdef MP1_WFC_DEBUG
    std::cout<<"iteration "<<iteration<<" phaseshift="<<(iteration * resolution)<<", reg=0x"<<std::hex<<data<<std::dec<<std::endl;
#endif
    reg.write(RX_T0_OFFSET_CM, data);
    reg.write(CSC_DATA_PTR, CAPTURE_START_ADDR & CSC_DATA_PTR_ADR); // reset Capture Start Address
  }
}

// Fix for a MP hardware issue
void MP_WFCPManager::correctUISlip()
{
  RsrcAllocManager::SetRxMarkerChangeFlag();
  // Call resource allocator to correct any potential UI slip
  RsrcAllocManager::CorrectUISlip();   
}

namespace {
  //TODO use logic?
  unsigned const num_mp_channels = 84;
  unsigned board_channel_to_mem_channel[num_mp_channels] = {
     0,  1,  2,  3,  4,  5,  6,  7,  8,  8,  9,  9, //  0 - 11
    10, 11, 12, 13, 14, 15, 16, 17, 18, 18, 19, 19, // 12 - 23
    20, 21, 22, 23, 24, 25, 26, 27, 28, 28, 29, 29, // 24 - 35
    30, 31, 32, 33, 34, 35, 36, 37, 38, 38, 39, 39, // 36 - 47
    40, 41, 42, 43, 44, 45, 46, 47, 48, 48, 49, 49, // 48 - 59
    50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 60, // 60 - 71
    61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 71  // 72 - 83
  };
}

// get and report the captured data to the buffer
void MP_WFCPManager::getWaveSchemeData_Actual(int slice, Core::HWContext &hwc, int iteration, PgidTimeStatesMap &pgidTimeStates)
{
  if (!wfContext)
    COSMOS_THROW(Cosmos::RuntimeError, "Null MP1 waveform capture context", "MP1 waveform capture context must be saved first.");

  ParamPerSlice const &params(wfContext->paramPerSliceMap.at(slice));
  MP_PatCaptHwAccess pCapHWA;
  unsigned int buf_size(WORD_PER_CYCLE * params.cycleLength);
  unsigned int raw_data[buf_size];
  Core::Register &reg(hwc.getRegister());
  // read capture memory
  for (Core::SegmentRsrcIter segItr(hwc.getResource()); !segItr.atEnd(); ++segItr) {
    unsigned int cycleLength(params.cycleLength);
    reg.setResource(*segItr);
    int resID(segItr.getIterId());
    memset(raw_data, 0, sizeof(raw_data));

    // setup simulated data for the capture iteration
    if (simDataSetupCallback != NULL)
      (*simDataSetupCallback)(slice, iteration);

    unsigned int cycleLengthActual(reg.read(CSC_DATA));
    if (cycleLengthActual % 8)
      cycleLengthActual += 8 - (cycleLengthActual % 8); // adjust to next 8 cycles
    if (cycleLengthActual < cycleLength) {
      cycleLength = cycleLengthActual;
      buf_size = WORD_PER_CYCLE * cycleLength;
    }

    // loop to recover from dma interrupt
    long long TryLimit = 3;
    for (int tryCount(TryLimit); tryCount > 0; ) {
        try {
            reg.setResource(*segItr);
            // getDataCaptureData does a dmaRead to get the data, if this is interrupted try again.
            pCapHWA.getDataCaptureData(reg, CAPTURE_START_ADDR, cycleLength, *raw_data, buf_size, true);   
            tryCount = 0; // Good dma, terminate try loop.
        }
        catch (LTXC::Cosmos::DmaInterrupt& err) {
            if (--tryCount <= 0) {
                err.prependDetail("DmaInterupt retried "+std::to_string(TryLimit)+" times", true);
                throw err;
            }
        }
        Cosmos::BaseException::clearException();
    }
    

    //pCapHWA.setDataCaptStartAddress(reg, CAPTURE_START_ADDR); // also checks startAdr against hw max
    reg.write(CSC_DATA_PTR, CAPTURE_START_ADDR & CSC_DATA_PTR_ADR); // reset Capture Start Address
#ifdef MP1_WFC_DEBUG
    if (1) {
      std::cout<<"raw_data["<<resID<<"]="<<std::hex<<raw_data<<std::dec<<", WORD_PER_CYCLE="<<WORD_PER_CYCLE<<", CSC_DATA="<<reg.read(CSC_DATA)<<", cycleLengthAct="<<cycleLengthActual<<", cycleLength="<<cycleLength<<", buf_size="<<buf_size<<", iter"<<iteration<<std::endl;
      for (int idx(0); idx < cycleLength; idx+=WORD_PER_CYCLE) {
        switch (WORD_PER_CYCLE) {
        case 3:
          std::cout<<"  data=0x"<<std::hex<<std::setw(8)<<raw_data[idx+2]<<std::setw(8)<<raw_data[idx+1]<<std::setw(8)<<raw_data[idx]<<std::dec<<std::endl;
          break;
        case 5:
          std::cout<<"  adr=0x"<<std::setw(8)<<std::hex<<raw_data[idx]<<std::dec<<" cycle"<<std::setw(3)<<raw_data[idx+1]
                   <<"  data=0x"<<std::hex<<std::setw(8)<<raw_data[idx+4]<<std::setw(8)<<raw_data[idx+3]<<std::setw(8)<<raw_data[idx+2]<<std::dec<<std::endl;
          break;
        default: break;
        }
      }
    }
#endif

    // extract and save data for userPins
    for (Core::RsrcItemIter rtr(*segItr); !rtr.atEnd(); ++rtr) {
      int nPgId(utl_PinSRec::Lookup(rtr.getResourceItem()).GetPgid());
      int nChannel(board_channel_to_mem_channel[rtr.getInstrRelativeId()]);
      int nWord(nChannel / 32 + (WORD_PER_CYCLE - 3)); // data word index
      int nMask(1 << (nChannel % 32)); // data bit mask in word
      double timestamp(iteration * params.resolution + params.offset); // resolution tick
      TimeStateList &timeStates(pgidTimeStates[nPgId]);
#ifdef MP1_WFC_DEBUG
      std::cout<<"timeStates[pgid="<<nPgId<<" rsrc="<<*rtr<<"] nMask=0x"<<std::hex<<nMask<<std::dec<<" (t,s)=";
#endif
      char stateLast(-1);
      for (int wdx(nWord); wdx < buf_size; wdx += WORD_PER_CYCLE, timestamp += params.period) {
        // see description of TrilevelReportWaveform() in UTLWFCaptureSupport.h for meaning of state
        char state((raw_data[wdx] & nMask) ? 1 : 2);
        if (state != stateLast) {
          timeStates.push_back(TimeStateList::value_type(timestamp, state));
#ifdef MP1_WFC_DEBUG
          std::cout<<"("<<std::setw(5)<<timestamp<<", "<<static_cast<short>(state)<<')';
#endif
          stateLast = state;
        }
      }
#ifdef MP1_WFC_DEBUG
      std::cout<<std::endl;
#endif
    }
  }
}

namespace LTXC {
  namespace MP {
    std::ostream &operator<<(std::ostream &out, ParamPerSlice const &self) {
      out << "{ numIterations=" << std::setw(4) << self.nIterations
          << ", cycleStart=" << std::setw(4) << self.cycleStart;
      if (self.startAddr < 0)
        out << " XOR startAddr=0x" << std::hex << self.startAddr << std::dec;
      else
        out << " XOR startAddr=" << self.startAddr;
      out << ", cycleLength=" << std::setw(4) << self.cycleLength
          << ", period=" << self.period
          << ", resolution=" << self.resolution
          << ", duration=" << self.duration << "}";
      return out;
    }
    std::ostream &operator<<(std::ostream &out, MP_WFCPManager const &self) {
      if (self.wfContext)
        for (ParamPerSliceMap::const_iterator itr(self.wfContext->paramPerSliceMap.begin()), iEnd(self.wfContext->paramPerSliceMap.end()); itr != iEnd; ++itr)
          out << "ParamPerSlice[sliceId=" << std::setw(2) << itr->first << "]=" << itr->second << std::endl;
      return out;
    }
  }
}
