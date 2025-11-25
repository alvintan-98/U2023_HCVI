#!/usr/bin/perl
#  Author:  Ed McLaughlin
#    Date: Aug 9. 1995
#
#  CheckSums file format:
#  CHECKSUMS "users note"
#  (blank line)
#  file_name  check_sum n_blocks
#     or
#  /path_name link_name
# ------------------------------------------
 
#  Initialize global variables.

#$cksum_file_name = "./CheckSums";
$cksum_file_name = "CheckSums";
$error_count = 0;
$file_count = 0;
$rel_path = "";
$show_progress = 0;
$comment = "";

#  Process all command line arguments.
#  the -make option set $make_flag true.
#  a full path name to the files to be check summed can be an argument.

#$make_flag = $no_cksum_file = ( ! -e $cksum_file ); # set true to make CheckSum file
$make_flag = 0;
$path= $ENV{"PWD"};
while ($arg = $ARGV[0]) {

    if ( $arg =~ "-make" ) { 
        $make_flag = 1;
    } elsif ( $arg =~ "-file" ) {
        shift;
        $cksum_file_name = $ARGV[0];
    } elsif ( $arg =~ "-note" ) {
        shift;
        $comment = $ARGV[0];
        $make_flag = 1;
    } elsif ( $arg =~ "-show" ) {
        $show_progress = 1;
    } elsif ( $arg =~ "-help" ) {
        &help;
        exit 0;
    } else {
        $path= $arg;
        if ( ! -e $path) { print "Directory ", $path, " doesn't exists\n" ; exit 1; }
    }
    shift ;
}

if ( $show_progress ) {
    print "make_flag: $make_flag \n";
    print "comment: $comment \n";
    print "cksum_file_name: $cksum_file_name \n";
    print "path: $path \n";
    print "show_progress: $show_progress \n";
}

#  Process the file set

if ( $make_flag ) {

    #  Make a check-sum file 

    open( CKSUM , ">" . $cksum_file_name );
    print CKSUM "CHECKSUMS \"$comment\"\n";
    
    &calc_sums;  #  Enter to process the top level directory entries

    close( CKSUM );

} else {

    #  Use the check-sum file and check the sums

    $p = $path;
    open( CKSUM , "$path/$cksum_file_name" ) || 
    open( CKSUM , $cksum_file_name ) || die "Can't open file $cksum_file_name for input.\n";
    $line = <CKSUM> ; # Skip header line 1 
    $line = <CKSUM> ; # Skip blank line 2 - the void initial $rel_path
    while ( <CKSUM> ) {

        if ( /^\// ) { # if the line starts with a \ it's a directory specification line.
            $p = $path . $_;
            chop ($p);
        } else {       # it a file name and check sum OR file name and link string.
            @line = split(' ',$_);  
            ($file_name, $ck_sum, $block) = @line;

            if ( ! defined( $block ) ) { # no block means a link string in ck_sum

                $stat = open( LS , "ls -l $p/$file_name |" );
                $_ = <LS>;
                close ( LS );
                s/^.+ -> //;

            } else {

                if ( $show_progress ) { 
                    print "$p/$file_name\n"; 
                }

                if ( -e "$p/$file_name" ) {
                    open ( SUM , "sum $p/$file_name |" );
                    $data = <SUM>;
                    @line = split(' ',$data);
                    if ( $line[0] != $ck_sum || $line[1] != $block ) { 
                        print "  Bad check-sum: $p/$file_name\n"; 
                        $error_count++; 
                    } 
                    close (SUM );
                } else {
                    print "  Can't open file: $p/$file_name\n";
                    $error_count++;
                }
            } 
            $file_count++;
        }
    }
    close( CKSUM );
    if ( $error_count != 0 ) {
        print STDERR "$0: $error_count error";
        if ( $error_count != 1 ) { print STDERR "s"; }
        print STDERR ", $file_count files processed.\n";
    }
}

if ( $error_count )
{
    exit 1;  #  Error exit
} else {
    exit 0;  #  Normal exit
}

# ------------------------------------------

sub calc_sums {

    local ( $p, $save_rel_path);
    local ( *DIR );
    print CKSUM "$rel_path\n";
    $p = $path . $rel_path;

    if ( -l $p ) { return; } # don't process links. Files would check-sumed twice. 

    opendir ( DIR, $p ) || die "Can't open directory: $p    \n";
    @all_files = grep ( ! /^\.\.?$/, readdir ( DIR ) ); # all file names but . & ..
    closedir( DIR );
    $dir_found = 0;

    #  Process all files that are NOT directories

    foreach $file_name ( sort @all_files ) {

        $file = "$p/$file_name";

        if ( ! -d $file ) {

            #  Process normal files, not directories.
            #  Don't process $cksum_file_name. We are writing it.

            if ( "$file_name" =~ /^$cksum_file_name$/ ) { next; }
            if ( $show_progress ) { print "$p/$file_name\n"; }
 
            $pf = "$p/$file_name";

            $stat = open ( SUM , "sum $pf  |" );
            $data = <SUM>;
            close ( SUM );
            if ( $data == undef ) {
                $data = "00000   0\n";
            }
            chop( $data );
            print CKSUM "$file_name \t $data \n" ;
            $file_count++;
        } 
    }

    #  process all files that are directories

    foreach $file_name ( sort @all_files ) {
        $file = "$p/$file_name";
        if ( -d $file ) {
            if ( ! -l $file ) {
                $save_rel_path = $rel_path;
                $rel_path =  "$rel_path/$file_name";
                &calc_sums;
                $rel_path = $save_rel_path;
            }
        }
    }
}
# ------------------------------------------
sub help
{
    print "\n";
    print "Usage:\n";
    print "CheckSum.pl [-help]|[-file file_name][-make][-note \"comment\"][-show][ directory ]\n";
    print "\n";
    print "This perl script is used to validate the integrity of the file set\n";
    print "at \"directory\". If \"directory\" is not specified, the current\n";
    print "working directory is used. All files and sub-directories are processed.\n";
    print "\n";
    print "To use, run CheckSum.pl with the -make or -note option. This writes a\n";
    print "check-sum file containing the name and checksum of each file in the\n";
    print "file set. ";
    print "\n";
    print "Later, to insure the files have not been altered, run CheckSum.pl\n";
    print "again with the check-sum file.  All files will be checked\n";
    print "against the checksum values in the check-sum file.\n";
    print "Links are checked to insure the link pointer string has not been altered.\n";
    print "\n";
    print "Options:\n";
    print "\n";
    print "-help   This help text is displayed.\n";
    print "\n";
    print "-make \n";
    print "        The check-sum file is  written. Its default name is \"CheckSums\".\n";
    print "\n";
    print "-note \"comment\" \n";
    print "        The same as \"-make\" except the comment is appended to the first\n";
    print "        line of check-sum file.\n";
    print "\n";
    print "-file file_name\n";
    print "        Overrides the default file name \"CheckSums\" with file_name.\n";
    print "\n";
    print "-show \n";
    print "        The path/name of each file is displayed when processed.\n";
    print "\n";
    print "\"directory\" \n";
    print "        \"directory\" is a full path name to the file set. The default directory\n";
    print "        is the current working directory.\n";
    print "\n";
    print "        The check-sum file is a plan text file. It begins with the word\n";
    print "        CHECKSUMS followed by an optional comment ( see -note option ).\n";
    print "        A blank line follows. Each remaining lines is either a relative \n";
    print "        path name or a file name followed by 2 integers generated by the\n";
    print "        UNIX \"sum\" command.\n";
}
