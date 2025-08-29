#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "mt2_mt3_mt4_mt5_fast_corrections.h"

static void zero_payload(decodedSBASMessage *msg) {
	memset(msg->data, 0, sizeof msg->data);
}

static int read_fast_correction_data(int mt, int *iodp, int *iodf, float prc[], int udrei[], int *count) {
	printf("\n=== Message Type %d - Fast Corrections ===\n", mt);
	
	// Determine satellite range based on message type
	int start_sat, max_sats;
	switch (mt) {
		case 2: start_sat = 1;  max_sats = 13; printf("Satellites 1-13 (first 13 in PRN mask)\n"); break;
		case 3: start_sat = 14; max_sats = 13; printf("Satellites 14-26 in PRN mask\n"); break;
		case 4: start_sat = 27; max_sats = 13; printf("Satellites 27-39 in PRN mask\n"); break;
		case 5: start_sat = 40; max_sats = 12; printf("Satellites 40-51 in PRN mask\n"); break;
		default: return 0;
	}
	
	printf("Enter IODP (0-3, must match Message Type 1): ");
	if (scanf("%d", iodp) != 1 || *iodp < 0 || *iodp > 3) {
		printf("Invalid IODP. Must be 0-3.\n");
		return 0;
	}
	
	printf("Enter IODF%d (0-3, 3=alert condition): ", mt);
	if (scanf("%d", iodf) != 1 || *iodf < 0 || *iodf > 3) {
		printf("Invalid IODF. Must be 0-3.\n");
		return 0;
	}
	
	printf("Enter number of satellites to include (0-%d, remaining will default to PRC=0, UDRE=15): ", max_sats);
	if (scanf("%d", count) != 1 || *count < 0 || *count > max_sats) {
		printf("Invalid satellite count.\n");
		return 0;
	}
	
	// Initialize all arrays with default values first
	for (int i = 0; i < 13; i++) {
		prc[i] = 0.0f;  // Default fast correction to 0
		udrei[i] = 15;   // Default UDRE to 15
	}
	
	for (int i = 0; i < *count; i++) {
		printf("\nSatellite %d:\n", start_sat + i);
		
		printf("  Fast Correction PRC (-256.000 to +255.875 meters): ");
		if (scanf("%f", &prc[i]) != 1) {
			printf("Invalid PRC value.\n");
			return 0;
		}
		
		if (prc[i] < -256.0f || prc[i] > 255.875f) {
			printf("  Warning: PRC out of range, will set UDREI=15 (Do Not Use)\n");
			udrei[i] = 15;
		} else {
			printf("  UDREI (0-15, 14=Not Monitored, 15=Do Not Use): ");
			if (scanf("%d", &udrei[i]) != 1 || udrei[i] < 0 || udrei[i] > 15) {
				printf("Invalid UDREI. Must be 0-15.\n");
				return 0;
			}
		}
	}
	
	// Always encode 13 satellites for consistent message format
	*count = 13;
	
	return 1;
}

static void encode_fast_corrections(decodedSBASMessage *msg, int iodp, int iodf, float prc[], int udrei[], int count __attribute__((unused))) {
	zero_payload(msg);
	
	int bit_pos = 0;
	
	// Pack IODF (2 bits) first
	pack_bits(msg->data, &bit_pos, iodf & 0x03, 2);
	
	// Pack IODP (2 bits) second
	pack_bits(msg->data, &bit_pos, iodp & 0x03, 2);
	
	// Pack 13 12-bit fast corrections
	for (int i = 0; i < 13; i++) {
		// Convert PRC to 12-bit signed integer (0.125m resolution)
		int prc_raw;
		if (prc[i] < -256.0f || prc[i] > 255.875f || udrei[i] == 15) {
			prc_raw = 0; // Set to 0 when Do Not Use
		} else {
			prc_raw = (int)(prc[i] / 0.125f);
			prc_raw = clamp(prc_raw, -2048, 2047); // 12-bit signed range
		}
		
		// Pack 12-bit PRC (handle two's complement for negative values)
		uint32_t prc_bits = (uint32_t)(prc_raw & 0x0FFF);
		pack_bits(msg->data, &bit_pos, prc_bits, 12);
	}
	
	// Pack 13 4-bit UDREs
	for (int i = 0; i < 13; i++) {
		pack_bits(msg->data, &bit_pos, udrei[i] & 0x0F, 4);
	}
}

int mt2_build(decodedSBASMessage *msg) {
	msg->messageType = 2;
	int iodp, iodf, udrei[13];
	float prc[13];
	int count;
	
	if (!read_fast_correction_data(2, &iodp, &iodf, prc, udrei, &count)) return 0;
	encode_fast_corrections(msg, iodp, iodf, prc, udrei, count);
	return 1;
}

int mt3_build(decodedSBASMessage *msg) {
	msg->messageType = 3;
	int iodp, iodf, udrei[13];
	float prc[13];
	int count;
	
	if (!read_fast_correction_data(3, &iodp, &iodf, prc, udrei, &count)) return 0;
	encode_fast_corrections(msg, iodp, iodf, prc, udrei, count);
	return 1;
}

int mt4_build(decodedSBASMessage *msg) {
	msg->messageType = 4;
	int iodp, iodf, udrei[13];
	float prc[13];
	int count;
	
	if (!read_fast_correction_data(4, &iodp, &iodf, prc, udrei, &count)) return 0;
	encode_fast_corrections(msg, iodp, iodf, prc, udrei, count);
	return 1;
}

int mt5_build(decodedSBASMessage *msg) {
	msg->messageType = 5;
	int iodp, iodf, udrei[12];
	float prc[12];
	int count;
	
	if (!read_fast_correction_data(5, &iodp, &iodf, prc, udrei, &count)) return 0;
	encode_fast_corrections(msg, iodp, iodf, prc, udrei, count);
	return 1;
}
