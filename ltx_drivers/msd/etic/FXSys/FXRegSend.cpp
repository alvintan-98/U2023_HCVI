#include <UTLErrorHandlerSA.hxx>
#include "FXRegSend.h"
#include "EVm_WriteReg.h"
#include "EVm_ReadReg.h"
#include "EVm_Iterator.h"

#define OLD_DEBUG false

#define RS16BITMODE 0x8000
#define RS32BITMODE 0xC000

const unsigned int RegSendMemory::MemoryMask() const
{
    return FXWAVE_SEND;
}

const unsigned int RegSendMemory::MemoryDepth() const
{
    return REGSEND_SIZE;
}

RegSendMemory::RegSendMemory () : FxWaveformMemory ()

{
    InitMemory();
}


MSD_STATUS RegSendMemory::DefineParallel (
        const char * wavename, const EV_Pgid& pins, const unsigned int length )
{
        FxWaveform * wave = new FxWaveform;

        MSD_STATUS status = wave->Define (wavename, pins, FXWAVE_PARALLEL|FXWAVE_SEND, pins.NumPins(), length);

        if (status != MSD_OK)
        {
                delete wave;
                return status;
        }

        status = Define (wave);

        if (status != MSD_OK)
        {
                delete wave;
        return (status == MSD_REDEFINE_OK) ? MSD_OK : status;
        }

        return MSD_OK;
}

MSD_STATUS RegSendMemory::DefineSerial(const char * wavename, const EV_Pgid& pins, const unsigned int length, const unsigned short width, const boolean msb)
{
    FxWaveform * wave = new FxWaveform;

    MSD_STATUS status = wave->Define(wavename, pins, ((msb) ? FXWAVE_SERIAL_MSB : FXWAVE_SERIAL_LSB) | FXWAVE_SEND, width, length);

    if (status != MSD_OK) {
        delete wave;
        return status;
    }

    status = Define(wave);

    if (status != MSD_OK) {
        delete wave;
        return (status == MSD_REDEFINE_OK) ? MSD_OK : status;
    }

    return MSD_OK;
}

MSD_STATUS RegSendMemory::Clear(const char * wavename)
{
    FxWaveform * wave = Free(wavename);

    if (wave == NULL) {
        EV_String errorStr;
        errorStr.sprintf("Unknown waveform: \"%s\" (RegSendMemory::Clear).", wavename);
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, errorStr.getString(), NULL, __FILE__, __LINE__);
        return MSD_UNKNOWN_WAVEFORM;
    }

    // Clear the RunTime system for RegSend 32-bit DVM mode data.
    wave -> ClearRunTimeCache();

    delete wave;
    return MSD_OK;
}

MSD_STATUS RegSendMemory::Load(const char * wavename, const unsigned int offset, const unsigned int length, const ev_multi_int32 * data, const bool longword, const boolean emulate)
{
    if (!wavename || wavename == 0 || wavename[0] == '\0') {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid waveform name (RegSendMemory::Load).", NULL, __FILE__, __LINE__);
        return MSD_BAD_PARAM;
    }
    FxWaveform * wave = GetWaveform(wavename);
    if (!wave) {
        EV_String errorStr;
        errorStr.sprintf("Unknown waveform: \"%s\" (RegSendMemory::Load).", wavename);
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, errorStr.getString(), NULL, __FILE__, __LINE__);
        return MSD_UNKNOWN_WAVEFORM;
    }
    MSD_STATUS status;
    status = FxWaveformMemory::Load(wave, offset, length, data, longword, emulate);

    return status;
}

