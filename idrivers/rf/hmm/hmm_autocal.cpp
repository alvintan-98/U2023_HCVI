#include "hmm_driver.h"
#include "hmm_props.h"
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/generic/InstrumentModule.h"
#include "instrument_generic/usb/USB_Device.h" // for external source control
#include "support_lib/rf/rf_generator.h" // for SGS100A_20G
#include "support_lib/rf/rf_lb_main.h"
#include "support_lib/rf_config/RSGenDetector.h"
#include "testerbus/manager/TesterBusIf.h" // for isSimMode
#include "rssgs.h" // for rssgs_MMEMoryChangeDirectory

using namespace UTL;
using namespace LTXC;
using namespace mmWave_HMM;

namespace {
    const int HMM_NUM_CAL_FREQS(3600);
    static double hmm_cal[9][HMM_NUM_CAL_FREQS][8];
    static double hmm_level_cal[24][HMM_NUM_CAL_FREQS][8];
    FloatM1D HMMAutoCalLoadBoardFrequencies;
    RFS::SGS100A_20G *myGen(0);

    bool isSim() {
        return LTXC::Core::TesterBusIf().isSimMode();
    }        
}

class LB_AUTOCAL_HMM_SOURCE : public RFS::LB_SOURCE
{
public:
    LB_AUTOCAL_HMM_SOURCE() {}
    
    // Detect and initializes the source. returns true upon success.
    // Print a message if true is passed.
    bool Open(bool msg = true);

    // Close the devices. Prints a message if true is passed.
    bool Close(bool msg = true);
      
    // Set the source frequency
    bool SetFrequency(double frequency);
    
    // Set the source power level
    bool SetPowerLevel(double powerLevel);
    
    // Togle the generator enable
    bool SetRFOn(bool on);

private:
    void _forceCompileErrorIfNotDefined() {}
    double externalFrequency;
};

class LB_AUTOCAL_HMM : public RFS::LB_MAIN
{
public:
    LB_AUTOCAL_HMM();
    RFS::LB_SOURCE &Source() { return _source; }

private:
    void _forceCompileErrorIfNotDefined() {}
    LB_AUTOCAL_HMM_SOURCE _source;
    void _close() {}
};

namespace {
    // Register HMM autocal through factory interface
    // LB_AUTOCAL_HMM will be instantiated through LoadboardFactory::create() (called in LB_MAIN::Open)    
    class HmmLbrdFactory : public RFS::LoadboardFactory<LB_AUTOCAL_HMM> {
        int priority() {
            return Core::USB_DevInfo::findDevices(0xaad, 0x88).empty() ? -1 : 1;
        }
        
    public :
        HmmLbrdFactory() : RFS::LoadboardFactory<LB_AUTOCAL_HMM>("LB_AUTO_HMM_X", "979-1629-10") {}
        ~HmmLbrdFactory() {}
    };
    
    HmmLbrdFactory HmmLoadboardFac;
}

LB_AUTOCAL_HMM::LB_AUTOCAL_HMM()
{
    if (HMM_DRIVER::IsDebugActive())
        HMM_DRIVER::GetDebugLog() << "LB_AUTOCAL_HMM::LB_AUTOCAL_HMM" << std::endl;
    Source().Open();
}

namespace {
    class ModId : public Core::InstrumentModule {
        Core::InstrumentId _id;
    public:
        ModId(const Core::InstrumentInfo &iInfo, const std::string &modName, const Core::InstrumentId &genId):
            InstrumentModule(iInfo, modName), _id(genId) {
            _state = IsAlive;
        }
        ~ModId() {}
        const Core::InstrumentId &getId() const { return _id; }
        ModId(const ModId&) = delete; // No copies;
        ModId &operator=(const ModId&) = delete; // No assignment.
    };

