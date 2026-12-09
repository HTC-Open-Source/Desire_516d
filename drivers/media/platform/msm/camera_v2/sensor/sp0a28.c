/* Copyright (c) 2011-2013, The Linux Foundation. All rights reserved.
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License version 2 and
 * only version 2 as published by the Free Software Foundation.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 */
#include "msm_sensor.h"
#include "msm_cci.h"
#include "msm_camera_io_util.h"

#define CONFIG_MSMB_CAMERA_DEBUG
#define SP0A28_P0_0xdd	0x88
#define SP0A28_P0_0xde	0x9c//0xa8 //80

 

//sharpness                         

#define SP0A28_P1_0xe8         0x28 //0x10//10//;sharp_fac_pos_outdoor

#define SP0A28_P1_0xec         0x28 //0x20//20//;sharp_fac_neg_outdoor

#define SP0A28_P1_0xe9         0x20 //0x0a//0a//;sharp_fac_pos_nr

#define SP0A28_P1_0xed         0x20 //0x20//20//;sharp_fac_neg_nr

#define SP0A28_P1_0xea         0x14//0x20 //0x08//08//;sharp_fac_pos_dummy

#define SP0A28_P1_0xef          0x14//0x20 //0x18//18//;sharp_fac_neg_dummy

#define SP0A28_P1_0xeb         0x0d//0x14 //0x08//08//;sharp_fac_pos_low

#define SP0A28_P1_0xf0          0x0d//0x14 //0x08//18//;sharp_fac_neg_low

 

//saturation

#define SP0A28_P0_0xd3	0x70
#define SP0A28_P0_0xd4	0x80
#define SP0A28_P0_0xd6  0x50//0x60
#define SP0A28_P0_0xd7  0x48//0x50

#define SP0A28_P0_0xd8	0x68
#define SP0A28_P0_0xd9	0x7e
#define SP0A28_P0_0xda   0x40//0x48
#define SP0A28_P0_0xdb   0x40

                               

//Ae target

#define SP0A28_P0_0xf7   0x85//0x80

#define SP0A28_P0_0xf8   0x7b//0x78

#define SP0A28_P0_0xf9	0x85//0x78
#define SP0A28_P0_0xfa	0x7b//0x70

#undef CDBG
#ifdef CONFIG_MSMB_CAMERA_DEBUG
#define CDBG(fmt, args...) pr_err(fmt, ##args)
#else
#define CDBG(fmt, args...) do { } while (0)
#endif

#define SP0a28_SENSOR_NAME "sp0a28"
DEFINE_MSM_MUTEX(sp0a28_mut);

static struct msm_sensor_ctrl_t sp0a28_s_ctrl;

static struct msm_sensor_power_setting sp0a28_power_setting[] = {
	{
		.seq_type = SENSOR_VREG,
		.seq_val = CAM_VANA,
		.config_val = 0,
		.delay = 5,
	},
	{
		.seq_type = SENSOR_VREG,
		.seq_val = CAM_VIO,
		.config_val = 0,
		.delay = 5,
	},
	{
		.seq_type = SENSOR_VREG,
		.seq_val = CAM_VDIG,
		.config_val = 0,
		.delay = 5,
	},


	{
		.seq_type = SENSOR_CLK,
		.seq_val = SENSOR_CAM_MCLK,
		.config_val = 24000000,
		.delay = 10,
	},

	{
		.seq_type = SENSOR_GPIO,
		.seq_val = SENSOR_GPIO_STANDBY,
		.config_val = GPIO_OUT_LOW,
		.delay = 10,
	},


	{
		.seq_type = SENSOR_GPIO,
		.seq_val = SENSOR_GPIO_STANDBY,
		.config_val = GPIO_OUT_HIGH,
		.delay = 10,
	},


	{
		.seq_type = SENSOR_GPIO,
		.seq_val = SENSOR_GPIO_STANDBY,
		.config_val = GPIO_OUT_LOW,
		.delay = 10,
	},





	{
		.seq_type = SENSOR_I2C_MUX,
		.seq_val = 0,
		.config_val = 0,
		.delay = 0,
	}, 
};

static struct msm_camera_i2c_reg_conf sp0a28_start_settings[] = {
	{0xfd, 0x00},
	{0x0e, 0x00},
	{0x2f, 0x01},
	{0x36, 0x00},	
	{0xfd, 0x00},
};

static struct msm_camera_i2c_reg_conf sp0a28_stop_settings[] = {
	{0xfd, 0x00},
	{0x2f, 0x00},		
	{0x0e, 0x01},
	{0x36, 0x20},
	{0xfd, 0x00},
 
};

 

