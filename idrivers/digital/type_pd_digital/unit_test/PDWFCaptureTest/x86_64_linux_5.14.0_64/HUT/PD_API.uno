Unison:U1.0c:S5.3;

Pattern PD_API {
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
1*/
$PD_API_st
                  * 00000000
                    XXXXXXXX*; "0"

                  * 00000000
                    LLLLLLLL*; "1"

                  * 11111111
                    HHHHHHHH*; "2"

                  * 00000000
                    LLLLLLLL*; "3"

                  * 01111111
                    LHHHHHHH*; "4"
$LabelA
                  * 10111111
                    HLHHHHHH*; <RPT 101> "5"

                  * 11101000
                    HHHLHLLL*; "6"

                  * 11101001
                    HHHLHLLH*; "7"

                  * 11001010
                    HHLLHLHL*; "8"

                  * 00111101
                    LLHHHHLH*; "9"

                  * 11101000
                    HHHLHLLL*; "10"

                  * 01000001
                    LHLLLLLH*; "11"

                  * 00100010
                    LLHLLLHL*; "12"

                  * 11101010
                    HHHLHLHL*; "13"

                  * 01000110
                    LHLLLHHL*; "14"

                  * 11111010
                    HHHHHLHL*; "15"

                  * 00000100
                    LLLLLHLL*; "16"

                  * 00001110
                    LLLLHHHL*; "17"

                  * 00110111
                    LLHHLHHH*; "18"

                  * 00111001
                    LLHHHLLH*; "19"

                  * 00000001
                    LLLLLLLH*; "20"

                  * 10010010
                    HLLHLLHL*; "21"

                  * 00111101
                    LLHHHHLH*; "22"

                  * 00110000
                    LLHHLLLL*; "23"

                  * 10100100
                    HLHLLHLL*; "24"

                  * 01100000
                    LHHLLLLL*; "25"

                  * 11000000
                    HHLLLLLL*; "26"
					 
                  * 01111111
                    LHHHHHHH*; "27"

                  * 10111111
                    HLHHHHHH*; "28"

                  * 11101000
                    HHHLHLLL*; "29"

                  * 11101001
                    HHHLHLLH*; "30"

                  * 11001010
                    HHLLHLHL*; "31"

                  * 00111101
                    LLHHHHLH*; "32"

                  * 11101000
                    HHHLHLLL*; "33"

                  * 01000001
                    LHLLLLLH*; "34"

                  * 00100010
                    LLHLLLHL*; "35"

                  * 11101010
                    HHHLHLHL*; "36"

                  * 01000110
                    LHLLLHHL*; "37"

                  * 11111010
                    HHHHHLHL*; "38"

                  * 00000100
                    LLLLLHLL*; "39"

                  * 00001110
                    LLLLHHHL*; "40"

                  * 00110111
                    LLHHLHHH*; "41"

                  * 00111001
                    LLHHHLLH*; "42"

                  * 00000001
                    LLLLLLLH*; "43"

                  * 10010010
                    HLLHLLHL*; "44"

                  * 00111101
                    LLHHHHLH*; "45"

                  * 00110000
                    LLHHLLLL*; "46"

                  * 10100100
                    HLHLLHLL*; "47"

                  * 01100000
                    LHHLLLLL*; "48"

                  * 11000000
                    HHLLLLLL*; "49"

                  * 01111111
                    LHHHHHHH*; "50"

                  * 10111111
                    HLHHHHHH*; "51"

                  * 11101000
                    HHHLHLLL*; "52"

                  * 11101001
                    HHHLHLLH*; "53"

                  * 11001010
                    HHLLHLHL*; "54"

                  * 00111101
                    LLHHHHLH*; "55"

                  * 11101000
                    HHHLHLLL*; "56"

                  * 01000001
                    LHLLLLLH*; "57"

                  * 00100010
                    LLHLLLHL*; "58"

                  * 11101010
                    HHHLHLHL*; "59"

                  * 01000110
                    LHLLLHHL*; "60"

                  * 11111010
                    HHHHHLHL*; "61"

                  * 00000100
                    LLLLLHLL*; "62"

                  * 00001110
                    LLLLHHHL*; "63"

                  * 00110111
                    LLHHLHHH*; "64"

                  * 00111001
                    LLHHHLLH*; "65"

                  * 00000001
                    LLLLLLLH*; "66"

                  * 10010010
                    HLLHLLHL*; "67"

                  * 00111101
                    LLHHHHLH*; "68"

                  * 00110000
                    LLHHLLLL*; "69"

                  * 10100100
                    HLHLLHLL*; "70"

                  * 01100000
                    LHHLLLLL*; "71"

                  * 11000000
                    HHLLLLLL*; "72"
					 
                  * 01111111
                    LHHHHHHH*; "73"

                  * 10111111
                    HLHHHHHH*; "74"

                  * 11101000
                    HHHLHLLL*; "75"

                  * 11101001
                    HHHLHLLH*; "76"

                  * 11001010
                    HHLLHLHL*; "77"

                  * 00111101
                    LLHHHHLH*; "78"

                  * 11101000
                    HHHLHLLL*; "79"

                  * 01000001
                    LHLLLLLH*; "80"

                  * 00100010
                    LLHLLLHL*; "81"

                  * 11101010
                    HHHLHLHL*; "82"

                  * 01000110
                    LHLLLHHL*; "83"

                  * 11111010
                    HHHHHLHL*; "84"

                  * 00000100
                    LLLLLHLL*; "85"

                  * 00001110
                    LLLLHHHL*; "86"

                  * 00110111
                    LLHHLHHH*; "87"

                  * 00111001
                    LLHHHLLH*; "88"

                  * 00000001
                    LLLLLLLH*; "89"

                  * 10010010
                    HLLHLLHL*; "90"

                  * 00111101
                    LLHHHHLH*; "91"

                  * 00110000
                    LLHHLLLL*; "92"

                  * 10100100
                    HLHLLHLL*; "93"

                  * 01100000
                    LHHLLLLL*; "94"

                  * 11000000
                    HHLLLLLL*; "95"
					 
                  * 00000000
                    LLLLLLLL*; "96"

                  * 11111111
                    HHHHHHHH*; "97"

                  * 00000000
                    LLLLLLLL*; "98"					 
$PD_API_sp
                  * 00000000
                    XXXXXXXX*; "99"
					
}// 40 frames with 5 cycles/frame
