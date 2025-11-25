# By: Michael P. Bruno
# Module: xml_to_una.pl
# Created: Mar 30, 2010
# Description:
#    This script will search for specific arguments in an XML file
#    and create an output file of .una type with test objects that
#    can be used to create a test progam (.una file).
#
#    The flow is this:  
#    1) Find group name
#    2)   Find first task name and start new UTask block.
#    3)   Record task info until next group is found
#    4) Repeat steps 2 & 3 for all subsequent groups
#
#    NOTE: This is a very simple script - it is currently 
#    only able to parse a very simple XML file, i.e. one with only
#    one test group.  It takes the last group name found and uses
#    it as the '__Test' name in the .una file.
#
#    NOTE: This script replaces all spaces, slashes, and dashes
#          in the test name field with underscore because this
#          is required for Unison to properly parse it.
#
# History:
#    2010/06/10 -mpb- Updated for new uno syntax.
#
#    2010/07/08 vkurkchi Updated for una format syntax, added multiple
#               task handling, position generation.
#
#    2010/07/20 -mpb- Corrected .una file header.  Added supplemental flows.
#                     Removed ltx/methods & ltx/libraries from SearchPaths.
#                     Commented out extra reset bin from main flow.  Added
#                     StartFlow and EndFlow nodes to main flow.
#
#    2010/08/25 -mpb- Added missing DiagUnload sub-flow.
#
#    2010/09/01 -mpb- Added 'ContinueOnFail' to all test objects.  Re-routed
#                     flows to connect both exit ports to next node except
#                     for the last node which is connected to the bins.
#
#    2010/11/03 -mpb- SPR 132083 - Fix bin mapping.
#
#    2010/12/03 -mpb- SPR 132779 - Add check for UNTESTED tag in comment.
#
#    2010/12/13 -mpb- SPR 132796 - Add new flags for factory only tasks
#                     and tool tasks.
#
#    2011/02/03 -mpb- SPR 133171 - Add new flags for customer only tasks.
#
#    2011/04/18 -Lew- SPR 134602 - Add Reset flow
#
#    2016/01/28 -mpb- SPR 161190 - Add filter for Phoenix only tasks.
#
#====================================================
#
# Usage: /usr/bin/perl xml_to_una.pl <XML_FILENAME>.xml
#
# This results in a <XML_FILENAME>.una output
#
# Optional:  -una <UNA_NAME>
#
# This results in an external refrence to <UNA_NAME>.una
# to be added to the generated .una file
# Using -una without <UNA_NAME> is not allowed.
#
# Optional:  -uno <UNO_NAME>
#
# This results in an external refrence to <UNO_NAME>.uno
# to be added to the generated .una file  The default
# <UNO_NAME> is the <XML_FILENAME>.uno or <UNA_NAME>.uno
# if -una is used and <UNA_NAME> is specified.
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
$MAX_TESTS = 256;
$TEST_NAMES[$MAX_TESTS];

$NORMAL_GROUP = 0;
$TOOL_GROUP = 1;
$MAX_GROUPS = 64;
$GROUP_TYPES[$MAX_GROUPS];
$GrpType = $NORMAL_GROUP;

$PARSING_GROUP_BLOCK = 0; 
$PARSING_TASK_BLOCK = 0; 

$TASK_HEADER_PRINT = 1;
$GROUP_COUNT = 0;

$PRINT_UNA_FILE = 1;
$UNA_FILENAME = "";

$UNA_FLAG = 0;
$UNA_NAME = "";
$UNO_FLAG = 0;
$UNO_NAME = "";
$UNO_LIB_NAME = "";
$TEST_PROG_NAME = "";
$DEBUG_FLAG_1 = 0;
$DEBUG_FLAG_2 = 0;
$SINGLELINE_COMMENT_FOUND = 0;
$MULTILINE_COMMENT_FOUND  = 0;

#####XML related vars
$FIRST_TASK_GROUP = 1;

#====================================================
#Initialize variables
for($cnt = 0; $cnt < $MAX_TESTS; $cnt++)
{ $TEST_NAMES[$cnt] = ''; }

$funcNum = 0;
$HEADER_PRINTED = 0;
$FOOTER_PRINTED = 0;
$SUBFLOW_PRINTED = 0;
$TASK_PRINTED = 0;
$GROUP_NAME_PRINTED = 0;
$START_FLOW_PRINTED == 0;

$GROUP_NAME = 'NO_GROUP';
$PORT_CONNECTIONS = '';

$TASK_PREFIX = 'UTest_1_';
$TASK_START_NUM = 47;

$TASK_NODE = '';
$TASKS = '';
$TASK_ID = 2000000;

$OLD_TASK_NM = '';

$TEST_PASS_NODE = 'Pass_50';
$TEST_FAIL_NODE = 'Fail_54';

$FAIL_X = 10;
$FAIL_Y = 200;
$PASS_X = 10;
$PASS_Y = 300;

#Location of RESET bin
$RESET_X = 10;
$RESET_Y = 10;

$NODE_START_X = 80;
$NODE_LIMIT_X = 700;
$NODE_STEP_X = 110;
$NODE_X = $NODE_START_X;

