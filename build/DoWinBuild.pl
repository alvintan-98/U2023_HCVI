#!/usr/bin/perl
use strict;
use warnings;

BEGIN
{
	push (@INC, "\\\\et\\sw\\ActiveState\\ActivePerl\\lib");
}

use Getopt::Std;
use FileHandle;
use IPC::Open3;
use File::Basename;
use File::Copy;
use Net::Rsh;

# Setup defaults

my $PROGNAME   = basename($0);
my $archName   = getArchName();
my $buildType  = "opt";
my $buildName  = getOutput("cleartool.exe pwv -short");
my $hostname   = getOutput("hostname");
my $installDir = "\\\\et\\builds\\unison";
my $numCores   = $ENV{NUMBER_OF_PROCESSORS};
my $view       = getOutput("cleartool.exe pwv -short");
my $vobRoot    = getVobRoot();
my @allPhases  = ("build", "test", "install");
my @phases     = ("build", "test", "install");
my @original   = @ARGV;
my @dirList;
my $LOG_FH;
my $SUMMARY_FH;
my %ISSUES;
my $logLineNo;
my $startTime = time;

$ISSUES{"Info"}    = 0;
$ISSUES{"Error"}   = 0;
$ISSUES{"Warning"} = 0;
$ISSUES{"Failure"} = 0;

# This might modify the defaults

scanCommandLine();
my $logDir = "working\\$archName";

# Do what we have to do

setupEnv();
makeDir($installDir, "$buildName\\$logDir");
makeReleasesLink();
addStatusScript();
renameOldLogFiles();

# Build all the requested phases

openSummaryFile();
readDirlist();
build();
closeSummaryFile();


#-----------------------------------------------------------------------------
#
#-----------------------------------------------------------------------------

sub getOutput
{
	my ($cmd) = @_;

	my $output = `$cmd`;
	die $! if ($?);

	chomp($output);
	return $output;
}


#-----------------------------------------------------------------------------
#
#-----------------------------------------------------------------------------

sub getArchName
{
	my $arch = $ENV{PROCESSOR_ARCHITEW6432};
	$arch = $ENV{PROCESSOR_ARCHITECTURE} if (!defined($arch));

	my $ver  = getOutput("ver");
	$ver =~ /(\d+.\d+)/;

	return lc("$arch"."_windows_".$1);
}


#-----------------------------------------------------------------------------
#
#-----------------------------------------------------------------------------

sub getVobRoot
{
	my $vobs = `cleartool pwv -root`;
	$vobs = "V:\\".`cleartool pwv -s` if ($vobs eq "");
	chomp($vobs);

	$ENV{VOBS} = $vobs;
	return $vobs;
}


#-----------------------------------------------------------------------------
#
# Show help screen 
#
#-----------------------------------------------------------------------------

sub ShowHelp
{
	my $phases_str = join("\n\t", @phases);

print "
$PROGNAME [-name build_name] [-clean|-cleanall] [-g]
	
   Arguments:

   -name build_name     Name of the build to run (default: view name)
   -clean               Clean derived objects before build
   -cleanall            Clean all (except checked-out) files before build
   -g                   Build with debug information (debug build)

   Note: build phases (in order of build) are:\n\t$phases_str\n
";
}
#-----------------------------------------------------------------------------
#
#-----------------------------------------------------------------------------

sub scanCommandLine
{
	while (my $arg = shift(@ARGV))
	{
		if    ($arg eq "-clean")	{clean(0);}
		elsif ($arg eq "-cleanall")	{clean(1);}
		elsif ($arg eq "-h")		{&ShowHelp(); exit 0;}
		elsif ($arg eq "-g")		{$buildType = "dbg";}
		elsif ($arg eq "-name")		{$buildName = shift(@ARGV);}
		elsif ($arg eq "-install")	{print "Obsolete $arg ignored\n";}
		else						{die "Unrecognized argument $arg";}
	}
}


#-----------------------------------------------------------------------------
#
# If all is false, then removes only derived objects
# If all is true, then removes all private files apart from checkedout files
#
#-----------------------------------------------------------------------------

sub clean
{
	my ($all) = @_;
	my $command = "cleartool lsprivate";

	# What are we supposed to do?

	if ($all)
	{
		print "Removing all non-checkedout files and directories from the view\n";
	}
	else
	{
		$command .= " -do";
		print "Removing all derived objects from the view\n";
	}

	# Find all the files/directories to be removed 

	my (@files) = `$command`;

	deleteFiles(@files);

	# Finally delete the install directory hierarchy

	#system("rmdir /S $installDir\\$buildName") || die $!;
}


