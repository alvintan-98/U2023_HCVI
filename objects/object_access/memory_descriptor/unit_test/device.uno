Unison:U1.0:S3.1; /* 5.7 */

/***********************************************************************/
/***                                                                 ***/
/***                    File Name:  device.evo                       ***/
/***                                                                 ***/
/***  The file device.evo provides the information about what tester ***/
/***  resources are to be used, how they are to be used, and the     ***/
/***  connection map of tester resources to device pins              ***/
/***                                                                 ***/
/***********************************************************************/

        /***********************************************************/
        /***             Define Pin Types                        ***/
        /***********************************************************/
        /***                                                     ***/
        /***  This section defines the different types of pins   ***/
        /***  that will be used in the test program. Such as     ***/
        /***  Digital I, O, I/O; Muxed I, O, I/O; Power; and     ***/
        /***  so on. For the sake of consistency, TI programs    ***/
        /***  should always use these four, at a minimum.        ***/
        /***            TI standard predefines:                  ***/
        /***               I - Digital Input PE                  ***/
        /***               O - Digital Output PE                 ***/
        /***              IO - Digital I/O PE                    ***/
        /***             PWR - Device Power Supply               ***/
        /***                                                     ***/
        /***  Put any custom PinTypes to be used here.           ***/
        /***  Critical entries are:                              ***/
        /***  Direction = Input, Output, Bidirectional           ***/
        /***  Mode      = Termination type; NoTerm, PullUp,      ***/
        /***              PullDown. PullUp and PullDown use      ***/
        /***              the programmable load, user must       ***/
        /***              set levels in DC levels.               ***/
        /***  Type      = Type of "instrument"; digital          ***/
        /***              pin is "Norm", power is "Pwr",         ***/
        /***              analog instrument is "Analog"          ***/
        /***  Mux       = For "Norm" only                        ***/
        /***                                                     ***/
        /***********************************************************/

__PinType IN {
	__Direction = Input;
__Type = DigitalPin;
	__Mux = __False;
}


__PinType DUMMY {
   __Direction = Input;
   __Type = NullPin;
   __Mux = __False;
}


        /***********************************************************/
        /***             Define Load Board                       ***/
        /***********************************************************/
        /***                                                     ***/
        /***  AdapterBoard defines the pin connections           ***/
        /***  on the loadboard. AdapterBoard is made             ***/
        /***  up of Pin entries. Critical entries in             ***/
        /***  Pin entries are:                                   ***/
        /***  Name       = Device pin name                       ***/
        /***  Ppid       = Pin number (can be alpha,             ***/
        /***               so BGA coords can be used             ***/
        /***  PinType = Selects a PinType.                       ***/
        /***  Connection = Allows multiple instruments           ***/
        /***               to be assigned to a single            ***/
        /***               pin name. For pure digital            ***/
        /***               test, it is unused, but for           ***/
        /***               mixed-signal, this is                 ***/
        /***               necessary.                            ***/
        /***     TesterCh= Defines the type of "instrument"      ***/
        /***               for this connection. Other types      ***/
        /***               are available for mixed-signal        ***/
        /***               test. These can be array, to          ***/
        /***               support multiple-site test.           ***/
        /***               First site is 1.                      ***/
        /***  XCoord  = Defines coordinates of the               ***/
        /***            picture of the pin on the                ***/
        /***            GUI tool. Optional.                      ***/
        /***  Shape   = Defines shape of picture on              ***/
        /***            the GUI tool. Optional.                  ***/
        /***  Comment = Puts a comment into Packagetool          ***/
        /***            Pin spreadsheet. Optional.               ***/
        /***                                                     ***/
        /***                                                     ***/
        /***  More than one AdapterBoard can be                  ***/
        /***  listed. Correct AdapterBoard will be               ***/
        /***  selected at program load time.                     ***/
        /***                                                     ***/
        /***********************************************************/


