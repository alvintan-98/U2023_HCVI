
        Usage:
            [[--]help] command [options] [--pin[s]=<arg>] [--site[s]=<arg>] [--seg[s]=<arg>] [--slot[s]=<arg>] [arguments]
        
        For list of options specific for a 'command' options type  help 'command'
        For list of commands type help commands
        
        Options, common for all commands
        
             -h,--help, help   - Displays help
             -v,-vv,-vvv,-vvvv - Verbose.
        
                 Number of v's specifies verbose level
                 verbose level 1 - prints back command line
                 verbose level 2 - prints back command line and date/time
                 verbose level 3 - for script debugging purposes prints structure of parsed command line.
                 verbose level 4 - prints pins that passed to the command
            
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

    bdadc        - Displays single shot measurement of current and calibartion table
    bddac        - Forces voltage / Displays voltage force and calibartion table
    bdhist       - Displays BDMS history memory
    bdsamples    - Displays BDMS sample memory
    dcal         - Displays/Enables D CAL
    decode       - Displays decoded register value
    delay        - Executes delay, given in seconds
    display      - Displays driver internals
    exec         - Plays command file
    find         - Same as lkup. Searches for registers
    fv           - Forces voltage/ Displays voltage force
    help         - Displays help
    ical         - Displays/Enables I CAL
    lkup         - Searches for registers
    mi           - Takes single measure of current
    mv           - Measure voltage
    peek         - Displays value of register
    pg           - Defines a new pin group. For use in command file
    pins         - Sets default pins. For use in command file
    poke         - Writes value to a specified register'
    print        - Displays string. For use in command file
    readme       - Displays README.txt
    regs         - HTML register help
    ret          - Same as return
    return       - Returns from command file. For use in command file
    seq          - Displays sequencer memory (BDMC_CMD_MEM)
    td           - Displays transient detect setup and hardware status
    tmu          - TMU (WFMS) commands

For help on specific  'command'  type  'help 'command''
For list of commands type help 'commands'

Examples of common commands:

// To get register information
$ at1x help regs             // To get short description of registers
$ at1x help regs | grep CSR  // To get short description of registres with CSR in name
$ at1x find WF_CSR           // To display all enumeraions with WF_CSR
  
  mi  [--force | --all] [--pins=<arg>] [--segs=<arg>] [--slots=<arg>] [--sites=<arg>] - Takes single measure of current
  

// To read individual register / hydrant memory
$ at1x peek STATUS           // To read individual register (STATUS)
$ at1x peek STATUS -num=5    // To read register "num" times
$ at1x peek STATUS -i        // To read individual register (STATUS) and also display bit-chart information
$ at1x peek FPGA_REV         // To read the FPGA_REV register
$ at1x peek FPGA_REV -raw    // To only display raw data (skip interpreting fields)
$ at1x peek WF_SAMP_CNT --pins=<PinName>           // To display WF_SAMP_CNT for <PinName> across all sites
$ at1x peek WF_SAMP_CNT --pins=<PinName> --sites=1 // To display WF_SAMP_CNT for <PinName> for Site=1
$ at1x poke WF_SAMP_MEM_P 0; at1x peek WF_SAMP_MEM --pins=<PinName> --sites=1 --num=10  // To display first 10 samples of WF_SAMP_MEM hydrant memory for given pin/site

// To write individual register / hydrant memory (requires prior address pointer write)
$ at1x poke WF_SAMP_MEM_P 0   // To write a register with value 0
$ at1x poke WF_CSR 0x1000     // To write ABORT (BIT_12) on WF_CSR register
$ at1x poke WF_SAMP_MEM_P 0; at1x poke WF_SAMP_MEM --pins=<PinName> --sites=1 --num=10 0 // To clear first 10 samples of WF_SAMP_MEM hydrant memory for given pin/site

// To operate on BDMS ADC and its calibration support
$ at1x bdadc [--pins=<PinName> --sites=1] // To display BDMS 

// To display driver internal objects
$ at1x display seq                  // To display BDMS sequence manager
$ at1x display mem                  // To display BDMS memory allocator

