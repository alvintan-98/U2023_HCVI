#ifndef TR_HSIO_ERROR_CODES_H
#define TR_HSIO_ERROR_CODES_H

//------------------------------------------------------------------------------
//
//    Copyright (C) LTX-Credence 2010.  All rights reserved.
//
//    File: tr_hsio_error_codes.h
//
//    Created:  Ted Johns,  March 2010
//
//    Purpose: Error code enumeration for RTLS and RTTS routines.
//
//    Maintainence: Extend with other error codes as needed.
//
//    History:
//		3-13-10  Added HSIO error types.  tnj
//
//------------------------------------------------------------------------------


enum  tr_hsio_error_codes_t {
    EVe_HSIO_NO_ERROR,
    EVe_HSIO_UNKNOWN_ERR,
    EVe_HSIO_BIBB_IS_BUSY,
    EVe_HSIO_SERDES_RCAL_FAIL,
    EVe_HSIO_LVDS1_RCAL_FAIL,
    EVe_HSIO_LVDS2_RCAL_FAIL,
    EVe_HSIO_HSCLK_NOT_RUNNING,
    EVe_HSIO_LAPIS_LOCK_FAILED,
    EVe_HSIO_ILLEGAL_DDS_SETTING,
    EVe_HSIO_MOON40_TXP_PHASE_ERROR,
    EVe_HSIO_MOON16_RX_PHASE_ERROR,
    EVe_HSIO_MOON20_RX_PHASE_ERROR,
    EVe_HSIO_OOB_SYSCLKS_ERROR,
    EVe_HSIO_TRACK_LAT_ERROR,
    EVe_HSIO_TX_LAUNCH_ERROR,
    EVe_HSIO_RX_LAUNCH_ERROR,
    EVe_HSIO_SYSCLKS_FAIL,
    EVe_HSIO_SD_DCM_ERROR,
    EVe_HSIO_LAPIS_LOST_LOCK,
    EVe_HSIO_LVDS_PHASE_ERROR


};

#endif				/* ifndef TR_HSIO_ERROR_CODES_H */
