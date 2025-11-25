//
// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
//
// Author: Todd Kemmerling
// Module: AdapterBoard.cxx
// Created: Jun 07, 1995
// Description:
//
// 08/31/95 -AL-  Added FarmPecsInstalled[] array.
//
// 02/26/96 -mm-  Added ASPUHR Support
//
// 05/29/96 -IA-  Added PinGroup FailPins For TVER
//
// 11/21/96 -AL-  Added filtering out capability for high speed PWT.
//
// 06/20/00 -WRB  Adjusted pathing for SystemFile used in simulator mode
//
// 07/28/00 -BS-  Added setw() and setfill() to left-fill pin and group numbers in order
//                that the pins/groups will appear in ascending sequence when displayed
//                (SPR LTXun12212)
//
// 08/17/00 -WRB  Added statments to routine GenPinGroups() to address need for pin definitions in
//                groups associated with Head 2.  Also, removed statements and conditional terms
//                which are clearly purposeless.  Note:  It is bad programming practice to simply
//                copy and paste code segments for the sole reason that they work.  It is often the
//                case that such code segments contain statements which are without purpose relative
//                to the justification for such code copying, and it is the job of the programmer to
//                remove such purposeless code from the copied segment.  This is the difference between
//                a bad programmer and a good programmer!
//
//
// Feb.27.01 AJI  Added Get_Actual_No_of_Heads function to get the no of heads defined in the user_config
//                (SPR :- LTXun15383)
// 08/13/01  ming LTXun16180: LTX_TESTER_TYPE replaced with TESTER.

#include "AdapterBoard.hxx"
#include "baseline.hxx"
#include "EVATrans.hxx"
#include <stdlib.h>
#include <fstream.h>
#include <iomanip.h>

#include <stdio.h>

#pragma  disable_warn                  // Required to suppress warning in rogue wave software

#include <rw/ctoken.h>
#include <rw/tvdlist.h>



#define DNT_MAX_FARMS   64
#define OTHER_MAX_FARMS 32


#define DCV_MAX_PECS    64
#define MaxDutps         4
#define MaxAspuHrs      64

#define FIRST_HVDP_PEC  32
#define HVDP_OFFSET      8

// Global variables exported from this module

long baseline;
int  baselineSeen;
int  foundCBIFGL = 0;
long diagEngrBaseline;
int  MaxThisTesterPins;
int  MaxFarms = -1;

int  foundHvdpFarm;
long FirstHvdpFarm = 0; // make sure this is a bd num,
                        // not chan num as given in user_config file

int* FarmInstalled     = 0;
int* FarmPecsInstalled = 0;


typedef RWTValDlist<RWCString> TokenList;


// Local Globals

static int HR_HeadOne[MaxAspuHrs];
static int HR_HeadTwo[MaxAspuHrs];
static int Analog[MaxDutps];
static int HeadTwo[DCV_MAX_PECS];
static int HeadOne[DCV_MAX_PECS];

static int LastHvdpFarm  = 0;

// Local Functions

static void InitDataStructures();

static void ReadSystemFile();
static void ParseBaseline(TokenList& tok);
static int  IsFarm( RWCString &String );
static int  StringToInt( RWCString &String );

static void GenAdaptObject();
static void GenPinGroups();

static int  Get_Actual_No_of_Heads();

void AdtBdPinGrps() {

  InitDataStructures(); ReadSystemFile();

  if (dcvType != TimingVer && dcvType != CtmuDiag) GenAdaptObject();

  GenPinGroups();
  }


static void InitDataStructures() {
int Cnt;

  switch (tester.type()) {
    case DNTester :
    case Vx125    :
    case Vx250    :
    case Vx500    : MaxFarms = DNT_MAX_FARMS;   MaxThisTesterPins = MaxTesterPins; break;

    default       : MaxFarms = OTHER_MAX_FARMS; MaxThisTesterPins = OtherMaxTesterPins; 
                    break;
    }
  
  FarmInstalled     = new int [  MaxFarms ];
  FarmPecsInstalled = new int [  MaxFarms ];
  
  for (Cnt = 0; Cnt < MaxAspuHrs; Cnt++) {HR_HeadOne[ Cnt ] = 0; HR_HeadTwo[ Cnt ] = 0;}
  
  for (Cnt = 0; Cnt < MaxFarms; Cnt++ ) 
                                   {FarmInstalled[ Cnt ] = 0; FarmPecsInstalled[ Cnt ] = 0;}
  
  for ( Cnt = 0; Cnt < DCV_MAX_PECS; Cnt++ ) {HeadOne[ Cnt ] = 0; HeadTwo[ Cnt ] = 0;}
  
  for ( Cnt = 0; Cnt < MaxDutps; Cnt++ ) Analog[ Cnt ] = 0;
  }


// Read System File and determine:
//  baseline for system

