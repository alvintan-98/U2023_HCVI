#include "at1xSi5338.h"

#include <stdarg.h>

#include <instrument_generic/generic/Instrument.h>
#include <instrument_generic/generic/InstrumentBusSM.h>
#include "XDB/Phoenix/derived/registers/PHX_AT1x.h"

using namespace LTXC::PHX_AT1x::SEG1::CHEZ;
using namespace LTXC;
using namespace Core;
using namespace Core;

////////////////////////////////////////////////////////////////////////////////
std::map<int, unsigned char> Si5338::masks =
        {
                // page 0
                { 0, ~0x00 },
                { 1, ~0x00 },
                { 2, ~0x00 },
                { 3, ~0x00 },
                { 4, ~0x00 },
                { 5, ~0x00 },
                { 6, ~0x1D },
                { 7, ~0x00 },
                { 8, ~0x00 },
                { 9, ~0x00 },
                { 10, ~0x00 },
                { 11, ~0x00 },
                { 12, ~0x00 },
                { 13, ~0x00 },
                { 14, ~0x00 },
                { 15, ~0x00 },
                { 16, ~0x00 },
                { 17, ~0x00 },
                { 18, ~0x00 },
                { 19, ~0x00 },
                { 20, ~0x00 },
                { 21, ~0x00 },
                { 22, ~0x00 },
                { 23, ~0x00 },
                { 24, ~0x00 },
                { 25, ~0x00 },
                { 26, ~0x00 },
                { 27, ~0x80 },
                { 28, ~0xFF },
                { 29, ~0xFF },
                { 30, ~0xFF },
                { 31, ~0xFF },
                { 32, ~0xFF },
                { 33, ~0xFF },
                { 34, ~0xFF },
                { 35, ~0xFF },
                { 36, ~0x1F },
                { 37, ~0x1F },
                { 38, ~0x1F },
                { 39, ~0x1F },
                { 40, ~0xFF },
                { 41, ~0x7F },
                { 42, ~0x3F },
                { 43, ~0x00 },
                { 44, ~0x00 },
                { 45, ~0xFF },
                { 46, ~0xFF },
                { 47, ~0x3F },
                { 48, ~0xFF },
                { 49, ~0xFF },
                { 50, ~0xFF },
                { 51, ~0xFF },
                { 52, ~0xFF },
                { 53, ~0xFF },
                { 54, ~0xFF },
                { 55, ~0xFF },
                { 56, ~0xFF },
                { 57, ~0xFF },
                { 58, ~0xFF },
                { 59, ~0xFF },
                { 60, ~0xFF },
                { 61, ~0xFF },
                { 62, ~0x3F },
                { 63, ~0xFF },
                { 64, ~0xFF },
                { 65, ~0xFF },
                { 66, ~0xFF },
                { 67, ~0xFF },
                { 68, ~0xFF },
                { 69, ~0xFF },
                { 70, ~0xFF },
                { 71, ~0xFF },
                { 72, ~0xFF },
                { 73, ~0x3F },
                { 74, ~0xFF },
                { 75, ~0xFF },
                { 76, ~0xFF },
                { 77, ~0xFF },
                { 78, ~0xFF },
                { 79, ~0xFF },
                { 80, ~0xFF },
                { 81, ~0xFF },
                { 82, ~0xFF },
                { 83, ~0xFF },
                { 84, ~0x3F },
                { 85, ~0xFF },
                { 86, ~0xFF },
                { 87, ~0xFF },
                { 88, ~0xFF },
                { 89, ~0xFF },
                { 90, ~0xFF },
                { 91, ~0xFF },
                { 92, ~0xFF },
                { 93, ~0xFF },
                { 94, ~0xFF },
                { 95, ~0x3F },
                { 96, ~0x00 },
                { 97, ~0xFF },
                { 98, ~0xFF },
                { 99, ~0xFF },
                { 100, ~0xFF },
                { 101, ~0xFF },
                { 102, ~0xFF },
                { 103, ~0xFF },
                { 104, ~0xFF },
                { 105, ~0xFF },
                { 106, ~0xBF },
                { 107, ~0xFF },
                { 108, ~0xFF },
                { 109, ~0xFF },
                { 110, ~0xFF },
                { 111, ~0xFF },
                { 112, ~0xFF },
                { 113, ~0xFF },
                { 114, ~0xFF },
                { 115, ~0xFF },
                { 116, ~0xFF },
                { 117, ~0xFF },
                { 118, ~0xFF },
                { 119, ~0xFF },
                { 120, ~0xFF },
                { 121, ~0xFF },
                { 122, ~0xFF },
                { 123, ~0xFF },
                { 124, ~0xFF },
                { 125, ~0xFF },
                { 126, ~0xFF },
                { 127, ~0xFF },
                { 128, ~0xFF },
                { 129, ~0x0F },
                { 130, ~0x0F },
                { 131, ~0xFF },
                { 132, ~0xFF },
                { 133, ~0xFF },
                { 134, ~0xFF },
                { 135, ~0xFF },
                { 136, ~0xFF },
                { 137, ~0xFF },
                { 138, ~0xFF },
                { 139, ~0xFF },
                { 140, ~0xFF },
                { 141, ~0xFF },
                { 142, ~0xFF },
                { 143, ~0xFF },
                { 144, ~0xFF },
                { 145, ~0x00 },
                { 146, ~0x00 },
                { 147, ~0x00 },
                { 148, ~0x00 },
                { 149, ~0x00 },
                { 150, ~0x00 },
                { 151, ~0x00 },
                { 152, ~0xFF },
                { 153, ~0xFF },
                { 154, ~0xFF },
                { 155, ~0xFF },
                { 156, ~0xFF },
                { 157, ~0xFF },
                { 158, ~0x0F },
                { 159, ~0x0F },
                { 160, ~0xFF },
                { 161, ~0xFF },
                { 162, ~0xFF },
                { 163, ~0xFF },
                { 164, ~0xFF },
                { 165, ~0xFF },
                { 166, ~0xFF },
                { 167, ~0xFF },
                { 168, ~0xFF },
                { 169, ~0xFF },
                { 170, ~0xFF },
                { 171, ~0xFF },
                { 172, ~0xFF },
                { 173, ~0xFF },
                { 174, ~0xFF },
                { 175, ~0xFF },
                { 176, ~0xFF },
                { 177, ~0xFF },
                { 178, ~0xFF },
                { 179, ~0xFF },
                { 180, ~0xFF },
                { 181, ~0x0F },
                { 182, ~0xFF },
                { 183, ~0xFF },
                { 184, ~0xFF },
                { 185, ~0xFF },
                { 186, ~0xFF },
                { 187, ~0xFF },
                { 188, ~0xFF },
                { 189, ~0xFF },
                { 190, ~0xFF },
                { 191, ~0xFF },
                { 192, ~0xFF },
                { 193, ~0xFF },
                { 194, ~0xFF },
                { 195, ~0xFF },
                { 196, ~0xFF },
                { 197, ~0xFF },
                { 198, ~0xFF },
                { 199, ~0xFF },
                { 200, ~0xFF },
                { 201, ~0xFF },
                { 202, ~0xFF },
                { 203, ~0x0F },
                { 204, ~0xFF },
                { 205, ~0xFF },
                { 206, ~0xFF },
                { 207, ~0xFF },
                { 208, ~0xFF },
                { 209, ~0xFF },
                { 210, ~0xFF },
                { 211, ~0xFF },
                { 212, ~0xFF },
                { 213, ~0xFF },
                { 214, ~0xFF },
                { 215, ~0xFF },
                { 216, ~0xFF },
                { 217, ~0xFF },
                { 218, ~0x00 },
                { 219, ~0x00 },
                { 220, ~0x00 },
                { 221, ~0x00 },
                { 222, ~0x00 },
                { 223, ~0x00 },
                { 224, ~0x00 },
                { 225, ~0x00 },
                { 226, ~0x00 },
                { 227, ~0x00 },
                { 228, ~0x00 },
                { 229, ~0x00 },
                { 231, ~0x00 },
                { 232, ~0x00 },
                { 233, ~0x00 },
                { 234, ~0x00 },
                { 235, ~0x00 },
                { 236, ~0x00 },
                { 237, ~0x00 },
                { 238, ~0x00 },
                { 239, ~0x00 },
                { 240, ~0x00 },
                { 242, ~0x02 },
                { 243, ~0x00 },
                { 244, ~0x00 },
                { 245, ~0x00 },
                { 247, ~0x00 },
                { 248, ~0x00 },
                { 249, ~0x00 },
                { 250, ~0x00 },
                { 251, ~0x00 },
                { 252, ~0x00 },
                { 253, ~0x00 },
                { 254, ~0x00 },
                // page 1
                { 256 + 0, ~0x00 },
                { 256 + 1, ~0x00 },
                { 256 + 2, ~0x00 },
                { 256 + 3, ~0x00 },
                { 256 + 4, ~0x00 },
                { 256 + 5, ~0x00 },
                { 256 + 6, ~0x00 },
                { 256 + 7, ~0x00 },
                { 256 + 8, ~0x00 },
                { 256 + 9, ~0x00 },
                { 256 + 10, ~0x00 },
                { 256 + 11, ~0x00 },
                { 256 + 12, ~0x00 },
                { 256 + 13, ~0x00 },
                { 256 + 14, ~0x00 },
                { 256 + 15, ~0x00 },
                { 256 + 16, ~0x00 },
                { 256 + 17, ~0x00 },
                { 256 + 18, ~0x00 },
                { 256 + 19, ~0x00 },
                { 256 + 20, ~0x00 },
                { 256 + 21, ~0x00 },
                { 256 + 22, ~0x00 },
                { 256 + 23, ~0x00 },
                { 256 + 24, ~0x00 },
                { 256 + 25, ~0x00 },
                { 256 + 26, ~0x00 },
                { 256 + 27, ~0x00 },
                { 256 + 28, ~0x00 },
                { 256 + 29, ~0x00 },
                { 256 + 30, ~0x00 },
                { 256 + 31, ~0xFF },
                { 256 + 32, ~0xFF },
                { 256 + 33, ~0xFF },
                { 256 + 34, ~0xFF },
                { 256 + 35, ~0xFF },
                { 256 + 36, ~0xFF },
                { 256 + 37, ~0xFF },
                { 256 + 38, ~0xFF },
                { 256 + 39, ~0xFF },
                { 256 + 40, ~0xFF },
                { 256 + 41, ~0xFF },
                { 256 + 42, ~0xFF },
                { 256 + 43, ~0x0F },
                { 256 + 44, ~0x00 },
                { 256 + 45, ~0x00 },
                { 256 + 46, ~0x00 },
                { 256 + 47, ~0xFF },
                { 256 + 48, ~0xFF },
                { 256 + 49, ~0xFF },
                { 256 + 50, ~0xFF },
                { 256 + 51, ~0xFF },
                { 256 + 52, ~0xFF },
                { 256 + 53, ~0xFF },
                { 256 + 54, ~0xFF },
                { 256 + 55, ~0xFF },
                { 256 + 56, ~0xFF },
                { 256 + 57, ~0xFF },
                { 256 + 58, ~0xFF },
                { 256 + 59, ~0x0F },
                { 256 + 60, ~0x00 },
                { 256 + 61, ~0x00 },
                { 256 + 62, ~0x00 },
                { 256 + 63, ~0xFF },
                { 256 + 64, ~0xFF },
                { 256 + 65, ~0xFF },
                { 256 + 66, ~0xFF },
                { 256 + 67, ~0xFF },
                { 256 + 68, ~0xFF },
                { 256 + 69, ~0xFF },
                { 256 + 70, ~0xFF },
                { 256 + 71, ~0xFF },
                { 256 + 72, ~0xFF },
                { 256 + 73, ~0xFF },
                { 256 + 74, ~0xFF },
                { 256 + 75, ~0x0F },
                { 256 + 76, ~0x00 },
                { 256 + 77, ~0x00 },
                { 256 + 78, ~0x00 },
                { 256 + 79, ~0xFF },
                { 256 + 80, ~0xFF },
                { 256 + 81, ~0xFF },
                { 256 + 82, ~0xFF },
                { 256 + 83, ~0xFF },
                { 256 + 84, ~0xFF },
                { 256 + 85, ~0xFF },
                { 256 + 86, ~0xFF },
                { 256 + 87, ~0xFF },
                { 256 + 88, ~0xFF },
                { 256 + 89, ~0xFF },
                { 256 + 90, ~0xFF },
                { 256 + 91, ~0x0F },
                { 256 + 92, ~0x00 },
                { 256 + 93, ~0x00 },
                { 256 + 94, ~0x00 }
        };

