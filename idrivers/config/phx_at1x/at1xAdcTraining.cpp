#include "at1xAdcTraining.h"

#include <stdarg.h>

#include "XDB/Phoenix/derived/registers/PHX_AT1x.h"

using namespace LTXC::PHX_AT1x::SEG1::CHEZ;

////////////////////////////////////////////////////////////////////////////////
WFMS_ADC::WFMS_ADC(LTXC::Core::Register& reg, int bank) :
        mReg(reg), mBank(bank), mDebug(false)
{
    if (getenv("AT1x_ADC_TRAIN_DBG"))
    {
        mDebug = true;
    }
}

////////////////////////////////////////////////////////////////////////////////
int WFMS_ADC::reset()
{

    if (mBank == 0)
    {
        mReg.write(WF_SPI_CSR, 0x309D6);
        mReg.write(WF_SPI_WR, 0x0);
        mReg.write(WF_SPI_WR, 0xF3C0000);
        mReg.write(WF_SPI_WR, 0x0);
        mReg.write(WF_SPI_WR, 0xF000800);
        mReg.write(WF_SPI_WR, 0x0);

        LTXC::Cosmos::MicroSecDelay(350).wait();

        mReg.write(WF_SPI_CSR, 0x309D6);
        mReg.write(WF_SPI_WR, 0x0);
        mReg.write(WF_SPI_WR, 0xF030800);
        mReg.write(WF_SPI_WR, 0x0);
        mReg.write(WF_SPI_WR, 0xF000800);
        mReg.write(WF_SPI_WR, 0x0);

        LTXC::Cosmos::MicroSecDelay(350).wait();

    }

    switch (mBank)
    {
        case 0:
            mReg.write(WF_ADC_TRAIN_A, WF_ADC_TRAIN_A_TRAIN_RST);
            break;
        case 1:
            mReg.write(WF_ADC_TRAIN_B, WF_ADC_TRAIN_B_TRAIN_RST);
            break;
    }

    int numRetries = 300;
    int bDone = false;

    while (!bDone && numRetries > 0)
    {
        switch (mBank)
        {
            case 0:
                bDone = mReg.read(WF_ADC_TRAIN_A) & WF_ADC_TRAIN_A_TRAIN_RST_DONE;
                break;
            case 1:
                bDone = mReg.read(WF_ADC_TRAIN_B) & WF_ADC_TRAIN_B_TRAIN_RST_DONE;
                break;
        }
        numRetries -= 1;
    }
    return numRetries;
}

void WFMS_ADC::reduceLvdsSwing()
{
  mReg.write(WF_SPI_CSR, 0x309D6);
  mReg.write(WF_SPI_WR, 0x0);
  mReg.write(WF_SPI_WR, 0xF411400);
  mReg.write(WF_SPI_WR, 0x0);
}

////////////////////////////////////////////////////////////////////////////////
int WFMS_ADC::readAdcClkAlign()
{
    switch (mBank)
    {
        case 0:
            return (mReg.read(WF_ADC_CLK_ALIGN_A) & WF_ADC_CLK_ALIGN_A_VAL) >> WF_ADC_CLK_ALIGN_A_VAL_OFFSET;
        case 1:
            return (mReg.read(WF_ADC_CLK_ALIGN_B) & WF_ADC_CLK_ALIGN_B_VAL) >> WF_ADC_CLK_ALIGN_B_VAL_OFFSET;
    }
    return -1;
}

////////////////////////////////////////////////////////////////////////////////
int WFMS_ADC::clkDlyIncDone()
{
    int bDone = false;
    int numRetries = 300;

    while (!bDone && numRetries > 0)
    {
        switch (mBank)
        {
            case 0:
                bDone = (mReg.read(WF_ADC_TRAIN_A) & WF_ADC_TRAIN_A_CLK_DLY_INC_DONE) >> WF_ADC_TRAIN_A_CLK_DLY_INC_DONE_OFFSET;
                break;
            case 1:
                bDone = (mReg.read(WF_ADC_TRAIN_B) & WF_ADC_TRAIN_B_CLK_DLY_INC_DONE) >> WF_ADC_TRAIN_B_CLK_DLY_INC_DONE_OFFSET;
                break;
        }
        numRetries -= 1;
    }
    return numRetries;
}

////////////////////////////////////////////////////////////////////////////////
void WFMS_ADC::clkDlyInc()
{
    switch (mBank)
    {
        case 0:
            mReg.write(WF_ADC_TRAIN_A, WF_ADC_TRAIN_A_CLK_DLY_INC);
            break;
        case 1:
            mReg.write(WF_ADC_TRAIN_B, WF_ADC_TRAIN_B_CLK_DLY_INC);
            break;
    }
}

