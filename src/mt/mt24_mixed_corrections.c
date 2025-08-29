#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "mt24_mixed_corrections.h"

// MT24 Fast Corrections Data (first 106 bits)
typedef struct {
    int iodp;           // 2 bits, 0-3
    int block_id;       // 2 bits, 0-3 (indicates MT2/3/4/5 type)
    int iodf;           // 2 bits, 0-3
    float prc[6];       // Fast corrections for 6 satellites (12 bits each)
    int udrei[6];       // UDRE indicators for 6 satellites (4 bits each)
} mt24_fast_t;

// MT24 Long-term Corrections Data (last 106 bits - half of MT25)
typedef struct {
    int velocity_code;  // 1 bit
    int prn_mask;       // 6 bits, 0-51
    int iod;            // 8 bits
    float delta_x;      // Position correction X (11 bits, LSB=0.125m)
    float delta_y;      // Position correction Y (11 bits, LSB=0.125m)
    float delta_z;      // Position correction Z (11 bits, LSB=0.125m)
    int delta_af0;      // Clock offset correction (11 bits, LSB=2^-31s)
    int delta_x_rate;   // Velocity correction X (8 bits, LSB=2^-11 m/s)
    int delta_y_rate;   // Velocity correction Y (8 bits, LSB=2^-11 m/s)
    int delta_z_rate;   // Velocity correction Z (8 bits, LSB=2^-11 m/s)
    int delta_af1;      // Clock drift correction (8 bits, LSB=2^-39 s/s)
    int t0;             // Time of applicability (13 bits, LSB=16s)
} mt24_longterm_t;

typedef struct {
    mt24_fast_t fast;
    mt24_longterm_t longterm;
} mt24_data_t;

static int read_fast_corrections(mt24_fast_t *fast) {
    printf("=== Fast Corrections Section (First 106 bits) ===\n");
    
    printf("IODP (0-3, must match MT1): ");
    if (scanf("%d", &fast->iodp) != 1 || fast->iodp < 0 || fast->iodp > 3) {
        printf("Invalid IODP. Must be 0-3.\n");
        return 0;
    }
    
    printf("Block ID (0=MT2, 1=MT3, 2=MT4, 3=MT5): ");
    if (scanf("%d", &fast->block_id) != 1 || fast->block_id < 0 || fast->block_id > 3) {
        printf("Invalid Block ID. Must be 0-3.\n");
        return 0;
    }
    
    printf("IODF (0-3, 3=alert condition): ");
    if (scanf("%d", &fast->iodf) != 1 || fast->iodf < 0 || fast->iodf > 3) {
        printf("Invalid IODF. Must be 0-3.\n");
        return 0;
    }
    
    // Determine satellite range based on block ID
    int start_sat;
    switch (fast->block_id) {
        case 0: start_sat = 1;  printf("Fast corrections for satellites 1-6\n"); break;
        case 1: start_sat = 14; printf("Fast corrections for satellites 14-19\n"); break;
        case 2: start_sat = 27; printf("Fast corrections for satellites 27-32\n"); break;
        case 3: start_sat = 40; printf("Fast corrections for satellites 40-45\n"); break;
        default: return 0;
    }
    
    // Initialize all arrays with default values first
    for (int i = 0; i < 6; i++) {
        fast->prc[i] = 0.0f;    // Default fast correction to 0
        fast->udrei[i] = 15;    // Default UDRE to 15 (not monitored)
    }
    
    printf("Enter number of satellites to configure (0-6, remaining will default to PRC=0, UDRE=15): ");
    int count;
    if (scanf("%d", &count) != 1 || count < 0 || count > 6) {
        printf("Invalid satellite count. Must be 0-6.\n");
        return 0;
    }
    
    for (int i = 0; i < count; i++) {
        printf("\nSatellite %d:\n", start_sat + i);
        
        printf("  Fast Correction PRC (±256.000 m, LSB=0.125m): ");
        if (scanf("%f", &fast->prc[i]) != 1) {
            printf("Invalid PRC value.\n");
            return 0;
        }
        fast->prc[i] = clamp(fast->prc[i], -256.0f, 255.875f);
        
        printf("  UDRE Index (0-15, 15=not monitored): ");
        if (scanf("%d", &fast->udrei[i]) != 1 || fast->udrei[i] < 0 || fast->udrei[i] > 15) {
            printf("Invalid UDRE. Must be 0-15.\n");
            return 0;
        }
    }
    
    if (count < 6) {
        printf("\nRemaining %d satellites will use defaults: PRC=0.0m, UDRE=15\n", 6 - count);
    }
    
    return 1;
}

