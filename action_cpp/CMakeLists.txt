cmake_minimum_required(VERSION 3.8)
project(action_cpp)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(rclcpp_action REQUIRED)
find_package(std_msgs REQUIRED)
find_package(action_interface REQUIRED)

# add executables
file(GLOB SRCS 
  "src/countdown_svr/*.cpp")
message(STATUS "SRCS: ${SRCS}")
add_executable(countdown_svr ${SRCS})
ament_target_dependencies(countdown_svr rclcpp rclcpp_action std_msgs action_interface)
# target_link_libraries(countdown_svr PUBLIC artf::dtcore)
target_include_directories(countdown_svr PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/src/countdown_svr>
  $<INSTALL_INTERFACE:include/countdown_svr>)

file(GLOB SRCS 
  "src/fibonacci_svr/*.cpp")
message(STATUS "SRCS: ${SRCS}")
add_executable(fibonacci_svr ${SRCS})
ament_target_dependencies(fibonacci_svr rclcpp rclcpp_action std_msgs action_interface)
# target_link_libraries(fibonacci_svr PUBLIC artf::dtcore)
target_include_directories(fibonacci_svr PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/src/fibonacci_svr>
  $<INSTALL_INTERFACE:include/fibonacci_svr>)

file(GLOB SRCS 
  "src/countdown_cli/*.cpp")
message(STATUS "SRCS: ${SRCS}")
add_executable(countdown_cli ${SRCS})
ament_target_dependencies(countdown_cli rclcpp rclcpp_action std_msgs action_interface)
# target_link_libraries(countdown_cli PUBLIC artf::dtcore)
target_include_directories(countdown_cli PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/src/countdown_cli>
  $<INSTALL_INTERFACE:include/countdown_cli>)

file(GLOB SRCS 
  "src/fibonacci_cli/*.cpp")
message(STATUS "SRCS: ${SRCS}")
add_executable(fibonacci_cli ${SRCS})
ament_target_dependencies(fibonacci_cli rclcpp rclcpp_action std_msgs action_interface)
# target_link_libraries(fibonacci_cli PUBLIC artf::dtcore)
target_include_directories(fibonacci_cli PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/src/fibonacci_cli>
  $<INSTALL_INTERFACE:include/fibonacci_cli>)

# install target
install(TARGETS
  countdown_svr
  DESTINATION lib/${PROJECT_NAME})

install(TARGETS
  fibonacci_svr
  DESTINATION lib/${PROJECT_NAME})

install(TARGETS
  countdown_cli
  DESTINATION lib/${PROJECT_NAME})

install(TARGETS
  fibonacci_cli
  DESTINATION lib/${PROJECT_NAME})

ament_package()
