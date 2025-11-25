        Usage:
            [[--]help] command [options] [--pin[s]=<arg>] [--site[s]=<arg>] [--seg[s]=<arg>] [--slot[s]=<arg>] [arguments]

        For list of options specific for a 'command' options type  help 'command'
        For list of commands type help commands

        Options, common for all commands
             -h,--help, help   - Displays help
             -v,-vv,-vvv,-vvv - Verbose.
                 Number of v's specifies verbose level
                 verbose level 1 - prints back command line
                 verbose level 2 - prints back command line and date/time
                 verbose level 3 - for script debugging purposes prints structure of parsed command line.
             --pin(s)  =  List of pins       - filters or generates pins
             --site(s) =  List of sites      - filters or generates pins for specific sites using list of pins
             --slot(s) =  List of slots      - filters or generates pins for specific slots using list of pins
             --seg(s)  =  List of segments   - filters or generates pins for specific segs  using list of pins

            if list of pins/slots/segments is not specified, it will be automatically created
               on basis of all pins of active adapter board, sorted alphabetically.

            The syntax for lists of sites, slots and segments is similar:
                 --sites=first:step:last[,first:step:last]*
                 --slots=first:step:last[,first:step:last]*
                 --segs=first:step:last[,first:step:last]*

                 The fields first,step,last can be omitted.
                     Omitted 'first' means from the beginning
                     Omitted 'step'  means 1
                     Omitted 'last'  means to the end.

                 Examples:
                     --segs=:            all segments - default
                     --segs=1            segment 1
                     --sites=1,3,7       sites 1,3,7
                     --sites=3:6         sites 3,4,5,6
                     --sites=5:          sites 5,6,7 ... to the last site
                     --sites=:3          sites 1,2,3
                     --sites=1:3:14      sites 1, 4, 7, 10, 13
                     --sites=1:14,28     sites 1..14 and 28
                     --sites=1:-1:4      sites 4,3,2,1

            The syntax for list of pins:
                To specify physical channels use following syntax:
                    --pins=first:step:last[,first:step:last]*   - similar to the list of sites. The fields first,step,last can be omitted.
                    Fields first, step, and last should be integers (0-64)  and denote channel numbers

                    Examples:
                        --pins=0:10 --slot=6 --seg=1

                    Note: To support ease of use, following internal pin group resources created (subject to change)
                          e.g., a1   = AWG_1_AP, a2 = AWG_2_AP, ..., a8 = AWG_8_AP         ## 1st resource of AWG channel group
                                d1   = DIG_1_AP, d2 = DIG_2_AP, ..., d8 = DIG_8_AP         ## 1st resource of DIG channel group
                                a    = a1, a2, ..., a8                                     ## 1st resuorce of all AWG channel group
                                d    = d1, d2, ..., d8                                     ## 1st resuorce of all DIG channel group
                                p    = a1+a2+d1+d2++...+a7+a8+d7+d8                        ## 1st resoruce of all AWG+DIG channel group
                                ac1a = AWG_1_AP+AWG_1_AN, ac1b = AWG_1_BP+AWG_1_BN, ..., a8a = AWG_8_AP+AWG_8_AN, a8b = AWG_8_BP+AWG_8_BN
                                ac1p = AWG_1_AP+AWG_1_BP, ac1n = AWG_1_AN+AWG_1_BN, ..., a8p = AWG_8_AP+AWG_8_BP, a8n = AWG_8_AN+AWG_8_BN
                                ac1  = AWG_1_AP+AN+BP+AN, ac2 = AWG2_AP+AN+BP+BN, ... ac8 = AWG_8_AP+AN+BP+BN
                                dc1  = DIG_1_AP+AN+BP+AN, ac2 = DIG2_AP+AN+BP+BN, ... ac8 = DIG_8_AP+AN+BP+BN
                                c1   = ac1+dc1, c2 = ac2+dc2, ..., c8 = ac8+dc8
                                awg  = ac1+ac2+...+ac8
                                dig  = dc1+dc2+...+dc8
                    Examples:
                        --pins=a1,a2,d1,d2     --slot=6    ## To operate on AWG_1_AP, AWG_2_AP, DIG_1_AP, DIG_2_AP in Slot 6
                        --pins=ac1,ac2,dc1,dc2 --slot=6    ## To operate on AWG_1_AP+AN+BP+BN, AWG_2_AP+AN+BP+BN, DIG_1_AP+AN+BP+BN, DIG_2_AP+AN+BP+BN in Slot 6
                        --pins=c1              --slot=6    ## To operate on AWG_1_AP+AN+BP+BN, DIG_1_AP+AN+BP+BN in Slot 6
                        --pins=awg             --slot=6    ## To operate on AWG_[1..8]_AP+AN+BP+BN in Slot 6

                To fiter specified in adapter board pins :
                    --pins=pingroup:first:step:last[,pingroup:first:step:last]*

                    The field pingroup must be valid user pin or pingroup.
                    The fields first,step,last can be omitted.

                    Examples:
                     --pins=MyPins         - PinGroup "MyPins"
                     --pins=P0,P1,P2       - Pins/PinGroups P0,P1,P2
                     --pins=AllPins:0:2:10 - Even pins 0,2,4,6,8 in the list of pins of PinGroup "AllPins"
                     --pins=AllPins::2:    - All even in the list of pins of PinGroup "AllPins"
                     --pins=AllPins:1:2:   - All odd  in the list of pins of PinGroup "AllPins"

        Note: parser throws exeption if sites, slots, segments, or pins are invalid.