static struct msm_camera_i2c_reg_conf sp0a28_recommend_settings[] = {
			{0xfd,0x01},
			{0x7c,0x6c},
			{0x71,0x02},
			{0xfd,0x00},
			{0x1C,0x00},
			{0x32,0x00},
			{0x0e,0x00},
			{0x0f,0x40},
			{0x10,0x40},
			{0x11,0x10},
			{0x12,0xa0},
			{0x13,0xf0},
			{0x14,0x30},
			{0x15,0x00},
			{0x16,0x08},
			{0x1A,0x37},
			{0x1B,0x17},
			{0x1C,0x2f},
			{0x1d,0x00},
			{0x1E,0x57},
			{0x21,0x34},
			{0x22,0x12},
			{0x24,0x80},
			{0x25,0x02},
			{0x26,0x03},
			{0x27,0xeb},
			{0x28,0x5f},
			{0x2f,0x01},
			{0x5f,0x02},
			{0xfb,0x33},
			{0xf4,0x09},
			{0xe7,0x03},
			{0xe7,0x00},
			{0x65,0x10},
			{0x66,0x10},
			{0x67,0x10},
			{0x68,0x10},
			//50 Hz 24M 6-18fps 
			{0xfd,0x00},     
			{0x03,0x01},     
			{0x04,0x0e},     
			{0x05,0x00},     
			{0x06,0x00},     
			{0x09,0x01},     
			{0x0a,0xd9},     
			{0xf0,0x5a},     
			{0xf1,0x00},     
			{0xfd,0x01},     
			{0x90,0x10},     
			{0x92,0x01},     
			{0x98,0x5a},     
			{0x99,0x00},     
			{0x9a,0x01},     
			{0x9b,0x00},     
			{0xfd,0x01},     
			{0xce,0xa0},     
			{0xcf,0x05},     
			{0xd0,0xa0},     
			{0xd1,0x05},     
			{0xfd,0x00},  
			{0xfd,0x01},
			{0xc4,0x60},
			{0xc5,0x7f},
			{0xca,0x30},
			{0xcb,0x45},
			{0xcc,0x70},
			{0xcd,0x50},
			{0xfd,0x00},
			{0x45,0x00},
			{0x46,0x99},
			{0x79,0xff},
			{0x7a,0xff},
			{0x7b,0x10},
			{0x7c,0x10},
			{0xfd,0x01},
			{0x35,0x30},
			{0x36,0x24},
			{0x37,0x28},
			{0x38,0x28},
			{0x39,0x2e},
			{0x3a,0x22},
			{0x3b,0x26},
			{0x3c,0x28},
			{0x3d,0x30},
			{0x3e,0x24},
			{0x3f,0x28},
			{0x40,0x28},
			{0x41,0x10},
			{0x42,0x0a},
			{0x43,0x0a},
			{0x44,0x0a},
			{0x45,0x10},
			{0x46,0x08},
			{0x47,0x08},
			{0x48,0x08},
			{0x49,0x0e},
			{0x4a,0x0a},
			{0x4b,0x0a},
			{0x4c,0x0a},
			{0xfd,0x00},
			{0xa1,0x24},
			{0xa2,0x24},
			{0xa3,0x24},
			{0xa4,0xff},
			{0xfd,0x01},
			{0xde,0x0f},
			{0xfd,0x00},
			{0x57,0x12},
			{0x58,0x12},
			{0x56,0x14},
			{0x59,0x14},
			{0x89,0x10},
			{0x8a,0x10},
			{0x9c,0x14},
			{0x9d,0x14},
			{0x81,0xd0},
			{0x82,0x90},
			{0x83,0x64},
			{0x84,0x64},
			{0x85,0xd0},
			{0x86,0x90},
			{0x87,0x64},
			{0x88,0x64},
			{0x5a,0xff},
			{0x5b,0xb0},
			{0x5c,0x90},
			{0x5d,0x80},
			{0xa7,0xff},
			{0xa8,0xff},
			{0xa9,0xff},
			{0xaa,0xff},
			{0x9e,0x10},
			{0xfd,0x01},
			{0xe2,0x30},
			{0xe4,0xa0},
			{0xe5,0x08},
			{0xd3,0x10},
			{0xd7,0x08},
			{0xe6,0x08},
			{0xd4,0x15},
			{0xd8,0x0d},
			{0xe7,0x10},
			{0xd5,0x10},
			{0xd9,0x10},
			{0xd2,0x10},
			{0xd6,0x10},
			{0xda,0x10},
			{0xe8,0x28},
			{0xec,0x28},
			{0xe9,0x20},
			{0xed,0x20},
			{0xea,0x14},
			{0xef,0x14},
			{0xeb,0x0d},
			{0xf0,0x0d},
			{0xfd,0x01},
			{0xa0,0x99},
			{0xa1,0xf4},
			{0xa2,0xf4},
			{0xa3,0x00},
			{0xa4,0x99},
			{0xa5,0xe7},
			{0xa6,0x00},
			{0xa7,0xe7}, 
			{0xa8,0x99},
			{0xa9,0x3c},
			{0xaa,0x30},
			{0xab,0x0c},
			{0xfd,0x00},
			{0xfd,0x00},
			{0x8b,0x00},
			{0x8c,0x09},
			{0x8d,0x15},
			{0x8e,0x2a},
			{0x8f,0x4d},
			{0x90,0x69},
			{0x91,0x83},
			{0x92,0x97},
			{0x93,0xa7},
			{0x94,0xb6},
			{0x95,0xc2},
			{0x96,0xcc},
			{0x97,0xd6},
			{0x98,0xde},
			{0x99,0xe7},
			{0x9a,0xed},
			{0x9b,0xf4},
			{0xfd,0x01},
			{0x8d,0xfa},
			{0x8e,0xff},
			{0xfd,0x00},
			{0xfd,0x01}, 
			{0x20,0xd0},
			{0x21,0x60}, 
			{0x22,0xd8},
			{0x28,0xc4},
			{0x29,0x9e},
			{0x11,0x13},
			{0x12,0x13},
			{0x2e,0x13},
			{0x2f,0x13},
			{0x16,0x1c},
			{0x17,0x1a},
			{0x18,0x1a},
			{0x19,0x54},
			{0x1a,0xa5},
			{0x1b,0x9a},
			{0x2a,0xef},
			{0xfd,0x00},
			{0xe0,0x3a},
			{0xe1,0x2c},
			{0xe2,0x26},
			{0xe3,0x22},
			{0xe4,0x22},
			{0xe5,0x20},
			{0xe6,0x20},
			{0xe8,0x20},
			{0xe9,0x20},
			{0xea,0x20},
			{0xeb,0x1e},
			{0xf5,0x1e},
			{0xf6,0x1e},
			{0xfd,0x01},
			{0x94,0x70},
			{0x95,0x1e},
			{0x9c,0x70},
			{0x9d,0x1e},
			{0xfd,0x00},
			{0xed,0x8a},
			{0xf7,0x85},
			{0xf8,0x7b},
			{0xec,0x76},
			{0xef,0x8a},
			{0xf9,0x85},
			{0xfa,0x7b},
			{0xee,0x76},
			{0xfd,0x01},
			{0x30,0x40},
			{0x31,0x70},
			{0x32,0x20},
			{0x33,0xef},
			{0x34,0x02},
			{0x4d,0x40},
			{0x4e,0x2f},
			{0x4f,0x13},
			{0xfd,0x00},
			{0xbe,0x5a},
			{0xc0,0xff},
			{0xc1,0xff},
			{0xd3,0x70},
			{0xd4,0x80},
			{0xd6,0x50},
			{0xd7,0x48},
			{0xd8,0x68},
			{0xd9,0x7e},
			{0xda,0x40},
			{0xdb,0x40},
			{0xfd,0x00},
			{0xdc,0x00},
			{0xdd,0x88},
			{0xde,0x9c},
			{0xdf,0x80},
			{0xfd,0x00},
			{0xc2,0x08},
			{0xc3,0x08},
			{0xc4,0x08},
			{0xc5,0x10},
			{0xc6,0x80},
			{0xc7,0x80},
			{0xc8,0x80},
			{0xc9,0x80},
			{0xfd,0x00},
			{0xb2,0x0c},
			{0xb3,0x1f},
			{0xb4,0x30},
			{0xb5,0x45},
			{0xfd,0x00},
			{0x32,0x0d},
			{0x31,0x10},
			{0x34,0x7e},
			{0x33,0xff},
			{0x35,0x40},
			{0xfd, 0x00},
};

/****************************************2014-1-17 sp miao add_table START****************************************************************/

static struct msm_camera_i2c_reg_conf sp0a28_reg_saturation[11][10] = {
	{
		//Saturation level 0
		{0xfd, 0x00}, 
		{0xd3, SP0A28_P0_0xd3 - 0x3c},
		{0xd4, SP0A28_P0_0xd4 - 0x3c},
		{0xd6, SP0A28_P0_0xd6 - 0x3c},
		{0xd7, SP0A28_P0_0xd7 - 0x3c},
		{0xd8, SP0A28_P0_0xd8 - 0x3c},
		{0xd9, SP0A28_P0_0xd9 - 0x3c},
		{0xda, SP0A28_P0_0xda - 0x3c},
		{0xdb, SP0A28_P0_0xdb - 0x3c},
		{0xfd, 0x00},
	}, /* SATURATION LEVEL0*/

	{
			//Saturation level 1
		{0xfd, 0x00},
		{0xd3, SP0A28_P0_0xd3 - 0x38},
		{0xd4, SP0A28_P0_0xd4 - 0x38},
		{0xd6, SP0A28_P0_0xd6 - 0x38},
		{0xd7, SP0A28_P0_0xd7 - 0x38},
		{0xd8, SP0A28_P0_0xd8 - 0x38},
		{0xd9, SP0A28_P0_0xd9 - 0x38},
		{0xda, SP0A28_P0_0xda - 0x38}, 
		{0xdb, SP0A28_P0_0xdb - 0x38},
		{0xfd, 0x00},
	}, /* SATURATION LEVEL1*/

	{
				//Saturation level 2
		{0xfd, 0x00},
		{0xd3, SP0A28_P0_0xd3},
		{0xd4, SP0A28_P0_0xd4 - 0x30},
		{0xd6, SP0A28_P0_0xd6 - 0x30},
		{0xd7, SP0A28_P0_0xd7 - 0x30},
		{0xd8, SP0A28_P0_0xd8 - 0x30},
		{0xd9, SP0A28_P0_0xd9 - 0x30},
		{0xda, SP0A28_P0_0xda - 0x30},
		{0xdb, SP0A28_P0_0xdb - 0x30},
		{0xfd, 0x00},
	}, /* SATURATION LEVEL2*/

	{
	//Saturation level 3
		{0xfd, 0x00},
		{0xd3, SP0A28_P0_0xd3 - 0x20},
		{0xd4, SP0A28_P0_0xd4 - 0x20},
		{0xd6, SP0A28_P0_0xd6 - 0x20},
		{0xd7, SP0A28_P0_0xd7 - 0x20},
		{0xd8, SP0A28_P0_0xd8 - 0x20},
		{0xd9, SP0A28_P0_0xd9 - 0x20},
		{0xda, SP0A28_P0_0xda - 0x20},
		{0xdb, SP0A28_P0_0xdb - 0x20},
		{0xfd, 0x00},
	}, /* SATURATION LEVEL3*/

	{
			//Saturation level 4
		{0xfd, 0x00},
		{0xd3, SP0A28_P0_0xd3 - 0x10},
		{0xd4, SP0A28_P0_0xd4 - 0x10},
		{0xd6, SP0A28_P0_0xd6 - 0x10},
		{0xd7, SP0A28_P0_0xd7 - 0x10},
		{0xd8, SP0A28_P0_0xd8 - 0x10},
		{0xd9, SP0A28_P0_0xd9 - 0x10},
		{0xda, SP0A28_P0_0xda - 0x10},
		{0xdb, SP0A28_P0_0xdb - 0x10},
		{0xfd, 0x00},
	}, /* SATURATION LEVEL4*/

	{
			//Saturation level 5 (default)
		{0xfd, 0x00},
		{0xd3, SP0A28_P0_0xd3},
		{0xd4, SP0A28_P0_0xd4},
		{0xd6, SP0A28_P0_0xd6},
		{0xd7, SP0A28_P0_0xd7},
		{0xd8, SP0A28_P0_0xd8},
		{0xd9, SP0A28_P0_0xd9},
		{0xda, SP0A28_P0_0xda},
		{0xdb, SP0A28_P0_0xdb},
		{0xfd, 0x00},
	}, /* SATURATION LEVEL5*/

