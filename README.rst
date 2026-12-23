==========
asi-loader
==========

this is a simple .asi file loader for 64bit games that import ``winmm.dll``

In case you're interested, you can read more about .asi files `here <https://davidjcobb.github.io/articles/asi-files-and-modding>`_

You can check if the game of your choosing imports ``winmm.dll`` with something like `PE-Bear <https://github.com/hasherezade/pe-bear/>`_


Usage
=====

- Locate your game folder
- Place ``winmm.dll`` in there
- Create a new folder called ``plugins`` and place any ``.asi`` mods there


Build Requirements
==================

- C++23 capable compiler
- Windows