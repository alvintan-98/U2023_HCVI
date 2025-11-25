Unison:U1.0c:S5.3;

MTDPattern MTD_GX_API {
    DomainGroup GX_Grp {
        PeriodRatio = 5;
        Domain D_5M {
            DomainRatio = 8;
        }
        Domain D_8M {
            DomainRatio = 5;
        }
        Domain D_10M {
            DomainRatio = 4;
        }		
    }
}

Domain D_5M {
    Type Logic;
    PinList = "D0_PDPins";

    PinUsage "D0_PDDrivePins" = PD;
    PinUsage "D0_PDComparePins" = PD;

    AliasMap InputMap;
    AliasMap InputMap = "D0_PDDrivePins";
    AliasMap OutputMap = "D0_PDComparePins";

    Default WaveformTable WFT0;
	
/*
                   .--------.
                   | PinsA  |
                   | PinsB  |
                   |--------|
                   |DDDDDDDD|      
                   |01234567|      
                   +--------+
				   |   X1   |
				   +--------+
*/
$GX_API_st
                  * 00000000
                    XXXXXXXX*; <RPT 100> "0"

                  * 00000000
                    LLLLLLLL*; <RPT 100> "1"

                  * 11111111
                    HHHHHHHH*; <RPT 100> "2"

                  * 00000000
                    LLLLLLLL*; <RPT 100> "3"

                  * 01111111
                    LHHHHHHH*; <RPT 100> "4"
$LabelA
                  * 10111111
                    HLHHHHHH*; <RPT 10100> "5"

                  * 11101000
                    HHHLHLLL*; <RPT 100> "6"

                  * 11101001
                    HHHLHLLH*; <RPT 100> "7"

                  * 11001010
                    HHLLHLHL*; <RPT 100> "8"

                  * 00111101
                    LLHHHHLH*; <RPT 100> "9"

                  * 11101000
                    HHHLHLLL*; <RPT 100> "10"

                  * 01000001
                    LHLLLLLH*; <RPT 100> "11"

                  * 00100010
                    LLHLLLHL*; <RPT 100> "12"

                  * 11101010
                    HHHLHLHL*; <RPT 100> "13"

                  * 01000110
                    LHLLLHHL*; <RPT 100> "14"

                  * 11111010
                    HHHHHLHL*; <RPT 100> "15"

                  * 00000100
                    LLLLLHLL*; <RPT 100> "16"

                  * 00001110
                    LLLLHHHL*; <RPT 100> "17"

                  * 00110111
                    LLHHLHHH*; <RPT 100> "18"

                  * 00111001
                    LLHHHLLH*; <RPT 100> "19"

                  * 00000001
                    LLLLLLLH*; <RPT 100> "20"

                  * 10010010
                    HLLHLLHL*; <RPT 100> "21"

                  * 00111101
                    LLHHHHLH*; <RPT 100> "22"

                  * 00110000
                    LLHHLLLL*; <RPT 100> "23"

                  * 10100100
                    HLHLLHLL*; <RPT 100> "24"

                  * 01100000
                    LHHLLLLL*; <RPT 100> "25"

                  * 11000000
                    HHLLLLLL*; <RPT 100> "26"
					 
                  * 01111111
                    LHHHHHHH*; <RPT 100> "27"

                  * 10111111
                    HLHHHHHH*; <RPT 100> "28"

                  * 11101000
                    HHHLHLLL*; <RPT 100> "29"

                  * 11101001
                    HHHLHLLH*; <RPT 100> "30"

                  * 11001010
                    HHLLHLHL*; <RPT 100> "31"

                  * 00111101
                    LLHHHHLH*; <RPT 100> "32"

                  * 11101000
                    HHHLHLLL*; <RPT 100> "33"

                  * 01000001
                    LHLLLLLH*; <RPT 100> "34"

                  * 00100010
                    LLHLLLHL*; <RPT 100> "35"

                  * 11101010
                    HHHLHLHL*; <RPT 100> "36"

                  * 01000110
                    LHLLLHHL*; <RPT 100> "37"

                  * 11111010
                    HHHHHLHL*; <RPT 100> "38"

                  * 00000100
                    LLLLLHLL*; <RPT 100> "39"

                  * 00001110
                    LLLLHHHL*; <RPT 100> "40"

                  * 00110111
                    LLHHLHHH*; <RPT 100> "41"

                  * 00111001
                    LLHHHLLH*; <RPT 100> "42"

                  * 00000001
                    LLLLLLLH*; <RPT 100> "43"

                  * 10010010
                    HLLHLLHL*; <RPT 100> "44"

                  * 00111101
                    LLHHHHLH*; <RPT 100> "45"

                  * 00110000
                    LLHHLLLL*; <RPT 100> "46"

                  * 10100100
                    HLHLLHLL*; <RPT 100> "47"

                  * 01100000
                    LHHLLLLL*; <RPT 100> "48"

                  * 11000000
                    HHLLLLLL*; <RPT 100> "49"

                  * 01111111
                    LHHHHHHH*; <RPT 100> "50"

                  * 10111111
                    HLHHHHHH*; <RPT 100> "51"

                  * 11101000
                    HHHLHLLL*; <RPT 100> "52"

                  * 11101001
                    HHHLHLLH*; <RPT 100> "53"

                  * 11001010
                    HHLLHLHL*; <RPT 100> "54"

                  * 00111101
                    LLHHHHLH*; <RPT 100> "55"

                  * 11101000
                    HHHLHLLL*; <RPT 100> "56"

                  * 01000001
                    LHLLLLLH*; <RPT 100> "57"

                  * 00100010
                    LLHLLLHL*; <RPT 100> "58"

                  * 11101010
                    HHHLHLHL*; <RPT 100> "59"

                  * 01000110
                    LHLLLHHL*; <RPT 100> "60"

                  * 11111010
                    HHHHHLHL*; <RPT 100> "61"

                  * 00000100
                    LLLLLHLL*; <RPT 100> "62"

                  * 00001110
                    LLLLHHHL*; <RPT 100> "63"

                  * 00110111
                    LLHHLHHH*; <RPT 100> "64"

                  * 00111001
                    LLHHHLLH*; <RPT 100> "65"

                  * 00000001
                    LLLLLLLH*; <RPT 100> "66"

                  * 10010010
                    HLLHLLHL*; <RPT 100> "67"

                  * 00111101
                    LLHHHHLH*; <RPT 100> "68"

                  * 00110000
                    LLHHLLLL*; <RPT 100> "69"

                  * 10100100
                    HLHLLHLL*; <RPT 100> "70"

                  * 01100000
                    LHHLLLLL*; <RPT 100> "71"

                  * 11000000
                    HHLLLLLL*; <RPT 100> "72"
					 
                  * 01111111
                    LHHHHHHH*; <RPT 100> "73"

                  * 10111111
                    HLHHHHHH*; <RPT 100> "74"

                  * 11101000
                    HHHLHLLL*; <RPT 100> "100"

                  * 11101001
                    HHHLHLLH*; <RPT 100> "76"

                  * 11001010
                    HHLLHLHL*; <RPT 100> "77"

                  * 00111101
                    LLHHHHLH*; <RPT 100> "78"

                  * 11101000
                    HHHLHLLL*; <RPT 100> "79"

                  * 01000001
                    LHLLLLLH*; <RPT 100> "80"

                  * 00100010
                    LLHLLLHL*; <RPT 100> "81"

                  * 11101010
                    HHHLHLHL*; <RPT 100> "82"

                  * 01000110
                    LHLLLHHL*; <RPT 100> "83"

                  * 11111010
                    HHHHHLHL*; <RPT 100> "84"

                  * 00000100
                    LLLLLHLL*; <RPT 100> "85"

                  * 00001110
                    LLLLHHHL*; <RPT 100> "86"

                  * 00110111
                    LLHHLHHH*; <RPT 100> "87"

                  * 00111001
                    LLHHHLLH*; <RPT 100> "88"

                  * 00000001
                    LLLLLLLH*; <RPT 100> "89"

                  * 10010010
                    HLLHLLHL*; <RPT 100> "90"

                  * 00111101
                    LLHHHHLH*; <RPT 100> "91"

                  * 00110000
                    LLHHLLLL*; <RPT 100> "92"

                  * 10100100
                    HLHLLHLL*; <RPT 100> "93"

                  * 01100000
                    LHHLLLLL*; <RPT 100> "94"

$GX_API_sp
                  * 11000000
                    HHLLLLLL*; <RPT 100> "95"
					 
                  * 00000000
                    LLLLLLLL*; <RPT 100> "96"

                  * 11111111
                    HHHHHHHH*; <RPT 100> "97"

                  * 00000000
                    LLLLLLLL*; <RPT 100> "98"					 
//$GX_API_sp
                  * 00000000
                    XXXXXXXX*; <RPT 100> "99"
					
}// 40 frames with 5 cycles/frame

