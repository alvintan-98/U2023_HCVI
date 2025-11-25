
        Usage:
            [[--]help] command [options] [--pin[s]=<arg>] [--site[s]=<arg>] [--seg[s]=<arg>] [--slot[s]=<arg>] [arguments]

        For list of options specific for a 'command' options type  help 'command'
        For list of commands type help commands

        Options, common for all commands

             -h,--help, help  - Displays help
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
                    Fields first, step, and last should be integers (0-31) and denote channel numbers

                    Examples:
                        --pins=0:1 --slot=13 --seg=1

                    Note:

                To filter specified in adapter board pins :

                    --pins=pingroup:first:step:last[,pingroup:first:step:last]*

                    The field pingroup must be valid user pin or pingroup.
                    The fields first,step,last can be omitted.

                    Examples:
                     --pins=vi             - PinGroup "vi"
                     --pins=v1a,v2a,v3a    - Pins/PinGroups v1a,v2a,v3a
                     --pins=AllPins:0:2:10 - Even pins 0,2,4,6,8 in the list of pins of PinGroup "AllPins"
                     --pins=AllPins::2:    - All even in the list of pins of PinGroup "AllPins"
                     --pins=AllPins:1:2:   - All odd  in the list of pins of PinGroup "AllPins"

        Note: parser throws exception if sites, slots, segments, or pins are invalid.

List of commands:

    caldump      - Displays the cal coefficient values 
    decode       - Displays decoded register value
    delay        - Executes delay, given in seconds
    dump         - Dump DDR memory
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
    regdump      - Dump the content of all registers
    regs         - HTML register help
    ret          - Same as return
    return       - Returns from command file. For use in command file
    setup        - Displays setup information
    status       - Displays status information
    switch       - Displays switch information
    utility      - Utility commands

For help on specific  'command'  type  'help 'command''
For list of commands type help 'commands'

---------------------------------------------------------------------------

Examples of common commands:
---------------------------

// To get the above help identifying list of commands and options supported
$ hcvi --help

---------------------------------------------------------------------------

// To get register information
$ hcvi help regs             // To get short description of registers
$ hcvi help regs | grep CSR  // To get short description of registers with CSR in name
$ hcvi help RSRC_MSK         // To get detail description of the register (RSRC_MASK)
$ hcvi find ^DIG             // To display all enumerations beginning with DIG
$ hcvi find RESET            // To display all enumerations that contain RESET

---------------------------------------------------------------------------

// To read individual register
$ hcvi peek FPGA_REV           // To read the individual register named FPGA_REV and display it's content including values by field
$ hcvi peek FPGA_REV -i        // To read the specified register, display it's content and also display bit-chart information
$ hcvi peek FPGA_REV -raw      // To read the specified register and display it's content without interpreting field values
$ hcvi peek FPGA_DIAG -num=5   // To read the specified register "num" times

// To read hydrant memory (remember to set the associated address pointer to the desired starting index)
$ hcvi peek RSRC_MSK --pins=<PinName>                    // To display RSRC_MSK for <PinName> across all sites
$ hcvi peek RSRC_MSK --pins=<PinName> --sites=1          // To display RSRC_MSK for <PinName> for Site=1
$ hcvi peek RSRC_MSK --pins=<PinName> --sites=1 --num=8  // To display next 8 samples of RSRC_MSK hydrant data for given pin/site

---------------------------------------------------------------------------

// To write individual register
$ hcvi poke EVRGEN 0x103        // To write the Event Generator bits 0, 2 and 16(write enable)

// To write individual register / hydrant memory  (remember to set the associated address pointer to the desired starting index before writing hydrant memory)
$ hcvi poke RSRC_MSK_P 0; hcvi poke RSRC_MSK --pins=<PinName> --sites=1 --num=8 0 // To clear first 8 samples of RSRC_MSK hydrant memory for given pin/site

---------------------------------------------------------------------------

// To decode any register values for set / get
$ hcvi decode TM_SAMPL_CSR 0x60C         // To decode what does 0x60C means for TM_SAMPL_CSR

---------------------------------------------------------------------------

//TO dump DDR memory and display memory data on the terminal
$ hcvi dump mem -start=0 -samples=0x40 -columns=8 -format=hex -slot=7 -pin=v2a

//TO dump DDR memory and save in the test.csv file
$ hcvi dump mem -start=0 -samples=0x40 -columns=8 -format=hex -filename=test.csv -slot=7 -pin=v2a

---------------------------------------------------------------------------

//Registers that exist in the CPIN and VIC with the same name (i.e. FPGA_REV), will return the VIC FPGA instance for peek and poke commands.
//Use the BringUp Peek/Poke tool to access the CPIN instance of the register.

---------------------------------------------------------------------------
