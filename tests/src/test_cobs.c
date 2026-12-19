#include <hydrogreen/peripherals/cobs.h>
#include <zephyr/ztest.h>

ZTEST(ccu_cobs, test_decode_restores_zero_in_payload) {
    const uint8_t encoded[]  = {0x02, 0x11, 0x02, 0x22};
    const uint8_t expected[] = {0x11, 0x00, 0x22};
    uint8_t decoded[sizeof(expected)];

    size_t len = cobs_decode(encoded, sizeof(encoded), decoded, sizeof(decoded));

    zassert_equal(len, sizeof(expected));
    zassert_mem_equal(decoded, expected, sizeof(expected));
}

ZTEST_SUITE(ccu_cobs, NULL, NULL, NULL, NULL, NULL);
