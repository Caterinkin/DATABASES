# Минимальная требуемая версия CMake
cmake_minimum_required(VERSION 3.16)

# Имя проекта и язык программирования
project(08_PreDataBase LANGUAGES CXX)

# Устанавливаем стандарт C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Включаем автоматическую обработку Qt-специфичных файлов:
set(CMAKE_AUTOUIC ON)   # Автоматическая компиляция .ui файлов
set(CMAKE_AUTOMOC ON)   # Автоматическая обработка MOC для сигналов/слотов
set(CMAKE_AUTORCC ON)   # Автоматическая компиляция .qrc файлов

# Ищем пакет Qt6 с необходимыми модулями
find_package(Qt6 REQUIRED COMPONENTS Core Widgets Sql)

# Включаем текущую директорию в пути поиска заголовочных файлов
include_directories(${CMAKE_CURRENT_SOURCE_DIR})

# === СПИСОК ИСХОДНЫХ ФАЙЛОВ (source files) ===
set(SOURCE_FILES
    main.cpp
    mainwindow.cpp
    database.cpp
    dbdata.cpp
)

# === СПИСОК ЗАГОЛОВОЧНЫХ ФАЙЛОВ (header files) ===
set(HEADER_FILES
    mainwindow.h
    database.h
    dbdata.h
)

# === СПИСОК ФАЙЛОВ ФОРМ QT (UI files) ===
# В проекте только mainwindow.ui, dbdata.ui не существует
set(UI_FILES
    mainwindow.ui
)

# Создаем исполняемый файл из всех исходных файлов проекта
add_executable(${PROJECT_NAME}
    ${SOURCE_FILES}  # Исходные файлы (.cpp)
    ${HEADER_FILES}  # Заголовочные файлы (.h)
    ${UI_FILES}      # Файлы форм Qt (.ui)
)

# Подключаем необходимые библиотеки Qt к проекту (старый синтаксис)
target_link_libraries(${PROJECT_NAME} Qt6::Core Qt6::Widgets Qt6::Sql)

# Для Windows: если есть папка PG_Libs с библиотеками PostgreSQL
if(WIN32 AND EXISTS "${CMAKE_SOURCE_DIR}/PG_Libs")
    # Подключаем директорию с библиотеками PostgreSQL
    link_directories(${CMAKE_SOURCE_DIR}/PG_Libs)
    message(STATUS "Подключена папка PG_Libs с библиотеками PostgreSQL")
endif()

# Выводим информацию о файлах проекта для отладки
message(STATUS "Исходные файлы: ${SOURCE_FILES}")
message(STATUS "Заголовочные файлы: ${HEADER_FILES}")
message(STATUS "UI файлы: ${UI_FILES}")
