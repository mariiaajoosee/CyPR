cmake_minimum_required(VERSION 3.8)
project(navigation)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(rosidl_default_generators REQUIRED)

rosidl_generate_interfaces (${PROJECT_NAME}
"srv/Power.srv"

)
# uncomment the following section in order to fill in
# further dependencies manually.
# find_package(<dependency> REQUIRED)

# Includes
include_directories(
 include
)

# Install launch files and related config files.
install(DIRECTORY
 DESTINATION share/${PROJECT_NAME}
)

# Add Executables
add_executable(reactive src/reactive.cpp)

rosidl_get_typesupport_target(cpp_typesupport_target
   ${PROJECT_NAME} "rosidl_typesupport_cpp")

target_link_libraries(reactive "${cpp_typesupport_target}")

# Dependencies
ament_target_dependencies(reactive rclcpp sensor_msgs geometry_msgs)

# Declare and install executables
install(TARGETS
 reactive
 DESTINATION lib/${PROJECT_NAME}
)

ament_package()
