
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
                        --pins=0:10 --slot=13 --seg=1

                    Note:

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

    decode       - Displays decoded register value
    exec         - Plays command file
    find         - Same as lkup. Searches for registers
    help         - Displays help
    lkup         - Searches for registers
    peek         - Displays value of register
    pg           - Defines a new pin group. For use in command file
    pins         - Sets default pins. For use in command file
    poke         - Writes value to a specified register'
    print        - Displays string. For use in command file
    readme       - Displays README.txt
    regs         - HTML register help
    ret          - Same as return
    return       - Returns from command file. For use in command file

For help on specific  'command'  type  'help 'command''
For list of commands type help 'commands'

---------------------------------------------------------------------------

Examples of common commands:
---------------------------

// To get the above help identifying list of commands and options supported
$ hsi2x --help

---------------------------------------------------------------------------

// To get register information
$ hsi2x help regs             // To get short description of registers
$ hsi2x help regs | grep CSR  // To get short description of registres with CSR in name
$ hsi2x find ^DUT             // To display all enumeraions beginning with DUT
$ hsi2x find RESET            // To display all enumeraions ending with RESET

---------------------------------------------------------------------------

// To read individual register / hydrant memory
$ hsi2x peek DUT_CONNECT      // To read individual register (DUT_CONNECT)
$ hsi2x peek STATUS -num=5    // To read register "num" times
$ hsi2x peek STATUS -i        // To read individual register (STATUS) and also display bit-chart information
$ hsi2x peek FPGA_REV         // To read the FPGA_REV register
$ hsi2x peek FPGA_REV -raw    // To only display raw data (skip interpreting fields)
$ hsi2x peek CM_DAC_REF --pins=<PinName>           // To display CM_DAC_REF for <PinName> across all sites
$ hsi2x peek CM_DAC_REF --pins=<PinName> --sites=1 // To display CM_DAC_REF for <PinName> for Site=1
$ hsi2x poke PMU_CAL_P 0; hsi2x peek PMU_CAL --pins=<PinName> --sites=1 --num=10  // To display first 10 samples of PMU_CAL hydrant memory for given pin/site

---------------------------------------------------------------------------

// To write individual register / hydrant memory (requires prior address pointer write)
$ hsi2x poke PMU_CAL_P 0       // To write a register with value 0
$ hsi2x poke DUT_CONNECT 0xC2  // To connect internal DAC to VCOM mode and Driver DC-couple in DUT_CONNECT register
$ hsi2x poke PMU_CAL_P 0; hsi2x poke PMU_CAL --pins=<PinName> --sites=1 --num=10 0 // To clear first 10 samples of PMU_CAL hydrant memory for given pin/site

---------------------------------------------------------------------------

// To decode any register values for set / get
$ hsi2x decode DUT_CONNECT 0x0040023               // To decode what does 0x0040023 means for DUT_CONNECT

---------------------------------------------------------------------------