MSD_STATUS RegSendMemory::Enable(const char * wavename, const unsigned int offset, const unsigned int length, const unsigned short trigger)
{
    if (!wavename || wavename == 0 || wavename[0] == '\0') {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid waveform name (RegSendMemory::Enable).", NULL, __FILE__, __LINE__);
        return MSD_BAD_PARAM;
    }
    FxWaveform * wave = GetWaveform(wavename);
    if (!wave) {
        EV_String errorStr;
        errorStr.sprintf("Unknown waveform: \"%s\" (RegSendMemory::Enable).", wavename);
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, errorStr.getString(), NULL, __FILE__, __LINE__);
        return MSD_UNKNOWN_WAVEFORM;
    }

    MSD_STATUS status = MSD_OK;
    // Resolve the RegSendCap board cache if necessary (for instance Adapterboard change)
    if (wave -> GetMode() & FXWAVE_BDCACHE_DIRTY)
        status = wave -> ResolveBoardCache();

    // Update RunTime or check error condition of DVM 32-bit regsend/cap mode
    if ((status == MSD_OK) && (wave != NULL)) {
        if ((wave -> GetMode() & FXWAVE_32BIT_MODE) && // Check 1: RegSend is in 32-bit mode
                        (ev_RunTime.GetCurrentExecMode()) && // Check 2: Current execmode is DVM.
                        (msd_read_int(TSSMODE) & EVr_AC_BUSY_BIT)) { // Check 3: Pattern running.
            EV_String errorStr; // Display error : Error condition.
            // PAR UDIG - GetThreadName is gone, and this whole file should be deprecated anyway
            //errorStr.sprintf("Unable to setup RegSend \"%s\" for the current evX2 pattern burst \"%s\". The FX2 digital option, in 32 channel mode, has limited RegSend and Capture capability for evX2 pattern executions. Per group of 8 tester channels (i.e. 0-3, 512-515) only 4 channels support RegSend and Capture operations in evX2 mode. The pins specified for the given waveform violate this rule.",
            //                wave -> GetName(), ev_RunTime.GetThreadName());
            // Critical error, will not returnn from UTL_ReportError()
            UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errorStr.getString(), NULL, __FILE__, __LINE__);
            status = MSD_ERROR;
        }
        else { // Pattern Not Running : Update the run-time system BitMode data members. Error check will be done in Pattern Burst.
            wave -> UpdateRunTimeCache();
        }
    }

    if (status == MSD_OK) {
        status = FxWaveformMemory::Enable(wave, offset, length, trigger);
    }

    return status;
}

MSD_STATUS RegSendMemory::LoadDirect(const EV_Pgid& board, const unsigned int address, const unsigned int size, const unsigned short * data)
{
    msd_write_int(REGADDR, board, (int) address);
    for (int i = 0; i < size; i++) {
        msd_write_int(REGDATA, board, (int) (data[i]));
    }

    // Debug purpose
    if (OLD_DEBUG) {
        fprintf(stdout, "board = %d, addr = %d, size = %d\n", board.GetTCNum(), (int) address, (int) size);
        for (int j = 0; j < size; j++)
            fprintf(stdout, "addr = %4d, data = %x\n", (int) address + j, data[j]);
        fprintf(stdout, "\n");
    }

    return MSD_OK;
}

MSD_STATUS RegSendMemory::ReadDirect(const EV_Pgid& board, const unsigned int address, const unsigned int size, int32 * data)
{
    ev_SiteInfo sites(MSDGetSiteInfo(MSD_ACTIVE_SITES));
    ev_SiteIterator sIter(sites);
    int site = sIter.Start();

    msd_write_int(REGADDR, board, (int) address);

    msd_read_block(REGDATA, board.GetTCNum(site), size, data);

    return MSD_OK;
}

MSD_STATUS SetUpFX2RegDatSel(FxWaveform *wave, const EV_Pgid &board, const unsigned int chan1, unsigned short mode);

