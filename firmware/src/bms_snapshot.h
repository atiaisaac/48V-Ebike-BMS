#ifndef BMS_SNAPSHOT_H
#define BMS_SNAPSHOT_H

#include <stdint.h>

#define BMS_MAX_CELLS 15

typedef struct bms_snapshot {
    bool pack_valid;
    uint32_t pack_mv;
    uint32_t current_ma;
    int16_t temp_c;
    uint8_t soc;
    uint32_t remaining_mah;
    uint32_t full_charge_mah;
    uint32_t status;
} bms_snapshot_t;

int bms_snapshot_get(bms_snapshot_t *output);
#endif