	{
		//Saturation level 6
		{0xfd, 0x00},
		{0xd3, SP0A28_P0_0xd3 + 0x10},
		{0xd4, SP0A28_P0_0xd4 + 0x10},
		{0xd6, SP0A28_P0_0xd6 + 0x10},
		{0xd7, SP0A28_P0_0xd7 + 0x10},
		{0xd8, SP0A28_P0_0xd8 + 0x10},
		{0xd9, SP0A28_P0_0xd9 + 0x10},
		{0xda, SP0A28_P0_0xda + 0x10},
		{0xdb, SP0A28_P0_0xdb + 0x10},
		{0xfd, 0x00},
	}, /* SATURATION LEVEL6*/

	{
		//Saturation level 7
		{0xfd, 0x00},
		{0xd3, SP0A28_P0_0xd3 + 0x20},
		{0xd4, SP0A28_P0_0xd4 + 0x20},
		{0xd6, SP0A28_P0_0xd6 + 0x20},
		{0xd7, SP0A28_P0_0xd7 + 0x20},
		{0xd8, SP0A28_P0_0xd8 + 0x20},
		{0xd9, SP0A28_P0_0xd9 + 0x20},
		{0xda, SP0A28_P0_0xda + 0x20},
		{0xdb, SP0A28_P0_0xdb + 0x20},
		{0xfd, 0x00},
	}, /* SATURATION LEVEL7*/

	{
		//Saturation level 8
		{0xfd, 0x00},
		{0xd3, SP0A28_P0_0xd3 + 0x30},
		{0xd4, SP0A28_P0_0xd4 + 0x30},
		{0xd6, SP0A28_P0_0xd6 + 0x30},
		{0xd7, SP0A28_P0_0xd7 + 0x30},
		{0xd8, SP0A28_P0_0xd8 + 0x30},
		{0xd9, SP0A28_P0_0xd9 + 0x30},
		{0xda, SP0A28_P0_0xda + 0x30},
		{0xdb, SP0A28_P0_0xdb + 0x30},
		{0xfd, 0x00},
	}, /* SATURATION LEVEL8*/

	{
		//Saturation level 9
		{0xfd, 0x00},
		{0xd3, SP0A28_P0_0xd3 + 0x40},
		{0xd4, SP0A28_P0_0xd4 + 0x40},
		{0xd6, SP0A28_P0_0xd6 + 0x40},
		{0xd7, SP0A28_P0_0xd7 + 0x40},
		{0xd8, SP0A28_P0_0xd8 + 0x40},
		{0xd9, SP0A28_P0_0xd9 + 0x40},
		{0xda, SP0A28_P0_0xda + 0x40},
		{0xdb, SP0A28_P0_0xdb + 0x40},
		{0xfd, 0x00},
	}, /* SATURATION LEVEL9*/

	{
			//Saturation level 10
		{0xfd, 0x00},
		{0xd3, SP0A28_P0_0xd3 + 0x50},
		{0xd4, SP0A28_P0_0xd4 + 0x50},
		{0xd6, SP0A28_P0_0xd6 + 0x50},
		{0xd7, SP0A28_P0_0xd7 + 0x50},
		{0xd8, SP0A28_P0_0xd8 + 0x50},
		{0xd9, SP0A28_P0_0xd9 + 0x50},
		{0xda, SP0A28_P0_0xda + 0x50},
		{0xdb, SP0A28_P0_0xdb + 0x50},
		{0xfd, 0x00},
	}, /* SATURATION LEVEL10*/
};

static struct msm_camera_i2c_reg_conf sp0a28_reg_contrast[11][4] = {
	{
		//standard curve   3.0
		//Contrast -5
		{0xfd, 0x00},
		{0xdd, SP0A28_P0_0xdd - 0x28},
		{0xde, SP0A28_P0_0xde - 0x28},
		{0xfd, 0x00},
	}, /* CONTRAST L0*/
	{
		//standard curve   3.5
		//Contrast -4
		{0xfd, 0x00},
		{0xdd, SP0A28_P0_0xdd - 0x20},
		{0xde, SP0A28_P0_0xde - 0x20},
		{0xfd, 0x00},
	}, /* CONTRAST L1*/
	{
		//standard curve   4.0
		//Contrast -3
		{0xfd, 0x00},
		{0xdd, SP0A28_P0_0xdd - 0x18},
		{0xde, SP0A28_P0_0xde - 0x18},
		{0xfd, 0x00},
	}, /* CONTRAST L2*/
	{
		//standard curve   4.5
		//Contrast -2
		{0xfd, 0x00},
		{0xdd, SP0A28_P0_0xdd - 0x10},
		{0xde, SP0A28_P0_0xde - 0x10},
		{0xfd, 0x00},
	}, /* CONTRAST L3*/
	{
		//standard curve   5.0
		//Contrast -1
		{0xfd, 0x00},
		{0xdd, SP0A28_P0_0xdd - 0x08},
		{0xde, SP0A28_P0_0xde - 0x08},
		{0xfd, 0x00},
	}, /* CONTRAST L4*/
	{
		//default
		{0xfd, 0x00},
		{0xdd, SP0A28_P0_0xdd},
		{0xde, SP0A28_P0_0xde},
		{0xfd, 0x00},
	}, /* CONTRAST L5*/
	{
		//standard curve   6.0
		//Contrast 1
		{0xfd, 0x00},
		{0xdd, SP0A28_P0_0xdd + 0x08},
		{0xde, SP0A28_P0_0xde + 0x08},
	}, /* CONTRAST L6*/
	{
		//standard curve   6.5
		//Contrast 2
		{0xfd, 0x00},
		{0xdd, SP0A28_P0_0xdd + 0x10},
		{0xde, SP0A28_P0_0xde + 0x10},
		{0xfd, 0x00},
	}, /* CONTRAST L7*/
	{
		//standard curve   7.0
		//Contrast 3
		{0xfd, 0x00},
		{0xdd, SP0A28_P0_0xdd + 0x18},
		{0xde, SP0A28_P0_0xde + 0x18},
		{0xfd, 0x00},
	}, /* CONTRAST L8*/
	{
		//standard curve   7.5
		//Contrast 4
		{0xfd, 0x00},
		{0xdd, SP0A28_P0_0xdd + 0x20},
		{0xde, SP0A28_P0_0xde + 0x20},
		{0xfd, 0x00},
	}, /* CONTRAST L9*/
	{
		//standard curve   8.0
		//Contrast 5
		{0xfd, 0x00},
		{0xdd, SP0A28_P0_0xdd + 0x28},
		{0xde, SP0A28_P0_0xde + 0x28},
		{0xfd, 0x00},
	},/* CONTRAST L10*/
};

