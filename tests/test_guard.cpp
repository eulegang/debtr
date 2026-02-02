#include <gtest/gtest.h>

#include "debtr.h"

TEST(Ring, guard) {
  debtr::ring ring(16);

  {
    debtr::submission_guard guard(ring);
    guard.nop();
  }

  auto comp = ring.wait();

  EXPECT_EQ(comp.res(), 0);
}
