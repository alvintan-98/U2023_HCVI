// CSCRelayBoard.cpp
// April 29, 2008 Kurt Bunce
// 
// Support routines for the Relay Load Board.
// 
#include "CSCRelayBoard.h"
#include "PhxUtils.h"
#include "testerbus/manager/TesterBusIf.h" 

using LTXC::Cosmos::MicroSecDelay;

namespace CSC
{
    namespace Diag
    {

// void CSCRelayBoard::slot (CSCDPIN96CardImp *pDp)
// {
//     slot (pDp->getSlot());
// }
void CSCRelayBoard::slot(int sl)
{
    m_ch_slot = sl;
    if (PhxUtils::isPhoenixSystem()) {
        LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
        int module;
        translator.systemSlot2physicalCageSlot(m_ch_slot, module);
        PhxUtils::setMSSduSlot(*PhxUtils::getMainStreet(module));
    }
}
void CSCRelayBoard::ref_slot(int sl)
{
    m_ref_slot = sl;
    if (PhxUtils::isPhoenixSystem()) {
        LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
        int module;
        translator.systemSlot2physicalCageSlot(m_ref_slot, module);
        PhxUtils::setMSSduSlot(*PhxUtils::getMainStreet(module));
    }
}
CSCRelayBoard::CSCRelayBoard (DIBUCardImp *pDib, CSCDPIN96CardImp *pDp, bool tdr)
{
    m_tdr = tdr;
   if (PhxUtils::isPhoenixSystem())
       pDibu = NULL;
   else
   {
      assert(pDib);
      pDibu = pDib;
   }

   if (pDp)
   {
       ref_slot(pDp->getSlot());
       m_ch_slot = m_ref_slot;
   }
   else
   {
       ref_slot(0);
      m_ch_slot = -1;
   }
   power (pDibu, true);
}
void CSCRelayBoard::power (DIBUCardImp *pDib, bool on)
{
    if (PhxUtils::isPhoenixSystem())
    {
        LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
        int moduleCh, moduleRef;
        translator.systemSlot2physicalCageSlot(m_ch_slot, moduleCh);
        translator.systemSlot2physicalCageSlot(m_ref_slot, moduleRef);
        PhxUtils::msLoadboardPower(moduleCh, on);
        if (moduleCh != moduleRef)
            PhxUtils::msLoadboardPower(moduleRef, on);
    }
    else
    {
        const int qty = 3;
        eDibuPowerSupply supplies[qty] =
            {DibuPowerSupplyP5V, DibuPowerSupplyR5V, DibuPowerSupplyP12V};
        DibuPowerSupplyVector vec;

        std::copy(supplies, &supplies[qty], std::back_inserter(vec));
        if(on)
            pDib->turnOnSupply(vec, CSC::DMD::AUTO_OFF);
        else
            pDib->turnOffSupply(vec);
    }
    if(!m_pwr_on && on)
        MicroSecDelay::wait (200000);
    m_pwr_on = on;
}

double CSCRelayBoard::delay(U32 ch)
{
    static const double 
        new_times[dpin96::NUM_OF_CHNLS_PER_BRD] =
         {
            90.50, 83.00, 78.75, 70.75, 95.00, 84.50, 70.00, 60.00,   // 0..7   
            75.00, 66.50, 61.00, 46.75, 66.50, 58.50, 45.25, 40.00,   // 8..15  
            67.00, 55.00, 22.00, 0.00,  27.75, 21.75, 26.75, 16.50,   // 16..23 
            32.25, 19.75, 34.00, 24.00, 8.50 , 11.75, 22.75, 6.25 ,   // 24..31 
            85.00, 80.25, 82.25, 74.75, 83.00, 80.50, 65.25, 58.75,   // 32..39 
            93.25, 88.25, 77.00, 68.00, 80.50, 65.00, 63.75, 61.75,   // 40..47 
            77.50, 55.50, 56.75, 47.25, 71.75, 65.25, 59.25, 52.00,   // 48..55 
            63.25, 52.50, 56.50, 48.75, 40.75, 31.50, 39.25, 32.25,   // 56..63 
            95.25, 88.00, 76.00, 75.50, 89.50, 84.25, 71.50, 69.25,   // 64..71 
            65.75, 48.50, 70.25, 57.50, 67.50, 62.75, 49.50, 39.25,   // 72..79 
            53.25, 43.50, 56.00, 49.25, 65.50, 55.50, 53.00, 39.00,   // 80..87 
            66.25, 59.25, 38.25, 38.25, 55.75, 49.75, 24.50, 18.25    // 88..95 
         },
         phx_times [dpin96::NUM_OF_CHNLS_PER_BRD] =
         {
             // Original fixture cal values
//             1.5422, 1.8340, 1.6339, 1.7192, 1.7610, 1.7817, 1.5697, 1.6740,
//             1.6009, 1.7432, 1.6699, 1.7595, 1.5950, 1.7227, 1.6421, 1.7374,
//             1.6551, 1.6964, 1.6205, 1.7474, 1.6356, 1.7284, 1.6434, 1.6669,
//             1.5594, 1.6927, 1.6236, 1.7261, 1.6340, 1.6557, 1.5604, 1.6845,
//             1.6268, 1.6895, 1.5680, 1.6310, 1.5322, 1.6674, 1.5823, 1.6759,
//             1.5179, 1.6136, 1.4896, 1.6419, 1.5512, 1.6358, 1.5261, 1.5507,
//             1.5066, 1.5354, 1.5257, 1.4888, 1.5121, 1.5347, 1.4718, 1.5000,
//             1.5012, 1.5762, 1.4688, 1.5020, 1.4444, 1.4958, 1.4730, 1.4790,
//             1.4354, 1.4574, 1.4457, 1.5083, 1.4446, 1.4750, 1.5269, 1.4678,
//             1.4173, 1.5183, 1.4193, 1.4557, 1.4773, 1.4511, 1.4471, 1.4817,
//             1.3910, 1.4283, 1.4344, 1.3989, 1.4289, 1.4433, 1.4687, 1.4038,
//             1.4180, 1.4956, 1.4182, 1.4414, 1.4191, 1.4122, 1.4037, 1.3801,

             // Fixture cal values after incident edge calibration
            1.39405, 1.68594, 1.55967, 1.63034, 1.70104, 1.71064, 1.50264, 1.58679, // 0..7
            1.51374, 1.63657, 1.60917, 1.66791, 1.52979, 1.64785, 1.60122, 1.66190, // 8..15
            1.58618, 1.63463, 1.55303, 1.68362, 1.55201, 1.65758, 1.57080, 1.59963, // 16..23
            1.49771, 1.61273, 1.55201, 1.64623, 1.55802, 1.57795, 1.51192, 1.61209, // 24..31
            1.54804, 1.61730, 1.51711, 1.56787, 1.46713, 1.60824, 1.51348, 1.60014, // 32..39
            1.46453, 1.56819, 1.43067, 1.59032, 1.49295, 1.57909, 1.46290, 1.48306, // 40..47
            1.48973, 1.51523, 1.53812, 1.48799, 1.51513, 1.52213, 1.47785, 1.49323, // 48..55
            1.48576, 1.57617, 1.46923, 1.49428, 1.42679, 1.46345, 1.48602, 1.46252, // 56..63
            1.44939, 1.47794, 1.43865, 1.50716, 1.45248, 1.46739, 1.50455, 1.45311, // 64..71
            1.39964, 1.51129, 1.42209, 1.44927, 1.46926, 1.43541, 1.43611, 1.46516, // 72..79
            1.38667, 1.42841, 1.43172, 1.40432, 1.41850, 1.44389, 1.48624, 1.41598, // 80..87
            1.41919, 1.49183, 1.39875, 1.43172, 1.43042, 1.41722, 1.39058, 1.38083, // 88..95
         };
     if (m_tdr)
         return 0;

    ch %= dpin96::NUM_OF_CHNLS_PER_BRD;

    double ret;

    if(PhxUtils::isPhoenixSystem())
        ret = new_times[95-ch] * 1e-12 + phx_times[ch] * 1e-9 - 100e-12;
    else
        ret = new_times[ch] * 1e-12;
    return 3.65e-9 + ret;
}

/*------------------------------------------------------------------------------
 * 
 */
void CSCRelayBoard::connectChanToChan ( U32 chan )
{
    unsigned long long b49_b51 = 0x4;
    setCbitsForSignalToSignalTDR ( chan, b49_b51 );

    //On Phonenix systems we need to set up the MainStreet board
    if (PhxUtils::isPhoenixSystem())
    {
       PhxUtils::connectMSReference(m_ref_slot);        //Connect reference
       PhxUtils::connectMSRelayTree(m_ch_slot, true);   //Connect channel

    }
}

/*------------------------------------------------------------------------------
 * 
 */
void CSCRelayBoard::connectTDR ( U32 chan, bool loopBack )
{
    unsigned long long b49_b51;
    if (loopBack)
       b49_b51 = 0x6;  //close K120 (CBIT49)
    else
       b49_b51 = 0x7;  //open K120, K121, K122

    setCbitsForSignalToSignalTDR ( chan, b49_b51, loopBack );

    //On Phonenix systems we need to set up the MainStreet board
    if (PhxUtils::isPhoenixSystem())
    {
       PhxUtils::connectMSReference(m_ref_slot);        //Connect reference
       PhxUtils::connectMSRelayTree(m_ch_slot, true);   //Connect channel

    }
}
/*------------------------------------------------------------------------------
 * 
 */
void CSCRelayBoard::connectDriveDeskew( U32 chan )
{
    unsigned long long b49_b51 = 0x7;
    setCbitsForDriveCompareVernier ( chan, b49_b51 );

    //On Phonenix systems we need to set up the MainStreet board
    if (PhxUtils::isPhoenixSystem())
    {
       PhxUtils::connectMSReference(m_ref_slot);        //Connect reference
       PhxUtils::connectMSRelayTree(m_ch_slot, true);   //Connect channel

    }
}

/*------------------------------------------------------------------------------
 * 
 */
void CSCRelayBoard::connectVernierCal( U32 chan )
{
    connectDriveDeskew( chan );
}

/*------------------------------------------------------------------------------
 * 
 */
void CSCRelayBoard::connectCompareDeskew ( U32 chan )
{
    unsigned long long b49_b51 = 0x3;
    setCbitsForDriveCompareVernier ( chan, b49_b51 );
}
// static const unsigned long long relay_cntrl_bits_0_48 [16] = {
//     0x0000000000000ULL, 0x0002200440081ULL,
//     0x00A0014002800ULL, 0x00A2214442881ULL,
//     0x06000C0018000ULL, 0x06044C0898110ULL,
//     0x06200D401A800ULL, 0x06A44D489A910ULL,
//     0x0800100020000ULL, 0x0808901120220ULL,
//     0x0940128025000ULL, 0x0948929125220ULL,
//     0x0E001C0038000ULL, 0x06110C2218440ULL,
//     0x0F401E803D000ULL, 0x0F511EA23D440ULL
// };
const unsigned long long relay_cntrl_bits_52_54 [9] = {
    0x7, 0x6, 0x5, 0x4, 0x7, 0x3, 0x2, 0x1, 0x0 
};

const unsigned long long relay_cntrl_bits_55_57 [9] = {
    0x7, 0x6, 0x5, 0x4, 0x7, 0x3, 0x2, 0x1, 0x0 
};
/*------------------------------------------------------------------------------
 * 
 */

void CSCRelayBoard::setCbitsForSignalToSignalTDR 
    ( U32 chan, unsigned long long b49_b51, bool loopBack )
{
   //This little code bit is to account for the fact that the Phoenix
   //to DMD relay paddle board finger card has the interface connectors
   //swapped completely around so pin 0 = 95, 1 = 94, 2 = 93, etc.....
    if (PhxUtils::isPhoenixSystem())
       chan = 95 - (chan % 96);

    static const int
        bit0 [] = {-1},
        bit1 [] = {0,4,15,19,30,34,-1},
        bit2 [] = {8,10,23,25,38,40,-1},
        bit3 [] = {0,4,8,10,15,19,23,25,30,34,38,40,-1},
        bit4 [] = {12,13,27,28,42,43,-1},
        bit5 [] = {1,5,16,20,31,35,12,13,27,28,42,43,-1},
        bit6 [] = {8,10,23,25,38,40,12,13,27,28,42,43,-1},
        bit7 [] = {1,5,8,10,16,20,23,25,31,35,38,40,12,13,27,28,42,43,-1},
        bit8 [] = {14,29,44,-1},
        bit9 [] = {2,6,17,21,32,36,14,29,44,-1},
        bit10 [] = {9,11,24,26,39,41,14,29,44,-1},
        bit11 [] = {2,6,17,21,32,36,9,11,24,26,39,41,14,29,44,-1},
        bit12 [] = {12,13,27,28,42,43,14,29,44,-1},
        bit13 [] = {3,7,18,22,33,37,12,13,27,28,42,43,14,29,44,-1},
        bit14 [] = {9,11,24,26,39,41,12,13,27,28,42,43,14,29,44,-1},
        bit15 [] = {3,7,18,22,33,37,9,11,24,26,39,41,12,13,27,28,42,43,14,29,44,-1},
        *bits[16] =
            {bit0, bit1, bit2, bit3, bit4, bit5, bit6, bit7, 
             bit8, bit9, bit10, bit11, bit12, bit13, bit14, bit15};
    unsigned long long value, b0_b48 = 0;
    unsigned int numberOfbitsPerBrd = 58;
    // setStartBitAndNoOfBits ( chan, numberOfbitsPerBrd );
    //b0_b48 = relay_cntrl_bits_0_48 [ chan % 32 ] | 0xFFFEFFFFFFFFFFFFULL;
    for (const int *bt = bits[chan %16]; *bt >= 0; ++bt)
        b0_b48 |= (1ULL << *bt);
    b49_b51 = ( b49_b51 << 49 ) | 0xFFF1FFFFFFFFFFFFULL;

    //NOTE: These two bit fields are no-ops on the Phoenix system.
    //They are not written out the the Phoenix TVer finger card.
    unsigned long long b52_b54 
        = ( relay_cntrl_bits_52_54[ m_ch_slot ] << 52 ) | 0XFF8FFFFFFFFFFFFFULL;
    unsigned long long b55_b57 
        = ( relay_cntrl_bits_55_57[ m_ref_slot ] << 55 ) | 0XFC7FFFFFFFFFFFFFULL;

    if (!loopBack)
    {
       //We're not TDRing the loop-back path through K121 so we need
       //to put K2 (CBIT 48) in the correct state to end the TDR path
       //at that point.  K2 OFF chooses 0 - 63, K2 ON chooses 64 - 95.
       if (chan < 64)
          b0_b48 |= 0x1000000000000ULL;  //Close K2

       //We also need to deal with K10 (CBIT 45), K1 (CBIT46),
       //and K3 (CBIT47) to complete the path.
       //K10 open chooses either 0 - 15 and 32 - 47
       //K10 closed chooses either 16 - 31 and 48 - 63
       //K1 open chooses 64 - 79
       //K1 closed chooses 80 - 95
       //K3 open chooses 0 - 31 and 64 - 95
       //K3 closed chooses 32 - 63
       unsigned long long b45_b47_vals[6] = {
          0x000000000000ULL,  // 0 - 15
          0x200000000000ULL,  //16 - 31 K10
          0x800000000000ULL,  //32 - 47 K3
          0xA00000000000ULL,  //48 - 63 K3 K10
          0x000000000000ULL,  //64 - 79 
          0x400000000000ULL   //80 - 95 K1
       };
       unsigned long long b45_b47 = b45_b47_vals[chan / 16];

       b0_b48 |= b45_b47;
    }

    value = ~b0_b48 & b49_b51 & b52_b54 & b55_b57;

    if (PhxUtils::isPhoenixSystem())
       PhxUtils::setupPaddleBoard(m_ch_slot, ~value);
    else
       pDibu->setCBits (value, 0, numberOfbitsPerBrd );
}
const unsigned long long relay_cntrl_chnl_bits_0_14 [32] = {
    0x7FFF, 0x7FFE, 0x7EFF, 0x7EFE, 
    0x6FFF, 0x6FFD, 0x6EFF, 0x6EFD, 
    0x3FFF, 0x3FFB, 0x3DFF, 0x3DFB, 
    0x2FFF, 0x2FF7, 0x2DFF, 0x2DF7, 
    0x7FFF, 0x7FEF, 0x7BFF, 0x7BEF, 
    0x5FFF, 0x5FDF, 0x5BFF, 0x5BDF, 
    0x3FFF, 0x3FBF, 0x37FF, 0x37BF, 
    0x1FFF, 0x1F7F, 0x17FF, 0x177F 
};

const unsigned long long relay_cntrl_bits_45_48_chnl_0_31 [32] = {
    0xF, 0xF, 0xF, 0xF, 0xF, 0xF, 0xF, 0xF,
    0xF, 0xF, 0xF, 0xF, 0xF, 0xF, 0xF, 0xF,
    0xE, 0xE, 0xE, 0xE, 0xE, 0xE, 0xE, 0xE,
    0xE, 0xE, 0xE, 0xE, 0xE, 0xE, 0xE, 0xE
};

const unsigned long long relay_cntrl_bits_45_48_chnl_32_63 [32] = {
    0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB,
    0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB,
    0xA, 0xA, 0xA, 0xA, 0xA, 0xA, 0xA, 0xA, 
    0xA, 0xA, 0xA, 0xA, 0xA, 0xA, 0xA, 0xA
};

const unsigned long long relay_cntrl_bits_45_48_chnl_64_95 [32] = {
    0x7, 0x7, 0x7, 0x7, 0x7, 0x7, 0x7, 0x7,
    0x7, 0x7, 0x7, 0x7, 0x7, 0x7, 0x7, 0x7,
    0x5, 0x5, 0x5, 0x5, 0x5, 0x5, 0x5, 0x5,
    0x5, 0x5, 0x5, 0x5, 0x5, 0x5, 0x5, 0x5
};
void CSCRelayBoard::setCbitsForDriveCompareVernier ( U32 chan, unsigned long long b49_b51 )
{
   //This little code bit is to account for the fact that the Phoenix
   //to DMD relay paddle board finger card has the interface connectors
   //swapped completely around so pin 0 = 95, 1 = 94, 2 = 93, etc.....
    if (PhxUtils::isPhoenixSystem())
       chan = 95 - (chan % 96);

    unsigned long long value, b45_b48;
    unsigned int numberOfbitsPerBrd = 58;
    // setStartBitAndNoOfBits ( signalNumber, numberOfbitsPerBrd );
    unsigned long long b0_b14 
        = relay_cntrl_chnl_bits_0_14[ chan%32 ];
    chan %= 96;
    if ( ( chan/32 ) == 0 )
	{
	    b45_b48 = relay_cntrl_bits_45_48_chnl_0_31 [ chan%32 ];
        b0_b14 |= ~0x7FFFULL;
	}
    else if ( ( chan/32 ) == 1 )
	{
	    b45_b48 = relay_cntrl_bits_45_48_chnl_32_63 [ chan%32 ];
        b0_b14 = (b0_b14 << 15 ) | ~(0x7FFFULL << 15);
	}
    else if ( ( chan/32 ) == 2 ) // ????? KRB
    {
	    b45_b48 = relay_cntrl_bits_45_48_chnl_64_95 [ chan%32 ];
        b0_b14 = (b0_b14 << 30 ) | ~(0x7FFFULL << 30);
	}
    b45_b48 = ( b45_b48 << 45 ) | 0XFFFE1FFFFFFFFFFFULL;
    b49_b51 = ( b49_b51 << 49 ) | 0xFFF1FFFFFFFFFFFFULL;
    unsigned long long b52_b54 
        = ( relay_cntrl_bits_52_54[ m_ch_slot ] << 52 ) | 0XFF8FFFFFFFFFFFFFULL;
    unsigned long long b55_b57 
        = ( relay_cntrl_bits_55_57[ m_ref_slot ] << 55 ) | 0XFC7FFFFFFFFFFFFFULL;
    value = b0_b14 & b45_b48 & b49_b51 & b52_b54 & b55_b57;

    if (PhxUtils::isPhoenixSystem())
       PhxUtils::setupPaddleBoard(m_ch_slot, ~value);
    else
       pDibu->setCBits ( value, 0, numberOfbitsPerBrd ); 
}
bool 
    CSCRelayBoard::m_pwr_on = false;

void CSCRelayBoard::getParam(CTaskBase *pBase)
{
}
teDcAnswer CSCRelayBoard::promptPresent(CTaskBase *pBase, teDcAnswerChoice choice)
{
    assert (choice != keDlgType_OK);
    teDcAnswer ret = keDC_YES;

    if (choice == keDlgType_OKCANCEL)
        ret = keDC_OK;
    while (!present())
        if(giveUp(ret, pBase, choice))
            return ret;
    return ret;
}
bool CSCRelayBoard::giveUp 
    (teDcAnswer &answer, CTaskBase *pBase, teDcAnswerChoice choice)
{
    //This restriction is for the D10 timing cal/ver loadboard only
    if(!PhxUtils::isPhoenixSystem())
    {
       if (4 == m_ch_slot)
       {
          pBase->GetAnswer
             ("Slot 4 does not support a Relay Paddle Board", keDlgType_OK, keDC_OK);
          return true;
       }
    }

    //Turn off loadboard power to allow user to install proper hardware
    power(pDibu, false);

    char buf[70];
    sprintf (buf, "Please mount a relay base and a relay paddle board on slot %d",
             m_ch_slot);
    if (choice == keDlgType_YESNO)
        answer = pBase->GetAnswer(buf, choice, keDC_NO);
    else
        answer = pBase->GetAnswer(buf, choice, keDC_CANCEL);
    switch (answer)
    {
    case keDC_YES    :
    case keDC_OK     : 
        power(pDibu, true);
        return false;
    default:
    case keDC_NO     :
    case keDC_CANCEL : return true;
    }
}
bool CSCRelayBoard::present(void)
{
    if(PhxUtils::isPhoenixSystem()) {
        LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
        int moduleCh;
        translator.systemSlot2physicalCageSlot(m_ch_slot, moduleCh);
        return PhxUtils::rightFingerBoard
                (PhxUtils::getMainStreet(moduleCh),m_ch_slot, "LTXC_PHX_FINGER_TIMEVER");
    }

    //This restriction is for the D10 timing cal/ver loadboard only
    if(!PhxUtils::isPhoenixSystem())
    {
       if (4 == m_ch_slot)
          return false;
    }

    int mask = 1 << m_ch_slot;
    if (m_ch_slot >= 4)
        mask >>= 1;
    pDibu->setGpioDirection(0);
    return 0 != (mask & pDibu->readGpio());
}
void CSCRelayBoard::groupVpl (U32 *vplist, U32 grp, U32 *sourceVpl)
{
    const U32
        spacing = 2*RELAY_BOARD_NR_GROUPS,
        pair_qty = NUM_CH_D96 / spacing;
    bool have[pair_qty];
    U32 k;

    for (k = 0; k < pair_qty; ++k)
        have[k] = false;
    for (k = 1; k <= *sourceVpl; ++k)
        if (grp == sourceVpl[k] % RELAY_BOARD_NR_GROUPS)
            have[(sourceVpl[k] % NUM_CH_D96) / spacing] = true;

    *vplist = 0;
    U32 base = (sourceVpl[1] / NUM_CH_D96) * NUM_CH_D96 + grp;
    for (k = 0; k < pair_qty; ++k)
        if (have[k])
        {
            vplist[++*vplist] = base + k * spacing;           
            vplist[++*vplist] = base + k * spacing + RELAY_BOARD_NR_GROUPS;           
        }
}
double CSCRelayBoard::C2Cdelay(U32 ch)
{
    return delay(ch) + delay(otherEnd(ch));
}
U32 CSCRelayBoard::otherEnd (U32 ch)
{
    return ch ^ RELAY_BOARD_NR_GROUPS;
}
    } // namespace Diags
} // namespace CSC
