#include "VN200.h"

#include <cstring>

const uint16_t ASYNC_MODE = 3;              //  writes to both serial ports
const CONFIG_REGISTER_ID = 75;

using namespace std;

VN200::VN200(PinName tx, PinName rx, int baud_rate = 115200) {
    _uart(tx, rx, baud_rate);
}

VN200::enable_stream(uint16_t enabled_groups, 
                     uint16_t *group_fields, 
                     uint16_t rate_divisor) {

    //  number of active groups. should match the no. of active field specifiers in message
    size_t num_groups = _active_bits_uint16(enabled_groups);

    /**
     * DEBUGGING:
     *  - try to see if `register_id_size` would be represented as int or ASCII chars
     *  - check endianness of uint16 fields
     */
    size_t header_size = 3;                     //  3 ASCII Chars ("$VN")               (chars)
    size_t command_size = 3;                    //  3 ASCII chars (i.e. RRG, WRG)       (chars)
    size_t register_id_size = 2;                //  2 ASCII chars                       (chars)
    size_t async_mode_size = 2;                 //  async mode (i.e. output select)     (uint16)
    size_t output_group_mask_size = 2;          //  output group mask                   (uint16)
    size_t active_fields = 2 * num_groups;      //  enabled fields                      (uint16)
    size_t delimeter_count = 5 + num_groups;    //  commas and asterisks                (chars)
    size_t crc_size = 1;                        //  CRC (xor'ed packet, see usr man     (uint16)
    size_t terminator_size = 2;                 //  packet terminator (\r\n)            (chars)

    size_t message_size = header_size + command_size + register_id_size +
        async_mode_size + output_group_mask_size + active_fields +
        delimeter_count + crc_size + terminator_size;

    uint8_t message[message_size+1];            //  do we even need a \0 byte?

    size_t print_val = sprintf(message, 
            "$VNWRG,%d,%d,xx,01*X\r\n",
            CONFIG_REGISTER_ID,
            ASYNC_MODE,
            );

    return _uart.write(buffer);
}

VN200::compose_write_message(uint16_t reg_num, uint16_t val) {
}
