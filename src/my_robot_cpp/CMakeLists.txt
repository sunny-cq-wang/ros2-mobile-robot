cmake_minimum_required(VERSION 3.20)
project(my_robot_cpp)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)
find_package(example_interfaces REQUIRED)
find_package(rclcpp_action REQUIRED)
find_package(my_robot_interfaces REQUIRED)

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

add_executable(add_two_ints_server src/add_two_ints_server.cpp) 
target_link_libraries(add_two_ints_server PUBLIC
  rclcpp::rclcpp
  example_interfaces::example_interfaces
)

add_executable(add_two_ints_client src/add_two_ints_client.cpp)
target_link_libraries(add_two_ints_client PUBLIC
  rclcpp::rclcpp
  example_interfaces::example_interfaces
)

add_executable(fibonacci_action_server src/fibonacci_action_server.cpp)
target_link_libraries(fibonacci_action_server PUBLIC
  rclcpp::rclcpp
  rclcpp_action::rclcpp_action
  example_interfaces::example_interfaces
)

add_executable(fibonacci_action_client src/fibonacci_action_client.cpp)
target_link_libraries(fibonacci_action_client PUBLIC
  rclcpp::rclcpp
  rclcpp_action::rclcpp_action
  example_interfaces::example_interfaces
)

add_executable(sensor_subscriber src/sensor_subscriber.cpp)
target_link_libraries(sensor_subscriber PUBLIC
  rclcpp::rclcpp
  my_robot_interfaces::my_robot_interfaces__rosidl_typesupport_cpp
)

add_executable(sensor_service_client src/sensor_service_client.cpp)
target_link_libraries(sensor_service_client PUBLIC
  rclcpp::rclcpp
  my_robot_interfaces::my_robot_interfaces__rosidl_typesupport_cpp
)

add_executable(scan_environment_client src/scan_environment_client.cpp)
target_link_libraries(scan_environment_client PUBLIC
  rclcpp::rclcpp
  rclcpp_action::rclcpp_action
  my_robot_interfaces::my_robot_interfaces__rosidl_typesupport_cpp
)

install(TARGETS
  my_first_node
  talker
  listener
  add_two_ints_server
  add_two_ints_client
  fibonacci_action_server
  fibonacci_action_client
  sensor_subscriber
  sensor_service_client
  scan_environment_client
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
