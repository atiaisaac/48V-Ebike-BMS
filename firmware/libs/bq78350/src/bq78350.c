#include "bq78350.h"
#include <zephyr/device.h>
#include <zephyr/drivers/i2c.h>
#include <zephyr/sys/byteorder.h>
#include <zephyr/sys/util.h>


#define I2C0_NODE DT_ALIAS(bq78350)
#define RETRIES 2
#define RETRY_DELAY_MS 5

static const struct i2c_dt_spec i2c0_node = I2C_DT_SPEC_GET(I2C0_NODE);

const uint8_t cell_cmd[] = {
    0x31, // cell voltage for cell 15
    0x32, // cell voltage for cell 14
    0x33, // cell voltage for cell 13
    0x34, // cell voltage for cell 12
    0x35, // cell voltage for cell 11
    0x36, // cell voltage for cell 10
    0x37, // cell voltage for cell 9
    0x38, // cell voltage for cell 8
    0x39, // cell voltage for cell 7
    0x3A, // cell voltage for cell 6
    0x3B, // cell voltage for cell 5
    0x3C, // cell voltage for cell 4
    0x3D, // cell voltage for cell 3
    0x3E, // cell voltage for cell 2
    0x3F, // cell voltage for cell 1 
};

static int read_word(uint8_t cmd, uint16_t *out)
{
    uint8_t buf[2];
    int rc = -EIO;
    for (int i = 0; i < RETRIES; i++){
        rc = i2c_burst_read_dt(&i2c0_node, cmd, buf, sizeof(buf));
        if (rc == 0) {
            *out = sys_get_le16(buf);
            return 0;
        } else {
            k_msleep(RETRY_DELAY_MS);
        }
    }
    return rc;
}

int read_one_cell(uint8_t cell_index, uint16_t *mv)
{
    if (mv == NULL || cell_index >= ARRAY_SIZE(cell_cmd)) 
        return -EINVAL;

    if (!device_is_ready(i2c0_node.bus)) 
        return -ENODEV;

    return read_word(cell_cmd[cell_index], mv);
}

int read_all_cells(uint8_t cell_count, uint16_t *cell_mv)
{
    for (uint8_t i = 0; i < cell_count; i++) {
        int rc = read_one_cell(i, &cell_mv[i]);
        if (rc != 0) {
            return rc;
        }
    }
    return 0;
}
