#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include "mt12_network_time.h"

// MT12 data structure for UTC offset parameters
typedef struct {
    // UTC offset polynomial coefficients
    double a1_snt;      // First order term (s/s)
    double a0_snt;      // Constant term (s)
    
    // Reference time parameters
    int t0t;            // Reference time of UTC data (s)
    int wn_t;           // Reference week number (week)
    
    // Leap second parameters
    int delta_tls;      // Current leap second offset (s)
    int wn_lsf;         // Week number of future leap second (week)
    int dn;             // Day number of future leap second (1-7)
    int delta_tlsf;     // Future leap second offset (s)
    
    // Time reference
    int utc_standard;   // UTC standard identifier (0-7)
    int tow;            // GPS Time of Week (s)
    int wn;             // GPS Week Number (week)
} mt12_data_t;

// UTC Standard names for user reference
static const char* utc_standard_names[] = {
    "Japanese NICT",
    "U.S. NIST", 
    "U.S. Naval Observatory USNO",
    "International BIPM",
    "European Laboratory (TBD)",
    "Chinese NTSC",
    "Reserved",
    "UTC not provided"
};

static int read_mt12_data(mt12_data_t *data) {
    printf("=== MT12 - SBAS Network Time/UTC Offset Parameters ===\n");
    
    // A1SNT coefficient
    printf("A1SNT - First order coefficient (±7.45e-9 s/s): ");
    if (scanf("%lf", &data->a1_snt) != 1) {
        printf("Invalid A1SNT value.\n");
        return 0;
    }
    data->a1_snt = clamp(data->a1_snt, -7.45e-9, 7.45e-9);
    
    // A0SNT coefficient  
    printf("A0SNT - Constant coefficient (±1 s): ");
    if (scanf("%lf", &data->a0_snt) != 1) {
        printf("Invalid A0SNT value.\n");
        return 0;
    }
    data->a0_snt = clamp(data->a0_snt, -1.0, 1.0);
    
    // Reference time t0t
    printf("t0t - Reference time (0-602112 s, LSB=4096s): ");
    if (scanf("%d", &data->t0t) != 1 || data->t0t < 0 || data->t0t > 602112) {
        printf("Invalid t0t. Must be 0-602112 s.\n");
        return 0;
    }
    
    // Reference week number
    printf("WNt - Reference week number (0-255): ");
    if (scanf("%d", &data->wn_t) != 1 || data->wn_t < 0 || data->wn_t > 255) {
        printf("Invalid WNt. Must be 0-255.\n");
        return 0;
    }
    
    // Current leap second offset
    printf("ΔtLS - Current leap second offset (±128 s): ");
    if (scanf("%d", &data->delta_tls) != 1 || data->delta_tls < -128 || data->delta_tls > 127) {
        printf("Invalid ΔtLS. Must be ±128 s.\n");
        return 0;
    }
    
    // Future leap second week
    printf("WNLSF - Future leap second week (0-255): ");
    if (scanf("%d", &data->wn_lsf) != 1 || data->wn_lsf < 0 || data->wn_lsf > 255) {
        printf("Invalid WNLSF. Must be 0-255.\n");
        return 0;
    }
    
    // Day number for future leap second
    printf("DN - Day number for future leap second (1-7): ");
    if (scanf("%d", &data->dn) != 1 || data->dn < 1 || data->dn > 7) {
        printf("Invalid DN. Must be 1-7.\n");
        return 0;
    }
    
    // Future leap second offset
    printf("ΔtLSF - Future leap second offset (±128 s): ");
    if (scanf("%d", &data->delta_tlsf) != 1 || data->delta_tlsf < -128 || data->delta_tlsf > 127) {
        printf("Invalid ΔtLSF. Must be ±128 s.\n");
        return 0;
    }
    
    // UTC standard identifier
    printf("UTC Standard Identifier (0-7):\n");
    for (int i = 0; i < 8; i++) {
        printf("  %d: %s\n", i, utc_standard_names[i]);
    }
    printf("Select UTC standard (0-7): ");
    if (scanf("%d", &data->utc_standard) != 1 || data->utc_standard < 0 || data->utc_standard > 7) {
        printf("Invalid UTC standard. Must be 0-7.\n");
        return 0;
    }
    
    // GPS Time of Week
    printf("TOW - GPS Time of Week (0-604799 s): ");
    if (scanf("%d", &data->tow) != 1 || data->tow < 0 || data->tow > 604799) {
        printf("Invalid TOW. Must be 0-604799 s.\n");
        return 0;
    }
    
    // GPS Week Number
    printf("WN - GPS Week Number (0-1023): ");
    if (scanf("%d", &data->wn) != 1 || data->wn < 0 || data->wn > 1023) {
        printf("Invalid WN. Must be 0-1023.\n");
        return 0;
    }
    
    return 1;
}