static struct msm_camera_i2c_reg_conf sp0a28_reg_sharpness[7][10] = {
	{
		//Sharpness 0
		{0xfd, 0x01},
		{0xe8, SP0A28_P1_0xe8 - 0x0c},
		{0xec, SP0A28_P1_0xec - 0x0c},
		{0xe9, SP0A28_P1_0xe9 - 0x0c},
		{0xed, SP0A28_P1_0xed - 0x0c},
		{0xea, SP0A28_P1_0xea - 0x0c},
		{0xef, SP0A28_P1_0xef - 0x0c},
		{0xeb, SP0A28_P1_0xeb - 0x0c},
		{0xf0, SP0A28_P1_0xf0 - 0x0c},
		{0xfd, 0x00},
	}, /* SHARPNESS LEVEL 0*/
	{
		//Sharpness 1
		{0xfd, 0x01},
		{0xe8, SP0A28_P1_0xe8 - 0x08},
		{0xec, SP0A28_P1_0xec - 0x08},
		{0xe9, SP0A28_P1_0xe9 - 0x08},
		{0xed, SP0A28_P1_0xed - 0x08},
		{0xea, SP0A28_P1_0xea - 0x08},
		{0xef, SP0A28_P1_0xef - 0x08},
		{0xeb, SP0A28_P1_0xeb - 0x08},
		{0xf0, SP0A28_P1_0xf0 - 0x08},
		{0xfd, 0x00},
	}, /* SHARPNESS LEVEL 1*/
	{
		//Sharpness 2
		{0xfd, 0x01},
		{0xe8, SP0A28_P1_0xe8 - 0x04},
		{0xec, SP0A28_P1_0xec - 0x04},
		{0xe9, SP0A28_P1_0xe9 - 0x04},
		{0xed, SP0A28_P1_0xed - 0x04},
		{0xea, SP0A28_P1_0xea - 0x04},
		{0xef, SP0A28_P1_0xef - 0x04},
		{0xeb, SP0A28_P1_0xeb - 0x04},
		{0xf0, SP0A28_P1_0xf0 - 0x04},
		{0xfd, 0x00},
	}, /* SHARPNESS LEVEL 2*/
	{
		         //Sharpness Auto (Default)
		{0xfd, 0x01},
		{0xe8, SP0A28_P1_0xe8},
		{0xec, SP0A28_P1_0xec},
		{0xe9, SP0A28_P1_0xe9},
		{0xed, SP0A28_P1_0xed},
		{0xea, SP0A28_P1_0xea},
		{0xef, SP0A28_P1_0xef},
		{0xeb, SP0A28_P1_0xeb},
		{0xf0, SP0A28_P1_0xf0},    
		{0xfd, 0x00},
	}, /* SHARPNESS LEVEL 3*/
	{
		//Sharpness 4
		{0xfd, 0x01},
		{0xe8, SP0A28_P1_0xe8 + 0x08},
		{0xec, SP0A28_P1_0xec + 0x08},
		{0xe9, SP0A28_P1_0xe9 + 0x08},
		{0xed, SP0A28_P1_0xed + 0x08},
		{0xea, SP0A28_P1_0xea + 0x08},
		{0xef, SP0A28_P1_0xef + 0x08},
		{0xeb, SP0A28_P1_0xeb + 0x08},
		{0xf0, SP0A28_P1_0xf0 + 0x08},
		{0xfd, 0x00},
	}, /* SHARPNESS LEVEL 4*/
	{
		//Sharpness 5
		{0xfd, 0x01},
		{0xe8, SP0A28_P1_0xe8 + 0x10},
		{0xec, SP0A28_P1_0xec + 0x10},
		{0xe9, SP0A28_P1_0xe9 + 0x10},
		{0xed, SP0A28_P1_0xed + 0x10},
		{0xea, SP0A28_P1_0xea + 0x10},
		{0xef, SP0A28_P1_0xef + 0x10},
		{0xeb, SP0A28_P1_0xeb + 0x10},
		{0xf0, SP0A28_P1_0xf0 + 0x10},
		{0xfd, 0x00},
	}, /* SHARPNESS LEVEL 5*/
	{
		//Sharpness 6
		{0xfd, 0x01},
		{0xe8, SP0A28_P1_0xe8 + 0x20},
		{0xec, SP0A28_P1_0xec + 0x20},
		{0xe9, SP0A28_P1_0xe9 + 0x20},
		{0xed, SP0A28_P1_0xed + 0x20},
		{0xea, SP0A28_P1_0xea + 0x20},
		{0xef, SP0A28_P1_0xef + 0x20},
		{0xeb, SP0A28_P1_0xeb + 0x20},
		{0xf0, SP0A28_P1_0xf0 + 0x20},
		{0xfd, 0x00},
	}, /* SHARPNESS LEVEL 6*/
};

static struct msm_camera_i2c_reg_conf sp0a28_reg_iso[7][4] = {
	/* auto */
	{
		{0xfd, 0x00},
		//{0x32, 0x0d},		
	},
	/* auto hjt */
	{
		{0xfd, 0x00},
		//{0x32, 0x0d},	
	},
	/* iso 100 */
	{
		{0xfd, 0x00},
		//{0x32, 0x08},
		{0x24, 0x20},
		{0xfd, 0x00},
	},
	/* iso 200 */
	{
		{0xfd, 0x00},
		//{0x32, 0x08},
		{0x24, 0x30},
		{0xfd, 0x00},
	},
	/* iso 400 */
	{
		{0xfd, 0x00},
		//{0x32, 0x08},
		{0x24, 0x40},
		{0xfd, 0x00},
	},
	/* iso 800 */
	{
		{0xfd, 0x00},
		//{0x32, 0x08},
		{0x24, 0x50},
		{0xfd, 0x00},
	},
	/* iso 1600 */
	{
		{0xfd, 0x00},
		//{0x32, 0x08},
		{0x24, 0x60},
		{0xfd, 0x00},
	},
};
static struct msm_camera_i2c_reg_conf sp0a28_reg_exposure_compensation[5][3] = {
	{
		                	//@@ +2EV
		{0xfd, 0x00},
		{0xdc, 0x20},
		//{0x32,0x08},
		//{0x24,0x60},    
		{0xfd, 0x00},
	}, /*EXPOSURECOMPENSATIONN2*/
	{
				       	//@@ +1EV
		{0xfd, 0x00},
		{0xdc, 0x10},
		//{0x32,0x08},
		//{0x24,0x50},  
		{0xfd, 0x00},
	}, /*EXPOSURECOMPENSATIONN1*/
	{
			  	//@@ default
		{0xfd, 0x00},
		{0xdc, 0x00},
		//{0x32,0x08},
		//{0x24,0x40},    
		{0xfd, 0x00},
	}, /*EXPOSURECOMPENSATIOND*/
	{
			//@@ -1EV
		{0xfd, 0x00},
		{0xdc, 0xf0},
		//{0x32,0x08},
		//{0x24,0x30},
		{0xfd, 0x00},
	}, /*EXPOSURECOMPENSATIONP1*/
	{
				//@@ -2EV
		{0xfd, 0x00},
		{0xdc, 0xe0},
		//{0x32,0x08},
		//{0x24,0x20},    
		{0xfd, 0x00},
	}, /*EXPOSURECOMPENSATIONP2*/
};

static struct msm_camera_i2c_reg_conf sp0a28_reg_antibanding[][33] = {
	/* OFF */
	{
		//50 Hz 24M 6-18fps 
			{0xfd,0x00},     
			{0x03,0x01},     
			{0x04,0x0e},     
			{0x05,0x00},     
			{0x06,0x00},     
			{0x09,0x01},     
			{0x0a,0xd9},     
			{0xf0,0x5a},     
			{0xf1,0x00},     
			{0xfd,0x01},     
			{0x90,0x10},     
			{0x92,0x01},     
			{0x98,0x5a},     
			{0x99,0x00},     
			{0x9a,0x01},     
			{0x9b,0x00},     
			{0xfd,0x01},     
			{0xce,0xa0},     
			{0xcf,0x05},     
			{0xd0,0xa0},     
			{0xd1,0x05},     
			{0xfd,0x00},
	},
	/* 60Hz */
	{
			//24M 60Hz 6-18fps     
			{0xfd,0x00},
			{0x03,0x00},
			{0x04,0xe1},
			{0x05,0x00},
			{0x06,0x00},
			{0x09,0x01},
			{0x0a,0xd9},
			{0xf0,0x4b},
			{0xf1,0x00},
			{0xfd,0x01},
			{0x90,0x14},
			{0x92,0x01},
			{0x98,0x4b},
			{0x99,0x00},
			{0x9a,0x01},
			{0x9b,0x00},
			{0xfd,0x01},
			{0xce,0xdc},
			{0xcf,0x05},
			{0xd0,0xdc},
			{0xd1,0x05},
			{0xfd,0x00},
	},
	/* 50Hz */
	{
		//50 Hz 24M 6-18fps 
			{0xfd,0x00},     
			{0x03,0x01},     
			{0x04,0x0e},     
			{0x05,0x00},     
			{0x06,0x00},     
			{0x09,0x01},     
			{0x0a,0xd9},     
			{0xf0,0x5a},     
			{0xf1,0x00},     
			{0xfd,0x01},     
			{0x90,0x10},     
			{0x92,0x01},     
			{0x98,0x5a},     
			{0x99,0x00},     
			{0x9a,0x01},     
			{0x9b,0x00},     
			{0xfd,0x01},     
			{0xce,0xa0},     
			{0xcf,0x05},     
			{0xd0,0xa0},     
			{0xd1,0x05},     
			{0xfd,0x00},
	},
	/* AUTO */
	{
		//50 Hz 24M 6-18fps 
			{0xfd,0x00},     
			{0x03,0x01},     
			{0x04,0x0e},     
			{0x05,0x00},     
			{0x06,0x00},     
			{0x09,0x01},     
			{0x0a,0xd9},     
			{0xf0,0x5a},     
			{0xf1,0x00},     
			{0xfd,0x01},     
			{0x90,0x10},     
			{0x92,0x01},     
			{0x98,0x5a},     
			{0x99,0x00},     
			{0x9a,0x01},     
			{0x9b,0x00},     
			{0xfd,0x01},     
			{0xce,0xa0},     
			{0xcf,0x05},     
			{0xd0,0xa0},     
			{0xd1,0x05},     
			{0xfd,0x00},
 },
};

