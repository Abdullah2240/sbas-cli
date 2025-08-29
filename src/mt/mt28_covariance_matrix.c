#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "mt28_covariance_matrix.h"

// MT28 Data Structure - Covariance Matrix Elements for one satellite
typedef struct {
	int prn_mask;        // 6 bits, 0-51
	int scale_exponent;  // 3 bits, 0-7
	int e11, e22, e33, e44;  // 9 bits each, 0-511
	int e12, e13, e14, e23, e24, e34;  // 10 bits each, ±512
} satellite_covariance_t;

typedef struct {
	int iodp;            // 2 bits, 0-3
	satellite_covariance_t satellites[2];  // Two satellites per message
} mt28_data_t;

static void zero_payload(decodedSBASMessage *msg) {
	memset(msg->data, 0, sizeof msg->data);
}

static int read_satellite_covariance(satellite_covariance_t *sat, int sat_num) {
	printf("\nSatellite %d Covariance Data:\n", sat_num);
	
	printf("PRN Mask Number (0-51): ");
	if (scanf("%d", &sat->prn_mask) != 1 || sat->prn_mask < 0 || sat->prn_mask > 51) {
		printf("ERROR: PRN Mask must be 0-51.\n");
		return 0;
	}
	
	printf("Scale Exponent (0-7): ");
	if (scanf("%d", &sat->scale_exponent) != 1 || sat->scale_exponent < 0 || sat->scale_exponent > 7) {
		printf("ERROR: Scale Exponent must be 0-7.\n");
		return 0;
	}
	
	// Diagonal elements E1,1 E2,2 E3,3 E4,4 (9 bits each, 0-511)
	printf("E1,1 (0-511): ");
	if (scanf("%d", &sat->e11) != 1 || sat->e11 < 0 || sat->e11 > 511) {
		printf("ERROR: E1,1 must be 0-511.\n");
		return 0;
	}
	
	printf("E2,2 (0-511): ");
	if (scanf("%d", &sat->e22) != 1 || sat->e22 < 0 || sat->e22 > 511) {
		printf("ERROR: E2,2 must be 0-511.\n");
		return 0;
	}
	
	printf("E3,3 (0-511): ");
	if (scanf("%d", &sat->e33) != 1 || sat->e33 < 0 || sat->e33 > 511) {
		printf("ERROR: E3,3 must be 0-511.\n");
		return 0;
	}
	
	printf("E4,4 (0-511): ");
	if (scanf("%d", &sat->e44) != 1 || sat->e44 < 0 || sat->e44 > 511) {
		printf("ERROR: E4,4 must be 0-511.\n");
		return 0;
	}
	
	// Off-diagonal elements E1,2 E1,3 E1,4 E2,3 E2,4 E3,4 (10 bits each, ±512)
	printf("E1,2 (-512 to +512): ");
	if (scanf("%d", &sat->e12) != 1 || sat->e12 < -512 || sat->e12 > 512) {
		printf("ERROR: E1,2 must be -512 to +512.\n");
		return 0;
	}
	
	printf("E1,3 (-512 to +512): ");
	if (scanf("%d", &sat->e13) != 1 || sat->e13 < -512 || sat->e13 > 512) {
		printf("ERROR: E1,3 must be -512 to +512.\n");
		return 0;
	}
	
	printf("E1,4 (-512 to +512): ");
	if (scanf("%d", &sat->e14) != 1 || sat->e14 < -512 || sat->e14 > 512) {
		printf("ERROR: E1,4 must be -512 to +512.\n");
		return 0;
	}
	
	printf("E2,3 (-512 to +512): ");
	if (scanf("%d", &sat->e23) != 1 || sat->e23 < -512 || sat->e23 > 512) {
		printf("ERROR: E2,3 must be -512 to +512.\n");
		return 0;
	}
	
	printf("E2,4 (-512 to +512): ");
	if (scanf("%d", &sat->e24) != 1 || sat->e24 < -512 || sat->e24 > 512) {
		printf("ERROR: E2,4 must be -512 to +512.\n");
		return 0;
	}
	
	printf("E3,4 (-512 to +512): ");
	if (scanf("%d", &sat->e34) != 1 || sat->e34 < -512 || sat->e34 > 512) {
		printf("ERROR: E3,4 must be -512 to +512.\n");
		return 0;
	}
	
	return 1;
}

static int read_mt28_data(mt28_data_t *data) {
	printf("IODP (0-3, must match MT1): ");
	if (scanf("%d", &data->iodp) != 1 || data->iodp < 0 || data->iodp > 3) {
		printf("ERROR: IODP must be 0-3.\n");
		return 0;
	}
	
	// Read data for two satellites
	for (int i = 0; i < 2; i++) {
		if (!read_satellite_covariance(&data->satellites[i], i + 1)) {
			return 0;
		}
	}
	
	printf("\nMT28 Data Complete: IODP %d, 2 satellites\n", data->iodp);
	return 1;
}

static void encode_mt28_data(decodedSBASMessage *msg, mt28_data_t *data) {
	zero_payload(msg);
	
	int bit_pos = 0;
	
	// Pack IODP (2 bits)
	pack_bits(msg->data, &bit_pos, data->iodp & 0x03, 2);
	
	// Pack data for two satellites
	for (int i = 0; i < 2; i++) {
		satellite_covariance_t *sat = &data->satellites[i];
		
		// PRN Mask Number (6 bits)
		pack_bits(msg->data, &bit_pos, sat->prn_mask & 0x3F, 6);
		
		// Scale Exponent (3 bits)
		pack_bits(msg->data, &bit_pos, sat->scale_exponent & 0x07, 3);
		
		// Diagonal elements (9 bits each)
		pack_bits(msg->data, &bit_pos, sat->e11 & 0x1FF, 9);
		pack_bits(msg->data, &bit_pos, sat->e22 & 0x1FF, 9);
		pack_bits(msg->data, &bit_pos, sat->e33 & 0x1FF, 9);
		pack_bits(msg->data, &bit_pos, sat->e44 & 0x1FF, 9);
		
		// Off-diagonal elements (10 bits each, signed)
		pack_bits(msg->data, &bit_pos, (uint32_t)(sat->e12 & 0x3FF), 10);
		pack_bits(msg->data, &bit_pos, (uint32_t)(sat->e13 & 0x3FF), 10);
		pack_bits(msg->data, &bit_pos, (uint32_t)(sat->e14 & 0x3FF), 10);
		pack_bits(msg->data, &bit_pos, (uint32_t)(sat->e23 & 0x3FF), 10);
		pack_bits(msg->data, &bit_pos, (uint32_t)(sat->e24 & 0x3FF), 10);
		pack_bits(msg->data, &bit_pos, (uint32_t)(sat->e34 & 0x3FF), 10);
	}
	
	// Total bits: 2 + 2×(6+3+4×9+6×10) = 2 + 2×(9+36+60) = 2 + 210 = 212 bits
}

int mt28_build(decodedSBASMessage *msg) {
	msg->messageType = 28;
	mt28_data_t data;
	
	printf("\n=== MT28 - Clock-Ephemeris Covariance Matrix ===\n");
	
	if (!read_mt28_data(&data)) {
		printf("ERROR: Failed to read MT28 data.\n");
		return 0;
	}
	
	encode_mt28_data(msg, &data);
	printf("MT28 message encoded successfully (212 bits).\n");
	
	return 1;
}
