#!/usr/bin/perl
#
# This script is used to load, run and unload .eva test programs. To be able to
# run them fast, some of the .tp programs are regrouped and restructed so that 
# a new wrapper .tp program is created to represent many of these .tp programs. 
# Thus, a single load, run and unload will be performed instead of many of these
# oerations. However, some of the .eva/.tp programs require special treatment. 
#So these programs have to be run separately and cannot be grouped together.

# Here is the way to create a wrapper .tp program. The script takes the *.tp
# files in $src_dir, then generate *.mod files in $mod_dir. It creates a wrapper 
# .tp file using these *.mod files. 

# After the wrapper program is created, the script loads the wrapper .eva file (
# wrapper .tp file) and runs all the tests defined in the *.tp files at $src_dir.
# Finally, it unloads the wrapper .eva program. Then it will start loading all the
# .eva programs under $src_dir/eva_programs, run and unload them.

# The results are stored in the pmos_test.actual file under $src_dir


# Revision History:
# 09/18/2005  carol  modified to work on linux
# 04/20/2005  carol modified to work on ex_fx1_sim
# 10/04/2004  thuha modified to get tester type.
# 04/20/2004  lily  modified to run .eva programs other than the wrapper one
# 10/20/2003  lily  saved the result file in the source directory
# 08/15/2003  lily  added to output the test results
# 04/25/2003  lily  modified to generate the tio output
# 03/20/2003  lily  created and modified based on a program originally written by Akochi
 

use DirHandle;   # for manipulating directories
use Time::HiRes; # for the sleep procedure
use Getopt::Std; # for the use of switch/option

#global var
my ($wrapper_prog_tp, $wrapper_prog_bak, $wrapper_tpfile_handle, $src_dir, $mod_dir);
my ($fiolib_dir, $demodulation);
my ($host_os, $user, $tester, $grep, $tiofile, $comparefile, $resultsfile);
my (@tmptpfiles);

$ENV{LD_LIBRARY_PATH} = "/ltx/lib:$ENV{LD_LIBRARY_PATH}";
$user = $ENV{USER};
$host_os = $ENV{osType};
if($host_os ne "SunOS")
{
    $grep = "/bin/grep";
}
else
{
    $grep="/usr/xpg4/bin/grep";
}
$ps = "/bin/ps";
$TESTER = $ENV{DB_TESTER};

# Install signal handlers
$SIG{INT} = \&clean_up;
$SIG{QUIT} = \&clean_up;
#$SIG{EXIT} =  \&clean_up;
$SIG{KILL} =  \&clean_up;
$SIG{PIPE} =  \&clean_up;
$SIG{SEGV} =  \&clean_up;


# program starts here

&prepare(@ARGV);

# call up the dataviewer. 
system("/ltx/com/dataviewer -t $tester&");

#create files and run the tests
&run_tests();

&check_results();

exit(0);