static int read_longterm_corrections(mt24_longterm_t *lt) {
    printf("\n=== Long-term Corrections Section (Last 106 bits) ===\n");
    
    printf("Velocity Code (0=position only, 1=position+velocity): ");
    if (scanf("%d", &lt->velocity_code) != 1 || lt->velocity_code < 0 || lt->velocity_code > 1) {
        printf("Invalid Velocity Code. Must be 0 or 1.\n");
        return 0;
    }
    
    printf("PRN Mask Number (0-51): ");
    if (scanf("%d", &lt->prn_mask) != 1 || lt->prn_mask < 0 || lt->prn_mask > 51) {
        printf("Invalid PRN Mask. Must be 0-51.\n");
        return 0;
    }
    
    printf("IOD (0-255): ");
    if (scanf("%d", &lt->iod) != 1 || lt->iod < 0 || lt->iod > 255) {
        printf("Invalid IOD. Must be 0-255.\n");
        return 0;
    }
    
    printf("Delta X ECEF (-128.0 to +127.875 m, LSB=0.125m): ");
    if (scanf("%f", &lt->delta_x) != 1) {
        printf("Invalid Delta X.\n");
        return 0;
    }
    lt->delta_x = clamp(lt->delta_x, -128.0f, 127.875f);
    
    printf("Delta Y ECEF (-128.0 to +127.875 m, LSB=0.125m): ");
    if (scanf("%f", &lt->delta_y) != 1) {
        printf("Invalid Delta Y.\n");
        return 0;
    }
    lt->delta_y = clamp(lt->delta_y, -128.0f, 127.875f);
    
    printf("Delta Z ECEF (-128.0 to +127.875 m, LSB=0.125m): ");
    if (scanf("%f", &lt->delta_z) != 1) {
        printf("Invalid Delta Z.\n");
        return 0;
    }
    lt->delta_z = clamp(lt->delta_z, -128.0f, 127.875f);
    
    printf("Delta af0 Clock Offset (-1024 to +1023 raw units, LSB=2^-31s ≈ 4.66e-10s): ");
    if (scanf("%d", &lt->delta_af0) != 1) {
        printf("Invalid Delta af0.\n");
        return 0;
    }
    lt->delta_af0 = clamp(lt->delta_af0, -1024, 1023);
    
    if (lt->velocity_code == 1) {
        printf("Delta X Rate (-128 to +127 raw units, LSB=2^-11 m/s ≈ 4.88e-4 m/s): ");
        if (scanf("%d", &lt->delta_x_rate) != 1) {
            printf("Invalid Delta X Rate.\n");
            return 0;
        }
        lt->delta_x_rate = clamp(lt->delta_x_rate, -128, 127);
        
        printf("Delta Y Rate (-128 to +127 raw units, LSB=2^-11 m/s ≈ 4.88e-4 m/s): ");
        if (scanf("%d", &lt->delta_y_rate) != 1) {
            printf("Invalid Delta Y Rate.\n");
            return 0;
        }
        lt->delta_y_rate = clamp(lt->delta_y_rate, -128, 127);
        
        printf("Delta Z Rate (-128 to +127 raw units, LSB=2^-11 m/s ≈ 4.88e-4 m/s): ");
        if (scanf("%d", &lt->delta_z_rate) != 1) {
            printf("Invalid Delta Z Rate.\n");
            return 0;
        }
        lt->delta_z_rate = clamp(lt->delta_z_rate, -128, 127);
        
        printf("Delta af1 Clock Drift (-128 to +127 raw units, LSB=2^-39 s/s ≈ 1.82e-12 s/s): ");
        if (scanf("%d", &lt->delta_af1) != 1) {
            printf("Invalid Delta af1.\n");
            return 0;
        }
        lt->delta_af1 = clamp(lt->delta_af1, -128, 127);
    } else {
        lt->delta_x_rate = 0;
        lt->delta_y_rate = 0;
        lt->delta_z_rate = 0;
        lt->delta_af1 = 0;
    }
    
    printf("t0 Time of Applicability (0-131056 s, LSB=16s): ");
    if (scanf("%d", &lt->t0) != 1 || lt->t0 < 0 || lt->t0 > 131056) {
        printf("Invalid t0. Must be 0-131056 s.\n");
        return 0;
    }
    
    return 1;
}

static int read_mt24_data(mt24_data_t *data) {
    printf("=== MT24 - Mixed Fast/Long-term Corrections ===\n");
    printf("This message combines fast corrections (like MT2-5) with long-term corrections (like MT25)\n\n");
    
    if (!read_fast_corrections(&data->fast)) {
        return 0;
    }
    
    if (!read_longterm_corrections(&data->longterm)) {
        return 0;
    }
    
    return 1;
}

