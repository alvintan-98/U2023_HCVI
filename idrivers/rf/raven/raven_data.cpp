//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// raven_data.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2016-08-10 jfulco 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

#include "raven_data.h" // First include to assure can compile standalone
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// /vobs/idrivers
#include "rf/diag/RFDiag.h"
#include "rf_properties.h"
#include "raven_config.h"
#include "raven_driver.h"
#include "raven_mux_module.h"
#include "raven_lo_mux_module.h"
#include "raven_port_module.h"
#include "raven_brick.h"
#include "raven_hardware.h"
#include "raven_cal_object.h"

// 
#include "math.h"


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// NAMESPACES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
using namespace RAVEN;


RF_SRC_PATH RAVEN_DATA::GetSourcePath (const double level, const double frequency, const bool linearity, const int version)
{
  // find frequency index
  unsigned short frequency_index = (unsigned short)((frequency + 200e6) / 200e6) - 1;

	// source levels for high linearity per frequency (dB)                              
	const double levels_lin[RAVEN_SOURCE_LEVELS][RAVEN_SOURCE_FREQUENCIES] = 
	{
		//  100,   300,   500,   700,   900,  1100,  1300,  1500,  1700,  1900,  2100,  2300,  2500,  2700,  2900,  3100,  3300,  3500,  3700,  3900,  4100,  4300,  4500,  4700,  4900,  5100,  5300,  5500,  5700,  5900,  6100
		{ -70.0, -70.4, -70.8, -71.2, -71.6, -72.0, -72.4, -72.8, -73.2, -73.6, -74.0, -74.6, -75.2, -75.8, -76.4, -77.0, -77.6, -78.2, -78.8, -79.4, -80.0, -80.6, -81.2, -81.8, -82.4, -82.0, -82.6, -83.2, -83.8, -84.4, -85.0 },
		{ -34.0, -34.6, -35.2, -35.8, -36.4, -37.0, -37.6, -38.2, -38.8, -39.4, -40.0, -40.6, -41.2, -41.8, -42.4, -43.0, -43.6, -44.2, -44.8, -45.4, -46.0, -46.8, -47.6, -48.4, -49.2, -50.0, -50.6, -51.2, -51.8, -52.4, -53.0 },
		{ -30.0, -30.6, -31.2, -31.8, -32.4, -33.0, -33.6, -34.2, -34.8, -35.4, -36.0, -36.6, -37.2, -37.8, -38.4, -39.0, -39.6, -40.2, -40.8, -41.4, -42.0, -42.8, -43.6, -44.4, -45.2, -46.0, -46.6, -47.2, -47.8, -48.4, -49.0 },
		{ -26.0, -26.6, -27.2, -27.8, -28.4, -29.0, -29.6, -30.2, -30.8, -31.4, -32.0, -32.6, -33.2, -33.8, -34.4, -35.0, -35.6, -36.2, -36.8, -37.4, -38.0, -38.8, -39.6, -40.4, -41.2, -42.0, -42.6, -43.2, -43.8, -44.4, -45.0 },
		{ -22.0, -22.6, -23.2, -23.8, -24.4, -25.0, -25.6, -26.2, -26.8, -27.4, -28.0, -28.6, -29.2, -29.8, -30.4, -31.0, -31.6, -32.2, -32.8, -33.4, -34.0, -34.8, -35.6, -36.4, -37.2, -38.0, -38.6, -39.2, -39.8, -40.4, -41.0 },
		{ -18.0, -18.6, -19.2, -19.8, -20.4, -21.0, -21.6, -22.2, -22.8, -23.4, -24.0, -24.6, -25.2, -25.8, -26.4, -27.0, -27.6, -28.2, -28.8, -29.4, -30.0, -23.6, -24.2, -24.8, -25.4, -35.0, -35.6, -36.2, -36.8, -37.4, -38.0 },
		{ -14.0, -14.6, -15.2, -15.8, -16.4, -17.0, -17.6, -18.2, -18.8, -19.4, -20.0, -20.6, -21.2, -21.8, -22.4, -23.0, -23.6, -24.2, -24.8, -25.4, -26.0, -20.6, -21.2, -21.8, -22.4, -31.0, -31.6, -32.2, -32.8, -33.4, -34.0 },
		{ -12.0, -12.6, -13.2, -13.8, -14.4, -15.0, -15.4, -15.8, -16.2, -16.6, -17.0, -17.6, -18.2, -18.8, -19.4, -20.0, -20.6, -21.2, -21.8, -22.4, -23.0, -16.4, -16.8, -17.2, -17.6, -26.0, -26.8, -27.6, -28.4, -29.2, -30.0 },
		{ -10.0, -10.4, -10.8, -11.2, -11.6, -12.0, -12.4, -12.8, -13.2, -13.6, -14.0, -14.6, -15.2, -15.8, -16.4, -17.0, -17.6, -18.2, -18.8, -19.4, -20.0,  -1.2,  -4.4,  -7.6, -10.8, -23.0, -23.6, -24.2, -24.8, -25.4, -26.0 },
		{  -8.0,  -8.4,  -8.8,  -9.2,  -9.6, -10.0, -10.4, -10.8, -11.2, -11.6, -12.0, -12.4, -12.8, -13.2, -13.6, -14.0, -14.4, -14.8, -15.2, -15.6, -16.0,   1.4,   0.8,   0.2,  -0.4, -18.0, -18.6, -19.2, -19.8, -20.4, -21.0 },
		{  20.0,  19.4,  18.8,  18.2,  17.6,  17.0,  16.2,  15.4,  14.6,  13.8,  13.0,  11.6,  10.2,  10.0,  10.0,  10.0,  10.0,  10.0,   1.5,   2.0,   2.0,   6.0,   6.0,   6.0,   6.0, -14.0, -15.0, -16.0, -17.0, -18.0, -19.0 },
		{  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  10.0,  10.0,  10.0,  30.0,  30.0,  30.0,  30.0,  -1.0,  -0.6,  -4.2,  -7.8, -11.4, -15.0 },
		{  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,   6.0,   2.0,  -2.0,  -6.0, -10.0, -10.0 },
		{  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0 },
		{  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0 },
		{  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0 },
	};


	// source levels for high SNR per frequency (dB)                              
	const double levels_snr[RAVEN_SOURCE_LEVELS][RAVEN_SOURCE_FREQUENCIES] = 
	{
		//  100,   300,   500,   700,   900,  1100,  1300,  1500,  1700,  1900,  2100,  2300,  2500,  2700,  2900,  3100,  3300,  3500,  3700,  3900,  4100,  4300,  4500,  4700,  4900,  5100,  5300,  5500,  5700,  5900,  6100
		{ -70.0, -70.4, -70.8, -71.2, -71.6, -72.0, -72.4, -72.8, -73.2, -73.6, -74.0, -74.6, -75.2, -75.8, -76.4, -77.0, -77.6, -78.2, -78.8, -79.4, -80.0, -80.6, -81.2, -81.8, -82.4, -82.0, -82.6, -83.2, -83.8, -84.4, -85.0 },
		{ -28.0, -28.4, -28.8, -29.2, -29.6, -30.0, -30.2, -30.4, -30.6, -30.8, -31.0, -31.6, -32.2, -32.8, -33.4, -34.0, -34.8, -35.6, -36.4, -37.2, -38.0, -38.6, -39.2, -39.8, -40.4, -40.0, -40.6, -41.2, -41.8, -42.4, -43.0 },
		{ -24.0, -24.4, -24.8, -25.2, -25.6, -26.0, -26.2, -26.4, -26.6, -26.8, -27.0, -27.6, -28.2, -28.8, -29.4, -30.0, -30.8, -31.6, -32.4, -33.2, -34.0, -34.6, -35.2, -35.8, -36.4, -36.0, -36.6, -37.2, -37.8, -38.4, -39.0 },
		{ -20.0, -20.4, -20.8, -21.2, -21.6, -22.0, -22.2, -22.4, -22.6, -22.8, -23.0, -23.6, -24.2, -24.8, -25.4, -26.0, -26.6, -27.2, -27.8, -28.4, -29.0, -29.6, -30.2, -30.8, -31.4, -32.0, -32.6, -33.2, -33.8, -34.4, -35.0 },
		{ -16.0, -16.4, -16.8, -17.2, -17.6, -18.0, -18.2, -18.4, -18.6, -18.8, -19.0, -19.6, -20.2, -20.8, -21.4, -22.0, -22.6, -23.2, -23.8, -24.4, -25.0, -25.6, -26.2, -26.8, -24.4, -24.0, -18.0, -17.6, -17.4, -16.6, -16.0 },
		{ -12.0, -12.4, -12.8, -13.2, -13.6, -14.0, -14.2, -14.4, -14.6, -14.8, -15.0, -15.6, -16.2, -16.8, -17.4, -18.0, -18.6, -19.2, -21.8, -22.4, -23.0, -23.2, -23.4, -23.6, -19.8, -19.0, -14.0, -13.6, -13.4, -12.6, -12.0 },
		{  -6.0,  -6.4,  -6.8,  -7.2,  -7.6,  -8.0,  -8.6,  -9.2,  -9.8, -10.4, -11.0, -11.6, -12.2, -12.8, -13.4, -14.0, -14.6, -15.2, -19.8, -20.4, -21.0, -19.2, -19.4, -19.6, -15.8, -15.0, -10.0,  -9.4,  -9.0,  -8.6,  -8.2 },
		{  -2.0,  -2.6,  -3.2,  -3.8,  -4.4,  -5.0,  -5.4,  -5.8,  -6.2,  -6.6,  -7.0,  -7.6,  -8.2,  -8.8,  -9.4, -10.0, -10.6, -11.2, -17.8, -18.4, -19.0, -13.6, -14.2, -14.8,  -7.4,  -7.2,  -6.0,  -5.8,  -5.4,  -5.0,  -4.6 },
		{  20.0,  19.4,  18.8,  18.2,  17.6,  -1.0,  -1.4,  -1.8,  -2.2,  -2.6,  -3.0,  -3.6,  -4.2,  -4.8,  -5.4,  -6.0,  -6.6,  -7.2, -15.8, -16.4, -17.0,  -9.6, -10.2, -10.8,   0.0,   0.0,   0.0,   0.0,   0.0,   0.0,   0.0 },
		{  30.0,  30.0,  30.0,  30.0,  30.0,  17.0,  16.2,  15.4,  14.6,  13.8,   0.0,  -0.6,  -1.2,  -1.8,  -2.4,  -3.0,  -3.4,  -3.8, -11.8, -12.4, -13.0,  -5.6,  -6.2,  -6.8,   7.8,   7.1,   7.0,   6.0,   5.0,   4.0,   3.0 },
		{  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  13.0,  11.6,  10.2,  10.0,  10.0,  10.0,  10.0,  10.0,  -7.8,  -8.4,  -9.0,   1.4,   0.8,   0.2,  10.0,  10.0,  10.0,  10.0,  12.0,  14.0,  16.0 },
		{  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  -4.2,  -4.6,  -5.0,   6.0,   6.0,   6.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0 },
		{  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,   1.5,   2.0,   2.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0 },
		{  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  10.0,  10.0,  10.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0 },
		{  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0 },
		{  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0,  30.0 },
	};

  // find level index
  unsigned short level_index;
  for (level_index = 0 ; level_index < RAVEN_SOURCE_LEVELS ; level_index++)
    if (level <= (linearity ? levels_lin : levels_snr)[level_index][frequency_index])
      break;

	// source paths for high linearity per level and frequency
	const unsigned short paths_lin[RAVEN_SOURCE_LEVELS][RAVEN_SOURCE_FREQUENCIES] = 
	{
		// 1,  3,  5,  7,  9, 11, 13, 15, 17, 19, 21, 23, 25, 27, 29, 31, 33, 35, 37, 39, 41, 43, 45, 47, 49, 51, 53, 55, 57, 59, 61
		{ 18, 18, 18, 18, 18, 18, 18, 18, 18, 18, 18, 18, 18, 18, 18, 18, 18, 18, 18, 18, 18, 18, 18, 18, 18, 18, 18, 18, 18, 18, 18 },
		{ 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17 },
		{ 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16 },
		{ 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15 },
		{ 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14 },
		{ 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13,  7,  7,  7,  7, 10, 10, 10, 10, 10, 10 },
		{ 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12,  5,  5,  5,  5,  9,  9,  9,  9,  9,  9 },
		{  8,  8,  8,  8,  8,  8,  8,  8,  8,  8,  8,  8,  8,  8,  8,  8,  8,  8,  7,  7,  7,  4,  4,  4,  4,  7,  7,  7,  7,  7,  7 },
		{  6,  6,  6,  6,  6,  6,  6,  6,  6,  6,  6,  6,  6,  6,  6,  6,  6,  6,  5,  5,  5, 11, 11, 11, 11,  5,  5,  5,  5,  5,  5 },
		{  4,  4,  4,  4,  4,  4,  4,  4,  4,  4,  4,  4,  4,  4,  4,  4,  4,  4,  4,  4,  4,  2,  2,  2,  2,  4,  4,  4,  4,  4,  4 },
		{ 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11,  3,  3,  3,  3,  3, 11, 11, 11,  3,  3,  3,  3, 11, 11, 11, 11, 11, 11 }, 
		{  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  3,  3,  3,  1,  1,  1,  1,  2,  2,  2,  2,  2,  2 },
		{  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  3,  3,  3,  3,  3,  3 },
		{  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1 },
		{  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1 },
		{  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1 },
	};

	// source paths for high SNR per level and frequency (-00 brick)
	const unsigned short paths_snr_00[RAVEN_SOURCE_LEVELS][RAVEN_SOURCE_FREQUENCIES] = 
	{
		// 1,  3,  5,  7,  9, 11, 13, 15, 17, 19, 21, 23, 25, 27, 29, 31, 33, 35, 37, 39, 41, 43, 45, 47, 49, 51, 53, 55, 57, 59, 61
		{ 18, 18, 18, 18, 18, 18, 18, 18, 18, 18, 18, 18, 18, 18, 18, 18, 18, 18, 18, 18, 18, 18, 18, 18, 18, 18, 18, 18, 18, 18, 18 },
		{ 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17 },
		{ 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16 },
		{ 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15 },
		{ 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 10, 10, 10, 10, 10 },
		{ 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 10, 10, 10, 10, 10, 10, 10, 10,  9,  9,  9,  9,  9 },
		{ 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 13, 13, 13,  9,  9,  9,  9,  9,  7,  7,  7,  7,  7 },
		{  8,  8,  8,  8,  8,  8,  8,  8,  8,  8,  8,  8,  8,  8,  8,  8,  8,  8,  9,  9,  9,  7,  7,  7,  5,  5,  5,  5,  5,  5,  5 },
		{ 11, 11, 11, 11, 11,  6,  6,  6,  6,  6,  6,  6,  6,  6,  6,  6,  6,  6, 12, 12, 12,  6,  6,  6,  4,  4,  4,  4,  4,  4,  4 },
		{  1,  1,  1,  1,  1, 11, 11, 11, 11, 11,  4,  4,  4,  4,  4,  4,  4,  4,  7,  7,  7,  4,  4,  4, 11,  11, 11, 11, 11, 11, 11 },
		{  1,  1,  1,  1,  1,  1,  1,  1,  1,  1, 11, 11, 11,  3,  3,  3,  3,  3,  6,  6,  6,  2,  2,  2,  3,  3,  3,  3,  3,  3,  3 },  
		{  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  4,  4,  4,  3,  3,  3,  1,  1,  1,  1,  1,  1,  1 },
		{  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1, 11, 11, 11,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1 },
		{  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  3,  3,  3,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1 },
		{  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1 },
		{  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1 },
	};

	// source paths for high SNR per level and frequency (-01 brick)
	const unsigned short paths_snr_01[RAVEN_SOURCE_LEVELS][RAVEN_SOURCE_FREQUENCIES] = 
	{
		// 1,  3,  5,  7,  9, 11, 13, 15, 17, 19, 21, 23, 25, 27, 29, 31, 33, 35, 37, 39, 41, 43, 45, 47, 49, 51, 53, 55, 57, 59, 61
		{ 18, 18, 18, 18, 18, 18, 18, 18, 18, 18, 18, 18, 18, 18, 18, 18, 18, 18, 18, 18, 18, 18, 18, 18, 18, 18, 18, 18, 18, 18, 18 },
		{ 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17 },
		{ 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 17, 17, 17, 17, 17, 17 },
		{ 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 16, 16, 16, 16, 16, 16 },
		{ 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 16, 16, 16, 16, 16, 16 },
		{ 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10 },
		{ 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 13, 13, 13,  9,  9,  9,  9,  9,  9,  9,  9,  9,  9 },
		{  8,  8,  8,  8,  8,  8,  8,  8,  8,  8,  8,  8,  8,  8,  8,  8,  8,  8,  9,  9,  9,  7,  7,  7,  6,  6,  6,  6,  6,  6,  6 },
		{ 11, 11, 11, 11, 11,  6,  6,  6,  6,  6,  6,  6,  6,  6,  6,  6,  6,  6, 12, 12, 12,  6,  6,  6,  5,  5,  5,  5,  5,  5,  5 },
		{  1,  1,  1,  1,  1, 11, 11, 11, 11, 11,  4,  4,  4,  4,  4,  4,  4,  4,  7,  7,  7,  4,  4,  4, 11,  11, 11, 11, 11, 11, 11 },
		{  1,  1,  1,  1,  1,  1,  1,  1,  1,  1, 11, 11, 11,  3,  3,  3,  3,  3,  6,  6,  6,  2,  2,  2,  3,  3,  3,  3,  3,  3,  3 },  
		{  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  4,  4,  4,  3,  3,  3,  1,  1,  1,  1,  1,  1,  1 },
		{  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1, 11, 11, 11,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1 },
		{  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  3,  3,  3,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1 },
		{  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1 },
		{  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1 },
	};

	// select path
	//RF_SRC_PATH path = (RF_SRC_PATH)((linearity ? paths_lin : (version == 1 ? paths_snr_01 : paths_snr_00))[level_index][frequency_index] - 1 + RF_SRC_PATH_1);
    RF_SRC_PATH path = RF_SRC_PATH_1;
	// return path
	return path;
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_DATA::GetSourceFactors()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns source factors based on source path
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
RAVEN_SRC_FACTORS RAVEN_DATA::GetSourceFactors (const RF_SRC_PATH path)
{
  // create src factors structure
  RAVEN_SRC_FACTORS factors;

  // set mux input dsa factor
  factors.mux_dsa_in = (path == RF_SRC_PATH_18 ? 28.0 : 0.0);

  // set mux gain factor
  factors.mux_gain = (path <= RF_SRC_PATH_10);

  // set port input dsa factor
  double dsa_in[] = { 0.0, 8.0, 4.0, 0.0, 0.0, 4.0, 4.0, 8.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0 };
  factors.port_dsa_in = dsa_in[path-RF_SRC_PATH_1];

  // set port gain factor
  bool gain[] = { true, true, true, false, false, false, false, false, false, false, true, false, false, false, false, false, false, false, true };
  factors.port_gain = gain[path-RF_SRC_PATH_1];

  // set port output dsa factor
  double dsa_out[] = { 0.0, 0.0, 0.0, 0.0, 4.0, 0.0, 4.0, 0.0, 12.0, 16.0, 0.0, 0.0, 4.0, 8.0, 12.0, 16.0, 20.0, 20.0, 0.0 };
  factors.port_dsa_out = dsa_out[path-RF_SRC_PATH_1];

  // return factors
  return factors;
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_DATA::GetLOLevel()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns LO generator level based on RF frequency
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
double RAVEN_DATA::GetLOLevel(const double frequency)
{
  // LO genarator levels in dB in steps of 100MHz
  /*const double levels[] = 
	{
                                 1,  1,  1, // 9.7GHz
     1,  1,  1,  0, -1, -1, -2, -2, -2, -1, // 10GHZ
    -1, -1,  0,  0, -1,  0,  1,  1,  2,  2, // 11GHz
     3,  4,  6,  6,  7,  7,  7,  7,  8,  8, // 12GHz         
     8,  8,  8,  8,  9,  9,  9,  8,  8,  8, // 13GHz     
     8,  8,  8,  9, 10, 10, 10, 11, 12, 12, // 14GHz    
		12, 12, 13, 13, 14, 14, 15, 15, 16, 16  // 15GHz
	};

	// define level index
	unsigned short index  = (unsigned short)((frequency-RAVEN_LO_START) / RAVEN_LO_STEP);

	// Interpolate level based on freq index
	double frequency1 = (double)(index * RAVEN_LO_STEP) + RAVEN_LO_START;
	return (levels[index+1] - levels[index]) * (frequency - frequency1) / RAVEN_LO_STEP + levels[index];*/
	
	//LO Drive for Raven HVM will be 15dbm across all frequencies
	return RAVEN_LO_LEVEL;
	
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_DATA::GetMeasurePath()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns receive path based on measure mode and level
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
RF_RCV_PATH RAVEN_DATA::GetMeasurePath (const RF_MEASURE_MODE mode, const bool is_vector, const double level, const bool use_detector, const bool highLinearity)
{
  // scalar
  if (mode == RF_SCALAR)
  {
      //double limit = (use_detector ? 22.0 : -23.0); //  << (- 20 + 10 - 32 ) = -42, -20 - -42 = +22 >> : << (-45 + 55 -32) = -22, -45 - -22 = -23 >>
      if(use_detector)
      {
      
          double limit_lowest = -58, limit_low = -40, limit_mid = -20, limit_high = -5;
          
          //if high SNR, change range
          if (!highLinearity)
          {
            limit_lowest = -53;
            limit_low = -35;
            limit_mid = -15; 
            limit_high = -0;
          }
          
          return (level <= limit_lowest ? RF_RCV_PATH_1 : level <= limit_low? RF_RCV_PATH_2 : level <= limit_mid? RF_RCV_PATH_3 : level <= limit_high? RF_RCV_PATH_4 : RF_RCV_PATH_5);
          
      }
      else
      {

          double limit_lowest = -58, limit_low = -40, limit_mid = -20, limit_high = -5;
          
          //if high SNR, change range
          if (!highLinearity)
          {
            limit_lowest = -53;
            limit_low = -35;
            limit_mid = -15; 
            limit_high = -0;
          }
          
          return (level <= limit_lowest ? RF_RCV_PATH_1 : level <= limit_low? RF_RCV_PATH_2 : level <= limit_mid? RF_RCV_PATH_3 : level <= limit_high? RF_RCV_PATH_4 : RF_RCV_PATH_5);

      }
  }

  // incident
  else if (mode == RF_INCIDENT)
  {
      // Updates from Jim's Table - 3 Ranges for incident, still 4 for vector  
      
          if (!is_vector)  //check ranges for incident
            return level < -45.0 ? RF_RCV_PATH_7 : level < -30? RF_RCV_PATH_8 : RF_RCV_PATH_9;
          else
            return (level <= -55 ? RF_RCV_PATH_10 : level <= -40.0 ? RF_RCV_PATH_11 : level <= -18.0 ? RF_RCV_PATH_12 : RF_RCV_PATH_13);   
            //return (level <= -42 ? RF_RCV_PATH_10 : level <= -26.0 ? RF_RCV_PATH_11 : level <= -10 ? RF_RCV_PATH_12 : RF_RCV_PATH_13);
            //return (level <= -42 ? RF_RCV_PATH_10 : level <= -24.0 ? RF_RCV_PATH_11 : level <= -10 ? RF_RCV_PATH_12 : RF_RCV_PATH_13);
      
  }
    
    
  // reflected
  else
  {
     //  Updates from Jim's Table      
     if (!is_vector)
        return RF_RCV_PATH_6;
      else
        return(level <= -55 ? RF_RCV_PATH_14 : level <= -40.0 ? RF_RCV_PATH_15 : level <= -18.0 ? RF_RCV_PATH_16 : RF_RCV_PATH_17);
        //return (level <= -42 ? RF_RCV_PATH_14 : level <= -26.0 ? RF_RCV_PATH_15 : level <= -10 ? RF_RCV_PATH_16 : RF_RCV_PATH_17);
        //return(level <= -42 ? RF_RCV_PATH_14 : level <= -24.0 ? RF_RCV_PATH_15 : level <= -10 ? RF_RCV_PATH_16 : RF_RCV_PATH_17);
      
  }
  
  return RF_RCV_PATH_UNKNOWN;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_DATA::GetMeasureData()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns measure data based on index
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
RAVEN_MEASURE_DATA RAVEN_DATA::GetMeasureData(const unsigned short index)
{
  // digitizer data per resolution bandwidth
  const RAVEN_MEASURE_DATA data[RAVEN_RESOLUTION_BANDWIDTHS] = 
  { 
    { 0.70464e6,    16,     0, 1.101e6  }, // 0Hz (uses down conversion) 
    { 3.2768e6,  32768, 11013, 1.1013e6 }, // 100Hz
    { 4.9152e6,  16384,  3671, 1.1013e6 }, // 300Hz
    { 4.096e6,    4096,  1101, 1.101e6  }, // 1kHz
    { 6.144e6,    2048,   367, 1.101e6  }, // 3kHz
    { 5.12e6,      512,   111, 1.11e6   }, // 0kHz
    { 3.84e6,      128,    37, 1.11e6   }, // 30kHz
    { 3.2e6,        32,    11, 1.1e6    }  // 100kHz
  };

  // return measure data
  return data[index];
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_DATA::GetMeasureData()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns measure settings based on resolution bandwidth
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
RAVEN_MEASURE_DATA RAVEN_DATA::GetMeasureData(const double band)
{
  // look for bandwidth index and save it
  double bands[RAVEN_RESOLUTION_BANDWIDTHS] = { 0.0, 100.0, 300.0, 1000.0, 3000.0, 10000.0, 30000.0, 100000.0 };
  unsigned short index;
  for (index = 0 ; index < RAVEN_RESOLUTION_BANDWIDTHS ; index++)
    if (band <= bands[index])
      break;
  if (index == RAVEN_RESOLUTION_BANDWIDTHS)
    index--;

  // get data for resolution bandwidth
  RAVEN_MEASURE_DATA msr_data = RAVEN_DATA::GetMeasureData(index);

  // return digitizer data
  return msr_data;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_DATA::GetMeasureFactors()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns measure factors based on path
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
RAVEN_MSR_FACTORS RAVEN_DATA::GetMeasureFactors (const RF_RCV_PATH path)
{
  // factors per path
#if 0 // Wei's backup - use IF DSA and vector DSA for vector
  RAVEN_MSR_FACTORS all_factors[] = 
  {//                              (dutDSA) 
    // RF_PORT_RCV_MODE,            dsa_in, dsa_vector,        port_gain,       rcv_gain,  dsa_if
    { RF_PORT_RCV_MODE_SCALAR,         0.0,        0.0, RF_PORT_GAIN_ON, RF_PORT_GAIN_OFF,   0.0 }, // RF_RCV_PATH_1 - SCALAR
    { RF_PORT_RCV_MODE_REFLECTED_TERM, 0.0,        0.0, RF_PORT_GAIN_OFF, RF_PORT_GAIN_OFF,  0.0 }, // RF_RCV_PATH_2 - REFLECTED
    { RF_PORT_RCV_MODE_INCIDENT,       0.0,        0.0, RF_PORT_GAIN_OFF, RF_PORT_GAIN_ON,   0.0 }, // RF_RCV_PATH_3 - INCIDENT
    { RF_PORT_RCV_MODE_INCIDENT,       4.0,        0.0, RF_PORT_GAIN_OFF, RF_PORT_GAIN_ON,   0.0 }, // RF_RCV_PATH_4 - VECTOR INCIDENT
    { RF_PORT_RCV_MODE_INCIDENT,       4.0,       16.0, RF_PORT_GAIN_OFF, RF_PORT_GAIN_ON,   0.0 }, // RF_RCV_PATH_5 - VECTOR INCIDENT
    { RF_PORT_RCV_MODE_INCIDENT,       4.0,       16.0, RF_PORT_GAIN_OFF, RF_PORT_GAIN_OFF,  0.0 }, // RF_RCV_PATH_6 - VECTOR INCIDENT
    { RF_PORT_RCV_MODE_INCIDENT,       4.0,       16.0, RF_PORT_GAIN_OFF, RF_PORT_GAIN_OFF, 18.0 }, // RF_RCV_PATH_7 - VECTOR INCIDENT
    { RF_PORT_RCV_MODE_REFLECTED_SRC,  4.0,        0.0, RF_PORT_GAIN_OFF, RF_PORT_GAIN_ON,   0.0 }, // RF_RCV_PATH_8 - VECTOR REFLECTED
    { RF_PORT_RCV_MODE_REFLECTED_SRC,  4.0,       16.0, RF_PORT_GAIN_OFF, RF_PORT_GAIN_ON,   0.0 }, // RF_RCV_PATH_9 - VECTOR REFLECTED
    { RF_PORT_RCV_MODE_REFLECTED_SRC,  4.0,       16.0, RF_PORT_GAIN_OFF, RF_PORT_GAIN_OFF,  0.0 }, // RF_RCV_PATH_10 - VECTOR REFLECTED
    { RF_PORT_RCV_MODE_REFLECTED_SRC,  4.0,       16.0, RF_PORT_GAIN_OFF, RF_PORT_GAIN_OFF, 18.0 }, // RF_RCV_PATH_11 - VECTOR REFLECTED
  };
#elif 0 // Dave's backup - use IF DSA for vector

//Note: DSAs with values of -1 are ignored in the setup. This was added to avoid conflicts in some setups like
//incident mode where both the source and measure want to use the same DUT DSA
  RAVEN_MSR_FACTORS all_factors[] = 
  { 
    // RF_PORT_RCV_MODE,            DUT dsa, dsa_vector,    port_gain,         rcv_gain,  dsa_if
    { RF_PORT_RCV_MODE_SCALAR,          0.0,       31.5, RF_PORT_GAIN_ON,         RF_PORT_GAIN_ON,   0.0 }, // RF_RCV_PATH_1 - SCALAR LOWEST LEVEL
    { RF_PORT_RCV_MODE_SCALAR,          0.0,       31.5, RF_PORT_GAIN_ON,         RF_PORT_GAIN_OFF,  0.0 }, // RF_RCV_PATH_2 - SCALAR LOW LEVEL
    { RF_PORT_RCV_MODE_SCALAR,          0.0,       31.5, RF_PORT_GAIN_OFF,        RF_PORT_GAIN_OFF,  0.0 }, // RF_RCV_PATH_3 - SCALAR MID LEVEL
    { RF_PORT_RCV_MODE_SCALAR,         16.0,       31.5, RF_PORT_GAIN_OFF,        RF_PORT_GAIN_OFF,  0.0 }, // RF_RCV_PATH_4 - SCALAR HIGH LEVEL
    { RF_PORT_RCV_MODE_SCALAR,         30.0,       31.5, RF_PORT_GAIN_OFF,        RF_PORT_GAIN_OFF,  0.0 }, // RF_RCV_PATH_5 - SCALAR HIGHEST LEVEL 
    
    { RF_PORT_RCV_MODE_REFLECTED_TERM, 31.5,       30.0, RF_PORT_GAIN_TERMINATED, RF_PORT_GAIN_OFF,  0.0 }, // RF_RCV_PATH_6 - REFLECTED HI LEVEL
    
    { RF_PORT_RCV_MODE_INCIDENT,       -1.0,        0.0, RF_PORT_GAIN_TERMINATED, RF_PORT_GAIN_ON,   0.0 }, // RF_RCV_PATH_7 - INCIDENT LO LEVEL
    { RF_PORT_RCV_MODE_INCIDENT,       -1.0,       16.0, RF_PORT_GAIN_TERMINATED, RF_PORT_GAIN_ON,   0.0 }, // RF_RCV_PATH_8 - INCIDENT MID LEVEL
    { RF_PORT_RCV_MODE_INCIDENT,       -1.0,       16.0, RF_PORT_GAIN_TERMINATED, RF_PORT_GAIN_OFF,  0.0 }, // RF_RCV_PATH_9 - INCIDENT HI LEVEL
    
    { RF_PORT_RCV_MODE_INCIDENT,       -1.0,        0.0, RF_PORT_GAIN_TERMINATED, RF_PORT_GAIN_ON,   0.0 }, // RF_RCV_PATH_10 - VECTOR INCIDENT
    { RF_PORT_RCV_MODE_INCIDENT,       -1.0,        4.0, RF_PORT_GAIN_TERMINATED, RF_PORT_GAIN_ON,  16.0 }, // RF_RCV_PATH_11 - VECTOR INCIDENT
    { RF_PORT_RCV_MODE_INCIDENT,       -1.0,        4.0, RF_PORT_GAIN_TERMINATED, RF_PORT_GAIN_ON,  31.0 }, // RF_RCV_PATH_12 - VECTOR INCIDENT
    { RF_PORT_RCV_MODE_INCIDENT,       -1.0,        4.0, RF_PORT_GAIN_TERMINATED, RF_PORT_GAIN_OFF, 31.0 }, // RF_RCV_PATH_13 - VECTOR INCIDENT
    
    { RF_PORT_RCV_MODE_REFLECTED_SRC,  -1.0,        0.0, RF_PORT_GAIN_TERMINATED, RF_PORT_GAIN_ON,   0.0 }, // RF_RCV_PATH_14 - VECTOR REFLECTED
    { RF_PORT_RCV_MODE_REFLECTED_SRC,  -1.0,        4.0, RF_PORT_GAIN_TERMINATED, RF_PORT_GAIN_ON,  16.0 }, // RF_RCV_PATH_15 - VECTOR REFLECTED
    { RF_PORT_RCV_MODE_REFLECTED_SRC,  -1.0,        4.0, RF_PORT_GAIN_TERMINATED, RF_PORT_GAIN_ON , 31.0 }, // RF_RCV_PATH_16 - VECTOR REFLECTED
    { RF_PORT_RCV_MODE_REFLECTED_SRC,  -1.0,        4.0, RF_PORT_GAIN_TERMINATED, RF_PORT_GAIN_OFF, 31.0 }, // RF_RCV_PATH_17 - VECTOR REFLECTED

  };
#elif 1 // JOAO's NEW TABLE
  RAVEN_MSR_FACTORS all_factors[] = 
  { 

    // RF_PORT_RCV_MODE,            DUT dsa, dsa_vector,    port_gain,         rcv_gain,  dsa_if
    { RF_PORT_RCV_MODE_SCALAR,          0.0,       31.5, RF_PORT_GAIN_ON,         RF_PORT_GAIN_ON,   0.0 }, // RF_RCV_PATH_1 - SCALAR LOWEST LEVEL
    { RF_PORT_RCV_MODE_SCALAR,          0.0,       31.5, RF_PORT_GAIN_ON,         RF_PORT_GAIN_OFF,  0.0 }, // RF_RCV_PATH_2 - SCALAR LOW LEVEL
    { RF_PORT_RCV_MODE_SCALAR,          0.0,       31.5, RF_PORT_GAIN_OFF,        RF_PORT_GAIN_OFF,  0.0 }, // RF_RCV_PATH_3 - SCALAR MID LEVEL
    { RF_PORT_RCV_MODE_SCALAR,         16.0,       31.5, RF_PORT_GAIN_OFF,        RF_PORT_GAIN_OFF,  0.0 }, // RF_RCV_PATH_4 - SCALAR HIGH LEVEL
    { RF_PORT_RCV_MODE_SCALAR,         30.0,       31.5, RF_PORT_GAIN_OFF,        RF_PORT_GAIN_OFF,  0.0 }, // RF_RCV_PATH_5 - SCALAR HIGHEST LEVEL 
    
    { RF_PORT_RCV_MODE_REFLECTED_TERM, 31.5,       30.0, RF_PORT_GAIN_TERMINATED, RF_PORT_GAIN_OFF,  0.0 }, // RF_RCV_PATH_6 - REFLECTED HI LEVEL
    
    { RF_PORT_RCV_MODE_INCIDENT,       -1.0,        0.0, RF_PORT_GAIN_TERMINATED, RF_PORT_GAIN_ON,   0.0 }, // RF_RCV_PATH_7 - INCIDENT LO LEVEL
    { RF_PORT_RCV_MODE_INCIDENT,       -1.0,       16.0, RF_PORT_GAIN_TERMINATED, RF_PORT_GAIN_ON,   0.0 }, // RF_RCV_PATH_8 - INCIDENT MID LEVEL
    { RF_PORT_RCV_MODE_INCIDENT,       -1.0,       16.0, RF_PORT_GAIN_TERMINATED, RF_PORT_GAIN_OFF,  0.0 }, // RF_RCV_PATH_9 - INCIDENT HI LEVEL
    
    { RF_PORT_RCV_MODE_INCIDENT,       -1.0,        0.0, RF_PORT_GAIN_TERMINATED, RF_PORT_GAIN_ON,   0.0 }, // RF_RCV_PATH_10 - VECTOR INCIDENT
    { RF_PORT_RCV_MODE_INCIDENT,       -1.0,       16.0, RF_PORT_GAIN_TERMINATED, RF_PORT_GAIN_ON,   0.0 }, // RF_RCV_PATH_11 - VECTOR INCIDENT
    { RF_PORT_RCV_MODE_INCIDENT,       -1.0,       16.0, RF_PORT_GAIN_TERMINATED, RF_PORT_GAIN_OFF,  0.0 }, // RF_RCV_PATH_12 - VECTOR INCIDENT
    { RF_PORT_RCV_MODE_INCIDENT,       -1.0,       16.0, RF_PORT_GAIN_TERMINATED, RF_PORT_GAIN_OFF, 25.0 }, // RF_RCV_PATH_13 - VECTOR INCIDENT
    
    { RF_PORT_RCV_MODE_REFLECTED_SRC,  -1.0,        0.0, RF_PORT_GAIN_TERMINATED, RF_PORT_GAIN_ON,   0.0 }, // RF_RCV_PATH_14 - VECTOR REFLECTED
    { RF_PORT_RCV_MODE_REFLECTED_SRC,  -1.0,       16.0, RF_PORT_GAIN_TERMINATED, RF_PORT_GAIN_ON,   0.0 }, // RF_RCV_PATH_15 - VECTOR REFLECTED
    { RF_PORT_RCV_MODE_REFLECTED_SRC,  -1.0,       16.0, RF_PORT_GAIN_TERMINATED, RF_PORT_GAIN_OFF,  0.0 }, // RF_RCV_PATH_16 - VECTOR REFLECTED
    { RF_PORT_RCV_MODE_REFLECTED_SRC,  -1.0,       16.0, RF_PORT_GAIN_TERMINATED, RF_PORT_GAIN_OFF, 25.0 }, // RF_RCV_PATH_17 - VECTOR REFLECTED

  };
#endif

  // get factors for path
  RAVEN_MSR_FACTORS factors = all_factors[path-RF_RCV_PATH_1];

  // return factors for path
  return factors;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_DATA::GetMeasureMaxLevel()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns measure maximum level based on path and frequency
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
double RAVEN_DATA::GetMeasureMaxLevel(const RF_RCV_PATH path, const double frequency, const bool useDetector, const bool highLinearity)
{
    
    double max_level = -45.0;

    
    //Updates from Jim's table
    
   double scalarMaxLevels[] = {-58, -40, -20, -5, 11};
   
   double scalarMaxLevelsHighSNR[] = {-53, -35, -15, 0, 16};
   
    if (path <= RF_RCV_PATH_5) //scalar
    {
    
        if (highLinearity)
            max_level = scalarMaxLevels[path - RF_RCV_PATH_1];
        else
            max_level = scalarMaxLevelsHighSNR[path - RF_RCV_PATH_1];
    
    }
    else if (path == RF_RCV_PATH_6) //High Power Reflect
    {
    
        max_level = 23;
    
    }
    else if (path <= RF_RCV_PATH_9) //incident
    {
        double incidentMaxLevels[] = {-45, -30, 7};
        
        max_level = incidentMaxLevels[path - RF_RCV_PATH_7];
        
    
    }
    else if (path <= RF_RCV_PATH_13) //Vector Incident
    {
        double incidentMaxLevelsVector[] = {-55, -40, -18, 7};//{-42, -24, -10, 7};//{-49, -40, -20, 7};//{-42, -26, -10, 7};//{-45, -30, -10, 7};//{-55, -40, -20, 7};
        
        max_level = incidentMaxLevelsVector[path - RF_RCV_PATH_10];
    
    }
    else if (path <= RF_RCV_PATH_17) //Vector Reflected
    {
        double reflectedMaxLevelsVector[] = {-55, -40, -18, 7};//{-42, -24, -10, 7};//{-49, -40, -20, 7};//{-42, -26, -10, 7};//{-45, -30, -10, 7};//{-55, -40, -20, 7};
        
        
        max_level = reflectedMaxLevelsVector[path - RF_RCV_PATH_14];
    }
    
    
    return max_level;
    
   /*   TO FIX - DENNY
   
       // algorithm variables and parameters
    double f1 = 10.7e9;
    double f2 = 14.75e9;
    double nom_path_gain_f1 = 50.0; // dummy value
    double nom_path_gain_f2 = 50.0; // dummy value
    double nom_dig_input_level = 4.0;
    double nom_IFDSA_max_atten = 26.0;
    double nom_det_meas_level_relative_to_dig_meas_level = -4.0;
    double meas_level_limit = 7.0;
   
    // RF Path Gain characterization data
    if (path==RF_RCV_PATH_12) // Scalar Hi Level 
    {
        nom_path_gain_f1 = 35.0; 
        nom_path_gain_f2 = 32.0; 
    }
    else if( path==RF_RCV_PATH_1 )
    { // Scalar Mid Level 
        nom_path_gain_f1 = 52.0; 
        nom_path_gain_f2 = 52.0; 
    }
    else if(path==RF_RCV_PATH_13) // Scalar Lo Level 
    {
        nom_path_gain_f1 = 72.0;  
        nom_path_gain_f2 = 72.0;  
    }
    else if(path==RF_RCV_PATH_14) // Incident Hi Level
    {
        nom_path_gain_f1 = 11.0; 
        nom_path_gain_f2 = 10.0; 
    }    
    else if(path==RF_RCV_PATH_3) // Incident Lo Level 
    {
        nom_path_gain_f1 = 45.0; 
        nom_path_gain_f2 = 44.0; 
    }
    else if(path==RF_RCV_PATH_2) // Reflected Hi Level 
    {
        nom_path_gain_f1 = +6;
        nom_path_gain_f2 = +6;
    }

    // linear interpolate gain between f1 and f2 
    double nom_path_gain_f = nom_path_gain_f1 + (frequency-f1)/(f2-f1)*(nom_path_gain_f2-nom_path_gain_f1);

    // add the nominal max IF DSA attenuation to set the digitizer input to +4dBm
    double max_meas_level_f = nom_dig_input_level - nom_path_gain_f + nom_IFDSA_max_atten;

    // when using the detector the input level is 4dB less
    if(useDetector)
    {
        max_meas_level_f += nom_det_meas_level_relative_to_dig_meas_level;
    }

    // limit to +7dBm
    if( max_meas_level_f > meas_level_limit)
    {
        max_meas_level_f = meas_level_limit;

  // return max level
  return max_meas_level_f;*/
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_DATA::GetFilterFrequencyLimits()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns min/max frequencies for filetr/diplexer combination
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//void RAVEN_DATA::GetFilterFrequencyLimits(const RF_PORT_FILTER filter, double& min_frequency, double& max_frequency)
//{
//		// calculate min frequency
//		min_frequency = 0e3;

//		// calculate max frequency
//		double frequency[] = { 1e9, 180e6, 45e6 }; 
//		max_frequency = frequency[filter-RF_PORT_FILTER_BYPASS];
//}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_DATA::GetRcvFilter()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
RF_PORT_FILTER RAVEN_DATA::GetRcvFilter(const double frequency)
{
	// select filter based on frequency
	/*const double filter_frequency[] = { 180e6, 45e6, 0.0 };
	RF_PORT_FILTER filter;
	for (filter = RF_PORT_FILTER_HP_180MHZ; filter <= RF_PORT_FILTER_LP_45MHZ; ++filter)
		if (frequency > filter_frequency[filter-RF_PORT_FILTER_HP_180MHZ])
			break;*/
    RF_PORT_FILTER filter = RF_PORT_FILTER_BYPASS;
    if(frequency <= 45e6 && frequency >= 0) filter = RF_PORT_FILTER_LP_45MHZ;
    else if(frequency > 45e6 && frequency <= 200e6) filter = RF_PORT_FILTER_BYPASS; //RF_PORT_FILTER_HP_180MHZ; TODO: Don't understand, but Bypass makes FilterCombo3 Pass
    else if(frequency > 200e6 && frequency <= 800e6) filter = RF_PORT_FILTER_BYPASS;
    return filter;                                       
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_DATA::IFDIGPath()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
int RAVEN_DATA::IFDIGPath(const double filter, const double diplexer) 
{
  return (filter > RAVEN_DIG_THRU_PATH_LIMIT && diplexer > RAVEN_DIG_THRU_PATH_LIMIT ? 1 : 0); 
}
