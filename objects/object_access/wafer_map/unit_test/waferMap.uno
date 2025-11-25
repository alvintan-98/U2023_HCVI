Unison:SyntaxRevision1909.3;

__PinType InputPin {
    __Type = DigitalPin;
}
__AdapterBoard BinBoard {
    __MaxSite = 16;
}
__OperatorVariable MaxHardwareBin {
    __Comment = "Maximum number of hardware bins the handler supports.";
    __Expression = __Expression { __String = "257"; }
    __UserMode = Production;
}
__OperatorVariable RandomBinning {
    __Comment = "FALSE = Bin result is set by SitenConstBin, which is set to ConstantBin.";
    __Expression = __Expression { __String = "TRUE"; }
    __UserMode = Production;
}
__OperatorVariable Site1ConstBin {
    __Comment = "Constant Bin Code for Site 1, used when RandomBinning = FALSE.";
    __Expression = __Expression { __String = "0"; }
    __UserMode = Production;
}
__OperatorVariable Site8ConstBin {
    __Comment = "Constant Bin Code for Site 8, used when RandomBinning = FALSE.";
    __Expression = __Expression { __String = "7"; }
    __UserMode = Production;
}
__OperatorVariable Site2ConstBin {
    __Comment = "Constant Bin Code for Site 2, used when RandomBinning = FALSE.";
    __Expression = __Expression { __String = "1"; }
    __UserMode = Production;
}
__OperatorVariable Site9ConstBin {
    __Comment = "Constant Bin Code for Site 9, used when RandomBinning = FALSE.";
    __Expression = __Expression { __String = "8"; }
    __UserMode = Production;
}
__OperatorVariable Site3ConstBin {
    __Comment = "Constant Bin Code for Site 3, used when RandomBinning = FALSE.";
    __Expression = __Expression { __String = "2"; }
    __UserMode = Production;
}
__OperatorVariable Site4ConstBin {
    __Comment = "Constant Bin Code for Site 4, used when RandomBinning = FALSE.";
    __Expression = __Expression { __String = "3"; }
    __UserMode = Production;
}
__OperatorVariable Site5ConstBin {
    __Comment = "Constant Bin Code for Site 5, used when RandomBinning = FALSE.";
    __Expression = __Expression { __String = "4"; }
    __UserMode = Production;
}
__OperatorVariable Site6ConstBin {
    __Comment = "Constant Bin Code for Site 6, used when RandomBinning = FALSE.";
    __Expression = __Expression { __String = "5"; }
    __UserMode = Production;
}
__OperatorVariable Site7ConstBin {
    __Comment = "Constant Bin Code for Site 7, used when RandomBinning = FALSE.";
    __Expression = __Expression { __String = "6"; }
    __UserMode = Production;
}
__OperatorVariable Site10ConstBin {
    __Comment = "Constant Bin Code for Site 10, used when RandomBinning = FALSE.";
    __Expression = __Expression { __String = "9"; }
    __UserMode = Production;
}
__OperatorVariable Site11ConstBin {
    __Comment = "Constant Bin Code for Site 11, used when RandomBinning = FALSE.";
    __Expression = __Expression { __String = "10"; }
    __UserMode = Production;
}
__OperatorVariable Site12ConstBin {
    __Comment = "Constant Bin Code for Site 12, used when RandomBinning = FALSE.";
    __Expression = __Expression { __String = "11"; }
    __UserMode = Production;
}
__OperatorVariable Site13ConstBin {
    __Comment = "Constant Bin Code for Site 13, used when RandomBinning = FALSE.";
    __Expression = __Expression { __String = "12"; }
    __UserMode = Production;
}
__OperatorVariable Site14ConstBin {
    __Comment = "Constant Bin Code for Site 14, used when RandomBinning = FALSE.";
    __Expression = __Expression { __String = "13"; }
    __UserMode = Production;
}
__OperatorVariable Site15ConstBin {
    __Comment = "Constant Bin Code for Site 15, used when RandomBinning = FALSE.";
    __Expression = __Expression { __String = "14"; }
    __UserMode = Production;
}
__OperatorVariable Site16ConstBin {
    __Comment = "Constant Bin Code for Site 16, used when RandomBinning = FALSE.";
    __Expression = __Expression { __String = "15"; }
    __UserMode = Production;
}
__Spec BinSpec {
    __Category BinCat1 {
        BinSelected = "Site(fmod(fabs(rand()),MaxHardwareBin),fmod(fabs(rand()),MaxHardwareBin),fmod(fabs(rand()),MaxHardwareBin),fmod(fabs(rand()),MaxHardwareBin),fmod(fabs(rand()),MaxHardwareBin),fmod(fabs(rand()),MaxHardwareBin),fmod(fabs(rand()),MaxHardwareBin),fmod(fabs(rand()),MaxHardwareBin),fmod(fabs(rand()),MaxHardwareBin),fmod(fabs(rand()),MaxHardwareBin),fmod(fabs(rand()),MaxHardwareBin),fmod(fabs(rand()),MaxHardwareBin),fmod(fabs(rand()),MaxHardwareBin),fmod(fabs(rand()),MaxHardwareBin),fmod(fabs(rand()),MaxHardwareBin),fmod(fabs(rand()),MaxHardwareBin))";
        ConstantBin = "Site(Site1ConstBin,Site2ConstBin,Site3ConstBin,Site4ConstBin,Site5ConstBin,Site6ConstBin,Site7ConstBin,Site8ConstBin,Site9ConstBin,Site10ConstBin,Site11ConstBin,Site12ConstBin,Site13ConstBin,Site14ConstBin,Site15ConstBin,Site16ConstBin)";
    }
    __ParamGlobals {
            BinSelected { __Type = SCALAR; }
            ConstantBin { __Type = SCALAR; }
    }
}
__Mask BinMask {
    BinSelected = Meas;
    ConstantBin = Typ;
}
__Bin BIN_57 {
    __Number = 57;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 7;
}
__Bin BIN_50 {
    __Number = 50;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 0;
}
__Bin BIN_58 {
    __Number = 58;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 8;
}
__Bin BIN_51 {
    __Number = 51;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 1;
}
__Bin BIN_59 {
    __Number = 59;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 9;
}
__Bin BIN_52 {
    __Number = 52;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin BIN_60 {
    __Number = 60;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 0;
}
__Bin BIN_67 {
    __Number = 67;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 7;
}
__Bin BIN_61 {
    __Number = 61;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 1;
}
__Bin BIN_68 {
    __Number = 68;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 8;
}
__Bin BIN_62 {
    __Number = 62;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin BIN_69 {
    __Number = 69;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 9;
}
__Bin BIN_63 {
    __Number = 63;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 3;
}
__Bin BIN_64 {
    __Number = 64;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 4;
}
__Bin BIN_65 {
    __Number = 65;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 5;
}
__Bin BIN_66 {
    __Number = 66;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 6;
}
__Bin BIN_70 {
    __Number = 70;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 0;
}
__Bin BIN_77 {
    __Number = 77;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 7;
}
__Bin BIN_00 {
    __Number = 0;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 0;
}
__Bin BIN_07 {
    __Number = 7;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 7;
}
__Bin BIN_71 {
    __Number = 71;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 1;
}
__Bin BIN_78 {
    __Number = 78;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 8;
}
__Bin BIN_01 {
    __Number = 1;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 1;
}
__Bin BIN_08 {
    __Number = 8;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 8;
}
__Bin BIN_72 {
    __Number = 72;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin BIN_79 {
    __Number = 79;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 9;
}
__Bin BIN_02 {
    __Number = 2;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin BIN_09 {
    __Number = 9;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 9;
}
__Bin BIN_73 {
    __Number = 73;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 3;
}
__Bin BIN_03 {
    __Number = 3;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 3;
}
__Bin BIN_74 {
    __Number = 74;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 4;
}
__Bin BIN_04 {
    __Number = 4;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 4;
}
__Bin BIN_75 {
    __Number = 75;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 5;
}
__Bin BIN_05 {
    __Number = 5;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 5;
}
__Bin BIN_76 {
    __Number = 76;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 6;
}
__Bin BIN_06 {
    __Number = 6;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 6;
}
__Bin BIN_80 {
    __Number = 80;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 0;
}
__Bin BIN_87 {
    __Number = 87;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 7;
}
__Bin BIN_10 {
    __Number = 10;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 0;
}
__Bin BIN_17 {
    __Number = 17;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 7;
}
__Bin BIN_81 {
    __Number = 81;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 1;
}
__Bin BIN_88 {
    __Number = 88;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 8;
}
__Bin BIN_11 {
    __Number = 11;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 1;
}
__Bin BIN_18 {
    __Number = 18;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 8;
}
__Bin BIN_82 {
    __Number = 82;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin BIN_89 {
    __Number = 89;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 9;
}
__Bin BIN_12 {
    __Number = 12;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin BIN_19 {
    __Number = 19;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 9;
}
__Bin BIN_83 {
    __Number = 83;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 3;
}
__Bin BIN_13 {
    __Number = 13;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 3;
}
__Bin BIN_84 {
    __Number = 84;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 4;
}
__Bin BIN_14 {
    __Number = 14;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 4;
}
__Bin BIN_85 {
    __Number = 85;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 5;
}
__Bin BIN_15 {
    __Number = 15;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 5;
}
__Bin BIN_86 {
    __Number = 86;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 6;
}
__Bin BIN_16 {
    __Number = 16;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 6;
}
__Bin BIN_90 {
    __Number = 90;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 0;
}
__Bin BIN_97 {
    __Number = 97;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 7;
}
__Bin BIN_20 {
    __Number = 20;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 0;
}
__Bin BIN_27 {
    __Number = 27;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 7;
}
__Bin BIN_91 {
    __Number = 91;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 1;
}
__Bin BIN_98 {
    __Number = 98;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 8;
}
__Bin BIN_21 {
    __Number = 21;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 1;
}
__Bin BIN_28 {
    __Number = 28;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 8;
}
__Bin BIN_92 {
    __Number = 92;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin BIN_99 {
    __Number = 99;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 9;
}
__Bin BIN_22 {
    __Number = 22;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin BIN_29 {
    __Number = 29;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 9;
}
__Bin BIN_93 {
    __Number = 93;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 3;
}
__Bin BIN_23 {
    __Number = 23;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 3;
}
__Bin BIN_94 {
    __Number = 94;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 4;
}
__Bin BIN_24 {
    __Number = 24;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 4;
}
__Bin BIN_95 {
    __Number = 95;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 5;
}
__Bin BIN_25 {
    __Number = 25;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 5;
}
__Bin BIN_96 {
    __Number = 96;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 6;
}
__Bin BIN_26 {
    __Number = 26;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 6;
}
__Bin BIN_100 {
    __Number = 100;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 0;
}
__Bin BIN_107 {
    __Number = 107;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 7;
}
__Bin BIN_170 {
    __Number = 170;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 0;
}
__Bin BIN_177 {
    __Number = 177;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 7;
}
__Bin BIN_101 {
    __Number = 101;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 1;
}
__Bin BIN_108 {
    __Number = 108;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 8;
}
__Bin BIN_171 {
    __Number = 171;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 1;
}
__Bin BIN_178 {
    __Number = 178;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 8;
}
__Bin BIN_102 {
    __Number = 102;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin BIN_109 {
    __Number = 109;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 9;
}
__Bin BIN_172 {
    __Number = 172;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin BIN_179 {
    __Number = 179;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 9;
}
__Bin BIN_103 {
    __Number = 103;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 3;
}
__Bin BIN_173 {
    __Number = 173;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 3;
}
__Bin BIN_104 {
    __Number = 104;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 4;
}
__Bin BIN_174 {
    __Number = 174;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 4;
}
__Bin BIN_105 {
    __Number = 105;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 5;
}
__Bin BIN_175 {
    __Number = 175;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 5;
}
__Bin BIN_106 {
    __Number = 106;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 6;
}
__Bin BIN_176 {
    __Number = 176;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 6;
}
__Bin BIN_110 {
    __Number = 110;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 0;
}
__Bin BIN_117 {
    __Number = 117;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 7;
}
__Bin BIN_180 {
    __Number = 180;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 0;
}
__Bin BIN_187 {
    __Number = 187;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 7;
}
__Bin BIN_111 {
    __Number = 111;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 1;
}
__Bin BIN_118 {
    __Number = 118;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 8;
}
__Bin BIN_181 {
    __Number = 181;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 1;
}
__Bin BIN_188 {
    __Number = 188;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 8;
}
__Bin BIN_112 {
    __Number = 112;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin BIN_119 {
    __Number = 119;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 9;
}
__Bin BIN_182 {
    __Number = 182;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin BIN_189 {
    __Number = 189;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 9;
}
__Bin BIN_113 {
    __Number = 113;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 3;
}
__Bin BIN_183 {
    __Number = 183;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 3;
}
__Bin BIN_114 {
    __Number = 114;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 4;
}
__Bin BIN_184 {
    __Number = 184;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 4;
}
__Bin BIN_115 {
    __Number = 115;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 5;
}
__Bin BIN_185 {
    __Number = 185;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 5;
}
__Bin BIN_116 {
    __Number = 116;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 6;
}
__Bin BIN_186 {
    __Number = 186;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 6;
}
__Bin BIN_120 {
    __Number = 120;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 0;
}
__Bin BIN_127 {
    __Number = 127;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 7;
}
__Bin BIN_190 {
    __Number = 190;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 0;
}
__Bin BIN_197 {
    __Number = 197;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 7;
}
__Bin BIN_121 {
    __Number = 121;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 1;
}
__Bin BIN_128 {
    __Number = 128;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 8;
}
__Bin BIN_191 {
    __Number = 191;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 1;
}
__Bin BIN_198 {
    __Number = 198;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 8;
}
__Bin BIN_122 {
    __Number = 122;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin BIN_129 {
    __Number = 129;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 9;
}
__Bin BIN_192 {
    __Number = 192;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin BIN_199 {
    __Number = 199;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 9;
}
__Bin BIN_123 {
    __Number = 123;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 3;
}
__Bin BIN_193 {
    __Number = 193;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 3;
}
__Bin BIN_124 {
    __Number = 124;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 4;
}
__Bin BIN_194 {
    __Number = 194;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 4;
}
__Bin BIN_125 {
    __Number = 125;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 5;
}
__Bin BIN_195 {
    __Number = 195;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 5;
}
__Bin BIN_126 {
    __Number = 126;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 6;
}
__Bin BIN_196 {
    __Number = 196;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 6;
}
__Bin BIN_130 {
    __Number = 130;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 0;
}
__Bin BIN_137 {
    __Number = 137;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 7;
}
__Bin BIN_131 {
    __Number = 131;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 1;
}
__Bin BIN_138 {
    __Number = 138;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 8;
}
__Bin BIN_132 {
    __Number = 132;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin BIN_139 {
    __Number = 139;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 9;
}
__Bin BIN_133 {
    __Number = 133;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 3;
}
__Bin BIN_134 {
    __Number = 134;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 4;
}
__Bin BIN_135 {
    __Number = 135;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 5;
}
__Bin BIN_136 {
    __Number = 136;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 6;
}
__Bin BIN_140 {
    __Number = 140;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 0;
}
__Bin BIN_147 {
    __Number = 147;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 7;
}
__Bin BIN_141 {
    __Number = 141;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 1;
}
__Bin BIN_148 {
    __Number = 148;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 8;
}
__Bin BIN_142 {
    __Number = 142;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin BIN_149 {
    __Number = 149;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 9;
}
__Bin BIN_143 {
    __Number = 143;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 3;
}
__Bin BIN_144 {
    __Number = 144;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 4;
}
__Bin BIN_145 {
    __Number = 145;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 5;
}
__Bin BIN_146 {
    __Number = 146;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 6;
}
__Bin BIN_150 {
    __Number = 150;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 0;
}
__Bin BIN_157 {
    __Number = 157;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 7;
}
__Bin BIN_151 {
    __Number = 151;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 1;
}
__Bin BIN_158 {
    __Number = 158;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 8;
}
__Bin BIN_152 {
    __Number = 152;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin BIN_159 {
    __Number = 159;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 9;
}
__Bin BIN_153 {
    __Number = 153;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 3;
}
__Bin BIN_154 {
    __Number = 154;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 4;
}
__Bin BIN_155 {
    __Number = 155;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 5;
}
__Bin BIN_156 {
    __Number = 156;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 6;
}
__Bin BIN_160 {
    __Number = 160;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 0;
}
__Bin BIN_167 {
    __Number = 167;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 7;
}
__Bin BIN_161 {
    __Number = 161;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 1;
}
__Bin BIN_168 {
    __Number = 168;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 8;
}
__Bin BIN_162 {
    __Number = 162;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin BIN_169 {
    __Number = 169;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 9;
}
__Bin BIN_163 {
    __Number = 163;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 3;
}
__Bin BIN_164 {
    __Number = 164;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 4;
}
__Bin BIN_165 {
    __Number = 165;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 5;
}
__Bin BIN_166 {
    __Number = 166;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 6;
}
__Bin BIN_200 {
    __Number = 200;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 0;
}
__Bin BIN_207 {
    __Number = 207;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 7;
}
__Bin BIN_201 {
    __Number = 201;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 1;
}
__Bin BIN_208 {
    __Number = 208;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 8;
}
__Bin BIN_202 {
    __Number = 202;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin BIN_209 {
    __Number = 209;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 9;
}
__Bin BIN_203 {
    __Number = 203;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 3;
}
__Bin BIN_204 {
    __Number = 204;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 4;
}
__Bin BIN_205 {
    __Number = 205;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 5;
}
__Bin BIN_206 {
    __Number = 206;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 6;
}
__Bin BIN_210 {
    __Number = 210;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 0;
}
__Bin BIN_217 {
    __Number = 217;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 7;
}
__Bin BIN_211 {
    __Number = 211;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 1;
}
__Bin BIN_218 {
    __Number = 218;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 8;
}
__Bin BIN_212 {
    __Number = 212;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin BIN_219 {
    __Number = 219;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 9;
}
__Bin BIN_213 {
    __Number = 213;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 3;
}
__Bin BIN_214 {
    __Number = 214;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 4;
}
__Bin BIN_215 {
    __Number = 215;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 5;
}
__Bin BIN_216 {
    __Number = 216;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 6;
}
__Bin BIN_220 {
    __Number = 220;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 0;
}
__Bin BIN_227 {
    __Number = 227;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 7;
}
__Bin BIN_221 {
    __Number = 221;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 1;
}
__Bin BIN_228 {
    __Number = 228;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 8;
}
__Bin BIN_222 {
    __Number = 222;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin BIN_229 {
    __Number = 229;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 9;
}
__Bin BIN_223 {
    __Number = 223;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 3;
}
__Bin BIN_224 {
    __Number = 224;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 4;
}
__Bin BIN_225 {
    __Number = 225;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 5;
}
__Bin BIN_226 {
    __Number = 226;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 6;
}
__Bin BIN_230 {
    __Number = 230;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 0;
}
__Bin BIN_237 {
    __Number = 237;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 7;
}
__Bin BIN_231 {
    __Number = 231;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 1;
}
__Bin BIN_238 {
    __Number = 238;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 8;
}
__Bin BIN_232 {
    __Number = 232;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin BIN_239 {
    __Number = 239;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 9;
}
__Bin BIN_233 {
    __Number = 233;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 3;
}
__Bin BIN_234 {
    __Number = 234;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 4;
}
__Bin BIN_235 {
    __Number = 235;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 5;
}
__Bin BIN_236 {
    __Number = 236;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 6;
}
__Bin BIN_240 {
    __Number = 240;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 0;
}
__Bin BIN_247 {
    __Number = 247;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 7;
}
__Bin BIN_241 {
    __Number = 241;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 1;
}
__Bin BIN_248 {
    __Number = 248;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 8;
}
__Bin BIN_242 {
    __Number = 242;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin BIN_249 {
    __Number = 249;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 9;
}
__Bin BIN_243 {
    __Number = 243;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 3;
}
__Bin BIN_244 {
    __Number = 244;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 4;
}
__Bin BIN_245 {
    __Number = 245;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 5;
}
__Bin BIN_246 {
    __Number = 246;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 6;
}
__Bin BIN_250 {
    __Number = 250;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 0;
}
__Bin BIN_251 {
    __Number = 251;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 1;
}
__Bin BIN_252 {
    __Number = 252;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin BIN_253 {
    __Number = 253;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 3;
}
__Bin BIN_254 {
    __Number = 254;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 4;
}
__Bin BIN_255 {
    __Number = 255;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 5;
}
__Bin BIN_256 {
    __Number = 256;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 6;
}
__Bin BIN_30 {
    __Number = 30;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 0;
}
__Bin BIN_37 {
    __Number = 37;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 7;
}
__Bin BIN_31 {
    __Number = 31;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 1;
}
__Bin BIN_38 {
    __Number = 38;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 8;
}
__Bin BIN_32 {
    __Number = 32;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin BIN_39 {
    __Number = 39;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 9;
}
__Bin BIN_33 {
    __Number = 33;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 3;
}
__Bin BIN_34 {
    __Number = 34;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 4;
}
__Bin BIN_35 {
    __Number = 35;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 5;
}
__Bin BIN_36 {
    __Number = 36;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 6;
}
__Bin BIN_40 {
    __Number = 40;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 0;
}
__Bin BIN_47 {
    __Number = 47;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 7;
}
__Bin BIN_41 {
    __Number = 41;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 1;
}
__Bin BIN_48 {
    __Number = 48;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 8;
}
__Bin BIN_42 {
    __Number = 42;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin BIN_49 {
    __Number = 49;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 9;
}
__Bin BIN_43 {
    __Number = 43;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 3;
}
__Bin BIN_44 {
    __Number = 44;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 4;
}
__Bin BIN_45 {
    __Number = 45;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 5;
}
__Bin BIN_46 {
    __Number = 46;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 6;
}
__Bin BIN_53 {
    __Number = 53;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 3;
}
__Bin BIN_54 {
    __Number = 54;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 4;
}
__Bin BIN_55 {
    __Number = 55;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 5;
}
__Bin BIN_56 {
    __Number = 56;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 6;
}
__BinMap BinPassEvenTestBins {
    __Bin BIN_00 = 0;
    __Bin BIN_01 = 1;
    __Bin BIN_02 = 2;
    __Bin BIN_03 = 3;
    __Bin BIN_04 = 4;
    __Bin BIN_05 = 5;
    __Bin BIN_06 = 6;
    __Bin BIN_07 = 7;
    __Bin BIN_08 = 8;
    __Bin BIN_10 = 10;
    __Bin BIN_11 = 11;
    __Bin BIN_12 = 12;
    __Bin BIN_13 = 13;
    __Bin BIN_14 = 14;
    __Bin BIN_15 = 15;
    __Bin BIN_16 = 16;
    __Bin BIN_17 = 17;
    __Bin BIN_18 = 18;
    __Bin BIN_19 = 19;
    __Bin BIN_20 = 20;
    __Bin BIN_21 = 21;
    __Bin BIN_22 = 22;
    __Bin BIN_23 = 23;
    __Bin BIN_24 = 24;
    __Bin BIN_25 = 25;
    __Bin BIN_26 = 26;
    __Bin BIN_27 = 27;
    __Bin BIN_28 = 28;
    __Bin BIN_29 = 29;
    __Bin BIN_30 = 30;
    __Bin BIN_31 = 31;
    __Bin BIN_32 = 32;
    __Bin BIN_33 = 33;
    __Bin BIN_34 = 34;
    __Bin BIN_35 = 35;
    __Bin BIN_36 = 36;
    __Bin BIN_37 = 37;
    __Bin BIN_38 = 38;
    __Bin BIN_39 = 39;
    __Bin BIN_40 = 40;
    __Bin BIN_41 = 41;
    __Bin BIN_42 = 42;
    __Bin BIN_43 = 43;
    __Bin BIN_44 = 44;
    __Bin BIN_45 = 45;
    __Bin BIN_46 = 46;
    __Bin BIN_47 = 47;
    __Bin BIN_48 = 48;
    __Bin BIN_49 = 49;
    __Bin BIN_50 = 50;
    __Bin BIN_51 = 51;
    __Bin BIN_09 = 9;
    __Bin BIN_52 = 52;
    __Bin BIN_53 = 53;
    __Bin BIN_54 = 54;
    __Bin BIN_55 = 55;
    __Bin BIN_56 = 56;
    __Bin BIN_57 = 57;
    __Bin BIN_58 = 58;
    __Bin BIN_59 = 59;
    __Bin BIN_60 = 60;
    __Bin BIN_61 = 61;
    __Bin BIN_62 = 62;
    __Bin BIN_63 = 63;
    __Bin BIN_64 = 64;
    __Bin BIN_65 = 65;
    __Bin BIN_66 = 66;
    __Bin BIN_67 = 67;
    __Bin BIN_68 = 68;
    __Bin BIN_69 = 69;
    __Bin BIN_70 = 70;
    __Bin BIN_71 = 71;
    __Bin BIN_72 = 72;
    __Bin BIN_73 = 73;
    __Bin BIN_74 = 74;
    __Bin BIN_75 = 75;
    __Bin BIN_76 = 76;
    __Bin BIN_77 = 77;
    __Bin BIN_78 = 78;
    __Bin BIN_79 = 79;
    __Bin BIN_80 = 80;
    __Bin BIN_81 = 81;
    __Bin BIN_82 = 82;
    __Bin BIN_83 = 83;
    __Bin BIN_84 = 84;
    __Bin BIN_85 = 85;
    __Bin BIN_86 = 86;
    __Bin BIN_87 = 87;
    __Bin BIN_88 = 88;
    __Bin BIN_89 = 89;
    __Bin BIN_90 = 90;
    __Bin BIN_91 = 91;
    __Bin BIN_92 = 92;
    __Bin BIN_93 = 93;
    __Bin BIN_94 = 94;
    __Bin BIN_95 = 95;
    __Bin BIN_96 = 96;
    __Bin BIN_97 = 97;
    __Bin BIN_98 = 98;
    __Bin BIN_99 = 99;
    __Bin BIN_100 = 100;
    __Bin BIN_101 = 101;
    __Bin BIN_102 = 102;
    __Bin BIN_103 = 103;
    __Bin BIN_104 = 104;
    __Bin BIN_105 = 105;
    __Bin BIN_106 = 106;
    __Bin BIN_107 = 107;
    __Bin BIN_108 = 108;
    __Bin BIN_109 = 109;
    __Bin BIN_110 = 110;
    __Bin BIN_111 = 111;
    __Bin BIN_112 = 112;
    __Bin BIN_113 = 113;
    __Bin BIN_114 = 114;
    __Bin BIN_115 = 115;
    __Bin BIN_116 = 116;
    __Bin BIN_117 = 117;
    __Bin BIN_118 = 118;
    __Bin BIN_119 = 119;
    __Bin BIN_120 = 120;
    __Bin BIN_121 = 121;
    __Bin BIN_122 = 122;
    __Bin BIN_123 = 123;
    __Bin BIN_124 = 124;
    __Bin BIN_125 = 125;
    __Bin BIN_126 = 126;
    __Bin BIN_127 = 127;
    __Bin BIN_128 = 128;
    __Bin BIN_129 = 129;
    __Bin BIN_130 = 130;
    __Bin BIN_131 = 131;
    __Bin BIN_132 = 132;
    __Bin BIN_133 = 133;
    __Bin BIN_134 = 134;
    __Bin BIN_135 = 135;
    __Bin BIN_136 = 136;
    __Bin BIN_137 = 137;
    __Bin BIN_138 = 138;
    __Bin BIN_139 = 139;
    __Bin BIN_140 = 140;
    __Bin BIN_141 = 141;
    __Bin BIN_142 = 142;
    __Bin BIN_143 = 143;
    __Bin BIN_144 = 144;
    __Bin BIN_145 = 145;
    __Bin BIN_146 = 146;
    __Bin BIN_147 = 147;
    __Bin BIN_148 = 148;
    __Bin BIN_149 = 149;
    __Bin BIN_150 = 150;
    __Bin BIN_151 = 151;
    __Bin BIN_152 = 152;
    __Bin BIN_153 = 153;
    __Bin BIN_154 = 154;
    __Bin BIN_155 = 155;
    __Bin BIN_156 = 156;
    __Bin BIN_157 = 157;
    __Bin BIN_158 = 158;
    __Bin BIN_159 = 159;
    __Bin BIN_160 = 160;
    __Bin BIN_161 = 161;
    __Bin BIN_162 = 162;
    __Bin BIN_163 = 163;
    __Bin BIN_164 = 164;
    __Bin BIN_165 = 165;
    __Bin BIN_166 = 166;
    __Bin BIN_167 = 167;
    __Bin BIN_168 = 168;
    __Bin BIN_169 = 169;
    __Bin BIN_170 = 170;
    __Bin BIN_171 = 171;
    __Bin BIN_172 = 172;
    __Bin BIN_173 = 173;
    __Bin BIN_174 = 174;
    __Bin BIN_175 = 175;
    __Bin BIN_176 = 176;
    __Bin BIN_177 = 177;
    __Bin BIN_178 = 178;
    __Bin BIN_179 = 179;
    __Bin BIN_180 = 180;
    __Bin BIN_181 = 181;
    __Bin BIN_182 = 182;
    __Bin BIN_183 = 183;
    __Bin BIN_184 = 184;
    __Bin BIN_185 = 185;
    __Bin BIN_186 = 186;
    __Bin BIN_187 = 187;
    __Bin BIN_188 = 188;
    __Bin BIN_189 = 189;
    __Bin BIN_190 = 190;
    __Bin BIN_191 = 191;
    __Bin BIN_192 = 192;
    __Bin BIN_193 = 193;
    __Bin BIN_194 = 194;
    __Bin BIN_195 = 195;
    __Bin BIN_196 = 196;
    __Bin BIN_197 = 197;
    __Bin BIN_198 = 198;
    __Bin BIN_199 = 199;
    __Bin BIN_200 = 200;
    __Bin BIN_201 = 201;
    __Bin BIN_202 = 202;
    __Bin BIN_203 = 203;
    __Bin BIN_204 = 204;
    __Bin BIN_205 = 205;
    __Bin BIN_206 = 206;
    __Bin BIN_207 = 207;
    __Bin BIN_208 = 208;
    __Bin BIN_209 = 209;
    __Bin BIN_210 = 210;
    __Bin BIN_211 = 211;
    __Bin BIN_212 = 212;
    __Bin BIN_213 = 213;
    __Bin BIN_214 = 214;
    __Bin BIN_215 = 215;
    __Bin BIN_216 = 216;
    __Bin BIN_217 = 217;
    __Bin BIN_218 = 218;
    __Bin BIN_219 = 219;
    __Bin BIN_220 = 220;
    __Bin BIN_221 = 221;
    __Bin BIN_222 = 222;
    __Bin BIN_223 = 223;
    __Bin BIN_224 = 224;
    __Bin BIN_225 = 225;
    __Bin BIN_226 = 226;
    __Bin BIN_227 = 227;
    __Bin BIN_228 = 228;
    __Bin BIN_229 = 229;
    __Bin BIN_230 = 230;
    __Bin BIN_231 = 231;
    __Bin BIN_232 = 232;
    __Bin BIN_233 = 233;
    __Bin BIN_234 = 234;
    __Bin BIN_235 = 235;
    __Bin BIN_236 = 236;
    __Bin BIN_237 = 237;
    __Bin BIN_238 = 238;
    __Bin BIN_239 = 239;
    __Bin BIN_240 = 240;
    __Bin BIN_241 = 241;
    __Bin BIN_242 = 242;
    __Bin BIN_243 = 243;
    __Bin BIN_244 = 244;
    __Bin BIN_245 = 245;
    __Bin BIN_246 = 246;
    __Bin BIN_247 = 247;
    __Bin BIN_248 = 248;
    __Bin BIN_249 = 249;
    __Bin BIN_250 = 250;
    __Bin BIN_251 = 251;
    __Bin BIN_252 = 252;
    __Bin BIN_253 = 253;
    __Bin BIN_254 = 254;
    __Bin BIN_255 = 255;
    __Bin BIN_256 = 256;
    __Bin evDefaultBin = 0;
}
__WaferDescriptor WaferMapDemo {
    Diameter = __Expression { __String = "152.40mMeter"; __Type = Meter; }
    DieXLength = __Expression { __String = "9.990mMeter"; }
    DieYLength = __Expression { __String = "9.998mMeter"; }
    Orientation = Left;
    Indicator = Flat;
    NumberOfDie = 182;
    XCoord1stDie = 126;
    YCoord1stDie = 121;
    XPosition1stDie = 8;
    IncreasingXDirection = Left;
    IncreasingYDirection = Bottom;
    SaveDestination = "'${LTXHOME}/testers/${LTX_TESTER}/wafermap/${ObjName}_${LotId}_${SublotId}_${WaferId}_${DlogSetupTime}.xml'";
}
__TestProg BinInterfaceTest {
    __ParamCheck = 0;
        __OperatorVariable[0] = MaxHardwareBin;
        __OperatorVariable[1] = RandomBinning;
        __OperatorVariable[2] = Site1ConstBin;
        __OperatorVariable[3] = Site2ConstBin;
        __OperatorVariable[4] = Site3ConstBin;
        __OperatorVariable[5] = Site4ConstBin;
        __OperatorVariable[6] = Site5ConstBin;
        __OperatorVariable[7] = Site6ConstBin;
        __OperatorVariable[8] = Site7ConstBin;
        __OperatorVariable[9] = Site8ConstBin;
        __OperatorVariable[10] = Site9ConstBin;
        __OperatorVariable[11] = Site10ConstBin;
        __OperatorVariable[12] = Site11ConstBin;
        __OperatorVariable[13] = Site12ConstBin;
        __OperatorVariable[14] = Site13ConstBin;
        __OperatorVariable[15] = Site14ConstBin;
        __OperatorVariable[16] = Site15ConstBin;
        __OperatorVariable[17] = Site16ConstBin;
        __AdapterBoard = BinBoard;
        __WaferDescriptor = WaferMapDemo;
        __BinMap = BinPassEvenTestBins;
        __Mode = 0x00000000, 0x00000000, 0x80000000;
        __CollectTestSummaryInfo = __True;
        __FunctionalFails = 1;
        __IOStreamList[0] {
           __Name = "DataViewerDefault";
           __IOStreamType = DataViewIO;
           __IOStreamCode = 0x80001bff;
        }
        __IOStreamList[1] {
           __IOStreamType = DataViewIO;
           __IOStreamCode = 0x000019fb;
        }
        __LotTypeSummary = "Lot";
        __ReportSummary = "Final";
        __ShowAllExecTime = __False;
}
__Bin evDefaultBin {
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
