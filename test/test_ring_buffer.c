#include "ring_buffer.h"  // Your implementation header

#include <stdlib.h>
#include <string.h>

#include "unity.h"
#include "unity_registry.h"

#define TEST_BUFFER_SIZE 8

static RingBufferId rb;

TEST_GROUP(RingBuffer);
TEST_SETUP(RingBuffer) {
}

TEST_TEAR_DOWN(RingBuffer) {
}

TEST(RingBuffer, BasicReadWrite) {
    rb = RingBufferCreate(TEST_BUFFER_SIZE, false);

    uint8_t input[] = {1,2,3,4};
    TEST_ASSERT_EQUAL(RingBufferWrite(rb, input, sizeof(input)), 4);

    uint8_t out[4] = {0};
    TEST_ASSERT_EQUAL(RingBufferRead(rb, out, sizeof(out)), 4);
    TEST_ASSERT_EQUAL(memcmp(input, out, 4), 0);
    RingBufferDestroy(rb);
}

TEST(RingBuffer, EmptyRead) {
    rb = RingBufferCreate(TEST_BUFFER_SIZE, false);

    uint8_t out[2];
    TEST_ASSERT_EQUAL(RingBufferRead(rb, out, 2), 0);
    RingBufferDestroy(rb);
}

TEST(RingBuffer, Size) {
    rb = RingBufferCreate(TEST_BUFFER_SIZE, false);

    uint8_t a[] = {1,2,3};
    RingBufferWrite(rb, a, 3);

    TEST_ASSERT_EQUAL(RingBufferSize(rb), 3);

    RingBufferRead(rb, a, 2);

    TEST_ASSERT_EQUAL(RingBufferSize(rb), 1);
    RingBufferDestroy(rb);
}

TEST(RingBuffer, Wraparound) {
    rb = RingBufferCreate(TEST_BUFFER_SIZE, false);
    rb = RingBufferCreate(TEST_BUFFER_SIZE, false);

    uint8_t a[] = {1,2,3,4,5};
    RingBufferWrite(rb, a, 5);

    uint8_t out[3];
    RingBufferRead(rb, out, 3);  // Tail moves to 3

    uint8_t b[] = {6,7,8,9};
    RingBufferWrite(rb, b, 4);   // Head wraps around

    uint8_t final[6] = {0};
    size_t read = RingBufferRead(rb, final, 6);
    TEST_ASSERT_EQUAL(read, 6);

    uint8_t expected[] = {4,5,6,7,8,9};
    TEST_ASSERT_EQUAL(memcmp(final, expected, 6), 0);
    RingBufferDestroy(rb);
}

TEST(RingBuffer, Overwrite) {
    rb = RingBufferCreate(TEST_BUFFER_SIZE, true);

    uint8_t a[] = {10,11,12,13,14,15,16,17};
    RingBufferWrite(rb, a, 8);  // fills buffer

    uint8_t b[] = {18,19};  // overwrites 2 oldest
    RingBufferWrite(rb, b, 2);

    uint8_t out[8];
    size_t read = RingBufferRead(rb, out, sizeof(out));
    TEST_ASSERT_EQUAL(read, 8);

    uint8_t expected[] = {12,13,14,15,16,17,18,19};
    TEST_ASSERT_EQUAL(memcmp(out, expected, 8), 0);
    RingBufferDestroy(rb);
}

TEST(RingBuffer, PartialRead) {
    rb = RingBufferCreate(TEST_BUFFER_SIZE, false);

    uint8_t input[] = {1,2,3};
    RingBufferWrite(rb, input, 3);

    uint8_t out[2];
    TEST_ASSERT_EQUAL(RingBufferRead(rb, out, 2), 2);
    TEST_ASSERT_TRUE(out[0]== 1 && out[1]== 2);

    uint8_t out2[2] = {0};
    TEST_ASSERT_EQUAL(RingBufferRead(rb, out2, 2), 1);
    TEST_ASSERT_EQUAL(out2[0], 3);
    RingBufferDestroy(rb);
}

TEST(RingBuffer, FullNoOverwrite) {
    rb = RingBufferCreate(TEST_BUFFER_SIZE, false);

    uint8_t input[TEST_BUFFER_SIZE] = {0};
    size_t written = RingBufferWrite(rb, input, TEST_BUFFER_SIZE);
    TEST_ASSERT_EQUAL(written, TEST_BUFFER_SIZE); // one slot unused

    uint8_t more[] = {1,2};
    TEST_ASSERT_EQUAL(RingBufferWrite(rb, more, 2), 0); // full, no space
    RingBufferDestroy(rb);
}

TEST_GROUP_RUNNER(RingBuffer)
{
    RUN_TEST_CASE(RingBuffer, BasicReadWrite);
    RUN_TEST_CASE(RingBuffer, Wraparound);
    RUN_TEST_CASE(RingBuffer, Overwrite);
    RUN_TEST_CASE(RingBuffer, PartialRead);
    RUN_TEST_CASE(RingBuffer, FullNoOverwrite);
    RUN_TEST_CASE(RingBuffer, EmptyRead);
    RUN_TEST_CASE(RingBuffer, Size);
}

REGISTER_TEST_GROUP(RingBuffer);
