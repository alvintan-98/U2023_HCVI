#!/user/tools/linux/Development/perl/latest/bin/perl

use 5.10.0;
use strict;
use IO::File;

my %BINARY_OPS = (
           '+' => 'Add',
           '-' => 'Subtract',
           '*' => 'Multiply',
           '/' => 'Divide',
           '%' => 'Modulus',
           '<<' => 'LeftShift',
           '>>' => 'RightShift',
           '&' => 'BitwiseAnd',
           '|' => 'BitwiseOr',
           '^' => 'BitwiseXOr',
           '<' => 'LessThan',
           '<=' => 'LessThanEqual',
           '>' => 'GreaterThan',
           '>=' => 'GreaterThanEqual',
           '=' => 'Copy',
           '==' => 'Equal',
           '!=' => 'NotEqual'
        );
my $BINARY_OPS_RE = qr#(?:/|>>|\||\%|\*|\+|\-|\^|\&|<<|<=?|>=?)#;

my %UNARY_OPS = (
           '++' => 'Increment',
           '--' => 'Decrement',
           '+' => 'Plus',
           '-' => 'Negate',
           '~' => 'Invert',
           '!' => 'Not'
        );

if (scalar @ARGV == 1)
{
    my $retCode = parse($ARGV[0]);
    print $retCode;
}
elsif (scalar @ARGV == 2)
{
    my $retCode = parse($ARGV[0]);
    my $fh = new IO::File;
    if (!-f $ARGV[1] && $fh->open($ARGV[1],"w"))
    {
        print $fh $retCode;
        $fh->close;
    }

}
else
{
    die "Need filename of current SV cpp file";
}

