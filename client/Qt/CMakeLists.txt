cmake_minimum_required(VERSION 3.16)
project(EatDecider-Qt VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_INCLUDE_CURRENT_DIR ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(QT6_DIR "F:/IDE.2/QT/6.5.3/mingw_64/lib/cmake/Qt6" CACHE PATH "Qt6 CMake config directory")
list(APPEND CMAKE_PREFIX_PATH "F:/IDE.2/QT/6.5.3/mingw_64/lib/cmake")

find_package(Qt6 REQUIRED COMPONENTS Core Network Widgets Sql WebSockets Xml Gui)

if(WIN32)
    get_target_property(QT6_CORE_LOCATION Qt6::Core IMPORTED_LOCATION)
    get_filename_component(QT6_BIN_DIR ${QT6_CORE_LOCATION} DIRECTORY)
    get_filename_component(QT6_PREFIX_DIR ${QT6_BIN_DIR} DIRECTORY)
    set(QT6_PLUGINS_DIR "${QT6_PREFIX_DIR}/plugins")
    
    function(copy_qt_dll TARGET_NAME)
        add_custom_command(TARGET ${TARGET_NAME} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${QT6_BIN_DIR}/Qt6Core.dll"
                "$<TARGET_FILE_DIR:${TARGET_NAME}>/Qt6Core.dll"
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${QT6_BIN_DIR}/Qt6Core5Compat.dll"
                "$<TARGET_FILE_DIR:${TARGET_NAME}>/Qt6Core5Compat.dll"
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${QT6_BIN_DIR}/Qt6Network.dll"
                "$<TARGET_FILE_DIR:${TARGET_NAME}>/Qt6Network.dll"
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${QT6_BIN_DIR}/Qt6Sql.dll"
                "$<TARGET_FILE_DIR:${TARGET_NAME}>/Qt6Sql.dll"
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${QT6_BIN_DIR}/Qt6Widgets.dll"
                "$<TARGET_FILE_DIR:${TARGET_NAME}>/Qt6Widgets.dll"
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${QT6_BIN_DIR}/Qt6Gui.dll"
                "$<TARGET_FILE_DIR:${TARGET_NAME}>/Qt6Gui.dll"
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${QT6_BIN_DIR}/Qt6WebSockets.dll"
                "$<TARGET_FILE_DIR:${TARGET_NAME}>/Qt6WebSockets.dll"
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${QT6_BIN_DIR}/Qt6Xml.dll"
                "$<TARGET_FILE_DIR:${TARGET_NAME}>/Qt6Xml.dll"
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${QT6_BIN_DIR}/libgcc_s_seh-1.dll"
                "$<TARGET_FILE_DIR:${TARGET_NAME}>/libgcc_s_seh-1.dll"
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${QT6_BIN_DIR}/libstdc++-6.dll"
                "$<TARGET_FILE_DIR:${TARGET_NAME}>/libstdc++-6.dll"
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${QT6_BIN_DIR}/libwinpthread-1.dll"
                "$<TARGET_FILE_DIR:${TARGET_NAME}>/libwinpthread-1.dll"
            COMMAND ${CMAKE_COMMAND} -E make_directory
                "$<TARGET_FILE_DIR:${TARGET_NAME}>/platforms"
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${QT6_PLUGINS_DIR}/platforms/qwindows.dll"
                "$<TARGET_FILE_DIR:${TARGET_NAME}>/platforms/qwindows.dll"
            COMMAND ${CMAKE_COMMAND} -E make_directory
                "$<TARGET_FILE_DIR:${TARGET_NAME}>/imageformats"
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${QT6_PLUGINS_DIR}/imageformats/qjpeg.dll"
                "$<TARGET_FILE_DIR:${TARGET_NAME}>/imageformats/qjpeg.dll"
            COMMAND ${CMAKE_COMMAND} -E make_directory
                "$<TARGET_FILE_DIR:${TARGET_NAME}>/sqldrivers"
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${QT6_PLUGINS_DIR}/sqldrivers/qsqlite.dll"
                "$<TARGET_FILE_DIR:${TARGET_NAME}>/sqldrivers/qsqlite.dll"
            COMMENT "Copying Qt6 DLLs and plugins to ${TARGET_NAME} output directory"
        )
    endfunction()
endif()

set(SOULKIT_DIR "${PROJECT_SOURCE_DIR}/../../soulkit/KITForSC")
include_directories(${SOULKIT_DIR}/include)

set(CLIENT_HEADERS
    src/presentation/pages/HomePage.h
    src/presentation/pages/HistoryPage.h
    src/presentation/pages/LotteryPage.h
    src/presentation/pages/MapPage.h
    src/presentation/widgets/ResultCard.h
    src/presentation/widgets/FilterPanel.h
    src/presentation/widgets/NavigationBar.h
    src/presentation/dialogs/SettingsDialog.h
    src/presentation/navigation/NavigationManager.h
    src/application/ports/IDecisionService.h
    src/application/ports/IHistoryService.h
    src/application/ports/IPreferenceService.h
    src/application/services/DecisionService.h
    src/application/services/HistoryService.h
    src/application/services/PreferenceService.h
    src/application/viewmodels/LotteryViewModel.h
    src/application/viewmodels/HistoryViewModel.h
    src/application/viewmodels/PreferenceViewModel.h
    src/application/viewmodels/FilterViewModel.h
    src/domain/models/Poi.h
    src/domain/models/Location.h
    src/domain/models/Filter.h
    src/domain/models/DecisionPool.h
    src/domain/models/HistoryRecord.h
    src/domain/models/Preference.h
    src/domain/models/DecisionSession.h
    src/domain/engine/LotteryEngine.h
    src/infrastructure/http/ApiClient.h
    src/infrastructure/http/HttpClient.h
    src/infrastructure/repository/HistoryRepository.h
    src/infrastructure/repository/PreferenceRepository.h
    src/infrastructure/repository/SqliteManager.h
    src/infrastructure/providers/IPoiProvider.h
    src/common/utils/AppSettings.h
    src/common/utils/Logger.h
    src/common/constants/AppConstants.h
    src/MainWindow.h
)

set(CLIENT_SOURCES
    src/presentation/pages/HomePage.cpp
    src/presentation/pages/HistoryPage.cpp
    src/presentation/pages/LotteryPage.cpp
    src/presentation/pages/MapPage.cpp
    src/presentation/widgets/ResultCard.cpp
    src/presentation/widgets/FilterPanel.cpp
    src/presentation/widgets/NavigationBar.cpp
    src/presentation/dialogs/SettingsDialog.cpp
    src/presentation/navigation/NavigationManager.cpp
    src/application/services/DecisionService.cpp
    src/application/services/HistoryService.cpp
    src/application/services/PreferenceService.cpp
    src/application/viewmodels/LotteryViewModel.cpp
    src/application/viewmodels/HistoryViewModel.cpp
    src/application/viewmodels/PreferenceViewModel.cpp
    src/application/viewmodels/FilterViewModel.cpp
    src/domain/models/Poi.cpp
    src/domain/models/Location.cpp
    src/domain/models/Filter.cpp
    src/domain/models/DecisionPool.cpp
    src/domain/models/HistoryRecord.cpp
    src/domain/models/Preference.cpp
    src/domain/models/DecisionSession.cpp
    src/domain/engine/LotteryEngine.cpp
    src/infrastructure/http/ApiClient.cpp
    src/infrastructure/http/HttpClient.cpp
    src/infrastructure/repository/HistoryRepository.cpp
    src/infrastructure/repository/PreferenceRepository.cpp
    src/infrastructure/repository/SqliteManager.cpp
    src/common/utils/AppSettings.cpp
    src/common/constants/AppConstants.cpp
    src/MainWindow.cpp
    src/main.cpp
    src/resources/resources.qrc
)

add_executable(EatDecider-Qt
    ${CLIENT_HEADERS}
    ${CLIENT_SOURCES}
)

target_link_libraries(EatDecider-Qt PRIVATE
    ${SOULKIT_DIR}/build/libsoul_auth.a
    ${SOULKIT_DIR}/build/libsoul_base.a
    ${SOULKIT_DIR}/build/libsoul_ui.a
    ${SOULKIT_DIR}/build/libsoul_network.a
    ${SOULKIT_DIR}/build/libsoul_storage.a
    ${SOULKIT_DIR}/build/libsoul_configuration.a
    ${SOULKIT_DIR}/build/libsoul_utils.a
    ${SOULKIT_DIR}/build/libsoul_logging.a
    ${SOULKIT_DIR}/build/libsoul_event.a
    ${SOULKIT_DIR}/build/libsoul_async.a
    ${SOULKIT_DIR}/build/libsoul_core.a
    Qt6::Core
    Qt6::Network
    Qt6::WebSockets
    Qt6::Widgets
    Qt6::Sql
    Qt6::Xml
    Qt6::Gui
)

copy_qt_dll(EatDecider-Qt)