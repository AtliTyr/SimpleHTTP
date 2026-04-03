cmake_minimum_required(VERSION 3.15)
project(HttpServer)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


option(BUILD_SHARED_LIBS "Build shared library" ON)
option(BUILD_EXAMPLES "Build example applications" ON)


file(GLOB LIB_SOURCES 
    "${PROJECT_SOURCE_DIR}/src/*.cpp"
)

file(GLOB LIB_HEADERS 
    "${PROJECT_SOURCE_DIR}/include/*.h"
)

add_library(${PROJECT_NAME}_lib SHARED ${LIB_SOURCES} ${LIB_HEADERS})

target_include_directories(${PROJECT_NAME}_lib
    PUBLIC
        $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
    PRIVATE
        ${PROJECT_SOURCE_DIR}/src
)

if(WIN32)
    target_link_libraries(${PROJECT_NAME}_lib
        PRIVATE 
            ws2_32
    )
endif()


if(BUILD_EXAMPLES)
    # Находим все .cpp файлы в examples директории
    file(GLOB EXAMPLE_SOURCES 
        "${PROJECT_SOURCE_DIR}/examples/*.cpp"
    )
    
    # Для каждого файла создаём исполняемый файл
    foreach(EXAMPLE_FILE ${EXAMPLE_SOURCES})
        # Получаем имя файла без расширения
        get_filename_component(EXAMPLE_NAME ${EXAMPLE_FILE} NAME_WE)
        
        # Создаём исполняемый файл
        add_executable(${EXAMPLE_NAME} ${EXAMPLE_FILE})
        
        # Линкуем с нашей библиотекой
        target_link_libraries(${EXAMPLE_NAME}
            PRIVATE
                ${PROJECT_NAME}_lib
        )
        
        # Настройки для примеров
        target_include_directories(${EXAMPLE_NAME}
            PRIVATE
                ${PROJECT_SOURCE_DIR}/include
        )
        
        # Добавляем определение для примеров
        target_compile_definitions(${EXAMPLE_NAME}
            PRIVATE
                EXAMPLE_MAIN
        )
        
        # Устанавливаем выходную директорию для примеров
        set_target_properties(${EXAMPLE_NAME} PROPERTIES
            RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/examples"
        )
        
        # Добавляем сообщение о сборке
        message(STATUS "Adding example: ${EXAMPLE_NAME}")
    endforeach()
    
    # Создаём дополнительную цель для сборки всех примеров
    add_custom_target(examples
        DEPENDS ${EXAMPLE_NAMES}
        COMMENT "Building all examples"
    )
endif()