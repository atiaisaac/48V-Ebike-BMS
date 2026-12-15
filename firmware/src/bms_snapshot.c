#include "bms_snapshot.h"
#include "bq78350.h"
#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/fuel_gauge.h>

#define GAUGE_NODE DT_ALIAS(bq78350)

static const struct device *gauge = DEVICE_DT_GET(GAUGE_NODE);

static int read_pack(bms_snapshot_t *s)
{
    int rc = 0;
    union fuel_gauge_prop_val val;
    rc = fuel_gauge_get_prop(gauge, FUEL_GAUGE_VOLTAGE_UV, &val);
    if (rc) {
        return rc;
    }
    s->pack_mv = val.voltage_uv / 1000;

    rc = fuel_gauge_get_prop(gauge, FUEL_GAUGE_AVG_CURRENT_UA, &val);
    if (rc) {
        return rc;
    }
    s->avg_pack_ma = val.current_ua / 1000;

    rc = fuel_gauge_get_prop(gauge, FUEL_GAUGE_RELATIVE_STATE_OF_CHARGE_PCT, &val);
    s->rsoc = val.relative_state_of_charge_pct;

    rc = fuel_gauge_get_prop(gauge, FUEL_GAUGE_REMAINING_CAPACITY_UAH, &val);
    s->remaining_mah = val.remaining_capacity_uah / 1000;

    rc = fuel_gauge_get_prop(gauge, FUEL_GAUGE_FULL_CHARGE_CAPACITY_UAH, &val);
    s->full_charge_mah = val.full_charge_capacity_uah / 1000;

    /*
    computing soh for now.
    will read from actual register later as indicated in TI TRM
    */
    s->soh = 100 * s->full_charge_mah / s->remaining_mah;

    return 0;
}

static void read_cells(bms_snapshot_t *s)
{
    uint16_t mv[BMS_MAX_CELLS];
    int rc = read_all_cells(CONFIG_APP_BMS_CELL_COUNT, mv);

    
    s->cell_min_mv = mv[0];
    s->cell_max_mv = mv[0];
    for (int i = 0; i < CONFIG_APP_BMS_CELL_COUNT; i++) {
        s->cell_mv[i] = mv[i];
        if (mv[i] < s->cell_min_mv)
            s->cell_min_mv = mv[i];
        
        if (mv[i] > s->cell_max_mv)
            s->cell_max_mv = mv[i];
    }

    s->cell_delta_mv = s->cell_max_mv - s->cell_min_mv;
    s->cell_valid = true;
}