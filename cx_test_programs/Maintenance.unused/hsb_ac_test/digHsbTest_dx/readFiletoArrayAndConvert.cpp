#include <iostream>

// Needed for the ifstream class
#include <fstream>

// Needed for the setw stream manipulator
#include <iomanip>

#include <vector>
#include <string>
#include "readFileToArray.h"
using namespace std;

// A structure used to store time

//int write();
//int read();
//int axtoi(char *hexStg) ;
//int getFileToArray(char *filePath);
int getFileToArray(char *filePath, int readLines, int headLines, int *outInt, int *outInt1, float *outFloat, float *outFloat2)
{

//	fstream fvarAwgVolts; //store AwgVolt into 1 dim Array
//	fstream fvarDigCode;  //
	// STEP1: OPEN THE FILE TO BE READ
	// ifstream is an object reprenting an input file stream
	// it can be used just like you use cin but reads a file instead of the standard input stream
	// To open a file with it, specify the name of the file in the parenthesis
	// alternatively, you could write:
	// ifstream file_to_read;
	// file_to_read.open("data.txt");
	// The file does not have to be .txt, any file name will do, like "hello", as long as its ASCII
	// (Binary file can also be accepted, it's just that the program I wrote does not process binary
	ifstream file_to_read(filePath);//("dnl.txt");
	const int max_num_of_char_in_a_line = 512;// Maximum number of characters expected in a single line in the header
	int num_of_header_lines = headLines; // Number of header files to skip

	// STEP2: SKIP ALL THE HEADER LINES

	// The ignore member function ignores the number of characters in its first parameter
	// or until the character in the 2nd paramter is reached. In this case, the newline character.

	for(int j = 0; j < num_of_header_lines; ++j)
	file_to_read.ignore(max_num_of_char_in_a_line, '\n');

	// STEP3: READ THE FILE AND STORE THE DATA READ INTO ARRAYS

	// These are arrays to store the processed data.
	// vector objects are being used instead of the traditional array
	// because vector objects can grow dynamically in size at runtime
	// while traditional arrays have a fixed size.
	// (ex: Time time_array[50] can hold 50 Time structures at max
	// Note: The type of elements stored in a vector is specified in the
	// template argument (that is between < and >)

	vector<int> num_array;
	vector<int> code_array;
	vector<int> code1_array;
	vector<float> volt4_array, volt5_array;
	vector<char*> preChar_array, preChar1_array;

	// Keep reading while the End Of File character is NOT reached
	int i = 0;
	while(!file_to_read.eof() && i < readLines) 
	{

		// Read 2 characters and store them in time_read.hours
		// P.S.: the setw stream manupulator tells the stream to read only 2 characters
		//file_to_read >> setw(2) >> time_read.hours;
		//file_to_read >> setw(5) >> time_read.hours;
		// Ignore one character. In our case, the : character
		//file_to_read.ignore(1);
		//file_to_read.ignore(1);

		int num;
		int decCode;
		int decCode1;
		float volt4, volt5;
		char preChar[3], preChar1[3],preChar2[3], HexChar[5], HexChar1[5],HexChar2[5] ;

		// Read the volt values and store them in volt1, volt2 and volt3
		// Remeber that the default behaviour of a stream is to read until the space character is reached
		//float volt1,volt2,volt3;
		//file_to_read >> volt1 >> volt2 >> volt3;

		file_to_read>> setw(5)>>num ;			//read index
		file_to_read >>setw(3) >> preChar ;		//read prefix of Hex
		file_to_read >>setw(5) >> HexChar ;		//read 4 Hex digit
		//file_to_read >>setw(7) >> HexChar ;		//read Hex char
		
		file_to_read >> setw(6) >> decCode ;	//read Awg Dec Int
		file_to_read >> setw(12)>> volt4 ;		//read Awg float voltage
		
		file_to_read >> setw(3) >> preChar1 ;	//read prefix of Hex
		file_to_read >> setw(5) >> HexChar1 ;	//read 4 Hex digit
		//file_to_read >> setw(7) >> HexChar1 ;	//read DigOrg Hex char
		file_to_read >> setw(3) >> preChar2 ;	//read prefix of Hex
		file_to_read >> setw(5) >> HexChar2 ;	//read Dig Hex char
		
		file_to_read >> setw(6) >> decCode1 ;	//read Dig Dec Int
		file_to_read >> setw(12)>> volt5;		//read float voltage
 
		outFloat[i] = volt4;  //send to outArray
		outFloat2[i] = volt5;
		//int code, code1;
		//code = axtoi(HexChar) ;
		//code1 = axtoi(HexChar1) ;
		outInt[i] = decCode;     //send to outArray
		outInt1[i]= decCode1;     //send to outArray
/*
		num_array.push_back(num);

		preChar_array.push_back(HexChar);
		code_array.push_back(code);

		volt4_array.push_back(volt4);

		preChar1_array.push_back(HexChar1);
		code1_array.push_back(code1);

		volt5_array.push_back(volt5);

		cout << preChar_array[i] << '\n';
		cout << hex<<code<< '\n';
*/		i++;
	}

	// STEP4: USE THE DATA READ AND STORED IN THE ARRAY HOW EVER YOU WANT
	// I JUST PRINT THEM TO THE SCREEN
/*
	// Print all the Time structuers read
	cout << "Display data from array to screen:\n";

	cout << "Display Volt4:\n";
	for(vector<float>::size_type l = 0; l < volt4_array.size(); ++l)
	cout << volt4_array[l] << '\n';

	cout << "Display Volt5:\n";
	for(vector<float>::size_type k = 0; k < volt4_array.size(); ++k)
	cout << volt4_array[k] << '\n';
*/
	return 0;
}
//-----------------------------------------------------------------------
int getFileToArray2(char *filePath, int readLines, int headLines, int *outInt,float *outFloat)
{
	ifstream file_to_read(filePath);//
	const int max_num_of_char_in_a_line = 512;// Maximum number of characters expected in a single line in the header
	int num_of_header_lines = headLines; // Number of header files to skip

	// STEP2: SKIP ALL THE HEADER LINES
	// The ignore member function ignores the number of characters in its first parameter
	// or until the character in the 2nd paramter is reached. In this case, the newline character.

	for(int j = 0; j < num_of_header_lines; ++j)
	file_to_read.ignore(max_num_of_char_in_a_line, '\n');

	// STEP3: READ THE FILE AND STORE THE DATA READ INTO ARRAYS
	// Keep reading while the End Of File character is NOT reached
	int i = 0;
	while(!file_to_read.eof() && i < readLines) 
	{
		float volt1;
		int num, decCode;
		char preChar[3], HexChar[5];

		// Read the volt values and store them in volt1, volt2 and volt3
		file_to_read>> setw(5)>>num ;			//read index
		
		file_to_read >>setw(3) >> preChar ;		//read prefix of Hex
		file_to_read >>setw(5) >> HexChar ;		//read 4 Hex digit
	
		file_to_read >> setw(6) >> decCode ;	//read Dec Int

		file_to_read >> setw(12)>> volt1 ;		//read float voltage
		
		outFloat[i] = volt1;  //send to outArray
		outInt[i] = decCode;  //send to outArray
		i++;
	}
	return 0;
}	
	
