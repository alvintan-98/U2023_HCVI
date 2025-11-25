// *************************************************************************************
//  Module      : CID_Write.cpp
//  Description : CHIP_ID Write test method
//
//  Copyright 2013 by TOSHIBA CORPORATION. All rights reserved.
// =====================================================================================
//  Version: 1.00  [2013.01.11]  (SHK)Kawamoto       First Edit(Base:CID_WRITE_v222.alg)
// -------------------------------------------------------------------------------------
//     Log_Disp_SW=TURE : Data Log
//                      : No CONTACT OFF(ALLTEST)
// *************************************************************************************

#include "CID_Write_TSB_v100.h"

static        StringSL                         asciic(43);
static        StringSL                         refcrc96(8);
static        StringSL                         refcrc64(8);
static        StringSL                         hexcode(16);
static        StringSL                         bincode(16);

namespace TSB 
{
    TMFAMILY_CLASS(TSB::CID_Write)

    TM_RETURN CID_Write::Execute()
    {
        return (CID_Write::Execute(0));
    }

    TM_RETURN CID_Write::Execute(IntS phase)
    {
        TMResultM local_result = TM_NOTEST;
        TMResultM test_result  = TM_NOTEST;

        if (RunTime.ResetPressed()) {
            SetResult(test_result);
            return TM_HAS_RESULT;
        }

        if (Log_Disp_SW)
        {
           StringS methodname = "CID_Write";
           StringS methodver  = "v1.00";
            cout << "\n ---< " <<  MinorID << ":" << RunTime.GetActiveTest().GetName() << " (" << methodname << "/" << methodver << ")" << " >---";
//          cout << " Vdd= " << DPS[0].SVal() << " Freq= " << 1/TestRate.rate(1) << " >---";
        }

        StringS   error_message;
        StringM   CID_rd_data;

        asciic[0]  = "0"; asciic[1]  = "1"; asciic[2]  = "2"; asciic[3]  = "3"; asciic[4]  = "4"; asciic[5]  = "5";
        asciic[6]  = "6"; asciic[7]  = "7"; asciic[8]  = "8"; asciic[9]  = "9"; asciic[10] = ":"; asciic[11] = ";";
        asciic[12] = "<"; asciic[13] = "="; asciic[14] = ">"; asciic[15] = "?"; asciic[16] = "@"; asciic[17] = "A";
        asciic[18] = "B"; asciic[19] = "C"; asciic[20] = "D"; asciic[21] = "E"; asciic[22] = "F"; asciic[23] = "G";
        asciic[24] = "H"; asciic[25] = "I"; asciic[26] = "J"; asciic[27] = "K"; asciic[28] = "L"; asciic[29] = "M";
        asciic[30] = "N"; asciic[31] = "O"; asciic[32] = "P"; asciic[33] = "Q"; asciic[34] = "R"; asciic[35] = "S";
        asciic[36] = "T"; asciic[37] = "U"; asciic[38] = "V"; asciic[39] = "W"; asciic[40] = "X"; asciic[41] = "Y";
        asciic[42] = "Z";

        refcrc96[0]="0110001111010000111111110010000101001111101010101110000011000101011001100101111110111100";
        refcrc96[1]="1100011110100001111111100100001010011111010101011100000110001010110011001011111101111001";
        refcrc96[2]="1110110010010011000000111010010001110001000000010110001111010000111111110010000101001111";
        refcrc96[3]="1011101011110110111110000110100110101101101010000010011101100100100110000001110100100011";
        refcrc96[4]="0001011000111101000011111111001000010100111110101010111000001100010101100110010111111011";
        refcrc96[5]="0010110001111010000111111110010000101001111101010101110000011000101011001100101111110111";
        refcrc96[6]="0101100011110100001111111100100001010011111010101011100000110001010110011001011111101111";
        refcrc96[7]="1011000111101000011111111001000010100111110101010111000001100010101100110010111111011110";

        refcrc64[0]="01100011110100001111111100100001010011111010101011100000";
        refcrc64[1]="11000111101000011111111001000010100111110101010111000001";
        refcrc64[2]="11101100100100110000001110100100011100010000000101100011";
        refcrc64[3]="10111010111101101111100001101001101011011010100000100111";
        refcrc64[4]="00010110001111010000111111110010000101001111101010101110";
        refcrc64[5]="00101100011110100001111111100100001010011111010101011100";
        refcrc64[6]="01011000111101000011111111001000010100111110101010111000";
        refcrc64[7]="10110001111010000111111110010000101001111101010101110000";

        hexcode[0]  = "0"; hexcode[1]  = "1"; hexcode[2]  = "2"; hexcode[3]  = "3"; hexcode[4]  = "4"; hexcode[5]  = "5";
        hexcode[6]  = "6"; hexcode[7]  = "7"; hexcode[8]  = "8"; hexcode[9]  = "9"; hexcode[10] = "A"; hexcode[11] = "B";
        hexcode[12] = "C"; hexcode[13] = "D"; hexcode[14] = "E"; hexcode[15] = "F";

        bincode[0]  = "0000"; bincode[1]  = "0001"; bincode[2]  = "0010"; bincode[3]  = "0011"; bincode[4]  = "0100";
        bincode[5]  = "0101"; bincode[6]  = "0110"; bincode[7]  = "0111"; bincode[8]  = "1000"; bincode[9]  = "1001";
        bincode[10] = "1010"; bincode[11] = "1011"; bincode[12] = "1100"; bincode[13] = "1101"; bincode[14] = "1110";
        bincode[15] = "1111";


        IntM free_bit = FreeBit_Make();

        if (!LotNo_Chr.Valid())
        {
            if ( Device_Type == Type_96bitA) LotNo_Chr = 9;
            else                             LotNo_Chr = 5;

        }
        if (( Device_Type == Type_96bitA) ||  ( Device_Type == Type_96bitB)) make_chipid96(free_bit,cid_fuse);
        else                                                                 make_chipid64(free_bit,cid_fuse);

        local_result = TM_PASS;
        test_result  = TM_PASS;
 
        SetResult(test_result);
        return TM_HAS_RESULT;
    }


