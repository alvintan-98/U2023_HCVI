// Container class for the io bifs.

#pragma once

#include "UnisonVars.h"

namespace UTL
    {





	enum CONVERT_FROM
	{
		NO_CONVERT, 
		BIG_ENDIAN_FLOAT,
		BIG_ENDIAN_DOUBLE,
		BIG_ENDIAN_INT16,
		BIG_ENDIAN_INT32,
		BIG_ENDIAN_UNS16,
		BIG_ENDIAN_UNS32
	};
	typedef EnumS<CONVERT_FROM>       ConvertFromS;

	enum WAVE_TYPE
	{
		WAVE_RRECT,	// Real rectangular coordinates (Y only)
		WAVE_CRECT,	// Complex coordinates (REAL and IMG) 
		WAVE_POLAR	// Polar coordinates (MAG and PHASE)
	};
	typedef EnumS<WAVE_TYPE>	WaveTypeS;  // Analog Wave Tool data types



    class UTL_IO
    {
    private:


    public:



    int  Stdin, Stdout;
	int  Stdhdr; // Deprecated Use IO.Stdout instead.
      
         UTL_IO();
        ~UTL_IO();

        //        enum {Stdin = 0, Stdout = 1};



		
        static IntS       Open (const StringS& FileName, const StringS& AccessType);
        


        static IntS       Close (const IntS& FileDescriptor);
        


        static FILE* GetFilePointer (const IntS& FileDescriptor);

 
        
        static IntS       Print (const IntS& FileDescriptor, const StringS& Format);

        static IntS       Print (const IntS& FileDescriptor, const StringS& Format, BasicVar Variable1);

        static IntS       Print (const IntS& FileDescriptor, const StringS& Format, BasicVar Variable1, BasicVar Variable2);
		
        static IntS       Print (const IntS& FileDescriptor, const StringS& Format, BasicVar Variable1, BasicVar Variable2,
		                  BasicVar Variable3);
        
        static IntS       Print (const IntS& FileDescriptor, const StringS& Format, BasicVar Variable1, BasicVar Variable2, 
		                  BasicVar Variable3, BasicVar Variable4);
		
        static IntS       Print (const IntS& FileDescriptor, const StringS& Format, BasicVar Variable1, BasicVar Variable2, 
		                  BasicVar Variable3, BasicVar Variable4, BasicVar Variable5);
		
        static IntS       Print (const IntS& FileDescriptor, const StringS& Format, BasicVar Variable1, BasicVar Variable2, 
		                  BasicVar Variable3, BasicVar Variable4, BasicVar Variable5, BasicVar Variable6);
		
        static IntS       Print (const IntS& FileDescriptor, const StringS& Format, BasicVar Variable1, BasicVar Variable2,
                          BasicVar Variable3, BasicVar Variable4, BasicVar Variable5, BasicVar Variable6, BasicVar Variable7);
		
        static IntS       Print (const IntS& FileDescriptor, const StringS& Format, BasicVar Variable1, BasicVar Variable2,
                          BasicVar Variable3, BasicVar Variable4, BasicVar Variable5, BasicVar Variable6, BasicVar Variable7,
                          BasicVar Variable8);
        
        static IntS       Print (const IntS& FileDescriptor, const StringS& Format, BasicVar Variable1, BasicVar Variable2,
                          BasicVar Variable3, BasicVar Variable4, BasicVar Variable5, BasicVar Variable6, BasicVar Variable7,
                          BasicVar Variable8, BasicVar Variable9);
        
        static IntS       Print (const IntS& FileDescriptor, const StringS& Format, BasicVar Variable1, BasicVar Variable2,
                          BasicVar Variable3, BasicVar Variable4, BasicVar Variable5, BasicVar Variable6, BasicVar Variable7,
                          BasicVar Variable8, BasicVar Variable9, BasicVar Variable10);

        static IntS       Print (StringSRef DestString, const StringS& Format, BasicVar Variable1);
        
        static IntS       Print (StringSRef DestString, const StringS& Format, BasicVar Variable1, BasicVar Variable2);
        
        static IntS       Print (StringSRef DestString, const StringS& Format, BasicVar Variable1, BasicVar Variable2,
                          BasicVar Variable3);
        
        static IntS       Print (StringSRef DestString, const StringS& Format, BasicVar Variable1, BasicVar Variable2,
                          BasicVar Variable3, BasicVar Variable4);
        
        static IntS       Print (StringSRef DestString, const StringS& Format, BasicVar Variable1, BasicVar Variable2,
                          BasicVar Variable3, BasicVar Variable4, BasicVar Variable5);
        static IntS       Print (StringSRef DestString, const StringS& Format, BasicVar Variable1, BasicVar Variable2,
                          BasicVar Variable3, BasicVar Variable4, BasicVar Variable5, BasicVar Variable6);
        
        static IntS       Print (StringSRef DestString, const StringS& Format, BasicVar Variable1, BasicVar Variable2,
                          BasicVar Variable3, BasicVar Variable4, BasicVar Variable5, BasicVar Variable6, BasicVar Variable7);
        
        static IntS       Print (StringSRef DestString, const StringS& Format, BasicVar Variable1, BasicVar Variable2,
                          BasicVar Variable3, BasicVar Variable4, BasicVar Variable5, BasicVar Variable6, BasicVar Variable7,
                          BasicVar Variable8);
        
        static IntS       Print (StringSRef DestString, const StringS& Format, BasicVar Variable1, BasicVar Variable2,
                          BasicVar Variable3, BasicVar Variable4, BasicVar Variable5, BasicVar Variable6, BasicVar Variable7,
                          BasicVar Variable8, BasicVar Variable9);
        
        static IntS       Print (StringSRef DestString, const StringS& Format, BasicVar Variable1, BasicVar Variable2,
                          BasicVar Variable3, BasicVar Variable4, BasicVar Variable5, BasicVar Variable6, BasicVar Variable7,
                          BasicVar Variable8, BasicVar Variable9, BasicVar Variable10);
        

 

        static IntS       Scan (const IntS& FileDescriptor, const StringS& Format, BasicVar &Variable1);
		
        static IntS       Scan (const IntS& FileDescriptor, const StringS& Format, BasicVar &Variable1, BasicVar &Variable2);
        
        static IntS       Scan (const IntS& FileDescriptor, const StringS& Format, BasicVar &Variable1, BasicVar &Variable2,
                          BasicVar &Variable3);
        
        static IntS       Scan (const IntS& FileDescriptor, const StringS& Format, BasicVar &Variable1, BasicVar &Variable2,
                          BasicVar &Variable3, BasicVar &Variable4);
        
        static IntS       Scan (const IntS& FileDescriptor, const StringS& Format, BasicVar &Variable1, BasicVar &Variable2,
                          BasicVar &Variable3, BasicVar &Variable4, BasicVar &Variable5);
        
        static IntS       Scan (const IntS& FileDescriptor, const StringS& Format, BasicVar &Variable1, BasicVar &Variable2,
                          BasicVar &Variable3, BasicVar &Variable4, BasicVar &Variable5, BasicVar &Variable6);
        
        static IntS       Scan (const IntS& FileDescriptor, const StringS& Format, BasicVar &Variable1, BasicVar &Variable2,
                          BasicVar &Variable3, BasicVar &Variable4, BasicVar &Variable5, BasicVar &Variable6, BasicVar &Variable7);
        
        static IntS       Scan (const IntS& FileDescriptor, const StringS& Format, BasicVar &Variable1, BasicVar &Variable2,
                          BasicVar &Variable3, BasicVar &Variable4, BasicVar &Variable5, BasicVar &Variable6, BasicVar &Variable7,
                          BasicVar &Variable8);
        
        static IntS       Scan (const IntS& FileDescriptor, const StringS& Format, BasicVar &Variable1, BasicVar &Variable2,
                          BasicVar &Variable3, BasicVar &Variable4, BasicVar &Variable5, BasicVar &Variable6, BasicVar &Variable7,
                          BasicVar &Variable8, BasicVar &Variable9);
        
        static IntS       Scan (const IntS& FileDescriptor, const StringS& Format, BasicVar &Variable1, BasicVar &Variable2,
                          BasicVar &Variable3, BasicVar &Variable4, BasicVar &Variable5, BasicVar &Variable6, BasicVar &Variable7,
                          BasicVar &Variable8, BasicVar &Variable9, BasicVar &Variable10);

        static IntS       Scan (const StringS& InputString, const StringS& Format, BasicVar &Variable1);
        
        static IntS       Scan (const StringS& InputString, const StringS& Format, BasicVar &Variable1, BasicVar &Variable2);
        
        static IntS       Scan (const StringS& InputString, const StringS& Format, BasicVar &Variable1, BasicVar &Variable2,
                          BasicVar &Variable3);
        
        static IntS       Scan (const StringS& InputString, const StringS& Format, BasicVar &Variable1, BasicVar &Variable2,
                          BasicVar &Variable3, BasicVar &Variable4);
        
        static IntS       Scan (const StringS& InputString, const StringS& Format, BasicVar &Variable1, BasicVar &Variable2,
                          BasicVar &Variable3, BasicVar &Variable4, BasicVar &Variable5);
        
        static IntS       Scan (const StringS& InputString, const StringS& Format, BasicVar &Variable1, BasicVar &Variable2,
                          BasicVar &Variable3, BasicVar &Variable4, BasicVar &Variable5, BasicVar &Variable6);
        
        static IntS       Scan (const StringS& InputString, const StringS& Format, BasicVar &Variable1, BasicVar &Variable2,
                          BasicVar &Variable3, BasicVar &Variable4, BasicVar &Variable5, BasicVar &Variable6, BasicVar &Variable7);
        
        static IntS       Scan (const StringS& InputString, const StringS& Format, BasicVar &Variable1, BasicVar &Variable2,
                          BasicVar &Variable3, BasicVar &Variable4, BasicVar &Variable5, BasicVar &Variable6, BasicVar &Variable7,
                          BasicVar &Variable8);
        
        static IntS       Scan (const StringS& InputString, const StringS& Format, BasicVar &Variable1, BasicVar &Variable2,
                          BasicVar &Variable3, BasicVar &Variable4, BasicVar &Variable5, BasicVar &Variable6, BasicVar &Variable7,
                          BasicVar &Variable8, BasicVar &Variable9);
        
        static IntS       Scan (const StringS& InputString, const StringS& Format, BasicVar &Variable1, BasicVar &Variable2,
                          BasicVar &Variable3, BasicVar &Variable4, BasicVar &Variable5, BasicVar &Variable6, BasicVar &Variable7,
                          BasicVar &Variable8, BasicVar &Variable9, BasicVar &Variable10);

        
        static IntS ReadLine (const IntS& FileDescriptor, StringSRef Value);



        
        static IntS       Write (const IntS& FileDescriptor, const IntS& Value);
		
        static IntS       Write (const IntS& FileDescriptor, const IntS1D& Value);
        
        static IntS       Write (const IntS& FileDescriptor, const IntS2D& Value);
        
        static IntS       Write (const IntS& FileDescriptor, const IntS3D& Value);
        
        static IntS       Write (const IntS& FileDescriptor, const IntM& Value);
        
        static IntS       Write (const IntS& FileDescriptor, const IntM1D& Value);
        
        static IntS       Write (const IntS& FileDescriptor, const IntM2D& Value);
        
        static IntS       Write (const IntS& FileDescriptor, const IntM3D& Value);
        
        static IntS       Write (const IntS& FileDescriptor, const IntSL& Value);
        
        static IntS       Write (const IntS& FileDescriptor, const IntML& Value);
        
        static IntS       Write (const IntS& FileDescriptor, const UnsignedS& Value);
        
        static IntS       Write (const IntS& FileDescriptor, const UnsignedS1D& Value);
        
        static IntS       Write (const IntS& FileDescriptor, const UnsignedS2D& Value);
        
        static IntS       Write (const IntS& FileDescriptor, const UnsignedS3D& Value);
        
        static IntS       Write (const IntS& FileDescriptor, const UnsignedM& Value);
        
        static IntS       Write (const IntS& FileDescriptor, const UnsignedM1D& Value);
        
        static IntS       Write (const IntS& FileDescriptor, const UnsignedM2D& Value);
        
        static IntS       Write (const IntS& FileDescriptor, const UnsignedM3D& Value);
        
        static IntS       Write (const IntS& FileDescriptor, const UnsignedSL& Value);
        
        static IntS       Write (const IntS& FileDescriptor, const UnsignedML& Value);
        
        static IntS       Write (const IntS& FileDescriptor, const FloatS& Value);
        
        static IntS       Write (const IntS& FileDescriptor, const FloatS1D& Value);
        
        static IntS       Write (const IntS& FileDescriptor, const FloatS2D& Value);
        
        static IntS       Write (const IntS& FileDescriptor, const FloatS3D& Value);
        
        static IntS       Write (const IntS& FileDescriptor, const FloatM& Value);
        
        static IntS       Write (const IntS& FileDescriptor, const FloatM1D& Value);
        
        static IntS       Write (const IntS& FileDescriptor, const FloatM2D& Value);
        
        static IntS       Write (const IntS& FileDescriptor, const FloatM3D& Value);
        
        static IntS       Write (const IntS& FileDescriptor, const FloatSL& Value);
        
        static IntS       Write (const IntS& FileDescriptor, const FloatML& Value);
        
        static IntS       Write (const IntS& FileDescriptor, const StringS& Value);
        
        static IntS       Write (const IntS& FileDescriptor, const StringS1D& Value);
        
        static IntS       Write (const IntS& FileDescriptor, const StringS2D& Value);
        
        static IntS       Write (const IntS& FileDescriptor, const StringS3D& Value);
        
        static IntS       Write (const IntS& FileDescriptor, const StringM& Value);
        
        static IntS       Write (const IntS& FileDescriptor, const StringM1D& Value);
        
        static IntS       Write (const IntS& FileDescriptor, const StringM2D& Value);
        
        static IntS       Write (const IntS& FileDescriptor, const StringM3D& Value);
        
        static IntS       Write (const IntS& FileDescriptor, const StringSL& Value);
        
        static IntS       Write (const IntS& FileDescriptor, const StringML& Value);
        
        static IntS       Write (const IntS& FileDescriptor, const BoolS& Value);
        
        static IntS       Write (const IntS& FileDescriptor, const BoolS1D& Value);
        
        static IntS       Write (const IntS& FileDescriptor, const BoolS2D& Value);
        
        static IntS       Write (const IntS& FileDescriptor, const BoolS3D& Value);
        
        static IntS       Write (const IntS& FileDescriptor, const BoolM& Value);
        
        static IntS       Write (const IntS& FileDescriptor, const BoolM1D& Value);
        
        static IntS       Write (const IntS& FileDescriptor, const BoolM2D& Value);
        
        static IntS       Write (const IntS& FileDescriptor, const BoolM3D& Value);
                    


        
        static IntS       Read (const IntS& FileDescriptor, IntSRef Value,ConvertFromS Type = NO_CONVERT);
		
        static IntS       Read (const IntS& FileDescriptor, IntS1DRef Value,ConvertFromS Type = NO_CONVERT);
        
        static IntS       Read (const IntS& FileDescriptor, IntS2DRef Value,ConvertFromS Type = NO_CONVERT);
        
        static IntS       Read (const IntS& FileDescriptor, IntS3DRef Value,ConvertFromS Type = NO_CONVERT);
        
        static IntS       Read (const IntS& FileDescriptor, IntMRef Value,ConvertFromS Type = NO_CONVERT);
        
        static IntS       Read (const IntS& FileDescriptor, IntM1DRef Value,ConvertFromS Type = NO_CONVERT);
        
        static IntS       Read (const IntS& FileDescriptor, IntM2DRef Value,ConvertFromS Type = NO_CONVERT);
        
        static IntS       Read (const IntS& FileDescriptor, IntM3DRef Value,ConvertFromS Type = NO_CONVERT);
        
        static IntS       Read (const IntS& FileDescriptor, IntSLRef Value);
        
        static IntS       Read (const IntS& FileDescriptor, IntMLRef Value);
        
        static IntS       Read (const IntS& FileDescriptor, UnsignedSRef Value, ConvertFromS Type = NO_CONVERT);
        
        static IntS       Read (const IntS& FileDescriptor, UnsignedS1DRef Value, ConvertFromS Type = NO_CONVERT);
        
        static IntS       Read (const IntS& FileDescriptor, UnsignedS2DRef Value, ConvertFromS Type = NO_CONVERT);
        
        static IntS       Read (const IntS& FileDescriptor, UnsignedS3DRef Value, ConvertFromS Type = NO_CONVERT);
        
        static IntS       Read (const IntS& FileDescriptor, UnsignedMRef Value, ConvertFromS Type = NO_CONVERT);
        
        static IntS       Read (const IntS& FileDescriptor, UnsignedM1DRef Value, ConvertFromS Type = NO_CONVERT);
        
        static IntS       Read (const IntS& FileDescriptor, UnsignedM2DRef Value, ConvertFromS Type = NO_CONVERT);
        
        static IntS       Read (const IntS& FileDescriptor, UnsignedM3DRef Value, ConvertFromS Type = NO_CONVERT);
        
        static IntS       Read (const IntS& FileDescriptor, UnsignedSLRef Value);
        
        static IntS       Read (const IntS& FileDescriptor, UnsignedMLRef Value);
        
        static IntS       Read (const IntS& FileDescriptor, FloatSRef Value,ConvertFromS Type = NO_CONVERT);
        
        static IntS       Read (const IntS& FileDescriptor, FloatS1DRef Value, ConvertFromS Type = NO_CONVERT);
        
        static IntS       Read (const IntS& FileDescriptor, FloatS2DRef Value,ConvertFromS Type = NO_CONVERT);
        
        static IntS       Read (const IntS& FileDescriptor, FloatS3DRef Value,ConvertFromS Type = NO_CONVERT);
        
        static IntS       Read (const IntS& FileDescriptor, FloatMRef Value,ConvertFromS Type = NO_CONVERT);
        
        static IntS       Read (const IntS& FileDescriptor, FloatM1DRef Value,ConvertFromS Type = NO_CONVERT);
        
        static IntS       Read (const IntS& FileDescriptor, FloatM2DRef Value,ConvertFromS Type = NO_CONVERT);
        
        static IntS       Read (const IntS& FileDescriptor, FloatM3DRef Value,ConvertFromS Type = NO_CONVERT);
        
        static IntS       Read (const IntS& FileDescriptor, FloatSLRef Value);
        
        static IntS       Read (const IntS& FileDescriptor, FloatMLRef Value);
        
        static IntS       Read (const IntS& FileDescriptor, StringSRef Value);
        
        static IntS       Read (const IntS& FileDescriptor, StringS1DRef Value);
        
        static IntS       Read (const IntS& FileDescriptor, StringS2DRef Value);
        
        static IntS       Read (const IntS& FileDescriptor, StringS3DRef Value);
        
        static IntS       Read (const IntS& FileDescriptor, StringMRef Value);
        
        static IntS       Read (const IntS& FileDescriptor, StringM1DRef Value);
        
        static IntS       Read (const IntS& FileDescriptor, StringM2DRef Value);
        
        static IntS       Read (const IntS& FileDescriptor, StringM3DRef Value);
        
        static IntS       Read (const IntS& FileDescriptor, StringSLRef Value);
        
        static IntS       Read (const IntS& FileDescriptor, StringMLRef Value);
        
        static IntS       Read (const IntS& FileDescriptor, BoolSRef Value);
        
        static IntS       Read (const IntS& FileDescriptor, BoolS1DRef Value);
        
        static IntS       Read (const IntS& FileDescriptor, BoolS2DRef Value);
        
        static IntS       Read (const IntS& FileDescriptor, BoolS3DRef Value);
        
        static IntS       Read (const IntS& FileDescriptor, BoolMRef Value);
        
        static IntS       Read (const IntS& FileDescriptor, BoolM1DRef Value);
        
        static IntS       Read (const IntS& FileDescriptor, BoolM2DRef Value);
        
        static IntS       Read (const IntS& FileDescriptor, BoolM3DRef Value);

 
        
        static IntS       Flush (const IntS& FileDescriptor);


        
        static IntS       Inquire (const IntS& FileDescriptor);


        
        static IntS       SetPosition (const IntS& FileDescriptor, IntS Position);


		
        static IntS       GetPosition (const IntS& FileDescriptor);

        
        static IntS       Truncate (const IntS& FileDescriptor, UnsignedSRef Length);


        
        static IntS       Delete (const StringS& FileName);


        
        static BoolS      Exist (const StringS& FileName);




        static IntS       GetErrorNumber();


        
        static StringS    GetErrorText (const IntS& ErrorNumber);
		

        
        static void       ClearError();


        
        static void      SetWavePath (const StringS& Path);


        static void	ReadWave(const StringS& Name, const WaveTypeS& Type, FloatS1DRef Data, FloatSRef SampleInterval);
        static void	ReadWave(const StringS& Name, const WaveTypeS& Type, FloatM1DRef Data, FloatMRef SampleInterval);
        static void	ReadWave(const StringS& Name, const WaveTypeS& Type, UnsignedS1DRef Data, FloatSRef SampleInterval);
        static void	ReadWave(const StringS& Name, const WaveTypeS& Type, UnsignedM1DRef Data, FloatMRef SampleInterval);

      	static void	ReadWave(const StringS& Name, const WaveTypeS& Type, FloatS1DRef Data, FloatSRef SampleInterval, UnsignedSRef Points);
        static void	ReadWave(const StringS& Name, const WaveTypeS& Type, FloatM1DRef Data, FloatMRef SampleInterval, UnsignedMRef Points);
        static void	ReadWave(const StringS& Name, const WaveTypeS& Type, UnsignedS1DRef Data, FloatSRef SampleInterval, UnsignedSRef Points);
        static void	ReadWave(const StringS& Name, const WaveTypeS& Type, UnsignedM1DRef Data, FloatMRef SampleInterval, UnsignedMRef Points);

        


   	static void	WriteWave(const StringS& Name, const WaveTypeS& Type, const FloatS1D& Data, const FloatS& SampleInterval);
        static void	WriteWave(const StringS& Name, const WaveTypeS& Type, const FloatM1D& Data, const FloatM& SampleInterval);
        static void	WriteWave(const StringS& Name, const WaveTypeS& Type, const UnsignedS1D& Data, const FloatS& SampleInterval);
        static void	WriteWave(const StringS& Name, const WaveTypeS& Type, const UnsignedM1D& Data, const FloatM& SampleInterval);

      	static void	WriteWave(const StringS& Name, const WaveTypeS& Type, const FloatS1D& Data, const FloatS& SampleInterval, const UnsignedS& Points);
        static void	WriteWave(const StringS& Name, const WaveTypeS& Type, const FloatM1D& Data, const FloatM& SampleInterval, const UnsignedM& Points);
        static void	WriteWave(const StringS& Name, const WaveTypeS& Type, const UnsignedS1D& Data, const FloatS& SampleInterval, const UnsignedS& Points);
        static void	WriteWave(const StringS& Name, const WaveTypeS& Type, const UnsignedM1D& Data, const FloatM& SampleInterval, const UnsignedM& Points);


        };
    
        extern UTL_IO IO;       /* Instantiated class for "IO.*" built-in I/O functions */
}        