$TOOL_NODE_START_X = 900;
$TOOL_NODE_LIMIT_X = 1000;
$TOOL_NODE_STEP_X = 80;
$TOOL_NODE_STEP_Y = 150;
$TOOL_NODE_X = $TOOL_NODE_START_X;

$NODE_START_Y = 200;  #was 30;
$NODE_LIMIT_Y = 10;  #was 600;
$NODE_ROW_STEP_Y = 150;
$NODE_VARY_Y = -30;  #How much to change in between nodes
$NODE_Y = $NODE_START_Y;
$TOOL_NODE_Y = $NODE_START_Y;

$PORT_0_POS = 70;
$PORT_1_POS = 105;
$INPUT_PORT_POS = 270;

$ROW_TEST_CNT = 0;
$ROW_CNT = 1;

#====================================================
#====================================================
#====================================================

#====================================================
#Examine input arguments
$fname = @ARGV[$0];
printf("fname = %s\n", $fname);

$argCnt = 1;
while (!(@ARGV[$argCnt] eq ''))
{
  $numArgs = $#ARGV + 1;
#  printf("Script found %d input arguments\n", $numArgs);
#  printf("ARGV #%d = %s\n", $argCnt, @ARGV[$argCnt]);
  if (@ARGV[$argCnt] eq '-una')
  {
    $UNA_FLAG = 1;
    $argCnt++;
    if (($argCnt == $numArgs) || (@ARGV[$argCnt] eq '-uno'))
    { die "No file name found for -una option!\n"; }

    $UNA_NAME = @ARGV[$argCnt];
  }
  elsif (@ARGV[$argCnt] eq '-uno')
  {
    $UNO_FLAG = 1;
    $argCnt++;
    $UNO_NAME = @ARGV[$argCnt];
  }
  elsif (@ARGV[$argCnt] eq '-debug1')
  { $DEBUG_FLAG_1 = 1;  }
  elsif (@ARGV[$argCnt] eq '-debug2')
  { $DEBUG_FLAG_2 = 1;  }
  else
  {
    $errStr = "Found unknown ARGV #".$argCnt." = ".@ARGV[$argCnt]."\n";
    die $errStr;
  }
  $argCnt++
}

if ($fname eq '')
{
  print("File name?\n");
  $fname = <STDIN>;
  if ($fname == -1)
  { 
    $fname = 'test_file.xml'; 
  }
}
printf("Looking at file %s\n", $fname);

#split input file name by '.'
($Fld1,$Fld2,$Fld3,$Fld4,$Fld5,$Fld6,$Fld7,$Fld8,$Fld9) = split(/\./, $fname);
#printf("Fld1 = %s, Fld2 =  %s, Fld3 =  %s\n", $Fld1, $Fld2, $Fld3);

#====================================================
#====================================================
#====================================================

#Create new files with appropriate extensions
if ($PRINT_UNA_FILE)
{
  if ($UNA_FLAG)
  { 
    $UNA_FILENAME = $UNA_NAME.".una";
    $TEST_PROG_NAME = $UNA_NAME;
  }
  else
  { 
  $UNA_FILENAME = $Fld1.".una";
    $TEST_PROG_NAME = $Fld1;
  }

    open(UNA_FILE, ">$UNA_FILENAME") || die "Doh!  Cannot open .una output file for writing!\n";
    close(UNA_FILE);
    
    if (-e $UNA_FILENAME)
    {open (UNA_FILE, ">>$UNA_FILENAME") || die "Doh!  Cannot open output file for writing!\n"; }
    else
    {open (UNA_FILE, ">$UNA_FILENAME") || die "Doh!  Cannot open output file for writing!\n"; }

  if ($UNO_NAME eq "")
  {
    #default is to make uno name the same as the input XML file.
    $UNO_NAME = $Fld1;
  }
  $UNO_LIB_NAME = $Fld1."_library"; #163665
}

#====================================================
#====================================================
#====================================================
#Read and process data file

open (DATFILE, $fname) || die "Doh!  Cannot open file for reading!\n";

print "Reading file.....\n";