    BoolM CID_Write::ParamCheck()
    {
        StringS error_message;
        BoolM param_check_status = true;

        if (LotNo_Chr.Valid()) {
            if (LotNo_Chr > 9) {
                error_message = "Large number of characters LotNo.";
                ERR.ReportError(ERR_INSUFFICIENT_DATA , error_message, UTL_VOID, NO_SITES, UTL_VOID);
                param_check_status = false;
            }
        }

        return param_check_status;
    }

    IntM CID_Write::FreeBit_Make()
    {
        StringS error_message;
        IntM    ret   = 0;
        Sites SavedSites = ActiveSites;
        SiteIter site_iter = SavedSites.Begin();
        for (site_iter.Begin(); !site_iter.End(); site_iter++)
        {
            ret[*site_iter] = 0;
            if (Free_Bit1.Valid())
            {
               if (Free_Bit1[*site_iter]>0x1)
                {
                    error_message = "Illegal FreeBit. [ Site_"+ IntS(site_iter.GetValue()) +" Free_Bit1 > 1 ]. ";
                    ERR.ReportError(ERR_INSUFFICIENT_DATA , error_message, UTL_VOID, site_iter.GetValue(), UTL_VOID);
                }
                ret[*site_iter] += Free_Bit1[*site_iter];
            }

            if (Free_Bit2.Valid())
            {
                if (Free_Bit2[*site_iter]>0x1)
                {
                    error_message = "Illegal FreeBit. [ Site_" + IntS(site_iter.GetValue()) + " Free_Bit2 > 1 ]. ";
                    ERR.ReportError(ERR_INSUFFICIENT_DATA , error_message, UTL_VOID, site_iter.GetValue(), UTL_VOID);
                }
                ret[*site_iter] += Free_Bit2[*site_iter] << 1;
            }

            if (Free_Bit3.Valid())
            {
                if (Free_Bit3[*site_iter]>0x1)
                {
                    error_message = "Illegal FreeBit. [ Site_" + IntS(site_iter.GetValue()) + " Free_Bit3 > 1 ]. ";
                    ERR.ReportError(ERR_INSUFFICIENT_DATA , error_message, UTL_VOID, site_iter.GetValue(), UTL_VOID);
                }
                ret[*site_iter] += Free_Bit3[*site_iter] << 2;
            }

            if (Free_Bit4.Valid())
            {
                if (Free_Bit4[*site_iter]>0x1)
                {
                    error_message = "Illegal FreeBit. [ Site_" + IntS(site_iter.GetValue()) + " Free_Bit4 > 1 ]. ";
                    ERR.ReportError(ERR_INSUFFICIENT_DATA , error_message, UTL_VOID, site_iter.GetValue(), UTL_VOID);
                }
                ret[*site_iter] += Free_Bit4[*site_iter] << 3;
            }

//            ret[*site_iter] = Free_Bit1[*site_iter] + (Free_Bit2[*site_iter] << 1) + (Free_Bit3[*site_iter] << 2) + (Free_Bit4[*site_iter] << 3);

           if (ret[*site_iter]>15)
            {
                    error_message = "Illegal FreeBit. [ Site_" + IntS(site_iter.GetValue()) + " Total Free_Bit > 4 ]. ";
                    ERR.ReportError(ERR_INSUFFICIENT_DATA , error_message, UTL_VOID, site_iter.GetValue(), UTL_VOID);
            }
            else ret[*site_iter] = 0;
        }
        return ret;
    }

