/* lzp -- command line interface for testing the compression algorithm
 * opens an input file and reads it into a vector,
 * calls the compression or expansion routine,
 * opens an output files and writes it from a vector.
 *
 *
 * the usage is similar to gzip
 *
 * multiple files can be compressed or decompressed with one command
 *
 * compressed file names are
 * the uncompressed file name appended with an extension of .ltxz
 * the uncompressed file is not deleted
 *
 * decompressed file names are
 * the compressed file name stripped of the .ltxz extension
 * with the -e or --extension option, an extension of .ltxunz is appended
 * the compressed file is not deleted
 *
 * with the -c or --stdout option, the output can be sent to the stdout
 * and redirected to a file for any file name
 *
 * The analyze option allows one to collect data and produce the codes.  The input has the
 * following format where all data is represented in hexadecimal text:
 *
 *            number of bytes in block in hex (i.e. 0x....)
 *            0x....... 0x.... 0x....
 *
 * If number of bytes exceeds hexidecimal values in the file, then zeros will be supplied 
 * for the missing values.
 */


#include "lzp.hxx"
#include "lzss.hxx"
#include "memDiag.hxx"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>


// file scope variables

static const char *CompressionName = "lzss with rle compression, using 12 bit characters";

static const char *program_usage   = 
                      "[flags and input files in any order]\n\n"
                      "-d | -decompress force decompression\n"
                      "-z | -compress   force compression\n"
                      "-a | -analyze    analyze text compressed data (hex format)\n"
                      "-c | -stdout     output text to standard output\n"
                      "-m | -memory     output Memory Decompression Data to file\n"
                      "-v | -verbose    print file names and ratios, program information\n"
                      "-s | -statistics print compression statistics\n"
                      "-h | -help       print this message\n";

static const char* commandErr = "Unable to process -d and -z simultaneously\n";

enum Command {NilCmd, CompressCmd, DecompressCmd, AnalyzeCmd};


enum OutputPort {FileOutput, TextOutput, MemDiagOutput};


#define compressed_ext    "ltxz"


static unsigned scale[] = {1, 10, 100, 1000, 10000, 100000, 1000000, 10000000, 
                                                                     100000000, 1000000000};


static unsigned mask[] = {0x00000000, 
                          0x00000001, 0x00000003, 0x00000007, 0x0000000f,
                          0x0000001f, 0x0000003f, 0x0000007f, 0x000000ff,
                          0x000001ff, 0x000003ff, 0x000007ff, 0x00000fff,
                          0x00001fff, 0x00003fff, 0x00007fff, 0x0000ffff,
                          0x0001ffff, 0x0003ffff, 0x0007ffff, 0x000fffff,
                          0x001fffff, 0x003fffff, 0x007fffff, 0x00ffffff,
                          0x01ffffff, 0x03ffffff, 0x07ffffff, 0x0fffffff,
                          0x1fffffff, 0x3fffffff, 0x7fffffff, 0xffffffff,
                          };



class ZipData {

unsigned char* p;                             // Pointer to next byte in compressed data
unsigned char* e;                             // End (one byte past last) of compressed data
unsigned       b;                             // shifting buffer
unsigned       cnt;

public:

  ZipData(unsigned char* compressed, int size) 
                                         {p = compressed; e = p + size - 4; b = 0; cnt = 0;}
 ~ZipData() {}

  unsigned get(unsigned noBits);

  unsigned getCRC();

  bool     eof() {return p >= e && (cnt == 0 || cnt > 32);}
  };



OutputPort outputPort        = FileOutput;
bool       verbose           = false;
bool       print_statistics  = false;
bool       flag              = false;



// Local Functions


static void     compress(  char* fileName);
static void     decompress(char* fileName);
static void     analyze(   char* fileName);

static bool     getToken(FILE* lu, char*& tok);
static signed int     file_size(char *name);
static char*    get_short_name(char* long_name);
static void     usage_exit(char *prog_name);
static void     print_ratios(char *input, char *output);
static bool     readUncompressedData(FILE* lu, ltx_char* data, int& dataSize);
static bool     readCompressedData(FILE* lu, ltx_byte* data, int& dataSize);
static void     writeCompressedData(FILE* olu, int dataSize, ltx_byte* data);
static void     writeUncompressedData(FILE* olu, int dataSize, ltx_char* data);
static void     displayCompressedData(int dataSize, ltx_byte* data);
static void     displayDict(ZipData& z);
static void     displayLit(ZipData& z);
static void     displayRle(const char* code, ZipData& z, unsigned rptWidth);
static void     displayUncompressedData(int dataSize, ltx_char* data);
static void     displayUncompressedWord(Byte b);
static void     finDisplayUncompressedData();