static struct msm_camera_i2c_reg_conf sp0a28_reg_effect_normal[] = {
		{0xfd, 0x00},
		{0x62, 0x00},
		{0x63, 0x80},
		{0x64, 0x80},
		{0xfd, 0x00},
};

static struct msm_camera_i2c_reg_conf sp0a28_reg_effect_black_white[] = {
		/* B&W: */
		{0xfd, 0x00},
		{0x62, 0x08},
		{0x63, 0x80},
		{0x64, 0x80},
		{0xfd, 0x00},
};

static struct msm_camera_i2c_reg_conf sp0a28_reg_effect_negative[] = {
		/* Negative: */
		{0xfd, 0x00},
		{0x62, 0x04},
		{0x63, 0x80},
		{0x64, 0x80},
		{0xfd, 0x00},
};

static struct msm_camera_i2c_reg_conf sp0a28_reg_effect_old_movie[] = {
		/* Sepia(antique): */
		{0xfd, 0x00},
		{0x62, 0x10},
		{0x63, 0xc0},
		{0x64, 0x20},
		{0xfd, 0x00},
};

static struct msm_camera_i2c_reg_conf sp0a28_reg_effect_sepiablue[] = {
		/* Sepiabule: */
		{0xfd, 0x00},
		{0x62, 0x10},
		{0x63, 0x20},
		{0x64, 0xd0},
		{0xfd, 0x00},
};
static struct msm_camera_i2c_reg_conf sp0a28_reg_effect_solarize[] = {
		{0xfd, 0x00},
		{0x62, 0x10},
		{0x63, 0xb0},
		{0x64, 0x90},
		{0xfd, 0x00},
};
static struct msm_camera_i2c_reg_conf sp0a28_reg_effect_emboss[] = {

		{0xfd, 0x00},
		{0x62, 0x10},
		{0x63, 0x60},
		{0x64, 0x60},
		{0xfd, 0x00},

};
#if 0
static struct msm_camera_i2c_reg_conf sp0a28_reg_scene_auto[] = {
	/* <SCENE_auto> */
		//50 Hz 24M 8-10fps 
			{0xfd,0x00},     
			{0x03,0x00},     
			{0x04,0x96},     
			{0x05,0x00},     
			{0x06,0x00},     
			{0x09,0x06},     
			{0x0a,0x04},     
			{0xf0,0x32},     
			{0xf1,0x00},     
			{0xfd,0x01},     
			{0x90,0x0c},     
			{0x92,0x01},     
			{0x98,0x32},     
			{0x99,0x00},     
			{0x9a,0x01},     
			{0x9b,0x00},     
			{0xfd,0x01},     
			{0xce,0x58},     
			{0xcf,0x02},     
			{0xd0,0x58},     
			{0xd1,0x02},     
			{0xfd,0x00},
};

static struct msm_camera_i2c_reg_conf sp0a28_reg_scene_portrait[] = {
	/* <CAMTUNING_SCENE_PORTRAIT> */

};

static struct msm_camera_i2c_reg_conf sp0a28_reg_scene_landscape[] = {
	/* <CAMTUNING_SCENE_LANDSCAPE> */

};

static struct msm_camera_i2c_reg_conf sp0a28_reg_scene_night[] = {
	/* <SCENE_NIGHT> */
		//24M 50Hz 6-15fps   
		  {0xfd,0x00},       
		  {0x03,0x00},       
		  {0x04,0xe1},       
		  {0x05,0x00},       
		  {0x06,0x00},       
		  {0x09,0x02},       
		  {0x0a,0xe4},       
		  {0xf0,0x4b},       
		  {0xf1,0x00},       
		  {0xfd,0x01},       
		  {0x90,0x10},       
		  {0x92,0x01},       
		  {0x98,0x4b},       
		  {0x99,0x00},       
		  {0x9a,0x01},       
		  {0x9b,0x00},       
		  {0xfd,0x01},       
		  {0xce,0xb0},       
		  {0xcf,0x04},       
		  {0xd0,0xb0},       
		  {0xd1,0x04},       
		  {0xfd,0x00},       

};
#endif
static struct msm_camera_i2c_reg_conf sp0a28_reg_wb_auto[] = {
		/* Auto: */
		{0xfd, 0x01},
		{0x28, 0xc4},
		{0x29, 0x9e},
		{0xfd, 0x00},
		{0x32, 0x0d},
		{0xfd, 0x00},
};

static struct msm_camera_i2c_reg_conf sp0a28_reg_wb_sunny[] = {
		/*DAYLIGHT*/
		{0xfd, 0x00},
		{0x32, 0x05},
		{0xfd, 0x01},
		{0x28, 0xc1},
		{0x29, 0x88},
		{0xfd, 0x00},
	};

static struct msm_camera_i2c_reg_conf sp0a28_reg_wb_cloudy[] = {
		/*CLOUDY*/
		{0xfd, 0x00},
		{0x32, 0x05},
		{0xfd, 0x01},
		{0x28, 0xe2},
		{0x29, 0x82},
		{0xfd, 0x00},
	};

static struct msm_camera_i2c_reg_conf sp0a28_reg_wb_office[] = {
		/* Office: *//*INCANDISCENT*/
		{0xfd, 0x00},
		{0x32, 0x05},
		{0xfd, 0x01},
		{0x28, 0x7b},
		{0x29, 0xd3},
		{0xfd, 0x00},
	};

static struct msm_camera_i2c_reg_conf sp0a28_reg_wb_home[] = {
		/* Home: */
		{0xfd, 0x00},
		{0x32, 0x05},
		{0xfd, 0x01},
		{0x28, 0xb4},
		{0x29, 0xc4},
		{0xfd, 0x00},	
};

/****************************************2014-1-17 sp miao add_table END***************************************************************/
static struct v4l2_subdev_info sp0a28_subdev_info[] = {
	{
		.code   = V4L2_MBUS_FMT_YUYV8_2X8,
		.colorspace = V4L2_COLORSPACE_JPEG,
		.fmt    = 1,
		.order  = 0,
	},
};

static const struct i2c_device_id sp0a28_i2c_id[] = {
	{SP0a28_SENSOR_NAME, (kernel_ulong_t)&sp0a28_s_ctrl},
	{ }
};

static int32_t msm_sp0a28_i2c_probe(struct i2c_client *client,
	const struct i2c_device_id *id)
{
	CDBG("%s, E. ", __func__);

	return msm_sensor_i2c_probe(client, id, &sp0a28_s_ctrl);
}

static struct i2c_driver sp0a28_i2c_driver = {
	.id_table = sp0a28_i2c_id,
	.probe  = msm_sp0a28_i2c_probe,
	.driver = {
		.name = SP0a28_SENSOR_NAME,
	},
};

static struct msm_camera_i2c_client sp0a28_sensor_i2c_client = {
	.addr_type = MSM_CAMERA_I2C_BYTE_ADDR,
};

static const struct of_device_id sp0a28_dt_match[] = {
	{.compatible = "qcom,sp0a28", .data = &sp0a28_s_ctrl},
	{}
};

MODULE_DEVICE_TABLE(of, sp0a28_dt_match);

static struct platform_driver sp0a28_platform_driver = {
	.driver = {
		.name = "qcom,sp0a28",
		.owner = THIS_MODULE,
		.of_match_table = sp0a28_dt_match,
	},
};

static int32_t sp0a28_platform_probe(struct platform_device *pdev)
{
	int32_t rc;
	const struct of_device_id *match;
	CDBG("%s, E.", __func__);
	match = of_match_device(sp0a28_dt_match, &pdev->dev);
	rc = msm_sensor_platform_probe(pdev, match->data);
	return rc;
}

static int __init sp0a28_init_module(void)
{
	int32_t rc;
	pr_info("%s:%d\n", __func__, __LINE__);
	rc = platform_driver_probe(&sp0a28_platform_driver,
		sp0a28_platform_probe);
	if (!rc)
		return rc;
	pr_err("%s:%d rc %d\n", __func__, __LINE__, rc);
	return i2c_add_driver(&sp0a28_i2c_driver);
}

static void __exit sp0a28_exit_module(void)
{
	pr_info("%s:%d\n", __func__, __LINE__);
	if (sp0a28_s_ctrl.pdev) {
		msm_sensor_free_sensor_data(&sp0a28_s_ctrl);
		platform_driver_unregister(&sp0a28_platform_driver);
	} else
		i2c_del_driver(&sp0a28_i2c_driver);
	return;
}

/************************************************ 2014-1-17 sp miao add_function START**********************************************************/

