#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "mt6_integrity_info.h"

static void zero_payload(decodedSBASMessage *msg) {
	memset(msg->data, 0, sizeof msg->data);
}

static int read_integrity_data(int iodf[4], int udrei[51]) {
	printf("\n=== Message Type 6 - Integrity Information ===\n");
	printf("This message contains IODFs for MT2-5 and UDREIs for all 51 satellites\n");
	
	// Read IODFs for Message Types 2-5
	for (int mt = 2; mt <= 5; mt++) {
		printf("Enter IODF%d (0-3, must match corresponding MT%d): ", mt, mt);
		if (scanf("%d", &iodf[mt-2]) != 1 || iodf[mt-2] < 0 || iodf[mt-2] > 3) {
			printf("Invalid IODF%d. Must be 0-3.\n", mt);
			return 0;
		}
	}
	
	// Initialize all UDREIs to default value
	for (int i = 0; i < 51; i++) {
		udrei[i] = 15; // Default to "Do Not Use"
	}
	
	printf("\nEnter number of satellites to set UDREI for (0-51, remaining default to 15): ");
	int count;
	if (scanf("%d", &count) != 1 || count < 0 || count > 51) {
		printf("Invalid satellite count.\n");
		return 0;
	}
	
	for (int i = 0; i < count; i++) {
		int sat_num;
		printf("\nSatellite %d of %d:\n", i+1, count);
		printf("  Satellite number (1-51): ");
		if (scanf("%d", &sat_num) != 1 || sat_num < 1 || sat_num > 51) {
			printf("Invalid satellite number. Must be 1-51.\n");
			return 0;
		}
		
		printf("  UDREI (0-15, 14=Not Monitored, 15=Do Not Use): ");
		if (scanf("%d", &udrei[sat_num-1]) != 1 || udrei[sat_num-1] < 0 || udrei[sat_num-1] > 15) {
			printf("Invalid UDREI. Must be 0-15.\n");
			return 0;
		}
	}
	
	return 1;
}

static void encode_integrity_info(decodedSBASMessage *msg, int iodf[4], int udrei[51]) {
	zero_payload(msg);
	
	int bit_pos = 0;
	
	// Pack 4 IODFs (2 bits each) for Message Types 2-5
	for (int i = 0; i < 4; i++) {
		pack_bits(msg->data, &bit_pos, iodf[i] & 0x03, 2);
	}
	
	// Pack 51 UDREIs (4 bits each)
	for (int i = 0; i < 51; i++) {
		pack_bits(msg->data, &bit_pos, udrei[i] & 0x0F, 4);
	}
}

int mt6_build(decodedSBASMessage *msg) {
	msg->messageType = 6;
	int iodf[4]; // IODFs for MT2, MT3, MT4, MT5
	int udrei[51]; // UDREIs for all 51 satellites
	
	if (!read_integrity_data(iodf, udrei)) return 0;
	encode_integrity_info(msg, iodf, udrei);
	return 1;
}
