include(CPM)

# Imports the props' glTF exports and exports them from tools/blender at build time.
set(COWS_BLENDER_SUPPORT_TAG b7f7f18ea96b7b63c1520a4d54540aad6567b875)
set(COWS_BLENDER_SUPPORT_REPOSITORY "eyalamirmusic/EACPBlenderSupport")

CPMAddPackage(
        NAME EACPBlenderSupport
        GITHUB_REPOSITORY ${COWS_BLENDER_SUPPORT_REPOSITORY}
        GIT_TAG ${COWS_BLENDER_SUPPORT_TAG}
        EXCLUDE_FROM_ALL YES
        OPTIONS
            "BLENDER_SUPPORT_ENABLE_EXAMPLES OFF"
            "BLENDER_SUPPORT_ENABLE_TESTS OFF")
