#!/usr/bin/perl -w
use strict;
use Cwd;

#------------------------------------------------------------------------------
#
# This script requires multiple passes to run.
#
#   1.  Run:
#       DoPrivateBuild <view> <disk> -cleanall -g -low -skip doc -longtest "PRECXX=/vobs/build/scripts/simplify-include-hierarchy.pl -create"
#       This will create multiple file.inc-hier, file.asm-gold and
#       file.cmd-line files. One per created .o file.
#
#   2.  /vobs/build/scripts/simplify-include-hierarchy.pl -merge
#       This will merge all the inc-hier files and prints out a depth-first
#       traversal of the includes (i.e: the first things that are printed out
#       depend on nothing else) into /vobs/build/include-order.txt. It will
#       also print who includes each file into /vobs/build/included-by.txt.
#
#   3a. Repeat the following command for every source file listed in
#       /vobs/build/include-order.txt:
#       /vobs/build/scripts/simplify-include-hierarchy.pl -fix <source-file> ...
#
#   3b. Repeat the following command for every source file listed in
#       /vobs/build/include-order.txt:
#       /vobs/build/scripts/simplify-include-hierarchy.pl -recurse <source-file> ...
#
#   4.  DoPrivateBuild <view> <disk> -g -low -skip doc -longtest "PRECXX=/vobs/build/scripts/simplify-include-hierarchy.pl -check"
#       This will check that the latest asm files are identical to the gold
#       ones. Search for "Error: assembly file does not match" errors in
#       the build log files.
#
#   5.  If everything is good and the build has all zeros, then deliver all the
#       changed files.
#
#------------------------------------------------------------------------------

select(STDERR);
$| = 1;
select(STDOUT);
$| = 1;

# Global variables

my $arg = shift(@ARGV);
my $commandLine = join(' ', @ARGV);
my @includePaths; # Remove ??
my $sourceFile;
my %doneFiles;
my %depths;
my %dependsOn;
my %includedBy;
my $useMultiThreading = 1; # Set to 0 for debugging

# Some dumb command-line processing

if ($arg eq "-create")
{
    CreateFile();
}
elsif ($arg eq "-merge")
{
    MergeFiles();
}
elsif ($arg eq "-fix")
{
    FixFiles();
}
elsif ($arg eq "-recurse")
{
    RecursivelyFixFiles();
}
elsif ($arg eq "-check")
{
    CheckFile();
}
else
{
    die "Unknown argument $arg";
}

exit(0);


#------------------------------------------------------------------------------
#
# This will create file.inc-hier, file.asm-gold and file.cmd-line.
#
# Prints what includes what into <file>.inc-hier.$$
# For example, if a.cpp includes a.h which includes b.h:
#
#   a.cpp:  a.h
#   a.h:    b.h
#
# Creates the gold assembly file for future comparisions.
#
# Saves the command line into file.cmd-line.$$ so it can be re-run in 
# future passes.
#
#------------------------------------------------------------------------------

sub CreateFile
{
    ScanArgs(@ARGV);
    my $absSourceFile = Cwd::abs_path($sourceFile);

    # Make sure we can compile the original file. This also
    # creates a real .o file so the build can continue.

    $commandLine =~ s/\"/\\\"/g;
    my $status = system($commandLine) >> 8;
    exit($status) if ($status != 0);

    # Save the command line
 
    open(OUTPUT, "> $absSourceFile.cmd-line.$$") || die $!;
    print OUTPUT Cwd::abs_path(".")."\n";
    print OUTPUT "$commandLine\n";
    close(OUTPUT);

    # Now print the include hierarchy

    my @paths = FindIncludedPaths();

    open(OUTPUT, "> $absSourceFile.inc-hier.$$") || die $!;
    PrintIncludeHierarchy($absSourceFile, @paths);
    close(OUTPUT);

    # Finally create the gold assembly file

    MakeAsm("$absSourceFile.asm-gold.$$", $commandLine);
}


#------------------------------------------------------------------------------
#
#------------------------------------------------------------------------------

