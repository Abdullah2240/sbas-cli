#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "mt7_degradation_factors.h"

static void zero_payload(decodedSBASMessage *msg) {
	memset(msg->data, 0, sizeof msg->data);
}

static int read_degradation_data(int *iodp, int *tlat, int ai[51]) {
	printf("\n=== Message Type 7 - Fast Correction Degradation Factors ===\n");
	printf("This message contains IODP, system latency, and degradation factors for all 51 satellites\n");
	
	printf("Enter IODP (0-3, must match Message Type 1): ");
	if (scanf("%d", iodp) != 1 || *iodp < 0 || *iodp > 3) {
		printf("Invalid IODP. Must be 0-3.\n");
		return 0;
	}
	
	printf("Enter System Latency tlat (0-15, in seconds): ");
	if (scanf("%d", tlat) != 1 || *tlat < 0 || *tlat > 15) {
		printf("Invalid tlat. Must be 0-15.\n");
		return 0;
	}
	
	// Initialize all degradation factors to default value
	for (int i = 0; i < 51; i++) {
		ai[i] = 15; // Default to maximum degradation
	}
	
	printf("\nEnter number of satellites to set degradation factor for (0-51, remaining default to 15): ");
	int count;
	if (scanf("%d", &count) != 1 || count < 0 || count > 51) {
		printf("Invalid satellite count.\n");
		return 0;
	}
	
	printf("\nUDRE Degradation Factor Reference:\n");
	printf("0: 0.00000 m/s²  1: 0.00005 m/s²  2: 0.00009 m/s²  3: 0.00012 m/s²\n");
	printf("4: 0.00015 m/s²  5: 0.00020 m/s²  6: 0.00030 m/s²  7: 0.00045 m/s²\n");
	printf("8: 0.00060 m/s²  9: 0.00090 m/s² 10: 0.00150 m/s² 11: 0.00210 m/s²\n");
	printf("12: 0.00270 m/s² 13: 0.00330 m/s² 14: 0.00460 m/s² 15: 0.00580 m/s²\n\n");
	
	for (int i = 0; i < count; i++) {
		int sat_num;
		printf("Satellite %d of %d:\n", i+1, count);
		printf("  Satellite number (1-51): ");
		if (scanf("%d", &sat_num) != 1 || sat_num < 1 || sat_num > 51) {
			printf("Invalid satellite number. Must be 1-51.\n");
			return 0;
		}
		
		printf("  UDRE Degradation Factor Indicator (0-15): ");
		if (scanf("%d", &ai[sat_num-1]) != 1 || ai[sat_num-1] < 0 || ai[sat_num-1] > 15) {
			printf("Invalid degradation factor. Must be 0-15.\n");
			return 0;
		}
	}
	
	return 1;
}

static void encode_degradation_info(decodedSBASMessage *msg, int iodp, int tlat, int ai[51]) {
	zero_payload(msg);
	
	int bit_pos = 0;
	
	// Pack System Latency tlat (4 bits)
	pack_bits(msg->data, &bit_pos, tlat & 0x0F, 4);
	
	// Pack IODP (2 bits)
	pack_bits(msg->data, &bit_pos, iodp & 0x03, 2);
	
	// Pack spare bits (2 bits, set to 0)
	pack_bits(msg->data, &bit_pos, 0, 2);
	
	// Pack 51 UDRE degradation factor indicators (4 bits each)
	for (int i = 0; i < 51; i++) {
		pack_bits(msg->data, &bit_pos, ai[i] & 0x0F, 4);
	}
}

int mt7_build(decodedSBASMessage *msg) {
	msg->messageType = 7;
	int iodp, tlat;
	int ai[51]; // UDRE degradation factor indicators for all 51 satellites
	
	if (!read_degradation_data(&iodp, &tlat, ai)) return 0;
	encode_degradation_info(msg, iodp, tlat, ai);
	return 1;
}
