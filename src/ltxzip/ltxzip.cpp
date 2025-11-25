

#ifdef HAVE_CONFIG_H
#include <config.h>
#endif

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <ltxzip_obj.hxx>
#include "ltxzip.hxx"
#include "lzss.hxx"






/*
 * command line interface for testing the compression algorithm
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
 */





// file scope variables

char *CompressionName = "lzss with rle compression, using 12 bit characters";
char *program_usage           = "[flags and input files in any order]\n\n"
                                "-d --decompress        force decompression\n"
                                "-z --compress          force compression\n"
                                "-e --extension         append .ltxunz extension on decompression\n"
                                "-c --stdout            write to standard output\n"
                                "-v --verbose           print file names and ratios, program information\n"
                                "-s --statistics        print compression statistics\n"
                                "-h --help              print this message\n";





int main(int argc, char *argv[])
{

FILE* ls;
char filename_input[256];
char filename_output[256];
char buff[(1 << 18)];
char* ext;

int i, j;
int result;


int decompress = FALSE;
int compress = FALSE;
int decompressed_extension = FALSE;
int to_stdout = FALSE;
int verbose = FALSE;
int print_statistics = FALSE;
int flag = FALSE;

char* compressed_ext = "ltxz";
char* decompressed_ext = "ltxunz";




// check for only command name
if (argc == 1)
    usage_exit(argv[0]);


// check flags
for (i = 1; i < argc; i++)
    {
    if (strcmp(argv[i], "-d") == 0 ||
        strcmp(argv[i], "--decompress") == 0)
        {
        decompress = TRUE;
        flag = TRUE;
        }
    else if (strcmp(argv[i], "-z") == 0 ||
             strcmp(argv[i], "--compress") == 0)
        {
        compress = TRUE;
        flag = TRUE;
        }
    else if (strcmp(argv[i], "-e") == 0 ||
             strcmp(argv[i], "--extension") == 0)
        {
        decompressed_extension = TRUE;
        flag = TRUE;
        }
    else if (strcmp(argv[i], "-c") == 0 ||
             strcmp(argv[i], "--stdout") == 0)
        {
        to_stdout = TRUE;
        flag = TRUE;
        }
    else if (strcmp(argv[i], "-v") == 0 ||
             strcmp(argv[i], "--verbose") == 0)
        {
        verbose = TRUE;
        flag = TRUE;
        }
    else if (strcmp(argv[i], "-s") == 0 ||
             strcmp(argv[i], "--statistics") == 0)
        {
        print_statistics = TRUE;
        flag = TRUE;
        }
    else if (strcmp(argv[i], "-h") == 0 ||
             strcmp(argv[i], "--help") == 0)
        {
        usage_exit(argv[0]);
        }
    else if (*(argv[i]) == '-')
        {
        printf("invalid option %s\n", argv[i]);
        flag = TRUE;
        }

    if (flag == TRUE)
        {
        strcpy(argv[i], "");
        flag = FALSE;
        }
    }



// shell ls command
strcpy(buff, "ls ");
for (i = 1; i < argc; i++)
    {
    strcat(buff, argv[i]);
    strcat(buff, " ");
    }

// run the ls command through the shell to glob file names
ls = popen(buff, "r");
if (!ls)
    perror("popen");



// check for compress
if ((strcmp(get_short_name(argv[0]), "ltxzip") == 0 && !decompress) ||
    (strcmp(get_short_name(argv[0]), "ltxunzip") == 0 && compress && !decompress))
  {
    while (fgets(buff, sizeof(buff), ls))
      {
        // get rid of new line
        *(strchr(buff, '\n')) = '\0';
        strcpy(filename_input, buff);
	
	// create compression object
        ltxzip pin;
	ltx_char uncompressed_data[max_decompressed_words];
	
	// get the ouput file name
	strcpy(filename_output, filename_input);
	strcat(filename_output, ".");
	strcat(filename_output, compressed_ext);
	
	//  open the file to compress
	FILE* input = fopen(filename_input, "r");
	if (input == NULL)
	  {
	    printf("error opening %s for input\n", filename_input);
	    return -1;
	  }

	FILE* output = NULL;
	if (to_stdout == FALSE)
	  {
	    // open the output file
	    output = fopen(filename_output, "w");
	    if (output == NULL)
	      {
		printf("error opening %s for output\n", filename_output);
		return -1;
	      }
	  }

	int input_buffer_size;
	int done = FALSE;
	int block = 0;
	while (done == FALSE)
	  {
	    done = read_decompressed_buffer(input, uncompressed_data, input_buffer_size);
	    
	    if (input_buffer_size > 0)
	      {
		// compress the block of data 
		ltx_byte* compressed_data;
		int compressed_size;
		
		pin.make_packet(input_buffer_size, uncompressed_data, 
				compressed_size, compressed_data);
		
		if (to_stdout)
		  display_compressed_buffer(compressed_size, compressed_data);
		else
		  // write the compressed data back to the compressed file
		  write_compressed_buffer(output, compressed_size, compressed_data);
		
		if (verbose)
		  {
		    printf("\ncompressing %s to %s block[%d]\n", filename_input, filename_output, block);
		    printf("%s\n", CompressionName);
		    printf("uncompressed length crc %x\n", pin.get_uncompressed_length_crc());
		    printf("compressed data crc %x\n", pin.get_compressed_crc());
		  }
		if (print_statistics)
		  {
		    printf("\n");
		    printf("literal characters:  %d\n", statistics.literal);
		    for (i = match_length_min; i <= look_ahead_size; i++)
		      if (statistics.dict[i] != 0)
                        printf("dictionary length %d:  %d\n", i, statistics.dict[i]);
		    for (i = 0; i <= look_ahead_size; i++)
		      for (j = 0; j <= ((1 << 16) - 1); j++)
                        if (statistics.rle[i][j] != 0)
			  printf("rle length:  %d    count:  %d\n", i, j);
		  }
	      }

	    block++;
	  }


	fclose(input);

	if (to_stdout == FALSE)
	  fclose(output);

	if (to_stdout == FALSE)
	  print_ratios(filename_input, filename_output);

      }
    
    result = pclose(ls);
    return(0);
  }

// check for decompress
else if ((strcmp(get_short_name(argv[0]), "ltxunzip") == 0 && !compress) ||
         (strcmp(get_short_name(argv[0]), "ltxzip") == 0 && decompress && !compress))
    {
      while (fgets(buff, sizeof(buff), ls))
        {
	  // get rid of new line
	  *(strchr(buff, '\n')) = '\0';
	  strcpy(filename_input, buff);
	  
	  strcpy(filename_output, filename_input);
	  ext = strrchr(filename_output, '.');
	  ext++;
	  if (strcmp(ext, compressed_ext) == 0)
            {
	      ext--;
	      *ext = '\0';
            }
	  else
            {
	      printf("%s is not an ltxzip file\n", filename_input);
	      return(-1);
            }
	  if (decompressed_extension)
            {
	      strcat(filename_output, ".");
	      strcat(filename_output, decompressed_ext);
            }
	  
	  
	  // create compression object
	  ltxzip pin;
	  ltx_byte compressed_data[max_decompressed_words*2];
	  
	  //  open the file to compress
	  FILE* input = fopen(filename_input, "r");
	  if (input == NULL)
	    {
	      printf("error opening %s for input\n", filename_input);
	      return -1;
	    }

	  FILE* output = NULL;
	  if (to_stdout == FALSE)
	    {
	      // open the output file
	      output = fopen(filename_output, "w");
	      if (output == NULL)
		{
		  printf("error opening %s for output\n", filename_output);
		  return -1;
		}
	    }
	  
	  int compressed_buffer_size;
	  int done = FALSE;
	  int block = 0;
	  while (done == FALSE)
	    {
	      done = read_compressed_buffer(input, compressed_data, compressed_buffer_size);
	      
	      if (compressed_buffer_size > 0)
		{
		  // compress the block of data 
		  ltx_char* uncompressed_data;
		  int uncompressed_size;
		  
		  int status = pin.expand_packet(compressed_buffer_size, compressed_data, 
					       uncompressed_size, uncompressed_data);
		  status = 0;
		  if (status !=  0)
		    {
		      printf("error in decompression: ");
		      switch (status) {
		      case -1:printf ("compress_data_crc_error \n");break;
		      case -2:printf ("uncompress_length_crc_error \n");break;
		      case -3:printf ("both crcs wrong \n");break;
		      }
		      return -1;
		    }
		
		  if (to_stdout)
		    display_uncompressed_buffer(uncompressed_size, uncompressed_data);
		  else
		  // write the compressed data back to the compressed file
		  write_uncompressed_buffer(output, uncompressed_size, uncompressed_data);
		}
	    }
	  
	  fclose(input);
	  if (to_stdout == FALSE)
	    fclose(output);
        }
      result = pclose(ls);
      return(0);
    }

return 0;
}