List of commands:

    cal          - Calibration commands
    decode       - Displays decoded register value
    delay        - Executes delay, given in seconds
    dig          - Digitizer(DIG) command
    exec         - Plays command file
    find         - Same as lkup. Searches for registers
    help         - Displays help
    lkup         - Searches for registers
    peek         - Displays value of register
    pg           - Defines a new pin group. For use in command file
    pins         - Sets default pins. For use in command file
    poke         - Writes value to a specified register
    print        - Displays string. For use in command file
    readme       - Displays README.txt
    regs         - HTML register help
    ret          - Same as return
    return       - Returns from command file. For use in command file
    src          - SRC(AWG) commands
    switch       - Switch (Relay control) command
    trigger      - Trigger/Event (SyncRef) command
    utility      - Utility commands

For help on specific  'command'  type  'help 'command''
For list of commands type help 'commands'

---------------------------------------------------------------------------

Examples of common commands:
---------------------------

// To get the above help identifying list of commands and options supported
$ prism --help

---------------------------------------------------------------------------

// To get register information
$ prism regs help             // To get short description of registers
$ prism regs help | grep CSR  // To get short description of registres with CSR in name
$ prism find ^DUT             // To display all enumeraions beginning with DUT
$ prism find RESET            // To display all enumeraions ending with RESET

---------------------------------------------------------------------------

// To decode any register values for set / get
$ prism decode DBG_DUT_CONNECT_1 0x0040023               // To decode what does 0x0040023 means for DBG_DUT_CONNECT_1
$ prism decode SRC_VOS_DAC_REF 0x34                      // To decode what does 0x34 mean for SRC_VOS_DAC_REF register value

---------------------------------------------------------------------------

// To read individual register / hydrant memory
$ prism peek DUT_CONNECT      // To read individual register (DUT_CONNECT)
$ prism peek STAT -num=5      // To read register "num" times
$ prism peek STAT -i          // To read individual register (STAT) and also display bit-chart information
$ prism peek FPGA_REV         // To read the FPGA_REV register
$ prism peek FPGA_REV -raw    // To only display raw data (skip interpreting fields)
$ prism peek SMP_LEN --pins=<PinName>           // To display SMP_LEN for <PinName> across all sites
$ prism peek SMP_LEN --pins=<PinName> --sites=1 // To display SMP_LEN for <PinName> for Site=1
$ prism poke MEMDAT_P 0; prism peek MEMDAT --pins=<PinName> --sites=1 --num=10  // To display first 10 samples of MEMDAT hydrant memory for given pin/site
$ prism peek SMP_LEN --radix=10  // To display SMP_LEN in base 10 radix (decimal) count

---------------------------------------------------------------------------

// To write individual register / hydrant memory (requires prior address pointer write)
$ prism poke MEMDAT_P 0       // To write a register with value 0
$ prism poke VCM_CONNECT 0x5  // To connect internal DAC to VCM in VCM_CONNECT register
$ prism poke MEMDAT_P 0; prism poke MEMDAT --pins=<PinName> --sites=1 --num=10 0 // To clear first 10 samples of MEMDAT hydrant memory for given pin/site
$ prism poke SMP_LEN 800 --pins=d1 --slot=6            // To poke SMP_LEN for pin=d1 on slot=6 with 0x800 (hex) value
$ prism poke SRC_VCM_CAL_P 0                           // To poke SRC_VCM_CAL_P to 0 (hex)
$ prism poke VCM_CONNECT 0x54 --pins=a,d --slot=6      // To poke first pin of a+d pins of slot=6 with VCM_CONNECT of 0x54
$ prism poke VCM_CONNECT 0x54 --pins=a,d --slot=6 -all // To poke all   pin of a+d pins of slot=6 with VCM_CONNECT of 0x54