static void ReadSystemFile() {
ifstream  SysFile;
char*     p;
RWCString FileName;

int no_of_heads = Get_Actual_No_of_Heads();
  
  for ( int i = 1; i < 3; i++ ) {
    switch (i) {
      //case 0: FileName = "./SystemFile"; break;             // General Default case - for SW 
                                                            // debugging - also non-std 
                                                            // environment

      case 1: p = getenv( "LTXHOME" );                      // Obtain path from system 
                                                            // variable - for Customer 
                                                            // environment
              if (!p) p = "/opt/ltx/ltx_os"; FileName = p;  // If system variable not 
                                                            // defined, use default path 
                                                            // prefix
              FileName += "/testers/";                      // This is not part of variable 
                                                            // LTXHOME
              p = getenv( "LTX_TESTER" );  if (!p) continue;
              
              FileName += p; FileName += "/pwrup/SystemFile"; break;

      case 2: p = getenv( "LTXHOME" );
              if (!p) p = "/opt/ltx/ltx_os"; FileName = p;
              FileName += "/default_sims/HF_sim/pwrup/SystemFile";  // For simulation 
                                                                    // environment
              break;
      }
      
    SysFile.open(FileName.data(), ios::in | ios::nocreate);
    
    if (SysFile) break;
    
    SysFile.close();
    }
  
  // At this point we have the SystemFile open and ready for reading.
  
  RWCString Buf;
  
  baselineSeen = FALSE; baseline = MinBaseline; diagEngrBaseline = 0; foundHvdpFarm = FALSE;
  
  int       FarmFlag = 0;

  while (!SysFile.eof() && Buf.readLine(SysFile)) {

    RWCTokenizer Tokenizer(Buf);
    TokenList    tokenList;
    RWCString    token;
    
    while (!(token = Tokenizer()).isNull()) tokenList.insert( token );
    
    ParseBaseline(tokenList);
    
   if (tokenList.entries() == 1) {
      if (tokenList[0] == "END") FarmFlag = 0;
      if (tokenList[0] == "DNT") FarmFlag = 1;
      if (tokenList[0] == "VX250") FarmFlag = 2;
      if (tokenList[0] == "VX500") FarmFlag = 3;
      if (tokenList[0] == "VX125") FarmFlag = 4;
    }

    if (tokenList.entries() == 11) {

      if (tokenList[10] == "INSTALLED" || tokenList[10] == "IN_CONFIG" ) {
        
        // This is the DSPC section

        if (tokenList[0] == "PEBDID") {
          
          static int CompanionPin = -1;

          if (tokenList[7] == "EVb_ASPU_HR" || tokenList[7] == "EVb_ASPU_HS") {
            
            // I am an ST Pin Card        
            
            if ( (StringToInt(tokenList[5]) % 2) == 0) 
                                               CompanionPin = StringToInt(tokenList[5]) + 1;

            else {                                  // Fix the one before me.
              CompanionPin = -1;

              if (tokenList[2] == "HEAD_1") {
                
                if ( tokenList[4] == "0" ) 
                     HeadOne[StringToInt(tokenList[5]) - 1]            = 0;
                else HeadOne[StringToInt(tokenList[5]) + MaxFarms - 1] = 0;
                }
              else {
                if ( tokenList[4] == "0" ) 
                     HeadTwo[StringToInt(tokenList[5]) - 1]            = 0;
                else HeadTwo[StringToInt(tokenList[5]) + MaxFarms - 1] = 0;
                }
              }

            // Set up the HR's 

            if ( tokenList[2] == "HEAD_1" ) {
              if ( tokenList[4] == "0" )
                   HR_HeadOne[StringToInt(tokenList[5])]            = 1;
              else HR_HeadOne[StringToInt(tokenList[5]) + MaxFarms] = 1;
              }
            else {
	      if(no_of_heads > 1 )
		{
		  if (tokenList[4] == "0") 
		    HR_HeadTwo[ StringToInt( tokenList[5] )  ] = 1;
		  else HR_HeadTwo[ StringToInt(tokenList[5]) + MaxFarms] = 1;
		}
	    }
	  }
          //jrm          
          else if (tokenList[7] == "EVb_PECHV") { // I am an HVDP
              if (tokenList[2] == "HEAD_1") {
                
                if ( tokenList[4] == "0" ) 
                     HeadOne[StringToInt(tokenList[5])]            = 2;
                else HeadOne[StringToInt(tokenList[5]) + MaxFarms] = 2;
                }
              else {
		if(no_of_heads > 1 )
		  {
		    if ( tokenList[4] == "0" ) 
		      HeadTwo[StringToInt(tokenList[5])]            = 2;
		    else HeadTwo[StringToInt(tokenList[5]) + MaxFarms] = 2;
		  }
	      }
	  }
          //jrm          
          else {  // I am a real DSPC
            if (!(StringToInt(tokenList[5]) == CompanionPin)) { 
              // I am not a Companion Pin to and ST Card

              if ( tokenList[2] == "HEAD_1" ) {
                if ( tokenList[4] == "0" ) 
                     HeadOne[StringToInt(tokenList[5])]            = 1;
                else HeadOne[StringToInt(tokenList[5]) + MaxFarms] = 1;
                }
              else {
		if(no_of_heads > 1 )
		  {
		    if ( tokenList[4] == "0" )
		      HeadTwo[StringToInt(tokenList[5])]            = 1;
		    else HeadTwo[StringToInt(tokenList[5]) + MaxFarms] = 1;
		  }
	      }
	    }

            else CompanionPin = -1;
            }
          } // End of DSPC section

        //check for CBIFGL2 or newer
        else if( !foundCBIFGL && (strncasecmp(tokenList[7], "EVb_CBIFGL", 10) == 0) )
           foundCBIFGL = TRUE;
        
        // DUTP Section

        else if (tokenList[0] == "PSBID") {
          
          if ( tokenList[4] == "0" ) Analog[StringToInt(tokenList[5])]     = 1;
          else                       Analog[StringToInt(tokenList[5]) + 2] = 1;
          }


        // FARM Section

        else if (IsFarm(tokenList[0])) {                    // Must be last in else if list
          if (tester.type() == FarmFlag || (tester.type() == Vx250 && FarmFlag
== 1) || FarmFlag == 0){
          int index = StringToInt(tokenList[5]);
          int FarmVal = 1;
          int tpa_0 = ((tokenList[4] == "0") ? TRUE : FALSE);
          int tpa_1 = ((tokenList[4] == "1") ? TRUE : FALSE);
          
          if (foundHvdpFarm && tpa_0 && (index >= FirstHvdpFarm))// only on tpa#0 for now
              FarmVal = 2;
          
          if (tester.type() != Vx125)
          {
            if (tpa_0) FarmInstalled[index] = FarmVal;
            else if (tpa_1) FarmInstalled[index + MaxFarms] = FarmVal;
          }
          else
          {
            if (tpa_0)
            {
               FarmInstalled[index * 2] = FarmVal;
               FarmInstalled[index * 2 + 1] = FarmVal;
            }
            else if (tpa_1)
            {
               FarmInstalled[index * 2 + MaxFarms] = FarmVal;
               FarmInstalled[index * 2 + 1 + MaxFarms] = FarmVal;
            }
          }
//           if (tokenList[4] == "0") FarmInstalled[StringToInt(tokenList[5])] = 1;
//           if (tokenList[4] == "1") FarmInstalled[StringToInt(tokenList[5]) + MaxFarms] = 1;
          }

          } // End of Farm
        } // Installed
      }
    
    Buf = ""; tokenList.clear();
    }
  
  SysFile.close();    
  }

static void ParseBaseline(TokenList& tokenList) {
int         limit;
const char* token;
char*       endptr;
long        v;
int         i;

  if (baselineSeen) return;

  limit = tokenList.entries() - 1;

  for (i = 0; i < limit; i++) {
    
    token = tokenList[i].data();

    if (*token == '!') return;

    if (strcasecmp(token, "baseline") == 0) {
      
      v = strtol(tokenList[i+1].data(), &endptr, 10);   
      
      if (!*endptr && v < DiagEngrBaseline) baseline = v;

      baselineSeen = TRUE;
      }
    else if (strcasecmp(token, "hvdp_farm") == 0) {
      
      v = strtol(tokenList[i+1].data(), &endptr, 10);   if (!*endptr) FirstHvdpFarm = v;

      foundHvdpFarm = TRUE;
      }
    }
  }


static int IsFarm(RWCString& String) {
  
  switch (tester.type()) {
    case DNTester :
    case Vx125    :
    case Vx250    :
    case Vx500    : return String == "FABID";

    default       : return FALSE;
    }
  }


static int StringToInt( RWCString &String )
{
    int rval = atoi( String.data() );
    return rval;
}

    

