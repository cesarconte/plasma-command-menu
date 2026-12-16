cmake_minimum_required(VERSION 3.16)
project(PlasmaCommandMenu VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(ECM 6.0.0 REQUIRED NO_MODULE)
set(CMAKE_MODULE_PATH ${ECM_MODULE_PATH})

include(KDEInstallDirs)
include(KDECMakeSettings)
include(KDECompilerSettings NO_POLICY_SCOPE)
include(FeatureSummary)

find_package(Qt6 6.6 REQUIRED COMPONENTS Core Gui Qml Quick DBus)
qt_policy(SET QTP0001 NEW)
find_package(KF6 6.0 REQUIRED COMPONENTS CoreAddons Config KIO Service)

add_library(commandmenucore STATIC
    src/menuparser.h src/menuparser.cpp
    src/providerslogic.h src/providerslogic.cpp
)
target_include_directories(commandmenucore PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)
target_link_libraries(commandmenucore PUBLIC Qt6::Core)
target_compile_options(commandmenucore PRIVATE -Wall -Wextra)

qt_add_qml_module(commandmenuplugin
    URI org.cesar.commandmenu
    VERSION 1.0
    NO_PLUGIN_OPTIONAL
    PLUGIN_TARGET commandmenuplugin
    SOURCES
        src/menubackend.h src/menubackend.cpp
        src/menulistmodel.h src/menulistmodel.cpp
    OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/org/cesar/commandmenu
)

set_target_properties(commandmenuplugin PROPERTIES PREFIX "lib")

target_include_directories(commandmenuplugin PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
target_compile_options(commandmenuplugin PRIVATE -Wall -Wextra)

target_link_libraries(commandmenuplugin PRIVATE
    commandmenucore
    Qt6::Core Qt6::Gui Qt6::Qml Qt6::Quick Qt6::DBus
    KF6::CoreAddons KF6::ConfigCore KF6::KIOCore KF6::KIOGui KF6::Service)

install(TARGETS commandmenuplugin DESTINATION ${KDE_INSTALL_QMLDIR}/org/cesar/commandmenu)
install(FILES ${CMAKE_BINARY_DIR}/org/cesar/commandmenu/qmldir DESTINATION ${KDE_INSTALL_QMLDIR}/org/cesar/commandmenu)
install(FILES ${CMAKE_BINARY_DIR}/org/cesar/commandmenu/commandmenuplugin.qmltypes DESTINATION ${KDE_INSTALL_QMLDIR}/org/cesar/commandmenu OPTIONAL)
install(DIRECTORY contents/ DESTINATION ${KDE_INSTALL_DATADIR}/plasma/plasmoids/org.cesar.commandmenu/contents)
install(FILES metadata.json DESTINATION ${KDE_INSTALL_DATADIR}/plasma/plasmoids/org.cesar.commandmenu)
install(FILES contents/icons/org.cesar.commandmenu-symbolic.svg
    DESTINATION ${KDE_INSTALL_DATADIR}/icons/hicolor/scalable/apps)
install(FILES contents/icons/org.cesar.commandmenu-symbolic.svg
    DESTINATION ${KDE_INSTALL_DATADIR}/icons/hicolor/scalable/status)
if(CMAKE_INSTALL_PREFIX STREQUAL "/usr" OR CMAKE_INSTALL_PREFIX STREQUAL "/usr/local")
    # Helper privilegiado de Seguridad: en instalaciones de sistema (/usr) queda
    # root-owned vía el paquete; las entradas del menú lo exigen en /usr/libexec.
    install(PROGRAMS packaging/cesar-security-toggle DESTINATION libexec)
    # Helpers de instalación (Windows VM / Battle.net) que invocan las entradas
    # del menú vía Konsole; en ~/.local deben existir solo en /usr/libexec:
    install(PROGRAMS packaging/cesar-windows-vm packaging/cesar-battlenet DESTINATION libexec)
endif()

include(CTest)
if(BUILD_TESTING)
    find_package(Qt6 6.6 REQUIRED COMPONENTS Test)
    add_subdirectory(tests)
endif()

feature_summary(WHAT ALL FATAL_ON_MISSING_REQUIRED_PACKAGES)
