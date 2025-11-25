#!/usr/bin/perl

package ReadElf;
use strict;
use Scalar::Util qw(weaken);
sub new
{
   my $type = shift;
   my $self = {};
   bless $self, $type;
}

sub readelf
{
   my $self = shift;
   my $file = shift;
   my $fh = $self->{fh};
   if (defined $fh)
   {
      close $fh;
   }
   $self->{file} = $file;
   open($fh,$file) || return 0;
   binmode $fh;
   $self->{fh} = $fh;
   # close handle and return 0 unless we're an elf binary
   unless ($self->_init())
   {
      close($fh);
      return 0;
   }
   
   $self->_readHeader();
   $self->_readSectionHeader();
   close($fh);
   return 1;
}

sub _init
{
   my $self = shift;
   my $fh = $self->{fh};
   my ($buf,$endian);
   read($fh,$buf,4);
   return 0 unless($buf eq "\x7fELF");

   # Read the class - only accept 32 bit currently
   seek($fh,4,0);
   read($fh,$buf,1);
   if (ord ($buf) != 1)
   {
      # Not 32-bit
      return 0;
   }
   # Determine the endian
   seek($fh,0x05,0);
   read($fh,$buf,1);

   $endian = ord($buf);
   if ($endian != 2)
   {
      $self->setLE();
   }
   else
   {   
      # Get the architecture
      seek( $fh, 0x12, 0 );
      read( $fh, $buf, 2 );
      my $arch = unpack( "n", $buf );
      
      # Make sure we're SPARC
      if( $arch != 2  ) {
         $self->setBE();
      }
      else
      {
         $self->setBE();
      }
   }
   return 1;
}

sub _readHeader
{
   my $self = shift;
   my $fh = $self->{fh};
   my $rs = $self->{rs};
   my $rl = $self->{rl};

   seek($fh,0,0);

   my $header = $self->{header} = {};
   $header->{e_ident} = $self->_readBytes(16); # /*16/ ELF "magic number" */
   $header->{e_type} = $rs->(); # /* 2/ Identifies object file type */
   $header->{e_machine} = $rs->(); # /* 2/ Specifies required architecture */
   $header->{e_version} = $rl->(); # /* 4/ Identifies object file version */
   $header->{e_entry} = $rl->(); # /* 4/ Entry point virtual address */
   $header->{e_phoff} = $rl->(); # /* 4/ Program header table file offset */ 
   $header->{e_shoff} = $rl->(); # /* 4/ Section header table file offset */
   $header->{e_flags} = $rl->(); # /* 4/ Processor-specific flags */
   $header->{e_ehsize} = $rs->(); # /* 2/ ELF header size in bytes */
   $header->{e_phentsize} = $rs->(); # /* 2/ Program header table entry size */
   $header->{e_phnum} = $rs->(); # /* 2/ Program header table entry count */
   $header->{e_shentsize} = $rs->(); # /* 2/ Section header table entry size */
   $header->{e_shnum} = $rs->(); # /* 2/ Section header table entry count */
   $header->{e_shstrndx} = $rs->(); # /* 2/ Section header string table index */
   
}

sub _readSectionHeader
{
   my $self = shift;
   my $fh = $self->{fh};
   my $rs = $self->{rs};
   my $rl = $self->{rl};

   my $header = $self->header;
   my $offset = $header->{e_shoff};
   my $size = $header->{e_shentsize};
   my $count = $header->{e_shnum};
   
   my $sections = $self->{sections} = [];

   for(my $i = 0; $i < $count; $i++)
   {
      seek($fh,$offset + ($size*$i),0);
      my $section = $sections->[$i] = {};
      $section->{sh_name} = $rl->(); # /* Section name */
      $section->{sh_type} = $rl->(); # /* Section type */
      $section->{sh_flags} = $rl->(); # /* Section attributes */
      $section->{sh_addr} = $rl->(); # /* Virtual address in memory */
      $section->{sh_offset} = $rl->(); # /* Offset in file */
      $section->{sh_size} = $rl->(); # /* Size of section */
      $section->{sh_link} = $rl->(); # /* Link to other section */
      $section->{sh_info} = $rl->(); # /* Miscellaneous information */
      $section->{sh_addralign} = $rl->(); # /* Address alignment boundary*/
      $section->{sh_entsize} = $rl->(); # /* Entry size, if section has table */
      $section->{id} = $i;
      $section->{data} = sub {weaken($section); weaken($self); return $self->_sectionData($section); };
   }
   my $stroffset = $sections->[$header->{e_shstrndx}]{sh_offset};
   
   foreach my $section (@$sections)
   {
      if ($section->{sh_name} > 0 && $section->{sh_name} < 0xff00)
      {
         seek($fh,$stroffset + $section->{sh_name},0);
         ($section->{name}) = ($self->_readBytes(64) =~ /^([^\0]+)/);
      }

   }
}

sub _sectionData
{
   my $self = shift;
   my $section = shift;
   my $fh = $self->{fh};
   my $offset = $section->{sh_offset};
   my $size = $section->{sh_size};
   seek($fh,$offset,0);
   my $data = $self->_readBytes($size);
   return $data;
}

sub _readBytes
{
   my $self = shift;
   my $bytes = shift;
   my $fh = $self->{fh};
   my $buf;

   read($fh,$buf,$bytes);
   return $buf;
}

