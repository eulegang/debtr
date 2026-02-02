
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