//--------------------------------------------------------------------
// Read upto a maximum of max_decompressed_words from the input file
// into the uncompressed_data buffer. Return the number of words read
// in uncompressed_size, and return TRUE, if at the end of the file.
//--------------------------------------------------------------------
int read_decompressed_buffer(FILE* input, 
			     ltx_char* uncompressed_data, 
			     int& uncompressed_size)
{
  uncompressed_size = fread(uncompressed_data, sizeof(ltx_char),max_decompressed_words, input);
  int done = feof(input);
  return done;
}

int read_compressed_buffer(FILE* input, 
			   ltx_byte* compressed_data, 
			   int& compressed_size)
{
  int block_size =0;
  // read the size of the compressed block
  int bytes_read = fread(&block_size, sizeof(int), 1, input);

  // read the compressed block
  compressed_size = fread(compressed_data, sizeof(ltx_byte), block_size, input);
  int done = feof(input);
  return done;
}

void write_compressed_buffer(FILE* output, 
			     int compressed_size, 
			     ltx_byte* compressed_data)
{
  // write the size of the block
  fwrite(&compressed_size, sizeof(int), 1, output);
  
  // write the block data
  fwrite(compressed_data, sizeof(ltx_byte), compressed_size, output);

}

void write_uncompressed_buffer(FILE* output, 
			       int uncompressed_size, 
			       ltx_char* uncompressed_data)
{
  // write the block data
  fwrite(uncompressed_data, sizeof(ltx_char), uncompressed_size, output);
}


