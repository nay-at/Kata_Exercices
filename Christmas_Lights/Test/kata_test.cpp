#include "../Case/Case.hpp"
#include "../Coordinate/Coordinate.hpp"
#include "../Grid/Grid.hpp"
#include "../Light/Light.hpp"
#include "../LightBrightness/LightBrightness.hpp"
#include "../_Logger/mock_logger.hpp"
#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <memory>
#include <stdexcept>

using namespace ::testing;

std::unique_ptr<Light> createBrightnessLight() {
  return std::make_unique<LightBrightness>();
}
// namespace

TEST(Lights, On) {
  MockLogger logger;

  Light light(logger);
  light.toggle();
  ASSERT_THAT(light.getOn(), Eq(true));
}

TEST(Lights, Off) {
  MockLogger logger;
  Light light(logger);
  ASSERT_THAT(light.getOn(), Eq(false));
}

TEST(Lights, OnOff) {
  MockLogger logger;

  Light light(logger);
  light.toggle();
  light.toggle();
  ASSERT_THAT(light.getOn(), Eq(false));
}

TEST(Lights, TripleToggle) {
  MockLogger logger;

  Light light(logger);
  light.toggle();
  light.toggle();
  light.toggle();
  ASSERT_THAT(light.getOn(), Eq(true));
}

TEST(Lights, MultipleLights) {
  MockLogger logger;

  Light light;
  Light light_2;
  light.toggle();
  light.toggle();
  light_2.toggle();
  light_2.toggle();
  light.toggle();
  ASSERT_THAT(light.getOn(), Eq(true));
  ASSERT_THAT(light_2.getOn(), Eq(false));
}

TEST(Case, CaseLights) {
  Case case_1(Coordinate(1, 0));

  ASSERT_THAT(case_1.getLight().getOn(), Eq(false));
}

TEST(Case, CaseLights_2) {
  Case case_1(Coordinate(1, 0));

  case_1.getLight().toggle();
  case_1.getLight().toggle();
  ASSERT_THAT(case_1.getLight().getOn(), Eq(false));
}

TEST(Case, CaseLights_3) {
  Case case_1(Coordinate(1, 0));

  case_1.getLight().toggle();
  case_1.getLight().toggle();
  case_1.getLight().toggle();

  ASSERT_THAT(case_1.getLight().getOn(), Eq(true));
}

TEST(Case, CaseLights_3_1) {
  Case case_1(Coordinate(1, 0));

  case_1.getLight().toggle();

  ASSERT_THAT(case_1.getLight().getOn(), Eq(true));
}

TEST(Case, CaseLights_4) {
  Case case_1(Coordinate(1, 0));

  case_1.getLight().toggle();
  case_1.getLight().toggle();
  case_1.getLight().toggle();

  Case case_2(Coordinate(0, 1));
  ASSERT_THAT(case_2.getLight().getOn(), Eq(false));
}

TEST(Case, CaseLights_5) {
  Case case_1(Coordinate(1, 0));

  case_1.getLight().toggle();
  case_1.getLight().toggle();
  case_1.getLight().toggle();

  Case case_2(Coordinate(0, 1));
  case_2.getLight().toggle();
  ASSERT_THAT(case_2.getLight().getOn(), Eq(true));
}

TEST(Case, CaseLights_6) {
  Case case_1(Coordinate(1, 0));

  case_1.getLight().toggle();
  case_1.getLight().toggle();
  case_1.getLight().toggle();

  Case case_2(Coordinate(0, 1));
  case_2.getLight().toggle();
  case_2.getLight().toggle();
  ASSERT_THAT(case_2.getLight().getOn(), Eq(false));
}
TEST(Case, Coordinates_equal) {

  Case case_1(Coordinate(1, 0));
  Case case_2(Coordinate(0, 1));
  Case case_3(Coordinate(1, 0));

  EXPECT_TRUE(case_1.getCoordinate().getX() == case_3.getCoordinate().getX() &&
              case_1.getCoordinate().getY() == case_3.getCoordinate().getY());
  EXPECT_TRUE(case_1.getCoordinate() == case_3.getCoordinate());
}

TEST(Case, Coordinates_NOTequal) {

  Case case_1(Coordinate(1, 0));
  Case case_2(Coordinate(0, 1));
  Case case_3(Coordinate(1, 0));

  EXPECT_FALSE(case_1.getCoordinate() == case_2.getCoordinate());
}

TEST(Grid, size_1) {
  Grid grid_1(4);
  Grid grid_2(4, 4);

  EXPECT_TRUE(grid_1.sizeDimension() == grid_2.sizeDimension());
}

TEST(Grid, size_2) {
  Grid grid_1(4);
  Grid grid_2(2, 8);

  EXPECT_TRUE(grid_1.sizeDimension() != grid_2.sizeDimension());
}

TEST(Grid, On_1) {
  Grid grid_1(4);
  ASSERT_THAT(grid_1.countOn(), Eq(0));
}

TEST(Grid, On_1_1) {
  Grid grid_1(1000);

  grid_1.action(Coordinate(0, 0), Coordinate(0, 0), LightAction::TurnOn);
  ASSERT_THAT(grid_1.countOn(), Eq(1));
}

