#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "mt26_ionospheric_corrections.h"

// MT26 Data Structure - Ionospheric Grid Point (IGP) data
typedef struct {
	int igp_vertical_delay;  // 9 bits, LSB=0.125m, range 0-63.875m (511=don't use)
	int givei;              // 4 bits, range 0-15 (15=not monitored)
} igp_data_t;

typedef struct {
	int band_number;        // 4 bits, range 0-10
	int block_id;          // 4 bits, range 0-13
	igp_data_t igps[15];   // 15 IGP corrections (13 bits each)
	int iodi;              // 2 bits, range 0-3
} mt26_data_t;

static void zero_payload(decodedSBASMessage *msg) {
	memset(msg->data, 0, sizeof msg->data);
}

static void print_givei_table() {
	printf("GIVEI: 0=0.3m, 1=0.6m, 2=0.9m, 3=1.2m, 4=1.5m, 5=1.8m, 6=2.1m, 7=2.4m, 8=2.7m, 9=3.0m, 10=3.6m, 11=4.5m, 12=6.0m, 13=15.0m, 14=45.0m, 15=Not Monitored\n");
}

static void print_band_block_info() {
	printf("Band Number (0-10): Geographic latitude band\n");
	printf("Block ID (0-13): Longitude block within band\n");
}

static void print_igp_delay_info() {
	printf("IGP Vertical Delay: 0.000-63.875m (LSB=0.125m), 63.875m='Don't Use'\n");
}

static int read_mt26_header(mt26_data_t *data) {
	printf("\n=== Message Type 26 - Ionospheric Delay Corrections ===\n");
	print_band_block_info();
	
	// Read Band Number
	printf("Band Number (0-10): ");
	
	if (scanf("%d", &data->band_number) != 1) {
		printf("ERROR: Invalid input. Please enter a numeric value.\n");
		return 0;
	}
	
	if (data->band_number < 0 || data->band_number > 10) {
		printf("ERROR: Band Number must be between 0 and 10.\n");
		printf("       You entered: %d\n", data->band_number);
		return 0;
	}
	
	// Read Block ID
	printf("Block ID (0-13): ");
	
	if (scanf("%d", &data->block_id) != 1) {
		printf("ERROR: Invalid input. Please enter a numeric value.\n");
		return 0;
	}
	
	if (data->block_id < 0 || data->block_id > 13) {
		printf("ERROR: Block ID must be between 0 and 13.\n");
		printf("       You entered: %d\n", data->block_id);
		return 0;
	}
	
	printf("Selected: Band %d, Block %d\n", data->band_number, data->block_id);
	
	return 1;
}

static int read_igp_data(igp_data_t *igp, int igp_number) {
	printf("\nIGP #%d:\n", igp_number);
	print_igp_delay_info();
	printf("Vertical Delay (0.000-63.875m): ");
	
	float delay_meters;
	if (scanf("%f", &delay_meters) != 1) {
		printf("ERROR: Invalid input. Please enter a numeric value.\n");
		return 0;
	}
	
	if (delay_meters < 0.0 || delay_meters > 63.875) {
		printf("ERROR: IGP Vertical Delay must be between 0.000 and 63.875 meters.\n");
		printf("       You entered: %.3f meters\n", delay_meters);
		return 0;
	}
	
	// Convert to raw value (LSB = 0.125m)
	igp->igp_vertical_delay = (int)(delay_meters / 0.125 + 0.5);
	if (igp->igp_vertical_delay > 511) igp->igp_vertical_delay = 511;
	
	print_givei_table();
	printf("GIVEI (0-15): ");
	
	if (scanf("%d", &igp->givei) != 1) {
		printf("ERROR: Invalid input. Please enter a numeric value.\n");
		return 0;
	}
	
	if (igp->givei < 0 || igp->givei > 15) {
		printf("ERROR: GIVEI must be between 0 and 15.\n");
		printf("       You entered: %d\n", igp->givei);
		return 0;
	}
	
	
	return 1;
}

static int read_mt26_data(mt26_data_t *data) {
	// Read header information
	if (!read_mt26_header(data)) {
		return 0;
	}
	
	// Ask how many IGPs to enter
	int num_igps;
	printf("\nNumber of IGPs to enter (1-15): ");
	if (scanf("%d", &num_igps) != 1 || num_igps < 1 || num_igps > 15) {
		printf("ERROR: Must enter 1-15 IGPs.\n");
		return 0;
	}
	
	// Initialize all IGPs to "don't use" first
	for (int i = 0; i < 15; i++) {
		data->igps[i].igp_vertical_delay = 511; // Don't use
		data->igps[i].givei = 15; // Not monitored
	}
	
	// Read data for specified number of IGPs
	for (int i = 0; i < num_igps; i++) {
		if (!read_igp_data(&data->igps[i], i + 1)) {
			printf("ERROR: Failed to read data for IGP #%d\n", i + 1);
			return 0;
		}
	}
	
	// Read IODI
	printf("\nIODI (0-3): ");
	
	if (scanf("%d", &data->iodi) != 1) {
		printf("ERROR: Invalid input. Please enter a numeric value.\n");
		return 0;
	}
	
	if (data->iodi < 0 || data->iodi > 3) {
		printf("ERROR: IODI must be between 0 and 3.\n");
		printf("       You entered: %d\n", data->iodi);
		return 0;
	}
	
	printf("\nMT26 Data Complete: Band %d, Block %d, IODI %d, IGPs %d\n", 
		   data->band_number, data->block_id, data->iodi, num_igps);
	
	return 1;
}

static void encode_mt26_data(decodedSBASMessage *msg, mt26_data_t *data) {
	zero_payload(msg);
	
	int bit_pos = 0;
	
	// Pack Band Number (4 bits)
	pack_bits(msg->data, &bit_pos, data->band_number & 0x0F, 4);
	
	// Pack Block ID (4 bits)
	pack_bits(msg->data, &bit_pos, data->block_id & 0x0F, 4);
	
	// Pack 15 IGP data blocks (13 bits each = 195 bits total)
	for (int i = 0; i < 15; i++) {
		// IGP Vertical Delay Estimate (9 bits)
		pack_bits(msg->data, &bit_pos, data->igps[i].igp_vertical_delay & 0x1FF, 9);
		
		// GIVEI (4 bits)
		pack_bits(msg->data, &bit_pos, data->igps[i].givei & 0x0F, 4);
	}
	
	// Pack IODI (2 bits)
	pack_bits(msg->data, &bit_pos, data->iodi & 0x03, 2);
	
	// Pack Spare bits (7 bits) - set to 0
	pack_bits(msg->data, &bit_pos, 0, 7);
	
	// Total bits: 4 + 4 + (15 × 13) + 2 + 7 = 212 bits
}

int mt26_build(decodedSBASMessage *msg) {
	msg->messageType = 26;
	mt26_data_t data;
	
	printf("\n=== MT26 - Ionospheric Delay Corrections ===\n");
	
	if (!read_mt26_data(&data)) {
		printf("ERROR: Failed to read MT26 data.\n");
		return 0;
	}
	
	encode_mt26_data(msg, &data);
	printf("MT26 message encoded successfully (212 bits).\n");
	
	return 1;
}
