#! ./perl
# DATE: April 2, 2007 Rev. T7
# Note: Added in version T5 to comply with 93000 or 93K or 93K (no case sensitive)
# Note: Added in version T4 an error case for NameMaps "93000 Ports:Standard" LABEL
################################################################################
#
# (C) Credence Systems unpublished work, created 2007.
# This computer program includes Confidential, Proprietary Information and is a
# Trade Secret of Credence Systems Inc. All use, disclosure, and/or
# reproduction is prohibited unless authorized in writing. All Rights Reserved.
#
################################################################################
#
#				Script description:
#
# Run from a command line as follows:
#
#	% STILtoXML [-option] [directory]
#
# Command line output should be of the form:
#
#	Translation of STIL to XML, Script version (n.n), (C) 2007 Credence Systems Inc.
#	Starting translation at: hh:mm:ss
#	Done processing file <directory/filename.stil>
#	Finished translation at: hh:mm:ss
#
# Processing performed:
#
#	1) Each ".stil" file found within the given directory will be translated.
#
# Files generated (for each STIL file) by the script are:
#
#	1) filename_XXX.xml (the results of the translation) where XXX is the
#		XML block name generated.
#	2) filename_Summary.txt (a general overview of imported blocks).
#	3) filename_Warnings.txt (any problems encountered during import).
#	4) filename_Details.txt (a detailed listing of imported sub-blocks).
#	5) filename_Report.txt (an overview of exported file content).
#
################################################################################
################################################################################
#
# SECTION 1: Data structure definitions
#
################################################################################
################################################################################
# STIL block level definitions
################################################################################
package ImportSignalsBlock;
#
# STIL Signals block data definition
#
   	sub new {
		my($class) = shift;
		my(%params) = @_;
		my($self) = {};

		$self->{"blockName"} = $params{"blockName"};
		$self->{"blockContent"} = $params{"blockContent"};

		$self->{"signalList"} = $params{"signalList"};
		$self->{"signalCount"} = $params{"signalCount"};

		return(bless($self, $class));
	}

	sub show {
		my($self) = shift;
		my($contents) = "";

		$contents = $contents . "(*)blockName := " . $self->{"blockName"} . "\n";
		$contents = $contents . "(-)blockContent := " . $self->{"blockContent"} . "\n";

		$contents = $contents . "(*)signalList := " . $self->{"signalList"} . "\n";
		$contents = $contents . "(-)signalCount := " . $self->{"signalCount"} . "\n";

		return($contents);
	}

package ImportSignalGroupsBlock;
#
# STIL SignalGroups block data definition
#
   	sub new {
		my($class) = shift;
		my(%params) = @_;
		my($self) = {};

		$self->{"blockName"} = $params{"blockName"};
		$self->{"blockContent"} = $params{"blockContent"};

		$self->{"groupList"} = $params{"groupList"};
		$self->{"groupCount"} = $params{"groupCount"};

		return(bless($self, $class));
	}

	sub show {
		my($self) = shift;
		my($contents) = "";

		$contents = $contents . "(*)blockName := " . $self->{"blockName"} . "\n";
		$contents = $contents . "(-)blockContent := " . $self->{"blockContent"} . "\n";

		$contents = $contents . "(*)groupList := " . $self->{"groupList"} . "\n";
		$contents = $contents . "(-)groupCount := " . $self->{"groupCount"} . "\n";

		return($contents);
	}

package ImportSpecBlock;
#
# STIL Spec block data definition
#
   	sub new {
		my($class) = shift;
		my(%params) = @_;
		my($self) = {};

		$self->{"blockName"} = $params{"blockName"};
		$self->{"blockContent"} = $params{"blockContent"};
		$self->{"signalGroupsName"} = $params{"signalGroupsName"};

		$self->{"varTableList"} = $params{"varTableList"};
		$self->{"varTableCount"} = $params{"varTableCount"};

		return(bless($self, $class));
	}

	sub show {
		my($self) = shift;
		my($contents) = "";

		$contents = $contents . "(*)blockName := " . $self->{"blockName"} . "\n";
		$contents = $contents . "(-)blockContent := " . $self->{"blockContent"} . "\n";
		$contents = $contents . "(*)signalGroupsName := " . $self->{"signalGroupsName"} . "\n";

		$contents = $contents . "(*)varTableList := " . $self->{"varTableList"} . "\n";
		$contents = $contents . "(-)varTableCount := " . $self->{"varTableCount"} . "\n";

		return($contents);
	}


package ImportTimingBlock;
#
# STIL Timing block data definition
#
   	sub new {
		my($class) = shift;
		my(%params) = @_;
		my($self) = {};

		$self->{"blockName"} = $params{"blockName"};
		$self->{"blockContent"} = $params{"blockContent"};
		$self->{"signalGroupsName"} = $params{"signalGroupsName"};

		$self->{"waveformTableList"} = $params{"waveformTableList"};
		$self->{"waveformTableCount"} = $params{"waveformTableCount"};

		return(bless($self, $class));
	}

	sub show {
		my($self) = shift;
		my($contents) = "";

		$contents = $contents . "(*)blockName := " . $self->{"blockName"} . "\n";
		$contents = $contents . "(-)blockContent := " . $self->{"blockContent"} . "\n";
		$contents = $contents . "(*)signalGroupsName := " . $self->{"signalGroupsName"} . "\n";

		$contents = $contents . "(*)waveformTableList := " . $self->{"waveformTableList"} . "\n";
		$contents = $contents . "(-)waveformTableCount := " . $self->{"waveformTableCount"} . "\n";

		return($contents);
	}

################################################################################
# XML block level definitions
################################################################################
package ExportSignalsBlock;
#
# XML Signals block data definition
#
   	sub new {
		my($class) = shift;
		my(%params) = @_;
		my($self) = {};

		$self->{"Name"} = $params{"Name"};
		$self->{"Type"} = $params{"Type"};

		return(bless($self, $class));
	}

	sub list {
		my($self) = shift;
		my($contents) = "";

		$contents = $contents . "\tName := " . $self->{"Name"} . "\n";
		$contents = $contents . "\tType := " . $self->{"Type"} . "\n";

		return($contents);
	}

package ExportSignalGroupsBlock;
#
# XML SignalGroups block data definition
#
   	sub new {
		my($class) = shift;
		my(%params) = @_;
		my($self) = {};

		$self->{"Name"} = $params{"Name"};
		$self->{"List"} = $params{"List"};
		$self->{"Count"} = $params{"Count"};

		return(bless($self, $class));
	}

	sub list {
		my($self) = shift;
		my($contents) = "";

		$contents = $contents . "\tName := " . $self->{"Name"} . "\n";
		$contents = $contents . "\tList := " . $self->{"List"} . "\n";
		$contents = $contents . "\tCount := " . $self->{"Count"} . "\n";

		return($contents);
	}

package ExportWaveformTableBlock;
#
# XML WaveformTable block data definition
#
   	sub new {
		my($class) = shift;
		my(%params) = @_;
		my($self) = {};

		$self->{"waveformTableName"} = $params{"waveformTableName"};
		$self->{"periodName"} = $params{"periodName"};
		$self->{"periodValue"} = $params{"periodValue"};
		$self->{"waveformsList"} = $params{"waveformsList"};
		$self->{"waveformsCount"} = $params{"waveformsCount"};

		return(bless($self, $class));
	}

	sub show {
		my($self) = shift;
		my($contents) = "";

		$contents = $contents . "(*)waveformTableName := " . $self->{"waveformTableName"} . "\n";
		$contents = $contents . "(*)periodName := " . $self->{"periodName"} . "\n";
		$contents = $contents . "(*)periodValue := " . $self->{"periodValue"} . "\n";
		$contents = $contents . "(*)waveformsList := " . $self->{"waveformsList"} . "\n";
		$contents = $contents . "(-)waveformsCount := " . $self->{"waveformsCount"} . "\n";

		return($contents);
	}

package ExportWaveformsBlock;
#
# XML Waveforms block data definition
#
   	sub new {
		my($class) = shift;
		my(%params) = @_;
		my($self) = {};

		$self->{"Signal"} = $params{"Signal"};
		$self->{"Waveform"} = $params{"Waveform"};
		$self->{"Time"} = $params{"Time"};
		$self->{"Event"} = $params{"Event"};

		return(bless($self, $class));
	}

	sub list {
		my($self) = shift;
		my($contents) = "";

		$contents = $contents . "\tSignal := " . $self->{"Signal"} . "\n";
		$contents = $contents . "\tWaveform := " . $self->{"Waveform"} . "\n";
		$contents = $contents . "\tTime := " . $self->{"Time"} . "\n";
		$contents = $contents . "\tEvent := " . $self->{"Event"} . "\n";

		return($contents);
	}

package main;
use strict;
use warnings;
################################################################################
# STIL block variables
################################################################################
#
# block data lists and counts
#
@main::signalsList = ();
$main::signalsCount = 0;
@main::signalGroupsList = ();
$main::signalGroupsCount = 0;
@main::timingList = ();
$main::timingCount = 0;
$main::specCount = 0;
$main::specStringCount = 0;
$main::specStringList[2048] = ();
$main::timingSignalClonedStringList[2048] = ();
#@main::envirMaps = ();
# other blocks that may be imported???
@main::xxxList = ();
$main::xxxCount = 0;    
@main::yyyList = ();
$main::yyyCount = 0;
%main::listMultiSingleTime =();


# count the blocks that we are ignoring totally
$main::headerCount = 0;
$main::includeCount = 0;
$main::patternBurstCount = 0;
$main::patternExecCount = 0;
$main::patternCount = 0;
$main::scanStructuresCount = 0;
$main::proceduresCount = 0;
$main::macroDefsCount = 0;
$main::stilCount = 0;

