# By: Michael P. Bruno
# Module: parseRegXML.pl
# Created: Jul 26, 2010
# Description:
#    This script will parse the an XML file genereated by the build
#    process that contains register information and ouput a header file
#    to be used in register tests.
#
# History:
#    2010/07/26 -mpb- Created.
#    2010/08/09 -mpb- Updated to parse all modules.
#    2012/08/07 -mpb- Updated to deal with _TEMP names.
#
#====================================================
#
# Usage: /usr/bin/perl parseTest.pl <FILENAME>.xml
#
# This results in a <FILENAME>_RegTest.h output
#
#====================================================
#
#====================================================
#Define variables
$space = ' ';
$DOUBLE_QUOTES = 0x22;  # " character
$SINGLE_QUOTE = 0x27;  # ' character
$NO_TASK_DATA = -999;

$NUM_TESTS = 0; #counter for number of tests
$TEST_CNT = 0; #index for TEST_NAMES
$MAX_TESTS = 64;
$TEST_NAMES[$MAX_TESTS];
$TASK_HEADER_PRINT = 1;

$REG_COUNT = 0;

$PRINT_UNO_FILE = 1;
$INC_FILENAME = "";
$WRITE_TO_FILE = 1;

$READ_MASK = 0;
$WRITE_MASK = 0;
$WR_EN_MASK = 0;
$REG_FMT_VAL = 1;
$WRITE_ONLY_MASK = 0;  #Bits that are write-only to filter out.
$READ_ONLY_MASK = 0;   #Bits that are read-only to filter out.

$PARSING_REGISTER = 0; 

$WRITE_MASK_KEY = "WRITE_MASK";
$WRITE_EN_MASK_KEY = "WRITE_EN_MASK";
$READ_MASK_KEY = "READ_MASK";
$REG_SEG_NAME_KEY = "REG_SEG_NAME";
$REG_SEG_NUM_KEY = "REG_SEG_NUM";
$REG_FPGA_NAME_KEY = "REG_FPGA_NAME";
$REG_SUFFIX_NAME_KEY = "REG_SUFFIX_NAME";
$REG_FMT_KEY = "REG_FMT_NUM";
$REG_SPECIAL_HANDLING_KEY = "REG_SPECIAL_HANDLING";

$FPGA_NAME = "NO_FPGA";
$SEG_NUM = -1;

$PARSING_BAR = 0; 
$PARSING_SEGMENT = 0; 
$PARSING_MODULE = 0; 
$PARSING_FILE = 0; 
$PARS_FILE_NAME = "NO_FILE_NAME"; 

$DEBUG_FLAG_1 = 0;
$DEBUG_FLAG_2 = 0;
$THREE_PDI_FLAG = 0;

#####XML related vars

#====================================================
#Initialize variables
for($cnt = 0; $cnt < $MAX_TESTS; $cnt++)
{ $TEST_NAMES[$cnt] = ''; }

$funcNum = 0;
$HEADER_PRINTED = 0;
$GROUP_NAME_PRINTED = 0;
$GROUP_NAME = 'NO_GROUP';
#====================================================
#====================================================
#====================================================

#====================================================
#Examine input arguments
$fname = @ARGV[$0];
printf("fname = %s\n", $fname);

$TESTER_TYPE = "Phoenix";

$argCnt = 1;
while (!(@ARGV[$argCnt] eq ''))
{
#printf("ARGV #%d = %s\n", $argCnt, @ARGV[$argCnt]);
  if (@ARGV[$argCnt] eq 'XS')
  { $TESTER_TYPE = "Xseries"; }
  elsif (@ARGV[$argCnt] eq '-debug1')
  { $DEBUG_FLAG_1 = 1;  }
  elsif (@ARGV[$argCnt] eq '-debug2')
  { $DEBUG_FLAG_2 = 1;  }
  elsif (@ARGV[$argCnt] eq '-o')
  {
    $argCnt++;
    $INC_FILENAME = @ARGV[$argCnt];
  }
  elsif (@ARGV[$argCnt] eq '-3pdi')
  { $THREE_PDI_FLAG = 1;  }
  else
  {
    printf("Found unknown ARGV #%d = %s\n", $argCnt, @ARGV[$argCnt]);
  }
  $argCnt++
 }

if ($fname eq '')
{
  print("File name?\n");
}

