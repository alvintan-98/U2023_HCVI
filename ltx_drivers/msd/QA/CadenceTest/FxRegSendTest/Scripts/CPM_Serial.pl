# write module for testing serial register send from CPM 
# and appropriate pattern files

$BASE_NAME = "CPM_Serial";
$EVA_NAME = "FxRegSendTest.eva";
$PIN_COUNT = 16;
$modName = "$BASE_NAME.mod";
$CLEAR_ALL_ROUTINE_NAME = "RegSendClearAll";

open (CAD, ">$modName")
	or die "Can not open output file $modName";
	
# Data structure for test
# 1. Test method {"AscRamp" | "DescRamp" | "Rnd" | "Clear"}
# 2. Number of bits
# 3. Bit orientation {"msb" | "lsb"}
# 4. Number of words used
# 5. Test pin 0..15
# 6. Keep waveforms and patterns 
# 7. Reset waveforms and patterns

$FIELDS_PER_TEST = 6;
$TEST_METHOD_FIELD = 0;
$WORD_LENGTH_FIELD = 1;
$MODE_FIELD = 2;
$NUM_WORDS_FIELD = 3;
$TEST_PIN_FIELD = 4;
$KEEP_DATA_FIELD = 5;
$SKIP_RESET_FIELD = 6;

@testList = ();
#@testList = (
#	"AscRamp", 16, "lsb", 10, 0
#	"AscRamp", 2, "lsb", 32, 0,
#	"AscRamp", 2, "msb", 32, 0,
#	"DescRamp", 2, "lsb", 32, 0,
#	"DescRamp", 2, "msb", 32, 0
#	"AscRamp", 16, "msb", 10, 0,
#	"DescRamp", 16, "msb", 10, 0,
#	"Rnd", 16, "msb", 10, 0
#	);

@rndSendData = ();
%patternSrcList = ();
%testRoutineList = ();
@testExecutionList = ();

&AddBitLengthTests();

#@testList = (
#	"AscRamp", 2, "lsb", 32, 0,
#	"AscRamp", 2, "msb", 32, 0,
#	"DescRamp", 2, "lsb", 32, 0,
#	"DescRamp", 2, "msb", 32, 0);

#print "\n\n@testList\n";


&AddWaveLengthTests();
&AddPinTests();
#push @testList, ["Clear"];

#print "DEBUG:-----\n";
#print "@testList\n";

&PrintModuleHeader();
&GenerateRndSendData();

my $numTests = &NumberOfTests();
my @testData = ();
for (my $testIndex = 0; $testIndex < $numTests; $testIndex++) {
	&AddTestToExecution($testIndex);
	
	@testData = &GenerateTestData($testIndex);
#		print "DEBUG: @testData\n";
	&PrintPattern($testIndex, \@testData);
}

# Data structure for multiple waveform tests
# {"TestMethod" => "MultiWave",
#  "NumPatterns" => 3,
#  "Tests" => ({ 
#               "TestMethod" => "AscRamp",
#               "NumWords" => 123,
#               "WordLengh" => 17,
#               "Pin" => 0,
#               "Mode" => "Msb"
#              }, {
#               "TestMethod" => "DescRamp",
#               "NumWords" => 8,
#               "WordLengh" => 4,
#               "Pin" => 15,
#               "Mode" => "Lsb"
#              }, {
#               "TestMethod" => "Rnd",
#               "NumWords" => 13,
#               "WordLengh" => 67,
#               "Pin" => 7,
#               "Mode" => "Msb"
#              }
#             )
# }

&PrintMainRoutine(@testExecutionList);

&PrintMakeFile();

close CAD;

#### End of main Routine

sub NumberOfTests {
   scalar(@testList);
}

sub GetTestRecord {
	my ($testIndex )= @_;
	my %testRecord = %{ $testList[$testIndex]};
#        print "DEBUG: GetTestRecord: testIndex = $testIndex, testRecord = @testRecord\n";
#	foreach (0..$FIELDS_PER_TEST-1) {
#		push @testRecord, $testList[$testIndex * $FIELDS_PER_TEST + $_];
#	}
	return %testRecord;
}

