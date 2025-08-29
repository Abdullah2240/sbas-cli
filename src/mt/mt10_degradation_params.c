#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "mt10_degradation_params.h"

// MT10 Degradation Parameters structure based on SBAS specification
typedef struct {
    float brrc;           // 10 bits, LSB=0.002, 0-2.046 m
    float cltc_lsb;       // 10 bits, LSB=0.002, 0-2.046 m  
    float cltc_v1;        // 10 bits, LSB=0.00005, 0-0.05115 m/s
    int iltc_v1;          // 9 bits, LSB=1, 0-511 s
    float cltc_v0;        // 10 bits, LSB=0.002, 0-2.046 m
    int iltc_v0;          // 9 bits, LSB=1, 0-511 s
    float cgeo_lsb;       // 10 bits, LSB=0.0005, 0-0.5115 m
    float cgeo_v;         // 10 bits, LSB=0.00005, 0-0.05115 m/s
    int igeo;             // 9 bits, LSB=1, 0-511 s
    float cer;            // 6 bits, LSB=0.5, 0-31.5 m
    float ciono_step;     // 10 bits, LSB=0.001, 0-1.023 m
    int iiono;            // 9 bits, LSB=1, 0-511 s
    float ciono_ramp;     // 10 bits, LSB=0.000005, 0-0.005115 m/s
    int rss_udre;         // 1 bit, 0-1 unitless
    int rss_iono;         // 1 bit, 0-1 unitless
    float ccovariance;    // 7 bits, LSB=0.1, 0-12.7 unitless
} mt10_degradation_t;

static void zero_payload(decodedSBASMessage *msg) {
    memset(msg->data, 0, sizeof(msg->data));
}

static float clamp_float(float val, float min, float max) {
    if (val < min) return min;
    if (val > max) return max;
    return val;
}

