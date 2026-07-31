#include "mav_control_test/mav_control_test.hpp"

int main(int argc, char **argv) {
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<MavControlTestNode>());
  rclcpp::shutdown();
  return 0;
}