Domain D_8M {
    Type Logic;
    PinList = "D1_PatternPins";
    PinUsage "D1_PDDrivePins" = PD;
    PinUsage "D1_PDComparePins" = PD;

    AliasMap InputMap;
    AliasMap InputMap = "D1_PDDrivePins";
    AliasMap OutputMap = "D1_PDComparePins";

    Default WaveformTable WFT0;
/*
                   .--------.
                   | PinsA  |
                   | PinsB  |
                   |--------|
                   |DDDDDDDD|      
                   |01234567|      
                   +--------+
				   |   X1   |
				   +--------+
*/
$GX_API_st
                  * 00000000
                    XXXXXXXX*; <RPT 100> "0"

                  * 00000000
                    LLLLLLLL*; <RPT 100> "1"

                  * 11111111
                    HHHHHHHH*; <RPT 100> "2"

                  * 00000000
                    LLLLLLLL*; <RPT 100> "3"

                  * 01111111
                    LHHHHHHH*; <RPT 100> "4"

                  * 10111111
                    HLHHHHHH*; <RPT 100> "5"

                  * 11101000
                    HHHLHLLL*; <RPT 100> "6"

                  * 11101001
                    HHHLHLLH*; <RPT 100> "7"
$LabelA
                  * 11001010
                    HHLLHLHL*; <RPT 16100> "8"

                  * 00111101
                    LLHHHHLH*; <RPT 100> "9"

                  * 11101000
                    HHHLHLLL*; <RPT 100> "10"

                  * 01000001
                    LHLLLLLH*; <RPT 100> "11"

                  * 00100010
                    LLHLLLHL*; <RPT 100> "12"

                  * 11101010
                    HHHLHLHL*; <RPT 100> "13"

                  * 01000110
                    LHLLLHHL*; <RPT 100> "14"

                  * 11111010
                    HHHHHLHL*; <RPT 100> "15"

                  * 00000100
                    LLLLLHLL*; <RPT 100> "16"

                  * 00001110
                    LLLLHHHL*; <RPT 100> "17"

                  * 00110111
                    LLHHLHHH*; <RPT 100> "18"

                  * 00111001
                    LLHHHLLH*; <RPT 100> "19"

                  * 00000001
                    LLLLLLLH*; <RPT 100> "20"

                  * 10010010
                    HLLHLLHL*; <RPT 100> "21"

                  * 00111101
                    LLHHHHLH*; <RPT 100> "22"

                  * 00110000
                    LLHHLLLL*; <RPT 100> "23"

                  * 10100100
                    HLHLLHLL*; <RPT 100> "24"

                  * 01100000
                    LHHLLLLL*; <RPT 100> "25"

                  * 11000000
                    HHLLLLLL*; <RPT 100> "26"
					 
                  * 01111111
                    LHHHHHHH*; <RPT 100> "27"

                  * 10111111
                    HLHHHHHH*; <RPT 100> "28"

                  * 11101000
                    HHHLHLLL*; <RPT 100> "29"

                  * 11101001
                    HHHLHLLH*; <RPT 100> "30"

                  * 11001010
                    HHLLHLHL*; <RPT 100> "31"

                  * 00111101
                    LLHHHHLH*; <RPT 100> "32"

                  * 11101000
                    HHHLHLLL*; <RPT 100> "33"

                  * 01000001
                    LHLLLLLH*; <RPT 100> "34"

                  * 00100010
                    LLHLLLHL*; <RPT 100> "35"

                  * 11101010
                    HHHLHLHL*; <RPT 100> "36"

                  * 01000110
                    LHLLLHHL*; <RPT 100> "37"

                  * 11111010
                    HHHHHLHL*; <RPT 100> "38"

                  * 00000100
                    LLLLLHLL*; <RPT 100> "39"

                  * 00001110
                    LLLLHHHL*; <RPT 100> "40"

                  * 00110111
                    LLHHLHHH*; <RPT 100> "41"

                  * 00111001
                    LLHHHLLH*; <RPT 100> "42"

                  * 00000001
                    LLLLLLLH*; <RPT 100> "43"

                  * 10010010
                    HLLHLLHL*; <RPT 100> "44"

                  * 00111101
                    LLHHHHLH*; <RPT 100> "45"

                  * 00110000
                    LLHHLLLL*; <RPT 100> "46"

                  * 10100100
                    HLHLLHLL*; <RPT 100> "47"

                  * 01100000
                    LHHLLLLL*; <RPT 100> "48"

                  * 11000000
                    HHLLLLLL*; <RPT 100> "49"

                  * 01111111
                    LHHHHHHH*; <RPT 100> "50"

                  * 10111111
                    HLHHHHHH*; <RPT 100> "51"

                  * 11101000
                    HHHLHLLL*; <RPT 100> "52"

                  * 11101001
                    HHHLHLLH*; <RPT 100> "53"

                  * 11001010
                    HHLLHLHL*; <RPT 100> "54"

                  * 00111101
                    LLHHHHLH*; <RPT 100> "55"

                  * 11101000
                    HHHLHLLL*; <RPT 100> "56"

                  * 01000001
                    LHLLLLLH*; <RPT 100> "57"

                  * 00100010
                    LLHLLLHL*; <RPT 100> "58"

                  * 11101010
                    HHHLHLHL*; <RPT 100> "59"

                  * 01000110
                    LHLLLHHL*; <RPT 100> "60"

                  * 11111010
                    HHHHHLHL*; <RPT 100> "61"

                  * 00000100
                    LLLLLHLL*; <RPT 100> "62"

                  * 00001110
                    LLLLHHHL*; <RPT 100> "63"

                  * 00110111
                    LLHHLHHH*; <RPT 100> "64"

                  * 00111001
                    LLHHHLLH*; <RPT 100> "65"

                  * 00000001
                    LLLLLLLH*; <RPT 100> "66"

                  * 10010010
                    HLLHLLHL*; <RPT 100> "67"

                  * 00111101
                    LLHHHHLH*; <RPT 100> "68"

                  * 00110000
                    LLHHLLLL*; <RPT 100> "69"

                  * 10100100
                    HLHLLHLL*; <RPT 100> "70"

                  * 01100000
                    LHHLLLLL*; <RPT 100> "71"

                  * 11000000
                    HHLLLLLL*; <RPT 100> "72"
					 
                  * 01111111
                    LHHHHHHH*; <RPT 100> "73"

                  * 10111111
                    HLHHHHHH*; <RPT 100> "74"

                  * 11101000
                    HHHLHLLL*; <RPT 100> "100"

                  * 11101001
                    HHHLHLLH*; <RPT 100> "76"

                  * 11001010
                    HHLLHLHL*; <RPT 100> "77"

                  * 00111101
                    LLHHHHLH*; <RPT 100> "78"

                  * 11101000
                    HHHLHLLL*; <RPT 100> "79"

                  * 01000001
                    LHLLLLLH*; <RPT 100> "80"

                  * 00100010
                    LLHLLLHL*; <RPT 100> "81"

                  * 11101010
                    HHHLHLHL*; <RPT 100> "82"

                  * 01000110
                    LHLLLHHL*; <RPT 100> "83"

                  * 11111010
                    HHHHHLHL*; <RPT 100> "84"

                  * 00000100
                    LLLLLHLL*; <RPT 100> "85"

                  * 00001110
                    LLLLHHHL*; <RPT 100> "86"

                  * 00110111
                    LLHHLHHH*; <RPT 100> "87"

                  * 00111001
                    LLHHHLLH*; <RPT 100> "88"

                  * 00000001
                    LLLLLLLH*; <RPT 100> "89"

                  * 10010010
                    HLLHLLHL*; <RPT 100> "90"

                  * 00111101
                    LLHHHHLH*; <RPT 100> "91"

                  * 00110000
                    LLHHLLLL*; <RPT 100> "92"

                  * 10100100
                    HLHLLHLL*; <RPT 100> "93"

                  * 01100000
                    LHHLLLLL*; <RPT 100> "94"

                  * 11000000
                    HHLLLLLL*; <RPT 100> "95"
					 
                  * 01111111
                    LHHHHHHH*; <RPT 100> "96"

                  * 10111111
                    HLHHHHHH*; <RPT 100> "97"

                  * 11101000
                    HHHLHLLL*; <RPT 100> "98"

                  * 11101001
                    HHHLHLLH*; <RPT 100> "99"

                  * 11001010
                    HHLLHLHL*; <RPT 100> "100"

                  * 00111101
                    LLHHHHLH*; <RPT 100> "101"

                  * 11101000
                    HHHLHLLL*; <RPT 100> "102"

                  * 01000001
                    LHLLLLLH*; <RPT 100> "103"

                  * 00100010
                    LLHLLLHL*; <RPT 100> "104"

                  * 11101010
                    HHHLHLHL*; <RPT 100> "105"

                  * 01000110
                    LHLLLHHL*; <RPT 100> "106"

                  * 11111010
                    HHHHHLHL*; <RPT 100> "107"

                  * 00000100
                    LLLLLHLL*; <RPT 100> "108"

                  * 00001110
                    LLLLHHHL*; <RPT 100> "109"

                  * 00110111
                    LLHHLHHH*; <RPT 100> "110"

                  * 00111001
                    LLHHHLLH*; <RPT 100> "111"

                  * 00000001
                    LLLLLLLH*; <RPT 100> "112"

                  * 10010010
                    HLLHLLHL*; <RPT 100> "113"

                  * 00111101
                    LLHHHHLH*; <RPT 100> "114"

                  * 00110000
                    LLHHLLLL*; <RPT 100> "115"

                  * 10100100
                    HLHLLHLL*; <RPT 100> "116"

                  * 01100000
                    LHHLLLLL*; <RPT 100> "117"

                  * 11000000
                    HHLLLLLL*; <RPT 100> "118"
					 
                  * 01111111
                    LHHHHHHH*; <RPT 100> "119"

                  * 10111111
                    HLHHHHHH*; <RPT 100> "120"

                  * 11101000
                    HHHLHLLL*; <RPT 100> "121"

                  * 11101001
                    HHHLHLLH*; <RPT 100> "122"

                  * 11001010
                    HHLLHLHL*; <RPT 100> "123"

                  * 00111101
                    LLHHHHLH*; <RPT 100> "124"

                  * 11101000
                    HHHLHLLL*; <RPT 100> "125"

                  * 01000001
                    LHLLLLLH*; <RPT 100> "126"

                  * 00100010
                    LLHLLLHL*; <RPT 100> "127"

                  * 11101010
                    HHHLHLHL*; <RPT 100> "128"

                  * 01000110
                    LHLLLHHL*; <RPT 100> "129"

                  * 11111010
                    HHHHHLHL*; <RPT 100> "130"

                  * 00000100
                    LLLLLHLL*; <RPT 100> "131"

                  * 00001110
                    LLLLHHHL*; <RPT 100> "132"

                  * 00110111
                    LLHHLHHH*; <RPT 100> "133"

                  * 00111001
                    LLHHHLLH*; <RPT 100> "134"

                  * 00000001
                    LLLLLLLH*; <RPT 100> "135"

                  * 10010010
                    HLLHLLHL*; <RPT 100> "136"

                  * 00111101
                    LLHHHHLH*; <RPT 100> "137"

                  * 00110000
                    LLHHLLLL*; <RPT 100> "138"

                  * 10100100
                    HLHLLHLL*; <RPT 100> "139"

                  * 01100000
                    LHHLLLLL*; <RPT 100> "140"

                  * 11000000
                    HHLLLLLL*; <RPT 100> "141"

                  * 01111111
                    LHHHHHHH*; <RPT 100> "142"

                  * 10111111
                    HLHHHHHH*; <RPT 100> "143"

                  * 11101000
                    HHHLHLLL*; <RPT 100> "144"

                  * 11101001
                    HHHLHLLH*; <RPT 100> "145"

                  * 11001010
                    HHLLHLHL*; <RPT 100> "146"

                  * 00111101
                    LLHHHHLH*; <RPT 100> "147"

                  * 11101000
                    HHHLHLLL*; <RPT 100> "148"

                  * 01000001
                    LHLLLLLH*; <RPT 100> "149"

                  * 00100010
                    LLHLLLHL*; <RPT 100> "150"

                  * 11101010
                    HHHLHLHL*; <RPT 100> "151"
$GX_API_sp
                  * 01000110
                    LHLLLHHL*; <RPT 100> "152"

                  * 11111010
                    HHHHHLHL*; <RPT 100> "153"

                  * 00000100
                    LLLLLHLL*; <RPT 100> "154"

                  * 00001110
                    LLLLHHHL*; <RPT 100> "155"

                  * 00000000
                    LLLLLLLL*; <RPT 100> "156"

                  * 11111111
                    HHHHHHHH*; <RPT 100> "157"

                  * 00000000
                    LLLLLLLL*; <RPT 100> "158"					 
// $GX_API_sp
                  * 00000000
                    XXXXXXXX*; <RPT 100> "159"

					
}//40 frames with 8 cycles/frame