////////////////////////////////////////////////////////////////////////////////
int WFMS_ADC::clkDlyDecDone()
{
    int bDone = false;
    int numRetries = 300;

    while (!bDone && numRetries > 0)
    {
        switch (mBank)
        {
            case 0:
                bDone = (mReg.read(WF_ADC_TRAIN_A) & WF_ADC_TRAIN_A_CLK_DLY_DEC_DONE) >> WF_ADC_TRAIN_A_CLK_DLY_DEC_DONE_OFFSET;
                break;
            case 1:
                bDone = (mReg.read(WF_ADC_TRAIN_B) & WF_ADC_TRAIN_B_CLK_DLY_DEC_DONE) >> WF_ADC_TRAIN_B_CLK_DLY_DEC_DONE_OFFSET;
                break;
        }
        numRetries -= 1;
    }
    return numRetries;
}

////////////////////////////////////////////////////////////////////////////////
void WFMS_ADC::clkDlyDec()
{
    switch (mBank)
    {
        case 0:
            mReg.write(WF_ADC_TRAIN_A, WF_ADC_TRAIN_A_CLK_DLY_DEC);
            break;
        case 1:
            mReg.write(WF_ADC_TRAIN_B, WF_ADC_TRAIN_B_CLK_DLY_DEC);
            break;
    }
}

////////////////////////////////////////////////////////////////////////////////
int WFMS_ADC::readAdcFrameAlign()
{
    switch (mBank)
    {
        case 0:
            return (mReg.read(WF_ADC_FRAME_ALIGN_A) & WF_ADC_FRAME_ALIGN_A_VAL) >> WF_ADC_FRAME_ALIGN_A_VAL_OFFSET;
            break;
        case 1:
            return (mReg.read(WF_ADC_FRAME_ALIGN_B) & WF_ADC_FRAME_ALIGN_B_VAL) >> WF_ADC_FRAME_ALIGN_B_VAL_OFFSET;
            break;
    }
    return -1;
}

////////////////////////////////////////////////////////////////////////////////
void WFMS_ADC::incFrameClkDly()
{
    switch (mBank)
    {
        case 0:
            mReg.write(WF_ADC_TRAIN_A, WF_ADC_TRAIN_A_FRAME_DLY_INC);
            break;
        case 1:
            mReg.write(WF_ADC_TRAIN_B, WF_ADC_TRAIN_B_FRAME_DLY_INC);
            break;
    }
}

////////////////////////////////////////////////////////////////////////////////
int WFMS_ADC::frameDlyIncDone()
{
    int bDone = false;
    int numRetries = 300;

    while (!bDone && numRetries > 0)
    {
        switch (mBank)
        {
            case 0:
                bDone = (mReg.read(WF_ADC_TRAIN_A) & WF_ADC_TRAIN_A_FRAME_DLY_INC_DONE) >> WF_ADC_TRAIN_A_FRAME_DLY_INC_DONE_OFFSET;
                break;
            case 1:
                bDone = (mReg.read(WF_ADC_TRAIN_B) & WF_ADC_TRAIN_B_FRAME_DLY_INC_DONE) >> WF_ADC_TRAIN_B_FRAME_DLY_INC_DONE_OFFSET;
                break;
        }
        numRetries -= 1;
    }
    return numRetries;
}