__AdapterBoard FT_GHT_490 {
	__Pin { __Name = dummyAddrX9; __XCoord = ( 120,3960); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }}
	__Pin { __Name = dummyAddrX8; __XCoord = ( 240,3960); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyAddrX7; __XCoord = ( 360,3960); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyAddrX6; __XCoord = ( 480,3960); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyAddrX5; __XCoord = ( 600,3960); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyAddrX4; __XCoord = ( 720,3960); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyAddrX3; __XCoord = ( 840,3960); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyAddrX2; __XCoord = ( 960,3960); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyAddrX1; __XCoord = (1080,3960); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyAddrX0; __XCoord = (1200,3960); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyAddrY3; __XCoord = ( 120,4080); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyAddrY2; __XCoord = ( 240,4080); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyAddrY1; __XCoord = ( 360,4080); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyAddrY0; __XCoord = ( 480,4080); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyDataQ087; __XCoord = (1080,4200); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyDataQ086; __XCoord = (1200,4200); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyDataQ085; __XCoord = (1320,4200); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyDataQ084; __XCoord = (1440,4200); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyDataQ083; __XCoord = (1560,4200); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyDataQ082; __XCoord = (1680,4200); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyDataQ081; __XCoord = (1800,4200); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyDataQ080; __XCoord = (1920,4200); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyDataQ079; __XCoord = ( 120,4320); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyDataQ078; __XCoord = ( 240,4320); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyDataQ077; __XCoord = ( 360,4320); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyDataQ076; __XCoord = ( 480,4320); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyDataQ075; __XCoord = ( 600,4320); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyDataQ074; __XCoord = ( 720,4320); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyDataQ073; __XCoord = ( 840,4320); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyDataQ072; __XCoord = ( 960,4320); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyDataQ071; __XCoord = (1080,4320); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyDataQ070; __XCoord = (1200,4320); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyDataQ069; __XCoord = (1320,4320); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyDataQ068; __XCoord = (1440,4320); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyDataQ067; __XCoord = (1560,4320); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyDataQ066; __XCoord = (1680,4320); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyDataQ065; __XCoord = (1800,4320); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyDataQ064; __XCoord = (1920,4320); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyDataQ063; __XCoord = ( 120,4440); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyDataQ062; __XCoord = ( 240,4440); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyDataQ061; __XCoord = ( 360,4440); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyDataQ060; __XCoord = ( 480,4440); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyDataQ059; __XCoord = ( 600,4440); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyDataQ058; __XCoord = ( 720,4440); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyDataQ057; __XCoord = ( 840,4440); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyDataQ056; __XCoord = ( 960,4440); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyDataQ055; __XCoord = (1080,4440); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyDataQ054; __XCoord = (1200,4440); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyDataQ053; __XCoord = (1320,4440); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyDataQ052; __XCoord = (1440,4440); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyDataQ051; __XCoord = (1560,4440); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyDataQ050; __XCoord = (1680,4440); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyDataQ049; __XCoord = (1800,4440); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyDataQ048; __XCoord = (1920,4440); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyDataQ047; __XCoord = ( 120,4560); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyDataQ046; __XCoord = ( 240,4560); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyDataQ045; __XCoord = ( 360,4560); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyDataQ044; __XCoord = ( 480,4560); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyDataQ043; __XCoord = ( 600,4560); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyDataQ042; __XCoord = ( 720,4560); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyDataQ041; __XCoord = ( 840,4560); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyDataQ040; __XCoord = ( 960,4560); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyDataQ039; __XCoord = (1080,4560); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyDataQ038; __XCoord = (1200,4560); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyDataQ037; __XCoord = (1320,4560); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyDataQ036; __XCoord = (1440,4560); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyDataQ035; __XCoord = (1560,4560); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyDataQ034; __XCoord = (1680,4560); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyDataQ033; __XCoord = (1800,4560); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyDataQ032; __XCoord = (1920,4560); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyDataQ031; __XCoord = ( 120,4680); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyDataQ030; __XCoord = ( 240,4680); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyDataQ029; __XCoord = ( 360,4680); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyDataQ028; __XCoord = ( 480,4680); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyDataQ027; __XCoord = ( 600,4680); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyDataQ026; __XCoord = ( 720,4680); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyDataQ025; __XCoord = ( 840,4680); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyDataQ024; __XCoord = ( 960,4680); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyDataQ023; __XCoord = (1080,4680); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyDataQ022; __XCoord = (1200,4680); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyDataQ021; __XCoord = (1320,4680); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyDataQ020; __XCoord = (1440,4680); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyDataQ019; __XCoord = (1560,4680); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyDataQ018; __XCoord = (1680,4680); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyDataQ017; __XCoord = (1800,4680); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyDataQ016; __XCoord = (1920,4680); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyDataQ015; __XCoord = ( 120,4800); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyDataQ014; __XCoord = ( 240,4800); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyDataQ013; __XCoord = ( 360,4800); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyDataQ012; __XCoord = ( 480,4800); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyDataQ011; __XCoord = ( 600,4800); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyDataQ010; __XCoord = ( 720,4800); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyDataQ009; __XCoord = ( 840,4800); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyDataQ008; __XCoord = ( 960,4800); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyDataQ007; __XCoord = (1080,4800); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyDataQ006; __XCoord = (1200,4800); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyDataQ005; __XCoord = (1320,4800); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyDataQ004; __XCoord = (1440,4800); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyDataQ003; __XCoord = (1560,4800); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyDataQ002; __XCoord = (1680,4800); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyDataQ001; __XCoord = (1800,4800); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Pin { __Name = dummyDataQ000; __XCoord = (1920,4800); __Shape = 16; __PinType = DUMMY; __Connection[0] { }}
	__Background {
		__Data = (4,1,3432,1872,50,50,4,3,3,0,0,0,0,0,0,0);
	}
}


