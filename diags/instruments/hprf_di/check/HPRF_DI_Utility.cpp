#include "DiagCommonSupport.h"        // for WriteSVArray
#include "GNUplotSV.h"
#include "thor_driver/Thor/thor.h"
#include "thor_driver/Support/HPRF_HWSupport.h"
#include "config/infrastructures/InfrastrucSupport/loadboard/LoadBoard.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "HPRF_DI_Utility.h"

using namespace std;
using namespace LTXC;
using namespace LTXC::HPRF_HWSUPPORT;

void DI_UILB_Connect(THOR_PORT thorSrcPort, THOR_PORT thorMsrPort, int rackNum /* 1-2 */, int enclosureNum /* 1-4 */)
{
    enum ecbit
    {
        ECBIT_1,  ECBIT_2,  ECBIT_3,  ECBIT_4,  ECBIT_5,  ECBIT_6,  ECBIT_7,  ECBIT_8,
        ECBIT_9,  ECBIT_10, ECBIT_11, ECBIT_12, ECBIT_13, ECBIT_14, ECBIT_15, ECBIT_16,
        ECBIT_17, ECBIT_18, ECBIT_19, ECBIT_20, ECBIT_21, ECBIT_22, ECBIT_23, ECBIT_24,
        ECBIT_25, ECBIT_26, ECBIT_27, ECBIT_28, ECBIT_29, ECBIT_30, ECBIT_31, ECBIT_32,
        ECBIT_33, ECBIT_34, ECBIT_35, ECBIT_36, ECBIT_37, ECBIT_38, ECBIT_39, ECBIT_40,
        ECBIT_41, ECBIT_42, ECBIT_43, ECBIT_44, ECBIT_45, ECBIT_46, ECBIT_47, ECBIT_48,
        ECBIT_49, ECBIT_50, ECBIT_51, ECBIT_52, ECBIT_53, ECBIT_54, ECBIT_55, ECBIT_56,
        ECBIT_57, ECBIT_58, ECBIT_59, ECBIT_60, ECBIT_61, ECBIT_62, ECBIT_63, ECBIT_64,
        ECBIT_65, ECBIT_66, ECBIT_67, ECBIT_68, ECBIT_69, ECBIT_70, ECBIT_71, ECBIT_72,
        ECBIT_73, ECBIT_74, ECBIT_75, ECBIT_76, ECBIT_77, ECBIT_78, ECBIT_79, ECBIT_80,
    };

    int txECbits[8][8] = {
        { ECBIT_1,  ECBIT_2,  ECBIT_3,  ECBIT_4,  ECBIT_5,  ECBIT_6,  ECBIT_7,  ECBIT_8  },
        { ECBIT_9,  ECBIT_10, ECBIT_11, ECBIT_12, ECBIT_13, ECBIT_14, ECBIT_15, ECBIT_16 },
        { ECBIT_17, ECBIT_18, ECBIT_19, ECBIT_20, ECBIT_21, ECBIT_22, ECBIT_23, ECBIT_24 },
        { ECBIT_25, ECBIT_26, ECBIT_27, ECBIT_28, ECBIT_29, ECBIT_30, ECBIT_31, ECBIT_32 },
        { ECBIT_33, ECBIT_34, ECBIT_35, ECBIT_36, ECBIT_37, ECBIT_38, ECBIT_39, ECBIT_40 },
        { ECBIT_41, ECBIT_42, ECBIT_43, ECBIT_44, ECBIT_45, ECBIT_46, ECBIT_47, ECBIT_48 },
        { ECBIT_49, ECBIT_50, ECBIT_51, ECBIT_52, ECBIT_53, ECBIT_54, ECBIT_55, ECBIT_56 },
        { ECBIT_57, ECBIT_58, ECBIT_59, ECBIT_60, ECBIT_61, ECBIT_62, ECBIT_63, ECBIT_64 },
    };

    int rxECbits[16] = { ECBIT_65, ECBIT_66, ECBIT_67, ECBIT_68, ECBIT_69, ECBIT_70, ECBIT_71, ECBIT_72, ECBIT_73, ECBIT_74, ECBIT_75, ECBIT_76, ECBIT_77, ECBIT_78, ECBIT_79, ECBIT_80 };

    Core::Resource lbrdRsrc("LoadBoard");
    Core::Instrument& lbrdInst(lbrdRsrc.getFirstResourceItem().getInstrument());
    CommonSys::LoadBoard *lbrd(dynamic_cast<CommonSys::LoadBoard *>(&lbrdInst));
    Core::HWContext& hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    int enclosureIndex0Based = (enclosureNum-1) + (rackNum-1) * HPRF_HWSupport::MAX_ENCLOSURES_PER_RACK;
    int CBitControl = 128;
    ostringstream buff;
    buff <<"";
    if (lbrd)
    {
        CommonSys::LoadBoard::HwInterface& hwIf(lbrd->getHwInterface());
        Cosmos::BitMask cbitControl = "0-" + std::to_string(CBitControl - 1) + ",254";

        switch (thorSrcPort)
        {
        case HPRF1:
            if (thorMsrPort == TRX1)
                buff << txECbits[enclosureIndex0Based][4];
            else //RX Port
                buff << txECbits[enclosureIndex0Based][0];
            break;
        case HPRF2:
            if (thorMsrPort == TRX2)
                buff << txECbits[enclosureIndex0Based][5];
            else //RX Port
                buff << txECbits[enclosureIndex0Based][1];
            break;
        case HPRF3:
            if (thorMsrPort == TRX3)
                buff << txECbits[enclosureIndex0Based][6];
            else //RX Port
                buff << txECbits[enclosureIndex0Based][2];
            break;
        case HPRF4:
            if (thorMsrPort == TRX4)
                buff << txECbits[enclosureIndex0Based][7];
            else //RX Port
                buff << txECbits[enclosureIndex0Based][3];
            break;
        default:
           buff<<"";
             break;
        }

        if ((thorMsrPort != TRX1) &&   (thorMsrPort != TRX2) && (thorMsrPort != TRX3) && (thorMsrPort != TRX4))
        {
            switch (thorMsrPort)
            {
            case RX1:
                buff << "," << rxECbits[0];
                break;
            case RX2:
                buff << "," << rxECbits[1];
                break;
            case RX3:
                buff << "," << rxECbits[2];
                break;
            case RX4:
                buff << "," <<  rxECbits[3];
                break;
            case RX5:
                buff << "," <<  rxECbits[4];
                break;
            case RX6:
                buff << "," <<  rxECbits[5];
                break;
            case RX7:
                buff << "," <<  rxECbits[6];
                break;
            case RX8:
                buff << "," <<  rxECbits[7];
                break;
            case RX9:
                buff << "," <<  rxECbits[8];
                break;
            case RX10:
                buff << "," <<  rxECbits[9];
                break;
            case RX11:
                buff << "," <<  rxECbits[10];
                break;
            case RX12:
                buff << "," <<  rxECbits[11];
                break;
            case RX13:
                buff << "," <<  rxECbits[12];
                break;
            case RX14:
                buff << "," <<  rxECbits[13];
                break;
            case RX15:
                buff << "," <<  rxECbits[14];
                break;
            case RX16:
                buff << "," <<  rxECbits[15];
                break;
            default:
                break;
            }
        } //if ((thorMsrPort != TRX1) &&   (thorMsrPort != TRX2) && (thorMsrPort != TRX3) && (thorMsrPort != TRX4))

        Cosmos::BitMask ecbits;
        ecbits = buff.str().c_str();
        //cout << "ECBits Control Mask: " << cbitControl << ".\tECBits to Turn On: " << ecbits  << endl; //select all bits mask

        //Set the cbits
        hwIf.cBitControl(hwc, cbitControl, ecbits);
    } //if loadboard
    else
        cout << "No LoadBoard Detected. Skipping Connection." << endl; //select all bits mask
} //Connect UILB Ports


void DI_UILB_DisConnect()
{
 
    Cosmos::BitMask ecbits;
    Core::Resource lbrdRsrc("LoadBoard");
    Core::Instrument& lbrdInst(lbrdRsrc.getFirstResourceItem().getInstrument());
    CommonSys::LoadBoard *lbrd(dynamic_cast<CommonSys::LoadBoard *>(&lbrdInst));
    Core::HWContext& hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    int CBitControl = 128;
    if (lbrd)
    {
        CommonSys::LoadBoard::HwInterface& hwIf(lbrd->getHwInterface());
        Cosmos::BitMask cbitControl = "0-" + std::to_string(CBitControl - 1) + ",254";
        ecbits = "";
        hwIf.cBitControl(hwc, cbitControl, ecbits);
    } //if loadboard
    else
        cout << "No LoadBoard Detected. Skipping Connection." << endl; //select all bits mask
}








