cmake_minimum_required(VERSION 3.8)
project(gpio_hardware)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(hardware_interface REQUIRED)
find_package(pluginlib REQUIRED)

# Find Pigpio (installed to /usr/local/lib when built from source)
find_library(PIGPIO_LIBRARIES pigpio REQUIRED)
include_directories(/usr/local/include)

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

add_library(gpio_hardware SHARED
  src/gpio_hardware.cpp
)

ament_target_dependencies(gpio_hardware
  rclcpp
  hardware_interface
  pluginlib
)

# Link Pigpio library
target_link_libraries(gpio_hardware
  ${PIGPIO_LIBRARIES}
)


pluginlib_export_plugin_description_file(hardware_interface gpio_hardware.xml)

install(TARGETS ${PROJECT_NAME}
  DESTINATION lib)

install(FILES gpio_hardware.xml
  DESTINATION share/${PROJECT_NAME})


ament_export_dependencies(rclcpp hardware_interface pluginlib)
ament_export_libraries(gpio_hardware)
ament_package()
