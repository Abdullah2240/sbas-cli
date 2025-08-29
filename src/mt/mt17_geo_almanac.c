#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "mt17_geo_almanac.h"

typedef struct {
	int data_id;      // 2 bits, 0-3
	int prn_number;   // 8 bits, 0-210 (0 = unused)
	int health_status; // 8 bits
	int xg;           // 15 bits, LSB=2600, ±42,595,800 m
	int yg;           // 15 bits, LSB=2600, ±42,595,800 m
	int zg;           // 9 bits, LSB=26000, ±6,630,000 m
	int xg_rate;      // 3 bits, LSB=10, ±40 m/s
	int yg_rate;      // 3 bits, LSB=10, ±40 m/s
	int zg_rate;      // 4 bits, LSB=60, ±480 m/s
	int t0;           // 11 bits, LSB=64, 0-86,336 s
} geo_almanac_t;

static void zero_payload(decodedSBASMessage *msg) {
	memset(msg->data, 0, sizeof msg->data);
}

static int read_geo_almanac_data(geo_almanac_t satellites[3]) {
	printf("\n=== Message Type 17 - GEO Almanac Data ===\n");
	printf("This message contains almanac data for up to 3 GEO satellites\n\n");
	
	printf("Service Provider IDs: 0=WAAS, 1=EGNOS, 2=MSAS, 3=GAGAN, 4=SDCM, 5=BDSBAS, 6=KASS, 7=A-SBAS, 8=SPAN\n");
	printf("Health bits: 0=Ranging, 1=Precision Corrections, 2=Satellite Status, 4-7=Service Provider ID\n\n");
	
	printf("Enter number of satellites to configure (0-3, remaining will have PRN=0): ");
	int count;
	if (scanf("%d", &count) != 1 || count < 0 || count > 3) {
		printf("Invalid satellite count.\n");
		return 0;
	}
	
	// Initialize all satellites with PRN=0 (unused)
	for (int i = 0; i < 3; i++) {
		satellites[i].data_id = 0;
		satellites[i].prn_number = 0;
		satellites[i].health_status = 0;
		satellites[i].xg = 0;
		satellites[i].yg = 0;
		satellites[i].zg = 0;
		satellites[i].xg_rate = 0;
		satellites[i].yg_rate = 0;
		satellites[i].zg_rate = 0;
		satellites[i].t0 = 0;
	}
	
	for (int i = 0; i < count; i++) {
		printf("\n--- Satellite %d ---\n", i+1);
		
		printf("Data ID (0-3): ");
		if (scanf("%d", &satellites[i].data_id) != 1 || satellites[i].data_id < 0 || satellites[i].data_id > 3) {
			printf("Invalid Data ID. Must be 0-3.\n");
			return 0;
		}
		
		printf("PRN Number (1-210): ");
		if (scanf("%d", &satellites[i].prn_number) != 1 || satellites[i].prn_number < 1 || satellites[i].prn_number > 210) {
			printf("Invalid PRN Number. Must be 1-210.\n");
			return 0;
		}
		
		// Health and Status bits - collect individually
		int ranging, corrections, integrity, service_provider;
		printf("Ranging (0=On, 1=Off): ");
		if (scanf("%d", &ranging) != 1 || ranging < 0 || ranging > 1) {
			printf("Invalid ranging bit. Must be 0 or 1.\n");
			return 0;
		}
		
		printf("Precision Corrections (0=On, 1=Off): ");
		if (scanf("%d", &corrections) != 1 || corrections < 0 || corrections > 1) {
			printf("Invalid corrections bit. Must be 0 or 1.\n");
			return 0;
		}
		
		printf("Satellite Status and Basic Corrections (0=On, 1=Off): ");
		if (scanf("%d", &integrity) != 1 || integrity < 0 || integrity > 1) {
			printf("Invalid integrity bit. Must be 0 or 1.\n");
			return 0;
		}
		
		printf("Service Provider ID (0=WAAS, 1=EGNOS, 2=MSAS, 3=GAGAN, 4=SDCM, 5=BDSBAS, 6=KASS, 7=A-SBAS, 8=SPAN, 9-15=Other): ");
		if (scanf("%d", &service_provider) != 1 || service_provider < 0 || service_provider > 15) {
			printf("Invalid service provider ID. Must be 0-15.\n");
			return 0;
		}
		
		// Pack health and status byte: bits 0-2 are flags, bit 3 reserved (0), bits 4-7 are service provider
		satellites[i].health_status = (ranging & 0x01) | 
		                              ((corrections & 0x01) << 1) | 
		                              ((integrity & 0x01) << 2) | 
		                              ((service_provider & 0x0F) << 4);
		
		printf("XG ECEF position (-42595800 to +42595800 m): ");
		if (scanf("%d", &satellites[i].xg) != 1 || satellites[i].xg < -42595800 || satellites[i].xg > 42595800) {
			printf("Invalid XG. Must be -42595800 to +42595800.\n");
			return 0;
		}
		
		printf("YG ECEF position (-42595800 to +42595800 m): ");
		if (scanf("%d", &satellites[i].yg) != 1 || satellites[i].yg < -42595800 || satellites[i].yg > 42595800) {
			printf("Invalid YG. Must be -42595800 to +42595800.\n");
			return 0;
		}
		
		printf("ZG ECEF position (-6630000 to +6630000 m): ");
		if (scanf("%d", &satellites[i].zg) != 1 || satellites[i].zg < -6630000 || satellites[i].zg > 6630000) {
			printf("Invalid ZG. Must be -6630000 to +6630000.\n");
			return 0;
		}
		
		printf("XG Rate of Change (-30 to +30 m/s, will be quantized to LSB=10): ");
		if (scanf("%d", &satellites[i].xg_rate) != 1 || satellites[i].xg_rate < -30 || satellites[i].xg_rate > 30) {
			printf("Invalid XG Rate. Must be -30 to +30.\n");
			return 0;
		}
		
		printf("YG Rate of Change (-30 to +30 m/s, will be quantized to LSB=10): ");
		if (scanf("%d", &satellites[i].yg_rate) != 1 || satellites[i].yg_rate < -30 || satellites[i].yg_rate > 30) {
			printf("Invalid YG Rate. Must be -30 to +30.\n");
			return 0;
		}
		
		printf("ZG Rate of Change (-420 to +420 m/s, will be quantized to LSB=60): ");
		if (scanf("%d", &satellites[i].zg_rate) != 1 || satellites[i].zg_rate < -420 || satellites[i].zg_rate > 420) {
			printf("Invalid ZG Rate. Must be -420 to +420.\n");
			return 0;
		}
		
		printf("t0 Time of Day (0-86336 s): ");
		if (scanf("%d", &satellites[i].t0) != 1 || satellites[i].t0 < 0 || satellites[i].t0 > 86336) {
			printf("Invalid t0. Must be 0-86336.\n");
			return 0;
		}
	}
	
	return 1;
}