// To execute WFMS commands
$ at1x tmu --setup   --pins=<PinName> --sites=1         // To display the WFMS setup (Rise/Fall levels and WFMS control register)
$ at1x tmu --results --pins=<PinName> --sites=1         // To display the WFMS result information
$ at1x tmu --dump --samples --pins=<PinName> --sites=1  // To display the WFMS sample information for given Pin, Site
$ at1x tmu --dump --samples --pins=<PinName> --sites=1 --column=1 --comma --sci > waveform_data.csv   // To display the WFMS sample information for given Pin, Site in single column CSV format
$ at1x tmu --dump --tref    --pins=<PinName> --sites=1  // To display the TimeRef sample information for given Pin, Site
$ at1x tmu --dump --samples --pins=<PinName> --sites=1 --format=awav // To generate output in AWAV format

// To execute BDMS ADC (MI) commands
$ at1x bdadc [--pins=<PinName> --sites=1]               // To display BDMS ADC single-shot currrent measurement valuse
$ at1x bdadc --cal                                      // To display BDMS ADC single-shot currrent measurement values along with cal table
$ at1x bdadc --disable [--enable]                       // To disable / enable BDMS ADC calibration (BD_CSR:ICAL_DIS)

// To execute BDMS DAC (FV) commands
$ at1x bddac [--pins=<PinName> --sites=1]               // To display BDMS DAC force setup
$ at1x bddac 3.54                                       // To set BDMS DAC to force 3.54V
$ at1x bddac --cal                                      // To display BDMS DAC force setup along with cal table
$ at1x bddac --disable [--enable]                       // To disable / enable BDMS DAC calibration (BD_CSR:DCAL_DIS)

// To display BDMS sequence acquired MI history memory
$ at1x bdhist [--pins=<PinName> --sites=1]              // To display BDMS sequence controlled measurement history memory
$ at1x bdhist --st=100 --sp=125                         // To dump selected samples

// To display BDMS sequence acquired MI sample memory
$ at1x bdamples [--pins=<PinName> --sites=1]            // To display BDMS sequence controlled measurement sample memory
$ at1x bdamples --raw                                   // To display raw samples (2 words per sample) for the BDMS sample memory

// To decode any register values for set / get
$ at1x decode BD_CSR 0x0040023                          // To decode what does 0x0040023 means for BD_CSR

// To use Transient Detect (TD) DAC for MV on the DUT pins
$ at1x mv                                               // Measure voltage (defaults to -5V to +5V range)
$ at1x mv -50 50                                        // Measure voltage in -50V to +50V range

// To display BDMS sequence memory
$ at1x seq                                              // To display the last executed sequence

// To display transient detect (TD) setup / alams
$ at1x td                                               // To display currrent TD setup / alarms
$ at1x td --enable [--disable]                          // To enable / disable the current TD setup
$ at1x td --enable above 3.0                            // To change TD setup for > 3V
$ at1x td --clear                                       // To clear TD alarms


// To display/change lin driver state
$ at1x lin --drv                                        // Displays LIN driver state
$ at1x lin --drv --vih=12.0      [--all]                // Updates  LDR_DAC_DRIVE_LVL_HI register
$ at1x lin --drv --vil=2.0       [--all]                // Updates  LDR_DAC_DRIVE_LVL_LO register 
$ at1x lin --drv --mode=pattern  [--all]                // Changes driver mode. Valid modes off,pattern,high,low
$ at1x lin --rcv                                        // Displays LIN receiver state
$ at1x lin --rcv --vbus=11.2                            // Changes  LDR_RX_VBUS_CENTER register
$ at1x lin --rcv --vhys=10.2                            // Changes  LDR_RX_VHYST register
$ at1x lin --rcv --mode=pattern  [--all]                // Changes  LIN recieve mode. Valid modes off,pattern,high,low
$ at1x lin --cal                                        // Displays LIN driver calibration table
$ at1x lin --cal  [--enable|--disable]                  // Enables/Disables LIN driver calibration   
