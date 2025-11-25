  
        scpi.py - SCPI server/client for  PXI Quad 4 to 1 RF Multiplexer 3GHz 50 Ohm MCX 40-872-104
            see https://www.pickeringtest.com/en-us/product/quad-4-to-1-rf-mux-mcx-50-ohm
            The SCPI syntax and channel addressing is compatible with Keysight quad 4 to 1 multiplexers:
                ROUTe:CLOSe  (@7104) , where 7 is slot, 1 is mux and 04 is channel. 
    
        Requirements and installation:
            Windows:
                1. Direct IO and VISA (32 & 64-Bit) 
                    http://downloads.pickeringtest.info/downloads/drivers/PXI_Drivers/
                2. Python 2.7
                    https://www.python.org/downloads/release/python-2715/
            Linux:
                1. Python 2.7
                
            The scpi.py Python script does not require  installation. 
            It can be renamed and can run from any folder.

        Usage:
            
          as a SCPI server (Windows):
              pythonw scpi.py --start                         # starts listening service on default interface,  default port (5025)
              pythonw scpi.py --host=:5026 --start            # starts listening service on default interface,  port 5025
              pythonw scpi.py --host=10.10.10.1      --start  # starts listening service on 10.1.1.1 interface, port 5026
              pythonw scpi.py --host=10.10.10.1:5026 --start  # starts listening service on 10.1.1.1 interface, port 5026
              pythonw scpi.py --host=0.0.0.0:5026    --start  # starts listening service on all interfaces, port 5026
             
             Note: Only single instance of server can run properly. 
                   Do not attempt starting another server on another interface or port before stoping currenly running server.
               
           as a SCPI client (Windows/Linux):
              # This would connect the first channel of each of the 4 muxes to the 1 output chanel slot 9
               scpi.py --host=name[:port] 'ROUTe:CLOSe   (@9101, 9201, 9301, 9401)' #9101 - Slot 9, Mux 1, Channel 1
              
              # This would query state of selected channels in slot 9  
               scpi.py --host=name[:port] 'ROUTe:CLOSe ? (@9101, 9201, 9301, 9401)'     
               scpi.py --host=name[:port] 'ROUTe:OPEN ?  (@9101, 9201, 9301, 9401)'   
         
           Extra client options (Windows/Linux):

               scpi.py --start                                # remotely restarts listening service on default interface, default port (5025)
               scpi.py --host=:5026 --start                   # remotely restarts listening service on default interface, port 5025
               scpi.py --host=10.10.10.1      --start         # remotely restarts listening service on 10.1.1.1 interface, port 5026
               scpi.py --host=10.10.10.1:5026 --start         # remotely restarts listening service on 10.1.1.1 interface, port 5026
               scpi.py --host=0.0.0.0:5026    --start         # remotely restarts listening service on all interfaces, port 5026
               
               scpi.py --stop                                 # remotely stops listening service on default interface, default port (5025)
               scpi.py --host=10.10.10.1      --stop          # remotely stops listening service on 10.1.1.1 interface, port 5025
               scpi.py --host=10.10.10.1:5026 --stop          # remotely stops listening service on 10.1.1.1 interface, port 5026
               scpi.py --host=0.0.0.0:5026    --stop          # remotely stops listening service on all interfaces, port 5026 
             
               scpi.py --host=10.10.10.1 --route=9:C1=1,C2=2  # remotely connects mux 1 to output channels 1 and mux 2 to output channel 2 on card 9 
               scpi.py --help                                 # displays help
               scpi.py --doc                                  # opens in browser "https://www.pickeringtest.com/en-us/product/quad-4-to-1-rf-mux-mcx-50-ohm"

        Note: If '.py' extention is not assotiated with Python iterpreter (depends on Windows settings) 
              use 'python scpi.py ..' instead of 'scpi.py ...'.    
          

        Configuration file support (requires python lxml module 'pip --install lxml'):

            On start, server searches for an optional scpi.xml configuration file in current, home, and then script folders. 
            If the server finds the scpi.xml file it uses defaults from it. These defaults can be overriten in comamnd line. 
            For example, usage of option --host=localhost:6011 will owerride host and port specified in the file. 
             
            Example of scpi.xml  file:
                <?xml version="1.0" encoding="UTF-8" ?>
                <defaults>
                  <server>    
                      <host></host>           <!-- IP or host name, 0.0.0.0 for all interfaces, empty for default -->
                      <port>5025</port>       <!-- empty for deault (5025) -->
                      <verbose>0</verbose>    <!-- verbose level -->
                  </server>
                  <route>
                      ROUTE:CLOSE (@9104,9204,9301,9401) <!-- server will execute this request line(s) on startup -->
                  </route>
                </defaults>
             
