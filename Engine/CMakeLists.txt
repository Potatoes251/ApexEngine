# -----------------------------------
# Engine/CMakeLists.txt
# -----------------------------------

set(ENGINE_NAME Engine) #Local variable only

# Collect code files
file(GLOB_RECURSE PROJECT_FILES
    ${CMAKE_CURRENT_SOURCE_DIR}/Header/*.h
    ${CMAKE_CURRENT_SOURCE_DIR}/Source/*.cpp
)

add_library(${ENGINE_NAME})

# Create Visual Studio filters matching folder structure
source_group(TREE ${CMAKE_CURRENT_SOURCE_DIR} FILES ${PROJECT_FILES})

target_sources(${ENGINE_NAME} PRIVATE ${PROJECT_FILES})

# ---- Include directories ----
target_include_directories(${ENGINE_NAME}
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/header
)

# ---- Link libraries ----
target_link_libraries(${ENGINE_NAME}
    PRIVATE STB
    PRIVATE Glad
    PRIVATE GLFW
    PRIVATE ImGui
    PRIVATE IrrKlang
    PRIVATE FBX
    PRIVATE PhysX
    PRIVATE LUA
    PRIVATE opengl32
    PRIVATE user32 
    PRIVATE gdi32 
    PRIVATE shell32
    PUBLIC ${CORE_NAME}
    PUBLIC ${RESOURCES_NAME}
    PUBLIC ${LOW_NAME}
    PUBLIC ${UI_NAME}
    PUBLIC ${PHYS_NAME}
)

set(ENGINE_NAME ${ENGINE_NAME} PARENT_SCOPE) #outer scope variable only