static int read_degradation_parameters(mt10_degradation_t *params) {
    printf("\n=== Message Type 10 - Degradation Parameters ===\n");
    printf("This message contains various degradation parameters for SBAS corrections\n\n");
    
    printf("Choose parameter input method:\n");
    printf("1. Default/typical values\n");
    printf("2. Manual input (advanced)\n");
    printf("Enter choice (1-2): ");
    
    int choice;
    if (scanf("%d", &choice) != 1 || choice < 1 || choice > 2) {
        printf("Invalid choice. Using default values.\n");
        choice = 1;
    }
    
    if (choice == 1) {
        // Set typical/default values
        params->brrc = 0.5;          // 0.5 m
        params->cltc_lsb = 0.3;      // 0.3 m
        params->cltc_v1 = 0.001;     // 0.001 m/s
        params->iltc_v1 = 120;       // 120 s
        params->cltc_v0 = 0.2;       // 0.2 m
        params->iltc_v0 = 60;        // 60 s
        params->cgeo_lsb = 0.1;      // 0.1 m
        params->cgeo_v = 0.002;      // 0.002 m/s
        params->igeo = 180;          // 180 s
        params->cer = 5.0;           // 5.0 m
        params->ciono_step = 0.05;   // 0.05 m
        params->iiono = 300;         // 300 s
        params->ciono_ramp = 0.0001; // 0.0001 m/s
        params->rss_udre = 0;        // 0 (disabled)
        params->rss_iono = 0;        // 0 (disabled)
        params->ccovariance = 1.0;   // 1.0 unitless
        
        printf("Using default degradation parameters\n");
    } else {
        // Manual input
        printf("\nEnter degradation parameters:\n");
        
        printf("Brrc - Range Rate Correction degradation (0-2.046 m): ");
        if (scanf("%f", &params->brrc) != 1) params->brrc = 0.5;
        params->brrc = clamp_float(params->brrc, 0.0f, 2.046f);
        
        printf("Cltc LSB - Long Term Correction LSB degradation (0-2.046 m): ");
        if (scanf("%f", &params->cltc_lsb) != 1) params->cltc_lsb = 0.3;
        params->cltc_lsb = clamp_float(params->cltc_lsb, 0.0f, 2.046f);
        
        printf("Cltc v1 - Long Term velocity degradation (0-0.05115 m/s): ");
        if (scanf("%f", &params->cltc_v1) != 1) params->cltc_v1 = 0.001;
        params->cltc_v1 = clamp_float(params->cltc_v1, 0.0f, 0.05115f);
        
        printf("Iltc v1 - Long Term time constant (0-511 s): ");
        if (scanf("%d", &params->iltc_v1) != 1) params->iltc_v1 = 120;
        params->iltc_v1 = clamp(params->iltc_v1, 0, 511);
        
        printf("Cltc v0 - Long Term initial degradation (0-2.046 m): ");
        if (scanf("%f", &params->cltc_v0) != 1) params->cltc_v0 = 0.2;
        params->cltc_v0 = clamp_float(params->cltc_v0, 0.0f, 2.046f);
        
        printf("Iltc v0 - Long Term initial time (0-511 s): ");
        if (scanf("%d", &params->iltc_v0) != 1) params->iltc_v0 = 60;
        params->iltc_v0 = clamp(params->iltc_v0, 0, 511);
        
        printf("Cgeo LSB - GEO LSB degradation (0-0.5115 m): ");
        if (scanf("%f", &params->cgeo_lsb) != 1) params->cgeo_lsb = 0.1;
        params->cgeo_lsb = clamp_float(params->cgeo_lsb, 0.0f, 0.5115f);
        
        printf("Cgeo v - GEO velocity degradation (0-0.05115 m/s): ");
        if (scanf("%f", &params->cgeo_v) != 1) params->cgeo_v = 0.002;
        params->cgeo_v = clamp_float(params->cgeo_v, 0.0f, 0.05115f);
        
        printf("Igeo - GEO time constant (0-511 s): ");
        if (scanf("%d", &params->igeo) != 1) params->igeo = 180;
        params->igeo = clamp(params->igeo, 0, 511);
        
        printf("Cer - En Route degradation (0-31.5 m): ");
        if (scanf("%f", &params->cer) != 1) params->cer = 5.0;
        params->cer = clamp_float(params->cer, 0.0f, 31.5f);
        
        printf("Ciono step - Ionospheric step degradation (0-1.023 m): ");
        if (scanf("%f", &params->ciono_step) != 1) params->ciono_step = 0.05;
        params->ciono_step = clamp_float(params->ciono_step, 0.0f, 1.023f);
        
        printf("Iiono - Ionospheric time constant (0-511 s): ");
        if (scanf("%d", &params->iiono) != 1) params->iiono = 300;
        params->iiono = clamp(params->iiono, 0, 511);
        
        printf("Ciono ramp - Ionospheric ramp degradation (0-0.005115 m/s): ");
        if (scanf("%f", &params->ciono_ramp) != 1) params->ciono_ramp = 0.0001;
        params->ciono_ramp = clamp_float(params->ciono_ramp, 0.0f, 0.005115f);
        
        printf("RSS UDRE flag (0=disabled, 1=enabled): ");
        if (scanf("%d", &params->rss_udre) != 1) params->rss_udre = 0;
        params->rss_udre = clamp(params->rss_udre, 0, 1);
        
        printf("RSS Iono flag (0=disabled, 1=enabled): ");
        if (scanf("%d", &params->rss_iono) != 1) params->rss_iono = 0;
        params->rss_iono = clamp(params->rss_iono, 0, 1);
        
        printf("Ccovariance - Covariance degradation (0-12.7): ");
        if (scanf("%f", &params->ccovariance) != 1) params->ccovariance = 1.0;
        params->ccovariance = clamp_float(params->ccovariance, 0.0f, 12.7f);
    }
    
    return 1;
}

