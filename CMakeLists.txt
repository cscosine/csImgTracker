cmake_minimum_required(VERSION 3.31)

# before project(): the oldest macOS the binaries run on (Qt 6.12)
include(csCMakeSetup)
cs_macos_deployment_target(14.4)

project(csImgTrackerSol VERSION 0.2.5 LANGUAGES CXX)

# add the csCMake system
include(csCMake)

cs_initialize_project(
  NAMESPACE csImgTracker
  CXX_STANDARD 17
  # the default configurations supported by this project; Paranoid (Debug with every standard library check) is
  # csCMake's (no tests: no Coverage or Sanitize)
  DEFAULT_CONFIG Debug Release Paranoid
  DEFAULT_CONFIG_MAPPED RelWithDebInfo
  MAPPED_TO "RelWithDebInfo,Release,"
)

# add libs, executables, etc
add_subdirectory(csImgTracker)
# add_subdirectory(...)
