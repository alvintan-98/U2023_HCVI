#pragma once

class GX_CRCCalc
{
  public:
      static void initCRC(unsigned int& crc) { crc = 0xFFFFFFFF; }

      //static void CalcCRC32IEEE(unsigned int& crc, unsigned char* buf, unsigned int bufSize);

      //static void FinalizeCRC32(unsigned int& crc);

      //static void CalcCRC8(unsigned int& crc, unsigned char* buf, unsigned int bufSize);

      //static void FinalizeCRC8(unsigned int& crc);
      static void calcCRC32_posix(unsigned int& crc, unsigned char* buf, unsigned int bufSize);
};

