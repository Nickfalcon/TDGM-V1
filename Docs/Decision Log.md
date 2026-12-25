## Asserts are separate from Debug/Release

They can be turned on or off via a variable instead of the build type
## Developer writes UpdateApp and RenderApp

TDGM runs the loop without forcing an architecture.
## Render texture is only recreated when the resolution changes

Resizing the window only affects how it is drawn, not the size of the render texture
