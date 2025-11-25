/*
 *
 *  This source file is the property of LTX Corporation.
 *
 *           Copyright 1985, LTX Corporation
 */ 


/* gpib_cmds.h -  User GPIB opcodes.
 */ 

#ifndef GPIB_CMDS_H
#define GPIB_CMDS_H

#define  GP_EOP                    0x01      /* End of packet             */
#define  GP_EOL                    0xFF      /* End of list               */

#define  GP_DCL                    0x02      /* Universal device clear    */
#define  GP_SDCL                   0x03      /* Select device clear       */
#define  GP_REN                    0x04      /* Remote enable             */
#define  GP_RDIS                   0x05      /* Remote disable            */
#define  GP_TRIGGER                0x06      /* Trigger addressed devices */
#define  GP_UNT_UNL                0x07      /* Untalk unlisten           */
#define  GP_TALK                   0x08      /* Send data                 */
#define  GP_LISTEN                 0x09      /* Receive data              */
#define  GP_INIT                   0x0A      /* Initialize                */
#define  GP_TIMEOUT                0x0B      /* Set timeout               */
#define  GP_STATUS                 0x0C      /* Send GPIB status          */
#define  GP_READ                   0x0D      /* Send buffer address       */
#define  GP_GIVE                   0x0E      /* Pass GPIB control         */
#define  GP_ADDR                   0x0F      /* Set GPIB address          */
#define  GP_POLL                   0x10      /* Poll GPIB (shared)        */

#define  GP_MAX_SHARED_CMD         0x10

#define  GP_DCL_HEAD               0x12      /* Universal device clear    */
#define  GP_SDCL_HEAD              0x13      /* Select device clear       */
#define  GP_REN_HEAD               0x14      /* Remote enable             */
#define  GP_RDIS_HEAD              0x15      /* Remote disable            */
#define  GP_TRIGGER_HEAD           0x16      /* Trigger addressed devices */
#define  GP_UNT_UNL_HEAD           0x17      /* Untalk unlisten           */
#define  GP_TALK_HEAD              0x18      /* Send data                 */
#define  GP_LISTEN_HEAD            0x19      /* Receive data              */
#define  GP_INIT_HEAD              0x1A      /* Initialize                */
#define  GP_TIMEOUT_HEAD           0x1B      /* Set timeout               */
#define  GP_STATUS_HEAD            0x1C      /* Send GPIB status          */
#define  GP_READ_HEAD              0x1D      /* Send buffer address       */
#define  GP_GIVE_HEAD              0x1E      /* Pass GPIB control         */
#define  GP_ADDR_HEAD              0x1F      /* Set GPIB address          */
#define  GP_POLL_HEAD              0x20      /* Poll GPIB (head)          */


#define  GP_MAX_OPCODE             0x20
                      
#define  GP_HEAD_CMD_CONV          GP_MAX_SHARED_CMD/*GP_DCL_HEAD - GP_DCL*/

#define  GP_BIN_TALK              (0xF0)
                                      
/* End of string types: */

#define  DEFAULT            0
#define  EOI_FLAG           1
#define  EOS_CHARACTER      2
#define  COUNT_BYTES        3
#define  PATTERN            4
#define  BIN_EOI_FLAG       5
#define  BIN_EOS_CHARACTER  6
#define  BIN_COUNT_BYTES    7

#define  GP_END             1         /* Use EOI on last byte      */
#define  GP_NO_END          0         /* No EOI                    */

/* String type : */

#define  IMMEDIATE          0         /* Within action packet      */
#define  REFERENCE          1         /* String address            */

#endif /**  GPIB_CMDS_H **/