static void GenAdaptObject()
{
int* Points      = new int[MaxFarms];
int  data        = 0; 
int  X	         = 0;
int  Y	         = 0;
int  PinsPerFarm; 
int  HvdpFarm    = 0;
int  LastCnt;
int  LastChan; 
 
    for ( int i = 0; i < MaxFarms; i++, data += 120 ) Points[i] = data;

    switch (tester.type()) {
      case DNTester :
      case Vx125    :
      case Vx250    :
      case Vx500    : PinsPerFarm = 16; break;

      default       : PinsPerFarm = 0; break;
      }

    // Start Building the AdapterBoard Object

    cout << "AdapterBoard DiagDevice {\n";
    
    int Cnt = 0;
    for ( Cnt = 0; Cnt < DCV_MAX_PECS; Cnt++ )
    {
        int Start, Start_2, End;

	if ( HeadOne[ Cnt ] ==  1 || HeadTwo[ Cnt ] ==  1 )
	{
            switch (tester.type()) {
              case DNTester :
              case Vx125    :
              case Vx250    :
              case Vx500    : Start = Cnt * 16; End = Start + 16; break;
  
              default       : Start = Cnt *  8; End = Start +  8; break;
              }

	    if ( FarmInstalled[ Start / PinsPerFarm ] == 1 )
	    {
		while ( Start < End )
		{
						  // Make a pin
                    cout << "\tPin { Name = CH";
                    cout << setw(4) << setfill('0') << Start;
		    cout << "; TesterCh = ";
		    cout << setw(4) << setfill('0') << Start;
		    cout << "; XCoord = (";
		    cout << Points[ X ];
		    cout << ",";
		    cout << Points[ Y ];
		    cout << "); Shape = 16; PinType = InOut; }\n";
		    X++;
		    if ( X == 32 )
		    {
			X = 0;
			Y++;
			if ( Y == 32 )
			{
			    Y = 0;
			}
		    }
		    Start++;
		}
	    }
	}
        //jrm
        else if ( HeadOne[ Cnt ] ==  2 || HeadTwo[ Cnt ] ==  2) {
            if (foundHvdpFarm) { // was the first hvdp farm specified
                if (!HvdpFarm) { // has the first hvdp farm been seen
                    int lcloff = 0;
                    int idx = Cnt - FIRST_HVDP_PEC;
                    LastHvdpFarm = FirstHvdpFarm;// /PinsPerFarm;
                    if (idx > 0) //was the first Hvdp Farm slot(s) "NOT_IN_CONFIG"
                        lcloff = idx * HVDP_OFFSET;
                    LastChan = (LastHvdpFarm * 16) + lcloff;
                    LastHvdpFarm += ((idx > 0) ? (idx >> 1) : 0);
                    HvdpFarm = TRUE;
                }
                else if ((Cnt - LastCnt)>>1) { //(LastHvdpFarm < (MaxFarms-1)) 
                    LastHvdpFarm += ((Cnt - LastCnt)>>1);
                    LastChan += ((Cnt - LastCnt -1) * HVDP_OFFSET);
                }

                switch (tester.type()) {
                  case DNTester :
                  case Vx125    :
                  case Vx250    :
                  case Vx500    :
                  default       : Start = Cnt * 16; End = Start +  HVDP_OFFSET; Start_2 = LastChan; break;
                }

	        if ( HvdpFarm && ( FarmInstalled[ LastHvdpFarm ] == 2 ))
	        {
                    while ( Start < End )
		    {  // Make a pin                
                        cout << "\tPin { Name = CH";
		        cout << setw(4) << setfill('0') << Start_2;//++;
                        
		        cout << "; TesterCh = HV";
		        cout << setw(4) << setfill('0') << Start;//++;
		        cout << "; XCoord = (";
		        cout << Points[ X ];
		        cout << ",";
		        cout << Points[ Y ];
		        cout << "); Shape = 16; PinType = InOut; }\n";
		        X++;
		        if ( X == 32 ) {
                            X = 0;
                            Y++;
			    if ( Y == 32 ) {
			        Y = 0;
                            }
                        }
		        Start++; Start_2++;
                    }
                    LastChan = Start_2;
                }
                LastCnt = Cnt;
            }
        }
        //jrm
        if ( HR_HeadOne[ Cnt ] ==  1 || HR_HeadTwo[ Cnt ] ==  1 )
        {
	    int FarmIndex = Cnt/2;
 
	    if ( FarmInstalled[ FarmIndex ] == 1 )
	    {    
		 // Make an HR pin
                cout << "\tPin { Name = HR";
                cout << Cnt;
                cout << "; TesterCh = ";
                cout << (Cnt/2)*16 + (Cnt % 2);
                cout << "; XCoord = (";
                cout << Points[ X ];
                cout << ",";
                cout << Points[ Y ];
                cout << "); Shape = 16; PinType = InOut; }\n";
                X++;
                if ( X == 31 )
                {
                    X = 0;
                    Y++;
                    if ( Y == 31 )
                    {
                        Y = 0;
                    }
                }
	    }
	}    
    }
    
    X	  = 0;
    Y	  = 1;
    
    int PsPos = 120;
    
    for ( Cnt = 0; Cnt < MaxDutps; Cnt++ )
    {
	if ( Analog[ Cnt ] ==  1)
	{
         //  Make a Dutp
	    cout << "\tPin { Name = Vcc";
	    cout <<  X;
	    cout << "; TesterCh = PS";
	    cout << ( X + 1 );
	    cout << "; Ppid = \"pwr";
	    cout << X ;
	    cout << "\"; XCoord = (4000,";
	    cout << PsPos;
	    cout << "); Shape = 16; PinType = power_pin; }\n";
	    PsPos = PsPos + 120;
	    cout << "\tPin { Name = Vcc";
	    cout << Y;
	    cout << "; TesterCh = PS";
	    cout << ( Y + 1 );
	    cout << "; Ppid = \"pwr";
	    cout << Y;
	    cout << "\"; XCoord = (4000,";
	    cout << PsPos;
	    cout << "); Shape = 16; PinType = power_pin; }\n";
	    PsPos = PsPos + 120;
	}
	X = X + 2;
	Y = Y + 2;
    }
    
    // Close The Object
    
    cout << "}\n";
    cout.flush();
    
    delete [] Points;
}


