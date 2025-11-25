// Prime13 Memory Diagnostic Data
// This file was produced by the program lzp in the ltxzip directory

// Copyright (C) LTX Corporation 2002


#include "diagDecrement.hxx"


DiagDecrement diagDecrement;


static unsigned litData[] = {0xfafbfeff, 0xf8f9fcfd, 0xf2f3f6f7, 0xf0f1f4f5,
                             0xeaebeeef, 0xe8e9eced, 0xe2e3e6e7, 0xe0e1e4e5,
                             0xdadbdedf, 0xd8d9dcdd, 0xd2d3d6d7, 0xd0d1d4d5,
                             0xcacbcecf, 0xc8c9cccd, 0xc2c3c6c7, 0xc0c1c4c5
                             };


bool DiagDecrement::loadLiteralTable(unsigned pin)
                       {return DiagDecompress::loadLit(pin, no_elements(litData), litData);}


class DiagDecrementData_0 : public DiagDecompress {

static unsigned decompressLng;                 // Decompress block length in words
static unsigned data[187];                     // Compressed data

public:

  DiagDecrementData_0() {}
 ~DiagDecrementData_0() {}

  virtual void load(unsigned pin) {DiagDecompress::ld(pin, 187, data, 16384);}
  };


unsigned DiagDecrementData_0::data[187] = {0x02004000, 0x08100280, 0x90002380, 0x80095002,
                                           0x02a00027, 0x2b800a90, 0xd002b000, 0x002f800b,
                                           0x08100280, 0x90002380, 0x80095002, 0x02a00027,
                                           0x2b800a90, 0xd002b000, 0x002f800b, 0x08100280,
                                           0x90002380, 0x80095002, 0x02a00027, 0x2b800a90,
                                           0xd002b000, 0x002f800b, 0x08100280, 0x90002380,
                                           0x80095002, 0x02a00027, 0x2b800a90, 0xd002b000,
                                           0x002f800b, 0x09fc0700, 0x7f48f01f, 0x09ffb1c1,
                                           0x1f2dfc07, 0xc37fd8f0, 0x0712fff1, 0xf11f51fc,
                                           0x31c67f68, 0xfc071bff, 0xf8f11f75, 0xff71c87f,
                                           0x99fc0724, 0x7f88f21f, 0x2dffb1ca, 0x1fbdfc07,
                                           0xcc7f18f3, 0x0736fff1, 0xf31fe1fc, 0x31cf7fa8,
                                           0xfd073fff, 0x38f41f05, 0xff71d17f, 0x29fd0748,
                                           0x7fc8f41f, 0x51ffb1d3, 0x1f4dfd07, 0xd57f58f5,
                                           0x075afff1, 0xf51f71fd, 0x31d87fe8, 0xfd0763ff,
                                           0x78f61f95, 0xff71da7f, 0xb9fd076c, 0x7f08f71f,
                                           0x75ffb1dc, 0x1fddfd07, 0xde7f98f7, 0x077efff1,
                                           0xf01f01fc, 0x31c17f28, 0xfc0707ff, 0xb8f01f25,
                                           0xff71c37f, 0x49fc0710, 0x7f48f11f, 0x19ffb1c5,
                                           0x1f6dfc07, 0xc77fd8f1, 0x0722fff1, 0xf21f91fc,
                                           0x31ca7f68, 0xfc072bff, 0xf8f21fb5, 0xff71cc7f,
                                           0xd9fc0734, 0x7f88f31f, 0x3dffb1ce, 0x1ffdfc07,
                                           0xd07f18f4, 0x0746fff1, 0xf41f21fd, 0x31d37fa8,
                                           0xfd074fff, 0x38f51f45, 0xff71d57f, 0x69fd0758,
                                           0x7fc8f51f, 0x61ffb1d7, 0x1f8dfd07, 0xd97f58f6,
                                           0x076afff1, 0xf61fb1fd, 0x31dc7fe8, 0xfd0773ff,
                                           0x78f71fd5, 0xff71de7f, 0xf9fd077c, 0x7f08f01f,
                                           0x05ffb1c0, 0x1f1dfc07, 0xc27f98f0, 0x070efff1,
                                           0xf11f41fc, 0x31c57f28, 0xfc0717ff, 0xb8f11f65,
                                           0xff71c77f, 0x89fc0720, 0x7f48f21f, 0x29ffb1c9,
                                           0x1fadfc07, 0xcb7fd8f2, 0x0732fff1, 0xf31fd1fc,
                                           0x31ce7f68, 0xfc073bff, 0xf8f31ff5, 0xff71d07f,
                                           0x19fd0744, 0x7f88f41f, 0x4dffb1d2, 0x1f3dfd07,
                                           0xd47f18f5, 0x0756fff1, 0xf51f61fd, 0x31d77fa8,
                                           0xfd075fff, 0x38f61f85, 0xff71d97f, 0xa9fd0768,
                                           0x7fc8f61f, 0x71ffb1db, 0x1fcdfd07, 0xdd7f58f7,
                                           0x077afff1, 0xf71ff1fd, 0x31c07fe8, 0xfc0703ff,
                                           0x78f01f15, 0xff71c27f, 0x39fc070c, 0x7f08f11f,
                                           0x15ffb1c4, 0x1f5dfc07, 0xc67f98f1, 0x071efff1,
                                           0xf21f81fc, 0x31c97f28, 0xfc0727ff, 0xb8f21fa5,
                                           0xff71cb7f, 0xc9fc0730, 0x7f48f31f, 0x39ffb1cd,
                                           0x1fedfc07, 0xcf7fd8f3, 0x0742fff1, 0xf41f11fd,
                                           0x31d27f68, 0xfd074bff, 0xf8f41f35, 0xff71d47f,
                                           0x59fd0754, 0x7f88f51f, 0x5dffb1d6, 0x1f7dfd07,
                                           0xd87f18f6, 0x0766fff1, 0xf61fa1fd, 0x31db7fa8,
                                           0xfd076fff, 0x38f71fc5, 0xff71dd7f, 0xe9fd0778,
                                           0x79c8f71f, 0x8b485fc0, 0x000000b6
                                           };


static DiagDecompress* dataArray[1] = {
           new DiagDecrementData_0
           };


DiagDecompress* DiagDecrement::startLoop() {i = 0; return dataArray[0];}


DiagDecompress* DiagDecrement::nextNode()
                             {return ++i < end ? dataArray[i % no_elements(dataArray)] : 0;}