////////////////////////////////////////////////////////////////////////////////
Si5338::Si5338(LTXC::Core::RegisterBus& regBus) :
        mAddr(0x70 * 2), mPage(-1), mBus(0), mContext(LTXC::Core::HWContext::getCurrentThreadHWContext()), mResult(true), mRegBus(regBus)
{
    LTXC::Core::Resource myResource(regBus.getRsrcId());
    LTXC::Core::Instrument& myInstrument(myResource.getInstrument());
    mBus = &myInstrument.getBus().getI2cBus(std::string("WfmsI2c_") + regBus.getName(false));
    
    if (getenv("AT1x_ADC_SI5338_DBG"))
    {
        mDebug = true;
    }
    
    mLock = new LTXC::Cosmos::Mutex::Lock(mBus->getMutex());
    mBus->init(mContext, LTXC::Core::I2C_Bus::S400k);
}

Si5338::~Si5338()
{
    mBus->disable(mContext);
    delete mLock;
}


////////////////////////////////////////////////////////////////////////////////
int Si5338::i2cSetPage(int page)
{
    int result;
    if (mPage != page)
    {
        unsigned char data[3];
        data[0] = mAddr;
        data[1] = 255;
        data[2] = page;
        
        mResult &= mBus->write(mContext, data, 3, 1, 1);
//        printf("write([%d, %d, %d], 1, 1)\n", data[0], data[1], data[2]);
        mPage = page;
    }
    return mResult;
}