    void CID_Write::make_chipid96(IntM free_bitx,StringM& cid_fusex)
    {
        Sites    SavedSites = ActiveSites;
        SiteIter site_iter  = SavedSites.Begin();
        IntM     free;
        IntS     lot_dummy  = 0;
        IntS     crc_code   = 0;
        IntS1D   chipid(6);
        int      i,j,k;
        StringS  crcid_bin;
        IntS     sum;
        IntS     crcid;
        IntS     rev;
        IntS     crcode;
        IntS     fmt;
        StringS  cid_f_hcode;
        StringS  cid_f_bcode;
        StringS  cid_f_bcode2;
        StringS  crc_hcode;
        StringS  crc_bcode;
        StringS  lotno1x;
        StringS  lotno1;
        StringS  wafno1;
//        ostringstream  cmt_text;
        IntM     xaxis  = TestProg.GetWaferXCoord();
        IntM     yaxis  = TestProg.GetWaferYCoord();
        BoolS    prober_chk = IsStartedByProber();

        if (prober_chk)
        {
            lotno1 = TestProg.GetLotIdentifier();
//          wafno1 = TestProg.GetWaferIdentifier();
            const StringS  &user_text = TestProg.GetLotInfo("UserText");
            int  pos0 = 0;
            int  wafno_chk=0; 
            for (i=0; i<3; i++,pos0++)
            {
               if ((pos0 = user_text.Find(";", pos0))<0)
               {
                  wafno_chk = 1;
                  break;
               }
            }
            if (wafno_chk == 0)
            {  
               int  pos1 = user_text.Find(";", pos0);
               if (pos1 > 0) {
                   wafno1 = user_text.Substring(pos0, pos1 - pos0);
               } 
               else
               {
                   ERR.ReportError(ERR_INVALID_PARAMETER, "No Wafer NO.", UTL_VOID, NO_SITES, UTL_VOID);
                   wafno1 = "00";
               }

            }
//          xaxis  = TestProg.GetWaferXCoord();
//          yaxis  = TestProg.GetWaferYCoord();
        }
        else
        {
            if (Device_Type == Type_96bitA)
            {
                lotno1x = "T12341234";
                lotno1  = lotno1x.Substring(0,LotNo_Chr);
            }
            else
            {
                lotno1="T1234";
            }
            wafno1="05";
            for (site_iter.Begin(); !site_iter.End(); site_iter++)
            {
                xaxis[*site_iter]=16+site_iter.GetValue();
                yaxis[*site_iter]=1;
            }
        }

        for (site_iter.Begin(); !site_iter.End(); site_iter++)
        {
           cout << endl;
           cout << site_iter << endl;
           cout << "X-axis=" << xaxis[*site_iter] << "\nY-axis=" << yaxis[*site_iter] << endl;
//           cmt_text << endl;
//           cmt_text << site_iter << endl;
//           cmt_text << "X-axis=" << xaxis[*site_iter] << "\nY-axis=" << yaxis[*site_iter] << endl;
//           DLOG.DebugText(cmt_text.str().c_str());
//           cmt_text.str("");

           IntS1D  alphac(9);
           
           for (i=0; i<LotNo_Chr; i++)
           {
               for (j=0; j<43; j++)
               {
                   if (lotno1.Substring(i,1) == asciic[j] )
                   {
                       alphac[i]=j+0x10;
                       continue;
                   } 
               }
           }
           if (Device_Type == Type_96bitB)  fmt   =0;  // LINE : 200mm   ="0"
           else                             fmt   =1;  // LINE : 300mm   ="1"
           if      ( Revision == Rev_00) rev=0;
           else if ( Revision == Rev_01) rev=1;
           else if ( Revision == Rev_10) rev=2;
           else if ( Revision == Rev_11) rev=3;
           
           if      (CR_Factory == Ooita)     crcode = 0x01;
           else if (CR_Factory == Yokkaichi) crcode = 0x02;
           else if (CR_Factory == Iwashiba)  crcode = 0x03;
           else if (CR_Factory == AMC)       crcode = 0x04;
           else if (CR_Factory == ASPLA)     crcode = 0x05;
           else if (CR_Factory == NSM)       crcode = 0x06;
           else if (CR_Factory == SEC)       crcode = 0x07;
           else if (CR_Factory == TSMC)      crcode = 0x08;
           else if (CR_Factory == Toubu)     crcode = 0x21;

           free[*site_iter] = free_bitx[*site_iter];
           lot_dummy        = 0;
           crc_code         = 0;

          // Chip ID [95:80] CRC
           chipid[5]  = 0;
           chipid[5] |= (free[*site_iter]  << 4)  & 0x00F0;
           chipid[5] |= (yaxis[*site_iter] >> 4)  & 0x000F;

          // Chip ID [79:64]
           chipid[4]  = 0;
           chipid[4]  = (yaxis[*site_iter] << 12) & 0xF000;
           chipid[4] |= (xaxis[*site_iter] << 4)  & 0x0FF0;
           chipid[4] |= (atoi(wafno1)>> 1)        & 0x000F;

           if (Device_Type == Type_96bitB)
           {
            // LINE : 200mm
            // Chip ID [63:48]
               chipid[3]  = 0;
               chipid[3]  = (atoi(wafno1)<< 15)   & 0x8000;
               chipid[3] |= (alphac[4] << 9)      & 0x7E00;
               chipid[3] |= (alphac[3] << 3)      & 0x01F8;
               chipid[3] |= (alphac[2] >> 3)      & 0x0007;

            // Chip ID [48:32]
               chipid[2]  = 0;
               chipid[2]  = (alphac[2] << 13)     & 0xE000;
               chipid[2] |= (alphac[1] << 7)      & 0x1F80;
               chipid[2] |= (alphac[0] << 1)      & 0x007E;
               chipid[2] |= lot_dummy             & 0x0001;

            // Chip ID [31:16]
               chipid[1]  = 0;
               chipid[1]  = lot_dummy             & 0xFFFF;

            // Chip ID [15:0]
               chipid[0]  = 0;
               chipid[0]  = (lot_dummy << 9)      & 0xFE00;
               chipid[0] |= (crcode  << 3)        & 0x01F8;
               chipid[0] |= (rev << 1)            & 0x0006;
               chipid[0] |= fmt                   & 0x0001;
           }
           else
           {
             // LINE : 300mm
             // Chip ID [63:48]
                chipid[3]  = 0;
                chipid[3]  = (atoi(wafno1)<< 15)  & 0x8000;
                chipid[3] |= (alphac[8] << 9)     & 0x7E00;
                chipid[3] |= (alphac[7] << 3)     & 0x01F8;
                chipid[3] |= (alphac[6] >> 3)     & 0x0007;

             // Chip ID [48:32]
                chipid[2]  = 0;
                chipid[2]  = (alphac[6] << 13)    & 0xE000;
                chipid[2] |= (alphac[5] << 7)     & 0x1F80;
                chipid[2] |= (alphac[4] << 1)     & 0x007E;
                chipid[2] |= (alphac[3] >> 5)     & 0x0001;

             // Chip ID [31:16]
                chipid[1]  = 0;
                chipid[1]  = (alphac[3] << 11)    & 0xF800;
                chipid[1] |= (alphac[2] << 5)     & 0x07E0;
                chipid[1] |= (alphac[1] >> 1)     & 0x001F;

             // Chip ID [15:0]
                chipid[0]  = 0;
                chipid[0]  = (alphac[1] << 15)    & 0x8000;
                chipid[0] |= (alphac[0] << 9)     & 0x7E00;
                chipid[0] |= (crcode    << 3)     & 0x01F8;
                chipid[0] |= (rev << 1)           & 0x0006;
                chipid[0] |= fmt                  & 0x0001;
           }
           cid_f_hcode = "";
           cid_f_bcode = "";

           for (k=5; k>=0; k--)
           {
               for(i=0;i<4;i++){
                   j=(chipid[k]>>((3-i)*4)) & 0xF;
                   cid_f_hcode += StringS(hexcode[j]);
                   cid_f_bcode += StringS(bincode[j]);
               }
           }

           if (CRC_SW) {
               int goukei = 0;
               crc_hcode = "";
               crc_bcode = "";
               for (j=7; j>=0; j--)
               {
                   sum=0;
                   crcid=0;
                   for (i=0; i<88; i++)
                   {
                       if ((cid_f_bcode.Substring(8+i,1)=="1")&&(refcrc96[j].Substring(i,1)=="1")) sum++;
                   }
                   if ((sum%2) == 1)
                   {
                         crcid_bin += "1";
                         goukei += 1<<j;
                   }
                   else  crcid_bin += "0";
               }
               for(i=0;i<2;i++)
               {
                   j= (goukei >>((1-i)*4)) & 0xF;
                   crc_hcode += StringS(hexcode[j]);
                   crc_bcode += StringS(bincode[j]);
               }
               cid_f_hcode = cid_f_hcode.Replace(0,2,crc_hcode);
               cid_f_bcode = cid_f_bcode.Replace(0,8,crc_bcode);
            }

            if (!eFuse_SW) cid_fusex[*site_iter] = cid_f_hcode;
            else
            {
                if (!Data_reverse_SW) cid_fusex[*site_iter] = cid_f_bcode;
                else
                 {
                     cid_f_bcode2="";
                     for ( i=1; i<= cid_f_bcode.Length(); i++)
                     {
                         cid_f_bcode2 += cid_f_bcode.Substring((cid_f_bcode.Length())-i,1);
                     }
                     cid_fusex[*site_iter] = cid_f_bcode2;
                 }
            }

            if (!Dummy_Write_SW && !prober_chk)
            {
                if (Device_Type == Type_96bitB) lotno1 = "00000";
                else
                {
                    lotno1x = "000000000";
                    lotno1  = lotno1x.Substring(0,LotNo_Chr);
                }   
                wafno1 = "00";
                xaxis = 0;
                yaxis = 0;
                crc_hcode   = "00";
                crc_bcode   = "00000000";
                cid_f_hcode = "000000000000000000000000";
                cid_f_bcode = "000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000";
                if (eFuse_SW) cid_fusex[*site_iter] = "000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000";
                else          cid_fusex[*site_iter] = "000000000000000000000000";
            }

            if (Log_Disp_SW)
            {

                cout << resetiosflags(ios::hex);
                cout << endl;
                cout << "************************************************" << endl;
                cout << "Lot No.=" << lotno1 << ", Waf.No.=" << wafno1;
                cout << ", X=" <<  xaxis[*site_iter] << ", Y=" << yaxis[*site_iter] << endl;
                cout << "CRC Code =" << crc_hcode << endl;

                if (eFuse_SW) cout << "CRC Code =" << crc_bcode << endl;
                cout << "Chip ID =" << cid_f_hcode << endl;

                if (eFuse_SW) cout << "Chip ID =" << cid_f_bcode << endl;
                cout << "Fuse Data :" << cid_fusex[*site_iter] << endl;
                cout << "************************************************" << endl;
            }
 
        } //for (site_iter) end
    }

