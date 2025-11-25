#!/usr/bin/perl
# USAGE: writable_string_fixer.pl < input > output
#        writable_string_fixer.pl input > output
#        writable_string_fixer.pl input output
# * For the first two forms:
# *   DO NOT use the same output file as the input file or you'll end 
# *   up with a zero length file due to it using unix-style <>'s
# Example: writable_string_fixer.pl < creation.cxx > tmp
# Example: writable_string_fixer.pl creation.cxx > tmp
# Example: writable_string_fixer.pl creation.cxx creation.cxx
# 

use strict;
use FileHandle;

my $text;
my $out = *STDOUT;

if (scalar @ARGV >= 1)
{
    open(F,$ARGV[0]) || die $!;
    local ($/) = undef;
    $text = <F>;
    close(F);
    if (scalar @ARGV == 2)
    {
        $out = new FileHandle $ARGV[1], "w+";
    }
}
else
{
    local ($/) = undef;
    $text = <STDIN>;
}


sub filter
{
    my $args = shift;
    my $fun = shift;
    if ($args =~ m/"/o)
    {
        my @args = split(",",$args);
        if ($fun eq "BX_CONVERT")
        {
            foreach(@args)
            {
                if ($_ =~ m#^(\s*)\(char\*\) ("(?:.*)") /\* Fix for -Wwrite-strings \*/$#o)
                {
                    $_ = "$1$2";
                }
            }
        }
        else
        {
            foreach(@args)
            {
                if ($_ =~ /^(\s*)("(?:.*)")$/o && $_ !~ /\s*\(String\)/o)
                {
                    $_ = "$1(String) $2 /* Fix for -Wwrite-strings */";
                }
            }
        }
        return join(",",@args);
    }
    elsif ($fun eq "BX_CONVERT" && $args =~ /(, *char *\*){2}/)
    {
        $args =~ s/(, *)(char *\*)/\1const \2/g;
        return $args;
    }
    else
    {
        return $args;
    }
}

$text =~ s#((BX_CONVERT|Xm[^( ]+) ?\()([^;]+)(\);)#$1.filter($3,$2).$4#ge;
if ($text =~ /static\s+char\s+\*\s*SCCS/)
{
  die "File contains SCCS - REMOVE IT\n"; 
}
# $text =~ s#static\s+char\s+\*\s*SCCS#static const char *SCCS#g;
print $out $text;


#my $varName = "tmpString";
#my $max = 0;

#while($text =~ m/(Xm[^( ]+ ?\()([^;]+)\);/og)
#{
#    my ($function,$args) = ($1,$2);
#    if ($args =~ m/"([^\r\n]+?)",/so)
#    {
#        my $arg = $1;
#        my $tmp = length($arg);
#        $max = $tmp if ($tmp > $max);
#        print $function;
#        print "$args\n";
#        print ");\n";
#    }
#}

#$max++; # Account for null terminator

#if ($text =~ s#(Widget\nCreatemain_window\(Widget parent\)\n{)#\1\n    char     $varName\[$max\]; // Buffer for writable strings#)
#{
#    print $text;
#}
#else
#{
#    print "Nothing to do\n";
#}