    int getHmmLbrdGenHandle(int serNum) {
        int handle(RFSystem::RSGenDetector::getHandle(serNum, false));
        if (handle > 0) {
            Core::InstrumentId genId, sguId;
            if (RFSystem::RSGenDetector::getConfigInfo(handle, genId, false) && 
                RFSystem::RSGenDetector::getExtensionInfo(handle, sguId, false)) {

                std::cout<<"LB_AUTOCAL_HMM:GenInfo= "<<genId
                         <<"\n  SGUInfo= "<<sguId
                         <<std::endl;

                Core::Resource lbrdRsrc("LoadBoard");
                if (lbrdRsrc.any()) {
                    const Core::InstrumentInfo &lbInfo(lbrdRsrc.getFirstResourceItem().getInstrument().getInstrInfo());
                    if (lbInfo.getId().partNum() == "979-1629") {
                        Core::Instrument &lbrd(lbInfo.getInstr());
                        if (lbrd.getModules().empty()) { // No modules recorded for this loadboard instance.
                            // Stuff loadboard object with idInfo.  
                            // This allows config dumpers to see the HMM loadboard generator verision and firmware state.
                            ModId *sgsMod(new ModId(lbInfo, "Gen", genId));
                            lbrd.registerModule(*sgsMod);
                            ModId *sguMod(new ModId(lbInfo, "SGU", sguId));
                            lbrd.registerModule(*sguMod);

                            // Stop valgrind leak detection.  This should not occur a great number of times.
                            //  A DCV run where the HMM loadboard is swapped would see this list grow for each iteration. 
                            //  This is such a rare occurance and the growth is small, this should be ok
                            static std::vector<Core::InstrumentModule*> *stopLeaks(new std::vector<Core::InstrumentModule*>);
                            stopLeaks->push_back(sgsMod);
                            stopLeaks->push_back(sguMod);

                            lbrd.displayConfig(Core::HWContext::getCurrentThreadHWContext(), std::cout);
                        }
                    }
                }
            }
            else {
                rssgs_close(handle); // Not a valid HMM generator, close handle.
                handle = -1;
            }
        }
        return handle;
    }
}