# used internally for 'global' data exchange between functions
@main::globalBlockArray = ();
@main::globalSegmentList = ();
$main::globalSegmentCount = 0;
@main::globalSignalList = ();
$main::globalSignalCount = 0;
################################################################################
# general variables
################################################################################
$main::SCRIPT_VERSION = "1.504";
$main::FILE_REVISION = "1.t04";
@main::dateTime = ("");
$main::inputParameters = 0;
$main::fileCount = 0;
$main::fileCountForOrgStil = 0;
$main::stilSyntax = 0;
$main::stilDirectory = "";
################################################################################
# definition variables
################################################################################
#$main::SPACE = "::";
#$main::TYPE = "type";
$main::INDENT1 = "\t";
$main::INDENT2 = "\t\t";
$main::INDENT3 = "\t\t\t";
$main::INDENT4 = "\t\t\t\t";
$main::INDENT5 = "\t\t\t\t\t";
$main::SEPARATOR = "############################################################\n";
$main::ATTENTION = "ATTENTION:";
$main::SIGNALS_EXTN = "_Signals.xml";
$main::SIGNALGROUPS_EXTN = "_SignalGroups.xml";
$main::TIMING_EXTN = "_Timing.xml";
$main::EQUATIONS_EXTN = "_Equations.xml";
$main::NAMEMAPS_EXTN = "_NameMaps.xml";
################################################################################
# constant variables
################################################################################
$main::IN_TYPE = "In";
$main::OUT_TYPE = "Out";
$main::INOUT_TYPE = "InOut";
$main::SUPPLY_TYPE = "Supply";
$main::PSEUDO_TYPE = "Pseudo";
$main::UNRECOGNISED = "UnRecognised";
#$main::UNDETERMINED = "UnDetermined";
$main::STIL_TYPE_X = 0;
$main::STIL_TYPE_1 = 1;
$main::STIL_TYPE_3 = 2;
# MORE OPTIONS
$main::OPT_LHX = 1;
$main::OPT_DETAILS = 0;
$main::OPT_NAMEMAPS = 0;
$main::OPT_REPORT = 0;
$main::OPT_SIGNALGROUPS = 1;
$main::OPT_SIGNALS = 0;
$main::OPT_SUMMARY = 0;
$main::OPT_TIMING = 1;
$main::OPT_WARNING = 0;
$main::OPT_EQUATIONS = 1;
$main::OPT_ONETIMEDOMAIN = 1;
$main::localPreviousBlkName= "";
$main::localPtrnBlkName= "";
$main::localPtrnBlkEntry= "";
################################################################################
# file variables
################################################################################
$main::inputFile = "";
$main::inputFileForStilOrg = "";
$main::outputFileForStilOrg = "";
$main::outputName = "";
$main::summaryFile = "";
$main::warningsFile = "";
$main::detailsFile = "";
$main::reportFile = "";
@main::fileList = ("");
$main::SUMMARY_EXTN = "_Summary.txt";
$main::WARNINGS_EXTN = "_Warnings.txt";
$main::DETAILS_EXTN = "_Details.txt";
$main::REPORT_EXTN = "_Report.txt";
################################################################################
#
# SECTION 2: Command line processing
#
################################################################################
################################################################################
# start the translation
################################################################################
	@main::dateTime = localtime();

	my($ignoreBlockStilOrg);
	my($lineCounterForStilOrg);
	my($headerRemoved);
        my($argv_count);
	$headerRemoved = 0;
	$ignoreBlockStilOrg = 0;
	$lineCounterForStilOrg = 0;

	# count command line parameters (if any)
	foreach (@ARGV) {
		$main::inputParameters++;
	}

	# if no command line parameters then default to current directory
	if ($main::inputParameters == 0) {
		@ARGV = (".");
	}

	# check if any options are specified
	if ("$ARGV[0]" eq "-h") {
		print ("To use the translator type:-\n");
		print ("\tSTILtoXML -option\n");
		print ("\t\tor\n");
		print ("\tSTILtoXML <directory>\n");
		print ("\t\tor\n");
		print ("\tSTILtoXML -option <directory>\n");
		print ("Current options are:-\n");
		print ("\t-1450.X To specify 1450.X format source (all types, the default)\n");
		print ("\t-1450.1 To specify 1450.1 format source\n");
		print ("\t-1450.3 To specify 1450.3 format source\n");
		print ("\t-h To see this message\n");
		print ("\t-v To show the script version\n");
		print ("\t-OPT_DETAILS.x : where x is 0 or 1 to create the correspoding report.\n");
		print ("\t-OPT_NAMEMAPS.x : where x is 0 or 1 to create the correspoding report.\n");
		print ("\t-OPT_SIGNALGROUPS.x : where x is 0 or 1 to create the correspoding report.\n");
		print ("\t-OPT_SIGNALS.x : where x is 0 or 1 to create the correspoding report.\n");
		print ("\t-OPT_SUMMARY.x : where x is 0 or 1 to create the correspoding report.\n");
		print ("\t-OPT_TIMING.x : where x is 0 or 1 to create the correspoding report.\n");
		print ("\t-OPT_WARNING.x : where x is 0 or 1 to create the correspoding report.\n");
		print ("\t-OPT_EQUATIONS.x : where x is 0 or 1 to create the correspoding report.\n");
		print ("\t-OPT_LHX.x : where x is 0 or 1 to create the correspoding report.\n");
		exit(0);
	}

	# state which version of the script this represents
	if ("$ARGV[0]" eq "-v") {
		print ("Script version ($main::SCRIPT_VERSION), (C) 2007 Credence Systems Inc.\n");
		exit(0);
	}

	# check which variation of syntax is to be expected
	if ("$ARGV[0]" eq "-1450.X") {
		$main::stilSyntax = $main::STIL_TYPE_X;
		if ($main::inputParameters == 2) {
			$main::stilDirectory = $ARGV[1];
		}
	} elsif ("$ARGV[0]" eq "-1450.1") {
		$main::stilSyntax = $main::STIL_TYPE_1;
		if ($main::inputParameters == 2) {
			$main::stilDirectory = $ARGV[1];
		}
	} elsif ("$ARGV[0]" eq "-1450.3") {
		$main::stilSyntax = $main::STIL_TYPE_3;
		if ($main::inputParameters == 2) {
			$main::stilDirectory = $ARGV[1];
		}		
	} else {
		if($ARGV[0] =~ /-OPT/){
			$main::stilSyntax = $main::STIL_TYPE_X;
			$main::stilDirectory = ".";
		}
		else
		{
		# use directory name from command line, only one can be processed
		$main::stilSyntax = $main::STIL_TYPE_X;
		$main::stilDirectory = $ARGV[0];
		}
	}
	
        # //scan all the options
        for($argv_count=0; $argv_count < $#ARGV+1;$argv_count++)
        {
                if ("$ARGV[$argv_count]" eq "-OPT_EQUATIONS.0") {
                        $main::OPT_EQUATIONS = 0;		
                } elsif ("$ARGV[$argv_count]" eq "-OPT_DETAILS.1") {
                        $main::OPT_DETAILS = 1;
                } elsif ("$ARGV[$argv_count]" eq "-OPT_NAMEMAPS.1") {
                        $main::OPT_NAMEMAPS = 1;
                } elsif ("$ARGV[$argv_count]" eq "-OPT_REPORT.1") {
                        $main::OPT_REPORT = 1;
                } elsif ("$ARGV[$argv_count]" eq "-OPT_SIGNALGROUPS.0") {
                        $main::OPT_SIGNALGROUPS = 0;
                } elsif ("$ARGV[$argv_count]" eq "-OPT_SIGNALS.1") {
                        $main::OPT_SIGNALS = 1;
                } elsif ("$ARGV[$argv_count]" eq "-OPT_SUMMARY.1") {
                        $main::OPT_SUMMARY = 1;
                } elsif ("$ARGV[$argv_count]" eq "-OPT_TIMING.0") {
                        $main::OPT_TIMING = 0;
                } elsif ("$ARGV[$argv_count]" eq "-OPT_WARNING.0") {
                        $main::OPT_WARNING = 0;
                } elsif ("$ARGV[$argv_count]" eq "-OPT_LHX.0") {
                        $main::OPT_LHX = 0;
                }
        }
	# print start message to command line
	printf("Translation of STIL to XML, Script version ($main::SCRIPT_VERSION), (C) 2007 Credence Systems Inc.\n");
	printf("Note: Special filter added.\n");
	printf("Starting translation at: %02d:%02d:%02d\n", $main::dateTime[2], $main::dateTime[1], $main::dateTime[0]);

	# check that there are no additional command line parameters
	if ($main::inputParameters > 2) {
		print ("Only processing directory <$main::stilDirectory>\n");
	}

	# attempt to change directory location to match parameter
	if (chdir("$main::stilDirectory")) {
		# rename current STIL to STIL_ORG FILES
                @main::fileCountForStilOrg = 0;
                @main::fileListStilOrg = glob("*.stil");
                foreach(@main::fileListStilOrg){
			my($newFileName);
			$newFileName = $_;
			$newFileName =~ s/.stil$/.stil\_org/;
			# print "ren $_ $newFileName";
			system "ren $_ $newFileName\n";
		}
		#exit(1);
		# search for all STIL_ORG files present
		@main::fileListStilOrg = "";
                @main::fileCountForStilOrg = 0;
                @main::fileListStilOrg = glob("*.stil_org");
                foreach(@main::fileListStilOrg){
			s/\t/ /g;
			s/\s+/ /g;
			s/^\n//g;
			$main::inputFileForStilOrg = $_;
# modify the file name from "out.stil_org" to "atpg_for_XML.stil"
                        if( /out.stil\_org/)
                        {
                                $main::outputFileForStilOrg = "atpg\_for\_XML.stil";
                        }elsif( $_ =~ /(\w+)\_2\.stil\_org/) {
                                $main::outputFileForStilOrg = $1 . "\_for\_XML.stil";
                        }elsif( $_ =~ /(\S+)\.stil\_org/) {
				$main::outputFileForStilOrg = $1 . "\_for_XML.stil";
				# print "FILE: $main::outputFileForStilOrg\n";
			}
			$lineCounterForStilOrg = 0;
			$main::fileCountForOrgStil++;
			#print "FILE: $main::inputFileForStilOrg\n";
			open(INPUT, "<$main::inputFileForStilOrg") or die("$!, stopped");
			#print "FILE: $main::inputFileForStilOrg\n";
			#print "FILE: $main::inputFileForStilOrg\n";
			#print "FILE: $main::outputFileForStilOrg\n";
			open(OUTPUT, ">$main::outputFileForStilOrg") or die("$!, stopped");				@main::fileCountForStilOrg=0;
			while (<INPUT>) {
				if( /^STIL\s+1.0;/){
					$lineCounterForStilOrg=5;
				}				
				$lineCounterForStilOrg++;
				
				s/\t/ /g;
				if($lineCounterForStilOrg < 5){
					if(/STIL 1/) {
						chomp($_);
						$headerRemoved = 11; # FLAG FIRST LINE OF BLOCK
					}
					elsif(/Design D22/ && $headerRemoved == 11){
						chomp($_);
						$_ = "";
						$headerRemoved = 22; # FLAG SECOND LINE OF BLOCK
					} elsif( /^}/ && $headerRemoved == 22){
						chomp($_);
						$_ = "";
						$headerRemoved  = 1; # FLAG THIRD LINE OF BLOCK
						print OUTPUT "STIL 1.0;\n";						
					}
				}elsif(/Environment \"verilog\"/){
						$ignoreBlockStilOrg = ignore_STIL_block_content($_, "verilog");#ignore block}
				}elsif (/Environment \"balls\"/ ) {
					$ignoreBlockStilOrg = ignore_STIL_block_content($_, "balls");#ignore block}
				}elsif (/Environment \"bumps\"/ ) {
					$ignoreBlockStilOrg = ignore_STIL_block_content($_, "bumps");#ignore block}
# NEED TO BE PROCESSED NOW on VERSION o	// }elsif (/Environment \"Default\"/ ) {
# NEED TO BE PROCESSED NOW on VERSION o	//	$ignoreBlockStilOrg = ignore_STIL_block_content($_, "Default");#ignore block}
				}elsif (/^UserKeywords/ ) {
                                        next;
				}elsif (/ScanStructures/ ) {
					$ignoreBlockStilOrg = ignore_STIL_block_content($_, "ScanStructures");#ignore block}
				}elsif (/^PatternBurst/ ) {
					while (<INPUT>){};
					next;
				}else{
					if( $_ =~ /\S/){
						print OUTPUT $_;
					}					
				}
			}
			print "Done processing 'ORG' file : $main::inputFileForStilOrg.\n";
			close(INPUT) or warn("$!, warning");
			close(OUTPUT) or warn("$!, warning");
 #                       $main::outputFileForStilOrg = 
                }
		# search for all STIL files present
		$main::fileCount = 0;
		@main::fileList = glob("*.stil");

		# now process each file found
		foreach (@main::fileList) {
			# keep a count of files processed
			$main::fileCount++;

			# determine next input file name
			$main::inputFile = $_;
                        $main::OPT_LHX = 1;
#                        if($main::inputFile =~ /atpg/){
#                               $main::OPT_ONETIMEDOMAIN = 1;
#                              $main::OPT_LHX = 1;
#                       }
#                       if($main::inputFile =~ /mbist/){
#                           $main::OPT_ONETIMEDOMAIN = 0;
#                                $main::OPT_LHX = 1;
#                       }


			# create output file identifier (remove file extension)
			s/\.stil//;
			$main::outputName = $_;

			# generate DETAILS file name and open file
			$main::detailsFile = $main::outputName . $main::DETAILS_EXTN;
			open(DETAILS, ">$main::detailsFile") or die("$!, stopped");

			# output header details to DETAILS file
			print DETAILS ($main::SEPARATOR);
			print DETAILS ("Start of details for STIL file: $main::inputFile\n");
			print DETAILS ($main::SEPARATOR);

			# generate WARNINGS file name and open file
			$main::warningsFile = $main::outputName . $main::WARNINGS_EXTN;
			open(WARNINGS, ">$main::warningsFile") or die("$!, stopped");

			# output header details to WARNINGS file
			print WARNINGS ($main::SEPARATOR);
			print WARNINGS ("Start of warnings for STIL file: $main::inputFile\n");
			print WARNINGS ($main::SEPARATOR);

			# open the STIL input file
			open(INPUT, "<$main::inputFile") or die("$!, stopped");

			# read the STIL input file
			import_source_files();

			# close the STIL input file
			close(INPUT) or warn("$!, warning");

			# output trailer details to WARNINGS file
			print WARNINGS ($main::SEPARATOR);
			print WARNINGS ("End of warnings for STIL file: $main::inputFile\n");
			print WARNINGS ($main::SEPARATOR);

			# close the WARNINGS file being used
			close(WARNINGS) or warn("$!, warning");

			# generate REPORT file name and open file
			$main::reportFile = $main::outputName . $main::REPORT_EXTN;
			open(REPORT, ">$main::reportFile") or die("$!, stopped");

			# output header details to REPORT file
			print REPORT ($main::SEPARATOR);
			print REPORT ("Start of report for STIL file: $main::inputFile\n");
			print REPORT ($main::SEPARATOR);

			# create the XML output files
			export_XML_files();

			# output trailer details to REPORT file
			print REPORT ($main::SEPARATOR);
			print REPORT ("End of report for STIL file: $main::inputFile\n");
			print REPORT ($main::SEPARATOR);

			# close the REPORT file being used
			close(REPORT) or warn("$!, warning");

			if($main::OPT_SUMMARY == 1)
			{
				# generate SUMMARY file name and open file
				$main::summaryFile = $main::outputName . $main::SUMMARY_EXTN;
				open(SUMMARY, ">$main::summaryFile") or die("$!, stopped");
	
				# write summary information
				write_summary();
	
				# close the SUMMARY file being used
				close(SUMMARY) or warn("$!, warning");
			}
			# output trailer details to DETAILS file
			print DETAILS ($main::SEPARATOR);
			print DETAILS ("End of details for STIL file: $main::inputFile\n");
			print DETAILS ($main::SEPARATOR);

			# close the DETAILS file being used
			close(DETAILS) or warn("$!, warning");

			# processing is complete, tidy ready for another file
                        if($main::OPT_DETAILS == 0){
                                #delete the DETAILS FILE
                                #print "del $main::detailsFile\n";
                                system "del $main::detailsFile";
                        }
                                
                        if($main::OPT_REPORT == 0){
                                #delete the REPORT FILE
                                #print "del $main::reportFile\n" ;
                                system "del $main::reportFile" ;                                
                        }
                        if($main::OPT_WARNING == 0){
                                my($lineCounter);
                                $lineCounter=0;
                                #if warnings file has less than 7 lines delete the WARNING FILE
                                open(INPUT, "<$main::warningsFile") or die("$!, stopped");
                                while(<INPUT>){
                                        $_ =~ s/\s+//g;
                                        if(length($_) > 1){$lineCounter++;}
                                }
                                close(INPUT) or warn("$!, warning");
                                if( $lineCounter < 7){
                                        #print "del $main::warningsFile\n" ;
                                        system "del $main::warningsFile" ;}
                        }
                        
			reset_all_global_data();
			print ("Done processing file <$main::stilDirectory/$main::inputFile>\n");
		}

		# check that there were files to process
		if ($main::fileCount == 0) {
			print ("Selected directory empty <$main::stilDirectory>\n");
		}
	} else {
		print ("No such directory <$main::stilDirectory>\n");
	}
	# print finish message to command line
	@main::dateTime = localtime();
	printf("Finished translation at: %02d:%02d:%02d\n", $main::dateTime[2], $main::dateTime[1], $main::dateTime[0]);
	exit(0);