////////////////////////////////////////////////////////////////////////////////
int WFMS_ADC::clockAllign()
{
    int clk_incs;
    int data;
    int current_data;
    int search_data;
    int END_REGION_1_CNT;
    int START_REGION_2_CNT;
    int dec_sz;

    ////////////////////////////////////////////////////////////////////////////
    clk_incs = 0;

    ////////////////////////////////////////////////////////////////////////////
    STEP_2:
    data = readAdcClkAlign();
    dprintf("    STEP_2: clk_incs = %2d, data = 0x%02x\n", clk_incs, data);

    ////////////////////////////////////////////////////////////////////////////
        if (data == 0 || data == 0x7F) goto STEP_5;

    ////////////////////////////////////////////////////////////////////////////
    clkDlyInc();
    clk_incs += 1;
    goto STEP_6;

    ////////////////////////////////////////////////////////////////////////////
    STEP_5:
    current_data = data;
    goto STEP_8;

    ////////////////////////////////////////////////////////////////////////////
    STEP_6:
    if (!clkDlyIncDone()) return 6;

    ////////////////////////////////////////////////////////////////////////////
    if (clk_incs < 18) goto STEP_2;
    return 7;

    ////////////////////////////////////////////////////////////////////////////
    STEP_8:
    clkDlyInc();
    current_data = data;
    clk_incs += 1;

    ////////////////////////////////////////////////////////////////////////////
    if (!clkDlyIncDone()) return 9;

    ////////////////////////////////////////////////////////////////////////////
    data = readAdcClkAlign();
    dprintf("    STEP_9: clk_incs = %2d, data = 0x%02x\n", clk_incs, data);

    ////////////////////////////////////////////////////////////////////////////
    if (data == current_data) goto STEP_12;
    search_data = ~current_data & WF_ADC_CLK_ALIGN_A_VAL;
    END_REGION_1_CNT = clk_incs - 1;
    goto STEP_13;

    ////////////////////////////////////////////////////////////////////////////
    STEP_12:
    if (clk_incs < 32) goto STEP_8;
    return 12;

    ////////////////////////////////////////////////////////////////////////////
    STEP_13:
    clkDlyInc();
    clk_incs += 1;

    ////////////////////////////////////////////////////////////////////////////
    if (!clkDlyIncDone()) return 14;

    ////////////////////////////////////////////////////////////////////////////
    data = readAdcClkAlign();
    dprintf("    STEP_15: clk_incs = %2d, data = 0x%02x\n", clk_incs, data);

    ////////////////////////////////////////////////////////////////////////////
    if (data == search_data) goto STEP_18;
    goto STEP_17;

    ////////////////////////////////////////////////////////////////////////////
    STEP_17:
    if (clk_incs < 32) goto STEP_13;
    return 17;

    ////////////////////////////////////////////////////////////////////////////
    STEP_18:
    START_REGION_2_CNT = clk_incs;
    dec_sz = (START_REGION_2_CNT - END_REGION_1_CNT) / 2;

    ////////////////////////////////////////////////////////////////////////////
    STEP_19:
    clkDlyDec();
    dec_sz = dec_sz - 1;

    ////////////////////////////////////////////////////////////////////////////
    if (!clkDlyDecDone()) return 20;

    ////////////////////////////////////////////////////////////////////////////
    dprintf("    STEP_20: clk_incs = %2d, data = 0x%02x\n", clk_incs, data);
    if (dec_sz == 0) goto STEP_22;
    goto STEP_19;

    ////////////////////////////////////////////////////////////////////////////
    STEP_22:
    return 0;
}

////////////////////////////////////////////////////////////////////////////////
int WFMS_ADC::frameAllign()
{
    int frame_incs;
    int data;

    ////////////////////////////////////////////////////////////////////////////
    frame_incs = 0;

    ////////////////////////////////////////////////////////////////////////////
    STEP_2:
    data = readAdcFrameAlign() & 0x7FFF;
    dprintf("    frame_incs = %d, data = 0x%04x\n", frame_incs, data);

    ////////////////////////////////////////////////////////////////////////////
    if (data == 0x3f80) goto STEP_7;

    ////////////////////////////////////////////////////////////////////////////
    incFrameClkDly();
    frame_incs += 1;

    ////////////////////////////////////////////////////////////////////////////
    if (!frameDlyIncDone()) return 5;

    ////////////////////////////////////////////////////////////////////////////
    if (frame_incs < 15) goto STEP_2;
    return 6;

    ////////////////////////////////////////////////////////////////////////////
    STEP_7:
    return 0;
}

void WFMS_ADC::dprintf(const char* format, ...)
{
    if (mDebug)
    {
        va_list arglist;
        va_start(arglist, format);
        vprintf(format, arglist);
        va_end(arglist);
    }
}

////////////////////////////////////////////////////////////////////////////////
int WFMS_ADC::train()
{
    int stepNo;
    reset();
    reduceLvdsSwing();
    dprintf("%s, Bank%c - Bit Clock Alignment Begin.\n", mReg.getRegisterBusName().c_str(), "AB"[mBank]);

    stepNo = clockAllign();
    switch (stepNo)
    {
        case 0:
            dprintf("%s, Bank%c - Bit Clock Alignment Successful.\n", mReg.getRegisterBusName().c_str(), "AB"[mBank]);
            break;
        default:
            dprintf("%s, Bank%c - Bit Clock Alignment Failed in STEP_%d.\n", mReg.getRegisterBusName().c_str(), "AB"[mBank], stepNo);
            return 1;
    }
    dprintf("%s, Bank%c - Frame Alignment Begin.\n", mReg.getRegisterBusName().c_str(), "AB"[mBank]);

    stepNo = frameAllign();
    switch (stepNo)
    {
        case 0:
            dprintf("%s, Bank%c - Frame Alignment Completed Successfully.\n", mReg.getRegisterBusName().c_str(), "AB"[mBank]);
            break;
        default:
            dprintf("%s, Bank%c - Frame Alignment Failed in STEP_%d.\n", mReg.getRegisterBusName().c_str(), "AB"[mBank], stepNo);
            return 2;
    }
    return 0;
}
