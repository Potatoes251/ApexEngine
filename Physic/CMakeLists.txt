# -----------------------------------
# Physic/CMakeLists.txt
# -----------------------------------

set(PHYS_NAME Physic) #Local variable only

file(GLOB_RECURSE PROJECT_FILES
    ${CMAKE_CURRENT_SOURCE_DIR}/Header/*.h
    ${CMAKE_CURRENT_SOURCE_DIR}/Source/*.cpp
)

add_library(${PHYS_NAME})

# Create Visual Studio filters matching folder structure
source_group(TREE ${CMAKE_CURRENT_SOURCE_DIR} FILES ${PROJECT_FILES})

target_sources(${PHYS_NAME} PRIVATE ${PROJECT_FILES})

target_include_directories(${PHYS_NAME} 
	PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/Header/Private
	PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/Header/Public
)

target_link_libraries(${PHYS_NAME}
    PRIVATE STB
    PRIVATE FBX
    PRIVATE PhysX
    PRIVATE user32
    PRIVATE gdi32
    PRIVATE shell32
    PRIVATE ${RESOURCES_NAME}
    PRIVATE ${LOW_NAME}
    PRIVATE ${CORE_NAME}
)

set(PHYS_NAME ${PHYS_NAME} PARENT_SCOPE) #outer scope variable only
