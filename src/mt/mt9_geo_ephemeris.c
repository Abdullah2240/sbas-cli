#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "mt9_geo_ephemeris.h"

// MT9 Data Structure - GEO Satellite Ephemeris
typedef struct {
	int reserved;        // 8 bits
	int t0;             // 13 bits, LSB=16s, range 0-86384s
	int ura;            // 4 bits, unitless 0-15
	int xg;             // 30 bits, LSB=0.08m, ±42,949,673m
	int yg;             // 30 bits, LSB=0.08m, ±42,949,673m
	int zg;             // 25 bits, LSB=0.4m, ±6,710,886.4m
	int xg_rate;        // 17 bits, LSB=0.000625m/s, ±40.96m/s
	int yg_rate;        // 17 bits, LSB=0.000625m/s, ±40.96m/s
	int zg_rate;        // 18 bits, LSB=0.004m/s, ±524.288m/s
	int xg_accel;       // 10 bits, LSB=0.0000125m/s², ±0.0064m/s²
	int yg_accel;       // 10 bits, LSB=0.0000125m/s², ±0.0064m/s²
	int zg_accel;       // 10 bits, LSB=0.0000625m/s², ±0.032m/s²
	int agf0;           // 12 bits, LSB=2^-31s, ±0.9537×10^-6s
	int agf1;           // 8 bits, LSB=2^-40s/s, ±1.1642×10^-10s/s
} mt9_data_t;

static void zero_payload(decodedSBASMessage *msg) {
	memset(msg->data, 0, sizeof msg->data);
}

static int read_mt9_data(mt9_data_t *data) {
	printf("Reserved field (0-255): ");
	if (scanf("%d", &data->reserved) != 1 || data->reserved < 0 || data->reserved > 255) {
		printf("ERROR: Reserved must be 0-255.\n");
		return 0;
	}
	
	printf("t0 - Time of Applicability (0-86384s, LSB=16s): ");
	float t0_seconds;
	if (scanf("%f", &t0_seconds) != 1 || t0_seconds < 0 || t0_seconds > 86384) {
		printf("ERROR: t0 must be 0-86384 seconds.\n");
		return 0;
	}
	data->t0 = (int)(t0_seconds / 16.0 + 0.5); // Convert to LSB units
	
	printf("URA - User Range Accuracy (0-15): ");
	if (scanf("%d", &data->ura) != 1 || data->ura < 0 || data->ura > 15) {
		printf("ERROR: URA must be 0-15.\n");
		return 0;
	}
	
	printf("XG ECEF Position (±42949673m, LSB=0.08m): ");
	float xg_meters;
	if (scanf("%f", &xg_meters) != 1 || xg_meters < -42949673 || xg_meters > 42949673) {
		printf("ERROR: XG must be ±42949673m.\n");
		return 0;
	}
	data->xg = (int)(xg_meters / 0.08 + 0.5);
	
	printf("YG ECEF Position (±42949673m, LSB=0.08m): ");
	float yg_meters;
	if (scanf("%f", &yg_meters) != 1 || yg_meters < -42949673 || yg_meters > 42949673) {
		printf("ERROR: YG must be ±42949673m.\n");
		return 0;
	}
	data->yg = (int)(yg_meters / 0.08 + 0.5);
	
	printf("ZG ECEF Position (±6710886.4m, LSB=0.4m): ");
	float zg_meters;
	if (scanf("%f", &zg_meters) != 1 || zg_meters < -6710886.4 || zg_meters > 6710886.4) {
		printf("ERROR: ZG must be ±6710886.4m.\n");
		return 0;
	}
	data->zg = (int)(zg_meters / 0.4 + 0.5);
	
	printf("XG Rate of Change (±40.96m/s, LSB=0.000625m/s): ");
	float xg_rate_ms;
	if (scanf("%f", &xg_rate_ms) != 1 || xg_rate_ms < -40.96 || xg_rate_ms > 40.96) {
		printf("ERROR: XG Rate must be ±40.96m/s.\n");
		return 0;
	}
	data->xg_rate = (int)(xg_rate_ms / 0.000625 + 0.5);
	
	printf("YG Rate of Change (±40.96m/s, LSB=0.000625m/s): ");
	float yg_rate_ms;
	if (scanf("%f", &yg_rate_ms) != 1 || yg_rate_ms < -40.96 || yg_rate_ms > 40.96) {
		printf("ERROR: YG Rate must be ±40.96m/s.\n");
		return 0;
	}
	data->yg_rate = (int)(yg_rate_ms / 0.000625 + 0.5);
	
	printf("ZG Rate of Change (±524.288m/s, LSB=0.004m/s): ");
	float zg_rate_ms;
	if (scanf("%f", &zg_rate_ms) != 1 || zg_rate_ms < -524.288 || zg_rate_ms > 524.288) {
		printf("ERROR: ZG Rate must be ±524.288m/s.\n");
		return 0;
	}
	data->zg_rate = (int)(zg_rate_ms / 0.004 + 0.5);
	
	printf("XG Acceleration (±0.0064m/s², LSB=0.0000125m/s²): ");
	float xg_accel_ms2;
	if (scanf("%f", &xg_accel_ms2) != 1 || xg_accel_ms2 < -0.0064 || xg_accel_ms2 > 0.0064) {
		printf("ERROR: XG Acceleration must be ±0.0064m/s².\n");
		return 0;
	}
	data->xg_accel = (int)(xg_accel_ms2 / 0.0000125 + 0.5);
	
	printf("YG Acceleration (±0.0064m/s², LSB=0.0000125m/s²): ");
	float yg_accel_ms2;
	if (scanf("%f", &yg_accel_ms2) != 1 || yg_accel_ms2 < -0.0064 || yg_accel_ms2 > 0.0064) {
		printf("ERROR: YG Acceleration must be ±0.0064m/s².\n");
		return 0;
	}
	data->yg_accel = (int)(yg_accel_ms2 / 0.0000125 + 0.5);
	
	printf("ZG Acceleration (±0.032m/s², LSB=0.0000625m/s²): ");
	float zg_accel_ms2;
	if (scanf("%f", &zg_accel_ms2) != 1 || zg_accel_ms2 < -0.032 || zg_accel_ms2 > 0.032) {
		printf("ERROR: ZG Acceleration must be ±0.032m/s².\n");
		return 0;
	}
	data->zg_accel = (int)(zg_accel_ms2 / 0.0000625 + 0.5);
	
	printf("aGf0 Clock Offset (±0.9537e-6s, LSB=2^-31s): ");
	float agf0_seconds;
	if (scanf("%f", &agf0_seconds) != 1 || agf0_seconds < -0.9537e-6 || agf0_seconds > 0.9537e-6) {
		printf("ERROR: aGf0 must be ±0.9537e-6s.\n");
		return 0;
	}
	data->agf0 = (int)(agf0_seconds / (1.0/(1ULL<<31)) + 0.5);
	
	printf("aGf1 Clock Drift (±1.1642e-10s/s, LSB=2^-40s/s): ");
	float agf1_ss;
	if (scanf("%f", &agf1_ss) != 1 || agf1_ss < -1.1642e-10 || agf1_ss > 1.1642e-10) {
		printf("ERROR: aGf1 must be ±1.1642e-10s/s.\n");
		return 0;
	}
	data->agf1 = (int)(agf1_ss / (1.0/(1ULL<<40)) + 0.5);
	
	printf("\nMT9 Data Complete\n");
	return 1;
}