bool LB_AUTOCAL_HMM_SOURCE::Open(bool msg)
{
    if (HMM_DRIVER::IsDebugActive())
        HMM_DRIVER::GetDebugLog() << "LB_AUTOCAL_HMM_SOURCE::Open" << std::endl;

    if (myGen != 0) return true; // Already open, must close before re-open

    auto usbSnList(RFSystem::RSGenDetector::transientUsbList());
    if (usbSnList.empty()) {
        std::cout<<"RF HMM AUTOCAL: No USB generator detected."<<std::endl;
        return false;
    }

    int sgs_handle(0);
    int genSN(0);
    for(auto sn : usbSnList) 
        if ((sgs_handle = getHmmLbrdGenHandle(sn)) > 0) {
            genSN = sn;
            break;
        }
    if (sgs_handle <= 0) {
        std::cout<<"RF HMM AUTOCAL: UNABLE TO OPEN SGS Generator sn's:";
        for(auto sn : usbSnList) std::cout<<" "<<sn;
        std::cout<<std::endl;
        return false;
    }

    // The first time rssgs_init() is called on testers with the NI VISA libraries installed 
    // the error string "/usr/local/vxipnp/linux/lib/libnivirpc.so: undefined symbol: InitializePassport." is generated
    // even though rssgs_init() returns status == VI_SUCCESS.
    // If the error string is not cleared the, it propagates to the UDIAGS_ControlLayer::GetTask() where dlerror() is called
    // and generates the error in error tool on the first run of either DragonRF or HMM diagnostics.
    // The dlerror call below is needed to clear the error string.
    dlerror();
    myGen = new RFS::SGS100A_20G(sgs_handle, genSN);
    
    // change directory to /var/user
    rssgs_MMEMoryChangeDirectory(sgs_handle, (ViString)"/var/user");

    // read catalog
    ViChar catalog[5000];
    rssgs_MMEMoryCatalog(sgs_handle, NULL, 5000, catalog);

    // open info file for LB S/N
    char* info = strstr(catalog, "LB_INFO.txt");
    if (info) {
        int size = atoi(info+16);
        ViChar info_char[size+1];
        rssgs_MMEMoryBlockDataRead(sgs_handle, (char*)"LB_INFO.txt", size, info_char);
        int sizetemp(sizeof(info_char)/sizeof(*info_char));
        if(size >sizetemp) return false; //sizeof(info_char)/sizeof(*info_char)) return false;
        info_char[size] = '\0';
        std::stringstream info_ss;
        info_ss << info_char;
        std::ofstream info_file("LB_INFO.txt");
        if (info_file.is_open()) {
            info_file << info_ss.str().c_str();
            info_file.close();
        }
        std::string info_line;
        std::getline(info_ss, info_line);
        std::string lb_serial(info_line.c_str()+info_line.size()-8);

        // read calibration files
        for (int f = 0 ; f <= 8 ; f++) {
            // define file name
            std::stringstream file_name;
            if (f)
                file_name << "HMM_" << lb_serial << "_M" << f << ".s2p";
            else
                file_name << "HMM_" << lb_serial << "_G.s2p";
            
            // look for file
            char* pos = strstr(catalog, file_name.str().c_str());
            if (pos) {
                // read file
                int size = atoi(pos+file_name.str().size()+5);
                ViChar _VI_FAR data[size];
                rssgs_MMEMoryBlockDataRead(sgs_handle, (char*)(file_name.str().c_str()), size, data);
                data[size] = '\0';
                std::stringstream strStm(data);
                if (HMM_DRIVER::IsDebugActive())
                    HMM_DRIVER::GetDebugLog() << strStm.str().c_str() << std::endl;
                std::string line;
                std::getline(strStm, line);
                while (!strStm.eof()) {
                    if (line.c_str()[0] != '!' && line.c_str()[0] != '#') {
                        std::stringstream factors(line);
                        double freq;
                        factors >> freq;
                        int i = (int)round(freq/5e6)-1;
                        if (i >= 0 && i < HMM_NUM_CAL_FREQS) {
                            factors >> hmm_cal[f][i][0] >> hmm_cal[f][i][1] >> hmm_cal[f][i][2] >> hmm_cal[f][i][3] >> hmm_cal[f][i][4] >> hmm_cal[f][i][5] >> hmm_cal[f][i][6] >> hmm_cal[f][i][7];
                            if (f) {
                                for (short s = 0 ; s < 4 ; s++) {
                                    //hmm_cal[f][i][s*2] = pow(10.0,((10.0*log10(hmm_cal[f][i][s*2]*hmm_cal[f][i][s*2]+hmm_cal[f][i][s*2+1]*hmm_cal[f][i][s*2+1]+1e-21))+20.0*log10(hmm_cal[0][i][s*2]+1e-21))/20.0);
                                    hmm_cal[f][i][s*2] = pow(10.0,((10.0*log10(hmm_cal[f][i][s*2]*hmm_cal[f][i][s*2]+hmm_cal[f][i][s*2+1]*hmm_cal[f][i][s*2+1]+1e-21))+20.0*log10(1+1e-21))/20.0);
                                    hmm_cal[f][i][s*2+1] = 0.0;
                                }
                            }
                        }
                    }
                    std::getline(strStm, line);
                }
            }
            else {
                std::cout << "File " << file_name.str() << " not found." << std::endl;
                return false;
            }
        }
        // grab calfactors from level cal
        for (int f = 0 ; f <= 23 ; f++) {
            // define file name
            std::stringstream file_name;
            file_name << "Level" << f-10 << "_HMM_" << lb_serial << ".s2p";

            // look for file
            char* pos = strstr(catalog, file_name.str().c_str());
            if (pos) {
                // read file
                int size = atoi(pos+file_name.str().size()+5);
                ViChar _VI_FAR data[size];
                rssgs_MMEMoryBlockDataRead(sgs_handle, (char*)(file_name.str().c_str()), size, data);
                data[size] = '\0';
                std::stringstream strStm(data);
                if (HMM_DRIVER::IsDebugActive())
                    HMM_DRIVER::GetDebugLog() << strStm.str().c_str() << std::endl;
                std::string line;
                std::getline(strStm, line);
                while (!strStm.eof()) {
                    if (line.c_str()[0] != '!' && line.c_str()[0] != '#') {
                        std::stringstream factors(line);
                        double freq;
                        factors >> freq;
                        int i = (int)round(freq/5e6)-1;
                        if (i >= 0 && i < HMM_NUM_CAL_FREQS) {
                            factors >> hmm_level_cal[f][i][0] >> hmm_level_cal[f][i][1] >> hmm_level_cal[f][i][2] >> hmm_level_cal[f][i][3] >> hmm_level_cal[f][i][4] >> hmm_level_cal[f][i][5] >> hmm_level_cal[f][i][6] >> hmm_level_cal[f][i][7];
                            for (short s = 0 ; s < 4 ; s++) {
                                //hmm_level_cal[f][i][s*2] = pow(10.0,((10.0*log10(hmm_level_cal[f][i][s*2]*hmm_level_cal[f][i][s*2]+hmm_level_cal[f][i][s*2+1]*hmm_level_cal[f][i][s*2+1]+1e-21))+20.0*log10(hmm_level_cal[0][i][s*2]+1e-21))/20.0);
                                hmm_level_cal[f][i][s*2] = pow(10.0,((10.0*log10(hmm_level_cal[f][i][s*2]*hmm_level_cal[f][i][s*2]+hmm_level_cal[f][i][s*2+1]*hmm_level_cal[f][i][s*2+1]+1e-21))+20.0*log10(1+1e-21))/20.0);
                                hmm_level_cal[f][i][s*2+1] = 0.0;
                            }
                        }
                    }
                    std::getline(strStm, line);
                }
            }
            else {
                std::cout << "File " << file_name.str() << " not found." << std::endl;
                return false;
            }
        }
    }
    return true;
}

