//
// Created by arnold on 12/3/26.
//

#include "trs.h"
#include "trs_xdin.h"
#include "newutils.h"
#include <string.h>

static struct mem_block * current_file = 0;
static offset_t current_offset = 0;


char trs_xdin_in() {
    char c;
    if (!current_file) {
        return 0;
    }
    if (current_offset >= current_file->size) {
        return 0;
    }
    c = current_file->data[current_offset++];
    return c;
}

char trs_xdin_status() {
    // We return != 0 IFF there is data to be read
    // If there is data, bit 7 is always set, bits 0-6 have the lower 7 bits of # of bytes left
    if (!current_file) {
        return 0;
    }
    if (current_offset >= current_file->size) {
        return 0;
    }
    return (char)(128 |  (127 & (current_file->size - current_offset)));
}

void trs_xdin_out(char c) {
    char filename[500];
    size_t l;

    if (c >= 'a' && c <= 'z') {
        c = (char)(c - 'a' + 'A');
    }
    joshlog("XDIN - Received OUT %02x\n", c & 0xFF);

    if (current_file != 0) {
        free_mem_block(current_file);
    }
    current_file = 0;
    current_offset = 0;
    if (c < 'A' || c > 'Z') {
        return;
    }
    if (!emulator_xdin_directory) {
        return;
    }
    l = strlen(emulator_xdin_directory);
    if (l > (sizeof(filename) - 4)) {
        return;
    }
    strcpy(filename, emulator_xdin_directory);
    filename[l] = '/';
    filename[l+1] = c;
    filename[l+2] = 0;

    current_file = read_mem_block_from_file(filename);
    current_offset = 0;
    joshlog("XDIN - Read %s : %u\n", filename, current_file != 0 ? current_file->size : 0);

}