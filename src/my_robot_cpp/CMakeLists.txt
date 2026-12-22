cmake_minimum_required(VERSION 3.20)
project(my_robot_cpp)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)

add_executable(my_first_node src/my_first_node.cpp)
target_link_libraries(my_first_node PUBLIC
  rclcpp::rclcpp
)

add_executable(talker src/talker.cpp)
target_link_libraries(talker PUBLIC
  rclcpp::rclcpp
  std_msgs::std_msgs
)

add_executable(listener src/listener.cpp)
target_link_libraries(listener PUBLIC
  rclcpp::rclcpp
  std_msgs::std_msgs
)

install(TARGETS
  my_first_node
  talker
  listener
  DESTINATION lib/${PROJECT_NAME}
)

if(BUILD_TESTING)
  find_package(ament_lint_auto REQUIRED)
  # the following line skips the linter which checks for copyrights
  # comment the line when a copyright and license is added to all source files
  set(ament_cmake_copyright_FOUND TRUE)
  # the following line skips cpplint (only works in a git repo)
  # comment the line when this package is in a git repo and when
  # a copyright and license is added to all source files
  set(ament_cmake_cpplint_FOUND TRUE)
  ament_lint_auto_find_test_dependencies()
endif()

ament_package()
