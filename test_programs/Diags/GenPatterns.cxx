//
// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED 
// 
// Author: Todd Kemmerling 
// Module: GenPatterns.cxx 
// Created: Jun 09, 1995 
// Description:
//        
// 08/31/95 -AL-  Implement WireDiag and TimingVer pattern files
// 02/08/96 -IA-  Added new pattern Dr_Nonmux_pattern for TVER
// 02/15/97 -AL-  Created DNT.
// 12/20/99 -NG-  Removed TVER patterns.


#include "GenPatterns.hxx"
#include "AdapterBoard.hxx"
#include "EVATrans.hxx"
#include "Error.hxx"
#include <fstream.h> 
#include <pwd.h> 
#include <stdlib.h>
#include <sys/stat.h> 
#include <unistd.h>
 

#define NumChan MaxTesterPins + 1
#define MaxChar 6


static char *TVER_DNTMUX_LABEL[] =
{
    "$XMin_Start *",
    " * _0;\n",
    "            *",
    " * _0;<RPT 15>\n",
    "            *",
    " * _0;\n",
    "            *",
    " * _0;\n",
    "            *",
    " * _0;\n",
    "            *",
    " * _0;\n",
    "            *",
    " * _0;\n",
    "            *",
    " * _0;\n",
    "            *",
    " * _0;\n",
    "            *",
    " * _0;\n",
    "            *",
    " * _0;\n",
    "$XMin_Stop  *",
    " * _0;<RPT 10>\n",
    NULL    
};


static char *TVER_DNTMUX[] =
{
  " ffffffffffffffff",
  " ffffffffffffffff",
  " ffffffffffffffff",
  " ffffffffffffffff",
  " bbbbbbbbbbbbbbbb",
  " ZZZZZZZZZZZZZZZZ",
  " ZZZZZZZZZZZZZZZZ",
  " ZZ33ZZ33ZZ33ZZ33",
  " 33ZZ33ZZ33ZZ33ZZ",
  " ZZ22ZZ22ZZ22ZZ22",
  " 22ZZ22ZZ22ZZ22ZZ",
  " ZZZZZZZZZZZZZZZZ",
  NULL
};

static char *CTMU_DATA[] =
{
  " XXXXXXXXXXXXXXXX",
  " BBBBBBBBBBBBBBBB",
  " BBBBBBBBBBBBBBBB",
  " BBBBBBBBBBBBBBBB",
  " BBBBBBBBBBBBBBBB",
  " BBBBBBBBBBBBBBBB",
  " BBBBBBBBBBBBBBBB",
  " BBBBBBBBBBBBBBBB",
  " BBBBBBBBBBBBBBBB",
  " BBBBBBBBBBBBBBBB",
  " BBBBBBBBBBBBBBBB",
  " XXXXXXXXXXXXXXXX",
  " XXXXXXXXXXXXXXXX",
  " XXXXXXXXXXXXXXXX",
  " XXXXXXXXXXXXXXXX",
  " XXXXXXXXXXXXXXXX",
  " XXXXXXXXXXXXXXXX",
  " XXXXXXXXXXXXXXXX",
  " bbbbbbbbbbbbbbbb",
  " bbbbbbbbbbbbbbbb",
  " bbbbbbbbbbbbbbbb",
  " bbbbbbbbbbbbbbbb",
  " bbbbbbbbbbbbbbbb",
  " bbbbbbbbbbbbbbbb",
  " bbbbbbbbbbbbbbbb",
  " bbbbbbbbbbbbbbbb",
  " BBBBBBBBBBBBBBBB",
  " bbbbbbbbbbbbbbbb",
  " bbbbbbbbbbbbbbbb",
  " XXXXXXXXXXXXXXXX",
  NULL
};

static char *CTMU_LABEL[] =
{
    "$Cont_st    *",
    "* T0;\n",
    "            *",
    "* T0; <FLAG(CONT ON)>\n",
    "            *",
    "* T0; <COND CONT>\n",
    "            *",
    "* T0;\n",
    "$trg        *",
    "* T0;\n",
    "            *",
    "* T0;\n",
    "            *",
    "* T0;\n",
    "            *",
    "* T0;\n",
    "            *",
    "* T0;\n",
    "            *",
    "* T0; <CJMP trg>\n",
    "            *",
    "* T0;\n",
    "$Cont_sp    *",
    "* T0;\n",
    "            *",
    "* T0;\n",
    "            *",
    "* T0;\n",
    "            *",
    "* T0;\n",
    "            *",
    "* T0;\n",
    "            *",
    "* T0;\n",
    "            *",
    "* T0;\n",
    "$Trig_St    *",
    "* T0; <LC1 10>\n",
    "            *",
    "* T0; <COND NZC1>\n",
    "            *",
    "* T0;\n",
    "            *",
    "* T0;\n",
    "$Pat_Trig   *",
    "* T0;\n",
    "            *",
    "* T0;\n",
    "            *",
    "* T0;\n",
    "            *",
    "* T0; <DC1>\n",
    "            *",
    "* T0; <RPT 10>\n",
    "            *",
    "* T0; <RPT 2000>\n",
    "            *",
    "* T0; <CJMP Pat_Trig>\n",
    "$Trig_Sp    *",
    "* T0;\n",
    NULL    
};