    void CID_Write::make_chipid64(IntM free_bitx,StringM& cid_fusex)
    {
        Sites    SavedSites = ActiveSites;
        SiteIter site_iter  = SavedSites.Begin();
        IntM     free;
        IntS     lot_dummy  = 0;
        IntS     crc_code   = 0;
        IntS1D   chipid(6);
        int      i,j,k;
        StringS  crcid_bin;
        IntS     sum;
        IntS     crcid;
        IntS     rev;
        IntS     crcode;
        IntS     fmt;
        StringS  cid_f_hcode;
        StringS  cid_f_bcode;
        StringS  cid_f_bcode2;
        StringS  crc_hcode;
        StringS  crc_bcode;
        StringS  lotno1x;
        StringS  lotno1;
        StringS  wafno1;
        IntM     xaxis  = TestProg.GetWaferXCoord();
        IntM     yaxis  = TestProg.GetWaferYCoord();
        BoolS    prober_chk = IsStartedByProber();

        if (prober_chk)
        {
            lotno1 = TestProg.GetLotIdentifier();
            wafno1 = TestProg.GetWaferIdentifier();
//          xaxis  = TestProg.GetWaferXCoord();
//          yaxis  = TestProg.GetWaferYCoord();
        }
        else
        {
            lotno1 = "T1234";
            wafno1 = "05";
            for (site_iter.Begin(); !site_iter.End(); site_iter++)
            {
                xaxis[*site_iter]=16+site_iter.GetValue();
                yaxis[*site_iter]=1;
            }
        }

        for (site_iter.Begin(); !site_iter.End(); site_iter++)
        {
           cout << endl;
           cout << site_iter << endl;
           cout << "X-axis=" << xaxis[*site_iter] << "\nY-axis=" << yaxis[*site_iter] << endl;

           IntS1D  alphac(5);
           
           for (i=0; i<5; i++)
           {
               for(j=0; j<43; j++){
                   if (lotno1.Substring(i,1) == asciic[j])
                   {
                       alphac[i]=j+0x10;
                       continue;
                   } 
               }
           }
           fmt   =0;  // LINE : 200mm   ="0"
           if      ( Revision == Rev_00) rev=0;
           else if ( Revision == Rev_01) rev=1;
           else if ( Revision == Rev_10) rev=2;
           else if ( Revision == Rev_11) rev=3;
           
           if      (CR_Factory == Ooita)     crcode = 0x01;
           else if (CR_Factory == Yokkaichi) crcode = 0x02;
           else if (CR_Factory == Iwashiba)  crcode = 0x03;
           else if (CR_Factory == AMC)       crcode = 0x04;
           else if (CR_Factory == ASPLA)     crcode = 0x05;
           else if (CR_Factory == NSM)       crcode = 0x06;
           else if (CR_Factory == SEC)       crcode = 0x07;
           else if (CR_Factory == TSMC)      crcode = 0x08;
           else if (CR_Factory == Toubu)     crcode = 0x21;

           free[*site_iter] = free_bitx[*site_iter];
           lot_dummy        = 0;
           crc_code         = 0;

          // Chip ID [63:48]
           chipid[3]  = 0;
           chipid[3] |= (free[*site_iter]  << 4)  & 0x00F0;
           chipid[3] |= (yaxis[*site_iter] >> 4)  & 0x000F;

          // Chip ID [47:32]
           chipid[2]  = 0;
           chipid[2]  = (yaxis[*site_iter] << 12) & 0xF000;
           chipid[2] |= (xaxis[*site_iter] << 4)  & 0x0FF0;
           chipid[2] |= (atoi(wafno1)      >> 1)  & 0x000F;

          // Chip ID [31:16]
           chipid[1]  = 0;
           chipid[1]  = (atoi(wafno1)<< 15)   & 0x8000;
           chipid[1] |= (alphac[4]  << 11)    & 0x7800;
           chipid[1] |= (alphac[3]  << 7)     & 0x0780;
           chipid[1] |= (alphac[2]  << 3)     & 0x0078;
           chipid[1] |= (alphac[1]  >> 1)     & 0x0007;

          // Chip ID [15:0]
           chipid[0]  = 0;
           chipid[0] |= (alphac[1] << 15)     & 0x8000;
           chipid[0] |= (alphac[0] << 9)      & 0x7800;
           chipid[0] |= (crcode    << 3)      & 0x01F8;
           chipid[0] |= (rev       << 1)      & 0x0006;
           chipid[0] |= fmt                   & 0x0001;

           cid_f_hcode = "";
           cid_f_bcode = "";

           for (k=3; k>=0; k--)
           {
               for(i=0;i<4;i++){
                   j=(chipid[k]>>((3-i)*4)) & 0xF;
                   cid_f_hcode += StringS(hexcode[j]);
                   cid_f_bcode += StringS(bincode[j]);
               }
           }

           if (CRC_SW) {
               int goukei = 0;
               crc_hcode = "";
               crc_bcode = "";
               for (j=7; j>=0; j--)
               {
                   sum=0;
                   crcid=0;
                   for (i=0; i<56; i++)
                   {
                       if ((cid_f_bcode.Substring(8+i,1)=="1")&&(refcrc64[j].Substring(i,1)=="1")) sum++;
                   }
                   if ((sum%2) == 1)
                   {
                         crcid_bin += "1";
                         goukei += 1<<j;
                   }
                   else  crcid_bin += "0";
               }
               for(i=0;i<2;i++)
               {
                   j= (goukei >>((1-i)*4)) & 0xF;
                   crc_hcode += StringS(hexcode[j]);
                   crc_bcode += StringS(bincode[j]);
               }
               cid_f_hcode = cid_f_hcode.Replace(0,2,crc_hcode);
               cid_f_bcode = cid_f_bcode.Replace(0,8,crc_bcode);
            }

            if (!eFuse_SW) cid_fusex[*site_iter] = cid_f_hcode;
            else
            {
                if (!Data_reverse_SW) cid_fusex[*site_iter] = cid_f_bcode;
                else
                 {
                     cid_f_bcode2="";
                     for ( i=1; i<= cid_f_bcode.Length(); i++)
                     {
                         cid_f_bcode2 += cid_f_bcode.Substring((cid_f_bcode.Length())-i,1);
                     }
                     cid_fusex[*site_iter] = cid_f_bcode2;
                 }
            }

            if (!Dummy_Write_SW && !prober_chk)
            {
                lotno1 = "00000";
                wafno1 = "00";
                xaxis  = 0;
                yaxis  = 0;
                crc_hcode   = "00";
                crc_bcode   = "00000000";
                cid_f_hcode = "0000000000000000";
                cid_f_bcode = "0000000000000000000000000000000000000000000000000000000000000000";
                if (eFuse_SW) cid_fusex[*site_iter] = "0000000000000000000000000000000000000000000000000000000000000000";
                else          cid_fusex[*site_iter] = "0000000000000000";
            }


            if (Log_Disp_SW)
            {
                cout << resetiosflags(ios::hex);
                cout << endl;
                cout << "************************************************" << endl;
                cout << "Lot No.=" << lotno1 << ", Waf.No.=" << wafno1;
                cout << ", X=" <<  xaxis[*site_iter] << ", Y=" << yaxis[*site_iter] << endl;
                cout << "CRC Code =" << crc_hcode << endl;

                if (eFuse_SW) cout << "CRC Code =" << crc_bcode << endl;
                cout << "Chip ID =" << cid_f_hcode << endl;

                if (eFuse_SW) cout << "Chip ID =" << cid_f_bcode << endl;
                cout << "Fuse Data :" << cid_fusex[*site_iter] << endl;
                cout << "************************************************" << endl;
            }

        } //for (site_iter) end
    }