int main(int argc, char *argv[]) {
FILE*      ls;
char       buff[256];
int        i;
Command    cmd        = NilCmd;
char       fileName[256];

  // check for only command name
  
  if (argc == 1) usage_exit(argv[0]);
  
  // check flags

  for (i = 1; i < argc; i++) {

    if (strcmp(argv[i], "-d") == 0 || strcmp(argv[i], "-decompress") == 0) {
      
      if (cmd != NilCmd) {printf(commandErr); return 1;}

      cmd = DecompressCmd; flag = true;
      }

    else if (strcmp(argv[i], "-z") == 0 || strcmp(argv[i], "-compress") == 0) {

      if (cmd != NilCmd) {printf(commandErr); return 1;}
      
      cmd = CompressCmd; flag = true;
      }

    else if (strcmp(argv[i], "-a") == 0 || strcmp(argv[i], "-analyze") == 0) {

      if (cmd != NilCmd) {printf(commandErr); return 1;}
      
      cmd = AnalyzeCmd; flag = true;
      }


    else if (strcmp(argv[i], "-c") == 0 || strcmp(argv[i], "-stdout") == 0) 
                                                     {outputPort = TextOutput; flag = true;}

    else if (strcmp(argv[i], "-m") == 0 || strcmp(argv[i], "-memory") == 0) 
                                                  {outputPort = MemDiagOutput; flag = true;}

    else if (strcmp(argv[i], "-v") == 0 || strcmp(argv[i], "-verbose") == 0) 
                                                              {verbose = true; flag = true;}

    else if (strcmp(argv[i], "-s") == 0 || strcmp(argv[i], "-statistics") == 0) 
                                                     {print_statistics = true; flag = true;}

    else if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "-help") == 0) 
                                                                      {usage_exit(argv[0]);}

    else if (*(argv[i]) == '-') {printf("invalid option %s\n", argv[i]); flag = true;}

    if (flag == true) {strcpy(argv[i], ""); flag = false;}
    }
  
  // shell ls command

  strcpy(buff, "ls ");

  for (i = 1; i < argc; i++) {strcat(buff, argv[i]); strcat(buff, " ");}

  // run the ls command through the shell to glob file names

  ls = popen(buff, "r");                if (!ls) perror("popen");

  while (fgets(buff, sizeof(buff), ls)) {

    *(strchr(buff, '\n')) = 0; strcpy(fileName, buff);

    // check for compress
  
    switch (cmd) {
      case CompressCmd  :   compress(fileName); break;
      case DecompressCmd: decompress(fileName); break;
      case AnalyzeCmd   :    analyze(fileName); break;
      default           : printf("Need either -d or -z command\n");
      }
    }

  pclose(ls); return 0;
  }


// print out the usage message when the program is run with no parameters

static void usage_exit(char *prog_name) {

  printf("%s\n", CompressionName);

  printf("\nusage:  %s %s\n", get_short_name(prog_name), program_usage); exit(0);
  }


// argv[0] generally holds the fully qualified path name of the program being run
// a half-hearted attempt to strip out that path info and file extension

static char* get_short_name(char* long_name) {
char *short_name;
char *extension;

  short_name = strrchr(long_name, '\\');

  if (short_name == NULL) short_name = strrchr(long_name, '/');

  if (short_name == NULL) short_name = strrchr(long_name, ':');

  if (short_name != NULL) short_name++;
  else                    short_name = long_name;

  extension = strrchr(short_name, '.');

  if (extension != NULL) *extension = '\0';

  return short_name;
  }


// Compress one file

