# Highlander
Highlander is a hobby game engine I have been working on for a while.
<br><br>
It's currently in Alpha so some features will be confusing/broken. Hope you have fun trying it out though!

## How To Use
This tutorial only applies to Highlander Alpha 1.4 and later due to the UI being different.
<br><br>
Here are the steps to get started and making your first object!
<br><br>
1: Open the executable (obviously)<br>
2: Click the = symbol on your keyboard to lock/unlock your mouse<br>
3: Click a project if you have one (if not click new project)<br>
4: To add an object, go to Add or Import in the top bar and navigate to the Import OBJ or OBJ button.<br>
5: Find your OBJ in the file browser. You won't see it at first because there's no materials loaded!<br>
6: Find a material (a set of a diffuse, normal (GL), and ARM texture)<br>
7: Import the images for each material<br>
8: go to the Object list on the left and click on your object<br>
9: Go to the Materials Dropdown menu and click the material you just made.<br>
10: You won't see the object because there's no light!<br>
11: Go to the dropdown just above the object properties that says Select Item type. This is where you can manually add an OBJ or FBX object and where you can add lights!<br>
12: After clicking the dropdown select Lights and then Add Point Light. Don't worry it'll be simpler in future updates.<br>
13: Modify the light in the light menu so that you can see your object clearly<br>
14: Congrats! You made your first object in Highlander! If you can't see it, move with WASD or look around to find it.<br>
<br><br>
## Saving Your Project
This applies to anything Alpha 1.2 and up!
<br>
1: Click File in the Top Left<br>
2: Hover over the save button and a menu will show up where you can name your project and save it!<br>
<br><br>
## Loading Your Project
You can load it in the splash screen or anytime in the editor! Follow the steps to load it in the editor:<br>

1: Click File in the Top Left<br>
2: Hover over the Load Button and all your projects will show up<br>
3: Click any of them to load the new project (make sure to save what you have first)<br>

## How to Playtest
This applies to anything Alpha 1.3 and up!<br>

1: Navigate to where you want to start the game<br>
2: Click Test in the top and then click Launch In Editor<br>
3: Click Stop Playing in the same menu if you want to stop playing<br>
<br><br>
## Installing on Debian Linux
If you are on debian, it won't work without the assimp library. You can install it with the following commands:<br>
<br><br>
sudo apt update && sudo apt install libassimp5<br>
<br><br>
If that doesn't work, idk do something it's in alpha it's probably going to break<br>

## Other Unsupported Operating Systems
Currently there is no port for Highlander on arch linux or any systems that are not based on debian linux or windows 10/11.<br>
<br><br>
You can compile the file on your own with the source code above for other operating systems that are not supported officially yet!<br>
