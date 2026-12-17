# Blender meshes

Each prop modelled in Blender is a script here, written in Blender's Python
API (no hand-made `.blend` file), that builds one object per material, each
material a `Shape` in the game (`Props/PropMeshes` lists them):

- `barn.py` — the barn: `wall`, `trim`, `roof`, `wood`, `hay`, `metal`,
  `twine`
- `bale.py` — the round bale, in `makeBarrel`'s frame (along y from 0 to 1,
  half a unit in radius): `straw`, `twine`

`meshkit.py` holds what they share: solids written in the game's space, and
`finish`, which joins them into one object per material.

## Exporting

EACPBlenderSupport's `blender_export_assets` (in
`Lib/cowsinlove_Actors/CMakeLists.txt`) exports each script to
`Lib/cowsinlove_Actors/Resources/<prop>.glb` while building: Blender runs
headless in an empty scene, runs the script, then the library's
`Tools/blender/export_gltf.py` writes the `.glb` with
`--quantize --meshopt --no-uvs --no-tangents` (16-bit positions, 8-bit
normals, meshopt compression; positions, normals and indices only). Every
`.glb` records the hashes of its script, `meshkit.py`, the exporter and the
options; Blender runs again only when one of those changed, and the fresh
export is written back over the committed one, ready to commit. The `.glb`
files are committed, so a build never needs Blender.

Blender is found through the `BLENDER_EXECUTABLE` cache variable, else the
`BLENDER_SUPPORT_BLENDER` environment variable (either may name a
`Blender.app`), else `blender` on `PATH`, else where the installers put it
(`/Applications/Blender.app` on macOS). Configuring says which one it uses,
or that it uses the committed files. `-DBLENDER_SUPPORT_EXPORT_ASSETS=OFF`
uses the committed files even where Blender is found.

So to change a prop:

```bash
brew install --cask blender   # once
# edit the script (or, for the barn, the numbers in Props/Barn.cpp and barn.py)
cmake --build build           # exports the changed .glb into Resources
```

then look at the snapshots (`ctest --test-dir build -R Props/`,
`docs/shots/tests/actors-barn*.png`, `actors-bale*.png`) and commit the
`.glb` with the script. `PropMeshes/<prop>GlbMatchesItsScript` fails, without
Blender, when a committed `.glb` does not record its script's hash as it
stands.

The numbers at the top of `barn.py` up to the model's own details are
`Props/Barn.cpp`'s: the collision is built from those, so change both
together. The bale's collision is `Props/Bale`'s own and only needs the
frame kept.

A new prop is a `<prop>.py` here, in the `SOURCES` of that
`blender_export_assets`, its `Shape`s at the end of the enum in
`Render/Instances.h` and its rows in `Props/PropMeshes.cpp`.