#This is the file read portion of the script.  This first pass looks for Phoenix specific tasks
while (<DATFILE>)
{
  #Fld1  2             3 4    5 6      7 8         9
  #      <Task Name="DPIN96.CKR.MC_DMA_Stream_Loading_Verify">
  #
  ($Fld1,$Fld2,$Fld3,$Fld4,$Fld5,$Fld6,$Fld7,$Fld8,$Fld9) = split(/\s+/, $_);
  if ($Fld2 eq '<Task')
  {
    ($tmpFld1,$tmpTaskName,$tmpFld2) = split(/\"/, $Fld3);
  }
  ($subFld1,$subFld2,$subFld3) = split(/\>/, $Fld2);
  if($subFld1 eq '<TesterType')
  {
    ($testerType,$tmpFld2,$tmpFld3) = split(/\</, $subFld2);
    $TASK_TESTER_TYPE {$tmpTaskName } = $testerType;
    if ($DEBUG_FLAG_1)
    { 
      printf("TASK %s TesterType = %s\n", $tmpTaskName, $TASK_TESTER_TYPE {$tmpTaskName }); 
    }
  }
}
close (DATFILE);

#This is the file read portion of the script
open (DATFILE, $fname) || die "Doh!  Cannot open file for reading!\n";

$SINGLELINE_COMMENT_FOUND = 0;
$MULTILINE_COMMENT_FOUND  = 0;

while (<DATFILE>)
{
  #Fld1  2             3 4    5 6      7 8         9
  #      <Task Name="DPIN96.CKR.MC_DMA_Stream_Loading_Verify">
  #
  ($Fld1,$Fld2,$Fld3,$Fld4,$Fld5,$Fld6,$Fld7,$Fld8,$Fld9) = split(/\s+/, $_);

  $SINGLELINE_COMMENT_FOUND = 0;

  # Check for single line comments.  We'll pass these through the parser
  if (/<!--(?:.)*?-->/)
  {
    $SINGLELINE_COMMENT_FOUND = 1;
  }

  # Check for closure of previous multiline comment
  if (not $SINGLELINE_COMMENT_FOUND and $MULTILINE_COMMENT_FOUND)
  {
    if (/-->(?:)*/)
    {
      # Found the terminating comment tag 
      $MULTILINE_COMMENT_FOUND = 0;
    }
    # This line is either part of a multiline comment or contains the closing comment
    # Skip the line in either case
    next;
  }
  
  # Check for start of a multitline comment
  if(not $SINGLELINE_COMMENT_FOUND)
  {
    # Check for start of a comment  
    if (/<!--(?:.)*?/)
    {
      $MULTILINE_COMMENT_FOUND = 1;
      # Skip this line
      next;
    }
  }

  if ($Fld2 eq '<Group')
  {
    $PARSING_GROUP_BLOCK = 1;
    $GrpType = $NORMAL_GROUP;
    $GROUP_TYPE[$GROUP_COUNT] = $NORMAL_GROUP;
    #If we're processing tasks already this is a new group
    if ($TASKS_FOUND || $FIRST_TASK_GROUP) {
      select(UNA_FILE);
#      ($subFld1,$subFld2,$subFld3) = split(/\=/, $Fld3);
#      ($subFld1,$GROUP_NAME,$subFld3) = split(/\"/, $subFld2);
#      print("Group name = $GROUP_NAME\n");
#      printf("}\n");
      select(STDOUT);
      $FIRST_TASK_GROUP = 0;
      $GROUP_NAME_PRINTED = 0;
    }

    $funcNum = 0;  #reset function counter

    ($subFld1,$subFld2,$subFld3) = split(/\=/, $Fld3);
    ($subFld1,$GROUP_NAME,$subFld3) = split(/\"/, $subFld2);
    $TASKS_FOUND = 0;  #reset TASKS_FOUND flag at beginning of group
  }

  if ($Fld2 eq '<Task')
  {

    ($tmpFld1,$INT_TASK_NAME,$tmpFld2) = split(/\"/, $Fld3);
    if ($DEBUG_FLAG_1)
    {
      printf("BEGIN task block\n");
      printf("Found INTERNAL task name of %s\n", $INT_TASK_NAME);
    }
    $TASKS_FOUND = 1;
    $PARSING_TASK_BLOCK = 1;
    $TASK_NAME_FOUND = 0;
    $TASK_NAME_WRITTEN = 0;
    $FIRST_TASK_GROUP = 0;
    $UNTESTED_FOUND = 0;
    $FACTORY_FOUND = 0;
    $CUSTOMER_FOUND = 0;
    ($subFld1,$subFld2,$subFld3) = split(/\=/, $Fld3);
    ($subFld1,$TASK_NAME,$subFld3) = split(/\"/, $subFld2);
  }
  elsif ($Fld2 eq '</Group>')
  {
#printf("Found end group\n");
    $PARSING_GROUP_BLOCK = 0;
    $GROUP_COUNT++;

    # This means we reached the end of the XML Group
    # Closing braces for last group, but skip the 
    # DiagMainFlow, which gets in here somehow.
    if(length($OLD_TASK_NM) != 0)
    {
      $TASK_NODE = $TASK_NODE . "        }\n";
      $TASK_NODE = $TASK_NODE . "    }\n";
    }
  }
  elsif ($Fld2 eq '</Task>')
  {
    if ($DEBUG_FLAG_1) { printf("END task block\n"); }
    $PARSING_TASK_BLOCK = 0;
  }
  elsif ($Fld1 eq '</TaskDescription>')
  {
    # This means we reached the end of the XML task list
    # Closing braces for last user block
    $TASK_NODE = $TASK_NODE . "        }\n";
    $TASK_NODE = $TASK_NODE . "    }\n";

    $TASK_NM = $TASK_PREFIX . $TASK_START_NUM;

    $TASK_NODE = $TASK_NODE . "    __TestGroup DcvEndFlow {\n";
    $TASK_NODE = $TASK_NODE . "        __XCoord = ($NODE_X,$NODE_Y);\n";
    $TASK_NODE = $TASK_NODE . "        __Port[0] {\n";
    $TASK_NODE = $TASK_NODE . "            __PortPosition = $PORT_0_POS;\n";
    $TASK_NODE = $TASK_NODE . "        }\n";
    $TASK_NODE = $TASK_NODE . "        __Port[1] {\n";
    $TASK_NODE = $TASK_NODE . "            __PortPosition = $PORT_1_POS;\n";
    $TASK_NODE = $TASK_NODE . "        }\n";
    $TASK_NODE = $TASK_NODE . "        __InputPosition = $INPUT_PORT_POS;\n";
    $TASK_NODE = $TASK_NODE . "        __TestID = \"$TASK_ID\";\n";
    $TASK_NODE = $TASK_NODE . "        __Exec = __Test {\n";
    $TASK_NODE = $TASK_NODE . buildTestBlock("DcvEndFlow");
    $TASK_NODE = $TASK_NODE . "    }\n";
    $NODE_X += $NODE_STEP_X;
    $NODE_Y += $NODE_VARY_Y;

    #establish port connections
    if(length($OLD_TASK_NM) != 0)
    {
      $PORT_CONNECTIONS = $PORT_CONNECTIONS . "        DcvStartFlow __Port[0] = $GROUP_NAME;\n";
      $PORT_CONNECTIONS = $PORT_CONNECTIONS . "        DcvStartFlow __Port[1] = $GROUP_NAME;\n";
    }
    $OLD_TASK_NM = $TASK_NM;      
  }

  if ($PARSING_GROUP_BLOCK)
  {
#    printf("Parsing group block\n");
    ($grFld1,$grpFld2,$grpFld3) = split(/\>/, $Fld2);

    if ($Fld2 eq '<!--')
    {
      #If a comment found, look for TOOLS
      if ($Fld3 eq 'TOOLS')
      {
        $GrpType = $TOOL_GROUP;
#   printf("Found TOOLS for %s\n", $GROUP_NAME);
      }
    }
  }

  if ($PARSING_TASK_BLOCK)
  {
    ($extFld1,$nameFld1,$subFld3) = split(/\>/, $Fld2);

    if ($extFld1 eq '<ExtName')
    {
      $TASK_NAME_FOUND = 1;
      tr/ /_/;  #substitute space with underscore
      tr/-/_/;  #substitute dash with underscore
      tr/\//_/;  #substitute backslash with underscore
      tr/(/_/;  #substitute open paren with underscore
#      tr/)//;  #substitute close paren with nothing
      $firstChar = index($_, '>') + 1;        #first char after first '>'
      $endChar = index($_, '<', $firstChar);  #last char before second '<'
      $length = $endChar - $firstChar;
      if ($DEBUG_FLAG_2)
      {
        printf("firstChar = %d, endChar = %d, length = %d\n", $firstChar, $endChar, $length);
      }
      $TEST_NAME = substr($_, $firstChar, $length);  #Stuff TEST_NAME with parsed input

      #substitute space or slash in TEST_NAME with underscore
      #NOTE: Most of this was replaced by tr commands above
      #couldn't figure out how to replace ) with nothing
      $nameLength = length($TEST_NAME);
      for ($cnt = 0; $cnt < $nameLength; $cnt++)
      {
        my $oneChar = substr($TEST_NAME, $cnt, 1);
        if ($oneChar eq ')')
        {
          substr($TEST_NAME, $cnt, 1) = ''; 
        }
      }
#      printf("ExtName = %s\n", $TEST_NAME);
    }  #if ($extFld1 eq '<ExtName')
    elsif ($extFld1 eq '<!--')
    {
      #If a comment found, look for UNTESTED
      if ($Fld3 eq 'UNTESTED')
      {
        #SPR 132779 - This code checks for a comment with the word
        #UNTESTED as the first field.  Having this word will cause
            #the task block that contains it to have it's enable boolean
        #set to false in the resulting .una file.  This is a temporary
        #fix until the task attributes are working.
        #Syntax:
        #
        #<Task Name="TaskName">
        #    <!-- UNTESTED -->
        #    rest of task description
        #<\Task>

        $UNTESTED_FOUND = 1;
      }

      #If a comment found, look for FACTORY
      if ($Fld3 eq 'FACTORY')
      {
        #SPR xxxxxx - This code checks for a comment with the word
        #FACTORY as the first field.  Having this word will cause
            #the task block that contains it to have it's enable boolean
        #set to FACTORY_FLOW in the resulting .una file.  This is a
        #work around until the task attributes are working.
        #Syntax:
        #
        #<Task Name="TaskName">
        #    <!-- FACTORY -->
        #    rest of task description
        #<\Task>

        $FACTORY_FOUND = 1;
      }

      #If a comment found, look for CUSTOMER
      if ($Fld3 eq 'CUSTOMER')
      {
        #SPR 133171 - This code checks for a comment with the word
        #CUSTOMER as the first field.  Having this word will cause
            #the task block that contains it to have it's enable boolean
        #set to CUSTOMER_FLOW in the resulting .una file.  This is a
        #work-around until the task attributes are working.
        #Syntax:
        #
        #<Task Name="TaskName">
        #    <!-- CUSTOMER -->
        #    rest of task description
        #<\Task>

        $CUSTOMER_FOUND = 1;
      }
    }

    if (($PRINT_UNA_FILE && $PARSING_TASK_BLOCK && $TASK_NAME_FOUND) && ($TASK_NAME_WRITTEN == 0))
    {
      if ($START_FLOW_PRINTED == 0)
      {
        $TASK_NM = $GROUP_NAME;

        $TASK_NODE = $TASK_NODE . "    __TestGroup DcvStartFlow {\n";
        $TASK_NODE = $TASK_NODE . "        __XCoord = ($NODE_X,$NODE_Y);\n";
        $TASK_NODE = $TASK_NODE . "        __Port[0] {\n";
        $TASK_NODE = $TASK_NODE . "            __PortPosition = $PORT_0_POS;\n";
        $TASK_NODE = $TASK_NODE . "        }\n";
        $TASK_NODE = $TASK_NODE . "        __Port[1] {\n";
        $TASK_NODE = $TASK_NODE . "            __PortPosition = $PORT_1_POS;\n";
        $TASK_NODE = $TASK_NODE . "        }\n";
        $TASK_NODE = $TASK_NODE . "        __InputPosition = 0;\n";
        $TASK_NODE = $TASK_NODE . "        __TestID = \"$TASK_ID\";\n";
        $TASK_NODE = $TASK_NODE . "        __Exec = __Test {\n";
        $TASK_NODE = $TASK_NODE . buildTestBlock("DcvStartFlow");
        $TASK_NODE = $TASK_NODE . "    }\n";
        $NODE_X += $NODE_STEP_X;
        $NODE_Y += $NODE_VARY_Y;
        if(length($OLD_TASK_NM) != 0)
        {
          $PORT_CONNECTIONS = $PORT_CONNECTIONS . "        $OLD_TASK_NM __Port[0] = $TASK_NM;\n";
          $PORT_CONNECTIONS = $PORT_CONNECTIONS . "        $OLD_TASK_NM __Port[1] = $TEST_FAIL_NODE;\n";
        }

        $OLD_TASK_NM = $TASK_NM;
            
        $TASK_ID ++;
        $TASK_START_NUM += 1;

        $START_FLOW_PRINTED = 1;
        $ROW_TEST_CNT++;
      }

      if ($GROUP_NAME_PRINTED == 0) {
        $GROUP_TYPE[$GROUP_COUNT] = $GrpType;
    #printf("GROUP_COUNT = %d, type = %d\n", $GROUP_COUNT, $GROUP_TYPE[$GROUP_COUNT]);
        $_ = $GROUP_NAME;
        tr/./_/;  #substitute period with underscore
        $GROUP_NAME = $_;   
        
        #==========================================
        #= Generating MainSubFlow function body
        #==========================================

        $TASK_NM = $TASK_PREFIX . $TASK_START_NUM;
        $TASK_NODE = $TASK_NODE . "    __TestGroup $GROUP_NAME {\n";

        if ($GrpType == $TOOL_GROUP)
        {
          $TASK_NODE = $TASK_NODE . "        __XCoord = ($TOOL_NODE_X,$TOOL_NODE_Y);\n";
        }
        else
        {
          $TASK_NODE = $TASK_NODE . "        __XCoord = ($NODE_X,$NODE_Y);\n";
        }

        $TASK_NODE = $TASK_NODE . "        __Port[0] {\n";
        $TASK_NODE = $TASK_NODE . "            __PortPosition = $PORT_0_POS;\n";
        $TASK_NODE = $TASK_NODE . "        }\n";
        $TASK_NODE = $TASK_NODE . "        __Port[1] {\n";
        $TASK_NODE = $TASK_NODE . "            __PortPosition = $PORT_1_POS;\n";
        $TASK_NODE = $TASK_NODE . "        }\n";
        if ($ROW_TEST_CNT == 0)
        { $TASK_NODE = $TASK_NODE . "        __InputPosition = 0;\n"; }
        else
        { $TASK_NODE = $TASK_NODE . "        __InputPosition = $INPUT_PORT_POS;\n"; }
        $TASK_NODE = $TASK_NODE . "        __TestID = \"$TASK_ID\";\n";
        $TASK_NODE = $TASK_NODE . "        __Exec = __Test {\n";
            
        $TASK_NODE = $TASK_NODE . sprintf("            __PortExpression[0] = __Expression { __String = %c.Result = TM_RESULT:TM_PASS%c; }\n", $DOUBLE_QUOTES, $DOUBLE_QUOTES);
        $TASK_NODE = $TASK_NODE . sprintf("            __PortExpression[1] = __Expression { __String = %cTRUE%c; }\n", $DOUBLE_QUOTES, $DOUBLE_QUOTES);
        
        #establish port connections for non-tool groups
        if ($GROUP_TYPE[$GROUP_COUNT] != $TOOL_GROUP)
        {
          # if(length($GROUP_NAME) != 0){
          if(length($OLD_TASK_NM) != 0){
            $PORT_CONNECTIONS = $PORT_CONNECTIONS . "        $GROUP_NAME __Port[0] = DcvEndFlow;\n";
            $PORT_CONNECTIONS = $PORT_CONNECTIONS . "        $GROUP_NAME __Port[1] = DcvEndFlow;\n";
          }
          $OLD_TASK_NM = $TASK_NM;
        }

        $TASK_ID ++;
        $TASK_START_NUM += 1;
        $GROUP_NAME_PRINTED = 1;

        if ($GrpType == $TOOL_GROUP)
        {
          $TOOL_NODE_Y += $TOOL_NODE_STEP_Y;
        }
        else
        {
          $NODE_X += $NODE_STEP_X;
          $NODE_Y += $NODE_VARY_Y;
        }

        #If we exceed the spcified X limit, start a new row
        if ($NODE_X > $NODE_LIMIT_X)
        {
          $NODE_Y += $NODE_START_Y + ($NODE_ROW_STEP_Y * $ROW_CNT);  #Go to next start 
          $NODE_X = $NODE_START_X;  #Reset X counter
          $ROW_TEST_CNT = 0;
        }
        else
          { $ROW_TEST_CNT++; }
      }  #GROUP_NAME_PRINTED == 0

      #==========================================
      #= Output contents of TEST_NAMES and FUNC_NAMES to .una file
      #==========================================
      $TASK_NODE = $TASK_NODE . "            __Block[".$funcNum++."] = {\n";
      $TASK_NODE = $TASK_NODE . "                __Title = $TEST_NAME;\n";

      if (($UNTESTED_FOUND == 1) || ($TASK_TESTER_TYPE {$INT_TASK_NAME } eq "PHX"))    #Disable tests marked 'UNTESTED' or for Phoenix only
      {
        if ($DEBUG_FLAG_1)
        { printf("Skipping task\n"); }
        $TASK_NODE = $TASK_NODE . sprintf("                __EnableExpression = __Expression { __String = %cFALSE%c; }\n", $DOUBLE_QUOTES, $DOUBLE_QUOTES);
      }
      else
      {
        if ($FACTORY_FOUND)
        {
          $TASK_NODE = $TASK_NODE . sprintf("                __EnableExpression = __Expression { __String = %cFACTORY_FLOW%c; }\n", $DOUBLE_QUOTES, $DOUBLE_QUOTES);
        }
        elsif ($CUSTOMER_FOUND)
        {
          $TASK_NODE = $TASK_NODE . sprintf("                __EnableExpression = __Expression { __String = %cCUSTOMER_FLOW%c; }\n", $DOUBLE_QUOTES, $DOUBLE_QUOTES);
        }
        else
        {
          $TASK_NODE = $TASK_NODE . sprintf("                __EnableExpression = __Expression { __String = %cCUSTOMER_FLOW OR FACTORY_FLOW%c; }\n", $DOUBLE_QUOTES, $DOUBLE_QUOTES);
        }
      }
      $TASK_NODE = $TASK_NODE . sprintf("                __ContinueOnFail = __Expression { __String = %cTRUE%c; }\n", $DOUBLE_QUOTES, $DOUBLE_QUOTES);
      $TASK_NODE = $TASK_NODE . "                __TestMethod {\n";
      $TASK_NODE = $TASK_NODE . "                    __Name = DiagBridgeTM;\n";
      $TASK_NODE = $TASK_NODE . sprintf("                    TaskName = __Expression { __String = %c%c%s%c%c; }\n", $DOUBLE_QUOTES, $SINGLE_QUOTE, $TASK_NAME, $SINGLE_QUOTE, $DOUBLE_QUOTES);
      $TASK_NODE = $TASK_NODE . "                }\n";
      $TASK_NODE = $TASK_NODE . "            }\n";
      
      $TASK_NAME_WRITTEN = 1;
    }  #(PRINT_UNA_FILE && PARSING_TASK_BLOCK && TASK_NAME_FOUND) && (TASK_NAME_WRITTEN == 0)

  } #PARSING_TASK_BLOCK

}  #while DATAFILE

#==========================================
#= Creating last connection
#==========================================
if(length($TASK_NM) != 0){
    $PORT_CONNECTIONS = $PORT_CONNECTIONS . "        DcvEndFlow __Port[0] = $TEST_PASS_NODE;\n";
    $PORT_CONNECTIONS = $PORT_CONNECTIONS . "        DcvEndFlow __Port[1] = $TEST_FAIL_NODE;\n";  
}
    
if ($HEADER_PRINTED == 0)
{
    select(UNA_FILE);
    printf("Unison-UDS:U1.0:S4.3;\n");
    
    #==========================================
    #= Generating Static Header
    #==========================================             
    
    printf("__TestProg %s {\n", $TEST_PROG_NAME);
    printf("    __ParamCheck = 0;\n");
    printf("    __Mode = UDSBoardUser;\n");
    printf("    __OperatorVariable[0] = CUSTOMER_FLOW;\n");
    printf("    __OperatorVariable[1] = FACTORY_FLOW;\n");
    printf("    __AdapterBoard = __AdapterBoard {\n");
    printf("    }\n");
    printf("    __Flow = MainFlow;\n");
    printf("    __BinMap = __BinMap {\n");
    printf("        __Bin Pass = 1;\n");
    printf("        __Bin LoadPass = 9;\n");
    printf("        __Bin Fail = 10;\n");
    printf("        __Bin ResetBin = 0;\n");
    printf("    }\n");
    printf("    __Mode = 0x00000000, 0x00000000, 0x00000001;\n");
    printf("    __CollectTestSummaryInfo = __True;\n");
    printf("    __FunctionalFails = 1;\n");
    printf("    __IOStreamList[0] {\n");
    printf("        __IOStreamType = DataViewIO;\n");
    printf("        __IOStreamCode = 0x00001bff;\n");
    printf("    }\n");
    printf("    __LotTypeSummary = \"Lot\";\n");
    printf("    __ReportSummary = \"Final\";\n");
    printf("    __SearchPaths {\n");
    printf("      \"\$CUSTOMER_DIR/unison/dcv/methods\";\n");
    printf("      \"\$CUSTOMER_DIR/unison/site/methods\";\n");
    printf("      \"\$CUSTOMER_DIR/unison/site/libraries\";\n");
    printf("      \"./\";\n");
    printf("    }\n");
    printf("}\n");
    
    if ($UNO_FLAG)
    {
      printf("__ExternalRef {\n");
      printf("    __Path = %c./%c;\n", $DOUBLE_QUOTES, $DOUBLE_QUOTES);
      printf("    __File = %c%s.uno%c;\n", $DOUBLE_QUOTES, $UNO_NAME, $DOUBLE_QUOTES);
      printf("}\n");
    }
    
    #==========================================
    #= Create code library UNO reference 163665
    #==========================================
    printf("__ExternalRef {\n");
    printf("    __Path = %c./%c;\n", $DOUBLE_QUOTES, $DOUBLE_QUOTES);
    printf("    __File = %c%s.uno%c;\n", $DOUBLE_QUOTES, $UNO_LIB_NAME, $DOUBLE_QUOTES);
    printf("}\n");
    
    #==========================================
    #= Generating Flows
    #==========================================
    printf("__Flow MainFlow {\n");
    printf("    OnStart = DiagMainFlow;\n");
    printf("    OnUnload = DiagUnloadFlow;\n");
    printf("    OnReset = DiagResetFlow;\n");
    printf("    OnPowerDown = DiagPowerDown;\n");
    printf("    OnInitFlow = DiagInitFlow;\n");
    printf("    __LoopNotify = __False;\n");
    printf("}\n");
    
    select(STDOUT);
    $HEADER_PRINTED = 1;
}

#==========================================
#= Generating MainSubFlow function
#==========================================
if($SUBFLOW_PRINTED == 0){
  $FAIL_X = $NODE_X + 50;
  $FAIL_Y = $NODE_Y + 200;
  $PASS_X = $FAIL_X + 100;
  $PASS_Y = $FAIL_Y;
    select(UNA_FILE);
    printf("__SubFlow DiagMainFlow {\n");
    $TASK_NODE =~ tr/-/_/;
    printf($TASK_NODE);
    printf("    __Node $TEST_PASS_NODE {\n");
    printf("        __XCoord = ($PASS_X,$PASS_Y);\n");
    printf("        __InputPosition = 0;\n");
    printf("        __TestID = \"\";\n");
    printf("        __Exec = Pass;\n");
    printf("    }\n");
    printf("    __Node $TEST_FAIL_NODE {\n");
    printf("        __XCoord = ($FAIL_X,$FAIL_Y);\n");
    printf("        __InputPosition = 0;\n");
    printf("        __TestID = \"\";\n");
    printf("        __Exec = Fail;\n");
    printf("    }\n");
    printf("    __NameFormat = \"{Exec}_{GCounter}\";\n");
    printf("    __StartNode = DcvStartFlow;\n");
    
    #==========================================
    #= Generate DiagMainFlow port connections
    #==========================================
    
    printf("    __PortConnections {\n");
    $PORT_CONNECTIONS =~ tr/-/_/;
    printf($PORT_CONNECTIONS);
    printf("    }\n");
    printf("}\n");

    #=================================
    #= Generate InitFlow
    #=================================
    printf("__SubFlow DiagInitFlow {\n");
    printf("    __TestGroup DcvInitFlow {\n");
    printf("        __XCoord = (40,40);\n");
    printf("        __Port[0] {\n");
    printf("            __PortPosition = 160;\n");
    printf("        }\n");
    printf("        __Port[1] {\n");
    printf("            __PortPosition = 180;\n");
    printf("        }\n");
    printf("        __InputPosition = 0;\n");
    printf("        __TestID = \"3000000\";\n");
    printf("        __Exec = __Test {\n");
    printf(buildTestBlock("DcvInitFlow"));
    printf("    }\n");
    printf("    __NameFormat = \"{Exec}_{GCounter}\";\n");
    printf("    __StartNode = DcvInitFlow;\n");
    printf("}\n");

    #=================================
    #= Generate Reset Flow
    #=================================
    printf("__SubFlow DiagResetFlow {\n");
    printf("    __Node ResetBin_57 {\n");
    printf("        __XCoord = (40,40);\n");
    printf("        __InputPosition = 0;\n");
    printf("        __TestID = \"\";\n");
    printf("        __Exec = ResetBin;\n");
    printf("    }\n");
    printf("    __NameFormat = \"{Exec}_{GCounter}\";\n");
    printf("    __StartNode = ResetBin_57;\n");
    printf("}\n");

    #=================================
    #= Generate Unload Flow
    #=================================
    printf("__SubFlow DiagUnloadFlow {\n");
    printf("    __TestGroup DcvUnloadFlow {\n");
    printf("        __XCoord = (40,40);\n");
    printf("        __Port[0] {\n");
    printf("            __PortPosition = 160;\n");
    printf("        }\n");
    printf("        __Port[1] {\n");
    printf("            __PortPosition = 180;\n");
    printf("        }\n");
    printf("        __InputPosition = 0;\n");
    printf("        __TestID = \"6000000\";\n");
    printf("        __Exec = __Test {\n");
    printf(buildTestBlock("DcvUnloadFlow"));
    printf("    }\n");
    printf("    __NameFormat = \"{Exec}_{GCounter}\";\n");
    printf("    __StartNode = DcvUnloadFlow;\n");
    printf("}\n");

    #=================================
    #= Generate PowerDown Flow
    #=================================
    printf("__SubFlow DiagPowerDown {\n");
    printf("    __TestGroup DcvPowerDown {\n");
    printf("        __XCoord = (40,40);\n");
    printf("        __Port[0] {\n");
    printf("            __PortPosition = 160;\n");
    printf("        }\n");
    printf("        __Port[1] {\n");
    printf("            __PortPosition = 180;\n");
    printf("        }\n");
    printf("        __InputPosition = 0;\n");
    printf("        __TestID = \"6000010\";\n");
    printf("        __Exec = __Test {\n");
    printf(buildTestBlock("DcvPowerDown"));
    printf("    }\n");
    printf("    __Node ResetBin_52 {\n");
    printf("        __XCoord = (96,200);\n");
    printf("        __InputPosition = 0;\n");
    printf("        __TestID = \"6000011\";\n");
    printf("        __Exec = ResetBin;\n");
    printf("    }\n");
    printf("    __NameFormat = \"{Exec}_{GCounter}\";\n");
    printf("    __StartNode = DcvPowerDown;\n");
    printf("    __PortConnections {\n");
    printf("        DcvPowerDown __Port[1] = ResetBin_52;\n");
    printf("    }\n");
    printf("}\n");

    select(STDOUT);
    
    $SUBFLOW_PRINTED = 1;
}

# if($TASK_PRINTED == 0){
    # select(UNA_FILE);
    # $TASKS =~ tr/-/_/;
    # printf($TASKS); 
    # select(STDOUT);
    
    # $TASK_PRINTED = 1;
# }

#==========================================
#= Generating static note block with fail and pass functions
#==========================================
if ($FOOTER_PRINTED == 0)
{
    select(UNA_FILE);       
    printf("__Bin Pass {\n");
    printf("    __Number = 1;\n");
    printf("    __Result = __True;\n");
    printf("    __CheckOverFlow = __True;\n");
    printf("    __Color = 7;\n");
    printf("}\n");
    
    printf("__Bin LoadPass {\n");
    printf("    __Number = 9;\n");
    printf("    __Result = __True;\n");
    printf("    __CheckOverFlow = __True;\n");
    printf("    __Color = 7;\n");
    printf("}\n");
    
    printf("__Bin Fail {\n");
    printf("    __Number = 10;\n");
    printf("    __Result = __False;\n");
    printf("    __CheckOverFlow = __True;\n");
    printf("    __Color = 2;\n");
    printf("}\n");

    printf("__Bin ResetBin {\n");
    printf("    __Number = 0;\n");
    printf("    __Result = __True;\n");
    printf("    __CheckOverFlow = __True;\n");
    printf("    __Color = 4;\n");
    printf("}\n");

    printf("__OperatorVariable CUSTOMER_FLOW {\n");
    printf("    __Comment = \"\";\n");
    printf("    __Expression = __Expression { __String = \"TRUE\"; }\n");
    printf("    __UserMode = Production;\n");
    printf("}\n");

    printf("__OperatorVariable FACTORY_FLOW {\n");
    printf("    __Comment = \"\";\n");
    printf("    __Expression = __Expression { __String = \"FALSE\"; }\n");
    printf("    __UserMode = Production;\n");
    printf("}\n");
    select(STDOUT);

    $FOOTER_PRINTED = 1;
    
}

close(UNA_FILE);

printf("Done!\n");

#==========================================
#= Pass this subroutine the name of the flow node 
#= e.g. buildTestBlock("DcvPowerDown")
#==========================================
sub buildTestBlock {
    $BLOCK = '';
    $BLOCK = $BLOCK . "            __PortExpression[0] = __Expression { __String = \".Result = TM_RESULT:TM_PASS\"; }\n";
    $BLOCK = $BLOCK . "            __PortExpression[1] = __Expression { __String = \"TRUE\"; }\n";
    $BLOCK = $BLOCK . "            __Block[0] = {\n";
    $BLOCK = $BLOCK . "                __Title = Block1;\n";
    $BLOCK = $BLOCK . "                __ContinueOnFail = __Expression { __String = \"TRUE\"; }\n";
    $BLOCK = $BLOCK . "                __TestMethod {\n";
    $BLOCK = $BLOCK . "                    __Name = DiagBridgeTM;\n";
    $BLOCK = $BLOCK . "                    TaskName = __Expression { __String = \"'$_[0]'\"; }\n";
    $BLOCK = $BLOCK . "                }\n";
    $BLOCK = $BLOCK . "            }\n";
    $BLOCK = $BLOCK . "        }\n";
    
    return $BLOCK;
}