// Local Functions

static RWCString CreatePattDir();
static void      RemoveFiles(RWCString Dir);
static void      dntPatterns(RWCString& DirName);
static void      TverRZDataFile(RWCString FileName, char Header[NumChan][MaxChar], 
                                char *SummaryFileName, char *Type, char *LabelPre[], 
                                char *DataPre[]
                                );
static void      CTMUDataFile(RWCString FileName, char Header[NumChan][MaxChar], 
                                char *SummaryFileName, char *Type, char *LabelPre[], 
                                char *DataPre[]
                                );
static void      ExternalRef(char *File, RWCString Dir, char *Cache, char* Object);
static void      PatternGroup(RWCString Dir, char* Object, char* Header);
static void      ChangePermission(RWCString Dir);


//Create the Names array with all the pin names in it for this Header 

void GeneratePatterns() {  
RWCString DirName;
  
  DirName = CreatePattDir();
  
  switch (tester.type()) {
    case DNTester :
    case Vx125    :
    case Vx250    :
    case Vx500    : dntPatterns(DirName); break;

    default       : break;
    }
  
  ChangePermission(DirName);
  }  
  


static RWCString CreatePattDir() {
RWCString      PattDir("/tmp/");
  char buf_passw[1024];
  int rc;
  struct passwd password;
  struct passwd *pw;

  rc = getpwuid_r(getuid(), &password, buf_passw, 1024, &pw);

  if (pw == NULL)
  {
      if (rc != 0)
          errno = rc;
  }

  PattDir += pw->pw_name; PattDir += ".PatternFiles"; 
  
  RemoveFiles(PattDir); mkdir(PattDir.data(), 0000777); return PattDir;
  }


static void RemoveFiles(RWCString Dir) {
RWCString SysCom("rm -r ");

  Dir += "/";  SysCom += Dir; system(SysCom.data());
  }


static void ChangePermission(RWCString Dir) {
RWCString SysCom("chmod -R 777 ");
  
  Dir += "/"; SysCom += Dir; system(SysCom.data());
  }
  

static void dntPatterns(RWCString& DirName) {
char         Names[NumChan][MaxChar];           
char         GenericNames[NumChan][MaxChar];    
int          FarmOffset = 0, Start = 0, End = 0, Offset = 0;
register int Cnt;
  
  memset(Names, 0, sizeof(Names)); memset(GenericNames, 0, sizeof( GenericNames ));

  FarmOffset = 16; Offset     = 32;

  //create generic signal header

  for ( Cnt = 0; Cnt < MaxFarms; Cnt++ ) {  

    Start = Cnt * FarmOffset;       End = Start + FarmOffset;

    if (FarmPecsInstalled[ Cnt ] == 1) 
               while (Start < End) {sprintf(GenericNames[Start], "CH%04d", Start); Start++;}
    else       while (Start < End) {sprintf(GenericNames[Start], "NONE");          Start++;}
    }

  sprintf(GenericNames[End],"NULL");

  //read in valid channels

  for ( Cnt = 0; Cnt < MaxFarms; Cnt++ ) {

    Start = Cnt * FarmOffset;       End = Start + Offset;

    if (FarmPecsInstalled[Cnt++] == 1 && FarmPecsInstalled[Cnt] == 1) 
                      while (Start < End) {sprintf(Names[Start], "CH%03d", Start); Start++;}
    else              while (Start < End) {sprintf(Names[Start], "NONE");          Start++;}
    }

  sprintf(Names[End], "NULL");

  if (dcvType == Vx250_cal || dcvType == Vx500_cal) {

    /* Create all patterns files under /tmp/user.PatternFiles/.evo, .flex, .cpg  */

    TverRZDataFile( DirName, GenericNames, "Dnt_mux_pattern", "Cpm", 
                                                        TVER_DNTMUX_LABEL, TVER_DNTMUX);
    ExternalRef("Dnt_mux_pattern.evo", DirName, "Dnt_mux_pattern.CPat", "Dntmux_tver");

    PatternGroup(DirName, "Dntmux_tver", "SH0");
    }

   else if (dcvType == CTMUDiag) {

    /* Create all patterns files under /tmp/user.PatternFiles/.evo, .flex, .cpg  */

    CTMUDataFile( DirName, GenericNames, "Freq_Pat", "Cpm", 
                                                        CTMU_LABEL, CTMU_DATA);
    ExternalRef("Freq_Pat.evo", DirName, "Freq_Pat.CPat", "Grp1");

    PatternGroup(DirName, "Grp1", "SH0");
    }
  }



