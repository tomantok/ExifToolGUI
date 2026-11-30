cmake_minimum_required(VERSION 3.10)

# Release workflows may override this with the pushed Git tag.
set(APP_VERSION "0.1.0" CACHE STRING "ExifToolGUI package version")
project(ExifToolGUI VERSION ${APP_VERSION})

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt5 REQUIRED COMPONENTS Widgets)

add_executable(exiftoolgui
    src/main.cpp
    src/mainwindow.cpp
    src/filetablemodel.cpp
    resources.qrc
)

target_link_libraries(exiftoolgui Qt5::Widgets)

include(GNUInstallDirs)

install(TARGETS exiftoolgui
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
install(
    FILES packaging/exiftoolgui.desktop
    DESTINATION ${CMAKE_INSTALL_DATADIR}/applications
)
install(
    FILES packaging/exiftoolgui.svg
    DESTINATION ${CMAKE_INSTALL_DATADIR}/icons/hicolor/scalable/apps
)

set(CPACK_GENERATOR "DEB")
set(CPACK_PACKAGE_NAME "exiftoolgui")
set(CPACK_PACKAGE_VENDOR "ExifToolGUI")
set(CPACK_PACKAGE_CONTACT "Tom Antok <hi@tomantok.com>")
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "A simple graphical interface for ExifTool")
set(CPACK_DEBIAN_PACKAGE_SHLIBDEPS ON)
set(CPACK_DEBIAN_FILE_NAME DEB-DEFAULT)
include(CPack)
