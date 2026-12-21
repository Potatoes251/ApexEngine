# -----------------------------------
# Resource/CMakeLists.txt
# -----------------------------------

set(RESOURCES_NAME Resources) #Local variable only

file(GLOB_RECURSE PROJECT_FILES
    ${CMAKE_CURRENT_SOURCE_DIR}/Header/*.h
    ${CMAKE_CURRENT_SOURCE_DIR}/Source/*.cpp
)

add_library(${RESOURCES_NAME})

# Create Visual Studio filters matching folder structure
source_group(TREE ${CMAKE_CURRENT_SOURCE_DIR} FILES ${PROJECT_FILES})

target_sources(${RESOURCES_NAME} PRIVATE ${PROJECT_FILES})

target_include_directories(${RESOURCES_NAME} 
	PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/Header/Private
	PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/Header/Public
)

target_link_libraries(${RESOURCES_NAME}
    PRIVATE STB
    PRIVATE Glad
    PRIVATE FBX
    PRIVATE opengl32
    PRIVATE user32
    PRIVATE gdi32
    PRIVATE shell32
    PRIVATE ${CORE_NAME}  
    PRIVATE ${LOW_NAME}
)
set(RESOURCES_NAME ${RESOURCES_NAME} PARENT_SCOPE) #outer scope variable only
