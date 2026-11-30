***Installation***

Windows:
  * Install msys2. https://www.msys2.org/
  * RUN THE BLUE ONE! Once launched, install dependencies: "pacman -S make mingw-w64-x86_64-gcc mingw-w64-x86_64-sdl3 mingw-w64-x86_64-sdl3-image"
  * To install the audio mixer run: "pacman -S mingw-w64-x86_64-sdl3 mingw-w64-x86_64-sdl3-mixer"

  * While in the "implementation Project" directory, run "make" to compile.
  * Launch executable with "./a.exe"

  * If you want to run the application outside of the MSYS enviroment, run "cp /mingw64/bin/SDL3.dll /mingw64/bin/SDL3_image.dll ." before doing so.

Linux:
  Meh, Ill do this later.


This directory should hold all files related to the Implementation project.

The Adventure Game Scenario is provided as a sample of a good scenario.
It has a clear meaningful title describing THIS scenario for THIS project.
The group number and members are clearly listed.
It clearly describes what one expects to see when the release is demonstrated.
Please follow a similar format when writing your scenarios. ( 2 pages, margins, fonts, etc. )

Note:  Please DO NOT store entire development libraries in the code repository that you 
did not develop yourselves, especially if they can be easily downloaded from the Internet.
Instead include a ReadMe file documenting instructions for how to download such libraries.
Include here files that your group either created or edited, and instructions on how and where
to get anything else that may be needed to build your project.

Controls So Far:
  *Move North:key[W]
  *Move West:key[A]
  *Move East:key[D]
  *Move Down:key[S]
  *Open Inventory:key[Tab]
    +Within Inventory:
      -To Interact With Item within Inventory: key[ENTER]
      -Close Inventory(Required Inventory Opened):key[ESC]


Actions So Far:
  *Performing a Melee Attack
    +Walk/Move into Enemy
  *Consuming Item
    +Interact and Use Consumable Item within Inventory
  *Performing a Range/Special Attack
    +Have a Side Arm Equipped capable of performing this type of attack:
      - Range Attack: [f]
    
