#include <gtest/gtest.h>

#include "debtr.h"

TEST(Ring, basic_submission) {
  debtr::ring ring(16);

  ring.nop();
  int len = ring.submit();

  EXPECT_EQ(len, 1);

  auto comp = ring.wait();

  EXPECT_EQ(comp.res(), 0);
}

TEST(Ring, pipe) {
  int pipes[2];
  assert(!pipe(pipes));
  debtr::ring ring(16);
  auto msg = "hello world";
  char buf[512] = {};

  {
    ring.write(pipes[1], (void *)msg, strlen(msg) + 1, 0);
    ring.submit();
  }

  {
    auto comp = ring.wait();
    ring.read(pipes[0], buf, 512, -1);
    ring.submit();
  }

  {
    auto res = ring.wait();
  }

  EXPECT_STREQ(buf, "hello world");

  ring.close(pipes[0]);
  ring.close(pipes[1]);
  ring.submit();
}