static void TverRZDataFile( RWCString FileName, char Header[NumChan][MaxChar], 
                            char *SummaryFileName, char *Type, char *LabelPre[], 
                            char *DataPre[])
{
    int element      = 0;
    int DataElement  = 0;
    int LabelElement = 0;
    int EndString    = 1;
    int Inst;
    
    FileName += "/";
    FileName += SummaryFileName;
    FileName += ".evo";
    remove( FileName.data() );
    ofstream oFile( FileName.data() , ios::out );
    
    if ( !oFile ) {error(" Error opening file %s", (char*) FileName.data()); exit(1);}

    oFile << "enVisionObject:\"bl8:Wed\";\n\n";
    oFile << "Pattern " << SummaryFileName << ".CPat {\n";
    oFile << "Type " << Type << ";\n\n";
    oFile << "Default SignalHeader SH0;\n\n";

    for (int character = 0; character < MaxChar; character++) // output header
    {   
        element = 0;
        oFile <<  "/*         ";
        while ( strcmp(Header[element],"NULL") )
        {
            if ( ! strcmp(Header[element],"NONE") )
            {
                element++;
                continue;
            }
            oFile << Header[element++][character];
            if ( (element % 16) == 0 )
                oFile << " ";
        }
        oFile << "*/\n";
    }
    while ( EndString ) // output data
    {
        oFile << LabelPre[LabelElement++];
        for ( Inst = 0; Inst < MaxFarms; Inst++) 
        {
            if  (FarmPecsInstalled[ Inst ] == 1) 
            {
                oFile << DataPre[DataElement];
                
            }
        }
        oFile << LabelPre[LabelElement++];
        if ( DataPre[DataElement++] == NULL || LabelPre[LabelElement] == NULL ) //prevent out of bound
            EndString = 0;
    }
    
    oFile << "}";
    oFile.close();
}

static void CTMUDataFile( RWCString FileName, char Header[NumChan][MaxChar], 
                            char *SummaryFileName, char *Type, char *LabelPre[], 
                            char *DataPre[])
{
    int element      = 0;
    int DataElement  = 0;
    int LabelElement = 0;
    int EndString    = 1;
    int Inst;
    
    FileName += "/";
    FileName += SummaryFileName;
    FileName += ".evo";
    remove( FileName.data() );
    ofstream oFile( FileName.data() , ios::out );
    
    if ( !oFile ) {error(" Error opening file %s", (char*) FileName.data()); exit(1);}

    oFile << "enVisionObject:\"bl8:Wed\";\n\n";
    oFile << "Pattern " << SummaryFileName << ".CPat {\n";
    oFile << "Type " << Type << ";\n\n";
    oFile << "Default SignalHeader SH0;\n\n";

    for (int character = 0; character < MaxChar; character++) // output header
    {   
        element = 0;
        oFile <<  "/*           ";
        while ( strcmp(Header[element],"NULL") )
        {
	  if ( ! strcmp(Header[element],"NONE") )
	    {
	      element++;
	      continue;
	    }
	  if ( (element % 16) == 0 )
	    oFile << " ";
	  if (element < 256)
	    oFile << Header[element][character];
	  element++;
	}
	oFile << "*/\n";
    }

    while ( EndString ) // output data
    {
        oFile << LabelPre[LabelElement++];
        for ( Inst = 0; Inst < MaxFarms; Inst++) 
        {
	  if (Inst < 16)
	    {
	      if  (FarmPecsInstalled[ Inst ] == 1) 
		{
		  oFile << DataPre[DataElement];
                
		}
	    }
        }
        oFile << LabelPre[LabelElement++];
        if ( DataPre[DataElement++] == NULL || LabelPre[LabelElement] == NULL ) //prevent out of bound
            EndString = 0;
    }
    
    oFile << "}";
    oFile.close();
}


static void ExternalRef(char *File, RWCString Dir, char *Cache, char* Object)
{
    cout << "ExternalRef {\n";
    cout << "        Type = Pattern;\n";
    cout << "        File = \"" << File << "\";\n";
    cout << "        Path = \"" << Dir.data() << "\";\n";
    cout << "        CachePath  = \"" << Dir.data() << "\";\n";
    cout << "        Cache = " << Cache << ";\n";
    cout << "        ObjectInfo = \"" << Object << "\";\n";
    cout << "}\n";
}


static void PatternGroup(RWCString Dir, char* Object, char* Header)
{
    cout << "PatternGroup " << Object << " {\n";
    cout << "    Cache;\n";
    cout << "    CachePath \"" << Dir.data() << "\";\n";
    cout << "    SignalHeader " << Header << ";\n";
    cout << "}\n";
}