MSD_STATUS RegSendMemory::Arm(FxWaveform *wave, const EV_Pgid& board, const EV_Pgid& pins, const unsigned int chan1, const unsigned int chan2, const unsigned int address, const unsigned int size, const unsigned short width, unsigned short mode,
                const unsigned short in_trigger)
{
    if (OLD_DEBUG) {
        fprintf(stdout, "board pgid = %d\n", board.GetGroupIndex());
        fprintf(stdout, "pins  pgid = %d\n", pins.GetGroupIndex());
        fprintf(stdout, "chan1      = %x\n", chan1);
        fprintf(stdout, "chan2      = %x\n", chan2);
        fprintf(stdout, "address    = %lu\n", address);
        fprintf(stdout, "size       = %lu\n", size);
        fprintf(stdout, "width      = %d\n", width);
        fprintf(stdout, "mode       = %x\n", mode);
        fprintf(stdout, "trigger    = %x\n", in_trigger);
        fprintf(stdout, "\n");
    }

    unsigned short trigger = in_trigger;
    if (mode & FXWAVE_HW_FIX_SWONSZ) { // If switch on size is supported by HW fix
        msd_write_int(REGCNL, board, 0x90000); // BIT19 = write-protect, BIT18-BIT16 used to enable hw fix.(1 = Rev75 enable, default = 0)
        if (in_trigger == FXWAVE_CPU_START_SIZE) trigger = FXWAVE_CPU_START;
    }

    bool IsFx2 = (EV_CURTP -> HasPinAttr(board, evAttr_PECHD) || EV_CURTP -> HasPinAttr(board, evAttr_PECHS));
    unsigned int chanMaskL = 0; // Lower 512

    // Spr112226 : switch on size requires REGMEMRST for clean operation.
    if (trigger == FXWAVE_CPU_START_SIZE) // switch on size
    msd_write_int(REGMEMRST, board, 0x3);

    if (IsFx2 == true) { // FX2/FXHS card
        MSD_STATUS status = SetUpFX2RegDatSel(wave, board, chan1, mode);
        if (status != MSD_OK) {
            return status;
        }
    }
    else { // FX1 card
        // Resolve REGSERSEL.
        for (int i = 0; i < 16; i++) {
            if (chan1 & (1 << i)) {
                if (mode & FXWAVE_PARALLEL)
                    chanMaskL |= (0x3 << (i * 2));
                else if (mode & FXWAVE_SERIAL) chanMaskL |= (0x1 << (i * 2));
            }
        }
        // Program REGSERSEL register.
        msd_write_int(REGSERSEL, board, (int) chanMaskL);
    }

    int control = 0;
    if (mode & FXWAVE_PARALLEL) {
        control = 0x200;
    }
    else if (mode & FXWAVE_SERIAL) {
        control = 0x3A0;

        if (mode & FXWAVE_SERIAL_LSB) control |= 0x010;
    }
    msd_write_int(REGCNL, board, control);
    msd_write_int(REGDATSIZ, board, (int) (width - 1));

    msd_write_int(REGNEXTADD, board, (int) address); // Set start address
    msd_write_int(REGNEXTVEC, board, (int) (size - 1)); // Set array size

    // If REGSERSEL, REGCNL and REGDATSIZ registers are written while the digital
    // system is running, REGMEMRST register has to be written with 0xC as last.
    if (trigger == FXWAVE_CPU_START_SIZE) { // switch on size
        msd_write_int(REGTRGCNL, board, FXWAVE_CPU_START_END); // Trigger mode
        msd_write_int(REGMEMRST, board, FXWAVE_CPU_START_SIZE);
    }
    else
        // switch on start, next, end
        msd_write_int(REGTRGCNL, board, (int) trigger); // Trigger mode

    return MSD_OK;
}

