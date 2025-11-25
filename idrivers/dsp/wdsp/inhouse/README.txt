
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
                    Fields first, step, and last are integers. first and last valid values are (0-7) and denote channel numbers with
                    associated a and b ports where channel a ports are numbered 0, 2, 4, 6 and b ports are numbered 1, 3, 5, 7.

                    Examples:
                        --pins=0:1 --slot=13 --seg=1

                    Note:

                To filter specified in adapter board pins :

                    --pins=pingroup:first:step:last[,pingroup:first:step:last]*

                    The field pingroup must be valid user pin or pingroup.
                    The fields first,step,last can be omitted.

                    Examples:
                     --pins=MyPins         - PinGroup "MyPins"
                     --pins=P0,P1,P2       - Pins/PinGroups P0,P1,P2
                     --pins=AllPins:0:2:10 - Even pins 0,2,4,6,8 in the list of pins of PinGroup "AllPins"
                     --pins=AllPins::2:    - All even in the list of pins of PinGroup "AllPins"
                     --pins=AllPins:1:2:   - All odd  in the list of pins of PinGroup "AllPins"

        Note: parser throws exception if sites, slots, segments, or pins are invalid.

List of commands:

    clk          - Clock Module commands
    decode       - Displays decoded register value
    delay        - Executes delay, given in seconds
    dig          - Digitizer commands
    exec         - Plays command file
    find         - Same as lkup. Searches for registers
    fwrevs       - Displays FPGA firmware revs from FPGA_REV registers
    help         - Displays help
    hmc          - HMC7043 Module commands
    jesd         - JESD commands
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
    switch       - Switch (connect/disconnect) commands
    utility      - Utility commands
    utp          - UTP averaging registers and controls

For help on specific  'command'  type  'help 'command''
For list of commands type help 'commands'

---------------------------------------------------------------------------

Examples of common commands:
---------------------------

// To get the above help identifying list of commands and options supported
$ wdsp --help

---------------------------------------------------------------------------

// To get register information
$ wdsp help regs             // To get short description of registers
$ wdsp help regs | grep CSR  // To get short description of registers with CSR in name
$ wdsp help RSRC_MSK         // To get detail description of the register (RSRC_MASK)
$ wdsp find ^DIG             // To display all enumerations beginning with DIG
$ wdsp find RESET            // To display all enumerations that contain RESET

---------------------------------------------------------------------------

// To read individual register
$ wdsp peek FPGA_REV           // To read the individual register named FPGA_REV and display it's content including values by field
$ wdsp peek FPGA_REV -i        // To read the specified register, display it's content and also display bit-chart information
$ wdsp peek FPGA_REV -raw      // To read the specified register and display it's content without interpreting field values
$ wdsp peek FPGA_DIAG -num=5   // To read the specified register "num" times

// To read hydrant memory (remember to set the associated address pointer to the desired starting index)
$ wdsp peek RSRC_MSK --pins=<PinName>                    // To display RSRC_MSK for <PinName> across all sites
$ wdsp peek RSRC_MSK --pins=<PinName> --sites=1          // To display RSRC_MSK for <PinName> for Site=1
$ wdsp peek RSRC_MSK --pins=<PinName> --sites=1 --num=8  // To display next 8 samples of RSRC_MSK hydrant data for given pin/site

NOTE: Accessing Kayak registers requires including the "_Kayak" suffix (e.g., FPGA_REV -> FPGA_REV_Kayak, KAYAK_STATUS -> KAYAK_STATUS_Kayak).
$ wdsp peek FPGA_REV_Kayak     // To read individual register (FPGA_REV) from the Kayak FPGA

---------------------------------------------------------------------------

// To write individual register
$ wdsp poke EVRGEN 0x103        // To write the Event Generator bits 0, 2 and 16(write enable)

// To write individual register / hydrant memory  (remember to set the associated address pointer to the desired starting index before writing hydrant memory)
$ wdsp poke RSRC_MSK_P 0; wdsp poke RSRC_MSK --pins=<PinName> --sites=1 --num=8 0 // To clear first 8 samples of RSRC_MSK hydrant memory for given pin/site

// NOTE: Accessing Kayak registers requires including the "_Kayak" suffix (e.g., FPGA_DIAG -> FPGA_DIAG_Kayak).
$ wdsp poke FPGA_DIAG_Kayak 0x06      // To write the Kayak FPGA_DIAG register.

// NOTE: Accessing ADC register requires direct address under "dig" option. set the value at ADC address 0x18e3 to 100(0x64)
$ wdsp dig -poke=0x18e3 100

---------------------------------------------------------------------------

// To decode any register values for set / get
$ wdsp decode CLK_DIG_CTRL_Kayak 0x60C         // To decode what does 0x60C means for CLK_DIG_CTRL_Kayak

---------------------------------------------------------------------------

// To display CLK subsystem help information
$ wdsp clk [-h | --help]       // To get additional information/help on clk commands & options available

// Display the status of the clock  module
$ wdsp clk -display

// Display the frequency / converter rate of the digitizer
$ wdsp clk dig freq

// Change the frequency / converter rate of the digitzer to 2.0GHz
$ wdsp clk dig freq -rate=2.0e9

// Save the AD9912 registers to file
$ wdsp clk dig -save=filename.txt

// Load from file to AD9912 registers
$ wdsp clk dig -load=filename.txt

