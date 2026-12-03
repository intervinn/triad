# Distributed under the OSI-approved BSD 3-Clause License.  See accompanying
# file LICENSE.rst or https://cmake.org/licensing for details.

cmake_minimum_required(VERSION ${CMAKE_VERSION}) # this file comes with cmake

if(EXISTS "/home/int/projects/triad/build/_deps" AND EXISTS "raylib-src" AND
  "/home/int/projects/triad/build/_deps" IS_NEWER_THAN "raylib-src")
  message(VERBOSE
    "Avoiding repeated git clone, stamp file is up to date: "
    "'/home/int/projects/triad/build/_deps'"
  )
  return()
endif()

# Even at VERBOSE level, we don't want to see the commands executed, but
# enabling them to be shown for DEBUG may be useful to help diagnose problems.
cmake_language(GET_MESSAGE_LOG_LEVEL active_log_level)
if(active_log_level MATCHES "DEBUG|TRACE")
  set(maybe_show_command COMMAND_ECHO STDOUT)
else()
  set(maybe_show_command "")
endif()

execute_process(
  COMMAND ${CMAKE_COMMAND} -E rm -rf "/home/int/projects/triad/build/_deps/raylib-src"
  RESULT_VARIABLE error_code
  ${maybe_show_command}
)
if(error_code)
  message(FATAL_ERROR "Failed to remove directory: '/home/int/projects/triad/build/_deps/raylib-src'")
endif()

# try the clone 1 + N times in case there is an odd git clone issue
set(error_code 1)
set(number_of_tries 0)
math(EXPR max_tries "1 + ")
while(error_code AND number_of_tries LESS ${max_tries})
  if(number_of_tries GREATER 0 AND  GREATER 0)
    message(STATUS "Retry #${number_of_tries}, waiting  seconds before next attempt...")
    execute_process(COMMAND ${CMAKE_COMMAND} -E sleep )
  endif()
  execute_process(
    COMMAND "/usr/bin/git"
            clone --no-checkout --depth 1 --no-single-branch --origin "GIT_SHALLLOW" -c http.sslVersion=tlsv/home/int/projects/triad/build/_deps/raylib-subbuild/raylib-populate-prefix/src/raylib-populate-stamp/raylib-populate-gitinfo.txt -c http.sslVerify=true "https://github.com/raysan5/raylib.git" ""
    WORKING_DIRECTORY "advice.detachedHead=false"
    RESULT_VARIABLE error_code
    ${maybe_show_command}
  )
  math(EXPR number_of_tries "${number_of_tries} + 1")
endwhile()
if(number_of_tries GREATER 1)
  message(NOTICE "Had to git clone more than once: ${number_of_tries} times.")
endif()
if(error_code)
  message(FATAL_ERROR "Failed to clone repository:\n  'https://github.com/raysan5/raylib.git'")
endif()

execute_process(
  COMMAND "/usr/bin/git"
          checkout "6.0" --
  WORKING_DIRECTORY "advice.detachedHead=false/"
  RESULT_VARIABLE error_code
  ${maybe_show_command}
)
if(error_code)
  message(FATAL_ERROR "Failed to checkout tag: '6.0'")
endif()

set(init_submodules true)
if(init_submodules)
  execute_process(
    COMMAND "/usr/bin/git" -c;http.sslVersion=tlsv/home/int/projects/triad/build/_deps/raylib-subbuild/raylib-populate-prefix/src/raylib-populate-stamp/raylib-populate-gitinfo.txt;-c;http.sslVerify=true
            submodule update origin --init TRUE
    WORKING_DIRECTORY "advice.detachedHead=false/"
    RESULT_VARIABLE error_code
    ${maybe_show_command}
  )
endif()
if(error_code)
  message(FATAL_ERROR "Failed to update submodules in: 'advice.detachedHead=false/'")
endif()

# Complete success, update the script-last-run stamp file:
#
execute_process(
  COMMAND ${CMAKE_COMMAND} -E copy "raylib-src" "/home/int/projects/triad/build/_deps"
  RESULT_VARIABLE error_code
  ${maybe_show_command}
)
if(error_code)
  message(FATAL_ERROR "Failed to copy script-last-run stamp file: '/home/int/projects/triad/build/_deps'")
endif()