sub GetTestName {
	my %TR = @_;
	my  $testName = "CPM_" . $TR{"TestMethod"} . $TR{"WordLength"} . "Bit" . $TR{"Mode"};
	
	return $testName;
}

sub GetPatternName {
	my %TR = @_;
	my  $patName = &GetTestName(%TR);
	$patName .= $TR{"NumWords"} . "Words_P" . $TR{"Pin"};
	
	return $patName;
}

sub GenerateRndSendData {
	print CAD "procedure FillRandomData\n";
	print CAD "body\n";
	for (my $wordIndex = 1; $wordIndex <= 1024 * 4; $wordIndex++) {
			$value = int(rand(0x10000));
			push (@rndSendData, $value);
			print CAD "    sendData[$wordIndex] = $value\n";
		}
	print CAD "end_body\n\n";
}

sub PrintMainRoutine {
	print CAD "procedure CPM_SerialRun\n";
	print CAD "body\n";
	
	print CAD "\t$_\n" foreach(@_);
	
	print CAD "end_body\n";
}

sub AddTestToExecution {
	my ($testIndex, $testData)= @_;
	my %TR = &GetTestRecord($testIndex);
#	my ($testMethod, $wordLength, $mode, $numWords, $pin, $keepData, $skipReset) = @testRecord;

	if ($TR{"TestMethod"} eq "Clear") {
		push @testExecutionList, $CLEAR_ALL_ROUTINE_NAME;
		return;
	}

	my $testName = "CPM_" . $TR{"TestMethod"} . $TR{"Mode"};
	my $patName = &GetPatternName(%TR);

	push @testExecutionList, "$testName(P" . $TR{"Pin"} . ", " . $TR{"NumWords"} . ", " . $TR{"WordLength"} . ", \"$patName\")";
}

sub PrintPattern {
	my ($testIndex, $testData) = @_;
	my %TR = &GetTestRecord($testIndex);

	if ($TR{"TestMethod"} eq "Clear") {
		return;
	}

	my $patBaseName = &GetPatternName(%TR);
	my $patFile = "Patterns/$patBaseName.ds";
	if ($patternSrcList{$patFile}) {
		return;
	}

	open (PAT, ">$patFile")
		or die "Can not open output file $patFile";

	print "\tCPM_Serial.pl: Generating pattern \"$patFile\".\n";
	
	&PrintPatternHeader(%TR);
	&PrintPatternBlock(\%TR, $testData);
	
	$patternSrcList{$patFile} = 1;
	close PAT;
}

sub PrintPatternHeader {
	print PAT ".eva $EVA_NAME\n\n";
	
	print PAT ".tset $_\n" foreach ("Drive", "Comp", "Idle");
	
	my %TR = @_;
	my $pin = $TR{"Pin"};
	print PAT ".wavetype W1 regsend = {P$pin}\n\n";

	my $patBaseName = &GetPatternName(%TR);
	print PAT ".pattern $patBaseName\n\t\t";
	print PAT "p$_ " foreach (0..15);
	print PAT "\n";
}