#*****************************************************************
# parse and make sure the tester is in the good state
#*****************************************************************
sub prepare
{

    #parse user input and check the list of arguements
    print "\n";   
    getopts("t:s:d:"); #sets opt_t, opt_s, and opt_d

    if($#_  == -1 || $#_  == 0)
    { 
        print "\nUsage: alignment.pl [-t <TESTER_NAME>] [-s <SOURCE_DIR>] -d <MOD_DIR_FOR_GENERATED_FILES>]\n";
      print "example: alignment.pl -t lily_sim -s /user/lily/pmos -d /tmp/pmos \n\n";
        exit(0);
    }

    if($opt_t)
    {
	$tester = $opt_t;
    }
    else
    {
	$tester = $user . "_sim";
    }

    if($opt_s)
    {
	$src_dir = $opt_s;
    }
    else
    {
	$src_dir = $ENV{PWD}; 
    }

    if($opt_d)
    {
	$mod_dir = $opt_d;
    }
    else
    {
	$mod_dir = "/tmp/pmos";
    }

    chomp($tester);
    chomp($src_dir);
    chomp($mod_dir);


    print "The tester\t:\t$tester\n";
    print "The source directory for the test program files\t:\t$src_dir\n";
    print "The mod directory for all generated files\t:\t$mod_dir\n";
     
    print "Kill tester $tester \n";    
    system("/ltx/com/restart_tester -k $tester");
    sleep(10);
    
    print "\nRe-starting tester\t:\t$tester\n";     
    system("/ltx/com/restart_tester $tester");    
    print "\n";

    # The sleep function is used to force a pause for the tester to come up
    sleep(10);

    # Verify that the nicif process is up
    my $nicif_ps_count = `$ps -ef | $grep -c -e nicif-$tester | $grep -v grep`;
    #print "\n\nnicif count\t:\t$nicif_ps_count\n";

    #print "\nnicif count\t:\t`$ps -e | $grep -c -e nicif-$tester | $grep -v grep`\n";

    while ($nicif_ps_count == 0)
    {
	print "The nicif process for $tester is not up yet ... Hit CONTROL-C if you want to terminate\n";
	sleep(5);
	$nicif_ps_count = `$ps -ef | $grep -c -e nicif-$tester | $grep -v grep`;
    }


}



#****************************************************************************
# Load, execute, and unload the test program
#*****************************************************************************
sub run_tests
{
# Do initial checks and create the mod directory for the generated files
    unless(-e $src_dir)
    {
	print "$src_dir does not exist.\n EXITING ...\n";
	exit(0);
    }
    
    unless(-e $mod_dir)
    {
	print "$mod_dir does not exist. Creating $mod_dir ...\n";
	`mkdir $mod_dir`;
    }
    
#create file and dir for fiolib and demodulation testing
    $fiolib_dir = "/tmp/pmos";
    chomp($fiolib_dir);
    unless(-e $fiolib_dir)
    {
	print "$fiolib_dir does not exist. Creating $fiolib_dir ...\n";
	`mkdir $fiolib_dir`;
    }

    $demodulation = "$src_dir" ."/binary_11Mbps_8kpts_demodulation";
    `/bin/cp $demodulation /tmp/pmos/binary_11Mbps_8kpts_demodulation`;
    
# define the wrapper files and vp eva file
    $wrapper_prog_eva = $src_dir . "/all_tests.eva";
    $wrapper_prog_bak = $src_dir . "/all_tests.bak";
    $wrapper_prog_tp =  $src_dir . "/all_tests.tp";

    $vp_ck_eva = "$src_dir/vp_ck_dir" . "/vp_ck.eva";

# delete the wrapper .tp file every time before creating the new wrapper .tp file
    if(-e $wrapper_prog_tp)
    {
	`/bin/rm -rf $wrapper_prog_tp`;
    }
       
# Create the wrapper file that will be used to run the tests
    `touch $wrapper_prog_bak`;
    populate_wrapper_prog(); 
   
    system("mv $wrapper_prog_bak $wrapper_prog_tp");

# instanciate the file to store the tio output from the tests    
    $tiofile = $src_dir . "/all_tests";

# delete the .tio file every time before creating new one
    if(-e $tiofile)
    {
	`/bin/rm -rf $tiofile`;
    }

    if(-e $comparefile)
    {
	`/bin/rm -rf $comparefile`;
    }

    `touch $tiofile`;
    $tiofile = $tiofile . "_" .  $tester . ".tio";
    system("/ltx/com/tio -t $tester > $tiofile &");
    
    $comparefile = $src_dir ."/pmos_test_" . $TESTER . ".actual";
   `touch $comparefile`;
    system("/ltx/com/tio -t $tester > $comparefile &");

# Use CEX commands, load and start all the tests in $src_dir  
    system("/ltx/com/cex -tester $tester -command load $wrapper_prog_eva -display");
    system("/ltx/com/cex -tester $tester -command start");
    sleep(60);
    system("/ltx/com/cex -tester $tester -command unload");

    sleep(2);

# Load and start tests in vp_ck_dir under $src_dir
    system("/ltx/com/cex -tester $tester -command load $vp_ck_eva -display");
    system("/ltx/com/cex -tester $tester -command start");
    sleep(10);
    system("/ltx/com/cex -tester $tester -command unload");

    &clean_up();

}


#*****************************************************************************
# kill the tester and associated test processes
#*****************************************************************************
sub clean_up
{
    # First re-install the handlers (just in case ...)
    $SIG{INT} = \&clean_up;
    $SIG{QUIT} = \&clean_up;
    $SIG{KILL} =  \&clean_up;
    $SIG{PIPE} =  \&clean_up;
    $SIG{SEGV} =  \&clean_up;

    my ($sig) = @_;

    if(defined($sig))
    {
    	print "\n interrupted by SIG$sig\n";
    }

    system("/ltx/com/restart_tester -k $tester");

    # Kill all the remaining stray processes
    rm_stray_processes();
       
    exit(0);
}


#******************************************************************************
# Kill stray processes (dataviewer/tio)
#******************************************************************************
sub rm_stray_processes
{
    my @stray_ps_names = ("dataview", "/tio");

    foreach $stray_ps_name (@stray_ps_names)
    {
	my @stray_ps = `$ps -ef | $grep -e $stray_ps_name | $grep -v grep`;
	foreach $ps_line ( @stray_ps)
	{
            #print $ps_line."\n"; #debug
	    @ps_line_arr = split(/\s+/, $ps_line);
	    if($host_os ne "SunOS")
	    {  
	    	`kill -9 $ps_line_arr[1]`;
            }
            else
            {
	        `kill -9 $ps_line_arr[2]`;
            }
	}
    }
}

#***************************************************************************************
# Create the wrapper .tp program from all the separated .tp test programs
#***************************************************************************************
sub populate_wrapper_prog
{
    my (@modfilelist);
    
    # Get the *.tp files in the test directory and save them as .mod files in the $mod_dir
    @modfilelist = generate_mod_files();

    if(@modfilelist)
    {
	open(FH, "> $wrapper_prog_bak") or die "can't open $wrapper_prog_bak : $!";
	$wrapper_tpfile_handle = FH;
	
	write_use_module( @modfilelist);	
	write_on_start(@modfilelist);	
	write_on_restart();	
	write_on_stop();

	close(FH);
    }

}


#******************************************************************************
#  Generate the .mod files from .tp files. 
#******************************************************************************
sub generate_mod_files
{
    my (@tpfiles);
    if ($TESTER ne 'FX1')
    {
        @tpfiles = get_tp_files($src_dir);
    }
    else
    {		
	@tpfiles = get_tp_files_fx1($src_dir);	
    }

    my (@modfiles, $modfile, $tpfile);
        
    foreach $tpfile (@tpfiles)
    {	
	addtestprocedure($tpfile);
	$modfile = $tpfile;
	$modfile=~s/\.tp$/\.mod/;
	
	push(@modfiles, $mod_dir . "/" . $modfile);
    }
    
    return @modfiles;
}




sub addtestprocedure
{ 
    my($tpfile, $modfile, $line, $pattern, $name);

    $tpfile = shift(@_);

    open(FH1, "< $tpfile") or die "Cannot open $tpfile";

    $name = $tpfile;
    $name=~s/\.tp//;

    $modfile = "$mod_dir/$name.mod";
    system("touch $modfile");

    open(FH2, "> $modfile") or die "Cannot open $modfile";

    $pattern = "^\s*procedure on_start\s*";
    print $tpfile . "\n";
    while(<FH1>)
    {
	$line = $_;
	if($line=~m/$pattern/)
	{
	    $line = "procedure run_$name\n";
	}
	print FH2 $line;
    }

    close(FH1);
    close(FH2);
}

#******************************************************************************
# Get the .tp files that contains the tests from the source directory 
#******************************************************************************
#Get tp files for nonfx1 testers 
sub get_tp_files
{
    my $dirhandle = DirHandle->new($src_dir) or die "Can't open $src_dir";

    return sort                   # sort path names
	   grep { -f }            # choose only plain files
    #map { "$mod_dir/$_" }      # create full paths to the mod directory
           grep { /\.tp$/}       # get the *.tp files
           $dirhandle->read();    # read all the entries
}

#Get tp files for fx1 tester
sub get_tp_files_fx1
{
    my @tpfiles = get_tp_files($src_dir);
    
    foreach $tpfile (@tpfiles)
    {
	if (($tpfile ne 'bestfit.tp') && ($tpfile ne 'sms_bif_calls.tp') && ($tpfile ne 'calcfct.tp'))
	{
	    push @tmptpfiles, $tpfile;
	    
	}
	else
	{ }	
    }
    #print "Here are the tp files in tmptpfiles list: \n";
    #print "@tmptpfiles\n";
    return @tmptpfiles;
}
#******************************************************************************
#Check each .tp file that meets the specs needed for it to be used 
#    in the code auto-generation
#******************************************************************************
sub is_compliant
{
    my $filename = shift(@_);

    # 1 -> no match, 0 -> match found, 2 -> file not accessible (even if match is found)
    my $not_matched = system("$grep -e 'run_$filename' $filename");
    my $backup_file_ck = $filename=~m/\~$/;

    # Now, verify that the files are OK to use
    if($not_matched == 1 && $backup_file_ck)
    {
	return 0;
    }	
    else
    {
	return 1;
    }    
}


#******************************************************************************
# Create the auto-generated "use module" section in the wrapper .tp file
#******************************************************************************
sub write_use_module
{
    my (@filenames) = @_;

    print $wrapper_tpfile_handle "\n\n";

    foreach $filename (@filenames)
    {
	print $wrapper_tpfile_handle "use module \"$filename\"\n";
    }

    print $wrapper_tpfile_handle "\n\n";
}


#******************************************************************************
# Generate the auto-generated "procedure on_start" in the wrapper .tp file
#******************************************************************************
sub write_on_start
{
    my (@filenames) = @_;

    # Print the header for the on_start procedure
    print $wrapper_tpfile_handle "\nprocedure on_start\n\n";
    print $wrapper_tpfile_handle "-----------------------------------------------------------------\n\n";
    print $wrapper_tpfile_handle "-- This routine contains the actual sequence of all test routines for alignment tests\n\n";
    print $wrapper_tpfile_handle "body\n\n";

    # Print the contents of the on_start procedure
    while(@filenames)
    {
	$filename = shift(@filenames);
	$filename=~s/\.mod$//;
	$filename = `basename $filename`;
	chomp($filename);
	print $wrapper_tpfile_handle "\trun_$filename\n";
#	print "\trun_" . $filename . "\n";
    }

    print $wrapper_tpfile_handle "\n\n";    
    print $wrapper_tpfile_handle "end_body";
    print $wrapper_tpfile_handle "\n\n\n";
}


#***************************************************************************************
# Generate a "on_restart" procedure in the wrapper .tp file
#******************************************************************************
sub write_on_restart
{
    print $wrapper_tpfile_handle "procedure on_restart\n";
    print $wrapper_tpfile_handle "-------------------------------------------------------------\n\n";
    print $wrapper_tpfile_handle "--   This routine is executed when the tester receives a restart\n";
    print $wrapper_tpfile_handle "\nbody\n\n";
    print $wrapper_tpfile_handle "\tstop\n\n";
    print $wrapper_tpfile_handle "end_body\n";
    print $wrapper_tpfile_handle "\n\n\n";
}
 
#***************************************************************************************
# This procedure writes a "procedure on_stop" to the wrapper .tp file
#***************************************************************************************
sub write_on_stop
{
    print $wrapper_tpfile_handle "procedure on_stop\n";
    print $wrapper_tpfile_handle "--------------------------------------------------------------\n\n";
    print $wrapper_tpfile_handle "--  This routine is executed when the tester receives a stop\n";
    print $wrapper_tpfile_handle "\nbody\n\n";
    print $wrapper_tpfile_handle "\tprintln(stdout,\"-------------------PROGRAM FINISHED---------------------------\")\n\n";

    print $wrapper_tpfile_handle "end_body\n";
    print $wrapper_tpfile_handle "\n\n\n";
}


#******************************************************************************
# Check the test results
#******************************************************************************
sub check_results
{
    my ($line, $pass_pattern, $fails);

    open(INFILE, $tiofile) or die "Can't open $tiofile\n";

    $pass_pattern = "Failed\s+Tests\s+0";
    $fails = 0;

    $line = <INFILE>;

    while ($line ne "")
    {

	if($line=~m/$pass_pattern/)
	{
	    $fails = $fails + 0;
	}
	else
	{
	    $fails = $fails + 1;
	}
      
	$line = <INFILE>;
    }

    open(OUTFILE, "> $RESULT_FILE") or die "Can't open $RESULT_FILE\n";
 
    if ($fails == 0)
    {
	print "The whole test passed \n";
	print OUTFILE "Pass\n"; 
    }
    else
    {
        print "$fails tests failed. \n";
	print OUTFILE "Fail\n";
    }

    close(OUTFILE);
    close(INFILE);


}


