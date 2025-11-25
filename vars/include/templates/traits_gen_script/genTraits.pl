#!/u/tools/linux/Development/perl/latest/bin/perl

# This script generates /vobs/vars/include/templates/Traits.h
# It has special rules for cases such as Enum, and Pin

use 5.10.0;
use strict;

use Data::Dumper;
use FileHandle;
use IO::File;

my ($header_txt,$footer_txt);
my $print_hdrftr = 1;

my $fh = new IO::File;
if ($fh->open("header.tmplt"))
{
    {
        local $/;
        $header_txt = <$fh>;
    }
    $fh->close;
}

if ($fh->open("footer.tmplt"))
{
    {
        local $/;
        $footer_txt = <$fh>;
    }
    $fh->close;
}

print $header_txt if $print_hdrftr;

my $namespace = "UTL::";

my @types = qw(SV_INT SV_UINT SV_FLOAT SV_BOOL SV_STRING SV_PIN SV_OBJECT SV_ENUM);
my @configs = qw(SV_SCALAR_S SV_SCALAR_M SV_ARRAY_S1D SV_ARRAY_M1D SV_ARRAY_S2D SV_ARRAY_M2D SV_ARRAY_S3D SV_ARRAY_M3D SV_LIST_S SV_LIST_M);


my @keys = qw(external_type internal_type reference_type r_internal_iter rw_internal_iter r_external_iter rw_external_iter);
my @norm_keys = ('data_type',@keys);

my %data_type;
$data_type{SV_INT}      = 'int';
$data_type{SV_UINT}     = 'unsigned';
$data_type{SV_FLOAT}    = 'double';
$data_type{SV_BOOL}     = 'bool';
$data_type{SV_OBJECT}   = 'UTL::Object';
$data_type{SV_ENUM}     = 'int';
$data_type{SV_STRING}   = ['UTL::StringS',{SV_SCALAR_S => 'std::string'}];



my %configs;
my %config_suffix;
my %type_prefix;
my %type_transform = ( 'Enum' => 'BasicEnum', 'Uint' => 'Unsigned' );

my %ext_types;
my %ext_arrayof_types;

my %int_types;
my %int_arrayof_types;

foreach (@types)
{
    my $temp = $_;
    $temp =~ s/^SV_(.)(.+)$/\1\L\2/;
    $temp = exists $type_transform{$temp} ? $type_transform{$temp} : $temp;
    $type_prefix{$_} = $temp;
}


foreach (@types)
{
    $configs{$_} = {map {$_ => 1} @configs};
}

delete $configs{SV_BOOL}{SV_LIST_S};
delete $configs{SV_BOOL}{SV_LIST_M};

delete $configs{SV_PIN};
$configs{SV_PIN}{SV_SCALAR_M} = 1;
$configs{SV_PIN}{SV_LIST_M} = 1;


foreach (@configs)
{
    if (/^SV_(?:SCALAR|ARRAY)_(.+)$/)
    {
        $config_suffix{$_} = $1;
    }
    elsif (/^SV_LIST_([MS])$/)
    {
        $config_suffix{$_} = "$1L";
    }
}


while (my ($k,$v) = each %configs)
{
    my $type = "$namespace$k";

    my ($dt,%except);

    if (exists $data_type{$k})
    {
        $dt = $data_type{$k};
        if (ref $dt eq "ARRAY")
        {
            my $def = $dt->[0];
            my $except = $dt->[1];
            $dt = $def;
            %except = %$except;
        }
    }

    while(my ($k2,$v2) = each %{$v})
    {
        my (%norm,%arrayof);

        $norm{'type'} = $type;

        $norm{'cfg'} = "$namespace$k2";
        $norm{'external_type'} = $ext_types{$k}{$k2} = $namespace . $type_prefix{$k} . $config_suffix{$k2};
        if ($k !~ /SV_PIN/)
        {
            $norm{'reference_type'} = $norm{'external_type'} . "Ref";
        }
        my ($temp) = ($type_prefix{$k} =~ /^(?:Basic)?(.+)$/);

        if ($k eq "SV_PIN" && $k2 eq "SV_LIST_M")
        {
            $norm{'internal_type'} = "utl_PinML";
        }
        elsif ($k ne "SV_PIN")
        {
            $norm{'internal_type'} = $int_types{$k}{$k2} = "utl_Basic" . $config_suffix{$k2} . "<TYPE>";
        }

        $arrayof{'internal_type'} = $int_arrayof_types{$k}{$k2} = "utl_BasicArrayOf<_ext,TYPE,CFG>";
        $arrayof{'external_type'} = $ext_arrayof_types{$k}{$k2} = "${namespace}ArrayOf" . $type_prefix{$k} . $config_suffix{$k2};

        $norm{'data_type'} = (exists $except{$k2} ? $except{$k2} : $dt);

        if ($k2 =~ /SV_[^_]+_S([^_]+)$/)
        {
            my $temp = $1;
            my $data = $norm{'data_type'};
            $norm{'r_internal_iter'} = "utl_Basic${temp}RIter<$data,TYPE>";
            $norm{'rw_internal_iter'} = "utl_Basic${temp}RWIter<$data,TYPE>";

            $norm{'r_external_iter'} = "${namespace}R$type_prefix{$k}$config_suffix{$k2}Iter";
            $norm{'rw_external_iter'} = "${namespace}RW$type_prefix{$k}$config_suffix{$k2}Iter";
        }
        elsif ($k2 =~ /SV_LIST_S/)
        {
            my $data = $norm{'data_type'};
            $norm{'rw_internal_iter'} = $norm{'r_internal_iter'} = "utl_BasicLIter<TYPE>";
            $norm{'rw_external_iter'} = $norm{'r_external_iter'} = "${namespace}$type_prefix{$k}$config_suffix{$k2}Iter";
        }

        $arrayof{'r_internal_iter'} = "utl_BasicArrayOfRIter<_ext,TYPE,CFG>";
        $arrayof{'rw_internal_iter'} = "utl_BasicArrayOfRWIter<_ext,TYPE,CFG>";

        $arrayof{'r_external_iter'} = "${namespace}RArrayOf$type_prefix{$k}$config_suffix{$k2}Iter";
        $arrayof{'rw_external_iter'} = "${namespace}RWArrayOf$type_prefix{$k}$config_suffix{$k2}Iter";


        format_traits(\%norm,\%arrayof);
    }
}

