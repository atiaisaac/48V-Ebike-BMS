#ifndef BQ78350_H
#define BQ78350_H

#include <stdint.h>

int read_one_cell(uint8_t cell_index, uint16_t *mv);

int read_all_cells(uint8_t cell_count,uint16_t *cell_mv);

#endif