static void encode_geo_almanac(decodedSBASMessage *msg, geo_almanac_t satellites[3]) {
	zero_payload(msg);
	
	int bit_pos = 0;
	
	// Declare variables for all satellites
	int xg_raw, yg_raw, zg_raw, xg_rate_raw, yg_rate_raw, zg_rate_raw;
	
	// Pack First GEO (67 bits) - following Figure 5-11 bit layout
	// Data ID (2 bits)
	pack_bits(msg->data, &bit_pos, satellites[0].data_id & 0x03, 2);
	// PRN Number (8 bits)
	pack_bits(msg->data, &bit_pos, satellites[0].prn_number & 0xFF, 8);
	// Health and Status (8 bits)
	pack_bits(msg->data, &bit_pos, satellites[0].health_status & 0xFF, 8);
	// XG (15 bits, LSB=2600, signed)
	xg_raw = satellites[0].xg / 2600;
	xg_raw = clamp(xg_raw, -16384, 16383);
	pack_bits(msg->data, &bit_pos, (uint32_t)(xg_raw & 0x7FFF), 15);
	// YG (15 bits, LSB=2600, signed)
	yg_raw = satellites[0].yg / 2600;
	yg_raw = clamp(yg_raw, -16384, 16383);
	pack_bits(msg->data, &bit_pos, (uint32_t)(yg_raw & 0x7FFF), 15);
	// ZG (9 bits, LSB=26000, signed)
	zg_raw = satellites[0].zg / 26000;
	zg_raw = clamp(zg_raw, -256, 255);
	pack_bits(msg->data, &bit_pos, (uint32_t)(zg_raw & 0x1FF), 9);
	// XG Rate (3 bits, LSB=10, signed)
	xg_rate_raw = satellites[0].xg_rate / 10;
	xg_rate_raw = clamp(xg_rate_raw, -4, 3);
	pack_bits(msg->data, &bit_pos, (uint32_t)(xg_rate_raw & 0x07), 3);
	// YG Rate (3 bits, LSB=10, signed)
	yg_rate_raw = satellites[0].yg_rate / 10;
	yg_rate_raw = clamp(yg_rate_raw, -4, 3);
	pack_bits(msg->data, &bit_pos, (uint32_t)(yg_rate_raw & 0x07), 3);
	// ZG Rate (4 bits, LSB=60, signed)
	zg_rate_raw = satellites[0].zg_rate / 60;
	zg_rate_raw = clamp(zg_rate_raw, -8, 7);
	pack_bits(msg->data, &bit_pos, (uint32_t)(zg_rate_raw & 0x0F), 4);
	
	// Pack Second GEO (67 bits)
	pack_bits(msg->data, &bit_pos, satellites[1].data_id & 0x03, 2);
	pack_bits(msg->data, &bit_pos, satellites[1].prn_number & 0xFF, 8);
	pack_bits(msg->data, &bit_pos, satellites[1].health_status & 0xFF, 8);
	// XG (15 bits, LSB=2600, signed)
	xg_raw = satellites[1].xg / 2600;
	xg_raw = clamp(xg_raw, -16384, 16383);
	pack_bits(msg->data, &bit_pos, (uint32_t)(xg_raw & 0x7FFF), 15);
	// YG (15 bits, LSB=2600, signed)
	yg_raw = satellites[1].yg / 2600;
	yg_raw = clamp(yg_raw, -16384, 16383);
	pack_bits(msg->data, &bit_pos, (uint32_t)(yg_raw & 0x7FFF), 15);
	// ZG (9 bits, LSB=26000, signed)
	zg_raw = satellites[1].zg / 26000;
	zg_raw = clamp(zg_raw, -256, 255);
	pack_bits(msg->data, &bit_pos, (uint32_t)(zg_raw & 0x1FF), 9);
	// XG Rate (3 bits, LSB=10, signed)
	xg_rate_raw = satellites[1].xg_rate / 10;
	xg_rate_raw = clamp(xg_rate_raw, -4, 3);
	pack_bits(msg->data, &bit_pos, (uint32_t)(xg_rate_raw & 0x07), 3);
	// YG Rate (3 bits, LSB=10, signed)
	yg_rate_raw = satellites[1].yg_rate / 10;
	yg_rate_raw = clamp(yg_rate_raw, -4, 3);
	pack_bits(msg->data, &bit_pos, (uint32_t)(yg_rate_raw & 0x07), 3);
	// ZG Rate (4 bits, LSB=60, signed)
	zg_rate_raw = satellites[1].zg_rate / 60;
	zg_rate_raw = clamp(zg_rate_raw, -8, 7);
	pack_bits(msg->data, &bit_pos, (uint32_t)(zg_rate_raw & 0x0F), 4);
	
	// Pack Third GEO (67 bits)
	pack_bits(msg->data, &bit_pos, satellites[2].data_id & 0x03, 2);
	pack_bits(msg->data, &bit_pos, satellites[2].prn_number & 0xFF, 8);
	pack_bits(msg->data, &bit_pos, satellites[2].health_status & 0xFF, 8);
	// XG (15 bits, LSB=2600, signed)
	xg_raw = satellites[2].xg / 2600;
	xg_raw = clamp(xg_raw, -16384, 16383);
	pack_bits(msg->data, &bit_pos, (uint32_t)(xg_raw & 0x7FFF), 15);
	// YG (15 bits, LSB=2600, signed)
	yg_raw = satellites[2].yg / 2600;
	yg_raw = clamp(yg_raw, -16384, 16383);
	pack_bits(msg->data, &bit_pos, (uint32_t)(yg_raw & 0x7FFF), 15);
	// ZG (9 bits, LSB=26000, signed)
	zg_raw = satellites[2].zg / 26000;
	zg_raw = clamp(zg_raw, -256, 255);
	pack_bits(msg->data, &bit_pos, (uint32_t)(zg_raw & 0x1FF), 9);
	// XG Rate (3 bits, LSB=10, signed)
	xg_rate_raw = satellites[2].xg_rate / 10;
	xg_rate_raw = clamp(xg_rate_raw, -4, 3);
	pack_bits(msg->data, &bit_pos, (uint32_t)(xg_rate_raw & 0x07), 3);
	// YG Rate (3 bits, LSB=10, signed)
	yg_rate_raw = satellites[2].yg_rate / 10;
	yg_rate_raw = clamp(yg_rate_raw, -4, 3);
	pack_bits(msg->data, &bit_pos, (uint32_t)(yg_rate_raw & 0x07), 3);
	// ZG Rate (4 bits, LSB=60, signed)
	zg_rate_raw = satellites[2].zg_rate / 60;
	zg_rate_raw = clamp(zg_rate_raw, -8, 7);
	pack_bits(msg->data, &bit_pos, (uint32_t)(zg_rate_raw & 0x0F), 4);
	
	// Pack t0 Time of Day (11 bits) - shared for all satellites as shown in Figure 5-11
	uint32_t t0_raw = (uint32_t)(satellites[0].t0 / 64);
	pack_bits(msg->data, &bit_pos, t0_raw & 0x7FF, 11);
	
	// Total: 67+67+67+11 = 212 bits (no spare bits needed)
}

int mt17_build(decodedSBASMessage *msg) {
	msg->messageType = 17;
	geo_almanac_t satellites[3];
	
	if (!read_geo_almanac_data(satellites)) return 0;
	encode_geo_almanac(msg, satellites);
	return 1;
}