bool LB_AUTOCAL_HMM_SOURCE::Close(bool msg)
{
    if (HMM_DRIVER::IsDebugActive())
        HMM_DRIVER::GetDebugLog() << "LB_AUTOCAL_HMM_SOURCE::Close" << std::endl;

    if (!isSim()) {
        if (myGen) {
            delete myGen;
            myGen = 0;
        }
        else {
            if (msg) printf("HMM calibration loadboard not open\n");
            return false;
        }
    }
    return true;
}

bool LB_AUTOCAL_HMM_SOURCE::SetFrequency(double frequency)
{
    if (HMM_DRIVER::IsDebugActive())
        HMM_DRIVER::GetDebugLog() << "LB_AUTOCAL_HMM_SOURCE::SetFrequency" << std::endl;

    if (isSim())
        return true;

    // Validate frequency is within allowed limits for SGS100A_20G
    if (myGen) {
        if ((frequency < myGen->GetMinFrequency()) || (frequency > myGen->GetMaxFrequency())) {
            UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "SetAutocalLoadBoardExternalSource(): Frequency value out of range.", 0,
                            "Value", FloatS(frequency), "Min Freq", FloatS(myGen->GetMinFrequency()), "Max Freq", FloatS(myGen->GetMaxFrequency()), __FILE__, __LINE__);
            return false;
        }
    }
    else
        return false;

    // Need to set frequency and level together using SGS100A_20G, so here we just store frequency to use in SetPowerLevel
    // AUTOCAL_EXTERNAL_SOURCE_FREQ_POWER calls SetFrequency then SetPowerLevel
    externalFrequency = frequency; 
    return true;
}