void display_uncompressed_buffer(int uncompressed_size, 
				 ltx_char* uncompressed_data)
{
for (int index = 0; index < uncompressed_size; index++)
  {
    printf ("uncompressed[%d] = 0x%x\n", index, (int)uncompressed_data[index]);
  }

}


void display_compressed_buffer(int compressed_size, 
			       ltx_byte* compressed_data)
{

  for (int index = 0; index < compressed_size; index++)
    {
      printf ("compressed[%d] = 0x%x\n", index, (int)compressed_data[index]);
    }
}
  




// argv[0] generally holds the fully qualified path name of the program being run
// a half-hearted attempt to strip out that path info and file extension
char* get_short_name (char* long_name)
{

    char *short_name;
    char *extension;

    short_name = strrchr(long_name, '\\');
    if (short_name == NULL)
        short_name = strrchr(long_name, '/');
    if (short_name == NULL)
        short_name = strrchr(long_name, ':');
    if (short_name != NULL)
        short_name++;
    else
        short_name = long_name;
    extension = strrchr(short_name, '.');
    if (extension != NULL)
        *extension = '\0';

    return short_name;
}



// print out the usage message when the program is run with no parameters
void usage_exit(char *prog_name)
{
    printf("%s\n", CompressionName);
    printf("\nusage:  %s %s\n", get_short_name(prog_name), program_usage);
    exit(0);
}


/*
 * This routine is used by main to print out get the size of a file after
 * it has been closed.  It does all the work, and returns a long.  The
 * main program gets the file size for the plain text, and the size of
 * the compressed file, and prints the ratio.
 */
#ifndef SEEK_END
#define SEEK_END 2
#endif

long file_size(char *name)
{
    long eof_ftell;
    FILE *file;

    file = fopen(name, "r");
    if (file == NULL)
        return(0L);
    fseek(file, 0L, SEEK_END);
    eof_ftell = ftell(file);
    fclose(file);
    return(eof_ftell);
}

/*
 * This routine prints out the compression ratios after the input
 * and output files have been closed.
 */
void print_ratios(char *input, char *output)
{
    long input_size;
    long output_size;
    int ratio;

    input_size = file_size(input);
    if (input_size == 0)
        input_size = 1;
    output_size = file_size(output);
    ratio = 100 - (int) (output_size * 100L / input_size);
    printf("\ninput bytes:        %ld\n", input_size);
    printf("output bytes:       %ld\n", output_size);
    if (output_size == 0)
        output_size = 1;
    printf("compression ratio:  %d%%\n", ratio);
}



