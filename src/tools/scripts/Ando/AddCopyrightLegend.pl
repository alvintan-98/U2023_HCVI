#!/usr/bin/perl
# "@(#) 7/10/95 8.1 AddCopyrightLegend.pl LTX";
#
# To help with putting together my .uue stuff
#
# Usage: $0 <directory_to_peruse> <legalize-to-include>
#
# Lets get/check our passed parameters...
die "Usage: $0 <directory-to-peruse>\n" if $#ARGV != 1;
#
$dirname = $ARGV[0];
open (LSHANDLE, "ls -R1 $ARGV[0] |") || die "? Unable to do ls on $ARGV[0]: $!\n";
while ($line = <LSHANDLE>) {
    chop ($line);
    $dirfound = 0;

    # Lets see if we have a Directory name here...
    if ($line =~ /:$/) {
        $tmplen = length ($line);
        $tmpname = substr ($line, 0, $tmplen-1);
        if (-d $tmpname) {
            $dirname = $tmpname;
            $dirfound = 1;
            }
        }

    # If not a directory line, see if a file line...
    if (($dirfound == 0) && (length($line) > 0)) {

#$tmplen = length ($line);
#print "length is $tmplen\n";
#        print "$dirname\/$line\n";

        $tmpname = $dirname . "/";
        $tmpname = $tmpname . $line;
#        if (-f $tmpname) {
        if ((-f $tmpname) && ($tmpname !~ "/customer/CC/")) {
            $fondle = 0;
            $filename = $tmpname;
            # Is this a file we are supposed to change?
           if (($filename =~ /\.c$/) || ($filename =~ /\.cxx$/) || ($filename =~ /\.h$/)
           || ($filename =~ /\.hxx$/)) {
#            || ($filename =~ /.cxx$/)) {
print "Doing $filename\n";

                # Ready to put the legalize stuff in this file!
                `mv $filename /tmp/$line`;
                `cp $ARGV[1] $filename`;
                `cat /tmp/$line >>$filename`;
                `/usr/bin/rm /tmp/$line`;
                }
            }
        }
    }

