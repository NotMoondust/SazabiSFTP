
cmake_minimum_required(VERSION 3.20)

project(SazabiFTP
    VERSION 0.1.0
    DESCRIPTION "A really stupid file transfer application using ssh/sftp"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Qt6 REQUIRED COMPONENTS Widgets)
find_package(PkgConfig REQUIRED)
pkg_check_modules(LIBSSH REQUIRED IMPORTED_TARGET libssh)

qt_standard_project_setup()

qt_add_executable(SazabiSFTP
    src/main.cpp
)
qt_add_resources(SazabiSFTP "SazabiSFTP_images"
	PREFIX "/"
	FILES
		resources/Sazabi.png
)

target_link_libraries(SazabiSFTP
    PRIVATE
        Qt6::Widgets
        PkgConfig::LIBSSH
)