static void compress(char* fileName) {
char      outputFileName[256];
FILE*     lu;
FILE*     olu;
ltx_char  data[max_decompressed_words];
int       input_buffer_size;
int       block;
ltxzip    pin;
ltx_byte* compressed_data;
int       compressed_size;
int       i, j;
MemDiag   mem;

  //  open the file to compress

  lu = fopen(fileName, "r");

  if (!lu) {printf("error opening %s for input\n", fileName); return;}

  switch (outputPort) {
    case FileOutput   : strcpy(outputFileName, fileName); strcat(outputFileName, ".");
                      
                        strcat(outputFileName, compressed_ext);

                        olu = fopen(outputFileName, "w");

                        if (!olu) 
                          {printf("error opening %s for output\n", outputFileName); return;}
                        break;
                      
    case TextOutput   : strcpy(outputFileName, "stdout"); break;

    case MemDiagOutput: mem.open(fileName); break;

    default           : break;
    }

  for (block = 0; readUncompressedData(lu, data, input_buffer_size); block++) {

    if (input_buffer_size > 0) {

      // compress the block of data

      memset(&statistics, 0, sizeof(statistics));

      pin.make_packet(input_buffer_size, data, compressed_size, compressed_data);

      if (verbose || outputPort == TextOutput) printf("\n");

      if (verbose) {

        printf("\nCompressing %s to %s block[%d]\n", fileName, outputFileName, block);
        printf("%s\n", CompressionName);
        printf("uncompressed length     %u\n",     pin.get_uncompressed_length());
        printf("uncompressed length crc 0x%02x\n", pin.get_uncompressed_length_crc());
        printf("compressed data crc     0x%08x\n", pin.get_compressed_crc());
        }

      // write the compressed data back to the compressed file or display file

      switch (outputPort) {
        case FileOutput   : writeCompressedData(olu, compressed_size, compressed_data);
                            break;
                          
        case TextOutput   : displayCompressedData(compressed_size, compressed_data);
                            break;

        case MemDiagOutput: mem.addBlock(pin.get_uncompressed_length(), compressed_data, 
                                                 compressed_size, pin.get_compressed_crc()); 
                            break;

        default           : break;
        }

      if (print_statistics) {

          printf("\nStatistics    Length  Count\n---------------------------\n");
          printf(  "literal characters:  %6i\n", statistics.literal);
        
        for (i = match_length_min; i <= look_ahead_size; i++)
          if (statistics.dict[i] != 0) 
                                   printf("dictionary    %6i %6i\n", i, statistics.dict[i]);

        for (i = 0; i <= look_ahead_size; i++)
          for (j = 0; j <= ((1 << 16) - 1); j++)
            if (statistics.rle[i][j] != 0) 
              printf("rle.%i%*s%6i %6i\n", i, 10-width(i), "", j, statistics.rle[i][j]);
         }
      }
    }

  fclose(lu);
  
  switch (outputPort) {
    case FileOutput   : fclose(olu); print_ratios(fileName, outputFileName); break;
    case TextOutput   : break;
    case MemDiagOutput: mem.close(); break;
    }
  }



//--------------------------------------------------------------------
// Read upto a maximum of max_decompressed_words from the input file
// into the uncompressed_data buffer. Return the number of words read
// in uncompressed_size, and return true, if at the end of the file.
//--------------------------------------------------------------------

static bool readUncompressedData(FILE* lu, ltx_char* data, int& dataSize) {

  dataSize = fread(data, sizeof(ltx_char), max_decompressed_words, lu);

  return dataSize > 0;
  }



static void writeCompressedData(FILE* olu, int dataSize, ltx_byte* data) {

  fwrite(&dataSize, sizeof(int), 1, olu);                     // write the size of the block
                                                              
  fwrite(data, sizeof(ltx_byte), dataSize, olu);              // write the block data
  }


// Read file into buffer and display compressed data

static void analyze(char* fileName) {
FILE*    lu;
unsigned blkSize;
unsigned noWords = 0;
unsigned word;
unsigned blk[8192];
char*    tok;
char*    endptr;

  lu = fopen(fileName, "r");

  if (!lu) {printf("error opening %s for input\n", fileName); return;}

  if (!getToken(lu, tok)) {printf("No blk size\n"); return;}

  blkSize = strtoul(tok, &endptr, 16); printf("\nBlock Size = %u\n\n", blkSize);

  if (*endptr) {printf("Error reading block size\n"); return;}

  while (getToken(lu, tok)) {
    
    blk[noWords] = word = strtoul(tok, &endptr, 16);

    if (*endptr) 
              {printf("Error reading hex value: %s from file %s\n", tok, fileName); return;}

    printf("%03u:  0x%08x (%u)\n", noWords*4, word, word);

    noWords++;
    }

  printf("\nBlock Interpreted\n");

  displayCompressedData(blkSize, (Byte*) &blk[0]);
  
  printf("\nUncompressed Length CRC is %scorrect\n", 
                                                 crc8_check((Byte*) blk, 0, 3) ? "" : "in");
  printf("Block CRC is %scorrect\n", crc32_check((Byte*) blk, 4, blkSize-1) ? "" : "in");
  }



