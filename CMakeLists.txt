cmake_minimum_required(VERSION 3.19)
project(travel-analyzer LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core)

qt_standard_project_setup()

qt_add_executable(travel-analyzer
    traveldataio.cpp
    traveldataio.h
    main.cpp
    monitoringconstants.h
    travelanalyzer.cpp
    travelanalyzer.h
)

target_compile_features(travel-analyzer PRIVATE cxx_std_17)

target_compile_definitions(travel-analyzer
    PRIVATE
        PROJECT_ROOT_PATH="${CMAKE_CURRENT_SOURCE_DIR}"
)

target_link_libraries(travel-analyzer
    PRIVATE
        Qt::Core
)

install(TARGETS travel-analyzer
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)