sub PrintPatternBlock {
	my ($testRecord, $testData) = @_;
	my %TR = %$testRecord;
	my ($testMethod, $wordLength, $mode, $numWords, $dataPin) = ($TR{"TestMethod"}, $TR{"WordLength"}, $TR{"Mode"}, $TR{"NumWords"}, $TR{"Pin"});
	
	my $vectorIndex = 0;
	my $wordClockPin = ($dataPin == 0) ? $PIN_COUNT - 1 : 0;

	my @vectorData;
	my @vectorData1 = split(" ", "1 " x $PIN_COUNT);
	my @vectorData0 = split(" ", "0 " x $PIN_COUNT);
	$offset = 0;
#	foreach (0..7) {
#		print "DEBUG: testData[] = $$testData[$_]\n";
#	}
	
	my $wfExtUCode = "W1=start";
	
	for (my $vectorNo = 0; $vectorNo < $numWords; $vectorNo++){
		print PAT "; vector $vectorNo\n";
		my $wordClockData = "1";		
		if ($mode eq "Lsb") {
			# testData [5] = |-- -- -- -- -- -- -- -- -- -- -- -- 19 18 17 16 | Word 2 MSB		
			# testData [4] = |15 14 13 12 11 10 09 08 07 06 05 04 03 02 01 00 | Word 2 LSB		
			# testData [3] = |-- -- -- -- -- -- -- -- -- -- -- -- 19 18 17 16 | Word 1 MSB		
			# testData [2] = |15 14 13 12 11 10 09 08 07 06 05 04 03 02 01 00 | Word 1 LSB		
			# testData [1] = |-- -- -- -- -- -- -- -- -- -- -- -- 19 18 17 16 | Word 0 MSB		
			# testData [0] = |15 14 13 12 11 10 09 08 07 06 05 04 03 02 01 00 | Word 0 LSB		
			for (my $bitNo = 0; $bitNo < $wordLength; $bitNo++) {
				# print send drive vector
				@vectorData = @vectorData1;
				$vectorData[$dataPin] = "W";
				$vectorData[$wordClockPin] = $wordClockData;
				PrintPatternLine("nop", \@vectorData, "Drive", $wfExtUCode, "bit $bitNo");	

				$wfExtUCode = "W1=next";				
				$wordClockData = "0";
	
				# print compare vector
				my $bitIndex = $bitNo & 0x0F;
#				print "DEBUG: bitIndex = $bitIndex\n";
				
				my $mask = 2 ** $bitIndex;
#				print "DEBUG: mask = $mask\n";
				
				@vectorData = @vectorData0;
				$vectorData[$dataPin] = ($$testData[$vectorIndex] & $mask) ? "H" : "L";
#				print "DEBUG: vectorData = $vectorData[$dataPin]\n";

				PrintPatternLine("nop", \@vectorData, "Comp",  "", "bit $bitNo");
				if ($bitIndex == 15 || $bitNo == $wordLength - 1) {
					$vectorIndex++;
				}
			}
		}
		elsif ($mode eq "Msb") {
			# testData [5] = |15 14 13 12 11 10 09 08 07 06 05 04 03 02 01 00 | Word 2 LSB		
			# testData [4] = |-- -- -- -- -- -- -- -- -- -- -- -- 19 18 17 16 | Word 2 MSB		
			# testData [3] = |15 14 13 12 11 10 09 08 07 06 05 04 03 02 01 00 | Word 1 LSB		
			# testData [2] = |-- -- -- -- -- -- -- -- -- -- -- -- 19 18 17 16 | Word 1 MSB		
			# testData [1] = |15 14 13 12 11 10 09 08 07 06 05 04 03 02 01 00 | Word 0 LSB		
			# testData [0] = |-- -- -- -- -- -- -- -- -- -- -- -- 19 18 17 16 | Word 0 MSB		
		
			for (my $bitNo = $wordLength - 1; $bitNo >= 0; $bitNo--) {
				# print send drive vector
				@vectorData = @vectorData1;
				$vectorData[$dataPin] = "W";
				$vectorData[$wordClockPin] = $wordClockData;
				PrintPatternLine("nop", \@vectorData, "Drive", $wfExtUCode, "bit $bitNo");

				$wfExtUCode = "W1=next";
				$wordClockData = "0";

				$vectorData[$wordClockPin] = "0";
	
				# print compare vector
				my $bitIndex = $bitNo & 0x0F;
				my $mask = 2 ** $bitIndex;
				$vectorData[$dataPin] = ($$testData[$vectorIndex] & $mask) ? "H" : "L";
				PrintPatternLine("nop", \@vectorData, "Comp",  "", "bit $bitNo");
				if ($bitIndex == 0) {
					$vectorIndex++;
				}
			}				
		}
		print PAT "\n";
	}
	@vectorData = split(" ", "1 " x $PIN_COUNT);
	PrintPatternLine("stop", \@vectorData, "Idle", "", "");
	print PAT "\n";
	
}

sub PrintPatternLine {
	my ($opcode, $vectorData, $tset, $extUCode, $comment) = @_; # name the parameters
	print PAT "\t$opcode\t@$vectorData\tT=$tset\t$extUCode\t; $comment\toffset: $offset\n";
	$offset++;
}