bool LB_AUTOCAL_HMM_SOURCE::SetPowerLevel(double powerLevel)
{
    if (HMM_DRIVER::IsDebugActive())
        HMM_DRIVER::GetDebugLog() << "LB_AUTOCAL_HMM_SOURCE::SetPowerLevel" << std::endl;

    if (isSim())
        return true;

    double correction(0.0);

    // Validate level is within allowed limits for SGS100A_20G
    if (myGen) {
        int freq_index = (int)round(externalFrequency / 5e6) - 1;
        if (powerLevel < -10 || powerLevel > 13)
            correction = 0;
        else if (floor(externalFrequency / 5e6) < (externalFrequency / 5e6)) { // need to do frequency interpolation
            CComplex s1(hmm_level_cal[(int)floor(powerLevel)+10][freq_index][2], hmm_level_cal[(int)floor(powerLevel)+10][freq_index][3]);
            CComplex s2(hmm_level_cal[(int)floor(powerLevel)+10][freq_index+1][2], hmm_level_cal[(int)floor(powerLevel)+10][freq_index+1][3]);
            CComplex s3 = CComplex::InterpolatePolar(s1, s2, (freq_index+1)* 5e6, (freq_index+2)* 5e6, externalFrequency);
            
            correction = (s3.Re() == 0) ? 1 : 10 * MATH.Log(s3.Re()); // no level interpolation
            
            if (floor(powerLevel) < (powerLevel)) { // cannot do level interpolation, give warning before rounding
                //SPR 184850
                UTL_ReportWarning("SetPowerLevel(): powerLevel value is not integer, rounding down to closest integer");
                powerLevel = floor(powerLevel);
            }
        }
        else {
            CComplex s1(hmm_level_cal[(int)floor(powerLevel)+10][freq_index][2], hmm_level_cal[(int)floor(powerLevel)+10][freq_index][3]);
            
            correction = (s1.Re() == 0) ? 1 : 10 * MATH.Log(s1.Re()); // no interpolation
            
            if (floor(powerLevel) < (powerLevel)) { // cannot do level interpolation, give warning before rounding
                //SPR 184850
                UTL_ReportWarning("SetPowerLevel(): powerLevel value is not integer, rounding down to closest integer");
                powerLevel = floor(powerLevel);
            }
        }
        if ((powerLevel < myGen->GetMinLevel()) || (powerLevel > myGen->GetMaxLevel())) {
            UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "SetAutocalLoadBoardExternalSource(): Level value out of range.", 0,
                            "Value", FloatS(powerLevel), "Min Level", FloatS(myGen->GetMinLevel()), "Max Level", FloatS(myGen->GetMaxLevel()), __FILE__, __LINE__);
            return false;
        }
        if (HMM_DRIVER::IsDebugActive())
            HMM_DRIVER::GetDebugLog() << "  Calling SetFrequencyAndLevel(" << externalFrequency << ", " << powerLevel << ")" << std::endl;
        double correctedPowerLevel;
        if (powerLevel - correction < -10)
            correctedPowerLevel = -10;
        else if (powerLevel - correction > 13)
            correctedPowerLevel = 13;
        else
            correctedPowerLevel = powerLevel + correction;
        myGen->SetFrequencyAndLevel(externalFrequency, correctedPowerLevel);
    }
    else
        return false;

    return true;
}

bool LB_AUTOCAL_HMM_SOURCE::SetRFOn(bool on)
{
    if (HMM_DRIVER::IsDebugActive())
        HMM_DRIVER::GetDebugLog() << "LB_AUTOCAL_HMM_SOURCE::SetRFOn" << std::endl;
    if (!isSim()) {
        if (myGen)
            myGen->SendCommand(on ? RFS::OUTPUT_ON : RFS::OUTPUT_OFF);
        else {
            std::cout << "RF.SetAutocalLoadboardExternalSourceOn/Off: LB is not open." << std::endl;
            return false;
        }
    }
    return true;
}

bool UTL_HMM_PR_AUTOCAL_CONNECT::Validate( const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    return Validate(0, 0, value);
}

