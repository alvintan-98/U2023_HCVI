#!/usr/bin/perl

## vl.pl is a program that will validate a pattern file for the Vx500 (and produce several
## outputs useful to the diagnostic programmer, see below).
##
## Copyright (C) Trillium A Division of LTX 2000
##               ALL RIGHTS RESERVED
##
##
## vl.pl is a perl script.  It is more convenient to use a soft link with a shorter name, 
## say ss for the command.  The following command issued in an tcsh Xterm window will create 
## the soft link:
##
##    zeus> ln -s vl.pl vl
##
## vl.pl requires a command line argument that is the name of the [path/]file that contains
## the time sets and patterns.  

## The output of the program is to the standard output and various files.  
## To save the result in a file use the redirection facility of Unix, for example:
##
##    ss DpmSS8nsB.pat >ss.out
##
## The overall strategy of program is to parse the pattern file and save the relevant 
## information in various perl arrays.  Then the pattern execution algorithm is simulated 
## (by the function drawPicture and others) to produce the outputs.


use IO::File;


local $debug  =  0;

if (0) {$Vx250 = 1;}                      ## Set Vx250 to 1 to perform algorithm for Vx250
                                          ## tester, else perform for VX_III.

local %allowed = ("NOP"  => "1234", "LOW"  => "1234", "HIGH" => "1234", "OFF"  => "1234",
                  "ON"   => "1234", "ONL"  => "1234", "ONH"  => "1234", 
                  "ES1F" => "13",   "ES1L" => "13",   "ES1H" => "13",   
                  "ES2F" => "24",   "ES2L" => "24",   "ES2H" => "24",   
                  "ES3F" => "13",   "ES3L" => "13",   "ES3H" => "13",
                  "OWV"  => "13",   "OWF"  => "13",   "OWL"  => "13",   "OWH" => "13",
                  "CW"   => "24"
                  );


## Priority of events when event time is the same

local %priority = ("NOP" => 9, "LOW"  => 3, "HIGH" => 3, "OFF"  => 1,
                   "ON"  => 4, "ONL"  => 2, "ONH"  => 2, 
                   "S1F" => 5, "S1L"  => 5, "S1H"  => 5,   
                   "S2F" => 6, "S2L"  => 6, "S2H"  => 6,   
                   "S3F" => 7, "S3L"  => 7, "S3H"  => 7,
                   "WV"  => 4, "WF"   => 4, "WL"   => 4, "WH"   => 4,
                   "CW"  => 4
                   );


@subTable = ("ES3", "ES2", "ES3", "ES2");

%deltaTAfter = ("ONH" => "3",
                "ONL" => "3",
                "OFF" => "3",
                "HIGH"=> "2",
                "LOW" => "2",
                "ON"  => "2",
                );


%minPulseWidthReq = ("OFFON"   => 1, "OFFONL"  => 1, "OFFONH" => 1,
                     "ONOFF"   => 1, "LOWHIGH" => 1, "LOWONH" => 1,
                     "HIGHLOW" => 1, "HIGHONL" => 1, 
                     "ONLOFF"  => 1, "ONLHIGH" => 1, "ONLONH" => 1,
                     "ONHOFF"  => 1, "ONHLOW"  => 1, "ONHONL" => 1
                     );


local *Ev                    = \0;        ## event descriptor field offsets
local *Tm                    = \1;
local *Resp                  = \2;
local *Clk                   = \3;
local *TG                    = \4;
local *Timeset               = \5;
local *StartOffset           = \6;

local *NoPicturePeriods      = \11;
local $DeltaDVModePicture    =  4;
local $NoSegments            =  8;
local $FirstLevelLine        =  4;
local $FirstStrobeLine       = 11;
local $PictureDepth          = 50;
local $blanks                = "                    ";


local $scaleOn               =  0;        ## Scale timeset times when true
local $newPeriod             =  0;        ## New period when scaleOn is true

local $convertCpmPatternToDpm = 0;        ## Convert 6 digit Cpm Pattern to 4 digit Dpm Patn

local $digSend               = 0;         ## Digital Send Mode when set.
local $digSendCount;                      ## Count up to $digSendRepeat value
local $digSendRepeat;                     ## Digital Send repeat count (first 4 Dpm Vectors)
local $digSendShft;                       ## Shift for getting low order timeset addr from
                                          ## dpm.

local $dvMode;                            ## Double Vector Mode when true
local $dvModeClock;                       ## Zero when left timeset in Pin Pattern, 
                                          ## One when right timeset in Pin Pattern.
local $maxTimeNo;                         ## maximum length of time set number (min = 2)
local @dvmPeriod;
local $maxDvmPeriod;

local $timeset;                           ## timeset number (note lower case s)
local @timeSet;                           ## indexed by time set number, value is expected
                                          ## value from time set.
local $pipelining;                        ## Dpm is pipelining when true (pipe is 64 deep)
local $noDpm = 0;                         ## Number of dpm patterns
local @dpmLbl;                            ## Label
local @dpm;                               ## indexed by pattern number (zero indexed)
                                          ## value is a reference to an array of patterns
                                          ## values translated to decimal
local @dpmRpt;                            ## indexed by pattern number, value is repeat 
                                          ## count
local $dpmDvmCnt;                         ## shift counter (actually only one shift is perf)
local $noCpm = 0;                         ## Number of cpm patterns
local @cpmLbl;
local @cpm;                               ## indexed by pattern number (zero indexed)
                                          ## content is a reference to an array of patterns
                                          ## translated to decimal

local @cpmRpt;                            ## indexed by pattern no, value is repeat count
local @cpmLda;                            ## indexed by pattern no, value is lda label
local @cpmJmp;                            ## indexed by pattern no, value is jmp label
local @cpmSdp;                            ## indexed by pattern no, value is true if SDP
local $maxLngLbl;

local $stop;                              ## set to true to stop drawing picture

local $lu;                                ## input file logical unit
local $olu;                               ## output file logical unit
local $elu;                               ## picture file logical unit

local $clock;                             ## Clock increments by period width, e.g. 100 ns
local $periodNo;                          ## Period number starting with 0, 1, 2, ..
local $period;

local $noChunks;                          ## number of chunks initialized
local @chunks;                            ## Chunks of lines collected during input


local @currentTGEvent;
local @currentTGTime;
local @lastTGEvent;
local @lastTGTime;
local $lastSignalEv;
local $lastSignalTime;
local @es1Time;
local @es1PeriodNo;
local @currentEs2Time;
local @lastEs2Time;
local $lastEdgeEvTime;
local $lastEdgeEvent;
local $FirstLevelChange;
local $lastLevelChange;
local $lastLevelChgTime;

local @tg1;
local @tg2;
local @tg3;
local @tg4;

local @rslt1;
local @rslt2;
local @rslt3;
local @rslt4;

local $outPos = 0;
local $correction;
local $blankLine;
local $noErrors;
local $noCorrected;


## local functions

sub getTiming($);
sub scaleTime($ $);
sub outputTimeSet;
sub getPattern($);
sub getCpmPattern($);
sub getCpmInstr($);
sub getDpmPattern($);
sub getDpmInstr($);
sub convCpmToDpmPat($);
sub getVector($);
sub doCpm($);
sub fixOdd($ \@);
sub fixEven($ \@);
sub checkEvents($ \@);
sub dspTimeSet($ \@ $);
sub oneStrobeRule(\@ $ $);
sub ES1Rule(\@ $);
sub fixCWx(\@);
sub adjacentRule(\@ $ $);
sub drawPicture();
sub drawCpmTimeset($);
sub drawColumn($);
sub changeLevel($ $ \$);
sub findEvents(\@ $ $ \$);
sub addStrobeEvent($ $ \$);
sub addTimesetAddr($);
sub addPeriod($);
sub addResult($);
sub addSetToTgs(\@);
sub pushDsc(\@ $ $ $ $ $ $ $);
sub removeFromTg(\@ $ \@);
sub addStrobeResult($ \@);
sub initWindow($);
sub checkWinLvl($ \@);
sub closeWinLvl($ \@);
sub checkRetriggerTime($ $ \@ \@ $);
sub setLastRetriggerTime();
sub checkMinimumPulseWidth($ $ \@ \@ $);
sub checkEdgeStrobeBeforeLevelChange($ \@ $ \@ $);
sub checkEdgeStrobeAndLevelChange($ \@ \@ $);
sub fixEventTime($ \@ \@ $);
sub findUpperTime(\@ $);
sub checkTGenTiming($ $);
sub dspFileName($);
sub initChunk;
sub toChunk($);
sub outputChunk($);
sub outputPicture();
sub getColumn($);
sub placeInColumn($ $);
sub processFirstCol($);
sub processLastCol($);
sub printErr;
sub printDsp;
sub getDpm($);
sub getDpmVector0($);



## main starts here

