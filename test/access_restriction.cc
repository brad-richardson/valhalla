#include "baldr/accessrestriction.h"

#include <gtest/gtest.h>

using namespace std;
using namespace valhalla::baldr;

// Expected size is 16 bytes. We want to alert if somehow any change grows
// this structure size as that indicates incompatible tiles.
constexpr size_t kAccessRestrictionExpectedSize = 16;

namespace {

TEST(AccessRestrictions, SizeofCheck) {
  EXPECT_EQ(sizeof(AccessRestriction), kAccessRestrictionExpectedSize);
}

TEST(AccessRestrictions, DestinationExemptionOrder) {
  const AccessRestriction limit(0, AccessType::kMaxWeight, kTruckAccess, 350, false);
  const AccessRestriction exempt(0, AccessType::kMaxWeight, kTruckAccess, 350, true);

  EXPECT_LT(limit, exempt);
  EXPECT_FALSE(exempt < limit);
}

} // namespace

int main(int argc, char* argv[]) {
  testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