sub PrintMakeFile {
	open (MAK, ">$BASE_NAME.mak");
	print MAK "CPM_SERIAL_PAT_SRC := ";
	foreach (sort keys %patternSrcList) {
		print MAK "\\\n\t$_";		
	}
	print MAK "\n";
	
	print MAK 'all: $(CPM_SERIAL_PAT_SRC:%.ds=%.do)' . "\n";
	print MAK '%.do: %.ds' . "\n";
	print MAK '	DDas -fx1 -o $@ $<' . "\n";

	close MAK;
}

sub GetCadenceTestTemplate {
	my $text;
	($text = <<EOF) =~ s/^            //gm;
            procedure __NAME__(sendPin, patternName)
                in pin: sendPin
                in string[32]: patternName
            const    
                NUMBER_OF_WORDS = __NUM_WORDS__
                WORD_LENGTH = __WORD_LENGTH__
                NUM_SUB_WORDS = ((WORD_LENGTH - 1) >> 4) + 1
            end_const
            local
                lword: expectedCycleCount
                lword: sendDataWord
                word: dataMask
                word: sendData[NUMBER_OF_WORDS * NUM_SUB_WORDS]
                word: wordIndex, subWordIndex
            end_local
            body
                __INIT__
                load pattern fx1 patternName    
                ProgramCompareTestTiming(<:sendPin:>)
                PatternTestSetup
        
                expectedCycleCount = 2 * NUMBER_OF_WORDS * WORD_LENGTH + 1
        
            __DATA_GEN__
          
                define reg_send fx1 waveform patternName on sendPin for NUMBER_OF_WORDS vectors serial __MODE__ mode WORD_LENGTH bits
                load reg_send fx1 waveform patternName with sendData
                enable reg_send fx1 waveform patternName
    
                RunSerialSendRamp(patternName, sendPin, expectedCycleCount, 0, patternName)

                __CLEANUP__
            end_body
EOF
	return $text;
}

sub LoadDataGenTemplates {
	my ($dataGen) = @_;
	
	($$dataGen{"AscRamp16"} = <<EOF) =~ s/^        //gm;
            dataMask = __DATA_MASK__
            for wordIndex = 1 to NUMBER_OF_WORDS do
                sendData[wordIndex] = (wordIndex - 1) & dataMask
            end_for
EOF


	($$dataGen{"DescRamp16"} = <<EOF) =~ s/^        //gm;
            dataMask = __DATA_MASK__
            sendData[1] = dataMask
            for wordIndex = 2 to NUMBER_OF_WORDS do
                sendData[wordIndex] = (sendData[wordIndex - 1] - 1) & dataMask
            end_for
EOF
	($$dataGen{"AscRampLsb"} = <<EOF) =~ s/^        //gm;
            for wordIndex = 1 to NUMBER_OF_WORDS do
                -- number of words is < 4k, so we will always stay within 1st 16 bit word
                sendData[(wordIndex - 1) * NUM_SUB_WORDS + 1] = wordIndex - 1
                for subWordIndex = 2 to NUM_SUB_WORDS do
                    sendData[(wordIndex - 1) * NUM_SUB_WORDS + subWordIndex] = 0
                end_for
            end_for
EOF
	($$dataGen{"AscRampMsb"} = <<EOF) =~ s/^        //gm;
            for wordIndex = 1 to NUMBER_OF_WORDS do
                -- number of words is < 4k, so we will always stay within 1st 16 bit word
                sendData[wordIndex * NUM_SUB_WORDS] = wordIndex - 1
                for subWordIndex = 1 to NUM_SUB_WORDS - 1 do
                    sendData[(wordIndex - 1) * NUM_SUB_WORDS + subWordIndex] = 0
                end_for
            end_for
EOF
	($$dataGen{"DescRampLsb"} = <<EOF) =~ s/^        //gm;
            dataMask = __DATA_MASK__
            for wordIndex = 1 to NUMBER_OF_WORDS do
                -- number of words is < 4k, so we will always stay within 1st 16 bit word
                for subWordIndex = 1 to NUM_SUB_WORDS do
                    sendData[(wordIndex - 1) * NUM_SUB_WORDS + subWordIndex] = 0xFFFF
                end_for
                sendData[(wordIndex - 1) * NUM_SUB_WORDS + 1] = 0xFFFF - wordIndex + 1
                sendData[wordIndex * NUM_SUB_WORDS] = dataMask
            end_for
EOF
	($$dataGen{"DescRampMsb"} = <<EOF) =~ s/^        //gm;
            dataMask = __DATA_MASK__
            for wordIndex = 1 to NUMBER_OF_WORDS do
                -- number of words is < 4k, so we will always stay within 1st 16 bit word
                for subWordIndex = 1 to NUM_SUB_WORDS do
                    sendData[(wordIndex - 1) * NUM_SUB_WORDS + subWordIndex] = 0xFFFF
                end_for
                sendData[(wordIndex - 1) * NUM_SUB_WORDS + 1] = dataMask
                sendData[wordIndex * NUM_SUB_WORDS] = 0xFFFF - wordIndex + 1		
            end_for
EOF
	return 0;
}