sub parse
{
    my $file = shift;

    my $fh = new IO::File;
    if ($fh->open($ARGV[0]))
    {
        my $text;
        {
            local $/;
            $text = <$fh>;
        }
        $fh->close;

        my @code;

        my ($CN) = ($file =~ m#(?:^|/)(\w+)\.cpp#);
        $CN = "Basic$CN" if ($CN =~ /^Enum/);

        while($text =~ m/
            \G([^{}]*)
            (                   # start of capture buffer 1
            {                   # match an opening angle bracket
                (?:
                    [^{}]++     # one or more non angle brackets, non back
                      |
                    (?2)        # found < or >, so recurse to capture buff
                )*
            }                   # match a closing angle bracket
            [\n\r]*)                   # end of capture buffer 1
            /xcg)
        {
            my ($label,$code) = ($1,$2);
            #$code =~ s/\n+$//m;
            $label =~ s/^\s+$//sg;
            $code =~ s/^\s+$//sg;
            (my $labelOneLine = $label) =~ s/\n//g;
            $labelOneLine =~ s/ (&?)val/ $1ot/;
            given($label)
            {
                # Constructor
                when ( /^(${CN}::\n${CN}.+)$/m )
                {
                    (my $labelOneLine = $1) =~ s/\n//g;
                    $labelOneLine =~ s/ (&?)val ?/ $1ot/;
                    push @code, parse_constructor($CN,$label,$labelOneLine,$code)."\n\n";
                }
                # Destructor
                when ( /^(${CN}::\n~${CN}.+)$/m )
                {
                    (my $labelOneLine = $1) =~ s/\n//g;
                    $labelOneLine =~ s/ (&?)val/ $1ot/;
                    push @code, parse_destructor($CN,$label,$labelOneLine,$code)."\n\n";
                }
                # Operator
                when ( /\b${CN}::\noperator/ )
                {
                    push @code, parse_operator($CN,$label,$labelOneLine,$code)."\n\n";
                }
                # Method
                when ( /\b${CN}::\n/ )
                {
                    push @code, parse_method($CN,$label,$labelOneLine,$code)."\n\n";
                }
                default
                {
                    push @code, "$label$code";
                }
            }
        }

        my $retCode = join("",@code);
        if ($text =~ m/(.+)$/scg)
        {
            $retCode .= $1;
        }
        return $retCode;


        #my (%operators,%methods);

        #foreach (@{$code{operator}})
        #{
            #parse_operator($CN, @{$_},\%operators);
        #}
        #say Dumper(\%operators);


        #foreach (@{$code{method}})
        #{
            #parse_operator($CN, @{$_},\%methods);
        #}
        #say Dumper(\%methods);


    }
}

sub parse_constructor
{
    my ($CN,$label,$labelOneLine,$code) = @_;
    my (@args,@arg_vars);
    if ($labelOneLine =~ /${CN}\(([^\)]+)\)/)
    {
        @args = split(/, ?/,$1);
        @arg_vars = map {/\b(\w+)\s*$/; $1} @args;
    }
    my $argStr = (scalar @arg_vars ? "," . join(",",@arg_vars) : "");

    $label =~ s/ (&?)val/ $1ot/;
    my $retCode = $label;

    given($labelOneLine)
    {
        when(/expr_str/)
        {
            $retCode .= "{
    UTL_SV_BACKTRACE_METHOD();
    CONSTRUCT::Assign(this$argStr);
}";
        }
        when(/MagicVar/)
        {
            $retCode .= "{
    UTL_SV_BACKTRACE_METHOD();
    CONSTRUCT::Magic(this$argStr);
}";
        }
        when(/const ${CN}/)
        {
            $retCode .= "{
    UTL_SV_BACKTRACE_METHOD();
    CONSTRUCT::Copy(this$argStr);
}";
        }
        when(/ size,.*ot/)
        {
            $retCode .= "{
    UTL_SV_BACKTRACE_METHOD();
    CONSTRUCT::Size(this$argStr);
}";
        }
        when(/ size/)
        {
            $retCode .= "{
    UTL_SV_BACKTRACE_METHOD();
    CONSTRUCT::Size(this$argStr);
}";
        }
        when(/ dim2,.*ot/)
        {
            $retCode .= "{
    UTL_SV_BACKTRACE_METHOD();
    CONSTRUCT::Size(this$argStr);
}";
        }
        when(/ dim2/)
        {
            $retCode .= "{
    UTL_SV_BACKTRACE_METHOD();
    CONSTRUCT::Size(this$argStr);
}";
        }
        when(/\b([^ ]+)M\(const \1S/)
        {
            $retCode .= "{
    UTL_SV_BACKTRACE_METHOD();
    CONSTRUCT::Site(this$argStr);
}";
        }
        when(/\b([^ ]+)M([12L]D?)\(const \1S\2/)
        {
            $retCode .= "{
    UTL_SV_BACKTRACE_METHOD();
    CONSTRUCT::Site(this$argStr);
}";
        }
        when(/\b([^ ]+)M2D\(const \1M1D/)
        {
            $retCode .= "{
    UTL_SV_BACKTRACE_METHOD();
    CONSTRUCT::Val(this$argStr);
}";
        }
        default
        {
            $retCode .= "{
    UTL_SV_BACKTRACE_METHOD();
    CONSTRUCT::Val(this$argStr);
}";
        }
    }
    return $retCode;
}

sub parse_destructor
{
    my ($CN,$label,$labelOneLine,$code) = @_;
    $label =~ s/ (&?)val/ $1ot/;
    my $retCode = $label . "{
    UTL_SV_BACKTRACE_METHOD();
}";
    return $retCode;
}

sub parse_method
{
    my ($CN,$label,$labelOneLine,$code) = @_;
    $label =~ s/ (&?)val/ $1ot/;
    my $retCode = $label;
    if ($labelOneLine =~ /${CN}::([^ \(]+)\(([^\)]*)\)/)
    {
        my ($op,$arg) = ($1,$2);

        my @args = map {/\b(\w+)$/; $1} split(/, */,$arg);
        #my @args = map {($_ =~ / [\*&]?([^&\* ]+)$/); $1} split(/, */,$arg);

        my $returnStr = ($label =~ /void ${CN}/ ? "" : "return ");
        my $argStr = (scalar @args ? "," . join(",",@args) : "");
        given ($labelOneLine)
        {
            when(/Slice.+const$/)
            {
                $retCode .= "{
    UTL_SV_BACKTRACE_METHOD();
    return METHOD::Slice(this$argStr);
}";
            }
            when(/\b([^ ]+Ref) ${CN}::Slice/)
            {
                my $refType = $1;
                $retCode .= "{
    UTL_SV_BACKTRACE_METHOD();
    ${refType} retVal((UTL_NO_ARGS()));
    METHOD::Slice(this$argStr,retVal);
    return retVal;
}";
            }
            default
            {
                $op =~ s/CResize/Resize/;
                $retCode .= "{
    UTL_SV_BACKTRACE_METHOD();
    ${returnStr}METHOD::$op(this$argStr);
}";
            }
        }
    }
    return $retCode;
}

