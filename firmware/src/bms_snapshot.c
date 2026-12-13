#include "bms_snapshot.h"
#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/fuel_gauge.h>

#define GAUGE_NODE DT_ALIAS(bq78350)

static const struct device *gauge = DEVICE_DT_GET(GAUGE_NODE);

static int read_pack(bms_snapshot_t *s)
{
    int rc = 0;
    union fuel_gauge_prop_val val;
    rc = fuel_gauge_get_prop(&gauge, FUEL_GAUGE_VOLTAGE_UV, &val);
    if (rc) {
        return rc;
    }
    s->pack_mv = val.voltage_uv * 1000;

    rc = fuel_gauge_get_prop(&gauge, FUEL_GAUGE_CURRENT_UA, &val);
    if (rc) {
        return rc;
    }
    s->current_ma = val.current_ua * 1000;
}