sub GenerateTestData {
	my ($testIndex)= @_;
	my %TR = &GetTestRecord($testIndex);
	my ($testMethod, $wordLength, $mode, $numWords) = ($TR{"TestMethod"}, $TR{"WordLength"}, $TR{"Mode"}, $TR{"NumWords"});

	my @testData = ();
	my $numSubWords = (($wordLength - 1) >> 4) + 1;
	if ($testMethod eq "AscRamp") {
		if ($wordLength <= 16) {
			for (my $wordIndex = 0; $wordIndex < $numWords; $wordIndex++) {
				push (@testData, $wordIndex);
			}
		}
		else {
			for (my $wordIndex = 0; $wordIndex < $numWords; $wordIndex++) {
				if ($mode eq "Lsb") {
					push (@testData, $wordIndex);
					push (@testData, 0) foreach (2..$numSubWords);
				}
				elsif ($mode eq "Msb") {
					push (@testData, 0) foreach (2..$numSubWords);
					push (@testData, $wordIndex);
				}
				else {
					die "Unknown mode $mode";
				}
			}
		}	
	}
	elsif ($testMethod eq "DescRamp") {
		if ($wordLength <= 16) {
			my $data = 0xFFFF;
			my $dataMask = 2 ** $wordLength - 1;
			for (my $wordIndex = 0; $wordIndex < $numWords; $wordIndex++) {
                              push (@testData, $data-- & $dataMask);
			}
		}
		else {
			for (my $wordIndex = 0; $wordIndex < $numWords; $wordIndex++) {
				if ($mode eq "Lsb") {
					push (@testData, 0xFFFF - $wordIndex);
					push (@testData, 0xFFFF) foreach (2..$numSubWords);
				}
				elsif ($mode eq "Msb") {
					push (@testData, 0xFFFF) foreach (2..$numSubWords);
					push (@testData, 0xFFFF - $wordIndex);
				}
				else {
					die "Unknown mode $mode";
				}
			}		
		}
	}
	elsif ($testMethod eq "Rnd") {
		@testData = @rndSendData;
	}
	else {
		die "Unknown test method $testMethod" unless ($testMethod eq "Clear")
	}

#        foreach (0..7) {
#                 print "DEBUG: CAD: testData[] = $$testData[$_]\n";
#         }
	return @testData;
}


sub AddBitLengthTests {
    my ($bitLength, $numWords, $testMethod, $mode);
    my %testRecord;
    foreach $bitLength (2, 3,4,5,8,9,15,16,17,20,21,31,32,33,47,48,49,63,64,65,127,128,129,256,257,333) {
		$numWords = int(2000 / $bitLength);
		if ($bitLength < 5) {
			$numWords = 32;			
		}
	
		foreach $testMethod ("AscRamp", "DescRamp", "Rnd") {        
			foreach $mode ("Lsb", "Msb") {
				foreach $pin (0, 15) {
					$testRecord{"TestMethod"} = $testMethod;
					$testRecord{"WordLength"} = $bitLength;
					$testRecord{"NumWords"} = $numWords;
					$testRecord{"Pin"} = $pin;
					$testRecord{"Mode"} = $mode;

					AddTestRecord(%testRecord);
				}
			}
		}	
    }
}