if ($INC_FILENAME eq '')
{
  $INC_FILENAME = $fname."_RegTest.h";
}


if ($INC_FILENAME eq '')
{
  $INC_FILENAME = $fname."_RegTest.h";
}

$XML_fname = "/vobs/idrivers/XDB/".$TESTER_TYPE."/".$fname.".xml";
printf("Input file = %s\n", $XML_fname);
printf("Output file = %s\n", $INC_FILENAME);

#split input file name by '.'
($Fld1,$Fld2,$Fld3,$Fld4,$Fld5,$Fld6,$Fld7,$Fld8,$Fld9) = split(/\./, $fname);
#printf("Fld1 = %s, Fld2 =  %s, Fld3 =  %s\n", $Fld1, $Fld2, $Fld3);
$INSTRUMENT_NAME = $Fld1;  #set INSTRUMENT_NAME to file name
$TEMP_NAME_FOUND = 0;

#====================================================
#====================================================
#====================================================

  open(INC_FILE, ">$INC_FILENAME") || die "Doh!  Cannot open file for writing: ".'"'.$INC_FILENAME.'"'."\n";
  close(INC_FILE);

#====================================================
#====================================================
#====================================================
#Read and process data file

open (DATAFILE, $XML_fname) || die "Doh!  Cannot open file for reading: ".'"'.$XML_fname.'"'."\n";

#if ($DEBUG_FLAG_1)
  { print "Reading file.....\n"; }