static void sp0a28_i2c_write_table(struct msm_sensor_ctrl_t *s_ctrl,
		struct msm_camera_i2c_reg_conf *table,
		int num)
{
	int i = 0;
	int rc = 0;
	for (i = 0; i < num; ++i) {
		rc = s_ctrl->sensor_i2c_client->i2c_func_tbl->
			i2c_write(
			s_ctrl->sensor_i2c_client, table->reg_addr,
			table->reg_data,
			MSM_CAMERA_I2C_BYTE_DATA);
		if (rc < 0) {
			msleep(100);
			rc = s_ctrl->sensor_i2c_client->i2c_func_tbl->
			i2c_write(
				s_ctrl->sensor_i2c_client, table->reg_addr,
				table->reg_data,
				MSM_CAMERA_I2C_BYTE_DATA);
		}
		table++;
	}

}

static void sp0a28_set_stauration(struct msm_sensor_ctrl_t *s_ctrl, int value)
{
	pr_debug("%s %d", __func__, value);
	sp0a28_i2c_write_table(s_ctrl, &sp0a28_reg_saturation[value][0],
		ARRAY_SIZE(sp0a28_reg_saturation[value]));
}

static void sp0a28_set_contrast(struct msm_sensor_ctrl_t *s_ctrl, int value)
{
	pr_debug("%s %d", __func__, value);
	sp0a28_i2c_write_table(s_ctrl, &sp0a28_reg_contrast[value][0],
		ARRAY_SIZE(sp0a28_reg_contrast[value]));
}

static void sp0a28_set_sharpness(struct msm_sensor_ctrl_t *s_ctrl, int value)
{
	int val = value / 6;
	pr_debug("%s %d", __func__, value);
	sp0a28_i2c_write_table(s_ctrl, &sp0a28_reg_sharpness[val][0],
		ARRAY_SIZE(sp0a28_reg_sharpness[val]));
}


static void sp0a28_set_iso(struct msm_sensor_ctrl_t *s_ctrl, int value)
{
	pr_debug("%s %d", __func__, value);
	sp0a28_i2c_write_table(s_ctrl, &sp0a28_reg_iso[value][0],
		ARRAY_SIZE(sp0a28_reg_iso[value]));
}

static void sp0a28_set_exposure_compensation(struct msm_sensor_ctrl_t *s_ctrl,
	int value)
{
	int val = (value + 12) / 6;
	pr_debug("%s %d", __func__, val);
	sp0a28_i2c_write_table(s_ctrl, &sp0a28_reg_exposure_compensation[val][0],
		ARRAY_SIZE(sp0a28_reg_exposure_compensation[val]));
}

static void sp0a28_set_effect(struct msm_sensor_ctrl_t *s_ctrl, int value)
{
	pr_debug("%s %d", __func__, value);
	switch (value) {
	case MSM_CAMERA_EFFECT_MODE_OFF: {
		sp0a28_i2c_write_table(s_ctrl, &sp0a28_reg_effect_normal[0],
			ARRAY_SIZE(sp0a28_reg_effect_normal));
		break;
	}
	case MSM_CAMERA_EFFECT_MODE_MONO: {
		sp0a28_i2c_write_table(s_ctrl, &sp0a28_reg_effect_black_white[0],
			ARRAY_SIZE(sp0a28_reg_effect_black_white));
		break;
	}
	case MSM_CAMERA_EFFECT_MODE_NEGATIVE: {
		sp0a28_i2c_write_table(s_ctrl, &sp0a28_reg_effect_negative[0],
			ARRAY_SIZE(sp0a28_reg_effect_negative));
		break;
	}
	case MSM_CAMERA_EFFECT_MODE_SEPIA: {
		sp0a28_i2c_write_table(s_ctrl, &sp0a28_reg_effect_old_movie[0],
			ARRAY_SIZE(sp0a28_reg_effect_old_movie));
		break;
	}
	case MSM_CAMERA_EFFECT_MODE_POSTERIZE:
	{
		
		sp0a28_i2c_write_table(s_ctrl, &sp0a28_reg_effect_emboss[0],
			ARRAY_SIZE(sp0a28_reg_effect_emboss));
		break;
		break;
	}
	case MSM_CAMERA_EFFECT_MODE_AQUA: {
		sp0a28_i2c_write_table(s_ctrl, &sp0a28_reg_effect_sepiablue[0],
			ARRAY_SIZE(sp0a28_reg_effect_sepiablue));
		break;
	}  
	case MSM_CAMERA_EFFECT_MODE_SOLARIZE: {
		sp0a28_i2c_write_table(s_ctrl, &sp0a28_reg_effect_solarize[0],
			ARRAY_SIZE(sp0a28_reg_effect_solarize));
		break;
	}
	default:
		sp0a28_i2c_write_table(s_ctrl, &sp0a28_reg_effect_normal[0],
			ARRAY_SIZE(sp0a28_reg_effect_normal));
	}
}

static void sp0a28_set_antibanding(struct msm_sensor_ctrl_t *s_ctrl, int value)
{
	pr_debug("%s %d", __func__, value);
	sp0a28_i2c_write_table(s_ctrl, &sp0a28_reg_antibanding[value][0],
		ARRAY_SIZE(sp0a28_reg_antibanding[value]));
}
#if 0
static void sp0a28_set_scene_mode(struct msm_sensor_ctrl_t *s_ctrl, int value)
{
	pr_debug("%s %d", __func__, value);
	switch (value) {
	case MSM_CAMERA_SCENE_MODE_OFF: {
		sp0a28_i2c_write_table(s_ctrl, &sp0a28_reg_scene_auto[0],
			ARRAY_SIZE(sp0a28_reg_scene_auto));
					break;
	}
	case MSM_CAMERA_SCENE_MODE_NIGHT: {
		sp0a28_i2c_write_table(s_ctrl, &sp0a28_reg_scene_night[0],
			ARRAY_SIZE(sp0a28_reg_scene_night));
					break;
	}
	case MSM_CAMERA_SCENE_MODE_LANDSCAPE: {
		sp0a28_i2c_write_table(s_ctrl, &sp0a28_reg_scene_landscape[0],
			ARRAY_SIZE(sp0a28_reg_scene_landscape));
					break;
	}
	case MSM_CAMERA_SCENE_MODE_PORTRAIT: {
		sp0a28_i2c_write_table(s_ctrl, &sp0a28_reg_scene_portrait[0],
			ARRAY_SIZE(sp0a28_reg_scene_portrait));
					break;
	}
	default:
		sp0a28_i2c_write_table(s_ctrl, &sp0a28_reg_scene_auto[0],
			ARRAY_SIZE(sp0a28_reg_scene_auto));
	}
}
#endif
static void sp0a28_set_white_balance_mode(struct msm_sensor_ctrl_t *s_ctrl,
	int value)
{
	pr_debug("%s %d", __func__, value);
	switch (value) {
	case MSM_CAMERA_WB_MODE_AUTO: {
		sp0a28_i2c_write_table(s_ctrl, &sp0a28_reg_wb_auto[0],
			ARRAY_SIZE(sp0a28_reg_wb_auto));
		break;
	}
	case MSM_CAMERA_WB_MODE_INCANDESCENT: {
		sp0a28_i2c_write_table(s_ctrl, &sp0a28_reg_wb_office[0],
			ARRAY_SIZE(sp0a28_reg_wb_office));
		break;
	}
	case MSM_CAMERA_WB_MODE_DAYLIGHT: {
		sp0a28_i2c_write_table(s_ctrl, &sp0a28_reg_wb_sunny[0],
			ARRAY_SIZE(sp0a28_reg_wb_sunny));
					break;
	}
	case MSM_CAMERA_WB_MODE_FLUORESCENT: {
		sp0a28_i2c_write_table(s_ctrl, &sp0a28_reg_wb_home[0],
			ARRAY_SIZE(sp0a28_reg_wb_home));		

					break;
	}
	case MSM_CAMERA_WB_MODE_CLOUDY_DAYLIGHT: {
		sp0a28_i2c_write_table(s_ctrl, &sp0a28_reg_wb_cloudy[0],
			ARRAY_SIZE(sp0a28_reg_wb_cloudy));
					break;
	}
	default:
		sp0a28_i2c_write_table(s_ctrl, &sp0a28_reg_wb_auto[0],
		ARRAY_SIZE(sp0a28_reg_wb_auto));
	}
}
/************************************************ 2014-1-17 sp miao add_function END**********************************************************/