//------------------------------------------------------------------------
int write ()

{	
	fstream fvar;
	int i;

	fvar.open("test.dat",ios::out);

	for(i=0; i< 10; i++)
		fvar << i << endl;

	fvar.close();

	return 0;
}
//==================================================================
int read()
{	
	fstream fvar;
	int i,arr[10];

	fvar.open("test.dat",ios::in);

	for(i=0; i<10; i++)
	{	
		fvar >> arr[i];
		cout << arr[i] << " ";
	}

	fvar.close();

	return 0;
}

//====================================================================
int axtoi(char *hexStg) 
{
  int n = 0;         // position in string
  int m = 0;         // position in digit[] to shift
  int count;         // loop index
  int intValue = 0;  // integer value of hex string
  int digit[5];      // hold values to convert
  while (n < 4) {
     if (hexStg[n]=='\0')
        break;
     if (hexStg[n] > 0x29 && hexStg[n] < 0x40 ) //if 0 to 9
        digit[n] = hexStg[n] & 0x0f;            //convert to int
     else if (hexStg[n] >='a' && hexStg[n] <= 'f') //if a to f
        digit[n] = (hexStg[n] & 0x0f) + 9;      //convert to int
     else if (hexStg[n] >='A' && hexStg[n] <= 'F') //if A to F
        digit[n] = (hexStg[n] & 0x0f) + 9;      //convert to int
     else break;
    n++;
  }
  count = n;
  m = n - 1;
  n = 0;
  while(n < count) {
     // digit[n] is value of hex digit at position n
     // (m << 2) is the number of positions to shift
     // OR the bits into return value
     intValue = intValue | (digit[n] << (m << 2));
     m--;   // adjust the position to set
     n++;   // next digit to process
  }
  return (intValue);
}