sub parse_operator
{
    my ($CN,$label,$labelOneLine,$code) = @_;
    $label =~ s/ (&?)val/ $1ot/;
    my $retCode = $label;

    if ($labelOneLine =~ /(operator [^\(]+)\(([^\)]*)\)/)
    {
        my ($op,$arg) = ($1,$2);

        my @args = map {/\b(\w+)$/; $1} split(/, */,$arg);
        #my @args = map {($_ =~ / [&\*]?([^\*& ]+)\s*$/); $1} split(/, */,$arg);

        my $returnStr = ($label =~ /void ${CN}/ ? "" : "return ");
        my $argStr = (scalar @args ? "," . join(",",@args) : "");

        my $unary = ($arg eq "" || $op =~ /--|\+\+/);
        if (!$unary)
        {
            given($op)
            {
                when (/([!=]=)/)
                {
                    if (defined $1 && exists $BINARY_OPS{$1})
                    {
                        $op = $BINARY_OPS{"$1"};
                        $retCode .= "{
    UTL_SV_BACKTRACE_METHOD();
    return OPERATOR::Binary::${op}(this$argStr);
}";
                    }
                }
                when (/(<<|>>|[^<>])=/)
                {
                    if (defined $1 && exists $BINARY_OPS{$1})
                    {
                        $op = $BINARY_OPS{"$1"};
                        $retCode .= "{
    UTL_SV_BACKTRACE_METHOD();
    return OPERATOR::Assign::${op}(this$argStr);
}";
                    }
                    else
                    {
                        my $exprStr = ($argStr =~ /expr_str/) ? "Expr" : "";
                        $retCode .= "{
    UTL_SV_BACKTRACE_METHOD();
    return OPERATOR::Assign::Copy${exprStr}(this$argStr);
}";
                    }
                }
                when (/($BINARY_OPS_RE)/)
                {
                    if (defined $1 && exists $BINARY_OPS{$1})
                    {
                        $op = $BINARY_OPS{"$1"};
                        $retCode .= "{
    UTL_SV_BACKTRACE_METHOD();
    return OPERATOR::Binary::${op}(this$argStr);
}";
                    }
                }
                when (/\[\]/)
                {
                    if ($arg =~ /SITE/)
                    {
                        $op = "BySite";
                    }
                    else
                    {
                        $op = "ByIndex";
                    }

                    if ($op eq "ByIndex" && $labelOneLine =~ /\b([^ ]+1DRef) /)
                    {
                        my $cType = $1;
                        $retCode .= "{
    UTL_SV_BACKTRACE_METHOD();
    ${cType} retVal((UTL_NO_ARGS()));
    OPERATOR::Index::ByIndex(this$argStr,retVal);
    return retVal;
}";
                    }
                    else
                    {
                        $retCode .= "{
    UTL_SV_BACKTRACE_METHOD();
    return OPERATOR::Index::${op}(this$argStr);
}";
                    }
                }
                default
                {
                    die $labelOneLine;
                }
            }
        }
        else
        {
            given($op)
            {
                when(/operator (\+\+|--)/)
                {
                    if (defined $1 && exists $UNARY_OPS{$1})
                    {
                        $op = $UNARY_OPS{"$1"};
                        my $enumType = (scalar @args) ? "POSTFIX" : "PREFIX";

                        $retCode .= "{
    UTL_SV_BACKTRACE_METHOD();
    return OPERATOR::Unary::${op}<ENUMS::${enumType}>(this);
}";
                    }
                }
                when(/operator (\+\+|--|-|\+|!|~) /)
                {
                    if (defined $1 && exists $UNARY_OPS{$1})
                    {
                        $op = $UNARY_OPS{"$1"};
                        $retCode .= "{
    UTL_SV_BACKTRACE_METHOD();
    return OPERATOR::Unary::${op}(this);
}";
                    }
                }
                when(/operator (?:const )?([^\( ]+|char\s*\*)\s*$/)
                {
                    my $cType = $1;
                    $retCode .= "{
    UTL_SV_BACKTRACE_METHOD();
    return OPERATOR::Unary::Convert<${cType}>(this);
}";
                }
                default
                {
                    die $labelOneLine;
                }
            }
        }
    }
    return $retCode;
}
