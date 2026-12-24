set(CMAKE_POSITION_INDEPENDENT_CODE ON)

add_executable(lattice)
target_sources(lattice
    PRIVATE
        "${PROJECT_SOURCE_DIR}/src/main.cpp"
)
target_link_libraries(lattice
    PUBLIC
        argparse::argparse
        lattice::Lattice
        lattice::Logger
)

install(TARGETS lattice)

add_library(lattice_lattice)
add_library(lattice::Lattice ALIAS lattice_lattice)

target_sources(lattice_lattice
    PRIVATE
        "${PROJECT_SOURCE_DIR}/src/Lattice.cpp"
    PUBLIC FILE_SET CXX_MODULES
        BASE_DIRS "${PROJECT_SOURCE_DIR}/modules"
        FILES
            "${PROJECT_SOURCE_DIR}/modules/Lattice.cppm"
)

target_link_libraries(lattice_lattice
    PRIVATE
        lattice::Plugins
        lattice::Registry
        lattice::Object
        lattice::Logger
        lattice::Scheduler
        yaml-cpp::yaml-cpp
)

set_target_properties(lattice_lattice PROPERTIES
    EXPORT_NAME Lattice
)

install(
    TARGETS lattice_lattice
    EXPORT LatticeTargets
    FILE_SET CXX_MODULES DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}/Lattice/modules"
)

add_library(lattice_registry SHARED)
add_library(lattice::Registry ALIAS lattice_registry)

target_sources(lattice_registry
    PRIVATE
        "${PROJECT_SOURCE_DIR}/src/Registry.cpp"
    PUBLIC FILE_SET CXX_MODULES
        BASE_DIRS "${PROJECT_SOURCE_DIR}/modules"
        FILES
            "${PROJECT_SOURCE_DIR}/modules/Registry.cppm"
)

set_target_properties(lattice_registry PROPERTIES
    EXPORT_NAME Registry
)

install(
    TARGETS lattice_registry
    EXPORT LatticeTargets
    FILE_SET CXX_MODULES DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}/Lattice/modules"
)

add_library(lattice_ifactory SHARED)
add_library(lattice::IFactory ALIAS lattice_ifactory)

target_sources(lattice_ifactory
    PUBLIC FILE_SET CXX_MODULES
        BASE_DIRS "${PROJECT_SOURCE_DIR}/modules"
        FILES
            "${PROJECT_SOURCE_DIR}/modules/IFactory.cppm"
)

set_target_properties(lattice_ifactory PROPERTIES
    EXPORT_NAME IFactory
)

install(
    TARGETS lattice_ifactory
    EXPORT LatticeTargets
    FILE_SET CXX_MODULES DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}/Lattice/modules"
)

add_library(lattice_scheduler SHARED)
add_library(lattice::Scheduler ALIAS lattice_scheduler)

target_sources(lattice_scheduler
    PRIVATE
        "${PROJECT_SOURCE_DIR}/src/Scheduler.cpp"
    PUBLIC FILE_SET CXX_MODULES
        BASE_DIRS "${PROJECT_SOURCE_DIR}/modules"
        FILES
            "${PROJECT_SOURCE_DIR}/modules/Scheduler.cppm"
)

target_link_libraries(lattice_scheduler
    PUBLIC
        lattice::Object
    PRIVATE
        lattice::Logger
)

set_target_properties(lattice_scheduler PROPERTIES
    EXPORT_NAME Scheduler
)

install(
    TARGETS lattice_scheduler
    EXPORT LatticeTargets
    FILE_SET CXX_MODULES DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}/Lattice/modules"
)

install(
    EXPORT LatticeTargets
    FILE LatticeTargets.cmake
    NAMESPACE lattice::
    DESTINATION "${CMAKE_INSTALL_LIBDIR}/cmake/Lattice"
    CXX_MODULES_DIRECTORY modules
)

add_subdirectory(Object)
add_subdirectory(Tooling)
add_subdirectory(System)
add_subdirectory(Plugins)
add_subdirectory(Cache)
add_subdirectory(Logger)