TEST(Grid, On_1_2) {
  Grid grid_1(1000);

  grid_1.action(Coordinate(0, 0), Coordinate(0, 1), LightAction::TurnOn);
  ASSERT_THAT(grid_1.countOn(), Eq(2));
}

TEST(Grid, Action_uses_width_for_rectangular_grid) {
  Grid grid(2, 3);

  grid.action(Coordinate(1, 2), Coordinate(1, 2), LightAction::TurnOn);

  EXPECT_EQ(grid.lightValueAt(Coordinate(1, 2)), 1);
  EXPECT_EQ(grid.lightValueAt(Coordinate(1, 1)), 0);
}

TEST(Grid, Rejects_invalid_dimensions_and_ranges) {
  EXPECT_THROW(Grid(-1, 3), std::invalid_argument);

  Grid grid(2, 3);
  EXPECT_THROW(
      grid.action(Coordinate(-1, 0), Coordinate(0, 0), LightAction::TurnOn),
      std::out_of_range);
  EXPECT_THROW(
      grid.action(Coordinate(1, 1), Coordinate(0, 0), LightAction::TurnOn),
      std::invalid_argument);
}

TEST(Grid, On_2) {
  Grid grid_1(1000);
  grid_1.action(Coordinate(0, 0), Coordinate(999, 999), LightAction::TurnOn);
  ASSERT_THAT(grid_1.countOn(), Eq(1000 * 1000));
}

TEST(Grid, On_3) {
  Grid grid_1(1000);
  grid_1.action(Coordinate(0, 0), Coordinate(999, 0), LightAction::Toggle);
  ASSERT_THAT(grid_1.countOn(), Eq(1000));
}

TEST(Grid, On_4) {
  Grid grid_1(1000);
  grid_1.action(Coordinate(0, 0), Coordinate(999, 999), LightAction::Toggle);
  grid_1.action(Coordinate(499, 499), Coordinate(500, 500),
                LightAction::TurnOff);
  ASSERT_THAT(grid_1.countOn(), Eq((1000 * 1000) - 4));
}

TEST(Grid, On_5) {
  Grid grid_1(1000);
  grid_1.action(Coordinate(499, 499), Coordinate(500, 500),
                LightAction::TurnOn);
  ASSERT_THAT(grid_1.countOn(), Eq(4));
}

TEST(Grid, On_final_ex1) {
  Grid grid_1(1000);
  grid_1.action(Coordinate(887, 9), Coordinate(959, 629), LightAction::TurnOn);
  grid_1.action(Coordinate(454, 398), Coordinate(844, 448),
                LightAction::TurnOn);
  grid_1.action(Coordinate(539, 243), Coordinate(559, 965),
                LightAction::TurnOff);
  grid_1.action(Coordinate(370, 819), Coordinate(676, 868),
                LightAction::TurnOff);
  grid_1.action(Coordinate(145, 40), Coordinate(370, 997),
                LightAction::TurnOff);
  grid_1.action(Coordinate(301, 3), Coordinate(808, 453), LightAction::TurnOff);
  grid_1.action(Coordinate(351, 678), Coordinate(951, 908),
                LightAction::TurnOn);
  grid_1.action(Coordinate(720, 196), Coordinate(897, 994),
                LightAction::Toggle);
  grid_1.action(Coordinate(831, 394), Coordinate(904, 860),
                LightAction::Toggle);
  ASSERT_THAT(grid_1.countOn(), Eq(230022));
}

TEST(Grid, Bright_1) {
  Grid grid_1(1000, createBrightnessLight);
  grid_1.action(Coordinate(0, 0), Coordinate(0, 0), LightAction::TurnOn);
  ASSERT_THAT(grid_1.countOn(), Eq(1));
}

TEST(Grid, Bright_2) {

  Grid grid_1(1000, createBrightnessLight);
  grid_1.action(Coordinate(0, 0), Coordinate(0, 0), LightAction::Toggle);
  ASSERT_THAT(grid_1.countOn(), Eq(2));
}

TEST(Grid, Bright_2_2) {

  Grid grid_1(1000, createBrightnessLight);
  grid_1.action(Coordinate(0, 0), Coordinate(0, 1), LightAction::Toggle);
  ASSERT_THAT(grid_1.countOn(), Eq(4));
}

TEST(Grid, On_final_ex2) {
  Grid grid_1(1000, createBrightnessLight);
  grid_1.action(Coordinate(887, 9), Coordinate(959, 629), LightAction::TurnOn);
  grid_1.action(Coordinate(454, 398), Coordinate(844, 448),
                LightAction::TurnOn);
  grid_1.action(Coordinate(539, 243), Coordinate(559, 965),
                LightAction::TurnOff);
  grid_1.action(Coordinate(370, 819), Coordinate(676, 868),
                LightAction::TurnOff);
  grid_1.action(Coordinate(145, 40), Coordinate(370, 997),
                LightAction::TurnOff);
  grid_1.action(Coordinate(301, 3), Coordinate(808, 453), LightAction::TurnOff);
  grid_1.action(Coordinate(351, 678), Coordinate(951, 908),
                LightAction::TurnOn);
  grid_1.action(Coordinate(720, 196), Coordinate(897, 994),
                LightAction::Toggle);
  grid_1.action(Coordinate(831, 394), Coordinate(904, 860),
                LightAction::Toggle);
}