int32_t sp0a28_sensor_config(struct msm_sensor_ctrl_t *s_ctrl,
	void __user *argp)
{
	struct sensorb_cfg_data *cdata = (struct sensorb_cfg_data *)argp;
	long rc = 0;
	int32_t i = 0;
	mutex_lock(s_ctrl->msm_sensor_mutex);
	CDBG("%s:%d %s cfgtype = %d\n", __func__, __LINE__,
		s_ctrl->sensordata->sensor_name, cdata->cfgtype);
	switch (cdata->cfgtype) {
	case CFG_GET_SENSOR_INFO:
		memcpy(cdata->cfg.sensor_info.sensor_name,
			s_ctrl->sensordata->sensor_name,
			sizeof(cdata->cfg.sensor_info.sensor_name));
		cdata->cfg.sensor_info.session_id =
			s_ctrl->sensordata->sensor_info->session_id;
		for (i = 0; i < SUB_MODULE_MAX; i++)
			cdata->cfg.sensor_info.subdev_id[i] =
				s_ctrl->sensordata->sensor_info->subdev_id[i];
		CDBG("%s:%d sensor name %s\n", __func__, __LINE__,
			cdata->cfg.sensor_info.sensor_name);
		CDBG("%s:%d session id %d\n", __func__, __LINE__,
			cdata->cfg.sensor_info.session_id);
		for (i = 0; i < SUB_MODULE_MAX; i++)
			CDBG("%s:%d subdev_id[%d] %d\n", __func__, __LINE__, i,
				cdata->cfg.sensor_info.subdev_id[i]);

		break;
	case CFG_SET_INIT_SETTING:
		/* Write Recommend settings */
		pr_err("%s, sensor write init setting!!", __func__);
		rc = s_ctrl->sensor_i2c_client->i2c_func_tbl->
			i2c_write_conf_tbl(s_ctrl->sensor_i2c_client,
			sp0a28_recommend_settings,
			ARRAY_SIZE(sp0a28_recommend_settings),
			MSM_CAMERA_I2C_BYTE_DATA);
		break;
	case CFG_SET_RESOLUTION:
		break;
	case CFG_SET_STOP_STREAM:
		pr_err("%s, sensor stop stream!!", __func__);
		rc = s_ctrl->sensor_i2c_client->i2c_func_tbl->
			i2c_write_conf_tbl(s_ctrl->sensor_i2c_client,
			sp0a28_stop_settings,
			ARRAY_SIZE(sp0a28_stop_settings),
			MSM_CAMERA_I2C_BYTE_DATA);
		break;
	case CFG_SET_START_STREAM:
		pr_err("%s, sensor start stream!!", __func__);
		rc = s_ctrl->sensor_i2c_client->i2c_func_tbl->
			i2c_write_conf_tbl(s_ctrl->sensor_i2c_client,
			sp0a28_start_settings,
			ARRAY_SIZE(sp0a28_start_settings),
			MSM_CAMERA_I2C_BYTE_DATA);
		break;
	case CFG_GET_SENSOR_INIT_PARAMS:
		cdata->cfg.sensor_init_params =
			*s_ctrl->sensordata->sensor_init_params;
		CDBG("%s:%d init params mode %d pos %d mount %d\n", __func__,
			__LINE__,
			cdata->cfg.sensor_init_params.modes_supported,
			cdata->cfg.sensor_init_params.position,
			cdata->cfg.sensor_init_params.sensor_mount_angle);
		break;
	case CFG_SET_SLAVE_INFO: {
		struct msm_camera_sensor_slave_info sensor_slave_info;
		struct msm_sensor_power_setting_array *power_setting_array;
		int slave_index = 0;
		if (copy_from_user(&sensor_slave_info,
		    (void *)cdata->cfg.setting,
		    sizeof(struct msm_camera_sensor_slave_info))) {
			pr_err("%s:%d failed\n", __func__, __LINE__);
			rc = -EFAULT;
			break;
		}
		/* Update sensor slave address */
		if (sensor_slave_info.slave_addr) {
			s_ctrl->sensor_i2c_client->cci_client->sid =
				sensor_slave_info.slave_addr >> 1;
		}

		/* Update sensor address type */
		s_ctrl->sensor_i2c_client->addr_type =
			sensor_slave_info.addr_type;

		/* Update power up / down sequence */
		s_ctrl->power_setting_array =
			sensor_slave_info.power_setting_array;
		power_setting_array = &s_ctrl->power_setting_array;
		power_setting_array->power_setting = kzalloc(
			power_setting_array->size *
			sizeof(struct msm_sensor_power_setting), GFP_KERNEL);
		if (!power_setting_array->power_setting) {
			pr_err("%s:%d failed\n", __func__, __LINE__);
			rc = -ENOMEM;
			break;
		}
		if (copy_from_user(power_setting_array->power_setting,
		    (void *)sensor_slave_info.power_setting_array.power_setting,
		    power_setting_array->size *
		    sizeof(struct msm_sensor_power_setting))) {
			kfree(power_setting_array->power_setting);
			pr_err("%s:%d failed\n", __func__, __LINE__);
			rc = -EFAULT;
			break;
		}
		s_ctrl->free_power_setting = true;
		CDBG("%s sensor id %x\n", __func__,
			sensor_slave_info.slave_addr);
		CDBG("%s sensor addr type %d\n", __func__,
			sensor_slave_info.addr_type);
		CDBG("%s sensor reg %x\n", __func__,
			sensor_slave_info.sensor_id_info.sensor_id_reg_addr);
		CDBG("%s sensor id %x\n", __func__,
			sensor_slave_info.sensor_id_info.sensor_id);
		for (slave_index = 0; slave_index <
			power_setting_array->size; slave_index++) {
			CDBG("%s i %d power setting %d %d %ld %d\n", __func__,
				slave_index,
				power_setting_array->power_setting[slave_index].
				seq_type,
				power_setting_array->power_setting[slave_index].
				seq_val,
				power_setting_array->power_setting[slave_index].
				config_val,
				power_setting_array->power_setting[slave_index].
				delay);
		}
		kfree(power_setting_array->power_setting);
		break;
	}
	case CFG_WRITE_I2C_ARRAY: {
		struct msm_camera_i2c_reg_setting conf_array;
		struct msm_camera_i2c_reg_array *reg_setting = NULL;

		if (copy_from_user(&conf_array,
			(void *)cdata->cfg.setting,
			sizeof(struct msm_camera_i2c_reg_setting))) {
			pr_err("%s:%d failed\n", __func__, __LINE__);
			rc = -EFAULT;
			break;
		}

		reg_setting = kzalloc(conf_array.size *
			(sizeof(struct msm_camera_i2c_reg_array)), GFP_KERNEL);
		if (!reg_setting) {
			pr_err("%s:%d failed\n", __func__, __LINE__);
			rc = -ENOMEM;
			break;
		}
		if (copy_from_user(reg_setting, (void *)conf_array.reg_setting,
			conf_array.size *
			sizeof(struct msm_camera_i2c_reg_array))) {
			pr_err("%s:%d failed\n", __func__, __LINE__);
			kfree(reg_setting);
			rc = -EFAULT;
			break;
		}

		conf_array.reg_setting = reg_setting;
		rc = s_ctrl->sensor_i2c_client->i2c_func_tbl->i2c_write_table(
			s_ctrl->sensor_i2c_client, &conf_array);
		kfree(reg_setting);
		break;
	}
	case CFG_WRITE_I2C_SEQ_ARRAY: {
		struct msm_camera_i2c_seq_reg_setting conf_array;
		struct msm_camera_i2c_seq_reg_array *reg_setting = NULL;

		if (copy_from_user(&conf_array,
			(void *)cdata->cfg.setting,
			sizeof(struct msm_camera_i2c_seq_reg_setting))) {
			pr_err("%s:%d failed\n", __func__, __LINE__);
			rc = -EFAULT;
			break;
		}

		reg_setting = kzalloc(conf_array.size *
			(sizeof(struct msm_camera_i2c_seq_reg_array)),
			GFP_KERNEL);
		if (!reg_setting) {
			pr_err("%s:%d failed\n", __func__, __LINE__);
			rc = -ENOMEM;
			break;
		}
		if (copy_from_user(reg_setting, (void *)conf_array.reg_setting,
			conf_array.size *
			sizeof(struct msm_camera_i2c_seq_reg_array))) {
			pr_err("%s:%d failed\n", __func__, __LINE__);
			kfree(reg_setting);
			rc = -EFAULT;
			break;
		}

		conf_array.reg_setting = reg_setting;
		rc = s_ctrl->sensor_i2c_client->i2c_func_tbl->
			i2c_write_seq_table(s_ctrl->sensor_i2c_client,
			&conf_array);
		kfree(reg_setting);
		break;
	}

	case CFG_POWER_UP:
		if (s_ctrl->func_tbl->sensor_power_up)
			rc = s_ctrl->func_tbl->sensor_power_up(s_ctrl);
		else
			rc = -EFAULT;
		break;

	case CFG_POWER_DOWN:
		if (s_ctrl->func_tbl->sensor_power_down)
			rc = s_ctrl->func_tbl->sensor_power_down(
				s_ctrl);
		else
			rc = -EFAULT;
		break;

	case CFG_SET_STOP_STREAM_SETTING: {
		struct msm_camera_i2c_reg_setting *stop_setting =
			&s_ctrl->stop_setting;
		struct msm_camera_i2c_reg_array *reg_setting = NULL;
		if (copy_from_user(stop_setting, (void *)cdata->cfg.setting,
		    sizeof(struct msm_camera_i2c_reg_setting))) {
			pr_err("%s:%d failed\n", __func__, __LINE__);
			rc = -EFAULT;
			break;
		}

		reg_setting = stop_setting->reg_setting;
		stop_setting->reg_setting = kzalloc(stop_setting->size *
			(sizeof(struct msm_camera_i2c_reg_array)), GFP_KERNEL);
		if (!stop_setting->reg_setting) {
			pr_err("%s:%d failed\n", __func__, __LINE__);
			rc = -ENOMEM;
			break;
		}
		if (copy_from_user(stop_setting->reg_setting,
		    (void *)reg_setting, stop_setting->size *
		    sizeof(struct msm_camera_i2c_reg_array))) {
			pr_err("%s:%d failed\n", __func__, __LINE__);
			kfree(stop_setting->reg_setting);
			stop_setting->reg_setting = NULL;
			stop_setting->size = 0;
			rc = -EFAULT;
			break;
		}
		break;
	}

	/************************************2014-1-20 sp miao add_call START****************************************************/
	case CFG_SET_SATURATION: {
		int32_t sat_lev;
		if (copy_from_user(&sat_lev, (void *)cdata->cfg.setting,
			sizeof(int32_t))) {
			pr_err("%s:%d failed\n", __func__, __LINE__);
			rc = -EFAULT;
			break;
		}
		pr_debug("%s: Saturation Value is %d", __func__, sat_lev);
		sp0a28_set_stauration(s_ctrl, sat_lev);
		break;
	}
	case CFG_SET_CONTRAST: {
		int32_t con_lev;
		if (copy_from_user(&con_lev, (void *)cdata->cfg.setting,
			sizeof(int32_t))) {
			pr_err("%s:%d failed\n", __func__, __LINE__);
			rc = -EFAULT;
			break;
		}
		pr_debug("%s: Contrast Value is %d", __func__, con_lev);
		sp0a28_set_contrast(s_ctrl, con_lev);
		break;
	}
	case CFG_SET_SHARPNESS: {
		int32_t shp_lev;
		if (copy_from_user(&shp_lev, (void *)cdata->cfg.setting,
			sizeof(int32_t))) {
			pr_err("%s:%d failed\n", __func__, __LINE__);
			rc = -EFAULT;
			break;
		}
		pr_debug("%s: Sharpness Value is %d", __func__, shp_lev);
		sp0a28_set_sharpness(s_ctrl, shp_lev);
		break;
	}
	case CFG_SET_ISO: {
		int32_t iso_lev;
		if (copy_from_user(&iso_lev, (void *)cdata->cfg.setting,
			sizeof(int32_t))) {
			pr_err("%s:%d failed\n", __func__, __LINE__);
			rc = -EFAULT;
			break;
		}
		pr_debug("%s: ISO Value is %d", __func__, iso_lev);
		sp0a28_set_iso(s_ctrl, iso_lev);
		break;
	}
	case CFG_SET_EXPOSURE_COMPENSATION: {
		int32_t ec_lev;
		if (copy_from_user(&ec_lev, (void *)cdata->cfg.setting,
			sizeof(int32_t))) {
			pr_err("%s:%d failed\n", __func__, __LINE__);
			rc = -EFAULT;
			break;
		}
		pr_debug("%s: Exposure compensation Value is %d",
			__func__, ec_lev);
		sp0a28_set_exposure_compensation(s_ctrl, ec_lev);
		break;
	}
	case CFG_SET_EFFECT: {
		int32_t effect_mode;
		if (copy_from_user(&effect_mode, (void *)cdata->cfg.setting,
			sizeof(int32_t))) {
			pr_err("%s:%d failed\n", __func__, __LINE__);
			rc = -EFAULT;
			break;
		}
		pr_debug("%s: Effect mode is %d", __func__, effect_mode);
		sp0a28_set_effect(s_ctrl, effect_mode);
		break;
	}
	case CFG_SET_ANTIBANDING: {
		int32_t antibanding_mode;
		if (copy_from_user(&antibanding_mode,
			(void *)cdata->cfg.setting,
			sizeof(int32_t))) {
			pr_err("%s:%d failed\n", __func__, __LINE__);
			rc = -EFAULT;
			break;
		}
		pr_debug("%s: anti-banding mode is %d", __func__,
			antibanding_mode);
		sp0a28_set_antibanding(s_ctrl, antibanding_mode);
		break;
	}
	#if 0
	case CFG_SET_BESTSHOT_MODE: {
		int32_t bs_mode;
		if (copy_from_user(&bs_mode, (void *)cdata->cfg.setting,
			sizeof(int32_t))) {
			pr_err("%s:%d failed\n", __func__, __LINE__);
			rc = -EFAULT;
			break;
		}
		pr_debug("%s: best shot mode is %d", __func__, bs_mode);
		sp0a28_set_scene_mode(s_ctrl, bs_mode);
		break;
	} 
	#endif
	case CFG_SET_WHITE_BALANCE: {
		int32_t wb_mode;
		if (copy_from_user(&wb_mode, (void *)cdata->cfg.setting,
			sizeof(int32_t))) {
			pr_err("%s:%d failed\n", __func__, __LINE__);
			rc = -EFAULT;
			break;
		}
		pr_debug("%s: white balance is %d", __func__, wb_mode);
		sp0a28_set_white_balance_mode(s_ctrl, wb_mode);
		break;
	}        
	/************************************2014-1-20 sp miao add_call END****************************************************/
	default:
		rc = -EFAULT;
		break;
	}

	mutex_unlock(s_ctrl->msm_sensor_mutex);

	return rc;
}

