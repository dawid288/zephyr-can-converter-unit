#include <zephyr/sys/byteorder.h>
#include <zephyr/ztest.h>

ZTEST(ccu_byteorder, test_reads_little_endian_value) {
    const uint8_t bytes[] = {0x34, 0x12};

    zassert_equal(sys_get_le16(bytes), 0x1234);
}

ZTEST_SUITE(ccu_byteorder, NULL, NULL, NULL, NULL, NULL);
