#ifndef BMS_SNAPSHOT_H
#define BMS_SNAPSHOT_H

#include <stdint.h>
#include <stdbool.h>

#define BMS_MAX_CELLS 15

typedef struct bms_snapshot {
    // pack information
    bool pack_valid;
    int32_t pack_mv; // total pack voltage
    int32_t avg_pack_ma; // includes both charge and discharge current
    int16_t temp_c;
    /*rsoc ratio of usable capacity before eodv to maximum 
    capacity of the battery in its current aged state
    */
    uint8_t rsoc; 

    uint8_t soh;
    uint32_t remaining_mah;
    uint32_t full_charge_mah;
    uint32_t status;

    // cell information
    uint16_t cell_mv[BMS_MAX_CELLS];
    uint16_t cell_max_mv;
    uint16_t cell_min_mv;
    uint16_t cell_delta_mv;
    bool cell_valid;
} bms_snapshot_t;

int bms_snapshot_get(bms_snapshot_t *output);
#endif