sub AddWaveLengthTests {
    my ($bitLength, $numWords, $testMethod, $mode);
    my %testRecord;
    foreach $numWords (2, 3, 4, 5, 8, 9, 15, 16, 17, 20, 21, 31, 32, 47, 48, 49, 63, 64, 65, 127, 128, 256 ,333) {
		foreach my $wordLength (2, 4, 8, 15, 16) {
			if ($numWords * $wordLength < 2000 ) {
				$testRecord{"TestMethod"} = "Rnd";
				$testRecord{"WordLength"} = $bitLength;
				$testRecord{"NumWords"} = $numWords;
				$testRecord{"Pin"} = 3;
				$testRecord{"Mode"} = "Lsb";

				AddTestRecord(%testRecord);
			}
		}
    }
}

sub AddPinTests {
   my ($bitLength, $numWords, $testMethod, $mode);
   my %testRecord;
   foreach $pin (1..14) {
	   $testRecord{"TestMethod"} = "Rnd";
	   $testRecord{"WordLength"} = 16;
	   $testRecord{"NumWords"} = 35;
	   $testRecord{"Pin"} = $pin;
	   $testRecord{"Mode"} = "Lsb";

	   AddTestRecord(%testRecord);
   }
}

sub AddTestRecord {
   my %testRec = @_;
   push @testList, \%testRec;
}