#-----------------------------------------------------------------------------
#
#-----------------------------------------------------------------------------

sub deleteFiles
{
	my (@files) = @_;

	# Delete them in reverse sorted order, so files within
	# a directory are deleted before the directory itself

	foreach my $file (sort {$b cmp $a} @files)
	{
		next if ($file =~ /checkedout/);
		chomp($file);

		if (-f $file)
		{
			unlink($file);
		}
		else
		{
			rmdir($file);
		}
	}
}


#-----------------------------------------------------------------------------
#
#-----------------------------------------------------------------------------

sub setupEnv
{
	# Have we initialized the environment before trying to build?

	my $found = 0;

	open(ENV, "set |") || die $!;
	while (<ENV>)
	{
		++$found if (/Platform=X64/);
		++$found if (/VisualStudioVersion=14.0/);
	}
	close(ENV);

	if ($found != 2)
	{
		print "Before executing this script, please run the following command:\n";
		print q["C:\Program Files (x86)\Microsoft Visual Studio 14.0\VC\vcvarsall.bat" amd64];
		exit(1);
	}

	# Setting this variable to have all clearcase printed dates in
	# YYYY-mm-ddTHH:MM format for easy parsing in future

	$ENV{CCASE_ISO_DATE_FMT} = 1;		

	# This is used by the packaging see /vobs/build/Windows/Packages
	$ENV{BUILDNAME} = $buildName;
}


#-----------------------------------------------------------------------------
#
#-----------------------------------------------------------------------------

