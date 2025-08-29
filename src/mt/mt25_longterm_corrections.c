#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "mt25_longterm_corrections.h"

typedef struct {
	int velocity_code;    // 0 or 1
	int prn_mask;        // 6 bits, 0-51
	int iod;             // 8 bits
	float delta_x;       // Position correction X (meters)
	float delta_y;       // Position correction Y (meters)
	float delta_z;       // Position correction Z (meters)
	int delta_af0;       // Clock offset correction (2^-31 seconds)
	int delta_x_rate;    // Velocity correction X (2^-11 m/s)
	int delta_y_rate;    // Velocity correction Y (2^-11 m/s)
	int delta_z_rate;    // Velocity correction Z (2^-11 m/s)
	int delta_af1;       // Clock drift correction (2^-39 s/s)
	int t0;              // Time of applicability (seconds)
} mt25_satellite_t;

typedef struct {
	mt25_satellite_t first_half[2];   // Up to 2 satellites for first half
	mt25_satellite_t second_half[2];  // Up to 2 satellites for second half
	int first_half_count;             // Number of satellites in first half
	int second_half_count;            // Number of satellites in second half
	int iodp;                         // Issue of Data PRN (2 bits)
} mt25_data_t;

static void zero_payload(decodedSBASMessage *msg) {
	memset(msg->data, 0, sizeof msg->data);
}

static int read_mt25_satellite_data(mt25_satellite_t *sat, int is_velocity_code_1) {
	printf("PRN Mask Number (0-51): ");
	if (scanf("%d", &sat->prn_mask) != 1 || sat->prn_mask < 0 || sat->prn_mask > 51) {
		printf("Invalid PRN Mask. Must be 0-51.\n");
		return 0;
	}
	
	printf("IOD (0-255): ");
	if (scanf("%d", &sat->iod) != 1 || sat->iod < 0 || sat->iod > 255) {
		printf("Invalid IOD. Must be 0-255.\n");
		return 0;
	}
	
	if (is_velocity_code_1) {
		printf("Delta X ECEF (-128 to +128 m, LSB=0.125): ");
		if (scanf("%f", &sat->delta_x) != 1 || sat->delta_x < -128.0f || sat->delta_x > 128.0f) {
			printf("Invalid Delta X. Must be -128 to +128.\n");
			return 0;
		}
		
		printf("Delta Y ECEF (-128 to +128 m, LSB=0.125): ");
		if (scanf("%f", &sat->delta_y) != 1 || sat->delta_y < -128.0f || sat->delta_y > 128.0f) {
			printf("Invalid Delta Y. Must be -128 to +128.\n");
			return 0;
		}
		
		printf("Delta Z ECEF (-128 to +128 m, LSB=0.125): ");
		if (scanf("%f", &sat->delta_z) != 1 || sat->delta_z < -128.0f || sat->delta_z > 128.0f) {
			printf("Invalid Delta Z. Must be -128 to +128.\n");
			return 0;
		}
	} else {
		printf("Delta X ECEF (-32 to +32 m, LSB=0.125): ");
		if (scanf("%f", &sat->delta_x) != 1 || sat->delta_x < -32.0f || sat->delta_x > 32.0f) {
			printf("Invalid Delta X. Must be -32 to +32.\n");
			return 0;
		}
		
		printf("Delta Y ECEF (-32 to +32 m, LSB=0.125): ");
		if (scanf("%f", &sat->delta_y) != 1 || sat->delta_y < -32.0f || sat->delta_y > 32.0f) {
			printf("Invalid Delta Y. Must be -32 to +32.\n");
			return 0;
		}
		
		printf("Delta Z ECEF (-32 to +32 m, LSB=0.125): ");
		if (scanf("%f", &sat->delta_z) != 1 || sat->delta_z < -32.0f || sat->delta_z > 32.0f) {
			printf("Invalid Delta Z. Must be -32 to +32.\n");
			return 0;
		}
	}
	
	if (is_velocity_code_1) {
		printf("Delta af0 Clock Offset (-1024 to +1023, LSB=2^-31): ");
		if (scanf("%d", &sat->delta_af0) != 1 || sat->delta_af0 < -1024 || sat->delta_af0 > 1023) {
			printf("Invalid Delta af0. Must be -1024 to +1023.\n");
			return 0;
		}
		
		printf("Delta X Rate (-128 to +127, LSB=2^-11 m/s): ");
		if (scanf("%d", &sat->delta_x_rate) != 1 || sat->delta_x_rate < -128 || sat->delta_x_rate > 127) {
			printf("Invalid Delta X Rate. Must be -128 to +127.\n");
			return 0;
		}
		
		printf("Delta Y Rate (-128 to +127, LSB=2^-11 m/s): ");
		if (scanf("%d", &sat->delta_y_rate) != 1 || sat->delta_y_rate < -128 || sat->delta_y_rate > 127) {
			printf("Invalid Delta Y Rate. Must be -128 to +127.\n");
			return 0;
		}
		
		printf("Delta Z Rate (-128 to +127, LSB=2^-11 m/s): ");
		if (scanf("%d", &sat->delta_z_rate) != 1 || sat->delta_z_rate < -128 || sat->delta_z_rate > 127) {
			printf("Invalid Delta Z Rate. Must be -128 to +127.\n");
			return 0;
		}
		
		printf("Delta af1 Clock Drift (-128 to +127, LSB=2^-39): ");
		if (scanf("%d", &sat->delta_af1) != 1 || sat->delta_af1 < -128 || sat->delta_af1 > 127) {
			printf("Invalid Delta af1. Must be -128 to +127.\n");
			return 0;
		}
		
		printf("t0 Time of Applicability (0-131056 s, LSB=16): ");
		if (scanf("%d", &sat->t0) != 1 || sat->t0 < 0 || sat->t0 > 131056) {
			printf("Invalid t0. Must be 0-131056.\n");
			return 0;
		}
	} else {
		printf("Delta af0 Clock Offset (-512 to +511, LSB=2^-31): ");
		if (scanf("%d", &sat->delta_af0) != 1 || sat->delta_af0 < -512 || sat->delta_af0 > 511) {
			printf("Invalid Delta af0. Must be -512 to +511.\n");
			return 0;
		}
		
		// Velocity code 0 doesn't have rate corrections
		sat->delta_x_rate = 0;
		sat->delta_y_rate = 0;
		sat->delta_z_rate = 0;
		sat->delta_af1 = 0;
		sat->t0 = 0;
	}
	
	return 1;
}