sub PrintModuleHeader {
	my $text = <<EOF;
use module "../sqa_common.mod"
use module "FxRegSendTestCommon.mod"


--------------- End of Main Environment	--------------------------------

procedure FillAscRampLsb(numWords, wordLength, sendData)
    in word: numWords
    in word: wordLength
    out word: sendData[?]
local
    word: numSubWords
    word: wordIndex, subWordIndex
end_local
body
    if (wordLength <= 16) then
        FillAscRamp16(numWords, wordLength, sendData)
    else 
        numSubWords = ((wordLength - 1) >> 4) + 1
        for wordIndex = 1 to numWords do
            -- number of words is < 4k, so we will always stay within 1st 16 bit word
            sendData[(wordIndex - 1) * numSubWords + 1] = wordIndex - 1
            for subWordIndex = 2 to numSubWords do
                sendData[(wordIndex - 1) * numSubWords + subWordIndex] = 0
            end_for
        end_for
    end_if -- wordLength <= 16
end_body

procedure FillDescRampLsb(numWords, wordLength, sendData)
    in word: numWords
    in word: wordLength
    out word: sendData[?]
local
    word: numSubWords
    word: dataMask
    word: wordIndex, subWordIndex
end_local
body
    if (wordLength <= 16) then
        FillDescRamp16(numWords, wordLength, sendData)
    else 
        numSubWords = ((wordLength - 1) >> 4) + 1
        if (wordLength mod 16 = 0) then
            dataMask = 0xFFFF
        else
            dataMask = 2^(wordLength mod 16) - 1
        end_if
        for wordIndex = 1 to numWords do
            -- number of words is < 4k, so we will always stay within 1st 16 bit word
            for subWordIndex = 1 to numSubWords do
                sendData[(wordIndex - 1) * numSubWords + subWordIndex] = 0xFFFF
            end_for
            sendData[(wordIndex - 1) * numSubWords + 1] = 0xFFFF - wordIndex + 1
            sendData[wordIndex * numSubWords] = dataMask
        end_for
    end_if
end_body

procedure FillDescRampMsb(numWords, wordLength, sendData)
    in word: numWords
    in word: wordLength
    out word: sendData[?]
local
    word: numSubWords
    word: dataMask
    word: wordIndex, subWordIndex
end_local

body
    if (wordLength <= 16) then
        FillDescRamp16(numWords, wordLength, sendData)
    else 
        numSubWords = ((wordLength - 1) >> 4) + 1
        if (wordLength mod 16 = 0) then
            dataMask = 0xFFFF
        else
            dataMask = 2^(wordLength mod 16) - 1
        end_if
        for wordIndex = 1 to numWords do
             -- number of words is < 4k, so we will always stay within 1st 16 bit word
             for subWordIndex = 1 to numSubWords do
                 sendData[(wordIndex - 1) * numSubWords + subWordIndex] = 0xFFFF
             end_for
             sendData[(wordIndex - 1) * numSubWords + 1] = dataMask
             sendData[wordIndex * numSubWords] = 0xFFFF - wordIndex + 1		
        end_for
    end_if
end_body

procedure FillAscRampMsb(numWords, wordLength, sendData)
    in word: numWords
    in word: wordLength
    out word: sendData[?]
local
    word: numSubWords
    word: wordIndex, subWordIndex
end_local
body
    if (wordLength <= 16) then
        FillAscRamp16(numWords, wordLength, sendData)
    else 
        numSubWords = ((wordLength - 1) >> 4) + 1
        for wordIndex = 1 to numWords do
            -- number of words is < 4k, so we will always stay within 1st 16 bit word
            sendData[wordIndex * numSubWords] = wordIndex - 1
            for subWordIndex = 1 to numSubWords - 1 do
                sendData[(wordIndex - 1) * numSubWords + subWordIndex] = 0
            end_for
        end_for
    end_if
end_body

procedure FillAscRamp16(numWords, wordLength, sendData)
    in word: numWords
    in word: wordLength
    out word: sendData[?]
local
    word: numSubWords
    word: dataMask
    word: wordIndex, subWordIndex
end_local
body
    numSubWords = ((wordLength - 1) >> 4) + 1
    if (wordLength = 16) then
        dataMask = 0xFFFF
    else
        dataMask = 2^(wordLength mod 16) - 1
    end_if
    
    for wordIndex = 1 to numWords do
        sendData[wordIndex] = (wordIndex - 1) & dataMask
    end_for
end_body

procedure FillDescRamp16(numWords, wordLength, sendData)
    in word: numWords
    in word: wordLength
    out word: sendData[?]
local
    word: numSubWords
    word: dataMask
    word: wordIndex, subWordIndex
end_local
body
    numSubWords = ((wordLength - 1) >> 4) + 1
    if (wordLength = 16) then
        dataMask = 0xFFFF
    else
        dataMask = 2^(wordLength mod 16) - 1
    end_if
    
    sendData[1] = dataMask
    for wordIndex = 2 to numWords do
        sendData[wordIndex] = (sendData[wordIndex - 1] - 1) & dataMask
    end_for
end_body

procedure CPM_AscRampMsb(sendPin, numWords, wordLength, patternName)
    in pin: sendPin
    in word: numWords
    in word: wordLength
    in string[32]: patternName
local
    word: numSubWords
    lword: expectedCycleCount
end_local
body
    RegSendClearAll
    load pattern fx1 patternName    
    ProgramCompareTestTiming(<:sendPin:>)
    PatternTestSetup
    
    numSubWords = ((wordLength - 1) >> 4) + 1
    expectedCycleCount = lword(2 * numWords * wordLength) + 1
        
    FillAscRampMsb(numWords, wordLength, sendData)
          
    define reg_send fx1 waveform patternName on sendPin for lword(numWords) vectors serial msb mode wordLength bits
    load reg_send fx1 waveform patternName with sendData[1:(numWords*numSubWords)]
    enable reg_send fx1 waveform patternName
    
    RunSerialSendRamp(patternName, sendPin, expectedCycleCount, 0, patternName)

    RegSendClearAll
end_body

procedure CPM_AscRampLsb(sendPin, numWords, wordLength, patternName)
    in pin: sendPin
    in word: numWords
    in word: wordLength
    in string[32]: patternName
local
    word: numSubWords
    lword: expectedCycleCount
end_local
body   
    RegSendClearAll
    load pattern fx1 patternName    
    ProgramCompareTestTiming(<:sendPin:>)
    PatternTestSetup
    
    numSubWords = ((wordLength - 1) >> 4) + 1
    expectedCycleCount = lword(2 * numWords * wordLength + 1)
        
    FillAscRampLsb(numWords, wordLength, sendData)
          
    define reg_send fx1 waveform patternName on sendPin for lword(numWords) vectors serial lsb mode wordLength bits
    load reg_send fx1 waveform patternName with sendData[1:(numWords*numSubWords)]
    enable reg_send fx1 waveform patternName
    
    RunSerialSendRamp(patternName, sendPin, expectedCycleCount, 0, patternName)

    RegSendClearAll
end_body

procedure CPM_DescRampLsb(sendPin, numWords, wordLength, patternName)
    in pin: sendPin
    in word: numWords
    in word: wordLength
    in string[32]: patternName
local
    word: numSubWords
    lword: expectedCycleCount
end_local
body
    RegSendClearAll
    load pattern fx1 patternName    
    ProgramCompareTestTiming(<:sendPin:>)
    PatternTestSetup
    
    numSubWords = ((wordLength - 1) >> 4) + 1
    expectedCycleCount = lword(2 * numWords * wordLength + 1)
        
    FillDescRampLsb(numWords, wordLength, sendData)
          
    define reg_send fx1 waveform patternName on sendPin for lword(numWords) vectors serial lsb mode wordLength bits
    load reg_send fx1 waveform patternName with sendData
    enable reg_send fx1 waveform patternName
    
    RunSerialSendRamp(patternName, sendPin, expectedCycleCount, 0, patternName)

    RegSendClearAll
end_body


procedure CPM_DescRampMsb(sendPin, numWords, wordLength, patternName)
    in pin: sendPin
    in word: numWords
    in word: wordLength
    in string[32]: patternName
local
    word: numSubWords
    lword: expectedCycleCount
end_local
body
    RegSendClearAll
    load pattern fx1 patternName    
    ProgramCompareTestTiming(<:sendPin:>)
    PatternTestSetup
    
    numSubWords = ((wordLength - 1) >> 4) + 1
    expectedCycleCount = lword(2 * numWords * wordLength + 1)
        
    FillDescRampMsb(numWords, wordLength, sendData)
          
    define reg_send fx1 waveform patternName on sendPin for lword(numWords) vectors serial msb mode wordLength bits
    load reg_send fx1 waveform patternName with sendData[1:(numWords * numSubWords)]
    enable reg_send fx1 waveform patternName
    
    RunSerialSendRamp(patternName, sendPin, expectedCycleCount, 0, patternName)

    RegSendClearAll
end_body

procedure CPM_RndLsb(sendPin, numWords, wordLength, patternName)
    in pin: sendPin
    in word: numWords
    in word: wordLength
    in string[32]: patternName
local
    word: numSubWords
    lword: expectedCycleCount
end_local
body   
    RegSendClearAll
    load pattern fx1 patternName    
    ProgramCompareTestTiming(<:sendPin:>)
    PatternTestSetup
    
    numSubWords = ((wordLength - 1) >> 4) + 1
    expectedCycleCount = lword(2 * numWords * wordLength + 1)
        
	FillRandomData

    define reg_send fx1 waveform patternName on sendPin for lword(numWords) vectors serial lsb mode wordLength bits
    load reg_send fx1 waveform patternName with sendData[1:(numWords*numSubWords)]
    enable reg_send fx1 waveform patternName
    
    RunSerialSendRamp(patternName, sendPin, expectedCycleCount, 0, patternName)

    RegSendClearAll
end_body

procedure CPM_RndMsb(sendPin, numWords, wordLength, patternName)
    in pin: sendPin
    in word: numWords
    in word: wordLength
    in string[32]: patternName
local
    word: numSubWords
    lword: expectedCycleCount
end_local
body   
    RegSendClearAll
    load pattern fx1 patternName    
    ProgramCompareTestTiming(<:sendPin:>)
    PatternTestSetup
    
    numSubWords = ((wordLength - 1) >> 4) + 1
    expectedCycleCount = lword(2 * numWords * wordLength + 1)
        
	FillRandomData

    define reg_send fx1 waveform patternName on sendPin for lword(numWords) vectors serial msb mode wordLength bits
    load reg_send fx1 waveform patternName with sendData[1:(numWords*numSubWords)]
    enable reg_send fx1 waveform patternName
    
    RunSerialSendRamp(patternName, sendPin, expectedCycleCount, 0, patternName)

    RegSendClearAll
end_body
EOF
	print CAD $text;
}
