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
        TARGETS cowsinlove_Actors cowsinlove_TestSupport)

set_default_target_setting(ActorsTests)

# BlenderAssetFreshness.cowsinlove_Actors.<prop>: fails, without Blender, when
# a committed .glb was not exported from its script as it stands.
blender_add_export_freshness_tests(cowsinlove_Actors)
