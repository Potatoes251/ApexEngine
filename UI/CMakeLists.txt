set(UI_NAME UI) #Local variable only

file(GLOB_RECURSE PROJECT_FILES
    ${CMAKE_CURRENT_SOURCE_DIR}/Header/*.h
    ${CMAKE_CURRENT_SOURCE_DIR}/Source/*.cpp
)

add_library(${UI_NAME})

# Create Visual Studio filters matching folder structure
source_group(TREE ${CMAKE_CURRENT_SOURCE_DIR} FILES ${PROJECT_FILES})

target_sources(${UI_NAME} PRIVATE ${PROJECT_FILES})

target_include_directories(${UI_NAME} 
	PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/Header/Private
	PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/Header/Public
)

target_include_directories(${UI_NAME} PRIVATE ${LIB_INCLUDE_DIR})
target_link_libraries(${UI_NAME}
    PRIVATE STB
    PRIVATE ImGui
    PRIVATE user32
    PRIVATE gdi32
    PRIVATE shell32
    PRIVATE ${CORE_NAME}
)
set(UI_NAME ${UI_NAME} PARENT_SCOPE) #outer scope variable only
