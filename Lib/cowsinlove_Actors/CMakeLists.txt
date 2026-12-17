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
        PUBLIC cowsinlove_Engine cowsinlove_AudioEngine Miro)

set_default_target_setting(cowsinlove_Actors)

res_embed_add(cowsinlove_Actors
        FILES Resources/moo.f32
        NAMESPACE Sounds
        CATEGORY Sounds)

# Embedded for BlenderSupport::importBundledGltf; Tests/Actors checks the
# committed exports against their scripts, without Blender.
blender_export_assets(cowsinlove_Actors
        DIRECTORY ${PROJECT_SOURCE_DIR}/tools/blender
        SOURCES barn.py bale.py
        DEPENDS meshkit.py
        OUTPUT_DIR ${CMAKE_CURRENT_SOURCE_DIR}/Resources
        OPTIONS --quantize --meshopt --no-uvs --no-tangents
        EMBED)