    BoolS CID_Write::IsStartedByProber() 
    { 
        OpVar  StartedByProber = OpVar::Find("StartedByProber"); 
        if (StartedByProber != UTL_VOID) 
        { 
            const Expression expr = StartedByProber.GetContent(); 
            if (expr.GetType() == SV_BOOL) 
            { 
                return expr.GetBoolValue().AllNotEqual(false); 
            } 
        } 
        return false; 
    } 

    CID_Write *CID_Write::ParamPtr;

    CID_Write::CID_Write()
    {
        StringS text_field;

        AddOutputParameter(cid_fuse, "cid_fuse");
        SetParameterAttribute("cid_fuse","parameter-group","Output Data" );

        AddInputParameter(Free_Bit1, "Free_Bit1");
        SetParameterAttribute("Free_Bit1","parameter-group","Write Data" );

        AddInputParameter(Free_Bit2, "Free_Bit2");
        SetParameterAttribute("Free_Bit2","parameter-group","Write Data" );

        AddInputParameter(Free_Bit3, "Free_Bit3");
        SetParameterAttribute("Free_Bit3","parameter-group","Write Data" );

        AddInputParameter(Free_Bit4, "Free_Bit4");
        SetParameterAttribute("Free_Bit4","parameter-group","Write Data" );

        AddInputParameter(Device_Type, "Device_Type","ChipID_DeviceType:Type_96bitA");
        SetParameterAttribute("Device_Type","parameter-group","CID_Setup" );

        AddInputParameter(Revision, "Revision","ChipID_Revision:Rev_00");
        SetParameterAttribute("Revision","parameter-group","CID_Setup" );

        AddInputParameter(CR_Factory, "CR_Factory","ChipID_CR:TSMC");
        SetParameterAttribute("CR_Factory","parameter-group","CID_Setup" );

        AddInputParameter(LotNo_Chr, "LotNo_Chr");
        SetParameterAttribute("LotNo_Chr","parameter-group","CID_Setup" );

        AddInputParameter(CRC_SW, "CRC_SW", "FALSE");
        SetParameterAttribute("CRC_SW","parameter-group","CID_Setup" );

        AddInputParameter(eFuse_SW, "eFuse_SW", "TRUE");
        SetParameterAttribute("eFuse_SW","parameter-group","CID_Setup" );

        AddInputParameter(Data_reverse_SW, "Data_reverse_SW", "FALSE");
        SetParameterAttribute("Data_reverse_SW","parameter-group","CID_Setup" );

        AddInputParameter(Dummy_Write_SW, "Dummy_Write_SW", "FALSE");
        SetParameterAttribute("Dummy_Write_SW","parameter-group","CID_Setup" );

        AddInputParameter(MinorID, "MinorID");
        text_field = "Minor ID used in datalog test ID calculation.";
        SetParameterAttribute("MinorID", "tooltip", text_field);
       SetParameterAttribute("MinorID","parameter-group","CID_Setup" );

        AddInputParameter(Log_Disp_SW, "Log_Disp_SW", "FALSE");
        SetParameterAttribute("Log_Disp_SW","parameter-group","Log Mode" );

        // register breakpoints
        AddLocalBreakpoint("AfterSetup");
        AddLocalBreakpoint("AfterTest");

        // Concurrent test setup
        SetNumPhases (3);
    }

} // namespace TSB

