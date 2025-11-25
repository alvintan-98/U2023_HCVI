#!/et/sw/bin/perl

############################################################
# Generates Final API Document using Doxygen
#
############################################################
require 5.6.0;

use File::Basename;
use Getopt::Long;
use Pod::Usage;
use XML::Simple;
#use Data::Dumper;

Getopt::Long::Configure("bundling");

$error = 0;
$helpnohelp = 0;

@result = ();
@fixture = ();
@fixtureTypes = ();
@testerTypes = ();

$got_minsw = 0;
$got_maxsw = 0;
$got_status = 0;
$got_type = 0;
$got_result = 0;
$got_fixture = 0;
$got_program = 0;
$got_script = 0;
$got_mode = 0;
$got_test = 0;
$got_tester = 0;
$got_name = 0;
$got_description = 0;
$got_disable = 0;
$got_benchmark = 0;
$got_uselogfile = 0;


# Handle options just in case the user wants to enter them
if (!GetOptions("help"=>\$helpnohelp,
	   "debug"=>\$debugnodebug,
	   "version"=>\$versionnoversion,
	   "overwrite"=>\$overwritenooverwrite,
	   "print"=>\$printnoprint,
	   "name=s"=>\$name,
	   "test=s"=>\$test,
	   "tester=s"=>\$tester,
	   "description=s"=>\$description,
	   "minswrev=s"=>\$minswrev,
	   "maxswrev=s"=>\$maxswrev,
	   "disable"=>\$disablenodisable,
	   "type=s"=>\$type,
	   "result=s"=>\$result,
	   "fixture=s"=>\$fixture,
	   "program=s"=>\$program,
	   "script"=>\$scriptnoscript,
	   "uselogfile"=>\$uselogfilenouselogfile,
	   "mode=s"=>\$mode,
	   "benchmark=i"=>\$benchmark) ) {
#	   "swbuild:s",\$swbuild,
#	   "swview:s",\$swview) ) {
    $error = 1;
    print "\n\nERRORS were encountered. Will Abort...\n";
}

# try to parse it

my $xmlFile = "/user/tools/qa_framework/rhel4/lib/QafFilters.xml";
my $xs1 = XML::Simple->new();
my $doc = $xs1->XMLin($xmlFile);
#print Dumper($doc);
foreach my $key (keys (%{$doc->{Data}->{FixtureTypes}})) {
    push(@fixtureTypes, $key);
}
my $fixtureString = join(":", @fixtureTypes);
#set valid tester types
push(@testerTypes, "D");
push(@testerTypes, "X");
push(@testerTypes, "P");



if ($helpnohelp || $error) {
    print "\n\n";
    print "qacGen.pl --test FT_QA_FuncTest1.job --script --overwrite \n\n";
    print "--test              Path and filename of JOB(*.job), STIL(*.stil), APG(*.apg) or QACriteria(*.qfc) file\n";
    print "--help              Print this message\n";
    print "--debug             Print existing Criteria File before modifications\n";
    print "--version           Print version information for qacGen.pl script\n";
    print "--overwrite         Overwrite existing criteria file\n";
    print "--print             Only print specified criteria file, do not modify\n";
    print "--disable           Disable running of this test\n";
    print "--script            Enable running of a command script when executing this test\n";
    print "--uselogfile        Compare to Log file for dmd_exe instead of Output file\n";
    print "--name <arg>        Specify a Name [80 character max: default = criteria filename]\n";
    print "--description <arg> Specify Description [80 character max]\n";
    print "--minswrev <arg>    Mininum SW Version supported by this test [string]\n";
    print "--maxswrev <arg>    Maxinum SW Version supported by this test [string]\n";
    print "--type <arg>        Test Type [functional,regression,performance]\n";
    print "--tester <arg>      Tester Type [D:X:P]\n";
    print "--result <arg>      Result Type(s) [pass:fail:dont_care:compare_file]\n";
    print "--fixture <arg>     Fixture Type(s) [$fixtureString]\n";
    print "--program <arg>     Program Type [exe, dsc, apgc, Link, script, hut, aut]\n";
    print "--mode <arg>        Tester Mode [online, offline, both]\n";
    print "--benchmark <arg>   Max elapsed time to execute performance test [seconds: integer]\n\n\n";

#"swbuild:s",\$swbuild,
#"swview:s",\$swview;)

    exit 0;
}

print "Unprocessed by Getopt::Long\n" if $ARGV[0];
foreach (@ARGV) {
  print "$_\n";
  $error = 1;
}

if ($error) {
    print "\nAborting...\n\n";
}


# If user entered values, don't ask again and convert some of these to lowercase
if ($minswrev) {
    $minswrev = lc($minswrev); $got_minsw = 1;
}
if ($maxswrev) {
    $maxswrev = lc($maxswrev); $got_maxsw = 1;
}
if ($status) {
    $status = lc($status); $got_status = 1;
}
if ($type) {
    $type = lc($type); $got_type = 1;
}
if ($result) {
    # Add to the result array...
    $result = lc($result); @result = split(/:/, $result); $got_result = 1;
}