print $footer_txt if $print_hdrftr;

sub format_keys
{
    my (%args) = @_;

    my $cfg = $args{'cfg'};
    my $type = $args{'type'};

    delete $args{'cfg'};
    delete $args{'type'};

    my %valid;
    map { $valid{'valid_'.$_} = exists $args{$_} ? 'true' : 'false' } grep /(?:ext|int|data|ref)/, @norm_keys;
    map { $args{$_} ||= 'void' } @norm_keys;

    my @enum_list = map { sprintf("%s%-23s = %s",' 'x12,$_,$valid{$_}) } sort {length($a)<=>length($b)} keys %valid;

    my $enum_text = join(",\n",@enum_list);

    my @newlines = qw(1 0 0 1 0 0 0);

    my $it = 0;
    my @type_list = map { sprintf("%stypedef %*s %s;%s",' 'x8,-19,$args{$_},$_,$newlines[$it++] ? "\n" : "") } sort {length($a)<=>length($b)} keys %args;

    my $type_text = join("\n",@type_list);
    sprintf("%s

        enum {
%s
        };",$type_text,$enum_text);
}

sub format_arrayof
{
    my (%args) = @_;

    my %valid;
    map { $valid{'valid_'.$_} = exists $args{$_} ? 'true' : 'false' } grep /(?:ext|int|data)/, @keys;
    map { $args{$_} ||= 'void' } @keys;

    my @enum_list = map { sprintf("%s%-23s = %s",' 'x16,$_,$valid{$_}) } sort {length($a)<=>length($b)} keys %valid;

    my $enum_text = join(",\n",@enum_list);

    my @newlines = qw(0 1 0 0 0);

    my $it = 0;
    my @type_list = map { sprintf("%stypedef %*s %s;%s",' 'x12,-39,$args{$_},$_,$newlines[$it++] ? "\n" : "") } sort {length($a)<=>length($b)} keys %args;

    my $type_text = join("\n",@type_list);
    sprintf(' 'x12 ."typedef types::external_type _ext;

%s

            enum {
%s
            };",$type_text,$enum_text);

}


sub format_traits
{
    my ($norm,$arrayof) = @_;


    my $norm_text = format_keys(%$norm);
    my $arr_text = format_arrayof(%$arrayof);



    my $cfg = $norm->{'cfg'};
    my $type = $norm->{'type'};

    state $last_type = "";

    my $tmp_type = $last_type;

    $last_type = "$type|$cfg";

    my $text;

    $text .= sprintf ("
    /********************************************************
    * SV_TYPE: %-15s SV_CONFIG: %-18s*
    ********************************************************/\n\n",$type,$cfg) if ($tmp_type ne $last_type);



    $text .= sprintf("    template<>
    struct types<%s, %s> : public constants<%1\$s, %2\$s>
    {
%s

        struct arrayof
        {
%s
        };
    };\n\n",
            $type,$cfg,
            $norm_text,
            $arr_text);

    my $format_ext = sub {
        state %done;
        my $name = shift;
        return if (exists $done{$name});
        $done{$name} = 1;
        my $isArrayOf  = ($name =~ /ArrayOf/) ? 'true' : 'false';
        my $isIterator = ($name =~ /Iter/) ? 'true' : 'false';
        my $isRIterator = ($name =~ /Iter/ && $name !~ /RW/) ? 'true' : 'false';
        my $isRWIterator = ($name =~ /Iter/ && $name =~ /RW/) ? 'true' : 'false';
        return "    template<>
    struct external_types<$name> : public constants<$type,$cfg>
    {
        enum {
            is_valid        = true,
            is_arrayof      = $isArrayOf,
            is_iterator     = $isIterator,
            is_r_iterator   = $isRIterator,
            is_rw_iterator  = $isRWIterator
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };";
    };

    my @ext_types = grep {  exists $norm->{$_} } qw(external_type r_external_iter rw_external_iter reference_type);
    my @arr_ext_types = grep {  exists $arrayof->{$_} } qw(external_type r_external_iter rw_external_iter reference_type);

    my @ext_formattypes = ((map { $format_ext->($norm->{$_}) } @ext_types),(map { $format_ext->($arrayof->{$_}) } @arr_ext_types));

    $text .= join("\n\n",@ext_formattypes);

    say $text;
}