static void encode_mt12_data(decodedSBASMessage *msg, const mt12_data_t *data) {
    int bit_pos = 0;
    
    // Convert floating point values to scaled integers
    // A1SNT: 24 bits, LSB = 2^-50, signed
    long long a1_scaled = (long long)round(data->a1_snt / pow(2, -50));
    a1_scaled = clamp(a1_scaled, -(1LL << 23), (1LL << 23) - 1);
    pack_bits(msg->data, &bit_pos, (int)a1_scaled & 0xFFFFFF, 24);
    
    // A0SNT: 32 bits, LSB = 2^-30, signed  
    long long a0_scaled = (long long)round(data->a0_snt / pow(2, -30));
    a0_scaled = clamp(a0_scaled, -(1LL << 31), (1LL << 31) - 1);
    pack_bits(msg->data, &bit_pos, (int)(a0_scaled & 0xFFFFFFFF), 32);
    
    // t0t: 8 bits, LSB = 2^12 = 4096s
    int t0t_scaled = data->t0t / 4096;
    t0t_scaled = clamp(t0t_scaled, 0, 255);
    pack_bits(msg->data, &bit_pos, t0t_scaled, 8);
    
    // WNt: 8 bits, LSB = 1
    pack_bits(msg->data, &bit_pos, data->wn_t & 0xFF, 8);
    
    // ΔtLS: 8 bits, LSB = 1, signed
    int delta_tls_val = data->delta_tls + 128; // Convert to unsigned
    pack_bits(msg->data, &bit_pos, delta_tls_val & 0xFF, 8);
    
    // WNLSF: 8 bits, LSB = 1
    pack_bits(msg->data, &bit_pos, data->wn_lsf & 0xFF, 8);
    
    // DN: 8 bits, LSB = 1
    pack_bits(msg->data, &bit_pos, data->dn & 0xFF, 8);
    
    // ΔtLSF: 8 bits, LSB = 1, signed
    int delta_tlsf_val = data->delta_tlsf + 128; // Convert to unsigned
    pack_bits(msg->data, &bit_pos, delta_tlsf_val & 0xFF, 8);
    
    // UTC Standard Identifier: 3 bits
    pack_bits(msg->data, &bit_pos, data->utc_standard & 0x7, 3);
    
    // TOW: 20 bits, LSB = 1
    pack_bits(msg->data, &bit_pos, data->tow & 0xFFFFF, 20);
    
    // WN: 10 bits, LSB = 1
    pack_bits(msg->data, &bit_pos, data->wn & 0x3FF, 10);
    
    // Spare bits: 75 bits (all zeros)
    for (int i = 0; i < 75; i++) {
        pack_bits(msg->data, &bit_pos, 0, 1);
    }
    
    printf("MT12 encoded: %d bits total\n", bit_pos);
}

int mt12_build(decodedSBASMessage *msg) {
    msg->messageType = 12;
    
    mt12_data_t data;
    if (!read_mt12_data(&data)) {
        return 0;
    }
    
    encode_mt12_data(msg, &data);
    return 1;
}
