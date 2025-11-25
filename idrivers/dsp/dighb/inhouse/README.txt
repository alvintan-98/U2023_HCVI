================================================================================
dibhb.py - DIGHB dumper    
================================================================================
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

    cal          - Calibration commands
    decode       - Displays decoded register value
    delay        - Executes delay, given in seconds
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

For help on specific  'command'  type  'help 'command''
For list of commands type help 'commands'



                       Examples of common commands:


================================================================================
help command examples
================================================================================

#dighb.py help regs   -  displays list of DIGHB brick registers in the following form

Name            |  Address | Description                                              
----------------+ ---------+----------------------------------------------------
ADCHSCSR           |  0x0540  | ADC HS CSR IDELAY Control                                         
ADCSPI_CSR         |  0x0530  | ADC HR SPI CSR                                                    
ADCSPI_RD          |  0x0538  | ADC HR SPI Read                                                   
ADCSPI_RD_DMA      |  0x053c  | ADC HR SPI Read DMA                                               

........

#dighb.py help peek  - displays help for peek command
#dighb.py help poke  - displays help for poke command 


================================================================================
peek command examples 
================================================================================
#dighb.py peek LOOP_CNT - displays values of LOOP_CNT register for all pins/channels

Register 'LOOP_CNT'.  Resources : 0-1

    Pin  Site Slot Seg  Ch Resource RAW16     CNT
    ---- ---- ---- --- --- -------- -------- ----
    p1      1   11   1   0 DIG_1    00000000 0000
    p2      1   11   1   1 DIG_2    00000000 0000
    p3      1   11   2   0 DIG_3    00000000 0000
    p4      1   11   2   1 DIG_4    00000000 0000

#dighb.py peek LOOP_CNT --pins=p1 - displays values of SWITCH_A register for 1st pin/channel


Register 'LOOP_CNT'.  Resources : 0-1

    Pin  Site Slot Seg  Ch Resource RAW16     CNT
    ---- ---- ---- --- --- -------- -------- ----
    p1      1   11   1   0 DIG_1    00000000 0000

Valid --pins argument:

p  - stands for p1,p2,p3,p4, 
p1 - stands for Seg1, CH1
p2 - stands for Seg1, CH2
p3 - stands for Seg2, CH1
p4 - stands for Seg2, CH2
seg - stangs for Seg1, Seg2
s1, seg1 - stands for Seg1
s2, seg2 - stands for Seg2
$, seg0 - stangs for Seg0
c - stands for CPLD


================================================================================
poke command examples 
================================================================================
#dighb.py poke LOOP_CNT 10 --pins=p2 - writes value 10 to LOOP_CNT register for Pin/Channel: p2
#dighb.py poke LOOP_CNT 10 --all     - writes value 10 to LOOP_CNT register for all Pins/Channels


================================================================================
trace.py - Enabling/Disabling Register Trace   
================================================================================
#trace.py -enable    - to enables  the register trace  
#trace.py -disable   - to disables the register trace
