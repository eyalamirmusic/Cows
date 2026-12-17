add_library(cowsinlove_Actors STATIC
        Animation/Choreography.cpp
        Cow/Cow.cpp
        Cow/CowSkin.cpp
        Cow/HeartMesh.cpp
        Cow/KissHearts.cpp
        Cow/Moo.cpp
        Cow/Wardrobe.cpp
        Props/Bale.cpp
        Props/Barn.cpp
        Props/Bridge.cpp
        Props/Collision.cpp
        Props/Crate.cpp
        Props/Fence.cpp
        Props/Hedge.cpp
        Props/Log.cpp
        Props/Meshes.cpp
        Props/Mover.cpp
        Props/PropMeshes.cpp
        Props/Props.cpp
        Props/Rock.cpp
        Props/Tree.cpp
        Sky/SkyDecor.cpp)

target_include_directories(cowsinlove_Actors PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(cowsinlove_Actors
        PUBLIC cowsinlove_Engine cowsinlove_AudioEngine Miro
        PRIVATE blender-support)

set_default_target_setting(cowsinlove_Actors)

res_embed_add(cowsinlove_Actors
        FILES Resources/moo.f32
        NAMESPACE Sounds
        CATEGORY Sounds)

# Tests/CMakeLists.txt checks the committed exports against these, without Blender.
set(prop_mesh_sources barn.py bale.py)
set(prop_mesh_dependencies meshkit.py)
set(prop_mesh_export_options --quantize --meshopt --no-uvs --no-tangents)

set_target_properties(cowsinlove_Actors PROPERTIES
        COWS_PROP_MESH_SOURCES "${prop_mesh_sources}"
        COWS_PROP_MESH_DEPENDENCIES "${prop_mesh_dependencies}"
        COWS_PROP_MESH_EXPORT_OPTIONS "${prop_mesh_export_options}")

blender_export_assets(cowsinlove_Actors
        DIRECTORY ${PROJECT_SOURCE_DIR}/tools/blender
        SOURCES ${prop_mesh_sources}
        DEPENDS ${prop_mesh_dependencies}
        OUTPUT_DIR ${CMAKE_CURRENT_SOURCE_DIR}/Resources
        OPTIONS ${prop_mesh_export_options}
        OUTPUT_VARIABLE prop_mesh_files)

res_embed_add(cowsinlove_Actors
        FILES ${prop_mesh_files}
        NAMESPACE Models
        CATEGORY Models)
