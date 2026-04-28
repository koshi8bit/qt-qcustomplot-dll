cmake_minimum_required(VERSION 3.16)
project(qcp-test-app LANGUAGES CXX)

# 1. Настройка Qt для приложения
find_package(Qt6 COMPONENTS Widgets)
if(NOT Qt6_FOUND)
    find_package(Qt5 COMPONENTS Widgets REQUIRED)
endif()

qt_standard_project_setup()

# 2. Создаём исполняемый файл
qt_add_executable(${PROJECT_NAME}
    WIN32 MACOSX_BUNDLE
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
)


# 3. Указываем пути к заголовочным файлам библиотеки
# Предполагаем, что qcustomplot.h лежит в папке libs рядом с CMakeLists.txt
target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/lib/qcustomplot)

# 4. Указываем пути к файлам библиотеки (.dll/.so)
target_link_directories(${PROJECT_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/lib/qcustomplot)

# 5. Линкуем библиотеку
target_link_libraries(${PROJECT_NAME}
    PRIVATE
        Qt${QT_VERSION_MAJOR}::Widgets
        ${CMAKE_IMPORT_LIBRARY_PREFIX}qcustomplot${CMAKE_SHARED_LIBRARY_SUFFIX}
        # Альтернатива: просто 'qcustomplot' если CMake сам находит
)

# 6. Обязательно! Говорим, что мы используем библиотеку
# Это макрос, который заменяет __declspec(dllimport) на Windows
target_compile_definitions(${PROJECT_NAME} PRIVATE QCUSTOMPLOT_USE_LIBRARY)


############

# cmake_minimum_required(VERSION 3.19)
# project(qcp-test LANGUAGES CXX)

# find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets PrintSupport)

# qt_standard_project_setup()

# qt_add_executable(qcp-test
#     WIN32 MACOSX_BUNDLE
#     main.cpp
#     mainwindow.cpp
#     mainwindow.h
#     mainwindow.ui
# )

# target_link_libraries(qcp-test
#     PRIVATE
#         Qt::Core
#         Qt::Widgets
# )

# install(TARGETS qcp-test
#     BUNDLE  DESTINATION .
#     RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
#     LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
# )

# # =====================================================================
# # МАГИЯ ПЕРЕКЛЮЧЕНИЯ НАЧИНАЕТСЯ ЗДЕСЬ
# # =====================================================================

# option(USE_STATIC_QCP "Build with static QCustomPlot" OFF)

# if(USE_STATIC_QCP)
#     # ---------------- СТАТИЧЕСКАЯ СБОРКА ----------------
#     message(STATUS ">>> Static build QCustomPlot ON <<<")

#     target_include_directories(QCPLibTest PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/lib/qcustomplot")

#     # В статике важен порядок: сначала наша либа, потом Qt
#     target_link_libraries(QCPLibTest PRIVATE
#         "${CMAKE_CURRENT_SOURCE_DIR}/lib/qcustomplot/libqcustomplot.dll.a"
#         Qt${QT_VERSION_MAJOR}::Widgets
#         Qt${QT_VERSION_MAJOR}::PrintSupport
#     )

# else()
#     # ---------------- ДИНАМИЧЕСКАЯ СБОРКА ----------------
#     message(STATUS ">>> Static build QCustomPlot OFF (DLL) <<<")

#     target_compile_definitions(QCPLibTest PRIVATE QCUSTOMPLOT_USE_LIBRARY)
#     target_include_directories(QCPLibTest PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/lib/qcustomplot")

#     target_link_libraries(QCPLibTest PRIVATE
#         Qt${QT_VERSION_MAJOR}::Widgets
#         Qt${QT_VERSION_MAJOR}::PrintSupport
#         "${CMAKE_CURRENT_SOURCE_DIR}/lib/qcustomplot/libqcustomplot.dll.a"
#     )
# endif()

# # =====================================================================
# # КОНЕЦ МАГИИ
# # =====================================================================


# qt_generate_deploy_app_script(
#     TARGET qcp-test
#     OUTPUT_SCRIPT deploy_script
#     NO_UNSUPPORTED_PLATFORM_ERROR
# )
# install(SCRIPT ${deploy_script})