////////////////////////////////////////////////////////////////////////////////
int Si5338::i2cPeek(int addr)
{
//    LTXC::Cosmos::MicroSecDelay(100).wait();
    int result;
    int page = 0;
    if (addr >= 256)
    {
        addr = addr - 256;
        page = 1;
    }
    i2cSetPage(page);
    
    unsigned char data[2];
    data[0] = mAddr;
    data[1] = addr;
    
    mResult &= mBus->write(mContext, data, 2, 1, 1);
//    printf("write([%d, %d], 1, 1)\n", data[0], data[1]);
    data[0] = mAddr | 1;
    mResult &= mBus->write(mContext, data, 1, 1, 0);
//    printf("write([%d], 1, 0)\n", data[0]);
    mResult &= mBus->read(mContext, data, 1, 0, 1) & 0xFF;
//    printf("read(1, 0, 1)\n");
    return data[0];
}

////////////////////////////////////////////////////////////////////////////////
int Si5338::i2cPoke(int addr, int value)
{
//    LTXC::Cosmos::MicroSecDelay(100).wait();

    int page = 0;
    if (addr >= 256)
    {
        addr = addr - 256;
        page = 1;
    }
    i2cSetPage(page);
    
    unsigned char data[3];
    data[0] = mAddr;
    data[1] = addr;
    data[2] = value;
    
    mResult &= mBus->write(mContext, data, 3, 1, 1);
//    printf("write([%d, %d, %d], 1, 1)\n", data[0], data[1], data[2]);
    return mResult;
}

