include(CPM)

# Imports the props' glTF exports and exports them from tools/blender at build
# time; blender-support-blocks is what the renderer is built from. Cows draws
# with its own shaders, so the PBR renderer is not built.
set(COWS_BLENDER_SUPPORT_TAG 2682a3a5142b2c7a40aa0a0c71b3c40e7bf5f3cb)
set(COWS_BLENDER_SUPPORT_REPOSITORY "eyalamirmusic/EACPBlenderSupport")

CPMAddPackage(
        NAME EACPBlenderSupport
        GITHUB_REPOSITORY ${COWS_BLENDER_SUPPORT_REPOSITORY}
        GIT_TAG ${COWS_BLENDER_SUPPORT_TAG}
        EXCLUDE_FROM_ALL YES
        OPTIONS
            "BLENDER_SUPPORT_ENABLE_EXAMPLES OFF"
            "BLENDER_SUPPORT_ENABLE_TESTS OFF"
            "BLENDER_SUPPORT_BUILD_RENDER OFF")
