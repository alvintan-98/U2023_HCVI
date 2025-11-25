#pragma once

class MP_CRCCalc
{
  public:
      static void initCRC(unsigned int& crc) { crc = 0xFFFFFFFF; }

      static void CalcCRC32IEEE(unsigned int& crc, unsigned char* buf, unsigned int bufSize);
      
      static void calcCRC32_posix(unsigned int& crc, unsigned char* buf, unsigned int bufSize);


      static void CalcCRC8(unsigned int& crc, unsigned char* buf, unsigned int bufSize);

};


