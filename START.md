# AUREL · Walnut Atelier
Single-kitchen Windows prototype targeting stock UE 5.5. Source only. Compilation and streamed playback are pending.

## Build
Connect the private repository to Unreal Cloud. Select Aurel.uproject in the root, Windows 64-bit, Unreal Engine 5.5, Development, manual trigger, main branch. If 5.5 is unavailable, check the supported versions before building. Use the standard engine with Pixel Streaming enabled. Keep the packaged Windows folder together.
## Test
The Entry map is empty by design. Press Play in the editor or launch the packaged app. The game mode loads Content/Scene/Kitchen.glb at runtime. Look for AUREL Walnut Atelier loaded in the log. A missing GLB indicates staging needs attention. The packaged app loads its own lights and materials. The Blender Cycles reference is a separate offline render.
Use WASD and mouse, R to reset. On touch, drag in the left 42% to walk, drag on the right to look. Use landscape. Movement limits approximate walls, cabinetry and the island. Check both individual and simultaneous touches on iOS.
## Streaming
After a successful build, use the packaged Win64 app for Eagle. Choose dedicated sessions and forward native touch input. Check materials, orientation, movement, and mobile sharpness before adding the other kitchens. No streaming credentials or deployment are included.
## Credits
glTFRuntime by Roberto De Ioris, MIT license in Plugins/glTFRuntime/LICENSE. Source snapshot 622006c68134c3aab1d022fa1a00483350d9f52c. Surface textures include Poly Haven oak_veneer_01 and marble_01, CC0.