static void GenPinGroups()
{
    int Idx		 = 0;
    int Idx1		 = 0; 
    int Idx2		 = 0; 
    int Start		 = 0;
    int End		 = 0; 
    int Start_2		 = 0;
    int End_2		 = 0; 

    //  Make FARM pin groups
    
    cout << "\n";
    
    int NumberOfPins = 0;
    int FarmOffset;
    register int Cnt;
    
    switch (tester.type()) {
      case DNTester :
      case Vx125    :
      case Vx250    :
      case Vx500    : FarmOffset = 16; break;

      default       : FarmOffset =  0; break;
      }

    for ( Cnt = 0; Cnt < MaxFarms; Cnt++ )
    {
	if ( FarmInstalled[ Cnt ] ==  1)
	{
	    Start = ( Cnt * FarmOffset );
            End	= Start + FarmOffset;
	    
            switch (tester.type()) {
              case DNTester :
              case Vx125    :
              case Vx250    :
	       case Vx500    : Idx  = Cnt; /* Idx1 = Cnt; */ break;                 // WRB 08172000 Removed for non-functionality

	       default       : Idx  = 0; /*  Idx1  = 0; */ break;                   // WRB 08172000 Removed for non-functionality
              }
	    
            if  ( (( HeadOne[Idx] == 1 ) /* && ( HeadOne[ Idx1 ] == 1 ) */ ) ||    // WRB 08172000 Removed for non-functionality
                  (( HeadTwo[Idx] == 1 ) /* && ( HeadTwo[ Idx1 ] == 1 ) */ ) )     // WRB 08172000 Removed for non-functionality
	    {
                cout << "PinGroup FARM_" ;
                cout << setw(4) << setfill('0') << Start << "_" ;
                cout << setw(4) << setfill('0') <<  ( End - 1 ) << "{\n";
		cout << "\tGroup = Expr { String = \"CH" << setw(4) << setfill('0') << Start;
		Start++;
		while ( Start < End )
		{
                   cout << "+CH" << setw(4) << setfill('0') << Start;                   
		   Start++;
		   NumberOfPins++;
		}
		cout << "\"; }\n}\n\n";
	    }
        }
        //jrm
        else if ( FarmInstalled[ Cnt ] ==  2)
            {
            int FirstPec  = 0;
            int SecondPec = 0;
            
            // Hvdp Farms will support two Hvdp Pecs
            Idx  = (Cnt - FirstHvdpFarm);// Offset from the first Hvdp Farm 
            Idx2 = Idx1 = FIRST_HVDP_PEC + Idx*2;  // Associative index into HeadXXX arrays
            Idx2++;
            
            if (( HeadOne[Idx1] == 2 ) || ( HeadTwo[Idx1] == 2 )) {
                FirstPec = TRUE;
                Start = ( Cnt * FarmOffset );
                End   = Start + HVDP_OFFSET;
            }
            if (( HeadOne[Idx2] == 2 ) || ( HeadTwo[Idx2] == 2 )) {
                SecondPec = TRUE;
                Start_2 = ( Cnt * FarmOffset ) + HVDP_OFFSET;
                if (!FirstPec)
                    Start = Start_2;
                End  = Start_2 + HVDP_OFFSET;
            }
            
            if (FirstPec || SecondPec) {
                cout << "PinGroup FARM_HV_" << setw(4) << setfill('0') << Start << "_" ;
                cout << setw(4) << setfill('0') <<  ( End - 1 ) << "{\n";
		cout << "\tGroup = Expr { String = \"CH" << setw(4) << setfill('0') << Start;
		Start++;
		while ( Start < End )
		{
		    cout << "+CH" << setw(4) << setfill('0') << Start;
		    Start++;
		    NumberOfPins++;
		}
		cout << "\"; }\n}\n\n";                
            }
                
	}//jrm
    }


    // This nulls the data array for active pins

    int ActivePinsOne[MaxTesterPins];
    int ActivePinsTwo[MaxTesterPins];

    for ( Cnt = 0; Cnt < MaxThisTesterPins; Cnt++ )
    {
	ActivePinsOne[ Cnt ] = 0;
	ActivePinsTwo[ Cnt ] = 0;
    }


    // DiagAllPIns

    cout << "PinGroup DiagAllPins{\n";
    cout << "\tGroup = Expr { String = \"";
    
    int PlusRequired = 0;
    
    for ( Cnt = 0; Cnt < MaxFarms; Cnt++ )
    {
	Start = Cnt * FarmOffset;
	End	  = Start + FarmOffset;
	if ( FarmInstalled[ Cnt ] ==  1) {

            switch (tester.type()) {
              case DNTester :
              case Vx125    :
              case Vx250    :
              case Vx500    : Idx  = Cnt; /* Idx1 = Cnt; */ break;    // WRB 08172000 Removed for non-functionality
  
              default       : Idx  = 0;  /*  Idx1  = 0; */ break;    // WRB 08172000 Removed for non-functionality
              }
  	    
            if  (( HeadOne[Idx] == 1 ) /*  && ( HeadOne[ Idx1 ] == 1 ) */ )     // WRB 08172000 Removed for non-functionality
	    {
                FarmPecsInstalled[ Cnt ] = 1; //initialize installed array for TH1
		if ( PlusRequired == 1)
		{
		    cout << "+";
		}
                cout << "FARM_" << setw(4) << setfill('0') << Start << "_" << setw(4) << setfill('0') << (End - 1);
		PlusRequired = 1;
		for ( int pin = Start; pin < End; pin++ )
		{
		    ActivePinsOne[ pin ] = 1;
		}
	    }
	}
    }
    
    cout << "\"; }\n}\n\n";


    // DiagAllPInsH2

    cout << "PinGroup DiagAllPinsH2{\n";
    cout << "\tGroup = Expr { String = \"";
    
    PlusRequired = 0;
    
    for ( Cnt = 0; Cnt < MaxFarms; Cnt++ )
    {
	Start = Cnt * FarmOffset;
	End   = Start + FarmOffset;
	
        if ( FarmInstalled[ Cnt ] ==  1) {

            switch (tester.type()) {
              case DNTester :
              case Vx125    :
              case Vx250    :
              case Vx500    : Idx  = Cnt; /* Idx1 = Cnt; */ break;    // WRB 08172000 Removed for non-functionality
  
              default       : Idx  = 0;  /* Idx1  = 0; */   break;    // WRB 08172000 Removed for non-functionality
              }

	    if  (( HeadTwo[Idx] == 1 ) /* && ( HeadTwo[ Idx1 ] == 1 ) */ )    // WRB 08172000 Removed for non-functionality
	    {
                FarmPecsInstalled[ Cnt ] = 1; //initialize installed array for TH2   WRB 08172000
		if ( PlusRequired == 1)
		{
		    cout << "+";
		}
                cout << "FARM_" << setw(4) << setfill('0') << Start << "_" << setw(4) << setfill('0') << (End - 1);
		PlusRequired = 1;
		for ( int pin = Start; pin < End; pin++ )
		{
		    ActivePinsTwo[ pin ] = 1;
		}

	    }
	}
    }
    
    cout <<  "\"; }\n}\n\n";


    // CTMUPins

    cout << "PinGroup CTMUPins{\n";
    cout << "\tGroup = Expr { String = \"";
    
    PlusRequired = 0;
    
    for ( Cnt = 0; Cnt < MaxFarms; Cnt++ )
    {
      if (Cnt < 16)
	{
	Start = Cnt * FarmOffset;
	End	  = Start + FarmOffset;
	if ( FarmInstalled[ Cnt ] ==  1) {

            switch (tester.type()) {
              case DNTester :
              case Vx125    :
              case Vx250    :
              case Vx500    : Idx  = Cnt; /* Idx1 = Cnt; */ break;    // WRB 08172000 Removed for non-functionality
  
              default       : Idx  = 0;   /* Idx1  = 0;  */ break;    // WRB 08172000 Removed for non-functionality
              }
  	    
            if  (( HeadOne[Idx] == 1 ) /* && ( HeadOne[ Idx1 ] == 1 ) */ )    // WRB 08172000 Removed for non-functionality
	    {
		if ( PlusRequired == 1)
		{
		    cout << "+";
		}
                cout << "FARM_" << setw(4) << setfill('0') << Start << "_" << setw(4) << setfill('0') << (End - 1);
		PlusRequired = 1;
	    }
	}
	}
    }
    
    cout << "\"; }\n}\n\n";


    // CTMUPinsH2

    cout << "PinGroup CTMUPinsH2{\n";
    cout << "\tGroup = Expr { String = \"";
    
    PlusRequired = 0;
    
    for ( Cnt = 0; Cnt < MaxFarms; Cnt++ )
    {
      if (Cnt < 16)
	{
	Start = Cnt * FarmOffset;
	End   = Start + FarmOffset;
	
        if ( FarmInstalled[ Cnt ] ==  1) {

            switch (tester.type()) {
              case DNTester :
              case Vx125    :
              case Vx250    :
              case Vx500    : Idx  = Cnt; /* Idx1 = Cnt; */ break;    // WRB 08172000 Removed for non-functionality
  
              default       : Idx  = 0;   /* Idx1  = 0;  */ break;    // WRB 08172000 Removed for non-functionality
              }

	    if  (( HeadTwo[Idx] == 1 ) /* && ( HeadTwo[ Idx1 ] == 1 ) */ )    // WRB 08172000 Removed for non-functionality
	    {
		if ( PlusRequired == 1)
		{
		    cout << "+";
		}
                cout << "FARM_" << setw(4) << setfill('0') << Start << "_" << setw(4) << setfill('0') << (End - 1);
		PlusRequired = 1;

	    }
	}
	}
    }
    
    cout <<  "\"; }\n}\n\n";


    // PPMU Pins Head One

    cout << "PinGroup PPMUPinsH1 {\n";
    cout << "\tGroup = Expr { String = \"";

    int Odd  = 1;
    int Even = 0;
    int plus = 0;
    
    for ( Cnt = 0; Cnt < MaxThisTesterPins; Cnt++ )
    {
	if (( ActivePinsOne[ Cnt] == 1 ) && (( Odd == Cnt ) || ( Cnt == Even )))
	{
	    if ( plus == 1 )
	    {
		cout <<(  "+");
	    }
	    cout << "CH" << setw(4) << setfill('0') << Cnt ;
	    plus = 1;
	}
	if ( Odd == Cnt )
	{
	    Odd	+= 16;
	}
	if ( Cnt== Even )
	{
	    Even += 16;
	}
    }
    
    cout << "\"; }\n}\n\n";


    // PPMU Pins H2

    cout <<  "PinGroup PPMUPinsH2 {\n";
    cout <<  "\tGroup = Expr { String = \"";
    
    Odd	 = 1;
    Even = 0;
    plus = 0;
    
    for ( Cnt = 0; Cnt < MaxThisTesterPins; Cnt++ )
    {
	if (( ActivePinsTwo[ Cnt] == 1 ) && (( Odd == Cnt ) || ( Cnt == Even )))
	{
	    if ( plus == 1 )
	    {
		cout << "+";
	    }
	    cout << "CH" << setw(4) << setfill('0') << Cnt ;
	    plus = 1;
	}
	if ( Odd == Cnt )
	{
	    Odd	+= 16;
	}
	if ( Cnt== Even )
	{
	    Even += 16;
	}
    }
    
    cout << "\"; }\n}\n\n";


    // Even pins

    cout <<  "PinGroup EvenPins {\n";
    cout <<  "\tGroup = Expr { String = \"";
    
    Even = 0;
    plus = 0;
    
    for ( Cnt = 0; Cnt < MaxThisTesterPins; Cnt++ )
    {
	if (( ActivePinsOne[ Cnt] == 1 ) && ( Cnt == Even ))
	{
	    if ( plus == 1 )
	    {
		cout << "+";
	    }
	    cout << "CH" << setw(4) << setfill('0') << Cnt ;
	    plus = 1;
	}
	if ( Cnt== Even )
	{
	    Even += 2;
	}
    }
    cout <<  "\"; }\n}\n\n";

    cout <<  "PinGroup EvenPinsH2 {\n";
    cout <<  "\tGroup = Expr { String = \"";
    
    Even = 0;
    plus = 0;
    
    for ( Cnt = 0; Cnt < MaxThisTesterPins; Cnt++ )
    {
	if (( ActivePinsTwo[ Cnt] == 1 ) && ( Cnt == Even ))
	{
	    if ( plus == 1 )
	    {
		cout << "+";
	    }
	    cout << "CH" <<  setw(4) << setfill('0') << Cnt;
	    plus = 1;
	}
	if ( Cnt== Even )
	{
	    Even += 2;
	}
    }
    
    cout << "\"; }\n}\n\n";


    // Odd pins

    cout <<  "PinGroup OddPins{\n";
    cout <<  "\tGroup = Expr { String = \"";
    
    Odd	 = 1;
    plus = 0;
    
    for ( Cnt = 0; Cnt < MaxThisTesterPins; Cnt++ )
    {
	if (( ActivePinsOne[ Cnt] == 1 ) && ( Cnt == Odd ))
	{
	    if ( plus == 1 )
	    {
		cout <<(  "+");
	    }
	    cout << "CH" << setw(4) << setfill('0') << Cnt ;
	    plus = 1;
	}
	if ( Cnt== Odd )
	{
	    Odd	+= 2;
	}
    }
    
    cout << "\"; }\n}\n\n";

    cout <<  "PinGroup OddPinsH2 {\n";
    cout << "\tGroup = Expr { String = \"";
    
    Odd	 = 1;
    plus = 0;
    
    for ( Cnt = 0; Cnt < MaxThisTesterPins; Cnt++ )
    {
	if (( ActivePinsTwo[ Cnt] == 1 ) && ( Cnt == Odd ))
	{
	    if ( plus == 1 )
	    {
		cout <<( "+");
	    }
	    cout << "CH" << setw(4) << setfill('0') << Cnt ;
	    plus = 1;
	}
	if ( Cnt== Odd )
	{
	    Odd	+= 2;
	}
    }
    
    cout << "\"; }\n}\n\n";


    // Left pins

    cout <<  "PinGroup LeftPins{\n";
    cout <<  "\tGroup = Expr { String = \"";
    
    PlusRequired = 0;
    
    for ( Cnt = 0; Cnt < MaxFarms; Cnt+=2 )
    {
        Start = Cnt * FarmOffset;
        End   = Start + FarmOffset;
        
        if ( FarmInstalled[ Cnt ] ==  1) {

            switch (tester.type()) {
              case DNTester :
              case Vx125    :
              case Vx250    :
              case Vx500    : Idx  = Cnt; /* Idx1 = Cnt; */ break;    // WRB 08172000 Removed for non-functionality
  
              default       : Idx  = 0;   /* Idx1  = 0;  */ break;    // WRB 08172000 Removed for non-functionality
              }

	    if  (( HeadOne[Idx] == 1 ) /*  && ( HeadOne[ Idx1 ] == 1 ) */ )    // WRB 08172000 Removed for non-functionality
	    {
		if ( PlusRequired == 1)
		{
		    cout << "+";
		}
                cout << "FARM_" << setw(4) << setfill('0') << Start << "_" << setw(4) << setfill('0') << (End - 1);
		PlusRequired = 1;
	    }
	}
    }
    
    cout << "\"; }\n}\n\n";

    cout <<  "PinGroup LeftPinsH2 {\n";
    cout << "\tGroup = Expr { String = \"";
    
    PlusRequired = 0;
    
    for ( Cnt = 0; Cnt < MaxFarms; Cnt+=2 )
    {
        Start = Cnt * FarmOffset;
        End   = Start + FarmOffset;
        
        if ( FarmInstalled[ Cnt ] ==  1) {

            switch (tester.type()) {
              case DNTester :
              case Vx125    :
              case Vx250    :
              case Vx500    : Idx  = Cnt; /* Idx1 = Cnt; */ break;    // WRB 08172000 Removed for non-functionality

              default       : Idx  = 0;   /* Idx1  = 0; */  break;    // WRB 08172000 Removed for non-functionality
              }

	    if  (( HeadTwo[Idx] == 1 ) /*  && ( HeadTwo[ Idx1 ] == 1 ) */ )    // WRB 08172000 Removed for non-functionality
	    {
		if ( PlusRequired == 1)
		{
		    cout << "+";
		}
                cout << "FARM_" << setw(4) << setfill('0') << Start << "_" << setw(4) << setfill('0') << (End - 1);
		PlusRequired = 1;
	    }
	}
    }
    
    cout << "\"; }\n}\n\n";
    

    // Right pins

    cout <<  "PinGroup RightPins{\n";
    cout <<  "\tGroup = Expr { String = \"";
    
    PlusRequired = 0;
    
    for ( Cnt = 1; Cnt < MaxFarms; Cnt+=2 )
    {
        Start = Cnt * FarmOffset;
        End   = Start + FarmOffset;
        
        if ( FarmInstalled[ Cnt ] ==  1) {

            switch (tester.type()) {
              case DNTester :
              case Vx125    :
              case Vx250    :
              case Vx500    : Idx  = Cnt; /* Idx1 = Cnt; */ break;    // WRB 08172000 Removed for non-functionality
  
              default       : Idx  = 0;   /* Idx1  = 0;  */ break;    // WRB 08172000 Removed for non-functionality
              }
	    
            if  (( HeadOne[Idx] == 1 ) /*  && ( HeadOne[ Idx1 ] == 1 ) */ )    // WRB 08172000 Removed for non-functionality
	    {
		if ( PlusRequired == 1)
		{
		    cout << "+";
		}
                cout << "FARM_" << setw(4) << setfill('0') << Start << "_" << setw(4) << setfill('0') << (End - 1);
		PlusRequired = 1;
	    }
	}
    }
    
    cout << "\"; }\n}\n\n";

    cout <<  "PinGroup RightPinsH2 {\n";
    cout << "\tGroup = Expr { String = \"";
    
    PlusRequired = 0;
    
    for ( Cnt = 1; Cnt < MaxFarms; Cnt+=2 )
    {
        Start = Cnt * FarmOffset;
        End   = Start + FarmOffset;
        
        if ( FarmInstalled[ Cnt ] ==  1) {

            switch (tester.type()) {
              case DNTester :
              case Vx125    :
              case Vx250    :
              case Vx500    : Idx  = Cnt; /* Idx1 = Cnt; */ break;    // WRB 08172000 Removed for non-functionality
  
              default       : Idx  = 0;   /* Idx1  = 0;  */ break;    // WRB 08172000 Removed for non-functionality
              }
	    
	    if  (( HeadTwo[Idx] == 1 ) /*  && ( HeadTwo[ Idx1 ] == 1 ) */ )    // WRB 08172000 Removed for non-functionality
	    {
		if ( PlusRequired == 1)
		{
		    cout << "+";
		}
                cout << "FARM_" << setw(4) << setfill('0') << Start << "_" << setw(4) << setfill('0') << (End - 1);
		PlusRequired = 1;
	    }
	}
    }
    
    cout << "\"; }\n}\n\n";
       

    // SCOPESYNC

    cout << "PinGroup SCOPESYNC{\n";
    cout << "\tGroup = Expr { String = \"";
    
    PlusRequired = 0;
    
    for ( Cnt = 0; Cnt < MaxFarms; Cnt++ )
    {
        Start = Cnt * FarmOffset;
        End       = Start + FarmOffset;
        
        if ( FarmInstalled[ Cnt ] ==  1) {

            switch (tester.type()) {
              case DNTester :
              case Vx125    :
              case Vx250    :
              case Vx500    : Idx  = Cnt; /* Idx1 = Cnt; */ break;    // WRB 08172000 Removed for non-functionality
  
              default       : Idx  = 0;   /*  Idx1  = 0; */ break;    // WRB 08172000 Removed for non-functionality
              }

            if((( 0 <= Idx  ) && ( Idx  < DCV_MAX_PECS )) &&                   // WRB 08172000 Checking the range here may also be purposeless
	       /* (( 0 <= Idx1 ) && ( Idx1 < DCV_MAX_PECS )) && */             // WRB 08172000 Removed for non-functionality
               (( HeadOne[Idx] == 1 ) /*  && ( HeadOne[ Idx1 ] == 1 ) */ ))    // WRB 08172000 Removed for non-functionality
            {
                FarmPecsInstalled[ Cnt ] = 1; //initialize installed array for TH1
                if ( PlusRequired == 1)
                {
                    cout << "+";
                }
                cout << "FARM_" << setw(4) << setfill('0') << Start << "_" << setw(4) << setfill('0') << (End - 1);
                PlusRequired = 1;
                for ( int pin = Start; pin < End; pin++ )
                {
                    ActivePinsOne[ pin ] = 1;
                }
            }
        }
    }
    
    cout << "\"; }\n}\n\n";


    // SCOPESYNCH2

    cout << "PinGroup SCOPESYNCH2{\n";
    cout << "\tGroup = Expr { String = \"";
    
    PlusRequired = 0;
    
    for ( Cnt = 0; Cnt < MaxFarms; Cnt++ )
    {
	Start = Cnt * FarmOffset;
	End   = Start + FarmOffset;
	
        if ( FarmInstalled[ Cnt ] ==  1) {

            switch (tester.type()) {
              case DNTester :
              case Vx125    :
              case Vx250    :
              case Vx500    : Idx  = Cnt; /* Idx1 = Cnt; */ break;    // WRB 08172000 Removed for non-functionality
  
              default       : Idx  = 0;  /*  Idx1  = 0;  */ break;    // WRB 08172000 Removed for non-functionality
              }
	    
            if  (( HeadTwo[Idx] == 1 ) /*  && ( HeadTwo[ Idx1 ] == 1 ) */ )    // WRB 08172000 Removed for non-functionality
	    {
                FarmPecsInstalled[ Cnt ] = 1; //initialize installed array for TH2   WRB 08172000
		if ( PlusRequired == 1)
		{
		    cout << "+";
		}
                cout << "FARM_" << setw(4) << setfill('0') << Start << "_" << setw(4) << setfill('0') << (End - 1);
		PlusRequired = 1;
		for ( int pin = Start; pin < End; pin++ )
		{
		    ActivePinsTwo[ pin ] = 1;
		}

	    }
	}
    }
    
    cout <<  "\"; }\n}\n\n";

    // HVPins
    
    cout << "PinGroup HVPins{\n";
    cout << "\tGroup = Expr { String = \"";
    
    PlusRequired = 0;
    
    for ( Cnt = 0; Cnt < MaxFarms; Cnt++ )
    {
	if ( FarmInstalled[ Cnt ] ==  2) {
            int FirstPec  = 0;
            int SecondPec = 0;
            
            // Hvdp Farms will support two Hvdp Pecs
            Idx  = (Cnt - FirstHvdpFarm);// Offset from the first Hvdp Farm 
            Idx2 = Idx1 = FIRST_HVDP_PEC + Idx*2;  // Associative index into HeadXXX arrays
            Idx2++;
            
            if ( HeadOne[Idx1] == 2 ) {
                FirstPec = TRUE;
                Start = ( Cnt * FarmOffset );
                End   = Start + HVDP_OFFSET;
            }
            if ( HeadOne[Idx2] == 2 ) {
                SecondPec = TRUE;
                Start_2 = ( Cnt * FarmOffset ) + HVDP_OFFSET;
                if (!FirstPec)
                    Start = Start_2;
                End  = Start_2 + HVDP_OFFSET;
            }

            if (FirstPec || SecondPec) {//( HeadOne[Idx] == 2 )
                FarmPecsInstalled[ Cnt ] = 2; //initialize installed array for TH1
		if ( PlusRequired == 1)	{
		    cout << "+";
		}
                cout << "FARM_HV_" << setw(4) << setfill('0') << Start << "_" << setw(4) << setfill('0') << (End - 1);
		PlusRequired = 1;
		for ( int pin = Start; pin < End; pin++ )
		{
		    ActivePinsOne[ pin ] = 1;
		}
	    }
	}
    }
    
    cout << "\"; }\n}\n\n";
    
    // HVPinsH2
    
    cout << "PinGroup HVPinsH2{\n";
    cout << "\tGroup = Expr { String = \"";
    
    PlusRequired = 0;
    
    for ( Cnt = 0; Cnt < MaxFarms; Cnt++ )
    {
	if ( FarmInstalled[ Cnt ] ==  2) {
            int FirstPec  = 0;
            int SecondPec = 0;
            
            // Hvdp Farms will support two Hvdp Pecs
            Idx  = (Cnt - FirstHvdpFarm);// Offset from the first Hvdp Farm 
            Idx2 = Idx1 = FIRST_HVDP_PEC + Idx*2;  // Associative index into HeadXXX arrays
            Idx2++;
            
            if ( HeadTwo[Idx1] == 2 ) {
                FirstPec = TRUE;
                Start = ( Cnt * FarmOffset );
                End   = Start + HVDP_OFFSET;
            }
            if ( HeadTwo[Idx2] == 2 ) {
                SecondPec = TRUE;
                Start_2 = ( Cnt * FarmOffset ) + HVDP_OFFSET;
                if (!FirstPec)
                    Start = Start_2;
                End  = Start_2 + HVDP_OFFSET;
            }
            
            if (FirstPec || SecondPec) {
                FarmPecsInstalled[ Cnt ] = 2; //initialize installed array for TH2   WRB 08172000
                if ( PlusRequired == 1)	{
		    cout << "+";
		}
                cout << "FARM_HV_" << setw(4) << setfill('0') << Start << "_" << setw(4) << setfill('0') << (End - 1);
		PlusRequired = 1;
		for ( int pin = Start; pin < End; pin++ )
		{
		    ActivePinsTwo[ pin ] = 1;
		}
	    }
	}
    }
    
    cout << "\"; }\n}\n\n";
    
#if 0
    if ( strcmp(getenv("TESTER"),"VX125") == 0 )
    {

// SPG64PinsH1

       int StopSPG;

       cout << "PinGroup SPG64PinsH1{\n";
       cout << "\tGroup = Expr { String = \"";

       PlusRequired = 0;

       int SPGCnt = 0; 
       for (  SPGCnt = 0; SPGCnt < int(MaxFarms*FarmOffset/64); SPGCnt++ )
       {
           StopSPG = 0;
           for (Cnt = SPGCnt * int(64/FarmOffset); Cnt < (SPGCnt+1) *
int(64/FarmOffset); Cnt++)
           {
              if ( FarmInstalled[ Cnt ] !=  1) {
                 StopSPG = 1;
              }
              switch (tester.type()) {
                case DNTester :
                case Vx125    :
                case Vx250    :
                case Vx500    : Idx  = Cnt; /* Idx1 = Cnt; */ break;    // WRB 08172000 Removed for non-functionality

                default       : Idx  = 0;  /* Idx1  = 0; */   break;    // WRB 08172000 Removed for non-functionality
              }

              if  (( HeadOne[Idx] != 1 ) /* && ( HeadOne[ Idx1 ] != 1 ) */ ) // WRB 08172000 Removed for non-functionality
              {
                 StopSPG = 1;
              }
           }
           if (StopSPG != 1)
           {
              for (Cnt = SPGCnt * int(64/FarmOffset); Cnt < (SPGCnt+1) * int(64/FarmOffset); Cnt++)
              {
                 Start = Cnt * FarmOffset;
                 End   = Start + FarmOffset;
                 if ( PlusRequired == 1)
                 {
                    cout << "+";
                 }
                 cout << "FARM_" << setw(4) << setfill('0') << Start << "_" << setw(4) << setfill('0') << (End - 1);
                   PlusRequired = 1;
                }
            }
        }
    cout <<  "\"; }\n}\n\n";


// SPG64PinsH2

       cout << "PinGroup SPG64PinsH2{\n";
       cout << "\tGroup = Expr { String = \"";

       PlusRequired = 0;

       for ( SPGCnt = 0; SPGCnt < int(MaxFarms*FarmOffset/64); SPGCnt++ )
       {
           StopSPG = 0;
           for (Cnt = SPGCnt * int(64/FarmOffset); Cnt < (SPGCnt+1) * int(64/FarmOffset); Cnt++)
           {
              if ( FarmInstalled[ Cnt ] !=  1) {
                 StopSPG = 1;
              }
              switch (tester.type()) {
                case DNTester :
                case Vx125    :
                case Vx250    :
                case Vx500    : Idx  = Cnt; /* Idx1 = Cnt; */ break;    // WRB 08172000 Removed for non-functionality

                default       : Idx  = 0;  /* Idx1  = 0; */   break;    // WRB 08172000 Removed for non-functionality
              }

              if  (( HeadTwo[Idx] != 1 ) /* && ( HeadTwo[ Idx1 ] != 1 ) */ ) // WRB 08172000 Removed for non-functionality
              {
                 StopSPG = 1;
              }
           }
           if (StopSPG != 1)
           {
              for (Cnt = SPGCnt * int(64/FarmOffset); Cnt < (SPGCnt+1) * int(64/FarmOffset); Cnt++)
              {
                 Start = Cnt * FarmOffset;
                 End   = Start + FarmOffset;
                 if ( PlusRequired == 1)
                 {
                    cout << "+";
                 }
                 cout << "FARM_" << setw(4) << setfill('0') << Start << "_" << setw(4) << setfill('0') << (End - 1);
                   PlusRequired = 1;
                }
            }
        }
    cout <<  "\"; }\n}\n\n";


// SPG128PinsH1

       cout << "PinGroup SPG128PinsH1{\n";
       cout << "\tGroup = Expr { String = \"";

       PlusRequired = 0;

       for ( SPGCnt = 0; SPGCnt < int(MaxFarms * FarmOffset / 128); SPGCnt++ )
       {
           StopSPG = 0;
           for (Cnt = SPGCnt * int(128/FarmOffset); Cnt < (SPGCnt+1) * int(128/FarmOffset); Cnt++)
           {
              if ( FarmInstalled[ Cnt ] !=  1) {
                 StopSPG = 1;
              }
              switch (tester.type()) {
                case DNTester :
                case Vx125    :
                case Vx250    :
                case Vx500    : Idx  = Cnt; /* Idx1 = Cnt; */ break;    // WRB 08172000 Removed for non-functionality

                default       : Idx  = 0;  /* Idx1  = 0; */   break;    // WRB 08172000 Removed for non-functionality
              }

              if  (( HeadOne[Idx] != 1 ) /* && ( HeadOne[ Idx1 ] != 1 ) */ ) // WRB 08172000 Removed for non-functionality
              {
                 StopSPG = 1;
              }
           }
           if (StopSPG != 1)
           {
              for (Cnt = SPGCnt * int(128/FarmOffset); Cnt < (SPGCnt+1) * int(128/FarmOffset); Cnt++)
              {
                 Start = Cnt * FarmOffset;
                 End   = Start + FarmOffset;
                 if ( PlusRequired == 1)
                 {
                    cout << "+";
                 }
                 cout << "FARM_" << setw(4) << setfill('0') << Start << "_" << setw(4) << setfill('0') << (End - 1);
                   PlusRequired = 1;
                }
            }
        }
    cout <<  "\"; }\n}\n\n";


// SPG128PinsH2

       cout << "PinGroup SPG128PinsH2{\n";
       cout << "\tGroup = Expr { String = \"";

       PlusRequired = 0;

       for ( SPGCnt = 0; SPGCnt < int(MaxFarms * FarmOffset / 128); SPGCnt++ )
       {
           StopSPG = 0;
           for (Cnt = SPGCnt * int(128/FarmOffset); Cnt < (SPGCnt+1) * int(128/FarmOffset); Cnt++)
           {
              if ( FarmInstalled[ Cnt ] !=  1) {
                 StopSPG = 1;
              }
              switch (tester.type()) {
                case DNTester :
                case Vx125    :
                case Vx250    :
                case Vx500    : Idx  = Cnt; /* Idx1 = Cnt; */ break;    // WRB 08172000 Removed for non-functionality

                default       : Idx  = 0;  /* Idx1  = 0; */   break;    // WRB 08172000 Removed for non-functionality
              }

              if  (( HeadTwo[Idx] != 1 ) /* && ( HeadTwo[ Idx1 ] != 1 ) */ ) // WRB 08172000 Removed for non-functionality
              {
                 StopSPG = 1;
              }
           }
           if (StopSPG != 1)
           {
              for (Cnt = SPGCnt * int(128/FarmOffset); Cnt < (SPGCnt+1) * int(128/FarmOffset); Cnt++)
              {
                 Start = Cnt * FarmOffset;
                 End   = Start + FarmOffset;
                 if ( PlusRequired == 1)
                 {
                    cout << "+";
                 }
                 cout << "FARM_" << setw(4) << setfill('0') << Start << "_" << setw(4) << setfill('0') << (End - 1);
                   PlusRequired = 1;
              }
           }
        }
    cout <<  "\"; }\n}\n\n";
    }
#endif

    //PinGroup FailPins for TVER
     
    cout << "PinGroup FailPins{\n";
    cout << "\tGroup = Expr { String = \"\"; }\n}\n\n";
     
    //   end Of FailPins
}