MSD_STATUS SetUpFX2RegDatSel(FxWaveform *wave, const EV_Pgid &board, const unsigned int chan1, unsigned short mode)
{
    bool Is32BitMode = mode & FXWAVE_32BIT_MODE;
    bool PatGen_32ch_mode = EV_CURTP -> HasPinAttr(board, evAttr_MD32CH);
    unsigned int ExRegDatSel[] = { 0xc0c0c0c0, 0xc0c0c0c0, 0xc0c0c0c0, 0xc0c0c0c0, 0xc0c0c0c0, 0xc0c0c0c0, 0xc0c0c0c0, 0xc0c0c0c0 };
    unsigned int PmdpEs[] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

    unsigned int chanMaskL = 0; // Lower 512
    unsigned int chanMaskU = 0; // Upper 512

    unsigned int chans1 = 0, chans2 = 0; // for serial waveform only

    if (mode & FXWAVE_PARALLEL) {
        int idx = 0;
        // Resolve the REGDATSEL0-7/REGSERSEL/PMDP values.
        for (int i = 0; i < 16; i++) {
            if (Is32BitMode == false) { // 16-bit mode
                if (PatGen_32ch_mode == true) { // patgen is in 32-channel mode
                    if (chan1 & (1 << i)) {
                        ExRegDatSel[i / 4] &= ~(0x40 << ((idx % 4) * 8)); // Remove the mask bit
                        ExRegDatSel[i / 4] = (ExRegDatSel[i / 4] | ((0x80 + i) << (8 * (idx % 4))));
                        chanMaskL |= (0x3 << (((i / 4 * 4) + (idx % 4)) * 2));
                        PmdpEs[i] = 0x4000 | ((idx % 4) << 11);
                        idx++;
                    }
                    if (chan1 & (1 << (i + 16))) {
                        ExRegDatSel[i / 4] &= ~(0x40 << ((idx % 4) * 8)); // Remove the mask bit
                        ExRegDatSel[i / 4] = (ExRegDatSel[i / 4] | ((0x80 + (i + 16)) << (8 * (idx % 4))));
                        chanMaskL |= (0x3 << (((i / 4 * 4) + (idx % 4)) * 2));
                        PmdpEs[i + 16] = 0x4000 | ((idx % 4) << 11);
                        idx++;
                    }
                }
                else { // patgen is in 16-channel mode. upper channel not used. PMDP.ES field not required to be programmed.
                    if (chan1 & (1 << i)) {
                        ExRegDatSel[i / 4] &= ~(0x40 << ((i % 4) * 8)); // Remove the mask bit
                        ExRegDatSel[i / 4] = (ExRegDatSel[i / 4] | ((0x80 + i) << (8 * (i % 4))));
                        chanMaskL |= (0x3 << (i * 2));
                    }
                }
            }
            else { // 32-bit mode

                if (chan1 & (1 << i)) {
                    ExRegDatSel[i / 4] &= ~(0x40 << ((i % 4) * 8)); // Remove the mask bit
                    ExRegDatSel[i / 4] = (ExRegDatSel[i / 4] | ((0x80 + i) << (8 * (i % 4))));
                    chanMaskL |= (0x3 << (i * 2));
                    PmdpEs[i] = (0x4000 | ((i % 4) << 11));
                }
                if (chan1 & (1 << (i + 16))) {
                    ExRegDatSel[i / 4 + 4] &= ~(0x40 << ((i % 4) * 8)); // Remove the mask bit
                    ExRegDatSel[i / 4 + 4] = (ExRegDatSel[i / 4 + 4] | ((0x80 + (i + 16)) << (8 * (i % 4))));
                    chanMaskU |= (0x3 << (i * 2));
                    PmdpEs[i + 16] = (0x4000 | (((i + 16) % 4 + 4) << 11));
                }
            }
        }
    }
    else { // serial waveform
        if (!wave) {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "NULL waveform pointer (RegSendMemory::Arm).", NULL, __FILE__, __LINE__);
            return MSD_BAD_PARAM;
        }
        const FxWaveformSerialRegSendSlotMapArray* serialRegSendSlotMap = wave->GetSerialRegSendSlotMapArray();
        int bdnum = PEC_IDX_FROM_CHAN(board.GetTCNum());
        const FxWaveformSerialRegSendSlotMap &slotMap = serialRegSendSlotMap->serial_regsend_slot_map[bdnum];

        if (!slotMap.present) {
            EV_String errorStr;
            errorStr.sprintf("Waveform \"%s\" has to be loaded before it is enabled(RegSendMemory::Arm).", wave->GetName());
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, errorStr.getString(), NULL, __FILE__, __LINE__);
            return MSD_NOT_READY;
        }
        if (slotMap.is_fx2) {
            chans1 = slotMap.lower_stream1_channel_mask;
            chans2 = slotMap.upper_stream1_channel_mask;
        }

        if (PatGen_32ch_mode == true) {
            // Resolve the REGSERSEL values.
            for (int i = 0; i < 16; i += 4) {
                unsigned int i_times_2 = (i << 1);

                if (chans1 & (0xf000f << i)) {
                    chanMaskL |= (0x05 << i_times_2); // lower stream 1
                }
                if (chans2 & (0xf000f << i)) {
                    chanMaskL |= (0xa0 << i_times_2); // upper stream 1
                }
            }

            // Resolve the REGDATSEL0-7/PMDP values.
            for (int i = 0; i < 32; i++) {
                if (chans1 & (1 << i)) {
                    PmdpEs[i] = 0x4000;
                }
                if (chans2 & (1 << i)) {
                    PmdpEs[i] = 0x5000;
                }
            }
        }
        else { // pmdp is not used
            // Resolve the REGSERSEL values.
            for (int i = 0; i < 16; i++) {
                // need to be updated for mux mode
                if (chans1 & (1 << i)) {
                    chanMaskL |= (1 << (i << 1)); // lower stream 1
                }
                if (chans2 & (1 << i)) {
                    chanMaskL |= (2 << (i << 1)); // upper stream 1
                }
            }
        }

        // reset REGDATSEL0-7 for serial send
        ExRegDatSel[0] = 0x83828180;
        ExRegDatSel[1] = 0x87868584;
        ExRegDatSel[2] = 0x8b8a8988;
        ExRegDatSel[3] = 0x8f8e8d8c;
        ExRegDatSel[4] = 0x93929190;
        ExRegDatSel[5] = 0x97969594;
        ExRegDatSel[6] = 0x9b9a9998;
        ExRegDatSel[7] = 0x9f9e9d9c;
    }

    /* Setup the registers */
    // 1. Program REGDATSEL0-7 registers.
    msd_write_int(REGDATSEL0, board, (int) ExRegDatSel[0]);
    msd_write_int(REGDATSEL1, board, (int) ExRegDatSel[1]);
    msd_write_int(REGDATSEL2, board, (int) ExRegDatSel[2]);
    msd_write_int(REGDATSEL3, board, (int) ExRegDatSel[3]);
    msd_write_int(REGDATSEL4, board, (int) ExRegDatSel[4]);
    msd_write_int(REGDATSEL5, board, (int) ExRegDatSel[5]);
    msd_write_int(REGDATSEL6, board, (int) ExRegDatSel[6]);
    msd_write_int(REGDATSEL7, board, (int) ExRegDatSel[7]);
    if (OLD_DEBUG) {
        for (int i = 0; i < 8; i++)
            fprintf(stdout, "REGDATSEL%d = %x\n", i, ExRegDatSel[i]);
        fprintf(stdout, "\n");
    }

    MsdChannelIterator ChanLoop(board, MSD_ACTIVE_SITES);
    for (ChanLoop.Start(); !ChanLoop.Done(); ChanLoop.Next()) {
        int Base_bd_ch_no = ChanLoop.Channel();

        // 2. Program REGSERSEL register.
        msd_write_int(REGSERSEL, TCH(Base_bd_ch_no), (int) chanMaskL); // Lower 512
        msd_write_int(REGSERSEL, TCH(Base_bd_ch_no + 512), (int) chanMaskU); // Upper 512

        if (OLD_DEBUG) {
            fprintf(stdout, "chanMaskL = %x\n", (int) chanMaskL);
            fprintf(stdout, "chanMaskU = %x\n", (int) chanMaskU);
            fprintf(stdout, "\n");
        }

        // 3. Program PMDP.ES fields in 16-bit/32-bit mode.
        int chan_no;
        if (PatGen_32ch_mode == true) { // patgen is in 32-channel mode
            if (mode & FXWAVE_PARALLEL) {
                for (int i = 0; i < 16; i++) {
                    if (Is32BitMode == false) { // 16-bit mode
                        if (chan1 & (1 << i)) {
                            chan_no = Base_bd_ch_no + i;
                            msd_write_int(PMDP, TCH(chan_no), PmdpEs[i]);
                            if (OLD_DEBUG) fprintf(stdout, "chan_no = %4d PmdpEs = %x\n", chan_no, PmdpEs[i]);
                        }
                        if (chan1 & (1 << (i + 16))) {
                            chan_no = Base_bd_ch_no + i + 512;
                            msd_write_int(PMDP, TCH(chan_no), PmdpEs[i + 16]);
                            if (OLD_DEBUG) fprintf(stdout, "chan_no = %4d PmdpEs = %x\n", chan_no, PmdpEs[i + 16]);
                        }
                    }
                    else { // 32-bit mode.
                        if (chan1 & (1 << i)) {
                            chan_no = Base_bd_ch_no + i;
                            msd_write_int(PMDP, TCH(chan_no), PmdpEs[i]);
                            if (OLD_DEBUG) fprintf(stdout, "chan_no = %4d PmdpEs = %x\n", chan_no, PmdpEs[i]);
                        }
                        if (chan1 & (1 << (i + 16))) {
                            chan_no = Base_bd_ch_no + i + 512;
                            msd_write_int(PMDP, TCH(chan_no), PmdpEs[i + 16]);
                            if (OLD_DEBUG) fprintf(stdout, "chan_no = %4d PmdpEs = %x\n", chan_no, PmdpEs[i + 16]);
                        }
                    }
                }
                if (OLD_DEBUG) fprintf(stdout, "\n");

            }
            else { // serial waveform
                for (int i = 0; i < 32; i++) {
                    if ((chans1 & (1 << i)) || (chans2 & (1 << i))) {
                        chan_no = Base_bd_ch_no + i;
                        if (i >= 16) {
                            chan_no += 496; // 512-16 = 496
                        }
                        msd_write_int(PMDP, TCH(chan_no), PmdpEs[i]);
                        if (OLD_DEBUG) fprintf(stdout, "chan_no = %4d PmdpEs = %x\n", chan_no, PmdpEs[i]);
                    }
                }
                if (OLD_DEBUG) fprintf(stdout, "\n");
            }
        }
    }

    // 4. Program regcnl.md  for FX2/FXHS cards.
    msd_write_int(REGCNL, board, (Is32BitMode ? RS32BITMODE : RS16BITMODE));

    return MSD_OK;
}
