#!/usr/bin/perl -w
use strict;

use IO::File;

ProcessDebugDump($ARGV[0]);


#------------------------------------------------------------------------------
# Outputs and processes the objdump output from the .un.so and puts it into
# <library.un.so>.syms
sub ProcessDebugDump
{
    my $file = shift;
    my @lines = split(/\n/,`/usr/bin/objdump -l --disassemble $file`);
    return if (scalar @lines == 0); # Do nothing if the above command failed

    my ($addr,$func);   # Stores the current function and function offset
    my %table;          # Stores all the collected data for functions with file+line info
    my $offsetref;      # Stores current min and max offsets for a set of instructions

    my $currentFile = 0;
    my %files; # Map of file -> incrementing index
    my %fileLineCount; # Map of file -> line count

    foreach (@lines)
    {
        # 0000abcd <MangledSym>: - offset & mangled function name
        if (/^([a-f0-9]+) <([^<]+)>:/)
        {
            ($addr,$func) = (hex($1),$2);
        }
        # MangledSym(): - ignored
        elsif (/^[^\s\/]+\(/)
        {
        }
        # Instruction data, only need the offsets:
        # a1e0:	55                   	push   %ebp
        elsif (/^\s+([a-z0-9]+):/)
        {
            # Convert the hex offset to a base 10 value
            my $offset = hex($1);
            # Fill in the min offset if one isn't defined yet, or if the offset is less than it
            $$offsetref = $offset if (!defined $$offsetref || $offset < $$offsetref);
        }
        # File/line info:
        # /.../Libraries/AppsLib/....cpp:14
        elsif (/^([^ ]+):(\d+)$/)
        {
            my ($file,$line) = ($1,$2);
            # Ignore /usr headers, headers in the build (under unison/ltx/), and .mid.cpp files
            next if ($file =~ m#(?:^/dev/null|/usr/|/unison/ltx/.*?\.h$|\.mid\.cpp$)#);
            if (!exists $files{$file})
            {
                $files{$file} = $currentFile++;
                if (-f $file)
                {
                    my ($count) = split(/ /,`wc -l $file`);
                    $fileLineCount{$file} = $count if ($count =~ /^\d+$/);
                }
            }
            # If the file isn't as long as the line numbers show, skip them
            if (exists $fileLineCount{$file})
            {
                if ($line > $fileLineCount{$file})
                {
                    next;
                }
            }
            # Fill in the table, point to the above array so any changes done to it are referenced by the table
            my $fPos = $files{$file};
            # Creates a new array if needed, doesn't affect anything pointing to the old one
            $offsetref = \my $temp;
            push @{$table{$addr}},["$fPos\t$line",$offsetref ];
        }
    }
    # Open the output file under the same location as the .un.so with the .syms suffix
    my $out = IO::File->new($file.".syms","w+");
    if ($out)
    {
        print $out "# ver 1.0\n";
        my @files = sort {$files{$a} <=> $files{$b}} keys %files;
        foreach my $file (@files)
        {
            print $out "F\t" . $files{$file} . "\t$file\n";
        }
        # For each function,addr
        my @keys = keys %table;
        # Sort the keys by their address offsets
        @keys = sort {
            $a <=> $b
        } @keys;
        foreach my $func (@keys)
        {
            # Sort by min offset
            my @offsets = sort {${$a->[1]} <=> ${$b->[1]}} @{$table{$func}};
            foreach my $entry (@offsets)
            {
                my ($file, $offset) = (@$entry);
                # Output the func addr, filename position, & offset
                print $out "A\t$func\t$file\t$$offset\n";
                # The line is comma separated:
                # A,$FUNCADDR,$FILEINDEX,$LINE,$OFFSET
            }
        }
        # close the file
        $out->close;
    }
}