if ($tester) {
    # Add to the result array...
    $tester = lc($tester); @tester = split(/:/, $tester); $got_tester = 1;
}

if ($fixture) {
    # Add to the fixture array...
    $fixture = $fixture; @fixture = split(/:/, $fixture); $got_fixture = 1;
}
if ($program) {
    $program = lc($program); $got_program = 1;
}
if ($scriptnoscript) {
    $got_script = 1;
}
if ($uselogfilenouselogfile) {
    $got_uselogfile = 1;
}
if ($mode) {
    $mode = lc($mode); $got_mode = 1;
}

# And for case independent...
$got_test=1 if $test;
$got_name=1 if $name;
$got_description=1 if ($description);
$got_benchmark=1 if ($benchmark);
$got_disable=1 if ($disblenodisable);

####### Get user input for the required options not entered on the command line
### Test File ###
get_test:
if (!$got_test) {
    print "Enter Job, STIL,APG or QFC filename for which this Criteria file applies: ";
    $test = <>;
    chomp $test;
    $got_test = 1;
}

### Test type ###
get_type:
if (!$got_type) {
    print "Enter Test Type [f(unctional), r(egression), p(erformance)]: ";
    $type = <>;
    chomp $type;
    $type = lc($type);
    $got_type = 1;
}
if (($type !~ m/^f/) && ($type !~ m/^r/) && ($type !~ m/^p/)) {
    print "\n\tERROR: $type: is invalid. Please enter one of [f(unctional), r(egression), p(erformance)]\n\n";
    $got_type = 0;
    goto get_type;
}

### need benchmark for performance tests ###
get_benchmark:
if ((!$got_benchmark) && ($type =~ m/^p/)) {
    print "Enter Maximum elapsed time to execute performance test [seconds: integer]: ";
    $benchmark = <>;
    chomp $benchmark;
    $type = lc($type);
    $got_type = 1;
}
if (($type =~ m/^p/) && ($benchmark !~ /^-?\d+$/)) {
    print "\n\tERROR: $benchmark: is invalid. Please enter time [seconds: integer]\n\n";
    $got_benchmark = 0;
    goto get_benchmark;
}

### Program ###
get_program:
if (!$got_program) {
    print "Enter Test Program [exe, dsc, apgc, Link, script, hut, aut ]: ";
    $program = <>;
    chomp $program;
    $program = lc($program);
    $got_program = 1;
}
if (($program !~ m/^e/) && ($program !~ m/^d/) && ($program !~ m/^ap/) && ($program !~ m/^l/) && ($program !~ m/^s/) && ($program !~ m/^h/) && ($program !~ m/^au/) ) {
    print "\n\tERROR: $program: is invalid. Please enter one of [exe, dsc, apgc, Link, script, hut, aut].\n";
    $got_program = 0;
    goto get_program;
}

### Script File (unless script is specified ###
get_script:
if ((!$got_script) && ($program !~ m/^s/) && ($program !~ m/^h/) && ($program !~ m/^au/) ) {
    print "Do you want to execute using a script (.scr) file? [y/n]: ";
    $reply = <>;
    $reply = lc($reply);
    if ($reply =~ m/^y/) {
	$scriptnoscript = 1;
    }
}

### Result type ###
get_result:
if (!$got_result) {
    print "Enter Result Type(s) [p(ass):f(ail):d(ont_care):c(ompare_file)]: ";
    $result = <>;
    chomp $result;
    $result = lc($result);
    @result = split(/:/, $result);
    $got_result = 1;
}
for $result (@result) {
    if (($result !~ m/^p/) && ($result !~ m/^f/) && ($result !~ m/^d/) && ($result !~ m/^c/)) {
	print "\n\tERROR: $result: is invalid. Please enter only combinations of [p(ass):f(ail):d(ont_care):c(ompare_file)] separated by colons (:)\n";
	$got_result = 0;
	goto get_result;
    }
}

### if result is compare file and program is dmd_exe, see if they want to compare to the log file instead of the out file
for $result (@result) {
    if ((!$got_uselogfile) && (($program =~ m/^e/) || ($program =~ m/^h/) || ($program =~ m/^au/)) && ($result =~ m/^c/)) {
	print "Do you want to compare the golden file to the log file (.log) instead of the output file (.out)? [y/n]: ";
	$reply = <>;
	$reply = lc($reply);
	if ($reply =~ m/^y/) {
	    $uselogfilenouselogfile = 1;
	}
    }
}

