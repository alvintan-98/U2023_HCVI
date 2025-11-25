#!/usr/bin/perl -w
#
#AUTHOR :  Akochi Agunwamba
#DATE   :  09/18/2002
#
#MODIFICATIONS:  Name      Date          Action
#                akochi    09/18/2002    Created and implemented basic framework
#                akochi    09/19/2002    added file processing
#                akochi    09/20/2002    added cex commands
#                akochi    09/23/2002    extended rm_stray_processes procedure to kill tio processes also
#                akochi    09/24/2002    added checks for presence of nicif process

# The cadencebifs_tests.pl script will take the *.tp files in $bif_testfiles_location, 
# generate a wrapper .tp file and run the Cadence BIF tests in the *.tp files.
#
# By convention, the name of each file will be <BIF_NAME>_bifs_tests.tp 
#      - e.g. strings_bifs_tests.tp.
# Each must have a procedure called run_<BIF_NAME>_tests that takes no 
# arguements but which calls all the tests in the <BIF_NAME>_bifs_tests.tp
#
# The results of the tests are stored in the file $dest_dir/$cadence_wrapper_prog_$tester.tio

use DirHandle;   # a class that makes manipulating directies easy
use Time::HiRes; # for the sleep procedure


#***************************************************************************************
# Some globals
#***************************************************************************************
my ($cadence_wrapper_prog_tp, $cadence_wrapper_prog_bak, $wrapper_tpfile_handle, $bif_testfiles_location, $dest_dir);
my ($user, $tester, $grep, $tiofile, $resultsfile);

$user = $ENV{USER};
#$tester = $user . "_sim";
$grep = "/usr/xpg4/bin/grep";
$ps = "/bin/ps";


#***************************************************************************************
# Install signal handlers
#***************************************************************************************
$SIG{INT} = \&clean_up;
$SIG{QUIT} = \&clean_up;
#$SIG{EXIT} =  \&clean_up;
$SIG{KILL} =  \&clean_up;
$SIG{PIPE} =  \&clean_up;
$SIG{SEGV} =  \&clean_up;



#***************************************************************************************
# This procedure does the following :
# 1. Verifies that the source and the destination directories exist.
# 2. Creates the wrapper .tp file and writes the auto-genrated code into it
# 3. Instantiates the tio client and re-directs its output to a file in the destination directory
# 4. Loads, executes, and unloads the program in the wrapper .tp file
# 5. Cleans up using the resatrt_tester utility
# 6. Displays the test results file
#***************************************************************************************
sub run_cadence_bif_tests
{
# Do initial checks and create the destination directory for the generated files
    unless(-e $bif_testfiles_location)
    {
	print "$bif_testfiles_location does not exist.\n EXITING ...\n";
	exit(0);
    }
    
    unless(-e $dest_dir)
    {
	print "$dest_dir does not exist. Creating $dest_dir ...\n";
	`mkdir $dest_dir`;
    }
    

    # bring the cadence wrapper file into being 
    $cadence_wrapper_prog_bak = $dest_dir . "/cadence_bif_tests.bak";
    $cadence_wrapper_prog_tp =  $dest_dir . "/cadence_bif_tests.tp";
#    print "Wrapper program file\t:\t" . $cadence_wrapper_prog_tp . "\n";
    if(-e $cadence_wrapper_prog_tp)
    {
	`/bin/rm -rf $cadence_wrapper_prog_tp`;
    }
    
    
# Create the cadence wrapper file that will used to run the tests
    `touch $cadence_wrapper_prog_bak`;
    populate_cadence_wrapper_prog();#$bif_testfiles_location, $dest_dir);
    

    # We did not want to generate a wrong call-back in "populate_cadence_wrapper_prog()" :
    system("mv $cadence_wrapper_prog_bak $cadence_wrapper_prog_tp");

 
    # instanciate the file to store the tio output from the tests
    $tiofile = $cadence_wrapper_prog_tp;
    $tiofile=~s/\.tp//;
    $tiofile = $tiofile . "_" .  $tester . ".tio";
    system("tio -t $tester > $tiofile &");
    
    
# Use CEX commands, load and start the Cadence BIF tests
    
    # load the program .. first make sure no other program is currently loaded
    system("cex -tester $tester -command load $cadence_wrapper_prog_tp -display");

    # start the program
    system("cex -tester $tester -command start");
    sleep(60);
    system("cex -tester $tester -command unload");

    # save summary info in results file
#    summary();

    # Clean up after the script
    clean_up();

}