sub ScanArgs
{
    my (@array) = @_;

	while ($#array >= 0)
	{
		my $arg = shift(@array);

		if ($arg =~ /^\-/)
		{
			if ($arg =~ /^\-I(.*)/)	
			{
                my $path = $1;
                push(@includePaths, $path);
			}
            elsif ($arg eq "-o")
            {
                shift(@array);   # Skip the output filename
            }
		}
		else
		{
			$sourceFile = $arg;
		}
	}
}


#------------------------------------------------------------------------------
#
#------------------------------------------------------------------------------

sub PrintIncludeHierarchy
{
    my ($file, @paths) = @_;

    $file = Cwd::abs_path($file);
    return if ($file =~ /^\/usr/);

    $file =~ /(.*)\//;
    my $curDir = $1;

    # Avoid doing the same file multiple times
    # if it is included from multiple parents.

    return if (defined($doneFiles{$file}));
    $doneFiles{$file} = 1;

    # Read the file in one go, avoids nested open files.

    open(FILE, $file) || die "$file: $!";
    my @lines = <FILE>;
    close(FILE);

    # Now scan each line of the file to find #include statements.

    my $skip = 0;
    foreach my $line (@lines)
    {
        $line =~ s/\/\/.*//;
        $skip = 1 if ($line =~ /\/\*/);
        $skip = 0 if ($line =~ /\*\//);
        next if ($skip);

        if ($line =~ /^\s*#include\s+[\"<]([^">]*)[\">]/)
        {
            my $include = $1;
            my $path = MatchPath($include, $curDir, @paths);
            next if ($path eq "");

            $path = Cwd::abs_path($path);
            next if (!defined($path));
            print OUTPUT "$file\t$path\n";

            # Recurse

            PrintIncludeHierarchy($path, @paths);
        }
    }
}


sub MatchPath
{
    my ($file, $curDir, @paths) = @_;

    return $file if ($file =~ /^\//);   # Already an absolute path?

    foreach my $path (@paths)
    {
        if ($path =~ /\/\Q$file\E$/)
        {
            return $path;
        }
    }

    return "$curDir/$file" if (-e "$curDir/$file");

    return "";
}


#------------------------------------------------------------------------------
#
# Locates a #included file.
#
#------------------------------------------------------------------------------

sub FindFile
{
    my ($parent, $file, $silent) = @_;

    foreach my $dependent (keys %{$dependsOn{$parent}})
    {
        return $dependent if ($dependent =~ /.*$file$/);
    }

    return $file;
}


#------------------------------------------------------------------------------
#
#------------------------------------------------------------------------------

sub FindIncludedPaths
{
    my %paths;

    # Remove things we don't want from the command-line

    my $preCmd = $commandLine;
    $preCmd =~ s/\-o \S+//;
    $preCmd =~ s/-g //;
    $preCmd =~ s/-include \S+//;    # Ignore pre-compiled headers

    # Now run the parser and sanitize its output
 
    open(PRE_IN, "$preCmd -E -o - |") || die $!;
    while (<PRE_IN>)
    {
        if (/^#\s+\d+\s+\"(.*)\"/)
        {
            $paths{$1} = 1;
        }
    }
    close(PRE_IN);

    return sort keys(%paths);
}


#------------------------------------------------------------------------------
#
#------------------------------------------------------------------------------

sub MakeAsm
{
    my ($filename, $asmCmd) = @_;
    my @lines;

    # Remove things we don't want from the command-line

    $asmCmd =~ s/\-o \S+//;
    $asmCmd =~ s/-g //;
    $asmCmd =~ s/-include \S+//;    # Ignore pre-compiled headers

    # Sometimes paths appear in the assembly output

    $asmCmd =~ /(\S+\.[cia]\S*)/;
    my $srcPath = $1;
    my $srcFilename = $srcPath;
    $srcFilename =~ s/.*\///;

    # Now run the assembler and sanitize its output
 
    open(ASM_IN, "$asmCmd -S -o - 2>&1 |") || die $!;
    while (<ASM_IN>)
    {
        if (/^(\s+cmpl\s+)(\S+), (\S+)$/)
        {
            if ($2 le $3)
            {
                push(@lines, "$1$2, $3\n");
            }
            else
            {
                push(@lines, "$1$3, $2\n");
            }
        }
        elsif (/_GLOBAL_.*_[0-9A-F]+_/)
        {
        }
        elsif (/\.string\s\"\w+\s+\d+\s\d\d\d\d\"/)  # Ignore dates
        {
        }
        elsif (/\.string\s\"\d\d:\d\d:\d\d\"/)  # Ignore times
        {
        }
        elsif (/\.string\s\"\d* *\w+\s+\d+\s\d+\s\d\d:\d\d:\d\d\"/)  # Ignore dates and times
        {
        }
        elsif (/\.file\s\d+\s\".*\"/)    # Ignore clang .file directives
        {
        }
        elsif (/\s*\.cfi_lsda/)
        {
        }
        elsif (/\s*\.uleb128/)
        {
        }
        elsif (/\s*\.align\s/)
        {
        }
        elsif (/\s*\.loc\s/)
        {
        }
        elsif (/\s*\.section\s+\.rodata\s/)
        {
        }
        elsif (/UTL_FunctionPointer_/)
        {
        }
        elsif (/^\# \d+/)
        {
        }
        elsif (/^\s+#DEBUG_VALUE:/)
        {
        }
        elsif (/\@object$/)
        {
            # Skip global variable initializers because they can lead to lots of false positives

            <ASM_IN>;
            <ASM_IN>;
            <ASM_IN>;
        }
        elsif (/__static_initialization_and_destruction.*\@function/)
        {
            # Skip static variable initialization because it can lead to lots of false positivies too

            while (<ASM_IN>)
            {
                last if (/\.cfi_endproc/);
            }
        }
        elsif (/^\s*\.section\s*\.debug_info/)
        {
            # Skip debug info

            while (<ASM_IN>)
            {
                last if (/^\s*.section/);
            }
        }
        else
        {
            s/$srcPath/srcPath/g;
            s/$srcFilename/srcFilename/g;

            s/\.L\w*/.L12345/;
            s/\$\d+,/\$1234,/;
            # s/boost_se_guard_t_\d+/boost_se_guard_t_12345/;

            push(@lines, $_);
        }
    }
    close(ASM_IN);

    # Finally save the sanitized output

    open(ASM_OUT, "> $filename") || die $!;
    foreach my $line (@lines)
    {
        print ASM_OUT $line;
    }
    close(ASM_IN);
}


#------------------------------------------------------------------------------
#
#------------------------------------------------------------------------------

sub MergeFiles
{
    my @private = `cleartool lsprivate`;
    foreach my $file (@private)
    {
        next if ($file !~ /inc-hier/);
        next if ($file =~ /@@/);
        chomp($file);

        open(FILE, $file) || die "Cannot merge $file: $!";
        while(<FILE>)
        {
            if (/(\S+)\s*(\S+)/)
            {
                ++$dependsOn{$1}{$2};
                ++$includedBy{$2}{$1};
            }
        }
        close(FILE);
    }

    # Walk the tree

    foreach my $file (sort keys %dependsOn)
    {
        SetDepth($file);
    }

    open(OUTPUT, "> /vobs/build/include-order.txt") || die $!;

    foreach my $file (sort keys %depths)
    {
        print OUTPUT "$depths{$file}\t$file\n" if (!SkipFile($file));
    }

    close(OUTPUT);

    # Also print the included-by info. Not really needed but we have the info for free.

    open(OUTPUT, "> /vobs/build/included-by.txt") || die $!;

    foreach my $file (sort keys %includedBy)
    {
        foreach my $key (sort keys %{$includedBy{$file}})
        {
            print OUTPUT "$file $key\n";
        }
    }

    close(OUTPUT);
}


#------------------------------------------------------------------------------
#
#------------------------------------------------------------------------------

sub SetDepth
{
    my ($file) = @_;

    if (!defined($depths{$file}))
    {
        $depths{$file} = 0;

        foreach my $dependent (sort keys %{$dependsOn{$file}})
        {
            my $depth = SetDepth($dependent) + 1;
            $depths{$file} = $depth if ($depth > $depths{$file});
        }
    }

    return $depths{$file};
}


#------------------------------------------------------------------------------
#
#
#------------------------------------------------------------------------------

sub SkipFile
{
    my ($file) = @_;

    # Skip 3rd-party stuff

    return 1 if ($file =~ /^\/vobs\/bldtools\/opensource\//);
    return 1 if ($file =~ /^\/vobs\/dmd\/distribution\//);
    return 1 if ($file =~ /^\/vobs\/lc-comp\/csg_build\//);
    return 1 if ($file =~ /^\/vobs\/lc-comp\/csg_core\//);
    return 1 if ($file =~ /^\/vobs\/lc-comp\/csg_platform\//);
    return 1 if ($file =~ /^\/vobs\/stage0\//);
    return 1 if ($file =~ /^\/vobs\/vendor\//);

    # Skip some customer meta include files.

    return 1 if ($file =~ /UnisonApplicationDrivers.h/);
    return 1 if ($file =~ /UnisonBIFs.h/);
    return 1 if ($file =~ /UnisonDiag.h/);
    return 1 if ($file =~ /UnisonDiagnosticDrivers.h/);
    return 1 if ($file =~ /UnisonEnums.h/);
    return 1 if ($file =~ /Unison.h/);
    return 1 if ($file =~ /UnisonIncludeDiag.h/);
    return 1 if ($file =~ /UnisonInclude.h/);
    return 1 if ($file =~ /UnisonObjects.h/);

    # Skip windows stuff, these files should probably just be deleted.

    return 1 if ($file =~ /StdAfx.h/);

    # Skip versioned files and derived files

    return 1 if ($file =~ /\@\@/);
    return 1 if ($file =~ /x86_64_linux/);

    # Quick hack, this causes an infinite loop

    return 1 if ($file =~ /HSIO_LapisToLodiTest.cxx/);

    # If we get here then the file is ok to be modified.

    return 0;
}


#------------------------------------------------------------------------------
#
# Recursively fix a list of files.
#
#------------------------------------------------------------------------------

sub RecursivelyFixFiles
{
    # Try to fix each file specified on the command-line

    foreach my $file (@ARGV)
    {
        RecursivelyFixFile($file);
    }
}


#------------------------------------------------------------------------------
#
# Recursively fix a file.
#
# Returns 1 if successful, 0 if failure
#
#------------------------------------------------------------------------------

sub RecursivelyFixFile
{
    my ($file) = @_;
    my %sums;

    # Remember the state of any currently checked-out files

    my @checkedout = `cleartool lsco -cview -avo -short`;
    foreach my $f (@checkedout)
    {
        chomp($f);
        $sums{$f} = `/usr/bin/sum $f`;
    }

    print "------------------------------------------------------------------------------\n";
    print "Recursively fixing: $file\n";
    print "------------------------------------------------------------------------------\n";

    if (system("/vobs/build/scripts/simplify-include-hierarchy.pl -fix $file") != 0)
    {
        print "Error: recursively fixing $file failed\n";
        return;
    }

    $sums{$file} = `/usr/bin/sum $file`;   # We've already fixed this one
    my $changed;

    do
    {
        $changed = 0;
        my @checkedout = `cleartool lsco -cview -avo -short`;

        foreach my $f (@checkedout)
        {
            chomp($f);

            my $sum = `/usr/bin/sum $f`;
            if (!defined($sums{$f}) || ($sums{$f} ne $sum))
            {
                system("/vobs/build/scripts/simplify-include-hierarchy.pl -fix $f");
                $sums{$f} = `/usr/bin/sum $f`;
                $changed = 1;
            }
        }
    }
    while ($changed);
}


#------------------------------------------------------------------------------
#
# Fix a list of files.
#
#------------------------------------------------------------------------------

sub FixFiles
{
    # Read in who includes whom. Used later when propagating changes.

    open(FILE, "/vobs/build/included-by.txt") || die $!;
    while(<FILE>)
    {
        /(\S+)\s*(\S+)/;
        ++$dependsOn{$2}{$1};
        ++$includedBy{$1}{$2};
    }
    close(FILE);

    # Try to fix each file specified on the command-line

    foreach my $file (@ARGV)
    {
        if (SkipFile($file))
        {
            print "------------------------------------------------------------------------------\n";
            print "Skipping: $file\n";
            print "No need to fix this file.\n";
            print "------------------------------------------------------------------------------\n";
        }
        elsif (!defined($includedBy{$file}) && !defined($dependsOn{$file}))
        {
            print "------------------------------------------------------------------------------\n";
            print "Skipping: $file\n";
            print "This file is not referenced anywhere.\n";
            print "------------------------------------------------------------------------------\n";
        }
        else
        {
            print "------------------------------------------------------------------------------\n";
            print "Fixing:   $file\n";
            print "------------------------------------------------------------------------------\n";

            FixFile($file);
        }
    }
}


#------------------------------------------------------------------------------
#
# This will attempt to remove unnecessary #include statements from a file and
# propagate them to all files which include the modified file.
#
#------------------------------------------------------------------------------

sub FixFile
{
    my ($file) = @_;

    # Find all the different -D flavors of command line
    # that are used to compile with the file

    undef(%doneFiles);
    my @builtBy = WalkBuiltBy($file);

    my %flavors;
    foreach my $built (@builtBy)
    {
        my @cmdLineFiles = `ls $built.cmd-line.*`;
        foreach my $cmdLineFile (@cmdLineFiles)
        {
            chomp($cmdLineFile);
            my $flavor = GetFlavor($cmdLineFile);
            $flavors{$flavor} = $cmdLineFile;
        }
    }

    system("cleartool co -nc $file");
    my @sourceLines = ReadSourceFile($file);

    # Make sure the unchanged version still compiles.

    my @cmdLineFiles = keys %flavors;
    my $numFlavors = $#cmdLineFiles + 1;
    print "Confirming that the original file compiles\n";

    if (CheckCompile($file, \%flavors, 1, @sourceLines) != 0)
    {
        print "Error: original file doesn't compile, can't reduce $file\n";
        system("cleartool unco -rm $file");
        return;
    }

    # Remove duplicate #include statements and check again.

    my %remembered;
    my $modified = 0;
    for (my $i = 0; $i <= $#sourceLines; ++$i)
    {
        next if ($sourceLines[$i] !~ /^\s*#\s*include/);
        
        if (defined($remembered{$sourceLines[$i]}))
        {
            splice(@sourceLines, $i, 1);
            --$i;
            $modified = 1;
        }
        else
        {
            $remembered{$sourceLines[$i]} = 1;
        }
    }

    if ($modified)
    {
        print "Removing duplicated #include statements\n";

        if (CheckCompile($file, \%flavors, 0, @sourceLines) != 0)
        {
            print "Error: file doesn't compile after removing duplicated #include statements, can't reduce\n";
            system("cleartool unco -rm $file");
            return;
        }
    }

    # Let's start removing #include statements.

    my %notNeeded;

    for (my $i = $#sourceLines; $i >= 0; --$i)
    {
        if ($sourceLines[$i] =~ /^\s*#\s*include/)
        {
            # Remove the line with the #include statement.

            my $removedInclude = $sourceLines[$i];
            $removedInclude =~ /[<"](\S+)[>"]/;
            my $includedFile = $1;
            my $includedFullPath = FindFile($file, $includedFile, 0);

            # Skip files which are not in the vob (system stuff etc.)

            next if ($includedFullPath !~ /\/vobs\//);

            splice(@sourceLines, $i, 1);

            print "Checking:    $removedInclude";

            if (CheckCompile($file, \%flavors, 0, @sourceLines) == 0)
            {
                # If it still compiles then we didn't need it.

                print "Unnecessary: $removedInclude";

                if ($includedFullPath =~ /^\/vobs\//)
                {
                    ++$notNeeded{"#include \"$includedFullPath\"\n"};
                }
                else
                {
                    ++$notNeeded{$removedInclude};
                }
            }
            elsif (($includedFullPath =~ /^\/usr\//)
                || ($includedFullPath =~ /\/boost\//))
            {
                print "Required:    $removedInclude";
                splice(@sourceLines, $i, 0, $removedInclude);
            }
            else
            {
                print "Maybe:       $removedInclude";

                # It didn't compile. Perhaps we don't really need the
                # included file but rather something that it included.

                my @subIncludes = ExtractIncludes($includedFullPath);
                splice(@sourceLines, $i, 0, @subIncludes);

                if (($#subIncludes >= 0) && (CheckCompile($file, \%flavors, 0, @sourceLines) == 0))
                {
                    # It compiles with the nested included files,
                    # so lets continue using them.

                    print "Using sub-includes:\n @subIncludes";
                    $i += $#subIncludes + 1;
                }
                else
                {
                    # Still didn't work, so we really do need the included file.

                    print "Required:    $removedInclude";
                    splice(@sourceLines, $i, $#subIncludes+1, $removedInclude);
                }
            }
        }
    }

    # Write out whatever we ended up with.

    WriteSourceFile($file, @sourceLines);

    # Undo the checkout if nothing ended up being different.

    if (system("cleartool diff -pre $file") == 0)
    {
        system("cleartool unco -rm $file");
    }

    # If the file wasn't changed, then we're done.

    my @removed = keys (%notNeeded);
    if ($#removed == -1)
    {
        return;
    }

    # Need to propagate the @removed files

    print "Removed:\n @removed\n";

    foreach my $key (keys %{$includedBy{$file}})
    {
        PropagateIncludes($key, $file, @removed);
    }
    print "\n";
}

#------------------------------------------------------------------------------
#
# Returns all the -D arguments
#
#------------------------------------------------------------------------------

sub GetFlavor
{
    my ($cmdLineFile) = @_;
    my $flavor = "";

    open(CMD_LINE, $cmdLineFile) || die $!;
    my $dir = <CMD_LINE>;
    my $cmdLine = <CMD_LINE>;
    close(CMD_LINE);

    chomp($cmdLine);
    my (@args) = split(' ', $cmdLine);
    foreach my $arg (@args)
    {
        $flavor .= $arg if ($arg =~ /^\-D/);
    }

    return ($flavor);
}


#------------------------------------------------------------------------------
#
#------------------------------------------------------------------------------

sub ReadSourceFile
{
    my ($file) = @_;

    open(FILE, $file) || die $!;
    my @lines = <FILE>;
    close(FILE);

    return @lines;
}

#------------------------------------------------------------------------------
#
#------------------------------------------------------------------------------

sub WriteSourceFile
{
    my ($file, @lines) = @_;

    open(OUTPUT, "> $file") || die $!;
    foreach my $line (@lines)
    {
        print OUTPUT $line;
    }
    close(OUTPUT);
}


#------------------------------------------------------------------------------
#
# Returns 0 if successful
#
#------------------------------------------------------------------------------

sub CheckCompile
{
    my ($file, $flavorsRef, $firstTime, @sourceLines) = @_;

    my @cmdLineFiles = keys %$flavorsRef;
    my $numFlavors = $#cmdLineFiles + 1;

    # Output the current version of the file.

    WriteSourceFile($file, @sourceLines);

    # Now try to compile it for each flavor.

    my ($sec, $min, $hour, $dummy) = gmtime;
    my $start = $hour*3600 + $min*60 + $sec;
    my $result = 0;

    if ($useMultiThreading)
    {
        my %pids;

        foreach my $flavor (keys %$flavorsRef)
        {
            my $pid = CheckCompileFlavor($file, $$flavorsRef{$flavor}, $firstTime);
            $pids{$pid} = $flavor;
        }

        foreach my $pid (keys %pids)
        {
            my $t = waitpid($pid, 0);
            my $status = ($? >> 8);

            if ($status == 1)
            {
                # If the file doesn't compile, then skip it
                delete($$flavorsRef{$pids{$pid}});
            }
            else
            {
                # The assembly matches (0) or doesn't match (2)
                $result |= $status;
            }
        }
    }
    else
    {
        foreach my $flavor (keys %$flavorsRef)
        {
            my $pid = CheckCompileFlavor($file, $$flavorsRef{$flavor}, $firstTime);
            my $t = waitpid($pid, 0);
            my $status = ($? >> 8);

            if ($status == 1)
            {
                # If the file doesn't compile, then skip it
                delete($$flavorsRef{$flavor});
            }
            else
            {
                # The assembly matches (0) or doesn't match (2)
                $result |= $status;
            }
        }
    }

    ($sec, $min, $hour, $dummy) = gmtime;
    my $end = $hour*3600 + $min*60 + $sec;
    my $duration = $end - $start;

    @cmdLineFiles = keys %$flavorsRef;
    if ($numFlavors != $#cmdLineFiles + 1)
    {
        print "Flavors reduced from $numFlavors to ";
        $numFlavors = $#cmdLineFiles + 1;
        print "$numFlavors\n";
    }

    print "$#sourceLines lines, $numFlavors flavors, $duration seconds\n";

    # Did we skip everything?!

    return 1 if ($numFlavors == 0);

    return $result;
}


#------------------------------------------------------------------------------
#
# Sub-process returns:
# 0 if successful
# 1 if the file does not compile
# 2 if the assembly file is different
#
#------------------------------------------------------------------------------

sub CheckCompileFlavor
{
    my ($file, $flavor, $showErrors) = @_;

    my $pid = fork();
    return $pid if ($pid);  # If we are the parent

    # We must be the child here
    # Read the command line.

    open(CMD_LINE, $flavor) || die $!;
    my $dir = <CMD_LINE>;
    my $cmdLine = <CMD_LINE>;
    close(CMD_LINE);

    chomp($dir);
    chomp($cmdLine);

    chdir($dir);

    $sourceFile = $flavor;
    $sourceFile =~ s/.cmd-line.*//;

    my $result = CheckSelfCompile($file, $cmdLine, $showErrors);
    if ($result && $showErrors)
    {
        print "Error: $file does not self-compile\n$flavor\n$dir\n$cmdLine\n";
    }
    exit(1) if ($result != 0);

    MakeAsm("$sourceFile.asm-check.$$", $cmdLine);
    $result = CompareAsms($sourceFile);

    if ($result && $showErrors)
    {
        print "Error: differences in $sourceFile.asm-check.$$\n";
    }
    else
    {
        unlink("$sourceFile.asm-check.$$");
    }

    exit(2) if ($result);

    exit(0);
}

#------------------------------------------------------------------------------
#
#------------------------------------------------------------------------------

sub CheckSelfCompile
{
    my ($sourceFile, $cmdLine, $showErrors) = @_;

    $cmdLine =~ s/\-o \S+/-o inc-main.$$.o/;
    $cmdLine =~ s/\S+\.cpp/inc-main.$$.cpp/;
    $cmdLine =~ s/\S+\.cxx/inc-main.$$.cpp/;
    $cmdLine =~ s/\S+\.c /inc-main.$$.cpp /;
    $cmdLine =~ s/\S+\.c$/inc-main.$$.cpp /;
    $cmdLine =~ s/\S+\.as_tool/inc-main.$$.cpp/;
    $cmdLine =~ s/\S+\.as_ghost/inc-main.$$.cpp/;

    $cmdLine .= " >& /dev/null" if ($showErrors == 0);

    # Only include the header file

    open(OUTPUT, "> inc-main.$$.cpp") || die $!;
    print OUTPUT "#include \"$sourceFile\"\n";
    close(OUTPUT);

    my $result = system($cmdLine);

    # Done

    unlink("inc-main.$$.cpp");
    unlink("inc-main.$$.o");

    return $result;
}


#------------------------------------------------------------------------------
#
#------------------------------------------------------------------------------

sub ExtractIncludes
{
    my ($file) = @_;
    my @subIncludes;

    # Don't bother to dig into system files.

    return @subIncludes if ($file =~ /^\/usr/);

    open(FILE, $file) || die "$file - $!";
    while (<FILE>)
    {
        if (/\/\*/)
        {
            while ((!/\*\//) && (<FILE>))
            {
            }
        }

        if (/^\s*#\s*include/)
        {
            /[<"](\S+)[>"]/;
            my $included = $1;
            my $path = FindFile($file, $included, 0);
            $path = MinimizePath($path);

            push(@subIncludes, "#include \"$path\"\n");
        }
    }
    close(FILE);

    return @subIncludes;
}


#------------------------------------------------------------------------------
#
#------------------------------------------------------------------------------

sub MinimizePath
{
    my ($path) = @_;
    my $best = $path;

    while ($path =~ /\//)
    {
        # Remove one level of directory

        $path =~ s/[^\/]*\///;

        # Can we find it searching through the -I statements?

        my $tmp = FindFile("/", $path, 1);
        $best = $path if ($tmp ne "");
    }

    return $best;
}


#------------------------------------------------------------------------------
#
#------------------------------------------------------------------------------

sub PropagateIncludes
{
    my ($file, $include, @removed) = @_;
    $include =~ s/.*\///;

    print "Propagating removed includes into: $file\n";
    #print "$include\n";
    #print "@removed\n";

    my @sourceLines = ReadSourceFile($file);

    for (my $i = 0; $i <= $#sourceLines; ++$i)
    {
        if ($sourceLines[$i] =~ /^\s*#\s*include.*$include/)
        {
            splice(@sourceLines, $i+1, 0, @removed);
            last;
        }
    }

    system("cleartool co -nc $file >& /dev/null");
    WriteSourceFile($file, @sourceLines);
}


#------------------------------------------------------------------------------
#
#------------------------------------------------------------------------------

sub WalkBuiltBy
{
    my ($file) = @_;
    my @builtBy;

    return @builtBy if (defined($doneFiles{$file}));
    $doneFiles{$file} = 1;

    if (defined($includedBy{$file}))
    {
        foreach my $key (keys %{$includedBy{$file}})
        {
            my @nested = WalkBuiltBy($key);
            push(@builtBy, @nested);
        }
    }
    else
    {
        # We've reached the lowest node.

        push(@builtBy, $file) if ($file !~ /mid.cpp/);
    }

    return @builtBy;
}


#------------------------------------------------------------------------------
#
# This will create file.asm-check and compare it with file.asm-gold.
#
#------------------------------------------------------------------------------

sub CheckFile
{
    ScanArgs(@ARGV);

    # Make sure we can compile the original file. This also
    # creates a real .o file so the build can continue.

    $commandLine =~ s/\"/\\\"/g;
    my $status = system($commandLine) >> 8;
    exit($status) if ($status != 0);

    # We don't want to bother comparing files generated by the MethodCompiler
    # because lots of labels etc. will be different each time.

    return if ($sourceFile =~ /\.ii/);
    return if ($sourceFile =~ /\.mid\./);

    # Create the assembly file

    my $absSourceFile = Cwd::abs_path($sourceFile);
    MakeAsm("$absSourceFile.asm-check.$$", $commandLine);

    # Check it

    my $result = CompareAsms($absSourceFile);

    if ($result == 0)
    {
        print "Assembly file matches gold file\n";
        unlink("$sourceFile.asm-check.$$");
    }
    else
    {
        print "Error: assembly file does not match any gold file. The source file has an incompatible change. $sourceFile.asm-check.$$\n";
    }
}


#------------------------------------------------------------------------------
#
# Returns 0 if the check file matches a gold file
#
#------------------------------------------------------------------------------

sub CompareAsms
{
    my ($sourceFile) = @_;

    # Sometimes there are multiple gold files (if the source file was
    # compiled multiple times, usually with different arguments or bit sizes).
    # So check against all of them. If we match one then we're good to go.

    my @golds = `ls $sourceFile.asm-gold.*`;
    foreach my $gold (@golds)
    {
        return 0 if (CompareAsm("$sourceFile.asm-check.$$", $gold) == 0);
    }

    return 1;
}


#------------------------------------------------------------------------------
#
# Returns 0 if the two files are identical.
#
#------------------------------------------------------------------------------

sub CompareAsm
{
    my ($file1, $file2) = @_;

    my @lines1 = ReadAsm($file1);
    my @lines2 = ReadAsm($file2);

    return 1 if ($#lines1 != $#lines2);

    for (my $i = 0; ($i <= $#lines1) && ($i <= $#lines2); ++$i)
    {
        #if ($lines1[$i] ne $lines2[$i])
        #{
            #print "1 - $lines1[$i]";
            #print "2 - $lines2[$i]";
        #}
        return 1 if ($lines1[$i] ne $lines2[$i]);
    }

    return 0;
}


#------------------------------------------------------------------------------
#
#------------------------------------------------------------------------------

sub ReadAsm
{
    my ($filename) = @_;

    my @lines;
    open(ASM_IN, "sort $filename |") || die;
    while (<ASM_IN>)
    {
        push(@lines, $_) if (!/\s*\.loc /);
    }
    close(ASM_IN);

    return @lines;
}

