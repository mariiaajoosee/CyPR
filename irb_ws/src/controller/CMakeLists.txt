cmake_minimum_required(VERSION 3.8)
project(controller)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(std_msgs REQUIRED)
# uncomment the following section in order to fill in
# further dependencies manually.
# find_package(<dependency> REQUIRED)

# Includes
include_directories(
 include
)


# Add Executables
add_executable(arm_controller src/arm_controller.cpp)

# Dependencies
ament_target_dependencies(arm_controller rclcpp geometry_msgs std_msgs)

install(TARGETS
 arm_controller
 DESTINATION lib/${PROJECT_NAME}
)

ament_package()