static bool getToken(FILE* lu, char*& tok) {
static char  line[1024]  = {0};
static char* p           = line;
static const char* delim       = " \n\t";  
char* l;

  while ((tok = strtok_r(p,  delim, &l)) == 0) {
    
    if (!fgets(line, sizeof(line), lu)) return false;
    
    p = line;
    }

  p = 0; return true;
  }



static void displayCompressedData(int dataSize, ltx_byte* data) {
ZipData  z(data, dataSize);
unsigned lng;
unsigned code;

  printf("\nBlock Size:                  %6i\n", dataSize);

  printf(  "Length of Uncompressed Data: %6i\n", lng = z.get(24));

  printf(  "CRC of Length:                   %02x\n\n", z.get(8));

  while (!z.eof()) {

    code = z.get(1);                if (!code)      {displayDict(z); continue;}

    code = (code << 1) | z.get(1);  if (code ==  2) {displayLit(z); continue;}

    code = (code << 1) | z.get(1);  if (code ==  6) {displayRle("110 ", z,  4); continue;}

    code = (code << 1) | z.get(1);  if (code == 14) {displayRle("1110", z,  8); continue;}
                                                     displayRle("1111", z, 16);
    }

  printf("\nCRC: 0x%08x\n", z.getCRC());
  }



static void  displayDict(ZipData& z) {
unsigned index;
unsigned lng;

  if (z.eof()) return;
  index = z.get(12);
  if (z.eof()) return;
  lng   = z.get(3);
  
  printf("0     0x%03x (%i)%*s", index, index, 7-width(index), "");

  lng = lng < 7 ? lng + 2 : z.get(6) + 9;

  printf("  %2i", lng);

  printf("        dict  %4i, %2i\n", index, lng);
  }


static void  displayLit(ZipData& z) {
unsigned lit;

  if (z.eof()) return;
  lit = z.get(12);

  printf("10    0x%03x (%i)%*s", lit, lit, 7-width(lit), "");

  printf("            lit  0x%03x\n", lit);
  }


static void  displayRle(const char* code, ZipData& z, unsigned rptWidth) {
unsigned rpt;
unsigned lng;
  
  if (z.eof()) return;
  rpt = z.get(rptWidth) + 1;

  if (z.eof()) return;
  lng = z.get(1);
                  
  if (!lng) lng = 1;

  else {
    if (z.eof()) return;
    lng = (lng << 1) | z.get(1);
  
    if (lng != 2) {if (z.eof()) return;
     lng = z.get(5) + 3;}
  }

  printf("%s 0x%04x (%i)%*s  %2i", code, rpt, rpt, 7-width(rpt), "", lng);

  printf("        rle  %5i, %2i\n", rpt, lng);
  }


unsigned ZipData::get(unsigned noBits) {

  if (eof()) return 0;

  if (noBits <= 0 || 32 < noBits) 
                            {printf("Bits requested, %i, is incorrect\n", noBits); exit(1);}

  if (p < e) while (noBits > cnt) {b = (b << 8) + *p++; cnt += 8;}

  if (cnt > 32) printf("Whoops\n");

  cnt -= noBits;
   
  return (b >> cnt) & mask[noBits];
  }


unsigned ZipData::getCRC() {
unsigned char* q = e;
unsigned       i;

  for (i = 0; i < 4; i++) b = (b << 8) | *q++;

  return b;
  }


unsigned width(unsigned v) {
unsigned i;

  for (i = 1; i < no_elements(scale); i++) if (scale[i] > v) return i;

  return 10;
  }


/*
 * This routine prints out the compression ratios after the input
 * and output files have been closed.
 */
static void print_ratios(char* input, char* output) {
double input_size;
double output_size;
double ratio;

  input_size = file_size(input);

  if (input_size == 0) input_size = 1;

  output_size = file_size(output);

  ratio = 100.0 - (output_size * 100.0 / input_size);

  printf("\ninput bytes:        %6.f\n", input_size);
  printf("output bytes:       %6.f\n", output_size);
  
  if (output_size == 0) output_size = 1;

  printf("compression ratio:  %6.2f%%\n", ratio);
  }


