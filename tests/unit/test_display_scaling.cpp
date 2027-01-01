#include <gtest/gtest.h>
#include <src/display_scaling.h>

TEST(DisplayScaling, KeepsExactEvenSizes) {
  int width = 1280, height = 800;
  ASSERT_TRUE(proc::scale_display(width, height, 105));
  EXPECT_EQ(width, 1344);
  EXPECT_EQ(height, 840);
}

TEST(DisplayScaling, AlignsFractionalSizesDownToEvenPixels) {
  int width = 1366, height = 768;
  ASSERT_TRUE(proc::scale_display(width, height, 75));
  EXPECT_EQ(width, 1024);
  EXPECT_EQ(height, 576);
}

TEST(DisplayScaling, LeavesClientModeAloneAtDefaultScale) {
  int width = 960, height = 600;
  ASSERT_TRUE(proc::scale_display(width, height, 100));
  EXPECT_EQ(width, 960);
  EXPECT_EQ(height, 600);
}

TEST(DisplayScaling, InvalidScaleDoesNotPartiallyUpdateMode) {
  int width = 1280, height = 800;
  EXPECT_FALSE(proc::scale_display(width, height, 0));
  EXPECT_FALSE(proc::scale_display(width, height, -1));
  EXPECT_FALSE(proc::scale_display(width, height, (std::numeric_limits<int>::max)()));
  EXPECT_EQ(width, 1280);
  EXPECT_EQ(height, 800);
}