// Write to AD9912 register 0x14 with 0x1dcd65000000
$ wdsp clk dig -poke=0x14 0x1dcd65000000

// Display the contents of the gain table
$ wdsp clk dig gaintable -display

// Save the gain table to file
$ wdsp clk dig gaintable -save=filename.txt

// Load from file to gain table
$ wdsp clk dig gaintable -load=filename.txt

---------------------------------------------------------------------------

// To display commands and options related to HMC support
$ wdsp hmc [-h | --help]       // To get additional information/help on hmc commands & options available

// Reset the HMC7043 device to its default state
$ wdsp hmc reset

// Display a summary of the HMC7043 status
$ wdsp hmc -display

// Read the contents of the HMC7043 register
$ wdsp hmc -peek=0x0

// Write to HMC7043 register 0x0 with 0x0
$ wdsp hmc -poke=0x0 0x0

// Save the HMC7043 registers to file
$ wdsp hmc -save=file.txt

// Load from file to HMC7043 registers
$ wdsp hmc -load=file.txt

---------------------------------------------------------------------------

// To display commands and options related to DIG support
$ wdsp dig [-h | --help]       // To get additional information/help on dig commands & options available

// clear the memory for the ADC from address 0 to 65535
$ wdsp dig load_mem -start=0 -samples=65535 -clear

// load the values stored in the file dumpMem.csv output by the wdsp dig dump_mem command into the ADC memory (for all channels on each slot)
$ wdsp dig load_mem -filename=dumpMem.csv

// load a sine wave with 1000 cycles at a scale of 3 into ADC memory starting at address 5 for 128 samples(the default)
$ wdsp dig load_mem -start=5 -filename=sine -cycles=1000 -scale=3

// display reorder information values for M0 to M15
$ wdsp dig reorder display

// to load reorder information from a file saved with the wdsp dig reorder -save command:
$ wdsp dig reorder -load=reorder.txt

// to save reorder information to a file for use with the wdsp dig reorder -load command:
$ wdsp dig reorder -save=reorder.txt

// to save FIR coeffecients for the first slot and segment to the file saveFir.txt for 
// use with the command wdsp dig -loadfir:
$ wdsp dig -savefir=saveFir.txt

// to load FIR coeffecients from the file saveFir.txt created with the command wdsp dig -savefir to 
// all segments and channels for use with the command wdsp dig -loadfir:
$ wdsp dig -loadfir=saveFir.txt

// to clear FPGA pattern generator memory starting at address 0x50 for 1024 addresses
$ wdsp dig load_patgenmem -start=0x50 -samples=1024 -clear

// To plot the data in the digitizer's memory as real values starting at address 0x500 and going to
// address 0x800 in hexadecimal format, with one plot per pin for each slot:
$ wdsp dig plot -capture=real -start=0x500 -samples=2048 -format=hex

// To plot the data in the digitizer's memory, treating the values as IQ pairs but only plotting the I component,
// starting at address 0x50 and going to address 0x64 with values represented in general, or decimal format
// for pin d1a on slot 18 only:
$ wdsp dig plot -capture=ci -start=0x50 -samples=20 -format=general --pins=d1a --slot=18

---------------------------------------------------------------------------

// To display commands and options related to JESD support
$ wdsp jesd [-h | --help]      // To get additional information/help on jesd options available

// To run the do method from dig_reset recipe file:
$ wdsp jesd reset

// To run the sync method from dig_reset recipe file:
$ wdsp jesd sync

// To set the ADC pipeline test mode to generate the checker board test pattern:
$ wdsp jesd -test_mode=chkrbd

---------------------------------------------------------------------------

// To display commands and options related to Switch support
$ wdsp switch [-h | --help]    // To get additional information/help on switch options available

// To display the state of the 100 MHz clock, the digital source input switches and the status of the SAIL_SWITCH_CTL_ERROR bit:
$ wdsp switch -display

// To connect the 100 MHz sine test input
$ wdsp switch -connect=testsine100mhz --pin=d4a --slot=19

---------------------------------------------------------------------------

// To display the Kayak, Sailboat, and CPIn firmware revisions:
$ wdsp fwrevs

---------------------------------------------------------------------------

// To plot the values from the UTP-averaging read-back for pin d1a and slot 18:
$ wdsp utp plot -samples=1024 --pins=d1a --slot=18

// To display the state of registers relating to UTP averaging, including DFA status, capture count, loop count, and over-range status:
$ wdsp utp display

// To dump the content of the UTP-averaging read-back for pin d1a on slot 18:
$ wdsp utp dump_mem --slot=18 --pins=d1a

---------------------------------------------------------------------------
---------------------------------------------------------------------------

Notes to developers who delivers Functional Spec updates / delivery:

Must perform the following once build with new FS is done.

$ target NEW_TARGET_NAME_WITH_FS_DELIVERED
$ cd /vobs/idrivers/dsp/wdsp/inhouse/libs/cp/tools
$ ct co -nc ../decoders.py ../reghelp.py
$ mkdecoders.py > ../decoders.py
$ mkhelp.py > ../reghelp.py
$ ct ci -nc ../decoders.py ../reghelp.py
// Check the changes made to decoders.py and reghelp.py.
// Rebuild your private build
// Verify under simulator and on hardware for new FS changes

---------------------------------------------------------------------------
---------------------------------------------------------------------------
