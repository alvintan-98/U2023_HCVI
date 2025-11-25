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
$ pmvi --help

---------------------------------------------------------------------------

// To get register information
$ pmvi regs help             // To get short description of registers
$ pmvi regs help | grep CSR  // To get short description of registres with CSR in name
$ pmvi find ^DUT             // To display all enumeraions beginning with DUT
$ pmvi find RESET            // To display all enumeraions ending with RESET

---------------------------------------------------------------------------

// To decode any register values for set / get
$ pmvi decode FPGA_STATUS 0x22               // To decode what does 0x22   mean for FPGA_STATUS         register value
$ pmvi decode AD5560_ALARM_STATUS 0xcff0     // To decode what does 0xcff0 mean for AD5560_ALARM_STATUS register value

---------------------------------------------------------------------------

// To read individual register / hydrant memory
$ pmvi peek FPGA_STATUS         // To read individual register (FPGA_STATUS)
$ pmvi peek FPGA_STATUS -num=5  // To read register "num" times
$ pmvi peek FPGA_STATUS -i      // To read individual register (FPGA_STATUS) and also display bit-chart information
$ pmvi peek FPGA_REV            // To read the FPGA_REV register
$ pmvi peek FPGA_REV -raw       // To only display raw data (skip interpreting fields)
$ pmvi peek DPS_MEASURE --pins=<PinName>           // To display DPS_MEASURE for <PinName> across all sites
$ pmvi peek DPS_MEASURE --pins=<PinName> --sites=1 // To display DPS_MEASURE for <PinName> for Site=1
$ pmvi poke DDR_CAPTURE_POINTER 0; pmvi peek CAPTURE_MEMORY_DATA --pins=<PinName> --sites=1 --num=10  // To display first 10 samples of CAPTURE_MEMORY_DATA hydrant memory for given pin/site
$ pmvi peek MEASURE_EVENTS_COUNT --radix=10  // To display MEASURE_EVENTS_COUNT in base 10 radix (decimal) count

---------------------------------------------------------------------------

// To enable/disable the testerbus register tracer
$ pmvi utility enable_trace               // To enable  tester bus register dump trace 
$ pmvi utility disable_trace              // To disable tester bus register dump trace 

---------------------------------------------------------------------------