if (@ARGV == 0) {
  print "vl [-cpmDpm] [-s <new period>] <filename> ...\n";
  print "  -cpmDpm  -- Convert Dpm Patterns from 6 digits to 4 digits\n";
  print "  -digSend -- Interpret pattern by combining Cpm and Dpm according to Digital Send\n";
  print "  -s       -- scale period to new value given by <new period> in nano seconds\n";
  exit 0;
  }

while (@ARGV) {
  
  $arg = shift @ARGV;
    
  if ($arg =~ /^-s/) {
  
    $newPeriod = shift @ARGV; 
    
    $scaleOn = 1 if ($newPeriod > 0  or die "New Period: $newPeriod is <= 0");
    
    next;
    }
    
  if ($arg =~ /^-cpmDpm/) {$convertCpmPatternToDpm = 1; next;}
  
  if ($arg =~ /^-digSend/) {$digSend = 1; next;}
  
  if ($arg =~ /^-/) {printErr("Unrecognize option: %s", $arg); exit;}

  $filename = $arg;
  
  if (not $filename =~ /\.pat$/) {$filename .= ".pat";}
  
  $lu = IO::File->new("<$filename") or die "Unable to open $filename";

  $outFilename = $filename; $outFilename =~ s/\.pat$/.pat.new/;
  
  $olu = IO::File->new(">$outFilename") or die "Unable to open $outFilename";
  
  $expFilename = $filename; $expFilename =~ s/\.pat$/.exp.new/;
  
  $elu = IO::File->new(">$expFilename") or die "Unable to open $expFilename";

  dspFileName($filename); $noErrors = 0; $noCorrected = 0; $blankLine = 0; $maxLngLbl = 1;
  
  $noChunks = 0; initChunk();
  
  @timeSet = (); $noDpm = 0; @dpm = (); @dpmRpt = (); $noCpm = 0; @cpm = (); @cpmRpt = ();

  @lastTGEvent = (); @lastTGTime = (-9, -9, -9, -9, -9); @currentTGTime = @lastTGTime;
  
  $lastSignalEv = ""; $lastSignalTime = -9; $dvMode = 0; $maxTimeNo = 2;
  
  @dvmPeriod = (); $maxDvmPeriod = -1; $dpmDvmCnt = 0;
  
  while ($line = <$lu>) {
  
    $origLine = $line;
    
    chomp($line); $line =~ s/^[ \t]*(.*)$/$1/;            ## Trim leading and trailing stuff
    
    if ($line =~ /^\/\//) {toChunk($origLine); next;}     ## comment line?
  
    if (length($line) == 0) {toChunk("\n"); next;}        ## blank line?
  
    if ($line =~ /^Timing/)  {getTiming($lu);  initChunk(); next;}
    if ($line =~ /^pattern/) {getPattern($lu); initChunk(); next;}
    }

  drawPicture(); 
  
  $noLines = outputChunk(0); if ($noLines < 10) {print $olu "\n";} else {print $olu "\n\n";}
  
  $noLines = outputTimeSet();

  for ($i = 1; $i < $noChunks; $i++) 
                              {print $olu "\n\n" if ($noLines); $noLines = outputChunk($i);}
  outputPicture();  
  
  close($lu); close($olu);

  if ($noErrors)    {
    $correction = 0;
    if (not $blankLine) {printDsp "";}  printDsp "No of Errors      = $noErrors";
    if ($noCorrected)                  {printDsp "No of Corrections = $noCorrected\n";}
    }
  }

if ($outPos) {printDsp "";}

exit;  
  


## Get Time Set expected value by parsing and interpreting the timing portion of the pattern
## file.  Note: Each time set is assumed to turn the signal off as the last event in the 
## time set.  Furthermore, only a few of the event types are interpreted.
##   ll - file reference
##   results are stored in timeSet indexed by timeset number (first field in line)

sub getTiming($) {
my $ll = shift;                                           ## argument is file reference
my $ln;
my $count;
my @flds;
my $timeNo, $onAt, $onLevel, $offAt;
my $type, $expected, $v;
my $i, $j;
my $set;
my $len;
my $factor;

  $count = 0;    $count++ if $line =~/\{/;
  
  if (not $count) {
    while ($ln = <$ll>) {if ($ln =~/\{/) {$count++; last;}  $count-- if ($ln =~/\}/);}
    }

  $maxPinSelection = 0; $maxTimeWidth = 0;

  while ($ln = <$ll>) {
  
    chomp($ln); $ln =~ s/^[ \t]*(.*)$/$1/;                ## Trim leading and trailing stuff
    
    next if ($ln =~ /^\/\//);                             ## comment?
    next if (length($ln) == 0);                           ## blank line?
    last if ($ln =~ /^\}/);                               ## end of timing block?

    @set = ();
    
    @flds = split(/[ \t]+/, $ln);                         ## Get individual tokens

    $timeNo = shift @flds;
    
    $len = length($timeNo); $maxTimeNo = $len if $len > $maxTimeNo;
    
    if (@flds[0] =~ /^[0-9.]+nS$/) {
    
      $tm = shift @flds; $tm =~ s/nS//; $tm = sprintf("%5.1f", $tm); $tm =~ s/ //g;
      
      @dvmPeriod[$timeNo] = $tm; $dvMode = 1;
      
      $len = length($tm);  $maxDvmPeriod = $len if $len > $maxDvmPeriod;
      }
    
    for ($i = 0; $i < 5; $i++) {                          ## collect events
    
      $type = shift @flds; $tm = shift @flds; $tm =~ s/nS//;
      
      $tm = sprintf("%5.1f", $tm); $tm =~ s/ //g;

      if ($scaleOn) {
        
        if ($i == 0) {
          $factor = $tm / $newPeriod;
        
          if ($dvMode) {@dvmPeriod[$timeNo] = scaleTime(@dvmPeriod[$timeNo], $factor);}
          }
        
        $tm = scaleTime($tm, $factor);
        }
      
      @set[$i] = [$type, $tm];
      
      if ($i == 0) 
                {$len = length($type);  $maxPinSelection = $len if $len > $maxPinSelection;}
      
      $len = length($tm);  $maxTimeWidth = $len if ($len > $maxTimeWidth);
      }

    oneStrobeRule(@set, 1, $timeNo); oneStrobeRule(@set, 3, $timeNo);

    fixOdd( "ES1", @set); fixEven("ES2", @set); fixOdd( "ES3", @set); fixOdd( "OW",  @set);
    fixEven("CW",  @set);
    
    ES1Rule(@set, $timeNo); adjacentRule(@set, 1, $timeNo); adjacentRule(@set, 3, $timeNo);
    fixCWx(@set);
    
    checkEvents($timeNo, @set);

    if (defined(@timeSet[$timeNo])) {
      printErr("Timeset %i is multiply defined.", $timeNo);
      dspTimeSet($timeNo, @{@timeSet[$timeNo]}, stderr); dspTimeSet($timeNo, @set, stderr);
      }

    @timeSet[$timeNo] = [@set];
    
    $count++ if $ln =~/\{/;   $count-- if $ln =~/\}/;   last if $count == 0;
    }
  }


sub scaleTime($ $) {
my $tm     = shift;
my $factor = shift;

  $tm = $tm / $factor; $tm = sprintf("%5.1f", $tm); $tm =~ s/ //g; return $tm;
  }


sub outputTimeSet {
my $count = 0;

  if (@timeSet) {
  
    print $olu "Timing {\n";
    
    for ($i = 0; $i < @timeSet; $i++) {
      
      print($olu "\n") if ($i > 0 && $i % 5 == 0);
       
      if (defined(@timeSet[$i])) {dspTimeSet($i, @{@timeSet[$i]}, $olu); $count++;}
      }
      
    print $olu "}\n";    
    }
  
  return $count;  
  }  



## Fix odd and even numbered Time Set values
##  The theory here is that the Vx250 would allow ES2 in any position, while the VX_III 
##  only allows the ES2 in TG2 and TG4.  This and the following function swaps the event
##  that is not in the correct position with its correct neighbor.  This may or may not fix
##  the problem, often it does.  If a problem still exists a later test will display the
##  time set as erroneous.

sub fixOdd($ \@) {
my $ev  = shift;
my $set = shift;
my $t;

  if (@{@$set[2]}[0] =~ /^$ev/) {$t = @$set[2]; @$set[2] = @$set[1]; @$set[1] = $t;}
  if (@{@$set[4]}[0] =~ /^$ev/) {$t = @$set[4]; @$set[4] = @$set[3]; @$set[3] = $t;}
  }


sub fixEven($ \@) {
my $ev  = shift;
my $set = shift;
my $t;

  if (@{@$set[1]}[0] =~ /^$ev/) {$t = @$set[2]; @$set[2] = @$set[1]; @$set[1] = $t;}
  if (@{@$set[3]}[0] =~ /^$ev/) {$t = @$set[4]; @$set[4] = @$set[3]; @$set[3] = $t;}
  }


## If one strobe used in (TG1, TG2) or (TG3, TG4) then it must be either ES2 or ES3

sub oneStrobeRule(\@ $ $) {
my $set   = shift;
my $start = shift;
my $no    = shift;
my $end   = $start + 2;
my $i;
my $ev;
my $count = 0;
my $allow;

  for ($i = $start; $i < $end; $i++) {$count++ if (@{@$set[$i]}[0] =~ /^ES/);}
  
  if ($count == 1) {
    $allow = "ES2ES3";
    
    for ($i = $start; $i < $end; $i++) 
                {if (@{@$set[$i]}[0] =~ /^ES/) {@{@$set[$i]}[0] =~ s/^ES./$subTable[$i-1]/}}
    }
  }


## Within a period, the time between ES1 and ES2 must be >= -3 nS (Yes ES1 may be later by
## 3 nS).

sub ES1Rule(\@ $) {
my $set   = shift;
my $no    = shift;
my $tg;
my @time1 = (-1, -1);
my @time2 = (-1, -1);
my $i, $j;
    
  for ($i = 0; $i < @$set; $i++) {
    $tg = @$set[$i]; $j = $i / 2;
    
    if (@$tg[0] =~ /^ES1/) {@time1[$j] = @$tg[1];}
    if (@$tg[0] =~ /^ES2/) {@time2[$j] = @$tg[1];}
    }
  
  for ($i = 0; $i < 2; $i++) {
    
    next if (@time1[$i] < 0 || @time2[$i] < 0);
    
    if (@time2[$i] < @time1[$i] - 3) {
      printErr "Time between ES1 and ES2 is less than -3 nSecs";
      dspTimeSet($no, @$set, stderr);
      }
    }
  }


## Fix CWx where x may be V, L, H, F.
##  The VX_III has only one CW instruction, i.e. CW.

sub fixCWx(\@) {
my $set = shift;
my $i;
my $tg;

  for ($i = 0; $i < @$set; $i++) 
                             {$tg = @$set[$i];    if (@$tg[0] =~ /^CW.$/) {@$tg[0] = "CW";}}
  }


## Check Adjacent Rule:  
##   ES2 not allowed in set if ES3 is in TG1    and
##   ES2 not allowed in set if ES# is in TG3

sub adjacentRule(\@ $ $) {
my $set   = shift;
my $start = shift;
my $no    = shift;
my $i;

  if (@{@$set[$start]}[0] =~ /^ES3/) {

    for ($i = $start + 1; $i < @$set; $i++) {   
      if (@{@$set[$i]}[0] =~ /^ES2/) {
        printErr "ES2 in TG%i not allowed when ES3 in TG%i", $i, $start;
        dspTimeSet($no, @$set, stderr);
        }
      }
    }
  }


## Display error if event is not allowed in the Timing Generator it is occupying in the set.
##   $no  - timeset number
##   $set - time set data (array containing references to each timeset and the period)

sub checkEvents($ \@) {
my $no  = shift;
my $set = shift;
my $ev;
my $allow;
my $i;

  for ($i = 1; $i < @$set; $i++) {
    
    $ev = @{@$set[$i]}[0];  $allow = $allowed{$ev};
    
    if (not $allow =~ /$i/) 
      {printErr "Event, %s, not allowed in TG%i:", $ev, $i; dspTimeSet($no, @$set, stderr);}
    }
  }


## Display Time Set
##   $no  - timeset number
##   $set - time set data (array containing references to each timeset and the period)
##   $ll  - output file reference

sub dspTimeSet($ \@ $) {
my $no  = shift;
my $set = shift;
my $ll  = shift;
my $i;
my $frmt;
my $evDsc;
    
  printf($ll "%0*i  ", $maxTimeNo, $no); $evDsc = @$set[0];
  
  if ($dvMode) {printf($ll "%*snS   ", $maxDvmPeriod, @dvmPeriod[$no]);}
  
  printf($ll "%-*s %*snS   ", $maxPinSelection, @$evDsc[$Ev], $maxTimeWidth, @$evDsc[$Tm]);
  
  $frmt = "%-4s %*snS   ";
  
  for ($i = 1; $i < 5; $i++) {
    if ($i == 4) {$frmt = "%-4s %*snS\n";} 
    
    $evDsc = @$set[$i]; printf($ll $frmt, @$evDsc[0], $maxTimeWidth, @$evDsc[1]);
    }
  }

  
  
## get pattern
##   $ll - reference to file
## get appropriate pattern depending on pattern type.
  
sub getPattern($) {
my $ll = shift;                                         ## argument is file reference
my $ln, $origLine;
my $count;

  $count = 0;    $count++ if $line =~/\{/;
  
  if (not $count) {
    while ($ln = <$ll>) {if ($ln =~/\{/) {$count++; last;}  $count-- if ($ln =~/\}/);}
    }
    
  toChunk("pattern {\n");

  while ($ln = <$ll>) {

    $origLine = $ln;
       
    chomp($ln); $ln =~ s/^[ \t]*(.*)$/$1/;                ## Trim leading and trailing stuff
    
  
    if ($ln =~ /^\/\//)   {toChunk($origLine); next;}     ## comment line?
    if (length($ln) == 0) {toChunk("\n");      next;}     ## blank line?
    if ($ln =~ /^\}/)     {toChunk("  }\n");   last;}

    toChunk($origLine);

    if    ($ln =~ /^PatternType[ \t]+cpm/) {getCpmPattern($ll); initChunk(); next;}
    elsif ($ln =~ /^PatternType[ \t]+dpm/) {getDpmPattern($ll); initChunk(); next;}

    $count++ if $ln =~/\{/;   $count-- if $ln =~/\}/;   last if $count == 0;
    }  
  }


## Get Cpm Pattern - results are stored in various global objects (cpmRpt, cpm)
##  ll - file reference
##
## Index all arrays by current value of $noCpm and increment it at the end of each pattern
## collection.  Save the repeat count and the 16 wide vector
## of pattern data (converted to decimal).

sub getCpmPattern($) {  
my $ll    = shift;
my $ln;
my $count = 1;
my $label;
my $lngLbl;
my $pad;

  while ($ln = <$ll>) {
    
    $origLine = $ln;
   
    chomp($ln); $ln =~ s/^[ \t]*(.*)$/$1/;                ## Trim leading and trailing stuff
    
    if ($ln =~ /^\/\//)   {toChunk($origLine); next;}     ## comment line?
    if (length($ln) == 0) {toChunk("\n");      next;}     ## blank line?
    if ($ln =~ /^\}/)
                    {$label = sprintf("%*s}\n", $maxLngLbl + 1, ""); toChunk($label); last;}

    if ($ln =~ /\<(.*)\>/) {
      ($cpmRpt[$noCpm], $cpmLda[$noCpm], $cpmJmp[$noCpm], $cpmSdp[$noCpm]) =getCpmInstr($1);
      }

    if ($ln =~ /^[ \t]*([a-zA-Z0-9\$]+)[ \t]*\*(.*)$/) {$label = $1; $ln = "*" . $2;}
    else                                               {$label = "";}
    
    @cpmLbl[$noCpm] = $label;
    
    if ($ln =~ /\*[ \t]*(.*)[ \t]*\*/) {@cpm[$noCpm++] = getVector($1);}
    
    $lngLbl = length($label); $maxLngLbl = $lngLbl if ($lngLbl > $maxLngLbl);
    
    $pad = $maxLngLbl - $lngLbl + 1; $label = sprintf("%s%*s", $label, $pad, "");
    
    toChunk("$label$ln\n");

    $count++ if $ln =~/\{/;   $count-- if $ln =~/\}/;   last if $count == 0;
    }
  }


sub getCpmInstr($) {
my $ln = shift;
my $i;
my @flds;
my $rpt = 1;
my $lda = "";
my $jmp = "";
my $sdp = 0;
  
  @flds = split(/,[ \t]*/, $ln);
  
  foreach $instr (@flds) {
    
    $instr =~ s/^[ \t]*(.*)[ \t]*$/$1/;
    
    if    ($instr =~ /^[Rr][Pp][Tt][ \t]+([^ \t]*)[ \t]*$/)   {$rpt = $1;}
    elsif ($instr =~ /^[Ll][DdLl][Aa][ \t]+([^ \t]*)[ \t]*$/) {$lda = "\$" . $1;}
    elsif ($instr =~ /^[Jj][Mm][Pp][ \t]+([^ \t]*)[ \t]*$/)   {$jmp = $1;}
    elsif ($instr =~ /^[Ss][Dd][Pp]$/)                        {$sdp =  1;}
    }
    
  return $rpt, $lda, $jmp, $sdp;
  }
  

## Get Dpm Pattern - results are stored in various objects (dpmRpt, dpmShd, dpm)
##  ll - file reference
##
## Index all arrays by current value of $noDpm and increment it at the end of each pattern
## collection.  Save the repeat count, the SHD state (true or false), and the 16 wide vector
## of pattern data (converted to decimal).
  
sub getDpmPattern($) {  
my $ll    = shift;                                        ## argument is file reference
my $ln;
my $count = 1;
my $vect;
my $label;
my $lngLbl;
my $pad;

  while ($ln = <$ll>) {
    
    $origLine = $ln;
   
    chomp($ln); $ln =~ s/^[ \t]*(.*)$/$1/;                ## Trim leading and trailing stuff
    
    if ($ln =~ /^\/\//)   {toChunk($origLine); next;}     ## comment line?
    if (length($ln) == 0) {toChunk("\n");      next;}     ## blank line?
    if ($ln =~ /^\}/)
                    {$label = sprintf("%*s}\n", $maxLngLbl + 1, ""); toChunk($label); last;}

    if ($ln =~ /\<(.*)\>/) {$dpmRpt[$noDpm] = getDpmInstr($1);}
    
    if ($ln =~ /^[ \t]*([a-zA-Z0-9\$]+)[ \t]*\*(.*)$/) {$label = $1; $ln = "*" . $2;}
    else                                               {$label = "";}

    @dpmLbl[$noDpm] = $label;

    if ($ln =~ /\*[ \t]*(.*)[ \t]*\*/) {

      $vect = $1;
      
      if ($convertCpmPatternToDpm) {
        $vect = convCpmToDpmPat($vect); $ln =~ s/([^*]*\*[ \t]*)(.*)([ \t]*\*.*)/$1$vect$3/;
        }
      
      @dpm[$noDpm++] = getVector($vect);
      }
    
    $lngLbl = length($label); $maxLngLbl = $lngLbl if ($lngLbl > $maxLngLbl);

    $pad = $maxLngLbl - $lngLbl + 1; $label = sprintf("%s%*s", $label, $pad, "");

    toChunk("$label$ln\n");

    $count++ if $ln =~/\{/;   $count-- if $ln =~/\}/;   last if $count == 0;
    }
  }


sub getDpmInstr($) {
my $ln = shift;
my $i;
my @flds;
my $rpt = 1;
  
  @flds = split(/,[ \t]*/, $ln);
  
  foreach $instr (@flds) {
    
    $instr =~ s/^[ \t]*(.*)[ \t]*$/$1/;
    
    if    ($instr =~ /^[Rr][Pp][Tt][ \t]+(.*)/) {$rpt = $1;}
    }
    
  return $rpt;
  }


sub convCpmToDpmPat($) {
my $ln = shift;
my $flds = getVector($ln);
my $i, $nln, $v, $nv;
  
  $nln = "";
  
  for ($i = 0; $i < @$flds; $i++) {
    $v = @$flds[$i]; $nv = (($v >> 4) & 0xff00) | ($v & 0xff); $nln .= sprintf "%04x ", $nv;
    }
  
  return $nln;
  }
  

## Get Vector 
##   $ln     - the line containing only the vector values
##   returns - reference to an array containing the vector values
##
## Split the line into 16 individual tokens and translate the values into decimal numbers.
  
sub getVector($) {
my $ln = shift;
my $j;
my @flds;

  @flds = split(/[ \t]+/, $ln);
  
  for ($j = 0; $j < @flds; $j++) {@flds[$j] = hex(@flds[$j]);}
  
  return \@flds;
  }



local $cpmPc;                                             ## Cpm Program Counter
local $cpmRpt;                                            ## Current repeat count value
local $cpmRptCount;                                       ## Current maximum repeat count
local $cpmVector;                                         ## ref to current cpm vector
local $cpmLdaAddr;
local $cpmJmpAddr;
local $cpmloadDpm;


local $dpmPc;                                             ## Dpm Program Counter, i.e. 
                                                          ## position in dpm arrays
local $dpmRpt;                                            ## Current repeat count value
local $dpmRptCount;                                       ## Maximum repeat for current Dpm
                                                          ## Vector
local $dpmVector;                                         ## reference to current dpm vector

local $state;
local $newLevel = 0;
local $level;

local $winRslt;
local $winLvl;
local $winLvlSeen;
local $winTimeCmp;
local @winOpen;
local @owTime;
local @cwTime;


## Draw picture of signal and strobes (both edge and window).  In the process compute the
## response and output to response file (<main_name>.exp).  Various constraints on timing 
## are checked by this function (usually by calling subroutines to do the work).

## The drawing is divided into periods, with eleven periods output horizontally across the
## page (makes 92 columns exactly).  Each period is divided into eight segments of time.  
## The characters "+-|" are used to draw the signal.  The character ":" is used to draw the
## boundaries between periods.  The character "^" is used to indicate in which of the eight
## segments a window or edge strobe occurs.  The "^" is used below the signal trace.  Below
## the "^" the name of the strobe is abbreviated vertically.  Several strobes may appear in
## the same time segment and will be stacked vertically.  The algorithm tends to place 
## earlier strobes higher in the stack.  Strobes which occur at the same time or stacked
## high to low based on the Timing Generator in which it appears.

## Above the signal trace appears the Time Set Number and the period width (which may vary
## from period to period, although I have not seen such an example yet).  The third line
## contains the result of the strobes based on the signal at the time of the strobe.

sub drawPicture() {
my $i;

  $cpmPc = 0; $cpmRpt = 0; $cpmRptCount = 0; $dpmPc = 0; $dpmRpt = 0; $dpmRptCount = 0;

  initPicture(); @tg1 = (); @tg2 = (); @tg3 = (); @tg4 = ();
  
  @rslt1 = (); @rslt2 = (); @rslt3 = (); @rslt4 = (); 
  
  $clock = 0; $periodNo = 0; $pipelining = 0;
  
  @currentEs2Time = ([-9, 0], [-9, 0], [-9, 0], [-9, 0], [-9, 0]); 
  
  @lastEs2Time = @currentEs2Time; @es1Time = (-9, -9, -9, -9, -9); @es1PeriodNo = ();
  
  $lastEdgeEvTime = -9; 
  
  $FirstLevelChange = 1; $lastLevelChange = "OFF"; $lastLevelChgTime = -9; 
  
  @winOpen = {0, 0, 0}; @owTime = (-9, -9, -9, -9, -9); 
  
  @cwTime = (9999999, 9999999, 9999999, 999999, 999999);

  $state = 0; $level = 0; $winLvl = -9; $winLvlSeen = 0; $winRslt = 0; $stop = 0;

  while ($cpmPc < @cpm && not $stop) {                    ## @cpm

    printDsp "\ncpmPc, rpt: $cpmPc, $cpmRpt, dpmPc, rpt: $dpmPc, $dpmRpt" if ($debug);
    
    getCpm(); $timeset = @$cpmVector[0];                  ## just do one pin!

    if ($cpmLdaAddr) {
    
      for ($i = 0; $i < @dpm; $i++) 
                {if ($dpmLbl[$i] eq $cpmLdaAddr) {$dpmPc = $i; $pipelining = 64; last;}}

      if ($digSend) {
      
        $digSendRepeat = 0;
      
        for ($i = 3; $i >= 0; $i--) 
                           {$digSendRepeat = $digSendRepeat * 16 + @{@dpm[$dpmPc + $i]}[0];}
        $dpmPc += 4; $digSendShft = 0; $digSendCount = 0;
        }
      }

    if (not $dvMode) {drawCpmTimeset($timeset);}
    else             {drawCpmTimeset($timeset >> 12); drawCpmTimeset($timeset & 0xfff);}

    if ($cpmJmpAddr) {

      $cpmRptCount = -1;
      
      if ($cpmJmpAddr = '.') {$cpmPc--;}
      else  {
        for ($i = 0; $i < @cpm; $i++) {
          if ($cpmJmpAddr eq @cpmLbl[$i]) {$cpmPC = $i; last;}
          }
        }
      }
    }

  $lng = @rslt1; $lng = @rslt2 if @rlst2 > $lng; $lng = @rslt3 if @rslt3 > $lng;
  $lng = @rslt4 if @rslt4 > $lng;
  
  for ($i = 0; $i < $lng; $i++) 
      {$dvModeClock = $i & 1; addResult(@rslt1[$i] | @rslt2[$i] | @rslt3[$i] | @rslt4[$i]);}
  }


sub drawCpmTimeset($) {
local $timeset = shift;
my    $i, $col, $cpmTimeset, $dpmTimeset;

  if (!$digSend || $pipelining) {$timeset = getDpmVector0($timeset);}
  
  elsif ($timeset & 0x40) {
    
    $cpmTimeset = $timeset & 0x3e; $dpmTimeset = getDpmVector0($timeset);
    
##printDsp("timeset = 0x%03x, cpmTimeset = $cpmTimeset, dpmTimeset = $dpmTimeset", $timeset);    
    
    $timeset = (($dpmTimeset >> $digSendShft) & 1) | $cpmTimeset; 

##printDsp "timeset    = $timeset";
##printDsp "cnt, rpt, shft: $digSendCount, $digSendRepeat, $digSendShft";
    
    if (++$digSendCount >= $digSendRepeat) 
         {$digSendShft += 2;   $digSendShft = 0 if ($digSendShft > 4);   $digSendCount = 0;}
    }

  if ($debug) {printDsp "\ntimeset = $timeset";}
  
  $set = @timeSet[$timeset];
  
  if (not defined($set)) {
    printErr "Illegal time set address, 0x%x, at cpm pattern number %i", $timeset, $cpmPc;
    next;
    }
  
  if (not $dvMode)     {$period = @{@$set[0]}[1];}
  else  {
    if ($periodNo & 1) {$period = @dvmPeriod[$timeset];}
    else               {$period = @{@$set[0]}[1] - @dvmPeriod[$timeset];}
    }
  
  $lastDsp = 0; $now = 0.0; $deltaT = $period / 8.0;
  
  addTimesetAddr($timeset); addPeriod($period); 
  
  if ($debug) {printDsp "Period: %i", $periodNo;}
  
  $set = addSetToTgs(@$set);
  
  for ($i = 0; $i < $NoSegments; $i++) {
  
    $col = "";    if ($i == 0) {$col = ":::::::";}   $col .= $blanks;
    
    $begin = $i * $period / $NoSegments;    $end   = ($i + 1) * $period / $NoSegments;
    
    findEvents(@$set, $begin, $end, $col); drawColumn($col);
    }
  
  removeFromTg(@tg1, $period, @rslt1); 
  removeFromTg(@tg2, $period, @rslt2);
  removeFromTg(@tg3, $period, @rslt3); 
  removeFromTg(@tg4, $period, @rslt4); 
  
  setLastRetriggerTime(); @lastEs2Time = @currentEs2Time;
  
  $clock += $period; $periodNo++;
  }


# Add Set from memory to timing generator.
# Each entry in the timing generator is a "set" composed of the following fields and usually
# referenced by evDsc:
#   0 - event
#   1 - delta time to event from start of period
#   2 - response for period (initialized to zero)
#   3 - clock at beginning of period (needed to save response in correct period)
#   4 - timing generator which issues event
#   5 - timeset address
#   6 - offset to period in which event started

## A timing generator is a pipe containing up to 4 events that are being counted down to
## execution.  Each entry in the pipe must be for a time that is later than the entry in
## front of it.  The pushDsc monitors the pipe depth.

## The set of events that is returned is sorted by <time to event><TGx>.  This sort aids in
## further processing of the set of events that are "active".

sub addSetToTgs(\@) {
my $set     = shift;
my @newSet  = ();
my %h       = ();
my @srtSet  = ();
my $i;
my $s;
my $tm;
my $key;
my $tm;
my $offset;

  $tm = @{@$set[1]}[1]; $offset = int ($tm / $period);

  pushDsc(@tg1, @{@$set[1]}[0], $tm, 0, $clock, 1, $timeset, $offset);
  
  $tm = @{@$set[2]}[1]; $offset = int ($tm / $period);

  pushDsc(@tg2, @{@$set[2]}[0], $tm, 0, $clock, 2, $timeset, $offset);   
  
  $tm = @{@$set[3]}[1]; $offset = int ($tm / $period);

  pushDsc(@tg3, @{@$set[3]}[0], $tm, 0, $clock, 3, $timeset, $offset);   
  
  $tm = @{@$set[4]}[1]; $offset = int ($tm / $period);
  
  pushDsc(@tg4, @{@$set[4]}[0], $tm, 0, $clock, 4, $timeset, $offset);

  push @newSet, @tg1, @tg2, @tg3, @tg4;
  
  for ($i = 0; $i < @newSet; $i++) {
    
    $s = @newSet[$i]; $key = sprintf("%07.1f%i%i", @$s[1], $priority{@$s[0]}, $i); 

    $h{$key} = $s;
    }
  
  @srtSet[0] = @$set[0];
  
  foreach $tm (sort keys %h) {push @srtSet, $h{$tm};}

  if ($debug) {
    my $i; print stderr "new set: ";
    
    for ($i = 1; $i < @srtSet; $i++) {print stderr "@{@srtSet[$i]}[0] @{@srtSet[$i]}[1] ";}
    print stderr "\n";
    }
  
  return \@srtSet;
  }
  
  
sub pushDsc(\@ $ $ $ $ $ $ $) {
my $tg = shift;

  push @$tg, [@_];
  
  if (@$tg > 4) {
    printErr "TG%i pipe full for event, @_[0],  in period %i, Timeset: %i", 
                                                                    @_[4], $periodNo, @_[5];
    }
  }


## Within one cycle, one or more events may have executed with the pipe.  Since they are
## done, remove them from the timing generator.

## The retrigger time for the timing generator is again checked for many events are 
## performed with only one item in the pipe.

##  $tg          - reference to timing generator queue
##  $period      - period value
##  $rslt        - reference to an array indexed by period number containing the result for
##                 the timing generator.
##  $lastTgTime  - reference to last event time for timing generator
##  $lastTgEvent - reference to last event for timing generator
##  $x           - timing generator number

sub removeFromTg(\@ $ \@) {
my $tg          = shift;
my $period      = shift;
my $rslt        = shift;
my $i, $j;
my $set;

  for ($i = 0; $i < @$tg; $i++) {

    $set = @$tg[$i]; @$set[1] -= $period; 
    
    if (@$set[1] < 0) 
                {$j = @$set[3] / $period; @$rslt[$j] |= @$set[2]; splice @$tg, $i, 1; $i--;}
    }
  }


## Find Events to display in a specific column
##  $set   - reference to a set of all events that may be executed in the period.
##  $begin - the inclusive lower bound of the time for which the column is being prepared.
##  $end   - the exclusive upper bound of the time for which the column is being prepared.
##  $col   - reference to the initial column string.

## The idea of this function is to prepare a string for printing that contains 1/8 of a 
## period of events.  The picture is output one column at a time (i.e. rastered by columns).
## The column string is initialized by the caller to include the period boundary marker or 
## just blanks.  This function then places the signal and strobe markings in the column.

## Since the strobes also have specific timing constraints, there are specific checks 
## included herein.

sub findEvents(\@ $ $ \$) {
my $set     = shift;
my $begin   = shift;
my $end     = shift;
my $col     = shift;
my $evx, $ev, $tm, $oldLvl;
my $evDsc;
my $x = 0;                          ## When false, no event has occurred in column.
my $strobe;
my $tgn;
my $newTm, $deltaTm;

  for ($evx = 1; $evx < @$set; $evx++) {

    $evDsc = @$set[$evx]; $ev = @$evDsc[0];   $tm = @$evDsc[1];

    if ($tm > 4 * $period) {
      printErr "Event, %s, delay, %i, is too long (max delay is %.1f) in period %i, " . 
                "TG%i, Timeset: %i", $ev, $tm, 4*$period, $periodNo, @$evDsc[4], @$evDsc[5];
      }
      
    next if ($tm < $begin || $end <= $tm);
    
    if ($debug) {printDsp "proc:  $ev, $tm";}

    if    ($ev =~ /^NOP/) {next;}

    checkRetriggerTime($ev, $tm, @$evDsc, @$set, $evx); 
    
    $tm = @$evDsc[1]; next if ($tm < $begin || $end <= $tm);
    
    if ($ev =~ /^ONL/) {
      $newLevel = -1; $state = 1; 
      
      $oldLvl = $level; $level = $newLevel; changeLevel($oldLvl, $level, $$col); $x = 1; 
      
      checkWinLvl($tm, @$evDsc); 
      
      checkEdgeStrobeBeforeLevelChange($tm, @$evDsc, $oldLvl, @$set, $evx);
      
      checkMinimumPulseWidth($ev, $tm, @$evDsc, @$set, $evx);
      }
      
    elsif ($ev =~ /^ONH/) {
      $newLevel = 1; $state = 1; 
      
      $oldLvl = $level; $level =  $newLevel; changeLevel($oldLvl, $level, $$col); $x = 1;  
      
      checkWinLvl($tm, @$evDsc); 
      
      checkEdgeStrobeBeforeLevelChange($tm, @$evDsc, $oldLvl, @$set, $evx);
      
      checkMinimumPulseWidth($ev, $tm, @$evDsc, @$set, $evx);
      }
            
    elsif ($ev =~ /^ON$/) {
      
      $state = 1; $oldLvl = $level; $level = $newLevel; 
      
      changeLevel($oldLvl, $level, $$col); $x = 1; checkWinLvl($tm, @$evDsc);
      
      checkEdgeStrobeBeforeLevelChange($tm, @$evDsc, $oldLvl, @$set, $evx);
      
      checkMinimumPulseWidth($ev, $tm, @$evDsc, @$set, $evx);
      }
    
    elsif ($ev =~ /^LOW/) {
      
      $newLevel = -1; next if (not $state); 
      
      $oldLvl = $level; $level = $newLevel; changeLevel( $oldLvl, $level, $$col); $x = 1;  
      
      checkWinLvl($tm, @$evDsc); 
      
      checkEdgeStrobeBeforeLevelChange($tm, @$evDsc, $oldLvl, @$set, $evx);
      
      checkMinimumPulseWidth($ev, $tm, @$evDsc, @$set, $evx);
      }
      
    elsif ($ev =~ /^HIGH/) {
    
      $newLevel = 1; next if (not $state); 
      
      $oldLvl = $level; $level = 1; changeLevel( $oldLvl, $level, $$col); $x = 1;
       
      checkWinLvl($tm, @$evDsc); 
      
      checkEdgeStrobeBeforeLevelChange($tm, @$evDsc, $oldLvl, @$set, $evx);
      
      checkMinimumPulseWidth($ev, $tm, @$evDsc, @$set, $evx);
      }
      
    elsif ($ev =~ /^OFF/) {
      
      $state = 0; $oldLvl = $level; $level =  0; changeLevel($oldLvl, $level, $$col); 
      
      $x = 1;  checkWinLvl($tm, @$evDsc); 
      
      checkEdgeStrobeBeforeLevelChange($tm, @$evDsc, $oldLvl, @$set, $evx);
      
      checkMinimumPulseWidth($ev, $tm, @$evDsc, @$set, $evx);
      }
      
    elsif ($ev =~ /^E(S..)$/) {
      addStrobeEvent("^" . $1, @$evDsc[6], $$col); addStrobeResult($1, @$evDsc);
      
      if ($ev =~/^ES1/) {

        $tgn = @$evDsc[4];
         
        ## rule:  time(ES1, p+1) + 3 ns shall be >= time(ES2, p), where p = period
        
        if (@$evDsc[3] - $period == @{@lastEs2Time[$tgn]}[1] && 
                                              $tm + $clock + 3 < @{@lastEs2Time[$tgn]}[0]) {

          printErr "ES2/1 Timing error (need -3 ns) for %s in period %i, TG%i, Timeset: %i", 
                                                           $ev, $periodNo, $tgn, @$evDsc[5];
          
          $newTm = @{@lastEs2Time[$tgn]}[0] - 3 - $clock; $deltaTm = $newTm - $tm;
          
          if (fixEventTime($deltaTm, @$evDsc, @$set, $evx)) {$tm = $newTm;}
          }
          
        ## rule:  time(ES1, p) + 3 ns shall be >= time(ES2, p), where p = period
        
        if (@$evDsc[3] == @{@lastEs2Time[$tgn]}[1] && 
                                              $tm + $clock + 3 < @{@lastEs2Time[$tgn]}[0]) {
          
          printErr "ES2/1 Timing error (need -3 ns) for %s in period %i, TG%i, Timeset: %i", 
                                                           $ev, $periodNo, $tgn, @$evDsc[5];
          
          $newTm = @{@lastEs2Time[$tgn]}[0] - 3 - $clock;  $deltaTm = $newTm - $tm;
          
          if (fixEventTime($deltaTm, @$evDsc, @$set, $evx)) {$tm = $newTm;}
          }
          
        
        @es1Time[$tgn] = $tm + $clock; @es1PeriodNo[$tgn] = $periodNo; 
        };
      
      if ($ev =~/^ES2/) {

        $tgn = @$evDsc[4] - 1; 
         
        ## rule:  time(ES2, p) + 3 ns shall be >= time(ES1, p), where p = period

        if (@es1PeriodNo[$tgn] + 1 >= $periodNo && $tm + $clock + 3 < @es1Time[$tgn]) {
        
          printErr "ES1/2 Timing error (need 3 ns) for %s in period %i, TG%i, Timeset: %i", 
                                                       $ev, $periodNo, $tgn + 1, @$evDsc[5];
          
          $newTm = @es1Time[$tgn] - 3 - $clock;  $deltaTm = $newTm - $tm;
          
          if (fixEventTime($dletaTm, @$evDsc, @$set, $evx)) {$tm = $newTm;}
          }
          
        @currentEs2Time[$tgn] = [$tm + $clock, @$evDsc[3]];
        }

      checkEdgeStrobeAndLevelChange($tm, @$evDsc, @$set, $evx);
      }
    
    elsif ($ev =~ /^O(W.)$/) {
      addStrobeEvent("^" . $1, @$evDsc[6], $$col); initWindow($1); 
      
      checkWinLvl($tm, @$evDsc); $tgn = @$evDsc[4];      
      
      if (@winOpen[$tgn]) {
        printErr "OW when window already open in period %i, TG%i, Timeset: %i",
                                                                $periodNo, $tgn, @$evDsc[5];
        }
      @winOpen[$tgn] = 1; @owTime[$tgn] = $tm + $clock;
      }
    
    elsif ($ev =~ /^CW/) {
      addStrobeEvent("^CW", @$evDsc[6], $$col); closeWinLvl($tm + $clock, @$evDsc);
      
      @$evDsc[2] = $winRslt; $tgn = @$evDsc[4] - 1;

      $winRslt = 0; $winLvl = -9; @cwTime[$tgn] = $tm + $clock;
      
      if (not @winOpen[$tgn]) {
        printErr "CW when window not already open in period %i, TG%i, Timeset: %i",
                                                            $periodNo, $tgn + 1, @$evDsc[5];
        }
      
      elsif (@owTime[$tgn] + 2 > @cwTime[$tgn]) {
        printErr "OW/CW Timing error in period %i, TG%i, Timeset: %i",
                                                            $periodNo, $tgn + 1, @$evDsc[5];
        }
      @winOpen[$tgn] = 0;  
      }
    }

  if (not $x) {changeLevel($level, $level, $$col);}
  }


## Change Level in Column
##  $oldLvl - old level
##  $level  - new level
##  $col    - reference to column string

## Continues with the current level by placing a "-" in the column string if the levels are
## the same.  Otherwise, draws a line with plus signs at the ends and vertical bar in 
## between.

sub changeLevel($ $ \$) {
my $oldLvl = shift;
my $level  = shift;
my $col    = shift;
my $start  = translateLevel($oldLvl);
my $end    = translateLevel($level);
my $i, $t;

  if ($start == $end) {substr($$col, $start, 1) = "-"; return;}
  
  if ($start > $end) {$t = $start; $start = $end; $end = $t;}
    
  substr($$col, $start, 1) = "+"; substr($$col, $end, 1) = "+";
  
  for ($i = $start + 1; $i < $end; $i++) {substr($$col, $i, 1) = "|";}
  }


## Add a strobe event to the column
##  $event - String containing the event (e.g. S2F)
##  $col   - reference to column

## Finds a blank in the column at one of the places given by index of 7, 8, 9, ...  Places
## the strobe event description at the position found.  This assures that all strobes are
## displayed.

sub addStrobeEvent($ $ \$) {
my $event  = shift;
my $offset = shift;
my $col    = shift;
my $pos;

  for ($pos = 7; $pos < $PictureDepth; $pos++) {last if (substr($$col, $pos, 1) eq " ");}

  $event .= $offset if ($offset);

  substr($$col, $pos, length($event)) = $event;
  }


## Translate level from (1, 0, -1) to a column value of (0, 3, 6)

sub translateLevel($) {
my $lvl = shift;

  if    ($lvl == -1) {return 6;}
  elsif ($lvl ==  0) {return 3;}
  else               {return 0;}
  }


## Add strobe result to event data
##  $ev    - event
##  $evDsc - reference to event data

## The $ev value is something like "S2L" with a meaning of (edge) strobe 2 low level.  
## Determine the strobe expected value and compare it with the actual level and store result
## in event data.

sub addStrobeResult($ \@) {
my $ev    = shift;
my $evDsc = shift;
my $evNo;
my $evLvl;

  $evNo = substr($ev, 1, 1); $evLvl = substr($ev, 2, 1);
  
  if    ($evLvl eq "L") {$evLvl = -1;}
  elsif ($evLvl eq "F") {$evLvl =  0;}
  elsif ($evLvl eq "H") {$evLvl =  1;}
  
  if ($evLvl != $level) {$evNo = 1 if ($evNo == 3);  @$evDsc[2] |= $evNo;}
  }


## Initialize Window Strobe
##  $ev - Open window command, e.g. "OWL"

## Determines which Open Window command it is and saves the expected level and the reward
## if it is seen before the end of the window.

sub initWindow($) {
my $ev = shift;
my $evLvl;

  $winRslt = 0; $winLvl = substr($ev, 1, 1);
  
  if    ($winLvl eq "L") {$winLvl = -1; $winTimeCmp = 99999; $winLvlSeen = 0; $winRslt = 1;}
  elsif ($winLvl eq "F") {$winLvl =  0; $winTimeCmp = 99999; $winLvlSeen = 0; $winRslt = 3;}
  elsif ($winLvl eq "H") {$winLvl =  1; $winTimeCmp = 99999; $winLvlSeen = 0; $winRslt = 2;}
  elsif ($winLvl eq "V") {$winLvl =  2; $winTimeCmp = 99999; $winLvlSeen = 0; $winRslt = 3;}
  }


## Check current level against window level, set result if the window level is seen.

sub checkWinLvl($ \@) {
my $clkTm = shift;
my $evDsc = shift;

  $clkTm += $clock;

  if ($winLvl == -9) {$winLvlSeen = 0; return;}

  if (($winLvl == 2 && $level != 0) || $winLvl == $level) {
    
    if (not $winLvlSeen) {$winTimeCmp = $clkTm; $winLvlSeen = 1;}
    
    return;
    }
  
  closeWinLvl($clkTm, @$evDsc);
  }



## Check current level against window level, set result if the window level is seen.

sub closeWinLvl($ \@) {
my $clkTm = shift;
my $evDsc = shift;

  if ($winLvl != -9) {
    
    if ($winLvlSeen) {

      if ($clkTm - $winTimeCmp >= 1) {$winRslt = 0;}
      else {
        printErr "Window and signal intersection is %.1f (must be >= 1.0 ns) in period " .
                             "%i, Timeset: %i", $clkTm - $winTimeCmp, $periodNo, @$evDsc[5];
        }
      $winLvl = -9;
      }
    }
  $winLvlSeen = 0;
  }



sub checkRetriggerTime($ $ \@ \@ $) {
my $ev            = shift;
my $tm            = shift;
my $evDsc         = shift;
my $set           = shift;
my $i             = shift;
my $tgn           = @$evDsc[4];
my $clockTm       = $tm + $clock;
my $retriggerTime = 5;
my $newTm;

  $retriggerTime = 3 if ($ev eq @lastTGEvent[$tgn]);

  if (@lastTGTime[$tgn] + $retriggerTime > $clockTm) {

    printErr "TG%i retrigger time error (needs %i ns) in period %i, Timeset: %i", 
                                                $tgn, $retriggerTime, $periodNo, @$evDsc[5];
    
    $newTm = @lastTGTime[$tgn] + $retriggerTime - $clock; $deltaTm = $newTm - $tm;
    
    if (fixEventTime($deltaTm, @$evDsc, @$set, $i)) {$clockTm = $newTm + $clock;}
    }
  
  @currentTGEvent[$tgn] = $ev; @currentTGTime[$tgn] = $clockTm;  
  
  if (@$evDsc[5] != $timeset) {@lastTGEvent[$tgn] = $ev; @lastTGTime[$tgn] = $clockTm;}
  }
  
  
sub setLastRetriggerTime() {@lastTGEvent = @currentTGEvent; @lastTGTime = @currentTGTime;}
  


sub checkMinimumPulseWidth($ $ \@ \@ $) {
my $ev            = shift;
my $tm            = shift;
my $evDsc         = shift;
my $set           = shift;
my $i             = shift;
my $clockTm       = $tm + $clock;
my $newTm;

  return if (not $minPulseWidthReq{$ev . $lastSignalEv});
  
  if ($lastSignalTime + 2 > $clockTm) {
    printErr "Signal pulse created by %s and %s width less than 2 ns " .
             "in period %i, TG%i, Timeset: %i", 
             $lastSignalEv, $ev, $periodNo, @$evDsc[4], @$evDsc[5];
     
    $newTm = $lastSignalTime + 2 - $clock; $deltaTm = $newTm - $tm;
    
    if (fixEventTime($deltaTm, @$evDsc, @$set, $i)) {$clockTm = $newTm + $clock;}
    }
    
  $lastSignalEv = $ev; $lastSignalTime = $clockTm;
  }



## Check Edge Strobe Before Level Change
##  $ev     - Event
##  $oldLvl - previous level
##  $tm     - time within period of level change

## Compare this change with the last edge strobe time to determine if enough time has 
## elapsed since edge strobe.

sub checkEdgeStrobeBeforeLevelChange($ \@ $ \@ $) {
my $tm      = shift;
my $evDsc   = shift;
my $oldLvl  = shift;
my $set     = shift;
my $i       = shift;
my $deltaTm;

  return if ($oldLvl == $level && not $FirstLevelChange);

  $lastLevelChgTime = $tm + $clock; $lastLevelChange = @$evDsc[0]; $FirstLevelChange = 0;
  
  if ($lastEdgeEvTime + 1 > $lastLevelChgTime) {
    printErr "Level change, %s, too close (needs 1 ns) to Edge Event, %s, " .
             "in period %i, Timeset: %i", 
             $lastLevelChange, $lastEdgeEvent, $periodNo, @$evDsc[5];
    
    $deltaTm = $lastEdgeEvTime + 1 - $lastLevelChgTime; 
    
    if (fixEventTime($deltaTm, @$evDsc, @$set, $i)) 
                                              {$lastLevelChgTime = $deltaTm + $tm + $clock;}
    }
  }


## Check Edge Strobe time after a level change
##  $tm    - time within period of strobe
##  $evDsc - reference to event data

## The amount of time between the level change and strobe is dependent on the level change
## event.  The hash table, $deltaTAfter, contains the delta time for each level change.  The
## lookup provides the one we need for the call.

sub checkEdgeStrobeAndLevelChange($ \@ \@ $) {
my $tm      = shift;
my $evDsc   = shift;
my $set     = shift;
my $i       = shift;
my $delta   = $deltaTAfter{$lastLevelChange};
my $deltaTm;

  $lastEdgeEvTime = $tm + $clock; $lastEdgeEvent = @$evDsc[0];

  if ($lastLevelChgTime + $delta > $lastEdgeEvTime) {
  
    printErr "Edge Event, %s, too close (needs %i ns) to level change, %s, " .
             "in period %i, Timeset: %i", 
             $lastEdgeEvent, $delta, $lastLevelChange, $periodNo, @$evDsc[5];

    $deltaTm = $lastLevelChgTime + $delta - $lastEdgeEvTime;

    if (fixEventTime($deltaTm, @$evDsc, @$set, $i)) 
                                                {$lastEdgeEvTime = $deltaTm + $tm + $clock;}
    }
  }


sub fixEventTime($ \@ \@ $) {
my $deltaTm = shift;
my $evDsc   = shift;
my $set     = shift;
my $i       = shift;
my $tmset;
my $tgn;
my $st, $dsc;
my $newTm;
my $upperBnd, $k;
my $len;

  ($upperBnd, $k) = findUpperTime(@$set, $i + 1); $tmset = @$evDsc[5]; $tgn = @$evDsc[4];
  
  $st = @timeSet[$tmset]; $dsc = @$st[$tgn]; $newTm = @$dsc[1] + $deltaTm;

  if ($newTm < $upperBnd || ($k == @$set && $newTm == $upperBnd)) {

    $newTm = sprintf("%5.1f", $newTm); $newTm =~ s/ //g;

    $len = length($newTm);  $maxTimeWidth = $len if ($len > $maxTimeWidth);
    
    @$dsc[1] = $newTm; @$evDsc[1] = $newTm;
    
    printDsp "Corrected event, %s, time to %s in period %i, TG%i, Timeset: %i", 
                                        @$dsc[0], $newTm, $periodNo, @$evDsc[4], @$evDsc[5];
    $noCorrected++; $correction = 1; return 1;
    }

  if ($k > $i && $k < @$set && fixEventTime($newTm + 0.1, @{@$set[$k]}, @$set, $k)) 
                                 {if (fixEventTime($newTm, @$evDsc, @$set, $i)) {return 1;}}
  return 0;
  }


sub findUpperTime(\@ $) {
my $set   = shift;
my $start = shift;
my $i;
my $evDsc;

  for ($i = $start; $i < @$set; $i++) 
                         {$evDsc = @$set[$i]; if (@$evDsc[0] ne "NOP") {return @$evDsc[1], $i;}}
  return $period, $i;
  }


## print file name (and coordinate it with the printing of errors)

sub dspFileName($) {
my $filename = shift;
my $lng;

  $lng = length($filename);  
  
  if ($outPos + $lng >= 92) {print stderr "\n"; $outPos = 0;}

  print stderr "$filename "; $outPos += $lng;
  }


## print formatted error adding a carriage return to format string
##   Resets output position so that file names will use all of the line should it be needed.
##   Outputs a carriage return for the first error so that it won't be appended to line
##   containing the file names.
                                                               
sub printErr {
my $frmt = shift;

  $blankLine = $frmt =~ /\n$/;

  if ($correction || $outPos) {print stderr "\n"; $outPos = 0; $correction = 0;}

  printf stderr $frmt . "\n", @_; $noErrors++;
  }
  
  
sub printDsp {
my $frmt = shift;

  $blankLine = $frmt =~ /\n$/;

  if ($outPos) {print stderr "\n"; $outPos = 0;}

  printf stderr $frmt . "\n", @_;
  }
  


## The following functions create a picture of the signals, strobes and some data.  The
## picture is composed of 15 to fifty lines, each line representing a horizontal line in the
## final picture.

local @picture;                                           ## array of n lines


## Initialize the picture to be blank

sub initPicture {
my $i;
  
  for ($i = 0; $i < $PictureDepth; $i++) {@picture[$i] = "";}
  }


## Add number of timeset being executed in period to picture in line 0.  Center the value
## in the period.

sub addTimesetAddr($) {
my $timeset = shift;
my $a, $b;
my $lng;

  $a = sprintf("%i", $timeset); $lng = length($a);
  
  $b = substr($blanks, 0, (7 - $lng)/2 + 1) . $a . $blanks; @picture[0] .= substr($b, 0, 8);
  }
  
  
## Add period length of period being executed to picture in line 1.  Center the value in the 
## period.

sub addPeriod($) {
my $period = shift;
my $a, $b;
my $lng;

  $a = sprintf("%ins", $period); $lng = length($a);
  
  $b = substr($blanks, 0, (7 - $lng)/2 + 1) . $a . $blanks; @picture[1] .= substr($b, 0, 8);
  }
  
  
## Add strobe result of period being executed to picture in line 2.  Center the value in the 
## period.

sub addResult($) {
my $rslt= shift;
my $a, $b;
my $lng;
                                                             
  $rslt = 1 if ($dvMode && $rslt);

  $a = sprintf("%i", $rslt); $lng = length($a); 

  if    (not $dvMode)  {print  $elu "$a";}
  elsif ($dvModeClock) {printf $elu "%i", ($a << 1) | $leftRslt;}
  else                 {$leftRslt = $a;}
  
  $b = substr($blanks, 0, (7 - $lng)/2 + 1) . $a . $blanks; @picture[2] .= substr($b, 0, 8);
  }
  

## Draw column in picture.

sub drawColumn($) {
my $col = shift;
my $i;
my $ch;

  for ($i = 0; $i < $PictureDepth - $FirstLevelLine; $i++) 
                         {$ch = substr($col, $i, 1); @picture[$i + $FirstLevelLine] .= $ch;}
  }


local $curChunk;                            ## Reference to current array of lines
local $nextLine;


sub initChunk {
my @chk = ();

  $curChunk = \@chk; @chunks[$noChunks] = $curChunk; $noChunks++;
  }


## Add line to current Chunk

sub toChunk($) {
my $line = shift;
  
  chomp($line); @$curChunk[$nextLine++] = $line;
  }
  
  
sub outputChunk($) {
my $i     = shift;
my $chnk  = @chunks[$i];
my $j;
my $begin;
my $n     = @$chnk;
my $count = 0;

  return 0 if ($i >= $noChunks || ! $n);

  for ($begin = 0; $begin < $n; $begin++) {last if (@$chnk[$begin] =~ /[^ \t]/);}

  return 0 if (@$chnk[$begin] =~ /^\/\/TS. /);

  for ($n -= 1; $n >= $begin; $n--) {last if (@$chnk[$n] =~ /[^ \t]/);}     $n++;

  for ($j = $begin; $j < $n; $j++) {print $olu "@$chnk[$j]\n"; $count++;}
  
  return $count;  
  }
  


## Output picture, n (11 or 15) periods at a time (11 periods fit in 92 columns, perfect for 
## printing portrait).
## First determine the depth of the picture in the segment being printed, then print just
## the number of lines in the @picture array that are necessary to show all the data.

sub outputPicture() {
my $i, $j, $k;
my $line;
my $lng = length(@picture[$FirstLevelLine + 3]);
my $MaxChars = $NoPicturePeriods * 8;
my $end;
my $noLines;
my $firstCol, $lastCol;

  if ($dvMode) {$MaxChars = ($NoPicturePeriods + $DeltaDVModePicture) * 8;}
  
  $firstCol = getColumn(0);

  for ($i = 0; $i < $lng; $i += $MaxChars) {

    placeInColumn(processFirstCol($firstCol), $i);

    $lastCol = getColumn($i + $MaxChars); 
    
    placeInColumn(processLastCol($lastCol), $i + $MaxChars);
    
    $firstCol = $lastCol;
    
    print $olu "\n\n" if ($noLines);
    
    for ($j = $PictureDepth - 1; $j >= 0; $j--) {
      
      $line = substr(@picture[$j], $i, $MaxChars + 1); 
      
      if ($line =~ /[^ \t]/) {$end = $j; last;}
      }

    $noLines = 0;
      
    for ($j = 0; $j <= $end; $j++) {
    
      $line = substr(@picture[$j], $i, $MaxChars + 1); 
      
      if ($j == 0) {substr($line, 0, 2) = "S#"; printf $olu "//T%s\n", $line; next;}
      
      printf $olu "// %s\n", $line; $noLines++;
      }
    }
  }
  
  
sub getColumn($) {
my $colNo = shift;
my $col   = "";
my $i;

  for ($i = 0; $i < $PictureDepth - $FirstLevelLine; $i++) 
                                {$col .= substr(@picture[$i + $FirstLevelLine], $colNo, 1);}
  return $col;
  }
  
  
sub placeInColumn($ $) {
my $col   = shift;
my $colNo = shift;
my $lng   = length($col);
my $i;

  for ($i = 0; $i < $lng; $i++) {
    
    if (length(@picture[$i + $FirstLevelLine]) >= $colNo) 
                  {substr($picture[$i + $FirstLevelLine], $colNo, 1) = substr($col, $i, 1);}
    }
  }


## Process first column on drawing.  This column is a repeat of the last column in the
## preceding signal drawing.  If the Event does not contain an offset number, then display 
## it on the first column.

sub processFirstCol($) {
my $col = shift;
my $lng = length($col);
my $i, $j;
my $ch, $lch;

  for ($i = 7; $i < $lng; $i++) {

    $ch = substr($col, $i, 1);
    
    if ($ch eq "^") {
      
      for ($j = $i + 1; $j < $lng; $j++) {
        
        $lch = $ch; $ch = substr($col, $j, 1);
                
        if ($ch eq " " || $ch eq "^") {
          
          substr($col, $i, $j-$i) = "" if ($lch =~ /^[1-3]/);
          
          $i = $j - 1; last;
          }
        }
      }
    }

  return $col;
  }


## Process last column on drawing.  This column is repeated at the beginning of the next
## signal drawing.  If the Event does contain an offset number, then display it on the last 
## column.

sub processLastCol($) {
my $col = shift;
my $lng = length($col);
my $i, $j;
my $ch, $lch;

  for ($i = 7; $i < $lng; $i++) {

    $ch = substr($col, $i, 1);
    
    if ($ch eq "^") {
      
      for ($j = $i + 1; $j < $lng; $j++) {
        
        $lch = $ch; $ch = substr($col, $j, 1);
                
        if ($ch eq " " || $ch eq "^") {
          
          substr($col, $i, $j-$i) = "" if (not ($lch =~ /^[1-3]/));
          
          $i = $j - 1; last;
          }
        }
      }
    }

  return $col;
  }


sub getDpmVector0($) {
my $timeset = shift;
my $timesetAddr; 
my $v;

  if ($timeset & 0x0040) {
  
    $timesetAddr = $timeset & 0x3f;
  
    if (not $dvMode) {
      getDpm($timeset); return @$dpmVector[0] if defined(@$dpmVector); return $timesetAddr;
      }
  
    if ($dpmDvmCnt) {
      $dpmDvmCnt = 0; 
      
      return @$dpmVector[0] & 0xff if defined(@$dpmVector); return $timesetAddr;
      }
  
    getDpm($timeset); $dpmDvmCnt++; 
    
    return @$dpmVector[0] >> 8 if defined(@$dpmVector); return $timesetAddr;
    }

  $pipelining-- if ($pipelining > 0); return $timeset;
  }
  

## Get Next Dpm vector
##
## When the repeat count is exhausted, the various objects are initialized from the next
## Dpm vector as determined by the dpm program counter (i.e. dpmPc).

sub getDpm($) {
my $timeset = shift;
my $i;

  if ($dpmRpt >= $dpmRptCount) {
  
    if (0 <= $dpmPc && $dpmPc < @dpm) 
                   {$dpmVector = @dpm[$dpmPc]; $dpmRptCount = @dpmRpt[$dpmPc]; $dpmRpt = 0;}

    $dpmPc++ if (!$digSend || ($timeset & 0x80));     $stop++ if ($dpmPc >= @dpm);
    }

  $dpmRpt++;
  }
  
  

## Get Next Cpm vector
##
## When the repeat count is exhausted, the various objects are initialized from the next
## Dpm vector as determined by the dpm program counter (i.e. dpmPc).

sub getCpm {
my $i;

  if ($cpmRpt >= $cpmRptCount) {
  
    $cpmVector  = @cpm[$cpmPc];    $cpmRptCount = @cpmRpt[$cpmPc]; $cpmRpt = 0;
    $cpmLdaAddr = @cpmLda[$cpmPc]; $cpmJmpAddr  = $cpmJmp[$cpmPc]; 
    $cpmloadDpm = $cpmSDP[$cpmPc]; $cpmPc++;
    }

  $cpmRpt++;    
  }
