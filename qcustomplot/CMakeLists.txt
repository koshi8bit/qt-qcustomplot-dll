cmake_minimum_required(VERSION 3.16)
project(qcustomplot VERSION 1.0.0 LANGUAGES CXX)

# 1. Настройка Qt: ищем необходимые компоненты
# Для Qt6: Widgets + PrintSupport; для Qt5: просто Widgets (printsupport подтянется сам)
find_package(Qt6 COMPONENTS Widgets PrintSupport)
if(NOT Qt6_FOUND)
    find_package(Qt5 COMPONENTS Widgets REQUIRED)
    set(PRINT_LIB Qt5::PrintSupport)  # Для Qt5 нужно только для линковки
else()
    set(PRINT_LIB Qt6::PrintSupport)
endif()

# 2. Включаем автоматическую обработку сигналов/слотов (moc)
set(CMAKE_AUTOMOC ON)

# 3. Создаём SHARED библиотеку (на Windows это даст .dll, на Linux .so)
add_library(${PROJECT_NAME} SHARED
    qcustomplot.h
    qcustomplot.cpp
)

# 4. Определяем символ экспорта (очень важно для Windows!)
# Говорим библиотеке, что она компилируется как DLL
target_compile_definitions(${PROJECT_NAME} PRIVATE QCUSTOMPLOT_COMPILE_LIBRARY)

# 5. Указываем, где искать заголовочные файлы
target_include_directories(${PROJECT_NAME}
    PUBLIC          # Доступно и для тех, кто подключает библиотеку
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
        $<INSTALL_INTERFACE:include>
)

# 6. Линкуемся с Qt
target_link_libraries(${PROJECT_NAME}
    PUBLIC
        Qt${QT_VERSION_MAJOR}::Widgets
    PRIVATE
        ${PRINT_LIB}
)

#################

# cmake_minimum_required(VERSION 3.16)

# project(qcustomplot LANGUAGES CXX)

# if (MINGW)
#     add_compile_options(-Wa,-mbig-obj)
# endif()

# # Найти Qt (поддержка Qt5 и Qt6)
# find_package(Qt6 COMPONENTS Core Gui Widgets PrintSupport QUIET)

# if(NOT Qt6_FOUND)
#     find_package(Qt5 REQUIRED COMPONENTS Core Gui Widgets PrintSupport)
# endif()

# # Создаём статическую библиотеку SHARED / STATIC
# add_library(qcustomplot SHARED
#     qcustomplot.cpp
#     qcustomplot.h
# )

# target_link_libraries(qcustomplot
#     Qt${QT_VERSION_MAJOR}::Core
#     Qt${QT_VERSION_MAJOR}::Gui
#     Qt${QT_VERSION_MAJOR}::Widgets
#     Qt${QT_VERSION_MAJOR}::PrintSupport
# )

# # (опционально) если используете Qt >= 5.15 / Qt6 — включаем авто-обработку
# set_target_properties(qcustomplot PROPERTIES
#     AUTOMOC ON
#     AUTOUIC ON
#     AUTORCC ON
# )

# # Стандарт C++
# target_compile_features(qcustomplot PRIVATE cxx_std_11)

