cmake_minimum_required(VERSION 3.10)
project(MinecraftInjector)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 添加可执行文件
add_executable(${PROJECT_NAME}
    main.cpp
    process_utils.cpp
    file_utils.cpp
    injector.cpp
)

# Windows特定设置
if(WIN32)
    # 链接必要的Windows库
    target_link_libraries(${PROJECT_NAME} 
        psapi
    )
    
    # 设置子系统为控制台
    set_target_properties(${PROJECT_NAME} PROPERTIES
        WIN32_EXECUTABLE FALSE
    )
endif()

# 编译选项
if(MSVC)
    # 启用UTF-8编码支持
    target_compile_options(${PROJECT_NAME} PRIVATE /utf-8 /W4)
else()
    target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra)
endif()