Domain D_10M {
    Type Logic;
    PinList = "D2_PatternPins";
    PinUsage "D2_PDDrivePins" = PD;
    PinUsage "D2_PDComparePins" = PD;

    AliasMap InputMap;
    AliasMap InputMap = "D2_PDDrivePins";
    AliasMap OutputMap = "D2_PDComparePins";
    Default WaveformTable WFT0;
/*
                   .--------.
                   | PinsA  |
                   | PinsB  |
                   |--------|
                   |DDDDDDDD|      
                   |01234567|      
                   +--------+
				   |   X1   |
				   +--------+
*/
$GX_API_st
                  * 00000000
                    XXXXXXXX*; <RPT 100> "0"

                  * 00000000
                    LLLLLLLL*; <RPT 100> "1"

                  * 11111111
                    HHHHHHHH*; <RPT 100> "2"

                  * 00000000
                    LLLLLLLL*; <RPT 100> "3"

                  * 01111111
                    LHHHHHHH*; <RPT 100> "4"

                  * 10111111
                    HLHHHHHH*; <RPT 100> "5"

                  * 11101000
                    HHHLHLLL*; <RPT 100> "6"

                  * 11101001
                    HHHLHLLH*; <RPT 100> "7"

                  * 11001010
                    HHLLHLHL*; <RPT 100> "8"

                  * 00111101
                    LLHHHHLH*; <RPT 100> "9"
$LabelA
                  * 11101000
                    HHHLHLLL*; <RPT 20100> "10"

                  * 01000001
                    LHLLLLLH*; <RPT 100> "11"

                  * 00100010
                    LLHLLLHL*; <RPT 100> "12"

                  * 11101010
                    HHHLHLHL*; <RPT 100> "13"

                  * 01000110
                    LHLLLHHL*; <RPT 100> "14"

                  * 11111010
                    HHHHHLHL*; <RPT 100> "15"

                  * 00000100
                    LLLLLHLL*; <RPT 100> "16"

                  * 00001110
                    LLLLHHHL*; <RPT 100> "17"

                  * 00110111
                    LLHHLHHH*; <RPT 100> "18"

                  * 00111001
                    LLHHHLLH*; <RPT 100> "19"

                  * 00000001
                    LLLLLLLH*; <RPT 100> "20"

                  * 10010010
                    HLLHLLHL*; <RPT 100> "21"

                  * 00111101
                    LLHHHHLH*; <RPT 100> "22"

                  * 00110000
                    LLHHLLLL*; <RPT 100> "23"

                  * 10100100
                    HLHLLHLL*; <RPT 100> "24"

                  * 01100000
                    LHHLLLLL*; <RPT 100> "25"

                  * 11000000
                    HHLLLLLL*; <RPT 100> "26"
					 
                  * 01111111
                    LHHHHHHH*; <RPT 100> "27"

                  * 10111111
                    HLHHHHHH*; <RPT 100> "28"

                  * 11101000
                    HHHLHLLL*; <RPT 100> "29"

                  * 11101001
                    HHHLHLLH*; <RPT 100> "30"

                  * 11001010
                    HHLLHLHL*; <RPT 100> "31"

                  * 00111101
                    LLHHHHLH*; <RPT 100> "32"

                  * 11101000
                    HHHLHLLL*; <RPT 100> "33"

                  * 01000001
                    LHLLLLLH*; <RPT 100> "34"

                  * 00100010
                    LLHLLLHL*; <RPT 100> "35"

                  * 11101010
                    HHHLHLHL*; <RPT 100> "36"

                  * 01000110
                    LHLLLHHL*; <RPT 100> "37"

                  * 11111010
                    HHHHHLHL*; <RPT 100> "38"

                  * 00000100
                    LLLLLHLL*; <RPT 100> "39"

                  * 00001110
                    LLLLHHHL*; <RPT 100> "40"

                  * 00110111
                    LLHHLHHH*; <RPT 100> "41"

                  * 00111001
                    LLHHHLLH*; <RPT 100> "42"

                  * 00000001
                    LLLLLLLH*; <RPT 100> "43"

                  * 10010010
                    HLLHLLHL*; <RPT 100> "44"

                  * 00111101
                    LLHHHHLH*; <RPT 100> "45"

                  * 00110000
                    LLHHLLLL*; <RPT 100> "46"

                  * 10100100
                    HLHLLHLL*; <RPT 100> "47"

                  * 01100000
                    LHHLLLLL*; <RPT 100> "48"

                  * 11000000
                    HHLLLLLL*; <RPT 100> "49"

                  * 01111111
                    LHHHHHHH*; <RPT 100> "50"

                  * 10111111
                    HLHHHHHH*; <RPT 100> "51"

                  * 11101000
                    HHHLHLLL*; <RPT 100> "52"

                  * 11101001
                    HHHLHLLH*; <RPT 100> "53"

                  * 11001010
                    HHLLHLHL*; <RPT 100> "54"

                  * 00111101
                    LLHHHHLH*; <RPT 100> "55"

                  * 11101000
                    HHHLHLLL*; <RPT 100> "56"

                  * 01000001
                    LHLLLLLH*; <RPT 100> "57"

                  * 00100010
                    LLHLLLHL*; <RPT 100> "58"

                  * 11101010
                    HHHLHLHL*; <RPT 100> "59"

                  * 01000110
                    LHLLLHHL*; <RPT 100> "60"

                  * 11111010
                    HHHHHLHL*; <RPT 100> "61"

                  * 00000100
                    LLLLLHLL*; <RPT 100> "62"

                  * 00001110
                    LLLLHHHL*; <RPT 100> "63"

                  * 00110111
                    LLHHLHHH*; <RPT 100> "64"

                  * 00111001
                    LLHHHLLH*; <RPT 100> "65"

                  * 00000001
                    LLLLLLLH*; <RPT 100> "66"

                  * 10010010
                    HLLHLLHL*; <RPT 100> "67"

                  * 00111101
                    LLHHHHLH*; <RPT 100> "68"

                  * 00110000
                    LLHHLLLL*; <RPT 100> "69"

                  * 10100100
                    HLHLLHLL*; <RPT 100> "70"

                  * 01100000
                    LHHLLLLL*; <RPT 100> "71"

                  * 11000000
                    HHLLLLLL*; <RPT 100> "72"
					 
                  * 01111111
                    LHHHHHHH*; <RPT 100> "73"

                  * 10111111
                    HLHHHHHH*; <RPT 100> "74"

                  * 11101000
                    HHHLHLLL*; <RPT 100> "100"

                  * 11101001
                    HHHLHLLH*; <RPT 100> "76"

                  * 11001010
                    HHLLHLHL*; <RPT 100> "77"

                  * 00111101
                    LLHHHHLH*; <RPT 100> "78"

                  * 11101000
                    HHHLHLLL*; <RPT 100> "79"

                  * 01000001
                    LHLLLLLH*; <RPT 100> "80"

                  * 00100010
                    LLHLLLHL*; <RPT 100> "81"

                  * 11101010
                    HHHLHLHL*; <RPT 100> "82"

                  * 01000110
                    LHLLLHHL*; <RPT 100> "83"

                  * 11111010
                    HHHHHLHL*; <RPT 100> "84"

                  * 00000100
                    LLLLLHLL*; <RPT 100> "85"

                  * 00001110
                    LLLLHHHL*; <RPT 100> "86"

                  * 00110111
                    LLHHLHHH*; <RPT 100> "87"

                  * 00111001
                    LLHHHLLH*; <RPT 100> "88"

                  * 00000001
                    LLLLLLLH*; <RPT 100> "89"

                  * 10010010
                    HLLHLLHL*; <RPT 100> "90"

                  * 00111101
                    LLHHHHLH*; <RPT 100> "91"

                  * 00110000
                    LLHHLLLL*; <RPT 100> "92"

                  * 10100100
                    HLHLLHLL*; <RPT 100> "93"

                  * 01100000
                    LHHLLLLL*; <RPT 100> "94"

                  * 11000000
                    HHLLLLLL*; <RPT 100> "95"
					 
                  * 01111111
                    LHHHHHHH*; <RPT 100> "96"

                  * 10111111
                    HLHHHHHH*; <RPT 100> "97"

                  * 11101000
                    HHHLHLLL*; <RPT 100> "98"

                  * 11101001
                    HHHLHLLH*; <RPT 100> "99"

                  * 11001010
                    HHLLHLHL*; <RPT 100> "100"

                  * 00111101
                    LLHHHHLH*; <RPT 100> "101"

                  * 11101000
                    HHHLHLLL*; <RPT 100> "102"

                  * 01000001
                    LHLLLLLH*; <RPT 100> "103"

                  * 00100010
                    LLHLLLHL*; <RPT 100> "104"

                  * 11101010
                    HHHLHLHL*; <RPT 100> "105"

                  * 01000110
                    LHLLLHHL*; <RPT 100> "106"

                  * 11111010
                    HHHHHLHL*; <RPT 100> "107"

                  * 00000100
                    LLLLLHLL*; <RPT 100> "108"

                  * 00001110
                    LLLLHHHL*; <RPT 100> "109"

                  * 00110111
                    LLHHLHHH*; <RPT 100> "110"

                  * 00111001
                    LLHHHLLH*; <RPT 100> "111"

                  * 00000001
                    LLLLLLLH*; <RPT 100> "112"

                  * 10010010
                    HLLHLLHL*; <RPT 100> "113"

                  * 00111101
                    LLHHHHLH*; <RPT 100> "114"

                  * 00110000
                    LLHHLLLL*; <RPT 100> "115"

                  * 10100100
                    HLHLLHLL*; <RPT 100> "116"

                  * 01100000
                    LHHLLLLL*; <RPT 100> "117"

                  * 11000000
                    HHLLLLLL*; <RPT 100> "118"
					 
                  * 01111111
                    LHHHHHHH*; <RPT 100> "119"

                  * 10111111
                    HLHHHHHH*; <RPT 100> "120"

                  * 11101000
                    HHHLHLLL*; <RPT 100> "121"

                  * 11101001
                    HHHLHLLH*; <RPT 100> "122"

                  * 11001010
                    HHLLHLHL*; <RPT 100> "123"

                  * 00111101
                    LLHHHHLH*; <RPT 100> "124"

                  * 11101000
                    HHHLHLLL*; <RPT 100> "125"

                  * 01000001
                    LHLLLLLH*; <RPT 100> "126"

                  * 00100010
                    LLHLLLHL*; <RPT 100> "127"

                  * 11101010
                    HHHLHLHL*; <RPT 100> "128"

                  * 01000110
                    LHLLLHHL*; <RPT 100> "129"

                  * 11111010
                    HHHHHLHL*; <RPT 100> "130"

                  * 00000100
                    LLLLLHLL*; <RPT 100> "131"

                  * 00001110
                    LLLLHHHL*; <RPT 100> "132"

                  * 00110111
                    LLHHLHHH*; <RPT 100> "133"

                  * 00111001
                    LLHHHLLH*; <RPT 100> "134"

                  * 00000001
                    LLLLLLLH*; <RPT 100> "135"

                  * 10010010
                    HLLHLLHL*; <RPT 100> "136"

                  * 00111101
                    LLHHHHLH*; <RPT 100> "137"

                  * 00110000
                    LLHHLLLL*; <RPT 100> "138"

                  * 10100100
                    HLHLLHLL*; <RPT 100> "139"

                  * 01100000
                    LHHLLLLL*; <RPT 100> "140"

                  * 11000000
                    HHLLLLLL*; <RPT 100> "141"

                  * 01111111
                    LHHHHHHH*; <RPT 100> "142"

                  * 10111111
                    HLHHHHHH*; <RPT 100> "143"

                  * 11101000
                    HHHLHLLL*; <RPT 100> "144"

                  * 11101001
                    HHHLHLLH*; <RPT 100> "145"

                  * 11001010
                    HHLLHLHL*; <RPT 100> "146"

                  * 00111101
                    LLHHHHLH*; <RPT 100> "147"

                  * 11101000
                    HHHLHLLL*; <RPT 100> "148"

                  * 01000001
                    LHLLLLLH*; <RPT 100> "149"

                  * 00100010
                    LLHLLLHL*; <RPT 100> "150"

                  * 11101010
                    HHHLHLHL*; <RPT 100> "151"

                  * 01000110
                    LHLLLHHL*; <RPT 100> "152"

                  * 11111010
                    HHHHHLHL*; <RPT 100> "153"

                  * 00000100
                    LLLLLHLL*; <RPT 100> "154"

                  * 00001110
                    LLLLHHHL*; <RPT 100> "155"
					
                  * 10100100
                    HLHLLHLL*; <RPT 100> "156"

                  * 01100000
                    LHHLLLLL*; <RPT 100> "157"

                  * 11000000
                    HHLLLLLL*; <RPT 100> "158"
					 
                  * 01111111
                    LHHHHHHH*; <RPT 100> "159"

                  * 10111111
                    HLHHHHHH*; <RPT 100> "160"

                  * 11101000
                    HHHLHLLL*; <RPT 100> "161"

                  * 11101001
                    HHHLHLLH*; <RPT 100> "162"

                  * 11001010
                    HHLLHLHL*; <RPT 100> "163"

                  * 00111101
                    LLHHHHLH*; <RPT 100> "164"

                  * 11101000
                    HHHLHLLL*; <RPT 100> "165"

                  * 01000001
                    LHLLLLLH*; <RPT 100> "166"

                  * 00100010
                    LLHLLLHL*; <RPT 100> "167"

                  * 11101010
                    HHHLHLHL*; <RPT 100> "168"

                  * 01000110
                    LHLLLHHL*; <RPT 100> "169"

                  * 11111010
                    HHHHHLHL*; <RPT 100> "170"

                  * 00000100
                    LLLLLHLL*; <RPT 100> "171"

                  * 00001110
                    LLLLHHHL*; <RPT 100> "172"

                  * 00110111
                    LLHHLHHH*; <RPT 100> "173"

                  * 00111001
                    LLHHHLLH*; <RPT 100> "174"

                  * 00000001
                    LLLLLLLH*; <RPT 100> "1100"

                  * 10010010
                    HLLHLLHL*; <RPT 100> "176"

                  * 00111101
                    LLHHHHLH*; <RPT 100> "177"

                  * 00110000
                    LLHHLLLL*; <RPT 100> "178"

                  * 10100100
                    HLHLLHLL*; <RPT 100> "179"

                  * 01100000
                    LHHLLLLL*; <RPT 100> "180"

                  * 11000000
                    HHLLLLLL*; <RPT 100> "181"

                  * 01111111
                    LHHHHHHH*; <RPT 100> "182"

                  * 10111111
                    HLHHHHHH*; <RPT 100> "183"

                  * 11101000
                    HHHLHLLL*; <RPT 100> "184"

                  * 11101001
                    HHHLHLLH*; <RPT 100> "185"

                  * 11001010
                    HHLLHLHL*; <RPT 100> "186"

                  * 00111101
                    LLHHHHLH*; <RPT 100> "187"

                  * 11101000
                    HHHLHLLL*; <RPT 100> "188"

                  * 01000001
                    LHLLLLLH*; <RPT 100> "189"
$GX_API_sp
                  * 00100010
                    LLHLLLHL*; <RPT 100> "190"

                  * 11101010
                    HHHLHLHL*; <RPT 100> "191"

                  * 01000110
                    LHLLLHHL*; <RPT 100> "192"

                  * 11111010
                    HHHHHLHL*; <RPT 100> "193"

                  * 00000100
                    LLLLLHLL*; <RPT 100> "194"

                  * 00001110
                    LLLLHHHL*; <RPT 100> "195"
					
                  * 00000000
                    LLLLLLLL*; <RPT 100> "196"

                  * 11111111
                    HHHHHHHH*; <RPT 100> "197"

                  * 00000000
                    LLLLLLLL*; <RPT 100> "198"					 
// $GX_API_sp
                  * 00000000
                    XXXXXXXX*; <RPT 100> "199"										

					
}//40 frames with 10 cycles/frame