static void encode_degradation_parameters(decodedSBASMessage *msg, const mt10_degradation_t *params) {
    zero_payload(msg);
    int bit_pos = 0;
    
    // Encode all parameters according to specification
    
    // Brrc: 10 bits, LSB=0.002
    int brrc_raw = (int)(params->brrc / 0.002f);
    pack_bits(msg->data, &bit_pos, brrc_raw & 0x3FF, 10);
    
    // Cltc LSB: 10 bits, LSB=0.002
    int cltc_lsb_raw = (int)(params->cltc_lsb / 0.002f);
    pack_bits(msg->data, &bit_pos, cltc_lsb_raw & 0x3FF, 10);
    
    // Cltc v1: 10 bits, LSB=0.00005
    int cltc_v1_raw = (int)(params->cltc_v1 / 0.00005f);
    pack_bits(msg->data, &bit_pos, cltc_v1_raw & 0x3FF, 10);
    
    // Iltc v1: 9 bits, LSB=1
    pack_bits(msg->data, &bit_pos, params->iltc_v1 & 0x1FF, 9);
    
    // Cltc v0: 10 bits, LSB=0.002
    int cltc_v0_raw = (int)(params->cltc_v0 / 0.002f);
    pack_bits(msg->data, &bit_pos, cltc_v0_raw & 0x3FF, 10);
    
    // Iltc v0: 9 bits, LSB=1
    pack_bits(msg->data, &bit_pos, params->iltc_v0 & 0x1FF, 9);
    
    // Cgeo LSB: 10 bits, LSB=0.0005
    int cgeo_lsb_raw = (int)(params->cgeo_lsb / 0.0005f);
    pack_bits(msg->data, &bit_pos, cgeo_lsb_raw & 0x3FF, 10);
    
    // Cgeo v: 10 bits, LSB=0.00005
    int cgeo_v_raw = (int)(params->cgeo_v / 0.00005f);
    pack_bits(msg->data, &bit_pos, cgeo_v_raw & 0x3FF, 10);
    
    // Igeo: 9 bits, LSB=1
    pack_bits(msg->data, &bit_pos, params->igeo & 0x1FF, 9);
    
    // Cer: 6 bits, LSB=0.5
    int cer_raw = (int)(params->cer / 0.5f);
    pack_bits(msg->data, &bit_pos, cer_raw & 0x3F, 6);
    
    // Ciono step: 10 bits, LSB=0.001
    int ciono_step_raw = (int)(params->ciono_step / 0.001f);
    pack_bits(msg->data, &bit_pos, ciono_step_raw & 0x3FF, 10);
    
    // Iiono: 9 bits, LSB=1
    pack_bits(msg->data, &bit_pos, params->iiono & 0x1FF, 9);
    
    // Ciono ramp: 10 bits, LSB=0.000005
    int ciono_ramp_raw = (int)(params->ciono_ramp / 0.000005f);
    pack_bits(msg->data, &bit_pos, ciono_ramp_raw & 0x3FF, 10);
    
    // RSS UDRE: 1 bit
    pack_bits(msg->data, &bit_pos, params->rss_udre & 0x1, 1);
    
    // RSS Iono: 1 bit
    pack_bits(msg->data, &bit_pos, params->rss_iono & 0x1, 1);
    
    // Ccovariance: 7 bits, LSB=0.1
    int ccovariance_raw = (int)(params->ccovariance / 0.1f);
    pack_bits(msg->data, &bit_pos, ccovariance_raw & 0x7F, 7);
    
    // Spare: 81 bits (fill with zeros)
    while (bit_pos < 212) {
        pack_bits(msg->data, &bit_pos, 0, 1);
    }
    
    printf("MT10 encoded: %d bits total (should be 212)\n", bit_pos);
}

int mt10_build(decodedSBASMessage *msg) {
    msg->messageType = 10;
    
    mt10_degradation_t params;
    if (!read_degradation_parameters(&params)) {
        return 0;
    }
    
    encode_degradation_parameters(msg, &params);
    return 1;
}