//==============================================================================//
//This function returns the actual number of heads -< defined  in user_config >-//
//==============================================================================//
static int Get_Actual_No_of_Heads()
{
  
  FILE  *usr_confg = NULL;
  char file_line[1024];
  char *file_end;
  char *loc_head = NULL;
  char pwrup_usr_cfg[200];
  char default_usr_cfg[200];
  int head_count = 1;
  char *ltx_home_var = getenv("LTXHOME");
  char *tester_name_var = getenv("LTX_TESTER");
  
  sprintf(pwrup_usr_cfg , "%s/testers/%s/pwrup/user_config",ltx_home_var, tester_name_var );
  sprintf(default_usr_cfg , "%s/sys/user_config",ltx_home_var ); 
      
  if (usr_confg = fopen(pwrup_usr_cfg, "r"))
    {// user_config in the pwrup directory is opened.
      
      
      do
	{
	  file_end = fgets(file_line, 1024,usr_confg);
	  loc_head = strstr(file_line,"HEAD_COUNT");
	  if ( strncmp(file_line,"--",2) && loc_head  )
	    { 
	      head_count = atoi(loc_head + 10 );
	      break;
	    }
	}while(file_end != NULL); 
    }
  
  
  else if (usr_confg = fopen(default_usr_cfg, "r"))
    {// user_config in the build directory is opened
      
      do
	{
	  file_end = fgets(file_line, 1024,usr_confg);
	  loc_head = strstr(file_line,"HEAD_COUNT");
	  if ( strncmp(file_line,"--",2) && loc_head  )
	    { 
	      head_count = atoi(loc_head + 10 );
	      break;
	    }
	}while(file_end != NULL); 
    }
  return head_count;
} // end Get_No_of_Heds