static void encode_mt24_data(decodedSBASMessage *msg, const mt24_data_t *data) {
    int bit_pos = 0;
    
    // First 106 bits: Fast corrections section
    
    // 6 satellites × (12-bit PRC + 4-bit UDRE) = 96 bits
    for (int i = 0; i < 6; i++) {
        // PRC: 12 bits, LSB=0.125m, signed
        int prc_raw = (int)(data->fast.prc[i] / 0.125f);
        prc_raw = clamp(prc_raw, -2048, 2047);
        pack_bits(msg->data, &bit_pos, prc_raw & 0xFFF, 12);
        
        // UDRE: 4 bits
        pack_bits(msg->data, &bit_pos, data->fast.udrei[i] & 0xF, 4);
    }
    
    // IODP: 2 bits
    pack_bits(msg->data, &bit_pos, data->fast.iodp & 0x3, 2);
    
    // Block ID: 2 bits
    pack_bits(msg->data, &bit_pos, data->fast.block_id & 0x3, 2);
    
    // IODF: 2 bits
    pack_bits(msg->data, &bit_pos, data->fast.iodf & 0x3, 2);
    
    // Spare: 4 bits
    pack_bits(msg->data, &bit_pos, 0, 4);
    
    // Last 106 bits: Long-term corrections section (half of MT25)
    
    // Velocity Code: 1 bit
    pack_bits(msg->data, &bit_pos, data->longterm.velocity_code & 0x1, 1);
    
    // PRN Mask: 6 bits
    pack_bits(msg->data, &bit_pos, data->longterm.prn_mask & 0x3F, 6);
    
    // IOD: 8 bits
    pack_bits(msg->data, &bit_pos, data->longterm.iod & 0xFF, 8);
    
    // Delta X: 11 bits, LSB=0.125m, signed
    int dx_raw = (int)(data->longterm.delta_x / 0.125f);
    dx_raw = clamp(dx_raw, -1024, 1023);
    pack_bits(msg->data, &bit_pos, dx_raw & 0x7FF, 11);
    
    // Delta Y: 11 bits, LSB=0.125m, signed
    int dy_raw = (int)(data->longterm.delta_y / 0.125f);
    dy_raw = clamp(dy_raw, -1024, 1023);
    pack_bits(msg->data, &bit_pos, dy_raw & 0x7FF, 11);
    
    // Delta Z: 11 bits, LSB=0.125m, signed
    int dz_raw = (int)(data->longterm.delta_z / 0.125f);
    dz_raw = clamp(dz_raw, -1024, 1023);
    pack_bits(msg->data, &bit_pos, dz_raw & 0x7FF, 11);
    
    // Delta af0: 11 bits, signed
    pack_bits(msg->data, &bit_pos, data->longterm.delta_af0 & 0x7FF, 11);
    
    if (data->longterm.velocity_code == 1) {
        // Delta X Rate: 8 bits, signed
        pack_bits(msg->data, &bit_pos, data->longterm.delta_x_rate & 0xFF, 8);
        
        // Delta Y Rate: 8 bits, signed
        pack_bits(msg->data, &bit_pos, data->longterm.delta_y_rate & 0xFF, 8);
        
        // Delta Z Rate: 8 bits, signed
        pack_bits(msg->data, &bit_pos, data->longterm.delta_z_rate & 0xFF, 8);
        
        // Delta af1: 8 bits, signed
        pack_bits(msg->data, &bit_pos, data->longterm.delta_af1 & 0xFF, 8);
        
        // t0: 13 bits, LSB=16s
        int t0_raw = data->longterm.t0 / 16;
        pack_bits(msg->data, &bit_pos, t0_raw & 0x1FFF, 13);
    } else {
        // Velocity code = 0: pack zeros for velocity fields
        pack_bits(msg->data, &bit_pos, 0, 8);  // Delta X Rate
        pack_bits(msg->data, &bit_pos, 0, 8);  // Delta Y Rate
        pack_bits(msg->data, &bit_pos, 0, 8);  // Delta Z Rate
        pack_bits(msg->data, &bit_pos, 0, 8);  // Delta af1
        
        // t0: 13 bits, LSB=16s
        int t0_raw = data->longterm.t0 / 16;
        pack_bits(msg->data, &bit_pos, t0_raw & 0x1FFF, 13);
    }
    
    printf("MT24 encoded: %d bits total (should be 212)\n", bit_pos);
}

int mt24_build(decodedSBASMessage *msg) {
    msg->messageType = 24;
    
    mt24_data_t data;
    if (!read_mt24_data(&data)) {
        return 0;
    }
    
    encode_mt24_data(msg, &data);
    return 1;
}
