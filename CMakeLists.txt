cmake_minimum_required(VERSION 3.16)

project(ProjectTwo LANGUAGES CXX)

# This project only supports macOS with Clang (Apple Clang or Homebrew LLVM)
if(NOT APPLE OR NOT CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  message(FATAL_ERROR "ProjectTwo supports macOS with Clang only.")
endif()



set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(WARNINGS_AS_ERRORS "Treat warnings as errors" OFF)
option(ENABLE_SANITIZERS "Enable ASan and UBSan (turn OFF to use leaks)" ON)
option(COURSE_DEBUG "Print the hash map and sorted list after loading" OFF)


add_executable(ProjectTwo ProjectTwo.cpp)

if(COURSE_DEBUG)
  target_compile_definitions(ProjectTwo PRIVATE COURSE_DEBUG)
endif()

target_compile_options(ProjectTwo PRIVATE
    -Wall
    -Wextra
    -Wpedantic
    -Wshadow
    -Wnon-virtual-dtor
    -Wold-style-cast
    -Wcast-align
    -Wunused
    -Woverloaded-virtual
    -Wconversion
    -Wsign-conversion
    -Wnull-dereference
    -Wdouble-promotion
    -Wformat=2
    -Wimplicit-fallthrough
    -Wundef
    -Wuninitialized
    -Wswitch-enum
    -Wunreachable-code-aggressive
    -D_LIBCPP_HARDENING_MODE=_LIBCPP_HARDENING_MODE_EXTENSIVE
    -g
    -O0
    $<$<BOOL:${WARNINGS_AS_ERRORS}>:-Werror>
)

if(ENABLE_SANITIZERS)
  target_compile_options(ProjectTwo PRIVATE
      -fsanitize=address,undefined
      -fsanitize-address-use-after-scope
      -fno-omit-frame-pointer
      -fno-optimize-sibling-calls
  )
  target_link_options(ProjectTwo PRIVATE -fsanitize=address,undefined)
endif()

# Sign with get-task-allow after every build so leaks and lldb can attach
set(ENTITLEMENTS "${CMAKE_BINARY_DIR}/debug-entitlements.plist")
file(WRITE "${ENTITLEMENTS}" [=[
<?xml version="1.0" encoding="UTF-8"?>
<!DOCTYPE plist PUBLIC "-//Apple//DTD PLIST 1.0//EN" "http://www.apple.com/DTDs/PropertyList-1.0.dtd">
<plist version="1.0">
<dict>
  <key>com.apple.security.get-task-allow</key>
  <true/>
</dict>
</plist>
]=])

add_custom_command(TARGET ProjectTwo POST_BUILD
  COMMAND codesign -s - -f --entitlements "${ENTITLEMENTS}" "$<TARGET_FILE:ProjectTwo>"
  COMMENT "Signing ProjectTwo for leaks"
  VERBATIM)

# run_leaks: loads the CSV (menu 1), exits (menu 9), then reports leaks
set(LEAKS_FILE "bad.csv" CACHE STRING "CSV file passed with -f when running leaks")

if(ENABLE_SANITIZERS)
  add_custom_target(run_leaks
    COMMAND ${CMAKE_COMMAND} -E echo "run_leaks needs a build without sanitizers: configure with -DENABLE_SANITIZERS=OFF"
    COMMAND ${CMAKE_COMMAND} -E false)
else()
  add_custom_target(run_leaks
    COMMAND sh -c "printf '1\\n9\\n' | leaks --atExit -- \"$<TARGET_FILE:ProjectTwo>\" -f \"${LEAKS_FILE}\""
    DEPENDS ProjectTwo
    WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}"
    USES_TERMINAL
    VERBATIM)
endif()
