================================================================================
rd - RED_DRAGON dumper    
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

#rd help regs   -  displays list of RED_DRAGON brick registers in the following form

Name            |  Address | Description                                              
----------------+ ---------+----------------------------------------------------
ADC_CONF        |  0x0009  | Port/Dist CPLD ADC A Configuration Register              
ADC_CONFIG      |  0x0040  | MSB ADC Configuration Register                           
ADC_DAT         |  0x000a  | Port/Dist CPLD ADC A Read Data Register                  
ADC_DATA        |  0x0041  | MSB ADC Data Sample Register                             
ANA_MUX         |  0x001a  | Port CPLD Analog Mux pins                                
ATTEN           |  0x0058  | Attenuator Control                                       
BDID            |  0x0000  | MSB ID register reads BOARD ID

........

#rd help peek  - displays help for peek command
#rd help poke  - displays help for poke command 


================================================================================
peek command examples 
================================================================================
#rd peek SWITCH_A  - displays values of SWITCH_A register for all Port Modules:  

Register 'SWITCH_A' (0x0010)

    Pin  Site Slot Mod  Ch Resource RAW16    NOISE_ON SW01 SW15 SW16 SW10 SW17 SW18
    ---- ---- ---- --- --- -------- -------- -------- ---- ---- ---- ---- ---- ----
    m1      1   20   2   1 RF_1     00000042        0    1    0    0    0    1    0
    m2      1   20   3   1 RF_3     00000042        0    1    0    0    0    1    0
    m3      1   20   5   1 RF_5     00000042        0    1    0    0    0    1    0
    m4      1   20   6   1 RF_7     00000042        0    1    0    0    0    1    0


#rd peek -mod=pm1 SWITCH_A - displays values of SWITCH_A register for all Port Module 1:

Register 'SWITCH_A' (0x0010)

    Pin  Site Slot Mod  Ch Resource RAW16    NOISE_ON SW01 SW15 SW16 SW10 SW17 SW18
    ---- ---- ---- --- --- -------- -------- -------- ---- ---- ---- ---- ---- ----
    m1      1   20   2   1 RF_1     00000042        0    1    0    0    0    1    0

valid modules:

msb  - stands for MSB, 
muxa - stands for MUX A Module, 
muxb - stands for MUX B Module,
lo   - stands for LO Module,  
pm1  - stands for Port Module 1, 
pm2  - stands for Port Module 2, 
pm3  - stands for Port Module 3, 
pm4  - stands for Port Module 4,  

================================================================================
poke command examples 
================================================================================

#rd poke -mod=pm1 SWITCH_A 3      - writes value 3 to the SWITCH_A register for all Port Module 1.  
#rd poke -mod=pm1,pm2 SWITCH_A  3 - writes value 3 to the SWITCH_A register for all Port Module 1 and 2.



================================================================================
trace.py - Enabling/Disabling Register Trace   
================================================================================
#trace.py -enable    Enables register trace  
#trace.py -disable   Disables register trace

================================================================================
rdcapy.py - Allows to modify reddragon driver debug flags on the fly (without reloading program).    
================================================================================
rdcapy.py Hw.RedDragon.Debug help    - Displays help 
rdcapy.py Hw.RedDragon.Debug flags=9 - Enables DEBUG TRACE and DEBUG REGISTERS.
rdcapy.py Hw.RedDragon.Debug flags=0 - Disables DEBUG TRACE