int32_t sp0a28_match_id(struct msm_sensor_ctrl_t *s_ctrl)
{
	int32_t rc = 0;
	uint16_t chipid = 0;

	CDBG("%s,  E. calling i2c_read:, i2c_addr:%d, id_reg_addr:%d",
		__func__,
		s_ctrl->sensordata->slave_info->sensor_slave_addr,
		s_ctrl->sensordata->slave_info->sensor_id_reg_addr);

	rc = s_ctrl->sensor_i2c_client->i2c_func_tbl->i2c_read(
			s_ctrl->sensor_i2c_client,
			0x02,
			&chipid, MSM_CAMERA_I2C_BYTE_DATA);
	if (rc < 0) {
		pr_err("%s: %s: read id failed\n", __func__,
			s_ctrl->sensordata->sensor_name);
		return rc;
	}

	CDBG("%s: read  id: %x ; expected id: 0xa2\n", __func__, chipid);
	if (chipid != 0xa2) {
		pr_err("msm_sensor_match_id chip id doesnot match \n");
		return -ENODEV;
	}

	return rc;
}

static struct msm_sensor_fn_t sp0a28_sensor_func_tbl = {
	.sensor_config = sp0a28_sensor_config,
	.sensor_power_up = msm_sensor_power_up,
	.sensor_power_down = msm_sensor_power_down,
	.sensor_match_id = sp0a28_match_id,
};

static struct msm_sensor_ctrl_t sp0a28_s_ctrl = {
	.sensor_i2c_client = &sp0a28_sensor_i2c_client,
	.power_setting_array.power_setting = sp0a28_power_setting,
	.power_setting_array.size = ARRAY_SIZE(sp0a28_power_setting),
	.msm_sensor_mutex = &sp0a28_mut,
	.sensor_v4l2_subdev_info = sp0a28_subdev_info,
	.sensor_v4l2_subdev_info_size = ARRAY_SIZE(sp0a28_subdev_info),
	.func_tbl = &sp0a28_sensor_func_tbl,
};

module_init(sp0a28_init_module);
module_exit(sp0a28_exit_module);
MODULE_DESCRIPTION("Aptina 1.26MP YUV sensor driver");
MODULE_LICENSE("GPL v2");
