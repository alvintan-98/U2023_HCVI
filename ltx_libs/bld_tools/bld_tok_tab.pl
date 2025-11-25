#!/usr/atria/bin/Perl
#
# bld_tok_tab - converts a header file (pre-processed by nametab) 
#               into a c file that initializes a TOK_TAB that can 
#               be used to convert between textual names and 
#               constants.
#
#  Revision History:
#  
#  97-12-31    swt     Convert to perl script
#  94-01-14    alski   Made platform independant and non-util reliant.
#  91-12-04    FLB     Converted to be ANSI conformant.
#  91-09-11    FLB     Added casting to (TEXT *) of strings in tables
#                          since MicroTec does not consider a quoted string to be the
#                          same type as (TEXT *).

sub printHelp {
    print STDERR "
    Usage:    bld_tok_tab [-tkn] <table> <size> <include files...>
              -tkn            - use tkn tokenizer instead of token
                                (this switch must occur before include files
              -append         - well, don't necessarily append, but just write
                                what's needed if you are appending -- that is,
                                don't write the std_incs.
              <table>         - the name of the table
              <size>          - name of the variable that contains the
                                number of entries in the table
              <include files> - All remaining arguments are assumed to
                                be necessary include files
    \n";

    die "$!\n";
}

$tkn = 0;
$std_incs = 0;

# Get comand line args
while (@ARGV) {
    $arg = shift;
    if    ($arg eq -tkn)    { $tkn = 1;}
    elsif ($arg eq -append) { $std_incs = 1;}
    elsif ($table eq "" )   { $table = $arg;}
    elsif ($size eq "" )    { $size = $arg;}
    else {
        if (! $std_incs) {
            if ($tkn) {print "#include <setjmp.h>\n";}
            print "#include \"include/ltx_std.h\"\n";
            print "#include \"include/", $tkn ? "tkn.h" : "token.h", "\"\n";
            $std_incs = 1;
        }
        print "#include ", $arg =~ /^</ ? $arg : "\"$arg\"", "\n";
    }
}

# Print help info if not enough args
if (!$table || !$size) {&printHelp;}

# Store input in a hash
%hashTab = ();
$longestName = 0;
while ($line = <STDIN>) {
    ($constant, $name) = split(" ", $line);
    if (!$constant || !$name) {die "Bad input line: %s\n";}
    $hashTab{$name} = $constant;
    if (length ($name) > $longestName) {$longestName = length ($name);}
}

# Put hash keys in an array
@keys = sort lengthwise (keys %hashTab);

# print out start of table declaration
printf ("\n/*EXPORT*/ %s_TAB %s[] = {\n", $tkn ? "TKN" : "TOK", $table);

# output table entries sorted by length of name and then alphabetically
$i = 0;
@oneLen[$i] = pop(@keys);
while (@keys) {
    while (length @oneLen[$i] == length ($nextKey = pop(@keys))) {@oneLen[++$i] = $nextKey;}
    @oneLenS = sort alphab @oneLen;
    while (@oneLenS) {
        $name = pop (@oneLenS);
        printf ("    {(TEXT *)\"\\%02o%s\", %s},\n", length ($name), $name, $hashTab{$name});
    }
    reset 'o';
    $i = 0;
    @oneLen[$i] = $nextKey;
    if (! @keys) {
        if ($nextKey) {
            printf ("    {(TEXT *)\"\\%02o%s\", %s},\n", length ($nextKey), $nextKey, $hashTab{$nextKey});
        }
    }
}

# Terminate array declaration and write out the size
printf ("};\n");
printf ("\n/*EXPORT*/ INT %s = sizeof(%s) / sizeof (%s_TAB);\n", 
            $size, $table, $tkn ? "TKN" : "TOK");

# sort functions
sub alphab { $b cmp $a; }
sub lengthwise { length $b <=> length $a; }


