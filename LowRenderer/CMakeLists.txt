# -----------------------------------
# Rendering/CMakeLists.txt
# -----------------------------------

set(LOW_NAME Rendering) #Local variable only

file(GLOB_RECURSE PROJECT_FILES
    ${CMAKE_CURRENT_SOURCE_DIR}/Header/*.h
    ${CMAKE_CURRENT_SOURCE_DIR}/Source/*.cpp
)

add_library(${LOW_NAME})

# Create Visual Studio filters matching folder structure
source_group(TREE ${CMAKE_CURRENT_SOURCE_DIR} FILES ${PROJECT_FILES})

target_sources(${LOW_NAME} PRIVATE ${PROJECT_FILES})

target_include_directories(${LOW_NAME} 
	PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/Header/Private
	PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/Header/Public
)

target_link_libraries(${LOW_NAME}
    PRIVATE Glad
    PRIVATE opengl32
    PRIVATE user32
    PRIVATE gdi32
    PRIVATE shell32
    PRIVATE ${CORE_NAME}
)
set(LOW_NAME ${LOW_NAME} PARENT_SCOPE) #outer scope variable only
