#ifndef BMS_SNAPSHOT_H
#define BMS_SNAPSHOT_H

#include <stdint.h>
#include <stdbool.h>

typedef struct bms_snapshot {
    // pack information
    bool pack_valid;
    int64_t time;
    int32_t pack_mv; // total pack voltage
    int32_t avg_pack_ma; // includes both charge and discharge current
    float temp_c;
    /*rsoc ratio of usable capacity before eodv to maximum 
    capacity of the battery in its current aged state
    */
    uint8_t rsoc; 

    uint8_t soh;
    uint32_t remaining_mah;
    uint32_t full_charge_mah;
    uint32_t cycle_count;

    // cell information
    uint16_t cell_mv[CONFIG_APP_BMS_CELL_COUNT];
    uint16_t cell_max_mv;
    uint16_t cell_min_mv;
    uint16_t cell_delta_mv;
    bool cell_valid;
} bms_snapshot_t;

int bms_snapshot_get(bms_snapshot_t *output);
#endif