#!/usr/bin/perl
# Used to process FPGA images 
# destination plugin/config area.
# Parse the FPGA image specification file passed by argument 1 in (typically CdbInstrumentDepends.xml")
use strict;

if ( @ARGV != 2 )
{
    die " arguments needed:\n -d10 <file> \n -optional <file> \n -required <file> \n -revision <file> <revision> \n";
}

print $ARGV[2];
my $command  = $ARGV[0];
my $filename = $ARGV[1];
open(my $fh, '<:encoding(UTF-8)', $filename)
    or die "Could not open file '$filename' $! \n";

if ($command eq "-d10")
{
    D10fpga();
}
elsif ($command eq "-optional")
{
    Optional();
}
elsif ($command eq "-required")
{
    Required();
}
else
{
    die "Unknown argument $command \n";
}
print "\n";
exit(0);

sub D10fpga
{
    my $name;
    while (my $row = <$fh>)
    {
        chomp $row;
        my $loc = index($row, "CdbInstrumentDepends");
        if($loc != -1)
        {
            $loc = index($row, "NAME");
            if($loc != -1)
            {
                $row = substr($row, $loc+6);
                $loc = index($row, "\"");
                $name = substr($row,0,$loc);
            }
        }
        else
        {
            $loc = index($row, "CdbInstrumentFwInstall");
            if($loc != -1)
            {
                $loc = index($row, "F:");
                if($loc != -1)
                {
                    $row = substr($row, $loc+2);
                    $loc = index($row, "\"");
                    my $path = substr($row,0,$loc);
                    if( -e "$name/$name.pdf")
                    {
                       # print("$name/$name.pdf")
                    }
                    #getFiles("$name/Xilinx");
                    print "$name/$path\n";
                    #getFiles("$name/$path");
                }
            }
        }
    }
}

sub Optional
{
    while (my $row = <$fh>)
    {
        chomp $row;
        if(CommentCheck($row) == 1)
        {
            my $loc = index($row, "CdbInstrumentFwInstall");
            if($loc != -1)
            {
                $loc = index($row, "\$");
                if($loc == -1)
                {
                    my $path = getPath($row);
                    print "$path\n";
                }
            }
        }
    }
}

sub Required
{
    while (my $row = <$fh>)
    {
        chomp $row;
        if(CommentCheck($row) == 1)
        {
            my $loc = index($row, "CdbInstrumentFwInstall");
            if($loc != -1)
            {
                $loc = index($row, "\$CUSTOMER_DIR");
                if($loc != -1)
                {
                    my $path = getPath($row);
                    print "$path\n" ;
                }
            }
        }
    }
}

sub getPath
{
    my $loc = index($_[0], "fpga")+5;
    my $trim = substr($_[0],$loc);
    $loc = index($trim, "\"");
    $trim = substr($trim,0,$loc);
    return $trim;
}
sub CommentCheck
{
    my $loc = index($_[0], "<!--");
    if($loc == -1)
    {
        return 1;
    }
    else
    {
        return -1;
    }
}

sub getFiles
{
    my $dir = $_[0];
    if(-d $dir)
    {
        opendir (DIR, $dir) or die $!;
        while (my $file = readdir(DIR))
        {
            if (-d "$dir/$file")
            {
                if($file ne "." && $file ne "..")
                {
                    print "$dir/$file\n";
                    getFiles("$dir/$file");
                }
            }
            else
            {
                print "$_[0]/$file\n";
            }
        }
    }
    else
    {
        print "$dir\n";
    }   
}

