nano_add_executable(ActorsTests
        NO_MAIN
        SOURCES
            ChoreographyTests.cpp
            CollisionTests.cpp
            CowSkinTests.cpp
            CowTests.cpp
            KissHeartsTests.cpp
            MooTests.cpp
            PropMeshesTests.cpp
            PropsTests.cpp
            SkyTests.cpp
            WardrobeTests.cpp
            ../Support/TestMain.cpp
        TARGETS cowsinlove_Actors cowsinlove_TestSupport blender-support)

set_default_target_setting(ActorsTests)

get_target_property(prop_mesh_sources cowsinlove_Actors COWS_PROP_MESH_SOURCES)
get_target_property(prop_mesh_dependencies cowsinlove_Actors
        COWS_PROP_MESH_DEPENDENCIES)
get_target_property(prop_mesh_export_options cowsinlove_Actors
        COWS_PROP_MESH_EXPORT_OPTIONS)

set(blender_scripts "${PROJECT_SOURCE_DIR}/tools/blender")
list(TRANSFORM prop_mesh_dependencies PREPEND "${blender_scripts}/")

foreach (source IN LISTS prop_mesh_sources)
    cmake_path(GET source STEM prop)
    blender_add_asset_freshness_test(
            NAME PropMeshes/${prop}GlbMatchesItsScript
            ASSET "${PROJECT_SOURCE_DIR}/Lib/cowsinlove_Actors/Resources/${prop}.glb"
            SOURCE "${blender_scripts}/${source}"
            DEPENDS ${prop_mesh_dependencies}
            OPTIONS ${prop_mesh_export_options})
endforeach ()