// validate (hardware type)
bool UTL_HMM_PR_AUTOCAL_CONNECT::Validate(int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
{
    if (HMM_DRIVER::IsDebugActive())
        HMM_DRIVER::GetDebugLog() << "UTL_HMM_PR_AUTOCAL_CONNECT::Validate" << std::endl;

    // get reference to struct
    const UTL_RF_AUTOCAL_STRUCT& st = (const UTL_RF_AUTOCAL_STRUCT&) value;

    if (isSim()) {
        return true;
    }

    if (!myGen) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Autocal Connect Verify:  Cal fixture is not open", NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return false;
    }

    if (st.ConnectMode != RF_AUTOCAL_EXTERNAL_SOURCE) { // HMM hard-wired to external source
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,"Invalid connect mode. Only External Source supported.", NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return false;
    }
    return true;
}

void UTL_HMM_PR_AUTOCAL_CONNECT::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    // Loadboard is hardwired, nothing to do here
}

void UTL_HMM_PR_AUTOCAL_FACTORS_READ::Read(const utl_IPinML& pins, FloatM2D& value)
{
    if (HMM_DRIVER::IsDebugActive())
        HMM_DRIVER::GetDebugLog() << "UTL_HMM_PR_AUTOCAL_FACTORS_READ::Read" << std::endl;

    if (myGen || isSim()) {
        utl_IPinMLIter i_pin;
        utl_IRFloatM1DIter i_frequency(HMMAutoCalLoadBoardFrequencies, i_pin);
        for(i_pin = pins.Begin() ; !i_pin.End() ; ++i_pin) {
            int channel = (*i_pin).GetBoardChannel();
            SITE site = (*i_pin).GetSite();
            int pin_index = (*i_pin).GetPinIndex();
            int freq_index = (int)round((*i_frequency) / 5e6) - 1;
            if (floor((*i_frequency) / 5e6) < ((*i_frequency) / 5e6)) {
                for (short i = 0 ; i < 4 ; i+=2) {
                    CComplex s1(hmm_cal[channel][freq_index][i], hmm_cal[channel][freq_index][i+1]);
                    CComplex s2(hmm_cal[channel][freq_index+1][i], hmm_cal[channel][freq_index+1][i+1]);
                    CComplex s3 = CComplex::InterpolatePolar(s1, s2, (freq_index+1)* 5e6, (freq_index+2)* 5e6, *i_frequency);
                    value[site][pin_index][i] = s3.Re();
                    value[site][pin_index][i+1] = s3.Im();
                }
            }
            else {
                for (short i = 0 ; i < 8 ; i++)
                    value[site][pin_index][i] = hmm_cal[channel][freq_index][i];
            }
        }
    }
    else {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "ReadAutoCalLoadBoardFactors():  Cal fixture is not open", NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
}

bool UTL_HMM_PR_AUTOCAL_FACTORS_READ_DATA::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    return Validate(0, 0, value);
}

// validate (hardware type)
bool UTL_HMM_PR_AUTOCAL_FACTORS_READ_DATA::Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
{
    // get reference to struct
    const UTL_RF_AUTOCAL_STRUCT& st = (const UTL_RF_AUTOCAL_STRUCT&) value;

    // check mode
    if (st.ConnectMode != RF_AUTOCAL_EXTERNAL_SOURCE) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid connection mode. Only External Source supported.", UTL_VOID, NO_SITES, "Mode", st.ConnectMode, __FILE__, __LINE__);
        return false;
    }

    // otherwise return valid
    return true;
}

void UTL_HMM_PR_AUTOCAL_FACTORS_READ_DATA::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    if (HMM_DRIVER::IsDebugActive())
        HMM_DRIVER::GetDebugLog() << "UTL_HMM_PR_AUTOCAL_FACTORS_READ_DATA::Write" << std::endl;

    // get reference to struct
    const UTL_RF_AUTOCAL_STRUCT& st =(const UTL_RF_AUTOCAL_STRUCT&) value;

    // save frequencies
    HMMAutoCalLoadBoardFrequencies = st.Frequency;
}
