#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "mt18_igp_mask.h"

// IGP Band definitions based on SBAS specification
typedef struct {
    int band_id;           // 0-10
    int num_igps;          // Number of IGPs in this band
    const char *description;
} igp_band_info_t;

static const igp_band_info_t IGP_BANDS[] = {
    {0, 201, "Band 0: Vertical band (201 IGPs)"},
    {1, 201, "Band 1: Vertical band (201 IGPs)"},
    {2, 201, "Band 2: Vertical band (201 IGPs)"},
    {3, 201, "Band 3: Vertical band (201 IGPs)"},
    {4, 201, "Band 4: Vertical band (201 IGPs)"},
    {5, 201, "Band 5: Vertical band (201 IGPs)"},
    {6, 201, "Band 6: Vertical band (201 IGPs)"},
    {7, 201, "Band 7: Vertical band (201 IGPs)"},
    {8, 200, "Band 8: Vertical band (200 IGPs)"},
    {9, 192, "Band 9: Horizontal band (192 IGPs)"},
    {10, 192, "Band 10: Horizontal band (192 IGPs)"}
};

#define NUM_BANDS 11
#define TOTAL_IGPS 2192

static void zero_payload(decodedSBASMessage *msg) {
    memset(msg->data, 0, sizeof(msg->data));
}

static int read_igp_mask_data(int *band_id, int *iodi, int igp_mask[]) {
    printf("\n=== Message Type 18 - IGP Mask ===\n");
    printf("This message contains Ionospheric Grid Point (IGP) masks for ionospheric corrections\n");
    printf("Total IGPs: 2192 across 11 bands (0-10)\n\n");
    
    // Display band information
    printf("Available IGP Bands:\n");
    for (int i = 0; i < NUM_BANDS; i++) {
        printf("  %s\n", IGP_BANDS[i].description);
    }
    
    printf("\nEnter Band ID (0-10): ");
    if (scanf("%d", band_id) != 1 || *band_id < 0 || *band_id > 10) {
        printf("Invalid Band ID. Must be 0-10.\n");
        return 0;
    }
    
    printf("Enter IODI (Issue of Data - Ionospheric, 0-3): ");
    if (scanf("%d", iodi) != 1 || *iodi < 0 || *iodi > 3) {
        printf("Invalid IODI. Must be 0-3.\n");
        return 0;
    }
    
    int num_igps = IGP_BANDS[*band_id].num_igps;
    printf("\nBand %d contains %d IGPs\n", *band_id, num_igps);
    
    // Initialize all IGP masks to 0 (not effective)
    for (int i = 0; i < num_igps; i++) {
        igp_mask[i] = 0;
    }
    
    printf("\nChoose IGP mask configuration:\n");
    printf("1. All IGPs disabled (mask=0)\n");
    printf("2. All IGPs enabled (mask=1)\n");
    printf("3. Custom configuration\n");
    printf("4. Sample pattern (every 10th IGP enabled)\n");
    printf("Enter choice (1-4): ");
    
    int choice;
    if (scanf("%d", &choice) != 1 || choice < 1 || choice > 4) {
        printf("Invalid choice. Using all disabled.\n");
        choice = 1;
    }
    
    switch (choice) {
        case 1:
            // All disabled (already initialized to 0)
            printf("All IGPs disabled\n");
            break;
            
        case 2:
            // All enabled
            for (int i = 0; i < num_igps; i++) {
                igp_mask[i] = 1;
            }
            printf("All %d IGPs enabled\n", num_igps);
            break;
            
        case 3:
            // Custom configuration
            printf("Enter number of IGPs to enable (0-%d): ", num_igps);
            int count;
            if (scanf("%d", &count) != 1 || count < 0 || count > num_igps) {
                printf("Invalid count. Using 0.\n");
                count = 0;
            }
            
            for (int i = 0; i < count; i++) {
                printf("Enter IGP number %d (1-%d): ", i+1, num_igps);
                int igp_num;
                if (scanf("%d", &igp_num) == 1 && igp_num >= 1 && igp_num <= num_igps) {
                    igp_mask[igp_num - 1] = 1; // Convert to 0-based index
                } else {
                    printf("Invalid IGP number, skipping.\n");
                }
            }
            break;
            
        case 4:
            // Sample pattern - every 10th IGP
            for (int i = 9; i < num_igps; i += 10) {
                igp_mask[i] = 1;
            }
            printf("Sample pattern: every 10th IGP enabled\n");
            break;
    }
    
    // Count enabled IGPs
    int enabled_count = 0;
    for (int i = 0; i < num_igps; i++) {
        if (igp_mask[i]) enabled_count++;
    }
    printf("Total enabled IGPs: %d out of %d\n", enabled_count, num_igps);
    
    return 1;
}

static void encode_igp_mask(decodedSBASMessage *msg, int band_id, int iodi, int igp_mask[]) {
    zero_payload(msg);
    int bit_pos = 0;
    
    // Band ID: 4 bits (0-10, so 4 bits is sufficient)
    pack_bits(msg->data, &bit_pos, band_id & 0xF, 4);
    
    // IODI: 2 bits
    pack_bits(msg->data, &bit_pos, iodi & 0x3, 2);
    
    // Spare: 2 bits
    pack_bits(msg->data, &bit_pos, 0, 2);
    
    // IGP Mask bits - pack the mask for the selected band
    int num_igps = IGP_BANDS[band_id].num_igps;
    
    // Pack IGP mask bits (1 bit per IGP)
    for (int i = 0; i < num_igps && bit_pos < 212; i++) {
        pack_bits(msg->data, &bit_pos, igp_mask[i] & 0x1, 1);
    }
    
    // Fill remaining bits with zeros if needed
    while (bit_pos < 212) {
        pack_bits(msg->data, &bit_pos, 0, 1);
    }
    
    printf("MT18 encoded: Band %d, IODI %d, %d IGP mask bits\n", 
           band_id, iodi, num_igps);
}

int mt18_build(decodedSBASMessage *msg) {
    msg->messageType = 18;
    
    int band_id, iodi;
    int igp_mask[201]; // Maximum IGPs in any band
    
    if (!read_igp_mask_data(&band_id, &iodi, igp_mask)) {
        return 0;
    }
    
    encode_igp_mask(msg, band_id, iodi, igp_mask);
    return 1;
}
