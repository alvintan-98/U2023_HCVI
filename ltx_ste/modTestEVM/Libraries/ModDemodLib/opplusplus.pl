#!/user/tools/linux/Development/perl/latest/bin/perl

use 5.10.0;
use strict;
use IO::File;
use File::Copy;
use Term::ANSIColor;

my $red = color 'bold red';
my $norm = color 'reset';
my $bold = color 'bold white';

my $errorlog = $ARGV[0];

die "Usage: $0 errors.log" unless -f $errorlog;


my $log = IO::File->new($errorlog,"r");
my $curdir;

my %reported;
my %problems;
my %headers;
my $lastgcc;
while (<$log>)
{
    if (/Entering directory `([^']+)'/)
    {
        $curdir = $1;
    }
    elsif (m#/g\+\+4? (.+)$#)
    {
        $lastgcc = $1;
    }
    elsif (/^\s*([^:]+):(\d+): error: no 'operator\+\+\(int\)'/)
    {
        my ($file,$line) = ($1,$2);
        my $fullpath = $file;
        if ($file !~ m#^/#)
        {
            $fullpath = $curdir ."/". $file;
        }
        my @includes;
        while ($lastgcc =~ /-I([^ ]+)/g)
        {
            my $include = $1;
            if ($include =~ /^([^{]*){([^}]+)}([^ ]*)$/)
            {
                my ($pre,$list,$post) = ($1,$2,$3);
                map { push @includes, $pre . $_ . $post } split(/,/,$list);
            }
            else
            {
                push @includes, $include;
            }
        }
        next if (exists $problems{$fullpath} && exists $problems{$fullpath}{$line});
        $fullpath = $headers{$file} if exists $headers{$file};

        if (-f $fullpath)
        {
            $problems{$fullpath}{$line} = 1;
        }
        elsif ($file !~ m#^/#)
        {
            my $found = 0;
            foreach (@includes)
            {
                if (-f $_ . "/" . $file)
                {
                    $headers{$file} = $_;
                    $problems{$_}{$line} = 1;
                    $found = 1;
                    last;
                }
            }
            if (!$found)
            {
                warn "${red}Could not locate: $file${norm}" unless exists $reported{$file};
                $reported{$file} = 1;
            }
        }
        else
        {
            warn "${red}Could not locate: $file${norm}" unless exists $reported{$file};
            $reported{$file} = 1;
        }
    }
}

say "\n";

say "Files needing updates:";
foreach (keys %problems)
{
    say "  $_: " . join(",",keys %{$problems{$_}});
}


foreach my $path (keys %problems)
{
    say;
    my $bak = 0;
    while (-f "${path}.bak.${bak}")
    {
        ++$bak;
    }
    copy($path, "${path}.bak.${bak}" );
    say "Backing up '${bold}$path${norm}' to '${bold}${path}.bak.${bak}${norm}'";

    my @lines;
    {
        my $file = IO::File->new($path,"r");
        if ($file)
        {
            @lines = <$file>;
        }
        else
        {
            warn "  ${red}Could not open $path${norm}";
            next;
        }
    }
    my $changed = 0;

    foreach my $line (keys %{$problems{$path}})
    {
        my $text = $lines[$line-1];
        $lines[$line-1] =~ s/\b([^ \+-]+)(\+\+|--)/\2\1/g;
        if ($text eq $lines[$line-1])
        {
            warn "  ${red}Could not find code to change on line $line${norm}";
            next;
        }
        $changed = 1;
        say "  Line $line: Changing:";
        say "    $text";
        say "  Into:";
        say "    ".$lines[$line-1];
    }
    if ($changed)
    {
        my $file = IO::File->new($path, "w");
        if ($file)
        {
            print $file join("",@lines);
        }
        else
        {
            warn "  ${red}Could not write to $path${norm}";
            next;
        }
    }
    else
    {
        warn "  ${red}No changes made to $path${norm}";
    }
}
say;