################################################################################
# initialise all global data
################################################################################
sub reset_all_global_data {

	@main::signalsList = ();
	$main::signalsCount = 0;
	@main::signalGroupsList = ();
	$main::signalGroupsCount = 0;
	@main::timingList = ();
	$main::timingCount = 0;
        $main::specCount = 0;
        $main::specStringCount = 0;
        $main::specStringList[2048] = ();
        $main::timingSignalClonedStringList[2048] = ();
#
	@main::xxxList = ();
	$main::xxxCount = 0;
	@main::yyyList = ();
	$main::yyyCount = 0;
#
	$main::headerCount = 0;
	$main::includeCount = 0;
	$main::patternBurstCount = 0;
	$main::patternExecCount = 0;
	$main::patternCount = 0;
	$main::scanStructuresCount = 0;
	$main::proceduresCount = 0;
	$main::macroDefsCount = 0;
	$main::stilCount = 0;
#
	@main::globalBlockArray = ();
	@main::globalSegmentList = ();
	$main::globalSegmentCount = 0;
	@main::globalSignalList = ();
	$main::globalSignalCount = 0;
        $main::localPreviousBlkName= "";
        $main::localPtrnBlkName= "";
        $main::localPtrnBlkEntry= "";
        %main::listMultiSingleTime =();
}
################################################################################
#
# SECTION 3: Source file import
#
################################################################################
################################################################################
# import STIL blocks
################################################################################
sub import_source_files {
	# local variables
	my(@itemList);
	my($blockRef);
	my($ignoreBlock);

	# keep reading input lines until end of file
	while (<INPUT>) {
		# check content of line and process accordingly
		if ($_ eq "\n") {
			# simply ignore any newlines and get the next line
			next;
		} elsif (m/^Signals/) {
			# Signal block found in input file
			$blockRef = ImportSignalsBlock->new(
				blockName => "the_one_and_only",
				blockContent => "",
				signalList => [],
				signalCount => 0);
			$main::signalsList[$main::signalsCount] = $blockRef;

			# process current block elements
#print ("Calling import_STIL_block_content with: $_\n");
			$blockRef->{'blockContent'} = import_STIL_block_content($_, "Signals");

			if ($blockRef->{'blockContent'} eq "") {
				print("Error importing Signals block\n");
				next;
			}
			$main::signalsCount++;

			# extract imported details, checking which syntax variation to expect
			if ($main::stilSyntax == $main::STIL_TYPE_X) {
				process_STIL_X_signals_block($blockRef);
			} elsif ($main::stilSyntax == $main::STIL_TYPE_1) {
				process_STIL_1_signals_block($blockRef);
			} elsif ($main::stilSyntax == $main::STIL_TYPE_3) {
				process_STIL_3_signals_block($blockRef);
			} else {
				print("Error unknown syntax type: $main::stilSyntax\n");
				next;
			}
		} elsif (m/^SignalGroups/) {
			# SignalGroups block found in input file
			$blockRef = ImportSignalGroupsBlock->new(
				blockName => "",
				blockContent => "",
				groupList => [],
				groupCount => 0);
			$main::signalGroupsList[$main::signalGroupsCount] = $blockRef;

			# process current block elements
#print ("Calling import_STIL_block_content with: $_\n");
			$blockRef->{'blockContent'} = import_STIL_block_content($_, "SignalGroups");

			if ($blockRef->{'blockContent'} eq "") {
				print("Error importing SignalGroups block\n");
				next;
			}
			$main::signalGroupsCount++;

			# extract imported details, checking which syntax variation to expect
			if ($main::stilSyntax == $main::STIL_TYPE_X) {
				process_STIL_X_signal_groups_block($blockRef);
			} elsif ($main::stilSyntax == $main::STIL_TYPE_1) {
				process_STIL_1_signal_groups_block($blockRef);
			} elsif ($main::stilSyntax == $main::STIL_TYPE_3) {
				process_STIL_3_signal_groups_block($blockRef);
			} else {
				print("Error unknown syntax type: $main::stilSyntax\n");
				next;
			}
		} elsif (m/^Timing/) {
			# Timing block found in input file
			$blockRef = ImportTimingBlock->new(
				blockName => "",
				blockContent => "",
				signalGroupsName => "",
				waveformTableList => [],
				waveformTableCount => 0);
			$main::timingList[$main::timingCount] = $blockRef;

			# process current block elements
#print ("Calling import_STIL_block_content with: $_\n");
			$blockRef->{'blockContent'} = import_STIL_block_content($_, "Timing");

			if ($blockRef->{'blockContent'} eq "") {
				print("Error importing Timing block\n");
				next;
			}
			$main::timingCount++;

			# extract imported details, checking which syntax variation to expect
			if ($main::stilSyntax == $main::STIL_TYPE_X) {
				process_STIL_X_timing_block($blockRef);
			} elsif ($main::stilSyntax == $main::STIL_TYPE_1) {
				process_STIL_1_timing_block($blockRef);
			} elsif ($main::stilSyntax == $main::STIL_TYPE_3) {
				process_STIL_3_timing_block($blockRef);
			} else {
				print("Error unknown syntax type: $main::stilSyntax\n");
				next;
			}
		} elsif (m/^Spec/){
			# Spec/Equation block found in input file
			$blockRef = ImportSpecBlock->new(
				blockName => "",
				blockContent => "",
				signalGroupsName => "",
				waveformTableList => [],
				waveformTableCount => 0);
			$main::timingList[$main::timingCount] = $blockRef;

			# process current block elements
#print ("Calling import_STIL_block_content with: $_\n");
			$blockRef->{'blockContent'} = import_STIL_block_content($_, "Timing");

			if ($blockRef->{'blockContent'} eq "") {
				print("Error importing Timing block\n");
				next;
			}
			$main::specCount++;
			
			process_STIL_X_spec_block($blockRef);
                } elsif (m/^Environment\s\"Default"/){
                        # Spec/Equation block found in input file
                        $blockRef = ImportSpecBlock->new(
                                blockName => "",
                                blockContent => "",
                                signalGroupsName => "",
                                waveformTableList => [],
                                waveformTableCount => 0);
                        $main::timingList[$main::timingCount] = $blockRef;

                        # process current block elements
                        #print ("Calling import_STIL_block_content with: $_\n");
                        $blockRef->{'blockContent'} = import_STIL_block_content($_, "Default");

                        if ($blockRef->{'blockContent'} eq "") {
                                print("Error importing Environment block\n");
                                next;
                        }
                        $main::specCount++;

                        process_STIL_X_envDefault_block($blockRef);
                }
		elsif (m/^Header/) {
			# found "Header" in input file (ignore)
			$ignoreBlock = ignore_STIL_block_content($_, "Header");
			$main::headerCount++;
		} elsif (m/^Include/) {
			# found "Include" in input file (ignore)
			$ignoreBlock = ignore_STIL_block_content($_, "Include");
			$main::includeCount++;
		} elsif (m/^PatternBurst/) {
			# found "PatternBurst" in input file (ignore)
			$ignoreBlock = ignore_STIL_block_content($_, "PatternBurst");
			$main::patternBurstCount++;
		} elsif (m/^PatternExec/) {
			# found "PatternExec" in input file (ignore)
			$ignoreBlock = ignore_STIL_block_content($_, "PatternExec");
			$main::patternExecCount++;
		} elsif (m/^Pattern/) {
			# found "Pattern" in input file (ignore)
			$ignoreBlock = ignore_STIL_block_content($_, "Pattern");
			$main::patternCount++;
		} elsif (m/^ScanStructures/) {
			# found "ScanStructures" in input file (ignore)
			$ignoreBlock = ignore_STIL_block_content($_, "ScanStructures");
			$main::scanStructuresCount++;
		} elsif (m/^Procedures/) {
			# found "Procedures" in input file (ignore)
			$ignoreBlock = ignore_STIL_block_content($_, "Procedures");
			$main::proceduresCount++;
		} elsif (m/^MacroDefs/) {
			# found "MacroDefs" in input file (ignore)
			$ignoreBlock = ignore_STIL_block_content($_, "MacroDefs");
			$main::macroDefsCount++;
		} elsif (m/^STIL/) {
			# found "STIL" in input file (ignore)
#			$ignoreBlock = ignore_STIL_block_content($_, "STIL");
			$main::stilCount++;
                } elsif (m/^UserKeywords/) {
			$main::stilCount++;
                } else {
			# nothing we recognise, print the line "$_" and line number "$."
			chomp($_);
			print WARNINGS ("cannot process STIL statement [$_] on line $.\n");
		}
	}
}
################################################################################
# STIL block import function
################################################################################
sub import_STIL_block_content {
	# assemble the contents of the block into a single string
	# local variables
	my($subBlock) = "";
	my($subBlockName) = "";
	my($braceCount) = 0;
	my($commentIndex);
	my($a);
	my($b);
	my($c);
	my($newBlock);

	# assign parameters
	$_ = $_[0];
	$subBlockName = $_[1];

	# remove any newlines from first line
	chomp($_);

	# check that we have an opening brace on the line
	if (!(m/\{/)) {
		$subBlock = $subBlock . $_;
		# get another line of input
		while (<INPUT>) {
			chomp($_);
			# make sure we have a starting brace
			if (m/\{/) {
				last;
			}
			# remove any comments from main text
			$commentIndex = index($_, "\/\/", 0);
			if ($commentIndex == -1) {
				# okay to use the whole string
				$subBlock = $subBlock . $_;
			} else {
				# need to remove the comment part
				$subBlock = $subBlock . substr($_, 0, $commentIndex);
			}
		}
	}

	# check for braces
	if (m/\{/) {
		$braceCount += tr/\{//;
	}
	if (m/\}/) {
		$braceCount -= tr/\}//;
	}

	# check for single line statements
	$subBlock = $subBlock . $_;
print DETAILS ("1. We have initially read: $subBlock\n");
	if ($braceCount == 0) {
		# check for any block comments and remove them
		$newBlock = "";
		$_ = $subBlock;
		$a = -1;
		$b = -1;
		$a = index($_, "/*", 0);
		$b = index($_, "*/", 0);
		$c = 0;
#print ("first a is: $a and b is: $b\n");
		while (($a != -1) && ($b != -1)) {
			$newBlock = $newBlock . substr($_, $c, ($a - $c));
			$c = ($b + 2);
			$a = index($_, "/*", ($b + 2));
			$b = index($_, "*/", ($b + 2));
#print ("next a is: $a and b is: $b\n");
		}
		$newBlock = $newBlock . substr($_, $c);
		return($newBlock);
	}

	# keep reading input lines until end of sub-block (matching "{" and "}")
	while (<INPUT>) {
print DETAILS ("2. We have now read: $_\n");
		# check content of line and process accordingly
		chomp($_);
		if ($_ eq "") {
			# simply ignore any newlines and get the next line
			next;
		} else {
			# remove any comments from main text
			$commentIndex = index($_, "\/\/", 0);
			if ($commentIndex == -1) {
				# okay to use the whole string
				$subBlock = $subBlock . $_;
			} else {
				# need to remove the comment part
				$subBlock = $subBlock . substr($_, 0, $commentIndex);
			}
		}

		# check for braces
		if (m/\{/) {
			$braceCount += tr/\{//;
		}
		if (m/\}/) {
			$braceCount -= tr/\}//;
		}

		# nothing more to do in this block
		if ($braceCount == 0) {
			# check for any block comments and remove them
			$newBlock = "";
			$_ = $subBlock;
			$a = -1;
			$b = -1;
			$a = index($_, "/*", 0);
			$b = index($_, "*/", 0);
			$c = 0;
#print ("first a is: $a and b is: $b\n");
			while (($a != -1) && ($b != -1)) {
				$newBlock = $newBlock . substr($_, $c, ($a - $c));
				$c = ($b + 2);
				$a = index($_, "/*", ($b + 2));
				$b = index($_, "*/", ($b + 2));
#print ("next a is: $a and b is: $b\n");
			}
			$newBlock = $newBlock . substr($_, $c);
print DETAILS ("3. We are now returning: $subBlock\n");
			return($newBlock);
		}
	}

	# end of block not found
	print WARNINGS ("STIL block $subBlockName incomplete\n");
	return("");
}
################################################################################
# STIL block ignore function
################################################################################
sub ignore_STIL_block_content {
	# assemble the contents of the block into a single string
	# local variables
	my($subBlock) = "";
	my($subBlockName) = "";
	my($braceCount) = 0;

	# assign parameters
	$_ = $_[0];
	$subBlockName = $_[1];

	# remove any newlines from first line
	chomp($_);

	# check that we have an opening brace on the line
	if (!(m/\{/)) {
		$subBlock = $subBlock . $_;
		# get another line of input
		while (<INPUT>) {
			chomp($_);
			# make sure we have a starting brace
			if (m/\{/) {
				last;
			}
			$subBlock = $subBlock . $_;
		}
	}

	# check for braces
	if (m/\{/) {
		$braceCount += tr/\{//;
	}
	if (m/\}/) {
		$braceCount -= tr/\}//;
	}

	# check for single line statements
	$subBlock = $subBlock . $_;
#print DETAILS ("1. We have initially read: $_\n");
	if ($braceCount == 0) {
		return($subBlock);
	}

	# keep reading input lines until end of sub-block (matching "{" and "}")
	while (<INPUT>) {
#print DETAILS ("2. We have now read: $_\n");
		# check content of line and process accordingly
		chomp($_);
		if ($_ eq "") {
			# simply ignore any newlines and get the next line
			next;
		} else {
#			$subBlock = $subBlock . $_;
		}

		# check for braces
		if (m/\{/) {
			$braceCount += tr/\{//;
		}
		if (m/\}/) {
			$braceCount -= tr/\}//;
		}

		# nothing more to do in this block
		if ($braceCount == 0) {
#print DETAILS ("3. We are now returning: $subBlock\n");
			return($subBlock);
		}
	}

	# end of block not found
	print WARNINGS ("STIL block $subBlockName incomplete\n");
	return("");
}
################################################################################
#
# SECTION 4: Source file processing
#
################################################################################
################################################################################
# process STIL Signals blocks
################################################################################
sub process_STIL_X_signals_block {
	# local variables
	my($signalsBlkRef);
	my($headText);
	my($mainText);
	my(@splitString);
	my(@valuePair);
	my($subBlkRef);
	my($firstLoop);

	# assign parameters
	$signalsBlkRef = $_[0];
	$_ = $signalsBlkRef->{'blockContent'};

	# firstly normalise any whitespace characters
	s/\t/ /g;

	# separate head from main text
	@splitString = split('{', $_, 2);
	$headText = $splitString[0];
	$mainText = $splitString[1];

	# assign block name
	@valuePair = split(' ', $headText, -1);
	if (@valuePair == 2) {
		$_ = $valuePair[1];
		s/"//g;
		$signalsBlkRef->{'blockName'} = $_;
	}

	# remove unnecessary elements from block
	$_ = $mainText;
	s/^{//; # first brace
	s/}$//; # last brace
	s/;$//; # last semicolon
	s/"//g; # all double quotes
	s/{//g; # any opening brace
	s/}//g; # any closing brace
#print ("modified string is: $_\n");

	# create a list of name/type pairs
	@splitString = split(';', $_, -1);
	for ($firstLoop = 0; $firstLoop < @splitString; $firstLoop++) {
		# make sure next string contains a valid type (In, Out, InOut, Supply or Pseudo)
		$_ = $splitString[$firstLoop];
		if ((m/$main::IN_TYPE/) || (m/$main::OUT_TYPE/) || (m/$main::INOUT_TYPE/) || (m/$main::SUPPLY_TYPE/) || (m/$main::PSEUDO_TYPE/)) {
			# extract name and type into separate values
			@valuePair = split(' ', $splitString[$firstLoop], -1);
			$subBlkRef = ExportSignalsBlock->new(
				Name => $valuePair[0],
				Type => $valuePair[1]
			);
#print ($subBlkRef->list());
			# add next pair structure to the list
			$signalsBlkRef->{'signalList'}[$signalsBlkRef->{'signalCount'}] = $subBlkRef;
			$signalsBlkRef->{'signalCount'} = $signalsBlkRef->{'signalCount'} + 1;
		} else {
			# could save the name/type if it is a name/type combination at all?
#			@valuePair = split(' ', $splitString[$firstLoop], -1);
#			$subBlkRef = ExportSignalsBlock->new(
#				Name => $valuePair[0],
#				Type => $main::UNRECOGNISED
#			);
#print ("unrecognised signal text: $_\n");
		}
	}
}
sub process_STIL_1_signals_block {
	print("No enforcement of STIL 1450.1 signals at this time\n");
}
sub process_STIL_3_signals_block {
	print("No enforcement of STIL 1450.3 signals at this time\n");
}
################################################################################
# process STIL SignalGroups blocks
################################################################################
sub process_STIL_X_signal_groups_block {
	# local variables
	my($signalGroupsBlkRef);
	my($headText);
	my($mainText);
	my(@splitString);
	my(@valuePair);
	my(@valueList);
	my(@valueItem);
	my($subBlkRef);
	my($firstLoop);
	my($secondLoop);

	# assign parameters
	$signalGroupsBlkRef = $_[0];
	$_ = $signalGroupsBlkRef->{'blockContent'};

	# firstly normalise any whitespace characters
	s/\t/ /g;

	# separate head from main text
	@splitString = split('{', $_, 2);
	$headText = $splitString[0];
	$mainText = $splitString[1];

	# assign block name
	$_ = $headText;
	s/ /#/;
	s/ //g;
	@valuePair = split('#', $_, -1);
	if (@valuePair == 2) {
		$_ = $valuePair[1];
		s/"//g;
		$signalGroupsBlkRef->{'blockName'} = $_;
	}

	# remove unnecessary elements from block
	$_ = $mainText;
	s/^{//; # first brace
	s/}$//; # last brace
	s/;$//; # last semicolon
	s/'//g; # all single quotes
	s/ //g; # any spaces
#print ("modified string is: $_\n");

	# create a list of name/list pairs
	@splitString = split(';', $_, -1);
	for ($firstLoop = 0; $firstLoop < @splitString; $firstLoop++) {
		# make sure we have a <group = "item"+"item"> construct
		$_ = $splitString[$firstLoop];
		if (m/=/) {
			# extract name and list into separate values
			@valuePair = split('=', $splitString[$firstLoop], -1);

			# extract the required item
			$_ = $valuePair[0];
			s/"//g; # the double quotes
			s/}//g; # any closing brace
			$subBlkRef = ExportSignalGroupsBlock->new(
				Name => $_,
				List => [],
				Count => 0
			);

			# now process the signal list
			@valueList = split('\+', $valuePair[1], -1);
			for ($secondLoop = 0; $secondLoop < @valueList; $secondLoop++) {
				# extract the required item
				$_ = $valueList[$secondLoop];
				s/"//; # first double quote

				# add next signal name to the list
				if (m/"/) {
					@valueItem = split('\"', $_, 2);
					$subBlkRef->{'List'}[$subBlkRef->{'Count'}] = $valueItem[0];
				} elsif (m/{/) {
					@valueItem = split('\{', $_, 2);
					$subBlkRef->{'List'}[$subBlkRef->{'Count'}] = $valueItem[0];
				} else {
					$subBlkRef->{'List'}[$subBlkRef->{'Count'}] = $_;
				}
#print("Item is: " . $subBlkRef->{'List'}[$subBlkRef->{'Count'}] . "\n");

				# update the signal count in the list
				$subBlkRef->{'Count'} = $subBlkRef->{'Count'} + 1;
			}
#print ($subBlkRef->list());
			# add next group structure to the list
			$signalGroupsBlkRef->{'groupList'}[$signalGroupsBlkRef->{'groupCount'}] = $subBlkRef;
			$signalGroupsBlkRef->{'groupCount'} = $signalGroupsBlkRef->{'groupCount'} + 1;
		}
	}
}
sub process_STIL_1_signal_groups_block {
	print("No enforcement of STIL 1450.1 signal groups at this time\n");
}
sub process_STIL_3_signal_groups_block {
	print("No enforcement of STIL 1450.3 signal groups at this time\n");
}
################################################################################
# process STIL Timing blocks
################################################################################
sub process_STIL_X_timing_block {
	# local variables
	my($timingBlkRef);
	my($headText);
	my($mainText);
	my(@splitString);
	my(@valuePair);
	my($nameString);
	my($nameIndex);
	my($wftString);
	my($subBlkRef);
	my($firstLoop);

	# assign parameters
	$timingBlkRef = $_[0];
	$_ = $timingBlkRef->{'blockContent'};

	# firstly normalise any whitespace characters
	s/\t/ /g;

	# separate Timing block details from main text
	@splitString = split('{', $_, 2);
	$headText = $splitString[0];
	$mainText = $splitString[1];
#print("Head is : $headText\n");
	# assign block name
	$_ = $headText;
	s/ /#/;
	s/ //g;
	@valuePair = split('#', $_, -1);
	if (@valuePair == 2) {
		$_ = $valuePair[1];
		s/"//g;
		$timingBlkRef->{'blockName'} = $_;
	}

	# remaining text contains waveform table details
	$_ = $mainText;
	s/WaveformTable//; # remove first reference
	s/WaveformTable/#/g; # separate all instances

	# process each waveformTable block found
	@splitString = split('#', $_, -1);
	for ($firstLoop = 0; $firstLoop < @splitString; $firstLoop++) {
		# check for optional SignalGroups keyword (should only affect first pass)
		$_ = $splitString[$firstLoop];
		if (m/SignalGroups/) {
			# processs text to extract SignalsGroups and WaveformTable
			$nameIndex = index($_, "\;", 0);
			# extract the SignalGroups name section 
			$nameString = substr($_, 0, ($nameIndex + 1));
			# save remaining text for WaveformTable processing
			$wftString = substr($_, ($nameIndex + 1));
#print("nameString is: $nameString\n");
#print("wftString is: $wftString\n");

			# process SignalGroups part to extract the name only
			$_ = $nameString;
			s/SignalGroups//;
			s/ //g;
			s/"//g;
			s/\;//;
			$timingBlkRef->{'signalGroupsName'} = $_;
		} else {
			# no SignalGroups present so process whole of text
			$wftString = $_;
		}

		# process each "waveform-table" construct
#print("Next details are : " . $wftString . "\n");
		$subBlkRef = process_STIL_X_waveform_table_block($wftString);

		# add next waveform table name to the list
		$timingBlkRef->{'waveformTableList'}[$timingBlkRef->{'waveformTableCount'}] = $subBlkRef;
		$timingBlkRef->{'waveformTableCount'} = $timingBlkRef->{'waveformTableCount'} + 1;
	}
}
sub process_STIL_1_timing_block {
	print("No enforcement of STIL 1450.1 timing at this time\n");
}
sub process_STIL_3_timing_block {
	print("No enforcement of STIL 1450.3 timing at this time\n");
}

################################################################################
# process STIL Timing blocks
################################################################################
sub process_STIL_X_envDefault_block {
   # local variables
#   my($envirName);
   my($localNameMapName);
   my($localSignalGrpName);
   my($countWaveFrmTbls);
#   my($localPtrnBlkName);
	my($domainCountRep);
   my($continueSearch);
   my($envirBlkRef);
   my($specNName);
   my($categoryName);
   my($ignoreBlockEnvOrg);
   my($findBrck);
   my($key);
   my($keyCount);
   my($keyMerge);
   my($checkMultiple);
   my($checkMultipleCopy);
   my($argument1);
   my($argument2);
   my($argument3);
   my($argument4);         
   my($lenTempVal);
   $lenTempVal = 120;
   %main::listMultiSingleTime = ();
   $keyCount = 0;
   # assign parameters
   $countWaveFrmTbls = 0;
   $continueSearch = 1;
   $domainCountRep = 0;
   $envirBlkRef = $_[0];
   $main::OPT_ONETIMEDOMAIN = 1;
   $main::OPT_LHX = 1;
   
   $_ = $envirBlkRef->{'blockContent'};
   # firstly normalise any whitespace characters
   s/\t/ /g;
   #s/ //g;

      print DETAILS ("Environment Block checking for Default.\n");
      if(/Environment\W+"Default"/)  # MATCHES 'Spec' block keywork
      {
         s/{/ /;
         s/'//g;
         s/\t//g;
         s/\s+/ /g;
         #s/{/ /g;
         s/Environment//;
         s/"Default"//;
         s/{//;
        while($continueSearch == 1)
        {
##           s/\s//;
           s/\s+/ /g;
	       s/\s+/ /g;
           print DETAILS ("Environment Block MAIN: $_.\n");
           if(/^\s+NameMaps\s+("\w+\s*\w+\s*:\s*\w+")/
               || /^\s+NameMaps\s+("\w+\s*\w+\s*")/ ) # MATCHES 'Category' block keywork
           {
             $localNameMapName = $1;
             print DETAILS ("Environment Block checking for localname  $localNameMapName.\n");
             if($localNameMapName =~ /^"Sapphire ports:WFT"/)             
             {
                   s/AllNames//;
                   s/\s+/ /;      
                   s/NameMaps "Sapphire ports:WFT"/ /;
                   s/AllNames/ /; 
                   s/{/ /;
                   s/\s+/ /g;
                   s/"/ /g;
                   s/{/ /;
NEXT_BLOCK:                   
                  $checkMultiple = $_;
                   $checkMultipleCopy = $_;
# DETECT a multi time domain block                   
                   while($checkMultiple =~ /^\s*([\w_]+)\s+([\w_]+)\s*;\n*\s*([\w_]+)\s+([\w_]+)\s*;/)
                   {
					   $argument1 = $1;
					   $argument2 = $2;
					   $argument3 = $3;
					   $argument4 = $4;
                    print DETAILS ("3.Environment Block: Multiple Time Domain: Arguments: $argument1, $argument2, $argument3, $argument4.\n");
#print "PARS ...$argument1...$argument3...\n";

					   if( !($argument1 =~ /$argument3/))
					   {
							$main::OPT_ONETIMEDOMAIN = 0;
					   }
#					   s/^\s*$argument1\s+$argument2\s*;\s*$argument3\s+$argument4\s*;/ /;
					   s/$argument1/ /;
	                   s/\s+/ /;   
	                   $checkMultiple = $_;   

                   }
                   $_=$checkMultipleCopy;

# if THERE IS MTD flag then group together the MTD definitions
                   if(/^\s*([\w_]+)\s+([\w_]+)\s*;/ && $main::OPT_ONETIMEDOMAIN == 1)
                   {
                      $main::localPtrnBlkName = $1;
                      $main::localPtrnBlkEntry = $2;
#print "MULTI: $main::localPtrnBlkName $main::localPtrnBlkEntry\n";
                      $main::OPT_ONETIMEDOMAIN = 1;
                      $main::OPT_LHX = 1;
					  #print "FIRST: $_\n";	
				      s/\s*$main::localPtrnBlkName\s+$main::localPtrnBlkEntry\s*;/ /;					  
                      s/\s*$main::localPtrnBlkName\s+$main::localPtrnBlkEntry\s*,/ /;
# NEED TO MARK THE MULTI TIME DOMAINS WITH A SPECIAL FLAG AND VALUES (Blockname and Entry) TO PROCESS CORRECTLY 
					  $keyMerge = "MULTI+++++" . $main::localPtrnBlkName . "++++" . $main::localPtrnBlkEntry;                     
                      $main::listMultiSingleTime{$keyCount} = $keyMerge;
                      $keyCount = $keyCount + 1;

                      while(/^\s*([\w_]+)\s+([\w_]+)\s*;/ )
                      {
                      $main::localPtrnBlkName = $1;
                      $main::localPtrnBlkEntry = $2;
						s/\s*$main::localPtrnBlkName//;
			
						 s/\s*$main::localPtrnBlkEntry\s*;/ /;				
print DETAILS ("4.Environment Block: Block Name : entry $main::localPtrnBlkName : $main::localPtrnBlkEntry .\n");

						if( $main::localPreviousBlkName =~ $main::localPtrnBlkName ||  
							(length($main::localPreviousBlkName)< 1 && $main::OPT_ONETIMEDOMAIN == 1) )
						{
							$keyMerge = "MULTI+++++" . $main::localPtrnBlkName . "++++" . $main::localPtrnBlkEntry;                     
						}
# THIS CASE IS FOR (MTD)Multi time domain & (MWFT)Multi Waveform Table
						else # THIS CASE IS FOR (MTD)Multi time domain & (MWFT)Multi Waveform Table
						{
							$keyMerge = $main::localPtrnBlkName . "++++" . $main::localPtrnBlkEntry;                     						
						}
						$main::listMultiSingleTime{$keyCount} = $keyMerge;
						$keyCount = $keyCount + 1;
#						  print "FIRST: $_\n";	
						  s/\s+/ /g;
						  $main::localPreviousBlkName = $main::localPtrnBlkName;
                      }                      
                      foreach $key ( sort(keys %main::listMultiSingleTime))
                      {
#						print "WLIST:$key -> $main::listMultiSingleTime{$key}.\n";
print DETAILS ("5.Environment Block: listMultiSingleTime $key -> $main::listMultiSingleTime{$key} .\n");
                      }

					if(/\s*([\w_]+)\s*/)
					{
print DETAILS ("6.Environment Block: NEXT BLOCK $_.\n");
						goto (NEXT_BLOCK);
					}                      
                      return;
                   }
                   else
                   {
					   while(/^\s*([\w_]+)\s+([\w_]+)\s*;/)                   
					   {
						$main::localPtrnBlkName = $1;
						$main::localPtrnBlkEntry = $2;
print DETAILS ("7.Environment Block: SINGLE TIME DOMAINS $main::localPtrnBlkName : $main::localPtrnBlkEntry.\n");

# HERE IS FOR SINGLE TIME DOMAINS
#						print "SINGLE: $main::localPtrnBlkName $main::localPtrnBlkEntry\n";
						s/\s*$main::localPtrnBlkName\s*\s*$main::localPtrnBlkEntry\s*;/ /;
						$keyMerge = $main::localPtrnBlkName . "++++" . $main::localPtrnBlkEntry;                     
						$main::listMultiSingleTime{$keyCount} = $keyMerge;
						$keyCount = $keyCount + 1;
#						print "WHAT2: $_\n";
	                   }
#print "WHAT3: $_\n";

					foreach $key ( keys %main::listMultiSingleTime)
					{
#						print "LIST:$key -> $main::listMultiSingleTime{$key}.\n";
					}                                         
#					print "WHAT5: $_\n";
                    return;
                   }
             }
# NEED TO IGNORE THE "93000 Ports" block 
             elsif($localNameMapName =~ /^"93000 Ports:Standard"/i            
             || $localNameMapName =~ /^"93K Ports:Standard"/i             
             || $localNameMapName =~ /^"93KPorts"/i             
             || $localNameMapName =~ /^"93KPorts:Standard"/i)             
             {
                s/NameMaps\s+$localNameMapName/ /; # Removing Category name
                s/SignalGroups//;
                print DETAILS ("POSSIBLE ERROR E4C inside the Environment \"Default\" Block.\n");
                print DETAILS ("Please, search for $_\n");
                s/{//;
                $findBrck=2;
                while($findBrck > 0)
                {
                print DETAILS ("POSSIBLE ERROR E4D inside the Environment \"Default\" Block.\n");
                print DETAILS ("Please, search for $_\n");
                   if(/^}/)
                   {
                      $findBrck = $findBrck - 1;
                   }
                   elsif (/^{/) {
                      $findBrck = $findBrck + 1;
                   }
                   s/.//;
                }
                s/\s+/ /g;
             }
             else
             {
                print DETAILS ("POSSIBLE ERROR E4B inside the Environment \"Default\" Block.\n");
                print DETAILS ("Please, search for $_\n");
               return;
             }
           }
        } #while
      } # if envir
      return;
}

################################################################################
# process STIL Spec blocks
################################################################################
sub process_STIL_X_spec_block {
	# local variables
	my($specBlkRef);
	my($headText);
	my($mainText);
	my(@splitString);
	my(@splitPeriod);
	my(@valuePair);
	my($nameString);
	my($nameIndex);
	my($periodString);
	my($subBlkRef);
	my($firstLoop);
	my($secondLoop);

	my($specNName);
	my($categoryName);

	# assign parameters
	$specBlkRef = $_[0];
	$_ = $specBlkRef->{'blockContent'};
	# firstly normalise any whitespace characters
	s/\t/ /g;
	s/{//g;
	s/}//g;
	#s/ //g;

	if(/Spec\W+(\w+)/)  # MATCHES 'Spec' block keywork
	{
		$specNName = $1;
		#print "specname:  $specNName \n";
		s/Spec//;
		s/($specNName)//;
		s/{/ /;
		s/"//;
		s/'//g;
		s/\t//g;
		s/\s+/ /g;
		s/{/ /g;
		if(/Category\W+(\w+)/) # MATCHES 'Category' block keywork
		{
			$categoryName = $1;
			#print "categoryName: $categoryName \n" ; # specname:  $specNName \n";
			#print "<?xml version=\"1.0\" encoding=\"UTF-8\" ?>\n";
#			$main::specStringList[$main::specStringCount++]="<?xml version=\"1.0\" encoding=\"UTF-8\" ?>\n";
			#print "<blocks>\n";
#			$main::specStringList[$main::specStringCount++]="<blocks>\n";
			#<Equations name="nvspecs_nominal_eqn">
			#print "\t<Equations name=\"$specNName\_$categoryName\_spec> \n";
			$main::specStringList[$main::specStringCount++]="\t<Equations name=\"$specNName\_$categoryName\_spec\"> \n";
			# print "\nCAT: $categoryName \n";
			# print "WHICH: $_ \n";
			s/Category/ /;   # Removing Category string
			s/($categoryName)/ /; # Removing Category name
			@splitString = split(';', $_, -1);  # SPLITS EACH PERIOD BLOCK
			for ($firstLoop = 0; $firstLoop < @splitString; $firstLoop++) 
			{
				
				$periodString = $splitString[$firstLoop];
		
				@splitPeriod = split('=', $splitString[$firstLoop] ,-1);
		
				for($secondLoop=0; $secondLoop < @splitPeriod; $secondLoop++) # SPLITS ENTRIES INSIDE EACH PERIOD BLOCK
				{
					$splitPeriod[$secondLoop] =~ s/\s//g;
					$splitPeriod[$secondLoop] =~ s/\"//g;
					if(length($splitPeriod[$secondLoop]) > 0)
					{
						if ($secondLoop == 0){
							#<Variable name="jtag_period">
							#print "LOOP $secondLoop.\n";
			#				print "\t\t<Variable name=\"$splitPeriod[$secondLoop]\">\n";
							$main::specStringList[$main::specStringCount++]="\t\t<Variable name=\"$splitPeriod[$secondLoop]\">\n";					
						}
						else{							
			#				print "\t\t\t<Value>\"$splitPeriod[$secondLoop]\"<\\Value>\n";
							$main::specStringList[$main::specStringCount++]="\t\t\t<Value>$splitPeriod[$secondLoop]</Value>\n";
			#				print "\t\t<\\Variable>\n";
							$main::specStringList[$main::specStringCount++]="\t\t</Variable>\n";
						}
					}
				}
			}
######
			#print "\t</Equations>\n";
			$main::specStringList[$main::specStringCount++]="\t</Equations>\n";
			#print "<!--###### End of Timing block generation from STIL blocks ######-->\n";
			$main::specStringList[$main::specStringCount++]="<!--###### End of Timing block generation from STIL blocks ######-->\n";
			#print "</blocks>\n";
			#$main::specStringList[$main::specStringCount++]="</blocks>\n";

#			print "\nRR @splitString(0) EE";
		}
	}
				
	return;
}

################################################################################
# process STIL WaveformTable blocks
################################################################################
sub process_STIL_X_waveform_table_block {
	# local variables
	my($headText);
	my($mainText);
	my(@splitString);
	my(@valuePair);
	my(@valueList);
	my(@valueGroup);
	my(@valueItem);
	my($waveformTableBlkRef);
	my($subBlkRef);
	my($firstLoop);
	my($secondLoop);
	my($signal);
	my($waveform);

	# assign parameters
	$_ = $_[0];

	# create a waveform table structure
	$waveformTableBlkRef = ExportWaveformTableBlock->new(
		waveformTableName => "",
		periodName => "",
		periodValue => "",
		waveformsList => [],
		waveformsCount => 0
	);

	# separate WaveformTable block details from main text
	@splitString = split('{', $_, 2);
	$headText = $splitString[0];
	$mainText = $splitString[1];
#print("Head is : $headText\n");
	# assign table name
	$_ = $headText;
	s/"//g;
	s/ //g;
	s/WaveformTable//;
	$waveformTableBlkRef->{'waveformTableName'} = $_;

	$_ = $mainText;
	# separate Period block details from main text
	@splitString = split('{', $_, 2);
	$headText = $splitString[0];
	$mainText = $splitString[1];
#print("Head is : $headText\n");
	# assign period value
	@valuePair = split(';', $headText, -1);
	@valuePair = split('\'', $valuePair[0], -1);
	$_ = $valuePair[1];
	s/\'//g;
	$waveformTableBlkRef->{'periodValue'} = $_;

	# check for extended name syntax (for Period)
	$_ = $valuePair[0];
	if ((m/</) && (m/>/)) {
		s/ //g; # remove any spaces
		s/<//; # remove first angle bracket
		@valuePair = split('>', $_, 2);
		$waveformTableBlkRef->{'periodName'} = $valuePair[0];
	}

	$_ = $mainText;
	# remove unnecessary text and split into signals
	s/ //g; # all spaces
	s/}$//; # last end brace
	s/}$//; # last end brace
	s/}$//; # last end brace
	s/}$//; # last end brace
	s/}$//; # last end brace
	s/}}/#/g; # each pair of end braces
	@splitString = split('#', $_, -1);
	for ($firstLoop = 0; $firstLoop < @splitString; $firstLoop++) {
		# process each "signal-name-timing" construct
#print("Next details are : " . $splitString[$firstLoop] . "\n");
		@valueGroup = split('{', $splitString[$firstLoop], 3);
		$_ = $valueGroup[0];
		s/"//g;
		$signal = $_;

		# check for extended name syntax (for Waveforms)
		$_ = $valueGroup[1];
		if ((m/</) && (m/>/)) {
			s/<//;
			@valuePair = split('>', $_, 2);
			$waveform = $valuePair[0];
		} else {
			$waveform = $_;
		}

		# now process the signal list
		$_ = $valueGroup[2];
		s/;$//;
		@valueList = split('\;', $_, -1);
		for ($secondLoop = 0; $secondLoop < @valueList; $secondLoop++) {
			# create a new waveform structure
			$subBlkRef = ExportWaveformsBlock->new(
				Signal => "$signal",
				Waveform => "$waveform",
				Time => "",
				Event => ""
			);

			# extract the required items
			$_ = $valueList[$secondLoop];
			s/'//; # first single quote
			@valueItem = split('\'', $_, 2);
			$subBlkRef->{'Time'} = $valueItem[0];
			$subBlkRef->{'Event'} = $valueItem[1];

			# now make a special check for a change of waveform
			$_ = $valueItem[0];
			if ((m/}/) && (m/{/)) {
				s/}//;

				# check for extended name syntax (for Waveforms)
				if ((m/</) && (m/>/)) {
					s/<//;
					@valuePair = split('>', $_, 2);
					# re-assign waveform details and time value
					$subBlkRef->{'Waveform'} = $valuePair[0];
					$waveform = $valuePair[0];
					@valuePair = split('{', $_, 2);
					$subBlkRef->{'Time'} = $valuePair[1];
				} else {
					@valuePair = split('{', $_, 2);
					# re-assign waveform details and time value
					$subBlkRef->{'Waveform'} = $valuePair[0];
					$waveform = $valuePair[0];
					$subBlkRef->{'Time'} = $valuePair[1];
				}
			}

			# add next signal name to the list
			$waveformTableBlkRef->{'waveformsList'}[$waveformTableBlkRef->{'waveformsCount'}] = $subBlkRef;
			$waveformTableBlkRef->{'waveformsCount'} = $waveformTableBlkRef->{'waveformsCount'} + 1;
#print("Timing details are : " . $subBlkRef->list() . "\n");
		}
	}

	return($waveformTableBlkRef);
}
################################################################################
#
# SECTION 5: Target file export
#
################################################################################
################################################################################
# export XML blocks
################################################################################
sub export_XML_files {
	# local variables
	my($xmlFile);

	# create XML Signals block definitions from STIL data
	if ($main::signalsCount != 0 && $main::OPT_SIGNALS == 1) {
		# create XML file name and open file
		$xmlFile = $main::outputName . $main::SIGNALS_EXTN;
		open_XML_file($xmlFile, "Signals");

		# generate file contents
		export_XML_Signals();

		# output XML file trailer and close file
		close_XML_file($xmlFile);
	}

	# create XML NameMaps block definitions from STIL data
	if ($main::signalsCount != 0 && $main::OPT_NAMEMAPS) {
		# create XML file name and open file
		$xmlFile = $main::outputName . $main::NAMEMAPS_EXTN;
		open_XML_file($xmlFile, "NameMaps");

		# generate file contents
		export_XML_NameMaps();

		# output XML file trailer and close file
		close_XML_file($xmlFile);
	}

	# create XML SignalGroups block definitions from STIL data
	if ($main::signalGroupsCount != 0 && $main::OPT_SIGNALGROUPS) {
		# create XML file name and open file
		$xmlFile = $main::outputName . $main::SIGNALGROUPS_EXTN;
		open_XML_file($xmlFile, "SignalGroups");

		# generate file contents
		export_XML_SignalGroups();

		# output XML file trailer and close file
		close_XML_file($xmlFile);
	}

	if($main::specCount != 0 && $main::OPT_EQUATIONS == 1)
	{
		# create XML file name and open file
		$xmlFile = $main::outputName . $main::EQUATIONS_EXTN;
		open_XML_file($xmlFile, "Equation");

		# generate file contents
		export_XML_Equation();

		# output XML file trailer and close file
		close_XML_file($xmlFile);
	}
	# create XML Timing block definitions from STIL data
	if ($main::timingCount != 0 && $main::OPT_TIMING) {
		# create XML file name and open file
		$xmlFile = $main::outputName . $main::TIMING_EXTN;
		open_XML_file($xmlFile, "Timing");

		# generate file contents
		export_XML_Timing();

		# output XML file trailer and close file
		close_XML_file($xmlFile);
	}
}
################################################################################
# open XML file for block type and generate header details
################################################################################
sub open_XML_file {
	# local variables
	my($xmlFile);
	my($xmlBlock);

	# determine file name and open file
	$xmlFile = $_[0];
	$xmlBlock = $_[1];
	open(XMLFILE, ">$xmlFile") or die("$!, stopped");

	# send details to REPORT file
	print REPORT ($main::SEPARATOR);
	print REPORT ("Overview information for: $xmlFile\n");
	print REPORT ($main::SEPARATOR);

	# output XML file header
	print XMLFILE ("<?xml version=\"1.0\" encoding=\"UTF-8\" ?>\n");
	print XMLFILE ("<blocks>\n");
	print XMLFILE ("<!--Automatically generated \"$xmlBlock\" block(s) using STILtoXML version ($main::FILE_REVISION)-->\n");
}
################################################################################
# close XML file for block type and generate trailer details
################################################################################
sub close_XML_file {
	# local variables
	my($xmlFile);

	# determine file name and open file
	$xmlFile = $_[0];

	# output XML file trailer and close file
	print XMLFILE ("</blocks>\n");
	close(XMLFILE) or warn("$!, warning");

	# check for any issues that require user resolution
	open(XMLFILE, "<$xmlFile") or die("$!, stopped");
	while (<XMLFILE>) {
		chomp($_);
		if (m/$main::ATTENTION/) {
			print REPORT ("User action required at line: $., text: $_\n");
		}
	}
	close(XMLFILE) or warn("$!, warning");
}
################################################################################
#
# SECTION 6: File type generation
#
################################################################################
################################################################################
# traverse internal data structures to extract "NameMaps" block details
################################################################################
sub export_XML_NameMaps {
	# local variables
	my($firstLoop);
	my($secondLoop);
	my($signalsBlkRef);
	my($signalRef);

	# generate XML syntax with embedded details
	print XMLFILE ("<!--###### Start of NameMaps block generation from STIL blocks ######-->\n");

	# process Signals block
	print XMLFILE ("<!--NameMaps block(s) generated from STIL Signals block(s)-->\n");

	# output the signal list
	for ($firstLoop = 0; $firstLoop < $main::signalsCount; $firstLoop++) {
		# create a NameMaps block from next Signals blocks (only one?)
		print XMLFILE ("$main::INDENT1<NameMaps name=\"" . $main::outputName . "_NameMaps" . "\">\n");
		print XMLFILE ("$main::INDENT2<Sites count=\"1\">\n");
		print XMLFILE ("$main::INDENT3<ThreadModel>Single</ThreadModel>\n");
		print XMLFILE ("$main::INDENT2</Sites>\n");

		$signalsBlkRef = $main::signalsList[$firstLoop];
		for ($secondLoop = 0; $secondLoop < $signalsBlkRef->{'signalCount'}; $secondLoop++) {
			$signalRef = $signalsBlkRef->{'signalList'}[$secondLoop];

			# check that signal type is allowed
			print XMLFILE ("$main::INDENT2<SignalRef name=\"" . $signalRef->{'Name'} . "\">\n");
			print XMLFILE ("$main::INDENT3<SlotPogo>" . (($secondLoop-($secondLoop%32))/32+4) . "." . ($secondLoop%32) . "</SlotPogo>\n");
			print XMLFILE ("$main::INDENT2</SignalRef>\n");
		}

		# complete the Signals block
		print XMLFILE ("$main::INDENT1</NameMaps>\n");
	}

	# generation of XML syntax from STIL details complete
	print XMLFILE ("<!--###### End of NameMaps block generation from STIL blocks ######-->\n");
}
################################################################################
# traverse internal data structures to extract "Signals" block details
################################################################################
sub export_XML_Signals {
	# local variables
	my($firstLoop);
	my($secondLoop);
	my($signalsBlkRef);
	my($signalRef);

	# generate XML syntax with embedded details
	print XMLFILE ("<!--###### Start of Signals block generation from STIL blocks ######-->\n");

	# process Signals block
	print XMLFILE ("<!--Signals block(s) generated from STIL Signals block(s)-->\n");

	# output the signal list
	for ($firstLoop = 0; $firstLoop < $main::signalsCount; $firstLoop++) {
		# create a Signals block from next Signals blocks (only one?)
		print XMLFILE ("$main::INDENT1<Signals>\n");

		$signalsBlkRef = $main::signalsList[$firstLoop];
		for ($secondLoop = 0; $secondLoop < $signalsBlkRef->{'signalCount'}; $secondLoop++) {
			$signalRef = $signalsBlkRef->{'signalList'}[$secondLoop];

			# check that signal type is allowed
#print("Sig Type is: " . $signalRef->{'Type'} . "\n");
			if ($signalRef->{'Type'} eq $main::UNRECOGNISED) {
				print XMLFILE ("$main::INDENT2<Signal name=\"" . $signalRef->{'Name'} . "\">\n");
				print XMLFILE ("<!--$main::ATTENTION Cannot assign type for signal (" . $signalRef->{'Name'} . ")-->\n");
				print XMLFILE ("$main::INDENT3<Type>" . $main::UNRECOGNISED . "</Type>\n");
				print XMLFILE ("$main::INDENT2</Signal>\n");
			} else {
				print XMLFILE ("$main::INDENT2<Signal name=\"" . $signalRef->{'Name'} . "\">\n");
				print XMLFILE ("$main::INDENT3<Type>" . $signalRef->{'Type'} . "</Type>\n");
				print XMLFILE ("$main::INDENT2</Signal>\n");
			}
		}

		# complete the Signals block
		print XMLFILE ("$main::INDENT1</Signals>\n");
	}

	# generation of XML syntax from STIL details complete
	print XMLFILE ("<!--###### End of Signals block generation from STIL blocks ######-->\n");
}
################################################################################
# traverse internal data structures to extract "SignalGroups" block details
################################################################################
sub export_XML_SignalGroups {
	# local variables
	my($counter);
	my($repeat);
	my($blockRef);
	my($blockName);

	my($numCategories);
	my(@categoryList);
	my($pinGroupRef);

	# generate XML syntax with embedded details
	print XMLFILE ("<!--###### Start of SignalGroups block generation from STIL blocks ######-->\n");

	# process pindef block (PINGROUP)
	print XMLFILE ("<!--SignalGroups block(s) generated from STIL SignalGroups block(s)-->\n");
	for ($counter = 0; $counter < $main::signalGroupsCount; $counter++) {
		# construct SignalGroups block from parameters
		$blockRef = $main::signalGroupsList[$counter];
		$blockName = $blockRef->{'blockName'};
		print XMLFILE ("<!--Extracting details from STIL SignalGroups block name ($blockName)-->\n");
		if ($blockName ne "") {
			print XMLFILE ("$main::INDENT1<SignalGroups name=\"$blockName\">\n");
		} else {
			print XMLFILE ("$main::INDENT1<SignalGroups>\n");
		}
		print REPORT ("SignalGroups block name [$blockName]\n");

		# process the PINGROUP sub-block
		for ($repeat = 0; $repeat < $blockRef->{'groupCount'}; $repeat++) {
			$pinGroupRef = $blockRef->{'groupList'}[$repeat];
			print XMLFILE ("$main::INDENT2<Group name=\"" . $pinGroupRef->{'Name'} . "\">\n");

			# generate the list from "value, value, value, value"
			for ($numCategories = 0; $numCategories < $pinGroupRef->{'Count'}; $numCategories++) {
				# process the list of names
				if ($numCategories == 0) {
					print XMLFILE ("$main::INDENT3<SigRefExp>");
#					print XMLFILE ("$main::INDENT3<SigRefExp>\n");
					print XMLFILE ($pinGroupRef->{'List'}[$numCategories]);
#					print XMLFILE ("$main::INDENT4" . $pinGroupRef->{'List'}[$numCategories] . "\n");
				} else {
					print XMLFILE ("+" . $pinGroupRef->{'List'}[$numCategories]);
#					print XMLFILE ("$main::INDENT4+" . $pinGroupRef->{'List'}[$numCategories] . "\n");
				}
			}
			print XMLFILE ("</SigRefExp>\n");
#			print XMLFILE ("$main::INDENT3</SigRefExp>\n");

			print XMLFILE ("$main::INDENT2</Group>\n");
		}

		print XMLFILE ("$main::INDENT1</SignalGroups>\n");
	}

	# generation of XML syntax from STIL details complete
	print XMLFILE ("<!--###### End of SignalGroups block generation from STIL blocks ######-->\n");
}

################################################################################
# traverse internal data structures to extract "Timing" block details
################################################################################
sub export_XML_Equation{
	my($counter);
	$counter = 0;
	while($counter < $main::specStringCount)
	{
		print XMLFILE $main::specStringList[$counter++];
		# print $main::specStringList[$counter++];
	}
}
################################################################################
# traverse internal data structures to extract "Timing" block details
################################################################################
sub export_XML_Timing {
	# local variables
	my($firstLoop);
	my($secondLoop);
	my($secondLoopPeriod);
	my($thirdLoop);
	my($timingRef);
	my($waveformsRef);
	my($waveformTableRef);
	my($blockName);
	my($prevSignal);
	my($prevWaveform);

	my($firstLoopCopy1);
	my($secondLoopCopy1);
	my($thirdLoopCopy1);
	my($timingRefCopy1);
	my($waveformsRefCopy1);
	my($key);
	my($keyValue);
        my($waveformsNextRefCopy1);
        my($waveformsCurrentWaveFormName);
        my($waveformsNextWaveFormName);
        my($waveformsPrevWaveFormName);
	my($waveformTableRefCopy1);
        my($waveformTableNextRefCopy1);
	my($blockNameCopy1);
	my($prevSignalCopy1);
	my($searchingForSignalStringCopy1);
	my($prevWaveformCopy1);
	my($timingSignalClonedStringCount);
        my($jumpFirstWaveFormSignal);
	
	$timingSignalClonedStringCount = 0;  #// reset counter
	
        my($LHXWaveform);
	my($onlyOneDomain);
        my($otherWaveForm);
        my($otherTimeWaveForm);
        my($otherEventWaveForm);
	my($jumpThisDuplicateSignal);
	my($checkDuplicateLook);
        my($waveFormOpen);
        my($prevBlockOneDomain);
        my($currentBlockOneDomain);
        $prevBlockOneDomain = 0;
        $waveFormOpen = 0;
	$jumpThisDuplicateSignal = 0;
	$checkDuplicateLook = 0; 
	$onlyOneDomain = 0 ;
	$searchingForSignalStringCopy1 = "";
        $waveformsNextWaveFormName = "";
        $waveformsCurrentWaveFormName = "";
        $waveformsPrevWaveFormName ="";

	$main::timingSignalClonedStringList[0] = "";
        $LHXWaveform = 0;
        $otherWaveForm ="";
        $otherTimeWaveForm ="";
        $otherEventWaveForm ="";
        
	# generate XML syntax with embedded details
	print XMLFILE ("<!--###### Start of Timing block generation from STIL blocks ######-->\n");

	# process Timing block (Timing)
	print XMLFILE ("<!--Timing block(s) generated from STIL Timing block(s)-->\n");
	for ($firstLoop = 0; $firstLoop < $main::timingCount; $firstLoop++) {
		# construct Timing block from parameters
		$timingRef = $main::timingList[$firstLoop];
		$blockName = $timingRef->{'blockName'};
		print XMLFILE ("<!--Extracting details from STIL Timing block name ($blockName)-->\n");
		print XMLFILE ("$main::INDENT1<Timing name=\"$blockName\">\n");
		print REPORT ("Timing block name [$blockName]\n");

		# construct domain and period information
		if ($timingRef->{'signalGroupsName'} ne "") {
			print XMLFILE ("$main::INDENT2<SignalGroupsRef name=\"" . $timingRef->{'signalGroupsName'} . "\" \/>\n");
#		} else {
#			print XMLFILE ("<!--$main::ATTENTION Cannot determine name for signal group in block (" . $blockName . ")-->\n");
#			print XMLFILE ("$main::INDENT2<SignalGroupsRef name=\"" . $main::UNDETERMINED . "\" \/>\n");
		}

		# process Waveform Table block (WaveformTable)
		for ($secondLoop = 0; $secondLoop < $timingRef->{'waveformTableCount'}; $secondLoop++) {
			$waveformTableRef = $timingRef->{'waveformTableList'}[$secondLoop];
			
			$onlyOneDomain = 0;
                        $currentBlockOneDomain =0;
			$main::OPT_ONETIMEDOMAIN = 0;
#  THIS LOOP SEARCH FOR A SPECIAL TOKEN THAT MARKS A MULTI TIME DOMAIN ENTRY inside the TIMING structure
            foreach $key ( keys %main::listMultiSingleTime)
            {
				$keyValue =$waveformTableRef->{'waveformTableName'};
#				print "VALUES:$main::listMultiSingleTime{$key} :$keyValue \n";				
#  Here the program verifies that there is a "MULTI+++++ flag inside the array for the correspoding entry.
				if( $main::listMultiSingleTime{$key} =~ /MULTI\+\+\+\+\+[\w_]+\+\+\+\+$keyValue/)
				{               
                                        $currentBlockOneDomain =1;
#					print "TIMING: FOUND IT: MULTI.\n";				
				}
			}
                        if($currentBlockOneDomain == 1 && $prevBlockOneDomain == 0)
                        {
                           $prevBlockOneDomain = 1;
                        }
                        elsif($currentBlockOneDomain == 1 && $prevBlockOneDomain == 1)
                        {
                           $onlyOneDomain = 1;
                           $main::OPT_ONETIMEDOMAIN = 1;
                        }
                        else
                        {
                           $prevBlockOneDomain = 0;
                        }

			if($onlyOneDomain == 0)
			{
                if($main::OPT_ONETIMEDOMAIN == 0 && $secondLoop > 0 )
                {
                    print XMLFILE ("$main::INDENT2</TimingDomain>\n");
				}
				print XMLFILE ("$main::INDENT2<TimingDomain name=\"" . $waveformTableRef->{'waveformTableName'} . "\">\n");
#                                print XMLFILE ("$main::INDENT2<TimingDomain name=\"" . $main::localPtrnBlkName . "\">\n");
                if($main::OPT_ONETIMEDOMAIN == 1)
                {
                    $onlyOneDomain = 1;
                }
			}
            if($main::OPT_ONETIMEDOMAIN == 1 && $secondLoop > 0){}
                else
            {
                if ($waveformTableRef->{'periodName'} ne "") 
                {
                    print XMLFILE ("$main::INDENT3<Period name=\"" . $waveformTableRef->{'waveformTableName'} . "_period" . "\">\n");
                } 
                else 
                {
                    print XMLFILE ("$main::INDENT3<Period name=\"" . $waveformTableRef->{'waveformTableName'} . "_period" . "\">\n");
                }
					print XMLFILE ("$main::INDENT4<Value>" . $waveformTableRef->{'periodValue'} . "</Value>\n");
					print XMLFILE ("$main::INDENT3</Period>\n");
				if($currentBlockOneDomain == 1)
				{
					for ($secondLoopPeriod = $secondLoop+1; $secondLoopPeriod < $timingRef->{'waveformTableCount'}; $secondLoopPeriod++) 
					{		$waveformTableRef = $timingRef->{'waveformTableList'}[$secondLoopPeriod];
							foreach $key ( keys %main::listMultiSingleTime)
							{	$keyValue =$waveformTableRef->{'waveformTableName'};
#print "MR: 	keyvalue $keyValue 	mainMST $main::listMultiSingleTime{$key} table $waveformTableRef->{'waveformTableName'}.\n";					
								if( $main::listMultiSingleTime{$key} =~ /MULTI\+\+\+\+\+[\w_]+\+\+\+\+$keyValue/)
								{	print XMLFILE ("$main::INDENT3<Period name=\"" . $waveformTableRef->{'waveformTableName'} . "_period" . "\">\n");
									print XMLFILE ("$main::INDENT4<Value>" . $waveformTableRef->{'periodValue'} . "</Value>\n");
									print XMLFILE ("$main::INDENT3</Period>\n");								
								}
							}							
					}
					$waveformTableRef = $timingRef->{'waveformTableList'}[$secondLoop];
				}
			}
			# process the waveforms block details
			$prevSignal = "";
			$prevWaveform = "";
			$thirdLoop = 0;

			# while there are still waveforms to be processed
			while ($thirdLoop < $waveformTableRef->{'waveformsCount'}) {
				$waveformsRef = $waveformTableRef->{'waveformsList'}[$thirdLoop];
				if($main::OPT_ONETIMEDOMAIN == 0 && $currentBlockOneDomain==0) 
				{
                                        print XMLFILE "$main::INDENT3<SignalRef name=\"" . $waveformsRef->{'Signal'} . "\">\n";                                        
				}
                else 
                {
                    $thirdLoop++;
                }
				$prevSignal = $waveformsRef->{'Signal'};
### NEW PARSING				
				# while the signal name has not changed
				while ($waveformsRef->{'Signal'} eq $prevSignal &&
				       $main::OPT_ONETIMEDOMAIN == 0 && $currentBlockOneDomain ==0) 
				{
					$LHXWaveform = 0;
					print XMLFILE ("$main::INDENT4<Waveform name=\"" . $waveformTableRef->{'waveformTableName'} . "_" . $waveformsRef->{'Waveform'} . "\">\n");
                                        $waveFormOpen = 1;
					$prevWaveform = $waveformsRef->{'Waveform'};
					# while the waveform name has not changed (nor the signal name)
					while (($waveformsRef->{'Waveform'} eq $prevWaveform)
                                               && ($waveformsRef->{'Signal'} eq $prevSignal)) {
						# generate the Time and Event details for this Waveform
						print XMLFILE ("$main::INDENT5<Time>" . $waveformsRef->{'Time'} . "</Time>\n");
						if($LHXWaveform == 1)
						{
							$otherTimeWaveForm =$waveformsRef->{'Time'};
						}

						# check for STIL versus XML keyword differences
	                                        if($main::OPT_LHX == 1 ) {$waveformsRef->{'Event'} =~ s/L\/H\/X/L\/H/; }						
						$_ = $waveformsRef->{'Event'};
						s/ForceUp/U/g;
						s/ForceDown/D/g;
						s/ForceOff/Z/g;

						s/CompareHighWindow/h/g;
						s/CompareLowWindow/l/g;
						s/CompareOffWindow/t/g;

						s/CompareHigh/H/g;
						s/CompareLow/L/g;
						s/CompareOff/T/g;
						s/CompareUnknown/X/g;

						# output the modified (or not) event text
						print XMLFILE ("$main::INDENT5<Event>" . $_ . "</Event>\n");                                                

						# update reference to next set of waveform details
						$thirdLoop++;
						if ($thirdLoop < $waveformTableRef->{'waveformsCount'}) {
							$waveformsRef = $waveformTableRef->{'waveformsList'}[$thirdLoop];
						} else {
							$prevSignal = "";
							$prevWaveform = "";
						}
					}
					# the current waveform has been processed
					print XMLFILE ("$main::INDENT4</Waveform>\n");
                                        $waveFormOpen = 0;
					if($LHXWaveform == 1 && $main::OPT_LHX == 1)
					{
					       $LHXWaveform = 0;
					}

				}
				$searchingForSignalStringCopy1 = $waveformsRef->{'Signal'};
				$jumpThisDuplicateSignal = 0;
				for($checkDuplicateLook = 0; $checkDuplicateLook <$timingSignalClonedStringCount;$checkDuplicateLook++){
					if($main::timingSignalClonedStringList[$checkDuplicateLook ]
                                                eq  $searchingForSignalStringCopy1) {
						$jumpThisDuplicateSignal = 1;
					}
				}
				$main::timingSignalClonedStringList[$timingSignalClonedStringCount++]=$waveformsRef->{'Signal'};
                                # This block is used to process the ONE TIMEDOMAIN Option (Single Time Domain)
				if($currentBlockOneDomain == 1 && $jumpThisDuplicateSignal == 0)
				{
					$jumpFirstWaveFormSignal = 0;
                    for ( $firstLoopCopy1= 0;$firstLoopCopy1 < $main::timingCount; $firstLoopCopy1++) 
                    {
        #					print "1:$firstLoopCopy1 \n";
						$timingRefCopy1 = $main::timingList[$firstLoopCopy1];
                                                $blockNameCopy1 = $timingRefCopy1->{'blockName'};
                                                for ($secondLoopCopy1 = 0; $secondLoopCopy1 < $timingRefCopy1->{'waveformTableCount'}; $secondLoopCopy1++) 
                                                {
                                                #	print "2:$secondLoopCopy1 \n";
                                                        $waveformTableRefCopy1 = $timingRefCopy1->{'waveformTableList'}[$secondLoopCopy1];
                                                        $thirdLoopCopy1 = 0;
                                                        $waveformsPrevWaveFormName = "";
                                                        $waveformsNextWaveFormName = "";
                                                        $waveformsCurrentWaveFormName = "";
        
                                                        while($thirdLoopCopy1 < $waveformTableRefCopy1->{'waveformsCount'}){
                                                                $waveformsRefCopy1 = $waveformTableRefCopy1->{'waveformsList'}[$thirdLoopCopy1];
                                                                if($waveformsRefCopy1->{'Signal'} eq $searchingForSignalStringCopy1 ) {
                                                                        if($jumpFirstWaveFormSignal == 0){
                                                                                $jumpFirstWaveFormSignal = 1;
                                                                                print XMLFILE "$main::INDENT3<SignalRef name=\"" . $waveformsRefCopy1->{'Signal'} . "\">\n";
                                                                        }
                                                                        if($thirdLoopCopy1 < $waveformTableRefCopy1->{'waveformsCount'}) {
                                                                                if($waveformsNextWaveFormName eq "") {
                                                                                        $waveformsCurrentWaveFormName = $waveformTableRefCopy1->{'waveformTableName'} . "_" . $waveformsRefCopy1->{'Waveform'};
                                                                                } else {
                                                                                        $waveformsCurrentWaveFormName = $waveformsNextWaveFormName;
                                                                                }                                                                                
                                                                                if(!($waveformsPrevWaveFormName eq $waveformsCurrentWaveFormName)){
                                                                                        print XMLFILE ("$main::INDENT4<Waveform name=\"" . $waveformTableRefCopy1->{'waveformTableName'} . "_" . $waveformsRefCopy1->{'Waveform'} . "\">\n");
                                                                                        $waveFormOpen = 1;
                                                                                }
                                                                        }
                                                                        
                                                                        $thirdLoopCopy1++;
                                                                        if($thirdLoopCopy1 < $waveformTableRefCopy1->{'waveformsCount'}){
                                                                                $waveformTableNextRefCopy1 = $timingRefCopy1->{'waveformTableList'}[$secondLoopCopy1];
                                                                                $waveformsNextRefCopy1 = $waveformTableRefCopy1->{'waveformsList'}[$thirdLoopCopy1];
                                                                                $waveformsNextWaveFormName = $waveformTableNextRefCopy1->{'waveformTableName'} . "_" . $waveformsNextRefCopy1->{'Waveform'};
                                                                                $waveFormOpen = 1;
                                                                                #print XMLFILE ("$main::INDENT4<Waveform name=\"" . $waveformTableRefCopy1->{'waveformTableName'} . "_" . $waveformsRefCopy1->{'Waveform'} . "\">\n");
                                                                        }else{
                                                                                 $waveformsNextWaveFormName =  "";
                                                                        }                                                                                                                                
                                                                        print XMLFILE ("$main::INDENT5<Time>" . $waveformsRefCopy1->{'Time'} . "</Time>\n");
                                                                        if($main::OPT_LHX == 1 ) {$waveformsRefCopy1->{'Event'} =~ s/L\/H\/X/L\/H/; }								
                                                                        print XMLFILE ("$main::INDENT5<Event>" . $waveformsRefCopy1->{'Event'} . "</Event>\n");
                                                                        if(!($waveformsNextWaveFormName eq $waveformsCurrentWaveFormName) && $waveFormOpen == 1){
                                                                                print XMLFILE ("$main::INDENT4</Waveform>\n");
                                                                                $waveFormOpen = 0;
                                                                                #print "A: $waveformsNextWaveFormName :: $waveformsCurrentWaveFormName .\n";
                                                                        }
                                                                        else
                                                                        {
                                                                                #print "B: $waveformsNextWaveFormName :: $waveformsCurrentWaveFormName .\n";
                                                                        }
                                                                        
                                                                        #print "B: $timingRefCopy1->{'blockName'}; Signal: $waveformsRefCopy1->{'Signal'}:";
                                                                        #print "WaveFormTableName: $waveformTableRefCopy1->{'waveformTableName'}_$waveformsRefCopy1->{'Waveform'}. Time:$waveformsRefCopy1->{'Time'} :: $waveformsRefCopy1->{'Event'} \n";
                                                                        $waveformsPrevWaveFormName = $waveformsCurrentWaveFormName;
                                                                        $jumpFirstWaveFormSignal = 1;
                                                                        #^OneTimingBlockFlag
                                                                }else{
                                                                        $thirdLoopCopy1++;
                                                                        # check if the { was closed for the WaveForm block
                                                                        if($waveFormOpen == 1 && 
                                                                           $thirdLoopCopy1 >= $waveformTableRefCopy1->{'waveformsCount'}){print XMLFILE ("$main::INDENT4</Waveform>\n"); $waveFormOpen = 0;}
                                                                        
                                                                }
                                                        }
                                                }
                                        }
                                        # the current signal has been processed
                                        print XMLFILE ("$main::INDENT3</SignalRef>\n");
        				$main::timingSignalClonedStringList[$timingSignalClonedStringCount++] = $prevSignal;				
                                }
                                elsif($main::OPT_ONETIMEDOMAIN == 0){ # here with print the "/SignalRef for non-single TimeDomain files
									if($currentBlockOneDomain == 0 )
                                    {
										print XMLFILE ("$main::INDENT3</SignalRef>\n");
                                    }
                                }
			}
			# the current timing has been processed
		}
		print XMLFILE ("$main::INDENT2</TimingDomain>\n");
		
		print XMLFILE ("$main::INDENT1</Timing>\n");
	}

	# generation of XML syntax from STIL details complete
        %main::listMultiSingleTime =();
	print XMLFILE ("<!--###### End of Timing block generation from STIL blocks ######-->\n");
}
################################################################################
#
# SECTION 7: Miscellaneous file processing
#
################################################################################
################################################################################
# report STIL translation
################################################################################
sub write_summary {
	# local variables
	my($index);

	# provide header details first
	print SUMMARY ($main::SEPARATOR);
	print SUMMARY ("Start of summary for STIL file: $main::inputFile\n");
	print SUMMARY ($main::SEPARATOR);

	# list all block type totals
	print SUMMARY ("Totals for block types found:\n\n");
	if ($main::signalsCount != 0) {
		print SUMMARY ("Total of: " . $main::signalsCount . " <Signals> blocks processed\n");
	}
	if ($main::signalGroupsCount != 0) {
		print SUMMARY ("Total of: " . $main::signalGroupsCount . " <SignalGroups> blocks processed\n");
	}
	if ($main::timingCount != 0) {
		print SUMMARY ("Total of: " . $main::timingCount . " <Timing> blocks processed\n");
	}
	if ($main::headerCount != 0) {
		print SUMMARY ("Total of: " . $main::headerCount . " <Header> blocks ignored\n");
	}
	if ($main::includeCount != 0) {
		print SUMMARY ("Total of: " . $main::includeCount . " <Include> blocks ignored\n");
	}
	if ($main::patternBurstCount != 0) {
		print SUMMARY ("Total of: " . $main::patternBurstCount . " <PatternBurst> blocks ignored\n");
	}
	if ($main::patternExecCount != 0) {
		print SUMMARY ("Total of: " . $main::patternExecCount . " <PatternExec> blocks ignored\n");
	}
	if ($main::patternCount != 0) {
		print SUMMARY ("Total of: " . $main::patternCount . " <Pattern> blocks ignored\n");
	}
	if ($main::scanStructuresCount != 0) {
		print SUMMARY ("Total of: " . $main::scanStructuresCount . " <ScanStructures> blocks ignored\n");
	}
	if ($main::proceduresCount != 0) {
		print SUMMARY ("Total of: " . $main::proceduresCount . " <Procedures> blocks ignored\n");
	}
	if ($main::macroDefsCount != 0) {
		print SUMMARY ("Total of: " . $main::macroDefsCount . " <MacroDefs> blocks ignored\n");
	}
	if ($main::stilCount != 0) {
		print SUMMARY ("Total of: " . $main::stilCount . " <STIL> blocks ignored\n");
	}
	print SUMMARY ("\n");
	print SUMMARY ("Key to block element processing:\n\n");
	print SUMMARY ("(*) = Translated\n");
	print SUMMARY ("(!) = Ignored\n");
	print SUMMARY ("(-) = Internal\n");
	print SUMMARY ("(?) = To Be Defined\n");
	print SUMMARY ("\n");

	# process "Signals" block details
	for ($index = 0; $index < $main::signalsCount; $index++) {
		if (!$index) {
			print SUMMARY ($main::SEPARATOR);
			print SUMMARY ("Summary for block type: " . ref($main::signalsList[$index]) . "\n");
			print SUMMARY ($main::SEPARATOR);
		}
		print SUMMARY ($main::signalsList[$index]->show() . "\n");
	}

	# process "SignalGroups" block details
	for ($index = 0; $index < $main::signalGroupsCount; $index++) {
		if (!$index) {
			print SUMMARY ($main::SEPARATOR);
			print SUMMARY ("Summary for block type: " . ref($main::signalGroupsList[$index]) . "\n");
			print SUMMARY ($main::SEPARATOR);
		}
		print SUMMARY ($main::signalGroupsList[$index]->show() . "\n");
	}

	# process "Timing" block details
	for ($index = 0; $index < $main::timingCount; $index++) {
		if (!$index) {
			print SUMMARY ($main::SEPARATOR);
			print SUMMARY ("Summary for block type: " . ref($main::timingList[$index]) . "\n");
			print SUMMARY ($main::SEPARATOR);
		}
		print SUMMARY ($main::timingList[$index]->show() . "\n");
	}

	# process "Header" block details

	# process "Include" block details

	# process "PatternBurst" block details

	# process "PatternExec" block details

	# process "Pattern" block details

	# process "ScanStructures" block details

	# process "Procedures" block details

	# process "MacroDefs" block details

	print SUMMARY ($main::SEPARATOR);
	print SUMMARY ("End of summary for STIL file: $main::inputFile\n");
	print SUMMARY ($main::SEPARATOR);
}
################################################################################
# End of script
################################################################################