#***************************************************************************************
# This procedure closes the tester processes and removes un-needed files
#***************************************************************************************

sub clean_up
{
    # First re-install the handlers (just in case ...)
    $SIG{INT} = \&clean_up;
    $SIG{QUIT} = \&clean_up;
#    $SIG{EXIT} =  \&clean_up;
    $SIG{KILL} =  \&clean_up;
    $SIG{PIPE} =  \&clean_up;
    $SIG{SEGV} =  \&clean_up;

    my ($sig) = @_;

    if(defined($sig))
    {
	print "\n\nOUCH! I was rudely interrupted by SIG$sig\nThe long habit of living indisposeth us for dying\n\t\t ... Tom Christiansen && Nathan Torkington (Perl CookBook, 1999, p. 590).\n";
    }

    print "\nCLEANING UP\n\n"; 

    # Kill all the tester processes
    system("restart_tester -k $tester");

    # Kill all the other stray processes started but not killed above
    rm_stray_processes();


    # Delete un-needed files
#    if(defined($dest_dir))
#    {
#	`/bin/rm -rf $dest_dir/*.mod` if -e $dest_dir;
#    }
       
    exit(0);
}


#***************************************************************************************
# This procedure removes/kills stray processes e.g. dataviewer, tio processes etc ...
#***************************************************************************************
sub rm_stray_processes
{
    my @stray_ps_names = ("dataview", "tio");

    foreach $stray_ps_name (@stray_ps_names)
    {
	print $stray_ps_name "\n";
	my @stray_ps = `$ps -ef | $grep -e $stray_ps_name | $grep -v grep`;
	foreach $ps_line  ( @stray_ps)
	{
	    @ps_line_arr = split(/\s+/, $ps_line);
#	print join("\t", @ps_line_arr) . "\n\n";
	    `kill -9 $ps_line_arr[2]`;
	}
    }
}

#***************************************************************************************
# This procedure opens the wrapper .tp file, and calls the various helper procedures to 
#    add needed elements to the file
#***************************************************************************************
sub populate_cadence_wrapper_prog
{
    my (@modfilelist);
    
    # Get the *.tp files in the test directory and save them as .mod files in the $dest_dir
    @modfilelist = generate_mod_files();#$bif_testfiles_location, $dest_dir);

    if(@modfilelist)
    {
	open(FH, "> $cadence_wrapper_prog_bak") or die "can't open $cadence_wrapper_prog_bak : $!";
	$wrapper_tpfile_handle = FH;
	
	# Write the modules that will be used for the tests to the wrapper file
	write_used_modules( @modfilelist);
	
	# Write the on_start procedure to the wrapper file
	write_on_start(@modfilelist);
	
	# Write the on_restart procedure to the wrapper file
	write_on_restart();
	
	# Write the on_stop procedure to the wrapper file
	write_on_stop();

	# Close the file
#	close($wrapper_tpfile_handle);
	close(FH);
    }

}



#***************************************************************************************
# This procedure takes a list of ".tp" files, and returns the same list with the 
#    extension changed to ".mod"
#***************************************************************************************
sub generate_mod_files
{
#    my ($bif_testfiles_location, $dest_dir) = @;
    my @tpfiles = get_tp_files($bif_testfiles_location);
    my (@modfiles, $modfile, $tpfile);

    foreach $tpfile (@tpfiles)
    {
#	if(is_compliant($tpfile))
#	{
#	    print $tpfile . "\n";
#	    $modfile = $tpfile;
#	    $modfile=~s/\.tp$/\.mod/;
#	    print $modfile . "\n";

	    # Now create the files	
#	    system("cp $bif_testfiles_location/$tpfile $dest_dir/$modfile");
#	    push(@modfiles, $dest_dir . "/" . $modfile);
#	}

	addtestprocedure($tpfile);
	$modfile = $tpfile;
	$modfile=~s/\.tp$/\.mod/;
	
	push(@modfiles, $dest_dir . "/" . $modfile);
    }
    
    return @modfiles;
}




