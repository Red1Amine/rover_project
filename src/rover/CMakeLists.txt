cmake_minimum_required(VERSION 3.8)
project(rover)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(tf2 REQUIRED)
find_package(tf2_ros REQUIRED)
find_package(urdf REQUIRED)

# Tell the compiler where to find the .hpp headers
include_directories(include)

# Create an executable named "teleop_node" from our .cpp file
add_executable(teleop_node src/teleop.cpp)
add_executable(motor_controller_node src/motor_controller.cpp)

# Link the ROS 2 dependencies to this executable
ament_target_dependencies(teleop_node rclcpp geometry_msgs sensor_msgs)
ament_target_dependencies(motor_controller_node rclcpp geometry_msgs sensor_msgs tf2 tf2_ros urdf)

# Install rule: tell ROS 2 where to put the final executable
install(TARGETS
  teleop_node
  DESTINATION lib/${PROJECT_NAME}
)
install(TARGETS
  motor_controller_node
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

# Install the launch directory so ROS 2 can find the Python scripts
install(DIRECTORY
  launch
  DESTINATION share/${PROJECT_NAME}
)
install(DIRECTORY
  urdf
  DESTINATION share/${PROJECT_NAME}
)

ament_package()