static void encode_mt9_data(decodedSBASMessage *msg, mt9_data_t *data) {
	zero_payload(msg);
	
	int bit_pos = 0;
	
	// Pack according to SBAS ICD Figure 5-8 bit order
	// Reserved (8 bits)
	pack_bits(msg->data, &bit_pos, data->reserved & 0xFF, 8);
	
	// t0 (13 bits)
	pack_bits(msg->data, &bit_pos, data->t0 & 0x1FFF, 13);
	
	// URA (4 bits)
	pack_bits(msg->data, &bit_pos, data->ura & 0x0F, 4);
	
	// XG ECEF (30 bits, signed)
	pack_bits(msg->data, &bit_pos, (uint32_t)(data->xg & 0x3FFFFFFF), 30);
	
	// YG ECEF (30 bits, signed)
	pack_bits(msg->data, &bit_pos, (uint32_t)(data->yg & 0x3FFFFFFF), 30);
	
	// ZG ECEF (25 bits, signed)
	pack_bits(msg->data, &bit_pos, (uint32_t)(data->zg & 0x1FFFFFF), 25);
	
	// XG Rate (17 bits, signed)
	pack_bits(msg->data, &bit_pos, (uint32_t)(data->xg_rate & 0x1FFFF), 17);
	
	// YG Rate (17 bits, signed)
	pack_bits(msg->data, &bit_pos, (uint32_t)(data->yg_rate & 0x1FFFF), 17);
	
	// ZG Rate (18 bits, signed)
	pack_bits(msg->data, &bit_pos, (uint32_t)(data->zg_rate & 0x3FFFF), 18);
	
	// XG Acceleration (10 bits, signed)
	pack_bits(msg->data, &bit_pos, (uint32_t)(data->xg_accel & 0x3FF), 10);
	
	// YG Acceleration (10 bits, signed)
	pack_bits(msg->data, &bit_pos, (uint32_t)(data->yg_accel & 0x3FF), 10);
	
	// ZG Acceleration (10 bits, signed)
	pack_bits(msg->data, &bit_pos, (uint32_t)(data->zg_accel & 0x3FF), 10);
	
	// aGf0 (12 bits, signed)
	pack_bits(msg->data, &bit_pos, (uint32_t)(data->agf0 & 0xFFF), 12);
	
	// aGf1 (8 bits, signed)
	pack_bits(msg->data, &bit_pos, (uint32_t)(data->agf1 & 0xFF), 8);
	
	// Total bits: 8+13+4+30+30+25+17+17+18+10+10+10+12+8 = 212 bits
}

int mt9_build(decodedSBASMessage *msg) {
	msg->messageType = 9;
	mt9_data_t data;
	
	printf("\n=== MT9 - GEO Satellite Ephemeris ===\n");
	
	if (!read_mt9_data(&data)) {
		printf("ERROR: Failed to read MT9 data.\n");
		return 0;
	}
	
	encode_mt9_data(msg, &data);
	printf("MT9 message encoded successfully (212 bits).\n");
	
	return 1;
}