---------------------------------------------------------------------------

// To display calibration table information
$ prism cal [--help]          // To get additional information/help on calibration dump options available
$ prism cal src               // To display various SRC calibration tables (SRC_VOS_CAL, SRC_VCM_CAL, SRC_DDS_ASF_CAL)
$ prism cal dig               // To display various DIG calibration tables (DIG_ADC_CAL, DIG_VCM_CAL)

$ prism cal src SRC_VCM_CAL                  // To display only SRC_VCM_CAL calibration table information
$ prism cal src SRC_VCM_CAL --pins=<PinName> // To display only SRC_VCM_CAL calibration table information for given PinName

$ prism cal enable               // To enable cal for both SRC and DIG
$ prism cal disable SRC_VCM_CAL  // To disable cal only for SRC_VCM_CAL

---------------------------------------------------------------------------

// To display SRC information
$ prism src [--help]          // To get additional information/help on SRC options available
$ prism src seq               // To display sequencer information based on last prepare
$ prism src seq --pins=<PinName> --st=0 --num=5  // To display 5 entris starting from 0 for sequencer of given <PinName>
$ prism src setup    --pins=<PinName>   // To display SRC setup information for given <PinName>
$ prism src setup --ftw=180e6 --asf=0.4 --pow_deg=90 --pins=<PinName>   // To setup SRC for given <PinName>, ASF=180MHz, ASF=0.4, POW=90 degree
$ prism src seqclear --pins=<PinName>   // To clear the SRC sequence for given <PinName>
$ prism src vcm 1.2  --pins=<PinName>   // To program the VCM DAC to 1.2V
$ prism src vos -0.2 --pins=<PinName>   // To program the VOS DAC to -0.2V
$ prism src start                       // To start the SRC channel
$ prism src stop                        // To stop  the SRC channel

---------------------------------------------------------------------------

// To display DIG information
$ prism dig [--help]          // To get additional information/help on DIG options available
$ prism dig dump              // To display captured samples
$ prism dig dump  --format=scientific --columns=1 --comma      // a csv format with scientific data value, good for importing into excel
$ prism dig dump  --format=decimal --columns=1 --comma         // a csv format with integer    data value, good for importing into excel
$ prism dig dump  --format=awav                                // output captured samples in awav format
$ prism dig vcm 1.2 --pins=<PinName>                           // To program the VCM DAC to 1.2V
$ prism dig dds 350e6 --pins=<PinName>                         // To program the DDS sample rate of 350MHz
$ prism dig setup --num=4096 --gain=1                          // To setup DIG for NumSamples=4096, Gain (1x)
$ prism dig start                                              // To start the DIG channel
$ prism dig stop                                               // To stop  the DIG channel

---------------------------------------------------------------------------

// To display SWITCH information
$ prism switch --help          // To get additional information/help on SWITCH options available
$ prism switch dump                           --pins=a1,d1  // Display connection state for AWG1 and DIG1 pins
$ prism switch --connect=DSP_DIFF             --pins=a1,d1  // Connect pins a1, d1 in DSP_DIFF mode
$ prism switch --connect=VCM_CON_MODE_GND     --pins=a1,d1  // Set VcmMode to GND for a1,d1 pins
$ prism switch --connect=VCM_BAL,DIG_GAIN_10X --pins=d1,d2  // Set DIG_REL gain to 10X and balanced mode for d1,d2 pins
$ prism switch --disconnect=TERM              --pins=d1,d2  // Disconnect TERM relay for d1,d2 pins
$ prism switch --open=CAL_HI --close=CAL_LO   --pins=d1,d2  // Open CAL_HI and close CAL_LO relay for d1,d2 pins

---------------------------------------------------------------------------

// To display TRIGGER information
$ prism trigger --help               // To get additional information/help on TRIGGER options available
$ prism trigger dump --pins=a1,a2    // Display trigger setup for pins a1, a2

---------------------------------------------------------------------------

// To enable/disable the testerbus register tracer
$ prism utility enable_trace               // To enable  tester bus register dump trace 
$ prism utility disable_trace              // To disable tester bus register dump trace 

---------------------------------------------------------------------------