sub readDirlist
{
	open(LIST, "top\\winlist.mk") || die $!;
	while (<LIST>)
	{
		next if (/^#/);

		if (/VOBS/)
		{
			s/.*VOBS./$vobRoot/;
			s/\\$//;
			chomp;

			push(@dirList, $_)
		}
	}
	close(LIST);
}


#-----------------------------------------------------------------------------
#
#-----------------------------------------------------------------------------

sub makeDir
{
	my ($base, $path) = @_;

	my @parts = split('\\\\', $path);
	foreach my $part (@parts)
	{
		$base .= "\\$part";
		if (! -e "$base")
		{
			mkdir($base) || die $!;
		}
	}
}


#-----------------------------------------------------------------------------
#
#-----------------------------------------------------------------------------

sub makeReleasesLink
{
	my $command = "rm -f /opt/ltx/releases/$buildName ; ln -s /csc/tools/sw/builds/unison/$buildName /opt/ltx/releases/$buildName";
	my $username = lc($ENV{USERNAME});
	my $host;

	open(CT, "cleartool.exe hostinfo -long |") || die $!;
	while (<CT>)
	{
		$host = "sj-seti" if (/Registry region: sj-windows/);
		$host = "nw-seti" if (/Registry region: ww-windows/);
	}
	close(CT);
	
	# Now run the actual command

	my $rsh = Net::Rsh->new();
	my @out = $rsh->rsh($host, $username, $username, $command);

	die @out if ($#out > 0);
}


#-----------------------------------------------------------------------------
#
#-----------------------------------------------------------------------------

sub addStatusScript
{
	my $src  = "$vobRoot/build/scripts/status";
	my $dest = "$installDir/$buildName/inhouse/x86_64_linux_3.10.0/bin/status";

	makeDir($installDir, "$buildName\\inhouse\\x86_64_linux_3.10.0\\bin");
	copyFile($src, $dest) if (! -e $dest);


	# make sure permissions are correct on status script
	# also, make a link to amd64_windows_10.0 for CentOS 7 users...
	my $command = "chmod 755 /csc/tools/sw/builds/unison/$buildName/inhouse/x86_64_linux_3.10.0/bin/status ; cd /csc/tools/sw/builds/unison/$buildName/working ; ln -s amd64_windows_10.0 x86_64_linux_3.10.0";
	my $username = lc($ENV{USERNAME});
	my $host;

	open(CT, "cleartool.exe hostinfo -long |") || die $!;
	while (<CT>)
	{
		$host = "sj-seti" if (/Registry region: sj-windows/);
		$host = "nw-seti" if (/Registry region: ww-windows/);
	}
	close(CT);
	
	# Now run the actual command

	my $rsh = Net::Rsh->new();
	my @out = $rsh->rsh($host, $username, $username, $command);

	die @out if ($#out > 0);
}

#----------------------------------------------------------------------------
#
# In Windows, rename and File::Copy move do not work reliably
#
#----------------------------------------------------------------------------

sub moveLogfile
{
	my ($from,$to) = @_;

	if ( -f $from )
	{
        	my ($dev,$ino,$mode,$nlink,$uid,$gid,$rdev,$size,
	            $atime,$mtime,$ctime,$blksize,$blocks) = stat($from);
		open IN,"<$from";
		open OUT,">$to";
		while (my $line = <IN>)
		{
  			print OUT $line;
		}
		close OUT;
		close IN;
		utime $atime, $mtime, $to;
		unlink $from;
	}
}

#----------------------------------------------------------------------------
#
# Backup all phase logs at once
#
#----------------------------------------------------------------------------

sub renameOldLogFiles
{
	for my $phase (@allPhases)
	{
		&moveLogfile("$installDir\\$buildName\\$logDir\\BuildLog-$phase.txt", "$installDir\\$buildName\\$logDir\\BuildLog-$phase.$startTime.txt");
	}
}

#-----------------------------------------------------------------------------
#
#-----------------------------------------------------------------------------

sub openSummaryFile
{
	&moveLogfile("$installDir\\$buildName\\$logDir\\BuildSummary.xml", "$installDir\\$buildName\\$logDir\\BuildSummary.$startTime.xml");
	&moveLogfile("$installDir\\$buildName\\$logDir\\ConfigSpec", "$installDir\\$buildName\\$logDir\\ConfigSpec.$startTime");

	#$SUMMARY_FH = new FileHandle;
	open($SUMMARY_FH, "> $installDir\\$buildName\\$logDir\\BuildSummary.xml") || die $!;
	autoflush $SUMMARY_FH 1;

	# Put some initial info into the summary file.

	print $SUMMARY_FH "<?xml version=\"1.0\"?>\n";
	print $SUMMARY_FH "<BuildSummary>\n";

	storeTime("Start", $startTime, "  ");

	# What are our command line arguments?

	print $SUMMARY_FH "  <CommandLine>\n";
	print $SUMMARY_FH "    <BuildName>$buildName</BuildName>\n";
	print $SUMMARY_FH "    <BuildLocation>$installDir</BuildLocation>\n";

	foreach my $arg (@original)
	{
		print $SUMMARY_FH "    <Argument>$arg</Argument>\n";
	}
	print $SUMMARY_FH "  </CommandLine>\n";

	# Dumping phase schedule

	print $SUMMARY_FH "  <Schedule>\n";

	for my $phase (@allPhases)
	{
		my $p = ucfirst($phase);	

		print $SUMMARY_FH "    <ScheduledTarget>\n";	
		print $SUMMARY_FH "      <Name>$p</Name>\n";
	
		my $run = scalar(grep(/$phase/, @phases)) ? "Yes" : "No";

		print $SUMMARY_FH "      <Run>$run</Run>\n";
		print $SUMMARY_FH "    </ScheduledTarget>\n"; 
	}

	print $SUMMARY_FH "  </Schedule>\n";

	# What is our environment?

	print $SUMMARY_FH "  <Environment>\n";
	foreach my $env (sort keys %ENV)
	{
		my $value = xmlQuote($ENV{$env});

		print $SUMMARY_FH "  <Variable>\n";
		print $SUMMARY_FH "    <Name>$env</Name><Value>$value</Value>\n";
		print $SUMMARY_FH "  </Variable>\n";
	}
	print $SUMMARY_FH "  </Environment>\n";

	# Write some info about the host

	my $version = getOutput("ver");
	$version =~ /(.*) \[(.*)]/;
	my $osName = $1;
	my $kernel = $2;

	my $modelName  = $ENV{PROCESSOR_IDENTIFIER};

	print $SUMMARY_FH "  <Host>\n";
	print $SUMMARY_FH "    <Name>$hostname</Name>\n";
	print $SUMMARY_FH "    <Os>\n";
	print $SUMMARY_FH "      <Name>$osName</Name>\n";
	#print $SUMMARY_FH "      <Release>$release</Release>\n";
	print $SUMMARY_FH "      <Kernel>$kernel</Kernel>\n";
	print $SUMMARY_FH "    </Os>\n";
	print $SUMMARY_FH "    <Processor>\n";
	print $SUMMARY_FH "      <ModelName>$modelName</ModelName>\n" if (defined($modelName));
	print $SUMMARY_FH "      <Processors>$numCores</Processors>\n";
	#print $SUMMARY_FH "      <CpuMhz>$cpuMhz</CpuMhz>\n" if (defined($cpuMhz));
	#print $SUMMARY_FH "      <Bogomips>$bogomips</Bogomips>\n" if (defined($bogomips));
	print $SUMMARY_FH "    </Processor>\n";
	#print $SUMMARY_FH "    <Memory>\n";
	#print $SUMMARY_FH "      <MemTotal>$memTotal</MemTotal>\n" if (defined($memTotal));
	#print $SUMMARY_FH "    </Memory>\n";
	print $SUMMARY_FH "  </Host>\n";

	# Save information about the view

	my $configSpec;
	open(CSOUT, ">$installDir\\$buildName\\$logDir\\ConfigSpec") || die $!;
	open(CS, "cleartool.exe catcs |") || die $!;
	while (my $line = <CS>)
	{
		print CSOUT $line;
		$configSpec .= $line;
	}
	close(CS);
	close(CSOUT);
	$configSpec = xmlQuote($configSpec);

        my $project  = xmlQuote(getOutput("cleartool.exe lsproject -cview"));
	my $activity = xmlQuote(getOutput("cleartool.exe lsactivity -cact"));

	print $SUMMARY_FH "  <ClearCase>\n";
	print $SUMMARY_FH "    <View>$view</View>\n";
	print $SUMMARY_FH "    <Project>$project</Project>\n";
	print $SUMMARY_FH "    <Activity>$activity</Activity>\n";
	print $SUMMARY_FH "    <ConfigSpec>\n$configSpec</ConfigSpec>\n";
	#print $SUMMARY_FH "    <ViewDetails>\n$viewDetails</ViewDetails>\n";
	#print $SUMMARY_FH "    <Private>\n";
	#print $SUMMARY_FH "      <DerivedObjects>$privateDos</DerivedObjects>\n";
	#print $SUMMARY_FH "    </Private>\n"; 
	print $SUMMARY_FH "  </ClearCase>\n";
}


#-----------------------------------------------------------------------------
#
#-----------------------------------------------------------------------------

sub closeSummaryFile
{
	print $SUMMARY_FH "  <Counts>\n";

	foreach my $severity ("Error", "Failure", "Warning", "Info")
	{
		print $SUMMARY_FH "    <$severity>$ISSUES{$severity}</$severity>\n";
	}

	print $SUMMARY_FH "  </Counts>\n";

	# How long did the whole build take?

	my $end = time;
	storeTime("End", $end, "  ");
	storeDuration($startTime, $end, "  ");

	print $SUMMARY_FH "</BuildSummary>\n";
}


#-----------------------------------------------------------------------------
#
#-----------------------------------------------------------------------------

sub build
{
	foreach my $phase (@phases)
	{
		buildPhase($phase);
	}
}


#-----------------------------------------------------------------------------
#
#-----------------------------------------------------------------------------

sub buildPhase
{
	my ($phase) = @_;

	# Write header info to the summary.

	my $start = time;
	print $SUMMARY_FH "  <Target>\n";
	print $SUMMARY_FH "    <Name>".ucfirst($phase)."</Name>\n";
	storeTime("Start", $start, "    ");

	# Open the phase's log file

	my $logFile = "$installDir\\$buildName\\$logDir\\BuildLog-$phase.txt";
	open(LOG_FH, "> $logFile") || die $!;
	autoflush LOG_FH 1;
	$logLineNo = 0;

	print "\n";
	print "-----------------------------------------------------------------------------\n";
	print "Building phase: $phase\n";
	print "-----------------------------------------------------------------------------\n";

	if ($phase ne "install")
	{
		# Build the phase in all directories

		foreach my $dir (@dirList)
		{
			logCommand($logFile, $dir, "clearmake.exe -C gnu -k -w --directory=$dir $phase");
		}
	}
	else
	{
		install("$vobRoot\\release", "$installDir\\$buildName");
	}

	# Write trailer info to the summary.

	my $end = time;
	storeTime("End", $end, "    ");
	storeDuration($start, $end, "    ");
	print $SUMMARY_FH "  </Target>\n";

	close(LOG_FH);
}


#-----------------------------------------------------------------------------
#
#-----------------------------------------------------------------------------

sub install
{
	my ($src, $dest) = @_;

	if (-d $src)
	{
		mkdir($dest);

		opendir(DIR, $src) || die $!;
		my @dirs = readdir(DIR);
		closedir(DIR);

		foreach my $dir (@dirs)
		{
			next if ($dir eq ".");
			next if ($dir eq "..");
			next if ($dir =~ /lost\+found/);
			next if ($dir =~ /bin/);
			next if ($dir =~ /\.ilk$/);
			next if ($dir =~ /\.exp$/);

			install("$src\\$dir", "$dest\\$dir")
		}
		#print "@dirs\n";
	}
	else
	{
		print LOG_FH "Copy $src $dest\n";
		copyFile($src, $dest);
	}
}


#-----------------------------------------------------------------------------
#
#-----------------------------------------------------------------------------

sub copyFile
{
	my ($src, $dest) = @_;
	my $buffer;

	open(INPUT, $src) || die $!;
	open(OUTPUT, "> $dest") || die $!;

	binmode INPUT;
	binmode OUTPUT;

	while (read(INPUT, $buffer, 65536) and print OUTPUT $buffer)
	{
	}
	die $! if ($!);

	close(OUTPUT);
	close(INPUT);
}


#-----------------------------------------------------------------------------
#
# Store a time value into the build summary.
#
#-----------------------------------------------------------------------------

sub storeTime
{
	my ($label, $time, $indent) = @_;

	my $lt = localtime($time);
	print $SUMMARY_FH "$indent<$label>\n";
	print $SUMMARY_FH "$indent  <Time>$lt</Time>\n";
	print $SUMMARY_FH "$indent  <Seconds>$time</Seconds>\n";
	print $SUMMARY_FH "$indent</$label>\n";
}


#-----------------------------------------------------------------------------
#
# Calculates and stores a duration into the build summary.
#
#-----------------------------------------------------------------------------

sub storeDuration
	{
	my ($start, $end, $indent) = @_;

	# How long did the build take?

	my $hours   = int(($end - $start) / 3600);
	my $minutes = int(($end - $start) / 60) % 60;
	my $seconds = ($end - $start) % 60;

	print $SUMMARY_FH "$indent<Duration>\n";
	print $SUMMARY_FH "$indent  <Hours>$hours</Hours>\n";
	print $SUMMARY_FH "$indent  <Minutes>$minutes</Minutes>\n";
	print $SUMMARY_FH "$indent  <Seconds>$seconds</Seconds>\n";
	print $SUMMARY_FH "$indent</Duration>\n";
}


#-----------------------------------------------------------------------------
#
#-----------------------------------------------------------------------------

sub logCommand
{
	my ($logFile, $dir, $command) = @_;

	my $pid = open3(0, \*CHILD_OUT, \*CHILD_OUT, "$command");

	while (<CHILD_OUT>)
	{
		++$logLineNo;
		print LOG_FH $_;
		checkIssues($dir, $logFile, $_);
	}
	close(CHILD_OUT);
	waitpid($pid, 0);
}


#-----------------------------------------------------------------------------
#
#-----------------------------------------------------------------------------

sub checkIssues
{
	my ($directory, $file, $msg) = @_;
	chomp($msg);

	if ($msg =~ /[Ee]rror\W/)
	{
		print "$directory - $msg\n";
		logIssueToSummary("Error", $directory, $file, $logLineNo, $msg);
	}
}


#-----------------------------------------------------------------------------
#
#-----------------------------------------------------------------------------

sub logIssueToSummary
{
	my ($severity, $directory, $file, $line, $msg) = @_;

	$file =~ s:\\:/:g;
	$file =~ s://et/builds/unison:/opt/ltx/releases:;
	$msg = xmlQuote($msg);

	print $SUMMARY_FH "    <Issue>\n";
	print $SUMMARY_FH "      <Severity>$severity</Severity>\n";
	print $SUMMARY_FH "      <Directory>$directory</Directory>\n";
	print $SUMMARY_FH "      <Logfile>$file</Logfile>\n";
	print $SUMMARY_FH "      <Line>$line</Line>\n";
	print $SUMMARY_FH "      <Message>$msg</Message>\n";
	print $SUMMARY_FH "    </Issue>\n";

	$ISSUES{$severity} += 1;
}


#-----------------------------------------------------------------------------
#
# Quote the string to be safe to place in XML file
#
# This is a partial implementation of XML::Quote's XmlQuote_min(). Rewritten
# in perl to avoid headache with installation of new CPAN module.
#
#-----------------------------------------------------------------------------

sub xmlQuote
{
	my $msg = shift;	

	# '"'==0x22	&quot;	
	# '&'==0x26	&amp;	
	# '\''==0x27	&apos;	
	# '<'==0x3C	&lt;	
	# '>'==0x3E	&gt;	

	# First & should be replaced, if any, otherwise we can get a mess

	$msg =~ s/\&/\&amp;/g;
	$msg =~ s/\"/\&quot;/g;
	$msg =~ s/\'/\&apos;/g;
	$msg =~ s/\</\&lt;/g;
	$msg =~ s/\>/\&gt;/g;

	return $msg;
}