sub isBigEndian
{
   my $self = shift;
   return $self->{isBigEndian};
}

sub header
{
   my $self = shift;
   return $self->{header};
}

sub DESTROY
{
   my $self = shift;
   close($self->{fh});
}

sub sections
{
   my $self = shift;
   return $self->{sections};
}

sub getSection
{
   my $self = shift;
   my $name = shift;
   foreach (@{$self->sections})
   {
      if ($_->{name} eq $name)
      {
         return $_;
      }
   }
   return undef;
}

sub setLE
{
   my $self = shift;
   $self->{isBigEndian} = 0;
   
   $self->{rs} = 
   sub
   {
      weaken($self);
      my $buf;
      read($self->{fh},$buf,2);
      return unpack("v",$buf);
   }; 
   $self->{rl} =
   sub
   {
      weaken($self);
      my $buf;
      read($self->{fh},$buf,4);
      return unpack("V",$buf);
   };
}

sub setBE
{
   my $self = shift;
   $self->{isBigEndian} = 1;

   $self->{rs} = 
   sub
   {
      weaken($self);
      my $buf;
      read($self->{fh},$buf,2);
      return unpack("n",$buf);
   }; 
   $self->{rl} =
   sub
   {
      weaken($self);
      my $buf;
      read($self->{fh},$buf,4);
      return unpack("N",$buf);
   };
}

package main;
use File::stat;
use File::Spec;
#$| = 1;
#use Devel::Cycle;
#use Devel::Peek;

my $quiet_opt = 0;
my $follow_opt = 0;
my $verbose = 0;
use Cwd qw(abs_path);

my $file = abs_path($ARGV[0]);
my $largest_datasize = 0;
my $largest_datafile = "";
my $largest_filesize = 0;
my $largest_file = "";
my $count = 0;

#print $ENV{'LD_LIBRARY_PATH'};
print "Start: " . scalar localtime() . "\n";
print "\n";
for my $file ( @ARGV )
{
   traverse( $file, \&doTraverse );
}
print "\n";
print "End: " . scalar localtime() . "\n";
#printf("File count: %i\n",$count);
#printf("Largest file:\n%-12i  %s\n",$largest_filesize,$largest_file);
#printf("Largest data:\n%-12i  %s\n",$largest_datasize,$largest_datafile);

sub doTraverse
{
   my $file = shift;
   return unless (-r $file);
   if ($file =~ /solaris|sun4/o)
   {
      return;
   }
   my $basename = (File::Spec->splitpath(abs_path($file)))[2];

   # Files to ignore:
   
   if ($basename =~ 
      m{
         (?:^log\.)|
         (?:\.log\.file)|
         (?:\.output$)|
         (?:\.pdf$)|
         (?:^(?:
            (?:\w+_)?baseline|
            ConfigSpec|
            DefaultConfig|
            LTX_PACKAGE_TABLE|
            BuildId\.h|
            Messages\.\d+_\d+|
            RevisionData|
            (?:ST_)?Makefile(\.EV)?|
            MakeFlags\.Stage\d
         )$)
      }xo ||
      $file =~
      m{
         (?:solaris)|
         (?:common/doc/SW_API/End_User_Doc_Template\.fm$)|
         (?:common/doc/SW_API/Fusion_chapter_template\.fm$)|
         (?:/\d{8}-\d{6}/(?:info|AutoProfiler))
      }xo
      )
   {
      return;
   }
   my $elf = new ReadElf();

   my $checksum = 0;
   my $debug = "N";
   my $filetype = " ";
   my $build_name = "";

   $count++;

   my $size = -s $file;
   do 
   {
      $largest_filesize = $size;
      $largest_file = $file;
   } if ($size > $largest_filesize);
   
   return if ($file =~ /\.o$/);
   if ($elf->readelf($file))
   {
 #      print "\nChecking: $file";
       chomp(my $text = `ldd $file`);
       return if ($text !~ /not found/);
       print $file . "\n";
   }
}

#./ID [<6211b07fcb6ed24322dceb5a33f06c66><6211b07fcb6ed24322dceb5a33f06c66>]

# strtab 3
# progbits 1 

sub StringChecksum {
  my( $str ) = @_;
  my $sum;

  if( !defined( $str ) ) {
    return 0;
  }

  $sum = unpack( "%32C*", $str ) & 0xffffffff;

  return $sum;
}


sub traverse {
   my($dir, $func) = @_;

   if( -d "$dir" && ( $follow_opt || !( -l "$dir" ) ) ) {
      my @dirs = get_files( $dir );
      $dir =~ s/\/$//;
   
      foreach( sort {$a cmp $b} @dirs ) {
         if( -d "$dir/$_" ) {
            if( $follow_opt || !( -l "$dir/$_" ) ) { 
               traverse( "$dir/$_", $func );
            }
         } else {
            &$func( "$dir/$_" );
         }
      }
   } else {
      &$func( "$dir" );
   }
}

sub get_files {
   my($dir) = @_;
   my @dirs;

   #print ">*$dir\n";

   if( opendir( DIRS, $dir ) ) {
      @dirs = readdir( DIRS );
      closedir( DIRS );
   } else {
      print "Error: Couldn\'t open directory $dir: $!\n" if( !$quiet_opt ); 
   }

   @dirs = grep( !/^(\.|\.\.)$/, @dirs );

   return @dirs;
}
1;
