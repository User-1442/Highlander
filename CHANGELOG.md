v Alpha 1.5
=============
- Added Multithreading
- Added Static Animation Support
- Added Dynamic BVH tree support
- Added Keyframes
- Added animation manager
- Added TBSS 1.3 to support static animation
- Added GUI to bottom window
- Added linear keyframes for rigid fast animation
- Added smooth keyframes for smoother cleaner animation
- Added global safety to prevent data races
- Moved camera input logic to second thread
- Moved collision detection to second thread

v Alpha 1.4.1
=============
- Added FBX support and implementation in TBSS
- Other minor bug fixes such as you not being able to change object base color

v Alpha 1.4_P1
=============
- Added a warning safeguard for loading objects without any materials in the project
- Fixed a bug where you couldn't load an object in a new/empty project
- Fixed a bug where it would segfault if you clicked on an object with no materials
- Fixed a bug where material names weren't visible
- Removed old object adding system where you had to type in the full path
- Made it so you can close the material editor

v Alpha 1.4
=============
- Added File Browsing Support instead of typing in paths
- Added New Material Handling System
- Updated TBSS to support saves from Alpha 1.3 so you can still play old games
- Added Material Assignment Reusing images in memory for performance
- Fixed other minor bugs

v Alpha 1.3_P1
=============
- Fixed a bug where if you save to the same project twice it breaks
- Fixed a bug where you can't rename objects

v Alpha 1.3
=============
- Added Collision Support
- Added Playtesting
- Added more statistics in the settings menu
- Added Game settings menu
- Added coordinates viewing
- Added Camera Speed settings
- Added Player Collision settings (WIP)
- Moved statistics menu into the settings manager
- Updated save system to add support for collision
- Improved Speed with various optimization techniques

v Alpha 1.2.3_P1
=============
- Fixed a bug where it wouldn't let you add textures occasionally
- Fixed a bug where it wouldn't show objects occasionally
- Fixed a bug where it wouldn't load projects occasionally

v Alpha 1.2.3
=============
- Added vsync support
- Added splash screen
- Added graphics settings
- Added resolution settings
- Added Copy/Pasting objects with shortcuts
- Modified SSR pass to decrease grain
- Changed project loading from typing in a file to selecting from a list

v Alpha 1.2.2
=============
- Optimized SSR
- switched to gaussian blur from mipmap blur

v Alpha 1.2.1
=============
- Added blur pass to renderer
- Added Windows support
- Is Apparently lost media since I can't find it on my drive

v Alpha 1.2
=============
- Introduced a save system

v Alpha 1.1
=============
- Added Textures for each individual object

v Alpha 1.0
=============
- Initial Public Release
- Introduced SSR
