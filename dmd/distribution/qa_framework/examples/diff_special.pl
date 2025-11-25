#! /usr/bin/perl

use Cwd;

$testlog = "testlog";
$result = NONE;
my $file1 = "RT_SA_3BIT_SCAN_2BRD.out";
my $file2 = "RT_SA_3BIT_SCAN_2BRD.golden";

#Read in a file and process the results
#store the result in $result
$diff = mydiff($file1, $file2);
if ($diff == 0) {
	$result = PASS;
}
else {
	$result = FAIL;
	"*Total Differences: " . $diff . "*\n";
}

open TESTLOG, ">>$testlog" or die "can't open $testlog: $!";
$currWorkDir = &Cwd::cwd();
@CWD = split('/',$currWorkDir);
$testname = pop(@CWD);

#if the test fails, ask the user for additional information about this test
if ($result =~ /FAIL/) {
	#print our results to the log
	print TESTLOG "$testname, diamond, $currWorkDir, 1.0, $result\n";
}
#if the test pass, print the results to the log
else {
	print TESTLOG "$testname, diamond, $currWorkDir, 1.0, $result\n";
}
#give the user some time to review the results.
close TESTLOG;
exit $diff;

#diffs argument 1 with argument 2, skipping lines containing keywords
sub mydiff{
	#list of ignored keywords, lines containg these words will be ignored, this is case sensitive
	@ignorelist = ("job dir", "^\n", "Using configuration file");
	my $file1 = shift;
	my $file2 = shift;

	open FILE1 , "<$file1";
	open FILE2 , "<$file2";

	@data2 = <FILE2>;
	@data1 = <FILE1>;
	if (@data2 == 0) {
		print "\n*$file2 is empty*\n";
		$temp = <STDIN>;
		exit;
	}
	if (@data1 == 0) {
		print "\n*$file1 is empty*\n";
		$temp = <STDIN>;
		exit;
	}
	$line = 0;
	$skip = 0;
	$diffcount = 0;
	#go through the first file
	foreach $current (@data1) {
		$skip = 0;
		foreach $ignore (@ignorelist) {
			#skip lines containing ignore keywords in file2
			if (@data2[$line] =~ /$ignore/) {
				$line++;
			}
			#skip lines containing ignore keywords in file1
			if ($current =~ /$ignore/) {
				$skip = 1;
			}
		}
		if ($skip) {
			next;
		}
		if (@data2[$line] ne $current) {
			print "Diff Failed at line $line:\n  Found:\t$current  Expected:\t@data2[$line]\n";
			$diffcount++;
		}
		$line++;
	}
	close FILE1;
	close FILE2;
	return $diffcount;
}