////////////////////////////////////////////////////////////////////////////////
int Si5338::poke(int addr, int data)
{
    unsigned char mask = ~masks[addr];
//    printf("mask = 0x%02x\n", mask);
    data = data & mask;
    if (mask != 0)
    {
        if (mask != 0xFF)
        {
            data = data | (i2cPeek(addr) & ~mask);
        }
        i2cPoke(addr, data);
    }
    return mResult;
}


////////////////////////////////////////////////////////////////////////////////
int Si5338::init()
{
    mResult = true;

    if (LTXC::Core::Resource(mRegBus.getRsrcId()).getInstrument().getInstrInfo().getName().compare("LTXC_PHX_PROTO_AT1x") == 0)
    {
        poke(0, 0x00);
        poke(1, 0x00);
        poke(2, 0x00);
        poke(3, 0x00);
        poke(4, 0x00);
        poke(5, 0x00);
        poke(6, 0x08);
        poke(7, 0x00);
        poke(8, 0x70);
        poke(9, 0x0F);
        poke(10, 0x00);
        poke(11, 0x00);
        poke(12, 0x00);
        poke(13, 0x00);
        poke(14, 0x00);
        poke(15, 0x00);
        poke(16, 0x00);
        poke(17, 0x00);
        poke(18, 0x00);
        poke(19, 0x00);
        poke(20, 0x00);
        poke(21, 0x00);
        poke(22, 0x00);
        poke(23, 0x00);
        poke(24, 0x00);
        poke(25, 0x00);
        poke(26, 0x00);
        poke(27, 0xF0);
        poke(28, 0x03);
        poke(29, 0x42);
        poke(30, 0x42);
        poke(31, 0xC0);
        poke(32, 0xC0);
        poke(33, 0xCC);
        poke(34, 0xC0);
        poke(35, 0xAA);
        poke(36, 0x06);
        poke(37, 0x06);
        poke(38, 0x06);
        poke(39, 0x06);
        poke(40, 0x84);
        poke(41, 0x10);
        poke(42, 0x24);
        poke(43, 0x00);
        poke(44, 0x00);
        poke(45, 0x00);
        poke(46, 0x00);
        poke(47, 0x14);
        poke(48, 0xBA);
        poke(49, 0x00);
        poke(50, 0xC4);
        poke(51, 0x07);
        poke(52, 0x11);
        poke(53, 0x00);
        poke(54, 0x17);
        poke(55, 0x00);
        poke(56, 0x00);
        poke(57, 0x00);
        poke(58, 0x00);
        poke(59, 0x01);
        poke(60, 0x00);
        poke(61, 0x00);
        poke(62, 0x00);
        poke(63, 0x10);
        poke(64, 0x00);
        poke(65, 0x17);
        poke(66, 0x00);
        poke(67, 0x00);
        poke(68, 0x00);
        poke(69, 0x00);
        poke(70, 0x01);
        poke(71, 0x00);
        poke(72, 0x00);
        poke(73, 0x00);
        poke(74, 0x10);
        poke(75, 0x40);
        poke(76, 0x9A);
        poke(77, 0x00);
        poke(78, 0x00);
        poke(79, 0x00);
        poke(80, 0x00);
        poke(81, 0x02);
        poke(82, 0x00);
        poke(83, 0x00);
        poke(84, 0x00);
        poke(85, 0x10);
        poke(86, 0x80);
        poke(87, 0x0A);
        poke(88, 0x00);
        poke(89, 0x00);
        poke(90, 0x00);
        poke(91, 0x00);
        poke(92, 0x01);
        poke(93, 0x00);
        poke(94, 0x00);
        poke(95, 0x00);
        poke(96, 0x10);
        poke(97, 0x00);
        poke(98, 0x30);
        poke(99, 0x00);
        poke(100, 0x00);
        poke(101, 0x00);
        poke(102, 0x00);
        poke(103, 0x01);
        poke(104, 0x00);
        poke(105, 0x00);
        poke(106, 0x80);
        poke(107, 0x00);
        poke(108, 0x00);
        poke(109, 0x40);
        poke(110, 0x41);
        poke(111, 0x00);
        poke(112, 0x00);
        poke(113, 0x00);
        poke(114, 0x40);
        poke(115, 0x00);
        poke(116, 0x80);
        poke(117, 0x20);
        poke(118, 0x40);
        poke(119, 0x00);
        poke(120, 0x00);
        poke(121, 0x00);
        poke(122, 0xC0);
        poke(123, 0x00);
        poke(124, 0x00);
        poke(125, 0x00);
        poke(126, 0x00);
        poke(127, 0x00);
        poke(128, 0x00);
        poke(129, 0x00);
        poke(130, 0x00);
        poke(131, 0x00);
        poke(132, 0x00);
        poke(133, 0x00);
        poke(134, 0x00);
        poke(135, 0x00);
        poke(136, 0x00);
        poke(137, 0x00);
        poke(138, 0x00);
        poke(139, 0x00);
        poke(140, 0x00);
        poke(141, 0x00);
        poke(142, 0x00);
        poke(143, 0x00);
        poke(144, 0x00);
        poke(145, 0x00);
        poke(146, 0xFF);
        poke(147, 0x00);
        poke(148, 0x00);
        poke(149, 0x00);
        poke(150, 0x00);
        poke(151, 0x00);
        poke(152, 0x00);
        poke(153, 0x00);
        poke(154, 0x00);
        poke(155, 0x00);
        poke(156, 0x00);
        poke(157, 0x00);
        poke(158, 0x00);
        poke(159, 0x00);
        poke(160, 0x00);
        poke(161, 0x00);
        poke(162, 0x00);
        poke(163, 0x00);
        poke(164, 0x00);
        poke(165, 0x00);
        poke(166, 0x00);
        poke(167, 0x00);
        poke(168, 0x00);
        poke(169, 0x00);
        poke(170, 0x00);
        poke(171, 0x00);
        poke(172, 0x00);
        poke(173, 0x00);
        poke(174, 0x00);
        poke(175, 0x00);
        poke(176, 0x00);
        poke(177, 0x00);
        poke(178, 0x00);
        poke(179, 0x00);
        poke(180, 0x00);
        poke(181, 0x00);
        poke(182, 0x00);
        poke(183, 0x00);
        poke(184, 0x00);
        poke(185, 0x00);
        poke(186, 0x00);
        poke(187, 0x00);
        poke(188, 0x00);
        poke(189, 0x00);
        poke(190, 0x00);
        poke(191, 0x00);
        poke(192, 0x00);
        poke(193, 0x00);
        poke(194, 0x00);
        poke(195, 0x00);
        poke(196, 0x00);
        poke(197, 0x00);
        poke(198, 0x00);
        poke(199, 0x00);
        poke(200, 0x00);
        poke(201, 0x00);
        poke(202, 0x00);
        poke(203, 0x00);
        poke(204, 0x00);
        poke(205, 0x00);
        poke(206, 0x00);
        poke(207, 0x00);
        poke(208, 0x00);
        poke(209, 0x00);
        poke(210, 0x00);
        poke(211, 0x00);
        poke(212, 0x00);
        poke(213, 0x00);
        poke(214, 0x00);
        poke(215, 0x00);
        poke(216, 0x00);
        poke(217, 0x00);
        poke(218, 0x00);
        poke(219, 0x00);
        poke(220, 0x00);
        poke(221, 0x0D);
        poke(222, 0x00);
        poke(223, 0x00);
        poke(224, 0xF4);
        poke(225, 0xF0);
        poke(226, 0x00);
        poke(227, 0x00);
        poke(228, 0x00);
        poke(229, 0x00);
        poke(230, 0x00);
        poke(231, 0x00);
        poke(232, 0x00);
        poke(233, 0x00);
        poke(234, 0x00);
        poke(235, 0x00);
        poke(236, 0x00);
        poke(237, 0x00);
        poke(238, 0x14);
        poke(239, 0x00);
        poke(240, 0x00);
        poke(242, 0x02);
        poke(243, 0xF0);
        poke(244, 0x00);
        poke(245, 0x00);
        poke(247, 0x00);
        poke(248, 0x00);
        poke(249, 0xA8);
        poke(250, 0x00);
        poke(251, 0x84);
        poke(252, 0x00);
        poke(253, 0x00);
        poke(254, 0x00);
        poke(255, 0x00);
        poke(256, 0x00);
        poke(257, 0x00);
        poke(258, 0x00);
        poke(259, 0x00);
        poke(260, 0x00);
        poke(261, 0x00);
        poke(262, 0x00);
        poke(263, 0x00);
        poke(264, 0x00);
        poke(265, 0x00);
        poke(266, 0x00);
        poke(267, 0x00);
        poke(268, 0x00);
        poke(269, 0x00);
        poke(270, 0x00);
        poke(271, 0x00);
        poke(272, 0x00);
        poke(273, 0x01);
        poke(274, 0x00);
        poke(275, 0x00);
        poke(276, 0x90);
        poke(277, 0x31);
        poke(278, 0x00);
        poke(279, 0x00);
        poke(280, 0x01);
        poke(281, 0x00);
        poke(282, 0x00);
        poke(283, 0x00);
        poke(284, 0x00);
        poke(285, 0x00);
        poke(286, 0x00);
        poke(287, 0x00);
        poke(288, 0x00);
        poke(289, 0x01);
        poke(290, 0x00);
        poke(291, 0x00);
        poke(292, 0xF0);
        poke(293, 0x13);
        poke(294, 0x00);
        poke(295, 0x00);
        poke(296, 0x01);
        poke(297, 0x00);
        poke(298, 0x00);
        poke(299, 0x00);
        poke(300, 0x00);
        poke(301, 0x00);
        poke(302, 0x00);
        poke(303, 0x00);
        poke(304, 0x00);
        poke(305, 0x01);
        poke(306, 0x00);
        poke(307, 0x00);
        poke(308, 0xF0);
        poke(309, 0x13);
        poke(310, 0x00);
        poke(311, 0x00);
        poke(312, 0x01);
        poke(313, 0x00);
        poke(314, 0x00);
        poke(315, 0x00);
        poke(316, 0x00);
        poke(317, 0x00);
        poke(318, 0x00);
        poke(319, 0x00);
        poke(320, 0x00);
        poke(321, 0x01);
        poke(322, 0x00);
        poke(323, 0x00);
        poke(324, 0xF0);
        poke(325, 0x13);
        poke(326, 0x00);
        poke(327, 0x00);
        poke(328, 0x01);
        poke(329, 0x00);
        poke(330, 0x00);
        poke(331, 0x00);
        poke(332, 0x00);
        poke(333, 0x00);
        poke(334, 0x00);
        poke(335, 0x00);
        poke(336, 0x00);
        poke(337, 0x01);
        poke(338, 0x00);
        poke(339, 0x00);
        poke(340, 0xF0);
        poke(341, 0x13);
        poke(342, 0x00);
        poke(343, 0x00);
        poke(344, 0x01);
        poke(345, 0x00);
        poke(346, 0x00);
        poke(347, 0x00);
        poke(348, 0x00);
        poke(349, 0x00);
        poke(350, 0x00);
        poke(246, 0x02);
    }
    else
    {
        poke(0, 0x00);
        poke(1, 0x00);
        poke(2, 0x00);
        poke(3, 0x00);
        poke(4, 0x00);
        poke(5, 0x00);
        poke(6, 0x08);
        poke(7, 0x00);
        poke(8, 0x70);
        poke(9, 0x0F);
        poke(10, 0x00);
        poke(11, 0x00);
        poke(12, 0x00);
        poke(13, 0x00);
        poke(14, 0x00);
        poke(15, 0x00);
        poke(16, 0x00);
        poke(17, 0x00);
        poke(18, 0x00);
        poke(19, 0x00);
        poke(20, 0x00);
        poke(21, 0x00);
        poke(22, 0x00);
        poke(23, 0x00);
        poke(24, 0x00);
        poke(25, 0x00);
        poke(26, 0x00);
        poke(27, 0xF0);
        poke(28, 0x03);
        poke(29, 0x41);
        poke(30, 0x41);
        poke(31, 0xC0);
        poke(32, 0xC0);
        poke(33, 0xCC);
        poke(34, 0xC0);
        poke(35, 0xAA);
        poke(36, 0x06);
        poke(37, 0x06);
        poke(38, 0x06);
        poke(39, 0x06);
        poke(40, 0x84);
        poke(41, 0x10);
        poke(42, 0x24);
        poke(43, 0x00);
        poke(44, 0x00);
        poke(45, 0x00);
        poke(46, 0x00);
        poke(47, 0x14);
        poke(48, 0xBA);
        poke(49, 0x00);
        poke(50, 0xC4);
        poke(51, 0x07);
        poke(52, 0x11);
        poke(53, 0x00);
        poke(54, 0x17);
        poke(55, 0x00);
        poke(56, 0x00);
        poke(57, 0x00);
        poke(58, 0x00);
        poke(59, 0x01);
        poke(60, 0x00);
        poke(61, 0x00);
        poke(62, 0x00);
        poke(63, 0x10);
        poke(64, 0x00);
        poke(65, 0x17);
        poke(66, 0x00);
        poke(67, 0x00);
        poke(68, 0x00);
        poke(69, 0x00);
        poke(70, 0x01);
        poke(71, 0x00);
        poke(72, 0x00);
        poke(73, 0x00);
        poke(74, 0x10);
        poke(75, 0x40);
        poke(76, 0x9A);
        poke(77, 0x00);
        poke(78, 0x00);
        poke(79, 0x00);
        poke(80, 0x00);
        poke(81, 0x02);
        poke(82, 0x00);
        poke(83, 0x00);
        poke(84, 0x00);
        poke(85, 0x10);
        poke(86, 0x00);
        poke(87, 0x17);
        poke(88, 0x00);
        poke(89, 0x00);
        poke(90, 0x00);
        poke(91, 0x00);
        poke(92, 0x01);
        poke(93, 0x00);
        poke(94, 0x00);
        poke(95, 0x00);
        poke(96, 0x10);
        poke(97, 0x00);
        poke(98, 0x30);
        poke(99, 0x00);
        poke(100, 0x00);
        poke(101, 0x00);
        poke(102, 0x00);
        poke(103, 0x01);
        poke(104, 0x00);
        poke(105, 0x00);
        poke(106, 0x80);
        poke(107, 0x00);
        poke(108, 0x00);
        poke(109, 0x40);
        poke(110, 0x41);
        poke(111, 0x00);
        poke(112, 0x00);
        poke(113, 0x00);
        poke(114, 0x40);
        poke(115, 0x00);
        poke(116, 0x80);
        poke(117, 0x20);
        poke(118, 0x40);
        poke(119, 0x00);
        poke(120, 0x00);
        poke(121, 0x00);
        poke(122, 0xC0);
        poke(123, 0x00);
        poke(124, 0x00);
        poke(125, 0x00);
        poke(126, 0x00);
        poke(127, 0x00);
        poke(128, 0x00);
        poke(129, 0x00);
        poke(130, 0x00);
        poke(131, 0x00);
        poke(132, 0x00);
        poke(133, 0x00);
        poke(134, 0x00);
        poke(135, 0x00);
        poke(136, 0x00);
        poke(137, 0x00);
        poke(138, 0x00);
        poke(139, 0x00);
        poke(140, 0x00);
        poke(141, 0x00);
        poke(142, 0x00);
        poke(143, 0x00);
        poke(144, 0x00);
        poke(145, 0x00);
        poke(146, 0xFF);
        poke(147, 0x00);
        poke(148, 0x00);
        poke(149, 0x00);
        poke(150, 0x00);
        poke(151, 0x00);
        poke(152, 0x00);
        poke(153, 0x00);
        poke(154, 0x00);
        poke(155, 0x00);
        poke(156, 0x00);
        poke(157, 0x00);
        poke(158, 0x00);
        poke(159, 0x00);
        poke(160, 0x00);
        poke(161, 0x00);
        poke(162, 0x00);
        poke(163, 0x00);
        poke(164, 0x00);
        poke(165, 0x00);
        poke(166, 0x00);
        poke(167, 0x00);
        poke(168, 0x00);
        poke(169, 0x00);
        poke(170, 0x00);
        poke(171, 0x00);
        poke(172, 0x00);
        poke(173, 0x00);
        poke(174, 0x00);
        poke(175, 0x00);
        poke(176, 0x00);
        poke(177, 0x00);
        poke(178, 0x00);
        poke(179, 0x00);
        poke(180, 0x00);
        poke(181, 0x00);
        poke(182, 0x00);
        poke(183, 0x00);
        poke(184, 0x00);
        poke(185, 0x00);
        poke(186, 0x00);
        poke(187, 0x00);
        poke(188, 0x00);
        poke(189, 0x00);
        poke(190, 0x00);
        poke(191, 0x00);
        poke(192, 0x00);
        poke(193, 0x00);
        poke(194, 0x00);
        poke(195, 0x00);
        poke(196, 0x00);
        poke(197, 0x00);
        poke(198, 0x00);
        poke(199, 0x00);
        poke(200, 0x00);
        poke(201, 0x00);
        poke(202, 0x00);
        poke(203, 0x00);
        poke(204, 0x00);
        poke(205, 0x00);
        poke(206, 0x00);
        poke(207, 0x00);
        poke(208, 0x00);
        poke(209, 0x00);
        poke(210, 0x00);
        poke(211, 0x00);
        poke(212, 0x00);
        poke(213, 0x00);
        poke(214, 0x00);
        poke(215, 0x00);
        poke(216, 0x00);
        poke(217, 0x00);
        poke(218, 0x00);
        poke(219, 0x00);
        poke(220, 0x00);
        poke(221, 0x0D);
        poke(222, 0x00);
        poke(223, 0x00);
        poke(224, 0xF4);
        poke(225, 0xF0);
        poke(226, 0x00);
        poke(227, 0x00);
        poke(228, 0x00);
        poke(229, 0x00);
        poke(230, 0x00);
        poke(231, 0x00);
        poke(232, 0x00);
        poke(233, 0x00);
        poke(234, 0x00);
        poke(235, 0x00);
        poke(236, 0x00);
        poke(237, 0x00);
        poke(238, 0x14);
        poke(239, 0x00);
        poke(240, 0x00);
        poke(242, 0x02);
        poke(243, 0xF0);
        poke(244, 0x00);
        poke(245, 0x00);
        poke(247, 0x00);
        poke(248, 0x00);
        poke(249, 0xA8);
        poke(250, 0x00);
        poke(251, 0x84);
        poke(252, 0x00);
        poke(253, 0x00);
        poke(254, 0x00);
        poke(255, 0x00);
        poke(256, 0x00);
        poke(257, 0x00);
        poke(258, 0x00);
        poke(259, 0x00);
        poke(260, 0x00);
        poke(261, 0x00);
        poke(262, 0x00);
        poke(263, 0x00);
        poke(264, 0x00);
        poke(265, 0x00);
        poke(266, 0x00);
        poke(267, 0x00);
        poke(268, 0x00);
        poke(269, 0x00);
        poke(270, 0x00);
        poke(271, 0x00);
        poke(272, 0x00);
        poke(273, 0x01);
        poke(274, 0x00);
        poke(275, 0x00);
        poke(276, 0x90);
        poke(277, 0x31);
        poke(278, 0x00);
        poke(279, 0x00);
        poke(280, 0x01);
        poke(281, 0x00);
        poke(282, 0x00);
        poke(283, 0x00);
        poke(284, 0x00);
        poke(285, 0x00);
        poke(286, 0x00);
        poke(287, 0x00);
        poke(288, 0x00);
        poke(289, 0x01);
        poke(290, 0x00);
        poke(291, 0x00);
        poke(292, 0x90);
        poke(293, 0x31);
        poke(294, 0x00);
        poke(295, 0x00);
        poke(296, 0x01);
        poke(297, 0x00);
        poke(298, 0x00);
        poke(299, 0x00);
        poke(300, 0x00);
        poke(301, 0x00);
        poke(302, 0x00);
        poke(303, 0x00);
        poke(304, 0x00);
        poke(305, 0x01);
        poke(306, 0x00);
        poke(307, 0x00);
        poke(308, 0x90);
        poke(309, 0x31);
        poke(310, 0x00);
        poke(311, 0x00);
        poke(312, 0x01);
        poke(313, 0x00);
        poke(314, 0x00);
        poke(315, 0x00);
        poke(316, 0x00);
        poke(317, 0x00);
        poke(318, 0x00);
        poke(319, 0x00);
        poke(320, 0x00);
        poke(321, 0x01);
        poke(322, 0x00);
        poke(323, 0x00);
        poke(324, 0x90);
        poke(325, 0x31);
        poke(326, 0x00);
        poke(327, 0x00);
        poke(328, 0x01);
        poke(329, 0x00);
        poke(330, 0x00);
        poke(331, 0x00);
        poke(332, 0x00);
        poke(333, 0x00);
        poke(334, 0x00);
        poke(335, 0x00);
        poke(336, 0x00);
        poke(337, 0x00);
        poke(338, 0x00);
        poke(339, 0x00);
        poke(340, 0x90);
        poke(341, 0x31);
        poke(342, 0x00);
        poke(343, 0x00);
        poke(344, 0x01);
        poke(345, 0x00);
        poke(346, 0x00);
        poke(347, 0x00);
        poke(348, 0x00);
        poke(349, 0x00);
        poke(350, 0x00);
        poke(246, 0x02);
    }
    
//    std::string str;
//    if (mBus->hasError(mContext, &str))
//    {
//        dprintf ("mBus->hasError(mContext, &str) = \"%s\"\n", str.c_str());
//    }

    return mResult;
}