### need a fixture type for dmd_exe tests ###
get_fixture:
if ((!$got_fixture) && (($program =~ m/^e/) || ($program =~ m/^h/) || ($program =~ m/^au/))) {
    print "Enter fixture type to use to run test [$fixtureString]: ";
    $fixture = <>;
    chomp $fixture;
    @fixture = split(/:/, $fixture);
    $got_fixture = 1;
}
for $fixture (@fixture) {
    if (grep $_ eq $fixture, @fixtureTypes) {
    } else {
	print "\n\tERROR: $fixture: is invalid. Please enter only combinations of [$fixtureString] separated by colons (:)\n";
	$got_fixture = 0;
	goto get_fixture;
    }
}

### Get Tester type for all tests  ###
get_tester:
if (!$got_tester) {
    print "Enter tester type(s) to use to run test [D:X:P]: ";
    $tester = <>;
    chomp $tester;
    @tester = split(/:/, $tester);
    $got_fixture = 1;
}
for $tester (@tester) {
    if (grep $_ eq $tester, @testerTypes) {
    } else {
	print "\n\tERROR: $tester: is invalid. Please enter only combinations of [D:X:P] separated by colons (:)\n";
	$got_tester = 0;
	goto get_tester;
    }
}

### Mode ###
get_mode:
if (!$got_mode) {
    print "Enter Test Mode [online, offline, both]: ";
    $mode = <>;
    chomp $mode;
    $mode = lc($mode);
    $got_mode = 1;
}
if (($mode !~ m/^on/) && ($mode !~ m/^of/) && ($mode !~ m/^b/)) {
    print "\n\tERROR: $mode: is invalid. Please enter one of [online, offline, both].\n";
    $got_mode = 0;
    goto get_mode;
}

####### Get user input for the optional options not entered on the command line
### Minimum SW Version
if (!$got_minsw) {
    print "\n Did you want to enter a minimum SW Version supported by this test? [y/n]: ";
    $reply = <>;
    chomp $reply;
    $reply = lc($reply);
    if ($reply =~ m/^y/) {
	print "Enter Minumum SW Version [ex: v1.3.0 or x.x.x for no minimum]: ";
	$minswrev = <>; chomp $minswrev; $minswrev = lc($minswrev);
    }
}
### Maximum SW Version
if (!$got_maxsw) {
    print "\n Did you want to enter a maximum SW Versions supported by this test? [y/n]: ";
    $reply = <>;
    chomp $reply;
    $reply = lc($reply);
    if ($reply =~ m/^y/) {
	print "Enter Maxumum SW Version [ex: v1.3.0 or x.x.x for no maximum]: ";
	$maxswrev = <>; chomp $maxswrev; $maxswrev = lc($maxswrev);
    }
}
### Description
if (!$got_description) {
    print "\n Did you want to enter a description of this test? [y/n] ";
    $reply = <>;
    chomp $reply;
    $reply = lc($reply);
    if ($reply =~ m/^y/) {
	print "Enter Test Description [80 characters max]: ";
	$description = <>; chomp $description;
    }
}

###### Build the command line from the paramters
$cmd = "qacGen -P \"$program\" -T \"$type\" -M \"$mode\" ";
$cmd .= "-v " if $versionnoversion;
$cmd .= "-d " if $debugnodebug;
$cmd .= "-o " if $overwritenooverwrite;
$cmd .= "-p " if $printnoprint;
$cmd .= "-S \"d\" " if $disablenodisable;
$cmd .= "-C \"e\" " if $scriptnoscript;
$cmd .= "-U \"e\" " if $uselogfilenouselogfile;
$cmd .= "-N \"$name\" " if $name;
$cmd .= "-D \'\"$description\"\' " if $description;
$cmd .= "-L \"$minswrev\" " if $minswrev;
$cmd .= "-G \"$maxswrev\" " if $maxswrev;
$cmd .= "-B \"$benchmark\" " if $benchmark;

# if we have result type, put them into a single command
if ($#result > -1) {
    $first = 0;
    $cmd .= "-R \"";
    for $result (@result) {
	if ($first != 0) {
	    $cmd .= ":$result";
	} else {
	    $cmd .= $result;
	    $first = 1;
	}
    }
    $cmd .= "\" ";
}

# if we have fixture type, put them into a single command
if ($#fixture > -1) {
    $first = 0;
    $cmd .= "-F \"";
    for $fixture (@fixture) {
	if ($first != 0) {
	    $cmd .= ":$fixture";
	} else {
	    $cmd .= $fixture;
	    $first = 1;
	}
    }
    $cmd .= "\" ";
}

# if we have tester type(s), put them into a single command
if ($#tester > -1) {
    $first = 0;
    $cmd .= "-t \"";
    for $tester (@tester) {
	if ($first != 0) {
	    $cmd .= ":$tester";
	} else {
	    $cmd .= $tester;
	    $first = 1;
	}
    }
    $cmd .= "\" ";
}

$cmd .= " \"$test\" ";

print "$cmd\n";

system($cmd);
exit 0;


