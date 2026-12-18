include(CPM)

# Imports the props' glTF exports and exports them from tools/blender at build
# time; eacp-models-blocks is what the renderer is built from. Cows draws
# with its own shaders, so the PBR renderer is not built.
set(COWS_EACP_MODELS_TAG 950d23c12dc4042212382ebbaa9525a006edf942)
set(COWS_EACP_MODELS_REPOSITORY "eyalamirmusic/EACPModels")

CPMAddPackage(
        NAME EACPModels
        GITHUB_REPOSITORY ${COWS_EACP_MODELS_REPOSITORY}
        GIT_TAG ${COWS_EACP_MODELS_TAG}
        EXCLUDE_FROM_ALL YES
        OPTIONS
            "EACP_MODELS_ENABLE_EXAMPLES OFF"
            "EACP_MODELS_ENABLE_TESTS OFF"
            "EACP_MODELS_BUILD_RENDER OFF")