sub addtestprocedure
{ 
    my($tpfile, $modfile, $line, $pattern, $name);

    $tpfile = shift(@_);

    # open the .tp file for reading
    open(FH1, "< $tpfile") or die "Cannot open $tpfile";

    $name = $tpfile;
    $name=~s/\.tp//;

    $modfile = "$dest_dir/$name.mod";
    system("touch $modfile");

    # open the mod file for writing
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



#***************************************************************************************
# This procedure obtains the .tp files contining the tests from the directory specified 
#    as 1st ARG to script
#***************************************************************************************
sub get_tp_files
{
    my $dirhandle = DirHandle->new($bif_testfiles_location) or die "Can't open $bif_testfiles_location";

    return sort                   # sort path names
	   grep { -f }            # choose only plain files
#           map { "$dest_dir/$_" }      # create full paths to the destination directory
           grep { /\.tp$/}       # get the *.tp files
           $dirhandle->read();    # read all the entries
}




#***************************************************************************************
# This procedure ensures that each .tp file meets the specs needed for them to be used 
#    in the code auto-generation
#***************************************************************************************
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



#***************************************************************************************
# This procedure writes the auto-generated "use modules" section to the wrapper .tp file
#***************************************************************************************
sub write_used_modules
{
    my (@filenames) = @_;
    foreach $filename (@filenames)
    {
#	print"The used module \t:\t $filename\n";
	print $wrapper_tpfile_handle "use module \"$filename\"\n";
    }
    print $wrapper_tpfile_handle "\n\n\n";
}



#***************************************************************************************
# This module writes the auto-generated "on_start" procedure to the wrapper .tp file
#***************************************************************************************
sub write_on_start
{
    my (@filenames) = @_;

    # Print the header for the on_start procedure
    print $wrapper_tpfile_handle "\nprocedure on_start\n\n";
    print $wrapper_tpfile_handle "-------------------------------------------------------------------------------------------\n\n";
    print $wrapper_tpfile_handle "-- This routine contains the actual sequence of test routines for the Cadence Built-In Functions\n\n";
    print $wrapper_tpfile_handle "body\n\n";

    # Print the body of the on_start procedure
    while(@filenames)
    {
	$filename = shift(@filenames);
	$filename=~s/\.mod$//;
#	print "file without ext\t:\t" . $filename . "\n";
	$filename = `basename $filename`;
	chomp($filename);
	print $wrapper_tpfile_handle "\trun_$filename\n"; # e.g for string_bifs_tests.tp, we have run_string_bifs_tests
#	print "\trun_" . $filename . "\n";
    }

    print $wrapper_tpfile_handle "\n\n";    
    print $wrapper_tpfile_handle "end_body";
    print $wrapper_tpfile_handle "\n\n\n";
}




#***************************************************************************************
# This procedure writes a "on_restart" procedure to the wrapper .tp file
#***************************************************************************************
sub write_on_restart
{
    print $wrapper_tpfile_handle "procedure on_restart\n";
    print $wrapper_tpfile_handle "-------------------------------------------------------------------------------------------\n\n";
    print $wrapper_tpfile_handle "--      This routine is executed any time the tester receives a restart\n";
    print $wrapper_tpfile_handle "\nbody\n\n";
    print $wrapper_tpfile_handle "\tstop\n\n";
    print $wrapper_tpfile_handle "end_body\n";
    print $wrapper_tpfile_handle "\n\n\n";
}


 
#***************************************************************************************
# This procedure writes a "on_restart" procedure to the wrapper .tp file
#***************************************************************************************
sub write_on_stop
{
    print $wrapper_tpfile_handle "procedure on_stop\n";
    print $wrapper_tpfile_handle "-------------------------------------------------------------------------------------------\n\n";
    print $wrapper_tpfile_handle "--      This routine is executed any time the tester receives a restart\n";
    print $wrapper_tpfile_handle "\nbody\n\n";
    print $wrapper_tpfile_handle "\tprintln(stdout,\"-------------------------PROGRAM FINISHED------------------------------------------\")\n\n";
#    print $wrapper_tpfile_handle "\tstop\n\n";
    print $wrapper_tpfile_handle "end_body\n";
    print $wrapper_tpfile_handle "\n\n\n";
}



use Getopt::Std;


 
#***************************************************************************************
# This procedure shows a summary of the results generated durng the tests
#***************************************************************************************
sub summary
{
    my ($resultsfile, @lines, @lines_out, $new_test_patt, $fail_patt, $pass_patt, $passed_flag, $index);




    $resultsfile = "$dest_dir/results.txt";
#    $tiofile = "/tmp/cadenceBifs/cadence_bif_tests_akochi_sim.tio";

    if(-e $resultsfile)
    {
	`/bin/rm -rf $resultsfile`;
    }
    
    
    open(FH1, "> $resultsfile") or die "Can't open $resultsfile\n";

    open(FH2, "< $tiofile") or die "Can't open $tiofile\n";

    @lines = <FH2>;

#    print join("\t", @lines) . "\n";

#    exit(1);

    @lines_out = 0;

    $new_test_patt = "called:";
    $fail_patt = "FAILED";
#    $pass_patt = "PASSES";
    $passed_flag = 1;

    $index = 0;

    while ($lines[$index])
    {
	$line = $lines[$index];

#	print $index . "\t:\t" . $line . "\n";

	if($line=~m/$fail_patt/)
	{
	    $line=~s/^\s+/\t/;
#	    print $line "\n";
	    push(@lines_out, $line);
	}
        $index++;		    
    }

    print "\n\nUpdating the results file : $resultsfile with :\n";
    print join("\n", @lines_out) . "\n";
    print FH1 @lines_out;

    close(FH1);
    close(FH2);

}



#***************************************************************************************
# parse command line arguments
#***************************************************************************************
sub parse_args
{

    if($#_  == -1 || $#_  == 0)
    { 
        &print_help; 
        exit(0);
    }

    # Work on the list of arguements
    print "\n";
   
    #***************************************************************************************
    # make sure the tester is up and cal-up the dataviewer. The sleep function is used to
    #   force a pause for the tester to come up
    #***************************************************************************************

    getopts("ht:s:d:"); #sets opt_t, opt_s, and opt_d

    if($opt_h)
    {
        &print_help; 
        exit(0);	
    }

    if($opt_t)
    {
	print "The -t option is present and specified tester is $opt_t. \n";
	$tester = $opt_t;
    }
    else
    {
	print "The -t option is absent. \n";	
	$tester = $user . "_sim";
    }


    if($opt_s)
    {
	$bif_testfiles_location = $opt_s;
    }
    else
    {
	$bif_testfiles_location = $ENV{PWD}; #.
    }


    if($opt_d)
    {
	$dest_dir = $opt_d;
    }
    else
    {
	$dest_dir = "/tmp/cadenceBifs/";
    }

    chomp($tester);
    chomp($bif_testfiles_location);
    chomp($dest_dir);

    print "The tester\t:\t$tester\n";
    print "The source directory for the test program files\t:\t$bif_testfiles_location\n";
    print "The destination directory for all generated files\t:\t$dest_dir\n";
     
     
    print "Clean up any stray $tester processes\n";
     
    system("restart_tester -k $tester");
    sleep(10);
    
    print "\nRe-starting tester\t:\t$tester\n";
     
    system("restart_tester $tester");
    
    print "\n";

    # After a pause for the processes to stabilize, we provide a visual for the user ...
    sleep(10);

    # Verify that the nicif process is up
    my $nicif_ps_count = `$ps -ef | $grep -c -e nicif-$tester | $grep -v grep`;

print "\n\nnicif count\t:\t$nicif_ps_count\n\n";

print "\n\nnicif count\t:\t`$ps -e | $grep -c -e nicif-$tester | $grep -v grep`\n\n";

    while ($nicif_ps_count == 0)
    {
	print "The nicif process for $tester is not up yet ... Hit CONTROL-C if you want to terminate\n";
	sleep(5);
	$nicif_ps_count = `$ps -ef | $grep -c -e nicif-$tester | $grep -v grep`;
    }

    system("dataviewer -t $tester&");

    # Now continue ...create files and run the tests for the cadence bifs after
    run_cadence_bif_tests();


    exit(0);
}




#***************************************************************************************
# Print Help
#***************************************************************************************

sub print_help
{
  print "\nUsage: cadencebifs_tests.pl [-t <TESTER_NAME>] [-s <SOURCE_DIR_FOR_TP_FILES>] [-d <DEST_DIR_FOR_GENERATED_FILES>]\n";
  print "e.g. cadencebifs_tests.pl -t akochi_sim -s /opt/ltx/releases/<BUILD_NAME>/sqa_evx/tapps/simulate/cadencebifs/ -d /tmp/cadencebifs/ \n\n"; 
  exit(1); 
}


#***************************************************************************************
# MAIN : Parse the user input and run the script
#***************************************************************************************
&parse_args(@ARGV);

#Display the contents of the output file
#`nedit $tiofile &`;
#`nedit $cadence_wrapper_prog &`;
#`xemacs $tiofile &`;
#`xemacs $cadence_wrapper_prog &`;

#system("nedit openfile.pl & ";
#exec("nedit openfile.pl &");
