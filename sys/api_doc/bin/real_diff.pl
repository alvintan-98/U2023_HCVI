#!/usr/bin/perl -w
#
use File::Basename;

sub Usage {
print $where_out "\n$error_msg\n
Usage:
$0 [-h[elp]] <file name> <file name> [ -v[erbose] ]

 This script is intended to diff two .h files only for stuff that matters.
 The diff screens out Doxygen content, spaces, blank lines, etc., then
 runs diff on the condensed files.
 
 -verbose Print interim activities
 
"  
}

my $got_file1 = 0;
my $got_file2 = 0;
my $verbose = 0;
my $in_filename1 = "";
my $in_filename2 = "";
my $suffix1 = "stripped";
my $suffix2 = "unspaced";
my $entry = "";
my $path = "";

&Get_prog_and_path;

# parse the arguments
while (@ARGV){
    $arg = shift (@ARGV);
        
    if ($arg =~ /-v(erbose)?/) {
        $verbose = 1; }

        
    # if it's a request for help then print it
    elsif ($arg =~ /^(-h(elp)?)|(-\?)$/ ) {
        $error_msg = "";
        $where_out = "STDOUT";
        &Usage;
        exit 0;
        }
        
    elsif ( ! $got_file1 ) {
        $in_filename1 = $arg;
        $got_file1 = 1;
        }
    
    elsif ( ! $got_file2 ) {
        $in_filename2 = $arg;
        $got_file2 = 1;
        }
    
    # otherwise the argument is unrecognized, bail out
    else {
        $error_msg = "Error! Unrecognized argument $arg";
        &Bailout;
        }
    }

if (( ! $got_file1 ) || ( ! $got_file1 )) {        
    $error_msg = "Error! Missing file argument";
    &Bailout;
}

########################################################################
my $cmd = "";
my $file1pass1 = "/tmp/".basename($in_filename1)."_1.".$suffix1;
my $file2pass1 = "/tmp/".basename($in_filename2)."_2.".$suffix1;
my $sts = 0;

&Do_Doxy_clean;
&Space_cadet($file1pass1);
&Space_cadet($file2pass1);
$cmd = "diff " . $file1pass1.".".$suffix2 . " " . $file2pass1.".".$suffix2;
    ($verbose) && print STDOUT "Command is $cmd\n";
if ((system ($cmd)) == 0) {
    $sts = 0;
    print STDOUT "No meaningful differences found.\n";}
else {
    $sts = 1;
    }
unlink( <$file1pass1*>, <$file2pass1*> );
exit $sts;
########################################################################

sub Bailout {
    $where_out = "STDERR";
    &Usage;
    exit 1;
}

sub Do_Doxy_clean {

$cmd = "perl " . $path . "Doxy_clean -f " . $in_filename1 . " -o " . $file1pass1;
    ($verbose) && print STDOUT "Command is $cmd\n";
$sts = system ($cmd) && die "ERROR!: Doxy_clean failure\n    $in_filename1,\n   - quitting\n";
$cmd = "perl " . $path . "Doxy_clean -f " . $in_filename2 . " -o " . $file2pass1;
    ($verbose) && print STDOUT "Command is $cmd\n";
$sts = system ($cmd) && die "ERROR!: Doxy_clean failure\n    $in_filename2,\n   - quitting\n";

}

sub On_every_line {

    if ($entry) {
        #($verbose) && print STDOUT "Before: $entry\n";
        # remove leading spaces:
        $entry =~ s|^\s*||;
        # remove trailing spaces:
        $entry =~ s|\s*$||;
        # remove excess empty spaces:
        $entry =~ s|\s+| |g;
        #($verbose) && print STDOUT "After : $entry\n";
    }
}

sub Space_cadet () {
my $in_filename = $_[0];
    open(FILEIN, "<$in_filename")  || die "ERROR!: Could not open file for reading\n    $in_filename,\n   - quitting\n";
    open(FILEOUT, ">$in_filename.$suffix2")  || die "ERROR!: Could not open file for writing\n    $in_filename.$suffix2,\n   - quitting\n";
        ($verbose) && print STDOUT "Opened $in_filename, $in_filename.$suffix2\n";
    
    while ( $entry = <FILEIN> ) {
        # copy input file content to output file, while looking for
        # spaces to omit

        # Delete empty lines:
        while ( ($entry) && ( $entry =~ /^\s*$/ )) {
            $entry = <FILEIN>;
            }

        &On_every_line;
        ($entry) && print FILEOUT "$entry\n";

        }

    close(FILEIN);
    close(FILEOUT);

}

sub Get_prog_and_path {
    ($name, $path, $ext) = fileparse($0,'\..*');
    $prog = $name.$ext;
        ($verbose) && print STDOUT "Found $path $prog\n";
}
