# Core/CMakeLists.txt

set(CORE_NAME Core) #Local variable only

file(GLOB_RECURSE PROJECT_FILES
    ${CMAKE_CURRENT_SOURCE_DIR}/Header/*.h
    ${CMAKE_CURRENT_SOURCE_DIR}/Source/*.cpp
)

add_library(${CORE_NAME})

# Create Visual Studio filters matching folder structure
source_group(TREE ${CMAKE_CURRENT_SOURCE_DIR} FILES ${PROJECT_FILES})

target_sources(${CORE_NAME} PRIVATE ${PROJECT_FILES})

target_include_directories(${CORE_NAME} 
	PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/Header/Private
	PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/Header/Public
)

target_include_directories(${CORE_NAME} PRIVATE ${LIB_INCLUDE_DIR})
target_link_libraries(${CORE_NAME}
    PRIVATE STB
    PRIVATE Glad
    PRIVATE FBX
    PRIVATE opengl32
    PRIVATE user32
    PRIVATE gdi32
    PRIVATE shell32
    PRIVATE ${LIB_NAME}  
)
set(CORE_NAME ${CORE_NAME} PARENT_SCOPE) #outer scope variable only

set(CORE_INCLUDE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/Header/Public PARENT_SCOPE)
#This command sets the LIB_INCLUDE_DIR variable to the path of the 'include' directory