/* This routine is used by main to print out get the size of a file after
 * it has been closed.  It does all the work, and returns a long.  The
 * main program gets the file size for the plain text, and the size of
 * the compressed file, and prints the ratio. */

#ifndef SEEK_END
#define SEEK_END 2
#endif

static signed int file_size(char *name) {
signed int eof_ftell;
FILE *file;

    
  file = fopen(name, "r");      if (file == NULL) return 0;

  fseek(file, 0L, SEEK_END); eof_ftell = ftell(file); fclose(file); return eof_ftell;
  }



// Decompress one file

static void decompress(char* fileName) {
char      outputFileName[256];
FILE*     lu;
FILE*     olu;
char*     ext;
ltx_byte  compressed_data[max_decompressed_words*2];
int       compressed_buffer_size;
ltxzip    pin;
ltx_char* data;
int       dataSize;
int       status;

  strcpy(outputFileName, fileName); ext = strrchr(outputFileName, '.'); 

  if (ext) ext++;

  if (ext == nullptr || strcmp(ext, compressed_ext) != 0) {printf("%s is not an ltxzip file\n", fileName); return;}

  ext--; *ext = 0; strcat(outputFileName, ".ltxunz");

  //  open the file to compress

  lu = fopen(fileName, "r");

  if (!lu) {printf("error opening %s for input\n", fileName); return;}

  // open the output file?

  switch (outputPort) {

    case FileOutput : olu = fopen(outputFileName, "w");

                      if (!olu) 
                        {printf("error opening %s for output\n", outputFileName); return;}
                      break;

    case TextOutput : strcpy(outputFileName, "stdout"); break;

    default         : printf("This output port not implemented for decompression\n"); 
                      return;
    }

  while (readCompressedData(lu, compressed_data, compressed_buffer_size)) {

    if (compressed_buffer_size > 0) {

      // compress the block of data 

      status = pin.expand_packet(compressed_buffer_size, compressed_data, dataSize, data);

      if (status !=  0) {

        printf("error in decompression: "); 
        
        switch (status) {
          case -1 : printf ("compress_data_crc_error \n");      break;
          case -2 : printf ("uncompress_length_crc_error \n");  break;
          case -3 : printf ("both crcs wrong \n");              break;
          } 

        return;
        }
            
      // write the compressed data back to the compressed file or display

      switch (outputPort) {
        
        case FileOutput : writeUncompressedData(olu, dataSize, data); break;

        case TextOutput : displayUncompressedData(dataSize, data);    break;

        case MemDiagOutput : break;
        }
      }
    }

  fclose(lu);

  switch (outputPort) {
    case FileOutput : fclose(olu); break;
    case TextOutput : finDisplayUncompressedData(); break;
    case MemDiagOutput : break;
    }
  }



static bool readCompressedData(FILE* lu, ltx_byte* data, int& dataSize) {
int block_size = 0;
int noBytes;
  
  // read the size of the compressed block

  noBytes = fread(&block_size, sizeof(int), 1, lu);      if (!noBytes) return false;

  // read the compressed block  

  dataSize = fread(data, sizeof(ltx_byte), block_size, lu); 
  
  return dataSize > 0;
  }


  
// write the block data

static void writeUncompressedData(FILE* olu, int dataSize, ltx_char* data) 
                                            {fwrite(data, sizeof(ltx_char), dataSize, olu);}




static void displayUncompressedData(int dataSize, ltx_char* data) {
  
  for (int index = 0; index < dataSize; index++) displayUncompressedWord(data[index]);
  }
  

static unsigned count = 0;


static void finDisplayUncompressedData() {
int i;  
  
  if (count % 4) for (i = 0; i < 3; i++) displayUncompressedWord(0);

  if (count % 32) printf("\n");
  }


static void displayUncompressedWord(Byte b) {
static unsigned word  = 0;
static unsigned rover = 1;

  if (count % 32 == 0) {

    for (; rover < no_elements(scale); rover++) if (count < scale[rover]) break;

    printf("%u:%*s", count, 9-rover, "");
    }

  word = (word << 8) | b; count++;

  if (count % 4  == 0) {
    
    printf("  0x%08x", word);
    }

  if (count % 32 == 0) printf("\n");
  }