static int read_mt25_data(mt25_data_t *data) {
	printf("\n=== Message Type 25 - Long-term Satellite Error Corrections ===\n");
	printf("This message consists of two 106-bit halves, each with a velocity code\n");
	printf("Velocity Code 0: Two satellites without velocity corrections\n");
	printf("Velocity Code 1: One satellite with full corrections including velocity\n\n");
	
	printf("Enter IODP (0-3, must match Message Type 1): ");
	if (scanf("%d", &data->iodp) != 1 || data->iodp < 0 || data->iodp > 3) {
		printf("Invalid IODP. Must be 0-3.\n");
		return 0;
	}
	
	// First Half
	printf("\n--- First Half (106 bits) ---\n");
	printf("Enter velocity code for first half (0 or 1): ");
	int first_velocity_code;
	if (scanf("%d", &first_velocity_code) != 1 || (first_velocity_code != 0 && first_velocity_code != 1)) {
		printf("Invalid velocity code. Must be 0 or 1.\n");
		return 0;
	}
	
	if (first_velocity_code == 0) {
		data->first_half_count = 2;
		printf("Velocity Code 0: Enter data for 2 satellites\n");
		for (int i = 0; i < 2; i++) {
			printf("\n-- First Half Satellite %d --\n", i+1);
			data->first_half[i].velocity_code = 0;
			if (!read_mt25_satellite_data(&data->first_half[i], 0)) return 0;
		}
	} else {
		data->first_half_count = 1;
		printf("Velocity Code 1: Enter data for 1 satellite with velocity corrections\n");
		printf("\n-- First Half Satellite 1 --\n");
		data->first_half[0].velocity_code = 1;
		if (!read_mt25_satellite_data(&data->first_half[0], 1)) return 0;
	}
	
	// Second Half
	printf("\n--- Second Half (106 bits) ---\n");
	printf("Enter velocity code for second half (0 or 1): ");
	int second_velocity_code;
	if (scanf("%d", &second_velocity_code) != 1 || (second_velocity_code != 0 && second_velocity_code != 1)) {
		printf("Invalid velocity code. Must be 0 or 1.\n");
		return 0;
	}
	
	if (second_velocity_code == 0) {
		data->second_half_count = 2;
		printf("Velocity Code 0: Enter data for 2 satellites\n");
		for (int i = 0; i < 2; i++) {
			printf("\n-- Second Half Satellite %d --\n", i+1);
			data->second_half[i].velocity_code = 0;
			if (!read_mt25_satellite_data(&data->second_half[i], 0)) return 0;
		}
	} else {
		data->second_half_count = 1;
		printf("Velocity Code 1: Enter data for 1 satellite with velocity corrections\n");
		printf("\n-- Second Half Satellite 1 --\n");
		data->second_half[0].velocity_code = 1;
		if (!read_mt25_satellite_data(&data->second_half[0], 1)) return 0;
	}
	
	return 1;
}

