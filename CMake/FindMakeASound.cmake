include(CPM)

# Upstream develop has the iOS session fix (#165) and interruption recovery (#164).
set(COWS_MAKEASOUND_TAG "develop" CACHE STRING "MakeASound branch, tag or commit")
set(COWS_MAKEASOUND_REPOSITORY "eyalamirmusic/MakeASound" CACHE STRING
        "GitHub repository to fetch MakeASound from")

CPMAddPackage(
        NAME MakeASound
        GITHUB_REPOSITORY ${COWS_MAKEASOUND_REPOSITORY}
        GIT_TAG ${COWS_MAKEASOUND_TAG})