#This is the file read portion of the script
while (<DATAFILE>)
{

  #  <description>
#PHX_THCTL instrument: Contains the Phoenix system Databus and EventSwitch
  #  </description>

  ($Fld1,$Fld2,$Fld3,$Fld4,$Fld5,$Fld6,$Fld7,$Fld8,$Fld9) = split(/\s+/, $_);

#printf("Fld1 = %s, Fld2 = %s, Fld3 = %s, Fld4 = %s, Fld5 = %s\n",
#      $Fld1, $Fld2, $Fld3, $Fld4, $Fld5, );  

  if ($Fld1 eq '<instrument')
  {

    #Fld1  2          3
    #
    #<instrument name="PHX_THCTL">

    ($subFld1, $FULL_NAME, $subFld3) = split(/\"/, $Fld2);

    #Look to see if the name ends in _TEMP
    $nameLen = length($FULL_NAME);
    if ($nameLen > 4)
    {
      $last5 = substr($FULL_NAME, $nameLen - 5, 5);
      if ($DEBUG_FLAG_2)
      {
	printf("FULL_NAME = %s\n", $FULL_NAME);
	printf("last 4 chars of FULL_NAME = %s\n", $last5);
      }
      if ($last5 eq '_TEMP')
        { $TEMP_NAME_FOUND = 1; }
    }

    #If the instrument name did NOT end with "_TEMP" then use the
    #'FULL_NAME' field to set the var INSTRUMENT_NAME.  This is some
    #trickery to get around the fact that some new boards have, at
    #least at first, a temporary software name.  For example, the
    #board PHX_MP1 (a.k.a. MP1) had the following in its XML file:
    #  <instrument name ="TORNADO_979_1469_TEMP"
    #
    #This caused this script grief because we need the 'PHX_MP1' name
    #to access the proper derived .h file yet we need the full name
    #to print the proper namespace.
    #
    if ($TEMP_NAME_FOUND == 0)
    {
      $INSTRUMENT_NAME = $FULL_NAME;
    }

  if ($TESTER_TYPE eq "Xseries")
  {
    $XS_INSTRUMENT_NAME = $INSTRUMENT_NAME;
    ($subFld1, $subFld2, $subFld3) = split(/\_/, $INSTRUMENT_NAME);
    $INSTRUMENT_NAME = $subFld2;
  }
  if ($DEBUG_FLAG_1)
      { printf("INSTRUMENT_NAME = %s\n", $INSTRUMENT_NAME); }
  }

  elsif ($Fld2 eq '<bar')
  {
    $PARSING_BAR = 1;
    $FPGA_NAME = "NO_FPGA";

    #Fld1  2          3
    #
    #  <bar name="Segment0">

    ($subFld1, $BAR_NAME, $subFld3) = split(/\"/, $Fld3);
    if ($DEBUG_FLAG_1)
      { printf("BAR_NAME = %s\n", $BAR_NAME); }

    $barLength = length($BAR_NAME);
    $SEG_NUM = int(substr($BAR_NAME, $barLength - 1, 1));
#    printf("length = %d  segNum = %s\n", $barLength, $segNum);

    if (-e $INC_FILENAME)
    {
      open(INC_FILE, ">>$INC_FILENAME") || die "Doh!  Cannot open file for writing: ".'"'.$INC_FILENAME.'"'."\n";
      if ($WRITE_TO_FILE == 1)
      { select (INC_FILE); }

      if ($HEADER_PRINTED == 0)
      {

		printf("#pragma once\n", $INSTRUMENT_NAME);
		if ($THREE_PDI_FLAG == 1)
		{
			printf("#include \"testerbus/xdb/RegTypes.h\"\n\n");
			printf("#include \"../include/%s.h\"\n\n", $INSTRUMENT_NAME);
		}
		else
		{
			printf("#include \"core/testerbus/xdb/RegTypes.h\"\n\n");
			printf("#include \"XDB/".$TESTER_TYPE."/derived/registers/%s.h\"\n\n", $INSTRUMENT_NAME);
		}

	printf("namespace LTXC {\n");
	if ($TESTER_TYPE eq "Xseries")
	{ printf("  namespace %s {\n", $XS_INSTRUMENT_NAME); }
	else { printf("  namespace %s {\n", $INSTRUMENT_NAME); }
	$HEADER_PRINTED = 1;
      }

      printf("    namespace %s {\n", $BAR_NAME);
      select (STDOUT);

      $FPGA_NAME_PRINTED = 0;
    }
  }
  elsif ($Fld2 eq '</bar>')
  {
    $PARSING_BAR = 0;

    if (-e $INC_FILENAME)
    {
      open(INC_FILE, ">>$INC_FILENAME") || die "Doh!  Cannot open file for writing: ".'"'.$INC_FILENAME.'"'."\n";
      if ($WRITE_TO_FILE == 1)
      { select (INC_FILE); }

      if (!($FPGA_NAME eq "NO_FPGA"))
      {  printf("      }  //namespace FPGA\n");  }  #namespace FPGA
      printf("    }  //namespace BAR\n");
      close(INC_FILE);
      select (STDOUT);
    }
  }

  if ($PARSING_BAR)
  {
    if ($Fld2 eq '<include')
    {
      #Fld1  2          3
      #
      #    <include file="Module/CPIN.xml" module="CPI_Seg0_Page01"/>
      #    <include file="Module/CPIN.xml" module="CPI_Itr_Control" offset="0x000" suffix="_S0"/>


      my($XML_NAME, $MOD_NAME, $SUFFIX_NAME) = convCmd($Fld3, $XML_NAME, $MOD_NAME, $SUFFIX_NAME);
      my($XML_NAME, $MOD_NAME, $SUFFIX_NAME) = convCmd($Fld4, $XML_NAME, $MOD_NAME, $SUFFIX_NAME);
      my($XML_NAME, $MOD_NAME, $SUFFIX_NAME) = convCmd($Fld5, $XML_NAME, $MOD_NAME, $SUFFIX_NAME);
      my($XML_NAME, $MOD_NAME, $SUFFIX_NAME) = convCmd($Fld6, $XML_NAME, $MOD_NAME, $SUFFIX_NAME);
      my($XML_NAME, $MOD_NAME, $SUFFIX_NAME) = convCmd($Fld7, $XML_NAME, $MOD_NAME, $SUFFIX_NAME);

#      printf("XML_NAME = %s\n", $XML_NAME);
#      printf("MOD_NAME = %s\n", $MOD_NAME);
#      printf("SUFFIX_NAME = %s\n", $SUFFIX_NAME);

      processModule($XML_NAME, $MOD_NAME, $SUFFIX_NAME); 
    }
  }
}  #while DATAFILE

############################
#Print end braces, struct definition, and fill out array of structures.
############################
if (-e $INC_FILENAME)
{
  open(INC_FILE, ">>$INC_FILENAME") || die "Doh!  Cannot open file for writing: ".'"'.$INC_FILENAME.'"'."\n";
  if ($WRITE_TO_FILE == 1)
  { select (INC_FILE); }

  printf("  }  //namespace INSTRUMENT\n");
  printf("}  //namespace LTXC\n\n");

  printf("struct phxRegInfo\n");
  printf("{\n");
  printf("   const char* regName;\n");
  printf("   unsigned int regNum;  //Numeric constant for register address\n");
  printf("   unsigned int wrMask;\n");
  printf("   unsigned int weMask;\n");
  printf("   unsigned int rdMask;\n");
  printf("   unsigned int segNum;\n");  #What segment - this is for the DCV read/write function.
  printf("   unsigned int regFmt;  // Resource spacing - One register per how many resources\n");
  printf("   unsigned int specialHandling;  // for instrument-specific test code\n");
  printf("};\n\n");

#  printf("using namespace LTXC::THCTL::Segment2::THC;\n\n");

  printf("phxRegInfo %s_REGTEST[] = {\n", $INSTRUMENT_NAME);

  for ($tmp_cnt = 0; $tmp_cnt < $REG_COUNT; $tmp_cnt++)
  { 
    my $tmp_name = $REG_NAMES[$tmp_cnt];
    my $tmp_seg  = $REG_SEGS[$tmp_cnt];
    if ($TESTER_TYPE eq "Xseries")
    { $tmp_namespace = "LTXC::".$XS_INSTRUMENT_NAME."::".$REG_DATA[$tmp_seg]{$tmp_name}{$REG_SEG_NAME_KEY}."::".$REG_DATA[$tmp_seg]{$tmp_name}{$REG_FPGA_NAME_KEY}; }
    else
    { $tmp_namespace = "LTXC::".$INSTRUMENT_NAME."::".$REG_DATA[$tmp_seg]{$tmp_name}{$REG_SEG_NAME_KEY}."::".$REG_DATA[$tmp_seg]{$tmp_name}{$REG_FPGA_NAME_KEY};}
    my $tmp_suffix = $REG_DATA[$tmp_seg]{$tmp_name}{$REG_SUFFIX_NAME_KEY};

    printf("   { \"%s", $tmp_name);

    printf("\",\n");
    printf("     %s::%s%s,\n", $tmp_namespace, $tmp_name);
    printf("     %s::%s_REGTEST_WR_MASK,   \n", $tmp_namespace, $tmp_name);
    printf("     %s::%s_REGTEST_WE_MASK,   \n", $tmp_namespace, $tmp_name);
    printf("     %s::%s_REGTEST_RD_MASK,   \n", $tmp_namespace, $tmp_name);

    printf("     %d,  %d,  %d },\n", , $REG_DATA[$tmp_seg]{$tmp_name}{$REG_SEG_NUM_KEY},
      $REG_DATA[$tmp_seg]{$tmp_name}{$REG_FMT_KEY},
      $REG_DATA[$tmp_seg]{$tmp_name}{$REG_SPECIAL_HANDLING_KEY},
      );

    if ($DEBUG_FLAG_2)
    {
      printf("Found register \"%s\"\n", $tmp_name);
      printf("    WRITE_MASK    = 0x%X\n", $REG_DATA{$tmp_name}{$WRITE_MASK_KEY});
      printf("    WRITE_EN_MASK = 0x%X\n", $REG_DATA{$tmp_name}{$WRITE_EN_MASK_KEY});
      printf("    READ_MASK     = 0x%X\n", $REG_DATA{$tmp_name}{$READ_MASK_KEY});
    }
  }  #Register loop

  #print out LAST_REG key
  printf("   { \"LAST_REG\",  0,  0,  0,  0,  0,  0}\n");

  printf("};\n\n");

  close(INC_FILE);
  select (STDOUT);
}

printf("Done!\n");

sub convCmd
{
    my($fld, $xmlName, $modName, $suffixName) = @_;

    ($subFld1, $PARM_VAL, $subFld3) = split(/\"/, $fld);
    ($cmd, $subFld2) = split(/\=/, $fld);
    if ($cmd eq 'file') {
	$xmlName = $PARM_VAL;
    }
    elsif ($cmd eq 'module') {
	$modName = $PARM_VAL;
    }
    elsif ($cmd eq 'suffix') {
	$suffixName = $PARM_VAL;
    }
    return ($xmlName, $modName, $suffixName);
}

sub processModule
{
  my($xmlName, $modName, $suffixName) = @_;

#  if (($modName eq "CPI_Seg0_Pg48_to_SegIF_pg0") || ($modName eq "CPI_Seg0_Serial"))
#{ return; }

  #prepend path to XML files
   $xmlName = "/vobs/idrivers/XDB/".$TESTER_TYPE."/".$xmlName;
#printf("xmlName = %s,  modName = %s  suffixName = %s\n", $xmlName, $modName, $suffixName);

  open (MODFILE, $xmlName) || die "Doh!  processModule cannot open file for reading!\n";

  if ($DEBUG_FLAG_1)
    { printf("Reading file %s.....\n", $xmlName); }
  #This is the file read portion of the script
  while (<MODFILE>)
  {
    ($Fld1,$Fld2,$Fld3,$Fld4,$Fld5,$Fld6,$Fld7,$Fld8,$Fld9) = split(/\s+/, $_);

    if ($Fld2 eq '<fpga')
    {
      ($subFld1, $locFpgaName, $subFld3) = split(/\"/, $Fld3);
#printf("locFpgaName = %s, FPGA_NAME = %s\n", $locFpgaName, $FPGA_NAME);
      #If new FPGA we need to start a new block.
      if (!($locFpgaName eq $FPGA_NAME))
      {
	if (!($FPGA_NAME eq "NO_FPGA"))
	{
	  if (-e $INC_FILENAME)
	  {
	    open(INC_FILE, ">>$INC_FILENAME") || die "Doh!  Cannot open file for writing: ".'"'.$INC_FILENAME.'"'."\n";
	    if ($WRITE_TO_FILE == 1)
	      { select (INC_FILE); }

	    printf("      }  //namespace FPGA\n");
	    select (STDOUT);
	  }
	}

	$FPGA_NAME = $locFpgaName;

	if (-e $INC_FILENAME)
        {
	  open(INC_FILE, ">>$INC_FILENAME") || die "Doh!  Cannot open file for writing: ".'"'.$INC_FILENAME.'"'."\n";
	  if ($WRITE_TO_FILE == 1)
          { select (INC_FILE); }

	  printf("      namespace %s { \n", $FPGA_NAME);
	  select (STDOUT);

	  $FPGA_NAME_PRINTED = 1;
	}
      }
    }  #if <fpga

    if ($Fld2 eq '</module>')
    {
      $PARSING_MODULE = 0;
    }
    elsif ($Fld2 eq '<module')
    {
      ($modType, $MODULE_NAME, $subFld3) = split(/\"/, $Fld3);
#printf("Looking for module name %s\n", $modName);

      if ($modType eq 'prefix=')
	{
#	  printf("found prefix Fld4 = %s, Fld5 = %s  \n", $Fld4, $Fld5);
	  ($modType, $MODULE_NAME, $subFld3) = split(/\"/, $Fld4);
#printf("Looking for module name %s to match %s\n", $MODULE_NAME, $modName);
	}

      if ($MODULE_NAME eq $modName)
      {
#	printf("Found module %s\n", $MODULE_NAME);
	$PARSING_MODULE = 1;

	if (-e $INC_FILENAME)
        {
	  open(INC_FILE, ">>$INC_FILENAME") || die "Doh!  Cannot open file for writing: ".'"'.$INC_FILENAME.'"'."\n";
	  if ($WRITE_TO_FILE == 1)
	  { select (INC_FILE); }

	  printf("     // Begin Module %s\n", $modName);
	  select (STDOUT);
	}
      }  #if $MODULE_NAME == $modName
    }

    if ($PARSING_MODULE)
    {

      #Fld1  2          3           4
      #    <register name="TH_CSR"  testable="yes">
      #
      if ($Fld2 eq '<register')
      {
	($subFld1,$subFld2,$subFld3) = split(/\"/, $Fld4);
#printf("subFld1 = %s, subFld2 = %s, subFld3 = %s\n", $subFld1,$subFld2,$subFld3); 
	if (($subFld1 eq "testable=") &&($subFld2 eq "no"))
	{
#	  printf("Found non-test register %s\n", $REG_NAME);
	  $PARSING_REGISTER = 0;
	  $SKIP_REGISTER = 1;
	}
	else
        {
#	  printf("Found testable register %s\n", $REG_NAME);
	  $SKIP_REGISTER = 0;

	  $PARSING_REGISTER = 1;
	  $PARSING_BIT_FIELD = 0;
	  $PARSING_BIT_MASK = 0;
	  $PARSING_BIT_ACCESS = 0;
	  $READ_WRITE_MASK = 0;
	  $READ_MASK = 0;
	  $WRITE_MASK = 0;
	  $WRITE_EN_MASK = 0;
	  $WRITE_ONLY_MASK = 0;  #Bits that are write-only to filter out.
	  $READ_ONLY_MASK = 0;   #Bits that are read-only to filter out.

	  #  #Fld  1      2        3
	  #  #    name= " TH_CSR " >
	  ($subFld1,$subFld2,$subFld3) = split(/\"/, $Fld3);
	  #    printf("%s %s %s %s %s\n", $subFld1, $subFld2, $subFld3);
	  if ($DEBUG_FLAG_2)
	    { printf("\n====================\n"); }
	  $REG_NAME = $subFld2.$suffixName;

	  if ($DEBUG_FLAG_2)
	    { printf("register name = %s  segment = %s\n", $REG_NAME, $SEG_NUM); }
	}
      }
      elsif ($Fld2 eq '</register>')
      {
	$PARSING_REGISTER = 0;

	if (!($SKIP_REGISTER))
	{
	  $REG_NAMES[$REG_COUNT] = $REG_NAME;
	  $REG_SEGS[$REG_COUNT] = $SEG_NUM;
	  $REG_NAMES[$REG_COUNT + 1] = "LAST_REG";
	  $REG_SEGS[$REG_COUNT + 1] = -1;

	  $REG_DATA[$SEG_NUM]{$REG_NAME}{$WRITE_MASK_KEY} = $WRITE_MASK;
	  $REG_DATA[$SEG_NUM]{$REG_NAME}{$WRITE_EN_MASK_KEY} = $WRITE_EN_MASK;
	  $REG_DATA[$SEG_NUM]{$REG_NAME}{$READ_MASK_KEY} = $READ_MASK;
	  $REG_DATA[$SEG_NUM]{$REG_NAME}{$REG_SEG_NAME_KEY} = $BAR_NAME;
	  $REG_DATA[$SEG_NUM]{$REG_NAME}{$REG_SEG_NUM_KEY} = $SEG_NUM;
	  $REG_DATA[$SEG_NUM]{$REG_NAME}{$REG_FPGA_NAME_KEY} = $FPGA_NAME;
	  $REG_DATA[$SEG_NUM]{$REG_NAME}{$REG_SUFFIX_NAME_KEY} = $suffixName;
	  $REG_DATA[$SEG_NUM]{$REG_NAME}{$REG_FMT_KEY} = $REG_FMT_NUM;
	  if (($INSTRUMENT_NAME eq 'PHX_UCST') && ($FPGA_NAME eq 'UCST_C')) {
	    # This case allows for "unusual" instruments and modules, such as the
	    # UCST-C FPGA, which require special handling in the board-specific
	    # diagnostic code.
	    $REG_DATA[$SEG_NUM]{$REG_NAME}{$REG_SPECIAL_HANDLING_KEY} = 1;
	  }
	  else {
	    $REG_DATA[$SEG_NUM]{$REG_NAME}{$REG_SPECIAL_HANDLING_KEY} = 0;
	  }
#printf(">>>>>SEG_NUM = %d, REG_NAME = %s, suffixName = %s, REG_FMT_NUM  = %d\n", $SEG_NUM, $REG_NAME, $suffixName, $REG_FMT_NUM);

	  $REG_COUNT++;

	  if ($DEBUG_FLAG_2)
	  {
	    if ($WRITE_MASK != 0)
            {
	      printf("%s WRITE_MASK = 0x%X\n", $REG_NAME, $REG_DATA{$REG_NAME}{$WRITE_MASK_KEY});
	      if ($WRITE_EN_MASK != 0)
		{ printf("WRITE_EN_MASK = 0x%X\n", $WRITE_EN_MASK); }
	    }
	    else
	    { printf("READ ONLY REGISTER\n"); }

	    if ($READ_MASK != 0)
	    {  printf("READ_MASK = 0x%X\n", $READ_MASK); }
	  }

	  if (-e $INC_FILENAME)
          {
	    open(INC_FILE, ">>$INC_FILENAME") || die "Doh!  Cannot open file for writing: ".'"'.$INC_FILENAME.'"'."\n";
	    if ($WRITE_TO_FILE == 1)
	      { select (INC_FILE); }

	    if ($HEADER_PRINTED == 0)
	    {
	      printf("#include \"testerbus/xdb/RegTypes.h\"\n\n");
	      printf("#include \"%s.h\"\n\n", $INSTRUMENT_NAME);
	      printf("namespace LTXC {\n");
	      printf("  namespace %s {\n", $INSTRUMENT_NAME);
	      $HEADER_PRINTED = 1;
	    }

	    printf("        // Definitions for %s::%s\n", $MODULE_NAME, $REG_NAME);
	    printf("        const XDB::REGTEST_MIN_FPGA_REV     %s_REGTEST_MIN_FPGA_REV = 0;\n", $REG_NAME);
	    printf("        const XDB::REGTEST_WR_MASK  %s_REGTEST_WR_MASK = 0x%X;\n", $REG_NAME, $WRITE_MASK);
	    printf("        const XDB::REGTEST_WE_MASK          %s_REGTEST_WE_MASK = 0x%X;\n", $REG_NAME, $WRITE_EN_MASK);
	    printf("        const XDB::REGTEST_RD_MASK  %s_REGTEST_RD_MASK = 0x%X;\n", $REG_NAME, $READ_MASK);

	    select (STDOUT);
	  }
	}
      }

      if ($PARSING_REGISTER)
      {
	if ($Fld2 eq '</bit_field>')
        {
	  $PARSING_BIT_FIELD = 0;
	  #      printf("READ_MASK = 0x%X\n", $READ_MASK);
	}
 
	if ($PARSING_BIT_FIELD)
        {
	  if ($Fld2 eq '</bit_mask>')
          {
	    $PARSING_BIT_MASK = 0;
	  }

	  if ($PARSING_BIT_MASK)
          {
	    $BIT_MASK = hex $Fld2;
	  #	printf("Found bit_mask of 0x%X  ", $BIT_MASK);
	  }

	  if ($Fld2 eq '</bit_access>')
          {
	    $PARSING_BIT_ACCESS = 0;
	  }

	  if ($PARSING_BIT_ACCESS)
          {
#	printf("%s\n", $Fld2);
	    if ($Fld2 eq 'R')
	    {
	      $READ_ONLY_MASK = $READ_ONLY_MASK | $BIT_MASK;
	    }
	    elsif ($Fld2 eq 'RW')
	    {
	      $READ_MASK = $READ_MASK | $BIT_MASK;
	      $WRITE_MASK = $WRITE_MASK | $BIT_MASK;
	    }
	    elsif ($Fld2 eq 'W')
	    {
	      $WRITE_ONLY_MASK = $WRITE_ONLY_MASK | $BIT_MASK;
	    }
	    elsif ($Fld2 eq 'WE')
	    {
	      $WRITE_EN_MASK = $WRITE_EN_MASK | $BIT_MASK;
	    }
	  }

	  if ($Fld2 eq '<bit_access>')
          {
	    $PARSING_BIT_ACCESS = 1;
	  }

	  if ($Fld2 eq '<bit_mask>')
          {
	    $PARSING_BIT_MASK = 1;
	  }

	}  #if $PARSING_BIT_FIELD

	if ($Fld2 eq '<bit_field')
        {
	  $PARSING_BIT_FIELD = 1;
	}

        #  Fld2                  Fld3
        #<register_description resources="0-15" size="32" >
        #<register_description resources="0,8..15" size="32" >
        #<register_description resources="0,12..15" size="32" >
	if ($Fld2 eq '<register_description')
        {
          $rscStr = "";
          @subStrings = ($Fld3,$Fld4,$Fld5,$Fld6,$Fld7,$Fld8,$Fld9);
          for my $subStr (@subStrings)
          {
            if (index($subStr, 'resources=') != -1)
            {
              $rscStr = $subStr;
              last;
            }
          }
          ($subFld1, $subFld2) = split(/\=/, $rscStr);
          if ($subFld1 ne "")
          {
             #Remove quotes
             ($subFld3, $subFld4) = split(/\"/, $subFld2);
             #Look at first two
             $first2 = substr($subFld4, 0, 2);
             if ($first2 eq '0-')
             { $REG_FMT_NUM = 1; }
             else
             {
               $nameLen = length($subFld4);
               ($REG_FMT_NUM) = split(/\./, substr($subFld4, 2, $nameLen-2));
             }
          }
	  else
	    { $REG_FMT_NUM = 0; }
	}
      }  #if ($PARSING_REGISTER)

    }  #if ($PARSING_MODULE)

  }  #while (<MODFILE>)
  close (MODFILE);

}  #sub processModule