static void encode_mt25_half(decodedSBASMessage *msg, int *bit_pos, mt25_satellite_t sats[], int count) {
	if (count == 2 && sats[0].velocity_code == 0) {
		// Velocity Code 0: Two satellites without velocity corrections
		for (int i = 0; i < 2; i++) {
			// Velocity Code (1 bit) - only for first satellite in each half
			if (i == 0) {
				pack_bits(msg->data, bit_pos, 0, 1);
			}
			
			// PRN Mask Number (6 bits)
			pack_bits(msg->data, bit_pos, sats[i].prn_mask & 0x3F, 6);
			
			// IOD (8 bits)
			pack_bits(msg->data, bit_pos, sats[i].iod & 0xFF, 8);
			
			// Delta X (9 bits, LSB=0.125, signed)
			int dx_raw = (int)(sats[i].delta_x / 0.125);
			dx_raw = clamp(dx_raw, -256, 255);
			pack_bits(msg->data, bit_pos, (uint32_t)(dx_raw & 0x1FF), 9);
			
			// Delta Y (9 bits, LSB=0.125, signed)
			int dy_raw = (int)(sats[i].delta_y / 0.125);
			dy_raw = clamp(dy_raw, -256, 255);
			pack_bits(msg->data, bit_pos, (uint32_t)(dy_raw & 0x1FF), 9);
			
			// Delta Z (9 bits, LSB=0.125, signed)
			int dz_raw = (int)(sats[i].delta_z / 0.125);
			dz_raw = clamp(dz_raw, -256, 255);
			pack_bits(msg->data, bit_pos, (uint32_t)(dz_raw & 0x1FF), 9);
			
			// Delta af0 (10 bits, LSB=2^-31, signed)
			int daf0_raw = clamp(sats[i].delta_af0, -512, 511);
			pack_bits(msg->data, bit_pos, (uint32_t)(daf0_raw & 0x3FF), 10);
		}
		
		// Spare bit (1 bit) for velocity code 0
		pack_bits(msg->data, bit_pos, 0, 1);
		
	} else if (count == 1 && sats[0].velocity_code == 1) {
		// Velocity Code 1: One satellite with velocity corrections
		
		// Velocity Code (1 bit)
		pack_bits(msg->data, bit_pos, 1, 1);
		
		// PRN Mask Number (6 bits)
		pack_bits(msg->data, bit_pos, sats[0].prn_mask & 0x3F, 6);
		
		// IOD (8 bits)
		pack_bits(msg->data, bit_pos, sats[0].iod & 0xFF, 8);
		
		// Delta X (11 bits, LSB=0.125, signed)
		int dx_raw = (int)(sats[0].delta_x / 0.125);
		dx_raw = clamp(dx_raw, -1024, 1023);
		pack_bits(msg->data, bit_pos, (uint32_t)(dx_raw & 0x7FF), 11);
		
		// Delta Y (11 bits, LSB=0.125, signed)
		int dy_raw = (int)(sats[0].delta_y / 0.125);
		dy_raw = clamp(dy_raw, -1024, 1023);
		pack_bits(msg->data, bit_pos, (uint32_t)(dy_raw & 0x7FF), 11);
		
		// Delta Z (11 bits, LSB=0.125, signed)
		int dz_raw = (int)(sats[0].delta_z / 0.125);
		dz_raw = clamp(dz_raw, -1024, 1023);
		pack_bits(msg->data, bit_pos, (uint32_t)(dz_raw & 0x7FF), 11);
		
		// Delta af0 (11 bits, LSB=2^-31, signed)
		int daf0_raw = clamp(sats[0].delta_af0, -1024, 1023);
		pack_bits(msg->data, bit_pos, (uint32_t)(daf0_raw & 0x7FF), 11);
		
		// Delta X rate (8 bits, LSB=2^-11, signed)
		int dxr_raw = clamp(sats[0].delta_x_rate, -128, 127);
		pack_bits(msg->data, bit_pos, (uint32_t)(dxr_raw & 0xFF), 8);
		
		// Delta Y rate (8 bits, LSB=2^-11, signed)
		int dyr_raw = clamp(sats[0].delta_y_rate, -128, 127);
		pack_bits(msg->data, bit_pos, (uint32_t)(dyr_raw & 0xFF), 8);
		
		// Delta Z rate (8 bits, LSB=2^-11, signed)
		int dzr_raw = clamp(sats[0].delta_z_rate, -128, 127);
		pack_bits(msg->data, bit_pos, (uint32_t)(dzr_raw & 0xFF), 8);
		
		// Delta af1 (8 bits, LSB=2^-39, signed)
		int daf1_raw = clamp(sats[0].delta_af1, -128, 127);
		pack_bits(msg->data, bit_pos, (uint32_t)(daf1_raw & 0xFF), 8);
		
		// Time-of-Day Applicability t0 (13 bits, LSB=16)
		int t0_raw = sats[0].t0 / 16;
		t0_raw = clamp(t0_raw, 0, 8191);
		pack_bits(msg->data, bit_pos, (uint32_t)(t0_raw & 0x1FFF), 13);
	}
}

static void encode_mt25_data(decodedSBASMessage *msg, mt25_data_t *data) {
	zero_payload(msg);
	
	int bit_pos = 0;
	
	// Encode first half (104 bits)
	encode_mt25_half(msg, &bit_pos, data->first_half, data->first_half_count);
	
	// Pack IODP in the middle (2 bits) - as per SBAS ICD
	pack_bits(msg->data, &bit_pos, data->iodp & 0x03, 2);
	
	// Encode second half (104 bits)
	encode_mt25_half(msg, &bit_pos, data->second_half, data->second_half_count);
}

int mt25_build(decodedSBASMessage *msg) {
	msg->messageType = 25;
	mt25_data_t data;
	
	if (!read_mt25_data(&data)) return 0;
	encode_mt25_data(msg, &data);
	return 1;
}
