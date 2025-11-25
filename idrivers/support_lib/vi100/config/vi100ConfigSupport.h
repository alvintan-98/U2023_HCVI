#pragma once
/*************************************************************************\
* (c) Copyright 2021-2023, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
// common helpers for config idrivers and unit test for VI100

#include "testerbus/resource/ResourceItem.h"
#include "dev/UTLMatrixSupport.h"
#include "config/phx_vi100/VI100Globals.h"
#include "testerbus/hwaccess/Register.h"
#include "vi100BasicTable.h"

//#define SELF_TESTING // should always be commented out in the baseline

namespace LTXC {
    namespace Core {
        class Resource; // forward
    }

    namespace VI100_SUP_LIB {

        enum BoardType {
            UNKNOWN        = 0,
            VI100_16_BOARD = 1,
            VI100_32_BOARD = 2,
        };

        bool isDMDx();
        bool isDxV();
        bool isCalBypass();
        void enableCalBypass();
        void disableCalBypass();

        // ---------------------------------------------------------------------------
        // class VI100ConfigSupport - ConfigSupport helper services
        // ---------------------------------------------------------------------------
        class VI100ConfigSupport {
        public:
            enum: int {INVALID = -1};


            // Return the number of channels of the slot including the rsrcItem.
            // It should be 16 or 32. 
            // INVALID for error
            static int getSlotNumChannels(Core::ResourceItem const& rsrcItem);

            // ---------------------------------------------------------------------------
            // Support function to return the 1st channel resource item for the given rsrcItem
            // e.g., Input                Output
            //       ---------            -------
            //       VI_1_A/B        VI_1_A
            //       VI_2_A/B        VI_2_A
            //       VI_3_A/B        VI_3_A
            //       VI_4_A/B        VI_4_A
            //       ...                 ...
            // ---------------------------------------------------------------------------
            static Core::ResourceItem const &getChannelFirstRsrcItemByCal(Core::ResourceItem const &rsrcItem);

            static Core::ResourceItem const &getChannelFirstRsrcItem(Core::ResourceItem const &rsrcItem) {
                const auto& table = BasicTableInfo::GetInstance();
                return *table.fNRsrcItemPtr(table.fCN(table.fRC(rsrcItem.getRsrcNum())));
            }

            // ---------------------------------------------------------------------------
            // Support function to return the relative vi100 channel id
            // e.g., Input                Output
            //       -----                -------
            //       VI_1_A/B         1
            //       VI_2_A/B         2
            //       VI_3_A/B         3
            //       VI_4_A/B         4
            //       VI_5_A/B         5
            //       VI_6_A/B         6
            //       VI_7_A/B         7
            //       VI_8_A/B         8
            //       VI_9_A/B         9
            //       VI_10_A/B        10
            //       VI_11_A/B        11
            //       VI_12_A/B        12
            //       VI_13_A/B        13
            //       VI_14_A/B        14
            //       VI_15_A/B        15
            //       VI_16_A/B        16
            //       VI_17_A/B        17
            //       VI_18_A/B        18
            //       VI_19_A/B        19
            //       VI_20_A/B        20
            //       VI_21_A/B        21
            //       VI_22_A/B        22
            //       VI_23_A/B        23
            //       VI_24_A/B        24
            //       VI_25_A/B        25
            //       VI_26_A/B        26
            //       VI_27_A/B        27
            //       VI_28_A/B       28
            //       VI_29_A/B        29
            //       VI_30_A/B        30
            //       VI_31_A/B        31
            //       VI_32_A/B        32
            // ---------------------------------------------------------------------------
            static int getRelChannelIdByCal(const Core::ResourceItem& rsrcItem);
            
            //retrieve the result from pre-calculated table. 
            static int getRelChannelId(const Core::ResourceItem& rsrcItem) 
            {
                const auto& table = BasicTableInfo::GetInstance();
                const int chn1Base = table.AbsChn2RelChn(table.fRC(rsrcItem.getRsrcNum()));
#ifdef SELF_TESTING
                const int v = getRelChannelIdByCal(rsrcItem);
                if (chn1Base != v)
                    printf("getRelChannelIds not consistent: Id: %d, IdX: %d. Please contact driver developer\n", v, chn1Base);
#endif
                return chn1Base;
            }

            // ---------------------------------------------------------------------------
            // Support function to return the relative vi100 channel id from instrRelativeId
            // e.g., Input      Output    Associated Resource (reference only)         
            //       -----     --------   -----------------------------------
            //         0           1      VI_1_A
            //         1           1      VI_1_B
            //         2           2      VI_2_A 
            //         3           2      VI_2_B
            //         4           3      VI_3_A
            //         5           3      VI_3_B
            //         6           4      VI_4_A
            //         7           4      VI_4_B
            //         8           5      VI_5_A
            //         9           5      VI_5_B
            //         10          6      VI_6_A
            //         11          6      VI_6_B
            //         12          7      VI_7_A
            //         13          7      VI_7_B
            //         14          8      VI_8_A
            //         15          8      VI_8_B
            //         16          9      VI_9_A
            //         17          9      VI_9_B
            //         18          10     VI_10_A
            //         19          10     VI_10_B
            //         20          11     VI_11_A
            //         21          11     VI_11_B
            //         22          12     VI_12_A
            //         23          12     VI_12_B
            //         24          13     VI_13_A
            //         25          13     VI_13_B
            //         26          14     VI_14_A
            //         27          14     VI_14_B
            //         28          15     VI_15_A
            //         29          15     VI_15_B
            //         30          16     VI_16_A
            //         31          16     VI_16_B
            //     32-46 (even)       17A-24A
            //     33-47 (odd)        17B-24B
            //     48-62 (even)       25A-32A
            //     49-63 (odd)        25B-32B
            // ---------------------------------------------------------------------------
            static int getRelChannelId(const int instrRelId);

            // ---------------------------------------------------------------------------
            //  (VI_1_B,  3) => VI_4_B
            //  (VI_3_A,  1) => VI_4_A
            //  (VI_3_A, -1) => VI_2_A
            //  (VI_3_A,  0) => VI_3_A
            // ---------------------------------------------------------------------------
            static Core::ResourceItem const &getChannelOffsetRsrcItemByCal(Core::ResourceItem const& rsrcItem, int chnOffset = 0);

            static Core::ResourceItem const &getChannelOffsetRsrcItem(Core::ResourceItem const& rsrcItem, int chnOffset = 0) {
                if (chnOffset == 0) return rsrcItem;
                //no sanity check for verifying the target is in the same slot.
                const auto& t = BasicTableInfo::GetInstance();
                return *t.fNRsrcItemPtr(t.fRN(rsrcItem.getRsrcNum() + chnOffset * PHX_VI100::NUM_RESOURCES_PER_CHANNEL));
            }

            // ---------------------------------------------------------------------------
            //  The order of pins in the output is A and B.
            //
            //  VI_4_B => {VI_4_A, VI_4_B}
            // ---------------------------------------------------------------------------
            static bool getAllRsrcNumsOfSameChannel(Core::ResourceItem const& rsrcItem, int (&rsrcNums)[PHX_VI100::NUM_RESOURCES_PER_CHANNEL]);

            // ---------------------------------------------------------------------------
            //  (VI_1_B, 3) => {VI_4_A, VI_4_B}
            //  (VI_4_A, 0) => {VI_4_A, VI_4_B}
            // ---------------------------------------------------------------------------
            static bool getAllRsrcNumsOfSameChannel(Core::ResourceItem const& rsrcItem, int chnOffset, int (&rsrcNums)[PHX_VI100::NUM_RESOURCES_PER_CHANNEL]);

            // ---------------------------------------------------------------------------
            //  (VI_1_B) => MATRIX_PATH_B_HF
            //  (VI_4_A) => MATRIX_PATH_A_HF
            // ---------------------------------------------------------------------------
            using PORT = UTL::MATRIX_PATH;  // @source@: /vobs/idrivers/include/dev/UTLMatrixSupport.h
            static PORT getPort(Core::ResourceItem const& rsrcItem);

            // ---------------------------------------------------------------------------
            //  (VI_1_B, A) => VI_1_A
            //  (VI_4_A, B) => VI_4_B
            // ---------------------------------------------------------------------------
            static Core::ResourceItem const &getChannelPortRsrcItem(Core::ResourceItem const &rsrcItem, PORT port);

            // ---------------------------------------------------------------------------
            //  Invalid slot => false
            //  NGVI8    => false
            //  VI100_16 => false
            //  VI100_32 => false: missing mezzanine, true: mezzanine exist
            // ---------------------------------------------------------------------------
            static bool hasMezzanineBoard(int slotId);

            // ---------------------------------------------------------------------------
            //  VI100_16  => BoardType::VI100_16_BOARD
            //  VI100_32  => BoardType::VI100_32_BOARD
            //  Otherwise => BoardType::UNKNOWN
            // ---------------------------------------------------------------------------
            static BoardType getBoardTypeBySlotId(int slotId);
        };
    } //end of namespace VI100_SUP_LIB

} //end of namespace LTXC

#undef SELF_TESTING
